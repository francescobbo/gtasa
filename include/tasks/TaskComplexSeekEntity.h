#pragma once
#include <stddef.h>
// CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard> (RTTI, vtable 0x8a3788, 0x4c bytes).
// A real template like the original: the ctor and dtor bodies are here because the original
// inlines them into 0x615730; the other members are defined (and explicitly instantiated) in the
// units that hold them: Scripts/ScriptBrainsAndTaskHelpers.cpp (ctor 0x46fc70, 0x470000-0x4700d0, 0x472170)
// and Tasks/TaskTypes/TaskComplexSeekEntityStandard.cpp (0x4747b0-0x474f90).
// XYOffset 0x8bad2c, FixedPos 0x8bb224 and RadiusAngleOffset 0x8a3c4c share
// ControlSubTask with Standard in TaskComplexSeekEntityControl.h.
#include "Task.h"
#include "Ped.h"
#include "EntitySeekPosCalculator.h"
#include "tasks/TaskSimpleClasses.h" // CTaskSimpleCarDriveTimed
#include "tasks/TaskComplexClasses.h" // CTaskComplexLeaveCar
#include "tasks/TaskTimer.h"

// the go-to's position: the entity's own position (0x470330)
class CEntitySeekPosCalculatorStandard : public CEntitySeekPosCalculator { // vtable 0x8a3750
public:
    void Compute(CPed* ped, CEntity* e, CVector* out); // 0x470330
};

typedef CTaskTimer CSeekEntityTimer;

// the members are explicitly instantiated per unit: the other unit's members are declared only
#pragma warning(disable : 4661)
template <class T>
class CTaskComplexSeekEntity : public CTaskComplex {
public:
    CTaskComplexSeekEntity(CEntity* e, int time, int retargetTime, float radius, float radius2, float field_24,
                           bool b0, bool b1); // 0x46fc70
    ~CTaskComplexSeekEntity();
    CTask* Clone();
    int GetTaskType();
    bool MakeAbortable(CPed* ped, int b, CEvent* c);
    CTask* CreateNextSubTask(CPed* ped);
    CTask* CreateFirstSubTask(CPed* ped);
    CTask* ControlSubTask(CPed* ped);
    CTask* CreateSubTask(int type, CPed* ped);
    // Names of these three (m_bTrackingEntity = b, m_iMoveState, m_fGoToPointDistance).
    void SetTrackingEntity(char v);       // 0x696680 bit3 (FixedPos instance, Tasks/TaskTypes/TaskComplexWander.cpp; XYOffset copy 0x68a680; Standard 0x470160; RadiusAngleOffset 0x499350)
    void SetMoveState(int v);             // 0x6966a0 (FixedPos instance; XYOffset copy 0x68a6a0; Standard 0x470180)
    void SetGoToPointDistance(float v);   // 0x6966b0 radius3 (FixedPos instance; XYOffset copy 0x68a6b0; Standard 0x470190)
    void SetMaximumMoveState(int v);        // 0x499120 (RadiusAngleOffset instance: stores moveState like SetMoveState 0x499370; owner of the twin not known)
    CEntitySeekPosCalculatorRadiusAngleOffset* SetEntitySeekPosCalculator(CEntitySeekPosCalculatorRadiusAngleOffset* p); // 0x49be00 (RadiusAngleOffset instance: copies radius and angle into calc)
    void SetEntitySeekPosCalculator(CEntitySeekPosCalculatorXYOffset* p); // 0x68e380 (XYOffset)
    void Func_4c5720(float r);      // 0x4c5720 (Standard only, defined in Events/CEventHandler.cpp: the same body as 0x6c3d10, a second copy)
    CEntity* Func_4c5710();         // 0x4c5710 (Standard only: returns entity)
    float Func_4c5760();            // 0x4c5760 (Standard only: returns radius2)
    void SetTargetRadius(float r);      // 0x6c3d10 (Standard only, defined in Tasks/TaskTypes/TaskComplexFollowLeaderInFormation.cpp: retarget on a new radius)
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
        entity->RegisterReference((&entity));
}

template <class T>
CTaskComplexSeekEntity<T>::~CTaskComplexSeekEntity() {
    if (entity)
        entity->CleanUpOldReference((&entity));
}

// the subtask of a type: stand still (0xcb), tired (0xdb), a look-at-and-stand sequence (0xf4),
// leave car (0x2c0), drive a while (0x2cf), go to the entity (0x387 / 0x38a), look at it (0x398)
template <class T>
CTask* CTaskComplexSeekEntity<T>::CreateSubTask(int type, CPed* ped) {
    CTask* t = 0;
    switch (type) {
        case 0x2c0:
            t = (CTask*)new CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, true, false);
            break;
        case 0x38a:
            t = (CTask*)new CTaskComplexFollowNodeRoute(moveState, &GetSeekPos(ped), radius, radius2, field_24, false, -1, true);
            break;
        case 0x387: {
            CTaskComplexGoToPointAndStandStill* g = new CTaskComplexGoToPointAndStandStill(moveState, &GetSeekPos(ped), radius, radius2, false, false);
            g->m_bTrackingEntity = bit3;
            t = (CTask*)g;
            break;
        }
        case 0x398:
            t = (CTask*)new CTaskComplexTurnToFaceEntityOrCoord(entity, 0.5f, 0.2f);
            break;
        case 0xcb:
            t = (CTask*)new CTaskSimpleStandStill(2000, false, false, 8.0f);
            break;
        case 0xf4: {
            CTaskComplexSequence* seq = new CTaskComplexSequence();
            t = (CTask*)seq;
            if (bit1)
                seq->AddTask((CTask*)new CTaskComplexTurnToFaceEntityOrCoord(entity, 0.5f, 0.2f));
            seq->AddTask((CTask*)new CTaskSimpleStandStill(100, false, false, 8.0f));
            break;
        }
        case 0xdb:
            t = (CTask*)new CTaskSimpleTired(1000);
            break;
        case 0x2cf:
            t = new CTaskSimpleCarDriveTimed(ped->m_pVehicle, 2000);
            break;
        case 0x516:
            t = 0;
            break;
    }
    return t;
}

// This calculator's instance has its own ctor (0x499130, TaskComplexSeekEntityRadiusAngleOffset.cpp): it zeroes the radius and angle.
template <>
CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>::CTaskComplexSeekEntity(
    CEntity* e, int time, int retargetTime, float radius, float radius2, float field_24, bool b0, bool b1);

typedef CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard> CTaskComplexSeekEntityStandard;
typedef char CTaskComplexSeekEntityStandard_size_check[sizeof(CTaskComplexSeekEntityStandard) == 0x4c || sizeof(void*) != 4 ? 1 : -1];
