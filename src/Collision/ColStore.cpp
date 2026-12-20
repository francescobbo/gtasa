// Boundary: unproven: objmap low confidence; collision store (slots, required cols, col pool, quad tree) and the global col models (0x89xxxx data).

#include "Common.h"
#include <stdlib.h>
#include "Maths.h"
#include "ColDef.h"
#include "ColPool.h"
#include "ColTrianglePlane.h"
#include "CompressedVector.h"
#include "DataGlobals.h"
#include "Matrix.h"
#include "Placeable.h"
#include "TrainNode.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "Ped.h"
#include "PlayerPed.h"
#include "Wanted.h"
#include <new>
#include "PedIntelligence.h"
#include "AutoPilot.h"
#include "MenuMgr.h"
#include "CarPathLink.h"
#include "QuadTreeNode.h"
#include "Vehicle.h"
#include "EventGroup.h"
#include "Camera.h"
#include "Entity.h"
#include "Timer.h"
#include "Vector.h"
#include "Vector2D.h"
#include "PathNode.h"
#include <math.h>
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Pool.h"
#include "StreamingInfo_407.h"
#include "ColModel.h"
#include "Task.h"
#include "events/EventClasses.h"
#include "BaseModelInfo.h"
#include "VehicleModelInfo.h"
#include "Zone.h"
#include "MissionCleanup.h"
#include "DataGlobalsC.h"
#include "Pools.h"
#include "PathFind.h"
#include "UnidentifiedObjects.h"
#include "ControllerCameraDrafts.h"

