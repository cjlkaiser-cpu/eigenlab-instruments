#pragma once
#include <juce_dsp/juce_dsp.h>

namespace fluid {

class Chorus {
public:
    void prepare(const juce::dsp::ProcessSpec& spec) {
        chorus.prepare(spec);
        chorus.setRate(1.0f);
        chorus.setDepth(0.2f);
        chorus.setCentreDelay(10.0f);
        chorus.setFeedback(-0.2f);
        chorus.setMix(0.5f);
    }

    void setRate(float rate) {
        chorus.setRate(std::clamp(rate, 0.1f, 10.0f));
    }

    void setDepth(float depth) {
        chorus.setDepth(std::clamp(depth, 0.0f, 1.0f));
    }

    void setMix(float mix) {
        chorus.setMix(std::clamp(mix, 0.0f, 1.0f));
    }

    void process(float& left, float& right) {
        float* channels[2] = { &left, &right };
        juce::dsp::AudioBlock<float> block(channels, 2, 1);
        juce::dsp::ProcessContextReplacing<float> context(block);
        chorus.process(context);
    }

    void reset() {
        chorus.reset();
    }

private:
    juce::dsp::Chorus<float> chorus;
};

} // namespace fluid
