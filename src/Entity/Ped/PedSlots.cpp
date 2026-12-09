// Boundary: unproven: objmap medium confidence; kept whole (CPedSlots, CPedSlot, CCoverPoint and the Func_638xxx helpers)
#include <windows.h>
#include "RdataConsts.h"
#include "DraftArg.h"
#include "TaskManager.h"
#include <string.h>
#include <stdio.h>
#include "Object.h"
#include "Ped.h"
#include "Common.h"
#include "Vehicle.h"
#include <new>
#include <math.h>
#include "Pool.h"
#include "Task.h"
#include "BaseModelInfo.h"
#include "PedSlots.h"
#include "PtrList.h"
#include "PtrListDouble.h"
#include "CoverPoint.h"
#include "Timer.h"
#include "FormationHelpers.h"
#include "Sector.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Pools.h"
#include "ColModel.h"
#include "PedIntelligence.h"
#include "C2dEffect.h"
#include "Formation.h"
int g_ca3df4_638; // 0xca3df4

// Unit 0x638000-0x6399c0 (split from Entity/Ped/PlayerPedControl.cpp; start: medium objmap boundary; objmap's object
// runs on to 0x63d6f0).
extern CPtrListDouble gList; // 0xca3e04
CCoverPoint gCoverPoints[100]; // 0xca3e08
class CTask;
extern unsigned short gScanCode;                   // 0xc100c0
void ClearScanCodes();                             // 0x57c660 (called when the scan code wraps)
CVector* FindPlayerCoors_560ce0(CVector* out, int player); // 0x560ce0
char* Func_6c7bf0(CTask* a0, char* p1, char* p2);             // 0x6c7bf0 clears both flags


// 0x638000
void Func_638000() {
    g_ca3df4_638 = 0;
    gList.Flush();
    for (int i = 0; i < 100; i++)
        gCoverPoints[i].used = 0;
}

// 0x638030
void Func_638030(CEntity* e) {
    for (int i = 0; i < 100; i++) {
        CCoverPoint* r = &gCoverPoints[i];
        if (r->used && e == r->entity) {
            if (r->entity)
                r->entity->CleanUpOldReference((CEntity**)&r->entity);
            g_ca3df4_638--;
            r->used = 0;
            r->entity = 0;
        }
    }
}

// adds a record unless one of the same type/entity/position exists or one lies too close
// 0x638870
void Func_638870(int type, CEntity* e, CVector* pos, char a, unsigned char b) {
    if (g_ca3df4_638 >= 100)
        return;
    for (int i = 0; i < 100; i++) {
        CCoverPoint* r = &gCoverPoints[i];
        char t = r->used;
        if (t == type) {
            switch (type) {
                case 1:
                case 2:
                    if (e == r->entity)
                        return;
                    break;
                case 3:
                    if (pos->x == r->pos.x && pos->y == r->pos.y && pos->z == r->pos.z)
                        return;
                    break;
            }
        }
        if (t) {
            CVector p; // sic: left unset when neither pos nor e is given
            if (pos)
                p = *pos;
            else if (e)
                p = *e->GetPosition();
            float dx = r->pos.x - p.x;
            float dy = r->pos.y - p.y;
            float dz = r->pos.z - p.z;
            float d = sqrt(dx * dx + dy * dy + dz * dz);
            if (d < 0.8)
                return;
            d = sqrt(+(dx * dx + dy * dy + dz * dz)); // sic: the original computes the sum and sqrt again (no CSE)
            if (d < 2.0f && (unsigned char)(r->field_2 - b - 0x20) > 0xbf)
                return;
        }
    }
    int i = 0;
    while (gCoverPoints[i].used)
        i++;
    g_ca3df4_638++;
    CCoverPoint* r = &gCoverPoints[i];
    r->used = (char)type;
    r->field_2 = b;
    r->field_1 = a;
    r->m_CoveredPeds[0] = 0;
    r->m_CoveredPeds[1] = 0;
    r->entity = e;
    if (e && !(e->m_type == 1 && e->m_IplIndex == 0))
        e->RegisterReference((CEntity**)&r->entity);
    if (pos)
        r->pos = *pos;
}

