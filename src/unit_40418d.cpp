#include <math.h>
// Unit row 0x40418d-0x422040 (no RTTI; boundaries not determined): file-handle table wrappers.
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Pool.h"

// HANDLE table indexed by (file id >> 24) (0x406980); entries are closed with CloseHandle.
extern HANDLE g_fileHandles[];   // 0x95bc08
extern char   g_fileNames[][64]; // 0x95bc90, cleared per slot on close (name inferred: 64-byte strings)

// Streaming state set up by 0x406c40 (names from usage).
extern DWORD  g_fileFlags;       // 0x95bbd8: CreateFile flags, FILE_FLAG_OVERLAPPED (| NO_BUFFERING)
extern int    gField_95bbdc;     // 0x95bbdc
extern int    gField_95bbe0;     // 0x95bbe0: overlapped reads work
// Per-channel read state, 0x30 bytes, LocalAlloc'ed array at 0x95bbf4 (names from usage).
struct CStreamChannel {
    unsigned   sector;    // +0x0
    volatile int  count;    // +0x4, sectors; nonzero while a request is queued
    void*      buf;       // +0x8
    char       field_c;   // +0xc
    volatile char waiting;   // +0xd, someone waits on hSync for this request
    char       busy;      // +0xe, the reader thread is on it
    char       pad_f;
    int        status;    // +0x10, 0 ok, 0xfe read error
    HANDLE     hSync;     // +0x14, semaphore released when a waited-for request completes
    HANDLE     hFile;     // +0x18
    OVERLAPPED ov;        // +0x1c
};
extern CStreamChannel* gp_95bbf4; // 0x95bbf4
extern int*   gp_95bbe4;         // 0x95bbe4: ring of queued channel numbers
extern int    gField_95bbe8;     // 0x95bbe8: ring read index
extern int    gField_95bbec;     // 0x95bbec: ring write index
extern int    gField_95bbf0;     // 0x95bbf0: ring size
extern HANDLE gField_95bbfc;     // 0x95bbfc: semaphore signalled per queued request
extern DWORD  gField_95bbf8;     // 0x95bbf8: reader thread id
extern HANDLE gField_95bc00;     // 0x95bc00: reader thread
extern unsigned gField_95c490;   // 0x95c490: end of the last request (pos + count)
extern int    gField_95bc04;     // 0x95bc04: channel count
extern int    gField_95bc88;     // 0x95bc88

void* MallocAligned(int size, int align, int unused); // 0x778710
void  FreeAligned(void* p);                          // 0x778740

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
// grows this rect (left, bottom, right, top) by r
struct CRect_404 {
    CRect_404* Include(const CRect_404* r);
    float left, bottom, right, top;
};
// 0x404200
CRect_404* CRect_404::Include(const CRect_404* r) {
    if (r->left < left)
        left = r->left;
    if (r->right > right)
        right = r->right;
    if (r->top < top)
        top = r->top;
    if (r->bottom > bottom)
        bottom = r->bottom;
    return this;
}

extern void** gLodArrays_95bb18[]; // 0x95bb18
extern int gNumLodArrays_95bb10;   // 0x95bb10
// rect: left +0, top +4, right +8, bottom +0xc
struct CRectI_404 {
    float left, top, right, bottom;
    bool IsPointInside(float* p, float margin);
};
// 0x4042e0
bool CRectI_404::IsPointInside(float* p, float margin) {
    return left - margin <= p[0] && p[0] <= right + margin && bottom - margin <= p[1] && p[1] <= top + margin;
}

// IPL def (0x34): rect +0, interior +0x2c, loaded +0x2d, required +0x2e, ignore +0x2f, ignore when
// deleted +0x30
extern int gIplRequestArea_95bb08; // 0x95bb08
// 0x404630
void SetIfIplIsRequired_404630(float* pos, void* item) {
    CRectI_404* d = (CRectI_404*)item;
    if (!((char*)d)[0x2c]) {
        if (d->left <= pos[0] && pos[0] <= d->right && d->bottom <= pos[1] && pos[1] <= d->top)
            ((char*)d)[0x2e] = 1;
    } else if (gIplRequestArea_95bb08 && d->IsPointInside(pos, -140.0f))
        ((char*)d)[0x2e] = 1;
}
// interiors only, shrunk by 140
// 0x4046b0
void SetIfInteriorIplIsRequired_4046b0(float* pos, void* item) {
    CRectI_404* d = (CRectI_404*)item;
    if (((char*)d)[0x2c] && d->IsPointInside(pos, -140.0f))
        ((char*)d)[0x2e] = 1;
}
// 160 m margin, interiors only in an interior area
// 0x4046e0
void SetIfIplIsRequiredReducedBB_4046e0(float* pos, void* item) {
    CRectI_404* d = (CRectI_404*)item;
    if (d->left - -160.0f <= pos[0] && pos[0] <= d->right - 160.0f && d->bottom - -160.0f <= pos[1]
        && pos[1] <= d->top - 160.0f) {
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
// 0x405aa0 target: ?New@?$ObjectPool@UCIplDef_405@@@@QAEPAUCIplDef_405@@XZ

extern CIplPool_405a00* gIplPool_95bbbc; // 0x95bbbc
// new IPL slot named name; returns its index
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

struct CRect_405 { float left, bottom, right, top; };
struct CQuadTreeNode_405 {
    CQuadTreeNode_405(const CRect_405& r, int depth); // 0x568320
};
void* QuadTreeNodeAlloc_568860(size_t size); // 0x568860
extern char g_95bb14_405;                      // 0x95bb14
extern CQuadTreeNode_405* gIplQuadTree_95bbb8; // 0x95bbb8
extern int g_95bb10_405; // 0x95bb10
extern int g_95bb0c_405; // 0x95bb0c
struct CFileObjectInstance_405;
struct CEntityVirt_405 { virtual void v0(); virtual void v1(); virtual void Add(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual CRect_404* GetBoundRect(CRect_404* r); }; // Add: slot 2 (+8), GetBoundRect: slot 9 (+0x24)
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
                ((CEntityVirt_405*)e)->Add();
                AddEntityToIplRange_404da0(slot, e);
                CRect_404 r;
                CRect_404* b = ((CEntityVirt_405*)e)->GetBoundRect(&r);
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
                    ((CEntityVirt_405*)e)->Add();
                    AddEntityToIplRange_404da0(slot, e);
                    CRect_404 r;
                    ((CRect_404*)d)->Include(((CEntityVirt_405*)e)->GetBoundRect(&r));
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
    CRect_405 r;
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
                ((CEntityVirt_405*)e)->Add();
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
                    ((CEntityVirt_405*)e)->Add();
                    AddEntityToIplRange_404da0(slot, e);
                }
            } else if (l[0] == 'i' && l[1] == 'n' && l[2] == 's' && l[3] == 't')
                inInst = true;
        }
    }
    *((char*)d + 0x2d) = 1;
    return true;
}

// GetFileSize of the handle in slot 0.
// 0x4063e0
DWORD GetFileSizeSlot0() { return GetFileSize(g_fileHandles[0], NULL); }

// channel status: 0xff busy, 0xfa queued, else the last read status (cleared), 0 when idle
// 0x406460
unsigned CdStreamGetStatus_406460(int ch) {
    CStreamChannel* c = &gp_95bbf4[ch];
    if (!gField_95bbdc) {
        if (gField_95bbe0)
            return WaitForSingleObjectEx(c->hFile, 0, TRUE) ? 0xff : 0;
        return 0;
    }
    if (c->busy)
        return 0xff;
    if (c->count)
        return 0xfa;
    if (c->status) {
        unsigned s = c->status;
        c->status = 0;
        return s;
    }
    return 0;
}

extern unsigned g_95c490_406; // 0x95c490: sector after the last read
// 0x4064d0
unsigned CdStreamGetLastPosn_4064d0() { return g_95c490_406; }

// waits for the channel's read; returns its status (0 ok, 0xfe error)
// 0x4064e0
unsigned CdStreamSync_4064e0(int ch) {
    CStreamChannel* c = &gp_95bbf4[ch];
    if (gField_95bbdc) {
        if (c->count) {
            c->waiting = 1;
            WaitForSingleObject(c->hSync, INFINITE);
        }
        c->busy = 0;
        return c->status;
    }
    if (gField_95bbe0 && c->hFile) {
        DWORD n;
        return GetOverlappedResult(c->hFile, &gp_95bbf4[ch].ov, &n, TRUE) == 1 ? 0 : 0xfe;
    }
    return 0;
}

// Reader thread ("CdStream" semaphore, see 0x4069d0): takes queued channels off the ring and reads
// them (overlapped + wait, or blocking), then releases the channel's sync semaphore if waited for.
// 0x4065f0
DWORD WINAPI CdStreamThread(LPVOID) {
    for (;;) {
        WaitForSingleObject(gField_95bbfc, INFINITE);
        int ch = gField_95bbe8 == gField_95bbec ? -1 : gp_95bbe4[gField_95bbe8];
        CStreamChannel* c = &gp_95bbf4[ch];
        c->busy = 1;
        if (c->status == 0) {
            if (gField_95bbe0) {
                gp_95bbf4[ch].ov.Offset = c->sector << 11;
                if (ReadFile(c->hFile, c->buf, c->count << 11, NULL, &gp_95bbf4[ch].ov) == 1)
                    c->status = 0;
                else if (GetLastError() == ERROR_IO_PENDING) {
                    DWORD n;
                    c->status = GetOverlappedResult(c->hFile, &gp_95bbf4[ch].ov, &n, TRUE) == 1 ? 0 : 0xfe;
                } else
                    c->status = 0xfe;
            } else {
                SetFilePointer(c->hFile, c->sector << 11, NULL, FILE_BEGIN);
                DWORD n;
                c->status = ReadFile(c->hFile, c->buf, c->count << 11, &n, NULL) ? 0 : 0xfe;
            }
        }
        if (gField_95bbe8 != gField_95bbec)
            gField_95bbe8 = (gField_95bbe8 + 1) % gField_95bbf0;
        c->count = 0;
        if (c->waiting)
            ReleaseSemaphore(c->hSync, 1, NULL);
        c->busy = 0;
    }
}

// Waits for every channel's request to finish (sync semaphore or GetOverlappedResult), then closes
// the first 0x95bc88 file slots.
// 0x406730
void SyncAllChannels() {
    for (int i = 0; i < gField_95bc04; i++) {
        CStreamChannel* c = &gp_95bbf4[i];
        if (gField_95bbdc) {
            if (c->count) {
                c->waiting = 1;
                WaitForSingleObject(c->hSync, INFINITE);
            }
            c->busy = 0;
        } else if (gField_95bbe0 && c->hFile) {
            DWORD n;
            GetOverlappedResult(c->hFile, &gp_95bbf4[i].ov, &n, TRUE);
        }
    }
    for (int i = 0; i < gField_95bc88; i++) {
        SetLastError(0);
        if (g_fileHandles[i])
            CloseHandle(g_fileHandles[i]);
        g_fileHandles[i] = NULL;
        g_fileNames[i][0] = 0;
    }
    gField_95bc88 = 0;
}

// streaming image (IMG) list: 8 slots of 0x30 (name, flag +0x28, file handle +0x2c)
struct CImgSlot_408 { char name[0x28]; char used; char pad[3]; int handle; };
extern CImgSlot_408 gImgs_95c4d0[8]; // 0x95c4d0
// Opens name (read, shared, OPEN_EXISTING, g_fileFlags | FILE_FLAG_RANDOM_ACCESS | READONLY) in
// the first free slot, keeps a copy of the name; returns slot << 24 (the id CloseFileById takes),
// 0 on failure. Second argument unused. No check for a full table (sic).
// 0x4068d0
int OpenFileSlot(const char* name, int unused) {
    int i;
    for (i = 0; i < 32; i++)
        if (!g_fileHandles[i])
            break;
    SetLastError(0);
    g_fileHandles[i] = CreateFileA(name, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                                   g_fileFlags | FILE_FLAG_RANDOM_ACCESS | FILE_ATTRIBUTE_READONLY, NULL);
    if (g_fileHandles[i] == INVALID_HANDLE_VALUE)
        return 0;
    strcpy(g_fileNames[i], name);
    return i << 24;
}

// CloseHandle on the slot named by the top byte of id; false if the slot is empty.
// 0x406980
bool CloseFileById(int id) {
    int i = id >> 24;
    if (!g_fileHandles[i]) return false;
    SetLastError(0);
    CloseHandle(g_fileHandles[i]);
    g_fileHandles[i] = NULL;
    g_fileNames[i][0] = 0;
    return true;
}

// Per-channel sync semaphores, the request ring, the "CdStream" semaphore and the reader thread
// (created suspended, given this thread's priority, resumed).
// 0x4069d0
void StartReaderThread() {
    SetLastError(0);
    for (int i = 0; i < gField_95bc04; i++) {
        gp_95bbf4[i].hSync = CreateSemaphoreA(NULL, 0, 2, NULL);
        if (!gp_95bbf4[i].hSync) {
            printf("%s: failed to create sync semaphore\n", "cdvd_stream");
            return;
        }
    }
    gp_95bbe4 = (int*)LocalAlloc(LMEM_ZEROINIT, (gField_95bc04 + 1) * 4);
    gField_95bbe8 = 0;
    gField_95bbec = 0;
    gField_95bbf0 = gField_95bc04 + 1;
    gField_95bbfc = CreateSemaphoreA(NULL, 0, 5, "CdStream");
    if (!gField_95bbfc) {
        printf("%s: failed to create stream semaphore\n", "cdvd_stream");
        return;
    }
    gField_95bc00 = CreateThread(NULL, 0x10000, CdStreamThread, NULL, CREATE_SUSPENDED, &gField_95bbf8);
    if (!gField_95bc00) {
        printf("%s: failed to create streaming thread\n", "cdvd_stream");
        return;
    }
    SetThreadPriority(gField_95bc00, GetThreadPriority(GetCurrentThread()));
    ResumeThread(gField_95bc00);
}

