#include "VoiceManager.h"
#include <cmath>

namespace gravwell {

void VoiceManager::triggerNote(float frequency, float velocity, float sampleRate) {
    KarplusVoice* voice = findFreeVoice();
    if (!voice) {
        voice = stealVoice();
    }

    if (voice) {
        voice->setBrightness(cachedBrightness);
        voice->setDecay(cachedDecay);
        voice->noteOn(frequency, velocity, sampleRate);
    }
}

void VoiceManager::processSample(float& left, float& right, float sampleRate) {
    (void)sampleRate;  // Not needed for processing

    float output = 0.0f;
    int activeCount = 0;

    for (auto& voice : voices) {
        if (voice.isActive()) {
            output += voice.processSample();
            activeCount++;
        }
    }

    // Light normalization to prevent clipping with many voices
    if (activeCount > 4) {
        output /= std::sqrt(static_cast<float>(activeCount) / 4.0f);
    }

    // Stereo output
    left = output;
    right = output;
}

void VoiceManager::setBrightness(float b) {
    cachedBrightness = b;
    for (auto& voice : voices) {
        voice.setBrightness(b);
    }
}

void VoiceManager::setDecay(float d) {
    cachedDecay = d;
    for (auto& voice : voices) {
        voice.setDecay(d);
    }
}

int VoiceManager::getActiveVoiceCount() const {
    int count = 0;
    for (const auto& voice : voices) {
        if (voice.isActive()) count++;
    }
    return count;
}

KarplusVoice* VoiceManager::findFreeVoice() {
    for (auto& voice : voices) {
        if (!voice.isActive()) {
            return &voice;
        }
    }
    return nullptr;
}

KarplusVoice* VoiceManager::stealVoice() {
    // Steal the first active voice
    for (auto& voice : voices) {
        if (voice.isActive()) {
            voice.kill();
            return &voice;
        }
    }
    return nullptr;
}

} // namespace gravwell
