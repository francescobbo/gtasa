#pragma once
// Task classes derived from CTaskComplex (RTTI names; vtable addresses in comments).
// One declaration per class, unified from the per-unit declarations of the bulk lifters
// (tools/lowhang). Members are only what matched code proves; slot names: see the base headers.
#include "Task.h"
#include "Referenced.h"
#include "Vector.h"

class CTaskComplexArrestPed : public CTaskComplex { // vtable 0x8bbc9c
public:
    ~CTaskComplexArrestPed();
    int GetTaskType();
    char pad_c[0x4];
    CReferenced* field_10; // +0x10
};

class CTaskComplexAttractorPartnerWait : public CTaskComplex { // vtable 0x8b91f4
public:
    ~CTaskComplexAttractorPartnerWait() {}
    CTaskComplexAttractorPartnerWait(char, int);
    int GetTaskType();
    void* Vfunc8(void* p);
    void* Vfunc10(void* p);
    void* Vfunc9(void*);
    char field_c; // +0xc
    char pad_d[0x3];
    int field_10; // +0x10
};

class CTaskComplexAvoidEntity : public CTaskComplex { // vtable 0x8bb0b4
public:
    ~CTaskComplexAvoidEntity();
    CTaskComplexAvoidEntity(int, int, int*); // 0x6941c0
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    int field_10; // +0x10
    char pad_14[0xc];
    int field_20; // +0x20
    char pad_24[0x2f];
    char field_53; // +0x53
};

class CTaskComplexAvoidOtherPedWhileWandering : public CTaskComplex { // vtable 0x8bb06c
public:
    ~CTaskComplexAvoidOtherPedWhileWandering();
    int GetTaskType();
    CReferenced* field_c; // +0xc
};

class CTaskComplexWander : public CTaskComplex { // vtable 0x8bb02c
public:
    CTaskComplexWander(int, char, char, float); // 0x699480
    ~CTaskComplexWander();                      // 0x693530
    int GetTaskType();
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    virtual int Vfunc11() = 0;                  // a per-class constant (WanderFlee 0x682f00: 6)
    virtual void Vfunc12(void* ped) = 0;
    virtual void Vfunc13(void* ped);            // 0x6935b0 may turn the wander direction at a node
    virtual void Vfunc14(void* ped, unsigned char dir, int* prevNode, int* curNode, unsigned char* outDir); // 0x6936e0
};

class CTaskComplexWanderCop : public CTaskComplexWander { // vtable 0x8a3584
public:
};

class CTaskComplexBeCop : public CTaskComplexWanderCop { // vtable 0x8a3cec
public:
    int GetTaskType();
};

class CTaskComplexBeInCouple : public CTaskComplex { // vtable 0x8bb9cc
public:
    ~CTaskComplexBeInCouple();
    int GetTaskType();
    char pad_c[0x4];
    CReferenced* field_10; // +0x10
};

class CTaskComplexBeInGroup : public CTaskComplex { // vtable 0x8b9194
public:
    ~CTaskComplexBeInGroup() {}
    CTaskComplexBeInGroup(int, char);
    int GetTaskType();
    void Func_6554d0(void*); // 0x6554d0
    void* Func_655420(void*); // 0x655420
    void* Vfunc10(void*);
    int field_c; // +0xc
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
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void* p);
};

class CTaskComplexCarDrive : public CTaskComplex { // vtable 0x8b993c
public:
    CTask* Clone();
    int GetTaskType();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
};

class CTaskComplexCarDriveMission : public CTaskComplexCarDrive { // vtable 0x8b99b4
public:
    CTaskComplexCarDriveMission(int, int, int, int, float); // 0x6604a0
    CTask* Clone();
    int GetTaskType();
};

class CTaskComplexCarDriveMissionFleeScene : public CTaskComplexCarDriveMission { // vtable 0x8a54c0
public:
    CTaskComplexCarDriveMissionFleeScene(int a0) : CTaskComplexCarDriveMission(a0, 0, 1, 2, 40.0f) {} // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    CTask* Clone();
    int field_c; // +0xc
    char pad_10[0x1b];
    char field_2b; // +0x2b
};

class CTaskComplexCarDriveMissionKillPed : public CTaskComplexCarDriveMission { // vtable 0x8a54fc
public:
    CTaskComplexCarDriveMissionKillPed(int a0, int a1) : CTaskComplexCarDriveMission(a0, a1, 54, 3, 40.0f) {} // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    CTask* Clone();
    int field_c; // +0xc
    char pad_10[0x14];
    int field_24; // +0x24
    char pad_28[0x3];
    char field_2b; // +0x2b
};

class CTaskComplexCarDriveWander : public CTaskComplexCarDrive { // vtable 0x8b9978
public:
    int GetTaskType();
};

class CTaskComplexCarSlowBeDraggedOut : public CTaskComplex { // vtable 0x8b9ffc
public:
    CTaskComplexCarSlowBeDraggedOut(CReferenced* a0, int a1, char a2) { field_c = a0; field_10 = a1; field_14 = a2; field_18 = 0; if (field_c) field_c->AddReference(&field_c); } // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    void* Vfunc10(void* p);
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    CReferenced* field_c; // +0xc
    int field_10; // +0x10
    char field_14; // +0x14
    char pad_15[0x3];
    int field_18; // +0x18
};

class CTaskComplexCarSlowBeDraggedOutAndStandUp : public CTaskComplex { // vtable 0x8ba02c
public:
    ~CTaskComplexCarSlowBeDraggedOutAndStandUp();
    int GetTaskType();
    void* Vfunc10(void* p);
    CReferenced* field_c; // +0xc
};

class CTaskComplexChat : public CTaskComplex { // vtable 0x8bb93c
public:
    ~CTaskComplexChat();
    int GetTaskType();
    void* Vfunc8(void* p);
    char pad_c[0x4];
    CReferenced* field_10; // +0x10
};

class CTaskComplexJump : public CTaskComplex { // vtable 0x8bb7bc
public:
    ~CTaskComplexJump() {}
    CTaskComplexJump(int); // 0x6a5760
    CTask* Clone();
    int GetTaskType();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    char field_10; // +0x10
    char pad_11[0x2];
    char field_13; // +0x13
};

class CTaskComplexClimb : public CTaskComplexJump { // vtable 0x8a3758
public:
    CTaskComplexClimb() : CTaskComplexJump(1) {} // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    CTask* Clone();
};

class CTaskComplexCopInCar : public CTaskComplex { // vtable 0x8bbd2c
public:
    ~CTaskComplexCopInCar();
    CTaskComplexCopInCar(int, int, int, unsigned char); // 0x6b97e0
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
    char pad_18[0x18];
    unsigned char field_30_b0 : 1; // +0x30
    unsigned char : 7;
};

