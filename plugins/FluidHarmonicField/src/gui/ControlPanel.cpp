#include "ControlPanel.h"

namespace fluid {

ControlPanel::ControlPanel(juce::AudioProcessorValueTreeState& apvts)
    : parameters(apvts) {

    setupSlider(viscositySlider, viscosityLabel, "Viscosity");
    setupSlider(diffusionSlider, diffusionLabel, "Diffusion");
    setupSlider(turbulenceSlider, turbulenceLabel, "Turbulence");
    setupSlider(grainSizeSlider, grainSizeLabel, "Grain Size");
    setupSlider(grainDensitySlider, grainDensityLabel, "Density");
    setupSlider(pitchRangeSlider, pitchRangeLabel, "Pitch Range");
    setupSlider(baseNoteSlider, baseNoteLabel, "Base Note");
    setupSlider(spreadSlider, spreadLabel, "Spread");
    setupSlider(reverbSlider, reverbLabel, "Reverb");
    setupSlider(volumeSlider, volumeLabel, "Volume");

    // Create attachments
    viscosityAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parameters, "viscosity", viscositySlider);
    diffusionAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parameters, "diffusion", diffusionSlider);
    turbulenceAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parameters, "turbulence", turbulenceSlider);
    grainSizeAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parameters, "grainSize", grainSizeSlider);
    grainDensityAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parameters, "grainDensity", grainDensitySlider);
    pitchRangeAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parameters, "pitchRange", pitchRangeSlider);
    baseNoteAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parameters, "baseNote", baseNoteSlider);
    spreadAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parameters, "spread", spreadSlider);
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
    g.drawText("FLUID", 10, 5, 200, 20, juce::Justification::left);
    g.drawText("GRAINS", 10, 135, 200, 20, juce::Justification::left);
    g.drawText("OUTPUT", 10, 265, 200, 20, juce::Justification::left);
}

void ControlPanel::resized() {
    const int knobWidth = 70;
    const int knobHeight = 70;
    const int labelHeight = 20;
    const int startX = 15;
    int y = 25;

    // Fluid section
    viscositySlider.setBounds(startX, y, knobWidth, knobHeight);
    viscosityLabel.setBounds(startX, y + knobHeight, knobWidth, labelHeight);

    diffusionSlider.setBounds(startX + knobWidth + 10, y, knobWidth, knobHeight);
    diffusionLabel.setBounds(startX + knobWidth + 10, y + knobHeight, knobWidth, labelHeight);

    turbulenceSlider.setBounds(startX + (knobWidth + 10) * 2, y, knobWidth, knobHeight);
    turbulenceLabel.setBounds(startX + (knobWidth + 10) * 2, y + knobHeight, knobWidth, labelHeight);

    // Grains section
    y = 155;
    grainSizeSlider.setBounds(startX, y, knobWidth, knobHeight);
    grainSizeLabel.setBounds(startX, y + knobHeight, knobWidth, labelHeight);

    grainDensitySlider.setBounds(startX + knobWidth + 10, y, knobWidth, knobHeight);
    grainDensityLabel.setBounds(startX + knobWidth + 10, y + knobHeight, knobWidth, labelHeight);

    pitchRangeSlider.setBounds(startX + (knobWidth + 10) * 2, y, knobWidth, knobHeight);
    pitchRangeLabel.setBounds(startX + (knobWidth + 10) * 2, y + knobHeight, knobWidth, labelHeight);

    // Extra grain controls
    y += knobHeight + labelHeight + 10;
    baseNoteSlider.setBounds(startX, y, knobWidth, knobHeight);
    baseNoteLabel.setBounds(startX, y + knobHeight, knobWidth, labelHeight);

    spreadSlider.setBounds(startX + knobWidth + 10, y, knobWidth, knobHeight);
    spreadLabel.setBounds(startX + knobWidth + 10, y + knobHeight, knobWidth, labelHeight);

    // Output section
    y += knobHeight + labelHeight + 30;
    reverbSlider.setBounds(startX, y, knobWidth, knobHeight);
    reverbLabel.setBounds(startX, y + knobHeight, knobWidth, labelHeight);

    volumeSlider.setBounds(startX + knobWidth + 10, y, knobWidth, knobHeight);
    volumeLabel.setBounds(startX + knobWidth + 10, y + knobHeight, knobWidth, labelHeight);
}

} // namespace fluid
