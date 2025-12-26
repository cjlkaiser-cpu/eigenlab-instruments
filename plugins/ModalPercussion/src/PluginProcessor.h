#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

#include "synth/VoiceManager.h"
#include "fx/Reverb.h"
#include "fx/Limiter.h"

namespace modperc {

class ModalPercussionProcessor : public juce::AudioProcessor {
public:
    ModalPercussionProcessor();
    ~ModalPercussionProcessor() override;

    // AudioProcessor overrides
    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Modal Percussion"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 10.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    // Access for Editor
    VoiceManager& getVoices() { return voiceManager; }
    const VoiceManager& getVoices() const { return voiceManager; }

    juce::AudioProcessorValueTreeState& getParameters() { return parameters; }

    // Keyboard state for virtual keyboard
    juce::MidiKeyboardState& getKeyboardState() { return keyboardState; }
    double getSampleRate() const { return currentSampleRate; }

private:
    void initializeParameters();
    void handleMidi(const juce::MidiMessage& msg);

    // Components
    VoiceManager voiceManager;
    Reverb reverb;
    Limiter limiter;
    juce::MidiKeyboardState keyboardState;

    // State
    double currentSampleRate = 44100.0;

    // Parameters
    juce::AudioProcessorValueTreeState parameters;

    // Parameter pointers for real-time access
    std::atomic<float>* decayParam = nullptr;
    std::atomic<float>* brightnessParam = nullptr;
    std::atomic<float>* inharmonicityParam = nullptr;
    std::atomic<float>* couplingParam = nullptr;
    std::atomic<float>* attackParam = nullptr;
    std::atomic<float>* materialParam = nullptr;
    std::atomic<float>* mixParam = nullptr;
    std::atomic<float>* volumeParam = nullptr;
    std::atomic<float>* reverbParam = nullptr;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ModalPercussionProcessor)
};

} // namespace modperc
