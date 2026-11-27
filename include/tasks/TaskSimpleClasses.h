#pragma once
// Task classes derived from CTaskSimple (RTTI names; vtable addresses in comments).
// One declaration per class, unified from the per-unit declarations of the bulk lifters
// (tools/lowhang). Members are only what matched code proves; slot names: see the base headers.
#include "Task.h"
class CPed;
#include "tasks/TaskPlaceholders.h"
#include "Referenced.h"
#include "Vector.h"

class CTaskInteriorLieInBed : public CTaskSimple { // vtable 0x8bb53c
public:
    ~CTaskInteriorLieInBed();
    CTaskInteriorLieInBed(int, int, unsigned char, unsigned char); // 0x6a1230
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    bool Vfunc7(void*);
    int field_8; // +0x8
    int field_c; // +0xc
    unsigned char field_10; // +0x10
    unsigned char field_11; // +0x11
    char pad_12[0x2];
    CUnk_4d8050* field_14; // +0x14
    char pad_18[0x17];
    char field_2f; // +0x2f
};

class CTaskInteriorSitAtDesk : public CTaskSimple { // vtable 0x8bb564
public:
    int GetTaskType();
};

class CTaskInteriorSitInChair : public CTaskSimple { // vtable 0x8bb514
public:
    int GetTaskType();
};

class CTaskLeanOnVehicle : public CTaskSimple { // vtable 0x8bac5c
public:
    bool Vfunc7(void* p); // 0x68d760
    bool Vfunc6(void* a, int b, void* c); // 0x6899b0
    CTask* Clone(); // 0x6898f0
    ~CTaskLeanOnVehicle();
    int GetTaskType();
    CReferenced* field_8; // +0x8
    char pad_c[0x8];
    CUnk_4d8050* field_14; // +0x14
};

class CTaskSimpleAnim : public CTaskSimple { // vtable 0x8b82f0
public:
    bool Vfunc6(void* a, int b, void* c); // 0x639e50
    ~CTaskSimpleAnim();                   // 0x639da0 detaches the anim (+0x8)
    CTaskSimpleAnim(char);
    int field_8; // +0x8
    char field_c; // +0xc
};

// fields (+0x10 group, +0x14 id, +0x18 blend delta, +0x1c task type) reached through casts
class CTaskSimpleRunAnim : public CTaskSimpleAnim { // vtable 0x8b8318
public:
    CTaskSimpleRunAnim(int, int, float, short, const char*, char); // 0x639fd0
    CTaskSimpleRunAnim(int group, int id, float blend, char b); // 0x639f80
    CTask* Clone();         // 0x63ae20
    int GetTaskType();
    bool Vfunc7(void*);     // 0x63b290 starts the anim once, done when it finished (+0xc bit 0)
    char pad_10[0xf];
    char field_1f; // +0x1f
};
typedef char CTaskSimpleRunAnim_size_check[sizeof(CTaskSimpleRunAnim) == 0x20 ? 1 : -1];

class CTaskSimpleRunTimedAnim : public CTaskSimpleAnim { // vtable 0x8b8368
public:
    CTaskSimpleRunTimedAnim(int, int, float, float, int, short, const char*, char); // 0x63a2c0
    CTask* Clone();
    int GetTaskType();
    bool Vfunc7(void*);     // 0x63b3d0
};

class CTaskSimpleNone : public CTaskSimple { // vtable 0x8a3650
public:
    CTaskSimpleNone();
    ~CTaskSimpleNone() {}
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    bool Vfunc7(void* p);
    CTask* Clone();
};

class CTaskSimpleAbseil : public CTaskSimpleRunAnim { // vtable 0x8ba568
public:
    CTaskSimpleAbseil() : CTaskSimpleRunAnim(0, 152, 4.0f, 423, "Abseil", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Clone();
};

class CTaskSimpleAchieveHeading : public CTaskSimple { // vtable 0x8baf04
public:
    ~CTaskSimpleAchieveHeading() {}
    CTaskSimpleAchieveHeading(float, float, float);
    CTask* Clone();                       // 0x6967b0
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c); // 0x691560
    bool Vfunc7(void* ped);               // 0x691740
    void Func_6915d0(void* ped);          // 0x6915d0 look along the heading
    float field_8; // +0x8
    float field_c; // +0xc
    float field_10; // +0x10
    unsigned char field_14; // +0x14
};

class CTaskSimpleAffectSecondaryBehaviour : public CTaskSimple { // vtable 0x8bbe18
public:
    bool Vfunc7(void* p); // 0x6bf510
    CTask* Clone(); // 0x6c0c50
    ~CTaskSimpleAffectSecondaryBehaviour() {}
    CTaskSimpleAffectSecondaryBehaviour(char, int, int);
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    char field_8; // +0x8
    char pad_9[0x3];
    int field_c; // +0xc
    int field_10; // +0x10
};

class CTaskSimpleArrestPed : public CTaskSimple { // vtable 0x8bbc74
public:
    int GetTaskType();
};

class CTaskSimpleBeHit : public CTaskSimple { // vtable 0x8b8674
public:
    int GetTaskType();
};

class CTaskSimpleBeHitWhileMoving : public CTaskSimple { // vtable 0x8b8624
public:
    CTaskSimpleBeHitWhileMoving(int a0, int a1) { field_10 = a1; field_8 = 0; field_c = a0; field_14 = 0; } // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    void Func_63fb90(void*); // 0x63fb90
    bool Vfunc7(void*);
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    char field_8; // +0x8
    char pad_9[0x3];
    int field_c; // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
};

class CTaskSimpleBeKickedOnGround : public CTaskSimple { // vtable 0x8b85fc
public:
    CTask* Clone(); // 0x643120
    ~CTaskSimpleBeKickedOnGround() {}
    CTaskSimpleBeKickedOnGround();
    int GetTaskType();
    void Func_63f950(void*); // 0x63f950
    bool Vfunc7(void*);
    bool Vfunc6(void*, int, void*);
    char field_8; // +0x8
    char pad_9[0x3];
    int field_c; // +0xc
};

class CTaskSimpleBikeJacked : public CTaskSimple { // vtable 0x8ba05c (0x2c)
public:
    CTaskSimpleBikeJacked(CReferenced* veh, int door, int a2, CReferenced* ped, bool a4); // 0x66dd50
    ~CTaskSimpleBikeJacked(); // 0x66ddf0
    CTask* Clone();           // 0x66f710
    int GetTaskType();
    bool Vfunc6(void*, int, void*);
    bool Vfunc7(void* ped);   // 0x672a80
    bool Vfunc8(void* ped);   // 0x66dec0
    char pad_8[0x4];
    CTaskSimpleBikeJacked* field_c; // +0xc anim (only its +0x1c, blend delta, is used through this type)
    char pad_10[0xc];
    float field_1c; // +0x1c
    CReferenced* field_20; // +0x20 ped (referenced)
    char field_24;         // +0x24
    char pad_25[3];
    int field_28;          // +0x28
};
typedef char CTaskSimpleBikeJacked_size_check[sizeof(CTaskSimpleBikeJacked) == 0x2c ? 1 : -1];

class CTaskSimpleCarAlign : public CTaskSimple { // vtable 0x8b9ccc
public:
    CTaskSimpleCarAlign(CReferenced* veh, CVector* doorPos, int door, int a); // 0x66aab0 (0x28)
    ~CTaskSimpleCarAlign(); // 0x66ab50 (deleting 0x670280)
    CTask* Clone();         // 0x66eaf0
    int GetTaskType();
    bool Vfunc6(void*, int, void*);
    bool Vfunc7(void* p);   // 0x673d00
    bool Vfunc8(void* p);   // 0x66abf0
    void TurnPed_66ac30(CPed* ped);    // 0x66ac30
    void StartAnim_670300(CPed* ped);  // 0x670300
    char pad_8[0x4];
    CTaskSimpleCarAlign* field_c; // +0xc
    char pad_10[0xc];
    float field_1c; // +0x1c
};

