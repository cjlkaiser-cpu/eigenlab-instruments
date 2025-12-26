#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_graphics/juce_graphics.h>
#include "../core/ModalBank.h"
#include "../synth/VoiceManager.h"
#include <array>

namespace modperc {

/**
 * Real-time visualization of modal energies
 */
class ModalDisplay : public juce::Component, public juce::Timer {
public:
    ModalDisplay();
    ~ModalDisplay() override;

    void setVoiceManager(VoiceManager* vm) { voiceManager = vm; }
    void paint(juce::Graphics& g) override;
    void timerCallback() override;

private:
    VoiceManager* voiceManager = nullptr;
    std::array<float, NUM_MODES> smoothedEnergies{};

    // Amber accent color
    const juce::Colour accent{0xfff59e0b};
    const juce::Colour accentBright{0xfffbbf24};
};

} // namespace modperc
