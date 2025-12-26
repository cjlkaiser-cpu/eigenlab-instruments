#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"
#include "gui/OrbitView.h"
#include "gui/ControlPanel.h"

namespace gravwell {

class GravityWellEditor : public juce::AudioProcessorEditor {
public:
    explicit GravityWellEditor(GravityWellProcessor&);
    ~GravityWellEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    GravityWellProcessor& processorRef;

    OrbitView orbitView;
    ControlPanel controlPanel;

    juce::TextButton randomizeButton{"Randomize"};
    juce::TextButton resetButton{"Reset"};

    const juce::Colour accent{0xff06b6d4};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(GravityWellEditor)
};

} // namespace gravwell