// Reads count 2048-byte sectors at pos (file id in the top byte, sector below) into buf on a
// channel: queued for a reader thread (0x95bbdc set), overlapped, or a plain blocking read.
// 0x406af0
int ReadSectors(int ch, void* buf, unsigned pos, int count) {
    CStreamChannel* c = &gp_95bbf4[ch];
    HANDLE h = g_fileHandles[pos >> 24];
    gField_95c490 = pos + count;
    unsigned sector = pos & 0xffffff;
    c->hFile = h;
    SetLastError(0);
    if (gField_95bbdc) {
        if (c->count || c->busy)
            return 0;
        c->status = 0;
        c->sector = sector;
        c->count = count;
        c->buf = buf;
        c->waiting = 0;
        gp_95bbe4[gField_95bbec] = ch;
        gField_95bbec = (gField_95bbec + 1) % gField_95bbf0;
        if (!ReleaseSemaphore(gField_95bbfc, 1, NULL))
            printf("Signal Sema Error\n");
        return 1;
    }
    if (gField_95bbe0) {
        gp_95bbf4[ch].ov.Offset = sector << 11;
        if (ReadFile(h, buf, count << 11, NULL, &gp_95bbf4[ch].ov))
            return 1;
        if (GetLastError() == ERROR_IO_PENDING)
            return 1;
        return 0;
    }
    SetFilePointer(h, sector << 11, NULL, FILE_BEGIN);
    DWORD read;
    return ReadFile(h, buf, count << 11, &read, NULL);
}

// Clears the file table, picks CreateFile flags from the sector size (unbuffered if <= 2048) and
// probes an overlapped read on "MODELS\\GTA3.IMG"; drops FILE_FLAG_OVERLAPPED if that fails.
// 0x406c40
void Func_406c40(int channels) {
    DWORD sectorsPerCluster, bytesPerSector, freeClusters, totalClusters;
    int i;
    for (i = 0; i < 32; i++)
        g_fileHandles[i] = NULL;
    for (i = 0; i < 32; i++)
        g_fileNames[i][0] = 0;
    GetDiskFreeSpaceA(NULL, &sectorsPerCluster, &bytesPerSector, &freeClusters, &totalClusters);
    DWORD flags = 0;
    if (bytesPerSector <= 0x800)
        flags = FILE_FLAG_NO_BUFFERING;
    gField_95bbe0 = 1;
    g_fileFlags = flags | FILE_FLAG_OVERLAPPED;
    gField_95bbdc = 0;
    void* buf = MallocAligned(0x800, bytesPerSector, 0);
    SetLastError(0);
    gField_95bc88 = 0;
    gField_95bc04 = channels;
    gp_95bbf4 = (CStreamChannel*)LocalAlloc(LMEM_ZEROINIT, channels * 48);
    OpenFileSlot("MODELS\\GTA3.IMG", 0);
    int r = ReadSectors(0, buf, 0, 1);
    SyncAllChannels();
    gField_95bbdc = 1;
    if (r != 1) {
        g_fileFlags &= ~FILE_FLAG_OVERLAPPED;
        gField_95bbe0 = 0;
    }
    StartReaderThread();
    FreeAligned(buf);
}

// ---- Collision model helpers (layout from the code below; names from behaviour).
struct CVector_40ffa0 { float x, y, z; };
struct CBox_40ffa0 {
    void Set(const CVector_40ffa0& mn, const CVector_40ffa0& mx);
    CVector_40ffa0 min, max; // +0x0, +0xc
};
int OpenFileSlot(const char* name, int unused); // 0x4068d0
// Streaming info (0x14 bytes per model id, 26316 at 0x95c8a0): list links next +0 / prev +2, next on cd +4,
// flags +6, img +7, cd offset +8, cd size +0xc, load state +0x10.
struct CStreamingInfo_407 {
    void Init();
    void AddToList(CStreamingInfo_407* head);  // 0x407660
    bool GetCdPosnAndSize(int* pos, int* size); // 0x407780
    void SetCdPosnAndSize(int pos, int size);   // 0x4077c0
    short next, prev, nextOnCd;
    unsigned char flags, img;
    int cdOffset, cdSize;
    unsigned char loadState;
    char pad[3];
};
extern int gImgHandles_95c4fc_407[]; // 0x95c4fc: 0x30-byte image slots, handle at +0x2c
void RequestModel_408b00(int id, int flags); // 0x408b00
// population model groups: counts at 0xc9bfd0, 23 model ids each at 0xc9c090
extern short gPedGroupCounts_c9bfd0[];      // 0xc9bfd0
extern unsigned short gPedGroups_c9c090[][23]; // 0xc9c090
// 0x4070f0
bool IsModelInGroup_4070f0(int group, unsigned model) {
    for (int i = 0; i < gPedGroupCounts_c9bfd0[group]; i++)
        if (gPedGroups_c9c090[group][i] == model)
            return true;
    return false;
}

// 0x4072a0
void RequestTxd_4072a0(int slot, int flags) { RequestModel_408b00(slot + 20000, flags); }

// 0x4072c0
void RequestAnim_4072c0(int block, int flags) { RequestModel_408b00(block + 0x63e7, flags); }

// random int in [lo, hi) from rand()
// 0x407320
int RandomRange_407320(int lo, int hi) {
    float r = (rand() & 0xffff) * 3.0517578125e-05;
    return (int)(r * (hi - lo)) + lo;
}

// 0x407630
void CStreamingInfo_407::Init() {
    loadState = 0;
    next = -1;
    prev = -1;
    nextOnCd = -1;
    img = 0;
    cdSize = 0;
    cdOffset = 0;
}

extern CStreamingInfo_407* gStreamingInfoBase_9dd090; // 0x9dd090: ids count from here
// links this info after the list head (lists: +0 next, +2 prev, by index)
// 0x407660
void CStreamingInfo_407::AddToList(CStreamingInfo_407* head) {
    short self = (short)(this - gStreamingInfoBase_9dd090);
    prev = (short)(head - gStreamingInfoBase_9dd090);
    next = head->next;
    head->next = self;
    gStreamingInfoBase_9dd090[next].prev = self;
}

// position (image handle + offset, in sectors) and size; false when not in an image
// 0x407780
bool CStreamingInfo_407::GetCdPosnAndSize(int* pos, int* size) {
    if (!cdSize)
        return false;
    *pos = gImgHandles_95c4fc_407[img * 0xc] + cdOffset;
    *size = cdSize;
    return true;
}

// 0x4077c0
void CStreamingInfo_407::SetCdPosnAndSize(int pos, int size) {
    cdOffset = pos;
    cdSize = size;
}

// first free image slot: name, opened file and the not-player-image flag; returns the slot (0 if full)
// 0x4077f0
int AddImageToList_4077f0(const char* name, bool notPlayer) {
    for (int i = 0; i < 8; i++)
        if (!gImgs_95c4d0[i].name[0]) {
            strcpy(gImgs_95c4d0[i].name, name);
            gImgs_95c4d0[i].handle = OpenFileSlot(name, 0);
            gImgs_95c4d0[i].used = notPlayer;
            return i;
        }
    return 0;
}

// Streaming channels (2 x 0x98 at 0x95c650): model ids, buffer offsets (sectors), state (0 idle,
// 1 reading, 2 large file second half pending, 3 read error), a counter, read sector / size, retries
// and the error status.
struct CStreamingChannel_40 {
    int modelIds[16];
    int offsets[16];
    int state;
    int counter;
    int sector;
    int size;
    int retries;
    int status;
};
extern CStreamingChannel_40 gChannels_95c650[2]; // 0x95c650
extern char* gStreamingBuffers_95c890[2];        // 0x95c890
extern char  gLoadingBigModel_95c4cc;            // 0x95c4cc
extern int   gChannelError_95c780;               // 0x95c780
int  ReadSectors(int ch, void* buf, unsigned pos, int count); // 0x406af0
unsigned CdStreamGetStatus_406460(int ch);       // 0x406460
bool ProcessLoadingChannel_40f330(int ch);       // 0x40f330
void Func_552b40();                              // 0x552b40
void Func_59cbe0();                              // 0x59cbe0
void Func_59cbf0();                              // 0x59cbf0
void ShowMessage_58cfd0(const char* key, int a, int b); // 0x58cfd0
// a read failed: shows CDERROR and retries the channel until it loads
// 0x4078c0
void RetryLoadFile_4078c0(int ch) {
    Func_552b40();
    if (gChannelError_95c780 != -1) {
        Func_59cbe0();
        CStreamingChannel_40& c = gChannels_95c650[ch];
        while (gChannelError_95c780 != -1) {
            ShowMessage_58cfd0("CDERROR", 1, 0);
            switch (c.state) {
            case 0:
                goto retry;
            case 1:
                if (ProcessLoadingChannel_40f330(ch)) {
                    if (c.state == 2)
                        ProcessLoadingChannel_40f330(ch);
                    gChannelError_95c780 = -1;
                }
                break;
            case 3: {
                c.retries++;
                unsigned st = CdStreamGetStatus_406460(ch);
                if (st == 0xff) {
                    if (CdStreamGetStatus_406460(ch) == 0xff)
                        break;
                } else if (st == 0xfa)
                    break;
            retry:
                ReadSectors(ch, gStreamingBuffers_95c890[ch], c.sector, c.size);
                c.state = 1;
                c.counter = -600;
                break;
            }
            }
        }
    }
    Func_59cbf0();
}

extern CStreamingInfo_407* gStreamingInfoBase_9dd090; // 0x9dd090
extern CStreamingInfo_407* gRequestedListHead_407;   // 0x95c840
extern CStreamingInfo_407* gRequestedListTail_407;   // 0x95c83c
struct CModelVirt_407 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual char GetModelType(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual int GetAnimFileIndex(); };
extern CModelVirt_407* gModelInfos_407[20000]; // 0xb12818
static CStreamingInfo_407* NextInList_407(CStreamingInfo_407* s) {
    return s->next == -1 ? 0 : &gStreamingInfoBase_9dd090[s->next];
}
// does a requested (or channel-loading) model use this anim block?
// 0x407d70
bool IsAnimBlockUsed_407d70(int block) {
    for (CStreamingInfo_407* s = NextInList_407(gRequestedListHead_407); s != gRequestedListTail_407;
         s = NextInList_407(s)) {
        int id = (int)(s - gStreamingInfoBase_9dd090);
        if (id < 20000 && gModelInfos_407[id]->GetAnimFileIndex() == block)
            return true;
    }
    for (int i = 0; i < 16; i++)
        for (int ch = 0; ch < 2; ch++) {
            int id = gChannels_95c650[ch].modelIds[i];
            if (id != -1 && id < 20000 && gModelInfos_407[id]->GetAnimFileIndex() == block)
                return true;
        }
    return false;
}

// 0x407e80
void Func_407e80() {}

// 0x407e90
void Func_407e90() {}

extern unsigned gStreamMemAvail_914074; // 0x914074
extern unsigned gStreamMemUsed_95c898;  // 0x95c898
bool Func_40e1a0(int flags);            // 0x40e1a0: remove a least-used model
void Func_40e940(unsigned limit);       // 0x40e940: delete objects behind the camera
extern int g_95c4a0_408;             // 0x95c4a0: GTA3.IMG slot
extern int g_95c49c_408;             // 0x95c49c: GTA_INT.IMG slot
static int AddImage_408720(const char* name) {
    for (int i = 0; i < 8; i++)
        if (!gImgs_95c4d0[i].name[0]) {
            strcpy(gImgs_95c4d0[i].name, name);
            gImgs_95c4d0[i].handle = OpenFileSlot(name, 0);
            gImgs_95c4d0[i].used = 1;
            return i;
        }
    return 0;
}
struct CTxdDef_408 { void* txd; short refs; short parent; unsigned hash; };
struct CTxdPool_408 { CTxdDef_408* objects; unsigned char* flags; };
extern CTxdPool_408* gTxdPool_408; // 0xd14018
extern char* gCurrentZoneInfo_c98fd8;   // 0xc98fd8
extern int   gPopCycleHour_c98fe0;      // 0xc98fe0
extern int   gPopCycleDay_c98fe4;       // 0xc98fe4
extern unsigned char gPopCycle_c98fe8[]; // 0xc98fe8: car group weights per zone type / time
extern char g_9e0c81_408; // 0x9e0c81
extern char g_9e0ca3_408; // 0x9e0ca3
extern char g_9e0c86_408; // 0x9e0c86
extern char g_9e0c87_408; // 0x9e0c87
extern char g_9e0c84_408; // 0x9e0c84
extern char g_9e0c9e_408; // 0x9e0c9e
// cars the current zone may spawn: forced groups by the special flags, else any car group with a
// weight now (0..17), or a gang group of the zone (18..27)
// 0x408080
bool IsCarModelNeededInCurrentZone_408080(unsigned model) {
    char* zone = gCurrentZoneInfo_c98fd8;
    if (!zone)
        return false;
    if (g_9e0c81_408) {
        for (int i = 0; i < gPedGroupCounts_c9bfd0[4]; i++)
            if (gPedGroups_c9c090[4][i] == model)
                return true;
        return false;
    }
    if (g_9e0ca3_408)
        return IsModelInGroup_4070f0(3, model);
    if (g_9e0c86_408)
        return IsModelInGroup_4070f0(0x1e, model);
    if (g_9e0c87_408)
        return IsModelInGroup_4070f0(0x1f, model);
    if (g_9e0c84_408)
        return IsModelInGroup_4070f0(0x20, model);
    if (g_9e0c9e_408)
        return IsModelInGroup_4070f0(0x21, model);
    unsigned char* w = gPopCycle_c98fe8 + ((zone[0xf] & 0x1f) + (gPopCycleHour_c98fe0 + gPopCycleDay_c98fe4 * 2) * 0x14) * 0x12;
    for (int g = 0; g < 0x12; g++)
        if (w[g] && IsModelInGroup_4070f0(g, model))
            return true;
    for (int g = 0x12; g - 0x12 < 10; g++)
        if (zone[g - 0x12] && IsModelInGroup_4070f0(g, model))
            return true;
    return false;
}

