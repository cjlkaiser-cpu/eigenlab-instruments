#pragma once

#include <cmath>
#include <random>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace modperc {

/**
 * Excitation generator for modal synthesis
 * Creates the initial impulse that excites the modes
 */
class Exciter {
public:
    enum class Type {
        Mallet,     // Soft impact (marimba mallet)
        Hammer,     // Hard impact (metal hammer)
        Bow,        // Friction (bow)
        Noise       // Noise burst (brushes)
    };

    Exciter() : gen(std::random_device{}()) {}

    void setType(Type t) { type = t; }
    void setHardness(float h) { hardness = std::clamp(h, 0.0f, 1.0f); }

    // Generate excitation burst
    float generate(float velocity, float sampleRate) {
        float output = 0.0f;

        switch (type) {
            case Type::Mallet: {
                // Half-sine (soft)
                float duration = 0.005f * (1.0f - hardness * 0.8f);
                float phase = static_cast<float>(sampleCount) / (sampleRate * duration);
                if (phase < 1.0f) {
                    output = velocity * std::sin(static_cast<float>(M_PI) * phase);
                }
                break;
            }
            case Type::Hammer: {
                // Fast exponential (hard)
                float decay = 1000.0f + hardness * 4000.0f;
                output = velocity * std::exp(-decay * static_cast<float>(sampleCount) / sampleRate);
                if (output < 0.001f) output = 0.0f;
                break;
            }
            case Type::Bow: {
                // Filtered sustained noise
                std::uniform_real_distribution<float> dist(-1.0f, 1.0f);
                output = velocity * dist(gen) * 0.3f;
                break;
            }
            case Type::Noise: {
                // Noise burst
                if (sampleCount < static_cast<int>(sampleRate * 0.02f)) {
                    std::uniform_real_distribution<float> dist(-1.0f, 1.0f);
                    output = velocity * dist(gen);
                }
                break;
            }
        }

        sampleCount++;
        return output;
    }

    void trigger() {
        sampleCount = 0;
    }

    void reset() {
        sampleCount = 0;
    }

    bool isActive() const {
        return sampleCount < 5000;  // Max ~100ms at 48kHz
    }

private:
    Type type = Type::Mallet;
    float hardness = 0.5f;
    int sampleCount = 0;
    std::mt19937 gen;
};

} // namespace modperc
