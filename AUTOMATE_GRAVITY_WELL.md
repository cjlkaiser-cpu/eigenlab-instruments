# 🌌 AUTOMATE: Gravity Well

> **Instrumento autónomo para Claude Code**
> Port nativo de Cadencia Orbital - Síntesis gravitacional con partículas orbitando

---

## 🎯 PROMPT DE EJECUCIÓN

```
Eres Claude Code. Tu misión es crear el plugin "Gravity Well" para eigenlab-instruments.

Lee /Users/carlos/Projects/eigenlab-instruments/AUTOMATE_GRAVITY_WELL.md y ejecuta TODAS las tareas en orden.

Debes:
1. Crear la estructura del plugin siguiendo HarmonicGrooveEngine como referencia
2. Implementar física gravitacional (RK4, partículas, atractores)
3. Implementar síntesis Karplus-Strong polifónica
4. Crear GUI con visualización de órbitas en tiempo real
5. Generar el logo SVG épico y convertirlo a PNG
6. Integrar en CMakeLists.txt principal
7. Compilar y verificar que funciona
8. Crear 3 presets: Solar System, Binary Star, Chaos Orbit

No preguntes, actúa. El usuario verá el resultado mañana.

Directorio de trabajo: /Users/carlos/Projects/eigenlab-instruments
```

---

## 📋 ESPECIFICACIONES

### Identidad
| Campo | Valor |
|-------|-------|
| Nombre | Gravity Well |
| Código JUCE | `Grvw` |
| Bundle ID | `com.eigenlab.gravitywell` |
| Color Acento | `#06b6d4` (Cyan) |
| Concepto | Partículas orbitando generan armonías - física → música |

### Arquitectura de Audio

```
┌─────────────────────────────────────────────────────────────────┐
│                      GRAVITY WELL                                │
├─────────────────────────────────────────────────────────────────┤
│                                                                  │
│  PhysicsEngine (60 fps)                                         │
│  ├── Particle[8] (posición, velocidad, masa)                    │
│  ├── Attractor[7] (uno por grado de escala)                     │
│  └── step() → actualiza posiciones con RK4                      │
│                    ↓                                             │
│  HarmonyMapper                                                   │
│  ├── distancia a atractor → volumen                             │
│  ├── atractor más cercano → nota                                │
│  └── velocidad → modulación                                      │
│                    ↓                                             │
│  SynthEngine (Karplus-Strong polifónico)                        │
│  ├── Voice[16]                                                   │
│  └── FX: Delay + Reverb                                          │
│                    ↓                                             │
│  Audio Output                                                    │
│                                                                  │
└─────────────────────────────────────────────────────────────────┘
```

### Parámetros

