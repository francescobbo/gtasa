#pragma once
// Task classes derived from CTaskComplex (RTTI names; vtable addresses in comments).
// One declaration per class, unified from the per-unit declarations of the bulk lifters
// (tools/lowhang). Members are only what matched code proves; slot names: see the base headers.
#include "Task.h"
#include "Entity.h"
#include "Vehicle.h"
#include "Ped.h"
#include "Vector.h"
#include "Timer.h"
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
class CVehicle;
struct CListEntry_515;
class CEntity;

class CTaskComplexArrestPed : public CTaskComplex { // vtable 0x8bbc9c
public:
    CTaskComplexArrestPed(CPed* ped);            // 0x6b8bb0
    void Ctor_6b8bb0(void* ped);                 // 0x6b8bb0, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    void* ControlSubTask(void* p);               // 0x6ba470
    void* CreateFirstSubTask(void* p);           // 0x6be720
    void* CreateNextSubTask(void* p);            // 0x6be070
    unsigned int Func_6ba090(int type, int other); // 0x6ba090 builds the subtask of a type
    bool MakeAbortable(void* a, int b, void* c); // 0x6b8c80
    CTask* Clone();                              // 0x6b9df0
    ~CTaskComplexArrestPed();
    int GetTaskType();
    char pad_c[0x4];
    CPed* field_10; // +0x10
    char pad_14[0xc];
    int field_20; // +0x20 (set to 0 by the ctor 0x6b8bb0)
};

class CTaskComplexAttractorPartnerWait : public CTaskComplex { // vtable 0x8b91f4
public:
    CTask* Clone(); // 0x659590
    ~CTaskComplexAttractorPartnerWait() {}
    CTaskComplexAttractorPartnerWait(char, int);
    int GetTaskType();
    void* CreateNextSubTask(void* p);
    void* ControlSubTask(void* p);
    void* CreateFirstSubTask(void*);
    char field_c; // +0xc
    char pad_d[0x3];
    int field_10; // +0x10
};

class CTaskComplexAvoidEntity : public CTaskComplex { // vtable 0x8bb0b4
public:
    ~CTaskComplexAvoidEntity();
    CTaskComplexAvoidEntity(int, int, int*); // 0x6941c0 (move state, entity, target)
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(void*, int, void*);
    void* CreateNextSubTask(void*);
    void* CreateFirstSubTask(void*);
    void* ControlSubTask(void*);
    void Func_6942d0(class CPed* ped);                  // 0x6942d0 the ped looks at a point beyond the target
    void Func_6944b0(class CPed* ped);                  // 0x6944b0 that look aborted
    void Func_6997f0(void* sphere, CEntity** entities); // 0x6997f0 the sphere round up to 16 entities
    void Func_699cb0(class CPed* ped, void* sphere);    // 0x699cb0 the sphere round the entity, at the ped's z
    void Func_699d20(class CPed* ped);                  // 0x699d20
    int field_c;                                        // +0xc the entity (referenced)
    int field_10;                                       // +0x10 move state
    CVector field_14;                                   // +0x14 the ped's position at the start
    int field_20;                                       // +0x20 target (a CVector)
    float field_24;                                     // +0x24
    float field_28;                                     // +0x28
    CVector field_2c;                                   // +0x2c the detour point
    CVector field_38;                                   // +0x38
    unsigned field_44;                                  // +0x44 timer start
    unsigned field_48;                                  // +0x48 timer length
    short field_4c;                                     // +0x4c timer set / reset
    char pad_4e[2];
    unsigned char field_50; // +0x50 flag 1: looking
    char pad_51[2];
    char field_53; // +0x53
};

class CTaskComplexAvoidOtherPedWhileWandering : public CTaskComplex { // vtable 0x8bb06c
public:
    CTaskComplexAvoidOtherPedWhileWandering(CPed* ped, CVector* target, int moveState); // 0x6939c0
    ~CTaskComplexAvoidOtherPedWhileWandering();
    CTask* Clone(); // 0x696b30
    int GetTaskType();
    bool MakeAbortable(void* a, int b, void* c);                           // 0x693b10
    void* CreateNextSubTask(void* p);                                      // 0x693b70
    void* CreateFirstSubTask(void* p);                                     // 0x69f880
    void* ControlSubTask(void* p);                                         // 0x69cc20
    void Func_693ad0(CPed* ped);                                           // 0x693ad0 ends its look-at
    void Func_693fe0(CPed* ped);                                           // 0x693fe0 starts a look-at towards the target
    void Func_693bd0(void* sphere, CPed** peds);                           // 0x693bd0 the sphere round the peds
    void Func_693f50(void* e, void* sphere);                               // 0x693f50 the sphere at the entity's height, then the clip test
    bool Func_69c9c0(CPed* ped, void* sphere, CPed** cands, CPed** group); // 0x69c9c0
    void Func_69ca60(CPed* ped, void* sphere);                             // 0x69ca60 the sphere round the peds in the way
    bool Func_69cb80(CPed* ped);                                           // 0x69cb80 a way round them (into field_28)
    CPed* field_c;                                                         // +0xc the ped to avoid
    CVector field_10;                                                      // +0x10 the ped's position when the avoiding started
    CVector field_1c;                                                      // +0x1c the target
    CVector field_28;                                                      // +0x28 (the target again)
    CVector field_34;                                                      // +0x34
    int field_40;                                                          // +0x40
    int field_44;                                                          // +0x44
    short field_48;                                                        // +0x48
    char pad_4a[2];
    int field_4c;   // +0x4c
    int field_50;   // +0x50
    short field_54; // +0x54
    char pad_56[2];
    int field_58;           // +0x58 move state
    unsigned char field_5c; // +0x5c flags (low 3 bits cleared by the ctor)
};

class CTaskComplexWander : public CTaskComplex { // vtable 0x8bb02c
public:
    CTaskComplexWander(int, char, char, float); // 0x699480
    ~CTaskComplexWander();                      // 0x693530
    int GetTaskType();
    CTask* Clone();
    void* CreateNextSubTask(void*);  // 0x69f210
    void* CreateFirstSubTask(void*); // 0x69f0e0
    void* ControlSubTask(void*);     // 0x69feb0
    virtual int GetWanderType() = 0; // a per-class constant (WanderFlee 0x682f00: 6)
    virtual void ScanForStuff(void* ped) = 0;
    virtual void UpdateDir(void* ped);                                                                              // 0x6935b0 may turn the wander direction at a node
    virtual void UpdatePathNodes(void* ped, unsigned char dir, int* prevNode, int* curNode, unsigned char* outDir); // 0x6936e0
    void Func_693560(CTaskComplexWander* other);                                                                    // 0x693560 takes over the other's nodes and direction
    int Func_693740();                                                                                              // 0x693740 1 when the last and the next node are both set and differ
    void Func_693780(CPed* ped, CVector* out, int* node);                                                           // 0x693780 the point at the node, 1 above (this unused)
    float Func_693810(CPed* ped);                                                                                   // 0x693810 the smaller squared distance from the ped to the last and the next node
    __declspec(noinline) bool Func_69c8e0(CPed* ped, int* node);                                                    // 0x69c8e0
    float Func_6995b0(CPed* ped);                                                                                   // 0x6995b0 the heading to the node
    CTask* Func_69c650(CPed* ped, int type);                                                                        // 0x69c650 a sub task of that type
    int Func_699510(CVector* p, CEntity* e);                                                                        // 0x699510
    void Func_69f7d0(CPed* ped);                                                                                    // 0x69f7d0

