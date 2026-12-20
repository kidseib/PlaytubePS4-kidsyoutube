#include "app/shell/screens.hpp"

namespace playtube::app {

std::unique_ptr<ui::Screen> makeTab(AppSession& session, Tab tab) {
    if (session.settings().kidsMode) {
        // the kids mode has no tabs of the ordinary app: no account, subscriptions, channels, library or downloads
        switch (tab) {
        case Tab::Home:
            return makeKids(session, KidsTab::Home);
        case Tab::Search:
            return makeKids(session, KidsTab::Search);
        default:
            return makeKids(session, KidsTab::Home);
        }
    }
    switch (tab) {
    case Tab::Home:
        return makeHome(session);
    case Tab::Search:
        return makeSearch(session);
    case Tab::Subscriptions:
        return makeSubscriptions(session);
    case Tab::Channels:
        return makeChannels(session);
    case Tab::Library:
        return makeLibrary(session);
    case Tab::Downloads:
        return makeDownloads(session);
    case Tab::Settings:
        return makeSettings(session);
    }
    return makeHome(session);
}

}  // namespace playtube::app
