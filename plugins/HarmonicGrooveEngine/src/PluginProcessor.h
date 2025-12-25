#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

#include "core/Grid.h"
#include "core/Zone.h"
#include "core/GridAnalyzer.h"
#include "groove/GrooveClock.h"
#include "harmony/ModalMixer.h"
#include "synth/VoiceManager.h"
#include "fx/Reverb.h"
#include "fx/Delay.h"
#include "fx/MasterBus.h"

namespace hge {

class HarmonicGrooveEngineProcessor : public juce::AudioProcessor {
public:
    HarmonicGrooveEngineProcessor();
    ~HarmonicGrooveEngineProcessor() override;

    // AudioProcessor overrides
    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Harmonic Groove Engine"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return true; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 2.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    // Engine access for Editor
    Grid& getGrid() { return grid; }
    const Grid& getGrid() const { return grid; }

    GrooveClock& getClock() { return clock; }
    const GrooveClock& getClock() const { return clock; }

    ModalMixer& getHarmony() { return harmony; }
    const ModalMixer& getHarmony() const { return harmony; }

    VoiceManager& getVoices() { return voices; }
    const VoiceManager& getVoices() const { return voices; }

    // FX access
    Reverb& getReverb() { return reverb; }
    Delay& getDelay() { return delay; }
    MasterBus& getMasterBus() { return masterBus; }

    // Controls
    void setPlaying(bool p) {
        isPlaying = p;
        if (!p) {
            voices.allNotesOff();  // Release all notes when stopping
        }
    }
    bool getPlaying() const { return isPlaying; }

    // Panic - immediate silence (no release envelope)
    void panic() {
        isPlaying = false;
        voices.killAll();
    }

    void stepGrid() { grid.step(); }
    void randomizeGrid(float density = 0.3f) { grid.randomize(density); }
    void clearGrid() { grid.clear(); voices.allNotesOff(); }
    void loadPattern(const std::string& name) { grid.loadPattern(name); }

    // Parameters
    juce::AudioProcessorValueTreeState& getParameters() { return parameters; }

private:
    void initializeParameters();
    void processGroove(int numSamples);

    // Core components
    Grid grid;
    GrooveClock clock;
    ModalMixer harmony;
    VoiceManager voices;

    // FX
    Reverb reverb;
    Delay delay;
    MasterBus masterBus;

    // State
    bool isPlaying = false;
    int samplesSinceLastStep = 0;
    int samplesPerGridStep = 22050;  // ~0.5s at 44.1kHz

    // Parameters
    juce::AudioProcessorValueTreeState parameters;

    // Sample rate
    double currentSampleRate = 44100.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HarmonicGrooveEngineProcessor)
};

} // namespace hge
