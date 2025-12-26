# 🌊 AUTOMATE: Fluid Harmonic Field

> **Instrumento autónomo para Claude Code**
> Sonificación de simulación de fluidos - Navier-Stokes → Audio granular

---

## 🎯 PROMPT DE EJECUCIÓN

```
Eres Claude Code. Tu misión es crear el plugin "Fluid Harmonic Field" para eigenlab-instruments.

Lee /Users/carlos/Projects/eigenlab-instruments/AUTOMATE_FLUID_HARMONIC_FIELD.md y ejecuta TODAS las tareas en orden.

Debes:
1. Crear la estructura del plugin siguiendo HarmonicGrooveEngine como referencia
2. Implementar simulación de fluidos 2D simplificada (64x64)
3. Implementar síntesis granular modulada por vectores de flujo
4. Crear GUI con visualización de fluido en tiempo real
5. Generar el logo SVG épico y convertirlo a PNG
6. Integrar en CMakeLists.txt principal
7. Compilar y verificar que funciona
8. Crear 3 presets: Ocean Waves, Turbulence, Gentle Stream

No preguntes, actúa. El usuario verá el resultado mañana.

Directorio de trabajo: /Users/carlos/Projects/eigenlab-instruments
```

---

## 📋 ESPECIFICACIONES

### Identidad
| Campo | Valor |
|-------|-------|
| Nombre | Fluid Harmonic Field |
| Código JUCE | `Flhf` |
| Bundle ID | `com.eigenlab.fluidharmonicfield` |
| Color Acento | `#3b82f6` (Blue) |
| Concepto | Fluidos que cantan - vectores de velocidad → granos sonoros |

### Mapeo Fluido → Audio

| Propiedad Fluido | Parámetro Audio |
|------------------|-----------------|
| Velocidad local | Pitch (más rápido = más agudo) |
| Vorticidad | Detune/chorus |
| Presión | Volumen de grano |
| Dirección | Paneo estéreo |
| Densidad | Densidad de granos |

### Arquitectura de Audio

```
┌─────────────────────────────────────────────────────────────────┐
│                   FLUID HARMONIC FIELD                           │
├─────────────────────────────────────────────────────────────────┤
│                                                                  │
│  [FluidSolver 64x64]                                            │
│  ├── velocity[x,y] grid                                          │
│  ├── pressure grid                                               │
│  └── advect + diffuse + project                                  │
│              ↓                                                   │
│  [FluidSampler]                                                  │
│  ├── Sample N points (8-32)                                      │
│  └── velocity, pressure, vorticity at each point                │
│              ↓                                                   │
│  [GranularEngine]                                                │
│  ├── Grain[64] pool                                              │
│  ├── pitch ← velocity magnitude                                  │
│  ├── pan ← velocity direction                                    │
│  └── density ← pressure                                          │
│              ↓                                                   │
│  [Output + FX]                                                   │
│                                                                  │
└─────────────────────────────────────────────────────────────────┘
```

### Parámetros

| ID | Nombre | Rango | Default | Descripción |
|----|--------|-------|---------|-------------|
| `viscosity` | Viscosity | 0.0-1.0 | 0.1 | Viscosidad del fluido |
| `diffusion` | Diffusion | 0.0-1.0 | 0.05 | Difusión de densidad |
| `turbulence` | Turbulence | 0.0-1.0 | 0.3 | Fuerza de turbulencia |
| `grainSize` | Grain Size | 10-500ms | 100 | Duración de granos |
| `grainDensity` | Grain Density | 1-64 | 16 | Granos simultáneos |
| `pitchRange` | Pitch Range | 1-4 oct | 2 | Rango de pitch |
| `baseNote` | Base Note | 0-127 | 60 | Nota base (C4) |
| `spread` | Stereo Spread | 0.0-1.0 | 0.7 | Amplitud estéreo |
| `reverb` | Reverb | 0.0-1.0 | 0.5 | Mix reverb |
| `volume` | Volume | -60-0dB | -12 | Volumen master |

---

## 📁 ESTRUCTURA DE ARCHIVOS