char gCheckCollisionPosn; // 0x9e0554 name: Android ColStore.cpp static gCheckCollisionPosn
CQuadTreeNode* gColQuadTree; // 0x9e0558
extern CVector gCollisionPosn; // 0x9e0568
extern float gGameAccelerationConst_ColStore4; // 0x91414c
void RequestModel(int id, int flags);         // 0x408b00
void StreamingRemoveModel(int id);                     // 0x408cd0
bool ColAccelIsCached(); // 0x5cd100
CColPool* gColPool; // 0x9e055c
void RequestModel(int id, int flags);                                  // 0x408b00
void LoadAllRequestedModels(bool onlyPriority);                        // 0x40fc00
void StreamingRemoveModel(int id);                                              // 0x408cd0
bool LoadColFirstTime_5cf6a0(const char* buf, int size, unsigned char slot);  // 0x5cf6a0
bool LoadColFromBuffer_5483f0(const char* buf, int size, unsigned char slot); // 0x5483f0
int gColEntityAreaCode; // 0x9e0550 name: Android ColStore.cpp static entityAreaCode
void LoadCollisionFile_5cf4d0(const char* file, int slot); // 0x5cf4d0
void SetCollisionRequired_41b250(float* pos, int area); // 0x41b250
void RequestModel(int id, int flags); // 0x408b00
extern char gIplLoadingDisabled;       // 0x95c796
CVector gCollisionPosn; // 0x9e0568 name: Android ColStore.cpp static gCollisionPosn
void StreamingRemoveModel(int id); // 0x408cd0
void SuspendCounter();                               // 0x57a7e0
void ResumeCounter();                                // 0x57a810
void LoadAllRequestedModels(bool onlyPriority); // 0x40fc00
void StoreColBounds(CColDef d);         // 0x5cd400
void LoadColBounds(CColDef* d);         // 0x5cd490
bool ColAccelIsCached();                     // 0x5cd100
void ColAccelLoad_5cd300();                  // 0x5cd300
// 0x899020 target: ??__EgGameAccelerationConstX10_ColStore4@@YAXXZ
float gGameAccelerationConstX10_ColStore4 = gGameAccelerationConst_ColStore4 * 10.0; // 0x9e054c
float gGameAccelerationConst_ColStore1 = 0.0004f; // 0x914160
// 0x899040 target: ??__EgGameAccelerationConstX10_ColStore1@@YAXXZ
float gGameAccelerationConstX10_ColStore1 = gGameAccelerationConst_ColStore1 * 10.0; // 0x9e0564
float gGameAccelerationConst_ColStore2 = 0.0004f; // 0x914170
// 0x899060 target: ??__EgGameAccelerationConstX10_ColStore2@@YAXXZ
float gGameAccelerationConstX10_ColStore2 = gGameAccelerationConst_ColStore2 * 10.0; // 0x9e0578
float gGameAccelerationConst_ColStore3 = 0.0004f; // 0x914188
// 0x899230 target: ??__EgGameAccelerationConstX10_ColStore3@@YAXXZ
float gGameAccelerationConstX10_ColStore3 = gGameAccelerationConst_ColStore3 * 10.0; // 0x9e0ba8
// names of gColModelBBox..gColModelWeapon: Android CTempColModels::ms_colModel<Name> (same order and setup)
CColModel gColModelBBox; // 0x9e057c: clump (hier) models' col model (0x5ce6c0)
// 0x89d190 target: ??__FgCutColModels@@YAXXZ
CColModel gCutColModels[20]; // 0x9e05b0
// 0x89d1b0 target: ??__FgColModelPed1@@YAXXZ
CColModel gColModelPed1; // 0x9e0970: ped models' col model (0x5d1e20)
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is Android's handlingMgr.h: static const GAME_ACCELERATION_CONST).
float gGameAccelerationConst_ColStore4 = 0.0004f; // 0x91414c
// 0x89d1c0 target: ??__FgColModelPed2@@YAXXZ
CColModel gColModelPed2; // 0x9e09a0
// 0x89d1d0 target: ??__FgColModelDoor1@@YAXXZ
CColModel gColModelDoor1; // 0x9e09d0
// 0x89d1e0 target: ??__FgColModelBumper1@@YAXXZ
CColModel gColModelBumper1; // 0x9e0a00
// 0x89d1f0 target: ??__FgColModelPanel1@@YAXXZ
CColModel gColModelPanel1; // 0x9e0a30
// 0x89d200 target: ??__FgColModelBonnet1@@YAXXZ
CColModel gColModelBonnet1; // 0x9e0a60
// 0x89d210 target: ??__FgColModelBoot1@@YAXXZ
CColModel gColModelBoot1; // 0x9e0a90
// 0x89d220 target: ??__FgColModelWheel1@@YAXXZ
CColModel gColModelWheel1; // 0x9e0ac0
// 0x89d230 target: ??__FgColModelBodyPart1@@YAXXZ
CColModel gColModelBodyPart1; // 0x9e0af0
// 0x89d240 target: ??__FgColModelBodyPart2@@YAXXZ
CColModel gColModelBodyPart2; // 0x9e0b20
// 0x89d250 target: ??__FgColModelWeapon@@YAXXZ
CColModel gColModelWeapon; // 0x9e0b50: weapon models' col model (0x5ce640)

struct PoolSlot_41b3a0;
struct PoolSlot_41bd90;

// streaming ids 25000.. are the col files
// 0x41b080
void RequestCol_41b080(int slot, int flags) { RequestModel(slot + 25000, flags); }

// 0x41b0a0
void RemoveCol_41b0a0(int slot) { StreamingRemoveModel(slot + 25000); }

// 0x41b0c0
int GetColFlags_41b0c0(int slot) { return gStreamingInfo[slot + 25000].flags; }

// col slot by name: always -1 in this build (every .col in an image gets a new slot)
// 0x41b0e0
int FindColSlot_41b0e0(const char*) { return -1; }

// copies the three floats of a position into gCollisionPosn
// 0x41b0f0
void AddCollisionNeededAtPosn(CVector* param_1) {
    // Keep retail's dword copy order: read z before setting the flag, then store z after it.
    memcpy(&gCollisionPosn.x, &param_1->x, sizeof(float));
    memcpy(&gCollisionPosn.y, &param_1->y, sizeof(float));
    unsigned int z;
    memcpy(&z, &param_1->z, sizeof(z));
    gCheckCollisionPosn = 1;
    memcpy(&gCollisionPosn.z, &z, sizeof(z));
    return;
}

