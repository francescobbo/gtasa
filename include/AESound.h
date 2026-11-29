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
    // fields +0x0..+0x70 as the ctor 0x4fbcc0 / copy ctor 0x4fae80 set them
    CAESound_4fb(short bankSlot, short sfx, CAEAudioEntity* owner, CVector pos, float volume, float a6,
                 float speed, float a8, unsigned char a9, unsigned short flags, float speedVar); // 0x4fbcc0
    CAESound_4fb(const CAESound_4fb& o); // 0x4fae80 (the entity reference re-registered)
    void Func_4fb120(short a, short b, short c); // 0x4fb120 advances the play position (+0x5c)
    void UpdateSpeed_4fb1d0();       // 0x4fb1d0 +0x64: the speed with a random variance (+0x20)
    float Func_4fb250();             // 0x4fb250 +0x64 times the doppler factor unless flag 1
    void Func_4fbe80(int playPos);   // 0x4fbe80 follows the entity (flag 0x80), owner callback (flag 4)
    short field_0;  // +0x0 bank slot
    short field_2;  // +0x2 sfx
    void* field_4;  // +0x4 the owner (CAEAudioEntity)
    int field_8;    // +0x8 the entity (a registered reference)
    int field_c;    // +0xc (an event id, set after Initialise)
    float field_10; // +0x10 (a start time: 0x50f0b0)
    float field_14; // +0x14 the volume (Initialise's volume; faded in 0x5101a0)
    float field_18; // +0x18
    float field_1c; // +0x1c the speed (Initialise's a7)
    float field_20; // +0x20 speed variance
    CVector field_24; // +0x24
    CVector field_30; // +0x30
    int field_3c;   // +0x3c
    int field_40;   // +0x40 a time (0x4fb250)
    int field_44;   // +0x44 a time (0x4fb250)
    float field_48; // +0x48
    float field_4c; // +0x4c
    float field_50; // +0x50
    unsigned char field_54; // +0x54
    char pad_55;
    short field_56; // +0x56 flags
    short field_58; // +0x58 in use
    short field_5a; // +0x5a
    short field_5c; // +0x5c play position
    short field_5e; // +0x5e
    float field_60; // +0x60
    float field_64; // +0x64 the current speed
    short field_68; // +0x68 1: to be stopped
    short field_6a; // +0x6a
    float field_6c; // +0x6c
    short field_70; // +0x70
    char pad_72[2];
};
typedef char CAESound_4fb_size_check[sizeof(CAESound_4fb) == 0x74 ? 1 : -1];

// the sound manager at 0xbf2278 (placeholder name)
struct CAESoundManager_aes {
    short Func_4fb3f0(short event, CAEAudioEntity* entity); // 0x4fb3f0 (nonzero: such a sound is playing)
    CAESound_4fb* RequestNewSound(CAESound_4fb* s);        // 0x4fba20 (returns the manager's copy)
    void Func_4fbac0(short event, void* owner);             // 0x4fbac0 stops the owner's sounds of the event
    int Func_4fb460(short event, void* owner, void* entity); // 0x4fb460 0 none, 1 such a sound, 2 one is playing
    void Func_4fbb20(short event, void* owner, void* entity); // 0x4fbb20 stops such sounds
    short Func_4fb390(short slot);                          // 0x4fb390
    void Func_4fbb90(short slot, char a1);                  // 0x4fbb90 (stops the slot's sounds)
    void Func_4fbc00(void* entity, bool stopNow);           // 0x4fbc00 (cancels the entity's sounds)
    void Func_4fbf30();                                     // 0x4fbf30
    void Func_4fb340();                                     // 0x4fb340
    void Func_4fb380(int a);                                // 0x4fb380
    short Func_4fb4d0(short channel);                       // 0x4fb4d0 the channel's sound (-1 none)
    unsigned short field_0;                                 // +0x0 channels
    short field_2;                                          // +0x2 first channel
    CAESound_4fb m_sounds[300];                             // +0x4
    short* field_87f4;                                      // +0x87f4 per channel: its sound (300 * 0x74 sounds end there)
};
extern CAESoundManager_aes gSoundManager_bf2278; // 0xbf2278

// the audio hardware object at 0xbd6f60: sound banks (placeholder name)
struct CAEAudioHardware_aes {
    bool IsSoundBankLoaded(int bank, int slot); // 0x4e2cd0 (tail jump to 0x4eaed0, which returns al)
    void LoadSoundBank(int bank, int slot);         // 0x4e2cb0
    void Func_4e3b00(float v);                      // 0x4e3b00
    void Func_4e3b10(float v);                      // 0x4e3b10
};
extern CAEAudioHardware_aes gAudioHardware_bd6f60; // 0xbd6f60
