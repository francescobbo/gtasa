#pragma once
#include "AEVehicleAudioEntity.h"
#include <stddef.h>
// CVehicle (split out of Placeable.h). Conventions: see Placeable.h.
// Method names from gta-reversed where behaviour and neighbours agree (the door/window flag setters, upgrades,
// passenger and driver handling, IsUpsideDown, IsOnItsSide, CarHasRoof, IsLawEnforcementVehicle, ActivateBomb, ...).
#include "Physical.h"
#include "HandlingData.h"
#include "AutoPilot.h"
#include "StoredCollPoly.h"
#include "VehicleModelInfo.h" // CVehicleStructure::Upgrade (CreateUpgradeAtomic)
void VehicleDelete(void* p); // 0x71d2e0 (the vehicle pool's delete)

class CAutomobile;
class CBaseModelInfo;
class CColModel;
struct RwFrame;
struct RpAtomic;
struct RwTexture;
class CVehicle : public CPhysical { // vtable 0x8bd82c
public:
    // Static members: class and names from the Android symbols (addresses at the definitions).
    static float WHEELSPIN_TARGET_RATE; // 0x94b9d8
    static float WHEELSPIN_INAIR_TARGET_RATE; // 0x94b9dc
    static float WHEELSPIN_RISE_RATE; // 0x94b9e0
    static float WHEELSPIN_FALL_RATE; // 0x94b9e4
    static float m_fAirResistanceMult; // 0x94b9e8
    static float ms_fRailTrackResistance; // 0x94b9ec
    static float m_aSpecialHydraulicData[4][10]; // 0xcb9230
    static bool bDisableRemoteDetonation; // 0xcb92d0
    static bool bDisableRemoteDetonationOnContact; // 0xcb92d1
    static bool m_bEnableMouseFlying; // 0xcb92d3
    static int m_nLastControlInput; // 0xcb92d4
    static char m_bEnableMouseSteering; // 0xcb92d2
    static CVehicle* m_aSpecialColVehicle[4]; // 0xcb92d8 vehicles with their own col model copy
    static CColModel m_aSpecialColModel[4]; // 0xcb9338 per-vehicle col models (index at vehicle +0x48b)
    static char ms_forceVehicleLightsOff; // 0xcb92e8
    static bool s_bPlaneGunsEjectShellCasings; // 0xcb92e9

    float GetGasPedal() const { return m_gasPedal; }

