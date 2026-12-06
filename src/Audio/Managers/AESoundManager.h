#pragma once
#include "AESound.h" // CAESound
class CAEAudioEntity;
class CAEScriptAudioEntity;
struct CAESoundChannelSlot;
// gta-reversed's CAESoundManager: the object at 0xbf2278 (300 sounds, the channels). One class for what were
// CAESoundManager (AESound.h), CAESoundManager here and the units' copies.
class CAESoundManager {
public:
    short AreSoundsOfThisEventPlayingForThisEntity(short event, CAEAudioEntity* owner);                            // 0x4fb3f0 (nonzero: such a sound is playing)
    CAESound* RequestNewSound(CAESound* s);                                                              // 0x4fba20 (returns the manager's copy)
    void CancelSoundsOfThisEventPlayingForThisEntity(short event, CAEAudioEntity* owner);                          // 0x4fbac0 stops the owner's sounds of the event
    int AreSoundsOfThisEventPlayingForThisEntityAndPhysical(short event, CAEAudioEntity* owner, CEntity* entity);     // 0x4fb460 0 none, 1 such a sound, 2 one is playing
    void CancelSoundsOfThisEventPlayingForThisEntityAndPhysical(short event, CAEScriptAudioEntity* owner, CEntity* entity); // 0x4fbb20 stops such sounds
    short AreSoundsPlayingInBankSlot(short slot);                                                        // 0x4fb390
    void CancelSoundsInBankSlot(short slot, bool stopNow);                                               // 0x4fbb90 (stops the slot's sounds)
    void CancelSoundsOwnedByAudioEntity(CAEAudioEntity* entity, bool stopNow);                                     // 0x4fbc00 (cancels the entity's sounds)
    bool Initialise();                                                                                   // 0x5d44a0
    void Service();                                                                                      // 0x4fbf30
    void Reset();                                                                                        // 0x4fb340
    void PauseManually(char paused);                                                                     // 0x4fb380
    short GetVirtualChannelForPhysicalChannel(short channel);                                            // 0x4fb4d0 the channel's sound (-1 none)
    void Terminate();                                                                                    // 0x4fb9b0
    unsigned short m_nNumAllocatedPhysicalChannels;                                                      // +0x0000
    short m_nAudioHardwareHandle;                                                                        // +0x0002 first hardware channel
    CAESound m_aSounds[300];                                                                             // +0x0004 virtual sounds
    CAESoundChannelSlot* m_pPhysicallyPlayingSoundList;                                                                // +0x87f4 channel -> sound index
    short* m_pChannelPositions;                                                                          // +0x87f8 hardware play times
    short* m_pPrioritisedSoundList;                                                                      // +0x87fc sounds selected for physical channels
    short m_aVirtualChannelSoundLengths[300];                                                            // +0x8800
    short m_aVirtualChannelLoopStartTimes[300];                                                          // +0x8a58
    unsigned m_nTimeLastCalled;                                                                          // +0x8cb0
    char m_bWasGamePausedLastFrame;                                                                      // +0x8cb4
    char m_bManuallyPaused;                                                                              // +0x8cb5
    char pad_8cb6[2];
    unsigned m_nTimeLastCalledUnpaused; // +0x8cb8
};
extern CAESoundManager AESoundManager; // 0xbf2278

typedef char CAESoundManager_size_check[sizeof(CAESoundManager) == 0x8cbc || sizeof(void*) != 4 ? 1 : -1];