// a record (type 3) for every 2d effect of type 9 of the entity's model, at its world position
// 0x638aa0
void Func_638aa0(CEntity* e) {
    CBaseModelInfo* mi = gModelInfos[e->m_modelIndex];
    int n = mi->m_n2dfxCount;
    for (int i = 0; i < n; i++) {
        C2dEffect* fx = mi->Get2dEffect(i);
        if (fx->type != 9)
            continue;
        CVector dir;
        dir.x = fx->u.t9.f[0];
        dir.y = fx->u.t9.f[1];
        dir.z = 0.0f;
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix(e->m_matrix);
        }
        CVector tmp;
        CVector w = *Multiply3x3_MV(&tmp, e->m_matrix, &dir);
        float ang = atan2(-w.x, w.y);
        unsigned char heading = (unsigned char)(int)(ang * 40.743663787841797);
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix(e->m_matrix);
        }
        CVector p;
        MultiplyMatrixWithVector(&p, e->m_matrix, &fx->pos);
        Func_638870(3, e, &p, fx->u.t9.b, heading);
    }
}

// whether the entity's bounding sphere comes within 30 of the player
// 0x638bc0
bool Func_638bc0(CEntity* e) {
    CVector tmp;
    CVector* pp = FindPlayerCoors_560ce0(&tmp, -1);
    CVector c;
    CVector* bc = e->GetBoundCentre(&c);
    float dx = bc->x - pp->x;
    float dy = bc->y - pp->y;
    float dz = bc->z - pp->z;
    float d = sqrt(dx * dx + dy * dy + dz * dz);
    CColModel* col = gModelInfos[e->m_modelIndex]->m_pColModel;
    if (col->m_boundSphere.m_radius + 30.0 > d)
        return true;
    return false;
}

static void AddToListHead_639(CEntity* e) {
    gList.InsertItem((CPhysical*)e);
}

// 0x638c60
// Walks gCoverPoints (100 records of 0x1c bytes), keeps the nearest point that passes the type tests,
// then registers param_1 in its slot list. Order and calls follow the asm (638c60-638f60):
// P = the point's position (entity matrix pos for used 1/2, record pos for used 3).
// The original calls GetPosition() at each use (5 calls) and sqrt 3 times; the two sqrt results for
// param_2 (d2 from ref, d3 from P) are computed but their use is not traced yet (asm 638e9c-638ee8).
CCoverPoint* Func_638c60(CEntity* param_1, float* param_2, char param_3) {
    float best = 99999.9f;
    int bestIdx = -1;
    int slot = 0;
    for (int i = 0; i < 100; i++) {
        CCoverPoint* r = &gCoverPoints[i];
        if ((unsigned char)(r->used - 1) < 3 && r->entity == 0) {
            g_ca3df4_638--;
            r->used = 0;
        }
        if (r->used != 0) {
            bool skip;
            if (r->used == 2 && r->m_CoveredPeds[0] != 0) {
                skip = r->m_CoveredPeds[1] == 0;
            } else {
                skip = r->used != 2 && r->m_CoveredPeds[0] != 0;
            }
            if (!skip) {
                float z, px, py;
                if (r->used == 3) {
                    px = r->pos.x;
                    py = r->pos.y;
                    z = r->pos.z;
                    // 0x854480 = sin, 0x854350 = cos of the heading byte * 0x8a3468 (x87 argument)
                    float dx = param_2[0] - r->pos.x, dy = param_2[1] - r->pos.y, dz = param_2[2] - r->pos.z;
                    float ang = (float)(r->field_2 * 0.02454369328916073);
                    float sn = (float)sin(ang);
                    float ns = -sn;
                    float cs = (float)cos(ang);
                    if (cs * dy + ns * dx + dz * 0.0 <= 0.0f) {
                        goto next;
                    }
                } else {
                    CVector* ent = r->entity->m_matrix ? &r->entity->m_matrix->pos
                                                       : (CVector*)&r->entity->m_placement;
                    px = ent->x;
                    py = ent->y;
                    z = ent->z;
                }
                // asm 638da6-638dcf: ref.z - z is read again in both arms of the sign test; there is
                // no fabs in the asm, so the 4.0 test below sees the signed value (sic).
                float dz = ((CEntity*)(intptr_t)param_1)->GetPosition()->z - z;
                if (dz < 0.0f) {
                    dz = ((CEntity*)(intptr_t)param_1)->GetPosition()->z - z;
                } else {
                    dz = -(z - ((CEntity*)(intptr_t)param_1)->GetPosition()->z);
                }
                if (dz < 4.0) {
                    CVector* ref = ((CEntity*)(intptr_t)param_1)->GetPosition();
                    float dx = ref->x - px;
                    float dy = ref->y - py;
                    float d = sqrtf(dx * dx + dy * dy);
                    if (d < 15.0) {
                        CVector* ref2 = ((CEntity*)(intptr_t)param_1)->GetPosition();
                        float ex = ref2->x - param_2[0];
                        float ey = ref2->y - param_2[1];
                        float d2 = sqrtf(ex * ex + ey * ey);
                        float fx = px - param_2[0];
                        float fy = py - param_2[1];
                        float d3 = sqrtf(fx * fx + fy * fy);
                        volatile float sqrtSink = d2 + d3; // keeps the two sqrt calls (see above)
                        (void)sqrtSink;
                        if (d < best || param_3 != 0) {
                            if (param_3 == 0 || d < best) {
                                bestIdx = i;
                                best = d;
                            }
                        }
                    }
                }
            }
        }
    next:
        slot++;
    }
    if (bestIdx < 0) return 0;
    CCoverPoint* out = &gCoverPoints[bestIdx];
    CPed** s = &out->m_CoveredPeds[0];
    // asm 638f20-638f4a: two slots; equal -> return; empty -> store and register (one call site)
    for (int k = 0; k < 2; k++) {
        if (s[k] == (CPed*)(intptr_t)param_1) return out;
        if (s[k] == 0) {
            s[k] = (CPed*)(intptr_t)param_1;
            ((CEntity*)(intptr_t)param_1)->RegisterReference((CEntity**)(&s[k]));
            break;
        }
    }
    return out;
}


