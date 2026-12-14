#include "PlayerPed.h"
#include "Rect.h"
#include <new> // with it `new T[n]` calls operator new[] (0x852ef2), as the original does
#include "Common.h"
#include "ColAccel.h"
#include "Entity.h"
#include "DataGlobals.h"
#include "StreamingInfo_407.h"
#include "MenuMgr.h"
#include "QuadTreeNode.h"
#include "Camera.h"
#include "Vector.h"
#include <math.h>
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Pool.h"
#include "Building.h"
#include "Dummy.h"
#include "Object.h"
#include "Vehicle.h"
#include "BaseModelInfo.h"
#include "Zone.h"
#include "MissionCleanup.h"
#include "Pools.h"
#include "IplPool.h"
#include "IplBinaryHeader.h"
CQuadTreeNode* gIplQuadTree; // 0x95bbb8
CIplPool* gIplPool; // 0x95bbbc

// Unit 0x4045f0-0x4063e0 (split from Core/Rect.cpp; start: low objmap boundary, behaviour agrees): IPL store
// (slots, lod arrays, required IPLs, loading).
// IPL file slots (0x34 bytes, from 0x405b90): bounds, name +0x10, building / dummy id ranges, flags.
void** gEntityIndexArrays[40]; // 0x95bb18 name: Android IplStore.cpp static ppEntityIndexArray[40]
int gNumLodArrays; // 0x95bb10

CVector gIplExtraPosV_95bbc8 = CVector(0.0f, 0.0f, 0.0f); // 0x95bbc8
// file-static: the flag store does not alias the read through pos, so it is scheduled after the z load
static bool gIplExtraPosPending_95bb14; // 0x95bb14
// an extra position whose IPLs are kept required (0x405270)
// 0x4045f0
void SetIplExtraPos(const CVector* pos) {
    gIplExtraPosPending_95bb14 = true;
    gIplExtraPosV_95bbc8 = *pos;
}
// 0x404620
void ClearIplExtraPos() { gIplExtraPosPending_95bb14 = false; }

// IPL def (0x34): rect +0, interior +0x2c, loaded +0x2d, required +0x2e, ignore +0x2f, ignore when
// deleted +0x30
int gIplRequestArea_95bb08; // 0x95bb08
// 0x404630
void SetIfIplIsRequired_404630(float* pos, void* item) {
    CIplDef* d = (CIplDef*)item;
    if (!d->isInterior) {
        if (d->left <= pos[0] && pos[0] <= d->right && d->top <= pos[1] && pos[1] <= d->bottom)
            d->field_2e = 1;
    } else if (gIplRequestArea_95bb08 && ((CRect*)d)->IsPointInside(pos, -140.0f))
        d->field_2e = 1;
}
// interiors only, shrunk by 140
// 0x4046b0
void SetIfInteriorIplIsRequired_4046b0(float* pos, void* item) {
    CIplDef* d = (CIplDef*)item;
    if (d->isInterior && ((CRect*)d)->IsPointInside(pos, -140.0f))
        d->field_2e = 1;
}
// 160 m margin, interiors only in an interior area
// 0x4046e0
void SetIfIplIsRequiredReducedBB_4046e0(float* pos, void* item) {
    CIplDef* d = (CIplDef*)item;
    if (d->left - -160.0f <= pos[0] && pos[0] <= d->right - 160.0f && d->top - -160.0f <= pos[1] && pos[1] <= d->bottom - 160.0f) {
        if (gIplRequestArea_95bb08 == 0) {
            if (d->isInterior)
                return;
        } else if (!d->isInterior)
            return;
        d->field_2e = 1;
    }
}
// marks the IPLs around pos as required (area -1: the player's)
// 0x404760
void SetIplsRequired_404760(float* pos, int area) {
    if (area == -1) {
        CPlayerPed* p = FindPlayerPed(-1);
        area = gCurrArea;
        if (p)
            area = (unsigned char)(char)p->m_areaCode;
    }
    gIplRequestArea_95bb08 = area;
    float v[2] = {pos[0], pos[1]};
    if (area && 900.0f <= pos[2])
        gIplQuadTree->ForAllMatching(v, SetIfInteriorIplIsRequired_4046b0);
    else if (area != gCurrArea)
        gIplQuadTree->ForAllMatching(v, SetIfIplIsRequiredReducedBB_4046e0);
    else
        gIplQuadTree->ForAllMatching(v, SetIfIplIsRequired_404630);
}

