#include <doctest/doctest.h>

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <string>

#include "app/kids.hpp"
#include "app/settings.hpp"
#include "app/shell/session.hpp"
#include "net/http.hpp"
#include "core/file_io.hpp"
#include "support/files.hpp"
#include "support/shell_harness.hpp"

using namespace playtube;
using namespace playtube::app;

namespace {

struct TempDir {
    std::string path;
    TempDir() {
        char tmpl[] = "/tmp/playtube-kids-XXXXXX";
        REQUIRE(mkdtemp(tmpl) != nullptr);
        path = tmpl;
    }
    ~TempDir() { std::filesystem::remove_all(path); }
};

std::string readText(const std::string& path) { return test::readFile(path); }

}  // namespace

TEST_CASE("the parent code: only the right code opens the kids settings") {
    Settings settings;
    CHECK_FALSE(kidsPinMatches(settings, ""));  // no code set
    CHECK_FALSE(kidsPinMatches(settings, "1234"));

    REQUIRE(kidsSetPin(settings, "1234", "1234") == KidsPinResult::Saved);
    CHECK(kidsPinMatches(settings, "1234"));
    CHECK_FALSE(kidsPinMatches(settings, "1235"));
    CHECK_FALSE(kidsPinMatches(settings, ""));
    CHECK_FALSE(kidsPinMatches(settings, "12345"));
}

TEST_CASE("the parent code: a code that is too short, too long or not digits changes nothing") {
    Settings settings;
    REQUIRE(kidsSetPin(settings, "1234", "1234") == KidsPinResult::Saved);
    const std::string kept = settings.kidsPin;
    REQUIRE_FALSE(kept.empty());

    for (const char* bad : {"", "1", "12", "123", "123456789", "12a4", "  12", "abcd"}) {
        const std::string code = bad;
        if (code.empty()) {
            continue;  // the empty code is the clear, tested below
        }
        CAPTURE(code);
        CHECK(kidsSetPin(settings, code, code) == KidsPinResult::Invalid);
        CHECK(settings.kidsPin == kept);  // unchanged
        CHECK_FALSE(kidsPinMatches(settings, code));
    }
    CHECK(validKidsPin("1234"));
    CHECK(validKidsPin("12345678"));
    CHECK_FALSE(validKidsPin("123"));
    CHECK_FALSE(validKidsPin("123456789"));
    CHECK_FALSE(validKidsPin("12 34"));
}

TEST_CASE("the parent code: a code its confirmation differs from changes nothing") {
    Settings settings;
    REQUIRE(kidsSetPin(settings, "1234", "1234") == KidsPinResult::Saved);

    CHECK(kidsSetPin(settings, "5678", "5679") == KidsPinResult::Mismatch);
    CHECK(kidsPinMatches(settings, "1234"));  // the old code still opens the settings
    CHECK_FALSE(kidsPinMatches(settings, "5678"));

    // an empty code with a confirmation is not a clear but a mismatch
    CHECK(kidsSetPin(settings, "", "1") == KidsPinResult::Mismatch);
    CHECK_FALSE(settings.kidsPin.empty());
}

TEST_CASE("the parent code: the stored code is its hash, never the code itself") {
    Settings settings;
    TempDir dir;
    const std::string path = dir.path + "/settings.json";
    REQUIRE(kidsSetPin(settings, "0421", "0421") == KidsPinResult::Saved);

    CHECK(settings.kidsPin.size() == 64);
    CHECK(settings.kidsPin.find_first_not_of("0123456789abcdef") == std::string::npos);
    CHECK(settings.kidsPin == kidsPinHash("0421"));
    CHECK(settings.kidsPin != "0421");
    CHECK(settings.kidsPin.find("0421") == std::string::npos);

    // the file keeps the hash too, and reloading it keeps the code working
    REQUIRE(saveSettings(path, settings));
    const std::string text = readText(path);
    CHECK(text.find(kidsPinHash("0421")) != std::string::npos);
    CHECK(text.find("\"0421\"") == std::string::npos);
    CHECK(loadSettings(path).kidsPin == kidsPinHash("0421"));
    CHECK(kidsPinMatches(loadSettings(path), "0421"));
}

TEST_CASE("the parent code: an explicit clear removes it") {
    Settings settings;
    REQUIRE(kidsSetPin(settings, "9876", "9876") == KidsPinResult::Saved);
    CHECK(kidsSetPin(settings, "", "") == KidsPinResult::Cleared);
    CHECK(settings.kidsPin.empty());
    CHECK_FALSE(kidsPinMatches(settings, "9876"));

    // and a cleared code is gone from the file as well
    TempDir dir;
    const std::string path = dir.path + "/settings.json";
    REQUIRE(saveSettings(path, settings));
    CHECK(loadSettings(path).kidsPin.empty());
}

