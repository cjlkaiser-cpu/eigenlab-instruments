#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"
#include "gui/GridView.h"

namespace hge {

/**
 * Main plugin editor UI
 */
class HarmonicGrooveEngineEditor : public juce::AudioProcessorEditor {
public:
    explicit HarmonicGrooveEngineEditor(HarmonicGrooveEngineProcessor&);
    ~HarmonicGrooveEngineEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void setupControls();
    void updateHarmonyDisplay();

    HarmonicGrooveEngineProcessor& processor;

    // Grid visualization
    std::unique_ptr<GridView> gridView;

    // Transport controls
    juce::TextButton playButton{"Play"};
    juce::TextButton stopButton{"Stop"};
    juce::TextButton panicButton{"Panic"};
    juce::TextButton clearButton{"Clear"};
    juce::TextButton randomButton{"Random"};

    // Pattern buttons
    juce::TextButton gliderButton{"Glider"};
    juce::TextButton pulsarButton{"Pulsar"};
    juce::TextButton gunButton{"Gun"};
    juce::TextButton rpentButton{"R-Pent"};

    // Sliders - Main
    juce::Slider bpmSlider;
    juce::Slider swingSlider;
    juce::Slider tensionSlider;
    juce::Slider volumeSlider;
    juce::Slider gridSpeedSlider;

    // Sliders - FX
    juce::Slider reverbMixSlider;
    juce::Slider reverbSizeSlider;
    juce::Slider delayMixSlider;
    juce::Slider delayFeedbackSlider;

    // Labels - Main
    juce::Label bpmLabel{"", "BPM"};
    juce::Label swingLabel{"", "Swing"};
    juce::Label tensionLabel{"", "Tension"};
    juce::Label volumeLabel{"", "Volume"};
    juce::Label speedLabel{"", "Speed"};

    // Labels - FX
    juce::Label reverbMixLabel{"", "Reverb"};
    juce::Label reverbSizeLabel{"", "Size"};
    juce::Label delayMixLabel{"", "Delay"};
    juce::Label delayFbLabel{"", "Feedback"};

    // Harmony display
    juce::Label modeLabel{"", "Mode: Ionian"};
    juce::Label tensionValueLabel{"", "0.35"};
    juce::Label populationLabel{"", "Pop: 0"};
    juce::Label generationLabel{"", "Gen: 0"};

    // Parameter attachments - Main
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> bpmAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> swingAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> tensionAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> volumeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> speedAttachment;

    // Parameter attachments - FX
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> reverbMixAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> reverbSizeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> delayMixAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> delayFeedbackAttachment;

    // Timer for UI updates
    class UITimer : public juce::Timer {
    public:
        UITimer(HarmonicGrooveEngineEditor& e) : editor(e) {}
        void timerCallback() override { editor.updateHarmonyDisplay(); }
    private:
        HarmonicGrooveEngineEditor& editor;
    };
    UITimer uiTimer{*this};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HarmonicGrooveEngineEditor)
};

} // namespace hge
