// Boundary: unproven: objmap low confidence (0x624f50-0x62d160 object per objmap); address run, named by dominant class
#include "PedRelations.h"
#include "tasks/TaskComplexClasses.h"
#define CEVENTESCALATOR_CTOR_INLINE // the original inlines the CEventEscalator ctor here
#define CEVENT_CTOR_OUT_OF_LINE // the original calls the CEvent ctor (0x4b3720) from these
#define CEVENT_DTOR_OUT_OF_LINE // the original calls the CEvent dtor (0x4b3770) from these
#include "Common.h"
#include <new>
#include "DataGlobals.h"
#include "EventHandler.h"
#include "events/EventClasses.h"
#include <stdio.h>
#include <string.h>
#include "Ped.h"
#include "ColModel.h"
#include "ColPoint.h"
#include "Weapon.h"
#include "Vehicle.h"
#include "Bike.h"
#include "PlayerPed.h"
#include "Pool.h"
#include "StaticObjects.h"
#include "PedGroup.h"
#include "Task.h"
#include "Event.h"
#include "BaseModelInfo.h"
#include "Acquaintance.h"
#include "PedScriptedTaskRecord.h"
#include "LoadMonitor.h"
#include "EventGroup.h"
#include "PedIntelligence.h"
#include "DecisionMakers.h"
#include "TaskManager.h"
#include "Timer.h"
#include "DataGlobalsC.h"
#include "PedSlots.h"
#include "Fire.h"
#include "CollisionTests.h"
#include "World.h"
#include "PedPlacement.h"
#include "AEAudioPlatform.h"
#include "Array32.h"
#include "FileIO.h"
#include "PedObstacleRouting.h"
#include "WeaponProjectiles.h"
#include "Decision.h"
#include "PedIntelligenceProcess.h"
#include "PedScanners.h"
#include "TaskComplexUseMobilePhone.h"
CDecisionMakers* gDecisionMakers; // 0xc97e78
// ---- CPedIntelligence (placeholder layout: raw offsets) per-frame processing
ObjectPool<CPedIntelligence>* gPedIntelPool; // 0xc018d8
class CTask;
struct CIntelSub2_623;
int gDeadPedWalkingTimer; // 0xc97e80
int gScanIntervalMs = 500; // 0x94571c scan interval (ms)
int g_945720_623 = 3000; // 0x945720
int g_945724_623 = 200; // 0x945724
__declspec(noinline) int GetPedTypeBit(int a0);                         // 0x6251d0
// ---- decision files (data\\decision\\allowed\\*.ped / *.grp)
// puts pos 1 above the higher of the ground (buildings, vehicles, dummies) under it and under a
// point 0.1 to the side, when one is above -99
CColPoint gColPoints[32]; // 0xc97ff0 col points (32 entries: the gap to the next global is 32 * 0x2c)

// 0x623985-0x625a00: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
// 0x623990
void CPedIntelligence::ProcessFirst() {
    g_bffc28.StartTimer(0);
    ProcessStaticCounter();
    if (!m_pedStuckChecker.TestPedStuck(m_pPed, GetEventGroup()))
        m_collisionScanner.ScanForCollisionEvents(m_pPed, GetEventGroup());
    CPed* ped = m_pPed;
    if (ped->m_collisionImpulse > 0.0f) {
        CEntity* e = ped->m_collisionEntity;
        if (e && ((char)e->m_typeStatus & 7) != 3) {
            CMatrixLink* m = ped->m_matrix;
            float d = ped->m_vecLastCollisionImpactVelocity.y * m->up.y + ped->m_vecLastCollisionImpactVelocity.x * m->up.x + ped->m_vecLastCollisionImpactVelocity.z * m->up.z;
            if (d < -0.5f)
                ped->m_nFourthPedFlags |= 0x4000;
        }
    }
    ped = m_pPed;
    if (ped->m_nPedFlags & 0x100) {
        CVehicle* v = ped->m_pVehicle;
        if (v && v->m_nVehicleType == 9) {
            ((CBike*)v)->m_nFixLeftHand = 0;
            ((CBike*)m_pPed->m_pVehicle)->m_nFixRightHand = 0;
        }
    }
    m_pPed->m_nFourthPedFlags &= ~0x10000u;
    g_bffc28.EndTimer(0);
}


// 0x623b00
void PedIntelligenceDelete(CPedIntelligence* p) { gPedIntelPool->Delete(p); }


