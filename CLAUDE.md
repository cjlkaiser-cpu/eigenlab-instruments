# EigenLab Instruments - Contexto para Claude Code

## Descripcion

Monorepo de instrumentos generativos nativos (C++/JUCE) para el ecosistema EigenLab.
Complementa los generativos web de Physics Sound Lab con plugins de baja latencia (<5ms).

**Objetivo**: Alcanzar calidad de exhibicion (MoMA/Sonar/Ars Electronica) con sintesis fisica avanzada.

## Stack Tecnologico

| Componente | Tecnologia | Version |
|------------|------------|---------|
| Lenguaje | C++17 | ISO Standard |
| Framework Audio | JUCE | 7.x (submodule) |
| Build System | CMake | 3.21+ |
| Formatos Plugin | Standalone, VST3, AU | - |
| GUI | JUCE Graphics + OpenGL | - |
| Fisica | Custom (RK4, Verlet, Bessel) | - |

## Estructura

```
eigenlab-instruments/
├── libs/JUCE/                    # Submodule
├── common/include/eigenlab/      # Headers compartidos
│   ├── Scale.h                   # Modos, intervalos, midiToFreq()
│   ├── ADSR.h                    # Envelope simple
│   └── DesignSystem.h            # Colores, fonts, helpers
├── plugins/
│   ├── ResonantGraphSynth/       # Alpha - Karplus-Strong
│   ├── HarmonicGrooveEngine/     # WIP - Automata celular
│   ├── ModalKeys/                # Alpha - Modal Synthesis (resonadores 2-pole)
│   ├── ModalPercussion/          # Pending - Sintesis modal (percusion metalica)
│   ├── GravityWell/              # In Dev - N-body orbital
│   ├── MembraneSynth/            # In Dev - Membrana Bessel
│   └── FluidHarmonicField/       # In Dev - Navier-Stokes + granular
├── resources/                    # Assets compartidos
├── tests/                        # Test suite
├── docs/                         # Documentacion
└── CMakeLists.txt
```

---

## Plugins Actuales

