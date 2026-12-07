#pragma once
#include "AEVehicleAudioSettings.h"
#include "AEVehicleAudioParams.h"
#include "Vector.h"
#include "AESound.h"
// Shared audio entity family; RTTI identifies the classes, matched code and constructors establish layouts.

class CPed;
class CEntity;

// Every entity owns the temporary CAESound at +0x8; its copy is handed to AESoundManager.
class CAEAudioEntity { // vtable 0x8a3170
public:
    CAEAudioEntity() {}                                    // inlined into every derived ctor (m_Sound's ctor clears its +8, i.e. +0x10)
    ~CAEAudioEntity() {}                                   // inlined into the derived dtors: destroys m_Sound (~CAESound, CAESound's dtor)
    void Func_449ee0();                                    // 0x449ee0 an out-of-line copy of the dtor body (vtable store, then ~CAESound)
    void Func_449f30();                                    // 0x449f30 a second identical copy
    void Func_4b1570();                                    // 0x4b1570 a third identical copy (vtable store at +0, jmp ~CAESound at +8)
    virtual void UpdateParameters(CAESound* a0, short a1); // 0x4e2100
    CEntity* m_Entity;                                     // +0x4 (0 in 0x4efed0); gta-reversed: CEntity* m_Entity{}
    CAESound m_Sound;                                      // +0x8 (0x74 bytes)
};

class CAEPedSpeechAudioEntity : public CAEAudioEntity { // vtable 0x8a8fa0
public:
    char GetPedTalking();                             // 0x4eede0
    void EnablePedSpeech();                           // 0x4eee00
    void EnablePedSpeechForScriptSpeech();            // 0x4eee20
    void StopCurrentSpeech();                         // 0x4eee40
    bool IsGlobalContextPain(short context);          // 0x4ef570
    void StopCurrentSpeechAndClearSlot();             // 0x4efe20
    void DisablePedSpeech(short stop);                // 0x4f06f0
    void DisablePedSpeechForScriptSpeech(short stop); // 0x4f0720

    CAEPedSpeechAudioEntity();                                                      // 0x4efed0 (no sounds, voice slots -1)
    ~CAEPedSpeechAudioEntity() {}                                                   // inline; out-of-line copy 0x4ee2e0 (AEPedAudioEntity.cpp) for the unwind funclets
    void Initialise(CPed* ped);                                                     // 0x4f1af0
    static void Service();                                                          // 0x4ee550
    static void Reset();                                                            // 0x4ee5f0
    int AddSayEvent(int a0, short a1, int a2, float a3, char a4, char a5, char a6); // 0x4f1760 (-1: nothing said)
    // audio4S: the voice and sound checks (fields by offset: +0x90 initialised, +0x92 voice type, +0x94 voice)
    bool Func_4ef030(int modelKey);                                         // 0x4ef030 voice type / voice from the model name's hash
    bool IsGlobalContextImportantForStreaming(short s);                     // 0x4ef3d0
    bool Func_4ef4c0(short s);                                              // 0x4ef4c0
    bool CanPedSayGlobalContext(short s);                                   // 0x4f0750 the voice has sound s
    bool CanPedHoldConversation();                                          // 0x4f1c60 the voice has sound 0xa9
    unsigned GetNextPlayTime(short s);                                      // 0x4ef8f0
    short CanWePlayGlobalSpeechContext(short s);                            // 0x4f0fb0 (the speech slot)
    short GetSoundAndBankIDs(short s, char* a);                             // 0x4f0950 (the sound, < 0 none)
    void SetNextPlayTime(short s);                                          // 0x4ef940
    float GetSpeechContextVolumeOffset(short s);                            // 0x4efa00
    void LoadAndPlaySpeech(int delay);                                      // 0x4ef710
    bool GetSexFromModel(int model);                                            // 0x4ef0c0 +0x96 from the ped model (voice type 5 keeps it) (gta-reversed, by behaviour)
    bool GetSoundAndBankIDsForScriptedSpeech(int id);                       // 0x4ef2c0 bank / sound (+0xa6 / +0xa4) of a mission audio id
    bool Func_4ef3b0(short s);                                              // 0x4ef3b0 s is one of the 0x13 per-entity sounds (0x154..0x166)
    short GetNextMoodToUse(short mood);                                     // 0x4ef5c0 the next mood to try (0x4f0950)
    short GetVoiceForMood(short mood);                                      // 0x4ef620 a random column of the mood
    short GetRepeatTime(short s);                                             // 0x4ef6b0 the sound's repeat delay (0x936c38 table) (gta-reversed, by behaviour)
    int GetNumSlotsPlayingContext(short s);                                               // 0x4ef8c0 busy speech slots saying s (gta-reversed, by behaviour)
    bool GetVoiceAndTypeFromModel(int model);                                            // 0x4f08f0 voice type (+0x92) / voice (+0x94) from the ped model (gta-reversed, by behaviour)
    virtual void UpdateParameters(CAESound* a0, short a1);                  // 0x4ee340
    virtual void AddScriptSayEvent(int a0, int a1, int a2, int a3, int a4); // 0x4eff40
    virtual void Terminate();                                               // 0x4f0680
    virtual void PlayLoadedSound();                                         // 0x4f0d20
    virtual short GetAllocatedVoice();                                      // 0x4eefe0
    virtual bool WillPedChatAboutTopic(int a0);                             // 0x4f0820
    virtual short GetPedType();                                             // 0x4eeff0
    virtual bool IsPedFemaleForAudio();                                     // 0x4ef010
    // fields +0x7c..+0xb3: names from gta-reversed (CAEPedSpeechAudioEntity), paired by offset and by use
    // (ctor 0x4efed0: -1 at +0xa4/+0xa6/+0xa8/+0xb0, -100.0f at +0xac); types are what the matched code stores
    CAESound* m_Sounds[5]; // +0x7c not used by the code (gta-reversed)
    char m_IsInitialized;  // +0x90 (bool in gta-reversed)
    char pad_91;
    short m_PedAudioType;              // +0x92 voice type, 0..5 (the engine's ped audio type)
    short m_VoiceID;                   // +0x94 voice within the type
    short m_IsFemale;                  // +0x96 (read as a byte by IsPedFemaleForAudio)
    char m_IsPlayingSpeech;            // +0x98 (bool in gta-reversed; the ctor clears +0x98/+0x99 with one word store)
    char m_IsSpeechDisabled;           // +0x99
    char m_IsSpeechForScriptsDisabled; // +0x9a
    char m_IsFrontend;                 // +0x9b played directly as a 2D sound
    char m_IsForcedAudible;            // +0x9c copied to the slot's ForceAudible
    char pad_9d[3];
    CAESound* field_a0; // +0xa0 the speech sound (object pointer: calls; m_Sound in gta-reversed)
    short m_SoundID;    // +0xa4 sound of the playing speech, -1 none
    short m_BankID;     // +0xa6 its sound bank
    short m_speechSlot; // +0xa8 index into the speech slots at 0xbf1258 (0x1c bytes each; name from behaviour)
    char pad_aa[2];
    float m_EventVolume; // +0xac -100.0f when idle
    short m_LastGCtx;    // +0xb0 last global speech context, -1 none
    char pad_b2[2];
    int m_ContextNextPlayTimes[19]; // +0xb4, contexts 0x154..0x166
};

