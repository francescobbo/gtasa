#pragma once
// CAutomobile (split out of Placeable.h). Conventions: see Placeable.h.
// Method names without an address in them are from gta-reversed's CAutomobile, each matched by behaviour (its body against the asm at the address).
#include "Vehicle.h"
#include "Door.h"
#include "ColPoint.h"
#include "DamageMgr.h"
#include "Panel.h"

class CFire;
class CRepeatSector;
class CAutomobile : public CVehicle { // vtable 0x8bc49c
public:
    // Static members: class and names from the Android symbols (addresses at the definitions).
    static bool m_sAllTaxiLights; // 0xca8078

    CAutomobile(int model, int createdBy, bool setupSuspension);                                 // 0x6def80
    CPhysical* SpawnFlyingComponent(int node, int type);                                         // 0x6d6670
    CPhysical* DetachBonnet();                                                                   // 0x6d8450 (door 0, node 0x10)
    void SetAircraftHeading(float angle);                                                               // 0x6f8990 the matrix rows from a heading (used for the created heli and plane; defined in HandlingMgr.cpp on its own copy)
    void TellHeliToGoToCoors(float param_2, float param_3, float param_4, float param_5, float param_6); // 0x6cff90 the heli go-to call (car mission 0x14)
    void TellPlaneToGoToCoors(float param_2, float param_3, float param_4, float param_5, float param_6); // 0x6d0070 the plane go-to call (car mission 0x16)
    void FixTyre(int wheel);                                                                 // 0x6d12b0
    void ReduceHornCounter();                                                                // 0x6d05b0 decrements CVehicle's horn timer when nonzero
    bool GetAllWheelsOffGround();                                                                      // 0x6d0bc0 tests m_NumDriveWheelsOnGround for zero
    void FireTruckControl(CFire* fire);                                                                // 0x75bf90 fire truck / SWAT van water cannon turret (+0x94c/+0x950; a fire truck at a fire, 0x681d90) (gta-reversed, by behaviour)
    void PopBootUsingPhysics();                                                                          // 0x6d2210
    float GetCarRoll();                                                                         // 0x6d3e80
    float GetCarPitch();                                                                         // 0x6d3ef0
    void PopDoor(int node, int door, bool detach);                                           // 0x6dc560
    virtual ~CAutomobile();
    virtual void SetModelIndex(int id);                                                // 0x6d44b0
    virtual void ProcessControl();                                                     // 0x6dfe40 (name from behaviour)
    virtual void Teleport(CVector pos, char a3);                         // 0x6d7e60 (name from behaviour)
    virtual void PreRender();                                                          // 0x6d8e40 (name from behaviour)
    virtual void Render();                                                             // 0x6d0760 (name from behaviour)
    virtual int ProcessEntityCollision(CEntity* other, CColPoint* colPoints);                             // 0x6db560 (returns a count of col points, see 0x55de60) (name from behaviour)
    virtual void ProcessControlCollisionCheck(int a0);                                 // 0x6d05d0
    virtual void ProcessControlInputs(int a0);                                         // 0x6dbd20
    virtual void GetComponentWorldPosition(int component, CVector* out);               // 0x6cfe00
    virtual bool IsComponentPresent(int a0);                                           // 0x6cfe40
    virtual void OpenDoor(CPed* ped, int component, int door, float openRatio, bool playSound);                   // 0x6d4a20
    virtual float GetDooorAngleOpenRatioU32(int a0);                                   // 0x6d41c0
    virtual float GetDooorAngleOpenRatio(int a0);                                      // 0x6cfe60
    virtual bool IsDoorReadyU32(int a0);                                               // 0x6d4270
    virtual bool IsDoorReady(int a0);                                                  // 0x6cfe80
    virtual bool IsDoorFullyOpenU32(int a0);                                           // 0x6d4300
    virtual bool IsDoorFullyOpen(int a0);                                              // 0x6cfec0
    virtual bool IsDoorClosedU32(int a0);                                              // 0x6d4390
    virtual bool IsDoorClosed(int a0);                                                 // 0x6cff00
    virtual bool IsDoorMissingU32(int a0);                                             // 0x6d4420
    virtual bool IsDoorMissing(int a0);                                                // 0x6cff20
    virtual bool IsOpenTopCar();                                                       // 0x6cff40
    virtual void RemoveRefsToVehicle(CEntity* a0);                                          // 0x6d0c80
    virtual void BlowUpCar(CEntity* damager, bool noEffect);                                            // 0x6e1e50
    virtual void BlowUpCarCutSceneNoExtras(int a0, int a1, int a2, int a3);            // 0x6e22a0
    virtual bool SetUpWheelColModel(CColModel* colModel);                                           // 0x6d0cd0
    virtual bool BurstTyre(int a0, int a1);                                            // 0x6d0f80
    virtual bool IsRoomForPedToLeaveCar(int a0, int a1);                               // 0x6d15d0
    virtual void SetupSuspensionLines();                                               // 0x6d44d0
    virtual CVector* AddMovingCollisionSpeed(CVector* out, CVector* point);                          // 0x6cfae0
    virtual void Fix();                                                                // 0x6d1140
    virtual void SetupDamageAfterLoad();                                               // 0x6e2570
    virtual void DoBurstAndSoftGroundRatios();                                         // 0x6d2550
    virtual float GetHeightAboveRoad();                                                // 0x6d41b0
    virtual void PlayCarHorn();                                                        // 0x6d14e0
    virtual int GetNumContactWheels();                                                 // 0x6d41a0
    virtual void VehicleDamage(float impulse, unsigned short piece, CEntity* damager, CVector* position, CVector* normal, int weapon); // 0x6d5600
    virtual bool GetTowHitchPos(CVector* outPos, bool checkModelInfo, CVehicle* towedBy); // 0x6dd8f0
    virtual bool GetTowBarPos(CVector* outPos, bool checkModelInfo, CVehicle* towedBy);   // 0x6dd960
    virtual bool SetTowLink(CAutomobile* a0, int a1);                                           // 0x6e2a70
    virtual bool BreakTowLink();                                                       // 0x6d2150
    virtual float FindWheelWidth(int a0);                                              // 0x6d3f50
    virtual bool Save();                                                               // 0x5f04e0 save
    virtual bool Load();                                                               // 0x5ee450 load
    // Slots 66-70 follow the Android CAutomobile virtuals after Load.
    virtual bool ProcessAI(int* flags);                                                // 0x6e2e00 (ProcessControl returns when it does)
    virtual void ResetSuspension();                                                    // 0x6d06e0 the four wheels' suspension compression 1, counts and rotation 0, states 0 (gta-reversed name)
    virtual void ProcessFlyingCarStuff();                                              // 0x6d65d0
    virtual void DoHoverSuspensionRatios();                                            // 0x6d2340
    virtual void ProcessSuspension();                                                  // 0x6de250
    void PlayHornIfNecessary();                                                                // 0x6d15a0 slot 54 when +0x3db & 3 and not 0x450e40
    // called from ProcessControl (0x6dfe40)
    void HydraulicControl();                                                                                                                 // 0x6ce1a0 (gta-reversed, by behaviour)
    bool UpdateMovingCollision(float a0);                                                                                                         // 0x6cef60
    void ProcessAutoBusDoors();                                                                                                                 // 0x6d1620
    void BoostJumpControl();                                                                                                                 // 0x6d17f0
    void DoNitroEffect(float a0);                                                                                                         // 0x6d1950 nitro effects
    void NitrousControl(int a0);                                                                                                           // 0x6d1c20
    void TowTruckControl();                                                                                                                 // 0x6d1ea0
    void ProcessCarWheelPair(int a0, int a1, float steer, CVector* speeds, CVector* points, float traction, float accel, float brake, char a8); // 0x6d2c90 one axle
    bool IsInAir();                                                                                                                 // 0x6d4060
    void dmgDrawCarCollidingParticles(CVector* pos, float imp, int weapon);                                                                              // 0x6d4cc0
    void ProcessCarOnFireAndExplode(char a0);                                                                                                          // 0x6d5000
    void ProcessBuoyancy();                                                                                                                 // 0x6d6d70
    void ProcessBuoyancyInWater(CVector* point, CVector* force);                                                                             // the in-water part of 0x6d6d70 (no address of its own)
    void ProcessHarvester();                                                                                                                 // 0x6d77c0
    void ProcessSwingingDoor(int node, int door);                                                                                               // 0x6d7f30 a door of PreRender
    void UpdateWheelMatrix(int node, int a1);                                                                                                 // 0x6d84f0 a wheel of PreRender
    void TankControl();                                                                                                                 // 0x6dcef0
    void AutomobileSetup();                                                                                                             // 0x6ddb50 set down on the road
    // called from slot 66 (0x6e2e00)
    void DoSoftGroundResistance(int* flags);         // 0x6d2890
    void ScanForCrimes();                   // 0x6dc660
    short RcbanditCheck1CarWheels(CRepeatSector* list);        // 0x6e2640
    short RcbanditCheckHitWheels();                  // 0x6e2c30
    void SetRandomDamage(char a0);            // 0x6d0130
    void SetTotalDamage(char a0);            // 0x6d03f0
    void DebugCode();                   // 0x6d0bd0
    void FixDoor(int a0, int a1);     // 0x6d12d0
    void FixPanel(int a0, int a1);     // 0x6d13b0
    void CloseAllDoors();                   // 0x6d2270
    void MakeTyresMuddySectorList(CRepeatSector* a0);           // 0x6dc760
    void MakeTyresMuddy();                   // 0x6e28b0
    void BlowUpCarsInPath();                   // 0x6dd820
    void PopBoot();                   // 0x6de070
    void CloseBoot();                   // 0x6de170
    void DoHeliDustEffect(float a0, float a1); // 0x6deb10
    void SetBumperDamage(int a0, char a1);    // 0x6df8c0
    void PopPanel(int node, unsigned int component, char spawn); // 0x6dc5f0 a component off: flying part, damage state 3, 0x70c870
    void SetPanelDamage(int a0, char a1);    // 0x6df9f0
    void SetDoorDamage(int a0, char a1);    // 0x6dfb70

