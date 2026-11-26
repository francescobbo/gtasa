#include "Placeable.h"
#include "Vector.h"
#include <math.h>
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Pool.h"

// Unit 0x4045f0-0x4063e0 (split from unit_40418d.cpp; start: low objmap boundary, behaviour agrees): IPL store
// (slots, lod arrays, required IPLs, loading).
// IPL file slots (0x34 bytes, from 0x405b90): bounds, name +0x10, building / dummy id ranges, flags.
#pragma pack(push, 1)
struct CIplDef_405 {
    float left, bottom, right, top; // +0x0
    char  name[0x12];               // +0x10
    short minBuilding, maxBuilding; // +0x22
    short minDummy, maxDummy;       // +0x26
    short field_2a;                 // +0x2a: -1
    char  field_2c;                 // +0x2c
    short field_2d;                 // +0x2d
    char  field_2f;                 // +0x2f: 1
    char  field_30;                 // +0x30
    char  field_31;                 // +0x31
    short pad_32;
};
#pragma pack(pop)
struct CIplPool_405a00 : ObjectPool<CIplDef_405> {
    CIplPool_405a00(int n, const char* name); // 0x405a00
    bool ownsArrays; // +0x10
};
extern CIplPool_405a00* gIplPool_95bbbc_404; // 0x95bbbc

extern void** gLodArrays_95bb18[]; // 0x95bb18
extern int gNumLodArrays_95bb10;   // 0x95bb10

extern CVector gIplExtraPosV_95bbc8;    // 0x95bbc8
extern bool gIplExtraPosPendingB_95bb14; // 0x95bb14
class CUnk_4045f0_t442540 { // placeholder: layout of CUnk_440b90_3 (copy of 0x442540)
public:
    CUnk_4045f0_t442540* Func_405b30(char a0);
    int field_0; // +0x0
    int field_4; // +0x4
    int field_8; // +0x8
    int field_c; // +0xc
    char field_10; // +0x10
};

// an extra position whose IPLs are kept required (0x405270)
// 0x4045f0
void SetIplExtraPos_4045f0(const CVector* pos) {
    gIplExtraPosV_95bbc8 = *pos;
    gIplExtraPosPendingB_95bb14 = true;
}
// 0x404620
void ClearIplExtraPos_404620() { gIplExtraPosPendingB_95bb14 = false; }

// IPL def (0x34): rect +0, interior +0x2c, loaded +0x2d, required +0x2e, ignore +0x2f, ignore when
// deleted +0x30
extern int gIplRequestArea_95bb08; // 0x95bb08
// 0x404630
void SetIfIplIsRequired_404630(float* pos, void* item) {
    CRect* d = (CRect*)item;
    if (!((char*)d)[0x2c]) {
        if (d->left <= pos[0] && pos[0] <= d->right && d->top <= pos[1] && pos[1] <= d->bottom)
            ((char*)d)[0x2e] = 1;
    } else if (gIplRequestArea_95bb08 && d->IsPointInside(pos, -140.0f))
        ((char*)d)[0x2e] = 1;
}
// interiors only, shrunk by 140
// 0x4046b0
void SetIfInteriorIplIsRequired_4046b0(float* pos, void* item) {
    CRect* d = (CRect*)item;
    if (((char*)d)[0x2c] && d->IsPointInside(pos, -140.0f))
        ((char*)d)[0x2e] = 1;
}
// 160 m margin, interiors only in an interior area
// 0x4046e0
void SetIfIplIsRequiredReducedBB_4046e0(float* pos, void* item) {
    CRect* d = (CRect*)item;
    if (d->left - -160.0f <= pos[0] && pos[0] <= d->right - 160.0f && d->top - -160.0f <= pos[1]
        && pos[1] <= d->bottom - 160.0f) {
        if (gIplRequestArea_95bb08 == 0) {
            if (((char*)d)[0x2c])
                return;
        } else if (!((char*)d)[0x2c])
            return;
        ((char*)d)[0x2e] = 1;
    }
}
struct CQuadTreeSearch_404 {
    void ForAllMatching(float* pos, void (*cb)(float*, void*)); // 0x5685e0
};
extern CQuadTreeSearch_404* gIplQT_404; // 0x95bbb8
char* FindPlayerPed_404(int player);              // 0x560ee0
extern int gCurrArea_404;                         // 0xbffbe4
// marks the IPLs around pos as required (area -1: the player's)
// 0x404760
void SetIplsRequired_404760(float* pos, int area) {
    if (area == -1) {
        char* p = FindPlayerPed_404(-1);
        area = gCurrArea_404;
        if (p)
            area = (unsigned char)p[0x2f];
    }
    gIplRequestArea_95bb08 = area;
    float v[2] = {pos[0], pos[1]};
    if (area && 900.0f <= pos[2])
        gIplQT_404->ForAllMatching(v, SetIfInteriorIplIsRequired_4046b0);
    else if (area != gCurrArea_404)
        gIplQT_404->ForAllMatching(v, SetIfIplIsRequiredReducedBB_4046e0);
    else
        gIplQT_404->ForAllMatching(v, SetIfIplIsRequired_404630);
}

