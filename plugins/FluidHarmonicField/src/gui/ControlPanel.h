#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>

namespace fluid {

class ControlPanel : public juce::Component {
public:
    ControlPanel(juce::AudioProcessorValueTreeState& apvts);
    ~ControlPanel() override = default;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    juce::AudioProcessorValueTreeState& parameters;

    // Sliders
    juce::Slider viscositySlider, diffusionSlider, turbulenceSlider;
    juce::Slider grainSizeSlider, grainDensitySlider;
    juce::Slider pitchRangeSlider, baseNoteSlider;
    juce::Slider spreadSlider, reverbSlider, volumeSlider;

    // Labels
    juce::Label viscosityLabel, diffusionLabel, turbulenceLabel;
    juce::Label grainSizeLabel, grainDensityLabel;
    juce::Label pitchRangeLabel, baseNoteLabel;
    juce::Label spreadLabel, reverbLabel, volumeLabel;

    // Attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> viscosityAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> diffusionAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> turbulenceAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> grainSizeAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> grainDensityAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> pitchRangeAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> baseNoteAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> spreadAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> reverbAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> volumeAttach;

    void setupSlider(juce::Slider& slider, juce::Label& label, const juce::String& name);

    const juce::Colour accent{0xff3b82f6};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ControlPanel)
};

} // namespace fluid
