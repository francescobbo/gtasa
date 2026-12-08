#pragma once
// CTaskComplexSeekEntityAnyMeans<CEntitySeekPosCalculatorXYOffset> (RTTI, vtable 0x8bc03c, 0x34 bytes):
// drives to the entity's offset position (members in Tasks/TaskTypes/TaskComplexFollowLeaderInFormation.cpp).
#include "Task.h"
#include "EntitySeekPosCalculator.h"
#include "tasks/TaskComplexSeekEntity.h" // CSeekEntityTimer

#pragma warning(disable : 4661)
template <class T>
class CTaskComplexSeekEntityAnyMeans : public CTaskComplex {
public:
    CTaskComplexSeekEntityAnyMeans(CEntity* e, int retargetTime, float radius); // 0x6c3d50
    ~CTaskComplexSeekEntityAnyMeans();                                          // 0x6c3df0
    CTask* Clone();                                                             // 0x6c4990
    int GetTaskType();                                                          // 0x6c3de0
    CTask* CreateNextSubTask(CPed* ped);                                         // 0x6c3e50
    CTask* CreateFirstSubTask(CPed* ped);                                        // 0x6c4a50
    CTask* ControlSubTask(CPed* ped);                                            // 0x6c4b00
    void GetSeekPos(CPed* ped, CVector* out);                                   // 0x6c3ee0

    CEntity* entity;        // +0xc (referenced)
    int retargetTime;       // +0x10
    float radius;           // +0x14
    CSeekEntityTimer timer; // +0x18
    T calc;                 // +0x24
};
typedef char CTaskComplexSeekEntityAnyMeans_size_check[sizeof(CTaskComplexSeekEntityAnyMeans<CEntitySeekPosCalculatorXYOffset>) == 0x34 || sizeof(void*) != 4 ? 1 : -1];