// Keep this array allocation bound to its own CRT entry while preserving the size check.
struct CLodArrayEntry_852ef2 {
    void* entity;
    static void* operator new[](size_t size); // 0x852ef2
};

// a new array of n entity pointers; returns its index

// 0x404810
int NewLodArray_404810(int n) {
    gLodArrays_95bb18[gNumLodArrays_95bb10++] = reinterpret_cast<void**>(new CLodArrayEntry_852ef2[n]);
    return gNumLodArrays_95bb10 - 1;
}

// 0x404850
void** GetLodArray_404850(int i) { return gLodArrays_95bb18[i]; }

struct CVehiclePool_404 {
    char* AtHandle(int h);
    char* objects;
    signed char* flags;
};
// 0x4049b0
char* CVehiclePool_404::AtHandle(int h) {
    if (flags[h >> 8] == (char)h)
        return objects + (h >> 8) * 0xa18;
    return 0;
}

struct CPedPool_404 {
    char* AtHandle(int h);
    char* objects;
    signed char* flags;
};
// 0x4049e0
char* CPedPool_404::AtHandle(int h) {
    if (flags[h >> 8] == (char)h)
        return objects + (h >> 8) * 0x7c4;
    return 0;
}

// 0x404b30
CVector* CPlaceable::GetPosition() { return m_matrix ? &m_matrix->pos : (CVector*)&m_placement; }

// IPL slot by name (-1 if none)
// 0x404ba0
int FindIplSlot_404ba0(const char* name) {
    CIplPool_405a00* p = gIplPool_95bbbc_404;
    for (int i = 0; i < p->size; i++)
        if (!p->flags[i].free && &p->objects[i] && !_stricmp(name, p->objects[i].name))
            return i;
    return -1;
}

