#include "Placeable.h"
#include "Vector.h"
#include <math.h>
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Pool.h"
#include "StreamingInfo_407.h"
#include "ColModel_41a.h"

// Unit 0x41b0e0-0x422040 (split from unit_40418d.cpp; start: low, objmap's 0x41b0f0 moved down to
// FindColSlot): collision store (slots, required cols, quad tree) and the global col models; the tail
// (0x41cac0-0x422040) is probably more objects.
bool ColAccelIsCached_404(); // 0x5cd100

// Collision file slots (0x2c bytes): bounds, model range, flags (from 0x41bed0).
struct CColDef_41b {
    float left, bottom, right, top; // +0x0
    char  pad_10[0x12];
    short minId, maxId;             // +0x22: 0x7fff / -0x8000 until models are added
    short field_26;                 // +0x26
    short field_28;                 // +0x28
    char  procedural;               // +0x2a: procobj / proc_int*
    char  interior;                 // +0x2b: interior files (int_*, gen_int*, savehous, ...)
};
struct CColPool_41bd30 : ObjectPool<CColDef_41b> {
    CColPool_41bd30(int n, const char* name); // 0x41bd30
    bool ownsArrays; // +0x10
};
// col slot by name: always -1 in this build (every .col in an image gets a new slot)
// 0x41b0e0
int FindColSlot_41b0e0(const char*) { return -1; }

