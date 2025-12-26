#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include "StrikeControl.h"

namespace membrane {

class ControlPanel : public juce::Component {
public:
    ControlPanel(juce::AudioProcessorValueTreeState& apvts);
    ~ControlPanel() override = default;

    void paint(juce::Graphics& g) override;
    void resized() override;

    StrikeControl& getStrikeControl() { return strikeControl; }

private:
    juce::AudioProcessorValueTreeState& parameters;

    // Sliders
    juce::Slider tensionSlider, radiusSlider, dampingSlider;
    juce::Slider stiffnessSlider, materialSlider;
    juce::Slider reverbSlider, volumeSlider;

    // Labels
    juce::Label tensionLabel, radiusLabel, dampingLabel;
    juce::Label stiffnessLabel, materialLabel;
    juce::Label reverbLabel, volumeLabel;

    // XY Pad
    StrikeControl strikeControl;

    // Attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> tensionAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> radiusAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> dampingAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> stiffnessAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> materialAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> reverbAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> volumeAttach;

    void setupSlider(juce::Slider& slider, juce::Label& label, const juce::String& name);

    const juce::Colour accent{0xfff97316};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ControlPanel)
};

} // namespace membrane
