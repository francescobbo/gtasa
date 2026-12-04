#include "tasks/TaskSimpleClasses.h"
#include "DraftArg.h"
#include "tasks/TaskComplexClasses.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "AutoPilot.h"
#include "QuadTreeSearch.h"
#include "MenuMgr.h"
#include "CarPathLink.h"
#include "QuadTreeNode.h"
#include "Intel.h"
#include "Vehicle.h"
#include "EventGroup.h"
#include "Camera.h"
#include "Vector.h"
#include <math.h>
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Pool.h"
#include "StreamingInfo_407.h"
#include "ColModel_41a.h"
#include "Task.h"
#include "events/EventClasses.h"
void Func_853dfa(int); // 0x853dfa

// Unit 0x41b0e0-0x422040 (split from unit_40418d.cpp; start: low, objmap's 0x41b0f0 moved down to
// FindColSlot): collision store (slots, required cols, quad tree) and the global col models; the tail
// (0x41cac0-0x422040) is probably more objects.
bool ColAccelIsCached(); // 0x5cd100

// Collision file slots (0x2c bytes): bounds, model range, flags (from 0x41bed0).
struct CColDef_41b {
    float left, bottom, right, top; // +0x0
    char pad_10[0x12];
    short minId, maxId; // +0x22: 0x7fff / -0x8000 until models are added
    short field_26;     // +0x26
    short field_28;     // +0x28
    char procedural;    // +0x2a: procobj / proc_int*
    char interior;      // +0x2b: interior files (int_*, gen_int*, savehous, ...)
};
struct CColPool_41bd30 : ObjectPool<CColDef_41b> {
    __declspec(noinline) CColPool_41bd30(int n, const char* name); // 0x41bd30
    bool ownsArrays;                                               // +0x10
};
class CUnk_41b0e0_t442540 { // placeholder: layout of CUnk_440b90_3 (copy of 0x442540)
public:
    CUnk_41b0e0_t442540* Func_41be60(char a0);
    int field_0;   // +0x0
    int field_4;   // +0x4
    int field_8;   // +0x8
    int field_c;   // +0xc
    char field_10; // +0x10
};

class CUnk_41b0e0_t4681d0 { // placeholder: layout of CUnk_466292_3 (copy of 0x4681d0)
public:
    void Func_421c80(float a0, float a1, float a2);
    float field_0; // +0x0
    float field_4; // +0x4
    float field_8; // +0x8
};

class CUnk_41b0e0_t7055e0 { // placeholder: layout of CUnk_70556b (copy of 0x7055e0)
public:
    float Func_41c710();
    short field_0;          // +0x0
    short field_2;          // +0x2
    short field_4;          // +0x4
    unsigned short field_6; // +0x6
};

class CUnk_41b0e0_t705600 { // placeholder: layout of CUnk_70556b (copy of 0x705600)
public:
    float Func_41c730();
    short field_0;          // +0x0
    short field_2;          // +0x2
    short field_4;          // +0x4
    unsigned short field_6; // +0x6
};

// col slot by name: always -1 in this build (every .col in an image gets a new slot)
// 0x41b0e0
int FindColSlot_41b0e0(const char*) { return -1; }

extern CColPool_41bd30* gColPool_9e055c;                                      // 0x9e055c
void RequestModel_408b00(int id, int flags);                                  // 0x408b00
void LoadAllRequestedModels_40fc00(bool onlyPriority);                        // 0x40fc00
void RemoveModel_408cd0(int id);                                              // 0x408cd0
bool LoadColFirstTime_5cf6a0(const char* buf, int size, unsigned char slot);  // 0x5cf6a0
bool LoadColFromBuffer_5483f0(const char* buf, int size, unsigned char slot); // 0x5483f0
char* FindPlayerPed_41b(int player);                                          // 0x560ee0
extern CQuadTreeSearch* gColQuadTree_41b2;                                    // 0x9e0558
extern int gColRequestArea_9e0550;                                            // 0x9e0550
// a collision slot (rect +0, required +0x29, interior +0x2b) is required if pos is inside it
// 0x41b120
void SetIfCollisionIsRequired_41b120(float* pos, void* item) {
    float* d = (float*)item;
    if ((gColRequestArea_9e0550 || !((char*)d)[0x2b]) && d[0] <= pos[0] && pos[0] <= d[2] && d[3] <= pos[1] && pos[1] <= d[1])
        ((char*)d)[0x29] = 1;
}
// the same with an 80 m margin, interiors only in an interior area
// 0x41b1d0
void SetIfCollisionIsRequiredReducedBB_41b1d0(float* pos, void* item) {
    float* d = (float*)item;
    if (d[0] - -80.0f <= pos[0] && pos[0] <= d[2] - 80.0f && d[3] - -80.0f <= pos[1] && pos[1] <= d[1] - 80.0f) {
        if (gColRequestArea_9e0550 == 0) {
            if (((char*)d)[0x2b])
                return;
        } else if (!((char*)d)[0x2b])
            return;
        ((char*)d)[0x29] = 1;
    }
}
extern int gCurrArea_41b; // 0xbffbe4
// marks the collision slots around pos as required (area -1: the player's)
// 0x41b250
void SetCollisionRequired_41b250(float* pos, int area) {
    void (*cb)(float*, void*);
    if (area == -1) {
        char* p = FindPlayerPed_41b(-1);
        if (!p) {
            gColRequestArea_9e0550 = gCurrArea_41b;
            cb = SetIfCollisionIsRequired_41b120;
            float v[2] = {pos[0], pos[1]};
            gColQuadTree_41b2->ForAllMatching(v, cb);
            return;
        }
        area = (unsigned char)p[0x2f];
    }
    gColRequestArea_9e0550 = area;
    cb = area == gCurrArea_41b ? SetIfCollisionIsRequired_41b120
                               : SetIfCollisionIsRequiredReducedBB_41b1d0;
    float v[2] = {pos[0], pos[1]};
    gColQuadTree_41b2->ForAllMatching(v, cb);
}

// a streamed .col: the first time it also sets the slot's model id range; marks the slot loaded
// 0x41b3a0 target: ?Flush@?$ObjectPool@UPoolSlot_41b3a0@@@@QAEXXZ
struct PoolSlot_41b3a0;
template void ObjectPool<PoolSlot_41b3a0>::Flush();

// 0x41b460
bool LoadCol_41b460(int slot, char* buf, int size) {
    CColDef_41b* d = gColPool_9e055c->flags[slot].free ? 0 : &gColPool_9e055c->objects[slot];
    bool ok = d->minId > d->maxId ? LoadColFirstTime_5cf6a0(buf, size, (unsigned char)slot)
                                  : LoadColFromBuffer_5483f0(buf, size, (unsigned char)slot);
    if (ok) {
        *(char*)&d->field_28 = 1;
        return true;
    }
    return false;
}

extern char* gModelInfos[20000]; // 0xb12818
// unloads a col slot: the col data of the owned col models that came from it
// 0x41b4c0
void RemoveCol_41b4c0(int slot) {
    CColDef_41b* d = gColPool_9e055c->flags[slot].free ? 0 : &gColPool_9e055c->objects[slot];
    *(char*)&d->field_28 = 0;
    for (int i = d->minId; i <= d->maxId; i++) {
        char* mi = gModelInfos[i];
        if (!mi)
            continue;
        CColModel_41a* col = *(CColModel_41a**)(mi + 0x14);
        if (col && (mi[0x12] & 0x80) && (unsigned char)col->slot == (unsigned)slot)
            col->RemoveCollisionVolumes();
    }
}

extern ObjectPool<CColDef_41b>* gColPool_41b5; // 0x9e055c
// one more reference to the col slot (a free slot reads through NULL, sic)
// 0x41b530
void AddColRef(int slot) {
    CColDef_41b* d = gColPool_41b5->flags[slot].free ? 0 : &gColPool_41b5->objects[slot];
    d->field_26++;
}

// one reference less on the col slot (a free slot writes through NULL, sic)
// 0x41b560
void RemoveColRef(int slot) {
    CColDef_41b* d = gColPool_41b5->flags[slot].free ? 0 : &gColPool_41b5->objects[slot];
    d->field_26--;
}

// 0x41b590
CColDef_41b* GetColDef_41b590(int slot) { return gColPool_9e055c->flags[slot].free ? 0 : &gColPool_9e055c->objects[slot]; }

// widens the col slot's model id range by id
// 0x41b5b0
void IncludeModelIndex_41b5b0(int slot, int id) {
    CColDef_41b* d = gColPool_9e055c->flags[slot].free ? 0 : &gColPool_9e055c->objects[slot];
    if (id < d->minId)
        d->minId = (short)id;
    if (id > d->maxId)
        d->maxId = (short)id;
}

void SetCollisionRequired_41b250(float* pos, int area); // 0x41b250
struct CColPool_41b {
    char* objects;
    unsigned char* flags;
};
extern CColPool_41b* gColPool_41b9;       // 0x9e055c
void RequestModel_41b(int id, int flags); // 0x408b00

extern char gIplLoadingDisabled;       // 0x95c796
extern int gCurrArea_41b5;             // 0xbffbe4
extern char g_9e0554;                  // 0x9e0554: extra position pending
extern float gColExtraPos_9e0568[3];   // 0x9e0568
extern char gMissionEntities[0x4b][8]; // 0xb081a8: type (1 vehicle, 2 ped), handle
struct CPool_41b5 {
    char* objects;
    signed char* flags;
};
extern CPool_41b5* gVehiclePool;                       // 0xc018ac (0xa18)
extern CPool_41b5* gPedPool_41b5;                      // 0xc018a8 (0x7c4)
char* FindPlayerVehicle_41b5(int player, bool remote); // 0x560da0
void RequestModel_41b5(int id, int flags);             // 0x408b00 (alias)
void RemoveModel_41b5(int id);                         // 0x408cd0 (alias)
struct CStreamingInfo_41b5 {
    char d[0x10];
    unsigned char loadState;
    char pad[3];
};
extern CStreamingInfo_41b5 gStreamingInfo_41b5[]; // 0x95c8a0
static CVector* PosOf_41b5(char* e) {
    return *(char**)(e + 0x14) ? (CVector*)(*(char**)(e + 0x14) + 0x30) : (CVector*)(e + 4);
}
// collision slots around pos (20 s ahead of the player's vehicle unless noLookAhead), the pending extra
// position and the live mission entities are required; required ones are requested, the rest removed
// unless referenced or procedural
// 0x41b5f0
void LoadCollisionAt(CVector pos, char noLookAhead) {
    if (gIplLoadingDisabled)
        return;
    if (FindPlayerPed_41b(-1) && !noLookAhead) {
        char* v = FindPlayerVehicle_41b5(-1, false);
        if (v) {
            pos.x = pos.x + *(float*)(v + 0x44) * 20.0;
            pos.y = 20.0 * *(float*)(v + 0x48) + pos.y;
        }
    }
    char* p = FindPlayerPed_41b(-1);
    void (*cb)(float*, void*);
    if (!p) {
        cb = SetIfCollisionIsRequired_41b120;
        gColRequestArea_9e0550 = gCurrArea_41b5;
    } else {
        gColRequestArea_9e0550 = (unsigned char)p[0x2f];
        cb = gColRequestArea_9e0550 == gCurrArea_41b5 ? SetIfCollisionIsRequired_41b120 : SetIfCollisionIsRequiredReducedBB_41b1d0;
    }
    float v2[2] = {pos.x, pos.y};
    gColQuadTree_41b2->ForAllMatching(v2, cb);
    if (g_9e0554)
        SetCollisionRequired_41b250(gColExtraPos_9e0568, gCurrArea_41b5);
    for (int k = 0; k < 0x4b; k++) {
        char* m = gMissionEntities[k];
        int h = *(int*)(m + 4);
        char* e;
        if (m[0] == 1) {
            if (gVehiclePool->flags[h >> 8] != (char)h)
                continue;
            e = gVehiclePool->objects + (h >> 8) * 0xa18;
            if (!e || (e[0x36] & 0xf8) == 0x28)
                continue;
        } else if (m[0] == 2) {
            if (gPedPool_41b5->flags[h >> 8] != (char)h)
                continue; // the original goes on with a null entity, which the next test drops
            e = gPedPool_41b5->objects + (h >> 8) * 0x7c4;
            if (!e || *(int*)(e + 0x530) == 0x36 || *(int*)(e + 0x530) == 0x37)
                continue;
        } else
            continue;
        if (*(unsigned*)(e + 0x40) & 0x6000)
            continue;
        gColRequestArea_9e0550 = (unsigned char)e[0x2f];
        CVector* ep = PosOf_41b5(e);
        float w[2] = {ep->x, ep->y};
        gColQuadTree_41b2->ForAllMatching(w, SetIfCollisionIsRequiredReducedBB_41b1d0);
    }
    for (int i = 1; i < 0xff; i++) {
        CColDef_41b* d = gColPool_9e055c->flags[i].free ? 0 : &gColPool_9e055c->objects[i];
        if (!d)
            continue;
        char* b = (char*)d;
        if (!b[0x29] && !b[0x2a] && d->field_26 < 1) {
            if (b[0x28])
                RemoveModel_41b5(i + 25000);
        } else {
            if (!b[0x28])
                RequestModel_41b5(i + 25000, 0x18);
            b[0x29] = 0;
        }
    }
    if (!noLookAhead)
        g_9e0554 = 0;
}

extern CCamera gCamera;                              // 0xbfc448
extern CMenuMgr gMenu;                               // 0xc33938
void SuspendCounter();                               // 0x57a7e0
void ResumeCounter();                                // 0x57a810
void LoadAllRequestedModels_41b8(bool onlyPriority); // 0x40fc00 (alias)
// required collision slots around pos (110 m inside their bounds) that are not loaded are loaded now
// 0x41b840
void LoadCollisionNow(CVector* pos) {
    if (gIplLoadingDisabled)
        return;
    if (FindPlayerPed_41b(-1) && (unsigned char)FindPlayerPed_41b(-1)[0x2f] != gCurrArea_41b5)
        return;
    char* p = FindPlayerPed_41b(-1);
    void (*cb)(float*, void*);
    if (!p) {
        cb = SetIfCollisionIsRequired_41b120;
        gColRequestArea_9e0550 = gCurrArea_41b5;
    } else {
        gColRequestArea_9e0550 = (unsigned char)p[0x2f];
        cb = gColRequestArea_9e0550 == gCurrArea_41b5 ? SetIfCollisionIsRequired_41b120 : SetIfCollisionIsRequiredReducedBB_41b1d0;
    }
    float v2[2] = {pos->x, pos->y};
    gColQuadTree_41b2->ForAllMatching(v2, cb);
    for (int i = 1; i < 0xff; i++) {
        CColDef_41b* d = gColPool_9e055c->flags[i].free ? 0 : &gColPool_9e055c->objects[i];
        char* b = (char*)d;
        if (!d || !b[0x29])
            continue;
        float w[2] = {pos->x, pos->y};
        if (((CRect*)d)->IsPointInside(w, -110.0f) && gStreamingInfo_41b5[i + 25000].loadState != 1) {
            RequestModel_41b5(i + 25000, 0x18);
            if (!gCamera.Func_517530())
                gMenu.ShowMessage("LOADCOL", 0, 0);
            SuspendCounter();
            LoadAllRequestedModels_41b8(true);
            ResumeCounter();
        }
        b[0x29] = 0;
    }
}

// requests every collision slot (1..0xfe) marked required that contains pos (110 m margin)
// 0x41b9c0
void RequestCollision(float* pos, int area) {
    SetCollisionRequired_41b250(pos, area);
    for (int i = 1, o = 0x2c; o < 0x2bd4; i++, o += 0x2c) {
        CColPool_41b* pool = gColPool_41b9;
        float* d = (float*)(pool->objects + o);
        if ((pool->flags[i] & 0x80) || !d || !((char*)d)[0x29])
            continue;
        if (d[0] - -110.0 <= pos[0] && pos[0] <= d[2] - 110.0 && d[3] - -110.0 <= pos[1] && pos[1] <= d[1] - 110.0)
            RequestModel_41b(i + 25000, 0x18);
        ((char*)d)[0x29] = 0;
    }
}

