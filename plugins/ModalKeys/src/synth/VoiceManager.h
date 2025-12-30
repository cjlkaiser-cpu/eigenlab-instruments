#pragma once
#include "PianoVoice.h"
#include <array>

namespace modalkeys {

constexpr int MAX_VOICES = 16;

class VoiceManager {
public:
    void prepare(float sampleRate) {
        this->sampleRate = sampleRate;
        for (auto& voice : voices) {
            voice.prepare(sampleRate);
        }
    }

    void noteOn(int midiNote, float velocity) {
        // Kill any existing voice on this note
        for (auto& voice : voices) {
            if (voice.isActive() && voice.getCurrentNote() == midiNote) {
                voice.kill();
            }
        }

        // Find a free voice
        PianoVoice* v = findFreeVoice();
        if (v == nullptr) {
            v = stealVoice();
        }

        if (v != nullptr) {
            // Apply cached parameters
            v->setNumModes(cachedNumModes);
            v->setInharmonicity(cachedInharmonicity);
            v->setDecay(cachedT60);
            v->setDecayTilt(cachedDecayTilt);
            v->setBrightness(cachedBrightness);

            v->noteOn(midiNote, velocity);
        }
    }

    void noteOff(int midiNote) {
        for (auto& voice : voices) {
            if (voice.isActive() && voice.getCurrentNote() == midiNote) {
                voice.noteOff();
            }
        }
    }

    void processSample(float& left, float& right) {
        float output = 0.0f;
        int activeCount = 0;

        for (auto& voice : voices) {
            if (voice.isActive()) {
                output += voice.processSample();
                activeCount++;
            }
        }

        // Soft normalization to prevent clipping
        if (activeCount > 4) {
            output /= std::sqrt(static_cast<float>(activeCount) / 4.0f);
        }

        // Output gain boost
        output *= 2.0f;

        // Apply master volume
        output *= volume;

        // Mono to stereo
        left = output;
        right = output;
    }

    // Parameter setters (cached for new notes)
    void setNumModes(int n) {
        cachedNumModes = n;
        for (auto& voice : voices) {
            if (voice.isActive()) {
                voice.setNumModes(n);
            }
        }
    }

    void setInharmonicity(float i) {
        cachedInharmonicity = i;
        // Don't update active voices - would cause pitch shifts
    }

    void setDecay(float t60) {
        cachedT60 = t60;
        // Don't update active voices - would cause audible glitches
    }

    void setDecayTilt(float tilt) {
        cachedDecayTilt = tilt;
        // Don't update active voices
    }

    void setBrightness(float b) {
        cachedBrightness = b;
        for (auto& voice : voices) {
            if (voice.isActive()) {
                voice.setBrightness(b);
            }
        }
    }

    void setVolume(float v) {
        volume = v;
    }

    // For visualization
    int getActiveVoiceCount() const {
        int count = 0;
        for (const auto& voice : voices) {
            if (voice.isActive()) count++;
        }
        return count;
    }

private:
    std::array<PianoVoice, MAX_VOICES> voices;
    float sampleRate = 44100.0f;

    // Cached parameters
    int cachedNumModes = 8;
    float cachedInharmonicity = 1.0f;
    float cachedT60 = 4.0f;           // T60 in seconds
    float cachedDecayTilt = 0.5f;
    float cachedBrightness = 0.7f;
    float volume = 0.8f;

    PianoVoice* findFreeVoice() {
        for (auto& voice : voices) {
            if (!voice.isActive()) {
                return &voice;
            }
        }
        return nullptr;
    }

    PianoVoice* stealVoice() {
        // First try to steal a releasing voice
        for (auto& voice : voices) {
            if (voice.isReleasing()) {
                voice.kill();
                return &voice;
            }
        }
        // Otherwise steal the first active voice
        voices[0].kill();
        return &voices[0];
    }
};

} // namespace modalkeys
