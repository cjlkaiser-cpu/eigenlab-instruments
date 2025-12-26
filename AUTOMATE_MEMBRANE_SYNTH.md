# 🥁 AUTOMATE: Membrane Synth

> **Instrumento autónomo para Claude Code**
> Modelado físico de membranas circulares - tambores, gongs, platillos

---

## 🎯 PROMPT DE EJECUCIÓN

```
Eres Claude Code. Tu misión es crear el plugin "Membrane Synth" para eigenlab-instruments.

Lee /Users/carlos/Projects/eigenlab-instruments/AUTOMATE_MEMBRANE_SYNTH.md y ejecuta TODAS las tareas en orden.

Debes:
1. Crear la estructura del plugin siguiendo HarmonicGrooveEngine como referencia
2. Implementar física de membrana con modos de Bessel
3. Implementar síntesis modal optimizada
4. Crear GUI con visualización 2D de membrana vibrando
5. Generar el logo SVG épico y convertirlo a PNG
6. Integrar en CMakeLists.txt principal
7. Compilar y verificar que funciona
8. Crear 3 presets: Timpani, Hang Drum, Gong

No preguntes, actúa. El usuario verá el resultado mañana.

Directorio de trabajo: /Users/carlos/Projects/eigenlab-instruments
```

---

## 📋 ESPECIFICACIONES

### Identidad
| Campo | Valor |
|-------|-------|
| Nombre | Membrane Synth |
| Código JUCE | `Memb` |
| Bundle ID | `com.eigenlab.membranesynth` |
| Color Acento | `#f97316` (Orange) |
| Concepto | Membranas circulares físicamente modeladas con modos de Bessel |

### Física de Membranas

La ecuación de onda para una membrana circular:
```
∂²z/∂t² = c² (∂²z/∂r² + (1/r)∂z/∂r + (1/r²)∂²z/∂θ²) - γ·∂z/∂t
```

Modos normales (funciones de Bessel):
```
z_{mn}(r,θ,t) = J_m(k_{mn}·r) · cos(mθ) · cos(ω_{mn}·t) · e^(-γt)
```

Donde:
- J_m = función de Bessel de primera especie
- k_{mn} = n-ésimo cero de J_m
- m = modo azimutal (0,1,2...)
- n = modo radial (1,2,3...)

### Arquitectura de Audio

```
┌─────────────────────────────────────────────────────────────────┐
│                     MEMBRANE SYNTH                               │
├─────────────────────────────────────────────────────────────────┤
│                                                                  │
│  MIDI Note → [StrikePosition] → [MembraneModel]                 │
│                                        ↓                         │
│                               [Modal Synthesis]                  │
│                               (24 Bessel modes)                  │
│                                        ↓                         │
│                               [Output + FX]                      │
│                                                                  │
│  Cada modo:  A_{mn} · J_m(k_{mn}·r) · cos(ω_{mn}·t) · e^(-γ·t) │
│                                                                  │
└─────────────────────────────────────────────────────────────────┘
```

### Parámetros

| ID | Nombre | Rango | Default | Descripción |
|----|--------|-------|---------|-------------|
| `tension` | Tension | 0.1-10.0 | 1.0 | Tensión de membrana (pitch) |
| `radius` | Radius | 0.1-2.0 | 0.5 | Radio de membrana (carácter) |
| `damping` | Damping | 0.0-1.0 | 0.3 | Amortiguamiento |
| `strikeX` | Strike X | -1.0-1.0 | 0.0 | Posición X del golpe |
| `strikeY` | Strike Y | -1.0-1.0 | 0.0 | Posición Y del golpe |
| `stiffness` | Stiffness | 0.0-1.0 | 0.1 | Rigidez (inharmonicidad) |
| `material` | Material | 0-3 | 0 | Skin/Metal/Glass/Wood |
| `mix` | Mix | 0.0-1.0 | 1.0 | Dry/Wet |
| `reverb` | Reverb | 0.0-1.0 | 0.3 | Reverb amount |
| `volume` | Volume | -60-0dB | -12 | Volumen master |

---

## 📁 ESTRUCTURA DE ARCHIVOS

