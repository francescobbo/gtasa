// Boundary: unproven: objmap low at 0x6b8770-0x6bed10. The police and criminal task classes (CTaskSimpleArrestPed,
// CTaskComplexArrestPed, PolicePursuit, KillCriminal, CopInCar; RTTI names) at 0x6b8810-0x6bc1c0, with CPed accessors
// (0x6b8790, 0x6b87c0) that sit just below them. Named by theme; the cop-in-car and CTaskDataSetters code at
// the run from 6bd391 to 6bed10 is in TaskComplexCopInCar.cpp.
#include "CarEnterExit.h"
#include <new>
#include <stdlib.h>
#include <float.h>
#include "Common.h"
#include "LoadMonitor.h"
// 0x6b8810-0x6bd391: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "PlayerInfo.h"
#include "Task.h"
#include "AnimManager.h"
#include "Ped.h"
#include "CopPed.h"
#include "PlayerPed.h"
#include "Vehicle.h"
#include "HandlingData.h"
#include "Event.h"
#include "events/EventClasses.h"
#include "Entity.h"
#include "Wanted.h"
#include "TaskManager.h"
#include "PedIntelligence.h"
#include "AnimBlendAssoc.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "Timer.h"
#include "InterestingEvents.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "tasks/TaskComplexSeekEntity.h"
#include "AEAudioPlatform.h"

void DefaultAnimCB(CAnimBlendAssociation*, void*); // 0x4db9e0, an empty function used as a callback
// the player's wanted record (0x560f00 returns it here, see the call to 0x57be20 on it)
// Drafts for 0x6b8cf0, 0x6b8e00, 0x6b9200. Callees that take their object in ecx are wrapped
// in one struct per object type, as the rest of this file does.
CWeaponInfo* GetWeaponInfo(int type, char skill);  // 0x7771e0
// off the player's pursuit (when the player is there), the target's reference dropped
// Drafts for 0x6b9570, 0x6b96c0 (CTaskComplexKillCriminal members) and 0x6b99d0.
// Partial reconstruction. The float expressions are plain C, the x87 evaluation order is not reproduced.
int RandomRange(int a, int b); // 0x407320 (cdecl)
unsigned char FindPoliceCarMissionForWantedLevel();                // 0x41d880
int FindPoliceCarSpeedForWantedLevel(CVehicle* v);               // 0x41d940
void JoinCarWithRoadSystem(CVehicle*); // 0x4314d0
unsigned char NoPolice();              // 0x760870
float GetRadianAngleBetweenPoints(float x1, float y1, float x2, float y2); // 0x54cae0
void __stdcall ClearPursuit(CPed* cop); // 0x6b8f40 (PursuitCopRemoval.cpp)
extern float gTimeStep;                                                // frame time at 0x00c0fd50

// 0x6b8790
void CCopPed::SetIAmDriver(char a0) { m_isTheDriver = a0; }

// 0x6b87a0
char CCopPed::GetDriverRole() { return m_isTheDriver; }

// 0x6b87b0
CCopPed* CCopPed::GetPartner() { return m_pCopPartner; }

// 0x6b87c0
CPed* CCopPed::GetCriminalToKill(int a0) { return m_apCriminals[a0]; }

// 0x6b8810
CTaskSimpleArrestPed::CTaskSimpleArrestPed(CPed* ped) {
    m_Ped = ped;
    m_bFinished = 0;
    m_Assoc = 0;
    if (ped)
        ((CEntity*)ped)->RegisterReference((CEntity**)&m_Ped);
}

// 0x6b8870
int CTaskSimpleArrestPed::GetTaskType() { return 1100; }

// 0x6b8880
CTaskSimpleArrestPed::~CTaskSimpleArrestPed() {
    if (m_Assoc)
        m_Assoc->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
    if (m_Ped)
        ((CEntity*)m_Ped)->CleanUpOldReference((CEntity**)&m_Ped);
    if (m_Assoc && m_Ped && !m_Ped->IsPlayer() && (m_Ped->m_nPedFlags & 0x100) && m_Ped->m_pedState == 0x3f)
        m_Ped->SetPedState(0x32);
}

// 0x6b8930
bool CTaskSimpleArrestPed::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (b == 2) {
        if (m_Assoc) {
            m_Assoc->blendDelta = -1000.0f;
            m_Assoc->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
            m_Assoc = 0;
        }
        return true;
    }
    if (c) {
        CEvent* e = c;
        if (e->GetEventType() == 9) {
            if (((CEventDamage*)e)->response.field_8 && ((CEventDamage*)e)->m_bAddToEventGroup) {
                if (m_Ped->m_nPedFlags & 0x100)
                    m_Ped->SetPedState(0x32);
                else
                    m_Ped->SetPedState(0);
                m_Ped->m_nThirdPedFlags &= ~0x40;
            }
            return true;
        }
    }
    return false;
}

// 0x6b89c0
void CTaskSimpleArrestPed::FinishAnimArrestPedCB(CAnimBlendAssociation* a0, void* d) {
    CTaskSimpleArrestPed* p1 = (CTaskSimpleArrestPed*)d;
    p1->m_bFinished = 1;
    p1->m_Assoc = 0;
}

// 0x6b8bb0
CTaskComplexArrestPed::CTaskComplexArrestPed(CPed* ped) {
    m_PedToArrest = ped;
    field_20 = 0;
    if (ped)
        ped->RegisterReference((CEntity**)&m_PedToArrest);
}

// 0x6b8c10
int CTaskComplexArrestPed::GetTaskType() { return 1101; }

// 0x6b8c20
CTaskComplexArrestPed::~CTaskComplexArrestPed() {
    if (m_PedToArrest) {
        m_PedToArrest->CleanUpOldReference((CEntity**)&m_PedToArrest);
        return;
    }
}

// 0x6b8c80
bool CTaskComplexArrestPed::MakeAbortable(CPed* a, int b, CEvent* c) { return m_pSubTask->MakeAbortable(a, b, c); }

// 0x6b8c90
CTaskComplexPolicePursuit::CTaskComplexPolicePursuit() {
    field_c = field_c & 252 | 4;
    m_Pursuer = 0;
    ped_to_arrest = 0;
}

// 0x6b8cc0
int CTaskComplexPolicePursuit::GetTaskType() { return 1103; }

// 0x6b8cd0
bool CTaskComplexPolicePursuit::MakeAbortable(CPed* a, int b, CEvent* c) { return m_pSubTask->MakeAbortable(a, b, c); }

// 0x6b8ce0
CTask* CTaskComplexPolicePursuit::CreateNextSubTask(CPed* p) { return 0; }

// 0x6b90d0
int CTaskComplexKillCriminal::GetTaskType() { return 1105; }

// 0x6b9890
int CTaskComplexCopInCar::GetTaskType() { return 1106; }

// 0x6b98a0
CTaskComplexCopInCar::~CTaskComplexCopInCar() {
    if (field_c) {
        ((CEntity*)field_c)->CleanUpOldReference((CEntity**)&field_c);
    }
    if (m_Cop) {
        ((CEntity*)m_Cop)->CleanUpOldReference((CEntity**)&m_Cop);
    }
    if (m_Suspect) {
        ((CEntity*)m_Suspect)->CleanUpOldReference((CEntity**)&m_Suspect);
        return;
    }
}

// 0x6b9d60
CTask* CTaskSimpleArrestPed::Clone() { return new CTaskSimpleArrestPed(m_Ped); }

// 0x6b9df0
CTask* CTaskComplexArrestPed::Clone() { return new CTaskComplexArrestPed(m_PedToArrest); }

// 0x6b9e80
CTask* CTaskComplexPolicePursuit::Clone() { return new CTaskComplexPolicePursuit(); }

// 0x6b9f00
CTask* CTaskComplexKillCriminal::Clone() { return new CTaskComplexKillCriminal(m_Criminal, 0); }

// 0x6b9f70
CTask* CTaskComplexCopInCar::Clone() { return new CTaskComplexCopInCar(field_c, m_Cop, m_Suspect, m_IsDriver); }

// the ped's current subtask slot: [ped + 0x5a0 + index * 0x1c], index = signed byte at +0x718
// (m_weapons[index] is a CWeapon of 0x1c bytes; its first dword is the slot's type)
static inline int CurrentSlot_6b8810(CPed* ped) {
    int idx = (signed char)ped->m_currentWeaponSlot;
    return ped->m_weapons[idx].type;
}

