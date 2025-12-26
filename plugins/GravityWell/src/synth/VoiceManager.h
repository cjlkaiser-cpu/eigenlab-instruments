#pragma once
#include "KarplusVoice.h"
#include <array>

namespace gravwell {

constexpr int MAX_VOICES = 16;

class VoiceManager {
public:
    void triggerNote(float frequency, float velocity, float sampleRate);
    void processSample(float& left, float& right, float sampleRate);

    void setBrightness(float b);
    void setDecay(float d);

    int getActiveVoiceCount() const;

private:
    std::array<KarplusVoice, MAX_VOICES> voices;
    float cachedBrightness = 0.5f;
    float cachedDecay = 0.5f;

    KarplusVoice* findFreeVoice();
    KarplusVoice* stealVoice();
};

} // namespace gravwell
