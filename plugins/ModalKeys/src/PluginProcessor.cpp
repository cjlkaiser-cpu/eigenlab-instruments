#include "PluginProcessor.h"
#include "PluginEditor.h"

ModalKeysProcessor::ModalKeysProcessor()
    : AudioProcessor(BusesProperties()
                     .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "Parameters", createParameterLayout())
{
    numModesParam = parameters.getRawParameterValue("num_modes");
    inharmonicityParam = parameters.getRawParameterValue("inharmonicity");
    decayParam = parameters.getRawParameterValue("decay");
    decayTiltParam = parameters.getRawParameterValue("decay_tilt");
    brightnessParam = parameters.getRawParameterValue("brightness");
    volumeParam = parameters.getRawParameterValue("volume");
}

ModalKeysProcessor::~ModalKeysProcessor() {}

juce::AudioProcessorValueTreeState::ParameterLayout
ModalKeysProcessor::createParameterLayout() {
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    // Number of resonant modes (partials)
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("num_modes", 1), "Modes",
        juce::NormalisableRange<float>(4.0f, 12.0f, 1.0f),
        8.0f
    ));

    // Inharmonicity scale (0 = pure harmonics, 1 = realistic piano, 2 = exaggerated)
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("inharmonicity", 1), "Inharmonicity",
        juce::NormalisableRange<float>(0.0f, 2.0f, 0.01f),
        1.0f
    ));

    // Decay time (T60) in seconds
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("decay", 1), "Decay",
        juce::NormalisableRange<float>(0.5f, 10.0f, 0.1f),
        4.0f
    ));

    // Decay tilt - how much faster high frequencies decay
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("decay_tilt", 1), "Decay Tilt",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
        0.5f
    ));

    // Brightness - energy distribution across partials
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("brightness", 1), "Brightness",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
        0.7f
    ));

    // Master volume
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("volume", 1), "Volume",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
        0.8f
    ));

    return {params.begin(), params.end()};
}

void ModalKeysProcessor::prepareToPlay(double sampleRate, int) {
    voiceManager.prepare(static_cast<float>(sampleRate));
    limiter.prepare(static_cast<float>(sampleRate));
}

void ModalKeysProcessor::releaseResources() {}

void ModalKeysProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                       juce::MidiBuffer& midiMessages) {
    juce::ScopedNoDenormals noDenormals;

    // Update parameters
    voiceManager.setNumModes(static_cast<int>(numModesParam->load()));
    voiceManager.setInharmonicity(inharmonicityParam->load());
    voiceManager.setDecay(decayParam->load());
    voiceManager.setDecayTilt(decayTiltParam->load());
    voiceManager.setBrightness(brightnessParam->load());
    voiceManager.setVolume(volumeParam->load());

    // Process MIDI
    for (const auto metadata : midiMessages) {
        auto message = metadata.getMessage();
        if (message.isNoteOn()) {
            voiceManager.noteOn(message.getNoteNumber(),
                               message.getVelocity() / 127.0f);
        } else if (message.isNoteOff()) {
            voiceManager.noteOff(message.getNoteNumber());
        }
    }

    // Clear buffer
    buffer.clear();

    // Render audio
    auto* leftChannel = buffer.getWritePointer(0);
    auto* rightChannel = buffer.getWritePointer(1);

    for (int sample = 0; sample < buffer.getNumSamples(); ++sample) {
        float left = 0.0f, right = 0.0f;
        voiceManager.processSample(left, right);

        // Safety limiting
        limiter.process(left, right);

        leftChannel[sample] = left;
        rightChannel[sample] = right;
    }
}

juce::AudioProcessorEditor* ModalKeysProcessor::createEditor() {
    return new ModalKeysEditor(*this);
}

void ModalKeysProcessor::getStateInformation(juce::MemoryBlock& destData) {
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void ModalKeysProcessor::setStateInformation(const void* data, int sizeInBytes) {
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName(parameters.state.getType())) {
        parameters.replaceState(juce::ValueTree::fromXml(*xml));
    }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new ModalKeysProcessor();
}
