#pragma once

#include <array>
#include <bitset>
#include <string>
#include <random>
#include <functional>

namespace hge {

/**
 * Grid size (32x32 = 1024 cells)
 */
constexpr int GRID_SIZE = 32;
constexpr int GRID_CELLS = GRID_SIZE * GRID_SIZE;

/**
 * Cellular automata rule presets
 */
struct Rule {
    std::string name;
    std::bitset<9> birth;     // Birth conditions (neighbor count 0-8)
    std::bitset<9> survival;  // Survival conditions

    static Rule Conway()   { return {"Conway",   0b000001000, 0b000001100}; }  // B3/S23
    static Rule HighLife() { return {"HighLife", 0b001001000, 0b000001100}; }  // B36/S23
    static Rule DayNight() { return {"Day&Night", 0b011101000, 0b110011100}; }  // B3678/S34678
    static Rule Seeds()    { return {"Seeds",    0b000000100, 0b000000000}; }  // B2/S
    static Rule Maze()     { return {"Maze",     0b000001000, 0b111110000}; }  // B3/S12345

    bool shouldBeBorn(int neighbors) const { return birth[neighbors]; }
    bool shouldSurvive(int neighbors) const { return survival[neighbors]; }
};

/**
 * 32x32 Cellular Automata Grid
 */
class Grid {
public:
    Grid();

    // ─────────────────────────────────────────────────────────────
    // State access
    // ─────────────────────────────────────────────────────────────

    bool getCell(int x, int y) const;
    void setCell(int x, int y, bool alive);
    void toggleCell(int x, int y);

    int getCellAge(int x, int y) const;  // How many generations alive

    // ─────────────────────────────────────────────────────────────
    // Evolution
    // ─────────────────────────────────────────────────────────────

    void step();  // Advance one generation
    void setRule(const Rule& rule);
    const Rule& getRule() const { return currentRule; }

    int getGeneration() const { return generation; }

    // ─────────────────────────────────────────────────────────────
    // Initialization
    // ─────────────────────────────────────────────────────────────

    void clear();
    void randomize(float density = 0.3f);
    void loadPattern(const std::string& name);  // glider, pulsar, etc.

    // ─────────────────────────────────────────────────────────────
    // Statistics
    // ─────────────────────────────────────────────────────────────

    int getPopulation() const { return population; }
    float getDensity() const { return population / float(GRID_CELLS); }
    float getPopulationDelta() const { return populationDelta; }

    // Get density in a specific region
    float getDensity(int x1, int y1, int x2, int y2) const;

    // ─────────────────────────────────────────────────────────────
    // Wrap mode
    // ─────────────────────────────────────────────────────────────

    void setWrap(bool wrap) { wrapEdges = wrap; }
    bool getWrap() const { return wrapEdges; }

    // ─────────────────────────────────────────────────────────────
    // Iteration
    // ─────────────────────────────────────────────────────────────

    void forEachAlive(std::function<void(int x, int y, int age)> callback) const;

private:
    int countNeighbors(int x, int y) const;
    int wrapCoord(int c) const;

    std::array<bool, GRID_CELLS> cells;
    std::array<bool, GRID_CELLS> nextCells;
    std::array<int, GRID_CELLS> ages;  // Generation count per cell

    Rule currentRule = Rule::Conway();
    int generation = 0;
    int population = 0;
    float populationDelta = 0.0f;
    bool wrapEdges = true;

    std::mt19937 rng{std::random_device{}()};
};

} // namespace hge
