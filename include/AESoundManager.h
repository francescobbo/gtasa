#pragma once
#include "AESound.h" // CAESound
class CAEAudioEntity;
// gta-reversed's CAESoundManager: the object at 0xbf2278 (300 sounds, the channels). One class for what were
// CAESoundManager (AESound.h), CAESoundManager here and the units' copies.
class CAESoundManager {
public:
    short Func_4fb3f0(short event, CAEAudioEntity* entity); // 0x4fb3f0 (nonzero: such a sound is playing)
    CAESound* RequestNewSound(CAESound* s);        // 0x4fba20 (returns the manager's copy)
    void Func_4fbac0(short event, void* owner);             // 0x4fbac0 stops the owner's sounds of the event
    int Func_4fb460(short event, void* owner, void* entity); // 0x4fb460 0 none, 1 such a sound, 2 one is playing
    void Func_4fbb20(short event, void* owner, void* entity); // 0x4fbb20 stops such sounds
    short Func_4fb390(short slot);                          // 0x4fb390
    void Func_4fbb90(short slot, char a1);                  // 0x4fbb90 (stops the slot's sounds)
    void Func_4fbc00(void* entity, bool stopNow);           // 0x4fbc00 (cancels the entity's sounds)
    void Service();                                     // 0x4fbf30
    void Reset();                                     // 0x4fb340
    void PauseManually(int a);                                // 0x4fb380
    short Func_4fb4d0(short channel);                       // 0x4fb4d0 the channel's sound (-1 none)
    void Terminate();                                     // 0x4fb9b0
    unsigned short field_0;                                 // +0x0 channels
    short field_2;                                          // +0x2 first channel
    CAESound m_sounds[300];                             // +0x4
    short* field_87f4;                                      // +0x87f4 per channel: its sound (300 * 0x74 sounds end there)
};
extern CAESoundManager AESoundManager; // 0xbf2278
