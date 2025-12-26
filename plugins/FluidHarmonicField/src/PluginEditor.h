#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"
#include "gui/FluidView.h"
#include "gui/ControlPanel.h"

namespace fluid {

class FluidHarmonicFieldEditor : public juce::AudioProcessorEditor {
public:
    explicit FluidHarmonicFieldEditor(FluidHarmonicFieldProcessor&);
    ~FluidHarmonicFieldEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    FluidHarmonicFieldProcessor& processorRef;

    FluidView fluidView;
    ControlPanel controlPanel;

    juce::TextButton resetButton{"Reset Fluid"};

    const juce::Colour accent{0xff3b82f6};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(FluidHarmonicFieldEditor)
};

} // namespace fluid
