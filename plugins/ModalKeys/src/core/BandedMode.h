#pragma once
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace modalkeys {

/**
 * 2-Pole Resonator for Modal Synthesis
 *
 * Formula: y[n] = x[n] + 2r*cos(w)*y[n-1] - r^2*y[n-2]
 *
 * Where:
 * - w = 2*pi*freq/sampleRate (angular frequency)
 * - r = 10^(-3 / (T60 * sampleRate)) (decay mapped to T60)
 */
struct BandedMode
{
    float a1 = 0.0f, a2 = 0.0f;   // feedback coeffs
    float gain = 1.0f;            // mode amplitude scaling
    float y1 = 0.0f, y2 = 0.0f;   // state

    void setResonator(float freq, float T60, double sampleRate)
    {
        const float w = static_cast<float>(2.0 * M_PI * freq / sampleRate);
        const float r = std::pow(10.0f, -3.0f / (T60 * static_cast<float>(sampleRate)));

        // y[n] = x[n] + 2r*cos(w)*y[n-1] - r^2*y[n-2]
        a1 = 2.0f * r * std::cos(w);
        a2 = -(r * r);
    }

    inline float process(float x)
    {
        const float y = x + a1 * y1 + a2 * y2;
        y2 = y1;
        y1 = y;
        return y * gain;
    }

    void reset()
    {
        y1 = y2 = 0.0f;
    }

    float getEnergy() const
    {
        return std::abs(y1);
    }
};

} // namespace modalkeys
