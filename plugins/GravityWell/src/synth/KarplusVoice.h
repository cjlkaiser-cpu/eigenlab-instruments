#pragma once
#include <vector>
#include <random>

namespace gravwell {

class KarplusVoice {
public:
    KarplusVoice() : gen(std::random_device{}()) {}

    void noteOn(float frequency, float velocity, float sampleRate);
    void noteOff();
    float processSample();

    bool isActive() const { return active; }
    void setBrightness(float b) { brightness = b; }
    void setDecay(float d) { decay = d; }
    void kill() { active = false; }

private:
    std::vector<float> delayLine;
    int writeIndex = 0;
    float output = 0.0f;

    bool active = false;
    float brightness = 0.5f;
    float decay = 0.99f;
    float currentDecay = 0.99f;

    float prevSample = 0.0f;
    std::mt19937 gen;
};

} // namespace gravwell