// a new array of n entity pointers; returns its index

// 0x404810
int NewLodArray_404810(int n) {
    gEntityIndexArrays[gNumLodArrays++] = new void*[n]; // one entity pointer per element (operator new[] 0x852ef2)
    return gNumLodArrays - 1;
}

// 0x404850
void** GetLodArray_404850(int i) { return gEntityIndexArrays[i]; }

// pool members, out of line here (ObjectPool<CIplDef> is instantiated below, at 0x405a60)
// 0x404880 target: ?GetIndex@?$ObjectPool@VCIplDef@@@@QAEHPAVCIplDef@@@Z
// 0x4048a0 target: ?GetAt@?$ObjectPool@VCIplDef@@@@QAEPAVCIplDef@@H@Z
template int ObjectPool<CBuilding>::GetIndex(CBuilding* p);
// 0x4048c0 target: ?GetIndex@?$ObjectPool@VCBuilding@@@@QAEHPAVCBuilding@@@Z
template CBuilding* ObjectPool<CBuilding>::GetAt(int i);
// 0x4048f0 target: ?GetAt@?$ObjectPool@VCBuilding@@@@QAEPAVCBuilding@@H@Z
template CCutsceneObject* ObjectPool<CCutsceneObject>::GetAt(int i);
// 0x404920 target: ?GetAt@?$ObjectPool@VCCutsceneObject@@@@QAEPAVCCutsceneObject@@H@Z
template int ObjectPool<CDummy>::GetIndex(CDummy* p);
// 0x404950 target: ?GetIndex@?$ObjectPool@VCDummy@@@@QAEHPAVCDummy@@@Z
template CDummy* ObjectPool<CDummy>::GetAt(int i);
// 0x404980 target: ?GetAt@?$ObjectPool@VCDummy@@@@QAEPAVCDummy@@H@Z

template CVehiclePoolSlot* ObjectPool<CVehiclePoolSlot>::GetAtRef(int ref);
// 0x4049b0 target: ?GetAtRef@?$ObjectPool@UCVehiclePoolSlot@@@@QAEPAUCVehiclePoolSlot@@H@Z
template CPed* ObjectPool<CPed>::GetAtRef(int ref);
// 0x4049e0 target: ?GetAtRef@?$ObjectPool@VCPed@@@@QAEPAVCPed@@H@Z

// 0x404a10 target: ?IsFreeAt@?$ObjectPool@VCIplDef@@@@QAE_NH@Z
// 0x404a30 target: ?GetId@?$ObjectPool@VCIplDef@@@@QAEHH@Z
// 0x404a50 target: ?SetFreeAt@?$ObjectPool@VCIplDef@@@@QAEXH_N@Z
// 0x404a80 target: ?SetIdAt@?$ObjectPool@VCIplDef@@@@QAEXHE@Z
// 0x404ae0
CRect* CRect::InitialiseEmpty() {
    left = 1000000.0f;
    top = 1000000.0f;
    right = -1000000.0f;
    bottom = -1000000.0f;
    return this;
}

// 0x404aa0 target: ?Flush@?$ObjectPool@VCIplDef@@@@QAEXXZ

CIplDef* GetIplDef_404d80(int slot); // 0x404d80
// 0x404b00
bool IplSlotExists_404b00(int slot) { return GetIplDef_404d80(slot) != 0; }

// 0x404b40
char* GetIplName_404b40(int slot) { return GetIplDef_404d80(slot)->name; }

// 0x404b70
void SetIplInterior_404b70(int slot, char interior) { GetIplDef_404d80(slot)->isInterior = interior; }

// 0x404b30
CVector* CPlaceable::GetPosition() { return m_matrix ? &m_matrix->pos : (CVector*)&m_placement; }