// 0x6b8cf0
// __stdcall in the original (ret 4): the ped is its one argument, which the header's member form cannot express.
void CTaskComplexPolicePursuit::SetWeapon(CPed* ped) {
    int wantedLevel = FindPlayerWanted(-1)->m_WantedLevel;
    if (wantedLevel > 1 && CurrentSlot_6b8810(ped) == 0) {
        if (ped->DoWeHaveWeaponAvailable(0x19))
            ped->SetCurrentWeapon(0x19);
        else
            ped->SetCurrentWeapon(0x16);
    } else if (wantedLevel == 1) {
        if ((intptr_t)FindPlayerPed(-1)->m_standingOnEntity != 0)
            return;
        if (ped->m_pedState == 0x31)
            return;
        if (ped->DoWeHaveWeaponAvailable(3) &&
            GetWeaponInfo(CurrentSlot_6b8810((CPed*)FindPlayerPed(-1)), 1)->fireType != 1 &&
            GetWeaponInfo(CurrentSlot_6b8810((CPed*)FindPlayerPed(-1)), 1)->fireType != 2) {
            ped->SetCurrentWeapon(3);
            return;
        }
        if (ped->DoWeHaveWeaponAvailable(0x19))
            ped->SetCurrentWeapon(0x19);
        else
            ped->SetCurrentWeapon(0x16);
    } else {
        return;
    }
}

// 0x6b8e00
// Nearest player ped (the two player infos) that passes the checks, held in the slot at this+0x14.
bool CTaskComplexPolicePursuit::SetPursuit(CPlaceable* ped) {
    float fClosest2 = FLT_MAX;
    CPlayerPed* pClosestPlayer = 0;
    for (int i = 0; i < 2; i++) {
        CPlayerPed* cand = gPlayerInfos[i].m_ped;
        if (cand) {
            float* at = cand->m_matrix ? &cand->m_matrix->pos.x : &cand->m_placement.x;
            float* from = &ped->GetPosition()->x;
            CVector vDiff;
            vDiff.Difference(*(CVector*)at, *(CVector*)from);
            float fDist2 = vDiff.MagnitudeSqr();
            if (fDist2 < fClosest2 &&
                (!((int)cand->m_nPedFlags & 0x100) ||
                 fDist2 * cand->m_pVehicle->m_vecMoveSpeed.MagnitudeSqr() < 16.0)) {
                fClosest2 = fDist2;
                pClosestPlayer = cand;
            }
        }
    }
    if (ped_to_arrest) ((CEntity*)ped_to_arrest)->CleanUpOldReference((CEntity**)&ped_to_arrest);
    CWanted* wanted = FindPlayerWanted(-1);
    if (pClosestPlayer && wanted->SetPursuitCop(ped)) {
        ped_to_arrest = (CPed*)pClosestPlayer;
        ((CEntity*)pClosestPlayer)->RegisterReference((CEntity**)&ped_to_arrest);
        return true;
    }
    ped_to_arrest = 0;
    return false;
}

// 0x6b9200
// Subtask factory: returns the current subtask when it already has the type, else builds one.
// Partial reconstruction. The original's SEH frame (the local_8 unwind state set before each allocation)
// is not reproduced. Placed in CTaskComplexKillCriminal: +0xc is read as a ped (flags +0x46c, vehicle +0x58c), as m_Criminal is.
CTask* CTaskComplexKillCriminal::CreateSubTask(int taskType, CPed* ent, char force) {
    CTask* pSubTask = 0;
    if (!force && m_pSubTask && m_pSubTask->GetTaskType() == taskType)
        return m_pSubTask;
    switch (taskType) {
    case 0x2d4:
        if (ent->m_pVehicle != 0) {
            if ((m_Criminal->m_nPedFlags & 0x100) && m_Criminal->m_pVehicle) {
                if (ent->m_pVehicle->m_nVehicleType == 9)
                    pSubTask = new CTaskComplexCarDriveMission(ent->m_pVehicle, m_Criminal->m_pVehicle, 0x35, 2,
                                                               (float)m_Criminal->m_pVehicle->m_autoPilot.m_nCruiseSpeed + 10.0);
                else
                    pSubTask = new CTaskComplexCarDriveMission(ent->m_pVehicle, m_Criminal->m_pVehicle, 0x12, 2,
                                                               (float)m_Criminal->m_pVehicle->m_autoPilot.m_nCruiseSpeed + 10.0);
            } else
                pSubTask = new CTaskComplexCarDriveMission(ent->m_pVehicle, m_Criminal, 0x37, 2, 20.0f);
        }
        break;
    case 0x516:
        if (m_Criminal)
            m_Criminal->SetPedDefaultDecisionMaker();
        pSubTask = 0;
        break;
    case 1000:
        pSubTask = new CTaskComplexKillPedOnFoot(m_Criminal, -1, 0, 0, 0, 1);
        ent->SetCurrentWeapon(0x16);
        break;
    case 0x2bd:
        pSubTask = new CTaskComplexEnterCarAsDriver(ent->m_pVehicle);
        break;
    case 0x2bc:
        pSubTask = new CTaskComplexEnterCarAsPassenger(ent->m_pVehicle, 0, false);
        break;
    case 0x2c5:
        pSubTask = new CTaskSimpleCarDrive(ent->m_pVehicle, 0, 0);
        break;
    case 0x3fe:
        pSubTask = new CTaskSimpleGangDriveBy((CEntity*)m_Criminal, 0, 70.0f, 0x46, 8, 0);
        ent->SetCurrentWeapon(0x16);
        break;
    case 0x2c0:
        pSubTask = new CTaskComplexLeaveCar(ent->m_pVehicle, 0, 0, 1, 0);
        break;
    }
    return pSubTask;
}

// position of an entity: its matrix's position when it has one (+0x30), else its placement (+4)
static inline float* PosOf_6b8810(CPlaceable* e) {
    return e->m_matrix ? &e->m_matrix->pos.x : &e->m_placement.x;
}

// 0x6b9570
// Nearest of the 5 entries in the pool at *(this + 0x10) + 0x7ac to `ped`, measured from ped's position.
// `flag` == 0 also takes the current target (this+0xc) as the first candidate. Returns the chosen entry or 0.
CPed* CTaskComplexKillCriminal::FindNearestCriminal(CPed* ped, char flag) {
    CPed* pNextCrim = 0;
    CVector dir;
    float thisDist;
    float closestDist = 0.0f;
    int index;
    if (!flag && m_Criminal && m_Criminal->m_fHealth > 0.0f) {
        dir = *(CVector*)PLACEABLE_POS(m_Criminal) - *(CVector*)PLACEABLE_POS((CPlaceable*)ped);
        closestDist = dir.MagnitudeSqr();
    }
    CCopPed* pCopPed = this->field_10;
    for (index = 0; index < 5; index++) {
        CPed* pCriminal = pCopPed->m_apCriminals[index];
        if (pCriminal && pCriminal->m_fHealth > 0.0f && pCriminal != m_Criminal) {
            dir = *(CVector*)PLACEABLE_POS(pCriminal) - *((CPlaceable*)ped)->GetPosition();
            thisDist = dir.MagnitudeSqr();
            if (thisDist < closestDist || closestDist == 0.0f)
                pNextCrim = pCriminal;
        }
    }
    return pNextCrim;
}

// 0x6b96c0
// Makes `ped` this task's current target when it qualifies: it must be in the pool at +0x7ac with a positive
// +0x540. Recurses into the sibling task at +0x7a8 when that one is flagged. Returns al.
bool CTaskComplexKillCriminal::TrySetTarget(CPed* ped) {
    if (ped == m_Criminal)
        return true;
    if (ped == 0 || ped->m_fHealth <= 0.0f)
        return false;
    if (m_Criminal && (m_Criminal->m_nPedFlags & 0x100))
        return false;
    if (m_pSubTask && m_pSubTask->GetTaskType() == 0x3e8 &&
        m_pSubTask->MakeAbortable(ped, 1, 0) == false)
        return false;
    int i;
    CPed* pCriminal = 0;
    for (i = 0; i < 5; i++) {
        pCriminal = this->field_10->m_apCriminals[i];
        if (pCriminal == ped && pCriminal->m_fHealth > 0.0f) {
            if (m_Criminal)
                ((CEntity*)m_Criminal)->CleanUpOldReference((CEntity**)&m_Criminal);
            m_Criminal = pCriminal;
            ((CEntity*)pCriminal)->RegisterReference((CEntity**)&m_Criminal);
            break;
        }
    }
    if (i == 5)
        return false;
    CCopPed* pPartner = this->field_10->m_pCopPartner;
    if (pPartner && (pPartner->m_nPedFlags & 0x100)) {
        CPedIntelligence* mgr = pPartner->m_intelligence;
        CTask* t = mgr->FindTaskInAnySlot(0x451);
        if (t) ((CTaskComplexKillCriminal*)t)->TrySetTarget(ped);
    }
    field_19 = 0;
    return true;
}