// 0x408200
void Func_408200() {}

struct CIdList_4083 {
    void Add(short id); // 0x62f5d0
    short ids[23];
};
extern CIdList_4083 gSpecialCars_c9bcf0;     // 0xc9bcf0
extern CIdList_4083 gAppropriateCars_c9bd50; // 0xc9bd50
extern CIdList_4083 gInappropriateCars_c9bd20; // 0xc9bd20
extern CIdList_4083 gGangCars_c9bd80[10];    // 0xc9bd80
extern CIdList_4083 gLoadedVehicles_4083;    // 0x95c80c
extern char* gModelInfos_4083[20000];        // 0xb12818
// a loaded vehicle model goes into the car lists it belongs to
// 0x408300
bool AddToLoadedVehiclesList_408300(int model) {
    gModelInfos_4083[model][0x50] = 0;
    CIdList_4083* l = 0;
    for (int i = 0; i < gPedGroupCounts_c9bfd0[29]; i++)
        if (gPedGroups_c9c090[29][i] == (unsigned)model) {
            l = &gSpecialCars_c9bcf0;
            break;
        }
    if (!l)
        l = IsCarModelNeededInCurrentZone_408080(model) ? &gAppropriateCars_c9bd50 : &gInappropriateCars_c9bd20;
    l->Add((short)model);
    for (int g = 0; g < 10; g++)
        for (int i = 0; i < gPedGroupCounts_c9bfd0[18 + g]; i++)
            if (gPedGroups_c9c090[18 + g][i] == (unsigned)model) {
                gGangCars_c9bd80[g].Add((short)model);
                break;
            }
    gLoadedVehicles_4083.Add((short)model);
    return true;
}

// doubly linked list with a free list (nodes: item +0, next +4, prev +8): head +0, tail +0xc,
// free head +0x18, free tail +0x24
struct CLinkNode_408 {
    void* item;          // +0x0
    CLinkNode_408* next; // +0x4
    CLinkNode_408* prev; // +0x8
    void Remove() { prev->next = next; next->prev = prev; }
    void Insert(CLinkNode_408* n) { n->prev = prev; prev->next = n; n->next = this; prev = n; }
};
struct CLinkList_408 {
    CLinkNode_408 head, tail, freeHead, freeTail;
    CLinkNode_408* Insert(void* const& item);
};
// takes a free node, puts item in it and links it in after the head (0 if none is free)
// 0x408540
CLinkNode_408* CLinkList_408::Insert(void* const& item) {
    CLinkNode_408* n = freeHead.prev;
    if (n != &freeTail) {
        n->item = item;
        n->Remove();
        head.Insert(n);
        return n;
    }
    return 0;
}

// the dictionary of a txd slot (sic: a free slot reads address 0)
// 0x4086a0
void* GetTxdOfSlot_4086a0(int slot) {
    CTxdDef_408* s = (gTxdPool_408->flags[slot] & 0x80) ? 0 : &gTxdPool_408->objects[slot];
    return s->txd;
}

// a txd's parent slot (a free slot reads through NULL, sic)
// 0x4086d0
int GetTxdParent_4086d0(int slot) {
    CTxdDef_408* d = (gTxdPool_408->flags[slot] & 0x80) ? 0 : &gTxdPool_408->objects[slot];
    return d->parent;
}

// clears the image list and opens MODELS\GTA3.IMG and MODELS\GTA_INT.IMG
// 0x408720
void Func_408720() {
    for (int i = 0; i < 8; i++) {
        gImgs_95c4d0[i].name[0] = 0;
        gImgs_95c4d0[i].handle = 0;
    }
    g_95c4a0_408 = AddImage_408720("MODELS\\GTA3.IMG");
    g_95c49c_408 = AddImage_408720("MODELS\\GTA_INT.IMG");
}

extern CStreamingInfo_407 gStreamingInfo_408[26316]; // 0x95c8a0
extern CStreamingInfo_407* gLoadedList_95c848;     // 0x95c848: head of the loaded list
extern CStreamingInfo_407* gRequestedList_95c840;  // 0x95c840: head of the requested list
extern int gNumPriorityRequests_95c78c;            // 0x95c78c
extern int gNumRequests_95c89c;                    // 0x95c89c
struct CModelVirt_408 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual char GetModelType(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual int GetAnimFileIndex(); }; // slots 4 (+0x10) and 14 (+0x38)
extern CModelVirt_408* gModelInfos_408[20000];     // 0xb12818
struct CEntityV_408 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6();
    virtual void CreateRwObject(); // +0x1c
};
struct CPtrNode_408 {
    CEntityV_408* item;
    CPtrNode_408* next;
};
extern CPtrNode_408* gSectors_408[120 * 120][2];      // 0xc103f0
extern CPtrNode_408* gRepeatSectors_408[16 * 16][3];  // 0xc2c5f0
extern int gCurrArea_408;                             // 0xbffbe4
static void Instance_408(CPtrNode_408* n) {
    for (; n; n = n->next) {
        char* e = (char*)n->item;
        if (((unsigned char)e[0x2f] == gCurrArea_408 || (unsigned char)e[0x2f] == 0xd) && !*(int*)(e + 0x18))
            n->item->CreateRwObject();
    }
}
// rw objects for the loaded entities of this area in the streaming square around pos
// 0x408890
void InstanceLoadedModels_408890(float* pos) {
    float r = gCurrArea_408 ? 40.0f : 80.0f;
    float x = pos[0], y = pos[1];
    int x0 = (int)(float)floor((float)((x - r) / 50.0 + 60.0));
    if (x0 < 0) x0 = 0;
    int y0 = (int)(float)floor((float)((y - r) / 50.0 + 60.0));
    if (y0 < 0) y0 = 0;
    int x1 = (int)(float)floor((float)((x + r) / 50.0 + 60.0));
    if (x1 > 0x76) x1 = 0x77;
    int y1 = (int)(float)floor((float)((r + y) / 50.0 + 60.0));
    if (y1 > 0x76) y1 = 0x77;
    for (int j = y0; j <= y1; j++)
        for (int i = x0; i <= x1; i++) {
            int sx = i < 0 ? 0 : i > 0x76 ? 0x77 : i;
            int sy = j < 0 ? 0 : j > 0x76 ? 0x77 : j;
            int s = sx + sy * 120;
            Instance_408(gSectors_408[s][0]);
            Instance_408(gRepeatSectors_408[(i & 0xf) + (j & 0xf) * 0x10][2]);
            Instance_408(gSectors_408[s][1]);
        }
}

// requests a model id (model, txd, col, ipl, ...): flag 0x10 = priority; a not-loaded one goes on the
// requested list with its txd / anim block, a loaded one moves to the front of the loaded list
// 0x408b00
void RequestModel_408b00(int id, int flags) {
    CStreamingInfo_407& s = gStreamingInfo_408[id];
    if (s.loadState == 2) {
        if ((flags & 0x10) && !(s.flags & 0x10)) {
            gNumPriorityRequests_95c78c++;
            s.flags |= 0x10;
        }
    } else if (s.loadState)
        flags &= ~0x10;
    s.flags |= (unsigned char)flags;
    switch (s.loadState) {
    case 1:
        if (s.next != -1) {
            gStreamingInfoBase_9dd090[s.next].prev = s.prev;
            gStreamingInfoBase_9dd090[s.prev].next = s.next;
            s.next = -1;
            s.prev = -1;
            if ((id >= 20000 || (gModelInfos_408[id]->GetModelType() != 7 &&
                                 gModelInfos_408[id]->GetModelType() != 6)) &&
                !(s.flags & 6)) {
                s.AddToList(gLoadedList_95c848);
                return;
            }
        }
        return;
    case 2:
    case 3:
    case 4:
        return;
    case 0:
        if (id < 20000) {
            CModelVirt_408* m = gModelInfos_408[id];
            RequestTxd_4072a0(*(short*)((char*)m + 0xa), flags);
            int anim = m->GetAnimFileIndex();
            if (anim != -1)
                RequestAnim_4072c0(anim, 8);
        } else if (id < 25000) {
            int parent = GetTxdParent_4086d0(id - 20000);
            if (parent != -1)
                RequestTxd_4072a0(parent, flags);
        }
        s.AddToList(gRequestedList_95c840);
        gNumRequests_95c89c++;
        if (flags & 0x10)
            gNumPriorityRequests_95c78c++;
        break;
    }
    s.flags = 0;
    s.flags |= (unsigned char)flags;
    s.loadState = 2;
}

struct CModelVirt2_408 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual char GetModelType(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void DeleteRwObject(); }; // slots 4 (+0x10), 8 (+0x20)
extern int  gNumPedModels_95c79c;     // 0x95c79c
extern int  gPedModelSlots_95c7e8[8]; // 0x95c7e8
extern int  gMemoryUsed_95c898;       // 0x95c898
void RemoveCarModel_4083f0(int id);   // 0x4083f0
void RemoveTxd_7664d0(int slot);      // 0x7664d0
void RemoveCol_41b4c0(int slot);      // 0x41b4c0
void RemoveIpl_404c00(int slot);      // 0x404c00
void RemoveNodes_4509e0(int area);    // 0x4509e0
void RemoveAnimBlock_4de0d0(int block); // 0x4de0d0
void RemoveScript_4760e0(int script); // 0x4760e0
void Func_761230();                   // 0x761230
// unloads a model id (whatever it is), takes it off the lists and channels
// 0x408cd0
void RemoveModel_408cd0(int id) {
    CStreamingInfo_407& s = gStreamingInfo_408[id];
    if (!s.loadState)
        return;
    if (s.loadState == 1) {
        if (id < 20000) {
            CModelVirt2_408* m = (CModelVirt2_408*)gModelInfos_408[id];
            m->DeleteRwObject();
            if (m->GetModelType() == 7)
                for (int i = 0; i < 8; i++)
                    if (gPedModelSlots_95c7e8[i] == id) {
                        gNumPedModels_95c79c--;
                        gPedModelSlots_95c7e8[i] = -1;
                    }
            if (m->GetModelType() == 6)
                RemoveCarModel_4083f0(id);
        } else if (id < 25000)
            RemoveTxd_7664d0(id - 20000);
        else if (id < 0x62a7)
            RemoveCol_41b4c0(id - 25000);
        else if (id < 0x63a7)
            RemoveIpl_404c00(id - 0x62a7);
        else if (id < 0x63e7)
            RemoveNodes_4509e0(id - 0x63a7);
        else if (id < 0x649b)
            RemoveAnimBlock_4de0d0(id - 0x63e7);
        else if (id > 0x6675)
            RemoveScript_4760e0(id - 0x6676);
        gMemoryUsed_95c898 -= s.cdSize * 0x800;
    }
    if (s.next == -1) {
        if (s.loadState == 3)
            for (int i = 0; i < 16; i++)
                for (int ch = 0; ch < 2; ch++)
                    if (gChannels_95c650[ch].modelIds[i] == id)
                        gChannels_95c650[ch].modelIds[i] = -1;
    } else {
        if (s.loadState == 2) {
            gNumRequests_95c89c--;
            if (s.flags & 0x10) {
                s.flags &= 0xef;
                gNumPriorityRequests_95c78c--;
            }
        }
        gStreamingInfoBase_9dd090[s.next].prev = s.prev;
        gStreamingInfoBase_9dd090[s.prev].next = s.next;
        s.next = -1;
        s.prev = -1;
    }
    if (s.loadState == 4) {
        if (id < 20000)
            Func_761230();
        else if (id < 25000)
            RemoveTxd_7664d0(id - 20000);
        else if (id < 0x62a7)
            RemoveCol_41b4c0(id - 25000);
        else if (id < 0x63a7)
            RemoveIpl_404c00(id - 0x62a7);
        else if (id > 0x63e6 && id < 0x649b)
            RemoveAnimBlock_4de0d0(id - 0x63e7);
        else if (id > 0x6675)
            RemoveScript_4760e0(id - 0x6676);
    }
    s.loadState = 0;
}

