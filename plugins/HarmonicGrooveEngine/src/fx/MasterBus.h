#pragma once

#include <juce_dsp/juce_dsp.h>
#include <juce_audio_basics/juce_audio_basics.h>
#include <cmath>

namespace hge {

/**
 * Master bus processing chain:
 * - 3-band EQ (Low, Mid, High)
 * - Soft clipper / Saturation
 * - Lookahead limiter
 */
class MasterBus {
public:
    MasterBus() = default;

    void prepare(double sampleRate, int samplesPerBlock) {
        this->sampleRate = sampleRate;

        juce::dsp::ProcessSpec spec{sampleRate,
                                     static_cast<juce::uint32>(samplesPerBlock),
                                     2};

        // EQ filters
        lowShelf.prepare(spec);
        lowShelf.setType(juce::dsp::StateVariableTPTFilterType::lowpass);

        midPeak.prepare(spec);
        midPeak.setType(juce::dsp::StateVariableTPTFilterType::bandpass);

        highShelf.prepare(spec);
        highShelf.setType(juce::dsp::StateVariableTPTFilterType::highpass);

        // Limiter
        limiter.prepare(spec);
        limiter.setThreshold(-1.0f);
        limiter.setRelease(100.0f);

        // DC blocker
        dcBlocker.prepare(spec);
        dcBlocker.setType(juce::dsp::StateVariableTPTFilterType::highpass);
        dcBlocker.setCutoffFrequency(5.0f);

        updateEQ();
    }

    // EQ controls (-12dB to +12dB)
    void setLowGain(float dB) {
        lowGainDb = std::clamp(dB, -12.0f, 12.0f);
        updateEQ();
    }

    void setMidGain(float dB) {
        midGainDb = std::clamp(dB, -12.0f, 12.0f);
        updateEQ();
    }

    void setHighGain(float dB) {
        highGainDb = std::clamp(dB, -12.0f, 12.0f);
        updateEQ();
    }

    // EQ frequencies
    void setLowFreq(float hz) {
        lowFreq = std::clamp(hz, 60.0f, 300.0f);
        updateEQ();
    }

    void setHighFreq(float hz) {
        highFreq = std::clamp(hz, 3000.0f, 12000.0f);
        updateEQ();
    }

    // Saturation (0 = clean, 1 = heavy)
    void setSaturation(float amount) {
        saturation = std::clamp(amount, 0.0f, 1.0f);
    }

    // Output gain in dB
    void setOutputGain(float dB) {
        outputGainDb = std::clamp(dB, -24.0f, 12.0f);
        outputGain = std::pow(10.0f, outputGainDb / 20.0f);
    }

    // Limiter threshold
    void setLimiterThreshold(float dB) {
        limiterThreshold = std::clamp(dB, -12.0f, 0.0f);
        limiter.setThreshold(limiterThreshold);
    }

    void setEnabled(bool en) {
        enabled = en;
    }

    void process(juce::AudioBuffer<float>& buffer) {
        if (!enabled) return;

        int numSamples = buffer.getNumSamples();
        int numChannels = std::min(buffer.getNumChannels(), 2);

        // Process each sample
        for (int i = 0; i < numSamples; i++) {
            for (int ch = 0; ch < numChannels; ch++) {
                float sample = buffer.getSample(ch, i);

                // Simple 3-band EQ using parallel filters
                float low = lowShelf.processSample(ch, sample) * lowGain;
                float mid = midPeak.processSample(ch, sample) * midGain;
                float high = highShelf.processSample(ch, sample) * highGain;

                // Combine bands (simplified)
                sample = low * 0.33f + mid * 0.34f + high * 0.33f;

                // Soft clipper / Saturation
                if (saturation > 0.001f) {
                    sample = applySaturation(sample);
                }

                // DC blocking
                sample = dcBlocker.processSample(ch, sample);

                // Output gain
                sample *= outputGain;

                buffer.setSample(ch, i, sample);
            }
        }

        // Brick-wall limiter
        juce::dsp::AudioBlock<float> block(buffer);
        juce::dsp::ProcessContextReplacing<float> context(block);
        limiter.process(context);
    }

    void reset() {
        lowShelf.reset();
        midPeak.reset();
        highShelf.reset();
        limiter.reset();
        dcBlocker.reset();
    }

    // Getters
    float getLowGain() const { return lowGainDb; }
    float getMidGain() const { return midGainDb; }
    float getHighGain() const { return highGainDb; }
    float getSaturation() const { return saturation; }
    float getOutputGain() const { return outputGainDb; }
    bool isEnabled() const { return enabled; }

private:
    void updateEQ() {
        lowShelf.setCutoffFrequency(lowFreq);
        midPeak.setCutoffFrequency(std::sqrt(lowFreq * highFreq)); // Geometric mean
        highShelf.setCutoffFrequency(highFreq);

        lowGain = std::pow(10.0f, lowGainDb / 20.0f);
        midGain = std::pow(10.0f, midGainDb / 20.0f);
        highGain = std::pow(10.0f, highGainDb / 20.0f);
    }

    float applySaturation(float sample) {
        // Blend between clean and saturated based on saturation amount
        float drive = 1.0f + saturation * 4.0f;  // 1x to 5x drive
        float driven = sample * drive;

        // Soft clip using tanh
        float saturated = std::tanh(driven);

        // Compensate for volume increase
        saturated *= 1.0f / std::tanh(drive);

        // Blend
        return sample * (1.0f - saturation) + saturated * saturation;
    }

    // EQ
    juce::dsp::StateVariableTPTFilter<float> lowShelf;
    juce::dsp::StateVariableTPTFilter<float> midPeak;
    juce::dsp::StateVariableTPTFilter<float> highShelf;

    float lowFreq = 150.0f;
    float highFreq = 6000.0f;
    float lowGainDb = 0.0f;
    float midGainDb = 0.0f;
    float highGainDb = 0.0f;
    float lowGain = 1.0f;
    float midGain = 1.0f;
    float highGain = 1.0f;

    // Saturation
    float saturation = 0.0f;

    // Output
    float outputGainDb = 0.0f;
    float outputGain = 1.0f;

    // Limiter
    juce::dsp::Limiter<float> limiter;
    float limiterThreshold = -1.0f;

    // DC blocker
    juce::dsp::StateVariableTPTFilter<float> dcBlocker;

    bool enabled = false;  // Disabled by default until EQ is properly implemented
    double sampleRate = 44100.0;
};

} // namespace hge
