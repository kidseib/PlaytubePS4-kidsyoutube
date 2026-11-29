#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "app/kids.hpp"
#include "app/settings.hpp"
#include "app/shell/cards.hpp"
#include "app/shell/chrome.hpp"
#include "app/shell/nav_bar.hpp"
#include "app/shell/screen.hpp"
#include "app/shell/screens.hpp"
#include "app/shell/states.hpp"
#include "app/shell/video_pages.hpp"
#include "core/log.hpp"
#include "core/strings.hpp"
#include "ui/i18n.hpp"
#include "ui/reveal.hpp"
#include "ui/scroll.hpp"
#include "ui/widgets.hpp"

namespace playtube::app {

namespace {

constexpr std::size_t kMaxShelves = 12;

// The top line of the kids screens: the logo and "Kids", the two tabs, the clock, and the grown-ups' gear.
class KidsBar : public ui::Box {
public:
    KidsBar(AppSession& session, KidsTab current) : ui::Box(ui::Axis::Row) {
        width = ui::SizeSpec::fill();
        crossAlign = ui::CrossAlign::Center;
        gap = ui::theme().spacingS;
        addChild(makeLogo());
        auto* badge = add<ui::Label>(ui::tr("kids.title"), ui::FontStyle{ui::theme().fontBody, ui::FontWeight::SemiBold});
        badge->color = ui::theme().accent;
        auto* spacer = add<ui::View>();
        spacer->width = ui::SizeSpec::fixed(ui::theme().spacingXl);
        AppSession* shared = &session;
        const std::pair<KidsTab, const char*> tabs[] = {{KidsTab::Home, "kids.tab.home"},
                                                       {KidsTab::Search, "kids.tab.search"}};
        for (const auto& tab : tabs) {
            const KidsTab which = tab.first;
            std::function<void()> press;
            if (which != current) {  // the current tab is already shown
                press = [shared, which] { openKids(*shared, which); };
            }
            auto* view = add<NavTab>(ui::tr(tab.second), which == current, std::move(press));
            if (which == current) {
                current_ = view;
            }
        }
        auto* rest = add<ui::View>();
        rest->width = ui::SizeSpec::fill();
        auto* clock = add<ClockLabel>(session);
        clock->margin = {0, ui::theme().spacingL, 0, 0};
        std::function<void()> parents;
        if (current != KidsTab::Parents) {
            parents = [shared] { openKids(*shared, KidsTab::Parents); };
        }
        auto* gear = add<SettingsGear>(current == KidsTab::Parents, std::move(parents));
        gear->margin = {0, ui::theme().spacingS, 0, 0};
        if (current == KidsTab::Parents) {
            current_ = gear;
        }
        rememberFocus = true;
    }

    ui::View* focusEntry() override { return current_ != nullptr ? current_ : ui::Box::focusEntry(); }
    ui::View* currentTab() const { return current_; }

private:
    ui::View* current_ = nullptr;
};

// The kids replies carry no next pages of their own
core::Result<youtube::VideoPage> noMore(const std::string&, const core::CancelToken&) {
    return youtube::VideoPage{};
}

// The kids home: a row per category, the ones the home carried shown at once, the others asked for by their params.
class KidsHomeScreen : public ShellScreen {
public:
    explicit KidsHomeScreen(AppSession& session) : ShellScreen(session) {
        auto* scroll = add<ui::VScroll>();
        scroll->leadingInset = ui::theme().spacingXxl;
        auto content = std::make_unique<ui::Box>(ui::Axis::Column);
        content->padding = pagePadding();
        content->gap = ui::theme().rowGap;
        column_ = content.get();
        auto* bar = column_->add<KidsBar>(session_, KidsTab::Home);
        scroll->setHeader(bar);
        setStart(bar->currentTab());
        rows_ = column_->add<ui::Box>(ui::Axis::Column);
        rows_->width = ui::SizeSpec::fill();
        rows_->gap = ui::theme().rowGap;
        messages_ = column_->add<ui::Box>(ui::Axis::Column);
        scroll->setContent(std::move(content));
        load();
    }

private:
    struct Row {
        ui::View* section = nullptr;
        std::unique_ptr<VideoPages> pages;
    };

    void load() {
        ++generation_;
        moveFocusOff(rows_);
        clearMessages(*this, *messages_);
        rows_->clearChildren();
        rowsData_.clear();
        showLoading(*this, *messages_);
        AppSession* shared = &session_;
        const youtube::KidsBand band = kidsBandOf(session_.settings());
        const core::CancelToken cancel = token_;
        const unsigned generation = generation_;
        run<core::Result<youtube::KidsHome>>(
            [shared, band, cancel] { return shared->youtube().kidsHome(band, cancel); },
            [this, generation](core::Result<youtube::KidsHome> home) {
                if (generation == generation_) {
                    showHome(std::move(home));
                }
            });
    }

