#pragma once

#include <array>
#include <cstddef>
#include <vector>

// Game code asks about *actions* ("is MoveUp held?"), never about raw keys.
// That way rebinding keys, supporting several keys per action, or adding a
// gamepad later only touches this file.
enum class Action {
    MoveUp,
    MoveDown,
    MoveLeft,
    MoveRight,
    Count // keep last: the number of actions
};

// Tracks three states per action:
//   held     - the key is down right now
//   pressed  - it went down since the last simulation tick
//   released - it went up since the last simulation tick
//
// WHY "SINCE THE LAST TICK" AND NOT "THIS FRAME"?
// With a fixed timestep (see loop.h) a frame can run zero ticks. If "pressed"
// only lasted one frame, a quick tap during a zero-tick frame would never be
// seen by the game. So edges stay set until a tick has had a chance to read
// them, and endTick() clears them afterwards.
class Input {
public:
    Input(); // sets up default bindings (WASD + arrow keys)

    // Adds a key (a raylib KEY_* code) to an action. Several keys per action
    // are allowed.
    void bind(Action action, int key);

    // Read the keyboard. Call once per frame, before running ticks.
    void poll();

    // Call after each simulation tick.
    void endTick();

    bool held(Action a) const { return state(a).held; }
    bool pressed(Action a) const { return state(a).pressed; }
    bool released(Action a) const { return state(a).released; }

private:
    struct ActionState {
        std::vector<int> keys;
        bool held = false;
        bool pressed = false;
        bool released = false;
    };

    const ActionState& state(Action a) const { return actions_[static_cast<std::size_t>(a)]; }
    ActionState& state(Action a) { return actions_[static_cast<std::size_t>(a)]; }

    std::array<ActionState, static_cast<std::size_t>(Action::Count)> actions_;
};
