# 🔔 AUTOMATE: Modal Percussion

> **Instrumento autónomo para Claude Code**
> Plugin C++/JUCE de síntesis modal para percusión metálica

---

## 🎯 PROMPT DE EJECUCIÓN

```
Eres Claude Code. Tu misión es crear el plugin "Modal Percussion" para eigenlab-instruments.

Lee /Users/carlos/Projects/eigenlab-instruments/AUTOMATE_MODAL_PERCUSSION.md y ejecuta TODAS las tareas en orden.

Debes:
1. Crear la estructura del plugin siguiendo HarmonicGrooveEngine como referencia
2. Implementar síntesis modal completa (ModalBank, ModalVoice, coupling)
3. Crear GUI con visualización de modos en tiempo real
4. Generar el logo SVG épico y convertirlo a PNG
5. Integrar en CMakeLists.txt principal
6. Compilar y verificar que funciona
7. Crear 3 presets: Campana Tubular, Gong Tibetano, Marimba Metálica

No preguntes, actúa. El usuario verá el resultado mañana.
```

---

## 📋 ESPECIFICACIONES

### Identidad
| Campo | Valor |
|-------|-------|
| Nombre | Modal Percussion |
| Código JUCE | `Mdpr` |
| Bundle ID | `com.eigenlab.modalpercussion` |
| Color Acento | `#f59e0b` (Amber/Oro) |
| Concepto | Síntesis modal de percusión metálica con acoplamiento entre modos |

### Arquitectura de Audio

```
┌─────────────────────────────────────────────────────────────────┐
│                     MODAL PERCUSSION                             │
├─────────────────────────────────────────────────────────────────┤
│                                                                  │
│  MIDI Note → [Exciter] → [Modal Bank (32 modos)] → Mix → Out   │
│                              ↑         ↓                         │
│                              └── Coupling ──┘                    │
│                                                                  │
│  Cada modo:  y(t) = A × sin(ω×t + φ) × e^(-d×t)                │
│                                                                  │
└─────────────────────────────────────────────────────────────────┘
```

### Parámetros

| ID | Nombre | Rango | Default | Descripción |
|----|--------|-------|---------|-------------|
| `decay` | Decay | 0.1-10.0s | 2.0 | Tiempo de decaimiento global |
| `brightness` | Brightness | 0.0-1.0 | 0.5 | Balance graves/agudos |
| `inharmonicity` | Inharmonicity | 0.0-1.0 | 0.1 | Desviación de armónicos |
| `coupling` | Coupling | 0.0-1.0 | 0.3 | Transferencia entre modos |
| `attack` | Attack Shape | 0.0-1.0 | 0.5 | Forma del impacto (suave↔duro) |
| `material` | Material | 0-3 | 1 | Bronze/Steel/Aluminum/Glass |
| `mix` | Mix | 0.0-1.0 | 0.8 | Dry/Wet |
| `volume` | Volume | -60-0dB | -12 | Volumen master |

---

## 📁 ESTRUCTURA DE ARCHIVOS

```
plugins/ModalPercussion/
├── CMakeLists.txt
├── resources/
│   ├── icons/
│   │   ├── icon_512.png
│   │   └── icon_128.png
│   └── presets/
│       ├── Tubular Bell.json
│       ├── Tibetan Gong.json
│       └── Metal Marimba.json
└── src/
    ├── PluginProcessor.h
    ├── PluginProcessor.cpp
    ├── PluginEditor.h
    ├── PluginEditor.cpp
    ├── core/
    │   ├── Mode.h              # Estructura de un modo
    │   ├── ModalBank.h         # Banco de 32 modos
    │   ├── ModalBank.cpp
    │   ├── Exciter.h           # Generador de impulso
    │   ├── Exciter.cpp
    │   └── MaterialPresets.h   # Datos de materiales
    ├── synth/
    │   ├── ModalVoice.h
    │   ├── ModalVoice.cpp
    │   ├── VoiceManager.h
    │   └── VoiceManager.cpp
    ├── fx/
    │   ├── Reverb.h
    │   ├── Reverb.cpp
    │   └── Limiter.h
    └── gui/
        ├── ModalDisplay.h      # Visualización de modos
        ├── ModalDisplay.cpp
        ├── ControlPanel.h
        └── ControlPanel.cpp
```

