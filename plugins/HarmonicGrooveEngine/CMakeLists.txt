# ─────────────────────────────────────────────────────────────
# HarmonicGrooveEngine
# Cellular automata polyrhythmic sequencer with modal evolution
# ─────────────────────────────────────────────────────────────

juce_add_plugin(HarmonicGrooveEngine
    COMPANY_NAME "EigenLab"
    BUNDLE_ID "com.eigenlab.harmonicgrooveengine"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT TRUE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE Eglb
    PLUGIN_CODE Hgre
    FORMATS Standalone VST3 AU
    PRODUCT_NAME "Harmonic Groove Engine"
    ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/resources/icons/icon_512.png"
    ICON_SMALL "${CMAKE_CURRENT_SOURCE_DIR}/resources/icons/icon_128.png"
)

# Source files
target_sources(HarmonicGrooveEngine
    PRIVATE
        # Main plugin
        src/PluginProcessor.cpp
        src/PluginEditor.cpp

        # Core (automata)
        src/core/Grid.cpp
        src/core/GridAnalyzer.cpp
        src/core/Zone.cpp

        # Groove (timing)
        src/groove/GrooveClock.cpp
        src/groove/DensityGate.cpp

        # Harmony (modal evolution)
        src/harmony/ModalMixer.cpp
        src/harmony/PatternAge.cpp
        src/harmony/ModulationZones.cpp

        # Synth
        src/synth/VoiceManager.cpp
        src/synth/Voice.cpp

        # FX
        src/fx/Reverb.cpp
        src/fx/Delay.cpp
        src/fx/MasterBus.cpp

        # GUI
        src/gui/GridView.cpp
        src/gui/HarmonicDisplay.cpp
        src/gui/ControlPanel.cpp
)

# Header search paths
target_include_directories(HarmonicGrooveEngine
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Link common library and JUCE modules
target_link_libraries(HarmonicGrooveEngine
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

# Compile definitions
target_compile_definitions(HarmonicGrooveEngine
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_DISPLAY_SPLASH_SCREEN=0
)
