// roguethis - entry point.
//
// This file is the game loop itself, written out in full so you can see every
// step a frame goes through:
//
//   1. Measure time       -> FixedTimestep::beginFrame
//   2. Read input         -> Input::poll
//   3. Simulate           -> Game::update, zero or more times, fixed dt
//   4. Draw               -> Game::render, once, blended by alpha
//
// Debug keys (handled here, outside the simulation):
//   F1  toggle the debug overlay
//   F2  toggle render interpolation
//   F3  switch the tick rate between 60 Hz and 10 Hz

#include <cstdio>

#include <raylib.h>

#include "engine/input.h"
#include "engine/loop.h"
#include "game/game.h"

namespace {
constexpr double kNormalTickRate = 60.0;
constexpr double kSlowTickRate = 10.0;

void drawDebugOverlay(const FixedTimestep& timestep, const Game& game, bool interpolate) {
    char line[128];
    int y = 10;
    auto print = [&](const char* text) {
        DrawText(text, 10, y, 18, RAYWHITE);
        y += 22;
    };

    std::snprintf(line, sizeof line, "FPS: %d", GetFPS());
    print(line);
    std::snprintf(line, sizeof line, "Tick rate: %.0f Hz  (F3 to switch)", timestep.tickRate());
    print(line);
    std::snprintf(line, sizeof line, "Ticks this frame: %d", timestep.ticksThisFrame());
    print(line);
    std::snprintf(line, sizeof line, "Interpolation: %s  (F2)", interpolate ? "on" : "off");
    print(line);
    Vec2 p = game.playerPosition();
    Vec2 v = game.playerVelocity();
    std::snprintf(line, sizeof line, "Pos: (%.0f, %.0f)  Vel: (%.0f, %.0f)", p.x, p.y, v.x, v.y);
    print(line);
    print("WASD / arrows to move, F1 hides this");
}
} // namespace

int main() {
    // VSync caps rendering at the monitor's refresh rate. The simulation
    // rate is set separately by FixedTimestep; the two are independent.
    SetConfigFlags(FLAG_VSYNC_HINT);
    InitWindow(Game::kArenaWidth, Game::kArenaHeight, "roguethis");
    SetExitKey(KEY_ESCAPE);

    FixedTimestep timestep(kNormalTickRate);
    Input input;
    Game game;

    bool showDebug = true;
    bool interpolate = true;

    while (!WindowShouldClose()) {
        // --- 1. time --------------------------------------------------------
        timestep.beginFrame(GetTime());

        // --- 2. input -------------------------------------------------------
        input.poll();
        if (IsKeyPressed(KEY_F1)) showDebug = !showDebug;
        if (IsKeyPressed(KEY_F2)) interpolate = !interpolate;
        if (IsKeyPressed(KEY_F3))
            timestep.setTickRate(timestep.tickRate() > kSlowTickRate ? kSlowTickRate : kNormalTickRate);

        // --- 3. simulate ----------------------------------------------------
        while (timestep.shouldTick()) {
            game.update(input, static_cast<float>(timestep.dt()));
            input.endTick();
        }

        // --- 4. render ------------------------------------------------------
        BeginDrawing();
        ClearBackground(Color{24, 26, 31, 255});
        game.render(interpolate ? static_cast<float>(timestep.alpha()) : 1.0f);
        if (showDebug) drawDebugOverlay(timestep, game, interpolate);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
