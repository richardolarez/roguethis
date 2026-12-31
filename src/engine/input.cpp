#include "engine/input.h"

#include <raylib.h>

Input::Input() {
    bind(Action::MoveUp, KEY_W);
    bind(Action::MoveUp, KEY_UP);
    bind(Action::MoveDown, KEY_S);
    bind(Action::MoveDown, KEY_DOWN);
    bind(Action::MoveLeft, KEY_A);
    bind(Action::MoveLeft, KEY_LEFT);
    bind(Action::MoveRight, KEY_D);
    bind(Action::MoveRight, KEY_RIGHT);
}

void Input::bind(Action action, int key) {
    state(action).keys.push_back(key);
}

void Input::poll() {
    for (ActionState& s : actions_) {
        s.held = false;
        for (int key : s.keys) {
            s.held = s.held || IsKeyDown(key);
            // raylib queues key events, so IsKeyPressed catches a tap even
            // if the key was pressed and released within one frame. We OR
            // into the flag so it stays set until endTick().
            s.pressed = s.pressed || IsKeyPressed(key);
            s.released = s.released || IsKeyReleased(key);
        }
    }
}

void Input::endTick() {
    for (ActionState& s : actions_) {
        s.pressed = false;
        s.released = false;
    }
}