```
plugins/MembraneSynth/
├── CMakeLists.txt
├── resources/
│   ├── icons/
│   │   ├── logo.svg
│   │   ├── icon_512.png
│   │   └── icon_128.png
│   └── presets/
│       ├── Timpani.json
│       ├── Hang Drum.json
│       └── Gong.json
└── src/
    ├── PluginProcessor.h
    ├── PluginProcessor.cpp
    ├── PluginEditor.h
    ├── PluginEditor.cpp
    ├── physics/
    │   ├── BesselModes.h           # Precalculated Bessel zeros
    │   ├── MembraneMode.h          # Single modal resonator
    │   ├── MembraneModel.h         # Full membrane model
    │   └── MembraneModel.cpp
    ├── synth/
    │   ├── MembraneVoice.h
    │   ├── MembraneVoice.cpp
    │   ├── VoiceManager.h
    │   └── VoiceManager.cpp
    ├── fx/
    │   ├── Reverb.h
    │   └── Limiter.h
    └── gui/
        ├── MembraneView.h          # 2D vibration visualization
        ├── MembraneView.cpp
        ├── StrikeControl.h         # XY pad for strike position
        └── ControlPanel.h
```

---

## 🔧 IMPLEMENTACIÓN CORE

### BesselModes.h
```cpp
#pragma once
#include <array>
#include <cmath>

namespace membrane {

// Pre-calculated zeros of Bessel functions J_m(x) = 0
// These determine the frequencies of membrane modes
namespace BesselZeros {
    // k_{mn} values: zeros of J_m for m=0,1,2,3 and n=1,2,3,4,5,6
    constexpr float J0[] = {2.4048f, 5.5201f, 8.6537f, 11.7915f, 14.9309f, 18.0711f};
    constexpr float J1[] = {3.8317f, 7.0156f, 10.1735f, 13.3237f, 16.4706f, 19.6159f};
    constexpr float J2[] = {5.1356f, 8.4172f, 11.6198f, 14.7960f, 17.9598f, 21.1170f};
    constexpr float J3[] = {6.3802f, 9.7610f, 13.0152f, 16.2235f, 19.4094f, 22.5827f};

    inline float getZero(int m, int n) {
        if (n < 0 || n >= 6) return 0.0f;
        switch (m) {
            case 0: return J0[n];
            case 1: return J1[n];
            case 2: return J2[n];
            case 3: return J3[n];
            default: return J0[n] * (1.0f + m * 0.3f);  // Approximate for higher m
        }
    }
}

// Mode amplitude based on strike position (Bessel function value)
inline float besselJ0(float x) {
    if (std::abs(x) < 1e-6f) return 1.0f;
    // Approximation for J0
    float ax = std::abs(x);
    if (ax < 3.0f) {
        float x2 = x * x;
        return 1.0f - x2/4.0f + x2*x2/64.0f - x2*x2*x2/2304.0f;
    } else {
        return std::sqrt(2.0f / (3.14159f * ax)) * std::cos(ax - 0.25f * 3.14159f);
    }
}

inline float besselJ1(float x) {
    if (std::abs(x) < 1e-6f) return 0.0f;
    float ax = std::abs(x);
    if (ax < 3.0f) {
        float x2 = x * x;
        return x * (0.5f - x2/16.0f + x2*x2/384.0f);
    } else {
        return std::sqrt(2.0f / (3.14159f * ax)) * std::cos(ax - 0.75f * 3.14159f);
    }
}

} // namespace membrane
```

### MembraneMode.h
```cpp
#pragma once
#include <cmath>

namespace membrane {

// Single modal resonator for membrane synthesis
struct MembraneMode {
    float frequency = 440.0f;      // Hz
    float amplitude = 1.0f;        // Strike-position dependent
    float damping = 0.5f;          // Decay rate
    float phase = 0.0f;            // Current phase
    float energy = 0.0f;           // Current energy

    int m = 0;  // Azimuthal mode number
    int n = 0;  // Radial mode number

    inline float process(float dt) {
        if (energy < 1e-7f) return 0.0f;

        phase += 2.0f * 3.14159f * frequency * dt;
        if (phase > 6.28318f) phase -= 6.28318f;

        energy *= std::exp(-damping * dt);

        return amplitude * energy * std::sin(phase);
    }

    inline void excite(float force) {
        energy += force * std::abs(amplitude);
        if (energy > 2.0f) energy = 2.0f;
    }

    inline void reset() {
        phase = 0.0f;
        energy = 0.0f;
    }
};

} // namespace membrane
```