// a collision slot (rect +0, required +0x29, interior +0x2b) is required if pos is inside it
// 0x41b120
void SetIfCollisionIsRequired_41b120(float* pos, void* item) {
    float* d = (float*)item;
    // separate early-outs, as the original: each comparison rejects a point outside the rect, and a NaN
    // passes every test (the `min <= pos && pos <= max` form rejects NaN)
    if (!gColEntityAreaCode && ((char*)d)[0x2b])
        return;
    if (pos[0] < d[0])
        return;
    if (pos[0] > d[2])
        return;
    if (pos[1] < d[3])
        return;
    if (pos[1] > d[1])
        return;
    ((char*)d)[0x29] = 1;
}

// 0x41b180
void MarkInteriorCollisionAtPoint(float* param_1, CColDef* param_2) {
    if ((((param_2->interior != '\0') && (param_2->left <= *param_1)) &&
         (*param_1 <= param_2->right)) &&
        (param_2->top <= param_1[1] && (param_1[1] <= param_2->bottom))) {
        param_2->required = 1;
    }
    return;
}

// the same with an 80 m margin, interiors only in an interior area
// 0x41b1d0
void SetIfCollisionIsRequiredReducedBB_41b1d0(float* pos, void* item) {
    float* d = (float*)item;
    if (d[0] - -80.0f <= pos[0] && pos[0] <= d[2] - 80.0f && d[3] - -80.0f <= pos[1] && pos[1] <= d[1] - 80.0f) {
        if (gColEntityAreaCode == 0) {
            if (((char*)d)[0x2b])
                return;
        } else if (!((char*)d)[0x2b])
            return;
        ((char*)d)[0x29] = 1;
    }
}

// marks the collision slots around pos as required (area -1: the player's)
// 0x41b250
void SetCollisionRequired_41b250(float* pos, int area) {
    void (*cb)(float*, void*);
    bool noPlayer = false; // no player: the current area, and no area test; one ForAllMatching call below
    if (area == -1) {
        CPlayerPed* p = FindPlayerPed(-1);
        if (!p) {
            gColEntityAreaCode = gCurrArea;
            cb = SetIfCollisionIsRequired_41b120;
            noPlayer = true;
        } else
            area = (unsigned char)(char)p->m_areaCode;
    }
    if (!noPlayer) {
        gColEntityAreaCode = area;
        cb = area == gCurrArea ? SetIfCollisionIsRequired_41b120
                               : SetIfCollisionIsRequiredReducedBB_41b1d0;
    }
    float v[2] = {pos[0], pos[1]};
    gColQuadTree->ForAllMatching(v, cb);
}

// the collision pool's accessors, out of line (the same code as the other pools')
// 0x41b2d0 target: ?GetIndex@?$ObjectPool@UCColDef@@@@QAEHPAUCColDef@@@Z
template int ObjectPool<CColDef>::GetIndex(CColDef* p);

// 0x41b2f0 target: ?GetAt@?$ObjectPool@UCColDef@@@@QAEPAUCColDef@@H@Z
template CColDef* ObjectPool<CColDef>::GetAt(int i);

// the collision pool's IsFreeAt, out of line (the same code as the building pool's 0x403f40)
// 0x41b310 target: ?IsFreeAt@?$ObjectPool@UCColDef@@@@QAE_NH@Z
template bool ObjectPool<CColDef>::IsFreeAt(int i);

// 0x41b330 target: ?GetId@?$ObjectPool@UCColDef@@@@QAEHH@Z
template int ObjectPool<CColDef>::GetId(int i);

// 0x41b350 target: ?SetFreeAt@?$ObjectPool@UCColDef@@@@QAEXH_N@Z
template void ObjectPool<CColDef>::SetFreeAt(int i, bool v);

// 0x41b380 target: ?SetIdAt@?$ObjectPool@UCColDef@@@@QAEXHE@Z
template void ObjectPool<CColDef>::SetIdAt(int i, unsigned char id);

// a streamed .col: the first time it also sets the slot's model id range; marks the slot loaded
// 0x41b3a0 target: ?Flush@?$ObjectPool@UPoolSlot_41b3a0@@@@QAEXXZ
template void ObjectPool<PoolSlot_41b3a0>::Flush();

