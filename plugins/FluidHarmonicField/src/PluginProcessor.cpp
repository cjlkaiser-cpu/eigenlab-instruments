#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <random>

namespace fluid {

FluidHarmonicFieldProcessor::FluidHarmonicFieldProcessor()
    : AudioProcessor(BusesProperties()
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, juce::Identifier("FluidHarmonicField"), createParameterLayout())
{
    granularEngine.setFluidSolver(&fluidSolver);
}

FluidHarmonicFieldProcessor::~FluidHarmonicFieldProcessor() {}

juce::AudioProcessorValueTreeState::ParameterLayout FluidHarmonicFieldProcessor::createParameterLayout() {
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    // Fluid parameters
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("viscosity", 1), "Viscosity",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.1f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("diffusion", 1), "Diffusion",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.05f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("turbulence", 1), "Turbulence",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.3f));

    // Grain parameters
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("grainSize", 1), "Grain Size",
        juce::NormalisableRange<float>(10.0f, 500.0f, 1.0f), 100.0f));

    params.push_back(std::make_unique<juce::AudioParameterInt>(
        juce::ParameterID("grainDensity", 1), "Grain Density", 1, 64, 16));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("pitchRange", 1), "Pitch Range",
        juce::NormalisableRange<float>(0.5f, 4.0f, 0.1f), 2.0f));

    params.push_back(std::make_unique<juce::AudioParameterInt>(
        juce::ParameterID("baseNote", 1), "Base Note", 24, 96, 60));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("spread", 1), "Stereo Spread",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.7f));

    // FX
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("reverb", 1), "Reverb",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.5f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("volume", 1), "Volume",
        juce::NormalisableRange<float>(-60.0f, 0.0f, 0.1f), -12.0f));

    return { params.begin(), params.end() };
}

void FluidHarmonicFieldProcessor::prepareToPlay(double sampleRate, int samplesPerBlock) {
    currentSampleRate = sampleRate;
    fluidStepInterval = static_cast<int>(sampleRate / 60.0);  // 60 fps physics

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32>(samplesPerBlock);
    spec.numChannels = 2;

    reverb.prepare(spec);
    chorus.prepare(spec);
    granularEngine.setSampleRate(static_cast<float>(sampleRate));
}

void FluidHarmonicFieldProcessor::releaseResources() {}

void FluidHarmonicFieldProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) {
    (void)midiMessages;

    juce::ScopedNoDenormals noDenormals;

    // Get parameters
    float viscosity = *parameters.getRawParameterValue("viscosity");
    float diffusion = *parameters.getRawParameterValue("diffusion");
    float turbulence = *parameters.getRawParameterValue("turbulence");
    float grainSize = *parameters.getRawParameterValue("grainSize");
    int grainDensity = static_cast<int>(*parameters.getRawParameterValue("grainDensity"));
    float pitchRange = *parameters.getRawParameterValue("pitchRange");
    int baseNote = static_cast<int>(*parameters.getRawParameterValue("baseNote"));
    float spread = *parameters.getRawParameterValue("spread");
    float reverbMix = *parameters.getRawParameterValue("reverb");
    float volume = *parameters.getRawParameterValue("volume");

    // Apply parameters
    fluidSolver.setViscosity(viscosity);
    fluidSolver.setDiffusion(diffusion);

    granularEngine.setGrainSize(grainSize);
    granularEngine.setGrainDensity(grainDensity);
    granularEngine.setPitchRange(pitchRange);
    granularEngine.setBaseNote(baseNote);
    granularEngine.setStereoSpread(spread);

    reverb.setRoomSize(0.7f);
    reverb.setDamping(0.5f);
    reverb.setMix(reverbMix);

    float gain = juce::Decibels::decibelsToGain(volume);

    auto* leftChannel = buffer.getWritePointer(0);
    auto* rightChannel = buffer.getWritePointer(1);

    // Random turbulence generator
    static std::mt19937 rng(42);
    std::uniform_real_distribution<float> posDist(5.0f, static_cast<float>(GRID_SIZE - 5));
    std::uniform_real_distribution<float> velDist(-1.0f, 1.0f);

    for (int sample = 0; sample < buffer.getNumSamples(); ++sample) {
        // Step fluid simulation at 60fps
        fluidStepCounter++;
        if (fluidStepCounter >= fluidStepInterval) {
            fluidStepCounter = 0;
            fluidSolver.step(1.0f / 60.0f);

            // Add random turbulence
            if (turbulence > 0.01f) {
                int tx = static_cast<int>(posDist(rng));
                int ty = static_cast<int>(posDist(rng));
                float strength = turbulence * 5.0f;
                fluidSolver.addVelocity(tx, ty, velDist(rng) * strength, velDist(rng) * strength);
                fluidSolver.addDensity(tx, ty, turbulence);
            }
        }

        // Generate audio from grains
        float left = 0.0f, right = 0.0f;
        granularEngine.process(left, right);

        // Apply reverb
        reverb.process(left, right);

        // Apply gain and soft clipping
        left *= gain;
        right *= gain;

        left = std::tanh(left);
        right = std::tanh(right);

        leftChannel[sample] = left;
        rightChannel[sample] = right;
    }
}

juce::AudioProcessorEditor* FluidHarmonicFieldProcessor::createEditor() {
    return new FluidHarmonicFieldEditor(*this);
}

void FluidHarmonicFieldProcessor::getStateInformation(juce::MemoryBlock& destData) {
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void FluidHarmonicFieldProcessor::setStateInformation(const void* data, int sizeInBytes) {
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml && xml->hasTagName(parameters.state.getType())) {
        parameters.replaceState(juce::ValueTree::fromXml(*xml));
    }
}

} // namespace fluid

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new fluid::FluidHarmonicFieldProcessor();
}