    // the slots that hold a registered vehicle (CPlayerInfo::m_pRemoteVehicle ...) are CVehicle*: the same calls as CEntity's, through the slot's address
    using CEntity::RegisterReference;
    using CEntity::CleanUpOldReference;
    void RegisterReference(CVehicle** slot) { CEntity::RegisterReference((CEntity**)slot); }
    void CleanUpOldReference(CVehicle** slot) { CEntity::CleanUpOldReference((CEntity**)slot); }
    static void* operator new(size_t size);                                                       // 0x71d270 the vehicle pool, next free slot
    static void* operator new(size_t size, int handle);                                             // 0x71d280 the vehicle pool slot of a handle
    static void operator delete(void* p) { VehicleDelete(p); }                               // vehicle pool (also reached by every deleting dtor of the vehicle classes)
    void ClearVehicleTexture();                                                              // 0x70b120
    bool DeadCode_70c5a0();                                                                              // 0x70c5a0 returns true
    bool DriverMatchesModel(int model);                                                      // 0x70bcf0
    bool CanDoorsBeDamaged();                                                                             // 0x70bf10
    bool CarHasRoof();                                                                             // 0x70c730
    void RemoveUpgrade(int upgradeId);                                                              // 0x70d7d0 (name from gta-reversed; include/Bike.h declares it a second time)
    int GetSpareHasslePosId();                                                                      // 0x70dd10
    void SetHasslePosId(int index, bool enable);                                                       // 0x70dd60
    int GetPlaneNumGuns();                                                                              // 0x70e170
    void SetComponentVisibility(void* frame, int variant);                                                     // 0x70c870
    void SetRopeType(unsigned char value);                                                          // 0x70dd90 (name from the field it sets, gta-reversed m_ropeType)
    void DefuseBomb();                                                                             // 0x70deb0
    void ReleasePickedUpEntityWithWinch();                                                                             // 0x70def0 (gta-reversed, by behaviour)
    void PickUpEntityWithWinch(CEntity* entity); // 0x70df10 (this: the record for key this + 0x1d, handed the entity) (gta-reversed, by behaviour)
    CEntity* QueryPickedUpEntityWithWinch();                                                                         // 0x70df40 (gta-reversed, by behaviour)
    void SetRopeHeightForHeli(float value);                                                                  // 0x70df80 (gta-reversed, by behaviour)
    float GetPlaneGunsAutoAimAngle();                                                                            // 0x70e070 (gta-reversed, by behaviour)
    bool PassengerMatchesModel(int model);                                                   // 0x70bc90
    CVehicle(unsigned char createdBy);                                                              // 0x710170
    bool ApplyPedBoardingForce(CPed* p);                                                                      // 0x70b3a0
    bool ApplyPedBoardingForceAtSeat(CPed* p, unsigned char seat);                                                  // 0x70b4e0
    void ClearGettingInFlags(unsigned char n);                                                              // 0x70d1d0
    void SetDriver(CPed* p);                                                                      // 0x70b6c0
    bool IsLawEnforcementVehicle();                                                                             // 0x70c4c0
    void ActivateBomb();                                                                             // 0x70c650 the +0x4a8 alarm / lock state step ("GA_12" garage message)
    bool CanBeDriven();                                                                             // 0x70f710
    bool IsUpsideDown();                                                                             // 0x70be30
    bool IsStillAndNotOnItsSide();                                                                           // 0x70bf30 returns AL as 0/1
    void ProcessCarAlarm();                                                                         // 0x70c310
    void ProcessSirenAndHorn(bool enabled);                                                         // 0x71ab90
    void KillPedsInVehicle();                                                                             // 0x70bd20 (Boat's call on this; Bike, Heli, Plane declare it too)
    void KillPedsGettingInVehicle();                                                                // 0x712320 peds walking up to enter this vehicle (tasks 0x2bc / 0x2bd) get a damage event 0x33; name from gta-reversed CVehicle::KillPedsGettingInVehicle (same pool loop); defined as DraftFunc_70ad60_712320 in Vehicle.cpp
    void SetComponentRotation(RwFrame* frame, int axis, float angle, bool a3);                                // 0x715b80 receives vehicle component frames
    void ProcessDelayedExplosion();                                                                 // 0x70b320 (name from Bike.h; CVehicle member: bomb timer +0x4de)
    void UpdateClumpAlpha();                                                                        // 0x70cb20
    void UpdatePassengerList();                                                                             // 0x70cb80
    int HasActiveAlarm();                                                                           // 0x5005e0
    float ProcessWheelRotation(int type, CVector* a, CVector* b, float c);                                   // 0x70b200 (from Automobile.cpp) (gta-reversed, by behaviour)
    int AddSingleWheelParticles(int a0, int dmgState, float a2, float speed, void* colPoint, CVector* pos, float side, int wheel, int a8, char* a9, int state); // 0x718b30 a wheel's skid marks / smoke (from Automobile.cpp)
    void AddWaterSplashParticles();                                                                             // 0x7181a0 (from Automobile.cpp)
    void AddExhaustParticles();                                                                             // 0x718490 (from Automobile.cpp)
    void AddDamagedVehicleParticles();                                                                             // 0x70cc20 (from Automobile.cpp)
    bool DoHeadLightEffect(int index, CMatrix* matrix, bool right, bool disabled);                             // 0x71ada0 (was declared on CBike)
    void DoHeadLightReflectionSingle(CMatrix* matrix, bool right);                                             // 0x71b7b0 (was declared on CBike)
    void DoHeadLightReflectionTwin(CMatrix* matrix);                                                           // 0x71b9c0 (was declared on CBike)
    void DoHeadLightReflection(CMatrix* matrix, unsigned char mode, bool left, bool right);                    // 0x71bb30 (was declared on CBike)
    bool DoTailLightEffect(int index, CMatrix* matrix, bool right, bool disabled, unsigned mode, bool lights); // 0x71bb90 (was declared on CBike)
    void DoVehicleLights(CMatrix* matrix, unsigned mode);                                         // 0x71be90 (from Automobile.cpp; defined in Vehicle.cpp)
    bool IsHandbrakeOn();                                                                           // 0x5005a0
    bool UsesSiren();                                                                               // 0x7124a0
    bool IsOnItsSide();                                                                             // 0x70be70
    float GetF2ndSteerAngle();                                                                            // 0x6cdec0 gets m_f2ndSteerAngle (next to the setter, no caller)
    void SetF2ndSteerAngle(float a0);                                                                   // 0x6cdeb0 sets m_f2ndSteerAngle (out-of-line inline setter, no caller)
    bool HasCarStoppedBecauseOfLight();                                                                             // 0x450e40
    int GetVehicleAppearance();                                                                              // 0x70b040
    void FlyingControl(int a0, float a1, float a2, float a3, float a4);                               // 0x712740
    void UpdateComponentTilt(RwFrame* frame, float heightA, float heightB, CVector anchor, bool flip); // 0x715cf0
    virtual ~CVehicle();
    virtual void SetModelIndex(int id);                                             // 0x710b50
    virtual void DeleteRwObject();                                                  // 0x7104a0
    virtual void GetCollisionFlags(CEntity* other, bool otherTouchable, char* skip, char* skipOther, char* flag4, char* noResponse); // 0x7106a0 (name from behaviour)
    virtual unsigned char GetCollisionSubSteps(char* movesUnderOneBox, char* movesOneToTwoBoxes);                     // 0x70ad60 (name from behaviour)
    virtual void PreRender();                                                       // 0x7104f0 (name from behaviour)
    virtual void Render();                                                          // 0x70ad10 (name from behaviour)
    virtual bool SetupLighting();                                                   // 0x56a020 (name from behaviour)
    virtual void RemoveLighting(int a0);                                            // 0x569410 (name from behaviour)
    virtual void MarkForRemoval();                                                  // 0x6d4190 (name from behaviour)
    // Slots 23..65: names from gta-reversed, paired by vtable slot (its CVehicle declares the same 43 virtuals in this
    // order; checked against the slots we had named from behaviour and the constant-returning bodies). Types are ours.
    virtual void ProcessControlCollisionCheck(int a0);                                          // 0x6f1060
    virtual void ProcessControlInputs(int a0);                                                  // 0x705740
    virtual void GetComponentWorldPosition(int component, CVector* out);                        // 0x705750
    virtual bool IsComponentPresent(int a0);                                                    // 0x705760
    virtual void OpenDoor(CPed* ped, int component, int door, float openRatio, bool playSound);                            // 0x6e3f60
    virtual void ProcessOpenDoor(CPed* a0, int a1, int a2, int a3, float a4);                     // 0x70fa00
    virtual float GetDooorAngleOpenRatioU32(int a0);                                            // 0x6e3f70
    virtual float GetDooorAngleOpenRatio(int doorId);                                               // 0x70f9f0
    virtual bool IsDoorReadyU32(int a0);                                                        // 0x6f10b0
    virtual bool IsDoorReady(int a0);                                                           // 0x6f1070
    virtual bool IsDoorFullyOpenU32(int a0);                                                    // 0x6f10c0
    virtual bool IsDoorFullyOpen(int a0);                                                       // 0x6f1080
    virtual bool IsDoorClosedU32(int a0);                                                       // 0x6f10d0
    virtual bool IsDoorClosed(int a0);                                                          // 0x6f1090
    virtual bool IsDoorMissingU32(int a0);                                                      // 0x6f10e0
    virtual bool IsDoorMissing(int a0);                                                         // 0x6f10a0
    virtual bool IsOpenTopCar();                                                                // 0x6e3f80
    virtual void RemoveRefsToVehicle(CEntity* a0);                                                   // 0x6f10f0
    virtual void BlowUpCar(CEntity* damager, bool noEffect);                                                     // 0x705770
    virtual void BlowUpCarCutSceneNoExtras(int a0, int a1, int a2, int a3);                     // 0x6e3f90
    virtual bool SetUpWheelColModel(CColModel* colModel);                                                    // 0x6f1100
    virtual bool BurstTyre(int a0, int a1);                                                     // 0x6f1110
    virtual bool IsRoomForPedToLeaveCar(int a0, int a1);                                        // 0x6f1120
    virtual void ProcessDrivingAnims(CPed* ped, unsigned char playRadioAnim);                                           // 0x719710
    virtual void* GetRideAnimData();                                                            // 0x6d4180
    virtual void SetupSuspensionLines();                                                        // 0x6f1130
    virtual CVector* AddMovingCollisionSpeed(CVector* out, CVector* point);                                   // 0x6e3fa0
    virtual void Fix();                                                                         // 0x6f1140
    virtual void SetupDamageAfterLoad();                                                        // 0x6f1150
    virtual void DoBurstAndSoftGroundRatios();                                                  // 0x6f1160
    virtual float GetHeightAboveRoad();                                                         // 0x6f21c0
    virtual void PlayCarHorn();                                                                 // 0x6f1170
    virtual int GetNumContactWheels();                                                          // 0x6f1180
    virtual void VehicleDamage(float impulse, unsigned short piece, CEntity* damager, CVector* position, CVector* normal, int weapon); // 0x6f1190 (types from CAutomobile::VehicleDamage's use and gta-reversed)
    virtual bool CanPedStepOutCar(int a0);                                                      // 0x70bff0 (returns al)
    virtual bool CanPedJumpOutCar(CPed* ped);                                                      // 0x70c130 (returns al)
    virtual bool GetTowHitchPos(CVector* outPos, bool checkModelInfo, CVehicle* towedBy);       // 0x719df0 (returns al; argument types from the overrides' asm and gta-reversed)
    virtual bool GetTowBarPos(CVector* outPos, bool checkModelInfo, CVehicle* towedBy);         // 0x719e60 (returns al)
    virtual bool SetTowLink(CAutomobile* a0, int a1);                                                    // 0x6e3fc0
    virtual bool BreakTowLink();                                                                // 0x6e3fd0
    virtual float FindWheelWidth(int a0);                                                       // 0x70dfb0
    virtual bool Save();                                                                        // 0x5f0470 save
    virtual bool Load();                                                                        // 0x5ee3e0 load
    void RemovePassenger(CPed* ped);                                                            // 0x70b630  (from TheScripts.cpp)
    void RemoveDriver(int a);                                                                    // 0x70b9a0  (from TheScripts.cpp)
    void ChangeLawEnforcerState(int a);                                                                    // 0x70c480  (from TheScripts.cpp)
    int AddVehicleUpgrade(int a);                                                                     // 0x71d740  (from Entity/Vehicle/CarRoadLinks.cpp) returns the replaced upgrade (the eax it leaves; the script 0x6e7 stores it)
    int GetRemapIndex();                                                                        // 0x70a9c0  (from PathFind.cpp)
    void SetRemap(int a);                                                                    // 0x70aa60  (from PathFind.cpp) (gta-reversed, by behaviour)
    void SetRemapTexDictionary(int a);                                                                    // 0x70aa10  (from Entity/Vehicle/VehicleRender.cpp) (gta-reversed, by behaviour)
    char CanBeDeleted();                                                                        // 0x70b150  (from TheScripts.cpp)
    bool CustomCarPlate_TextureCreate(CBaseModelInfo* modelInfo);                                                          // 0x70b0a0  (from Vehicle.cpp) (gta-reversed, by behaviour)
    void RemoveAllUpgrades();                                                                         // 0x70dcb0  (from Vehicle.cpp) (gta-reversed, by behaviour)
    void UpdatePreviousDriver();                                                                // 0x70c6d0
    void SetupRender();                                                                        // 0x710560  (from Vehicle.cpp) (gta-reversed, by behaviour)
    void ProcessWheel(CVector* fwd, CVector* right, CVector* speed, CVector* point, int numWheels, float thrust, float brake, float adhesion, unsigned char wheel, float* unused, int* state, short surface); // 0x710d00  (from Vehicle.cpp) (gta-reversed, by behaviour)
    void ProcessBikeWheel(CVector* fwd, CVector* right, CVector* speed, CVector* point, int numWheels, float thrust, float brake, float adhesion, float sideGrip, char flag, float* rotationSpeed, int* state, int wheelMode, short surface); // 0x711490  (from Vehicle.cpp)
    void UpdateDirt(void* point);                                                               // 0x70cd90  (from Vehicle.cpp)
    int AddSurfaceParticles(void* point, int slow, int force, bool wet);                        // 0x70cf00  (from Vehicle.cpp)
    void PreRenderOccupants();                                                                  // 0x70e020  (from Vehicle.cpp)
    void RenderDriverAndPassengers();                                                                         // 0x70dfc0  (from Vehicle.cpp) (gta-reversed, by behaviour)
    bool GetVehicleLightsStatus();                                                                         // 0x70f900  (from Vehicle.cpp)
    int GetDirtLevel();                                                                          // 0x70a8b0 (no caller: m_fDirtLevel truncated, & 0xf)
    void SetDirtLevel(float v);                                                                  // 0x449f00 (no caller: sets m_fDirtLevel)
    char CanPedOpenLocks(CPed* ped);                                                                // 0x70bec0 (unwritten)  (from CarEnterExit.cpp)
    bool SetVehicleUpgradeFlags(unsigned model, int slot, int* replaced);                                  // 0x70d270  (from Vehicle.cpp)
    RpAtomic* CreateUpgradeAtomic(CBaseModelInfo* model, CVehicleStructure::Upgrade* attachment, RwFrame* parent, bool damaged);               // 0x70d6c0  (from Vehicle.cpp)
    RpAtomic* CreateReplacementAtomic(CBaseModelInfo* model, RwFrame* parent, unsigned flags, bool damaged, bool keepFrame); // 0x70d8a0  (from Vehicle.cpp)
    void AddReplacementUpgrade(int model, int node);                                                      // 0x70d9c0  (from Vehicle.cpp)
    void AddUpgrade(int model, int node);                                                      // 0x719c90  (from Vehicle.cpp)
    bool IsPassenger(CPed* ped);                                                                // 0x70bc60 ped is one of the passengers  (from Tasks/TaskTypes/DragPedFromCarTasks.cpp) (gta-reversed, by behaviour)
    bool IsDriver(CPed* ped);                                                                // 0x70bcd0  (from Tasks/TaskTypes/DragPedFromCarTasks.cpp) (gta-reversed, by behaviour)
    void ClearGettingOutFlags(int door);                                                                 // 0x70d1f0  (from Tasks/TaskTypes/DragPedFromCarTasks.cpp)
    void SetWindowOpenFlag(int window);                                                               // 0x70d210  (from Tasks/TaskTypes/LeaveCarAndDriveTasks.cpp)
    void ClearWindowOpenFlag(int window);                                                               // 0x70d240  (from Tasks/TaskTypes/LeaveCarAndDriveTasks.cpp)
    bool CanPedLeanOut(CPed* ped);                                                                // 0x70ff60  (from Tasks/TaskTypes/LeaveCarAndDriveTasks.cpp) (gta-reversed, by behaviour)
    CPed* SetUpDriver(int pedType, bool cops, bool mission);                                               // 0x70bab0  (from CarCtrl.cpp)
    CPed* SetupPassenger(int seat, int pedType, int a, int b);                                  // 0x70bb00  (from CarCtrl.cpp)
    void UpdateLightingFromStoredPolys();                                                                         // 0x70ab20  (from Entity/Vehicle/CarRoadLinks.cpp) (gta-reversed, by behaviour)
    void UpdateFromWheels();                                                                    // 0x70ab50  (from Entity/Vehicle/VehicleRender.cpp)
    void ResetAfterRender();                                                                         // 0x70acd0  (from Entity/Vehicle/VehicleRender.cpp) (gta-reversed, by behaviour)
    void SetVehicleCreatedBy(int a);                                                                    // 0x70ffe0  (from GangWars.cpp) (gta-reversed, by behaviour)
    void SetupUpgradesAfterLoad();                                                                         // 0x71d8c0  (from PathFind.cpp)
    char IsSphereTouchingVehicle(float x, float y, float z, float r);                           // 0x7125c0  (from unit_458e20.cpp)
    CPed* PickRandomPassenger();                                                                        // 0x70cbb0  (from TheScripts.cpp)
    void SetGettingInFlags(unsigned char mask);                                                       // 0x70d1b0  (from Vehicle.cpp)
    void SetGettingOutFlags(int mask);                                                                 // 0x70d1c0  (from Vehicle.cpp)
    void SetCollisionLighting(unsigned char a);                                                          // 0x70ab00  (from VehicleRender.cpp) (gta-reversed, by behaviour)
    bool CanVehicleBeDamaged(CEntity* by, int weapon, char* out);                                       // 0x70b260  (from Automobile.cpp) (gta-reversed, by behaviour)
    void ReactToVehicleDamage(CPed* p);                                                                  // 0x70f7b0  (from Automobile.cpp) (gta-reversed, by behaviour)
    bool ClearVehicleUpgradeFlags(unsigned int modelId, int upgrade);                                        // 0x70d3a0 (moved from the CDraft_70ad60 bucket: its caller 0x719ba0 is a CVehicle method, it calls CVehicle::SetupSuspensionLines on this and reads +0x48b)
    void RemoveReplacementUpgrade(unsigned int component);                                                     // 0x70dbf0 (moved from the bucket: the same caller 0x719ba0; reads the clump +0x18 and model +0x22 only) (gta-reversed, by behaviour)
    void DoBoatSplashes(float forceMag);                                                            // 0x717310 (moved from the bucket: CBoat's 0x6f3a90 family calls it on this; reads +0x3ba, +0x44..0x4c) (gta-reversed, by behaviour)
    CVehicle* ScalarDeletingDestructor(unsigned char flags);                                                     // 0x71df20 (moved from the bucket: CVehicle vtable slot 0, the scalar deleting destructor; calls ~CVehicle and frees the pool slot)
    void ProcessBoatControl(tBoatHandlingData* boat, float* a, bool b, bool c);                   // 0x715e30 (both flags tested as bytes); name: gta-reversed CVehicle::ProcessBoatControl(tBoatHandlingData*, float* lastWaterImmersionDepth, bool collidedWithWorld, bool postCollision); a CVehicle member (E0: same unit, +0x388/+0x494../+0x460)
    void UpdateTrailerLink(char a0, char a1);                                                   // 0x719ed0  name: gta-reversed CVehicle::UpdateTrailerLink(bool applyFullVelocityAtHookUp, bool applyDistToSpeed); the towed vehicle's side
    void UpdateTractorLink(char a0, char a1);                                                   // 0x71a2c0  name: gta-reversed CVehicle::UpdateTractorLink(bool, bool); the towing vehicle's side
    void SetFiringRateMultiplier(float a0);                                                                 // 0x70e250 (gta-reversed, by behaviour)
    long double GetFiringRateMultiplier();                                                                  // 0x70e300 the firing multiplier of a plane or heli (1 for other types) (gta-reversed, by behaviour)
    unsigned int GetPlaneOrdnanceRateOfFire(int a0);                                                           // 0x70e790 (gta-reversed, by behaviour)
    void DoPlaneGunFireFX(void* a0, void* a1, unsigned int* a2, int a3);                             // 0x70ecb0 (gta-reversed, by behaviour)
    void FireUnguidedMissile(int a0, char a1);                                                          // 0x70f430
    void InflictDamage(CEntity* a0, int a1, float a2, CVector at);              // 0x711d10 (gta-reversed, by behaviour)
    void DoDriveByShootings();                                                       // 0x775260 the drive-by of the player driver (from WeaponProjectiles.cpp) (gta-reversed, by behaviour)
    void FireVehicleWeapon();                                                       // 0x7712e0 (fires the vehicle's weapon: from WeaponProjectiles.cpp)
    void Func_772770();                                                       // 0x772770 the fire button while the camera is in mode 3 (from WeaponProjectiles.cpp)
    unsigned char GetWheelNearestToPoint(float x, float y);                                                // 0x711c40 the wheel nearest (x, y)
    bool BladeColSectorList(class CPtrList* sectorList, CColModel* bladeCol, CMatrix* mat, int axis, float damageScale); // 0x715180 collides this with the entities of one sector list (body: Vehicle.cpp; the caller 0x71d3a0 passes the scratch col model 0xcb93f8) (gta-reversed, by behaviour)
    void RemoveVehicleUpgrade(int a0);                                                                   // 0x719ba0
    bool GetSpecialColModel();                                                                                 // 0x719630 (gta-reversed, by behaviour)
    CEntity* ScanAndMarkTargetForHeatSeekingMissile(CEntity* a0);                                                         // 0x71a660 (gta-reversed, by behaviour)
    void FireHeatSeakingMissile(CEntity* a0, int a1, char a2);                                       // 0x71a820
    void FillVehicleWithPeds(char a0);                                                                  // 0x71cd90
    void SetEngineOn(char a0);                                                                  // 0x41cc90 engine on/off (bit 0x10 of +0x428 unless +0x42d&2)
    void Func_41cc80(float v);                                                                  // 0x41cc80 m_steerAngle = v (out-of-line copy of an inline setter)
    void Func_421fc0(float v);                                                                  // 0x421fc0 m_gasPedal = v
    void Func_421fd0(float v);                                                                  // 0x421fd0 m_brakePedal = v
    void SetVehicleFlag5(char v);                                                                   // 0x421f90 bit 5 of the flag byte at +0x428 = v
    float* GetPlaneGunsPosition(float* a0, int a1);                                                      // 0x70e4d0
    float* GetPlaneOrdnancePosition(float* a0, int a1);                                                      // 0x70e8c0
    void SelectPlaneWeapon(char a0, int a1);                                                          // 0x70eb20 (gta-reversed, by behaviour)
    void PossiblyDropFreeFallBombForPlayer(int a0, char a1);                                                          // 0x71aa30
    CEntity* GetPlaneWeaponFiringStatus(unsigned char* a0, unsigned int* a1);                                  // 0x71daa0 (returns the heat-seeking target)
    void ProcessWeapons();                                                                         // 0x71dfd0
    void ExtinguishCarFire();                                                                         // 0x70c5b0  (from World.cpp)
    int GetUpgrade(int kind);                                                                  // 0x70d7f0
    int GetReplacementUpgrade(int kind);                                                                  // 0x70dc60

