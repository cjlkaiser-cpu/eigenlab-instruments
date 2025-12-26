#pragma once
#include "MembraneMode.h"
#include "BesselModes.h"
#include <array>
#include <cmath>

namespace membrane {

constexpr int NUM_M_MODES = 4;  // Azimuthal modes (0-3)
constexpr int NUM_N_MODES = 6;  // Radial modes per azimuthal
constexpr int TOTAL_MODES = NUM_M_MODES * NUM_N_MODES;  // 24 modes

class MembraneModel {
public:
    MembraneModel();

    void setFundamental(float freq);
    void setTension(float t);
    void setRadius(float r);
    void setDamping(float d);
    void setStiffness(float s);
    void setMaterial(int m);

    void setStrikePosition(float x, float y);  // -1 to 1 normalized
    void excite(float velocity);

    float processSample(float sampleRate);
    void reset();

    // For visualization
    const std::array<MembraneMode, TOTAL_MODES>& getModes() const { return modes; }
    float getStrikeR() const { return strikeR; }
    float getStrikeTheta() const { return strikeTheta; }

private:
    std::array<MembraneMode, TOTAL_MODES> modes;

    float fundamental = 110.0f;
    float tension = 1.0f;
    float radius = 0.5f;
    float dampingAmount = 0.3f;
    float stiffness = 0.1f;
    int material = 0;

    float strikeR = 0.0f;      // Strike radial position (0-1)
    float strikeTheta = 0.0f;  // Strike angular position

    void recalculateModes();
    float calculateModeAmplitude(int m, int n, float r, float theta);
};

} // namespace membrane
