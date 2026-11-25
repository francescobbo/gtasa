#pragma once
// Task classes derived from CTaskSimple (RTTI names; vtable addresses in comments).
// One declaration per class, unified from the per-unit declarations of the bulk lifters
// (tools/lowhang). Members are only what matched code proves; slot names: see the base headers.
#include "Task.h"
#include "tasks/TaskPlaceholders.h"
#include "Referenced.h"

class CTaskInteriorLieInBed : public CTaskSimple { // vtable 0x8bb53c
public:
    ~CTaskInteriorLieInBed();
    CTaskInteriorLieInBed(int, int, unsigned char, unsigned char); // 0x6a1230
    int Vfunc4();
    CTask* Vfunc1();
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
    int Vfunc4();
};

class CTaskInteriorSitInChair : public CTaskSimple { // vtable 0x8bb514
public:
    int Vfunc4();
};

class CTaskLeanOnVehicle : public CTaskSimple { // vtable 0x8bac5c
public:
    ~CTaskLeanOnVehicle();
    int Vfunc4();
    CReferenced* field_8; // +0x8
    char pad_c[0x8];
    CUnk_4d8050* field_14; // +0x14
};

class CTaskSimpleRunAnim : public CTaskSimple { // vtable 0x8b8318
public:
    CTaskSimpleRunAnim(int, int, float, short, const char*, char); // 0x639fd0
    CTask* Vfunc1();
    int Vfunc4();
    bool Vfunc6(void*, int, void*);
    bool Vfunc7(void*);
};

