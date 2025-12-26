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
