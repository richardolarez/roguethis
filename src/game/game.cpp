#include "game/game.h"

#include <algorithm>

#include <raylib.h>

namespace {
// Movement tuning. Change these and rebuild to feel the difference.
constexpr float kAcceleration = 3000.0f; // pixels/s^2 while a key is held
constexpr float kFriction = 10.0f;       // fraction of velocity lost per second
constexpr float kGridSpacing = 48.0f;

Vector2 toRay(Vec2 v) { return {v.x, v.y}; }
} // namespace

Game::Game() {
    player_.pos = {kArenaWidth / 2.0f, kArenaHeight / 2.0f};
    player_.prevPos = player_.pos;
}

void Game::update(const Input& input, float dt) {
    player_.prevPos = player_.pos;

    // 1. Turn input into a direction.
    Vec2 dir;
    if (input.held(Action::MoveUp)) dir.y -= 1.0f; // screen y grows downward
    if (input.held(Action::MoveDown)) dir.y += 1.0f;
    if (input.held(Action::MoveLeft)) dir.x -= 1.0f;
    if (input.held(Action::MoveRight)) dir.x += 1.0f;
    // Without normalizing, (1, 1) has length ~1.41, so diagonal movement
    // would be 41% faster than straight movement.
    dir = dir.normalized();

    // 2. Integrate. This is "semi-implicit Euler", the integrator most game
    // physics engines use: update velocity first, then move using the *new*
    // velocity. It's simple and much more stable than updating position
    // first. Phase 2 digs into why.
    Vec2 accel = dir * kAcceleration - player_.vel * kFriction;
    player_.vel += accel * dt;
    player_.pos += player_.vel * dt;

    // 3. Keep the player inside the arena. (A placeholder for real collision,
    // which is what Phase 2 is about.)
    float half = player_.size / 2.0f;
    float clampedX = std::clamp(player_.pos.x, half, kArenaWidth - half);
    float clampedY = std::clamp(player_.pos.y, half, kArenaHeight - half);
    if (clampedX != player_.pos.x) player_.vel.x = 0.0f;
    if (clampedY != player_.pos.y) player_.vel.y = 0.0f;
    player_.pos = {clampedX, clampedY};
}

void Game::render(float alpha) const {
    // Background grid, so motion is easy to see.
    for (float x = 0; x <= kArenaWidth; x += kGridSpacing)
        DrawLineV({x, 0}, {x, static_cast<float>(kArenaHeight)}, Color{40, 44, 52, 255});
    for (float y = 0; y <= kArenaHeight; y += kGridSpacing)
        DrawLineV({0, y}, {static_cast<float>(kArenaWidth), y}, Color{40, 44, 52, 255});

    // Draw the player between its previous and current tick positions.
    Vec2 drawPos = lerp(player_.prevPos, player_.pos, alpha);
    Vec2 topLeft = drawPos - Vec2{player_.size, player_.size} / 2.0f;
    DrawRectangleV(toRay(topLeft), toRay({player_.size, player_.size}), Color{230, 180, 80, 255});
}