// 0x41baa0
bool HasCollisionLoaded(float* pos, int area) {
    SetCollisionRequired_41b250(pos, area);
    for (int i = 1; i < 0xff; ++i) {
        CColPool_41bd30* pool = gColPool_9e055c;
        if (pool->flags[i].free)
            continue;
        CColDef_41b* d = &pool->objects[i];
        if (!d || !((char*)d)[0x29])
            continue;
        ((char*)d)[0x29] = 0;
        if (d->left + 110.0 <= pos[0] && pos[0] <= d->right - 110.0 &&
            d->top + 110.0 <= pos[1] && pos[1] <= d->bottom - 110.0 &&
            !((char*)d)[0x28]) {
            for (; i < 0xff; ++i) {
                pool = gColPool_9e055c;
                if (!pool->flags[i].free && &pool->objects[i])
                    ((char*)&pool->objects[i])[0x29] = 0;
            }
            return false;
        }
    }
    return true;
}

extern CStreamingInfo_407 gStreamingInfo_41bb[26316]; // 0x95c8a0
// removes every col file that is not kept (streaming flags 2 / 4)
// 0x41bbb0
void RemoveUnusedCollision() {
    CColPool_41bd30* p = gColPool_9e055c;
    for (int i = 1; i < 0xff; i++) {
        if (!p->flags[i].free && &p->objects[i] && !(gStreamingInfo_41bb[i + 25000].flags & 6)) {
            RemoveModel_408cd0(i + 25000);
            p = gColPool_9e055c;
        }
    }
}

// loads every collision file once (request, load, remove), so the col models get their bounds
// 0x41bc10
void LoadAllCollision_41bc10() {
    for (int i = 1; i < 0xff; i++) {
        CColPool_41bd30* p = gColPool_9e055c;
        if (!p->flags[i].free && &p->objects[i]) {
            RequestModel_408b00(i + 25000, 0);
            LoadAllRequestedModels_40fc00(false);
            RemoveModel_408cd0(i + 25000);
        }
    }
}

void StoreColBounds(CColDef_41b d);     // 0x5cd400
void LoadColBounds(CColDef_41b* d);     // 0x5cd490
extern CQuadTreeNode* gColQuadTree_41b; // 0x9e0558
// col slots 1..254: bounds grown by 120 and cached (or taken from the cache), then put in the quad tree
// 0x41bc70
void SetupColBounds() {
    CColPool_41bd30* p = gColPool_9e055c;
    for (int i = 1; i < 0xff; i++) {
        if (p->flags[i].free)
            continue;
        CColDef_41b* d = &p->objects[i];
        if (!d)
            continue;
        if (ColAccelIsCached())
            LoadColBounds(d);
        else {
            d->left -= 120.0f;
            d->right += 120.0f;
            d->top -= 120.0f;
            d->bottom += 120.0f;
            StoreColBounds(*d);
        }
        gColQuadTree_41b->AddItem(d, d);
        p = gColPool_9e055c;
    }
}

// 0x41bd30
CColPool_41bd30::CColPool_41bd30(int n, const char*) {
    objects = (CColDef_41b*)operator new[](n * 0x2c);
    flags = (PoolFlags*)operator new[](n);
    ownsArrays = true;
    size = n;
    firstFree = -1;
    for (int i = 0; i < n; i++) {
        flags[i].free = 1;
        flags[i].id = 0;
    }
}

template struct ObjectPool<CColDef_41b>;
// 0x41bd90 target: ?Flush@?$ObjectPool@UPoolSlot_41bd90@@@@QAEXXZ
struct PoolSlot_41bd90;
template void ObjectPool<PoolSlot_41bd90>::Flush();

// 0x41bdd0 target: ?New@?$ObjectPool@UCColDef_41b@@@@QAEPAUCColDef_41b@@XZ

