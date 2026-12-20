#pragma once
// CHeli (vtable 0x8bcdc4, RTTI). Was local to Heli.cpp. Fields start at CAutomobile's end (+0x988); only what matched code
// reads is declared. Names after gta-reversed Heli.h, paired by offset; the search-light history extent comes from the
// ring shift in 0x6fb920 (six entries per axis, not three). No size check: vehicles live in 0x7e8..-sized pool slots.
#include "Automobile.h"
#include "Plane.h"
#include <stddef.h>

struct HeliSearchLight;

class CHeli : public CAutomobile {
public:
    // Static members: class and names from the Android symbols (addresses at the definitions).
    static bool bPoliceHelisAllowed; // 0x94b360
    static unsigned int NumberOfSearchLights; // 0xcb9044
    static unsigned int TestForNewRandomHelisTimer; // 0xcb9048
    static HeliSearchLight HeliSearchLights[4]; // 0xcb9050

    bool SetUpWheelColModel(CColModel* colModel);
    bool BurstTyre(int a0, int a1);
    void SetupDamageAfterLoad();
    CHeli(int model, unsigned int createdBy); // 0x6f8a10
    ~CHeli();                               // 0x6f8bf0
    using CEntity::RegisterReference;
    // the gHelis slots (CHeli*) hold the references; the same call as CEntity's, through the slot's address
    void RegisterReference(CHeli** slot) { CEntity::RegisterReference((CEntity**)slot); }
    virtual void PreRender();               // 0x6f9d40 (slot 17)
    virtual void Render();                  // 0x6f8cb0 (slot 18)
    virtual void ProcessControlInputs(int a0); // 0x6f9160 (slot 24)
    virtual void ProcessFlyingCarStuff();   // 0x6f9710 (slot 68)
    virtual void ProcessControl();          // 0x6fb920 (slot 11; was TC_6f8::Func_6fb920)
    virtual void BlowUpCar(CEntity* damager, bool noEffect); // 0x6fb5d0 (slot 42; was TC_6f8::Func_6fb5d0)
    virtual void Fix();                     // 0x6f8de0 (slot 56)
    CVector FindSwatPositionRelativeToHeli(int slot);          // 0x6f9080 the offset of rope slot 0..3 in the heli's frame (thiscall, this unused)
    unsigned char field_988; // +0x988 flags byte (|= 2 when the heli has a target entity, AircraftGeneration.cpp)
    char pad_989[0x98c - 0x989];
    float field_98c; // +0x98c set to +-field_a14 by 0x425020
    float field_990; // +0x990 set to -0.3f by 0x425020
    float field_994; // +0x994 set to +-1.0f by 0x425020 (by bit 0 of m_randomSeed)
    float m_fAccelerationBreakStatus; // +0x998 gta-reversed (paired by offset: its CHeli has a flags byte at +0x988)
    unsigned field_99c; // +0x99c (cleared by the ctor 0x6f8a10)
    float field_9a0; // +0x9a0 rotor angle (SetRotateZ of the first two hardpoint frames, 0x6f9d40; cleared by the ctor 0x6f8a10)
    float field_9a4; // +0x9a4 rotor angle (SetRotateX of the last two, 0x6f9d40; cleared by the ctor 0x6f8a10)
    float m_fMaxAltitude; // +0x9a8 gta-reversed; set by 0x6cff90 (the heli go-to call: car mission 0x14)
    float field_9ac;      // +0x9ac
    float m_fMinAltitude; // +0x9b0 gta-reversed; set by 0x6cff90
    float field_9b4;      // +0x9b4 a heading (gta-reversed CHeli field_9B4 "heading related"); read by 0x42c410
    unsigned char field_9b8; // +0x9b8 (cleared by the ctor 0x6f8a10)
    unsigned char field_9b9; // +0x9b9 (read by 0x6fb260, cleared by 0x6fb110)
    unsigned char field_9ba[4]; // +0x9ba (four bytes, cleared by the ctor 0x6f8a10)
    char pad_9be[2];
    float m_aSearchLightHistoryX[6]; // +0x9c0 (ring shifted once per second in 0x6fb920)
    float m_aSearchLightHistoryY[6]; // +0x9d8
    int m_nSearchLightTimer;         // +0x9f0
    float m_vecSearchLightTarget[3]; // +0x9f4 (interpolated from the history, 0x6fb920)
    float m_fSearchLightIntensity;   // +0xa00
    unsigned field_a04; // +0xa04 (cleared by the ctor 0x6f8a10)
    unsigned field_a08; // +0xa08 (the ctor stores gTimeMs here)
    class CFxSystem** m_ppGunflashFx;  // +0xa0c an fx system per slot (GetPlaneNumGuns slots), freed by ~CHeli and 0x70ecb0
    unsigned char m_nFiringMultiplier; // +0xa10 (0x70e250 writes it for vehicle subtype 3)
    unsigned char field_a11; // +0xa11 (flipped by ProcessControl, tested with the horn)
    char pad_a12[2];
    float field_a14; // +0xa14 (read by 0x425020)
};

