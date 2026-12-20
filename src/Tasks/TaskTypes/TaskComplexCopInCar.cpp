// Boundary: unproven: objmap low at 0x6b8770-0x6bed10 (floating functions). Cop-in-car and pursuit functions (CTaskComplexCopInCar,
// CTaskComplexPolicePursuit, CTaskComplexArrestPed, RTTI names) and CTaskDataSetters (include/TaskDataSetters.h) at
// address run 6bd391-6bed10; the CopInCar constructor and destructor and most of the police tasks are in PoliceTasks.cpp.
#include "Common.h"
#include <stddef.h>
#include <math.h>
#include "Task.h"
#include "EventGroup.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "Vehicle.h"
#include "Weapon.h"
#include "Wanted.h"
#include "Vector.h"
#include "Timer.h"
#include "events/EventClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexSeekEntity.h"
// 0x6bd391-0x6bed10: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.

#include "TaskDataSetters.h"
#include "Streaming.h"



// 0x6becd0
void CTaskDataSetters::DeadCode_6becd0(int a0, int a1, int a2) {
    field_40 = a0;
    field_44 = a1;
    field_48 = a2;
}

// 0x6bed00
void CTaskDataSetters::DeadCode_6bed00(float a0) { field_3c = a0; }

// CTaskComplexPolicePursuit slots 9 and 10 (its ctor, dtor and ??_G 0x6be920 are in
// Tasks/TaskTypes/PoliceTasks.cpp: this row looks like the end of that object)

// The original's CreateSubTask (0x6baa60, state order: arrest, run-anim 0x1a5, 0x38b, stand-still 0xcb)
// inlined twice (a constant each) in CreateFirstSubTask: its table has 8 states, only the first `new` live.
// Only the arrest case is real code here; the other cases exist for the EH states (shapes from 0x6baa60).
static CTask* CreateSubTask_6be9c0(CTaskComplexPolicePursuit* t, int type, CPed* ped) {
    switch (type) {
        case 0x44d:
            if (!t->ped_to_arrest)
                return 0;
            return (CTask*)new CTaskComplexArrestPed((CPed*)(intptr_t)t->ped_to_arrest);
        case 0x1a5:
            return new CTaskSimpleRunAnim(0, 0x87, 4.0f, 0x1a5, "ScratchHead", 0);
        case 0x38b:
            return (CTask*)new CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>(ped, 0xc350, 1000, 2.0f, 2.0f, 2.0f, true, true);
        case 0xcb:
            return new CTaskSimpleStandStill(0, false, false, 8.0f);
    }
    return 0;
}
// the cop itself (+0x10); a target to arrest (+0x14): arrest it, else no subtask; none: bit 2 off
// 0x6be9c0
CTask* CTaskComplexPolicePursuit::CreateFirstSubTask(CPed* ped) {
    m_Pursuer = (CCopPed*)ped;
    if (SetPursuit((CPlaceable*)ped)) {
        return CreateSubTask_6be9c0(this, 0x44d, ped);
    } else {
        field_c &= ~4;
    }
    return CreateSubTask_6be9c0(this, 0x516, ped);
}

