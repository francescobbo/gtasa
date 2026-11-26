#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Placeable.h"
#include <new>
#include <math.h>
#include "Pool.h"

// Unit 0x638000-0x6399c0 (split from unit_627771.cpp; start: medium objmap boundary; objmap's object
// runs on to 0x63d6f0).
struct CPtrListDouble_638 {
    void Flush(); // 0x567f20
};
extern int g_ca3df4_638;                     // 0xca3df4
extern CPtrListDouble_638 gList_ca3e04_638;  // 0xca3e04
// 100 records of 0x1c (names unknown): a type (1: vehicle, 2: object, 3: a model's 2d effect of
// type 9, see 0x638aa0), two bytes, a position and an entity
struct CRec_ca3e08 {
    char used;         // +0x0 the type, 0 = free
    char field_1;      // +0x1
    unsigned char field_2; // +0x2 (heading byte for type 3)
    char pad_3;
    CVector pos;       // +0x4
    CEntity* entity;   // +0x10 registered reference
    int field_14;      // +0x14
    int field_18;      // +0x18
};
extern CRec_ca3e08 gRecs_ca3e08[100];         // 0xca3e08
class CTask;
struct CVehicleSlot_638 { char data[0xa18]; };
struct CObjectSlot_638 { char data[0x19c]; };
extern ObjectPool<CVehicleSlot_638>* gVehiclePool_638; // 0xc018ac
extern ObjectPool<CObjectSlot_638>* gObjectPool_638;   // 0xc018b4
extern unsigned g_c0fd40_638;                          // 0xc0fd40 frame counter
extern unsigned short gScanCode_c100c0_638;            // 0xc100c0
void ClearScanCodes_57c660();                          // 0x57c660 (called when the scan code wraps)
struct CPtrNode_638 { CEntity* item; CPtrNode_638* next; };
extern CPtrNode_638* gSectors_c103f0_638[120 * 120][2]; // 0xc103f0
struct CPtrNodeDouble_638 {
    CEntity* item;            // +0x0
    CPtrNodeDouble_638* next; // +0x4
    CPtrNodeDouble_638* prev; // +0x8
    static void* operator new(unsigned int size); // 0x567e70
    static void operator delete(void* p);         // 0x567e80
};
struct CPtrListDoubleHead_638 { bool IsMemberOfList(CEntity* e); }; // 0x567cb0
extern CPtrNodeDouble_638* gListHead_ca3e04_638;       // 0xca3e04 (gList_ca3e04_638's head) declcheck-ok: the list object is its head pointer
extern char gScriptsOff_abaa48_638;                    // 0xabaa48 (1: scripts not processed)
extern char* gModelInfos_638[20000];                   // 0xb12818
CVector* FindPlayerCoors_638(CVector* out, int player); // 0x560ce0
void* Func_560da0(int player, int a);                  // 0x560da0: player's vehicle?
struct CTaskManager_638 { CTask* Func_6ad8d0(); };     // 0x6ad8d0 the first non-null primary task
void Func_6c7bc0(CTask* t, char* a, char* b);          // 0x6c7bc0
class CUnk_6c7ba2;
CUnk_6c7ba2* Func_6c7bf0(int a0, CUnk_6c7ba2* p1, CUnk_6c7ba2* p2); // 0x6c7bf0 clears both flags
struct CModelInfo2d_638 { char* Get2dEffect(int i); }; // 0x4cec80
struct CObject_638 { bool Func_5b8cf0(); };             // 0x5b8cf0

class CUnk_638000 { // placeholder: class unknown (row 0x638000)
public:
    void Func_639990(int a0);
    char pad_0[0x4];
    int field_4; // +0x4
};

class CUnk_638000_2 { // placeholder: class unknown (row 0x638000)
public:
    void Func_6397f0(int a0, char a1);
    int field_0; // +0x0
    char field_4; // +0x4
};

// 0x638000
void Func_638000() {
    g_ca3df4_638 = 0;
    gList_ca3e04_638.Flush();
    for (int i = 0; i < 100; i++)
        gRecs_ca3e08[i].used = 0;
}