// One queued search light (0x6f8e90 adds one, 0x6fc590 hands each to 0x6fa220); type name: Android HeliSearchLight; field names from gta-reversed tHeliLight
// (same size and field order; its m_vecUseless is the three 12-byte blocks +0x28/+0x34/+0x40 that 0x6fc590 passes on).
struct HeliSearchLight {
    CVector m_vecOrigin;    // +0x00
    CVector m_vecTarget;    // +0x0c
    float m_fTargetRadius;  // +0x18
    float m_fPower;         // +0x1c
    uintptr_t m_nCoronaIndex; // +0x20 an identity key (an address plus a slot)
    unsigned char field_24; // +0x24
    unsigned char m_bDrawShadow; // +0x25
    char pad_26[2];
    CVector m_vecUseless[3]; // +0x28
};
typedef char HeliSearchLight_size_check[sizeof(HeliSearchLight) == 0x4c || sizeof(void*) != 4 ? 1 : -1];
extern CHeli* gHelis[2];                // 0xcb903c the police / news helicopter that follows the player

// Script commands 0x724 and 0x780 (0x472860, 0x4708b0) set the minimum altitude of a heli or plane through one offset,
// with no type check. That works because both classes extend CAutomobile with fields of the same sizes up to it; this
// check keeps it true on every build.
typedef char CHeli_min_altitude_check[offsetof(CHeli, m_fMinAltitude) == offsetof(CPlane, m_minAltitude) ? 1 : -1];

// Helicopter AI steering (names after CCarCtrl in the Android sources); HeliAI.cpp and CarCtrl.cpp
void FlyAIHeliInCertainDirection(CHeli* heli, float orientation, float distance, char slowDownAtTarget); // 0x42b6c0
void FlyAIHeliToTarget_FixedOrientation(CHeli* heli, float orientation, CVector target, int slowDownAtTarget); // 0x425080
void SteerAIHeliTowardsTargetCoors(CHeli* heli); // 0x42c2f0
void GetAIHeliToFlyInDirection(CHeli* heli); // 0x42c410
void SteerAIHeliToFollowEntity(CHeli* heli); // 0x42c440
void SteerAIHeliAsPoliceHeli(CHeli* heli); // 0x42c820
void SteerAIHeliFlyingAwayFromPlayer(CVehicle* heli); // 0x42ca30
void SteerAIHeliToLand(CHeli* heli); // 0x42cad0
void SteerAIHeliToKeepEntityInView(CHeli* heli); // 0x42cc60
void FireHeliRocketsAtTarget(CHeli* heli, CEntity* target); // 0x42d070
void GetAIPlaneToDoDogFight(CHeli* plane); // 0x42b4a0 (typed CHeli here: the reconstruction reads heli fields)

// declared for the units that call them (tools/declhome.py --move)
class CPlayerPed;
CHeli* GenerateHeli(CPlayerPed* ped, bool police);           // 0x6fad60 creates a helicopter
int InitHelis();                                                                                                                                                           // 0x6f8e10
void Post_SearchLightCone();            // 0x6f8ff0
void Pre_SearchLightCone();            // 0x6f8f40
void SearchLightCone(uintptr_t, CVector, CVector, float, float, unsigned char, unsigned char, CVector*, CVector*, CVector*, unsigned int, float, float, float, float); // 0x6fa220 (cdecl; the vectors by value)
void SpecialHeliPreRender();                            // 0x6f9070
void SwitchPoliceHelis(bool a0);        // 0x6f9120 (Heli.cpp)
unsigned char TestSniperCollision(float* from, float* to); // 0x6fb110 (Heli.cpp: the segment against the two helicopter slots)
