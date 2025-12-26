#pragma once
#include "ScaleManager.h"

namespace gravwell {

class HarmonyMapper {
public:
    void setScale(ScaleManager::Scale s) { scale = s; }
    void setRootNote(int note) { rootNote = note; }
    void setOctave(int oct) { octave = oct; }

    float getFrequencyForAttractor(int attractorIndex) const {
        int midiNote = ScaleManager::getMidiNote(attractorIndex, rootNote, octave, scale);
        return ScaleManager::midiToFreq(midiNote);
    }

    int getMidiNoteForAttractor(int attractorIndex) const {
        return ScaleManager::getMidiNote(attractorIndex, rootNote, octave, scale);
    }

private:
    ScaleManager::Scale scale = ScaleManager::Major;
    int rootNote = 0;  // C
    int octave = 4;
};

} // namespace gravwell
