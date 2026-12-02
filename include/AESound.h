#pragma once
// A sound request (0x74 bytes; placeholder name: no RTTI): built on the stack, filled by 0x4fbd90,
// handed to the sound manager at 0xbf2278 (0x4fba20, which copies it), destroyed by 0x4fb500.
// Fields by offset; only the ones code sets directly are declared.
#include "Vector.h"
class CAEAudioEntity;

struct CAESound { // gta-reversed name (was CAESound_4fb)
    CAESound() { m_PhysicalEntity = 0; } // the inlined ctor only clears +8
    ~CAESound();                // 0x4fb500
    float GetVolume(); // 0x4e46e0
    float GetSpeed(); // 0x4e4700
    int GetEvent(); // 0x4e4730
    float GetClientVariable(); // 0x4e4750
    void SetVolume(float volume); // 0x4e46f0
    void SetSpeed(float speed); // 0x4e4710
    void SetEnvironmentFlags(short flags); // 0x4e4720
    void SetEvent(int event); // 0x4e4740
    void SetClientVariable(float value); // 0x4e4760
    void StopSoundAndForget();      // 0x4fb700
    void StopSound();             // 0x4fafa0 (stops it)
    void SetFlags(short a, int b); // 0x4fb0f0
    void SetPosition(CVector pos); // 0x4fb740 (the position by value, as the original's callers pass it)
    // transitional: older call sites still pass x, y, z (the original builds the CVector there too)
    void SetPosition(float x, float y, float z) { CVector p = { x, y, z }; SetPosition(p); }
    void Func_4fb6d0(void* entity); // 0x4fb6d0 (registers the entity)
    void Initialise(short bankSlot, short sfx, void* entity, CVector pos, float volume, float a6, float a7, float a8,
                    bool a9, unsigned short flags, float a11, short a12); // 0x4fbd90 (the position by value)
    // transitional: older call sites still pass x, y, z (the original builds the CVector there too)
    void Initialise(short bankSlot, short sfx, void* entity, float x, float y, float z, float volume, float a6,
                    float a7, float a8, bool a9, unsigned short flags, float a11, short a12) {
        CVector p = { x, y, z };
        Initialise(bankSlot, sfx, entity, p, volume, a6, a7, a8, a9, flags, a11, a12);
    }
    // fields +0x0..+0x70 as the ctor 0x4fbcc0 / copy ctor 0x4fae80 set them
    CAESound(short bankSlot, short sfx, CAEAudioEntity* owner, CVector pos, float volume, float a6,
                 float speed, float a8, unsigned char a9, unsigned short flags, float speedVar); // 0x4fbcc0
    CAESound(const CAESound& o); // 0x4fae80 (the entity reference re-registered)
    void Func_4fb120(short a, short b, short c); // 0x4fb120 advances the play position (+0x5c)
    void UpdateSpeed_4fb1d0();       // 0x4fb1d0 +0x64: the speed with a random variance (+0x20)
    float Func_4fb250();             // 0x4fb250 +0x64 times the doppler factor unless flag 1
    void Func_4fbe80(int playPos);   // 0x4fbe80 follows the entity (flag 0x80), owner callback (flag 4)
    short m_SoundID;  // +0x0 bank slot
    short field_2;  // +0x2 sfx
    void* m_AudioEntity;  // +0x4 the owner (CAEAudioEntity)
    int m_PhysicalEntity;    // +0x8 the entity (a registered reference)
    int m_Event;    // +0xc (an event id, set after Initialise)
    float m_ClientVariable; // +0x10 (a start time: 0x50f0b0)
    union { float m_Volume; float field_14; }; // +0x14 the volume (Initialise's volume; faded in 0x5101a0) (field_14: the old name, still used by src/Audio/unit_4e9ad7.cpp)
    float m_RollOffFactor; // +0x18
    union { float m_Speed; float field_1c; }; // +0x1c the speed (Initialise's a7) (field_1c: the old name, still used by src/Audio/unit_4e9ad7.cpp)
    float m_SpeedVariance; // +0x20 speed variance
    CVector field_24; // +0x24
    CVector field_30; // +0x30
    int m_LastFrameUpdatedAt;   // +0x3c
    int m_CurrTimeUpdateMs;   // +0x40 a time (0x4fb250)
    int m_PrevTimeUpdateMs;   // +0x44 a time (0x4fb250)
    float m_CurrCamDist; // +0x48
    float m_PrevCamDist; // +0x4c
    float m_Doppler; // +0x50
    unsigned char m_FrameDelay; // +0x54
    char pad_55;
    union { short m_Flags; short field_56; }; // +0x56 flags (field_56: the old name, still used by src/Audio/unit_4e9ad7.cpp)
    short m_IsInUse; // +0x58 in use
    short m_IsAudioHardwareAware; // +0x5a
    short m_PlayTime; // +0x5c play position
    short m_IsPhysicallyPlaying; // +0x5e
    float m_ListenerVolume; // +0x60
    float m_ListenerSpeed; // +0x64 the current speed
    short m_HasRequestedStopped; // +0x68 1: to be stopped
    short field_6a; // +0x6a
    float m_Headroom; // +0x6c
    short m_Length; // +0x70
    char pad_72[2];
};
typedef CAESound CAESound_4fb; // the old placeholder name, still used by src/Audio/unit_4e9ad7.cpp
typedef char CAESound_4fb_size_check[sizeof(CAESound) == 0x74 ? 1 : -1];

// the sound manager at 0xbf2278 (placeholder name)

// the audio hardware object at 0xbd6f60: sound banks (placeholder name)
struct CAEAudioHardware_aes {
    bool IsSoundBankLoaded(int bank, int slot); // 0x4e2cd0 (tail jump to 0x4eaed0, which returns al)
    void LoadSoundBank(int bank, int slot);         // 0x4e2cb0
    void Func_4e3b00(float v);                      // 0x4e3b00
    void Func_4e3b10(float v);                      // 0x4e3b10
};
extern CAEAudioHardware_aes gAudioHardware_bd6f60; // 0xbd6f60
#include "AESoundManager.h" // the sound manager and AESoundManager (CAESoundManager was here as CAESoundManager)