```
plugins/FluidHarmonicField/
├── CMakeLists.txt
├── resources/
│   ├── icons/
│   │   ├── logo.svg
│   │   ├── icon_512.png
│   │   └── icon_128.png
│   └── presets/
│       ├── Ocean Waves.json
│       ├── Turbulence.json
│       └── Gentle Stream.json
└── src/
    ├── PluginProcessor.h
    ├── PluginProcessor.cpp
    ├── PluginEditor.h
    ├── PluginEditor.cpp
    ├── fluid/
    │   ├── FluidSolver.h
    │   ├── FluidSolver.cpp
    │   └── FluidSampler.h
    ├── synth/
    │   ├── Grain.h
    │   ├── GranularEngine.h
    │   └── GranularEngine.cpp
    ├── fx/
    │   ├── Reverb.h
    │   └── Chorus.h
    └── gui/
        ├── FluidView.h
        ├── FluidView.cpp
        └── ControlPanel.h
```

---

## 🔧 IMPLEMENTACIÓN CORE

### FluidSolver.h
```cpp
#pragma once
#include <array>
#include <cmath>

namespace fluid {

constexpr int GRID_SIZE = 64;
constexpr int TOTAL_CELLS = GRID_SIZE * GRID_SIZE;

class FluidSolver {
public:
    FluidSolver();

    void setViscosity(float v) { viscosity = v; }
    void setDiffusion(float d) { diffusion = d; }

    void addVelocity(int x, int y, float vx, float vy);
    void addDensity(int x, int y, float amount);

    void step(float dt);
    void reset();

    // Accessors for sonification
    float getVelocityX(int x, int y) const { return vx[idx(x, y)]; }
    float getVelocityY(int x, int y) const { return vy[idx(x, y)]; }
    float getDensity(int x, int y) const { return density[idx(x, y)]; }
    float getPressure(int x, int y) const { return pressure[idx(x, y)]; }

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
```

