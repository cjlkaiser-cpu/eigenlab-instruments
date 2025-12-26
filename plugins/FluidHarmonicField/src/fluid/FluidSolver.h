#pragma once
#include <array>
#include <cmath>
#include <algorithm>

namespace fluid {

constexpr int GRID_SIZE = 64;
constexpr int TOTAL_CELLS = GRID_SIZE * GRID_SIZE;

class FluidSolver {
public:
    FluidSolver();

    void setViscosity(float v) { viscosity = v; }
    void setDiffusion(float d) { diffusion = d; }

    void addVelocity(int x, int y, float dvx, float dvy);
    void addDensity(int x, int y, float amount);

    void step(float dt);
    void reset();

    // Accessors for sonification
    float getVelocityX(int x, int y) const { return vx[static_cast<size_t>(idx(x, y))]; }
    float getVelocityY(int x, int y) const { return vy[static_cast<size_t>(idx(x, y))]; }
    float getDensity(int x, int y) const { return density[static_cast<size_t>(idx(x, y))]; }
    float getPressure(int x, int y) const { return pressure[static_cast<size_t>(idx(x, y))]; }

    float getVorticityAt(int x, int y) const;
    float getSpeedAt(int x, int y) const;

    // For visualization
    const std::array<float, TOTAL_CELLS>& getDensityField() const { return density; }
    const std::array<float, TOTAL_CELLS>& getVxField() const { return vx; }
    const std::array<float, TOTAL_CELLS>& getVyField() const { return vy; }

private:
    std::array<float, TOTAL_CELLS> vx, vy;
    std::array<float, TOTAL_CELLS> vx0, vy0;
    std::array<float, TOTAL_CELLS> density, density0;
    std::array<float, TOTAL_CELLS> pressure;

    float viscosity = 0.1f;
    float diffusion = 0.05f;

    static int idx(int x, int y) {
        x = std::clamp(x, 0, GRID_SIZE - 1);
        y = std::clamp(y, 0, GRID_SIZE - 1);
        return y * GRID_SIZE + x;
    }

    void diffuse(std::array<float, TOTAL_CELLS>& x,
                 const std::array<float, TOTAL_CELLS>& x0,
                 float diff, float dt);

    void advect(std::array<float, TOTAL_CELLS>& d,
                const std::array<float, TOTAL_CELLS>& d0,
                const std::array<float, TOTAL_CELLS>& velX,
                const std::array<float, TOTAL_CELLS>& velY,
                float dt);

    void project();
    void setBoundary(std::array<float, TOTAL_CELLS>& x, int b);
};

} // namespace fluid