### 1. ResonantGraphSynth
- **Estado**: Alpha (funcional)
- **Color**: Cyan (#06b6d4)
- **Concepto**: Karplus-Strong con grafos de acoplamiento neo-Riemanniano
- **Topologias**: Chromatic, Fifths, Tonnetz, Harmonic
- **Core**: `src/core/Resonator.cpp`, `ResonatorGraph.cpp`
- **GUI**: `src/gui/GraphView.cpp` (visualizacion circular)

### 2. HarmonicGrooveEngine
- **Estado**: WIP (estructura creada)
- **Color**: Emerald (#10b981)
- **Concepto**: Automata celular 32x32 → secuenciador polirritmico con evolucion armonica
- **Zonas**: Bass (1/4), Pad (1/8), Sparkle (1/16)
- **Core**: `src/core/Grid.h`, `Zone.h`
- **Harmony**: `src/harmony/ModalMixer.h`, `PatternAge.h`

### 3. ModalKeys
- **Estado**: Alpha (funcional)
- **Color**: Violet (#8b5cf6)
- **Concepto**: Modal Synthesis con resonadores 2-pole para instrumentos de percusion tonal
- **Presets**: Marimba, Vibraphone, Rhodes, Celesta, Bells
- **Algoritmo**: `y[n] = x[n] + 2r·cos(w)·y[n-1] - r²·y[n-2]` (resonador 2-pole)
- **Inharmonicidad**: `f_n = n × f_1 × sqrt(1 + B × n²)`
- **Core**: `src/core/BandedMode.h`, `BandedString.h`, `Inharmonicity.h`
- **Namespace**: `modalkeys::`

### 4. ModalPercussion
- **Estado**: Pending
- **Color**: Amber (#f59e0b)
- **Concepto**: Sintesis modal para percusion metalica (no tonal)
- **Instrumentos**: Campanas, gongs, singing bowls, gamelan, crotalos
- **Algoritmo**: `y(t) = Sum An*sin(wn*t)*e^(-dn*t)` con 32 modos
- **Core**: `src/core/ModalBank.h`, `Mode.h`, `Exciter.h`

### 5. GravityWell
- **Estado**: In Development
- **Color**: Cyan (#06b6d4)
- **Concepto**: N-body orbital → armonia emergente (port de Cadencia Orbital)
- **Fisica**: Integracion RK4, 8-16 particulas, 3-8 atractores
- **Mapeo**: Sector angular → grado de escala, distancia → modulacion
- **Core**: `src/physics/PhysicsEngine.h`, `Particle.h`, `Attractor.h`

### 6. MembraneSynth
- **Estado**: In Development
- **Color**: Rose (#f43f5e)
- **Concepto**: Membrana circular (tambores, platillos, gongs)
- **Fisica**: Ecuacion de onda en coordenadas polares, funciones de Bessel
- **Modos**: (0,1)=1.0, (1,1)=1.594, (2,1)=2.136, (0,2)=2.296...
- **Core**: `src/core/MembraneModel.h`, `BesselModes.h`

### 7. FluidHarmonicField
- **Estado**: In Development
- **Color**: Sky (#0ea5e9)
- **Concepto**: Navier-Stokes 2D + sintesis granular
- **Mapeo**: Velocidad→pitch, vorticidad→detune, presion→amplitud, direccion→pan
- **Core**: `src/fluid/FluidSolver.h`, `GranularEngine.h`, `Grain.h`

---

## Propuesta de Instrumentos (13 Total)

### Implementados (7)

| # | Instrumento | Tier | Estado |
|---|-------------|------|--------|
| 1 | ResonantGraphSynth | - | Alpha |
| 2 | HarmonicGrooveEngine | 2 | WIP |
| 3 | ModalKeys | 4 | Alpha |
| 4 | ModalPercussion | 4 | Pending |
| 5 | GravityWell | 1 | In Dev |
| 6 | MembraneSynth | 1 | In Dev |
| 7 | FluidHarmonicField | 1 | In Dev |

### Por Implementar (6)

| # | Instrumento | Algoritmo | Tier | Complejidad |
|---|-------------|-----------|------|-------------|
| 8 | **PendulumChoir** | Modelo de Kuramoto (sincronizacion) | 2 | Media |
| 9 | **SpectralMorphingPad** | FFT + interpolacion baricentrica | 2 | Media |
| 10 | **ErosionSynth** | Erosion geologica → espectro | 3 | Media |
| 11 | **NeuralResonance** | Hebb + Karplus-Strong | 3 | Alta |
| 12 | **WaveguideWinds** | Digital Waveguide bidireccional | 4 | Alta |
| 13 | **ViolinBodyFEM** | FEM Eigenvalues (offline) | 5 | Investigacion |

### Tiers de Complejidad

- **Tier 1**: Extensiones directas (fisica conocida)
- **Tier 2**: Nuevos paradigmas (discreto, sincronizacion, espectral)
- **Tier 3**: Experimentales (erosion, redes neuronales)
- **Tier 4**: Sintesis fisica avanzada (waveguide, modal)
- **Tier 5**: Investigacion/offline (FEM, piano)

---

## Algoritmos de Sintesis

### Karplus-Strong (ResonantGraphSynth)
```
y[n] = x[n] + alpha * y[n-N]
- N = longitud del delay (pitch)
- alpha = factor de decay
- Filtro LP one-pole para damping
```

### Resonador 2-Pole (ModalKeys)
```
y[n] = x[n] + 2r*cos(w)*y[n-1] - r^2*y[n-2]
- w = 2π × freq / sampleRate (frecuencia angular)
- r = 10^(-3 / (T60 × sampleRate)) (decay mapeado a T60)
- Inharmonicidad: f_n = n × f_1 × sqrt(1 + B × n^2)
```

### Sintesis Modal (ModalPercussion)
```
y(t) = Sum_n A_n * sin(w_n*t + phi_n) * e^(-d_n*t)
- A_n = amplitud del modo n
- w_n = frecuencia angular (NO armonico)
- d_n = coeficiente de decay
```

### Membrana Circular - Bessel (MembraneSynth)
```
z_mn(r,theta,t) = J_m(k_mn*r) * cos(m*theta) * cos(w_mn*t)
- J_m = funcion de Bessel de primera especie
- k_mn = ceros de Bessel (definen frecuencias)
```

### Navier-Stokes 2D (FluidHarmonicField)
```
du/dt + (u*nabla)u = -nabla(p)/rho + nu*nabla^2(u)
- Proyeccion de presion para incompresibilidad
- Grid 256x256 @ 60fps
```

### Kuramoto (PendulumChoir) - Por implementar
```
d(theta_i)/dt = w_i + (K/N) * Sum_j sin(theta_j - theta_i)
- theta_i = fase del oscilador i
- w_i = frecuencia natural
- K = fuerza de acoplamiento
- Fenomeno: transicion de fase a sincronizacion
```

### Digital Waveguide (WaveguideWinds) - Por implementar
```
y+ = delay_right (onda viajando →)
y- = delay_left (onda viajando ←)
Reflexiones:
- Tubo cerrado: y- = +y+
- Tubo abierto: y- = -y+
```


---

## Codigo Comun (eigenlab_common)

Headers en `common/include/eigenlab/`:

| Header | Contenido |
|--------|-----------|
| `Scale.h` | `Mode` enum, `MODE_INTERVALS[]`, `midiToFreq()`, `quantizeToMode()`, `getChordNotes()` |
| `ADSR.h` | Envelope con estados Attack/Decay/Sustain/Release |
| `DesignSystem.h` | Paleta de colores (7 modos), tipografia, dimensiones, helpers de dibujo |

### Colores por Instrumento

```cpp
// DesignSystem.h
static const Colour CYAN    = Colour(0xFF06b6d4);  // ResonantGraphSynth, GravityWell
static const Colour EMERALD = Colour(0xFF10b981);  // HarmonicGrooveEngine
static const Colour VIOLET  = Colour(0xFF8b5cf6);  // ModalKeys
static const Colour AMBER   = Colour(0xFFf59e0b);  // ModalPercussion
static const Colour ROSE    = Colour(0xFFf43f5e);  // MembraneSynth
static const Colour SKY     = Colour(0xFF0ea5e9);  // FluidHarmonicField
static const Colour PURPLE  = Colour(0xFF7c3aed);  // PendulumChoir (futuro)
```

---

## Convenciones

| Aspecto | Convencion |
|---------|------------|
| Namespaces | `eigenlab::` comun, plugin-especifico (`hge::`, `membrane::`) |
| Archivos | PascalCase (`ModalMixer.h`) |
| Variables | camelCase |
| Constantes | UPPER_SNAKE_CASE |
| Parameter IDs | lowercase_snake_case (`"bpm"`, `"decay"`) |
| Idioma codigo | Ingles |
| Idioma UI | Espanol |

---

## Parametros Automatizables

Usar `juce::AudioProcessorValueTreeState` con IDs consistentes:

```cpp
parameters.createAndAddParameter(
    "decay", "Decay", "s",
    NormalisableRange<float>(0.1f, 10.0f, 0.01f),
    2.0f, nullptr, nullptr
);
```

### Parametros Comunes

| ID | Nombre | Rango | Default |
|----|--------|-------|---------|
| `attack` | Attack | 0.01-0.5s | 0.02 |
| `decay` | Decay | 0.1-10.0s | 2.0 |
| `sustain` | Sustain | 0.0-1.0 | 0.7 |
| `release` | Release | 0.1-3.0s | 0.5 |
| `mix` | Mix | 0.0-1.0 | 0.5 |
| `reverb` | Reverb | 0.0-1.0 | 0.3 |

---

## Build

```bash
# Clonar con submodules
git clone --recursive <repo>
cd eigenlab-instruments

# O si ya clonado:
git submodule update --init --recursive

# Configurar
cmake -B build -DCMAKE_BUILD_TYPE=Release

# Compilar todo
cmake --build build -j8

# Compilar un plugin especifico
cmake --build build --target ResonantGraphSynth -j8

# Ejecutar standalone
open "build/plugins/ResonantGraphSynth/ResonantGraphSynth_artefacts/Release/Standalone/Resonant Graph Synth.app"

# Limpiar
rm -rf build
```

### Artefactos

```
build/plugins/<PluginName>/<PluginName>_artefacts/Release/
├── Standalone/
├── VST3/
└── AU/
```

---

## Requisitos de Rendimiento

| Metrica | Target |
|---------|--------|
| Latencia audio | <10ms |
| CPU idle | <5% |
| CPU uso normal | <25% |
| GUI framerate | 60fps |
| Memoria | <200MB |
| Tamano plugin | <50MB |

---

## Sinergia con EigenLab Web

| Instrumento Nativo | Simulacion Web Relacionada |
|--------------------|---------------------------|
| GravityWell | `three-body.html`, `lorenz.html` |
| MembraneSynth | `ondas.html`, `interferencia.html` |
| FluidHarmonicField | `fluidos-2d.html` |
| HarmonicGrooveEngine | `game-of-life.html` |
| PendulumChoir (futuro) | `pendulo-simple.html`, `pendulo-doble.html` |

---

## Referencias

### Documentacion
- [JUCE Documentation](https://docs.juce.com/)
- [Physics Sound Lab](../EigenLab/Physics/Physics%20Sound%20Lab/generativos/)
- [Propuesta Completa](~/Desktop/PROPUESTA_INSTRUMENTOS_GENERATIVOS_CPP.md)

### Literatura
- Karplus & Strong (1983) - Digital synthesis of plucked-string
- Smith, J.O. (2010) - Physical Audio Signal Processing
- Roads, C. (2001) - Microsound (granular)
- Strogatz, S.H. (2000) - Kuramoto synchronization

### Archivos de Automatizacion
- `AUTOMATE_MODAL_PERCUSSION.md`
- `AUTOMATE_GRAVITY_WELL.md`
- `AUTOMATE_MEMBRANE_SYNTH.md`
- `AUTOMATE_FLUID_HARMONIC_FIELD.md`

---

## Comandos Utiles

```bash
# Ver estructura
tree -L 2 plugins/

# Buscar en codigo
rg "class.*Voice" plugins/

# Contar lineas
find plugins -name "*.cpp" -o -name "*.h" | xargs wc -l

# Tests
cmake --build build --target tests
ctest --test-dir build
```

---

*Actualizado: 30 Diciembre 2025*
*Propuesta base: PROPUESTA_INSTRUMENTOS_GENERATIVOS_CPP.md*
