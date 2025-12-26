#pragma once
#include <array>
#include <cmath>

namespace membrane {

// Pre-calculated zeros of Bessel functions J_m(x) = 0
// These determine the frequencies of membrane modes
namespace BesselZeros {
    // k_{mn} values: zeros of J_m for m=0,1,2,3 and n=1,2,3,4,5,6
    constexpr float J0[] = {2.4048f, 5.5201f, 8.6537f, 11.7915f, 14.9309f, 18.0711f};
    constexpr float J1[] = {3.8317f, 7.0156f, 10.1735f, 13.3237f, 16.4706f, 19.6159f};
    constexpr float J2[] = {5.1356f, 8.4172f, 11.6198f, 14.7960f, 17.9598f, 21.1170f};
    constexpr float J3[] = {6.3802f, 9.7610f, 13.0152f, 16.2235f, 19.4094f, 22.5827f};

    inline float getZero(int m, int n) {
        if (n < 0 || n >= 6) return 0.0f;
        switch (m) {
            case 0: return J0[n];
            case 1: return J1[n];
            case 2: return J2[n];
            case 3: return J3[n];
            default: return J0[n] * (1.0f + static_cast<float>(m) * 0.3f);  // Approximate for higher m
        }
    }
}

// Mode amplitude based on strike position (Bessel function value)
inline float besselJ0(float x) {
    if (std::abs(x) < 1e-6f) return 1.0f;
    // Approximation for J0
    float ax = std::abs(x);
    if (ax < 3.0f) {
        float x2 = x * x;
        return 1.0f - x2/4.0f + x2*x2/64.0f - x2*x2*x2/2304.0f;
    } else {
        return std::sqrt(2.0f / (3.14159f * ax)) * std::cos(ax - 0.25f * 3.14159f);
    }
}

inline float besselJ1(float x) {
    if (std::abs(x) < 1e-6f) return 0.0f;
    float ax = std::abs(x);
    if (ax < 3.0f) {
        float x2 = x * x;
        return x * (0.5f - x2/16.0f + x2*x2/384.0f);
    } else {
        return std::sqrt(2.0f / (3.14159f * ax)) * std::cos(ax - 0.75f * 3.14159f);
    }
}

} // namespace membrane
