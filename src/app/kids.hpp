#pragma once

#include <cstddef>
#include <string>

#include "app/settings.hpp"
#include "youtube/client.hpp"

namespace playtube::app {

// The kids mode: YouTube Kids' own API (no account, no watch history), with a content setting a grown-up picks
// and a parent code to leave it. Each PS4 account keeps its own settings, so a console's child account stays in
// the kids mode and its parent account does not.

// The content setting the settings keep ("preschool", "younger", "older"; anything else: younger).
youtube::KidsBand kidsBandOf(const Settings& settings);
// The settings' id of a content setting.
const char* kidsBandId(youtube::KidsBand band);
// The settings id of a content setting as read from settings.json (unknown: "younger").
const char* kidsBandId(const std::string& settingsValue);

// The parent code's hash kept in settings: the SHA-256 (lower-case hex) of "playtube-kids-pin:" + the code.
std::string kidsPinHash(const std::string& pin);
// Whether `pin` is the settings' parent code (false while none is set).
bool kidsPinMatches(const Settings& settings, const std::string& pin);
// 4 to 8 digits.
bool validKidsPin(const std::string& pin);

// What became of a parent code a grown-up typed.
enum class KidsPinResult {
    Saved,     // the code (4 to 8 digits, confirmed) is now the parent code
    Cleared,   // no code: the kids settings open without one
    Invalid,   // not 4 to 8 digits
    Mismatch,  // the confirmation differs from the code
};

// Sets the parent code (its hash only, the code itself is never kept) or clears it: an empty code and confirmation
// clear it, a code that its confirmation differs from or that is not 4 to 8 digits changes nothing.
KidsPinResult kidsSetPin(Settings& settings, const std::string& pin, const std::string& confirm);
// The message key that tells a grown-up what became of their code.
const char* kidsPinMessage(KidsPinResult result);

// What the player may show for a video, given the account, the video and the queue.
struct PlayerGates {
    bool like = false;
    bool dislike = false;
    bool save = false;
    bool subscribe = false;
    bool queue = false;
    bool comments = false;
    bool chat = false;
    bool channel = false;
    bool download = false;  // the video may be kept on the console
    bool history = false;  // the video's progress goes into the account's YouTube history
};

// The video's state the gates depend on (the streams and the video's page tell).
struct PlayerGatesInput {
    bool accountSignedIn = false;
    bool live = false;
    bool hasChat = false;
    bool hasChannel = false;
    std::size_t queueSize = 0;
};

// The gates of a video: the kids mode shows nothing of the account, of the queue, of the comments nor of the chat.
PlayerGates playerGates(const Settings& settings, const PlayerGatesInput& input);
// Whether the video's progress may go into the account's history (signed in, wanted, and not in the kids mode).
bool watchHistoryAllowed(const Settings& settings, bool accountSignedIn);
// Whether the player asks YouTube Kids for this video (its streams, its page, its related videos).
bool kidsPlayer(const Settings& settings);

// The first-launch setup's pages: the ordinary app's four (language, account, topics, choices), the kids app's two
// (language, choices). The kids app never offers a Google account nor the home's topics, which do not apply to it.
int setupPageCount(bool kidsMode);
// The page's step from its place among the dots (0 for the ordinary setup; the kids setup's second page is "choices").
int setupPageStep(bool kidsMode, int shown);
// The step after / before `step` (`step` is a step, not a place among the dots). The kids setup never lands on the
// account, topics or home pages.
int setupNextStep(bool kidsMode, int step);
int setupPreviousStep(bool kidsMode, int step);

}  // namespace playtube::app
