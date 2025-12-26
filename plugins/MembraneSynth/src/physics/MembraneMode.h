#pragma once
#include <cmath>

namespace membrane {

// Single modal resonator for membrane synthesis
struct MembraneMode {
    float frequency = 440.0f;      // Hz
    float amplitude = 1.0f;        // Strike-position dependent
    float damping = 0.5f;          // Decay rate
    float phase = 0.0f;            // Current phase
    float energy = 0.0f;           // Current energy

    int m = 0;  // Azimuthal mode number
    int n = 0;  // Radial mode number

    inline float process(float dt) {
        if (energy < 1e-7f) return 0.0f;

        phase += 2.0f * 3.14159f * frequency * dt;
        if (phase > 6.28318f) phase -= 6.28318f;

        energy *= std::exp(-damping * dt);

        return amplitude * energy * std::sin(phase);
    }

    inline void excite(float force) {
        energy += force * std::abs(amplitude);
        if (energy > 2.0f) energy = 2.0f;
    }

    inline void reset() {
        phase = 0.0f;
        energy = 0.0f;
    }
};

} // namespace membrane
