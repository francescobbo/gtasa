#pragma once
// Task classes derived from CTaskComplex (RTTI names; vtable addresses in comments).
// One declaration per class, unified from the per-unit declarations of the bulk lifters
// (tools/lowhang). Members are only what matched code proves; slot names: see the base headers.
#include "Task.h"
#include "PedAttractorManager.h"
#include "Entity.h"
#include "Vehicle.h"
#include "Ped.h"
#include "Vector.h"
#include "Timer.h"
#include "tasks/TaskTimer.h"
#include "NodeAddress.h"
#include "IntTriple.h"
#include "InteriorInfo.h"
// Dtors the original calls out of line from other units' deleting dtors (~CTaskComplexJump 0x6a57a0,
// ~CTaskComplexUseClosestFreeScriptedAttractor 0x656bd0): units that only call them define TASK_DTOR_EXTERN
// first, so the empty body is not inlined there.
#ifdef TASK_DTOR_EXTERN
#define TASK_DTOR_BODY ;
#else
#define TASK_DTOR_BODY \
    {}
#endif
class CPed;
class CCopPed;
class CVehicle;
struct CAccident;
class CEntity;
class CObject;
struct CScriptedEffectPair;
class CPedAttractor;

class CTaskComplexArrestPed : public CTaskComplex { // vtable 0x8bbc9c
public:
    CTaskComplexArrestPed(CPed* ped);            // 0x6b8bb0
    CTask* ControlSubTask(CPed* p);               // 0x6ba470
    CTask* CreateFirstSubTask(CPed* p);           // 0x6be720
    CTask* CreateNextSubTask(CPed* p);            // 0x6be070
    CTask* CreateSubTask(int type, CPed* other); // 0x6ba090 builds the subtask of a type
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x6b8c80
    CTask* Clone();                              // 0x6b9df0
    ~CTaskComplexArrestPed();
    int GetTaskType();
    unsigned char field_c; // +0xc (read as a flag byte by ControlSubTask, 0x6ba470)
    char pad_d[0x3];
    CPed* m_PedToArrest; // +0x10 (gta-reversed, by use)
    char pad_14[0xc];
    CVehicle* field_20; // +0x20 (set to 0 by the ctor 0x6b8bb0; holds a vehicle, see 0x6bd391)
};

class CTaskComplexAttractorPartnerWait : public CTaskComplex { // vtable 0x8b91f4
public:
    CTask* Clone(); // 0x659590
    ~CTaskComplexAttractorPartnerWait() {}
    CTaskComplexAttractorPartnerWait(char, const struct CScriptedEffectPair*);
    int GetTaskType();
    CTask* CreateNextSubTask(CPed* p);
    CTask* ControlSubTask(CPed* p);
    CTask* CreateFirstSubTask(CPed*);
    char m_IsLeader; // +0xc (gta-reversed, by use)
    char pad_d[0x3];
    const struct CScriptedEffectPair* field_10; // +0x10 the script effect pair; CreateFirstSubTask reads Effects[m_IsLeader ? 0 : 1].WaitingTask
};

class CColSphere;
class CTaskComplexAvoidEntity : public CTaskComplex { // vtable 0x8bb0b4
public:
    ~CTaskComplexAvoidEntity();
    CTaskComplexAvoidEntity(int, CEntity*, int*); // 0x6941c0 (move state, entity, target)
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*);
    CTask* CreateNextSubTask(CPed*);
    CTask* CreateFirstSubTask(CPed*);
    CTask* ControlSubTask(CPed*);
    void LookBeyondTarget(class CPed* ped);                  // 0x6942d0 the ped looks at a point beyond the target
    void AbortLook(class CPed* ped);                  // 0x6944b0 that look aborted
    void ComputeSphere(CColSphere* sphere, CEntity** entities); // 0x6997f0 the sphere round up to 16 entities
    void ComputeAvoidSphere(class CPed* ped, CColSphere* sphere);    // 0x699cb0 the sphere round the entity, at the ped's z
    void ComputeDetourTarget(class CPed* ped);                  // 0x699d20
    CEntity* field_c;                                   // +0xc the entity (referenced)
    int move_state;                                       // +0x10 move state
    CVector start_pos;                                   // +0x14 the ped's position at the start
    int field_20;                                       // +0x20 target (a CVector)
    float field_24;                                     // +0x24
    float field_28;                                     // +0x28
    CVector detour_point;                                   // +0x2c the detour point
    CVector field_38;                                   // +0x38
    unsigned timer_start;                                  // +0x44 timer start
    unsigned timer_length;                                  // +0x48 timer length
    short timer_set_reset;                                     // +0x4c timer set / reset
    char pad_4e[2];
    unsigned char looking; // +0x50 flag 1: looking
    char pad_51[2];
    char field_53; // +0x53
};

class CTaskComplexAvoidOtherPedWhileWandering : public CTaskComplex { // vtable 0x8bb06c
public:
    CTaskComplexAvoidOtherPedWhileWandering(CPed* ped, CVector* target, int moveState); // 0x6939c0
    ~CTaskComplexAvoidOtherPedWhileWandering();
    CTask* Clone(); // 0x696b30
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);                           // 0x693b10
    CTask* CreateNextSubTask(CPed* p);                                      // 0x693b70
    CTask* CreateFirstSubTask(CPed* p);                                     // 0x69f880
    CTask* ControlSubTask(CPed* p);                                         // 0x69cc20
    void EndLookAt(CPed* ped);                                           // 0x693ad0 ends its look-at
    void StartLookAt(CPed* ped);                                           // 0x693fe0 starts a look-at towards the target
    void ComputeSphere(CColSphere* sphere, CPed** peds);                           // 0x693bd0 the sphere round the peds
    void ComputeRouteRoundSphere(CEntity* e, CColSphere* sphere);                               // 0x693f50 the sphere at the entity's height, then the clip test (gta-reversed, by behaviour)
    bool NearbyPedsInSphere(CPed* ped, CColSphere* sphere, CPed** cands, CPed** group); // 0x69c9c0 (gta-reversed, by behaviour)
    void ComputeAvoidSphere(CPed* ped, CColSphere* sphere);                             // 0x69ca60 the sphere round the peds in the way (gta-reversed, by behaviour)
    bool ComputeDetourTarget(CPed* ped);                                           // 0x69cb80 a way round them (into field_28) (gta-reversed, by behaviour)
    CPed* m_PedToAvoid;                                                         // +0xc the ped to avoid (gta-reversed, by use)
    CVector m_StartPt;                                                      // +0x10 the ped's position when the avoiding started (gta-reversed, by use)
    CVector m_TargetPt;                                                      // +0x1c the target (gta-reversed, by use)
    CVector m_DetourTargetPt;                                                      // +0x28 (the target again)
    CVector m_NewTargetPt;                                                      // +0x34 (gta-reversed, by use)
    class CEntitySeekPosCalculator* position_calculator;                              // +0x40 the position calculator (0 in the ctor; Compute called at 0x69b7e0)
    int field_44;                                                          // +0x44
    short field_48;                                                        // +0x48
    char pad_4a[2];
    int field_4c;   // +0x4c
    int field_50;   // +0x50
    short field_54; // +0x54
    char pad_56[2];
    int m_MoveState;           // +0x58 move state (gta-reversed, by use)
    unsigned char field_5c; // +0x5c flags (low 3 bits cleared by the ctor)
};

class CTaskComplexWander : public CTaskComplex { // vtable 0x8bb02c
public:
    CTaskComplexWander(int, unsigned char, char, float); // 0x699480
    ~CTaskComplexWander();                      // 0x693530
    int GetTaskType();
    CTask* Clone() = 0; // _purecall in its vtable (0x8bb02c)
    CTask* CreateNextSubTask(CPed*);  // 0x69f210
    CTask* CreateFirstSubTask(CPed*); // 0x69f0e0
    CTask* ControlSubTask(CPed*);     // 0x69feb0
    virtual int GetWanderType() = 0; // a per-class constant (WanderFlee: 6)
    virtual void ScanForStuff(CPed* ped) = 0;
    virtual void UpdateDir(CPed* ped);                                                                              // 0x6935b0 may turn the wander direction at a node
    virtual void UpdatePathNodes(CPed* ped, unsigned char dir, int* prevNode, int* curNode, unsigned char* outDir); // 0x6936e0
    void SetPathNodesFrom(CTaskComplexWander* other);                                                                    // 0x693560 takes over the other's nodes and direction (gta-reversed, by behaviour)
    int ValidNodes();                                                                                              // 0x693740 1 when the last and the next node are both set and differ (gta-reversed, by behaviour)
    void ComputeTargetPos(CPed* ped, CVector* out, int* node);                                                           // 0x693780 the point at the node, 1 above (this unused)
    float GetDistSqOfClosestPathNodeToPed(CPed* ped);                                                                                   // 0x693810 the smaller squared distance from the ped to the last and the next node (gta-reversed, by behaviour)
    __declspec(noinline) bool ScanForBlockedNode(CPed* ped, int* node);                                                    // 0x69c8e0
    float GetHeadingToNode(CPed* ped);                                                                                   // 0x6995b0 the heading to the node
    CTask* CreateSubTask(CPed* ped, int type);                                                                        // 0x69c650 a sub task of that type
    int ScanForBlockedNodeByEntity(CVector* p, CEntity* e);                                                                        // 0x699510
    void ScanForBlockedNodes(CPed* ped);                                                                                    // 0x69f7d0 (gta-reversed, by behaviour)

