#pragma once
#include <stddef.h>
// CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard> (RTTI, vtable 0x8a3788, 0x4c bytes).
// A real template like the original: the ctor and dtor bodies are here because the original
// inlines them into 0x615730; the other members are defined (and explicitly instantiated) in the
// units that hold them: src/Tasks/TaskTypes/unit_46f3a0.cpp (ctor 0x46fc70, 0x470000-0x4700d0, 0x472170)
// and src/Tasks/TaskTypes/unit_4747b0.cpp (0x4747b0-0x474f90).
// The other instances (XYOffset 0x8bad2c, FixedPos 0x8bb224, RadiusAngleOffset 0x8a3c4c) are not
// on this template yet (CTaskComplexSeekEntityXY_68a in src/Tasks/TaskTypes/unit_688710.cpp is a view).
#include "Task.h"
#include "Ped.h"
#include "EntitySeekPosCalculator.h"
#include "tasks/TaskSimpleClasses.h" // CTaskSimpleCarDriveTimed

// the go-to's position: the entity's own position (0x470330)
class CEntitySeekPosCalculatorStandard : public CEntitySeekPosCalculator { // vtable 0x8a3750
public:
    void Compute(CPed* ped, CEntity* e, CVector* out); // 0x470330
};

// start / length / set / reset, as the ctor and the timer checks (0x474f90) use them
struct CSeekEntityTimer {
    CSeekEntityTimer() : start(0), length(0), set(false), reset(false) {}
    unsigned start;  // +0x0
    unsigned length; // +0x4
    bool set;        // +0x8
    bool reset;      // +0x9 restart from now on the next check
};

// the members are explicitly instantiated per unit: the other unit's members are declared only
#pragma warning(disable : 4661)
template <class T>
class CTaskComplexSeekEntity : public CTaskComplex {
public:
    CTaskComplexSeekEntity(CEntity* e, int time, int retargetTime, float radius, float radius2, float field_24,
                           bool b0, bool b1);
    void Ctor_46fc70(CEntity* e, int time, int retargetTime, float radius, float radius2, float field_24, bool b0, bool b1); // 0x46fc70, the constructor called as a member on raw memory
    ~CTaskComplexSeekEntity();
    CTask* Clone();
    int GetTaskType();
    bool MakeAbortable(void* ped, int b, void* c);
    void* CreateNextSubTask(void* ped);
    void* CreateFirstSubTask(void* ped);
    void* ControlSubTask(void* ped);
    CTask* CreateSubTask(int type, CPed* ped);
    void SetBit3(char v);           // 0x696680 (FixedPos instance, src/Tasks/TaskTypes/unit_6939c0.cpp; XYOffset copy 0x68a680)
    void SetMoveState(int v);       // 0x6966a0 (FixedPos instance; XYOffset copy 0x68a6a0)
    void SetRadius3(float v);       // 0x6966b0 (FixedPos instance; XYOffset copy 0x68a6b0)
    void Func_499120(int v);        // 0x499120 (RadiusAngleOffset instance: stores moveState like SetMoveState 0x499370; owner of the twin not known)
    CEntitySeekPosCalculatorRadiusAngleOffset* Func_49be00(CEntitySeekPosCalculatorRadiusAngleOffset* p); // 0x49be00 (RadiusAngleOffset instance: copies radius and angle into calc)
    void Func_4c5720(float r);      // 0x4c5720 (Standard only, defined in src/unit_4c12b0.cpp: the same body as 0x6c3d10, a second copy)
    void Func_6c3d10(float r);      // 0x6c3d10 (Standard only, defined in src/Tasks/TaskTypes/unit_6c30d0.cpp: retarget on a new radius)
    CVector GetSeekPos(CPed* ped) { // 0x4701a0
        CVector p;
        calc.Compute(ped, entity, &p);
        return p;
    }

    CEntity* entity;                // +0xc (referenced)
    int time;                       // +0x10 -1: no limit
    int retargetTime;               // +0x14
    float radius;                   // +0x18
    float radius2;                  // +0x1c
    float radius3;                  // +0x20 (0 in the ctor): within it a go-to-point-and-stand-still, beyond any means
    float field_24;                 // +0x24
    CSeekEntityTimer retargetTimer; // +0x28
    CSeekEntityTimer limitTimer;    // +0x34
    T calc;                         // +0x40
    int moveState;                  // +0x44 6 in the ctor
    unsigned char bit0 : 1;         // +0x48 after the time limit: a pause
    unsigned char bit1 : 1;         // look at the entity when near
    unsigned char bit2 : 1;         // near (set by the subtask choice)
    unsigned char bit3 : 1;         // copied into the go-to-point-and-stand-still subtask (+0x24 bit 3)
};

