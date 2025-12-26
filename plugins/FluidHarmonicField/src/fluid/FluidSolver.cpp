#include "FluidSolver.h"

namespace fluid {

FluidSolver::FluidSolver() {
    reset();
}

void FluidSolver::reset() {
    std::fill(vx.begin(), vx.end(), 0.0f);
    std::fill(vy.begin(), vy.end(), 0.0f);
    std::fill(vx0.begin(), vx0.end(), 0.0f);
    std::fill(vy0.begin(), vy0.end(), 0.0f);
    std::fill(density.begin(), density.end(), 0.0f);
    std::fill(density0.begin(), density0.end(), 0.0f);
    std::fill(pressure.begin(), pressure.end(), 0.0f);
}

void FluidSolver::addVelocity(int x, int y, float dvx, float dvy) {
    size_t i = static_cast<size_t>(idx(x, y));
    vx[i] += dvx;
    vy[i] += dvy;
}

void FluidSolver::addDensity(int x, int y, float amount) {
    density[static_cast<size_t>(idx(x, y))] += amount;
}

float FluidSolver::getVorticityAt(int x, int y) const {
    // Curl of velocity field
    float dvydx = (getVelocityY(x + 1, y) - getVelocityY(x - 1, y)) * 0.5f;
    float dvxdy = (getVelocityX(x, y + 1) - getVelocityX(x, y - 1)) * 0.5f;
    return dvydx - dvxdy;
}

float FluidSolver::getSpeedAt(int x, int y) const {
    float velx = getVelocityX(x, y);
    float vely = getVelocityY(x, y);
    return std::sqrt(velx * velx + vely * vely);
}

void FluidSolver::step(float dt) {
    // Velocity step
    std::swap(vx, vx0);
    std::swap(vy, vy0);

    diffuse(vx, vx0, viscosity, dt);
    diffuse(vy, vy0, viscosity, dt);

    project();

    std::swap(vx, vx0);
    std::swap(vy, vy0);

    advect(vx, vx0, vx0, vy0, dt);
    advect(vy, vy0, vx0, vy0, dt);

    project();

    // Density step
    std::swap(density, density0);
    diffuse(density, density0, diffusion, dt);
    std::swap(density, density0);
    advect(density, density0, vx, vy, dt);

    // Update pressure from divergence
    for (int j = 1; j < GRID_SIZE - 1; ++j) {
        for (int i = 1; i < GRID_SIZE - 1; ++i) {
            size_t ci = static_cast<size_t>(idx(i, j));
            float div = -0.5f * (
                vx[static_cast<size_t>(idx(i+1, j))] - vx[static_cast<size_t>(idx(i-1, j))] +
                vy[static_cast<size_t>(idx(i, j+1))] - vy[static_cast<size_t>(idx(i, j-1))]
            ) / GRID_SIZE;
            pressure[ci] = div;
        }
    }
}

void FluidSolver::diffuse(std::array<float, TOTAL_CELLS>& x,
                          const std::array<float, TOTAL_CELLS>& x0,
                          float diff, float dt) {
    float a = dt * diff * static_cast<float>((GRID_SIZE - 2) * (GRID_SIZE - 2));

    for (int iter = 0; iter < 4; ++iter) {
        for (int j = 1; j < GRID_SIZE - 1; ++j) {
            for (int i = 1; i < GRID_SIZE - 1; ++i) {
                size_t ci = static_cast<size_t>(idx(i, j));
                x[ci] = (x0[ci] + a * (
                    x[static_cast<size_t>(idx(i+1, j))] + x[static_cast<size_t>(idx(i-1, j))] +
                    x[static_cast<size_t>(idx(i, j+1))] + x[static_cast<size_t>(idx(i, j-1))]
                )) / (1 + 4 * a);
            }
        }
        setBoundary(x, 0);
    }
}

void FluidSolver::advect(std::array<float, TOTAL_CELLS>& d,
                         const std::array<float, TOTAL_CELLS>& d0,
                         const std::array<float, TOTAL_CELLS>& velX,
                         const std::array<float, TOTAL_CELLS>& velY,
                         float dt) {
    float dt0 = dt * static_cast<float>(GRID_SIZE - 2);

    for (int j = 1; j < GRID_SIZE - 1; ++j) {
        for (int i = 1; i < GRID_SIZE - 1; ++i) {
            size_t ci = static_cast<size_t>(idx(i, j));
            float x = static_cast<float>(i) - dt0 * velX[ci];
            float y = static_cast<float>(j) - dt0 * velY[ci];

            x = std::clamp(x, 0.5f, static_cast<float>(GRID_SIZE) - 1.5f);
            y = std::clamp(y, 0.5f, static_cast<float>(GRID_SIZE) - 1.5f);

            int i0 = static_cast<int>(x), i1 = i0 + 1;
            int j0 = static_cast<int>(y), j1 = j0 + 1;

            float s1 = x - static_cast<float>(i0), s0 = 1 - s1;
            float t1 = y - static_cast<float>(j0), t0 = 1 - t1;

            d[ci] =
                s0 * (t0 * d0[static_cast<size_t>(idx(i0, j0))] + t1 * d0[static_cast<size_t>(idx(i0, j1))]) +
                s1 * (t0 * d0[static_cast<size_t>(idx(i1, j0))] + t1 * d0[static_cast<size_t>(idx(i1, j1))]);
        }
    }
    setBoundary(d, 0);
}

void FluidSolver::project() {
    std::array<float, TOTAL_CELLS> div, p;
    std::fill(div.begin(), div.end(), 0.0f);
    std::fill(p.begin(), p.end(), 0.0f);

    for (int j = 1; j < GRID_SIZE - 1; ++j) {
        for (int i = 1; i < GRID_SIZE - 1; ++i) {
            div[static_cast<size_t>(idx(i, j))] = -0.5f * (
                vx[static_cast<size_t>(idx(i+1, j))] - vx[static_cast<size_t>(idx(i-1, j))] +
                vy[static_cast<size_t>(idx(i, j+1))] - vy[static_cast<size_t>(idx(i, j-1))]
            ) / GRID_SIZE;
        }
    }
    setBoundary(div, 0);

    for (int iter = 0; iter < 4; ++iter) {
        for (int j = 1; j < GRID_SIZE - 1; ++j) {
            for (int i = 1; i < GRID_SIZE - 1; ++i) {
                p[static_cast<size_t>(idx(i, j))] = (div[static_cast<size_t>(idx(i, j))] +
                    p[static_cast<size_t>(idx(i+1, j))] + p[static_cast<size_t>(idx(i-1, j))] +
                    p[static_cast<size_t>(idx(i, j+1))] + p[static_cast<size_t>(idx(i, j-1))]
                ) / 4.0f;
            }
        }
        setBoundary(p, 0);
    }

    for (int j = 1; j < GRID_SIZE - 1; ++j) {
        for (int i = 1; i < GRID_SIZE - 1; ++i) {
            vx[static_cast<size_t>(idx(i, j))] -= 0.5f * (p[static_cast<size_t>(idx(i+1, j))] - p[static_cast<size_t>(idx(i-1, j))]) * GRID_SIZE;
            vy[static_cast<size_t>(idx(i, j))] -= 0.5f * (p[static_cast<size_t>(idx(i, j+1))] - p[static_cast<size_t>(idx(i, j-1))]) * GRID_SIZE;
        }
    }
    setBoundary(vx, 1);
    setBoundary(vy, 2);
}

void FluidSolver::setBoundary(std::array<float, TOTAL_CELLS>& x, int b) {
    for (int i = 1; i < GRID_SIZE - 1; ++i) {
        x[static_cast<size_t>(idx(i, 0))] = b == 2 ? -x[static_cast<size_t>(idx(i, 1))] : x[static_cast<size_t>(idx(i, 1))];
        x[static_cast<size_t>(idx(i, GRID_SIZE-1))] = b == 2 ? -x[static_cast<size_t>(idx(i, GRID_SIZE-2))] : x[static_cast<size_t>(idx(i, GRID_SIZE-2))];
        x[static_cast<size_t>(idx(0, i))] = b == 1 ? -x[static_cast<size_t>(idx(1, i))] : x[static_cast<size_t>(idx(1, i))];
        x[static_cast<size_t>(idx(GRID_SIZE-1, i))] = b == 1 ? -x[static_cast<size_t>(idx(GRID_SIZE-2, i))] : x[static_cast<size_t>(idx(GRID_SIZE-2, i))];
    }

    x[static_cast<size_t>(idx(0, 0))] = 0.5f * (x[static_cast<size_t>(idx(1, 0))] + x[static_cast<size_t>(idx(0, 1))]);
    x[static_cast<size_t>(idx(0, GRID_SIZE-1))] = 0.5f * (x[static_cast<size_t>(idx(1, GRID_SIZE-1))] + x[static_cast<size_t>(idx(0, GRID_SIZE-2))]);
    x[static_cast<size_t>(idx(GRID_SIZE-1, 0))] = 0.5f * (x[static_cast<size_t>(idx(GRID_SIZE-2, 0))] + x[static_cast<size_t>(idx(GRID_SIZE-1, 1))]);
    x[static_cast<size_t>(idx(GRID_SIZE-1, GRID_SIZE-1))] = 0.5f * (x[static_cast<size_t>(idx(GRID_SIZE-2, GRID_SIZE-1))] + x[static_cast<size_t>(idx(GRID_SIZE-1, GRID_SIZE-2))]);
}

} // namespace fluid
