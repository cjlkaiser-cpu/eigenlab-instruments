#pragma once

#include <cmath>
#include <algorithm>

namespace eigenlab {

/**
 * Simple ADSR envelope generator
 */
class ADSR {
public:
    enum class State { Idle, Attack, Decay, Sustain, Release };

    void setParameters(float attackSec, float decaySec, float sustainLevel, float releaseSec) {
        attack = attackSec;
        decay = decaySec;
        sustain = std::clamp(sustainLevel, 0.0f, 1.0f);
        release = releaseSec;
    }

    void setSampleRate(float sr) {
        sampleRate = sr;
    }

    void noteOn() {
        state = State::Attack;
        currentLevel = 0.0f;
    }

    void noteOff() {
        if (state != State::Idle) {
            state = State::Release;
            releaseStart = currentLevel;
        }
    }

    float process() {
        switch (state) {
            case State::Idle:
                currentLevel = 0.0f;
                break;

            case State::Attack:
                if (attack > 0.0f) {
                    currentLevel += 1.0f / (attack * sampleRate);
                    if (currentLevel >= 1.0f) {
                        currentLevel = 1.0f;
                        state = State::Decay;
                    }
                } else {
                    currentLevel = 1.0f;
                    state = State::Decay;
                }
                break;

            case State::Decay:
                if (decay > 0.0f) {
                    currentLevel -= (1.0f - sustain) / (decay * sampleRate);
                    if (currentLevel <= sustain) {
                        currentLevel = sustain;
                        state = State::Sustain;
                    }
                } else {
                    currentLevel = sustain;
                    state = State::Sustain;
                }
                break;

            case State::Sustain:
                currentLevel = sustain;
                break;

            case State::Release:
                if (release > 0.0f) {
                    currentLevel -= releaseStart / (release * sampleRate);
                    if (currentLevel <= 0.0f) {
                        currentLevel = 0.0f;
                        state = State::Idle;
                    }
                } else {
                    currentLevel = 0.0f;
                    state = State::Idle;
                }
                break;
        }

        return currentLevel;
    }

    bool isActive() const { return state != State::Idle; }
    State getState() const { return state; }
    float getLevel() const { return currentLevel; }

private:
    float sampleRate = 44100.0f;

    float attack = 0.01f;
    float decay = 0.1f;
    float sustain = 0.7f;
    float release = 0.3f;

    State state = State::Idle;
    float currentLevel = 0.0f;
    float releaseStart = 0.0f;
};

} // namespace eigenlab
