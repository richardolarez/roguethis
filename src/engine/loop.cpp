#include "engine/loop.h"

#include <algorithm>

namespace {
// If a single frame takes longer than this (e.g. you dragged the window or hit
// a breakpoint), we pretend it took only this long. Without a cap, a long
// stall queues up hundreds of ticks; running them makes the next frame slow
// too, which queues even more ticks, and the game never catches up. That
// feedback loop is called the "spiral of death".
constexpr double kMaxFrameTime = 0.25;
} // namespace

FixedTimestep::FixedTimestep(double ticksPerSecond) : dt_(1.0 / ticksPerSecond) {}

void FixedTimestep::setTickRate(double ticksPerSecond) {
    dt_ = 1.0 / ticksPerSecond;
    accumulator_ = std::min(accumulator_, dt_);
}

void FixedTimestep::beginFrame(double now) {
    if (lastTime_ < 0.0) lastTime_ = now; // first frame: no elapsed time yet
    double frameTime = std::min(now - lastTime_, kMaxFrameTime);
    lastTime_ = now;
    accumulator_ += frameTime;
    ticksThisFrame_ = 0;
}

bool FixedTimestep::shouldTick() {
    if (accumulator_ < dt_) return false;
    accumulator_ -= dt_;
    ++ticksThisFrame_;
    return true;
}