// 0x41b3e0
// true when the collision pool slot is not flagged free (0x80) and its object address is non-null
bool Func_41b3e0(int slot) {
    CColPool* p = gColPool;
    CColDef* d = p->flags[slot].free ? 0 : &p->objects[slot];
    return d != 0;
}

// 0x41b410
// loads the collision file into the slot and marks the slot's field +0x28 loaded (a free slot writes
// through NULL, sic)
void LoadCollisionSlot(int slot, const char* file) {
    CColPool* p = gColPool;
    if (p->flags[slot].free) {
        LoadCollisionFile_5cf4d0(file, slot);
        ((char*)0)[0x28] = 1;
        return;
    }
    CColDef* d = &p->objects[slot];
    LoadCollisionFile_5cf4d0(file, slot);
    d->loaded = 1;
}

// 0x41b460
bool LoadCol(int slot, char* buf, int size) {
    CColDef* d = gColPool->flags[slot].free ? 0 : &gColPool->objects[slot];
    bool ok = d->minId > d->maxId ? LoadColFirstTime_5cf6a0(buf, size, (unsigned char)slot)
                                  : LoadColFromBuffer_5483f0(buf, size, (unsigned char)slot);
    if (ok) {
        d->loaded = 1;
        return true;
    }
    return false;
}

// unloads a col slot: the col data of the owned col models that came from it
// 0x41b4c0
void RemoveCol(int slot) {
    CColDef* d = gColPool->flags[slot].free ? 0 : &gColPool->objects[slot];
    d->loaded = 0;
    for (int i = d->minId; i <= d->maxId; i++) {
        CBaseModelInfo* mi = gModelInfos[i];
        if (!mi)
            continue;
        CColModel* col = mi->m_pColModel;
        if (col && (mi->m_nFlags & 0x80) && (unsigned char)col->m_colSlot == (unsigned)slot)
            col->RemoveCollisionVolumes();
    }
}

// one more reference to the col slot (a free slot reads through NULL, sic)
// 0x41b530
void AddColRef(int slot) {
    CColDef* d = gColPool->flags[slot].free ? 0 : &gColPool->objects[slot];
    d->refCount++;
}

// one reference less on the col slot (a free slot writes through NULL, sic)
// 0x41b560
void RemoveColRef(int slot) {
    CColDef* d = gColPool->flags[slot].free ? 0 : &gColPool->objects[slot];
    d->refCount--;
}

// 0x41b590
CColDef* GetColDef_41b590(int slot) { return gColPool->flags[slot].free ? 0 : &gColPool->objects[slot]; }

// widens the col slot's model id range by id
// 0x41b5b0
void IncludeModelIndex_41b5b0(int slot, int id) {
    CColDef* d = gColPool->flags[slot].free ? 0 : &gColPool->objects[slot];
    if (id < d->minId)
        d->minId = (short)id;
    if (id > d->maxId)
        d->maxId = (short)id;
}

static CVector* PosOf_41b5(CPlaceable* pl) {
    return pl->m_matrix ? &pl->m_matrix->pos : pl->m_placement.GetPos();
}