class CTaskComplexCrossRoadLookAndAchieveHeading : public CTaskComplex { // vtable 0x8b8f1c
public:
    ~CTaskComplexCrossRoadLookAndAchieveHeading() {}
    CTaskComplexCrossRoadLookAndAchieveHeading(int, float);
    int GetTaskType();
    void* Vfunc10(void* p);
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    int field_c; // +0xc
    float field_10; // +0x10
};

class CTaskComplexDestroyCar : public CTaskComplex { // vtable 0x8b87b8
public:
    ~CTaskComplexDestroyCar();
    int GetTaskType();
    char pad_c[0x4];
    CReferenced* field_10; // +0x10
};

class CTaskComplexDestroyCarArmed : public CTaskComplex { // vtable 0x8b881c
public:
    ~CTaskComplexDestroyCarArmed();
    CTaskComplexDestroyCarArmed(int, int, int, int); // 0x641f30
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    char pad_c[0x4];
    int field_10; // +0x10
    char pad_14[0x44];
    int field_58; // +0x58
    int field_5c; // +0x5c
    int field_60; // +0x60
};

class CTaskComplexDestroyCarMelee : public CTaskComplex { // vtable 0x8b87e8
public:
    ~CTaskComplexDestroyCarMelee();
    int GetTaskType();
    char pad_c[0x4];
    CReferenced* field_10; // +0x10
};

class CTaskComplexDie : public CTaskComplex { // vtable 0x8b8d64
public:
    ~CTaskComplexDie() {}
    CTaskComplexDie(int, int, int, float, float, unsigned char, unsigned char, int, unsigned char);
    int GetTaskType();
    void* Vfunc10(void* p);
    int field_c; // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
    float field_18; // +0x18
    float field_1c; // +0x1c
    int field_20; // +0x20
    int field_24; // +0x24
};

class CTaskComplexDieInCar : public CTaskComplex { // vtable 0x8b8ce4
public:
    int GetTaskType();
};

class CTaskComplexEvasiveDiveAndGetUp : public CTaskComplex { // vtable 0x8ba364
public:
    ~CTaskComplexEvasiveDiveAndGetUp();
    int GetTaskType();
    void* Vfunc10(void* p);
    CReferenced* field_c; // +0xc
};

class CTaskComplexDiveFromAttachedEntityAndGetUp : public CTaskComplexEvasiveDiveAndGetUp { // vtable 0x8a3c10
public:
    int GetTaskType();
    void* Vfunc10(void* p);
};

class CTaskComplexEnterCar : public CTaskComplex { // vtable 0x8b96c0
public:
};

class CTaskComplexDragPedFromCar : public CTaskComplexEnterCar { // vtable 0x8b9b9c
public:
    int GetTaskType();
};

class CTaskComplexDriveFireTruck : public CTaskComplex { // vtable 0x8ba694
public:
    ~CTaskComplexDriveFireTruck();
    int GetTaskType();
    CReferenced* field_c; // +0xc
    char pad_10[0x4];
    CReferenced* field_14; // +0x14
};

class CTaskComplexDrivePointRoute : public CTaskComplex { // vtable 0x8b9c44
public:
    ~CTaskComplexDrivePointRoute();
    CTaskComplexDrivePointRoute(int, int, float, int, int, float, int); // 0x667c00
    void* Vfunc10(void* p);
    int GetTaskType();
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    int field_c; // +0xc
    int field_10; // +0x10
    float field_14; // +0x14
    int field_18; // +0x18
    int field_1c; // +0x1c
    float field_20; // +0x20
    int field_24; // +0x24
    char pad_28[0x3];
    char field_2b; // +0x2b
};

class CTaskComplexDriveToPoint : public CTaskComplexCarDrive { // vtable 0x8b99f0
public:
    int GetTaskType();
};

class CTaskComplexEnterAnyCarAsDriver : public CTaskComplex { // vtable 0x8b9a2c
public:
    ~CTaskComplexEnterAnyCarAsDriver() {}
    CTaskComplexEnterAnyCarAsDriver();
    int GetTaskType();
    void* Vfunc8(void* p);
    void* Vfunc10(void* p);
    CTask* Clone();
    void* Vfunc9(void*);
};

class CTaskComplexEnterBoatAsDriver : public CTaskComplex { // vtable 0x8b97b8
public:
    ~CTaskComplexEnterBoatAsDriver();
    int GetTaskType();
    void* Vfunc10(void* p);
    CReferenced* field_c; // +0xc
};

class CTaskComplexEnterCarAsDriver : public CTaskComplexEnterCar { // vtable 0x8b9acc
public:
    int GetTaskType();
};

class CTaskComplexEnterCarAsDriverTimed : public CTaskComplex { // vtable 0x8b96f8
public:
    ~CTaskComplexEnterCarAsDriverTimed();
    int GetTaskType();
    void* Vfunc8(void* p);
    CReferenced* field_c; // +0xc
};

class CTaskComplexEnterCarAsPassenger : public CTaskComplexEnterCar { // vtable 0x8b9b00
public:
    int GetTaskType();
};

class CTaskComplexEnterCarAsPassengerTimed : public CTaskComplex { // vtable 0x8b9728
public:
    ~CTaskComplexEnterCarAsPassengerTimed();
    int GetTaskType();
    void* Vfunc8(void* p);
    CReferenced* field_c; // +0xc
};

class CTaskComplexEnterCarAsPassengerWait : public CTaskComplex { // vtable 0x8b9758
public:
    ~CTaskComplexEnterCarAsPassengerWait();
    int GetTaskType();
    CReferenced* field_c; // +0xc
    CReferenced* field_10; // +0x10
};

class CTaskComplexEvasiveCower : public CTaskComplex { // vtable 0x8ba4d4
public:
    ~CTaskComplexEvasiveCower();
    int GetTaskType();
    void* Vfunc10(void* p);
    char pad_c[0xc];
    CReferenced* field_18; // +0x18
};

class CTaskComplexEvasiveStep : public CTaskComplex { // vtable 0x8ba30c
public:
    CTaskComplexEvasiveStep(CReferenced* e, CVector* pos); // 0x6797b0
    ~CTaskComplexEvasiveStep();
    CTask* CreateSubTask(int type); // 0x6798c0
    CTask* Clone();         // 0x67c020
    int GetTaskType();
    void* Vfunc8(void* p);  // 0x6799f0
    void* Vfunc9(void* p);  // 0x679a30
    void* Vfunc10(void* p);
    CVector field_c;       // +0xc
    CReferenced* field_18; // +0x18
};

class CTaskComplexExtinguishFireOnFoot : public CTaskComplex { // vtable 0x8ba72c
public:
    int GetTaskType();
    void* Vfunc10(void* p);
};

class CTaskComplexExtinguishFires : public CTaskComplex { // vtable 0x8bc128
public:
    ~CTaskComplexExtinguishFires() {}
    CTaskComplexExtinguishFires();
    int GetTaskType();
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
};

