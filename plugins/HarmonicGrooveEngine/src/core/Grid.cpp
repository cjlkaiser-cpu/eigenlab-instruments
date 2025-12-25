#include "Grid.h"
#include <algorithm>
#include <cstring>

namespace hge {

// ─────────────────────────────────────────────────────────────
// Constructor
// ─────────────────────────────────────────────────────────────

Grid::Grid() {
    clear();
}

// ─────────────────────────────────────────────────────────────
// State access
// ─────────────────────────────────────────────────────────────

bool Grid::getCell(int x, int y) const {
    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) {
        return false;
    }
    return cells[y * GRID_SIZE + x];
}

void Grid::setCell(int x, int y, bool alive) {
    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) {
        return;
    }

    int idx = y * GRID_SIZE + x;
    bool wasAlive = cells[idx];

    cells[idx] = alive;

    // Update population
    if (alive && !wasAlive) {
        population++;
        ages[idx] = 0;  // Reset age on birth
    } else if (!alive && wasAlive) {
        population--;
        ages[idx] = 0;
    }
}

void Grid::toggleCell(int x, int y) {
    setCell(x, y, !getCell(x, y));
}

int Grid::getCellAge(int x, int y) const {
    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) {
        return 0;
    }
    return ages[y * GRID_SIZE + x];
}

// ─────────────────────────────────────────────────────────────
// Evolution
// ─────────────────────────────────────────────────────────────

void Grid::step() {
    int prevPopulation = population;
    int newPopulation = 0;

    // Apply rules to compute next state
    for (int y = 0; y < GRID_SIZE; y++) {
        for (int x = 0; x < GRID_SIZE; x++) {
            int idx = y * GRID_SIZE + x;
            int neighbors = countNeighbors(x, y);
            bool currentlyAlive = cells[idx];

            bool willBeAlive = false;

            if (currentlyAlive) {
                // Cell is alive: check survival
                willBeAlive = currentRule.shouldSurvive(neighbors);
            } else {
                // Cell is dead: check birth
                willBeAlive = currentRule.shouldBeBorn(neighbors);
            }

            nextCells[idx] = willBeAlive;

            if (willBeAlive) {
                newPopulation++;
            }
        }
    }

    // Swap buffers and update ages
    for (int i = 0; i < GRID_CELLS; i++) {
        bool wasAlive = cells[i];
        bool isAlive = nextCells[i];

        cells[i] = isAlive;

        if (isAlive) {
            if (wasAlive) {
                ages[i]++;  // Survived: increment age
            } else {
                ages[i] = 0;  // Just born: age 0
            }
        } else {
            ages[i] = 0;  // Dead: no age
        }
    }

    // Update statistics
    populationDelta = (newPopulation - prevPopulation) / float(GRID_CELLS);
    population = newPopulation;
    generation++;
}

void Grid::setRule(const Rule& rule) {
    currentRule = rule;
}

// ─────────────────────────────────────────────────────────────
// Initialization
// ─────────────────────────────────────────────────────────────

void Grid::clear() {
    std::fill(cells.begin(), cells.end(), false);
    std::fill(nextCells.begin(), nextCells.end(), false);
    std::fill(ages.begin(), ages.end(), 0);
    population = 0;
    populationDelta = 0.0f;
    generation = 0;
}

void Grid::randomize(float density) {
    clear();

    std::uniform_real_distribution<float> dist(0.0f, 1.0f);

    for (int y = 0; y < GRID_SIZE; y++) {
        for (int x = 0; x < GRID_SIZE; x++) {
            if (dist(rng) < density) {
                setCell(x, y, true);
            }
        }
    }
}

