#pragma once
#include "BandedMode.h"
#include "Inharmonicity.h"
#include <array>
#include <cmath>

namespace modalkeys {

constexpr int MAX_MODES = 12;

/**
 * Modal Synthesis String using 2-pole resonators
 *
 * Each mode is tuned to an inharmonic partial:
 * f_n = n * f_1 * sqrt(1 + B * n^2)
 *
 * Decay is mapped to T60 (time to decay 60dB)
 */
struct BandedString
{
    std::array<BandedMode, MAX_MODES> modes{};
    int numModes = 8;

    double sampleRate = 48000.0;
    float f1 = 440.0f;
    float B = 0.0001f;  // base inharmonicity

    // Cached parameters
    float cachedInharmScale = 1.0f;
    float cachedBaseT60 = 4.0f;
    float cachedDecayTilt = 0.5f;
    float cachedBrightness = 0.7f;
    int currentNote = 60;

    void prepare(double sr)
    {
        sampleRate = sr;
        reset();
    }

    void reset()
    {
        for (auto& m : modes) m.reset();
    }

    void setNote(int midiNote, float inharmScale, float baseT60, float decayTilt)
    {
        currentNote = midiNote;
        cachedInharmScale = inharmScale;
        cachedBaseT60 = baseT60;
        cachedDecayTilt = decayTilt;

        // Calculate fundamental frequency
        f1 = 440.0f * std::pow(2.0f, (midiNote - 69) / 12.0f);

        // Get inharmonicity coefficient for this register
        B = inharmonicity::getBforNote(midiNote);
        const float Bscaled = B * inharmScale;

        for (int k = 0; k < numModes; ++k)
        {
            const int n = k + 1;

            // Inharmonic partial frequency: f_n = n * f_1 * sqrt(1 + B * n^2)
            const float fn = n * f1 * std::sqrt(1.0f + Bscaled * n * n);

            // Higher partials decay faster based on decayTilt
            // decayTilt = 0: all modes same decay
            // decayTilt = 1: aggressive high frequency decay (1/sqrt(n))
            const float t60 = baseT60 * std::pow(1.0f / std::sqrt(static_cast<float>(n)), decayTilt);

            modes[k].setResonator(fn, t60, sampleRate);

            // 1/n spectrum (piano-like)
            modes[k].gain = 1.0f / static_cast<float>(n);
        }
    }

    void setNumModes(int n)
    {
        numModes = std::clamp(n, 1, MAX_MODES);
    }

    void setBrightness(float b)
    {
        cachedBrightness = std::clamp(b, 0.0f, 1.0f);
    }

    void excite(float velocity)
    {
        // Brightness controls energy distribution across partials
        // Low brightness = mostly fundamental
        // High brightness = more energy in upper partials
        for (int k = 0; k < numModes; ++k)
        {
            const int n = k + 1;

            // Base excitation scaled by 1/n
            float baseAmp = velocity / static_cast<float>(n);

            // Brightness boosts upper partials
            float brightBoost = 1.0f + cachedBrightness * (static_cast<float>(k) / numModes);

            float exciteAmp = baseAmp * brightBoost;

            // Feed impulse to each resonator
            (void)modes[k].process(exciteAmp);
        }
    }

    inline float process()
    {
        float y = 0.0f;
        for (int k = 0; k < numModes; ++k)
        {
            y += modes[k].process(0.0f);
        }
        // Normalize by sqrt(numModes) to keep consistent level
        return y * (1.0f / std::sqrt(static_cast<float>(numModes)));
    }

    bool isActive() const
    {
        for (int k = 0; k < numModes; ++k)
        {
            if (modes[k].getEnergy() > 0.0001f) return true;
        }
        return false;
    }

    // For visualization
    std::array<float, MAX_MODES> getModeEnergies() const
    {
        std::array<float, MAX_MODES> energies{};
        for (int k = 0; k < numModes; ++k)
        {
            energies[k] = modes[k].getEnergy();
        }
        return energies;
    }

    int getNumModes() const { return numModes; }
    float getFundamental() const { return f1; }
    float getInharmonicityB() const { return B * cachedInharmScale; }
};

} // namespace modalkeys