    // fields saved by 0x5eddd0 / 0x5ede60 (offsets only)
    // Field names with an m_n / m_f / m_p prefix below are from gta-reversed's CVehicle, paired by offset (both layouts
    // are 0x5a0 bytes; its offsets were computed from its declarations and agree with every member we had named).
    // +0x390..+0x428 is its CAutoPilot (m_nCarMission, m_nTempAction, m_nTempActionTime are members of that there).
    CAEVehicleAudioEntity m_vehicleAudio; // +0x138 (0x24c bytes, ctor 0x501e80; gta-reversed CVehicle::m_vehicleAudio)
    int GetBaseVehicleType() const { return m_nVehicleType; }
    CAEVehicleAudioEntity& GetVehicleAudio() { return m_vehicleAudio; }
    union {
        unsigned char* m_pHandlingData; // +0x384 handling data (+0xde is the handling class)
        float* m_handlingData;          // numeric fields used by the suspension and transmission
        tHandlingData* m_pHandling;     // the typed view (gta-reversed: tHandlingData* m_pHandlingData)
    };
    tFlyingHandlingData* m_pFlyingHandlingData; // +0x388 gta-reversed
    unsigned m_nHandlingFlags;   // +0x38c handling.cfg flags (gta-reversed m_nHandlingFlagsIntValue)
    CAutoPilot m_autoPilot; // +0x390 (size 0x98, ctor 0x710090; layout in AutoPilot.h)
    union {
        int m_nVehicleUpperFlags;            // +0x428
        struct {
            unsigned char : 5;
            unsigned char m_bit5_428 : 1; // +0x428, set by 0x421f90
        };
        unsigned char m_vehicleFlagBytes[4]; // +0x428 as flag bytes (+0x42a bit 0 cleared by CHeli / CPlane slot 51)
        struct {
            unsigned char : 4;
            unsigned char m_bEngineOn : 1; // +0x428 bit 4, SET_CAR_ENGINE_ON (0x918)
        };
        struct {
            unsigned char : 8;
            unsigned char : 5;
            unsigned char m_scannedForPeds : 1; // +0x429 bit 5, set by 0x42ecb0
        };
        struct {
            unsigned char : 8;
            unsigned char : 8;
            unsigned char : 5;
            unsigned char m_bit5_42a : 1; // +0x42a bit 5, set for every vehicle by 0x57fb50 (World.cpp)
        };
    };
    union {
        int m_nVehicleLowerFlags;                 // +0x42c
        unsigned char m_vehicleLowerFlagBytes[4]; // +0x42c as flag bytes (+0x42c bit 5: had a driver last frame, ProcessControl)
        struct {
            unsigned char : 1;
            unsigned char m_hasWheelContactEntity : 1; // +0x42c bit 1, set in the wheel contact loop
        };
    };
    unsigned int m_nCreationTime;     // +0x430 gameTime (gTimeMs) stored by the vehicle init 0x710170; name from gta-reversed (same offset, before m_nPrimaryColor)
    unsigned char m_nPrimaryColor;    // +0x434
    unsigned char m_nSecondaryColor;  // +0x435
    unsigned char m_nTertiaryColor;   // +0x436
    unsigned char m_nQuaternaryColor; // +0x437
    unsigned char m_anExtras[2]; // +0x438 extras flags (gta-reversed m_anExtras, paired by offset); tested in Automobile.cpp for models 0x1e0 / 0x1b7
    short m_anUpgrades[15];      // +0x43a the upgrade slots (shorts, -1 = none; gta-reversed m_anUpgrades; RemoveAllUpgrades)
    float m_fWheelScale;         // +0x458 (gta-reversed m_fWheelScale, paired by offset; set from modelinfo +0x40 in Vehicle.cpp)
    unsigned short m_nAlarmState; // +0x45c
    short m_nForcedRandomRouteSeed; // +0x45e (gta-reversed name, same offset; script 0x48b sets it, the ctor zeroes it; non-zero = deterministic random wander)
    CPed* m_driver;                // +0x460 (0x65a070: compared with the ped dying in it)
    CPed* m_passengers[8];          // +0x464 (0x65a070: 0x488 of them)
    unsigned char m_nNumPassengers; // +0x484 the number of passengers (0x65e9d0: seats free while < +0x488)
    unsigned char m_nNumGettingIn;  // +0x485 a count of peds using the doors (CTaskComplexLeaveCar)
    unsigned char m_nGettingInFlags;  // +0x486 door bits of the peds getting in (0x70d1b0 SetGettingInFlags, 0x70d1d0 clear; gta-reversed m_nGettingInFlags, same name by use)
    unsigned char m_nGettingOutFlags; // +0x487 door bits of the peds getting out (0x70d1c0 SetGettingOutFlags, 0x70d1f0 clear; gta-reversed m_nGettingOutFlags, same name by use)
    unsigned char m_nMaxPassengers; // +0x488 the number of passenger seats
    char m_nWindowsOpenFlags; // +0x489 (Vehicle.cpp: a short store at +0x489 zeroes this byte and m_nNitroBoosts) (gta-reversed, by use)
    signed char m_nNitroBoosts;           // +0x48a gta-reversed (ProcessControl sets 0x65); compared as signed (> 0, < 0x65)
    signed char m_vehicleSpecialColIndex; // +0x48b gta-reversed (an index, ProcessControl)
    CEntity* m_pEntityWeAreOn;     // +0x48c an entity (set on a collision, Automobile/Bike ProcessEntityCollision) (gta-reversed, by use)
    class CFire* m_pFire; // +0x490 a fire burning the vehicle (Extinguish on it when the vehicle is removed) (gta-reversed, by use)
    float m_steerAngle;         // +0x494
    float m_f2ndSteerAngle;     // +0x498 gta-reversed
    float m_gasPedal;           // +0x49c
    float m_brakePedal;         // +0x4a0
    unsigned char m_nCreatedBy; // +0x4a4 created by (2: mission; saved when 2, 0x5f0570)
    char pad_4a5;
    short m_nExtendedRemovalRange; // +0x4a6 (0xff when a cop picks a criminal in it, 0x5f9e80)
    union {
        unsigned char m_bombFlags; // +0x4a8 bits 0-2: the bomb on board (gta-reversed m_nBombOnBoard; 5 arms on entry, ProcessControl)
        struct {                   // names from gta-reversed (same bit order)
            unsigned char m_nBombOnBoard : 3;
            unsigned char m_nOverrideLights : 2;
            unsigned char m_ropeType : 2; // 0x70dd90 sets bits 5-6
        };
    };
    unsigned char field_4a9;  // +0x4a9 bits 2-3: a 2-bit state (nonzero flips the sign of delta.x; no name proved)
    char field_4aa;          // +0x4aa (the ctor zeroes it)
    unsigned char m_nAmmoInClip; // +0x4ab counter, reset to 0x14 (Boat ctor, CVehicle::Func_772770; no name proved) (gta-reversed, by use)
    char field_4ac;          // +0x4ac (the ctor zeroes it)
    unsigned char m_nPedsPositionForRoadBlock; // +0x4ad 0, 1 or 2 (set on the respawn in Routes.cpp; no name proved) (gta-reversed, by use)
    unsigned char m_nNumPedsForRoadBlock; // +0x4ae 1 or 2 (set on the respawn; > 1 opens a second door; no name proved) (gta-reversed, by use)
    char pad_4af;            // +0x4af
    float m_fDirtLevel; // +0x4b0 (0x449f00 sets it, 0x70cd90 eases it, 0x70a8b0 rounds it; name: gta-reversed, same behaviour)
    unsigned char m_currentGear; // +0x4b4 passed to CalcDriveAcceleration
    char pad_4b5[3];
    float m_gearChangeTime;           // +0x4b8
    float m_fWheelSpinForAudio;       // +0x4bc gta-reversed (eased towards the wheel spin, ProcessControl)
    float m_fHealth;                  // +0x4c0 (<= 0: the swat rope task lets go, 0x681b50)
    CVehicle* m_pTowingVehicle;       // +0x4c4 a vehicle linked to this one (0x4b5c60)
    CVehicle* m_pVehicleBeingTowed;   // +0x4c8 likewise
    CEntity* m_pWhoInstalledBombOnMe; // +0x4cc gta-reversed (copied to +0x4e0 when the bomb arms)
    unsigned int m_nTimeTillWeNeedThisCar;     // +0x4d0 (CPlane 0x6ff9d0); a gTimeMs deadline (unsigned, by its stores)
    unsigned m_nGunFiringTime;        // +0x4d4 (gta-reversed m_nGunFiringTime, by use: 0x7712e0, 0x6dcef0; int stores are casts)
    unsigned m_nTimeWhenBlowedUp;     // +0x4d8 (gta-reversed m_nTimeWhenBlowedUp, by use in Automobile.cpp; int stores are casts)
    unsigned short m_nCopsInCarTimer; // +0x4dc (gta-reversed m_nCopsInCarTimer (int16), by use in 0x41b0e0: grows while stopped, else 0)
    unsigned short m_wBombTimer; // +0x4de gta-reversed (1000 / 7000 when armed, ProcessControl)
    CEntity* m_pWhoDetonatedMe; // +0x4e0 gta-reversed
    float m_fVehicleFrontGroundZ; // +0x4e4 gta-reversed (by use: the front ground height in Entity/Vehicle/CarRoadLinks.cpp; Vehicle.cpp 1789 zeroes it as an int, a cast)
    float m_fVehicleRearGroundZ;   // +0x4e8 gta-reversed (by use: the rear one, Entity/Vehicle/CarRoadLinks.cpp; Vehicle.cpp 1787 zeroes it as an int, a cast)
    char field_4ec;                // +0x4ec (gta-reversed field_4EC: the ctor zeroes it)
    char pad_4ed[0xb];             // +0x4ed (gta-reversed field_4ED, ...: no use in our code yet)
    int m_nDoorLock; // +0x4f8 gta-reversed m_nDoorLock (paired by offset)
    unsigned int m_nProjectileWeaponFiringTime;           // +0x4fc gta-reversed (by use: Vehicle.cpp 4451-4486, param 1 picks it)
    unsigned int m_nAdditionalProjectileWeaponFiringTime; // +0x500 gta-reversed (by use: the other one, param 2 picks it)
    unsigned int m_nTimeForMinigunFiring;                 // +0x504 gta-reversed (zeroed by Vehicle.cpp 1807)
    signed char m_nLastWeaponDamageType; // +0x508 gta-reversed (paired by offset: a weapon type, 0xff none; scripts 0x31e / 0x468)
    char pad_509[3];
    CEntity* m_pLastDamageEntity; // +0x50c an entity (set from a collision hit, Automobile; compared by the scripts) (gta-reversed, by use)
    char pad_510;                  // +0x510 (gta-reversed field_510: no use in our code yet)
    char field_511;                // +0x511 gta-reversed field_511; Vehicle.cpp 1810 writes it with field_512 as one short (a cast)
    char field_512;                // +0x512 gta-reversed field_512
    unsigned char m_nVehicleWeaponInUse; // +0x513 gta-reversed eCarWeapon (by use: the switch in Vehicle.cpp 4663)
    int m_hornTimer;     // +0x514 counted down by the horn update
    char m_nHornPattern; // +0x518, horn pattern index
    unsigned char m_nCarHornTimer; // +0x519 (gta-reversed name, same offset; by use: PlayCarHorn counts it down)
    char m_comedyControlState;     // +0x51a (gta-reversed name, same offset; by use: Automobile.cpp 5844, 0 off / 1 steer right / 2 steer left)
    unsigned char field_51b;       // +0x51b bit mask of seats (bit i tested by GetSpareHasslePosId, set/toggled by SetHasslePosId; gta-reversed m_nHasslePosId)
    CStoredCollPoly m_FrontCollPoly; // +0x51c (gta-reversed name, 0x2c bytes; its lighting at +0x28 is the int at +0x544)
    CStoredCollPoly m_RearCollPoly;  // +0x548 (gta-reversed name; its lighting at +0x28 is the int at +0x570)
    unsigned char m_anCollisionLighting[4]; // +0x574 the four lighting bytes (gta-reversed name)
    class CFxSystem* m_pOverheatParticle; // +0x578 the overheat fx (0x70cc20: "overheat_car", created below 650 health, killed above) (gta-reversed, by use)
    class CFxSystem* m_pFireParticle; // +0x57c an fx system (0x614eb0: still playing = flee)
    class CFxSystem* m_pDustParticle; // +0x580 an fx system (CAutomobile Kill) (gta-reversed, by use)
    // +0x584: bit 0 right front, bit 1 left front, bit 2 right rear, bit 3 left rear light visible
    // (gta-reversed m_nRenderLightsFlags, same offset and bit order; by use: CVehicle::DoVehicleLights in Vehicle.cpp sets 1, 2, 4, 8)
    unsigned char m_nRenderLightsFlags; // +0x584
    char pad_585[3];                    // +0x585
    RwTexture* m_pCustomCarPlate; // +0x588 a texture (RwTextureDestroy; the plate texture) (gta-reversed, by use)
    float m_fRawSteerAngle; // +0x58c steering value, a float (Boat 0x6f1b.. and Automobile/Bike steer code; name not proved) (gta-reversed, by use)
    int m_nVehicleType;    // +0x590 the vehicle type (9: a bike, 0x4b7850)
    int m_nVehicleSubType; // +0x594 a vehicle kind (-1, 3, 4, 7, 8 tested; see Plane.cpp)
    short m_nPreviousRemapTxd; // +0x598 the current plate txd slot (0x710560) (gta-reversed, by use)
    short m_nRemapTxd; // +0x59a the pending plate txd slot (-1 none) (gta-reversed, by use)
    void* m_pRemapTexture; // +0x59c the plate texture (first texture of the txd) (gta-reversed, by use)
};
typedef char CVehicle_size_check[sizeof(CVehicle) == 0x5a0 || sizeof(void*) != 4 ? 1 : -1]; // CAutomobile's own fields start at +0x5a0
bool IsVehiclePointerValid(CVehicle* veh); // 0x71df70 the pointer is a live slot of the vehicle pool (a bike, or in a collision list)


// Defined in Vehicle.cpp
class CHeli;
struct CMatrixLink;
struct CVector;
float __stdcall HeightAboveCeiling(float height, int flightModel); // 0x70c760 (static; the caller's ecx is unused)
void SetAtomicAlpha(void* obj, int flag); // 0x70caf0
void __fastcall UpdateWinch(CVehicle* vehicle); // 0x70ddb0
bool __fastcall DoBladeCollision(CHeli* self, int /*edx*/, CVector center, CMatrixLink* mat, int axis, float range, float damageScale); // 0x71d3a0
extern float gTimeStep; // 0xc0fd50
void __fastcall FirePlaneGuns(CVehicle* vehicle); // 0x70eff0 (the call's ecx is the object; was a view class's Call())