class CTaskComplexFacial : public CTaskComplex { // vtable 0x8bbde8
public:
    CTaskComplexFacial(); // 0x6beee0
    ~CTaskComplexFacial() {}
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    char field_c;  // +0xc
    char field_d;  // +0xd
    char field_e;  // +0xe
    char pad_f;
    int field_10;  // +0x10 a requested facial type (-1: none)
    int field_14;  // +0x14 its duration
    int field_18;  // +0x18
    char pad_1c[0x3];
    char field_1f; // +0x1f
};

class CTaskComplexFallAndGetUp : public CTaskComplex { // vtable 0x8bb674
public:
    ~CTaskComplexFallAndGetUp() {}
    CTaskComplexFallAndGetUp(int, int, int);
    int GetTaskType();
    void* Vfunc10(void* p);
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    int field_c; // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
};

class CTaskComplexFallAndStayDown : public CTaskComplex { // vtable 0x8bb6a4
public:
    ~CTaskComplexFallAndStayDown() {}
    CTaskComplexFallAndStayDown(int, int);
    int GetTaskType();
    void* Vfunc10(void* p);
    void* Vfunc8(void*);
    bool Vfunc6(void*, int, void*);
    void* Vfunc9(void*);
    int field_c; // +0xc
    int field_10; // +0x10
};

class CTaskComplexFallToDeath : public CTaskComplex { // vtable 0x8bb754
public:
    CTaskComplexFallToDeath(unsigned char, int*, unsigned char, unsigned char); // 0x6a47e0
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    char pad_10[0x10];
    unsigned char field_20; // +0x20
    unsigned char : 3;
    unsigned char field_21_b3 : 1; // +0x21
    unsigned char field_21_b4 : 1; // +0x21
    unsigned char : 3;
};

class CTaskComplexSmartFleeEntity : public CTaskComplex { // vtable 0x8ba8c8
public:
    CTaskComplexSmartFleeEntity(CReferenced* e, bool a1, float a2, int a3, int a4, float a5); // 0x6842c0
    ~CTaskComplexSmartFleeEntity();
    CTask* Clone();         // 0x684ec0
    int GetTaskType();
    void* Vfunc8(void* p);  // 0x684510
    void* Vfunc9(void* p);  // 0x684570
    void* Vfunc10(void* p); // 0x684610
    CTask* CreateSubTask(int type); // 0x6843c0
    CReferenced* field_c; // +0xc the entity fled from (referenced)
    CVector field_10;     // +0x10 its position when last checked
    int field_1c;         // +0x1c
    float field_20;       // +0x20
    char field_24;        // +0x24
    char pad_25[3];
    int field_28;         // +0x28 timer interval (ms)
    float field_2c;       // +0x2c
    int field_30;         // +0x30 7 in the ctor
    int field_34;         // +0x34 timer start
    int field_38;         // +0x38 timer interval
    char field_3c;        // +0x3c timer started
    char field_3d;        // +0x3d timer to restart
};

class CTaskComplexFleeAnyMeans : public CTaskComplexSmartFleeEntity { // vtable 0x8ba93c
public:
    int GetTaskType();
};

class CTaskComplexFleeEntity : public CTaskComplex { // vtable 0x8ba844
public:
    ~CTaskComplexFleeEntity();
    int GetTaskType();
    void* Vfunc8(void*);
    int field_c; // +0xc
};

class CTaskComplexFleePoint : public CTaskComplex { // vtable 0x8ba804
public:
    int GetTaskType();
};

class CTaskComplexFleeShooting : public CTaskComplexSmartFleeEntity { // vtable 0x8ba90c
public:
    int GetTaskType();
    void* Func_684510(void*); // 0x684510
    void* Vfunc8(void*);
};

class CTaskComplexFollowLeaderAnyMeans : public CTaskComplex { // vtable 0x8bbfa0
public:
    ~CTaskComplexFollowLeaderAnyMeans();
    int GetTaskType();
    char pad_c[0x4];
    CReferenced* field_10; // +0x10
};

class CTaskComplexFollowLeaderInFormation : public CTaskComplex { // vtable 0x8bbf70
public:
    ~CTaskComplexFollowLeaderInFormation();
    int GetTaskType();
    char pad_c[0x4];
    CReferenced* field_10; // +0x10
};

class CTaskComplexFollowNodeRoute : public CTaskComplex { // vtable 0x8bb28c
public:
    ~CTaskComplexFollowNodeRoute();
    int GetTaskType();
    char pad_c[0x20];
    int field_2c; // +0x2c
    int field_30; // +0x30
};

class CTaskComplexFollowPatrolRoute : public CTaskComplex { // vtable 0x8bb2fc
public:
    int GetTaskType();
};

class CTaskComplexFollowPedFootsteps : public CTaskComplex { // vtable 0x8bc000
public:
    ~CTaskComplexFollowPedFootsteps();
    CTaskComplexFollowPedFootsteps(int); // 0x6c3560
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    char pad_10[0x8];
    int field_18; // +0x18
    char pad_1c[0x3];
    char field_1f; // +0x1f
};

class CTaskComplexFollowPointRoute : public CTaskComplex { // vtable 0x8bb254
public:
    ~CTaskComplexFollowPointRoute();
    int GetTaskType();
    char pad_c[0x14];
    int field_20; // +0x20
};

class CTaskComplexGangFollower : public CTaskComplex { // vtable 0x8baa9c
public:
    CTaskComplexGangFollower(class CPedGroup* g, CReferenced* leader, unsigned char i, CVector offset, float r); // 0x6871a0
    ~CTaskComplexGangFollower(); // 0x6872a0
    CTask* Clone();         // 0x687390
    int GetTaskType();
    CVector Func_687420();  // 0x687420 the follow offset (world space)
    bool Vfunc6(void* a, int b, void* c); // 0x687320
    void* Vfunc8(void* p);  // 0x68f230
    void* Vfunc9(void* p);  // 0x68f5e0
    void* Vfunc10(void* p); // 0x68b4e0
    class CPedGroup* field_c; // +0xc
    CReferenced* field_10; // +0x10 the leader (referenced)
    CVector field_14;     // +0x14 the leader's position
    CVector field_20;     // +0x20 offset
    CVector field_2c;     // +0x2c offset (copy)
    float field_38;       // +0x38
    unsigned char field_3c; // +0x3c index in the group
    unsigned char bit0 : 1; // +0x3d
    unsigned char bit1 : 1;
    unsigned char bit2 : 1;
    unsigned char bit3 : 1; // the leader is the player
    unsigned char bit4 : 1;
    unsigned char : 3;
    char pad_3e[2];
    int field_40;         // +0x40 timer start
    int field_44;         // +0x44 timer interval
    char field_48;        // +0x48 timer started
    char field_49;        // +0x49
};