// 0x623a90 target: ??2CPedIntelligence@@SAPAXI@Z
void* CPedIntelligence::operator new(size_t size) { return gPedIntelPool->New(); } // cdecl(size), the size is ignored


// 0x623aa0
// pool: [0] slot base, [1] flag bytes, [3] scan counter. Marks the slot of handle (handle >> 8)
// in use with the low 7 bits of handle, then counts the flag bytes until the first one with bit 7
// set. Returns the slot address.
CPedIntelligence* AllocatePedIntelligenceAtHandle(int unused, int handle) {
    ObjectPool<CPedIntelligence>* pool = gPedIntelPool;
    int slot = handle >> 8;
    CPedIntelligence* base = &pool->objects[slot];
    pool->flags[slot].free = 0; // flags[slot] &= 0x7f (bit 7 is free)
    unsigned char c = pool->flags[slot].id ^ (unsigned char)handle;
    c &= 0x7f;
    pool->flags[slot].id ^= c; // *pb ^= c on the low 7 bits (id)
    int n = 0;
    pool->firstFree = 0;
    while (!pool->flags[n].free) {
        n++;
        pool->firstFree = n;
    }
    return base;
}

static CDecisionMakers* GetDecisionMakers_623cd0() {
    if (!gDecisionMakers)
        gDecisionMakers = new CDecisionMakers;
    return gDecisionMakers;
}

// 0x623b40
void Func_623b40(CPedIntelligence* p) { gPedIntelPool->Delete(p); }


// Inlined CTaskTimerData::Set here. Passing the start time keeps the load ahead of all three stores.
static inline void SetScanTimer(CTaskTimerData& timer, unsigned now, int interval) {
    timer.start = now;
    timer.length = interval;
    timer.set = true;
}

// the first relation type (4..0, before prev) under which the ped reacts to other; raises it
// through 0x623150 and restarts the timer at +0x0
// 0x623b80
int CPedAcquaintanceScanner::Func_623b80(CPed* ped, int type, int prev, CPed* other, CPed** found, int* idx) {
    float f = ped->GetIntelligence()->CanSeeEntityWithLights(other, 0);
    for (int i = 4; i >= 0 && i != prev; i--) {
        if (type != -1 && type != i)
            continue;
        bool related = false;
        if (type == -1 && i == 2 && other->m_pedType == 6) {
            related = true;
        } else {
            unsigned bits = ped->m_acquaintance.GetAcquaintances(i);
            int otherType = other->m_pedType;
            related = (GetPedTypeBit(otherType) & bits) != 0;
            if (!related && IsPlayerInSpecialArea() && Func_620010(ped, other))
                related = true;
        }
        if (related && (f > 0.0f || (i == 4 && f != 0.0f))) {
            *found = other;
            *idx = i;
            if (type != -1)
                return type;
            if (*found) {
                bool r = Func_623150(ped, i, *found);
                if (*idx == 4 && f < 0.0f)
                    SetScanTimer(m_timer, gTimeMs, g_945724_623);
                else
                    SetScanTimer(m_timer, gTimeMs, g_945720_623);
                if (r)
                    return *idx;
            }
        }
    }
    return -1;
}


// 0x623cd0
bool LoadDecisionFile_623cd0(const char* name, CDecision* out) {
    char line[0x200];
    SetWorkDir("data\\decision\\allowed\\");
    FILE* f = FileOpen(name, "r");
    SetWorkDir("");
    if ((intptr_t)f <= 0)
        return false;
    FileReadLine(f, line, 0x200);
    while (FileReadLine(f, line, 0x200)) {
        int event, dummy;
        int tasks[6];
        float probs[6][4];
        int flags[6][2];
        float extra[6][6];
        sscanf(line,
               "%d, %d, %d, %f, %f, %f, %f, %d, %d, %f, %f, %f, %f, %f, %f, %d, %f, %f, %f, %f, %d, %d, %f, %f, %f, %f, %f, %f, "
               "%d, %f, %f, %f, %f, %d, %d, %f, %f, %f, %f, %f, %f, %d, %f, %f, %f, %f, %d, %d, %f, %f, %f, %f, %f, %f, "
               "%d, %f, %f, %f, %f, %d, %d, %f, %f, %f, %f, %f, %f, %d, %f, %f, %f, %f, %d, %d, %f, %f, %f, %f, %f, %f",
               &event, &dummy,
#define DGRP(g) &tasks[g], &probs[g][2], &probs[g][3], &probs[g][1], &probs[g][0], &flags[g][1], &flags[g][0], \
                &extra[g][0], &extra[g][1], &extra[g][2], &extra[g][3], &extra[g][4], &extra[g][5]
               DGRP(0), DGRP(1), DGRP(2), DGRP(3), DGRP(4), DGRP(5));
#undef DGRP
        CDecision d;
        d.FromArrays(tasks, probs[0], flags[0], extra[0]);
        out[GetDecisionMakers_623cd0()->eventMap[event]].Set(&d);
    }
    FileClose(f);
    return true;
}


