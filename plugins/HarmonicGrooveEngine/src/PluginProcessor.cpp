#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <eigenlab/Scale.h>

namespace hge {

// ─────────────────────────────────────────────────────────────
// Constructor / Destructor
// ─────────────────────────────────────────────────────────────

HarmonicGrooveEngineProcessor::HarmonicGrooveEngineProcessor()
    : AudioProcessor(BusesProperties()
                     .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "HGE_PARAMS", {
          // Main controls
          std::make_unique<juce::AudioParameterFloat>("bpm", "BPM",
              juce::NormalisableRange<float>(40.0f, 200.0f, 0.1f), 120.0f),
          std::make_unique<juce::AudioParameterFloat>("swing", "Swing",
              juce::NormalisableRange<float>(0.0f, 0.7f, 0.01f), 0.0f),
          std::make_unique<juce::AudioParameterFloat>("density", "Grid Density",
              juce::NormalisableRange<float>(0.1f, 0.7f, 0.01f), 0.3f),
          std::make_unique<juce::AudioParameterFloat>("tension", "Tension Bias",
              juce::NormalisableRange<float>(-1.0f, 1.0f, 0.01f), 0.0f),
          std::make_unique<juce::AudioParameterInt>("root", "Root Note", 0, 11, 0),
          std::make_unique<juce::AudioParameterFloat>("gridSpeed", "Grid Speed",
              juce::NormalisableRange<float>(0.25f, 4.0f, 0.01f), 1.0f),
          std::make_unique<juce::AudioParameterFloat>("masterVol", "Master Volume",
              juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.8f),

          // FX: Reverb (default off)
          std::make_unique<juce::AudioParameterFloat>("reverbMix", "Reverb Mix",
              juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.0f),
          std::make_unique<juce::AudioParameterFloat>("reverbSize", "Reverb Size",
              juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.5f),

          // FX: Delay (default off)
          std::make_unique<juce::AudioParameterFloat>("delayMix", "Delay Mix",
              juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.0f),
          std::make_unique<juce::AudioParameterFloat>("delayFeedback", "Delay Feedback",
              juce::NormalisableRange<float>(0.0f, 0.9f, 0.01f), 0.4f)
      })
{
    // Initialize grid with a starting pattern
    grid.loadPattern("r_pentomino");

    // Setup clock callback
    clock.onZonePulse = [this](ZoneType zoneType, float beatPosition) {
        if (!isPlaying) return;

        const Zone& zone = clock.getZone(zoneType);

        // Get current scale from harmony system
        eigenlab::Mode mode = harmony.getCurrentMode();
        int rootNote = harmony.getRootNote();
        auto intervals = eigenlab::getModeIntervals(mode);

        // Calculate note duration based on zone's subdivision
        // subdivision 4 = quarter notes, 8 = eighths, 16 = sixteenths
        // beatsPerNote = 4 / subdivision (in 4/4 time)
        float beatsPerNote = 4.0f / static_cast<float>(zone.subdivision);
        float bpm = clock.getBPM();
        float secondsPerBeat = 60.0f / bpm;
        float noteDurationSeconds = beatsPerNote * secondsPerBeat * 0.8f; // 80% of note length (legato)
        int noteDurationSamples = static_cast<int>(noteDurationSeconds * currentSampleRate);

        // Collect notes from grid for this zone
        for (int y = zone.startRow; y <= zone.endRow; y++) {
            for (int x = 0; x < GRID_SIZE; x++) {
                if (!grid.getCell(x, y)) continue;

                // Apply probability
                if (static_cast<float>(rand()) / RAND_MAX > zone.probability) continue;

                // Map to pitch
                int rowInZone = y - zone.startRow;
                int zoneHeight = zone.endRow - zone.startRow + 1;
                int scaleDegree = (rowInZone * 7) / zoneHeight;
                int octaveOffset = (rowInZone * zone.octaveRange) / zoneHeight;

                int baseMidi = 12 * (zone.baseOctave + 1);
                int midiNote = baseMidi + rootNote + intervals[scaleDegree % 7] + (12 * octaveOffset);

                // Velocity based on cell age
                int age = grid.getCellAge(x, y);
                float velocity = 0.6f + std::min(age / 20.0f, 0.3f);

                // Pan from X position
                float pan = (x / float(GRID_SIZE - 1)) * 2.0f - 1.0f;

                // Trigger voice with auto-release
                voices.noteOn(midiNote, velocity, pan, zone, noteDurationSamples);
            }
        }
    };
}

HarmonicGrooveEngineProcessor::~HarmonicGrooveEngineProcessor() = default;

// ─────────────────────────────────────────────────────────────
// Audio Processing
// ─────────────────────────────────────────────────────────────

void HarmonicGrooveEngineProcessor::prepareToPlay(double sampleRate, int samplesPerBlock) {
    currentSampleRate = sampleRate;

    clock.setSampleRate(static_cast<float>(sampleRate));
    clock.setBPM(*parameters.getRawParameterValue("bpm"));

    voices.prepare(sampleRate, samplesPerBlock);

    // Prepare FX
    reverb.prepare(sampleRate, samplesPerBlock);
    delay.prepare(sampleRate, samplesPerBlock);
    masterBus.prepare(sampleRate, samplesPerBlock);

    // Calculate samples per grid step based on BPM
    float bpm = *parameters.getRawParameterValue("bpm");
    float gridSpeed = *parameters.getRawParameterValue("gridSpeed");
    samplesPerGridStep = static_cast<int>((60.0 / bpm) * sampleRate / gridSpeed);
}

void HarmonicGrooveEngineProcessor::releaseResources() {
    voices.allNotesOff();
}

void HarmonicGrooveEngineProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                                  juce::MidiBuffer& midiMessages) {
    juce::ScopedNoDenormals noDenormals;
    juce::ignoreUnused(midiMessages);

    // Clear output
    buffer.clear();

    // Update parameters
    float bpm = *parameters.getRawParameterValue("bpm");
    float swing = *parameters.getRawParameterValue("swing");
    float tensionBias = *parameters.getRawParameterValue("tension");
    float gridSpeed = *parameters.getRawParameterValue("gridSpeed");
    float masterVol = *parameters.getRawParameterValue("masterVol");
    int rootNote = static_cast<int>(*parameters.getRawParameterValue("root"));

    // FX parameters
    float reverbMix = *parameters.getRawParameterValue("reverbMix");
    float reverbSize = *parameters.getRawParameterValue("reverbSize");
    float delayMix = *parameters.getRawParameterValue("delayMix");
    float delayFeedback = *parameters.getRawParameterValue("delayFeedback");

    clock.setBPM(bpm);
    clock.setSwing(swing);
    harmony.getUserControl().tensionBias = tensionBias;
    harmony.setRootNote(rootNote);

    // Update FX parameters
    delay.setBPM(bpm);
    delay.setFeedback(delayFeedback);
    delay.setMix(delayMix);
    reverb.setMix(reverbMix);
    reverb.setRoomSize(reverbSize);

    samplesPerGridStep = static_cast<int>((60.0 / bpm) * currentSampleRate / gridSpeed);

    if (isPlaying) {
        processGroove(buffer.getNumSamples());
    }

    // Process synth voices
    voices.process(buffer);

    // Process FX chain: Delay -> Reverb -> MasterBus
    // Only process if mix > 0 (double-check bypass)
    if (delayMix > 0.001f) {
        delay.process(buffer, 1.0f);
    }
    if (reverbMix > 0.001f) {
        reverb.process(buffer, 1.0f);
    }
    // masterBus disabled by default

    // Apply master volume
    buffer.applyGain(masterVol);
}