    void showHome(core::Result<youtube::KidsHome> home) {
        if (!home.ok()) {
            PF_LOG_WARN("kids: home: %s", home.error().message.c_str());
            showFailure(*this, *messages_, home.error(), [this] { load(); });
            return;
        }
        clearMessages(*this, *messages_);
        if (home.value().shelves.empty()) {
            showText(*this, *messages_, ui::tr("kids.empty"));
            return;
        }
        const unsigned generation = generation_;
        const youtube::KidsBand band = kidsBandOf(session_.settings());
        AppSession* shared = &session_;
        std::size_t shelves = 0;
        for (const youtube::KidsShelf& shelf : home.value().shelves) {
            if (shelves++ >= kMaxShelves) {
                break;
            }
            auto* list = addVideoRow(*rows_, shelf.title);
            Row row;
            row.section = list->parent();
            row.section->visible = false;  // shown when its videos are there
            // no □ here: a channel's own page is the ordinary YouTube's, outside the kids corpus
            row.pages = std::make_unique<VideoPages>(*this, *list, noMore, playAction(session_), VideosSource::Action{});
            if (!shelf.videos.items.empty()) {
                row.pages->show(shelf.videos);
                row.section->visible = true;
                ui::revealChildren(*row.section, 0);
            } else {
                const std::string params = shelf.params;
                VideoPages* pages = row.pages.get();
                ui::View* section = row.section;
                const core::CancelToken cancel = token_;
                run<core::Result<youtube::VideoPage>>(
                    [shared, params, band, cancel] { return shared->youtube().kidsCategory(params, band, cancel); },
                    [this, pages, section, generation](core::Result<youtube::VideoPage> page) {
                        if (generation != generation_) {
                            return;  // reloaded meanwhile
                        }
                        if (!page.ok()) {
                            PF_LOG_WARN("kids: category: %s", page.error().message.c_str());
                            return;  // the other rows still show
                        }
                        if (page.value().items.empty()) {
                            return;
                        }
                        pages->show(std::move(page.value()));
                        section->visible = true;
                        ui::revealChildren(*section, 0);
                        focusTopRow();
                    });
            }
            rowsData_.push_back(std::move(row));
        }
        focusTopRow();
    }

    // the focus goes to the top row shown
    void focusTopRow() {
        for (const Row& row : rowsData_) {
            if (row.section->visible) {
                focusContent(row.section);
                return;
            }
        }
    }

    ui::Box* column_;
    ui::Box* rows_;
    ui::Box* messages_;
    std::vector<Row> rowsData_;
    unsigned generation_ = 0;
};

// YouTube Kids' search: its videos, its channels (which open nothing here: the ordinary YouTube's pages are out of
// the corpus) and its next pages.
class KidsSearchScreen : public ShellScreen {
public:
    explicit KidsSearchScreen(AppSession& session) : ShellScreen(session) {
        column_ = add<ui::Box>(ui::Axis::Column);
        column_->width = ui::SizeSpec::fill();
        column_->height = ui::SizeSpec::fill();
        column_->padding = pagePadding();
        column_->padding.bottom = 0;
        column_->gap = ui::theme().spacingL;
        column_->add<KidsBar>(session_, KidsTab::Search);
        platform::TextInputRequest request;
        request.title = ui::tr("kids.search.title");
        request.maxLength = 200;
        request.autoCapitalize = false;
        auto* line = column_->add<ui::Box>(ui::Axis::Row);
        line->gap = ui::theme().spacingM;
        line->crossAlign = ui::CrossAlign::Center;
        field_ = line->add<ui::TextField>(ui::tr("kids.search.field"), request,
                                          [this](const std::string& term) { searchFor(term); });
        field_->width = ui::SizeSpec::fixed(900);
        setStart(field_);
        messages_ = column_->add<ui::Box>(ui::Axis::Column);
        grid_ = addVideoGrid(*column_);
        grid_->visible = false;
        AppSession* shared = &session_;
        pages_ = std::make_unique<VideoPages>(
            *this, *grid_,
            [shared](const std::string& token, const core::CancelToken& cancel) {
                return shared->youtube().kidsSearchMore(token, kidsBandOf(shared->settings()), cancel);
            },
            playAction(session_), VideosSource::Action{});
        showText(*this, *messages_, ui::tr("kids.search.prompt"));
    }

private:
    void searchFor(const std::string& typed) {
        const std::string term(core::trimmed(typed));
        if (term.empty()) {
            return;
        }
        ++generation_;
        clearMessages(*this, *messages_);
        moveFocusOff(grid_);
        grid_->visible = false;
        pages_->show({});
        showLoading(*this, *messages_);
        AppSession* shared = &session_;
        const youtube::KidsBand band = kidsBandOf(session_.settings());
        const core::CancelToken cancel = token_;
        const unsigned generation = generation_;
        run<core::Result<youtube::VideoPage>>(
            [shared, term, band, cancel] { return shared->youtube().kidsSearch(term, band, cancel); },
            [this, term, generation](core::Result<youtube::VideoPage> page) {
                if (generation != generation_) {
                    return;
                }
                if (!page.ok()) {
                    PF_LOG_WARN("kids: search: %s", page.error().message.c_str());
                    showFailure(*this, *messages_, page.error(), [this, term] { searchFor(term); });
                    return;
                }
                if (page.value().items.empty()) {
                    showText(*this, *messages_, ui::tr("kids.search.none", {term}));
                    return;
                }
                pages_->show(std::move(page.value()));
                grid_->visible = true;
                focusContent(grid_);
            });
    }

