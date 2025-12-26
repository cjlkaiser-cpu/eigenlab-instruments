#include "MembraneView.h"
#include <cmath>

namespace membrane {

MembraneView::MembraneView() {
    startTimerHz(30);
}

MembraneView::~MembraneView() {
    stopTimer();
}

void MembraneView::timerCallback() {
    repaint();
}

void MembraneView::paint(juce::Graphics& g) {
    auto bounds = getLocalBounds().toFloat();
    float cx = bounds.getCentreX();
    float cy = bounds.getCentreY();
    float maxR = std::min(cx, cy) - 10.0f;

    // Background
    g.setColour(juce::Colour(0xff12121a));
    g.fillEllipse(cx - maxR, cy - maxR, maxR * 2, maxR * 2);

    // Membrane edge
    g.setColour(accent);
    g.drawEllipse(cx - maxR, cy - maxR, maxR * 2, maxR * 2, 2.0f);

    if (!membrane) return;

    // Draw concentric rings showing displacement
    const int numRings = 8;
    const auto& modes = membrane->getModes();

    for (int ring = 1; ring <= numRings; ++ring) {
        float r = (static_cast<float>(ring) / static_cast<float>(numRings)) * maxR;

        juce::Path path;
        bool first = true;

        for (int angle = 0; angle < 64; ++angle) {
            float theta = static_cast<float>(angle) * 6.28318f / 64.0f;
            float normalizedR = static_cast<float>(ring) / static_cast<float>(numRings);

            // Sum displacement from all modes at this point
            float displacement = 0.0f;
            for (const auto& mode : modes) {
                if (mode.energy > 0.001f) {
                    float k = 2.4048f * (1.0f + static_cast<float>(mode.n));  // Approximate
                    float radial = std::cos(k * normalizedR * 3.14159f);
                    float angular = std::cos(static_cast<float>(mode.m) * theta);
                    displacement += mode.energy * mode.amplitude * radial * angular * 0.3f;
                }
            }

            float drawR = r + displacement * 20.0f;
            float px = cx + drawR * std::cos(theta);
            float py = cy + drawR * std::sin(theta);

            if (first) {
                path.startNewSubPath(px, py);
                first = false;
            } else {
                path.lineTo(px, py);
            }
        }
        path.closeSubPath();

        float energy = 0.0f;
        for (const auto& mode : modes) energy += mode.energy;
        float alpha = 0.2f + std::min(energy * 2.0f, 0.6f);

        g.setColour(accent.withAlpha(alpha));
        g.strokePath(path, juce::PathStrokeType(1.5f));
    }

    // Draw strike position
    float strikeR = membrane->getStrikeR();
    float strikeTheta = membrane->getStrikeTheta();
    float sx = cx + strikeR * maxR * std::cos(strikeTheta);
    float sy = cy + strikeR * maxR * std::sin(strikeTheta);

    g.setColour(juce::Colours::white);
    g.fillEllipse(sx - 5, sy - 5, 10, 10);
}

} // namespace membrane