// 0x6b99d0
// Builds the task for `ev` (a switch on the task-type code) for the ped `ped`. Each case allocates its object
// with TaskNew and runs the constructor-like call on it. The original's SEH frame is not reproduced.
// Draft: the 0x2d4 case is only partly written (its subtask branch is not reconstructed).
// The dispatch is the original's compare chain (ev > 0x2c5, then the cases below it), so the branch order matches.
CTask* CTaskComplexCopInCar::CreateSubTask(int ev, CPed* ped) {
    switch (ev) {
    case 0x2c5:
        return new CTaskSimpleCarDrive(this->field_c, 0, 0);
    case 0x2c0:
        ped->m_intelligence->SetPedDecisionMakerType(1);
        return new CTaskComplexLeaveCar(this->field_c, 0, 0, 1, 0);
    case 0x44f:
        return new CTaskComplexPolicePursuit();
    case 0x2bd:
        ped->m_intelligence->SetPedDecisionMakerType(6);
        return new CTaskComplexEnterCarAsDriver(this->field_c);
    case 0x2bc:
        ped->m_intelligence->SetPedDecisionMakerType(6);
        return new CTaskComplexEnterCarAsPassenger(this->field_c, 0, false);
    case 0xcb:
        return new CTaskSimpleStandStill(0x3e8, true, false, 8.0f);
    case 0x2d4: {
        int mode;
        float fSpeed;
        if (m_Suspect->IsPlayer()) {
            if (m_Suspect->m_nPedFlags & 0x100) {
                mode = (signed char)FindPoliceCarMissionForWantedLevel();
                fSpeed = (float)FindPoliceCarSpeedForWantedLevel(this->field_c);
            } else {
                mode = 0x2b;
                fSpeed = (float)FindPoliceCarSpeedForWantedLevel(this->field_c);
            }
        } else {
            fSpeed = (float)(this->field_c->m_pHandling->m_transmissionData.m_MaxFlatVelocity * 60.0 * (double)0.9f);
            if (m_Suspect->m_nPedFlags & 0x100)
                mode = ((rand() & 3) < 2) ? 4 : 2;
            else
                mode = 0x37;
        }
        return new CTaskComplexCarDriveMission(this->field_c,
            (m_Suspect->m_nPedFlags & 0x100) ? (CEntity*)m_Suspect->m_pVehicle : (CEntity*)m_Suspect,
            mode, (int)fSpeed, 10.0f);
    }
    case 0x390:
        return new CTaskComplexWanderCop(4, RandomRange(0, 8));
    case 0x516:
        return 0;
    }
    return 0;
}

// 0x6ba020 target: ??_GCTaskComplexArrestPed@@UAEPAXI@Z

// Drafts for 0x6ba090, 0x6ba470 and 0x6baa60 (CTaskComplexArrestPed sub-task factories and the
// per-frame state picker). EH state writes (local_8) are not reproduced; the logic follows the asm.
static inline CTask* FindTask_6b8810(CPed* ped, int type) { return ped->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(type); }
static __forceinline float DistXY_6b8810(CPed* a, CPed* b) { // the asm builds pos(a) - pos(b) and takes its 2D length
    float* pb = PosOf_6b8810((CPlaceable*)b);
    float* pa = PosOf_6b8810((CPlaceable*)a);
    float d[3] = {pa[0] - pb[0], pa[1] - pb[1], pa[2] - pb[2]};
    return ((CVector*)d)->MagnitudeSqrCall();
}
// Function at 0x76dcb0 is CWeapon::IsTypeMelee (thiscall, bool) on the ped's current weapon slot
static __forceinline bool CurWeapon_76dcb0(CPed* ped) {
    CPed* p = (CPed*)(intptr_t)ped;
    return p->m_weapons[p->m_currentWeaponSlot].IsTypeMelee();
}
static inline float BoundRadius_6baa60(CColModel* c) { return c->m_boundSphere.m_radius; }

// 0x6baa60
// The pursuit's subtask factory (field_14 = the ped to arrest). The 0x38b seek keeps the model's bound radius
// plus a margin (read in the asm from the ped's vehicle's model info).
CTask* CTaskComplexPolicePursuit::CreateSubTask(int type, CPed* ped) {
    CTask* pSubTask = 0;
    switch (type) {
    case 0x44d:
        if (ped_to_arrest)
            pSubTask = new CTaskComplexArrestPed((CPed*)(intptr_t)ped_to_arrest);
        else
            pSubTask = 0;
        break;
    case 0x1a5:
        pSubTask = new CTaskSimpleScratchHead();
        break;
    case 0x38b:
        pSubTask = new CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>(
            (CEntity*)ped->m_pVehicle, 50000, 1000,
            BoundRadius_6baa60(gModelInfos[ped->m_pVehicle->m_modelIndex]->m_pColModel) + 1.0,
            2.0f, 2.0f, true, true);
        break;
    case 0xcb:
        pSubTask = new CTaskSimpleStandStill(0, false, false, 8.0f);
        break;
    case 0x516:
        pSubTask = 0;
        break;
    }
    return pSubTask;
}

// 0x6ba090
CTask* CTaskComplexArrestPed::CreateSubTask(int type, CPed* pPed) {
    CTask* pSubTask = 0;
    switch (type) {
    case 1000:
        pSubTask = new CTaskComplexKillPedOnFoot((CPed*)(intptr_t)m_PedToArrest, -1, 0, 0, 0, 1);
        break;
    case 0x2d2:
        pSubTask = new CTaskComplexOpenDriverDoor(m_PedToArrest->m_pVehicle);
        break;
    case 0x2d8:
        pSubTask = new CTaskComplexOpenPassengerDoor(m_PedToArrest->m_pVehicle, 8);
        break;
    case 0x2bf:
        pSubTask = new CTaskComplexDragPedFromCar((CPed*)(intptr_t)m_PedToArrest, 100000);
        break;
    case 0x44c:
        if (m_PedToArrest->m_pVehicle && m_PedToArrest->m_pVehicle->IsDriver((CPed*)(intptr_t)m_PedToArrest)) {
            m_PedToArrest->m_pVehicle->m_vehicleFlagBytes[0] |= 0x20;
            m_PedToArrest->m_pVehicle->m_typeStatus = (unsigned char)((m_PedToArrest->m_pVehicle->m_typeStatus & 7) | 0x48);
        }
        pSubTask = new CTaskSimpleArrestPed((CPed*)(intptr_t)m_PedToArrest);
        break;
    case 0x38b: {
        float fTargetRadius = 3.0f;
        if (m_PedToArrest->m_nThirdPedFlags & 0x40)
            fTargetRadius = 4.0f;
        pSubTask = new CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>((CEntity*)m_PedToArrest, 50000, 1000, fTargetRadius, 2.0f, 2.0f, true, true);
        break;
    }
    case 0x3eb:
        pSubTask = new CTaskComplexDestroyCar(m_PedToArrest->m_pVehicle, 0, 0, 0);
        break;
    case 0x33d: {
        CVector vDir = *(CVector*)PLACEABLE_POS((CPlaceable*)m_PedToArrest) - *(CVector*)PLACEABLE_POS((CPlaceable*)pPed);
        pSubTask = new CTaskSimpleWaitUntilPedIsOutCar((CPed*)(intptr_t)m_PedToArrest, &vDir);
        break;
    }
    case 0x516:
        pSubTask = 0;
        break;
    default:
        pSubTask = 0;
        break;
    }
    return pSubTask;
}

