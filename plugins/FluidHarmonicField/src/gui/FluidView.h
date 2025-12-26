#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "../fluid/FluidSolver.h"

namespace fluid {

class FluidView : public juce::Component,
                  public juce::Timer {
public:
    FluidView();
    ~FluidView() override;

    void setFluidSolver(FluidSolver* solver) { fluidSolver = solver; }
    void paint(juce::Graphics& g) override;
    void timerCallback() override;
    void mouseDown(const juce::MouseEvent& e) override;
    void mouseDrag(const juce::MouseEvent& e) override;

private:
    FluidSolver* fluidSolver = nullptr;
    juce::Point<float> lastMousePos;

    const juce::Colour accent{0xff3b82f6};
};

} // namespace fluid
