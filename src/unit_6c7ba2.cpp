// units.txt row 0x6c7ba2-0x6c9550: lists of peds and points, and the sharing of points / entities
// among peds (globals 0xca6e30-0xca70b4): CFormation (names from gta-reversed) and the lists. Placeholder names (Func_<addr>, g_<addr>) where gta-reversed has no counterpart.

#include "Task.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "Formation.h"
#include "PointList.h"
#include "PedList.h"
#include "Ped.h"
#include "Vehicle.h"
#include "PedGroup.h"
#include "PedIntelligence.h"
#include "Object.h"
#include "Matrix.h"
#include "Pool.h"
#include "Pools.h"
#include "Weapon.h"
#include "ColModel.h"
#include <math.h>
#include "tasks/TaskComplexClasses.h"
#include "BaseModelInfo.h"
extern double g_8a30c0;                                         // 0x8a30c0 0.75
extern double g_8a2448;                                         // 0x8a2448 pi / 2
extern float g_8a301c;                                          // 0x8a301c 2.5
extern float g_8ad71c;                                          // 0x8ad71c 1.25
extern float g_8bc16c;                                          // 0x8bc16c 2.125
extern double g_8a22b0;                                         // 0x8a22b0 1.5
extern float g_8a2530;                                          // 0x8a2530 1e7
extern float g_8a23c0;                                          // 0x8a23c0 1e6
extern float g_8a2290;                                          // 0x8a2290 0.4
extern float g_8ae860;                                          // 0x8ae860 0.005
extern double g_8a2258;                                         // 0x8a2258 0.95
CVector* MultiplyMatrixWithVector(CVector* out, CMatrix* m, CVector* v); // 0x5b3320 m * v with the translation

static inline CVector V3(float x, float y, float z) {
    CVector v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}
static inline CVector* Pos_6c7(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }

// flags a task of type 1019..1021 in *a; *b is only cleared
// 0x6c7bc0
void Func_6c7bc0(CTask* t, bool* a, bool* b) {
    *a = false;
    *b = false;
    if ((unsigned)(t->GetTaskType() - 1019) <= 2)
        *a = true;
}

// clears the two flags (char* out-params; a0 is not used)
// 0x6c7bf0
char* Func_6c7bf0(CTask* a0, char* p1, char* p2) {
    *p1 = 0;
    *p2 = 0;
    return p1;
}

// a move state from t's type: 4 for types 1019..1021, else 1 (0 for no task; sic: the three
// tests are the same, and t is used even when null)
// 0x6c7c70
char Func_6c7c70(CTask* t) {
    char r = 0;
    if (t)
        r = 1;
    switch (t->GetTaskType()) {
        case 1019:
        case 1020:
        case 1021: r = 4;
    }
    switch (t->GetTaskType()) {
        case 1019:
        case 1020:
        case 1021: r = 2;
    }
    switch (t->GetTaskType()) {
        case 1019:
        case 1020:
        case 1021: r = 4;
    }
    return r;
}

// 0x6c7c10
void Func_6c7c10(CTask* t, bool* a, bool* b) {
    *a = false;
    *b = false;
    int type = t->GetTaskType();
    CPed* target;
    if (type == 909) {
        target = (CPed*)((CTaskComplexFleeEntity*)t)->m_entity; // the task's target
        if (!target)
            return;
    } else {
        if (type != 911)
            return;
        target = (CPed*)((CTaskComplexSmartFleeEntity*)t)->m_fleeFrom; // 911
        if (!target)
            return;
    }
    if ((target->m_type & 7) == 3) { // a ped
        *a = true;
        if (target->IsPlayer())
            *b = true;
    }
}

// 0x6c7cd0
void CPedList::Empty() {
    count = 0;
    for (int i = 0; i < 30; i++)
        peds[i] = 0;
}

static inline void ClearRest_6c7(CPedList* l) {
    if (l->count < 30)
        for (int i = l->count; i < 30; i++)
            l->peds[i] = 0;
}

