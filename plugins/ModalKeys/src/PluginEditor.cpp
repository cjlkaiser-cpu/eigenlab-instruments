#include "PluginEditor.h"

ModalKeysEditor::ModalKeysEditor(ModalKeysProcessor& p)
    : AudioProcessorEditor(&p),
      processor(p),
      keyboard(keyboardState, juce::MidiKeyboardComponent::horizontalKeyboard)
{
    setSize(720, 520);

    // Configure slider helper
    auto setupSlider = [this](juce::Slider& slider, juce::Label& label,
                              const juce::Colour& color, const juce::String& suffix = "") {
        slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 70, 18);
        slider.setColour(juce::Slider::rotarySliderFillColourId, color);
        slider.setColour(juce::Slider::thumbColourId, color);
        slider.setTextValueSuffix(suffix);
        addAndMakeVisible(slider);

        label.setJustificationType(juce::Justification::centred);
        label.setColour(juce::Label::textColourId, color.withAlpha(0.9f));
        label.setFont(juce::FontOptions(11.0f).withStyle("Bold"));
        addAndMakeVisible(label);
    };

    // Resonator section (cyan)
    setupSlider(numModesSlider, numModesLabel, resonatorColor);
    setupSlider(inharmonicitySlider, inharmonicityLabel, resonatorColor);
    setupSlider(brightnessSlider, brightnessLabel, resonatorColor);

    // Decay section (emerald)
    setupSlider(decaySlider, decayLabel, decayColor, " s");
    setupSlider(decayTiltSlider, decayTiltLabel, decayColor);

    // Output (violet)
    setupSlider(volumeSlider, volumeLabel, accentColor);

    // Attachments
    numModesAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        processor.parameters, "num_modes", numModesSlider);
    inharmonicityAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        processor.parameters, "inharmonicity", inharmonicitySlider);
    decayAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        processor.parameters, "decay", decaySlider);
    decayTiltAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        processor.parameters, "decay_tilt", decayTiltSlider);
    brightnessAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        processor.parameters, "brightness", brightnessSlider);
    volumeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        processor.parameters, "volume", volumeSlider);

    // Preset buttons
    auto setupButton = [this](juce::TextButton& btn, const juce::String& preset) {
        btn.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff1a1a24));
        btn.setColour(juce::TextButton::buttonOnColourId, accentColor.withAlpha(0.3f));
        btn.setColour(juce::TextButton::textColourOffId, juce::Colours::white.withAlpha(0.8f));
        btn.onClick = [this, preset]() { loadPreset(preset); };
        addAndMakeVisible(btn);
    };

    setupButton(marimbaBtn, "Marimba");
    setupButton(vibesBtn, "Vibraphone");
    setupButton(rhodesBtn, "Rhodes");
    setupButton(celestaBtn, "Celesta");
    setupButton(bellsBtn, "Bells");

    // Keyboard
    keyboard.setKeyWidth(28.0f);
    keyboard.setColour(juce::MidiKeyboardComponent::keyDownOverlayColourId, accentColor.withAlpha(0.6f));
    keyboard.setColour(juce::MidiKeyboardComponent::mouseOverKeyOverlayColourId, accentColor.withAlpha(0.3f));
    addAndMakeVisible(keyboard);

    startTimerHz(30);
}

ModalKeysEditor::~ModalKeysEditor() {
    stopTimer();
}

void ModalKeysEditor::loadPreset(const juce::String& name) {
    auto setParam = [this](const juce::String& id, float value) {
        processor.parameters.getParameter(id)->setValueNotifyingHost(value);
    };
    auto setParamRange = [this](const juce::String& id, float realValue) {
        auto range = processor.parameters.getParameterRange(id);
        processor.parameters.getParameter(id)->setValueNotifyingHost(range.convertTo0to1(realValue));
    };

    if (name == "Marimba") {
        // Warm wooden bars, moderate decay
        setParamRange("num_modes", 6);
        setParam("inharmonicity", 0.0f);  // Pure harmonics
        setParamRange("decay", 3.0f);
        setParam("decay_tilt", 0.6f);     // Higher partials decay faster
        setParam("brightness", 0.5f);
        setParam("volume", 0.8f);
    }
    else if (name == "Vibraphone") {
        // Metallic bars, long sustain with motor vibrato feel
        setParamRange("num_modes", 8);
        setParam("inharmonicity", 0.15f);  // Slight inharmonicity
        setParamRange("decay", 6.0f);      // Long sustain
        setParam("decay_tilt", 0.3f);      // Even decay across partials
        setParam("brightness", 0.7f);
        setParam("volume", 0.8f);
    }
    else if (name == "Rhodes") {
        // Electric piano tines
        setParamRange("num_modes", 10);
        setParam("inharmonicity", 0.4f);   // Tine inharmonicity
        setParamRange("decay", 4.0f);
        setParam("decay_tilt", 0.5f);
        setParam("brightness", 0.6f);
        setParam("volume", 0.85f);
    }
    else if (name == "Celesta") {
        // Bright, bell-like, short decay
        setParamRange("num_modes", 8);
        setParam("inharmonicity", 0.2f);
        setParamRange("decay", 2.0f);      // Short decay
        setParam("decay_tilt", 0.4f);
        setParam("brightness", 0.9f);      // Very bright
        setParam("volume", 0.75f);
    }
    else if (name == "Bells") {
        // Church bells, very inharmonic, long decay
        setParamRange("num_modes", 12);
        setParam("inharmonicity", 1.0f);   // Full inharmonicity
        setParamRange("decay", 8.0f);      // Very long
        setParam("decay_tilt", 0.2f);      // All partials sustain
        setParam("brightness", 0.8f);
        setParam("volume", 0.7f);
    }
}

