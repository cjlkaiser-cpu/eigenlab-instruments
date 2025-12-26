#include "ModalVoice.h"
#include <cmath>

namespace modperc {

float ModalVoice::midiToFrequency(int midiNote) {
    return 440.0f * std::pow(2.0f, (static_cast<float>(midiNote) - 69.0f) / 12.0f);
}

void ModalVoice::noteOn(int midiNote, float velocity, float sampleRate) {
    currentNote = midiNote;
    currentVelocity = velocity;
    active = true;
    releasing = false;
    releaseLevel = 1.0f;

    // Set fundamental frequency from MIDI note
    float freq = midiToFrequency(midiNote);
    modalBank.setFundamental(freq);

    // Reset and excite
    modalBank.reset();
    exciter.trigger();

    // Initial excitation
    modalBank.excite(velocity);
}

void ModalVoice::noteOff() {
    if (active && !releasing) {
        releasing = true;
        // Quick release for percussion (modes continue to ring naturally)
        releaseRate = 0.0001f;  // Very slow, let modes decay naturally
    }
}

void ModalVoice::kill() {
    active = false;
    releasing = false;
    currentNote = -1;
    modalBank.reset();
    exciter.reset();
}

float ModalVoice::processSample(float sampleRate) {
    if (!active) return 0.0f;

    float output = 0.0f;

    // Add excitation energy if exciter is still active
    if (exciter.isActive()) {
        float excitation = exciter.generate(currentVelocity, sampleRate);
        output += excitation * 0.05f;
    }

    // Process modal bank
    output += modalBank.processSample(sampleRate);

    // Apply release envelope
    if (releasing) {
        releaseLevel -= releaseRate;
        if (releaseLevel <= 0.0f) {
            // Check if modes have decayed
            bool hasEnergy = false;
            for (const auto& mode : modalBank.getModes()) {
                if (mode.energy > 0.001f) {
                    hasEnergy = true;
                    break;
                }
            }
            if (!hasEnergy) {
                kill();
                return 0.0f;
            }
        }
        output *= releaseLevel;
    } else {
        // Check if voice has naturally decayed
        bool hasEnergy = false;
        for (const auto& mode : modalBank.getModes()) {
            if (mode.energy > 0.0001f) {
                hasEnergy = true;
                break;
            }
        }
        if (!hasEnergy && !exciter.isActive()) {
            kill();
            return 0.0f;
        }
    }

    return output;
}

} // namespace modperc
