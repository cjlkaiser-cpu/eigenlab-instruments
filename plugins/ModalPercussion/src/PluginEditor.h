#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include "PluginProcessor.h"
#include "gui/ModalDisplay.h"
#include "gui/ControlPanel.h"

namespace modperc {

/**
 * Main plugin editor UI for Modal Percussion
 */
class ModalPercussionEditor : public juce::AudioProcessorEditor {
public:
    explicit ModalPercussionEditor(ModalPercussionProcessor&);
    ~ModalPercussionEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void setupParameterAttachments();

    ModalPercussionProcessor& processorRef;

    // Components
    std::unique_ptr<ModalDisplay> modalDisplay;
    std::unique_ptr<ControlPanel> controlPanel;

    // Title/branding
    juce::Label titleLabel;
    juce::Label subtitleLabel;

    // Voice count display
    juce::Label voiceCountLabel;

    // Virtual keyboard (uses processor's keyboard state)
    std::unique_ptr<juce::MidiKeyboardComponent> keyboard;

    // Parameter attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> decayAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> brightnessAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> inharmonicityAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> couplingAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attackAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> materialAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> mixAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> volumeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> reverbAttachment;

    // Timer for UI updates
    class UITimer : public juce::Timer {
    public:
        UITimer(ModalPercussionEditor& e) : editor(e) {}
        void timerCallback() override;
    private:
        ModalPercussionEditor& editor;
    };
    UITimer uiTimer{*this};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ModalPercussionEditor)
};

} // namespace modperc
