#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include "PluginProcessor.h"

class ModalKeysEditor : public juce::AudioProcessorEditor,
                        private juce::Timer {
public:
    explicit ModalKeysEditor(ModalKeysProcessor&);
    ~ModalKeysEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void loadPreset(const juce::String& name);

    ModalKeysProcessor& processor;

    // Modal synthesis controls
    juce::Slider numModesSlider;
    juce::Slider inharmonicitySlider;
    juce::Slider decaySlider;
    juce::Slider decayTiltSlider;
    juce::Slider brightnessSlider;
    juce::Slider volumeSlider;

    // Labels
    juce::Label numModesLabel{"", "MODES"};
    juce::Label inharmonicityLabel{"", "INHARM"};
    juce::Label decayLabel{"", "DECAY"};
    juce::Label decayTiltLabel{"", "TILT"};
    juce::Label brightnessLabel{"", "BRIGHT"};
    juce::Label volumeLabel{"", "VOLUME"};

    // Parameter attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> numModesAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> inharmonicityAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> decayAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> decayTiltAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> brightnessAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> volumeAttachment;

    // Preset buttons
    juce::TextButton marimbaBtn{"Marimba"};
    juce::TextButton vibesBtn{"Vibraphone"};
    juce::TextButton rhodesBtn{"Rhodes"};
    juce::TextButton celestaBtn{"Celesta"};
    juce::TextButton bellsBtn{"Bells"};

    // MIDI Keyboard
    juce::MidiKeyboardState keyboardState;
    juce::MidiKeyboardComponent keyboard;

    // Colors
    const juce::Colour bgColor{0xff0a0a0f};
    const juce::Colour accentColor{0xff8b5cf6};  // Violet
    const juce::Colour resonatorColor{0xff06b6d4};  // Cyan
    const juce::Colour decayColor{0xff10b981};  // Emerald

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ModalKeysEditor)
};
