#pragma once

#include <array>
#include <functional>
#include <string>
#include "core/Grid.h"

namespace hge {

/**
 * Modulation zone - a region that triggers harmonic changes
 * when cell density exceeds threshold
 */
struct ModulationZone {
    std::string name;

    int x1, y1, x2, y2;  // Bounding box

    float tensionDelta;   // How much to change tension (-1 to +1)
    float triggerThreshold = 0.4f;  // Density required to trigger
    float cooldownBeats = 16.0f;    // Beats before can trigger again

    // Runtime state
    float cooldownRemaining = 0.0f;
    bool wasTriggered = false;

    bool contains(int x, int y) const {
        return x >= x1 && x <= x2 && y >= y1 && y <= y2;
    }

    int getArea() const {
        return (x2 - x1 + 1) * (y2 - y1 + 1);
    }
};

/**
 * Manages the 5 modulation zones (4 corners + center)
 */
class ModulationZoneSystem {
public:
    ModulationZoneSystem() {
        initializeZones();
    }

    /**
     * Evaluate zones and return total tension delta
     * @param grid Current automata grid
     * @param beatsElapsed Beats since last call (for cooldown)
     */
    float evaluate(const Grid& grid, float beatsElapsed) {
        float totalDelta = 0.0f;

        for (auto& zone : zones) {
            // Update cooldown
            if (zone.cooldownRemaining > 0) {
                zone.cooldownRemaining -= beatsElapsed;
                zone.wasTriggered = false;
                continue;
            }

            // Calculate density in zone
            float density = grid.getDensity(zone.x1, zone.y1, zone.x2, zone.y2);

            // Check if triggered
            if (density >= zone.triggerThreshold) {
                totalDelta += zone.tensionDelta * density;
                zone.cooldownRemaining = zone.cooldownBeats;
                zone.wasTriggered = true;

                // Call callback if set
                if (onZoneTriggered) {
                    onZoneTriggered(zone);
                }
            } else {
                zone.wasTriggered = false;
            }
        }

        return totalDelta;
    }

    /**
     * Get zone by index for visualization
     */
    const ModulationZone& getZone(int index) const {
        return zones[index];
    }

    static constexpr int NUM_ZONES = 5;

    /**
     * Callback when a zone is triggered
     */
    std::function<void(const ModulationZone&)> onZoneTriggered;

private:
    void initializeZones() {
        constexpr int corner = GRID_SIZE / 4;  // 8
        constexpr int center = GRID_SIZE / 2;  // 16

        // Bright corner (top-left) - moves toward Lydian
        zones[0] = {
            .name = "Bright",
            .x1 = 0, .y1 = 0,
            .x2 = corner - 1, .y2 = corner - 1,
            .tensionDelta = -0.3f,
            .triggerThreshold = 0.4f,
            .cooldownBeats = 16.0f
        };

        // Dark corner (top-right) - moves toward Locrian
        zones[1] = {
            .name = "Dark",
            .x1 = GRID_SIZE - corner, .y1 = 0,
            .x2 = GRID_SIZE - 1, .y2 = corner - 1,
            .tensionDelta = +0.3f,
            .triggerThreshold = 0.4f,
            .cooldownBeats = 16.0f
        };

        // Dominant center - adds tension, triggers V7
        zones[2] = {
            .name = "Dominant",
            .x1 = center - corner / 2, .y1 = center - corner / 2,
            .x2 = center + corner / 2 - 1, .y2 = center + corner / 2 - 1,
            .tensionDelta = +0.15f,
            .triggerThreshold = 0.5f,
            .cooldownBeats = 8.0f
        };

        // Subdominant (bottom-left) - slight tension
        zones[3] = {
            .name = "Subdominant",
            .x1 = 0, .y1 = GRID_SIZE - corner,
            .x2 = corner - 1, .y2 = GRID_SIZE - 1,
            .tensionDelta = +0.1f,
            .triggerThreshold = 0.4f,
            .cooldownBeats = 12.0f
        };

        // Relative (bottom-right) - toggles parallel mode
        zones[4] = {
            .name = "Relative",
            .x1 = GRID_SIZE - corner, .y1 = GRID_SIZE - corner,
            .x2 = GRID_SIZE - 1, .y2 = GRID_SIZE - 1,
            .tensionDelta = 0.0f,  // Special handling
            .triggerThreshold = 0.4f,
            .cooldownBeats = 24.0f
        };
    }

    std::array<ModulationZone, NUM_ZONES> zones;
};

} // namespace hge
