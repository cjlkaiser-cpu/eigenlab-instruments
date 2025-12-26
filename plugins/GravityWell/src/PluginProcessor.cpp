#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace gravwell {

GravityWellProcessor::GravityWellProcessor()
    : AudioProcessor(BusesProperties()
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, juce::Identifier("GravityWell"), createParameterLayout())
{
    // Setup physics callback for note triggering
    physicsEngine.setNoteCallback([this](int particleIdx, int attractorIdx, float velocity) {
        (void)particleIdx;
        float freq = harmonyMapper.getFrequencyForAttractor(attractorIdx);
        voiceManager.triggerNote(freq, velocity, static_cast<float>(currentSampleRate));
    });
}

GravityWellProcessor::~GravityWellProcessor() {}

juce::AudioProcessorValueTreeState::ParameterLayout GravityWellProcessor::createParameterLayout() {
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    // Physics
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("gravity", 1), "Gravity",
        juce::NormalisableRange<float>(0.1f, 10.0f, 0.01f), 1.0f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("damping", 1), "Damping",
        juce::NormalisableRange<float>(0.0f, 0.99f, 0.001f), 0.01f));

    params.push_back(std::make_unique<juce::AudioParameterInt>(
        juce::ParameterID("particles", 1), "Particles", 1, 8, 4));

    // Harmony
    params.push_back(std::make_unique<juce::AudioParameterInt>(
        juce::ParameterID("scale", 1), "Scale", 0, 11, 0));

    params.push_back(std::make_unique<juce::AudioParameterInt>(
        juce::ParameterID("root", 1), "Root", 0, 11, 0));

    params.push_back(std::make_unique<juce::AudioParameterInt>(
        juce::ParameterID("octave", 1), "Octave", 2, 6, 4));

    // Synth
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("brightness", 1), "Brightness",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.5f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("decay", 1), "Decay",
        juce::NormalisableRange<float>(0.1f, 10.0f, 0.1f), 2.0f));

    // FX
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("reverb", 1), "Reverb",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.4f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("delay", 1), "Delay",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.3f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("volume", 1), "Volume",
        juce::NormalisableRange<float>(-60.0f, 0.0f, 0.1f), -12.0f));

    return { params.begin(), params.end() };
}

void GravityWellProcessor::prepareToPlay(double sampleRate, int samplesPerBlock) {
    currentSampleRate = sampleRate;
    physicsInterval = static_cast<int>(sampleRate / 60.0);  // 60 fps physics

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32>(samplesPerBlock);
    spec.numChannels = 2;

    reverb.prepare(spec);
    delayL.prepare(static_cast<float>(sampleRate), 500.0f);
    delayR.prepare(static_cast<float>(sampleRate), 500.0f);
    delayL.setDelayTime(375.0f);  // Tempo-sync friendly
    delayR.setDelayTime(250.0f);
}

void GravityWellProcessor::releaseResources() {}

void GravityWellProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) {
    (void)midiMessages;

    juce::ScopedNoDenormals noDenormals;

    // Get parameters
    float gravity = *parameters.getRawParameterValue("gravity");
    float damping = *parameters.getRawParameterValue("damping");
    int particles = static_cast<int>(*parameters.getRawParameterValue("particles"));
    int scale = static_cast<int>(*parameters.getRawParameterValue("scale"));
    int root = static_cast<int>(*parameters.getRawParameterValue("root"));
    int octave = static_cast<int>(*parameters.getRawParameterValue("octave"));
    float brightness = *parameters.getRawParameterValue("brightness");
    float decay = *parameters.getRawParameterValue("decay");
    float reverbMix = *parameters.getRawParameterValue("reverb");
    float delayMix = *parameters.getRawParameterValue("delay");
    float volume = *parameters.getRawParameterValue("volume");

    // Apply parameters
    physicsEngine.setGravity(gravity);
    physicsEngine.setDamping(damping);
    physicsEngine.setActiveParticles(particles);

    harmonyMapper.setScale(static_cast<ScaleManager::Scale>(scale));
    harmonyMapper.setRootNote(root);
    harmonyMapper.setOctave(octave);

    voiceManager.setBrightness(brightness);
    voiceManager.setDecay(decay / 10.0f);  // Normalize

    reverb.setRoomSize(0.7f);
    reverb.setDamping(0.5f);
    reverb.setMix(reverbMix);

    delayL.setMix(delayMix);
    delayL.setFeedback(0.4f);
    delayR.setMix(delayMix);
    delayR.setFeedback(0.4f);

    float gain = juce::Decibels::decibelsToGain(volume);

    auto* leftChannel = buffer.getWritePointer(0);
    auto* rightChannel = buffer.getWritePointer(1);

    for (int sample = 0; sample < buffer.getNumSamples(); ++sample) {
        // Step physics at 60fps
        physicsCounter++;
        if (physicsCounter >= physicsInterval) {
            physicsCounter = 0;
            physicsEngine.step(1.0f / 60.0f);
        }

        // Generate audio
        float left = 0.0f, right = 0.0f;
        voiceManager.processSample(left, right, static_cast<float>(currentSampleRate));

        // Apply delay
        left = delayL.process(left);
        right = delayR.process(right);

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

juce::AudioProcessorEditor* GravityWellProcessor::createEditor() {
    return new GravityWellEditor(*this);
}

void GravityWellProcessor::getStateInformation(juce::MemoryBlock& destData) {
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void GravityWellProcessor::setStateInformation(const void* data, int sizeInBytes) {
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml && xml->hasTagName(parameters.state.getType())) {
        parameters.replaceState(juce::ValueTree::fromXml(*xml));
    }
}

} // namespace gravwell

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new gravwell::GravityWellProcessor();
}