// 0x624030
void RemoveDecisionMaker(int i) { GetDecisionMakers_623cd0()->Remove(i); }

// collects the peds of list (alive, ahead of the ped or either in a vehicle) the ped relates to
// (by type, or any when -1), then raises the first one in sight through 0x623b80

// 0x6240a0
void CPedAcquaintanceScanner::FindClosestAcquaintance(CPed* ped, int type, void* list, int n, CPed** found, int* idx) {
    CPed* hits[16];
    int count = 0;
    *found = 0;
    int k;
    for (k = 0; k < n;) {
        CPed* other = ((CPed**)list)[k];
        k++;
        if (!other || !other->IsAlive())
            continue;
        CVector* op = other->m_matrix ? &other->m_matrix->pos : (CVector*)&other->m_placement;
        CVector* pp = ped->GetPosition();
        float dx = op->x - pp->x;
        float dy = op->y - pp->y;
        float dz = op->z - pp->z;
        CVector d;
        d.x = dx;
        d.y = dy;
        d.z = dz;
        d.Normalise();
        CMatrix* m = ped->m_matrix;
        float dot = m->up.y * d.y + m->up.x * d.x + m->up.z * d.z;
        if (!(dot > CPedAcquaintanceScanner::ms_fThresholdDotProduct) && !(ped->m_nPedFlags & 0x100) && !(other->m_nPedFlags & 0x100))
            continue;
        bool ok = false;
        if (type == -1 && other->m_pedType == 6)
            ok = true;
        for (int i = 4; !ok && i >= 0; i--) {
            if (type == -1 || type == i) {
                unsigned bits = ped->m_acquaintance.GetAcquaintances(i);
                int otherType = other->m_pedType;
                if (bits & GetPedTypeBit(otherType))
                    ok = true;
            }
        }
        if (!ok && (!IsPlayerInSpecialArea() || !Func_620010(ped, other)))
            continue;
        if (other->m_pedType != 6) {
            int kinds[5]; // sic: HasResponse reads all five, but only four are set.
            kinds[0] = 0x24;
            kinds[1] = 0x25;
            kinds[2] = 0x27;
            kinds[3] = 0x28;
            if (!IsPlayerInSpecialArea() || !Func_620010(ped, other)) {
                if (!GetDecisionMakers_623cd0()->HasResponse(ped, kinds, 5))
                    continue;
            }
        }
        hits[count++] = other;
    }
    int last = -1;
    for (k = 0; k < count; k++) {
        if (last == 4)
            continue;
        CPed* other = hits[k];
        if (CanPedTargetPed(ped, other, !(ped->m_nPedFlags & 0x100) && !(other->m_nPedFlags & 0x100)))
            last = Func_623b80(ped, type, last, other, found, idx);
    }
}


// (ReInitGameObjectVariables order)
// 0x624350
// Removes decision makers 10..19 (the script-loaded mission slots), creating the table on first use.
void ReStartDecisionMakers() {
    int i = 10, n = 10;
    do {
        if (!gDecisionMakers)
            gDecisionMakers = new CDecisionMakers;
        gDecisionMakers->Remove(i);
        i++;
        n--;
    } while (n != 0);
}


// 0x6243d0
int Func_6243d0(const char* name, unsigned char type, bool group) {
    CDecisionMaker tmp;
    LoadDecisionFile_623cd0(name, tmp.decisions);
    return GetDecisionMakers_623cd0()->Add(tmp.decisions, type, group);
}

// a scanner with a timer {start, interval, set, reset} at +0x0: every interval (0x94571c) scans
// the list (0x61ff50 decides, 0x6240a0 scans)