// the engine's speech entity without a ped (the audio engine +0x1e38)
class CAEPedlessSpeechAudioEntity : public CAEPedSpeechAudioEntity { // vtable 0x8a8fc4
public:
    void Initialise(); // 0x4efd50

    CAEPedlessSpeechAudioEntity();                                                 // 0x4f1230
    short AddSayEvent(int a, int b, CPed* c, int d, float e, int f, char g, char h); // 0x4f12f0 (ret 0x20)
    virtual void UpdateParameters(CAESound* a0, short a1);                         // 0x4efc30
    virtual void Terminate();                                                      // 0x4f14f0
    virtual void PlayLoadedSound();                                                // 0x4f1570
    void AddScriptSayEvent(int a0, int a1, int a2, int a3, int a4);
    bool WillPedChatAboutTopic(int a0);
    short GetPedType();
    bool IsPedFemaleForAudio();
    short GetAllocatedVoice();
    char pad_100[0x14]; // +0x100; +0x114 cleared by Initialise (0x4efd50)
    CEntity* m_AttachedTo; // +0x114 entity (CleanUpOldReference)
};
typedef char CAEPedlessSpeechAudioEntity_size_check[sizeof(CAEPedlessSpeechAudioEntity) == 0x118 || sizeof(void*) != 4 ? 1 : -1];

// fields +0x7c..+0xa4 from the CPed ctor; which of them are CAEWeaponAudioEntity's and which
// CAEPedWeaponAudioEntity's is not known (all declared here)
class CAEWeaponAudioEntity : public CAEAudioEntity { // vtable 0x8ad83c
public:
    void Terminate(); // 0x50e9f0

    CAEWeaponAudioEntity() { // inlined into the derived ctors (CAEGlobalWeaponAudioEntity's, see AEGlobalWeaponAudioEntity.h)
        field_7c = 0;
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
    char pad_81[3];
    int field_84[6];                          // +0x84..+0x98
    CAESound* m_FlameThrowerIdleGasLoopSound; // +0x9c
};

class CAEPedWeaponAudioEntity : public CAEWeaponAudioEntity { // vtable 0x8b6e98
public:
    void Service(); // 0x4f1d60

    void Terminate(); // 0x4f1d40

