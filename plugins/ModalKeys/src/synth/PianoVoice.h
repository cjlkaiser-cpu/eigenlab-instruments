#pragma once
#include "../core/BandedString.h"
#include <cmath>

namespace modalkeys {

/**
 * Piano Voice using Modal Synthesis
 *
 * Simple excitation model: single impulse to resonator bank
 * No continuous excitation needed - the resonators sustain naturally
 */
class PianoVoice {
public:
    PianoVoice() = default;

    void prepare(float sampleRate) {
        this->sampleRate = sampleRate;
        bandedString.prepare(sampleRate);
    }

    void noteOn(int midiNote, float velocity) {
        currentNote = midiNote;
        currentVelocity = velocity;
        active = true;
        releasing = false;
        releaseLevel = 1.0f;

        // Configure string for this note
        bandedString.setNote(midiNote, cachedInharmScale, cachedT60, cachedDecayTilt);
        bandedString.setBrightness(cachedBrightness);

        // Single impulse excitation
        bandedString.excite(velocity);
    }

    void noteOff() {
        releasing = true;
        releaseLevel = 1.0f;
    }

    float processSample() {
        if (!active) return 0.0f;

        // Process resonator bank
        float output = bandedString.process();

        // Apply output gain
        output *= outputGain;

        // Release envelope (damper simulation)
        if (releasing) {
            releaseLevel *= 0.9995f;  // ~3 second release
            output *= releaseLevel;

            if (releaseLevel < 0.001f && !bandedString.isActive()) {
                kill();
            }
        }

        // Auto-kill when string is silent
        if (!releasing && !bandedString.isActive()) {
            kill();
        }

        return output;
    }

    // Parameter setters (cached for noteOn)
    void setNumModes(int n) {
        bandedString.setNumModes(n);
    }

    void setInharmonicity(float scale) {
        cachedInharmScale = std::clamp(scale, 0.0f, 2.0f);
    }

    void setDecay(float t60) {
        cachedT60 = std::clamp(t60, 0.5f, 10.0f);
    }

    void setDecayTilt(float tilt) {
        cachedDecayTilt = std::clamp(tilt, 0.0f, 1.0f);
    }

    void setBrightness(float b) {
        cachedBrightness = std::clamp(b, 0.0f, 1.0f);
        bandedString.setBrightness(b);
    }

    void setOutputGain(float g) {
        outputGain = std::clamp(g, 0.0f, 2.0f);
    }

    bool isActive() const { return active; }
    bool isReleasing() const { return releasing; }
    int getCurrentNote() const { return currentNote; }

    void kill() {
        active = false;
        releasing = false;
        bandedString.reset();
    }

    // For visualization
    std::array<float, MAX_MODES> getModeEnergies() const {
        return bandedString.getModeEnergies();
    }

private:
    BandedString bandedString;
    float sampleRate = 44100.0f;

    int currentNote = -1;
    float currentVelocity = 0.0f;
    bool active = false;
    bool releasing = false;
    float releaseLevel = 1.0f;

    // Cached parameters
    float cachedInharmScale = 1.0f;
    float cachedT60 = 4.0f;        // T60 in seconds
    float cachedDecayTilt = 0.5f;
    float cachedBrightness = 0.7f;
    float outputGain = 1.0f;
};

} // namespace modalkeys
