#pragma once
#include "../physics/MembraneModel.h"

namespace membrane {

class MembraneVoice {
public:
    void noteOn(int midiNote, float velocity, float sampleRate);
    void noteOff();
    void kill();

    float processSample(float sampleRate);

    bool isActive() const { return active; }
    bool isReleasing() const { return releasing; }
    int getMidiNote() const { return currentNote; }

    void setTension(float t) { model.setTension(t); }
    void setRadius(float r) { model.setRadius(r); }
    void setDamping(float d) { model.setDamping(d); }
    void setStrikePosition(float x, float y) { model.setStrikePosition(x, y); }
    void setStiffness(float s) { model.setStiffness(s); }
    void setMaterial(int m) { model.setMaterial(m); }

    MembraneModel& getModel() { return model; }
    const MembraneModel& getModel() const { return model; }

private:
    MembraneModel model;
    bool active = false;
    bool releasing = false;
    int currentNote = -1;

    float midiToFreq(int note) const {
        return 440.0f * std::pow(2.0f, (note - 69) / 12.0f);
    }
};

} // namespace membrane
