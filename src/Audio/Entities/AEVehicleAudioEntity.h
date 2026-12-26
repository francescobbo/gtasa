#pragma once
#include "AESound.h"
#include "Transmission.h"
#include "AEAudioEntity.h"
#include "AETwinLoopSoundEntity.h"
#include "AEVehicleAudioSettings.h"
#include "AEVehicleAudioParams.h"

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
    ~CAEVehicleAudioEntity();                                          // 0x70a840 (Terminate if initialised, the twin loop at +0x184, the base's; VehicleRender.cpp)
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
    tVehicleAudioSettings m_AuSettings; // +0x80
    char m_IsInitialised;               // +0xa4
    char m_IsPlayerDriver;              // +0xa5
    char m_IsPlayerPassenger;           // +0xa6
    char m_IsPlayerDriverAboutToExit;   // +0xa7
    char m_IsWreckedVehicle;            // +0xa8
    char m_State;                       // +0xa9
    unsigned char m_AuGear;             // +0xaa
    float m_CrzCount;    // +0xac
    char m_IsSingleGear; // +0xb0
    short m_RainDropCounter; // +0xb2
    short m_StalledCount;    // +0xb4
    unsigned m_SwapStalledTime;  // +0xb8
    char m_IsSilentStalled;      // +0xbc
    char m_IsHelicopterDisabled; // +0xbd
    char m_IsHornOn;             // +0xbe
    char m_IsSirenOn;            // +0xbf
    char m_IsFastSirenOn;        // +0xc0
    float m_HornVolume; // +0xc4
    char m_HasSiren;    // +0xc8
    unsigned m_TimeSplashLastTriggered;   // +0xcc
    unsigned m_TimeBeforeAllowAccelerate; // +0xd0
    unsigned m_TimeBeforeAllowCruise;     // +0xd4
    float m_EventVolume;                  // +0xd8
    short m_DummyEngineBank;              // +0xdc
    short m_PlayerEngineBank;             // +0xde
    short m_DummySlot;                    // +0xe0
    struct tEngineSound {
        short EngineSoundType; // +0x0, initialised by a WORD store in v3.0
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
    CAESound* m_RoadNoiseSound; // +0x160
    short m_FlatTireSoundType;  // +0x164
    CAESound* m_FlatTireSound;    // +0x168
    short m_ReverseGearSoundType; // +0x16c
    CAESound* m_ReverseGearSound; // +0x170
    short m_HornSoundType;        // +0x174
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
    float m_CurrentNitroRatio; // +0x248
};
typedef char CAEVehicleAudioEntity_size_check[sizeof(CAEVehicleAudioEntity) == 0x24c || sizeof(void*) != 4 ? 1 : -1];
typedef char VehicleEngineSound_size_check[sizeof(CAEVehicleAudioEntity::tEngineSound) == 8 || sizeof(void*) != 4 ? 1 : -1];
