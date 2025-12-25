#include "GrooveClock.h"
#include "../core/Grid.h"
#include <cmath>
#include <algorithm>
#include <random>
#include <vector>

namespace hge {

// ─────────────────────────────────────────────────────────────
// Density Gate Mode - for note selection priority
// ─────────────────────────────────────────────────────────────

enum class DensityGateMode {
    Oldest,     // Prefer cells that have survived longer
    Loudest,    // Prefer higher velocity notes
    Random,     // Random selection
    Centered    // Prefer notes near horizontal center
};

// ─────────────────────────────────────────────────────────────
// NoteScheduler - Manages which notes to play based on grid state
// ─────────────────────────────────────────────────────────────

class NoteScheduler {
public:
    struct ScheduledNote {
        int midiNote;
        float velocity;
        float pan;
        ZoneType zone;
        int cellX, cellY;
        int cellAge;
    };

    /**
     * Collect notes from grid for a specific zone
     */
    static std::vector<ScheduledNote> collectNotes(
        const Grid& grid,
        const Zone& zone,
        int rootNote,
        const std::array<int, 7>& scaleIntervals
    ) {
        std::vector<ScheduledNote> notes;

        // Iterate through zone rows
        for (int y = zone.startRow; y <= zone.endRow; y++) {
            for (int x = 0; x < GRID_SIZE; x++) {
                if (!grid.getCell(x, y)) continue;

                ScheduledNote note;
                note.cellX = x;
                note.cellY = y;
                note.cellAge = grid.getCellAge(x, y);
                note.zone = zone.type;

                // Map row to pitch within zone
                int rowInZone = y - zone.startRow;
                int zoneHeight = zone.endRow - zone.startRow + 1;

                // Map to scale degree
                int scaleDegree = (rowInZone * 7) / zoneHeight;
                int octaveOffset = (rowInZone * zone.octaveRange) / zoneHeight;

                // Calculate MIDI note
                int baseMidi = 12 * (zone.baseOctave + 1);  // C1 = 24, C3 = 48, C5 = 72
                note.midiNote = baseMidi + rootNote + scaleIntervals[scaleDegree % 7] + (12 * octaveOffset);

                // Velocity based on position and age
                float baseVelocity = 0.6f + 0.4f * (x % 4 == 0 ? 1.0f : 0.7f);  // Accent downbeats
                float ageBonus = std::min(note.cellAge / 10.0f, 0.2f);  // Older = louder
                note.velocity = std::min(1.0f, baseVelocity + ageBonus);

                // Pan based on X position
                note.pan = (x / float(GRID_SIZE - 1)) * 2.0f - 1.0f;  // -1 to +1

                notes.push_back(note);
            }
        }

        return notes;
    }

    /**
     * Apply density gating - limit number of simultaneous notes
     */
    static std::vector<ScheduledNote> applyDensityGate(
        std::vector<ScheduledNote>& notes,
        int maxNotes,
        DensityGateMode mode
    ) {
        if (notes.size() <= static_cast<size_t>(maxNotes)) {
            return notes;
        }

        // Sort based on mode
        switch (mode) {
            case DensityGateMode::Oldest:
                std::sort(notes.begin(), notes.end(),
                    [](const ScheduledNote& a, const ScheduledNote& b) {
                        return a.cellAge > b.cellAge;
                    });
                break;

            case DensityGateMode::Loudest:
                std::sort(notes.begin(), notes.end(),
                    [](const ScheduledNote& a, const ScheduledNote& b) {
                        return a.velocity > b.velocity;
                    });
                break;

            case DensityGateMode::Random: {
                static std::random_device rd;
                static std::mt19937 g(rd());
                std::shuffle(notes.begin(), notes.end(), g);
                break;
            }

            case DensityGateMode::Centered:
                // Prefer notes near center X
                std::sort(notes.begin(), notes.end(),
                    [](const ScheduledNote& a, const ScheduledNote& b) {
                        float distA = std::abs(a.cellX - GRID_SIZE / 2.0f);
                        float distB = std::abs(b.cellX - GRID_SIZE / 2.0f);
                        return distA < distB;
                    });
                break;
        }

        notes.resize(maxNotes);
        return notes;
    }
};

// ─────────────────────────────────────────────────────────────
// GridAnalyzer - Calculates entropy and other metrics
// ─────────────────────────────────────────────────────────────

float calculateEntropy(const Grid& grid) {
    // Shannon entropy based on local density patterns
    // Divide grid into 4x4 blocks and measure variance

    constexpr int blockSize = 4;
    constexpr int numBlocks = GRID_SIZE / blockSize;

    float densities[numBlocks * numBlocks];
    float totalDensity = 0.0f;

    // Calculate density per block
    for (int by = 0; by < numBlocks; by++) {
        for (int bx = 0; bx < numBlocks; bx++) {
            int alive = 0;
            for (int y = by * blockSize; y < (by + 1) * blockSize; y++) {
                for (int x = bx * blockSize; x < (bx + 1) * blockSize; x++) {
                    if (grid.getCell(x, y)) alive++;
                }
            }
            float d = alive / float(blockSize * blockSize);
            densities[by * numBlocks + bx] = d;
            totalDensity += d;
        }
    }

    float meanDensity = totalDensity / (numBlocks * numBlocks);
    if (meanDensity < 0.001f || meanDensity > 0.999f) {
        return 0.0f;  // All dead or all alive = no entropy
    }

    // Calculate variance (proxy for entropy)
    float variance = 0.0f;
    for (int i = 0; i < numBlocks * numBlocks; i++) {
        float diff = densities[i] - meanDensity;
        variance += diff * diff;
    }
    variance /= (numBlocks * numBlocks);

    // Normalize: high variance = high entropy (chaotic patterns)
    // Low variance = low entropy (uniform or organized patterns)
    float maxVariance = 0.25f;  // Max when half blocks are 0 and half are 1
    float entropy = std::sqrt(variance) / std::sqrt(maxVariance);

    return std::clamp(entropy, 0.0f, 1.0f);
}

/**
 * Detect pattern types in the grid
 */
struct PatternAnalysis {
    int stillLifeCount = 0;    // Blocks that don't change
    int oscillatorCount = 0;   // Periodic patterns
    int chaosCount = 0;        // Random-looking areas
    float symmetryScore = 0.0f;  // 0 = asymmetric, 1 = perfectly symmetric
};

PatternAnalysis analyzePatterns(const Grid& grid) {
    PatternAnalysis result;

    // Check horizontal symmetry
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

    result.symmetryScore = symmetricCells / float(totalCells);

    return result;
}

} // namespace hge