bool ColAccelIsCached_404(); // 0x5cd100
void RequestModel_408b00(int id, int flags); // 0x408b00
void LoadAllRequestedModels_40fc00(bool onlyPriority); // 0x40fc00
struct CIplDefCopy_404 { int d[13]; };
CIplDefCopy_404* GetCachedIplDef_5cd520(CIplDefCopy_404* out, int slot); // 0x5cd520
struct CQuadTreeNode_404 {
    void AddItem(void* item, const void* rect); // 0x5688b0
};
extern CQuadTreeNode_404* gIplQuadTree_404;  // 0x95bbb8
extern void** gIplEntityEnd_95bb0c;          // 0x95bb0c: where the streamed IPLs append entities
struct CEntityPoolBase_404 { char* objects; };
extern CEntityPoolBase_404* gBuildingPool_404; // 0xc018b0
extern CEntityPoolBase_404* gDummyPool_404;    // 0xc018b8
struct CEntityPoolFull_404 {
    char* objects;
    unsigned char* flags;
    int size;
    int firstFree;
};
extern CEntityPoolFull_404* gBuildingPoolF_404; // 0xc018b0
extern CEntityPoolFull_404* gObjectPoolF_404;   // 0xc018b4
extern CEntityPoolFull_404* gDummyPoolF_404;    // 0xc018b8
struct CEntityDel_404 { virtual void* DeletingDtor(unsigned flags); };
void WorldRemove_404(void* e);                  // 0x57c480
void WorldAdd_404(void* e);                     // 0x57c410
void RemoveCarGeneratorsForIpl_404(unsigned char ipl); // 0x6f4570
// deletes the IPL slot's buildings, objects (their dummies go back into the world) and dummies
// 0x404c00
void RemoveIpl_404c00(int slot) {
    CEntityPoolFull_404* bp = gBuildingPoolF_404;
    CEntityPoolFull_404* op = gObjectPoolF_404;
    CEntityPoolFull_404* dp = gDummyPoolF_404;
    CIplDef_405* d = gIplPool_95bbbc_404->flags[slot].free ? 0 : &gIplPool_95bbbc_404->objects[slot];
    *((char*)d + 0x2d) = 0;
    for (int i = d->minBuilding; i <= d->maxBuilding; i++) {
        char* e = (bp->flags[i] & 0x80) ? 0 : bp->objects + i * 0x38;
        if (e && (unsigned char)e[0x2e] == (unsigned)slot) {
            WorldRemove_404(e);
            ((CEntityDel_404*)e)->DeletingDtor(1);
        }
    }
    for (int i = 0; i < op->size; i++) {
        char* e = (op->flags[i] & 0x80) ? 0 : op->objects + i * 0x19c;
        if (e && (unsigned char)e[0x2e] == (unsigned)slot) {
            if (*(void**)(e + 0x170))
                WorldAdd_404(*(void**)(e + 0x170));
            WorldRemove_404(e);
            ((CEntityDel_404*)e)->DeletingDtor(1);
        }
    }
    for (int i = d->minDummy; i <= d->maxDummy; i++) {
        char* e = (dp->flags[i] & 0x80) ? 0 : dp->objects + i * 0x38;
        if (e && (unsigned char)e[0x2e] == (unsigned)slot) {
            WorldRemove_404(e);
            ((CEntityDel_404*)e)->DeletingDtor(1);
        }
    }
    RemoveCarGeneratorsForIpl_404((unsigned char)slot);
}


// widens the IPL slot's building / dummy pool index range by the entity
// 0x404da0
void AddEntityToIplRange_404da0(int slot, char* e) {
    CIplDef_405* d = gIplPool_95bbbc_404->flags[slot].free ? 0 : &gIplPool_95bbbc_404->objects[slot];
    unsigned char type = e[0x36] & 7;
    if (type == 1) {
        int i = (int)(e - gBuildingPool_404->objects) / 0x38;
        if (i < d->minBuilding)
            d->minBuilding = (short)i;
        if (i > d->maxBuilding)
            d->maxBuilding = (short)i;
    } else if (type == 5) {
        int i = (int)(e - gDummyPool_404->objects) / 0x38;
        if (i < d->minDummy)
            d->minDummy = (short)i;
        if (i > d->maxDummy)
            d->maxDummy = (short)i;
    }
}

