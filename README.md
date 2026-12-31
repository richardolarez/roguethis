# roguethis

A short real-time, top-down action roguelite, built from scratch in C++ as a
way to learn how game engines and physics engines work.

[raylib](https://www.raylib.com/) provides the window, input and drawing,
and nothing else. The game loop, math, physics, collision, AI and procedural
generation are all written in this repo.

## Building on macOS

One-time setup:

```bash
xcode-select --install
```

```bash
brew install cmake
```

Build and run (the first configure downloads and compiles raylib, which takes
a minute or two):

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
```

```bash
cmake --build build
```

```bash
./build/roguethis
```

After you edit code, only the `cmake --build build` and run steps are needed.

Debug builds turn on AddressSanitizer and UndefinedBehaviorSanitizer, so
memory bugs stop the program with a report pointing at the bad line. For a
fast build without them, use `-DCMAKE_BUILD_TYPE=Release` and a different
build folder, such as `build-release`.

## Controls

| Key | Action |
| --- | --- |
| WASD / arrow keys | Move |
| F1 | Toggle debug overlay |
| F2 | Toggle render interpolation |
| F3 | Switch tick rate between 60 Hz and 10 Hz |
| Esc | Quit |

Try F3 (10 Hz ticks), then F2. With interpolation off, the square visibly
jumps 10 times a second. With it on, it looks smooth, even though the
simulation runs just as rarely. That's the fixed-timestep loop at work.

## Code layout

```
src/
  main.cpp            the game loop, written out step by step
  engine/             reusable engine code; knows nothing about this game
    loop.h/.cpp       fixed-timestep loop
    input.h/.cpp      action-based input (held / pressed / released)
    math/vec2.h       2D vector math
  game/               this game specifically
    game.h/.cpp       Phase 0: a square in an arena
```

## Roadmap

- [x] **Phase 0: foundations.** Fixed-timestep loop, input, Vec2, a moving square
- [ ] **Phase 1: entities and rendering.** Entities in contiguous arrays (toward a light ECS), camera, renderer
- [ ] **Phase 2: physics.** Integration, AABB and circle collision, impulse response, tilemap collision, spatial hash broadphase, collision layers
- [ ] **Phase 3: procedural generation.** Seeded RNG, BSP or room-and-corridor dungeons, cellular-automata caves
- [ ] **Phase 4: combat and AI.** Projectiles, hitboxes, knockback, state-machine enemies, A* pathfinding, a boss
- [ ] **Phase 5: the roguelike loop.** Game states, permadeath, items, three floors
- [ ] **Phase 6: polish.** Particles, screen shake, hit-pause, audio, debug drawing, profiling

## Reading list

- *Game Programming Patterns*, Robert Nystrom (free online)
- "Fix Your Timestep!", Glenn Fiedler
- Red Blob Games (Amit Patel): grids, pathfinding, procedural generation
- Erin Catto's GDC talks and Box2D Lite
- *Real-Time Collision Detection*, Christer Ericson