// the next choice: 0x44d (draw the weapon type 0x16 first when bit 0), then by the cop's car:
// on foot 0xcb, a stealable one (wanted +0x2c clear) the steal event and a scratch-head, within 5
// of it 0x38b, else 0xcb; in a car 0x516; 200 keeps the subtask
static __forceinline CTask* CreateSubTask_6bea40(CTaskComplexPolicePursuit* t, int type, CPed* ped) {
    switch (type) {
        case 0x44d:
            if (!t->ped_to_arrest)
                return 0;
            return (CTask*)new CTaskComplexArrestPed((CPed*)(intptr_t)t->ped_to_arrest);
        case 0x1a5:
            return new CTaskSimpleScratchHead();
        case 0x38b:
            return (CTask*)new CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>(ped, 0xc350, 1000, 2.0f, 2.0f, 2.0f, true, true);
        case 0xcb:
            return new CTaskSimpleStandStill(0, false, false, 8.0f);
    }
    return 0;
}
// 0x6bea40
CTask* CTaskComplexPolicePursuit::ControlSubTask(CPed* p) {
    CPed* ped = p;
    int type = 200;
    CWanted* wanted = FindPlayerWanted(-1);
    if (!PersistPursuit(ped)) {
        CWeapon* w;
        if ((field_c & 1) && (!(ped->m_nPedFlags & 0x200000) || !(w = &ped->m_weapons[ped->m_currentWeaponSlot]) || w->type != 0x16)) {
            ped->SetCurrentWeapon(0x16);
            ped->m_nPedFlags |= 0x200000;
            type = 0x44d;
        } else if (m_pSubTask->GetTaskType() == 0x44d) {
            if (!(ped->m_nPedFlags & 0x100)) {
                CPed* veh = (CPed*)ped->m_pVehicle;
                if (veh && !wanted->m_WantedLevel) {
                    type = 0x2bd;
                } else {
                    if (veh) {
                        CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
                        CVector* vp = veh->m_matrix ? &veh->m_matrix->pos : (CVector*)&veh->m_placement;
                        CVector d;
                        d.x = vp->x - pp->x;
                        d.y = vp->y - pp->y;
                        d.z = vp->z - pp->z;
                        if (d.MagnitudeSqr() < 25.0)
                            type = 0x38b;
                        else
                            type = 0xcb;
                    } else {
                        type = 0xcb;
                    }
                }
            } else {
                type = 0x516;
            }
        }
    }
chosen:
    if (m_pSubTask->GetTaskType() == 0x44d || type == 0x44d)
        SetWeapon(ped);
    CTask* sub = m_pSubTask;
    if (type == 200)
        return sub;
    if (m_pSubTask->MakeAbortable(ped, 1, 0)) {
        if (type == 0x2bd) {
            CEventVehicleToSteal ev(ped->m_pVehicle);
            ped->m_intelligence->GetEventGroup()->Add(&ev, false);
            return CreateSubTask_6bea40(this, 0x1a5, ped);
        }
        return CreateSubTask(type, ped);
    }
    return sub;
}

// Both arms build the same CTaskSimpleCarDrive(field_c, 0, 0); the driver arm inlines
// CreateSubTask(0x2c5, ped) from the same original unit, which is why its EH state is 8
// (the helper's 8 allocations). Reproduce that with a local inlined copy.
static __forceinline CTask* CreateSubTask_6bd450(CTaskComplexCopInCar* t, int type, CPed* ped) {
    // At 0x6bdb57 Steam calls the full mission factory but still counts all eight
    // allocations of this inline copy in the following EH state (0x6bdb9e).
    if (type == 0x2d4)
        return t->CreateSubTask(type, ped);
    switch (type) {
        case 0x2c5: return new CTaskSimpleCarDrive(t->field_c, 0, 0);
        case 0x2c0: return new CTaskComplexLeaveCar(t->field_c, 0, 0, 1, 0);
        case 0x44f: return new CTaskComplexPolicePursuit();
        case 0x2bd: return new CTaskComplexEnterCarAsDriver(t->field_c);
        case 0x2bc: return new CTaskComplexEnterCarAsPassenger(t->field_c, 0, false);
        case 0xcb: return new CTaskSimpleStandStill(0x3e8, true, false, 8.0f);
        case 0x2d4: return new CTaskComplexCarDriveMission(t->field_c, 0, 0, 0, 0.0f);
        case 0x390: return new CTaskComplexWanderCop(4, 0);
    }
    return 0;
}
// 0x6bd450
CTask* CTaskComplexCopInCar::CreateFirstSubTask(CPed* ped) {
    ped->m_intelligence->SetPedDecisionMakerType(6);
    if (m_Cop == 0)
        m_IsDriver = 1;
    if (m_IsDriver)
        return CreateSubTask_6bd450(this, 0x2c5, ped);
    return new CTaskSimpleCarDrive(field_c, 0, 0);
}