void Grid::loadPattern(const std::string& name) {
    clear();

    int cx = GRID_SIZE / 2;
    int cy = GRID_SIZE / 2;

    if (name == "glider") {
        // Classic glider
        //   #
        //     #
        // # # #
        setCell(cx + 1, cy - 1, true);
        setCell(cx + 2, cy, true);
        setCell(cx, cy + 1, true);
        setCell(cx + 1, cy + 1, true);
        setCell(cx + 2, cy + 1, true);
    }
    else if (name == "blinker") {
        // Oscillator period 2
        // # # #
        setCell(cx - 1, cy, true);
        setCell(cx, cy, true);
        setCell(cx + 1, cy, true);
    }
    else if (name == "block") {
        // Still life
        // # #
        // # #
        setCell(cx, cy, true);
        setCell(cx + 1, cy, true);
        setCell(cx, cy + 1, true);
        setCell(cx + 1, cy + 1, true);
    }
    else if (name == "beehive") {
        // Still life
        //   # #
        // #     #
        //   # #
        setCell(cx, cy - 1, true);
        setCell(cx + 1, cy - 1, true);
        setCell(cx - 1, cy, true);
        setCell(cx + 2, cy, true);
        setCell(cx, cy + 1, true);
        setCell(cx + 1, cy + 1, true);
    }
    else if (name == "pulsar") {
        // Oscillator period 3 - larger pattern
        const int offsets[][2] = {
            {2, 0}, {3, 0}, {4, 0},
            {0, 2}, {5, 2},
            {0, 3}, {5, 3},
            {0, 4}, {5, 4},
            {2, 5}, {3, 5}, {4, 5}
        };

        for (const auto& off : offsets) {
            // All 4 quadrants
            setCell(cx + off[0], cy + off[1], true);
            setCell(cx - off[0] - 1, cy + off[1], true);
            setCell(cx + off[0], cy - off[1] - 1, true);
            setCell(cx - off[0] - 1, cy - off[1] - 1, true);
        }
    }
    else if (name == "glider_gun" || name == "gosper") {
        // Gosper Glider Gun - produces gliders
        int ox = 2;
        int oy = 2;

        // Left square
        setCell(ox + 0, oy + 4, true);
        setCell(ox + 0, oy + 5, true);
        setCell(ox + 1, oy + 4, true);
        setCell(ox + 1, oy + 5, true);

        // Left part
        setCell(ox + 10, oy + 4, true);
        setCell(ox + 10, oy + 5, true);
        setCell(ox + 10, oy + 6, true);
        setCell(ox + 11, oy + 3, true);
        setCell(ox + 11, oy + 7, true);
        setCell(ox + 12, oy + 2, true);
        setCell(ox + 12, oy + 8, true);
        setCell(ox + 13, oy + 2, true);
        setCell(ox + 13, oy + 8, true);
        setCell(ox + 14, oy + 5, true);
        setCell(ox + 15, oy + 3, true);
        setCell(ox + 15, oy + 7, true);
        setCell(ox + 16, oy + 4, true);
        setCell(ox + 16, oy + 5, true);
        setCell(ox + 16, oy + 6, true);
        setCell(ox + 17, oy + 5, true);

        // Right part
        setCell(ox + 20, oy + 2, true);
        setCell(ox + 20, oy + 3, true);
        setCell(ox + 20, oy + 4, true);
        setCell(ox + 21, oy + 2, true);
        setCell(ox + 21, oy + 3, true);
        setCell(ox + 21, oy + 4, true);
        setCell(ox + 22, oy + 1, true);
        setCell(ox + 22, oy + 5, true);
        setCell(ox + 24, oy + 0, true);
        setCell(ox + 24, oy + 1, true);
        setCell(ox + 24, oy + 5, true);
        setCell(ox + 24, oy + 6, true);

        // Right square
        setCell(ox + 34, oy + 2, true);
        setCell(ox + 34, oy + 3, true);
        setCell(ox + 35, oy + 2, true);
        setCell(ox + 35, oy + 3, true);
    }
    else if (name == "spaceship" || name == "lwss") {
        // Lightweight spaceship
        setCell(cx - 1, cy - 2, true);
        setCell(cx + 2, cy - 2, true);
        setCell(cx - 2, cy - 1, true);
        setCell(cx - 2, cy, true);
        setCell(cx + 2, cy, true);
        setCell(cx - 2, cy + 1, true);
        setCell(cx - 1, cy + 1, true);
        setCell(cx, cy + 1, true);
        setCell(cx + 1, cy + 1, true);
    }
    else if (name == "r_pentomino") {
        // R-pentomino - chaotic methuselah
        setCell(cx, cy - 1, true);
        setCell(cx + 1, cy - 1, true);
        setCell(cx - 1, cy, true);
        setCell(cx, cy, true);
        setCell(cx, cy + 1, true);
    }
    else if (name == "diehard") {
        // Diehard - dies after 130 generations
        setCell(cx + 3, cy - 1, true);
        setCell(cx - 3, cy, true);
        setCell(cx - 2, cy, true);
        setCell(cx - 2, cy + 1, true);
        setCell(cx + 2, cy + 1, true);
        setCell(cx + 3, cy + 1, true);
        setCell(cx + 4, cy + 1, true);
    }
    else if (name == "acorn") {
        // Acorn - methuselah, stabilizes after 5206 generations
        setCell(cx - 2, cy - 1, true);
        setCell(cx, cy, true);
        setCell(cx - 3, cy + 1, true);
        setCell(cx - 2, cy + 1, true);
        setCell(cx + 1, cy + 1, true);
        setCell(cx + 2, cy + 1, true);
        setCell(cx + 3, cy + 1, true);
    }
}