// 0x6ba470
// Per-frame state picker. Stores the chosen state in a local and returns the current sub-task, or the
// factory result (CArrestSubtasks_6b8810::CreateSubTask) when the state changes.
CTask* CTaskComplexArrestPed::ControlSubTask(CPed* pPed) {
    int newTaskType = 200;
    CTask* pNewSubTask = m_pSubTask;
    if (m_PedToArrest == 0)
        newTaskType = 0x516;
    else if (m_PedToArrest->m_fHealth <= 0.0f)
        newTaskType = 0x516;
    else if (field_c != 0) {
        if (m_pSubTask->MakeAbortable(pPed, 1, 0))
            pNewSubTask = CreateFirstSubTask(pPed);
    } else if ((m_PedToArrest->m_nThirdPedFlags & 0x40) != 0 &&
               m_pSubTask->GetTaskType() != 0x44c &&
               m_pSubTask->GetTaskType() != 0x38b) {
        newTaskType = 0x38b;
    } else {
        switch (m_pSubTask->GetTaskType()) {
        case 1000: {
            CTaskComplexFallAndGetUp* pTaskFallAndGetUp = (CTaskComplexFallAndGetUp*)FindTask_6b8810(m_PedToArrest, 0xd0);
            if (pTaskFallAndGetUp && (unsigned char)pTaskFallAndGetUp->IsFalling()) {
                CVector* tgtPos = (CVector*)PLACEABLE_POS((CPlaceable*)m_PedToArrest);
                CVector* pedPos = (CVector*)PLACEABLE_POS((CPlaceable*)pPed);
                CVector vDiff;
                vDiff.x = pedPos->x - tgtPos->x;
                vDiff.y = pedPos->y - tgtPos->y;
                vDiff.z = 0.0f;
                const float dz = fabsf(pedPos->z - tgtPos->z);
                if (dz > 2.0f || vDiff.MagnitudeSqrCall() > 9.0f) {
                    newTaskType = 0x38b;
                } else {
                    pTaskFallAndGetUp->SetDownTime(100000);
                    newTaskType = 0x44c;
                }
            } else if ((m_PedToArrest->m_nPedFlags & 0x100) && m_PedToArrest->m_pVehicle) {
                if (m_PedToArrest->m_pVehicle->m_nVehicleType == 5 ||
                    m_PedToArrest->m_pVehicle->m_nVehicleSubType == 4 ||
                    m_PedToArrest->m_pVehicle->m_nVehicleSubType == 3) {
                    if (CurWeapon_76dcb0(pPed)) {
                        if (pPed->DoWeHaveWeaponAvailable(0x19))
                            pPed->SetCurrentWeapon(0x19);
                        else
                            pPed->SetCurrentWeapon(0x16);
                    }
                    newTaskType = 0x3eb;
                } else if (!CurWeapon_76dcb0(pPed) && !FindPlayerWanted(-1)->IsClosestCop(pPed, 2)) {
                    newTaskType = 0x3eb;
                } else if (field_20 != m_PedToArrest->m_pVehicle) {
                    if (FindTask_6b8810(m_PedToArrest, 0x2c0) == 0) {
                        if (m_PedToArrest->m_pVehicle->m_nVehicleType == 9 ||
                            m_PedToArrest->m_pVehicle->m_nVehicleSubType == 2)
                            newTaskType = 0x2bf;
                        else if (m_PedToArrest->m_pVehicle->IsUpsideDown() ||
                                 m_PedToArrest->m_pVehicle->IsOnItsSide())
                            newTaskType = 0x3eb;
                        else
                            newTaskType = 0x2d2;
                    }
                }
            }
            break;
        }
        case 0x2d2: {
            CTask* leaveCar = FindTask_6b8810(m_PedToArrest, 0x2c0);
            CVector* pedPos = (CVector*)PLACEABLE_POS((CPlaceable*)pPed);
            CPed* target = m_PedToArrest;
            CVector vDiff;
            vDiff.Difference(*(CVector*)PLACEABLE_POS((CPlaceable*)target), *pedPos);
            if (leaveCar && (target->m_nPedFlags & 0x100) && vDiff.MagnitudeSqrCall() < 25.0)
                newTaskType = 0x33d;
            else if ((target->m_nPedFlags & 0x100) == 0)
                newTaskType = 0x3e8;
            else if (CCarEnterExit::IsRoomForPedToLeaveCar(target->m_pVehicle, 10, 0) == 0 &&
                     CCarEnterExit::IsRoomForPedToLeaveCar(m_PedToArrest->m_pVehicle, 8, 0) != 0)
                newTaskType = 0x2d8;
            break;
        }
        case 0x2d8: {
            CTask* leaveCar = FindTask_6b8810(m_PedToArrest, 0x2c0);
            CVector* pedPos = (CVector*)PLACEABLE_POS((CPlaceable*)pPed);
            CPed* target = m_PedToArrest;
            CVector vDiff;
            vDiff.Difference(*(CVector*)PLACEABLE_POS((CPlaceable*)target), *pedPos);
            if (leaveCar && (target->m_nPedFlags & 0x100) && vDiff.MagnitudeSqrCall() < 25.0)
                newTaskType = 0x33d;
            else if ((target->m_nPedFlags & 0x100) == 0)
                newTaskType = 0x3e8;
            else if (CCarEnterExit::IsRoomForPedToLeaveCar(target->m_pVehicle, 8, 0) == 0) {
                if (CCarEnterExit::IsRoomForPedToLeaveCar(m_PedToArrest->m_pVehicle, 10, 0) != 0)
                    newTaskType = 0x2d2;
                else {
                    if (CurWeapon_76dcb0(pPed)) {
                        if (pPed->DoWeHaveWeaponAvailable(0x19))
                            pPed->SetCurrentWeapon(0x19);
                        else
                            pPed->SetCurrentWeapon(0x16);
                    }
                    newTaskType = 0x3eb;
                }
            }
            break;
        }
        case 0x2bf:
        case 0x3eb:
            if ((m_PedToArrest->m_nPedFlags & 0x100) == 0)
                newTaskType = 0x3e8;
            break;
        }
    }
    if (m_PedToArrest && m_PedToArrest->IsPlayer()) {
        if (FindPlayerWanted(-1)->m_NumCopsInPursuit == 1)
            pPed->Say(199, 0, 1.0f, 0, 0, 0);
        else if (FindPlayerWanted(-1)->m_NumCopsInPursuit > 1) {
        }
    }
    if (newTaskType != 200) {
        if (m_pSubTask->MakeAbortable(pPed, 1, 0))
            pNewSubTask = CreateSubTask(newTaskType, pPed);
    }
    return pNewSubTask;
}

// 0x6ba9d0
CTaskComplexPolicePursuit::~CTaskComplexPolicePursuit() {
    CCopPed* cop = m_Pursuer;
    if (cop && FindPlayerPed(-1)) {
        CWanted* w = FindPlayerWanted(-1);
        w->RemovePursuitCop(cop);
    }
    if (ped_to_arrest)
        ((CEntity*)ped_to_arrest)->CleanUpOldReference((CEntity**)&ped_to_arrest);
}

// emitted with the vtable here; its address is in the 0x6bd391 row
// 0x6be920 target: ??_GCTaskComplexPolicePursuit@@UAEPAXI@Z

// 0x6bd3c0 target: ??_GCTaskComplexCopInCar@@UAEPAXI@Z

// 0x6b9ff0 target: ??_GCTaskSimpleArrestPed@@UAEPAXI@Z

// 0x6bac30 target: ??_GCTaskComplexKillCriminal@@UAEPAXI@Z

// 0x6b90e0
CTaskComplexKillCriminal::~CTaskComplexKillCriminal() {
    if (m_Criminal) {
        m_Criminal->CleanUpOldReference((CEntity**)&m_Criminal);
    }
    if (field_10) {
        field_10->m_nTimeTillWeNeedThisPed = gTimeMs;
        field_10->m_nSecondPedFlags = field_10->m_nSecondPedFlags & 0xffffffbf;
        field_10->m_fRemovalDistMultiplier = 1.0f;
        if (field_10->m_pVehicle) {
            field_10->m_pVehicle->m_nExtendedRemovalRange = 0;
            field_10->m_pVehicle->m_vehicleLowerFlagBytes[0] &= 0xbf;
            if (field_10->m_pVehicle->m_driver == (CPed*)field_10) {
                // vehicle bytes +0x3b9, +0x3ba, +0x3d0 and +0x42d have no field names yet
                field_10->m_pVehicle->m_autoPilot.m_nCarDrivingStyle = 2;
                field_10->m_pVehicle->m_autoPilot.m_nCarMission = 1;
                field_10->m_pVehicle->m_autoPilot.m_nCruiseSpeed = 10;
                if ((field_10->m_pVehicle->m_typeStatus & 0xf8) != 0x10) {
                    JoinCarWithRoadSystem(field_10->m_pVehicle);
                }
                field_10->m_pVehicle->m_vehicleLowerFlagBytes[1] &= 0x7f;
            }
        }
        if (field_10) {
            ((CEntity*)field_10)->CleanUpOldReference((CEntity**)&field_10);
        }
    }
}