extern CColPool_41bd30* gColPool_9e055c; // 0x9e055c
// new collision slot named name (empty bounds; flags from the name); returns its index
// 0x41be60
CUnk_41b0e0_t442540* CUnk_41b0e0_t442540::Func_41be60(char a0) {
    if (field_8 > 0) {
        if (field_10) {
            operator delete[]((void*)field_0);
            operator delete[]((void*)field_4);
        }
        field_0 = 0;
        field_4 = 0;
        field_8 = 0;
        field_c = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x41bed0
int AddColSlot_41bed0(const char* name) {
    CColDef_41b* d = gColPool_9e055c->New();
    d->left = 1000000.0f;
    d->top = 1000000.0f;
    d->right = -1000000.0f;
    *(int*)&d->field_28 = 0;
    d->bottom = -1000000.0f;
    d->minId = 0x7fff;
    d->maxId = -0x8000;
    d->field_26 = 0;
    if (!_stricmp(name, "procobj") || !_stricmp(name, "proc_int") || !_stricmp(name, "proc_int2"))
        d->procedural = 1;
    if (!_strnicmp(name, "int_la", 6) || !_strnicmp(name, "int_sf", 6) || !_strnicmp(name, "int_veg", 7) ||
        !_strnicmp(name, "int_cont", 8) || !_strnicmp(name, "gen_int1", 8) || !_strnicmp(name, "gen_int2", 8) ||
        !_strnicmp(name, "gen_int3", 8) || !_strnicmp(name, "gen_int4", 8) || !_strnicmp(name, "gen_int5", 8) ||
        !_strnicmp(name, "gen_intb", 8) || !_strnicmp(name, "savehous", 8) || !_stricmp(name, "props") ||
        !_stricmp(name, "props2") || !_strnicmp(name, "levelmap", 8) || !_strnicmp(name, "stadint", 7))
        d->interior = 1;
    return (int)(d - gColPool_9e055c->objects);
}

struct CQuadTreeNode_41c {
    CQuadTreeNode_41c(const CRect& r, int depth); // 0x568320
};
// quad tree node pool allocation (operator new in the original)
void* QuadTreeNodeAlloc_568860(size_t size);   // 0x568860
extern char g_9e0554;                          // 0x9e0554
extern CQuadTreeNode_41c* gColQuadTree_9e0558; // 0x9e0558
bool ColAccelIsCached();                       // 0x5cd100
void ColAccelLoad_5cd300();                    // 0x5cd300
// collision: from the cache when there is one, else every col file
// 0x41c160
void Func_41c160() {
    if (ColAccelIsCached())
        ColAccelLoad_5cd300();
    else
        LoadAllCollision_41bc10();
}

// collision store: the slot pool, the "generic" slot, and a 3-level quad tree over the map
// 0x41c180
void Func_41c180() {
    CRect r;
    r.left = -3000.0f;
    g_9e0554 = 0;
    r.top = -3000.0f;
    r.right = 3000.0f;
    r.bottom = 3000.0f;
    if (!gColPool_9e055c)
        gColPool_9e055c = new CColPool_41bd30(0xff, "CollisionFiles");
    AddColSlot_41bed0("generic");
    CQuadTreeNode_41c* n = (CQuadTreeNode_41c*)QuadTreeNodeAlloc_568860(0x28);
    if (n)
        n->CQuadTreeNode_41c::CQuadTreeNode_41c(r, 3);
    gColQuadTree_9e0558 = n;
}

// triangle plane (10 bytes), CColData_414 +0x1c
struct CColTrianglePlane_41c {
    void Set(const char* verts, const char* tri); // 0x41c350
    short normal[3];                              // +0x0, 1/4096
    short dist;                                   // +0x6, 1/128
    unsigned char axis, pad;                      // +0x8
};
// the triangle's plane: normal (shorts of 1/4096) of (c - a) x (b - a), distance (short of 1/128) and the
// projection axis for the 2D inside tests (0/1 x, 2/3 y, 4/5 z by the largest component and its sign)
// 0x41c350
void CColTrianglePlane_41c::Set(const char* verts, const char* tri_) {
    const unsigned short* tri = (const unsigned short*)tri_;
    const short* va = (const short*)(verts + tri[0] * 6);
    const short* vb = (const short*)(verts + tri[1] * 6);
    const short* vc = (const short*)(verts + tri[2] * 6);
    float s = 0.0078125;
    CVector a, b, c;
    a.x = va[0] * s;
    a.y = va[1] * s;
    a.z = va[2] * s;
    b.x = vb[0] * s;
    b.y = vb[1] * s;
    b.z = vb[2] * s;
    c.x = vc[0] * s;
    c.y = vc[1] * s;
    c.z = vc[2] * s;
    CVector ab, ac;
    ab.x = b.x - a.x;
    ab.y = b.y - a.y;
    ab.z = b.z - a.z;
    ac.x = c.x - a.x;
    ac.y = c.y - a.y;
    ac.z = c.z - a.z;
    CVector t, n;
    n = *CrossProduct_5b3220(&t, &ac, &ab);
    n.Normalise();
    normal[0] = (short)(n.x * 4096.0);
    normal[1] = (short)(n.y * 4096.0);
    normal[2] = (short)(n.z * 4096.0);
    n.x = normal[0] * 0.000244140625;
    n.y = normal[1] * 0.000244140625;
    n.z = normal[2] * 0.000244140625;
    float d = a.z * n.z + a.y * n.y + a.x * n.x;
    dist = (short)(d * 128.0);
    float ax = fabs(n.x), ay = fabs(n.y), az = fabs(n.z);
    if (ay < ax && az < ax)
        axis = n.x <= 0.0f ? 1 : 0;
    else if (ay <= az)
        axis = n.z <= 0.0f ? 5 : 4;
    else
        axis = n.y <= 0.0f ? 3 : 2;
}

extern char* gPathNodes[];                                                                        // 0x9e7294
extern char* gCarPathLinks[];                                                                     // 0x9e73b4 (0xe each: x, y shorts (1/8), direction chars +8 / +9 (1/100))
extern unsigned gTimeInMs_41c7;                                                                   // 0xc0fd74
float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00

// 0x41c710
float CUnk_41b0e0_t7055e0::Func_41c710() { return field_0 * 0.125; }

// 0x41c730
float CUnk_41b0e0_t705600::Func_41c730() { return field_2 * 0.125; }

// 0x41c7a0
void CAutoPilot::AdvanceRoute() {
    char* pilot = (char*)this;
    short& count = this->m_nPathFindNodesCount;
    unsigned* nodes = (unsigned*)(pilot + 0x68);
    --count;
    for (short i = 0; i < count; ++i)
        nodes[i] = nodes[i + 1];
}

// a new cruise speed (+0x38, at least 0.01) keeps the progress along the current link: the link time (+0x10)
// is recomputed from the lane positions on the two navi nodes (+0x14 / +0x16) and the start (+0xc) moved
// 0x41c7d0
void CAutoPilot::ModifySpeed(float s) {
    char* a = (char*)this;
    if (s <= 0.0099999998f)
        s = 0.0099999998f;
    float progress = (float)(unsigned)(gTimeInMs_41c7 - (*(unsigned int*)&this->field_c)) / (float)this->field_10;
    unsigned short n1a = this->m_nCurrentPathNodeInfo;
    this->m_speed = s;
    if (!gPathNodes[n1a >> 10])
        return;
    unsigned short n2a = this->m_nNextPathNodeInfo;
    if (!gPathNodes[n2a >> 10])
        return;
    char* n1 = gCarPathLinks[n1a >> 10] + (n1a & 0x3ff) * 0xe;
    char* n2 = gCarPathLinks[n2a >> 10] + (n2a & 0x3ff) * 0xe;
    float k = (float)0.009999999776482582;
    float d1x = (signed char)n1[8] * k * (signed char)a[0x25], d1y = (signed char)n1[9] * k * (signed char)a[0x25];
    float d2x = (signed char)n2[8] * k * (signed char)a[0x26], d2y = (signed char)a[0x26] * (signed char)n2[9] * k;
    float l1 = (float)(((signed char)a[0x27] + ((CCarPathLink*)n1)->OneWayLaneOffset()) * 5.400000095367432);
    float l2 = (float)(((signed char)a[0x28] + ((CCarPathLink*)n2)->OneWayLaneOffset()) * 5.400000095367432);
    float p2[3], p1[3];
    p2[0] = l2 * d2y + (float)(*(short*)n2 * 0.125);
    p2[1] = (float)(*(short*)(n2 + 2) * 0.125) - d2x * l2;
    p2[2] = 0.0f;
    p1[0] = l1 * d1y + (float)(*(short*)n1 * 0.125);
    p1[1] = (float)(*(short*)(n1 + 2) * 0.125) - d1x * l1;
    p1[2] = 0.0f;
    float len = PathLengthEstimate(p1, p2, (signed char)a[0x25] * (signed char)n1[8] * k, (signed char)n1[9] * k * (signed char)a[0x25],
                                   (signed char)n2[8] * k * (signed char)a[0x26], (signed char)n2[9] * k * (signed char)a[0x26]);
    int t = (int)(1000.0 / this->m_speed * len);
    this->field_10 = t;
    this->field_c = (int)((float)gTimeInMs_41c7 - (float)t * progress);
}

// empty in the shipped game
// 0x41cac0
void Func_41cac0() {}

// 0x41cad0
void Func_41cad0() {}

// always false in the shipped game (0x5626e0 asks it about the model of a vehicle's +0x48c entity)
// 0x41cb00
bool Func_41cb00(int model) { return false; }

// out-of-line copies of inline accessors used by unoptimised code; classes unknown
struct CUnk_41cba0 {
    char* Func_41cba0();
    int Func_41cc30();
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    int field_14; // +0x14
};
// 0x41cb50
float Sin_41cb50(float a) { return sin(a); }

// 0x41cb70
float Cos_41cb70(float a) { return cos(a); }

// 0x41cba0
char* CUnk_41cba0::Func_41cba0() { return (char*)this + 0x10; }

extern float gTimeStep; // 0xc0fd50
// the time step in ms
// 0x41cbe0
unsigned Func_41cbe0() { return (unsigned)(__int64)(gTimeStep / 50.0 * 1000.0); }

// 0x41cc20
float GetTimeStep_41cc20() { return gTimeStep; }

// 0x41cc30
int CUnk_41cba0::Func_41cc30() { return this->field_14; }

// a random float in [lo, hi) from rand() / 32767 (the ecx argument is unused); class unknown
// 0x41cc40
float RandomFloat(float lo, float hi) {
    float r = rand() / 32767.0;
    return (hi - lo) * r + lo;
}

// the int at +0x2c of the object behind the ped's +0x480 pointer (the player's wanted level; reads address
// 0x2c when there is none, sic)
struct CPed_41cd {
    __declspec(noinline) int Func_41cd20();
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x480];
    char** field_480; // +0x480
};
// 0x41cd20
int CPed_41cd::Func_41cd20() {
    char** p = this->field_480;
    return *(int*)((p ? *p : 0) + 0x2c);
}

// the matrix's right vector, or (cos, sin, 0) of the placement's heading
// 0x41db90
CVector CPlaceable::GetRight() {
    if (m_matrix)
        return m_matrix->right;
    CVector r;
    r.x = cos(m_placement.heading);
    r.y = sin(m_placement.heading);
    r.z = 0.0f;
    return r;
}

// ---- the per-frame car AI of 0x41ea40 (callees and fields by offset; names are placeholders) ----
class CVehicle;
struct CPool_41e {
    char* objects;
    signed char* flags;
    int size;
};
extern CPool_41e* gPedPool_41e;                            // 0xc018a8 (0x7c4)
extern unsigned gTimeInMs_41e;                             // 0xc0fd74
extern unsigned gPrevTimeInMs;                             // 0xc0fd6c
extern unsigned gFrameCounter;                             // 0xc0fd40
extern float gTimeStep;                                    // 0xc0fd50
extern char g_9f50c0[];                                    // 0x9f50c0 per car recording slot: AI stays on while set
extern char g_c98fcc;                                      // 0xc98fcc
CVector* FindPlayerCoors_560ce0(CVector* out, int player); // 0x560ce0
char* FindPlayerVehicle_41e(int player, bool remote);      // 0x560da0
char* FindPlayerPed_41e(int player);                       // 0x560ee0
CVector* FindPlayerSpeed(int player);                      // 0x560d60
char* FindPlayerWanted(int player);                        // 0x560f00
char* Func_560df0_41e(int player);                         // 0x560df0
float Func_41ce30_41e(char* v);                            // 0x41ce30
void Func_41ce70_41e(char* v);                             // 0x41ce70
void Func_41d610_41e(char* v);                             // 0x41d610
void Func_41e360_41e(char* v);                             // 0x41e360
void Func_41da40_41e(char* v);                             // 0x41da40
int Func_41d940(char* v);                                  // 0x41d940
unsigned char Func_41d900();                               // 0x41d900
unsigned char Func_41d880();                               // 0x41d880
unsigned int BranchBulkCall_853e0c();                      // 0x853e0c
unsigned Func_41cbe0_41e();                                // 0x41cbe0
char Func_41dc50_41e(char* e, char* v);                    // 0x41dc50
char Func_4317b0_41e(char* v, CVector* pos, int a, int b); // 0x4317b0

// 0x41cf00
void Func_41cf00_436(char* v) {
    *(unsigned*)(v + 0x3ac) = gTimeInMs_41e;
}
void JoinCarWithRoadSystem(char* v);  // 0x4314d0
float Func_429a70_41e(char* v);       // 0x429a70 the vehicle's steer limit
float GetFactor(char v);              // 0x425920
char* SlowVehicleAtPathNode(char* v); // 0x425790
char Func_4a38e0(char* v);            // 0x4a38e0
unsigned char Func_760870();          // 0x760870
bool Func_760880();                   // 0x760880
float GetATanOfXY(float x, float y);  // 0x54cbd0
struct CTaskQ_41e {
    char Func_41cdd0(int id);
}; // 0x41cdd0
struct CTaskSeq_41e {
    CTaskSeq_41e* Ctor();  // 0x654f40 (CTaskComplexSequence)
    bool AddTask(void* t); // 0x6550a0
};
struct CTaskMem_41e {
    void* Ctor_664120(char* vehicle);                                  // 0x664120 (0x50 bytes)
    void* Ctor_641740(char* ped, int a, float r, int b, int c, int d); // 0x641740 (0x44 bytes)
};
#define B_41E(o) (*(unsigned char*)(v + (o)))
#define C_41E(o) (*(char*)(v + (o)))
#define I_41E(o) (*(int*)(v + (o)))
#define U_41E(o) (*(unsigned*)(v + (o)))
#define US_41E(o) (*(unsigned short*)(v + (o)))
#define F_41E(o) (*(float*)(v + (o)))
static CVector* Pos_41e(char* e) {
    return *(char**)(e + 0x14) ? (CVector*)(*(char**)(e + 0x14) + 0x30) : (CVector*)(e + 4);
}
// the player's wanted level (through ped +0x480; reads address 0x2c without one, sic)
static int WantedLevel_41e() {
    return ((CPed_41cd*)FindPlayerPed_41e(-1))->Func_41cd20(); // the original calls 0x41cd20 here
}
static float PlayerDist2D_41e(char* v) {
    CVector t;
    CVector* p = Pos_41e(v);
    float dy = FindPlayerCoors_560ce0(&t, -1)->y - p->y;
    float dx = FindPlayerCoors_560ce0(&t, -1)->x - p->x;
    return (float)sqrt(dx * dx + dy * dy);
}
static float Dist2D_41e(const CVector* a, const CVector* b) {
    float dy = a->y - b->y, dx = a->x - b->x;
    return (float)sqrt(dy * dy + dx * dx);
}
static float SpeedMag_41e(char* e) { return ((CVector*)(e + 0x44))->Magnitude(); }
// stops the car: cruise speed 0, mission 0; the siren flag (+0x42d bit 7) goes below wanted level 2
static void StopCar_41e(char* v) {
    Func_41d610_41e(v);
    B_41E(0x3d0) = 0;
    B_41E(0x3ba) = 0;
    if (WantedLevel_41e() < 2)
        B_41E(0x42d) &= 0x7f;
}

// ---- drafts for 0x41cf20, 0x41d350, 0x41d4b0 (SEH frames and temp-object ctors not reproduced) ----
void* Func_639c00(unsigned int size); // 0x639c00 operator new
extern float gDat_8a1d44_41b;         // 0x8a1d44 (type and value not known yet)
extern float gDat_8a1f34_41b;         // 0x8a1f34
extern float gDat_8a1f38_41b;         // 0x8a1f38
extern float gDat_8a1f3c_41b;         // 0x8a1f3c
int RandomRange(int lo, int hi);      // 0x407320

// 0x41cf20
void Func_41cf20_41b(char* v, bool flag) {
    if (v[0x42a] & 0x40)
        return;
    v[0x42a] |= 0x40;
    CVehicle* veh = (CVehicle*)v;
    switch (*(short*)(v + 0x22)) {
        case 0x1ab:
        case 0x1ea:
            veh->SetUpDriver(-1, 0, 0);
            veh->SetupPassenger(0, -1, 0, 0);
            veh->SetupPassenger(1, -1, 0, 0);
            veh->SetupPassenger(2, -1, 0, 0);
            return;
        case 0x1ae:
            if (WantedLevel_41e() > 1) {
                CPed* driver = (CPed*)veh->SetUpDriver(-1, 0, 0);
                CTaskSimpleCarSetPedOut out((CReferenced*)v, 10, true);
                out.ProcessPed(driver);
                CVector offset;
                offset.x = 0.0f;
                offset.y = gDat_8a1d44_41b;
                offset.z = gDat_8a1f38_41b;
                driver->Func_6040f0((CEntity*)v, offset, 0, gDat_8a1f34_41b, 0x16);
                driver->field_46c |= 0x200000;
                CTask* kill = new CTaskComplexKillPedFromBoat((CReferenced*)FindPlayerPed_41e(-1));
                ((CUnk_6ac4b8_2*)((char*)driver->m_intelligence + 4))->SetTask(kill, 3, 0);
            }
            /* fall through */
        case 0x1b0:
        case 0x20b:
            veh->SetUpDriver(-1, 0, 0);
            return;
        case 0x1b1:
        case 0x254:
        case 0x255:
        case 0x256:
        case 0x257: {
            CPed* driver = (CPed*)veh->SetUpDriver(-1, 0, 0);
            char** w = *(char***)(FindPlayerPed_41e(-1) + 0x480);
            if (*(int*)((w ? *w : 0) + 0x2c) > 1) {
                CPed* pass = veh->SetupPassenger(0, -1, 0, 0);
                if (WantedLevel_41e() > 2) {
                    if (RandomFloat(0.0f, 1.0f) < gDat_8a1f3c_41b)
                        driver->SetPendingWeapon(0x19, 1000);
                    else if (RandomFloat(0.0f, 1.0f) < gDat_8a1f3c_41b)
                        pass->SetPendingWeapon(0x19, 1000);
                }
                ((CUnk_61bb76*)driver->m_intelligence)->Func_61d810(true, true);
                CTask* t = new CTaskComplexCopInCar((int)v, (int)pass, (int)FindPlayerPed_41e(-1), 1);
                ((CUnk_6ac4b8_2*)((char*)driver->m_intelligence + 4))->SetTask(t, 3, 1); // sic: the driver gets the passenger's task
                ((CUnk_61bb76*)pass->m_intelligence)->Func_61d810(true, true);
                t = new CTaskComplexCopInCar((int)v, (int)driver, (int)FindPlayerPed_41e(-1), 0);
                ((CUnk_6ac4b8_2*)((char*)pass->m_intelligence + 4))->SetTask(t, 3, 1);
                return;
            }
            if (flag || RandomRange(0, 100) < 50)
                veh->SetupPassenger(0, -1, 0, 0);
            return;
        }
    }
}

// 0x41d350
void Func_41d350_41b(char* v) {
    CVehicle* veh = (CVehicle*)v;
    CPed* a = (CPed*)veh->SetUpDriver(-1, 0, 0);
    CPed* b = veh->SetupPassenger(1, -1, 0, 0);
    // (SEH frame not reproduced)
    ((CUnk_6ac4b8_2*)((char*)a->m_intelligence + 4))->SetTask(new CTaskSimpleCarDrive((CReferenced*)v, 0, 0), 4, 0);
    ((CUnk_6ac4b8_2*)((char*)a->m_intelligence + 4))->SetTask(new CTaskComplexMedicTreatInjuredPed((CReferenced*)v, (CReferenced*)b, 1), 3, 0);
    ((CUnk_6ac4b8_2*)((char*)b->m_intelligence + 4))->SetTask(new CTaskSimpleCarDrive((CReferenced*)v, 0, 0), 4, 0);
    ((CUnk_6ac4b8_2*)((char*)b->m_intelligence + 4))->SetTask(new CTaskComplexMedicTreatInjuredPed((CReferenced*)v, (CReferenced*)a, 0), 3, 0);
}

// 0x41d4b0
void Func_41d4b0_41b(char* v) {
    CVehicle* veh = (CVehicle*)v;
    CPed* a = (CPed*)veh->SetUpDriver(-1, 0, 0);
    CPed* b = veh->SetupPassenger(0, -1, 0, 0);
    ((CUnk_6ac4b8_2*)((char*)a->m_intelligence + 4))->SetTask(new CTaskSimpleCarDrive((CReferenced*)v, 0, 0), 4, 0);
    ((CUnk_6ac4b8_2*)((char*)a->m_intelligence + 4))->SetTask(new CTaskComplexDriveFireTruck((CReferenced*)v, (CReferenced*)b, 1), 3, 0);
    ((CUnk_6ac4b8_2*)((char*)b->m_intelligence + 4))->SetTask(new CTaskSimpleCarDrive((CReferenced*)v, 0, 0), 4, 0);
    ((CUnk_6ac4b8_2*)((char*)b->m_intelligence + 4))->SetTask(new CTaskComplexDriveFireTruck((CReferenced*)v, (CReferenced*)a, 0), 3, 0);
}
struct CPlaceable_41d {
    CVector* GetForward(CVector* out);
}; // 0x41dbf0
// the matrix's forward (up row) or (-sin, cos, 0) of the placement heading
// 0x41dbf0
CVector* CPlaceable_41d::GetForward(CVector* out) {
    CPlaceable* p = (CPlaceable*)this;
    if (p->m_matrix) {
        float* m = (float*)p->m_matrix;
        out->x = m[4];
        out->y = m[5];
        out->z = m[6];
        return out;
    }
    out->x = -(float)sin(p->m_placement.heading);
    out->y = (float)cos(p->m_placement.heading);
    out->z = 0.0f;
    return out;
}

// the right vector (cos, sin, 0) of the placement heading (name inferred from GetForward)
// 0x41db10
CVector* CSimpleTransform::GetRight(CVector* out) {
    out->x = (float)cos(this->heading);
    out->y = (float)sin(this->heading);
    out->z = 0.0f;
    return out;
}

// 0x41d610
void Func_41d610_41e(char* v) {
    char* ped = *(char**)(v + 0x460);
    if (ped) {
        char* mgr = *(char**)(ped + 0x47c);
        char* t = (char*)((CIntel*)mgr)->Func_61d280(0x452);
        if (t) {
            t[0x30] |= 2;
        } else {
            char* obj = (char*)Func_639c00(0x34);
            char* task = obj ? (((CTaskComplexLeaveCar*)obj)->Ctor_65f0d0(v, 0, 0, 1, 0), obj) : 0;
            ((CUnk_6ac4b8_2*)(mgr + 4))->SetTask((CTask*)task, 3, 0);
        }
    }
    unsigned count = *(unsigned char*)(v + 0x488);
    for (unsigned i = 0; i < count; i++) {
        char* slot = *(char**)(v + 0x464 + i * 4);
        if (!slot)
            continue;
        char* mgr = *(char**)(slot + 0x47c);
        char* t = (char*)((CIntel*)mgr)->Func_61d280(0x452);
        if (t) {
            t[0x30] |= 2;
        } else {
            char* obj = (char*)Func_639c00(0x34);
            char* task = obj ? (((CTaskComplexLeaveCar*)obj)->Ctor_65f0d0(v, 0, 0, 1, 0), obj) : 0;
            ((CUnk_6ac4b8_2*)(mgr + 4))->SetTask((CTask*)task, 3, 0);
            BranchBulkCall_853e0c();
        }
    }
}

// the wanted level bucket (0..4) from the player's wanted level, with a police-vehicle check
// 0x41d880
unsigned char Func_41d880() {
    unsigned level = *(unsigned*)(FindPlayerWanted(-1) + 0x2c);
    if (level > 6) return 4;
    switch (level) {
        case 2:
            return (unsigned char)(((signed char)(BranchBulkCall_853e0c() & 3) < 3) * 2 + 2);
        case 3:
            return (unsigned char)(((signed char)(BranchBulkCall_853e0c() & 3) < 2) * 2 + 2);
        case 4:
        case 5:
        case 6:
            return (unsigned char)(((signed char)(BranchBulkCall_853e0c() & 3) < 1) * 2 + 2);
        case 0:
        case 1:
        default:
            return 4;
    }
}

// a vehicle-dependent mask plus 0x40 (0xd5 for wanted 2..6, 0xc4 otherwise)
// 0x41d900
unsigned char Func_41d900() {
    unsigned level = *(unsigned*)(FindPlayerWanted(-1) + 0x2c);
    if (level + 0xfffffffe > 4) {
        char* v = FindPlayerVehicle_41e(-1, false);
        unsigned char m = (unsigned char)-(int)(v != 0);
        return (unsigned char)((m & 0xc4) + 0x40);
    }
    char* v = FindPlayerVehicle_41e(-1, false);
    unsigned char m = (unsigned char)-(int)(v != 0);
    return (unsigned char)((m & 0xd5) + 0x40);
}

// 0x41dc50
char Func_41dc50_41e(char* e, char* v) {
    CMatrix* me = *(CMatrix**)(e + 0x14);
    CMatrix* mv = *(CMatrix**)(v + 0x14);
    const CVector* pe = me ? &me->pos : (CVector*)(e + 4);
    const CVector* pv = mv ? &mv->pos : (CVector*)(v + 4);
    CVector d = {pe->x - pv->x, pe->y - pv->y, pe->z - pv->z};
    d.Normalise();
    CVector fwd;
    if (me) {
        float* m = (float*)me;
        fwd.x = m[4];
        fwd.y = m[5];
        fwd.z = m[6];
    } else {
        float h = *(float*)(e + 0x10);
        fwd.x = -(float)sin(h);
        fwd.y = (float)cos(h);
        fwd.z = 0.0f;
    }
    float dot = fwd.x * d.x + fwd.y * d.y + fwd.z * d.z;
    if (dot > 0.0f)
        return 0;
    CVector fv;
    ((CPlaceable_41d*)v)->GetForward(&fv);
    float dot2 = fv.x * d.x + fv.y * d.y + fv.z * d.z;
    return dot2 >= 0.0f; // thresholds at 0x8a1f68 / 0x8a1f60 assumed 0.0
}

// Update the destination-assignment mission and return the horizontal distance to the target.
// 0x41dd60
float Func_41dd60(void* vehicle, CVector* target, int style, int setCruiseSpeed) {
    char* v = (char*)vehicle;
    signed char mission = v[0x3ba];
    switch (mission) {
        case 0x2d:
        case 0x2e:
        case 0x31:
        case 0x32:
            break;
        default:
            if ((mission == 8 || mission == 9) && !(5.0 < fabs(target->x - *(float*)(v + 0x3ec))) && !(5.0 < fabs(target->y - *(float*)(v + 0x3f0))))
                break;
            v[0x3b9] = (char)style;
            v[0x3bb] = 0;
            if ((unsigned char)setCruiseSpeed)
                v[0x3d0] = 20;
            *(unsigned*)(v + 0x3ac) = gTimeInMs_41e;
            if ((v[0x36] & 0xf8) != 0x60)
                v[0x36] = v[0x36] & 7 | 0x18;
            v[0x3ba] = 8 + (Func_4317b0_41e(v, target, 0, 0) != 0);
            break;
    }
    CMatrix* matrix = *(CMatrix**)(v + 0x14);
    const CVector* position = matrix ? &matrix->pos : (CVector*)(v + 4);
    float x = position->x - target->x;
    float y = position->y - target->y;
    return sqrtf(x * x + y * y);
}

// 0x41df00
float Func_41df00(void* veh, CVector* target, int style, int setCruise) {
    char* v = (char*)veh;
    bool inside = v[0x3ba] == 9 && fabs(target->x - *(float*)(v + 0x3ec)) <= 5.0f && fabs(target->y - *(float*)(v + 0x3f0)) <= 5.0f;
    if (!inside) {
        if (v[0x3ba] != 9) {
            v[0x3b9] = (char)style;
            v[0x3bb] = 0;
            if (setCruise)
                v[0x3d0] = 0x14;
            *(unsigned*)(v + 0x3ac) = gTimeInMs_41e;
            if ((v[0x36] & 0xf8) != 0x60)
                v[0x36] = (char)((v[0x36] & 7) | 0x18);
        }
        *(float*)(v + 0x3ec) = target->x;
        *(float*)(v + 0x3f0) = target->y;
        *(float*)(v + 0x3f4) = target->z;
        if (v[0x3ba] != 9)
            v[0x3ba] = 9;
    }
    CMatrix* matrix = *(CMatrix**)(v + 0x14);
    const CVector* position = matrix ? &matrix->pos : (CVector*)(v + 4);
    float x = position->x - target->x;
    float y = position->y - target->y;
    return sqrtf(x * x + y * y);
}

extern float g_8a1f78;  // 0x8a1f78
extern float g_8a1f7c;  // 0x8a1f7c
extern float g_8a1f80;  // 0x8a1f80
extern float g_8a1bc4;  // 0x8a1bc4
extern double g_8a1d48; // 0x8a1d48
extern double g_8a1f70; // 0x8a1f70

// 0x41e040
// Target-point update (kept while both axes stay within 0x8a1f70, for mission 0x0c/0x0d), else a new
// mission. Returns the 2D distance from the vehicle's position to the target.
float Func_41e040(void* veh, CVector* target, int style, int a3) {
    char* v = (char*)veh;
    if (C_41E(0x3ba) == 0x0c || C_41E(0x3ba) == 0x0d) {
        if (fabsf(target->x - F_41E(0x3ec)) > (float)g_8a1f70 || fabsf(target->y - F_41E(0x3f0)) > (float)g_8a1f70) {
            F_41E(0x3ec) = target->x;
            F_41E(0x3f0) = target->y;
            F_41E(0x3f4) = target->z;
        }
    } else {
        C_41E(0x3b9) = (char)style;
        C_41E(0x3bb) = 0;
        if ((char)a3 != 0)
            C_41E(0x3d0) = 0x14;
        U_41E(0x3ac) = gTimeInMs_41e;
        if ((C_41E(0x36) & 0xf8) != 0x60)
            C_41E(0x36) = (C_41E(0x36) & 7) | 0x18;
        C_41E(0x3ba) = (char)((Func_4317b0_41e(v, target, 0, 0) != 0) + 0x0c);
    }
    CVector* p = Pos_41e(v);
    float dx = p->x - target->x;
    float dy = p->y - target->y;
    return sqrtf(dx * dx + dy * dy);
}

// 0x41e180
// Same as 0x41e040 for missions 0x21 and 0x09; any other mission takes the target and sets mission 0x21.
float Func_41e180(void* veh, CVector* target, int style, int a3) {
    char* v = (char*)veh;
    if (C_41E(0x3ba) == 0x21 || C_41E(0x3ba) == 0x09) {
        if (fabsf(target->x - F_41E(0x3ec)) > (float)g_8a1f70 || fabsf(target->y - F_41E(0x3f0)) > (float)g_8a1f70) {
            F_41E(0x3ec) = target->x;
            F_41E(0x3f0) = target->y;
            F_41E(0x3f4) = target->z;
        }
    } else {
        C_41E(0x3b9) = (char)style;
        C_41E(0x3bb) = 0;
        if ((char)a3 != 0)
            C_41E(0x3d0) = 0x14;
        U_41E(0x3ac) = gTimeInMs_41e;
        if ((C_41E(0x36) & 0xf8) != 0x60)
            C_41E(0x36) = (C_41E(0x36) & 7) | 0x18;
        F_41E(0x3ec) = target->x;
        F_41E(0x3f0) = target->y;
        F_41E(0x3f4) = target->z;
        C_41E(0x3ba) = 0x21;
        Func_4317b0_41e(v, target, 0, 0);
    }
    CVector* p = Pos_41e(v);
    float dx = p->x - target->x;
    float dy = p->y - target->y;
    return sqrtf(dx * dx + dy * dy);
}

// 0x41e2d0
float Func_41e2d0(CVehicle* v, CVector* p) {
    Func_41dd60(v, p, 0, 1);
    char* e = (char*)v;
    e[0x42c] |= 4;
    e[0x3d0] = 10;
    return (float)sqrt((Pos_41e(e)->x - p->x) * (Pos_41e(e)->x - p->x) + (Pos_41e(e)->y - p->y) * (Pos_41e(e)->y - p->y));
}

// 0x41e360
// Sets the vehicle's +0x3d0 (cruise speed) from the distance to the player for missions 1 and 2, then
// clamps it to 10 when the player is moving slowly and close. Field meanings not yet known.
void Func_41e360_41e(char* v) {
    CVector tmp;
    CVector* q;
    int mode = *(int*)(FindPlayerWanted(-1) + 0x2c);
    if (mode == 2) {
        CVector* p = Pos_41e(v);
        q = FindPlayerCoors_560ce0(&tmp, -1);
        float dx = p->x - q->x, dy = p->y - q->y, dz = p->z - q->z;
        float d = sqrtf(dz * dz + dx * dx + dy * dy);
        if (FindPlayerVehicle_41e(-1, false) == 0) {
            if (d < g_8a1f7c) {
                C_41E(0x3d0) = 5;
                goto tail;
            }
            if (d < g_8a1bc4) {
                C_41E(0x3d0) = 0x12;
                goto tail;
            }
        } else {
            if (d < g_8a1f80) {
                C_41E(0x3d0) = 0x1b;
                goto tail;
            }
            if (d < g_8a1f7c) {
                C_41E(0x3d0) = 0x1e;
                goto tail;
            }
        }
        C_41E(0x3d0) = 0x22;
    } else if (mode == 1) {
        CVector* p = Pos_41e(v);
        q = FindPlayerCoors_560ce0(&tmp, -1);
        float dx = p->x - q->x, dy = p->y - q->y, dz = p->z - q->z;
        float d = sqrtf(dz * dz + dx * dx + dy * dy);
        if (FindPlayerVehicle_41e(-1, false) == 0) {
            if (d < g_8a1f7c) {
                C_41E(0x3d0) = 5;
                goto tail;
            }
            if (d < g_8a1bc4) {
                C_41E(0x3d0) = 0xd;
                goto tail;
            }
        } else {
            if (d < g_8a1f80) {
                C_41E(0x3d0) = 0xf;
                goto tail;
            }
            if (d < g_8a1f7c) {
                C_41E(0x3d0) = 0x16;
                goto tail;
            }
        }
        C_41E(0x3d0) = 0x19;
    }
tail:
    if (FindPlayerVehicle_41e(-1, false) == 0) {
        float* sp = (float*)(FindPlayerPed_41e(-1) + 0x44);
        float speed = sqrtf(sp[0] * sp[0] + sp[1] * sp[1] + sp[2] * sp[2]);
        if (speed < g_8a1f78) {
            CVector* p = Pos_41e(v);
            q = FindPlayerCoors_560ce0(&tmp, -1);
            float dx = q->x - p->x, dy = q->y - p->y, dz = q->z - p->z;
            if (sqrtf(dz * dz + dx * dx + dy * dy) < (float)g_8a1d48) {
                unsigned char b = (unsigned char)C_41E(0x3d0);
                if (b > 9)
                    b = 10;
                C_41E(0x3d0) = (char)b;
            }
        }
    }
}

extern CPool_41e* gVehPool_41e; // 0xc018ac (0xa18, with size)
extern double gDbl_8a1d10;      // 0x8a1d10
extern double gDbl_8a1dd8;      // 0x8a1dd8
extern double gDbl_8a1f28;      // 0x8a1f28
extern double gDbl_8a1f60;      // 0x8a1f60
extern double gDbl_8a1f88;      // 0x8a1f88
extern double gDbl_8a1f98;      // 0x8a1f98
extern double gDbl_8a1bc8;      // 0x8a1bc8
extern double gDbl_8a1e28;      // 0x8a1e28
extern float g_8a1f90;          // 0x8a1f90

// 0x41e650
// Scans the vehicle pool for cars close to v that are beside or behind it on its path (only while v moves)
// and sets their temp action (+0x3bb) and its end time (+0x3bc). Field meanings not yet known; draft.
void Func_41e650(CVehicle* veh) {
    char* v = (char*)veh;
    float speed = sqrtf(veh->m_moveSpeed[0] * veh->m_moveSpeed[0] + veh->m_moveSpeed[1] * veh->m_moveSpeed[1]);
    if (speed < (float)gDbl_8a1d10) return;
    float dirX = veh->m_moveSpeed[0] / speed;
    float dirY = veh->m_moveSpeed[1] / speed;
    unsigned now = gTimeInMs_41e;
    for (int i = gVehPool_41e->size - 1; i >= 0; i--) {
        char* o = gVehPool_41e->objects + i * 0xa18;
        if (((unsigned char)gVehPool_41e->flags[i] & 0x80) || o == 0) continue;
        int type = *(int*)(o + 0x590);
        if (type != 0 && type != 9) continue;
        unsigned char kind = (unsigned char)o[0x36] >> 3;
        if (kind != 2 && kind != 3) continue;
        if (o[0x4a4] != 1 || (o[0x428] & 1)) continue;
        char* drv = *(char**)(o + 0x460);
        if (drv && drv[0x484] != 1) continue;
        if (o == v || (o[0x428] & 6) || (o[0x42e] & 8)) continue;
        if (gModelInfos[*(short*)(o + 0x22)][0x4d] == 5) continue;

        CVector* vp = Pos_41e(v);
        CVector* op = Pos_41e(o);
        float dz = vp->z - op->z;
        if (dz < 0.0f) dz = -dz;
        if (dz >= (float)gDbl_8a1f28) continue;
        float dx = op->x - vp->x;
        float dy = op->y - vp->y;
        float dist = sqrtf(dx * dx + dy * dy);
        if (!(dist < speed * (float)gDbl_8a1f98 + (float)gDbl_8a1bc8)) continue;
        float oSpeed = sqrtf(*(float*)(o + 0x44) * *(float*)(o + 0x44) + *(float*)(o + 0x48) * *(float*)(o + 0x48));
        if (!((float)gDbl_8a1e28 < oSpeed)) continue;

        float along = (dirY * dy + dirX * dx) / dist;
        float ovx = *(float*)(o + 0x44), ovy = *(float*)(o + 0x48);
        char act = o[0x3bb];
        // ahead of v's motion: the other car is moving toward v
        bool closing = dx * ovx + ovy * dy < (float)gDbl_8a1dd8;
        if (along <= (float)gDbl_8a1f60) {
            if (closing && act != 1 && act != 0x18) {
                o[0x3bb] = 1;
                *(unsigned*)(o + 0x3bc) = now + 2000;
            }
        } else {
            char* om = *(char**)(o + 0x14);
            float fwd = *(float*)(om + 0x10) * dirX + *(float*)(om + 0x14) * dirY;
            if (fwd > g_8a1f90 || fwd < (float)gDbl_8a1f88) {
                if (act != 0x14 && act != 0x15) {
                    if (dx * dirY - dy * dirX <= (float)gDbl_8a1dd8)
                        act = 0x15;
                    else
                        act = 0x14;
                    if (fwd < 0.0f)
                        act = (act == 0x14) + 0x14;
                    if (act == 0x15)
                        act = 1;
                    o[0x3bb] = act;
                    *(unsigned*)(o + 0x3bc) = now + 0x9c4;
                }
                if (kind != 0xc)
                    o[0x36] = (char)((o[0x36] & 7) | 0x18);
            } else if (closing && act != 1 && act != 0x18) {
                o[0x3bb] = 1;
                *(unsigned*)(o + 0x3bc) = now + 4000;
            }
        }
    }
}

// Vehicle fields: +0x20 random seed, +0x22 model, +0x36 status << 3, +0x3c (a time), +0x44 move speed,
// +0x3ac / +0x3b0 times (last moving), +0x3b9 driving style, +0x3ba mission, +0x3bb temp action, +0x3bc its
// end time, +0x3c0 / +0x3c4 stuck time / count, +0x3d0 cruise speed, +0x3d1, +0x3d4 speed factor, +0x3dd
// target distance, +0x3ec target coords, +0x41c target entity, +0x424 car recording slot, +0x428 bit 0,
// +0x42c bit 2, +0x42d bit 7, +0x42e bit 3, +0x460 driver, +0x494 steer angle, +0x4a4, +0x4dc stopped
// counter, +0x514, +0x594 (3: no AI)
// 0x41ea40
void UpdateSimpleBikeAI(CVehicle* veh) {
    char* v = (char*)veh;
    if (veh->m_autoPilot.m_vehicleRecordingId >= 0 && !g_9f50c0[veh->m_autoPilot.m_vehicleRecordingId])
        return;
    if (veh->m_nVehicleSubType == 3)
        return;
    if (veh->m_autoPilot.m_nCarMission == 0x3b && (WantedLevel_41e() < 3 || !FindPlayerVehicle_41e(-1, false))) {
        veh->m_autoPilot.m_nCarMission = 0x16;
        veh->m_autoPilot.m_vecDestinationCoors.x = -6000.0f;
        veh->m_autoPilot.m_vecDestinationCoors.y = 10000.0f;
        veh->m_autoPilot.m_vecDestinationCoors.z = 500.0f;
    }
    if ((*(unsigned char*)&veh->m_nVehicleUpperFlags) & 1) {
        char m = (*(char*)&veh->m_autoPilot.m_nCarMission);
        if (m == 4 || m == 2 || m == 5 || m == 3 || m == 0x2b || m == 0x2c || m == 0x36 || m == 0x37)
            veh->m_autoPilot.m_nCruiseSpeed = Func_41d940(v);
    }
    CVector t;
    float d;
    char* pv;
    switch (veh->m_typeStatus >> 3) {
        case 2:
        case 3:
        case 12:
            switch ((*(char*)&veh->m_autoPilot.m_nCarMission)) {
                case 2:
                case 4:
                    d = PlayerDist2D_41e(v);
                    if (!((float)veh->m_autoPilot.m_nStraightLineDistance > d)) {
                        if (!Func_41dc50_41e(Func_560df0_41e(-1), v) || !(40.0f > d))
                            goto think;
                    }
                    veh->m_autoPilot.m_nCarMission = (*(char*)&veh->m_autoPilot.m_nCarMission) == 2 ? 3 : 5;
                    goto siren;
                case 3:
                case 5: {
                    bool five = (*(char*)&veh->m_autoPilot.m_nCarMission) == 5;
                    double slow = five ? 0.04f : 0.05;
                    d = PlayerDist2D_41e(v);
                    if (Func_41ce30_41e(v) < d) {
                        if (!Func_4317b0_41e(v, FindPlayerCoors_560ce0(&t, -1), 1, 0)) {
                            veh->m_autoPilot.m_nCarMission = five ? 4 : 2;
                            veh->m_hornTimer = (0);
                            veh->m_vehicleLowerFlagBytes[1] &= 0x7f;
                        }
                    } else {
                        if (!five && FindPlayerVehicle_41e(-1, false) && ((CVehicle*)v)->Func_554450(FindPlayerVehicle_41e(-1, false)) && veh->m_autoPilot.m_nTempAction != 7 && veh->m_autoPilot.m_nTempAction != 8) {
                            float sp = SpeedMag_41e(FindPlayerVehicle_41e(-1, false));
                            veh->m_autoPilot.m_nTempAction = 3;
                            (*(unsigned int*)&veh->m_autoPilot.m_nTempActionTime) = sp < 0.05 ? gTimeInMs_41e + 800 : gTimeInMs_41e + 50;
                        }
                        if (FindPlayerVehicle_41e(-1, false) && SpeedMag_41e(FindPlayerVehicle_41e(-1, false)) < slow)
                            (*(unsigned short*)&veh->pad_4d4[8]) = (unsigned short)(int)((*(unsigned short*)&veh->pad_4d4[8]) + gTimeStep * 16.666666);
                        else
                            (*(unsigned short*)&veh->pad_4d4[8]) = 0;
                        pv = FindPlayerVehicle_41e(-1, false);
                        if (!pv || ((CVehicle*)FindPlayerVehicle_41e(-1, false))->Func_70be30() || (SpeedMag_41e(FindPlayerVehicle_41e(-1, false)) < slow && (*(unsigned short*)&veh->pad_4d4[8]) > 2500)) {
                            if (!((*(unsigned char*)&veh->m_nVehicleUpperFlags) & 1))
                                goto common;
                            if ((veh->m_modelIndex != 0x1b0 || (*(unsigned short*)&veh->m_randomSeed) > 10000) && d < 10.0f)
                                StopCar_41e(v);
                        }
                    }
                    if (!((*(unsigned char*)&veh->m_nVehicleUpperFlags) & 1))
                        goto common;
                    Func_41e360_41e(v);
                    Func_41ce70_41e(v);
                    break;
                }
                case 8:
                    if (Dist2D_41e((CVector*)(v + 0x3ec), Pos_41e(v)) < (float)veh->m_autoPilot.m_nStraightLineDistance)
                        veh->m_autoPilot.m_nCarMission = 9;
                    break;
                case 9:
                case 0xd: {
                    bool nine = (*(char*)&veh->m_autoPilot.m_nCarMission) == 9;
                    d = Dist2D_41e((CVector*)(v + 0x3ec), Pos_41e(v));
                    if (d < (nine ? 3.0f : 1.0f)) {
                        (*(short*)&veh->m_autoPilot.m_nCarMission) = 0;
                        if (!nine && ((*(unsigned char*)&veh->m_nVehicleLowerFlags) & 4)) {
                            Func_41d610_41e(v);
                            (*(unsigned char*)&veh->m_nVehicleLowerFlags) &= 0xfb;
                        }
                    } else if ((float)veh->m_autoPilot.m_nStraightLineDistance + 5.0 < d && (gFrameCounter & 7) == 0) {
                        veh->m_autoPilot.m_nTempAction = 0;
                        veh->m_autoPilot.m_nCarMission = (Func_4317b0_41e(v, (CVector*)(v + 0x3ec), 1, 0) != 0) + (nine ? 8 : 0xc);
                    }
                    break;
                }
                case 10:
                case 0x1b:
                case 0x1c:
                    break;
                case 0xc:
                    if (Dist2D_41e((CVector*)(v + 0x3ec), Pos_41e(v)) < (float)veh->m_autoPilot.m_nStraightLineDistance)
                        veh->m_autoPilot.m_nCarMission = 0xd;
                    break;
                // near (mission + 1) / far (mission - 1) pairs on the target entity
                case 0xf:
                case 0x11:
                case 0x34:
                case 0x36:
                case 0x3d: {
                    char* e = (*(char**)&veh->m_autoPilot.m_TargetEntity);
                    if (!e)
                        goto clear;
                    if (Dist2D_41e(Pos_41e(e), Pos_41e(v)) < (float)veh->m_autoPilot.m_nStraightLineDistance) {
                        char m = (*(char*)&veh->m_autoPilot.m_nCarMission);
                        veh->m_autoPilot.m_nCarMission = m == 0x3d ? 0x3c : m + 1;
                        if (m == 0x11 && ((CVehicle*)v)->UsesSiren())
                            veh->m_vehicleLowerFlagBytes[1] |= 0x80;
                    }
                    break;
                }
                case 0x10: {
                    if (!(*(char**)&veh->m_autoPilot.m_TargetEntity)) {
                        veh->m_autoPilot.m_nCarMission = 1;
                        break;
                    }
                    if ((*(char**)&veh->m_autoPilot.m_TargetEntity) == FindPlayerVehicle_41e(-1, false))
                        Func_41ce70_41e(v);
                    char* e = (*(char**)&veh->m_autoPilot.m_TargetEntity);
                    if (Dist2D_41e(Pos_41e(e), Pos_41e(v)) > Func_41ce30_41e(v)) {
                        veh->m_autoPilot.m_nCarMission = 0xf;
                        JoinCarWithRoadSystem(v);
                    } else if (((CVehicle*)v)->Func_554450(e) && SpeedMag_41e(v) < 0.04f) {
                        veh->m_autoPilot.m_nTempAction = 3;
                        (*(unsigned int*)&veh->m_autoPilot.m_nTempActionTime) = gTimeInMs_41e + 800;
                    }
                    break;
                }
                case 0x12:
                case 0x35:
                case 0x37:
                case 0x3c: {
                    char* e = (*(char**)&veh->m_autoPilot.m_TargetEntity);
                    if (!e)
                        goto clear;
                    if (Func_41ce30_41e(v) < Dist2D_41e(Pos_41e(e), Pos_41e(v))) {
                        char m = (*(char*)&veh->m_autoPilot.m_nCarMission);
                        if (m == 0x12) {
                            veh->m_vehicleLowerFlagBytes[1] &= 0x7f;
                            veh->m_autoPilot.m_nCarMission = 0x11;
                            veh->m_hornTimer = (0);
                        } else
                            veh->m_autoPilot.m_nCarMission = m == 0x3c ? 0x3d : m - 1;
                        JoinCarWithRoadSystem(v);
                    }
                    break;
                }
                case 0x15:
                    if (!((*(unsigned char*)&veh->m_nVehicleUpperFlags) & 1))
                        goto common;
                    if (!FindPlayerVehicle_41e(-1, false))
                        veh->m_autoPilot.m_nCarMission = 0x40;
                    Func_41da40_41e(v);
                    Func_41ce70_41e(v);
                    break;
                case 0x18:
                    if (Dist2D_41e((CVector*)(v + 0x3ec), Pos_41e(v)) < 1.5f)
                        veh->m_autoPilot.m_nCarMission = 0x19;
                    Func_41ce70_41e(v);
                    break;
                case 0x19:
                    d = PlayerDist2D_41e(v);
                    if (d < 13.0) {
                        Func_41d610_41e(v);
                        veh->m_autoPilot.m_nCruiseSpeed = 0;
                        veh->m_autoPilot.m_nCarMission = 0xb;
                    }
                    if (d <= 70.0f && !(FindPlayerWanted(-1)[0x1e] & 4)) {
                        if (!((*(unsigned char*)&veh->m_nVehicleUpperFlags) & 1))
                            goto common;
                        if (WantedLevel_41e() != 0 && !(FindPlayerWanted(-1)[0x1e] & 7) && !Func_760870())
                            break;
                    }
                    Func_41d610_41e(v);
                    veh->m_autoPilot.m_nCruiseSpeed = 0;
                    veh->m_autoPilot.m_nCarMission = 0xb;
                    break;
                case 0x1a: {
                    CVector* p = Pos_41e(v);
                    float dx = FindPlayerCoors_560ce0(&t, -1)->x - p->x;
                    float dy = FindPlayerCoors_560ce0(&t, -1)->y - Pos_41e(v)->y;
                    float l = (float)sqrt(dy * dy + dx * dx);
                    if (l < 0.001)
                        l = 0.001f;
                    if (!FindPlayerVehicle_41e(-1, false) || 0.05 < dx / l * FindPlayerSpeed(-1)->x + FindPlayerSpeed(-1)->y * (dy / l))
                        veh->m_autoPilot.m_nCarMission = 5;
                    Func_41ce70_41e(v);
                    break;
                }
                case 0x1d:
                case 0x1e:
                case 0x1f:
                case 0x20:
                    if (veh->m_autoPilot.m_nStraightLineDistance < 0xf0) {
                        d = PlayerDist2D_41e(v);
                        if (Func_41ce30_41e(v) < d && !Func_4317b0_41e(v, FindPlayerCoors_560ce0(&t, -1), 1, 0))
                            veh->m_autoPilot.m_nCarMission += 0x24;
                    }
                    break;
                case 0x2b:
                    d = PlayerDist2D_41e(v);
                    if (!(d < (float)veh->m_autoPilot.m_nStraightLineDistance))
                        goto think;
                    veh->m_autoPilot.m_nCarMission = 0x2c;
                    goto siren;
                case 0x2c:
                    d = PlayerDist2D_41e(v);
                    if (Func_41ce30_41e(v) < d) {
                        if (!Func_4317b0_41e(v, FindPlayerCoors_560ce0(&t, -1), 1, 0)) {
                            veh->m_vehicleLowerFlagBytes[1] &= 0x7f;
                            veh->m_autoPilot.m_nCarMission = 0x2b;
                            veh->m_hornTimer = (0);
                        }
                    } else {
                        if (FindPlayerVehicle_41e(-1, false) && SpeedMag_41e(FindPlayerVehicle_41e(-1, false)) < 0.05)
                            (*(unsigned short*)&veh->pad_4d4[8]) += (unsigned short)Func_41cbe0_41e();
                        else
                            (*(unsigned short*)&veh->pad_4d4[8]) = 0;
                        float lim = veh->m_modelIndex == 0x20b ? 20000.0f : 2500.0f;
                        if (!FindPlayerVehicle_41e(-1, false) || ((CVehicle*)FindPlayerVehicle_41e(-1, false))->Func_70be30() || lim < (float)(*(unsigned short*)&veh->pad_4d4[8])) {
                            if (((*(unsigned char*)&veh->m_nVehicleUpperFlags) & 1) && d < 10.0f) {
                                StopCar_41e(v);
                                goto done2c;
                            }
                        }
                        char* drv = (*(char**)&veh->m_driver);
                        if (veh->m_modelIndex == 0x20b && drv) {
                            char* task = *(char**)(*(char**)(drv + 0x47c) + 0x10);
                            if (!task || ((int(__thiscall*)(char*))(*(void***)task)[4])(task) != 0xf4 || (!((CTaskQ_41e*)task)->Func_41cdd0(0x2bd) && !((CTaskQ_41e*)task)->Func_41cdd0(0x3fe))) {
                                void* m = CTask::operator new(0x40);
                                CTaskSeq_41e* seq = m ? ((CTaskSeq_41e*)m)->Ctor() : 0;
                                m = CTask::operator new(0x50);
                                seq->AddTask(m ? ((CTaskMem_41e*)m)->Ctor_664120(v) : 0);
                                m = CTask::operator new(0x44);
                                seq->AddTask(m ? ((CTaskMem_41e*)m)->Ctor_641740(FindPlayerPed_41e(-1), 0, 50.0f, 0x32, 8, 0) : 0);
                                CEventScriptCommand ev(3, (CTask*)seq, false);
                                ((CEventGroup*)(*(char**)((*(char**)&veh->m_driver) + 0x47c) + 0x68))->Add(&ev, false);
                                ((CPed*)(*(char**)&veh->m_driver))->SetCurrentWeapon(0x16);
                            }
                        }
                    }
                done2c:
                    if ((*(unsigned char*)&veh->m_nVehicleUpperFlags) & 1)
                        Func_41e360_41e(v);
                    Func_41ce70_41e(v);
                    break;
                case 0x40:
                    if (!((*(unsigned char*)&veh->m_nVehicleUpperFlags) & 1))
                        goto common;
                    if (FindPlayerVehicle_41e(-1, false))
                        veh->m_autoPilot.m_nCarMission = 0x15;
                    veh->m_autoPilot.m_nCruiseSpeed = 10;
                    Func_41ce70_41e(v);
                    break;
                case 0x41:
                case 0x42:
                case 0x43:
                case 0x44:
                    d = PlayerDist2D_41e(v);
                    if (d < (float)veh->m_autoPilot.m_nStraightLineDistance)
                        veh->m_autoPilot.m_nCarMission -= 0x24;
                    break;
                default: {
                    if (!((*(unsigned char*)&veh->m_nVehicleUpperFlags) & 1))
                        goto common;
                    if (WantedLevel_41e() <= 0 || Func_760870())
                        break;
                    CVector* p = Pos_41e(v);
                    float a = FindPlayerCoors_560ce0(&t, -1)->x - p->x;
                    if (!(a >= 0.0))
                        a = -a;
                    if (a <= 10.0) {
                        p = Pos_41e(v);
                        a = FindPlayerCoors_560ce0(&t, -1)->y - p->y;
                        if (!(a >= 0.0))
                            a = -a;
                        if (a <= 10.0) {
                            if ((*(char*)&veh->m_autoPilot.m_nCarMission) == 1) {
                                if ((veh->m_typeStatus & 0xf8) != 0x60)
                                    veh->m_typeStatus = (veh->m_typeStatus & 7) | 0x18;
                                StopCar_41e(v);
                            }
                            break;
                        }
                    }
                    veh->m_autoPilot.m_nCruiseSpeed = Func_41d940(v);
                    if ((veh->m_typeStatus & 0xf8) != 0x60)
                        veh->m_typeStatus = (veh->m_typeStatus & 7) | 0x18;
                    unsigned char m;
                    if (((CVehicle*)v)->Func_70b040() == 4)
                        m = Func_41d900();
                    else if (((CVehicle*)v)->Func_70b040() == 2) {
                        veh->m_autoPilot.m_nCarMission = 0x2b;
                        veh->m_autoPilot.m_nTempAction = 0;
                        veh->m_autoPilot.m_nCarDrivingStyle = 2;
                        break;
                    } else
                        m = Func_41d880();
                    veh->m_autoPilot.m_nCarMission = m;
                    veh->m_autoPilot.m_nTempAction = 0;
                    veh->m_autoPilot.m_nCarDrivingStyle = 2;
                    break;
                }
                siren:
                    if (((CVehicle*)v)->UsesSiren())
                        veh->m_vehicleLowerFlagBytes[1] |= 0x80;
                think:
                    Func_41ce70_41e(v);
                    break;
            }
            break;
        case 4:
        case 5:
            veh->m_autoPilot.m_nCruiseSpeed = 0;
        clear:
            veh->m_autoPilot.m_nCarMission = 0;
            break;
    }
    if (((*(unsigned char*)&veh->m_nVehicleUpperFlags) & 1) && WantedLevel_41e() > 0 && Func_760880()) {
        Func_41d610_41e(v);
        veh->m_autoPilot.m_nCruiseSpeed = 0;
        veh->m_autoPilot.m_nCarMission = 0;
    }
common:
    {
        float sp2 = veh->m_moveSpeed[0] * veh->m_moveSpeed[0] + veh->m_moveSpeed[1] * veh->m_moveSpeed[1];
        if (sp2 > 0.0025f) {
            (*(unsigned int*)&veh->m_autoPilot.m_nTimeSwitchedToRealPhysics) = gTimeInMs_41e;
            (*(unsigned int*)&veh->m_autoPilot.m_nTimeToStartMission) = gTimeInMs_41e;
        }
        char m = (*(char*)&veh->m_autoPilot.m_nCarMission);
        // stuck: a reversing / turning temp action, more often when stuck again within 10 s
        if (!veh->m_autoPilot.m_nTempAction && m && m != 0xb && m != 6 && veh->m_autoPilot.m_nCruiseSpeed && m != 0x1b && m != 0x1c && m != 0x1d && m != 0x1e && m != 0x1f && m != 0x20 && m != 0x35) {
            if (gTimeInMs_41e - (*(unsigned int*)&veh->m_lastCollisionTime) > 500)
                (*(unsigned int*)&veh->m_autoPilot.m_nTimeToStartMission) = gTimeInMs_41e;
            if (sp2 < 0.000144f) {
                char style = veh->m_autoPilot.m_nCarDrivingStyle;
                int lim = 1000;
                if (style == 0 || style == 4)
                    lim = (((*(unsigned short*)&veh->m_randomSeed) & 0xf) + 0x28) * 500;
                if ((int)(gTimeInMs_41e - (*(unsigned int*)&veh->m_autoPilot.m_nTimeToStartMission)) > lim) {
                    if (gTimeInMs_41e < (*(unsigned int*)&veh->m_autoPilot.m_LastUpdateTimeMs) + 10000)
                        veh->m_autoPilot.m_ucTempActionMode = (veh->m_autoPilot.m_ucTempActionMode + 1) % 4;
                    else
                        veh->m_autoPilot.m_ucTempActionMode = 0;
                    (*(unsigned int*)&veh->m_autoPilot.m_LastUpdateTimeMs) = gTimeInMs_41e;
                    if (m == 1 && (*(char*)&veh->m_nCreatedBy) != 2 && !(veh->m_vehicleLowerFlagBytes[2] & 8)) {
                        (*(unsigned int*)&veh->m_autoPilot.m_nTempActionTime) = gTimeInMs_41e + 700;
                        veh->m_autoPilot.m_nTempAction = 3;
                    } else
                        switch (veh->m_autoPilot.m_ucTempActionMode) {
                            case 0:
                                veh->m_autoPilot.m_nTempAction = 3;
                                (*(unsigned int*)&veh->m_autoPilot.m_nTempActionTime) = gTimeInMs_41e + 1500;
                                break;
                            case 1:
                                (*(unsigned int*)&veh->m_autoPilot.m_nTempActionTime) = gTimeInMs_41e + 4000;
                                veh->m_autoPilot.m_nTempAction = 3;
                                break;
                            case 2:
                                (*(unsigned int*)&veh->m_autoPilot.m_nTempActionTime) = gTimeInMs_41e + 2500;
                                veh->m_autoPilot.m_nTempAction = 0xd;
                                break;
                            case 3:
                                veh->m_autoPilot.m_nTempAction = 0xe;
                                (*(unsigned int*)&veh->m_autoPilot.m_nTempActionTime) = gTimeInMs_41e + 2500;
                                break;
                        }
                    (*(unsigned int*)&veh->m_autoPilot.m_nTimeToStartMission) = gTimeInMs_41e;
                    if ((*(char*)&veh->m_nCreatedBy) == 1 && (style == 0 || style == 1 || style == 4 || style == 6))
                        veh->m_autoPilot.m_nCarDrivingStyle = 2;
                    if ((veh->m_typeStatus & 0xf8) == 0x10)
                        veh->m_typeStatus = (veh->m_typeStatus & 7) | 0x18;
                    ((void(__thiscall*)(char*))(*(void***)v)[0xd8 / 4])(v);
                }
            }
        }
    }
    if (!((*(unsigned short*)&veh->m_randomSeed) & 7) && gTimeInMs_41e - (*(unsigned int*)&veh->m_autoPilot.m_nTimeSwitchedToRealPhysics) > 30000 && gPrevTimeInMs - (*(unsigned int*)&veh->m_autoPilot.m_nTimeSwitchedToRealPhysics) <= 30000 && (*(char*)&veh->m_autoPilot.m_nCarMission) == 1 && !Func_4a38e0(v)) {
        SlowVehicleAtPathNode(v);
        veh->m_autoPilot.m_nCarDrivingStyle = 2;
        veh->m_autoPilot.m_nTempAction = 3;
        (*(unsigned int*)&veh->m_autoPilot.m_nTempActionTime) = gTimeInMs_41e + 400;
    }
    if (((*(unsigned char*)&veh->m_nVehicleUpperFlags) & 1) && ((*(char*)&veh->m_autoPilot.m_nCarMission) == 2 || (*(char*)&veh->m_autoPilot.m_nCarMission) == 3) && FindPlayerVehicle_41e(-1, false) && ((CVehicle*)FindPlayerVehicle_41e(-1, false))->Func_70b040() == 2)
        veh->m_autoPilot.m_nCarMission = 4;
    if (-0.7f > ((*(CMatrix**)&veh->m_matrix))->at.z) {
        veh->m_autoPilot.m_nTempAction = 1;
        (*(unsigned int*)&veh->m_autoPilot.m_nTempActionTime) = gTimeInMs_41e + 1000;
    }
    // chasing the player: overtaking moves while the player is faster
    if ((!veh->m_autoPilot.m_nTempAction || veh->m_autoPilot.m_nTempAction == 0x17)) {
        switch ((*(char*)&veh->m_autoPilot.m_nCarMission)) {
            case 2:
            case 3:
            case 4:
            case 5:
            case 0x2b:
            case 0x2c: {
                if (!FindPlayerVehicle_41e(-1, false))
                    break;
                CMatrix* pm = *(CMatrix**)(FindPlayerVehicle_41e(-1, false) + 0x14);
                CVector pf = pm->up;
                pf.z = 0.0f;
                pf.Normalise();
                CVector vf;
                ((CVehicle*)v)->GetForward(&vf);
                vf.z = 0.0f;
                vf.Normalise();
                CMatrix* vm = (*(CMatrix**)&veh->m_matrix);
                if (FindPlayerSpeed(-1)->Magnitude() > SpeedMag_41e(v) && FindPlayerSpeed(-1)->Magnitude() > 0.1 && (*(CMatrix**)(FindPlayerVehicle_41e(-1, false) + 0x14))->up.y * vm->up.y + vm->up.x * pm->up.x > 0.0) {
                    CVector* p = Pos_41e(v);
                    double px = p->x;
                    float dx = (float)(px - FindPlayerCoors_560ce0(&t, -1)->x);
                    double py = Pos_41e(v)->y;
                    float dy = (float)(py - FindPlayerCoors_560ce0(&t, -1)->y);
                    float sx = FindPlayerSpeed(-1)->x;
                    float sy = FindPlayerSpeed(-1)->y;
                    double dot = dx * sx + dy * sy;
                    double half = (float)sqrt(dx * dx + dy * dy) * 0.5;
                    if ((float)sqrt((double)sx * sx + (double)sy * sy) * half < dot) {
                        CVector* q = Pos_41e(v);
                        CVector* c = FindPlayerCoors_560ce0(&t, -1);
                        CVector diff;
                        diff.x = c->x - q->x;
                        diff.y = c->y - q->y;
                        diff.z = c->z - q->z;
                        if (diff.Magnitude() > 12.0f) {
                            veh->m_autoPilot.m_nTempAction = 1;
                            (*(unsigned int*)&veh->m_autoPilot.m_nTempActionTime) = gTimeInMs_41e + 250;
                        }
                        q = Pos_41e(v);
                        c = FindPlayerCoors_560ce0(&t, -1);
                        diff.x = c->x - q->x;
                        diff.y = c->y - q->y;
                        diff.z = c->z - q->z;
                        if (diff.Magnitude() < 20.0f && vf.x * pf.x + pf.y * vf.y + vf.z * pf.z > 0.8 && FindPlayerSpeed(-1)->Magnitude() > 0.6f && FindPlayerSpeed(-1)->Magnitude() - 0.2 > SpeedMag_41e(v)) {
                            veh->m_autoPilot.m_nTempAction = 0x17;
                            (*(unsigned int*)&veh->m_autoPilot.m_nTempActionTime) = gTimeInMs_41e + 250;
                            CVector* s = FindPlayerSpeed(-1);
                            float ox = s->x * 120.0, oy = 120.0 * s->y;
                            c = FindPlayerCoors_560ce0(&t, -1);
                            float tx = ox + c->x, ty = c->y + oy;
                            q = Pos_41e(v);
                            double a = GetATanOfXY(tx - q->x, ty - q->y);
                            float ang = (float)(a - GetATanOfXY(vm->up.x, ((*(CMatrix**)&veh->m_matrix))->up.y));
                            while (ang < -3.1415927410125732)
                                ang = (float)(ang + 6.2831854820251465);
                            while (ang > 3.1415927410125732)
                                ang = (float)(ang - 6.2831854820251465);
                            float lim = Func_429a70_41e(v);
                            if (ang < -lim)
                                ang = -lim;
                            if (ang > lim)
                                ang = lim;
                            veh->m_steerAngle = ang;
                        }
                    }
                }
                if (vf.x * pf.x + pf.y * vf.y + vf.z * pf.z < -0.8 && FindPlayerSpeed(-1)->Magnitude() > 0.3f) {
                    CVector* q = Pos_41e(v);
                    CVector* c = FindPlayerCoors_560ce0(&t, -1);
                    CVector diff;
                    diff.x = c->x - q->x;
                    diff.y = c->y - q->y;
                    diff.z = c->z - q->z;
                    if (diff.Magnitude() < 45.0f) {
                        q = Pos_41e(v);
                        c = FindPlayerCoors_560ce0(&t, -1);
                        diff.x = c->x - q->x;
                        diff.y = c->y - q->y;
                        diff.z = c->z - q->z;
                        float side = DotProduct(diff, ((CPlaceable*)v)->GetRight());
                        if (SpeedMag_41e(v) > 0.5f) {
                            if (fabs(side) < 15.0)
                                veh->m_autoPilot.m_nTempAction = side >= 0.0f ? 5 : 4;
                            (*(unsigned int*)&veh->m_autoPilot.m_nTempActionTime) = gTimeInMs_41e + 2000;
                        }
                    }
                }
                break;
            }
        }
    }
    if ((veh->m_vehicleLowerFlagBytes[1] & 0x80) && (unsigned char)((*(unsigned short*)&veh->m_randomSeed) ^ rand()) == 0xad)
        veh->m_hornTimer = (0x2d);
    float target = 1.0f;
    if ((*(char*)&veh->m_autoPilot.m_nCarMission) == 1)
        target = GetFactor((*(unsigned char*)&veh->m_autoPilot.field_41));
    float step = gTimeStep * 0.01;
    float diff = veh->m_autoPilot.m_SpeedMult - target;
    if (diff < 0.0f)
        diff = -diff;
    if (step <= diff)
        target = veh->m_autoPilot.m_SpeedMult <= target ? step + veh->m_autoPilot.m_SpeedMult : veh->m_autoPilot.m_SpeedMult - step;
    veh->m_autoPilot.m_SpeedMult = target;
    // braking for (or in) aircraft and boats: the player's vehicle kind against ours
    if (((*(unsigned char*)&veh->m_nVehicleUpperFlags) & 1) && WantedLevel_41e() > 0) {
        bool air = false, boat = false;
        if (FindPlayerVehicle_41e(-1, false)) {
            if (((CVehicle*)FindPlayerVehicle_41e(-1, false))->Func_70b040() == 1 || ((CVehicle*)FindPlayerVehicle_41e(-1, false))->Func_70b040() == 2)
                air = true;
            boat = ((CVehicle*)FindPlayerVehicle_41e(-1, false))->Func_70b040() == 4;
        } else if (((CIntel*)*(char**)(FindPlayerPed_41e(-1) + 0x47c))->GetTaskSwim())
            boat = true;
        else
            air = true;
        if (air) {
            if (((CVehicle*)v)->Func_70b040() == 4) {
                veh->m_autoPilot.m_nTempAction = 1;
                (*(unsigned int*)&veh->m_autoPilot.m_nTempActionTime) = gTimeInMs_41e + 1000;
            }
        } else if (boat) {
            if (((CVehicle*)v)->Func_70b040() == 1 || ((CVehicle*)v)->Func_70b040() == 2) {
                veh->m_autoPilot.m_nTempAction = 1;
                (*(unsigned int*)&veh->m_autoPilot.m_nTempActionTime) = gTimeInMs_41e + 1000;
            }
        }
    }
    // every 16 frames, random cars while wanted: cruise speed 10 less one per nearby cop / gang ped
    if ((gFrameCounter & 0xf) == 0xe && ((*(unsigned char*)&veh->m_nVehicleUpperFlags) & 1) && ((veh->m_typeStatus >> 3) == 2 || (veh->m_typeStatus >> 3) == 3) && (*(char*)&veh->m_autoPilot.m_nCarMission) == 1 && veh->m_nVehicleSubType == 0 && g_c98fcc) {
        int n = 0;
        for (int i = gPedPool_41e->size; i;) {
            i--;
            if (gPedPool_41e->flags[i] & 0x80)
                continue;
            char* p = gPedPool_41e->objects + i * 0x7c4;
            if (!p)
                continue;
            int type = *(int*)(p + 0x598);
            if (type < 7 || type > 0x11)
                continue;
            CVector* pp = Pos_41e(p);
            CVector* vp = ((CPlaceable*)v)->GetPosition();
            CVector dd;
            dd.x = vp->x - pp->x;
            dd.y = vp->y - pp->y;
            dd.z = vp->z - pp->z;
            if (dd.Magnitude() < 10.0f)
                n++;
        }
        int c = 10 - n;
        if (c < 1)
            c = 1;
        veh->m_autoPilot.m_nCruiseSpeed = c;
    }
}
#undef B_41E
#undef C_41E
#undef I_41E
#undef U_41E
#undef US_41E
#undef F_41E

// Empty: a debug printf compiled out (callers pass format strings and arguments).
// 0x421900
void Func_421900(const char* fmt, ...) {}

// 0x421950
float Max(float a, float b) {
    if (a > b)
        return a;
    return b;
}

struct CVector2D_421 {
    float x, y;
    float Magnitude();
};
// 0x4219e0
float CVector2D_421::Magnitude() { return sqrtf(x * x + y * y); }

// two shorts compared (a node address: area, node?); class unknown
struct CShortPair_421 {
    short a, b;
    int IsEqual(const CShortPair_421* o);
    int IsNotEqual(const CShortPair_421* o);
    int IsLess(const CShortPair_421* o);
    CVector* ToVector(CVector* out);
};
// 0x421a90
int CShortPair_421::IsEqual(const CShortPair_421* o) {
    if (a == o->a && b == o->b)
        return 1;
    return 0;
}

// 0x421ac0
int CShortPair_421::IsNotEqual(const CShortPair_421* o) {
    if (a == o->a && b == o->b)
        return 0;
    return 1;
}

// lexicographic less-than on the two unsigned shorts
// 0x421af0
int CShortPair_421::IsLess(const CShortPair_421* o) {
    if ((unsigned short)a >= (unsigned short)o->a && ((unsigned short)a != (unsigned short)o->a || (unsigned short)b >= (unsigned short)o->b))
        return 0;
    return 1;
}

struct CPathNode_421 {
    char pad[8];
    short x, y, z; // +0x8
    CVector GetPos();
};
// 0x421b80
CVector CPathNode_421::GetPos() {
    CVector v;
    v.x = x * 0.125;
    v.y = y * 0.125;
    v.z = z * 0.125;
    return v;
}

// the pair as a position (1/8 units), z 0
// 0x421bd0
CVector* CShortPair_421::ToVector(CVector* out) {
    out->x = a * 0.125;
    out->y = b * 0.125;
    out->z = 0.0f;
    return out;
}

// 0x421c60
void Func_421c60(int a0) { Func_853dfa(a0); }

// 0x421c80
void CUnk_41b0e0_t4681d0::Func_421c80(float a0, float a1, float a2) {
    field_0 = a0;
    field_4 = a1;
    field_8 = a2;
}

// 0x421d10
void CPlaceable::SetPosn(float x, float y, float z) {
    float* p = m_matrix ? &m_matrix->pos.x : &m_placement.x;
    p[0] = x;
    p[1] = y;
    p[2] = z;
}

struct CCamera_421 {
    bool IsSphereVisible(const CVector* c, float r, const void* m);
    bool IsSphereVisibleEither(const CVector* c, float r);
}; // 0x421df0, 0x421f00 (the camera at 0xbfc448)
void* RwV3dTransformPoints(CVector* out, const CVector* in, int n, const void* m); // 0x8225a0 (RenderWare)
extern float gFarClip, gNearClip;                                                  // 0xccef28, 0xccef2c: y range of the view
// the sphere (centre in world, transformed by the rw matrix into view space) is inside the view
// frustum: y range, then the four side planes (normals at +0xb24.. of the camera)
// 0x421df0
bool CCamera_421::IsSphereVisible(const CVector* c, float r, const void* m) {
    CVector p = *c;
    RwV3dTransformPoints(&p, &p, 1, m);
    if (!(gNearClip <= p.y + r) || !(gFarClip >= p.y - r))
        return false;
    float* n = (float*)((char*)this + 0xb24);
    if (n[1] * p.y + p.x * n[0] > r)
        return false;
    if (!(n[4] * p.y + p.x * n[3] <= r))
        return false;
    if (n[7] * p.y + p.z * n[8] > r)
        return false;
    if (!(r >= p.z * n[11] + n[10] * p.y))
        return false;
    return true;
}

// the sphere is visible through the camera's main view matrix (+0xa4c) or, when +0x970 is set, the
// second one (+0xa94)
// 0x421f00
bool CCamera_421::IsSphereVisibleEither(const CVector* c, float r) {
    if (IsSphereVisible(c, r, (char*)this + 0xa4c))
        return true;
    if (((char*)this)[0x970])
        return IsSphereVisible(c, r, (char*)this + 0xa94);
    return false;
}

// a timer (start +0, duration +4, running +8, restart pending +9): started now when pending; true once over
struct CTimer_422 {
    bool IsOutOfTime();
    unsigned start, duration;
    char running, restart;
}; // 0x422000
extern unsigned gTimeInMs_422; // 0xc0fd74
// 0x422000
bool CTimer_422::IsOutOfTime() {
    if (!running)
        return false;
    if (restart) {
        start = gTimeInMs_422;
        restart = 0;
    }
    return start + duration <= gTimeInMs_422;
}

// Eight global collision models (used by CModelInfo::Initialise 0x4d0a90 for the generic models).
// 0x899110 target: ??__EgColModel_9e09d0@@YAXXZ
// 0x89d1d0 target: ??__FgColModel_9e09d0@@YAXXZ
CColModel_41a gColModel_9e09d0; // 0x9e09d0
// 0x899130 target: ??__EgColModel_9e0a00@@YAXXZ
// 0x89d1e0 target: ??__FgColModel_9e0a00@@YAXXZ
CColModel_41a gColModel_9e0a00; // 0x9e0a00
// 0x899150 target: ??__EgColModel_9e0a30@@YAXXZ
// 0x89d1f0 target: ??__FgColModel_9e0a30@@YAXXZ
CColModel_41a gColModel_9e0a30; // 0x9e0a30
// 0x899170 target: ??__EgColModel_9e0a60@@YAXXZ
// 0x89d200 target: ??__FgColModel_9e0a60@@YAXXZ
CColModel_41a gColModel_9e0a60; // 0x9e0a60
// 0x899190 target: ??__EgColModel_9e0a90@@YAXXZ
// 0x89d210 target: ??__FgColModel_9e0a90@@YAXXZ
CColModel_41a gColModel_9e0a90; // 0x9e0a90
// 0x8991b0 target: ??__EgColModel_9e0ac0@@YAXXZ
// 0x89d220 target: ??__FgColModel_9e0ac0@@YAXXZ
CColModel_41a gColModel_9e0ac0; // 0x9e0ac0
// 0x8991d0 target: ??__EgColModel_9e0af0@@YAXXZ
// 0x89d230 target: ??__FgColModel_9e0af0@@YAXXZ
CColModel_41a gColModel_9e0af0; // 0x9e0af0
// 0x8991f0 target: ??__EgColModel_9e0b20@@YAXXZ
// 0x89d240 target: ??__FgColModel_9e0b20@@YAXXZ
CColModel_41a gColModel_9e0b20; // 0x9e0b20
// 0x899210 target: ??__EgColModel_9e0b50@@YAXXZ
// 0x89d250 target: ??__FgColModel_9e0b50@@YAXXZ
CColModel_41a gColModel_9e0b50; // 0x9e0b50: weapon models' col model (0x5ce640)
// 0x899080 target: ??__EgColModel_9e057c@@YAXXZ
// 0x89d180 target: ??__FgColModel_9e057c@@YAXXZ
CColModel_41a gColModel_9e057c; // 0x9e057c: clump (hier) models' col model (0x5ce6c0)
// 0x8990d0 target: ??__EgColModel_9e0970@@YAXXZ
// 0x89d1b0 target: ??__FgColModel_9e0970@@YAXXZ
CColModel_41a gColModel_9e0970; // 0x9e0970: ped models' col model (0x5d1e20)

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_91414c; // 0x91414c
// 0x899020 target: ??__Eg_9e054c@@YAXXZ
float g_9e054c = g_91414c * 10.0; // 0x9e054c
extern float g_914160;            // 0x914160
// 0x899040 target: ??__Eg_9e0564@@YAXXZ
float g_9e0564 = g_914160 * 10.0; // 0x9e0564
extern float g_914170;            // 0x914170
// 0x899060 target: ??__Eg_9e0578@@YAXXZ
float g_9e0578 = g_914170 * 10.0; // 0x9e0578
extern float g_914188;            // 0x914188
// 0x899230 target: ??__Eg_9e0ba8@@YAXXZ
float g_9e0ba8 = g_914188 * 10.0; // 0x9e0ba8

// global collision models (static initializers)
// 0x8990f0 target: ??__EgColModel_9e09a0@@YAXXZ
// 0x89d1c0 target: ??__FgColModel_9e09a0@@YAXXZ
CColModel_41a gColModel_9e09a0; // 0x9e09a0
// 0x8990a0 target: ??__EgCutColModels@@YAXXZ
// 0x89d190 target: ??__FgCutColModels@@YAXXZ
CColModel_41a gCutColModels[20]; // 0x9e05b0

// 0x41c650
void FreeSharedCollision() {
    gColModel_9e057c.RemoveCollisionVolumes();
    gColModel_9e0970.RemoveCollisionVolumes();
    gColModel_9e09a0.RemoveCollisionVolumes();
    gColModel_9e09d0.RemoveCollisionVolumes();
    gColModel_9e0a00.RemoveCollisionVolumes();
    gColModel_9e0a30.RemoveCollisionVolumes();
    gColModel_9e0a60.RemoveCollisionVolumes();
    gColModel_9e0a90.RemoveCollisionVolumes();
    gColModel_9e0ac0.RemoveCollisionVolumes();
    gColModel_9e0af0.RemoveCollisionVolumes();
    gColModel_9e0b20.RemoveCollisionVolumes();
    gColModel_9e0b50.RemoveCollisionVolumes();
    for (int i = 0; i < 20; ++i)
        gCutColModels[i].RemoveCollisionVolumes();
}

extern double gDraft_8a1d38; // 0x8a1d38
extern double gDraft_8a1f28; // 0x8a1f28
extern float gDraft_8a1f30;  // 0x8a1f30
extern float gDraft_c0fd50;  // 0xc0fd50

// Field offsets follow the original object layout.
class CBulkView_41b0e0 {
public:
    unsigned int Func_41cb90();
    unsigned int Func_41cd40(int param_2);
    void Func_422030(unsigned short param_2);
    unsigned char Func_41b330(int param_2);
    void Func_41cc80(unsigned int param_2);
    void Func_4219c0(unsigned int param_2, unsigned int param_3);
    void Func_421a50(unsigned short param_2, unsigned short param_3);
    bool Func_421c10(unsigned short param_2);
    void Func_421fc0(unsigned int param_2);
    void Func_421fd0(unsigned int param_2);
    void Func_421fe0(unsigned int param_2, unsigned int param_3);
    int Func_41b2d0(int param_2);
    int Func_41b2f0(int param_2);
    void Func_41b380(int param_2, unsigned char param_3);
    bool Func_41c750(unsigned short param_2);
    void Func_41cbb0(char param_2);
    void Func_421f70(unsigned int* param_2);
    void Func_421f90(char param_2);
    void Func_41b350(int param_2, char param_3);
    int Func_41dae0(int param_2);
    int Func_421c30(unsigned int param_2);
    void Func_41be30(int param_2);
    int Func_41c770(unsigned short param_2);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x4];
    int field_4;           // +0x4
    unsigned char field_8; // +0x8
    char pad_9[0x5];
    unsigned short field_e; // +0xe
    char pad_10[0x26];
    unsigned char field_36; // +0x36
    char pad_37[0xd];
    unsigned int field_44; // +0x44
    unsigned int field_48; // +0x48
    unsigned int field_4c; // +0x4c
    char pad_50[0x3d8];
    unsigned char field_428; // +0x428
    char pad_429[0x6b];
    unsigned int field_494; // +0x494
    char pad_498[0x4];
    unsigned int field_49c; // +0x49c
    unsigned int field_4a0; // +0x4a0
};