// 0x638030
void Func_638030(CEntity* e) {
    for (int i = 0; i < 100; i++) {
        CRec_ca3e08* r = &gRecs_ca3e08[i];
        if (r->used && e == r->entity) {
            if (r->entity)
                r->entity->CleanUpOldReference((void**)&r->entity);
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
        CRec_ca3e08* r = &gRecs_ca3e08[i];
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
            d = sqrt(dx * dx + dy * dy + dz * dz);
            if (d < 2.0f && (unsigned char)(r->field_2 - b - 0x20) > 0xbf)
                return;
        }
    }
    int i = 0;
    while (gRecs_ca3e08[i].used)
        i++;
    g_ca3df4_638++;
    CRec_ca3e08* r = &gRecs_ca3e08[i];
    r->used = (char)type;
    r->field_2 = b;
    r->field_1 = a;
    r->field_14 = 0;
    r->field_18 = 0;
    r->entity = e;
    if (e && !(e->m_type == 1 && ((unsigned char*)e)[0x2e] == 0))
        e->Func_568e60((void**)&r->entity);
    if (pos)
        r->pos = *pos;
}

// a record (type 3) for every 2d effect of type 9 of the entity's model, at its world position
// 0x638aa0
void Func_638aa0(CEntity* e) {
    char* mi = gModelInfos_638[e->m_modelIndex];
    int n = (unsigned char)mi[0xd];
    for (int i = 0; i < n; i++) {
        char* fx = ((CModelInfo2d_638*)mi)->Get2dEffect(i);
        if (fx[0xc] != 9)
            continue;
        CVector dir;
        dir.x = *(float*)(fx + 0x10);
        dir.y = *(float*)(fx + 0x14);
        dir.z = 0.0f;
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix(e->m_matrix);
        }
        CVector tmp;
        CVector w = *Func_5b3260(&tmp, e->m_matrix, &dir);
        float ang = atan2(-w.x, w.y);
        unsigned char heading = (unsigned char)(int)(ang * 40.743663787841797);
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix(e->m_matrix);
        }
        CVector p;
        Func_5b3320(&p, e->m_matrix, (CVector*)fx);
        Func_638870(3, e, &p, fx[0x18], heading);
    }
}

// whether the entity's bounding sphere comes within 30 of the player
// 0x638bc0
bool Func_638bc0(CEntity* e) {
    CVector tmp;
    CVector* pp = FindPlayerCoors_638(&tmp, -1);
    CVector c;
    CVector* bc = e->GetBoundCentre(&c);
    float dx = bc->x - pp->x;
    float dy = bc->y - pp->y;
    float dz = bc->z - pp->z;
    float d = sqrt(dx * dx + dy * dy + dz * dz);
    char* col = *(char**)(gModelInfos_638[e->m_modelIndex] + 0x14);
    if (*(float*)(col + 0x24) + 30.0 > d)
        return true;
    return false;
}

static void AddToListHead_639(CEntity* e) {
    CPtrNodeDouble_638* n = new CPtrNodeDouble_638;
    if (n)
        n->item = e;
    n->prev = 0;
    n->next = gListHead_ca3e04_638;
    if (gListHead_ca3e04_638)
        gListHead_ca3e04_638->prev = n;
    gListHead_ca3e04_638 = n;
}

