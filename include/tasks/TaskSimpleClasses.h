#pragma once
// Task classes derived from CTaskSimple (RTTI names; vtable addresses in comments).
// One declaration per class, unified from the per-unit declarations of the bulk lifters
// (tools/lowhang). Members are only what matched code proves; slot names: see the base headers.
#include "Task.h"
#include "tasks/TaskPlaceholders.h"
#include "Entity.h"
#include "Vector.h"
#include "Timer.h"
#include "tasks/TaskTimer.h"
#include "LineUp.h"
#include "InteriorInfo.h"
class CPed;
class CVehicle;
class CColModel;
struct CFxSystem;

class CTaskInteriorLieInBed : public CTaskSimple { // vtable 0x8bb53c
public:
    ~CTaskInteriorLieInBed();
    CTaskInteriorLieInBed(int, InteriorInfo_t*, unsigned char, unsigned char); // 0x6a1230
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*); // 0x6a1370
    bool ProcessPed(CPed*);                // 0x6a2850
    int m_GetOutAfterInterval;                           // +0x8 time to lie (-1: until told to stop) (gta-reversed, by use)
    InteriorInfo_t* m_IntInfo;               // +0xc the interior info record (position at +0x4, direction at +0x10; gta-reversed m_IntInfo)
    unsigned char m_bRghtHandSide;                // +0x10 (never stored by the ctor 0x6a1230, copied by Clone 0x6a1300: sic) (gta-reversed, by use)
    unsigned char m_bDoInstantly;                // +0x11 play the lie-down anim first (gta-reversed, by use)
    char pad_12[0x2];
    CAnimBlendAssociation* m_Anim; // +0x14 (gta-reversed, by use)
    int m_PrevAnimId;                    // +0x18 id of the anim that ended (-1: none) (gta-reversed, by use)
    CTaskTimer timer; // +0x1c
    char m_UpdatePedPos; // +0x28 the get up anim runs (gta-reversed, by use)
    char m_LastAnimFinished; // +0x29 done (gta-reversed, by use)
    char m_TaskAborting; // +0x2a leaving (gta-reversed, by use)
    char pad_2b;
    int m_BaseAnimId; // +0x2c the first of the 3 bed anims (group 0x54): lie down, lie, get up (gta-reversed, by use)
};
typedef char CTaskInteriorLieInBed_size_check[sizeof(CTaskInteriorLieInBed) == 0x30 || sizeof(void*) != 4 ? 1 : -1];

class CTaskInteriorSitAtDesk : public CTaskSimple { // vtable 0x8bb564
public:
    CTaskInteriorSitAtDesk(int a, InteriorInfo_t* b, unsigned char c); // inlined in Clone 0x6a14f0
    ~CTaskInteriorSitAtDesk();                // 0x6a1490
    CTask* Clone();                           // 0x6a14f0
    bool ProcessPed(CPed* ped);               // 0x6a2f50
    void StartSitAnim(CPed* ped, float blend); // 0x6a2d90 starts a sit anim
    void StartRandomOneOffAnim(CPed* ped);              // 0x6a2eb0 (gta-reversed, by behaviour)
    int GetTaskType();
    bool MakeAbortable(CPed* ped, int priority, CEvent* event); // 0x6a15a0 (vtable slot; 2 = urgent: drops the anim)
    // layout from Clone 0x6a14f0 (allocates 0x38, ctor stores), MakeAbortable and ProcessPed 0x6a2f50
    int m_Duration;                     // +0x8 time to sit (-1: until told to stop) (gta-reversed, by use)
    InteriorInfo_t* m_InteriorInfo;         // +0xc (gta-reversed, by use)
    unsigned char sit_down_first;          // +0x10 play the sit-down anim first
    char pad_11[3];
    CAnimBlendAssociation* field_14; // +0x14 anim
    int m_PrevAnimId;                    // +0x18 id of the anim that ended (-1: none) (gta-reversed, by use)
    CTaskTimer sit_timer;                 // +0x1c sit timer
    CTaskTimerData m_AnimTimer;                 // +0x28 idle fidget timer (0x6a2d90) (gta-reversed, by use)
    char m_UpdatePedPos;                   // +0x34 the follow-up anim runs (gta-reversed, by use)
    char m_TaskFinished;                   // +0x35 done (gta-reversed, by use)
    char m_TaskAborting;                   // +0x36 abort requested (gta-reversed, by use)
    char pad_37;
};
typedef char CTaskInteriorSitAtDesk_size_check[sizeof(CTaskInteriorSitAtDesk) == 0x38 || sizeof(void*) != 4 ? 1 : -1];

class CTaskInteriorSitInChair : public CTaskSimple { // vtable 0x8bb514
public:
    bool ProcessPed(CPed* ped); // 0x6a2250
    int GetTaskType();
    ~CTaskInteriorSitInChair();
    CTaskInteriorSitInChair(int, InteriorInfo_t*, unsigned char);
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*); // 0x6a1170
    // layout from the ctor 0x6a1000 (Clone allocates 0x2c), the dtor and ProcessPed 0x6a2250
    int m_getOutOfChairInterval;                     // +0x8 time to sit (-1: until told to stop) (gta-reversed, by use)
    InteriorInfo_t* m_pInteriorInfo;         // +0xc (gta-reversed, by use)
    unsigned char m_sitInChairInstantly;          // +0x10 play the sit anim first (gta-reversed, by use)
    char pad_11[3];
    CAnimBlendAssociation* m_pAnim; // +0x14 anim (gta-reversed, by use)
    int anim_ended_id;                    // +0x18 id of the anim that ended (-1: none)
    CTaskTimer sit_timer;                 // +0x1c sit timer
    char follow_up_anim;                   // +0x28 the follow-up anim runs
    char field_29;                   // +0x29 done
    char leaving;                   // +0x2a leaving
    char pad_2b;
};
typedef char CTaskInteriorSitInChair_size_check[sizeof(CTaskInteriorSitInChair) == 0x2c || sizeof(void*) != 4 ? 1 : -1];

class CTaskLeanOnVehicle : public CTaskSimple { // vtable 0x8bac5c
public:
    bool ProcessPed(CPed* p);                    // 0x68d760
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x6899b0
    CTask* Clone();                              // 0x6898f0
    ~CTaskLeanOnVehicle();
    CTaskLeanOnVehicle(CVehicle* veh, int duration, char skipLeanIn); // 0x6897f0
    int GetTaskType();
    CVehicle* m_Vehicle; // +0x8 the vehicle (0 sets field_2a) (gta-reversed, by use)
    int m_LeanAnimDurationInMs;          // +0xc lean duration in ms (-1: none), starts field_1c (gta-reversed, by use)
    char m_SkipLeanIn;        // +0x10 skips the first lean-in anim (gta-reversed, by use)
    char pad_11[3];
    CAnimBlendAssociation* field_14; // +0x14 anim
    int m_LastAnimId;                    // +0x18 id of the anim that ended (-1: none) (gta-reversed, by use)
    CTaskTimer m_LeanTimer;                 // +0x1c lean timer (gta-reversed, by use)
    char m_IsFinished;                   // +0x28 the lean-out anim ended (0x689a10) (gta-reversed, by use)
    char m_IsLeanOutRequested;                   // +0x29 abort requested (0x6899f9) (gta-reversed, by use)
    char finished;                   // +0x2a finished
};

class CTaskSimpleAnim : public CTaskSimple { // vtable 0x8b82f0
public:
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x639e50
    ~CTaskSimpleAnim();                          // 0x639da0 detaches the anim (+0x8)
    CTaskSimpleAnim(char);
    CAnimBlendAssociation* m_pAnim; // +0x8 (gta-reversed m_pAnim)
    char field_c; // +0xc
};

// fields (+0x10 group, +0x14 id, +0x18 blend delta, +0x1c task type) reached through casts
class CTaskSimpleRunAnim : public CTaskSimpleAnim { // vtable 0x8b8318
public:
    CTaskSimpleRunAnim(int, int, float, short, const char*, char);              // 0x639fd0
    CTaskSimpleRunAnim(int group, int id, float blend, char b);                 // 0x639f80
    CTask* Clone();                                                             // 0x63ae20
    int GetTaskType();
    bool ProcessPed(CPed*); // 0x63b290 starts the anim once, done when it finished (+0xc bit 0)
    void BlendInAnim(CPed* ped); // 0x63a020 blends the anim in, finish callback 0x639f60
    int m_nAnimGroup;          // +0x10 anim group (gta-reversed, by use)
    int m_nAnimId;           // +0x14 anim id (gta-reversed, by use)
    float m_fBlendDelta;         // +0x18 blend delta (gta-reversed, by use)
    short m_nTaskType;         // +0x1c task type (the 0x639f80 ctor: 0x190) (gta-reversed, by use)
    char pad_1e;
    char field_1f; // +0x1f
};
typedef char CTaskSimpleRunAnim_size_check[sizeof(CTaskSimpleRunAnim) == 0x20 || sizeof(void*) != 4 ? 1 : -1];

class CTaskSimpleRunTimedAnim : public CTaskSimpleAnim { // vtable 0x8b8368
public:
    CTaskSimpleRunTimedAnim(int, int, float, float, int, short, const char*, char); // 0x63a2c0
    CTaskSimpleRunTimedAnim(int, int, float, float, int, char);                     // 0x63a250
    CTask* Clone();                                                                 // 0x63af90
    int GetTaskType();
    bool ProcessPed(CPed*); // 0x63b3d0
    void BlendInAnim(CPed* ped); // 0x63a330 blends the anim in, delete callback 0x639f60
    int m_animGrpId;           // +0x10 anim group (names: gta-reversed m_animGrpId, paired by offset)
    int m_animId;           // +0x14 anim id (gta-reversed, by use)
    float m_blendDelta;         // +0x18 blend delta (gta-reversed, by use)
    float m_unused1;         // +0x1c unused1 (gta-reversed, by use)
    int m_durationMs;           // +0x20 duration ms (gta-reversed, by use)
    CTaskTimer field_24;    // +0x24 start/length/set/reset (ProcessPed 0x63b3d0); its ctor runs between +0x20 and +0x30 in both ctors
    unsigned short task_type; // +0x30 task type (GetTaskType, read unsigned: movzx)
    char pad_32;
    char field_33; // +0x33
};
typedef char CTaskSimpleRunTimedAnim_size_check[sizeof(CTaskSimpleRunTimedAnim) == 0x34 || sizeof(void*) != 4 ? 1 : -1]; // Clone allocates 0x34

// a looped anim with a time window (+0x4c/+0x50 scaled by the anim's +0x14 +0x10 into +0x54/+0x58); cleared timer at +0x60
class CTaskSimpleRunAnimLoopedMiddle : public CTaskSimpleAnim { // vtable 0x8b8390
public:
    CTaskSimpleRunAnimLoopedMiddle(int, int, float, float, float, int, char);                      // 0x63a370
    CTaskSimpleRunAnimLoopedMiddle(const char*, const char*, int, float, float, float, int, char); // 0x63a400
    CTask* Clone();                                                                                // 0x63b020
    int GetTaskType();                                                                             // 0x63a3e0
    bool ProcessPed(CPed*);                                                                        // 0x63b4c0
    __declspec(noinline) void BlendInAnim(CPed* ped);                                              // 0x63a4e0 blends the anim in (hierarchy +0x44 or group/id), finish callback 0x639f60; noinline: called from ProcessPed
    int field_10;
    int anim_id; // anim id
    int field_18;      // +0x18 (ctor 0x63a400: the third argument; 0 from 0x63a370)
    char anim_name[0x18]; // +0x1c anim name
    char block_name[0x10]; // +0x34 block name
    void* anim_hierarchy; // +0x44 anim hierarchy (GetAnimation)
    float blend_delta; // +0x48 blend delta
    float field_4c;
    float field_50;
    float field_54;
    float field_58;
    int field_5c;
    CTaskTimerData field_60;         // +0x60 (start, +0x64 length, +0x68 running)
    unsigned short field_6c; // +0x6c set to 0x1a8 by both ctors (0x63a370 / 0x63a400); Clone 0x63b020 allocates 0x70
};

class CTaskSimpleNone : public CTaskSimple { // vtable 0x8a3650
public:
    CTaskSimpleNone() {} // 0x468440; inlined at every call site in the original (0x468440 itself is never called)
    ~CTaskSimpleNone() {}
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    bool ProcessPed(CPed* p);
    CTask* Clone();
};

class CTaskSimpleAbseil : public CTaskSimpleRunAnim { // vtable 0x8ba568
public:
    CTaskSimpleAbseil() : CTaskSimpleRunAnim(0, 152, 4.0f, 423, "Abseil", 0) {} // inline: rebuilt from the copy in Clone
    CTask* Clone();
    virtual bool IsInterruptable(int a0); // 0x67f960 (false)
};

class CTaskSimpleAchieveHeading : public CTaskSimple { // vtable 0x8baf04
public:
    ~CTaskSimpleAchieveHeading() {}
    CTaskSimpleAchieveHeading(float, float, float); // 0x6914d0
    CTask* Clone(); // 0x6967b0
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x691560
    bool ProcessPed(CPed* ped);                  // 0x691740
    void SetUpIK(CPed* ped);                 // 0x6915d0 look along the heading
    void QuitIK(CPed* ped);                 // 0x691520 the look (flag 1) aborted
    float m_DesiredHeadingRad;                               // +0x8 (gta-reversed, by use)
    float m_HeadingChangeRate;                               // +0xc (gta-reversed, by use)
    float m_HeadingToleranceRad;                              // +0x10 (gta-reversed, by use)
    unsigned char field_14;                      // +0x14
};

class CTaskSimpleAffectSecondaryBehaviour : public CTaskSimple { // vtable 0x8bbe18
public:
    bool ProcessPed(CPed* p);               // 0x6bf510
    CTask* Clone();                         // 0x6c0c50
    ~CTaskSimpleAffectSecondaryBehaviour(); // 0x6bf4b0
    CTaskSimpleAffectSecondaryBehaviour(char, int, CTask*); // 0x6bf460
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    char m_bAdd; // +0x8 (gta-reversed, by use)
    char pad_9[0x3];
    int m_secTaskType;  // +0xc (gta-reversed, by use)
    CTask* m_task; // +0x10 the secondary task to clone in (gta-reversed, by use)
};

class CTaskSimpleArrestPed : public CTaskSimple { // vtable 0x8bbc74
public:
    bool ProcessPed(CPed* ped);                  // 0x6b8ab0
    CTaskSimpleArrestPed(CPed* ped);             // 0x6b8810
    void StartArrestAnim(CPed* ped);                   // 0x6b89e0 (called from ProcessPed with this = the task; sets +0x10, the arrest anim)
    CTask* Clone();                              // 0x6b9d60
    ~CTaskSimpleArrestPed();                     // 0x6b8880
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x6b8930
    int GetTaskType();
    CPed* m_Ped; // +0x8 (gta-reversed, by use)
    char m_bFinished;  // +0xc anim finished (0x6b89c0) (gta-reversed, by use)
    char pad_d[0x3];
    CAnimBlendAssociation* m_Assoc; // +0x10 the arrest anim (0x6b89e0) (gta-reversed, by use)
public:
    static void FinishAnimArrestPedCB(CAnimBlendAssociation* a0, void* d); // 0x6b89c0
};

class CTaskSimpleBeHit : public CTaskSimple { // vtable 0x8b8674
public:
    CTaskSimpleBeHit(CEntity* attacker, int a, int b, int c); // 0x640540
    ~CTaskSimpleBeHit();                                          // 0x6405d0
    CTask* Clone();                                               // 0x643270
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x640650
    bool ProcessPed(CPed* p);                    // 0x640800
    void StartHitAnim(CPed* ped);                 // 0x6406e0 picks (+0x10, +0x14) and starts the hit anim
    void AnimAdded(int animId, int animGroup, bool added); // 0x4c1510 anim_id, m_nAnimGroup, m_bAnimAdded (name from the Android source: TaskAttack.h, the same three stores)
    CEntity* m_Attacker;                            // +0x8 the attacker (gta-reversed, by use)
    char m_bIsFinished;                                // +0xc finished (gta-reversed, by use)
    char m_bAnimAdded;                                // +0xd anim started (gta-reversed, by use)
    char pad_e[0x2];
    int anim_id;                    // +0x10 anim id (0xbf: not chosen yet)
    int m_nAnimGroup;                    // +0x14 anim group (gta-reversed, by use)
    int m_eHitZone;                    // +0x18 (gta-reversed, by use)
    int m_nHitPower;                    // +0x1c (gta-reversed, by use)
    int m_nDirn;                    // +0x20 (gta-reversed, by use)
    CAnimBlendAssociation* m_Anim; // +0x24 the anim (gta-reversed, by use)
public:
    static void FinishAnimBeHitCB(CAnimBlendAssociation* a0, void* data); // 0x6406c0
};
typedef char CTaskSimpleBeHit_size_check[sizeof(CTaskSimpleBeHit) == 0x28 || sizeof(void*) != 4 ? 1 : -1];

void DefaultAnimCB(CAnimBlendAssociation*, void*); // 0x4db9e0, an empty function used as a callback
class CTaskSimpleBeHitWhileMoving : public CTaskSimple { // vtable 0x8b8624
public:
    CTaskSimpleBeHitWhileMoving(int a0, int a1)
        : field_8(0), field_c(a0), field_10(a1), field_14(0) {}
    // inline too (the deleting destructor 0x6461a0 holds its body; 0x63faa0 is the out-of-line copy):
    // the playing animation is faded out and left to delete itself
    ~CTaskSimpleBeHitWhileMoving() {
        if (field_14) {
            field_14->blendDelta = -4.0f;
            field_14->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        }
    }
    int GetTaskType();
    void StartAnim(CPed*); // 0x63fb90
    bool ProcessPed(CPed*);
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*); // 0x63fb10
    char field_8;                          // +0x8
    char pad_9[0x3];
    int field_c;    // +0xc
    int field_10;   // +0x10
    CAnimBlendAssociation* field_14; // +0x14 the playing animation
public:
    static void FinishAnimBeHitWhileMovingCB(CAnimBlendAssociation* anim, void* data); // 0x63fb70
};

class CTaskSimpleBeKickedOnGround : public CTaskSimple { // vtable 0x8b85fc
public:
    CTask* Clone();                 // 0x643120
    ~CTaskSimpleBeKickedOnGround(); // 0x63f860
    CTaskSimpleBeKickedOnGround();
    int GetTaskType();
    void StartAnim(CPed*); // 0x63f950
    bool ProcessPed(CPed*);
    bool MakeAbortable(CPed*, int, CEvent*); // 0x63f8d0
    char field_8;                          // +0x8
    char pad_9[0x3];
    CAnimBlendAssociation* m_Anim; // +0xc the anim (m_Anim in gta-reversed)
public:
    static void FinishAnimBeKickedOnGroundCB(CAnimBlendAssociation* a0, void* p1); // 0x63f930
};