    // +0xa0 / +0xa4 are this class's: CAEGlobalWeaponAudioEntity keeps an entity pointer at +0xa0
    char m_bInitialised; // +0xa0
    char pad_a1[3];
    CPed* m_ped;                // +0xa4 (set by 0x4f1d20)
    ~CAEPedWeaponAudioEntity(); // 0x5fa9e0 (the CPed ctor's unwind calls it; its body is the base's)
    CAEPedWeaponAudioEntity() {
        m_bInitialised = 0;
        m_ped = 0;
    } // inlined in the CPed ctor (after the base's)
    void Initialise(CPed* ped); // 0x4f1d20 (stores the ped, base init, sound bank request)
    void Func_4f1c70(int ev);   // 0x4f1c70 (0x91 goggles on, 0x92 ...)
};

class CAETwinLoopSoundEntity : public CAEAudioEntity { // vtable 0x8a912c
public:
    CAETwinLoopSoundEntity() {
        m_IsInUse = 0;
        m_Sounds[0] = 0;
        m_Sounds[1] = 0;
    } // as inlined in the CPed ctor
    CAETwinLoopSoundEntity(short bank, short soundA, short soundB, CAEAudioEntity* parent, unsigned short swapTimeMin,
                           unsigned short swapTimeMax, short playPercentageA, short playPercentageB); // 0x4fef00 (as Initialise, initialised)
    void Initialise(short bank, short soundA, short soundB, CAEAudioEntity* parent, unsigned short swapTimeMin,
                    unsigned short swapTimeMax, short playPercentageA, short playPercentageB);    // 0x4fecb0
    void StopSoundAndForget();                                                                    // 0x4fed70 (both sounds, bank cleared)
    void StopSound();                                                                             // 0x4fed40 (both sounds stopped, 0x4fafa0)
    void SetEmittedVolume(float volume);                                                          // 0x4fee60 (gta-reversed name)
    ~CAETwinLoopSoundEntity();                                                                    // 0x4fefa0 (stops both sounds)
    void UpdateTwinLoopSound(CVector pos, float volume, float speed);                             // 0x4fedc0
    void SwapSounds();                                                                            // 0x4ff040 (swaps which loop sounds, next switch time)
    char DoSoundsSwitchThisFrame();                                                               // 0x4ff0d0 (char: the original returns a seta byte)
    void PlayTwinLoopSound(CVector pos, float volume, float a2, float a3, float a4, short flags); // 0x4ff0e0
    virtual void UpdateParameters(CAESound* sound, short playPos);                                // 0x4ff290 sound update callback
    // fields: gta-reversed's names and types (its VALIDATE_SIZE 0xa8 holds)
    short m_BankSlot;                // +0x7c
    short m_SoundIDs[2];             // +0x7e
    CAEAudioEntity* m_AudioEntity;   // +0x84 the parent
    short m_IsInUse;                 // +0x88 nonzero while initialised
    short m_SoundsLengths[2];        // +0x8a (-1 until known)
    unsigned short m_SwapTimeMin;    // +0x8e ms
    unsigned short m_SwapTimeMax;    // +0x90 ms
    unsigned m_TimeToSwapSoundsMs;   // +0x94
    bool m_IsPlayingFirstSound;      // +0x98
    short m_SoundPlayPercentages[2]; // +0x9a start position in % of each sound (-1: random)
    CAESound* m_Sounds[2];           // +0xa0 the playing loops (the sound manager's copies)
};

struct CAESound;
class CWaterCannon;
// the water cannon's audio entity (src/unit_50e3e0.cpp, unit_50e40c.cpp)
class CAEWaterCannonAudioEntity : public CAEAudioEntity { // vtable 0x8be25c
public:
    void Initialise(CWaterCannon* owner);                                                                                                                 // 0x50e570
    void ClearSplashInfo();                                                                                                                       // 0x50e410
    void SetSplashInfo(CVector position, float magnitude);                                                                                        // 0x50e450
    void UpdateGenericWaterCannonSound(char on, short index, short bank, short sfx, float speed, float volume, CVector position, float distance); // 0x50e480
    void Service();                                                                                                                               // 0x50e5f0

    virtual void UpdateParameters(CAESound* sound, short playPos); // 0x50e3e0 (forgets a finished sound)
    void Func_50e5c0();                                            // 0x50e5c0 (stops the four sounds)
    CAEWaterCannonAudioEntity() { m_bInitialised = 0; }           // inlined into CWaterCannon's constructor (WaterCannon.h)
    ~CAEWaterCannonAudioEntity();                                  // 0x75aea0
    unsigned char m_bInitialised;                                  // +0x7c
    unsigned char m_bSplashInfoEnabled;                            // +0x7d
    char pad_7e[2];
    CVector m_SplashPosition; // +0x80
    float m_SplashMagnitude;  // +0x8c
    CAESound* m_Sounds[4];    // +0x90 the four sounds (the manager's copies) (gta-reversed, by use)
};

class CAEWeatherAudioEntity : public CAEAudioEntity { // vtable 0x8be278
public:
    void Func_510a00();                                            // 0x510a00 the weather sounds (ambience banks, rain loops)
    virtual void UpdateParameters(CAESound* sound, short playPos); // 0x511160 the weather sounds' update (by event id at sound +0xc)
    void Func_511fc0(int ev);                                      // 0x511fc0 thunder (event 0x8d), louder with the lightning flash length
    char m_nThunderFrequencyVariationCounter;                      // +0x7c which of the three thunder speeds (0x93c68c) is next
    static void StaticReset();                                     // 0x5109c0
};
typedef char CAEWaterCannonAudioEntity_size_check[sizeof(CAEWaterCannonAudioEntity) == 0xa0 || sizeof(void*) != 4 ? 1 : -1];
typedef char CAEWeatherAudioEntity_size_check[sizeof(CAEWeatherAudioEntity) == 0x80 || sizeof(void*) != 4 ? 1 : -1];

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
    char pad_7d; // +0x7d
    short m_nSfxId; // +0x7e the sfx counter of the five sounds, 0..4 (name: gta-reversed m_nSfxId, by use in 0x4ed480)
    unsigned m_LastSwimWakeTriggerTimeMs; // +0x80 time (the 0x4c sound's fade, 0x4ebea0) (gta-reversed, by use)
    float m_fVolume1;    // +0x84 (0x4ebbe0: the three loop volumes / the speed eased per frame) (gta-reversed, by use)
    float m_fVolume2;    // +0x88 (gta-reversed, by use)
    float m_fVolume3;    // +0x8c (gta-reversed, by use)
    float m_JetPackSoundSpeedMult;    // +0x90 (gta-reversed, by use)
    CPed* m_pPed;    // +0x94 the ped (0x4ebb80) (gta-reversed, by use)
    char m_bJetPackPlaying;     // +0x98 (0x4ebbe0 runs only when set) (gta-reversed, by use)
    char pad_99[3];
    CAESound* m_JetPackSound0;                // +0x9c (gta-reversed, by use)
    CAESound* m_JetPackSound1;                // +0xa0 (gta-reversed, by use)
    CAESound* m_JetPackSound2;                // +0xa4 (gta-reversed, by use)
    CAETwinLoopSoundEntity m_twinLoop; // +0xa8
    CAESound* field_150;               // +0x150 a sound (the manager's copy)
    float field_154;    // +0x154 (Initialise sets it to -100.0f, with m_windVolume)
    float m_windVolume; // +0x158 the wind loop's current volume (name from behaviour: 0x5fa..)
};