// 0x41b180
void Func_41b180(float* param_1, float* param_2) {
    if ((((*(char*)((intptr_t)param_2 + 0x2b) != '\0') && (*param_2 <= *param_1)) &&
         (*param_1 <= param_2[2])) &&
        ((param_2[3] <= param_1[1] && (param_1[1] <= param_2[1])))) {
        *(unsigned char*)((intptr_t)param_2 + 0x29) = 1;
    }
    return;
}

// 0x41b2d0
int CBulkView_41b0e0::Func_41b2d0(int param_2) {
    int* param_1 = (int*)this;
    return (param_2 - *param_1) / 0x2c;
}

// 0x41b2f0
int CBulkView_41b0e0::Func_41b2f0(int param_2) {
    int* param_1 = (int*)this;
    if ((*(unsigned char*)(param_2 + param_1[1]) & 0x80) != 0) {
        return 0;
    }
    return param_2 * 0x2c + *param_1;
}

// 0x41b330
unsigned char CBulkView_41b0e0::Func_41b330(int param_2) {
    int param_1 = (intptr_t)this;
    return *(unsigned char*)(this->field_4 + param_2) & 0x7f;
}

// 0x41b350
void CBulkView_41b0e0::Func_41b350(int param_2, char param_3) {
    int param_1 = (intptr_t)this;
    unsigned char* pbVar1;

    if (param_3 != '\0') {
        pbVar1 = (unsigned char*)(this->field_4 + param_2);
        *pbVar1 = *pbVar1 | 0x80;
        return;
    }
    pbVar1 = (unsigned char*)(param_2 + this->field_4);
    *pbVar1 = *pbVar1 & 0x7f;
    return;
}

