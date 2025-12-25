#pragma once

#include <functional>
#include <array>
#include "core/Zone.h"

namespace hge {

/**
 * GrooveClock - Manages timing for the polyrhythmic sequencer
 *
 * Generates clock pulses at different subdivisions for each zone:
 * - Bassement: 1/4 notes (quarter)
 * - Pad: 1/8 notes (eighth)
 * - Sparkle: 1/16 notes (sixteenth)
 */
class GrooveClock {
public:
    GrooveClock() = default;

    /**
     * Set BPM
     */
    void setBPM(float bpm) {
        this->bpm = std::clamp(bpm, 20.0f, 300.0f);
        updateSamplesPerBeat();
    }

    float getBPM() const { return bpm; }

    /**
     * Set sample rate
     */
    void setSampleRate(float sr) {
        sampleRate = sr;
        updateSamplesPerBeat();
    }

    /**
     * Set swing amount (0-1)
     * Affects off-beat timing
     */
    void setSwing(float s) {
        swing = std::clamp(s, 0.0f, 0.7f);
    }

    float getSwing() const { return swing; }

    /**
     * Set groove template
     */
    void setTemplate(GrooveTemplate tmpl) {
        currentTemplate = tmpl;
        zones = getZonesForTemplate(tmpl);
    }

    /**
     * Process one sample
     * Calls callbacks when zone pulses occur
     */
    void process() {
        samplePosition++;

        // Calculate beat position
        float beatPosition = samplePosition / samplesPerBeat;
        float beatInBar = std::fmod(beatPosition, 4.0f);  // Assuming 4/4

        // Check each zone for pulse
        for (int i = 0; i < 3; i++) {
            const auto& zone = zones[i];
            float subdiv = zone.subdivision;

            // Calculate pulse position within beat
            float pulsesPerBeat = subdiv / 4.0f;
            float pulsePosition = std::fmod(beatPosition * pulsesPerBeat, 1.0f);

            // Apply swing to off-beats
            float threshold = 0.001f;  // Tolerance for pulse detection
            bool isOffBeat = (static_cast<int>(beatPosition * pulsesPerBeat) % 2) == 1;

            if (isOffBeat && swing > 0) {
                // Delay off-beats by swing amount
                float swingDelay = swing * 0.5f;
                pulsePosition = std::fmod(pulsePosition + swingDelay, 1.0f);
            }

            // Check if we crossed a pulse boundary
            float prevPulse = lastPulsePosition[i];
            if (pulsePosition < prevPulse || (pulsePosition < threshold && prevPulse > 0.5f)) {
                // Pulse occurred
                if (onZonePulse) {
                    onZonePulse(static_cast<ZoneType>(i), beatPosition);
                }
            }

            lastPulsePosition[i] = pulsePosition;
        }
    }

    /**
     * Reset clock to start
     */
    void reset() {
        samplePosition = 0;
        for (auto& p : lastPulsePosition) p = 0.0f;
    }

    /**
     * Get current beat position
     */
    float getBeatPosition() const {
        return samplePosition / samplesPerBeat;
    }

    /**
     * Get current bar position
     */
    float getBarPosition() const {
        return getBeatPosition() / 4.0f;  // Assuming 4/4
    }

    /**
     * Get zone configuration
     */
    const Zone& getZone(ZoneType type) const {
        return zones[static_cast<int>(type)];
    }

    Zone& getZone(ZoneType type) {
        return zones[static_cast<int>(type)];
    }

    /**
     * Callback when a zone should trigger
     */
    std::function<void(ZoneType, float beatPosition)> onZonePulse;

private:
    void updateSamplesPerBeat() {
        if (sampleRate > 0 && bpm > 0) {
            samplesPerBeat = (60.0f / bpm) * sampleRate;
        }
    }

    float bpm = 120.0f;
    float sampleRate = 44100.0f;
    float swing = 0.0f;
    float samplesPerBeat = 22050.0f;

    int64_t samplePosition = 0;
    std::array<float, 3> lastPulsePosition = {0.0f, 0.0f, 0.0f};

    GrooveTemplate currentTemplate = GrooveTemplate::Straight;
    std::array<Zone, 3> zones = {Zone::Bassement(), Zone::Pad(), Zone::Sparkle()};
};

} // namespace hge
