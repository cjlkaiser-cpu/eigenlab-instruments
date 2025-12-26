#include "PluginEditor.h"

namespace fluid {

FluidHarmonicFieldEditor::FluidHarmonicFieldEditor(FluidHarmonicFieldProcessor& p)
    : AudioProcessorEditor(&p),
      processorRef(p),
      controlPanel(p.getParameters())
{
    // Setup fluid view
    fluidView.setFluidSolver(&processorRef.getFluidSolver());
    addAndMakeVisible(fluidView);

    // Setup control panel
    addAndMakeVisible(controlPanel);

    // Setup reset button
    resetButton.setColour(juce::TextButton::buttonColourId, accent.withAlpha(0.3f));
    resetButton.setColour(juce::TextButton::textColourOffId, accent);
    resetButton.onClick = [this]() {
        processorRef.getFluidSolver().reset();
    };
    addAndMakeVisible(resetButton);

    setSize(900, 550);
}

FluidHarmonicFieldEditor::~FluidHarmonicFieldEditor() {}

void FluidHarmonicFieldEditor::paint(juce::Graphics& g) {
    g.fillAll(juce::Colour(0xff0a0a0f));

    // Title
    g.setColour(accent);
    g.setFont(juce::FontOptions(24.0f).withStyle("Bold"));
    g.drawText("FLUID HARMONIC FIELD", 20, 10, 400, 30, juce::Justification::left);

    // Subtitle
    g.setColour(juce::Colour(0xff9090a0));
    g.setFont(juce::FontOptions(12.0f));
    g.drawText("Navier-Stokes Granular Synthesis", 20, 35, 300, 20, juce::Justification::left);

    // Instructions
    g.drawText("Draw in the fluid field with mouse", 20, getHeight() - 25, 300, 20, juce::Justification::left);
}

void FluidHarmonicFieldEditor::resized() {
    auto bounds = getLocalBounds();

    // Title area
    bounds.removeFromTop(60);

    // Bottom info bar
    bounds.removeFromBottom(30);

    // Control panel on right
    auto controlArea = bounds.removeFromRight(250);
    controlPanel.setBounds(controlArea);

    // Reset button at bottom of control panel
    resetButton.setBounds(controlArea.getX() + 10, getHeight() - 70, 230, 35);

    // Fluid view fills the rest
    fluidView.setBounds(bounds.reduced(10));
}

} // namespace fluid
