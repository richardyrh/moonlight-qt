// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "SDL_compat.h"
#include <cstdint>

#if defined(__APPLE__) && SDL_VERSION_ATLEAST(2, 24, 0)
#include <vector>

namespace DualSenseHaptics {
// The host reads capabilities on first arrival. Delay only the new controller
// while its USB audio interface enumerates. Owned by the SDL event thread.
class PendingUsbControllers {
public:
    bool defer(int index);
    void enqueue(SDL_JoystickID id, Uint32 location, Uint64 now);
    int waitTimeout() const { return pending.empty() ? 1000 : 10; }
    void cancel(SDL_JoystickID id);
    int takeReady(Uint64 now, bool (*ready)(Uint32));

private:
    struct Pending {
        SDL_JoystickID id;
        Uint32 location;
        Uint64 deadline;
    };
    std::vector<Pending> pending;
    Uint64 nextProbe = 0;
};
bool usbOutputReady(Uint32 location);
}
#endif

// Owns only waveform playback. SDL remains the input owner. The registry is
// independent of Session lifetime: receive callbacks can race with teardown.
namespace DualSenseHaptics {
bool attach(unsigned slot, SDL_GameController* controller);
void detach(unsigned slot);
bool playing(unsigned slot);
void receive(uint16_t slot, uint32_t sequence, const uint8_t* pcm, uint16_t frames);
bool speakerReady(unsigned slot);
void resetSpeakerGenerationFloor();
uint64_t speakerOwner(unsigned slot);
void receiveSpeaker(uint16_t slot, uint64_t owner, uint32_t generation, uint32_t sequence,
                    uint64_t samplePosition, uint16_t flags, const uint8_t *pcm,
                    uint16_t frames);
}