TEST_CASE("the kids mode's default is the build's: the kids app opens on it, the ordinary app does not") {
    TempDir dir;
    const std::string path = dir.path + "/settings.json";
    // a settings file written before the kids mode existed: the build decides, the file cannot turn a kids app off
    REQUIRE(core::writeFileAtomic(path, R"({"volume": 40, "maxHeight": 720})"));
    const Settings loaded = loadSettings(path);
    CHECK(loaded.kidsMode == Settings().kidsMode);
    CHECK(loaded.volume == 40);
    CHECK(loaded.maxHeight == 720);
#ifdef PLAYTUBE_KIDS
    CHECK(loaded.kidsMode);
#else
    CHECK_FALSE(loaded.kidsMode);
#endif
    // and once the file says so, it is what comes back
    Settings off = loaded;
    off.kidsMode = false;
    REQUIRE(saveSettings(path, off));
    CHECK_FALSE(loadSettings(path).kidsMode);
}

TEST_CASE("the content setting: each band round-trips through the settings") {
    for (const youtube::KidsBand band :
         {youtube::KidsBand::Preschool, youtube::KidsBand::Younger, youtube::KidsBand::Older}) {
        Settings settings;
        settings.kidsBand = kidsBandId(band);
        CHECK(kidsBandOf(settings) == band);
        // and the settings' id read back gives the id it was saved with
        CHECK(std::string(kidsBandId(settings.kidsBand)) == settings.kidsBand);
    }
    Settings settings;
    CHECK(settings.kidsBand == "younger");  // the default
    CHECK(kidsBandOf(settings) == youtube::KidsBand::Younger);
    settings.kidsBand = "garbage";
    CHECK(kidsBandOf(settings) == youtube::KidsBand::Younger);
    CHECK(std::string(kidsBandId("garbage")) == "younger");
}

TEST_CASE("the content setting: the band and the kids mode survive a save and a reload") {
    TempDir dir;
    const std::string path = dir.path + "/settings.json";
    Settings settings;
    settings.kidsMode = true;
    settings.kidsBand = kidsBandId(youtube::KidsBand::Older);
    REQUIRE(kidsSetPin(settings, "2468", "2468") == KidsPinResult::Saved);
    REQUIRE(saveSettings(path, settings));

    const Settings loaded = loadSettings(path);
    CHECK(loaded.kidsMode);
    CHECK(loaded.kidsBand == "older");
    CHECK(kidsBandOf(loaded) == youtube::KidsBand::Older);
    CHECK(kidsPinMatches(loaded, "2468"));
    CHECK_FALSE(kidsPinMatches(loaded, "1357"));

    // the same account's file, another band: the new one is what comes back
    Settings changed = loaded;
    changed.kidsBand = kidsBandId(youtube::KidsBand::Preschool);
    REQUIRE(saveSettings(path, changed));
    CHECK(kidsBandOf(loadSettings(path)) == youtube::KidsBand::Preschool);
}

TEST_CASE("the player's gates: an ordinary video shows the account's row") {
    Settings settings;
    settings.kidsMode = false;  // the ordinary app's screen (the kids build's default is the kids mode's)
    PlayerGatesInput state;
    state.accountSignedIn = true;
    state.live = true;
    state.hasChat = true;
    state.hasChannel = true;
    state.queueSize = 3;

    const PlayerGates gates = playerGates(settings, state);
    CHECK(gates.like);
    CHECK(gates.dislike);
    CHECK(gates.save);
    CHECK(gates.subscribe);
    CHECK(gates.queue);
    CHECK(gates.comments);
    CHECK(gates.chat);
    CHECK(gates.channel);
    CHECK(gates.download);
    CHECK(gates.history);
    CHECK(watchHistoryAllowed(settings, true));
    CHECK_FALSE(kidsPlayer(settings));

    // signed out: nothing of the account
    PlayerGatesInput out = state;
    out.accountSignedIn = false;
    const PlayerGates anonymous = playerGates(settings, out);
    CHECK_FALSE(anonymous.like);
    CHECK_FALSE(anonymous.dislike);
    CHECK_FALSE(anonymous.save);
    CHECK(anonymous.subscribe);  // signed out, the channel is followed on the console (upstream 1.3.0)
    CHECK_FALSE(anonymous.history);
    CHECK(anonymous.comments);  // comments and the queue are not the account's
    CHECK(anonymous.queue);
    CHECK(anonymous.chat);
    CHECK(anonymous.channel);
    CHECK(anonymous.download);

    // a live without chat or channel, an empty queue
    PlayerGatesInput quiet;
    quiet.accountSignedIn = true;
    const PlayerGates quietGates = playerGates(settings, quiet);
    CHECK_FALSE(quietGates.chat);
    CHECK_FALSE(quietGates.channel);
    CHECK_FALSE(quietGates.queue);
    CHECK_FALSE(quietGates.subscribe);

    // history is both the account's and the setting's
    Settings noHistory;
    noHistory.kidsMode = false;
    noHistory.watchHistory = false;
    CHECK_FALSE(playerGates(noHistory, state).history);
    CHECK_FALSE(watchHistoryAllowed(noHistory, true));
    CHECK_FALSE(watchHistoryAllowed(settings, false));
}

