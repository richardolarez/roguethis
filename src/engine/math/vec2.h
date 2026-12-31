#pragma once

#include <cmath>

// A 2D vector: the most-used type in any 2D engine. Positions, velocities,
// forces, directions and sizes are all Vec2s.
//
// We write our own instead of using raylib's Vector2 so the engine doesn't
// depend on the platform library, and so you know exactly what every
// operation does. It's a plain struct of two floats: cheap to copy, so it is
// passed by value everywhere.
struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;

    constexpr Vec2() = default;
    constexpr Vec2(float x_, float y_) : x(x_), y(y_) {}

    // --- arithmetic ---------------------------------------------------------
    constexpr Vec2 operator+(Vec2 o) const { return {x + o.x, y + o.y}; }
    constexpr Vec2 operator-(Vec2 o) const { return {x - o.x, y - o.y}; }
    constexpr Vec2 operator*(float s) const { return {x * s, y * s}; }
    constexpr Vec2 operator/(float s) const { return {x / s, y / s}; }
    constexpr Vec2 operator-() const { return {-x, -y}; }

    constexpr Vec2& operator+=(Vec2 o) { x += o.x; y += o.y; return *this; }
    constexpr Vec2& operator-=(Vec2 o) { x -= o.x; y -= o.y; return *this; }
    constexpr Vec2& operator*=(float s) { x *= s; y *= s; return *this; }
    constexpr Vec2& operator/=(float s) { x /= s; y /= s; return *this; }

    // --- geometry -----------------------------------------------------------

    // Squared length. Prefer this for comparisons ("is it closer than r?" ->
    // lengthSq() < r*r) because it avoids a square root.
    constexpr float lengthSq() const { return x * x + y * y; }
    float length() const { return std::sqrt(lengthSq()); }

    // Unit-length vector pointing the same way. Returns zero for a zero
    // vector instead of dividing by zero (which would produce NaNs that then
    // spread through every calculation they touch).
    Vec2 normalized() const {
        float len = length();
        return len > 1e-6f ? *this / len : Vec2{};
    }
};

constexpr Vec2 operator*(float s, Vec2 v) { return v * s; }

// Dot product: |a||b|cos(angle). Positive when a and b point the same general
// way, zero when perpendicular, negative when opposite. Collision response in
// Phase 2 is built almost entirely on this.
constexpr float dot(Vec2 a, Vec2 b) { return a.x * b.x + a.y * b.y; }

// Linear interpolation: t=0 gives a, t=1 gives b, t=0.5 the midpoint.
constexpr Vec2 lerp(Vec2 a, Vec2 b, float t) { return a + (b - a) * t; }
