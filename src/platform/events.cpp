#include "platform/events.hpp"

#include <cstdlib>

namespace playtube::platform {

namespace {

std::optional<Action> fromKey(SDL_Keycode key) {
    switch (key) {
    case SDLK_UP:
        return Action::Up;
    case SDLK_DOWN:
        return Action::Down;
    case SDLK_LEFT:
        return Action::Left;
    case SDLK_RIGHT:
        return Action::Right;
    case SDLK_RETURN:
    case SDLK_KP_ENTER:
        return Action::Confirm;
    case SDLK_ESCAPE:
    case SDLK_BACKSPACE:
        return Action::Back;
    case SDLK_t:
        return Action::Options;
    case SDLK_x:
        return Action::Context;
    case SDLK_q:
        return Action::L1;
    case SDLK_e:
        return Action::R1;
    case SDLK_1:
        return Action::L2;
    case SDLK_3:
        return Action::R2;
    case SDLK_m:
        return Action::Menu;
    case SDLK_r:
        return Action::Touchpad;
    default:
        return std::nullopt;
    }
}

std::optional<Action> fromButton(Uint8 button) {
    switch (button) {
    case SDL_CONTROLLER_BUTTON_DPAD_UP:
        return Action::Up;
    case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
        return Action::Down;
    case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
        return Action::Left;
    case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:
        return Action::Right;
    case SDL_CONTROLLER_BUTTON_A:
        return Action::Confirm;
    case SDL_CONTROLLER_BUTTON_B:
        return Action::Back;
    case SDL_CONTROLLER_BUTTON_Y:
        return Action::Options;
    case SDL_CONTROLLER_BUTTON_X:
        return Action::Context;
    case SDL_CONTROLLER_BUTTON_LEFTSHOULDER:
        return Action::L1;
    case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER:
        return Action::R1;
    case SDL_CONTROLLER_BUTTON_START:
        return Action::Menu;
    case SDL_CONTROLLER_BUTTON_TOUCHPAD:
        return Action::Touchpad;
    default:
        return std::nullopt;
    }
}

std::optional<Event> make(Event::Type type, std::optional<Action> action) {
    if (!action) {
        return std::nullopt;
    }
    return actionEvent(type, *action);
}

}  // namespace

Event actionEvent(Event::Type type, Action action) {
    Event event;
    event.type = type;
    event.action = action;
    return event;
}

std::optional<Event> EventTranslator::translate(const SDL_Event& event) {
    if (const auto ready = drain()) {
        return ready;
    }
    if (textMode_) {
        if (event.type == SDL_TEXTINPUT) {
            Event text;
            text.type = Event::Type::Text;
            text.text = event.text.text;
            return text;
        }
        if (event.type == SDL_KEYDOWN || event.type == SDL_KEYUP) {
            const SDL_Keycode sym = event.key.keysym.sym;
            if (sym == SDLK_BACKSPACE) {
                if (event.type == SDL_KEYDOWN) {
                    Event erase;
                    erase.type = Event::Type::EditDelete;
                    return erase;
                }
                return std::nullopt;
            }
            const bool editingKey = sym == SDLK_RETURN || sym == SDLK_KP_ENTER || sym == SDLK_ESCAPE ||
                                    sym == SDLK_LEFT || sym == SDLK_RIGHT || sym == SDLK_UP || sym == SDLK_DOWN;
            if (!editingKey) {
                return std::nullopt;
            }
        }
    }
    switch (event.type) {
    case SDL_QUIT:
        return actionEvent(Event::Type::Quit, Action::Confirm);
    case SDL_KEYDOWN:
        if (event.key.repeat != 0) {
            return std::nullopt;
        }
        return make(Event::Type::ActionDown, fromKey(event.key.keysym.sym));
    case SDL_KEYUP:
        return make(Event::Type::ActionUp, fromKey(event.key.keysym.sym));
    case SDL_CONTROLLERBUTTONDOWN:
        return make(Event::Type::ActionDown, fromButton(event.cbutton.button));
    case SDL_CONTROLLERBUTTONUP:
        return make(Event::Type::ActionUp, fromButton(event.cbutton.button));
    case SDL_CONTROLLERAXISMOTION:
        switch (event.caxis.axis) {
        case SDL_CONTROLLER_AXIS_TRIGGERLEFT:
            return trigger(l2Down_, Action::L2, event.caxis.value);
        case SDL_CONTROLLER_AXIS_TRIGGERRIGHT:
            return trigger(r2Down_, Action::R2, event.caxis.value);
        case SDL_CONTROLLER_AXIS_LEFTX:
            stickX_ = event.caxis.value;
            return stick();
        case SDL_CONTROLLER_AXIS_LEFTY:
            stickY_ = event.caxis.value;
            return stick();
        default:
            return std::nullopt;
        }
    default:
        return std::nullopt;
    }
}

// The left stick as the d-pad: its dominant axis presses a direction past half its range and lets it go under a
// third (upstream's thresholds, which survived a console), so it neither chatters at the edge nor fights the D-pad.
std::optional<Event> EventTranslator::stick() {
    constexpr int kPress = 16384;    // half the range
    constexpr int kRelease = 10923;  // a third
    constexpr int kSwitch = 8192;    // how much stronger the other axis must be to take over: a quarter
    const int ax = std::abs(stickX_);
    const int ay = std::abs(stickY_);
    const bool horizontal = ax >= ay;  // an exact diagonal (rare) counts as horizontal
    const int strength = horizontal ? ax : ay;
    const Action towards = horizontal ? (stickX_ < 0 ? Action::Left : Action::Right)
                                      : (stickY_ < 0 ? Action::Up : Action::Down);
    bool reversed = false;
    if (stickHeld_) {
        const bool heldHorizontal = *stickHeld_ == Action::Left || *stickHeld_ == Action::Right;
        const int own = *stickHeld_ == Action::Left    ? -stickX_
                        : *stickHeld_ == Action::Right ? stickX_
                        : *stickHeld_ == Action::Up    ? -stickY_
                                                       : stickY_;
        const int other = heldHorizontal ? ay : ax;
        if (own < kRelease) {
            // A reversal is unambiguous (a stick springing back does not cross the centre past the press threshold):
            // the direction pressed the other way is followed at once.
            const bool opposite = (*stickHeld_ == Action::Left && towards == Action::Right) ||
                                  (*stickHeld_ == Action::Right && towards == Action::Left) ||
                                  (*stickHeld_ == Action::Up && towards == Action::Down) ||
                                  (*stickHeld_ == Action::Down && towards == Action::Up);
            reversed = opposite && strength > kPress;
            // Let go otherwise: the two axes of a stick springing back do not arrive together, so the one still out
            // must not press on its way home. Nothing is pressed again before the stick has been near the centre.
            pending_.push_back(actionEvent(Event::Type::ActionUp, *stickHeld_));
            stickHeld_.reset();
            stickArmed_ = false;
        } else if (other > own + kSwitch) {
            // turned to another direction while pushed: that one takes over (released, then pressed)
            pending_.push_back(actionEvent(Event::Type::ActionUp, *stickHeld_));
            stickHeld_.reset();
        }
        // else: held for as long as its own axis stays pushed, so a stick near a diagonal does not flicker
    }
    if (strength < kPress) {
        stickArmed_ = true;
    }
    if (!stickHeld_ && (stickArmed_ || reversed) && strength > kPress) {
        stickHeld_ = towards;
        pending_.push_back(actionEvent(Event::Type::ActionDown, towards));
    }
    return drain();
}

std::optional<Event> EventTranslator::takePending() { return drain(); }

std::optional<Event> EventTranslator::drain() {
    if (pending_.empty()) {
        return std::nullopt;
    }
    Event event = pending_.front();
    pending_.pop_front();
    return event;
}

std::optional<Event> EventTranslator::trigger(bool& down, Action action, int value) {
    if (!down && value > 16000) {
        down = true;
        return actionEvent(Event::Type::ActionDown, action);
    }
    if (down && value < 8000) {
        down = false;
        return actionEvent(Event::Type::ActionUp, action);
    }
    return std::nullopt;
}

}  // namespace playtube::platform