// 0x6b89e0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CTaskSimpleArrestPed::StartArrestAnim(CPed* param_2) {
    CTaskSimpleArrestPed* param_1 = this;
    unsigned int* puVar1;
    int iVar2;
    bool bVar3;
    CAnimBlendAssociation* pvVar4;
    CPlayerPedData* pPlayerData;


    pvVar4 = CAnimManager::BlendAnimation(((void*)param_2->m_rwObject), 0, 0x8b, 4.0f);
    this->m_Assoc = pvVar4;
    pvVar4->flags = pvVar4->flags | 1;
    this->m_Assoc->SetDeleteCallback(CTaskSimpleArrestPed::FinishAnimArrestPedCB, (CTaskSimple*)param_1);
    bVar3 = this->m_Ped->IsPlayer();
    if (bVar3) {
        param_2->Say((short)0xd, 0, (float)1.0, '\x01', '\x01', '\x01');
    }
    bVar3 = this->m_Ped->CanSetPedState();
    if (bVar3) {
        this->m_Ped->SetPedState(0x3f);
    }
    if (param_2->m_pedType == 6) {
        iVar2 = this->m_Ped->m_pedType;
        if ((iVar2 == 0 || iVar2 == 1) && this->m_Ped->m_playerData->m_pArrestingCop == 0) {
            pPlayerData = this->m_Ped->m_playerData;
            pPlayerData->m_pArrestingCop = param_2;
            ((CEntity*)param_2)->RegisterReference((CEntity**)&pPlayerData->m_pArrestingCop);
        }
    }
    puVar1 = &this->m_Ped->m_nThirdPedFlags;
    *puVar1 = *puVar1 | 0x40;
    param_2->SetPedState(0x31);
    return;
}

// 0x6b8ab0
bool CTaskSimpleArrestPed::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (m_bFinished)
        return false;
    if (!m_Assoc) {
        if (ped->m_weapons[ped->m_currentWeaponSlot].IsTypeMelee()) {
            ped->GiveWeapon(0x16, 10, 0);
            ped->SetCurrentWeapon(0x16);
        }
        StartArrestAnim(ped);
        return false;
    }
    CVector pos;
    if (m_Ped)
        m_Ped->GetBonePosition(&pos, 3, false);
    float h = GetRadianAngleBetweenPoints(pos.x, pos.y, (ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement)->x,
                                                 (ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement)->y);
    ped->m_fAimingRotation = h;
    ped->m_fCurrentRotation = h;
    ped->SetOrientation(0.0f, 0.0f, h);
    ped->m_pedIK.PointGunAtPosition(&pos, m_Assoc->blendAmount);
    return false;
}

// 0x6b8f70
// Partial reconstruction. Unwritten call paths stop at their original addresses.
bool CTaskComplexPolicePursuit::PersistPursuit(CPed* p_param_2) {
    CPed* param_2 = p_param_2;
    unsigned char bVar1;
    CWanted* pvVar2;
    void* pvVar3;

    pvVar2 = FindPlayerWanted(-1);
    if (param_2->m_fHealth <= 0.0) {
    LAB_006b8fc9:
        pvVar3 = FindPlayerPed(-1);
        if (pvVar3 != (void*)0x0) {
            pvVar3 = FindPlayerWanted(-1);
            ((CWanted*)pvVar3)->RemovePursuitCop(param_2);
        }
    } else {
        bVar1 = NoPolice();
        if ((bVar1 == 0) || ((this->field_c & 1) != 0)) {
            if ((this->field_c & 2) != 0) {
                bVar1 = NoPolice();
                if (bVar1 == 0) {
                    this->field_c = this->field_c & 0xfc;
                    goto LAB_006b8fc9;
                }
            }
            if (((pvVar2->m_WantedLevel != 0) ||
                 (bVar1 = this->field_c, (bVar1 & 1) == 0)) ||
                ((bVar1 & 2) != 0))
                goto LAB_006b9009;
            bVar1 = bVar1 & 0xfc;
        } else {
            if ((param_2->m_nPedFlags & 0x800) == 0) goto LAB_006b9009;
            bVar1 = this->field_c | 3;
        }
        this->field_c = bVar1;
        ((void (__thiscall*)(CTaskComplexPolicePursuit*, CPed*))&ClearPursuit)(this, param_2);
    }
LAB_006b9009:
    pvVar2->RemoveExcessPursuitCops();
    return pvVar2->IsInPursuit((CPed*)((intptr_t)param_2)); // eax of the last call is the result
}

// 0x6b9020
CTaskComplexKillCriminal::CTaskComplexKillCriminal(CPed* ped, int flag) : CTaskComplex() {
    m_TimeToGetOutOfCar = 3.0f;
    m_Criminal = ped;
    field_10 = 0;
    m_Randomize = (char)flag;
    field_19 = 0;
    field_1a = 0;
    field_1e = 0;
    if (ped) {
        if (!m_Criminal->IsPlayer()) {
            int type = m_Criminal->m_pedType;
            if (type != 6 && type != 0x12 && type != 0x13 && type < 0x18 &&
                m_Criminal->m_createdBy != 2) {
                m_Criminal->RegisterReference((CEntity**)&m_Criminal);
                return;
            }
        }
        m_Criminal = 0;
    }
}

// 0x6b97e0
CTaskComplexCopInCar::CTaskComplexCopInCar(CVehicle* a, CPed* b, CPed* c, unsigned char d)
    : CTaskComplex(), field_c(a), m_Cop((CPed*)(intptr_t)b), m_Suspect(c) {
    CTaskTimerData* t1 = &field_18;
    CTaskTimerData* t2 = &field_24;
    t1->start = 0;
    t1->length = 0;
    t1->set = false;
    t1->reset = false;
    t2->start = 0;
    t2->length = 0;
    t2->set = false;
    t2->reset = false;
    m_IsDriver = d & 1;
    field_30_b2 = 1; // bit 2: unnamed flag
    if (field_c)
        ((CEntity*)field_c)->RegisterReference((CEntity**)&field_c);
    if (m_Cop)
        ((CEntity*)m_Cop)->RegisterReference((CEntity**)&m_Cop);
    if (m_Suspect)
        ((CEntity*)m_Suspect)->RegisterReference((CEntity**)&m_Suspect);
}

// 0x6b9920
bool CTaskComplexCopInCar::MakeAbortable(CPed* a1, int a2, CEvent* a3) {
    if (m_pSubTask) {
        bool r = m_pSubTask->MakeAbortable(a1, a2, a3);
        if (r && a3) {
            // a3 is a CEvent: GetEventType (slot 1) must be 9
            // type 9 is CEventDamage (its GetEventType): +0x40 = response.field_8, +0xc = m_bAddToEventGroup
            if (a3->GetEventType() == 9 && ((CEventDamage*)a3)->response.field_8 != 0 &&
                ((CEventDamage*)a3)->m_bAddToEventGroup != 0 && (a1->m_nPedFlags & 0x100) != 0 &&
                a1->m_pVehicle == field_c && field_c != 0 &&
                field_c->IsDriver(a1)) {
                field_c->m_typeStatus = (field_c->m_typeStatus & 7) | 0x20;
                field_c->m_autoPilot.m_nCarMission = 0;
                field_c->m_autoPilot.m_nCruiseSpeed = 0;
            }
        }
        return r;
    }
    return true;
}

// 0x6bac60 target: ?MakeAbortable@CTaskComplexKillCriminal@@UAE_NPAVCPed@@HPAVCEvent@@@Z
bool CTaskComplexKillCriminal::MakeAbortable(CPed* a1, int a2, CEvent* ev) {
    if (ev) {
        int type = ev->GetEventType();
        if (ev->GetSourceEntity() == m_Criminal && m_Criminal) {
            if (type == 9 || type == 0x24 || type == 0x29 || type == 0x49 || type == 0x1f || type == 0xf) {
                ev->field_4++;
                return false;
            }
        } else {
            if (type == 0x24 || type == 0x49) {
                ev->field_4++;
                return false;
            }
            if (type == 9 || type == 0x29 || type == 0x1f || type == 0xf) {
                if (ev->GetSourceEntity() != 0 && (ev->GetSourceEntity()->m_typeStatus & 7) == 3 &&
                    ((CPed*)ev->GetSourceEntity())->IsPlayer() == 0 && field_10 != 0) {
                    unsigned int r = field_10->AddCriminalToKill((CPed*)ev->GetSourceEntity());
                    if (r != 0 && (type == 9 || type == 0x29)) {
                        if (m_Criminal) {
                            if (DistXY_6b8810(m_Criminal, a1) < 625.0f)
                                TrySetTarget((CPed*)ev->GetSourceEntity());
                        } else {
                            TrySetTarget((CPed*)ev->GetSourceEntity());
                        }
                    }
                }
                ev->field_4++;
                return false;
            }
        }
    }
    return m_pSubTask->MakeAbortable(a1, a2, ev);
}

// Drafts for 0x6badf0 (CreateFirstSubTask) and 0x6bb6b0 (CreateNextSubTask), transcribed from the asm: the
// subtask types 1000 / 0x2bd / 0x2bc / 0x2c0 / 0x2c5 / 0x2d4 / 0x3fe / 0x516 are compared by GetTaskType().
// Not matched: the original allocates (0x38 / 0x50 / 0x60 / 0x2c / 0x34) in each branch separately.

