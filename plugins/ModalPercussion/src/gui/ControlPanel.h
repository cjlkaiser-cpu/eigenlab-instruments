#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_graphics/juce_graphics.h>

namespace modperc {

/**
 * Control panel with sliders and buttons
 */
class ControlPanel : public juce::Component {
public:
    ControlPanel();
    ~ControlPanel() override = default;

    void paint(juce::Graphics& g) override;
    void resized() override;

    // Slider access for parameter attachment
    juce::Slider& getDecaySlider() { return decaySlider; }
    juce::Slider& getBrightnessSlider() { return brightnessSlider; }
    juce::Slider& getInharmonicitySlider() { return inharmonicitySlider; }
    juce::Slider& getCouplingSlider() { return couplingSlider; }
    juce::Slider& getAttackSlider() { return attackSlider; }
    juce::ComboBox& getMaterialBox() { return materialBox; }
    juce::Slider& getMixSlider() { return mixSlider; }
    juce::Slider& getVolumeSlider() { return volumeSlider; }
    juce::Slider& getReverbSlider() { return reverbSlider; }

private:
    void setupSlider(juce::Slider& slider, const juce::String& suffix = "");

    // Main controls
    juce::Slider decaySlider;
    juce::Slider brightnessSlider;
    juce::Slider inharmonicitySlider;
    juce::Slider couplingSlider;
    juce::Slider attackSlider;
    juce::ComboBox materialBox;

    // Output
    juce::Slider mixSlider;
    juce::Slider volumeSlider;
    juce::Slider reverbSlider;

    // Labels
    juce::Label decayLabel{"", "Decay"};
    juce::Label brightnessLabel{"", "Brightness"};
    juce::Label inharmonicityLabel{"", "Inharm"};
    juce::Label couplingLabel{"", "Coupling"};
    juce::Label attackLabel{"", "Attack"};
    juce::Label materialLabel{"", "Material"};
    juce::Label mixLabel{"", "Mix"};
    juce::Label volumeLabel{"", "Volume"};
    juce::Label reverbLabel{"", "Reverb"};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ControlPanel)
};

} // namespace modperc
