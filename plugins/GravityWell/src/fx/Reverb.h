#pragma once
#include <juce_dsp/juce_dsp.h>

namespace gravwell {

class Reverb {
public:
    void prepare(const juce::dsp::ProcessSpec& spec) {
        reverb.prepare(spec);
        updateParams();
    }

    void setRoomSize(float size) {
        params.roomSize = std::clamp(size, 0.0f, 1.0f);
        updateParams();
    }

    void setDamping(float damp) {
        params.damping = std::clamp(damp, 0.0f, 1.0f);
        updateParams();
    }

    void setMix(float m) {
        params.wetLevel = std::clamp(m, 0.0f, 1.0f);
        params.dryLevel = 1.0f - params.wetLevel * 0.5f;
        updateParams();
    }

    void process(float& left, float& right) {
        float* channels[2] = { &left, &right };
        juce::dsp::AudioBlock<float> block(channels, 2, 1);
        juce::dsp::ProcessContextReplacing<float> context(block);
        reverb.process(context);
    }

    void reset() {
        reverb.reset();
    }

private:
    juce::dsp::Reverb reverb;
    juce::dsp::Reverb::Parameters params;

    void updateParams() {
        params.width = 1.0f;
        params.freezeMode = 0.0f;
        reverb.setParameters(params);
    }
};

} // namespace gravwell
