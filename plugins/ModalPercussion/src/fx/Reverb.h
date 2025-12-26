#pragma once

#include <juce_dsp/juce_dsp.h>

namespace modperc {

/**
 * Simple reverb using JUCE's built-in reverb
 */
class Reverb {
public:
    Reverb() = default;

    void prepare(double sampleRate, int samplesPerBlock) {
        juce::dsp::ProcessSpec spec;
        spec.sampleRate = sampleRate;
        spec.maximumBlockSize = static_cast<juce::uint32>(samplesPerBlock);
        spec.numChannels = 2;

        reverb.prepare(spec);
        updateParameters();
    }

    void setMix(float mix) {
        wetLevel = std::clamp(mix, 0.0f, 1.0f);
        updateParameters();
    }

    void setSize(float size) {
        roomSize = std::clamp(size, 0.0f, 1.0f);
        updateParameters();
    }

    void setDamping(float damp) {
        damping = std::clamp(damp, 0.0f, 1.0f);
        updateParameters();
    }

    void process(juce::AudioBuffer<float>& buffer) {
        juce::dsp::AudioBlock<float> block(buffer);
        juce::dsp::ProcessContextReplacing<float> context(block);
        reverb.process(context);
    }

    void reset() {
        reverb.reset();
    }

private:
    void updateParameters() {
        juce::dsp::Reverb::Parameters params;
        params.roomSize = roomSize;
        params.damping = damping;
        params.wetLevel = wetLevel;
        params.dryLevel = 1.0f - wetLevel * 0.5f;
        params.width = 1.0f;
        params.freezeMode = 0.0f;
        reverb.setParameters(params);
    }

    juce::dsp::Reverb reverb;
    float wetLevel = 0.3f;
    float roomSize = 0.6f;
    float damping = 0.5f;
};

} // namespace modperc