    float GetMovingCollisionOffset();                     // 0x6cfd20
    void SetupModelNodes();                      // 0x6ce140 clears the 25 component dwords at +0x648, then fills them from the clump (Entity/Vehicle/AutomobileHydraulics.cpp)
    void SetHeliOrientation(float a0);              // 0x6d0050
    void ClearHeliOrientation();                      // 0x6d0060
    void CustomCarPlate_BeforeRenderingStart(class CVehicleModelInfo* model); // 0x6d0b50 (name from gta-reversed by behaviour: puts the custom plate texture on the plate material (+0x24), saves the old one; SetupRender 0x710560 passes the model info)
    void CustomCarPlate_AfterRenderingStop(class CVehicleModelInfo* model); // 0x6d0b80 (name from gta-reversed by behaviour: puts the saved texture back on the plate material (+0x24) and destroys it; ecx unused)
    void SetTaxiLight(char a0);               // 0x6d14b0 sets m_autoFlags bit 0
    void SetBusDoorTimer(int a0, char a1);       // 0x6d15e0 bus door timers (+0x870, +0x874)
    void StopNitroEffect();                      // 0x6d1be0 nitro effects (m_exhaustNitroFxSystem) killed
    int DeadReturnThirdArg(int a0, int a1, int a2); // 0x6d2200
    CDamageManager m_damageManager;          // +0x5a0 saved by 0x5f04e0 / 0x5ee450 as 0x18 bytes
    CDoor m_doors[6];                  // +0x5b8 gta-reversed
    struct RwFrame* m_aCarNodes[25];         // +0x648 RwFrame* per car node, gta-reversed eCarNodes: 12 front bumper (+0x678),
                                             // 13 rear bumper (+0x67c), 21 misc B (+0x69c; model 0x220: the ped attached follows its LTM, 0x5fbad0)
    CPanel m_panels[3]; // +0x6ac bouncing panels, stride 0x20 (name from gta-reversed's CBouncingPanel m_panels[3]; 0x6f6470 is its Set)
    CDoor m_swingingChassis; // +0x70c gta-reversed (paired by offset: its CDoor ends at m_wheelColPoint +0x724); scripts treat it as door 6
    // +0x724..+0x988: names from gta-reversed's CAutomobile, paired by offset (both 0x988 bytes; its offsets
    // computed from its declarations, checked against its comments at 0x724, 0x7e4, 0x810, 0x868, 0x888, 0x964)
    CColPoint m_wheelColPoint[4];                // +0x724
    float m_fWheelsSuspensionCompression[4];     // +0x7d4 1: fully relaxed
    float m_fWheelsSuspensionCompressionPrev[4]; // +0x7e4
    float m_WheelCounts[4];                      // +0x7f4
    float m_fBrakeCount;                         // +0x804
    float m_fIntertiaValue1;                     // +0x808
    float m_fIntertiaValue2;                     // +0x80c
    int m_wheelSkidmarkType[4];                  // +0x810
    char m_wheelSkidmarkBloodState[4];           // +0x820
    char m_wheelSkidmarkMuddy[4];                // +0x824
    float m_wheelRotation[4];                    // +0x828
    float m_wheelPosition[4];                    // +0x838 per wheel (CMonsterTruck) (gta-reversed m_wheelPosition)
    float m_wheelSpeed[4];                       // +0x848
    float m_fWheelBurnoutSpeed[4];               // +0x858
    unsigned char m_autoFlags;                   // +0x868 gta-reversed autoFlags (bit 6: bIsBoggedDownInSand)
    char pad_869;
    unsigned short m_doingBurnout;            // +0x86a gta-reversed bool m_bDoingBurnout; ProcessControl clears 16 bits
    unsigned short m_wMiscComponentAngle;     // +0x86c
    unsigned short m_wMiscComponentAnglePrev; // +0x86e
    unsigned m_nBusDoorTimerEnd;              // +0x870
    int m_nBusDoorTimerStart;                 // +0x874
    float m_aSuspensionSpringLength[4];       // +0x878
    float m_aSuspensionLineLength[4];         // +0x888 per wheel (CMonsterTruck) (gta-reversed m_aSuspensionLineLength)
    float m_fFrontHeightAboveRoad;            // +0x898
    float m_fRearHeightAboveRoad;             // +0x89c
    float m_fCarTraction;                     // +0x8a0
    float m_fTireTemperature;                 // +0x8a4
    float m_fAircraftGoToHeading; // +0x8a8 heading saved by TellHeli/TellPlaneToGoToCoors (0 = not set yet); name unknown (gta-reversed, by use)
    float m_fRotationBalance; // +0x8ac float, cleared with field_8a8 in the ctor path; read by Heli.cpp at 0x8ac (gta-reversed, by use)
    float m_PrevSpeed; // +0x8b0, audio speed history; reference name
    CVector m_moveForce;   // +0x8b4 (gta-reversed m_moveForce, same offset; ProcessControl stores move speed + turn speed here)
    CVector m_turnForce;   // +0x8c0 (gta-reversed m_turnForce, same offset)
    float DoorRotation[6]; // +0x8cc (gta-reversed DoorRotation, same offset; the ctor fills it with random values)
    float m_fBurnTimer;    // +0x8e4 (gta-reversed m_fBurnTimer, same offset; fire timer, the fire particle starts above 2500)
    CEntity* m_apWheelCollisionEntity[4]; // +0x8e8 an entity per wheel (0x413790 looks one up) (gta-reversed m_apWheelCollisionEntity)
    CVector m_vWheelCollisionPos[4];      // +0x8f8
    CEntity* field_928;                   // +0x928 an entity (BlowUpCar/AddExplosion owner)
    char pad_92c[0x18]; // +0x92c
    float LeftDoorOpenForDriveBys;    // +0x944 zeroed by the CAutomobile ctor (no name proved) (gta-reversed, by use)
    float RightDoorOpenForDriveBys;    // +0x948 zeroed by the CAutomobile ctor (no name proved) (gta-reversed, by use)
    float m_fDoomVerticalRotation; // +0x94c
    float m_fDoomHorizontalRotation; // +0x950 gta-reversed (same offset and name; by use: the ctor sets 0.05f)
    float m_fForcedOrientation;      // +0x954 (gta-reversed m_fForcedOrientation; by use: the ctor sets -1.0f, the cancel value)
    float m_fPropRotate;             // +0x958 gta-reversed (same offset and name; by use: the ZR-350 pop-up light angle in 0x71be90, the trailer prop)
    float field_95c;                 // +0x95c (gta-reversed m_fCumulativeDamage)
    union {
        struct {
            unsigned char m_nNumContactWheels;      // +0x960 (0x4b7910, like CBike +0x804) (gta-reversed m_nNumContactWheels)
            unsigned char m_NumDriveWheelsOnGround; // +0x961
        };
        short m_wheelCountPair; // +0x960 both counts, cleared together by ProcessControl
    };
    unsigned char m_NumDriveWheelsOnGroundLastFrame; // +0x962
    char pad_963;
    float m_GasPedalAudioRevs;                 // +0x964
    int m_WheelStates[4];                      // +0x968
    struct CFxSystem* m_exhaustNitroFxSystem[2]; // +0x978
    unsigned char m_harvesterParticleCounter;  // +0x980
    unsigned char m_fireParticleCounter;       // +0x981
    char pad_982[2];                           // +0x982
    float m_heliDustFxTimeConst;               // +0x984 (gta-reversed name; by use in 0x6deb10: SetConstTime of the heli_dust fx, zeroed when it is killed)
};
typedef char CAutomobile_size_check[sizeof(CAutomobile) == 0x988 || sizeof(void*) != 4 ? 1 : -1]; // CHeli / CPlane / CQuadBike / CMonsterTruck / CTrailer fields start at +0x988

// Defined in AutomobileHydraulics.cpp
struct RwObject;
RwObject* FindRenderableComponentAtomic(RwObject* atomic, void* out); // 0x6ce120 (callback for 0x825a10)
extern short DEFAULT_COLLISION_EXTENDLIMIT; // 0x94a404