class CTaskSimpleCarCloseDoorFromInside : public CTaskSimple { // vtable 0x8b9d6c
public:
    ~CTaskSimpleCarCloseDoorFromInside();
    CTaskSimpleCarCloseDoorFromInside(CReferenced* a0, int a1, CUnk_6749a5* a2) { field_8 = 0; field_c = 0; field_10 = a0; field_14 = a1; field_18 = a2; if (field_10) field_10->AddReference(&field_10); } // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    bool Vfunc8(void*);
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    bool Vfunc7(void*);
    char field_8; // +0x8
    char pad_9[0x3];
    int field_c; // +0xc
    CReferenced* field_10; // +0x10
    int field_14; // +0x14
    CUnk_6749a5* field_18; // +0x18
};

class CTaskSimpleCarCloseDoorFromOutside : public CTaskSimple { // vtable 0x8b9d94
public:
    ~CTaskSimpleCarCloseDoorFromOutside();
    CTaskSimpleCarCloseDoorFromOutside(CReferenced* a0, int a1, CUnk_6749a5* a2) { field_8 = 0; field_c = 0; field_10 = a0; field_14 = a1; field_18 = a2; if (field_10) field_10->AddReference(&field_10); } // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    bool Vfunc8(void*);
    CTask* Clone();
    bool Vfunc6(void*, int, void*); // 0x670970
    void GetAnimIds_66b610(int* group, int* anim); // 0x66b610
    bool Vfunc7(void*);
    char field_8; // +0x8
    char pad_9[0x3];
    int field_c; // +0xc
    CReferenced* field_10; // +0x10
    int field_14; // +0x14
    CUnk_6749a5* field_18; // +0x18
};

class CTaskSimpleCarDrive : public CTaskSimple { // vtable 0x8b9908 (0x60 bytes, Clone 0x6618a0)
public:
    CTaskSimpleCarDrive(CReferenced* veh, int a1, int a2); // 0x65fb50 a1: an object with +0x14 / +0x18 (or 0), a2: a flag
    ~CTaskSimpleCarDrive();               // 0x65fc50
    CTask* Clone();                       // 0x6618a0
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c); // 0x65fe70
    bool Vfunc7(void* ped);               // 0x669290
    bool Vfunc8(void* p);                 // 0x65ff60
    void Func_65fcf0(CPed* ped);          // 0x65fcf0 now and then a look at the player / the target car
    void Func_660110();                   // 0x660110 the phase (+0x2c) and side (+0x30) of the +0x20 period
    void Func_666e40(CPed* ped);          // 0x666e40 the start anim (0x182), finish callback 0x660030
    void Func_666ea0(CPed* ped);          // 0x666ea0
    void Func_666fe0(CPed* ped, bool a, float distSq); // 0x666fe0 the head turn (+0x3c..+0x44)
    void Func_667220(CPed* ped, bool a, float distSq); // 0x667220 the in-car idle anims
    void Func_6675d0(CPed* ped, bool a);  // 0x6675d0
    CReferenced* field_8; // +0x8 the vehicle
    int field_c;          // +0xc
    void* field_10;       // +0x10 a 0x1c object (0x676300), deleted by the dtor
    int field_14;         // +0x14
    int field_18;         // +0x18
    short field_1c;       // +0x1c
    char pad_1e[2];
    int field_20;         // +0x20 -1 in the ctor
    char pad_24[4];
    int field_28;         // +0x28 the period
    float field_2c;       // +0x2c the phase in it (0..1)
    int field_30;         // +0x30 odd period
    unsigned field_34;    // +0x34 a time
    int field_38;         // +0x38 1 or 2
    float field_3c;       // +0x3c
    float field_40;       // +0x40
    float field_44;       // +0x44
    unsigned field_48;    // +0x48 a time
    int field_4c;         // +0x4c
    int field_50;         // +0x50
    int field_54;         // +0x54
    short field_58;       // +0x58
    char pad_5a[2];
    unsigned char field_5c; // +0x5c flags
    char pad_5d[3];
};
typedef char CTaskSimpleCarDrive_size_check[sizeof(CTaskSimpleCarDrive) == 0x60 ? 1 : -1];

class CTaskSimpleCarDriveTimed : public CTaskSimpleCarDrive { // vtable 0x8a37b8
public:
    CTaskSimpleCarDriveTimed(CReferenced* veh, int duration);
    ~CTaskSimpleCarDriveTimed();
    CTask* Clone();
    int GetTaskType();
    bool Vfunc7(void* ped);
    int duration;          // +0x60
    unsigned startTime;   // +0x64
    int interval;         // +0x68
    bool timerStarted;    // +0x6c
    bool timerReset;      // +0x6d
};
typedef char CTaskSimpleCarDriveTimed_size_check[sizeof(CTaskSimpleCarDriveTimed) == 0x70 ? 1 : -1];

class CTaskSimpleCarFallOut : public CTaskSimple { // vtable 0x8ba084
public:
    bool Vfunc8(void* p); // 0x66e000
    bool Vfunc7(void* p); // 0x6749b0
    bool Vfunc6(void* a, int b, void* c); // 0x672dd0
    CTask* Clone(); // 0x66f780
    ~CTaskSimpleCarFallOut();
    int GetTaskType();
    char pad_8[0x8];
    CReferenced* field_10; // +0x10
};

class CTaskSimpleCarForcePedOut : public CTaskSimple { // vtable 0x8b9f28
public:
    bool Vfunc7(void* p); // 0x66c8e0
    CTask* Clone(); // 0x66f2f0
    ~CTaskSimpleCarForcePedOut();
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    CReferenced* field_8; // +0x8
};

class CTaskSimpleCarGetIn : public CTaskSimple { // vtable 0x8b9dbc
public:
    CTaskSimpleCarGetIn(CReferenced* a0, int a1, int a2) { field_8 = 0; field_c = 0; field_18 = a0; field_1c = a1; field_20 = a2; if (field_18) field_18->AddReference(&field_18); } // inline: rebuilt from the copy in Vfunc1 (out of line: 0x66b6b0)
    ~CTaskSimpleCarGetIn();   // 0x66b730 (deleting: 0x670c00)
    int GetTaskType();
    bool Vfunc6(void*, int, void*);
    CTask* Clone();           // 0x66ee90
    bool Vfunc7(void*);       // 0x674180
    bool Vfunc8(void*);       // 0x66b7d0
    void StartAnim_670c80(CPed* ped); // 0x670c80
    char field_8; // +0x8
    char pad_9[0x3];
    int field_c; // +0xc
    char pad_10[0x8];
    CReferenced* field_18; // +0x18
    int field_1c; // +0x1c
    int field_20; // +0x20
};

class CTaskSimpleCarGetOut : public CTaskSimple { // vtable 0x8b9ed4
public:
    int GetTaskType();
    bool Vfunc6(void*, int, void*);
    char pad_8[0x4];
    CTaskSimpleCarGetOut* field_c; // +0xc
    char pad_10[0xc];
    float field_1c; // +0x1c
};

class CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse : public CTaskSimple { // vtable 0x8b9e5c
public:
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
};