static __forceinline bool SubIs_6badf0(CTask* sub, int type) { return sub && sub->GetTaskType() == type; }
// squared 2D distance between two entities' positions
static __forceinline float DistSqr_6badf0(CVector& dir, CPlaceable* a, CPlaceable* b) {
    new (&dir) CVector(*(CVector*)PLACEABLE_POS(a) - *(CVector*)PLACEABLE_POS(b));
    return dir.MagnitudeSqrCall();
}
// a CTaskComplexKillCriminal's event "the cop's partner / the criminal hates ped"
static __forceinline void Hate_6badf0(CPed* receiver, CPed* about, short time) {
    CEventAcquaintancePedHate ev(about);
    ev.field_e = time;
    receiver->m_intelligence->GetEventGroup()->Add(&ev, false);
}

// 0x6badf0
// `ped` = the cop (becomes field_10). Returns the first subtask, or 0 when the cop does not take the job.
CTask* CTaskComplexKillCriminal::CreateFirstSubTask(CPed* ped) {
    if (m_Criminal == 0 || m_Criminal->IsPlayer())
        return 0;
    {
        CPlayerPedData* pp = FindPlayerPed(-1)->m_playerData;
        CWanted* w = pp ? pp->m_pWanted : 0;
        if (w->m_WantedLevel != 0)
            return 0;
    }
    if (g_bffc28.m_bEnableAmbientCrime == 0)
        return 0;
    if (ped->GetPedType() != 6)
        return 0;
    if (m_Criminal->m_pVehicle) {
        if (m_Criminal->m_pVehicle->m_driver && m_Criminal->m_pVehicle->m_driver->IsPlayer())
            return 0;
        for (int i = 0; i < m_Criminal->m_pVehicle->m_nMaxPassengers; i++) {
            CPed* pPassenger = m_Criminal->m_pVehicle->m_passengers[i];
            if (pPassenger && pPassenger->IsPlayer())
                return 0;
        }
    }
    field_10 = (CCopPed*)ped;
    ped->RegisterReference((CEntity**)&field_10);
    if (m_Randomize && !(m_Criminal->m_nFourthPedFlags & 0x800)) {
        int bProbabilityOfChase = 0;
        if ((m_Criminal->m_nPedFlags & 0x100) && m_Criminal->m_pVehicle &&
            (m_Criminal->m_pVehicle->m_vehicleLowerFlagBytes[2] & 8)) {
            bProbabilityOfChase = RandomRange(0, 3);
            if (bProbabilityOfChase != 0)
                return 0;
        } else {
            return 0;
        }
    }
    field_10->AddCriminalToKill(m_Criminal);
    if (m_Criminal->m_nPedFlags & 0x100)
        m_Criminal->m_intelligence->SetPedDecisionMakerType(6);

    CTask* pSubTask = 0;
    if ((field_10->m_nPedFlags & 0x100) && field_10->m_pVehicle) {
        if (field_10->m_pVehicle->m_driver == ped) {
            field_10->m_isTheDriver = 1;
            if (!field_10->m_pCopPartner) {
                for (int i = 0; i < field_10->m_pVehicle->m_nMaxPassengers; i++) {
                    CPed* p = field_10->m_pVehicle->m_passengers[i];
                    if (p && p->m_pedType == 6) {
                        field_10->SetPartner((CCopPed*)p);
                        break;
                    }
                }
            }
            if (field_10->m_pCopPartner) {
                CEventAcquaintancePedHate ev(m_Criminal);
                ev.field_e = 0x451;
                field_10->m_pCopPartner->m_intelligence->AddEvent(&ev, false);
            }
        } else {
            CPed* driver = field_10->m_pVehicle->m_driver;
            if (driver && driver->m_pedType == 6) {
                field_10->SetPartner((CCopPed*)driver);
                ((CCopPed*)field_10->m_pVehicle->m_driver)->m_isTheDriver = 1;
            }
            if (field_10->m_pCopPartner != 0) {
                if (field_10->m_pCopPartner->m_isTheDriver) {
                    CTask* t = field_10->m_pCopPartner->m_intelligence->FindTaskInAnySlot(0x451);
                    if (!t || ((CTaskComplexKillCriminal*)t)->m_Criminal != m_Criminal) {
                        CEventAcquaintancePedHate ev(m_Criminal);
                        ev.field_e = 0x451;
                        field_10->m_pCopPartner->m_intelligence->AddEvent(&ev, false);
                        return 0;
                    }
                    field_10->m_isTheDriver = 0;
                    field_10->m_nPedFlags |= 0x20000000;
                }
            } else {
                field_10->m_isTheDriver = 1;
                pSubTask = CreateSubTask(0x2c0, ped, 0);
            }
        }
        if (pSubTask == 0) {
            if ((m_Criminal->m_nPedFlags & 0x100) && m_Criminal->m_pVehicle) {
                if (field_10->m_isTheDriver)
                    pSubTask = CreateSubTask(0x2d4, ped, 0);
                else
                    pSubTask = CreateSubTask(0x2c5, ped, 0);
            } else {
                pSubTask = CreateSubTask(1000, ped, 0);
            }
        }
    } else {
        if (!field_10->m_pCopPartner || field_10->m_pCopPartner->m_fHealth <= 0.0f)
            field_10->m_isTheDriver = 1;
        pSubTask = CreateSubTask(1000, ped, 0);
    }
    if (ped->m_pVehicle && field_10->m_isTheDriver != 0) {
        m_nSavedDrivingStyle = ped->m_pVehicle->m_autoPilot.m_nCarDrivingStyle;
        m_nSavedCarMission = ped->m_pVehicle->m_autoPilot.m_nCarMission;
        m_nSavedCruiseSpeed = ped->m_pVehicle->m_autoPilot.m_nCruiseSpeed;
        field_1e = 1;
    }
    if (m_Criminal->m_pVehicle) {
        if (m_Criminal->m_pVehicle->m_vehicleLowerFlagBytes[2] & 8) {
            if (m_Criminal->m_pVehicle->m_nNumPassengers > 0) {
                m_Criminal->GiveWeapon(0x16, 1000, 1);
                m_Criminal->SetCurrentWeapon(0x16);
                for (int i = 0; i < m_Criminal->m_pVehicle->m_nMaxPassengers; i++) {
                    CPed* p = m_Criminal->m_pVehicle->m_passengers[i];
                    if (p) {
                        p->GiveWeapon(0x16, 1000, 1);
                        p->SetCurrentWeapon(0x16);
                        field_10->AddCriminalToKill(p);
                    }
                }
            } else if (rand() & 1) {
                m_Criminal->GiveWeapon(0x16, 1000, 1);
                m_Criminal->SetCurrentWeapon(0x16);
            }
        }
    } else if (rand() & 1) {
        m_Criminal->GiveWeapon(0x16, 1000, 1);
        m_Criminal->SetCurrentWeapon(0x16);
        CEventAcquaintancePedHate ev(ped);
        ev.field_e = 0x3e8;
        m_Criminal->m_intelligence->AddEvent(&ev, false);
    }
    ped->m_nTimeTillWeNeedThisPed = gTimeMs + 300000;
    ped->m_fRemovalDistMultiplier = 0.3f;
    ped->m_nSecondPedFlags |= 0x40;
    if (ped->m_pVehicle) {
        ped->m_pVehicle->m_nExtendedRemovalRange = 0xff;
        ped->m_pVehicle->m_vehicleLowerFlagBytes[0] |= 0x40;
    }
    if (ped->m_pVehicle && (ped->m_nPedFlags & 0x100))
        ped->m_pVehicle->m_vehicleLowerFlagBytes[1] |= 0x80;
    gInterestingEvents.Add(0x19, ped);
    return pSubTask;
}

