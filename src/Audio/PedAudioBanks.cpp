// Boundary: unproven: the original calls 0x5d46e0 from 0x5d4b60 (CAudioEngine::Initialise); it is a separate object from AudioInitialise.cpp (found by inlining trial).
#include "AEAudioHardware.h"

// 0x5d46e0
void LoadPedAudioBanks() {
    AEAudioHardware.LoadSoundBank(0, 0x29);
    AEAudioHardware.LoadSoundBank(0x80, 0x20);
}
