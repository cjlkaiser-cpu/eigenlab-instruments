# EigenLab Instruments - Contexto para Claude Code

## Descripción

Monorepo de instrumentos generativos nativos (C++/JUCE) para el ecosistema EigenLab.
Complementa los generativos web de Physics Sound Lab con plugins de baja latencia.

## Stack Tecnológico

- **C++17** - Estándar moderno
- **JUCE 7.x** - Framework de audio (submodule en `libs/JUCE`)
- **CMake 3.21+** - Build system
- **Formatos**: Standalone, VST3, AU

## Estructura

```
eigenlab-instruments/
├── libs/JUCE/           # Submodule
├── common/include/      # Headers compartidos
├── plugins/
│   ├── ResonantGraphSynth/
│   └── HarmonicGrooveEngine/
├── CMakeLists.txt
└── README.md
```

## Plugins

### ResonantGraphSynth
- **Estado**: Alpha (funcional)
- **Concepto**: Karplus-Strong con grafos de acoplamiento neo-Riemanniano
- **Core**: `src/core/Resonator.cpp`, `ResonatorGraph.cpp`
- **GUI**: `src/gui/GraphView.cpp`

### HarmonicGrooveEngine
- **Estado**: WIP (estructura creada, implementación pendiente)
- **Concepto**: Autómata celular → secuenciador polirítmico con evolución armónica
- **Core**: `src/core/Grid.h`, `Zone.h`
- **Groove**: `src/groove/GrooveClock.h`
- **Harmony**: `src/harmony/ModalMixer.h`, `PatternAge.h`, `ModulationZones.h`

### ModalPercussion
- **Estado**: Pending (ver AUTOMATE_MODAL_PERCUSSION.md)
- **Concepto**: Síntesis modal para percusión metálica (campanas, gongs, marimbas)
- **Core**: `src/core/ModalBank.h`, `Mode.h`, `Exciter.h`
- **Algoritmo**: y(t) = Σ Aₙ·sin(ωₙt)·e^(-dₙt) con 32 modos
- **Color**: Amber (#f59e0b)

## Build

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j8
```

## Código Común (eigenlab_common)

Headers en `common/include/eigenlab/`:

| Header | Contenido |
|--------|-----------|
| `Scale.h` | Modos, intervalos, midiToFreq() |
| `ADSR.h` | Envelope simple |
| `DesignSystem.h` | Colores, fonts, helpers de dibujo |

## Convenciones

- **Namespaces**: `eigenlab::` para común, `hge::` para HarmonicGrooveEngine
- **Archivos**: PascalCase (ej: `ModalMixer.h`)
- **Variables**: camelCase
- **Constantes**: UPPER_SNAKE_CASE
- **Idioma código**: Inglés
- **Idioma UI**: Español

## Parámetros Automatizables

Usar `juce::AudioProcessorValueTreeState` con IDs consistentes:

```cpp
// Ejemplo
parameters.createAndAddParameter("bpm", "BPM", "", {60, 200}, 120, ...);
```

## Referencias

- [JUCE Documentation](https://docs.juce.com/)
- [Physics Sound Lab Generativos](../EigenLab/Physics/Physics%20Sound%20Lab/generativos/)
- [Foundation Doc](~/Desktop/HARMONIC_GROOVE_ENGINE_FOUNDATION.md)

## Comandos Útiles

```bash
# Compilar solo un plugin
cmake --build build --target ResonantGraphSynth -j8

# Ejecutar standalone
open "build/plugins/ResonantGraphSynth/ResonantGraphSynth_artefacts/Release/Standalone/Resonant Graph Synth.app"

# Limpiar
rm -rf build
```