// collision slots around pos (20 s ahead of the player's vehicle unless noLookAhead), the pending extra
// position and the live mission entities are required; required ones are requested, the rest removed
// unless referenced or procedural
// 0x41b5f0
void LoadCollisionAt(CVector pos, char noLookAhead) {
    if (gIplLoadingDisabled)
        return;
    if (FindPlayerPed(-1) && !noLookAhead) {
        CVehicle* v = FindPlayerVehicle(-1, false);
        if (v) {
            pos.x = pos.x + v->m_vecMoveSpeed.x * 20.0;
            pos.y = 20.0 * v->m_vecMoveSpeed.y + pos.y;
        }
    }
    CPlayerPed* p = FindPlayerPed(-1);
    void (*cb)(float*, void*);
    if (!p) {
        cb = SetIfCollisionIsRequired_41b120;
        gColEntityAreaCode = gCurrArea;
    } else {
        gColEntityAreaCode = (unsigned char)(char)p->m_areaCode;
        cb = gColEntityAreaCode == gCurrArea ? SetIfCollisionIsRequired_41b120 : SetIfCollisionIsRequiredReducedBB_41b1d0;
    }
    float v2[2] = {pos.x, pos.y};
    gColQuadTree->ForAllMatching(v2, cb);
    if (gCheckCollisionPosn)
        SetCollisionRequired_41b250(&gCollisionPosn.x, gCurrArea);
    for (int k = 0; k < 0x4b; k++) {
        CMissionCleanup::Entry* m = &MissionCleanUp.e[k];
        int h = m->handle;
        CPhysical* e;
        if (m->type == 1) {
            if (gVehiclePool->GetFlagsByte(h >> 8) != (char)h)
                continue;
            e = (CPhysical*)&gVehiclePool->objects[h >> 8];
            if (!e || (e->m_typeStatus & 0xf8) == 0x28)
                continue;
        } else if (m->type == 2) {
            if (gPedPool->GetFlagsByte(h >> 8) != (char)h)
                continue; // the original goes on with a null entity, which the next test drops
            e = (CPhysical*)&gPedPool->objects[h >> 8];
            if (!e || ((CPed*)e)->m_pedState == 0x36 || ((CPed*)e)->m_pedState == 0x37)
                continue;
        } else
            continue;
        if (e->m_physicalFlags & 0x6000)
            continue;
        gColEntityAreaCode = e->m_areaCode;
        CVector* ep = PosOf_41b5(e);
        float w[2] = {ep->x, ep->y};
        gColQuadTree->ForAllMatching(w, SetIfCollisionIsRequiredReducedBB_41b1d0);
    }
    for (int i = 1; i < 0xff; i++) {
        CColDef* d = gColPool->flags[i].free ? 0 : &gColPool->objects[i];
        if (!d)
            continue;
        CColDef* b = d;
        if (!b->required && !b->procedural && d->refCount < 1) {
            if (b->loaded)
                StreamingRemoveModel(i + 25000);
        } else {
            if (!b->loaded)
                RequestModel(i + 25000, 0x18);
            b->required = 0;
        }
    }
    if (!noLookAhead)
        gCheckCollisionPosn = 0;
}

// required collision slots around pos (110 m inside their bounds) that are not loaded are loaded now
// 0x41b840
void LoadCollisionNow(CVector* pos) {
    if (gIplLoadingDisabled)
        return;
    if (FindPlayerPed(-1) && (unsigned char)(char)FindPlayerPed(-1)->m_areaCode != gCurrArea)
        return;
    CPlayerPed* p = FindPlayerPed(-1);
    void (*cb)(float*, void*);
    if (!p) {
        cb = SetIfCollisionIsRequired_41b120;
        gColEntityAreaCode = gCurrArea;
    } else {
        gColEntityAreaCode = (unsigned char)(char)p->m_areaCode;
        cb = gColEntityAreaCode == gCurrArea ? SetIfCollisionIsRequired_41b120 : SetIfCollisionIsRequiredReducedBB_41b1d0;
    }
    float v2[2] = {pos->x, pos->y};
    gColQuadTree->ForAllMatching(v2, cb);
    for (int i = 1; i < 0xff; i++) {
        CColDef* d = gColPool->flags[i].free ? 0 : &gColPool->objects[i];
        CColDef* b = d;
        if (!d || !b->required)
            continue;
        float w[2] = {pos->x, pos->y};
        if (((CRect*)d)->IsPointInside(w, -110.0f) && gStreamingInfo[i + 25000].loadState != 1) {
            RequestModel(i + 25000, 0x18);
            if (!gCamera.GetScreenFadeStatus())
                gMenu.ShowMessage("LOADCOL", 0, 0);
            SuspendCounter();
            LoadAllRequestedModels(true);
            ResumeCounter();
        }
        b->required = 0;
    }
}

