#pragma once
#include <stddef.h>
#include "Physical.h"
#include "PlayerPedData.h"
#include "CoverPoint.h"
#include "Acquaintance.h"
#include "AnimBlendClumpData.h" // CAnimBlendFrameData (field_488)
#include "PedStats.h" // CPedStat (m_pedStats)
#include "PedIK.h" // CPedIK: the CPed member at +0x50c (m_member50c)
class CObject;
// CPed (split out of Placeable.h). Conventions: see Placeable.h.

class CPed;
struct CVehicle;
class CAnimBlendAssociation;
class CPed : public CPhysical { // vtable 0x8b6fbc
public:
    void SetBit0(unsigned char a0);                                                                       // 0x4b3320 sets bit 0 of the flags at +0x46c
    void SetBit1(unsigned char a0);                                                                       // 0x4b3340 sets bit 1
    void SetBit22(unsigned char a0);                                                                       // 0x475850 sets bit 22 of the flags at +0x46c
    void SetBit21(unsigned char a0);                                                                     // 0x486520 sets bit 21 of the flags at +0x46c
    static void* operator new(size_t size);                                                                   // 0x600990 the ped pool, next free slot (size ignored)
    static void* operator new(size_t size, int handle);                                                     // 0x6009a0 the ped pool slot of a handle
    bool Func_5fa440(CEntity* e);                                                                             // 0x5fa440 e within 30 of the vehicle (+0x58c), or no vehicle
    void Func_5fabf0(float a0);                                                                               // 0x5fabf0 m_vecTurnSpeed.y = a0 (no caller)
    float Func_5fac00(float a0);                                                                              // 0x5fac00 m_vecTurnSpeed.y += a0, returns it (no caller)
    void Func_5fac60(int a0);                                                                                 // 0x5fac60 m_pedStats = record a0 of the table at 0xc98f84 (no caller)
    void Func_5fae60(float a0, int a1, char a2);                                                              // 0x5fae60
    char IsPedShootable();                                                                                       // 0x5fb0a0 m_pedState <= 46 (returns al only) (gta-reversed, by behaviour)
    bool CanSetPedState();                                                                                       // 0x5fb100 (gta-reversed, by behaviour)
    bool Func_5fb160();                                                                                       // 0x5fb160
    void SetLookTimer(int a0);                                                                                 // 0x5fb980 (gta-reversed, by behaviour)
    void SetGunFlashAlpha(char left);                                                                              // 0x5fb4e0 the muzzle flash atomic's alpha from the time left (gta-reversed, by behaviour)
    void ResetGunFlashAlpha();                                                                                       // 0x5fb5d0 the muzzle flash atomic hidden (gta-reversed, by behaviour)
    float GetBikeRidingSkill();                                                                                      // 0x5fb600 the bike skill 0..1 (gta-reversed, by behaviour)
    void Func_5faef0(CEntity* e, unsigned int a, char force);                                                 // 0x5faef0 (partial)
    void Func_5faf80(CEntity* e);                                                                             // 0x5faf80 (partial)
    void Func_5fbe10(const char* name);                                                                             // 0x5fbe10
    void Func_5fbfc0();                                                                                       // 0x5fbfc0 the held-entity task lookups (0x133, 0x134, 0x135)
    bool Func_5fc130();                                                                                       // 0x5fc130
    bool Func_5fb420(int a0, char a1);                                                                      // 0x5fb420 (ret 8)
    void Func_5fbfa0();                                                                                       // 0x5fbfa0 drops the record at +0x788
    void Func_43a800(void* a0);                                                                               // 0x43a800 field_4f8 = a0 (no caller; receiver inferred from the offset)
    void Func_5606d0(unsigned char v);                                                                        // 0x5606d0 sets bit 4 (0x10) of m_playerData->m_nPlayerFlags to v (no caller; receiver: +0x480 is m_playerData)
    CPlayerPedData* Func_43a810();                                                                        // 0x43a810 returns m_playerData (no caller; receiver inferred from the offset)
    void Func_6b8790(char a0);                                                                                // 0x6b8790 field_7c0 = a0 (no caller)
    CPed* Func_6b87c0(int a0);                                                                                 // 0x6b87c0 returns field_7ac[a0] (no caller)
    void AttachHeadClump_5ff7b0(int model, char* visible);                                                    // 0x5ff7b0
    void Func_5ff800();                                                                                       // 0x5ff800
    bool TurnBody();                                                                                       // 0x5ffde0 (gta-reversed, by behaviour)
    bool IsPointerValid();                                                                                       // 0x600030 (gta-reversed, by behaviour)
    void Func_6023d0();                                                                                       // 0x6023d0
    bool Func_5fd2b0(CEntity* other, bool flag);                                                              // 0x5fd2b0 
    void SortEntitiesByDistance(CEntity** arr, int lo, int hi);                                                          // 0x5fd430 sorts entities by distance from this (quicksort)
    void Func_5fb360(unsigned int a, int b);                                                                  // 0x5fb360 (defined in Entity/Ped/PedMethods.cpp as CTypedBulkView_5faa00's method)
    CEntity* Func_6040f0(CEntity* entity, CVector offset, int heading, float angle, int weapon);              // 0x6040f0
    CEntity* Func_6042b0(CEntity* entity, CVector offset, int heading, float angle, float extra, int weapon); // 0x6042b0
    void ApplyPedHeading_601650();                                                                            // 0x601650
    void RestoreSavedWeaponSlot_602940();                                                                     // 0x602940
    void SetTargetReference(CEntity* target);                                                                 // 0x4864e0