// 0x638f60
// draft: for record r (owner `who`), writes the point of its entity (type 1), the nearest of two
// candidate points (type 2) or its own position (type 3) to out. Returns false when no point fits.
bool Func_638f60(CCoverPoint* r, CEntity* who, float* from, float* out) {
    if ((CEntity*)r->m_CoveredPeds[1] != who && (CEntity*)r->m_CoveredPeds[0] != who) return false;
    switch (r->used) {
        case 1: {
            CEntity* e = r->entity;
            if (!e) return false;
            CColModel* col = gModelInfos[e->m_modelIndex]->m_pColModel;
            float c = col->m_vecMax.x;
            float d = col->m_vecMax.y;
            float h = (c <= d ? d : c) + (float)0.4000000059604645;
            CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
            float v[3] = {from[0] - p->x, from[1] - p->y, 0.0f};
            ((CVector*)v)->Normalise(); // 0x5b3380
            out[0] = p->x - h * v[0];
            out[1] = p->y - h * v[1];
            out[2] = p->z - h * v[2];
            return true;
        }
        case 2: {
            CEntity* e = r->entity;
            if (!e) return false;
            CColModel* col = gModelInfos[e->m_modelIndex]->m_pColModel;
            CPointList rr;
            CFormation::FindCoverPointsBehindBox(&rr, from[0], from[1], from[2], e->m_matrix, &col->m_boundSphere.m_center,
                        &col->m_vecMin, &col->m_vecMax, 1000000.0f);
            if (rr.count != 2) return false;
            CVector* p = who->m_matrix ? &who->m_matrix->pos : (CVector*)&who->m_placement;
            float dx1 = rr.points[0].x - p->x, dy1 = rr.points[0].y - p->y;
            float dx2 = rr.points[1].x - p->x, dy2 = rr.points[1].y - p->y;
            float d1 = sqrtf(dx1 * dx1 + dy1 * dy1);
            float d2 = sqrtf(dx2 * dx2 + dy2 * dy2);
            float* src = d2 <= d1 ? &rr.points[1].x : &rr.points[0].x;
            out[0] = src[0];
            out[1] = src[1];
            out[2] = src[2];
            return true;
        }
        case 3:
            out[0] = r->pos.x;
            out[1] = r->pos.y;
            out[2] = r->pos.z;
            return true;
        default:
            return false;
    }
}

