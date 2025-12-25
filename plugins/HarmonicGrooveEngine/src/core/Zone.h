#pragma once

#include <string>
#include <array>

namespace hge {

/**
 * Rhythm zone types
 */
enum class ZoneType {
    Bassement,  // Rows 0-7:   1/4 notes, low register
    Pad,        // Rows 8-23:  1/8 notes, mid register
    Sparkle     // Rows 24-31: 1/16 notes, high register
};

/**
 * Synth preset per zone
 */
struct ZoneSynthPreset {
    enum class WaveType { Sine, Triangle, Saw, Square };

    WaveType wave = WaveType::Saw;
    float detune = 0.0f;          // cents
    int unisonVoices = 1;

    float filterCutoff = 2000.0f;
    float filterResonance = 0.3f;
    float filterEnvAmount = 0.5f;

    float attack = 0.01f;
    float decay = 0.1f;
    float sustain = 0.7f;
    float release = 0.3f;

    float reverbSend = 0.3f;
    float delaySend = 0.2f;

    static ZoneSynthPreset Bass() {
        return {
            .wave = WaveType::Saw,
            .detune = 0.0f,
            .unisonVoices = 1,
            .filterCutoff = 400.0f,
            .filterResonance = 0.3f,
            .filterEnvAmount = 0.5f,
            .attack = 0.01f,
            .decay = 0.2f,
            .sustain = 0.6f,
            .release = 0.3f,
            .reverbSend = 0.1f,
            .delaySend = 0.0f
        };
    }

    static ZoneSynthPreset Pad() {
        return {
            .wave = WaveType::Saw,
            .detune = 15.0f,
            .unisonVoices = 4,
            .filterCutoff = 2000.0f,
            .filterResonance = 0.2f,
            .filterEnvAmount = 0.3f,
            .attack = 0.3f,
            .decay = 0.5f,
            .sustain = 0.8f,
            .release = 1.0f,
            .reverbSend = 0.5f,
            .delaySend = 0.3f
        };
    }

    static ZoneSynthPreset Sparkle() {
        return {
            .wave = WaveType::Triangle,
            .detune = 5.0f,
            .unisonVoices = 2,
            .filterCutoff = 8000.0f,
            .filterResonance = 0.4f,
            .filterEnvAmount = 0.8f,
            .attack = 0.005f,
            .decay = 0.1f,
            .sustain = 0.3f,
            .release = 0.5f,
            .reverbSend = 0.4f,
            .delaySend = 0.5f
        };
    }
};

/**
 * Rhythm zone configuration
 */
struct Zone {
    ZoneType type;
    std::string name;

    int startRow;
    int endRow;

    int subdivision;        // 4 = quarter, 8 = eighth, 16 = sixteenth
    int baseOctave;         // MIDI octave (1, 3, 5)
    int octaveRange;        // How many octaves to span

    float probability;      // 0-1: chance of firing
    int maxSimultaneous;    // Max notes at once

    ZoneSynthPreset synth;

    // Factory methods for default zones
    static Zone Bassement() {
        return {
            .type = ZoneType::Bassement,
            .name = "Bass",
            .startRow = 0,
            .endRow = 7,
            .subdivision = 4,
            .baseOctave = 1,
            .octaveRange = 2,
            .probability = 1.0f,
            .maxSimultaneous = 4,
            .synth = ZoneSynthPreset::Bass()
        };
    }

    static Zone Pad() {
        return {
            .type = ZoneType::Pad,
            .name = "Pad",
            .startRow = 8,
            .endRow = 23,
            .subdivision = 8,
            .baseOctave = 3,
            .octaveRange = 2,
            .probability = 0.9f,
            .maxSimultaneous = 8,
            .synth = ZoneSynthPreset::Pad()
        };
    }

    static Zone Sparkle() {
        return {
            .type = ZoneType::Sparkle,
            .name = "Sparkle",
            .startRow = 24,
            .endRow = 31,
            .subdivision = 16,
            .baseOctave = 5,
            .octaveRange = 2,
            .probability = 0.8f,
            .maxSimultaneous = 6,
            .synth = ZoneSynthPreset::Sparkle()
        };
    }

    bool containsRow(int row) const {
        return row >= startRow && row <= endRow;
    }

    int getRowCount() const {
        return endRow - startRow + 1;
    }
};

/**
 * Groove template presets
 */
enum class GrooveTemplate {
    Straight,     // 1/4, 1/8, 1/16 - House/Techno
    Shuffle,      // 1/4, 1/8T, 1/16T - Swing/Jazz
    Halftime,     // 1/2, 1/4, 1/8 - Downtempo
    Breakbeat,    // Syncopated - DnB/Breaks
    Polymetric    // 5/4, 7/8, 1/16 - Experimental
};

inline std::array<Zone, 3> getZonesForTemplate(GrooveTemplate tmpl) {
    auto zones = std::array{Zone::Bassement(), Zone::Pad(), Zone::Sparkle()};

    switch (tmpl) {
        case GrooveTemplate::Straight:
            zones[0].subdivision = 4;
            zones[1].subdivision = 8;
            zones[2].subdivision = 16;
            break;

        case GrooveTemplate::Shuffle:
            zones[0].subdivision = 4;
            zones[1].subdivision = 12;  // Triplet eighths
            zones[2].subdivision = 24;  // Triplet sixteenths
            break;

        case GrooveTemplate::Halftime:
            zones[0].subdivision = 2;
            zones[1].subdivision = 4;
            zones[2].subdivision = 8;
            break;

        case GrooveTemplate::Breakbeat:
            zones[0].subdivision = 4;
            zones[1].subdivision = 8;
            zones[2].subdivision = 16;
            // Syncopation handled by probability
            zones[0].probability = 0.7f;
            zones[1].probability = 0.6f;
            break;

        case GrooveTemplate::Polymetric:
            zones[0].subdivision = 5;
            zones[1].subdivision = 7;
            zones[2].subdivision = 16;
            break;
    }

    return zones;
}

} // namespace hge