// 0x624470
void CPedAcquaintanceScanner::Func_624470(CPed* ped, void* list, int n) {
    bool on = true;
    if (!m_timer.set) {
        m_timer.start = gTimeMs;
        m_timer.length = gScanIntervalMs;
        m_timer.set = on;
        if (!on)
            return;
    }
    if (m_timer.reset) {
        m_timer.start = gTimeMs;
        m_timer.reset = 0;
    }
    if (m_timer.length + m_timer.start <= gTimeMs) {
        m_timer.start = gTimeMs;
        m_timer.length = gScanIntervalMs;
        m_timer.set = on;
        if (Func_61ff50(ped)) {
            CPed* found = 0;
            int idx = -1;
            FindClosestAcquaintance(ped, -1, list, n, &found, &idx);
        }
    }
}

// the intelligence's +0x18c scanner set: runs the sub-scanners and raises the events found

// 0x624510
void CEventScanner::ScanForEvents(CPed* pped) {
    if (gTimeMs <= m_nNextScanTime)
        return;
    CPed* ped = pped;
    CPedIntelligence* in = pped->m_intelligence;
    m_vehiclePotentialCollisionScanner.ScanForVehiclePotentialCollisionEvents(pped, in->m_vehicleScanner.m_apEntities, 16);
    CPedPotentialCollisionScanner stateless;
    stateless.Func_622b40(pped, in->m_pedScanner.m_pClosestEntityInRange);
    m_objectPotentialCollisionScanner.ScanForObjectPotentialCollisionEvents(pped);
    void* list130 = in->m_pedScanner.m_apEntities;
    m_pedAcquaintanceScanner.Func_624470(pped, list130, 16);
    m_attractorScanner.Func_622610(pped);
    m_nearbyFireScanner.Func_620380(pped);
    in->m_mentalState.Process(pped);
    unsigned* f46c = &ped->m_nPedFlags;
    if (!(*f46c & 1) && ((*f46c & 0x200) || IsPedInAir(pped))) {
        CEventInAir ev;
        in->GetEventGroup()->Add(&ev, 0);
    } else if (*f46c & 0x200) {
        CEvent* cur = in->GetEventHandler()->history.GetCurrentEvent();
        if (!cur || in->GetEventHandler()->history.GetCurrentEvent()->GetEventType() != 0x21)
            *f46c &= ~0x200u;
    }
    if (pped->m_pFire) {
        CEventOnFire ev;
        CTask* t;
        if (ped->IsPlayer() || !(t = in->GetTaskManager()->GetSimplestActiveTask()) || t->MakeAbortable(pped, 1, &ev))
            in->GetEventGroup()->Add(&ev, 0);
        else
            GenerateDamageEvent(pped, pped->m_pFire->m_EntityStartedFire, 0x25, 5, 3, 0);
    }
    m_sexyPedScanner.Func_620120(pped, (CPed**)list130, 16);
    CTaskManager* tm = pped->m_intelligence->GetTaskManager();
    CTask* t;
    if ((t = tm->FindTaskByTypeInSlot(4, 1000)) || (t = tm->FindTaskByTypeInSlot(3, 1000)) || (t = tm->FindTaskByTypeInSlot(1, 1000)) || (t = tm->FindTaskByTypeInSlot(2, 1000))) {
        CPed* other = ((CTaskComplexKillPedOnFoot*)t)->m_PedToKill; // task type 1000
        if (other) {
            CEntity* oe = other->m_pContactEntity;
            CEntity* me = pped->m_pContactEntity;
            if (oe && me && oe->m_areaCode != me->m_areaCode) {
                CEventAreaCodes ev(other);
                pped->m_intelligence->GetEventGroup()->Add(&ev, 0);
            }
        }
    }
    CEntity* standing = pped->m_pContactEntity;
    if (standing) {
        int mi = standing->m_modelIndex;
        if (gModelId_93fefc == mi || gModelId_93ff00 == mi) {
            CEventEscalator ev; // the CEvent ctor (0x4b3720) and dtor (0x4b3770) stay calls here
            pped->m_intelligence->GetEventGroup()->Add(&ev, 0);
        }
    }
    if ((*f46c & 0x100) && pped->m_pVehicle && pped->m_pVehicle->m_nVehicleType == 5 && !ped->IsPlayer()) {
        CVehicle* veh = pped->m_pVehicle;
        if (FindPlayerPed(-1)->m_pContactEntity == (CEntity*)veh) {
            CEventPedEnteredMyVehicle ev((CEntity*)FindPlayerPed(-1), (CEntity*)veh, 10);
            ev.field_e = 0x2c2;
            pped->m_intelligence->GetEventGroup()->Add(&ev, 0);
        }
    }
    if (pped->m_fHealth <= 0.0f && ped->IsAlive() && gTimeMs > (unsigned)gDeadPedWalkingTimer) {
        CEventDamage ev(0, 0, 0x37, 3, 0, false, false);
        if (!pped->m_intelligence->GetEventGroup()->Func_4b2d00(&ev)) {
            GenerateDamageEvent(pped, 0, 0x36, 10, 3, 0);
            gDeadPedWalkingTimer = gTimeMs + 2000;
        }
    }
}


