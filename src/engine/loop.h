#pragma once

// Fixed-timestep game loop ("Fix Your Timestep!", Glenn Fiedler).
//
// THE PROBLEM
// Frames take different amounts of time. If you update the game once per
// frame with whatever time passed (a "variable timestep"), the simulation
// behaves differently on different machines: physics can explode on a slow
// frame, collisions get missed, and results aren't reproducible.
//
// THE FIX
// Real time is poured into an "accumulator". The simulation is then advanced
// in fixed-size steps (e.g. exactly 1/60 s) for as long as the accumulator
// holds at least one step's worth of time. Leftover time carries over to the
// next frame. So:
//   - a fast frame may run 0 simulation ticks,
//   - a slow frame may run 2 or 3,
//   - but every tick uses the same dt, so the game behaves identically
//     everywhere.
//
// SMOOTH RENDERING
// Because ticks and frames don't line up, we usually draw *between* two
// simulation states. alpha() says how far we are into the next tick (0..1),
// and the renderer blends the previous and current state by that amount.
// Press F2 in the game to turn this off and see the stutter it hides.
//
// Usage (see main.cpp):
//     timestep.beginFrame(now);
//     while (timestep.shouldTick()) update(timestep.dt());
//     render(timestep.alpha());
class FixedTimestep {
public:
    explicit FixedTimestep(double ticksPerSecond);

    void setTickRate(double ticksPerSecond);
    double tickRate() const { return 1.0 / dt_; }

    // Seconds of game time per tick. Constant between setTickRate calls.
    double dt() const { return dt_; }

    // Call once per frame with the current time in seconds.
    void beginFrame(double now);

    // Returns true (and consumes one dt) while a tick is due.
    bool shouldTick();

    // How far between the last tick and the next one we are, from 0 to 1.
    double alpha() const { return accumulator_ / dt_; }

    // Ticks run during the current frame. Handy for the debug overlay.
    int ticksThisFrame() const { return ticksThisFrame_; }

private:
    double dt_;
    double accumulator_ = 0.0;
    double lastTime_ = -1.0;
    int ticksThisFrame_ = 0;
};