class CTaskSimpleAbseil : public CTaskSimpleRunAnim { // vtable 0x8ba568
public:
    CTaskSimpleAbseil() : CTaskSimpleRunAnim(0, 152, 4.0f, 423, "Abseil", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Vfunc1();
    char pad_8[0x17];
    char field_1f; // +0x1f
};

class CTaskSimpleAchieveHeading : public CTaskSimple { // vtable 0x8baf04
public:
    ~CTaskSimpleAchieveHeading() {}
    CTaskSimpleAchieveHeading(float, float, float);
    int Vfunc4();
    float field_8; // +0x8
    float field_c; // +0xc
    float field_10; // +0x10
    unsigned char field_14; // +0x14
};

class CTaskSimpleAffectSecondaryBehaviour : public CTaskSimple { // vtable 0x8bbe18
public:
    ~CTaskSimpleAffectSecondaryBehaviour() {}
    CTaskSimpleAffectSecondaryBehaviour(char, int, int);
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
    char field_8; // +0x8
    char pad_9[0x3];
    int field_c; // +0xc
    int field_10; // +0x10
};

class CTaskSimpleAnim : public CTaskSimple { // vtable 0x8b82f0
public:
    ~CTaskSimpleAnim() {}
    CTaskSimpleAnim(char);
    int field_8; // +0x8
    char field_c; // +0xc
};

class CTaskSimpleArrestPed : public CTaskSimple { // vtable 0x8bbc74
public:
    int Vfunc4();
};

class CTaskSimpleBeHit : public CTaskSimple { // vtable 0x8b8674
public:
    int Vfunc4();
};

class CTaskSimpleBeHitWhileMoving : public CTaskSimple { // vtable 0x8b8624
public:
    CTaskSimpleBeHitWhileMoving(int a0, int a1) { field_10 = a1; field_8 = 0; field_c = a0; field_14 = 0; } // inline: rebuilt from the copy in Vfunc1
    int Vfunc4();
    void Func_63fb90(void*); // 0x63fb90
    bool Vfunc7(void*);
    CTask* Vfunc1();
    bool Vfunc6(void*, int, void*);
    char field_8; // +0x8
    char pad_9[0x3];
    int field_c; // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
};

class CTaskSimpleBeKickedOnGround : public CTaskSimple { // vtable 0x8b85fc
public:
    ~CTaskSimpleBeKickedOnGround() {}
    CTaskSimpleBeKickedOnGround();
    int Vfunc4();
    void Func_63f950(void*); // 0x63f950
    bool Vfunc7(void*);
    bool Vfunc6(void*, int, void*);
    char field_8; // +0x8
    char pad_9[0x3];
    int field_c; // +0xc
};

class CTaskSimpleBikeJacked : public CTaskSimple { // vtable 0x8ba05c
public:
    int Vfunc4();
    bool Vfunc6(void*, int, void*);
    char pad_8[0x4];
    CTaskSimpleBikeJacked* field_c; // +0xc
    char pad_10[0xc];
    float field_1c; // +0x1c
};

class CTaskSimpleCarAlign : public CTaskSimple { // vtable 0x8b9ccc
public:
    int Vfunc4();
    bool Vfunc6(void*, int, void*);
    char pad_8[0x4];
    CTaskSimpleCarAlign* field_c; // +0xc
    char pad_10[0xc];
    float field_1c; // +0x1c
};

class CTaskSimpleCarCloseDoorFromInside : public CTaskSimple { // vtable 0x8b9d6c
public:
    ~CTaskSimpleCarCloseDoorFromInside();
    CTaskSimpleCarCloseDoorFromInside(CReferenced* a0, int a1, CUnk_6749a5* a2) { field_8 = 0; field_c = 0; field_10 = a0; field_14 = a1; field_18 = a2; if (field_10) field_10->AddReference(&field_10); } // inline: rebuilt from the copy in Vfunc1
    int Vfunc4();
    bool Vfunc8(void*);
    CTask* Vfunc1();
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
    int Vfunc4();
    bool Vfunc8(void*);
    CTask* Vfunc1();
    bool Vfunc6(void*, int, void*);
    bool Vfunc7(void*);
    char field_8; // +0x8
    char pad_9[0x3];
    int field_c; // +0xc
    CReferenced* field_10; // +0x10
    int field_14; // +0x14
    CUnk_6749a5* field_18; // +0x18
};

class CTaskSimpleCarDrive : public CTaskSimple { // vtable 0x8b9908
public:
    int Vfunc4();
};

class CTaskSimpleCarDriveTimed : public CTaskSimpleCarDrive { // vtable 0x8a37b8
public:
    int Vfunc4();
};

class CTaskSimpleCarFallOut : public CTaskSimple { // vtable 0x8ba084
public:
    ~CTaskSimpleCarFallOut();
    int Vfunc4();
    char pad_8[0x8];
    CReferenced* field_10; // +0x10
};

class CTaskSimpleCarForcePedOut : public CTaskSimple { // vtable 0x8b9f28
public:
    ~CTaskSimpleCarForcePedOut();
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
    CReferenced* field_8; // +0x8
};

class CTaskSimpleCarGetIn : public CTaskSimple { // vtable 0x8b9dbc
public:
    CTaskSimpleCarGetIn(CReferenced* a0, int a1, int a2) { field_8 = 0; field_c = 0; field_18 = a0; field_1c = a1; field_20 = a2; if (field_18) field_18->AddReference(&field_18); } // inline: rebuilt from the copy in Vfunc1
    int Vfunc4();
    bool Vfunc6(void*, int, void*);
    CTask* Vfunc1();
    bool Vfunc7(void*);
    bool Vfunc8(void*);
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
    int Vfunc4();
    bool Vfunc6(void*, int, void*);
    char pad_8[0x4];
    CTaskSimpleCarGetOut* field_c; // +0xc
    char pad_10[0xc];
    float field_1c; // +0x1c
};

class CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse : public CTaskSimple { // vtable 0x8b9e5c
public:
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
};

class CTaskSimpleCarJumpOut : public CTaskSimple { // vtable 0x8b9efc
public:
    ~CTaskSimpleCarJumpOut();
    CTaskSimpleCarJumpOut(int, int, int); // 0x671a70
    int Vfunc4();
    CTask* Vfunc1();
    bool Vfunc6(void*, int, void*);
    bool Vfunc7(void*);
    bool Vfunc8(void*);
    char pad_8[0x4];
    CUnk_4d8050* field_c; // +0xc
    int field_10; // +0x10
    char pad_14[0x4];
    int field_18; // +0x18
    char pad_1c[0x4];
    int field_20; // +0x20
};

class CTaskSimpleCarOpenDoorFromOutside : public CTaskSimple { // vtable 0x8b9cf4
public:
    int Vfunc4();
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
    int Vfunc4();
    bool Vfunc6(void*, int, void*);
    CTask* Vfunc1();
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
    ~CTaskSimpleCarSetPedInAsDriver();
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
    char pad_8[0x8];
    CReferenced* field_10; // +0x10
};

class CTaskSimpleCarSetPedInAsPassenger : public CTaskSimple { // vtable 0x8b9e84
public:
    ~CTaskSimpleCarSetPedInAsPassenger();
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
    char pad_8[0x8];
    CReferenced* field_10; // +0x10
};

class CTaskSimpleCarSetPedOut : public CTaskSimple { // vtable 0x8b9f50
public:
    ~CTaskSimpleCarSetPedOut();
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
    CReferenced* field_8; // +0x8
};

class CTaskSimpleCarSetPedSlowDraggedOut : public CTaskSimple { // vtable 0x8b9fd4
public:
    ~CTaskSimpleCarSetPedSlowDraggedOut();
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
    CReferenced* field_8; // +0x8
};

class CTaskSimpleCarSetTempAction : public CTaskSimpleCarDrive { // vtable 0x8b9a8c
public:
    int Vfunc4();
};

class CTaskSimpleCarShuffle : public CTaskSimple { // vtable 0x8b9de4
public:
    CTaskSimpleCarShuffle(CReferenced* a0, int a1, int a2) { field_8 = 0; field_c = 0; field_10 = a0; field_14 = a1; field_18 = a2; if (field_10) field_10->AddReference(&field_10); } // inline: rebuilt from the copy in Vfunc1
    int Vfunc4();
    bool Vfunc6(void*, int, void*);
    CTask* Vfunc1();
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
    ~CTaskSimpleCarSlowBeDraggedOut();
    int Vfunc4();
    char pad_8[0x4];
    CUnk_4d8050* field_c; // +0xc
    CReferenced* field_10; // +0x10
};

class CTaskSimpleCarSlowDragPedOut : public CTaskSimple { // vtable 0x8b9f84
public:
    ~CTaskSimpleCarSlowDragPedOut();
    int Vfunc4();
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
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
    CTask* Vfunc1();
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
    int Vfunc4();
    CTask* Vfunc1();
    bool Vfunc6(void*, int, void*);
    bool Vfunc7(void*);
    bool Vfunc8(void*);
    CReferenced* field_8; // +0x8
    char pad_c[0x4];
    int field_10; // +0x10
};

class CTaskSimpleChoking : public CTaskSimple { // vtable 0x8b864c
public:
    CTaskSimpleChoking(int, unsigned char); // 0x63ff80
    int Vfunc4();
    CTask* Vfunc1();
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
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
    CTask* Vfunc1();
    bool Vfunc7(void*);
};

class CTaskSimpleClimb : public CTaskSimple { // vtable 0x8bb7ec
public:
    CTaskSimpleClimb(int, int*, float, unsigned char, unsigned char, unsigned char); // 0x6a5840
    int Vfunc4();
    CTask* Vfunc1();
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

class CTaskSimpleCreateCarAndGetIn : public CTaskSimple { // vtable 0x8ba134
public:
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
};

class CTaskSimpleDead : public CTaskSimple { // vtable 0x8b8d94
public:
    ~CTaskSimpleDead() {}
    CTaskSimpleDead(int, char);
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
    int field_8; // +0x8
    char field_c; // +0xc
};

class CTaskSimpleDie : public CTaskSimple { // vtable 0x8b8c94
public:
    int Vfunc4();
};

class CTaskSimpleDieInCar : public CTaskSimpleDie { // vtable 0x8b8cbc
public:
    int Vfunc4();
};

class CTaskSimpleDoHandSignal : public CTaskSimple { // vtable 0x8babc4
public:
    ~CTaskSimpleDoHandSignal() {}
    CTaskSimpleDoHandSignal();
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
    char field_8; // +0x8
};

class CTaskSimpleDrown : public CTaskSimpleDie { // vtable 0x8b8d14
public:
    int Vfunc4();
};

class CTaskSimpleDrownInCar : public CTaskSimple { // vtable 0x8b8d3c
public:
    ~CTaskSimpleDrownInCar() {}
    CTaskSimpleDrownInCar();
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
    bool Vfunc7(void*);
};

class CTaskSimpleDuck : public CTaskSimple { // vtable 0x8bbeec
public:
    int Vfunc4();
};

class CTaskSimpleDuckToggle : public CTaskSimple { // vtable 0x8b8c6c
public:
    ~CTaskSimpleDuckToggle() {}
    CTaskSimpleDuckToggle(int);
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
    bool Vfunc7(void*);
    int field_8; // +0x8
};

class CTaskSimpleDuckWhileShotsWhizzing : public CTaskSimpleDuck { // vtable 0x8bbf1c
public:
    int Vfunc4();
};

class CTaskSimpleEvasiveDive : public CTaskSimple { // vtable 0x8ba33c
public:
    ~CTaskSimpleEvasiveDive();
    int Vfunc4();
    void Func_67c9a0(void*); // 0x67c9a0
    bool Vfunc7(void*);
    CReferenced* field_8; // +0x8
    char field_c; // +0xc
    char pad_d[0x3];
    int field_10; // +0x10
};

class CTaskSimpleEvasiveStep : public CTaskSimple { // vtable 0x8ba2e4
public:
    ~CTaskSimpleEvasiveStep();
    int Vfunc4();
    CReferenced* field_8; // +0x8
    char pad_c[0x4];
    CUnk_4d8050* field_10; // +0x10
};

class CTaskSimpleFacial : public CTaskSimple { // vtable 0x8bbdc0
public:
    int Vfunc4();
};

class CTaskSimpleFall : public CTaskSimple { // vtable 0x8bb644
public:
    CTaskSimpleFall(int a0, int a1, int a2) { field_18 = a1; field_1c = a1; field_8 = 0; field_c = a0; field_10 = a2; field_14 = 0; } // inline: rebuilt from the copy in Vfunc1
    int Vfunc4();
    CTask* Vfunc1();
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
    int Vfunc4();
};

class CTaskSimpleFightingControl : public CTaskSimple { // vtable 0x8b8514
public:
    ~CTaskSimpleFightingControl();
    int Vfunc4();
    char pad_8[0x4];
    CReferenced* field_c; // +0xc
};

class CTaskSimpleGangDriveBy : public CTaskSimple { // vtable 0x8b8790
public:
    int Vfunc4();
};

class CTaskSimpleGetUp : public CTaskSimple { // vtable 0x8bb5ec
public:
    ~CTaskSimpleGetUp();
    CTaskSimpleGetUp();
    int Vfunc4();
    short field_8; // +0x8
    char pad_a[0x2];
    int field_c; // +0xc
};

class CTaskSimpleGiveCPR : public CTaskSimple { // vtable 0x8ba5dc
public:
    ~CTaskSimpleGiveCPR();
    CTaskSimpleGiveCPR(int);
    int Vfunc4();
    char field_8; // +0x8
    char pad_9[0x3];
    int field_c; // +0xc
    int field_10; // +0x10
};

class CTaskSimpleGoTo : public CTaskSimple { // vtable 0x8bae9c
public:
};

class CTaskSimpleGoToPoint : public CTaskSimpleGoTo { // vtable 0x8baedc
public:
    int Vfunc4();
};

class CTaskSimpleGunControl : public CTaskSimple { // vtable 0x8b8584
public:
    ~CTaskSimpleGunControl();
    int Vfunc4();
    char pad_8[0x4];
    CReferenced* field_c; // +0xc
};

class CTaskSimpleHitByGunFromFront : public CTaskSimpleRunAnim { // vtable 0x8b8ac4
public:
    CTaskSimpleHitByGunFromFront() : CTaskSimpleRunAnim(0, 28, 4.0f, 408, "HitByGunFromFront", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Vfunc1();
    char pad_8[0x17];
    char field_1f; // +0x1f
};

class CTaskSimpleHitByGunFromLeft : public CTaskSimpleRunAnim { // vtable 0x8b8b44
public:
    CTaskSimpleHitByGunFromLeft() : CTaskSimpleRunAnim(0, 29, 4.0f, 409, "HitByGunFromLeft", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Vfunc1();
    char pad_8[0x17];
    char field_1f; // +0x1f
};

class CTaskSimpleHitByGunFromRear : public CTaskSimpleRunAnim { // vtable 0x8b8b04
public:
    CTaskSimpleHitByGunFromRear() : CTaskSimpleRunAnim(0, 30, 4.0f, 407, "HitByGunFromRear", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Vfunc1();
    char pad_8[0x17];
    char field_1f; // +0x1f
};

class CTaskSimpleHitByGunFromRight : public CTaskSimpleRunAnim { // vtable 0x8b8b84
public:
    CTaskSimpleHitByGunFromRight() : CTaskSimpleRunAnim(0, 31, 4.0f, 410, "HitByGunFromRight", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Vfunc1();
    char pad_8[0x17];
    char field_1f; // +0x1f
};

class CTaskSimpleHitFromBack : public CTaskSimpleRunAnim { // vtable 0x8b8a18
public:
    CTaskSimpleHitFromBack() : CTaskSimpleRunAnim(0, 34, 4.0f, 403, "HitFromBack", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Vfunc1();
    char pad_8[0x17];
    char field_1f; // +0x1f
};

class CTaskSimpleHitFromBehind : public CTaskSimpleRunAnim { // vtable 0x8ba24c
public:
    CTaskSimpleHitFromBehind() : CTaskSimpleRunAnim(0, 40, 4.0f, 414, "HitFromBehind", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Vfunc1();
    char pad_8[0x17];
    char field_1f; // +0x1f
};

class CTaskSimpleHitFromFront : public CTaskSimpleRunAnim { // vtable 0x8b95ac
public:
    CTaskSimpleHitFromFront() : CTaskSimpleRunAnim(0, 32, 4.0f, 404, "HitFromFront", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Vfunc1();
    char pad_8[0x17];
    char field_1f; // +0x1f
};

class CTaskSimpleHitFromLeft : public CTaskSimpleRunAnim { // vtable 0x8b8a50
public:
    CTaskSimpleHitFromLeft() : CTaskSimpleRunAnim(0, 33, 4.0f, 405, "HitFromLeft", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Vfunc1();
    char pad_8[0x17];
    char field_1f; // +0x1f
};

class CTaskSimpleHitFromRight : public CTaskSimpleRunAnim { // vtable 0x8b8a88
public:
    CTaskSimpleHitFromRight() : CTaskSimpleRunAnim(0, 35, 4.0f, 406, "HitFromRight", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Vfunc1();
    char pad_8[0x17];
    char field_1f; // +0x1f
};

class CTaskSimpleHitHead : public CTaskSimple { // vtable 0x8ba2bc
public:
    ~CTaskSimpleHitHead();
    CTaskSimpleHitHead();
    int Vfunc4();
    CTask* Vfunc1();
    bool Vfunc6(void*, int, void*);
    bool Vfunc7(void*);
    char field_8; // +0x8
    char pad_9[0x3];
    int field_c; // +0xc
};

class CTaskSimpleHitWall : public CTaskSimpleRunAnim { // vtable 0x8ba288
public:
    CTaskSimpleHitWall() : CTaskSimpleRunAnim(0, 38, 4.0f, 411, "HitWall", 0) {} // inline: rebuilt from the copy in Vfunc1
    CTask* Vfunc1();
    char pad_8[0x17];
    char field_1f; // +0x1f
};

class CTaskSimpleHoldEntity : public CTaskSimple { // vtable 0x8bbe40
public:
    int Vfunc4();
};

class CTaskSimpleHurtPedWithCar : public CTaskSimple { // vtable 0x8ba3ec
public:
    ~CTaskSimpleHurtPedWithCar();
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
    CReferenced* field_8; // +0x8
};

class CTaskSimpleIKChain : public CTaskSimple { // vtable 0x8b89ec
public:
    ~CTaskSimpleIKChain() {}
    CTaskSimpleIKChain();
    int Vfunc4();
    bool Vfunc6(void*, int, void*);
    int field_8; // +0x8
    char pad_c[0x3c];
    int field_48; // +0x48
    char pad_4c[0x8];
    int field_54; // +0x54
};

class CTaskSimpleIKManager : public CTaskSimple { // vtable 0x8b92dc
public:
    int Vfunc4();
};

class CTaskSimpleInAir : public CTaskSimple { // vtable 0x8bb704
public:
    ~CTaskSimpleInAir();
    CTaskSimpleInAir(unsigned char, unsigned char, unsigned char); // 0x6a4440
    int Vfunc4();
    CTask* Vfunc1();
    bool Vfunc6(void*, int, void*);
    bool Vfunc7(void*);
    char pad_8[0x14];
    CUnk_4d8050* field_1c; // +0x1c
    char pad_20[0x4];
    unsigned char field_24_b0 : 1; // +0x24
    unsigned char field_24_b1 : 1; // +0x24
    unsigned char field_24_b2 : 1; // +0x24
    unsigned char : 5;
    char pad_25[0x13];
    CReferenced* field_38; // +0x38
};

class CTaskSimpleJetPack : public CTaskSimple { // vtable 0x8bb830
public:
    CTaskSimpleJetPack(int*, float, int, int); // 0x6a6d70
    int Vfunc4();
    CTask* Vfunc1();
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
    int Vfunc4();
};

class CTaskSimpleKillPedWithCar : public CTaskSimple { // vtable 0x8ba3c4
public:
    ~CTaskSimpleKillPedWithCar();
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
    CReferenced* field_8; // +0x8
};

class CTaskSimpleLand : public CTaskSimple { // vtable 0x8bb72c
public:
    int Vfunc4();
};

class CTaskSimplePickUpBike : public CTaskSimple { // vtable 0x8b9d44
public:
    CTaskSimplePickUpBike(CReferenced* a0, int a1, int a2) { field_8 = 0; field_c = 0; field_10 = a0; field_14 = a1; field_18 = a2; if (field_10) field_10->AddReference(&field_10); } // inline: rebuilt from the copy in Vfunc1
    int Vfunc4();
    bool Vfunc6(void*, int, void*);
    CTask* Vfunc1();
    bool Vfunc7(void*);
    bool Vfunc8(void*);
    char field_8; // +0x8
    char pad_9[0x3];
    int field_c; // +0xc
    CReferenced* field_10; // +0x10
    int field_14; // +0x14
    int field_18; // +0x18
};

class CTaskSimplePickUpEntity : public CTaskSimpleHoldEntity { // vtable 0x8bbe68
public:
    int Vfunc4();
};

class CTaskSimplePlayHandSignalAnim : public CTaskSimpleAnim { // vtable 0x8b83b8
public:
    int Vfunc4();
};

class CTaskSimplePlayerOnFire : public CTaskSimple { // vtable 0x8b92b4
public:
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
};

class CTaskSimplePlayerOnFoot : public CTaskSimple { // vtable 0x8bbbac
public:
    CTaskSimplePlayerOnFoot();
    int Vfunc4();
};

class CTaskSimplePutDownEntity : public CTaskSimpleHoldEntity { // vtable 0x8bbe90
public:
    int Vfunc4();
};

class CTaskSimpleRunNamedAnim : public CTaskSimpleAnim { // vtable 0x8b8340
public:
    int Vfunc4();
};

class CTaskSimpleSetCharDecisionMaker : public CTaskSimple { // vtable 0x8a3720
public:
    ~CTaskSimpleSetCharDecisionMaker() {}
    CTaskSimpleSetCharDecisionMaker(int);
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
    CTask* Vfunc1();
    bool Vfunc7(void*);
    int field_8; // +0x8
};

class CTaskSimpleSetCharIgnoreWeaponRangeFlag : public CTaskSimple { // vtable 0x8a3864
public:
    ~CTaskSimpleSetCharIgnoreWeaponRangeFlag() {}
    CTaskSimpleSetCharIgnoreWeaponRangeFlag(char);
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
    CTask* Vfunc1();
    bool Vfunc7(void*);
    char field_8; // +0x8
};

class CTaskSimpleSetKindaStayInSamePlace : public CTaskSimple { // vtable 0x8b8c44
public:
    ~CTaskSimpleSetKindaStayInSamePlace() {}
    CTaskSimpleSetKindaStayInSamePlace(char);
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
    bool Vfunc7(void*);
    char field_8; // +0x8
};

class CTaskSimpleSetPedAsAutoDriver : public CTaskSimple { // vtable 0x8ba0ac
public:
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
};

class CTaskSimpleSetStayInSamePlace : public CTaskSimple { // vtable 0x8b8c1c
public:
    ~CTaskSimpleSetStayInSamePlace() {}
    CTaskSimpleSetStayInSamePlace(char);
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
    bool Vfunc7(void*);
    char field_8; // +0x8
};

class CTaskSimpleShakeFist : public CTaskSimple { // vtable 0x8bbd98
public:
    ~CTaskSimpleShakeFist();
    CTaskSimpleShakeFist();
    int Vfunc4();
    CTask* Vfunc1();
    bool Vfunc6(void*, int, void*);
    bool Vfunc7(void*);
    char field_8; // +0x8
    char pad_9[0x3];
    int field_c; // +0xc
};

class CTaskSimpleSitDown : public CTaskSimple { // vtable 0x8b8dfc
public:
    ~CTaskSimpleSitDown();
    CTaskSimpleSitDown(char);
    int Vfunc4();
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
    int Vfunc4();
};

class CTaskSimpleSlideToCoord : public CTaskSimpleRunNamedAnim { // vtable 0x8bb1b4
public:
    int Vfunc4();
};

class CTaskSimpleStandStill : public CTaskSimple { // vtable 0x8b8bf4
public:
    int Vfunc4();
};

class CTaskSimpleStandUp : public CTaskSimple { // vtable 0x8b8e4c
public:
    ~CTaskSimpleStandUp();
    CTaskSimpleStandUp(char);
    int Vfunc4();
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
    ~CTaskSimpleStealthKill();
    int Vfunc4();
    char pad_8[0x4];
    CReferenced* field_c; // +0xc
    char pad_10[0x8];
    CUnk_4d8050* field_18; // +0x18
};

class CTaskSimpleSwim : public CTaskSimple { // vtable 0x8bbbe4
public:
    CTaskSimpleSwim(int*, int); // 0x6b5690
    int Vfunc4();
    CTask* Vfunc1();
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
    int Vfunc4();
    CTask* Vfunc1();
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
    ~CTaskSimpleThrowProjectile();
    int Vfunc4();
    char pad_8[0x4];
    CUnk_4d8050* field_c; // +0xc
    CReferenced* field_10; // +0x10
};

class CTaskSimpleTired : public CTaskSimple { // vtable 0x8b8dd4
public:
    int Vfunc4();
};

class CTaskSimpleTogglePedThreatScanner : public CTaskSimple { // vtable 0x8a3be8
public:
    ~CTaskSimpleTogglePedThreatScanner() {}
    CTaskSimpleTogglePedThreatScanner(char, char, char);
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
    CTask* Vfunc1();
    bool Vfunc7(void*);
    char field_8; // +0x8
    char field_9; // +0x9
    char field_a; // +0xa
};

class CTaskSimpleTriggerLookAt : public CTaskSimple { // vtable 0x8b935c
public:
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
};

class CTaskSimpleTurn180 : public CTaskSimple { // vtable 0x8b8f4c
public:
    ~CTaskSimpleTurn180();
    CTaskSimpleTurn180();
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
    bool Vfunc7(void*);
    char field_8; // +0x8
    char pad_9[0x3];
    int field_c; // +0xc
};

class CTaskSimpleUseGun : public CTaskSimple { // vtable 0x8b853c
public:
    ~CTaskSimpleUseGun();
    int Vfunc4();
    char pad_8[0x14];
    CReferenced* field_1c; // +0x1c
    char pad_20[0xc];
    CUnk_4d8050* field_2c; // +0x2c
};

class CTaskSimpleWaitForBus : public CTaskSimple { // vtable 0x8b910c
public:
    ~CTaskSimpleWaitForBus() {}
    CTaskSimpleWaitForBus();
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
    bool Vfunc7(void*);
    int field_8; // +0x8
};

class CTaskSimpleWaitForPizza : public CTaskSimple { // vtable 0x8b913c
public:
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
};

class CTaskSimpleWaitUntilAreaCodesMatch : public CTaskSimpleStandStill { // vtable 0x8b94f4
public:
    int Vfunc4();
    bool Vfunc6(void*, int, void*);
};

class CTaskSimpleWaitUntilPedIsInCar : public CTaskSimple { // vtable 0x8ba184
public:
    ~CTaskSimpleWaitUntilPedIsInCar();
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
    CReferenced* field_8; // +0x8
};

class CTaskSimpleWaitUntilPedIsOutCar : public CTaskSimple { // vtable 0x8ba15c
public:
    ~CTaskSimpleWaitUntilPedIsOutCar();
    int Vfunc4();
    bool Vfunc6(void* a, int b, void* c);
    CReferenced* field_8; // +0x8
};
