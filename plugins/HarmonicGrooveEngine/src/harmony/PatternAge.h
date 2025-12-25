#pragma once

#include <cmath>
#include <algorithm>

namespace hge {

/**
 * Tracks the "age" of the automata pattern
 * and computes harmonic drift based on stability vs chaos
 *
 * Stable patterns → drift toward bright modes (Lydian, Major)
 * Chaotic patterns → drift toward dark modes (Phrygian, Locrian)
 */
class PatternAge {
public:
    /**
     * Update accumulators based on current state
     * @param entropy Current entropy (0-1, higher = more chaotic)
     * @param populationDelta Change in population (-1 to 1)
     */
    void update(float entropy, float populationDelta) {
        generation++;

        // System is stable: low entropy, steady population
        if (entropy < stabilityThreshold && std::abs(populationDelta) < 0.1f) {
            stabilityAccumulator += stabilityGrowth;
            chaosAccumulator *= chaosDecay;
        }
        // System is chaotic: high entropy or volatile population
        else if (entropy > chaosThreshold || std::abs(populationDelta) > 0.3f) {
            chaosAccumulator += chaosGrowth;
            stabilityAccumulator *= stabilityDecay;
        }
        // Neutral: slow decay of both
        else {
            stabilityAccumulator *= 0.99f;
            chaosAccumulator *= 0.99f;
        }

        // Clamp accumulators
        stabilityAccumulator = std::clamp(stabilityAccumulator, 0.0f, 5.0f);
        chaosAccumulator = std::clamp(chaosAccumulator, 0.0f, 5.0f);
    }

    /**
     * Get drift value: -1 (bright) to +1 (dark)
     */
    float getDrift() const {
        return std::tanh(chaosAccumulator - stabilityAccumulator);
    }

    /**
     * Reset accumulators
     */
    void reset() {
        generation = 0;
        stabilityAccumulator = 0.0f;
        chaosAccumulator = 0.0f;
    }

    // Getters for visualization
    int getGeneration() const { return generation; }
    float getStabilityAccumulator() const { return stabilityAccumulator; }
    float getChaosAccumulator() const { return chaosAccumulator; }

    // Tuning parameters
    void setStabilityThreshold(float t) { stabilityThreshold = t; }
    void setChaosThreshold(float t) { chaosThreshold = t; }
    void setStabilityGrowth(float g) { stabilityGrowth = g; }
    void setChaosGrowth(float g) { chaosGrowth = g; }

private:
    int generation = 0;

    float stabilityAccumulator = 0.0f;
    float chaosAccumulator = 0.0f;

    // Thresholds
    float stabilityThreshold = 0.3f;  // Entropy below this = stable
    float chaosThreshold = 0.7f;      // Entropy above this = chaotic

    // Growth/decay rates
    float stabilityGrowth = 0.01f;
    float chaosGrowth = 0.02f;
    float stabilityDecay = 0.98f;
    float chaosDecay = 0.95f;
};

} // namespace hge