// per frame: drops stale records; every 32 frames (phases 0x1a, 0x1c) adds the slow vehicles /
// upright objects near the player, every 8 frames (phase 5) refreshes the entity list at 0xca3e04
// from the sectors around the player (adding at most one entity per call)
// 0x6391f0
void Func_6391f0() {
    if (gReplayMode == 1)
        return;
    for (int i = 0; i < 100; i++) {
        CCoverPoint* r = &gCoverPoints[i];
        switch (r->used) {
            case 1: {
                CEntity* e = r->entity;
                if (e) {
                    if (!e->m_matrix) {
                        e->AllocateMatrix();
                        e->m_placement.UpdateMatrix(e->m_matrix);
                    }
                    if (!(e->m_matrix->at.z < 0.9f))
                        continue;
                }
                break;
            }
            case 2: {
                CEntity* e = r->entity;
                if (e) {
                    CVector* v = &((CPhysical*)e)->m_vecMoveSpeed; // case 2: a physical (an object)
                    float m = sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
                    if (!(m > 0.01f))
                        continue;
                }
                break;
            }
            case 3:
                if (r->entity)
                    continue;
                break;
            default:
                continue;
        }
        g_ca3df4_638--;
        r->used = 0;
    }
    unsigned phase = gFrameCounter & 0x1f;
    if (phase == 0x1a) {
        ObjectPool<CVehiclePoolSlot>* pool = gVehiclePool;
        for (int i = pool->size; i;) {
            i--;
            if (pool->flags[i].free)
                continue;
            CEntity* v = &pool->objects[i];
            if (!v || ((CVehicle*)v)->m_nVehicleType) // vehicle pool slot
                continue;
            CVector* sp = &((CVehicle*)v)->m_vecMoveSpeed;
            float m = sqrt(sp->x * sp->x + sp->y * sp->y + sp->z * sp->z);
            if (!(m < 0.005f) || !(((CVehicle*)v)->m_vehicleLowerFlagBytes[2] & 4))
                continue;
            CVector* vp = v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement;
            CVector tmp;
            CVector* pp = FindPlayerCoors_560ce0(&tmp, -1);
            float dx = pp->x - vp->x;
            float dy = pp->y - vp->y;
            float d = sqrt(dx * dx + dy * dy);
            if (d < 25.0)
                Func_638870(2, v, 0, 0, 0xff);
        }
    } else if (phase == 0x1c) {
        ObjectPool<CCutsceneObject>* pool = gObjectPool;
        for (int i = pool->size; i;) {
            i--;
            if (pool->flags[i].free)
                continue;
            CEntity* o = &pool->objects[i];
            if (!o || !(o->m_matrix->at.z > 0.95f) || !((CObject*)o)->CanBeUsedToTakeCoverBehind())
                continue;
            CVector* op = o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
            CVector tmp;
            CVector* pp = FindPlayerCoors_560ce0(&tmp, -1);
            float dx = pp->x - op->x;
            float dy = pp->y - op->y;
            float d = sqrt(dx * dx + dy * dy);
            if (d < 25.0)
                Func_638870(1, o, 0, 0, 0xff);
        }
    } else if ((gFrameCounter & 7) == 5) {
        for (CPtrNodeDouble* n = gList.first; n;) {
            CEntity* e = (CEntity*)n->item;
            CPtrNodeDouble* next = n->next;
            if (!Func_638bc0(e)) {
                Func_638030(e);
                if (gList.first == n)
                    gList.first = n->next;
                if (n->prev)
                    n->prev->next = n->next;
                if (n->next)
                    n->next->prev = n->prev;
                delete n;
            }
            n = next;
        }
        if (FindPlayerVehicle(-1, false))
            return;
        CVector tmp;
        float x0 = FindPlayerCoors_560ce0(&tmp, -1)->x - 30.0;
        float y0 = FindPlayerCoors_560ce0(&tmp, -1)->y - 30.0;
        float x1 = FindPlayerCoors_560ce0(&tmp, -1)->x + 30.0;
        float y1 = FindPlayerCoors_560ce0(&tmp, -1)->y + 30.0;
        float t = x0 / 50.0 + 60.0;
        t = floor(t);
        int ix0 = (int)t;
        ix0 = ix0 <= 0 ? 0 : ix0;
        t = y0 / 50.0 + 60.0;
        t = floor(t);
        int iy0 = (int)t;
        iy0 = iy0 <= 0 ? 0 : iy0;
        t = x1 / 50.0 + 60.0;
        t = floor(t);
        int ix1 = (int)t;
        if (ix1 >= 119)
            ix1 = 119;
        t = y1 / 50.0 + 60.0;
        t = floor(t);
        int iy1 = (int)t;
        if (iy1 >= 119)
            iy1 = 119;
        unsigned short code;
        if (gScanCode < 0xffff) {
            code = gScanCode + 1;
        } else {
            ClearScanCodes();
            code = 1;
        }
        gScanCode = code;
        for (int y = iy0; y <= iy1; y++) {
            for (int x = ix0; x <= ix1; x++) {
                int cx = x <= 0 ? 0 : x;
                if (cx >= 119) cx = 119;
                int cy = y <= 0 ? 0 : y;
                if (cy >= 119) cy = 119;
                for (CPtrNode* n = gSectors[cy * 120 + cx].buildings.head; n; n = n->next) {
                    CEntity* e = (CEntity*)n->item;
                    if (e->m_ScanCode == code)
                        continue;
                    e->m_ScanCode = code;
                    if (Func_638bc0(e) && !gList.AsPtrList()->IsMember(e)) {
                        Func_638aa0(e);
                        AddToListHead_639(e);
                        return;
                    }
                    code = gScanCode;
                }
            }
        }
    }
}

