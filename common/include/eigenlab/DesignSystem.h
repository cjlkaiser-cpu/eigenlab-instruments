#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_graphics/juce_graphics.h>

namespace eigenlab {

/**
 * Unified design system for all EigenLab instruments
 * Dark theme optimized for installations and studio use
 */
namespace design {

// ─────────────────────────────────────────────────────────────
// Color Palette
// ─────────────────────────────────────────────────────────────

namespace colors {
    // Backgrounds
    inline const juce::Colour bgPrimary   {0xff0a0a0f};
    inline const juce::Colour bgSecondary {0xff12121a};
    inline const juce::Colour bgTertiary  {0xff1a1a25};
    inline const juce::Colour bgPanel     {0xff1e1e2a};

    // Text
    inline const juce::Colour textPrimary   {0xffe8e8ec};
    inline const juce::Colour textSecondary {0xff9090a0};
    inline const juce::Colour textMuted     {0xff606070};

    // Accents per instrument
    inline const juce::Colour accentResonant  {0xffa855f7};  // Purple (resonant-graph-synth)
    inline const juce::Colour accentGroove    {0xff22c55e};  // Green (harmonic-groove-engine)
    inline const juce::Colour accentGravity   {0xff06b6d4};  // Cyan (gravity-well)
    inline const juce::Colour accentMembrane  {0xfff97316};  // Orange (membrane-synth)
    inline const juce::Colour accentFluid     {0xff3b82f6};  // Blue (fluid-harmonic)
    inline const juce::Colour accentPendulum  {0xffef4444};  // Red (pendulum-choir)
    inline const juce::Colour accentModal     {0xfff59e0b};  // Amber (modal-percussion)

    // Functional
    inline const juce::Colour success {0xff22c55e};
    inline const juce::Colour warning {0xffeab308};
    inline const juce::Colour error   {0xffef4444};

    // Modes (tension scale)
    inline const juce::Colour modeLydian     {0xfffbbf24};  // Amber (bright)
    inline const juce::Colour modeIonian     {0xff22c55e};  // Green
    inline const juce::Colour modeMixolydian {0xff06b6d4};  // Cyan
    inline const juce::Colour modeDorian     {0xff3b82f6};  // Blue
    inline const juce::Colour modeAeolian    {0xff8b5cf6};  // Purple
    inline const juce::Colour modePhrygian   {0xffec4899};  // Pink
    inline const juce::Colour modeLocrian    {0xffef4444};  // Red (dark)

    inline juce::Colour getModeColor(int modeIndex) {
        const juce::Colour modeColors[] = {
            modeLydian, modeIonian, modeMixolydian, modeDorian,
            modeAeolian, modePhrygian, modeLocrian
        };
        return modeColors[std::clamp(modeIndex, 0, 6)];
    }

    // Grid/Zones
    inline const juce::Colour zoneBass    {0xff3b82f6};  // Blue
    inline const juce::Colour zonePad     {0xff8b5cf6};  // Purple
    inline const juce::Colour zoneSparkle {0xfffbbf24};  // Amber

    // Glow effect helper
    inline juce::Colour withGlow(juce::Colour base, float intensity = 0.6f) {
        return base.withAlpha(intensity);
    }
}

// ─────────────────────────────────────────────────────────────
// Typography
// ─────────────────────────────────────────────────────────────

namespace fonts {
    inline juce::Font getUIFont(float height = 14.0f) {
        return juce::Font("Inter", height, juce::Font::plain);
    }

    inline juce::Font getMonoFont(float height = 13.0f) {
        return juce::Font(juce::Font::getDefaultMonospacedFontName(), height, juce::Font::plain);
    }

    inline juce::Font getTitleFont(float height = 18.0f) {
        return juce::Font("Inter", height, juce::Font::bold);
    }

    inline juce::Font getSmallFont(float height = 11.0f) {
        return juce::Font("Inter", height, juce::Font::plain);
    }
}

// ─────────────────────────────────────────────────────────────
// Dimensions
// ─────────────────────────────────────────────────────────────

namespace dims {
    constexpr float cornerRadius = 6.0f;
    constexpr float padding = 12.0f;
    constexpr float paddingSmall = 6.0f;
    constexpr float paddingLarge = 20.0f;

    constexpr float sliderWidth = 200.0f;
    constexpr float sliderHeight = 24.0f;
    constexpr float knobSize = 60.0f;

    constexpr float buttonHeight = 32.0f;
    constexpr float buttonWidth = 80.0f;
}

// ─────────────────────────────────────────────────────────────
// Drawing Helpers
// ─────────────────────────────────────────────────────────────

inline void drawPanel(juce::Graphics& g, juce::Rectangle<float> bounds,
                      juce::Colour bgColor = colors::bgPanel) {
    g.setColour(bgColor);
    g.fillRoundedRectangle(bounds, dims::cornerRadius);

    g.setColour(colors::textMuted.withAlpha(0.3f));
    g.drawRoundedRectangle(bounds, dims::cornerRadius, 1.0f);
}

inline void drawGlow(juce::Graphics& g, juce::Point<float> center,
                     float radius, juce::Colour color, float intensity = 0.5f) {
    for (int i = 3; i >= 0; --i) {
        float r = radius + i * radius * 0.3f;
        float alpha = intensity * (1.0f - i * 0.25f);
        g.setColour(color.withAlpha(alpha));
        g.fillEllipse(center.x - r, center.y - r, r * 2, r * 2);
    }
}

inline void drawLabeledValue(juce::Graphics& g, juce::Rectangle<float> bounds,
                             const juce::String& label, const juce::String& value,
                             juce::Colour accent = colors::textPrimary) {
    auto labelBounds = bounds.removeFromTop(bounds.getHeight() * 0.4f);
    auto valueBounds = bounds;

    g.setFont(fonts::getSmallFont());
    g.setColour(colors::textMuted);
    g.drawText(label, labelBounds, juce::Justification::centred);

    g.setFont(fonts::getMonoFont(16.0f));
    g.setColour(accent);
    g.drawText(value, valueBounds, juce::Justification::centred);
}

} // namespace design
} // namespace eigenlab