---

## 🔧 IMPLEMENTACIÓN CORE

### Mode.h
```cpp
#pragma once
#include <cmath>

namespace modperc {

struct Mode {
    float frequency;      // Hz
    float amplitude;      // 0-1 (relativa al fundamental)
    float damping;        // decay rate (1/s)
    float phase;          // radianes (estado)
    float energy;         // energía actual

    // Procesar un sample
    inline float process(float dt) {
        if (energy < 1e-6f) return 0.0f;
        phase += 2.0f * M_PI * frequency * dt;
        energy *= std::exp(-damping * dt);
        return amplitude * energy * std::sin(phase);
    }

    // Excitar el modo
    inline void excite(float force) {
        energy += force * amplitude;
    }

    // Reset
    inline void reset() {
        phase = 0.0f;
        energy = 0.0f;
    }
};

} // namespace modperc
```

### ModalBank.h
```cpp
#pragma once
#include "Mode.h"
#include <array>
#include <vector>

namespace modperc {

constexpr int NUM_MODES = 32;

// Ratios de frecuencia para diferentes materiales
namespace MaterialRatios {
    // Campana ideal (parciales inarmónicos)
    constexpr float Bell[] = {
        1.0f, 1.183f, 1.506f, 1.627f, 2.0f, 2.292f, 2.538f, 2.662f,
        3.0f, 3.136f, 3.289f, 3.625f, 4.0f, 4.127f, 4.376f, 4.654f,
        5.0f, 5.102f, 5.318f, 5.567f, 6.0f, 6.089f, 6.285f, 6.512f,
        7.0f, 7.045f, 7.198f, 7.423f, 8.0f, 8.012f, 8.156f, 8.347f
    };

    // Gong (muy inarmónico, clusters)
    constexpr float Gong[] = {
        1.0f, 1.089f, 1.234f, 1.412f, 1.618f, 1.732f, 1.891f, 2.0f,
        2.145f, 2.236f, 2.378f, 2.449f, 2.618f, 2.732f, 2.891f, 3.0f,
        3.162f, 3.236f, 3.414f, 3.568f, 3.732f, 3.873f, 4.0f, 4.123f,
        4.243f, 4.359f, 4.472f, 4.583f, 4.690f, 4.796f, 4.899f, 5.0f
    };

    // Barra metálica (casi armónica)
    constexpr float Bar[] = {
        1.0f, 2.756f, 5.404f, 8.933f, 13.34f, 18.64f, 24.82f, 31.87f,
        // Los siguientes aproximados para 32 modos
        39.8f, 48.6f, 58.3f, 68.9f, 80.4f, 92.8f, 106.f, 120.f,
        135.f, 151.f, 168.f, 186.f, 205.f, 225.f, 246.f, 268.f,
        291.f, 315.f, 340.f, 366.f, 393.f, 421.f, 450.f, 480.f
    };

    // Plato (parciales densos)
    constexpr float Cymbal[] = {
        1.0f, 1.347f, 1.512f, 1.890f, 2.0f, 2.156f, 2.512f, 2.789f,
        3.0f, 3.234f, 3.512f, 3.801f, 4.0f, 4.189f, 4.456f, 4.723f,
        5.0f, 5.234f, 5.512f, 5.789f, 6.0f, 6.278f, 6.556f, 6.834f,
        7.0f, 7.278f, 7.556f, 7.834f, 8.0f, 8.334f, 8.667f, 9.0f
    };
}

class ModalBank {
public:
    ModalBank();

    void setFundamental(float freq);
    void setMaterial(int materialIndex);
    void setDecay(float decayTime);
    void setBrightness(float brightness);
    void setInharmonicity(float inharm);
    void setCoupling(float coupling);

    void excite(float velocity);
    float processSample(float sampleRate);
    void reset();

    // Para visualización
    const std::array<Mode, NUM_MODES>& getModes() const { return modes; }

private:
    std::array<Mode, NUM_MODES> modes;
    float fundamental = 440.0f;
    float decayScale = 1.0f;
    float brightnessScale = 0.5f;
    float inharmonicityAmount = 0.0f;
    float couplingAmount = 0.0f;
    int currentMaterial = 0;

    void recalculateModes();
    void applyCoupling();
};

} // namespace modperc
```