class CTaskSimpleBikeJacked : public CTaskSimple { // vtable 0x8ba05c (0x2c)
public:
    CTaskSimpleBikeJacked(CVehicle* veh, int door, int a2, CPed* ped, bool a4); // 0x66dd50
    ~CTaskSimpleBikeJacked();                                                             // 0x66ddf0
    CTask* Clone();                                                                       // 0x66f710
    int GetTaskType();
    bool MakeAbortable(CPed*, int, CEvent*);
    bool ProcessPed(CPed* ped);     // 0x672a80
    bool SetPedPosition(void* ped); // 0x66dec0
    char m_animWasPlayed;                   // +0x8 anim finished (set by the finish callback 0x66def0) (gta-reversed, by use)
    char pad_9[3];
    CAnimBlendAssociation* field_c; // +0xc anim
    int m_secondAnimId;                   // +0x10 anim id (0xbf: none) (gta-reversed, by use)
    CVehicle* m_vehicle;             // +0x14 vehicle (referenced) (gta-reversed, by use)
    int m_door;                   // +0x18 door (gta-reversed, by use)
    int m_time;                   // +0x1c (gta-reversed, by use)
    CPed* m_jacker;                 // +0x20 ped (referenced) (gta-reversed, by use)
    char m_isVictimDriver;                  // +0x24 (gta-reversed, by use)
    char pad_25[3];
    class CDriveTarget* m_taskUtilityLineUpPedWithCar; // +0x28 a 0x1c drive target (0x676300), deleted by the dtor
public:
    static void FinishAnimBikeHitCB(CAnimBlendAssociation* assoc, void* data); // 0x66def0
};
typedef char CTaskSimpleBikeJacked_size_check[sizeof(CTaskSimpleBikeJacked) == 0x2c || sizeof(void*) != 4 ? 1 : -1];

class CTaskSimpleCarAlign : public CTaskSimple { // vtable 0x8b9ccc
public:
    CTaskSimpleCarAlign(CVehicle* veh, CVector* doorPos, int door, CLineUp* a); // 0x66aab0 (0x28)
    ~CTaskSimpleCarAlign();                                                   // 0x66ab50 (deleting 0x670280)
    CTask* Clone();                                                           // 0x66eaf0
    int GetTaskType();
    bool MakeAbortable(CPed*, int, CEvent*);
    bool ProcessPed(CPed* p);         // 0x673d00
    bool SetPedPosition(void* p);     // 0x66abf0
    void TurnPed_66ac30(CPed* ped);   // 0x66ac30
    void StartAnim_670300(CPed* ped); // 0x670300
    char anim_finished;                     // +0x8 set to 1 by the anim finish callback 0x66adc0
    char pad_9[0x3];
    CAnimBlendAssociation* m_anim; // +0xc the align anim (blend +0x1c set to -1000 on abort) (gta-reversed, by use)
    CVehicle* m_veh;             // +0x10 the vehicle (ctor argument 1; referenced) (gta-reversed, by use)
    CVector m_doorPos;               // +0x14 the door position (ctor argument 2, copied) (gta-reversed, by use)
    int m_door;                   // +0x20 the door (ctor argument 3) (gta-reversed, by use)
    CLineUp* m_lineUpTask;              // +0x24 the line-up helper (0x677940; ctor argument 4, an int) (gta-reversed, by use)
};
typedef char CTaskSimpleCarAlign_size_check[sizeof(CTaskSimpleCarAlign) == 0x28 || sizeof(void*) != 4 ? 1 : -1];

class CTaskSimpleCarCloseDoorFromInside : public CTaskSimple { // vtable 0x8b9d6c
public:
    ~CTaskSimpleCarCloseDoorFromInside();
    CTaskSimpleCarCloseDoorFromInside(CVehicle* a0, int a1, CLineUp* a2) {
        field_8 = 0;
        field_c = 0;
        field_10 = a0;
        field_14 = a1;
        field_18 = a2;
        if (field_10) ((CEntity*)field_10)->RegisterReference((CEntity**)&field_10);
    } // inline: rebuilt from the copy in Clone
    void GetAnimIds_66b420(int* group, int* anim); // 0x66b420
    void StartAnim_670850(CPed* ped);              // 0x670850
    int GetTaskType();
    bool SetPedPosition(void*);
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*); // 0x6707f0
    bool ProcessPed(CPed*);                // 0x673ff0
    char field_8;                          // +0x8
    char pad_9[0x3];
    CAnimBlendAssociation* field_c; // +0xc anim (the close-door anim, see CloseDoorInAnimFinished_66b4a0)
    CVehicle* field_10;    // +0x10
    int field_14;          // +0x14
    CLineUp* field_18;     // +0x18
};

class CTaskSimpleCarCloseDoorFromOutside : public CTaskSimple { // vtable 0x8b9d94
public:
    ~CTaskSimpleCarCloseDoorFromOutside(); // 0x66b580
    CTaskSimpleCarCloseDoorFromOutside(CVehicle* vehicle, int door, CLineUp* lineUp); // 0x66b500
    int GetTaskType();
    bool SetPedPosition(void*);
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*);         // 0x670970
    void GetAnimIds_66b610(int* group, int* anim); // 0x66b610
    void StartAnim_6709e0(CPed* ped);              // 0x6709e0
    bool ProcessPed(CPed*);                        // 0x6740e0
    char m_animHasFinished;                                  // +0x8 (gta-reversed, by use)
    char pad_9[0x3];
    CAnimBlendAssociation* m_anim; // +0xc the anim (gta-reversed m_anim)
    CVehicle* m_veh;    // +0x10 (gta-reversed, by use)
    int m_door;          // +0x14 (gta-reversed, by use)
    CLineUp* m_lineUpTask;     // +0x18 (gta-reversed, by use)
public:
    static void FinishAnimCarCloseDoorFromOutsideCB(CAnimBlendAssociation* a0, void* data); // 0x66b690 (anim callback)
};

class CTaskSimpleCarDrive: public CTaskSimple { // vtable 0x8b9908 (0x60 bytes, Clone 0x6618a0)
public:
    CTaskSimpleCarDrive(CVehicle* veh, CLineUp* utility, bool driveAnyCar); // 0x65fb50
    ~CTaskSimpleCarDrive();                                // 0x65fc50
    CTask* Clone();                                        // 0x6618a0
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);          // 0x65fe70
    bool ProcessPed(CPed* ped);                           // 0x669290
    bool SetPedPosition(void* p);                         // 0x65ff60
    void TriggerIK(CPed* ped);                          // 0x65fcf0 now and then a look at the player / the target car (gta-reversed, by behaviour)
    void StopIKLook(CPed* ped);                          // 0x65fe40 the ped's IK look (0xca21e0) stopped in 250
    void GetIdleTiming(CPed* ped, int* start, int* period); // 0x6600b0 +0x20 / +0x28 of the ped's 0x2c5 task
    void UpdateBopping();                                   // 0x660110 the phase (+0x2c) and side (+0x30) of the +0x20 period (gta-reversed, by behaviour)
    void StartAnimDoorCloseRolling(CPed* ped);                          // 0x666e40 the start anim (0x182), finish callback 0x660030
    void StartBopping(CPed* ped);                          // 0x666ea0
    void HeadTurn(CPed* ped, bool a, float distSq);    // 0x666fe0 the head turn (+0x3c..+0x44)
    void PlayInCarIdleAnims(CPed* ped, bool a, float distSq);    // 0x667220 the in-car idle anims
    void ProcessBopping(CPed* ped, bool a);                  // 0x6675d0 (gta-reversed, by behaviour)
    CVehicle* m_pVehicle;                                    // +0x8 the vehicle (gta-reversed, by use)
    CAnimBlendAssociation* m_pAnimCloseDoorRolling;                       // +0xc the start anim (0x666e40; gta-reversed m_pAnimCloseDoorRolling)
    class CDriveTarget* m_pTaskUtilityLineUpPedWithCar;   // +0x10 a 0x1c object (0x676300), deleted by the dtor (gta-reversed, by use)
    int timer_start;                                         // +0x14 (a CTaskTimerData {start, length, set} embedded at +0x14..+0x1c, see 0x669290; not gta-reversed's CTaskTimer*)
    int timer_length;                                         // +0x18
    short timer_set;                                       // +0x1c
    char pad_1e[2];
    int m_nBoppingStartTime; // +0x20 -1 in the ctor (gta-reversed, by use)
    char pad_24[4];
    int m_nBoppingEndTime;      // +0x28 the period (gta-reversed, by use)
    float m_fBoppingProgress;    // +0x2c the phase in it (0..1) (gta-reversed, by use)
    int m_nBoppingCompletedTimes;      // +0x30 odd period (gta-reversed, by use)
    unsigned field_34; // +0x34 a time
    int field_38;      // +0x38 1 or 2
    float m_fHeadBoppingOrientation;    // +0x3c (gta-reversed, by use)
    float m_fRandomHeadBoppingMultiplier;    // +0x40 (gta-reversed, by use)
    float m_fHeadBoppingFactor;    // +0x44 (gta-reversed, by use)
    unsigned field_48; // +0x48 a time
    int m_nTimePassedSinceCarUpSideDown;      // +0x4c (gta-reversed, by use)
    int field_50;      // +0x50
    int field_54;      // +0x54
    short field_58;    // +0x58
    char pad_5a[2];
    unsigned char field_5c; // +0x5c flags
    char pad_5d[3];
public:
    static void FinishAnimCloseDoorRollingCB(CAnimBlendAssociation* assoc, void* data); // 0x660030
};
typedef char CTaskSimpleCarDrive_size_check[sizeof(CTaskSimpleCarDrive) == 0x60 || sizeof(void*) != 4 ? 1 : -1];

class CTaskSimpleCarDriveTimed : public CTaskSimpleCarDrive { // vtable 0x8a37b8
public:
    CTaskSimpleCarDriveTimed(CVehicle* veh, int duration); // 0x46fe80
    ~CTaskSimpleCarDriveTimed();
    CTask* Clone();
    int GetTaskType();
    bool ProcessPed(CPed* ped);
    int duration;       // +0x60
    CTaskTimer timer;   // +0x64
};
typedef char CTaskSimpleCarDriveTimed_size_check[sizeof(CTaskSimpleCarDriveTimed) == 0x70 || sizeof(void*) != 4 ? 1 : -1];

class CTaskSimpleCarFallOut : public CTaskSimple { // vtable 0x8ba084
public:
    bool SetPedPosition(void* p);                                  // 0x66e000
    bool ProcessPed(CPed* p);                                      // 0x6749b0
    bool MakeAbortable(CPed* a, int b, CEvent* c);                   // 0x672dd0
    CTask* Clone();                                                // 0x66f780
    CTaskSimpleCarFallOut(CVehicle* veh, int door, CLineUp* a); // 0x66df20 (0x1c)
    ~CTaskSimpleCarFallOut();
    int GetTaskType();
    void GetAnimIds_66e050(int* group, int* anim); // 0x66e050
    void StartAnim_672e50(CPed* ped);              // 0x672e50
    char m_HasFinished;                                  // +0x8 anim finished (gta-reversed, by use)
    char pad_9[3];
    CAnimBlendAssociation* m_Anim; // +0xc anim (gta-reversed, by use)
    CVehicle* field_10;             // +0x10
    int m_Door;                   // +0x14 door (gta-reversed, by use)
    CLineUp* m_LineUpUtility;              // +0x18 (gta-reversed, by use)
};

class CTaskSimpleCarForcePedOut : public CTaskSimple { // vtable 0x8b9f28
public:
    bool ProcessPed(CPed* p);                              // 0x66c8e0
    CTask* Clone();                                        // 0x66f2f0
    CTaskSimpleCarForcePedOut(CVehicle* veh, int door); // 0x66c800 (0x10)
    ~CTaskSimpleCarForcePedOut();
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    CVehicle* m_Veh;    // +0x8
    int m_Door;          // +0xc door (gta-reversed, by use)
};

class CTaskSimpleCarGetIn : public CTaskSimple { // vtable 0x8b9dbc
public:
    CTaskSimpleCarGetIn(CVehicle* a0, int a1, CLineUp* a2) {
        m_finished = 0;
        m_anim = 0;
        m_veh = a0;
        m_door = a1;
        m_lineUpTask = a2;
        if (m_veh) ((CEntity*)m_veh)->RegisterReference((CEntity**)&m_veh);
    } // inline: rebuilt from the copy in Clone (out of line: 0x66b6b0)
    ~CTaskSimpleCarGetIn(); // 0x66b730 (deleting: 0x670c00)
    int GetTaskType();
    bool MakeAbortable(CPed*, int, CEvent*);
    CTask* Clone();                   // 0x66ee90
    bool ProcessPed(CPed*);           // 0x674180
    bool SetPedPosition(void*);       // 0x66b7d0
    void StartAnim_670c80(CPed* ped); // 0x670c80
    float GetAnimProgress();              // 0x66b7f0 progress of the anim: 1 when done
    char m_finished;                     // +0x8 (gta-reversed, by use)
    char pad_9[0x3];
    CAnimBlendAssociation* m_anim; // +0xc the get-in anim (gta-reversed m_anim)
    char pad_10[0x8];
    CVehicle* m_veh;    // +0x18 (gta-reversed, by use)
    int m_door;          // +0x1c (gta-reversed, by use)
    CLineUp* m_lineUpTask;     // +0x20 the line-up helper (gta-reversed m_lineUpTask, a CTaskUtilityLineUpPedWithCar*; ctor argument 3)
};

class CTaskSimpleCarGetOut : public CTaskSimple { // vtable 0x8b9ed4
public:
    CTaskSimpleCarGetOut(CVehicle* veh, int door, CLineUp* a); // 0x66c290 (0x20)
    ~CTaskSimpleCarGetOut();                                      // 0x66c310
    CTask* Clone();                                               // 0x66f240
    bool ProcessPed(CPed* ped);                                   // 0x6742f0
    bool SetPedPosition(void* ped);                               // 0x66c3b0
    void GetAnimIds_66c3f0(int* group, int* anim);                // 0x66c3f0
    void StartAnim_671a10(CPed* ped);                             // 0x671a10
    int GetTaskType();
    bool MakeAbortable(CPed*, int, CEvent*);
    char anim_finished; // +0x8 anim finished
    char field_9; // +0x9 (0x6754f0)
    char pad_a[2];
    CAnimBlendAssociation* field_c; // +0xc anim
    char upside_down;                  // +0x10 upside down
    char pad_11[3];
    CVehicle* m_veh;    // +0x14 vehicle (referenced) (gta-reversed, by use)
    int m_door;          // +0x18 door (gta-reversed, by use)
    CLineUp* m_taskLineUp;     // +0x1c (gta-reversed, by use)
public:
    static void FinishAnimCarGetOutCB(CAnimBlendAssociation* assoc, void* data); // 0x66c530
};

class CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse : public CTaskSimple { // vtable 0x8b9e5c
public:
    CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse(CVehicle* veh, int door, CVector* target, int moveState);    // 0x66be00
    ~CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse();                                                          // 0x66bf10 (deleting 0x670f40)
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    bool ProcessPed(CPed* ped);                           // 0x670fc0
    void ComputeTarget(CVector* out);                       // 0x66c000 a point between the vehicle and its door (gta-reversed, by behaviour)
    CTask* Clone();                                       // 0x66bf80
    class CTaskSimpleGoToPoint* m_TaskGoToPoint;                  // +0x8 a go-to-point task (+0xc target, +0x18 radius, +0x1c flags), owned (gta-reversed, by use)
    class CTaskSimpleCarWaitForDoorNotToBeInUse* m_TaskWaitForDoor; // +0xc owned (gta-reversed, by use)
};

class CDriveTarget;
class CTaskSimpleCarJumpOut : public CTaskSimple { // vtable 0x8b9efc
public:
    ~CTaskSimpleCarJumpOut();
    CTaskSimpleCarJumpOut(CVehicle*, int, CDriveTarget*);    // 0x671a70
    void ComputeAnimID(int* group, int* anim); // 0x66c770 the jump-out anim (by +0x18) in the vehicle's anim group (gta-reversed, by behaviour)
    void StartJumpOutAnim(CPed* ped);             // 0x671b90 starts the jump-out anim (finish callback 0x66c7e0)
    int GetTaskType();
    CTask* Clone();                        // 0x673540
    bool MakeAbortable(CPed*, int, CEvent*); // 0x66c5d0
    bool ProcessPed(CPed*);                // 0x6743e0
    bool SetPedPosition(void*);            // 0x66c660
    char m_finishedAnim;                          // +0x8 (gta-reversed, by use)
    char pad_9[3];
    CAnimBlendAssociation* field_c; // +0xc
    CVehicle* field_10;             // +0x10 the vehicle (referenced)
    float m_initialVehSpeed;                 // +0x14 the vehicle's speed at the start (gta-reversed, by use)
    int m_door;                   // +0x18 door (gta-reversed, by use)
    short field_1c;                 // +0x1c
    char pad_1e[2];
    CDriveTarget* field_20; // +0x20
public:
    static void FinishAnimCarJumpOutCB(CAnimBlendAssociation* assoc, void* data); // 0x66c7e0
};

class CTaskSimpleCarOpenDoorFromOutside : public CTaskSimple { // vtable 0x8b9cf4
public:
    CTaskSimpleCarOpenDoorFromOutside(CVehicle* veh, int door, CLineUp* a, bool b); // 0x66ade0 (0x24)
    ~CTaskSimpleCarOpenDoorFromOutside();                                         // 0x66ae70 (deleting 0x6703f0)
    CTask* Clone();                                                               // 0x66eba0
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x670420
    bool ProcessPed(CPed* p);                    // 0x673d40
    bool SetPedPosition(void*);
    void GetAnimIds_66af20(int* group, int* anim);            // 0x66af20
    static void FinishAnimCB_66afb0(CAnimBlendAssociation* assoc, void* data); // 0x66afb0 anim finish callback (pushed by 0x6704b0)
    void StartAnim_6704b0(CPed* ped);                         // 0x6704b0
    char m_finished;                                             // +0x8 anim finished (gta-reversed, by use)
    char pad_9[3];
    CAnimBlendAssociation* m_anim;         // +0xc anim (gta-reversed, by use)
    CVehicle* m_veh;    // +0x10 vehicle (referenced) (gta-reversed, by use)
    int m_door;          // +0x14 door (gta-reversed, by use)
    bool m_disallowPlayerDriverToExitCar;         // +0x18 (gta-reversed, by use)
    char m_hasSetPlayerCanExitCarFlag;         // +0x19 the player's flag 0x4000000 (+0x474) taken (gta-reversed, by use)
    char pad_1a[2];
    CLineUp* m_lineUpTask; // +0x1c (gta-reversed, by use)
    float m_doorOpenAngleRatio;    // +0x20 the door's open ratio at the start (gta-reversed, by use)
};

