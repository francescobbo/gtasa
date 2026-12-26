// Original ownership is unresolved. Keep separate from AudioInitialise.cpp:
// combining them inlines this helper and removes the native call at 0x5d4cd6.
#include "AEAudioHardware.h"
#include "PedAudioBanks.h"

// 0x5d46e0
void LoadPedAudioBanks() {
    AEAudioHardware.LoadSoundBank(0, 0x29);
    AEAudioHardware.LoadSoundBank(0x80, 0x20);
}
