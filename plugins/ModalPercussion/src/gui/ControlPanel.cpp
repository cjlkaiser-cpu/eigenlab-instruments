#include "ControlPanel.h"
#include <eigenlab/DesignSystem.h>

namespace modperc {

ControlPanel::ControlPanel() {
    // Setup sliders
    setupSlider(decaySlider, " s");
    setupSlider(brightnessSlider);
    setupSlider(inharmonicitySlider);
    setupSlider(couplingSlider);
    setupSlider(attackSlider);
    setupSlider(mixSlider);
    setupSlider(volumeSlider, " dB");
    setupSlider(reverbSlider);

    // Material combo box
    materialBox.addItem("Bell", 1);
    materialBox.addItem("Gong", 2);
    materialBox.addItem("Bar", 3);
    materialBox.addItem("Cymbal", 4);
    materialBox.setSelectedId(1);
    materialBox.setColour(juce::ComboBox::backgroundColourId, eigenlab::design::colors::bgTertiary);
    materialBox.setColour(juce::ComboBox::textColourId, eigenlab::design::colors::textPrimary);
    materialBox.setColour(juce::ComboBox::arrowColourId, eigenlab::design::colors::accentModal);
    addAndMakeVisible(materialBox);

    // Labels
    auto setupLabel = [this](juce::Label& label) {
        label.setFont(eigenlab::design::fonts::getSmallFont());
        label.setColour(juce::Label::textColourId, eigenlab::design::colors::textMuted);
        label.setJustificationType(juce::Justification::centred);
        addAndMakeVisible(label);
    };

    setupLabel(decayLabel);
    setupLabel(brightnessLabel);
    setupLabel(inharmonicityLabel);
    setupLabel(couplingLabel);
    setupLabel(attackLabel);
    setupLabel(materialLabel);
    setupLabel(mixLabel);
    setupLabel(volumeLabel);
    setupLabel(reverbLabel);
}

void ControlPanel::setupSlider(juce::Slider& slider, const juce::String& suffix) {
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 16);
    slider.setTextValueSuffix(suffix);
    slider.setColour(juce::Slider::rotarySliderFillColourId, eigenlab::design::colors::accentModal);
    slider.setColour(juce::Slider::rotarySliderOutlineColourId, eigenlab::design::colors::bgTertiary);
    slider.setColour(juce::Slider::textBoxTextColourId, eigenlab::design::colors::textPrimary);
    slider.setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    addAndMakeVisible(slider);
}

void ControlPanel::paint(juce::Graphics& g) {
    auto bounds = getLocalBounds().toFloat();
    eigenlab::design::drawPanel(g, bounds, eigenlab::design::colors::bgPanel);

    // Section dividers
    auto third = bounds.getWidth() / 3.0f;

    g.setColour(eigenlab::design::colors::textMuted.withAlpha(0.2f));
    g.drawLine(third, 10.0f, third, bounds.getHeight() - 10.0f, 1.0f);
    g.drawLine(third * 2, 10.0f, third * 2, bounds.getHeight() - 10.0f, 1.0f);

    // Section titles
    g.setFont(eigenlab::design::fonts::getSmallFont(10.0f));
    g.setColour(eigenlab::design::colors::textMuted);
    g.drawText("TIMBRE", 0, 4, static_cast<int>(third), 14, juce::Justification::centred);
    g.drawText("RESONANCE", static_cast<int>(third), 4, static_cast<int>(third), 14, juce::Justification::centred);
    g.drawText("OUTPUT", static_cast<int>(third * 2), 4, static_cast<int>(third), 14, juce::Justification::centred);
}

void ControlPanel::resized() {
    auto bounds = getLocalBounds().reduced(8);
    bounds.removeFromTop(18);  // Space for section titles

    auto third = bounds.getWidth() / 3;
    auto knobSize = 60;
    auto labelHeight = 16;
    auto spacing = 4;

    // Section 1: Timbre (material, attack, brightness)
    auto section1 = bounds.removeFromLeft(third).reduced(4);
    {
        auto row1 = section1.removeFromTop(knobSize + labelHeight + spacing);
        auto knob1 = row1.removeFromLeft(knobSize + 10);
        materialLabel.setBounds(knob1.removeFromBottom(labelHeight));
        materialBox.setBounds(knob1.reduced(2, 10));

        auto knob2 = row1.removeFromLeft(knobSize + 10);
        attackLabel.setBounds(knob2.removeFromBottom(labelHeight));
        attackSlider.setBounds(knob2);

        auto row2 = section1.removeFromTop(knobSize + labelHeight + spacing);
        auto knob3 = row2.removeFromLeft(knobSize + 10);
        brightnessLabel.setBounds(knob3.removeFromBottom(labelHeight));
        brightnessSlider.setBounds(knob3);

        auto knob4 = row2.removeFromLeft(knobSize + 10);
        decayLabel.setBounds(knob4.removeFromBottom(labelHeight));
        decaySlider.setBounds(knob4);
    }

    // Section 2: Resonance (inharmonicity, coupling)
    auto section2 = bounds.removeFromLeft(third).reduced(4);
    {
        auto row1 = section2.removeFromTop(knobSize + labelHeight + spacing);
        auto knob1 = row1.removeFromLeft(knobSize + 10);
        inharmonicityLabel.setBounds(knob1.removeFromBottom(labelHeight));
        inharmonicitySlider.setBounds(knob1);

        auto knob2 = row1.removeFromLeft(knobSize + 10);
        couplingLabel.setBounds(knob2.removeFromBottom(labelHeight));
        couplingSlider.setBounds(knob2);
    }

    // Section 3: Output (mix, reverb, volume)
    auto section3 = bounds.reduced(4);
    {
        auto row1 = section3.removeFromTop(knobSize + labelHeight + spacing);
        auto knob1 = row1.removeFromLeft(knobSize + 10);
        mixLabel.setBounds(knob1.removeFromBottom(labelHeight));
        mixSlider.setBounds(knob1);

        auto knob2 = row1.removeFromLeft(knobSize + 10);
        reverbLabel.setBounds(knob2.removeFromBottom(labelHeight));
        reverbSlider.setBounds(knob2);

        auto row2 = section3.removeFromTop(knobSize + labelHeight + spacing);
        auto knob3 = row2.removeFromLeft(knobSize + 10);
        volumeLabel.setBounds(knob3.removeFromBottom(labelHeight));
        volumeSlider.setBounds(knob3);
    }
}

} // namespace modperc
