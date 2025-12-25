#include "PluginEditor.h"
#include <eigenlab/Scale.h>

namespace hge {

// ─────────────────────────────────────────────────────────────
// Constructor / Destructor
// ─────────────────────────────────────────────────────────────

HarmonicGrooveEngineEditor::HarmonicGrooveEngineEditor(HarmonicGrooveEngineProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    // Create grid view FIRST (before setSize triggers resized)
    gridView = std::make_unique<GridView>(processor.getGrid());
    addAndMakeVisible(*gridView);

    setupControls();

    // Set size AFTER all components are created (expanded for FX row)
    setSize(950, 780);

    // Start UI update timer
    uiTimer.startTimerHz(10);
}

HarmonicGrooveEngineEditor::~HarmonicGrooveEngineEditor() {
    uiTimer.stopTimer();
}

// ─────────────────────────────────────────────────────────────
// Setup
// ─────────────────────────────────────────────────────────────

void HarmonicGrooveEngineEditor::setupControls() {
    // Transport buttons
    addAndMakeVisible(playButton);
    addAndMakeVisible(stopButton);
    addAndMakeVisible(panicButton);
    addAndMakeVisible(clearButton);
    addAndMakeVisible(randomButton);

    playButton.onClick = [this] {
        processor.setPlaying(true);
        playButton.setEnabled(false);
        stopButton.setEnabled(true);
    };

    stopButton.onClick = [this] {
        processor.setPlaying(false);
        playButton.setEnabled(true);
        stopButton.setEnabled(false);
    };
    stopButton.setEnabled(false);

    panicButton.onClick = [this] {
        processor.panic();
        playButton.setEnabled(true);
        stopButton.setEnabled(false);
    };
    panicButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xffcc3333));

    clearButton.onClick = [this] { processor.clearGrid(); };
    randomButton.onClick = [this] { processor.randomizeGrid(0.3f); };

    // Pattern buttons
    addAndMakeVisible(gliderButton);
    addAndMakeVisible(pulsarButton);
    addAndMakeVisible(gunButton);
    addAndMakeVisible(rpentButton);

    gliderButton.onClick = [this] { processor.loadPattern("glider"); };
    pulsarButton.onClick = [this] { processor.loadPattern("pulsar"); };
    gunButton.onClick = [this] { processor.loadPattern("glider_gun"); };
    rpentButton.onClick = [this] { processor.loadPattern("r_pentomino"); };

    // Sliders setup
    auto setupSlider = [this](juce::Slider& slider, juce::Label& label,
                               const juce::String& suffix = "") {
        slider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
        slider.setTextValueSuffix(suffix);
        addAndMakeVisible(slider);

        label.setJustificationType(juce::Justification::centred);
        label.attachToComponent(&slider, false);
        addAndMakeVisible(label);
    };

    setupSlider(bpmSlider, bpmLabel, " bpm");
    setupSlider(swingSlider, swingLabel, "%");
    setupSlider(tensionSlider, tensionLabel);
    setupSlider(volumeSlider, volumeLabel);
    setupSlider(gridSpeedSlider, speedLabel, "x");

    // FX sliders
    setupSlider(reverbMixSlider, reverbMixLabel);
    setupSlider(reverbSizeSlider, reverbSizeLabel);
    setupSlider(delayMixSlider, delayMixLabel);
    setupSlider(delayFeedbackSlider, delayFbLabel);

    // Parameter attachments - Main
    auto& params = processor.getParameters();
    bpmAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        params, "bpm", bpmSlider);
    swingAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        params, "swing", swingSlider);
    tensionAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        params, "tension", tensionSlider);
    volumeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        params, "masterVol", volumeSlider);
    speedAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        params, "gridSpeed", gridSpeedSlider);

    // Parameter attachments - FX
    reverbMixAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        params, "reverbMix", reverbMixSlider);
    reverbSizeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        params, "reverbSize", reverbSizeSlider);
    delayMixAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        params, "delayMix", delayMixSlider);
    delayFeedbackAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        params, "delayFeedback", delayFeedbackSlider);

    // Info labels
    addAndMakeVisible(modeLabel);
    addAndMakeVisible(tensionValueLabel);
    addAndMakeVisible(populationLabel);
    addAndMakeVisible(generationLabel);

    modeLabel.setFont(juce::Font(16.0f, juce::Font::bold));
    tensionValueLabel.setFont(juce::Font(14.0f));
    populationLabel.setFont(juce::Font(12.0f));
    generationLabel.setFont(juce::Font(12.0f));

    for (auto* label : {&modeLabel, &tensionValueLabel, &populationLabel, &generationLabel}) {
        label->setColour(juce::Label::textColourId, juce::Colours::white);
    }
}

// ─────────────────────────────────────────────────────────────
// Paint / Layout
// ─────────────────────────────────────────────────────────────

void HarmonicGrooveEngineEditor::paint(juce::Graphics& g) {
    // Background gradient
    g.setGradientFill(juce::ColourGradient(
        juce::Colour(0xff0f0f23), 0, 0,
        juce::Colour(0xff1a1a3e), 0, static_cast<float>(getHeight()),
        false
    ));
    g.fillAll();

    // Title
    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(24.0f, juce::Font::bold));
    g.drawText("Harmonic Groove Engine", 10, 10, 300, 30, juce::Justification::left);

    // Zone legend
    g.setFont(juce::Font(11.0f));
    int legendX = getWidth() - 120;
    int legendY = 50;

    g.setColour(juce::Colour(0xff4a90d9));
    g.fillRect(legendX, legendY, 12, 12);
    g.setColour(juce::Colours::white);
    g.drawText("Bass (1/4)", legendX + 18, legendY - 2, 80, 16, juce::Justification::left);

    g.setColour(juce::Colour(0xff50c878));
    g.fillRect(legendX, legendY + 18, 12, 12);
    g.setColour(juce::Colours::white);
    g.drawText("Pad (1/8)", legendX + 18, legendY + 16, 80, 16, juce::Justification::left);

    g.setColour(juce::Colour(0xffda70d6));
    g.fillRect(legendX, legendY + 36, 12, 12);
    g.setColour(juce::Colours::white);
    g.drawText("Sparkle (1/16)", legendX + 18, legendY + 34, 80, 16, juce::Justification::left);
}