// the binary <name>_streamN IPLs of a text IPL: given its lod array and interior flag, then loaded
// now (or their bounds taken from the cache and put in the quad tree); returns how many entities
// were appended after end
// 0x404f00
int SetupRelatedIpls_404f00(const char* file, int lodArray, void** end) {
    bool interior = false;
    const char* base = strrchr(file, '\\');
    if (!base)
        return 0;
    const char* dot = strchr(base, '.');
    if (!dot)
        return 0;
    char name[32];
    int n = 0;
    while (++base != dot)
        name[n++] = *base;
    name[n] = 0;
    static const char* const interiors[] = {"gen_int1", "gen_int2", "gen_int3", "gen_int4", "gen_int5",
                                            "gen_intb", "savehous", "stadint", "int_la", "int_sf",
                                            "int_veg", "int_cont", "levelmap"};
    for (int i = 0; i < 13; i++)
        if (!_stricmp(name, interiors[i])) {
            interior = true;
            break;
        }
    strcpy(name + n, "_stream");
    gIplEntityEnd_95bb0c = end;
    CIplPool_405a00* p = gIplPool_95bbbc_404;
    if (!ColAccelIsCached_404()) {
        for (int i = 0; i < p->size; i++) {
            if (gIplPool_95bbbc_404->flags[i].free || !&gIplPool_95bbbc_404->objects[i])
                continue;
            CIplDef_405* d = &gIplPool_95bbbc_404->objects[i];
            if (!_strnicmp(name, d->name, strlen(name))) {
                d->field_2a = (short)lodArray;
                d->field_2c = interior;
                d->field_2f = 0;
                RequestModel_408b00(i + 0x62a7, 8);
            }
            p = gIplPool_95bbbc_404;
        }
        LoadAllRequestedModels_40fc00(false);
    } else {
        for (int i = 0; i < p->size; i++) {
            if (p->flags[i].free || !&p->objects[i])
                continue;
            CIplDef_405* d = &p->objects[i];
            if (!_strnicmp(name, d->name, strlen(name))) {
                CIplDefCopy_404 c;
                *(CIplDefCopy_404*)d = *GetCachedIplDef_5cd520(&c, i);
                d->field_2a = (short)lodArray;
                d->field_2c = interior;
                *((char*)d + 0x2d) = 0;
                gIplQuadTree_404->AddItem(d, d);
            }
            p = gIplPool_95bbbc_404;
        }
    }
    int added = (int)(gIplEntityEnd_95bb0c - end);
    gIplEntityEnd_95bb0c = 0;
    return added;
}

void RemoveModel_408cd0(int id); // 0x408cd0
// unloads the streamed IPLs that use this lod array (they are loaded again when needed)
// 0x405210
void RemoveRelatedIpls_405210(int lodArray) {
    for (int i = 0; i < gIplPool_95bbbc_404->size; i++)
        if (!gIplPool_95bbbc_404->flags[i].free && &gIplPool_95bbbc_404->objects[i] &&
            gIplPool_95bbbc_404->objects[i].field_2a == lodArray)
            RemoveModel_408cd0(i + 0x62a7);
}

void RemoveModel_4058(int id); // 0x408cd0
char* FindPlayerVehicle_405(int player, bool remote); // 0x560da0
void  RemoveModel_405(int id);                        // 0x408cd0
void  RequestModel_405(int id, int flags);            // 0x408b00
extern char gIplLoadingDisabled_95c796;               // 0x95c796
extern char gIplExtraPosPending_95bb14;               // 0x95bb14
extern float gIplExtraPos_95bbc8[3];                  // 0x95bbc8
extern char gMissionEntities_b081a8[0x4b][8];         // 0xb081a8: type (1 vehicle, 2 ped), handle
struct CPool_405 {
    char* objects;
    signed char* flags;
};
extern CPool_405* gVehiclePool_405;                   // 0xc018ac
extern CPool_405* gPedPool_405;                       // 0xc018a8
// IPLs: those around pos (ahead of the player's vehicle), the pending extra position and every mission
// entity are required; required ones are requested, unrequired loaded ones removed
// 0x405270
void LoadIpls_405270(float x, float y, float z, char noLookAhead) {
    if (gIplLoadingDisabled_95c796)
        return;
    if (FindPlayerPed_404(-1) && !noLookAhead) {
        char* v = FindPlayerVehicle_405(-1, false);
        if (v) {
            float d = (float)(*(float*)(v + 0x44) * 80.0);
            if (40.0 < d)
                d = 40.0f;
            x = d + x;
            d = (float)(*(float*)(v + 0x48) * 80.0);
            if (40.0 < d)
                d = 40.0f;
            y = d + y;
        }
    }
    float pos[3] = {x, y, z};
    SetIplsRequired_404760(pos, -1);
    if (gIplExtraPosPending_95bb14)
        SetIplsRequired_404760(gIplExtraPos_95bbc8, gCurrArea_404);
    for (int k = 0; k < 0x4b; k++) {
        char* m = gMissionEntities_b081a8[k];
        int h = *(int*)(m + 4);
        char* e = 0;
        if (m[0] == 1) {
            if (gVehiclePool_405->flags[h >> 8] != (char)h)
                continue;
            e = gVehiclePool_405->objects + (h >> 8) * 0xa18;
            if (!e || *(int*)(e + 0xfc))
                continue;
            unsigned char st = (unsigned char)e[0x36] >> 3;
            if (st != 3 && st != 2 && st != 4)
                continue;
        } else if (m[0] == 2) {
            if (gPedPool_405->flags[h >> 8] != (char)h)
                continue;
            e = gPedPool_405->objects + (h >> 8) * 0x7c4;
            if (!e || *(int*)(e + 0xfc) || *(int*)(e + 0x530) == 0x36 || *(int*)(e + 0x530) == 0x37)
                continue;
        } else
            continue;
        if (*(unsigned*)(e + 0x40) & 0x6000)
            continue;
        gIplRequestArea_95bb08 = (unsigned char)e[0x2f];
        float* p = *(char**)(e + 0x14) ? (float*)(*(char**)(e + 0x14) + 0x30) : (float*)(e + 4);
        float v[2] = {p[0], p[1]};
        gIplQT_404->ForAllMatching(v, SetIfIplIsRequiredReducedBB_4046e0);
    }
    for (int i = 1; i < 0x100; i++) {
        CIplDef_405* d = gIplPool_95bbbc_404->flags[i].free ? 0 : &gIplPool_95bbbc_404->objects[i];
        char* b = (char*)d;
        if (!d || b[0x2f])
            continue;
        if (!b[0x2e]) {
            if (b[0x2d]) {
                RemoveModel_405(i + 0x62a7);
                if (b[0x30])
                    b[0x2f] = 1;
            }
        } else {
            if (!b[0x2d])
                RequestModel_405(i + 0x62a7, 0x18);
            b[0x2e] = 0;
        }
    }
    if (!noLookAhead)
        gIplExtraPosPending_95bb14 = 0;
}