CPedSlots* gPedSlots_ca48f8; // 0xca48f8

// 0x6397c0
void CPedSlots::Remove(CPed* ped) {
    for (int i = 0; i < 16; i++) {
        if (slots[i].ped == ped) {
            slots[i].ped = 0;
            slots[i].state = 0;
            return;
        }
    }
}

// 0x6397f0
void CPedSlot::Func_6397f0(CPed* a0, char a1) {
    if (ped) {
        ped = a0;
        state = a1;
    }
}

// 0x639840
void CPedSlots::Update(CPed* ped) {
    for (int i = 0; i < 16; i++) {
        if (slots[i].ped == ped) {
            slots[i].ped = 0;
            slots[i].state = 0;
            break;
        }
    }
    CTask* t = (&ped->m_intelligence->m_TaskMgr)->Func_6ad8d0();
    if (!t)
        return;
    bool a = false, b = false;
    Func_6c7bc0(t, &a, &b);
    if (!b) {
        char c = 0, d = 0;
        Func_6c7bf0(t, &c, &d);
        if (!d) {
            bool e = false, f = false;
            Func_6c7bc0(t, &e, &f);
            if (f && slots[0].ped) { // sic: slot 0, not a free slot
                slots[0].state = 7;
                slots[0].ped = ped;
            }
            return;
        }
    }
    if (slots[0].ped) { // sic
        slots[0].state = 3;
        slots[0].ped = ped;
    }
}

// 0x639950
CPedSlots* GetPedSlots() {
    if (!gPedSlots_ca48f8) {
        CPedSlots* p = new CPedSlots;
        if (p) {
            for (int i = 0; i < 16; i++) {
                p->slots[i].ped = 0;
                p->slots[i].state = 0;
            }
            gPedSlots_ca48f8 = p;
            return p;
        }
        gPedSlots_ca48f8 = 0;
    }
    return gPedSlots_ca48f8;
}

// 0x639990
void CTask::SetParent(CTask* a0) { m_Parent = a0; }


// 0x638080
void Func_638080(float* param_1, unsigned short* param_2, unsigned int* param_3, CVector* param_4) {
    CVector* pfVar1;
    CVector* pVar2;
    unsigned int uVar3;
    unsigned int uVar4;

    uVar4 = (unsigned int)*param_2;
    uVar3 = *param_3;
    if (((uVar4 == uVar3) || (uVar4 == param_3[1])) &&
        ((uVar4 = (unsigned int)param_2[1], uVar4 == uVar3 || (uVar4 == param_3[1])))) {
        uVar4 = (unsigned int)param_2[2];
    }
    pfVar1 = &param_4[uVar3];
    pVar2 = &param_4[uVar4];
    *param_1 = pVar2->x - pfVar1->x;
    param_1[1] = pVar2->y - pfVar1->y;
    param_1[2] = pVar2->z - pfVar1->z;
    return;
}

