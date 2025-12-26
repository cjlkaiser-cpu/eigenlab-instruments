#include "VoiceManager.h"
#include <algorithm>

namespace modperc {

void VoiceManager::noteOn(int midiNote, float velocity, float sampleRate) {
    // First check if this note is already playing
    ModalVoice* existingVoice = findVoiceForNote(midiNote);
    if (existingVoice) {
        existingVoice->kill();
    }

    // Find a free voice
    ModalVoice* voice = findFreeVoice();
    if (!voice) {
        voice = stealVoice();
    }

    if (voice) {
        // Apply current parameters
        voice->setDecay(cachedDecay);
        voice->setMaterial(cachedMaterial);
        voice->setBrightness(cachedBrightness);
        voice->setInharmonicity(cachedInharmonicity);
        voice->setCoupling(cachedCoupling);
        voice->setAttackShape(cachedAttack);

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
    if (activeCount > 4) {
        output /= std::sqrt(static_cast<float>(activeCount) / 4.0f);
    }

    // Mono to stereo
    left = output;
    right = output;
}

void VoiceManager::setDecay(float decay) {
    cachedDecay = decay;
    for (auto& voice : voices) {
        voice.setDecay(decay);
    }
}

void VoiceManager::setMaterial(int material) {
    cachedMaterial = material;
    // Only apply to new notes to avoid glitches
}

void VoiceManager::setBrightness(float brightness) {
    cachedBrightness = brightness;
    for (auto& voice : voices) {
        voice.setBrightness(brightness);
    }
}

void VoiceManager::setInharmonicity(float inharm) {
    cachedInharmonicity = inharm;
    // Only apply to new notes
}

void VoiceManager::setCoupling(float coupling) {
    cachedCoupling = coupling;
    for (auto& voice : voices) {
        voice.setCoupling(coupling);
    }
}

void VoiceManager::setAttackShape(float attack) {
    cachedAttack = attack;
    // Only apply to new notes
}

int VoiceManager::getActiveVoiceCount() const {
    int count = 0;
    for (const auto& voice : voices) {
        if (voice.isActive()) count++;
    }
    return count;
}

ModalVoice* VoiceManager::findFreeVoice() {
    for (auto& voice : voices) {
        if (!voice.isActive()) {
            return &voice;
        }
    }
    return nullptr;
}

ModalVoice* VoiceManager::findVoiceForNote(int midiNote) {
    for (auto& voice : voices) {
        if (voice.isActive() && voice.getMidiNote() == midiNote) {
            return &voice;
        }
    }
    return nullptr;
}

ModalVoice* VoiceManager::stealVoice() {
    // Steal the oldest releasing voice, or the oldest active voice
    ModalVoice* candidate = nullptr;

    // First try to find a releasing voice
    for (auto& voice : voices) {
        if (voice.isActive() && voice.isReleasing()) {
            candidate = &voice;
            break;
        }
    }

    // If no releasing voice, steal the first active one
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

} // namespace modperc
