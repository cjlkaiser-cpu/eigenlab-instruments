#pragma once

#include <array>
#include <vector>
#include <juce_audio_basics/juce_audio_basics.h>
#include "Voice.h"
#include "../core/Zone.h"

namespace hge {

/**
 * Manages polyphonic voices across zones
 */
class VoiceManager {
public:
    static constexpr int MAX_VOICES = 32;

    VoiceManager() = default;

    void prepare(double sampleRate, int samplesPerBlock) {
        this->sampleRate = sampleRate;
        for (auto& voice : voices) {
            voice.prepare(sampleRate, samplesPerBlock);
        }
    }

    /**
     * Trigger a note from a specific zone with automatic release
     * @param durationSamples How long the note plays before auto-release
     */
    void noteOn(int midiNote, float velocity, float pan, const Zone& zone, int durationSamples) {
        // Find free voice or steal oldest
        Voice* voice = findFreeVoice();
        if (!voice) {
            voice = stealVoice();
        }

        if (voice) {
            voice->noteOn(midiNote, velocity, zone.synth, durationSamples);
            voice->setPan(pan);
        }
    }

    /**
     * Release a specific note
     */
    void noteOff(int midiNote) {
        for (auto& voice : voices) {
            if (voice.isActive() && voice.getMidiNote() == midiNote) {
                voice.noteOff();
            }
        }
    }

    /**
     * Release all notes (with envelope release)
     */
    void allNotesOff() {
        for (auto& voice : voices) {
            voice.noteOff();
        }
    }

    /**
     * Kill all notes immediately (no release, for panic)
     */
    void killAll() {
        for (auto& voice : voices) {
            voice.kill();
        }
    }

    /**
     * Process audio block
     */
    void process(juce::AudioBuffer<float>& buffer) {
        int numSamples = buffer.getNumSamples();

        for (int sample = 0; sample < numSamples; sample++) {
            float leftSum = 0.0f;
            float rightSum = 0.0f;

            for (auto& voice : voices) {
                if (!voice.isActive()) continue;

                float s = voice.process();
                float pan = voice.getPan();

                // Simple pan law
                float leftGain = std::cos((pan + 1.0f) * 0.25f * juce::MathConstants<float>::pi);
                float rightGain = std::sin((pan + 1.0f) * 0.25f * juce::MathConstants<float>::pi);

                leftSum += s * leftGain;
                rightSum += s * rightGain;
            }

            if (buffer.getNumChannels() >= 2) {
                buffer.addSample(0, sample, leftSum);
                buffer.addSample(1, sample, rightSum);
            } else if (buffer.getNumChannels() >= 1) {
                buffer.addSample(0, sample, (leftSum + rightSum) * 0.5f);
            }
        }
    }

    /**
     * Get number of active voices
     */
    int getActiveVoiceCount() const {
        int count = 0;
        for (const auto& voice : voices) {
            if (voice.isActive()) count++;
        }
        return count;
    }

    /**
     * Get a voice for visualization
     */
    const Voice& getVoice(int index) const {
        return voices[index % MAX_VOICES];
    }

private:
    Voice* findFreeVoice() {
        for (auto& voice : voices) {
            if (!voice.isActive()) {
                return &voice;
            }
        }
        return nullptr;
    }

    Voice* stealVoice() {
        // Find voice with lowest envelope level
        Voice* quietest = nullptr;
        float lowestLevel = 1.0f;

        for (auto& voice : voices) {
            if (voice.getEnvelopeLevel() < lowestLevel) {
                lowestLevel = voice.getEnvelopeLevel();
                quietest = &voice;
            }
        }

        if (quietest) {
            quietest->noteOff();  // Force quick release
        }

        return quietest;
    }

    std::array<Voice, MAX_VOICES> voices;
    double sampleRate = 44100.0;
};

} // namespace hge
