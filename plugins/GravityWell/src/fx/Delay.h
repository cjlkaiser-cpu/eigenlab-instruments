#pragma once
#include <vector>
#include <cmath>

namespace gravwell {

class Delay {
public:
    void prepare(float sampleRate, float maxDelayMs = 1000.0f) {
        int maxSamples = static_cast<int>(sampleRate * maxDelayMs / 1000.0f);
        buffer.resize(maxSamples, 0.0f);
        writePos = 0;
        this->sampleRate = sampleRate;
    }

    void setDelayTime(float ms) {
        delaySamples = static_cast<int>(sampleRate * ms / 1000.0f);
        if (delaySamples >= static_cast<int>(buffer.size())) {
            delaySamples = static_cast<int>(buffer.size()) - 1;
        }
    }

    void setFeedback(float fb) { feedback = std::clamp(fb, 0.0f, 0.95f); }
    void setMix(float m) { mix = std::clamp(m, 0.0f, 1.0f); }

    float process(float input) {
        if (buffer.empty()) return input;

        int readPos = writePos - delaySamples;
        if (readPos < 0) readPos += static_cast<int>(buffer.size());

        float delayed = buffer[readPos];
        buffer[writePos] = input + delayed * feedback;

        writePos = (writePos + 1) % static_cast<int>(buffer.size());

        return input * (1.0f - mix) + delayed * mix;
    }

    void reset() {
        std::fill(buffer.begin(), buffer.end(), 0.0f);
    }

private:
    std::vector<float> buffer;
    int writePos = 0;
    int delaySamples = 0;
    float sampleRate = 44100.0f;
    float feedback = 0.3f;
    float mix = 0.3f;
};

} // namespace gravwell