// per frame: drops stale records; every 32 frames (phases 0x1a, 0x1c) adds the slow vehicles /
// upright objects near the player, every 8 frames (phase 5) refreshes the entity list at 0xca3e04
// from the sectors around the player (adding at most one entity per call)
// 0x6391f0
void Func_6391f0() {
    if (gScriptsOff_abaa48_638 == 1)
        return;
    for (int i = 0; i < 100; i++) {
        CRec_ca3e08* r = &gRecs_ca3e08[i];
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
                float* v = (float*)((char*)e + 0x44);
                float m = sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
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
    unsigned phase = g_c0fd40_638 & 0x1f;
    if (phase == 0x1a) {
        ObjectPool<CVehicleSlot_638>* pool = gVehiclePool_638;
        for (int i = pool->size; i;) {
            i--;
            if (PoolIsFree(pool, i))
                continue;
            CEntity* v = (CEntity*)&pool->objects[i];
            if (!v || *(int*)((char*)v + 0x590))
                continue;
            float* sp = (float*)((char*)v + 0x44);
            float m = sqrt(sp[0] * sp[0] + sp[1] * sp[1] + sp[2] * sp[2]);
            if (!(m < 0.005f) || !(((unsigned char*)v)[0x42e] & 4))
                continue;
            CVector* vp = v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement;
            CVector tmp;
            CVector* pp = FindPlayerCoors_638(&tmp, -1);
            float dx = pp->x - vp->x;
            float dy = pp->y - vp->y;
            float d = sqrt(dx * dx + dy * dy);
            if (d < 25.0)
                Func_638870(2, v, 0, 0, 0xff);
        }
    } else if (phase == 0x1c) {
        ObjectPool<CObjectSlot_638>* pool = gObjectPool_638;
        for (int i = pool->size; i;) {
            i--;
            if (PoolIsFree(pool, i))
                continue;
            CEntity* o = (CEntity*)&pool->objects[i];
            if (!o || !(o->m_matrix->at.z > 0.95f) || !((CObject_638*)o)->Func_5b8cf0())
                continue;
            CVector* op = o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
            CVector tmp;
            CVector* pp = FindPlayerCoors_638(&tmp, -1);
            float dx = pp->x - op->x;
            float dy = pp->y - op->y;
            float d = sqrt(dx * dx + dy * dy);
            if (d < 25.0)
                Func_638870(1, o, 0, 0, 0xff);
        }
    } else if ((g_c0fd40_638 & 7) == 5) {
        for (CPtrNodeDouble_638* n = gListHead_ca3e04_638; n;) {
            CEntity* e = n->item;
            CPtrNodeDouble_638* next = n->next;
            if (!Func_638bc0(e)) {
                Func_638030(e);
                if (gListHead_ca3e04_638 == n)
                    gListHead_ca3e04_638 = n->next;
                if (n->prev)
                    n->prev->next = n->next;
                if (n->next)
                    n->next->prev = n->prev;
                delete n;
            }
            n = next;
        }
        if (Func_560da0(-1, 0))
            return;
        CVector tmp;
        float x0 = FindPlayerCoors_638(&tmp, -1)->x - 30.0;
        float y0 = FindPlayerCoors_638(&tmp, -1)->y - 30.0;
        float x1 = FindPlayerCoors_638(&tmp, -1)->x + 30.0;
        float y1 = FindPlayerCoors_638(&tmp, -1)->y + 30.0;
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
        if (gScanCode_c100c0_638 < 0xffff) {
            code = gScanCode_c100c0_638 + 1;
        } else {
            ClearScanCodes_57c660();
            code = 1;
        }
        gScanCode_c100c0_638 = code;
        for (int y = iy0; y <= iy1; y++) {
            for (int x = ix0; x <= ix1; x++) {
                int cx = x <= 0 ? 0 : x;
                if (cx >= 119) cx = 119;
                int cy = y <= 0 ? 0 : y;
                if (cy >= 119) cy = 119;
                for (CPtrNode_638* n = gSectors_c103f0_638[cy * 120 + cx][0]; n; n = n->next) {
                    CEntity* e = n->item;
                    if (*(unsigned short*)((char*)e + 0x2c) == code)
                        continue;
                    *(unsigned short*)((char*)e + 0x2c) = code;
                    if (Func_638bc0(e) && !((CPtrListDoubleHead_638*)&gListHead_ca3e04_638)->IsMemberOfList(e)) {
                        Func_638aa0(e);
                        AddToListHead_639(e);
                        return;
                    }
                    code = gScanCode_c100c0_638;
                }
            }
        }
    }
}

// 16 {ped, byte} slots (0x80 bytes, instance 0xca48f8)
struct CPedSlots_639 {
    void Remove(CPed* ped);  // 0x6397c0
    void Update(CPed* ped);  // 0x639840
    struct { CPed* ped; char state; char pad[3]; } slots[16];
};
extern CPedSlots_639* gPedSlots_ca48f8; // 0xca48f8

// 0x6397c0
void CPedSlots_639::Remove(CPed* ped) {
    for (int i = 0; i < 16; i++) {
        if (slots[i].ped == ped) {
            slots[i].ped = 0;
            slots[i].state = 0;
            return;
        }
    }
}

// 0x6397f0
void CUnk_638000_2::Func_6397f0(int a0, char a1) {
    if (field_0) {
        field_0 = a0;
        field_4 = a1;
    }
}

// 0x639840
void CPedSlots_639::Update(CPed* ped) {
    for (int i = 0; i < 16; i++) {
        if (slots[i].ped == ped) {
            slots[i].ped = 0;
            slots[i].state = 0;
            break;
        }
    }
    CTask* t = ((CTaskManager_638*)((char*)ped->m_intelligence + 4))->Func_6ad8d0();
    if (!t)
        return;
    char a = 0, b = 0;
    Func_6c7bc0(t, &a, &b);
    if (!b) {
        char c = 0, d = 0;
        Func_6c7bf0((int)t, (CUnk_6c7ba2*)&c, (CUnk_6c7ba2*)&d);
        if (!d) {
            char e = 0, f = 0;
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
CPedSlots_639* GetPedSlots_639950() {
    if (!gPedSlots_ca48f8) {
        CPedSlots_639* p = (CPedSlots_639*)operator new(0x80);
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
void CUnk_638000::Func_639990(int a0) { field_4 = a0; }