// 0x6380e0
// draft: returns sqrt of the smallest x over the three vertices (idx[0..2] into 12-byte float
// triples). The original also takes y-minima on the x87 stack; those terms are not traced yet.
float Func_6380e0(unsigned short* idx, float* verts) {
    float mx = verts[idx[0] * 3];
    float x1 = verts[idx[1] * 3];
    float x2 = verts[idx[2] * 3];
    if (x1 <= mx) mx = x1;
    if (x2 <= mx) mx = x2;
    return sqrtf(mx);
}

// 0x6381f0
// param_2: an array of 0xc-byte vertices; the +8 float of the three corners is compared (the z of a CVector, by layout)
void Func_6381f0(unsigned short* param_1, CVector* param_2, unsigned int* param_3, unsigned int* param_4) {
    float* pfVar1;
    float* pfVar2;
    unsigned int uVar3;

    uVar3 = (unsigned int)*param_1;
    pfVar1 = &param_2[uVar3].z;
    pfVar2 = &param_2[param_1[1]].z;
    if ((*pfVar1 < *pfVar2) && (*pfVar1 < param_2[param_1[2]].z)) {
        *param_3 = (unsigned int)param_1[1];
        *param_4 = (unsigned int)param_1[2];
        return;
    }
    if ((*pfVar2 < *pfVar1) && (*pfVar2 < param_2[param_1[2]].z)) {
        *param_3 = uVar3;
        *param_4 = (unsigned int)param_1[2];
        return;
    }
    *param_3 = uVar3;
    *param_4 = (unsigned int)param_1[1];
    return;
}

// 0x6382a0
// draft: for each entry (plane normal at param_4 + 12*i, vertex indices at param_1 + 8*i), finds
// where the segment (param_5..7) -> (param_8..10) crosses the plane through vertex a, and returns
// 1 when that point lies inside the triangle a, b, c. The 3-edge inside test is simplified: the
// original's cross-product helper and its sign choices are not reproduced yet.
unsigned int Func_6382a0(unsigned short* param_1, int param_2, CVector* param_3, CVector* param_4,
                         float param_5, float param_6, float param_7, float param_8,
                         float param_9, float param_10) {
    unsigned int i = 0;
    if (0 < param_2) {
        CVector* n = param_4; // the normal of entry i: n->x, n->y, n->z (was the float* at its +8, i.e. n[-2], n[-1], n[0])
        unsigned short* idx = param_1 + 2; // was param_1 + 4 bytes
        do {
            CVector* a = &param_3[(unsigned int)idx[-2]];
            CVector* b = &param_3[(unsigned int)idx[-1]];
            CVector* c = &param_3[(unsigned int)idx[0]];
            float ds = n->z * (param_7 - a->z) + n->x * (param_5 - a->x) + n->y * (param_6 - a->y);
            float de = n->z * (param_10 - a->z) + n->x * (param_8 - a->x) + n->y * (param_9 - a->y);
            if (ds * de < 0.0f) {
                float s = ds < 0.0f ? -ds : ds;
                float e = de < 0.0f ? -de : de;
                float t = s / (e + s);
                float p[3] = {
                    param_5 + (param_8 - param_5) * t,
                    param_6 + (param_9 - param_6) * t,
                    param_7 + (param_10 - param_7) * t,
                };
                CVector ab = CVector(b->x - a->x, b->y - a->y, b->z - a->z);
                CVector bc = CVector(c->x - b->x, c->y - b->y, c->z - b->z);
                CVector ca = CVector(a->x - c->x, a->y - c->y, a->z - c->z);
                CVector pa = CVector(p[0] - a->x, p[1] - a->y, p[2] - a->z);
                CVector pb = CVector(p[0] - b->x, p[1] - b->y, p[2] - b->z);
                CVector pc = CVector(p[0] - c->x, p[1] - c->y, p[2] - c->z);
                CVector c1, c2, c3;
                c1 = CrossProduct(ab, pa); // 0x5b3220 (the original calls it 3 times here)
                c2 = CrossProduct(bc, pb);
                c3 = CrossProduct(ca, pc);
                float d1 = n->x * c1.x + n->y * c1.y + n->z * c1.z;
                float d2 = n->x * c2.x + n->y * c2.y + n->z * c2.z;
                float d3 = n->x * c3.x + n->y * c3.y + n->z * c3.z;
                if (d1 * de > 0.0f && d2 * de > 0.0f && d3 * de > 0.0f) {
                    return 1;
                }
            }
            idx += 4;
            n++;
            i++;
        } while ((int)i < param_2);
    }
    return 0;
}