__declspec(noinline) int FindIplSlot(const char* name); // 0x404ba0
// IPL slot by name (-1 if none)
// 0x404ba0
int FindIplSlot(const char* name) {
    for (int i = 0; i < gIplPool->GetSize(); i++) {
        CIplDef* d = gIplPool->GetAt(i);
        if (d && !_stricmp(name, d->name))
            return i;
    }
    return -1;
}

bool ColAccelIsCached();                        // 0x5cd100
void RequestModel_408b00(int id, int flags);    // 0x408b00
void LoadAllRequestedModels(bool onlyPriority); // 0x40fc00
CIplDef* GetCachedIplDef(CIplDef* out, int slot); // 0x5cd520
void** gIplEntityEnd_95bb0c; // 0x95bb0c where the streamed IPLs append entities
void WorldRemove(class CEntity* e);                         // 0x57c480
void WorldAdd(class CEntity* e);                            // 0x57c410
void RemoveCarGeneratorsForIpl(unsigned char ipl); // 0x6f4570
// deletes the IPL slot's buildings, objects (their dummies go back into the world) and dummies
// 0x404c00
void RemoveIpl_404c00(int slot) {
    ObjectPool<CBuilding>* bp = gBuildingPool;
    ObjectPool<CCutsceneObject>* op = gObjectPool;
    ObjectPool<CDummy>* dp = gDummyPool;
    CIplDef* d = gIplPool->flags[slot].free ? 0 : &gIplPool->objects[slot];
    d->loaded = 0;
    for (int i = d->minBuilding; i <= d->maxBuilding; i++) {
        CBuilding* e = bp->GetAt(i);
        if (e && (unsigned char)e->m_IplIndex == (unsigned)slot) {
            WorldRemove(e);
            delete e;
        }
    }
    for (int i = 0; i < op->size; i++) {
        CCutsceneObject* e = op->GetAt(i);
        if (e && (unsigned char)e->m_IplIndex == (unsigned)slot) {
            if (e->m_pDummyObject)
                WorldAdd(e->m_pDummyObject);
            WorldRemove(e);
            delete e;
        }
    }
    for (int i = d->minDummy; i <= d->maxDummy; i++) {
        CDummy* e = dp->GetAt(i);
        if (e && (unsigned char)e->m_IplIndex == (unsigned)slot) {
            WorldRemove(e);
            delete e;
        }
    }
    RemoveCarGeneratorsForIpl((unsigned char)slot);
}

// 0x404d80
CIplDef* GetIplDef_404d80(int slot) { return gIplPool->flags[slot].free ? 0 : &gIplPool->objects[slot]; }

// widens the IPL slot's building / dummy pool index range by the entity
// 0x404da0
void AddEntityToIplRange(int slot, CEntity* e) {
    CIplDef* d = gIplPool->flags[slot].free ? 0 : &gIplPool->objects[slot];
    unsigned char type = e->m_typeStatus & 7;
    if (type == 1) {
        int i = gBuildingPool->GetIndex((CBuilding*)e);
        if (i < d->minBuilding)
            d->minBuilding = (short)i;
        if (i > d->maxBuilding)
            d->maxBuilding = (short)i;
    } else if (type == 5) {
        int i = gDummyPool->GetIndex((CDummy*)e);
        if (i < d->minDummy)
            d->minDummy = (short)i;
        if (i > d->maxDummy)
            d->maxDummy = (short)i;
    }
}

// 0x404e50
void SetIplEnabled_404e50(int slot, char enabled) { GetIplDef_404d80(slot)->disableDynamicStreaming = enabled == 0; }

// IPL slot of a streamed file: path "...\<name>.ipl" -> slot "<name>_stream" (-1 if none)
// 0x404e90
int FindIplSlotOfFile_404e90(const char* path) {
    const char* s = strrchr(path, '\\');
    if (!s)
        return -1;
    const char* e = strchr(s, '.');
    if (!e)
        return -1;
    char buf[32];
    int n = 0;
    for (s++; s != e; s++)
        buf[n++] = *s;
    strcpy(&buf[n], "_stream");
    return FindIplSlot(buf);
}