class CVehicle;
// the vehicle's audio entity (CVehicle +0x138, 0x258 bytes); fields by offset in AEVehicleAudioEntity.cpp
class CAEVehicleAudioEntity : public CAEAudioEntity { // vtable 0x8ad618
public:
    bool IsAccInhibitedBackwards(tVehicleAudioParams* params); // 0x5009b0
    void InhibitAccForTime(int duration);                      // 0x500a20
    void InhibitCrzForTime(int duration);                      // 0x500a50
    void DisableHelicoptor();                                  // 0x5015c0
    void EnableHelicoptor();                                   // 0x5015d0

    CAEVehicleAudioEntity();                                           // 0x501e80
    ~CAEVehicleAudioEntity();                                          // 0x70a840 (Terminate if initialised, the twin loop at +0x184, the base's; unit_70a21d.cpp)
    virtual void UpdateParameters(CAESound* sound, short playPos);     // 0x507360 sound update callback
    void Initialise(CVehicle* vehicle);                                // 0x503200
    int GetVehicleSoundCategory();                                     // 0x5008f0
    bool IsAccInhibitedForLowSpeed(const tVehicleAudioParams* params); // 0x5009e0
    void* CopyModelAudioSettings(void* out, short model);              // 0x5015e0
    void UpdateGasPedalAudio(CVehicle* vehicle, int type);             // 0x501890
    void StopVehicleSoundSlot(short slot);                             // 0x501dc0
    static short RequestBankSlot(short bank);                          // 0x500610 (one of the 10 vehicle bank slots 7..16, ref counted)
    float GetFlyingMetalVolume(class CPhysical* component);            // 0x501be0
    CVector* GetAircraftNearPosition(CVector* out);                    // 0x505350
    // the per-frame vehicle sounds (audioV); "params" is the 0x4c-byte per-frame block 0x50da40 builds:
    // +0 vehicle +0x594, +4 +0x590 type, +0x10 the vehicle, +0x14 its transmission data, +0x18 model - 400,
    // +0x1c the speed along the forward axis
    float GetVolumeForDummyIdle(float a, float b);                                                                                   // 0x500be0
    float GetFrequencyForDummyIdle(float a, float b);                                                                                // 0x500d00
    float GetVolumeForDummyRev(float a, float b);                                                                                    // 0x500dc0
    float GetFrequencyForDummyRev(float a, float b);                                                                                 // 0x500ed0
    void CancelVehicleEngineSound(unsigned short a);                                                                                 // 0x500fa0
    void UpdateVehicleEngineSound(short sfx, float speed, float vol);                                                                // 0x5010c0
    float GetVehicleNonDriveWheelSkidValue(CVehicle* v, int wheelState, float skid, CTransmission* transmission, float speed);       // 0x501900
    float GetVehicleDriveWheelSkidValue(CVehicle* v, int wheelState, CTransmission* transmission, float speed);                      // 0x501a40
    void GetHornState(char* out, tVehicleAudioParams* params);                                                                       // 0x501c80
    void GetSirenState(char* a, char* b, tVehicleAudioParams* params);                                                               // 0x501d40
    void AddAudioEvent(int ev, float a);                                                                                             // 0x501ec0 (an audio event of the vehicle)
    void StartVehicleEngineSound(short sfx, float speed, float vol);                                                                 // 0x503b00
    void PlaySkidSound(short sfx, float speed, float vol);                                                                           // 0x504060
    void PlayRoadNoiseSound(short sfx, float speed, float vol);                                                                      // 0x5041b0
    void PlayFlatTyreSound(short sfx, float speed, float vol);                                                                       // 0x504310
    void ProcessVehicleFlatTyre(tVehicleAudioParams* params);                                                                        // 0x5045c0
    void ProcessVehicleRoadNoise(tVehicleAudioParams* params);                                                                       // 0x504770
    void ProcessVehicleSkidding(tVehicleAudioParams* params);                                                                        // 0x504b90
    void ProcessRainOnVehicle(tVehicleAudioParams* params);                                                                          // 0x504f70
    void PlayHornOrSiren(char a, char b, char c, tVehicleAudioParams* params);                                                       // 0x505640
    void PlayTrainBrakeSound(int a, float b, float c);                                                                               // 0x5062c0
    void ProcessEngineDamage(tVehicleAudioParams* params);                                                                           // 0x506a50
    void ProcessNitro(tVehicleAudioParams* params);                                                                                  // 0x506cb0
    void ProcessMovingParts(tVehicleAudioParams* params);                                                                            // 0x506eb0
    void Terminate();                                                                                                                // 0x507550
    void ProcessDummyStateTransition(short state, float a, tVehicleAudioParams* params);                                             // 0x508400
    void ProcessVehicleSirenAlarmHorn(tVehicleAudioParams* params);                                                                  // 0x50be90
    void ProcessDummyVehicleEngine(tVehicleAudioParams* params);                                                                     // 0x50d070
    void ProcessVehicle(CVehicle* v);                                                                                                // 0x50da40 the vehicle's sounds by its type (+0x80)
    void Service();                                                                                                                  // 0x50de40 the per-frame service
    void ProcessReverseGear(tVehicleAudioParams* params);                                                                            // 0x504a80
    void PlayReverseSound(short sfx, float speed, float vol);                                                                        // 0x504470
    void ProcessBoatMovingOverWater(tVehicleAudioParams* params);                                                                    // 0x505d50
    void UpdateBoatSound(short idx, short bankSlot, short sfx, float speed, float vol);                                              // 0x505b20
    void ProcessTrainTrackSound(tVehicleAudioParams* params);                                                                        // 0x506080
    void UpdateTrainSound(short idx, short bankSlot, short sfx, float speed, float vol);                                             // 0x505e50
    void ProcessPlayerVehicleEngine(tVehicleAudioParams* params);                                                                    // 0x5077b0
    void ProcessDummyBicycle(tVehicleAudioParams* params);                                                                           // 0x50b990
    float GetBaseVolumeForBicycleTyre(float x);                                                                                      // 0x501b40
    void PlayBicycleSound(short idx, short bankSlot, short sfx, float vol, float speed);                                             // 0x5053b0
    void ProcessPlayerBicycle(tVehicleAudioParams* params);                                                                          // 0x50bc10
    void ProcessBoatEngine(tVehicleAudioParams* params);                                                                             // 0x50bf60
    void GetAccelAndBrake(tVehicleAudioParams* params);                                                                              // 0x500a70
    void ProcessDummyTrainEngine(tVehicleAudioParams* params);                                                                       // 0x50c2b0
    void ProcessPlayerTrainBrakes(tVehicleAudioParams* params);                                                                      // 0x50c650
    void ProcessPlayerCombine(tVehicleAudioParams* params);                                                                          // 0x50c8b0
    void ProcessSpecialVehicle(tVehicleAudioParams* params);                                                                         // 0x50d6d0
    void ProcessDummyRCHeli(tVehicleAudioParams* params);                                                                            // 0x5066d0
    void ProcessDummyRCPlane(tVehicleAudioParams* params);                                                                           // 0x506430
    void ProcessDummyRCCar(tVehicleAudioParams* params);                                                                             // 0x50c9b0
    void ProcessDummyHovercraft(tVehicleAudioParams* params);                                                                        // 0x50cb40
    void ProcessDummyGolfCart(tVehicleAudioParams* params);                                                                          // 0x50ce50
    void ProcessAircraft(tVehicleAudioParams* params);                                                                               // 0x50d880
    void ProcessPlayerSeaPlane(tVehicleAudioParams* params);                                                                         // 0x50af40
    void ProcessDummySeaPlane(tVehicleAudioParams* params);                                                                          // 0x50b3e0
    void ProcessPlayerJet(tVehicleAudioParams* params);                                                                              // 0x50d220
    void ProcessPlayerProp(tVehicleAudioParams* params);                                                                             // 0x508d40
    void ProcessDummyJet(tVehicleAudioParams* params);                                                                               // 0x50d550
    void ProcessAIProp(tVehicleAudioParams* params);                                                                                 // 0x5093f0
    void ProcessDummyProp(tVehicleAudioParams* params);                                                                              // 0x509b30
    void ProcessPlayerHeli(tVehicleAudioParams* params);                                                                             // 0x509fd0
    void ProcessDummyHeli(tVehicleAudioParams* params);                                                                              // 0x50a9e0
    void ProcessAIHeli(tVehicleAudioParams* params);                                                                                 // 0x50a500
    void JustGotInVehicleAsDriver();                                                                                                 // 0x5010f0
    static short DemandBankSlot(short bank);                                                                                         // 0x500770 (RequestBankSlot, freeing a used slot when none is free)
    void TurnOnRadioForVehicle();                                                                                                    // 0x5014f0
    void TurnOffRadioForVehicle();                                                                                                   // 0x501530
    void PlayerAboutToExitVehicleAsDriver();                                                                                         // 0x501570
    void JustGotOutOfVehicleAsDriver();                                                                                              // 0x5089e0
    void JustWreckedVehicle();                                                                                                       // 0x508b50
    void UpdateGenericVehicleSound(short idx, short bankSlot, short bank, short sfx, float speed, float vol, float a6);              // 0x506960 (a general looped sound in slot idx)
    bool IsAccInhibited(tVehicleAudioParams* params);                                                                                // 0x500960
    float GetFreqForIdle(float x);                                                                                                   // 0x501640 (a 5-point curve, as 0x501b40)
    float GetVolForPlayerEngineSound(tVehicleAudioParams* params, short kind);                                                       // 0x5016e0
    bool JustFinishedAccelerationLoop();                                                                                             // 0x501830
    void AddFlyingComponentEvent(int ev, class CPhysical* obj);                                                                      // 0x503100 (event 0x5d: a flying component)
    int RequestNewPlayerCarEngineSound(short idx, float speed, float vol);                                                           // 0x503630 (engine sound idx 1..5)
    float GetFreqForPlayerEngineSound(tVehicleAudioParams* params, short kind);                                                      // 0x503c20 (an engine sound's speed by kind)
    void PlayAircraftSound(short idx, short bankSlot, short sfx, float vol, float speed);                                            // 0x505080
    void ProcessGenericJet(bool on, tVehicleAudioParams* params, float rev, float gas, float brake, float extraVol, float speedMul); // 0x50b510
    short m_DoCountStalls;                                                                                                           // +0x7c
    char pad_7e[2];
    tVehicleAudioSettings m_AuSettings; // +0x80
    char m_IsInitialised;               // +0xa4
    char m_IsPlayerDriver;              // +0xa5
    char m_IsPlayerPassenger;           // +0xa6
    char m_IsPlayerDriverAboutToExit;   // +0xa7
    char m_IsWreckedVehicle;            // +0xa8
    char m_State;                       // +0xa9
    unsigned char m_AuGear;             // +0xaa
    char pad_ab;
    float m_CrzCount;    // +0xac
    char m_IsSingleGear; // +0xb0
    char pad_b1;
    short m_RainDropCounter; // +0xb2
    short m_StalledCount;    // +0xb4
    char pad_b6[2];
    unsigned m_SwapStalledTime;  // +0xb8
    char m_IsSilentStalled;      // +0xbc
    char m_IsHelicopterDisabled; // +0xbd
    char m_IsHornOn;             // +0xbe
    char m_IsSirenOn;            // +0xbf
    char m_IsFastSirenOn;        // +0xc0
    char pad_c1[3];
    float m_HornVolume; // +0xc4
    char m_HasSiren;    // +0xc8
    char pad_c9[3];
    unsigned m_TimeSplashLastTriggered;   // +0xcc
    unsigned m_TimeBeforeAllowAccelerate; // +0xd0
    unsigned m_TimeBeforeAllowCruise;     // +0xd4
    float m_EventVolume;                  // +0xd8
    short m_DummyEngineBank;              // +0xdc
    short m_PlayerEngineBank;             // +0xde
    short m_DummySlot;                    // +0xe0
    char pad_e2[2];
    struct tEngineSound {
        short EngineSoundType; // +0x0, initialised by a WORD store in v3.0
        char pad_2[2];
        CAESound* Sound;               // +0x4
    } m_EngineSounds[12];              // +0xe4, twelve entries in v3.0
    int m_TimeLastServiced;            // +0x144
    short m_ACPlayPositionThisFrame;   // +0x148
    short m_ACPlayPositionLastFrame;   // +0x14a
    short m_FramesAgoACLooped;         // +0x14c
    short m_ACPlayPercentWhenStopped;  // +0x14e
    unsigned m_TimeACStopped;          // +0x150
    short m_ACPlayPositionWhenStopped; // +0x154
    short m_SurfaceSoundType;          // +0x156
    CAESound* m_SurfaceSound;          // +0x158
    short m_RoadNoiseSoundType;        // +0x15c
    char pad_15e[2];
    CAESound* m_RoadNoiseSound; // +0x160
    short m_FlatTireSoundType;  // +0x164
    char pad_166[2];
    CAESound* m_FlatTireSound;    // +0x168
    short m_ReverseGearSoundType; // +0x16c
    char pad_16e[2];
    CAESound* m_ReverseGearSound; // +0x170
    short m_HornSoundType;        // +0x174
    char pad_176[2];
    CAESound* m_HornSound;               // +0x178
    CAESound* m_SirenSound;              // +0x17c
    CAESound* m_FastSirenSound;          // +0x180
    CAETwinLoopSoundEntity m_twinLoop;   // +0x184
    float m_CurrentRotorFrequency;       // +0x22c
    float m_CurrentDummyEngineVolume;    // +0x230
    float m_CurrentDummyEngineFrequency; // +0x234
    float m_MovingPartSmoothedSpeed;     // +0x238
    float m_FadeIn;                      // +0x23c
    float m_FadeOut;                     // +0x240
    char m_NitroOnLastFrame;             // +0x244
    char pad_245[3];
    float m_CurrentNitroRatio; // +0x248
};
typedef char VehicleEngineSound_size_check[sizeof(CAEVehicleAudioEntity::tEngineSound) == 8 || sizeof(void*) != 4 ? 1 : -1];
typedef char CAEVehicleAudioEntity_size_check[sizeof(CAEVehicleAudioEntity) == 0x24c || sizeof(void*) != 4 ? 1 : -1];