class CTaskSimpleCarOpenLockedDoorFromOutside : public CTaskSimple { // vtable 0x8b9d1c
public:
    CTaskSimpleCarOpenLockedDoorFromOutside(CVehicle* a0, int a1, CDriveTarget* a2) {
        m_hasAnimFinished = 0;
        m_anim = 0;
        m_veh = a0;
        m_door = a1;
        line_up = (CLineUp*)a2;
        if (m_veh) ((CEntity*)m_veh)->RegisterReference((CEntity**)&m_veh);
    } // inline: rebuilt from the copy in Clone
    ~CTaskSimpleCarOpenLockedDoorFromOutside(); // 0x66b0d0 (deleting 0x670550)
    void StartAnim_6705d0(CPed* ped);           // 0x6705d0
    int GetTaskType();
    bool MakeAbortable(CPed*, int, CEvent*);
    CTask* Clone();
    bool ProcessPed(CPed*); // 0x673f10
    bool SetPedPosition(void*);
    char m_hasAnimFinished; // +0x8 (gta-reversed, by use)
    char pad_9[0x3];
    CAnimBlendAssociation* m_anim; // +0xc the anim (gta-reversed m_anim)
    CVehicle* m_veh;    // +0x10 (gta-reversed, by use)
    int m_door;          // +0x14 (gta-reversed, by use)
    CLineUp* line_up;    // +0x18 the CDriveTarget ctor argument (same object as CLineUp, LineUp.h)
};

class CTaskSimpleCarSetPedInAsDriver : public CTaskSimple { // vtable 0x8b9eac
public:
    CTaskSimpleCarSetPedInAsDriver(CVehicle* veh, CLineUp* a1); // 0x66c1a0
    ~CTaskSimpleCarSetPedInAsDriver();                        // 0x66c230
    CTask* Clone();                                           // 0x66f190
    bool ProcessPed(CPed* ped);                               // 0x671530
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    char field_8; // +0x8
    char pad_9[3];
    CAnimBlendAssociation* m_pAnim; // +0xc (gta-reversed m_pAnim; the ctor zeroes it, ProcessPed does not touch it)
    CVehicle* m_pTargetVehicle;    // +0x10 the vehicle (referenced) (gta-reversed, by use)
    CLineUp* m_pUtility;     // +0x14 the line-up helper (gta-reversed m_pUtility; ctor argument 2, passed on to CTaskSimpleCarDrive)
    char m_bWarpingInToCar;       // +0x18 (gta-reversed, by use)
    char m_nDoorFlagsToClear;         // +0x19 (gta-reversed, by use)
    char m_nNumGettingInToClear;         // +0x1a (gta-reversed, by use)
};

class CTaskSimpleCarSetPedInAsPassenger : public CTaskSimple { // vtable 0x8b9e84
public:
    CTaskSimpleCarSetPedInAsPassenger(CVehicle* veh, int a1, CLineUp* a2); // 0x66c0b0
    ~CTaskSimpleCarSetPedInAsPassenger(); // 0x66c140
    CTask* Clone();             // 0x66f0d0
    bool ProcessPed(CPed* ped); // 0x671150
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    char field_8; // +0x8
    char pad_9[3];
    CAnimBlendAssociation* m_Anim; // +0xc
    CVehicle* m_TargetVehicle;    // +0x10 the vehicle (referenced) (gta-reversed, by use)
    int m_TargetDoor;          // +0x14 (gta-reversed, by use)
    CLineUp* m_Utility;     // +0x18
    char m_WarpingInToCar;        // +0x1c (gta-reversed, by use)
    char m_DoorFlagsToClear;         // +0x1d (gta-reversed, by use)
    char m_NumGettingInToClear;         // +0x1e (gta-reversed, by use)
};

class CTaskSimpleCarSetPedOut : public CTaskSimple { // vtable 0x8b9f50
public:
    CTaskSimpleCarSetPedOut(CVehicle* veh, int a1, char a2); // 0x66c9a0
    ~CTaskSimpleCarSetPedOut(); // 0x66ca30
    CTask* Clone(); // 0x66f370
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    bool ProcessPed(CPed* ped); // 0x66cdf0
    CVehicle* field_8;          // +0x8 the vehicle (referenced)
    int field_c;                // +0xc
    char field_10;              // +0x10
    char field_11;              // +0x11
    char field_12;              // +0x12
    char field_13;              // +0x13
    unsigned char field_14;              // +0x14
    char field_15;              // +0x15
public:
    static void PositionPedOutOfCollision(CPed* ped, CVehicle* veh, int door); // 0x66ca90
};

class CTaskSimpleCarSetPedSlowDraggedOut : public CTaskSimple { // vtable 0x8b9fd4
public:
    bool ProcessPed(CPed* p);                                       // 0x672160
    CTask* Clone();                                                 // 0x66f580
    CTaskSimpleCarSetPedSlowDraggedOut(CVehicle* veh, int door); // 0x66d490 (0x10)
    ~CTaskSimpleCarSetPedSlowDraggedOut();
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    CVehicle* field_8;    // +0x8
    int field_c;          // +0xc door
};

class CTaskSimpleCarSetTempAction : public CTaskSimpleCarDrive { // vtable 0x8b9a8c
public:
    CTaskSimpleCarSetTempAction(CVehicle* veh, int action, int time); // 0x661110 (0x68)
    ~CTaskSimpleCarSetTempAction() {}                                 // inlined into the deleting dtor 0x668060
    CTask* Clone();                                                      // 0x661ca0
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x6611e0
    bool ProcessPed(CPed* ped);                  // 0x66a250
    int m_TempAct;                                // +0x60 the temp action (gta-reversed, by use)
    int m_DurMs;                                // +0x64 its time (gta-reversed, by use)
};

class CTaskSimpleCarShuffle : public CTaskSimple { // vtable 0x8b9de4
public:
    CTaskSimpleCarShuffle(CVehicle* a0, int a1, CLineUp* a2) {
        m_IsFinished = 0;
        m_Anim = 0;
        m_Car = a0;
        m_TargetDoor = a1;
        m_LineUpUtility = a2;
        if (m_Car) ((CEntity*)m_Car)->RegisterReference((CEntity**)&m_Car);
    } // inline: some callers inline it; out-of-line copy 0x66b860
    ~CTaskSimpleCarShuffle();         // 0x66b8e0 (deleting 0x670d80)
    void StartAnim_670e00(CPed* ped); // 0x670e00
    int GetTaskType();
    bool MakeAbortable(CPed*, int, CEvent*);
    CTask* Clone();
    bool ProcessPed(CPed*);     // 0x6742c0
    bool SetPedPosition(void*); // 0x66b980
    char m_IsFinished;               // +0x8 (gta-reversed, by use)
    char pad_9[0x3];
    CAnimBlendAssociation* m_Anim;           // +0xc (gta-reversed, by use)
    CVehicle* m_Car;    // +0x10 (gta-reversed, by use)
    int m_TargetDoor;          // +0x14 (gta-reversed, by use)
    CLineUp* m_LineUpUtility;          // +0x18 (gta-reversed, by use)
};

class CTaskSimpleCarSlowBeDraggedOut : public CTaskSimple { // vtable 0x8b9fac
public:
    bool SetPedPosition(void* p);                                                   // 0x671f90
    bool ProcessPed(CPed* p);                                                       // 0x674800
    bool MakeAbortable(CPed* a, int b, CEvent* c);                                    // 0x671f20
    CTask* Clone();                                                                 // 0x66f4d0
    CTaskSimpleCarSlowBeDraggedOut(CVehicle* veh, int door, CLineUp* a, bool b); // 0x66d300 (0x20)
    ~CTaskSimpleCarSlowBeDraggedOut();
    int GetTaskType();
    void GetAnimIds_66d400(int* group, int* anim); // 0x66d400
    void StartAnim_672040(CPed* ped);              // 0x672040
    char anim_finished;                                  // +0x8 anim finished
    char pad_9[3];
    CAnimBlendAssociation* field_c; // +0xc
    CVehicle* field_10;             // +0x10
    int m_Door;                   // +0x14 door (gta-reversed, by use)
    char m_IsDraggedBySelf;                  // +0x18 (gta-reversed, by use)
    char field_19;                  // +0x19 the anim's flag 0x800
    char pad_1a[2];
    CLineUp* m_LineUpUtility; // +0x1c (gta-reversed, by use)
public:
    static void FinishAnimCarSlowBeDraggedOutCB(CAnimBlendAssociation* assoc, void* data); // 0x66d470
};

class CTaskSimpleCarSlowDragPedOut : public CTaskSimple { // vtable 0x8b9f84
public:
    CTaskSimpleCarSlowDragPedOut(CVehicle* veh, int door, CLineUp* a, bool b); // 0x66d0c0 (0x20)
    bool ProcessPed(CPed* p);                                                // 0x6746e0
    bool MakeAbortable(CPed* a, int b, CEvent* c);                             // 0x671d80
    CTask* Clone();                                                          // 0x66f430
    ~CTaskSimpleCarSlowDragPedOut();
    int GetTaskType();
    bool SetPedPosition(void*);
    void GetAnimIds_66d1d0(int* group, int* anim); // 0x66d1d0
    void StartAnim_671df0(CPed* ped);              // 0x671df0
    char m_bAnimFinished;                                  // +0x8 anim finished (gta-reversed, by use)
    char pad_9[3];
    CAnimBlendAssociation* m_AnimAssoc;           // +0xc the anim (m_AnimAssoc in gta-reversed)
    CVehicle* m_Vehicle;    // +0x10 (gta-reversed, by use)
    int m_TargetDoor;          // +0x14 door (gta-reversed, by use)
    CLineUp* field_18;     // +0x18
    char m_bWasPedStatic;         // +0x1c (gta-reversed, by use)
};

class CTaskSimpleCarWaitForDoorNotToBeInUse : public CTaskSimple { // vtable 0x8b9e34
public:
    CTaskSimpleCarWaitForDoorNotToBeInUse(CVehicle* a0, int a1, int a2) { // 0x66bc00
        field_8 = a0;
        field_c = a1;
        field_10 = a2;
        if (field_8) ((CEntity*)field_8)->RegisterReference((CEntity**)&field_8);
    } // inline: some callers inline it; out-of-line copy 0x66bc00 (five `new` sites call it)
    ~CTaskSimpleCarWaitForDoorNotToBeInUse(); // 0x66bc90 (deleting 0x670ed0)
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    CTask* Clone();
    bool ProcessPed(CPed*); // 0x66bd20
    bool SetPedPosition(void*);
    CVehicle* field_8;    // +0x8
    int field_c;          // +0xc
    int field_10;         // +0x10
public:
    static int IsValidTargetDoor(int a0); // 0x66bcf0
    static void CheckDoorsFreeOfPeds(CVehicle* p0, int a1, char* p2, char* p3); // 0x66bd80
};

class CTaskSimpleCarWaitToSlowDown : public CTaskSimple { // vtable 0x8b9e0c
public:
    ~CTaskSimpleCarWaitToSlowDown();
    CTaskSimpleCarWaitToSlowDown(CVehicle* a0, int a1) { // 0x66ba00
        m_TargetVehicle = a0;
        m_SlowType = a1;
        if (m_TargetVehicle) ((CEntity*)m_TargetVehicle)->RegisterReference((CEntity**)&m_TargetVehicle);
    } // inline: rebuilt from the copy in Clone
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*); // 0x66bad0
    bool ProcessPed(CPed*);                // 0x66bb50
    bool SetPedPosition(void*);            // 0x66bb30
    CVehicle* m_TargetVehicle;                     // +0x8 (gta-reversed, by use)
    char pad_c[0x4];
    int m_SlowType; // +0x10 (gta-reversed, by use)
};

class CTaskSimpleChat : public CTaskSimpleRunTimedAnim { // vtable 0x8b7438
public:
    CTaskSimpleChat(int a0) : CTaskSimpleRunTimedAnim(0, 12, 4.0f, -4.0f, a0, 416, "Chat", 0) {} // inline: rebuilt from the copy in Clone
    CTask* Clone();
    virtual bool IsInterruptable(int a0); // 0x611cf0 (false)
};
typedef char CTaskSimpleChat_field_33_check[(intptr_t)&((CTaskSimpleChat*)0)->field_33 == 0x33 || sizeof(void*) != 4 ? 1 : -1];

class CTaskSimpleChoking : public CTaskSimple { // vtable 0x8b864c
public:
    CTaskSimpleChoking(CPed*, unsigned char);                     // 0x63ff80
    ~CTaskSimpleChoking();                                      // 0x640050
    void SetAttacker(CPed* ped, CPed* attacker, unsigned char b); // 0x6403d0 new attacker, choking anim restarted
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*);
    bool ProcessPed(CPed*);
    class CPed* m_Attacker;            // +0x8 the attacker (registered reference; gta-reversed m_Attacker)
    CAnimBlendAssociation* field_c; // +0xc the choking anim
    unsigned m_TimeRemaining;              // +0x10 time left (ms) (gta-reversed, by use)
    int m_TimeStarted;                   // +0x14 start time (gta-reversed, by use)
    unsigned char m_IsTeargas;         // +0x18 (gta-reversed, by use)
    unsigned char finished;         // +0x19 finished
public:
    static void DeleteAnimChokeCB(CAnimBlendAssociation* a0, void* p1); // 0x640180
};

class CTaskSimpleClearLookAt : public CTaskSimple { // vtable 0x8b9398
public:
    ~CTaskSimpleClearLookAt() {}
    CTaskSimpleClearLookAt();
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    CTask* Clone();
    bool ProcessPed(CPed*);
};

class CPlayerPed;
struct RwMatrix;
class CTaskSimpleClimb : public CTaskSimple { // vtable 0x8bb7ec
public:
    // Android TaskJumpFall.h
    static float ms_fHangingOffsetHorz;
    static float ms_fHangingOffsetVert;
    static float ms_fAtEdgeOffsetHorz;
    static float ms_fAtEdgeOffsetVert;
    static float ms_fStandUpOffsetHorz;
    static float ms_fStandUpOffsetVert;
    static float ms_fVaultOffsetHorz;
    static float ms_fVaultOffsetVert;
    static float ms_fMinForStretchGrab; // 0x948e1c
    static CColModel ms_ClimbColModel;    // 0xca6c40
    static CColModel ms_StandupColModel;  // 0xca6c70
    static CColModel ms_VaultColModel;    // 0xca6ca0
    static CColModel ms_FindEdgeColModel; // 0xca6cd0

    // Android CTaskSimpleClimb::TestForClimb: ScanToGrab (0x6abe20) for the ped, then the point is moved to the edge
    // (heading and surface type out); defined in TaskManager.cpp.
    static CEntity* TestForClimb(CPed* ped, CVector* targetPos, float* grabHeading, unsigned char* surfaceType, int launch); // 0x6ac4c0
    CTaskSimpleClimb(CEntity*, float*, float, unsigned char, unsigned char, unsigned char); // 0x6a5840
#ifdef GTA_PORT
    inline ~CTaskSimpleClimb(); // port: not the key function, so the vtable comes from one unit only (TaskInAirAndJump.cpp)
#else
    ~CTaskSimpleClimb();                                                             // 0x6a58f0
#endif
    void StartSpeech(CPed* ped);                                                     // 0x6a5a30 (gta-reversed, by behaviour)
    bool TestForVault(CPed* ped, CVector* pos, float heading);                        // 0x6ac610 the spot is free to climb to (gta-reversed, by behaviour)
    void StartAnim(CPed* ped);                                                     // 0x6a99f0 (receiver: CTaskSimpleClimb::ProcessPed in unit_6ac4b8.cpp)
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*); // 0x6a59a0
    bool ProcessPed(CPed*);
    char m_HasFinished;  // +0x8 (ctor 0x6a5840 stores 0 with a short store at +0x8) (gta-reversed, by use)
    char m_HasToChangeAnimation;  // +0x9 (StartAnim stores a short at +0x9: 0 or 0x100, so +0xa is 0 or 1) (gta-reversed, by use)
    char m_HasToChangePosition;  // +0xa (ctor 0) (gta-reversed, by use)
    unsigned char m_HasToForceClimb; // +0xb (gta-reversed, by use)
    unsigned char field_c; // +0xc (ProcessPed in unit_6ac4b8.cpp sets it to 1)
    signed char m_HeightForAnim; // +0xd (gta-reversed, by use; loaded with movsx at 0x6a99f7)
    signed char m_HeightForPos; // +0xe (climb state: ProcessPed copies +0xd here, then tests it as signed (>= 1, 3, 5); no gta-reversed name fits)
    unsigned char m_SurfaceType; // +0xf (gta-reversed, by use)
    signed char m_nFallAfterVault; // +0x10 Android TaskJumpFall.h, -1 until the first ground check
    char pad_11[0x3];
    float m_HandholdHeading; // +0x14 (gta-reversed, by use)
    CVector m_vecHandholdPos; // +0x18 Android TaskJumpFall.h
    CEntity* m_ClimbEntity; // +0x24 (gta-reversed, by use)
    short m_GetToPosCounter; // +0x28 timer (unit_6ac4b8.cpp ProcessPed adds GetTimeElapsedInMilliseconds and tests > 1000 / > 500) (gta-reversed, by use)
    char pad_2a[0x2]; // +0x2a
    CAnimBlendAssociation* m_Anim; // +0x2c anim association (CAnimBlendAssociation; the ctor stores 0, the dtor calls Func_4d8df0 on it) (gta-reversed, by use)
public:
    void GetCameraTargetPos(CPed* pPed, CVector& vecTarget); // 0x6a5aa0
    void GetCameraStickModifier(CPed* pPed, float& fAlpha, float& fBeta, float& fStickAlpha, float& fStickBeta); // 0x6a5cf0
};

class CTaskSimpleCower : public CTaskSimpleRunAnim { // vtable 0x8a3968
public:
    CTaskSimpleCower() : CTaskSimpleRunAnim(0, 143, 4.0f, 412, "Cower", 0) {} // inline: rebuilt from the copy in Clone
    CTask* Clone();
    bool IsInterruptable(int arg0); // 0x493720 (a vtable slot; the same code as CEntity::TestCollision 0x403e70)
};
typedef char CTaskSimpleCower_field_1f_check[(intptr_t)&((CTaskSimpleCower*)0)->field_1f == 0x1f || sizeof(void*) != 4 ? 1 : -1];

class CTaskSimpleCreateCarAndGetIn : public CTaskSimple { // vtable 0x8ba134
public:
    CTaskSimpleCreateCarAndGetIn(CVector* pos, int model); // 0x66e5a0 (0x34)
    ~CTaskSimpleCreateCarAndGetIn();                       // 0x673110
    CTaskSimpleCreateCarAndGetIn* Func_674c60(unsigned char param_2);       // 0x674c60 the deleting destructor (param_2 bit 0: free the block)
    CTask* Clone();                                        // 0x66f9a0
    bool ProcessPed(CPed* ped);                            // 0x6731a0
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    CVector m_Pos;  // +0x8 where (gta-reversed, by use)
    int m_nModel;     // +0x14 model (gta-reversed, by use)
    CVehicle* m_CreatedVeh;     // +0x18 the created vehicle (m_CreatedVeh in gta-reversed)
    CVector node_pos; // +0x1c the path node's position
    CTaskTimer m_WaitTimer; // +0x28
};

class CTaskSimpleDead : public CTaskSimple { // vtable 0x8b8d94
public:
    bool ProcessPed(CPed* p); // 0x652910
    CTask* Clone();           // 0x6586f0
    ~CTaskSimpleDead() {}
    CTaskSimpleDead(int, char);
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    int m_TimeOfDeathMs;  // +0x8 (gta-reversed, by use)
    char field_c; // +0xc
public:
};

