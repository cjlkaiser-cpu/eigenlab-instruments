#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace membrane {

MembraneSynthProcessor::MembraneSynthProcessor()
    : AudioProcessor(BusesProperties()
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, juce::Identifier("MembraneSynth"), createParameterLayout())
{
}

MembraneSynthProcessor::~MembraneSynthProcessor() {}

juce::AudioProcessorValueTreeState::ParameterLayout MembraneSynthProcessor::createParameterLayout() {
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    // Membrane parameters
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("tension", 1), "Tension",
        juce::NormalisableRange<float>(0.1f, 10.0f, 0.01f), 1.0f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("radius", 1), "Radius",
        juce::NormalisableRange<float>(0.1f, 2.0f, 0.01f), 0.5f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("damping", 1), "Damping",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.3f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("stiffness", 1), "Stiffness",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.1f));

    params.push_back(std::make_unique<juce::AudioParameterInt>(
        juce::ParameterID("material", 1), "Material", 0, 3, 0));

    // FX
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("reverb", 1), "Reverb",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.3f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("volume", 1), "Volume",
        juce::NormalisableRange<float>(-60.0f, 0.0f, 0.1f), -12.0f));

    return { params.begin(), params.end() };
}

void MembraneSynthProcessor::prepareToPlay(double sampleRate, int samplesPerBlock) {
    currentSampleRate = sampleRate;

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32>(samplesPerBlock);
    spec.numChannels = 2;

    reverb.prepare(spec);
    limiterL.setThreshold(-3.0f);
    limiterL.setRelease(50.0f, static_cast<float>(sampleRate));
    limiterR.setThreshold(-3.0f);
    limiterR.setRelease(50.0f, static_cast<float>(sampleRate));
}

void MembraneSynthProcessor::releaseResources() {}

void MembraneSynthProcessor::setStrikePosition(float x, float y) {
    strikeX.store(x);
    strikeY.store(y);
}

void MembraneSynthProcessor::handleMidi(const juce::MidiMessage& message) {
    if (message.isNoteOn()) {
        voiceManager.noteOn(message.getNoteNumber(),
                           message.getFloatVelocity(),
                           static_cast<float>(currentSampleRate));
    }
    else if (message.isNoteOff()) {
        voiceManager.noteOff(message.getNoteNumber());
    }
    else if (message.isAllNotesOff()) {
        voiceManager.allNotesOff();
    }
}

void MembraneSynthProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) {
    juce::ScopedNoDenormals noDenormals;

    // Get parameters
    float tension = *parameters.getRawParameterValue("tension");
    float radius = *parameters.getRawParameterValue("radius");
    float damping = *parameters.getRawParameterValue("damping");
    float stiffness = *parameters.getRawParameterValue("stiffness");
    int material = static_cast<int>(*parameters.getRawParameterValue("material"));
    float reverbMix = *parameters.getRawParameterValue("reverb");
    float volume = *parameters.getRawParameterValue("volume");

    // Apply parameters
    voiceManager.setTension(tension);
    voiceManager.setRadius(radius);
    voiceManager.setDamping(damping);
    voiceManager.setStiffness(stiffness);
    voiceManager.setMaterial(material);
    voiceManager.setStrikePosition(strikeX.load(), strikeY.load());

    reverb.setRoomSize(0.7f);
    reverb.setDamping(0.5f);
    reverb.setMix(reverbMix);

    float gain = juce::Decibels::decibelsToGain(volume);

    // Get MIDI from virtual keyboard
    keyboardState.processNextMidiBuffer(midiMessages, 0, buffer.getNumSamples(), true);

    // Process MIDI
    for (const auto metadata : midiMessages) {
        handleMidi(metadata.getMessage());
    }

    auto* leftChannel = buffer.getWritePointer(0);
    auto* rightChannel = buffer.getWritePointer(1);

    for (int sample = 0; sample < buffer.getNumSamples(); ++sample) {
        float left = 0.0f, right = 0.0f;

        // Generate audio
        voiceManager.processSample(left, right, static_cast<float>(currentSampleRate));

        // Apply reverb
        reverb.process(left, right);

        // Apply gain
        left *= gain;
        right *= gain;

        // Apply limiting
        left = limiterL.process(left);
        right = limiterR.process(right);

        leftChannel[sample] = left;
        rightChannel[sample] = right;
    }
}

juce::AudioProcessorEditor* MembraneSynthProcessor::createEditor() {
    return new MembraneSynthEditor(*this);
}

void MembraneSynthProcessor::getStateInformation(juce::MemoryBlock& destData) {
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void MembraneSynthProcessor::setStateInformation(const void* data, int sizeInBytes) {
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml && xml->hasTagName(parameters.state.getType())) {
        parameters.replaceState(juce::ValueTree::fromXml(*xml));
    }
}

} // namespace membrane

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new membrane::MembraneSynthProcessor();
}