static __forceinline CTask* CarDrive_6bb6b0(CTask* sub, CPed* ped) {
    if (SubIs_6badf0(sub, 0x2c5))
        return sub;
    return new CTaskSimpleCarDrive(ped->m_pVehicle, 0, 0);
}
// 0x6bb6b0
// The next subtask after the one that ended (its type decides): drive / enter a car, go on foot, give up.
CTask* CTaskComplexKillCriminal::CreateNextSubTask(CPed* pPed) {
    CTask* pSubTask = 0;
    CPed* pNewTarget;
    CVector dir;
    CCopPed* pPartner = field_10->m_pCopPartner;
    switch (m_pSubTask->GetTaskType()) {
    case 0x2bd:
        if (!(pPed->m_nPedFlags & 0x100)) {
            field_1a = 1;
            if (field_19 == 0 && m_Criminal && m_Criminal->m_fHealth > 0.0f)
                pSubTask = CreateSubTask(1000, pPed, 0);
            else
                pSubTask = CreateSubTask(0x516, pPed, 0);
        } else {
            bool bCanDriveOff = (!pPartner || pPartner->m_fHealth <= 0.0f || (pPartner->m_nPedFlags & 0x100));
            if (field_19 || !m_Criminal || m_Criminal->m_fHealth <= 0.0f) {
                pNewTarget = FindNearestCriminal(pPed, 1);
                if (pNewTarget && TrySetTarget(pNewTarget))
                    pSubTask = CreateSubTask(1000, pPed, 1);
                else {
                    if ((pPed->m_nPedFlags & 0x100) && pPed->m_pVehicle)
                        pPed->m_pVehicle->m_vehicleLowerFlagBytes[1] &= 0x7f;
                    if (bCanDriveOff)
                        pSubTask = CreateSubTask(0x516, pPed, 0);
                    else
                        pSubTask = CreateSubTask(0x2c5, pPed, 0);
                }
            } else if ((m_Criminal->m_nPedFlags & 0x100) && m_Criminal->m_pVehicle) {
                if (bCanDriveOff)
                    pSubTask = CreateSubTask(0x2d4, pPed, 0);
                else
                    pSubTask = CreateSubTask(0x2c5, pPed, 0);
            } else if (pPed->m_pVehicle &&
                       DistSqr_6badf0(dir, (CPlaceable*)pPed->m_pVehicle, (CPlaceable*)m_Criminal) > 625.0f) {
                if (bCanDriveOff)
                    pSubTask = CreateSubTask(0x2d4, pPed, 0);
                else
                    pSubTask = CreateSubTask(0x2c5, pPed, 0);
            } else {
                pSubTask = CreateSubTask(1000, pPed, 0);
            }
        }
        break;
    case 0x2bc:
        if (!(pPed->m_nPedFlags & 0x100)) {
            field_1a = 1;
            if (field_19 == 0 && m_Criminal && m_Criminal->m_fHealth > 0.0f)
                pSubTask = CreateSubTask(1000, pPed, 0);
            else
                pSubTask = CreateSubTask(0x516, pPed, 0);
        } else {
            pSubTask = CreateSubTask(0x2c5, pPed, 0);
        }
        break;
    case 1000:
        if (m_Criminal && m_Criminal->m_fHealth > 0.0f)
            pNewTarget = m_Criminal;
        else
            pNewTarget = FindNearestCriminal(pPed, 1);
        if (pNewTarget && TrySetTarget(pNewTarget))
            pSubTask = CreateSubTask(1000, pPed, 1);
        else {
            if (field_1a || !pPed->m_pVehicle)
                pSubTask = CreateSubTask(0x516, pPed, 0);
            else {
                if (field_10->m_isTheDriver)
                    pSubTask = CreateSubTask(0x2bd, pPed, 0);
                else {
                    if (!pPartner || pPartner->m_fHealth <= 0.0f) {
                        field_10->m_isTheDriver = 1;
                        field_10->SetPartner(0);
                        pSubTask = CreateSubTask(0x2bd, pPed, 0);
                    } else {
                        pSubTask = CreateSubTask(0x2bc, pPed, 0);
                    }
                }
            }
            field_19 = 1;
        }
        break;
    case 0x3fe:
        if (field_10->m_isTheDriver)
            pSubTask = CreateSubTask(0x2d4, pPed, 0);
        else
            pSubTask = CreateSubTask(0x2c5, pPed, 0);
        break;
    case 0x2c0:
        if (pPed->m_pVehicle && !field_1a &&
            (field_19 || m_Criminal == 0 || m_Criminal->m_fHealth <= 0.0f ||
             ((m_Criminal->m_nPedFlags & 0x100) && m_Criminal->m_pVehicle) ||
             DistSqr_6badf0(dir, pPed, m_Criminal) > 625.0f))
            pSubTask = CreateSubTask(0x2bd, pPed, 0);
        else
            pSubTask = CreateSubTask(1000, pPed, 0);
        break;
    }
    return pSubTask;
}

// The inline reference keeps the original stack frame here.
static inline CVector& PositionRef(CPlaceable* p) {
    if (p->m_matrix)
        return p->m_matrix->pos;
    return *p->m_placement.GetPos();
}