class CTaskSimpleDie : public CTaskSimple { // vtable 0x8b8c94 (0x28)
public:
    CTaskSimpleDie(int group, int id, float blend, float speed);                              // 0x651c20
    CTaskSimpleDie(void* hier, int flags, float blend, float speed);                          // 0x651d00 (anim id 0xf)
    CTaskSimpleDie(const char* anim, const char* block, int flags, float blend, float speed); // 0x651c70
    ~CTaskSimpleDie();                                                                        // 0x651d50 (inlined in the deleting dtors)
    int GetTaskType();
    CTask* Clone();                                 // 0x658320
    bool MakeAbortable(CPed* ped, int b, CEvent* ev); // 0x651db0
    bool ProcessPed(CPed* ped);                     // 0x65cc50
    void StartDeathAnim(CPed* ped);                    // 0x659f30 starts the death anim
    int m_animGroupId;                                    // +0x8 anim group (gta-reversed, by use)
    int m_animId;                                    // +0xc anim id (gta-reversed, by use)
    class CAnimBlendHierarchy* m_animHierarchy;            // +0x10 anim hierarchy (named variant), else 0 (gta-reversed, by use)
    int m_animFlags;                                   // +0x14 its anim flags (gta-reversed, by use)
    float m_blendDelta;                                 // +0x18 blend delta (gta-reversed, by use)
    float m_animSpeed;                                 // +0x1c anim speed (gta-reversed, by use)
    unsigned char m_nFlags;                         // +0x20 bit 0: anim finished, bit 1: death event sent (gta-reversed, by use)
    char pad_21[3];
    CAnimBlendAssociation* m_animAssociation; // +0x24 the anim (gta-reversed, by use)
};
typedef char CTaskSimpleDie_size_check[sizeof(CTaskSimpleDie) == 0x28 || sizeof(void*) != 4 ? 1 : -1];

class CTaskSimpleDieInCar : public CTaskSimpleDie { // vtable 0x8b8cbc
public:
    CTaskSimpleDieInCar(int group, int id); // 0x651e40
    ~CTaskSimpleDieInCar();                 // 0x651ea0
    int GetTaskType();
    CTask* Clone();             // 0x6584c0
    bool ProcessPed(CPed* ped); // 0x65cd70
};

class CTaskSimpleDoHandSignal : public CTaskSimple { // vtable 0x8babc4
public:
    bool ProcessPed(CPed* p); // 0x689190
    CTask* Clone();           // 0x689110
    ~CTaskSimpleDoHandSignal() {}
    CTaskSimpleDoHandSignal();
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    char field_8; // +0x8
};

class CTaskSimpleDrown : public CTaskSimpleDie { // vtable 0x8b8d14 (0x2c)
public:
    CTaskSimpleDrown(); // 0x652150
    ~CTaskSimpleDrown(); // 0x6521a0
    int GetTaskType();
    CTask* Clone();             // 0x658430
    bool ProcessPed(CPed* ped); // 0x65cd80
    char m_bShouldExecute;              // +0x28 the drown state is still to be cleared (gta-reversed, by use)
};

class CTaskSimpleDrownInCar : public CTaskSimple { // vtable 0x8b8d3c
public:
    CTask* Clone(); // 0x6585c0
    ~CTaskSimpleDrownInCar() {}
    CTaskSimpleDrownInCar();
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    bool ProcessPed(CPed*); // 0x652250
};

class CTaskSimpleDuck : public CTaskSimple { // vtable 0x8bbeec
public:
    CTaskSimpleDuck(char a, unsigned short time, short b); // 0x6c0290
    ~CTaskSimpleDuck();                                    // 0x6c0300
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    bool ProcessPed(CPed* p);    // 0x6c2a30
    void SetMoveAnim(CPed* ped); // 0x6c1fe0
    void AbortBecauseOfOtherDuck(CPed* ped);       // 0x6c0630 (gta-reversed, by behaviour)
    unsigned char SetControlType(char a); // 0x6c0820 (gta-reversed, by behaviour)
    void StartCountDown(unsigned char frames, bool limit); // 0x6c07f0 Android TaskSecondary.cpp
    // ctor 0x6c0290 (+0x6c09d0); the fields it stores
    unsigned int m_StartTime;   // +0x8 gTimeMs at construction (gta-reversed, by use)
    unsigned short m_LengthOfDuck; // +0xc (gta-reversed, by use)
    short m_ShotWhizzingCounter;          // +0xe (gta-reversed, by use)
    CAnimBlendAssociation* m_DuckAnim; // +0x10
    CAnimBlendAssociation* m_MoveAnim; // +0x14 (gta-reversed, by use)
    char m_duckFlags[4]; // +0x18 Android TaskSecondary.h: finished, aborting, need to set duck flag, in control (initially 0, 0, 1, 1)
    float field_1c;         // +0x1c
    float field_20;         // +0x20
    char m_DuckControlType;          // +0x24 the ctor's first argument (gta-reversed, by use)
    unsigned char field_25; // +0x25 = 0xff (unsigned: 0x6c07f0 compares it with jb)
    char pad_26[2];

public:
    int IsTaskInUseByOtherTasks();                 // 0x63bc20  (from TaskSimplePlayerOnFoot.cpp) (gta-reversed, by behaviour)
    int StopFireGun();                 // 0x63bc70 (on the ducking task, 0x6452c0) (gta-reversed, by behaviour)
    void ForceStopMove();                 // 0x6c07e0 (on the ducking task, 0x6456d0) (gta-reversed, by behaviour)
    void RestartTimer(short a0);         // 0x6c0860 restarts the timer unless state 4
    bool ControlDuckMove(float a, float b); // 0x6c06f0 (returns bool: see the definition in Tasks/TaskTypes/TaskSimpleHoldEntity.cpp) (gta-reversed, by behaviour)
    CTaskSimpleDuck* RestartTask(CPed* ped);         // 0x6c0680 on a CTaskSimpleDuck (0x19f)  (from Events/CEventHandler.cpp); returns this
public:
    static void DeleteDuckAnimCB(CAnimBlendAssociation* param_1, void* data); // 0x6c0880 anim finish callback (data: the CTaskSimpleDuck)
    static bool CanPedDuck(CPed* ped); // 0x6c0940
};
typedef char CTaskSimpleDuck_size_check[sizeof(CTaskSimpleDuck) == 0x28 || sizeof(void*) != 4 ? 1 : -1];

class CTaskSimpleDuckToggle : public CTaskSimple { // vtable 0x8b8c6c
public:
    CTask* Clone(); // 0x658210
    ~CTaskSimpleDuckToggle() {}
    CTaskSimpleDuckToggle(int); // 0x6518c0
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    bool ProcessPed(CPed*); // 0x651910
    int field_8;            // +0x8
};

class CTaskSimpleDuckWhileShotsWhizzing : public CTaskSimpleDuck { // vtable 0x8bbf1c
public:
    CTaskSimpleDuckWhileShotsWhizzing(unsigned short time); // 0x6c09d0
    ~CTaskSimpleDuckWhileShotsWhizzing() {}                 // inlined in the deleting destructor 0x6c2190
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x6c0a50
    CTask* Clone();                              // 0x6c1120
    bool ProcessPed(CPed* p);                    // 0x6c2ce0
};

class CTaskSimpleEvasiveDive : public CTaskSimple { // vtable 0x8ba33c
public:
    CTaskSimpleEvasiveDive(CEntity* e);    // 0x679ae0
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x679bc0
    CTask* Clone();                              // 0x67c0a0
    ~CTaskSimpleEvasiveDive();
    int GetTaskType();
    void StartAnim(CPed*); // 0x67c9a0
    bool ProcessPed(CPed*);
    class CVehicle* m_ToEvade; // +0x8 (a referenced vehicle: gta-reversed m_ToEvade)
    char field_c;         // +0xc
    char pad_d[0x3];
    CAnimBlendAssociation* m_DiveAnim; // +0x10 (gta-reversed m_DiveAnim)
public:
    static void FinishAnimEvasiveDiveCB(CAnimBlendAssociation*, void* data); // 0x679c20
};

class CTaskSimpleEvasiveStep : public CTaskSimple { // vtable 0x8ba2e4
public:
    CTaskSimpleEvasiveStep(CEntity* e); // 0x679640
    ~CTaskSimpleEvasiveStep();
    void StartAnim(CPed* ped); // 0x67c860
    CTask* Clone();              // 0x67bf90
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x679720
    bool ProcessPed(CPed* ped);                  // 0x67eb00
    CEntity* m_Entity;                            // +0x8 (gta-reversed, by use)
    char m_bFinished;                                // +0xc anim finished (gta-reversed, by use)
    char pad_d[0x3];
    CAnimBlendAssociation* m_Assoc; // +0x10 (gta-reversed, by use)
public:
    static void FinishAnimEvasiveStepCB(CAnimBlendAssociation* assoc, void* data); // 0x679770
};

class CTaskSimpleFacial : public CTaskSimple { // vtable 0x8bbdc0
public:
    CTaskSimpleFacial(int type, int duration) { m_Duration = duration; m_Type = type; } // 0x6bee20
    ~CTaskSimpleFacial() {}
    int GetTaskType();
    CTask* Clone();                        // 0x6c0b60
    bool MakeAbortable(CPed*, int, CEvent*); // 0x6c12c0
    bool ProcessPed(CPed*);                // 0x6c1350
    CTaskTimer m_Timer; // +0x8
    int m_Type; // +0x14 facial type (gta-reversed, by use)
    int m_Duration; // +0x18 duration (gta-reversed, by use)
public:
    static int GetAnimId(int a0); // 0x6bee70
};

class CTaskSimpleFall : public CTaskSimple { // vtable 0x8bb644
public:
    CTaskSimpleFall(int animId, int group, int downTime)
        : m_bIsFinished(0), m_nAnimId(animId), m_nAnimGroup(group), m_pAnim(0),
          m_nTotalDownTime(downTime), m_nCurrentDownTime(downTime) {} // 0x6a39e0
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*); // 0x6a3a90
    bool ProcessPed(CPed*);                // 0x6abaa0
    ~CTaskSimpleFall() {                   // inline: out-of-line copy 0x6a3a30, inlined into the deleting dtor 0x6a8620
        if (m_pAnim) {
            m_pAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        }
    }
    void StartAnim(CPed* ped);             // 0x6a8690 (gta-reversed CTaskSimpleFall::StartAnim, paired by behaviour)
    void ProcessFall(CPed* ped);           // 0x6a3c00 (gta-reversed, by behaviour)
    char m_bIsFinished;                          // +0x8 (gta-reversed, by use)
    char pad_9[0x3];
    int m_nAnimId;  // +0xc (gta-reversed, by use)
    int m_nAnimGroup; // +0x10 (gta-reversed, by use)
    CAnimBlendAssociation* m_pAnim; // +0x14 the fall anim (gta-reversed m_pAnim)
    int m_nTotalDownTime; // +0x18 (gta-reversed, by use)
    int m_nCurrentDownTime; // +0x1c (gta-reversed, by use)
};

class CTaskSimpleFight : public CTaskSimple { // vtable 0x8b848c
public:
    // fields from the ctor (0x63bcc0)
    CTaskSimpleFight(CEntity* target, int a, unsigned time); // 0x63bcc0
    ~CTaskSimpleFight();                                         // 0x63bd70
    CTask* Clone();                                              // 0x642e20
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);                                                                // 0x643ba0
    bool ProcessPed(CPed* p);                                                                                   // 0x64ab10
    unsigned char BeHitWhileBlocking(CPed* ped, CPed* opponent, char combo, char hit);                                     // 0x63be90 (thiscall, ret 0x10)
    void SetPlayerMoveAnim(CPed* ped);                                                                              // 0x63c220
    static void FinishMeleeAnimCB(CAnimBlendAssociation* assoc, void* task);                                                           // 0x63d4c0 the fight anims' finish callback
    void StartMove(CPed* ped, char move);                                                                     // 0x643cd0 starts a move (+0x26 the pending state)
    bool FightStrike(CPed* ped, CVector* pos);                                                                  // 0x6442c0 the strike: hits what is in range of pos (always false)
    short GetNextComboMove(CPed* ped);                                                                               // 0x644930 the next combo move (-1 none); turns a targetless ped to the nearest ped in front
    int PickRandomAttack(CPed* ped);                                                                                 // 0x644cb0 a random attack choice (0..3) from the combo's flags
    bool FindTargetOnGround(CPed* ped);                                                                                // 0x63d030
    char PickCombo(CPed* ped, int a);                                                                         // 0x63c060 picks the combo (+0x24) for a pending state
    void FightSetUpCol(float radius);                                                                             // 0x63cf50
    CPed* FightHitPed(CPed* ped, CPed* victim, CVector* pos, CVector* dir, int a);                              // 0x63c450 hits a ped
    void FightHitCar(CPed* ped, CEntity* veh, CVector* pos, CVector* normal, short piece, unsigned char surface); // 0x63ca30 hits a vehicle
    void FightHitObj(CPed* ped, CEntity* obj, CVector* pos, CVector* normal, unsigned char a, unsigned char b); // 0x63cd20 hits an object
    int GetComboAnimGroup();                                                                                    // 0x4b34f0 the melee combo's (+0x24) anim group
    bool IsComboSet();                                                                                         // 0x4b3510 the combo's flag 0x10 << move (+0x25)
    int IsHitComboSet();                                                                                          // 0x4b3540 the combo's flag 0x1000 << move, moves 0-2 only
    char field_8;                                                                                               // +0x8
    char field_9;                                                                                               // +0x9 (1 in the ctor)
    char field_a;                                                                                               // +0xa
    char pad_b;
    int anim_group;             // +0xc anim group (0x21 in the ctor)
    unsigned short m_nIdlePeriod; // +0x10 time (at most 60000) (gta-reversed, by use)
    short field_12;          // +0x12 (+0x12..+0x15 cleared as one dword by the ctor)
    unsigned char field_14;  // +0x14 (written as a byte, 0xff, by 0x63c450)
    char field_15;           // +0x15
    char pad_16[0x2];
    CEntity* m_pTargetEntity;               // +0x18 the target (gta-reversed, by use)
    CAnimBlendAssociation* attack_anim; // +0x1c the attack anim
    CAnimBlendAssociation* stance_anim; // +0x20 the idle/stance anim
    char m_nComboSet;                   // +0x24 combo (melee combo index + 4, -1 none) (gta-reversed, by use)
    char combo_move;                   // +0x25 move in the combo
    char field_26;                   // +0x26 the ctor's second argument
    char m_nLastCommand;                   // +0x27 (gta-reversed, by use)
public:
    bool ControlFight(CEntity* target, char mode); // 0x63be20  (from TaskSimplePlayerOnFoot.cpp)
    long double GetStrikeDamage(CPed* ped);           // 0x63bfa0 the combo move's damage scaled by the ped (x87 return)
};

class CTaskSimpleFightingControl : public CTaskSimple { // vtable 0x8b8514
public:
    bool ProcessPed(CPed* p);                    // 0x64b320
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x63d7e0
    CTask* Clone();                              // 0x642e90
    ~CTaskSimpleFightingControl();
    int GetTaskType();
    CTaskSimpleFightingControl(CEntity* target, float a, float b); // 0x63d6f0 (inlined into Clone)
    int CalcMoveCommand(CPed* ped);                                        // 0x644e20 the move to make against the target (-1 none) (gta-reversed, by behaviour)
    char field_8;                                                      // +0x8
    char pad_9;
    short field_a;        // +0xa
    CEntity* m_target;     // +0xc (gta-reversed, by use)
    float m_angleRad;       // +0x10 (gta-reversed, by use)
    float m_maxAttackRange;       // +0x14 (gta-reversed, by use)
    float field_18;       // +0x18 (1.0 in the ctor)
    int field_1c;         // +0x1c
    int field_20;         // +0x20
};

class CTaskSimpleFinishBrain : public CTaskSimpleNone { // vtable 0x8a3678
public:
    CTaskSimpleFinishBrain(); // 0x468550
    ~CTaskSimpleFinishBrain(); // 0x468570
    CTask* Clone();
    int GetTaskType();
};

class CTaskSimpleGangDriveBy : public CTaskSimple { // vtable 0x8b8790
public:
    static float ANIM_LOOP_FIRE; // 0x946758 (name: Android CTaskSimpleGangDriveBy::ANIM_LOOP_FIRE)
    static float ANIM_LOOP_END; // 0x946754 (name: Android CTaskSimpleGangDriveBy::ANIM_LOOP_END)
    static float ANIM_LOOP_START; // 0x946750 (name: Android CTaskSimpleGangDriveBy::ANIM_LOOP_START)
    CTaskSimpleGangDriveBy(CEntity* target, CVector* pos, float f, char a, char b, char c); // 0x641740
    ~CTaskSimpleGangDriveBy();                                                                  // 0x641820
    CTask* Clone();                                                                             // 0x643800
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);  // 0x64eb80
    bool ProcessPed(CPed* p);                     // 0x64eca0
    void SetupStaticAnimForPlayer(CPed* ped);                  // 0x6418c0 the drive-by anim (+0x24) from the camera's aim relative to the vehicle (gta-reversed, by behaviour)
    bool CheckIfThereNoObstaclesForFiring(CPed* ped, CVector* target); // 0x641aa0 line of sight to the target (rechecked on a timer) (gta-reversed, by behaviour)
    bool ManageAnim(CPed* ped);                  // 0x648750
    void FireGun(CPed* ped);                  // 0x648900
    void AimGun(CPed* ped);                  // 0x648fd0
    void SetupStaticAnimForNPC(CPed* ped);                  // 0x6481d0 the side to shoot at (+0x24 anim, +0xb shoot, +0xf 7: give up) (gta-reversed, by behaviour)
    char m_bIsFinished;                                 // +0x8 (gta-reversed, by use)
    char m_bAnimsReferenced;                                 // +0x9 holds an anim block ref (+0x28) (gta-reversed, by use)
    unsigned char m_bSeatRHS;                                 // +0xa (gta-reversed, by use)
    char m_bInRangeToShoot;                                 // +0xb (+0xb..+0xe cleared as one dword by the ctor) (gta-reversed, by use)
    char m_bInWeaponRange;                                 // +0xc (gta-reversed, by use)
    char m_bReachedAbortRange;                                 // +0xd (gta-reversed, by use)
    char field_e;                                 // +0xe
    char m_nNextCommand;                                 // +0xf (gta-reversed, by use)
    char m_nLastCommand;                                // +0x10 (gta-reversed, by use)
    char m_nBurstShots;                                // +0x11 (gta-reversed, by use)
    char m_nDrivebyStyle;                                // +0x12 (gta-reversed, by use)
    char m_nFrequencyPercentage;                                // +0x13 (gta-reversed, by use)
    char m_nFakeShootDirn; // +0x14 Android SetUpForCameraFire
    char pad_15;
    short m_nAttackTimer; // +0x16 (gta-reversed, by use)
    int m_nLOSCheckTime;   // +0x18 (gta-reversed, by use)
    char m_nLOSBlocked;  // +0x1c (gta-reversed, by use)
    char pad_1d[0x3];
    float m_fAbortRange;                  // +0x20 (gta-reversed, by use)
    int m_nRequiredAnimID;                    // +0x24 anim id (gta-reversed, by use)
    int m_nRequiredAnimGroup;                    // +0x28 anim group (gta-reversed, by use)
    CAnimBlendAssociation* m_pAnimAssoc; // +0x2c the anim (gta-reversed, by use)
    struct CWeaponInfo* m_pWeaponInfo;    // +0x30 the weapon info in use (GetWeaponInfo's result)
    CEntity* m_pTargetEntity;               // +0x34 the target (gta-reversed, by use)
    CVector m_vecCoords;                // +0x38 (gta-reversed, by use)
