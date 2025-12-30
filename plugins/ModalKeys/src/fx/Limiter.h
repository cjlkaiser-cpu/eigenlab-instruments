#pragma once
#include <cmath>
#include <algorithm>

namespace modalkeys {

class Limiter {
public:
    void prepare(float sampleRate) {
        this->sampleRate = sampleRate;
        envelope = 0.0f;
    }

    void process(float& left, float& right) {
        float input = std::max(std::abs(left), std::abs(right));

        // Attack/release envelope follower
        if (input > envelope) {
            envelope = attackCoeff * (envelope - input) + input;
        } else {
            envelope = releaseCoeff * (envelope - input) + input;
        }

        // Calculate gain reduction
        float gain = 1.0f;
        if (envelope > threshold) {
            gain = threshold / envelope;
        }

        // Apply gain
        left *= gain;
        right *= gain;

        // Final hard clip for safety
        left = std::clamp(left, -1.0f, 1.0f);
        right = std::clamp(right, -1.0f, 1.0f);
    }

private:
    float sampleRate = 44100.0f;
    float envelope = 0.0f;
    float threshold = 0.95f;
    float attackCoeff = 0.9f;      // Fast attack
    float releaseCoeff = 0.9995f;  // Slow release
};

} // namespace modalkeys
