#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "fluid/FluidSolver.h"
#include "synth/GranularEngine.h"
#include "fx/Reverb.h"
#include "fx/Chorus.h"

namespace fluid {

class FluidHarmonicFieldProcessor : public juce::AudioProcessor {
public:
    FluidHarmonicFieldProcessor();
    ~FluidHarmonicFieldProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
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
    FluidSolver& getFluidSolver() { return fluidSolver; }

private:
    juce::AudioProcessorValueTreeState parameters;
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    FluidSolver fluidSolver;
    GranularEngine granularEngine;
    Reverb reverb;
    Chorus chorus;

    double currentSampleRate = 44100.0;
    int fluidStepCounter = 0;
    int fluidStepInterval = 735;  // ~60fps at 44.1kHz

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(FluidHarmonicFieldProcessor)
};

} // namespace fluid
