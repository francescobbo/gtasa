// 0x652310-0x652896: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Common.h"
#include <string.h>
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "PlayerPed.h"
#include "PlayerInfo.h"
#include "AEAudioPlatform.h"
#include "GameFlags.h"


// This unit inlines the ctor (0x652200 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimpleDrownInCar::CTaskSimpleDrownInCar() {}

// This unit inlines the ctor (0x651f00 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexDieInCar::CTaskComplexDieInCar(int weapon) : m_nWeaponType(weapon) {}

// 0x652310
CTaskComplexDie::CTaskComplexDie(int a0, int a1, int a2, float a3, float a4, unsigned char a5, unsigned char a6, int a7, unsigned char a8) {
    m_fBlendDelta = a3;
    m_fAnimSpeed = a4;
    m_nWeaponType = a0;
    m_nAnimGroup = a1;
    m_nAnimID = a2;
    m_nFlags = ((a8 & 1) + (a8 & 1) | a6 & 1) + ((a8 & 1) + (a8 & 1) | a6 & 1) | a5 & 1 | m_nFlags & -8;
    m_nFallToDeathDir = a7;
}

// 0x652380
int CTaskComplexDie::GetTaskType() { return 217; }

// 0x652890
CTask* CTaskComplexDie::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x6523a0
bool CTaskComplexDie::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (b != 1 && b != 2) return false;
    return m_pSubTask->MakeAbortable(a, b, c);
}

// 0x6524e0
CTask* CTaskComplexDie::CreateNextSubTask(CPed* p) {
    int t = m_pSubTask->GetTaskType();
    if (t <= 0xd8) {
        if (t < 0xd7 && (unsigned int)(t - 0xd4) > 1) return 0;
        p->m_nThirdPedFlags |= 0x100;
        return 0;
    }
    if (t != 0x2c0) return 0;
    if ((p->m_nPedFlags & 0x100) == 0) return CreateFirstSubTask(p);
    p = (CPed*)(new CTaskSimpleDrownInCar());
    return (CTask*)p;
}

// 0x6523d0
void CTaskComplexDie::SayDeathSample(CPed* param_2) {
    bool bVar1;
    CPlayerPed* pvVar2;

    switch (m_nWeaponType) {
        case 0x35:
            param_2->Say((short)0x155, 0, (float)1.0, '\0', '\0', '\0');
            return;
        case 0x31:
        case 0x32:
            param_2->Say((short)0x156, 0, (float)1.0, '\0', '\0', '\0');
            return;
        case 0x33:
            goto switchD_006523e2_caseD_33;
        default:
            param_2->Say((short)0x157, 0, (float)1.0, '\0', '\0', '\0');
            return;
        case 0x36:
            bVar1 = param_2->IsPlayer();
            if (bVar1) {
                pvVar2 = FindPlayerPed(-1);
                if (pvVar2->GetPlayerInfoForThisPlayerPed()->field_146 != '\0') {
                    return;
                }
            }
            param_2->Say((short)0x156, 0, (float)1.0, '\0', '\0', '\0');
            bVar1 = BloodOn();
            if (bVar1) {
                param_2->m_audio.AddAudioEvent(0x77, (float)0.0, (float)1.0, (CEntity*)param_2, 0, 0, 0);
            }
        switchD_006523e2_caseD_33:
            return;
    }
}

// 0x6525d0
CTask* CTaskComplexDie::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    // draft: the original runs an SEH frame around this (not modelled here)
    SayDeathSample(p);
    if (m_nWeaponType == 0x35 && (ped->m_nPedFlags & 0x100) && !(ped->m_nFourthPedFlags & 0x80)) {
        CVehicle* veh = ped->m_pVehicle;
        if (!veh || (veh->m_nVehicleSubType != 4 && veh->m_nVehicleSubType != 3)) {
            return new CTaskComplexLeaveCar(veh, 0, 0, 0, 1);
        }
    }
    ped->SetPedState(0x36);
    ped->m_intelligence->ClearTasks(false, true);
    if (ped->m_nPedFlags & 0x100) {
        // draft: the original inlines the ctor body (vtable 0x8b8ce4); 0x651f00 is the real ctor
        return new CTaskComplexDieInCar(m_nWeaponType);
    }
    if (m_nWeaponType == 0x35) {
        return new CTaskSimpleDrown();
    }
    if (!(m_nFlags & 2)) {
        return new CTaskSimpleDie(m_nAnimGroup, m_nAnimID, m_fBlendDelta, m_fAnimSpeed);
    }
    CVector v(0.0f, 0.0f, 0.0f);
    CMatrixLink* src = ped->m_matrix;
    switch (m_nFallToDeathDir) {
        case 0:
            v = src->up;
            break;
        case 1:
            v = -src->right;
            break;
        case 2:
            v = -src->up;
            break;
        case 3:
            v = src->right;
            break;
    }
    int direction[3]; // The constructor copies the three components as words.
    memcpy(direction, &v, sizeof(direction));
    return new CTaskComplexFallToDeath((unsigned char)m_nFallToDeathDir, direction, (unsigned char)(((unsigned)m_nFlags >> 2) & 1), 0);
}

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x65a590 target: ??_GCTaskComplexDie@@UAEPAXI@Z
