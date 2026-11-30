#pragma once

#include <SDL.h>

#include <deque>
#include <optional>
#include <string>

#include "platform/input.hpp"

namespace playtube::platform {

struct Event {
    enum class Type { ActionDown, ActionUp, Quit, Text, EditDelete };
    Type type = Type::Quit;
    Action action = Action::Confirm;  // ActionDown / ActionUp
    std::string text;                 // Text (UTF-8)
};

Event actionEvent(Event::Type type, Action action);

// SDL event -> Playtube event. Stateful for the analog parts: the triggers (press past 16000, release under 8000) and
// the left stick (its dominant axis past 16000 is a direction, let go under 8000, so it does not chatter at the edge).
// Changing direction takes two events, the old direction released and the new one pressed; takePending() hands over
// the second when one SDL event could only carry the first.
// System key repeat is ignored: KeyRepeat does it the same way on every device.
class EventTranslator {
public:
    std::optional<Event> translate(const SDL_Event& event);

    // An event translate() left over, if any: release of the stick's old direction before the press of the new one.
    std::optional<Event> takePending();

private:
    std::optional<Event> trigger(bool& down, Action action, int value);
    std::optional<Event> stick();
    std::optional<Event> drain();

    bool l2Down_ = false;
    bool r2Down_ = false;
    int stickX_ = 0;
    int stickY_ = 0;
    std::optional<Action> stickAction_;  // the direction the stick holds, until its axis comes back near the centre
    std::deque<Event> pending_;
    bool textMode_ = false;

public:
    // while a text field is edited on Linux: typing gives Text, Backspace gives EditDelete, letter keys no actions
    void setTextMode(bool on) { textMode_ = on; }
};

}  // namespace playtube::platform