class CTaskComplexGangJoinRespond : public CTaskComplex { // vtable 0x8baccc
public:
    ~CTaskComplexGangJoinRespond();
    CTaskComplexGangJoinRespond(char);
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    char field_c; // +0xc
    char field_d; // +0xd
};

class CTaskComplexGangLeader : public CTaskComplex { // vtable 0x8baa58
public:
    CTaskComplexGangLeader(class CPedGroup* g); // 0x6864f0
    ~CTaskComplexGangLeader();
    CTask* Clone();         // 0x68a910
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c); // 0x6865c0
    void* Vfunc8(void* p);  // 0x686610
    void* Vfunc9(void* p);  // 0x686850
    void* Vfunc10(void* p); // 0x68add0
    virtual void Vfunc11(void* ped); // 0x686860
    class CPedGroup* field_c; // +0xc
    int field_10;         // +0x10 timer start
    int field_14;         // +0x14 timer interval
    char field_18;        // +0x18 timer started
    char field_19;        // +0x19 timer to restart
    char pad_1a[2];
    int field_1c;         // +0x1c second timer
    int field_20;         // +0x20
    char field_24;        // +0x24
    char field_25;        // +0x25
    char pad_26[2];
    int field_28;         // +0x28 third timer
    int field_2c;         // +0x2c
    char field_30;        // +0x30
    char field_31;        // +0x31
    char pad_32[2];
    char field_34; // +0x34
};

class CTaskComplexGetOnBoatSeat : public CTaskComplex { // vtable 0x8ba104
public:
    ~CTaskComplexGetOnBoatSeat();
    int GetTaskType();
    void* Vfunc8(void* p);
    void* Vfunc10(void* p);
    CReferenced* field_c; // +0xc
};

class CTaskComplexGetUpAndStandStill : public CTaskComplex { // vtable 0x8bb614
public:
    ~CTaskComplexGetUpAndStandStill() {}
    CTaskComplexGetUpAndStandStill();
    int GetTaskType();
    void* Vfunc10(void* p);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
};

class CTaskComplexGoPickUpEntity : public CTaskComplex { // vtable 0x8bbeb8
public:
    int GetTaskType();
};

class CTaskComplexGoToAttractor : public CTaskComplex { // vtable 0x8bb0f4
public:
    int GetTaskType();
    void* Vfunc10(void* p);
};

class CTaskComplexGoToBoatSteeringWheel : public CTaskComplex { // vtable 0x8ba0d4
public:
    ~CTaskComplexGoToBoatSteeringWheel();
    int GetTaskType();
    void* Vfunc8(void*);
    char pad_c[0xc];
    CReferenced* field_18; // +0x18
    char field_1c; // +0x1c
};

class CTaskComplexGoToCarDoorAndStandStill : public CTaskComplex { // vtable 0x8b9c9c
public:
    CTaskComplexGoToCarDoorAndStandStill(int, int, unsigned char, int, float, float, float, int); // 0x66a6a0
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    int field_10; // +0x10
    unsigned char field_14; // +0x14
    char pad_15[0x3];
    float field_18; // +0x18
    float field_1c; // +0x1c
    float field_20; // +0x20
    int field_24; // +0x24
    char pad_28[0x1c];
    int field_44; // +0x44
    char pad_48[0x7];
    char field_4f; // +0x4f
};

class CTaskComplexGoToPointAiming : public CTaskComplex { // vtable 0x8baf9c
public:
    ~CTaskComplexGoToPointAiming();
    int GetTaskType();
    void* Vfunc8(void*);
    char pad_c[0x4];
    CReferenced* field_10; // +0x10
};

class CTaskComplexGoToPointAndStandStill : public CTaskComplex { // vtable 0x8baf3c
public:
    CTaskComplexGoToPointAndStandStill(int, int*, float, float, unsigned char, unsigned char); // 0x691820
    ~CTaskComplexGoToPointAndStandStill() {}
    void Func_691970(class CTaskSimpleGoToPoint* t, void* ped, float r, float r2); // 0x691970 the go-to's move state by distance
    CTask* CreateSubTask(int type, void* ped); // 0x691a00
    int GetTaskType();
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    int field_10; // +0x10
    char pad_14[0x8];
    float field_1c; // +0x1c
    float field_20; // +0x20
    unsigned char field_24_b0 : 1; // +0x24
    unsigned char field_24_b1 : 1; // +0x24
    unsigned char : 6;
};

class CTaskComplexGoToPointAndStandStillAndAchieveHeading : public CTaskComplex { // vtable 0x8baffc
public:
    int GetTaskType();
};

class CTaskComplexGoToPointAnyMeans : public CTaskComplex { // vtable 0x8bb124
public:
    ~CTaskComplexGoToPointAnyMeans();
    CTaskComplexGoToPointAnyMeans(int, int*, int, float, int); // 0x695030
    int GetTaskType();
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    char pad_10[0x8];
    int field_18; // +0x18
    float field_1c; // +0x1c
    int field_20; // +0x20
    int field_24; // +0x24
    char pad_28[0xb];
    char field_33; // +0x33
};

class CTaskComplexGoToPointShooting : public CTaskComplexGoToPointAiming { // vtable 0x8bafcc
public:
    int GetTaskType();
};

class CTaskComplexGotoDoorAndOpen : public CTaskComplex { // vtable 0x8bb184
public:
    int GetTaskType();
};

