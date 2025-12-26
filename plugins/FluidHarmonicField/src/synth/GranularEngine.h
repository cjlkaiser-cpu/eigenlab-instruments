#pragma once
#include "Grain.h"
#include "../fluid/FluidSolver.h"
#include <array>
#include <random>

namespace fluid {

constexpr int MAX_GRAINS = 64;

class GranularEngine {
public:
    GranularEngine();

    void setFluidSolver(FluidSolver* solver) { fluidSolver = solver; }
    void setSampleRate(float sr) { sampleRate = sr; updateTriggerRate(); }

    void setGrainSize(float ms);
    void setGrainDensity(int density);
    void setPitchRange(float octaves);
    void setBaseNote(int midiNote);
    void setStereoSpread(float spread);

    void process(float& left, float& right);
    void triggerGrainsFromFluid();

private:
    std::array<Grain, MAX_GRAINS> grains;
    FluidSolver* fluidSolver = nullptr;
    float sampleRate = 44100.0f;

    float grainSizeMs = 100.0f;
    int grainDensity = 16;
    float pitchRangeOctaves = 2.0f;
    int baseNote = 60;
    float stereoSpread = 0.7f;

    int samplesSinceLastTrigger = 0;
    int samplesPerTrigger = 2756;

    std::mt19937 rng;
    std::uniform_real_distribution<float> dist{0.0f, 1.0f};

    Grain* findFreeGrain();
    float midiToFreq(float note);
    void updateTriggerRate();
};

} // namespace fluid