void HarmonicGrooveEngineProcessor::processGroove(int numSamples) {
    // Process clock for each sample
    for (int i = 0; i < numSamples; i++) {
        clock.process();
        samplesSinceLastStep++;

        // Step the grid at specified rate
        if (samplesSinceLastStep >= samplesPerGridStep) {
            samplesSinceLastStep = 0;

            // Calculate entropy before stepping
            float entropy = GridAnalyzer::calculateEntropy(grid);
            float prevPop = grid.getPopulation() / float(GRID_CELLS);

            // Step the automata
            grid.step();

            // Update harmony based on grid state
            float beatsElapsed = samplesPerGridStep / (currentSampleRate * 60.0 / clock.getBPM());
            harmony.update(grid, entropy, grid.getPopulationDelta(), beatsElapsed);
        }
    }
}

// ─────────────────────────────────────────────────────────────
// Editor
// ─────────────────────────────────────────────────────────────

juce::AudioProcessorEditor* HarmonicGrooveEngineProcessor::createEditor() {
    return new HarmonicGrooveEngineEditor(*this);
}

// ─────────────────────────────────────────────────────────────
// State
// ─────────────────────────────────────────────────────────────

void HarmonicGrooveEngineProcessor::getStateInformation(juce::MemoryBlock& destData) {
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void HarmonicGrooveEngineProcessor::setStateInformation(const void* data, int sizeInBytes) {
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));
    if (xmlState && xmlState->hasTagName(parameters.state.getType())) {
        parameters.replaceState(juce::ValueTree::fromXml(*xmlState));
    }
}

} // namespace hge

// ─────────────────────────────────────────────────────────────
// Plugin instantiation
// ─────────────────────────────────────────────────────────────

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new hge::HarmonicGrooveEngineProcessor();
}
