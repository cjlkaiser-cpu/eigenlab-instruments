#pragma once

#include <juce_dsp/juce_dsp.h>
#include <juce_audio_basics/juce_audio_basics.h>
#include <array>
#include <cmath>

namespace hge {

/**
 * Tempo-synced stereo delay with ping-pong and filtering
 */
class Delay {
public:
    // Sync divisions relative to beat
    enum class SyncDivision {
        Whole = 0,    // 4 beats
        Half,         // 2 beats
        Quarter,      // 1 beat
        Eighth,       // 1/2 beat
        Sixteenth,    // 1/4 beat
        DottedHalf,   // 3 beats
        DottedQuarter,// 1.5 beats
        DottedEighth, // 3/4 beat
        TripletHalf,  // 4/3 beats
        TripletQuarter,// 2/3 beat
        TripletEighth // 1/3 beat
    };

    static constexpr float SYNC_MULTIPLIERS[] = {
        4.0f,    // Whole
        2.0f,    // Half
        1.0f,    // Quarter
        0.5f,   // Eighth
        0.25f,  // Sixteenth
        3.0f,    // Dotted half
        1.5f,   // Dotted quarter
        0.75f,  // Dotted eighth
        4.0f / 3.0f,  // Triplet half
        2.0f / 3.0f,  // Triplet quarter
        1.0f / 3.0f   // Triplet eighth
    };

    Delay() = default;

    void prepare(double sampleRate, int samplesPerBlock) {
        this->sampleRate = sampleRate;

        // Max 2 seconds delay per channel
        int maxDelaySamples = static_cast<int>(sampleRate * 2.0);

        for (int ch = 0; ch < 2; ch++) {
            delayLines[ch].resize(maxDelaySamples, 0.0f);
            writePos[ch] = 0;
        }

        // Prepare filters
        juce::dsp::ProcessSpec spec{sampleRate,
                                     static_cast<juce::uint32>(samplesPerBlock),
                                     1};

        for (int ch = 0; ch < 2; ch++) {
            highpassFilter[ch].prepare(spec);
            highpassFilter[ch].setType(juce::dsp::StateVariableTPTFilterType::highpass);
            highpassFilter[ch].setCutoffFrequency(80.0f);

            lowpassFilter[ch].prepare(spec);
            lowpassFilter[ch].setType(juce::dsp::StateVariableTPTFilterType::lowpass);
            lowpassFilter[ch].setCutoffFrequency(8000.0f);
        }

        updateDelayTimes();
    }

    void setBPM(float bpm) {
        this->bpm = std::clamp(bpm, 20.0f, 300.0f);
        updateDelayTimes();
    }

    void setSyncLeft(SyncDivision div) {
        syncLeft = div;
        updateDelayTimes();
    }

    void setSyncRight(SyncDivision div) {
        syncRight = div;
        updateDelayTimes();
    }

    void setFeedback(float fb) {
        feedback = std::clamp(fb, 0.0f, 0.95f);  // Cap to prevent runaway
    }

    void setPingPong(bool pp) {
        pingPong = pp;
    }

    void setHighCut(float freq) {
        highCut = std::clamp(freq, 1000.0f, 20000.0f);
        for (int ch = 0; ch < 2; ch++) {
            lowpassFilter[ch].setCutoffFrequency(highCut);
        }
    }

    void setLowCut(float freq) {
        lowCut = std::clamp(freq, 20.0f, 500.0f);
        for (int ch = 0; ch < 2; ch++) {
            highpassFilter[ch].setCutoffFrequency(lowCut);
        }
    }

    void setMix(float wet) {
        wetLevel = std::clamp(wet, 0.0f, 1.0f);
    }

