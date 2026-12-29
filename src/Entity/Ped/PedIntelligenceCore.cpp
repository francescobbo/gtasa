// Boundary: unproven: objmap low confidence (one object 0x61aec0-0x624ec0 per objmap); address run, named by dominant class
#define CEVENT_EDITABLE_DTOR_OUT_OF_LINE // 0x61cbc0 calls 0x4b3c80 after each event
#define CEVENT_DTOR_OUT_OF_LINE     // the original calls the CEvent dtor (0x4b3770) from these
#define CEVENTESCALATOR_CTOR_INLINE // the original inlines the CEventEscalator ctor into Clone
#define CEVENT_CTOR_OUT_OF_LINE     // the original calls the CEvent ctor (0x4b3720) in CEventEscalator::Clone
#include "Ped.h"
#include <float.h>
#include "ColPoint.h"
#include "Maths.h"
#include "PedGroup.h"
#include "Clothes.h"
#include "Common.h"
#include <new>
#include "AnimBlendAggregate.h"
#include "DamageCalc.h"
#include "AttractorScanner.h"
#include "EntityScanner.h"
#include "Vehicle.h"
#include "Object.h"
#include "IkMgr.h"
#include "Fx.h"
#include "PedAttractorManager.h"
#include "EventHandler.h"
#include "TaskManager.h"
#include "EventGroup.h"
#include "Event.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include "PedIntelligence.h"
#include "tasks/TaskSimpleClasses.h"
#include "FireMgr.h"
#include "events/EventClasses.h"
#include "Task.h"
#include "Timer.h"
#include "DecisionMakers.h"
#include "RwCamera.h"
#include "Pool.h"
#include "Bike.h"
#include "tasks/TaskComplexClasses.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "InterestingEvents.h"
#include "LoadMonitor.h"
#include "Sector.h"
#include "Scripted2dEffects.h"
#include "AnimBlock.h"
#include "DataGlobalsC.h"
#include "Pools.h"
#include "DecisionChoice.h"
#include "Camera.h"
#include "Cam.h"
#include "rw_api.h"
#include "World.h"
#include "events/EventGlobalGroup.h"
#include "PedPopulation.h"
#include "PedScriptedTaskRecord.h"
#include "PedTypes.h"
#include "RwHelpers.h"
#include "Streaming.h"
#include "PedIntelligenceCore.h"
#include "PedScanners.h"
// Prototypes and externs used by this unit.
// 0x61bb76-0x622500: trivial functions.
// Placeholder names (Func_<addr>, field_<off>) wherever no evidence names them.

// the IK manager at 0xca21e0 (class in Ragdoll/IkMgr.cpp)
// behavioural: a timer at now + random 0..3000 ms, the rest cleared
// ---- collision events (0x620a50)
float gHardHitSoundImpact = 3.0f;                                                                        // 0x9459b0
float gMinHitSoundImpact = 1.0f;                                                                        // 0x9459b4
float gMinTurnSpeedForHitSound = 0.04f;                                                                       // 0x9459b8
float gImpactScale = 10.0f;                                                                       // 0x9459bc
float gPlayerImpactLimit = 2.0f;                                                                        // 0x9459c0
float gPedImpactLimit = 1.0f;                                                                        // 0x9459c4
unsigned gLastHitSoundTime;                                                                            // 0xc97fe0 last rumble times
unsigned gLastTurningHitSoundTime;                                                                            // 0xc97fe4 last rumble times

// the scanner's 16 entities and its closest one released
// These event destructors inline here, down to the call to ~CEventEditableResponse.
#ifndef GTA_PORT // the port keeps one body: EventPedReactionOverrides.cpp
inline CEventHealthLow::~CEventHealthLow() {}
#endif
#ifndef GTA_PORT // the port keeps one body: EventPedReactionOverrides.cpp
inline CEventHealthReallyLow::~CEventHealthReallyLow() {}
#endif
#ifndef GTA_PORT // the port keeps one body: EventPedReactionOverrides.cpp
inline CEventLowAngerAtPlayer::~CEventLowAngerAtPlayer() {}
#endif
#ifndef GTA_PORT // the port keeps one body: EventPedReactionOverrides.cpp
inline CEventHighAngerAtPlayer::~CEventHighAngerAtPlayer() {}
#endif