extern char g_bd6f3e_409;  // 0xbd6f3e
extern char g_95c93c_409;  // 0x95c93c: load state of anim block 0 (ped.ifp, id 0x63e7)
struct RwMemory_409 { void* start; unsigned length; };
void* RwStreamInitialize_409(void* stream, int owns, int type, int access, void* data); // 0x821020 (RenderWare)
int   RwStreamClose_409(void* s, void* data);              // 0x821630 (RenderWare)
bool  FinishLoadClumpFile_547500(void* stream, int id);    // 0x547500
bool  AddToLoadedVehiclesList_408300(int id);              // 0x408300
void  Func_4ceba0();                                       // 0x4ceba0
void  RemoveTxdRef_7660d0(int slot);                       // 0x7660d0
void  AddTxdRef(int slot);                                 // 0x766060
void  SetCurrentTxd(int slot);                             // 0x766020
void  RemoveAnimBlockRef_4de180(int block);                // 0x4de180
bool  FinishLoadTxd_766480(int slot, void* stream);        // 0x766480
extern char g_95c4a4_409[];                                // 0x95c4a4: the memory RwStream
// the second half of a model too big for one channel buffer (load state 4)
// 0x409050
bool FinishLoadingLargeFile_409050(char* buf, int id) {
    CStreamingInfo_407& s = gStreamingInfo_408[id];
    if (s.loadState != 4) {
        if (id < 20000)
            Func_4ceba0();
        return false;
    }
    RwMemory_409 mem;
    mem.start = buf;
    mem.length = s.cdSize << 0xb;
    SetLastError(0);
    void* st = RwStreamInitialize_409(g_95c4a4_409, 0, 3, 1, &mem);
    bool ok;
    if (id < 20000) {
        CModelVirt_408* m = gModelInfos_408[id];
        short txd = *(short*)((char*)m + 0xa);
        SetCurrentTxd(txd);
        ok = false;
        if (FinishLoadClumpFile_547500(st, id))
            ok = AddToLoadedVehiclesList_408300(id);
        Func_4ceba0();
        RemoveTxdRef_7660d0(txd);
        if (m->GetAnimFileIndex() != -1)
            RemoveAnimBlockRef_4de180(m->GetAnimFileIndex());
    } else if (id < 25000) {
        AddTxdRef(id - 20000);
        ok = FinishLoadTxd_766480(id - 20000, st);
        RemoveTxdRef_7660d0(id - 20000);
    } else
        ok = (char)(id >> 24) != 0; // sic: the byte the original leaves in the flag
    RwStreamClose_409(st, &mem);
    gMemoryUsed_95c898 += s.cdSize * 0x800;
    s.loadState = 1;
    if (!ok) {
        RemoveModel_408cd0(id);
        RequestModel_408b00(id, s.flags);
        return false;
    }
    return true;
}

// the next requested model to read: the first one at or after pos on the disc (else the lowest),
// once its txd / anim block / txd parent are loaded (those get requested instead); with
// onlyPriority only priority requests count (all of them when none is left)
// 0x4091c0
int GetNextFileOnCd_4091c0(unsigned pos, bool onlyPriority) {
    unsigned best = 0xffffffff, lowest = 0xffffffff;
    int bestId = -1, lowestId = -1;
    CStreamingInfo_407* s = NextInList_407(gRequestedListHead_407);
    if (s != gRequestedListTail_407) {
        do {
            int id = (int)(s - gStreamingInfoBase_9dd090);
            CStreamingInfo_407* nx = NextInList_407(s);
            if (!onlyPriority || !gNumPriorityRequests_95c78c || (s->flags & 0x10)) {
                if (id < 20000) {
                    int txd = *(short*)((char*)gModelInfos_408[id] + 0xa);
                    unsigned char st = gStreamingInfo_408[txd + 20000].loadState;
                    if (st != 1 && st != 3) {
                        RequestModel_408b00(txd + 20000, gStreamingInfo_408[id].flags);
                        s = nx;
                        continue;
                    }
                    int anim = gModelInfos_408[id]->GetAnimFileIndex();
                    if (anim != -1) {
                        st = gStreamingInfo_408[anim + 0x63e7].loadState;
                        if (st != 1 && st != 3) {
                            RequestModel_408b00(anim + 0x63e7, 8);
                            s = nx;
                            continue;
                        }
                    }
                } else if (id < 25000) {
                    int parent = GetTxdParent_4086d0(id - 20000);
                    if (parent != -1) {
                        parent += 20000;
                        unsigned char st = gStreamingInfo_408[parent].loadState;
                        if (st != 1 && st != 3) {
                            RequestModel_408b00(parent, 8);
                            s = nx;
                            continue;
                        }
                    }
                } else if ((unsigned)(id - 0x63e7) < 0xb4 && (g_bd6f3e_409 || g_95c93c_409 != 1)) {
                    s = nx;
                    continue;
                }
                CStreamingInfo_407& si = gStreamingInfo_408[id];
                unsigned p = gImgHandles_95c4fc_407[si.img * 0xc] + si.cdOffset;
                if (p < lowest) {
                    lowestId = id;
                    lowest = p;
                }
                if (p < best && pos <= p) {
                    bestId = id;
                    best = p;
                }
            }
            s = nx;
        } while (s != gRequestedListTail_407);
        if (bestId != -1)
            return bestId;
    }
    if (lowestId == -1 && gNumPriorityRequests_95c78c) {
        gNumPriorityRequests_95c78c = 0;
        return GetNextFileOnCd_4091c0(pos, false);
    }
    return lowestId;
}

struct CEntityV_409 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7();
    virtual void DeleteRwObject(); // +0x20
};
struct CPtrNode_409 {
    CEntityV_409* item;
    CPtrNode_409* next;
};
extern CPtrNode_409* gSectors_c103f0[120 * 120][2];       // 0xc103f0: buildings, dummies
extern CPtrNode_409* gRepeatSectors_c2c5f8[16 * 16][3];   // 0xc2c5f8
static void DeleteRwObjects_409(CPtrNode_409* n) {
    while (n) {
        CEntityV_409* e = n->item;
        n = n->next;
        if (!(*(unsigned*)((char*)e + 0x1c) & 0x2400))
            e->DeleteRwObject();
    }
}
// every streamed entity of the world drops its rw object (not flagged 0x2400: kept / big buildings)
// 0x409450
void DeleteAllRwObjects_409450() {
    for (int y = 0; y < 120; y++)
        for (int x = 0; x < 120; x++) {
            int cx = x < 0 ? 0 : x > 0x76 ? 0x77 : x;
            int cy = y < 0 ? 0 : y > 0x76 ? 0x77 : y;
            DeleteRwObjects_409(gSectors_c103f0[cy + cx * 120][0]);
            DeleteRwObjects_409(gRepeatSectors_c2c5f8[(x & 0xf) * 0x10 + (y & 0xf)][0]);
            DeleteRwObjects_409(gSectors_c103f0[cy + cx * 120][1]);
        }
}
struct CPool_409 {
    char* objects;
    signed char* flags;
    int size;
};
extern CPool_409* gDummyPool_c018b0;   // 0xc018b0 (0x38 per dummy)
extern char* gCamera_bfcd9c;           // 0xbfcd9c (+0x84: the streaming area)
bool IsEntityInRange_409(char* e, float* pos, float range); // 0x56b070
void RequestModel_409(int id, int flags);               // 0x408b00
// requests the models of dummies flagged 0x100 that are in range of pos
// 0x4097e0
void RequestDummyModelsNear_4097e0(float* pos) {
    CPool_409* p = gDummyPool_c018b0;
    float range = *(float*)(gCamera_bfcd9c + 0x84);
    for (int i = p->size; i;) {
        i--;
        char* d = p->objects + i * 0x38;
        if (!(p->flags[i] & 0x80) && d && (*(unsigned*)(d + 0x1c) & 0x100) && IsEntityInRange_409(d, pos, range))
            RequestModel_409(*(short*)(d + 0x22), 0);
    }
}

extern CLinkList_408 gRwObjectList_9dd0b8; // 0x9dd0b8: entities with a RW object
struct CEntityV_409a {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void DeleteRwObject(); // +0x20
};
// links an entity with a RW object into the list (entity types 2 and 3 are not kept); when the
// list is full, the RW object of the oldest entity without flags 0x2400 is deleted first
// 0x409a30
CLinkNode_408* AddEntity_409a30(void* e) {
    char t = *((char*)e + 0x36) & 7;
    if (t == 3 || t == 2)
        return 0;
    CLinkNode_408* n = gRwObjectList_9dd0b8.freeHead.prev;
    if (n == &gRwObjectList_9dd0b8.freeTail) {
        CLinkNode_408* l;
        for (l = gRwObjectList_9dd0b8.tail.next; l != &gRwObjectList_9dd0b8.head; l = l->next)
            if (!(*(unsigned*)((char*)l->item + 0x1c) & 0x2400))
                break;
        if (l != &gRwObjectList_9dd0b8.head)
            ((CEntityV_409a*)l->item)->DeleteRwObject();
        return gRwObjectList_9dd0b8.Insert(e);
    }
    n->item = e;
    n->Remove();
    gRwObjectList_9dd0b8.head.Insert(n);
    return n;
}

// is the txd still needed by a requested (or channel-loading) model or txd?
// 0x409ef0
bool IsTxdUsedByRequests_409ef0(int txd) {
    for (CStreamingInfo_407* s = NextInList_407(gRequestedListHead_407); s != gRequestedListTail_407;
         s = NextInList_407(s)) {
        int id = (int)(s - gStreamingInfoBase_9dd090);
        if (id < 20000) {
            if (*(short*)((char*)gModelInfos_408[id] + 0xa) == txd)
                return true;
        } else if (id < 25000) {
            if (GetTxdParent_4086d0(id - 20000) == txd)
                return true;
        }
    }
    for (int i = 0; i < 16; i++) {
        unsigned rel = (unsigned)(i - 20000); // sic: the original compares the loop index, not the id
        for (int ch = 0; ch < 2; ch++) {
            int id = gChannels_95c650[ch].modelIds[i];
            if (id == -1)
                continue;
            int t;
            if (id < 20000)
                t = *(short*)((char*)gModelInfos_408[id] + 0xa);
            else if (rel > 4999)
                continue;
            else
                t = GetTxdParent_4086d0(id - 20000);
            if (t == txd)
                return true;
        }
    }
    return false;
}