class CTaskSimpleCarJumpOut : public CTaskSimple { // vtable 0x8b9efc
public:
    ~CTaskSimpleCarJumpOut();
    CTaskSimpleCarJumpOut(int, int, int); // 0x671a70
    void Func_66c770(int* group, int* anim); // 0x66c770 the jump-out anim (by +0x18) in the vehicle's anim group
    void Func_671b90(void* ped);             // 0x671b90 starts the jump-out anim (finish callback 0x66c7e0)
    int GetTaskType();
    CTask* Clone();                 // 0x673540
    bool Vfunc6(void*, int, void*); // 0x66c5d0
    bool Vfunc7(void*);             // 0x6743e0
    bool Vfunc8(void*);             // 0x66c660
    char field_8;  // +0x8
    char pad_9[3];
    CUnk_4d8050* field_c; // +0xc
    int field_10; // +0x10 the vehicle (referenced)
    float field_14; // +0x14 the vehicle's speed at the start
    int field_18; // +0x18 door
    short field_1c; // +0x1c
    char pad_1e[2];
    int field_20; // +0x20
};

class CTaskSimpleCarOpenDoorFromOutside : public CTaskSimple { // vtable 0x8b9cf4
public:
    CTaskSimpleCarOpenDoorFromOutside(CReferenced* veh, int door, int a, bool b); // 0x66ade0 (0x24)
    ~CTaskSimpleCarOpenDoorFromOutside(); // 0x66ae70 (deleting 0x6703f0)
    CTask* Clone();                       // 0x66eba0
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c); // 0x670420
    bool Vfunc7(void* p);                 // 0x673d40
    bool Vfunc8(void*);
    char pad_8[0x4];
    int field_c; // +0xc
    int field_10; // +0x10
    char pad_14[0x8];
    CUnk_6749a5* field_1c; // +0x1c
};

class CTaskSimpleCarOpenLockedDoorFromOutside : public CTaskSimple { // vtable 0x8b9d1c
public:
    CTaskSimpleCarOpenLockedDoorFromOutside(CReferenced* a0, int a1, int a2) { field_8 = 0; field_c = 0; field_10 = a0; field_14 = a1; field_18 = a2; if (field_10) field_10->AddReference(&field_10); } // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    bool Vfunc6(void*, int, void*);
    CTask* Clone();
    bool Vfunc7(void*);
    bool Vfunc8(void*);
    char field_8; // +0x8
    char pad_9[0x3];
    int field_c; // +0xc
    CReferenced* field_10; // +0x10
    int field_14; // +0x14
    int field_18; // +0x18
};

class CTaskSimpleCarSetPedInAsDriver : public CTaskSimple { // vtable 0x8b9eac
public:
    CTaskSimpleCarSetPedInAsDriver(CReferenced* veh, int a1); // 0x66c1a0
    ~CTaskSimpleCarSetPedInAsDriver(); // 0x66c230
    CTask* Clone();         // 0x66f190
    bool Vfunc7(void* ped); // 0x671530
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    char field_8;          // +0x8
    char pad_9[3];
    int field_c;           // +0xc
    CReferenced* field_10; // +0x10 the vehicle (referenced)
    int field_14;          // +0x14
    char field_18;         // +0x18
    char field_19;         // +0x19
    char field_1a;         // +0x1a
};

class CTaskSimpleCarSetPedInAsPassenger : public CTaskSimple { // vtable 0x8b9e84
public:
    CTaskSimpleCarSetPedInAsPassenger(CReferenced* veh, int a1, int a2); // 0x66c0b0
    ~CTaskSimpleCarSetPedInAsPassenger();
    CTask* Clone();         // 0x66f0d0
    bool Vfunc7(void* ped); // 0x671150
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    char field_8;          // +0x8
    char pad_9[3];
    int field_c;           // +0xc
    CReferenced* field_10; // +0x10 the vehicle (referenced)
    int field_14;          // +0x14
    int field_18;          // +0x18
    char field_1c;         // +0x1c
    char field_1d;         // +0x1d
    char field_1e;         // +0x1e
};

class CTaskSimpleCarSetPedOut : public CTaskSimple { // vtable 0x8b9f50
public:
    CTaskSimpleCarSetPedOut(CReferenced* veh, int a1, bool a2); // 0x66c9a0
    ~CTaskSimpleCarSetPedOut();
    CTask* Clone();                       // 0x66f370
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    bool Vfunc7(void* ped);               // 0x66cdf0
    CReferenced* field_8; // +0x8 the vehicle (referenced)
    int field_c;          // +0xc
    char field_10;        // +0x10
    char field_11;        // +0x11
    char field_12;        // +0x12
    char field_13;        // +0x13
    char field_14;        // +0x14
    char field_15;        // +0x15
};

class CTaskSimpleCarSetPedSlowDraggedOut : public CTaskSimple { // vtable 0x8b9fd4
public:
    bool Vfunc7(void* p); // 0x672160
    CTask* Clone(); // 0x66f580
    ~CTaskSimpleCarSetPedSlowDraggedOut();
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    CReferenced* field_8; // +0x8
};

class CTaskSimpleCarSetTempAction : public CTaskSimpleCarDrive { // vtable 0x8b9a8c
public:
    int GetTaskType();
};

class CTaskSimpleCarShuffle : public CTaskSimple { // vtable 0x8b9de4
public:
    CTaskSimpleCarShuffle(CReferenced* a0, int a1, int a2) { field_8 = 0; field_c = 0; field_10 = a0; field_14 = a1; field_18 = a2; if (field_10) field_10->AddReference(&field_10); } // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    bool Vfunc6(void*, int, void*);
    CTask* Clone();
    bool Vfunc7(void*);
    bool Vfunc8(void*);
    char field_8; // +0x8
    char pad_9[0x3];
    int field_c; // +0xc
    CReferenced* field_10; // +0x10
    int field_14; // +0x14
    int field_18; // +0x18
};

class CTaskSimpleCarSlowBeDraggedOut : public CTaskSimple { // vtable 0x8b9fac
public:
    bool Vfunc8(void* p); // 0x671f90
    bool Vfunc7(void* p); // 0x674800
    bool Vfunc6(void* a, int b, void* c); // 0x671f20
    CTask* Clone(); // 0x66f4d0
    ~CTaskSimpleCarSlowBeDraggedOut();
    int GetTaskType();
    char pad_8[0x4];
    CUnk_4d8050* field_c; // +0xc
    CReferenced* field_10; // +0x10
};

class CTaskSimpleCarSlowDragPedOut : public CTaskSimple { // vtable 0x8b9f84
public:
    CTaskSimpleCarSlowDragPedOut(CReferenced* veh, int door, int a, bool b); // 0x66d0c0 (0x20)
    bool Vfunc7(void* p); // 0x6746e0
    bool Vfunc6(void* a, int b, void* c); // 0x671d80
    CTask* Clone(); // 0x66f430
    ~CTaskSimpleCarSlowDragPedOut();
    int GetTaskType();
    bool Vfunc8(void*);
    char pad_8[0x4];
    int field_c; // +0xc
    int field_10; // +0x10
    char pad_14[0x4];
    CUnk_6749a5* field_18; // +0x18
};

class CTaskSimpleCarWaitForDoorNotToBeInUse : public CTaskSimple { // vtable 0x8b9e34
public:
    CTaskSimpleCarWaitForDoorNotToBeInUse(CReferenced* a0, int a1, int a2) { field_8 = a0; field_c = a1; field_10 = a2; if (field_8) field_8->AddReference(&field_8); } // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    CTask* Clone();
    bool Vfunc7(void*);
    bool Vfunc8(void*);
    CReferenced* field_8; // +0x8
    int field_c; // +0xc
    int field_10; // +0x10
};