struct CCamera_4054 { int Func_517530(); };       // 0x517530
extern CCamera_4054 gCamera_4054;                // 0xbfc448
struct CMenuMgr_4054 { void ShowMessage(const char* key, int a, int b); }; // 0x58cfd0
extern CMenuMgr_4054 gMenu_4054;                 // 0xc33938
void SuspendCounter_4054();                      // 0x57a7e0
void ResumeCounter_4054();                       // 0x57a810
extern float gIplLoadMargin_8a1be0;              // 0x8a1be0
struct CStreamingInfo_4054 { char d[0x10]; unsigned char loadState; char pad[3]; };
extern CStreamingInfo_4054 gStreamingInfo_4054[]; // 0x95c8a0
// IPLs around pos (in the player's area) that are required and not loaded are loaded right away
// 0x4054f0
void LoadIplsNow_4054f0(float* pos) {
    if (gIplLoadingDisabled_95c796)
        return;
    if (FindPlayerPed_404(-1) && (unsigned char)FindPlayerPed_404(-1)[0x2f] != gCurrArea_404)
        return;
    SetIplsRequired_404760(pos, -1);
    for (int i = 1; i < 0x100; i++) {
        CIplDef_405* d = gIplPool_95bbbc_404->flags[i].free ? 0 : &gIplPool_95bbbc_404->objects[i];
        char* b = (char*)d;
        if (!d || b[0x2f] || !b[0x2e])
            continue;
        float v[2] = {pos[0], pos[1]};
        if (((CRect*)d)->IsPointInside(v, gIplLoadMargin_8a1be0) && gStreamingInfo_4054[i + 0x62a7].loadState != 1) {
            RequestModel_405(i + 0x62a7, 0x18);
            if (!gCamera_4054.Func_517530())
                gMenu_4054.ShowMessage("LOADCOL", 0, 0);
            SuspendCounter_4054();
            LoadAllRequestedModels_40fc00(true);
            ResumeCounter_4054();
        }
        b[0x2e] = 0;
    }
}

