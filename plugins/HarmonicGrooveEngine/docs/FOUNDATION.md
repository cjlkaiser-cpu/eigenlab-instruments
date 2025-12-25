# Harmonic Groove Engine - Foundation Document

*Instrumento Generativo C++/JUCE*
*Autómata Celular → Secuenciador Polirítmico con Evolución Armónica*

**Estado: v2.1 Implementado** | **Última actualización: 25 Diciembre 2025**

---

## 1. Concepto Central

### El Problema
Los secuenciadores basados en autómatas celulares típicos tratan el grid como "un piano gigante donde todo suena a la vez", resultando en ruido caótico sin estructura musical.

### La Solución
**Zonificación Rítmica + Evolución Armónica Híbrida**

El autómata decide **QUÉ** suena.
El motor decide **CUÁNDO** suena (groove).
El tiempo decide **CÓMO** suena (armonía evolutiva).

```
┌─────────────────────────────────────────────────────────────┐
│                  HARMONIC GROOVE ENGINE                     │
├─────────────────────────────────────────────────────────────┤
│                                                             │
│   CELLULAR AUTOMATA ──► RHYTHM ZONES ──► MODAL EVOLUTION   │
│   (pattern generation)  (groove structure)  (harmonic arc) │
│                                                             │
│   "Emergencia controlada con musicalidad garantizada"       │
│                                                             │
└─────────────────────────────────────────────────────────────┘
```

---

## 2. Ubicación del Proyecto

```
/Users/carlos/Projects/eigenlab-instruments/
├── plugins/HarmonicGrooveEngine/   ← ESTE PROYECTO
├── plugins/ResonantGraphSynth/     ← Karplus-Strong synth
├── common/                         ← Headers compartidos
├── libs/JUCE/                      ← Submodule
└── CMakeLists.txt                  ← Build system
```

### Build
```bash
cd /Users/carlos/Projects/eigenlab-instruments
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --target HarmonicGrooveEngine_Standalone -j8

# Ejecutar
open build/plugins/HarmonicGrooveEngine/HarmonicGrooveEngine_artefacts/Release/Standalone/Harmonic\ Groove\ Engine.app
```

---

## 3. Arquitectura Implementada

```
┌─────────────────────────────────────────────────────────────────┐
│                    HARMONIC GROOVE ENGINE                       │
├─────────────────────────────────────────────────────────────────┤
│                                                                 │
│  ┌───────────────────────────────────────────────────────────┐ │
│  │                    AUTOMATA CORE ✅                        │ │
│  │  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐       │ │
│  │  │   Grid.h    │  │   Rule      │  │ GridAnalyzer│       │ │
│  │  │   32×32     │  │  B3/S23     │  │  entropy,   │       │ │
│  │  │   + ages    │  │  + presets  │  │  symmetry   │       │ │
│  │  └─────────────┘  └─────────────┘  └─────────────┘       │ │
│  └───────────────────────────────────────────────────────────┘ │
│                              │                                  │
│                              ▼                                  │
│  ┌───────────────────────────────────────────────────────────┐ │
│  │                    GROOVE ENGINE ✅                        │ │
│  │  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐       │ │
│  │  │  Zone.h     │  │ GrooveClock │  │  Density    │       │ │
│  │  │  3 zones    │  │  BPM,swing  │  │  Gate       │       │ │
│  │  │  + presets  │  │  subdiv     │  │  (4 modes)  │       │ │
│  │  └─────────────┘  └─────────────┘  └─────────────┘       │ │
│  └───────────────────────────────────────────────────────────┘ │
│                              │                                  │
│                              ▼                                  │
│  ┌───────────────────────────────────────────────────────────┐ │
│  │                    MODAL MIXER ✅                          │ │
│  │  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐       │ │
│  │  │ PatternAge  │  │ Modulation  │  │ UserControl │       │ │
│  │  │  drift      │  │  Zones (5)  │  │  bias,lock  │       │ │
│  │  │  ±1.0       │  │  corners+   │  │  override   │       │ │
│  │  └─────────────┘  └─────────────┘  └─────────────┘       │ │
│  └───────────────────────────────────────────────────────────┘ │
│                              │                                  │
│                              ▼                                  │
│  ┌───────────────────────────────────────────────────────────┐ │
│  │                    SYNTH ENGINE ✅                         │ │
│  │  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐       │ │
│  │  │ VoiceManager│  │   Voice     │  │  Auto-rel   │       │ │
│  │  │  32 poly    │  │  osc+flt+   │  │  + panic    │       │ │
│  │  │  stealing   │  │  ADSR+pan   │  │  + kill     │       │ │
│  │  └─────────────┘  └─────────────┘  └─────────────┘       │ │
│  └───────────────────────────────────────────────────────────┘ │
│                              │                                  │
│                              ▼                                  │
│  ┌───────────────────────────────────────────────────────────┐ │
│  │                       FX CHAIN ✅                          │ │
│  │  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐       │ │
│  │  │  Delay.h    │  │  Reverb.h   │  │ MasterBus.h │       │ │
│  │  │  tempo-sync │  │  pre-delay  │  │  (disabled) │       │ │
│  │  │  ping-pong  │  │  room+damp  │  │  EQ+limit   │       │ │
│  │  └─────────────┘  └─────────────┘  └─────────────┘       │ │
│  └───────────────────────────────────────────────────────────┘ │
│                              │                                  │
│                              ▼                                  │
│  ┌───────────────────────────────────────────────────────────┐ │
│  │                       GUI ✅                               │ │
│  │  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐       │ │
│  │  │  GridView   │  │  Mode/      │  │  Transport  │       │ │
│  │  │  interactive│  │  Tension    │  │  + FX knobs │       │ │
│  │  │  + zones    │  │  display    │  │  + Panic    │       │ │
│  │  └─────────────┘  └─────────────┘  └─────────────┘       │ │
│  └───────────────────────────────────────────────────────────┘ │
│                                                                 │
└─────────────────────────────────────────────────────────────────┘
```

