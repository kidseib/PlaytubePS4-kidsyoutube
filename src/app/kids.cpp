#include "app/kids.hpp"

#include <cstdint>
#include <cstring>

#include "net/crypto.hpp"

namespace playtube::app {

namespace {

// the parent code's hash is of this and the code: a bare code would be a rainbow table's
constexpr const char kPinPrefix[] = "playtube-kids-pin:";

}  // namespace

youtube::KidsBand kidsBandOf(const Settings& settings) {
    if (settings.kidsBand == "preschool") {
        return youtube::KidsBand::Preschool;
    }
    if (settings.kidsBand == "older") {
        return youtube::KidsBand::Older;
    }
    return youtube::KidsBand::Younger;
}

const char* kidsBandId(youtube::KidsBand band) {
    switch (band) {
        case youtube::KidsBand::Preschool: return "preschool";
        case youtube::KidsBand::Older: return "older";
        case youtube::KidsBand::Younger: break;
    }
    return "younger";
}

const char* kidsBandId(const std::string& settingsValue) {
    if (settingsValue == "preschool" || settingsValue == "older") {
        return settingsValue == "preschool" ? "preschool" : "older";
    }
    return "younger";
}

std::string kidsPinHash(const std::string& pin) {
    net::Sha256Stream stream;
    stream.update(kPinPrefix, std::strlen(kPinPrefix));
    stream.update(pin.data(), pin.size());
    return net::hexLower(stream.finish());
}

bool kidsPinMatches(const Settings& settings, const std::string& pin) {
    return !settings.kidsPin.empty() && pin.size() <= 8 && kidsPinHash(pin) == settings.kidsPin;
}

bool validKidsPin(const std::string& pin) {
    if (pin.size() < 4 || pin.size() > 8) {
        return false;
    }
    for (char c : pin) {
        if (c < '0' || c > '9') {
            return false;
        }
    }
    return true;
}

KidsPinResult kidsSetPin(Settings& settings, const std::string& pin, const std::string& confirm) {
    if (pin.empty() && confirm.empty()) {
        settings.kidsPin.clear();  // no code: the kids settings open without one
        return KidsPinResult::Cleared;
    }
    if (pin != confirm) {
        return KidsPinResult::Mismatch;
    }
    if (!validKidsPin(pin)) {
        return KidsPinResult::Invalid;
    }
    settings.kidsPin = kidsPinHash(pin);
    return KidsPinResult::Saved;
}

const char* kidsPinMessage(KidsPinResult result) {
    switch (result) {
        case KidsPinResult::Saved: return "kids.parents.pin_saved";
        case KidsPinResult::Cleared: return "kids.parents.pin_cleared";
        case KidsPinResult::Mismatch: return "kids.parents.pin_mismatch";
        case KidsPinResult::Invalid: break;
    }
    return "kids.parents.pin_invalid";
}

bool watchHistoryAllowed(const Settings& settings, bool accountSignedIn) {
    return accountSignedIn && settings.watchHistory && !settings.kidsMode;
}

bool kidsPlayer(const Settings& settings) { return settings.kidsMode; }

int setupPageCount(bool kidsMode) { return kidsMode ? 2 : 4; }

int setupPageStep(bool kidsMode, int shown) {
    if (!kidsMode) {
        return shown;
    }
    return shown >= 1 ? 3 : 0;  // the kids setup: language, then the choices (the last page)
}

int setupNextStep(bool kidsMode, int step) { return kidsMode && step == 0 ? 3 : step + 1; }

int setupPreviousStep(bool kidsMode, int step) { return kidsMode && step == 3 ? 0 : step - 1; }

PlayerGates playerGates(const Settings& settings, const PlayerGatesInput& input) {
    const bool kids = settings.kidsMode;  // YouTube Kids: nothing of the account, the queue, the chat nor the comments
    const bool signedIn = input.accountSignedIn && !kids;
    PlayerGates gates;
    gates.channel = input.hasChannel && !kids;
    gates.like = signedIn;
    gates.dislike = signedIn;
    gates.save = signedIn;
    // signed out, the channel is followed on the console only (upstream 1.3.0); the kids mode follows nothing
    gates.subscribe = input.hasChannel && !kids;
    gates.chat = input.live && input.hasChat && !kids;
    gates.comments = !kids;
    gates.queue = input.queueSize > 0 && !kids;
    gates.download = !kids;  // no download, no saved video for a child
    gates.history = watchHistoryAllowed(settings, input.accountSignedIn);
    return gates;
}

}  // namespace playtube::app