// 0x41b380
void CBulkView_41b0e0::Func_41b380(int param_2, unsigned char param_3) {
    int param_1 = (intptr_t)this;
    unsigned char* pbVar1;

    pbVar1 = (unsigned char*)(this->field_4 + param_2);
    *pbVar1 = *pbVar1 ^ (*(unsigned char*)(this->field_4 + param_2) ^ param_3) & 0x7f;
    return;
}

// 0x41be30
void CBulkView_41b0e0::Func_41be30(int param_2) {
    int* param_1 = (int*)this;
    int iVar1;

    iVar1 = (param_2 - *param_1) / 0x2c;
    *(unsigned char*)(param_1[1] + iVar1) = *(unsigned char*)(param_1[1] + iVar1) | 0x80;
    if (iVar1 < param_1[3]) {
        param_1[3] = iVar1;
    }
    return;
}

// 0x41c750
bool CBulkView_41b0e0::Func_41c750(unsigned short param_2) {
    int param_1 = (intptr_t)this;
    return *(int*)(param_1 + 0x804 + (unsigned int)(param_2 >> 10) * 4) != 0;
}

// 0x41c770
int CBulkView_41b0e0::Func_41c770(unsigned short param_2) {
    int param_1 = (intptr_t)this;
    return *(int*)(param_1 + 0x924 + (unsigned int)(param_2 >> 10) * 4) + (param_2 & 0x3ff) * 0xe;
}