// 0x61cbc0
void CMentalState::Process(CPed* ped) {
    health = (unsigned char)(int)ped->m_fHealth;
    if (ped->m_nPedFlags & 0x100) {
        if (CEntity* veh = ((CEntity*)ped->m_pVehicle))
            vehHealth = (unsigned char)(int)((CVehicle*)veh)->m_fHealth;
    }
    if (!(ped->m_nPedFlags & 0x100)) {
        if (lastHealth >= 50) {
            if (health < 10) {
                CEventHealthReallyLow ev;
                ped->GetIntelligence()->GetEventGroup()->Add(&ev, 0);
            } else if (health < 50) {
                CEventHealthLow ev;
                ped->GetIntelligence()->GetEventGroup()->Add(&ev, 0);
            }
        } else if (lastHealth >= 10 && health < 10) {
            CEventHealthReallyLow ev;
            ped->GetIntelligence()->GetEventGroup()->Add(&ev, 0);
        }
    } else if (lastVehHealth >= 600) { // sic: Steam compares byte health against 600 and 300
        if (vehHealth < 300) {
            CEventHealthReallyLow ev;
            ped->GetIntelligence()->GetEventGroup()->Add(&ev, 0);
        } else if (vehHealth < 600) {
            CEventHealthLow ev;
            ped->GetIntelligence()->GetEventGroup()->Add(&ev, 0);
        }
    } else if (lastVehHealth >= 300 && vehHealth < 300) {
        CEventHealthReallyLow ev;
        ped->GetIntelligence()->GetEventGroup()->Add(&ev, 0);
    }
    if (lastAnger <= 3) {
        if (anger > 6) {
            CEventHighAngerAtPlayer ev;
            ped->GetIntelligence()->GetEventGroup()->Add(&ev, 0);
        } else if (anger > 3) {
            CEventLowAngerAtPlayer ev;
            ped->GetIntelligence()->GetEventGroup()->Add(&ev, 0);
        }
    } else if (lastAnger <= 6 && anger > 6) {
        CEventHighAngerAtPlayer ev;
        ped->GetIntelligence()->GetEventGroup()->Add(&ev, 0);
    }
    lastHealth = health;
    lastVehHealth = vehHealth;
    lastAnger = anger;
}

// 0x61ce70
void CPedIntelligence::SetPedDecisionMakerType(int type) {
    if (!m_nDecisionMakerType) {
        m_nDecisionMakerTypeInGroup = type;
    } else {
        if (!type) {
            m_nDecisionMakerTypeInGroup = m_nDecisionMakerType;
            m_nDecisionMakerType = type;
        } else {
            m_nDecisionMakerType = type;
        }
    }
    if (m_nDecisionMakerType == 7) {
        m_nDmNumPedsToScan = 15;
        m_fDmRadius = 5.0f;
    }
}

// 0x61ced0
void CPedIntelligence::SetPedDecisionMakerTypeInGroup(int type) { m_nDecisionMakerTypeInGroup = type; }

// 0x61cee0
void CPedIntelligence::RestorePedDecisionMakerType() {
    if (!m_nDecisionMakerType) {
        m_nDecisionMakerType = m_nDecisionMakerTypeInGroup;
        return;
    }
}

// 0x61cf00
void CPedIntelligence::SetHearingRange(float range) { m_fHearingRange = range; }

// 0x61cf10
void CPedIntelligence::SetSeeingRange(float range) { m_fSeeingRange = range; }


// 0x61d070
bool CPedIntelligence::FindRespectedFriendInInformRange() {
    int hated = m_pPed->m_acquaintance.GetAcquaintances(0);
    CPed** peds = (CPed**)m_pedScanner.m_apEntities;
    int i = 0;
    do {
        if (i >= m_nDmNumPedsToScan)
            break;
        CPed* o = peds[i];
        i++;
        if (o && (hated & GetPedTypeBit(o->m_pedType))) {
            CVector* op = o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
            CPed* me = m_pPed;
            CVector* mp = me->m_matrix ? &me->m_matrix->pos : (CVector*)&me->m_placement;
            CVector d = *mp - *op;
            float d2 = d.MagnitudeSqr();
            float r2 = m_fDmRadius * m_fDmRadius;
            if (d2 < r2)
                return true;
        }
    } while (i < 16);
    return false;
}

// 0x61d150
bool CPedIntelligence::IsRespondingToEvent(int type) { return GetEventHandler()->history.HasEventOfType(type); }

// 0x61d160
void CPedIntelligence::AddTaskPhysResponse(CTask* t, int a) { (&m_TaskMgr)->SetTask(t, 0, a); }

// 0x61d180
void CPedIntelligence::AddTaskEventResponseTemp(CTask* t, int a) { (&m_TaskMgr)->SetTask(t, 1, a); }

// 0x61d1a0
void CPedIntelligence::AddTaskEventResponseNonTemp(CTask* t, int a) { (&m_TaskMgr)->SetTask(t, 2, a); }

// for a non-player group member the group gets it (and t is deleted), else a CEventScriptCommand
// (3, t, b) into the event group

// 0x61d1c0
void CPedIntelligence::AddTaskPrimaryMaybeInGroup(CTask* t, bool b) {
    CPedGroup* g = FindPedGroupOf(m_pPed);
    if (!m_pPed->IsPlayer() && g) {
        g->intel.SetScriptCommandTask(m_pPed, t);
        delete t;
        return;
    }
    CEventScriptCommand ev(3, t, b);
    GetEventGroup()->Add(&ev, 0);
}

