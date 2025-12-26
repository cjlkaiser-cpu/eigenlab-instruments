#include "GranularEngine.h"
#include <algorithm>

namespace fluid {

GranularEngine::GranularEngine() : rng(std::random_device{}()) {}

void GranularEngine::setGrainSize(float ms) {
    grainSizeMs = std::clamp(ms, 10.0f, 500.0f);
}

void GranularEngine::setGrainDensity(int density) {
    grainDensity = std::clamp(density, 1, MAX_GRAINS);
    updateTriggerRate();
}

void GranularEngine::updateTriggerRate() {
    samplesPerTrigger = static_cast<int>(sampleRate / static_cast<float>(grainDensity));
    if (samplesPerTrigger < 1) samplesPerTrigger = 1;
}

void GranularEngine::setPitchRange(float octaves) {
    pitchRangeOctaves = std::clamp(octaves, 0.5f, 4.0f);
}

void GranularEngine::setBaseNote(int note) {
    baseNote = std::clamp(note, 24, 96);
}

void GranularEngine::setStereoSpread(float spread) {
    stereoSpread = std::clamp(spread, 0.0f, 1.0f);
}

float GranularEngine::midiToFreq(float note) {
    return 440.0f * std::pow(2.0f, (note - 69.0f) / 12.0f);
}

Grain* GranularEngine::findFreeGrain() {
    for (auto& g : grains) {
        if (!g.active) return &g;
    }
    return nullptr;
}

void GranularEngine::triggerGrainsFromFluid() {
    if (!fluidSolver) return;

    // Sample random points in the fluid
    int numSamples = std::min(4, grainDensity / 4 + 1);

    for (int s = 0; s < numSamples; ++s) {
        Grain* grain = findFreeGrain();
        if (!grain) break;

        // Random position in fluid
        int x = static_cast<int>(dist(rng) * static_cast<float>(GRID_SIZE - 2)) + 1;
        int y = static_cast<int>(dist(rng) * static_cast<float>(GRID_SIZE - 2)) + 1;

        // Get fluid properties
        float speed = fluidSolver->getSpeedAt(x, y);
        float vx = fluidSolver->getVelocityX(x, y);
        float vy = fluidSolver->getVelocityY(x, y);
        float pressure = std::abs(fluidSolver->getPressure(x, y));
        float vorticity = std::abs(fluidSolver->getVorticityAt(x, y));

        // Skip if fluid is too still
        if (speed < 0.01f && pressure < 0.01f) continue;

        // Map to grain parameters
        float pitchOffset = speed * pitchRangeOctaves * 12.0f;  // semitones
        pitchOffset += vorticity * 1.0f;  // slight detune from vorticity
        float note = static_cast<float>(baseNote) + pitchOffset;

        float amplitude = std::clamp(0.1f + pressure * 2.0f + speed * 0.5f, 0.0f, 0.8f);

        // Pan from velocity direction
        float angle = std::atan2(vy, vx);
        float pan = 0.5f + (angle / 3.14159f) * 0.5f * stereoSpread;

        int durationSamples = static_cast<int>(grainSizeMs * sampleRate / 1000.0f);

        grain->trigger(midiToFreq(note), amplitude, pan, durationSamples);
    }
}

void GranularEngine::process(float& left, float& right) {
    // Trigger new grains periodically
    samplesSinceLastTrigger++;
    if (samplesSinceLastTrigger >= samplesPerTrigger) {
        samplesSinceLastTrigger = 0;
        triggerGrainsFromFluid();
    }

    // Process all active grains
    float leftSum = 0.0f;
    float rightSum = 0.0f;

    for (auto& grain : grains) {
        if (grain.active) {
            float sample = grain.process(sampleRate);
            // Apply panning
            leftSum += sample * (1.0f - grain.pan);
            rightSum += sample * grain.pan;
        }
    }

    // Normalize
    float normFactor = 1.0f / std::sqrt(static_cast<float>(grainDensity) * 0.5f + 1.0f);
    left = leftSum * normFactor;
    right = rightSum * normFactor;
}

} // namespace fluid