extern CColPool_41bd30* gColPool_9e055c; // 0x9e055c
void RequestModel_408b00(int id, int flags);  // 0x408b00
void LoadAllRequestedModels_40fc00(bool onlyPriority); // 0x40fc00
void RemoveModel_408cd0(int id);              // 0x408cd0
bool LoadColFirstTime_5cf6a0(const char* buf, int size, unsigned char slot); // 0x5cf6a0
bool LoadColFromBuffer_5483f0(const char* buf, int size, unsigned char slot); // 0x5483f0
char* FindPlayerPed_41b(int player);                         // 0x560ee0
struct CQuadTreeSearch_41b {
    void ForAllMatching(float* pos, void (*cb)(float*, void*)); // 0x5685e0
};
extern CQuadTreeSearch_41b* gColQuadTree_41b2; // 0x9e0558
extern int gColRequestArea_9e0550;                           // 0x9e0550
// a collision slot (rect +0, required +0x29, interior +0x2b) is required if pos is inside it
// 0x41b120
void SetIfCollisionIsRequired_41b120(float* pos, void* item) {
    float* d = (float*)item;
    if ((gColRequestArea_9e0550 || !((char*)d)[0x2b]) && d[0] <= pos[0] && pos[0] <= d[2] && d[3] <= pos[1]
        && pos[1] <= d[1])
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
extern int gCurrArea_41b;                                    // 0xbffbe4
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


extern char* gModelInfos_41b[20000]; // 0xb12818
// unloads a col slot: the col data of the owned col models that came from it
// 0x41b4c0
void RemoveCol_41b4c0(int slot) {
    CColDef_41b* d = gColPool_9e055c->flags[slot].free ? 0 : &gColPool_9e055c->objects[slot];
    *(char*)&d->field_28 = 0;
    for (int i = d->minId; i <= d->maxId; i++) {
        char* mi = gModelInfos_41b[i];
        if (!mi)
            continue;
        CColModel_41a* col = *(CColModel_41a**)(mi + 0x14);
        if (col && (mi[0x12] & 0x80) && (unsigned char)col->slot == (unsigned)slot)
            col->RemoveCollisionVolumes();
    }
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
extern CColPool_41b* gColPool_41b9;    // 0x9e055c
void RequestModel_41b(int id, int flags); // 0x408b00

// requests every collision slot (1..0xfe) marked required that contains pos (110 m margin)
// 0x41b9c0
void RequestCollision_41b9c0(float* pos, int area) {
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

extern CStreamingInfo_407 gStreamingInfo_41bb[26316]; // 0x95c8a0
// removes every col file that is not kept (streaming flags 2 / 4)
// 0x41bbb0
void RemoveUnusedCollision_41bbb0() {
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

void StoreColBounds_41b(CColDef_41b d);  // 0x5cd400
void LoadColBounds_41b(CColDef_41b* d);  // 0x5cd490
struct CQuadTreeNode_41b {
    void AddItem(void* item, const void* rect); // 0x5688b0
};
extern CQuadTreeNode_41b* gColQuadTree_41b; // 0x9e0558
// col slots 1..254: bounds grown by 120 and cached (or taken from the cache), then put in the quad tree
// 0x41bc70
void SetupColBounds_41bc70() {
    CColPool_41bd30* p = gColPool_9e055c;
    for (int i = 1; i < 0xff; i++) {
        if (p->flags[i].free)
            continue;
        CColDef_41b* d = &p->objects[i];
        if (!d)
            continue;
        if (ColAccelIsCached_404())
            LoadColBounds_41b(d);
        else {
            d->left -= 120.0f;
            d->right += 120.0f;
            d->top -= 120.0f;
            d->bottom += 120.0f;
            StoreColBounds_41b(*d);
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
// 0x41bdd0 target: ?New@?$ObjectPool@UCColDef_41b@@@@QAEPAUCColDef_41b@@XZ

extern CColPool_41bd30* gColPool_9e055c; // 0x9e055c
// new collision slot named name (empty bounds; flags from the name); returns its index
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
void* QuadTreeNodeAlloc_568860(size_t size); // 0x568860
extern char g_9e0554_41c;                // 0x9e0554
extern CQuadTreeNode_41c* gColQuadTree_9e0558; // 0x9e0558
bool ColAccelIsCached_5cd100(); // 0x5cd100
void ColAccelLoad_5cd300();     // 0x5cd300
// collision: from the cache when there is one, else every col file
// 0x41c160
void Func_41c160() {
    if (ColAccelIsCached_5cd100())
        ColAccelLoad_5cd300();
    else
        LoadAllCollision_41bc10();
}

// collision store: the slot pool, the "generic" slot, and a 3-level quad tree over the map
// 0x41c180
void Func_41c180() {
    CRect r;
    r.left = -3000.0f;
    g_9e0554_41c = 0;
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

// empty in the shipped game
// 0x41cac0
void Func_41cac0() {}

// Empty: a debug printf compiled out (callers pass format strings and arguments).
// 0x421900
void Func_421900(const char* fmt, ...) {}

// 0x421d10
void CPlaceable::SetPosn(float x, float y, float z) {
    float* p = m_matrix ? &m_matrix->pos.x : &m_placement.x;
    p[0] = x;
    p[1] = y;
    p[2] = z;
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
extern float g_914160; // 0x914160
// 0x899040 target: ??__Eg_9e0564@@YAXXZ
float g_9e0564 = g_914160 * 10.0; // 0x9e0564
extern float g_914170; // 0x914170
// 0x899060 target: ??__Eg_9e0578@@YAXXZ
float g_9e0578 = g_914170 * 10.0; // 0x9e0578
extern float g_914188; // 0x914188
// 0x899230 target: ??__Eg_9e0ba8@@YAXXZ
float g_9e0ba8 = g_914188 * 10.0; // 0x9e0ba8

// global collision models (static initializers)
// 0x8990f0 target: ??__EgColModel_9e09a0@@YAXXZ
// 0x89d1c0 target: ??__FgColModel_9e09a0@@YAXXZ
CColModel_41a gColModel_9e09a0; // 0x9e09a0
// 0x8990a0 target: ??__EgColModel_9e05b0@@YAXXZ
// 0x89d190 target: ??__FgColModel_9e05b0@@YAXXZ
CColModel_41a gColModel_9e05b0[20]; // 0x9e05b0