// 0x41cae0
unsigned char Func_41cae0() {
    return 0;
}

// 0x41cb90
unsigned int CBulkView_41b0e0::Func_41cb90() {
    unsigned int param_1 = (uintptr_t)this;
    return param_1;
}

// 0x41cbb0
void CBulkView_41b0e0::Func_41cbb0(char param_2) {
    int param_1 = (intptr_t)this;
    this->field_36 = param_2 * '\b' | this->field_36 & 7;
    return;
}

// 0x41cc80
void CBulkView_41b0e0::Func_41cc80(unsigned int param_2) {
    int param_1 = (intptr_t)this;
    this->field_494 = param_2;
    return;
}

// 0x41cc90
void CVehicle::Func_41cc90(char param_2) {
    int param_1 = (intptr_t)this;
    if ((this->m_vehicleLowerFlagBytes[1] & 2) == 0) {
        (*(unsigned char*)&this->m_nVehicleUpperFlags) =
            (*(unsigned char*)&this->m_nVehicleUpperFlags) ^ (param_2 << 4 ^ (*(unsigned char*)&this->m_nVehicleUpperFlags)) & 0x10;
        return;
    }
    (*(unsigned char*)&this->m_nVehicleUpperFlags) = (*(unsigned char*)&this->m_nVehicleUpperFlags) & 0xef;
    return;
}