### ModalBank.cpp
```cpp
#include "ModalBank.h"
#include <cmath>
#include <algorithm>

namespace modperc {

ModalBank::ModalBank() {
    recalculateModes();
}

void ModalBank::setFundamental(float freq) {
    fundamental = std::clamp(freq, 20.0f, 4000.0f);
    recalculateModes();
}

void ModalBank::setMaterial(int materialIndex) {
    currentMaterial = std::clamp(materialIndex, 0, 3);
    recalculateModes();
}

void ModalBank::setDecay(float decayTime) {
    decayScale = std::clamp(decayTime, 0.1f, 10.0f);
    recalculateModes();
}

void ModalBank::setBrightness(float brightness) {
    brightnessScale = std::clamp(brightness, 0.0f, 1.0f);
    recalculateModes();
}

void ModalBank::setInharmonicity(float inharm) {
    inharmonicityAmount = std::clamp(inharm, 0.0f, 1.0f);
    recalculateModes();
}

void ModalBank::setCoupling(float coupling) {
    couplingAmount = std::clamp(coupling, 0.0f, 1.0f);
}

void ModalBank::recalculateModes() {
    const float* ratios;
    switch (currentMaterial) {
        case 0: ratios = MaterialRatios::Bell; break;
        case 1: ratios = MaterialRatios::Gong; break;
        case 2: ratios = MaterialRatios::Bar; break;
        case 3: ratios = MaterialRatios::Cymbal; break;
        default: ratios = MaterialRatios::Bell;
    }

    for (int i = 0; i < NUM_MODES; ++i) {
        // Frecuencia con inharmonicidad
        float ratio = ratios[i];
        float inharmFactor = 1.0f + inharmonicityAmount * 0.02f * i * i;
        modes[i].frequency = fundamental * ratio * inharmFactor;

        // Amplitud: decae con el índice, modulada por brightness
        float baseAmp = 1.0f / (1.0f + i * 0.5f);
        float brightMod = std::pow(brightnessScale, static_cast<float>(i) / NUM_MODES);
        modes[i].amplitude = baseAmp * brightMod;

        // Damping: modos altos decaen más rápido
        float baseDamping = 1.0f / decayScale;
        float freqDampMod = 1.0f + (modes[i].frequency / 1000.0f) * 0.5f;
        modes[i].damping = baseDamping * freqDampMod;
    }
}

void ModalBank::excite(float velocity) {
    for (auto& mode : modes) {
        mode.excite(velocity);
    }
}

void ModalBank::applyCoupling() {
    if (couplingAmount < 0.001f) return;

    // Transferencia de energía entre modos cercanos
    for (int i = 1; i < NUM_MODES - 1; ++i) {
        float transfer = couplingAmount * 0.01f;
        float energyDelta = (modes[i-1].energy + modes[i+1].energy) * transfer;
        modes[i].energy += energyDelta;
        modes[i-1].energy -= energyDelta * 0.5f;
        modes[i+1].energy -= energyDelta * 0.5f;
    }
}

float ModalBank::processSample(float sampleRate) {
    float dt = 1.0f / sampleRate;
    float output = 0.0f;

    for (auto& mode : modes) {
        output += mode.process(dt);
    }

    applyCoupling();

    return output * 0.1f; // Normalizar
}

void ModalBank::reset() {
    for (auto& mode : modes) {
        mode.reset();
    }
}

} // namespace modperc
```

