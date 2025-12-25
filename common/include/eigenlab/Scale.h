#pragma once

#include <array>
#include <string>
#include <cmath>

namespace eigenlab {

/**
 * Musical modes ordered by "brightness" (tension scale)
 * 0.0 = Lydian (brightest)
 * 1.0 = Locrian (darkest)
 */
enum class Mode {
    Lydian = 0,     // 0.00 - 0.14
    Ionian,         // 0.14 - 0.28 (Major)
    Mixolydian,     // 0.28 - 0.42
    Dorian,         // 0.42 - 0.57 (neutral)
    Aeolian,        // 0.57 - 0.71 (Natural Minor)
    Phrygian,       // 0.71 - 0.85
    Locrian         // 0.85 - 1.00
};

/**
 * Scale intervals for each mode (semitones from root)
 */
constexpr std::array<std::array<int, 7>, 7> MODE_INTERVALS = {{
    {0, 2, 4, 6, 7, 9, 11},  // Lydian
    {0, 2, 4, 5, 7, 9, 11},  // Ionian (Major)
    {0, 2, 4, 5, 7, 9, 10},  // Mixolydian
    {0, 2, 3, 5, 7, 9, 10},  // Dorian
    {0, 2, 3, 5, 7, 8, 10},  // Aeolian (Minor)
    {0, 1, 3, 5, 7, 8, 10},  // Phrygian
    {0, 1, 3, 5, 6, 8, 10}   // Locrian
}};

/**
 * Mode names for display
 */
inline const char* getModeName(Mode mode) {
    static const char* names[] = {
        "Lydian", "Ionian", "Mixolydian", "Dorian",
        "Aeolian", "Phrygian", "Locrian"
    };
    return names[static_cast<int>(mode)];
}

/**
 * Get mode from tension value (0.0 - 1.0)
 */
inline Mode getModeFromTension(float tension) {
    int index = static_cast<int>(std::clamp(tension, 0.0f, 0.999f) * 7.0f);
    return static_cast<Mode>(index);
}

/**
 * Get intervals for a specific mode
 */
inline const std::array<int, 7>& getModeIntervals(Mode mode) {
    return MODE_INTERVALS[static_cast<int>(mode)];
}

/**
 * Convert MIDI note to frequency (A4 = 440Hz)
 */
inline float midiToFreq(int midiNote, float a4Freq = 440.0f) {
    return a4Freq * std::pow(2.0f, (midiNote - 69) / 12.0f);
}

/**
 * Quantize a pitch class (0-11) to the given mode
 */
inline int quantizeToMode(int pitchClass, Mode mode) {
    const auto& intervals = MODE_INTERVALS[static_cast<int>(mode)];

    // Find closest scale degree
    int minDist = 12;
    int closest = 0;

    for (int interval : intervals) {
        int dist = std::abs(pitchClass - interval);
        if (dist > 6) dist = 12 - dist;  // Wrap around
        if (dist < minDist) {
            minDist = dist;
            closest = interval;
        }
    }

    return closest;
}

/**
 * Get MIDI notes for a chord in the given mode
 * Returns root, third, fifth, seventh
 */
inline std::array<int, 4> getChordNotes(int rootMidi, Mode mode, int degree = 0) {
    const auto& intervals = MODE_INTERVALS[static_cast<int>(mode)];

    // Chord tones: 1, 3, 5, 7 of the scale starting from degree
    int root = rootMidi + intervals[degree % 7];
    int third = rootMidi + intervals[(degree + 2) % 7] + (degree + 2 >= 7 ? 12 : 0);
    int fifth = rootMidi + intervals[(degree + 4) % 7] + (degree + 4 >= 7 ? 12 : 0);
    int seventh = rootMidi + intervals[(degree + 6) % 7] + (degree + 6 >= 7 ? 12 : 0);

    return {root, third, fifth, seventh};
}

} // namespace eigenlab
