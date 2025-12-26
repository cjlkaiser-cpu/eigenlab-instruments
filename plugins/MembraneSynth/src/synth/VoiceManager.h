#pragma once
#include "MembraneVoice.h"
#include <array>

namespace membrane {

constexpr int MAX_VOICES = 8;

class VoiceManager {
public:
    void noteOn(int midiNote, float velocity, float sampleRate);
    void noteOff(int midiNote);
    void allNotesOff();
    void killAll();

    void processSample(float& left, float& right, float sampleRate);

    void setTension(float t);
    void setRadius(float r);
    void setDamping(float d);
    void setStrikePosition(float x, float y);
    void setStiffness(float s);
    void setMaterial(int m);

    int getActiveVoiceCount() const;
    MembraneVoice* getFirstActiveVoice();

private:
    std::array<MembraneVoice, MAX_VOICES> voices;

    float cachedTension = 1.0f;
    float cachedRadius = 0.5f;
    float cachedDamping = 0.3f;
    float cachedStrikeX = 0.0f;
    float cachedStrikeY = 0.0f;
    float cachedStiffness = 0.1f;
    int cachedMaterial = 0;

    MembraneVoice* findFreeVoice();
    MembraneVoice* findVoiceForNote(int midiNote);
    MembraneVoice* stealVoice();
};

} // namespace membrane