### Exciter.h
```cpp
#pragma once
#include <cmath>
#include <random>

namespace modperc {

class Exciter {
public:
    enum class Type {
        Mallet,     // Impacto suave (martillo de marimba)
        Hammer,     // Impacto duro (martillo metálico)
        Bow,        // Fricción (arco)
        Noise       // Ruido (escobillas)
    };

    Exciter() : gen(std::random_device{}()) {}

    void setType(Type t) { type = t; }
    void setHardness(float h) { hardness = std::clamp(h, 0.0f, 1.0f); }

    // Genera un burst de excitación
    float generate(float velocity, float sampleRate) {
        float output = 0.0f;

        switch (type) {
            case Type::Mallet: {
                // Medio seno (suave)
                float phase = sampleCount / (sampleRate * 0.005f * (1.0f - hardness * 0.8f));
                if (phase < 1.0f) {
                    output = velocity * std::sin(M_PI * phase);
                }
                break;
            }
            case Type::Hammer: {
                // Exponencial rápida (dura)
                float decay = 1000.0f + hardness * 4000.0f;
                output = velocity * std::exp(-decay * sampleCount / sampleRate);
                if (output < 0.001f) output = 0.0f;
                break;
            }
            case Type::Bow: {
                // Noise filtrado sostenido
                std::uniform_real_distribution<float> dist(-1.0f, 1.0f);
                output = velocity * dist(gen) * 0.3f;
                break;
            }
            case Type::Noise: {
                // Burst de noise
                if (sampleCount < sampleRate * 0.02f) {
                    std::uniform_real_distribution<float> dist(-1.0f, 1.0f);
                    output = velocity * dist(gen);
                }
                break;
            }
        }

        sampleCount++;
        return output;
    }

    void trigger() {
        sampleCount = 0;
    }

    void reset() {
        sampleCount = 0;
    }

private:
    Type type = Type::Mallet;
    float hardness = 0.5f;
    int sampleCount = 0;
    std::mt19937 gen;
};

} // namespace modperc
```

---

## 🎨 GUI

### ModalDisplay - Visualización de Modos

```cpp
// ModalDisplay.h
#pragma once
#include <JuceHeader.h>
#include "../core/ModalBank.h"
#include <eigenlab/DesignSystem.h>

namespace modperc {

class ModalDisplay : public juce::Component, public juce::Timer {
public:
    ModalDisplay();
    ~ModalDisplay() override;

    void setModalBank(ModalBank* bank) { modalBank = bank; }
    void paint(juce::Graphics& g) override;
    void timerCallback() override;

private:
    ModalBank* modalBank = nullptr;
    std::array<float, NUM_MODES> smoothedEnergies{};

    // Color acento amber
    const juce::Colour accent{0xfff59e0b};
};

} // namespace modperc
```

