#pragma once

#include "../core/ModalBank.h"
#include "../core/Exciter.h"

namespace modperc {

/**
 * A single polyphonic voice with modal synthesis
 */
class ModalVoice {
public:
    ModalVoice() = default;

    void noteOn(int midiNote, float velocity, float sampleRate);
    void noteOff();
    void kill();

    float processSample(float sampleRate);
    bool isActive() const { return active; }
    bool isReleasing() const { return releasing; }
    int getMidiNote() const { return currentNote; }

    // Access for parameter updates
    ModalBank& getModalBank() { return modalBank; }
    const ModalBank& getModalBank() const { return modalBank; }
    Exciter& getExciter() { return exciter; }

    // Set parameters
    void setDecay(float decay) { modalBank.setDecay(decay); }
    void setMaterial(int material) { modalBank.setMaterial(material); }
    void setBrightness(float brightness) { modalBank.setBrightness(brightness); }
    void setInharmonicity(float inharm) { modalBank.setInharmonicity(inharm); }
    void setCoupling(float coupling) { modalBank.setCoupling(coupling); }
    void setAttackShape(float attack) {
        exciter.setHardness(attack);
        if (attack < 0.3f) {
            exciter.setType(Exciter::Type::Mallet);
        } else if (attack < 0.7f) {
            exciter.setType(Exciter::Type::Hammer);
        } else {
            exciter.setType(Exciter::Type::Noise);
        }
    }

private:
    ModalBank modalBank;
    Exciter exciter;

    bool active = false;
    bool releasing = false;
    int currentNote = -1;
    float currentVelocity = 0.0f;

    // Release envelope
    float releaseLevel = 1.0f;
    float releaseRate = 0.0f;

    float midiToFrequency(int midiNote);
};

} // namespace modperc
