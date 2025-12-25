#pragma once

#include "Grid.h"
#include <cmath>
#include <algorithm>

namespace hge {

/**
 * GridAnalyzer - Calculates metrics for harmonic evolution
 */
class GridAnalyzer {
public:
    /**
     * Calculate Shannon-like entropy based on local density patterns
     * @return 0.0 (uniform/organized) to 1.0 (chaotic)
     */
    static float calculateEntropy(const Grid& grid) {
        constexpr int blockSize = 4;
        constexpr int numBlocks = GRID_SIZE / blockSize;

        float densities[numBlocks * numBlocks];
        float totalDensity = 0.0f;

        // Calculate density per block
        for (int by = 0; by < numBlocks; by++) {
            for (int bx = 0; bx < numBlocks; bx++) {
                float d = grid.getDensity(
                    bx * blockSize,
                    by * blockSize,
                    (bx + 1) * blockSize - 1,
                    (by + 1) * blockSize - 1
                );
                densities[by * numBlocks + bx] = d;
                totalDensity += d;
            }
        }

        float meanDensity = totalDensity / (numBlocks * numBlocks);

        // Edge cases
        if (meanDensity < 0.001f || meanDensity > 0.999f) {
            return 0.0f;
        }

        // Calculate variance as entropy proxy
        float variance = 0.0f;
        for (int i = 0; i < numBlocks * numBlocks; i++) {
            float diff = densities[i] - meanDensity;
            variance += diff * diff;
        }
        variance /= (numBlocks * numBlocks);

        // Normalize
        float maxVariance = 0.25f;
        float entropy = std::sqrt(variance) / std::sqrt(maxVariance);

        return std::clamp(entropy, 0.0f, 1.0f);
    }

    /**
     * Calculate horizontal symmetry score
     * @return 0.0 (asymmetric) to 1.0 (perfectly symmetric)
     */
    static float calculateSymmetry(const Grid& grid) {
        int symmetricCells = 0;
        int totalCells = 0;

        for (int y = 0; y < GRID_SIZE; y++) {
            for (int x = 0; x < GRID_SIZE / 2; x++) {
                int mirrorX = GRID_SIZE - 1 - x;
                if (grid.getCell(x, y) == grid.getCell(mirrorX, y)) {
                    symmetricCells++;
                }
                totalCells++;
            }
        }

        return symmetricCells / float(totalCells);
    }

    /**
     * Calculate activity level (how much the grid changes per step)
     * Call before and after step() to compare
     */
    static float calculateActivityPotential(const Grid& grid) {
        int potentialChanges = 0;

        for (int y = 0; y < GRID_SIZE; y++) {
            for (int x = 0; x < GRID_SIZE; x++) {
                bool alive = grid.getCell(x, y);
                int neighbors = countNeighbors(grid, x, y);

                // Would this cell change state?
                bool wouldChange = false;
                if (alive) {
                    wouldChange = (neighbors < 2 || neighbors > 3);  // Conway rules
                } else {
                    wouldChange = (neighbors == 3);
                }

                if (wouldChange) potentialChanges++;
            }
        }

        return potentialChanges / float(GRID_CELLS);
    }

    /**
     * Calculate center of mass
     */
    struct CenterOfMass {
        float x, y;
    };

    static CenterOfMass calculateCenterOfMass(const Grid& grid) {
        float sumX = 0, sumY = 0;
        int count = 0;

        for (int y = 0; y < GRID_SIZE; y++) {
            for (int x = 0; x < GRID_SIZE; x++) {
                if (grid.getCell(x, y)) {
                    sumX += x;
                    sumY += y;
                    count++;
                }
            }
        }

        if (count == 0) {
            return {GRID_SIZE / 2.0f, GRID_SIZE / 2.0f};
        }

        return {sumX / count, sumY / count};
    }

    /**
     * Calculate average cell age
     */
    static float calculateAverageAge(const Grid& grid) {
        float totalAge = 0;
        int count = 0;

        grid.forEachAlive([&](int x, int y, int age) {
            totalAge += age;
            count++;
        });

        return count > 0 ? totalAge / count : 0.0f;
    }

    /**
     * Count cells in each zone
     */
    struct ZonePopulation {
        int bass;      // rows 0-7
        int pad;       // rows 8-23
        int sparkle;   // rows 24-31
    };

    static ZonePopulation getZonePopulation(const Grid& grid) {
        ZonePopulation pop = {0, 0, 0};

        for (int y = 0; y < GRID_SIZE; y++) {
            for (int x = 0; x < GRID_SIZE; x++) {
                if (!grid.getCell(x, y)) continue;

                if (y < 8) pop.bass++;
                else if (y < 24) pop.pad++;
                else pop.sparkle++;
            }
        }

        return pop;
    }

private:
    static int countNeighbors(const Grid& grid, int cx, int cy) {
        int count = 0;
        for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
                if (dx == 0 && dy == 0) continue;
                int nx = (cx + dx + GRID_SIZE) % GRID_SIZE;
                int ny = (cy + dy + GRID_SIZE) % GRID_SIZE;
                if (grid.getCell(nx, ny)) count++;
            }
        }
        return count;
    }
};

} // namespace hge