// 0x61d280
CTask* CPedIntelligence::FindTaskInAnySlot(int type) {
    CTaskManager* tm = (&m_TaskMgr);
    CTask* t = tm->FindTaskByTypeInSlot(4, type);
    // the original's fallback chain is the nested form (one je per slot, a last test with an empty jne)
    if (!t) {
        t = tm->FindTaskByTypeInSlot(3, type);
        if (!t) {
            t = tm->FindTaskByTypeInSlot(1, type);
            if (!t) {
                t = tm->FindTaskByTypeInSlot(2, type);
                if (!t)
                    return t;
            }
        }
    }
    return t;
}

// 0x61d2d0
CTask* CPedIntelligence::GetTaskFighting() {
    CTaskManager* tm = (&m_TaskMgr);
    if (tm->GetTaskSecondary(0) && tm->GetTaskSecondary(0)->GetTaskType() == 0x3f8)
        return tm->GetTaskSecondary(0);
    return 0;
}

// 0x61d310
CTask* CPedIntelligence::GetTaskUseGun() {
    CTaskManager* tm = (&m_TaskMgr);
    if (tm->GetTaskSecondary(0) && tm->GetTaskSecondary(0)->GetTaskType() == 0x3f9)
        return tm->GetTaskSecondary(0);
    return 0;
}

// 0x61d390
CTask* CPedIntelligence::GetTaskHold(char a) {
    CTaskManager* tm = (&m_TaskMgr);
    if (tm->GetTaskSecondary(4) && tm->GetTaskSecondary(4)->GetTaskType() == 0x133)
        return tm->GetTaskSecondary(4);
    if (!a) {
        CTask* t = tm->GetSimplestActiveTask();
        if (t && (t->GetTaskType() == 0x134 || t->GetTaskType() == 0x135))
            return t;
    }
    return 0;
}

// 0x61d410
CTask* CPedIntelligence::GetTaskSwim() {
    CTask* t = (&m_TaskMgr)->GetSimplestActiveTask();
    if (t && t->GetTaskType() == 0x518)
        return t;
    return 0;
}

// 0x61d440
CTask* CPedIntelligence::GetTaskDuck(char a) {
    CTaskManager* tm = (&m_TaskMgr);
    if (tm->GetTaskSecondary(1) && tm->GetTaskSecondary(1)->GetTaskType() == 0x19f)
        return tm->GetTaskSecondary(1);
    if (!a) {
        CTask* t = tm->GetSimplestActiveTask();
        if (t && t->GetTaskType() == 0x19f)
            return t;
    }
    return 0;
}

// 0x61d4b0
CTask* CPedIntelligence::GetTaskJetPack() {
    if (m_pPed->IsPlayer()) {
        CTask* t = (&m_TaskMgr)->GetSimplestActiveTask();
        if (t && t->GetTaskType() == 0x517)
            return t;
    }
    return 0;
}

// 0x61d4f0
CTask* CPedIntelligence::GetTaskInAir() {
    CTask* t = (&m_TaskMgr)->GetSimplestActiveTask();
    if (t && t->GetTaskType() == 0xf1)
        return t;
    return 0;
}

// 0x61d520
CTask* CPedIntelligence::GetTaskClimb() {
    CTask* t = (&m_TaskMgr)->GetSimplestActiveTask();
    if (t && t->GetTaskType() == 0xfe)
        return t;
    return 0;
}

// 0x61d550
bool CPedIntelligence::GetUsingParachute() {
    CPed* p = m_pPed;
    if (p->m_weapons[p->m_currentWeaponSlot].type == 0x2e && !(p->m_nPedFlags & 1) && !(p->m_physicalFlags & 0x100)) {
        for (CAnimBlendAssociation* a = FirstAssocWithFlag(p->m_rwObject, 0x10); a; a = GetNextAnim(a)) {
            char* name = gAnimBlocks[a->hier->block].name;
            if (!_stricmp(name, "parachute"))
                return true;
        }
    }
    return false;
}

// primary: a script command (3) for a car drive (0x60, or the timed one 0x70 while the attack slot
// task is 0x2c5) in a vehicle, else a stand-still (8 s), unless one is queued; then events and tasks
// are processed and 0x624f50; secondary: every secondary task but slot 3 aborted (urgently, else
// asked to)

