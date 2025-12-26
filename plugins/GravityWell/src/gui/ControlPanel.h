#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>

namespace gravwell {

class ControlPanel : public juce::Component {
public:
    ControlPanel(juce::AudioProcessorValueTreeState& apvts);
    ~ControlPanel() override = default;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    juce::AudioProcessorValueTreeState& parameters;

    // Sliders
    juce::Slider gravitySlider, dampingSlider, particlesSlider;
    juce::Slider scaleSlider, rootSlider, octaveSlider;
    juce::Slider brightnessSlider, decaySlider;
    juce::Slider reverbSlider, delaySlider, volumeSlider;

    // Labels
    juce::Label gravityLabel, dampingLabel, particlesLabel;
    juce::Label scaleLabel, rootLabel, octaveLabel;
    juce::Label brightnessLabel, decayLabel;
    juce::Label reverbLabel, delayLabel, volumeLabel;

    // Attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> gravityAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> dampingAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> particlesAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> scaleAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> rootAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> octaveAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> brightnessAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> decayAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> reverbAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> delayAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> volumeAttach;

    void setupSlider(juce::Slider& slider, juce::Label& label, const juce::String& name);

    const juce::Colour accent{0xff06b6d4};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ControlPanel)
};

} // namespace gravwell
