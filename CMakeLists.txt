cmake_minimum_required(VERSION 3.21)

project(EigenLabInstruments VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ─────────────────────────────────────────────────────────────
# JUCE (shared across all plugins)
# ─────────────────────────────────────────────────────────────
add_subdirectory(libs/JUCE)

# ─────────────────────────────────────────────────────────────
# Common library (shared code)
# ─────────────────────────────────────────────────────────────
add_library(eigenlab_common INTERFACE)
target_include_directories(eigenlab_common INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/common/include)

# ─────────────────────────────────────────────────────────────
# Plugins
# ─────────────────────────────────────────────────────────────

# ResonantGraphSynth - Karplus-Strong with coupled resonator graph
add_subdirectory(plugins/ResonantGraphSynth)

# HarmonicGrooveEngine - Cellular automata polyrhythmic sequencer
add_subdirectory(plugins/HarmonicGrooveEngine)

# ModalPercussion - Modal synthesis for metallic percussion
add_subdirectory(plugins/ModalPercussion)

# GravityWell - Orbital particle synth with Karplus-Strong
add_subdirectory(plugins/GravityWell)

# MembraneSynth - Bessel membrane physics synthesis
add_subdirectory(plugins/MembraneSynth)

# FluidHarmonicField - Navier-Stokes fluid simulation with granular synthesis
add_subdirectory(plugins/FluidHarmonicField)

# ModalKeys - Modal synthesis for struck/plucked instruments
add_subdirectory(plugins/ModalKeys)

# ─────────────────────────────────────────────────────────────
# Future plugins (uncomment when ready)
# ─────────────────────────────────────────────────────────────
# add_subdirectory(plugins/PendulumChoir)