// 0x638710
void Func_638710(CCoverPoint* param_1) {
    if (((unsigned char)(param_1->used - 1U) < 3) && (param_1->entity == 0)) {
        param_1->used = '\0';
        g_ca3df4_638 = g_ca3df4_638 + -1;
    }
    return;
}

// 0x639810
unsigned char CPedSlots::GetState(CPed* ped) {
    unsigned char state = 0;
    for (int i = 0; i < 16; i++) {
        if (slots[i].ped == ped) {
            state = slots[i].state;
            break;
        }
    }
    return state;
}


// 0x638830
void CCoverPoint::Func_638830(CPed* ped) {
    CPed* param_2 = ped;
    CCoverPoint* param_1 = this;
    CPed* iVar1;
    CPed** piVar2;
    int iVar3;

    piVar2 = &param_1->m_CoveredPeds[0];
    iVar3 = 2;
    do {
        iVar1 = *piVar2;
        if (iVar1 == param_2) {
            if (iVar1 != 0) {
                ((CEntity*)(iVar1))->CleanUpOldReference((CEntity**)piVar2);
            }
            *piVar2 = 0;
        }
        piVar2 = piVar2 + 1;
        iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
    return;
}

// 0x6387f0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CCoverPoint::Func_6387f0(CPed* ped) {
    CPed* param_2 = ped;
    int iVar1;
    CPed** piVar2;

    iVar1 = 0;
    piVar2 = &m_CoveredPeds[0];
    while (true) {
        if (*piVar2 == param_2) {
            return;
        }
        if (*piVar2 == 0) break;
        iVar1 = iVar1 + 1;
        piVar2 = piVar2 + 1;
        if (1 < iVar1) {
            return;
        }
    }
    piVar2 = &m_CoveredPeds[0] + iVar1;
    *piVar2 = param_2;
    ((CEntity*)param_2)->RegisterReference((CEntity**)piVar2);
    return;
}

// 0x638680
// Byte angle from atan2(-a, b): 256 steps per turn, truncated. The original sets the x87
// round-to-zero mode by hand; the C cast already truncates. Only al is meaningful.
unsigned short Func_638680(float a, float b) {
    float r = atan2f(-a, b);
    return (unsigned char)(int)(r * 40.7436637878418);
}

// 0x6386c0
// Writes a unit direction from a byte angle: p[0] = -sin, p[1] = cos, p[2] = 0. Angle = byte * 2pi/256.
float* Func_6386c0(float* p, unsigned char a) {
    float ang;
    p[2] = 0.0f;
    ang = (float)((int)a * 0.02454369328916073);
    p[0] = -sinf(ang);
    p[1] = cosf(ang);
    return p;
}


// 0x638730
// Record test: frees a type 1-3 record whose entity is gone, then returns 1 unless the point
// lies on the back side (dot with the record's direction <= threshold) of a type-3 record.
unsigned char Func_638730(CCoverPoint* rec, float x, float y, float z) {
    float dx, dy, dz;
    float buf[3];
    float* dir;

    if (rec == 0) {
        return 0;
    }
    if ((unsigned char)(rec->used - 1) < 3 && rec->entity == 0) {
        rec->used = 0;
        g_ca3df4_638--;
    }
    if (rec->used == 0) {
        return 0;
    }
    if (rec->used == 3) {
        dx = x - rec->pos.x;
        dy = y - rec->pos.y;
        dz = z - rec->pos.z;
        dir = Func_6386c0(buf, rec->field_2);
        if (dir[1] * dy + dir[0] * dx + dir[2] * dz > 0.0f) {
            return 1;
        }
        return 0;
    }
    return 1;
}
