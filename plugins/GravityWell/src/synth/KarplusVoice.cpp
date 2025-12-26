#include "KarplusVoice.h"
#include <cmath>

namespace gravwell {

void KarplusVoice::noteOn(float frequency, float velocity, float sampleRate) {
    int length = static_cast<int>(sampleRate / frequency);
    if (length < 2) length = 2;
    if (length > 44100) length = 44100;  // Max 1 second delay line

    delayLine.resize(length);
    writeIndex = 0;

    // Fill with noise burst
    std::uniform_real_distribution<float> dist(-velocity, velocity);
    for (auto& s : delayLine) {
        s = dist(gen);
    }

    // Decay based on parameter (0.1 to 10.0 maps to faster to slower decay)
    currentDecay = 0.99f + decay * 0.009f;  // 0.99 to 0.999

    active = true;
    prevSample = 0.0f;
}

void KarplusVoice::noteOff() {
    // Karplus-Strong decays naturally, just mark for potential early release
}

float KarplusVoice::processSample() {
    if (!active || delayLine.empty()) return 0.0f;

    output = delayLine[writeIndex];

    // Karplus-Strong averaging filter with brightness control
    int nextIndex = (writeIndex + 1) % static_cast<int>(delayLine.size());
    float averaged = (delayLine[writeIndex] + delayLine[nextIndex]) * 0.5f;

    // Brightness: blend between pure average (dark) and less filtered (bright)
    float filtered = prevSample + brightness * (averaged - prevSample);
    prevSample = filtered;

    delayLine[writeIndex] = filtered * currentDecay;

    writeIndex = nextIndex;

    // Check if decayed
    if (std::abs(output) < 0.0001f) {
        bool silent = true;
        for (float s : delayLine) {
            if (std::abs(s) > 0.0001f) {
                silent = false;
                break;
            }
        }
        if (silent) active = false;
    }

    return output;
}

} // namespace gravwell
