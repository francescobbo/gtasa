#pragma once
// A sound request (0x74 bytes; placeholder name: no RTTI): built on the stack, filled by 0x4fbd90,
// handed to the sound manager at 0xbf2278 (0x4fba20, which copies it), destroyed by 0x4fb500.
// Fields by offset; only the ones code sets directly are declared.
#include "Vector.h"
class CAEAudioEntity;

struct CAESound_4fb {
    CAESound_4fb() { field_8 = 0; } // the inlined ctor only clears +8
    ~CAESound_4fb();                // 0x4fb500
    void StopSoundAndForget();      // 0x4fb700
    void Func_4fafa0();             // 0x4fafa0 (stops it)
    void Func_4fb0f0(short a, int b); // 0x4fb0f0
    void SetPosition(float x, float y, float z); // 0x4fb740
    void Func_4fb6d0(void* entity); // 0x4fb6d0 (registers the entity)
    void Initialise(short bankSlot, short sfx, void* entity, float x, float y, float z, float volume, float a6,
                    float a7, float a8, bool a9, unsigned short flags, float a11, short a12); // 0x4fbd90
    char pad_0[8];
    int field_8;    // +0x8
    int field_c;    // +0xc (an event id, set after Initialise)
    char pad_10[0x56 - 0x10];
    short field_56; // +0x56
    char pad_58[4];
    short field_5c; // +0x5c
    char pad_5e[0x74 - 0x5e];
};
typedef char CAESound_4fb_size_check[sizeof(CAESound_4fb) == 0x74 ? 1 : -1];

// the sound manager at 0xbf2278 (placeholder name)
struct CAESoundManager_aes {
    short Func_4fb3f0(short event, CAEAudioEntity* entity); // 0x4fb3f0 (nonzero: such a sound is playing)
    CAESound_4fb* RequestNewSound(CAESound_4fb* s);        // 0x4fba20 (returns the manager's copy)
};
extern CAESoundManager_aes gSoundManager_bf2278; // 0xbf2278

// the audio hardware object at 0xbd6f60: sound banks (placeholder name)
struct CAEAudioHardware_aes {
    bool IsSoundBankLoaded(int bank, int slot); // 0x4e2cd0 (tail jump to 0x4eaed0, which returns al)
    void LoadSoundBank(int bank, int slot);         // 0x4e2cb0
};
extern CAEAudioHardware_aes gAudioHardware_bd6f60; // 0xbd6f60
