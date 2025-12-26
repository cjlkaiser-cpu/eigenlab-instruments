#pragma once
#include <cmath>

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