### FluidSolver.cpp
```cpp
#include "FluidSolver.h"
#include <algorithm>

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
    int i = idx(x, y);
    vx[i] += dvx;
    vy[i] += dvy;
}

void FluidSolver::addDensity(int x, int y, float amount) {
    density[idx(x, y)] += amount;
}

float FluidSolver::getVorticityAt(int x, int y) const {
    // Curl of velocity field (∂vy/∂x - ∂vx/∂y)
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
            float div = -0.5f * (
                vx[idx(i+1, j)] - vx[idx(i-1, j)] +
                vy[idx(i, j+1)] - vy[idx(i, j-1)]
            ) / GRID_SIZE;
            pressure[idx(i, j)] = div;
        }
    }
}

void FluidSolver::diffuse(std::array<float, TOTAL_CELLS>& x,
                          const std::array<float, TOTAL_CELLS>& x0,
                          float diff, float dt) {
    float a = dt * diff * (GRID_SIZE - 2) * (GRID_SIZE - 2);

    for (int iter = 0; iter < 4; ++iter) {
        for (int j = 1; j < GRID_SIZE - 1; ++j) {
            for (int i = 1; i < GRID_SIZE - 1; ++i) {
                x[idx(i, j)] = (x0[idx(i, j)] + a * (
                    x[idx(i+1, j)] + x[idx(i-1, j)] +
                    x[idx(i, j+1)] + x[idx(i, j-1)]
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
    float dt0 = dt * (GRID_SIZE - 2);

    for (int j = 1; j < GRID_SIZE - 1; ++j) {
        for (int i = 1; i < GRID_SIZE - 1; ++i) {
            float x = i - dt0 * velX[idx(i, j)];
            float y = j - dt0 * velY[idx(i, j)];

            x = std::clamp(x, 0.5f, GRID_SIZE - 1.5f);
            y = std::clamp(y, 0.5f, GRID_SIZE - 1.5f);

            int i0 = static_cast<int>(x), i1 = i0 + 1;
            int j0 = static_cast<int>(y), j1 = j0 + 1;

            float s1 = x - i0, s0 = 1 - s1;
            float t1 = y - j0, t0 = 1 - t1;

            d[idx(i, j)] =
                s0 * (t0 * d0[idx(i0, j0)] + t1 * d0[idx(i0, j1)]) +
                s1 * (t0 * d0[idx(i1, j0)] + t1 * d0[idx(i1, j1)]);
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
            div[idx(i, j)] = -0.5f * (
                vx[idx(i+1, j)] - vx[idx(i-1, j)] +
                vy[idx(i, j+1)] - vy[idx(i, j-1)]
            ) / GRID_SIZE;
        }
    }
    setBoundary(div, 0);

    for (int iter = 0; iter < 4; ++iter) {
        for (int j = 1; j < GRID_SIZE - 1; ++j) {
            for (int i = 1; i < GRID_SIZE - 1; ++i) {
                p[idx(i, j)] = (div[idx(i, j)] +
                    p[idx(i+1, j)] + p[idx(i-1, j)] +
                    p[idx(i, j+1)] + p[idx(i, j-1)]
                ) / 4.0f;
            }
        }
        setBoundary(p, 0);
    }

    for (int j = 1; j < GRID_SIZE - 1; ++j) {
        for (int i = 1; i < GRID_SIZE - 1; ++i) {
            vx[idx(i, j)] -= 0.5f * (p[idx(i+1, j)] - p[idx(i-1, j)]) * GRID_SIZE;
            vy[idx(i, j)] -= 0.5f * (p[idx(i, j+1)] - p[idx(i, j-1)]) * GRID_SIZE;
        }
    }
    setBoundary(vx, 1);
    setBoundary(vy, 2);
}

void FluidSolver::setBoundary(std::array<float, TOTAL_CELLS>& x, int b) {
    for (int i = 1; i < GRID_SIZE - 1; ++i) {
        x[idx(i, 0)] = b == 2 ? -x[idx(i, 1)] : x[idx(i, 1)];
        x[idx(i, GRID_SIZE-1)] = b == 2 ? -x[idx(i, GRID_SIZE-2)] : x[idx(i, GRID_SIZE-2)];
        x[idx(0, i)] = b == 1 ? -x[idx(1, i)] : x[idx(1, i)];
        x[idx(GRID_SIZE-1, i)] = b == 1 ? -x[idx(GRID_SIZE-2, i)] : x[idx(GRID_SIZE-2, i)];
    }

    x[idx(0, 0)] = 0.5f * (x[idx(1, 0)] + x[idx(0, 1)]);
    x[idx(0, GRID_SIZE-1)] = 0.5f * (x[idx(1, GRID_SIZE-1)] + x[idx(0, GRID_SIZE-2)]);
    x[idx(GRID_SIZE-1, 0)] = 0.5f * (x[idx(GRID_SIZE-2, 0)] + x[idx(GRID_SIZE-1, 1)]);
    x[idx(GRID_SIZE-1, GRID_SIZE-1)] = 0.5f * (x[idx(GRID_SIZE-2, GRID_SIZE-1)] + x[idx(GRID_SIZE-1, GRID_SIZE-2)]);
}

} // namespace fluid
```

### Grain.h
```cpp
#pragma once
#include <cmath>

namespace fluid {

struct Grain {
    bool active = false;
    float phase = 0.0f;
    float frequency = 440.0f;
    float amplitude = 0.5f;
    float pan = 0.5f;  // 0 = left, 1 = right

    int samplesRemaining = 0;
    int totalSamples = 4410;  // ~100ms at 44.1kHz
    int attackSamples = 441;
    int releaseSamples = 882;

    float process(float sampleRate) {
        if (!active || samplesRemaining <= 0) {
            active = false;
            return 0.0f;
        }

        // Envelope
        float env = 1.0f;
        int elapsed = totalSamples - samplesRemaining;
        if (elapsed < attackSamples) {
            env = static_cast<float>(elapsed) / attackSamples;
        } else if (samplesRemaining < releaseSamples) {
            env = static_cast<float>(samplesRemaining) / releaseSamples;
        }

        // Sine oscillator
        phase += frequency / sampleRate;
        if (phase >= 1.0f) phase -= 1.0f;
        float sample = std::sin(phase * 6.28318f) * amplitude * env;

        samplesRemaining--;
        if (samplesRemaining <= 0) active = false;

        return sample;
    }

    void trigger(float freq, float amp, float panPos, int durationSamples) {
        active = true;
        frequency = freq;
        amplitude = amp;
        pan = panPos;
        totalSamples = durationSamples;
        samplesRemaining = durationSamples;
        attackSamples = durationSamples / 10;
        releaseSamples = durationSamples / 5;
        phase = 0.0f;
    }
};

} // namespace fluid
```

