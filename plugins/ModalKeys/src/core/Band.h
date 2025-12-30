#pragma once
#include <array>
#include <cmath>
#include <cstdlib>

namespace bpiano {

struct Band {
    static constexpr int MAX_DELAY = 4096;

    std::array<float, MAX_DELAY> delayLine{};
    int writePos = 0;
    int delayLength = 100;
    float fractionalDelay = 0.0f;

    float lpfState = 0.0f;
    float lpfCoeff = 0.5f;

    float damping = 0.999f;
    float energy = 0.0f;

    float sampleRate = 44100.0f;

    void prepare(float sr) {
        sampleRate = sr;
        reset();
    }

    void setFrequency(float freq) {
        if (freq < 20.0f) freq = 20.0f;
        if (freq > sampleRate / 2.0f) freq = sampleRate / 2.0f;

        float totalDelay = sampleRate / freq;
        totalDelay -= 0.5f;  // LP filter compensation

        delayLength = static_cast<int>(totalDelay);
        if (delayLength < 1) delayLength = 1;
        if (delayLength >= MAX_DELAY - 1) delayLength = MAX_DELAY - 2;

        fractionalDelay = totalDelay - delayLength;
    }

    void setDamping(float d) {
        damping = std::clamp(d, 0.99f, 0.99999f);
    }

    void setBrightness(float b) {
        // For piano/struck strings, we need MUCH less filtering
        // b = 0 -> lpfCoeff = 0.7 (slightly dark)
        // b = 1 -> lpfCoeff = 0.99 (almost no filtering)
        lpfCoeff = 0.7f + b * 0.29f;
    }

    void excite(float amount) {
        // Piano hammer excitation: smooth half-sine pulse, not noise
        // This creates a softer, rounder attack like a felt hammer
        for (int i = 0; i < delayLength && i < MAX_DELAY; ++i) {
            float phase = static_cast<float>(i) / static_cast<float>(delayLength);
            // Half-sine envelope - smooth, no sharp transients
            float envelope = std::sin(phase * 3.14159f);
            // Add slight variation but not harsh noise
            float variation = 1.0f + (static_cast<float>(rand()) / RAND_MAX - 0.5f) * 0.1f;
            int pos = (writePos + MAX_DELAY - i) % MAX_DELAY;
            delayLine[pos] += amount * envelope * variation;
        }
        energy = std::max(energy, std::abs(amount));
    }

    // Continuous energy injection (for hammer contact)
    void injectEnergy(float amount) {
        // Smooth injection - average with neighbors for less harshness
        int pos1 = writePos;
        int pos2 = (writePos + 1) % MAX_DELAY;
        delayLine[pos1] += amount * 0.7f;
        delayLine[pos2] += amount * 0.3f;
        energy = std::max(energy, std::abs(amount));
    }

    float process() {
        // Read with linear interpolation
        int readPos = (writePos + MAX_DELAY - delayLength) % MAX_DELAY;
        int readPosNext = (readPos + MAX_DELAY - 1) % MAX_DELAY;

        float sample = delayLine[readPos] * (1.0f - fractionalDelay)
                     + delayLine[readPosNext] * fractionalDelay;

        // One-pole lowpass filter
        lpfState = lpfCoeff * sample + (1.0f - lpfCoeff) * lpfState;
        float filtered = lpfState;

        // Apply damping
        float feedback = filtered * damping;

        // Soft clipping
        feedback = std::tanh(feedback);

        // Write back
        delayLine[writePos] = feedback;
        writePos = (writePos + 1) % MAX_DELAY;

        // Update energy for visualization
        energy = energy * 0.9995f;
        float absSample = std::abs(sample);
        if (absSample > energy) {
            energy = absSample;
        }

        return sample;
    }

    void reset() {
        delayLine.fill(0.0f);
        writePos = 0;
        lpfState = 0.0f;
        energy = 0.0f;
    }

    float getEnergy() const {
        return energy;
    }
};

} // namespace bpiano
