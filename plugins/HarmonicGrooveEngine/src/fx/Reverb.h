#pragma once

#include <juce_dsp/juce_dsp.h>
#include <juce_audio_basics/juce_audio_basics.h>

namespace hge {

/**
 * Lush stereo reverb optimized for generative/ambient music
 * Uses JUCE's built-in reverb with extended controls
 */
class Reverb {
public:
    Reverb() = default;

    void prepare(double sampleRate, int samplesPerBlock) {
        this->sampleRate = sampleRate;

        juce::dsp::ProcessSpec spec{sampleRate,
                                     static_cast<juce::uint32>(samplesPerBlock),
                                     2};
        reverb.prepare(spec);

        // Pre-delay line (up to 100ms)
        int maxPreDelaySamples = static_cast<int>(sampleRate * 0.1);
        preDelayLine.resize(maxPreDelaySamples * 2, 0.0f);
        preDelayWritePos = 0;

        updateParameters();
    }

    void setRoomSize(float size) {
        roomSize = std::clamp(size, 0.0f, 1.0f);
        updateParameters();
    }

    void setDamping(float damp) {
        damping = std::clamp(damp, 0.0f, 1.0f);
        updateParameters();
    }

    void setWidth(float w) {
        width = std::clamp(w, 0.0f, 1.0f);
        updateParameters();
    }

    void setPreDelay(float ms) {
        preDelayMs = std::clamp(ms, 0.0f, 100.0f);
        preDelaySamples = static_cast<int>((preDelayMs / 1000.0f) * sampleRate);
    }

    void setMix(float wet) {
        wetLevel = std::clamp(wet, 0.0f, 1.0f);
        updateParameters();
    }

    void setFreeze(bool freeze) {
        this->freeze = freeze;
        updateParameters();
    }

    /**
     * Process stereo buffer in-place with send amount
     * @param buffer The audio buffer to process
     * @param sendAmount 0-1 how much signal to send to reverb
     */
    void process(juce::AudioBuffer<float>& buffer, float sendAmount = 1.0f) {
        if (sendAmount < 0.001f || wetLevel < 0.001f) return;

        int numSamples = buffer.getNumSamples();
        int numChannels = std::min(buffer.getNumChannels(), 2);

        // Create wet buffer
        juce::AudioBuffer<float> wetBuffer(2, numSamples);

        // Copy input to wet buffer with pre-delay
        for (int ch = 0; ch < numChannels; ch++) {
            auto* input = buffer.getReadPointer(ch);
            auto* wet = wetBuffer.getWritePointer(ch);

            for (int i = 0; i < numSamples; i++) {
                // Write to pre-delay
                int writeIdx = (preDelayWritePos + i) % preDelayLine.size();
                preDelayLine[writeIdx * 2 + ch] = input[i] * sendAmount;

                // Read from pre-delay
                int readIdx = (preDelayWritePos + i - preDelaySamples + preDelayLine.size() / 2)
                              % (preDelayLine.size() / 2);
                wet[i] = preDelayLine[readIdx * 2 + ch];
            }
        }

        preDelayWritePos = (preDelayWritePos + numSamples) % (preDelayLine.size() / 2);

        // Process reverb
        juce::dsp::AudioBlock<float> wetBlock(wetBuffer);
        juce::dsp::ProcessContextReplacing<float> context(wetBlock);
        reverb.process(context);

        // Mix wet into output
        float dryLevel = 1.0f - wetLevel * sendAmount;
        float wetGain = wetLevel * sendAmount;

        for (int ch = 0; ch < numChannels; ch++) {
            auto* output = buffer.getWritePointer(ch);
            auto* wet = wetBuffer.getReadPointer(ch);

            for (int i = 0; i < numSamples; i++) {
                output[i] = output[i] * dryLevel + wet[i] * wetGain;
            }
        }
    }

    void reset() {
        reverb.reset();
        std::fill(preDelayLine.begin(), preDelayLine.end(), 0.0f);
        preDelayWritePos = 0;
    }

    // Getters for UI
    float getRoomSize() const { return roomSize; }
    float getDamping() const { return damping; }
    float getWidth() const { return width; }
    float getPreDelay() const { return preDelayMs; }
    float getMix() const { return wetLevel; }
    bool getFreeze() const { return freeze; }

private:
    void updateParameters() {
        juce::dsp::Reverb::Parameters params;
        params.roomSize = roomSize;
        params.damping = damping;
        params.width = width;
        params.wetLevel = 1.0f;  // We handle wet/dry mixing ourselves
        params.dryLevel = 0.0f;
        params.freezeMode = freeze ? 1.0f : 0.0f;
        reverb.setParameters(params);
    }

    juce::dsp::Reverb reverb;

    // Pre-delay
    std::vector<float> preDelayLine;
    int preDelayWritePos = 0;
    int preDelaySamples = 0;
    float preDelayMs = 20.0f;

    // Parameters
    float roomSize = 0.7f;
    float damping = 0.4f;
    float width = 1.0f;
    float wetLevel = 0.3f;
    bool freeze = false;

    double sampleRate = 44100.0;
};

} // namespace hge
