#include "ModalBank.h"
#include <cmath>
#include <algorithm>

namespace modperc {

ModalBank::ModalBank() {
    recalculateModes();
}

void ModalBank::setFundamental(float freq) {
    fundamental = std::clamp(freq, 20.0f, 4000.0f);
    recalculateModes();
}

void ModalBank::setMaterial(int materialIndex) {
    currentMaterial = std::clamp(materialIndex, 0, 3);
    recalculateModes();
}

void ModalBank::setDecay(float decayTime) {
    decayScale = std::clamp(decayTime, 0.1f, 10.0f);
    recalculateModes();
}

void ModalBank::setBrightness(float brightness) {
    brightnessScale = std::clamp(brightness, 0.0f, 1.0f);
    recalculateModes();
}

void ModalBank::setInharmonicity(float inharm) {
    inharmonicityAmount = std::clamp(inharm, 0.0f, 1.0f);
    recalculateModes();
}

void ModalBank::setCoupling(float coupling) {
    couplingAmount = std::clamp(coupling, 0.0f, 1.0f);
}

void ModalBank::recalculateModes() {
    const float* ratios;
    switch (currentMaterial) {
        case 0: ratios = MaterialRatios::Bell; break;
        case 1: ratios = MaterialRatios::Gong; break;
        case 2: ratios = MaterialRatios::Bar; break;
        case 3: ratios = MaterialRatios::Cymbal; break;
        default: ratios = MaterialRatios::Bell;
    }

    for (int i = 0; i < NUM_MODES; ++i) {
        // Frequency with inharmonicity
        float ratio = ratios[i];

        // For Bar material, the ratios are already very high
        // We need to normalize them for reasonable frequencies
        if (currentMaterial == 2 && i > 0) {
            ratio = 1.0f + (ratio - 1.0f) * 0.01f;  // Compress bar ratios
        }

        float inharmFactor = 1.0f + inharmonicityAmount * 0.02f * static_cast<float>(i * i);
        float targetFreq = fundamental * ratio * inharmFactor;

        // Limit to Nyquist-safe range
        modes[i].frequency = std::min(targetFreq, 18000.0f);

        // Amplitude: decays with index, modulated by brightness
        float baseAmp = 1.0f / (1.0f + static_cast<float>(i) * 0.5f);
        float brightMod = std::pow(brightnessScale + 0.1f, static_cast<float>(i) / static_cast<float>(NUM_MODES));
        modes[i].amplitude = baseAmp * brightMod;

        // Damping: higher modes decay faster
        float baseDamping = 1.0f / decayScale;
        float freqDampMod = 1.0f + (modes[i].frequency / 1000.0f) * 0.5f;
        modes[i].damping = baseDamping * freqDampMod;
    }
}

void ModalBank::excite(float velocity) {
    for (auto& mode : modes) {
        mode.excite(velocity);
    }
}

void ModalBank::applyCoupling() {
    if (couplingAmount < 0.001f) return;

    // Energy transfer between neighboring modes
    for (int i = 1; i < NUM_MODES - 1; ++i) {
        float transfer = couplingAmount * 0.01f;
        float energyDelta = (modes[i-1].energy + modes[i+1].energy) * transfer;
        modes[i].energy += energyDelta;
        modes[i-1].energy -= energyDelta * 0.5f;
        modes[i+1].energy -= energyDelta * 0.5f;
    }
}

float ModalBank::processSample(float sampleRate) {
    float dt = 1.0f / sampleRate;
    float output = 0.0f;

    for (auto& mode : modes) {
        output += mode.process(dt);
    }

    applyCoupling();

    return output * 0.5f;  // Normalize output
}

void ModalBank::reset() {
    for (auto& mode : modes) {
        mode.reset();
    }
}

} // namespace modperc