public:
    static void FinishAnimGangDriveByCB(CAnimBlendAssociation* a0, void* data); // 0x641ba0 anim-finished callback
};
typedef char CTaskSimpleGangDriveBy_size_check[sizeof(CTaskSimpleGangDriveBy) == 0x44 || sizeof(void*) != 4 ? 1 : -1];

class CTaskSimpleGetUp : public CTaskSimple { // vtable 0x8bb5ec
public:
    ~CTaskSimpleGetUp();
    CTaskSimpleGetUp(); // 0x6a35d0
    int GetTaskType();
    CTask* Clone();                        // 0x6a7ca0
    bool MakeAbortable(CPed*, int, CEvent*); // 0x6a3660
    bool ProcessPed(CPed*);                // 0x6aba30
    bool StartGetUpAnim(CPed* ped);           // 0x6a8370 starts the get-up anim (+0xc)
    char anim_dropped;                          // +0x8 flag (set with +0x9 when the get-up anim is dropped)
    char anim_finished;                          // +0x9 flag (the anim finished)
    char pad_a[0x2];
    CAnimBlendAssociation* field_c; // +0xc the get-up anim (dtor: SetFinishCallback on it; ProcessPed: hier->totalTime)
};
typedef char CTaskSimpleGetUp_size_check[sizeof(CTaskSimpleGetUp) == 0x10 || sizeof(void*) != 4 ? 1 : -1];

struct CAccident;
class CTaskSimpleGiveCPR : public CTaskSimple { // vtable 0x8ba5dc
public:
    bool ProcessPed(CPed* p);                    // 0x681f20
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x67fbf0
    CTask* Clone();                              // 0x680cb0
    ~CTaskSimpleGiveCPR();
    CTaskSimpleGiveCPR(CAccident*);
    int GetTaskType();
    void SetAccident(CAccident* a0);    // 0x67f980 sets the accident entry
    CAccident* GetAccident() const; // 0x67f990
    void ReviveDeadPed(CPed* ped); // 0x67fb40 the accident's ped revived (event 0x4b64b0) (gta-reversed, by behaviour)
    void StartCPRAnim(CPed* ped); // 0x6811b0 starts the CPR anim (+0x10)
    char field_8;                // +0x8
    char pad_9[0x3];
    struct CAccident* m_pAccident; // +0xc the accident entry (0x515b40) (gta-reversed, by use)
    CAnimBlendAssociation* m_pAnim; // +0x10 (gta-reversed, by use)
    float m_fInitialHealth; // +0x14 the ped's health (+0x540) at the start (gta-reversed, by use)
public:
    static void FinishGiveCPRAnimCB(CAnimBlendAssociation* a0, void* data); // 0x67fbd0
};

class CTaskSimpleGoTo : public CTaskSimple { // vtable 0x8bae9c
public:
    static const float ms_fTargetRadius; // 0x8badf0 Android TaskGoTo.cpp, 0.5f
    CTaskSimpleGoTo(int moveState, CVector* target, float radius) : move_state(moveState), m_vecTargetPoint(*target), field_18(radius) {
        m_GoToFlags &= 0xc0;
    } // inline (out-of-line copy 0x691060)
    ~CTaskSimpleGoTo(); // 0x6910a0 (TaskSimpleGoTo.cpp; TaskComplexWander.cpp has an inline copy: 0x697260 inlines it, 0x68c010 calls it)
    void SetTargetAndRadius(CVector* p, float r, bool force); // 0x66a600 sets the target and radius when forced or changed
    bool HasCircledTarget(class CPed* ped);            // 0x6910b0 flags 1|2|4|8 once on both sides in x and y
    void LookBeyondTarget(class CPed* ped);                 // 0x691170 the ped looks at a point beyond the target
    void AbortLook(class CPed* ped);                 // 0x691350 that look aborted
    void SetTarget(float x, float y, float z);       // 0x687a90 sets the target (+0xc) when it changes; radius (+0x18) = gDraft_8badf0 and flag 0x20 then (TaskSimpleGoToPointFine.cpp)
    // Names from the Android source (TaskGoTo.h, the same inline bodies); out-of-line copies in Path/PatrolRoute.cpp.
    void SetMoveState(int moveState);                // 0x690b30
    unsigned char GetTargetSideFlags();              // 0x690b40 the low 4 bits of m_GoToFlags (m_TargetSideFlags : 4 in the Android source)
    void SetTargetSideFlags(unsigned char flags);    // 0x690b50
    int move_state;                                       // +0x8 move state
    CVector m_vecTargetPoint;                                   // +0xc target (gta-reversed, by use)
    float field_18;                                    // +0x18 radius
    unsigned char m_GoToFlags;                            // +0x1c flags (low 6 bits cleared by the ctor) (gta-reversed, by use)
    char pad_1d[3];
};

class CTaskSimpleGoToPoint : public CTaskSimpleGoTo { // vtable 0x8baedc
public:
    CTaskSimpleGoToPoint(int moveState, CVector* target, float radius, bool a3, bool a4); // 0x691390
    ~CTaskSimpleGoToPoint();   // 0x691400
    CTask* Clone();                                                                       // 0x696730
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x691410
    bool ProcessPed(CPed* ped);                  // 0x6972c0
    unsigned char bit0 : 1;                      // +0x20
    unsigned char bit1 : 1;
    unsigned char bit2 : 1;
    unsigned char bit3 : 1;
    unsigned char bit4 : 1;
    unsigned char : 3;
    char pad_21[3];
    CVector last_pos; // +0x24 the ped's position at the last step (0x6972c0)
};
typedef char CTaskSimpleGoToPoint_size_check[sizeof(CTaskSimpleGoToPoint) == 0x30 || sizeof(void*) != 4 ? 1 : -1]; // new 0x30 (0x6156ba)

float GetMoveSpeed(int moveState); // 0x687620 the move ratio of a move state (4 walk 1.0, 6 run 2.0, 7 sprint 3.0)

class CTaskSimpleGoToPointFine : public CTaskSimpleGoTo { // vtable 0x8baacc
public:
    CTaskSimpleGoToPointFine(float moveSpeed, CVector target, float radius, int unused); // inline, defined below (out-of-line copy 0x687590)
    ~CTaskSimpleGoToPointFine() {}                                                       // inlined into the deleting dtor 0x68c010
    CTask* Clone();                                                                      // 0x68a9a0
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x68c040
    bool ProcessPed(CPed* ped);                  // 0x68c080
    void Finish(class CPed* ped);           // 0x6875e0 the ped's move state set to 1 and back to the task's (gta-reversed, by behaviour)
    void SetMoveSpeed(float a0);                  // 0x687b10 sets the move speed
    void SetBlendedMoveAnim(class CPed* ped);           // 0x687670 sets up the walk anims (blend by the move speed) (gta-reversed, by behaviour)
    float m_fMoveRatio;                              // +0x20 move speed (from GetMoveSpeed(moveState) at the callers) (gta-reversed, by use)
};
#pragma inline_depth(0) // the original calls the base ctor's out-of-line copy (0x691060) from this ctor, also where Clone 0x68a9a0 inlines it
inline CTaskSimpleGoToPointFine::CTaskSimpleGoToPointFine(float moveSpeed, CVector target, float radius, int unused) : CTaskSimpleGoTo(4, &target, radius) { m_fMoveRatio = moveSpeed; } // out-of-line copy 0x687590; Clone inlines it and so emits the vtable
#pragma inline_depth()

class CTaskSimpleGunControl : public CTaskSimple { // vtable 0x8b8584
public:
    CTaskSimpleGunControl(CEntity* e, CVector* pos, int a, int b, int c, int time);                // 0x63eff0
    CTaskSimpleGunControl(CEntity* e, CVector* a, CVector* b, unsigned char c, short d, int time); // 0x63eff0 the arguments as the asm reads them
    CTaskSimpleGunControl(CEntity* e, int inlined); // no out-of-line copy: the Destroy-Car-Armed task function that builds it has this ctor inline (defined in TaskComplexKillPedSubTasks.cpp)
    bool ProcessPed(CPed* p);                                                                      // 0x6456d0
    bool MakeAbortable(CPed* a, int b, CEvent* c);                                                   // 0x63f120
    void ChangeFiringTask(char command, CEntity* target, CVector* pos, CVector* moveTarget);            // 0x63f1e0 sets +0x2e (clears the burst time +0x34 on change), re-registers the target entity (+0xc), copies pos (+0x10) and moveTarget (+0x1c)
    CTask* Clone();                                                                                // 0x642fc0
    ~CTaskSimpleGunControl();
    int GetTaskType();
    // fields from the ctor (0x63eff0)
    char field_8; // +0x8
    char pad_9[2]; // +0x9
    char field_b;  // +0xb (MakeAbortable clears it; no name by use)
    CEntity* m_targetEntity;     // +0xc (gta-reversed, by use)
    CVector m_targetPos;     // +0x10 (gta-reversed, by use)
    CVector m_moveTarget;     // +0x1c (gta-reversed, by use)
    int m_leisureDurMs;         // +0x28 (gta-reversed, by use)
    short m_burstAmmoCnt;       // +0x2c (gta-reversed, by use)
    char m_firingTask;        // +0x2e (gta-reversed, by use)
    char pad_2f;
    float m_attackIntervalMult;    // +0x30 (gta-reversed, by use)
    unsigned m_nextAtkTimeMs; // +0x34 time of the next burst (-1: reloading) (gta-reversed, by use)
    char command_changed;     // +0x38 (1 in the ctor: the command changed)
    char field_39;     // +0x39
    char field_3a;     // +0x3a
    char pad_3b;
};

class CTaskSimpleHandsUp : public CTaskSimpleRunTimedAnim { // vtable 0x8a3b5c
public:
    CTaskSimpleHandsUp(int a0) : CTaskSimpleRunTimedAnim(0, 142, 4.0f, -4.0f, a0, 413, "HandsUp", 0) {} // 0x494270 inline: rebuilt from the copy in Clone
    CTask* Clone();
    bool IsInterruptable(int arg0); // 0x4942c0 (a vtable slot; the same code as CEntity::TestCollision 0x403e70)

public:
};

class CTaskSimpleHitByGunFromFront : public CTaskSimpleRunAnim { // vtable 0x8b8ac4
public:
    CTaskSimpleHitByGunFromFront() : CTaskSimpleRunAnim(0, 28, 4.0f, 408, "HitByGunFromFront", 0) {} // inline: rebuilt from the copy in Clone
    CTask* Clone();
    bool IsInterruptable(int a0); // 0x651100 last vtable slot; retail implementation returns false
};

class CTaskSimpleHitByGunFromLeft : public CTaskSimpleRunAnim { // vtable 0x8b8b44
public:
    CTaskSimpleHitByGunFromLeft() : CTaskSimpleRunAnim(0, 29, 4.0f, 409, "HitByGunFromLeft", 0) {} // inline: rebuilt from the copy in Clone
    CTask* Clone();
    bool IsInterruptable(int arg0); // 0x651280 vtable slot; retail implementation returns false
};

class CTaskSimpleHitByGunFromRear : public CTaskSimpleRunAnim { // vtable 0x8b8b04
public:
    CTaskSimpleHitByGunFromRear() : CTaskSimpleRunAnim(0, 30, 4.0f, 407, "HitByGunFromRear", 0) {} // inline: rebuilt from the copy in Clone
    CTask* Clone();
    bool IsInterruptable(int arg0); // 0x6511c0 vtable slot; retail implementation returns false
};

class CTaskSimpleHitByGunFromRight : public CTaskSimpleRunAnim { // vtable 0x8b8b84
public:
    CTaskSimpleHitByGunFromRight() : CTaskSimpleRunAnim(0, 31, 4.0f, 410, "HitByGunFromRight", 0) {} // inline: rebuilt from the copy in Clone
    CTask* Clone();
    bool IsInterruptable(int arg0); // 0x651340 vtable slot; retail implementation returns false
};

class CTaskSimpleHitFromBack : public CTaskSimpleRunAnim { // vtable 0x8b8a18
public:
    CTaskSimpleHitFromBack() : CTaskSimpleRunAnim(0, 34, 4.0f, 403, "HitFromBack", 0) {} // inline: rebuilt from the copy in Clone
    CTask* Clone();
    bool IsInterruptable(int arg0); // 0x650ec0 a vtable slot (slot 9, build/classes.tsv); always false
};

class CTaskSimpleHitFromBehind : public CTaskSimpleRunAnim { // vtable 0x8ba24c
public:
    CTaskSimpleHitFromBehind() : CTaskSimpleRunAnim(0, 40, 4.0f, 414, "HitFromBehind", 0) {} // inline: rebuilt from the copy in Clone
    CTask* Clone();
    bool IsInterruptable(int arg0); // 0x679430 a vtable slot; the same code as CEntity::TestCollision 0x403e70
};

class CTaskSimpleHitFromFront : public CTaskSimpleRunAnim { // vtable 0x8b95ac
public:
    CTaskSimpleHitFromFront() : CTaskSimpleRunAnim(0, 32, 4.0f, 404, "HitFromFront", 0) {} // inline: rebuilt from the copy in Clone
    CTask* Clone();
    virtual bool IsInterruptable(void* p); // 0x659bf0 (false)
};

class CTaskSimpleHitFromLeft : public CTaskSimpleRunAnim { // vtable 0x8b8a50
public:
    CTaskSimpleHitFromLeft() : CTaskSimpleRunAnim(0, 33, 4.0f, 405, "HitFromLeft", 0) {} // inline: rebuilt from the copy in Clone
    CTask* Clone();
    bool IsInterruptable(int arg0); // 0x650f80 a vtable slot; the same code as CEntity::TestCollision 0x403e70
};

class CTaskSimpleHitFromRight : public CTaskSimpleRunAnim { // vtable 0x8b8a88
public:
    CTaskSimpleHitFromRight() : CTaskSimpleRunAnim(0, 35, 4.0f, 406, "HitFromRight", 0) {} // inline: rebuilt from the copy in Clone
    CTask* Clone();
    bool IsInterruptable(int arg0); // 0x651040 vtable slot; retail implementation returns false
};

class CTaskSimpleHitHead : public CTaskSimple { // vtable 0x8ba2bc
public:
    ~CTaskSimpleHitHead();
    CTaskSimpleHitHead();
    void StartAnim(CPed* ped); // 0x67c7a0
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*);
    bool ProcessPed(CPed*);
    bool m_bIsFinished; // +0x8 (gta-reversed, by use)
    char pad_9[0x3];
    CAnimBlendAssociation* m_pAnim; // +0xc the anim (m_pAnim in gta-reversed)
public:
    static void FinishAnimHitHeadCB(CAnimBlendAssociation*, void* data); // 0x679620
};

class CTaskSimpleHitWall : public CTaskSimpleRunAnim { // vtable 0x8ba288
public:
    CTaskSimpleHitWall() : CTaskSimpleRunAnim(0, 38, 4.0f, 411, "HitWall", 0) {} // inline: rebuilt from the copy in Clone
    CTask* Clone();
    virtual bool IsInterruptable(void* p); // 0x6794f0
};

class CTaskSimpleHoldEntity : public CTaskSimple { // vtable 0x8bbe40
public:
    CTaskSimpleHoldEntity(class CEntity* e, struct CVector* offset, char bone, char flags, int animId, int animGroup, bool b);                  // 0x6bf5a0
    CTaskSimpleHoldEntity(class CEntity* e, struct CVector* offset, char bone, char flags, const char* anim, const char* block, int animFlags); // 0x6bf670
    CTaskSimpleHoldEntity(class CEntity* e, struct CVector* offset, char bone, char flags, class CAnimBlock* block, class CAnimBlendHierarchy* anim, int animFlags);      // 0x6bf750
    ~CTaskSimpleHoldEntity();                                                                                                                   // 0x6bf820
    // the default state, as the default PutDown ctor (0x6bfb90) inlines it
    CTaskSimpleHoldEntity() {
        m_pEntityToHold = 0;
        field_c = field_10 = field_14 = 0.0f;
        m_nBoneFrameId = 6;
        m_bBoneFlags = 1;
        m_nAnimId = 0xbf;
        m_nAnimGroupId = 0;
        m_pAnimBlock = 0;
        m_pAnimBlendHierarchy = 0;
        m_bEntityDropped = 0;
        m_bEntityRequiresProcessing = 1;
        m_bDisallowDroppingOnAnimEnd = 0;
        m_pAnimBlendAssociation = 0;
    }
    CTask* Clone();                                                                                                                             // 0x6c0cf0
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x6c2220
    bool ProcessPed(CPed* p);                    // 0x6c2290
    bool SetPedPosition(void* p);                // 0x6c2720
    void StartAnim(CPed* ped);                 // 0x6c15d0 starts the anim
    void DropEntity(CPed* ped, bool a);         // 0x6c16e0 attaches / drops the entity (gta-reversed, by behaviour)
    void ChoosePutDownHeight(CPed* ped);         // 0x6c1a40 (Android TaskSecondary.cpp)
    void ReleaseEntity();                          // 0x6bf8d0 lets the held entity go (drops the reference) (gta-reversed, by behaviour)
    bool CanThrowEntity();                          // 0x6bf8f0 holds an entity with bone 6 and flags 16 (gta-reversed, by behaviour)
    void PlayAnim(int a0, int a1);            // 0x6bf910 sets the anim id (+0x20) and group (+0x24) (gta-reversed, by behaviour)
    class CEntity* m_pEntityToHold;                      // +0x8 the held entity (flag 0x400 on its +0x1c while held) (gta-reversed, by use)
    float field_c, field_10, field_14;           // +0xc offset
    char m_nBoneFrameId;                               // +0x18 bone (gta-reversed, by use)
    char m_bBoneFlags;                               // +0x19 (gta-reversed, by use)
    char pad_1a[2]; // +0x1a
    float m_fRotation; // +0x1c (gta-reversed m_fRotation; by use: RotateZ in the task's matrix code, zeroed by the ctor)
    int m_nAnimId; // +0x20 anim id (gta-reversed, by use)
    int m_nAnimGroupId; // +0x24 anim group (gta-reversed, by use)
    int m_animFlags; // +0x28 (gta-reversed m_animFlags; by use: the ctor's animFlags, passed to BlendAnimation)
    class CAnimBlock* m_pAnimBlock; // +0x2c anim block (0x20 records at 0xbd4b90) (gta-reversed, by use)
    class CAnimBlendHierarchy* m_pAnimBlendHierarchy;   // +0x30 (gta-reversed, by use)
    char m_bEntityDropped;  // +0x34 (gta-reversed, by use)
    char m_bEntityRequiresProcessing;  // +0x35 (1 from the ctor; 0: entity released by the dtor) (gta-reversed, by use)
    char m_bDisallowDroppingOnAnimEnd;  // +0x36 (gta-reversed, by use)
    char pad_37;
    class CAnimBlendAssociation* m_pAnimBlendAssociation; // +0x38 anim association (gta-reversed, by use)
public:
    static void FinishAnimHoldEntityCB(CAnimBlendAssociation* assoc, void* data); // 0x6bf930
};
typedef char CTaskSimpleHoldEntity_size_check[sizeof(CTaskSimpleHoldEntity) == 0x3c || sizeof(void*) != 4 ? 1 : -1]; // the allocation in Entity/Ped/PedPopulation.cpp is 0x3c