### GranularEngine.h
```cpp
#pragma once
#include "Grain.h"
#include "FluidSolver.h"
#include <array>
#include <random>

namespace fluid {

constexpr int MAX_GRAINS = 64;

class GranularEngine {
public:
    GranularEngine();

    void setFluidSolver(FluidSolver* solver) { fluid = solver; }
    void setSampleRate(float sr) { sampleRate = sr; }

    void setGrainSize(float ms);
    void setGrainDensity(int density);
    void setPitchRange(float octaves);
    void setBaseNote(int midiNote);
    void setStereoSpread(float spread);

    void process(float& left, float& right);
    void triggerGrainsFromFluid();

private:
    std::array<Grain, MAX_GRAINS> grains;
    FluidSolver* fluid = nullptr;
    float sampleRate = 44100.0f;

    float grainSizeMs = 100.0f;
    int grainDensity = 16;
    float pitchRangeOctaves = 2.0f;
    int baseNote = 60;
    float stereoSpread = 0.7f;

    int samplesSinceLastTrigger = 0;
    int samplesPerTrigger = 2756;  // ~16 grains/sec at 44.1kHz

    std::mt19937 rng;
    std::uniform_real_distribution<float> dist{0.0f, 1.0f};

    Grain* findFreeGrain();
    float midiToFreq(float note);
};

} // namespace fluid
```

### GranularEngine.cpp
```cpp
#include "GranularEngine.h"
#include <algorithm>

namespace fluid {

GranularEngine::GranularEngine() : rng(std::random_device{}()) {}

void GranularEngine::setGrainSize(float ms) {
    grainSizeMs = std::clamp(ms, 10.0f, 500.0f);
}

void GranularEngine::setGrainDensity(int density) {
    grainDensity = std::clamp(density, 1, MAX_GRAINS);
    samplesPerTrigger = static_cast<int>(sampleRate / grainDensity);
}

void GranularEngine::setPitchRange(float octaves) {
    pitchRangeOctaves = std::clamp(octaves, 0.5f, 4.0f);
}

void GranularEngine::setBaseNote(int note) {
    baseNote = std::clamp(note, 24, 96);
}

void GranularEngine::setStereoSpread(float spread) {
    stereoSpread = std::clamp(spread, 0.0f, 1.0f);
}

float GranularEngine::midiToFreq(float note) {
    return 440.0f * std::pow(2.0f, (note - 69.0f) / 12.0f);
}

Grain* GranularEngine::findFreeGrain() {
    for (auto& g : grains) {
        if (!g.active) return &g;
    }
    return nullptr;
}

void GranularEngine::triggerGrainsFromFluid() {
    if (!fluid) return;

    // Sample random points in the fluid
    int numSamples = std::min(4, grainDensity / 4 + 1);

    for (int s = 0; s < numSamples; ++s) {
        Grain* grain = findFreeGrain();
        if (!grain) break;

        // Random position in fluid
        int x = static_cast<int>(dist(rng) * (GRID_SIZE - 2)) + 1;
        int y = static_cast<int>(dist(rng) * (GRID_SIZE - 2)) + 1;

        // Get fluid properties
        float speed = fluid->getSpeedAt(x, y);
        float vx = fluid->getVelocityX(x, y);
        float vy = fluid->getVelocityY(x, y);
        float pressure = std::abs(fluid->getPressure(x, y));
        float vorticity = std::abs(fluid->getVorticityAt(x, y));

        // Skip if fluid is too still
        if (speed < 0.01f && pressure < 0.01f) continue;

        // Map to grain parameters
        float pitchOffset = speed * pitchRangeOctaves * 12.0f;  // semitones
        pitchOffset += vorticity * 1.0f;  // slight detune from vorticity
        float note = baseNote + pitchOffset;

        float amplitude = std::clamp(0.1f + pressure * 2.0f + speed * 0.5f, 0.0f, 0.8f);

        // Pan from velocity direction
        float angle = std::atan2(vy, vx);
        float pan = 0.5f + (angle / 3.14159f) * 0.5f * stereoSpread;

        int durationSamples = static_cast<int>(grainSizeMs * sampleRate / 1000.0f);

        grain->trigger(midiToFreq(note), amplitude, pan, durationSamples);
    }
}

void GranularEngine::process(float& left, float& right) {
    // Trigger new grains periodically
    samplesSinceLastTrigger++;
    if (samplesSinceLastTrigger >= samplesPerTrigger) {
        samplesSinceLastTrigger = 0;
        triggerGrainsFromFluid();
    }

    // Process all active grains
    float monoSum = 0.0f;
    float leftSum = 0.0f;
    float rightSum = 0.0f;

    for (auto& grain : grains) {
        if (grain.active) {
            float sample = grain.process(sampleRate);
            // Apply panning
            leftSum += sample * (1.0f - grain.pan);
            rightSum += sample * grain.pan;
        }
    }

    // Normalize
    float normFactor = 1.0f / std::sqrt(static_cast<float>(grainDensity) * 0.5f + 1.0f);
    left = leftSum * normFactor;
    right = rightSum * normFactor;
}

} // namespace fluid
```