// the binary <name>_streamN IPLs of a text IPL: given its lod array and interior flag, then loaded
// now (or their bounds taken from the cache and put in the quad tree); returns how many entities
// were appended after end
// 0x404f00
int SetupIplEntities(const char* file, int lodArray, void** end) {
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
    // the original compares the 13 names one by one (0x8a1bb8 down to 0x8a1b38), not in a loop
    if (!_stricmp(name, "gen_int1") || !_stricmp(name, "gen_int2") || !_stricmp(name, "gen_int3") ||
        !_stricmp(name, "gen_int4") || !_stricmp(name, "gen_int5") || !_stricmp(name, "gen_intb") ||
        !_stricmp(name, "savehous") || !_stricmp(name, "stadint") || !_stricmp(name, "int_la") ||
        !_stricmp(name, "int_sf") || !_stricmp(name, "int_veg") || !_stricmp(name, "int_cont") ||
        !_stricmp(name, "levelmap"))
        interior = true;
    strcpy(name + n, "_stream");
    gIplEntityEnd_95bb0c = end;
    CIplPool* p = gIplPool;
    if (ColAccelIsCached()) {
        for (int i = 0; i < p->size; i++) {
            if (p->flags[i].free || !&p->objects[i])
                continue;
            CIplDef* d = &p->objects[i];
            if (!_strnicmp(name, d->name, strlen(name))) {
                CIplDef c;
                CIplDef t = *GetCachedIplDef(&c, i);
                *d = t;
                d->field_2a = (short)lodArray;
                d->isInterior = interior;
                d->loaded = 0;
                gIplQuadTree->AddItem(d, d);
            }
            p = gIplPool;
        }
    } else {
        for (int i = 0; i < p->size; i++) {
            if (gIplPool->flags[i].free || !&gIplPool->objects[i])
                continue;
            CIplDef* d = &gIplPool->objects[i];
            if (!_strnicmp(name, d->name, strlen(name))) {
                d->field_2a = (short)lodArray;
                d->isInterior = interior;
                d->disableDynamicStreaming = 0;
                RequestModel_408b00(i + 0x62a7, 8);
            }
            p = gIplPool;
        }
        LoadAllRequestedModels(false);
    }
    int added = (int)(gIplEntityEnd_95bb0c - end);
    gIplEntityEnd_95bb0c = 0;
    return added;
}

void StreamingRemoveModel(int id); // 0x408cd0
// unloads the streamed IPLs that use this lod array (they are loaded again when needed)
// 0x405210
void RemoveRelatedIpls(int lodArray) {
    for (int i = 0; i < gIplPool->GetSize(); i++) {
        CIplDef* d = gIplPool->GetAt(i);
        if (d && d->field_2a == lodArray)
            StreamingRemoveModel(i + 0x62a7);
    }
}