class CTaskComplexHitByGunResponse : public CTaskComplex { // vtable 0x8b8fa4
public:
    ~CTaskComplexHitByGunResponse() {}
    CTaskComplexHitByGunResponse(int);
    int GetTaskType();
    void* Vfunc8(void* p);
    bool Vfunc6(void*, int, void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
};

class CTaskComplexHitPedWithCar : public CTaskComplex { // vtable 0x8ba394
public:
    ~CTaskComplexHitPedWithCar();
    int GetTaskType();
    void* Vfunc10(void* p);
    CReferenced* field_c; // +0xc
};

class CTaskComplexHitResponse : public CTaskComplex { // vtable 0x8b8f74
public:
    ~CTaskComplexHitResponse() {}
    CTaskComplexHitResponse(int);
    int GetTaskType();
    void* Vfunc8(void* p);
    void* Vfunc10(void* p);
    void* Vfunc9(void*);
    int field_c; // +0xc
};

class CTaskComplexInAirAndLand : public CTaskComplex { // vtable 0x8bb6d4
public:
    ~CTaskComplexInAirAndLand() {}
    CTaskComplexInAirAndLand(char, char);
    int GetTaskType();
    void* Vfunc8(void* ped);  // 0x6a8970
    void* Vfunc9(void* ped);  // 0x6a88f0
    void* Vfunc10(void* ped); // 0x6a8e70
    char field_c; // +0xc
    char field_d; // +0xd
    char field_e; // +0xe
};

class CTaskComplexInWater : public CTaskComplex { // vtable 0x8b9494
public:
    ~CTaskComplexInWater() {}
    CTaskComplexInWater();
    int GetTaskType();
    void* Vfunc10(void* p);
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
};

class CTaskComplexInvestigateDeadPed : public CTaskComplex { // vtable 0x8bc088
public:
    ~CTaskComplexInvestigateDeadPed();
    int GetTaskType();
    CReferenced* field_c; // +0xc
};

class CTaskComplexInvestigateDisturbance : public CTaskComplex { // vtable 0x8bb1e4
public:
    ~CTaskComplexInvestigateDisturbance();
    int GetTaskType();
    void* Vfunc10(void* p);
    char pad_c[0xc];
    CReferenced* field_18; // +0x18
};

class CTaskComplexKillAllThreats : public CTaskComplex { // vtable 0x8b887c
public:
    ~CTaskComplexKillAllThreats() {}
    CTaskComplexKillAllThreats(int, int, int);
    int GetTaskType();
    void* Vfunc10(void* p);
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    int field_c; // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
};

class CTaskComplexKillCriminal : public CTaskComplex { // vtable 0x8bbcfc
public:
    CTaskComplexKillCriminal(int, int); // 0x6b9020
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    char pad_10[0xf];
    char field_1f; // +0x1f
};

class CTaskComplexKillPedFromBoat : public CTaskComplex { // vtable 0x8b8904
public:
    ~CTaskComplexKillPedFromBoat();
    int GetTaskType();
    CReferenced* field_c; // +0xc
};

class CTaskComplexKillPedGroupOnFoot : public CTaskComplex { // vtable 0x8b88ac
public:
    ~CTaskComplexKillPedGroupOnFoot();
    int GetTaskType();
    void* Vfunc10(void* p);
    char pad_c[0x4];
    CReferenced* field_10; // +0x10
};

class CTaskComplexKillPedOnFoot : public CTaskComplex { // vtable 0x8b86cc
public:
    ~CTaskComplexKillPedOnFoot();
    int GetTaskType();
    char pad_c[0x4];
    CReferenced* field_10; // +0x10
};

class CTaskComplexKillPedOnFootArmed : public CTaskComplex { // vtable 0x8b8760
public:
    ~CTaskComplexKillPedOnFootArmed();
    int GetTaskType();
    CReferenced* field_c; // +0xc
};

class CTaskComplexKillPedOnFootMelee : public CTaskComplex { // vtable 0x8b872c
public:
    ~CTaskComplexKillPedOnFootMelee();
    int GetTaskType();
    CReferenced* field_c; // +0xc
};

class CTaskComplexKillPedOnFootStealth : public CTaskComplexKillPedOnFoot { // vtable 0x8b86fc
public:
    int GetTaskType();
};

class CTaskComplexLeaveAnyCar : public CTaskComplex { // vtable 0x8a21e4
public:
    ~CTaskComplexLeaveAnyCar();
    CTaskComplexLeaveAnyCar(void* p, bool a, bool b);
    CTask* Clone();
    int GetTaskType();
    void* Vfunc8(void* p);  // 0x65f4f0
    void* Vfunc9(void* p);  // 0x65f500
    void* Vfunc10(void* p); // 0x65f5d0
    void* field_c; // +0xc, ctor argument
    bool field_10; // +0x10, ctor argument
    bool field_11; // +0x11, ctor argument
};

class CTaskComplexLeaveBoat : public CTaskComplex { // vtable 0x8b9848
public:
    ~CTaskComplexLeaveBoat();
    int GetTaskType();
    void* Vfunc8(void* p);
    void* Vfunc10(void* p);
    CReferenced* field_c; // +0xc
};

class CTaskComplexLeaveCar : public CTaskComplex { // vtable 0x8b9818
public:
    CTaskComplexLeaveCar(int, int, int, char, char); // 0x65f0d0
    CTask* Clone();
    int GetTaskType();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    bool Vfunc6(void*, int, void*);
    int field_c; // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
    unsigned char field_18; // +0x18
    unsigned char field_19; // +0x19
    char field_1a; // +0x1a
    char pad_1b[0x18];
    char field_33; // +0x33
};

class CTaskComplexLeaveCarAndDie : public CTaskComplexLeaveCar { // vtable 0x8b8bc4
public:
    CTaskComplexLeaveCarAndDie(int a0, int a1, int a2) : CTaskComplexLeaveCar(a0, a1, a2, 0, 1) { field_1a = 1; } // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    CTask* Clone();
};

class CTaskComplexLeaveCarAndFlee : public CTaskComplex { // vtable 0x8b98a8
public:
    ~CTaskComplexLeaveCarAndFlee();
    int GetTaskType();
    void* Vfunc10(void* p);
    CReferenced* field_c; // +0xc
};

class CTaskComplexLeaveCarAndWander : public CTaskComplex { // vtable 0x8b9878
public:
    ~CTaskComplexLeaveCarAndWander();
    int GetTaskType();
    void* Vfunc10(void* p);
    CReferenced* field_c; // +0xc
};

class CTaskComplexLeaveCarAsPassengerWait : public CTaskComplex { // vtable 0x8b9788
public:
    ~CTaskComplexLeaveCarAsPassengerWait();
    int GetTaskType();
    CReferenced* field_c; // +0xc
};

class CTaskComplexMedicTreatInjuredPed : public CTaskComplex { // vtable 0x8ba634
public:
    int GetTaskType();
};

class CTaskComplexMoveBackAndJump : public CTaskComplex { // vtable 0x8ba4a4
public:
    ~CTaskComplexMoveBackAndJump() {}
    CTaskComplexMoveBackAndJump();
    int GetTaskType();
    void* Vfunc10(void* p);
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
};

class CTaskComplexObserveTrafficLights : public CTaskComplex { // vtable 0x8b8eb0
public:
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    void* Vfunc10(void*);
};

class CTaskComplexObserveTrafficLightsAndAchieveHeading : public CTaskComplex { // vtable 0x8b8eec
public:
    ~CTaskComplexObserveTrafficLightsAndAchieveHeading() {}
    CTaskComplexObserveTrafficLightsAndAchieveHeading(int, float);
    int GetTaskType();
    void* Vfunc10(void* p);
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    int field_c; // +0xc
    float field_10; // +0x10
};

class CTaskComplexOnFire : public CTaskComplex { // vtable 0x8b9284
public:
    ~CTaskComplexOnFire() {}
    CTaskComplexOnFire();
    int GetTaskType();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
};

class CTaskComplexOpenDriverDoor : public CTaskComplexEnterCar { // vtable 0x8b9b34
public:
    int GetTaskType();
};

class CTaskComplexOpenPassengerDoor : public CTaskComplexEnterCar { // vtable 0x8b9b68
public:
    int GetTaskType();
};

class CTaskComplexPartner : public CTaskComplex { // vtable 0x8bb8f8
public:
    int GetTaskType();
};

class CTaskComplexPartnerChat : public CTaskComplexPartner { // vtable 0x8bba78
public:
    int GetTaskType();
};

class CTaskComplexPartnerDeal : public CTaskComplexPartner { // vtable 0x8bba00
public:
    int GetTaskType();
    void* Func_6ae250(void*); // 0x6ae250
    void* Vfunc9(void*);
};

class CTaskComplexPartnerGreet : public CTaskComplexPartner { // vtable 0x8bba3c
public:
    int GetTaskType();
    void* Func_6ae250(void*); // 0x6ae250
    void* Vfunc9(void*);
};

class CTaskComplexPartnerShove : public CTaskComplexPartner { // vtable 0x8bbab4
public:
    int GetTaskType();
};

class CTaskComplexPassObject : public CTaskComplex { // vtable 0x8bac84
public:
    ~CTaskComplexPassObject();
    int GetTaskType();
    CReferenced* field_c; // +0xc
};

class CTaskComplexPlayHandSignalAnim : public CTaskComplex { // vtable 0x8b83e0
public:
    ~CTaskComplexPlayHandSignalAnim() {}
    CTaskComplexPlayHandSignalAnim(int, float);
    int GetTaskType();
    void* Vfunc8(void* p);
    int field_c; // +0xc
    float field_10; // +0x10
    unsigned char field_14; // +0x14
};

class CTaskComplexPolicePursuit : public CTaskComplex { // vtable 0x8bbccc
public:
    ~CTaskComplexPolicePursuit() {}
    CTaskComplexPolicePursuit();
    int GetTaskType();
    void* Vfunc8(void* p);
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    char field_c; // +0xc
    char pad_d[0x3];
    int field_10; // +0x10
    int field_14; // +0x14
};

class CTaskComplexPresentIDToCop : public CTaskComplex { // vtable 0x8ba664
public:
    ~CTaskComplexPresentIDToCop();
    int GetTaskType();
    void* Vfunc10(void*);
    int field_c; // +0xc
};

class CTaskComplexProstituteSolicit : public CTaskComplex { // vtable 0x8bacfc
public:
    CTaskComplexProstituteSolicit(int); // 0x68a340
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    char pad_10[0x1f];
    char field_2f; // +0x2f
};

class CTaskComplexReactToAttack : public CTaskComplex { // vtable 0x8b869c
public:
    ~CTaskComplexReactToAttack();
    int GetTaskType();
    void* Vfunc8(void*);
    void* Vfunc10(void*);
    char field_c; // +0xc
    char field_d; // +0xd
    char pad_e[0x6];
    CReferenced* field_14; // +0x14
};

class CTaskComplexReactToGunAimedAt : public CTaskComplex { // vtable 0x8bc0c8
public:
    ~CTaskComplexReactToGunAimedAt();
    int GetTaskType();
    CReferenced* field_c; // +0xc
};

class CTaskComplexRoadRage : public CTaskComplex { // vtable 0x8b884c
public:
    ~CTaskComplexRoadRage();
    int GetTaskType();
    CReferenced* field_c; // +0xc
};

class CTaskComplexScreamInCarThenLeave : public CTaskComplex { // vtable 0x8b98d8
public:
    ~CTaskComplexScreamInCarThenLeave();
    int GetTaskType();
    CReferenced* field_c; // +0xc
};

class CTaskComplexSeekCoverUntilTargetDead : public CTaskComplex { // vtable 0x8b8934
public:
    ~CTaskComplexSeekCoverUntilTargetDead();
    CTaskComplexSeekCoverUntilTargetDead(int);
    int GetTaskType();
    void* Vfunc8(void*);
    int field_c; // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
};

class CTaskComplexSeekEntityAiming : public CTaskComplex { // vtable 0x8bbfd0
public:
    ~CTaskComplexSeekEntityAiming();
    int GetTaskType();
    CReferenced* field_c; // +0xc
};

class CTaskComplexSequence : public CTaskComplex { // vtable 0x8b9164
public:
    CTaskComplexSequence(); // 0x654f40
    ~CTaskComplexSequence(); // 0x65bad0 deletes the tasks
    bool AddTask(CTask* t); // 0x6550a0 into the first free slot (else deleted)
    void* Vfunc9(void* p); // 0x65bb70 clone of the current task
    int GetTaskType();
    void* Vfunc10(void* p);
    bool Vfunc6(void* a, int b, void* c); // 0x654f80 forwards to the sub task
    void* Func_654fe0(void*, int*, int*); // 0x654fe0 clone of the next task (wraps per field_30)
    void* Vfunc8(void*);
    int field_c; // +0xc current index
    CTask* tasks[8]; // +0x10
    int field_30; // +0x30 0: once, 1: forever, else repeat count
    int field_34; // +0x34
    char field_38; // +0x38
    int field_3c; // +0x3c
};

class CTaskComplexShuffleSeats : public CTaskComplex { // vtable 0x8b9a5c
public:
    int GetTaskType();
};

class CTaskComplexSignalAtPed : public CTaskComplex { // vtable 0x8babec
public:
    ~CTaskComplexSignalAtPed();
    int GetTaskType();
    CReferenced* field_c; // +0xc
    char pad_10[0x5];
    char field_15; // +0x15
};

class CTaskComplexSitDownThenIdleThenStandUp : public CTaskComplex { // vtable 0x8b8e74
public:
    ~CTaskComplexSitDownThenIdleThenStandUp();
    CTaskComplexSitDownThenIdleThenStandUp(int, char, char);
    int GetTaskType();
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    char field_10; // +0x10
    char field_11; // +0x11
    char field_12; // +0x12
};

class CTaskComplexSmartFleePoint : public CTaskComplex { // vtable 0x8ba884
public:
    CTaskComplexSmartFleePoint(CVector* pos, bool a1, float a2, int a3); // 0x683930
    ~CTaskComplexSmartFleePoint() {} // ??_G 0x685450 stores the vtable
    CTask* Clone();         // 0x684e50
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c); // 0x6839c0
    void* Vfunc8(void* p);  // 0x683cc0
    void* Vfunc9(void* p);  // 0x683dd0
    void* Vfunc10(void* p); // 0x683f20
    void Func_683a00(void* ped); // 0x683a00
    void Func_684240(CVector* pos, float a1, bool a2); // 0x684240
    CVector field_c;      // +0xc the ped's position at the start
    CVector field_18;     // +0x18 the point fled from
    char field_24;        // +0x24
    char pad_25[3];
    int field_28;         // +0x28 timer interval (ms), -1: none
    float field_2c;       // +0x2c
    int field_30;         // +0x30 7 in the ctor
    int field_34;         // +0x34 timer start
    int field_38;         // +0x38 timer interval
    char field_3c;        // +0x3c timer started
    char field_3d;        // +0x3d timer to restart
    char pad_3e[2];
    unsigned char field_40; // +0x40 wander direction
    char field_41;        // +0x41
};