// 0x624900
void CPedIntelligence::Process() {
    g_bffc28.StartTimer(0);
    m_vehicleScanner.ScanForVehiclesInRange(m_pPed);
    CPed* ped = m_pPed;
    if (ped->IsAlive())
        m_pedScanner.CEntityScanner::ScanForEntitiesInRange(1, ped); // the inlined ScanForPedsInRange (0x61c130)
    m_eventScanner.ScanForEvents(m_pPed);
    GetEventHandler()->HandleEvents();
    m_TaskMgr.ManageTasks();
    GetPedSlots()->Update(m_pPed);
    LookAtInterestingEntities();
    g_bffc28.EndTimer(0);
}

// whether no entity of the kinds asked for lies within radius of pos

// 0x624980
bool IsPositionClearForPed(CVector* pos, float radius, int max, CEntity** out, bool vehicles, bool peds, bool objects) {
    if (radius == -1.0)
        radius = 0.75f;
    if (max == -1)
        max = 2;
    short n;
    FindObjectsInRange(pos, radius, true, &n, (short)max, out, false, vehicles, peds, objects, false);
    return n == 0;
}

// 0x624a00
void Func_624a00(CVector* pos) { TestSphereAgainstWorld(*pos, 0.25f, nullptr, false, true, false, false, false, false); }


// 0x624a40
bool CPedPlacement::FindZCoorForPed(CVector* pos) {
    float z1 = -1e+02f;
    float z2 = -1e+02f;
    CColPoint cp;
    CEntity* hit;
    CVector start;
    start.x = pos->x + 0.0f;
    start.y = pos->y + 0.0f;
    start.z = (float)(pos->z + 0.5);
    if (ProcessVerticalLine(&start, (float)(pos->z - 100.0), &cp, &hit, true, true, false, false, true, false, 0))
        z1 = cp.point.z;
    start.x = (float)(start.x + 0.1f);
    start.y = (float)(0.1f + start.y);
    if (ProcessVerticalLine(&start, (float)(pos->z - 100.0), &cp, &hit, true, true, false, false, true, false, 0))
        z2 = cp.point.z;
    float z = z2 < z1 ? z1 : z2;
    if (!(z > -99.0f))
        return false;
    pos->z = (float)(z + 1.0);
    return true;
}

// the vehicle within 0.25 of the ped whose collision touches it (a vehicle of kind 0 only with flag
// +0x429 & 4; without that flag it is returned untested), or 0

// 0x624b60
CEntity* GetTouchingVehicle(CPed* ped) {
    CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CEntity* e = TestSphereAgainstWorld(*p, 0.25f, 0, false, true, false, false, false, false);
    if (!e)
        return 0;
    CVehicle* veh = (CVehicle*)e; // TestSphereAgainstWorld finds vehicles here (comment above)
    // The original calls ProcessColModels from two branches (same arguments): a vehicle kind other than 0,
    // or the flag 0x4 in byte 1, runs the test; otherwise the vehicle is returned as it is.
    if (veh->m_nVehicleSubType != 0)
        return ProcessColModels(ped->m_matrix, gModelInfos[ped->m_modelIndex]->m_pColModel, e->m_matrix,
                                       gModelInfos[e->m_modelIndex]->m_pColModel, gColPoints, 0, 0, false)
                   ? e
                   : 0;
    if (veh->m_vehicleFlagBytes[1] & 4)
        return ProcessColModels(ped->m_matrix, gModelInfos[ped->m_modelIndex]->m_pColModel, e->m_matrix,
                                       gModelInfos[e->m_modelIndex]->m_pColModel, gColPoints, 0, 0, false)
                   ? e
                   : 0;
    return e;
}

// the record emptied (state 3, id -1, its ped's reference dropped)