    ui::Box* column_;
    ui::TextField* field_ = nullptr;
    ui::Box* messages_;
    ui::Grid* grid_;
    std::unique_ptr<VideoPages> pages_;
    unsigned generation_ = 0;
};

// The grown-ups' screen: the parent code (shown once entered), the content setting and the way out of the kids mode.
class KidsParentsScreen : public ShellScreen {
public:
    explicit KidsParentsScreen(AppSession& session) : ShellScreen(session) {
        auto* scroll = add<ui::VScroll>();
        scroll->policy = ui::VScroll::Policy::Nearest;
        auto content = std::make_unique<ui::Box>(ui::Axis::Column);
        content->padding = pagePadding();
        content->gap = ui::theme().spacingM;
        column_ = content.get();
        column_->add<KidsBar>(session_, KidsTab::Parents);
        locked_ = column_->add<ui::Box>(ui::Axis::Column);
        locked_->width = ui::SizeSpec::fill();
        locked_->gap = ui::theme().spacingM;
        settings_ = column_->add<ui::Box>(ui::Axis::Column);
        settings_->width = ui::SizeSpec::fill();
        settings_->gap = ui::theme().spacingM;
        buildLocked();
        buildSettings();
        scroll->setContent(std::move(content));
        refresh();
        setStart(locked_->visible ? static_cast<ui::View*>(pinField_) : static_cast<ui::View*>(band_));
    }

private:
    void buildLocked() {
        auto* text = locked_->add<ui::Label>(ui::tr("kids.parents.locked"), bodyText());
        text->maxLines = 3;
        platform::TextInputRequest request;
        request.title = ui::tr("kids.parents.pin");
        request.kind = platform::TextInputRequest::Kind::Password;
        request.maxLength = 8;
        request.autoCapitalize = false;
        auto* line = locked_->add<ui::Box>(ui::Axis::Row);
        line->gap = ui::theme().spacingM;
        line->crossAlign = ui::CrossAlign::Center;
        pinField_ = line->add<ui::TextField>(ui::tr("kids.parents.pin"), request, [](const std::string&) {});
        pinField_->width = ui::SizeSpec::fixed(420);
        line->add<ui::Button>(ui::tr("kids.parents.unlock"), [this] { unlock(); });
        locked_->add<ui::Button>(ui::tr("kids.parents.back"), [this] {
            later([this] { openKids(session_, KidsTab::Home); });
        });
    }

