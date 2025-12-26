#include "ModalDisplay.h"
#include <eigenlab/DesignSystem.h>

namespace modperc {

ModalDisplay::ModalDisplay() {
    startTimerHz(30);  // 30 FPS for smooth visualization
    std::fill(smoothedEnergies.begin(), smoothedEnergies.end(), 0.0f);
}

ModalDisplay::~ModalDisplay() {
    stopTimer();
}

void ModalDisplay::timerCallback() {
    if (voiceManager) {
        // Accumulate energy from all active voices
        std::array<float, NUM_MODES> totalEnergies{};
        std::fill(totalEnergies.begin(), totalEnergies.end(), 0.0f);

        for (const auto& voice : voiceManager->getVoices()) {
            if (voice.isActive()) {
                const auto& modes = voice.getModalBank().getModes();
                for (int i = 0; i < NUM_MODES; ++i) {
                    totalEnergies[static_cast<size_t>(i)] += modes[static_cast<size_t>(i)].energy;
                }
            }
        }

        // Smooth with decay
        for (int i = 0; i < NUM_MODES; ++i) {
            smoothedEnergies[static_cast<size_t>(i)] =
                smoothedEnergies[static_cast<size_t>(i)] * 0.85f +
                totalEnergies[static_cast<size_t>(i)] * 0.15f;
        }

        repaint();
    }
}

void ModalDisplay::paint(juce::Graphics& g) {
    auto bounds = getLocalBounds().toFloat();

    // Background panel
    eigenlab::design::drawPanel(g, bounds, eigenlab::design::colors::bgSecondary);

    // Title
    g.setFont(eigenlab::design::fonts::getSmallFont());
    g.setColour(eigenlab::design::colors::textMuted);
    g.drawText("MODAL SPECTRUM", bounds.removeFromTop(18.0f),
               juce::Justification::centred);

    if (!voiceManager) return;

    // Bar visualization area
    auto vizArea = bounds.reduced(4.0f, 2.0f);
    float barWidth = vizArea.getWidth() / static_cast<float>(NUM_MODES);
    float maxHeight = vizArea.getHeight() - 4.0f;

    // Draw bars
    for (int i = 0; i < NUM_MODES; ++i) {
        float energy = std::min(smoothedEnergies[static_cast<size_t>(i)], 1.0f);
        float barHeight = energy * maxHeight;

        if (barHeight < 1.0f) barHeight = 1.0f;  // Minimum visible height

        float x = vizArea.getX() + static_cast<float>(i) * barWidth + 1.0f;
        float y = vizArea.getBottom() - barHeight;

        // Color gradient based on frequency (index)
        float freqNorm = static_cast<float>(i) / static_cast<float>(NUM_MODES);
        auto barColor = accent.interpolatedWith(accentBright, freqNorm)
                            .withAlpha(0.4f + energy * 0.6f);

        g.setColour(barColor);
        g.fillRoundedRectangle(x, y, barWidth - 2.0f, barHeight, 1.0f);

        // Glow on active modes
        if (energy > 0.2f) {
            g.setColour(accent.withAlpha(energy * 0.3f));
            g.fillEllipse(x + barWidth * 0.5f - 4.0f, y - 2.0f, 8.0f, 8.0f);
        }
    }

    // Frequency markers
    g.setFont(eigenlab::design::fonts::getSmallFont(9.0f));
    g.setColour(eigenlab::design::colors::textMuted.withAlpha(0.5f));

    for (int marker : {0, 8, 16, 24, 31}) {
        float x = vizArea.getX() + static_cast<float>(marker) * barWidth;
        g.drawText(juce::String(marker + 1),
                   static_cast<int>(x),
                   static_cast<int>(vizArea.getBottom() + 1),
                   static_cast<int>(barWidth * 2),
                   12,
                   juce::Justification::left);
    }
}

} // namespace modperc
