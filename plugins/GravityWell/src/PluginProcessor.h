#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "physics/PhysicsEngine.h"
#include "harmony/HarmonyMapper.h"
#include "synth/VoiceManager.h"
#include "fx/Delay.h"
#include "fx/Reverb.h"

namespace gravwell {

class GravityWellProcessor : public juce::AudioProcessor {
public:
    GravityWellProcessor();
    ~GravityWellProcessor() override;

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
    PhysicsEngine& getPhysicsEngine() { return physicsEngine; }

private:
    juce::AudioProcessorValueTreeState parameters;
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    PhysicsEngine physicsEngine;
    HarmonyMapper harmonyMapper;
    VoiceManager voiceManager;
    Delay delayL, delayR;
    Reverb reverb;

    double currentSampleRate = 44100.0;
    int physicsCounter = 0;
    int physicsInterval = 735;  // ~60fps at 44100

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(GravityWellProcessor)
};

} // namespace gravwell
