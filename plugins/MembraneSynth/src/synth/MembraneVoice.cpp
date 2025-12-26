#include "MembraneVoice.h"

namespace membrane {

void MembraneVoice::noteOn(int midiNote, float velocity, float sampleRate) {
    (void)sampleRate;

    currentNote = midiNote;
    active = true;
    releasing = false;

    // Set fundamental from MIDI note
    float freq = midiToFreq(midiNote);
    model.setFundamental(freq);

    // Reset and excite
    model.reset();
    model.excite(velocity);
}

void MembraneVoice::noteOff() {
    releasing = true;
    // Membrane naturally decays, no need for additional release
}

void MembraneVoice::kill() {
    active = false;
    releasing = false;
    currentNote = -1;
    model.reset();
}

float MembraneVoice::processSample(float sampleRate) {
    if (!active) return 0.0f;

    float output = model.processSample(sampleRate);

    // Check if voice has decayed
    float totalEnergy = 0.0f;
    for (const auto& mode : model.getModes()) {
        totalEnergy += mode.energy;
    }

    if (totalEnergy < 0.0001f) {
        active = false;
        currentNote = -1;
    }

    return output;
}

} // namespace membrane