TEST_CASE("the player's gates: a video in the kids mode shows nothing of the account") {
    Settings settings;
    settings.kidsMode = true;
    PlayerGatesInput state;
    state.accountSignedIn = true;
    state.live = true;
    state.hasChat = true;
    state.hasChannel = true;
    state.queueSize = 3;

    const PlayerGates gates = playerGates(settings, state);
    CHECK_FALSE(gates.like);
    CHECK_FALSE(gates.dislike);
    CHECK_FALSE(gates.save);
    CHECK_FALSE(gates.subscribe);
    CHECK_FALSE(gates.queue);
    CHECK_FALSE(gates.comments);
    CHECK_FALSE(gates.chat);
    CHECK_FALSE(gates.channel);
    CHECK_FALSE(gates.download);
    CHECK_FALSE(gates.history);
    CHECK_FALSE(watchHistoryAllowed(settings, true));
    CHECK(kidsPlayer(settings));  // the kids clients, its page, its related videos

    // even with no account, nothing of the chat nor of the comments comes back
    PlayerGatesInput anonymous;
    const PlayerGates out = playerGates(settings, anonymous);
    CHECK_FALSE(out.comments);
    CHECK_FALSE(out.chat);
    CHECK_FALSE(out.history);
}

TEST_CASE("the kids mode keeps nothing of a child's watching, nor follows anything, in the console's library") {
    app::AppSession session(net::HttpConfig{});
    session.settings().kidsMode = true;
    session.settings().localHistory = true;
    youtube::Video video;
    video.id = "abcdefghijk";
    video.title = "A cartoon";
    session.rememberWatched(video);
    CHECK(session.library().watched().empty());
    app::LocalChannel channel;
    channel.id = "UCabcdefghijklmnopqrstuv";
    channel.name = "A channel";
    CHECK_FALSE(session.followLocally(channel, true));
    CHECK(session.library().channels().empty());

    // the ordinary app still keeps its console library
    session.settings().kidsMode = false;
    session.rememberWatched(video);
    CHECK(session.library().watched().size() == 1);
    CHECK(session.followLocally(channel, true));
    CHECK(session.library().follows(channel.id));
}

TEST_CASE("the kids first-launch setup never offers a Google account nor the home's topics") {
    CHECK(setupPageCount(false) == 4);
    CHECK(setupPageCount(true) == 2);
    CHECK(setupPageStep(false, 0) == 0);
    CHECK(setupPageStep(false, 3) == 3);
    CHECK(setupPageStep(true, 0) == 0);  // the language
    CHECK(setupPageStep(true, 1) == 3);  // the choices, never the account (1) nor the topics (2)
    CHECK(setupNextStep(true, 0) == 3);
    CHECK(setupPreviousStep(true, 3) == 0);
    CHECK(setupNextStep(false, 0) == 1);  // the ordinary app keeps its account page
    CHECK(setupPreviousStep(false, 1) == 0);
}

TEST_CASE("the kids mode never opens an ordinary tab, even when it is asked for") {
    test::Shell shell;
    shell.session.settings().kidsMode = true;
    for (const app::Tab tab : {app::Tab::Home, app::Tab::Search, app::Tab::Subscriptions, app::Tab::Channels,
                               app::Tab::Library, app::Tab::Downloads, app::Tab::Settings}) {
        CAPTURE(static_cast<int>(tab));
        shell.application->replace(app::makeTab(shell.session, tab));
        shell.frames(3);
        CHECK(test::shows(*shell.application, ui::tr("kids.title")));
        CHECK_FALSE(test::shows(*shell.application, "Downloads"));
        CHECK_FALSE(test::shows(*shell.application, "Sign in"));
    }
}