class CTaskSimpleHurtPedWithCar : public CTaskSimple { // vtable 0x8ba3ec
public:
    CTaskSimpleHurtPedWithCar(CVehicle* vehicle, float speed); // 0x67a510
    bool ProcessPed(CPed* p);                                     // 0x67a5f0
    CTask* Clone();                                               // 0x67c300
    ~CTaskSimpleHurtPedWithCar();
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    CVehicle* m_Car;    // +0x8 (gta-reversed, by use)
    float m_ImpulseMag;        // +0xc (gta-reversed, by use)
    char m_bWillKillPed;        // +0x10 (gta-reversed, by use)
};

class CTaskSimpleIKChain : public CTaskSimple { // vtable 0x8b89ec
public:
    void StartBlendOut(int time);       // 0x656060
    class IKChain_c* GetIKChain();     // 0x656090 the chain (+0x10) (gta-reversed, by behaviour)
    CEntity* GetTargetEntity();               // 0x656570 the target entity (+0x28)
    CVector GetTargetVector(); // 0x656580 returns m_OffsetPos by value
    bool ProcessPed(CPed* p);           // 0x6560a0
    CTask* Clone();                     // 0x655f30
    ~CTaskSimpleIKChain();              // 0x655ec0
    CTaskSimpleIKChain(); // 0x650dd0
    // 0x655e00: 14 stack arguments (the first one is unused)
    CTaskSimpleIKChain(const char* name, int a2, CVector a3, int a6, CEntity* a7, int a8, CVector a9, float a12,
                       int a13, int a14);
    int GetTaskType();
    bool MakeAbortable(CPed*, int, CEvent*);
    int m_Duration;    // +0x8 time (ms, -1 forever) (gta-reversed, by use)
    int m_BlendDuration;    // +0xc blend time (ms) (gta-reversed, by use)
    class IKChain_c* m_IKChain; // +0x10the IK chain (0xca21e0's) (gta-reversed, by use)
    char pad_14[0x2];
    short m_PivotBone; // +0x16 (gta-reversed, by use)
    short m_EffectorBone; // +0x18 (gta-reversed, by use)
    char pad_1a[0x2];
    CVector m_EffectorOffset;      // +0x1c (gta-reversed, by use)
    CEntity* m_TargetEntity;     // +0x28 (gta-reversed, by use)
    int field_2c;          // +0x2c
    CVector m_OffsetPos;      // +0x30 (gta-reversed, by use)
    float m_Speed;        // +0x3c (gta-reversed, by use)
    char m_TargetEntityExisted;         // +0x40 had an entity (+0x28) (gta-reversed, by use)
    char pad_41[0x3];
    float m_Blend;                        // +0x44 blend (gta-reversed, by use)
    int m_EndTime;                          // +0x48 (gta-reversed, by use)
    float m_TargetBlend;                        // +0x4c blend target (gta-reversed, by use)
    int m_TargetTime;                          // +0x50 (gta-reversed, by use)
    int m_IsBlendingOut;                          // +0x54 (gta-reversed, by use)
    virtual bool CreateIKChain(CPed* ped); // 0x655ff0 sets up the chain (field_10)
};

class CTaskSimpleIKLookAt : public CTaskSimpleIKChain { // vtable 0x8b9304
public:
    CTaskSimpleIKLookAt(const char* name, CEntity* ent, int time, int bone, CVector offset, bool b, float f, int blend,
                        int c); // 0x656210
    ~CTaskSimpleIKLookAt();      // 0x6562f0
    int GetTaskType();
    CTask* Clone();                // 0x656360
    bool CreateIKChain(CPed* ped); // 0x656410
    void UpdateLookAtInfo(const char* unused0, class CPed* ped, class CEntity* entity, int time, int boneId, CVector offset,
                     bool useTorso, float speed, int blendTime, int priority); // 0x6564b0 a new target
    char m_bUseTorso;                                                             // +0x58 (gta-reversed, by use)
    char m_nPriority;                                                             // +0x59 (gta-reversed, by use)
};

class CTaskSimpleIKManager : public CTaskSimple { // vtable 0x8b92dc (0x1c)
public:
    int GetTaskType();
    bool ProcessPed(CPed* ped); // 0x655d10
    CTaskSimpleIKManager() {
        for (int i = 0; i < 4; i++)
            m_IKChainTasks[i] = 0;
        m_IsAborting = false;
    } // 0x655c20 out of line (TaskSimpleIKManager.cpp), inlined in Clone
    CTask* Clone();                                 // 0x65c520
    bool MakeAbortable(CPed* ped, int b, CEvent* ev); // 0x655cd0
    ~CTaskSimpleIKManager();                        // 0x655c60
    void BlendSlotOut(int slot, int time);           // 0x65c5f0 blends the slot's chain out
    void ClearSlot(int slot);                     // 0x655da0 delete the chain task in the slot and clear it
    int AddIKChainTask(CTaskSimpleIKChain* task, int slot); // 0x655d70 store in the slot (slot < 0: the first free one); returns the slot (name from gta-reversed)
    char IsSlotEmpty(int slot);                     // 0x655dd0 the slot is empty
    CTaskSimpleIKChain* GetTaskAtSlot(int slot);    // 0x655df0 (name from gta-reversed)
    CTaskSimpleIKChain* m_IKChainTasks[4];                 // +0x8 the IK chain tasks (gta-reversed, by use)
    bool m_IsAborting;                                  // +0x18 done (gta-reversed, by use)
};

class CTaskSimpleIKPointArm : public CTaskSimpleIKChain { // vtable 0x8b9330
public:
    CTaskSimpleIKPointArm(const char* name, int chain, CEntity* ent, int a5, CVector pos, float a7, int a8); // 0x6565a0
    ~CTaskSimpleIKPointArm(); // 0x6566a0
    int GetTaskType();
    CTask* Clone();                                                                                                                                                          // 0x656710
    bool CreateIKChain(CPed* ped);                                                                                                                                           // 0x6567b0
    int field_58;                                                                                                                                                            // +0x58 the arm (gta-reversed m_Arm, eIKArm; CreateIKChain passes it != 0, plus 1)
    void SetTarget(const char* name, CEntity* entity, int boneId, CVector offset, float speed, int blendTime); // 0x656830 a new target (called by the IK manager 0x636940 on the slot's task)
};
typedef char CTaskSimpleIKPointArm_size_check[sizeof(CTaskSimpleIKPointArm) == 0x5c || sizeof(void*) != 4 ? 1 : -1]; // Clone 0x656710

class CTaskSimpleInAir : public CTaskSimple { // vtable 0x8bb704
public:
    static int ms_iNumStuckFallingFramesBeforeQuitting; // 0x948de0 (name: Android CTaskSimpleInAir::ms_iNumStuckFallingFramesBeforeQuitting)
    static float ms_fMaxStuckVelocity; // 0x948de4 (name: Android CTaskSimpleInAir::ms_fMaxStuckVelocity)
    ~CTaskSimpleInAir();
    CTaskSimpleInAir(unsigned char, unsigned char, unsigned char); // 0x6a4440
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*);
    bool ProcessPed(CPed*);
    float field_8;          // +0x8 a position (with +0xc, +0x10)
    float field_c;          // +0xc
    float field_10;         // +0x10
    float m_fAngle;         // +0x14 (gta-reversed, by use)
    unsigned char m_nSurfaceType; // +0x18 (gta-reversed, by use)
    char pad_19[0x3];
    CAnimBlendAssociation* m_pAnim; // +0x1c (gta-reversed, by use)
    float m_fMinZSpeed;                  // +0x20 (gta-reversed, by use)
    unsigned char m_bUsingJumpGlide : 1;   // +0x24 (gta-reversed, by use)
    unsigned char m_bUsingFallGlide : 1;   // +0x24 (gta-reversed, by use)
    unsigned char m_bUsingClimbJump : 1;   // +0x24 (gta-reversed, by use)
    unsigned char : 5;
    char pad_25[0x3];
    int m_nProcessCounter;  // +0x28 (gta-reversed, by use)
    int timer_start;  // +0x2c timer start (game time)
    int timer_interval;  // +0x30 timer interval
    char timer_set; // +0x34 timer set
    char field_35; // +0x35
    char pad_36[0x2];
    CEntity* m_pClimbEntity;     // +0x38 (gta-reversed, by use)
public:
    void ApplyRollAndPitch(CPed* ped); // 0x6a45f0  (from Ped.cpp)
public:
    static void DeleteInAirAnimCB(CAnimBlendAssociation* assoc, void* data); // 0x6a45d0 delete callback: clears the task's +0x1c (Tasks/TaskTypes/TaskSimpleInAirAnimCallback.cpp)
};

class CTaskSimpleJetPack : public CTaskSimple { // vtable 0x8bb830
public:
    // Android TaskJumpFall.h (tuning values, 0x948e20-0x948e4c)
    static float THRUST_NOMINAL;
    static float THRUST_FULL;
    static float THRUST_STRAFE;
    static float THRUST_STOP;
    static float THRUST_MAX_ANGLE;
    static float THRUST_MOVE_DAMPING;
    static float JETPACK_TURN_RATE;
    static float LEG_SWING_MAX_ANGLE;
    static float LEG_SWING_DELTA_V_MULT;
    static float LEG_SWING_GRAVITY_MULT;
    static float LEG_SWING_DAMP_FRAC;
    CTaskSimpleJetPack(int*, float, int, CEntity*); // 0x6a6d70
    ~CTaskSimpleJetPack();                     // 0x6aa3f0
    void DropJetPack(CPed* ped);               // 0x6a6f00
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*);
    bool ProcessPed(CPed*);      // 0x6ac2f0
    bool ProcessAnims(CPed* ped); // 0x6a6e50 (gta-reversed, by behaviour)
    void ProcessControlInput(CPed* ped); // 0x6aa5a0
    void ProcessThrust(CPed* ped); // 0x6aadd0
    char m_bIsFinished; // +0x8 aborted (set by MakeAbortable 0x6aa4d0) (gta-reversed, by use)
    char field_9;                   // +0x9 (the ctor clears +0x9..+0xb)
    char field_a;                   // +0xa
    char field_b;                   // +0xb
    char m_bSwitchedWeapons;        // +0xc weapon put away (gta-reversed, by use)
    char m_ThrustStop;        // +0xd (gta-reversed, by use)
    signed char m_ThrustFwd; // +0xe (gta-reversed, by use)
    char pad_f;
    float m_ThrustStrafe; // +0x10 sideways lean (gta-reversed, by use)
    float field_14; // +0x14
    float m_LegSwingFwd; // +0x18 (0x6a6fd0 rotates the ped's frames by it) (gta-reversed, by use)
    float field_1c; // +0x1c
    float field_20; // +0x20
    float field_24; // +0x24
    float field_28; // +0x28
    float field_2c; // +0x2c
    float field_30; // +0x30
    float field_34; // +0x34
    float field_38; // +0x38
    float field_3c; // +0x3c
    void* m_JetPackClump; // +0x40 (a clump/frame holder: GetFrameFromName(.., "jetball1")) (gta-reversed, by use)
    CAnimBlendAssociation* m_Anim; // +0x44 (ctor 0x6a6d70 stores 0)
    float m_TargetPos; // +0x48 target x (gta-reversed, by use)
    float field_4c; // +0x4c (pos[1] of the handhold vector at +0x48; the ctor takes pos as int* and stores its bits)
    float field_50; // +0x50 (pos[2], same)
    float m_CruiseHeight; // +0x54 (gta-reversed, by use)
    int m_HoverTime;   // +0x58 (gta-reversed, by use)
    int field_5c;   // +0x5c (ctor stores 0)
    CEntity* m_TargetEntity;   // +0x60 (gta-reversed, by use)
    CFxSystem* m_ThrusterFX; // +0x64 (fx, Kill) (gta-reversed, by use)
    CFxSystem* field_68; // +0x68 (fx, Kill)
    float m_FxKeyTime; // +0x6c a lean 0..1 moved by +-the double at 0x8a1d10 (0.1f) each frame towards 0 / 1 (DoJetPackEffect 0x6a70c0), zeroed as one dword by the jetpack fx code; covers +0x6f, the old field_6f (never used) (gta-reversed, by use)
public:
    void ApplyRollAndPitch(CPed* ped); // 0x6a6fd0  (from Ped.cpp)
    void RenderJetPack(CPed* ped); // 0x6ab620  (from Ped.cpp) (gta-reversed, by behaviour)
    void DoJetPackEffect(CPed* ped); // 0x6a70c0  (from Tasks/TaskTypes/TaskInAirAndJump.cpp) (gta-reversed, by behaviour)
    void StopFx();          // 0x6a72e0  (kills the fx at +0x64/+0x68)
};

class CTaskSimpleJump : public CTaskSimple { // vtable 0x8bb784
public:
    ~CTaskSimpleJump();    // 0x6a5220
    CTaskSimpleJump(bool); // 0x6a51e0
    CTask* Clone();        // 0x6a80d0
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x6a5290
    bool ProcessPed(CPed* ped);                  // 0x6acd70
    void Launch(CPed* ped);                      // 0x6a52c0 (name from gta-reversed)
    void CheckIfJumpBlocked(CPed* ped);          // 0x6a92e0 (name from gta-reversed)
    bool StartLaunchAnim(CPed* ped);             // 0x6a94c0 (name from gta-reversed)
    // layout: ctor 0x6a51e0 stores, Clone 0x6a80d0 allocates 0x2c; +0x8..0x1b from gta-reversed (climb position/angle/surface), paired by offset
    CVector climb_pos;                                      // +0x8 climb position
    float climb_angle;                                       // +0x14 climb angle
    int climb_surface;                                         // +0x18 climb surface type
    CEntity* m_pClimbEntity;                                    // +0x1c climb entity (referenced; the dtor removes it) (gta-reversed, by use)
    unsigned char m_bIsFinished, field_21, field_22, field_23; // +0x20 stored as one dword 0 by the ctor (finished, jump blocked, climb jump, launch anim started)
    char m_bCanClimb;                                        // +0x24 can climb (the ctor's argument) (gta-reversed, by use)
    char m_bHighJump;                                        // +0x25 high jump (gta-reversed, by use)
    char pad_26[2];
    CAnimBlendAssociation* m_pAnim; // +0x28 the anim (dtor detaches it) (gta-reversed, by use)
};
typedef char CTaskSimpleJump_size_check[sizeof(CTaskSimpleJump) == 0x2c || sizeof(void*) != 4 ? 1 : -1];

class CTaskSimpleKillPedWithCar : public CTaskSimple { // vtable 0x8ba3c4
public:
    void RumblePlayerPad();                                       // 0x67d190
    CTaskSimpleKillPedWithCar(CVehicle* vehicle, float speed); // 0x67a250
    void ApplyWheelDetachImpulse(CPed* ped);                      // 0x67a330
    bool ProcessPed(CPed* p);                                     // 0x67d290
    CTask* Clone();                                               // 0x67c270
    ~CTaskSimpleKillPedWithCar();
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    CVehicle* m_Car;    // +0x8 (gta-reversed, by use)
    float m_ImpulseMag;        // +0xc (gta-reversed, by use)
};

class CTaskSimpleLand : public CTaskSimple { // vtable 0x8bb72c
public:
    int GetTaskType();
    // 0x6a4600 (inlined into 0x6a8970): flag 2 = no anim (id -1), flag 4 set
    CTaskSimpleLand(int id) : m_pAnim(0), m_nAnimId(id) { m_nFlags = (m_nFlags & ~3) | (((id == -1) & 1) << 1) | 4; }
    ~CTaskSimpleLand();
    CTask* Clone();                        // 0x6a7fc0
    bool MakeAbortable(CPed*, int, CEvent*); // 0x6a46b0
    bool RightFootLanded();                    // 0x6a4760 anim time in [0.1, 0.1 + step) (gta-reversed, by behaviour)
    bool LeftFootLanded();                    // 0x6a47a0 the same at 0.2 (gta-reversed, by behaviour)
    bool ProcessPed(CPed* ped);            // 0x6a9080
    CAnimBlendAssociation* m_pAnim;        // +0x8 the land anim (gta-reversed, by use)
    int m_nAnimId;                           // +0xc its anim id (gta-reversed, by use)
    unsigned char m_nFlags;                // +0x10 flags 1, 2, 4 (gta-reversed, by use)
};

class CTaskSimpleLookAbout : public CTaskSimpleRunTimedAnim { // vtable 0x8a3a08
public:
    CTaskSimpleLookAbout(int a0) : CTaskSimpleRunTimedAnim(0, 9, 4.0f, -4.0f, a0, 422, "LookAbout", 0) {} // 0x4938d0 inline: rebuilt from the copy in Clone
    CTask* Clone();
    virtual bool IsInterruptable(void* ped); // 0x4939b0
};

class CTaskSimplePause : public CTaskSimple { // vtable 0x8a3b34
public:
    CTaskSimplePause(int duration); // 0x494050
    ~CTaskSimplePause() {}          // 0x494190 (deleting)
    int GetTaskType();
    CTask* Clone();         // 0x494090
    bool ProcessPed(CPed*); // 0x494140
    bool MakeAbortable(CPed*, int, CEvent*);
    CTaskTimer timer; // +0x8
    int m_PauseIntervalMs; // +0x14 duration (gta-reversed, by use)
};

class CTaskSimplePickUpBike : public CTaskSimple { // vtable 0x8b9d44
public:
    CTaskSimplePickUpBike(CVehicle* a0, int a1, CLineUp* a2) {
        m_hasAnimFinished = 0;
        m_anim = 0;
        m_veh = a0;
        m_targetDoor = a1;
        m_lineUpUtil = a2;
        if (m_veh) ((CEntity*)m_veh)->RegisterReference((CEntity**)&m_veh);
    } // inline: rebuilt from the copy in Clone (out of line: 0x66b1b0)
    ~CTaskSimplePickUpBike(); // 0x66b230 (deleting: 0x670650)
    int GetTaskType();
    bool MakeAbortable(CPed*, int, CEvent*);
    CTask* Clone();                   // 0x66ece0
    bool ProcessPed(CPed*);           // 0x673f40
    bool SetPedPosition(void*);       // 0x66b2d0
    void StartAnim_6706d0(CPed* ped); // 0x6706d0
    char m_hasAnimFinished;                     // +0x8 (gta-reversed, by use)
    char pad_9[0x3];
    CAnimBlendAssociation* m_anim; // +0xc the anim (gta-reversed m_anim)
    CVehicle* m_veh;    // +0x10 (gta-reversed, by use)
    int m_targetDoor;          // +0x14 (gta-reversed, by use)
    CLineUp* m_lineUpUtil;     // +0x18 the line-up helper (gta-reversed m_lineUpUtil)
};