    void buildSettings() {
        settings_->add<ui::Label>(ui::tr("kids.parents.settings"), headingText());
        band_ = settings_->add<ui::ValueRow>(ui::tr("kids.band"), bandName(), [this] { chooseBand(); });
        auto* note = settings_->add<ui::Label>(ui::tr("kids.parents.note"), bodyText());
        note->maxLines = 3;
        auto* pinLine = settings_->add<ui::Box>(ui::Axis::Row);
        pinLine->gap = ui::theme().spacingM;
        pinLine->crossAlign = ui::CrossAlign::Center;
        platform::TextInputRequest request;
        request.title = ui::tr("kids.parents.pin_new");
        request.kind = platform::TextInputRequest::Kind::Password;
        request.maxLength = 8;
        request.autoCapitalize = false;
        newPin_ = pinLine->add<ui::TextField>(ui::tr("kids.parents.pin_new"), request, [](const std::string&) {});
        newPin_->width = ui::SizeSpec::fixed(360);
        platform::TextInputRequest confirmRequest;
        confirmRequest.title = ui::tr("kids.parents.pin_confirm");
        confirmRequest.kind = platform::TextInputRequest::Kind::Password;
        confirmRequest.maxLength = 8;
        confirmRequest.autoCapitalize = false;
        confirmPin_ = pinLine->add<ui::TextField>(ui::tr("kids.parents.pin_confirm"), confirmRequest,
                                                  [](const std::string&) {});
        confirmPin_->width = ui::SizeSpec::fixed(360);
        pinLine->add<ui::Button>(ui::tr("kids.parents.pin_save"), [this] { savePin(); });
        settings_->add<ui::Button>(ui::tr("kids.parents.leave"), [this] { leave(); });
    }

    static std::string bandName(youtube::KidsBand band) {
        switch (band) {
            case youtube::KidsBand::Preschool: return ui::tr("kids.band.preschool");
            case youtube::KidsBand::Older: return ui::tr("kids.band.older");
            case youtube::KidsBand::Younger: break;
        }
        return ui::tr("kids.band.younger");
    }

    std::string bandName() const { return bandName(kidsBandOf(session_.settings())); }

    // the parent code opens the settings; without one there is nothing to open
    void refresh() {
        const bool locked = !session_.settings().kidsPin.empty() && !unlocked_;
        locked_->visible = locked;
        settings_->visible = !locked;
    }

    void unlock() {
        if (!kidsPinMatches(session_.settings(), pinField_->value())) {
            ui::Application::current()->toast(ui::tr("kids.parents.wrong"));
            return;
        }
        unlocked_ = true;
        pinField_->setValue({});
        refresh();
        focusContent(band_);
    }

    void chooseBand() {
        const std::vector<std::string> names = {bandName(youtube::KidsBand::Preschool),
                                                bandName(youtube::KidsBand::Younger),
                                                bandName(youtube::KidsBand::Older)};
        const int selected = static_cast<int>(kidsBandOf(session_.settings()));
        AppSession* shared = &session_;
        ui::Application::current()->showModal(
            ui::makeChoiceDialog(ui::tr("kids.band"), names, selected, [shared](int index) {
                shared->settings().kidsBand = kidsBandId(static_cast<youtube::KidsBand>(index));
                shared->saveSettings();
                openKids(*shared, KidsTab::Home);  // the home is the new setting's
            }));
    }

    void savePin() {
        const KidsPinResult result = kidsSetPin(session_.settings(), newPin_->value(), confirmPin_->value());
        if (result == KidsPinResult::Saved || result == KidsPinResult::Cleared) {
            session_.saveSettings();
            newPin_->setValue({});
            confirmPin_->setValue({});
            unlocked_ = true;  // they are here: the screen must not lock itself under them
            refresh();
        }
        ui::Application::current()->toast(ui::tr(kidsPinMessage(result)));
    }

    void leave() {
        AppSession* shared = &session_;
        ui::Application::current()->showModal(ui::makeDialog(
            ui::tr("kids.parents.leave"), ui::tr("kids.parents.leave_confirm"),
            {{ui::tr("ui.ok"),
              [shared] {
                  shared->settings().kidsMode = false;
                  shared->saveSettings();
                  openTab(*shared, Tab::Home);
              }},
             {ui::tr("ui.cancel"), {}}}));
    }

    ui::Box* column_;
    ui::Box* locked_;
    ui::Box* settings_;
    ui::TextField* pinField_ = nullptr;
    ui::TextField* newPin_ = nullptr;
    ui::TextField* confirmPin_ = nullptr;
    ui::ValueRow* band_ = nullptr;
    bool unlocked_ = false;
};

}  // namespace

std::unique_ptr<ui::Screen> makeKids(AppSession& session, KidsTab tab) {
    switch (tab) {
    case KidsTab::Home:
        return std::make_unique<KidsHomeScreen>(session);
    case KidsTab::Search:
        return std::make_unique<KidsSearchScreen>(session);
    case KidsTab::Parents:
        return std::make_unique<KidsParentsScreen>(session);
    }
    return std::make_unique<KidsHomeScreen>(session);
}

void openKids(AppSession& session, KidsTab tab) {
    if (ui::Application* app = ui::Application::current()) {
        app->replace(makeKids(session, tab));
    }
}

}  // namespace playtube::app