void ModalKeysEditor::timerCallback() {
    juce::MidiBuffer incomingMidi;
    keyboardState.processNextMidiBuffer(incomingMidi, 0, 512, true);

    for (const auto metadata : incomingMidi) {
        auto message = metadata.getMessage();
        if (message.isNoteOn()) {
            processor.getVoiceManager().noteOn(message.getNoteNumber(),
                                                message.getVelocity() / 127.0f);
        } else if (message.isNoteOff()) {
            processor.getVoiceManager().noteOff(message.getNoteNumber());
        }
    }

    repaint();
}

void ModalKeysEditor::paint(juce::Graphics& g) {
    g.fillAll(bgColor);

    // Title
    g.setColour(accentColor);
    g.setFont(juce::FontOptions(28.0f).withStyle("Bold"));
    g.drawText("MODAL KEYS", 0, 10, getWidth(), 35, juce::Justification::centred);

    // Subtitle
    g.setColour(juce::Colours::white.withAlpha(0.5f));
    g.setFont(juce::FontOptions(12.0f));
    g.drawText("2-Pole Resonator Bank", 0, 38, getWidth(), 18, juce::Justification::centred);

    // Equation box
    juce::Rectangle<int> eqBox(40, 60, getWidth() - 80, 50);
    g.setColour(juce::Colour(0xff15151f));
    g.fillRoundedRectangle(eqBox.toFloat(), 8.0f);
    g.setColour(resonatorColor.withAlpha(0.5f));
    g.drawRoundedRectangle(eqBox.toFloat(), 8.0f, 1.5f);

    g.setColour(juce::Colours::white);
    g.setFont(juce::FontOptions("Courier New", 15.0f, juce::Font::bold));
    g.drawText("y[n] = x[n] + 2r*cos(w)*y[n-1] - r^2*y[n-2]", eqBox.removeFromTop(28), juce::Justification::centred);

    g.setColour(juce::Colours::white.withAlpha(0.5f));
    g.setFont(juce::FontOptions(10.0f));
    g.drawText("r = 10^(-3 / T60*Fs)   |   f_n = n*f_1*sqrt(1 + B*n^2)", eqBox, juce::Justification::centred);

    // Section headers
    g.setFont(juce::FontOptions(12.0f).withStyle("Bold"));
    g.setColour(resonatorColor);
    g.drawText("RESONATORS", 40, 120, 150, 18, juce::Justification::left);

    g.setColour(decayColor);
    g.drawText("DECAY", 380, 120, 100, 18, juce::Justification::left);

    g.setColour(accentColor);
    g.drawText("OUTPUT", 580, 120, 100, 18, juce::Justification::left);

    // Voice count
    g.setColour(juce::Colours::white.withAlpha(0.6f));
    g.setFont(juce::FontOptions(11.0f));
    int voiceCount = processor.getVoiceManager().getActiveVoiceCount();
    g.drawText("Voices: " + juce::String(voiceCount) + "/16",
               getWidth() - 100, 15, 90, 20, juce::Justification::right);
}

void ModalKeysEditor::resized() {
    int knobW = 100;
    int knobH = 90;
    int labelH = 18;
    int margin = 40;

    // Row 1: All controls (y = 140)
    int row1Y = 140;

    // Resonator controls (3 knobs)
    numModesLabel.setBounds(margin, row1Y, knobW, labelH);
    numModesSlider.setBounds(margin, row1Y + labelH, knobW, knobH);

    inharmonicityLabel.setBounds(margin + knobW, row1Y, knobW, labelH);
    inharmonicitySlider.setBounds(margin + knobW, row1Y + labelH, knobW, knobH);

    brightnessLabel.setBounds(margin + knobW * 2, row1Y, knobW, labelH);
    brightnessSlider.setBounds(margin + knobW * 2, row1Y + labelH, knobW, knobH);

    // Decay controls (2 knobs)
    int decayX = margin + knobW * 3 + 20;
    decayLabel.setBounds(decayX, row1Y, knobW, labelH);
    decaySlider.setBounds(decayX, row1Y + labelH, knobW, knobH);

    decayTiltLabel.setBounds(decayX + knobW, row1Y, knobW, labelH);
    decayTiltSlider.setBounds(decayX + knobW, row1Y + labelH, knobW, knobH);

    // Volume (1 knob)
    int volX = decayX + knobW * 2 + 20;
    volumeLabel.setBounds(volX, row1Y, knobW, labelH);
    volumeSlider.setBounds(volX, row1Y + labelH, knobW, knobH);

    // Preset buttons (y = 265)
    int btnY = 265;
    int btnW = 110;
    int btnH = 28;
    int btnGap = 12;
    marimbaBtn.setBounds(margin, btnY, btnW, btnH);
    vibesBtn.setBounds(margin + (btnW + btnGap), btnY, btnW, btnH);
    rhodesBtn.setBounds(margin + (btnW + btnGap) * 2, btnY, btnW, btnH);
    celestaBtn.setBounds(margin + (btnW + btnGap) * 3, btnY, btnW, btnH);
    bellsBtn.setBounds(margin + (btnW + btnGap) * 4, btnY, btnW, btnH);

    // Keyboard at bottom
    keyboard.setBounds(20, 310, getWidth() - 40, 195);
}
