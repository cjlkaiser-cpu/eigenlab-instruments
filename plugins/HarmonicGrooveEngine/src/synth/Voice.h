#pragma once

#include <juce_dsp/juce_dsp.h>
#include <cmath>
#include "../core/Zone.h"

namespace hge {

/**
 * Single synthesizer voice with oscillator, filter, and envelope
 */
class Voice {
public:
    Voice() = default;

    void prepare(double sampleRate, int samplesPerBlock) {
        this->sampleRate = sampleRate;

        // Prepare oscillator
        oscillator.prepare({sampleRate, static_cast<juce::uint32>(samplesPerBlock), 1});

        // Prepare filter
        filter.prepare({sampleRate, static_cast<juce::uint32>(samplesPerBlock), 1});
        filter.setType(juce::dsp::StateVariableTPTFilterType::lowpass);

        // Prepare gain
        gain.prepare({sampleRate, static_cast<juce::uint32>(samplesPerBlock), 1});
        gain.setRampDurationSeconds(0.01);
    }

    /**
     * Start a note with automatic release after specified duration
     * @param durationSamples How long until auto-release (0 = manual noteOff required)
     */
    void noteOn(int midiNote, float velocity, const ZoneSynthPreset& preset, int durationSamples = 0) {
        this->midiNote = midiNote;
        this->velocity = velocity;
        this->preset = preset;
        this->samplesUntilRelease = durationSamples;
        this->sampleCounter = 0;

        // Calculate frequency
        frequency = 440.0f * std::pow(2.0f, (midiNote - 69) / 12.0f);

        // Set oscillator waveform
        switch (preset.wave) {
            case ZoneSynthPreset::WaveType::Sine:
                oscillator.initialise([](float x) { return std::sin(x); }, 128);
                break;
            case ZoneSynthPreset::WaveType::Triangle:
                oscillator.initialise([](float x) {
                    return 2.0f * std::abs(2.0f * (x / juce::MathConstants<float>::twoPi -
                           std::floor(x / juce::MathConstants<float>::twoPi + 0.5f))) - 1.0f;
                }, 128);
                break;
            case ZoneSynthPreset::WaveType::Saw:
                oscillator.initialise([](float x) {
                    return 2.0f * (x / juce::MathConstants<float>::twoPi -
                           std::floor(x / juce::MathConstants<float>::twoPi + 0.5f));
                }, 128);
                break;
            case ZoneSynthPreset::WaveType::Square:
                oscillator.initialise([](float x) {
                    return std::sin(x) >= 0.0f ? 1.0f : -1.0f;
                }, 128);
                break;
        }

        oscillator.setFrequency(frequency);
        filter.setCutoffFrequency(preset.filterCutoff);
        filter.setResonance(preset.filterResonance);

        // Reset envelope
        envelopePhase = EnvelopePhase::Attack;
        envelopeLevel = 0.0f;
        active = true;
    }

    void noteOff() {
        if (active) {
            envelopePhase = EnvelopePhase::Release;
        }
    }

    // Immediate silence (for panic)
    void kill() {
        active = false;
        envelopeLevel = 0.0f;
        envelopePhase = EnvelopePhase::Off;
    }

    bool isActive() const { return active; }
    int getMidiNote() const { return midiNote; }
    float getPan() const { return pan; }
    void setPan(float p) { pan = std::clamp(p, -1.0f, 1.0f); }

    float process() {
        if (!active) return 0.0f;

        // Auto-release after duration
        if (samplesUntilRelease > 0 && envelopePhase != EnvelopePhase::Release) {
            sampleCounter++;
            if (sampleCounter >= samplesUntilRelease) {
                noteOff();
            }
        }

        // Generate oscillator sample
        float sample = oscillator.processSample(0.0f);

        // Apply filter
        sample = filter.processSample(0, sample);

        // Process envelope
        processEnvelope();
        sample *= envelopeLevel * velocity * 0.3f;

        return sample;
    }

    float getEnvelopeLevel() const { return envelopeLevel; }

private:
    void processEnvelope() {
        float rate = 1.0f / static_cast<float>(sampleRate);

        switch (envelopePhase) {
            case EnvelopePhase::Attack:
                envelopeLevel += rate / std::max(0.001f, preset.attack);
                if (envelopeLevel >= 1.0f) {
                    envelopeLevel = 1.0f;
                    envelopePhase = EnvelopePhase::Decay;
                }
                break;

            case EnvelopePhase::Decay:
                envelopeLevel -= rate / std::max(0.001f, preset.decay) * (1.0f - preset.sustain);
                if (envelopeLevel <= preset.sustain) {
                    envelopeLevel = preset.sustain;
                    envelopePhase = EnvelopePhase::Sustain;
                }
                break;

            case EnvelopePhase::Sustain:
                envelopeLevel = preset.sustain;
                break;

            case EnvelopePhase::Release:
                envelopeLevel -= rate / std::max(0.001f, preset.release);
                if (envelopeLevel <= 0.0f) {
                    envelopeLevel = 0.0f;
                    active = false;
                }
                break;

            case EnvelopePhase::Off:
                active = false;
                break;
        }
    }

    enum class EnvelopePhase { Off, Attack, Decay, Sustain, Release };

    juce::dsp::Oscillator<float> oscillator;
    juce::dsp::StateVariableTPTFilter<float> filter;
    juce::dsp::Gain<float> gain;

    double sampleRate = 44100.0;
    float frequency = 440.0f;
    int midiNote = 60;
    float velocity = 0.8f;
    float pan = 0.0f;

    ZoneSynthPreset preset;

    EnvelopePhase envelopePhase = EnvelopePhase::Off;
    float envelopeLevel = 0.0f;
    bool active = false;

    // Auto-release timing
    int samplesUntilRelease = 0;
    int sampleCounter = 0;
};

} // namespace hge
