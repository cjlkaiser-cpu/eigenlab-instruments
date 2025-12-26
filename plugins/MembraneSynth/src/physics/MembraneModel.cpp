#include "MembraneModel.h"
#include <algorithm>

namespace membrane {

MembraneModel::MembraneModel() {
    recalculateModes();
}

void MembraneModel::setFundamental(float freq) {
    fundamental = std::clamp(freq, 20.0f, 2000.0f);
    recalculateModes();
}

void MembraneModel::setTension(float t) {
    tension = std::clamp(t, 0.1f, 10.0f);
    recalculateModes();
}

void MembraneModel::setRadius(float r) {
    radius = std::clamp(r, 0.1f, 2.0f);
    recalculateModes();
}

void MembraneModel::setDamping(float d) {
    dampingAmount = std::clamp(d, 0.0f, 1.0f);
    recalculateModes();
}

void MembraneModel::setStiffness(float s) {
    stiffness = std::clamp(s, 0.0f, 1.0f);
    recalculateModes();
}

void MembraneModel::setMaterial(int m) {
    material = std::clamp(m, 0, 3);
    recalculateModes();
}

void MembraneModel::setStrikePosition(float x, float y) {
    // Convert Cartesian to polar
    strikeR = std::sqrt(x*x + y*y);
    if (strikeR > 1.0f) strikeR = 1.0f;
    strikeTheta = std::atan2(y, x);

    // Recalculate mode amplitudes based on strike position
    for (int mi = 0; mi < NUM_M_MODES; ++mi) {
        for (int ni = 0; ni < NUM_N_MODES; ++ni) {
            int idx = mi * NUM_N_MODES + ni;
            modes[static_cast<size_t>(idx)].amplitude = calculateModeAmplitude(mi, ni, strikeR, strikeTheta);
        }
    }
}

float MembraneModel::calculateModeAmplitude(int mMode, int nMode, float r, float theta) {
    // Amplitude based on Bessel function at strike position
    float k = BesselZeros::getZero(mMode, nMode);
    float radialPart = 0.0f;

    // Simplified Bessel evaluation at strike point
    float x = k * r;
    if (mMode == 0) {
        radialPart = besselJ0(x);
    } else if (mMode == 1) {
        radialPart = besselJ1(x);
    } else {
        // Higher order approximation
        radialPart = besselJ0(x) * std::cos(static_cast<float>(mMode) * theta);
    }

    float angularPart = std::cos(static_cast<float>(mMode) * theta);

    // Amplitude decays for higher modes
    float modeDecay = 1.0f / (1.0f + 0.3f * static_cast<float>(mMode + nMode));

    return radialPart * angularPart * modeDecay;
}

void MembraneModel::recalculateModes() {
    // Material damping multipliers
    float materialDamp[] = {1.0f, 0.5f, 0.3f, 1.5f};  // Skin, Metal, Glass, Wood
    float materialBright[] = {0.7f, 1.0f, 1.2f, 0.5f};

    float baseDamping = (1.0f + dampingAmount * 5.0f) * materialDamp[material];

    // Fundamental frequency based on tension and radius
    // f = (k / (2π)) * sqrt(T / (ρ * h)) / a
    float f0 = fundamental * std::sqrt(tension) / radius;

    for (int mi = 0; mi < NUM_M_MODES; ++mi) {
        for (int ni = 0; ni < NUM_N_MODES; ++ni) {
            int idx = mi * NUM_N_MODES + ni;

            // Frequency ratio from Bessel zeros
            float k_mn = BesselZeros::getZero(mi, ni);
            float k_01 = BesselZeros::getZero(0, 0);
            float freqRatio = k_mn / k_01;

            // Add stiffness-based inharmonicity
            float stiffnessFactor = 1.0f + stiffness * 0.01f * freqRatio * freqRatio;

            modes[static_cast<size_t>(idx)].frequency = f0 * freqRatio * stiffnessFactor;
            modes[static_cast<size_t>(idx)].m = mi;
            modes[static_cast<size_t>(idx)].n = ni;

            // Higher modes decay faster
            modes[static_cast<size_t>(idx)].damping = baseDamping * (1.0f + 0.5f * static_cast<float>(mi + ni));

            // Amplitude (will be recalculated on strike)
            modes[static_cast<size_t>(idx)].amplitude = 1.0f / (1.0f + 0.5f * static_cast<float>(mi + ni));
            modes[static_cast<size_t>(idx)].amplitude *= materialBright[material];
        }
    }
}

void MembraneModel::excite(float velocity) {
    for (auto& mode : modes) {
        mode.excite(velocity);
    }
}

float MembraneModel::processSample(float sampleRate) {
    float dt = 1.0f / sampleRate;
    float output = 0.0f;

    for (auto& mode : modes) {
        output += mode.process(dt);
    }

    return output * 0.15f;  // Normalize
}

void MembraneModel::reset() {
    for (auto& mode : modes) {
        mode.reset();
    }
}

} // namespace membrane
