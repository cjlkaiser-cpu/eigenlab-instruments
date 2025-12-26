#include "VoiceManager.h"
#include <cmath>

namespace membrane {

void VoiceManager::noteOn(int midiNote, float velocity, float sampleRate) {
    // Check if note is already playing
    MembraneVoice* existingVoice = findVoiceForNote(midiNote);
    if (existingVoice) {
        existingVoice->kill();
    }

    // Find a free voice
    MembraneVoice* voice = findFreeVoice();
    if (!voice) {
        voice = stealVoice();
    }

    if (voice) {
        // Apply cached parameters
        voice->setTension(cachedTension);
        voice->setRadius(cachedRadius);
        voice->setDamping(cachedDamping);
        voice->setStrikePosition(cachedStrikeX, cachedStrikeY);
        voice->setStiffness(cachedStiffness);
        voice->setMaterial(cachedMaterial);

        voice->noteOn(midiNote, velocity, sampleRate);
    }
}

void VoiceManager::noteOff(int midiNote) {
    for (auto& voice : voices) {
        if (voice.isActive() && voice.getMidiNote() == midiNote) {
            voice.noteOff();
        }
    }
}

void VoiceManager::allNotesOff() {
    for (auto& voice : voices) {
        if (voice.isActive()) {
            voice.noteOff();
        }
    }
}

void VoiceManager::killAll() {
    for (auto& voice : voices) {
        voice.kill();
    }
}

void VoiceManager::processSample(float& left, float& right, float sampleRate) {
    float output = 0.0f;
    int activeCount = 0;

    for (auto& voice : voices) {
        if (voice.isActive()) {
            output += voice.processSample(sampleRate);
            activeCount++;
        }
    }

    // Light normalization
    if (activeCount > 2) {
        output /= std::sqrt(static_cast<float>(activeCount) / 2.0f);
    }

    // Mono to stereo
    left = output;
    right = output;
}

void VoiceManager::setTension(float t) {
    cachedTension = t;
}

void VoiceManager::setRadius(float r) {
    cachedRadius = r;
}

void VoiceManager::setDamping(float d) {
    cachedDamping = d;
}

void VoiceManager::setStrikePosition(float x, float y) {
    cachedStrikeX = x;
    cachedStrikeY = y;
}

void VoiceManager::setStiffness(float s) {
    cachedStiffness = s;
}

void VoiceManager::setMaterial(int m) {
    cachedMaterial = m;
}

int VoiceManager::getActiveVoiceCount() const {
    int count = 0;
    for (const auto& voice : voices) {
        if (voice.isActive()) count++;
    }
    return count;
}

MembraneVoice* VoiceManager::getFirstActiveVoice() {
    for (auto& voice : voices) {
        if (voice.isActive()) {
            return &voice;
        }
    }
    return nullptr;
}

MembraneVoice* VoiceManager::findFreeVoice() {
    for (auto& voice : voices) {
        if (!voice.isActive()) {
            return &voice;
        }
    }
    return nullptr;
}

MembraneVoice* VoiceManager::findVoiceForNote(int midiNote) {
    for (auto& voice : voices) {
        if (voice.isActive() && voice.getMidiNote() == midiNote) {
            return &voice;
        }
    }
    return nullptr;
}

MembraneVoice* VoiceManager::stealVoice() {
    // Steal the oldest releasing voice, or the first active one
    MembraneVoice* candidate = nullptr;

    for (auto& voice : voices) {
        if (voice.isActive() && voice.isReleasing()) {
            candidate = &voice;
            break;
        }
    }

    if (!candidate) {
        for (auto& voice : voices) {
            if (voice.isActive()) {
                candidate = &voice;
                break;
            }
        }
    }

    if (candidate) {
        candidate->kill();
    }

    return candidate;
}

} // namespace membrane
