#pragma once

#include "ModalVoice.h"
#include <array>

namespace modperc {

constexpr int MAX_VOICES = 16;

/**
 * Polyphonic voice manager for modal percussion
 */
class VoiceManager {
public:
    VoiceManager() = default;

    void noteOn(int midiNote, float velocity, float sampleRate);
    void noteOff(int midiNote);
    void allNotesOff();
    void killAll();

    void processSample(float& left, float& right, float sampleRate);

    // Parameter updates (apply to all voices)
    void setDecay(float decay);
    void setMaterial(int material);
    void setBrightness(float brightness);
    void setInharmonicity(float inharm);
    void setCoupling(float coupling);
    void setAttackShape(float attack);

    // Status
    int getActiveVoiceCount() const;

    // Access for visualization
    const std::array<ModalVoice, MAX_VOICES>& getVoices() const { return voices; }

private:
    std::array<ModalVoice, MAX_VOICES> voices;

    // Cached parameters
    float cachedDecay = 2.0f;
    int cachedMaterial = 0;
    float cachedBrightness = 0.5f;
    float cachedInharmonicity = 0.1f;
    float cachedCoupling = 0.3f;
    float cachedAttack = 0.5f;

    ModalVoice* findFreeVoice();
    ModalVoice* findVoiceForNote(int midiNote);
    ModalVoice* stealVoice();
};

} // namespace modperc