extern char gIplLoadingDisabled;                         // 0x95c796
// IPLs: those around pos (ahead of the player's vehicle), the pending extra position and every mission
// entity are required; required ones are requested, unrequired loaded ones removed
// 0x405270
void LoadIpls(CVector pos, char noLookAhead) {
    if (gIplLoadingDisabled)
        return;
    if (FindPlayerPed(-1) && !noLookAhead) {
        CVehicle* v = FindPlayerVehicle(-1, false);
        if (v) {
            float d = (float)(v->m_vecMoveSpeed.x * 80.0);
            if (40.0 < d)
                d = 40.0f;
            pos.x = d + pos.x;
            d = (float)(v->m_vecMoveSpeed.y * 80.0);
            if (40.0 < d)
                d = 40.0f;
            pos.y = d + pos.y;
        }
    }
    float xyz[3] = {pos.x, pos.y, pos.z};
    SetIplsRequired_404760(xyz, -1);
    if (gIplExtraPosPending_95bb14)
        SetIplsRequired_404760(&gIplExtraPosV_95bbc8.x, gCurrArea);
    for (int k = 0; k < 0x4b; k++) {
        CMissionCleanup::Entry* m = &MissionCleanUp.e[k];
        int h = m->handle;
        CPhysical* e = 0;
        if (m->type == 1) {
            if (gVehiclePool->GetFlagsByte(h >> 8) != (char)h)
                continue;
            e = (CPhysical*)&gVehiclePool->objects[h >> 8];
            if (!e || (intptr_t)e->m_attachedTo)
                continue;
            unsigned char st = (unsigned char)(char)e->m_typeStatus >> 3;
            if (st != 3 && st != 2 && st != 4)
                continue;
        } else if (m->type == 2) {
            if (gPedPool->GetFlagsByte(h >> 8) != (char)h)
                continue;
            e = (CPhysical*)&gPedPool->objects[h >> 8];
            if (!e || (intptr_t)e->m_attachedTo || ((CPed*)e)->m_pedState == 0x36 || ((CPed*)e)->m_pedState == 0x37)
                continue;
        } else
            continue;
        if (e->m_physicalFlags & 0x6000)
            continue;
        gIplRequestArea_95bb08 = (unsigned char)(char)e->m_areaCode;
        float* p = e->m_matrix ? &e->m_matrix->pos.x : &e->m_placement.x;
        float v[2] = {p[0], p[1]};
        gIplQuadTree->ForAllMatching(v, SetIfIplIsRequiredReducedBB_4046e0);
    }
    for (int i = 1; i < 0x100; i++) {
        CIplDef* d = gIplPool->flags[i].free ? 0 : &gIplPool->objects[i];
        CIplDef* b = d;
        if (!d || b->disableDynamicStreaming)
            continue;
        if (!b->field_2e) {
            if (b->loaded) {
                StreamingRemoveModel(i + 0x62a7);
                if (b->ignoreWhenDeleted)
                    b->disableDynamicStreaming = 1;
            }
        } else {
            if (!b->loaded)
                RequestModel_408b00(i + 0x62a7, 0x18);
            b->field_2e = 0;
        }
    }
    if (!noLookAhead)
        gIplExtraPosPending_95bb14 = 0;
}

void SuspendCounter();              // 0x57a7e0
void ResumeCounter();               // 0x57a810
// IPLs around pos (in the player's area) that are required and not loaded are loaded right away
// 0x4054f0
void LoadIplsNow(float* pos) {
    if (gIplLoadingDisabled)
        return;
    if (FindPlayerPed(-1) && FindPlayerPed(-1)->m_areaCode != gCurrArea)
        return;
    SetIplsRequired_404760(pos, -1);
    for (int i = 1; i < 0x100; i++) {
        CIplDef* d = gIplPool->flags[i].free ? 0 : &gIplPool->objects[i];
        CIplDef* b = d;
        if (!d || b->disableDynamicStreaming || !b->field_2e)
            continue;
        float v[2] = {pos[0], pos[1]};
        if (((CRect*)d)->IsPointInside(v, -190.0f) && gStreamingInfo[i + 0x62a7].loadState != 1) {
            RequestModel_408b00(i + 0x62a7, 0x18);
            if (!gCamera.GetScreenFadeStatus())
                gMenu.ShowMessage("LOADCOL", 0, 0);
            SuspendCounter();
            LoadAllRequestedModels(true);
            ResumeCounter();
        }
        b->field_2e = 0;
    }
}

// the required IPLs around pos are requested (not loaded right away as 0x4054f0 does)
// 0x405610
void RequestIplsAround_405610(float* pos, int area) {
    SetIplsRequired_404760(pos, area);
    for (int i = 1; i < 0x100; i++) {
        if (gIplPool->flags[i].free)
            continue;
        CIplDef* d = &gIplPool->objects[i];
        CIplDef* b = d;
        if (!d || !b->field_2e)
            continue;
        float v[2] = {pos[0], pos[1]};
        if (d->left - -190.0 <= v[0] && v[0] <= d->right + -190.0 && d->top - -190.0 <= v[1] &&
            v[1] <= d->bottom + -190.0)
            RequestModel_408b00(i + 0x62a7, 0x18);
        b->field_2e = 0;
    }
}

// 0x4056f0
bool HasIplLoaded(float* pos, int area) {
    SetIplsRequired_404760(pos, area);
    for (int i = 1; i < 0x100; ++i) {
        CIplPool* pool = gIplPool;
        if (pool->flags[i].free)
            continue;
        CIplDef* d = &pool->objects[i];
        if (!d || !d->field_2e)
            continue;
        if (d->left + 190.0 <= pos[0] && pos[0] <= d->right - 190.0 &&
            d->top + 190.0 <= pos[1] && pos[1] <= d->bottom - 190.0 &&
            !d->loaded && !d->disableDynamicStreaming) {
            for (; i < 0x100; ++i) {
                pool = gIplPool;
                if (!pool->flags[i].free && &pool->objects[i])
                    pool->objects[i].field_2e = 0;
            }
            return false;
        }
        d->field_2e = 0;
    }
    return true;
}

