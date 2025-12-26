#pragma once

#include <string>
#include <array>

namespace modperc {

/**
 * Material presets for modal percussion
 */
struct MaterialPreset {
    std::string name;
    int materialIndex;
    float defaultDecay;
    float defaultBrightness;
    float defaultInharmonicity;
    float defaultCoupling;
};

constexpr int NUM_MATERIALS = 4;

inline const std::array<std::string, NUM_MATERIALS> MaterialNames = {
    "Bell",
    "Gong",
    "Bar",
    "Cymbal"
};

inline std::string getMaterialName(int index) {
    if (index >= 0 && index < NUM_MATERIALS) {
        return MaterialNames[static_cast<size_t>(index)];
    }
    return "Unknown";
}

} // namespace modperc