| ID | Nombre | Rango | Default | Descripción |
|----|--------|-------|---------|-------------|
| `gravity` | Gravity | 0.1-10.0 | 1.0 | Fuerza gravitacional |
| `damping` | Damping | 0.0-0.99 | 0.01 | Fricción orbital |
| `particles` | Particles | 1-8 | 4 | Número de partículas |
| `scale` | Scale | 0-11 | 0 | Escala (Mayor, Menor, etc) |
| `root` | Root Note | 0-11 | 0 | Nota raíz (C, C#, D...) |
| `octave` | Octave | 2-6 | 4 | Octava base |
| `brightness` | Brightness | 0.0-1.0 | 0.5 | Brillo Karplus-Strong |
| `decay` | Decay | 0.1-10.0 | 2.0 | Decay de cuerdas |
| `reverb` | Reverb | 0.0-1.0 | 0.4 | Mix reverb |
| `delay` | Delay Mix | 0.0-1.0 | 0.3 | Mix delay |
| `volume` | Volume | -60-0dB | -12 | Volumen master |

---

## 📁 ESTRUCTURA DE ARCHIVOS

```
plugins/GravityWell/
├── CMakeLists.txt
├── resources/
│   ├── icons/
│   │   ├── logo.svg
│   │   ├── icon_512.png
│   │   └── icon_128.png
│   └── presets/
│       ├── Solar System.json
│       ├── Binary Star.json
│       └── Chaos Orbit.json
└── src/
    ├── PluginProcessor.h
    ├── PluginProcessor.cpp
    ├── PluginEditor.h
    ├── PluginEditor.cpp
    ├── physics/
    │   ├── Particle.h
    │   ├── Attractor.h
    │   ├── PhysicsEngine.h
    │   └── PhysicsEngine.cpp
    ├── harmony/
    │   ├── ScaleManager.h
    │   └── HarmonyMapper.h
    ├── synth/
    │   ├── KarplusVoice.h
    │   ├── KarplusVoice.cpp
    │   ├── VoiceManager.h
    │   └── VoiceManager.cpp
    ├── fx/
    │   ├── Delay.h
    │   └── Reverb.h
    └── gui/
        ├── OrbitView.h
        ├── OrbitView.cpp
        └── ControlPanel.h
```

---

## 🔧 IMPLEMENTACIÓN CORE

### Particle.h
```cpp
#pragma once
#include <cmath>

namespace gravwell {

struct Vec2 {
    float x = 0.0f, y = 0.0f;

    Vec2 operator+(const Vec2& o) const { return {x + o.x, y + o.y}; }
    Vec2 operator-(const Vec2& o) const { return {x - o.x, y - o.y}; }
    Vec2 operator*(float s) const { return {x * s, y * s}; }
    float length() const { return std::sqrt(x * x + y * y); }
    Vec2 normalized() const {
        float l = length();
        return l > 0.0001f ? Vec2{x/l, y/l} : Vec2{0, 0};
    }
};

struct Particle {
    Vec2 position{0.0f, 0.0f};
    Vec2 velocity{0.0f, 0.0f};
    float mass = 1.0f;
    bool active = true;

    // Trail for visualization
    static constexpr int TRAIL_LENGTH = 64;
    Vec2 trail[TRAIL_LENGTH];
    int trailIndex = 0;

    void updateTrail() {
        trail[trailIndex] = position;
        trailIndex = (trailIndex + 1) % TRAIL_LENGTH;
    }
};

} // namespace gravwell
```

### Attractor.h
```cpp
#pragma once
#include "Particle.h"

namespace gravwell {

struct Attractor {
    Vec2 position{0.0f, 0.0f};
    float mass = 100.0f;
    int scaleIndex = 0;  // Which scale degree this represents
    bool active = true;

    // Calculate gravitational force on a particle
    Vec2 forceOn(const Particle& p, float G) const {
        Vec2 dir = position - p.position;
        float dist = dir.length();
        if (dist < 0.1f) dist = 0.1f;  // Prevent singularity
        float forceMag = G * mass * p.mass / (dist * dist);
        return dir.normalized() * forceMag;
    }
};

} // namespace gravwell
```

### PhysicsEngine.h
```cpp
#pragma once
#include "Particle.h"
#include "Attractor.h"
#include <array>
#include <functional>

namespace gravwell {

constexpr int MAX_PARTICLES = 8;
constexpr int MAX_ATTRACTORS = 7;

class PhysicsEngine {
public:
    PhysicsEngine();

    void setGravity(float g) { gravity = g; }
    void setDamping(float d) { damping = d; }
    void setActiveParticles(int n);

    void step(float dt);
    void reset();
    void randomize();

    // Callback when particle crosses attractor threshold
    using NoteCallback = std::function<void(int particleIdx, int attractorIdx, float velocity)>;
    void setNoteCallback(NoteCallback cb) { noteCallback = cb; }

    const std::array<Particle, MAX_PARTICLES>& getParticles() const { return particles; }
    const std::array<Attractor, MAX_ATTRACTORS>& getAttractors() const { return attractors; }

    void setupAttractorsForScale();  // Position attractors in circle

private:
    std::array<Particle, MAX_PARTICLES> particles;
    std::array<Attractor, MAX_ATTRACTORS> attractors;

    float gravity = 1.0f;
    float damping = 0.01f;
    int activeParticleCount = 4;

    NoteCallback noteCallback;
    std::array<int, MAX_PARTICLES> lastClosestAttractor;

    Vec2 computeAcceleration(const Particle& p) const;
    void rk4Step(Particle& p, float dt);
    void checkAttractorProximity();
};

} // namespace gravwell
```

### PhysicsEngine.cpp
```cpp
#include "PhysicsEngine.h"
#include <cmath>
#include <random>

namespace gravwell {

PhysicsEngine::PhysicsEngine() {
    lastClosestAttractor.fill(-1);
    setupAttractorsForScale();
    randomize();
}

void PhysicsEngine::setupAttractorsForScale() {
    // Position 7 attractors in a circle (one per scale degree)
    float radius = 0.7f;
    for (int i = 0; i < MAX_ATTRACTORS; ++i) {
        float angle = static_cast<float>(i) * 2.0f * 3.14159f / MAX_ATTRACTORS;
        attractors[i].position = {radius * std::cos(angle), radius * std::sin(angle)};
        attractors[i].scaleIndex = i;
        attractors[i].mass = 100.0f;
        attractors[i].active = true;
    }
}

void PhysicsEngine::setActiveParticles(int n) {
    activeParticleCount = std::clamp(n, 1, MAX_PARTICLES);
    for (int i = 0; i < MAX_PARTICLES; ++i) {
        particles[i].active = (i < activeParticleCount);
    }
}

Vec2 PhysicsEngine::computeAcceleration(const Particle& p) const {
    Vec2 totalForce{0.0f, 0.0f};

    for (const auto& att : attractors) {
        if (att.active) {
            Vec2 f = att.forceOn(p, gravity);
            totalForce = totalForce + f;
        }
    }

    // Add damping
    totalForce = totalForce - p.velocity * damping;

    return totalForce * (1.0f / p.mass);
}

void PhysicsEngine::rk4Step(Particle& p, float dt) {
    // RK4 integration
    Vec2 k1v = computeAcceleration(p) * dt;
    Vec2 k1x = p.velocity * dt;

    Particle temp = p;
    temp.position = p.position + k1x * 0.5f;
    temp.velocity = p.velocity + k1v * 0.5f;
    Vec2 k2v = computeAcceleration(temp) * dt;
    Vec2 k2x = temp.velocity * dt;

    temp.position = p.position + k2x * 0.5f;
    temp.velocity = p.velocity + k2v * 0.5f;
    Vec2 k3v = computeAcceleration(temp) * dt;
    Vec2 k3x = temp.velocity * dt;

    temp.position = p.position + k3x;
    temp.velocity = p.velocity + k3v;
    Vec2 k4v = computeAcceleration(temp) * dt;
    Vec2 k4x = temp.velocity * dt;

    p.velocity = p.velocity + (k1v + k2v * 2.0f + k3v * 2.0f + k4v) * (1.0f / 6.0f);
    p.position = p.position + (k1x + k2x * 2.0f + k3x * 2.0f + k4x) * (1.0f / 6.0f);

    // Boundary wrap
    if (p.position.x > 1.0f) p.position.x -= 2.0f;
    if (p.position.x < -1.0f) p.position.x += 2.0f;
    if (p.position.y > 1.0f) p.position.y -= 2.0f;
    if (p.position.y < -1.0f) p.position.y += 2.0f;
}

void PhysicsEngine::step(float dt) {
    for (int i = 0; i < activeParticleCount; ++i) {
        if (particles[i].active) {
            rk4Step(particles[i], dt);
            particles[i].updateTrail();
        }
    }
    checkAttractorProximity();
}

void PhysicsEngine::checkAttractorProximity() {
    constexpr float TRIGGER_RADIUS = 0.15f;

    for (int pi = 0; pi < activeParticleCount; ++pi) {
        if (!particles[pi].active) continue;

        int closest = -1;
        float closestDist = 999.0f;

        for (int ai = 0; ai < MAX_ATTRACTORS; ++ai) {
            if (!attractors[ai].active) continue;
            float dist = (particles[pi].position - attractors[ai].position).length();
            if (dist < closestDist) {
                closestDist = dist;
                closest = ai;
            }
        }

        // Trigger note if crossed into new attractor zone
        if (closest != lastClosestAttractor[pi] && closestDist < TRIGGER_RADIUS) {
            if (noteCallback) {
                float vel = std::min(particles[pi].velocity.length() * 2.0f, 1.0f);
                noteCallback(pi, closest, vel);
            }
        }
        lastClosestAttractor[pi] = closest;
    }
}

void PhysicsEngine::randomize() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> posDist(-0.5f, 0.5f);
    std::uniform_real_distribution<float> velDist(-0.3f, 0.3f);

    for (int i = 0; i < MAX_PARTICLES; ++i) {
        particles[i].position = {posDist(gen), posDist(gen)};
        particles[i].velocity = {velDist(gen), velDist(gen)};
        particles[i].active = (i < activeParticleCount);
    }
}

void PhysicsEngine::reset() {
    for (auto& p : particles) {
        p.position = {0.0f, 0.0f};
        p.velocity = {0.0f, 0.0f};
    }
    lastClosestAttractor.fill(-1);
}

} // namespace gravwell
```

### ScaleManager.h
```cpp
#pragma once
#include <array>
#include <vector>

namespace gravwell {

class ScaleManager {
public:
    enum Scale {
        Major = 0, Minor, Dorian, Phrygian, Lydian, Mixolydian, Aeolian,
        Locrian, PentatonicMaj, PentatonicMin, Blues, Chromatic
    };

    static constexpr int SCALES[][7] = {
        {0, 2, 4, 5, 7, 9, 11},  // Major
        {0, 2, 3, 5, 7, 8, 10},  // Minor
        {0, 2, 3, 5, 7, 9, 10},  // Dorian
        {0, 1, 3, 5, 7, 8, 10},  // Phrygian
        {0, 2, 4, 6, 7, 9, 11},  // Lydian
        {0, 2, 4, 5, 7, 9, 10},  // Mixolydian
        {0, 2, 3, 5, 7, 8, 10},  // Aeolian
        {0, 1, 3, 5, 6, 8, 10},  // Locrian
        {0, 2, 4, 7, 9, 0, 0},   // Pentatonic Major (5 notes)
        {0, 3, 5, 7, 10, 0, 0},  // Pentatonic Minor (5 notes)
        {0, 3, 5, 6, 7, 10, 0},  // Blues (6 notes)
        {0, 1, 2, 3, 4, 5, 6},   // Chromatic (first 7)
    };

    static int getMidiNote(int scaleDegree, int rootNote, int octave, Scale scale) {
        int semitone = SCALES[static_cast<int>(scale)][scaleDegree % 7];
        return rootNote + octave * 12 + semitone;
    }

    static float midiToFreq(int midiNote) {
        return 440.0f * std::pow(2.0f, (midiNote - 69) / 12.0f);
    }
};

} // namespace gravwell
```

### KarplusVoice.h
```cpp
#pragma once
#include <vector>
#include <random>

namespace gravwell {

class KarplusVoice {
public:
    KarplusVoice() : gen(std::random_device{}()) {}

    void noteOn(float frequency, float velocity, float sampleRate);
    void noteOff();
    float processSample();

    bool isActive() const { return active; }
    void setBrightness(float b) { brightness = b; }
    void setDecay(float d) { decay = d; }

private:
    std::vector<float> delayLine;
    int writeIndex = 0;
    float output = 0.0f;

    bool active = false;
    float brightness = 0.5f;
    float decay = 0.99f;
    float currentDecay = 0.99f;

    float prevSample = 0.0f;
    std::mt19937 gen;
};

} // namespace gravwell
```

### KarplusVoice.cpp
```cpp
#include "KarplusVoice.h"
#include <cmath>

namespace gravwell {

void KarplusVoice::noteOn(float frequency, float sampleRate, float velocity) {
    int length = static_cast<int>(sampleRate / frequency);
    if (length < 2) length = 2;

    delayLine.resize(length);
    writeIndex = 0;

    // Fill with noise burst
    std::uniform_real_distribution<float> dist(-velocity, velocity);
    for (auto& s : delayLine) {
        s = dist(gen);
    }

    // Decay based on parameter
    currentDecay = 0.99f + decay * 0.009f;  // 0.99 to 0.999

    active = true;
    prevSample = 0.0f;
}

void KarplusVoice::noteOff() {
    // Karplus-Strong decays naturally, just mark for potential early release
}

float KarplusVoice::processSample() {
    if (!active || delayLine.empty()) return 0.0f;

    output = delayLine[writeIndex];

    // Karplus-Strong averaging filter with brightness control
    int nextIndex = (writeIndex + 1) % delayLine.size();
    float averaged = (delayLine[writeIndex] + delayLine[nextIndex]) * 0.5f;

    // Brightness: blend between pure average (dark) and less filtered (bright)
    float filtered = prevSample + brightness * (averaged - prevSample);
    prevSample = filtered;

    delayLine[writeIndex] = filtered * currentDecay;

    writeIndex = nextIndex;

    // Check if decayed
    if (std::abs(output) < 0.0001f) {
        bool silent = true;
        for (float s : delayLine) {
            if (std::abs(s) > 0.0001f) {
                silent = false;
                break;
            }
        }
        if (silent) active = false;
    }

    return output;
}

} // namespace gravwell
```

---

## 🎨 GUI

### OrbitView.h/.cpp - Visualización de partículas y órbitas

```cpp
// OrbitView.h
#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "../physics/PhysicsEngine.h"

namespace gravwell {

class OrbitView : public juce::Component, public juce::Timer {
public:
    OrbitView();
    ~OrbitView() override;

    void setPhysicsEngine(PhysicsEngine* engine) { physics = engine; }
    void paint(juce::Graphics& g) override;
    void timerCallback() override;
    void mouseDown(const juce::MouseEvent& e) override;

private:
    PhysicsEngine* physics = nullptr;
    juce::Point<float> toScreen(Vec2 p) const;

    const juce::Colour accent{0xff06b6d4};
};

} // namespace gravwell
```

```cpp
// OrbitView.cpp
#include "OrbitView.h"

namespace gravwell {

OrbitView::OrbitView() {
    startTimerHz(60);
}

OrbitView::~OrbitView() {
    stopTimer();
}

void OrbitView::timerCallback() {
    repaint();
}

juce::Point<float> OrbitView::toScreen(Vec2 p) const {
    float cx = getWidth() * 0.5f;
    float cy = getHeight() * 0.5f;
    float scale = std::min(cx, cy) * 0.9f;
    return {cx + p.x * scale, cy + p.y * scale};
}

void OrbitView::paint(juce::Graphics& g) {
    g.fillAll(juce::Colour(0xff0a0a0f));

    if (!physics) return;

    const auto& attractors = physics->getAttractors();
    const auto& particles = physics->getParticles();

    // Draw attractors
    for (const auto& att : attractors) {
        if (!att.active) continue;
        auto pos = toScreen(att.position);

        // Glow
        g.setColour(accent.withAlpha(0.2f));
        g.fillEllipse(pos.x - 20, pos.y - 20, 40, 40);

        // Core
        g.setColour(accent);
        g.fillEllipse(pos.x - 8, pos.y - 8, 16, 16);
    }

    // Draw particle trails and particles
    for (int i = 0; i < MAX_PARTICLES; ++i) {
        const auto& p = particles[i];
        if (!p.active) continue;

        // Trail
        juce::Path trail;
        bool first = true;
        for (int j = 0; j < Particle::TRAIL_LENGTH; ++j) {
            int idx = (p.trailIndex + j) % Particle::TRAIL_LENGTH;
            auto pt = toScreen(p.trail[idx]);
            if (first) {
                trail.startNewSubPath(pt);
                first = false;
            } else {
                trail.lineTo(pt);
            }
        }
        float alpha = 0.3f + (i * 0.1f);
        g.setColour(juce::Colour(0xffffffff).withAlpha(alpha));
        g.strokePath(trail, juce::PathStrokeType(1.5f));

        // Particle
        auto pos = toScreen(p.position);
        g.setColour(juce::Colours::white);
        g.fillEllipse(pos.x - 5, pos.y - 5, 10, 10);
    }
}

void OrbitView::mouseDown(const juce::MouseEvent& e) {
    if (physics) {
        physics->randomize();
    }
}

} // namespace gravwell
```

---

## 🏷️ LOGO

### Concepto Visual
- **Forma principal**: Órbitas elípticas con partículas
- **Centro**: Atractor gravitacional brillante
- **Estilo**: Cyan (#06b6d4) sobre fondo oscuro

### SVG del Logo
```svg
<svg viewBox="0 0 512 512" xmlns="http://www.w3.org/2000/svg">
  <defs>
    <linearGradient id="cyanGrad" x1="0%" y1="0%" x2="100%" y2="100%">
      <stop offset="0%" style="stop-color:#22d3ee"/>
      <stop offset="100%" style="stop-color:#06b6d4"/>
    </linearGradient>
    <filter id="glow">
      <feGaussianBlur stdDeviation="8" result="blur"/>
      <feMerge>
        <feMergeNode in="blur"/>
        <feMergeNode in="SourceGraphic"/>
      </feMerge>
    </filter>
  </defs>

  <!-- Background -->
  <circle cx="256" cy="256" r="240" fill="#0a0a0f" stroke="url(#cyanGrad)" stroke-width="2"/>

  <!-- Orbital paths -->
  <ellipse cx="256" cy="256" rx="180" ry="80" fill="none" stroke="url(#cyanGrad)" stroke-width="1.5" opacity="0.4" transform="rotate(-20 256 256)"/>
  <ellipse cx="256" cy="256" rx="140" ry="100" fill="none" stroke="url(#cyanGrad)" stroke-width="1.5" opacity="0.5" transform="rotate(30 256 256)"/>
  <ellipse cx="256" cy="256" rx="100" ry="60" fill="none" stroke="url(#cyanGrad)" stroke-width="1.5" opacity="0.6" transform="rotate(-50 256 256)"/>

  <!-- Central attractor with glow -->
  <circle cx="256" cy="256" r="30" fill="#0891b2" filter="url(#glow)"/>
  <circle cx="256" cy="256" r="20" fill="url(#cyanGrad)"/>
  <circle cx="250" cy="250" r="6" fill="white" opacity="0.5"/>

  <!-- Orbiting particles -->
  <circle cx="400" cy="200" r="8" fill="white" filter="url(#glow)"/>
  <circle cx="150" cy="300" r="6" fill="white" filter="url(#glow)"/>
  <circle cx="300" cy="380" r="7" fill="white" filter="url(#glow)"/>
  <circle cx="180" cy="180" r="5" fill="white" filter="url(#glow)"/>

  <!-- Particle trails -->
  <path d="M 400 200 Q 350 150 300 180" fill="none" stroke="white" stroke-width="2" opacity="0.3"/>
  <path d="M 150 300 Q 200 350 250 320" fill="none" stroke="white" stroke-width="2" opacity="0.3"/>
  <path d="M 300 380 Q 350 350 380 300" fill="none" stroke="white" stroke-width="2" opacity="0.3"/>

  <!-- Small stars -->
  <g fill="#22d3ee" opacity="0.6">
    <circle cx="80" cy="100" r="2"/>
    <circle cx="420" cy="80" r="2"/>
    <circle cx="450" cy="400" r="2"/>
    <circle cx="70" cy="380" r="2"/>
    <circle cx="350" cy="450" r="1.5"/>
    <circle cx="150" cy="80" r="1.5"/>
  </g>
</svg>
```

---

## 📦 CMakeLists.txt

```cmake
juce_add_plugin(GravityWell
    COMPANY_NAME "EigenLab"
    BUNDLE_ID "com.eigenlab.gravitywell"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE Eglb
    PLUGIN_CODE Grvw
    FORMATS Standalone VST3 AU
    PRODUCT_NAME "Gravity Well"
    ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/resources/icons/icon_512.png"
    ICON_SMALL "${CMAKE_CURRENT_SOURCE_DIR}/resources/icons/icon_128.png"
)

target_sources(GravityWell
    PRIVATE
        src/PluginProcessor.cpp
        src/PluginEditor.cpp
        src/physics/PhysicsEngine.cpp
        src/synth/KarplusVoice.cpp
        src/synth/VoiceManager.cpp
        src/gui/OrbitView.cpp
        src/gui/ControlPanel.cpp
)

target_include_directories(GravityWell PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_link_libraries(GravityWell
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

target_compile_definitions(GravityWell
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_DISPLAY_SPLASH_SCREEN=0
)
```

---

## 🎹 PRESETS

### Solar System.json
```json
{
    "name": "Solar System",
    "author": "EigenLab",
    "parameters": {
        "gravity": 1.0,
        "damping": 0.005,
        "particles": 4,
        "scale": 0,
        "root": 0,
        "octave": 4,
        "brightness": 0.6,
        "decay": 3.0,
        "reverb": 0.5,
        "delay": 0.3,
        "volume": -9
    }
}
```

### Binary Star.json
```json
{
    "name": "Binary Star",
    "author": "EigenLab",
    "parameters": {
        "gravity": 2.5,
        "damping": 0.02,
        "particles": 2,
        "scale": 1,
        "root": 7,
        "octave": 3,
        "brightness": 0.4,
        "decay": 5.0,
        "reverb": 0.7,
        "delay": 0.5,
        "volume": -6
    }
}
```

### Chaos Orbit.json
```json
{
    "name": "Chaos Orbit",
    "author": "EigenLab",
    "parameters": {
        "gravity": 5.0,
        "damping": 0.001,
        "particles": 8,
        "scale": 10,
        "root": 0,
        "octave": 4,
        "brightness": 0.8,
        "decay": 1.0,
        "reverb": 0.3,
        "delay": 0.6,
        "volume": -12
    }
}
```

---

## ✅ CHECKLIST DE TAREAS

### Fase 1: Estructura
- [ ] Crear directorio `plugins/GravityWell/`
- [ ] Crear subdirectorios
- [ ] Crear CMakeLists.txt
- [ ] Añadir al CMakeLists.txt principal

### Fase 2: Física
- [ ] Implementar `Particle.h`
- [ ] Implementar `Attractor.h`
- [ ] Implementar `PhysicsEngine.h/.cpp`

### Fase 3: Armonía
- [ ] Implementar `ScaleManager.h`
- [ ] Implementar `HarmonyMapper.h`

### Fase 4: Síntesis
- [ ] Implementar `KarplusVoice.h/.cpp`
- [ ] Implementar `VoiceManager.h/.cpp`

### Fase 5: FX
- [ ] Implementar `Delay.h`
- [ ] Implementar `Reverb.h`

### Fase 6: GUI
- [ ] Implementar `OrbitView.h/.cpp`
- [ ] Implementar `ControlPanel.h/.cpp`

### Fase 7: Plugin
- [ ] Implementar `PluginProcessor.h/.cpp`
- [ ] Implementar `PluginEditor.h/.cpp`

### Fase 8: Assets
- [ ] Crear `logo.svg`
- [ ] Generar PNGs
- [ ] Crear presets

### Fase 9: Build & Test
- [ ] Compilar
- [ ] Probar órbitas
- [ ] Verificar sonido

---

## 🔗 REFERENCIAS

- **Cadencia Orbital**: Versión web original en Physics Sound Lab
- **Karplus-Strong**: [Julius O. Smith](https://ccrma.stanford.edu/~jos/pasp/Karplus_Strong_Algorithm.html)
- **Integración RK4**: [Wikipedia](https://en.wikipedia.org/wiki/Runge%E2%80%93Kutta_methods)