---

## 4. Sistema de Zonificación Rítmica

### 4.1 Las Tres Zonas

```
┌────────────────────────────────────────┐
│          GRID 32×32                    │
├────────────────────────────────────────┤
│  Filas 24-31: SPARKLE ZONE (púrpura)   │
│  ════════════════════════════════════  │
│  • Subdivisión: 1/16 (semicorcheas)    │
│  • Registro: C5-C7 (agudo)             │
│  • Síntesis: triangle, bright filter   │
│  • Rol: melodía, arpegios, texturas    │
├────────────────────────────────────────┤
│  Filas 8-23: PAD ZONE (verde)          │
│  ════════════════════════════════════  │
│  • Subdivisión: 1/8 (corcheas)         │
│  • Registro: C3-C5 (medio)             │
│  • Síntesis: saw + unison 4 + detuned  │
│  • Rol: acordes, armonía, relleno      │
├────────────────────────────────────────┤
│  Filas 0-7: BASSEMENT (azul)           │
│  ════════════════════════════════════  │
│  • Subdivisión: 1/4 (negras)           │
│  • Registro: C1-C3 (grave)             │
│  • Síntesis: saw, low-pass filter      │
│  • Rol: fundamento, bajo               │
└────────────────────────────────────────┘
```

### 4.2 Implementación (Zone.h)

```cpp
struct Zone {
    ZoneType type;
    std::string name;
    int startRow, endRow;
    int subdivision;        // 4, 8, 16
    int baseOctave;         // 1, 3, 5
    int octaveRange;        // 2
    float probability;      // 0-1
    int maxSimultaneous;    // density gate
    ZoneSynthPreset synth;  // preset per zone

    static Zone Bassement();  // rows 0-7
    static Zone Pad();        // rows 8-23
    static Zone Sparkle();    // rows 24-31
};
```

---

## 5. Sistema de Evolución Armónica

### 5.1 Escala de Tensión Modal

```
Tensión:  0.0 ─────────────────────────────────────────── 1.0
          │                                               │
Modo:     LIDIO   MAYOR   MIXO   DÓRICO  MENOR  FRIGIO  LOCRIO
          │         │       │       │       │       │       │
Carácter: luz    estable  groove  neutro  triste oscuro  caos
```

### 5.2 ModalMixer

```cpp
class ModalMixer {
    PatternAge age;           // Drift basado en historial
    ModulationZoneSystem zones; // Triggers en esquinas
    UserControl user;         // Bias del usuario

    float currentTension = 0.35f;  // Start at Major

    eigenlab::Mode update(const Grid& grid, float entropy,
                          float populationDelta, float beatsElapsed);
};
```

