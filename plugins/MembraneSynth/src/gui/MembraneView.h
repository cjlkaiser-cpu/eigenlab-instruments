#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "../physics/MembraneModel.h"

namespace membrane {

class MembraneView : public juce::Component, public juce::Timer {
public:
    MembraneView();
    ~MembraneView() override;

    void setMembraneModel(MembraneModel* model) { membrane = model; }
    void paint(juce::Graphics& g) override;
    void timerCallback() override;

private:
    MembraneModel* membrane = nullptr;

    const juce::Colour accent{0xfff97316};
};

} // namespace membrane