// IPLs not kept by their streaming flags (6) are removed
// 0x405810
void RemoveUnneededIpls_405810() {
    for (int i = 1; i < 0x100; i++) {
        CIplDef* d = gIplPool->GetAt(i);
        if (d && !(gStreamingInfo[i + 0x62a7].flags & 6))
            StreamingRemoveModel(i + 0x62a7);
    }
}

// IPL slots 1..255 without bounds yet: loaded once (and removed again) to compute them, or their
// bounds taken from the cache; then put in the quad tree
// 0x405870
void LoadMissingIplBounds() {
    for (int i = 1; i < 0x100; i++) {
        if (gIplPool->flags[i].free)
            continue;
        CIplDef* d = &gIplPool->objects[i];
        if (!d || !(d->right < d->left || d->bottom < d->top))
            continue;
        if (!ColAccelIsCached()) {
            RequestModel_408b00(i + 0x62a7, 0x18);
            LoadAllRequestedModels(true);
            StreamingRemoveModel(i + 0x62a7);
        } else {
            CIplDef c;
            CIplDef t = *GetCachedIplDef(&c, i);
            *d = t;
            d->loaded = 0;
            gIplQuadTree->AddItem(d, d);
        }
    }
}

// the slot's IPL requested (as a mission file) and marked ignored by the automatic loading
// 0x405950
void RequestIplAndIgnore(int slot) {
    CIplDef* d = gIplPool->flags[slot].free ? 0 : &gIplPool->objects[slot];
    RequestModel_408b00(slot + 0x62a7, 8);
    d->disableDynamicStreaming = 1;
    d->ignoreWhenDeleted = 0;
}

// 0x405990
void RemoveIplAndIgnore(int slot) {
    CIplDef* d = gIplPool->flags[slot].free ? 0 : &gIplPool->objects[slot];
    StreamingRemoveModel(slot + 0x62a7);
    d->disableDynamicStreaming = 1;
    d->ignoreWhenDeleted = 0;
}

// 0x4059d0
void IgnoreIplWhenDeleted_4059d0(int slot) {
    CIplDef* d = gIplPool->flags[slot].free ? 0 : &gIplPool->objects[slot];
    d->disableDynamicStreaming = 0;
    d->ignoreWhenDeleted = 1;
}

// 0x405a00
CIplPool::CIplPool(int n, const char*) {
    objects = new CIplDef[n];
    flags = new PoolFlags[n];
    ownsArrays = true;
    size = n;
    firstFree = -1;
    for (int i = 0; i < n; i++) {
        flags[i].free = 1;
        flags[i].id = 0;
    }
}

template struct ObjectPool<CIplDef>;
// 0x405a60 target: ?Flush@?$ObjectPool@UPoolSlot_405a60@@@@QAEXXZ
struct PoolSlot_405a60;
template void ObjectPool<PoolSlot_405a60>::Flush();

// 0x405aa0 target: ?New@?$ObjectPool@VCIplDef@@@@QAEPAVCIplDef@@XZ

// 0x405b00 target: ?Delete@?$ObjectPool@VCIplDef@@@@QAEXPAVCIplDef@@@Z

// new IPL slot named name; returns its index
// 0x405b30 target: ?ScalarDeleting@?$ObjectPool@VCIplDef@@@@QAEPAU1@D@Z
template ObjectPool<CIplDef>* ObjectPool<CIplDef>::ScalarDeleting(char flags);

// 0x405b90
int AddIplSlot_405b90(const char* name) {
    CIplDef* d = gIplPool->New();
    d->left = 1000000.0f;
    d->top = 1000000.0f;
    d->field_2a = -1;
    d->right = -1000000.0f;
    d->bottom = -1000000.0f;
    d->loaded = 0;
    d->minBuilding = 0x7fff;
    d->maxBuilding = -0x8000;
    d->minDummy = 0x7fff;
    d->maxDummy = -0x8000;
    d->isInterior = 0;
    d->isLarge = 0;
    strcpy(d->name, name);
    d->ignoreWhenDeleted = 0;
    d->disableDynamicStreaming = 1;
    return (int)(d - gIplPool->objects);
}