class CTaskComplexStareAtPed : public CTaskComplex { // vtable 0x8bab84
public:
    ~CTaskComplexStareAtPed();
    int GetTaskType();
    char pad_c[0x4];
    CReferenced* field_10; // +0x10
    char pad_14[0x11];
    char field_25; // +0x25
};

class CTaskComplexStealCar : public CTaskComplex { // vtable 0x8b97e8
public:
    ~CTaskComplexStealCar();
    int GetTaskType();
    CReferenced* field_c; // +0xc
    char pad_10[0xc];
    CReferenced* field_1c; // +0x1c
};

class CTaskComplexStuckInAir : public CTaskComplex { // vtable 0x8bb878
public:
    ~CTaskComplexStuckInAir() {}
    CTaskComplexStuckInAir();
    int GetTaskType();
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
};

class CTaskComplexSunbathe : public CTaskComplex { // vtable 0x8b8fe8
public:
    CTaskComplexSunbathe(int, unsigned char); // 0x6542a0
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    unsigned char field_c; // +0xc
    char pad_d[0x27];
    int field_34; // +0x34
};

class CTaskComplexTrackEntity : public CTaskComplex { // vtable 0x8baaf4
public:
    ~CTaskComplexTrackEntity();
    int GetTaskType();
    CReferenced* field_c; // +0xc
};