```cpp
// ModalDisplay.cpp
#include "ModalDisplay.h"

namespace modperc {

ModalDisplay::ModalDisplay() {
    startTimerHz(30);
}

ModalDisplay::~ModalDisplay() {
    stopTimer();
}

void ModalDisplay::timerCallback() {
    if (modalBank) {
        const auto& modes = modalBank->getModes();
        for (int i = 0; i < NUM_MODES; ++i) {
            // Smooth con decay visual
            smoothedEnergies[i] = smoothedEnergies[i] * 0.9f + modes[i].energy * 0.1f;
        }
        repaint();
    }
}

void ModalDisplay::paint(juce::Graphics& g) {
    auto bounds = getLocalBounds().toFloat();

    // Background
    eigenlab::design::drawPanel(g, bounds);

    if (!modalBank) return;

    const auto& modes = modalBank->getModes();
    float barWidth = bounds.getWidth() / NUM_MODES;
    float maxHeight = bounds.getHeight() - 20.0f;

    // Dibujar barras de modos
    for (int i = 0; i < NUM_MODES; ++i) {
        float energy = std::min(smoothedEnergies[i], 1.0f);
        float barHeight = energy * maxHeight;

        float x = i * barWidth + 2;
        float y = bounds.getBottom() - 10 - barHeight;

        // Gradiente según frecuencia (grave=oscuro, agudo=brillante)
        float freqNorm = static_cast<float>(i) / NUM_MODES;
        auto barColor = accent.interpolatedWith(
            juce::Colours::white, freqNorm * 0.3f
        ).withAlpha(0.3f + energy * 0.7f);

        g.setColour(barColor);
        g.fillRoundedRectangle(x, y, barWidth - 4, barHeight, 2.0f);

        // Glow en modos activos
        if (energy > 0.1f) {
            eigenlab::design::drawGlow(
                g,
                {x + barWidth/2, y},
                energy * 10.0f,
                accent,
                energy * 0.3f
            );
        }
    }

    // Título
    g.setFont(eigenlab::design::fonts::getSmallFont());
    g.setColour(eigenlab::design::colors::textMuted);
    g.drawText("MODAL SPECTRUM", bounds.removeFromTop(16),
               juce::Justification::centred);
}

} // namespace modperc
```

---

## 🏷️ LOGO