// 0x61d810
void CPedIntelligence::ClearTasks(bool primary, bool secondary) {
    if (primary) {
        CPed* ped = m_pPed;
        CEventGroup* events = GetEventGroup();
        if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle) {
            if (!events->HasScriptCommandOfTaskType(0x2c5)) {
                // the event is written out per branch, as in the original
                if (this->m_TaskMgr.primary[4]->GetTaskType() == 0x2c5) {
                    CTask* t = new CTaskSimpleCarDriveTimed(m_pPed->m_pVehicle, 0);
                    CEventScriptCommand ev(3, t, false);
                    events->Add(&ev, 0);
                } else {
                    CTask* t = new CTaskSimpleCarDrive(m_pPed->m_pVehicle, 0, 0);
                    CEventScriptCommand ev(3, t, false);
                    events->Add(&ev, 0);
                }
            }
        } else if (!events->HasScriptCommandOfTaskType(0xcb)) {
            CTask* t = new CTaskSimpleStandStill(0, false, false, 8.0f);
            CEventScriptCommand ev(3, t, false);
            events->Add(&ev, 0);
        }
        GetEventHandler()->HandleEvents();
        (&m_TaskMgr)->ManageTasks();
        ProcessScriptedTaskRecords();
    }
    if (secondary) {
        CTaskManager* tm = &m_TaskMgr;
        for (int i = 0; i < 6; i++) {
            if (i == 3)
                continue;
            CTask* t = tm->GetTaskSecondary(i);
            if (!t)
                continue;
            if (t->MakeAbortable(m_pPed, 1, 0))
                tm->SetTaskSecondary(0, i);
            else
                t->MakeAbortable(m_pPed, 0, 0);
        }
    }
}

// drops every task and event at once, keeping a group-response primary task (0xf3, handed back
// through the group's default tasks when in a non-player group), the attack secondary (0x133; an
// object target keeps its +0x13c and flag 0x80) and secondary 0x131; with setDefault the default
// task (player on foot, a stand-still for mission peds, else the ped type's wander)

// 0x61da30
void CPedIntelligence::FlushImmediately(bool setDefault) {
    CTaskManager* tm = &m_TaskMgr;
    CTask* group = 0;
    CTask* t = this->m_TaskMgr.primary[3];
    if (t && t->GetTaskType() == 0xf3)
        group = t->Clone();
    CTask* attack = 0;
    t = tm->GetTaskSecondary(4) && tm->GetTaskSecondary(4)->GetTaskType() == 0x133 ? tm->GetTaskSecondary(4) : 0;
    int saved = -1;
    unsigned char flag;
    if (t && t->GetTaskType() == 0x133) {
        CEntity* target = ((CTaskSimpleHoldEntity*)t)->m_pEntityToHold; // type 0x133
        if (target) {
            if ((target->m_typeStatus & 7) == 4) {
                saved = ((CObject*)target)->m_objectType;
                flag = (target->m_flags >> 7) & 1;
            }
            attack = t->Clone();
        }
    }
    t = tm->GetTaskSecondary(3);
    CTask* sec3 = 0;
    if (t && t->GetTaskType() == 0x131)
        sec3 = t->Clone();
    GetEventGroup()->Flush(true);
    GetEventHandler()->FlushImmediately();
    tm->FlushImmediately();
    ProcessScriptedTaskRecords();
    CPed* ped = m_pPed;
    if (group) {
        CPedGroup* g = FindPedGroupOf(ped);
        if (g && !ped->IsPlayer()) {
            g->intel.ComputeDefaultTasks(ped);
            tm->SetTask(group, 3, 0);
        } else
            delete group;
    }
    if (attack) {
        if (saved != -1) {
            CEntity* target = ((CTaskSimpleHoldEntity*)attack)->m_pEntityToHold; // type 0x133
            ((CObject*)target)->m_objectType = (unsigned char)saved;
            target->m_flags ^= ((unsigned)flag << 7 ^ target->m_flags) & 0x80;
        }
        tm->SetTaskSecondary(attack, 4);
        ((CTaskSimple*)attack)->ProcessPed(ped);
    }
    if (sec3)
        tm->SetTaskSecondary(sec3, 3);
    if (!setDefault)
        return;
    CTask* d;
    if (ped->IsPlayer())
        d = new CTaskSimplePlayerOnFoot;
    else if (ped->m_createdBy != 2)
        d = GetWanderTaskByPedType(ped);
    else {
        d = new CTaskSimpleStandStill(0, true, false, 8.0f);
    }
    tm->SetTask(d, 4, 0);
}

// 0x61dcb0
char* CPedIntelligence::GetEffectInUse() { return m_eventScanner.m_attractorScanner.m_pEffectInUse; }

// 0x61dcc0
void CPedIntelligence::SetEffectInUse(char* effect) { m_eventScanner.m_attractorScanner.m_pEffectInUse = effect; }

// the active simple task's SetPedPosition (else primary slot 4's simplest task's); after it the rw frame
// is updated from the matrix