class CTaskComplexTreatAccident : public CTaskComplex { // vtable 0x8ba604
public:
    ~CTaskComplexTreatAccident() {}
    CTaskComplexTreatAccident(int);
    int GetTaskType();
    void* Vfunc10(void* p);
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    int field_c; // +0xc
};

class CTaskComplexTurnToFaceEntityOrCoord : public CTaskComplex { // vtable 0x8bb154
public:
    ~CTaskComplexTurnToFaceEntityOrCoord();
    int GetTaskType();
    void* Vfunc8(void* p);
    CReferenced* field_c; // +0xc
};

class CTaskComplexUseAttractor : public CTaskComplex { // vtable 0x8b907c
public:
    ~CTaskComplexUseAttractor() {}
    CTaskComplexUseAttractor(int);
    int GetTaskType();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
};

class CTaskComplexUseAttractorPartner : public CTaskComplex { // vtable 0x8b9224
public:
    ~CTaskComplexUseAttractorPartner() {}
    CTaskComplexUseAttractorPartner(char, int);
    int GetTaskType();
    void* Vfunc8(void* p);
    void* Vfunc10(void* p);
    void* Vfunc9(void*);
    char field_c; // +0xc
    char pad_d[0x3];
    int field_10; // +0x10
};

class CTaskComplexUseClosestFreeScriptedAttractor : public CTaskComplex { // vtable 0x8b93c0
public:
    ~CTaskComplexUseClosestFreeScriptedAttractor() {}
    CTaskComplexUseClosestFreeScriptedAttractor(int); // 0x656ba0
    CTask* Clone();
    int GetTaskType();
    void* Vfunc8(void* p);
    void* Vfunc9(void*);
    void* Vfunc10(void* p);
    int field_c; // +0xc
};

class CTaskComplexUseClosestFreeScriptedAttractorRun : public CTaskComplexUseClosestFreeScriptedAttractor { // vtable 0x8a5460
public:
    CTaskComplexUseClosestFreeScriptedAttractorRun() : CTaskComplexUseClosestFreeScriptedAttractor(0) { field_c = 6; } // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    CTask* Clone();
};

class CTaskComplexUseClosestFreeScriptedAttractorSprint : public CTaskComplexUseClosestFreeScriptedAttractor { // vtable 0x8a5490
public:
    CTaskComplexUseClosestFreeScriptedAttractorSprint() : CTaskComplexUseClosestFreeScriptedAttractor(0) { field_c = 7; } // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    CTask* Clone();
};

class CTaskComplexUseEffect : public CTaskComplex { // vtable 0x8b9018
public:
    int GetTaskType();
};

class CTaskComplexUseEffectRunning : public CTaskComplexUseEffect { // vtable 0x8b954c
public:
    int GetTaskType();
};

class CTaskComplexUseEffectSprinting : public CTaskComplexUseEffect { // vtable 0x8b957c
public:
    int GetTaskType();
};

class CTaskComplexUseGoggles : public CTaskComplex { // vtable 0x8b944c
public:
    ~CTaskComplexUseGoggles() {}
    CTaskComplexUseGoggles();
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
};

class CTaskComplexUseMobilePhone : public CTaskComplex { // vtable 0x8b93f0
public:
    int GetTaskType();
};

class CTaskComplexUsePairedAttractor : public CTaskComplex { // vtable 0x8b91c4
public:
    ~CTaskComplexUsePairedAttractor() {}
    CTaskComplexUsePairedAttractor(int);
    int GetTaskType();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    int field_10; // +0x10
    char field_14; // +0x14
    char pad_15[0x3];
    int field_18; // +0x18
    int field_1c; // +0x1c
    int field_20; // +0x20
};

class CTaskComplexUseScriptedAttractor : public CTaskComplex { // vtable 0x8b9254
public:
    ~CTaskComplexUseScriptedAttractor() {}
    CTaskComplexUseScriptedAttractor(int);
    int GetTaskType();
    void* Vfunc8(void* p);
    void* Vfunc10(void* p);
    void* Vfunc9(void*);
    int field_c; // +0xc
};

class CTaskComplexUseScriptedBrain : public CTaskComplex { // vtable 0x8b951c
public:
    ~CTaskComplexUseScriptedBrain();
    int GetTaskType();
    char pad_c[0xc];
    int field_18; // +0x18
};

class CTaskComplexUseSequence : public CTaskComplex { // vtable 0x8b94c4
public:
    int GetTaskType();
    void* Vfunc10(void* p);
};

class CTaskComplexUseSwatRope : public CTaskComplex { // vtable 0x8ba6c4
public:
    ~CTaskComplexUseSwatRope() {}
    CTaskComplexUseSwatRope(int);
    int GetTaskType();
    int field_c; // +0xc
    float field_10; // +0x10
    unsigned char field_14; // +0x14
    char pad_15[0x3];
    int field_18; // +0x18
};

class CTaskComplexUseWaterCannon : public CTaskComplex { // vtable 0x8ba6fc
public:
    ~CTaskComplexUseWaterCannon() {}
    CTaskComplexUseWaterCannon(int);
    int GetTaskType();
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
};

class CTaskComplexWaitAtAttractor : public CTaskComplex { // vtable 0x8b904c
public:
    ~CTaskComplexWaitAtAttractor() {}
    CTaskComplexWaitAtAttractor(int, int);
    int GetTaskType();
    void* Vfunc8(void* p);
    void* Vfunc10(void* p);
    void* Vfunc9(void*);
    int field_c; // +0xc
    int field_10; // +0x10
};

