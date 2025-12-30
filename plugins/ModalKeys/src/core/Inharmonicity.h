#pragma once
#include <cmath>
#include <algorithm>

namespace modalkeys {

namespace inharmonicity {

    // Coeficientes B tipicos de piano (interpolacion logaritmica por registro)
    // A0 (MIDI 21) -> A6 (MIDI 93)
    constexpr float B_LOW  = 0.0004f;    // Graves (A0)
    constexpr float B_MID  = 0.00005f;   // Medios (A3)
    constexpr float B_HIGH = 0.000005f;  // Agudos (A6)

    // Calcula B para cualquier nota MIDI (21-108 para piano 88 teclas)
    inline float getBforNote(int midiNote) {
        // Normalizar al rango del piano
        float noteNorm = static_cast<float>(midiNote - 21) / (93.0f - 21.0f);
        noteNorm = std::clamp(noteNorm, 0.0f, 1.0f);

        // Interpolacion logaritmica (B decrece exponencialmente con el pitch)
        float logB_low = std::log(B_LOW);
        float logB_high = std::log(B_HIGH);
        float logB = logB_low + noteNorm * (logB_high - logB_low);

        return std::exp(logB);
    }

    // Calcula la frecuencia del parcial n con inharmonicidad
    // f_n = n * f_1 * sqrt(1 + B * n^2)
    inline float getPartialFrequency(float fundamental, int n, float B) {
        float nFloat = static_cast<float>(n);
        return nFloat * fundamental * std::sqrt(1.0f + B * nFloat * nFloat);
    }

    // Calcula el ratio de frecuencia del parcial n respecto al fundamental
    inline float getPartialRatio(int n, float B) {
        float nFloat = static_cast<float>(n);
        return nFloat * std::sqrt(1.0f + B * nFloat * nFloat);
    }

} // namespace inharmonicity

} // namespace modalkeys