void HarmonicGrooveEngineEditor::resized() {
    auto bounds = getLocalBounds();

    // Top bar (title + info)
    auto topBar = bounds.removeFromTop(50);

    // Info labels on right
    auto infoArea = topBar.removeFromRight(200);
    modeLabel.setBounds(infoArea.removeFromTop(25));
    auto row = infoArea.removeFromTop(20);
    tensionValueLabel.setBounds(row.removeFromLeft(100));
    populationLabel.setBounds(row);

    // Bottom controls (expanded for two rows of sliders)
    auto controlsArea = bounds.removeFromBottom(260);

    // Transport row
    auto transportRow = controlsArea.removeFromTop(40);
    transportRow.removeFromLeft(10);
    playButton.setBounds(transportRow.removeFromLeft(60));
    transportRow.removeFromLeft(5);
    stopButton.setBounds(transportRow.removeFromLeft(60));
    transportRow.removeFromLeft(5);
    panicButton.setBounds(transportRow.removeFromLeft(55));
    transportRow.removeFromLeft(15);
    clearButton.setBounds(transportRow.removeFromLeft(60));
    transportRow.removeFromLeft(5);
    randomButton.setBounds(transportRow.removeFromLeft(70));

    // Pattern row
    transportRow.removeFromLeft(30);
    gliderButton.setBounds(transportRow.removeFromLeft(60));
    transportRow.removeFromLeft(5);
    pulsarButton.setBounds(transportRow.removeFromLeft(60));
    transportRow.removeFromLeft(5);
    gunButton.setBounds(transportRow.removeFromLeft(50));
    transportRow.removeFromLeft(5);
    rpentButton.setBounds(transportRow.removeFromLeft(60));

    // Generation label
    generationLabel.setBounds(transportRow.removeFromRight(100));

    // Main sliders row
    controlsArea.removeFromTop(30);  // Space for labels
    auto slidersRow = controlsArea.removeFromTop(90);
    int sliderWidth = 70;
    int spacing = 15;
    int totalMainWidth = 5 * sliderWidth + 4 * spacing;
    int startX = (getWidth() - totalMainWidth) / 2;

    bpmSlider.setBounds(startX, slidersRow.getY(), sliderWidth, 70);
    swingSlider.setBounds(startX + sliderWidth + spacing, slidersRow.getY(), sliderWidth, 70);
    gridSpeedSlider.setBounds(startX + 2 * (sliderWidth + spacing), slidersRow.getY(), sliderWidth, 70);
    tensionSlider.setBounds(startX + 3 * (sliderWidth + spacing), slidersRow.getY(), sliderWidth, 70);
    volumeSlider.setBounds(startX + 4 * (sliderWidth + spacing), slidersRow.getY(), sliderWidth, 70);

    // FX sliders row
    controlsArea.removeFromTop(25);  // Space for labels
    auto fxRow = controlsArea.removeFromTop(90);
    int totalFxWidth = 4 * sliderWidth + 3 * spacing;
    int fxStartX = (getWidth() - totalFxWidth) / 2;

    reverbMixSlider.setBounds(fxStartX, fxRow.getY(), sliderWidth, 70);
    reverbSizeSlider.setBounds(fxStartX + sliderWidth + spacing, fxRow.getY(), sliderWidth, 70);
    delayMixSlider.setBounds(fxStartX + 2 * (sliderWidth + spacing), fxRow.getY(), sliderWidth, 70);
    delayFeedbackSlider.setBounds(fxStartX + 3 * (sliderWidth + spacing), fxRow.getY(), sliderWidth, 70);

    // Grid view (remaining space)
    bounds.reduce(20, 10);
    int gridSize = std::min(bounds.getWidth(), bounds.getHeight());
    int gridX = bounds.getX() + (bounds.getWidth() - gridSize) / 2;
    gridView->setBounds(gridX, bounds.getY(), gridSize, gridSize);
}

// ─────────────────────────────────────────────────────────────
// Updates
// ─────────────────────────────────────────────────────────────

void HarmonicGrooveEngineEditor::updateHarmonyDisplay() {
    const auto& harmony = processor.getHarmony();
    const auto& grid = processor.getGrid();

    // Mode name
    eigenlab::Mode mode = harmony.getCurrentMode();
    const char* modeNames[] = {"Lydian", "Ionian", "Mixolydian", "Dorian",
                                "Aeolian", "Phrygian", "Locrian"};
    modeLabel.setText(juce::String("Mode: ") + modeNames[static_cast<int>(mode)],
                      juce::dontSendNotification);

    // Tension value
    float tension = harmony.getTension();
    tensionValueLabel.setText(juce::String::formatted("Tension: %.2f", tension),
                              juce::dontSendNotification);

    // Population
    populationLabel.setText(juce::String::formatted("Pop: %d", grid.getPopulation()),
                            juce::dontSendNotification);

    // Generation
    generationLabel.setText(juce::String::formatted("Gen: %d", grid.getGeneration()),
                            juce::dontSendNotification);
}

} // namespace hge