// The entity destructors below are inline, as in the original: its out-of-line copies (0x512b00..0x512ca0)
// exist only for the exception-cleanup funclets of the audio engine's constructor and destructor, and
// AudioEngine.cpp, which compiles those, emits them.

// the frontend audio entity (the audio engine's +0xb4, ctor inlined in 0x513890)
class CAEFrontendAudioEntity : public CAEAudioEntity { // vtable 0x8ad814
public:
    void Initialise(); // 0x5d4900

    ~CAEFrontendAudioEntity() {}                                   // inline; out-of-line copy 0x512b00 (AudioEngine.cpp)
    virtual void UpdateParameters(CAESound* sound, short playPos); // 0x4e98a0
    void Reset();                                                  // 0x4e7fd0
    void AddAudioEvent(int ev, float a, float b);                  // 0x4e8030 a front-end sound event
    char IsLoadingTuneActive();                                    // 0x4e8000  (from AudioEngine.cpp)
    bool IsRadioTuneSoundActive();                                 // 0x4e8010  (from AudioEngine.cpp)
    unsigned char m_IsAmplifierWakeUpPlaying;                      // +0x7c
    unsigned char m_LoadingTuneSeed;                               // +0x7d
    short m_Unused7E;                                              // +0x7e
    short m_BulletPassCount;                                       // +0x80
    short m_BulletPassBank;                                        // +0x82
    unsigned m_LastFrameGeneral;                                   // +0x84
    unsigned m_LastFrameMissionComplete;                           // +0x88
    unsigned m_LastFrameBulletPass;                                // +0x8c
    unsigned m_LastTimeCarRespray;                                 // +0x90
    unsigned m_LastTimeTimerCount;                                 // +0x94
    CAESound* m_AmplifierWakeUpSound;                              // +0x98
    CAETwinLoopSoundEntity m_twinLoop1;                            // +0x9c
    CAETwinLoopSoundEntity m_twinLoop2;                            // +0x144
};
typedef char CAEFrontendAudioEntity_size_check[sizeof(CAEFrontendAudioEntity) == 0x1ec || sizeof(void*) != 4 ? 1 : -1];

