#pragma once
#include <cmath>

namespace membrane {

class Limiter {
public:
    void setThreshold(float thresholdDb) {
        threshold = std::pow(10.0f, thresholdDb / 20.0f);
    }

    void setRelease(float releaseMs, float sampleRate) {
        releaseCoeff = std::exp(-1.0f / (releaseMs * 0.001f * sampleRate));
    }

    float process(float input) {
        float absInput = std::abs(input);

        // Envelope follower
        if (absInput > envelope) {
            envelope = absInput;
        } else {
            envelope = envelope * releaseCoeff + absInput * (1.0f - releaseCoeff);
        }

        // Soft-knee limiting with tanh
        if (envelope > threshold) {
            float gain = threshold / envelope;
            return std::tanh(input * gain * 1.5f);
        }

        return std::tanh(input);
    }

    void reset() {
        envelope = 0.0f;
    }

private:
    float threshold = 0.9f;
    float releaseCoeff = 0.9995f;
    float envelope = 0.0f;
};

} // namespace membrane