### Concepto Visual
- **Forma principal**: Campana/gong estilizado visto desde arriba (círculos concéntricos)
- **Ondas modales**: Patrones de nodos vibratorios (líneas Chladni)
- **Color**: Gradiente amber/oro (#f59e0b → #fbbf24)
- **Estilo**: Minimalista geométrico, coherente con EigenLab

### SVG del Logo
```svg
<svg viewBox="0 0 512 512" xmlns="http://www.w3.org/2000/svg">
  <defs>
    <linearGradient id="goldGrad" x1="0%" y1="0%" x2="100%" y2="100%">
      <stop offset="0%" style="stop-color:#fbbf24"/>
      <stop offset="100%" style="stop-color:#f59e0b"/>
    </linearGradient>
    <linearGradient id="darkGold" x1="0%" y1="0%" x2="100%" y2="100%">
      <stop offset="0%" style="stop-color:#d97706"/>
      <stop offset="100%" style="stop-color:#b45309"/>
    </linearGradient>
    <filter id="glow">
      <feGaussianBlur stdDeviation="8" result="blur"/>
      <feMerge>
        <feMergeNode in="blur"/>
        <feMergeNode in="SourceGraphic"/>
      </feMerge>
    </filter>
  </defs>

  <!-- Background circle (gong base) -->
  <circle cx="256" cy="256" r="230" fill="#1a1a25" stroke="url(#goldGrad)" stroke-width="3"/>

  <!-- Outer vibration ring -->
  <circle cx="256" cy="256" r="200" fill="none" stroke="url(#goldGrad)" stroke-width="2" opacity="0.6"/>

  <!-- Modal pattern rings (Chladni-inspired) -->
  <circle cx="256" cy="256" r="160" fill="none" stroke="url(#goldGrad)" stroke-width="1.5" opacity="0.5"/>
  <circle cx="256" cy="256" r="120" fill="none" stroke="url(#goldGrad)" stroke-width="1.5" opacity="0.4"/>
  <circle cx="256" cy="256" r="80" fill="none" stroke="url(#goldGrad)" stroke-width="1.5" opacity="0.3"/>

  <!-- Radial nodal lines (8 directions) -->
  <g stroke="url(#goldGrad)" stroke-width="1" opacity="0.4">
    <line x1="256" y1="56" x2="256" y2="456"/>
    <line x1="56" y1="256" x2="456" y2="256"/>
    <line x1="114" y1="114" x2="398" y2="398"/>
    <line x1="398" y1="114" x2="114" y2="398"/>
  </g>

  <!-- Central strike point -->
  <circle cx="256" cy="256" r="40" fill="url(#darkGold)" filter="url(#glow)"/>
  <circle cx="256" cy="256" r="30" fill="url(#goldGrad)"/>

  <!-- Highlight on central dome -->
  <ellipse cx="246" cy="246" rx="12" ry="8" fill="white" opacity="0.4"/>

  <!-- Vibration waves emanating (animated feel) -->
  <g fill="none" stroke="url(#goldGrad)" stroke-width="2" opacity="0.7" filter="url(#glow)">
    <path d="M 256 180 Q 290 200 290 256 Q 290 312 256 332" stroke-dasharray="8,4"/>
    <path d="M 256 180 Q 222 200 222 256 Q 222 312 256 332" stroke-dasharray="8,4"/>
  </g>

  <!-- Subtle particle effects -->
  <g fill="#fbbf24" opacity="0.6">
    <circle cx="180" cy="150" r="3"/>
    <circle cx="340" cy="170" r="2"/>
    <circle cx="150" cy="300" r="2.5"/>
    <circle cx="370" cy="320" r="2"/>
    <circle cx="200" cy="380" r="2"/>
    <circle cx="320" cy="400" r="3"/>
  </g>
</svg>
```

### Generación de PNGs

```bash
# Crear directorio
mkdir -p plugins/ModalPercussion/resources/icons

# Generar logo.svg primero, luego:
rsvg-convert -w 512 -h 512 plugins/ModalPercussion/resources/icons/logo.svg -o plugins/ModalPercussion/resources/icons/icon_512.png
rsvg-convert -w 128 -h 128 plugins/ModalPercussion/resources/icons/logo.svg -o plugins/ModalPercussion/resources/icons/icon_128.png

# Para macOS .icns (opcional)
iconutil -c icns plugins/ModalPercussion/resources/icons/icon.iconset
```

---

## 📦 CMakeLists.txt

```cmake
# ─────────────────────────────────────────────────────────────
# ModalPercussion
# Modal synthesis for metallic percussion instruments
# ─────────────────────────────────────────────────────────────

juce_add_plugin(ModalPercussion
    COMPANY_NAME "EigenLab"
    BUNDLE_ID "com.eigenlab.modalpercussion"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE Eglb
    PLUGIN_CODE Mdpr
    FORMATS Standalone VST3 AU
    PRODUCT_NAME "Modal Percussion"
    ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/resources/icons/icon_512.png"
    ICON_SMALL "${CMAKE_CURRENT_SOURCE_DIR}/resources/icons/icon_128.png"
)

target_sources(ModalPercussion
    PRIVATE
        src/PluginProcessor.cpp
        src/PluginEditor.cpp
        src/core/ModalBank.cpp
        src/core/Exciter.cpp
        src/synth/ModalVoice.cpp
        src/synth/VoiceManager.cpp
        src/fx/Reverb.cpp
        src/gui/ModalDisplay.cpp
        src/gui/ControlPanel.cpp
)

target_include_directories(ModalPercussion
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(ModalPercussion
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

target_compile_definitions(ModalPercussion
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_DISPLAY_SPLASH_SCREEN=0
)
```

---

## 🎹 PRESETS

### Tubular Bell.json
```json
{
    "name": "Tubular Bell",
    "author": "EigenLab",
    "parameters": {
        "decay": 4.0,
        "brightness": 0.7,
        "inharmonicity": 0.05,
        "coupling": 0.2,
        "attack": 0.6,
        "material": 0,
        "mix": 0.85,
        "volume": -9
    }
}
```

### Tibetan Gong.json
```json
{
    "name": "Tibetan Gong",
    "author": "EigenLab",
    "parameters": {
        "decay": 8.0,
        "brightness": 0.4,
        "inharmonicity": 0.3,
        "coupling": 0.6,
        "attack": 0.3,
        "material": 1,
        "mix": 0.9,
        "volume": -6
    }
}
```

### Metal Marimba.json
```json
{
    "name": "Metal Marimba",
    "author": "EigenLab",
    "parameters": {
        "decay": 1.5,
        "brightness": 0.8,
        "inharmonicity": 0.02,
        "coupling": 0.1,
        "attack": 0.7,
        "material": 2,
        "mix": 0.75,
        "volume": -12
    }
}
```

---

## ✅ CHECKLIST DE TAREAS

### Fase 1: Estructura
- [ ] Crear directorio `plugins/ModalPercussion/`
- [ ] Crear subdirectorios: `src/core`, `src/synth`, `src/fx`, `src/gui`, `resources/icons`, `resources/presets`
- [ ] Crear CMakeLists.txt del plugin
- [ ] Añadir `add_subdirectory(plugins/ModalPercussion)` al CMakeLists.txt principal

### Fase 2: Core Audio
- [ ] Implementar `Mode.h`
- [ ] Implementar `ModalBank.h/.cpp`
- [ ] Implementar `Exciter.h/.cpp`
- [ ] Implementar `MaterialPresets.h`

### Fase 3: Synth
- [ ] Implementar `ModalVoice.h/.cpp`
- [ ] Implementar `VoiceManager.h/.cpp`
- [ ] Conectar con PluginProcessor

### Fase 4: FX
- [ ] Implementar `Reverb.h/.cpp` (reutilizar de HGE si aplica)
- [ ] Implementar `Limiter.h`

### Fase 5: GUI
- [ ] Implementar `ModalDisplay.h/.cpp`
- [ ] Implementar `ControlPanel.h/.cpp`
- [ ] Implementar `PluginEditor.h/.cpp`

### Fase 6: Plugin Processor
- [ ] Implementar `PluginProcessor.h/.cpp` con todos los parámetros
- [ ] Conectar MIDI, voces, FX y GUI

### Fase 7: Assets
- [ ] Crear `logo.svg` con el diseño especificado
- [ ] Generar `icon_512.png` y `icon_128.png`
- [ ] Crear presets JSON

### Fase 8: Build & Test
- [ ] Compilar: `cmake -B build && cmake --build build --target ModalPercussion -j8`
- [ ] Ejecutar standalone y verificar:
  - [ ] Las notas MIDI producen sonido
  - [ ] Los 4 materiales suenan diferentes
  - [ ] El decay funciona
  - [ ] La visualización de modos responde
  - [ ] Los presets cargan correctamente

### Fase 9: Polish
- [ ] Ajustar niveles de volumen
- [ ] Verificar que no hay clipping
- [ ] Probar polifonía (10+ notas simultáneas)

---

## 🔗 REFERENCIAS

- **Síntesis Modal**: [Julius O. Smith - Physical Audio Signal Processing](https://ccrma.stanford.edu/~jos/pasp/)
- **Parciales de Campana**: Fletcher & Rossing, "The Physics of Musical Instruments"
- **JUCE Synth Tutorial**: [JUCE Tutorial - Build a Synth](https://docs.juce.com/master/tutorial_synth_using_midi_input.html)
- **HarmonicGrooveEngine**: Referencia de estructura en el mismo monorepo

---

## 📝 NOTAS FINALES

Este documento contiene TODO lo necesario para que Claude Code construya Modal Percussion de forma autónoma. El resultado debe ser:

1. **Un plugin funcional** que responde a MIDI y produce sonido de percusión metálica
2. **32 modos vibratorios** con frecuencias y amplitudes físicamente plausibles
3. **4 presets de materiales** con características sonoras distintas
4. **GUI con visualización** de la energía de cada modo en tiempo real
5. **Logo épico** estilo EigenLab

¡Adelante, Claude! 🔔✨
