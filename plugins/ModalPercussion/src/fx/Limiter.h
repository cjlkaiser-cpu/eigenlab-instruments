#pragma once

#include <cmath>
#include <algorithm>

namespace modperc {

/**
 * Simple soft-knee limiter to prevent clipping
 */
class Limiter {
public:
    Limiter() = default;

    void prepare(double sampleRate, int /*samplesPerBlock*/) {
        // Attack/release in samples
        float attackMs = 1.0f;
        float releaseMs = 100.0f;

        attackCoeff = std::exp(-1.0f / (static_cast<float>(sampleRate) * attackMs / 1000.0f));
        releaseCoeff = std::exp(-1.0f / (static_cast<float>(sampleRate) * releaseMs / 1000.0f));
    }

    void setThreshold(float threshDb) {
        threshold = std::pow(10.0f, threshDb / 20.0f);
    }

    void setMakeupGain(float gainDb) {
        makeupGain = std::pow(10.0f, gainDb / 20.0f);
    }

    void process(float& left, float& right) {
        // Peak detection
        float peak = std::max(std::abs(left), std::abs(right));

        // Envelope follower
        if (peak > envelope) {
            envelope = attackCoeff * envelope + (1.0f - attackCoeff) * peak;
        } else {
            envelope = releaseCoeff * envelope + (1.0f - releaseCoeff) * peak;
        }

        // Calculate gain reduction
        float gain = 1.0f;
        if (envelope > threshold) {
            gain = threshold / envelope;
        }

        // Apply gain
        left *= gain * makeupGain;
        right *= gain * makeupGain;

        // Soft clip (tanh) instead of hard clip
        left = std::tanh(left);
        right = std::tanh(right);
    }

    void reset() {
        envelope = 0.0f;
    }

private:
    float threshold = 0.9f;     // ~-1dB
    float makeupGain = 1.0f;
    float attackCoeff = 0.0f;
    float releaseCoeff = 0.0f;
    float envelope = 0.0f;
};

} // namespace modperc