// 0x61dcd0
void CPedIntelligence::ProcessAfterProcCol() {
    g_bffc28.StartTimer(0);
    CTaskManager* tm = &m_TaskMgr;
    CTask* t = tm->GetSimplestActiveTask();
    if (t && t->IsSimple()) {
        bool done = ((CTaskSimple*)t)->SetPedPosition((void*)m_pPed);
        if (!done) {
            t = tm->GetSimplestTask(4);
            if (!t || !t->IsSimple() || !((CTaskSimple*)t)->SetPedPosition((void*)m_pPed))
                goto out;
        }
        CEntity* e = (CEntity*)m_pPed;
        if (e->m_rwObject) {
            RwMatrix* rw = &e->m_rwObject->parent->modelling;
            if (e->m_matrix)
                e->m_matrix->UpdateRwMatrix(rw);
            else
                e->m_placement.UpdateRwMatrix(rw);
        }
        ((CEntity*)m_pPed)->UpdateRwFrame();
    }
out:
    m_pPed->m_nThirdPedFlags &= ~0x400;
    g_bffc28.EndTimer(0);
}

// after the pre-render (0x57c2e0): the attack task (slot 4, simple) and then a slot-0 task 0x133,
// or a slot-0 task 0x3f9, set the ped's position (slot 8); a weapon of type 0x12 with an fx gets the
// matrix of bone 0x18 moved by (0.05, 0.05, 0.14); peds on a type-9 vehicle get 0x6e6780

// 0x61dd90
void CPedIntelligence::ProcessAfterPreRender() {
    g_bffc28.StartTimer(0);
    CTaskManager* tm = &m_TaskMgr;
    if (tm->GetTaskSecondary(4) && tm->GetTaskSecondary(4)->IsSimple() && ((CTaskSimple*)tm->GetTaskSecondary(4))->SetPedPosition((void*)m_pPed) && tm->GetTaskSecondary(0) && tm->GetTaskSecondary(0)->GetTaskType() == 0x133)
        ((CTaskSimple*)tm->GetTaskSecondary(0))->SetPedPosition((void*)m_pPed);
    if (tm->GetTaskSecondary(0) && tm->GetTaskSecondary(0)->GetTaskType() == 0x3f9 && tm->GetTaskSecondary(0)) {
        CTask* t = tm->GetTaskSecondary(0) && tm->GetTaskSecondary(0)->GetTaskType() == 0x3f9 ? tm->GetTaskSecondary(0) : 0;
        ((CTaskSimple*)t)->SetPedPosition((void*)m_pPed);
    }
    CWeapon* slot = &m_pPed->m_weapons[m_pPed->m_currentWeaponSlot];
    if (slot->type == 0x12 && slot->m_pFxSystem) {
        void* hier = GetAnimHierarchyFromSkinClump(m_pPed->m_rwObject);
        int bone = RpHAnimIDGetIndex((RpHAnimHierarchy*)hier, 0x18);
        RwMatrix* mats = RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy*)hier);
        RwMatrix* bm = mats + bone;
        CVector off;
        off.x = 0.05f;
        off.y = 0.05f;
        off.z = 0.14f;
        CVector pos;
        RwV3dTransformPoint(&pos, &off, (const RwMatrix*)bm);
        RwObject* obj = m_pPed->m_rwObject;
        RwMatrix* src = obj ? &obj->parent->modelling : 0;
        RwMatrix m;
        m = *src; // 64-byte copy (rep movsd)
        m.pos.x = pos.x;
        m.pos.y = pos.y;
        m.pos.z = pos.z;
        RwMatrixUpdate(&m);
        slot->m_pFxSystem->SetMatrix(&m);
    }
    CPed* p = m_pPed;
    if ((p->m_nPedFlags & 0x100) && p->m_pVehicle && p->m_pVehicle->m_nVehicleType == 9)
        ((CBike*)p->m_pVehicle)->FixHandsToBars(p);
    g_bffc28.EndTimer(0);
}

// 0x61dfa0
void CPedIntelligence::ProcessEventHandler() { GetEventHandler()->HandleEvents(); }

// 0x61dfb0
int CPedIntelligence::IsFriendlyWith(CPed* p) {
    int respect = m_pPed->m_acquaintance.GetAcquaintances(0);
    int like = m_pPed->m_acquaintance.GetAcquaintances(1);
    int bit = GetPedTypeBit(p->m_pedType);
    if (m_pPed->m_pedType == p->m_pedType || (respect & bit) || (like & bit))
        return 1;
    return 0;
}

// 0x61e020
int CPedIntelligence::IsThreatenedBy(CPed* p) {
    int dislike = m_pPed->m_acquaintance.GetAcquaintances(3);
    int hate = m_pPed->m_acquaintance.GetAcquaintances(4);
    int ty = p->m_pedType; // named temp: only to get the original's scratch register
    int bit = GetPedTypeBit(ty);
    if ((dislike & bit) || (hate & bit))
        return 1;
    return 0;
}