class CTaskComplexWaitForBackup : public CTaskComplex { // vtable 0x8bc0f8
public:
    ~CTaskComplexWaitForBackup();
    int GetTaskType();
    void* Vfunc10(void* p);
    char pad_c[0x4];
    CReferenced* field_10; // +0x10
    CReferenced* field_14; // +0x14
};

class CTaskComplexWaitForBus : public CTaskComplex { // vtable 0x8b90dc
public:
    ~CTaskComplexWaitForBus() {}
    CTaskComplexWaitForBus();
    int GetTaskType();
    void* Vfunc10(void* p);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    int field_c; // +0xc
};

class CTaskComplexWaitForDryWeather : public CTaskComplex { // vtable 0x8b90ac
public:
    ~CTaskComplexWaitForDryWeather() {}
    CTaskComplexWaitForDryWeather();
    int GetTaskType();
    void* Vfunc10(void* p);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
};

class CTaskComplexWaitForPed : public CTaskComplex { // vtable 0x8bb99c
public:
    ~CTaskComplexWaitForPed();
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    void* Vfunc8(void* p);
    CReferenced* field_c; // +0xc
};

class CTaskComplexWalkAlongsidePed : public CTaskComplex { // vtable 0x8bb96c
public:
    ~CTaskComplexWalkAlongsidePed();
    int GetTaskType();
    CReferenced* field_c; // +0xc
};

class CTaskComplexWalkRoundBuildingAttempt : public CTaskComplex { // vtable 0x8ba444
public:
    ~CTaskComplexWalkRoundBuildingAttempt();
    int GetTaskType();
    int field_c; // +0xc
    int field_10; // +0x10
    char pad_14[0x24];
    CReferenced* field_38; // +0x38
};

class CTaskComplexWalkRoundCar : public CTaskComplex { // vtable 0x8ba414
public:
    ~CTaskComplexWalkRoundCar();
    int GetTaskType();
    char pad_c[0x10];
    CReferenced* field_1c; // +0x1c
    int field_20; // +0x20
};

class CTaskComplexWalkRoundFire : public CTaskComplex { // vtable 0x8ba504
public:
    int GetTaskType();
    void* Vfunc8(void* p);
};

class CTaskComplexWalkRoundObject : public CTaskComplex { // vtable 0x8ba474
public:
    ~CTaskComplexWalkRoundObject();
    CTaskComplexWalkRoundObject(int, int*, int); // 0x67b6f0
    int GetTaskType();
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    int field_10; // +0x10
    char pad_14[0x8];
    int field_1c; // +0x1c
    int field_20; // +0x20
    char pad_24[0x2f];
    char field_53; // +0x53
};

class CTaskComplexWanderFlee : public CTaskComplexWander { // vtable 0x8ba7c4
public:
    CTaskComplexWanderFlee(int a0, unsigned char a1) : CTaskComplexWander(a0, a1, 0, 0.5f) {} // inline: rebuilt from the copy in Vfunc1
    ~CTaskComplexWanderFlee() {} // ??_G 0x6850b0 stores the vtable
    int Vfunc11();               // 0x682f00
    void Vfunc12(void* ped);     // 0x682f10
    void* Func_69feb0(void*); // 0x69feb0
    void* Vfunc10(void*);
    CTask* Clone();
    int field_c; // +0xc
    unsigned char field_10; // +0x10
    char pad_11[0x16];
    char field_27; // +0x27
};

class CTaskComplexWanderGang : public CTaskComplexWander { // vtable 0x8bb2bc
public:
    CTaskComplexWanderGang(int moveState, unsigned char dir, int time, bool b, float r); // 0x699640
    CTask* Clone();             // 0x69bbf0
    int Vfunc11();              // 0x6996b0
    void Vfunc12(void* ped);    // 0x6996c0
    char pad_c[0x28 - 0xc];     // CTaskComplexWander's data (declared by no one yet)
    int field_28;               // +0x28 timer start
    int field_2c;               // +0x2c timer interval
    char field_30;              // +0x30 timer started
    char field_31;              // +0x31
    char pad_32[2];
    int field_34;               // +0x34
};

class CTaskComplexWanderStandard : public CTaskComplexWander { // vtable 0x8a3ab4
public:
};

class CTaskComplexWanderProstitute : public CTaskComplexWanderStandard { // vtable 0x8bb32c
public:
    void* Func_69f0e0(void*); // 0x69f0e0
    void* Vfunc9(void*);
};

class CTaskGangHasslePed : public CTaskComplex { // vtable 0x8bab54
public:
    ~CTaskGangHasslePed();
    int GetTaskType();
    CReferenced* field_c; // +0xc
    char pad_10[0xc];
    char field_1c; // +0x1c
};

class CTaskGangHassleVehicle : public CTaskComplex { // vtable 0x8bab24
public:
    int GetTaskType();
};

class CTaskGoToVehicleAndLean : public CTaskComplex { // vtable 0x8bac2c
public:
    ~CTaskGoToVehicleAndLean();
    int GetTaskType();
    CReferenced* field_c; // +0xc
    char pad_10[0x4];
    char field_14; // +0x14
};

class CTaskInteriorBeInHouse : public CTaskComplex { // vtable 0x8bb3c8
public:
    ~CTaskInteriorBeInHouse() {}
    CTaskInteriorBeInHouse(int);
    int GetTaskType();
    void* Vfunc10(void* p);
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    int field_c; // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
};

class CTaskInteriorBeInOffice : public CTaskComplex { // vtable 0x8bb404
public:
    ~CTaskInteriorBeInOffice() {}
    CTaskInteriorBeInOffice(int);
    int GetTaskType();
    void* Vfunc10(void* p);
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    int field_c; // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
};

class CTaskInteriorBeInShop : public CTaskComplexWander { // vtable 0x8bb434
public:
    int GetTaskType();
};

class CTaskInteriorGoToInfo : public CTaskComplex { // vtable 0x8bb4b4
public:
    ~CTaskInteriorGoToInfo() {}
    CTaskInteriorGoToInfo(int, int, char);
    int GetTaskType();
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    int field_10; // +0x10
    char field_14; // +0x14
};

class CTaskInteriorShopKeeper : public CTaskComplex { // vtable 0x8bb484
public:
    ~CTaskInteriorShopKeeper() {}
    CTaskInteriorShopKeeper(int, char);
    int GetTaskType();
    char field_c; // +0xc
    char pad_d[0x3];
    int field_10; // +0x10
    char field_14; // +0x14
    char pad_15[0x3];
    int field_18; // +0x18
    int field_1c; // +0x1c
};

class CTaskInteriorUseInfo : public CTaskComplex { // vtable 0x8bb4e4
public:
    CTaskInteriorUseInfo(int a0, int a1, int a2, char a3) { field_c = a0; field_10 = a1; field_14 = a2; field_18 = a3; } // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
    char field_18; // +0x18
};
