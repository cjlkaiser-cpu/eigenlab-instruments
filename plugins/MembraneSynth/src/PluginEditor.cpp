#include "PluginEditor.h"

namespace membrane {

MembraneSynthEditor::MembraneSynthEditor(MembraneSynthProcessor& p)
    : AudioProcessorEditor(&p),
      processorRef(p),
      controlPanel(p.getParameters()),
      keyboard(p.getKeyboardState(), juce::MidiKeyboardComponent::horizontalKeyboard)
{
    // Get first active voice for visualization (or create a dummy)
    auto* voice = processorRef.getVoiceManager().getFirstActiveVoice();
    if (voice) {
        membraneView.setMembraneModel(&voice->getModel());
    }

    addAndMakeVisible(membraneView);
    addAndMakeVisible(controlPanel);

    // Setup keyboard
    keyboard.setColour(juce::MidiKeyboardComponent::keyDownOverlayColourId, accent);
    keyboard.setColour(juce::MidiKeyboardComponent::whiteNoteColourId, juce::Colour(0xffe8e8ec));
    keyboard.setColour(juce::MidiKeyboardComponent::blackNoteColourId, juce::Colour(0xff2a2a35));
    addAndMakeVisible(keyboard);

    // Connect strike control to processor
    controlPanel.getStrikeControl().onPositionChanged = [this](float x, float y) {
        processorRef.setStrikePosition(x, y);
    };

    setSize(900, 600);
}

MembraneSynthEditor::~MembraneSynthEditor() {}

void MembraneSynthEditor::paint(juce::Graphics& g) {
    g.fillAll(juce::Colour(0xff0a0a0f));

    // Title
    g.setColour(accent);
    g.setFont(juce::FontOptions(24.0f).withStyle("Bold"));
    g.drawText("MEMBRANE SYNTH", 20, 10, 300, 30, juce::Justification::left);

    // Subtitle
    g.setColour(juce::Colour(0xff9090a0));
    g.setFont(juce::FontOptions(12.0f));
    g.drawText("Bessel Modal Synthesis", 20, 35, 200, 20, juce::Justification::left);

    // Update membrane view with active voice
    auto* voice = processorRef.getVoiceManager().getFirstActiveVoice();
    if (voice) {
        membraneView.setMembraneModel(&voice->getModel());
    }
}

void MembraneSynthEditor::resized() {
    auto bounds = getLocalBounds();

    // Keyboard at bottom
    keyboard.setBounds(bounds.removeFromBottom(80));

    // Title area
    bounds.removeFromTop(60);

    // Control panel on right
    auto controlArea = bounds.removeFromRight(250);
    controlPanel.setBounds(controlArea);

    // Membrane view fills the rest
    membraneView.setBounds(bounds.reduced(10));
}

} // namespace membrane