// either ped respects / likes the other

// 0x61e110
int AreFriends(CPed* a, CPed* b) {
    CPedIntelligence* ua = a->m_intelligence;
    if ((char)ua->IsFriendlyWith(b) || (char)b->m_intelligence->IsFriendlyWith(a))
        return 1;
    return 0;
}

// 0x61e170
int CPedIntelligence::GetMoveStateFromGoToTask() {
    CTask* t = (&m_TaskMgr)->GetSimplestActiveTask();
    if (t && CTask::IsGoToTask(t))
        return ((CTaskSimpleGoTo*)t)->move_state;
    return 1;
}

// the strongest value b kept with a at +0xd1 / +0xd2 (a 0 always replaces, 0x20 never)

// 0x61e440
void CPedIntelligence::RecordEventForScript(int eventId, int priority) {
    if (eventId == 0x20)
        return;
    if (eventId && priority <= m_nEventPriority)
        return;
    m_nEventId = (char)eventId;
    m_nEventPriority = (char)priority;
}

// 0x61e490 target: ?IsInterestingEntity@CPedIntelligence@@QAE_NPAVCEntity@@@Z
__declspec(noinline) bool CPedIntelligence::IsInterestingEntity(CEntity* entity) {
    for (int i = 0; i < 3; i++) {
        if (m_apInterestingEntities[i] == entity) {
            return true;
        }
    }
    return false;
}

// now and then (1 in 100) a look at one of the interesting entities (+0x288) within 15

// 0x61e4c0
void CPedIntelligence::LookAtInterestingEntities() {
    CPed* ped = m_pPed;
    if (ped->m_nThirdPedFlags & 0x400000)
        return;
    for (int i = 0; i < 3; i++)
        if (m_apInterestingEntities[i])
            goto busy;
    return;
busy:
    if (gIkMgr.IsLooking(m_pPed))
        return;
    if (!((CEntity*)m_pPed)->IsOnScreen())
        return;
#ifdef GTA_PORT
    // Port: a 1/100 chance per frame to look at something, 5.5x more often at 165 fps (docs/fps P14). Above 30 fps the
    // chance is scaled by K (RandomRange still drawn once).
    if (PortK() == 1.0f ? RandomRange(0, 100) != 0x32 : (RandomRange(0, 100), !PortChance(PortK() * 0.01f)))
        return;
#else
    if (RandomRange(0, 100) != 0x32)
        return;
#endif
    short count = -1;
    CEntity* found[0x400];
    CEntity* picks[3];
    int n = 0;
    CEntity* e = (CEntity*)m_pPed;
    CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
    FindObjectsByPositionInRange(p, 15.0f, 0, &count, 0x400, found, 0, 1, 1, 1, 0);
    for (int k = 0; k < (int)count; k++) {
        CEntity* f = found[k];
        if (IsInterestingEntity(f))
            picks[n++] = f;
    }
    if (!n)
        return;
    int pick = RandomRange(0, n);
    int t = RandomRange(3000, 5000);
    CVector zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    gIkMgr.LookAt("InterestingEntities", m_pPed, picks[pick], t, -1, &zero, 0, 0.25f, 500, 3, 0);
}

// 0x61e1a0
void CPedIntelligence::FlushIntelligence() {
    GetTaskManager()->Flush();
    CTask* zero = 0;
    GetEventHandler()->m_PhysicalResponseTask = (CTask*)(intptr_t)zero;
    GetEventHandler()->m_EventResponseTask = (CTask*)(intptr_t)zero;
    GetEventHandler()->m_AttackTask = (CTask*)(intptr_t)zero;
    GetEventHandler()->m_SayTask = (CTask*)(intptr_t)zero;
    GetEventHandler()->m_PartialAnimTask = (CTask*)(intptr_t)zero;
    GetEventHandler()->history.Flush();
    GetEventGroup()->Flush(((intptr_t)zero));
    m_vehicleScanner.Clear();
    m_pedScanner.Clear();
    m_eventScanner.m_attractorScanner.Init();
}

// the maker's decision for the event cleared

// 0x61cf20
bool CPedIntelligence::IsInHearingRange(CVector* pos) {
    CMatrixLink* iVar1 = m_pPed->m_matrix;
    CVector* pfVar2 = iVar1 ? &iVar1->pos : (CVector*)&m_pPed->m_placement;
    CVector d = *pos - *pfVar2;
    float m = d.MagnitudeSqr();
    float rr = m_fHearingRange * m_fHearingRange;
    return m < rr;
}

