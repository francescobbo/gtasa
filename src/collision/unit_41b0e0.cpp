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

extern ObjectPool<CColDef_41b>* gColPool_41b5; // 0x9e055c
// one more reference to the col slot (a free slot reads through NULL, sic)
// 0x41b530
void AddColRef_41b530(int slot) {
    CColDef_41b* d = gColPool_41b5->flags[slot].free ? 0 : &gColPool_41b5->objects[slot];
    d->field_26++;
}

// one reference less on the col slot (a free slot writes through NULL, sic)
// 0x41b560
void RemoveColRef_41b560(int slot) {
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
extern CColPool_41b* gColPool_41b9;    // 0x9e055c
void RequestModel_41b(int id, int flags); // 0x408b00

extern char gIplLoadingDisabled_41b5;              // 0x95c796
extern int  gCurrArea_41b5;                        // 0xbffbe4
extern char g_9e0554_41b5;                         // 0x9e0554: extra position pending
extern float gColExtraPos_9e0568[3];               // 0x9e0568
extern char gMissionEntities_41b5[0x4b][8];        // 0xb081a8: type (1 vehicle, 2 ped), handle
struct CPool_41b5 { char* objects; signed char* flags; };
extern CPool_41b5* gVehiclePool_41b5;              // 0xc018ac (0xa18)
extern CPool_41b5* gPedPool_41b5;                  // 0xc018a8 (0x7c4)
char* FindPlayerVehicle_41b5(int player, bool remote); // 0x560da0
void RequestModel_41b5(int id, int flags);          // 0x408b00 (alias)
void RemoveModel_41b5(int id);                      // 0x408cd0 (alias)
struct CStreamingInfo_41b5 { char d[0x10]; unsigned char loadState; char pad[3]; };
extern CStreamingInfo_41b5 gStreamingInfo_41b5[];   // 0x95c8a0
static CVector* PosOf_41b5(char* e) {
    return *(char**)(e + 0x14) ? (CVector*)(*(char**)(e + 0x14) + 0x30) : (CVector*)(e + 4);
}
// collision slots around pos (20 s ahead of the player's vehicle unless noLookAhead), the pending extra
// position and the live mission entities are required; required ones are requested, the rest removed
// unless referenced or procedural
// 0x41b5f0
void LoadCollisionAt_41b5f0(CVector pos, char noLookAhead) {
    if (gIplLoadingDisabled_41b5)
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
    if (g_9e0554_41b5)
        SetCollisionRequired_41b250(gColExtraPos_9e0568, gCurrArea_41b5);
    for (int k = 0; k < 0x4b; k++) {
        char* m = gMissionEntities_41b5[k];
        int h = *(int*)(m + 4);
        char* e;
        if (m[0] == 1) {
            if (gVehiclePool_41b5->flags[h >> 8] != (char)h)
                continue;
            e = gVehiclePool_41b5->objects + (h >> 8) * 0xa18;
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
        g_9e0554_41b5 = 0;
}

struct CCamera_41b8 { int Func_517530(); };       // 0x517530
extern CCamera_41b8 gCamera_41b8;                // 0xbfc448
struct CMenuMgr_41b8 { void ShowMessage(const char* key, int a, int b); }; // 0x58cfd0
extern CMenuMgr_41b8 gMenu_41b8;                 // 0xc33938
void SuspendCounter_41b8();                      // 0x57a7e0
void ResumeCounter_41b8();                       // 0x57a810
void LoadAllRequestedModels_41b8(bool onlyPriority); // 0x40fc00 (alias)
// required collision slots around pos (110 m inside their bounds) that are not loaded are loaded now
// 0x41b840
void LoadCollisionNow_41b840(CVector* pos) {
    if (gIplLoadingDisabled_41b5)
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
            if (!gCamera_41b8.Func_517530())
                gMenu_41b8.ShowMessage("LOADCOL", 0, 0);
            SuspendCounter_41b8();
            LoadAllRequestedModels_41b8(true);
            ResumeCounter_41b8();
        }
        b[0x29] = 0;
    }
}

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

// triangle plane (10 bytes), CColData_414 +0x1c
struct CColTrianglePlane_41c {
    void Set(const char* verts, const char* tri); // 0x41c350
    short normal[3]; // +0x0, 1/4096
    short dist;      // +0x6, 1/128
    unsigned char axis, pad; // +0x8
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

// empty in the shipped game
// 0x41cac0
void Func_41cac0() {}

// 0x41cad0
void Func_41cad0() {}

// out-of-line copies of inline accessors used by unoptimised code; classes unknown
struct CUnk_41cba0 { char* Func_41cba0(); int Func_41cc30(); };
// 0x41cba0
char* CUnk_41cba0::Func_41cba0() { return (char*)this + 0x10; }

extern float gTimeStep_41cc; // 0xc0fd50
// 0x41cc20
float GetTimeStep_41cc20() { return gTimeStep_41cc; }

// 0x41cc30
int CUnk_41cba0::Func_41cc30() { return *(int*)((char*)this + 0x14); }

// a random float in [lo, hi) from rand() / 32767 (the ecx argument is unused); class unknown
// 0x41cc40
float GetRandomNumberInRange_41cc40(float lo, float hi) {
    float r = rand() / 32767.0;
    return (hi - lo) * r + lo;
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

// Empty: a debug printf compiled out (callers pass format strings and arguments).
// 0x421900
void Func_421900(const char* fmt, ...) {}

// two shorts compared (a node address: area, node?); class unknown
struct CShortPair_421 { short a, b; int IsEqual(const CShortPair_421* o); int IsLess(const CShortPair_421* o); CVector* ToVector(CVector* out); };
// 0x421a90
int CShortPair_421::IsEqual(const CShortPair_421* o) {
    if (a == o->a && b == o->b)
        return 1;
    return 0;
}

// lexicographic less-than on the two unsigned shorts
// 0x421af0
int CShortPair_421::IsLess(const CShortPair_421* o) {
    if ((unsigned short)a >= (unsigned short)o->a && ((unsigned short)a != (unsigned short)o->a || (unsigned short)b >= (unsigned short)o->b))
        return 0;
    return 1;
}

// the pair as a position (1/8 units), z 0
// 0x421bd0
CVector* CShortPair_421::ToVector(CVector* out) {
    out->x = a * 0.125;
    out->y = b * 0.125;
    out->z = 0.0f;
    return out;
}

// 0x421d10
void CPlaceable::SetPosn(float x, float y, float z) {
    float* p = m_matrix ? &m_matrix->pos.x : &m_placement.x;
    p[0] = x;
    p[1] = y;
    p[2] = z;
}

struct CCamera_421 { bool IsSphereVisible(const CVector* c, float r, const void* m); bool IsSphereVisibleEither(const CVector* c, float r); }; // 0x421df0, 0x421f00 (the camera at 0xbfc448)
void RwV3dTransformPoints_421(CVector* out, const CVector* in, int n, const void* m); // 0x8225a0 (RenderWare)
extern float gClipNear_ccef28, gClipFar_ccef2c; // 0xccef28, 0xccef2c: y range of the view
// the sphere (centre in world, transformed by the rw matrix into view space) is inside the view
// frustum: y range, then the four side planes (normals at +0xb24.. of the camera)
// 0x421df0
bool CCamera_421::IsSphereVisible(const CVector* c, float r, const void* m) {
    CVector p = *c;
    RwV3dTransformPoints_421(&p, &p, 1, m);
    if (!(gClipFar_ccef2c <= p.y + r) || !(gClipNear_ccef28 >= p.y - r))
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