### MembraneModel.h
```cpp
#pragma once
#include "MembraneMode.h"
#include "BesselModes.h"
#include <array>
#include <cmath>

namespace membrane {

constexpr int NUM_M_MODES = 4;  // Azimuthal modes (0-3)
constexpr int NUM_N_MODES = 6;  // Radial modes per azimuthal
constexpr int TOTAL_MODES = NUM_M_MODES * NUM_N_MODES;  // 24 modes

class MembraneModel {
public:
    MembraneModel();

    void setFundamental(float freq);
    void setTension(float t);
    void setRadius(float r);
    void setDamping(float d);
    void setStiffness(float s);
    void setMaterial(int m);

    void setStrikePosition(float x, float y);  // -1 to 1 normalized
    void excite(float velocity);

    float processSample(float sampleRate);
    void reset();

    // For visualization
    const std::array<MembraneMode, TOTAL_MODES>& getModes() const { return modes; }
    float getStrikeR() const { return strikeR; }
    float getStrikeTheta() const { return strikeTheta; }

private:
    std::array<MembraneMode, TOTAL_MODES> modes;

    float fundamental = 110.0f;
    float tension = 1.0f;
    float radius = 0.5f;
    float dampingAmount = 0.3f;
    float stiffness = 0.1f;
    int material = 0;

    float strikeR = 0.0f;      // Strike radial position (0-1)
    float strikeTheta = 0.0f;  // Strike angular position

    void recalculateModes();
    float calculateModeAmplitude(int m, int n, float r, float theta);
};

} // namespace membrane
```