// requests every collision slot (1..0xfe) marked required that contains pos (110 m margin)
// 0x41b9c0
void RequestCollision(float* pos, int area) {
    SetCollisionRequired_41b250(pos, area);
    for (int i = 1; i < 255; ++i) {
        CColPool* pool = gColPool;
        CColDef* d = &pool->objects[i];
        if (pool->flags[i].free || !d || !d->required)
            continue;
        if (d->left - -110.0 <= pos[0] && pos[0] <= d->right - 110.0 && d->top - -110.0 <= pos[1] && pos[1] <= d->bottom - 110.0)
            RequestModel(i + 25000, 0x18);
        d->required = 0;
    }
}

// 0x41baa0
bool HasCollisionLoaded(float* pos, int area) {
    SetCollisionRequired_41b250(pos, area);
    for (int i = 1; i < 0xff; ++i) {
        CColPool* pool = gColPool;
        if (pool->flags[i].free)
            continue;
        CColDef* d = &pool->objects[i];
        if (!d || !d->required)
            continue;
        d->required = 0;
        if (d->left + 110.0 <= pos[0] && pos[0] <= d->right - 110.0 &&
            d->top + 110.0 <= pos[1] && pos[1] <= d->bottom - 110.0 &&
            !d->loaded) {
            for (; i < 0xff; ++i) {
                pool = gColPool;
                if (!pool->flags[i].free && &pool->objects[i])
                    pool->objects[i].required = 0;
            }
            return false;
        }
    }
    return true;
}

// removes every col file that is not kept (streaming flags 2 / 4)
// 0x41bbb0
void RemoveUnusedCollision() {
    for (int i = 1; i < 0xff; i++) {
        if (gColPool->GetAt(i) && !(gStreamingInfo[i + 25000].flags & 6))
            StreamingRemoveModel(i + 25000);
    }
}

// loads every collision file once (request, load, remove), so the col models get their bounds
// 0x41bc10
void LoadAllCollision_41bc10() {
    for (int i = 1; i < 0xff; i++) {
        if (gColPool->GetAt(i)) {
            RequestModel(i + 25000, 0);
            LoadAllRequestedModels(false);
            StreamingRemoveModel(i + 25000);
        }
    }
}

// col slots 1..254: bounds grown by 120 and cached (or taken from the cache), then put in the quad tree
// 0x41bc70
void SetupColBounds() {
    CColPool* p = gColPool;
    for (int i = 1; i < 0xff; i++) {
        if (p->flags[i].free)
            continue;
        CColDef* d = &p->objects[i];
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
        gColQuadTree->AddItem(d, d);
        p = gColPool;
    }
}

// 0x41bd30
CColPool::CColPool(int n, const char*) {
    objects = new CColDef[n];
    flags = new PoolFlags[n];
    ownsArrays = true;
    size = n;
    firstFree = -1;
    for (int i = 0; i < n; i++) {
        flags[i].free = 1;
        flags[i].id = 0;
    }
}

template struct ObjectPool<CColDef>;

// 0x41bd90 target: ?Flush@?$ObjectPool@UPoolSlot_41bd90@@@@QAEXXZ
template void ObjectPool<PoolSlot_41bd90>::Flush();

// 0x41bdd0 target: ?New@?$ObjectPool@UCColDef@@@@QAEPAUCColDef@@XZ

// 0x41be30 target: ?Delete@?$ObjectPool@UCColDef@@@@QAEXPAUCColDef@@@Z
template void ObjectPool<CColDef>::Delete(CColDef* p);

// new collision slot named name (empty bounds; flags from the name); returns its index
// 0x41be60 target: ?ScalarDeleting@?$ObjectPool@UCColDef@@@@QAEPAU1@D@Z
template ObjectPool<CColDef>* ObjectPool<CColDef>::ScalarDeleting(char flags);