// 0x61cfb0
bool CPedIntelligence::IsInSeeingRange(CVector* pos) {
    CVector* param_2 = pos;
    CPed* iVar1;
    CMatrixLink* mat;
    float fVar2;
    float fVar3;
    float fVar4;
    CVector* pfVar5;

    iVar1 = m_pPed;
    if (iVar1->m_matrix == 0) {
        pfVar5 = (CVector*)&iVar1->m_placement;
    } else {
        pfVar5 = &iVar1->m_matrix->pos;
    }
    fVar2 = param_2->x - pfVar5->x;
    fVar3 = param_2->y - pfVar5->y;
    fVar4 = param_2->z - pfVar5->z;
    if ((fVar4 * fVar4 + fVar3 * fVar3 + fVar2 * fVar2 < m_fSeeingRange * m_fSeeingRange) && (mat = iVar1->m_matrix,
                                                                                              0.0f <
                                                                                                  fVar4 * mat->up.z +
                                                                                                      fVar3 * mat->up.y + mat->up.x * fVar2)) {
        return 1;
    }
    return 0;
}

// 0x61e080
bool CPedIntelligence::Respects(CPed* param_2) {
    unsigned int uVar1;
    unsigned int uVar2;

    uVar1 = m_pPed->m_acquaintance.GetAcquaintances(0);
    int ty = param_2->m_pedType;
    uVar2 = GetPedTypeBit(ty);
    if (uVar1 & uVar2)
        return true;
    return false;
}

// 0x61d350
CTask* CPedIntelligence::GetTaskThrow() {
    CTaskManager* tm = GetTaskManager();
    if (tm->GetTaskSecondary(0) && tm->GetTaskSecondary(0)->GetTaskType() == 0x3fa)
        return tm->GetTaskSecondary(0);
    return 0;
}

// 0x61d5d0
void CPedIntelligence::SetTaskDuckSecondary(int param_2) {
    CTaskManager* tm = GetTaskManager();
    if (tm->GetTaskSecondary(1) && tm->GetTaskSecondary(1)->GetTaskType() == 0x19f && tm->GetTaskSecondary(1)) {
        CTask* t = (tm->GetTaskSecondary(1) && tm->GetTaskSecondary(1)->GetTaskType() == 0x19f)
                       ? tm->GetTaskSecondary(1)
                       : 0;
        if (((CTaskSimpleDuck*)t)->m_DuckControlType == 4)
            return;
    }
    CTask* task = (CTask*)new CTaskSimpleDuck(2, param_2, -1);
    tm->SetTaskSecondary(task, 1);
    if (tm->GetTaskSecondary(0) && tm->GetTaskSecondary(0)->GetTaskType() == 0x3f9 && tm->GetTaskSecondary(0)) {
        CTaskSimpleUseGun* c = (CTaskSimpleUseGun*)((tm->GetTaskSecondary(0) && tm->GetTaskSecondary(0)->GetTaskType() == 0x3f9)
                                                        ? tm->GetTaskSecondary(0)
                                                        : 0);
        c->ClearAnim(*(CPed**)this);
    }
    ((CTaskSimple*)tm->GetTaskSecondary(1))->ProcessPed(*(CPed**)this);
}

// 0x61d740
void CPedIntelligence::ClearTaskDuckSecondary() {
    CTaskManager* tm = GetTaskManager();
    if (tm->GetTaskSecondary(1)) {
        tm->GetTaskSecondary(1)->MakeAbortable(*(CPed**)this, 0, 0);
        CPlayerPedData* playerData = m_pPed->m_playerData;
        if (playerData) {
            playerData->m_fMoveBlendRatio = 0.0f;
        } else {
            (*(CPed**)this)->SetMoveState(1);
        }
        if (tm->GetTaskSecondary(0) && tm->GetTaskSecondary(0)->GetTaskType() == 0x3f9 && tm->GetTaskSecondary(0)) {
            CTaskSimpleUseGun* c = (tm->GetTaskSecondary(0) && tm->GetTaskSecondary(0)->GetTaskType() == 0x3f9)
                                       ? (CTaskSimpleUseGun*)tm->GetTaskSecondary(0)
                                       : 0;
            c->ClearAnim(*(CPed**)this);
        }
    }
}

// 0x61e0c0
CVehicle* CPedIntelligence::IsInACarOrEnteringOne() {
    CTaskManager* tm = &m_TaskMgr;
    CTask* t = tm->FindActiveTaskByType(0x2bd);
    if (t)
        return ((CTaskComplexEnterCar*)t)->m_Car; // 0x2bd: as driver
    t = tm->FindActiveTaskByType(700);
    if (t)
        return ((CTaskComplexEnterCar*)t)->m_Car; // as passenger
    t = tm->FindActiveTaskByType(0x2c5);
    if (t)
        return ((CTaskSimpleCarDrive*)t)->m_pVehicle; // car drive
    return 0;
}