// 0x6bc1c0
CTask* CTaskComplexKillCriminal::ControlSubTask(CPed* pPed) {
    int newTaskType = 200;
    CTask* pReturnTask = m_pSubTask;
    CVector DirToTarget;
    float DistToTarget;
    int i;

    if (m_Criminal != 0) {
        if (m_Criminal->IsPlayer() ||
            m_Criminal->GetPedType() == 6 ||
            m_Criminal->GetPedType() == 0x12 ||
            m_Criminal->GetPedType() == 0x13 ||
            m_Criminal->GetPedType() >= 0x18 ||
            m_Criminal->m_createdBy == 2)
            return 0;
    }
    CWanted* playerWanted = 0;
    {
        CPlayerPedData* pp = FindPlayerPed(-1)->m_playerData;
        playerWanted = pp ? pp->m_pWanted : 0;
    }
    int wantedLevel = playerWanted->m_WantedLevel;
    if (wantedLevel != 0) {
        if (FindPlayerWanted(-1)->CanCopJoinPursuit(pPed) &&
            m_pSubTask->MakeAbortable(pPed, 1, 0))
            return 0;
    }
    if (g_bffc28.m_bEnableAmbientCrime == 0)
        return 0;

    CCopPed* pPartner = field_10->GetPartner();
    if (!field_10->GetDriverRole() && (pPartner == 0 || pPartner->m_fHealth <= 0.0f)) {
        field_10->SetIAmDriver(1);
        field_10->SetPartner(0);
        if (pPed->bInVehicle != 0 && pPed->m_pVehicle != 0)
            newTaskType = 0x2c0;
    }

    if (pPed->m_fHealth <= 0.0f) {
        newTaskType = 0x516;
    } else if (m_Criminal == 0 || m_Criminal->m_fHealth <= 0.0f) {
        bool finish = true;
        if (m_pSubTask->GetTaskType() == 1000)
            finish = false;
        else {
            CPed* pNewTarget = FindNearestCriminal(pPed, 1);
            if (pNewTarget && TrySetTarget(pNewTarget))
                finish = false;
        }
        if (finish && m_pSubTask->GetTaskType() != 0x2bc && m_pSubTask->GetTaskType() != 0x2bd) {
            if (!pPed->m_pVehicle || pPed->bInVehicle || field_1a) {
                if (pPed->bInVehicle && m_pSubTask->GetTaskType() == 0x2c5) {
                    bool bCanDriveOff = !pPartner || pPartner->m_fHealth <= 0.0f || pPartner->bInVehicle;
                    if (bCanDriveOff)
                        newTaskType = 0x516;
                } else
                    newTaskType = 0x516;
            } else
                newTaskType = field_10->GetDriverRole() ? 0x2bd : 0x2bc;
        }
    } else {
        if (field_10->GetDriverRole() == 0) {
            newTaskType = 1000;
            if ((pPartner->bInVehicle != 0 ||
                 pPartner->GetIntelligence()->FindTaskInAnySlot(0x2bd) != 0) &&
                pPed->m_pVehicle != 0 && field_1a == 0) {
                if (pPed->bInVehicle == 0) {
                    newTaskType = 0x2bc;
                } else if (pPartner->bInVehicle != 0) {
                    DirToTarget = PositionRef(m_Criminal) - PositionRef(pPed->m_pVehicle);
                    DistToTarget = DirToTarget.Magnitude();
                    if (DistToTarget < 60.0f)
                        newTaskType = 0x3fe;
                    else
                        newTaskType = 0x2c5;
                } else {
                    newTaskType = 0x2c5;
                }
            }
        } else {
            if (pPed->m_pVehicle != 0 && pPed->bInVehicle != 0)
                pPed->m_pVehicle->m_vehicleLowerFlagBytes[1] |= 0x80;
            if (m_Criminal->bInVehicle && m_Criminal->m_pVehicle) {
                bool bEvacuateCar = false;
                if (m_Criminal->m_pVehicle->m_fHealth < 250.0)
                    bEvacuateCar = true;
                if (pPed->bInVehicle != 0 && pPed->m_pVehicle != 0) {
                    if (m_pSubTask->GetTaskType() == 0x2d4 || m_pSubTask->GetTaskType() == 0x3fe) {
                        if (m_Criminal->m_pVehicle->m_vecMoveSpeed.Magnitude() < 0.12f) {
                            m_TimeToGetOutOfCar -= (float)(gTimeStep / 50.0);
                            if (m_TimeToGetOutOfCar <= 0.0f) {
                                if (m_Criminal->GetIntelligence()->GetEventHandler()->GetCurrentEventType() != 0x24) {
                                    DirToTarget = PositionRef(m_Criminal->m_pVehicle) - PositionRef(pPed->m_pVehicle);
                                    DistToTarget = DirToTarget.MagnitudeSqr();
                                    if (DistToTarget < 225.0f) {
                                        newTaskType = 1000;
                                        CPed* pNewTarget = FindNearestCriminal(pPed, 0);
                                        if (pNewTarget)
                                            TrySetTarget(pNewTarget);
                                    }
                                }
                            }
                        } else {
                            m_TimeToGetOutOfCar = 1.0f;
                        }
                    } else if (m_pSubTask->GetTaskType() == 0x2c5) {
                        if (pPartner == 0 || pPartner->m_fHealth <= 0.0f ||
                            pPartner->bInVehicle != 0)
                            newTaskType = 0x2d4;
                    }
                } else {
                    if (m_Criminal->m_pVehicle->m_vecMoveSpeed.Magnitude() < 0.2f) {
                        DirToTarget = PositionRef(m_Criminal) - PositionRef(pPed);
                        DistToTarget = DirToTarget.MagnitudeSqr();
                        if (DistToTarget < 36.0f) {
                            bEvacuateCar = true;
                        } else if (pPartner && !pPartner->bInVehicle) {
                            DirToTarget = PositionRef(m_Criminal) - PositionRef(pPartner);
                            DistToTarget = DirToTarget.MagnitudeSqr();
                            if (DistToTarget < 36.0f)
                                bEvacuateCar = true;
                        }
                    } else if (pPed->m_pVehicle != 0 && field_1a == 0 &&
                               m_pSubTask->GetTaskType() != 0x2bd &&
                               m_pSubTask->GetTaskType() != 0x2bc) {
                        DirToTarget = PositionRef(m_Criminal->m_pVehicle) - PositionRef(pPed->m_pVehicle);
                        DistToTarget = DirToTarget.MagnitudeSqr();
                        if (m_Criminal->m_pVehicle->m_vecMoveSpeed.Magnitude() >= 0.2f || DistToTarget > 400.0f)
                            newTaskType = field_10->GetDriverRole() ? 0x2bd : 0x2bc;
                    }
                }
                if (bEvacuateCar) {
                    CEventAcquaintancePedHate ev(pPed);
                    if (m_Criminal->m_pVehicle->m_fHealth < 250.0f)
                        ev.field_e = 0x2c0;
                    else if (&m_Criminal->GetActiveWeapon()) // sic: Steam tests the slot address at 0x6bc8a8
                        ev.field_e = 0x406;
                    else
                        ev.field_e = 0x38f;
                    m_Criminal->GetIntelligence()->AddEvent(&ev, false);
                    m_Criminal->SetPedDefaultDecisionMaker();
                    if (m_Criminal != m_Criminal->m_pVehicle->m_driver &&
                        m_Criminal->m_pVehicle->m_driver != 0 &&
                        !m_Criminal->m_pVehicle->m_driver->IsPlayer())
                        m_Criminal->m_pVehicle->m_driver->GetIntelligence()->AddEvent(&ev, false);
                    for (int i = 0; i < m_Criminal->m_pVehicle->m_nMaxPassengers; i++) {
                        CPed* pPassenger = m_Criminal->m_pVehicle->m_passengers[i];
                        if (pPassenger && pPassenger != m_Criminal && !pPassenger->IsPlayer()) {
                            pPassenger->GetIntelligence()->AddEvent(&ev, false);
                            pPassenger->SetPedDefaultDecisionMaker();
                        }
                    }
                }
            } else {
                if (pPed->bInVehicle != 0 && pPed->m_pVehicle != 0) {
                    DirToTarget = PositionRef(m_Criminal) - PositionRef(pPed->m_pVehicle);
                    DistToTarget = DirToTarget.MagnitudeSqr();

                    bool bCanDriveOff = (pPartner == 0 || pPartner->m_fHealth <= 0.0f ||
                                         pPartner->bInVehicle != 0);
                    if (DistToTarget > 225.0f) {
                        if (bCanDriveOff)
                            newTaskType = 0x2d4;
                    } else {
                        float stopDist = 16.0f;
                        if (pPed->m_pVehicle->GetBaseVehicleType() == 9)
                            stopDist = 5.0f;
                        const unsigned char mission = pPed->m_pVehicle->m_autoPilot.m_nCarMission;
                        if ((mission != 0x37 && mission != 0x36) || DistToTarget < stopDist)
                            newTaskType = 1000;
                    }
                } else if (field_1a == 0 && pPed->m_pVehicle != 0) {
                    DirToTarget = PositionRef(m_Criminal) - PositionRef(pPed);
                    DistToTarget = DirToTarget.MagnitudeSqr();
                    bool bCrimTooFarAway = DistToTarget > 625.0f;
                    if (!bCrimTooFarAway) {
                        DirToTarget = PositionRef(pPed->m_pVehicle) - PositionRef(pPed);
                        DistToTarget = DirToTarget.MagnitudeSqr();
                        if (DistToTarget > 250.0)
                            bCrimTooFarAway = true;
                    }
                    if (bCrimTooFarAway) {
                        CPed* pNewTarget = FindNearestCriminal(pPed, 0);
                        if (pNewTarget && TrySetTarget(pNewTarget))
                            newTaskType = 1000;
                        else
                            newTaskType = 0x2bd;
                    }
                }
            }
        }

        if (pPed->m_pVehicle != 0 && pPed->m_pVehicle->GetBaseVehicleType() == 9) {
            if (m_pSubTask->GetTaskType() == 0x2d4 &&
                (newTaskType == 200 || newTaskType == 0x2d4)) {
                DirToTarget = PositionRef(m_Criminal) - PositionRef(pPed->m_pVehicle);
                DistToTarget = DirToTarget.Magnitude();
                if (DistToTarget < 60.0f)
                    newTaskType = 0x3fe;
            }
            if (newTaskType == 0x3fe || m_pSubTask->GetTaskType() == 0x3fe) {
                if (m_Criminal->bInVehicle != 0 && m_Criminal->m_pVehicle != 0) {
                    pPed->m_pVehicle->m_typeStatus = (pPed->m_pVehicle->m_typeStatus & 7) | 0x18;
                    pPed->m_pVehicle->m_autoPilot.m_nCarMission = 0x35;
                    pPed->m_pVehicle->m_autoPilot.m_nCruiseSpeed =
                        (unsigned char)(m_Criminal->m_pVehicle->m_autoPilot.m_nCruiseSpeed + 10.0);
                    pPed->m_pVehicle->m_autoPilot.m_speed = (float)pPed->m_pVehicle->m_autoPilot.m_nCruiseSpeed;
                    pPed->m_pVehicle->m_autoPilot.m_nCarDrivingStyle = 2;
                    pPed->m_pVehicle->m_autoPilot.m_TargetEntity = (CEntity*)m_Criminal->m_pVehicle;
                } else {
                    pPed->m_pVehicle->m_typeStatus = (pPed->m_pVehicle->m_typeStatus & 7) | 0x18;
                    pPed->m_pVehicle->m_autoPilot.m_nCarMission = 0x37;
                    pPed->m_pVehicle->m_autoPilot.m_nCruiseSpeed = 0x14;
                    pPed->m_pVehicle->m_autoPilot.m_speed = (float)pPed->m_pVehicle->m_autoPilot.m_nCruiseSpeed;
                    pPed->m_pVehicle->m_autoPilot.m_nCarDrivingStyle = 2;
                    pPed->m_pVehicle->m_autoPilot.m_TargetEntity = (CEntity*)m_Criminal;
                }
            }
        }
    }

    if (m_Criminal != 0 && m_Criminal->bInVehicle != 0 &&
        m_Criminal->m_pVehicle != 0 && m_Criminal->m_pVehicle->m_nNumPassengers > 0) {
        DirToTarget = PositionRef(m_Criminal->m_pVehicle) - PositionRef(pPed);
        DistToTarget = DirToTarget.Magnitude();
        if (DistToTarget < 60.0f) {
            for (i = 0; i < m_Criminal->m_pVehicle->m_nMaxPassengers; i++) {
                CPed* pPassenger = m_Criminal->m_pVehicle->m_passengers[i];
                if (pPassenger && pPassenger->bInVehicle != 0 &&
                    pPassenger->GetIntelligence()->FindTaskInAnySlot(0x3fe) == 0) {
                    CTask* pTask = new CTaskSimpleGangDriveBy((CEntity*)pPed, 0, 70.0f, 70, 8, 0);
                    pPassenger->GetIntelligence()->GetTaskManager()->SetTask(pTask, 3, 0);
                }
            }
        }
    }
    if (newTaskType != 200) {
        if (m_pSubTask->MakeAbortable(pPed, 1, 0)) {
            pReturnTask = CreateSubTask(newTaskType, pPed, 0);
        }
    }
    return pReturnTask;
}