// 0x4056f0
bool HasIplLoaded_4056f0(float* pos, int area) {
    SetIplsRequired_404760(pos, area);
    for (int i = 1; i < 0x100; ++i) {
        CIplPool_405a00* pool = gIplPool_95bbbc_404;
        if (pool->flags[i].free)
            continue;
        CIplDef_405* d = &pool->objects[i];
        if (!d || !((char*)d)[0x2e])
            continue;
        if (d->left + 190.0 <= pos[0] && pos[0] <= d->right - 190.0 &&
            d->top + 190.0 <= pos[1] && pos[1] <= d->bottom - 190.0 &&
            !((char*)d)[0x2d] && !d->field_2f) {
            for (; i < 0x100; ++i) {
                pool = gIplPool_95bbbc_404;
                if (!pool->flags[i].free && &pool->objects[i])
                    ((char*)&pool->objects[i])[0x2e] = 0;
            }
            return false;
        }
        ((char*)d)[0x2e] = 0;
    }
    return true;
}

// IPL slots 1..255 without bounds yet: loaded once (and removed again) to compute them, or their
// bounds taken from the cache; then put in the quad tree
// 0x405870
void LoadMissingIplBounds_405870() {
    for (int i = 1; i < 0x100; i++) {
        if (gIplPool_95bbbc_404->flags[i].free)
            continue;
        CIplDef_405* d = &gIplPool_95bbbc_404->objects[i];
        if (!d || !(d->right < d->left || d->bottom < d->top))
            continue;
        if (!ColAccelIsCached_404()) {
            RequestModel_408b00(i + 0x62a7, 0x18);
            LoadAllRequestedModels_40fc00(true);
            RemoveModel_4058(i + 0x62a7);
        } else {
            CIplDefCopy_404 c;
            CIplDefCopy_404 t = *GetCachedIplDef_5cd520(&c, i);
            *(CIplDefCopy_404*)d = t;
            *((char*)d + 0x2d) = 0;
            gIplQuadTree_404->AddItem(d, d);
        }
    }
}

// the slot's IPL requested (as a mission file) and marked ignored by the automatic loading
// 0x405950
void RequestIplAndIgnore_405950(int slot) {
    CIplDef_405* d = gIplPool_95bbbc_404->flags[slot].free ? 0 : &gIplPool_95bbbc_404->objects[slot];
    RequestModel_405(slot + 0x62a7, 8);
    d->field_2f = 1;
    d->field_30 = 0;
}

// 0x405a00
CIplPool_405a00::CIplPool_405a00(int n, const char*) {
    objects = (CIplDef_405*)operator new[](n * 0x34);
    flags = (PoolFlags*)operator new[](n);
    ownsArrays = true;
    size = n;
    firstFree = -1;
    for (int i = 0; i < n; i++) {
        flags[i].free = 1;
        flags[i].id = 0;
    }
}

template struct ObjectPool<CIplDef_405>;
// 0x405a60 target: ?Flush@?$ObjectPool@UPoolSlot_405a60@@@@QAEXXZ
struct PoolSlot_405a60;
template void ObjectPool<PoolSlot_405a60>::Flush();

// 0x405aa0 target: ?New@?$ObjectPool@UCIplDef_405@@@@QAEPAUCIplDef_405@@XZ

