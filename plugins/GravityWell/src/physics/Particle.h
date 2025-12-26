#pragma once
#include <cmath>

namespace gravwell {

struct Vec2 {
    float x = 0.0f, y = 0.0f;

    Vec2 operator+(const Vec2& o) const { return {x + o.x, y + o.y}; }
    Vec2 operator-(const Vec2& o) const { return {x - o.x, y - o.y}; }
    Vec2 operator*(float s) const { return {x * s, y * s}; }
    float length() const { return std::sqrt(x * x + y * y); }
    Vec2 normalized() const {
        float l = length();
        return l > 0.0001f ? Vec2{x/l, y/l} : Vec2{0, 0};
    }
};

struct Particle {
    Vec2 position{0.0f, 0.0f};
    Vec2 velocity{0.0f, 0.0f};
    float mass = 1.0f;
    bool active = true;

    // Trail for visualization
    static constexpr int TRAIL_LENGTH = 64;
    Vec2 trail[TRAIL_LENGTH];
    int trailIndex = 0;

    void updateTrail() {
        trail[trailIndex] = position;
        trailIndex = (trailIndex + 1) % TRAIL_LENGTH;
    }
};

} // namespace gravwell
