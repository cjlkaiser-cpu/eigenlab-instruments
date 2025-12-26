#include "OrbitView.h"

namespace gravwell {

OrbitView::OrbitView() {
    startTimerHz(60);
}

OrbitView::~OrbitView() {
    stopTimer();
}

void OrbitView::timerCallback() {
    repaint();
}

juce::Point<float> OrbitView::toScreen(Vec2 p) const {
    float cx = getWidth() * 0.5f;
    float cy = getHeight() * 0.5f;
    float scale = std::min(cx, cy) * 0.9f;
    return {cx + p.x * scale, cy + p.y * scale};
}

void OrbitView::paint(juce::Graphics& g) {
    g.fillAll(juce::Colour(0xff0a0a0f));

    if (!physics) return;

    const auto& attractors = physics->getAttractors();
    const auto& particles = physics->getParticles();

    // Draw attractors
    for (const auto& att : attractors) {
        if (!att.active) continue;
        auto pos = toScreen(att.position);

        // Glow
        g.setColour(accent.withAlpha(0.2f));
        g.fillEllipse(pos.x - 20, pos.y - 20, 40, 40);

        // Core
        g.setColour(accent);
        g.fillEllipse(pos.x - 8, pos.y - 8, 16, 16);
    }

    // Draw particle trails and particles
    for (int i = 0; i < MAX_PARTICLES; ++i) {
        const auto& p = particles[i];
        if (!p.active) continue;

        // Trail
        juce::Path trail;
        bool first = true;
        for (int j = 0; j < Particle::TRAIL_LENGTH; ++j) {
            int idx = (p.trailIndex + j) % Particle::TRAIL_LENGTH;
            auto pt = toScreen(p.trail[idx]);
            if (first) {
                trail.startNewSubPath(pt);
                first = false;
            } else {
                trail.lineTo(pt);
            }
        }
        float alpha = 0.3f + (static_cast<float>(i) * 0.1f);
        g.setColour(juce::Colour(0xffffffff).withAlpha(alpha));
        g.strokePath(trail, juce::PathStrokeType(1.5f));

        // Particle
        auto pos = toScreen(p.position);
        g.setColour(juce::Colours::white);
        g.fillEllipse(pos.x - 5, pos.y - 5, 10, 10);
    }
}

void OrbitView::mouseDown(const juce::MouseEvent& e) {
    (void)e;
    if (physics) {
        physics->randomize();
    }
}

} // namespace gravwell