### MembraneModel.cpp
```cpp
#include "MembraneModel.h"
#include <algorithm>

namespace membrane {

MembraneModel::MembraneModel() {
    recalculateModes();
}

void MembraneModel::setFundamental(float freq) {
    fundamental = std::clamp(freq, 20.0f, 2000.0f);
    recalculateModes();
}

void MembraneModel::setTension(float t) {
    tension = std::clamp(t, 0.1f, 10.0f);
    recalculateModes();
}

void MembraneModel::setRadius(float r) {
    radius = std::clamp(r, 0.1f, 2.0f);
    recalculateModes();
}

void MembraneModel::setDamping(float d) {
    dampingAmount = std::clamp(d, 0.0f, 1.0f);
    recalculateModes();
}

void MembraneModel::setStiffness(float s) {
    stiffness = std::clamp(s, 0.0f, 1.0f);
    recalculateModes();
}

void MembraneModel::setMaterial(int m) {
    material = std::clamp(m, 0, 3);
    recalculateModes();
}

void MembraneModel::setStrikePosition(float x, float y) {
    // Convert Cartesian to polar
    strikeR = std::sqrt(x*x + y*y);
    if (strikeR > 1.0f) strikeR = 1.0f;
    strikeTheta = std::atan2(y, x);

    // Recalculate mode amplitudes based on strike position
    for (int m = 0; m < NUM_M_MODES; ++m) {
        for (int n = 0; n < NUM_N_MODES; ++n) {
            int idx = m * NUM_N_MODES + n;
            modes[idx].amplitude = calculateModeAmplitude(m, n, strikeR, strikeTheta);
        }
    }
}

float MembraneModel::calculateModeAmplitude(int m, int n, float r, float theta) {
    // Amplitude based on Bessel function at strike position
    float k = BesselZeros::getZero(m, n);
    float radialPart = 0.0f;

    // Simplified Bessel evaluation at strike point
    float x = k * r;
    if (m == 0) {
        radialPart = besselJ0(x);
    } else if (m == 1) {
        radialPart = besselJ1(x);
    } else {
        // Higher order approximation
        radialPart = besselJ0(x) * std::cos(m * theta);
    }

    float angularPart = std::cos(m * theta);

    // Amplitude decays for higher modes
    float modeDecay = 1.0f / (1.0f + 0.3f * (m + n));

    return radialPart * angularPart * modeDecay;
}

void MembraneModel::recalculateModes() {
    // Material damping multipliers
    float materialDamp[] = {1.0f, 0.5f, 0.3f, 1.5f};  // Skin, Metal, Glass, Wood
    float materialBright[] = {0.7f, 1.0f, 1.2f, 0.5f};

    float baseDamping = (1.0f + dampingAmount * 5.0f) * materialDamp[material];

    // Fundamental frequency based on tension and radius
    // f = (k / (2π)) * sqrt(T / (ρ * h)) / a
    float f0 = fundamental * std::sqrt(tension) / radius;

    for (int m = 0; m < NUM_M_MODES; ++m) {
        for (int n = 0; n < NUM_N_MODES; ++n) {
            int idx = m * NUM_N_MODES + n;

            // Frequency ratio from Bessel zeros
            float k_mn = BesselZeros::getZero(m, n);
            float k_01 = BesselZeros::getZero(0, 0);
            float freqRatio = k_mn / k_01;

            // Add stiffness-based inharmonicity
            float stiffnessFactor = 1.0f + stiffness * 0.01f * freqRatio * freqRatio;

            modes[idx].frequency = f0 * freqRatio * stiffnessFactor;
            modes[idx].m = m;
            modes[idx].n = n;

            // Higher modes decay faster
            modes[idx].damping = baseDamping * (1.0f + 0.5f * (m + n));

            // Amplitude (will be recalculated on strike)
            modes[idx].amplitude = 1.0f / (1.0f + 0.5f * (m + n));
            modes[idx].amplitude *= materialBright[material];
        }
    }
}

void MembraneModel::excite(float velocity) {
    for (auto& mode : modes) {
        mode.excite(velocity);
    }
}

float MembraneModel::processSample(float sampleRate) {
    float dt = 1.0f / sampleRate;
    float output = 0.0f;

    for (auto& mode : modes) {
        output += mode.process(dt);
    }

    return output * 0.15f;  // Normalize
}

void MembraneModel::reset() {
    for (auto& mode : modes) {
        mode.reset();
    }
}

} // namespace membrane
```

---

## 🎨 GUI

### MembraneView - Visualización 2D de la membrana vibrando

```cpp
// MembraneView.h
#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "../physics/MembraneModel.h"

namespace membrane {

class MembraneView : public juce::Component, public juce::Timer {
public:
    MembraneView();
    ~MembraneView() override;

    void setMembraneModel(MembraneModel* model) { membrane = model; }
    void paint(juce::Graphics& g) override;
    void timerCallback() override;

private:
    MembraneModel* membrane = nullptr;
    std::array<float, 64> radialSamples{};  // For visualization

    const juce::Colour accent{0xfff97316};
};

} // namespace membrane
```

