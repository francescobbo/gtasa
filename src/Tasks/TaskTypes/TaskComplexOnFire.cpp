// 0x6557b6-0x6559b0: trivial virtual overrides.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include <new>
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "Ped.h"
#include "DamageCalc.h"
#include "Fire.h"
#include "Common.h"



// 0x6557c0
CTaskComplexOnFire::CTaskComplexOnFire() {}

// 0x6557e0
int CTaskComplexOnFire::GetTaskType() { return 250; }

// 0x655800
// out: the damage calculator's response (the asm passes it on as an int*)
void CTaskComplexOnFire::ComputeFireDamage(CPed* ped, float* out) {
    if (ped->m_physicalFlags & 0x80000) return;
    CEntity* by = nullptr;
    if (ped->m_pFire) by = ped->m_pFire->m_EntityStartedFire;
    float dmg = ped->m_fireDmgMult * 500.0 * gTimeStep / 1000.0;
    CDamageCalc calc(by, dmg, 0x25, 3, false);
    calc.ComputeDamageResponse(ped, (CDamageResponse*)out, false);
}

// This unit inlines the CTaskComplexDie ctor (0x6558a0) where others call 0x652310: it saw an inline definition.
inline CTaskComplexDie::CTaskComplexDie(int a0, int a1, int a2, float a3, float a4, unsigned char a5, unsigned char a6, int a7, unsigned char a8) {
    m_fBlendDelta = a3;
    m_fAnimSpeed = a4;
    m_nWeaponType = a0;
    m_nAnimGroup = a1;
    m_nAnimID = a2;
    m_nFlags = ((a8 & 1) + (a8 & 1) | a6 & 1) + ((a8 & 1) + (a8 & 1) | a6 & 1) | a5 & 1 | m_nFlags & -8;
    m_nFallToDeathDir = a7;
}

// 0x6558a0
// the subtask of a type (a CreateSubTask with a preset result: the case order is the order of the EH states)
void* CTaskComplexOnFire::CreateSubTask(int type) {
    CTask* result = 0;
    switch (type) {
        case 0x38f:
            result = new CTaskComplexSmartFleeEntity((CEntity*)FindPlayerPed(-1), false, 1000.0f, 100000, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
            break;
        case 0xd9:
            result = new CTaskComplexDie(0, 0, 0xf, 4.0f, 0.0f, 0, 0, 0, 0);
            break;
        case 0x516:
            result = 0;
            break;
    }
    return result;
}

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x65c2f0 target: ??_GCTaskComplexOnFire@@UAEPAXI@Z
