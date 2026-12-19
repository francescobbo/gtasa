#pragma once
#include "AESound.h"
#include "AEAudioEntity.h"

// fields +0x7c..+0xa4 from the CPed ctor; which of them are CAEWeaponAudioEntity's and which
// CAEPedWeaponAudioEntity's is not known (all declared here)
class CAEWeaponAudioEntity : public CAEAudioEntity { // vtable 0x8ad83c
public:
    void Terminate(); // 0x50e9f0

    CAEWeaponAudioEntity() { // inlined into the derived ctors (CAEGlobalWeaponAudioEntity's, see AEGlobalWeaponAudioEntity.h)
        field_7c = 0;
        field_7d = 0;
        m_LastWeaponPlaneFrequencyIndex = 0;
        for (int i = 0; i < 6; i++) field_84[i] = 0;
        m_FlameThrowerIdleGasLoopSound = 0;
    }
    virtual void UpdateParameters(CAESound* a0, short a1); // 0x5101a0
    // the gunshot sounds (audioV): e the shooter, sfx -1 for none, ev also the frontend volume index
    void PlayGoggleSound(int a, int ev); // 0x50ea70
    void PlayGunSounds(CEntity* e, short sfx1, short sfx2, short sfx3, short sfx4, short sfx5, int ev,
                       float vol, float speed, float speed2);                                        // 0x50f280
    void PlayFlameThrowerSounds(CEntity* e, short sfx1, short sfx2, int ev, float vol, float speed); // 0x50fa40
    void PlayWeaponLoopSound(CEntity* e, short sfx, int ev, float vol, float speed, int a5);         // 0x50fc10
    void PlayCameraSound(CEntity* e, int ev, float vol);                                             // 0x50fcf0
    void PlayMiniGunFireSounds(CEntity* e, int ev);                                                  // 0x50fdd0
    void WeaponFire(int weapon, CEntity* e, int ev);                                                // 0x510610 (by weapon type) (gta-reversed, by behaviour)
    void Initialise();                                                                               // 0x50e9c0
    void Reset();                                                                                    // 0x50ea00 (cancels its sounds, clears the state)
    void WeaponReload(int weapon, CEntity* e, int ev);                                                // 0x50ebf0 (by weapon type 0x16..0x22) (gta-reversed, by behaviour)
    void PlayFlameThrowerIdleGasLoop(CEntity* e);                                                    // 0x50ede0 (the looped sfx 10, kept at +0x9c)
    void ReportChainsawEvent(CEntity* e, int ev);                                                    // 0x50ee90 (events 0x99..0x9b, state +0x80)
    void ReportStealthKill(int type, CEntity* e, int ev);                                            // 0x50f0b0
    void PlayMiniGunStopSound(CEntity* e);                                                                    // 0x50ff80 (state +0x7f) (gta-reversed, by behaviour)
    void PlayChainsawStopSound(CEntity* e);                                                                    // 0x5100c0 (state +0x80) (gta-reversed, by behaviour)
    void StopFlameThrowerIdleGasLoop();                                                              // 0x50ea50  (from AEPoliceScannerAudioEntity.cpp)
    char field_7c;                                                                                   // +0x7c (a byte flag: 0x50fdd0)
    char field_7d;                                                                                   // +0x7d (a byte flag: 0x50fdd0)
    char m_LastWeaponPlaneFrequencyIndex;                                                            // +0x7e
    char m_MiniGunState;                                                                             // +0x7f (0x50ff80: 2 / 3)
    char m_ChainsawState;                                                                            // +0x80 (a byte: 0x50ee90, 0x5100c0)
    int field_84[6];                          // +0x84..+0x98
    CAESound* m_FlameThrowerIdleGasLoopSound; // +0x9c
};
typedef char CAEWeaponAudioEntity_size_check[sizeof(CAEWeaponAudioEntity) == 0xa0 || sizeof(void*) != 4 ? 1 : -1];