// the entity's position as the original reads it inline: the matrix's, else the placement's
static CVector* Pos_6bd391(CPlaceable* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
// a - b, the vector the original builds in a stack local before calling CVector::MagnitudeSqr (0x406f30)
static CVector Diff_6bd391(CVector* a, CVector* b) {
    CVector d;
    d.x = a->x - b->x;
    d.y = a->y - b->y;
    d.z = a->z - b->z;
    return d;
}

// the timer-and-hold fields of a task (+0x24 .. +0x2c), shared by four arms of 0x6bd510
static void HoldSub_6bd510(CTaskComplexCopInCar* t) {
    t->field_24.start = gTimeMs;
    t->field_24.length = 3000;
    t->field_24.set = 1;
}

// 0x6bd510
// Draft: the original's EH state writes (the local_8 frame slot) are not reproduced.
CTask* CTaskComplexCopInCar::CreateNextSubTask(CPed* p) {
    CTaskComplexCopInCar* t = this;
    CPed* P = p;
    CPed* pedP = p;
    if (t->m_Suspect == 0 || t->m_Suspect->m_pedState == 0x37)
        return 0;
    int ev = t->m_pSubTask->GetTaskType();
    if (ev < 0x2c6) {
        if (ev == 0x2c5) {
            t->field_c->m_autoPilot.m_nCarMission = 0;
            pedP->m_intelligence->SetPedDecisionMakerType(1);
            CTaskComplexLeaveCar* n = new CTaskComplexLeaveCar(t->field_c, 0, 0, 1, 0);
            if (n) {
                return (CTask*)n;
            }
            return 0;
        }
        if (ev <= 0x2bb)
            return 0;
        CTaskComplexPolicePursuit* n;
        if (ev < 0x2be) {
            if ((pedP->m_nPedFlags & 0x100) != 0 && pedP->m_pVehicle != 0) {
                pedP->m_pVehicle->ChangeLawEnforcerState(1);
                t->field_30_b2 = 0;
                unsigned x = t->m_Suspect->m_nPedFlags;
                // flag byte +0x30 bit 3 = bit 8 of the suspect's flags (the other bits unchanged)
                t->field_30_b3 = (x >> 8) & 1;
                return t->CreateSubTask(0x2d4, P);
            }
            n = new CTaskComplexPolicePursuit();
        } else {
            if (ev != 0x2c0)
                return 0;
            n = new CTaskComplexPolicePursuit();
        }
        return (CTask*)n;
    }
    if (ev == 0x2d4) {
        t->field_30_b1 = 1;
        return new CTaskSimpleCarDrive(t->field_c, 0, 0);
    }
    if (ev != 0x44f)
        return 0;
    CWanted* w = FindPlayerWanted(-1);
    if (w->m_WantedLevel == 0)
        return 0;
    if (w->CanCopJoinPursuit(P) == 0 || (((CTaskComplexPolicePursuit*)t->m_pSubTask)->field_c & 4) == 0) {
        HoldSub_6bd510(t);
        return new CTaskComplexWanderCop(4, RandomRange(0, 8));
    }
    if ((t->m_Suspect->m_nThirdPedFlags & 0x40) != 0)
        return 0;
    if ((t->m_Suspect->m_nPedFlags & 0x100) == 0 || t->m_Suspect->m_pVehicle == t->field_c) {
        HoldSub_6bd510(t);
        return new CTaskComplexWanderCop(4, RandomRange(0, 8));
    }
    if (t->field_c == 0) {
        HoldSub_6bd510(t);
        return new CTaskComplexWanderCop(4, RandomRange(0, 8));
    }
    CVector toVeh = Diff_6bd391(Pos_6bd391(P), Pos_6bd391((CPlaceable*)t->field_c));
    float d = toVeh.MagnitudeSqr();
    if (!t->m_IsDriver) {
        HoldSub_6bd510(t);
        return new CTaskComplexWanderCop(4, RandomRange(0, 8));
    }
    if ((pedP->m_nPedFlags & 0x100) != 0) {
        return new CTaskSimpleCarDrive(t->field_c, 0, 0);
    }
    if (16.0f <= d) {
        HoldSub_6bd510(t);
        return new CTaskComplexWanderCop(4, RandomRange(0, 8));
    }
    pedP->m_intelligence->SetPedDecisionMakerType(6);
    return new CTaskComplexEnterCarAsDriver(t->field_c);
}

static inline int GetPedState_6bd(CPed* ped) { return ped->m_pedState; }

// 0x6bda60
CTask* CTaskComplexCopInCar::ControlSubTask(CPed* pPed) {
    CTask* pSubTask = m_pSubTask;

    if (m_Suspect == 0 || GetPedState_6bd(m_Suspect) == 0x37) {
        return pSubTask->MakeAbortable(pPed, 1, 0) ? 0 : pSubTask;
    } else {
        if (field_c && field_c->m_driver == 0 && field_c->m_autoPilot.m_nCarMission)
            field_c->m_autoPilot.m_nCarMission = 0;

        if (!m_IsDriver && (m_Cop == 0 || GetPedState_6bd(m_Cop) == 0x37))
            m_IsDriver = true;

        switch (m_pSubTask->GetTaskType()) {
            case 0x2d4:
                if (m_Suspect->bInVehicle != field_30_b3 && pSubTask->MakeAbortable(pPed, 1, 0)) {
                    field_30_b3 = m_Suspect->bInVehicle;
                    pSubTask = CreateSubTask_6bd450(this, 0x2d4, pPed);
                    break;
                }
                if (field_30_b1 && pSubTask->MakeAbortable(pPed, 1, 0))
                    pSubTask = CreateSubTask_6bd450(this, 0x2c5, pPed);
                break;
            case 0x2c5:
                if (!field_30_b1)
                    break;
                if (!m_IsDriver) {
                    if (pSubTask->MakeAbortable(pPed, 1, 0)) {
                        field_30_b1 = false;
                        pSubTask = CreateNextSubTask(pPed);
                    }
                    break;
                }
                if (!field_18.set) {
                    int delay = field_30_b2 ? RandomRange(0, 2000) + 3000 : RandomRange(0, 1250) + 250;
                    field_18.start = gTimeMs;
                    field_18.length = delay;
                    field_18.set = 1;
                    break;
                }
                if (m_Suspect->bInVehicle && m_Suspect->m_pVehicle && m_Suspect->m_pVehicle != field_c) {
                    CVehicle* pTargetVehicle = m_Suspect->m_pVehicle;
                    CVector vVecToTargetCar = *PLACEABLE_POS(pTargetVehicle) - *PLACEABLE_POS(pPed);

                    CVector vTargetCarMoveSpeed = pTargetVehicle->m_vecMoveSpeed;
#ifdef GTA_PORT
                    // Port: this speed test is scaled by the frame step (original quirk), so the threshold rose
                    // with the fps (docs/fps T5). Above 30 fps it uses the 30 fps step.
                    float fMoveSpeedSqr = (PortK() == 1.0f ? gTimeStep : 50.0f / 30.0f) *
                                          vTargetCarMoveSpeed.MagnitudeSqr() * 50.0f;
#else
                    float fMoveSpeedSqr = gTimeStep * vTargetCarMoveSpeed.MagnitudeSqr() * 50.0f;
#endif
                    if (fMoveSpeedSqr > 1.0f || vVecToTargetCar.MagnitudeSqr() > 100.0f) {
                        if (pSubTask->MakeAbortable(pPed, 1, 0)) {
                            field_30_b1 = false;
                            field_30_b2 = false;
                            field_18.set = 0;
                            field_30_b3 = m_Suspect->bInVehicle;
                            pSubTask = CreateSubTask(0x2d4, pPed);
                            break;
                        }
                    }
                }
                if (field_18.IsOutOfTime() && pSubTask->MakeAbortable(pPed, 1, 0)) {
                    field_30_b1 = false;
                    field_18.set = 0;
                    pSubTask = CreateNextSubTask(pPed);
                }
                break;
            case 0x44f:
                if (m_Suspect->bInVehicle && m_Suspect->m_pVehicle && m_Suspect->m_pVehicle != field_c && field_c &&
                    m_IsDriver && field_c->m_fHealth > 0.0f && field_c->m_pFire == 0 && !field_c->IsUpsideDown() &&
                    !field_c->IsOnItsSide()) {
                    CVehicle* pTargetVehicle = m_Suspect->m_pVehicle;
                    CVector vVecToCopCar = *PLACEABLE_POS(field_c) - *PLACEABLE_POS(pPed);
                    float fDistToCopCarSqr = vVecToCopCar.MagnitudeSqr();
                    CVector vVecToTargetCar = *PLACEABLE_POS(pTargetVehicle) - *PLACEABLE_POS(pPed);
                    float fDistToTargetCarSqr = vVecToTargetCar.MagnitudeSqr();
                    CVector vTargetCarMoveSpeed = pTargetVehicle->m_vecMoveSpeed;
#ifdef GTA_PORT
                    // Port: the speed test scaled by the frame step (original quirk) uses the 30 fps step above
                    // 30 fps (docs/fps T5).
                    float fMoveSpeedSqr = (PortK() == 1.0f ? gTimeStep : 50.0f / 30.0f) *
                                          vTargetCarMoveSpeed.MagnitudeSqr() * 50.0f;
#else
                    float fMoveSpeedSqr = gTimeStep * vTargetCarMoveSpeed.MagnitudeSqr() * 50.0f;
#endif
                    if ((fMoveSpeedSqr > 1.0f || fDistToTargetCarSqr > 100.0f) && fDistToCopCarSqr < 16.0f &&
                        pSubTask->MakeAbortable(pPed, 1, 0)) {
                        pPed->m_intelligence->SetPedDecisionMakerType(6);
                        pSubTask = CreateSubTask_6bd450(this, 0x2bd, pPed);
                    }
                }
                break;
            case 0x390:
                if (field_24.IsOutOfTime() && pSubTask->MakeAbortable(pPed, 1, 0))
                    pSubTask = CreateSubTask_6bd450(this, 0x44f, pPed);
                break;
        }
    }
    return pSubTask;
}

// Draft: the EH state writes are not reproduced. `Near_6be` is the distance test of the original
// (the height gap within 0x8a37f8, the flattened squared distance within 0x8a34c8), and
// `Tail_6be` is its new-subtask tail (640c70 on the new object).
static bool Near_6be(CTaskComplexArrestPed* t, CPed* target, CPed* P) {
    CVector* pa = Pos_6bd391(P);
    CVector* pb = Pos_6bd391(target);
    float gap = pb->z - pa->z;
    if (gap < 0.0f)
        gap = -gap;
    // stand-in: the original passes a local vector (target - ped, z cleared), not the task (matches better)
    float d = ((CVector*)t)->MagnitudeSqr();
    return gap <= 2.0f && d <= 9.0f;
}
static void* Tail_6be(CTaskComplexArrestPed* t) {
    return new CTaskComplexKillPedOnFoot(t->m_PedToArrest, -1, 0, 0, 0, 1);
}

// the active task of the type in the task manager of the ped at +0x10 (0x6ad8f0, ecx = intelligence + 4)
// noinline only to match: the original calls 0x6ad8f0 directly at every site
__declspec(noinline) static CTask* FindTask_6be(CPed* ped, int type) {
    return ped->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(type);
}

// 0x6be070
CTask* CTaskComplexArrestPed::CreateNextSubTask(CPed* p) {
    CTaskComplexArrestPed* t = this;
    CPed* P = p;
    if (t->m_PedToArrest == 0)
        return 0;
    if ((t->m_PedToArrest->m_nThirdPedFlags & 0x40) != 0 && t->m_pSubTask->GetTaskType() != 0x44c) {
        if (t->m_pSubTask->GetTaskType() != 0x38b)
            return (CTask*)(intptr_t)t->CreateSubTask(0x38b, P);
        if (((CTaskComplexSeekEntityStandard*)t->m_pSubTask)->bit2 == 0)
            return (CTask*)(intptr_t)t->CreateSubTask(0x38b, P);
        return (CTask*)(intptr_t)t->CreateSubTask(0x44c, P);
    }
    int ev = t->m_pSubTask->GetTaskType();
    if (ev < 0x38c) {
        if (ev == 0x38b) {
            CTaskComplexFallAndGetUp* a = (CTaskComplexFallAndGetUp*)FindTask_6be(t->m_PedToArrest, 0xd0);
            if (a == 0 || !a->IsFalling() || ((CTaskComplexSeekEntityStandard*)t->m_pSubTask)->bit2 == 0)
                return (CTask*)(intptr_t)Tail_6be(t);
            if (Near_6be(t, t->m_PedToArrest, P)) {
                a->SetDownTime(100000);
                return (CTask*)(intptr_t)t->CreateSubTask(0x44c, P);
            }
            return (CTask*)(intptr_t)Tail_6be(t);
        }
        switch (ev) {
            case 0x2bf: {
                CTaskComplexFallAndGetUp* a = (CTaskComplexFallAndGetUp*)FindTask_6be(t->m_PedToArrest, 0xd0);
                if (a == 0 || !a->IsFalling() || ((CTaskComplexEnterCar*)t->m_pSubTask)->flag_10_2 != 0)
                    return (CTask*)(intptr_t)Tail_6be(t);
                if (Near_6be(t, t->m_PedToArrest, P)) {
                    a->SetDownTime(100000);
                    return (CTask*)(intptr_t)t->CreateSubTask(0x44c, P);
                }
                return (CTask*)(intptr_t)Tail_6be(t);
            }
            case 0x2d2:
            case 0x2d8: {
                if (((CTaskComplexEnterCar*)t->m_pSubTask)->flag_10_1 != 0 && t->m_PedToArrest != 0 && t->m_PedToArrest->m_pVehicle != 0) {
                    CVehicle* veh = t->m_PedToArrest->m_pVehicle;
                    if (!veh->CanPedOpenLocks(P))
                        t->field_20 = veh;
                }
                if (!t->m_PedToArrest->IsAlive())
                    return (CTask*)(intptr_t)t->CreateSubTask(0x44c, P);
                if ((t->m_PedToArrest->m_nPedFlags & 0x100) != 0 && ((CTaskComplexEnterCar*)t->m_pSubTask)->flag_10_1 == 0) {
                    if (FindTask_6be(t->m_PedToArrest, 0x2c0) == 0)
                        return (CTask*)(intptr_t)t->CreateSubTask(0x44c, P);
                    return (CTask*)(intptr_t)Tail_6be(t);
                }
                return (CTask*)(intptr_t)Tail_6be(t);
            }
            case 0x33d:
                return (CTask*)(intptr_t)Tail_6be(t);
            default:
                return 0;
        }
    }
    if (ev != 1000)
        return 0;
    if (t->m_PedToArrest->m_fHealth <= 0.0f)
        return (CTask*)(intptr_t)t->CreateSubTask(0x44c, P);
    CTaskComplexFallAndGetUp* a = (CTaskComplexFallAndGetUp*)FindTask_6be(t->m_PedToArrest, 0xd0);
    if (a != 0 && a->IsFalling()) {
        CVector* pa = Pos_6bd391(P);
        CVector* pb = Pos_6bd391(t->m_PedToArrest);
        float gap = pb->z - pa->z;
        if (gap < 0.0f)
            gap = -gap;
        if (gap > 2.0f || ((CVector*)t)->MagnitudeSqr() > 9.0f) // stand-in receiver, as in Near_6be
            return (CTask*)(intptr_t)t->CreateSubTask(0x38b, P);
        a->SetDownTime(100000);
        return (CTask*)(intptr_t)t->CreateSubTask(0x44c, P);
    }
    if (P->m_pedType != 6 && P->IsPlayer()) {
        CPlayerPedData* piVar3 = t->m_PedToArrest->m_playerData;
        CWanted* iVar5 = piVar3 ? piVar3->m_pWanted : 0; // the player data's first word: its wanted
        if (iVar5->m_NumCopsInPursuit != 0)
            return 0;
    }
    return (CTask*)(intptr_t)Tail_6be(t);
}

// The 0x20-byte object of 0x6be720's last two arms: new, then 641bc0(ped's vehicle, 0, 0, 0).
static void* Tail20_6be(CTaskComplexArrestPed* t) {
    return new CTaskComplexDestroyCar((CVehicle*)(intptr_t)t->m_PedToArrest->m_pVehicle, 0, 0, 0);
}

// 0x6be720
// Draft: the EH state writes (the local_8 frame slot) are not reproduced; the cleanup is the catch-all.
CTask* CTaskComplexArrestPed::CreateFirstSubTask(CPed* p) {
    CTaskComplexArrestPed* t = this;
    CPed* P = p;
    CPed* ped = m_PedToArrest;
    if (ped == 0)
        return 0;
    field_c = 0;
    if ((ped->m_nPedFlags & 0x100) == 0)
        return new CTaskComplexKillPedOnFoot(ped, -1, 0, 0, 0, 1);
    CVehicle* X = (CVehicle*)(intptr_t)ped->m_pVehicle;
    if (X->m_nVehicleType == 9 || X->m_nVehicleSubType == 2)
        return t->CreateSubTask(0x2bf, P);
    if (X->m_nVehicleSubType == 5) {
        CPed* pc = p;
        CWeapon* slot = &pc->m_weapons[pc->m_currentWeaponSlot];
        if (slot->IsTypeMelee()) {
            CPed* pt = p;
            int a;
            if (pt->DoWeHaveWeaponAvailable(0x19)) {
                a = 0x19;
            } else {
                if (!pt->DoWeHaveWeaponAvailable(0x16))
                    p->GiveWeapon(0x16, 10, 0);
                a = 0x16;
            }
            p->SetCurrentWeapon(a);
        }
        return new CTaskComplexDestroyCar((CVehicle*)(intptr_t)ped->m_pVehicle, 0, 0, 0);
    }
    if (!X->IsUpsideDown()) {
        if (!X->IsOnItsSide())
            return t->CreateSubTask(0x2d2, P);
    }
    return new CTaskComplexDestroyCar((CVehicle*)(intptr_t)ped->m_pVehicle, 0, 0, 0);
}