// ─────────────────────────────────────────────────────────────
// Statistics
// ─────────────────────────────────────────────────────────────

float Grid::getDensity(int x1, int y1, int x2, int y2) const {
    // Clamp bounds
    x1 = std::max(0, std::min(x1, GRID_SIZE - 1));
    y1 = std::max(0, std::min(y1, GRID_SIZE - 1));
    x2 = std::max(0, std::min(x2, GRID_SIZE - 1));
    y2 = std::max(0, std::min(y2, GRID_SIZE - 1));

    if (x2 < x1 || y2 < y1) return 0.0f;

    int count = 0;
    int total = (x2 - x1 + 1) * (y2 - y1 + 1);

    for (int y = y1; y <= y2; y++) {
        for (int x = x1; x <= x2; x++) {
            if (cells[y * GRID_SIZE + x]) {
                count++;
            }
        }
    }

    return count / float(total);
}

// ─────────────────────────────────────────────────────────────
// Iteration
// ─────────────────────────────────────────────────────────────

void Grid::forEachAlive(std::function<void(int x, int y, int age)> callback) const {
    for (int y = 0; y < GRID_SIZE; y++) {
        for (int x = 0; x < GRID_SIZE; x++) {
            int idx = y * GRID_SIZE + x;
            if (cells[idx]) {
                callback(x, y, ages[idx]);
            }
        }
    }
}

// ─────────────────────────────────────────────────────────────
// Private helpers
// ─────────────────────────────────────────────────────────────

int Grid::wrapCoord(int c) const {
    if (c < 0) return GRID_SIZE + c;
    if (c >= GRID_SIZE) return c - GRID_SIZE;
    return c;
}

int Grid::countNeighbors(int x, int y) const {
    int count = 0;

    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue;

            int nx, ny;

            if (wrapEdges) {
                nx = wrapCoord(x + dx);
                ny = wrapCoord(y + dy);
            } else {
                nx = x + dx;
                ny = y + dy;

                // Out of bounds = dead
                if (nx < 0 || nx >= GRID_SIZE || ny < 0 || ny >= GRID_SIZE) {
                    continue;
                }
            }

            if (cells[ny * GRID_SIZE + nx]) {
                count++;
            }
        }
    }

    return count;
}

} // namespace hge
