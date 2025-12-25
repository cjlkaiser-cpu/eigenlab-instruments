# EigenLab Instruments

Monorepo de instrumentos generativos C++/JUCE para el ecosistema EigenLab.

## Plugins

| Plugin | Descripción | Estado |
|--------|-------------|--------|
| **ResonantGraphSynth** | Karplus-Strong con grafos de resonadores acoplados | Alpha |
| **HarmonicGrooveEngine** | Autómata celular → secuenciador polirítmico | WIP |

## Requisitos

- CMake 3.21+
- C++17 compiler (Clang, GCC, MSVC)
- JUCE 7.x (incluido como submodule)

### macOS
```bash
xcode-select --install
```

### Linux
```bash
sudo apt install build-essential libfreetype6-dev libx11-dev \
  libxrandr-dev libxcursor-dev libxinerama-dev libasound2-dev
```

## Build

```bash
# Clonar con submodules
git clone --recursive https://github.com/eigenlab/eigenlab-instruments.git
cd eigenlab-instruments

# O si ya clonaste:
git submodule update --init --recursive

# Configurar
cmake -B build -DCMAKE_BUILD_TYPE=Release

# Compilar todos los plugins
cmake --build build -j8

# Solo un plugin
cmake --build build --target ResonantGraphSynth -j8
cmake --build build --target HarmonicGrooveEngine -j8
```

## Artefactos

Después de compilar:

```
build/
├── plugins/
│   ├── ResonantGraphSynth/
│   │   └── ResonantGraphSynth_artefacts/
│   │       └── Release/
│   │           ├── Standalone/
│   │           ├── VST3/
│   │           └── AU/
│   └── HarmonicGrooveEngine/
│       └── ...
```

## Estructura

```
eigenlab-instruments/
├── libs/
│   └── JUCE/                    # Framework de audio (submodule)
│
├── common/
│   └── include/eigenlab/        # Headers compartidos
│       ├── Scale.h              # Escalas y modos
│       ├── ADSR.h               # Envelope
│       └── DesignSystem.h       # Colores y UI
│
├── plugins/
│   ├── ResonantGraphSynth/      # Plugin 1
│   │   ├── src/
│   │   │   ├── core/            # Resonator, Graph
│   │   │   └── gui/             # GraphView
│   │   ├── resources/
│   │   └── CMakeLists.txt
│   │
│   └── HarmonicGrooveEngine/    # Plugin 2
│       ├── src/
│       │   ├── core/            # Grid, Zone
│       │   ├── groove/          # Clock, DensityGate
│       │   ├── harmony/         # ModalMixer, PatternAge
│       │   ├── synth/           # VoiceManager
│       │   ├── fx/              # Reverb, Delay
│       │   └── gui/             # GridView, Controls
│       ├── resources/
│       └── CMakeLists.txt
│
├── docs/
├── tests/
├── CMakeLists.txt               # Build principal
└── README.md
```

## Plugins

### ResonantGraphSynth

Sintetizador de modelado físico con 12 resonadores Karplus-Strong acoplados en un grafo configurable.

**Características:**
- Algoritmo Karplus-Strong con damping e inharmonicity
- 4 topologías: Chromatic, Fifths, Tonnetz, Harmonic
- Visualización del grafo en tiempo real
- MIDI input polifónico

**Parámetros:**
- `damping` (0.9-0.9999): Duración del sonido
- `brightness` (0-1): Contenido armónico
- `coupling` (0-1): Resonancia simpática
- `topology`: Tipo de conexión entre nodos

### HarmonicGrooveEngine

Secuenciador generativo basado en autómatas celulares con groove polirítmico y evolución armónica.

**Características:**
- Grid 32×32 con reglas configurables (Conway, HighLife, etc.)
- 3 zonas rítmicas: Bass (1/4), Pad (1/8), Sparkle (1/16)
- Evolución armónica basada en:
  - Edad del patrón (drift)
  - Zonas de modulación espacial
  - Control del usuario
- MIDI output

**Parámetros:**
- Automata: rule, wrap, speed
- Groove: BPM, swing, template
- Harmony: root, tension bias, lock
- Synth: wave, ADSR, filter (por zona)

## Desarrollo

### Agregar un nuevo plugin

1. Crear directorio en `plugins/NuevoPlugin/`
2. Crear `CMakeLists.txt` siguiendo el template existente
3. Agregar `add_subdirectory(plugins/NuevoPlugin)` en CMakeLists.txt raíz
4. Usar `eigenlab_common` para código compartido

### Código común

Para agregar funcionalidad compartida:

1. Crear header en `common/include/eigenlab/`
2. El target `eigenlab_common` es INTERFACE, solo headers

### Testing

```bash
cmake --build build --target tests
ctest --test-dir build
```

## Licencia

MIT License - Ver LICENSE

## Relacionado

- [EigenLab](https://github.com/eigenlab/EigenLab) - Laboratorios virtuales web
- [Physics Sound Lab](../EigenLab/Physics/Physics%20Sound%20Lab/) - Generativos web
