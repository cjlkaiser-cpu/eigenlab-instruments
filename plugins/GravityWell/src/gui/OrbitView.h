#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "../physics/PhysicsEngine.h"

namespace gravwell {

class OrbitView : public juce::Component, public juce::Timer {
public:
    OrbitView();
    ~OrbitView() override;

    void setPhysicsEngine(PhysicsEngine* engine) { physics = engine; }
    void paint(juce::Graphics& g) override;
    void timerCallback() override;
    void mouseDown(const juce::MouseEvent& e) override;

private:
    PhysicsEngine* physics = nullptr;
    juce::Point<float> toScreen(Vec2 p) const;

    const juce::Colour accent{0xff06b6d4};
};

} // namespace gravwell