    CPed(int pedType);                                                              // 0x6044a0
    static void operator delete(void* p);                                           // 0x600a00 back to the ped pool (0xc018a8)
    virtual ~CPed();                                                                // 0x604a80 (stores the CPed and CAEPedAudioEntity vtables; slot 0: 0x6051b0)
    virtual void SetModelIndex(int id);                                             // 0x600b20
    virtual void DeleteRwObject();                                                  // 0x5fac90
    virtual void ProcessControl();                                                  // 0x605200 (name from behaviour)
    virtual void Teleport(CVector pos, char a3);                      // 0x5fff30 (name from behaviour)
    virtual void GetCollisionFlags(CEntity* a0, bool a1, char* a2, char* a3, char* a4, char* a5); // 0x5ff960 (name from behaviour)
    virtual unsigned char GetCollisionSubSteps(char* a0, char* a1);                     // 0x5ffbd0 (name from behaviour)
    virtual void PreRender();                                                       // 0x604f20 (name from behaviour)
    virtual void Render();                                                          // 0x603ae0 (name from behaviour)
    virtual bool SetupLighting();                                                   // 0x56a000 (name from behaviour)
    virtual void RemoveLighting(int a0);                                            // 0x5693f0 (name from behaviour)
    virtual void MarkForRemoval();                                                  // 0x603fc0 (name from behaviour)
    virtual int ProcessEntityCollision(CEntity* other, CColPoint* colPoints);                          // 0x5fe210 (returns a count of col points, see 0x55de60) (name from behaviour)
    virtual void Vfunc23();                                                         // 0x600cb0
    virtual bool Vfunc24();                                                         // 0x5f1450 save
    virtual bool Vfunc25();                                                         // 0x5f0350 load
    // non-virtual members (Ped.cpp); names only where behaviour shows them
    void ClearAimFlag();                                                                                      // 0x5fafd0 clears flag 0x10 (sets 0x20) (gta-reversed, by behaviour)
    void ClearLookFlag();                                                                                      // 0x5fd600 clears flag 4 (sets 8) with a timer (gta-reversed, by behaviour)
    bool IsPedInControl();                                                                                      // 0x5ff670 (gta-reversed, by behaviour)
    void HandleHitByVehicle(CEntity* by, float impulse, bool blend);                                         // 0x60c060 (hit by a vehicle, from 0x55c9d0) (name from behaviour)
    void Func_5fbed0();                                                                                      // 0x5fbed0
    void SetMoveAnimSpeed(CAnimBlendAssociation* out);                                                                        // 0x5facb0 out+0x24 from field_518 (clamped to +-0.3) (name from behaviour)
    void StopNonPartialAnims();                                                                              // 0x5fadb0 (name from behaviour)
    bool CanBeRemoved();                                                                                     // 0x5fb1d0 (name from behaviour)
    void ReloadModel();                                                                                      // 0x5fbe50 (name from behaviour)
    void SelectWeaponForVehicle(int a0);                                                                     // 0x602760 (name from behaviour)
    void GivePendingWeapon();                                                                                // 0x604e10 gives the pending weapon (+0x710/+0x714) once its models are in (name from behaviour)
    void SetPendingWeapon(int type, int ammo);                                                               // 0x604eb0 sets the pending weapon (name from behaviour)
    void ReleaseHeldEntity(int a0);                                                                          // 0x5fc090 (name from behaviour)
    int GetDirectionQuadrant(float* dir);                                                                    // 0x5fb010 the quadrant (0 front .. 3) of the 2d direction relative to the heading (name from behaviour)
    void SetPositionInVehicle();                                                                             // 0x600090 the ped's matrix and heading from its vehicle seat (name from behaviour)
    CObject* CreateHeldObject(int model, char replace);                                                      // 0x6005e0 a new object held by the ped (name from behaviour)
    void UpdateMoveSpeed();                                                                                  // 0x5fd7b0 move speed towards the wanted one (+0x550) (name from behaviour)
    void ProcessBuoyancy();                                                                                  // 0x5fdc70 in water (buoyancy, in-water event) (name from behaviour)
    void GetTransformedBonePosition(CVector* pos, int bone, bool b);                                         // 0x5fbef0 (a bone position, pos in/out) (name from behaviour)
    void ProcessFootsteps();                                                                                 // 0x601ba0 (name from behaviour)
    void UpdateHeadingAndLean();                                                                             // 0x600f10 (name from behaviour)
    void AddFootstepEffects(int foot, int a);                                                                // 0x601700 (a footstep: 1 left / 0 right) (name from behaviour)
    void GetBonePosition_600510(CVector* out, int bone, bool update);                                        // 0x600510
    unsigned char GetWeaponSkill(int type);                                                                  // 0x5ff890 (name from use: the skill argument of 0x7771e0)
    void Func_5ff940(int a0, char a1);                                                                       // 0x5ff940
    void RemoveWeaponModel(int model);                                                                       // 0x5ff6a0 (name from behaviour)
    void RemoveHeadClump();                                                                                  // 0x5fb240 (name from behaviour)
    void SetPedState(int s);                                                                                 // 0x600740
    void SetMoveState(int a);                                                                                // 0x5faca0 sets field_534 (name from behaviour)
    void SetCharCreatedBy(char by);                                                                          // 0x600a80
    void AddWeaponModel(int model);                                                                          // 0x602290 (name from behaviour)
    int GiveWeapon(int type, int ammo, int unused);                                                          // 0x602450 returns the weapon slot
    int SetCurrentWeaponSlot(int a0);                                                                        // 0x6025c0 (name from behaviour)
    void SetCurrentWeapon(int type);                                                                         // 0x602660 makes the weapon type's slot current (name from behaviour)
    void RemoveAllWeapons();                                                                                 // 0x602710 all weapons removed (name from behaviour)
    void DoPreRender();                                                                                      // 0x602990 per-frame pre-render (slot 17's body) (name from behaviour)
    int SaveWeaponAndSelectUnarmed();                                                                        // 0x602910 (name from behaviour)
    unsigned char GetCurrentWeaponSkill();                                                                   // 0x602970 the current weapon's skill (name from behaviour)
    void Func_6909e0(float v);                                                                               // 0x6909e0 sets field_560 (unreferenced)
    void SetLook(float a0);                                                                              // 0x603e00 (gta-reversed, by behaviour)
    bool Func_5fb3e0(int a);                                                                                 // 0x5fb3e0
    bool IsAlive();                                                                                          // 0x5fbea0 (members failing it leave their group) (name from behaviour)
    void ResetTurnSpeed();                                                                                   // 0x5fba40 (after a heading change) (name from behaviour)
    bool IsPlayer();                                                                                         // 0x5fb9a0 m_pedType 0 or 1 (name from behaviour)
    void SetPedType(int a0);                                                                                // 0x6259e0 m_pedType = a0
    void Func_6259f0(float a0);                                                                              // 0x6259f0 field_560 = a0
    void Func_626ca0(bool b);                                                                                // 0x626ca0 (after a ped collision response)
    void DetachFromEntity();                                                                                 // 0x604310 (when +0xfc is set, 0x68eae0) (name from behaviour)
    void Func_603eb0(CEntity* param_2);                                                                  // 0x603eb0
    void Func_604ce0(float param_2);                                                                         // 0x604ce0
    void Func_604fc0();                                                                                      // 0x604fc0
    int Say(short a0, int a1, float a2, char a3, char a4, char a5);                                          // 0x60bd00 0x4f1760(0x34, ...) on m_speechAudio (name from behaviour)
    void DisableAllSpeech(int a);                                                                            // 0x60bca0  (from TheScripts.cpp) (name from behaviour)
    void EnableAllSpeech();                                                                                  // 0x60bcb0  (from TheScripts.cpp) (name from behaviour)
    void AddWeaponAmmo(int type, int ammo);                                                                  // 0x5fb2f0  (from PlacedSlotParams.cpp) (name from behaviour)
    void SetWantedLevel(int a);                                                                              // 0x626b30  (from PlacedSlotParams.cpp) (name from behaviour)
    void Func_60bf60(int slot, float f);                                                                     // 0x60bf60 (was declared on CPlayerPed)
    char Func_60bfd0(float a);                                                                               // 0x60bfd0  (from Ped.cpp)
    void StopHandSignalAnim();                                                                               // 0x5fc1b0  (from Tasks/TaskTypes/TaskSocialInteractions.cpp) (name from behaviour)
    int GetWeaponSlot(int wt);                                                                               // 0x5fb2d0  (from WeaponProjectiles.cpp)
    bool CanBeDeleted();                                                                                     // 0x5fb220  (from Streaming.cpp)
    int GetWantedLevel();                                                                                    // 0x41cd20  (from AircraftGeneration.cpp)
    void DisableSpeech(int a);                                                                               // 0x60bc80  (from TheScripts.cpp) (name from behaviour)
    void EnableSpeech();                                                                                     // 0x60bc90  (from TheScripts.cpp) (name from behaviour)
    CPad* GetPad();                                                                                          // 0x6260e0  (from unit_458e20.cpp)
    bool Func_626110();                                                                                   // 0x626110  (from unit_458e20.cpp)
    char CanPickUpWeapon(int wt, int b);                                                                     // 0x6262a0  (from unit_458e20.cpp)
    void Func_627140();                                                                                      // 0x627140  (from PlacedSlotParams.cpp)
    void Func_629740(bool on);                                                                               // 0x629740  (from PlacedSlotParams.cpp)
    void Func_6298c0(bool on);                                                                               // 0x6298c0  (from PlacedSlotParams.cpp)
    char IsSpeaking();                                                                                       // 0x60bc70  (from TheScripts.cpp) (name from behaviour)
    bool CanWeRunAndFireWithWeapon();                                                                                      // 0x604db0  (from Camera.cpp) (gta-reversed, by behaviour)
    void PositionOnAttachedEntity();                                                                         // 0x5fbad0  (from World.cpp) (name from behaviour)
    float GetCrosshairScale();                                                                               // 0x6268d0  (from menu/MenuMgr.cpp) (name from behaviour)
    void SayScript(int a, unsigned char b, unsigned char c, unsigned char d);                              // 0x60bcd0  (from TheScripts.cpp) (gta-reversed, by behaviour)
    void RemoveBodyPart(int a0, int a1);                                                                        // 0x60be60 marks bone frame a0 for removal (gta-reversed, by behaviour)
    char Func_60bec0(struct CVector* p);                                                                     // 0x60bec0 the head bone against p's height
    void RemoveWeapon(int a);                                                                                // 0x602690  (from TheScripts.cpp) (name from behaviour)
    void RenderAimedAtPedMarker();                                                                           // 0x628900  (from Pad.cpp) (name from behaviour)
    bool CanPedHoldConversation_60bcc0();                                                                    // 0x60bcc0 its voice has sound 0xa9  (from AEPedSpeechAudioEntity.cpp)
    void ClearWeaponTarget();                                                                                // 0x626880  (from TaskSimplePlayerOnFoot.cpp) (name from behaviour)
    void ClearAimedAtPed();                                                                                  // 0x626af0  (from TaskSimplePlayerOnFoot.cpp) (name from behaviour)
    void UpdateAimedAtPed(bool b);                                                                           // 0x6284a0  (from TaskSimplePlayerOnFoot.cpp) (name from behaviour)
    bool ShouldDropTarget(CEntity* target, CWeapon* w);                                                      // 0x628f80  (from TaskSimplePlayerOnFoot.cpp) (name from behaviour)
    void Func_62aac0();                                                                                      // 0x62aac0  (from TaskSimplePlayerOnFoot.cpp)
    bool AcquireTarget();                                                                                    // 0x62b200  (from TaskSimplePlayerOnFoot.cpp) (name from behaviour)
    void SwitchTarget(CEntity* target, int b);                                                               // 0x62bc00  (from TaskSimplePlayerOnFoot.cpp) (name from behaviour)
    void RaiseWantedLevel(int a);                                                                            // 0x626b60  (from Weather.cpp) (name from behaviour)
    void Func_626c80();                                                                                      // 0x626c80  (from Pad.cpp)
    CEntity* GetHeldEntity();                                                                           // 0x5fc010  (from Tasks/TaskTypes/TaskSocialInteractions.cpp) (name from behaviour)
    bool PlaceClearOfVehicle(int door, CVehicle* v, bool b);                                                 // 0x5fc570  (from Tasks/TaskTypes/CarTaskDoorStatesAndExit.cpp) (name from behaviour)
    void MoveToNearbyFreeSpot();                                                                             // 0x5fd040  (from Entity/Ped/PedGroupTaskAllocation.cpp) (name from behaviour)
    void Func_5fba70();                                                                                      // 0x5fba70  (from Tasks/TaskTypes/DragPedFromCarTasks.cpp)
    void Func_5fadf0();                                                                                      // 0x5fadf0  (from Tasks/TaskTypes/CarTaskDoorStatesAndExit.cpp)
    void Func_5fbee0();                                                                                      // 0x5fbee0 (0x672160: called on the ped)
    void RestoreSavedWeapon();                                                                               // 0x602890  (from Tasks/TaskTypes/CarTaskDoorStatesAndExit.cpp) (name from behaviour)
    float GetWalkAnimationSpeed();                                                                           // 0x5fc1e0  (from Entity/Ped/PedPopulation.cpp) (name from behaviour)
    bool IsPlayingHandSignalAnim();                                                                          // 0x5fc190  (from Tasks/TaskTypes/TaskSocialInteractions.cpp) (name from behaviour)
    void Func_629d70();                                                                                      // 0x629d70  (from Entity/Ped/PlayerPedControl.cpp)
    void Func_45d8f0();                                                                                      // 0x45d8f0
    void CreateDeadPedPickupCoors(float* outX, float* outY, float* outZ);                                                 // 0x45d980 (gta-reversed, by behaviour)
    void DropWeapons_45d9e0();                                                                               // 0x45d9e0
    void Func_6290b0();                                                                                      // 0x6290b0 group-member loop (draft)
    CPed* Func_629540();                                                                                     // 0x629540 the ped to command; 0 when none
    void Func_62a120(CEntity* other, CEntity** outIdx, float* outBest, float maxDist, float angle, int unused);                 // 0x62a120
    void Func_62a330(CEntity* other, CEntity** outIdx, float* outBest, float maxDist, float angle, char wantNegative); // 0x62a330
    void Func_605100();                                                                                      // 0x605100 pending +0x710 == 0x37 and the current slot empty: takes out the weapon (0x604eb0, 0x6025c0)
    void SetPedDefaultDecisionMaker();                                                                                      // 0x5fc410 0x61ce70 on the intelligence with -2 (players), -1 (mission ped) or the ped stats' byte +0x32 (gta-reversed, by behaviour)
    void Func_446750(char a0);                                                                               // 0x446750 field_71a = a0
    void Func_446760(float a0);                                                                              // 0x446760 field_55c = a0
    void Func_446770(float a0);                                                                              // 0x446770 field_558 = a0
    bool Func_5fc460(class CEntity* other, float limit);                                                     // 0x5fc460 the bearing to other is out of the window around the heading (+0x558)
    long double Func_5fd6a0(float a);                                                                        // 0x5fd6a0 players: the player data's (+0x480) angle +0x50 from the stick, plus a
    bool CanTalkToPlayer(char checkWanted);                                                                  // 0x43d1a0 on foot, not talking, no task 0x4b4 / event 0x13, not ped type 5..7 (name from behaviour)
    void Func_6016a0();                                                                                      // 0x6016a0 (from Tasks/TaskTypes/TaskComplexUseMobilePhone.cpp)
    // fields: offsets proven by Ped.cpp and the ctor (0x6044a0); names only where behaviour shows them
    CAEPedAudioEntity m_audio;             // +0x138
    CAEPedSpeechAudioEntity m_speechAudio; // +0x294
    CAEPedWeaponAudioEntity m_weaponAudio; // +0x394
    char pad_43c[0x460 - 0x43c];
    char field_460; // +0x460
    char pad_461[3];
    CPed* field_464; // +0x464
    int field_468;   // +0x468
    union {
        unsigned m_nPedFlags;              // +0x46c flags (0x100 in a vehicle, see FindPlayerCoors 0x560ce0) (gta-reversed, by use)
        struct {
            unsigned m_pedFlagBit0 : 1; // 0x4b3320
            unsigned m_pedFlagBit1 : 1; // 0x4b3340
            unsigned : 19;
            unsigned m_pedFlagBit21 : 1; // 0x486520
            unsigned m_pedFlagBit22 : 1; // 0x475850
            unsigned : 9;
        };
        unsigned char m_pedFlagBytes[4]; // +0x46c as bytes (gta-reversed's pedFlags bitfield: +0x46e bit 0 bFiringWeapon, scripts 0x2d6 / 0x2e0)
    };
    unsigned field_470;                                                           // +0x470 flags
    union {
        unsigned field_474;                // +0x474 flags (0x2000: has a blip)
        unsigned char field_474Bytes[4];   // +0x474 as bytes: [2] is +0x476 (bit 0: 0x476 & 1 tested by CTaskSimpleUseGun::ProcessPed)
    };
    unsigned field_478;                                                           // +0x478 flags
    class CPedIntelligence* m_intelligence;                                       // +0x47c CPedIntelligence (ctor 0x6236b0)
    class CPedIntelligence* GetIntelligence() { return m_intelligence; } // PedIntelligence.h
    CPlayerPedData* m_playerData;                                                 // +0x480
    char m_createdBy;                                                             // +0x484 1 random, 2 mission
    char pad_485[3];
    CAnimBlendFrameData* m_apBones[19]; // +0x488 bone frames (0x4e0c50), 19 pointers (+0x10 the RwFrame, +0x14 the node id: gta-reversed m_apBones)
    int m_animGroup;                 // +0x4d4 from the model info (+0x24)
    float field_4d8;                 // +0x4d8
    float field_4dc;                 // +0x4dc
    CAcquaintance m_acquaintance; // +0x4e0 from the ped type (0x625370); the ped type's acquaintance bits (Acquaintance.h)
    void* m_pWeaponObject;                 // +0x4f4 (gta-reversed, by use)
    void* m_pGunflashObject;                 // +0x4f8
    void* m_pGogglesObject;                 // +0x4fc (gta-reversed, by use)
    char* field_500;                 // +0x500
    short field_504;                 // +0x504 (the code stores an int-slot-sized 0 there)
    short field_506; // +0x506 rate: field_504 counts down by rate * ms (ProcessControl; set with field_504 by 0x5fb420)
    short field_508; // +0x508
    short field_50a; // +0x50a rate: field_508 counts down by rate * ms (ProcessControl; set with field_508 by 0x5fb420)
    CPedIK m_member50c; // +0x50c
    int field_52c;              // +0x52c
    int m_pedState;             // +0x530
    int m_nMoveState;              // +0x534 (1 in the ctor, like m_pedState)
    int field_538;              // +0x538
    char pad_53c[4];
    float m_fHealth;       // +0x540 100 in the ctor (gta-reversed, by use)
    float m_fMaxHealth;       // +0x544 100 in the ctor (gta-reversed, by use)
    float m_fArmour;       // +0x548 (gta-reversed, by use)
    int m_nTimeTillWeNeedThisPed;         // +0x54c (gta-reversed, by use)
    float field_550;       // +0x550 (float: the ped's velocity along the ground; Ped.cpp)
    float field_554;       // +0x554 (float: read as float by the Ped.cpp and Entity/Ped/PedIntelligenceCore.cpp uses)
    float m_fCurrentRotation;       // +0x558 (heading, see 0x481890 command 0x173)
    float m_fAimingRotation;       // +0x55c (heading, likewise)
    float m_fHeadingChangeRate;       // +0x560 from the ped stats (+0x20); 15 in the ctor
    float field_564;       // +0x564 0.1 in the ctor
    CEntity* m_standingOnEntity;    // +0x568 (gta-reversed, by use)
    CVector m_contactOffset;     // +0x56c..+0x577: x, y, z of the contact offset (copied as a vector: Ped.cpp, PedMovement.cpp)
    CVector m_surfaceNormal;     // +0x578..+0x583: a vector (the ctor stores {0,0,1}; Ped.cpp copies a surface normal here)
    CEntity* m_pContactEntity;    // +0x584 (gta-reversed, by use)
    float field_588;       // +0x588 99999.99 in the ctor
    CVehicle* m_pVehicle;   // +0x58c (the vehicle while flag 0x100, see 0x481890) (gta-reversed, by use)
    CVehicle* m_VehDeadInFrontOf;   // +0x590 (registered reference; zeroed by the ctor, set by 0x630840)
    int field_594;         // +0x594
    int m_pedType;         // +0x598 0 and 1: players
    CPedStat* m_pedStats;  // +0x59c record of the table at 0xc98f84
    CWeapon m_weapons[13]; // +0x5a0
    int m_nSavedWeapon;         // +0x70c (gta-reversed, by use)
    int m_nDelayedWeapon;         // +0x710 (gta-reversed, by use)
    int m_nDelayedWeaponAmmo; // +0x714 the pending weapon's ammo (SetPendingWeapon 0x604eb0 stores it, GivePendingWeapon 0x604e10 gives it) (gta-reversed, by use)
    char m_currentWeaponSlot; // +0x718
    char m_nWeaponShootingRate;           // +0x719 0x28 in the ctor (gta-reversed, by use)
    char m_nWeaponAccuracy;           // +0x71a 0x3c in the ctor
    char pad_71b;
    CEntity* field_71c;           // +0x71c the lock-on target (gta-reversed m_pTargetedObject; registered reference, CleanUpOldReference'd)
    CVector m_lastMeleeStrikePos;            // +0x720 where the last melee strike was tested (0x6442c0)
    char field_72c;               // +0x72c (the ctor stores 0x401 as a short over +0x72c / +0x72d)
    char field_72d;               // +0x72d
    char field_72e;               // +0x72e
    char field_72f;               // +0x72f
    class CFire* field_730;       // +0x730 the fire the ped burns in (gta-reversed m_pFire; Func_549220() is called on it, +0x14 = its creator)
    float field_734;              // +0x734 1 in the ctor
    class CEntity* field_738;     // +0x738
    float field_73c;              // +0x73c
    int field_740;                // +0x740 -1 in the ctor
    int field_744;                // +0x744
    unsigned field_748;           // +0x748 game time (ms) of a timer
    int field_74c;                // +0x74c
    int field_750;                // +0x750
    char field_754;               // +0x754 -1 in the ctor
    char pad_755;
    unsigned short m_shockValue; // +0x756 random shock value (read as unsigned: unit_458e20, TaskComplexUseAttractor)
    float field_758; // +0x758
    float field_75c; // +0x75c (set when moving: sum of squares of field_550 / field_554 * 20 + 0.4, Ped.cpp; field_758 decays by it)
    char field_760; // +0x760 -1 in the ctor
    char pad_761[3];
    CPed* field_764;        // +0x764
    unsigned int field_768; // +0x768 a game time (gTimeMs; compared unsigned in 0x43c620)
    CVector m_attachOffset; // +0x76c (0x5fbad0)
    short m_attachType;     // +0x778 1..3: heading offset of 90, 180, -90 degrees
    char pad_77a[2];
    float m_attachHeadingRange; // +0x77c
    float field_780; // +0x780 the extra argument of 0x6042b0
    int field_784;   // +0x784
    CCoverPoint* m_pCoverPoint; // +0x788 a record of the table at 0xca3e08 (0x638830 on death)
    void* field_78c; // +0x78c
    float field_790; // +0x790 1 in the ctor
    short field_794; // +0x794 -1 in the ctor
    char pad_796[2];
    int field_798; // +0x798 -1 in the ctor
    union {
        CEntity* field_79c;         // +0x79c a registered reference to an entity (0 in the CPlayerPed ctor)
        struct {
            unsigned char field_79c_byte; // +0x79c the low byte, read and stored alone by 0x6452b8, 0x465600 and the cop wander task
            unsigned char field_79d;      // +0x79d tested alone by CCopPed::ProcessControl (0x5fa1ae)
        };
    };
    int field_7a0; // +0x7a0 (0 in the CPlayerPed ctor)
    int field_7a4; // +0x7a4 set to 0 by CCopPed (CopPed.cpp)
    CPed* m_pCopPartner; // +0x7a8 CCopPed's partner (a ped; CCopPed uses it, see CopPed.cpp)
    CPed* m_apCriminals[5]; // +0x7ac the criminals a CCopPed deals with (registered references, CopPed.cpp; 0x6b87c0 reads it by index)
    char field_7c0;   // +0x7c0 (0x6b8790 writes it, 0x6b87a0 reads it)
    char pad_7c1[3];
};
// 0x7c4: the ped pool's slot size (0x600870)
typedef char CPed_size_check[sizeof(CPed) == 0x7c4 || sizeof(void*) != 4 ? 1 : -1];
