#include "PluginEditor.h"

namespace gravwell {

GravityWellEditor::GravityWellEditor(GravityWellProcessor& p)
    : AudioProcessorEditor(&p),
      processorRef(p),
      controlPanel(p.getParameters())
{
    // Setup orbit view
    orbitView.setPhysicsEngine(&processorRef.getPhysicsEngine());
    addAndMakeVisible(orbitView);

    // Setup control panel
    addAndMakeVisible(controlPanel);

    // Setup buttons
    randomizeButton.setColour(juce::TextButton::buttonColourId, accent.withAlpha(0.3f));
    randomizeButton.setColour(juce::TextButton::textColourOffId, accent);
    randomizeButton.onClick = [this]() {
        processorRef.getPhysicsEngine().randomize();
    };
    addAndMakeVisible(randomizeButton);

    resetButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff2a2a35));
    resetButton.setColour(juce::TextButton::textColourOffId, juce::Colour(0xff9090a0));
    resetButton.onClick = [this]() {
        processorRef.getPhysicsEngine().reset();
    };
    addAndMakeVisible(resetButton);

    setSize(900, 500);
}

GravityWellEditor::~GravityWellEditor() {}

void GravityWellEditor::paint(juce::Graphics& g) {
    g.fillAll(juce::Colour(0xff0a0a0f));

    // Title
    g.setColour(accent);
    g.setFont(juce::Font(24.0f, juce::Font::bold));
    g.drawText("GRAVITY WELL", 20, 10, 300, 30, juce::Justification::left);

    // Subtitle
    g.setColour(juce::Colour(0xff9090a0));
    g.setFont(juce::Font(12.0f));
    g.drawText("Orbital Particle Synth", 20, 35, 200, 20, juce::Justification::left);
}

void GravityWellEditor::resized() {
    auto bounds = getLocalBounds();

    // Title area
    bounds.removeFromTop(60);

    // Control panel on right
    auto controlArea = bounds.removeFromRight(250);
    controlPanel.setBounds(controlArea);

    // Orbit view fills the rest
    orbitView.setBounds(bounds.reduced(10));

    // Buttons at bottom of control panel
    randomizeButton.setBounds(controlArea.getX() + 10, getHeight() - 45, 110, 35);
    resetButton.setBounds(controlArea.getX() + 130, getHeight() - 45, 110, 35);
}

} // namespace gravwell