```cpp
// MembraneView.cpp
#include "MembraneView.h"
#include <cmath>

namespace membrane {

MembraneView::MembraneView() {
    startTimerHz(30);
}

MembraneView::~MembraneView() {
    stopTimer();
}

void MembraneView::timerCallback() {
    repaint();
}

void MembraneView::paint(juce::Graphics& g) {
    auto bounds = getLocalBounds().toFloat();
    float cx = bounds.getCentreX();
    float cy = bounds.getCentreY();
    float maxR = std::min(cx, cy) - 10.0f;

    // Background
    g.setColour(juce::Colour(0xff12121a));
    g.fillEllipse(cx - maxR, cy - maxR, maxR * 2, maxR * 2);

    // Membrane edge
    g.setColour(accent);
    g.drawEllipse(cx - maxR, cy - maxR, maxR * 2, maxR * 2, 2.0f);

    if (!membrane) return;

    // Draw concentric rings showing displacement
    const int numRings = 8;
    const auto& modes = membrane->getModes();

    for (int ring = 1; ring <= numRings; ++ring) {
        float r = (ring / static_cast<float>(numRings)) * maxR;

        juce::Path path;
        bool first = true;

        for (int angle = 0; angle < 64; ++angle) {
            float theta = angle * 6.28318f / 64.0f;
            float normalizedR = ring / static_cast<float>(numRings);

            // Sum displacement from all modes at this point
            float displacement = 0.0f;
            for (const auto& mode : modes) {
                if (mode.energy > 0.001f) {
                    float k = 2.4048f * (1 + mode.n);  // Approximate
                    float radial = std::cos(k * normalizedR * 3.14159f);
                    float angular = std::cos(mode.m * theta);
                    displacement += mode.energy * mode.amplitude * radial * angular * 0.3f;
                }
            }

            float drawR = r + displacement * 20.0f;
            float px = cx + drawR * std::cos(theta);
            float py = cy + drawR * std::sin(theta);

            if (first) {
                path.startNewSubPath(px, py);
                first = false;
            } else {
                path.lineTo(px, py);
            }
        }
        path.closeSubPath();

        float energy = 0.0f;
        for (const auto& mode : modes) energy += mode.energy;
        float alpha = 0.2f + std::min(energy * 2.0f, 0.6f);

        g.setColour(accent.withAlpha(alpha));
        g.strokePath(path, juce::PathStrokeType(1.5f));
    }

    // Draw strike position
    float strikeR = membrane->getStrikeR();
    float strikeTheta = membrane->getStrikeTheta();
    float sx = cx + strikeR * maxR * std::cos(strikeTheta);
    float sy = cy + strikeR * maxR * std::sin(strikeTheta);

    g.setColour(juce::Colours::white);
    g.fillEllipse(sx - 5, sy - 5, 10, 10);
}

} // namespace membrane
```

---

## 🏷️ LOGO

### SVG del Logo
```svg
<svg viewBox="0 0 512 512" xmlns="http://www.w3.org/2000/svg">
  <defs>
    <radialGradient id="drumGrad" cx="50%" cy="50%" r="50%">
      <stop offset="0%" style="stop-color:#fdba74"/>
      <stop offset="100%" style="stop-color:#f97316"/>
    </radialGradient>
    <filter id="glow">
      <feGaussianBlur stdDeviation="6" result="blur"/>
      <feMerge>
        <feMergeNode in="blur"/>
        <feMergeNode in="SourceGraphic"/>
      </feMerge>
    </filter>
  </defs>

  <!-- Background -->
  <circle cx="256" cy="256" r="240" fill="#1a1a25" stroke="#f97316" stroke-width="3"/>

  <!-- Membrane surface -->
  <ellipse cx="256" cy="256" rx="200" ry="200" fill="url(#drumGrad)" opacity="0.3"/>

  <!-- Vibration rings (Bessel patterns) -->
  <circle cx="256" cy="256" r="180" fill="none" stroke="#f97316" stroke-width="1.5" opacity="0.5"/>
  <circle cx="256" cy="256" r="140" fill="none" stroke="#f97316" stroke-width="1.5" opacity="0.6"/>
  <circle cx="256" cy="256" r="100" fill="none" stroke="#f97316" stroke-width="1.5" opacity="0.7"/>
  <circle cx="256" cy="256" r="60" fill="none" stroke="#f97316" stroke-width="1.5" opacity="0.8"/>

  <!-- Nodal lines (m=2 mode) -->
  <line x1="100" y1="256" x2="412" y2="256" stroke="#f97316" stroke-width="1" opacity="0.4"/>
  <line x1="256" y1="100" x2="256" y2="412" stroke="#f97316" stroke-width="1" opacity="0.4"/>

  <!-- Center strike point -->
  <circle cx="256" cy="256" r="25" fill="#ea580c" filter="url(#glow)"/>
  <circle cx="256" cy="256" r="15" fill="#fdba74"/>
  <ellipse cx="250" cy="250" rx="5" ry="3" fill="white" opacity="0.5"/>

  <!-- Impact ripples -->
  <circle cx="256" cy="256" r="50" fill="none" stroke="#fdba74" stroke-width="2" opacity="0.6" stroke-dasharray="8,4"/>
  <circle cx="256" cy="256" r="80" fill="none" stroke="#fdba74" stroke-width="1.5" opacity="0.4" stroke-dasharray="8,4"/>

  <!-- Mallet hint -->
  <line x1="350" y1="120" x2="280" y2="200" stroke="#fdba74" stroke-width="8" stroke-linecap="round" opacity="0.7"/>
  <circle cx="350" cy="120" r="15" fill="#fdba74" opacity="0.8"/>
</svg>
```