extern CIplPool_405a00* gIplPool_95bbbc; // 0x95bbbc
// new IPL slot named name; returns its index
// 0x405b30
CUnk_4045f0_t442540* CUnk_4045f0_t442540::Func_405b30(char a0) {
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

// 0x405b90
int AddIplSlot_405b90(const char* name) {
    CIplDef_405* d = gIplPool_95bbbc->New();
    d->left = 1000000.0f;
    d->top = 1000000.0f;
    d->field_2a = -1;
    d->right = -1000000.0f;
    d->bottom = -1000000.0f;
    d->field_2d = 0;
    d->minBuilding = 0x7fff;
    d->maxBuilding = -0x8000;
    d->minDummy = 0x7fff;
    d->maxDummy = -0x8000;
    d->field_2c = 0;
    d->field_31 = 0;
    strcpy(d->name, name);
    d->field_30 = 0;
    d->field_2f = 1;
    return (int)(d - gIplPool_95bbbc->objects);
}

struct CQuadTreeNode_405 {
    CQuadTreeNode_405(const CRect& r, int depth); // 0x568320
};
void* QuadTreeNodeAlloc_568860(size_t size); // 0x568860
extern char g_95bb14_405;                      // 0x95bb14
extern CQuadTreeNode_405* gIplQuadTree_95bbb8; // 0x95bbb8
extern int g_95bb10_405; // 0x95bb10
extern int g_95bb0c_405; // 0x95bb0c
struct CFileObjectInstance_405;
char* CreateEntityForInstance_405(CFileObjectInstance_405* inst, const char* name); // 0x548020
void* LoadObjectInstance_405(const char* line);                                  // 0x548620
char* ReadLineFromBuffer_547070(char** buf, int* size);                          // 0x547070
extern char* gModelInfos_405[20000]; // 0xb12818
// lod pointer from the slot's lod array (the entity is counted as one of the lod's children)
static void LinkLod_405(char* e, char** lods) {
    if (*(int*)(e + 0x30) == -1)
        *(int*)(e + 0x30) = 0;
    else {
        char* lod = lods[*(int*)(e + 0x30)];
        *(char**)(e + 0x30) = lod;
        lod[0x34]++;
        if (gIplEntityEnd_95bb0c)
            *gIplEntityEnd_95bb0c++ = e;
    }
}
// first load of a streamed IPL: entities created and added, and the slot's bounds computed
// 0x405cc0
bool LoadIplAndBounds_405cc0(int slot, char* data, int size) {
    CIplDef_405* d = gIplPool_95bbbc_404->flags[slot].free ? 0 : &gIplPool_95bbbc_404->objects[slot];
    bool inInst = false;
    char** lods = 0;
    if (d->field_2a != -1)
        lods = (char**)gLodArrays_95bb18[d->field_2a];
    if (!strncmp(data, "bnry", 4)) {
        short n = *(short*)(data + 4);
        if (n > 0) {
            *(char**)(data + 0x1c) = data + *(int*)(data + 0x1c);
            for (unsigned i = 0; i < (unsigned)n; i++) {
                char* e = CreateEntityForInstance_405((CFileObjectInstance_405*)(*(char**)(data + 0x1c) + i * 0x28), 0);
                e[0x2e] = (char)slot;
                LinkLod_405(e, lods);
                if (*(float*)(gModelInfos_405[*(short*)(e + 0x22)] + 0x18) > 150.0f)
                    d->field_31 = 1;
                ((CEntity*)e)->Add();
                AddEntityToIplRange_404da0(slot, e);
                CRect r;
                CRect* b = ((CEntity*)e)->GetBoundRect(&r);
                if (b->left < d->left)
                    d->left = b->left;
                if (d->right < b->right)
                    d->right = b->right;
                if (b->top < d->top)
                    d->top = b->top;
                if (d->bottom < b->bottom)
                    d->bottom = b->bottom;
            }
            return true;
        }
    } else {
        for (char* l = ReadLineFromBuffer_547070(&data, &size); l; l = ReadLineFromBuffer_547070(&data, &size)) {
            if (!*l || *l == '#')
                continue;
            if (inInst) {
                if (l[0] == 'e' && l[1] == 'n' && l[2] == 'd')
                    inInst = false;
                else {
                    char* e = (char*)LoadObjectInstance_405(l);
                    e[0x2e] = (char)slot;
                    LinkLod_405(e, lods);
                    if (*(float*)(gModelInfos_405[*(short*)(e + 0x22)] + 0x18) > 150.0f)
                        d->field_31 = 1;
                    ((CEntity*)e)->Add();
                    AddEntityToIplRange_404da0(slot, e);
                    CRect r;
                    ((CRect*)d)->Include(((CEntity*)e)->GetBoundRect(&r));
                }
            } else if (l[0] == 'i' && l[1] == 'n' && l[2] == 's' && l[3] == 't')
                inInst = true;
        }
    }
    return true;
}

// IPL store: the slot pool, the "generic" slot, and a 3-level quad tree over the map
// 0x405f90
void Func_405f90() {
    CRect r;
    r.left = -3000.0f;
    r.top = -3000.0f;
    g_95bb14_405 = 0;
    r.right = 3000.0f;
    r.bottom = 3000.0f;
    if (!gIplPool_95bbbc)
        gIplPool_95bbbc = new CIplPool_405a00(0x100, "IPL Files");
    AddIplSlot_405b90("generic");
    CQuadTreeNode_405* n = (CQuadTreeNode_405*)QuadTreeNodeAlloc_568860(0x28);
    if (n)
        n->CQuadTreeNode_405::CQuadTreeNode_405(r, 3);
    g_95bb10_405 = 0;
    g_95bb0c_405 = 0;
    gIplQuadTree_95bbb8 = n;
}

struct CFileCarGenerator_405;
void AddCarGenerator_547920(CFileCarGenerator_405* c, int slot); // 0x547920
void StoreIplBounds_5cd500(int slot, CIplDefCopy_404 def); // 0x5cd500
// a streamed IPL: entities created, linked to their lods and added; parked car generators added.
// The first time (no bounds yet) the bounds are computed, grown, cached and put in the quad tree.
// 0x406140
bool LoadIpl_406140(int slot, char* data, int size) {
    CIplDef_405* d = gIplPool_95bbbc_404->flags[slot].free ? 0 : &gIplPool_95bbbc_404->objects[slot];
    if (!(d->left <= d->right && d->top <= d->bottom)) {
        bool ok = LoadIplAndBounds_405cc0(slot, data, size);
        if (ok) {
            float m = d->field_31 ? 350.0f : 200.0f;
            d->left -= m;
            d->right += m;
            d->top -= m;
            d->bottom += m;
            StoreIplBounds_5cd500(slot, *(CIplDefCopy_404*)d);
            gIplQuadTree_404->AddItem(d, d);
        }
        *((char*)d + 0x2d) = 1;
        return ok;
    }
    bool inInst = false;
    char** lods = 0;
    if (d->field_2a != -1)
        lods = (char**)gLodArrays_95bb18[d->field_2a];
    if (!strncmp(data, "bnry", 4)) {
        if (*(short*)(data + 4) > 0) {
            *(char**)(data + 0x1c) = data + *(int*)(data + 0x1c);
            for (unsigned i = 0; i < (unsigned)*(short*)(data + 4); i++) {
                char* e = CreateEntityForInstance_405((CFileObjectInstance_405*)(*(char**)(data + 0x1c) + i * 0x28), 0);
                e[0x2e] = (char)slot;
                if (*(int*)(e + 0x30) == -1)
                    *(int*)(e + 0x30) = 0;
                else {
                    char* lod = lods[*(int*)(e + 0x30)];
                    *(char**)(e + 0x30) = lod;
                    lod[0x34]++;
                }
                ((CEntity*)e)->Add();
                AddEntityToIplRange_404da0(slot, e);
            }
        }
        if (*(short*)(data + 0x14) > 0) {
            *(char**)(data + 0x3c) = data + *(int*)(data + 0x3c);
            for (unsigned i = 0; i < (unsigned)*(short*)(data + 0x14); i++)
                AddCarGenerator_547920((CFileCarGenerator_405*)(*(char**)(data + 0x3c) + i * 0x30), slot);
        }
    } else {
        for (char* l = ReadLineFromBuffer_547070(&data, &size); l; l = ReadLineFromBuffer_547070(&data, &size)) {
            if (!*l || *l == '#')
                continue;
            if (inInst) {
                if (l[0] == 'e' && l[1] == 'n' && l[2] == 'd')
                    inInst = false;
                else {
                    char* e = (char*)LoadObjectInstance_405(l);
                    e[0x2e] = (char)slot;
                    if (*(int*)(e + 0x30) == -1)
                        *(int*)(e + 0x30) = 0;
                    else {
                        char* lod = lods[*(int*)(e + 0x30)];
                        *(char**)(e + 0x30) = lod;
                        lod[0x34]++;
                    }
                    ((CEntity*)e)->Add();
                    AddEntityToIplRange_404da0(slot, e);
                }
            } else if (l[0] == 'i' && l[1] == 'n' && l[2] == 's' && l[3] == 't')
                inInst = true;
        }
    }
    *((char*)d + 0x2d) = 1;
    return true;
}
void RequestModel_408b00(int id, int flags); // 0x408b00

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_914058; // 0x914058
// 0x898fa0 target: ??__Eg_95bb00@@YAXXZ
float g_95bb00 = g_914058 * 10.0; // 0x95bb00