    // The unions alias one slot under the names the units use (different access widths, same offsets).
    int field_c; // +0xc move state (gta-reversed m_nMoveState)
    union {
        unsigned char field_10;
        unsigned char dir;
    }; // +0x10 direction (m_nDir)
    char pad_11[3];
    float field_14; // +0x14 target radius (m_fTargetRadius)
    union {
        int lastNode;
        unsigned short field_18;
    }; // +0x18 last node (m_LastNode; two shorts)
    union {
        int node;
        unsigned short field_1c;
    }; // +0x1c next node (m_NextNode; 0xffff: none)
    int field_20; // +0x20 last UpdateDir frame (m_nLastUpdateDirFrameCount)
    union {
        unsigned char field_24;
        unsigned char flags;
    }; // +0x24 bit0 wander sensibly, bit1 new dir, bit2 new nodes, bit3 all nodes blocked
    char pad_25[3];
};
typedef char CTaskComplexWander_size_check[sizeof(CTaskComplexWander) == 0x28 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexWanderCop : public CTaskComplexWander { // vtable 0x8a3584
public:
    CTaskComplexWanderCop(int moveState, unsigned char dir);
    ~CTaskComplexWanderCop() {
        if (field_28) delete field_28;
    }
    CTask* Clone();                      // 0x4656c0
    void* CreateNextSubTask(void* ped);  // 0x69fab0
    void* CreateFirstSubTask(void* ped); // 0x69f9a0
    void* ControlSubTask(void* ped);     // 0x6a0090
    int GetWanderType();                 // 0x465760
    void ScanForStuff(void* ped);        // 0x69a2a0
    int Func_694990(CPed* ped);          // 0x694990
    void Func_6949f0(CPed* ped);         // 0x6949f0
    void Func_694af0(CPed* ped);         // 0x694af0
    bool Func_694b60(CPed* ped);         // 0x694b60

    CTask* field_28; // +0x28, owned
    CTimer field_2c; // +0x2c scan timer (start, length, set, reset; +0x2c-+0x35); +0x44-+0x4d look like another
    unsigned field_38; // +0x38 nothing before this time
    int field_3c;    // +0x3c
    int field_40;    // +0x40
    int field_44;    // +0x44
    int field_48;    // +0x48
    char field_4c;   // +0x4c
    char field_4d;   // +0x4d
};
typedef char CTaskComplexWanderCop_size_check[sizeof(CTaskComplexWanderCop) == 0x50 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexBeCop : public CTaskComplexWanderCop { // vtable 0x8a3cec
public:
    CTaskComplexBeCop(int moveState, unsigned char dir, CTask* sub); // 0x49f280 (sub: owned, field_28)
    void* Ctor_49f280(int moveState, unsigned char dir, void* sub);  // 0x49f280, the constructor called as a member on raw memory (returns this)
    CTask* Clone();                                                  // 0x49f350
    int GetTaskType();
};

class CTaskComplexBeInCouple : public CTaskComplex { // vtable 0x8bb9cc
public:
    void* ControlSubTask(void* p);                                                 // 0x6b1230
    void* CreateFirstSubTask(void* p);                                             // 0x6afca0
    void* CreateNextSubTask(void* p);                                              // 0x6b10c0
    bool MakeAbortable(void* a, int b, void* c);                                   // 0x6b1000
    CTask* Clone();                                                                // 0x6aff00
    CTaskComplexBeInCouple(CPed* partner, char a, char b, char c, float r); // 0x6afbb0
    void Func_6afcb0(CPed* ped);                                            // 0x6afcb0 the IK chains 0 and 1 stopped (250 ms)
    int Func_6afd10(CPed* ped);                                             // 0x6afd10 the ped's side of the partner: 1 right (or on the line), 2 left
    ~CTaskComplexBeInCouple();
    int GetTaskType();
    char pad_c[0x4];
    CPed* field_10;                    // +0x10 the partner
    char field_14, field_15, field_16; // +0x14 (see 0x6b1230)
    char pad_17;
    float field_18; // +0x18
    char field_1c;  // +0x1c
};
typedef char CTaskComplexBeInCouple_size_check[sizeof(CTaskComplexBeInCouple) == 0x20 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexBeInGroup : public CTaskComplex { // vtable 0x8b9194
public:
    ~CTaskComplexBeInGroup() {}
    CTaskComplexBeInGroup(int, char);
    int GetTaskType();
    CTask* Clone();                              // 0x659490
    bool MakeAbortable(void* a, int b, void* c); // 0x6552b0
    void* CreateNextSubTask(void* p);            // 0x655340
    void* CreateFirstSubTask(void* p);           // 0x6553b0
    void Func_6554d0(void*);                     // 0x6554d0
    void* Func_655420(void*);                    // 0x655420
    void* ControlSubTask(void*);
    int field_c;   // +0xc
    char field_10; // +0x10
    char pad_11[0x3];
    int field_14; // +0x14
    int field_18; // +0x18
    int field_1c; // +0x1c
    int field_20; // +0x20
    int field_24; // +0x24
};

class CTaskComplexBeStill : public CTaskComplex { // vtable 0x8b746c
public:
    CTaskComplexBeStill();
    ~CTaskComplexBeStill() {}
    int GetTaskType();
    CTask* Clone();
    void* CreateNextSubTask(void*);
    void* CreateFirstSubTask(void*); // 0x651b40
    void* ControlSubTask(void* p);
};

class CTaskComplexCarDrive : public CTaskComplex { // vtable 0x8b993c
public:
    CTaskComplexCarDrive() {}
    CTaskComplexCarDrive(CVehicle* veh, float speed, int a, int style); // 0x660150
    CTaskComplexCarDrive(CVehicle* veh);                              // 0x6601d0 (speed 0, -1, style 0)
    ~CTaskComplexCarDrive();                                               // 0x660240 (fields at +0xc.., see CTaskComplexCarDriveWander)
    CTask* Clone();                                                        // 0x661970
    int GetTaskType();
    void* CreateNextSubTask(void*);                       // 0x669c50
    void* CreateFirstSubTask(void*);                      // 0x669f60
    void* ControlSubTask(void*);                          // 0x66a0a0
    virtual void SetUpCar();                              // 0x6602e0 saves the vehicle's driving bytes (+0x1d..+0x1f, +0x20 = 1)
    virtual void* CreateSubTaskCannotGetInCar(void* ped); // 0x667990 (0)
    virtual void* Drive(void* ped);                       // 0x6602d0 field_8
    CTask* Func_667710(int type, class CPed* ped);        // 0x667710 the subtask for a task type
    CVehicle* field_c;                                    // +0xc the vehicle (gta-reversed m_Veh, paired by offset)
    float field_10;                                       // +0x10 speed
    int field_14;                                         // +0x14 -1
    int field_18;                                         // +0x18
    char field_1c;                                        // +0x1c 1
    unsigned char field_1d, field_1e, field_1f;           // +0x1d vehicle bytes +0x3b9, +0x3ba, +0x3d0 (saved)
    char field_20;                                        // +0x20 the bytes were saved
    char pad_21[3];
};
typedef char CTaskComplexCarDrive_size_check[sizeof(CTaskComplexCarDrive) == 0x24 || sizeof(void*) != 4 ? 1 : -1]; // Clone 0x661970 allocates 0x24

class CTaskComplexCarDriveMission : public CTaskComplexCarDrive { // vtable 0x8b99b4
public:
    CTaskComplexCarDriveMission(int, int, int, int, float);    // 0x6604a0 (veh, target +0x24, mission +0x28, style, speed)
    void Ctor_6604a0(void* veh, int a, int b, int c, float d); // 0x6604a0, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    ~CTaskComplexCarDriveMission();                            // 0x660550
    CTask* Clone();                                            // 0x661ac0
    int GetTaskType();
    void SetUpCar();   // 0x6605b0
    CEntity* field_24; // +0x24 target
    int field_28;      // +0x28 mission
};
typedef char CTaskComplexCarDriveMission_size_check[sizeof(CTaskComplexCarDriveMission) == 0x2c || sizeof(void*) != 4 ? 1 : -1]; // Clone 0x661ac0 allocates 0x2c

class CTaskComplexCarDriveMissionFleeScene : public CTaskComplexCarDriveMission { // vtable 0x8a54c0
public:
    CTaskComplexCarDriveMissionFleeScene(int a0) : CTaskComplexCarDriveMission(a0, 0, 1, 2, 40.0f) {} // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    CTask* Clone();
};

class CTaskComplexCarDriveMissionKillPed : public CTaskComplexCarDriveMission { // vtable 0x8a54fc
public:
    CTaskComplexCarDriveMissionKillPed(int a0, int a1) : CTaskComplexCarDriveMission(a0, a1, 54, 3, 40.0f) {} // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    CTask* Clone();
};

class CTaskComplexCarDriveWander : public CTaskComplexCarDrive { // vtable 0x8b9978 (0x24 bytes)
public:
    CTaskComplexCarDriveWander(CVehicle* veh, int style, float speed); // 0x660310
    void Ctor_660310(void* veh, int style, float speed);                  // 0x660310, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    ~CTaskComplexCarDriveWander() {}
    CTask* Clone(); // 0x661a20
    int GetTaskType();
    void SetUpCar();                              // 0x6603b0
    void* CreateSubTaskCannotGetInCar(void* ped); // 0x6679d0 the ped type's wander task (0x69ece0)
};
typedef char CTaskComplexCarDriveWander_size_check[sizeof(CTaskComplexCarDriveWander) == 0x24 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexCarSlowBeDraggedOut : public CTaskComplex { // vtable 0x8b9ffc
public:
    CTaskComplexCarSlowBeDraggedOut(CVehicle* a0, int a1, char a2); // 0x66d570 (0x1c)
    ~CTaskComplexCarSlowBeDraggedOut();                                // 0x6724d0 (deleting 0x674920)
    int GetTaskType();
    void* ControlSubTask(void* p);
    CTask* Clone();
    bool MakeAbortable(void*, int, void*); // 0x672550
    void* CreateNextSubTask(void*);        // 0x6727d0
    void* CreateFirstSubTask(void*);       // 0x6728f0
    void Func_66d600(CPed* ped);           // 0x66d600 a new drive target (+0x18) for the door
    void Func_66d680(CPed* ped);           // 0x66d680 the vehicle's status for the driver's door
    void Func_66d6d0(CPed* ped);           // 0x66d6d0 the ped's heading applied, state 0
    void* CreateSubTask_672630(int type);  // 0x672630
    CVehicle* field_c;                 // +0xc
    int field_10;                          // +0x10
    char field_14;                         // +0x14
    char pad_15[0x3];
    struct CDriveTargetDtor* field_18; // +0x18 a 0x1c drive target (0x676300), deleted by the dtor
};

class CTaskComplexCarSlowBeDraggedOutAndStandUp : public CTaskComplex { // vtable 0x8ba02c
public:
    CTaskComplexCarSlowBeDraggedOutAndStandUp(CVehicle* veh, int door); // 0x66d760
    void* CreateFirstSubTask(void* p);                                     // 0x66db50
    void* CreateNextSubTask(void* p);                                      // 0x66da30
    bool MakeAbortable(void* a, int b, void* c);                           // 0x66d830
    CTask* Clone();                                                        // 0x66f690
    ~CTaskComplexCarSlowBeDraggedOutAndStandUp();
    int GetTaskType();
    void* ControlSubTask(void* p);
    void* CreateSubTask_66d860(int type, CPed* ped); // 0x66d860
    CVehicle* field_c;                     // +0xc
    int field_10;                                    // +0x10 door
};

class CTaskComplexChat : public CTaskComplex { // vtable 0x8bb93c
public:
    void* ControlSubTask(void* p);                                         // 0x6af4f0
    void* CreateFirstSubTask(void* p);                                     // 0x6af270
    CTask* Clone();                                                        // 0x6af1b0
    CTaskComplexChat(char first, CPed* partner, int a, short line); // 0x6af0c0
    ~CTaskComplexChat();
    int GetTaskType();
    void* CreateNextSubTask(void* p);
    char field_c; // +0xc this ped speaks (else a stand still)
    char pad_d[3];
    CPed* field_10; // +0x10 the partner
    int field_14;          // +0x14 (the partner task's +0x5b)
    short field_18;        // +0x18 speech line (-1 none)
    char field_1a;         // +0x1a done
    char pad_1b;
    int field_1c; // +0x1c frames since silent
};
typedef char CTaskComplexChat_size_check[sizeof(CTaskComplexChat) == 0x20 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexJump : public CTaskComplex { // vtable 0x8bb7bc
public:
    bool MakeAbortable(void* a, int b, void* c); // 0x6a57b0
    ~CTaskComplexJump() TASK_DTOR_BODY           // 0x6a57a0
        CTaskComplexJump(int);                   // 0x6a5760
    CTask* Clone();
    int GetTaskType();
    void* CreateNextSubTask(void*); // 0x6abbb0
    void* CreateFirstSubTask(void*);
    void* ControlSubTask(void*);
    void* CreateSubTask(int type, void* ped); // 0x6a96e0 (non-virtual; called from CreateNextSubTask)
    int field_c;                              // +0xc
    char field_10;                            // +0x10
    char pad_11[0x2];
    char field_13; // +0x13
};

class CTaskComplexClimb : public CTaskComplexJump { // vtable 0x8a3758
public:
    CTaskComplexClimb() : CTaskComplexJump(1) {} // inline: rebuilt from the copy in Vfunc1
    ~CTaskComplexClimb() {}                      // explicit so the deleting dtor stores this vtable before calling ~CTaskComplexJump
    int GetTaskType();
    CTask* Clone();
};

class CTaskComplexCopInCar : public CTaskComplex { // vtable 0x8bbd2c
public:
    ~CTaskComplexCopInCar();
    CTaskComplexCopInCar(int, int, int, unsigned char); // 0x6b97e0
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(void*, int, void*); // 0x6b9920
    void* CreateNextSubTask(void*);        // 0x6bd510
    void* CreateFirstSubTask(void*);       // 0x6bd450
    int Func_6b99d0(int ev, int ped);      // 0x6b99d0 builds the task for an event type
    void* ControlSubTask(void*);           // 0x6bda60
    int field_c;                           // +0xc
    int field_10;                          // +0x10
    int field_14;                          // +0x14
    char pad_18[0x18];
    unsigned char field_30_b0 : 1; // +0x30
    unsigned char : 7;
};

class CTaskComplexCrossRoadLookAndAchieveHeading : public CTaskComplex { // vtable 0x8b8f1c
public:
    CTask* Clone(); // 0x658ae0
    ~CTaskComplexCrossRoadLookAndAchieveHeading() {}
    CTaskComplexCrossRoadLookAndAchieveHeading(int, float);
    int GetTaskType();
    void* ControlSubTask(void* p);
    bool MakeAbortable(void*, int, void*);
    void* CreateNextSubTask(void*);         // 0x653e00
    void* Func_653d20(int type, void* ped); // 0x653d20
    void* CreateFirstSubTask(void*);
    int field_c;    // +0xc
    float field_10; // +0x10
};

class CTaskComplexDestroyCar : public CTaskComplex { // vtable 0x8b87b8
public:
    void* ControlSubTask(void* p);               // 0x649620
    void* CreateFirstSubTask(void* p);           // 0x64f4e0
    void* CreateNextSubTask(void* p);            // 0x64f320
    CTask* Func_649510(int type, CPed* ped);     // 0x649510 the sub-task of a type
    bool MakeAbortable(void* a, int b, void* c); // 0x641c40
    CTask* Clone();                              // 0x6435e0
    ~CTaskComplexDestroyCar();
    int GetTaskType();
    CTaskComplexDestroyCar(CVehicle* veh, int a, int b, int c); // 0x641bc0
    void Ctor_641bc0(void* veh, int a, int b, int c);              // 0x641bc0, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    char pad_c[0x4];
    CVehicle* field_10;    // +0x10 the vehicle
    int field_14;          // +0x14
    int field_18;          // +0x18
    int field_1c;          // +0x1c
};

class CTaskComplexDestroyCarArmed : public CTaskComplex { // vtable 0x8b881c
public:
    ~CTaskComplexDestroyCarArmed();
    CTaskComplexDestroyCarArmed(int, int, int, int); // 0x641f30
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(void*, int, void*);
    void* CreateNextSubTask(void*);    // 0x64fc10
    void* CreateFirstSubTask(void*);   // 0x64fee0
    void* ControlSubTask(void*);       // 0x649ea0
    void Func_649b00(void* p);         // 0x649b00
    void* Func_649c20(int a, void* p); // 0x649c20
    CTask* Func_649840(int type, void* a); // 0x649840 the sub-task of a type
    char pad_c[0x4];
    CVehicle* field_10;    // +0x10 the vehicle
    float field_14[10];    // +0x14..+0x38
    int field_3c;          // +0x3c
    float field_40;        // +0x40
    int field_44;          // +0x44
    float field_48;        // +0x48
    float field_4c;        // +0x4c
    char field_50;         // +0x50
    char pad_51[0x3];
    int field_54; // +0x54
    int field_58; // +0x58
    int field_5c; // +0x5c
    int field_60; // +0x60
};

class CTaskComplexDestroyCarMelee : public CTaskComplex { // vtable 0x8b87e8
public:
    void* ControlSubTask(void* p);               // 0x64fa50
    void* CreateFirstSubTask(void* p);           // 0x64f610
    void* CreateNextSubTask(void* p);            // 0x64f850
    bool MakeAbortable(void* a, int b, void* c); // 0x641dc0
    CTask* Clone();                              // 0x643670
    ~CTaskComplexDestroyCarMelee();
    int GetTaskType();
    CTaskComplexDestroyCarMelee(CVehicle* veh); // 0x641cd0
    void Func_6497b0(void* e);                     // 0x6497b0
    char field_c;                                  // +0xc
    char field_d;                                  // +0xd
    char pad_e[0x2];
    CVehicle* field_10;    // +0x10 the vehicle
    CVector field_14;      // +0x14
    float field_20;        // +0x20
    char pad_24[0x4];
    float field_28; // +0x28
    int field_2c;   // +0x2c
    int field_30;   // +0x30
};

class CTaskComplexDie : public CTaskComplex { // vtable 0x8b8d64
public:
    void* CreateFirstSubTask(void* p);           // 0x6525d0
    void* CreateNextSubTask(void* p);            // 0x6524e0
    bool MakeAbortable(void* a, int b, void* c); // 0x6523a0
    CTask* Clone();                              // 0x658610
    ~CTaskComplexDie() {}
    CTaskComplexDie(int, int, int, float, float, unsigned char, unsigned char, int, unsigned char);
    int GetTaskType();
    void* ControlSubTask(void* p);
    void Func_6523d0(unsigned int ped); // 0x6523d0 the death speech for the weapon (field_c)
    void* Func_652310(int a0, int a1, int a2, float a3, float a4, unsigned char a5, unsigned char a6, int a7, unsigned char a8); // 0x652310  (from unit_4724f0.cpp)
    int field_c;                                                                                                                 // +0xc
    int field_10;                                                                                                                // +0x10
    int field_14;                                                                                                                // +0x14
    float field_18;                                                                                                              // +0x18
    float field_1c;                                                                                                              // +0x1c
    int field_20;                                                                                                                // +0x20
    int field_24;                                                                                                                // +0x24
};

class CTaskComplexDieInCar : public CTaskComplex { // vtable 0x8b8ce4 (0x1c)
public:
    CTaskComplexDieInCar(int weapon); // 0x651f00
    int GetTaskType();
    CTask* Clone();                               // 0x658540
    bool MakeAbortable(void* a, int b, void* c);  // 0x651f40
    void* CreateNextSubTask(void* ped);           // 0x65a490
    void* CreateFirstSubTask(void* ped);          // 0x65a070
    void* ControlSubTask(void* ped);              // 0x65a370
    void* Func_651fd0(int type, void* ped);       // 0x651fd0 the sub task of a type
    static void __stdcall Func_651f80(void* veh); // 0x651f80 (uses no this; ret 4)
    int field_c;                                  // +0xc
    int field_10;                                 // +0x10 start time
    int field_14;                                 // +0x14 duration
    char field_18;                                // +0x18 timer running
    char field_19;                                // +0x19 restart the timer
    char pad_1a[2];
};

class CTaskComplexEvasiveDiveAndGetUp : public CTaskComplex { // vtable 0x8ba364
public:
    void* CreateFirstSubTask(void* p);           // 0x67cc00
    void* CreateNextSubTask(void* p);            // 0x67cad0
    bool MakeAbortable(void* a, int b, void* c); // 0x679d30
    CTask* Clone();                              // 0x67c130
    ~CTaskComplexEvasiveDiveAndGetUp();
    int GetTaskType();
    void* ControlSubTask(void* p);
    CTaskComplexEvasiveDiveAndGetUp(CEntity* e, int side, CVector* dir, bool getUp); // 0x679c40
    CTask* CreateSubTask(int type);                                                      // 0x679e50
    CEntity* field_c;                                                         // +0xc
    int field_10;                                                                        // +0x10
    CVector field_14;                                                                    // +0x14
    bool field_20;                                                                       // +0x20
    bool field_21;                                                                       // +0x21 (0 in the ctor)
};

class CTaskComplexDiveFromAttachedEntityAndGetUp : public CTaskComplexEvasiveDiveAndGetUp { // vtable 0x8a3c10
public:
    // inline (0x4c3a80, 0x4c3b40 with a zero direction)
    CTaskComplexDiveFromAttachedEntityAndGetUp(CVector* dir) : CTaskComplexEvasiveDiveAndGetUp(0, 0, dir, true) {}
    void* CreateNextSubTask(void* p);
    void* CreateFirstSubTask(void* p);
    int GetTaskType();
    void* ControlSubTask(void* p);
    CTask* Clone(); // 0x498820

public:
    CTaskComplexDiveFromAttachedEntityAndGetUp(int side); // 0x4987d0 (0x24) with a zero direction
};

class CTaskComplexEnterCar : public CTaskComplex { // vtable 0x8b96c0 (abstract: Clone, GetTaskType)
public:
    CTaskComplexEnterCar() {}
    CTaskComplexEnterCar(CVehicle* veh, bool a, bool b, bool c, bool d);                      // 0x65da60 a..d: flag bits 0..3 at +0x10
    ~CTaskComplexEnterCar();                                                                     // 0x661d60 (deleting: 0x668350)
    bool MakeAbortable(void* a, int b, void* c);                                                 // 0x65dfd0
    void* CreateNextSubTask(void* p);                                                            // 0x662780
    void* CreateFirstSubTask(void* p);                                                           // 0x668380
    void* ControlSubTask(void* p);                                                               // 0x65e130
    virtual void* CreateNextSubTask_AfterSimpleCarAlign(void* p);                                // 0x663770
    CTask* CreateSubTask(int type, CPed* ped);                                                   // 0x661df0
    int Func_65e410();                                                                           // 0x65e410 10 when entering as driver by door 8, else 0
    void Func_65e430(CPed* ped);                                                                 // 0x65e430 marks the door(s) in use (vehicle +0x486, +0x485 count)
    void Func_65e4a0(CPed* ped);                                                                 // 0x65e4a0 keeps / clears the vehicle's +0x3d0
    void Func_65e510(CPed* ped);                                                                 // 0x65e510 ped flag +0x1c bit 0 off, aborts the 0x61d440(1) task
    void Func_65e550(CPed* ped);                                                                 // 0x65e550 +0x38: a new drive target to the door
    void Func_65dbc0(CPed* ped, float dist, float* pitch, float* heading, float* ud, float* lr); // 0x65dbc0 camera steering while entering
    CVehicle* Func_65df20();                                                                 // 0x65df20 the vehicle while the subtask is one of the getting-in ones, else 0
    CVector Func_65db50();                                                                       // 0x65db50 door position: +0x2c once a door is chosen, else a 0x320 subtask's +0x38, else 0
    CVehicle* field_c;                                                                           // +0xc the vehicle
    unsigned char flag_10_0 : 1, flag_10_1 : 1, flag_10_2 : 1, flag_10_3 : 1;                    // +0x10
    char pad_11[3];
    int field_14, field_18, field_1c, field_20; // +0x14..+0x20
    int field_24;                               // +0x24 6
    short field_28;                             // +0x28
    char pad_2a[2];
    CVector field_2c; // +0x2c door position (copied from a 0x320 subtask's +0x38 in ControlSubTask)
    int field_38;     // +0x38
    char field_3c;    // +0x3c
    char pad_3d[3];
    CPed* field_40; // +0x40
    char field_44;  // +0x44
    char pad_45[3];
    float field_48; // +0x48
    int field_4c;   // +0x4c start time (CreateFirstSubTask stores the clock; ControlSubTask passes it on)
};
typedef char CTaskComplexEnterCar_size_check[sizeof(CTaskComplexEnterCar) == 0x50 || sizeof(void*) != 4 ? 1 : -1]; // the subclasses add nothing before +0x50 (AsDriver/AsPassenger: new 0x50)

class CTaskComplexDragPedFromCar : public CTaskComplexEnterCar { // vtable 0x8b9b9c
public:
    CTaskComplexDragPedFromCar(CPed* ped, int a); // 0x664260 (0x54)
    ~CTaskComplexDragPedFromCar();                       // 0x664330
    void* ControlSubTask(void* p);                       // 0x664390
    CTask* Clone();                                      // 0x668260
    void* CreateFirstSubTask(void* p);                   // 0x6686c0
    int GetTaskType();
    CPed* field_50;        // +0x50 the ped dragged out
};

class CTaskComplexDriveFireTruck : public CTaskComplex { // vtable 0x8ba694
public:
    void* ControlSubTask(void* p);     // 0x682d60
    void* CreateFirstSubTask(void* p); // 0x682c40
    void* CreateNextSubTask(void* p);  // 0x682b50
    CTask* Clone();                    // 0x680eb0
    ~CTaskComplexDriveFireTruck();
    CTaskComplexDriveFireTruck(CVehicle* veh, CPed* partner, char a2); // 0x680570
    int GetTaskType();
    CTask* CreateSubTask(int type, void* ped); // 0x681810 (ped unused)
    CVehicle* field_c;                         // +0xc the vehicle
    char field_10;                             // +0x10
    char pad_11[0x3];
    CPed* field_14;        // +0x14 the partner
    class CFire* field_18; // +0x18 the fire (Unk_548b80.h)
};

class CTaskComplexDrivePointRoute : public CTaskComplex { // vtable 0x8b9c44
public:
    ~CTaskComplexDrivePointRoute();
    CTaskComplexDrivePointRoute(int, int, float, int, int, float, int); // 0x667c00
    void* ControlSubTask(void* p);
    int GetTaskType();
    CTask* Clone();
    void* CreateNextSubTask(void*);
    void* CreateFirstSubTask(void*);
    int field_c;    // +0xc
    int field_10;   // +0x10
    float field_14; // +0x14
    int field_18;   // +0x18
    int field_1c;   // +0x1c
    float field_20; // +0x20
    int field_24;   // +0x24
    int field_28;   // +0x28 the current point of the route (+0x10)
};

class CTaskComplexDriveToPoint : public CTaskComplexCarDrive { // vtable 0x8b99f0
public:
    // fields (+0x24 target, +0x30 mode, +0x34 radius, +0x38 done) are reached through casts
    CTaskComplexDriveToPoint(CVehicle* veh, CVector* target, float speed, int mode, int a, float radius, int style); // 0x6606b0
    void* Ctor_6606b0(void* veh, void* target, float speed, int mode, int a, float radius, int style); // 0x6606b0, the constructor called as a member on raw memory (returns this)
    CTask* Clone();                                                                                                     // 0x661b40
    ~CTaskComplexDriveToPoint() {}                                                                                      // 0x667a60 (deleting)
    int GetTaskType();
    void SetUpCar();                                        // 0x6607f0
    void* CreateSubTaskCannotGetInCar(void* ped);           // 0x660770
    void* Drive(void* ped);                                 // 0x66a300
    bool Func_667a90(void* ped, CEntity** list, int count); // 0x667a90 an entity of the list near the target, close to the ped's vehicle
    bool Func_66a130(void* ped);                            // 0x66a130 the ped is within 6 of the target and a scanned ped / vehicle is in the way (0x667a90)
    CVector field_24;                                       // +0x24 target
    char pad_30[0xc];                                       // +0x30
};
typedef char CTaskComplexDriveToPoint_size_check[sizeof(CTaskComplexDriveToPoint) == 0x3c || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexEnterAnyCarAsDriver : public CTaskComplex { // vtable 0x8b9a2c
public:
    ~CTaskComplexEnterAnyCarAsDriver() {}
    CTaskComplexEnterAnyCarAsDriver();
    int GetTaskType();
    void* CreateNextSubTask(void* p);
    void* ControlSubTask(void* p);
    CTask* Clone();
    void* CreateFirstSubTask(void*); // 0x667d60
};

class CTaskComplexEnterBoatAsDriver : public CTaskComplex { // vtable 0x8b97b8
public:
    CTask* CreateSubTask(int type);                  // 0x65eee0
    CTaskComplexEnterBoatAsDriver(CVehicle* veh); // 0x65ee00 (0x10)
    void* CreateFirstSubTask(void* p);               // 0x664fb0
    void* CreateNextSubTask(void* p);                // 0x664ed0
    CTask* Clone();                                  // 0x6614c0
    ~CTaskComplexEnterBoatAsDriver();
    int GetTaskType();
    void* ControlSubTask(void* p);
    CVehicle* field_c;    // +0xc
};

class CTaskComplexEnterCarAsDriver : public CTaskComplexEnterCar { // vtable 0x8b9acc
public:
    CTaskComplexEnterCarAsDriver(CVehicle* veh);    // 0x664120
    CTask* Clone();                                 // 0x668090
    int GetTaskType();
};

class CTaskComplexEnterCarAsDriverTimed : public CTaskComplex { // vtable 0x8b96f8
public:
    CTaskComplexEnterCarAsDriverTimed(CVehicle* veh, int time); // 0x65e5f0 (0x24)
    void Ctor_65e5f0(void* veh, int time); // 0x65e5f0, the constructor called as a member on raw memory
    void* ControlSubTask(void* p);                                 // 0x65e740
    void* CreateFirstSubTask(void* p);                             // 0x664460
    bool MakeAbortable(void* a, int b, void* c);                   // 0x65e6d0
    void StopTimer(void* p);                                       // 0x65e840
    CTask* Clone();                                                // 0x661230
    ~CTaskComplexEnterCarAsDriverTimed();
    int GetTaskType();
    void* CreateNextSubTask(void* p);
    CVehicle* field_c;    // +0xc
    int field_10;         // +0x10 the time allowed (<0: none)
    int field_14;         // +0x14 6, passed on to the enter task's +0x24
    CTimer field_18;      // +0x18
};

class CTaskComplexEnterCarAsPassenger : public CTaskComplexEnterCar { // vtable 0x8b9b00
public:
    CTaskComplexEnterCarAsPassenger(CVehicle* veh, int a1, bool a2); // 0x664170 a1 at +0x1c
    CTask* Clone();                                                     // 0x668100
    int GetTaskType();
};

class CTaskComplexEnterCarAsPassengerTimed : public CTaskComplex { // vtable 0x8b9728
public:
    CTaskComplexEnterCarAsPassengerTimed(CVehicle* veh, int door, int time, bool b); // 0x65e870 (0x2c)
    void* ControlSubTask(void* p);                                                      // 0x65e9d0
    void* CreateFirstSubTask(void* p);                                                  // 0x664560
    bool MakeAbortable(void* a, int b, void* c);                                        // 0x65e960
    void StopTimer(void* p);                                                            // 0x65eb10
    CTask* Clone();                                                                     // 0x6612d0
    ~CTaskComplexEnterCarAsPassengerTimed();
    int GetTaskType();
    void* CreateNextSubTask(void* p);
    CVehicle* field_c;    // +0xc
    int field_10;         // +0x10 the time allowed (<0: none)
    int field_14;         // +0x14 the door
    bool field_18;        // +0x18
    char pad_19[3];
    int field_1c;    // +0x1c 6, passed on to the enter task's +0x24
    CTimer field_20; // +0x20
};

class CTaskComplexEnterCarAsPassengerWait : public CTaskComplex { // vtable 0x8b9758
public:
    CTask* CreateSubTask(int type, CPed* ped);                                              // 0x664860
    CTaskComplexEnterCarAsPassengerWait(CVehicle* veh, CPed* ped, bool a, int b); // 0x65eb40 (0x24)
    void* ControlSubTask(void* p);                                                          // 0x664690
    void* CreateFirstSubTask(void* p);                                                      // 0x668920
    void* CreateNextSubTask(void* p);                                                       // 0x6687d0
    CTask* Clone();                                                                         // 0x661390
    ~CTaskComplexEnterCarAsPassengerWait();
    int GetTaskType();
    CVehicle* field_c;     // +0xc
    CPed* field_10;        // +0x10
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
    void* CreateFirstSubTask(void* p);                                 // 0x67bde0
    void* CreateNextSubTask(void* p);                                  // 0x67bda0
    CTask* Clone();                                                    // 0x67c570
    ~CTaskComplexEvasiveCower();
    int GetTaskType();
    void* ControlSubTask(void* p);
    CVector field_c;       // +0xc
    CEntity* field_18;     // +0x18
};

class CTaskComplexEvasiveStep : public CTaskComplex { // vtable 0x8ba30c
public:
    CTaskComplexEvasiveStep(CEntity* e, CVector* pos); // 0x6797b0
    ~CTaskComplexEvasiveStep();
    CTask* CreateSubTask(int type); // 0x6798c0
    CTask* Clone();                 // 0x67c020
    int GetTaskType();
    void* CreateNextSubTask(void* p);  // 0x6799f0
    void* CreateFirstSubTask(void* p); // 0x679a30
    void* ControlSubTask(void* p);
    CVector field_c;       // +0xc
    CEntity* field_18;     // +0x18
};

class CTaskComplexExtinguishFireOnFoot : public CTaskComplex { // vtable 0x8ba72c
public:
    CTaskComplexExtinguishFireOnFoot(CVector* pos); // 0x680af0
    ~CTaskComplexExtinguishFireOnFoot() {}          // ??_G 0x681e50
    CTask* Clone();                                 // 0x6810a0
    int GetTaskType();
    void* CreateNextSubTask(void* p);  // 0x680b40
    void* CreateFirstSubTask(void* p); // 0x681e80
    void* ControlSubTask(void* p);
    class CFire* Func_680c10(void* ped); // 0x680c10 the nearest fire within 10 (this unused)
    CVector field_c;                     // +0xc
};

class CTaskComplexExtinguishFires : public CTaskComplex { // vtable 0x8bc128
public:
    ~CTaskComplexExtinguishFires() {}
    CTaskComplexExtinguishFires();
    int GetTaskType();
    CTask* Clone();
    void* CreateNextSubTask(void*);
    void* CreateFirstSubTask(void*);
    void* ControlSubTask(void*);
    int field_c; // +0xc
public:
};

class CTaskComplexFacial : public CTaskComplex { // vtable 0x8bbde8
public:
    CTaskComplexFacial(); // 0x6beee0
    ~CTaskComplexFacial() {}
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(void*, int, void*); // 0x6bef60
    void* CreateNextSubTask(void*);        // 0x6bef90
    void* CreateFirstSubTask(void*);       // 0x6bf140
    void* ControlSubTask(void*);
    char field_c; // +0xc
    char field_d; // +0xd
    char field_e; // +0xe
    char pad_f;
    int field_10; // +0x10 a requested facial type (-1: none)
    int field_14; // +0x14 its duration
    int field_18; // +0x18
    int field_1c; // +0x1c (SetRequest's 4th argument)
public:
    void SetRequest(int a, int b, int c, int d); // 0x6bf420  (from unit_4c12b0.cpp)
    void StopAll();                              // 0x6bf440  (from AEPedSpeechAudioEntity.cpp)
};

class CTaskComplexFallAndGetUp : public CTaskComplex { // vtable 0x8bb674
public:
    CTask* Clone(); // 0x6a7de0
    ~CTaskComplexFallAndGetUp() {}
    CTaskComplexFallAndGetUp(int, int, int);
    CTaskComplexFallAndGetUp(int, int); // 0x6a3e40
    int GetTaskType();
    void* ControlSubTask(void* p);
    bool MakeAbortable(void*, int, void*); // 0x6a3f30
    void* CreateNextSubTask(void*);        // 0x6a87f0
    void* CreateFirstSubTask(void*);       // 0x6a3fc0
    void Func_6a3ee0(int a);               // 0x6a3ee0
    int Func_6a3f10();                     // 0x6a3f10
    CTask* Func_6a4050(int type);          // 0x6a4050
    int field_c;                           // +0xc
    int field_10;                          // +0x10
    int field_14;                          // +0x14
};

class CTaskComplexFallAndStayDown : public CTaskComplex { // vtable 0x8bb6a4
public:
    CTask* Clone(); // 0x6a7e50
    ~CTaskComplexFallAndStayDown() {}
    CTaskComplexFallAndStayDown(int, int);
    CTaskComplexFallAndStayDown(int); // 0x6a4180
    int GetTaskType();
    void* ControlSubTask(void* p);
    void* CreateNextSubTask(void*);
    bool MakeAbortable(void*, int, void*); // 0x6a4220
    void* CreateFirstSubTask(void*);       // 0x6a42b0
    void* Func_6a4340(int taskType);       // 0x6a4340
    int field_c;                           // +0xc
    int field_10;                          // +0x10
};

class CTaskComplexFallToDeath : public CTaskComplex { // vtable 0x8bb754
public:
    CTaskComplexFallToDeath(unsigned char, int*, unsigned char, unsigned char); // 0x6a47e0
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(void*, int, void*);
    void* CreateNextSubTask(void*);
    void* CreateFirstSubTask(void*);
    void* ControlSubTask(void*);
    int field_c;  // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
    int field_18; // +0x18 (-1 none; 0x6a48d0 sets 0x18..0x1b by field_20)
    int field_1c; // +0x1c (-1 none)
    unsigned char field_20; // +0x20
    unsigned char : 3;
    unsigned char field_21_b3 : 1; // +0x21
    unsigned char field_21_b4 : 1; // +0x21
    unsigned char : 3;
};

class CTaskComplexSmartFleeEntity : public CTaskComplex { // vtable 0x8ba8c8
public:
    CTaskComplexSmartFleeEntity(CEntity* e, bool a1, float a2, int a3, int a4, float a5); // 0x6842c0
    void Ctor_6842c0(void* e, bool a, float b, int c, int d, float f);                        // 0x6842c0, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    ~CTaskComplexSmartFleeEntity();
    CTask* Clone(); // 0x684ec0
    int GetTaskType();
    void* CreateNextSubTask(void* p);  // 0x684510
    void* CreateFirstSubTask(void* p); // 0x684570
    void* ControlSubTask(void* p);     // 0x684610
    CTask* CreateSubTask(int type);    // 0x6843c0
    CEntity* field_c;                  // +0xc the entity fled from (referenced)
    CVector field_10;                  // +0x10 its position when last checked
    int field_1c;                      // +0x1c
    float field_20;                    // +0x20
    char field_24;                     // +0x24
    char pad_25[3];
    int field_28;   // +0x28 timer interval (ms)
    float field_2c; // +0x2c
    int field_30;   // +0x30 7 in the ctor
    int field_34;   // +0x34 timer start
    int field_38;   // +0x38 timer interval
    char field_3c;  // +0x3c timer started
    char field_3d;  // +0x3d timer to restart
};

class CTaskComplexFleeAnyMeans : public CTaskComplexSmartFleeEntity { // vtable 0x8ba93c
public:
    ~CTaskComplexFleeAnyMeans(); // 0x684c10 target: ??1CTaskComplexFleeAnyMeans@@UAE@XZ
    CTask* Clone();              // 0x685020
    int GetTaskType();
    void* CreateNextSubTask(void*);         // 0x6858a0
    void* CreateFirstSubTask(void*);        // 0x685b20
    void* ControlSubTask(void*);            // 0x685cb0
    void* Func_685610(int type, void* ped); // 0x685610 sub-task factory
    unsigned char field_40;                 // +0x40 (ctor arg a)
    char pad_41[3];
    int field_44;   // +0x44
    int field_48;   // +0x48
    float field_4c; // +0x4c
    void* field_50; // +0x50 (zeroed by the ctor)
public:
    CTaskComplexFleeAnyMeans(void* e, bool a, float b, int c, int d, int g, float h, int i, float j);   // 0x684b40
    void* Ctor_684b40(void* e, bool a, float b, int c, int d, int g, float h, int i, float j); // 0x684b40  (from EventHandler.cpp)
};
typedef char CTaskComplexFleeAnyMeans_size_check[sizeof(CTaskComplexFleeAnyMeans) == 0x54 || sizeof(void*) != 4 ? 1 : -1]; // Clone (0x685020) allocates 0x54

class CTaskComplexFleeEntity : public CTaskComplex { // vtable 0x8ba844
public:
    void* ControlSubTask(void* p);     // 0x6837b0
    void* CreateFirstSubTask(void* p); // 0x6836a0
    CTask* Func_6835f0(int taskType);  // 0x6835f0 sub-task factory
    CTask* Clone();                    // 0x684d70
    ~CTaskComplexFleeEntity();
    int GetTaskType();
    void* CreateNextSubTask(void*);
    void* field_c;          // +0xc entity (gta-reversed m_entity)
    float field_10[3];      // +0x10 position (m_pos)
    int field_1c;           // +0x1c m_time
    int field_20;           // +0x20 timer start (gta-reversed CTaskTimer)
    int field_24;           // +0x24 timer interval
    unsigned char field_28; // +0x28 timer running
    float field_2c;         // +0x2c m_safeDistance
    unsigned char field_30; // +0x30 m_pedScream
    int field_34;           // +0x34 m_posCheckPeriod
    float field_38;         // +0x38 m_posChangeTolerance
public:
    CTaskComplexFleeEntity(void* e, bool a, float b, int c, int d, float f); // 0x683500
    void Ctor_683500(void* e, bool a, float b, int c, int d, float f); // 0x683500  (from EventHandler.cpp)
};

class CTaskComplexFleePoint : public CTaskComplex { // vtable 0x8ba804
public:
    ~CTaskComplexFleePoint();
    CTask* Clone(); // 0x684d00
    int GetTaskType();
    bool MakeAbortable(void* a, int b, void* c);                // 0x682fd0
    void* CreateNextSubTask(void*);                             // 0x6851f0
    void* CreateFirstSubTask(void*);                            // 0x685110
    void* ControlSubTask(void*);                                // 0x683220
    void* Func_683010(int taskType);                            // 0x683010 sub-task factory
    void Func_683380(const float* v, float t, unsigned char b); // 0x683380 set flee-from position
    void Func_683400(char* arg);                                // 0x683400 pick flee-to position
    float field_c[3];                                           // +0xc m_fleeFromPos (gta-reversed)
    float field_18[3];                                          // +0x18 m_fleeToPos
    int field_24;                                               // +0x24 m_durationMs
    int field_28;                                               // +0x28 timer start (CTaskTimer)
    int field_2c;                                               // +0x2c timer interval
    unsigned char field_30;                                     // +0x30 timer running
    float field_34;                                             // +0x34 m_safeDist
    unsigned char field_38;                                     // +0x38 m_bScream
    unsigned char field_39;                                     // +0x39 m_newFleePosWasSet
public:
    CTaskComplexFleePoint(CVector* pos, bool a, float r, int b);   // 0x682f40
    void* Ctor_682f40(CVector* pos, bool a, float r, int b); // 0x682f40 CTaskComplexFleePoint (0x3c)  (from unit_4c12b0.cpp)
};

typedef char CTaskComplexFleeEntity_size_check[sizeof(CTaskComplexFleeEntity) == 0x3c || sizeof(void*) != 4 ? 1 : -1];
typedef char CTaskComplexFleePoint_size_check[sizeof(CTaskComplexFleePoint) == 0x3c || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexFleeShooting : public CTaskComplexSmartFleeEntity { // vtable 0x8ba90c
public:
    ~CTaskComplexFleeShooting();                   // 0x684870
    CTask* Clone();                                // 0x684f90
    bool MakeAbortable(void* ped, int a, void* b); // 0x6848f0
    int GetTaskType();
    void* Func_684510(void*);        // 0x684510
    void* CreateNextSubTask(void*);  // 0x684950
    void* CreateFirstSubTask(void*); // 0x684960
    void* ControlSubTask(void*);     // 0x684980
    int field_40;                    // +0x40 gta-reversed: m_shootTime (paired by offset; the ctor 0x6847a0 stores its argument)
    int field_44;                    // +0x44 gta-reversed: m_shootRecoverTime (ditto)
    // +0x48..+0x51 is gta-reversed's CTaskTimer m_gunTimer (paired by offset):
    unsigned field_48; // +0x48 m_nStartTime
    int field_4c;      // +0x4c m_nInterval
    char field_50;     // +0x50 m_bStarted
    char field_51;     // +0x51 m_bStopped
};
typedef char CTaskComplexFleeShooting_size_check[sizeof(CTaskComplexFleeShooting) == 0x54 || sizeof(void*) != 4 ? 1 : -1]; // Clone (0x684f90) allocates 0x54

class CTaskComplexFollowLeaderAnyMeans : public CTaskComplex { // vtable 0x8bbfa0
public:
    void* ControlSubTask(void* p);                                                                        // 0x6c5c20
    void* CreateFirstSubTask(void* p);                                                                    // 0x6c5ba0
    void* CreateNextSubTask(void* p);                                                                     // 0x6c59d0
    CTaskComplexFollowLeaderAnyMeans(class CPedGroup* group, CPed* leader, const CVector& offset); // 0x6c31c0
    CTask* CreateSubTask(int type, void* ped);                                                            // 0x6c50b0
    CTask* Clone();                                                                                       // 0x6c3fc0
    ~CTaskComplexFollowLeaderAnyMeans();
    int GetTaskType();
    class CPedGroup* field_c; // +0xc
    CPed* field_10;           // +0x10 the leader (a ped)
    CVector field_14;         // +0x14 offset from the leader
};

class CTaskComplexFollowLeaderInFormation : public CTaskComplex { // vtable 0x8bbf70
public:
    void* ControlSubTask(void* p);                                                                                       // 0x6c55a0
    void* CreateFirstSubTask(void* p);                                                                                   // 0x6c5440
    void* CreateNextSubTask(void* p);                                                                                    // 0x6c5250
    CTaskComplexFollowLeaderInFormation(class CPedGroup* group, CPed* leader, const CVector& offset, float dist); // 0x6c30d0
    CTaskComplexFollowLeaderInFormation(class CPedGroup* group, CPed* leader, int slot, int b, float dist);       // 0x6c43b0 offset of a gang follower slot (0x62f9b0)
    CTask* Clone();                                                                                                      // 0x6c3f10
    ~CTaskComplexFollowLeaderInFormation();
    int GetTaskType();
    CTask* CreateSubTask(int type, void* ped); // 0x6c4cb0
    class CPedGroup* field_c;                  // +0xc
    CPed* field_10;                            // +0x10 the leader (a ped)
    CVector field_14;                          // +0x14 offset from the leader
    int field_20;                              // +0x20 4 in the ctor
    float field_24;                            // +0x24 distance
};
typedef char CTaskComplexFollowLeaderInFormation_size_check[sizeof(CTaskComplexFollowLeaderInFormation) == 0x28 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexFollowNodeRoute : public CTaskComplex { // vtable 0x8bb28c
public:
    CTaskComplexFollowNodeRoute(int moveState, CVector* target, float r1, float r2, float r3, char a, int time, char b); // 0x698990
    ~CTaskComplexFollowNodeRoute();
    void SetTarget(CPed* ped, CVector* p, float r, float r2, float r3, bool a); // 0x69bf60
    int GetTaskType();
    CTask* Clone();                                                                         // 0x69bb60
    void StopTimer(void* p);                                                                // 0x692d80
    bool MakeAbortable(void* a, int b, void* c);                                            // 0x692db0
    void* CreateNextSubTask(void* p);                                                       // 0x69c190
    void* CreateFirstSubTask(void* p);                                                      // 0x69c030
    void* ControlSubTask(void* p);                                                          // 0x69c340
    CTask* CreateSubTask(int type, void* ped);                                              // 0x692f20
    bool Func_698ed0(void* ped, CVector* a, CVector* b, float maxDist);                     // 0x698ed0 a walkable step
    int Func_69daf0(CPed* ped);                                                             // 0x69daf0 (Vfunc8 of this, then the ped's task manager at +0x47c+4)
    void Func_698f80(void* ped);                                                            // 0x698f80 computes the route
    void Func_693240();                                                                     // 0x693240
    float Func_698d20(void* ped, bool toNext);                                              // 0x698d20 the move ratio near a turn point
    int Func_698b60(void* ped, int type);                                                   // 0x698b60 the subtask type for the current point (turn slow-down)
    CVector* Func_693180(CVector* out, void* ped);                                          // 0x693180 the previous point (the ped at the start)
    CVector* Func_6931e0(CVector* out, void* ped);                                          // 0x6931e0 the next point (else the previous)
    void Func_69bf60(void* ped, CVector* target, float r1, float r2, float r3, bool force); // 0x69bf60 a new target: recompute the route
    char pad_c[0x20];
    int* field_2c;  // +0x2c
    void* field_30; // +0x30
    char pad_34[0xc];
    unsigned timerStart;  // +0x40
    unsigned timerLength; // +0x44
    bool timerSet;        // +0x48
    bool timerReset;      // +0x49 restart from now on the next check
    char pad_4a[0x16];    // +0x4a..0x60 (the original's new is 0x60; flags at +0x4c, not yet split out)
};

class CPatrolRoute;
class CTaskComplexFollowPatrolRoute : public CTaskComplex { // vtable 0x8bb2fc
public:
    CTaskComplexFollowPatrolRoute(int moveState, CPatrolRoute* route, int mode, float radius, float radius2); // 0x69fb80
    ~CTaskComplexFollowPatrolRoute();                                                                         // 0x69aaf0
    int GetTaskType();
    CTask* Clone();                                                          // 0x69fe30
    bool MakeAbortable(void* a, int b, void* c);                             // 0x695320
    void* CreateNextSubTask(void* ped);                                      // 0x69aeb0
    void* CreateFirstSubTask(void* ped);                                     // 0x69afe0
    void* ControlSubTask(void* ped);                                         // 0x695390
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
    CVector field_24;                                                        // +0x24 the ped's position at the last abort request
};

class CTaskComplexFollowPedFootsteps : public CTaskComplex { // vtable 0x8bc000
public:
    ~CTaskComplexFollowPedFootsteps();
    CTaskComplexFollowPedFootsteps(CPed*); // 0x6c3560
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(void*, int, void*);             // 0x6c3620
    void* CreateNextSubTask(void*);                    // 0x6c3630
    void* CreateFirstSubTask(void*);                   // 0x6c3760
    void* ControlSubTask(void*);                       // 0x6c3810
    virtual CTask* CreateSubTask(int type, void* ped); // 0x6c47b0 slot 11
    CPed* field_c;                                     // +0xc the ped followed (referenced)
    int field_10;                                      // +0x10 time
    int field_14;                                      // +0x14 time of the last line-of-sight check
    int field_18;                                      // +0x18 CPointRoute* of the footsteps (route pool 0x4680e0)
    short field_1c;                                    // +0x1c move state (4 or 6)
    unsigned char field_1e;                            // +0x1e bit 0: line of sight to the ped
    char field_1f;                                     // +0x1f
};

class CTaskComplexFollowPointRoute : public CTaskComplex { // vtable 0x8bb254
public:
    CTaskComplexFollowPointRoute(int moveState, const void* points, int mode, float radius,
                                 float slowRadius, bool a, bool b, bool c); // 0x69bc90
    void* ControlSubTask(void* p);                                          // 0x6987b0
    void* CreateFirstSubTask(void* p);                                      // 0x6980e0
    void* CreateNextSubTask(void* p);                                       // 0x69be20
    bool MakeAbortable(void* a, int b, void* c);                            // 0x692780
    CTask* Clone();                                                         // 0x69ebd0
    ~CTaskComplexFollowPointRoute();
    void Func_697e70(struct CPointRoute* src, float radius, float slowRadius, bool force); // 0x697e70 copies the route unless unchanged
    int GetTaskType();
    int mode, laps, moveState;
    float radius, slowRadius;
    struct CPointRoute* field_20; // +0x20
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
    CVector Func_687420();                       // 0x687420 the follow offset (world space)
    void Func_687570(char a0);                   // 0x687570 sets bit2 of +0x3d
    bool MakeAbortable(void* a, int b, void* c); // 0x687320
    void* CreateNextSubTask(void* p);            // 0x68f230
    void* CreateFirstSubTask(void* p);           // 0x68f5e0
    void* ControlSubTask(void* p);               // 0x68b4e0
    class CPedGroup* field_c;                    // +0xc
    CPed* field_10;                              // +0x10 the leader (referenced)
    CVector field_14;                            // +0x14 the leader's position
    CVector field_20;                            // +0x20 offset
    CVector field_2c;                            // +0x2c offset (copy)
    float field_38;                              // +0x38
    unsigned char field_3c;                      // +0x3c index in the group
    unsigned char bit0 : 1;                      // +0x3d
    unsigned char bit1 : 1;
    unsigned char bit2 : 1;
    unsigned char bit3 : 1; // the leader is the player
    unsigned char bit4 : 1;
    unsigned char : 3;
    char pad_3e[2];
    int field_40;  // +0x40 timer start
    int field_44;  // +0x44 timer interval
    char field_48; // +0x48 timer started
    char field_49; // +0x49
};

class CTaskComplexGangJoinRespond : public CTaskComplex { // vtable 0x8baccc
public:
    void* ControlSubTask(void* p);     // 0x68a220
    void* CreateFirstSubTask(void* p); // 0x68a190
    void* CreateNextSubTask(void* p);  // 0x68a060
    CTask* Clone();                    // 0x68ac90
    ~CTaskComplexGangJoinRespond();
    CTaskComplexGangJoinRespond(char);
    int GetTaskType();
    bool MakeAbortable(void* a, int b, void* c);
    char field_c; // +0xc
    char field_d; // +0xd
    char pad_e[2];
    int field_10; // +0x10 sub-task counter (CreateFirstSubTask zeroes it)
public:
};
typedef char CTaskComplexGangJoinRespond_size_check[sizeof(CTaskComplexGangJoinRespond) == 0x14 || sizeof(void*) != 4 ? 1 : -1]; // Clone 0x68ac90

class CTaskComplexGangLeader : public CTaskComplex { // vtable 0x8baa58
public:
    CTaskComplexGangLeader(class CPedGroup* g); // 0x6864f0
    ~CTaskComplexGangLeader();
    CTask* Clone(); // 0x68a910
    int GetTaskType();
    bool MakeAbortable(void* a, int b, void* c); // 0x6865c0
    void* CreateNextSubTask(void* p);            // 0x686610
    void* CreateFirstSubTask(void* p);           // 0x686850
    void* ControlSubTask(void* p);               // 0x68add0
    virtual void ScanForStuff(void* ped);        // 0x686860
    class CPedGroup* field_c;                    // +0xc
    int field_10;                                // +0x10 timer start
    int field_14;                                // +0x14 timer interval
    char field_18;                               // +0x18 timer started
    char field_19;                               // +0x19 timer to restart
    char pad_1a[2];
    int field_1c;  // +0x1c second timer
    int field_20;  // +0x20
    char field_24; // +0x24
    char field_25; // +0x25
    char pad_26[2];
    int field_28;  // +0x28 third timer
    int field_2c;  // +0x2c
    char field_30; // +0x30
    char field_31; // +0x31
    char pad_32[2];
    char field_34; // +0x34
};

class CTaskComplexGetOnBoatSeat : public CTaskComplex { // vtable 0x8ba104
public:
    CTaskComplexGetOnBoatSeat(CVehicle* veh); // 0x66e3c0 (0x10)
    void* CreateFirstSubTask(void* p);           // 0x66e4d0
    bool MakeAbortable(void* a, int b, void* c); // 0x66e490
    CTask* Clone();                              // 0x66f920
    ~CTaskComplexGetOnBoatSeat();
    int GetTaskType();
    void* CreateNextSubTask(void* p);
    void* ControlSubTask(void* p);
    CVehicle* field_c;    // +0xc
};

class CTaskComplexGetUpAndStandStill : public CTaskComplex { // vtable 0x8bb614
public:
    CTask* Clone(); // 0x6a7d10
    ~CTaskComplexGetUpAndStandStill() {}
    CTaskComplexGetUpAndStandStill();
    void Ctor_6a37a0(); // 0x6a37a0 CTaskComplexGetUpAndStandStill (0xc)  (from unit_4c12b0.cpp)
    int GetTaskType();
    void* ControlSubTask(void* p);
    void* CreateNextSubTask(void*);
    void* CreateFirstSubTask(void*);

public:
};

class CTaskComplexGoPickUpEntity : public CTaskComplex { // vtable 0x8bbeb8
public:
    CTaskComplexGoPickUpEntity(CEntity* entity, int a); // 0x6bfc30 (0x34 bytes, new in 0x5626e0)
    ~CTaskComplexGoPickUpEntity();                      // 0x6bfcd0
    CTask* Clone();                                     // 0x6c0fc0
    int GetTaskType();
    void* CreateNextSubTask(void* p);  // 0x6bfd60
    void* CreateFirstSubTask(void* p); // 0x6c1c20
    void* ControlSubTask(void* p);     // 0x6bfff0
    CEntity* field_c;                  // +0xc registered reference
    CVector field_10;                  // +0x10 (-999, 0, 0)
    CVector field_1c;                  // +0x1c (-999, 0, 0)
    int field_28;                      // +0x28
    int field_2c;                      // +0x2c ctor argument (0x51 from 0x5626e0)
    char field_30;                     // +0x30
};
typedef char CTaskComplexGoPickUpEntity_size_check[sizeof(CTaskComplexGoPickUpEntity) == 0x34 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexGoToAttractor : public CTaskComplex { // vtable 0x8bb0f4
public:
    int GetTaskType();
    void* ControlSubTask(void* p);
    CTaskComplexGoToAttractor(void* attractor, CVector* pos, float heading, float r, int a, int moveState); // 0x694ef0
    ~CTaskComplexGoToAttractor() {}                                                                         // 0x69a410 (deleting)
    CTask* Clone();                                                                                         // 0x696c10
    bool MakeAbortable(void* a, int b, void* c);                                                            // 0x694f60
    void* CreateNextSubTask(void* p);                                                                       // 0x694f70
    void* CreateFirstSubTask(void* p);                                                                      // 0x69a440
    void* field_c;                                                                                          // +0xc the attractor (slot 0: its type)
    CVector field_10;                                                                                       // +0x10
    float field_1c;                                                                                         // +0x1c heading
    float field_20;                                                                                         // +0x20
    int field_24;                                                                                           // +0x24
    int field_28;                                                                                           // +0x28 move state
};

class CTaskComplexGoToBoatSteeringWheel : public CTaskComplex { // vtable 0x8ba0d4
public:
    CTaskComplexGoToBoatSteeringWheel(CVehicle* veh); // 0x66e250 (0x24)
    void* ControlSubTask(void* p);                       // 0x674b00
    void* CreateFirstSubTask(void* p);                   // 0x674a70
    CTask* Clone();                                      // 0x66f890
    ~CTaskComplexGoToBoatSteeringWheel();
    int GetTaskType();
    void* CreateNextSubTask(void*);
    void Func_66e320();                   // 0x66e320 +0xc: the steering wheel's world position
    void* CreateSubTask_672fb0(int type); // 0x672fb0
    CVector field_c;                      // +0xc
    CVehicle* field_18;                   // +0x18
    char field_1c;                        // +0x1c
    char pad_1d[3];
    int field_20; // +0x20
};

class CTaskComplexGoToCarDoorAndStandStill : public CTaskComplex { // vtable 0x8b9c9c
public:
    CTaskComplexGoToCarDoorAndStandStill(int, int, unsigned char, int, float, float, float, int); // 0x66a6a0
    ~CTaskComplexGoToCarDoorAndStandStill();                                                      // 0x66fb60 (deleting: 0x6735b0)
    int GetTaskType();
    CTask* Clone();                            // 0x66ea60
    bool MakeAbortable(void*, int, void*);     // 0x66a750
    void* CreateNextSubTask(void*);            // 0x673630
    void* CreateFirstSubTask(void*);           // 0x673850
    void* ControlSubTask(void*);               // 0x66fdf0
    bool IsNearVehicle(CPed* ped);             // 0x66a7c0 within +0x20 of the vehicle (3D)
    void ComputeRouteToDoor(CPed* ped);        // 0x66a860 the +0x4c route round the vehicle to the door
    CTask* CreateSubTask(int type, CPed* ped); // 0x66fbd0
    int field_c;                               // +0xc
    int field_10;                              // +0x10
    unsigned char field_14;                    // +0x14
    char pad_15[0x3];
    float field_18; // +0x18
    float field_1c; // +0x1c
    float field_20; // +0x20
    int field_24;   // +0x24
    char pad_28[0xc];
    int field_34;     // +0x34 a door position was computed (ctor 0x66a6a0 zeroes it; EnterCar::ControlSubTask reads it)
    CVector field_38; // +0x38 the door position (ctor stores the float on the stack three times)
    int field_44;     // +0x44
    char pad_48[0x7];
    char field_4f; // +0x4f
};
typedef char CTaskComplexGoToCarDoorAndStandStill_size_check[sizeof(CTaskComplexGoToCarDoorAndStandStill) == 0x50 || sizeof(void*) != 4 ? 1 : -1]; // Clone 0x66ea60

class CTaskComplexGoToPointAiming : public CTaskComplex { // vtable 0x8baf9c
public:
    CTaskComplexGoToPointAiming(int moveState, CVector* target, CEntity* aimAt, CVector aimPos, float radius,
                                float radius2); // 0x691f50
    void* ControlSubTask(void* p);              // 0x6921d0
    void* CreateFirstSubTask(void* p);          // 0x697a10
    CTask* Clone();                             // 0x696830
    ~CTaskComplexGoToPointAiming();
    int GetTaskType();
    void* CreateNextSubTask(void*);
    bool Func_691ea0(void* ped, int priority, void* ev);       // 0x691ea0 (unreferenced; next to this class)
    CTask* CreateSubTask(int type);                            // 0x6920c0
    void SetTarget(CVector* p, float r, float r2, bool force); // 0x690be0
    int field_c;                                               // +0xc move state
    CEntity* field_10;                                         // +0x10 aimed at
    CVector field_14;                                          // +0x14 aim position
    CVector field_20;                                          // +0x20 target
    float field_2c;                                            // +0x2c radius
    float field_30;                                            // +0x30
    unsigned char field_34;                                    // +0x34 flag 1: new target
};

class CTaskComplexGoToPointAndStandStill : public CTaskComplex { // vtable 0x8baf3c
public:
    CTaskComplexGoToPointAndStandStill(int, CVector*, float, float, unsigned char, unsigned char); // 0x691820
    void* Ctor_691820(int, CVector*, float, float, unsigned char, unsigned char); // 0x691820, the constructor called as a member on raw memory (returns this)
    ~CTaskComplexGoToPointAndStandStill() {}
    void SetTarget(CVector* p, float r, float r2, char force);                     // 0x46fdd0 (flag 4 of +0x24 unless unchanged)
    void Func_691970(class CTaskSimpleGoToPoint* t, void* ped, float r, float r2); // 0x691970 the go-to's move state by distance
    CTask* CreateSubTask(int type, void* ped);                                     // 0x691a00
    int GetTaskType();
    CTask* Clone();
    void* CreateNextSubTask(void*);
    void* CreateFirstSubTask(void*);
    void* ControlSubTask(void*);
    int field_c;                   // +0xc
    CVector field_10;              // +0x10 target (ctor 0x691820 copies the point here)
    float field_1c;                // +0x1c
    float field_20;                // +0x20
    unsigned char field_24_b0 : 1; // +0x24
    unsigned char field_24_b1 : 1; // +0x24
    unsigned char : 6;
};

class CTaskComplexGoToPointAndStandStillTimed : public CTaskComplexGoToPointAndStandStill { // vtable 0x8baf6c
public:
    CTaskComplexGoToPointAndStandStillTimed(int moveState, CVector* pos, float r, float r2, int time)
        : CTaskComplexGoToPointAndStandStill(moveState, pos, r, r2, 0, 0), field_28(time), timerStart(0),
          timerLength(0), timerSet(false), timerReset(false) {} // 0x691db0
    ~CTaskComplexGoToPointAndStandStillTimed() {}
    CTask* Clone();                              // 0x6969e0
    void StopTimer(void* ev);                    // 0x691e70
    bool MakeAbortable(void* a, int b, void* c); // 0x691e10
    void* CreateFirstSubTask(void* ped);         // 0x697900
    void* ControlSubTask(void* ped);             // 0x697920
    int field_28;                                // +0x28 time (<0: none)
    unsigned timerStart;                         // +0x2c
    unsigned timerLength;                        // +0x30
    bool timerSet;                               // +0x34
    bool timerReset;                             // +0x35 restart from now on the next check
};

class CTaskComplexGoToPointAndStandStillAndAchieveHeading : public CTaskComplex { // vtable 0x8baffc
public:
    CTaskComplexGoToPointAndStandStillAndAchieveHeading(int moveState, CVector* target, float heading, float radius,
                                                        float a, float b); // 0x692560
    ~CTaskComplexGoToPointAndStandStillAndAchieveHeading() {}
    int GetTaskType();
    CTask* Clone();                                                                        // 0x696a80
    void* CreateNextSubTask(void* ped);                                                    // 0x697c80
    void* CreateFirstSubTask(void* ped);                                                   // 0x697d80
    void* ControlSubTask(void* ped);                                                       // 0x692740
    CTask* CreateSubTask(int type);                                                        // 0x6925d0
    void SetTarget(CVector* p, float radius, float heading, float a, float b, bool force); // 0x690c70
    int field_c;                                                                           // +0xc move state
    CVector field_10;                                                                      // +0x10 target
    float field_1c;                                                                        // +0x1c radius
    float field_20;                                                                        // +0x20 heading (CTaskSimpleAchieveHeading's three floats)
    float field_24;                                                                        // +0x24
    float field_28;                                                                        // +0x28
    unsigned char field_2c;                                                                // +0x2c flag 1: new target
};

class CTaskComplexGoToPointAnyMeans : public CTaskComplex { // vtable 0x8bb124
public:
    ~CTaskComplexGoToPointAnyMeans();
    CTaskComplexGoToPointAnyMeans(int, int*, int, float, int);                          // 0x695030 (move state, target, vehicle, radius, model)
    CTaskComplexGoToPointAnyMeans(int moveState, int* target, float radius, int model); // 0x694fd0
    int GetTaskType();
    CTask* Clone();
    void* CreateNextSubTask(void*);  // 0x69d3f0
    void* CreateFirstSubTask(void*); // 0x69d650
    void* ControlSubTask(void*);     // 0x69d800
    int field_c;                     // +0xc target (a CVector)
    float field_10;                  // +0x10
    float field_14;                  // +0x14
    int field_18;                    // +0x18 move state
    float field_1c;                  // +0x1c radius
    int field_20;                    // +0x20 the vehicle (referenced)
    int field_24;                    // +0x24 a car model to create (-1: none)
    unsigned timerStart;             // +0x28
    unsigned timerLength;            // +0x2c
    bool timerSet;                   // +0x30
    bool timerReset;                 // +0x31
    char pad_32;
    char field_33; // +0x33
};

class CTaskComplexGoToPointShooting : public CTaskComplexGoToPointAiming { // vtable 0x8bafcc
public:
    CTaskComplexGoToPointShooting(int moveState, CVector* target, CEntity* aimAt, CVector aimPos, float radius,
                                  float radius2)
        : CTaskComplexGoToPointAiming(moveState, target, aimAt, aimPos, radius, radius2) {} // 0x6924a0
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
    bool MakeAbortable(void* a, int b, void* c); // 0x695510
    void* CreateNextSubTask(void* ped);          // 0x695a00
    void* CreateFirstSubTask(void* ped);         // 0x695630
    void* ControlSubTask(void* ped);             // 0x695b20
    CEntity* field_c;                            // +0xc the door (referenced)
    CVector field_10;                            // +0x10 in front of the door
    CVector field_1c;                            // +0x1c through it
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
    void* CreateNextSubTask(void* p);
    bool MakeAbortable(void*, int, void*);
    void* CreateFirstSubTask(void*); // 0x6540e0
    void* ControlSubTask(void*);
    int field_c; // +0xc
};

class CTaskComplexHitPedWithCar : public CTaskComplex { // vtable 0x8ba394
public:
    void* CreateFirstSubTask(void* p);                  // 0x67cfd0
    void* CreateNextSubTask(void* p);                   // 0x67ebb0
    CTask* CreateSubTask(int type);                     // 0x67cd80
    CTask* Clone();                                     // 0x67c1d0
    CTaskComplexHitPedWithCar(CEntity* e, float f); // 0x67a000
    ~CTaskComplexHitPedWithCar();
    int GetTaskType();
    void* ControlSubTask(void* p);
    CEntity* field_c;            // +0xc
    float field_10;              // +0x10
    int field_14;                // +0x14
    int field_18;                // +0x18 1000 in the ctor
    CVector field_1c;            // +0x1c the evasive step's position
    bool Func_67a130(void* ped); // 0x67a130 (a hurt rather than an evasive step)
    bool Func_67a0f0(void* ped); // 0x67a0f0 (the +0x10 test of Func_67a130; no caller in the exe)
};
typedef char CTaskComplexHitPedWithCar_size_check[sizeof(CTaskComplexHitPedWithCar) == 0x28 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexHitResponse : public CTaskComplex { // vtable 0x8b8f74
public:
    CTask* Clone(); // 0x658bc0
    ~CTaskComplexHitResponse() {}
    CTaskComplexHitResponse(int);
    int GetTaskType();
    void* CreateNextSubTask(void* p);
    void* ControlSubTask(void* p);
    void* CreateFirstSubTask(void*);
    int field_c; // +0xc
};

class CTaskComplexInAirAndLand : public CTaskComplex { // vtable 0x8bb6d4
public:
    ~CTaskComplexInAirAndLand() {}
    CTaskComplexInAirAndLand(char, char);
    CTask* Clone(); // 0x6a7ec0
    int GetTaskType();
    void* CreateNextSubTask(void* ped);  // 0x6a8970
    void* CreateFirstSubTask(void* ped); // 0x6a88f0
    void* ControlSubTask(void* ped);     // 0x6a8e70
    char field_c;                        // +0xc
    char field_d;                        // +0xd
    char field_e;                        // +0xe
};

class CTaskComplexInWater : public CTaskComplex { // vtable 0x8b9494
public:
    ~CTaskComplexInWater() {}
    CTaskComplexInWater();
    int GetTaskType();
    void* ControlSubTask(void* p);
    CTask* Clone();
    void* CreateNextSubTask(void*);
    void* CreateFirstSubTask(void*);

public:
};

class CTaskComplexInvestigateDeadPed : public CTaskComplex { // vtable 0x8bc088
public:
    void* ControlSubTask(void* p);     // 0x6c6c50
    void* CreateFirstSubTask(void* p); // 0x6c6b60
    void* CreateNextSubTask(void* p);  // 0x6c68b0
    CTask* Clone();                    // 0x6c65d0
    ~CTaskComplexInvestigateDeadPed();
    int GetTaskType();
    CTaskComplexInvestigateDeadPed(CPed* ped); // 0x6c5ce0
    void Ctor_6c5ce0(void* ped);                      // 0x6c5ce0, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    void Func_6c5dd0(CPed* ped, CVector* out);        // 0x6c5dd0 a point beside the dead ped, towards ped
    CTask* CreateSubTask(int type, CPed* ped);        // 0x6c5ea0
    CPed* field_c;                                    // +0xc the dead ped
    CTimer field_10;                                  // +0x10
    CVector field_1c;                                 // +0x1c
    float field_28;                                   // +0x28 heading
    CVector field_2c;                                 // +0x2c
    int field_38;                                     // +0x38 time
};

class CTaskComplexInvestigateDisturbance : public CTaskComplex { // vtable 0x8bb1e4
public:
    void* CreateFirstSubTask(void* p);                                  // 0x6961b0
    void* CreateNextSubTask(void* p);                                   // 0x69fc30
    bool MakeAbortable(void* a, int b, void* c);                        // 0x696190
    CTask* Clone();                                                     // 0x696f80
    CTaskComplexInvestigateDisturbance(CVector* pos, CEntity* ent); // 0x6960b0
    void Ctor_6960b0(CVector* pos, void* entity);                       // 0x6960b0, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    ~CTaskComplexInvestigateDisturbance();
    int GetTaskType();
    void* ControlSubTask(void* p);
    char pad_c[0xc];
    CEntity* field_18;     // +0x18
};

class CTaskComplexKillAllThreats : public CTaskComplex { // vtable 0x8b887c
public:
    ~CTaskComplexKillAllThreats() {}
    CTaskComplexKillAllThreats(int, int, int);
    CPed* Func_6421a0(CPed* ped); // 0x6421a0 the first threat the ped's scanner list (+0x130 of the intelligence) shows
    int GetTaskType();
    void* ControlSubTask(void* p);
    CTask* Clone();
    void* CreateNextSubTask(void*);  // 0x64a320
    void* CreateFirstSubTask(void*); // 0x64a3e0
    int field_c;                     // +0xc
    int field_10;                    // +0x10
    int field_14;                    // +0x14
};

class CTaskComplexKillCriminal : public CTaskComplex { // vtable 0x8bbcfc
public:
    CTaskComplexKillCriminal(int, int); // 0x6b9020
    void Ctor_6b9020(int a, int b);     // 0x6b9020, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(void*, int, void*);
    void* CreateNextSubTask(void*);
    void* CreateFirstSubTask(void*);
    void* ControlSubTask(void*);
    char* field_c; // +0xc
    char pad_10[0xf];
    char field_1f; // +0x1f
};

class CTaskComplexKillPedFromBoat : public CTaskComplex { // vtable 0x8b8904
public:
    void* ControlSubTask(void* p);     // 0x642950
    void* CreateFirstSubTask(void* p); // 0x6428d0
    void* CreateNextSubTask(void* p);  // 0x642860
    CTask* Clone();                    // 0x643a10
    ~CTaskComplexKillPedFromBoat();
    int GetTaskType();
    CTaskComplexKillPedFromBoat(CPed* target); // 0x642790
    CPed* field_c;                                    // +0xc
};

class CTaskComplexKillPedGroupOnFoot : public CTaskComplex { // vtable 0x8b88ac
public:
    void* CreateFirstSubTask(void* p); // 0x64a680
    void* CreateNextSubTask(void* p);  // 0x64a550
    CTask* Clone();                    // 0x6438f0
    ~CTaskComplexKillPedGroupOnFoot();
    int GetTaskType();
    void* ControlSubTask(void* p);
    CTaskComplexKillPedGroupOnFoot(int group, CPed* ped); // 0x642200
    CTask* Func_6422e0(int type, CPed* ped);                     // 0x6422e0 builds the sub task of a type
    CPed* Func_642410(CPed* ped, char b);                        // 0x642410 the nearest live member of the group to attack
    int field_c;                                                 // +0xc the ped group (index)
    CPed* field_10;                                              // +0x10
};

class CTaskComplexKillPedOnFoot : public CTaskComplex { // vtable 0x8b86cc
public:
    void* ControlSubTask(void* p);               // 0x646b90
    void* CreateFirstSubTask(void* p);           // 0x64ca10
    void* CreateNextSubTask(void* p);            // 0x64c4b0
    bool MakeAbortable(void* a, int b, void* c); // 0x646700
    CTask* Clone();                              // 0x6433d0
    ~CTaskComplexKillPedOnFoot();
    int GetTaskType();
    CTaskComplexKillPedOnFoot(CPed* target, int a, int b, int c, int d, char e); // 0x640c70
    void Ctor_640c70(void* e, int time, int a, int b, int c, int d);                    // 0x640c70, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    CTask* Func_646740(int type, CPed* ped);                                            // 0x646740 builds the sub task of a type
    unsigned char field_c;                                                              // +0xc flags (bit 2 set, bits 3-6 cleared by the ctor)
    char pad_d[0x3];
    CPed* field_10; // +0x10 the target
    int field_14;          // +0x14
    int field_18;          // +0x18
    int field_1c;          // +0x1c
    char field_20;         // +0x20
    char pad_21[0x3];
    int field_24;  // +0x24 start time
    int field_28;  // +0x28
    int field_2c;  // +0x2c a timer (start, +0x30 duration, +0x34 started; CTimer::IsOutOfTime 0x422000)
    int field_30;  // +0x30
    char field_34; // +0x34
    char field_35; // +0x35
    char pad_36[0x2];
};
typedef char CTaskComplexKillPedOnFoot_size_check[sizeof(CTaskComplexKillPedOnFoot) == 0x38 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexKillPedOnFootArmed : public CTaskComplex { // vtable 0x8b8760
public:
    void* ControlSubTask(void* p);               // 0x64e600
    void* CreateFirstSubTask(void* p);           // 0x64d790
    void* CreateNextSubTask(void* p);            // 0x64da60
    bool MakeAbortable(void* a, int b, void* c); // 0x6411a0
    CTask* Clone();                              // 0x643570
    ~CTaskComplexKillPedOnFootArmed();
    int GetTaskType();
    CTaskComplexKillPedOnFootArmed(CPed* target, int a, int b, int c, char d); // 0x641080
    bool Func_641200(CPed* ped);                                                      // 0x641200 the ped is in its group leader's (a player's) line of fire
    bool Func_641460(CPed* ped);                                                      // 0x641460 line of sight to the target (rechecked on a timer)
    CTask* Func_647ae0(int type, CPed* ped);                                          // 0x647ae0 builds the sub task of a type
    CPed* field_c;                                                             // +0xc the target
    int field_10;                                                                     // +0x10
    int field_14;                                                                     // +0x14
    int field_18;                                                                     // +0x18
    int field_1c;                                                                     // +0x1c
    int field_20;                                                                     // +0x20
    int field_24;                                                                     // +0x24
    int field_28;                                                                     // +0x28
    int field_2c;                                                                     // +0x2c
    char field_30;                                                                    // +0x30
    char pad_31;
    char field_32; // +0x32 (+0x32..+0x35 cleared as one dword by the ctor)
    char field_33; // +0x33 (from the parent's flag bit 0, 0x646b90)
    char field_34; // +0x34
    char field_35; // +0x35 (copied by Clone)
    char pad_36[0x2];
    CVector field_38; // +0x38
    CVector field_44; // +0x44
    int field_50;     // +0x50
    int field_54;     // +0x54
    int field_58;     // +0x58
};

class CTaskComplexKillPedOnFootMelee : public CTaskComplex { // vtable 0x8b872c
public:
    void* ControlSubTask(void* p);               // 0x647850
    void* CreateFirstSubTask(void* p);           // 0x64d5b0
    void* CreateNextSubTask(void* p);            // 0x64d340
    bool MakeAbortable(void* a, int b, void* c); // 0x640fe0
    CTask* Clone();                              // 0x6434c0
    ~CTaskComplexKillPedOnFootMelee();
    int GetTaskType();
    CTaskComplexKillPedOnFootMelee(CPed* target); // 0x640ef0
    CTask* Func_647560(int type, CPed* ped);             // 0x647560 builds the sub task of a type
    void Func_640ff0(CPed* ped);                         // 0x640ff0 ranges from the ped's fight combo, the target's position
    CPed* field_c;                                // +0xc the target
    CVector field_10;                                    // +0x10 the target's position
    float field_1c;                                      // +0x1c
    float field_20;                                      // +0x20
    float field_24;                                      // +0x24
    int field_28;                                        // +0x28
    int field_2c;                                        // +0x2c
    char field_30;                                       // +0x30 (from the parent's flag bit 0, 0x646b90)
    char field_31;                                       // +0x31
    char pad_32[0x2];
    int field_34; // +0x34
};

class CTaskComplexKillPedOnFootStealth : public CTaskComplexKillPedOnFoot { // vtable 0x8b86fc
public:
    CTaskComplexKillPedOnFootStealth(CPed* target); // 0x640da0
    void Ctor_640da0(void* e);                             // 0x640da0, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    ~CTaskComplexKillPedOnFootStealth() {}                 // 0x640e90 (the base dtor inlined)
    void* CreateNextSubTask(void* p);                      // 0x64cec0
    void* CreateFirstSubTask(void* p);                     // 0x64cf30
    void* ControlSubTask(void* p);                         // 0x64cf70
    int GetTaskType();
    CTask* Clone();   // 0x643460
    CVector field_38; // +0x38 the target's position
    int field_44;     // +0x44
};

class CTaskComplexLeaveAnyCar : public CTaskComplex { // vtable 0x8a21e4
public:
    ~CTaskComplexLeaveAnyCar();
    CTaskComplexLeaveAnyCar(int delay, bool a, bool b);
    void* Ctor_422340(int delay, bool a, bool b); // 0x422340, the constructor called as a member on raw memory
    CTask* Clone();
    int GetTaskType();
    void* CreateNextSubTask(void* p);  // 0x65f4f0
    void* CreateFirstSubTask(void* p); // 0x65f500
    void* ControlSubTask(void* p);     // 0x65f5d0
    int field_c;                       // +0xc, ctor argument: the delay (the third argument of the CTaskComplexLeaveCar it makes)
    bool field_10;                     // +0x10, ctor argument
    bool field_11;                     // +0x11, ctor argument
};

class CTaskComplexLeaveBoat : public CTaskComplex { // vtable 0x8b9848
public:
    // 0x65f380 out of line; inlined into 0x665650 and 0x666370
    CTaskComplexLeaveBoat(CVehicle* veh, int a) : field_c(veh), field_10(a) {
        if (veh) veh->RegisterReference((CEntity**)&field_c);
    }
    void* CreateFirstSubTask(void* p); // 0x666700
    CTask* CreateSubTask(int type);    // 0x65f470
    CTask* Clone();                    // 0x661650
    ~CTaskComplexLeaveBoat();
    int GetTaskType();
    void* CreateNextSubTask(void* p);
    void* ControlSubTask(void* p);
    CVehicle* field_c; // +0xc
    int field_10;         // +0x10 (ctor argument)
};

// the object at CTaskComplexLeaveCar +0x1c as its dtor uses it (0x676340, empty)
struct CDriveTargetDtor {
    ~CDriveTargetDtor();                    // 0x676340
    CDriveTargetDtor* Func_65db20(char a0); // 0x65db20 the scalar deleting form: calls 0x676340, deletes this when a0 bit 0 is set
};
class CTaskComplexLeaveCar : public CTaskComplex { // vtable 0x8b9818
public:
    CTaskComplexLeaveCar(CVehicle*, int, int, char, char);     // 0x65f0d0
    void* Ctor_65f0d0(CVehicle* veh, int a, int b, char c, char d); // 0x65f0d0, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    ~CTaskComplexLeaveCar();                                   // 0x65f180
    CTask* Clone();
    int GetTaskType();
    void* CreateNextSubTask(void*);         // 0x665b20
    void* CreateFirstSubTask(void*);        // 0x666370
    void* ControlSubTask(void*);            // 0x666580
    bool MakeAbortable(void*, int, void*);  // 0x6652b0
    void Func_65f210(void* ped);            // 0x65f210 opens the door for the ped (+0x20 door flags, +0x21 counted)
    void Func_65f300(CPed* ped);            // 0x65f300 +0x1c: a new drive target (zero position, door +0x10)
    void* Func_665650(int type, CPed* ped); // 0x665650 a new subtask of that task type (0 for others)
    void Func_65f2d0(CPed* a0);             // 0x65f2d0 makes the +0x10 object (0x675820 from +0xc) once; unit_664260.cpp calls it with a ped
    int field_c;                            // +0xc
    int field_10;                           // +0x10
    int field_14;                           // +0x14
    unsigned char field_18;                 // +0x18
    unsigned char field_19;                 // +0x19
    char field_1a;                          // +0x1a
    char pad_1b;
    CDriveTargetDtor* field_1c; // +0x1c a 0x1c object, deleted by the dtor
    unsigned char field_20;     // +0x20 door
    unsigned char field_21;     // +0x21 subtracted from the vehicle's +0x485 by the dtor
    char pad_22[2];
    int field_24;   // +0x24 15
    float field_28; // +0x28 4.0
    float field_2c; // +0x2c 1.0
    char field_30;  // +0x30
    char pad_31[2];
    char field_33; // +0x33
};

class CTaskComplexLeaveCarAndDie : public CTaskComplexLeaveCar { // vtable 0x8b8bc4
public:
    CTaskComplexLeaveCarAndDie(CVehicle* a0, int a1, int a2) : CTaskComplexLeaveCar(a0, a1, a2, 0, 1) { field_1a = 1; } // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    CTask* Clone();
    void* CreateFirstSubTask(void*); // 0x666770
};

class CTaskComplexLeaveCarAndFlee : public CTaskComplex { // vtable 0x8b98a8
public:
    CTaskComplexLeaveCarAndFlee(CVehicle* veh, CVector* pos, int door, int a, bool b); // 0x65f7a0 (0x28)
    void Ctor_65f7a0(void* veh, CVector* pos, int door, int delay, int a);                // 0x65f7a0, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    CTask* CreateSubTask(int type);                                                       // 0x65f8a0
    void* CreateFirstSubTask(void* p);                                                    // 0x666b40
    void* CreateNextSubTask(void* p);                                                     // 0x6669a0
    CTask* Clone();                                                                       // 0x661760
    ~CTaskComplexLeaveCarAndFlee();
    int GetTaskType();
    void* ControlSubTask(void* p);
    CVehicle* field_c; // +0xc
    int field_10;         // +0x10 the door (CTaskComplexLeaveCar's)
    CVector field_14;     // +0x14 the point to flee from
    int field_20;         // +0x20
    bool field_24;        // +0x24 flee from the vehicle instead
};

class CTaskComplexLeaveCarAndWander : public CTaskComplex { // vtable 0x8b9878
public:
    CTaskComplexLeaveCarAndWander(CVehicle* veh, int door, int a, bool b); // 0x65f5e0 (0x1c)
    void Ctor_65f5e0(void* veh, int door, int delay, int a);                  // 0x65f5e0, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    CTask* CreateSubTask(int type);                                           // 0x65f6d0
    void* CreateFirstSubTask(void* p);                                        // 0x666870
    void* CreateNextSubTask(void* p);                                         // 0x666800
    CTask* Clone();                                                           // 0x6616d0
    ~CTaskComplexLeaveCarAndWander();
    int GetTaskType();
    void* ControlSubTask(void* p);
    CVehicle* field_c; // +0xc
    int field_10;         // +0x10 the door (CTaskComplexLeaveCar's)
    int field_14;         // +0x14
    bool field_18;        // +0x18
};

class CTaskComplexLeaveCarAsPassengerWait : public CTaskComplex { // vtable 0x8b9788
public:
    CPed* Func_65ed20();                                   // 0x65ed20 the vehicle's first passenger (0 if none)
    void Func_65ed60(CPed* ped);                           // 0x65ed60 the ped set out of the driver's door and in as passenger (seat door 8)
    CTask* CreateSubTask(int type, CPed* ped);             // 0x664c00
    CTaskComplexLeaveCarAsPassengerWait(CVehicle* veh); // 0x65ec50 (0x10)
    void* ControlSubTask(void* p);                         // 0x668bc0
    void* CreateFirstSubTask(void* p);                     // 0x668b00
    void* CreateNextSubTask(void* p);                      // 0x668aa0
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
    void* CreateNextSubTask(void* p);                       // 0x6821c0
    void* CreateFirstSubTask(void* p);                      // 0x6813f0
    void* ControlSubTask(void* p);                          // 0x682570
    void Func_67ff10(CVector* pos);                         // 0x67ff10 the nearest accident (field_18)
    void Func_67ff40(CVector* pos, CListEntry_515* except); // 0x67ff40 likewise, except one
    void Func_67ff70(void* ped, void* victim);              // 0x67ff70 field_1c = between the victim's bones 0x29 / 0x33
    CTask* CreateSubTask(int type);                         // 0x67fff0
    CTask* Func_681490(void* ped, CListEntry_515* except);  // 0x681490 looks for an accident near the ped
    CVehicle* field_c;                                   // +0xc the vehicle
    CPed* field_10;                                  // +0x10
    char field_14;                                          // +0x14 the driver (enter as driver, not as passenger)
    char pad_15[3];
    CListEntry_515* field_18; // +0x18 the accident
    CVector field_1c;         // +0x1c
    char field_28;            // +0x28 left the car
};

class CTaskComplexMoveBackAndJump : public CTaskComplex { // vtable 0x8ba4a4
public:
    ~CTaskComplexMoveBackAndJump() {}
    CTaskComplexMoveBackAndJump();
    int GetTaskType();
    void* ControlSubTask(void* p);
    CTask* Clone();
    void* CreateNextSubTask(void*);
    void* CreateFirstSubTask(void*);
};

class CTaskComplexObserveTrafficLights : public CTaskComplex { // vtable 0x8b8eb0
public:
    CTaskComplexObserveTrafficLights();    // 0x653860
    ~CTaskComplexObserveTrafficLights() {} // 0x65ae00 (deleting)
    CTask* Clone();                        // 0x658a00
    int field_c;                           // +0xc
    int field_10;                          // +0x10
    short field_14;                        // +0x14
    int GetTaskType();
    bool MakeAbortable(void* a, int b, void* c);
    void* CreateNextSubTask(void* ped);  // 0x6538b0
    void* CreateFirstSubTask(void* ped); // 0x6539d0
    void* ControlSubTask(void*);
};

class CTaskComplexObserveTrafficLightsAndAchieveHeading : public CTaskComplex { // vtable 0x8b8eec
public:
    CTask* Clone(); // 0x658a70
    ~CTaskComplexObserveTrafficLightsAndAchieveHeading() {}
    CTaskComplexObserveTrafficLightsAndAchieveHeading(int, float);
    int GetTaskType();
    void* ControlSubTask(void* p);
    bool MakeAbortable(void*, int, void*);
    void* CreateNextSubTask(void*);
    void* CreateFirstSubTask(void*);
    CTask* CreateSubTask(int type); // 0x653aa0
    int field_c;                    // +0xc
    float field_10;                 // +0x10
};

class CTaskComplexOnFire : public CTaskComplex { // vtable 0x8b9284
public:
    CTask* Clone(); // 0x6596d0
    ~CTaskComplexOnFire() {}
    CTaskComplexOnFire();
    void* Func_6558a0(int type); // 0x6558a0 the sub task of a type
    int GetTaskType();
    void* CreateNextSubTask(void*);
    void* CreateFirstSubTask(void*);
    void* ControlSubTask(void*);
};

class CTaskComplexOpenDriverDoor : public CTaskComplexEnterCar { // vtable 0x8b9b34
public:
    CTaskComplexOpenDriverDoor(CVehicle* veh); // 0x6641c0
    int GetTaskType();
    CTask* Clone(); // 0x668180
};

class CTaskComplexOpenPassengerDoor : public CTaskComplexEnterCar { // vtable 0x8b9b68
public:
    CTaskComplexOpenPassengerDoor(CVehicle* veh, int door); // 0x664210 door at +0x1c
    int GetTaskType();
    CTask* Clone(); // 0x6681f0
};

class CTaskComplexPartner : public CTaskComplex { // vtable 0x8bb8f8
public:
    int GetTaskType();
    void* CreateFirstSubTask(void* p);                         // 0x6ae250
    void* ControlSubTask(void* p);                             // 0x6b0670
    virtual void StreamRequiredAnims();                        // 0x6ae680 references the anim block named at +0x5e
    ~CTaskComplexPartner();                                    // 0x6affa0
    void* CreateNextSubTask(void* p);                          // 0x6b0050
    virtual void RemoveStreamedAnims();                        // 0x6ae700 releases that anim block
    virtual void* GetPartnerSequence() = 0;                    // the derived classes' next sub task (Deal: 0x6ae7e0)
    void Func_6ae300(CPed* ped, CVector* out1, CVector* out2); // 0x6ae300 the two meeting points
    int Func_6ae610();                                         // 0x6ae610 the partner's state in its partner task
    bool Func_6ae5d0(int a0);                                  // 0x6ae5d0 the partner ped has an active task of field_34 owned by a0
    void Func_6ae640(CVector* p0);                             // 0x6ae640 copies the point p0 into field_40
    // inline in the derived ctors (0x6b0800, 0x6b08c0); the name is not stored here
    CTaskComplexPartner(const char* name, CPed* partner, bool b58, float f3c, char b5b, bool b5d, CVector pt) {
        field_3c = f3c;
        field_58 = b58;
        field_5b = b5b;
        field_40 = pt;
        field_38 = partner;
        field_5c = 0;
        field_59 = 1;
        field_5a = -1;
        field_5d = b5d;
        field_6e = 0;
        field_5e[0] = 0;
        if (partner)
            partner->RegisterReference((CEntity**)&field_38);
    }
    char pad_c[0x8];
    char field_14[0x20];   // +0x14 (CTaskComplexPartnerChat copies its name argument here)
    int field_34;          // +0x34 the partner's task type
    CPed* field_38;        // +0x38 the partner
    float field_3c;        // +0x3c
    CVector field_40;      // +0x40
    char pad_4c[0xc];
    bool field_58;       // +0x58
    char field_59;       // +0x59 state
    char field_5a;       // +0x5a
    char field_5b;       // +0x5b
    char field_5c;       // +0x5c
    char field_5d;       // +0x5d
    char field_5e[0x10]; // +0x5e anim block name ("" none)
    char field_6e;       // +0x6e anim block referenced
    char pad_6f;
    short field_70; // +0x70
    char pad_72[2];
};

class CTaskComplexPartnerChat : public CTaskComplexPartner { // vtable 0x8bba78
public:
    int GetTaskType();
    CTaskComplexPartnerChat(const char* name, CPed* partner, bool b58, float f3c, char b5b, bool b74, bool b75, CVector pt); // 0x6b08c0
    void Ctor_6b08c0(const char* name, void* target, char b, float f, int c, int d, int e, CVector v);                              // 0x6b08c0, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    ~CTaskComplexPartnerChat();                                                                                                     // 0x6b0980 (deleting: 0x6b19c0)
    static void Func_4f0270();                                                                                                      // 0x4f0270 (ends the conversation, see 0x4f00a0)
    CTask* Clone();                                                                                                                 // 0x6b1800
    bool MakeAbortable(void* a, int b, void* c);                                                                                    // 0x6af070
    void* GetPartnerSequence();                                                                                                     // 0x6b09e0
    bool field_74;                                                                                                                  // +0x74
    bool field_75;                                                                                                                  // +0x75
    char field_76;                                                                                                                  // +0x76 a conversation was started
    char pad_77;
};

class CTaskComplexPartnerDeal : public CTaskComplexPartner { // vtable 0x8bba00
public:
    CTaskComplexPartnerDeal(const char* name, CPed* partner, bool lead, float distance, CVector point); // 0x6b0740
    ~CTaskComplexPartnerDeal();                                                                                // 0x6b07f0
    CTask* Clone();                                                                                            // 0x6b16e0
    int GetTaskType();
    void* Func_6ae250(void*); // 0x6ae250
    void* CreateFirstSubTask(void*);
    void StreamRequiredAnims(); // 0x6ae770
    void* GetPartnerSequence(); // 0x6ae7e0
};
typedef char CTaskComplexPartnerDeal_size_check[sizeof(CTaskComplexPartnerDeal) == 0x74 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexPartnerGreet : public CTaskComplexPartner { // vtable 0x8bba3c
public:
    int GetTaskType();
    void* Func_6ae250(void*); // 0x6ae250
    void* CreateFirstSubTask(void*);
    CTaskComplexPartnerGreet(const char* name, CPed* partner, bool b58, float f3c, int a74, CVector pt); // 0x6b0800
    void* Ctor_6b0800(const char* name, void* target, unsigned char b, float f, int n, CVector v);              // 0x6b0800, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    ~CTaskComplexPartnerGreet();                                                                                // 0x6b08b0 (deleting: 0x6b1990)
    void Func_6b08b0();                                                                                         // 0x6b08b0, the destructor above called as a member on raw CTask::operator new memory (the callers' shape)
    CTask* Clone();                                                                                             // 0x6b1770
    void StreamRequiredAnims();                                                                                 // 0x6ae960
    void* GetPartnerSequence();                                                                                 // 0x6ae9e0
    int field_74;                                                                                               // +0x74
};

class CTaskComplexPartnerShove : public CTaskComplexPartner { // vtable 0x8bbab4
public:
    int GetTaskType();
    CTaskComplexPartnerShove(const char* name, CPed* partner, bool b58, float f3c, int b5b, CVector pt); // 0x6b0e00 (int: the original pushes b5b sign-extended, see 0x6b18a0)
    CTask* Clone();                                                                                             // 0x6b18a0
    void* GetPartnerSequence();                                                                                 // 0x6af5b0 (overrides the base's pure slot, so the class is concrete)
};

class CTaskComplexPassObject : public CTaskComplex { // vtable 0x8bac84
public:
    void* ControlSubTask(void* p);               // 0x689e50
    void* CreateFirstSubTask(void* p);           // 0x689c60
    void* CreateNextSubTask(void* p);            // 0x689b70
    bool MakeAbortable(void* a, int b, void* c); // 0x68d960
    CTask* Clone();                              // 0x68abf0
    ~CTaskComplexPassObject();
    int GetTaskType();
    CTaskComplexPassObject(CPed* partner, bool b);        // 0x689a60
    void* Ctor_689a60(CPed* a, unsigned char b);           // 0x689a60, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    CPed* field_c;                                 // +0xc the partner
    char field_10;                                        // +0x10 (0: the partner holds the object)
    char pad_11[3];
    CVector field_14;  // +0x14 the point to look / point at
    unsigned field_20; // +0x20 timer start
    unsigned field_24; // +0x24 timer length
    char field_28;     // +0x28 timer set
    char field_29;     // +0x29 timer restart
    char pad_2a[2];
    CEntity* field_2c; // +0x2c the held object (CPed::GetHeldEntity)
};

class CTaskComplexPlayHandSignalAnim : public CTaskComplex { // vtable 0x8b83e0
public:
    void* ControlSubTask(void* p);     // 0x63acd0
    void* CreateFirstSubTask(void* p); // 0x63ac00
    CTask* Clone();                    // 0x63b1c0
    ~CTaskComplexPlayHandSignalAnim(); // 0x63b620
    CTaskComplexPlayHandSignalAnim(int, float);
    int GetTaskType();
    void* CreateNextSubTask(void* p);
    int field_c;            // +0xc
    float field_10;         // +0x10
    unsigned char field_14; // +0x14
};

class CTaskComplexPolicePursuit : public CTaskComplex { // vtable 0x8bbccc
public:
    ~CTaskComplexPolicePursuit(); // 0x6ba9d0
    CTaskComplexPolicePursuit();
    void Func_6b8cf0(void* ped);               // 0x6b8cf0 (while the subtask or the choice is 0x44d)
    bool Func_6b8e00(void* ped);               // 0x6b8e00 (slot 9: a target to arrest)
    bool Func_6b8f70(void* ped);               // 0x6b8f70 (slot 10: keep the subtask)
    CTask* CreateSubTask(int type, void* ped); // 0x6baa60
    int GetTaskType();
    void* CreateNextSubTask(void* p);
    CTask* Clone();
    bool MakeAbortable(void*, int, void*);
    void* CreateFirstSubTask(void*);
    void* ControlSubTask(void*);
    char field_c; // +0xc
    char pad_d[0x3];
    int field_10; // +0x10
    int field_14; // +0x14
public:
    void Ctor_6b8c90(); // 0x6b8c90 CTaskComplexPolicePursuit (0x18)  (from unit_4c12b0.cpp)
};

class CTaskComplexPresentIDToCop : public CTaskComplex { // vtable 0x8ba664
public:
    void* CreateFirstSubTask(void* p); // 0x682ab0
    void* CreateNextSubTask(void* p);  // 0x682a50
    CTask* Clone();                    // 0x680e40
    ~CTaskComplexPresentIDToCop();
    CTaskComplexPresentIDToCop(CPed* cop); // 0x680430
    int GetTaskType();
    void* ControlSubTask(void*);
    float Func_680500(void* ped);              // 0x680500 the heading from the ped to field_c
    CTask* CreateSubTask(int type, void* ped); // 0x681670
    CPed* field_c;                               // +0xc the cop
};

class CTaskComplexProstituteSolicit : public CTaskComplex { // vtable 0x8bacfc
public:
    CTaskComplexProstituteSolicit(int); // 0x68a340
    int Func_68f7d0(int event, int ped); // 0x68f7d0 the sub task for an event id (0x2d5, 0xcb, 700, 0x2c0, 0x38b, 0x398)
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(void*, int, void*);
    void* CreateNextSubTask(void*);
    void* CreateFirstSubTask(void*);
    void* ControlSubTask(void*);
    int field_c;             // +0xc
    float field_10[3];       // +0x10 position
    int field_1c;            // +0x1c stamp
    int field_20;            // +0x20 stamp
    int field_24;            // +0x24 stamp
    unsigned short field_28; // +0x28
    unsigned short field_2a; // +0x2a timer
    unsigned short field_2c; // +0x2c flags (bit 2 set, 0x400 tested)
    char pad_2e;
    char field_2f; // +0x2f
};

class CTaskComplexReactToAttack : public CTaskComplex { // vtable 0x8b869c
public:
    void* CreateFirstSubTask(void* p);           // 0x6463d0
    bool MakeAbortable(void* a, int b, void* c); // 0x6409f0
    CTask* Clone();                              // 0x643330
    ~CTaskComplexReactToAttack();
    int GetTaskType();
    void* CreateNextSubTask(void*);
    void* ControlSubTask(void*);
    CTaskComplexReactToAttack(int a, CEntity* attacker, float f, int c, int d); // 0x640900
    CTask* Func_640a40(int type);                                                   // 0x640a40 builds the sub task of a type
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
    void* ControlSubTask(void* p);     // 0x6c7b30
    void* CreateFirstSubTask(void* p); // 0x6c7aa0
    void* CreateNextSubTask(void* p);  // 0x6c7860
    CTask* Clone();                    // 0x6c6680
    ~CTaskComplexReactToGunAimedAt();
    int GetTaskType();
    CTaskComplexReactToGunAimedAt(CPed* ped); // 0x6c60f0
    CTask* CreateSubTask(int type, CPed* ped);       // 0x6c6e10
    CPed* field_c;                            // +0xc the ped aiming
    CTimer field_10;                                 // +0x10
};

class CTaskComplexRoadRage : public CTaskComplex { // vtable 0x8b884c
public:
    void* ControlSubTask(void* p);               // 0x650420
    void* CreateFirstSubTask(void* p);           // 0x6500f0
    void* CreateNextSubTask(void* p);            // 0x650250
    bool MakeAbortable(void* a, int b, void* c); // 0x642140
    CTask* Clone();                              // 0x643780
    ~CTaskComplexRoadRage();
    int GetTaskType();
    CTaskComplexRoadRage(CPed* target); // 0x642070
    CPed* field_c;                      // +0xc
};

class CTaskComplexScreamInCarThenLeave : public CTaskComplex { // vtable 0x8b98d8
public:
    CTaskComplexScreamInCarThenLeave(CVehicle* veh, int door); // 0x65fa40 (0x20)
    void Ctor_65fa40(void* veh, int door);                        // 0x65fa40, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    CTask* CreateSubTask(int type, CPed* ped);                    // 0x666c50
    void* ControlSubTask(void* p);                                // 0x669170
    void* CreateFirstSubTask(void* p);                            // 0x6690c0
    void* CreateNextSubTask(void* p);                             // 0x669050
    bool MakeAbortable(void* a, int b, void* c);                  // 0x65fb20
    CTask* Clone();                                               // 0x661800
    ~CTaskComplexScreamInCarThenLeave();
    int GetTaskType();
    CVehicle* field_c; // +0xc
    int field_10;         // +0x10 the door (CTaskComplexLeaveCar's)
    CTimer field_14;      // +0x14
};

class CTaskComplexSeekCoverUntilTargetDead : public CTaskComplex { // vtable 0x8b8934
public:
    void* ControlSubTask(void* p);     // 0x650a30
    void* CreateFirstSubTask(void* p); // 0x650840
    CTask* Clone();                    // 0x643a90
    ~CTaskComplexSeekCoverUntilTargetDead();
    CTaskComplexSeekCoverUntilTargetDead(int);
    CTaskComplexSeekCoverUntilTargetDead(CPed* target); // 0x642b90
    CPed* Func_642c90();                                       // 0x642c90 a live member of the group (+0xc), the leader first
    CPed* Func_642d20(CPed* ped);                              // 0x642d20 the nearest armed live member of the ped's group
    int GetTaskType();
    void* CreateNextSubTask(void*);
    int field_c;  // +0xc the ped group (index), -1: a single target (+0x10)
    CPed* field_10;    // +0x10 the target
    CEntity* field_14; // +0x14 (a referenced entity)
};

class CTaskComplexSeekEntityAiming : public CTaskComplex { // vtable 0x8bbfd0
public:
    void* ControlSubTask(void* p);     // 0x6c3390
    void* CreateFirstSubTask(void* p); // 0x6c46b0
    void* CreateNextSubTask(void* p);  // 0x6c45a0
    CTask* Clone();                    // 0x6c4050
    ~CTaskComplexSeekEntityAiming();
    CTaskComplexSeekEntityAiming(CEntity* e, float r1, float r2); // 0x6c32b0
    void Ctor_6c32b0(void* e, float a, float b);                      // 0x6c32b0, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    int GetTaskType();
    CEntity* field_c; // +0xc
    float field_10;       // +0x10
    float field_14;       // +0x14
};

class CTaskComplexSequence : public CTaskComplex { // vtable 0x8b9164
public:
    CTaskComplexSequence();            // 0x654f40
    void Ctor_654f40();                // 0x654f40, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    CTask* Clone();                    // 0x611dd0
    ~CTaskComplexSequence();           // 0x65bad0 deletes the tasks
    void Func_6550e0(int i, CTask* t); // 0x6550e0 tasks[i] = t (i < 8; old one deleted), else t deleted
    void* CreateFirstSubTask(void* p); // 0x65bb70 clone of the current task
    int GetTaskType();
    void* ControlSubTask(void* p);
    bool MakeAbortable(void* a, int b, void* c);   // 0x654f80 forwards to the sub task
    void* Func_654fe0(void*, int*, int*);          // 0x654fe0 clone of the next task (wraps per field_30)
    void* Func_655060(void* a, int* idx, void* c); // 0x655060 clone of tasks[*idx] or 0
    void SetClosed(char closed);                   // 0x468520
    void Func_654f90();                            // 0x654f90 deletes the tasks, resets the index and repeat fields
    void* CreateNextSubTask(void*);
    int field_c;     // +0xc current index
    CTask* tasks[8]; // +0x10
    int field_30;    // +0x30 0: once, 1: forever, else repeat count
    int field_34;    // +0x34
    char field_38;   // +0x38
    int field_3c;    // +0x3c
public:
    bool AddTask(CTask* t); // 0x6550a0 into the first free slot (else deleted)
};

class CTaskComplexShuffleSeats : public CTaskComplex { // vtable 0x8b9a5c
public:
    CTaskComplexShuffleSeats(CVehicle* veh);    // 0x660a30 (0x2c)
    ~CTaskComplexShuffleSeats();                // 0x660aa0
    CTask* Clone();                             // 0x661c10
    int GetTaskType();
    bool MakeAbortable(void* a, int b, void* c); // 0x660b20
    void* CreateNextSubTask(void* p);            // 0x660d20
    void* CreateFirstSubTask(void* p);           // 0x667fc0
    void* ControlSubTask(void* p);               // 0x660fc0
    CTask* CreateSubTask(int type, CPed* ped);   // 0x660b50
    void Func_661020(CPed* ped);                 // 0x661020 the ped's door (+0x10) and a drive target to it (+0x24)
    CVehicle* field_c;                        // +0xc the vehicle
    int field_10;                                // +0x10 the ped's door
    int field_14;                                // +0x14 the door shuffled to
    char pad_18[0xc];
    class CDriveTarget* field_24; // +0x24 (0x676300; deleted by the dtor, DriveTarget.h)
    bool field_28;                // +0x28 aborting
};

class CTaskComplexSignalAtPed : public CTaskComplex { // vtable 0x8babec
public:
    void* ControlSubTask(void* p);     // 0x6895e0
    void* CreateFirstSubTask(void* p); // 0x689510
    void* CreateNextSubTask(void* p);  // 0x689390
    CTask* Clone();                    // 0x68aaf0
    ~CTaskComplexSignalAtPed();
    int GetTaskType();
    CTaskComplexSignalAtPed(CPed* ped, int time, bool b); // 0x689290
    CPed* field_c;                                        // +0xc the ped signalled at
    int field_10;                                                // +0x10 stand-still time (-1: random)
    char field_14;                                               // +0x14
    char field_15;                                               // +0x15 gangs anim block referenced
};

class CTaskComplexSitDownThenIdleThenStandUp : public CTaskComplex { // vtable 0x8b8e74
public:
    CTask* Clone(); // 0x658980
    ~CTaskComplexSitDownThenIdleThenStandUp();
    CTaskComplexSitDownThenIdleThenStandUp(int, char, char);
    int GetTaskType();
    bool MakeAbortable(void*, int, void*);
    void* CreateNextSubTask(void*);
    void* CreateFirstSubTask(void*);
    void* ControlSubTask(void*);
    int field_c;   // +0xc
    char field_10; // +0x10
    char field_11; // +0x11
    char field_12; // +0x12
public:
    void* Func_653540(int time, bool b, bool c); // 0x653540 CTaskComplexSitDownThenIdleThenStandUp (0x14)  (from unit_656b20.cpp)
};

class CTaskComplexSmartFleePoint : public CTaskComplex { // vtable 0x8ba884
public:
    CTaskComplexSmartFleePoint(CVector* pos, bool a1, float a2, int a3); // 0x683930
    ~CTaskComplexSmartFleePoint() {}                                     // ??_G 0x685450 stores the vtable
    CTask* Clone();                                                      // 0x684e50
    int GetTaskType();
    bool MakeAbortable(void* a, int b, void* c);       // 0x6839c0
    void* CreateNextSubTask(void* p);                  // 0x683cc0
    void* CreateFirstSubTask(void* p);                 // 0x683dd0
    void* ControlSubTask(void* p);                     // 0x683f20
    void Func_683a00(void* ped);                       // 0x683a00
    CTask* Func_683a90(int type, void* ped);           // 0x683a90 sub-task factory
    unsigned char Func_683a40(void* p);                // 0x683a40 heading from the point to p's position (p+0x14 node, else p+4)
    void Func_684240(CVector* pos, float a1, bool a2); // 0x684240
    CVector field_c;                                   // +0xc the ped's position at the start
    CVector field_18;                                  // +0x18 the point fled from
    char field_24;                                     // +0x24
    char pad_25[3];
    int field_28;   // +0x28 timer interval (ms), -1: none
    float field_2c; // +0x2c
    int field_30;   // +0x30 7 in the ctor
    int field_34;   // +0x34 timer start
    int field_38;   // +0x38 timer interval
    char field_3c;  // +0x3c timer started
    char field_3d;  // +0x3d timer to restart
    char pad_3e[2];
    unsigned char field_40; // +0x40 wander direction
    char field_41;          // +0x41
};

class CTaskComplexStareAtPed : public CTaskComplex { // vtable 0x8bab84
public:
    CTaskComplexStareAtPed(class CPedGroup* group, CPed* target, int duration); // 0x688a70
    void* ControlSubTask(void* p);                                              // 0x688e00
    void* CreateFirstSubTask(void* p);                                          // 0x688d50
    void* CreateNextSubTask(void* p);                                           // 0x688c50
    CTask* Clone();                                                             // 0x688b90
    ~CTaskComplexStareAtPed();
    int GetTaskType();
    class CPedGroup* group;     // +0xc
    CPed* field_10;      // +0x10
    int duration;               // +0x14
    unsigned timerStart;        // +0x18
    int timerInterval;          // +0x1c
    unsigned char timerStarted; // +0x20
    unsigned char timerReset;   // +0x21
    char pad_22[2];
    char field_24; // +0x24
    char field_25; // +0x25
};
typedef char CTaskComplexStareAtPed_size_check[sizeof(CTaskComplexStareAtPed) == 0x28 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexStealCar : public CTaskComplex { // vtable 0x8b97e8
public:
    CTaskComplexStealCar(CVehicle* veh);    // 0x65efe0 (0x20)
    void Ctor_65efe0(void* veh);               // 0x65efe0, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    CTask* CreateSubTask(int type, CPed* ped); // 0x6650b0
    void* ControlSubTask(void* p);             // 0x668f60
    void* CreateFirstSubTask(void* p);         // 0x668e40
    void* CreateNextSubTask(void* p);          // 0x668c90
    CTask* Clone();                            // 0x661540
    ~CTaskComplexStealCar();
    int GetTaskType();
    CVehicle* field_c;  // +0xc
    CTimer field_10;       // +0x10
    CPed* field_1c; // +0x1c the driver being dragged out
};

class CTaskComplexStuckInAir : public CTaskComplex { // vtable 0x8bb878
public:
    ~CTaskComplexStuckInAir() {}
    CTaskComplexStuckInAir();
    int GetTaskType();
    CTask* Clone();
    void* CreateNextSubTask(void*); // 0x6a75e0
    void* CreateFirstSubTask(void*);
    void* ControlSubTask(void*);
};

class CTaskComplexSunbathe : public CTaskComplex { // vtable 0x8b8fe8
public:
    CTaskComplexSunbathe(CEntity*, unsigned char);  // 0x6542a0
    void* Func_6542a0(CEntity* a, unsigned char b); // 0x6542a0, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(void*, int, void*);
    void* CreateNextSubTask(void*);
    void* CreateFirstSubTask(void*);
    void* ControlSubTask(void*);
    ~CTaskComplexSunbathe();                // 0x654360 (deleting 0x65b150)
    bool Func_6544a0();                     // 0x6544a0
    void* Func_65b270(int type, void* ped); // 0x65b270 the sub task of a type
    unsigned char field_c;                  // +0xc
    char field_d;                           // +0xd sunbathing
    char field_e;                           // +0xe anim block A referenced
    char field_f;                           // +0xf anim block B referenced
    char field_10;                          // +0x10
    char pad_11[3];
    CTimer field_14;            // +0x14 the sunbathing time
    int field_20;               // +0x20 anim variant (0..2)
    class CAnimBlock* field_24; // +0x24
    class CAnimBlock* field_28; // +0x28
    int field_2c;               // +0x2c anim block A index
    int field_30;               // +0x30 anim block B index
    CEntity* field_34;          // +0x34 the towel (0x6542a0 sets +0x13c of it to 5)
};
typedef char CTaskComplexSunbathe_size_check[sizeof(CTaskComplexSunbathe) == 0x38 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexTrackEntity : public CTaskComplex { // vtable 0x8baaf4
public:
    void* ControlSubTask(void* p);                                                                                                   // 0x68c200
    void* CreateFirstSubTask(void* p);                                                                                               // 0x687eb0
    void* CreateNextSubTask(void* p);                                                                                                // 0x687d10
    bool MakeAbortable(void* a, int b, void* c);                                                                                     // 0x687c30
    CTask* Clone();                                                                                                                  // 0x687c60
    CTaskComplexTrackEntity(CEntity* e, CVector offset, unsigned char a5, int a6, float a7, float a8, unsigned char a9); // 0x687b20
    ~CTaskComplexTrackEntity();
    int GetTaskType();
    void Func_687f50(int ped);                // 0x687f50
    void Func_687f30(int a0, int a1, int a2); // 0x687f30 sets +0x10, +0x14, +0x18
    void Func_688140(int a0);                 // 0x688140 smooths the +0x3c float toward a value from the +0x50 float (a0 unused)
    CEntity* field_c;                         // +0xc
    int field_10;
    int field_14;
    int field_18;
    unsigned char field_1c;
    int field_20;
    float field_24;
    float field_28;
    unsigned char field_2c;
    int field_30;
    int field_34;
    unsigned short field_38; // read as a byte (cmp byte [+0x38])
    float field_3c;
    unsigned char field_40[0x18]; // +0x40 a float, +0x44 a vector (3 floats), +0x50 a float (Func_688140, unit_688710.cpp); the object is 0x58 bytes (operator new(0x58))
};

class CTaskComplexTreatAccident : public CTaskComplex { // vtable 0x8ba604
public:
    ~CTaskComplexTreatAccident() {}
    CTaskComplexTreatAccident(int);
    int GetTaskType();
    void* ControlSubTask(void* p);
    CTask* Clone();
    void* CreateNextSubTask(void*);
    void* CreateFirstSubTask(void*);
    float Func_67fd40(void* ped);              // 0x67fd40 the heading to the accident's ped
    CTask* CreateSubTask(int type, void* ped); // 0x681220
    int field_c;                               // +0xc the accident entry (CListEntry_515*)
};

class CTaskComplexTurnToFaceEntityOrCoord : public CTaskComplex { // vtable 0x8bb154
public:
    CTaskComplexTurnToFaceEntityOrCoord(CEntity* e, float a, float b);      // 0x695120
    void* Ctor_695120(CEntity* e, float a, float b); // 0x695120, the constructor called as a member on raw memory
    CTaskComplexTurnToFaceEntityOrCoord(CVector* target, float a, float b); // 0x6951a0
    ~CTaskComplexTurnToFaceEntityOrCoord();
    int GetTaskType();
    CTask* Clone(); // 0x696d30
    void* CreateNextSubTask(void* p);
    void* CreateFirstSubTask(void* p); // 0x69a970
    void* ControlSubTask(void* p);     // 0x69aa30
    float Func_695250(void* ped);      // 0x695250 the heading towards the entity / coord
    CEntity* field_c;                  // +0xc the entity
    bool field_10;                     // +0x10 face the entity (else the coord)
    char pad_11[3];
    CVector field_14; // +0x14 the coord
    float field_20;   // +0x20
    float field_24;   // +0x24
};

class CTaskComplexUseAttractor : public CTaskComplex { // vtable 0x8b907c
public:
    CTask* Clone(); // 0x659270
    ~CTaskComplexUseAttractor() {}
    CTaskComplexUseAttractor(int);
    int GetTaskType();
    void* CreateNextSubTask(void*);  // 0x654a60
    void* CreateFirstSubTask(void*); // 0x65b640
    void* ControlSubTask(void*);     // 0x654b20
    int field_c;                     // +0xc the CPedAttractor
};

class CTaskComplexUseAttractorPartner : public CTaskComplex { // vtable 0x8b9224
public:
    CTask* Clone(); // 0x659600
    ~CTaskComplexUseAttractorPartner() {}
    CTaskComplexUseAttractorPartner(char, int);
    int GetTaskType();
    void* CreateNextSubTask(void* p);
    void* ControlSubTask(void* p);
    void* CreateFirstSubTask(void*);
    char field_c; // +0xc
    char pad_d[0x3];
    int field_10; // +0x10
};

class CTaskComplexUseClosestFreeScriptedAttractor : public CTaskComplex { // vtable 0x8b93c0
public:
    ~CTaskComplexUseClosestFreeScriptedAttractor() TASK_DTOR_BODY // 0x656bd0
        CTaskComplexUseClosestFreeScriptedAttractor(int);         // 0x656ba0
    void Ctor_656ba0(int a);                                      // 0x656ba0, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    CTask* Clone();
    int GetTaskType();
    void* CreateNextSubTask(void* p);
    void* CreateFirstSubTask(void*);
    void* ControlSubTask(void* p);
    int field_c; // +0xc
};

class CTaskComplexUseClosestFreeScriptedAttractorRun : public CTaskComplexUseClosestFreeScriptedAttractor { // vtable 0x8a5460
public:
    CTaskComplexUseClosestFreeScriptedAttractorRun() : CTaskComplexUseClosestFreeScriptedAttractor(0) { field_c = 6; } // inline: rebuilt from the copy in Vfunc1
    ~CTaskComplexUseClosestFreeScriptedAttractorRun() {}                                                               // explicit: the deleting dtor stores this vtable, then calls the base dtor
    int GetTaskType();
    CTask* Clone();

public:
    void Ctor_4c1780(); // 0x4c1780  (from EventHandler.cpp)
};

class CTaskComplexUseClosestFreeScriptedAttractorSprint : public CTaskComplexUseClosestFreeScriptedAttractor { // vtable 0x8a5490
public:
    CTaskComplexUseClosestFreeScriptedAttractorSprint() : CTaskComplexUseClosestFreeScriptedAttractor(0) { field_c = 7; } // inline: rebuilt from the copy in Vfunc1
    ~CTaskComplexUseClosestFreeScriptedAttractorSprint() {}                                                               // explicit: the deleting dtor stores this vtable, then calls the base dtor
    int GetTaskType();
    CTask* Clone();

public:
    void Ctor_4c1850(); // 0x4c1850  (from EventHandler.cpp)
};

class CTaskComplexUseEffect : public CTaskComplex { // vtable 0x8b9018 (0x24)
public:
    CTaskComplexUseEffect(char* fx, CEntity* e); // 0x654510
    void Ctor_654510(void* fx, void* entity);    // 0x654510, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    ~CTaskComplexUseEffect();                    // 0x654590 (deleting 0x65b550)
    CTask* Clone();                              // 0x658cf0
    int GetTaskType();
    bool MakeAbortable(void* ped, int prio, void* event); // 0x654610
    void* CreateNextSubTask(void* ped);                   // 0x654750
    void* CreateFirstSubTask(void* ped);                  // 0x654790
    void* ControlSubTask(void* ped);                      // 0x654890
    char* field_c;                                        // +0xc the 2d effect
    CEntity* field_10;                                    // +0x10 its entity (registered)
    class CPedAttractor* field_14;                        // +0x14 the attractor in use
    CEntity* field_18;                                    // +0x18 the ped (registered)
    int field_1c;                                         // +0x1c 4
    bool field_20;                                        // +0x20 do not use the attractor again
};

class CTaskComplexUseEffectRunning : public CTaskComplexUseEffect { // vtable 0x8b954c
public:
    CTaskComplexUseEffectRunning(char* fx, CEntity* e); // 0x658d80
    ~CTaskComplexUseEffectRunning();                    // 0x658e10
    int GetTaskType();
    CTask* Clone(); // 0x658e90
};

class CTaskComplexUseEffectSprinting : public CTaskComplexUseEffect { // vtable 0x8b957c
public:
    CTaskComplexUseEffectSprinting(char* fx, CEntity* e); // 0x658fc0
    ~CTaskComplexUseEffectSprinting();                    // 0x659050
    int GetTaskType();
    CTask* Clone(); // 0x6590d0
};

class CTaskComplexUseGoggles : public CTaskComplex { // vtable 0x8b944c
public:
    ~CTaskComplexUseGoggles() {}
    CTaskComplexUseGoggles();
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(void*, int, void*);
    void* CreateNextSubTask(void*);
    void* CreateFirstSubTask(void*);
    void* ControlSubTask(void*);
};

class CTaskComplexUseMobilePhone : public CTaskComplex { // vtable 0x8b93f0
public:
    CTaskComplexUseMobilePhone(int time) : field_c(time), field_10(0), field_14(0), field_18(0), field_19(0), field_1c(0), field_1d(0) {} // inlined in Clone (out of line: the raw ctor in unit_656b20.cpp)
    int GetTaskType();
    CTask* Clone();                                 // 0x6598d0
    bool MakeAbortable(void* ped, int b, void* ev); // 0x656df0
    void* CreateNextSubTask(void* ped);             // 0x656f00
    void* CreateFirstSubTask(void* ped);            // 0x6570e0
    void* ControlSubTask(void* ped);                // 0x657220
    int field_c;                                    // +0xc talk time (ms, < 0: until told)
    int field_10;                                   // +0x10 start time
    int field_14;                                   // +0x14 duration
    char field_18;                                  // +0x18 timer running
    char field_19;                                  // +0x19 restart the timer
    char pad_1a[2];
    char field_1c; // +0x1c interrupted
    char field_1d; // +0x1d hung up
    char pad_1e[2];

public:
    void Func_656ee0(char* ped); // 0x656ee0  (from unit_4724f0.cpp)
    void* Func_656d50(int a);    // 0x656d50 ctor (task type 0x640)  (from unit_4724f0.cpp)
};
typedef char CTaskComplexUseMobilePhone_size_check[sizeof(CTaskComplexUseMobilePhone) == 0x20 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexUsePairedAttractor : public CTaskComplex { // vtable 0x8b91c4
public:
    CTask* Clone(); // 0x659510
    ~CTaskComplexUsePairedAttractor() {}
    CTaskComplexUsePairedAttractor(int);
    int GetTaskType();
    void* CreateNextSubTask(void*);
    void* CreateFirstSubTask(void*);
    void* ControlSubTask(void*);
    void Func_65bc10(void* ped);                       // 0x65bc10 looks for a partner at the effect's slots
    void* Func_65be70(int type, void* ped);            // 0x65be70 the sub task of a type
    void Func_655650();                                // 0x655650 drops the partner (reference, slot record and flag)
    void Func_655620(CPed* ref, char b, int c);        // 0x655620 sets the partner (referenced), the we-lead flag and the slot record
    int field_c;                                       // +0xc the CPedAttractor
    CPed* field_10;                                    // +0x10 the partner ped (referenced)
    char field_14;                                     // +0x14 we lead
    char pad_15[0x3];
    int field_18; // +0x18 the slot record (9 ints: +0xc / +0x1c sequence ids, +0x20 done flag)
    int field_1c; // +0x1c slot index (0..3)
    int field_20; // +0x20
};

class CTaskComplexUseScriptedAttractor : public CTaskComplex { // vtable 0x8b9254
public:
    CTask* Clone(); // 0x659670
    ~CTaskComplexUseScriptedAttractor() {}
    CTaskComplexUseScriptedAttractor(int);
    int GetTaskType();
    void* CreateNextSubTask(void* p);
    void* ControlSubTask(void* p);
    void* CreateFirstSubTask(void*);
    int field_c; // +0xc
public:
    void* Func_655760(void* attractor); // 0x655760 CTaskComplexUseScriptedAttractor (0x10)  (from unit_656b20.cpp)
};

class CTaskComplexUseScriptedBrain : public CTaskComplex { // vtable 0x8b951c
public:
    void* ControlSubTask(void* p);               // 0x6580e0
    void* CreateFirstSubTask(void* p);           // 0x658010
    void* CreateNextSubTask(void* p);            // 0x657f20
    bool MakeAbortable(void* a, int b, void* c); // 0x657ec0
    CTask* Clone();                              // 0x659b30
    ~CTaskComplexUseScriptedBrain();
    int GetTaskType();
    CTaskComplexUseScriptedBrain(const char* name); // 0x657e10
    void* Func_657e10(char* brain);                 // 0x657e10, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    char field_c;                                   // +0xc set when told to stop (event 0x20 with a 0xe9 task)
    char field_d[11];                               // +0xd the brain's name
    int field_18;                                   // +0x18
};

class CTaskComplexUseSequence : public CTaskComplex { // vtable 0x8b94c4
public:
    CTaskComplexUseSequence(int seq); // 0x657940 (inlined in Clone 0x6599f0)
    void Ctor_657940(int i);          // 0x657940, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    ~CTaskComplexUseSequence();       // 0x65ca60
    int GetTaskType();
    void* ControlSubTask(void* p);
    CTask* Clone();                                 // 0x6599f0
    bool MakeAbortable(void* ped, int b, void* ev); // 0x65cad0
    void* CreateNextSubTask(void* ped);             // 0x657990
    void* CreateFirstSubTask(void* ped);            // 0x6579d0
    int field_c;                                    // +0xc the sequence (index into 0xca5108), -1: none
    int field_10;                                   // +0x10 progress
    int field_14;                                   // +0x14 progress handed to a nested use-sequence task, -1: none
    int field_18;                                   // +0x18
};
typedef char CTaskComplexUseSequence_size_check[sizeof(CTaskComplexUseSequence) == 0x1c || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexUseSwatRope : public CTaskComplex { // vtable 0x8ba6c4
public:
    void* ControlSubTask(void* p);               // 0x681b50
    void* CreateFirstSubTask(void* p);           // 0x681ae0
    void* CreateNextSubTask(void* p);            // 0x681a20
    bool MakeAbortable(void* a, int b, void* c); // 0x6807a0
    CTask* Clone();                              // 0x680f50
    ~CTaskComplexUseSwatRope();                  // 0x680740
    CTaskComplexUseSwatRope(int);
    CTaskComplexUseSwatRope(int a0, CVehicle* heli); // 0x6806d0
    int GetTaskType();
    CTask* CreateSubTask(int type, void* ped); // 0x680890
    virtual bool IsInterruptable(void* ped);   // 0x6806b0 (false)
    virtual bool AbortUrgently(void* ped);     // 0x6806c0 (false)
    int field_c;                               // +0xc
    float field_10;                            // +0x10
    unsigned char field_14;                    // +0x14 bit 0: field_18 is referenced
    char pad_15[0x3];
    CVehicle* field_18; // +0x18 the helicopter
};

class CTaskComplexUseWaterCannon : public CTaskComplex { // vtable 0x8ba6fc
public:
    ~CTaskComplexUseWaterCannon() {}
    CTaskComplexUseWaterCannon(int);
    int GetTaskType();
    CTask* Clone();
    void* CreateNextSubTask(void*);
    void* CreateFirstSubTask(void*);
    void* ControlSubTask(void*);
    bool Func_680ab0(void* ped); // 0x680ab0
    int field_c;                 // +0xc the fire (CFire*)
};

class CTaskComplexWaitAtAttractor : public CTaskComplex { // vtable 0x8b904c
public:
    CTask* Clone(); // 0x659200
    ~CTaskComplexWaitAtAttractor() {}
    CTaskComplexWaitAtAttractor(int, int);
    int GetTaskType();
    void* CreateNextSubTask(void* p);
    void* ControlSubTask(void* p);
    void* CreateFirstSubTask(void*); // 0x654980
    int field_c;                     // +0xc
    int field_10;                    // +0x10
};

class CTaskComplexWaitForBackup : public CTaskComplex { // vtable 0x8bc0f8
public:
    void* CreateFirstSubTask(void* p); // 0x6c74d0
    void* CreateNextSubTask(void* p);  // 0x6c7270
    CTask* Clone();                    // 0x6c6710
    ~CTaskComplexWaitForBackup();
    int GetTaskType();
    void* ControlSubTask(void* p);
    CTaskComplexWaitForBackup(CEntity* a, CPed* b, float r); // 0x6c61c0
    CTask* CreateSubTask(int type, CPed* ped);                          // 0x6c62d0
    float field_c;                                                      // +0xc radius
    CEntity* field_10;                                                  // +0x10
    CPed* field_14;                                                     // +0x14 the backup ped
    CTimer field_18;                                                    // +0x18
};

class CTaskComplexWaitForBus : public CTaskComplex { // vtable 0x8b90dc
public:
    CTask* Clone(); // 0x659320
    ~CTaskComplexWaitForBus() {}
    CTaskComplexWaitForBus();
    int GetTaskType();
    void* ControlSubTask(void* p);
    void* CreateNextSubTask(void*); // 0x654cc0
    void* CreateFirstSubTask(void*);
    int field_c; // +0xc
public:
    void* Func_654c80(); // 0x654c80 CTaskComplexWaitForBus (0x10)  (from unit_656b20.cpp)
};

class CTaskComplexWaitForDryWeather : public CTaskComplex { // vtable 0x8b90ac
public:
    CTask* Clone(); // 0x6592d0
    ~CTaskComplexWaitForDryWeather() {}
    CTaskComplexWaitForDryWeather();
    int GetTaskType();
    void* ControlSubTask(void* p);
    void* CreateNextSubTask(void*);
    void* CreateFirstSubTask(void*); // 0x654be0
};

class CTaskComplexWaitForPed : public CTaskComplex { // vtable 0x8bb99c
public:
    void* ControlSubTask(void* p);     // 0x6af970
    void* CreateFirstSubTask(void* p); // 0x6af8e0
    CTask* Clone();                    // 0x6afe50
    ~CTaskComplexWaitForPed();
    int GetTaskType();
    bool MakeAbortable(void* a, int b, void* c);
    void* CreateNextSubTask(void* p);
    CTaskComplexWaitForPed(CPed* ped, float r, int time, char a); // 0x6af7e0
    CPed* field_c;                                                // +0xc
    float field_10;                                                      // +0x10
    int field_14;                                                        // +0x14
    char field_18;                                                       // +0x18
    int field_1c;                                                        // +0x1c timer start
    int field_20;                                                        // +0x20 timer interval
    char field_24;                                                       // +0x24 timer started
    char field_25;                                                       // +0x25 timer reset
    char pad_26[2];
    int field_28; // +0x28 frame counter (0..10)
};
typedef char CTaskComplexWaitForPed_size_check[sizeof(CTaskComplexWaitForPed) == 0x2c || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexWalkAlongsidePed : public CTaskComplex { // vtable 0x8bb96c
public:
    void* ControlSubTask(void* p);               // 0x6b1bc0
    void* CreateFirstSubTask(void* p);           // 0x6b2190
    void* CreateNextSubTask(void* p);            // 0x6b2280
    bool MakeAbortable(void* a, int b, void* c); // 0x6af7b0
    CTask* Clone();                              // 0x6afdc0
    ~CTaskComplexWalkAlongsidePed();
    int GetTaskType();
    CTaskComplexWalkAlongsidePed(CPed* ped, float r);        // 0x6af6d0
    CTask* Func_6b1a60(int type, void* ped);                 // 0x6b1a60 the sub task of a type (0x2c0 leave car, 0x38b seek the ped, 0xcb stand still)
    CPed* field_c;                                           // +0xc the ped walked with
    float field_10;                                          // +0x10
    CVector field_14;                                        // +0x14
};

class CTaskComplexWalkRoundBuildingAttempt : public CTaskComplex { // vtable 0x8ba444
public:
    void* ControlSubTask(void* p);                                                                              // 0x67f190
    void* CreateFirstSubTask(void* p);                                                                          // 0x67afe0
    void* CreateNextSubTask(void* p);                                                                           // 0x67dd40
    bool MakeAbortable(void* a, int b, void* c);                                                                // 0x67afb0
    CTask* Clone();                                                                                             // 0x67c430
    CTaskComplexWalkRoundBuildingAttempt(char moveState, CVector* target, CVector* a, CVector* b, bool headOn); // 0x67ad30
    CTaskComplexWalkRoundBuildingAttempt(char moveState, CEntity* entity, CVector* offset, CVector* a, CVector* b,
                                         bool headOn); // 0x67ae30
    ~CTaskComplexWalkRoundBuildingAttempt();
    int GetTaskType();
    CTask* CreateSubTask(int type, void* ped);       // 0x67b300
    void OffsetAlongDetourDirection(CVector* point); // 0x67b2b0
    void Func_67b1c0(CPed* ped, CVector* out);       // 0x67b1c0
    void Func_67de80(CPed* ped);                     // 0x67de80
    void Func_67ed50(void* ped);                     // 0x67ed50 (slot 10 while bit 1 is clear)
    int field_c;                                     // +0xc point route (pool 0xc018c8)
    int field_10;                                    // +0x10 point route
    CVector field_14;                                // +0x14 target (position ctor)
    CVector field_20;                                // +0x20
    CVector field_2c;                                // +0x2c flattened (z = 0) and normalised
    CEntity* field_38;                               // +0x38 entity (entity ctor)
    CVector field_3c;                                // +0x3c offset from field_38
    char field_48;                                   // +0x48 move state
    unsigned char field_49_0 : 1;                    // +0x49 bit 0 head-on
    unsigned char field_49_1 : 1;
    unsigned char field_49_2 : 1; // set by the entity ctor
    unsigned char field_49_3 : 1;
    unsigned char field_49_4 : 1;
    unsigned char field_49_5 : 1;
    char field_4a; // +0x4a
};
typedef char CTaskComplexWalkRoundBuildingAttempt_size_check[sizeof(CTaskComplexWalkRoundBuildingAttempt) == 0x4c || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexWalkRoundCar : public CTaskComplex { // vtable 0x8ba414
public:
    CTaskComplexWalkRoundCar(char moveState, CVector* target, CVehicle* car,
                             bool adjustTarget, unsigned char side); // 0x67a7e0
    void SetCar(CVehicle* car, unsigned char side);                  // 0x67a8c0
    CTask* FollowRoute(CPed* ped);                                   // 0x67a900
    float BuildRoute(CPed* ped);                                     // 0x67ab70
    float BuildUprightRoute(CPed* ped);                              // 0x67d9f0
    float Func_67ed30(CPed* ped);                                    // 0x67ed30
    void* ControlSubTask(void* p);                                   // 0x67a990
    void* CreateFirstSubTask(void* p);                               // 0x67f410
    void* CreateNextSubTask(void* p);                                // 0x67d9b0
    CTask* Clone();                                                  // 0x67c3a0
    ~CTaskComplexWalkRoundCar();
    int GetTaskType();
    bool HasDoor();        // 0x67ad10
    char field_c;          // +0xc
    unsigned char field_d; // +0xd
    unsigned char field_e; // +0xe
    char pad_f;
    CVector field_10;      // +0x10
    CVehicle* field_1c;    // +0x1c
    int field_20;          // +0x20
    unsigned field_24;     // +0x24
    unsigned field_28;     // +0x28
    char field_2c;         // +0x2c
    char field_2d;         // +0x2d
    char pad_2e[2];
    CVector field_30; // +0x30
    CVector field_3c; // +0x3c
    CVector field_48; // +0x48
    int field_54;     // +0x54
};
typedef char CTaskComplexWalkRoundCar_size_check[sizeof(CTaskComplexWalkRoundCar) == 0x58 || sizeof(void*) != 4 ? 1 : -1];

class CTaskComplexWalkRoundFire : public CTaskComplex { // vtable 0x8ba504
public:
    CTaskComplexWalkRoundFire(int moveState, CVector* fireCenter, float fireRadius, CVector* destination);
    ~CTaskComplexWalkRoundFire();
    CTask* Clone();
    int GetTaskType();
    void* CreateNextSubTask(void* p);
    void* CreateFirstSubTask(void* p);
    void* ControlSubTask(void* p);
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
    CTaskComplexWalkRoundObject(int, int*, int); // 0x67b6f0
    int GetTaskType();
    CTask* Clone();
    void* CreateNextSubTask(void*);
    void* CreateFirstSubTask(void*);
    void* ControlSubTask(void*);
    void* FollowRoute(void* ped);             // 0x67b820
    float BuildRoute(class CPed* ped);        // 0x67b8b0
    void* CreateSubTask(int type, void* ped); // 0x67b980
    int field_c;                              // +0xc
    int field_10;                             // +0x10
    char pad_14[0x8];
    int field_1c;               // +0x1c
    int field_20;               // +0x20
    unsigned timerStart;        // +0x24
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
    CTaskComplexWanderFlee(int a0, unsigned char a1) : CTaskComplexWander(a0, a1, 0, 0.5f) {} // inline: rebuilt from the copy in Vfunc1
    ~CTaskComplexWanderFlee() {}                                                              // ??_G 0x6850b0 stores the vtable
    int GetWanderType();                                                                      // 0x682f00
    void ScanForStuff(void* ped);                                                             // 0x682f10
    void* Func_69feb0(void*);                                                                 // 0x69feb0
    void* ControlSubTask(void*);
    CTask* Clone();
};

class CTaskComplexWanderMedic : public CTaskComplexWander { // vtable 0x8ba59c
public:
    CTaskComplexWanderMedic(int a0, unsigned char a1, unsigned char a2) : CTaskComplexWander(a0, a1, a2, 0.5f) {} // 0x67f9a0 (out-of-line copy)
    ~CTaskComplexWanderMedic() {}                                                                                 // ??_G 0x67fa70
    CTask* Clone();                                                                                               // 0x67f9e0
    int GetWanderType();                                                                                          // 0x67fa50
    void ScanForStuff(void* ped);                                                                                 // 0x67fa60
};

class CTaskComplexWanderGang : public CTaskComplexWander { // vtable 0x8bb2bc
public:
    CTaskComplexWanderGang(int moveState, unsigned char dir, int time, bool b, float r); // 0x699640
    CTask* Clone();                                                                      // 0x69bbf0
    int GetWanderType();                                                                 // 0x6996b0
    void ScanForStuff(void* ped);                                                        // 0x6996c0
    int field_28;                                                                        // +0x28 timer start
    int field_2c;                                                                        // +0x2c timer interval
    char field_30;                                                                       // +0x30 timer started
    char field_31;                                                                       // +0x31
    char pad_32[2];
    int field_34; // +0x34
};

class CTaskComplexWanderStandard : public CTaskComplexWander { // vtable 0x8a3ab4
public:
    CTask* Clone();                                    // 0x493e20
    int GetWanderType();                               // 0x493ec0
    void ScanForStuff(void* ped);                      // 0x69d0f0
    CTaskComplexWanderStandard(int a, char b, char c); // 0x493dd0
    void Ctor_493dd0(int a, char b, char c); // 0x493dd0, the constructor called as a member on raw memory
    void Func_694980(unsigned t);                      // 0x694980 sets field_34 (min next scan time)
    void UpdateWander(CPed* ped);                      // the body of ScanForStuff (0x69d0f0), also run by the prostitute's (0x69d240)
    bool Func_69a0a0(CPed* ped);                       // 0x69a0a0
    bool Func_699d60(CPed* ped);                       // 0x699d60
    bool Func_6947c0(CPed* ped);                       // 0x6947c0
    void Func_694740(CPed* ped);                       // 0x694740
    bool Func_6946c0(CPed* a, CPed* b);                // 0x6946c0
    ~CTaskComplexWanderStandard() {}                   // 0x493ed0 (deleting)
    CTimer field_28;                                   // +0x28 scan timer (start, length, set, reset; gta-reversed m_TaskTimer)
    unsigned field_34;                                 // +0x34 min next scan time (m_MinNextScanTimeMs)
};
typedef char CTaskComplexWanderStandard_size_check[sizeof(CTaskComplexWanderStandard) == 0x38 || sizeof(void*) != 4 ? 1 : -1]; // Clone allocates 0x38

class CTaskComplexWanderCriminal : public CTaskComplexWander { // vtable 0x8a3af4
public:
    CTask* Clone();                                    // 0x493f50
    int GetWanderType();                               // 0x493ff0
    void ScanForStuff(void* ped);                      // 0x69a340
    void Func_694d80(CPed* ped);                       // 0x694d80
    CTaskComplexWanderCriminal(int a, char b, char c); // 0x493f00
    void Ctor_493f00(int a, char b, char c); // 0x493f00, the constructor called as a member on raw memory
    ~CTaskComplexWanderCriminal() {}                   // 0x494000 (deleting)
    CTimer field_28;                                   // +0x28 scan timer (start, length, set, reset; gta-reversed m_TaskTimer)
    unsigned field_34;                                 // +0x34 min next scan time (m_MinNextScanTimeMs)
};
typedef char CTaskComplexWanderCriminal_size_check[sizeof(CTaskComplexWanderCriminal) == 0x38 || sizeof(void*) != 4 ? 1 : -1]; // Clone allocates 0x38

class CTaskComplexWanderProstitute : public CTaskComplexWanderStandard { // vtable 0x8bb32c
public:
    void* Func_69f0e0(void*); // 0x69f0e0
    void* CreateFirstSubTask(void*);
    CTask* Clone(); // 0x69ec70
    int GetWanderType();            // 0x69d1f0
    void ScanForStuff(void* ped);   // 0x69d240
    unsigned field_38;              // +0x38 next scan for passing drivers
};

class CTaskGangHasslePed : public CTaskComplex { // vtable 0x8bab54
public:
    CTaskGangHasslePed(CPed* target, int mode, int minTime, int maxTime);
    void* ControlSubTask(void* p);     // 0x688820
    void* CreateFirstSubTask(void* p); // 0x68d020
    void* CreateNextSubTask(void* p);  // 0x68cf60
    CTask* Clone();                    // 0x68aa30
    ~CTaskGangHasslePed();
    int GetTaskType();
    CPed* field_c; // +0xc
    int mode;             // +0x10
    int minTime;          // +0x14
    int maxTime;          // +0x18
    char field_1c;        // +0x1c animation block reference held
    unsigned timerStart;  // +0x20
    int timerInterval;    // +0x24
    bool timerStarted;    // +0x28
    bool timerReset;      // +0x29
public:
};
typedef char CTaskGangHasslePed_size_check[sizeof(CTaskGangHasslePed) == 0x2c || sizeof(void*) != 4 ? 1 : -1];

class CTaskGangHassleVehicle : public CTaskComplex { // vtable 0x8bab24
public:
    CTaskGangHassleVehicle(CVehicle* veh, int unused, char a, float r1, float r2); // 0x6882d0
    void* Func_6882d0(void* veh, int a, int b, float c, float d);                     // 0x6882d0, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    ~CTaskGangHassleVehicle();                                                        // 0x688370
    void Func_688370();                                                               // 0x688370, the destructor above called as a member on raw CTask::operator new memory (the callers' shape)
    CTask* Clone();                                                                   // 0x688410
    int GetTaskType();
    void* CreateNextSubTask(void* p);  // 0x6884c0
    void* CreateFirstSubTask(void* p); // 0x68dea0
    void* ControlSubTask(void* p);     // 0x68c370
    void Func_68cdc0();                // 0x68cdc0 (after a seat was taken)
    char pad_c[0x4];
    CVehicle* field_10; // +0x10 the vehicle
    int field_14;          // +0x14 seat taken in it (-1 none)
    char field_18;         // +0x18
    char pad_19[3];
    float field_1c;   // +0x1c
    float field_20;   // +0x20
    CVector field_24; // +0x24 offset tracked
    char field_30;    // +0x30 the gangs anim block referenced
    char field_31;    // +0x31 state
    char pad_32[2];
    CPed* field_34; // +0x34 the vehicle's driver
    unsigned field_38;     // +0x38 timer start
    int field_3c;          // +0x3c timer interval
    char field_40;         // +0x40 timer started
    char field_41;         // +0x41 timer reset
    char pad_42[2];
};
typedef char CTaskGangHassleVehicle_size_check[sizeof(CTaskGangHassleVehicle) == 0x44 || sizeof(void*) != 4 ? 1 : -1];

class CTaskGoToVehicleAndLean : public CTaskComplex { // vtable 0x8bac2c
public:
    void* ControlSubTask(void* p);               // 0x68e170
    void* CreateFirstSubTask(void* p);           // 0x68e030
    void* CreateNextSubTask(void* p);            // 0x68d3a0
    bool MakeAbortable(void* a, int b, void* c); // 0x68d300
    CTask* Clone();                              // 0x68ab70
    ~CTaskGoToVehicleAndLean();
    int GetTaskType();
    CTaskGoToVehicleAndLean(CVehicle* veh, int a); // 0x6896d0
    void* Func_6896d0(void* a, int b);                // 0x6896d0, the constructor above called as a member on raw CTask::operator new memory (the callers' shape)
    void Func_6897c0(void* ped);                      // 0x6897c0 frees the vehicle's lean flag, aborts the sub task
    CVector Func_68d5b0(void* ped);                   // 0x68d5b0 the lean position beside the vehicle (sets field_15)
    CVehicle* field_c;                             // +0xc the vehicle
    int field_10;                                     // +0x10
    char field_14;                                    // +0x14 gangs anim block referenced
    char field_15;                                    // +0x15 side (1: the bounding box max x)
    char pad_16[0x2];
    CVector field_18; // +0x18 lean position
public:
    void Func_689740(); // 0x689740 dtor  (from unit_617381.cpp)
};

class CTaskInteriorBeInHouse : public CTaskComplex { // vtable 0x8bb3c8
public:
    ~CTaskInteriorBeInHouse() {}
    CTaskInteriorBeInHouse(int);
    int GetTaskType();
    void* ControlSubTask(void* p);
    CTask* Clone();
    void* CreateNextSubTask(void*);  // 0x6a1670
    void* CreateFirstSubTask(void*); // 0x6a1700
    int field_c;                     // +0xc
    int field_10;                    // +0x10
    int field_14;                    // +0x14
};

class CTaskInteriorBeInOffice : public CTaskComplex { // vtable 0x8bb404
public:
    ~CTaskInteriorBeInOffice() {}
    CTaskInteriorBeInOffice(int);
    int GetTaskType();
    void* ControlSubTask(void* p);
    CTask* Clone();
    void* CreateNextSubTask(void*);  // 0x6a17b0
    void* CreateFirstSubTask(void*); // 0x6a1840
    void Func_6a0640(int* out);      // 0x6a0640
    int field_c;                     // +0xc
    int field_10;                    // +0x10
    int field_14;                    // +0x14
};

class CTaskInteriorBeInShop : public CTaskComplexWander { // vtable 0x8bb434
public:
    CTaskInteriorBeInShop(int);   // 0x6a0730
    ~CTaskInteriorBeInShop() {}   // 0x6a18c0 deleting dtor
    CTask* Clone();               // 0x6a07e0
    int GetWanderType();          // 0x6a07b0
    void ScanForStuff(void* ped); // 0x6a0840 (not written yet)
    int field_28;                 // +0x28
    int field_2c;                 // +0x2c
    unsigned char field_30;       // +0x30
    int GetTaskType();
};

class CTaskInteriorGoToInfo : public CTaskComplex { // vtable 0x8bb4b4
public:
    ~CTaskInteriorGoToInfo() {}
    CTaskInteriorGoToInfo(int, int, char);
    int GetTaskType();
    CTask* Clone();
    void* CreateNextSubTask(void*);  // 0x6a0c10
    void* CreateFirstSubTask(void*); // 0x6a1ad0
    void* ControlSubTask(void*);
    int field_c;   // +0xc
    int field_10;  // +0x10
    char field_14; // +0x14
};

class CTaskInteriorShopKeeper : public CTaskComplex { // vtable 0x8bb484
public:
    void* ControlSubTask(void* p);     // 0x6a0ac0
    void* CreateFirstSubTask(void* p); // 0x6a19a0
    void* CreateNextSubTask(void* p);  // 0x6a1930
    CTask* Clone();                    // 0x6a0a30
    ~CTaskInteriorShopKeeper() {}
    CTaskInteriorShopKeeper(int, char);
    int GetTaskType();
    char field_c; // +0xc
    char pad_d[0x3];
    int field_10;  // +0x10
    char field_14; // +0x14
    char pad_15[0x3];
    int field_18; // +0x18
    int field_1c; // +0x1c
};

class CTaskInteriorUseInfo : public CTaskComplex { // vtable 0x8bb4e4
public:
    CTaskInteriorUseInfo(int a0, int a1, int a2, char a3) {
        field_c = a0;
        field_10 = a1;
        field_14 = a2;
        field_18 = a3;
    } // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    CTask* Clone();
    bool MakeAbortable(void*, int, void*); // 0x6a0ee0
    void* CreateNextSubTask(void*);        // 0x6a1d50
    void* CreateFirstSubTask(void*);       // 0x6a0f20
    void* ControlSubTask(void*);           // 0x6a0fd0
    int field_c;                           // +0xc
    int field_10;                          // +0x10
    int field_14;                          // +0x14
    char field_18;                         // +0x18
public:
    void Ctor_6a0e00(int a, int b, int c, unsigned char d); // 0x6a0e00 CTaskInteriorUseInfo (0x1c), out-of-line copy of the inline ctor above (from unit_4c12b0.cpp)
};
extern CTaskComplexSequence gSequences[0x40]; // 0xca5108