// door sounds (inside CAEScriptAudioEntity +0x114 and the audio engine +0x1f50)
class CAEDoorAudioEntity : public CAEAudioEntity { // vtable 0x8a3178
public:
    CAEDoorAudioEntity() {
        m_nTime = 0;
        m_nMovingDoorTime = 0;
        field_84 = 0;
    } // inlined in 0x513710 / 0x513890
    virtual void UpdateParameters(CAESound* sound, short playPos);             // 0x4e7520 (the opening sounds 0x9f / 0xa1)
    void Reset();                                                              // 0x4e7150
    CAEDoorAudioEntity* Func_449f10();                                         // 0x449f10 an out-of-line copy of the constructor (returns this)
    void Func_4e7170(short sfx, int ev, CVector* pos, float vol, float speed); // 0x4e7170 (bank 0x33 slot 0x1f)
    void AddAudioEvent_4e7310(int ev, CVector* pos, float vol, float speed);   // 0x4e7310 (events 0x9f..0xa2)
    void AddAudioEvent(int ev, CEntity* e);                                    // 0x4e74a0 (event 0xa3, every 4 s at most)
    int m_nTime;                                                               // +0x7c time of the last door sound
    int m_nMovingDoorTime;                                                     // +0x80 time of the last 0xa3 sound
    float field_84;                                                            // +0x84
};
typedef char CAEDoorAudioEntity_size_check[sizeof(CAEDoorAudioEntity) == 0x88 || sizeof(void*) != 4 ? 1 : -1];