// 0x41cd40
unsigned int CBulkView_41b0e0::Func_41cd40(int param_2) {
    int param_1 = (intptr_t)this;
    return *(unsigned int*)(param_1 + param_2 * 4);
}

// 0x41ce10
long double Func_41ce10(int param_1) {
    return (long double)*(unsigned char*)(param_1 + 0x3dd);
}

// 0x41ce30
long double Func_41ce30(int param_1) {
    if ((*(unsigned char*)(param_1 + 0x428) & 1) != 0) {
        return (long double)gDraft_8a1f30;
    }
    return (long double)((float)*(unsigned char*)(param_1 + 0x3dd) + (float)gDraft_8a1f28);
}

// 0x41d8f0
unsigned char Func_41d8f0() {
    return 0x2b;
}

// 0x41dae0
int CBulkView_41b0e0::Func_41dae0(int param_2) {
    int* param_1 = (int*)this;
    if ((*(unsigned char*)(param_2 + param_1[1]) & 0x80) != 0) {
        return 0;
    }
    return param_2 * 0xa18 + *param_1;
}

// 0x421990
void Func_421990(float* param_1, float* param_2) {
    *param_1 = -*param_2;
    param_1[1] = -param_2[1];
    param_1[2] = -param_2[2];
    return;
}

// 0x4219c0
void CBulkView_41b0e0::Func_4219c0(unsigned int param_2, unsigned int param_3) {
    unsigned int* param_1 = (unsigned int*)this;
    *param_1 = param_2;
    param_1[1] = param_3;
    return;
}

// 0x421a50
void CBulkView_41b0e0::Func_421a50(unsigned short param_2, unsigned short param_3) {
    unsigned short* param_1 = (unsigned short*)this;
    *param_1 = param_2;
    param_1[1] = param_3;
    return;
}

// 0x421c10
bool CBulkView_41b0e0::Func_421c10(unsigned short param_2) {
    int param_1 = (intptr_t)this;
    return *(int*)(param_1 + 0x804 + (unsigned int)param_2 * 4) != 0;
}

// 0x421c30
int CBulkView_41b0e0::Func_421c30(unsigned int param_2) {
    int param_1 = (intptr_t)this;
    return *(int*)(param_1 + 0x804 + (param_2 & 0xffff) * 4) + (param_2 >> 0x10) * 0x1c;
}

// 0x421d50
long double Func_421d50() {
    return (long double)(gDraft_c0fd50 / (float)gDraft_8a1d38);
}

// 0x421f70
void CBulkView_41b0e0::Func_421f70(unsigned int* param_2) {
    int param_1 = (intptr_t)this;
    this->field_44 = *param_2;
    this->field_48 = param_2[1];
    this->field_4c = param_2[2];
    return;
}

// 0x421f90
void CBulkView_41b0e0::Func_421f90(char param_2) {
    int param_1 = (intptr_t)this;
    this->field_428 =
        this->field_428 ^ (param_2 << 5 ^ this->field_428) & 0x20;
    return;
}

// 0x421fc0
void CBulkView_41b0e0::Func_421fc0(unsigned int param_2) {
    int param_1 = (intptr_t)this;
    this->field_49c = param_2;
    return;
}

// 0x421fd0
void CBulkView_41b0e0::Func_421fd0(unsigned int param_2) {
    int param_1 = (intptr_t)this;
    this->field_4a0 = param_2;
    return;
}

// 0x421fe0
void CBulkView_41b0e0::Func_421fe0(unsigned int param_2, unsigned int param_3) {
    unsigned int* param_1 = (unsigned int*)this;
    *param_1 = param_2;
    param_1[1] = param_3;
    this->field_8 = 1;
    return;
}

// 0x422030
void CBulkView_41b0e0::Func_422030(unsigned short param_2) {
    int param_1 = (intptr_t)this;
    this->field_e = param_2;
    return;
}