    // The unions alias one slot under the names the units use (different access widths, same offsets).
    int m_nMoveState; // +0xc move state (gta-reversed m_nMoveState)
    union {
        unsigned char m_nDir; // (gta-reversed, by use)
        unsigned char dir;
    }; // +0x10 direction (m_nDir)
    char pad_11[3];
    float m_fTargetRadius; // +0x14 target radius (m_fTargetRadius) (gta-reversed, by use)
    union {
        int lastNode;
        struct {
            unsigned short field_18;
            unsigned short field_1a; // +0x1a the node's second short
        };
    }; // +0x18 last node (m_LastNode; two shorts)
    union {
        int node;
        struct {
            unsigned short field_1c;
            unsigned short field_1e; // +0x1e the node's second short
        };
    }; // +0x1c next node (m_NextNode; 0xffff: none)
    unsigned int m_nLastUpdateDirFrameCount; // +0x20 last UpdateDir frame (m_nLastUpdateDirFrameCount) (gta-reversed, by use)
    union {
        unsigned char m_nFlags; // (gta-reversed, by use)
        unsigned char flags;
    }; // +0x24 bit0 wander sensibly, bit1 new dir, bit2 new nodes, bit3 all nodes blocked
    char pad_25[3];
};
typedef char CTaskComplexWander_size_check[sizeof(CTaskComplexWander) == 0x28 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexWanderCop : public CTaskComplexWander { // vtable 0x8a3584
public:
    CTaskComplexWanderCop(int moveState, unsigned char dir); // 0x465600
    ~CTaskComplexWanderCop() {
        if (m_pGoToPointAndStandStillTask) delete m_pGoToPointAndStandStillTask; // (gta-reversed, by use)
    }
    CTask* Clone();                      // 0x4656c0
    CTask* CreateNextSubTask(CPed* ped);  // 0x69fab0
    CTask* CreateFirstSubTask(CPed* ped); // 0x69f9a0
    CTask* ControlSubTask(CPed* ped);     // 0x6a0090
    int GetWanderType();                 // 0x465760
    void ScanForStuff(CPed* ped);        // 0x69a2a0
    int ShouldPursuePlayer(CPed* ped);          // 0x694990 (gta-reversed, by behaviour)
    void LookForCarAlarms(CPed* ped);         // 0x6949f0 (gta-reversed, by behaviour)
    void LookForStolenCopCars(CPed* ped);         // 0x694af0 (gta-reversed, by behaviour)
    bool LookForCriminals(CPed* ped);         // 0x694b60

    CTask* m_pGoToPointAndStandStillTask; // +0x28, owned
    CTaskTimer field_2c; // +0x2c scan timer
    unsigned no_scan_before; // +0x38 nothing before this time
    int field_3c;    // +0x3c
    CPed* m_pLastCriminalPedLookedFor;  // +0x40 the criminal last chased (m_pLastCriminalPedLookedFor in gta-reversed; not referenced)
    CTaskTimer m_pursuitWaitTimer; // +0x44 (Android TaskGoTo.h), started at 0x69fab0
};
typedef char CTaskComplexWanderCop_size_check[sizeof(CTaskComplexWanderCop) == 0x50 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexBeCop : public CTaskComplexWanderCop { // vtable 0x8a3cec
public:
    CTaskComplexBeCop(int moveState, unsigned char dir, CTask* sub); // 0x49f280 (sub: owned, field_28)
    CTask* Clone();                                                  // 0x49f350
    int GetTaskType();
};

class CTaskComplexBeInCouple : public CTaskComplex { // vtable 0x8bb9cc
public:
    CTask* ControlSubTask(CPed* p);                                                 // 0x6b1230
    CTask* CreateFirstSubTask(CPed* p);                                             // 0x6afca0
    CTask* CreateNextSubTask(CPed* p);                                              // 0x6b10c0
    bool MakeAbortable(CPed* a, int b, CEvent* c);                                   // 0x6b1000
    CTask* Clone();                                                                // 0x6aff00
    CTaskComplexBeInCouple(CPed* partner, char a, char b, char c, float r); // 0x6afbb0
    void AbortArmIK(CPed* ped);                                            // 0x6afcb0 the IK chains 0 and 1 stopped (250 ms) (gta-reversed, by behaviour)
    int GetPartnerSide(CPed* ped);                                             // 0x6afd10 the ped's side of the partner: 1 right (or on the line), 2 left (gta-reversed, by behaviour)
    ~CTaskComplexBeInCouple();
    int GetTaskType();
    char pad_c[0x4];
    CPed* m_Partner;                    // +0x10 the partner (gta-reversed, by use)
    char m_IsLeader, field_15, field_16; // +0x14 (see 0x6b1230)
    char pad_17;
    float m_GiveUpDist; // +0x18 (gta-reversed, by use)
    char m_PrevSide;  // +0x1c (gta-reversed, by use)
};
typedef char CTaskComplexBeInCouple_size_check[sizeof(CTaskComplexBeInCouple) == 0x20 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexBeInGroup : public CTaskComplex { // vtable 0x8b9194
public:
    ~CTaskComplexBeInGroup() {}
    CTaskComplexBeInGroup(int, char); // 0x655250
    int GetTaskType();
    CTask* Clone();                              // 0x659490
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x6552b0
    CTask* CreateNextSubTask(CPed* p);            // 0x655340
    CTask* CreateFirstSubTask(CPed* p);           // 0x6553b0
    void MonitorSecondaryGroupTask(CPed*);                     // 0x6554d0 (gta-reversed, by behaviour)
    void* MonitorMainGroupTask(CPed*);                    // 0x655420 (gta-reversed, by behaviour)
    CTask* ControlSubTask(CPed*);
    int m_nGroupId;   // +0xc (gta-reversed, by use)
    char m_bIsLeader; // +0x10 (gta-reversed, by use)
    char pad_11[0x3];
    CPed* m_Ped; // +0x14 (gta-reversed, by use)
    CTask* m_MainTask; // +0x18 (gta-reversed, by use)
    int m_nMainTaskId; // +0x1c (gta-reversed, by use)
    CTask* m_SecondaryTask; // +0x20 (gta-reversed, by use)
    int m_nSecondaryTaskSlot; // +0x24 (gta-reversed, by use)
};

class CTaskComplexBeStill : public CTaskComplex { // vtable 0x8b746c
public:
    CTaskComplexBeStill();
    ~CTaskComplexBeStill() {}
    int GetTaskType();
    CTask* Clone();
    CTask* CreateNextSubTask(CPed*);
    CTask* CreateFirstSubTask(CPed*); // 0x651b40
    CTask* ControlSubTask(CPed* p);
};

class CTaskComplexCarDrive : public CTaskComplex { // vtable 0x8b993c
public:
    CTaskComplexCarDrive() {}
    CTaskComplexCarDrive(CVehicle* veh, float speed, int a, int style); // 0x660150
    CTaskComplexCarDrive(CVehicle* veh);                              // 0x6601d0 (speed 0, -1, style 0)
    ~CTaskComplexCarDrive();                                               // 0x660240 (fields at +0xc.., see CTaskComplexCarDriveWander)
    CTask* Clone();                                                        // 0x661970
    int GetTaskType();
    CTask* CreateNextSubTask(CPed*);                       // 0x669c50
    CTask* CreateFirstSubTask(CPed*);                      // 0x669f60
    CTask* ControlSubTask(CPed*);                          // 0x66a0a0
    virtual void SetUpCar();                              // 0x6602e0 saves the vehicle's driving bytes (+0x1d..+0x1f, +0x20 = 1)
    virtual CTask* CreateSubTaskCannotGetInCar(CPed* ped); // 0x667990 (0)
    virtual CTask* Drive(CPed* ped);                       // 0x6602d0 field_8
    CTask* CreateSubTask(int type, class CPed* ped);        // 0x667710 the subtask for a task type
    CVehicle* m_Veh;                                    // +0xc the vehicle (gta-reversed m_Veh, paired by offset)
    float m_CruiseSpeed;                                       // +0x10 speed (gta-reversed, by use)
    int m_DesiredCarModel;                                         // +0x14 -1 (gta-reversed, by use)
    int m_CarDrivingStyle;                                         // +0x18 (gta-reversed, by use)
    char field_1c;                                        // +0x1c 1
    unsigned char m_OriginalDrivingStyle, field_1e, field_1f;           // +0x1d vehicle bytes +0x3b9, +0x3ba, +0x3d0 (saved)
    char m_bIsCarSetUp;                                        // +0x20 the bytes were saved (gta-reversed, by use)
    char pad_21[3];
};
typedef char CTaskComplexCarDrive_size_check[sizeof(CTaskComplexCarDrive) == 0x24 || sizeof(void*) != 4 ? 1 : -1]; // Clone 0x661970 allocates 0x24

class CTaskComplexCarDriveMission : public CTaskComplexCarDrive { // vtable 0x8b99b4
public:
    CTaskComplexCarDriveMission(CVehicle*, CEntity*, int, int, float);    // 0x6604a0 (veh, target +0x24, mission +0x28, style, speed)
    ~CTaskComplexCarDriveMission();                            // 0x660550
    CTask* Clone();                                            // 0x661ac0
    int GetTaskType();
    void SetUpCar();   // 0x6605b0
    CEntity* m_pTargetVehicle; // +0x24 target (gta-reversed, by use; a vehicle or a ped: CreateSubTask passes a ped)
    int m_nCarMission;     // +0x28 mission (gta-reversed, by use)
};
typedef char CTaskComplexCarDriveMission_size_check[sizeof(CTaskComplexCarDriveMission) == 0x2c || sizeof(void*) != 4 ? 1 : -1]; // Clone 0x661ac0 allocates 0x2c

class CTaskComplexCarDriveMissionFleeScene : public CTaskComplexCarDriveMission { // vtable 0x8a54c0
public:
    CTaskComplexCarDriveMissionFleeScene(CVehicle* a0) : CTaskComplexCarDriveMission(a0, 0, 1, 2, 40.0f) {} // inline: rebuilt from the copy in Clone
    ~CTaskComplexCarDriveMissionFleeScene(); // deleting dtor body inlines this destructor
    int GetTaskType();
    CTask* Clone();
};

class CTaskComplexCarDriveMissionKillPed : public CTaskComplexCarDriveMission { // vtable 0x8a54fc
public:
    CTaskComplexCarDriveMissionKillPed(CVehicle* a0, CEntity* a1) : CTaskComplexCarDriveMission(a0, a1, 54, 3, 40.0f) {} // inline: rebuilt from the copy in Clone
    ~CTaskComplexCarDriveMissionKillPed(); // 0x4c1a50
    int GetTaskType();
    CTask* Clone();
};

class CTaskComplexCarDriveWander : public CTaskComplexCarDrive { // vtable 0x8b9978 (0x24 bytes)
public:
    CTaskComplexCarDriveWander(CVehicle* veh, int style, float speed); // 0x660310
    ~CTaskComplexCarDriveWander() {}
    CTask* Clone(); // 0x661a20
    int GetTaskType();
    void SetUpCar();                              // 0x6603b0
    CTask* CreateSubTaskCannotGetInCar(CPed* ped); // 0x6679d0 the ped type's wander task (0x69ece0)
};
typedef char CTaskComplexCarDriveWander_size_check[sizeof(CTaskComplexCarDriveWander) == 0x24 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexCarSlowBeDraggedOut : public CTaskComplex { // vtable 0x8b9ffc
public:
    CTaskComplexCarSlowBeDraggedOut(CVehicle* a0, int a1, char a2); // 0x66d570 (0x1c)
    ~CTaskComplexCarSlowBeDraggedOut();                                // 0x6724d0 (deleting 0x674920)
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*); // 0x672550
    CTask* CreateNextSubTask(CPed*);        // 0x6727d0
    CTask* CreateFirstSubTask(CPed*);       // 0x6728f0
    void SetDriveTarget(CPed* ped);           // 0x66d600 a new drive target (+0x18) for the door
    void PrepareVehicleForPedExit(CPed* ped);           // 0x66d680 the vehicle's status for the driver's door
    void PreparePedForVehicleExit(CPed* ped);           // 0x66d6d0 the ped's heading applied, state 0
    CTaskSimple* CreateSubTask_672630(int type);  // 0x672630
    CVehicle* m_Vehicle;                 // +0xc (gta-reversed, by use)
    int m_Door;                          // +0x10 (gta-reversed, by use)
    char m_IsDraggedBySelf;                         // +0x14 (gta-reversed, by use)
    char pad_15[0x3];
    class CDriveTarget* field_18; // +0x18 a 0x1c drive target (0x676300), deleted by the dtor
};

class CTaskComplexCarSlowBeDraggedOutAndStandUp : public CTaskComplex { // vtable 0x8ba02c
public:
    CTaskComplexCarSlowBeDraggedOutAndStandUp(CVehicle* veh, int door); // 0x66d760
    CTask* CreateFirstSubTask(CPed* p);                                     // 0x66db50
    CTask* CreateNextSubTask(CPed* p);                                      // 0x66da30
    bool MakeAbortable(CPed* a, int b, CEvent* c);                           // 0x66d830
    CTask* Clone();                                                        // 0x66f690
    ~CTaskComplexCarSlowBeDraggedOutAndStandUp();
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    CTask* CreateSubTask_66d860(int type, CPed* ped); // 0x66d860
    CVehicle* field_c;                     // +0xc
    int field_10;                                    // +0x10 door
};

class CTaskComplexChat : public CTaskComplex { // vtable 0x8bb93c
public:
    CTask* ControlSubTask(CPed* p);                                         // 0x6af4f0
    CTask* CreateFirstSubTask(CPed* p);                                     // 0x6af270
    CTask* Clone();                                                        // 0x6af1b0
    CTaskComplexChat(char first, CPed* partner, int a, short line); // 0x6af0c0
    ~CTaskComplexChat();
    int GetTaskType();
    CTask* CreateNextSubTask(CPed* p);
    char m_IsChatter; // +0xc this ped speaks (else a stand still) (gta-reversed, by use)
    char pad_d[3];
    CPed* m_ChatPartner; // +0x10 the partner (gta-reversed, by use)
    int m_Stage;          // +0x14 (the partner task's +0x5b) (gta-reversed, by use)
    short speech_line;        // +0x18 speech line (-1 none)
    char field_1a;         // +0x1a done
    char pad_1b;
    int frames_since_silent; // +0x1c frames since silent
};
typedef char CTaskComplexChat_size_check[sizeof(CTaskComplexChat) == 0x20 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexJump : public CTaskComplex { // vtable 0x8bb7bc
public:
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x6a57b0
    ~CTaskComplexJump() TASK_DTOR_BODY           // 0x6a57a0
        CTaskComplexJump(int);                   // 0x6a5760
    CTask* Clone();
    int GetTaskType();
    CTask* CreateNextSubTask(CPed*); // 0x6abbb0
    CTask* CreateFirstSubTask(CPed*);
    CTask* ControlSubTask(CPed*);
    CTask* CreateSubTask(int type, CPed* ped); // 0x6a96e0 (non-virtual; called from CreateNextSubTask)
    int m_ForceClimb;                              // +0xc (gta-reversed, by use)
    char m_UsePlayerLaunchForce;                            // +0x10 (gta-reversed, by use)
    char pad_11[0x2];
    char field_13; // +0x13
};

class CTaskComplexClimb : public CTaskComplexJump { // vtable 0x8a3758
public:
    CTaskComplexClimb() : CTaskComplexJump(1) {} // inline: rebuilt from the copy in Clone
    ~CTaskComplexClimb() {}                      // explicit so the deleting dtor stores this vtable before calling ~CTaskComplexJump
    int GetTaskType();
    CTask* Clone();
};

class CTaskComplexCopInCar : public CTaskComplex { // vtable 0x8bbd2c
public:
    ~CTaskComplexCopInCar();
    CTaskComplexCopInCar(CVehicle*, CPed*, CPed*, unsigned char); // 0x6b97e0
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*); // 0x6b9920
    CTask* CreateNextSubTask(CPed*);        // 0x6bd510
    CTask* CreateFirstSubTask(CPed*);       // 0x6bd450
    CTask* CreateSubTask(int ev, CPed* ped);      // 0x6b99d0 builds the task for an event type
    CTask* ControlSubTask(CPed*);           // 0x6bda60
    CVehicle* field_c;                     // +0xc the car (registered reference)
    CPed* m_Cop;                        // +0x10 the partner cop (registered reference)
    CPed* m_Suspect;                        // +0x14 the suspect (registered reference)
    // +0x18 and +0x24 are two CTaskTimer (12 bytes each: start, interval, started/stopped), named after gta-reversed's m_Timer1 / m_Timer2 (same offsets)
    CTaskTimerData field_18;               // +0x18 m_Timer1 (start, length = interval, set/reset = started/stopped flags); zeroed by the ctor
    CTaskTimerData field_24;               // +0x24 m_Timer2 (start, length = interval, set/reset flags), zeroed by the ctor
    unsigned char m_IsDriver : 1; // +0x30 bit 0 (gta-reversed, by use)
    unsigned char field_30_b1 : 1; // +0x30 bit 1 (0x2)
    unsigned char field_30_b2 : 1; // +0x30 bit 2 (0x4)
    unsigned char field_30_b3 : 1; // +0x30 bit 3 (0x8)
    unsigned char : 4;
};

class CTaskComplexCrossRoadLookAndAchieveHeading : public CTaskComplex { // vtable 0x8b8f1c
public:
    CTask* Clone(); // 0x658ae0
    ~CTaskComplexCrossRoadLookAndAchieveHeading() {}
    CTaskComplexCrossRoadLookAndAchieveHeading(int, float); // 0x653ca0
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    bool MakeAbortable(CPed*, int, CEvent*);
    CTask* CreateNextSubTask(CPed*);         // 0x653e00
    CTaskSimple* CreateSubTask(int type, CPed* ped); // 0x653d20
    CTask* CreateFirstSubTask(CPed*);
    int m_nDuration;    // +0xc (gta-reversed, by use)
    float m_fTargetHeading; // +0x10 (gta-reversed, by use)
};

class CTaskComplexDestroyCar : public CTaskComplex { // vtable 0x8b87b8
public:
    CTask* ControlSubTask(CPed* p);               // 0x649620
    CTask* CreateFirstSubTask(CPed* p);           // 0x64f4e0
    CTask* CreateNextSubTask(CPed* p);            // 0x64f320
    CTask* CreateSubTask(int type, CPed* ped);     // 0x649510 the sub-task of a type
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x641c40
    CTask* Clone();                              // 0x6435e0
    ~CTaskComplexDestroyCar();
    int GetTaskType();
    CTaskComplexDestroyCar(CVehicle* veh, int a, int b, int c); // 0x641bc0
    char field_c;                    // +0xc set to 0 by CreateFirstSubTask (0x64f4e0)
    char pad_d[0x3];
    CVehicle* m_VehicleToDestroy;    // +0x10 the vehicle (gta-reversed, by use)
    int field_14;          // +0x14
    int field_18;          // +0x18
    unsigned int field_1c; // +0x1c (read unsigned by 0x64d340's sub-task calls)
};

class CTaskComplexDestroyCarArmed : public CTaskComplex { // vtable 0x8b881c
public:
    ~CTaskComplexDestroyCarArmed();
    CTaskComplexDestroyCarArmed(CVehicle*, int, int, int); // 0x641f30
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*);
    CTask* CreateNextSubTask(CPed*);    // 0x64fc10
    CTask* CreateFirstSubTask(CPed*);   // 0x64fee0
    CTask* ControlSubTask(CPed*);       // 0x649ea0
    void CalculateSearchPositionAndRanges(CPed* p);         // 0x649b00
    void* CreateSubTask(int a, CPed* p); // 0x649c20
    char field_c;                // +0xc set to 0 by CreateFirstSubTask (0x64fee0)
    char pad_d[0x3];
    CVehicle* m_VehToDestroy;    // +0x10 the vehicle (gta-reversed, by use)
    float field_14[10];    // +0x14..+0x38
    int field_3c;          // +0x3c
    float m_fWeaponRangeClamped;        // +0x40 (gta-reversed, by use)
    int field_44;          // +0x44
    float m_PedVehDist;        // +0x48 (gta-reversed, by use)
    float field_4c;        // +0x4c
    char m_bGotoPointAndStandStill;         // +0x50 (gta-reversed, by use)
    char pad_51[0x3];
    int field_54; // +0x54
    int field_58; // +0x58
    int field_5c; // +0x5c
    int field_60; // +0x60
};

class CTaskComplexDestroyCarMelee : public CTaskComplex { // vtable 0x8b87e8
public:
    CTask* ControlSubTask(CPed* p);               // 0x64fa50
    CTask* CreateFirstSubTask(CPed* p);           // 0x64f610
    CTask* CreateNextSubTask(CPed* p);            // 0x64f850
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x641dc0
    CTask* Clone();                              // 0x643670
    ~CTaskComplexDestroyCarMelee();
    int GetTaskType();
    CTaskComplexDestroyCarMelee(CVehicle* veh); // 0x641cd0
    void CalculateSearchPositionAndRanges(CEntity* e);                     // 0x6497b0
    CTask* CreateSubTask(int type, CPed* a);         // 0x649840 the sub-task of a type (was declared on CTaskComplexDestroyCarArmed; it reads +0x14 m_VehPos, +0x30 m_PauseTimer: this class's layout, as Tasks/TaskTypes/TaskComplexDestroyCarSubTasks.cpp already says)
    char m_AbortAtLeisure;                                 // +0xc (gta-reversed, by use)
    char m_HasNewTarget;                                  // +0xd (gta-reversed, by use)
    char pad_e[0x2];
    CVehicle* m_VehToDestroy;    // +0x10 the vehicle (gta-reversed, by use)
    CVector m_VehPos;      // +0x14 (gta-reversed, by use)
    float m_MaxAtkRange;        // +0x20 (gta-reversed, by use)
    float m_MaxAtkAngleRad; // +0x24 (gta-reversed name, by use: the fighting-control angle in CreateFirstSubTask)
    float m_MaxArriveRange; // +0x28 (gta-reversed, by use)
    int field_2c;   // +0x2c
    int m_PauseTimer;   // +0x30 (gta-reversed, by use)
};

class CTaskComplexDie : public CTaskComplex { // vtable 0x8b8d64
public:
    CTask* CreateFirstSubTask(CPed* p);           // 0x6525d0
    CTask* CreateNextSubTask(CPed* p);            // 0x6524e0
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x6523a0
    CTask* Clone();                              // 0x658610
    ~CTaskComplexDie() {}
    CTaskComplexDie(int, int, int, float, float, unsigned char, unsigned char, int, unsigned char); // 0x652310
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    void SayDeathSample(CPed* ped); // 0x6523d0 the death speech for the weapon (field_c) (gta-reversed, by behaviour)
    int m_nWeaponType;                                                                                                                 // +0xc (gta-reversed, by use)
    int m_nAnimGroup;                                                                                                                // +0x10 (gta-reversed, by use)
    int m_nAnimID;                                                                                                                // +0x14 (gta-reversed, by use)
    float m_fBlendDelta;                                                                                                              // +0x18 (gta-reversed, by use)
    float m_fAnimSpeed;                                                                                                              // +0x1c (gta-reversed, by use)
    int m_nFlags;                                                                                                                // +0x20 (gta-reversed, by use)
    int m_nFallToDeathDir;                                                                                                                // +0x24 (gta-reversed, by use)
};

class CTaskComplexDieInCar : public CTaskComplex { // vtable 0x8b8ce4 (0x1c)
public:
    ~CTaskComplexDieInCar() {}
    CTaskComplexDieInCar(int weapon); // 0x651f00
    int GetTaskType();
    CTask* Clone();                               // 0x658540
    bool MakeAbortable(CPed* a, int b, CEvent* c);  // 0x651f40
    CTask* CreateNextSubTask(CPed* ped);           // 0x65a490
    CTask* CreateFirstSubTask(CPed* ped);          // 0x65a070
    CTask* ControlSubTask(CPed* ped);              // 0x65a370
    CTask* CreateSubTask(int type, CPed* ped);       // 0x651fd0 the sub task of a type
    void StopVehicle(CVehicle* veh); // 0x651f80
    int m_nWeaponType;                                  // +0xc (gta-reversed, by use)
    CTaskTimer timer; // +0x10
};

class CTaskComplexEvasiveDiveAndGetUp : public CTaskComplex { // vtable 0x8ba364
public:
    CTask* CreateFirstSubTask(CPed* p);           // 0x67cc00
    CTask* CreateNextSubTask(CPed* p);            // 0x67cad0
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x679d30
    CTask* Clone();                              // 0x67c130
    ~CTaskComplexEvasiveDiveAndGetUp();
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    CTaskComplexEvasiveDiveAndGetUp(CEntity* e, int side, const CVector& dir, bool getUp); // 0x679c40
    CTask* CreateSubTask(int type);                                                      // 0x679e50
    CVehicle* m_EvadeVeh;                                                    // +0xc (gta-reversed, by use)
    int m_UnconsciousTime;                                                                        // +0x10 (gta-reversed, by use)
    CVector m_DiveDir;                                                                    // +0x14 (gta-reversed, by use)
    bool m_bAchieveHeadingFirst;                                                                       // +0x20 (gta-reversed, by use)
    bool field_21;                                                                       // +0x21 (0 in the ctor)
};

class CTaskComplexDiveFromAttachedEntityAndGetUp : public CTaskComplexEvasiveDiveAndGetUp { // vtable 0x8a3c10
public:
    // inline (0x4c3a80, 0x4c3b40 with a zero direction)
    CTaskComplexDiveFromAttachedEntityAndGetUp(CVector* dir) : CTaskComplexEvasiveDiveAndGetUp(0, 0, *dir, true) {}
    CTask* CreateNextSubTask(CPed* p);
    CTask* CreateFirstSubTask(CPed* p);
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    CTask* Clone(); // 0x498820

public:
    CTaskComplexDiveFromAttachedEntityAndGetUp(int side); // 0x4987d0 (0x24) with a zero direction
    ~CTaskComplexDiveFromAttachedEntityAndGetUp();        // 0x4988a0 deleting
};

class CTaskComplexEnterCar : public CTaskComplex { // vtable 0x8b96c0 (abstract: Clone, GetTaskType)
public:
    CTaskComplexEnterCar() {}
    CTaskComplexEnterCar(CVehicle* veh, bool a, bool b, bool c, bool d);                      // 0x65da60 a..d: flag bits 0..3 at +0x10
    ~CTaskComplexEnterCar();                                                                     // 0x661d60 (deleting: 0x668350)
    bool MakeAbortable(CPed* a, int b, CEvent* c);                                                 // 0x65dfd0
    CTask* CreateNextSubTask(CPed* p);                                                            // 0x662780
    CTask* CreateFirstSubTask(CPed* p);                                                           // 0x668380
    CTask* ControlSubTask(CPed* p);                                                               // 0x65e130
    virtual CTask* CreateNextSubTask_AfterSimpleCarAlign(CPed* p);                                // 0x663770
    CTask* CreateSubTask(int type, CPed* ped);                                                   // 0x661df0
    int ComputeTargetDoorOppositeToFlag();                                                                           // 0x65e410 10 when entering as driver by door 8, else 0 (gta-reversed, by behaviour)
    void SetVehicleFlags(CPed* ped);                                                                 // 0x65e430 marks the door(s) in use (vehicle +0x486, +0x485 count) (gta-reversed, by behaviour)
    void PrepareVehicleForPedEnter(CPed* ped);                                                                 // 0x65e4a0 keeps / clears the vehicle's +0x3d0 (gta-reversed, by behaviour)
    void PreparePedForVehicleEnter(CPed* ped);                                                                 // 0x65e510 ped flag +0x1c bit 0 off, aborts the 0x61d440(1) task (gta-reversed, by behaviour)
    void CreateTaskUtilityLineUpPedWithCar(CPed* ped);                                                                 // 0x65e550 +0x38: a new drive target to the door
    void GetCameraStickModifier(CPed* ped, float dist, float* pitch, float* heading, float* ud, float* lr); // 0x65dbc0 camera steering while entering
    CVehicle* GetCameraAvoidVehicle();                                                                 // 0x65df20 the vehicle while the subtask is one of the getting-in ones, else 0 (gta-reversed, by behaviour)
    CVector GetTargetPos();                                                                       // 0x65db50 door position: +0x2c once a door is chosen, else a 0x320 subtask's +0x38, else 0 (gta-reversed, by behaviour)
    CVehicle* m_Car;                                                                           // +0xc the vehicle (gta-reversed, by use)
    unsigned char flag_10_0 : 1, flag_10_1 : 1, flag_10_2 : 1, flag_10_3 : 1;                    // +0x10
    char pad_11[3];
    int m_TargetDoor, field_18, field_1c, field_20; // +0x14..+0x20
    int m_MoveState;                               // +0x24 6 (gta-reversed, by use)
    char field_28;                              // +0x28 (flag byte: set to 1 by SetVehicleFlags, read as (char) by 0x661d07 and 0x664260)
    char camera_steer_mode;      // +0x29 camera steering mode (3 beyond a 20 stick, 2 accelerating, 1 otherwise; GetCameraStickModifier in TaskComplexEnterCar.cpp)
    char pad_2a[2];
    CVector m_TargetDoorPos; // +0x2c door position (copied from a 0x320 subtask's +0x38 in ControlSubTask) (gta-reversed, by use)
    class CLineUp* line_up; // +0x38 the line-up helper: a 0x1c CDriveTarget (0x676300; same object as CLineUp, see LineUp.h), deleted by the dtor
    char m_bAborting;    // +0x3c (gta-reversed, by use)
    char pad_3d[3];
    CPed* field_40; // +0x40
    char m_DoorFlagsSet;  // +0x44 (gta-reversed, by use)
    char pad_45[3];
    float m_CruiseSpeed; // +0x48 (gta-reversed, by use)
    int m_EnterCarStartTime;   // +0x4c start time (CreateFirstSubTask stores the clock; ControlSubTask passes it on) (gta-reversed, by use)
};
typedef char CTaskComplexEnterCar_size_check[sizeof(CTaskComplexEnterCar) == 0x50 || sizeof(void*) != 4 ? 1 : -1]; // the subclasses add nothing before +0x50 (AsDriver/AsPassenger: new 0x50)

class CTaskComplexDragPedFromCar : public CTaskComplexEnterCar { // vtable 0x8b9b9c
public:
    CTaskComplexDragPedFromCar(CPed* ped, int a); // 0x664260 (0x54)
    ~CTaskComplexDragPedFromCar();                       // 0x664330
    CTask* ControlSubTask(CPed* p);                       // 0x664390
    CTask* Clone();                                      // 0x668260
    CTask* CreateFirstSubTask(CPed* p);                   // 0x6686c0
    int GetTaskType();
    CPed* dragged_ped;        // +0x50 the ped dragged out
};

class CTaskComplexDriveFireTruck : public CTaskComplex { // vtable 0x8ba694
public:
    CTask* ControlSubTask(CPed* p);     // 0x682d60
    CTask* CreateFirstSubTask(CPed* p); // 0x682c40
    CTask* CreateNextSubTask(CPed* p);  // 0x682b50
    CTask* Clone();                    // 0x680eb0
    ~CTaskComplexDriveFireTruck();
    CTaskComplexDriveFireTruck(CVehicle* veh, CPed* partner, char a2); // 0x680570
    int GetTaskType();
    CTask* CreateSubTask(int type, CPed* ped); // 0x681810 (ped unused)
    CVehicle* m_pVehicle;                         // +0xc the vehicle (gta-reversed, by use)
    char m_bIsDriver;                             // +0x10 (gta-reversed, by use)
    char pad_11[0x3];
    CPed* m_pPartnerFireman;        // +0x14 the partner (gta-reversed, by use)
    class CFire* m_pFire; // +0x18 the fire (Fire.h) (gta-reversed, by use)
};

struct CPointRoute;
class CTaskComplexDrivePointRoute : public CTaskComplex { // vtable 0x8b9c44
public:
    ~CTaskComplexDrivePointRoute();
    CTaskComplexDrivePointRoute(CVehicle*, struct CPointRoute*, float, int, int, float, int); // 0x667c00
    CTask* ControlSubTask(CPed* p);
    int GetTaskType();
    CTask* Clone();
    CTask* CreateNextSubTask(CPed*);
    CTask* CreateFirstSubTask(CPed*);
    CVehicle* m_veh;    // +0xc the vehicle (ctor argument 1; the callers pass their vehicle)
    struct CPointRoute* m_route;   // +0x10 the copied route (a 100-byte pool block, freed by the dtor through 0x4680f0)
    float m_cruiseSpeed; // +0x14 (gta-reversed, by use)
    int m_mode;   // +0x18 (gta-reversed, by use)
    int m_desiredCarModel;   // +0x1c (gta-reversed, by use)
    float m_targetRadius; // +0x20 (gta-reversed, by use)
    int m_drivingStyle;   // +0x24 (gta-reversed, by use)
    int current_point;   // +0x28 the current point of the route (+0x10)
};

class CTaskComplexDriveToPoint : public CTaskComplexCarDrive { // vtable 0x8b99f0
public:
    CTaskComplexDriveToPoint(CVehicle* veh, CVector* target, float speed, int mode, int a, float radius, int style); // 0x6606b0
    CTask* Clone();                                                                                                     // 0x661b40
    ~CTaskComplexDriveToPoint() {}                                                                                      // 0x667a60 (deleting)
    int GetTaskType();
    void SetUpCar();                                        // 0x6607f0
    CTask* CreateSubTaskCannotGetInCar(CPed* ped);           // 0x660770
    CTask* Drive(CPed* ped);                                 // 0x66a300
    bool FindEntityNearTarget(CPed* ped, CEntity** list, int count); // 0x667a90 an entity of the list near the target, close to the ped's vehicle
    bool IsWayBlocked(CPed* ped);                            // 0x66a130 the ped is within 6 of the target and a scanned ped / vehicle is in the way (0x667a90)
    void SetTarget(const CVector& target);                   // 0x67f8a0 m_Point = target (name from the Android source: TaskCar.h, m_vTarget = vNewTarget)
    CVector m_Point;                                       // +0x24 target (gta-reversed, by use)
    int field_30;                                           // +0x30 mode (the ctor's mode argument; gta-reversed field_30, same offset)
    float m_Radius;                                         // +0x34 radius (gta-reversed m_Radius, same offset)
    char field_38;                                          // +0x38 done flag, stored 0 by the ctor (gta-reversed field_38, bool)
    char pad_39[0x3];                                       // +0x39
};
typedef char CTaskComplexDriveToPoint_size_check[sizeof(CTaskComplexDriveToPoint) == 0x3c || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexEnterAnyCarAsDriver : public CTaskComplex { // vtable 0x8b9a2c
public:
    ~CTaskComplexEnterAnyCarAsDriver() {}
    CTaskComplexEnterAnyCarAsDriver();
    int GetTaskType();
    CTask* CreateNextSubTask(CPed* p);
    CTask* ControlSubTask(CPed* p);
    CTask* Clone();
    CTask* CreateFirstSubTask(CPed*); // 0x667d60
};

class CTaskComplexEnterBoatAsDriver : public CTaskComplex { // vtable 0x8b97b8
public:
    CTask* CreateSubTask(int type);                  // 0x65eee0
    CTaskComplexEnterBoatAsDriver(CVehicle* veh); // 0x65ee00 (0x10)
    CTask* CreateFirstSubTask(CPed* p);               // 0x664fb0
    CTask* CreateNextSubTask(CPed* p);                // 0x664ed0
    CTask* Clone();                                  // 0x6614c0
    ~CTaskComplexEnterBoatAsDriver();
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    CVehicle* m_EnterInto;    // +0xc (gta-reversed, by use)
};

class CTaskComplexEnterCarAsDriver : public CTaskComplexEnterCar { // vtable 0x8b9acc
public:
    CTaskComplexEnterCarAsDriver(CVehicle* veh);    // 0x664120
    ~CTaskComplexEnterCarAsDriver() {}              // inlined into the deleting dtor 0x668590
    CTask* Clone();                                 // 0x668090
    int GetTaskType();
};

class CTaskComplexEnterCarAsDriverTimed : public CTaskComplex { // vtable 0x8b96f8
public:
    CTaskComplexEnterCarAsDriverTimed(CVehicle* veh, int time); // 0x65e5f0 (0x24)
    CTask* ControlSubTask(CPed* p);                                 // 0x65e740
    CTask* CreateFirstSubTask(CPed* p);                             // 0x664460
    bool MakeAbortable(CPed* a, int b, CEvent* c);                   // 0x65e6d0
    void StopTimer(CEvent* p);                                       // 0x65e840
    CTask* Clone();                                                // 0x661230
    ~CTaskComplexEnterCarAsDriverTimed();
    int GetTaskType();
    CTask* CreateNextSubTask(CPed* p);
    CVehicle* field_c;    // +0xc
    int m_enterMaxInterval;         // +0x10 the time allowed (<0: none) (gta-reversed, by use)
    int m_moveState;         // +0x14 6, passed on to the enter task's +0x24 (gta-reversed, by use)
    CTaskTimerData field_18;      // +0x18
};

class CTaskComplexEnterCarAsPassenger : public CTaskComplexEnterCar { // vtable 0x8b9b00
public:
    CTaskComplexEnterCarAsPassenger(CVehicle* veh, int a1, bool a2); // 0x664170 a1 at +0x1c
    ~CTaskComplexEnterCarAsPassenger();                              // 0x6641b0
    CTask* Clone();                                                     // 0x668100
    int GetTaskType();
};

class CTaskComplexEnterCarAsPassengerTimed : public CTaskComplex { // vtable 0x8b9728
public:
    CTaskComplexEnterCarAsPassengerTimed(CVehicle* veh, int door, int time, bool b); // 0x65e870 (0x2c)
    CTask* ControlSubTask(CPed* p);                                                      // 0x65e9d0
    CTask* CreateFirstSubTask(CPed* p);                                                  // 0x664560
    bool MakeAbortable(CPed* a, int b, CEvent* c);                                        // 0x65e960
    void StopTimer(CEvent* p);                                                            // 0x65eb10
    CTask* Clone();                                                                     // 0x6612d0
    ~CTaskComplexEnterCarAsPassengerTimed();
    int GetTaskType();
    CTask* CreateNextSubTask(CPed* p);
    CVehicle* m_TargetCar;    // +0xc
    int m_Time;         // +0x10 the time allowed (<0: none) (gta-reversed, by use)
    int field_14;         // +0x14 the door
    bool m_ShouldCarryOnAfterFallingOff;        // +0x18 (gta-reversed, by use)
    char pad_19[3];
    int m_MoveState;    // +0x1c 6, passed on to the enter task's +0x24 (gta-reversed, by use)
    CTaskTimerData m_Timer; // +0x20 (gta-reversed, by use)
};

class CTaskComplexEnterCarAsPassengerWait : public CTaskComplex { // vtable 0x8b9758
public:
    CTask* CreateSubTask(int type, CPed* ped);                                              // 0x664860
    CTaskComplexEnterCarAsPassengerWait(CVehicle* veh, CPed* ped, bool a, int b); // 0x65eb40 (0x24)
    CTask* ControlSubTask(CPed* p);                                                          // 0x664690
    CTask* CreateFirstSubTask(CPed* p);                                                      // 0x668920
    CTask* CreateNextSubTask(CPed* p);                                                       // 0x6687d0
    CTask* Clone();                                                                         // 0x661390
    ~CTaskComplexEnterCarAsPassengerWait();
    int GetTaskType();
    CVehicle* m_Car;     // +0xc
    CPed* m_WaitForPed;        // +0x10
    int field_14;          // +0x14
    bool field_18;         // +0x18
    char pad_19[3];
    int field_1c;  // +0x1c
    bool field_20; // +0x20
};

class CTaskComplexEvasiveCower : public CTaskComplex { // vtable 0x8ba4d4
public:
    CTaskComplexEvasiveCower(CEntity* entity, CVector* direction); // 0x67bb50
    CTask* CreateSubTask(int type);                                    // 0x67bc60
    CTask* CreateFirstSubTask(CPed* p);                                 // 0x67bde0
    CTask* CreateNextSubTask(CPed* p);                                  // 0x67bda0
    CTask* Clone();                                                    // 0x67c570
    ~CTaskComplexEvasiveCower();
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    CVector m_Pos;       // +0xc (gta-reversed, by use)
    CEntity* m_Entity;     // +0x18 (gta-reversed, by use)
};

class CTaskComplexEvasiveStep : public CTaskComplex { // vtable 0x8ba30c
public:
    CTaskComplexEvasiveStep(CEntity* e, CVector* pos); // 0x6797b0
    ~CTaskComplexEvasiveStep();
    CTask* CreateSubTask(int type); // 0x6798c0
    CTask* Clone();                 // 0x67c020
    int GetTaskType();
    CTask* CreateNextSubTask(CPed* p);  // 0x6799f0
    CTask* CreateFirstSubTask(CPed* p); // 0x679a30
    CTask* ControlSubTask(CPed* p);
    CVector m_MoveDir;       // +0xc (gta-reversed, by use)
    CEntity* m_Entity;     // +0x18 (gta-reversed, by use)
};

class CTaskComplexExtinguishFireOnFoot : public CTaskComplex { // vtable 0x8ba72c
public:
    CTaskComplexExtinguishFireOnFoot(CVector* pos); // 0x680af0
    ~CTaskComplexExtinguishFireOnFoot() {}          // ??_G 0x681e50
    CTask* Clone();                                 // 0x6810a0
    int GetTaskType();
    CTask* CreateNextSubTask(CPed* p);  // 0x680b40
    CTask* CreateFirstSubTask(CPed* p); // 0x681e80
    CTask* ControlSubTask(CPed* p);
    class CFire* FindNearestFire(CEntity* ped); // 0x680c10 the nearest fire within 10 (this unused)
    CVector field_c;                     // +0xc
};

class CTaskComplexExtinguishFires : public CTaskComplex { // vtable 0x8bc128
public:
    ~CTaskComplexExtinguishFires() {}
    CTaskComplexExtinguishFires();
    int GetTaskType();
    CTask* Clone();
    CTask* CreateNextSubTask(CPed*);
    CTask* CreateFirstSubTask(CPed*);
    CTask* ControlSubTask(CPed*);
    class CFire* GetNearestFire(CPed* ped); // 0x6c6530
    class CFire* m_fireToExt; // +0xc the fire being put out (m_fireToExt in gta-reversed)
public:
};

class CTaskComplexFacial : public CTaskComplex { // vtable 0x8bbde8
public:
    CTaskComplexFacial(); // 0x6beee0
    ~CTaskComplexFacial() {}
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*); // 0x6bef60
    CTask* CreateNextSubTask(CPed*);        // 0x6bef90
    CTask* CreateFirstSubTask(CPed*);       // 0x6bf140
    CTask* ControlSubTask(CPed*);
    char field_c; // +0xc
    char field_d; // +0xd
    char field_e; // +0xe
    char pad_f;
    int m_RequestA; // +0x10 a requested facial type (-1: none) (gta-reversed, by use)
    int m_DurationA; // +0x14 its duration (gta-reversed, by use)
    int m_RequestB; // +0x18 (gta-reversed, by use)
    int m_DurationB; // +0x1c (SetRequest's 4th argument) (gta-reversed, by use)
public:
    void SetRequest(int a, int b, int c, int d); // 0x6bf420  (from Events/CEventHandler.cpp)
    void StopAll();                              // 0x6bf440  (from AEPedSpeechAudioEntity.cpp)
};

class CTaskComplexFallAndGetUp : public CTaskComplex { // vtable 0x8bb674
public:
    CTask* Clone(); // 0x6a7de0
    ~CTaskComplexFallAndGetUp() {}
    CTaskComplexFallAndGetUp(int, int, int); // 0x6a3e00
    CTaskComplexFallAndGetUp(int, int); // 0x6a3e40
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    bool MakeAbortable(CPed*, int, CEvent*); // 0x6a3f30
    CTask* CreateNextSubTask(CPed*);        // 0x6a87f0
    CTask* CreateFirstSubTask(CPed*);       // 0x6a3fc0
    void SetDownTime(int a);               // 0x6a3ee0 (gta-reversed, by behaviour)
    int IsFalling();                     // 0x6a3f10 (gta-reversed, by behaviour)
    CTask* CreateSubTask(int type);          // 0x6a4050
    int m_nFallAnimId;                           // +0xc (gta-reversed, by use)
    int m_nFallAnimGroup;                          // +0x10 (gta-reversed, by use)
    int m_nFallDownTime;                          // +0x14 (gta-reversed, by use)
};

class CTaskSimpleFall;
class CTaskComplexFallAndStayDown : public CTaskComplex { // vtable 0x8bb6a4
public:
    CTask* Clone(); // 0x6a7e50
    ~CTaskComplexFallAndStayDown() {}
    CTaskComplexFallAndStayDown(int, int);
    CTaskComplexFallAndStayDown(int); // 0x6a4180
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    CTask* CreateNextSubTask(CPed*);
    bool MakeAbortable(CPed*, int, CEvent*); // 0x6a4220
    CTask* CreateFirstSubTask(CPed*);       // 0x6a42b0
    CTaskSimpleFall* CreateSubTask(int taskType);       // 0x6a4340
    int field_c;                           // +0xc
    int field_10;                          // +0x10
};

class CTaskComplexFallToDeath : public CTaskComplex { // vtable 0x8bb754
public:
    // Android TaskJumpFall.h (0x948de8-0x948df4)
    static float ms_NearEdgeDist;
    static float ms_FallVerticalDistance;
    static const float ms_PedChestHeightOffset;
    static const float ms_PedShinHeightOffset;
    ~CTaskComplexFallToDeath() {}
    CTaskComplexFallToDeath(unsigned char, int*, unsigned char, unsigned char); // 0x6a47e0
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*);
    CTask* CreateNextSubTask(CPed*);
    CTask* CreateFirstSubTask(CPed*);
    CTask* ControlSubTask(CPed*);
    int field_c;  // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
    int m_nAnimId; // +0x18 (-1 none; 0x6a48d0 sets 0x18..0x1b by field_20) (gta-reversed, by use)
    int m_nAnimId1; // +0x1c (-1 none) (gta-reversed, by use)
    unsigned char m_nFallToDeathDir; // +0x20
    unsigned char field_21_b0 : 1; // +0x21
    unsigned char field_21_b1 : 1; // +0x21
    unsigned char field_21_b2 : 1; // +0x21
    unsigned char field_21_b3 : 1; // +0x21
    unsigned char field_21_b4 : 1; // +0x21
    unsigned char : 3;
};

class CTaskComplexSmartFleeEntity : public CTaskComplex { // vtable 0x8ba8c8
public:
    static float ms_fSafeDistance; // 0x9484d0 (name: Android CTaskComplexSmartFleeEntity::ms_fSafeDistance)
    static const int ms_iFleeTime; // 0x8ba7a4 (name: Android CTaskComplexSmartFleeEntity::ms_iFleeTime)
    static float ms_fEntityPosChangeThreshold; // 0x9484d4 (name: Android CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold)
    static const int ms_iEntityPosCheckPeriod; // 0x8ba7a8 (name: Android CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod)
    CTaskComplexSmartFleeEntity(CEntity* e, bool a1, float a2, int a3, int a4, float a5); // 0x6842c0
    ~CTaskComplexSmartFleeEntity();
    CTask* Clone(); // 0x684ec0
    int GetTaskType();
    __declspec(noinline) CTask* CreateNextSubTask(CPed* p); // 0x684510 (noinline: the FleeShooting wrapper 0x684950 is a tail jmp to it)
    CTask* CreateFirstSubTask(CPed* p); // 0x684570
    CTask* ControlSubTask(CPed* p);     // 0x684610
    CTask* CreateSubTask(int type);    // 0x6843c0
    CEntity* m_fleeFrom;                  // +0xc the entity fled from (referenced) (gta-reversed, by use)
    CVector m_pos;                  // +0x10 its position when last checked (gta-reversed, by use)
    int m_time;                      // +0x1c (gta-reversed, by use)
    float m_safeDistance;                    // +0x20 (gta-reversed, by use)
    char m_pedScream;                     // +0x24 (gta-reversed, by use)
    char pad_25[3];
    int m_posCheckPeriod;   // +0x28 timer interval (ms) (gta-reversed, by use)
    float m_posChangeTolerance; // +0x2c (gta-reversed, by use)
    int m_moveState;   // +0x30 7 in the ctor (gta-reversed, by use)
    int field_34;   // +0x34 timer start
    int field_38;   // +0x38 timer interval
    char field_3c;  // +0x3c timer started
    char field_3d;  // +0x3d timer to restart
};

class CTaskComplexFleeAnyMeans : public CTaskComplexSmartFleeEntity { // vtable 0x8ba93c
public:
    static const int ms_iShootRecoverTime; // 0x8ba7b8 (name: Android CTaskComplexFleeAnyMeans::ms_iShootRecoverTime)
    static const int ms_iShootTime; // 0x8ba7b4 (name: Android CTaskComplexFleeAnyMeans::ms_iShootTime)
    ~CTaskComplexFleeAnyMeans(); // 0x684c10 target: ??1CTaskComplexFleeAnyMeans@@UAE@XZ
    CTask* Clone();              // 0x685020
    int GetTaskType();
    CTask* CreateNextSubTask(CPed*);         // 0x6858a0
    CTask* CreateFirstSubTask(CPed*);        // 0x685b20
    CTask* ControlSubTask(CPed*);            // 0x685cb0
    CTaskComplex* CreateSubTask(int type, CPed* ped); // 0x685610 sub-task factory
    unsigned char m_shootWhileFleeing;                 // +0x40 (ctor arg a) (gta-reversed, by use)
    char pad_41[3];
    int m_shootTime;   // +0x44 (gta-reversed, by use)
    int m_shootRecoverTime;   // +0x48 (gta-reversed, by use)
    float m_minDistFromFleeEntityToStealCar; // +0x4c (gta-reversed, by use)
    CVehicle* m_stealVeh; // +0x50 the vehicle to steal (zeroed by the ctor; passed to CTaskComplexStealCar)
public:
    CTaskComplexFleeAnyMeans(CEntity* e, bool a, float b, int c, int d, int g, float h, int i, float j);   // 0x684b40 (the SmartFleeEntity ctor with e, false, b, c, i, j)
};
typedef char CTaskComplexFleeAnyMeans_size_check[sizeof(CTaskComplexFleeAnyMeans) == 0x54 || sizeof(void*) != 4 ? 1 : -1]; // Clone (0x685020) allocates 0x54

class CTaskComplexFleeEntity : public CTaskComplex { // vtable 0x8ba844
public:
    static const int ms_iEntityPosCheckPeriod; // 0x8ba794 (name: Android CTaskComplexFleeEntity::ms_iEntityPosCheckPeriod)
    static const int ms_iFleeTime; // 0x8ba790 (name: Android CTaskComplexFleeEntity::ms_iFleeTime)
    static float ms_fSafeDistance; // 0x9484c8 (android CTaskComplexFleeEntity::ms_fSafeDistance; defined in Events/EventHandler.cpp)
    CTask* ControlSubTask(CPed* p);     // 0x6837b0
    CTask* CreateFirstSubTask(CPed* p); // 0x6836a0
    CTask* CreateSubTask(int taskType);  // 0x6835f0 sub-task factory
    CTask* Clone();                    // 0x684d70
    ~CTaskComplexFleeEntity();
    int GetTaskType();
    CTask* CreateNextSubTask(CPed*);
    CEntity* m_entity;       // +0xc entity (gta-reversed m_entity)
    float field_10[3];      // +0x10 position (m_pos)
    int m_time;           // +0x1c m_time (gta-reversed, by use)
    unsigned int timer_start;  // +0x20 timer start (gta-reversed CTaskTimer; read unsigned: gTimeMs compares)
    int timer_interval;           // +0x24 timer interval
    unsigned char timer_running; // +0x28 timer running
    unsigned char timer_reset; // +0x29 timer reset (the ctor clears both with one 16-bit store, 0x683500)
    float m_safeDistance;         // +0x2c m_safeDistance (gta-reversed, by use)
    bool m_pedScream;          // +0x30 m_pedScream (gta-reversed, by use)
    int m_posCheckPeriod;           // +0x34 m_posCheckPeriod (gta-reversed, by use)
    float m_posChangeTolerance;         // +0x38 m_posChangeTolerance (gta-reversed, by use)
public:
    CTaskComplexFleeEntity(CEntity* e, bool a, float b, int c, int d, float f); // 0x683500
};

class CTaskComplexFleePoint : public CTaskComplex { // vtable 0x8ba804
public:
    static const int ms_iFleeTime; // 0x8ba77c (name: Android CTaskComplexFleePoint::ms_iFleeTime)
    ~CTaskComplexFleePoint();
    CTask* Clone(); // 0x684d00
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);                // 0x682fd0
    CTask* CreateNextSubTask(CPed*);                             // 0x6851f0
    CTask* CreateFirstSubTask(CPed*);                            // 0x685110
    CTask* ControlSubTask(CPed*);                                // 0x683220
    CTask* CreateSubTask(int taskType);                            // 0x683010 sub-task factory
    void SetFleeFromPosition(const float* v, float t, unsigned char b); // 0x683380 set flee-from position
    void ComputeTargetPoint(CEntity* arg);                                // 0x683400 pick flee-to position (gta-reversed, by behaviour)
    CVector flee_from_pos;                                            // +0xc m_fleeFromPos (gta-reversed) (x, y, z: +0xc, +0x10, +0x14)
    float flee_to_pos[3];                                          // +0x18 m_fleeToPos
    int duration_ms;                                               // +0x24 m_durationMs
    unsigned timer_start;                                          // +0x28 timer start (CTaskTimer); read unsigned by the code (gTimeMs)
    int timer_interval;                                               // +0x2c timer interval
    union {
        unsigned short timer_running; // +0x30 timer running (the ctor zeroes it as a short, +0x30..+0x31)
        struct {
            unsigned char field_30_lo; // +0x30 started
            unsigned char field_31;    // +0x31 cleared by ControlSubTask when set
        };
    };
    float safe_distance;                                             // +0x34 m_safeDist
    unsigned char scream;                                     // +0x38 m_bScream
    unsigned char new_flee_pos_set;                                     // +0x39 m_newFleePosWasSet
public:
    CTaskComplexFleePoint(CVector* pos, bool a, float r, int b);   // 0x682f40
};