// the police scanner (one per player info, at its +0x21c); its state is static (0xbf1300..0xbf1360,
// src/AEPoliceScannerAudioEntity.cpp)
class CAEPoliceScannerAudioEntity : public CAEAudioEntity { // vtable 0x8a9000
public:
    ~CAEPoliceScannerAudioEntity();                                // 0x4f2090 stops a report it started
    virtual void UpdateParameters(CAESound* sound, short playPos); // 0x4f2820 the report's sounds, one after the other
    void PrepSlots();                                              // 0x4f1e40 name: gta-reversed CAEPoliceScannerAudioEntity::PrepSlots (this unused)
    void PlayPoliceScannerDialogue(short* a, short* b);            // 0x4f2160 starts a report of the two 5-sound lists
    void PlayNextDialogueSound();                                  // 0x4f21f0
    void AddAudioEvent_4f2460(int ev, int crime, CVector* pos);    // 0x4f2460 a crime report (event 0xa4) at pos
    static void EnableScanner();                                   // 0x4f2040
    static void StopScanner(int stopNow);                          // 0x4f2050
    static void Reset();                                           // 0x4f2120
    static void DisableScanner(char a0, int a1);                   // 0x4f2420
    static void Service();                                         // 0x4f28c0
};

// explosion sounds (inside CAEScriptAudioEntity +0x19c)
class CAEExplosionAudioEntity : public CAEAudioEntity { // vtable 0x8ad82c
public:
    CAEExplosionAudioEntity() { field_7c = 0; }                    // inlined in the CAEScriptAudioEntity ctor (below)
    virtual void UpdateParameters(CAESound* sound, short playPos); // 0x4e7670 fades playing sounds by 1 dB
    void AddAudioEvent_4e76c0(int ev, CVector* pos, float vol);    // 0x4e76c0 the explosion (event 0x81, bank 0x34 slot 4)
    char field_7c;                                                 // +0x7c which of the three speeds (0x91e734) is next
    char pad_7d[3];
};
typedef char CAEExplosionAudioEntity_size_check[sizeof(CAEExplosionAudioEntity) == 0x80 || sizeof(void*) != 4 ? 1 : -1];