class CTaskSimplePickUpEntity : public CTaskSimpleHoldEntity { // vtable 0x8bbe68
public:
    CTaskSimplePickUpEntity(class CEntity* e, struct CVector* offset, char bone, char flags, int animId, int animGroup, float f);                  // 0x6bf9a0
    CTaskSimplePickUpEntity(class CEntity* e, struct CVector* offset, char bone, char flags, const char* anim, const char* block, int animFlags, float f); // 0x6bfa10
    CTaskSimplePickUpEntity(class CEntity* e, struct CVector* offset, char bone, char flags, class CAnimBlock* block, class CAnimBlendHierarchy* anim, int animFlags, float f); // 0x6bfa60
    CTask* Clone();                               // 0x6c0dc0
    float m_fMovePedUntilAnimProgress; // +0x3c (0x4c bytes, Clone 0x6c0dc0 sets them)
    CVector bone_offset;                  // +0x40..+0x48 the offset from the bone (Tasks/TaskTypes/TaskSimpleHoldEntity.cpp reads it as one vector)
    int GetTaskType();
};

class CTaskSimplePlayHandSignalAnim : public CTaskSimpleAnim { // vtable 0x8b83b8 (0x24)
public:
    CTaskSimplePlayHandSignalAnim(int group, float blend, char alternate, char keepAnim); // 0x63a540 (+0xc bit 2 = keepAnim)
    ~CTaskSimplePlayHandSignalAnim();                                                     // 0x63a5a0 removes the two hand objects, then ~CTaskSimpleAnim
    int GetTaskType();                                                                    // 0x63a590
    CTask* Clone();                                                                       // 0x63b120
    bool MakeAbortable(CPed* ped, int priority, CEvent* event);                             // 0x63a640 (the base's)
    bool ProcessPed(CPed* ped);                                                           // 0x63b5c0
    void StartAnim(CPed* ped);                                                          // 0x63a650 starts the anim and creates the hand objects
    int m_PlayerIdlesAnimBlockId;                                                                         // +0x10 the hand model group (-1: none) (gta-reversed, by use)
    float m_AnimBlenDelta;                                                                       // +0x14 blend delta (gta-reversed, by use)
    bool m_DoUseFatHands;                                                                        // +0x18 alternate hand models (gta-reversed, by use)
    char pad_19[3];
    CEntity* m_LeftHand[2]; // +0x1c the hand objects (gta-reversed, by use)
};
typedef char CTaskSimplePlayHandSignalAnim_size_check[sizeof(CTaskSimplePlayHandSignalAnim) == 0x24 || sizeof(void*) != 4 ? 1 : -1];

class CTaskSimplePlayerOnFire : public CTaskSimple { // vtable 0x8b92b4 (0x18)
public:
    ~CTaskSimplePlayerOnFire() {}
#ifdef CTASK_PLAYERONFIRE_INLINE // units whose original inlines the ctor (Clone 0x659720, CPedIntelligence's new); the out-of-line copy is in TaskSimplePlayerOnFire.cpp
    CTaskSimplePlayerOnFire() : field_14(0) {}
#else
    CTaskSimplePlayerOnFire(); // 0x6559b0
#endif
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    CTask* Clone();             // 0x659720
    bool ProcessPed(CPed* ped); // 0x655a10
    CTaskTimer timer; // +0x8
    char field_14; // +0x14
    char pad_15[3];
};

extern int gLastIdleAnimTime; // 0xca6d64 time of the last idle anim (Android: the static timeLastIdlePlayed in CTaskSimplePlayerOnFoot::PlayIdleAnimations)
class CTaskSimplePlayerOnFoot : public CTaskSimple { // vtable 0x8bbbac
public:
    CTaskSimplePlayerOnFoot(); // 0x6b23a0
    ~CTaskSimplePlayerOnFoot() {}
    CTask* Clone(); // 0x6b8160
    int GetTaskType();
    bool MakeAbortable(CPed* ped, int priority, CEvent* ev); // 0x6b2430
    bool ProcessPed(CPed* ped);                            // 0x6b5570
    void ProcessPlayerWeapon(CPed* ped);                           // 0x6b2610 (gta-reversed, by behaviour)
    void PlayIdleAnimations(CPed* ped);                           // 0x6b3ee0 (gta-reversed, by behaviour)
    void PlayerControlFighter(CPed* ped);                           // 0x6b4150
    void PlayerControlZeldaWeapon(CPed* ped);                           // 0x6b4900 (gta-reversed, by behaviour)
    void PlayerControlDucked(CPed* ped);                           // 0x6b4c50 (gta-reversed, by behaviour)
    void PlayerControlZelda(CPed* ped, char noJump);              // 0x6b50f0 (gta-reversed, by behaviour)
    int m_PlayerIdlesAnimBlockId;                                           // +0x8 the "playidles" anim block (gta-reversed, by use)
    unsigned m_FrameCounter;                                      // +0xc frame time of the last ProcessPed (gta-reversed, by use)
    int field_10;                                          // +0x10
    float field_14;                                        // +0x14
    CEntity* m_LookingAtEntity;                                     // +0x18 the entity looked at (gta-reversed m_LookingAtEntity; ProcessPed stores the IK look-at target)
};

class CTaskSimplePutDownEntity : public CTaskSimpleHoldEntity { // vtable 0x8bbe90
public:
    CTaskSimplePutDownEntity(class CEntity* e, struct CVector* offset, char bone, char flags, int animId, int animGroup, float f);                  // 0x6bfab0
    CTaskSimplePutDownEntity(class CEntity* e, struct CVector* offset, char bone, char flags, const char* anim, const char* block, int animFlags, float f); // 0x6bfb10
    CTaskSimplePutDownEntity(class CEntity* e, struct CVector* offset, char bone, char flags, class CAnimBlock* block, class CAnimBlendHierarchy* anim, int animFlags, float f); // 0x6bfb50
    CTask* Clone(); // 0x6c0eb0
    float m_fPutDownHeightZ; // +0x3c (0x40 bytes, Clone 0x6c0eb0 sets it) (gta-reversed, by use)
    int GetTaskType();
    CTaskSimplePutDownEntity(); // 0x6bfb90 the default object (the base's default ctor inlined)
};

class CTaskSimpleRunNamedAnim : public CTaskSimpleAnim { // vtable 0x8b8340
public:
    int GetTaskType();
    // +0x10 anim name, +0x28 block name, +0x38 blend, +0x3c anim hierarchy, +0x40 time (-1: none),
    // +0x44 timer, +0x50 offset, +0x5c anim flags, +0x60 anim id (through casts)
    CTaskSimpleRunNamedAnim(int); // base-only: CTaskSimpleAnim(0), defined inline in unit_6939c0.cpp (used by the CTaskSimpleSlideToCoord ctor, TaskComplexWander.cpp)
    CTaskSimpleRunNamedAnim(const char* anim, const char* block, int flags, float blend, int time,
                            bool b1, bool b4, bool b5, bool b2); // 0x63a060 (+0xc bits 1, 4, 5, 2)
    CTask* Clone();                                              // 0x63aed0
    bool ProcessPed(CPed* ped);                                  // 0x63b750
    void OffsetPedPosition(CPed* ped);                                 // 0x63a1f0 moves the ped by the offset (+0x50), clears +0xc bit 6 (gta-reversed, by behaviour)
    void StartAnim(CPed* ped);                                 // 0x63b300 starts the anim
    char m_animName[24];      // +0x10 anim name (gta-reversed m_animName; Clone passes q + 0x10 as the anim name)
    char m_animGroupName[16]; // +0x28 block name (gta-reversed m_animGroupName; Clone passes q + 0x28 as the block name)
    float m_fBlendDelta; // +0x38 blend (gta-reversed name; the blend passed to BlendAnimation)
    class CAnimBlendHierarchy* m_pAnimHierarchy; // +0x3c anim hierarchy (gta-reversed, by use)
    int m_Time;                // +0x40 time (-1: none); gta-reversed m_Time
    CTaskTimerData m_Timer;            // +0x44 start, length (the time), set (+0x4c), reset (+0x4d); gta-reversed m_Timer (CTaskTimer)
    CVector m_vecOffsetAtEnd;  // +0x50 offset (gta-reversed m_vecOffsetAtEnd): the ped is moved by it
    int m_animFlags;           // +0x5c anim flags (gta-reversed m_animFlags)
    short m_nAnimId;           // +0x60 anim id (gta-reversed m_nAnimId)
    char pad_62[0x2];          // +0x62
};
typedef char CTaskSimpleRunNamedAnim_size_check[sizeof(CTaskSimpleRunNamedAnim) == 0x64 || sizeof(void*) != 4 ? 1 : -1];

class CTaskSimpleSay : public CTaskSimple { // vtable 0x8a3a8c
public:
    // 0x493c40 out of line, inlined in 0x4c1d40 (names from gta-reversed CTaskSimpleSay)
    CTaskSimpleSay(int speechContext, int duration) : m_GlobalSpeechContext(speechContext), m_Duration(duration) {}
    ~CTaskSimpleSay() {} // user-declared: ??_G 0x493da0 stores the vtable before the base dtor
    int m_GlobalSpeechContext;  // +0x8
    int m_Duration;             // +0xc
    CTaskTimer m_Timer;         // +0x10
    CTask* Clone();             // 0x493c80
    bool ProcessPed(CPed* ped); // 0x493d30
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
};
typedef char CTaskSimpleSay_size_check[sizeof(CTaskSimpleSay) == 0x1c || sizeof(void*) != 4 ? 1 : -1];

class CTaskSimpleScratchHead : public CTaskSimpleRunAnim { // vtable 0x8a399c
public:
    CTaskSimpleScratchHead() : CTaskSimpleRunAnim(0, 135, 4.0f, 421, "ScratchHead", 0) {} // inline: rebuilt from the copy in Clone
    CTask* Clone();
    bool IsInterruptable(int arg0); // 0x4937e0 (a vtable slot; the same code as CEntity::TestCollision 0x403e70)
};

class CTaskSimpleSetCharDecisionMaker : public CTaskSimple { // vtable 0x8a3720
public:
    CTaskSimpleSetCharDecisionMaker(int);
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    CTask* Clone();
    bool ProcessPed(CPed*);
    int m_decisionMaker; // +0x8 (gta-reversed, by use)
};

class CTaskSimpleSetCharIgnoreWeaponRangeFlag : public CTaskSimple { // vtable 0x8a3864
public:
    CTaskSimpleSetCharIgnoreWeaponRangeFlag(char);
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    CTask* Clone();
    bool ProcessPed(CPed*);
    char field_8; // +0x8
};

class CTaskSimpleSetKindaStayInSamePlace : public CTaskSimple { // vtable 0x8b8c44
public:
    CTask* Clone(); // 0x6581b0
    ~CTaskSimpleSetKindaStayInSamePlace(); // 0x651880
    CTaskSimpleSetKindaStayInSamePlace(char); // 0x651840
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    bool ProcessPed(CPed*); // 0x651890
    char m_bKindaStayInSamePlace;           // +0x8 (gta-reversed, by use)
};

class CTaskSimpleSetPedAsAutoDriver : public CTaskSimple { // vtable 0x8ba0ac
public:
    CTaskSimpleSetPedAsAutoDriver(CVehicle* veh); // 0x66e110 (0xc)
    ~CTaskSimpleSetPedAsAutoDriver();                // 0x66e190
    CTask* Clone();                                  // 0x66f810
    bool ProcessPed(CPed* ped);                      // 0x66e1f0
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    CVehicle* field_8;    // +0x8 the vehicle (referenced)
};

class CTaskSimpleSetStayInSamePlace : public CTaskSimple { // vtable 0x8b8c1c
public:
    CTask* Clone(); // 0x658150
    ~CTaskSimpleSetStayInSamePlace(); // 0x651800
    CTaskSimpleSetStayInSamePlace(char); // 0x6517c0
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    bool ProcessPed(CPed*); // 0x651810
    unsigned char m_StayInSamePlace;           // +0x8 (gta-reversed, by use)
};

class CTaskSimpleShakeFist : public CTaskSimple { // vtable 0x8bbd98
public:
    ~CTaskSimpleShakeFist();
    CTaskSimpleShakeFist(); // 0x6bed10
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*); // 0x6beda0
    bool ProcessPed(CPed*);                // 0x6c21c0
    void StartAnim(CPed* ped);           // 0x6c1240 starts the anim 0x90 of the ped (+0x18 rw object) into field_c, finish callback 0x6bee00
    char field_8;                          // +0x8
    char pad_9[0x3];
    CAnimBlendAssociation* m_anim; // +0xc the anim assoc (cleared by MakeAbortable 0x6beda0) (m_anim in gta-reversed)
public:
    static void FinishAnimShakeFistCB(CAnimBlendAssociation* a0, void* data); // 0x6bee00
};

class CTaskSimpleSitDown : public CTaskSimple { // vtable 0x8b8dfc
public:
    CTask* Clone(); // 0x6587f0
    ~CTaskSimpleSitDown();
    CTaskSimpleSitDown(char); // 0x6530d0
    int GetTaskType();
    void StartAnim(CPed*); // 0x65a6f0
    bool ProcessPed(CPed*);
    bool MakeAbortable(CPed*, int, CEvent*);
    char m_sitOnStep; // +0x8 (gta-reversed, by use)
    char m_animFinished; // +0x9 (gta-reversed, by use)
    char pad_a[0x2];
    CAnimBlendAssociation* m_anim; // +0xc the sit-down anim (gta-reversed m_anim)
public:
    static void FinishAnimSitDownCB(CAnimBlendAssociation* a0, void* p1); // 0x6531f0 the sit anim's finish callback
};

class CTaskSimpleSitIdle : public CTaskSimple { // vtable 0x8b8e24 (0x20)
public:
    CTaskSimpleSitIdle(int time, bool b);           // 0x653210
    bool MakeAbortable(CPed* ped, int b, CEvent* ev); // 0x653290
    bool ProcessPed(CPed* ped);                     // 0x65a780
    int GetTaskType();
    CTask* Clone();              // 0x658870
    void RestartTimer(int time);  // 0x653270 restarts the timer
    void StartIdleAnim(CPed* ped); // 0x653310 starts the idle anim (ProcessPed calls it while +0x10 is unset)
    ~CTaskSimpleSitIdle() {}                        // 0x65a750 (deleting dtor)
    char m_bSitAfterStep;                // +0x8 (gta-reversed, by use)
    char pad_9[3];
    int m_durationMs;                     // +0xc time (gta-reversed, by use)
    CAnimBlendAssociation* m_anim; // +0x10 (gta-reversed, by use)
    CTaskTimer m_Timer; // +0x14
};

class CTaskSimpleSlideToCoord : public CTaskSimpleRunNamedAnim { // vtable 0x8bb1b4
public:
    ~CTaskSimpleSlideToCoord();
    CTaskSimpleSlideToCoord(CVector* src, float heading, float speed); // 0x695d40 (no anim)
    CTaskSimpleSlideToCoord(CVector* target, float heading, float speed, const char* anim, const char* block,
                            int flags, float blend, bool b4, int time); // 0x695db0
    CTask* Clone();                                                     // 0x696e50
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x695e30
    bool ProcessPed(CPed* ped);                  // 0x695e50
    CVector m_SlideToPos;                            // +0x64 target (gta-reversed, by use)
    float m_AimingRotation;                              // +0x70 heading to take (when bit 0 of +0x78 is set) (gta-reversed, by use)
    float m_Speed;                              // +0x74 speed scale (gta-reversed, by use)
    unsigned char field_78;                      // +0x78 flags: bit 0 set the heading, bit 1 waits for the anim (0x63b750)
    char pad_79[3];
    unsigned m_EndTime; // +0x7c end time (-1: not set) (gta-reversed, by use)
};

class CTaskSimpleStandStill : public CTaskSimple { // vtable 0x8b8bf4 (0x20; ctor 0x651550 staged in build/exe/pending)
public:
    CTaskSimpleStandStill(int time, bool looped, bool idle, float blend); // 0x651550
    ~CTaskSimpleStandStill();                                             // 0x6515a0 (out of line; locals and deleting dtors call it)
    int GetTaskType();
    bool MakeAbortable(CPed*, int, CEvent*);
    CTask* Clone();             // 0x658270
    bool ProcessPed(CPed* ped); // 0x6515b0
    int field_8;                // +0x8 time (ms, < 0: forever)
    CTaskTimer timer; // +0xc
    bool field_18; // +0x18 looped
    bool ends_with_idle_anim; // +0x19 ends with the idle anim (3)
    char pad_1a[2];
    float blend_delta; // +0x1c blend delta
};
typedef char CTaskSimpleStandStill_size_check[sizeof(CTaskSimpleStandStill) == 0x20 || sizeof(void*) != 4 ? 1 : -1];

class CTaskSimpleOnEscalator : public CTaskSimpleStandStill { // vtable 0x8a5434
public:
    bool ProcessPed(CPed* ped);                                               // 0x651740
    CTaskSimpleOnEscalator() : CTaskSimpleStandStill(0, true, false, 8.0f) {} // inline (Clone 0x4c16b0, 0x4c5380)
    ~CTaskSimpleOnEscalator(); // deleting dtor body inlines this destructor
    CTask* Clone();                                                           // 0x4c16b0
    int GetTaskType();
};

class CTaskSimpleStandUp : public CTaskSimple { // vtable 0x8b8e4c
public:
    CTask* Clone(); // 0x658900
    ~CTaskSimpleStandUp();
    CTaskSimpleStandUp(char); // 0x6533a0
    int GetTaskType();
    void StartAnim(CPed*); // 0x6534e0
    bool ProcessPed(CPed*);
    bool MakeAbortable(CPed*, int, CEvent*);
    char m_sitAfterStep; // +0x8 (gta-reversed, by use)
    char m_hasAnimFinished; // +0x9 (gta-reversed, by use)
    char pad_a[0x2];
    CAnimBlendAssociation* m_anim; // +0xc (gta-reversed, by use)
public:
    static void FinishAnimStandUpCB(CAnimBlendAssociation* a0, void* p1); // 0x6534c0
};