struct RwChunkHeader_40d { int type, length, version, buildNum, isComplex; };
struct CModelVirt3_40d { virtual void v0(); virtual char* AsAtomic(); virtual void v2(); virtual void v3();
    virtual char GetModelType(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual int GetRwModelType(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual int GetAnimFileIndex(); }; // slots 1, 4, 9 (+0x24), 14 (+0x38)
int   RwStreamReadChunkHeaderInfo_821da0(void* s, RwChunkHeader_40d* h); // 0x821da0 (RenderWare)
void* RtDictSchemaStreamReadDict_803a50(void* schema, void* stream);     // 0x803a50 (RenderWare)
void  RtDictSchemaSetCurrentDict_803700(void* schema, void* dict);       // 0x803700 (RenderWare)
void  RtDictDestroy_803940(void* dict);                                  // 0x803940 (RenderWare)
extern char gUVAnimSchema_956690[];                                       // 0x956690
bool  LoadAtomicFromStream_547280(void* stream, int id);  // 0x547280
bool  LoadClumpFromStream_547360(void* stream, int id);   // 0x547360
void  AddAnimBlockRef_4de140(int block);                  // 0x4de140
void* GetTxdOfSlot_4086a0(int slot);                    // 0x4086a0
bool  LoadTxd_766410(int slot, void* stream);             // 0x766410 (platform/unit_70a21d.cpp)
bool  StartLoadTxd_765f80(int slot, void* stream);        // 0x765f80
bool  LoadCol_41b460(int slot, char* buf, int size);      // 0x41b460
bool  LoadIpl_406140(int slot, char* buf, int size);      // 0x406140
void  LoadNodes_456780(void* stream, int area);           // 0x456780
void  LoadAnimFile_4dea80(void* stream, bool a, int b);   // 0x4dea80
void  Func_4dde40();                                      // 0x4dde40
void  LoadCarRecording_45ef00(void* stream, int id, int size); // 0x45ef00
void  LoadStreamedScript_476040(void* stream, int id);    // 0x476040
extern char gAnimBlockLoaded_bd4ba0[][0x20];              // 0xbd4ba0: +0 of each 0x20-byte anim block (+0x10 of the record)
// the model may be removed again: off the "keep" flag (2); already loaded ones go back on the
// loaded list, others are removed unless still wanted (8)
// 0x40a060
void SetModelIsDeletable_40a060(int id) {
    CStreamingInfo_407& s = gStreamingInfo_408[id];
    s.flags &= 0xfd;
    if (s.flags & 4)
        return;
    if (s.loadState == 1) {
        if (s.next == -1)
            s.AddToList(gLoadedList_95c848);
    } else if (!(s.flags & 8))
        RemoveModel_408cd0(id);
}



extern char* gModelInfos_40a[20000]; // 0xb12818
// the same for the model's txd
// 0x40a0c0
void SetModelTxdIsDeletable_40a0c0(int id) {
    int t = *(short*)(gModelInfos_40a[id] + 10) + 20000;
    CStreamingInfo_407& s = gStreamingInfo_408[t];
    s.flags &= 0xfd;
    if (s.flags & 4)
        return;
    if (s.loadState == 1) {
        if (s.next == -1)
            s.AddToList(gLoadedList_95c848);
    } else if (!(s.flags & 8))
        RemoveModel_408cd0(t);
}

struct CDirectory_40a {
    bool FindItem(const char* name, unsigned* offset, unsigned* size); // 0x541db0
};
extern CDirectory_40a* gStreamingDir_95c4c8;   // 0x95c4c8
struct CModelInfoS_40a {
    void ClearTexDictionary();               // 0x4ceb60
    void SetTexDictionary(const char* name); // 0x4ceb30
};
struct CPedS_40a {
    bool IsPlayer();                         // 0x5fb9a0
    bool CanBeDeleted();                     // 0x5fb220
};
struct CObjectS_40a {
    bool CanBeDeleted();                     // 0x5b6000
};
struct CObjectV_40a {
    virtual void DeletingDtor(unsigned flags);
};
struct CPool_40a {
    char* objects;
    signed char* flags;
    int size;
};
extern CPool_40a* gPedPool_40a;              // 0xc018a8
extern CPool_40a* gObjectPool_40a;           // 0xc018b4
struct CTxdPool_40a {
    char* objects;
    signed char* flags;
};
extern CTxdPool_40a* gTxdPool_40a;           // 0xd14018
extern char gStreamingInfo_40a[][0x14];      // 0x95c8a0
unsigned HashKey_40a(const char* s);          // 0x54d090
void RemovePed_40a(char* ped);               // 0x48b780
void WorldRemove_40a(void* e);               // 0x57c480
void WorldRemoveReferencesToDeletedObject_40a(void* e); // 0x57e7e0
void AddTxdRef_40a(int slot);                // 0x766060
void RemoveTxdRef_40a(int slot);             // 0x7660d0
int  FindTxdSlot_40a(const char* name);      // 0x765ea0
char* RequestModel_40a(int id, int flags);   // 0x408b00
void  RemoveModel_40a(int id);               // 0x408cd0
// a special model (player / cutscene peds, objects) streamed from its own cd image entry under the
// given name: users of the old model removed, the txd of that name (or "generic") used
// 0x40a1a0
char* RequestSpecialModel_40a1a0(int id, const char* name, int flags) {
    char* mi = gModelInfos_40a[id];
    unsigned key = *(unsigned*)(mi + 4);
    char* si = gStreamingInfo_40a[id];
    if (HashKey_40a(name) == key && *(int*)(si + 0xc)) {
        RequestModel_40a(id, flags);
        si[6] |= 0x80;
        return si + 6;
    }
    if (*(short*)(mi + 8) > 0) {
        for (int i = gPedPool_40a->size; i;) {
            i--;
            if (*(short*)(mi + 8) < 1)
                break;
            char* p = gPedPool_40a->objects + i * 0x7c4;
            if (!(gPedPool_40a->flags[i] & 0x80) && p && *(short*)(p + 0x22) == id && !((CPedS_40a*)p)->IsPlayer()
                && ((CPedS_40a*)p)->CanBeDeleted())
                RemovePed_40a(p);
        }
        for (int i = gObjectPool_40a->size; i;) {
            i--;
            if (*(short*)(mi + 8) < 1)
                break;
            char* o = gObjectPool_40a->objects + i * 0x19c;
            if (!(gObjectPool_40a->flags[i] & 0x80) && o && *(short*)(o + 0x22) == id
                && ((CObjectS_40a*)o)->CanBeDeleted()) {
                WorldRemove_40a(o);
                WorldRemoveReferencesToDeletedObject_40a(o);
                ((CObjectV_40a*)o)->DeletingDtor(1);
            }
        }
    }
    unsigned oldKey = *(unsigned*)(mi + 4);
    *(unsigned*)(mi + 4) = HashKey_40a(name);
    char* other = 0;
    for (int i = 0; i < 20000; i++) {
        char* m = gModelInfos_40a[i];
        if (m && *(unsigned*)(m + 4) == oldKey)
            other = m;
    }
    int txd;
    if (other && (txd = *(short*)(other + 10)) != -1
        && *(int*)(!(gTxdPool_40a->flags[txd] & 0x80) ? gTxdPool_40a->objects + txd * 0xc : 0)) {
        AddTxdRef_40a(txd);
        RemoveModel_40a(id);
        RemoveTxdRef_40a(txd);
    } else
        RemoveModel_40a(id);
    unsigned offset, size;
    gStreamingDir_95c4c8->FindItem(name, &offset, &size);
    ((CModelInfoS_40a*)mi)->ClearTexDictionary();
    ((CModelInfoS_40a*)mi)->SetTexDictionary(FindTxdSlot_40a(name) == -1 ? "generic" : name);
    *(unsigned*)(si + 8) = offset & 0xffffff;
    *(unsigned*)(si + 0xc) = size;
    si[7] = (char)(offset >> 24);
    *(unsigned short*)(si + 4) = 0xffff;
    char* r = RequestModel_40a(id, flags);
    si[6] |= 0x80;
    return r;
}

// 0x40a5b0
void Func_40a5b0() {
    RequestModel_408b00(0x15a, 2);
    RequestModel_408b00(0x14e, 2);
    RequestModel_408b00(0x159, 2);
}

extern int gCopCars_914080[5];   // 0x914080
extern int gCopPeds_914094[5];   // 0x914094
extern int g_bffbe4_40a;         // 0xbffbe4
extern char g_9dd09a_40a;        // 0x9dd09a
extern char g_9dd09b_40a;        // 0x9dd09b
extern unsigned g_9dd09c_40a;    // 0x9dd09c
extern unsigned gTimeInMs_40a;   // 0xc0fd74
char* FindPlayerPed_40a(int i);  // 0x560f00
// keeps the cop ped and car of the level loaded (with wanted level <= 2 the level switches to the
// country-cop set 4 now and then), the other levels' ones may go
// 0x40a5e0
void StreamCopModels_40a5e0(int level) {
    if (g_bffbe4_40a)
        return;
    if (!FindPlayerPed_40a(-1) || *(int*)(FindPlayerPed_40a(-1) + 0x2c) > 2 || !level || g_9dd09b_40a)
        g_9dd09a_40a = 0;
    else {
        unsigned t = gTimeInMs_40a;
        if (g_9dd09c_40a < gTimeInMs_40a) {
            g_9dd09a_40a = !g_9dd09a_40a;
            g_9dd09c_40a = RandomRange_407320(30000, 50000) + t;
        }
        if (g_9dd09a_40a)
            level = 4;
    }
    if (gStreamingInfo_408[gCopPeds_914094[level]].loadState == 1 &&
        gStreamingInfo_408[gCopCars_914080[level]].loadState == 1) {
        for (int i = 0; i < 4; i++) {
            if (i == level)
                continue;
            if (level != 4) {
                SetModelIsDeletable_40a060(gCopPeds_914094[i]);
                SetModelTxdIsDeletable_40a0c0(gCopPeds_914094[i]);
            }
            SetModelIsDeletable_40a060(gCopCars_914080[i]);
            SetModelTxdIsDeletable_40a0c0(gCopCars_914080[i]);
        }
    }
    RequestModel_408b00(gCopPeds_914094[level], 2);
    RequestModel_408b00(gCopCars_914080[level], 2);
}

struct CEntityV_40d {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6();
    virtual void CreateRwObject(); // +0x1c
};
struct CModelInfoT_40d {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual unsigned char* GetTimeInfo(); // +0x14
};
struct CPtrNode_40d {
    char* item;
    CPtrNode_40d* next;
};
extern unsigned short gScanCode_c100c0;      // 0xc100c0
extern char gStreamingLoaded_95c8b0[][0x14]; // 0x95c8b0: load state (1 = loaded) per model
extern CModelInfoT_40d* gModelInfos_40d[];   // 0xb12818
extern int gCurrArea_40d;                    // 0xbffbe4
extern float gLodMultiplier_40d;             // 0xbfc538
bool GetIsTimeInRange_40d(unsigned char on, unsigned char off); // 0x53aff0
void RequestModel_40d(int id, int flags);    // 0x408b00
// an entity of a sector list wanted now (not yet loaded, streamed, this area, visible at this hour)
static CModelInfoT_40d* WantedModel_40d(char* e) {
    if (*(unsigned short*)(e + 0x2c) == gScanCode_c100c0)
        return 0;
    *(short*)(e + 0x2c) = gScanCode_c100c0;
    unsigned f = *(unsigned*)(e + 0x1c);
    if (gStreamingLoaded_95c8b0[*(short*)(e + 0x22)][0] == 1 || (f & 0x400)
        || ((unsigned char)e[0x2f] != gCurrArea_40d && (unsigned char)e[0x2f] != 0xd) || (f & 0x80000)
        || !((char)f < 0))
        return 0;
    CModelInfoT_40d* mi = gModelInfos_40d[*(short*)(e + 0x22)];
    unsigned char* t = mi->GetTimeInfo();
    if (t && !GetIsTimeInRange_40d(t[0], t[1]))
        return 0;
    return mi;
}
static void RequestEntityModel_40d(char* e, CModelInfoT_40d* mi, int flags) {
    if (*(int*)((char*)mi + 0x1c) && !*(int*)(e + 0x18))
        ((CEntityV_40d*)e)->CreateRwObject();
    RequestModel_40d(*(short*)(e + 0x22), flags);
}
// the entities of a sector list inside the rect and within their lod distance (at most radius) of
// (x, y): their models requested
// 0x40d470
void ProcessEntitiesInSectorList_40d470(CPtrNode_40d** list, float x, float y, float minX, float minY,
                                        float maxX, float maxY, float radius, int flags) {
    for (CPtrNode_40d* n = *list; n;) {
        char* e = n->item;
        n = n->next;
        CModelInfoT_40d* mi = WantedModel_40d(e);
        if (!mi)
            continue;
        float lod = *(float*)((char*)mi + 0x18) * gLodMultiplier_40d;
        float d2max = lod * lod;
        if (radius * radius < d2max)
            d2max = radius * radius;
        float* p = *(char**)(e + 0x14) ? (float*)(*(char**)(e + 0x14) + 0x30) : (float*)(e + 4);
        if (minX < p[0] && p[0] < maxX && minY < p[1] && p[1] < maxY
            && (x - p[0]) * (x - p[0]) + (y - p[1]) * (y - p[1]) < d2max)
            RequestEntityModel_40d(e, mi, flags);
    }
}
// the same for every entity of the list
// 0x40d660
void ProcessAllEntitiesInSectorList_40d660(CPtrNode_40d** list, int flags) {
    for (CPtrNode_40d* n = *list; n;) {
        char* e = n->item;
        n = n->next;
        CModelInfoT_40d* mi = WantedModel_40d(e);
        if (mi)
            RequestEntityModel_40d(e, mi, flags);
    }
}

// turns a read buffer into the model / txd / col / ipl / nodes / anim / carrec / script it holds
// 0x40d890
bool ConvertBufferToObject_40d890(char* buf, int id) {
    CStreamingInfo_407& s = gStreamingInfo_408[id];
    int size = s.cdSize << 0xb;
    RwMemory_409 mem;
    mem.start = buf;
    mem.length = size;
    void* st = RwStreamInitialize_409(g_95c4a4_409, 0, 3, 1, &mem);
    CModelVirt3_40d* m = 0;
    bool ok;
    if (id < 20000) {
        m = (CModelVirt3_40d*)gModelInfos_408[id];
        int anim = m->GetAnimFileIndex();
        short txd = *(short*)((char*)m + 0xa);
        CTxdDef_408* d = (gTxdPool_408->flags[txd] & 0x80) ? 0 : &gTxdPool_408->objects[txd];
        if (!d->txd || (anim != -1 && !gAnimBlockLoaded_bd4ba0[anim][0]))
            goto fail_rerequest;
        AddTxdRef(txd);
        if (anim != -1)
            AddAnimBlockRef_4de140(anim);
        SetCurrentTxd(*(short*)((char*)m + 0xa));
        if (m->GetRwModelType() == 1) {
            void* dict = 0;
            RwChunkHeader_40d h;
            RwStreamReadChunkHeaderInfo_821da0(st, &h);
            if (h.type == 0x2b) {
                dict = RtDictSchemaStreamReadDict_803a50(gUVAnimSchema_956690, st);
                RtDictSchemaSetCurrentDict_803700(gUVAnimSchema_956690, dict);
            }
            RwStreamClose_409(st, &mem);
            st = RwStreamInitialize_409(g_95c4a4_409, 0, 3, 1, &mem);
            ok = LoadAtomicFromStream_547280(st, id);
            if (dict)
                RtDictDestroy_803940(dict);
        } else {
            m->GetModelType();
            ok = LoadClumpFromStream_547360(st, id);
        }
        if (s.loadState != 4) {
            RemoveTxdRef_7660d0(*(short*)((char*)m + 0xa));
            if (anim != -1)
                RemoveAnimBlockRef_4de180(anim);
            if (!ok)
                goto fail_rerequest;
            if (m->GetModelType() == 6)
                ok = AddToLoadedVehiclesList_408300(id);
        }
        if (!ok)
            goto fail_rerequest;
    } else if (id < 25000) {
        int slot = id - 20000;
        int parent = GetTxdParent_4086d0(slot);
        if (parent != -1 && !GetTxdOfSlot_4086a0(parent))
            goto fail_rerequest;
        if (!(s.flags & 0xe) && !IsTxdUsedByRequests_409ef0(slot)) {
            RemoveModel_408cd0(id);
            RwStreamClose_409(st, &mem);
            return false;
        }
        if (!gLoadingBigModel_95c4cc)
            ok = LoadTxd_766410(slot, st);
        else {
            ok = StartLoadTxd_765f80(slot, st);
            if (ok)
                s.loadState = 4;
        }
        if (!ok)
            goto fail_rerequest;
    } else if (id < 0x62a7) {
        if (!LoadCol_41b460(id - 25000, buf, size))
            goto fail_rerequest;
    } else if (id < 0x63a7) {
        if (!LoadIpl_406140(id - 0x62a7, buf, size))
            goto fail_rerequest;
    } else if (id < 0x63e7)
        LoadNodes_456780(st, id - 0x63a7);
    else if (id < 0x649b) {
        if (!(s.flags & 0xe) && !IsAnimBlockUsed_407d70(id - 0x63e7)) {
            RemoveModel_408cd0(id);
            RwStreamClose_409(st, &mem);
            return false;
        }
        LoadAnimFile_4dea80(st, true, 0);
        Func_4dde40();
    } else if (id < 0x6676)
        LoadCarRecording_45ef00(st, id - 0x649b, size);
    else
        LoadStreamedScript_476040(st, id - 0x6676);
    RwStreamClose_409(st, &mem);
    if (id < 20000) {
        if (m->GetModelType() == 6 || m->GetModelType() == 7)
            goto done;
        char* a = m->AsAtomic();
        if (a)
            a[0xc] = -((s.flags & 0x24) != 0);
    } else if (id >= 25000 && (id < 0x63e7 || id > 0x649a) && id < 0x6676)
        goto done;
    if (!(s.flags & 6))
        s.AddToList(gLoadedList_95c848);
done:
    if (s.loadState != 4) {
        s.loadState = 1;
        gMemoryUsed_95c898 += s.cdSize * 0x800;
    }
    return true;
fail_rerequest:
    RemoveModel_408cd0(id);
    RequestModel_408b00(id, s.flags);
    RwStreamClose_409(st, &mem);
    return false;
}

unsigned CdStreamGetLastPosn_4064d0(); // 0x4064d0
extern int  gStreamingBufferSize_95c88c;  // 0x95c88c: half buffer, sectors
extern char g_9dd0a0_40d;                 // 0x9dd0a0
// starts reading the next requested files that follow each other on the disc into the channel's
// buffer (up to 16, at most one ped / vehicle each, nothing bigger than the buffer)
// 0x40dd60
void RequestModelStream_40dd60(int ch) {
    int total = 0, pos = 0;
    unsigned size = 0;
    bool havePed = false, haveCar = false;
    int id = GetNextFileOnCd_4091c0(CdStreamGetLastPosn_4064d0(), true);
    if (id == -1)
        return;
    while (!(gStreamingInfo_408[id].flags & 0xe) &&
           (((unsigned)(id - 20000) < 5000 && !IsTxdUsedByRequests_409ef0(id - 20000)) ||
            ((unsigned)(id - 0x63e7) < 0xb4 && !IsAnimBlockUsed_407d70(id - 0x63e7)))) {
        RemoveModel_408cd0(id);
        if (gStreamingInfo_408[id].cdSize) {
            pos = gImgHandles_95c4fc_407[gStreamingInfo_408[id].img * 0xc] + gStreamingInfo_408[id].cdOffset;
            size = gStreamingInfo_408[id].cdSize;
        }
        id = GetNextFileOnCd_4091c0(pos + size, true);
        if (id == -1)
            return;
    }
    if (gStreamingInfo_408[id].cdSize) {
        pos = gImgHandles_95c4fc_407[gStreamingInfo_408[id].img * 0xc] + gStreamingInfo_408[id].cdOffset;
        size = gStreamingInfo_408[id].cdSize;
    }
    if ((unsigned)gStreamingBufferSize_95c88c < size) {
        if (ch == 1 || gChannels_95c650[1].state)
            return;
        gLoadingBigModel_95c4cc = 1;
    }
    int n = 0;
    for (; n < 0x10; n++) {
        if (id == -1 || gStreamingInfo_408[id].loadState != 2)
            break;
        CStreamingInfo_407& s = gStreamingInfo_408[id];
        if (s.cdSize)
            size = s.cdSize;
        if (gNumPriorityRequests_95c78c && !(s.flags & 0x10))
            break;
        if (id < 20000) {
            CModelVirt_408* m = gModelInfos_408[id];
            if (havePed && m->GetModelType() == 7)
                break;
            if (haveCar && m->GetModelType() == 6)
                break;
            unsigned char ts = gStreamingInfo_408[*(short*)((char*)m + 0xa) + 20000].loadState;
            if (ts != 1 && ts != 3)
                break;
            int anim = m->GetAnimFileIndex();
            if (anim != -1) {
                unsigned char as = gStreamingInfo_408[anim + 0x63e7].loadState;
                if (as != 1 && as != 3)
                    break;
            }
        } else if ((unsigned)(id - 0x63e7) > 0xb3) {
            if (haveCar && size >= 0xc9)
                break;
        } else if (g_bd6f3e_409 || g_95c93c_409 != 1)
            break;
        gChannels_95c650[ch].offsets[n] = total;
        gChannels_95c650[ch].modelIds[n] = id;
        total += size;
        if (gStreamingBufferSize_95c88c < total && n > 0) {
            total -= size;
            break;
        }
        if (id < 20000) {
            if (gModelInfos_408[id]->GetModelType() == 7)
                havePed = true;
            if (gModelInfos_408[id]->GetModelType() == 6)
                haveCar = true;
        } else if (size > 200)
            haveCar = true;
        s.loadState = 3;
        gStreamingInfoBase_9dd090[s.next].prev = s.prev;
        gStreamingInfoBase_9dd090[s.prev].next = s.next;
        s.prev = -1;
        gNumRequests_95c89c--;
        s.next = -1;
        if (s.flags & 0x10) {
            s.flags &= 0xef;
            gNumPriorityRequests_95c78c--;
        }
        id = s.nextOnCd;
    }
    for (int i = n; i < 0x10; i++)
        gChannels_95c650[ch].modelIds[i] = -1;
    ReadSectors(ch, gStreamingBuffers_95c890[ch], pos, total);
    CStreamingChannel_40& c = gChannels_95c650[ch];
    c.state = 1;
    c.counter = 0;
    c.size = total;
    c.sector = pos;
    c.retries = 0;
    if (g_9dd0a0_40d)
        g_9dd0a0_40d = 0;
}

// 0x40e580
void Func_40e580() {
    RequestModel_408b00(7, 2);
    StreamCopModels_40a5e0(1);
}

void ClearScanCodes_40e();                                // 0x57c660
extern CPtrNode_40d* gSectors_40e[120 * 120][2];          // 0xc103f0
extern CPtrNode_40d* gRepeatSectors_40e[16 * 16][3];      // 0xc2c5f0
// requests the models of the world around pos: sectors inside the streaming radius completely,
// those on its rim by distance
// 0x40e5a0
void AddModelsToRequestList_40e5a0(float* pos, int flags) {
    float r = gCurrArea_40d ? 40.0f : 80.0f;
    float minX = pos[0] - r, maxX = pos[0] + r, minY = pos[1] - r, maxY = pos[1] + r;
    int cells = (int)(r / 50.0);
    int cx = (int)(float)floor((float)(pos[0] / 50.0 + 60.0));
    int cy = (int)(float)floor((float)(pos[1] / 50.0 + 60.0));
    int x0 = (int)(float)floor((float)(minX / 50.0 + 60.0));
    if (x0 < 0) x0 = 0;
    int y0 = (int)(float)floor((float)(minY / 50.0 + 60.0));
    if (y0 < 0) y0 = 0;
    int x1 = (int)(float)floor((float)(maxX / 50.0 + 60.0));
    if (x1 > 0x76) x1 = 0x77;
    int y1 = (int)(float)floor((float)(maxY / 50.0 + 60.0));
    if (y1 > 0x76) y1 = 0x77;
    if (gScanCode_c100c0 < 0xffff)
        gScanCode_c100c0++;
    else {
        ClearScanCodes_40e();
        gScanCode_c100c0 = 1;
    }
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++) {
            int sx = x < 0 ? 0 : x > 0x76 ? 0x77 : x;
            int sy = y < 0 ? 0 : y > 0x76 ? 0x77 : y;
            int s = sx + sy * 120, rs = (x & 0xf) + (y & 0xf) * 0x10;
            int dx = x - cx, dy = y - cy, d2 = dx * dx + dy * dy;
            if ((cells - 1) * (cells - 1) < d2) {
                if (d2 <= (cells + 2) * (cells + 2)) {
                    ProcessEntitiesInSectorList_40d470(&gSectors_40e[s][0], pos[0], pos[1], minX, minY, maxX, maxY, r, flags);
                    ProcessEntitiesInSectorList_40d470(&gRepeatSectors_40e[rs][2], pos[0], pos[1], minX, minY, maxX, maxY, r, flags);
                    ProcessEntitiesInSectorList_40d470(&gSectors_40e[s][1], pos[0], pos[1], minX, minY, maxX, maxY, r, flags);
                }
            } else {
                ProcessAllEntitiesInSectorList_40d660(&gSectors_40e[s][0], flags);
                ProcessAllEntitiesInSectorList_40d660(&gRepeatSectors_40e[rs][2], flags);
                ProcessAllEntitiesInSectorList_40d660(&gSectors_40e[s][1], flags);
            }
        }
}

// frees streaming memory until `size` more bytes fit
// 0x40f2e0
void Func_40f2e0(unsigned size) {
    if (gStreamMemUsed_95c898 < gStreamMemAvail_914074 - size)
        return;
    do {
        if (!Func_40e1a0(0x20)) {
            Func_40e940(gStreamMemAvail_914074 - size);
            return;
        }
    } while (gStreamMemUsed_95c898 >= gStreamMemAvail_914074 - size);
}

struct CIdList_40f {
    int Count(); // 0x62f660
};
extern CIdList_40f gLoadedVehicles_95c80c; // 0x95c80c
extern int gDesiredVehicles_914078;        // 0x914078
bool RemoveLoadedVehicle_40d220();         // 0x40d220
int  GetTxdNumRefs_766100(int slot);       // 0x766100
void RemoveTxdAndModels_40d380(int slot);  // 0x40d380
void MakeSpaceFor_40f2e0(unsigned bytes);  // 0x40f2e0
extern int gChannelPendingIds_95c6e8[16];  // 0x95c6e8 (unused here)
// finishes a channel's read: converts each file of the buffer (vehicles beyond the wanted number are
// dropped again), or the second half of a large file; on a read error the channel goes to state 3
// 0x40f330
bool ProcessLoadingChannel_40f330(int ch) {
    CStreamingChannel_40& c = gChannels_95c650[ch];
    unsigned st = CdStreamGetStatus_406460(ch);
    if (st == 0) {
        int state = c.state;
        c.state = 0;
        if (state == 2) {
            FinishLoadingLargeFile_409050(gStreamingBuffers_95c890[ch] + c.offsets[0] * 0x800, c.modelIds[0]);
            c.modelIds[0] = -1;
        } else {
            for (int i = 0; i < 0x10; i++) {
                int id = c.modelIds[i];
                if (id == -1)
                    continue;
                int size = gStreamingInfo_408[id].cdSize;
                if (id < 20000 && gModelInfos_408[id]->GetModelType() == 6 &&
                    gLoadedVehicles_95c80c.Count() >= gDesiredVehicles_914078 && !RemoveLoadedVehicle_40d220() &&
                    !(gStreamingInfo_408[id].flags & 6)) {
                    short txd = *(short*)((char*)gModelInfos_408[id] + 0xa);
                    RemoveModel_408cd0(id);
                    if (!(gStreamingInfo_408[id].flags & 6)) {
                        if (!GetTxdNumRefs_766100(txd))
                            RemoveTxdAndModels_40d380(txd);
                    } else
                        RequestModel_408b00(id, gStreamingInfo_408[id].flags);
                    continue;
                }
                if (id < 0x62a7 || id > 0x63a6)
                    MakeSpaceFor_40f2e0(size << 0xb);
                ConvertBufferToObject_40d890(gStreamingBuffers_95c890[ch] + c.offsets[i] * 0x800, id);
                if (gStreamingInfo_408[id].loadState == 4) {
                    c.state = 2;
                    c.offsets[0] = c.offsets[i];
                    c.modelIds[0] = id;
                    if (i)
                        c.modelIds[i] = -1;
                } else
                    c.modelIds[i] = -1;
            }
        }
        if (gLoadingBigModel_95c4cc && c.state != 2) {
            gLoadingBigModel_95c4cc = 0;
            for (int i = 0; i < 16; i++)
                gChannels_95c650[1].modelIds[i] = -1;
        }
        return true;
    }
    if (st != 0xff && st != 0xfa) {
        bool first = gChannelError_95c780 == -1;
        c.state = 3;
        c.status = st;
        if (first) {
            gChannelError_95c780 = ch;
            RetryLoadFile_4078c0(ch);
            return true;
        }
    }
    return false;
}

unsigned CdStreamSync_4064e0(int ch); // 0x4064e0
// waits for and processes whatever both channels have in flight
// 0x40f660
void FlushChannels_40f660() {
    if (gChannels_95c650[1].state == 2)
        ProcessLoadingChannel_40f330(1);
    if (gChannels_95c650[0].state == 1) {
        CdStreamSync_4064e0(0);
        gChannels_95c650[0].counter = 100;
        ProcessLoadingChannel_40f330(0);
    }
    if (gChannels_95c650[0].state == 2)
        ProcessLoadingChannel_40f330(0);
    if (gChannels_95c650[1].state == 1) {
        CdStreamSync_4064e0(1);
        gChannels_95c650[1].counter = 100;
        ProcessLoadingChannel_40f330(1);
    }
    if (gChannels_95c650[1].state == 2)
        ProcessLoadingChannel_40f330(1);
}

extern char gLoadingAll_9dd100; // 0x9dd100
// loads everything requested (or only the priority requests), alternating the two channels
// 0x40fc00
void LoadAllRequestedModels_40fc00(bool onlyPriority) {
    if (gLoadingAll_9dd100)
        return;
    gLoadingAll_9dd100 = 1;
    FlushChannels_40f660();
    int ch = 0;
    int left = gNumRequests_95c89c * 2 > 9 ? gNumRequests_95c89c * 2 : 10;
    for (;;) {
        CStreamingInfo_407* first = NextInList_407(gRequestedListHead_407);
        if ((first == gRequestedListTail_407 && !gChannels_95c650[0].state && !gChannels_95c650[1].state) ||
            left < 1)
            break;
        if (gLoadingBigModel_95c4cc)
            ch = 0;
        if (gChannels_95c650[ch].state) {
            CdStreamSync_4064e0(ch);
            gChannels_95c650[ch].counter = 100;
        }
        if (gChannels_95c650[ch].state == 1) {
            ProcessLoadingChannel_40f330(ch);
            if (gChannels_95c650[ch].state == 2)
                ProcessLoadingChannel_40f330(ch);
        }
        if (onlyPriority && !gNumPriorityRequests_95c78c)
            break;
        if (!gLoadingBigModel_95c4cc) {
            if (!gChannels_95c650[1 - ch].state)
                RequestModelStream_40dd60(1 - ch);
            if (!gChannels_95c650[ch].state && !gLoadingBigModel_95c4cc)
                RequestModelStream_40dd60(ch);
        }
        if (!gChannels_95c650[0].state && !gChannels_95c650[1].state)
            break;
        ch = 1 - ch;
        left--;
    }
    FlushChannels_40f660();
    gLoadingAll_9dd100 = 0;
}

struct CStreamingInfo_40f {
    short prev;        // +0
    short next;        // +2 (index in the info array)
    short pad;
    unsigned char flags; // +6
    char rest[0xd];
};
extern CStreamingInfo_40f* gReqListStart_95c83c;  // 0x95c83c (requested list head node)
extern CStreamingInfo_40f* gReqListEnd_95c840;    // 0x95c840
extern CStreamingInfo_40f* gInfoBase_9dd090;      // 0x9dd090 (array the next indices refer to)
extern CStreamingInfo_40f gStreamingInfo_95c8a0[]; // 0x95c8a0 (model infos, 0x14 each)
extern char gLoadingScene_9dd099;                 // 0x9dd099
extern char gStreamingFlag_c07783;                // 0xc07783
extern int  gPlayer0Ped_c100d0;                   // 0xc100d0
extern int  gCurrArea_40f;                        // 0xbffbe4
extern char gPopulationEnabled_91407c;            // 0x91407c
extern int  gPopCycleZone_c98fd8;                 // 0xc98fd8
int   GetLevelFromPosition_40f(float* pos);       // 0x585c80
float* FindPlayerCoors_40f(float* out, int player); // 0x560ce0
void  RemoveModel_40f(int id);                    // 0x408cd0
void  DeleteAllRwObjects_40f();                   // 0x409450
void  RemoveBuildingsNotInArea_40f(float* pos);   // 0x4097e0
void  IplLoadScene_40f(float x, float y, float z, int a); // 0x405270
void  LoadAllRequestedModels_40f(bool priority);  // 0x40fc00
void  AddModelsToRequestList_40f(float* pos, int flags); // 0x40e5a0
void  RadarStreamAround_40f(float* pos);          // 0x5a2b80
struct CPathFind_40f {
    void LoadSceneForPathNodes(float x, float y, float z); // 0x451780
};
extern CPathFind_40f gPaths_40f;                  // 0x9e6a90
int   GetZoneInfo_40f(float* pos, int a);         // 0x585e90 (zone of pos)
int   ChooseCarModel_40f();                       // 0x62ddf0
int   GetCarModelIndex_40f(int m);                // 0x422ae0
void  RequestModel_40f(int id, int flags);        // 0x408b00
void  StreamZoneModels_40f(int level);            // 0x40a5e0
void  StreamBigBuildings_40f(float* pos);         // 0x408890
void  CreatePopulationAround_40f();               // 0x633fc0
// load everything around pos now: drop requests not needed, buildings / IPLs, models, paths, cars of
// a new zone, then the population
// 0x40fd60
void LoadScene_40fd60(float* pos) {
    int level = GetLevelFromPosition_40f(pos);
    float player[3] = {0, 0, 0};
    gLoadingScene_9dd099 = 1;
    if (gPlayer0Ped_c100d0) {
        float t[3];
        float* p = FindPlayerCoors_40f(t, -1);
        player[0] = p[0];
        player[1] = p[1];
        player[2] = p[2];
    }
    CStreamingInfo_40f* i = gReqListStart_95c83c->next == -1 ? 0 : &gInfoBase_9dd090[gReqListStart_95c83c->next];
    while (i != gReqListEnd_95c840) {
        int id = (int)(i - gStreamingInfo_95c8a0);
        CStreamingInfo_40f* n = i->next == -1 ? 0 : &gInfoBase_9dd090[i->next];
        if (!(i->flags & 0x3e))
            RemoveModel_40f(id);
        i = n;
    }
    gStreamingFlag_c07783 = 0;
    DeleteAllRwObjects_40f();
    RemoveBuildingsNotInArea_40f(pos);
    IplLoadScene_40f(pos[0], pos[1], pos[2], 1);
    LoadAllRequestedModels_40f(false);
    AddModelsToRequestList_40f(pos, 0x20);
    RadarStreamAround_40f(pos);
    gPaths_40f.LoadSceneForPathNodes(pos[0], pos[1], pos[2]);
    if (gCurrArea_40f == 0) {
        if (gPopulationEnabled_91407c && GetZoneInfo_40f(pos, 0) != GetZoneInfo_40f(player, 0)) {
            for (int k = 5; k; k--)
                if (gPopCycleZone_c98fd8) {
                    GetZoneInfo_40f(pos, 0);
                    int m = GetCarModelIndex_40f(ChooseCarModel_40f());
                    if (m >= 0)
                        RequestModel_40f(m, 8);
                }
        }
        StreamZoneModels_40f(level);
    }
    LoadAllRequestedModels_40f(false);
    StreamBigBuildings_40f(pos);
    for (int k = 0; k < (0x9dd096 - 0x95c8a6) / 0x14; k++) // every model's streaming info
        gStreamingInfo_95c8a0[k].flags &= 0xdf;
    gLoadingScene_9dd099 = 0;
    if (gPlayer0Ped_c100d0)
        CreatePopulationAround_40f();
}

// 0x40ffa0
void CBox_40ffa0::Set(const CVector_40ffa0& mn, const CVector_40ffa0& mx) { min = mn; max = mx; }

struct CBox_4100c0 {
    void Set(const CVector_40ffa0& a, const CVector_40ffa0& b);
    CVector_40ffa0 a;  // +0x0
    float pad_c;
    CVector_40ffa0 b;  // +0x10
};
// collision line / disk copy (0x1b bytes used of 0x1c)
struct CColLine_410 {
    CColLine_410* Assign(const CColLine_410* o);
    int d[6];
    short s;
    char c;
};
// 0x410080
CColLine_410* CColLine_410::Assign(const CColLine_410* o) {
    for (int i = 0; i < 6; i++)
        d[i] = o->d[i];
    s = o->s;
    c = o->c;
    return this;
}

// 0x4100c0
void CBox_4100c0::Set(const CVector_40ffa0& a_, const CVector_40ffa0& b_) { a = a_; b = b_; }

typedef void* (*PluginCB)(void* obj, int offset, int size);
int Func_7805c0(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x7805c0 (RenderWare)
int Func_780660(unsigned id, void* read, void* write, void* getSize);               // 0x780660 (RenderWare)
void* Func_419b40(void*, int, int); // 0x419b40
void* Func_419b60(void*, int, int); // 0x419b60
void* Func_419b50(void*, int, int); // 0x419b50
void Func_419b70(); // 0x419b70
void Func_419ce0(); // 0x419ce0
void Func_419cf0(); // 0x419cf0
extern int gPlugin_9e0544; // 0x9e0544

void Func_41c180();        // 0x41c180
extern int g_9dd14c_414;   // 0x9dd14c
// Doubly linked list of 12-byte nodes (item, prev, next): used head/tail, free head/tail, array.
struct CLinkNode_414800 { void* item; CLinkNode_414800* prev; CLinkNode_414800* next; };
struct CLinkList_414800 {
    void Init(int n); // 0x414800
    CLinkNode_414800 usedHead, usedTail, freeHead, freeTail;
    CLinkNode_414800* nodes; // +0x30
};
// n nodes, all on the free list
// 0x414800
void CLinkList_414800::Init(int n) {
    nodes = new CLinkNode_414800[n];
    freeHead.next = &freeTail;
    usedHead.next = &usedTail;
    usedTail.prev = &usedHead;
    freeTail.prev = &freeHead;
    for (int i = n - 1; i >= 0; i--) {
        CLinkNode_414800* p = &nodes[i];
        p->next = freeHead.next;
        freeHead.next->prev = p;
        p->prev = &freeHead;
        freeHead.next = p;
    }
}

extern CLinkList_414800 gList_9dd494; // 0x9dd494
// 0x414940
void Func_414940() {
    gList_9dd494.Init(0x32);
    g_9dd14c_414 = 0;
    Func_41c180();
}

// Collision data helpers (layout in unit_546ce4.cpp, CColData_547). The triangle planes (+0x1c) live
// in a link list (0x9dd4ac free head, node: +4 prev, +8 next).
struct CLinkNode_414 { void* item; CLinkNode_414* prev; CLinkNode_414* next; };
struct CColData_414 {
    CLinkNode_414* GetPlanesLink(); // 0x41a460
    void RemoveTrianglePlanes();    // 0x41a420
    void RemoveVolumes();           // 0x419dc0
    char b[0x30];
};
extern CLinkNode_414 gPlanesFreeHead_9dd4ac;   // 0x9dd4ac
extern CLinkNode_414* gPlanesFreeNext_9dd4b4;  // 0x9dd4b4 (= gPlanesFreeHead_9dd4ac.next)
// gives the triangle planes' link back to the free list, then frees them
// 0x414ab0
void ColDataFreePlanes_414ab0(CColData_414* d) {
    if (!*(void**)(d->b + 0x1c))
        return;
    CLinkNode_414* n = d->GetPlanesLink();
    n->next->prev = n->prev;
    n->prev->next = n->next;
    n->next = gPlanesFreeNext_9dd4b4;
    gPlanesFreeNext_9dd4b4->prev = n;
    n->prev = &gPlanesFreeHead_9dd4ac;
    gPlanesFreeNext_9dd4b4 = n;
    d->RemoveTrianglePlanes();
}

// collision plugin: constructor / destructor / copy do nothing
// 0x419b40
void* ColPluginCtor_419b40(void* obj, int, int) { return obj; }
// 0x419b50
void* ColPluginDtor_419b50(void* obj, int, int) { return obj; }
// 0x419b60
void* ColPluginCopy_419b60(void* obj, int, int) { return obj; }

extern int  gColPluginBuf_d19c28[]; // 0xd19c28: scratch buffer the chunk is read into
extern char* gColPluginModelInfo_419; // 0x9e0548
void Func_7786f0_419();             // 0x7786f0
void Func_778700_419();             // 0x778700
int  RwStreamRead_419(void* s, void* buf, int len); // 0x8211e0
void LoadColVer1_419(const void* buf, void* col, const char* name);          // 0x547620
void LoadColVer2_419(const void* buf, int size, void* col, const char* name); // 0x547e90
void LoadColVer3_419(const void* buf, int size, void* col, const char* name); // 0x547ca0
void LoadColVer4_419(const void* buf, int size, void* col, const char* name); // 0x547ab0
struct CColModelNew_419 {
    CColModelNew_419(); // 0x41a8c0
    char b[0x30];
};
void* ColModelNew_419(size_t n); // 0x41a9b0
struct CModelInfoCol_419 {
    void SetColModel(void* col, bool owns); // 0x4cebb0
};
struct CColModelMA_419 {
    void MakeMultipleAlloc(); // 0x41a4c0
};
// collision chunk in a model file (COLL / COL2 / COL3 / COL4), given to the model info being read
// 0x419b70
void* ReadColPlugin_419b70(void* s, int len) {
    Func_7786f0_419();
    RwStreamRead_419(s, gColPluginBuf_d19c28, len);
    CColModelNew_419* col = (CColModelNew_419*)ColModelNew_419(0x30);
    if (col)
        col->CColModelNew_419::CColModelNew_419();
    char* body = (char*)gColPluginBuf_d19c28 + 0x20;
    int size = gColPluginBuf_d19c28[1] - 0x18;
    switch (gColPluginBuf_d19c28[0]) {
    case 0x4c4c4f43: LoadColVer1_419(body, col, 0); break;            // "COLL"
    case 0x324c4f43: LoadColVer2_419(body, size, col, 0); break;      // "COL2"
    case 0x334c4f43: LoadColVer3_419(body, size, col, 0); break;      // "COL3"
    case 0x344c4f43: LoadColVer4_419(body, size, col, 0); break;      // "COL4"
    default: LoadColVer1_419(gColPluginBuf_d19c28, col, 0); break;
    }
    ((CColModelMA_419*)col)->MakeMultipleAlloc();
    ((CModelInfoCol_419*)gColPluginModelInfo_419)->SetColModel(col, true);
    *(unsigned short*)(gColPluginModelInfo_419 + 0x12) |= 0x800;
    Func_778700_419();
    return s;
}

// Rockstar RenderWare plugin 0x253f2fa (no data) with stream callbacks.
// 0x419d00
bool Func_419d00() {
    gPlugin_9e0544 = Func_7805c0(0, 0x253f2fa, Func_419b40, Func_419b60, Func_419b50);
    Func_780660(0x253f2fa, Func_419b70, Func_419ce0, Func_419cf0);
    return true;
}

void* MemAlloc(size_t size, int hint); // 0x778660

// Allocates a collision model's data block: 0x30-byte header, then spheres (0x14), boxes (0x20, or
// 0x24 with disks), lines (0x1c), vertices (6 bytes, padded to 4) and triangles (8).
struct CColData_41a600 {
    short numSpheres;     // +0x0
    short numLines;       // +0x2
    short numTriangles;   // +0x4
    unsigned char numBoxes; // +0x6
    unsigned char flags;  // +0x7: bit 0 disks
    void* spheres;        // +0x8
    void* lines;          // +0xc
    void* boxes;          // +0x10
    void* vertices;       // +0x14
    void* triangles;      // +0x18
    void* field_1c;       // +0x1c
};
struct CColModel_41a600 {
    void AllocateData(int spheres, int lines, int boxes, int verts, int tris, bool disks);
    char pad_0[0x29];
    unsigned char flags;      // +0x29
    char pad_2a[2];
    CColData_41a600* data;    // +0x2c
};
// Collision model (0x30): bounding box +0 (min, max), sphere +0x18 (centre, radius), +0x28 col slot,
// flags +0x29 (2: data in one block, 4: owns its data), data +0x2c.
struct CColData_41a {
    void RemoveVolumes(); // 0x419dc0
};
void ColDataFreeBlock_414ab0(void* data);        // 0x414ab0
void MemFree(void* p);                           // 0x778680
struct CColModel_41a {
    CColModel_41a();
    ~CColModel_41a();
    void RemoveCollisionVolumes(); // 0x41a750
    float boxMin[3], boxMax[3];
    float sphere[4];
    char  slot;            // +0x28
    unsigned char flags;   // +0x29
    short pad_2a;
    CColData_41a* data;    // +0x2c
};
void MemFree(void* p); // 0x778680
extern void* g_9e0548_419; // 0x9e0548: model info whose collision is being read
// 0x419d40
void Func_419d40(void* mi) { g_9e0548_419 = mi; }

// frees the arrays of separately allocated collision data
// 0x419dc0
void CColData_414::RemoveVolumes() {
    void** p = (void**)b;
    if (p[2]) MemFree(p[2]);
    if (p[4]) MemFree(p[4]);
    if (p[3]) MemFree(p[3]);
    if (p[5]) MemFree(p[5]);
    if (p[6]) MemFree(p[6]);
    if (p[0xb]) MemFree(p[0xb]);
    if (p[10]) MemFree(p[10]);
    ColDataFreePlanes_414ab0(this);
    b[6] = 0;
    p[2] = p[4] = p[3] = p[5] = p[6] = p[0xb] = p[10] = 0;
    p[0] = 0;
    *(short*)(p + 1) = 0;
}

void* RwMalloc_419(int size, int hint); // 0x778660
void  RwFree_419(void* p);              // 0x778680
// collision data with separately allocated arrays (shadow mesh at +0x20.. when flag 4)
struct CColDataFull_419 {
    CColDataFull_419* Copy(const CColDataFull_419* o);
    short numSpheres, numLines, numTris;
    unsigned char numBoxes, flags;
    char* spheres;      // +0x8, 0x14 each
    char* lines;        // +0xc, 0x1c each
    char* boxes;        // +0x10, 0x20 (0x24 with flag 1)
    char* verts;        // +0x14, 6 each
    char* tris;         // +0x18, 8 each
    int   pad_1c;
    int   numShadowTris; // +0x20
    int   field_24;
    char* shadowVerts;  // +0x28
    char* shadowTris;   // +0x2c
};
static int MaxIndex_419(const char* tris, int n) {
    unsigned short m = 0;
    for (int i = 0; i < n; i++) {
        const unsigned short* t = (const unsigned short*)(tris + i * 8);
        if (m < t[0]) m = t[0];
        if (m < t[1]) m = t[1];
        if (m < t[2]) m = t[2];
    }
    return (unsigned short)(m + 1);
}
// deep copy of o (arrays reallocated when the counts differ)
// 0x419e70
CColDataFull_419* CColDataFull_419::Copy(const CColDataFull_419* o) {
    if (!o->numSpheres) {
        numSpheres = 0;
        if (spheres) RwFree_419(spheres);
        spheres = 0;
    } else {
        if (numSpheres != o->numSpheres) {
            numSpheres = o->numSpheres;
            if (spheres) RwFree_419(spheres);
            spheres = (char*)RwMalloc_419(numSpheres * 0x14, 0);
        }
        for (int i = 0; i < numSpheres; i++)
            memcpy(spheres + i * 0x14, o->spheres + i * 0x14, 0x14);
    }
    int boxSize = (o->flags & 1) ? 0x24 : 0x20;
    if (!o->numBoxes) {
        numBoxes = 0;
        if (boxes) RwFree_419(boxes);
        boxes = 0;
    } else {
        if (numBoxes != o->numBoxes || (flags & 1) != (o->flags & 1)) {
            numBoxes = o->numBoxes;
            if (boxes) RwFree_419(boxes);
            boxes = (char*)RwMalloc_419((signed char)numBoxes * boxSize, 0);
        }
        for (int i = 0; i < (signed char)numBoxes; i++)
            memcpy(boxes + i * boxSize, o->boxes + i * boxSize, boxSize);
    }
    flags ^= (flags ^ o->flags) & 1;
    flags ^= (o->flags ^ flags) & 4;
    if (!o->numLines) {
        numLines = 0;
        if (lines) RwFree_419(lines);
        lines = 0;
    } else {
        if (numLines != o->numLines) {
            numLines = o->numLines;
            if (lines) RwFree_419(lines);
            lines = (char*)RwMalloc_419(numLines * 0x1c, 0);
        }
        for (int i = 0; i < numLines; i++)
            ((CColLine_410*)(lines + i * 0x1c))->Assign((const CColLine_410*)(o->lines + i * 0x1c));
    }
    if (!o->numTris) {
        numTris = 0;
        if (tris) RwFree_419(tris);
        tris = 0;
        if (verts) RwFree_419(verts);
        verts = 0;
    } else {
        int nv = MaxIndex_419(o->tris, o->numTris);
        if (verts) RwFree_419(verts);
        if (nv) {
            verts = (char*)RwMalloc_419(nv * 6, 0);
            memcpy(verts, o->verts, nv * 6);
        }
        if (numTris != o->numTris) {
            numTris = o->numTris;
            if (tris) RwFree_419(tris);
            tris = (char*)RwMalloc_419(numTris * 8, 0);
        }
        memcpy(tris, o->tris, numTris * 8);
    }
    if (o->numShadowTris && (o->flags & 4)) {
        int nv = MaxIndex_419(o->shadowTris, o->numShadowTris);
        if (shadowVerts) RwFree_419(shadowVerts);
        if (nv) {
            shadowVerts = (char*)RwMalloc_419(nv * 6, 0);
            memcpy(shadowVerts, o->shadowVerts, nv * 6);
        }
        if (numShadowTris != o->numShadowTris) {
            numShadowTris = o->numShadowTris;
            if (shadowTris) RwFree_419(shadowTris);
            shadowTris = (char*)RwMalloc_419(numShadowTris * 8, 0);
        }
        memcpy(shadowTris, o->shadowTris, numShadowTris * 8);
        field_24 = o->field_24;
        return this;
    }
    numShadowTris = 0;
    field_24 = 0;
    if (shadowTris) RwFree_419(shadowTris);
    shadowTris = 0;
    if (shadowVerts) RwFree_419(shadowVerts);
    shadowVerts = 0;
    return this;
}

// 0x41a480
CColModel_41a::~CColModel_41a() {
    if (!(flags & 4) || !data)
        return;
    if (flags & 2) {
        ColDataFreeBlock_414ab0(data);
        MemFree(data);
        return;
    }
    data->RemoveVolumes();
    operator delete(data);
}

// data allocated in one block (flag 2) becomes separately allocated arrays
struct CColModelMA_41a {
    void MakeMultipleAlloc();
    char b[0x30];
};
// 0x41a4c0
void CColModelMA_41a::MakeMultipleAlloc() {
    if (!(b[0x29] & 2))
        return;
    CColDataFull_419* d = (CColDataFull_419*)operator new(0x30);
    if (d)
        memset(d, 0, 0x30); // sic: the original clears the fields one by one (flags too, low 3 bits)
    d->Copy(*(CColDataFull_419**)(b + 0x2c));
    RwFree_419(*(void**)(b + 0x2c));
    b[0x29] &= 0xfd;
    *(CColDataFull_419**)(b + 0x2c) = d;
}

// 0x41a600
void CColModel_41a600::AllocateData(int spheres, int lines, int boxes, int verts, int tris, bool disks) {
    flags |= 2;
    int o = spheres * 20 + 0x30;
    int ob = o + (disks ? boxes * 36 : boxes * 32);
    data = (CColData_41a600*)MemAlloc(((ob + lines * 28 + verts * 6 + 3) & ~3) + tris * 8, 0);
    char* base = (char*)data;
    data->numSpheres = (short)spheres;
    data->numBoxes = (unsigned char)boxes;
    data->numLines = (short)lines;
    data->numTriangles = (short)tris;
    data->spheres = base + 0x30;
    if (boxes) {
        data->boxes = base + o;
        o += disks ? boxes * 36 : boxes * 32;
    } else
        data->boxes = 0;
    if (lines) {
        data->lines = base + o;
        o += lines * 28;
    } else
        data->lines = 0;
    if (verts) {
        data->vertices = base + o;
        o = (verts * 6 + o + 3) & ~3;
    } else
        data->vertices = 0;
    data->triangles = tris ? base + o : 0;
    data->field_1c = 0;
    data->flags = (data->flags & ~1) | (disks & 1);
}

struct CColSphere_41aa60 {
    void Set(float r, const CVector_40ffa0& c);
    void Set(float r, const CVector_40ffa0& c, unsigned char material, unsigned char flag, unsigned char light);
    CVector_40ffa0 center;   // +0x0
    float radius;            // +0xc
    unsigned char material;  // +0x10
    unsigned char flag;      // +0x11
    unsigned char light;     // +0x12
};
void ColDataFreePlanes_41a(void* d); // 0x414ab0
struct CColData2_41a {
    void RemoveVolumes(); // 0x419dc0
};
// frees the collision data (+0x2c): one block, or the separate arrays
// 0x41a750
void CColModel_41a::RemoveCollisionVolumes() {
    if (!data)
        return;
    if (flags & 2) {
        ColDataFreePlanes_41a(data);
        MemFree(data);
        data = 0;
        return;
    }
    ((CColData2_41a*)data)->RemoveVolumes();
    operator delete(data);
    data = 0;
}

// 0x41a8c0
CColModel_41a::CColModel_41a() {
    boxMin[0] = 1.0f;
    boxMin[1] = 1.0f;
    boxMin[2] = 1.0f;
    boxMax[0] = -1.0f;
    boxMax[1] = -1.0f;
    slot = 0;
    data = 0;
    boxMax[2] = -1.0f;
    flags = (flags & 0xfc) | 4;
}

struct CPoolRaw_41a {
    void* New();
    void* objects;
    unsigned char* flags;
    int size;
    int firstFree;
};
extern CPoolRaw_41a* gColModelPool_c018bc; // 0xc018bc
// col model pool New (see include/Pool.h)
// 0x41a920
void* CPoolRaw_41a::New() {
    struct Slot { char data[0x30]; };
    ObjectPool<Slot>* pool = reinterpret_cast<ObjectPool<Slot>*>(this);
    bool wrapped = false;
    do {
        if (++firstFree == size) {
            firstFree = 0;
            if (wrapped)
                return 0;
            wrapped = true;
        }
    } while (!PoolIsFree(pool, firstFree));
    PoolSetFree(pool, firstFree, false);
    PoolSetId(pool, firstFree, PoolGetId(pool, firstFree) + 1);
    return (char*)objects + firstFree * 0x30;
}

extern CPoolRaw_41a* gColModelPool_41a; // 0xc018bc
// CColModel operator new: from the col model pool
// 0x41a9b0
void* ColModelNew_41a9b0(size_t) { return gColModelPool_41a->New(); }

// CColModel operator delete: back to the col model pool
// 0x41a9c0
void ColModelDelete_41a9c0(void* p) {
    CPoolRaw_41a* pool = gColModelPool_c018bc;
    int i = ((char*)p - (char*)pool->objects) / 0x30;
    pool->flags[i] |= 0x80;
    if (i < pool->firstFree)
        pool->firstFree = i;
}

// 0x41aa60 target: ?Set@CColSphere_41aa60@@QAEXMABUCVector_40ffa0@@@Z
void CColSphere_41aa60::Set(float r, const CVector_40ffa0& c) {
    radius = r;
    center = c;
}

// 0x41aa80 target: ?Set@CColSphere_41aa60@@QAEXMABUCVector_40ffa0@@EEE@Z
void CColSphere_41aa60::Set(float r, const CVector_40ffa0& c, unsigned char m, unsigned char f, unsigned char l) {
    radius = r;
    center = c;
    material = m;
    flag = f;
    light = l;
}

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

struct CRect_41c { float left, bottom, right, top; };
struct CQuadTreeNode_41c {
    CQuadTreeNode_41c(const CRect_41c& r, int depth); // 0x568320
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
    CRect_41c r;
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

struct CPlaceable_421 {
    void SetPosn(float x, float y, float z);
    char b[0x18];
};
// 0x421d10
void CPlaceable_421::SetPosn(float x, float y, float z) {
    float* p = *(char**)(b + 0x14) ? (float*)(*(char**)(b + 0x14) + 0x30) : (float*)(b + 4);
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