// Mission slots: position, attached entity, managed sound, event, bank and sound IDs.
struct CAEMissionAudioSlot {
    CVector m_Position; // +0x0
    CEntity* m_Entity;  // +0xc (read as an entity: matrix at +0x14, position at +0x4 / matrix +0x30)
    CAESound* m_Sound;  // +0x10
    int m_Event;        // +0x14
    int m_Bank;         // +0x18
    int m_SoundId;      // +0x1c
};
typedef char CAEMissionAudioSlot_size_check[sizeof(CAEMissionAudioSlot) == 0x20 || sizeof(void*) != 4 ? 1 : -1];

class CPhysical;
// the script (mission) audio entity: the audio engine's +0x2a0
class CAEScriptAudioEntity : public CAEAudioEntity { // vtable 0x8ad81c
public:
    void InitialiseMissionAudioSlots(); // 0x5d49b0

    CAEScriptAudioEntity();                                               // 0x513710
    ~CAEScriptAudioEntity() {}                                            // inline; out-of-line copy 0x512b80 (AudioEngine.cpp)
    virtual void UpdateParameters(CAESound* sound, short playPos);        // 0x4f8340
    int GetMissionAudioEvent(unsigned char slot);                         // 0x4f7980 (a mission audio slot's state)
    int SetMissionAudioPosition(unsigned char slot, void* pos);           // 0x4f7a20 (the slot's position)
    void* GetMissionAudioPosition(unsigned char slot);                    // 0x4f7e70
    void ReportMissionAudioEvent(int ev, CEntity* entity, float a, float b); // 0x4fa510
    // mission audio slots (4 x 0x20 at +0x90: position, +0xc the entity, +0x10 the playing sound, +0x14 the
    // id, +0x18 bank, +0x1c sound; bank slots 0x1a..) and the scripted sound events (AERadioTrackManager.cpp)
    char GetMissionAudioLoadingStatus(int slot);                         // 0x4f78b0
    bool IsMissionAudioSampleFinished(int slot);                         // 0x4f7930
    void ClearMissionAudio(int slot);                                    // 0x4f79a0
    void AttachMissionAudioToPhysical(unsigned char slot, CPhysical* entity); // 0x4f7a60
    void Reset();                                                        // 0x4f7ab0
    void PreloadMissionAudio(int slot, int id);                          // 0x4f7b50
    void PlayLoadedMissionAudio(int slot);                               // 0x4f7c30
    void Func_4f7f30(int bank, int sfx, int a2, unsigned short event, float* pos, CEntity* entity,
                     float a6, float a7, int a8, float a9);                                             // 0x4f7f30
    void PlayMissionBankSound(int ev, float* pos, CEntity* a2, int a3, int a4, int a5, float a6, float a7, float a8); // 0x4f80c0 (gta-reversed, by behaviour)
    void Service();                                                                                     // 0x4f82c0
    void ProcessMissionAudioEvent(int ev, float* pos, CEntity* entity, float vol, float speed);            // 0x4f86d0 a scripted sound event
    void ReportMissionAudioEventAtPosition(int ev, float* pos);                                         // 0x4fa4e0
    char field_7c;                                                                                      // +0x7c (UpdateParameters flag; Reset clears +0x7c/+0x7d together)
    char field_7d;                                                                                      // +0x7d the event 0x3fb loop is on
    char field_7e;                                                                                    // +0x7e
    char pad_7f;
    unsigned int m_LastMiniGameLoopTriggerTimeMs;                       // +0x80 (gta-reversed, by use); gTimeMs (unsigned) is stored here
    float field_84;                              // +0x84 (volume of the crane sound; AEScriptAudioEntity.cpp)
    float m_CraneFrequencyScaling;                              // +0x88 (gta-reversed, by use)
    float field_8c;                              // +0x8c (a float: the crane / mode value the script sounds set)
    CAEMissionAudioSlot m_aMissionAudioSlots[4]; // +0x90
    void* m_Crane;                             // +0x110 (gta-reversed, by use)
    CAEDoorAudioEntity m_door;                   // +0x114
    CAEExplosionAudioEntity m_explosion;         // +0x19c
};
typedef char CAEScriptAudioEntity_size_check[sizeof(CAEScriptAudioEntity) == 0x21c || sizeof(void*) != 4 ? 1 : -1];

typedef char CAETwinLoopSoundEntity_size_check[sizeof(CAETwinLoopSoundEntity) == 0xa8 || sizeof(void*) != 4 ? 1 : -1];
typedef char CAEAudioEntity_size_check[sizeof(CAEAudioEntity) == 0x7c || sizeof(void*) != 4 ? 1 : -1];
typedef char CAEPedSpeechAudioEntity_size_check[sizeof(CAEPedSpeechAudioEntity) == 0x100 || sizeof(void*) != 4 ? 1 : -1];
typedef char CAEPedWeaponAudioEntity_size_check[sizeof(CAEPedWeaponAudioEntity) == 0xa8 || sizeof(void*) != 4 ? 1 : -1];
typedef char CAETwinLoopSoundEntity_size_check[sizeof(CAETwinLoopSoundEntity) == 0xa8 || sizeof(void*) != 4 ? 1 : -1];
typedef char CAEPedAudioEntity_size_check[sizeof(CAEPedAudioEntity) == 0x15c || sizeof(void*) != 4 ? 1 : -1];

// Address alias for legacy destructor bodies; the vtable itself is emitted by CAEAudioEntity.
extern void* gAudioEntityVtable[]; // 0x8a3170
