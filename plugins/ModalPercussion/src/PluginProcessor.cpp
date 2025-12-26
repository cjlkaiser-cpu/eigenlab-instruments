#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace modperc {

ModalPercussionProcessor::ModalPercussionProcessor()
    : AudioProcessor(BusesProperties()
                     .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, juce::Identifier("ModalPercussion"),
                 {
                     std::make_unique<juce::AudioParameterFloat>(
                         juce::ParameterID{"decay", 1}, "Decay",
                         juce::NormalisableRange<float>(0.1f, 10.0f, 0.01f, 0.5f),
                         2.0f),
                     std::make_unique<juce::AudioParameterFloat>(
                         juce::ParameterID{"brightness", 1}, "Brightness",
                         juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
                         0.5f),
                     std::make_unique<juce::AudioParameterFloat>(
                         juce::ParameterID{"inharmonicity", 1}, "Inharmonicity",
                         juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
                         0.1f),
                     std::make_unique<juce::AudioParameterFloat>(
                         juce::ParameterID{"coupling", 1}, "Coupling",
                         juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
                         0.3f),
                     std::make_unique<juce::AudioParameterFloat>(
                         juce::ParameterID{"attack", 1}, "Attack Shape",
                         juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
                         0.5f),
                     std::make_unique<juce::AudioParameterInt>(
                         juce::ParameterID{"material", 1}, "Material",
                         0, 3, 0),
                     std::make_unique<juce::AudioParameterFloat>(
                         juce::ParameterID{"mix", 1}, "Mix",
                         juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
                         0.8f),
                     std::make_unique<juce::AudioParameterFloat>(
                         juce::ParameterID{"volume", 1}, "Volume",
                         juce::NormalisableRange<float>(-60.0f, 0.0f, 0.1f),
                         -12.0f),
                     std::make_unique<juce::AudioParameterFloat>(
                         juce::ParameterID{"reverb", 1}, "Reverb",
                         juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
                         0.3f)
                 })
{
    initializeParameters();
}

ModalPercussionProcessor::~ModalPercussionProcessor() {}

void ModalPercussionProcessor::initializeParameters() {
    decayParam = parameters.getRawParameterValue("decay");
    brightnessParam = parameters.getRawParameterValue("brightness");
    inharmonicityParam = parameters.getRawParameterValue("inharmonicity");
    couplingParam = parameters.getRawParameterValue("coupling");
    attackParam = parameters.getRawParameterValue("attack");
    materialParam = parameters.getRawParameterValue("material");
    mixParam = parameters.getRawParameterValue("mix");
    volumeParam = parameters.getRawParameterValue("volume");
    reverbParam = parameters.getRawParameterValue("reverb");
}

void ModalPercussionProcessor::prepareToPlay(double sampleRate, int samplesPerBlock) {
    currentSampleRate = sampleRate;
    reverb.prepare(sampleRate, samplesPerBlock);
    limiter.prepare(sampleRate, samplesPerBlock);
    limiter.setThreshold(-1.0f);
}

void ModalPercussionProcessor::releaseResources() {
    voiceManager.killAll();
}

void ModalPercussionProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                             juce::MidiBuffer& midiMessages) {
    juce::ScopedNoDenormals noDenormals;

    // Clear output
    buffer.clear();

    // Update voice parameters
    voiceManager.setDecay(decayParam->load());
    voiceManager.setBrightness(brightnessParam->load());
    voiceManager.setInharmonicity(inharmonicityParam->load());
    voiceManager.setCoupling(couplingParam->load());
    voiceManager.setAttackShape(attackParam->load());
    voiceManager.setMaterial(static_cast<int>(materialParam->load()));

    // Update reverb
    reverb.setMix(reverbParam->load());

    // Get MIDI from virtual keyboard
    keyboardState.processNextMidiBuffer(midiMessages, 0, buffer.getNumSamples(), true);

    // Process MIDI
    for (const auto metadata : midiMessages) {
        handleMidi(metadata.getMessage());
    }

    // Render audio
    float mix = mixParam->load();
    float volume = std::pow(10.0f, volumeParam->load() / 20.0f);

    auto* leftChannel = buffer.getWritePointer(0);
    auto* rightChannel = buffer.getWritePointer(1);

    for (int sample = 0; sample < buffer.getNumSamples(); ++sample) {
        float left = 0.0f, right = 0.0f;
        voiceManager.processSample(left, right, static_cast<float>(currentSampleRate));

        // Apply mix and volume
        left *= mix * volume;
        right *= mix * volume;

        leftChannel[sample] = left;
        rightChannel[sample] = right;
    }

    // Apply reverb
    reverb.process(buffer);

    // Apply limiter
    for (int sample = 0; sample < buffer.getNumSamples(); ++sample) {
        limiter.process(leftChannel[sample], rightChannel[sample]);
    }
}

void ModalPercussionProcessor::handleMidi(const juce::MidiMessage& msg) {
    if (msg.isNoteOn()) {
        float velocity = msg.getFloatVelocity();
        voiceManager.noteOn(msg.getNoteNumber(), velocity, static_cast<float>(currentSampleRate));
    }
    else if (msg.isNoteOff()) {
        voiceManager.noteOff(msg.getNoteNumber());
    }
    else if (msg.isAllNotesOff() || msg.isAllSoundOff()) {
        voiceManager.killAll();
    }
}

juce::AudioProcessorEditor* ModalPercussionProcessor::createEditor() {
    return new ModalPercussionEditor(*this);
}

void ModalPercussionProcessor::getStateInformation(juce::MemoryBlock& destData) {
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void ModalPercussionProcessor::setStateInformation(const void* data, int sizeInBytes) {
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName(parameters.state.getType())) {
        parameters.replaceState(juce::ValueTree::fromXml(*xml));
    }
}

} // namespace modperc

// Plugin instantiation
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new modperc::ModalPercussionProcessor();
}