---

## 6. Sistema de Efectos (FX)

### 6.1 Delay (Delay.h)

```cpp
class Delay {
    // Tempo-synced stereo delay
    SyncDivision syncLeft = Eighth;    // 1/8
    SyncDivision syncRight = DottedEighth; // 3/16
    float feedback = 0.4f;
    bool pingPong = true;

    // Filtering
    float highCut = 8000.0f;
    float lowCut = 80.0f;
};
```

**Divisiones disponibles:** Whole, Half, Quarter, Eighth, Sixteenth, Dotted*, Triplet*

### 6.2 Reverb (Reverb.h)

```cpp
class Reverb {
    float roomSize = 0.5f;    // 0-1
    float damping = 0.4f;
    float width = 1.0f;
    float preDelayMs = 20.0f; // 0-100ms
    float wetLevel = 0.0f;    // Default OFF
    bool freeze = false;
};
```

### 6.3 MasterBus (MasterBus.h)

```cpp
class MasterBus {
    // 3-band EQ (disabled by default - needs reimplementation)
    float lowGainDb, midGainDb, highGainDb;

    // Saturation (tanh soft clip)
    float saturation = 0.0f;

    // Limiter
    float limiterThreshold = -1.0f;

    bool enabled = false;  // OFF by default
};
```

---

## 7. Patrones Incluidos

| Patrón | Tipo | Comportamiento |
|--------|------|----------------|
| `glider` | Spaceship | Se mueve diagonalmente |
| `blinker` | Oscillator | Periodo 2 |
| `block` | Still life | Estable |
| `beehive` | Still life | Estable |
| `pulsar` | Oscillator | Periodo 3, simétrico |
| `glider_gun` | Gun | Produce gliders infinitos |
| `lwss` | Spaceship | Lightweight spaceship |
| `r_pentomino` | Methuselah | Caótico, estabiliza tarde |
| `acorn` | Methuselah | 5206 generaciones |
| `diehard` | Methuselah | Muere en 130 gen |

---

## 8. Estructura de Archivos

```
eigenlab-instruments/
├── plugins/HarmonicGrooveEngine/
│   ├── CMakeLists.txt
│   ├── docs/
│   │   └── FOUNDATION.md           ← Este documento
│   ├── src/
│   │   ├── PluginProcessor.h/cpp   ✅ Wiring completo
│   │   ├── PluginEditor.h/cpp      ✅ GUI con FX controls
│   │   │
│   │   ├── core/
│   │   │   ├── Grid.h/cpp          ✅ 32x32 + reglas + patrones
│   │   │   ├── GridAnalyzer.h      ✅ Entropy, symmetry, activity
│   │   │   └── Zone.h              ✅ 3 zonas + presets synth
│   │   │
│   │   ├── groove/
│   │   │   └── GrooveClock.h/cpp   ✅ BPM, swing, subdivisiones
│   │   │
│   │   ├── harmony/
│   │   │   ├── ModalMixer.h        ✅ Integración completa
│   │   │   ├── PatternAge.h        ✅ Drift chaos/stability
│   │   │   └── ModulationZones.h   ✅ 5 zonas trigger
│   │   │
│   │   ├── synth/
│   │   │   ├── VoiceManager.h      ✅ 32 voces + killAll
│   │   │   └── Voice.h             ✅ Osc + Filter + ADSR + auto-release
│   │   │
│   │   ├── fx/
│   │   │   ├── Reverb.h            ✅ Algorítmico + pre-delay
│   │   │   ├── Delay.h             ✅ Tempo-sync + ping-pong
│   │   │   └── MasterBus.h         ✅ EQ + Sat + Limiter (disabled)
│   │   │
│   │   └── gui/
│   │       └── GridView.h          ✅ Visualización interactiva
│   │
│   └── resources/
│       └── icons/
│           ├── icon.svg            ✅ Diseño Game of Life
│           ├── icon_512.png        ✅
│           └── HGE.icns            ✅ macOS bundle
│
├── common/include/eigenlab/
│   ├── Scale.h                     ✅ Modos, intervalos, midiToFreq
│   ├── ADSR.h                      ✅ Envelope simple
│   └── DesignSystem.h              ✅ Colores EigenLab
│
└── libs/JUCE/                      ✅ Submodule v8.x
```

---

## 9. Parámetros