// 0x6c7d40
void CPedList::BuildListFromGroup_NoLeader(CPedGroupMembership* m) {
    count = 0;
    for (int i = 0; i < 7; i++) {
        if (m->GetMember(i)) {
            peds[count] = m->GetMember(i);
            count++;
        }
    }
    ClearRest_6c7(this);
}

// 0x6c7da0
void CPedList::FillUpHoles() {
    int n = 0;
    CPed** out = peds;
    for (int i = 0; i < 30; i++) {
        if (peds[i]) {
            *out++ = peds[i];
            n++;
        }
    }
    if (n < 30)
        for (int i = n; i < 30; i++)
            peds[i] = 0;
}

// 0x6c7e20
void CPedList::Func_6c7e20(CPed* p) {
    if (count < 30) {
        peds[count] = p;
        count++;
    }
}

// 0x6c7e40
void CPointList::Func_6c7e40() {
    count = 0;
    for (int i = 0; i < 24; i++)
        taken[i] = 0;
}

// 0x6c7e70
void CPointList::Func_6c7e70(CVector p) {
    if (count < 24) {
        points[count] = p;
        count++;
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_949728; // 0x949728
// 0x89c330 target: ??__Eg_ca6e28@@YAXXZ
float g_ca6e28 = g_949728 * 10.0; // 0xca6e28
extern float g_94973c;            // 0x94973c
// 0x89c350 target: ??__Eg_ca6e70@@YAXXZ
float g_ca6e70 = g_94973c * 10.0; // 0xca6e70
// 0x6c7ea0
void CFormation::ReturnTargetPedForPed(CPed* ped, CPed** out) {
    for (int i = 0; i < CFormation::m_Peds.count; i++) {
        if (ped == CFormation::m_Peds.peds[i] && CFormation::m_aFinalPedLinkToDestinations[i] >= 0) {
            *out = CFormation::m_DestinationPeds.peds[CFormation::m_aFinalPedLinkToDestinations[i]];
            return;
        }
    }
}

// 0x6c7ef0
bool CFormation::ReturnDestinationForPed(CPed* ped, CVector* out) {
    for (int i = 0; i < 24; i++) {
        if (ped == CFormation::m_Peds.peds[i] && CFormation::m_aFinalPedLinkToDestinations[i] >= 0) {
            *out = CFormation::m_Destinations.points[CFormation::m_aFinalPedLinkToDestinations[i]];
            return true;
        }
    }
    return false;
}

// points beside the corners of an entity's 2d box (min a, max b) near (x, y), up to maxDist away
// 0x6c7f50
void CFormation::FindCoverPointsBehindBox(CPointList* out, float x, float y, float z, CMatrix* m, CVector* unused, CVector* a, CVector* b, float maxDist) {
    float dz = z - m->pos.z;
    if (dz < 0.0f)
        dz = -dz;
    if (dz < g_8a2308) {
        CVector c[4];
        CVector v, t;
        v = V3(a->x, a->y, 0.0f);
        c[0] = *MultiplyMatrixWithVector(&t, m, &v);
        v = V3(a->x, b->y, 0.0f);
        c[1] = *MultiplyMatrixWithVector(&t, m, &v);
        v = V3(b->x, b->y, 0.0f);
        c[2] = *MultiplyMatrixWithVector(&t, m, &v);
        v = V3(b->x, a->y, 0.0f);
        c[3] = *MultiplyMatrixWithVector(&t, m, &v);
        float dist[4];
        for (int i = 0; i < 4; i++) {
            float dx = c[i].x - x;
            float dy = c[i].y - y;
            dist[i] = sqrtf(dx * dx + dy * dy);
        }
        unsigned nearest = 0;
        float best = dist[0];
        if (dist[1] < dist[0]) {
            best = dist[1];
            nearest = 1;
        }
        nearest = dist[1] < dist[0];
        if (dist[2] < best) {
            best = dist[2];
            nearest = 2;
        }
        if (dist[3] < best)
            nearest = 3;
        for (unsigned i = 0; i < 4; i++) {
            if (i != nearest && ((i - 2) & 3) != nearest && out->count < 24 && dist[i] < maxDist) {
                unsigned o = (nearest - 2) & 3; // sic: the corner opposite the nearest, as the original
                CVector p = c[i];
                CVector d = V3(c[o].x - c[i].x, c[o].y - c[i].y, 0.0f);
                d.Normalise();
                p = V3(d.x + p.x, d.y + p.y, p.z + d.z);
                CVector e = V3(p.x - x, p.y - y, 0.0f);
                e.Normalise();
                float f = (float)g_8a30c0;
                p = V3(e.x * f + p.x, e.y * f + p.y, f * e.z + p.z);
                if (out->count < 24) {
                    out->points[out->count] = p;
                    out->count++;
                }
            }
        }
    }
}

// 0x6c8230
void CPedList::Func_6c8230(CPedGroupMembership* m) {
    count = 0;
    for (int i = 0; i < 7; i++) {
        CPed* p = m->GetMember(i);
        if (p && !((CPedIntelligence*)p->m_intelligence)->Func_61e0c0()) {
            p = m->GetMember(i);
            if (count < 30) {
                peds[count] = p;
                count++;
            }
        }
    }
    ClearRest_6c7(this);
}

// 0x6c82a0
void CPedList::BuildListOfPedsOfPedType(int pedType) {
    count = 0;
    for (int i = gPedPool->size; i;) {
        i--;
        CPed* p = gPedPool->GetAt(i);
        if (p && p->m_pedType == pedType && count < 30) {
            peds[count] = p;
            count++;
        }
    }
    ClearRest_6c7(this);
}

// 0x6c8310
void CPedList::RemovePedsThatDontListenToPlayer() {
    int n = count;
    for (int i = 0; i < n; i++) {
        if (peds[i]->field_474 & 0x20) {
            peds[i] = 0;
            count--;
        }
    }
    FillUpHoles();
}

// 0x6c83b0
void CPedList::Func_6c83b0(int pedType) {
    int n = count;
    for (int i = 0; i < n; i++) {
        CTask* t = ((CPedIntelligence*)peds[i]->m_intelligence)->Func_61d280(1000);
        if (!t || !((CTaskComplexKillPedOnFoot*)t)->m_PedToKill || ((CTaskComplexKillPedOnFoot*)t)->m_PedToKill->m_pedType != pedType) {
            peds[i] = 0;
            count--;
        }
    }
    FillUpHoles();
}

// 0x6c8480
void CPedList::Func_6c8480(CPedList* from) {
    for (int i = 0; i < from->count; i++) {
        CPed* p = from->peds[i];
        if (!p->m_weapons[p->m_currentWeaponSlot].Func_76dcb0()) {
            if (count < 30) {
                peds[count] = from->peds[i];
                count++;
            }
            from->peds[i] = 0;
            from->count--;
        }
    }
    FillUpHoles();
}

// 0x6c84f0
void __stdcall Func_6c84f0(CPointList* to, CPointList* from) {
    for (int k = 0; k < from->count; k++) {
        int n = to->count;
        if (n > 23)
            return;
        CVector p = from->points[k];
        int i;
        for (i = 0; i < n; i++) {
            CVector d = V3(to->points[i].x - p.x, to->points[i].y - p.y, to->points[i].z - p.z);
            if (sqrtf(d.MagnitudeSqrInline()) < 1.5f)
                break;
        }
        if (i < n)
            continue;
        to->points[n] = p;
        to->count++;
    }
}

static inline void Add_6c7(CVector p) {
    int n = CFormation::m_Destinations.count;
    if (n < 24) {
        CFormation::m_Destinations.points[n] = p;
        CFormation::m_Destinations.count++;
    }
}
static inline void ClearPoints_6c7() {
    for (int i = 0; i < 24; i++)
        CFormation::m_Destinations.taken[i] = 0;
    CFormation::m_Destinations.count = 0;
}

// points on a circle around the ped, radius by the count
// 0x6c85e0
void CFormation::GenerateGatherDestinations(CPedList* list, CPed* ped) {
    ClearPoints_6c7();
    float heading = ped->m_fCurrentRotation;
    int n = list->count;
    float r;
    switch (n) {
        case 1: r = g_8ad71c; break;
        case 2: r = g_8a2000; break;
        case 3: r = g_8bb814; break;
        case 4: r = g_8bc16c; break;
        default: r = g_8a301c; break;
    }
    for (int i = 0; i < n; i = i + 1, n = list->count) {
        float a;
        if (n <= 1)
            a = heading + g_8a2448;
        else
            a = heading - (float)i / (float)n * g_8a1fb0 + g_8a1fa8 / (float)n;
        float sx = sinf(a) * r;
        float cy = cosf(a) * r;
        CVector* pos = ped->GetPosition();
        Add_6c7(V3(pos->x + sx, pos->y + cy, pos->z + g_8a1dd8));
    }
}

// points along both sides of a vehicle
// 0x6c8750
void CFormation::GenerateGatherDestinations_AroundCar(CPedList* list, CEntity* veh) {
    CColModel* col = (CColModel*)gModelInfos[veh->m_modelIndex]->m_pColModel;
    float side = col->m_vecMax.x + g_8a22b0;
    float len = col->m_vecMax.y - col->m_vecMin.y;
    CVector right = veh->m_matrix->right;
    right.Normalise();
    CVector fwd = veh->m_matrix->up;
    fwd.Normalise();
    ClearPoints_6c7();
    int left = list->count / 2;
    int rest = list->count - left;
    CVector off = V3(right.x * side, right.y * side, side * right.z);
    for (int i = 0; i < left; i++) {
        CVector* pos = veh->GetPosition();
        CVector p = V3(pos->x - off.x, pos->y - off.y, pos->z - off.z);
        if (left) {
            float f = g_8a1dd0 - (float)i / (float)left;
            p = V3(f * len * fwd.x + p.x, fwd.y * len * f + p.y, f * len * fwd.z + p.z);
        }
        Add_6c7(p);
    }
    for (int i = 0; i < rest; i++) {
        CVector* pos = veh->GetPosition();
        CVector p = V3(off.x + pos->x, off.y + pos->y, off.z + pos->z);
        if (rest) {
            float f = g_8a1dd0 - (float)i / (float)rest;
            p = V3(f * len * fwd.x + p.x, fwd.y * len * f + p.y, f * len * fwd.z + p.z);
        }
        Add_6c7(p);
    }
}

// the nearest point not taken; its distance is added to *total
// 0x6c8a10
int Func_6c8a10(float x, float y, float z, float* total) {
    int n = CFormation::m_Destinations.count;
    float best = g_8a2530;
    int found = -1;
    for (int i = 0; i < n; i++) {
        if (!CFormation::m_Destinations.taken[i]) {
            CVector* p = &CFormation::m_Destinations.points[i];
            CVector d = V3(p->x - x, p->y - y, p->z - z);
            float dist = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
            if (dist < best) {
                found = i;
                best = dist;
            }
        }
    }
    *total += best;
    return found;
}

// the peds to the points: their positions scaled about their centre to the points' spread, then the
// assignment with the least total distance over count tries
// 0x6c8ad0
void CFormation::DistributeDestinations(CPedList* peds) {
    CFormation::m_Peds = *peds;
    int n = CFormation::m_Peds.count;
    int count = 0;
    CVector pos[24];
    int unused[6] = {0, 0, 0, 0, 0, 0};
    (void)unused;
    if (!CFormation::m_Peds.count)
        return;
    CVector pc = V3(0.0f, 0.0f, 0.0f);
    CVector qc = V3(0.0f, 0.0f, 0.0f);
    for (int i = 0; i < CFormation::m_Destinations.count; i++) {
        pc.x = CFormation::m_Destinations.points[i].x + pc.x;
        pc.y = CFormation::m_Destinations.points[i].y + pc.y;
        pc.z = CFormation::m_Destinations.points[i].z + pc.z;
    }
    float np = (float)CFormation::m_Destinations.count;
    float f = 1.0f / (float)CFormation::m_Destinations.count;
    pc = V3(f * pc.x, pc.y * f, f * pc.z);
    for (int i = 0; i < CFormation::m_Peds.count; i++) {
        CVector* p = Pos_6c7(CFormation::m_Peds.peds[i]);
        if (count < 24) {
            pos[count] = *p;
            count++;
        }
        qc = V3(pos[i].x + qc.x, pos[i].y + qc.y, pos[i].z + qc.z);
    }
    float nq = (float)CFormation::m_Peds.count;
    f = 1.0f / (float)CFormation::m_Peds.count;
    qc = V3(f * qc.x, qc.y * f, f * qc.z);
    float spreadP = 0.0f;
    float spreadQ = 0.0f;
    for (int i = 0; i < CFormation::m_Destinations.count; i++) {
        CVector d = V3(CFormation::m_Destinations.points[i].x - pc.x, CFormation::m_Destinations.points[i].y - pc.y, CFormation::m_Destinations.points[i].z - pc.z);
        spreadP = sqrtf(d.z * d.z + d.y * d.y + d.x * d.x) + spreadP;
    }
    spreadP = spreadP / np;
    for (int i = 0; i < n; i++) {
        CVector d = V3(pos[i].x - qc.x, pos[i].y - qc.y, pos[i].z - qc.z);
        spreadQ = sqrtf(d.z * d.z + d.y * d.y + d.x * d.x) + spreadQ;
    }
    spreadQ = spreadQ / nq;
    if (spreadP < 1.0f)
        spreadP = 1.0f;
    if (spreadQ < 1.0f)
        spreadQ = 1.0f;
    if (n > 0) {
        float s = spreadP / spreadQ;
        for (int i = 0; i < n; i++)
            pos[i] = V3((pos[i].x - qc.x) * s + pc.x, (pos[i].y - qc.y) * s + pc.y, (pos[i].z - qc.z) * s + pc.z);
    }
    float best = g_8a23c0;
    if (n > 0) {
        float tries = (float)n;
        do {
            float total = 0.0f;
            for (int i = 0; i < 7; i++)
                CFormation::m_aPedLinkToDestinations[i] = -1;
            for (int i = 0; i < 24; i++)
                CFormation::m_Destinations.taken[i] = 0;
            for (int i = 0; i < n; i++) {
                int k = Func_6c8a10(pos[i].x, pos[i].y, pos[i].z, &total);
                CFormation::m_aPedLinkToDestinations[i] = k;
                CFormation::m_Destinations.taken[k] = 1;
            }
            if (total < best) {
                best = total;
                for (int i = 0; i < n; i++)
                    CFormation::m_aFinalPedLinkToDestinations[i] = CFormation::m_aPedLinkToDestinations[i];
            }
            tries = (float)((int)tries - 1); // sic: an int count kept in a float, as the original
        } while (tries != 0.0f);
    }
}

// each point to the free ped it suits best (by how much the ped lies on the way from (x, y) to it)
// 0x6c8eb0
void CFormation::DistributeDestinations_CoverPoints(CPedList* peds, float x, float y, float z) {
    CFormation::m_Peds = *peds;
    if (!CFormation::m_Peds.count)
        return;
    for (int i = 0; i < 8; i++)
        CFormation::m_aFinalPedLinkToDestinations[i] = -1;
    int n = CFormation::m_Peds.count;
    for (int k = 0; k < CFormation::m_Destinations.count; k++) {
        CVector* pt = &CFormation::m_Destinations.points[k];
        float ax = pt->x - x;
        float ay = pt->y - y;
        float dk = sqrtf(ax * ax + ay * ay);
        int found = -1;
        float best = g_8a2290;
        if (n > 0) {
            for (int i = 0; i < CFormation::m_Peds.count; i++) {
                if (CFormation::m_aFinalPedLinkToDestinations[i] < 0) {
                    CVector* pp = Pos_6c7((CEntity*)CFormation::m_Peds.peds[i]);
                    float bx = pp->x - x;
                    float by = pp->y - y;
                    float d0 = sqrtf(bx * bx + by * by);
                    if (dk <= d0 + g_8a1dc0) {
                        float cx = pp->x - pt->x;
                        float cy = pp->y - pt->y;
                        float d1 = sqrtf(cx * cx + cy * cy);
                        float q = 1.0f - (d1 + dk - d0) / d0;
                        if (best < q) {
                            found = i;
                            best = q;
                        }
                    }
                }
                n = CFormation::m_Peds.count;
            }
            if (found > -1)
                CFormation::m_aFinalPedLinkToDestinations[found] = k;
        }
    }
}

// the entities of CFormation::m_DestinationPeds shared out among the peds, each to its nearest (ceil(n / entities), at
// least 2, per entity)
// 0x6c9090
void CFormation::DistributeDestinations_PedsToAttack(CPedList* peds) {
    CFormation::m_Peds = *peds;
    if (!CFormation::m_Peds.count)
        return;
    for (int i = 0; i < 8; i++)
        CFormation::m_aFinalPedLinkToDestinations[i] = -1;
    int per = (int)(float)ceil((float)peds->count / (float)CFormation::m_DestinationPeds.count);
    if (per < 2)
        per = 2;
    int left[30];
    for (int i = 0; i < CFormation::m_DestinationPeds.count; i++)
        left[i] = per;
    int bestPed, bestEnt;
    for (int done = 0; done < peds->count; done++) {
        float best = g_8a23c0;
        for (int i = 0; i < peds->count; i++) {
            if (CFormation::m_aFinalPedLinkToDestinations[i] < 0) {
                for (int k = 0; k < CFormation::m_DestinationPeds.count; k++) {
                    if (left[k] > 0) {
                        CVector* e = Pos_6c7((CEntity*)CFormation::m_DestinationPeds.peds[k]);
                        CVector* p = Pos_6c7((CEntity*)peds->peds[i]);
                        float dx = p->x - e->x;
                        float dy = p->y - e->y;
                        float dist = sqrtf(dy * dy + dx * dx);
                        if (dist < best) {
                            best = dist;
                            bestPed = i;
                            bestEnt = k;
                        }
                    }
                }
            }
        }
        left[bestEnt]--;
        CFormation::m_aFinalPedLinkToDestinations[bestPed] = bestEnt;
    }
}

// points beside the still vehicles (shorter than 1.5) and beside the objects that 0x5b8cf0 accepts
// within maxDist of (x, y, z)
// 0x6c9260
void CFormation::FindCoverPoints(float x, float y, float z, float maxDist) {
    ClearPoints_6c7();
    for (int i = gVehiclePool->size; i;) {
        i--;
        CVehicle* v = gVehiclePool->GetAt(i);
        if (v && v->m_nVehicleType == 0) { // the vehicle's type (0: automobile)
            float speed = sqrtf(v->m_moveSpeed[2] * v->m_moveSpeed[2] + v->m_moveSpeed[0] * v->m_moveSpeed[0] + v->m_moveSpeed[1] * v->m_moveSpeed[1]);
            CColModel* col = (CColModel*)gModelInfos[v->m_modelIndex]->m_pColModel;
            if (speed < 0.005f && col->m_vecMax.z < 1.5f) {
                CPointList pts;
                pts.count = 0;
                col = (CColModel*)gModelInfos[v->m_modelIndex]->m_pColModel;
                FindCoverPointsBehindBox(&pts, x, y, z, v->m_matrix, &col->m_boundSphereCenter, &col->m_vecMin, &col->m_vecMax, maxDist);
                for (int k = 0; k < pts.count; k++)
                    Add_6c7(pts.points[k]);
            }
        }
    }
    for (int i = gObjectPool->size; i;) {
        i--;
        CObject* o = gObjectPool->GetAt(i);
        if (o && 0.949999988079071 < o->m_matrix->up.z && o->CanBeUsedToTakeCoverBehind()) {
            CVector p = *Pos_6c7(o);
            float dx = p.x - x;
            float dy = p.y - y;
            if (sqrtf(dx * dx + dy * dy) < maxDist) {
                CVector d = V3(dx, dy, p.z - z);
                d.Normalise();
                Add_6c7(V3(d.x + p.x, d.y + p.y, d.z + p.z));
            }
        }
    }
}