---

## 🎨 GUI

### FluidView - Visualización de fluido en tiempo real

```cpp
// FluidView.h
#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "../fluid/FluidSolver.h"

namespace fluid {

class FluidView : public juce::Component,
                  public juce::Timer,
                  public juce::MouseListener {
public:
    FluidView();
    ~FluidView() override;

    void setFluidSolver(FluidSolver* solver) { fluid = solver; }
    void paint(juce::Graphics& g) override;
    void timerCallback() override;
    void mouseDown(const juce::MouseEvent& e) override;
    void mouseDrag(const juce::MouseEvent& e) override;

private:
    FluidSolver* fluid = nullptr;
    juce::Point<float> lastMousePos;

    const juce::Colour accent{0xff3b82f6};
};

} // namespace fluid
```

```cpp
// FluidView.cpp
#include "FluidView.h"

namespace fluid {

FluidView::FluidView() {
    startTimerHz(30);
}

FluidView::~FluidView() {
    stopTimer();
}

void FluidView::timerCallback() {
    repaint();
}

void FluidView::paint(juce::Graphics& g) {
    auto bounds = getLocalBounds();
    g.fillAll(juce::Colour(0xff0a0a0f));

    if (!fluid) return;

    float cellW = bounds.getWidth() / static_cast<float>(GRID_SIZE);
    float cellH = bounds.getHeight() / static_cast<float>(GRID_SIZE);

    const auto& density = fluid->getDensityField();

    // Draw density field
    for (int y = 0; y < GRID_SIZE; ++y) {
        for (int x = 0; x < GRID_SIZE; ++x) {
            float d = density[y * GRID_SIZE + x];
            if (d > 0.01f) {
                float alpha = std::min(d * 2.0f, 1.0f);
                g.setColour(accent.withAlpha(alpha * 0.8f));
                g.fillRect(x * cellW, y * cellH, cellW + 1, cellH + 1);
            }
        }
    }

    // Draw velocity vectors (sparse)
    g.setColour(juce::Colours::white.withAlpha(0.4f));
    for (int y = 2; y < GRID_SIZE - 2; y += 4) {
        for (int x = 2; x < GRID_SIZE - 2; x += 4) {
            float vx = fluid->getVelocityX(x, y);
            float vy = fluid->getVelocityY(x, y);
            float speed = std::sqrt(vx*vx + vy*vy);
            if (speed > 0.01f) {
                float cx = (x + 0.5f) * cellW;
                float cy = (y + 0.5f) * cellH;
                float len = std::min(speed * 20.0f, cellW * 3);
                float nx = vx / speed;
                float ny = vy / speed;
                g.drawLine(cx, cy, cx + nx * len, cy + ny * len, 1.5f);
            }
        }
    }

    // Border
    g.setColour(accent);
    g.drawRect(bounds, 2);
}

void FluidView::mouseDown(const juce::MouseEvent& e) {
    lastMousePos = e.position;
}

void FluidView::mouseDrag(const juce::MouseEvent& e) {
    if (!fluid) return;

    float cellW = getWidth() / static_cast<float>(GRID_SIZE);
    float cellH = getHeight() / static_cast<float>(GRID_SIZE);

    int x = static_cast<int>(e.position.x / cellW);
    int y = static_cast<int>(e.position.y / cellH);

    if (x >= 1 && x < GRID_SIZE - 1 && y >= 1 && y < GRID_SIZE - 1) {
        // Add velocity based on mouse movement
        float dx = (e.position.x - lastMousePos.x) * 0.5f;
        float dy = (e.position.y - lastMousePos.y) * 0.5f;
        fluid->addVelocity(x, y, dx, dy);
        fluid->addDensity(x, y, 0.5f);
    }

    lastMousePos = e.position;
}

} // namespace fluid
```

