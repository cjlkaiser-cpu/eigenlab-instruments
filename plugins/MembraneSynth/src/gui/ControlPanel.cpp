#include "ControlPanel.h"

namespace membrane {

ControlPanel::ControlPanel(juce::AudioProcessorValueTreeState& apvts)
    : parameters(apvts) {

    setupSlider(tensionSlider, tensionLabel, "Tension");
    setupSlider(radiusSlider, radiusLabel, "Radius");
    setupSlider(dampingSlider, dampingLabel, "Damping");
    setupSlider(stiffnessSlider, stiffnessLabel, "Stiffness");
    setupSlider(materialSlider, materialLabel, "Material");
    setupSlider(reverbSlider, reverbLabel, "Reverb");
    setupSlider(volumeSlider, volumeLabel, "Volume");

    addAndMakeVisible(strikeControl);

    // Create attachments
    tensionAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parameters, "tension", tensionSlider);
    radiusAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parameters, "radius", radiusSlider);
    dampingAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parameters, "damping", dampingSlider);
    stiffnessAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parameters, "stiffness", stiffnessSlider);
    materialAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parameters, "material", materialSlider);
    reverbAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parameters, "reverb", reverbSlider);
    volumeAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parameters, "volume", volumeSlider);
}

void ControlPanel::setupSlider(juce::Slider& slider, juce::Label& label, const juce::String& name) {
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 18);
    slider.setColour(juce::Slider::rotarySliderFillColourId, accent);
    slider.setColour(juce::Slider::thumbColourId, accent);
    addAndMakeVisible(slider);

    label.setText(name, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setColour(juce::Label::textColourId, juce::Colour(0xff9090a0));
    addAndMakeVisible(label);
}

void ControlPanel::paint(juce::Graphics& g) {
    g.fillAll(juce::Colour(0xff12121a));

    // Section headers
    g.setColour(accent);
    g.setFont(14.0f);
    g.drawText("MEMBRANE", 10, 5, 200, 20, juce::Justification::left);
    g.drawText("CHARACTER", 10, 135, 200, 20, juce::Justification::left);
    g.drawText("OUTPUT", 10, 365, 200, 20, juce::Justification::left);
}

void ControlPanel::resized() {
    const int knobWidth = 70;
    const int knobHeight = 70;
    const int labelHeight = 20;
    const int startX = 15;
    int y = 25;

    // Membrane section
    tensionSlider.setBounds(startX, y, knobWidth, knobHeight);
    tensionLabel.setBounds(startX, y + knobHeight, knobWidth, labelHeight);

    radiusSlider.setBounds(startX + knobWidth + 10, y, knobWidth, knobHeight);
    radiusLabel.setBounds(startX + knobWidth + 10, y + knobHeight, knobWidth, labelHeight);

    dampingSlider.setBounds(startX + (knobWidth + 10) * 2, y, knobWidth, knobHeight);
    dampingLabel.setBounds(startX + (knobWidth + 10) * 2, y + knobHeight, knobWidth, labelHeight);

    // Character section with strike control
    y = 155;
    stiffnessSlider.setBounds(startX, y, knobWidth, knobHeight);
    stiffnessLabel.setBounds(startX, y + knobHeight, knobWidth, labelHeight);

    materialSlider.setBounds(startX + knobWidth + 10, y, knobWidth, knobHeight);
    materialLabel.setBounds(startX + knobWidth + 10, y + knobHeight, knobWidth, labelHeight);

    // Strike control XY pad
    strikeControl.setBounds(startX, y + knobHeight + labelHeight + 20, 220, 120);

    // Output section
    y = 385;
    reverbSlider.setBounds(startX, y, knobWidth, knobHeight);
    reverbLabel.setBounds(startX, y + knobHeight, knobWidth, labelHeight);

    volumeSlider.setBounds(startX + knobWidth + 10, y, knobWidth, knobHeight);
    volumeLabel.setBounds(startX + knobWidth + 10, y + knobHeight, knobWidth, labelHeight);
}

} // namespace membrane