class CTaskSimpleCarWaitToSlowDown : public CTaskSimple { // vtable 0x8b9e0c
public:
    ~CTaskSimpleCarWaitToSlowDown();
    CTaskSimpleCarWaitToSlowDown(CReferenced* a0, int a1) { field_10 = a1; field_8 = a0; if (field_8) field_8->AddReference(&field_8); } // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*); // 0x66bad0
    bool Vfunc7(void*);             // 0x66bb50
    bool Vfunc8(void*);             // 0x66bb30
    CReferenced* field_8; // +0x8
    char pad_c[0x4];
    int field_10; // +0x10
};

class CTaskSimpleChat : public CTaskSimpleRunTimedAnim { // vtable 0x8b7438
public:
    CTaskSimpleChat(int a0) : CTaskSimpleRunTimedAnim(0, 12, 4.0f, -4.0f, a0, 416, "Chat", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Clone();
    char pad_10[0x10];
    int field_20; // +0x20
    char pad_24[0xf];
    char field_33; // +0x33
};
typedef char CTaskSimpleChat_field_33_check[(size_t)&((CTaskSimpleChat*)0)->field_33 == 0x33 ? 1 : -1];

class CTaskSimpleChoking : public CTaskSimple { // vtable 0x8b864c
public:
    CTaskSimpleChoking(int, unsigned char); // 0x63ff80
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    bool Vfunc7(void*);
    int field_8; // +0x8
    char pad_c[0xc];
    unsigned char field_18; // +0x18
};

class CTaskSimpleClearLookAt : public CTaskSimple { // vtable 0x8b9398
public:
    ~CTaskSimpleClearLookAt() {}
    CTaskSimpleClearLookAt();
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    CTask* Clone();
    bool Vfunc7(void*);
};

class CTaskSimpleClimb : public CTaskSimple { // vtable 0x8bb7ec
public:
    CTaskSimpleClimb(int, int*, float, unsigned char, unsigned char, unsigned char); // 0x6a5840
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    bool Vfunc7(void*);
    char pad_8[0x3];
    unsigned char field_b; // +0xb
    char pad_c[0x1];
    unsigned char field_d; // +0xd
    char pad_e[0x1];
    unsigned char field_f; // +0xf
    char pad_10[0x4];
    float field_14; // +0x14
    int field_18; // +0x18
    char pad_1c[0x8];
    int field_24; // +0x24
    char pad_28[0x7];
    char field_2f; // +0x2f
};

class CTaskSimpleCower : public CTaskSimpleRunAnim { // vtable 0x8a3968
public:
    CTaskSimpleCower() : CTaskSimpleRunAnim(0, 143, 4.0f, 412, "Cower", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Clone();
};
typedef char CTaskSimpleCower_field_1f_check[(size_t)&((CTaskSimpleCower*)0)->field_1f == 0x1f ? 1 : -1];

class CTaskSimpleCreateCarAndGetIn : public CTaskSimple { // vtable 0x8ba134
public:
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
};

class CTaskSimpleDead : public CTaskSimple { // vtable 0x8b8d94
public:
    bool Vfunc7(void* p); // 0x652910
    CTask* Clone(); // 0x6586f0
    ~CTaskSimpleDead() {}
    CTaskSimpleDead(int, char);
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    int field_8; // +0x8
    char field_c; // +0xc
};

class CTaskSimpleDie : public CTaskSimple { // vtable 0x8b8c94
public:
    int GetTaskType();
};

class CTaskSimpleDieInCar : public CTaskSimpleDie { // vtable 0x8b8cbc
public:
    int GetTaskType();
};

class CTaskSimpleDoHandSignal : public CTaskSimple { // vtable 0x8babc4
public:
    bool Vfunc7(void* p); // 0x689190
    CTask* Clone(); // 0x689110
    ~CTaskSimpleDoHandSignal() {}
    CTaskSimpleDoHandSignal();
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    char field_8; // +0x8
};

class CTaskSimpleDrown : public CTaskSimpleDie { // vtable 0x8b8d14
public:
    int GetTaskType();
};

class CTaskSimpleDrownInCar : public CTaskSimple { // vtable 0x8b8d3c
public:
    CTask* Clone(); // 0x6585c0
    ~CTaskSimpleDrownInCar() {}
    CTaskSimpleDrownInCar();
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    bool Vfunc7(void*);
};

class CTaskSimpleDuck : public CTaskSimple { // vtable 0x8bbeec
public:
    int GetTaskType();
};

class CTaskSimpleDuckToggle : public CTaskSimple { // vtable 0x8b8c6c
public:
    CTask* Clone(); // 0x658210
    ~CTaskSimpleDuckToggle() {}
    CTaskSimpleDuckToggle(int);
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    bool Vfunc7(void*);
    int field_8; // +0x8
};

class CTaskSimpleDuckWhileShotsWhizzing : public CTaskSimpleDuck { // vtable 0x8bbf1c
public:
    int GetTaskType();
};

class CTaskSimpleEvasiveDive : public CTaskSimple { // vtable 0x8ba33c
public:
    CTaskSimpleEvasiveDive(CReferenced* e); // 0x679ae0
    bool Vfunc6(void* a, int b, void* c); // 0x679bc0
    CTask* Clone(); // 0x67c0a0
    ~CTaskSimpleEvasiveDive();
    int GetTaskType();
    void Func_67c9a0(void*); // 0x67c9a0
    bool Vfunc7(void*);
    CReferenced* field_8; // +0x8
    char field_c; // +0xc
    char pad_d[0x3];
    int field_10; // +0x10
};

class CTaskSimpleEvasiveStep : public CTaskSimple { // vtable 0x8ba2e4
public:
    CTaskSimpleEvasiveStep(CReferenced* e); // 0x679640
    ~CTaskSimpleEvasiveStep();
    void Func_67c860(CPed* ped); // 0x67c860
    CTask* Clone();                       // 0x67bf90
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c); // 0x679720
    bool Vfunc7(void* ped);               // 0x67eb00
    CReferenced* field_8; // +0x8
    char field_c;         // +0xc anim finished
    char pad_d[0x3];
    CUnk_4d8050* field_10; // +0x10
};

class CTaskSimpleFacial : public CTaskSimple { // vtable 0x8bbdc0
public:
    CTaskSimpleFacial(int type, int duration) : field_8(0), field_c(0), field_10(0), field_14(type), field_18(duration) {} // 0x6bee20
    ~CTaskSimpleFacial() {}
    int GetTaskType();
    CTask* Clone();                 // 0x6c0b60
    bool Vfunc6(void*, int, void*); // 0x6c12c0
    bool Vfunc7(void*);             // 0x6c1350
    int field_8;    // +0x8 start time
    int field_c;    // +0xc
    short field_10; // +0x10
    char pad_12[2];
    int field_14;   // +0x14 facial type
    int field_18;   // +0x18 duration
};

class CTaskSimpleFall : public CTaskSimple { // vtable 0x8bb644
public:
    CTaskSimpleFall(int a0, int a1, int a2) { field_18 = a1; field_1c = a1; field_8 = 0; field_c = a0; field_10 = a2; field_14 = 0; } // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    bool Vfunc7(void*);
    char field_8; // +0x8
    char pad_9[0x3];
    int field_c; // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
    int field_18; // +0x18
    int field_1c; // +0x1c
};

class CTaskSimpleFight : public CTaskSimple { // vtable 0x8b848c
public:
    int GetTaskType();
};

class CTaskSimpleFightingControl : public CTaskSimple { // vtable 0x8b8514
public:
    bool Vfunc7(void* p); // 0x64b320
    bool Vfunc6(void* a, int b, void* c); // 0x63d7e0
    CTask* Clone(); // 0x642e90
    ~CTaskSimpleFightingControl();
    int GetTaskType();
    char pad_8[0x4];
    CReferenced* field_c; // +0xc
};

class CTaskSimpleFinishBrain : public CTaskSimpleNone { // vtable 0x8a3678
public:
    CTaskSimpleFinishBrain();
    ~CTaskSimpleFinishBrain();
    CTask* Clone();
    int GetTaskType();
};

class CTaskSimpleGangDriveBy : public CTaskSimple { // vtable 0x8b8790
public:
    int GetTaskType();
};

class CTaskSimpleGetUp : public CTaskSimple { // vtable 0x8bb5ec
public:
    ~CTaskSimpleGetUp();
    CTaskSimpleGetUp();
    int GetTaskType();
    CTask* Clone();                 // 0x6a7ca0
    bool Vfunc6(void*, int, void*); // 0x6a3660
    bool Vfunc7(void*);             // 0x6aba30
    bool Func_6a8370(void* ped);    // 0x6a8370 starts the get-up anim (+0xc)
    short field_8; // +0x8 (two flags: +0x8, +0x9 the anim finished)
    char pad_a[0x2];
    int field_c; // +0xc
};

class CTaskSimpleGiveCPR : public CTaskSimple { // vtable 0x8ba5dc
public:
    bool Vfunc7(void* p); // 0x681f20
    bool Vfunc6(void* a, int b, void* c); // 0x67fbf0
    CTask* Clone(); // 0x680cb0
    ~CTaskSimpleGiveCPR();
    CTaskSimpleGiveCPR(int);
    int GetTaskType();
    char field_8; // +0x8
    char pad_9[0x3];
    int field_c; // +0xc
    int field_10; // +0x10
};

class CTaskSimpleGoTo : public CTaskSimple { // vtable 0x8bae9c
public:
    CTaskSimpleGoTo(int moveState, CVector* target, float radius) : field_8(moveState), field_c(*target), field_18(radius) {
        field_1c &= 0xc0;
    } // inline (out-of-line copy 0x691060)
    ~CTaskSimpleGoTo() {}
    bool HasCircledTarget(class CPed* ped);   // 0x6910b0 flags 1|2|4|8 once on both sides in x and y
    void Func_691170(class CPed* ped);        // 0x691170 the ped looks at a point beyond the target
    void Func_691350(class CPed* ped);        // 0x691350 that look aborted
    int field_8;           // +0x8 move state
    CVector field_c;       // +0xc target
    float field_18;        // +0x18 radius
    unsigned char field_1c; // +0x1c flags (low 6 bits cleared by the ctor)
    char pad_1d[3];
};

class CTaskSimpleGoToPoint : public CTaskSimpleGoTo { // vtable 0x8baedc
public:
    CTaskSimpleGoToPoint(int moveState, CVector* target, float radius, bool a3, bool a4); // 0x691390
    CTask* Clone();                       // 0x696730
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c); // 0x691410
    bool Vfunc7(void* ped);               // 0x6972c0
    unsigned char bit0 : 1; // +0x20
    unsigned char bit1 : 1;
    unsigned char bit2 : 1;
    unsigned char bit3 : 1;
    unsigned char bit4 : 1;
    unsigned char : 3;
    char pad_21[3];
    CVector field_24;       // +0x24 the ped's position at the last step (0x6972c0)
};
typedef char CTaskSimpleGoToPoint_size_check[sizeof(CTaskSimpleGoToPoint) == 0x30 ? 1 : -1]; // new 0x30 (0x6156ba)