---

## 🏷️ LOGO

### SVG del Logo
```svg
<svg viewBox="0 0 512 512" xmlns="http://www.w3.org/2000/svg">
  <defs>
    <linearGradient id="waveGrad" x1="0%" y1="0%" x2="100%" y2="100%">
      <stop offset="0%" style="stop-color:#60a5fa"/>
      <stop offset="100%" style="stop-color:#3b82f6"/>
    </linearGradient>
    <filter id="blur">
      <feGaussianBlur stdDeviation="4"/>
    </filter>
    <filter id="glow">
      <feGaussianBlur stdDeviation="6" result="blur"/>
      <feMerge>
        <feMergeNode in="blur"/>
        <feMergeNode in="SourceGraphic"/>
      </feMerge>
    </filter>
  </defs>

  <!-- Background -->
  <circle cx="256" cy="256" r="240" fill="#0a0a0f" stroke="#3b82f6" stroke-width="3"/>

  <!-- Fluid swirls -->
  <g fill="none" stroke="url(#waveGrad)" stroke-width="3" opacity="0.7">
    <path d="M 100 256 Q 180 180 256 200 Q 332 220 380 180 Q 420 140 400 256" filter="url(#glow)"/>
    <path d="M 120 300 Q 180 350 256 320 Q 332 290 400 340" filter="url(#glow)"/>
    <path d="M 150 200 Q 200 150 280 180 Q 360 210 380 280" opacity="0.5"/>
  </g>

  <!-- Flow particles -->
  <g fill="#60a5fa" filter="url(#glow)">
    <circle cx="180" cy="200" r="6"/>
    <circle cx="256" cy="180" r="8"/>
    <circle cx="340" cy="220" r="5"/>
    <circle cx="380" cy="280" r="7"/>
    <circle cx="300" cy="320" r="6"/>
    <circle cx="200" cy="300" r="5"/>
    <circle cx="150" cy="260" r="4"/>
  </g>

  <!-- Vortex center -->
  <circle cx="256" cy="256" r="40" fill="none" stroke="#3b82f6" stroke-width="2" opacity="0.6"/>
  <circle cx="256" cy="256" r="25" fill="none" stroke="#60a5fa" stroke-width="2" opacity="0.8"/>
  <circle cx="256" cy="256" r="12" fill="#93c5fd"/>

  <!-- Wave ripples -->
  <circle cx="256" cy="256" r="80" fill="none" stroke="#3b82f6" stroke-width="1.5" opacity="0.3" stroke-dasharray="10,5"/>
  <circle cx="256" cy="256" r="120" fill="none" stroke="#3b82f6" stroke-width="1" opacity="0.2" stroke-dasharray="10,5"/>
  <circle cx="256" cy="256" r="160" fill="none" stroke="#3b82f6" stroke-width="0.5" opacity="0.1" stroke-dasharray="10,5"/>

  <!-- Directional arrows -->
  <g stroke="#60a5fa" stroke-width="2" fill="none" opacity="0.5">
    <path d="M 350 150 L 370 160 L 355 175"/>
    <path d="M 130 320 L 110 330 L 125 345"/>
  </g>
</svg>
```

---

## 📦 CMakeLists.txt

