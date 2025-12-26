#include "FluidView.h"

namespace fluid {

FluidView::FluidView() {
    startTimerHz(30);
}

FluidView::~FluidView() {
    stopTimer();
}

void FluidView::timerCallback() {
    repaint();
}

void FluidView::paint(juce::Graphics& g) {
    auto bounds = getLocalBounds();
    g.fillAll(juce::Colour(0xff0a0a0f));

    if (!fluidSolver) return;

    float cellW = static_cast<float>(bounds.getWidth()) / static_cast<float>(GRID_SIZE);
    float cellH = static_cast<float>(bounds.getHeight()) / static_cast<float>(GRID_SIZE);

    const auto& density = fluidSolver->getDensityField();

    // Draw density field
    for (int y = 0; y < GRID_SIZE; ++y) {
        for (int x = 0; x < GRID_SIZE; ++x) {
            float d = density[static_cast<size_t>(y * GRID_SIZE + x)];
            if (d > 0.01f) {
                float alpha = std::min(d * 2.0f, 1.0f);
                g.setColour(accent.withAlpha(alpha * 0.8f));
                g.fillRect(static_cast<float>(x) * cellW, static_cast<float>(y) * cellH, cellW + 1, cellH + 1);
            }
        }
    }

    // Draw velocity vectors (sparse)
    g.setColour(juce::Colours::white.withAlpha(0.4f));
    for (int y = 2; y < GRID_SIZE - 2; y += 4) {
        for (int x = 2; x < GRID_SIZE - 2; x += 4) {
            float vx = fluidSolver->getVelocityX(x, y);
            float vy = fluidSolver->getVelocityY(x, y);
            float speed = std::sqrt(vx*vx + vy*vy);
            if (speed > 0.01f) {
                float cx = (static_cast<float>(x) + 0.5f) * cellW;
                float cy = (static_cast<float>(y) + 0.5f) * cellH;
                float len = std::min(speed * 20.0f, cellW * 3);
                float nx = vx / speed;
                float ny = vy / speed;
                g.drawLine(cx, cy, cx + nx * len, cy + ny * len, 1.5f);
            }
        }
    }

    // Border
    g.setColour(accent);
    g.drawRect(bounds, 2);
}

void FluidView::mouseDown(const juce::MouseEvent& e) {
    lastMousePos = e.position;
}

void FluidView::mouseDrag(const juce::MouseEvent& e) {
    if (!fluidSolver) return;

    float cellW = static_cast<float>(getWidth()) / static_cast<float>(GRID_SIZE);
    float cellH = static_cast<float>(getHeight()) / static_cast<float>(GRID_SIZE);

    int x = static_cast<int>(e.position.x / cellW);
    int y = static_cast<int>(e.position.y / cellH);

    if (x >= 1 && x < GRID_SIZE - 1 && y >= 1 && y < GRID_SIZE - 1) {
        // Add velocity based on mouse movement
        float dx = (e.position.x - lastMousePos.x) * 0.5f;
        float dy = (e.position.y - lastMousePos.y) * 0.5f;
        fluidSolver->addVelocity(x, y, dx, dy);
        fluidSolver->addDensity(x, y, 0.5f);
    }

    lastMousePos = e.position;
}

} // namespace fluid