// 0x41bed0
int AddColSlot_41bed0(const char* name) {
    CColDef* d = gColPool->New();
    d->left = 1000000.0f;
    d->top = 1000000.0f;
    d->right = -1000000.0f;
    d->loaded = 0;
    d->required = 0;
    d->procedural = 0;
    d->interior = 0;
    d->bottom = -1000000.0f;
    d->minId = 0x7fff;
    d->maxId = -0x8000;
    d->refCount = 0;
    if (!_stricmp(name, "procobj") || !_stricmp(name, "proc_int") || !_stricmp(name, "proc_int2"))
        d->procedural = 1;
    if (!_strnicmp(name, "int_la", 6) || !_strnicmp(name, "int_sf", 6) || !_strnicmp(name, "int_veg", 7) ||
        !_strnicmp(name, "int_cont", 8) || !_strnicmp(name, "gen_int1", 8) || !_strnicmp(name, "gen_int2", 8) ||
        !_strnicmp(name, "gen_int3", 8) || !_strnicmp(name, "gen_int4", 8) || !_strnicmp(name, "gen_int5", 8) ||
        !_strnicmp(name, "gen_intb", 8) || !_strnicmp(name, "savehous", 8) || !_stricmp(name, "props") ||
        !_stricmp(name, "props2") || !_strnicmp(name, "levelmap", 8) || !_strnicmp(name, "stadint", 7))
        d->interior = 1;
    return (int)(d - gColPool->objects);
}

// 0x41c0c0
// frees col slot `slot` (name from behaviour): unloads its models if it is loaded, drops it from the quad
// tree, marks the pool slot free. sic: a free slot reads and writes through NULL (as in the original).
void FreeColSlot_41c0c0(int slot) {
    CColDef* d = gColPool->flags[slot].free ? 0 : &gColPool->objects[slot];
    if (d->loaded)
        RemoveCol(slot);
    d = gColPool->flags[slot].free ? 0 : &gColPool->objects[slot];
    gColQuadTree->DeleteItem(d);
    gColPool->Delete(gColPool->flags[slot].free ? 0 : &gColPool->objects[slot]);
}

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
    gCheckCollisionPosn = 0;
    r.top = -3000.0f;
    r.right = 3000.0f;
    r.bottom = 3000.0f;
    if (!gColPool)
        gColPool = new CColPool(0xff, "CollisionFiles");
    AddColSlot_41bed0("generic");
    CQuadTreeNode* n = new CQuadTreeNode(r, 3);
    gColQuadTree = n;
}

// frees every used col slot, then the col pool and the quad tree (name from the caller's Collision/CollisionTests.cpp)
// 0x41c260
void Func_41c260_4149() {
    for (int i = 0; i < 255; i++) {
        if (!gColPool->flags[i].free && &gColPool->objects[i])
            FreeColSlot_41c0c0(i);
    }
    CColPool* pool = gColPool;
    if (pool) {
        pool->Flush();
        operator delete(pool);
    }
    CQuadTreeNode* q = gColQuadTree;
    gColPool = 0;
    delete q;
    gColQuadTree = 0;
}

// 0x41c310
// x * 128 to an integer (the tail call goes to __ftol2_sse, 0x853e30); no caller in the exe
int Func_41c310(float x) { return (int)(x * 128.0); }

// 0x41c330
// x * 4096 to an integer (tail-calls __ftol2_sse like 0x41c310); no caller in the exe
int Func_41c330(float x) { return (int)(x * 4096.0); }

// 0x899080 target: ??__EgColModelBBox@@YAXXZ

// 0x8990a0 target: ??__EgCutColModels@@YAXXZ

// 0x8990d0 target: ??__EgColModelPed1@@YAXXZ

// global collision models (static initializers)
// 0x8990f0 target: ??__EgColModelPed2@@YAXXZ

// Eight global collision models (used by CModelInfo::Initialise 0x4d0a90 for the generic models).
// 0x899110 target: ??__EgColModelDoor1@@YAXXZ

// 0x899130 target: ??__EgColModelBumper1@@YAXXZ

// 0x899150 target: ??__EgColModelPanel1@@YAXXZ

// 0x899170 target: ??__EgColModelBonnet1@@YAXXZ

// 0x899190 target: ??__EgColModelBoot1@@YAXXZ

// 0x8991b0 target: ??__EgColModelWheel1@@YAXXZ

// 0x8991d0 target: ??__EgColModelBodyPart1@@YAXXZ

// 0x8991f0 target: ??__EgColModelBodyPart2@@YAXXZ

// 0x899210 target: ??__EgColModelWeapon@@YAXXZ

// 0x89d180 target: ??__FgColModelBBox@@YAXXZ