### Main Controls

| ID | Nombre | Rango | Default |
|----|--------|-------|---------|
| `bpm` | BPM | 40-200 | 120 |
| `swing` | Swing | 0-0.7 | 0.0 |
| `gridSpeed` | Grid Speed | 0.25-4.0 | 1.0 |
| `tension` | Tension Bias | -1 to +1 | 0.0 |
| `root` | Root Note | 0-11 | 0 (C) |
| `density` | Grid Density | 0.1-0.7 | 0.3 |
| `masterVol` | Master Volume | 0-1 | 0.8 |

### FX Controls

| ID | Nombre | Rango | Default |
|----|--------|-------|---------|
| `reverbMix` | Reverb Mix | 0-1 | 0.0 (OFF) |
| `reverbSize` | Reverb Size | 0-1 | 0.5 |
| `delayMix` | Delay Mix | 0-1 | 0.0 (OFF) |
| `delayFeedback` | Delay Feedback | 0-0.9 | 0.4 |

**Nota:** Con Mix = 0, los FX hacen bypass completo (sin procesamiento).

---

## 10. Estado de Desarrollo

### ✅ Fase 1: Core (Completado)
- [x] Monorepo structure + CMake
- [x] Grid 32x32 con reglas B3/S23
- [x] GridAnalyzer (entropía, simetría, actividad)
- [x] GrooveClock con subdivisiones por zona
- [x] GUI básica funcional

### ✅ Fase 2: Groove (Completado)
- [x] Zone system (3 zonas con presets)
- [x] Density gating (4 modos)
- [x] Groove templates (5 presets)
- [x] Swing
- [x] Notas triggereadas por zona

### ✅ Fase 3: Harmony (Completado)
- [x] PatternAge (drift)
- [x] ModulationZones (5 triggers)
- [x] UserControl (bias, lock, override)
- [x] ModalMixer completo
- [x] Display de modo actual

### ✅ Fase 4: Synth (Completado)
- [x] VoiceManager (32 voces)
- [x] Voice con Oscillator + Filter + ADSR
- [x] Auto-release por zona (1/4, 1/8, 1/16)
- [x] Panic button (kill inmediato)
- [x] Zone presets diferentes
- [x] Master volume

### ✅ Fase 5: FX (Completado)
- [x] Reverb algorítmico con pre-delay
- [x] Delay tempo-synced con ping-pong
- [x] MasterBus (EQ + Saturación + Limiter) - disabled by default
- [x] Bypass completo cuando mix = 0
- [x] GUI con controles FX

### 🔄 Fase 6: Polish (Pendiente)
- [x] Icono personalizado
- [ ] Más presets de fábrica
- [ ] Automatización DAW completa
- [ ] Testing en VST3/AU
- [ ] MasterBus EQ reimplementación

---

## 11. Uso

1. **Abrir** la app standalone
2. **Cargar patrón**: Click en Glider, Pulsar, Gun, o R-Pent
3. **Play**: Inicia el secuenciador
4. **Dibujar**: Click/drag en el grid para añadir células
5. **Observar**: El modo cambia según la evolución del autómata
6. **Ajustar**: BPM, Swing, Tension bias, Speed
7. **FX**: Subir Reverb/Delay mix para añadir espacialidad

### Controles
- **Panic** (rojo): Silencia todo inmediatamente
- **Tension slider**: Bias hacia brillante (-1) u oscuro (+1)
- **Reverb/Delay**: Default OFF, subir para añadir efecto

---

## 12. Próximos Pasos

1. **MIDI Out**: Exportar notas a DAW
2. **Presets**: Sistema de guardado/carga de estado
3. **Más reglas**: HighLife, Day & Night, etc.
4. **Visualización**: Mostrar zonas de modulación activas
5. **VST3/AU**: Testing en DAWs reales
6. **MasterBus**: Reimplementar EQ correctamente

---

## 13. Referencias

- **Game of Life**: `/Users/carlos/Projects/EigenLab/Mathematics/Math Visual Lab/game-of-life.html`
- **ResonantGraphSynth**: `/Users/carlos/Projects/eigenlab-instruments/plugins/ResonantGraphSynth/`
- **JUCE Docs**: https://docs.juce.com/

---

*Documento de Fundación v2.1 - FX Implementados*
*Harmonic Groove Engine*
*25 Diciembre 2025*
