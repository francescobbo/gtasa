#pragma once
// CPlane (vtable 0x8bd0bc, RTTI). Was local to Plane.cpp. Fields start at CAutomobile's end (+0x988); only what matched code
// reads is declared. Names after gta-reversed Plane.h, paired by offset. No size check: vehicles live in pool slots.
#include "Automobile.h"

class CFxSystem;

class CPlane : public CAutomobile {
public:
    // Static members: class and names from the Android symbols (addresses at the definitions).
    static bool GenPlane_Active; // 0x94b3e8
    static float ANDROM_COL_ANGLE_MULT; // 0x94b3ec
    static short HARRIER_NOZZLE_ROTATE_LIMIT; // 0x94b3f0
    static short HARRIER_NOZZLE_SWITCH_LIMIT; // 0x94b3f4
    static float PLANE_MIN_PROP_SPEED; // 0x94b3f8
    static float PLANE_STD_PROP_SPEED; // 0x94b3fc
    static float PLANE_MAX_PROP_SPEED; // 0x94b400
    static float PLANE_ROC_PROP_SPEED; // 0x94b404
    static int GenPlane_ModelIndex; // 0xcb9184
    static int GenPlane_Status; // 0xcb9188
    static unsigned int GenPlane_LastTimeGenerated; // 0xcb918c

    CPlane(int model, int createdBy); // 0x6fdb00
    ~CPlane();                        // 0x6fde50
    virtual void ProcessControl();    // 0x6fdf40 (slot 10)
    virtual void PreRender();         // 0x6fe1c0 (slot 17)
    bool SetUpWheelColModel(CColModel* colModel);
    bool BurstTyre(int a0, int a1);
    void SetupDamageAfterLoad();
    virtual void BlowUpCar(CEntity* damager, bool noEffect); // 0x701bb0 (slot 41)
    virtual void ProcessControlInputs(int a0);                                  // 0x6ffb80 (slot 24)
    virtual void ProcessFlyingCarStuff();                                       // 0x700590 (slot 68)
    virtual void VehicleDamage(float impulse, unsigned short piece, CEntity* damager, CVector* position, CVector* normal, int weapon); // 0x701310 (slot 56)
    void Render();
    void Fix();                                              // 0x6ff950 (vtable slot 50; the CAutomobile one is 0x6d1140)
    void OpenDoor(CPed* ped, int component, int door, float openRatio, bool playSound); // 0x6ffa40 (slot 27: calls CAutomobile's 0x6d4a20)
    void IsAlreadyFlying();                                      // 0x6ff930 (sets field_9c0 = gTimeMs - 20000) (gta-reversed, by behaviour)
    void SetGearUp();                                      // 0x6ff9d0 (landing gear up; wheel bytes; m_airResistance from the handling) (gta-reversed, by behaviour)
    void SetGearDown();                                      // 0x6ffa10 (landing gear down; the same as 0x6ff9d0 with 0) (gta-reversed, by behaviour)
    float m_fLeftRightSkid;                                  // +0x988 gta-reversed (paired by offset); audio ProcessDummyHovercraft reads it (Vortex)
    float field_98c; // +0x98c: set to -0.3f by 0x424fb0
    float field_990;  // +0x990: set to +-1.0f by 0x424fb0 (by bit 0 of m_randomSeed)
    float m_fAccelerationBreakStatus; // +0x994 gta-reversed (paired by offset); Vortex tests in CAutomobile::ProcessControl, and subtype 4 in 0x6cd..
    float field_998;              // +0x998 copied to +0x994 by 0x424610
    float field_99c;              // +0x99c (read and written by 0x424610)
    unsigned m_StallCounter;      // +0x9a0 (0x70ad60 adds to it)
    float m_planeCreationHeading; // +0x9a4 gta-reversed; AutomobileSetup stores atan2 of the up vector for subtype 4
    float m_maxAltitude;          // +0x9a8 gta-reversed; set by 0x6d0070 (the plane go-to call: car mission 0x16)
    float field_9ac;              // +0x9ac
    float m_minAltitude;          // +0x9b0 gta-reversed; set by 0x6d0070
    float field_9b4;              // +0x9b4 (read by 0x424610)
    float field_9b8;              // +0x9b8 (written and read by 0x424610)
    float field_9bc;              // +0x9bc (read and written by 0x424610)
    int m_nStartedFlyingTime;                     // +0x9c0 (0x6ff930 writes it)
    float m_fPropSpeed;                // +0x9c4 (audio: ProcessPlayerProp, ProcessDummyJet ...)
    float field_9c8;                   // +0x9c8
    float m_LandingGearAngle;          // +0x9cc 1.0 = fully up
    int m_planeDamageWave;             // +0x9d0
    CFxSystem** m_pGunParticles;       // +0x9d4 an fx system per slot (GetPlaneNumGuns slots), killed by ~CPlane and 0x70ecb0
    unsigned char m_nFiringMultiplier; // +0x9d8 (0x70e250 writes it for vehicle subtype 4)
    char pad_9d9[3];
    unsigned m_FireMissilePressedTime;  // +0x9dc
    CEntity* m_LastMissileTarget;       // +0x9e0 (gta-reversed, by behaviour: CEntity*)
    unsigned m_LastHSMissileStruct;     // +0x9e4 bit 31: LOS flag, bits 0..30: LOS time
    CFxSystem* m_apJettrusParticles[4]; // +0x9e8 killed by ~CPlane
    CFxSystem* m_pSmokeParticle;        // +0x9f8
    int field_9fc;                      // +0x9fc counted down by the frame time in ProcessControl; below 1 kills m_pSmokeParticle
    unsigned char field_a00;            // +0xa00 a flag byte: 0x6fdf40 toggles it, 0x701bb0 clears it, the ctor clears it
};

// Plane AI (names after CCarCtrl in the Android sources)
void FlyAIPlaneInCertainDirection(CVehicle* plane); // 0x424610
void TestWhetherToFirePlaneGuns(CVehicle* plane, CEntity* target); // 0x42b0f0
void PossiblyFireHSMissile(CVehicle* plane, CEntity* target); // 0x42b1d0

// declared for the units that call them (tools/declhome.py --move)
void InitPlaneGenerationAndRemoval();                        // 0x6ffb30
void SwitchAmbientPlanes(bool on);                                  // 0x701af0