extern int gNumLodArrays;                      // 0x95bb10
CEntity* CreateEntityForInstance(CFileObjectInstance* inst, const char* name); // 0x548020
CEntity* LoadObjectInstance(const char* line);                                     // 0x548620
char* ReadLineFromBuffer_547070(char** buf, int* size);                         // 0x547070
// lod pointer from the slot's lod array (the entity is counted as one of the lod's children)
static void LinkLod_405(CEntity* e, char** lods) {
    if (e->m_lodIndex == -1) // the file holds the lod's index in the pointer field
        e->m_lod = 0;
    else {
        CEntity* lod = (CEntity*)lods[e->m_lodIndex];
        e->m_lod = lod;
        lod->m_numLodChildren++;
        if (gIplEntityEnd_95bb0c)
            *gIplEntityEnd_95bb0c++ = e;
    }
}
// the slot's entities (if loaded) and quad tree entry go, and the slot is freed
// 0x405c20
void RemoveIplSlot_405c20(int slot) {
    CIplDef* d = gIplPool->flags[slot].free ? 0 : &gIplPool->objects[slot];
    if (d->loaded)
        RemoveIpl_404c00(slot);
    gIplQuadTree->DeleteItem(gIplPool->flags[slot].free ? 0 : &gIplPool->objects[slot]);
    gIplPool->Delete(gIplPool->flags[slot].free ? 0 : &gIplPool->objects[slot]);
}

