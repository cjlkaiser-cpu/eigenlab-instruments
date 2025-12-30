#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "synth/VoiceManager.h"
#include "fx/Limiter.h"

class ModalKeysProcessor : public juce::AudioProcessor {
public:
    ModalKeysProcessor();
    ~ModalKeysProcessor() override;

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

    juce::AudioProcessorValueTreeState parameters;

    modalkeys::VoiceManager& getVoiceManager() { return voiceManager; }

private:
    modalkeys::VoiceManager voiceManager;
    modalkeys::Limiter limiter;

    // Modal synthesis parameters
    std::atomic<float>* numModesParam = nullptr;
    std::atomic<float>* inharmonicityParam = nullptr;
    std::atomic<float>* decayParam = nullptr;
    std::atomic<float>* decayTiltParam = nullptr;
    std::atomic<float>* brightnessParam = nullptr;
    std::atomic<float>* volumeParam = nullptr;

    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ModalKeysProcessor)
};
