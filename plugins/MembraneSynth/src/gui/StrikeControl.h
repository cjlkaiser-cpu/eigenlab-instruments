#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <functional>

namespace membrane {

class StrikeControl : public juce::Component {
public:
    StrikeControl() {
        setInterceptsMouseClicks(true, false);
    }

    void paint(juce::Graphics& g) override {
        auto bounds = getLocalBounds().toFloat().reduced(2);

        // Background
        g.setColour(juce::Colour(0xff1a1a25));
        g.fillRoundedRectangle(bounds, 6.0f);

        // Border
        g.setColour(accent.withAlpha(0.5f));
        g.drawRoundedRectangle(bounds, 6.0f, 1.5f);

        // Crosshairs
        float cx = bounds.getCentreX();
        float cy = bounds.getCentreY();
        g.setColour(juce::Colour(0xff404050));
        g.drawLine(bounds.getX(), cy, bounds.getRight(), cy, 1.0f);
        g.drawLine(cx, bounds.getY(), cx, bounds.getBottom(), 1.0f);

        // Position indicator
        float px = bounds.getX() + (strikeX + 1.0f) * 0.5f * bounds.getWidth();
        float py = bounds.getY() + (1.0f - (strikeY + 1.0f) * 0.5f) * bounds.getHeight();

        // Glow
        g.setColour(accent.withAlpha(0.3f));
        g.fillEllipse(px - 15, py - 15, 30, 30);

        // Center dot
        g.setColour(accent);
        g.fillEllipse(px - 6, py - 6, 12, 12);

        // Label
        g.setColour(juce::Colour(0xff9090a0));
        g.setFont(11.0f);
        g.drawText("Strike Position", bounds.removeFromTop(20), juce::Justification::centred);
    }

    void mouseDown(const juce::MouseEvent& e) override {
        updatePosition(e);
    }

    void mouseDrag(const juce::MouseEvent& e) override {
        updatePosition(e);
    }

    std::function<void(float, float)> onPositionChanged;

    void setPosition(float x, float y) {
        strikeX = std::clamp(x, -1.0f, 1.0f);
        strikeY = std::clamp(y, -1.0f, 1.0f);
        repaint();
    }

private:
    float strikeX = 0.0f;
    float strikeY = 0.0f;
    const juce::Colour accent{0xfff97316};

    void updatePosition(const juce::MouseEvent& e) {
        auto bounds = getLocalBounds().toFloat().reduced(2);

        strikeX = ((e.position.x - bounds.getX()) / bounds.getWidth()) * 2.0f - 1.0f;
        strikeY = 1.0f - ((e.position.y - bounds.getY()) / bounds.getHeight()) * 2.0f;

        strikeX = std::clamp(strikeX, -1.0f, 1.0f);
        strikeY = std::clamp(strikeY, -1.0f, 1.0f);

        if (onPositionChanged) {
            onPositionChanged(strikeX, strikeY);
        }

        repaint();
    }
};

} // namespace membrane