template <class T>
CTaskComplexSeekEntity<T>::CTaskComplexSeekEntity(CEntity* e, int t, int rt, float r, float r2, float c, bool b0,
                                                  bool b1)
    : entity(e), time(t), retargetTime(rt), radius(r), radius2(r2), radius3(0.0f), field_24(c) {
    bit2 = 0;
    bit3 = 0;
    bit1 = b1;
    bit0 = b0;
    moveState = 6;
    if (entity)
        entity->RegisterReference((void**)&entity);
}

template <class T>
CTaskComplexSeekEntity<T>::~CTaskComplexSeekEntity() {
    if (entity)
        entity->CleanUpOldReference((void**)&entity);
}

// the subtasks CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard> creates (local views:
// their ctors with the argument types these calls use, CTask's operator new)
struct CSeekSubTask_472 {
    static void* operator new(size_t size); // 0x639c00
    static void operator delete(void* p);   // 0x639c10
};
struct CStandStill_472 : CSeekSubTask_472 {                         // CTaskSimpleStandStill (0x20)
    CStandStill_472(int time, bool looped, bool idle, float blend); // 0x651550
    char pad[0x20];
};
struct CTired_472 : CSeekSubTask_472 {
    CTired_472(int time); // 0x652fb0 CTaskSimpleTired (0x1c)
    char pad[0x1c];
};
struct CSequence_472 : CSeekSubTask_472 { // CTaskComplexSequence (0x40)
    CSequence_472();                      // 0x654f40
    void AddTask(CTask* t);               // 0x6550a0
    char pad[0x40];
};
struct CTurnToFace_472 : CSeekSubTask_472 {        // CTaskComplexTurnToFaceEntityOrCoord (0x28)
    CTurnToFace_472(CEntity* e, float a, float b); // 0x695120
    char pad[0x28];
};
struct CLeaveCar_472 : CSeekSubTask_472 {                 // CTaskComplexLeaveCar (0x34)
    CLeaveCar_472(int veh, int a, int b, bool c, bool d); // 0x65f0d0
    char pad[0x34];
};
struct CGoToStandStill_472 : CSeekSubTask_472 {                                              // CTaskComplexGoToPointAndStandStill (0x28)
    CGoToStandStill_472(int moveState, const CVector& p, float r, float r2, bool a, bool b); // 0x691820
    char pad_0[0x24];
    unsigned char b0 : 1, b1 : 1, b2 : 1, b3 : 1; // +0x24
    char pad_25[3];
};
struct CFollowNodeRoute_472 : CSeekSubTask_472 {                                                                  // CTaskComplexFollowNodeRoute (0x60)
    CFollowNodeRoute_472(int moveState, const CVector& p, float r, float r2, float r3, bool a, int time, bool b); // 0x698990
    char pad[0x60];
};

// the subtask of a type: stand still (0xcb), tired (0xdb), a look-at-and-stand sequence (0xf4),
// leave car (0x2c0), drive a while (0x2cf), go to the entity (0x387 / 0x38a), look at it (0x398)
template <class T>
CTask* CTaskComplexSeekEntity<T>::CreateSubTask(int type, CPed* ped) {
    CTask* t = 0;
    switch (type) {
        case 0x2c0:
            t = (CTask*)new CLeaveCar_472(((intptr_t)ped->field_58c), 0, 0, true, false);
            break;
        case 0x38a:
            t = (CTask*)new CFollowNodeRoute_472(moveState, GetSeekPos(ped), radius, radius2, field_24, false, -1, true);
            break;
        case 0x387: {
            CGoToStandStill_472* g = new CGoToStandStill_472(moveState, GetSeekPos(ped), radius, radius2, false, false);
            g->b3 = bit3;
            t = (CTask*)g;
            break;
        }
        case 0x398:
            t = (CTask*)new CTurnToFace_472(entity, 0.5f, 0.2f);
            break;
        case 0xcb:
            t = (CTask*)new CStandStill_472(2000, false, false, 8.0f);
            break;
        case 0xf4: {
            CSequence_472* seq = new CSequence_472();
            t = (CTask*)seq;
            if (bit1)
                seq->AddTask((CTask*)new CTurnToFace_472(entity, 0.5f, 0.2f));
            seq->AddTask((CTask*)new CStandStill_472(100, false, false, 8.0f));
            break;
        }
        case 0xdb:
            t = (CTask*)new CTired_472(1000);
            break;
        case 0x2cf:
            t = new CTaskSimpleCarDriveTimed((CReferenced*)ped->field_58c, 2000);
            break;
        case 0x516:
            t = 0;
            break;
    }
    return t;
}

typedef CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard> CTaskComplexSeekEntityStandard;
typedef char CTaskComplexSeekEntityStandard_size_check[sizeof(CTaskComplexSeekEntityStandard) == 0x4c || sizeof(void*) != 4 ? 1 : -1];