// first load of a streamed IPL: entities created and added, and the slot's bounds computed
// 0x405cc0
bool LoadIplAndBounds_405cc0(int slot, char* data, int size) {
    CIplDef* d = gIplPool->flags[slot].free ? 0 : &gIplPool->objects[slot];
    bool inInst = false;
    char** lods = 0;
    if (d->field_2a != -1)
        lods = (char**)gEntityIndexArrays[d->field_2a];
    if (!strncmp(data, "bnry", 4)) {
        CIplBinaryHeader* hdr = (CIplBinaryHeader*)data;
        short n = hdr->numInstances;
        if (n > 0) {
            // raw: the binary IPL file image, sections at the header's byte offsets
            CFileObjectInstance* instances = (CFileObjectInstance*)(data + hdr->instancesOffset);
            for (unsigned i = 0; i < (unsigned)n; i++) {
                CEntity* e = CreateEntityForInstance(&instances[i], 0);
                e->m_IplIndex = (char)slot;
                LinkLod_405(e, lods);
                if (gModelInfos[e->m_modelIndex]->m_fDrawDistance > 150.0f)
                    d->isLarge = 1;
                e->Add();
                AddEntityToIplRange(slot, e);
                CRect r;
                CRect* b = e->GetBoundRect(&r);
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
                    CEntity* e = LoadObjectInstance(l);
                    e->m_IplIndex = (char)slot;
                    LinkLod_405(e, lods);
                    if (gModelInfos[e->m_modelIndex]->m_fDrawDistance > 150.0f)
                        d->isLarge = 1;
                    e->Add();
                    AddEntityToIplRange(slot, e);
                    CRect r;
                    ((CRect*)d)->Include(e->GetBoundRect(&r));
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
    gIplExtraPosPending_95bb14 = 0;
    r.right = 3000.0f;
    r.bottom = 3000.0f;
    if (!gIplPool)
        gIplPool = new CIplPool(0x100, "IPL Files");
    AddIplSlot_405b90("generic");
    CQuadTreeNode* n = new CQuadTreeNode(r, 3);
    gNumLodArrays = 0;
    gIplEntityEnd_95bb0c = 0;
    gIplQuadTree = n;
}

void StoreIplBounds_5cd500(int slot, CColAccelIplBounds def);       // 0x5cd500
// 0x406060
void ShutdownIplStore() {
    RemoveUnneededIpls_405810();
    for (int i = 0; i < 0x100; i++)
        if (!gIplPool->flags[i].free && &gIplPool->objects[i])
            RemoveIplSlot_405c20(i);
    if (gIplPool) {
        gIplPool->Flush(); // ~ObjectPool, inline
        operator delete(gIplPool);
    }
    gIplPool = 0;
    for (int i = 0; i < gNumLodArrays; i++)
        operator delete[](gEntityIndexArrays[i]);
    gNumLodArrays = 0;
    delete gIplQuadTree;
    gIplQuadTree = 0;
}

// a streamed IPL: entities created, linked to their lods and added; parked car generators added.
// The first time (no bounds yet) the bounds are computed, grown, cached and put in the quad tree.
// 0x406140
bool LoadIpl_406140(int slot, char* data, int size) {
    CIplDef* d = gIplPool->flags[slot].free ? 0 : &gIplPool->objects[slot];
    if (!(d->left <= d->right && d->top <= d->bottom)) {
        bool ok = LoadIplAndBounds_405cc0(slot, data, size);
        if (ok) {
            float m = d->isLarge ? 350.0f : 200.0f;
            d->left -= m;
            d->right += m;
            d->top -= m;
            d->bottom += m;
            StoreIplBounds_5cd500(slot, *(CColAccelIplBounds*)d); // the col accel record is a copy of the CIplDef (0x34 bytes); ColAccel.h still has its own type
            gIplQuadTree->AddItem(d, d);
        }
        d->loaded = 1;
        return ok;
    }
    bool inInst = false;
    char** lods = 0;
    if (d->field_2a != -1)
        lods = (char**)gEntityIndexArrays[d->field_2a];
    if (!strncmp(data, "bnry", 4)) {
        CIplBinaryHeader* hdr = (CIplBinaryHeader*)data;
        if (hdr->numInstances > 0) {
            // raw: the binary IPL file image, sections at the header's byte offsets
            CFileObjectInstance* instances = (CFileObjectInstance*)(data + hdr->instancesOffset);
            for (unsigned i = 0; i < (unsigned)hdr->numInstances; i++) {
                CEntity* e = CreateEntityForInstance(&instances[i], 0);
                e->m_IplIndex = (char)slot;
                if (e->m_lodIndex == -1) // the file holds the lod's index here
                    e->m_lod = 0;
                else {
                    CEntity* lod = (CEntity*)lods[e->m_lodIndex];
                    e->m_lod = lod;
                    lod->m_numLodChildren++;
                }
                e->Add();
                AddEntityToIplRange(slot, e);
            }
        }
        if (hdr->numCarGens > 0) {
            // raw: the binary IPL file image
            CFileCarGenerator* carGens = (CFileCarGenerator*)(data + hdr->carGensOffset);
            for (unsigned i = 0; i < (unsigned)hdr->numCarGens; i++)
                AddCarGenerator_547920(&carGens[i], slot);
        }
    } else {
        for (char* l = ReadLineFromBuffer_547070(&data, &size); l; l = ReadLineFromBuffer_547070(&data, &size)) {
            if (!*l || *l == '#')
                continue;
            if (inInst) {
                if (l[0] == 'e' && l[1] == 'n' && l[2] == 'd')
                    inInst = false;
                else {
                    CEntity* e = LoadObjectInstance(l);
                    e->m_IplIndex = (char)slot;
                    if (e->m_lodIndex == -1) // the file holds the lod's index here
                        e->m_lod = 0;
                    else {
                        CEntity* lod = (CEntity*)lods[e->m_lodIndex];
                        e->m_lod = lod;
                        lod->m_numLodChildren++;
                    }
                    e->Add();
                    AddEntityToIplRange(slot, e);
                }
            } else if (l[0] == 'i' && l[1] == 'n' && l[2] == 's' && l[3] == 't')
                inInst = true;
        }
    }
    d->loaded = 1;
    return true;
}
void RequestModel_408b00(int id, int flags); // 0x408b00

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
float g_914058 = 0.0004f; // 0x914058
// 0x898fa0 target: ??__Eg_95bb00@@YAXXZ
float g_95bb00 = g_914058 * 10.0; // 0x95bb00