    /**
     * Process stereo buffer in-place with send amount
     */
    void process(juce::AudioBuffer<float>& buffer, float sendAmount = 1.0f) {
        if (sendAmount < 0.001f || wetLevel < 0.001f) return;  // Bypass when mix is 0

        int numSamples = buffer.getNumSamples();
        int numChannels = std::min(buffer.getNumChannels(), 2);

        float effectiveWet = wetLevel * sendAmount;
        float dryLevel = 1.0f;

        for (int i = 0; i < numSamples; i++) {
            // Read from delay lines
            float delayedL = readDelay(0, delaySamplesLeft);
            float delayedR = readDelay(1, delaySamplesRight);

            // Apply filters to delayed signal
            delayedL = lowpassFilter[0].processSample(0, delayedL);
            delayedL = highpassFilter[0].processSample(0, delayedL);
            delayedR = lowpassFilter[1].processSample(0, delayedR);
            delayedR = highpassFilter[1].processSample(0, delayedR);

            // Get input
            float inputL = numChannels > 0 ? buffer.getSample(0, i) : 0.0f;
            float inputR = numChannels > 1 ? buffer.getSample(1, i) : inputL;

            // Calculate what to write to delay lines
            float toDelayL, toDelayR;

            if (pingPong) {
                // Ping-pong: L feedback goes to R, R feedback goes to L
                toDelayL = inputL * sendAmount + delayedR * feedback;
                toDelayR = inputR * sendAmount + delayedL * feedback;
            } else {
                // Standard stereo
                toDelayL = inputL * sendAmount + delayedL * feedback;
                toDelayR = inputR * sendAmount + delayedR * feedback;
            }

            // Write to delay lines
            writeDelay(0, toDelayL);
            writeDelay(1, toDelayR);

            // Mix output
            if (numChannels > 0) {
                buffer.setSample(0, i, inputL * dryLevel + delayedL * effectiveWet);
            }
            if (numChannels > 1) {
                buffer.setSample(1, i, inputR * dryLevel + delayedR * effectiveWet);
            }
        }
    }

    void reset() {
        for (int ch = 0; ch < 2; ch++) {
            std::fill(delayLines[ch].begin(), delayLines[ch].end(), 0.0f);
            writePos[ch] = 0;
            highpassFilter[ch].reset();
            lowpassFilter[ch].reset();
        }
    }

    // Getters
    float getFeedback() const { return feedback; }
    float getMix() const { return wetLevel; }
    bool getPingPong() const { return pingPong; }
    SyncDivision getSyncLeft() const { return syncLeft; }
    SyncDivision getSyncRight() const { return syncRight; }

private:
    void updateDelayTimes() {
        float secondsPerBeat = 60.0f / bpm;

        float delaySecondsL = secondsPerBeat * SYNC_MULTIPLIERS[static_cast<int>(syncLeft)];
        float delaySecondsR = secondsPerBeat * SYNC_MULTIPLIERS[static_cast<int>(syncRight)];

        delaySamplesLeft = static_cast<int>(delaySecondsL * sampleRate);
        delaySamplesRight = static_cast<int>(delaySecondsR * sampleRate);

        // Clamp to buffer size
        int maxSamples = static_cast<int>(delayLines[0].size()) - 1;
        delaySamplesLeft = std::min(delaySamplesLeft, maxSamples);
        delaySamplesRight = std::min(delaySamplesRight, maxSamples);
    }

    float readDelay(int channel, int delaySamples) {
        int readPos = writePos[channel] - delaySamples;
        if (readPos < 0) readPos += static_cast<int>(delayLines[channel].size());
        return delayLines[channel][readPos];
    }

    void writeDelay(int channel, float sample) {
        delayLines[channel][writePos[channel]] = sample;
        writePos[channel] = (writePos[channel] + 1) % delayLines[channel].size();
    }

    std::array<std::vector<float>, 2> delayLines;
    std::array<int, 2> writePos = {0, 0};

    std::array<juce::dsp::StateVariableTPTFilter<float>, 2> highpassFilter;
    std::array<juce::dsp::StateVariableTPTFilter<float>, 2> lowpassFilter;

    // Parameters
    float bpm = 120.0f;
    SyncDivision syncLeft = SyncDivision::Eighth;
    SyncDivision syncRight = SyncDivision::DottedEighth;
    float feedback = 0.4f;
    float wetLevel = 0.3f;
    bool pingPong = true;
    float highCut = 8000.0f;
    float lowCut = 80.0f;

    int delaySamplesLeft = 0;
    int delaySamplesRight = 0;

    double sampleRate = 44100.0;
};

} // namespace hge
