#pragma once
#include "Particle.h"

namespace gravwell {

struct Attractor {
    Vec2 position{0.0f, 0.0f};
    float mass = 100.0f;
    int scaleIndex = 0;  // Which scale degree this represents
    bool active = true;

    // Calculate gravitational force on a particle
    Vec2 forceOn(const Particle& p, float G) const {
        Vec2 dir = position - p.position;
        float dist = dir.length();
        if (dist < 0.1f) dist = 0.1f;  // Prevent singularity
        float forceMag = G * mass * p.mass / (dist * dist);
        return dir.normalized() * forceMag;
    }
};

} // namespace gravwell