// 0x61e200
bool CPedIntelligence::TestForStealthKill(CEntity* e, bool flag) {
    CPed* ped = (CPed*)e;
    if (ped->m_nPedFlags & 0x100)
        return false;
    CVector bonePos;
    bonePos.x = 0.0f;
    bonePos.y = 0.0f;
    bonePos.z = 0.0f;
    ped->GetBonePosition(&bonePos, 5, 0);
    if (!(ped->m_nPedFlags & 0x4000000) && !(ped->m_fHealth < 1.0f)) {
        CVector* pedPos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        if (pedPos->z <= bonePos.z) {
            if (flag != 0)
                return true;
            if (ped->m_nMoveState < 6) {
                CPed* me = *(CPed**)this;
                CVector* mePos = me->m_matrix ? &me->m_matrix->pos : (CVector*)&me->m_placement;
                CVector delta;
                delta.x = pedPos->x - mePos->x;
                delta.y = pedPos->y - mePos->y;
                delta.z = pedPos->z - mePos->z;
                double maxDist = (double)gStealthKillRange;
                if (delta.MagnitudeSqr() <= maxDist * maxDist && DotProduct(delta, ped->m_matrix->up) >= 0.0f) {
                    CTaskManager* pedTm = &ped->m_intelligence->m_TaskMgr;
                    CTask* active = pedTm->GetActiveTask();
                    if (active && active->GetTaskType() == 1000 && ((CTaskComplexKillPedOnFoot*)active)->m_PedToKill == me)
                        return false;
                    CEvent* ev = ped->GetIntelligence()->GetEventHandler()->history.GetCurrentEvent();
                    if (ev) {
                        CPed* src = (CPed*)ev->GetSourceEntity(); // vtable slot 0x28 (CEvent::GetSourceEntity, 0x440bc0)
                        if (src == me) {
                            unsigned int bit = (unsigned int)GetPedTypeBit(me->m_pedType);
                            if ((ped->m_acquaintance.GetAcquaintances(4) & bit) != 0)
                                return false;
                            if ((ped->m_acquaintance.GetAcquaintances(3) & bit) != 0)
                                return false;
                        }
                    }
                    CPedGroup* grp = FindPedGroupOf(ped);
                    if (grp) {
                        CEvent* grpEv = grp->intel.m_CurrentEvent;
                        if (grpEv) {
                            CPed* src = (CPed*)grpEv->GetSourceEntity(); // vtable slot 0x28 (CEvent::GetSourceEntity, 0x440bc0)
                            if (src == me) {
                                unsigned int bit = (unsigned int)GetPedTypeBit(me->m_pedType);
                                if ((ped->m_acquaintance.GetAcquaintances(4) & bit) != 0)
                                    return false;
                                if ((ped->m_acquaintance.GetAcquaintances(3) & bit) != 0)
                                    return false;
                            }
                        }
                    }
                    return true;
                }
            }
        }
    }
    return false;
}

// 0x61e620
void CPedIntelligence::AddInterestingEntity(CEntity* ent) {
    for (int i = 2; i > 0; i--) {
        if (m_apInterestingEntities[i])
            m_apInterestingEntities[i]->CleanUpOldReference(&m_apInterestingEntities[i]);
        m_apInterestingEntities[i] = m_apInterestingEntities[i - 1];
        if (m_apInterestingEntities[i])
            m_apInterestingEntities[i]->RegisterReference(&m_apInterestingEntities[i]);
    }
    if (m_apInterestingEntities[0])
        m_apInterestingEntities[0]->CleanUpOldReference(&m_apInterestingEntities[0]);
    m_apInterestingEntities[0] = ent;
    if (ent)
        ent->RegisterReference(&m_apInterestingEntities[0]);
}

// 0x61e690
bool CPedIntelligence::RemoveInterestingEntity(CEntity* ent) {
    for (int i = 0; i < 3; i++) {
        if (m_apInterestingEntities[i] == ent) {
            for (int j = i; j < 2; j++) {
                CEntity** s = &m_apInterestingEntities[j];
                if (s[0])
                    s[0]->CleanUpOldReference(s);
                s[0] = s[1];
                if (s[0])
                    s[0]->RegisterReference(s);
            }
            CEntity** last = &m_apInterestingEntities[2];
            if (*last)
                (*last)->CleanUpOldReference(last);
            *last = 0;
            return true;
        }
    }
    return false;
}

// 0x61e750
bool CPedIntelligence::IsPedGoingForCarDoor() {
    CTaskManager* tm = GetTaskManager();
    CTask* t = tm->GetSimplestActiveTask();
    if (t) {
        if (t->GetTaskType() == 800)
            return true;
        t = t->m_Parent;
        if (t) {
            if (t->GetTaskType() == 800)
                return true;
            t = t->m_Parent;
            if (t && t->GetTaskType() == 800)
                return true;
        }
    }
    return false;
}