---

## 📦 CMakeLists.txt

```cmake
juce_add_plugin(MembraneSynth
    COMPANY_NAME "EigenLab"
    BUNDLE_ID "com.eigenlab.membranesynth"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE Eglb
    PLUGIN_CODE Memb
    FORMATS Standalone VST3 AU
    PRODUCT_NAME "Membrane Synth"
    ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/resources/icons/icon_512.png"
    ICON_SMALL "${CMAKE_CURRENT_SOURCE_DIR}/resources/icons/icon_128.png"
)

target_sources(MembraneSynth
    PRIVATE
        src/PluginProcessor.cpp
        src/PluginEditor.cpp
        src/physics/MembraneModel.cpp
        src/synth/MembraneVoice.cpp
        src/synth/VoiceManager.cpp
        src/gui/MembraneView.cpp
        src/gui/ControlPanel.cpp
)

target_include_directories(MembraneSynth PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_link_libraries(MembraneSynth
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

target_compile_definitions(MembraneSynth
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_DISPLAY_SPLASH_SCREEN=0
)
```

---

## 🎹 PRESETS

### Timpani.json
```json
{
    "name": "Timpani",
    "author": "EigenLab",
    "parameters": {
        "tension": 1.5,
        "radius": 0.8,
        "damping": 0.2,
        "strikeX": 0.3,
        "strikeY": 0.0,
        "stiffness": 0.05,
        "material": 0,
        "mix": 1.0,
        "reverb": 0.4,
        "volume": -9
    }
}
```

### Hang Drum.json
```json
{
    "name": "Hang Drum",
    "author": "EigenLab",
    "parameters": {
        "tension": 2.0,
        "radius": 0.4,
        "damping": 0.15,
        "strikeX": 0.0,
        "strikeY": 0.0,
        "stiffness": 0.2,
        "material": 1,
        "mix": 1.0,
        "reverb": 0.5,
        "volume": -6
    }
}
```

### Gong.json
```json
{
    "name": "Gong",
    "author": "EigenLab",
    "parameters": {
        "tension": 0.5,
        "radius": 1.5,
        "damping": 0.05,
        "strikeX": 0.0,
        "strikeY": 0.0,
        "stiffness": 0.4,
        "material": 1,
        "mix": 1.0,
        "reverb": 0.7,
        "volume": -3
    }
}
```

---

## ✅ CHECKLIST DE TAREAS

### Fase 1: Estructura
- [ ] Crear directorio `plugins/MembraneSynth/`
- [ ] Crear subdirectorios
- [ ] Crear CMakeLists.txt
- [ ] Añadir al CMakeLists.txt principal

### Fase 2: Física
- [ ] Implementar `BesselModes.h`
- [ ] Implementar `MembraneMode.h`
- [ ] Implementar `MembraneModel.h/.cpp`

### Fase 3: Síntesis
- [ ] Implementar `MembraneVoice.h/.cpp`
- [ ] Implementar `VoiceManager.h/.cpp`

### Fase 4: FX
- [ ] Implementar `Reverb.h`
- [ ] Implementar `Limiter.h`

### Fase 5: GUI
- [ ] Implementar `MembraneView.h/.cpp`
- [ ] Implementar `StrikeControl.h` (XY pad)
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
- [ ] Probar diferentes posiciones de golpe
- [ ] Verificar visualización

---

## 🔗 REFERENCIAS

- **Bessel Functions**: [DLMF - NIST](https://dlmf.nist.gov/10)
- **Circular Membrane Physics**: Fletcher & Rossing, "The Physics of Musical Instruments"
- **Modal Synthesis**: [Julius O. Smith](https://ccrma.stanford.edu/~jos/pasp/)
