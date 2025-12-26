#include "ControlPanel.h"

namespace gravwell {

ControlPanel::ControlPanel(juce::AudioProcessorValueTreeState& apvts)
    : parameters(apvts) {

    setupSlider(gravitySlider, gravityLabel, "Gravity");
    setupSlider(dampingSlider, dampingLabel, "Damping");
    setupSlider(particlesSlider, particlesLabel, "Particles");
    setupSlider(scaleSlider, scaleLabel, "Scale");
    setupSlider(rootSlider, rootLabel, "Root");
    setupSlider(octaveSlider, octaveLabel, "Octave");
    setupSlider(brightnessSlider, brightnessLabel, "Brightness");
    setupSlider(decaySlider, decayLabel, "Decay");
    setupSlider(reverbSlider, reverbLabel, "Reverb");
    setupSlider(delaySlider, delayLabel, "Delay");
    setupSlider(volumeSlider, volumeLabel, "Volume");

    // Create attachments
    gravityAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parameters, "gravity", gravitySlider);
    dampingAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parameters, "damping", dampingSlider);
    particlesAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parameters, "particles", particlesSlider);
    scaleAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parameters, "scale", scaleSlider);
    rootAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parameters, "root", rootSlider);
    octaveAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parameters, "octave", octaveSlider);
    brightnessAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parameters, "brightness", brightnessSlider);
    decayAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parameters, "decay", decaySlider);
    reverbAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parameters, "reverb", reverbSlider);
    delayAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parameters, "delay", delaySlider);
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
    g.drawText("PHYSICS", 10, 5, 200, 20, juce::Justification::left);
    g.drawText("HARMONY", 10, 115, 200, 20, juce::Justification::left);
    g.drawText("SYNTH", 10, 225, 200, 20, juce::Justification::left);
    g.drawText("FX", 10, 335, 200, 20, juce::Justification::left);
}

void ControlPanel::resized() {
    const int knobWidth = 70;
    const int knobHeight = 70;
    const int labelHeight = 20;
    const int startX = 15;
    int y = 25;

    // Physics section
    gravitySlider.setBounds(startX, y, knobWidth, knobHeight);
    gravityLabel.setBounds(startX, y + knobHeight, knobWidth, labelHeight);

    dampingSlider.setBounds(startX + knobWidth + 10, y, knobWidth, knobHeight);
    dampingLabel.setBounds(startX + knobWidth + 10, y + knobHeight, knobWidth, labelHeight);

    particlesSlider.setBounds(startX + (knobWidth + 10) * 2, y, knobWidth, knobHeight);
    particlesLabel.setBounds(startX + (knobWidth + 10) * 2, y + knobHeight, knobWidth, labelHeight);

    // Harmony section
    y = 135;
    scaleSlider.setBounds(startX, y, knobWidth, knobHeight);
    scaleLabel.setBounds(startX, y + knobHeight, knobWidth, labelHeight);

    rootSlider.setBounds(startX + knobWidth + 10, y, knobWidth, knobHeight);
    rootLabel.setBounds(startX + knobWidth + 10, y + knobHeight, knobWidth, labelHeight);

    octaveSlider.setBounds(startX + (knobWidth + 10) * 2, y, knobWidth, knobHeight);
    octaveLabel.setBounds(startX + (knobWidth + 10) * 2, y + knobHeight, knobWidth, labelHeight);

    // Synth section
    y = 245;
    brightnessSlider.setBounds(startX, y, knobWidth, knobHeight);
    brightnessLabel.setBounds(startX, y + knobHeight, knobWidth, labelHeight);

    decaySlider.setBounds(startX + knobWidth + 10, y, knobWidth, knobHeight);
    decayLabel.setBounds(startX + knobWidth + 10, y + knobHeight, knobWidth, labelHeight);

    // FX section
    y = 355;
    reverbSlider.setBounds(startX, y, knobWidth, knobHeight);
    reverbLabel.setBounds(startX, y + knobHeight, knobWidth, labelHeight);

    delaySlider.setBounds(startX + knobWidth + 10, y, knobWidth, knobHeight);
    delayLabel.setBounds(startX + knobWidth + 10, y + knobHeight, knobWidth, labelHeight);

    volumeSlider.setBounds(startX + (knobWidth + 10) * 2, y, knobWidth, knobHeight);
    volumeLabel.setBounds(startX + (knobWidth + 10) * 2, y + knobHeight, knobWidth, labelHeight);
}

} // namespace gravwell
