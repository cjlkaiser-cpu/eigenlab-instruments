#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include "synth/VoiceManager.h"
#include "fx/Reverb.h"
#include "fx/Limiter.h"

namespace membrane {

class MembraneSynthProcessor : public juce::AudioProcessor {
public:
    MembraneSynthProcessor();
    ~MembraneSynthProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState& getParameters() { return parameters; }
    VoiceManager& getVoiceManager() { return voiceManager; }
    juce::MidiKeyboardState& getKeyboardState() { return keyboardState; }

    void setStrikePosition(float x, float y);

private:
    juce::AudioProcessorValueTreeState parameters;
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    VoiceManager voiceManager;
    Reverb reverb;
    Limiter limiterL, limiterR;

    juce::MidiKeyboardState keyboardState;

    double currentSampleRate = 44100.0;
    std::atomic<float> strikeX{0.0f};
    std::atomic<float> strikeY{0.0f};

    void handleMidi(const juce::MidiMessage& message);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MembraneSynthProcessor)
};

} // namespace membrane