typedef char CTaskComplexFleeEntity_size_check[sizeof(CTaskComplexFleeEntity) == 0x3c || sizeof(void*) != 4 ? 1 : -1];
typedef char CTaskComplexFleePoint_size_check[sizeof(CTaskComplexFleePoint) == 0x3c || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexFleeShooting : public CTaskComplexSmartFleeEntity { // vtable 0x8ba90c
public:
    CTaskComplexFleeShooting(CEntity* e, bool a, float b, int c, int d, int g, int i, float j); // 0x6847a0 (the SmartFleeEntity ctor with e, a, b, c, i, j; then +0x40 = d, +0x44 = g)
    ~CTaskComplexFleeShooting();                   // 0x684870
    CTask* Clone();                                // 0x684f90
    bool MakeAbortable(CPed* ped, int a, CEvent* b); // 0x6848f0
    int GetTaskType();
    CTask* CreateNextSubTask(CPed*);  // 0x684950
    CTask* CreateFirstSubTask(CPed*); // 0x684960
    CTask* ControlSubTask(CPed*);     // 0x684980
    int shoot_time;                    // +0x40 gta-reversed: m_shootTime (paired by offset; the ctor 0x6847a0 stores its argument)
    int shoot_recover_time;                    // +0x44 gta-reversed: m_shootRecoverTime (ditto)
    // +0x48..+0x51 is gta-reversed's CTaskTimer m_gunTimer (paired by offset):
    unsigned start_time; // +0x48 m_nStartTime
    int field_4c;      // +0x4c m_nInterval
    char field_50;     // +0x50 m_bStarted
    char stopped;     // +0x51 m_bStopped
};
typedef char CTaskComplexFleeShooting_size_check[sizeof(CTaskComplexFleeShooting) == 0x54 || sizeof(void*) != 4 ? 1 : -1]; // Clone (0x684f90) allocates 0x54

class CTaskComplexFollowLeaderAnyMeans : public CTaskComplex { // vtable 0x8bbfa0
public:
    CTask* ControlSubTask(CPed* p);                                                                        // 0x6c5c20
    CTask* CreateFirstSubTask(CPed* p);                                                                    // 0x6c5ba0
    CTask* CreateNextSubTask(CPed* p);                                                                     // 0x6c59d0
    CTaskComplexFollowLeaderAnyMeans(class CPedGroup* group, CPed* leader, const CVector& offset); // 0x6c31c0
    CTask* CreateSubTask(int type, CPed* ped);                                                            // 0x6c50b0
    CTask* Clone();                                                                                       // 0x6c3fc0
    ~CTaskComplexFollowLeaderAnyMeans();
    int GetTaskType();
    class CPedGroup* m_group; // +0xc (gta-reversed, by use)
    CPed* m_ped;           // +0x10 the leader (a ped) (gta-reversed, by use)
    CVector m_pos;         // +0x14 offset from the leader (gta-reversed, by use)
    char pad_20[4];        // +0x20: retail Clone allocates 0x24; no field access known
};

class CTaskComplexFollowLeaderInFormation : public CTaskComplex { // vtable 0x8bbf70
public:
    CTask* ControlSubTask(CPed* p);                                                                                       // 0x6c55a0
    CTask* CreateFirstSubTask(CPed* p);                                                                                   // 0x6c5440
    CTask* CreateNextSubTask(CPed* p);                                                                                    // 0x6c5250
    CTaskComplexFollowLeaderInFormation(class CPedGroup* group, CPed* leader, const CVector& offset, float dist); // 0x6c30d0
    CTaskComplexFollowLeaderInFormation(class CPedGroup* group, CPed* leader, int slot, int b, float dist);       // 0x6c43b0 offset of a gang follower slot (0x62f9b0)
    CTask* Clone();                                                                                                      // 0x6c3f10
    ~CTaskComplexFollowLeaderInFormation();
    int GetTaskType();
    CTask* CreateSubTask(int type, CPed* ped); // 0x6c4cb0
    class CPedGroup* m_Group;                  // +0xc (gta-reversed, by use)
    CPed* m_Leader;                            // +0x10 the leader (a ped) (gta-reversed, by use)
    CVector m_Offset;                          // +0x14 offset from the leader (gta-reversed, by use)
    int m_MoveState;                              // +0x20 4 in the ctor (gta-reversed, by use)
    float m_MaxDist;                            // +0x24 distance (gta-reversed, by use)
};
typedef char CTaskComplexFollowLeaderInFormation_size_check[sizeof(CTaskComplexFollowLeaderInFormation) == 0x28 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexFollowNodeRoute : public CTaskComplex { // vtable 0x8bb28c
public:
    CTaskComplexFollowNodeRoute(int moveState, CVector* target, float r1, float r2, float r3, unsigned char a, int time, unsigned char b); // 0x698990
    ~CTaskComplexFollowNodeRoute();
    int GetTaskType();
    CTask* Clone();                                                                         // 0x69bb60
    void StopTimer(CEvent* p);                                                                // 0x692d80
    bool MakeAbortable(CPed* a, int b, CEvent* c);                                            // 0x692db0
    CTask* CreateNextSubTask(CPed* p);                                                       // 0x69c190
    CTask* CreateFirstSubTask(CPed* p);                                                      // 0x69c030
    CTask* ControlSubTask(CPed* p);                                                          // 0x69c340
    CTask* CreateSubTask(int type, CPed* ped);                                              // 0x692f20
    bool CanGoStraightThere(CPed* ped, CVector* a, CVector* b, float maxDist);                     // 0x698ed0 a walkable step (gta-reversed, by behaviour)
    CTask* AdvanceRouteAndAbortSecondaryTask(CPed* ped);                                                             // 0x69daf0 (CreateNextSubTask of this, then the ped's task manager at +0x47c+4)
    void ComputePathNodes(CPed* ped);                                                            // 0x698f80 computes the route (gta-reversed, by behaviour)
    void ComputeRoute();                                                                     // 0x693240
    float CalcBlendRatio(CPed* ped, bool toNext);                                              // 0x698d20 the move ratio near a turn point (gta-reversed, by behaviour)
    int CalcGoToTaskType(CPed* ped, int type);                                                   // 0x698b60 the subtask type for the current point (turn slow-down) (gta-reversed, by behaviour)
    CVector GetLastWaypoint(CPed* ped);                                                         // 0x693180 the previous point (the ped at the start) (gta-reversed, by behaviour)
    CVector GetNextWaypoint(CPed* ped);                                                         // 0x6931e0 the next point (else the previous) (gta-reversed, by behaviour)
    void SetTarget(CPed* ped, CVector* target, float r1, float r2, float r3, bool force); // 0x69bf60 a new target: recompute the route
    CVector m_TargetPt;                      // +0xc target (gta-reversed name; the target of the ctor and SetTarget)
    int m_MoveState;                         // +0x18 move state (gta-reversed name)
    float m_TargetTolerance;                 // +0x1c (r1 of the ctor and SetTarget; gta-reversed name)
    float m_SlowDownDist;                    // +0x20 (r2 of the ctor and SetTarget; gta-reversed name)
    float m_FollowNodeThresholdHeightChange; // +0x24 (r3 of the ctor and SetTarget; gta-reversed name)
    CNodeAddress m_StartNode; // +0x28 set by CTaskInteriorGoToInfo::CreateFirstSubTask (0x6a1cfa) from the interior's +0x3f0 (gta-reversed, by use)
    struct CNodeRoute* m_NodeRoute;  // +0x2c the pooled node route (gta-reversed, by use)
    struct CPointRoute* m_PtRoute; // +0x30 the pooled point route (gta-reversed, by use)
    unsigned short m_CurrNodeArea; // +0x34 current node, area id (0xffff: none); gta-reversed m_CurrNode.m_wAreaId
    unsigned short m_CurrNodeId;   // +0x36 current node id; gta-reversed m_CurrNode.m_wNodeId
    int m_CurrPtIdx;               // +0x38 current point index (gta-reversed name)
    int m_TimeToFinishMs;          // +0x3c time to finish (the ctor's time; gta-reversed name)
    unsigned timerStart;  // +0x40
    unsigned timerLength; // +0x44
    bool timerSet;        // +0x48
    bool timerReset;      // +0x49 restart from now on the next check
    char pad_4a[2];       // +0x4a
    unsigned int field_4c; // +0x4c flags (bit 0x2, 0x4, 0x8, 0x10, 0x20, 0x40 used by the node route; names not proved)
    float m_SpeedDecreaseDist;        // +0x50 (set to 0.0 or 5.0 / 4.0 with field_54, in the blending code) (gta-reversed, by use)
    float m_SpeedIncreaseDist;        // +0x54 (gta-reversed, by use)
    float m_SpeedDecreaseAmt;        // +0x58 (the slow-down distance: 0x698d20 picks it or field_5c) (gta-reversed, by use)
    float m_SpeedIncreaseAmt;        // +0x5c (a copy of field_58 in 0x698b60; the other choice for the slow-down in 0x698d20) (gta-reversed, by use)
};

class CPatrolRoute;
class CTaskComplexFollowPatrolRoute : public CTaskComplex { // vtable 0x8bb2fc
public:
    CTaskComplexFollowPatrolRoute(int moveState, CPatrolRoute* route, int mode, float radius, float radius2); // 0x69fb80
    ~CTaskComplexFollowPatrolRoute();                                                                         // 0x69aaf0
    int GetTaskType();
    CTask* Clone();                                                          // 0x69fe30
    bool MakeAbortable(CPed* a, int b, CEvent* c);                             // 0x695320
    CTask* CreateNextSubTask(CPed* ped);                                      // 0x69aeb0
    CTask* CreateFirstSubTask(CPed* ped);                                     // 0x69afe0
    CTask* ControlSubTask(CPed* ped);                                         // 0x695390
    int NextTaskType();                                                      // 0x69ab70 after the current point (the end per mode)
    CTask* CreateSubTask(int type);                                          // 0x69ac30
    void SetRoute(CPatrolRoute* r, float radius, float radius2, bool force); // 0x69da80
    short mode;                                                              // +0xc after the last point: 0 stop, 1 back once, 2 back and forth, 3 round
    short loops;                                                             // +0xe
    short moveState;                                                         // +0x10
    short index;                                                             // +0x12 the current point
    float radius;                                                            // +0x14
    float radius2;                                                           // +0x18
    CPatrolRoute* route;                                                     // +0x1c owned (pool 0xc018cc)
    unsigned flags;                                                          // +0x20 1: new route, 2: the subtask accepted an abort
    CVector abort_pos;                                                        // +0x24 the ped's position at the last abort request
};

class CTaskComplexFollowPedFootsteps : public CTaskComplex { // vtable 0x8bc000
public:
    ~CTaskComplexFollowPedFootsteps();
    CTaskComplexFollowPedFootsteps(CPed*); // 0x6c3560
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*);             // 0x6c3620
    CTask* CreateNextSubTask(CPed*);                    // 0x6c3630
    CTask* CreateFirstSubTask(CPed*);                   // 0x6c3760
    CTask* ControlSubTask(CPed*);                       // 0x6c3810
    virtual CTask* CreateSubTask(int type, CPed* ped); // 0x6c47b0 slot 11
    CPed* m_TargetPed;                                     // +0xc the ped followed (referenced) (gta-reversed, by use)
    int m_SubTaskCreateCheckTimer;                                      // +0x10 time (gta-reversed, by use)
    int m_LineOfSightCheckTimer;                                      // +0x14 time of the last line-of-sight check (gta-reversed, by use)
    struct CPointRoute* m_PointRoute;                      // +0x18 the footsteps route (route pool 0x4680e0; gta-reversed m_PointRoute)
    short m_MoveState;                                    // +0x1c move state (4 or 6) (gta-reversed, by use)
    unsigned short m_HasLineOfSight : 1; // +0x1e word read and written at 0x6c38e2
    unsigned short : 15;
};

class CTaskComplexFollowPointRoute : public CTaskComplex { // vtable 0x8bb254
public:
    CTaskComplexFollowPointRoute(int moveState, const void* points, int mode, float radius,
                                 float slowRadius, bool a, bool b, bool c); // 0x69bc90
    CTask* ControlSubTask(CPed* p);                                          // 0x6987b0
    CTask* CreateFirstSubTask(CPed* p);                                      // 0x6980e0
    CTask* CreateNextSubTask(CPed* p);                                       // 0x69be20
    bool MakeAbortable(CPed* a, int b, CEvent* c);                            // 0x692780
    CTask* Clone();                                                         // 0x69ebd0
    ~CTaskComplexFollowPointRoute();
    void SetRoute(struct CPointRoute* src, float radius, float slowRadius, bool force); // 0x697e70 copies the route unless unchanged
    int GetTaskType();
    int mode, laps, moveState;
    float radius, slowRadius;
    struct CPointRoute* m_route; // +0x20 (gta-reversed, by use)
    int field_24;
    unsigned field_28;
    float field_2c[4];

    int NextTaskType();
    CTask* CreateRouteTask(int type, class CPed* ped);
    CVector* PreviousRoutePoint(CVector* out, class CPed* ped);
    CVector* NextRoutePoint(CVector* out, class CPed* ped);
    int UpdateTurnSpeed(class CPed* ped, int type);
    float RouteSpeed(class CPed* ped, bool atTarget);
};

class CTaskComplexGangFollower : public CTaskComplex { // vtable 0x8baa9c
public:
    CTaskComplexGangFollower(class CPedGroup* g, CPed* leader, unsigned char i, CVector offset, float r); // 0x6871a0
    ~CTaskComplexGangFollower();                                                                                 // 0x6872a0
    CTask* Clone();                                                                                              // 0x687390
    int GetTaskType();
    void CalculateOffsetPosition(CVector& out);                       // 0x687420 the follow offset (world space)
    void SetFollowLeader(char followLeader);     // 0x687570 sets bit2 of +0x3d (android m_followLeader)
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x687320
    CTask* CreateNextSubTask(CPed* p);            // 0x68f230
    CTask* CreateFirstSubTask(CPed* p);           // 0x68f5e0
    CTask* ControlSubTask(CPed* p);               // 0x68b4e0
    class CPedGroup* field_c;                    // +0xc
    CPed* field_10;                              // +0x10 the leader (referenced)
    CVector leader_pos;                            // +0x14 the leader's position
    CVector field_20;                            // +0x20 offset
    CVector offset_copy;                            // +0x2c offset (copy)
    float field_38;                              // +0x38
    unsigned char group_index;                      // +0x3c index in the group
    unsigned char bit0 : 1;                      // +0x3d
    unsigned char bit1 : 1;
    unsigned char bit2 : 1;
    unsigned char bit3 : 1; // the leader is the player
    unsigned char bit4 : 1;
    unsigned char : 3;
    char pad_3e[2];
    CTaskTimer m_exhaleTimer;                    // +0x40 Android TaskGangs.cpp
    static int ms_nUseClimbing;                  // 0x9484d8 (android CTaskComplexGangFollower::ms_nUseClimbing; defined in Events/EventHandler.cpp)
};
typedef char CTaskComplexGangFollower_size_check[sizeof(CTaskComplexGangFollower) == 0x4c || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexGangJoinRespond : public CTaskComplex { // vtable 0x8baccc
public:
    CTask* ControlSubTask(CPed* p);     // 0x68a220
    CTask* CreateFirstSubTask(CPed* p); // 0x68a190
    CTask* CreateNextSubTask(CPed* p);  // 0x68a060
    CTask* Clone();                    // 0x68ac90
    ~CTaskComplexGangJoinRespond();
    CTaskComplexGangJoinRespond(char);
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    char m_JoinResponse; // +0xc (gta-reversed, by use)
    char m_AreAnimsReferenced; // +0xd (gta-reversed, by use)
    char pad_e[2];
    int m_NumOfAttempts; // +0x10 sub-task counter (CreateFirstSubTask zeroes it) (gta-reversed, by use)
public:
};
typedef char CTaskComplexGangJoinRespond_size_check[sizeof(CTaskComplexGangJoinRespond) == 0x14 || sizeof(void*) != 4 ? 1 : -1]; // Clone 0x68ac90

class CTaskComplexGangLeader : public CTaskComplex { // vtable 0x8baa58
public:
    CTaskComplexGangLeader(class CPedGroup* g); // 0x6864f0
    ~CTaskComplexGangLeader();
    CTask* Clone(); // 0x68a910
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x6865c0
    CTask* CreateNextSubTask(CPed* p);            // 0x686610
    CTask* CreateFirstSubTask(CPed* p);           // 0x686850
    CTask* ControlSubTask(CPed* p);               // 0x68add0
    virtual void ScanForStuff(CPed* ped);        // 0x686860
    class CPedGroup* m_Gang;                    // +0xc (gta-reversed, by use)
    CTaskTimer timer;    // +0x10
    CTaskTimer timer_1c; // +0x1c
    CTaskTimer timer_28; // +0x28
    char m_AnimsReferenced; // +0x34 (gta-reversed, by use)
public:
    static void DoGangAttackSpeech(CPed* param_1, CPed* param_2); // 0x687090
};
typedef char CTaskComplexGangLeader_size_check[sizeof(CTaskComplexGangLeader) == 0x38 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexGetOnBoatSeat : public CTaskComplex { // vtable 0x8ba104
public:
    CTaskComplexGetOnBoatSeat(CVehicle* veh); // 0x66e3c0 (0x10)
    CTask* CreateFirstSubTask(CPed* p);           // 0x66e4d0
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x66e490
    CTask* Clone();                              // 0x66f920
    ~CTaskComplexGetOnBoatSeat();
    int GetTaskType();
    CTask* CreateNextSubTask(CPed* p);
    CTask* ControlSubTask(CPed* p);
    CVehicle* field_c;    // +0xc
};

class CTaskComplexGetUpAndStandStill : public CTaskComplex { // vtable 0x8bb614
public:
    CTask* Clone(); // 0x6a7d10
    ~CTaskComplexGetUpAndStandStill() {}
    CTaskComplexGetUpAndStandStill(); // 0x6a37a0
    CTask* CreateSubTask(int type);   // 0x6a37e0 (name: Android CTaskComplexGetUpAndStandStill::CreateSubTask: get-up, stand-still, finished)
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    CTask* CreateNextSubTask(CPed*);
    CTask* CreateFirstSubTask(CPed*);

public:
};

class CTaskComplexGoPickUpEntity : public CTaskComplex { // vtable 0x8bbeb8
public:
    CTaskComplexGoPickUpEntity(CEntity* entity, int a); // 0x6bfc30 (0x34 bytes, new in 0x5626e0)
    ~CTaskComplexGoPickUpEntity();                      // 0x6bfcd0
    CTask* Clone();                                     // 0x6c0fc0
    int GetTaskType();
    CTask* CreateNextSubTask(CPed* p);  // 0x6bfd60
    CTask* CreateFirstSubTask(CPed* p); // 0x6c1c20
    CTask* ControlSubTask(CPed* p);     // 0x6bfff0
    CEntity* m_EntityToPickUp;                  // +0xc registered reference (gta-reversed, by use)
    CVector m_HoldPosition;                  // +0x10 (-999, 0, 0) (gta-reversed, by use)
    CVector m_PickUpPosition;                  // +0x1c (-999, 0, 0) (gta-reversed, by use)
    int m_SubTaskStartTimeMs;                      // +0x28 (gta-reversed, by use)
    int m_AnimGroupId;                      // +0x2c ctor argument (0x51 from 0x5626e0) (gta-reversed, by use)
    char m_IsAnimBlockReferenced;                     // +0x30 (gta-reversed, by use)
};
typedef char CTaskComplexGoPickUpEntity_size_check[sizeof(CTaskComplexGoPickUpEntity) == 0x34 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexGoToAttractor : public CTaskComplex { // vtable 0x8bb0f4
public:
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    CTaskComplexGoToAttractor(CPedAttractor* attractor, CVector* pos, float heading, float r, int a, int moveState); // 0x694ef0
    ~CTaskComplexGoToAttractor() {}                                                                         // 0x69a410 (deleting)
    CTask* Clone();                                                                                         // 0x696c10
    bool MakeAbortable(CPed* a, int b, CEvent* c);                                                            // 0x694f60
    CTask* CreateNextSubTask(CPed* p);                                                                       // 0x694f70
    CTask* CreateFirstSubTask(CPed* p);                                                                      // 0x69a440
    class CPedAttractor* m_Attractor;                                                                           // +0xc the attractor (slot 0: its type) (gta-reversed, by use)
    CVector m_AttractPos;                                                                                       // +0x10 (gta-reversed, by use)
    float m_AttractHeading;                                                                                         // +0x1c heading (gta-reversed, by use)
    float m_AttractTime;                                                                                         // +0x20 (gta-reversed, by use)
    int m_Slot;                                                                                           // +0x24 (gta-reversed, by use)
    int m_MoveState;                                                                                           // +0x28 move state (gta-reversed, by use)
};

class CTaskComplexGoToBoatSteeringWheel : public CTaskComplex { // vtable 0x8ba0d4
public:
    CTaskComplexGoToBoatSteeringWheel(CVehicle* veh); // 0x66e250 (0x24)
    CTask* ControlSubTask(CPed* p);                       // 0x674b00
    CTask* CreateFirstSubTask(CPed* p);                   // 0x674a70
    CTask* Clone();                                      // 0x66f890
    ~CTaskComplexGoToBoatSteeringWheel();
    int GetTaskType();
    CTask* CreateNextSubTask(CPed*);
    void GetWheelPosition();                   // 0x66e320 +0xc: the steering wheel's world position
    CTask* CreateSubTask_672fb0(int type); // 0x672fb0
    CVector m_TargetPos;                      // +0xc (gta-reversed, by use)
    CVehicle* m_Vehicle;                   // +0x18 (gta-reversed, by use)
    char m_bAchievedPoint;                        // +0x1c (gta-reversed, by use)
    char pad_1d[3];
    int m_FirstSubTaskStartTime; // +0x20 (gta-reversed, by use)
};

class CTaskComplexGoToCarDoorAndStandStill : public CTaskComplex { // vtable 0x8b9c9c
public:
    CTaskComplexGoToCarDoorAndStandStill(CVehicle*, int, unsigned char, int, float, float, float, int); // 0x66a6a0
    ~CTaskComplexGoToCarDoorAndStandStill();                                                      // 0x66fb60 (deleting: 0x6735b0)
    int GetTaskType();
    CTask* Clone();                            // 0x66ea60
    bool MakeAbortable(CPed*, int, CEvent*);     // 0x66a750
    CTask* CreateNextSubTask(CPed*);            // 0x673630
    CTask* CreateFirstSubTask(CPed*);           // 0x673850
    CTask* ControlSubTask(CPed*);               // 0x66fdf0
    bool IsNearVehicle(CPed* ped);             // 0x66a7c0 within +0x20 of the vehicle (3D)
    void ComputeRouteToDoor(CPed* ped);        // 0x66a860 the +0x4c route round the vehicle to the door
    CTask* CreateSubTask(int type, CPed* ped); // 0x66fbd0
    CVehicle* m_Vehicle;                         // +0xc the vehicle (referenced) (m_Vehicle in gta-reversed)
    int m_MoveState;                              // +0x10 (gta-reversed, by use)
    unsigned char m_bIsDriver;                   // +0x14 (gta-reversed, by use)
    char pad_15[0x3];
    float m_TargetRadius; // +0x18 (gta-reversed, by use)
    float m_SlowDownDist; // +0x1c (gta-reversed, by use)
    float m_MaxSeekDist; // +0x20 (gta-reversed, by use)
    int m_MaxSeekTime;   // +0x24 (gta-reversed, by use)
    int timer_start;     // +0x28 timer start (gta-reversed CTaskTimer m_SeekTimer, m_nStartTime; set to gTimeMs)
    int timer_interval;     // +0x2c timer interval (CTaskTimer m_nInterval; set to field_24)
    char timer_on;    // +0x30 timer on (set to 1 with the door position); CTaskTimer m_bStarted/m_bStopped, zeroed with +0x31 by one short store in the ctor
    char field_31;    // +0x31
    char pad_32[0x2]; // +0x32
    int m_TargetDoor;     // +0x34 a door position was computed (ctor 0x66a6a0 zeroes it; EnterCar::ControlSubTask reads it) (gta-reversed, by use)
    CVector m_TargetPt; // +0x38 the door position (ctor stores the float on the stack three times) (gta-reversed, by use)
    int m_TargetSeat;     // +0x44 (gta-reversed, by use)
    char field_48;                // +0x48 set: pause / standing tasks keep it (zeroed with +0x49 by one short store in the ctor)
    char arrived;                // +0x49 arrived
    char pad_4a[0x2];             // +0x4a
    struct CPointRoute* m_RouteToDoor; // +0x4c route round the vehicle to the door (gta-reversed m_RouteToDoor; ComputeRouteToDoor allocates it)
};
typedef char CTaskComplexGoToCarDoorAndStandStill_size_check[sizeof(CTaskComplexGoToCarDoorAndStandStill) == 0x50 || sizeof(void*) != 4 ? 1 : -1]; // Clone 0x66ea60

class CTaskComplexGoToPointAiming : public CTaskComplex { // vtable 0x8baf9c
public:
    CTaskComplexGoToPointAiming(int moveState, CVector* target, CEntity* aimAt, CVector aimPos, float radius,
                                float radius2); // 0x691f50
    CTask* ControlSubTask(CPed* p);              // 0x6921d0
    CTask* CreateFirstSubTask(CPed* p);          // 0x697a10
    CTask* Clone();                             // 0x696830
    ~CTaskComplexGoToPointAiming() { // 0x692060
        if (m_aimAtEntity) {
            m_aimAtEntity->CleanUpOldReference(&m_aimAtEntity);
            return;
        }
    }
    int GetTaskType();
    CTask* CreateNextSubTask(CPed*);
    bool AbortAimingSubTask(CPed* ped, int priority, CEvent* ev);       // 0x691ea0 (unreferenced; next to this class)
    CTask* CreateSubTask(int type);                            // 0x6920c0
    void SetTarget(CVector* p, float r, float r2, bool force); // 0x690be0
    int m_moveState;                                               // +0xc move state (gta-reversed, by use)
    CEntity* m_aimAtEntity;                                         // +0x10 aimed at (gta-reversed, by use)
    CVector m_aimPos;                                          // +0x14 aim position (gta-reversed, by use)
    CVector m_movePos;                                          // +0x20 target (gta-reversed, by use)
    float m_moveTargetRadius;                                            // +0x2c radius (gta-reversed, by use)
    float m_slowDownDistance;                                            // +0x30 (gta-reversed, by use)
    unsigned char m_newTargetSet;                                    // +0x34 flag 1: new target (gta-reversed, by use)
};

class CTaskComplexGoToPointAndStandStill : public CTaskComplex { // vtable 0x8baf3c
public:
    CTaskComplexGoToPointAndStandStill(int, CVector*, float, float, unsigned char, unsigned char); // 0x691820
    ~CTaskComplexGoToPointAndStandStill() {}
    static const float ms_fTargetRadius; // 0x8badfc Android TaskGoTo.h
    static const float ms_fSlowDownDistance; // 0x8bae00
    void SetTarget(CVector* p, float r, float r2, char force);                     // 0x46fdd0 (flag 4 of +0x24 unless unchanged)
    void SetTrackingEntity(bool b);                                                // 0x46fe50 (name from the Android source: TaskGoTo.h, m_bTrackingEntity = b)
    void SelectMoveState(class CTaskSimpleGoToPoint* t, CPed* ped, float r, float r2); // 0x691970 the go-to's move state by distance (gta-reversed, by behaviour)
    CTask* CreateSubTask(int type, CPed* ped);                                     // 0x691a00
    int GetTaskType();
    CTask* Clone();
    CTask* CreateNextSubTask(CPed*);
    CTask* CreateFirstSubTask(CPed*);
    CTask* ControlSubTask(CPed*);
    int m_moveState;                   // +0xc (gta-reversed, by use)
    CVector m_vecTargetPoint;              // +0x10 target (ctor 0x691820 copies the point here) (gta-reversed, by use)
    float m_fRadius;                // +0x1c (gta-reversed, by use)
    float m_fMoveStateRadius;                // +0x20 (gta-reversed, by use)
    unsigned char m_bMustOverShootTarget : 1; // +0x24 (gta-reversed, by use)
    unsigned char m_bStopExactly : 1; // +0x24 (gta-reversed, by use)
    unsigned char m_bNewTarget : 1; // +0x24 (gta-reversed, by use)
    unsigned char m_bTrackingEntity : 1; // +0x24 set by CTaskComplexSeekEntity::CreateSubTask from its bit3 (gta-reversed, by use)
    unsigned char field_24_10 : 1;     // +0x24 bit 4 (0x10): read by CTaskComplexSeekEntity::ControlSubTask (0x474f90); meaning not proved
    unsigned char : 3;
};

class CTaskComplexGoToPointAndStandStillTimed : public CTaskComplexGoToPointAndStandStill { // vtable 0x8baf6c
public:
    CTaskComplexGoToPointAndStandStillTimed(int moveState, CVector* pos, float r, float r2, int time) // 0x691db0
        : CTaskComplexGoToPointAndStandStill(moveState, pos, r, r2, 0, 0), m_nTime(time) {} // the constructor at 691db0
    ~CTaskComplexGoToPointAndStandStillTimed() {}
    CTask* Clone();                              // 0x6969e0
    void StopTimer(CEvent* ev);                    // 0x691e70
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x691e10
    CTask* CreateFirstSubTask(CPed* ped);         // 0x697900
    CTask* ControlSubTask(CPed* ped);             // 0x697920
    int m_nTime;                                // +0x28 time (<0: none) (gta-reversed, by use)
    CTaskTimer timer; // +0x2c
};

class CTaskComplexGoToPointAndStandStillAndAchieveHeading : public CTaskComplex { // vtable 0x8baffc
public:
    CTaskComplexGoToPointAndStandStillAndAchieveHeading(int moveState, CVector* target, float heading, float radius,
                                                        float a, float b); // 0x692560
    ~CTaskComplexGoToPointAndStandStillAndAchieveHeading() {}
    int GetTaskType();
    CTask* Clone();                                                                        // 0x696a80
    CTask* CreateNextSubTask(CPed* ped);                                                    // 0x697c80
    CTask* CreateFirstSubTask(CPed* ped);                                                   // 0x697d80
    CTask* ControlSubTask(CPed* ped);                                                       // 0x692740
    CTask* CreateSubTask(int type);                                                        // 0x6925d0
    void SetTarget(CVector* p, float radius, float heading, float a, float b, bool force); // 0x690c70
    int m_MoveState;                                                                           // +0xc move state (gta-reversed, by use)
    CVector m_TargetPos;                                                                      // +0x10 target (gta-reversed, by use)
    float m_Radius;                                                                        // +0x1c radius (gta-reversed, by use)
    float m_Angle;                                                                        // +0x20 heading (CTaskSimpleAchieveHeading's three floats) (gta-reversed, by use)
    float m_ChangeRateMult;                                                                        // +0x24 (gta-reversed, by use)
    float m_MaxHeading;                                                                        // +0x28 (gta-reversed, by use)
    unsigned char m_HasNewTarget;                                                                // +0x2c flag 1: new target (gta-reversed, by use)
};

class CTaskComplexGoToPointAnyMeans : public CTaskComplex { // vtable 0x8bb124
public:
    ~CTaskComplexGoToPointAnyMeans();
    CTaskComplexGoToPointAnyMeans(int moveState, CVector* target, CVehicle* vehicle, float radius, int model); // 0x695030
    CTaskComplexGoToPointAnyMeans(int moveState, CVector* target, float radius, int model);                    // 0x694fd0
    int GetTaskType();
    CTask* Clone();
    CTask* CreateNextSubTask(CPed*);  // 0x69d3f0
    CTask* CreateFirstSubTask(CPed*); // 0x69d650
    CTask* ControlSubTask(CPed*);     // 0x69d800
    CTask* CreateSubTask(int type, CPed* ped); // 0x69a6a0 the sub-task for a task type (the original's three callers inline it)
    CVector m_Target;                // +0xc target
    int m_MoveState;                    // +0x18 move state (gta-reversed, by use)
    float m_Radius;                  // +0x1c radius (gta-reversed, by use)
    CVehicle* m_Vehicle;              // +0x20 the vehicle (referenced)
    int m_ModelId;                    // +0x24 a car model to create (-1: none) (gta-reversed, by use)
    CTaskTimer timer; // +0x28, including the two trailing padding bytes
};
typedef char GoToPointAnyMeans_size_check[sizeof(CTaskComplexGoToPointAnyMeans) == 0x34 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexGoToPointShooting : public CTaskComplexGoToPointAiming { // vtable 0x8bafcc
public:
    CTaskComplexGoToPointShooting(int moveState, CVector* target, CEntity* aimAt, CVector aimPos, float radius,
                                  float radius2) // 0x6924a0
        : CTaskComplexGoToPointAiming(moveState, target, aimAt, aimPos, radius, radius2) {}
    ~CTaskComplexGoToPointShooting() {}                                                     // 0x692500
    CTask* Clone();                                                                         // 0x6968c0
    int GetTaskType();
};

class CTaskComplexGotoDoorAndOpen : public CTaskComplex { // vtable 0x8bb184
public:
    CTaskComplexGotoDoorAndOpen(CEntity* door);          // 0x6953b0
    CTaskComplexGotoDoorAndOpen(CVector* a, CVector* b); // 0x695430
    ~CTaskComplexGotoDoorAndOpen();                      // 0x695490
    int GetTaskType();
    CTask* Clone();                              // 0x695540
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x695510
    CTask* CreateNextSubTask(CPed* ped);          // 0x695a00
    CTask* CreateFirstSubTask(CPed* ped);         // 0x695630
    CTask* ControlSubTask(CPed* ped);             // 0x695b20
    CEntity* field_c;                            // +0xc the door (referenced)
    CVector m_Start;                            // +0x10 in front of the door (gta-reversed, by use)
    CVector m_End;                            // +0x1c through it (gta-reversed, by use)
    unsigned timerStart;                         // +0x28
    unsigned timerLength;                        // +0x2c
    bool timerSet;                               // +0x30
    bool timerReset;                             // +0x31
    char pad_32[2];
    unsigned char field_34; // +0x34 1: a door entity, 2: going through, 4: the door was locked (+0x40 bit 8), 8: player controls off
};

class CTaskComplexHitByGunResponse : public CTaskComplex { // vtable 0x8b8fa4
public:
    CTask* Clone(); // 0x658c20
    ~CTaskComplexHitByGunResponse() {}
    CTaskComplexHitByGunResponse(int);
    int GetTaskType();
    CTask* CreateNextSubTask(CPed* p);
    bool MakeAbortable(CPed*, int, CEvent*);
    CTask* CreateFirstSubTask(CPed*); // 0x6540e0
    CTask* ControlSubTask(CPed*);
    int m_HitSide; // +0xc (gta-reversed, by use)
};

class CTaskComplexHitPedWithCar : public CTaskComplex { // vtable 0x8ba394
public:
    CTask* CreateFirstSubTask(CPed* p);                  // 0x67cfd0
    CTask* CreateNextSubTask(CPed* p);                   // 0x67ebb0
    CTask* CreateSubTask(int type);                     // 0x67cd80
    CTask* Clone();                                     // 0x67c1d0
    CTaskComplexHitPedWithCar(CEntity* e, float f); // 0x67a000
    ~CTaskComplexHitPedWithCar();
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    CVehicle* m_Veh;           // +0xc (gta-reversed, by use)
    float m_ImpulseMag;              // +0x10 (gta-reversed, by use)
    int field_14;                // +0x14
    int m_DownTime;                // +0x18 1000 in the ctor (gta-reversed, by use)
    CVector evasive_pos;            // +0x1c the evasive step's position
    bool HitHurtsPed(CPed* ped); // 0x67a130 (a hurt rather than an evasive step)
    bool HitKillsPed(CPed* ped); // 0x67a0f0 (the +0x10 test of HitHurtsPed; no caller in the exe)
};
typedef char CTaskComplexHitPedWithCar_size_check[sizeof(CTaskComplexHitPedWithCar) == 0x28 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexHitResponse : public CTaskComplex { // vtable 0x8b8f74
public:
    CTask* Clone(); // 0x658bc0
    ~CTaskComplexHitResponse() {}
    CTaskComplexHitResponse(int);
    int GetTaskType();
    CTask* CreateNextSubTask(CPed* p);
    CTask* ControlSubTask(CPed* p);
    CTask* CreateFirstSubTask(CPed*);
    int m_HitSide; // +0xc (gta-reversed, by use)
};

class CTaskComplexInAirAndLand : public CTaskComplex { // vtable 0x8bb6d4
public:
    ~CTaskComplexInAirAndLand() {}
    CTaskComplexInAirAndLand(char, char);
    CTask* Clone(); // 0x6a7ec0
    int GetTaskType();
    CTask* CreateNextSubTask(CPed* ped);  // 0x6a8970
    CTask* CreateFirstSubTask(CPed* ped); // 0x6a88f0
    CTask* ControlSubTask(CPed* ped);     // 0x6a8e70
    char m_bUsingJumpGlide;                        // +0xc (gta-reversed, by use)
    char m_bUsingFallGlide;                        // +0xd (gta-reversed, by use)
    char m_bInvalidClimb;                        // +0xe (gta-reversed, by use)
};

class CTaskComplexInWater : public CTaskComplex { // vtable 0x8b9494
public:
    ~CTaskComplexInWater() {}
    CTaskComplexInWater(); // 0x6575d0
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    CTask* Clone();
    CTask* CreateNextSubTask(CPed*);
    CTask* CreateFirstSubTask(CPed*);

public:
};

class CTaskComplexInvestigateDeadPed : public CTaskComplex { // vtable 0x8bc088
public:
    CTask* ControlSubTask(CPed* p);     // 0x6c6c50
    CTask* CreateFirstSubTask(CPed* p); // 0x6c6b60
    CTask* CreateNextSubTask(CPed* p);  // 0x6c68b0
    CTask* Clone();                    // 0x6c65d0
    ~CTaskComplexInvestigateDeadPed();
    int GetTaskType();
    CTaskComplexInvestigateDeadPed(CPed* ped); // 0x6c5ce0
    void GetPointBesideDeadPed(CPed* ped, CVector* out);        // 0x6c5dd0 a point beside the dead ped, towards ped
    CTask* CreateSubTask(int type, CPed* ped);        // 0x6c5ea0
    CPed* m_deadPed;                                    // +0xc the dead ped (gta-reversed, by use)
    CTaskTimerData field_10;                                  // +0x10
    CVector m_targetPos;                                 // +0x1c (gta-reversed, by use)
    float m_targetHeading;                                   // +0x28 heading (gta-reversed, by use)
    CVector m_pedInitalPos;                                 // +0x2c (gta-reversed, by use)
    int m_lookDurMs;                                     // +0x38 time (gta-reversed, by use)
};

class CTaskComplexInvestigateDisturbance : public CTaskComplex { // vtable 0x8bb1e4
public:
    CTask* CreateFirstSubTask(CPed* p);                                  // 0x6961b0
    CTask* CreateNextSubTask(CPed* p);                                   // 0x69fc30
    bool MakeAbortable(CPed* a, int b, CEvent* c);                        // 0x696190
    CTask* Clone();                                                     // 0x696f80
    CTaskComplexInvestigateDisturbance(CVector* pos, CEntity* ent); // 0x6960b0
    ~CTaskComplexInvestigateDisturbance();
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    CVector m_pos;         // +0xc target position (gta-reversed name; the ctor's pos)
    CEntity* m_entity;     // +0x18 (gta-reversed, by use)
};

class CTaskComplexKillAllThreats : public CTaskComplex { // vtable 0x8b887c
public:
    ~CTaskComplexKillAllThreats() {}
    CTaskComplexKillAllThreats(int, int, int);
    CPed* FindFirstThreat(CPed* ped); // 0x6421a0 the first threat the ped's scanner list (+0x130 of the intelligence) shows
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    CTask* Clone();
    CTask* CreateNextSubTask(CPed*);  // 0x64a320
    CTask* CreateFirstSubTask(CPed*); // 0x64a3e0
    int field_c;                     // +0xc
    int field_10;                    // +0x10
    int field_14;                    // +0x14
};

class CTaskComplexKillCriminal : public CTaskComplex { // vtable 0x8bbcfc
public:
    CTaskComplexKillCriminal(CPed*, int); // 0x6b9020
    ~CTaskComplexKillCriminal();        // 0x6b90e0
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*);
    CTask* CreateNextSubTask(CPed*);
    CTask* CreateFirstSubTask(CPed*);
    CTask* ControlSubTask(CPed*);
    CPed* FindNearestCriminal(CPed* ped, char flag); // 0x6b9570 nearest of the cop's 5 criminals to ped
    bool TrySetTarget(CPed* ped);           // 0x6b96c0 makes ped the current target when it qualifies
    CTask* CreateSubTask(int taskType, CPed* ent, char force); // 0x6b9200 the current subtask when it has the type, else a new one (this+0xc = m_Criminal: its flag 0x100 and vehicle +0x58c are read as a CPed's)
    CPed* m_Criminal; // +0xc the criminal (gta-reversed, by use)
    CCopPed* field_10; // +0x10 the cop (0x7a8 partner, 0x7ac criminals)
    float m_TimeToGetOutOfCar;    // +0x14 3.0 in the ctor (gta-reversed, by use)
    char m_Randomize;     // +0x18 ctor flag (gta-reversed, by use)
    char field_19;     // +0x19
    char field_1a;     // +0x1a
    char m_nSavedDrivingStyle; // +0x1b the vehicle's autopilot values, saved by CreateNextSubTask (by use)
    char m_nSavedCarMission;   // +0x1c
    char m_nSavedCruiseSpeed;  // +0x1d
    char field_1e;  // +0x1e, zeroed by the ctor; set once the values above are saved
    char field_1f; // +0x1f
};

class CTaskComplexKillPedFromBoat : public CTaskComplex { // vtable 0x8b8904
public:
    CTask* ControlSubTask(CPed* p);     // 0x642950
    CTask* CreateFirstSubTask(CPed* p); // 0x6428d0
    CTask* CreateNextSubTask(CPed* p);  // 0x642860
    CTask* Clone();                    // 0x643a10
    ~CTaskComplexKillPedFromBoat();
    int GetTaskType();
    CTaskComplexKillPedFromBoat(CPed* target); // 0x642790
    CPed* m_TargetPed;                                    // +0xc (gta-reversed, by use)
};

class CTaskComplexKillPedGroupOnFoot : public CTaskComplex { // vtable 0x8b88ac
public:
    CTask* CreateFirstSubTask(CPed* p); // 0x64a680
    CTask* CreateNextSubTask(CPed* p);  // 0x64a550
    CTask* Clone();                    // 0x6438f0
    ~CTaskComplexKillPedGroupOnFoot(); // 0x642270
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    CTaskComplexKillPedGroupOnFoot(int group, CPed* ped); // 0x642200
    CTask* CreateSubTask(int type, CPed* ped);                     // 0x6422e0 builds the sub task of a type
    CPed* ComputeNearestLivingGroupPed(CPed* ped, char b);                        // 0x642410 the nearest live member of the group to attack (gta-reversed, by behaviour)
    int m_grpId;                                                 // +0xc the ped group (index) (gta-reversed, by use)
    CPed* m_currPedToKill;                                              // +0x10 (gta-reversed, by use)
};

class CTaskComplexKillPedOnFoot : public CTaskComplex { // vtable 0x8b86cc
public:
    CTask* ControlSubTask(CPed* p);               // 0x646b90
    CTask* CreateFirstSubTask(CPed* p);           // 0x64ca10
    CTask* CreateNextSubTask(CPed* p);            // 0x64c4b0
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x646700
    CTask* Clone();                              // 0x6433d0
    ~CTaskComplexKillPedOnFoot();
    int GetTaskType();
    CTaskComplexKillPedOnFoot(CPed* target, int a, int b, int c, int d, int e); // 0x640c70
    CTask* CreateSubTask(int type, CPed* ped);                                            // 0x646740 builds the sub task of a type
    union { // +0xc flags, names from Android TaskAttack.h
        unsigned char field_c;
        struct {
            unsigned char m_bShotFiredByPlayerFlag : 1;
            unsigned char m_bNewTarget : 1;
            unsigned char m_bRoomToDragPedOutOfCar : 1;
            unsigned char m_bTargetKilled : 1;
            unsigned char m_bAimImmediate : 1;
            unsigned char m_bWaitForPlayerToBeSafe : 1;
            unsigned char m_bWaitingForPlayerToBeSafe : 1;
        };
    };
    char pad_d[0x3];
    CPed* m_PedToKill; // +0x10 the target (gta-reversed, by use)
    int m_PedFlags;          // +0x14 (gta-reversed, by use)
    int m_ActionDelay;          // +0x18 (gta-reversed, by use)
    int m_ActionChance;          // +0x1c (gta-reversed, by use)
    char m_Competence;         // +0x20 (gta-reversed, by use)
    char pad_21[0x3];
    int m_StartTime;  // +0x24 start time (gta-reversed, by use)
    int m_Time;  // +0x28 (gta-reversed, by use)
    int timer_start;  // +0x2c a timer (start, +0x30 duration, +0x34 started; CTaskTimerData::IsOutOfTime 0x422000)
    int timer_duration;  // +0x30
    char timer_started; // +0x34
    char field_35; // +0x35
    char pad_36[0x2];
};
typedef char CTaskComplexKillPedOnFoot_size_check[sizeof(CTaskComplexKillPedOnFoot) == 0x38 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexKillPedOnFootArmed : public CTaskComplex { // vtable 0x8b8760
public:
    CTask* ControlSubTask(CPed* p);               // 0x64e600
    CTask* CreateFirstSubTask(CPed* p);           // 0x64d790
    CTask* CreateNextSubTask(CPed* p);            // 0x64da60
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x6411a0
    CTask* Clone();                              // 0x643570
    ~CTaskComplexKillPedOnFootArmed();
    int GetTaskType();
    CTaskComplexKillPedOnFootArmed(CPed* target, int a, int b, int c, int d); // 0x641080; reads byte at +0x18
    bool IsPedInLeaderFiringLine(CPed* ped);                                                      // 0x641200 the ped is in its group leader's (a player's) line of fire (gta-reversed, by behaviour)
    bool LineOfSightClearForAttack(CPed* ped);                                                      // 0x641460 line of sight to the target (rechecked on a timer) (gta-reversed, by behaviour)
    CTask* CreateSubTask(int type, CPed* ped);                                          // 0x647ae0 builds the sub task of a type
    CPed* m_target;                                                             // +0xc the target (gta-reversed, by use)
    int field_10;                                                                     // +0x10
    int field_14;                                                                     // +0x14
    int field_18;                                                                     // +0x18
    int m_duckingConditions;                                                                     // +0x1c (gta-reversed, by use)
    int m_lengthOfDuck;                                                                     // +0x20 (gta-reversed, by use)
    int m_duckChancePerc;                                                                     // +0x24 (gta-reversed, by use)
    int field_28;                                                                     // +0x28
    int field_2c;                                                                     // +0x2c
    char m_competence;                                                                    // +0x30 (gta-reversed, by use)
    char m_strafeSide; // +0x31 side of the sidestep (1 = along +right, flipped when the line of sight is blocked; by use in CreateNextSubTask)
    char field_32; // +0x32 (+0x32..+0x35 cleared as one dword by the ctor)
    void SetShotFiredByPlayerFlag(bool value) { m_bShotFiredByPlayer = value; } // Android TaskAttack.h
    char m_bShotFiredByPlayer; // +0x33 (from the parent's flag bit 0, 0x646b90) (gta-reversed, by use)
    char field_34; // +0x34
    char m_aimImmediate; // +0x35 (copied by Clone) (gta-reversed, by use)
    char pad_36[0x2];
    CVector m_losBlockedOurPos; // +0x38 (gta-reversed, by use)
    CVector m_losBlockedTargetPos; // +0x44 (gta-reversed, by use)
    int m_losBlockedTime;     // +0x50 (gta-reversed, by use)
    int m_losClearTime;     // +0x54 (gta-reversed, by use)
    int field_58;     // +0x58
};

class CTaskComplexKillPedOnFootMelee : public CTaskComplex { // vtable 0x8b872c
public:
    CTask* ControlSubTask(CPed* p);               // 0x647850
    CTask* CreateFirstSubTask(CPed* p);           // 0x64d5b0
    CTask* CreateNextSubTask(CPed* p);            // 0x64d340
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x640fe0
    CTask* Clone();                              // 0x6434c0
    ~CTaskComplexKillPedOnFootMelee();
    int GetTaskType();
    CTaskComplexKillPedOnFootMelee(CPed* target); // 0x640ef0
    CTask* CreateSubTask(int type, CPed* ped);             // 0x647560 builds the sub task of a type
    void CalculateSearchPositionAndRanges(CPed* ped);                         // 0x640ff0 ranges from the ped's fight combo, the target's position
    CPed* m_target;                                // +0xc the target (gta-reversed, by use)
    CVector m_targetPos;                                    // +0x10 the target's position (gta-reversed, by use)
    float m_arriveRange;                                      // +0x1c (gta-reversed, by use)
    float m_attackRange;                                      // +0x20 (gta-reversed, by use)
    float m_attackAngle;                                      // +0x24 (gta-reversed, by use)
    int m_attackPointIndex;                                        // +0x28 (gta-reversed, by use)
    int field_2c;                                        // +0x2c
    void SetShotFiredByPlayerFlag(bool value) { field_30 = value; } // Android TaskAttack.h
    char field_30;                                       // +0x30 (from the parent's flag bit 0, 0x646b90)
    char m_bNewTarget;                                       // +0x31 (gta-reversed, by use)
    char pad_32[0x2];
    int m_pauseTimer; // +0x34 (gta-reversed, by use)
};

class CTaskComplexKillPedOnFootStealth : public CTaskComplexKillPedOnFoot { // vtable 0x8b86fc
public:
    CTaskComplexKillPedOnFootStealth(CPed* target); // 0x640da0
    ~CTaskComplexKillPedOnFootStealth() {}                 // 0x640e90 (the base dtor inlined)
    CTask* CreateNextSubTask(CPed* p);                      // 0x64cec0
    CTask* CreateFirstSubTask(CPed* p);                     // 0x64cf30
    CTask* ControlSubTask(CPed* p);                         // 0x64cf70
    int GetTaskType();
    CTask* Clone();   // 0x643460
    CVector target_pos; // +0x38 the target's position
    int field_44;     // +0x44
};

class CTaskComplexLeaveAnyCar : public CTaskComplex { // vtable 0x8a21e4
public:
    ~CTaskComplexLeaveAnyCar() {} // 0x4223b0
    CTaskComplexLeaveAnyCar(int delay, bool a, bool b); // 0x422340
    CTask* Clone();
    int GetTaskType();
    CTask* CreateNextSubTask(CPed* p);  // 0x65f4f0
    CTask* CreateFirstSubTask(CPed* p); // 0x65f500
    CTask* ControlSubTask(CPed* p);     // 0x65f5d0
    int m_nDelayTime;                       // +0xc, ctor argument: the delay (the third argument of the CTaskComplexLeaveCar it makes) (gta-reversed, by use)
    bool m_sensibleLeaveCar;                     // +0x10, ctor argument (gta-reversed, by use)
    bool m_forceGetOut;                     // +0x11, ctor argument (gta-reversed, by use)
};

class CTaskComplexLeaveBoat : public CTaskComplex { // vtable 0x8b9848
public:
    // 0x65f380 out of line; inlined into 0x665650 and 0x666370
    CTaskComplexLeaveBoat(CVehicle* veh, int a) : field_c(veh), m_delayTimeMs(a) {
        if (veh) veh->RegisterReference((CEntity**)&field_c);
    }
    CTask* CreateFirstSubTask(CPed* p); // 0x666700
    CTask* CreateSubTask(int type);    // 0x65f470
    CTask* Clone();                    // 0x661650
    ~CTaskComplexLeaveBoat();
    int GetTaskType();
    CTask* CreateNextSubTask(CPed* p);
    CTask* ControlSubTask(CPed* p);
    CVehicle* field_c; // +0xc
    int m_delayTimeMs;         // +0x10 (ctor argument) (gta-reversed, by use)
};

class CTaskComplexLeaveCar : public CTaskComplex { // vtable 0x8b9818
public:
    CTaskComplexLeaveCar(CVehicle*, int, int, char, char);     // 0x65f0d0
    ~CTaskComplexLeaveCar();                                   // 0x65f180
    CTask* Clone();
    int GetTaskType();
    CTask* CreateNextSubTask(CPed*);         // 0x665b20
    CTask* CreateFirstSubTask(CPed*);        // 0x666370
    CTask* ControlSubTask(CPed*);            // 0x666580
    bool MakeAbortable(CPed*, int, CEvent*);  // 0x6652b0
    void OpenDoorForPed(CPed* ped);            // 0x65f210 opens the door for the ped (+0x20 door flags, +0x21 counted)
    void SetDriveTarget(CPed* ped);            // 0x65f300 +0x1c: a new drive target (zero position, door +0x10)
    CTask* CreateSubTask(int type, CPed* ped); // 0x665650 a new subtask of that task type (0 for others)
    void ComputeTargetDoor(CPed* a0);             // 0x65f2d0 makes the +0x10 object (0x675820 from +0xc) once; Tasks/TaskTypes/DragPedFromCarTasks.cpp calls it with a ped (gta-reversed, by behaviour)
    CVehicle* m_pTargetVehicle;                      // +0xc registered reference (gta-reversed, by use)
    int m_nTargetDoor;                          // +0x10 (gta-reversed, by use)
    int m_nDelayTime;                           // +0x14 (gta-reversed, by use)
    unsigned char m_bSensibleLeaveCar;                 // +0x18 (gta-reversed, by use)
    unsigned char m_bForceGetOut;                 // +0x19 (gta-reversed, by use)
    char m_bDie;                          // +0x1a (gta-reversed, by use)
    char pad_1b;
    class CDriveTarget* field_1c; // +0x1c a 0x1c object, deleted by the dtor
    unsigned char m_nDoorFlagsSet;     // +0x20 door (gta-reversed, by use)
    unsigned char m_nNumGettingInSet;     // +0x21 subtracted from the vehicle's +0x485 by the dtor (gta-reversed, by use)
    char pad_22[2];
    int m_nDieAnimID;   // +0x24 15 (gta-reversed, by use)
    float m_fDieAnimBlendDelta; // +0x28 4.0 (gta-reversed, by use)
    float m_fDieAnimSpeed; // +0x2c 1.0 (gta-reversed, by use)
    char field_30;  // +0x30
    char pad_31[2];
    char field_33; // +0x33
};

class CTaskComplexLeaveCarAndDie : public CTaskComplexLeaveCar { // vtable 0x8b8bc4
public:
    CTaskComplexLeaveCarAndDie(CVehicle* a0, int a1, int a2) : CTaskComplexLeaveCar(a0, a1, a2, 0, 1) { m_bDie = 1; } // inline: rebuilt from the copy in Clone; the out-of-line copy is 0x6513d0
    ~CTaskComplexLeaveCarAndDie() {}                                                                                   // ??_G 0x651490
    int GetTaskType();
    CTask* Clone();
    CTask* CreateFirstSubTask(CPed*); // 0x666770
};

class CTaskComplexLeaveCarAndFlee : public CTaskComplex { // vtable 0x8b98a8
public:
    CTaskComplexLeaveCarAndFlee(CVehicle* veh, CVector* pos, int door, int a, bool b); // 0x65f7a0 (0x28)
    CTask* CreateSubTask(int type);                                                       // 0x65f8a0
    CTask* CreateFirstSubTask(CPed* p);                                                    // 0x666b40
    CTask* CreateNextSubTask(CPed* p);                                                     // 0x6669a0
    CTask* Clone();                                                                       // 0x661760
    ~CTaskComplexLeaveCarAndFlee();
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    CVehicle* field_c; // +0xc
    int m_door;         // +0x10 the door (CTaskComplexLeaveCar's) (gta-reversed, by use)
    CVector m_fleePoint;     // +0x14 the point to flee from (gta-reversed, by use)
    int m_fleeDelayMs;         // +0x20 (gta-reversed, by use)
    bool m_waitForCarToSlowDown;        // +0x24 flee from the vehicle instead (gta-reversed, by use)
};

class CTaskComplexLeaveCarAndWander : public CTaskComplex { // vtable 0x8b9878
public:
    CTaskComplexLeaveCarAndWander(CVehicle* veh, int door, int a, bool b); // 0x65f5e0 (0x1c)
    CTask* CreateSubTask(int type);                                           // 0x65f6d0
    CTask* CreateFirstSubTask(CPed* p);                                        // 0x666870
    CTask* CreateNextSubTask(CPed* p);                                         // 0x666800
    CTask* Clone();                                                           // 0x6616d0
    ~CTaskComplexLeaveCarAndWander();
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    CVehicle* field_c; // +0xc
    int m_door;         // +0x10 the door (CTaskComplexLeaveCar's) (gta-reversed, by use)
    int m_leaveDelayMs;         // +0x14 (gta-reversed, by use)
    bool m_bSensibleLeaveCar;        // +0x18 (gta-reversed, by use)
};

class CTaskComplexLeaveCarAsPassengerWait : public CTaskComplex { // vtable 0x8b9788
public:
    CPed* GetNextPassengerToLeave();                                   // 0x65ed20 the vehicle's first passenger (0 if none) (gta-reversed, by behaviour)
    void SetPedInZerothPassengerSeat(CPed* ped);                           // 0x65ed60 the ped set out of the driver's door and in as passenger (seat door 8) (gta-reversed, by behaviour)
    CTask* CreateSubTask(int type, CPed* ped);             // 0x664c00
    CTaskComplexLeaveCarAsPassengerWait(CVehicle* veh); // 0x65ec50 (0x10)
    CTask* ControlSubTask(CPed* p);                         // 0x668bc0
    CTask* CreateFirstSubTask(CPed* p);                     // 0x668b00
    CTask* CreateNextSubTask(CPed* p);                      // 0x668aa0
    CTask* Clone();                                        // 0x661440
    ~CTaskComplexLeaveCarAsPassengerWait();
    int GetTaskType();
    CVehicle* field_c; // +0xc
};

class CTaskComplexMedicTreatInjuredPed : public CTaskComplex { // vtable 0x8ba634
public:
    CTaskComplexMedicTreatInjuredPed(CVehicle* veh, CPed* a1, char a2); // 0x67fe00
    ~CTaskComplexMedicTreatInjuredPed();                                          // 0x67fe90 (??_G 0x681350)
    CTask* Clone();                                                               // 0x680d90
    int GetTaskType();
    CTask* CreateNextSubTask(CPed* p);                       // 0x6821c0
    CTask* CreateFirstSubTask(CPed* p);                      // 0x6813f0
    CTask* ControlSubTask(CPed* p);                          // 0x682570
    void FindNearestAccident(CVector* pos);                         // 0x67ff10 the nearest accident (field_18) (gta-reversed, by behaviour)
    void GetNearestAccidentExceptThisOne(CVector* pos, CAccident* except); // 0x67ff40 likewise, except one
    void CalcTargetPosWithOffset(CPed* ped, CPed* victim);              // 0x67ff70 field_1c = between the victim's bones 0x29 / 0x33 (gta-reversed, by behaviour)
    CTask* CreateSubTask(int type);                         // 0x67fff0
    CTask* CreateDealWithNextAccidentTask(CPed* ped, CAccident* except);  // 0x681490 looks for an accident near the ped (gta-reversed, by behaviour)
    CVehicle* m_pVehicle;                                   // +0xc the vehicle (gta-reversed, by use)
    CPed* m_pPartnerMedic;                                  // +0x10 (gta-reversed, by use)
    char m_bIsDriver;                                          // +0x14 the driver (enter as driver, not as passenger) (gta-reversed, by use)
    char pad_15[3];
    CAccident* m_pAccident; // +0x18 the accident (gta-reversed, by use)
    CVector m_vecAccidentPosition;         // +0x1c
    char m_bLeftCarOnce;            // +0x28 left the car (gta-reversed, by use)
};

class CTaskComplexMoveBackAndJump : public CTaskComplex { // vtable 0x8ba4a4
public:
    ~CTaskComplexMoveBackAndJump() {}
    CTaskComplexMoveBackAndJump();
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    CTask* Clone();
    CTask* CreateNextSubTask(CPed*);
    CTask* CreateFirstSubTask(CPed*);
};

class CTaskComplexObserveTrafficLights : public CTaskComplex { // vtable 0x8b8eb0
public:
    CTaskComplexObserveTrafficLights();    // 0x653860
    ~CTaskComplexObserveTrafficLights() {} // 0x65ae00 (deleting)
    CTask* Clone();                        // 0x658a00
    CTaskTimer timer; // +0xc
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    CTask* CreateNextSubTask(CPed* ped);  // 0x6538b0
    CTask* CreateFirstSubTask(CPed* ped); // 0x6539d0
    CTask* ControlSubTask(CPed*);
};

class CTaskComplexObserveTrafficLightsAndAchieveHeading : public CTaskComplex { // vtable 0x8b8eec
public:
    CTask* Clone(); // 0x658a70
    ~CTaskComplexObserveTrafficLightsAndAchieveHeading() {}
    CTaskComplexObserveTrafficLightsAndAchieveHeading(int, float); // 0x653a20
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    bool MakeAbortable(CPed*, int, CEvent*);
    CTask* CreateNextSubTask(CPed*);
    CTask* CreateFirstSubTask(CPed*);
    CTask* CreateSubTask(int type); // 0x653aa0
    int m_nDurationInMs;                    // +0xc (gta-reversed, by use)
    float m_fTargetHeading;                 // +0x10 (gta-reversed, by use)
};

class CTaskComplexOnFire : public CTaskComplex { // vtable 0x8b9284
public:
    CTask* Clone(); // 0x6596d0
    ~CTaskComplexOnFire() {}
    CTaskComplexOnFire(); // 0x6557c0
    void* CreateSubTask(int type); // 0x6558a0 the sub task of a type
    int GetTaskType();
    CTask* CreateNextSubTask(CPed*);
    CTask* CreateFirstSubTask(CPed*);
    CTask* ControlSubTask(CPed*);
public:
    static void ComputeFireDamage(CPed* ped, float* out); // 0x655800 out: two floats and a flag (+0x8)
};

class CTaskComplexOpenDriverDoor : public CTaskComplexEnterCar { // vtable 0x8b9b34
public:
    CTaskComplexOpenDriverDoor(CVehicle* veh); // 0x6641c0
    ~CTaskComplexOpenDriverDoor() {}           // inlined into the deleting dtor 0x6685f0
    int GetTaskType();
    CTask* Clone(); // 0x668180
};

class CTaskComplexOpenPassengerDoor : public CTaskComplexEnterCar { // vtable 0x8b9b68
public:
    CTaskComplexOpenPassengerDoor(CVehicle* veh, int door); // 0x664210 door at +0x1c
    ~CTaskComplexOpenPassengerDoor() {}                     // inlined into the deleting dtor 0x668620
    int GetTaskType();
    CTask* Clone(); // 0x6681f0
};

class CTaskComplexSequence;
class CTaskComplexPartner : public CTaskComplex { // vtable 0x8bb8f8
public:
    int GetTaskType();
    CTask* CreateFirstSubTask(CPed* p);                         // 0x6ae250
    CTask* ControlSubTask(CPed* p);                             // 0x6b0670
    virtual void StreamRequiredAnims();                        // 0x6ae680 references the anim block named at +0x5e
    ~CTaskComplexPartner();                                    // 0x6affa0
    CTask* CreateNextSubTask(CPed* p);                          // 0x6b0050
    virtual void RemoveStreamedAnims();                        // 0x6ae700 releases that anim block
    virtual CTaskComplexSequence* GetPartnerSequence() = 0;                    // the derived classes' next sub task (Deal: its GetPartnerSequence)
    void CalcTargetPositions(CPed* ped, CVector* out1, CVector* out2); // 0x6ae300 the two meeting points
    int GetPartnerState();                                         // 0x6ae610 the partner's state in its partner task (gta-reversed, by behaviour)
    bool IsPairedWithPed(CPed* a0);                                // 0x6ae5d0 the partner ped has an active task of field_34 owned by a0
    void SetTargetPos(CVector* p0);                             // 0x6ae640 copies the point p0 into field_40
    void SetFirstToTargetFlag(unsigned char p0);                        // 0x6ae660 stores p0 into field_5a while it is -1 (no owner proof beyond field_5a)
    CIntTriple GetNamePrefix(); // 0x6ae160 first 12 bytes of the name at +0x14
    void DeadCode_6ae180(int a0, int a1, int a2);                  // 0x6ae180 stores the three ints at +0x14..+0x1c (no caller proven)
    // 0x6ae1a0, defined in its own unit: that unit's derived ctors (0x6b0740, 0x6b0800, 0x6b08c0, 0x6b0e00) inline it; the name is not stored here
    CTaskComplexPartner(const char* name, CPed* partner, bool b58, float f3c, bool b5d, char b5b, CVector pt); // the 5th argument is stored at +0x5d, the 6th at +0x5b (asm 0x6ae1e9, 0x6ae1fd)
    char pad_c[0x8];
    char field_14[0x20];   // +0x14 (CTaskComplexPartnerChat copies its name argument here)
    int m_taskId;          // +0x34 the partner's task type
    CPed* m_partner;        // +0x38 the partner (gta-reversed, by use)
    float m_distanceMultiplier;        // +0x3c (gta-reversed, by use)
    CVector m_point;      // +0x40 (gta-reversed, by use)
    CVector m_targetPoint; // +0x4c (gta-reversed m_targetPoint, by use in 0x6ae300: the second point of CalcTargetPositions)
    bool m_leadSpeaker;       // +0x58 (gta-reversed, by use)
    char m_partnerState;       // +0x59 state (gta-reversed, by use)
    char m_firstToTargetFlag;       // +0x5a (gta-reversed, by use)
    char m_updateDirectionCount;       // +0x5b (gta-reversed, by use)
    char m_taskCompleted;       // +0x5c (gta-reversed, by use)
    char m_makePedAlwaysFacePartner;       // +0x5d (gta-reversed, by use)
    char m_animBlockName[0x10]; // +0x5e anim block name ("" none) (gta-reversed, by use)
    char m_requiredAnimsStreamedIn;       // +0x6e anim block referenced (gta-reversed, by use)
    char pad_6f;
    short field_70; // +0x70
    char pad_72[2];
};

void EndConversation(); // 0x4f0270 ends the conversation, see 0x4f00a0 (AEPedSpeechAudioEntity.cpp)
class CTaskComplexPartnerChat : public CTaskComplexPartner { // vtable 0x8bba78
public:
    int GetTaskType();
    CTaskComplexPartnerChat(const char* name, CPed* partner, bool b58, float f3c, int b5b, bool b74, bool b75, CVector pt); // 0x6b08c0; reads byte at +0x18
    ~CTaskComplexPartnerChat();                                                                                                     // 0x6b0980 (deleting: 0x6b19c0)
    CTask* Clone();                                                                                                                 // 0x6b1800
    bool MakeAbortable(CPed* a, int b, CEvent* c);                                                                                    // 0x6af070
    CTaskComplexSequence* GetPartnerSequence();                                                                                                     // 0x6b09e0
    bool m_conversationEnabled;                                                                                                                  // +0x74 (gta-reversed, by use)
    bool field_75;                                                                                                                  // +0x75
    char m_pedConversationLoaded;                                                                                                                  // +0x76 a conversation was started (gta-reversed, by use)
    char pad_77;
};

class CTaskComplexPartnerDeal : public CTaskComplexPartner { // vtable 0x8bba00
public:
    CTaskComplexPartnerDeal(const char* name, CPed* partner, bool lead, float distance, CVector point); // 0x6b0740
    ~CTaskComplexPartnerDeal();                                                                                // 0x6b07f0
    CTask* Clone();                                                                                            // 0x6b16e0
    int GetTaskType();
    CTask* CreateFirstSubTask(CPed*);
    void StreamRequiredAnims(); // 0x6ae770
    CTaskComplexSequence* GetPartnerSequence(); // 0x6ae7e0
};
typedef char CTaskComplexPartnerDeal_size_check[sizeof(CTaskComplexPartnerDeal) == 0x74 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexPartnerGreet : public CTaskComplexPartner { // vtable 0x8bba3c
public:
    int GetTaskType();
    CTask* CreateFirstSubTask(CPed*);
    CTaskComplexPartnerGreet(const char* name, CPed* partner, bool b58, float f3c, int a74, CVector pt); // 0x6b0800
    ~CTaskComplexPartnerGreet();                                                                                // 0x6b08b0 (deleting: 0x6b1990)
    CTask* Clone();                                                                                             // 0x6b1770
    void StreamRequiredAnims();                                                                                 // 0x6ae960
    CTaskComplexSequence* GetPartnerSequence();                                                                                 // 0x6ae9e0
    int m_handShakeType;                                                                                               // +0x74 (gta-reversed, by use)
};

class CTaskComplexPartnerShove : public CTaskComplexPartner { // vtable 0x8bbab4
public:
    int GetTaskType();
    CTaskComplexPartnerShove(const char* name, CPed* partner, bool b58, float f3c, int b5b, CVector pt); // 0x6b0e00 (int: the original pushes b5b sign-extended, see 0x6b18a0)
    CTask* Clone();                                                                                             // 0x6b18a0
    CTaskComplexSequence* GetPartnerSequence();                                                                                 // 0x6af5b0 (overrides the base's pure slot, so the class is concrete)
    ~CTaskComplexPartnerShove() {}                                                                              // deleting dtor 0x6b1a30 (the base dtor 0x6affa0 is inlined into it)
};

class CTaskComplexPassObject : public CTaskComplex { // vtable 0x8bac84
public:
    CTask* ControlSubTask(CPed* p);               // 0x689e50
    CTask* CreateFirstSubTask(CPed* p);           // 0x689c60
    CTask* CreateNextSubTask(CPed* p);            // 0x689b70
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x68d960
    CTask* Clone();                              // 0x68abf0
    ~CTaskComplexPassObject();
    int GetTaskType();
    CTaskComplexPassObject(CPed* partner, bool b);        // 0x689a60
    void AbortIK(CPed* ped);                      // 0x689b40 (name: Android CTaskComplexPassObject::AbortIK)
    CPed* field_c;                                 // +0xc the partner
    char m_isPasser;                                        // +0x10 (0: the partner holds the object) (gta-reversed, by use)
    char pad_11[3];
    CVector m_targetPos;  // +0x14 the point to look / point at (gta-reversed, by use)
    CTaskTimer m_timer; // +0x20 timer
    CEntity* m_entityToPass; // +0x2c the held object (CPed::GetHeldEntity) (gta-reversed, by use)
};

class CTaskComplexPlayHandSignalAnim : public CTaskComplex { // vtable 0x8b83e0
public:
    // Static members: class and names from the Android symbols (addresses at the definitions).
    static int ms_animBlock; // 0x946644

    CTask* ControlSubTask(CPed* p);     // 0x63acd0
    CTask* CreateFirstSubTask(CPed* p); // 0x63ac00
    CTask* Clone();                    // 0x63b1c0
    ~CTaskComplexPlayHandSignalAnim(); // 0x63b620
    CTaskComplexPlayHandSignalAnim(int, float); // 0x63a990
    int GetTaskType();
    CTask* CreateNextSubTask(CPed* p);
    CTask* CreateSubTask(int type); // 0x63a9d0 the stand-still (203) or the pause + signal sequence (425)
    int Group(CPed* ped);           // 0x63ab70 the hand model group of the ped type (-1: none)
    bool AlternateModels(CPed* ped); // 0x63abd0 the three ped models that use the alternate hand models
    int m_AnimationId;            // +0xc (gta-reversed, by use)
    float m_AnimBlenDelta;         // +0x10 (gta-reversed, by use)
    unsigned char field_14; // +0x14
};

class CTaskComplexPolicePursuit : public CTaskComplex { // vtable 0x8bbccc
public:
    ~CTaskComplexPolicePursuit(); // 0x6ba9d0
    CTaskComplexPolicePursuit(); // 0x6b8c90
    void SetWeapon(CPed* ped);               // 0x6b8cf0 (while the subtask or the choice is 0x44d)
    bool SetPursuit(CPlaceable* ped);               // 0x6b8e00 (slot 9: a target to arrest)
    bool PersistPursuit(CPed* ped);               // 0x6b8f70 (slot 10: keep the subtask)
    CTask* CreateSubTask(int type, CPed* ped); // 0x6baa60
    int GetTaskType();
    CTask* CreateNextSubTask(CPed* p);
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*);
    CTask* CreateFirstSubTask(CPed*);
    CTask* ControlSubTask(CPed*);
    unsigned char field_c; // +0xc flags (bit 0, bit 1; written by PersistPursuit; bit 2 (4): could join a pursuit, read by 0x6bd510 on the subtask)
    char pad_d[0x3];
    CCopPed* m_Pursuer; // +0x10 the cop itself
    CPed* ped_to_arrest; // +0x14 the ped to arrest (retyped from int: the factory and 0x6b8e00 use it as a pointer)
public:
};

class CTaskComplexPresentIDToCop : public CTaskComplex { // vtable 0x8ba664
public:
    CTask* CreateFirstSubTask(CPed* p); // 0x682ab0
    CTask* CreateNextSubTask(CPed* p);  // 0x682a50
    CTask* Clone();                    // 0x680e40
    ~CTaskComplexPresentIDToCop();
    CTaskComplexPresentIDToCop(CPed* cop); // 0x680430
    int GetTaskType();
    CTask* ControlSubTask(CPed*);
    float ComputeHeadingToCop(CPed* ped);              // 0x680500 the heading from the ped to field_c
    CTask* CreateSubTask(int type, CPed* ped); // 0x681670
    CPed* field_c;                               // +0xc the cop
};

class CTaskComplexProstituteSolicit : public CTaskComplex { // vtable 0x8bacfc
public:
    CTaskComplexProstituteSolicit(CPed*); // 0x68a340
    ~CTaskComplexProstituteSolicit();   // 0x68a3e0 (deleting dtor 0x68da20)
    CTask* CreateSubTask(int event, CPed* ped); // 0x68f7d0 the sub task for an event id (0x2d5, 0xcb, 700, 0x2c0, 0x38b, 0x398)
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*);
    CTask* CreateNextSubTask(CPed*);
    CTask* CreateFirstSubTask(CPed*);
    CTask* ControlSubTask(CPed*);
    CPed* client;           // +0xc the client ped (gta-reversed m_pClient; registered reference, ctor arg; +0x58c = its vehicle is read)
    // Names from Android TaskGangs.h, offsets and flag bits from 0x68ff70.
    CVector m_InitialVehiclePos;          // +0x10
    unsigned m_iLastTimeCarMoving;        // +0x1c
    unsigned m_iNextTimeToScanForPeds;    // +0x20
    unsigned m_iSecondsCounter;           // +0x24
    short m_iShaggingFreq;                // +0x28
    short m_iShagTimeLeft;                // +0x2a
    union {
        unsigned short m_solicitFlags;    // +0x2c
        struct {
            unsigned short m_bWaitingToStopInSecludedSpot : 1;
            unsigned short m_bHavingSex : 1;
            unsigned short m_bHadEnough : 1;
            unsigned short m_bPedsNearby : 1;
            unsigned short m_bPedsReallyNear : 1;
            unsigned short m_bCopNearby : 1;
            unsigned short m_bFirstTime : 1;
            unsigned short m_bWaitAfterEnteringCar : 1;
            unsigned short m_bSexCamModeEnabled : 1;
            unsigned short m_bDoSexAudio : 1;
            unsigned short m_bAgreedToSex : 1;
            unsigned short m_bNoMoreHealth : 1;
            unsigned short m_bHavePrintedSecludedMessage : 1;
        };
    };
    char pad_2e;
    char field_2f; // +0x2f
public:
    static bool IsTaskValid(CPed* ped, CPed* other); // 0x68a4a0
    static void GetRidOfPlayerProstitute(); // 0x68a630
};
typedef char CTaskComplexProstituteSolicit_size_check[sizeof(CTaskComplexProstituteSolicit) == 0x30 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexReactToAttack : public CTaskComplex { // vtable 0x8b869c
public:
    CTask* CreateFirstSubTask(CPed* p);           // 0x6463d0
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x6409f0
    CTask* Clone();                              // 0x643330
    ~CTaskComplexReactToAttack();
    int GetTaskType();
    CTask* CreateNextSubTask(CPed*);
    CTask* ControlSubTask(CPed*);
    CTaskComplexReactToAttack(int a, CEntity* attacker, float f, int c, int d); // 0x640900
    CTask* CreateSubTask(int type);                                                   // 0x640a40 builds the sub task of a type
    char field_c;                                                                   // +0xc
    char field_d;                                                                   // +0xd
    char pad_e[0x2];
    int field_10;          // +0x10
    CEntity* field_14; // +0x14 the attacker (m_type tested: not always a ped)
    float field_18;        // +0x18
    int field_1c;          // +0x1c
    int field_20;          // +0x20
};

class CTaskComplexReactToGunAimedAt : public CTaskComplex { // vtable 0x8bc0c8
public:
    CTask* ControlSubTask(CPed* p);     // 0x6c7b30
    CTask* CreateFirstSubTask(CPed* p); // 0x6c7aa0
    CTask* CreateNextSubTask(CPed* p);  // 0x6c7860
    CTask* Clone();                    // 0x6c6680
    ~CTaskComplexReactToGunAimedAt();
    int GetTaskType();
    CTaskComplexReactToGunAimedAt(CPed* ped); // 0x6c60f0
    CTask* CreateSubTask(int type, CPed* ped);       // 0x6c6e10
    CPed* m_aimedBy;                            // +0xc the ped aiming (gta-reversed, by use)
    CTaskTimer field_10;                                 // +0x10
};

class CTaskComplexRoadRage : public CTaskComplex { // vtable 0x8b884c
public:
    CTask* ControlSubTask(CPed* p);               // 0x650420
    CTask* CreateFirstSubTask(CPed* p);           // 0x6500f0
    CTask* CreateNextSubTask(CPed* p);            // 0x650250
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x642140
    CTask* Clone();                              // 0x643780
    ~CTaskComplexRoadRage();
    int GetTaskType();
    CTaskComplexRoadRage(CPed* target); // 0x642070
    CTask* CreateSubTask(int type, CPed* ped); // 0x649fe0 (name: Android CTaskComplexRoadRage::CreateSubTask)
    CPed* m_rageWith;                      // +0xc (gta-reversed, by use)
};

class CTaskComplexScreamInCarThenLeave : public CTaskComplex { // vtable 0x8b98d8
public:
    CTaskComplexScreamInCarThenLeave(CVehicle* veh, int door); // 0x65fa40 (0x20)
    CTask* CreateSubTask(int type, CPed* ped);                    // 0x666c50
    CTask* ControlSubTask(CPed* p);                                // 0x669170
    CTask* CreateFirstSubTask(CPed* p);                            // 0x6690c0
    CTask* CreateNextSubTask(CPed* p);                             // 0x669050
    bool MakeAbortable(CPed* a, int b, CEvent* c);                  // 0x65fb20
    CTask* Clone();                                               // 0x661800
    ~CTaskComplexScreamInCarThenLeave();
    int GetTaskType();
    CVehicle* field_c; // +0xc
    int m_door;         // +0x10 the door (CTaskComplexLeaveCar's) (gta-reversed, by use)
    CTaskTimerData field_14;      // +0x14
};

class CTaskComplexSeekCoverUntilTargetDead : public CTaskComplex { // vtable 0x8b8934
public:
    CTask* ControlSubTask(CPed* p);     // 0x650a30
    CTask* CreateFirstSubTask(CPed* p); // 0x650840
    CTask* Clone();                    // 0x643a90
    ~CTaskComplexSeekCoverUntilTargetDead(); // 0x642bf0
    CTaskComplexSeekCoverUntilTargetDead(int groupId); // 0x642b50
    CTaskComplexSeekCoverUntilTargetDead(CPed* target); // 0x642b90
    CPed* FindLiveGroupMember();                                       // 0x642c90 a live member of the group (+0xc), the leader first
    CPed* GetCoverPed(CPed* ped);                              // 0x642d20 the nearest armed live member of the ped's group (gta-reversed, by behaviour)
    int GetTaskType();
    CTask* CreateNextSubTask(CPed*);
    int m_groupId;  // +0xc the ped group (index), -1: a single target (+0x10) (gta-reversed, by use)
    CPed* m_targetPed;    // +0x10 the target (gta-reversed, by use)
    CPed* m_coverPed;    // +0x14 (a referenced entity) (gta-reversed, by use)
};

class CTaskComplexSeekEntityAiming : public CTaskComplex { // vtable 0x8bbfd0
public:
    CTask* ControlSubTask(CPed* p);     // 0x6c3390
    CTask* CreateFirstSubTask(CPed* p); // 0x6c46b0
    CTask* CreateNextSubTask(CPed* p);  // 0x6c45a0
    CTask* Clone();                    // 0x6c4050
    ~CTaskComplexSeekEntityAiming();
    CTaskComplexSeekEntityAiming(CEntity* e, float r1, float r2); // 0x6c32b0
    int GetTaskType();
    CEntity* m_ToSeek; // +0xc (gta-reversed, by use)
    float m_SeekRadius;       // +0x10 (gta-reversed, by use)
    float m_AimRadius;       // +0x14 (gta-reversed, by use)
};

class CTaskComplexSequence : public CTaskComplex { // vtable 0x8b9164
public:
    CTaskComplexSequence();            // 0x654f40
    CTask* Clone();                    // 0x611dd0
    ~CTaskComplexSequence();           // 0x65bad0 deletes the tasks
    void SetTasks(int i, CTask* t); // 0x6550e0 tasks[i] = t (i < 8; old one deleted), else t deleted
    CTask* CreateFirstSubTask(CPed* p); // 0x65bb70 clone of the current task
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    bool MakeAbortable(CPed* a, int b, CEvent* c);   // 0x654f80 forwards to the sub task
    void* CloneNextTask(CPed*, int*, int*);          // 0x654fe0 clone of the next task (wraps per field_30)
    CTask* CloneTasks(void* a, int* idx, void* c); // 0x655060 clone of tasks[*idx] or 0
    void SetClosed(char closed);                   // 0x468520
    void ClearTasks();                            // 0x654f90 deletes the tasks, resets the index and repeat fields
    CTask* GetFirstTask(); // 0x41cd90 returns tasks[0] at +0x10
    void SetRepeatModeBit1(); // 0x41cdb0 sets bit 1 in m_RepeatMode at +0x30
    char HasTaskOfType(int id);                      // 0x41cdd0 1 when one of tasks[] (non-null) has task type id (vtable slot 4)
    CTask* CreateNextSubTask(CPed*);
    int m_CurrTaskIdx;     // +0xc current index (gta-reversed, by use)
    CTask* tasks[8]; // +0x10
    int m_RepeatMode;    // +0x30 0: once, 1: forever, else repeat count
    int m_RepeatedCnt;    // +0x34 (gta-reversed, by use)
    char m_bFlushTasks;   // +0x38 (gta-reversed, by use)
    int m_RefCnt;    // +0x3c (gta-reversed, by use)
public:
    bool AddTask(CTask* t); // 0x6550a0 into the first free slot (else deleted)
};

class CTaskComplexShuffleSeats : public CTaskComplex { // vtable 0x8b9a5c
public:
    CTaskComplexShuffleSeats(CVehicle* veh);    // 0x660a30 (0x2c)
    ~CTaskComplexShuffleSeats();                // 0x660aa0
    CTask* Clone();                             // 0x661c10
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x660b20
    CTask* CreateNextSubTask(CPed* p);            // 0x660d20
    CTask* CreateFirstSubTask(CPed* p);           // 0x667fc0
    CTask* ControlSubTask(CPed* p);               // 0x660fc0
    CTask* CreateSubTask(int type, CPed* ped);   // 0x660b50
    void CreateTaskUtilityLineUpPedWithCar(CPed* ped);                 // 0x661020 the ped's door (+0x10) and a drive target to it (+0x24)
    CVehicle* m_Veh;                        // +0xc the vehicle
    int ped_door;                                // +0x10 the ped's door
    int target_door;                                // +0x14 the door shuffled to
    char pad_18[0xc];
    class CDriveTarget* field_24; // +0x24 (0x676300; deleted by the dtor, DriveTarget.h)
    bool m_bAbort;                // +0x28 aborting (gta-reversed, by use)
};

class CTaskComplexSignalAtPed : public CTaskComplex { // vtable 0x8babec
public:
    CTask* ControlSubTask(CPed* p);     // 0x6895e0
    CTask* CreateFirstSubTask(CPed* p); // 0x689510
    CTask* CreateNextSubTask(CPed* p);  // 0x689390
    CTask* Clone();                    // 0x68aaf0
    ~CTaskComplexSignalAtPed();
    int GetTaskType();
    CTaskComplexSignalAtPed(CPed* ped, int time, bool b); // 0x689290
    CPed* m_PedToSignalAt;                                        // +0xc the ped signalled at (gta-reversed, by use)
    int m_InitialPause;                                                // +0x10 stand-still time (-1: random) (gta-reversed, by use)
    char m_PlayAnimAtEnd;                                               // +0x14 (gta-reversed, by use)
    char m_AreAnimsReferenced;                                               // +0x15 gangs anim block referenced (gta-reversed, by use)
};

class CTaskComplexSitDownThenIdleThenStandUp : public CTaskComplex { // vtable 0x8b8e74
public:
    static const int ms_iDuration; // 0x8b89c8 (name: Android CTaskComplexSitDownThenIdleThenStandUp::ms_iDuration)
    CTask* Clone(); // 0x658980
    ~CTaskComplexSitDownThenIdleThenStandUp();
    CTaskComplexSitDownThenIdleThenStandUp(int, char, char); // 0x653540
    int GetTaskType();
    bool MakeAbortable(CPed*, int, CEvent*);
    CTask* CreateNextSubTask(CPed*);
    CTask* CreateFirstSubTask(CPed*);
    CTask* ControlSubTask(CPed*);
    CTaskSimple* CreateSubTask(int id); // 0x653640 the sub task by id (not virtual)
    int m_durationMs;   // +0xc (gta-reversed, by use)
    char m_sitOnStep; // +0x10 (gta-reversed, by use)
    char m_doInstantly; // +0x11 (gta-reversed, by use)
    char m_animBlockRefAdded; // +0x12 (gta-reversed, by use)
};

class CTaskComplexSmartFleePoint : public CTaskComplex { // vtable 0x8ba884
public:
    static const int ms_iFleeTime; // 0x8ba79c (name: Android CTaskComplexSmartFleePoint::ms_iFleeTime)
    static float ms_fSafeDistance; // 0x9484cc (name: Android CTaskComplexSmartFleePoint::ms_fSafeDistance)
    CTaskComplexSmartFleePoint(CVector* pos, bool a1, float a2, int a3); // 0x683930
    ~CTaskComplexSmartFleePoint() {}                                     // ??_G 0x685450 stores the vtable
    CTask* Clone();                                                      // 0x684e50
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);       // 0x6839c0
    CTask* CreateNextSubTask(CPed* p);                  // 0x683cc0
    CTask* CreateFirstSubTask(CPed* p);                 // 0x683dd0
    CTask* ControlSubTask(CPed* p);                     // 0x683f20
    void SetDefaultTaskWanderDir(CPed* ped);                       // 0x683a00 (gta-reversed, by behaviour)
    CTask* CreateSubTask(int type, CPed* ped);           // 0x683a90 sub-task factory
    unsigned char ComputeFleeDir(CEntity* p);                // 0x683a40 heading from the point to p's position (p+0x14 node, else p+4) (gta-reversed, by behaviour)
    void SetFleePosition(CVector* pos, float a1, bool a2); // 0x684240
    CVector m_initalPos;                                   // +0xc the ped's position at the start (gta-reversed, by use)
    CVector m_fleePoint;                                  // +0x18 the point fled from (gta-reversed, by use)
    char m_doScream;                                     // +0x24 (gta-reversed, by use)
    char pad_25[3];
    int m_fleeTimeMs;   // +0x28 timer interval (ms), -1: none (gta-reversed, by use)
    float m_safeDist; // +0x2c (gta-reversed, by use)
    int m_moveState;   // +0x30 7 in the ctor (gta-reversed, by use)
    int timer_start;   // +0x34 timer start
    int timer_interval;   // +0x38 timer interval
    char timer_started;  // +0x3c timer started
    char timer_restart;  // +0x3d timer to restart
    char pad_3e[2];
    unsigned char m_fleeDir; // +0x40 wander direction (gta-reversed, by use)
    char m_hasFleePointChanged;          // +0x41 (gta-reversed, by use)
};

class CTaskComplexStareAtPed : public CTaskComplex { // vtable 0x8bab84
public:
    CTaskComplexStareAtPed(class CPedGroup* group, CPed* target, int duration); // 0x688a70
    CTask* ControlSubTask(CPed* p);                                              // 0x688e00
    CTask* CreateFirstSubTask(CPed* p);                                          // 0x688d50
    CTask* CreateNextSubTask(CPed* p);                                           // 0x688c50
    CTask* Clone();                                                             // 0x688b90
    ~CTaskComplexStareAtPed();
    int GetTaskType();
    class CPedGroup* group;     // +0xc
    CPed* m_pPed;      // +0x10 (gta-reversed, by use)
    int duration;               // +0x14
    CTaskTimer timer; // +0x18
    char m_lookInitialised; // +0x24 (gta-reversed, by use)
    char m_animsReferenced; // +0x25 (gta-reversed, by use)
};
typedef char CTaskComplexStareAtPed_size_check[sizeof(CTaskComplexStareAtPed) == 0x28 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexStealCar : public CTaskComplex { // vtable 0x8b97e8
public:
    CTaskComplexStealCar(CVehicle* veh);    // 0x65efe0 (0x20)
    CTask* CreateSubTask(int type, CPed* ped); // 0x6650b0
    CTask* ControlSubTask(CPed* p);             // 0x668f60
    CTask* CreateFirstSubTask(CPed* p);         // 0x668e40
    CTask* CreateNextSubTask(CPed* p);          // 0x668c90
    CTask* Clone();                            // 0x661540
    ~CTaskComplexStealCar();
    int GetTaskType();
    CVehicle* field_c;  // +0xc
    CTaskTimer m_enterTimer;       // +0x10 (gta-reversed, by use)
    CPed* field_1c; // +0x1c the driver being dragged out
};

class CTaskComplexStuckInAir : public CTaskComplex { // vtable 0x8bb878
public:
    ~CTaskComplexStuckInAir() {}
    CTaskComplexStuckInAir();
    int GetTaskType();
    CTask* Clone();
    CTask* CreateNextSubTask(CPed*); // 0x6a75e0
    CTask* CreateFirstSubTask(CPed*);
    CTask* ControlSubTask(CPed*);
    CTask* CreateSubTask(int taskId, CPed* ped); // 0x6a7350 the sub task of a task type (thiscall, ret 8; called from 0x6a75e0 with 0x38c)
};

class CTaskComplexSunbathe : public CTaskComplex { // vtable 0x8b8fe8
public:
    CTaskComplexSunbathe(CObject*, unsigned char);  // 0x6542a0
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*);
    CTask* CreateNextSubTask(CPed*);
    CTask* CreateFirstSubTask(CPed*);
    CTask* ControlSubTask(CPed*);
    ~CTaskComplexSunbathe();                // 0x654360 (deleting 0x65b150)
    bool ShouldLoadSunbatheAnims();                     // 0x6544a0
    CTask* CreateSubTask(int type, CPed* ped); // 0x65b270 the sub task of a type
    unsigned char m_bStartStanding;                  // +0xc (gta-reversed, by use)
    char field_d;                           // +0xd sunbathing
    char m_bBeachAnimsReferenced;                           // +0xe anim block A referenced (gta-reversed, by use)
    char m_bSunbatheAnimsReferenced;                           // +0xf anim block B referenced (gta-reversed, by use)
    char m_bAborted;                          // +0x10 (gta-reversed, by use)
    char pad_11[3];
    CTaskTimerData sunbathe_time;            // +0x14 the sunbathing time
    int anim_variant;               // +0x20 anim variant (0..2)
    class CAnimBlock* m_pBeachAnimBlock; // +0x24 (gta-reversed, by use)
    class CAnimBlock* m_pSunbatheAnimBlock; // +0x28 (gta-reversed, by use)
    int m_BeachAnimBlockIndex;               // +0x2c anim block A index (gta-reversed, by use)
    int m_SunbatheAnimBlockIndex;               // +0x30 anim block B index (gta-reversed, by use)
    CObject* m_pTowel;          // +0x34 the towel (0x6542a0 sets +0x13c of it to 5) (gta-reversed, by use)
};
typedef char CTaskComplexSunbathe_size_check[sizeof(CTaskComplexSunbathe) == 0x38 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexTrackEntity : public CTaskComplex { // vtable 0x8baaf4
public:
    CTask* ControlSubTask(CPed* p);                                                                                                   // 0x68c200
    CTask* CreateFirstSubTask(CPed* p);                                                                                               // 0x687eb0
    CTask* CreateNextSubTask(CPed* p);                                                                                                // 0x687d10
    bool MakeAbortable(CPed* a, int b, CEvent* c);                                                                                     // 0x687c30
    CTask* Clone();                                                                                                                  // 0x687c60
    CTaskComplexTrackEntity(CEntity* e, CVector offset, unsigned char a5, int a6, float a7, float a8, unsigned char a9); // 0x687b20
    ~CTaskComplexTrackEntity();
    int GetTaskType();
    void CalcTargetPos(CPed* ped);                // 0x687f50
    void SetOffsetPos(int a0, int a1, int a2); // 0x687f30 sets +0x10, +0x14, +0x18
    void CalcMoveRatio(CPed* a0);                 // 0x688140 smooths the +0x3c float toward a value from the +0x50 float (a0 unused)
    CEntity* m_toTrack;                         // +0xc (gta-reversed, by use)
    CVector field_10; // +0x10 the offset (the ctor copies its CVector offset here; SetOffsetPos stores dwords)
    unsigned char field_1c;
    int field_20;
    float m_rangeMin; // (gta-reversed, by use)
    float m_rangeMax; // (gta-reversed, by use)
    unsigned char field_2c;
    CTaskTimer m_timer; // +0x30 start/length/set/reset (gta-reversed, by use)
    float m_fMoveRatio; // (gta-reversed, by use)
    float field_40;   // +0x40 (CalcMoveRatio smooths it; src/Tasks/TaskTypes/TaskComplexTrackEntityOffset.cpp)
    CVector entity_pos; // +0x44 a position (copied from the tracked entity's matrix, CalcTargetPos)
    float dist_sq;   // +0x50 squared distance to the target (CalcTargetPos, read by ControlSubTask); the object is 0x58 bytes (operator new(0x58))
    char pad_54[4];
};

class CTaskComplexTreatAccident : public CTaskComplex { // vtable 0x8ba604
public:
    ~CTaskComplexTreatAccident() {}
    CTaskComplexTreatAccident(CAccident*);
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    CTask* Clone();
    CTask* CreateNextSubTask(CPed*);
    CTask* CreateFirstSubTask(CPed*);
    float ComputeHeading(CPed* ped);              // 0x67fd40 the heading to the accident's ped (gta-reversed, by behaviour)
    CTask* CreateSubTask(int type, CPed* ped); // 0x681220
    struct CAccident* m_pAccident;                 // +0xc the accident entry (gta-reversed m_pAccident)
};

class CTaskComplexTurnToFaceEntityOrCoord : public CTaskComplex { // vtable 0x8bb154
public:
    CTaskComplexTurnToFaceEntityOrCoord(CEntity* e, float a, float b);      // 0x695120
    CTaskComplexTurnToFaceEntityOrCoord(CVector* target, float a, float b); // 0x6951a0
    ~CTaskComplexTurnToFaceEntityOrCoord();
    int GetTaskType();
    CTask* Clone(); // 0x696d30
    CTask* CreateNextSubTask(CPed* p);
    CTask* CreateFirstSubTask(CPed* p); // 0x69a970
    CTask* ControlSubTask(CPed* p);     // 0x69aa30
    float ComputeTargetHeading(CEntity* ped);      // 0x695250 the heading towards the entity / coord
    CEntity* m_EntityToFace;                  // +0xc the entity (gta-reversed, by use)
    bool m_bFaceEntity;                     // +0x10 face the entity (else the coord) (gta-reversed, by use)
    char pad_11[3];
    CVector m_CoordsToFace; // +0x14 the coord (gta-reversed, by use)
    float m_fChangeRateMult;   // +0x20 (gta-reversed, by use)
    float m_fMaxHeading;   // +0x24 (gta-reversed, by use)
};

class CTaskComplexUseAttractor : public CTaskComplex { // vtable 0x8b907c
public:
    CTask* Clone(); // 0x659270
    ~CTaskComplexUseAttractor() {}
    CTaskComplexUseAttractor(CPedAttractor*); // 0x654a20
    int GetTaskType();
    CTask* CreateNextSubTask(CPed*);  // 0x654a60
    CTask* CreateFirstSubTask(CPed*); // 0x65b640
    CTask* ControlSubTask(CPed*);     // 0x654b20
    class CPedAttractor* m_attractor;    // +0xc the CPedAttractor
};

class CTaskComplexUseAttractorPartner : public CTaskComplex { // vtable 0x8b9224
public:
    CTask* Clone(); // 0x659600
    ~CTaskComplexUseAttractorPartner() {}
    CTaskComplexUseAttractorPartner(char, const struct CScriptedEffectPair*);
    int GetTaskType();
    CTask* CreateNextSubTask(CPed* p);
    CTask* ControlSubTask(CPed* p);
    CTask* CreateFirstSubTask(CPed*);
    char m_IsLeader; // +0xc (gta-reversed, by use)
    char pad_d[0x3];
    const struct CScriptedEffectPair* m_CurrentFxPair; // +0x10 the script effect pair (gta-reversed m_CurrentFxPair); CreateFirstSubTask reads Effects[m_IsLeader ? 0 : 1].PartnerTask
};

class CTaskComplexUseClosestFreeScriptedAttractor : public CTaskComplex { // vtable 0x8b93c0
public:
    ~CTaskComplexUseClosestFreeScriptedAttractor() TASK_DTOR_BODY // 0x656bd0
        CTaskComplexUseClosestFreeScriptedAttractor(int);         // 0x656ba0
    CTask* Clone();
    int GetTaskType();
    CTask* CreateNextSubTask(CPed* p);
    CTask* CreateFirstSubTask(CPed*);
    CTask* ControlSubTask(CPed* p);
    int field_c; // +0xc
};

class CTaskComplexUseClosestFreeScriptedAttractorRun : public CTaskComplexUseClosestFreeScriptedAttractor { // vtable 0x8a5460
public:
    CTaskComplexUseClosestFreeScriptedAttractorRun() : CTaskComplexUseClosestFreeScriptedAttractor(0) { field_c = 6; } // inline: rebuilt from the copy in Clone
    ~CTaskComplexUseClosestFreeScriptedAttractorRun() {}                                                               // explicit: the deleting dtor stores this vtable, then calls the base dtor
    int GetTaskType();
    CTask* Clone();

public:
};

class CTaskComplexUseClosestFreeScriptedAttractorSprint : public CTaskComplexUseClosestFreeScriptedAttractor { // vtable 0x8a5490
public:
    CTaskComplexUseClosestFreeScriptedAttractorSprint() : CTaskComplexUseClosestFreeScriptedAttractor(0) { field_c = 7; } // inline: rebuilt from the copy in Clone
    ~CTaskComplexUseClosestFreeScriptedAttractorSprint() {}                                                               // explicit: the deleting dtor stores this vtable, then calls the base dtor
    int GetTaskType();
    CTask* Clone();

public:
};

struct C2dEffectAttractor;
class CPedAttractorManager* GetPedAttractorManager();

class CTaskComplexUseEffect : public CTaskComplex { // vtable 0x8b9018 (0x24)
public:
    CTaskComplexUseEffect(C2dEffectAttractor* fx, CEntity* e); // 0x654510
    // defined in the class body in the original (0x654590 is the copy emitted where the vtable is; 0x658e10 / 0x659050 inline it)
    ~CTaskComplexUseEffect() {
        if (m_Ped && m_PedAttractor)
            GetPedAttractorManager()->DeRegisterPed(m_Ped, m_PedAttractor);
        if (m_Entity)
            m_Entity->CleanUpOldReference((&m_Entity));
    }
    CTask* Clone();                              // 0x658cf0
    int GetTaskType();
    bool MakeAbortable(CPed* ped, int prio, CEvent* event); // 0x654610
    CTask* CreateNextSubTask(CPed* ped);                   // 0x654750
    CTask* CreateFirstSubTask(CPed* ped);                  // 0x654790
    CTask* ControlSubTask(CPed* ped);                      // 0x654890
    C2dEffectAttractor* m_2dFx;                   // +0xc the 2d effect (gta-reversed, by use)
    CEntity* m_Entity;                                    // +0x10 its entity (registered) (gta-reversed, by use)
    class CPedAttractor* m_PedAttractor;                        // +0x14 the attractor in use (gta-reversed, by use)
    CPed* m_Ped;                                       // +0x18 the ped (registered) (gta-reversed, by use)
    int m_MoveState;                                         // +0x1c 4 (gta-reversed, by use)
    bool m_bAbort;                                        // +0x20 do not use the attractor again (gta-reversed, by use)
};

class CTaskComplexUseEffectRunning : public CTaskComplexUseEffect { // vtable 0x8b954c
public:
    CTaskComplexUseEffectRunning(C2dEffectAttractor* fx, CEntity* e); // 0x658d80
    ~CTaskComplexUseEffectRunning();                    // 0x658e10
    int GetTaskType();
    CTask* Clone(); // 0x658e90
};

class CTaskComplexUseEffectSprinting : public CTaskComplexUseEffect { // vtable 0x8b957c
public:
    CTaskComplexUseEffectSprinting(C2dEffectAttractor* fx, CEntity* e); // 0x658fc0
    ~CTaskComplexUseEffectSprinting();                    // 0x659050
    int GetTaskType();
    CTask* Clone(); // 0x6590d0
};

class CTaskComplexUseGoggles : public CTaskComplex { // vtable 0x8b944c
public:
    ~CTaskComplexUseGoggles() {}
    CTaskComplexUseGoggles();              // 0x6573f0
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*);
    CTask* CreateNextSubTask(CPed*);
    CTask* CreateFirstSubTask(CPed*);
    CTask* ControlSubTask(CPed*);
};

class CTaskComplexUseMobilePhone : public CTaskComplex { // vtable 0x8b93f0
public:
    ~CTaskComplexUseMobilePhone() {}
    CTaskComplexUseMobilePhone(int time) : m_Duration(time), m_IsAborting(0), m_IsQuitting(0) {} // 0x656d50 // inlined in Clone (out of line copy: 0x656d50, emitted in Tasks/TaskTypes/TaskComplexUseMobilePhone.cpp)
    int GetTaskType();
    CTask* Clone();                                 // 0x6598d0
    void RemovePhoneModel(CPed* ped);                 // 0x656da0
    bool MakeAbortable(CPed* ped, int b, CEvent* ev); // 0x656df0
    CTask* CreateNextSubTask(CPed* ped);             // 0x656f00
    CTask* CreateFirstSubTask(CPed* ped);            // 0x6570e0
    CTask* ControlSubTask(CPed* ped);                // 0x657220
    int m_Duration;                                    // +0xc talk time (ms, < 0: until told) (gta-reversed, by use)
    CTaskTimer m_Timer; // +0x10
    char m_IsAborting; // +0x1c interrupted (gta-reversed, by use)
    char m_IsQuitting; // +0x1d hung up (gta-reversed, by use)
    char pad_1e[2];

public:
    void Stop(CPed* ped); // 0x656ee0  (from Scripts/Brains.cpp)
};
typedef char CTaskComplexUseMobilePhone_size_check[sizeof(CTaskComplexUseMobilePhone) == 0x20 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexUsePairedAttractor : public CTaskComplex { // vtable 0x8b91c4
public:
    CTask* Clone(); // 0x659510
    ~CTaskComplexUsePairedAttractor() {}
    CTaskComplexUsePairedAttractor(CPedAttractor*); // 0x6555d0
    int GetTaskType();
    CTask* CreateNextSubTask(CPed*);
    CTask* CreateFirstSubTask(CPed*);
    CTask* ControlSubTask(CPed*);
    void SeekPartnership(CPed* ped);                       // 0x65bc10 looks for a partner at the effect's slots (gta-reversed, by behaviour)
    CTaskComplex* CreateSubTask(int type, CPed* ped);            // 0x65be70 the sub task of a type
    void ClearPartnership();                                // 0x655650 drops the partner (reference, slot record and flag) (gta-reversed, by behaviour)
    void SetPartnership(CPed* ref, char b, const struct CScriptedEffectPair* c);        // 0x655620 sets the partner (referenced), the we-lead flag and the slot record (gta-reversed, by behaviour)
    CPedAttractor* m_Attractor;                            // +0xc the CPedAttractor (gta-reversed m_Attractor)
    CPed* m_Partner;                                   // +0x10 the partner ped (referenced)
    char we_lead;                                     // +0x14 we lead
    char pad_15[0x3];
    const struct CScriptedEffectPair* field_18; // +0x18 the slot record (+0xc / +0x1c use modes, +0x20 UsePartnerImmediately)
    int slot_index; // +0x1c slot index (0..3)
    int field_20; // +0x20
};

class CTaskComplexUseScriptedAttractor : public CTaskComplex { // vtable 0x8b9254
public:
    CTask* Clone(); // 0x659670
    ~CTaskComplexUseScriptedAttractor() {}
    CTaskComplexUseScriptedAttractor(CPedAttractor*); // 0x655760
    int GetTaskType();
    CTask* CreateNextSubTask(CPed* p);
    CTask* ControlSubTask(CPed* p);
    CTask* CreateFirstSubTask(CPed*);
    class CPedAttractor* m_attractor; // +0xc the attractor (gta-reversed m_attractor, a CPedAttractor&)
public:
};

class CTaskComplexUseScriptedBrain : public CTaskComplex { // vtable 0x8b951c
public:
    CTask* ControlSubTask(CPed* p);               // 0x6580e0
    CTask* CreateFirstSubTask(CPed* p);           // 0x658010
    CTask* CreateNextSubTask(CPed* p);            // 0x657f20
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x657ec0
    CTask* Clone();                              // 0x659b30
    ~CTaskComplexUseScriptedBrain();
    int GetTaskType();
    CTaskComplexUseScriptedBrain(const char* name); // 0x657e10
    char m_aborting;                                   // +0xc set when told to stop (event 0x20 with a 0xe9 task) (gta-reversed, by use)
    char m_Name[11];                               // +0xd the brain's name (gta-reversed, by use)
    CTask* m_currTask;                                  // +0x18
};

class CTaskComplexUseSequence : public CTaskComplex { // vtable 0x8b94c4
public:
    CTaskComplexUseSequence(int seq); // 0x657940 (inlined in Clone 0x6599f0)
    ~CTaskComplexUseSequence();       // 0x65ca60
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    CTask* Clone();                                 // 0x6599f0
    bool MakeAbortable(CPed* ped, int b, CEvent* ev); // 0x65cad0
    CTask* CreateNextSubTask(CPed* ped);             // 0x657990
    CTask* CreateFirstSubTask(CPed* ped);            // 0x6579d0
    void SetProgress(int progress1, int progress2);  // 0x46f460 field_10, nested_progress (name from the Android source: TaskBasic.h, m_iProgress1 / m_iProgress2)
    int m_nSequenceIndex;                                    // +0xc the sequence (index into 0xca5108), -1: none (gta-reversed, by use)
    int field_10;                                   // +0x10 progress
    int nested_progress;                                   // +0x14 progress handed to a nested use-sequence task, -1: none
    int field_18;                                   // +0x18
};
typedef char CTaskComplexUseSequence_size_check[sizeof(CTaskComplexUseSequence) == 0x1c || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexUseSwatRope : public CTaskComplex { // vtable 0x8ba6c4
public:
    CTask* ControlSubTask(CPed* p);               // 0x681b50
    CTask* CreateFirstSubTask(CPed* p);           // 0x681ae0
    CTask* CreateNextSubTask(CPed* p);            // 0x681a20
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x6807a0
    CTask* Clone();                              // 0x680f50
    ~CTaskComplexUseSwatRope();                  // 0x680740
    CTaskComplexUseSwatRope(intptr_t); // 0x680670
    CTaskComplexUseSwatRope(intptr_t a0, CVehicle* heli); // 0x6806d0
    int GetTaskType();
    CTask* CreateSubTask(int type, CPed* ped); // 0x680890
    virtual bool IsInterruptable(void* ped);   // 0x6806b0 (false)
    virtual bool AbortUrgently(void* ped);     // 0x6806c0 (false)
    intptr_t m_nRopeId;                          // +0xc (gta-reversed, by use): a rope (CChain) id, an address or a small number
    float m_fCoorAlongRope;                            // +0x10 (gta-reversed, by use)
    unsigned char m_bIsOnHeli;                    // +0x14 bit 0: field_18 is referenced (gta-reversed, by use)
    char pad_15[0x3];
    CVehicle* m_pHeli; // +0x18 the helicopter
};

class CFire;
class CTaskComplexUseWaterCannon : public CTaskComplex { // vtable 0x8ba6fc
public:
    ~CTaskComplexUseWaterCannon() {}
    CTaskComplexUseWaterCannon(CFire*);
    int GetTaskType();
    CTask* Clone();
    CTask* CreateNextSubTask(CPed*);
    CTask* CreateFirstSubTask(CPed*);
    CTask* ControlSubTask(CPed*);
    bool UpdateFireTruckControl(CPed* ped); // 0x680ab0
    CFire* field_c;              // +0xc the fire
};

class CTaskComplexWaitAtAttractor : public CTaskComplex { // vtable 0x8b904c
public:
    CTask* Clone(); // 0x659200
    ~CTaskComplexWaitAtAttractor() {}
    CTaskComplexWaitAtAttractor(CPedAttractor*, int); // 0x654920
    int GetTaskType();
    CTask* CreateNextSubTask(CPed* p);
    CTask* ControlSubTask(CPed* p);
    CTask* CreateFirstSubTask(CPed*); // 0x654980
    class CPedAttractor* m_attractor;    // +0xc
    int m_slot;                    // +0x10 (gta-reversed, by use)
};

class CTaskComplexWaitForBackup : public CTaskComplex { // vtable 0x8bc0f8
public:
    CTask* CreateFirstSubTask(CPed* p); // 0x6c74d0
    CTask* CreateNextSubTask(CPed* p);  // 0x6c7270
    CTask* Clone();                    // 0x6c6710
    ~CTaskComplexWaitForBackup();
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    CTaskComplexWaitForBackup(CEntity* a, CPed* b, float r); // 0x6c61c0
    CTask* CreateSubTask(int type, CPed* ped);                          // 0x6c62d0
    float m_waitDistance;                                                      // +0xc radius (gta-reversed, by use)
    CEntity* m_aggressor;                                                  // +0x10 (gta-reversed, by use)
    CPed* m_backup;                                                     // +0x14 the backup ped (gta-reversed, by use)
    CTaskTimerData m_timer;                                                    // +0x18 (gta-reversed, by use)
};

class CTaskComplexWaitForBus : public CTaskComplex { // vtable 0x8b90dc
public:
    CTask* Clone(); // 0x659320
    ~CTaskComplexWaitForBus() {}
    CTaskComplexWaitForBus(); // 0x654c80
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    CTask* CreateNextSubTask(CPed*); // 0x654cc0
    CTask* CreateFirstSubTask(CPed*);
    CVehicle* m_BusToWaitFor; // +0xc the bus (m_BusToWaitFor in gta-reversed)
public:
};

class CTaskComplexWaitForDryWeather : public CTaskComplex { // vtable 0x8b90ac
public:
    CTask* Clone(); // 0x6592d0
    ~CTaskComplexWaitForDryWeather() {}
    CTaskComplexWaitForDryWeather(); // 0x654b70
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    CTask* CreateNextSubTask(CPed*);
    CTask* CreateFirstSubTask(CPed*); // 0x654be0
};

class CTaskComplexWaitForPed : public CTaskComplex { // vtable 0x8bb99c
public:
    CTask* ControlSubTask(CPed* p);     // 0x6af970
    CTask* CreateFirstSubTask(CPed* p); // 0x6af8e0
    CTask* Clone();                    // 0x6afe50
    ~CTaskComplexWaitForPed();
    int GetTaskType();
    bool MakeAbortable(CPed* a, int b, CEvent* c);
    CTask* CreateNextSubTask(CPed* p);
    CTaskComplexWaitForPed(CPed* ped, float r, int time, char a); // 0x6af7e0
    CPed* m_WaitForPed;                                                // +0xc (gta-reversed, by use)
    float m_TargetDist;                                                      // +0x10 (gta-reversed, by use)
    int m_Timeout;                                                        // +0x14 (gta-reversed, by use)
    char m_LookAtPed;                                                       // +0x18 (gta-reversed, by use)
    CTaskTimer m_timer;                                                     // +0x1c timer
    int frame_counter; // +0x28 frame counter (0..10)
};
typedef char CTaskComplexWaitForPed_size_check[sizeof(CTaskComplexWaitForPed) == 0x2c || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexWalkAlongsidePed : public CTaskComplex { // vtable 0x8bb96c
public:
    CTask* ControlSubTask(CPed* p);               // 0x6b1bc0
    CTask* CreateFirstSubTask(CPed* p);           // 0x6b2190
    CTask* CreateNextSubTask(CPed* p);            // 0x6b2280
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x6af7b0
    CTask* Clone();                              // 0x6afdc0
    ~CTaskComplexWalkAlongsidePed();
    int GetTaskType();
    CTaskComplexWalkAlongsidePed(CPed* ped, float r);        // 0x6af6d0
    CTask* CreateSubTask(int type, CPed* ped);                 // 0x6b1a60 the sub task of a type (0x2c0 leave car, 0x38b seek the ped, 0xcb stand still)
    CPed* m_TargetPed;                                           // +0xc the ped walked with (gta-reversed, by use)
    float m_GiveUpDist;                                          // +0x10 (gta-reversed, by use)
    CVector field_14;                                        // +0x14
};

class CTaskComplexWalkRoundBuildingAttempt : public CTaskComplex { // vtable 0x8ba444
public:
    CTask* ControlSubTask(CPed* p);                                                                              // 0x67f190
    CTask* CreateFirstSubTask(CPed* p);                                                                          // 0x67afe0
    CTask* CreateNextSubTask(CPed* p);                                                                           // 0x67dd40
    bool MakeAbortable(CPed* a, int b, CEvent* c);                                                                // 0x67afb0
    CTask* Clone();                                                                                             // 0x67c430
    CTaskComplexWalkRoundBuildingAttempt(int moveState, CVector* target, CVector* a, CVector* b, bool headOn); // 0x67ad30; stores byte at +0x48
    CTaskComplexWalkRoundBuildingAttempt(char moveState, CEntity* entity, CVector* offset, CVector* a, CVector* b,
                                         bool headOn); // 0x67ae30
    ~CTaskComplexWalkRoundBuildingAttempt();
    int GetTaskType();
    CTask* CreateSubTask(int type, CPed* ped);       // 0x67b300
    void OffsetAlongDetourDirection(CVector* point); // 0x67b2b0
    void ComputeMoveDir(CPed* ped, CVector* out);       // 0x67b1c0
    void ComputeCrapRoute(CPed* ped);                     // 0x67de80 (gta-reversed, by behaviour)
    void ComputeRoute(CPed* ped);                     // 0x67ed50 (slot 10 while bit 1 is clear)
    struct CPointRoute* m_route;                     // +0xc point route (pool 0xc018c8)
    struct CPointRoute* m_crapRoute;                    // +0x10 point route
    CVector m_targetPos;                                // +0x14 target (position ctor) (gta-reversed, by use)
    CVector m_pos;                                // +0x20 (gta-reversed, by use)
    CVector m_normal;                                // +0x2c flattened (z = 0) and normalised (gta-reversed, by use)
    CEntity* m_targetEntity;                               // +0x38 entity (entity ctor) (gta-reversed, by use)
    CVector m_offset;                                // +0x3c offset from field_38 (gta-reversed, by use)
    char m_moveState;                                   // +0x48 move state (gta-reversed, by use)
    unsigned char m_bIsHeadOnCollision : 1;                    // +0x49 bit 0 head-on (gta-reversed, by use)
    unsigned char field_49_1 : 1;
    unsigned char m_isWalkingAroundEntity : 1; // set by the entity ctor (gta-reversed, by use)
    unsigned char field_49_3 : 1;
    unsigned char field_49_4 : 1;
    unsigned char field_49_5 : 1;
    char field_4a; // +0x4a
};
typedef char CTaskComplexWalkRoundBuildingAttempt_size_check[sizeof(CTaskComplexWalkRoundBuildingAttempt) == 0x4c || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexWalkRoundCar : public CTaskComplex { // vtable 0x8ba414
public:
    CTaskComplexWalkRoundCar(int moveState, CVector* target, CVehicle* car,
                             bool adjustTarget, int side);           // 0x67a7e0
    void SetCar(CVehicle* car, int side);                            // 0x67a8c0; reads only the low byte
    CTask* FollowRoute(CPed* ped);                                   // 0x67a900
    float BuildRoute(CPed* ped);                                     // 0x67ab70
    float BuildUprightRoute(CPed* ped);                              // 0x67d9f0
    float ComputeRoute(CPed* ped);                                    // 0x67ed30
    CTask* ControlSubTask(CPed* p);                                   // 0x67a990
    CTask* CreateFirstSubTask(CPed* p);                               // 0x67f410
    CTask* CreateNextSubTask(CPed* p);                                // 0x67d9b0
    CTask* Clone();                                                  // 0x67c3a0
    ~CTaskComplexWalkRoundCar();
    int GetTaskType();
    bool HasDoor();        // 0x67ad10
    char m_MoveState;          // +0xc (gta-reversed, by use)
    unsigned char field_d; // +0xd
    unsigned char field_e; // +0xe
    char pad_f;
    CVector m_TargetPt;      // +0x10 (gta-reversed, by use)
    CVehicle* m_Veh;    // +0x1c (gta-reversed, by use)
    struct CPointRoute* m_Route; // +0x20
    unsigned field_24;     // +0x24
    unsigned field_28;     // +0x28
    char field_2c;         // +0x2c
    char field_2d;         // +0x2d
    char pad_2e[2];
    CVector m_VehPos; // +0x30 (gta-reversed, by use)
    CVector m_VehMatFwd; // +0x3c (gta-reversed, by use)
    CVector m_VehMatRight; // +0x48 (gta-reversed, by use)
    int m_EnterCarStartTime;     // +0x54 (gta-reversed, by use)
};
typedef char CTaskComplexWalkRoundCar_size_check[sizeof(CTaskComplexWalkRoundCar) == 0x58 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexWalkRoundFire : public CTaskComplex { // vtable 0x8ba504
public:
    CTaskComplexWalkRoundFire(int moveState, CVector* fireCenter, float fireRadius, CVector* destination);
    ~CTaskComplexWalkRoundFire();
    CTask* Clone();
    int GetTaskType();
    CTask* CreateNextSubTask(CPed* p);
    CTask* CreateFirstSubTask(CPed* p);
    CTask* ControlSubTask(CPed* p);
    void FindDetourPoint(CPed* ped, CVector* out);
    int moveState;       // +0xc
    CVector fireCenter;  // +0x10
    float fireRadius;    // +0x1c
    CVector destination; // +0x20
    CVector start;       // +0x2c
public:
};
typedef char CTaskComplexWalkRoundFire_size_check[sizeof(CTaskComplexWalkRoundFire) == 0x38 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexWalkRoundObject : public CTaskComplex { // vtable 0x8ba474
public:
    ~CTaskComplexWalkRoundObject();
    CTaskComplexWalkRoundObject(int, CVector*, CEntity*); // 0x67b6f0
    int GetTaskType();
    CTask* Clone();
    CTask* CreateNextSubTask(CPed*);
    CTask* CreateFirstSubTask(CPed*);
    CTask* ControlSubTask(CPed*);
    void* FollowRoute(CPed* ped);             // 0x67b820
    float BuildRoute(class CPed* ped);        // 0x67b8b0
    void* CreateSubTask(int type, CPed* ped); // 0x67b980
    int m_moveState;                              // +0xc (gta-reversed, by use)
    CVector m_vecTargetPoint;                 // +0x10 the target point (gta-reversed m_targetPoint, by the ctor's copy)
    CEntity* m_object;          // +0x1c
    struct CPointRoute* m_pointRoute; // +0x20
    unsigned timerStart;       // +0x24
    unsigned timerDuration;     // +0x28
    unsigned char timerStarted; // +0x2c
    unsigned char timerReset;   // +0x2d
    char pad_2e[2];
    CVector obstaclePosition; // +0x30
    CVector obstacleForward;  // +0x3c
    CVector obstacleRight;    // +0x48
};
typedef char CTaskComplexWalkRoundObject_size_check[sizeof(CTaskComplexWalkRoundObject) == 0x54 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexWanderFlee : public CTaskComplexWander { // vtable 0x8ba7c4
public:
    CTaskComplexWanderFlee(int a0, unsigned char a1) : CTaskComplexWander(a0, a1, 0, 0.5f) {} // inline: rebuilt from the copy in Clone
    ~CTaskComplexWanderFlee() {}                                                              // ??_G 0x6850b0 stores the vtable
    int GetWanderType();                                                                      // 0x682f00
    void ScanForStuff(CPed* ped);                                                             // 0x682f10
    CTask* ControlSubTask(CPed*);
    CTask* Clone();
};

class CTaskComplexWanderMedic : public CTaskComplexWander { // vtable 0x8ba59c
public:
    CTaskComplexWanderMedic(int a0, unsigned char a1, unsigned char a2) : CTaskComplexWander(a0, a1, a2, 0.5f) {} // 0x67f9a0 (out-of-line copy)
    ~CTaskComplexWanderMedic() {}                                                                                 // ??_G 0x67fa70
    CTask* Clone();                                                                                               // 0x67f9e0
    int GetWanderType();                                                                                          // 0x67fa50
    void ScanForStuff(CPed* ped);                                                                                 // 0x67fa60
};

class CTaskComplexWanderGang : public CTaskComplexWander { // vtable 0x8bb2bc
public:
    CTaskComplexWanderGang(int moveState, unsigned char dir, int time, bool b, float r); // 0x699640
    CTask* Clone();                                                                      // 0x69bbf0
    int GetWanderType();                                                                 // 0x6996b0
    void ScanForStuff(CPed* ped);                                                        // 0x6996c0
    bool HasWanderTimerExpired();                                                                  // 0x6937d0 the +0x28 timer ran out (ecx is this task; was declared on CWanderView)
    CTaskTimer m_timer;                                                                     // +0x28 timer
    int m_NextScanTime; // +0x34 (gta-reversed, by use)
};

class CTaskComplexWanderStandard : public CTaskComplexWander { // vtable 0x8a3ab4
public:
    CTask* Clone();                                    // 0x493e20
    int GetWanderType();                               // 0x493ec0
    void ScanForStuff(CPed* ped);                      // 0x69d0f0
    CTaskComplexWanderStandard(int a, char b, char c); // 0x493dd0
    void SetMinNextScanTime(unsigned t);                      // 0x694980 sets field_34 (min next scan time)
    void UpdateWander(CPed* ped);                      // the body of ScanForStuff (0x69d0f0), also run by the prostitute's (0x69d240)
    bool LookForGangMembers(CPed* ped);                       // 0x69a0a0 (gta-reversed, by behaviour)
    bool LookForChatPartners(CPed* ped);                       // 0x699d60 (gta-reversed, by behaviour)
    bool LookForSexyCars(CPed* ped);                       // 0x6947c0 (gta-reversed, by behaviour)
    void SetNextMinScanTime(CPed* ped);                       // 0x694740 (gta-reversed, by behaviour)
    bool WillChat(CPed* a, CPed* b);                // 0x6946c0 (gta-reversed, by behaviour)
    ~CTaskComplexWanderStandard() {}                   // 0x493ed0 (deleting)
    CTaskTimer field_28;                               // +0x28 scan timer (start, length, set, reset; gta-reversed m_TaskTimer)
    unsigned min_next_scan_time;                                 // +0x34 min next scan time (m_MinNextScanTimeMs)
};
typedef char CTaskComplexWanderStandard_size_check[sizeof(CTaskComplexWanderStandard) == 0x38 || sizeof(void*) != 4 ? 1 : -1]; // Clone allocates 0x38

class CTaskComplexWanderCriminal : public CTaskComplexWander { // vtable 0x8a3af4
public:
    CTask* Clone();                                    // 0x493f50
    int GetWanderType();                               // 0x493ff0
    void ScanForStuff(CPed* ped);                      // 0x69a340
    void LookForCarsToSteal(CPed* ped);                       // 0x694d80 (gta-reversed, by behaviour)
    CTaskComplexWanderCriminal(int a, char b, char c); // 0x493f00
    ~CTaskComplexWanderCriminal() {}                   // 0x494000 (deleting)
    CTaskTimer field_28;                               // +0x28 scan timer (start, length, set, reset; gta-reversed m_TaskTimer)
    unsigned min_next_scan_time;                                 // +0x34 min next scan time (m_MinNextScanTimeMs)
};
typedef char CTaskComplexWanderCriminal_size_check[sizeof(CTaskComplexWanderCriminal) == 0x38 || sizeof(void*) != 4 ? 1 : -1]; // Clone allocates 0x38

class CTaskComplexWanderProstitute : public CTaskComplexWanderStandard { // vtable 0x8bb32c (0x3c)
public:
    __declspec(noinline) CTaskComplexWanderProstitute(int moveState, unsigned char dir, bool b); // 0x69d180 (Clone calls it)
    CTask* CreateFirstSubTask(CPed*);
    CTask* Clone(); // 0x69ec70
    int GetWanderType();            // 0x69d1f0
    void ScanForStuff(CPed* ped);   // 0x69d240
    unsigned next_scan;              // +0x38 next scan for passing drivers
};

class CTaskGangHasslePed : public CTaskComplex { // vtable 0x8bab54
public:
    CTaskGangHasslePed(CPed* target, int mode, int minTime, int maxTime); // 0x688710
    CTask* ControlSubTask(CPed* p);     // 0x688820
    CTask* CreateFirstSubTask(CPed* p); // 0x68d020
    CTask* CreateNextSubTask(CPed* p);  // 0x68cf60
    CTask* Clone();                    // 0x68aa30
    ~CTaskGangHasslePed(); // 0x6887a0
    int GetTaskType();
    CPed* m_PedToHassle; // +0xc (gta-reversed, by use)
    int mode;             // +0x10
    int minTime;          // +0x14
    int maxTime;          // +0x18
    char anim_block;        // +0x1c animation block reference held
    CTaskTimer m_timer;   // +0x20 timer
public:
};
typedef char CTaskGangHasslePed_size_check[sizeof(CTaskGangHasslePed) == 0x2c || sizeof(void*) != 4 ? 1 : -1];

class CTaskGangHassleVehicle : public CTaskComplex { // vtable 0x8bab24
public:
    CTaskGangHassleVehicle(CVehicle* veh, int unused, char a, float r1, float r2); // 0x6882d0
    ~CTaskGangHassleVehicle();                                                        // 0x688370
    CTask* Clone();                                                                   // 0x688410
    int GetTaskType();
    CTask* CreateNextSubTask(CPed* p);  // 0x6884c0
    CTask* CreateFirstSubTask(CPed* p); // 0x68dea0
    CTask* ControlSubTask(CPed* p);     // 0x68c370
    void CalcTargetOffset();                // 0x68cdc0 (after a seat was taken) (gta-reversed, by behaviour)
    float GetTargetHeading(CPed* ped); // 0x688620 the heading towards the vehicle's right / left / front / back by field_14 (name from gta-reversed)
    char pad_c[0x4];
    CVehicle* m_Vehicle; // +0x10 the vehicle (gta-reversed, by use)
    int m_nHasslePosId;          // +0x14 seat taken in it (-1 none) (gta-reversed, by use)
    char field_18;         // +0x18
    char pad_19[3];
    float field_1c;   // +0x1c
    float m_fOffsetX;   // +0x20 (gta-reversed, by use)
    CVector tracked_offset; // +0x24 offset tracked
    char m_bRemoveAnim;    // +0x30 the gangs anim block referenced (gta-reversed, by use)
    char field_31;    // +0x31 state
    char pad_32[2];
    CPed* field_34; // +0x34 the vehicle's driver
    CTaskTimer m_timer; // +0x38 timer (gta-reversed, by use)
};
typedef char CTaskGangHassleVehicle_size_check[sizeof(CTaskGangHassleVehicle) == 0x44 || sizeof(void*) != 4 ? 1 : -1];

class CTaskGoToVehicleAndLean : public CTaskComplex { // vtable 0x8bac2c
public:
    CTask* ControlSubTask(CPed* p);               // 0x68e170
    CTask* CreateFirstSubTask(CPed* p);           // 0x68e030
    CTask* CreateNextSubTask(CPed* p);            // 0x68d3a0
    bool MakeAbortable(CPed* a, int b, CEvent* c); // 0x68d300
    CTask* Clone();                              // 0x68ab70
    ~CTaskGoToVehicleAndLean();
    int GetTaskType();
    CTaskGoToVehicleAndLean(CVehicle* veh, int a); // 0x6896d0
    void DoTidyUp(CPed* ped);                      // 0x6897c0 frees the vehicle's lean flag, aborts the sub task (gta-reversed, by behaviour)
    CVector CalcTargetPos(CPed* ped);                   // 0x68d5b0 the lean position beside the vehicle (sets field_15) (gta-reversed, by behaviour)
    CVehicle* m_Vehicle;                             // +0xc the vehicle
    int m_LeanAnimDurationInMs;                                     // +0x10 (gta-reversed, by use)
    char anim_block;                                    // +0x14 gangs anim block referenced
    char field_15;                                    // +0x15 side (1: the bounding box max x)
    char pad_16[0x2];
    CVector lean_pos; // +0x18 lean position
public:
};

struct InteriorGroup_c;
class CTaskInteriorBeInHouse : public CTaskComplex { // vtable 0x8bb3c8
public:
    ~CTaskInteriorBeInHouse() {}
    CTaskInteriorBeInHouse(InteriorGroup_c*);
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    CTask* Clone();
    CTask* CreateNextSubTask(CPed*);  // 0x6a1670
    CTask* CreateFirstSubTask(CPed*); // 0x6a1700
    __declspec(noinline) void PickInteriorInfo(CPed* ped, int* out); // 0x6a03e0 picks an interior info (+0x14) and its slot (+0x10) from the group at +0xc
    struct InteriorGroup_c* m_IntGrp; // +0xc
    class Interior_c* m_Int;      // +0x10 the interior (slot out-parameter of InteriorGroup_c::FindInteriorInfo)
    InteriorInfo_t* m_IntInfo;        // +0x14 the interior info (entry out-parameter of FindInteriorInfo)
};

class CTaskInteriorBeInOffice : public CTaskComplex { // vtable 0x8bb404
public:
    ~CTaskInteriorBeInOffice() {}
    CTaskInteriorBeInOffice(struct InteriorGroup_c*);
    int GetTaskType();
    CTask* ControlSubTask(CPed* p);
    CTask* Clone();
    CTask* CreateNextSubTask(CPed*);  // 0x6a17b0
    CTask* CreateFirstSubTask(CPed*); // 0x6a1840
    void GetInfoForPedToUse(int* out);      // 0x6a0640 (gta-reversed, by behaviour)
    struct InteriorGroup_c* m_IntGrp; // +0xc the interior group (gta-reversed m_IntGrp)
    class Interior_c* m_CurrInt;      // +0x10 the interior (gta-reversed m_CurrInt; slot out-parameter of FindInteriorInfo)
    InteriorInfo_t* m_CurrIntInfo;        // +0x14 the interior info (gta-reversed m_CurrIntInfo; entry out-parameter of FindInteriorInfo)
};

class CTaskInteriorBeInShop : public CTaskComplexWander { // vtable 0x8bb434
public:
    CTaskInteriorBeInShop(InteriorGroup_c*);   // 0x6a0730
    ~CTaskInteriorBeInShop() {}   // 0x6a18c0 deleting dtor
    CTask* Clone();               // 0x6a07e0
    int GetWanderType();          // 0x6a07b0
    void ScanForStuff(CPed* ped); // 0x6a0840 (not written yet)
    struct InteriorGroup_c* m_CurrIntGrp; // +0x28
    struct InteriorInfo_t* m_CurrIntInfo;  // +0x2c
    unsigned char m_bScanForStuff;      // +0x30 (gta-reversed, by use)
    int GetTaskType();
};

class Interior_c;
class CTaskInteriorGoToInfo : public CTaskComplex { // vtable 0x8bb4b4
public:
    ~CTaskInteriorGoToInfo() {}
    CTaskInteriorGoToInfo(InteriorInfo_t*, Interior_c*, char);
    int GetTaskType();
    CTask* Clone();
    CTask* CreateNextSubTask(CPed*);  // 0x6a0c10
    CTask* CreateFirstSubTask(CPed*); // 0x6a1ad0
    CTask* ControlSubTask(CPed*);
    InteriorInfo_t* m_IntInfo; // +0xc the interior info (gta-reversed m_IntInfo)
    class Interior_c* m_Int;  // +0x10 the interior (gta-reversed m_Int)
    char m_bDoInstantly; // +0x14 (gta-reversed, by use)
};

class CTaskInteriorShopKeeper : public CTaskComplex { // vtable 0x8bb484
public:
    CTask* ControlSubTask(CPed* p);     // 0x6a0ac0
    CTask* CreateFirstSubTask(CPed* p); // 0x6a19a0
    CTask* CreateNextSubTask(CPed* p);  // 0x6a1930
    CTask* Clone();                    // 0x6a0a30
    ~CTaskInteriorShopKeeper() { // inlined in the deleting destructor 0x6a18f0
        if (m_IntInfo)
            m_IntInfo->inUse = false;
    }
    CTaskInteriorShopKeeper(struct InteriorGroup_c*, char);
    int GetTaskType();
    char field_c; // +0xc
    char pad_d[0x3];
    struct InteriorGroup_c* field_10;  // +0x10 the group (CreateFirstSubTask calls FindInteriorInfo on it)
    char m_bIsSetup; // +0x14 (gta-reversed, by use)
    char pad_15[0x3];
    InteriorInfo_t* m_IntInfo; // +0x18
    class Interior_c* m_Int; // +0x1c
};

class CTaskInteriorUseInfo : public CTaskComplex { // vtable 0x8bb4e4
public:
    CTaskInteriorUseInfo(InteriorInfo_t* a0, Interior_c* a1, int a2, char a3) {
        field_c = a0;
        field_10 = a1;
        field_14 = a2;
        m_DoInstantly = a3;
    } // inline: rebuilt from the copy in Clone; the out-of-line copy is 0x6a0e00 (emitted in Tasks/TaskTypes/TaskInterior.cpp)
    ~CTaskInteriorUseInfo() { // inlined in the deleting destructor 0x6a1d10
        if (field_c)
            field_c->inUse = false;
    }
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(CPed*, int, CEvent*); // 0x6a0ee0
    CTask* CreateNextSubTask(CPed*);        // 0x6a1d50
    CTask* CreateFirstSubTask(CPed*);       // 0x6a0f20
    CTask* ControlSubTask(CPed*);           // 0x6a0fd0
    InteriorInfo_t* field_c;                           // +0xc
    Interior_c* field_10;                          // +0x10
    int field_14;                          // +0x14
    char m_DoInstantly;                         // +0x18 (gta-reversed, by use)
public:
};
extern CTaskComplexSequence gSequences[0x40]; // 0xca5108 (defined in Tasks/TaskTypes/TaskComplexUseMobilePhone.cpp)
