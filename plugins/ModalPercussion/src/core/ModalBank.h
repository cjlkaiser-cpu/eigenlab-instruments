#pragma once

#include "Mode.h"
#include <array>

namespace modperc {

constexpr int NUM_MODES = 32;

// Frequency ratios for different materials
namespace MaterialRatios {
    // Bell (inharmonic partials)
    constexpr float Bell[] = {
        1.0f, 1.183f, 1.506f, 1.627f, 2.0f, 2.292f, 2.538f, 2.662f,
        3.0f, 3.136f, 3.289f, 3.625f, 4.0f, 4.127f, 4.376f, 4.654f,
        5.0f, 5.102f, 5.318f, 5.567f, 6.0f, 6.089f, 6.285f, 6.512f,
        7.0f, 7.045f, 7.198f, 7.423f, 8.0f, 8.012f, 8.156f, 8.347f
    };

    // Gong (very inharmonic, clusters)
    constexpr float Gong[] = {
        1.0f, 1.089f, 1.234f, 1.412f, 1.618f, 1.732f, 1.891f, 2.0f,
        2.145f, 2.236f, 2.378f, 2.449f, 2.618f, 2.732f, 2.891f, 3.0f,
        3.162f, 3.236f, 3.414f, 3.568f, 3.732f, 3.873f, 4.0f, 4.123f,
        4.243f, 4.359f, 4.472f, 4.583f, 4.690f, 4.796f, 4.899f, 5.0f
    };

    // Metal bar (almost harmonic)
    constexpr float Bar[] = {
        1.0f, 2.756f, 5.404f, 8.933f, 13.34f, 18.64f, 24.82f, 31.87f,
        39.8f, 48.6f, 58.3f, 68.9f, 80.4f, 92.8f, 106.0f, 120.0f,
        135.0f, 151.0f, 168.0f, 186.0f, 205.0f, 225.0f, 246.0f, 268.0f,
        291.0f, 315.0f, 340.0f, 366.0f, 393.0f, 421.0f, 450.0f, 480.0f
    };

    // Cymbal (dense partials)
    constexpr float Cymbal[] = {
        1.0f, 1.347f, 1.512f, 1.890f, 2.0f, 2.156f, 2.512f, 2.789f,
        3.0f, 3.234f, 3.512f, 3.801f, 4.0f, 4.189f, 4.456f, 4.723f,
        5.0f, 5.234f, 5.512f, 5.789f, 6.0f, 6.278f, 6.556f, 6.834f,
        7.0f, 7.278f, 7.556f, 7.834f, 8.0f, 8.334f, 8.667f, 9.0f
    };
}

/**
 * Bank of 32 vibrating modes for modal synthesis
 */
class ModalBank {
public:
    ModalBank();

    void setFundamental(float freq);
    void setMaterial(int materialIndex);
    void setDecay(float decayTime);
    void setBrightness(float brightness);
    void setInharmonicity(float inharm);
    void setCoupling(float coupling);

    void excite(float velocity);
    float processSample(float sampleRate);
    void reset();

    // For visualization
    const std::array<Mode, NUM_MODES>& getModes() const { return modes; }
    float getFundamental() const { return fundamental; }
    int getMaterial() const { return currentMaterial; }

private:
    std::array<Mode, NUM_MODES> modes;
    float fundamental = 440.0f;
    float decayScale = 2.0f;
    float brightnessScale = 0.5f;
    float inharmonicityAmount = 0.1f;
    float couplingAmount = 0.3f;
    int currentMaterial = 0;

    void recalculateModes();
    void applyCoupling();
};

} // namespace modperc
