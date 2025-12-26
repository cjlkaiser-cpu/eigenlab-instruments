#include "PluginEditor.h"
#include <eigenlab/DesignSystem.h>

namespace modperc {

ModalPercussionEditor::ModalPercussionEditor(ModalPercussionProcessor& p)
    : AudioProcessorEditor(&p), processorRef(p)
{
    // Modal display - create before setSize to avoid null in resized()
    modalDisplay = std::make_unique<ModalDisplay>();
    modalDisplay->setVoiceManager(&processorRef.getVoices());
    addAndMakeVisible(modalDisplay.get());

    // Control panel
    controlPanel = std::make_unique<ControlPanel>();
    addAndMakeVisible(controlPanel.get());

    // Title
    titleLabel.setText("Modal Percussion", juce::dontSendNotification);
    titleLabel.setFont(eigenlab::design::fonts::getTitleFont(24.0f));
    titleLabel.setColour(juce::Label::textColourId, eigenlab::design::colors::accentModal);
    titleLabel.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(titleLabel);

    // Subtitle
    subtitleLabel.setText("Physical Modeling Synthesis", juce::dontSendNotification);
    subtitleLabel.setFont(eigenlab::design::fonts::getSmallFont());
    subtitleLabel.setColour(juce::Label::textColourId, eigenlab::design::colors::textMuted);
    subtitleLabel.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(subtitleLabel);

    // Voice count
    voiceCountLabel.setText("Voices: 0", juce::dontSendNotification);
    voiceCountLabel.setFont(eigenlab::design::fonts::getMonoFont());
    voiceCountLabel.setColour(juce::Label::textColourId, eigenlab::design::colors::textSecondary);
    voiceCountLabel.setJustificationType(juce::Justification::centredRight);
    addAndMakeVisible(voiceCountLabel);

    // Virtual keyboard (connected to processor's keyboard state)
    keyboard = std::make_unique<juce::MidiKeyboardComponent>(
        processorRef.getKeyboardState(), juce::MidiKeyboardComponent::horizontalKeyboard);
    keyboard->setKeyWidth(28.0f);
    keyboard->setColour(juce::MidiKeyboardComponent::keyDownOverlayColourId,
                        eigenlab::design::colors::accentModal);
    keyboard->setColour(juce::MidiKeyboardComponent::whiteNoteColourId,
                        juce::Colour(0xffe8e8ec));
    keyboard->setColour(juce::MidiKeyboardComponent::blackNoteColourId,
                        juce::Colour(0xff2a2a35));
    keyboard->setWantsKeyboardFocus(true);
    keyboard->grabKeyboardFocus();
    addAndMakeVisible(keyboard.get());

    // Setup parameter connections
    setupParameterAttachments();

    // Start UI timer
    uiTimer.startTimerHz(10);

    // Set size last to trigger resized() after all components are ready
    setSize(700, 520);
}

ModalPercussionEditor::~ModalPercussionEditor() {
    uiTimer.stopTimer();
}

void ModalPercussionEditor::setupParameterAttachments() {
    auto& params = processorRef.getParameters();

    decayAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        params, "decay", controlPanel->getDecaySlider());

    brightnessAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        params, "brightness", controlPanel->getBrightnessSlider());

    inharmonicityAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        params, "inharmonicity", controlPanel->getInharmonicitySlider());

    couplingAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        params, "coupling", controlPanel->getCouplingSlider());

    attackAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        params, "attack", controlPanel->getAttackSlider());

    materialAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        params, "material", controlPanel->getMaterialBox());

    mixAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        params, "mix", controlPanel->getMixSlider());

    volumeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        params, "volume", controlPanel->getVolumeSlider());

    reverbAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        params, "reverb", controlPanel->getReverbSlider());
}

void ModalPercussionEditor::paint(juce::Graphics& g) {
    // Background
    g.fillAll(eigenlab::design::colors::bgPrimary);

    // Subtle gradient header
    juce::ColourGradient headerGradient(
        eigenlab::design::colors::bgSecondary,
        0, 0,
        eigenlab::design::colors::bgPrimary,
        0, 60,
        false);
    g.setGradientFill(headerGradient);
    g.fillRect(0, 0, getWidth(), 60);

    // Accent line
    g.setColour(eigenlab::design::colors::accentModal);
    g.fillRect(0, 58, getWidth(), 2);

    // Footer
    g.setFont(eigenlab::design::fonts::getSmallFont(10.0f));
    g.setColour(eigenlab::design::colors::textMuted);
    g.drawText("EigenLab Instruments", getLocalBounds().removeFromBottom(20),
               juce::Justification::centred);
}

void ModalPercussionEditor::resized() {
    auto bounds = getLocalBounds();

    // Header
    auto header = bounds.removeFromTop(60);
    auto headerLeft = header.removeFromLeft(header.getWidth() / 2).reduced(12, 8);
    titleLabel.setBounds(headerLeft.removeFromTop(28));
    subtitleLabel.setBounds(headerLeft);

    auto headerRight = header.reduced(12, 16);
    voiceCountLabel.setBounds(headerRight);

    // Footer
    bounds.removeFromBottom(20);

    // Main content
    bounds = bounds.reduced(12, 8);

    // Modal display (top)
    modalDisplay->setBounds(bounds.removeFromTop(100));

    bounds.removeFromTop(6);

    // Control panel (middle)
    controlPanel->setBounds(bounds.removeFromTop(200));

    bounds.removeFromTop(6);

    // Keyboard (bottom)
    keyboard->setBounds(bounds);
}

void ModalPercussionEditor::UITimer::timerCallback() {
    int voices = editor.processorRef.getVoices().getActiveVoiceCount();
    editor.voiceCountLabel.setText("Voices: " + juce::String(voices),
                                    juce::dontSendNotification);
}

} // namespace modperc