class CTaskSimpleGoToPointFine : public CTaskSimpleGoTo { // vtable 0x8baacc
public:
    int GetTaskType();
};

class CTaskSimpleGunControl : public CTaskSimple { // vtable 0x8b8584
public:
    bool Vfunc7(void* p); // 0x6456d0
    bool Vfunc6(void* a, int b, void* c); // 0x63f120
    CTask* Clone(); // 0x642fc0
    ~CTaskSimpleGunControl();
    int GetTaskType();
    char pad_8[0x4];
    CReferenced* field_c; // +0xc
};

class CTaskSimpleHandsUp : public CTaskSimpleRunTimedAnim { // vtable 0x8a3b5c
public:
    CTaskSimpleHandsUp(int a0) : CTaskSimpleRunTimedAnim(0, 142, 4.0f, -4.0f, a0, 413, "HandsUp", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Clone();
    char pad_10[0x10];
    int field_20; // +0x20
    char pad_24[0xf];
    char field_33; // +0x33
};

class CTaskSimpleHitByGunFromFront : public CTaskSimpleRunAnim { // vtable 0x8b8ac4
public:
    CTaskSimpleHitByGunFromFront() : CTaskSimpleRunAnim(0, 28, 4.0f, 408, "HitByGunFromFront", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Clone();
};

class CTaskSimpleHitByGunFromLeft : public CTaskSimpleRunAnim { // vtable 0x8b8b44
public:
    CTaskSimpleHitByGunFromLeft() : CTaskSimpleRunAnim(0, 29, 4.0f, 409, "HitByGunFromLeft", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Clone();
};

class CTaskSimpleHitByGunFromRear : public CTaskSimpleRunAnim { // vtable 0x8b8b04
public:
    CTaskSimpleHitByGunFromRear() : CTaskSimpleRunAnim(0, 30, 4.0f, 407, "HitByGunFromRear", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Clone();
};

class CTaskSimpleHitByGunFromRight : public CTaskSimpleRunAnim { // vtable 0x8b8b84
public:
    CTaskSimpleHitByGunFromRight() : CTaskSimpleRunAnim(0, 31, 4.0f, 410, "HitByGunFromRight", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Clone();
};

class CTaskSimpleHitFromBack : public CTaskSimpleRunAnim { // vtable 0x8b8a18
public:
    CTaskSimpleHitFromBack() : CTaskSimpleRunAnim(0, 34, 4.0f, 403, "HitFromBack", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Clone();
};

class CTaskSimpleHitFromBehind : public CTaskSimpleRunAnim { // vtable 0x8ba24c
public:
    CTaskSimpleHitFromBehind() : CTaskSimpleRunAnim(0, 40, 4.0f, 414, "HitFromBehind", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Clone();
};

class CTaskSimpleHitFromFront : public CTaskSimpleRunAnim { // vtable 0x8b95ac
public:
    CTaskSimpleHitFromFront() : CTaskSimpleRunAnim(0, 32, 4.0f, 404, "HitFromFront", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Clone();
};

class CTaskSimpleHitFromLeft : public CTaskSimpleRunAnim { // vtable 0x8b8a50
public:
    CTaskSimpleHitFromLeft() : CTaskSimpleRunAnim(0, 33, 4.0f, 405, "HitFromLeft", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Clone();
};

class CTaskSimpleHitFromRight : public CTaskSimpleRunAnim { // vtable 0x8b8a88
public:
    CTaskSimpleHitFromRight() : CTaskSimpleRunAnim(0, 35, 4.0f, 406, "HitFromRight", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Clone();
};

class CTaskSimpleHitHead : public CTaskSimple { // vtable 0x8ba2bc
public:
    ~CTaskSimpleHitHead();
    CTaskSimpleHitHead();
    void Func_67c7a0(CPed* ped); // 0x67c7a0
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    bool Vfunc7(void*);
    bool field_8; // +0x8
    char pad_9[0x3];
    int field_c; // +0xc
};

class CTaskSimpleHitWall : public CTaskSimpleRunAnim { // vtable 0x8ba288
public:
    CTaskSimpleHitWall() : CTaskSimpleRunAnim(0, 38, 4.0f, 411, "HitWall", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Clone();
    virtual bool Vfunc9(void* p); // 0x6794f0
};

class CTaskSimpleHoldEntity : public CTaskSimple { // vtable 0x8bbe40
public:
    CTaskSimpleHoldEntity(class CEntity* e, struct CVector* offset, char bone, char flags, int animId, int animGroup, bool b); // 0x6bf5a0
    ~CTaskSimpleHoldEntity(); // 0x6bf820
    CTask* Clone();           // 0x6c0cf0
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c); // 0x6c2220
    bool Vfunc7(void* p);     // 0x6c2290
    bool Vfunc8(void* p);     // 0x6c2720
    void Func_6c15d0(CPed* ped);          // 0x6c15d0 starts the anim
    void Func_6c16e0(CPed* ped, bool a);  // 0x6c16e0 attaches / drops the entity
    void Func_6c1a40(CPed* ped);          // 0x6c1a40 (a put-down spot in front of the ped)
    class CEntity* field_8;   // +0x8 the held entity (flag 0x400 on its +0x1c while held)
    float field_c, field_10, field_14; // +0xc offset
    char field_18;            // +0x18 bone
    char field_19;            // +0x19
    char pad_1a[6];
    int field_20;             // +0x20 anim id
    int field_24;             // +0x24 anim group
    int pad_28;
    char* field_2c;           // +0x2c anim block (0x20 records at 0xbd4b90)
    int field_30;             // +0x30
    char field_34;            // +0x34
    char field_35;            // +0x35 (1 from the ctor; 0: entity released by the dtor)
    char field_36;            // +0x36
    char pad_37;
    class CUnk_4d8050* field_38; // +0x38 anim association
};

class CTaskSimpleHurtPedWithCar : public CTaskSimple { // vtable 0x8ba3ec
public:
    CTaskSimpleHurtPedWithCar(CReferenced* vehicle, float speed); // 0x67a510
    bool Vfunc7(void* p); // 0x67a5f0
    CTask* Clone(); // 0x67c300
    ~CTaskSimpleHurtPedWithCar();
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    CReferenced* field_8; // +0x8
    float field_c; // +0xc
    char field_10; // +0x10
};

class CTaskSimpleIKChain : public CTaskSimple { // vtable 0x8b89ec
public:
    void StartBlendOut(int time); // 0x656060
    bool Vfunc7(void* p); // 0x6560a0
    CTask* Clone(); // 0x655f30
    ~CTaskSimpleIKChain(); // 0x655ec0
    CTaskSimpleIKChain();
    int GetTaskType();
    bool Vfunc6(void*, int, void*);
    int field_8; // +0x8 time (ms, -1 forever)
    int field_c; // +0xc blend time (ms)
    int field_10; // +0x10 the IK chain (0xca21e0's)
    char pad_14[0x2];
    short field_16; // +0x16
    short field_18; // +0x18
    char pad_1a[0x2];
    CVector field_1c; // +0x1c
    CReferenced* field_28; // +0x28
    int field_2c; // +0x2c
    CVector field_30; // +0x30
    float field_3c; // +0x3c
    char field_40; // +0x40 had an entity (+0x28)
    char pad_41[0x3];
    float field_44; // +0x44 blend
    int field_48; // +0x48
    float field_4c; // +0x4c blend target
    int field_50; // +0x50
    int field_54; // +0x54
    virtual bool Vfunc9(void* ped); // 0x655ff0 sets up the chain (field_10)
};

class CTaskSimpleIKLookAt : public CTaskSimpleIKChain { // vtable 0x8b9304
public:
    int GetTaskType();
    bool Vfunc9(void* ped); // 0x656410
    char field_58; // +0x58
    char field_59; // +0x59
};

class CTaskSimpleIKManager : public CTaskSimple { // vtable 0x8b92dc (0x1c)
public:
    int GetTaskType();
    bool Vfunc7(void* ped); // 0x655d10
    CTask* field_8[4]; // +0x8 the IK chain tasks
    bool field_18;     // +0x18 done
};

class CTaskSimpleIKPointArm : public CTaskSimpleIKChain { // vtable 0x8b9330
public:
    int GetTaskType();
    bool Vfunc9(void* ped); // 0x6567b0
};

class CTaskSimpleInAir : public CTaskSimple { // vtable 0x8bb704
public:
    ~CTaskSimpleInAir();
    CTaskSimpleInAir(unsigned char, unsigned char, unsigned char); // 0x6a4440
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    bool Vfunc7(void*);
    float field_8;  // +0x8 a position (with +0xc, +0x10)
    float field_c;  // +0xc
    float field_10; // +0x10
    float field_14; // +0x14
    unsigned char field_18; // +0x18
    char pad_19[0x3];
    CUnk_4d8050* field_1c; // +0x1c
    float field_20; // +0x20
    unsigned char field_24_b0 : 1; // +0x24
    unsigned char field_24_b1 : 1; // +0x24
    unsigned char field_24_b2 : 1; // +0x24
    unsigned char : 5;
    char pad_25[0x3];
    int field_28; // +0x28
    int field_2c; // +0x2c timer start (game time)
    int field_30; // +0x30 timer interval
    char field_34; // +0x34 timer set
    char field_35; // +0x35
    char pad_36[0x2];
    CReferenced* field_38; // +0x38
};

class CTaskSimpleJetPack : public CTaskSimple { // vtable 0x8bb830
public:
    CTaskSimpleJetPack(int*, float, int, int); // 0x6a6d70
    void DropJetPack(CPed* ped); // 0x6a6f00
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    bool Vfunc7(void*);
    char pad_8[0x40];
    int field_48; // +0x48
    char pad_4c[0x8];
    float field_54; // +0x54
    int field_58; // +0x58
    char pad_5c[0x4];
    int field_60; // +0x60
    char pad_64[0xb];
    char field_6f; // +0x6f
};

class CTaskSimpleJump : public CTaskSimple { // vtable 0x8bb784
public:
    int GetTaskType();
};

class CTaskSimpleKillPedWithCar : public CTaskSimple { // vtable 0x8ba3c4
public:
    void RumblePlayerPad(); // 0x67d190
    CTaskSimpleKillPedWithCar(CReferenced* vehicle, float speed); // 0x67a250
    void ApplyWheelDetachImpulse(CPed* ped); // 0x67a330
    bool Vfunc7(void* p); // 0x67d290
    CTask* Clone(); // 0x67c270
    ~CTaskSimpleKillPedWithCar();
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    CReferenced* field_8; // +0x8
    float field_c; // +0xc
};

class CTaskSimpleLand : public CTaskSimple { // vtable 0x8bb72c
public:
    int GetTaskType();
    // 0x6a4600 (inlined into 0x6a8970): flag 2 = no anim (id -1), flag 4 set
    CTaskSimpleLand(int id) : field_8(0), field_c(id) { field_10 = (field_10 & ~3) | ((id == -1) << 1) | 4; }
    ~CTaskSimpleLand();
    CTask* Clone();                 // 0x6a7fc0
    bool Vfunc6(void*, int, void*); // 0x6a46b0
    bool Func_6a4760(); // 0x6a4760 anim time in [0.1, 0.1 + step)
    bool Func_6a47a0(); // 0x6a47a0 the same at 0.2
    bool Vfunc7(void* ped); // 0x6a9080
    CUnk_4d8050* field_8; // +0x8 the land anim
    int field_c;          // +0xc its anim id
    unsigned char field_10; // +0x10 flags 1, 2, 4
};

class CTaskSimpleLookAbout : public CTaskSimpleRunTimedAnim { // vtable 0x8a3a08
public:
    CTaskSimpleLookAbout(int a0) : CTaskSimpleRunTimedAnim(0, 9, 4.0f, -4.0f, a0, 422, "LookAbout", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Clone();
    virtual bool Vfunc9(void* ped); // 0x4939b0
    char pad_10[0x10];
    int field_20; // +0x20
    char pad_24[0xf];
    char field_33; // +0x33
};

class CTaskSimplePause : public CTaskSimple { // vtable 0x8a3b34
public:
    CTaskSimplePause(int duration); // 0x494050
    ~CTaskSimplePause() {}          // 0x494190 (deleting)
    int GetTaskType();
    CTask* Clone();      // 0x494090
    bool Vfunc7(void*);  // 0x494140
    bool Vfunc6(void*, int, void*);
    int field_8; // +0x8
    int field_c; // +0xc
    char field_10; // +0x10
    char field_11; // +0x11 (the ctor clears +0x10 as a word)
    char pad_12[2];
    int field_14; // +0x14 duration
};

class CTaskSimplePickUpBike : public CTaskSimple { // vtable 0x8b9d44
public:
    CTaskSimplePickUpBike(CReferenced* a0, int a1, int a2) { field_8 = 0; field_c = 0; field_10 = a0; field_14 = a1; field_18 = a2; if (field_10) field_10->AddReference(&field_10); } // inline: rebuilt from the copy in Vfunc1 (out of line: 0x66b1b0)
    ~CTaskSimplePickUpBike(); // 0x66b230 (deleting: 0x670650)
    int GetTaskType();
    bool Vfunc6(void*, int, void*);
    CTask* Clone();           // 0x66ece0
    bool Vfunc7(void*);       // 0x673f40
    bool Vfunc8(void*);       // 0x66b2d0
    void StartAnim_6706d0(CPed* ped); // 0x6706d0
    char field_8; // +0x8
    char pad_9[0x3];
    int field_c; // +0xc
    CReferenced* field_10; // +0x10
    int field_14; // +0x14
    int field_18; // +0x18
};

class CTaskSimplePickUpEntity : public CTaskSimpleHoldEntity { // vtable 0x8bbe68
public:
    int GetTaskType();
};

class CTaskSimplePlayHandSignalAnim : public CTaskSimpleAnim { // vtable 0x8b83b8
public:
    int GetTaskType();
};

class CTaskSimplePlayerOnFire : public CTaskSimple { // vtable 0x8b92b4
public:
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
};

class CTaskSimplePlayerOnFoot : public CTaskSimple { // vtable 0x8bbbac
public:
    CTaskSimplePlayerOnFoot();
    ~CTaskSimplePlayerOnFoot() {}
    CTask* Clone(); // 0x6b8160
    int GetTaskType();
    bool Vfunc6(void* ped, int priority, void* ev); // 0x6b2430
    bool Vfunc7(void* ped);                         // 0x6b5570
    void Func_6b2610(void* ped);                    // 0x6b2610
    void Func_6b3ee0(void* ped);                    // 0x6b3ee0
    void Func_6b4150(void* ped);                    // 0x6b4150
    void Func_6b4900(void* ped);                    // 0x6b4900
    void Func_6b4c50(void* ped);                    // 0x6b4c50
    void Func_6b50f0(void* ped, char noJump);        // 0x6b50f0
    int field_8;  // +0x8 the "playidles" anim block
    unsigned field_c; // +0xc frame time of the last ProcessPed
    int field_10; // +0x10
    float field_14; // +0x14
    int field_18; // +0x18
};

class CTaskSimplePutDownEntity : public CTaskSimpleHoldEntity { // vtable 0x8bbe90
public:
    int GetTaskType();
};

class CTaskSimpleRunNamedAnim : public CTaskSimpleAnim { // vtable 0x8b8340
public:
    int GetTaskType();
    // +0x10 anim name, +0x28 block name, +0x38 blend, +0x3c anim hierarchy, +0x40 time (-1: none),
    // +0x44 timer, +0x50 offset, +0x5c anim flags, +0x60 anim id (through casts)
    CTaskSimpleRunNamedAnim(const char* anim, const char* block, int flags, float blend, int time,
                            bool b1, bool b4, bool b5, bool b2); // 0x63a060 (+0xc bits 1, 4, 5, 2)
    CTask* Clone();                // 0x63aed0
    bool Vfunc7(void* ped);        // 0x63b750
    void Func_63a1f0(void* ped);   // 0x63a1f0 moves the ped by the offset (+0x50), clears +0xc bit 6
    void Func_63b300(void* ped);   // 0x63b300 starts the anim
    char pad_10[0x54];
};
typedef char CTaskSimpleRunNamedAnim_size_check[sizeof(CTaskSimpleRunNamedAnim) == 0x64 ? 1 : -1];

class CTaskSimpleSay : public CTaskSimple { // vtable 0x8a3a8c
public:
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
};

class CTaskSimpleScratchHead : public CTaskSimpleRunAnim { // vtable 0x8a399c
public:
    CTaskSimpleScratchHead() : CTaskSimpleRunAnim(0, 135, 4.0f, 421, "ScratchHead", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Clone();
};

class CTaskSimpleSetCharDecisionMaker : public CTaskSimple { // vtable 0x8a3720
public:
    CTaskSimpleSetCharDecisionMaker(int);
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    CTask* Clone();
    bool Vfunc7(void*);
    int field_8; // +0x8
};

class CTaskSimpleSetCharIgnoreWeaponRangeFlag : public CTaskSimple { // vtable 0x8a3864
public:
    CTaskSimpleSetCharIgnoreWeaponRangeFlag(char);
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    CTask* Clone();
    bool Vfunc7(void*);
    char field_8; // +0x8
};

class CTaskSimpleSetKindaStayInSamePlace : public CTaskSimple { // vtable 0x8b8c44
public:
    CTask* Clone(); // 0x6581b0
    ~CTaskSimpleSetKindaStayInSamePlace() {}
    CTaskSimpleSetKindaStayInSamePlace(char);
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    bool Vfunc7(void*);
    char field_8; // +0x8
};

class CTaskSimpleSetPedAsAutoDriver : public CTaskSimple { // vtable 0x8ba0ac
public:
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
};

class CTaskSimpleSetStayInSamePlace : public CTaskSimple { // vtable 0x8b8c1c
public:
    CTask* Clone(); // 0x658150
    ~CTaskSimpleSetStayInSamePlace() {}
    CTaskSimpleSetStayInSamePlace(char);
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    bool Vfunc7(void*);
    char field_8; // +0x8
};

class CTaskSimpleShakeFist : public CTaskSimple { // vtable 0x8bbd98
public:
    ~CTaskSimpleShakeFist();
    CTaskSimpleShakeFist();
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    bool Vfunc7(void*);
    char field_8; // +0x8
    char pad_9[0x3];
    int field_c; // +0xc
};

class CTaskSimpleSitDown : public CTaskSimple { // vtable 0x8b8dfc
public:
    CTask* Clone(); // 0x6587f0
    ~CTaskSimpleSitDown();
    CTaskSimpleSitDown(char);
    int GetTaskType();
    void Func_65a6f0(void*); // 0x65a6f0
    bool Vfunc7(void*);
    bool Vfunc6(void*, int, void*);
    char field_8; // +0x8
    char field_9; // +0x9
    char pad_a[0x2];
    int field_c; // +0xc
};

class CTaskSimpleSitIdle : public CTaskSimple { // vtable 0x8b8e24
public:
    int GetTaskType();
};

class CTaskSimpleSlideToCoord : public CTaskSimpleRunNamedAnim { // vtable 0x8bb1b4
public:
    int GetTaskType();
};

class CTaskSimpleStandStill : public CTaskSimple { // vtable 0x8b8bf4 (0x20; ctor 0x651550 staged in build/exe/pending)
public:
    CTaskSimpleStandStill(int time, bool looped, bool idle, float blend); // 0x651550
    int GetTaskType();
    bool Vfunc6(void*, int, void*);
    CTask* Clone();         // 0x658270
    bool Vfunc7(void* ped); // 0x6515b0
    int field_8;   // +0x8 time (ms, < 0: forever)
    int field_c;   // +0xc start time
    int field_10;  // +0x10 duration
    char field_14; // +0x14 started
    char field_15; // +0x15 restart the timer
    char pad_16[2];
    char field_18; // +0x18 looped
    char field_19; // +0x19 ends with the idle anim (3)
    char pad_1a[2];
    float field_1c; // +0x1c blend delta
};

class CTaskSimpleOnEscalator : public CTaskSimpleStandStill { // vtable 0x8a5434
public:
    int GetTaskType();
};

class CTaskSimpleStandUp : public CTaskSimple { // vtable 0x8b8e4c
public:
    CTask* Clone(); // 0x658900
    ~CTaskSimpleStandUp();
    CTaskSimpleStandUp(char);
    int GetTaskType();
    void Func_6534e0(void*); // 0x6534e0
    bool Vfunc7(void*);
    bool Vfunc6(void*, int, void*);
    char field_8; // +0x8
    char field_9; // +0x9
    char pad_a[0x2];
    int field_c; // +0xc
};

class CTaskSimpleStealthKill : public CTaskSimple { // vtable 0x8b88dc
public:
    bool Vfunc7(void* p); // 0x650690
    bool Vfunc6(void* a, int b, void* c); // 0x6426a0
    CTask* Clone(); // 0x643970
    ~CTaskSimpleStealthKill();
    int GetTaskType();
    char pad_8[0x4];
    CReferenced* field_c; // +0xc
    char pad_10[0x8];
    CUnk_4d8050* field_18; // +0x18
};

class CTaskSimpleSwim : public CTaskSimple { // vtable 0x8bbbe4
public:
    CTaskSimpleSwim(int*, int); // 0x6b5690
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    bool Vfunc7(void*);
    char pad_8[0xc];
    int field_14; // +0x14
    char pad_18[0x8];
    int field_20; // +0x20
    char pad_24[0x3f];
    char field_63; // +0x63
};

class CTaskSimpleThrowControl : public CTaskSimple { // vtable 0x8b85d4
public:
    ~CTaskSimpleThrowControl();
    CTaskSimpleThrowControl(CReferenced*, int*); // 0x63f4d0
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    bool Vfunc7(void*);
    char pad_8[0x4];
    CReferenced* field_c; // +0xc
    int field_10; // +0x10
    char pad_14[0x7];
    char field_1b; // +0x1b
};

class CTaskSimpleThrowProjectile : public CTaskSimple { // vtable 0x8b85ac
public:
    bool Vfunc7(void* p); // 0x64c2b0
    bool Vfunc6(void* a, int b, void* c); // 0x63f390
    CTask* Clone(); // 0x643030
    ~CTaskSimpleThrowProjectile();
    int GetTaskType();
    char pad_8[0x4];
    CUnk_4d8050* field_c; // +0xc
    CReferenced* field_10; // +0x10
};

class CTaskSimpleTired : public CTaskSimple { // vtable 0x8b8dd4
public:
    int GetTaskType();
};

class CTaskSimpleTogglePedThreatScanner : public CTaskSimple { // vtable 0x8a3be8
public:
    ~CTaskSimpleTogglePedThreatScanner() {}
    CTaskSimpleTogglePedThreatScanner(char, char, char);
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    CTask* Clone();
    bool Vfunc7(void*);
    char field_8; // +0x8
    char field_9; // +0x9
    char field_a; // +0xa
};

class CTaskSimpleTriggerLookAt : public CTaskSimple { // vtable 0x8b935c
public:
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
};

class CTaskSimpleTurn180 : public CTaskSimple { // vtable 0x8b8f4c
public:
    CTask* Clone(); // 0x658b50
    ~CTaskSimpleTurn180();
    CTaskSimpleTurn180();
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    bool Vfunc7(void*);
    char field_8; // +0x8
    char pad_9[0x3];
    int field_c; // +0xc
};

class CTaskSimpleUninterruptable : public CTaskSimple { // vtable 0x8a2af8
public:
    CTaskSimpleUninterruptable();
    ~CTaskSimpleUninterruptable() {}
    int GetTaskType();
    bool Vfunc7(void* p);
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
};

class CTaskSimpleUseAtm : public CTaskSimpleRunAnim { // vtable 0x8a39d4
public:
    CTaskSimpleUseAtm() : CTaskSimpleRunAnim(0, 151, 4.0f, 420, "UseAtm", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Clone();
};

class CTaskSimpleUseGun : public CTaskSimple { // vtable 0x8b853c
public:
    bool Vfunc8(void* p); // 0x645250
    bool Vfunc7(void* p); // 0x64b640
    bool Vfunc6(void* a, int b, void* c); // 0x6451a0
    CTask* Clone(); // 0x642f30
    ~CTaskSimpleUseGun();
    int GetTaskType();
    char pad_8[0x14];
    CReferenced* field_1c; // +0x1c
    char pad_20[0xc];
    CUnk_4d8050* field_2c; // +0x2c
};

class CTaskSimpleWaitForBus : public CTaskSimple { // vtable 0x8b910c
public:
    CTask* Clone(); // 0x659390
    ~CTaskSimpleWaitForBus() {}
    CTaskSimpleWaitForBus();
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    bool Vfunc7(void*);
    int field_8; // +0x8
};

class CTaskSimpleWaitForPizza : public CTaskSimple { // vtable 0x8b913c
public:
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
};

class CTaskSimpleWaitUntilAreaCodesMatch : public CTaskSimpleStandStill { // vtable 0x8b94f4
public:
    int GetTaskType();
    bool Vfunc6(void*, int, void*);
};

class CTaskSimpleWaitUntilLeaderAreaCodesMatch : public CTaskSimpleWaitUntilAreaCodesMatch { // vtable 0x8b749c
public:
    int GetTaskType();
};

class CTaskSimpleWaitUntilPedIsInCar : public CTaskSimple { // vtable 0x8ba184
public:
    bool Vfunc7(void* p); // 0x66e8c0
    CTask* Clone(); // 0x66fad0
    ~CTaskSimpleWaitUntilPedIsInCar();
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    CReferenced* field_8; // +0x8
};

class CTaskSimpleWaitUntilPedIsOutCar : public CTaskSimple { // vtable 0x8ba15c
public:
    CTaskSimpleWaitUntilPedIsOutCar(CReferenced* ped, CVector* pos); // 0x66e610 (0x1c)
    bool Vfunc7(void* p); // 0x66e700
    CTask* Clone(); // 0x66fa40
    ~CTaskSimpleWaitUntilPedIsOutCar();
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    CReferenced* field_8; // +0x8
};