unsigned char BulkCall_760870();            // 0x760870
unsigned int BulkCall_560ee0(unsigned int); // 0x560ee0
unsigned int BulkCall_560f00(unsigned int); // 0x560f00
void BulkCall_4314d0(unsigned int*);        // 0x4314d0

// 0x41ce70
void Func_41ce70(int param_1) {
    char cVar1;
    int iVar2;

    if ((*(unsigned char*)(param_1 + 0x428) & 1) != 0) {
        iVar2 = BulkCall_560f00((unsigned int)(0xffffffff));
        if ((*(unsigned char*)(iVar2 + 0x1e) & 4) == 0) {
            if ((*(unsigned char*)(param_1 + 0x428) & 1) == 0) {
                return;
            }
            iVar2 = BulkCall_560ee0((unsigned int)(0xffffffff));
            if (*(int**)(iVar2 + 0x480) == (int*)0x0) {
                iVar2 = 0;
            } else {
                iVar2 = **(int**)(iVar2 + 0x480);
            }
            if (((*(int*)(iVar2 + 0x2c) != 0) &&
                 (iVar2 = BulkCall_560f00((unsigned int)(0xffffffff)), (*(unsigned char*)(iVar2 + 0x1e) & 7) == 0)) &&
                (cVar1 = BulkCall_760870(), cVar1 == '\0')) {
                return;
            }
        }
        BulkCall_4314d0((unsigned int*)(param_1));
        *(unsigned char*)(param_1 + 0x42d) = *(unsigned char*)(param_1 + 0x42d) & 0x7f;
        *(unsigned short*)(param_1 + 0x3b9) = 0x100;
        cVar1 = BulkCall_760870();
        if (cVar1 != '\0') {
            *(unsigned char*)(param_1 + 0x3ba) = 0;
        }
    }
    return;
}

// Field offsets follow the original object layout.
class CMoreBulkView_41b0e0 {
public:
    unsigned short Func_421b40(short* param_2);
    unsigned short Func_421b60(short* param_2);
};

// 0x421b40
unsigned short CMoreBulkView_41b0e0::Func_421b40(short* param_2) {
    short* param_1 = (short*)this;
    return ((unsigned short)(((unsigned short)(unsigned char)((char)((unsigned short)*param_1 >> 8)) << 8) | (unsigned char)(*param_1 == *param_2)));
}

// 0x421b60
unsigned short CMoreBulkView_41b0e0::Func_421b60(short* param_2) {
    short* param_1 = (short*)this;
    return ((unsigned short)(((unsigned short)(unsigned char)((char)((unsigned short)*param_1 >> 8)) << 8) | (unsigned char)(*param_1 != *param_2)));
}

extern unsigned char gGlobalDraft_9e0554; // 0x9e0554
extern unsigned int gGlobalDraft_9e0568;  // 0x9e0568
extern unsigned int gGlobalDraft_9e056c;  // 0x9e056c
extern unsigned int gGlobalDraft_9e0570;  // 0x9e0570

// 0x41b0f0
void Func_41b0f0(unsigned int* param_1) {
    gGlobalDraft_9e0568 = *param_1;
    gGlobalDraft_9e056c = param_1[1];
    gGlobalDraft_9e0554 = 1;
    gGlobalDraft_9e0570 = param_1[2];
    return;
}

class CNextBulkCall_6add10 {
public:
    void Call(void*, int, int); // 0x6add10
};
void* NextBulkCall_560f00(int); // 0x560f00

// Field offsets follow the original object layout.
class CNextBulkView_41b0e0 {
public:
    void Func_41cd50(void* param_2, int param_3);
    void Func_41cd70(void* param_2, int param_3);
};

// 0x41cd50
void CNextBulkView_41b0e0::Func_41cd50(void* param_2, int param_3) {
    int param_1 = (intptr_t)this;
    ((CNextBulkCall_6add10*)((void*)(param_1 + 4)))->Call((void*)(param_2), (int)(3), (int)(param_3));
    return;
}

// 0x41cd70
void CNextBulkView_41b0e0::Func_41cd70(void* param_2, int param_3) {
    int param_1 = (intptr_t)this;
    ((CNextBulkCall_6add10*)((void*)(param_1 + 4)))->Call((void*)(param_2), (int)(4), (int)(param_3));
    return;
}

// 0x41da40
void Func_41da40(int param_1) {
    void* pvVar1;

    pvVar1 = NextBulkCall_560f00((int)(-1));
    switch (*(unsigned int*)((intptr_t)pvVar1 + 0x2c)) {
        case 0:
            *(unsigned char*)(param_1 + 0x3d0) = 8;
            return;
        case 1:
            *(unsigned char*)(param_1 + 0x3d0) = 10;
            return;
        case 2:
            *(unsigned char*)(param_1 + 0x3d0) = 0xf;
            return;
        case 3:
            *(unsigned char*)(param_1 + 0x3d0) = 0x14;
            return;
        case 4:
            *(unsigned char*)(param_1 + 0x3d0) = 0x19;
            return;
        case 5:
            *(unsigned char*)(param_1 + 0x3d0) = 0x1e;
            return;
        case 6:
            *(unsigned char*)(param_1 + 0x3d0) = 0x28;
    }
    return;
}

class CLayoutBulkCall_4b2b30 {
public:
    int* Call(int*, bool); // 0x4b2b30
};

// Field offsets follow the original object layout.
class CLayoutBulkView_41b0e0 {
public:
    void Func_41cda0(void* param_2, bool param_3);
};

// 0x41cda0
void CLayoutBulkView_41b0e0::Func_41cda0(void* param_2, bool param_3) {
    int param_1 = (intptr_t)this;
    ((CLayoutBulkCall_4b2b30*)((void*)(param_1 + 0x68)))->Call((int*)(param_2), (bool)(param_3));
    return;
}

class CSharedCode_403f40 {
public:
    bool CallShared_403f40(int); // 0x403f40
};
float CallShared_41cb50(float);        // 0x41cb50
float CallShared_41cb70(float);        // 0x41cb70
float CallShared_634b00(float, float); // 0x634b00

// Field offsets follow the original object layout.
class CSharedBulkView_41b0e0 {
public:
    bool Func_41b310(int arg0);
};

// 0x41b310
bool CSharedBulkView_41b0e0::Func_41b310(int arg0) {
    // The original instruction stream and referenced addresses are the same at 0x403f40.
    return ((CSharedCode_403f40*)this)->CallShared_403f40(arg0);
}

// 0x41cb10
float Func_41cb10(float arg0) {
    // The original instruction stream and referenced addresses are the same at 0x41cb70.
    return cos(arg0); // the original has its own copy of 0x41cb70 here
}

// 0x41cb30
float Func_41cb30(float arg0) {
    // The original instruction stream and referenced addresses are the same at 0x41cb50.
    return sin(arg0); // the original has its own copy of 0x41cb50 here
}

// 0x4218e0
float Func_4218e0(float arg0, float arg1) {
    // The original instruction stream and referenced addresses are the same at 0x634b00.
    return CallShared_634b00(arg0, arg1);
}

// 0x421930
float Func_421930(float arg0, float arg1) {
    // The original instruction stream and referenced addresses are the same at 0x634b00.
    return CallShared_634b00(arg0, arg1);
}

// 0x41b3e0
// true when the collision pool slot is not flagged free (0x80) and its object address is non-null
bool Func_41b3e0(int slot) {
    CColPool_41b* p = gColPool_41b9;
    char* d = (p->flags[slot] & 0x80) ? 0 : p->objects + slot * 0x2c;
    return d != 0;
}

void LoadCollisionFile_5cf4d0(const char* file, int slot); // 0x5cf4d0

// 0x41b410
// loads the collision file into the slot and marks the slot's field +0x28 loaded (a free slot writes
// through NULL, sic)
void Func_41b410(int slot, const char* file) {
    CColPool_41b* p = gColPool_41b9;
    if (p->flags[slot] & 0x80) {
        LoadCollisionFile_5cf4d0(file, slot);
        ((char*)0)[0x28] = 1;
        return;
    }
    char* d = p->objects + slot * 0x2c;
    LoadCollisionFile_5cf4d0(file, slot);
    d[0x28] = 1;
}

// 0x41c0c0
// frees col slot `slot` (name from behaviour): unloads its models if it is loaded, drops it from the quad
// tree, marks the pool slot free. sic: a free slot reads and writes through NULL (as in the original).
void FreeColSlot_41c0c0(int slot) {
    CColDef_41b* d = gColPool_9e055c->flags[slot].free ? 0 : &gColPool_9e055c->objects[slot];
    if (*(char*)&d->field_28)
        RemoveCol_41b4c0(slot);
    d = gColPool_9e055c->flags[slot].free ? 0 : &gColPool_9e055c->objects[slot];
    gColQuadTree_41b->DeleteItem(d);
    gColPool_9e055c->Delete(gColPool_9e055c->flags[slot].free ? 0 : &gColPool_9e055c->objects[slot]);
}

void operator_delete_443(void* p); // 0x8534bd

// frees every used col slot, then the col pool and the quad tree (name from the caller's unit_40ff50.cpp)
// 0x41c260
void Func_41c260_4149() {
    int off = 0;
    for (int i = 0; off < 0x2bd4; i++) {
        if (!gColPool_9e055c->flags[i].free && (char*)gColPool_9e055c->objects + off)
            FreeColSlot_41c0c0(i);
        off += 0x2c;
    }
    CColPool_41bd30* pool = gColPool_9e055c;
    if (pool) {
        pool->Flush();
        operator_delete_443(pool);
    }
    CQuadTreeNode* q = gColQuadTree_41b;
    gColPool_9e055c = 0;
    delete q;
    gColQuadTree_41b = 0;
}

// 0x41c310
// sqrt of x * 128 (the callee at 0x853e30 is taken as the CRT sqrt: the bytes match)
double Func_41c310(float x) { return sqrt(x * 128.0); }

// 0x41c330
// sqrt of x * 4096 (tail-calls the same CRT sqrt as 0x41c310)
double Func_41c330(float x) { return sqrt(x * 4096.0); }

// 0x41cdd0
// true when one of the 8 task slots at +0x10 (non-null) reports id from its vtable slot 4
char CTaskQ_41e::Func_41cdd0(int id) {
    char* self = (char*)this;
    for (int i = 0; i < 8; i++) {
        char* t = *(char**)(self + 0x10 + i * 4);
        if (t && ((int(__thiscall*)(void*))(*(void***)t)[4])(t) == id) return 1;
    }
    return 0;
}

struct CVehicleRef_41d {
    void RegisterReference(char** ref);
}; // 0x568e60
void Func_4314d0(void* veh); // 0x4314d0

// 0x41d740
// stores ref at +0x41c and registers it with the referenced object; sets +0x428 bit 0x10 from +0x42d bit 2;
// +0x3d0 is clamped to at least 6
void Func_41d740(char* v, char* ref) {
    *(char**)(v + 0x41c) = ref;
    ((CVehicleRef_41d*)ref)->RegisterReference((char**)(v + 0x41c));
    Func_4314d0(v);
    *(unsigned char*)(v + 0x3ba) = 0xf;
    if (!(*(unsigned char*)(v + 0x42d) & 2))
        *(unsigned char*)(v + 0x428) |= 0x10;
    else
        *(unsigned char*)(v + 0x428) &= 0xef;
    unsigned char b = *(unsigned char*)(v + 0x3d0);
    if (b < 7) b = 6;
    *(unsigned char*)(v + 0x3d0) = b;
}

// 0x41d7a0
// same as Func_41d740 but sets +0x3ba to 0x11
void Func_41d7a0(char* v, char* ref) {
    *(char**)(v + 0x41c) = ref;
    ((CVehicleRef_41d*)ref)->RegisterReference((char**)(v + 0x41c));
    Func_4314d0(v);
    *(unsigned char*)(v + 0x3ba) = 0x11;
    if (!(*(unsigned char*)(v + 0x42d) & 2))
        *(unsigned char*)(v + 0x428) |= 0x10;
    else
        *(unsigned char*)(v + 0x428) &= 0xef;
    unsigned char b = *(unsigned char*)(v + 0x3d0);
    if (b <= 6) b = 6;
    *(unsigned char*)(v + 0x3d0) = b;
}

// 0x41d800
// same as Func_41d7a0 with +0x3ba = 0x34, plus a float stored truncated to a byte at +0x3de
void Func_41d800(char* v, char* ref, float f) {
    *(char**)(v + 0x41c) = ref;
    ((CVehicleRef_41d*)ref)->RegisterReference((char**)(v + 0x41c));
    Func_4314d0(v);
    *(unsigned char*)(v + 0x3ba) = 0x34;
    if (!(*(unsigned char*)(v + 0x42d) & 2))
        *(unsigned char*)(v + 0x428) |= 0x10;
    else
        *(unsigned char*)(v + 0x428) &= 0xef;
    unsigned char b = *(unsigned char*)(v + 0x3d0);
    if (b <= 6) b = 6;
    *(unsigned char*)(v + 0x3d0) = b;
    *(unsigned char*)(v + 0x3de) = (unsigned char)(int)f;
}

extern float gFlt_8a1f58;  // 0x8a1f58
extern float gFlt_8a1f5c;  // 0x8a1f5c
extern double gDbl_8a1d30; // 0x8a1d30
extern double gDbl_8a1e08; // 0x8a1e08
extern double gDbl_8a1f50; // 0x8a1f50
extern double gDbl_8a1f48; // 0x8a1f48
extern double gDbl_8a1f40; // 0x8a1f40
// 0x41d940
// picks a value by the player's wanted mode (FindPlayerWanted(-1) +0x2c): 0 = RandomFloat(12, 16), 1 and 2 = 25
// and 34, 3..6 = the vehicle's (+0x384) float at +0x88 times a constant. Every float case is truncated to int
// by the _ftol2 helper (0x853e30), which the original tail-jumps to, so the result is in eax.
int Func_41d940(char* veh) {
    switch (*(int*)(FindPlayerWanted(-1) + 0x2c)) {
        case 0:
            return (int)RandomFloat(gFlt_8a1f58, gFlt_8a1f5c);
        case 1:
            return 0x19;
        case 2:
            return 0x22;
        case 3:
            return (int)((double)*(float*)(*(char**)(veh + 0x384) + 0x88) * gDbl_8a1d30 * gDbl_8a1e08);
        case 4:
            return (int)((double)*(float*)(*(char**)(veh + 0x384) + 0x88) * gDbl_8a1d30 * gDbl_8a1f50);
        case 5:
            return (int)((double)*(float*)(*(char**)(veh + 0x384) + 0x88) * gDbl_8a1d30 * gDbl_8a1f48);
        case 6:
            return (int)((double)*(float*)(*(char**)(veh + 0x384) + 0x88) * gDbl_8a1d30 * gDbl_8a1f40);
        default:
            return 0;
    }
}

// placeholder object: only +0xc (a float angle) is known from 0x41db50
struct CUnk_41db50 {
    char _0[0xc];
    float field_c;                  // +0xc
    float* Func_41db50(float* out); // 0x41db50
};
// 0x41db50
// out = { -sin(field_c), cos(field_c), 0 }; returns out
float* CUnk_41db50::Func_41db50(float* out) {
    out[0] = -sinf(field_c);
    out[1] = cosf(field_c);
    out[2] = 0.0f;
    return out;
}
// 0x4218a0
float Func_4218a0(float x) { return acosf(x); }
// 0x4218c0
float Func_4218c0(float x) { return atanf(x); }

// 0x421910
float Func_421910(float a) { return sin(a); }

// the float at +0x14 of the object (a 2-vector pair at its first floats, a threshold at +0x28); class unknown
struct CUnk_421ca0 {
    float Func_421ca0();
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    float* field_14; // +0x14
};
// 0x421ca0
float CUnk_421ca0::Func_421ca0() {
    float* p = this->field_14;
    if (p) {
        float t = sqrt(p[0] * p[0] + p[1] * p[1]);
        if (p[10] < 0.0f) t *= -1.0; // sic: double constant (0x8a1df8), kept as a multiply
        return atan2(p[2], t);
    }
    return 0.0f;
}
