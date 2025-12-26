#pragma once

#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace modperc {

/**
 * A single vibrating mode with frequency, amplitude, damping
 * Represents one partial in the modal synthesis
 */
struct Mode {
    float frequency = 440.0f;    // Hz
    float amplitude = 1.0f;      // 0-1 (relative to fundamental)
    float damping = 1.0f;        // decay rate (1/s)
    float phase = 0.0f;          // radians (state)
    float energy = 0.0f;         // current energy

    // Process a single sample
    inline float process(float dt) {
        if (energy < 1e-6f) return 0.0f;
        phase += 2.0f * static_cast<float>(M_PI) * frequency * dt;
        // Keep phase in bounds to prevent precision loss
        if (phase > 2.0f * static_cast<float>(M_PI)) {
            phase -= 2.0f * static_cast<float>(M_PI);
        }
        energy *= std::exp(-damping * dt);
        return amplitude * energy * std::sin(phase);
    }

    // Excite the mode
    inline void excite(float force) {
        energy += force * amplitude;
        if (energy > 2.0f) energy = 2.0f;  // Prevent runaway
    }

    // Reset state
    inline void reset() {
        phase = 0.0f;
        energy = 0.0f;
    }
};

} // namespace modperc
