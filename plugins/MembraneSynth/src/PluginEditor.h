#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include "PluginProcessor.h"
#include "gui/MembraneView.h"
#include "gui/ControlPanel.h"

namespace membrane {

class MembraneSynthEditor : public juce::AudioProcessorEditor {
public:
    explicit MembraneSynthEditor(MembraneSynthProcessor&);
    ~MembraneSynthEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    MembraneSynthProcessor& processorRef;

    MembraneView membraneView;
    ControlPanel controlPanel;
    juce::MidiKeyboardComponent keyboard;

    const juce::Colour accent{0xfff97316};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MembraneSynthEditor)
};

} // namespace membrane