```cmake
juce_add_plugin(FluidHarmonicField
    COMPANY_NAME "EigenLab"
    BUNDLE_ID "com.eigenlab.fluidharmonicfield"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE Eglb
    PLUGIN_CODE Flhf
    FORMATS Standalone VST3 AU
    PRODUCT_NAME "Fluid Harmonic Field"
    ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/resources/icons/icon_512.png"
    ICON_SMALL "${CMAKE_CURRENT_SOURCE_DIR}/resources/icons/icon_128.png"
)

target_sources(FluidHarmonicField
    PRIVATE
        src/PluginProcessor.cpp
        src/PluginEditor.cpp
        src/fluid/FluidSolver.cpp
        src/synth/GranularEngine.cpp
        src/gui/FluidView.cpp
        src/gui/ControlPanel.cpp
)

target_include_directories(FluidHarmonicField PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_link_libraries(FluidHarmonicField
    PRIVATE
        eigenlab_common
        juce::juce_audio_utils
        juce::juce_audio_processors
        juce::juce_gui_basics
        juce::juce_graphics
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

target_compile_definitions(FluidHarmonicField
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_DISPLAY_SPLASH_SCREEN=0
)
```

---

## 🎹 PRESETS

### Ocean Waves.json
```json
{
    "name": "Ocean Waves",
    "author": "EigenLab",
    "parameters": {
        "viscosity": 0.15,
        "diffusion": 0.1,
        "turbulence": 0.2,
        "grainSize": 200,
        "grainDensity": 12,
        "pitchRange": 1.5,
        "baseNote": 48,
        "spread": 0.9,
        "reverb": 0.7,
        "volume": -9
    }
}
```

### Turbulence.json
```json
{
    "name": "Turbulence",
    "author": "EigenLab",
    "parameters": {
        "viscosity": 0.02,
        "diffusion": 0.01,
        "turbulence": 0.8,
        "grainSize": 50,
        "grainDensity": 48,
        "pitchRange": 3.0,
        "baseNote": 60,
        "spread": 1.0,
        "reverb": 0.4,
        "volume": -12
    }
}
```

### Gentle Stream.json
```json
{
    "name": "Gentle Stream",
    "author": "EigenLab",
    "parameters": {
        "viscosity": 0.3,
        "diffusion": 0.2,
        "turbulence": 0.1,
        "grainSize": 300,
        "grainDensity": 8,
        "pitchRange": 1.0,
        "baseNote": 67,
        "spread": 0.5,
        "reverb": 0.6,
        "volume": -6
    }
}
```

---

## ✅ CHECKLIST DE TAREAS

### Fase 1: Estructura
- [ ] Crear directorio `plugins/FluidHarmonicField/`
- [ ] Crear subdirectorios
- [ ] Crear CMakeLists.txt
- [ ] Añadir al CMakeLists.txt principal

### Fase 2: Fluido
- [ ] Implementar `FluidSolver.h/.cpp`
- [ ] Implementar `FluidSampler.h`

### Fase 3: Síntesis
- [ ] Implementar `Grain.h`
- [ ] Implementar `GranularEngine.h/.cpp`

### Fase 4: FX
- [ ] Implementar `Reverb.h`
- [ ] Implementar `Chorus.h`

### Fase 5: GUI
- [ ] Implementar `FluidView.h/.cpp`
- [ ] Implementar `ControlPanel.h`

### Fase 6: Plugin
- [ ] Implementar `PluginProcessor.h/.cpp`
- [ ] Implementar `PluginEditor.h/.cpp`

### Fase 7: Assets
- [ ] Crear `logo.svg`
- [ ] Generar PNGs
- [ ] Crear presets

### Fase 8: Build & Test
- [ ] Compilar
- [ ] Probar interacción con mouse
- [ ] Verificar sonido granular

---

## 🔗 REFERENCIAS

- **Navier-Stokes**: [Jos Stam - Stable Fluids](https://www.dgp.toronto.edu/public_user/stam/reality/Research/pdf/GDC03.pdf)
- **Granular Synthesis**: [Curtis Roads - Microsound](https://mitpress.mit.edu/9780262681544/microsound/)
- **Real-Time Fluid**: [GPU Gems - Fast Fluid Dynamics](https://developer.nvidia.com/gpugems/gpugems/part-vi-beyond-triangles/chapter-38-fast-fluid-dynamics-simulation-gpu)