class CTaskSimpleStealthKill : public CTaskSimple { // vtable 0x8b88dc
public:
    bool ProcessPed(CPed* p);                    // 0x650690
    void ManageAnim(CPed* ped);                 // 0x64a810
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x6426a0
    CTask* Clone();                              // 0x643970
    ~CTaskSimpleStealthKill();
    int GetTaskType();
    CTaskSimpleStealthKill(char a, CEntity* target, int b); // 0x6425b0
    char m_bKeepTargetAlive;                                               // +0x8 (gta-reversed, by use)
    char pad_9[0x3];
    CPed* m_target;        // +0xc the target (gta-reversed, by use; ManageAnim and the dtor treat it as the ped being killed)
    int m_animGrpId;         // +0x10 (gta-reversed, by use)
    char field_14;        // +0x14 aborted
    char m_bIsFinished;        // +0x15 (gta-reversed, by use)
    char pad_16[0x2];
    CAnimBlendAssociation* m_anim; // +0x18 the anim (gta-reversed, by use)
    unsigned int field_1c;           // +0x1c (read unsigned by 0x6452b8)
public:
    static void FinishAnimStealthKillCB(CAnimBlendAssociation* p0, void* data); // 0x642750 callback of the anim finish
};

class CTaskSimpleSwim : public CTaskSimple { // vtable 0x8bbbe4
public:
    // Tuning values, named as in the Android source (CTaskSimpleSwim); definitions in TaskSimpleSwim.cpp.
    static float SWIM_STOP_TIME;         // 0x949224 the swim ends once m_fSwimStopTime is above it (15.0)
    static float SWIM_DIVE_UNDER_ANGLE;  // 0x949228 degrees: the dive angle (m_fRotationX) when the dive starts (-35.0)
    CTaskSimpleSwim(CVector*, CPed*); // 0x6b5690
    ~CTaskSimpleSwim();         // 0x6b5760
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*);
    bool ProcessPed(CPed*);                      // 0x6b8390
    void ProcessControlAI(CPed* ped);                 // 0x6b64c0
    void ProcessControlInput(CPlayerPed* ped);           // 0x6b57f0
    void ProcessSwimAnims(CPed* ped);                 // 0x6b6900
    void ProcessSwimmingResistance(CPed* ped);                 // 0x6b7190
    void CreateFxSystem(CPed* ped, RwMatrix* parent); // 0x6b7a70 starts the water ripples fx (ped: unused, as in Android)
    void DestroyFxSystem();                          // 0x6b7ac0 kills the fx
    void ProcessEffects(CPed* ped);                 // 0x6b7ae0
    char field_8;                                // +0x8 (0x6b8390: with a non-4 state, the player may say something)
    char m_bAnimBlockRefAdded; // +0x9 (gta-reversed CTaskSimpleSwim, by use: the dtor's RemoveAnimBlockRef)
    short m_nSwimState; // +0xa state (4: the dive / climb out) (gta-reversed, by use)
    int m_AnimID;   // +0xc the anim id the swim ends with (0xbf: none) (gta-reversed, by use)
    float field_10; // +0x10 a float, stored from the float at 0x8a1dc8 (-1.0f) by the ctor (0x6b5690)
    CVector m_vecPos; // +0x14 swim target, copied by the ctor and subtracted from the ped's position in ProcessPed
    CPed* m_pPed; // +0x20 the ped to swim to (referenced) (gta-reversed, by use)
    float m_fRotationX;           // +0x24 (gta-reversed, by use: cos/sin of the swim, advanced by the time step)
    float m_fTurningRotationY;    // +0x28 (gta-reversed, by use: the body's Y rotation in 0x6b7940)
    float m_fUpperTorsoRotationX; // +0x2c (gta-reversed, by use: the torso's X rotation, zeroed in 0x6b64c0)
    float m_fAimingRotation;      // +0x30 (gta-reversed, by use: the aim angle, zeroed in 0x6b64c0)
    float m_fStateChanger;        // +0x34 (gta-reversed, by use: 0 normally, set by the state changes; 0x6b7190 writes it as an int too)
    CEntity* m_pEntity;      // +0x38 the entity to climb out onto (0x657610) (gta-reversed, by use)
    CVector climb_point;       // +0x3c climb point
    float climb_heading;         // +0x48 climb heading
    unsigned char field_4c; // +0x4c
    char pad_4d[3]; // +0x4d
    float m_fRandomMoveBlendRatio; // +0x50 (gta-reversed, by use in 0x6b64c0: random 1.5..3.0 when 0)
    float m_fSwimStopTime;      // +0x54 (0x6b8390: finished above 15.0) (gta-reversed, by use)
    unsigned m_nTimeStep;   // +0x58 a countdown in ms (gta-reversed, by use)
    CFxSystem* m_pFxSystem; // +0x5c an fx, stopped when the task ends (gta-reversed, by use)
    char m_bTriggerWaterSplash; // +0x60 (gta-reversed, by use in 0x6b7ae0: set once the splash is made)
    char pad_61[2]; // +0x61
    char field_63; // +0x63
public:
    void ApplyRollAndPitch(CPed* ped); // 0x6b7940  (from Ped.cpp)
};
typedef char CTaskSimpleSwim_size_check[sizeof(CTaskSimpleSwim) == 0x64 || sizeof(void*) != 4 ? 1 : -1];

class CTaskSimpleThrowControl : public CTaskSimple { // vtable 0x8b85d4
public:
    ~CTaskSimpleThrowControl();
    CTaskSimpleThrowControl(CEntity*, CVector*); // 0x63f4d0
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*);
    bool ProcessPed(CPed*); // 0x63f620
    char field_8;           // +0x8 done
    char throw_started;           // +0x9 the throw task was started
    char pad_a[0x2];
    CEntity* m_TargetEntity;     // +0xc
    CVector m_TargetPos;  // +0x10 (+0x10..+0x1b)
};

class CTaskSimpleThrowProjectile : public CTaskSimple { // vtable 0x8b85ac
public:
    bool ProcessPed(CPed* p);                    // 0x64c2b0
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x63f390
    CTask* Clone();                              // 0x643030
    ~CTaskSimpleThrowProjectile();
    int GetTaskType();
    CTaskSimpleThrowProjectile(CEntity* target, CVector pos); // 0x63f260
    void StartThrowAnim(CPed* ped);                                  // 0x645ee0 starts the throw anim (+0xc)
    char m_bIsFinished;                                                 // +0x8 (gta-reversed, by use)
    char field_9;                                                 // +0x9
    char m_bButtonReleased;                                                 // +0xa (gta-reversed, by use)
    char pad_b;
    CAnimBlendAssociation* m_Anim; // +0xc (gta-reversed, by use)
    CEntity* m_TargetEntity;              // +0x10 (gta-reversed, by use)
    CVector m_TargetPos;               // +0x14 (gta-reversed, by use)
    int m_ButtonCounter;                   // +0x20 start time (gta-reversed, by use)
public:
    void ControlThrow(char a, CEntity* b, CVector* c); // 0x63f430  (from TaskSimplePlayerOnFoot.cpp)
};

class CTaskSimpleTired : public CTaskSimple { // vtable 0x8b8dd4 (0x1c)
public:
    ~CTaskSimpleTired() {}
    CTaskSimpleTired(int time);                     // 0x652fb0
    bool MakeAbortable(CPed* ped, int b, CEvent* ev); // 0x653090
    int GetTaskType();
    CTask* Clone();              // 0x658770
    bool ProcessPed(CPed* ped);  // 0x65a620
    void StartAnim(CPed* ped); // 0x653000 starts the anim
    int m_TiredDurationMs;                 // +0x8 time (gta-reversed, by use)
    CTaskTimer m_Timer;                  // +0xc
    CAnimBlendAssociation* m_TiredAnim; // +0x18 the anim (gta-reversed, by use)
};

class CTaskSimpleTogglePedThreatScanner : public CTaskSimple { // vtable 0x8a3be8
public:
    ~CTaskSimpleTogglePedThreatScanner() {}
    CTaskSimpleTogglePedThreatScanner(char, char, char);
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    CTask* Clone();
    bool ProcessPed(CPed*); // 0x655bd0
    char m_bScanAllowedScriptPed;           // +0x8 (gta-reversed, by use)
    char m_bScanAllowedInVehicle;           // +0x9 (gta-reversed, by use)
    char m_bScanAllowedScriptedTask;           // +0xa (gta-reversed, by use)
};

class CTaskSimpleTriggerLookAt : public CTaskSimple { // vtable 0x8b935c
public:
    CTaskSimpleTriggerLookAt(CEntity* target, int time, int b, CVector pos, bool flag, float r, int d, int e); // 0x656900
    ~CTaskSimpleTriggerLookAt(); // 0x6569b0
    CTask* Clone();                                                                                                  // 0x656a10
    bool ProcessPed(CPed* ped);                                                                                      // 0x656ad0
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    // the arguments of the IK look (0xca21e0 LookAt) it triggers, in call order
    CEntity* m_Entity;          // +0x8 target (referenced) (gta-reversed, by use)
    int m_Time;            // +0xc time (gta-reversed, by use)
    int m_OffsetBoneTag;           // +0x10 (gta-reversed, by use)
    CVector m_OffsetPos;       // +0x14 position (gta-reversed, by use)
    bool m_UseTorso;          // +0x20 passed on as the (bool) useTorso argument of 0x636750: a bool, or the call would normalise it (gta-reversed, by use)
    float m_Speed;         // +0x24 (gta-reversed, by use)
    int m_BlendTime;           // +0x28 (gta-reversed, by use)
    char m_NonNullEntity;          // +0x2c (gta-reversed, by use)
    signed char m_Priority;   // +0x2d (gta-reversed, by use)
};

class CTaskSimpleTurn180 : public CTaskSimple { // vtable 0x8b8f4c
public:
    CTask* Clone();              // 0x658b50
    void StartTurnAnim(CPed* ped); // 0x65af00 starts the turn anim
    ~CTaskSimpleTurn180();
    CTaskSimpleTurn180();
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    bool ProcessPed(CPed*);
    char field_8; // +0x8
    char pad_9[0x3];
    CAnimBlendAssociation* field_c; // +0xc the turn anim
public:
    static void FinishAnimTurn180CB(CAnimBlendAssociation* a0, void* p1); // 0x653fe0 the turn anim's finish callback
};

class CTaskSimpleUninterruptable : public CTaskSimple { // vtable 0x8a2af8
public:
    CTaskSimpleUninterruptable();
    ~CTaskSimpleUninterruptable() {}
    int GetTaskType();
    bool ProcessPed(CPed* p);
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*);
};

class CTaskSimpleUseAtm : public CTaskSimpleRunAnim { // vtable 0x8a39d4
public:
    CTaskSimpleUseAtm() : CTaskSimpleRunAnim(0, 151, 4.0f, 420, "UseAtm", 0) {} // inline: rebuilt from the copy in Clone
    CTask* Clone();
    bool IsInterruptable(int arg0); // 0x4938a0 (a vtable slot; the same code as CEntity::TestCollision 0x403e70)
};

struct CWeaponInfo;
class CTaskSimpleUseGun : public CTaskSimple { // vtable 0x8b853c
public:
    static float WEAPON_RE_AIM_RATE; // 0x946738 (name: Android CTaskSimpleUseGun::WEAPON_RE_AIM_RATE)
    CTaskSimpleUseGun(CEntity* target, CVector v, char a, short b, char c);           // 0x63d9a0
    bool ControlGun(CPed* ped, CEntity* target, char mode);                          // 0x63db60
    void ClearAnim(CPed* ped);                                                      // 0x63dcc0 (gta-reversed, by behaviour)
    bool ControlGunMove(class CVector2D* v);                                             // 0x63dbe0 (gta-reversed, by behaviour)
    void RemoveStanceAnims(CPed* ped, float blend);                                         // 0x63e4a0 (gta-reversed, by behaviour)
    void FireGun(CPed* ped, int hand);                                            // 0x63e6f0
    void Reset(CPed* ped, CEntity* target, CVector v, int unused, short b); // 0x645130 a new target / command
    void StartAnim(CPed* ped);                                                      // 0x6452c0 the pending anim state (+0xf) started
    void AimGun(CPed* ped);                                                      // 0x63e8d0
    void SetMoveAnim(CPed* ped);                                                      // 0x63df70 (gta-reversed, by behaviour)
    bool SetPedPosition(void* p);                                                     // 0x645250
    bool ProcessPed(CPed* p);                                                         // 0x64b640
    bool MakeAbortable(CPed* a, int b, CEvent* c);                                      // 0x6451a0
    CTask* Clone();                                                                   // 0x642f30
    ~CTaskSimpleUseGun();
    int GetTaskType();
    // fields from the ctor (0x63d9a0)
    char m_IsFinished;  // +0x8 (gta-reversed, by use)
    char m_IsInControl;  // +0x9 (1 in the ctor) (gta-reversed, by use)
    char m_HasMoveControl;  // +0xa (gta-reversed, by use)
    char m_HasFiredGun;  // +0xb (gta-reversed, by use)
    char field_c;  // +0xc
    char field_d;  // +0xd bits 0, 1: a hand (0x63e6f0) to finish
    char field_e;  // +0xe
    char field_f;  // +0xf
    char m_nLastCommand; // +0x10 (-1 in the ctor, Android GetIsFiring tests 2 and 3)
    char pad_11[0x3];
    float field_14;                  // +0x14
    float field_18;                  // +0x18
    CEntity* field_1c;               // +0x1c the target
    CVector field_20;                // +0x20
    CAnimBlendAssociation* field_2c; // +0x2c
    CWeaponInfo* weapon_info;           // +0x30 the weapon info in use
    short field_34;                  // +0x34
    short field_36;                  // +0x36 (+0x36..+0x39 = 0xff0000 in the ctor)
    unsigned char field_38; // +0x38
    char field_39;                   // +0x39
    char field_3a;                   // +0x3a
    char field_3b;                   // +0x3b
public:
    bool PlayerPassiveControlGun();                 // 0x63dbc0  (from TaskSimplePlayerOnFoot.cpp)
    void StartCountDown(unsigned char frames, bool limit); // 0x63dc90 (gta-reversed, by behaviour)
    void AbortIK(CPed* ped);        // 0x63dad0 (gta-reversed, by behaviour)
public:
    static bool RequirePistolWhip(CPed* ped, CEntity* target); // 0x63dd30
};

class CTaskSimpleWaitForBus : public CTaskSimple { // vtable 0x8b910c
public:
    CTask* Clone(); // 0x659390
    ~CTaskSimpleWaitForBus() {}
    CTaskSimpleWaitForBus();
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    bool ProcessPed(CPed*); // 0x654e10
    class CVehicle* m_bus; // +0x8 the bus (gta-reversed m_bus)
};

class CTaskSimpleWaitForPizza : public CTaskSimple { // vtable 0x8b913c (0x14)
public:
    ~CTaskSimpleWaitForPizza() {}
    CTaskSimpleWaitForPizza() {} // inlined in Clone 0x659400; the out-of-line copy is 0x654ea0
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    CTask* Clone();             // 0x659400
    bool ProcessPed(CPed* ped); // 0x654ef0
    CTaskTimer timer; // +0x8
};

class CTaskSimpleWaitUntilAreaCodesMatch : public CTaskSimpleStandStill { // vtable 0x8b94f4
public:
    // inline (Clone 0x659a80, the deleting dtor 0x65cb50); out-of-line copies 0x657a50, 0x657af0
    CTaskSimpleWaitUntilAreaCodesMatch(CPed* ped);
    ~CTaskSimpleWaitUntilAreaCodesMatch();
    int GetTaskType();
    bool MakeAbortable(CPed*, int, CEvent*);
    CTask* Clone();             // 0x659a80
    bool ProcessPed(CPed* ped); // 0x657b50
    CPed* m_pedToWaitFor;             // +0x20 (referenced) whose area code the ped waits for (gta-reversed, by use)
};

class CTaskSimpleWaitUntilLeaderAreaCodesMatch : public CTaskSimpleWaitUntilAreaCodesMatch { // vtable 0x8b749c
public:
    int GetTaskType();
    CTaskSimpleWaitUntilLeaderAreaCodesMatch(CPed* leader) // 0x611e80
        : CTaskSimpleWaitUntilAreaCodesMatch(leader), field_24(0), leader_task_found(0) {}
    ~CTaskSimpleWaitUntilLeaderAreaCodesMatch() {}          // 0x611eb0
    CTask* Clone();                                         // 0x611ec0
    bool MakeAbortable(CPed* ped, int b, CEvent* ev);         // 0x657ba0
    bool ProcessPed(CPed* ped);                             // 0x657bc0
    char field_24;                                          // +0x24
    char pad_25[0xf];
    char leader_task_found; // +0x34 the leader's task found
};

class CTaskSimpleWaitUntilPedIsInCar : public CTaskSimple { // vtable 0x8ba184
public:
    CTaskSimpleWaitUntilPedIsInCar(CPed* ped); // 0x66e7e0 (0x10)
    bool ProcessPed(CPed* p);                         // 0x66e8c0
    CTask* Clone();                                   // 0x66fad0
    ~CTaskSimpleWaitUntilPedIsInCar();
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    CPed* m_pedToWaitFor;        // +0x8 the ped (referenced) (gta-reversed, by use)
    char got_in;         // +0xc the ped got in (task 0x320 seen)
};

class CTaskSimpleWaitUntilPedIsOutCar : public CTaskSimple { // vtable 0x8ba15c
public:
    CTaskSimpleWaitUntilPedIsOutCar(CPed* ped, CVector* pos); // 0x66e610 (0x1c)
    bool ProcessPed(CPed* p);                                        // 0x66e700
    CTask* Clone();                                                  // 0x66fa40
    ~CTaskSimpleWaitUntilPedIsOutCar();
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    CPed* m_PedToWaitFor;        // +0x8 the ped (referenced)
    char field_c;         // +0xc first call
    char pad_d[3];
    CVector m_Pos; // +0x10 (gta-reversed, by use)
};

// Anim callbacks and helpers of the get-up / fall / jump / land / climb tasks (src/Tasks/TaskTypes/TaskInAirAndJump.cpp, TaskGetUp.cpp, TaskFall.cpp, TaskSimpleLandAnim.cpp)
void FinishAnimGetUpCB(CAnimBlendAssociation* pAnim, void* pData);  // 0x6a3770 android CTaskSimpleGetUp::FinishAnimGetUpCB
void FinishFallAnimCB(CAnimBlendAssociation* pAnim, void* pData);   // 0x6a3de0 android CTaskSimpleFall::FinishAnimFallCB
void FinishAnimLandCB(CAnimBlendAssociation* pAnim, void* pData);   // 0x6a4720 android CTaskSimpleLand::FinishAnimLandCB
void FinishAnimLaunchCB(CAnimBlendAssociation* pAnim, void* pData); // 0x6a5740 android CTaskSimpleJump::FinishAnimLaunchCB
void DeleteAnimClimbCB(CAnimBlendAssociation* pAnim, void* pData);  // 0x6a5a90 android CTaskSimpleClimb::DeleteAnimClimbCB
unsigned char CTaskComplexFallToDeath_CalcFall(CPed* ped, int* iFallDir, unsigned char* bOverRailing); // 0x6a4e50 android CTaskComplexFallToDeath::CalcFall
CEntity* CTaskSimpleClimb_ScanToGrab(CPed* ped, CVector* pos, float* f, unsigned char* b, int bLaunch, bool bTestStandup, bool bTestDropOtherSide,
                                     CVector* pAbsPos); // 0x6abe20 android CTaskSimpleClimb::ScanToGrab
