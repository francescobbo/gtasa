#pragma once
#include "AESound.h"
#include "AEAudioEntity.h"
#include "AETwinLoopSoundEntity.h"

class CPed;

// the ped's audio entity (CPed +0x138), fields as the CPed ctor and 0x4ebb80 (unit_4e9ad7.cpp) store them
class CAEPedAudioEntity : public CAEAudioEntity { // vtable 0x8b6e90
public:
    void TurnOffJetPack(); // 0x4ed880

    CAEPedAudioEntity() { // inlined in the CPed ctor
        m_bCanAddEvent = 0;
        m_pPed = 0;
        m_JetPackSound0 = 0;
        m_JetPackSound1 = 0;
        m_JetPackSound2 = 0;
    }
    int Initialise(CPed* ped);                                     // 0x4ebb80 (sets m_ped at +0x94)
    ~CAEPedAudioEntity();                                          // 0x5fa920 (the twin loop at +0xa8, then the base's)
    void UpdateJetPack(float a, float angle);                        // 0x4ebbe0 the three loops (+0x9c..+0xa4) eased up (a > 0.5) or down (gta-reversed, by behaviour)
    void StopJetPackSound();                                            // 0x4ebe40 stops and forgets the three loops (gta-reversed, by behaviour)
    void TurnOnJetPack();                                            // 0x4ed690 starts the three loops (gta-reversed, by behaviour)
    virtual void UpdateParameters(CAESound* sound, short playPos); // 0x4ebea0 sound update callback
    // AEPedAudioEntity.cpp; the one-shot sounds are built in the base's sound at +0x8
    void Terminate();                                                        // 0x4ec0d0
    void HandleFootstepEvent(int ev, float vol, float speed, unsigned char surface); // 0x4ec150 (footstep, by surface) (gta-reversed, by behaviour)
    void HandleSkateEvent(int ev, float vol, float speed);                        // 0x4ec590 (gta-reversed, by behaviour)
    void HandleLandingEvent(int ev);                                                // 0x4ec6a0 (by surface) (gta-reversed, by behaviour)
    void Func_4ec820(int ev, int a, int b);                                  // 0x4ec820
    void Func_4ecaa0(int ev, CEntity* e, int a, float vol, int b);           // 0x4ecaa0
    void HandlePedJacked(int ev);                                                // 0x4ed120 (gta-reversed, by behaviour)
    void HandleSwimSplash(int ev);                                                // 0x4ed480 (gta-reversed, by behaviour)
    void HandleSwimWake(int ev);                                                // 0x4ed570 (gta-reversed, by behaviour)
    void PlayShirtFlap(float vol, float speed);                              // 0x4ed8d0 (the wind loop)
    void Func_4ed9e0(int ev, float a, float b, CEntity* c, int d, int f, int g); // 0x4ed9e0 (event dispatch)
    void Func_4edce0();                                                      // 0x4edce0 (wind loop volume, per frame)
    char m_bCanAddEvent;                                                           // +0x7c (gta-reversed, by use)
    short m_nSfxId; // +0x7e the sfx counter of the five sounds, 0..4 (name: gta-reversed m_nSfxId, by use in 0x4ed480)
    unsigned m_LastSwimWakeTriggerTimeMs; // +0x80 time (the 0x4c sound's fade, 0x4ebea0) (gta-reversed, by use)
    float m_fVolume1;    // +0x84 (0x4ebbe0: the three loop volumes / the speed eased per frame) (gta-reversed, by use)
    float m_fVolume2;    // +0x88 (gta-reversed, by use)
    float m_fVolume3;    // +0x8c (gta-reversed, by use)
    float m_JetPackSoundSpeedMult;    // +0x90 (gta-reversed, by use)
    CPed* m_pPed;    // +0x94 the ped (0x4ebb80) (gta-reversed, by use)
    char m_bJetPackPlaying;     // +0x98 (0x4ebbe0 runs only when set) (gta-reversed, by use)
    CAESound* m_JetPackSound0;                // +0x9c (gta-reversed, by use)
    CAESound* m_JetPackSound1;                // +0xa0 (gta-reversed, by use)
    CAESound* m_JetPackSound2;                // +0xa4 (gta-reversed, by use)
    CAETwinLoopSoundEntity m_twinLoop; // +0xa8
    CAESound* field_150;               // +0x150 a sound (the manager's copy)
    float field_154;    // +0x154 (Initialise sets it to -100.0f, with m_windVolume)
    float m_windVolume; // +0x158 the wind loop's current volume (name from behaviour: 0x5fa..)
};
typedef char CAEPedAudioEntity_size_check[sizeof(CAEPedAudioEntity) == 0x15c || sizeof(void*) != 4 ? 1 : -1];
