#pragma once
#include <cmath>

namespace fluid {

struct Grain {
    bool active = false;
    float phase = 0.0f;
    float frequency = 440.0f;
    float amplitude = 0.5f;
    float pan = 0.5f;  // 0 = left, 1 = right

    int samplesRemaining = 0;
    int totalSamples = 4410;  // ~100ms at 44.1kHz
    int attackSamples = 441;
    int releaseSamples = 882;

    float process(float sampleRate) {
        if (!active || samplesRemaining <= 0) {
            active = false;
            return 0.0f;
        }

        // Envelope
        float env = 1.0f;
        int elapsed = totalSamples - samplesRemaining;
        if (elapsed < attackSamples) {
            env = static_cast<float>(elapsed) / static_cast<float>(attackSamples);
        } else if (samplesRemaining < releaseSamples) {
            env = static_cast<float>(samplesRemaining) / static_cast<float>(releaseSamples);
        }

        // Sine oscillator
        phase += frequency / sampleRate;
        if (phase >= 1.0f) phase -= 1.0f;
        float sample = std::sin(phase * 6.28318f) * amplitude * env;

        samplesRemaining--;
        if (samplesRemaining <= 0) active = false;

        return sample;
    }

    void trigger(float freq, float amp, float panPos, int durationSamples) {
        active = true;
        frequency = freq;
        amplitude = amp;
        pan = panPos;
        totalSamples = durationSamples;
        samplesRemaining = durationSamples;
        attackSamples = durationSamples / 10;
        releaseSamples = durationSamples / 5;
        phase = 0.0f;
    }
};

} // namespace fluid
