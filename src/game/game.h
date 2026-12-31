#pragma once

#include "engine/input.h"
#include "engine/math/vec2.h"

// Phase 0 "game": one square you can move around an arena.
//
// The point is to exercise the engine pieces (loop, input, Vec2) and to have
// something on screen that makes interpolation and frame-rate independence
// visible. Entities, a camera and a proper renderer arrive in Phase 1.
class Game {
public:
    static constexpr int kArenaWidth = 960;
    static constexpr int kArenaHeight = 540;

    Game();

    // Advance the simulation by exactly dt seconds. Called by the fixed loop.
    void update(const Input& input, float dt);

    // Draw the world. alpha (0..1) blends the previous and current tick.
    void render(float alpha) const;

    Vec2 playerPosition() const { return player_.pos; }
    Vec2 playerVelocity() const { return player_.vel; }

private:
    struct Player {
        Vec2 pos;
        Vec2 prevPos; // position at the start of the last tick, for interpolation
        Vec2 vel;
        float size = 32.0f;
    };

    Player player_;
};
