#pragma once

#include <optional>
#include <algorithm>
#include <array>
#include <eigenlab/Scale.h>
#include "PatternAge.h"
#include "ModulationZones.h"
#include "core/Grid.h"

namespace hge {

/**
 * User control interface for harmonic system
 */
struct UserControl {
    float tensionBias = 0.0f;       // -1 (bright) to +1 (dark)
    float userWeight = 0.3f;        // How much user influences (0-1)
    bool harmonicLock = false;      // Freeze current harmony

    std::optional<eigenlab::Mode> forcedMode;  // Temporary override
    float forcedModeDecay = 0.0f;              // Beats remaining

    void nudgeBrighter() { tensionBias = std::max(-1.0f, tensionBias - 0.1f); }
    void nudgeDarker()   { tensionBias = std::min(+1.0f, tensionBias + 0.1f); }
    void resetBias()     { tensionBias = 0.0f; }

    void forceMode(eigenlab::Mode mode, float beats = 32.0f) {
        forcedMode = mode;
        forcedModeDecay = beats;
    }

    void update(float beatsElapsed) {
        if (forcedModeDecay > 0) {
            forcedModeDecay -= beatsElapsed;
            if (forcedModeDecay <= 0) {
                forcedMode = std::nullopt;
            }
        }
    }
};

/**
 * ModalMixer - Integrates all harmonic evolution components
 *
 * Combines:
 * 1. PatternAge (drift from chaos/stability history)
 * 2. ModulationZones (triggers from spatial activity)
 * 3. UserControl (user bias and overrides)
 *
 * Output: Current Mode from tension scale
 */
class ModalMixer {
public:
    ModalMixer() = default;

    /**
     * Update harmonic state based on grid and elapsed time
     * @param grid Current automata grid
     * @param entropy Current grid entropy (0-1)
     * @param populationDelta Change in population
     * @param beatsElapsed Beats since last update
     * @return Current mode
     */
    eigenlab::Mode update(const Grid& grid, float entropy,
                          float populationDelta, float beatsElapsed) {
        // Update user control decay
        user.update(beatsElapsed);

        // If user forced a mode, use it
        if (user.forcedMode.has_value()) {
            return *user.forcedMode;
        }

        // If locked, don't change
        if (user.harmonicLock) {
            return getCurrentMode();
        }

        // Calculate contributions
        age.update(entropy, populationDelta);
        float drift = age.getDrift();                          // -1 to +1
        float zoneDelta = zones.evaluate(grid, beatsElapsed);  // typically -0.5 to +0.5

        // Weighted combination
        float systemContribution = drift * driftWeight + zoneDelta * zoneWeight;

        float target = currentTension
            + systemContribution * (1.0f - user.userWeight)
            + user.tensionBias * 0.1f * user.userWeight;

        // Clamp and smooth
        target = std::clamp(target, 0.0f, 1.0f);
        currentTension += (target - currentTension) * smoothing;

        return getCurrentMode();
    }

    /**
     * Get current mode from tension value
     */
    eigenlab::Mode getCurrentMode() const {
        return eigenlab::getModeFromTension(currentTension);
    }

    /**
     * Get current tension (0-1)
     */
    float getTension() const { return currentTension; }

    /**
     * Get drift from pattern age (-1 to +1)
     */
    float getDrift() const { return age.getDrift(); }

    /**
     * Get root note (0-11 = C to B)
     */
    int getRootNote() const { return rootNote; }
    void setRootNote(int note) { rootNote = note % 12; }

    /**
     * Access components for UI
     */
    UserControl& getUserControl() { return user; }
    const UserControl& getUserControl() const { return user; }

    PatternAge& getPatternAge() { return age; }
    const PatternAge& getPatternAge() const { return age; }

    ModulationZoneSystem& getModulationZones() { return zones; }
    const ModulationZoneSystem& getModulationZones() const { return zones; }

    /**
     * Reset to initial state
     */
    void reset() {
        currentTension = 0.35f;  // Start around Major
        age.reset();
        user.tensionBias = 0.0f;
        user.forcedMode = std::nullopt;
        user.harmonicLock = false;
    }

    // Tuning parameters
    void setSmoothing(float s) { smoothing = std::clamp(s, 0.01f, 0.5f); }
    void setDriftWeight(float w) { driftWeight = w; }
    void setZoneWeight(float w) { zoneWeight = w; }

private:
    // State
    float currentTension = 0.35f;  // 0=Lydian, 1=Locrian, start at Major
    int rootNote = 0;              // C

    // Components
    PatternAge age;
    ModulationZoneSystem zones;
    UserControl user;

    // Weights
    float smoothing = 0.05f;     // How fast tension changes
    float driftWeight = 0.4f;    // Influence of pattern age
    float zoneWeight = 0.6f;     // Influence of zone triggers
};

} // namespace hge
