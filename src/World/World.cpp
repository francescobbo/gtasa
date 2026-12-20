#include "Common.h"
#include "rw_min.h"
#include "Vector.h"
#include "Pickups.h"
#include "ModelIndices.h"
#include "DataGlobals.h"
#include "PedModelInfo.h"
#include "GroupMembers.h"
#include "PedIntelligence.h"
#include "EventGroup.h"
#include <windows.h>
#include "Object.h"
#include "ColModel.h"
#include "ColData.h"
#include "ColLine.h"
#include "Ped.h"
#include "Vehicle.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "Zone.h"
#include "Text.h"
#include "Wanted.h"
#include "ColSphere.h"
#include "ColBox.h"
#include "FxManager.h"
#include "events/EventClasses.h"
#include "DamageCalc.h"
#include "tasks/TaskComplexClasses.h"
#include "PedIntelligence.h"
#include "Membership.h"
#include "PlayerData.h"
#include "PlayerInfo.h"
#include "PlayerPed.h"
#include "tasks/TaskSimpleClasses.h"
#include "FireMgr.h"
#include "ColLine.h"
#include "BaseModelInfo.h"
#include "StaticObjects.h"
#include "ColPoint.h"
#include "PathFind.h"
#include "PathNode.h"
#include "LoadMonitor.h"
#include "Timer.h"
#include "Sector.h"
#include "IkMgr.h"
#include "PedGroup.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Pools.h"
#include "World.h"
#include "CollisionTests.h"
#include "events/EventGlobalGroup.h"
CEntity* CWorld::pIgnoreEntity; // 0xc100b0

unsigned short MI_FIRE_HYDRANT = 65535; // 0x93fe1c

// Unit 0x57c2e0-0x585a10 (split from FindPlayer.cpp; start: low objmap boundary): world add / remove and more.
char gSecondShift; // 0xc100b4
char gProcessCutsceneOnly; // 0xc100b5 name: Android CWorld::bProcessCutsceneOnly
char bForceProcessControl; // 0xc100b6 name: gta-reversed CWorld::bForceProcessControl (set around the second pass over postponed moving entities)
extern char gNoMoreCollisionTorque;             // 0xc100ba
extern char gDoingCarCollisions;             // 0xc100bb
void Func_405f90();               // 0x405f90
extern CText gText;               // 0x949960
float g_c100ac; // 0xc100ac
char g_c100b7; // 0xc100b7
extern char g_c100b8;             // 0xc100b8
char g_c100b9; // 0xc100b9

extern unsigned short gScanCode; // 0xc100c0 defined in WeaponProjectiles.cpp: a definition here changes the code of 0x57c580
int CWorld::ms_iProcessLineNumCrossings; // 0xc100a8 (sum of 0x9dd148 per hit)
extern int gNumLineSphereTests;     // 0x9dd148 (placeholder meaning)
extern CPtrListDouble gListMovingEntityPtrs;     // 0xc100cc (defined below)
extern CPtrListDouble gListObjectsWithControlCode; // 0xc2e000 (defined below)
bool IsModelGarageDoor(int model); // 0x44bae0
extern unsigned char gCurCamColVars;     // 0x93eb11 (placeholder: compared with 10)
void RemovePedFromWorld(CEntity* e);   // 0x62e8f0
bool Func_57c8b0(CPtrNode** list, CColLine* line, void* point, bool flags, int* stored); // 0x57c8b0
bool TestLineOfSightColModel(const float* line, const CMatrix* m, const CColModel* cm, char seeThrough, char shootThrough); // 0x415e40
void RemovePedFromWorld(CEntity* e); // 0x62e8f0
// bit 5 of every vehicle's +0x42a set to on
CColPoint gaTempSphereColPoints[32]; // 0xc2e588 (32 contact points, ColPoint.h)
extern unsigned char gCurCamColVars;                                                                                      // 0x93eb11
void Func_76b9f0();                                                                                                 // 0x76b9f0
int gVehicleSlotModels_c0fef0[110]; // 0xc0fef0
// a collision line (0x20 bytes) between two points
// the collision model / data locals of 0x5801d0 (layouts in include/ColData.h, ColModel.h; ctors by address)
bool ProcessLineOfSightColModel2(const float* line, const CMatrix* m, const CColModel* col, CColPoint* colPoint, float* dist, char a5, char a6); // 0x416040
extern unsigned char gCurCamColVars;                                                                                      // 0x93eb11
void Func_4b3ac0();                 // 0x4b3ac0
void Func_4ba570();                 // 0x4ba570
void PruneAllReferences();          // 0x568fb0
void UpdateCarRecordings();         // 0x45ec20
void Func_6cc840();                 // 0x6cc840
void ProcessScriptedTaskRecords();                 // 0x624f50
void ProcessPedGroups();            // 0x6184a0
extern char gCutsceneRunning;                   // 0xbd6f3d
extern char gSecondShift;                   // 0xc100b4
extern char gProcessCutsceneOnly;                   // 0xc100b5
extern char bForceProcessControl;       // 0xc100b6
extern char gNoMoreCollisionTorque;                   // 0xc100ba
extern float gTimeStep;                 // 0xc0fd50
float gSpeedDampingBase = 0.707f; // 0x94089c (base of the per-step speed damping)
float gFloat_9408d4 = 0.2f; // 0x9408d4
float gFloat_9408d0 = 3000.0f; // 0x9408d0
extern float gTimeStep;                                                                    // 0xc0fd50
bool IsGlassModel(CEntity* e);                                                                // 0x46f6c0
void Func_739e30(CObject* o, CVector pos);                                                    // 0x739e30
CVehicle* SlowVehicleAtPathNode(CVehicle* p0); // 0x425790
bool ProcessSphereBox(const float* s, const CColBox* box, CColPoint* cp, float* minDistSq);        // 0x410a70
float DotProduct(const CVector& a, const CVector& b); // 0x410150
void ReportCrime(int type, CEntity* victim, CPed* by); // 0x541920
bool GenerateDamageEvent(CPed* ped, CEntity* by, int weapon, int damage, int piece, int dir); // 0x76d6f0 cdecl
CEntity* Func_57f3f0(CPtrNode** list, CVector centre, float radius, CEntity* ignore, bool checkTime); // 0x57f3f0
bool IsPointInsideAnyGarage(const CVector* p); // 0x44b7e0 (visible on screen)
char IsKeptCar(CVehicle* v); // 0x425660
void Func_44d740(CVehicle* param_1);                             // 0x44d740
void RemoveKeptCar(CEntity* v);                               // 0x425690
void Func_5b8ae0(CVector centre, float radius); // 0x5b8ae0
extern CFireMgr gFireManager;                              // 0xbff250
void Func_57fba0(CVector pos, float radius); // 0x57fba0
void Func_7697b0(float x, float y, float z, float r);      // 0x7697b0
void RemoveAllProjectiles();                                        // 0x76cc60
void TidyUpShadows();                                        // 0x746ee0
bool Func_5801d0(CPtrNode** list, CColLine* line, CColPoint* colPoint, float* dist, CEntity** hit, bool a5, bool a6, bool a7); // 0x5801d0
extern float g_c100ac;                                                                                                    // 0xc100ac (grows the col models in 0x5801d0)
extern char g_c100b7;                                                                                                     // 0xc100b7
extern char g_c100b9;                                                                                                     // 0xc100b9
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is Android's handlingMgr.h: static const GAME_ACCELERATION_CONST).
float gGameAccelerationConst_World1 = 0.0004f; // 0x940894
// 0x89ae20 target: ??__EgGameAccelerationConstX10_World1@@YAXXZ
float gGameAccelerationConstX10_World1 = gGameAccelerationConst_World1 * 10.0; // 0xc0fee8
float gGameAccelerationConst_World2 = 0.0004f; // 0x9408b0
// 0x89ae40 target: ??__EgGameAccelerationConstX10_World2@@YAXXZ
float gGameAccelerationConstX10_World2 = gGameAccelerationConst_World2 * 10.0; // 0xc100c8
float gSnookerTableBounds[6] = {2497.7925f, -1670.3999f, 13.19f, 2495.8525f, -1671.4099f, 12.9f}; // 0x9408b8 a box: maximum x, y, z, then minimum x, y, z (script command 0x830 sets it; CPhysical 0x558b70 keeps entities inside)
// 0x89ae90 target: ??__EgSectors@@YAXXZ
// 0x89d790 target: ??__FgSectors@@YAXXZ
CSector gSectors[14400]; // 0xc103f0
// 0x89aec0 target: ??__EgRepeatSectors@@YAXXZ
// 0x89d7b0 target: ??__FgRepeatSectors@@YAXXZ
CRepeatSector gRepeatSectors[256]; // 0xc2c5f0
// 0x440de0 target: ??0CPtrList@@QAE@XZ
// 0x440b70 target: ??1CPtrList@@QAE@XZ
// 0x89aef0 target: ??__EgLodLists@@YAXXZ
// 0x89d730 target: ??__FgLodLists@@YAXXZ
CPtrList gLodLists[900]; // 0xc2d1f0
// names from gta-reversed's CWorld::ms_listMovingEntityPtrs and ms_listObjectsWithControlCode
// 0x89af20 target: ??__EgListMovingEntityPtrs@@YAXXZ
// 0x89d750 target: ??__FgListMovingEntityPtrs@@YAXXZ
CPtrListDouble gListMovingEntityPtrs; // 0xc100cc
// 0x89af30 target: ??__EgListObjectsWithControlCode@@YAXXZ
// 0x89d760 target: ??__FgListObjectsWithControlCode@@YAXXZ
CPtrListDouble gListObjectsWithControlCode; // 0xc2e000
int gNumColPoints_c100c4; // 0xc100c4 hits stored in gaTempSphereColPoints (max 32)
extern int gCutsceneState;         // 0xbd6f38
extern char gStatNameBuf[356];                // 0xbfe9b0 debug message buffer
void ShutdownIplStore();                    // 0x406060
void ConvertAllObjectsToDummyObjects();                    // 0x634370
void CheckPoolsEmpty();                    // 0x567550
void DeleteCutsceneData();                    // 0x4e0060
void DeleteAllTempObjects();                    // 0x5b8a00
void DeleteAllMissionObjects();                    // 0x5b8a70
bool TestSphereBox(const float* sphere, const float* box); // 0x4109f0
bool GenerateDamageEvent(CPed* ped, CEntity* by, int weapon, int damage, int piece, int dir); // 0x76d6f0
void FindObjectsByPositionInRange(CVector* c, float r, bool a2, short* count, short max, CEntity** out, bool a6, bool a7, bool a8, bool a9, bool a10); // 0x57dc80
bool IsTag(CEntity* e);                                                                                                                 // 0x4a3130
unsigned char GetTagAlpha(CEntity* e);                                                                                                                      // 0x4a3410 the glass's alpha
void SetTagAlpha(CEntity* e, unsigned char a);                                                                                                      // 0x4a3340 sets it
short gAlphaStep = 8; // 0x9408a0 alpha step
void TriggerExplosionSectorList(CPtrNode** list, CVector* pos, float radius, float force, CEntity* ignore, CEntity* creator,
                 bool a6, float a7); // 0x580a90
CSector* GetSector(int x, int y); // 0x407410 (clamps x, y to 0..119)

// 0x57c310
CEntity* Func_57c310(int a0) { return gCutsceneObjects[a0]; }

// 0x57c2e0 target: ??1CPtrListDouble@@QAE@XZ
// 0x57c370 target: ??0CPtrListDouble@@QAE@XZ

// 0x57c380
CRepeatSector::CRepeatSector() {}

// 0x57c3a0
CRepeatSector::~CRepeatSector() {}

// 0x57c3b0
void Func_57c3b0() {
    g_c100ac = 0.0f;
    g_c100b9 = 0;
    g_c100b8 = 0;
    g_c100b7 = 0;
    CWorld::pIgnoreEntity = 0;
}

// 0x57c3d0
void Func_57c3d0() {
    g_c100ac = 0.0f;
    gDoingCarCollisions = 0;
    gNoMoreCollisionTorque = 0;
    g_c100b9 = 0;
    g_c100b8 = 0;
    g_c100b7 = 0;
    bForceProcessControl = 0;
    gProcessCutsceneOnly = 0;
    gSecondShift = 0;
    CWorld::pIgnoreEntity = 0;
    Func_405f90();
}

// CWorld add: rw matrix brought up to date, the entity put in its sectors; moving entities (not
// buildings / dummies, not static, not flag 0x40000) also go into the moving list
// 0x57c410
void WorldAdd(CEntity* e) {
    RwObject* rw = e->m_rwObject;
    if (rw) {
        RwMatrix* m = &rw->parent->modelling;
        if (e->m_matrix)
            e->m_matrix->UpdateRwMatrix(m);
        else
            e->m_placement.UpdateRwMatrix(m);
    }
    e->UpdateRwFrame();
    e->Add();
    unsigned char t = e->m_typeStatus & 7;
    if (t != 1 && t != 5 && !(e->m_flags & 4) && !(e->m_flags & 0x40000))
        ((CPhysical*)e)->AddToMovingList();
}

// CWorld remove: out of its sectors; vehicles, peds and objects also out of the moving list
// 0x57c480
void WorldRemove(CEntity* e) {
    e->Remove();
    unsigned char t = e->m_typeStatus & 7;
    if (t <= 1)
        return;
    // Keep the two comparisons emitted by the original compiler.
    __assume(t <= 7);
    if (t < 5)
        ((CPhysical*)e)->RemoveFromMovingList();
}

inline unsigned short& ScanCode_57c(CEntity* e) { return e->m_ScanCode; } // CEntity +0x2c as a short
// the list heads of sector i: buildings, dummies (the sector scans take a double list as a single one: both start with the head)
inline CPtrNode** SectorHeads(int i) { return &gSectors[i].buildings.head; }
// the list heads of repeat sector i: vehicles, peds, objects
inline CPtrNode** RepeatHeads(int i) { return &gRepeatSectors[i].lists[0].AsPtrList()->head; }
// line test against the entities of one sector list (new scan code, flag bit 0, not the ignored one):
// the nearest hit's entity, distance and col point; true when it got nearer
// 0x57c4b0
bool Func_57c4b0(CPtrNode** list, CColLine* line, CColPoint* colPoint, float* dist, CEntity** hit, bool a5, CStoredCollPoly* stored) {
    float best = *dist;
    for (CPtrNode* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (ScanCode_57c(e) != gScanCode && (e->m_flags & 1) && e != CWorld::pIgnoreEntity) {
            ScanCode_57c(e) = gScanCode;
            if (!e->m_matrix) {
                e->AllocateMatrix();
                e->m_placement.UpdateMatrix(e->m_matrix);
            }
            CMatrix* m = e->m_matrix;
            if (ProcessLineOfSightColModel(&line->start.x, m, e->GetColModel(), colPoint, &best, a5, false, stored)) {
                *hit = e;
                CWorld::ms_iProcessLineNumCrossings += gNumLineSphereTests;
            }
        }
    }
    if (best < *dist) {
        *dist = best;
        return true;
    }
    return false;
}

// 0x57c580
void MarkCollidableEntitiesScanned_57c580(CPtrNode** list) {
    CPtrNode* node = *list;
    if (node) {
        unsigned short code = gScanCode;
        do {
            CEntity* entity = (CEntity*)node->item;
            node = node->next;
            if (ScanCode_57c(entity) != code && (entity->m_flags & 1)) {
                ScanCode_57c(entity) = code;
                code = gScanCode;
            }
        } while (node);
    }
}

// unless 0xc0fd7d is set: 0x61dd90 for every ped in the list at 0xc100cc
// 0x57c620
void Func_57c620() {
    if (CTimer::bSkipProcessThisFrame)
        return;
    for (CPtrNodeDouble* n = gListMovingEntityPtrs.first; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (((char)e->m_typeStatus & 7) == 3)
            ((CPed*)e)->GetIntelligence()->ProcessAfterPreRender();
    }
}

static inline void ClearList_57c(CPtrNode* n) {
    for (; n; n = n->next)
        ((CEntity*)n->item)->m_ScanCode = 0;
}
// every entity's scan code cleared (before the 16-bit scan code wraps)
// 0x57c660
void ClearScanCodes() {
    CPtrNode** p = SectorHeads(0);
    for (; (intptr_t)p < (intptr_t)(SectorHeads(0) + 120 * 120 * 2); p += 2) {
        ClearList_57c(p[0]);
        ClearList_57c(p[1]);
    }
    p = RepeatHeads(0);
    for (; (intptr_t)p < (intptr_t)(RepeatHeads(0) + 16 * 16 * 3); p += 3) {
        ClearList_57c(p[0]);
        ClearList_57c(p[1]);
        ClearList_57c(p[2]);
    }
}

// entities of a sector list (new scan code) within radius of pos (2D when flat), up to max, into out
// 0x57c700
void Func_57c700(CPtrNode** list, CVector* pos, float radius, bool flat, short* count, short max, CEntity** out) {
    radius = radius * radius;
    for (CPtrNode* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (ScanCode_57c(e) == gScanCode)
            continue;
        ScanCode_57c(e) = gScanCode;
        CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        CVector d;
        d.x = pos->x - p->x;
        d.y = pos->y - p->y;
        d.z = pos->z - p->z;
        float m = flat ? d.x * d.x + d.y * d.y : d.x * d.x + d.y * d.y + d.z * d.z;
        if (m < radius && *count < max) {
            if (out)
                out[*count] = e;
            ++*count;
        }
    }
}

// the same for one model index only
// 0x57c7d0
void Func_57c7d0(int model, CPtrNode** list, CVector* pos, float radius, bool flat, short* count, short max, CEntity** out) {
    radius = radius * radius;
    for (CPtrNode* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (ScanCode_57c(e) == gScanCode)
            continue;
        ScanCode_57c(e) = gScanCode;
        if (e->m_modelIndex != model)
            continue;
        CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        CVector d;
        d.x = pos->x - p->x;
        d.y = pos->y - p->y;
        d.z = pos->z - p->z;
        float m = flat ? d.x * d.x + d.y * d.y : d.x * d.x + d.y * d.y + d.z * d.z;
        if (m < radius && *count < max) {
            if (out)
                out[*count] = e;
            ++*count;
        }
    }
}

// by the model's (+0x160) byte +0x1e: 0 always, 1 when >= 10, 2 never, 3 when < 10; false when 0x44bae0
// 0x57d140
bool IsObjectIgnored(CEntity* e) {
    int modelIndex = e->m_modelIndex;
    if (IsModelGarageDoor(modelIndex))
        return false;
    bool lt = gCurCamColVars < 10;
    switch (((CObject*)e)->m_objectData->cameraAvoid) {
        case 0: return true;
        case 1: return !lt;
        case 2: return false;
        case 3: return lt;
    }
    return true;
}

// 0x57cbd0
void RemoveEntityFromWorld_57cbd0(CEntity* entity) {
    if ((entity->m_typeStatus & 7) != 3) {
        WorldRemove(entity);
        delete entity;
    } else if ((CEntity*)FindPlayerPed(-1) == entity) {
        WorldRemove(entity);
    } else {
        RemovePedFromWorld(entity);
    }
}

// index of the player whose ped is p, -1 when none
// 0x57d1a0
int Func_57d1a0(CPed* p) {
    int i = 0;
    // The original compares the record addresses as signed 32-bit values.
    for (CPlayerInfo* r = gPlayerInfos; (intptr_t)r < (intptr_t)(gPlayerInfos + 2); r++, i++)
        if (r->m_ped == p)
            return i;
    return -1;
}

// Index of the player whose remote vehicle matches, or -1.
// 0x57d1d0
int FindPlayerByRemoteVehicle(CVehicle* vehicle) {
    int i = 0;
    for (CVehicle** r = &gPlayerInfos[0].m_pRemoteVehicle; (intptr_t)r < (intptr_t)&gPlayerInfos[2].m_pRemoteVehicle; r += 100, ++i)
        if (*r == vehicle)
            return i;
    return -1;
}

// Index of the player whose ped points to this vehicle, or 0.
// 0x57d200
int FindPlayerByPedVehicle(CVehicle* vehicle) {
    int i = 0;
    for (CPlayerInfo* r = gPlayerInfos; (intptr_t)r < (intptr_t)(gPlayerInfos + 2); r++, ++i) {
        CPed* ped = (CPed*)r->m_ped;
        if (ped && ((intptr_t)ped->m_pVehicle) == (intptr_t)vehicle)
            return i;
    }
    return 0;
}

// 0x57d6b0
bool ProcessSectorLine_57d6b0(CPtrNode** sectors, CPtrNode** repeat, CColLine* line, void* point,
                              bool buildings, bool vehicles, bool peds, bool objects, bool dummies,
                              bool flags, int* stored) {
    bool hit = false;
    if (buildings && Func_57c8b0(sectors, line, point, flags, stored))
        hit = true;
    if (vehicles && Func_57c8b0(repeat, line, point, flags, stored))
        hit = true;
    if (peds && Func_57c8b0(repeat + 1, line, point, flags, stored))
        hit = true;
    if (objects && Func_57c8b0(repeat + 2, line, point, flags, stored))
        hit = true;
    if (dummies && Func_57c8b0(sectors + 1, line, point, flags, stored))
        hit = true;
    return hit;
}

// line test over a sector's buildings (+0) / dummies (+4) and its repeat sector's vehicles, peds,
// objects (+0, +4, +8); true on a hit (distance below 1)
// 0x57d780
bool Func_57d780(CPtrNode** sector, CPtrNode** repeat, CColLine* line, CColPoint* colPoint, CEntity** hit,
                 bool buildings, bool vehicles, bool peds, bool objects, bool dummies, bool a10, CStoredCollPoly* a11) {
    float dist = 1.0f;
    if (buildings)
        Func_57c4b0(sector, line, colPoint, &dist, hit, a10, a11);
    if (vehicles)
        Func_57c4b0(repeat, line, colPoint, &dist, hit, a10, a11);
    if (peds)
        Func_57c4b0(repeat + 1, line, colPoint, &dist, hit, a10, a11);
    if (objects)
        Func_57c4b0(repeat + 2, line, colPoint, &dist, hit, a10, a11);
    if (dummies)
        Func_57c4b0(sector + 1, line, colPoint, &dist, hit, a10, a11);
    if (dist < 1.0f)
        return true;
    return false;
}

// the entity's rw frame matrix from its matrix (or placement), then the frame update
static inline void UpdateRW_57d(CEntity* e) {
    RwObject* rw = e->m_rwObject;
    if (rw) {
        RwMatrix* m = &rw->parent->modelling;
        if (e->m_matrix)
            e->m_matrix->UpdateRwMatrix(m);
        else
            e->m_placement.UpdateRwMatrix(m);
    }
    e->UpdateRwFrame();
}
// vehicles with +0xfc set (copied to +0x128) and objects with +0xfc set get 0x557f10 and a fresh rw
// frame; objects are taken out of the world and put back around it
// 0x57da00
void Func_57da00() {
    ObjectPool<CVehiclePoolSlot>* pool = gVehiclePool;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i].free)
            continue;
        CPhysical* e = &pool->objects[i];
        if (!e || !e->m_attachedTo)
            continue;
        e->m_ignoredCollisionEntity = (CEntity*)(intptr_t)e->m_attachedTo;
        e->UpdateAttachedPosition();
        UpdateRW_57d(e);
    }
    ObjectPool<CCutsceneObject>* opool = gObjectPool;
    for (int i = opool->size; i;) {
        i--;
        if (opool->flags[i].free)
            continue;
        CPhysical* e = &opool->objects[i];
        if (!e || !e->m_attachedTo)
            continue;
        e->Remove();
        unsigned char t = e->m_typeStatus & 7;
        if (t > 1 && t < 5)
            e->RemoveFromMovingList();
        e->UpdateAttachedPosition();
        UpdateRW_57d(e);
        UpdateRW_57d(e); // sic: twice
        e->Add();
        t = e->m_typeStatus & 7;
        if (t != 1 && t != 5 && !(e->m_flags & 4) && !(e->m_flags & 0x40000))
            e->AddToMovingList();
    }
}

// false when the line hits an entity of the list (new scan code, flag bit 0, not the ignored one;
// with checkTime, entities 0x57d140 rejects are skipped)
// 0x57db90
bool Func_57db90(CPtrNode** list, CColLine* line, bool a2, bool checkTime) {
    for (CPtrNode* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (ScanCode_57c(e) == gScanCode || !(e->m_flags & 1))
            continue;
        ScanCode_57c(e) = gScanCode;
        if (e == CWorld::pIgnoreEntity)
            continue;
        if (checkTime && IsObjectIgnored(e))
            continue;
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix(e->m_matrix);
        }
        CMatrix* m = e->m_matrix;
        if (TestLineOfSightColModel(&line->start.x, m, e->GetColModel(), a2, 0))
            return false;
    }
    return true;
}

static inline int SectorX_57d(float f) { return (int)floor((float)(f / 50.0 + 60.0)); }
// the argument stays unrounded (x87) until the division, as in the original (0x581ea0, 0x57def0)
static inline int SectorXd_57d(double f) { return (int)(float)floor((double)(float)(f / 50.0 + 60.0)); }
static inline int ClampSector_57d(int i) {
    if (i <= 0) i = 0;
    if (i >= 119) i = 119;
    return i;
}
static inline void NextScanCode_57d() {
    if (gScanCode < 0xffff)
        gScanCode++;
    else {
        ClearScanCodes();
        gScanCode = 1;
    }
}
// entities within radius of pos (2D when flat) from the sector lists the circle covers: buildings,
// vehicles, peds, objects, dummies by flag; count from 0, at most max into out
// 0x57dc80
void FindObjectsByPositionInRange(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                               bool buildings, bool vehicles, bool peds, bool objects, bool dummies) {
    int x0 = SectorXd_57d(pos->x - radius), y0 = SectorXd_57d(pos->y - radius);
    int x1 = SectorXd_57d(pos->x + radius), y1 = SectorXd_57d(pos->y + radius);
    NextScanCode_57d();
    *count = 0;
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++) {
            int ry = (y & 15) * 16;
            int sx = x > 0 ? x : 0;
            if (sx >= 119) sx = 119;
            int sy = y > 0 ? y : 0;
            if (sy >= 119) sy = 119;
            CPtrNode** sec = SectorHeads(sx + sy * 120);
            CPtrNode** rep = RepeatHeads((x & 15) + ry);
            if (buildings) Func_57c700(&sec[0], pos, radius, flat, count, max, out);
            if (vehicles) Func_57c700(&rep[0], pos, radius, flat, count, max, out);
            if (peds) Func_57c700(&rep[1], pos, radius, flat, count, max, out);
            if (objects) Func_57c700(&rep[2], pos, radius, flat, count, max, out);
            if (dummies) Func_57c700(&sec[1], pos, radius, flat, count, max, out);
        }
}

// the same for one model index
// 0x57def0
void Func_57def0(int model, CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                 bool buildings, bool vehicles, bool peds, bool objects, bool dummies) {
    int x0 = SectorXd_57d(pos->x - radius), y0 = SectorXd_57d(pos->y - radius);
    int x1 = SectorXd_57d(pos->x + radius), y1 = SectorXd_57d(pos->y + radius);
    NextScanCode_57d();
    *count = 0;
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++) {
            int ry = (y & 15) * 16;
            int sx = x > 0 ? x : 0;
            if (sx >= 119) sx = 119;
            int sy = y > 0 ? y : 0;
            if (sy >= 119) sy = 119;
            CPtrNode** sec = SectorHeads(sx + sy * 120);
            CPtrNode** rep = RepeatHeads((x & 15) + ry);
            if (buildings) Func_57c7d0(model, &sec[0], pos, radius, flat, count, max, out);
            if (vehicles) Func_57c7d0(model, &rep[0], pos, radius, flat, count, max, out);
            if (peds) Func_57c7d0(model, &rep[1], pos, radius, flat, count, max, out);
            if (objects) Func_57c7d0(model, &rep[2], pos, radius, flat, count, max, out);
            if (dummies) Func_57c7d0(model, &sec[1], pos, radius, flat, count, max, out);
        }
}

// the same over the 30x30 lod sectors (200 units, no clamp)
// 0x57e170
void Func_57e170(int model, CVector* pos, float radius, bool flat, short* count, short max, CEntity** out) {
    int x0 = (int)((pos->x - radius) / 200.0 + 15.0);
    int y0 = (int)((pos->y - radius) / 200.0 + 15.0);
    int x1 = (int)((pos->x + radius) / 200.0 + 15.0);
    int y1 = (int)((pos->y + radius) / 200.0 + 15.0);
    NextScanCode_57d();
    *count = 0;
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++)
            Func_57c7d0(model, &gLodLists[x + y * 30].head, pos, radius, flat, count, max, out);
}

// entities of a list whose bounding sphere (col model +0x24) comes within radius of pos
// 0x57e270
void Func_57e270(CPtrNode** list, CVector* pos, float radius, bool flat, short* count, short max, CEntity** out) {
    for (CPtrNode* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (ScanCode_57c(e) == gScanCode)
            continue;
        ScanCode_57c(e) = gScanCode;
        CVector c;
        CVector* p = e->GetBoundCentre(&c);
        CVector d;
        d.x = pos->x - p->x;
        d.y = pos->y - p->y;
        d.z = pos->z - p->z;
        float dist = flat ? sqrtf(d.x * d.x + d.y * d.y) : sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
        if (dist < gModelInfos[e->m_modelIndex]->m_pColModel->m_boundSphere.m_radius + radius && *count < max) {
            if (out)
                out[*count] = e;
            ++*count;
        }
    }
}

// every ped, vehicle and object other than e drops its references to e (0x5551a0); peds also clear
// +0x568 and vehicles call their vtable slot 40 (+0xa0)
// 0x57e7e0
void RemoveReferencesToDeletedObject(CEntity* e) {
    ObjectPool<CPed>* pool = gPedPool;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i].free)
            continue;
        CPed* p = ((CPed*)(&pool->objects[i]));
        if (!p || p == e)
            continue;
        ((CPhysical*)p)->RemoveCollidedEntity(e);
        if (p->m_standingOnEntity == e)
            p->m_standingOnEntity = 0;
    }
    ObjectPool<CVehiclePoolSlot>* vpool = gVehiclePool;
    for (int i = vpool->size; i;) {
        i--;
        if (vpool->flags[i].free)
            continue;
        CVehiclePoolSlot* v = &vpool->objects[i];
        if (!v || v == e)
            continue;
        ((CPhysical*)v)->RemoveCollidedEntity(e);
        v->RemoveRefsToVehicle(e);
    }
    ObjectPool<CCutsceneObject>* opool = gObjectPool;
    for (int i = opool->size; i;) {
        i--;
        if (opool->flags[i].free)
            continue;
        CCutsceneObject* o = &opool->objects[i];
        if (!o || o == e)
            continue;
        ((CPhysical*)o)->RemoveCollidedEntity(e);
    }
}

// peds that fell below z = -100: 0x62e8f0 for a ped with +0x484 == 1 unless 0x5fb9a0, else put on
// the nearest node (2 above it; z -95 when there is none) and stopped
// 0x57ef90
void Func_57ef90() {
    ObjectPool<CPed>* pool = gPedPool;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i].free)
            continue;
        CPed* e = ((CPed*)(&pool->objects[i]));
        if (!e)
            continue;
        CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        if (!(p->z < -100.0))
            continue;
        if (e->m_createdBy == 1 && !e->IsPlayer()) {
            RemovePedFromWorld(e);
            continue;
        }
        p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        CNodeAddress a = gPaths.FindNodeClosestToCoors(*p, 1, 999999.88f, 0, 0, 0, 0, 0);
        CVector v;
        if (a.m_wAreaId == 0xffff) {
            e->m_matrix->pos.z = -95.0f;
        } else {
            CPathNode* n = gPaths.m_pPathNodes[a.m_wAreaId] + a.m_wNodeId;
            v.x = n->field_8 * 0.125;
            v.y = n->field_a * 0.125;
            v.z = (float)(n->field_c * 0.125) + 2.0;
            e->Teleport(v, 0);
        }
        float* speed = (&e->m_vecMoveSpeed.x);
        speed[0] = 0.0f;
        speed[1] = 0.0f;
        speed[2] = 0.0f;
    }
}

// vehicles that fell below z = -100: mission ones (+0x4a4 == 2 without flag 0x20000000), the
// player's and ones with a player driver go back to the nearest node (3 above it, else z 0);
// random (1) and type 3 ones are removed and deleted
// 0x57f140
void Func_57f140() {
    ObjectPool<CVehiclePoolSlot>* pool = gVehiclePool;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i].free)
            continue;
        CVehicle* e = &pool->objects[i];
        if (!e)
            continue;
        CVehicle* b = e;
        CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        if (!(p->z < -100.0))
            continue;
        if (e->m_nCreatedBy == 2 && !(e->m_physicalFlags & 0x20000000) || e == FindPlayerVehicle(-1, false) || e->m_driver && e->m_driver->IsPlayer()) {
            p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
            CNodeAddress a = gPaths.FindNodeClosestToCoors(*p, 0, 999999.88f, 0, 0, 0, 0, 0);
            CVector v;
            if (a.m_wAreaId == 0xffff) {
                p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
                v.x = p->x;
                v.y = p->y;
                v.z = 0.0f;
            } else {
                CPathNode* n = gPaths.m_pPathNodes[a.m_wAreaId] + a.m_wNodeId;
                v.x = n->field_8 * 0.125;
                v.y = n->field_a * 0.125;
                v.z = (float)(n->field_c * 0.125) + 3.0;
            }
            e->Teleport(v, 1);
            float* speed = (&b->m_vecMoveSpeed.x);
            speed[0] = 0.0f;
            speed[1] = 0.0f;
            speed[2] = 0.0f;
        } else if (b->m_nCreatedBy == 1 || b->m_nCreatedBy == 3) {
            e->Remove();
            unsigned char t = e->m_typeStatus & 7;
            if (t > 1 && t < 5)
                ((CPhysical*)e)->RemoveFromMovingList();
            delete e; // scalar deleting dtor
        }
    }
}

// 0x57f360
void ClearVehicleTarget(CEntity* target) {
    ObjectPool<CVehiclePoolSlot>* pool = gVehiclePool;
    for (int i = pool->size; i;) {
        --i;
        CVehicle* vehicle = pool->flags[i].free ? 0 : &pool->objects[i];
        if (vehicle && (vehicle->m_bombFlags & 7) == 3) {
            CEntity* tracked = vehicle->m_pWhoInstalledBombOnMe;
            if (tracked == target) {
                vehicle->m_bombFlags &= ~7;
                vehicle->m_wBombTimer = 500;
                CEntity** reference = &vehicle->m_pWhoDetonatedMe;
                *reference = tracked;
                if (tracked)
                    tracked->RegisterReference(reference);
            }
        }
    }
    Func_76b9f0();
}

// the first entity of the list whose col model touches a sphere (centre, radius) (0x417140 against a
// one-sphere model), skipping ignore and, when checkTime, models hidden at this hour
// 0x57f3f0
CEntity* Func_57f3f0(CPtrNode** list, CVector centre, float radius, CEntity* ignore, bool checkTime) {
    CMatrix m;
    m.m_attached = 0;
    m.m_ownsAttached = 0;
    CColModel col;
    CColData data;
    CColSphere sph;
    col.m_vecMin.Set(-radius, -radius, -radius);
    col.m_vecMax.Set(radius, radius, radius);
    col.m_boundSphere.m_center.Set(0.0f, 0.0f, 0.0f);
    sph.m_center.Set(0.0f, 0.0f, 0.0f);
    col.m_boundSphere.m_radius = radius;
    sph.m_radius = radius;
    col.m_pColData = &data;
    data.m_nNumSpheres = 1;
    data.m_pSpheres = &sph;
    m.SetTranslate(centre.x, centre.y, centre.z);
    CEntity* found = 0;
    for (CPtrNode* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (ScanCode_57c(e) == gScanCode)
            continue;
        ScanCode_57c(e) = gScanCode;
        if (e == ignore || !(e->m_flags & 1))
            continue;
        if (checkTime && !IsModelGarageDoor(e->m_modelIndex)) {
            bool lowHour = gCurCamColVars < 10;
            switch ((*(unsigned char**)&((CObject*)e)->m_objectData)[0x1e]) {
                case 1:
                    if (!lowHour)
                        continue;
                    break;
                case 2: break;
                case 3:
                    if (lowHour)
                        continue;
                    break;
                default: continue;
            }
        }
        CVector bc;
        CVector* c = e->GetBoundCentre(&bc);
        float dx = centre.x - c->x, dy = centre.y - c->y, dz = centre.z - c->z;
        float dist = sqrtf(dx * dx + dy * dy + dz * dz);
        float rad = gModelInfos[e->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
        if (!(dist < rad + radius))
            continue;
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix(e->m_matrix);
        }
        CMatrix* em = e->m_matrix;
        if (ProcessColModels(&m, &col, em, e->GetColModel(), gaTempSphereColPoints, 0, 0, false)) {
            col.m_pColData = 0;
            return e;
        }
        int vt = ((CVehicle*)e)->m_nVehicleType;
        if ((e->m_typeStatus & 7) == 2 && vt == 0 && ((CVehicle*)e)->m_nVehicleType == 4 // sic: never true
            && dist < e->GetColModel()->m_vecMax.x + radius) {
            found = e;
            break;
        }
    }
    col.m_pColData = 0;
    return found;
}

// 0x57f6f0
void ReportChangedVehicleSlots_57f6f0() {
    ObjectPool<CVehiclePoolSlot>* pool = gVehiclePool;
    for (int i = pool->size; i;) {
        --i;
        CVehicle* vehicle = pool->flags[i].free ? 0 : &pool->objects[i];
        int model = vehicle && !vehicle->m_nVehicleType ? vehicle->m_modelIndex : 0;
        int previous = gVehicleSlotModels_c0fef0[i];
        if (model != previous) {
            printf("Car ModelIndex (slot:%d) has changed from %d into %d\n", i, previous, model);
            gVehicleSlotModels_c0fef0[i] = model;
        }
    }
}

// 0x57fb50
void Func_57fb50(bool on) {
    ObjectPool<CVehiclePoolSlot>* pool = gVehiclePool;
    int n = pool->size;
    for (int i = 0; i < n; i++) {
        if (pool->flags[i].free)
            continue;
        CVehiclePoolSlot* v = &pool->objects[i];
        if (v)
            ((CVehicle*)v)->m_bit5_42a = on;
    }
}

// 0x70c5b0 for every vehicle within radius of (x, y, z)
// 0x57fba0
void Func_57fba0(CVector pos, float radius) {
    ObjectPool<CVehiclePoolSlot>* pool = gVehiclePool;
    int n = pool->size;
    for (int i = 0; i < n; i++) {
        if (pool->flags[i].free)
            continue;
        CEntity* e = &pool->objects[i];
        if (!e)
            continue;
        float d2 = (pos.y - (e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement)->y) * (pos.y - (e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement)->y) + (pos.x - (e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement)->x) * (pos.x - (e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement)->x) + (pos.z - (e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement)->z) * (pos.z - (e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement)->z);
        if (d2 < radius * radius)
            ((CVehicle*)e)->ExtinguishCarFire();
    }
}

// vehicles with flag +0x428 bit 0 stopped
// 0x57fea0
void Func_57fea0() {
    ObjectPool<CVehiclePoolSlot>* pool = gVehiclePool;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i].free)
            continue;
        CVehiclePoolSlot* v = &pool->objects[i];
        if (v && (v->m_vehicleFlagBytes[0] & 1)) {
            CVector zero = CVector(0.0f, 0.0f, 0.0f);
            v->m_vecMoveSpeed = zero;
        }
    }
}

static __forceinline void EnsureMatrix_580(CEntity* e) {
    if (!e->m_matrix) {
        e->AllocateMatrix();
        e->m_placement.UpdateMatrix(e->m_matrix);
    }
}
static __forceinline void GrowCol_580(CColModel* col, float g) {
    col->m_vecMin.x -= g;
    col->m_vecMin.y -= g;
    col->m_vecMin.z -= g;
    col->m_vecMax.x += g;
    col->m_vecMax.y += g;
    col->m_vecMax.z += g;
    col->m_boundSphere.m_radius += g;
    CColData* data = col->m_pColData;
    for (int i = 0; i < (short)data->m_nNumSpheres; i++)
        data->m_pSpheres[i].m_radius += g;
}
// line test against one sector list for the "process line of sight" walk: like 0x57c4b0, but peds by
// their clump's col model (with the 0xc100b9 / 0xc100b7 extras), col models grown by 0xc100ac per
// metre, the 0x44bae0 / hour visibility rule when a6, and the vehicles' extra spheres (vtable +0xac)
// when 0xc100b8 is set
// 0x5801d0
bool Func_5801d0(CPtrNode** list, CColLine* line, CColPoint* colPoint, float* dist, CEntity** hit, bool a5, bool a6,
                 bool a7) {
    CPtrNode* n = *list;
    float best = *dist;
    char deadPeds = 0, flaggedPeds = 0;
    bool wheels = false;
    CColModel tmpModel;
    CColData tmpData;
    char sphereBuf[0xa4];
    if (g_c100b8) {
        if (!n)
            goto done;
        if ((((CEntity*)n->item)->m_typeStatus & 7) == 2) {
            tmpData.m_pSpheres = (CColSphere*)sphereBuf;
            wheels = true;
            tmpModel.m_pColData = &tmpData;
            tmpData.m_nNoOfLines = 0;
            tmpData.m_nNumSpheres = 6;
            tmpData.m_nNumBoxes = 0;
            tmpData.m_nNumTriangles = 0;
        }
    }
    if (!n)
        goto done;
    if (g_c100b9 && (((CEntity*)n->item)->m_typeStatus & 7) == 3)
        deadPeds = 1;
    if (g_c100b7 && (((CEntity*)n->item)->m_typeStatus & 7) == 3)
        flaggedPeds = 1;
    do {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (ScanCode_57c(e) == gScanCode || e == CWorld::pIgnoreEntity || (!(e->m_flags & 1) && !deadPeds && !flaggedPeds))
            continue;
        if (a6 && !IsModelGarageDoor(e->m_modelIndex)) {
            bool lowHour = gCurCamColVars < 10;
            switch (((CObject*)e)->m_objectData->cameraAvoid) {
                case 1:
                    if (!lowHour)
                        continue;
                    break;
                case 2: break;
                case 3:
                    if (lowHour)
                        continue;
                    break;
                default: continue;
            }
        }
        ScanCode_57c(e) = gScanCode;
        float d2 = best;
        CColModel* col = 0;
        if ((e->m_typeStatus & 7) == 3) {
            if ((e->m_flags & 1) || ((CPhysical*)e)->m_attachedTo || (deadPeds && !((CPed*)e)->IsAlive()) || (flaggedPeds && (((CPed*)e)->m_nFourthPedFlags & 0x100000)))
                col = ((CPedModelInfo*)gModelInfos[e->m_modelIndex])->AnimatePedColModelSkinned((RpClump*)e->m_rwObject);
        } else if (e->m_flags & 1)
            col = e->GetColModel();
        if (col && col->m_pColData) {
            float grow = 0.0f;
            if (0.0f < g_c100ac) {
                CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
                float dx = p->x - line->start.x, dy = p->y - line->start.y, dz = p->z - line->start.z;
                float len = sqrtf(dx * dx + dy * dy + dz * dz);
                grow = len * g_c100ac;
                GrowCol_580(col, grow);
            }
            EnsureMatrix_580(e);
            if (ProcessLineOfSightColModel2(&line->start.x, e->m_matrix, col, colPoint, &best, a5, a7)) {
                *hit = e;
                CWorld::ms_iProcessLineNumCrossings += gNumLineSphereTests;
            }
            if (grow > 0.0f)
                GrowCol_580(col, -grow);
        }
        if (wheels && ((CVehicle*)e)->SetUpWheelColModel(&tmpModel)) {
            EnsureMatrix_580(e);
            CColPoint cp;
            if (ProcessLineOfSightColModel2(&line->start.x, e->m_matrix, &tmpModel, &cp, &d2, false, a7)) {
                CWorld::ms_iProcessLineNumCrossings += gNumLineSphereTests;
                if (!(best <= d2)) {
                    best = d2;
                    colPoint->Assign(&cp);
                    *hit = e;
                } else {
                    EnsureMatrix_580(e);
                    CMatrix* m = e->m_matrix;
                    float a = (line->end.x - line->start.x) * m->right.x + (line->end.y - line->start.y) * m->right.y + (line->end.z - line->start.z) * m->right.z;
                    EnsureMatrix_580(e);
                    CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
                    m = e->m_matrix;
                    float b = (cp.point.x - p->x) * m->right.x + (cp.point.y - p->y) * m->right.y + (cp.point.z - p->z) * m->right.z;
                    if ((a < 0.0f && b > 0.0f) || (a > 0.0f && b < 0.0f)) {
                        double fa = fabsf(a);
                        float lx = line->end.x - line->start.x, ly = line->end.y - line->start.y, lz = line->end.z - line->start.z;
                        float len = sqrtf(lx * lx + ly * ly + lz * lz);
                        if (fa / len > 0.5) {
                            best = d2;
                            colPoint->Assign(&cp);
                            *hit = e;
                        }
                    }
                }
            }
        }
    } while (n);
done:
    tmpModel.m_pColData = 0;
    if (best < *dist) {
        *dist = best;
        return true;
    }
    return false;
}

// line test straight down from pos to z = zStop in pos's sector (see 0x57d780)
// 0x5807f0
bool ProcessVerticalLine(CVector* pos, float zStop, CColPoint* colPoint, CEntity** hit, bool buildings, bool vehicles,
                         bool peds, bool objects, bool dummies, bool a9, CStoredCollPoly* a10) { // a10: passed on to 0x4162c0's stored-triangle pointer
    NextScanCode_57d();
    CWorld::ms_iProcessLineNumCrossings = 0;
    int x = SectorX_57d(pos->x), y = SectorX_57d(pos->y);
    CVector end;
    end.x = pos->x;
    end.y = pos->y;
    int ry = y & 15;
    end.z = zStop;
    *(int*)&zStop = x & 15; // the original keeps x & 15 in the zStop slot
    int sx = x <= 0 ? 0 : x;
    if (sx >= 119) sx = 119;
    int sy = y <= 0 ? 0 : y;
    if (sy >= 119) sy = 119;
    CColLine lineObj(*pos, end);
    return Func_57d780(SectorHeads(sx + sy * 120), RepeatHeads(*(int*)&zStop + ry * 16),
                       &lineObj, colPoint, hit, buildings, vehicles, peds, objects,
                       dummies, a9, a10);
}

// one entity of the moving list in the control pass: flagged for removal (0x800) it goes (peds other
// than the player's through 0x62e8f0, the player's only out of the world), else slot 10 runs and
// static / 0x40000 entities leave the moving list
static inline void ControlOne_581(CEntity* e) {
    if (e->m_flags & 0x800) {
        if ((e->m_typeStatus & 7) != 3) {
            e->Remove();
            if ((e->m_typeStatus & 7) > 1 && (e->m_typeStatus & 7) < 5)
                ((CPhysical*)e)->RemoveFromMovingList();
            delete e;
        } else if ((CEntity*)FindPlayerPed(-1) == e) {
            e->Remove();
            if ((e->m_typeStatus & 7) > 1 && (e->m_typeStatus & 7) < 5)
                ((CPhysical*)e)->RemoveFromMovingList();
        } else
            RemovePedFromWorld(e);
    } else {
        e->ProcessControl();
        if (e->m_flags & 4 || e->m_flags & 0x40000)
            ((CPhysical*)e)->RemoveFromMovingList();
    }
}

// name from Android CWorld::TriggerExplosionSectorList (called for the three repeat-sector lists by TriggerExplosion)
// 0x580a90
void TriggerExplosionSectorList(CPtrNode** list, CVector* pos, float radius, float force, CEntity* ignore, CEntity* creator,
                 bool a6, float a7) {
    CPtrNode* node = *list;
    while (node != 0) {
        CEntity* e = (CEntity*)node->item;
        node = node->next;
        CVector* epos = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        float dx = epos->x - pos->x;
        float dy = epos->y - pos->y;
        float dz = epos->z - pos->z;
        float dist = sqrtf(dz * dz + dx * dx + dy * dy);
        if (radius <= dist)
            continue;
        unsigned char type = e->m_typeStatus & 7;
        if (type == 4)
            ((CObject*)e)->TryToExplode();
        if (((((CPhysical*)e)->m_physicalFlags >> 23) & 1) != 0)
            continue;
        type = e->m_typeStatus & 7;
        if (type == 3 && (((CPed*)e)->m_nPedFlags & 0x100) != 0)
            continue;

        if ((e->m_flags & 4) != 0 || (e->m_flags & 0x40000) != 0) {
            if (type == 4) {
                if ((((CPhysical*)e)->m_physicalFlags & 4) == 0) {
                    CObjectInfo* objInfo = ((CObject*)e)->m_objectData;
                    int model = e->m_modelIndex;
                    if (objInfo->uprootLimit < force || model == (int)gModelId_93fe88 || model == (int)gModelId_93fe8c) {
                        if (!IsGlassModel(e)) {
                            e->SetIsStatic(0);
                            ((CPhysical*)e)->AddToMovingList();
                            if (model == (int)MI_FIRE_HYDRANT && ((*(unsigned char*)&((CObject*)e)->m_objectFlags) & 0x40) == 0) {
                                if (e->m_matrix)
                                    gFx.TriggerWaterHydrant(&e->m_matrix->pos);
                                else
                                    gFx.TriggerWaterHydrant((CVector*)&e->m_placement);
                                ((CObject*)e)->m_objectFlags |= 0x40;
                            } else if ((e->m_typeStatus & 7) == 4 && (char)((CObject*)e)->m_objectData->causesExplosion == 0) {
                                ((CObject*)e)->m_objectFlags |= 0x40;
                            }
                        } else {
                            Func_739e30((CObject*)e, *pos);
                        }
                    }
                }
                if (e->m_modelIndex == (int)gModelId_93ff98 && creator == (CEntity*)FindPlayerPed(-1)) {
                    float f = ((radius - dist) * 2.0f) / radius;
                    if (f > 1.0f) f = 1.0f;
                    ((CObject*)e)->m_health -= (f + f);
                }
                if ((e->m_flags & 4) != 0 || (e->m_flags & 0x40000) != 0) {
                    float scale = ((radius - dist) * 2.0f) / radius;
                    if (scale >= 1.0f) scale = 1.0f;
                    ((CObject*)e)->ObjectDamage(scale * 300.0, 0, 0, creator, 0x33);
                }
            } else if ((e->m_flags & 1) != 0) {
                e->SetIsStatic(0);
                ((CPhysical*)e)->AddToMovingList();
            }
        }

        unsigned int flags = e->m_flags;
        if ((flags & 4) != 0 || (flags & 0x40000) != 0 || (flags & 1) == 0)
            continue;

        float scale = ((radius - dist) * 2.0f) / radius;
        if (scale >= 1.0f) scale = 1.0f;
        float mass = ((CPhysical*)e)->m_mass;
        float impulse = (mass / 1400.0) * scale * force;
        float invDist = dist;
        if (dist < 0.01f)
            invDist = 0.01f;
        invDist = 1.0f / invDist;
        float dirX = invDist * dx;
        float dirY = invDist * dy;
        float dirZ = invDist * dz;
        if (dirZ < 0.0f)
            dirZ = 0.0f;

        type = e->m_typeStatus & 7;
        if (type == 2) {
            if (((CVehicle*)e)->m_nVehicleSubType == 10 && ((CVehicle*)e)->m_driver != 0) {
                CPed* driver = ((CVehicle*)e)->m_driver;
                CVector dirVec;
                dirVec.x = dirX;
                dirVec.y = dirY;
                dirVec.z = dirZ;
                CEventKnockOffBike ev(e, &((CPhysical*)e)->m_vecMoveSpeed, &dirVec, 0.0f, 0.0f, 0x33, 0, 0, 0, true, false);
                driver->m_intelligence->GetEventGroup()->Add(&ev, false); // the event group at +0x68 (the asm 0x580e20)
                float dir2d[2] = {dirX, dirY};
                int quad = driver->GetDirectionQuadrant(dir2d);
                GenerateDamageEvent(driver, e, 0x33,(int)(scale * 1100.0 * a7), 3, quad); // 0x853e30 = _ftol
            }
            if ((e->m_typeStatus & 0xf8) == 0x10)
                SlowVehicleAtPathNode((CVehicle*)e);
            CVector zero;
            zero.x = 0.0f;
            zero.y = 0.0f;
            zero.z = 0.0f;
            ((CVehicle*)e)->InflictDamage(creator, 0x33, scale * 1100.0 * a7, zero);
            if (a6 && ((CVehicle*)e)->m_wBombTimer != 0)
                ((CVehicle*)e)->m_wBombTimer = (unsigned short)(((CVehicle*)e)->m_wBombTimer / 10 + 1);

            CVector negD;
            negD.x = -dx;
            negD.y = -dy;
            negD.z = -dz;
            CVector localCenter;
            localCenter = Multiply3x3_VM(negD, *e->m_matrix);
            CColSphere sph;
            sph.Set(dist, localCenter, 0, 0, 0xff);
            CColBox box;
            box.Set(*(const CVector*)e->GetColModel(), e->GetColModel()->m_vecMax, 0, 0, 0xff);
            float minDistSq = 1e+05f;
            CColPoint colPoint;
            CVector hitOff;
            hitOff.x = 0.0f;
            hitOff.y = 0.0f;
            hitOff.z = 0.0f;
            if (ProcessSphereBox(&sph.m_center.x,&box, &colPoint, &minDistSq)) {
                Multiply3x3_MV(&hitOff, e->m_matrix, &colPoint.point);
                CVector negNorm;
                negNorm.x = -colPoint.normal.x;
                negNorm.y = -colPoint.normal.y;
                negNorm.z = -colPoint.normal.z;
                CVector worldNorm;
                Multiply3x3_MV(&worldNorm, e->m_matrix, &negNorm);
                dirX = worldNorm.x;
                dirY = worldNorm.y;
                dirZ = worldNorm.z;
                if (-0.2f <= dirZ) {
                    if (dirZ < 0.2f && 0.0f < dirZ)
                        dirZ += 0.2f;
                } else {
                    dirZ = -0.2f;
                }
                CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
                float hx = hitOff.x + p->x - pos->x;
                float hy = hitOff.y + p->y - pos->y;
                float hz = hitOff.z + p->z - pos->z;
                float hdist = sqrtf(hx * hx + hy * hy + hz * hz);
                float hscale = ((radius - hdist) * 2.0f) / radius;
                if (hscale >= 1.0f) hscale = 1.0f;
                if (e == ignore)
                    hscale *= gFloat_9408d4;
                float mRatio = mass / gFloat_9408d0;
                if (1.0f < mRatio)
                    mRatio = 1.0f;
                float imp = mRatio * force * hscale;
                CVector spd;
                ((CPhysical*)e)->GetSpeedAtPoint(&spd, hitOff);
                float proj = (dirX * spd.x + dirY * spd.y + dirZ * spd.z) * mass;
                if (3.0 * imp < proj) {
                    imp -= proj;
                    if (imp < 0.0f)
                        imp = 0.0f;
                }
                CVector forceVec;
                forceVec.x = imp * dirX;
                forceVec.y = imp * dirY;
                forceVec.z = imp * dirZ;
                if ((*(unsigned char*)&((CPhysical*)e)->m_physicalFlags & 4) == 0)
                    ((CPhysical*)e)->ApplyForce(forceVec, hitOff, true);
            }
            if (((CVehicle*)e)->m_nVehicleSubType == 4) {
                CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
                CVector worldHit;
                worldHit.x = hitOff.x + p->x;
                worldHit.y = hitOff.y + p->y;
                worldHit.z = hitOff.z + p->z;
                CVector negNorm;
                negNorm.x = -colPoint.normal.x;
                negNorm.y = -colPoint.normal.y;
                negNorm.z = -colPoint.normal.z;
                ((CVehicle*)e)->VehicleDamage(1e+03f, 0, creator, &worldHit, &negNorm, 0x33);
            }
            continue;
        }

        if (type == 3) {
            float negDir[2] = {-dirX, -dirY};
            int quad = ((CPed*)e)->GetDirectionQuadrant(negDir);
            CEntity* attached = ((CPhysical*)e)->m_attachedTo;
            if (attached != 0 && (attached->m_typeStatus & 7) == 2 && (attached->m_typeStatus & 0xf8) == 0x28) {
                CDamageCalc calc(creator, 1e+03f, 0x33, 3, false);
                CEventDamage ev(creator, gTimeMs, 0x33, 3, (unsigned char)quad, false, (((CPed*)e)->m_nPedFlags >> 8) & 1);
                if (ev.AffectsPed(e))
                    calc.ComputeDamageResponse(e, &ev.response, true);
                CPedIntelligence* intel = ((CPed*)e)->m_intelligence;
                intel->GetEventGroup()->Add(&ev, false); // 0x5813c9: the group at +0x68 (the draft had +0x14)
            } else {
                if (attached == 0) {
                    if (mass * 0.25 < impulse)
                        impulse = mass * 0.25;
                    float* vel = (&((CPhysical*)e)->m_vecMoveSpeed.x);
                    float proj = (dirX * vel[0] + dirY * vel[1] + dirZ * vel[2]) * mass;
                    if (impulse + impulse < proj) {
                        impulse -= proj;
                        if (impulse < 0.0f)
                            impulse = 0.0f;
                    }
                    float lift;
                    if ((*(unsigned char*)&((CPed*)e)->m_nPedFlags & 1) == 0 || (e->m_flags & 1) == 0) {
                        lift = mass * 0.008f * gTimeStep;
                    } else {
                        ((CPed*)e)->m_nPedFlags &= ~1u;
                        lift = 4.0f; // 0x5814a0
                    }
                    CVector moveF;
                    moveF.x = dirX * impulse;
                    moveF.y = dirY * impulse;
                    moveF.z = dirZ * impulse + lift;
                    ((CPhysical*)e)->ApplyMoveForce(moveF);
                }
                CDamageCalc calc(creator, scale * 250.0, 0x33, 3, false);
                CEventDamage ev(creator, gTimeMs, 0x33, 3, (unsigned char)quad, false, (((CPed*)e)->m_nPedFlags >> 8) & 1);
                if (ev.AffectsPed(e))
                    calc.ComputeDamageResponse(e, &ev.response, true);
                CPedIntelligence* intel = ((CPed*)e)->m_intelligence;
                intel->GetEventGroup()->Add(&ev, false); // 0x5813c9: the group at +0x68 (the draft had +0x14)
            }
            if (creator != 0 && (creator->m_typeStatus & 7) == 3) {
                if (((CPed*)e)->m_pedType == 6)
                    ReportCrime(5, e, (CPed*)creator);
                else
                    ReportCrime(4, e, (CPed*)creator);
            }
        } else if (type == 4) {
            if ((*(unsigned char*)&((CPhysical*)e)->m_physicalFlags & 0x84) == 0) {
                if (dirZ < 0.1f)
                    dirZ = 0.2f;
                CVector dirVec;
                dirVec.x = dirX;
                dirVec.y = dirY;
                dirVec.z = dirZ;
                float proj = DotProduct(((CPhysical*)e)->m_vecMoveSpeed, dirVec) * mass;

                if (4.0 * impulse < proj) {
                    impulse -= proj;
                    if (impulse < 0.0f)
                        impulse = 0.0f;
                }
                CVector moveF;
                moveF.x = dirX * impulse;
                moveF.y = dirY * impulse;
                moveF.z = dirZ * impulse;
                ((CPhysical*)e)->ApplyMoveForce(moveF);
                float turnMass = ((CPhysical*)e)->m_turnMass;
                float ratio = turnMass / mass;
                if (1.0f < ratio)
                    ratio = 1.0f;
                CVector turnF;
                turnF.x = ratio * moveF.x;
                turnF.y = ratio * moveF.y;
                turnF.z = ratio * moveF.z;
                CVector turnPt;
                turnPt.x = 0.0f;
                turnPt.y = 0.0f;
                turnPt.z = gModelInfos[e->m_modelIndex]->m_pColModel->m_boundSphere.m_radius * 0.5;
                ((CPhysical*)e)->ApplyTurnForce(turnF, turnPt);
            }
            ((CObject*)e)->ObjectDamage(scale * 300.0, 0, 0, creator, 0x33);
        }
    }
}

// the world's per-frame process (behavioural): events, control, collision passes over the moving list
// (0xc100cc), then players and fall-through checks
// 0x581770
void Func_581770() {
    CPtrNodeDouble* n;
    for (n = gListMovingEntityPtrs.first; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if ((e->m_typeStatus & 7) == 3)
            GetEventGlobalGroup()->CopyToPed(e);
    }
    for (int i = 0; i < 8; i++)
        if (gPedGroupActive[i])
            GetEventGlobalGroup()->AddToEventHandler(&gPedGroups[i]);
    Func_4b3ac0();
    Func_4ba570();
    GetEventGlobalGroup()->Flush(0);
    if (!(CTimer::m_FrameCounter & 0x3f))
        PruneAllReferences();
    if (gProcessCutsceneOnly && gCutsceneRunning) {
        for (CEntity** p = gCutsceneObjects; (intptr_t)p < (intptr_t)(gCutsceneObjects + 50); p++) { // sic: signed compare in the original
            CEntity* e = *p;
            if (e && ((CCutsceneObject*)e)->m_pCollisionList.first) {
                e->UpdateAnim();
                e->ProcessControl();
                e->ProcessCollision();
                UpdateRW_57d(e);
            }
        }
        return;
    }
    for (n = gListMovingEntityPtrs.first; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (!(e->m_flags & 0x800))
            e->UpdateAnim();
    }
    for (n = gListMovingEntityPtrs.first; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        ControlOne_581(e);
    }
    bForceProcessControl = 1;
    for (n = gListMovingEntityPtrs.first; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if ((bool)((e->m_flags >> 6) & 1))
            ControlOne_581(e);
    }
    bForceProcessControl = 0;
    for (n = gListObjectsWithControlCode.first; n;) {
        CObject* o = (CObject*)n->item;
        n = n->next;
        o->ProcessSpecialObject();
    }
    g_bffc28.StartTimer(1);
    if (gReplayMode != 1) {
        gNoMoreCollisionTorque = 0;
        for (n = gListMovingEntityPtrs.first; n;) {
            CEntity* e = (CEntity*)n->item;
            n = n->next;
            if (!(bool)((e->m_flags >> 5) & 1)) {
                e->ProcessCollision();
                UpdateRW_57d(e);
            }
        }
        gNoMoreCollisionTorque = 1;
        for (int k = 4; k; k--)
            for (n = gListMovingEntityPtrs.first; n;) {
                CEntity* e = (CEntity*)n->item;
                n = n->next;
                if (!(bool)((e->m_flags >> 5) & 1)) {
                    e->ProcessCollision();
                    UpdateRW_57d(e);
                }
            }
        for (n = gListMovingEntityPtrs.first; n;) {
            CEntity* e = (CEntity*)n->item;
            n = n->next;
            if (!(bool)((e->m_flags >> 5) & 1)) {
                e->m_flags |= 0x10;
                e->ProcessCollision();
                UpdateRW_57d(e);
                if (!(bool)((e->m_flags >> 5) & 1))
                    e->m_flags |= 0x10;
            }
        }
        gSecondShift = 0;
        for (n = gListMovingEntityPtrs.first; n;) {
            CEntity* e = (CEntity*)n->item;
            n = n->next;
            if (!(bool)((e->m_flags >> 5) & 1)) {
                e->ProcessShift();
                UpdateRW_57d(e);
                if (!(bool)((e->m_flags >> 5) & 1))
                    e->m_flags |= 0x10;
            }
        }
        gSecondShift = 1;
        for (n = gListMovingEntityPtrs.first; n;) {
            CEntity* e = (CEntity*)n->item;
            n = n->next;
            if (!(bool)((e->m_flags >> 5) & 1)) {
                e->ProcessShift();
                UpdateRW_57d(e);
                if (!(bool)((e->m_flags >> 5) & 1)) {
                    e->m_flags |= 0x10;
                    if (!(e->m_typeStatus & 0xf8)) {
                        float f = powf(gSpeedDampingBase, gTimeStep);
                        float* sp = (&((CPhysical*)e)->m_vecMoveSpeed.x);
                        sp[0] *= f;
                        sp[1] *= f;
                        sp[2] *= f;
                        ((CPhysical*)e)->ApplyMoveSpeed();
                        ((CPhysical*)e)->ApplyTurnSpeed();
                    }
                }
            }
        }
    } else {
        for (n = gListMovingEntityPtrs.first; n;) {
            CEntity* e = (CEntity*)n->item;
            n = n->next;
            e->m_flags |= 0x20;
            UpdateRW_57d(e);
        }
    }
    g_bffc28.EndTimer(1);
    UpdateCarRecordings();
    gIkMgr.Func_636460(gTimeStep / 50.0);
    Func_57da00();
    for (n = gListMovingEntityPtrs.first; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if ((e->m_typeStatus & 7) != 3)
            continue;
        ((CPed*)e)->m_intelligence->ProcessAfterProcCol();
        if (((CPhysical*)e)->m_attachedTo) {
            ((CPhysical*)e)->m_ignoredCollisionEntity = (CEntity*)(intptr_t)((CPhysical*)e)->m_attachedTo;
            ((CPed*)e)->PositionOnAttachedEntity();
            UpdateRW_57d(e);
        }
    }
    Func_6cc840();
    for (int i = 0; i < 2; i++)
        if (gPlayerInfos[i].m_ped)
            gPlayerInfos[i].Process(i);
    ProcessScriptedTaskRecords();
    ProcessPedGroups();
    if ((CTimer::m_FrameCounter & 7) == 1)
        Func_57ef90();
    else if ((CTimer::m_FrameCounter & 7) == 5)
        Func_57f140();
}

// line clear of the lists of one sector / repeat sector (see 0x57d780 for which list is which)
// 0x581df0
bool Func_581df0(CPtrNode** sector, CPtrNode** repeat, CColLine* line, bool buildings, bool vehicles,
                 bool peds, bool objects, bool dummies, bool a9, bool a10) {
    if (buildings && !Func_57db90(sector, line, a9, 0))
        return false;
    if (vehicles && !Func_57db90(repeat, line, a9, 0))
        return false;
    if (peds && !Func_57db90(repeat + 1, line, a9, 0))
        return false;
    if (objects && !Func_57db90(repeat + 2, line, a9, a10))
        return false;
    if (dummies && !Func_57db90(sector + 1, line, a9, 0))
        return false;
    return true;
}

// as 0x57dc80 with the bounding-sphere test of 0x57e270
// 0x581ea0
void FindObjectsInRange(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                        bool buildings, bool vehicles, bool peds, bool objects, bool dummies) {
    int x0 = SectorXd_57d(pos->x - radius), y0 = SectorXd_57d(pos->y - radius);
    int x1 = SectorXd_57d(pos->x + radius), y1 = SectorXd_57d(pos->y + radius);
    NextScanCode_57d();
    *count = 0;
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++) {
            int ry = (y & 15) * 16;
            int sx = x > 0 ? x : 0;
            if (sx >= 119) sx = 119;
            int sy = y > 0 ? y : 0;
            if (sy >= 119) sy = 119;
            CPtrNode** sec = SectorHeads(sx + sy * 120);
            CPtrNode** rep = RepeatHeads((x & 15) + ry);
            if (buildings) Func_57e270(&sec[0], pos, radius, flat, count, max, out);
            if (vehicles) Func_57e270(&rep[0], pos, radius, flat, count, max, out);
            if (peds) Func_57e270(&rep[1], pos, radius, flat, count, max, out);
            if (objects) Func_57e270(&rep[2], pos, radius, flat, count, max, out);
            if (dummies) Func_57e270(&sec[1], pos, radius, flat, count, max, out);
        }
}

// ground height at (x, y) from buildings and dummies, down from z 1000 (20 when nothing is hit)
// 0x5829f0
float FindGroundZFor2DCoord(float x, float y) {
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = 1000.0f;
    CColPoint colPoint;
    CEntity* e;
    if (!ProcessVerticalLine(&pos, -1000.0f, &colPoint, &e, 1, 0, 0, 0, 1, 0, 0))
        return 20.0f;
    return colPoint.point.z;
}

// ground height below (x, y, z) from buildings (0 when nothing is hit)
// 0x582a50
float GroundZ(float x, float y, float z, bool* found, CEntity** hit) {
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    CColPoint colPoint;
    CEntity* e;
    if (!ProcessVerticalLine(&pos, -1000.0f, &colPoint, &e, 1, 0, 0, 0, 0, 0, 0)) {
        if (found)
            *found = false;
        if (hit)
            *hit = 0;
        return 0.0f;
    }
    if (found)
        *found = true;
    if (hit)
        *hit = e;
    return colPoint.point.z;
}

// 0x582ad0
float FindRoofZFor3DCoord(float x, float y, float z, bool* found) {
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    CColPoint colPoint;
    CEntity* entity;
    if (!ProcessVerticalLine(&pos, 1000.0f, &colPoint, &entity, 1, 0, 0, 0, 1, 0, 0)) {
        if (!found) {
            printf("THERE IS NO MAP BELOW THE FOLLOWING COORS:%f %f %f. (FindGroundZFor3DCoord)\n",
                   pos.x, pos.y, pos.z);
            return 20.0f;
        }
        *found = false;
        return 20.0f;
    }
    if (found)
        *found = true;
    return colPoint.point.z;
}

// 0x582b70
float FindCeilingZFor2DCoord_582b70(float x, float y) {
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = -1000.0f;
    CColPoint colPoint;
    CEntity* e;
    if (!ProcessVerticalLine(&pos, 1000.0f, &colPoint, &e, 1, 0, 0, 0, 1, 0, 0))
        return 20.0f;
    return colPoint.point.z;
}

// the first entity (in the sectors the sphere covers) whose collision touches the sphere
// 0x5831a0
CEntity* TestSphereAgainstWorld(CVector centre, float radius, CEntity* ignore, bool buildings, bool vehicles, bool peds,
                     bool objects, bool dummies, bool checkTime) {
    CEntity* found = 0;
    int x0 = SectorXd_57d(centre.x - radius);
    int y0 = SectorXd_57d(centre.y - radius);
    int x1 = SectorXd_57d(centre.x + radius);
    int y1 = SectorXd_57d(centre.y + radius);
    NextScanCode_57d();
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++) {
            int sx = x > 0 ? x : 0;
            if (sx >= 119) sx = 119;
            int sy = y > 0 ? y : 0;
            if (sy >= 119) sy = 119;
            CPtrNode** sec = SectorHeads(sx + sy * 120);
            CPtrNode** rep = RepeatHeads((x & 15) + ((y & 15) << 4));
            if (buildings && (found = Func_57f3f0(&sec[0], centre, radius, ignore, 0)) != 0)
                return found;
            if (vehicles && (found = Func_57f3f0(&rep[0], centre, radius, ignore, 0)) != 0)
                return found;
            if (peds && (found = Func_57f3f0(&rep[1], centre, radius, ignore, 0)) != 0)
                return found;
            if (objects && (found = Func_57f3f0(&rep[2], centre, radius, ignore, checkTime)) != 0)
                return found;
            if (dummies && (found = Func_57f3f0(&sec[1], centre, radius, ignore, 0)) != 0)
                return found;
        }
    return found;
}

static inline CVector* EntPos_583(CPhysical* e) {
    return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
}
// clears an area: random peds (0x5fb1d0, not the player's group) and deletable, unseen vehicles
// (with their occupants, unless one is in the player's group) within radius (2d) of centre, then the
// objects, 0xbff250, 0x57fba0, 0x7697b0 and 0x45aa40 for the same area (0x76cc60 / 0x746ee0 too when a3)
// 0x583470
void ClearArea(CVector* centre, float radius, bool a3) {
    ObjectPool<CPed>* peds = gPedPool;
    ObjectPool<CVehiclePoolSlot>* vehs = gVehiclePool;
    int pn = peds->size;
    for (int i = 0; i < pn; i++) {
        if (peds->flags[i].free)
            continue;
        CPed* ped = ((CPed*)(&peds->objects[i]));
        if (!ped || ped->IsPlayer() || !ped->CanBeRemoved())
            continue;
        CVector p = *EntPos_583((CPhysical*)ped);
        if ((p.x - centre->x) * (p.x - centre->x) + (p.y - centre->y) * (p.y - centre->y) < radius * radius) {
            CPedGroup* group = FindPedGroupOf(FindPlayerPed(-1));
            if (!group || !group->membership.IsFollower(ped))
                RemovePedFromWorld(ped);
        }
    }
    for (int i = 0; i < vehs->size; i++) {
        if (vehs->flags[i].free)
            continue;
        CVehicle* v = &vehs->objects[i];
        if (!v)
            continue;
        CPedGroup* group = FindPedGroupOf(FindPlayerPed(-1));
        bool keep = false;
        for (int k = 0; k < v->m_nMaxPassengers; k++) {
            CPed* occ = v->m_passengers[k];
            if (occ && group && group->membership.IsFollower(occ)) {
                keep = true;
                break;
            }
        }
        if (keep)
            continue;
        if (v == ((CPed*)FindPlayerPed(-1))->m_pContactEntity && v->m_nVehicleType == 5)
            continue;
        CVector p = *EntPos_583((CPhysical*)v);
        if (!((p.y - centre->y) * (p.y - centre->y) + (p.x - centre->x) * (p.x - centre->x) < radius * radius) || (v->m_vehicleFlagBytes[0] & 8) || !v->CanBeDeleted() || IsPointInsideAnyGarage(EntPos_583((CPhysical*)v)))
            continue;
        CPed** driver = &v->m_driver;
        if (*driver) {
            RemovePedFromWorld(*driver);
            if (*driver)
                ((CEntity*)*driver)->CleanUpOldReference((CEntity**)driver);
            *driver = 0;
        }
        for (int k = 0; k < v->m_nMaxPassengers; k++) {
            CPed* occ = v->m_passengers[k];
            if (occ) {
                v->RemovePassenger(occ);
                RemovePedFromWorld(occ);
            }
        }
        if (IsKeptCar(v))
            Func_44d740(v);
        RemoveKeptCar((CEntity*)v);
        CEntity* e = (CEntity*)v;
        e->Remove();
        unsigned char t = e->m_typeStatus & 7;
        if (t > 1 && t < 5)
            ((CPhysical*)e)->RemoveFromMovingList();
        delete e;
    }
    Func_5b8ae0(*centre, radius);
    gFireManager.ExtinguishPoint(centre->x, centre->y, centre->z, radius);
    Func_57fba0(*centre, radius);
    Func_7697b0(centre->x, centre->y, centre->z, radius);
    if (a3) {
        RemoveAllProjectiles();
        TidyUpShadows();
    }
    CPickups::RemoveUnnecessaryPickups(centre, radius);
}

// sector coordinates of a world coordinate (the original calls floor 0x853c10 here: an opaque call,
// not the intrinsic)
#pragma function(floor)
static inline int SectorOf_583(float f) { return (int)floor((float)(f / 50.0 + 60.0)); }
#pragma intrinsic(floor)
// The line walk is written out in both line tests, as one flat function per test like the original (a
// shared template scores worse: it inlines to 15 visits with one col line slot per visit, frame 0x238
// against 0x3c). The original has 17 sector visits per test: 5 call GetSector (the single sector and
// the general case's first column, both directions) and 12 inline GetSector's clamp+index body. Our
// build cannot inline 0x407410 (its definition is in Streaming.cpp), so all 17 call it. The col line
// of each visit is a local in the loop: 15 of the 17 fit one 0x1c-byte slot here, the original's all
// fit one 0x1c-byte slot. The last column of each direction branch ascends when yEnd < y1 and descends
// otherwise (0x583ff0 / 0x5844be / 0x58462f).
// 0x583820
bool IsLineOfSightClear(CVector* s, CVector* e, bool b, bool v, bool p, bool o, bool d, bool a9, bool a10) {
    NextScanCode_57d();
    int x0 = SectorOf_583(s->x), y0 = SectorOf_583(s->y), x1 = SectorOf_583(e->x), y1 = SectorOf_583(e->y);
    if (x0 == x1) {
        if (y0 == y1) {
            CSector* sec = GetSector(x0, y0);
            CColLine line(*s, *e);
            return Func_581df0(&sec->buildings.head, RepeatHeads((y0 & 15) * 16 + (x0 & 15)),
                               &line, b, v, p, o, d, a9, a10);
        }
        if (y0 < y1) {
            for (int y = y0; y <= y1; y++) {
                CSector* sec = GetSector(x0, y);
                CColLine line(*s, *e);
                if (!Func_581df0(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x0 & 15)),
                                 &line, b, v, p, o, d, a9, a10))
                    return false;
            }
        } else {
            for (int y = y0; y >= y1; y--) {
                CSector* sec = GetSector(x0, y);
                CColLine line(*s, *e);
                if (!Func_581df0(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x0 & 15)),
                                 &line, b, v, p, o, d, a9, a10))
                    return false;
            }
        }
        return true;
    }
    if (y0 == y1) {
        if (x0 < x1) {
            for (int x = x0; x <= x1; x++) {
                CSector* sec = GetSector(x, y0);
                CColLine line(*s, *e);
                if (!Func_581df0(&sec->buildings.head, RepeatHeads((y0 & 15) * 16 + (x & 15)),
                                 &line, b, v, p, o, d, a9, a10))
                    return false;
            }
        } else {
            for (int x = x0; x >= x1; x--) {
                CSector* sec = GetSector(x, y0);
                CColLine line(*s, *e);
                if (!Func_581df0(&sec->buildings.head, RepeatHeads((y0 & 15) * 16 + (x & 15)),
                                 &line, b, v, p, o, d, a9, a10))
                    return false;
            }
        }
        return true;
    }
    float slope = (e->y - s->y) / (e->x - s->x);
    int yEnd;
    if (e->x <= s->x) {
        yEnd = SectorOf_583(s->y + slope * ((float)(x0 - 60) * 50.0f - s->x));
        if (yEnd > y0) {
            for (int y = y0; y <= yEnd; y++) {
                CSector* sec = GetSector(x0, y);
                CColLine line(*s, *e);
                if (!Func_581df0(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x0 & 15)),
                                 &line, b, v, p, o, d, a9, a10))
                    return false;
            }
        } else {
            for (int y = y0; y >= yEnd; y--) {
                CSector* sec = GetSector(x0, y);
                CColLine line(*s, *e);
                if (!Func_581df0(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x0 & 15)),
                                 &line, b, v, p, o, d, a9, a10))
                    return false;
            }
        }
        for (int x = x0 - 1; x > x1; x--) {
            int from = yEnd;
            yEnd = SectorOf_583(s->y + slope * ((float)(x - 60) * 50.0f - s->x));
            if (yEnd > from) {
                for (int y = from; y <= yEnd; y++) {
                    CSector* sec = GetSector(x, y);
                    CColLine line(*s, *e);
                    if (!Func_581df0(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x & 15)),
                                     &line, b, v, p, o, d, a9, a10))
                        return false;
                }
            } else {
                for (int y = from; y >= yEnd; y--) {
                    CSector* sec = GetSector(x, y);
                    CColLine line(*s, *e);
                    if (!Func_581df0(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x & 15)),
                                     &line, b, v, p, o, d, a9, a10))
                        return false;
                }
            }
        }
        // the last column descends when yEnd >= y1 (0x583ff0 / 0x5844be / 0x58462f), as VisitColumn did
        if (yEnd < y1) {
            for (int y = yEnd; y <= y1; y++) {
                CSector* sec = GetSector(x1, y);
                CColLine line(*s, *e);
                if (!Func_581df0(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x1 & 15)),
                                 &line, b, v, p, o, d, a9, a10))
                    return false;
            }
        } else {
            for (int y = yEnd; y >= y1; y--) {
                CSector* sec = GetSector(x1, y);
                CColLine line(*s, *e);
                if (!Func_581df0(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x1 & 15)),
                                 &line, b, v, p, o, d, a9, a10))
                    return false;
            }
        }
        return true;
    } else {
        yEnd = SectorOf_583(s->y + slope * ((float)(x0 - 59) * 50.0f - s->x));
        if (yEnd > y0) {
            for (int y = y0; y <= yEnd; y++) {
                CSector* sec = GetSector(x0, y);
                CColLine line(*s, *e);
                if (!Func_581df0(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x0 & 15)),
                                 &line, b, v, p, o, d, a9, a10))
                    return false;
            }
        } else {
            for (int y = y0; y >= yEnd; y--) {
                CSector* sec = GetSector(x0, y);
                CColLine line(*s, *e);
                if (!Func_581df0(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x0 & 15)),
                                 &line, b, v, p, o, d, a9, a10))
                    return false;
            }
        }
        for (int x = x0 + 1; x < x1; x++) {
            int from = yEnd;
            yEnd = SectorOf_583(s->y + slope * ((float)(x - 59) * 50.0f - s->x));
            if (yEnd > from) {
                for (int y = from; y <= yEnd; y++) {
                    CSector* sec = GetSector(x, y);
                    CColLine line(*s, *e);
                    if (!Func_581df0(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x & 15)),
                                     &line, b, v, p, o, d, a9, a10))
                        return false;
                }
            } else {
                for (int y = from; y >= yEnd; y--) {
                    CSector* sec = GetSector(x, y);
                    CColLine line(*s, *e);
                    if (!Func_581df0(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x & 15)),
                                     &line, b, v, p, o, d, a9, a10))
                        return false;
                }
            }
        }
        // the last column descends when yEnd >= y1 (0x583ff0 / 0x5844be / 0x58462f), as VisitColumn did
        if (yEnd < y1) {
            for (int y = yEnd; y <= y1; y++) {
                CSector* sec = GetSector(x1, y);
                CColLine line(*s, *e);
                if (!Func_581df0(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x1 & 15)),
                                 &line, b, v, p, o, d, a9, a10))
                    return false;
            }
        } else {
            for (int y = yEnd; y >= y1; y--) {
                CSector* sec = GetSector(x1, y);
                CColLine line(*s, *e);
                if (!Func_581df0(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x1 & 15)),
                                 &line, b, v, p, o, d, a9, a10))
                    return false;
            }
        }
        return true;
    }
}

// line test over one sector's lists (see 0x57d780) with 0x5801d0; 0xc100ac only applies to the
// buildings list and from the vehicles on when it was positive; the 0xc100b7/b9 modes only to peds
// 0x584640
bool Func_584640(CPtrNode** sector, CPtrNode** repeat, CColLine* line, CColPoint* colPoint, float* dist, CEntity** hit,
                 bool buildings, bool vehicles, bool peds, bool objects, bool dummies, bool a11, bool a12, bool a13) {
    float best = *dist;
    float grow = g_c100ac;
    char b9 = g_c100b9 != 0;
    char b7 = g_c100b7 != 0;
    g_c100ac = 0.0f;
    g_c100b9 = 0;
    g_c100b7 = 0;
    if (buildings)
        Func_5801d0(sector, line, colPoint, &best, hit, a11, 0, a13);
    if (grow > 0.0f)
        g_c100ac = grow;
    if (vehicles)
        Func_5801d0(repeat, line, colPoint, &best, hit, a11, 0, a13);
    if (peds) {
        if (b9)
            g_c100b9 = 1;
        if (b7)
            g_c100b7 = 1;
        Func_5801d0(repeat + 1, line, colPoint, &best, hit, a11, 0, a13);
        g_c100b9 = 0;
        g_c100b7 = 0;
    }
    if (objects)
        Func_5801d0(repeat + 2, line, colPoint, &best, hit, a11, a12, a13);
    if (dummies)
        Func_5801d0(sector + 1, line, colPoint, &best, hit, a11, 0, a13);
    g_c100b9 = b9;
    g_c100b7 = b7;
    if (best < *dist) {
        *dist = best;
        return true;
    }
    return false;
}

// the nearest hit along the line over every sector it crosses (0x584640 each); true when something
// was hit (distance below 1)
// 0x584a90
bool ProcessLineOfSight(CVector* s, CVector* e, CColPoint* colPoint, CEntity** hit, bool b, bool v, bool p, bool o, bool d,
                        bool a11, bool a12, bool a13) {
    NextScanCode_57d();
    CWorld::ms_iProcessLineNumCrossings = 0;
    *hit = 0;
    // the walk is written out (as in IsLineOfSightClear): 17 sector visits, the col line in one slot;
    // the single-sector path returns 0x584640's result (0x584c0c), the other visits only update dist
    int x0 = SectorOf_583(s->x), y0 = SectorOf_583(s->y), x1 = SectorOf_583(e->x), y1 = SectorOf_583(e->y);
    float dist = 1.0f;
    if (x0 == x1) {
        if (y0 == y1) {
            CSector* sec = GetSector(x0, y0);
            CColLine line(*s, *e);
            return Func_584640(&sec->buildings.head, RepeatHeads((y0 & 15) * 16 + (x0 & 15)), &line, colPoint,
                               &dist, hit, b, v, p, o, d, a11, a12, a13);
        }
        if (y0 < y1) {
            for (int y = y0; y <= y1; y++) {
                CSector* sec = GetSector(x0, y);
                CColLine line(*s, *e);
                Func_584640(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x0 & 15)), &line, colPoint,
                            &dist, hit, b, v, p, o, d, a11, a12, a13);
            }
        } else {
            for (int y = y0; y >= y1; y--) {
                CSector* sec = GetSector(x0, y);
                CColLine line(*s, *e);
                Func_584640(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x0 & 15)), &line, colPoint,
                            &dist, hit, b, v, p, o, d, a11, a12, a13);
            }
        }
        return dist < 1.0f;
    }
    if (y0 == y1) {
        if (x0 < x1) {
            for (int x = x0; x <= x1; x++) {
                CSector* sec = GetSector(x, y0);
                CColLine line(*s, *e);
                Func_584640(&sec->buildings.head, RepeatHeads((y0 & 15) * 16 + (x & 15)), &line, colPoint,
                            &dist, hit, b, v, p, o, d, a11, a12, a13);
            }
        } else {
            for (int x = x0; x >= x1; x--) {
                CSector* sec = GetSector(x, y0);
                CColLine line(*s, *e);
                Func_584640(&sec->buildings.head, RepeatHeads((y0 & 15) * 16 + (x & 15)), &line, colPoint,
                            &dist, hit, b, v, p, o, d, a11, a12, a13);
            }
        }
        return dist < 1.0f;
    }
    float slope = (e->y - s->y) / (e->x - s->x);
    int yEnd;
    if (e->x <= s->x) {
        yEnd = SectorOf_583(s->y + slope * ((float)(x0 - 60) * 50.0f - s->x));
        if (yEnd > y0) {
            for (int y = y0; y <= yEnd; y++) {
                CSector* sec = GetSector(x0, y);
                CColLine line(*s, *e);
                Func_584640(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x0 & 15)), &line, colPoint,
                            &dist, hit, b, v, p, o, d, a11, a12, a13);
            }
        } else {
            for (int y = y0; y >= yEnd; y--) {
                CSector* sec = GetSector(x0, y);
                CColLine line(*s, *e);
                Func_584640(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x0 & 15)), &line, colPoint,
                            &dist, hit, b, v, p, o, d, a11, a12, a13);
            }
        }
        for (int x = x0 - 1; x > x1; x--) {
            int from = yEnd;
            yEnd = SectorOf_583(s->y + slope * ((float)(x - 60) * 50.0f - s->x));
            if (yEnd > from) {
                for (int y = from; y <= yEnd; y++) {
                    CSector* sec = GetSector(x, y);
                    CColLine line(*s, *e);
                    Func_584640(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x & 15)), &line, colPoint,
                                &dist, hit, b, v, p, o, d, a11, a12, a13);
                }
            } else {
                for (int y = from; y >= yEnd; y--) {
                    CSector* sec = GetSector(x, y);
                    CColLine line(*s, *e);
                    Func_584640(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x & 15)), &line, colPoint,
                                &dist, hit, b, v, p, o, d, a11, a12, a13);
                }
            }
        }
        // the last column descends when yEnd >= y1 (0x585319 / 0x58584e), as VisitColumn did
        if (yEnd < y1) {
            for (int y = yEnd; y <= y1; y++) {
                CSector* sec = GetSector(x1, y);
                CColLine line(*s, *e);
                Func_584640(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x1 & 15)), &line, colPoint,
                            &dist, hit, b, v, p, o, d, a11, a12, a13);
            }
        } else {
            for (int y = yEnd; y >= y1; y--) {
                CSector* sec = GetSector(x1, y);
                CColLine line(*s, *e);
                Func_584640(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x1 & 15)), &line, colPoint,
                            &dist, hit, b, v, p, o, d, a11, a12, a13);
            }
        }
    } else {
        yEnd = SectorOf_583(s->y + slope * ((float)(x0 - 59) * 50.0f - s->x));
        if (yEnd > y0) {
            for (int y = y0; y <= yEnd; y++) {
                CSector* sec = GetSector(x0, y);
                CColLine line(*s, *e);
                Func_584640(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x0 & 15)), &line, colPoint,
                            &dist, hit, b, v, p, o, d, a11, a12, a13);
            }
        } else {
            for (int y = y0; y >= yEnd; y--) {
                CSector* sec = GetSector(x0, y);
                CColLine line(*s, *e);
                Func_584640(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x0 & 15)), &line, colPoint,
                            &dist, hit, b, v, p, o, d, a11, a12, a13);
            }
        }
        for (int x = x0 + 1; x < x1; x++) {
            int from = yEnd;
            yEnd = SectorOf_583(s->y + slope * ((float)(x - 59) * 50.0f - s->x));
            if (yEnd > from) {
                for (int y = from; y <= yEnd; y++) {
                    CSector* sec = GetSector(x, y);
                    CColLine line(*s, *e);
                    Func_584640(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x & 15)), &line, colPoint,
                                &dist, hit, b, v, p, o, d, a11, a12, a13);
                }
            } else {
                for (int y = from; y >= yEnd; y--) {
                    CSector* sec = GetSector(x, y);
                    CColLine line(*s, *e);
                    Func_584640(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x & 15)), &line, colPoint,
                                &dist, hit, b, v, p, o, d, a11, a12, a13);
                }
            }
        }
        if (yEnd < y1) {
            for (int y = yEnd; y <= y1; y++) {
                CSector* sec = GetSector(x1, y);
                CColLine line(*s, *e);
                Func_584640(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x1 & 15)), &line, colPoint,
                            &dist, hit, b, v, p, o, d, a11, a12, a13);
            }
        } else {
            for (int y = yEnd; y >= y1; y--) {
                CSector* sec = GetSector(x1, y);
                CColLine line(*s, *e);
                Func_584640(&sec->buildings.head, RepeatHeads((y & 15) * 16 + (x1 & 15)), &line, colPoint,
                            &dist, hit, b, v, p, o, d, a11, a12, a13);
            }
        }
    }
    return dist < 1.0f;
}

// 0x585a00
const char* CZone::Func_585a00() { return gText.Get(label); }

// 0x57d240
CSector::CSector() {} // the members' constructors, inlined

// 0x57c320
CSector::~CSector() {} // the members' destructors flush the lists

// bulk pass (agent 5): the rest of the unit, address order

// line test along a sector list collecting every hit (not just the nearest) into the col point array
// at 0xc2e588; after a hit the line goes on from the hit point (0.1 further) through the same entity
// 0x57c8b0
bool Func_57c8b0(CPtrNode** list, CColLine* line, void* point, bool flags, int* stored) {
    CPtrNode* n = *list;
    float l[8]; // start (x, y, z, pad), end (x, y, z, pad)
    memcpy(l, ((void*)line), sizeof(l));
    CEntity* e = 0;
    bool again = false;
    int dir = -1;
    if (l[6] - l[2] >= 0.0)
        dir = 1;
    for (;;) {
        if (!n && !again)
            return gNumColPoints_c100c4 > 0;
        if (!again) {
            e = (CEntity*)n->item;
            n = n->next;
            memcpy(l, ((void*)line), sizeof(l));
        }
        again = false;
        if (ScanCode_57c(e) == gScanCode || !(e->m_flags & 1))
            continue;
        ScanCode_57c(e) = gScanCode;
        float dist = 1.0f;
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix(e->m_matrix);
        }
        CColPoint cp;
        CMatrix* m = e->m_matrix;
        if (!ProcessLineOfSightColModel(l, m, e->GetColModel(), &cp, &dist, flags, false, 0) || gNumColPoints_c100c4 >= 32)
            continue;
        l[0] = cp.point.x;
        l[1] = cp.point.y;
        l[2] = cp.point.z;
        bool beyond = dir == 1 ? l[6] - cp.point.z > 0.0 : l[6] - cp.point.z < 0.0;
        if (beyond) {
            ScanCode_57c(e) = gScanCode - 1;
            again = true;
            gaTempSphereColPoints[gNumColPoints_c100c4].Assign(&cp);
            gNumColPoints_c100c4 += 1;
        } else {
            again = false;
        }
        l[2] = dir * 0.1f + l[2];
    }
}

// every entity of the list out of the world and deleted (vehicles, peds, objects also off the moving list)
static inline void DeleteList_57c(CPtrNode* n) {
    while (n) {
        CEntity* e = (CEntity*)n->item;
        CPtrNode* next = n->next;
        e->Remove();
        unsigned char t = e->m_typeStatus & 7;
        if (t > 1 && t < 5)
            ((CPhysical*)e)->RemoveFromMovingList();
        CEntity* d = (CEntity*)n->item;
        if (d)
            delete d;
        n = next;
    }
}

// same with the type bitfield (the codegen differs from DeleteList_57c)
// ShutdownWorld inlines all six traversals. MSVC otherwise outlines the later ones.
static __forceinline void DeleteList_57d(CPtrNode* n) {
    while (n) {
        CEntity* e = (CEntity*)n->item;
        CPtrNode* next = n->next;
        e->Remove();
        if (e->m_type > 1 && e->m_type < 5)
            ((CPhysical*)e)->RemoveFromMovingList();
        CEntity* d = (CEntity*)n->item;
        if (d)
            delete d;
        n = next;
    }
}

// every building and dummy of the sectors and every object of the repeat sectors deleted
// 0x57ca50
void Func_57ca50() {
    for (CPtrNode** s = SectorHeads(0); (intptr_t)s < (intptr_t)&gSectors[120 * 120]; s += 2) {
        DeleteList_57c(s[0]);
        DeleteList_57c(s[1]);
        ((CPtrList*)&s[0])->Flush();
        ((CPtrListDouble*)&s[1])->Flush();
    }
    for (CPtrNode** r = &RepeatHeads(0)[2]; (intptr_t)r < (intptr_t)&RepeatHeads(256)[2]; r += 3)
        DeleteList_57c(*r);
}

// walks a list and the lists of its items (does nothing)
// 0x57cb60
void WalkNodePairs(CPtrNode** list) {
    CPtrNode* n = *list;
    while (n) {
        CPtrNode* nx = n->next;
        for (CPtrNode* m = nx; m; m = m->next) {
        }
        n = nx;
    }
}

// counts the list's entities (new scan code) per model index into counts
// 0x57cb90
void CountModelsInList(CPtrNode** list, int* counts) {
    CPtrNode* n = *list;
    if (n) {
        unsigned short code = gScanCode;
        do {
            CEntity* e = (CEntity*)n->item;
            if (ScanCode_57c(e) != code) {
                ScanCode_57c(e) = code;
                counts[e->m_modelIndex]++;
                code = gScanCode;
            }
        } while ((n = n->next) != 0);
    }
}

// vehicles of the list (not the player's) inside box 2 with one of the car missions 2-5, 0x3c, 0x3d:
// +0x3bb set, +0x3bc = now + 2000, and when a col sphere reaches into box 1 the move speed towards
// the box's centre side is cleared
// 0x57cc50
void Func_57cc50(CPtrNode** list, float x1, float y1, float x2, float y2, float bx1, float by1, float bx2, float by2) {
    for (CPtrNode* n = *list; n;) {
        CVehicle* v = (CVehicle*)n->item;
        n = n->next;
        if (ScanCode_57c(v) == gScanCode)
            continue;
        ScanCode_57c(v) = gScanCode;
        if (v == FindPlayerVehicle(-1, false))
            continue;
        if (!((v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement)->x > bx1 && (v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement)->x < bx2 && (v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement)->y > by1 && (v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement)->y < by2))
            continue;
        if (!(v->m_nVehicleUpperFlags & 1)) // CVehicle declares no fields this far (CTrain pads from 0x138)
            continue;
        char m = (char)v->m_autoPilot.m_nCarMission;
        if (m != 2 && m != 3 && m != 4 && m != 5 && m != 0x3d && m != 0x3c)
            continue;
        v->m_autoPilot.m_nTempAction = 1;
        v->m_autoPilot.m_nTempActionTime = gTimeMs + 2000;
        bool touches = false;
        CColData* col = v->GetColModel()->m_pColData;
        for (int i = 0; i < (short)col->m_nNumSpheres; i++) {
            CColSphere* sph = &col->m_pSpheres[i];
            CVector c;
            MultiplyMatrixWithVector(&c, v->m_matrix, &sph->m_center);
            float r = sph->m_radius;
            if (x1 < c.x + r && c.x - r < x2 && y1 < c.y + r && c.y - r < y2)
                touches = true;
        }
        if (touches) {
            if ((v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement)->x > (x2 + x1) * 0.5)
                v->m_vecMoveSpeed.x = v->m_vecMoveSpeed.x >= 0.0 ? v->m_vecMoveSpeed.x : 0.0f;
            else
                v->m_vecMoveSpeed.x = v->m_vecMoveSpeed.x <= 0.0 ? v->m_vecMoveSpeed.x : 0.0f;
            if ((v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement)->y > (y2 + y1) * 0.5)
                v->m_vecMoveSpeed.y = v->m_vecMoveSpeed.y >= 0.0 ? v->m_vecMoveSpeed.y : 0.0f;
            else
                v->m_vecMoveSpeed.y = v->m_vecMoveSpeed.y <= 0.0 ? v->m_vecMoveSpeed.y : 0.0f;
        }
    }
}

// peds of the list inside the box that are not the player (nor led by the player) and attack the
// player or the player's vehicle (tasks 1000 / 1003): cops leave the pursuit, and every one gets a
// script command to stand still
// 0x57cf00
void Func_57cf00(CPtrNode** list, float x1, float y1, float x2, float y2) {
    CPtrNode*& n = *(CPtrNode**)&list; // the loop cursor lives in the parameter slot
    for (n = *list; n;) {
        CPtrNode* cur = n;
        n = cur->next;
        CPed* ped = (CPed*)cur->item;
        unsigned short scan = ScanCode_57c(ped);
        if (scan == gScanCode)
            continue;
        ScanCode_57c(ped) = gScanCode;
        CPedGroup* g = FindPedGroupOf(ped);
        CPed* leader = g ? g->membership.GetLeader() : 0;
        if ((CEntity*)ped == (CEntity*)FindPlayerPed(-1) || (CEntity*)leader == (CEntity*)FindPlayerPed(-1))
            continue;
        CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        if (!(x1 < p->x && p->x < x2 && y1 < p->y && p->y < y2))
            continue;
        CTask* t = (&ped->m_intelligence->m_TaskMgr)->FindActiveTaskByType(1000);
        CEntity* target1 = t ? ((CTaskComplexKillPedOnFoot*)t)->m_PedToKill : 0;
        t = (&ped->m_intelligence->m_TaskMgr)->FindActiveTaskByType(0x3eb);
        CEntity* target2 = t ? (CEntity*)((CTaskComplexDestroyCar*)t)->m_VehicleToDestroy : 0;
        if (target1 != (CEntity*)FindPlayerPed(-1) && !(target2 && target2 == FindPlayerVehicle(-1, false)))
            continue;
        if (!ped->IsAlive())
            continue;
        if (ped->m_pedType == 6)
            FindPlayerWanted(-1)->RemovePursuitCop(ped);
        CEventScriptCommand ev(3, new CTaskSimpleStandStill(0, true, false, 8.0f), false);
        ped->m_intelligence->GetEventGroup()->Add(&ev, 0);
    }
}

// everything out of the world: the lod lists, repeat sectors and sectors deleted, the lists
// checked (messages only), the moving / object lists flushed, the players' data freed
// name: Android CWorld::ShutDown (CIplStore::Shutdown, lod/repeat lists)
// 0x57d250
void ShutdownWorld() {
    ShutdownIplStore();
    for (int k = 0; k < 30 * 30; k++)
        DeleteList_57d(gLodLists[k].head);
    for (int k = 0; k < 16 * 16; k++) {
        CRepeatSector& sector = gRepeatSectors[k];
        DeleteList_57d(sector.lists[0].AsPtrList()->head);
        DeleteList_57d(sector.lists[1].AsPtrList()->head);
        DeleteList_57d(sector.lists[2].AsPtrList()->head);
    }
    for (int k = 0; k < 120 * 120; k++) {
        CSector& sector = gSectors[k];
        DeleteList_57d(sector.buildings.head);
        DeleteList_57d(sector.dummies.AsPtrList()->head);
        sector.buildings.Flush();
        sector.dummies.Flush();
    }
    for (int i = 0; i < 120 * 120; ++i) {
        CSector& sector = gSectors[i];
        if (sector.buildings.head) {
            sprintf(gStatNameBuf, "Building overlap list %d,%d not empty\n", (unsigned)i % 120, (unsigned)i / 120);
            sector.buildings.Flush();
        }
        if (sector.dummies.first) {
            sprintf(gStatNameBuf, "Dummy overlap list %d,%d not empty\n", (unsigned)i % 120, (unsigned)i / 120);
            sector.dummies.Flush();
        }
    }
    for (int i = 0; i < 16 * 16; ++i) {
        CRepeatSector& sector = gRepeatSectors[i];
        if (sector.lists[0].first) {
            sprintf(gStatNameBuf, "Vehicle overlap list %d,%d not empty\n", (unsigned)i % 120, (unsigned)i / 120);
            sector.lists[0].Flush();
        }
        if (sector.lists[1].first) {
            sprintf(gStatNameBuf, "Ped overlap list %d,%d not empty\n", (unsigned)i % 120, (unsigned)i / 120);
            sector.lists[1].Flush();
        }
        if (sector.lists[2].first) {
            sprintf(gStatNameBuf, "Object overlap list %d,%d not empty\n", (unsigned)i % 120, (unsigned)i / 120);
            sector.lists[2].Flush();
        }
    }
    gListMovingEntityPtrs.Flush();
    gListObjectsWithControlCode.Flush();
    for (unsigned p = 0; p < 2; p++)
        gPlayerInfos[p].m_PlayerData.ClearIntelligence();
}

// before a new game: cutscene cleared (when running), several systems reset, every vehicle and
// ped of the repeat sectors deleted
// name: Android CWorld::ClearForRestart
// 0x57d5d0
void ClearWorldForRestart() {
    if (gCutsceneState == 2)
        DeleteCutsceneData();
    RemoveAllProjectiles();
    DeleteAllTempObjects();
    DeleteAllMissionObjects();
    ConvertAllObjectsToDummyObjects();
    // the first sector is always below the end, so the loop has no entry test
    CPtrNode** r = RepeatHeads(0);
    do {
        DeleteList_57d(r[1]);
        DeleteList_57d(r[0]);
        r += 3;
    } while ((intptr_t)r < (intptr_t)&gRepeatSectors[256]);
    CPickups::ReInit();
    CheckPoolsEmpty();
}

// every collidable building of the sectors covering the box marked as scanned (new scan code)
// 0x57d860
void Func_57d860(float x1, float y1, float x2, float y2) {
    int sx1 = (int)floor((float)(x1 / 50.0 + 60.0));
    int x0 = sx1 > 0 ? sx1 : 0;
    int sy1 = (int)floor((float)(y1 / 50.0 + 60.0));
    int y0 = sy1 > 0 ? sy1 : 0;
    int sx2 = (int)floor((float)(x2 / 50.0 + 60.0));
    if (sx2 >= 120)
        sx2 = 120; // sic: the original clamps to 120 here, the cell index clamps below
    int sy2 = (int)floor((float)(y2 / 50.0 + 60.0));
    if (sy2 >= 120)
        sy2 = 120; // sic
    unsigned short code;
    if (gScanCode < 0xffff) {
        code = ++gScanCode;
    } else {
        ClearScanCodes();
        code = gScanCode = 1;
    }
    for (int y = y0; y <= sy2; y++) {
        for (int x = x0; x <= sx2; x++) {
            int cx = x > 0 ? x : 0;
            if (cx >= 119)
                cx = 119;
            int cy = y > 0 ? y : 0;
            if (cy >= 119)
                cy = 119;
            for (CPtrNode* n = SectorHeads(cx + cy * 120)[0]; n;) {
                CEntity* e = (CEntity*)n->item;
                n = n->next;
                if (ScanCode_57c(e) != code && (e->m_flags & 1)) {
                    ScanCode_57c(e) = code;
                    code = gScanCode;
                }
            }
        }
    }
}

static inline CVector* Pos_57e(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
static inline float ColRadius_57e(CEntity* e) { return gModelInfos[e->m_modelIndex]->m_pColModel->m_boundSphere.m_radius; } // model's col model, bounding sphere radius

// entities of the list (new scan code) whose bounding sphere's cube overlaps the box mn..mx, up to max, into out
// 0x57e370
void Func_57e370(CPtrNode** list, CVector* mn, CVector* mx, short* count, short max, CEntity** out) {
    for (CPtrNode* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (ScanCode_57c(e) == gScanCode)
            continue;
        ScanCode_57c(e) = gScanCode;
        if (Pos_57e(e)->x + ColRadius_57e(e) >= mn->x && Pos_57e(e)->x - ColRadius_57e(e) <= mx->x && Pos_57e(e)->y + ColRadius_57e(e) >= mn->y && Pos_57e(e)->y - ColRadius_57e(e) <= mx->y && Pos_57e(e)->z + ColRadius_57e(e) >= mn->z && Pos_57e(e)->z - ColRadius_57e(e) <= mx->z && *count < max) {
            if (out)
                out[*count] = e;
            ++*count;
        }
    }
}

// the same against a box in the space of matrix m around origin (bounding spheres moved into it)
// 0x57e4a0
void Func_57e4a0(CPtrNode** list, float* box, CMatrix* m, CVector* origin, short* count, short max, CEntity** out) {
    for (CPtrNode* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (ScanCode_57c(e) == gScanCode)
            continue;
        ScanCode_57c(e) = gScanCode;
        CVector t;
        float sph[4];
        CVector* p = Pos_57e(e);
        *(CVector*)sph = *p;
        sph[3] = ColRadius_57e(e);
        sph[0] = sph[0] - origin->x;
        sph[1] = sph[1] - origin->y;
        sph[2] = sph[2] - origin->z;
        CVector* r = (&(t = Multiply3x3_VM(*((CVector*)sph), *m)));
        *(CVector*)sph = *r;
        if (TestSphereBox(sph, box) && *count < max) {
            if (out)
                out[*count] = e;
            ++*count;
        }
    }
}

// 0x57e370's test for mission entities only: vehicles (+0x4a4), peds (+0x484) or objects (+0x13c 2 or 6)
// 0x57e590
void Func_57e590(CPtrNode** list, CVector* mn, CVector* mx, short* count, short max, CEntity** out, bool vehicles, bool peds, bool objects) {
    for (CPtrNode* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (ScanCode_57c(e) == gScanCode)
            continue;
        ScanCode_57c(e) = gScanCode;
        bool mission;
        if (vehicles)
            mission = ((CVehicle*)e)->m_nCreatedBy == 2;
        else if (peds)
            mission = ((CPed*)e)->m_createdBy == 2;
        else
            mission = ((CObject*)e)->m_objectType == 2 || ((CObject*)e)->m_objectType == 6;
        if (!mission)
            continue;
        float r = ColRadius_57e(e);
        if (r + Pos_57e(e)->x >= mn->x && Pos_57e(e)->x - r <= mx->x && Pos_57e(e)->y + r >= mn->y && Pos_57e(e)->y - r <= mx->y && Pos_57e(e)->z + r >= mn->z && Pos_57e(e)->z - r <= mx->z && *count < max) {
            if (out)
                out[*count] = e;
            ++*count;
        }
    }
}

// nearest entity of the list (new scan code) with the model (any when < 0) to pos: 2d distance when
// flat, else 3d; *dist / *out updated when nearer
// 0x57e6f0
void Func_57e6f0(int model, CPtrNode** list, CVector* pos, float unused, bool flat, CEntity** out, float* dist) {
    for (CPtrNode* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (ScanCode_57c(e) == gScanCode)
            continue;
        ScanCode_57c(e) = gScanCode;
        if (e->m_modelIndex != model && model >= 0)
            continue;
        CVector* p = Pos_57e(e);
        CVector d;
        d.x = pos->x - p->x;
        d.y = pos->y - p->y;
        d.z = pos->z - p->z;
        float m;
        if (flat)
            m = sqrtf(d.x * d.x + d.y * d.y);
        else
            m = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
        if (m < *dist) {
            *dist = m;
            *out = e;
        }
    }
}

// peds near (x, y, z) (within 5 in z, radius in x / y, half that for the creator) set on fire by
// the creator (not ped-flag 0x400000 ones unless the creator is a player)
// 0x57e8f0
void Func_57e8f0(float x, float y, float z, float radius, CEntity* creator) {
    ObjectPool<CPed>* pool = gPedPool;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i].free)
            continue;
        CPed* p = ((CPed*)(&pool->objects[i]));
        if (!p || p->m_pedState == 0x37 || (p->m_nPedFlags & 0x100) || p->m_pFire || (p->m_physicalFlags & 0x80000))
            continue;
        if (fabsf(Pos_57e(p)->z - z) >= 5.0)
            continue;
        float s = 1.0f;
        if (p == creator)
            s = 0.5f;
        if (fabsf(Pos_57e(p)->x - x) < s * radius && fabsf(Pos_57e(p)->y - y) < s * radius && (!(p->m_physicalFlags & 0x400000) || !creator || ((creator->m_typeStatus & 7) == 3 && ((CPed*)creator)->IsPlayer())))
            gFireManager.StartFire((CPhysical*)p, creator, 0.8f, 1, 7000, 2);
    }
}

// non-mission peds near (x, y, z) get a damage event (weapon 0x11) from by
// 0x57eaf0
void Func_57eaf0(float x, float y, float z, float radius, CEntity* by) {
    ObjectPool<CPed>* pool = gPedPool;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i].free)
            continue;
        CPed* p = ((CPed*)(&pool->objects[i]));
        if (!p || p->m_pedState == 0x37 || (p->m_nPedFlags & 0x100) || p->m_pFire || (p->m_physicalFlags & 0x80000) || p->m_createdBy == 2)
            continue;
        if (fabsf(Pos_57e(p)->z - z) >= 5.0)
            continue;
        if (fabsf(Pos_57e(p)->x - x) < radius && fabsf(Pos_57e(p)->y - y) < radius) {
            float d[2];
            d[0] = Pos_57e(p)->x - x;
            d[1] = Pos_57e(p)->y - y;
            GenerateDamageEvent(p, by, 0x11, 1, 3, p->GetDirectionQuadrant(d));
        }
    }
}

// vehicles near (x, y, z) set on fire by the creator (not type 5 status, not +0x490 ones)
// 0x57ecd0
void Func_57ecd0(float x, float y, float z, float radius, CEntity* creator) {
    ObjectPool<CVehiclePoolSlot>* pool = gVehiclePool;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i].free)
            continue;
        CVehicle* v = &pool->objects[i];
        if (!v || (v->m_typeStatus & 0xf8) == 0x28 || v->m_pFire || (v->m_physicalFlags & 0x80000))
            continue;
        // |d| as a branch (the original has no fabs), NaN fails every test
        if (!((Pos_57e(v)->z - z < 0.0 ? -(Pos_57e(v)->z - z) : Pos_57e(v)->z - z) < 5.0))
            continue;
        if (!((Pos_57e(v)->x - x < 0.0 ? -(Pos_57e(v)->x - x) : Pos_57e(v)->x - x) < radius))
            continue;
        if ((Pos_57e(v)->y - y < 0.0 ? -(Pos_57e(v)->y - y) : Pos_57e(v)->y - y) < radius)
            gFireManager.StartFire((CPhysical*)v, creator, 0.8f, 1, 7000, 100);
    }
}

// glass objects within radius of pos: out = the last one's matrix up vector, alpha raised by the
// step when fade; 2 when one reached 0xff, 1 when there was glass, else 0
// 0x57ee60
int Func_57ee60(CVector* pos, CVector* out, float radius, bool fade) {
    CEntity* objs[16];
    short count;
    bool glass = false;
    bool full = false;
    FindObjectsByPositionInRange(pos, radius, false, &count, 15, objs, true, false, false, false, false);
    if (count > 0) {
        unsigned short alpha = (unsigned short)count; // sic: written unchanged when not fading
        unsigned short n = (unsigned short)count;
        for (CEntity** o = objs; n; o++, n--) {
            CEntity* e = *o;
            if (!IsTag(e))
                continue;
            glass = true;
            if (!e->m_matrix) {
                e->AllocateMatrix();
                e->m_placement.UpdateMatrix(e->m_matrix);
            }
            *out = e->m_matrix->up;
            unsigned short a = (unsigned char)GetTagAlpha(e);
            if (fade) {
                int s = (short)a + gAlphaStep;
                alpha = 0xff;
                if (s <= 0xff)
                    alpha = (unsigned short)s;
            }
            if (a < 0xff && alpha == 0xff)
                full = true;
            SetTagAlpha(e, (unsigned char)alpha);
        }
        if (full)
            return 2;
        if (glass)
            return 1;
    }
    return 0;
}

// buildings and dummies of every sector counted per model index (debug; the counts are dropped)
// 0x57f780
void Func_57f780() {
    unsigned short code = gScanCode;
    int counts[20000];
    for (int i = 0; i < 20000; i++)
        counts[i] = 0;
    if (code < 0xffff) {
        code++;
    } else {
        ClearScanCodes();
        code = 1;
    }
    gScanCode = code;
    for (int y = 0; y < 120; y++) {
        for (int x = 0; x < 120; x++) {
            int cx = x <= 0 ? 0 : x;
            if (cx >= 119)
                cx = 119;
            int cy = y <= 0 ? 0 : y;
            if (cy >= 119)
                cy = 119;
            CPtrNode** s = SectorHeads(cx + cy * 120);
            for (CPtrNode* n = s[0]; n; n = n->next) {
                CEntity* e = (CEntity*)n->item;
                if (ScanCode_57c(e) != code) {
                    ScanCode_57c(e) = code;
                    counts[e->m_modelIndex]++;
                    code = gScanCode;
                }
            }
            for (CPtrNode* n = s[1]; n; n = n->next) {
                CEntity* e = (CEntity*)n->item;
                if (ScanCode_57c(e) != code) {
                    ScanCode_57c(e) = code;
                    counts[e->m_modelIndex]++;
                    code = gScanCode;
                }
            }
        }
    }
}

// deletable vehicles (not the player's, not +0x428 bit 3) inside the 3d box removed, with their occupants
// 0x57f890
void RemoveVehiclesInBox(float x1, float y1, float z1, float x2, float y2, float z2) {
    ObjectPool<CVehiclePoolSlot>* vehs = gVehiclePool;
    int count = vehs->size;
    for (int i = 0; i < count; i++) {
        if (vehs->flags[i].free)
            continue;
        CVehicle* v = &vehs->objects[i];
        if (!v)
            continue;
        if (v == ((CPed*)FindPlayerPed(-1))->m_pContactEntity && v->m_nVehicleType == 5)
            continue;
        CVector pos = *EntPos_583((CPhysical*)v);
        if (!(pos.x >= x1 && pos.x <= x2 && pos.y >= y1 && pos.y <= y2 && pos.z >= z1 && pos.z <= z2))
            continue;
        if ((v->m_vehicleFlagBytes[0] & 8) || !v->CanBeDeleted())
            continue;
        CPed** driver = &v->m_driver;
        if (*driver) {
            RemovePedFromWorld(*driver);
            if (*driver)
                ((CEntity*)*driver)->CleanUpOldReference((CEntity**)driver);
            *driver = 0;
        }
        if (v->m_nMaxPassengers) {
            CPed** occ = v->m_passengers;
            for (int k = 0; k < v->m_nMaxPassengers; k++, occ++) {
                CPed* o = *occ;
                if (o) {
                    v->RemovePassenger(o);
                    RemovePedFromWorld(o);
                }
            }
        }
        if (IsKeptCar(v))
            Func_44d740(v);
        RemoveKeptCar((CEntity*)v);
        WorldRemove((CEntity*)v);
        delete (CEntity*)v;
    }
}

// random peds (not players, removable) inside the 3d box removed
// 0x57fa60
void Func_57fa60(float x1, float y1, float z1, float x2, float y2, float z2) {
    ObjectPool<CPed>* peds = gPedPool;
    int n = peds->size;
    for (int i = 0; i < n; i++) {
        if (peds->flags[i].free)
            continue;
        CPed* ped = ((CPed*)(&peds->objects[i]));
        if (!ped || ped->IsPlayer() || !ped->CanBeRemoved())
            continue;
        CVector* p = EntPos_583((CPhysical*)ped);
        CVector v = *p;
        if (v.x >= x1 && v.x <= x2 && v.y >= y1 && v.y <= y2 && v.z >= z1 && v.z <= z2)
            RemovePedFromWorld(ped);
    }
}

// 0x57cc50 (vehicles) and 0x57cf00 (peds) over the repeat sectors of the box grown by 10
// 0x57fcb0
void Func_57fcb0(float x1, float y1, float x2, float y2) {
    float m = 10.0;
    float bx1 = x1 - m;
    float bx2 = x2 + m;
    float by1 = y1 - m;
    float by2 = m + y2;
    int sx1 = (int)floor((float)(bx1 / 50.0 + 60.0));
    int sy1 = (int)floor((float)(by1 / 50.0 + 60.0));
    int sx2 = (int)floor((float)(bx2 / 50.0 + 60.0));
    int sy2 = (int)floor((float)(by2 / 50.0 + 60.0));
    if (gScanCode < 0xffff) {
        ++gScanCode;
    } else {
        ClearScanCodes();
        gScanCode = 1;
    }
    for (int y = sy1; y <= sy2; y++) {
        for (int x = sx1; x <= sx2; x++) {
            CPtrNode** r = RepeatHeads((x & 15) + (y & 15) * 16);
            Func_57cc50(&r[0], x1, y1, x2, y2, bx1, by1, bx2, by2);
            Func_57cf00(&r[1], x1, y1, x2, y2);
        }
    }
}

// nearest random (+0x4a4 1) driven (status 2 / 3) vehicle without +0x594 to (x, y), 2d, that faces t
// (its up vector towards t)
// 0x57ff10
// z is not read (the original's 2d distance)
CVehicle* Func_57ff10(float x, float y, float z, float tx, float ty, float tz) {
    ObjectPool<CVehiclePoolSlot>* pool = gVehiclePool;
    float best = 9999.9f;
    CVehicle* found = 0;
    int i = pool->size;
    if (i != 0) do {
            i--;
            if (pool->flags[i].free)
                continue;
            CVehicle* v = &gVehiclePool->objects[i];
            if (!v || v->m_nVehicleSubType || (char)v->m_nCreatedBy != 1)
                continue;
            unsigned char st = v->m_typeStatus >> 3;
            if (st != 2 && st != 3)
                continue;
            CMatrixLink* m = v->m_matrix;
            CVector* p = Pos_57e(v);
            float dv[3];
            dv[0] = x - p->x;
            dv[1] = y - p->y;
            float d = sqrt(dv[0] * dv[0] + dv[1] * dv[1]);
            if (d < best) {
                p = Pos_57e(v);
                CVector t;
                t.x = tx - p->x;
                t.y = ty - p->y;
                t.z = tz - p->z;
                float dot = m->up.y * t.y + m->up.x * t.x + m->up.z * t.z;
                if (dot > 0.0f) {
                    best = d;
                    found = v;
                }
            }
        } while (i != 0);
    return found;
}

// the same for random, alive peds of the types 7-16 or 4 whose active task is not 0x390
// 0x580060
// z is not read (the original's 2d distance)
CPed* Func_580060(float x, float y, float z, float tx, float ty, float tz) {
    float best = 9999.9f;
    CPed* found = 0;
    ObjectPool<CPed>* pool = gPedPool;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i].free)
            continue;
        CPed* p = ((CPed*)(&pool->objects[i]));
        if (!p || p->m_createdBy != 1 || !p->IsAlive())
            continue;
        int type = p->m_pedType;
        if (!((type >= 7 && type <= 16) || type == 4))
            continue;
        CTask* t = p->m_intelligence->GetTaskManager()->GetActiveTask();
        if (t && t->GetTaskType() == 0x390)
            continue;
        CMatrixLink* m = p->m_matrix;
        CVector* pos = Pos_57e(p);
        CVector to;
        CVector dv; // only x and y are used by the original 2D distance
        dv.x = x - pos->x;
        dv.y = y - pos->y;
        float d = sqrt(dv.x * dv.x + dv.y * dv.y);
        if (d < best) {
            pos = Pos_57e(p);
            to.x = tx - pos->x;
            to.y = ty - pos->y;
            to.z = tz - pos->z;
            float dot = m->up.y * to.y + m->up.x * to.x + m->up.z * to.z;
            if (dot > 0.0f) {
                best = d;
                found = p;
            }
        }
    }
    return found;
}

// vertical line from pos down (or up) to z through pos's sector: every hit into the col point array
// 0x580940
void Func_580940(CVector* pos, float z, void* point, bool buildings, bool vehicles, bool peds, bool objects,
                 bool dummies, bool flags, int* stored) {
    if (gScanCode < 0xffff) {
        ++gScanCode;
    } else {
        ClearScanCodes();
        gScanCode = 1;
    }
    int x = (int)floor((float)(pos->x / 50.0 + 60.0));
    int y = (int)floor((float)(pos->y / 50.0 + 60.0));
    int rx = x & 15;
    int ry = y & 15;
    gNumColPoints_c100c4 = 0;
    CVector end;
    end.x = pos->x;
    end.y = pos->y;
    end.z = z;
    int cx = x <= 0 ? 0 : x;
    if (cx >= 119)
        cx = 119;
    int cy = y <= 0 ? 0 : y;
    if (cy >= 119)
        cy = 119;
    CColLine line(*pos, end);
    ProcessSectorLine_57d6b0(SectorHeads(cx + cy * 120), RepeatHeads(rx + ry * 16), &line, point, buildings,
                             vehicles, peds, objects, dummies, flags, stored);
}

static inline void NewScanCode_582() {
    if (gScanCode < 0xffff) {
        ++gScanCode;
    } else {
        ClearScanCodes();
        gScanCode = 1;
    }
}
static inline int Sector_582(double f) { return (int)floor((float)(f / 50.0 + 60.0)); }
static inline int Clamp_582(int i) {
    int c = i > 0 ? i : 0;
    if (c >= 119)
        c = 119;
    return c;
}

// entities of the chosen kinds whose bounding sphere's cube overlaps the box mn..mx (0x57e370 per sector)
// 0x582110
void FindObjectsIntersectingCube(CVector* mn, CVector* mx, short* count, short max, CEntity** out, bool buildings, bool vehicles,
                 bool peds, bool objects, bool dummies) {
    int x1 = Sector_582(mn->x), y1 = Sector_582(mn->y);
    int x2 = Sector_582(mx->x), y2 = Sector_582(mx->y);
    NewScanCode_582();
    *count = 0;
    for (int y = y1; y <= y2; y++) {
        for (int x = x1; x <= x2; x++) {
            CPtrNode** r = RepeatHeads((x & 15) + (y & 15) * 16);
            CPtrNode** s = SectorHeads(Clamp_582(x) + Clamp_582(y) * 120);
            if (buildings)
                Func_57e370(&s[0], mn, mx, count, max, out);
            if (vehicles)
                Func_57e370(&r[0], mn, mx, count, max, out);
            if (peds)
                Func_57e370(&r[1], mn, mx, count, max, out);
            if (objects)
                Func_57e370(&r[2], mn, mx, count, max, out);
            if (dummies)
                Func_57e370(&s[1], mn, mx, count, max, out);
        }
    }
}

// the same for a box in matrix space (0x57e4a0 per sector); x1..y2 the world area to walk
// 0x582350
void Func_582350(float* box, CMatrix* m, CVector* origin, float x1, float y1, float x2, float y2, short* count,
                 short max, CEntity** out, bool buildings, bool vehicles, bool peds, bool objects, bool dummies) {
    int sx1 = Sector_582(x1), sy1 = Sector_582(y1);
    int sx2 = Sector_582(x2), sy2 = Sector_582(y2);
    NewScanCode_582();
    *count = 0;
    for (int y = sy1; y <= sy2; y++) {
        for (int x = sx1; x <= sx2; x++) {
            CPtrNode** r = RepeatHeads((x & 15) + (y & 15) * 16);
            CPtrNode** s = SectorHeads(Clamp_582(x) + Clamp_582(y) * 120);
            if (buildings)
                Func_57e4a0(&s[0], box, m, origin, count, max, out);
            if (vehicles)
                Func_57e4a0(&r[0], box, m, origin, count, max, out);
            if (peds)
                Func_57e4a0(&r[1], box, m, origin, count, max, out);
            if (objects)
                Func_57e4a0(&r[2], box, m, origin, count, max, out);
            if (dummies)
                Func_57e4a0(&s[1], box, m, origin, count, max, out);
        }
    }
}

// mission vehicles / peds / objects overlapping the box (0x57e590 per repeat sector)
// 0x5825a0
void Func_5825a0(CVector* mn, CVector* mx, short* count, short max, CEntity** out, bool vehicles, bool peds, bool objects) {
    int x1 = Sector_582(mn->x), y1 = Sector_582(mn->y);
    int x2 = Sector_582(mx->x), y2 = Sector_582(mx->y);
    NewScanCode_582();
    *count = 0;
    for (int y = y1; y <= y2; y++) {
        for (int x = x1; x <= x2; x++) {
            CPtrNode** r = RepeatHeads((x & 15) + (y & 15) * 16);
            if (vehicles)
                Func_57e590(&r[0], mn, mx, count, max, out, true, false, false);
            if (peds)
                Func_57e590(&r[1], mn, mx, count, max, out, false, true, false);
            if (objects)
                Func_57e590(&r[2], mn, mx, count, max, out, false, false, true);
        }
    }
}

// nearest entity of the model (any when < 0) of the chosen kinds within radius of pos (2d when flat)
// 0x582770
CEntity* Func_582770(int model, CVector* pos, float radius, bool flat, bool buildings, bool vehicles, bool peds,
                     bool objects, bool dummies) {
    int x1 = Sector_582(pos->x - radius), y1 = Sector_582(pos->y - radius);
    int x2 = Sector_582(radius + pos->x), y2 = Sector_582(pos->y + radius);
    NewScanCode_582();
    CEntity* found = 0;
    float dist = radius;
    for (int y = y1; y <= y2; y++) {
        for (int x = x1; x <= x2; x++) {
            int sx = x > 0 ? x : 0;
            if (sx >= 119) sx = 119;
            int sy = y > 0 ? y : 0;
            if (sy >= 119) sy = 119;
            CPtrNode** s = SectorHeads(sy + sx * 120);
            CPtrNode** r = RepeatHeads((x & 15) + (y & 15) * 16);
            if (buildings)
                Func_57e6f0(model, &s[0], pos, dist, flat, &found, &dist);
            if (vehicles)
                Func_57e6f0(model, &r[0], pos, dist, flat, &found, &dist);
            if (peds)
                Func_57e6f0(model, &r[1], pos, dist, flat, &found, &dist);
            if (objects)
                Func_57e6f0(model, &r[2], pos, dist, flat, &found, &dist);
            if (dummies)
                Func_57e6f0(model, &s[1], pos, dist, flat, &found, &dist);
        }
    }
    return found;
}

// an explosion's push on the vehicles, peds and objects of the repeat sectors within radius of pos
// 0x5847d0
void TriggerExplosion(CVector* pos, float radius, float force, CEntity* ignore, CEntity* creator, bool a5, float a6) {
    int x1 = Sector_582(pos->x - radius);
    int x2 = Sector_582(pos->x + radius);
    int y2 = Sector_582(pos->y + radius);
    for (int y = Sector_582(pos->y - radius); y <= y2; y++) {
        for (int x = x1; x <= x2; x++) {
            CPtrNode** r = RepeatHeads((x & 15) + (y & 15) * 16);
            TriggerExplosionSectorList(&r[0], pos, radius, force, ignore, creator, a5, a6);
            TriggerExplosionSectorList(&r[1], pos, radius, force, ignore, creator, a5, a6);
            TriggerExplosionSectorList(&r[2], pos, radius, force, ignore, creator, a5, a6);
        }
    }
}

// a fire at (x, y, z) when a building or object is within radius and no fire is within 2 already
// 0x584990
void Func_584990(float x, float y, float z, float radius) {
    CVector p;
    p.x = x;
    p.y = y;
    p.z = z;
    if (TestSphereAgainstWorld(p, radius, 0, true, false, false, true, false, false) && !gFireManager.GetNumFiresInRange(&p, 2.0f))
        gFireManager.StartFireAt(p, 0.8f, 1, 0, 7000, 100, 1);
}


static inline CMatrixLink* EnsureMatrix_582(CEntity* e) {
    if (!e->m_matrix) {
        e->AllocateMatrix();
        e->m_placement.UpdateMatrix(e->m_matrix);
    }
    return e->m_matrix;
}
static inline CColModel* ColOf_582(CEntity* e) { return gModelInfos[e->m_modelIndex]->m_pColModel; } // the model's col model
// an object of some models put on the ground below it (bottom of its col box, or its lowest col
// sphere / box centre for the second set of models); model 0x93fe90 put at a height from its size
// sic: the matrix read before it is allocated (null when it had to be allocated)
static inline CMatrixLink* StaleMatrix_582(CEntity* e) {
    CMatrixLink* m = e->m_matrix;
    CMatrixLink* r = m;
    if (!m) {
        e->AllocateMatrix();
        e->m_placement.UpdateMatrix(e->m_matrix);
        r = e->m_matrix;
    }
    return m;
}
// 0x582bd0
void Func_582bd0(CEntity* e) {
    CColPoint colPoint;
    float hh;
    CVector p;
    int m = e->m_modelIndex;
    if (m == MI_PARKINGMETER || m == g_93fde8 || m == g_93fdec || m == gModelId_93fdf0 || m == g_93fdf4 || m == g_93fdf8 || m == g_93fdfc || m == g_93fe00 || m == g_93fe04 || m == g_93fe08 || m == g_93fe0c || m == gModelId_93fe10 || m == g_93fe14 || m == g_93fe18 || m == MI_FIRE_HYDRANT || m == MI_BOLLARDLIGHT || m == gModelId_93fe94 || m == MI_PARKINGMETER2 || m == MI_TELPOLE02 || m == gModelId_93feb0 || m == gModelId_93fea0)
        goto ground;
    {
        CAtomicModelInfo* mi = (CAtomicModelInfo*)gModelInfos[m];
        if (mi->Func_4224b0())
            goto ground;
        if (m != MI_SINGLESTREETLIGHTS1 && m != MI_SINGLESTREETLIGHTS2 && m != MI_SINGLESTREETLIGHTS3 && m != MI_TRAFFICLIGHTS_MIAMI && m != MI_TRAFFICLIGHTS_VEGAS && m != MI_TRAFFICLIGHTS_TWOVERTICAL && m != MI_TRAFFICLIGHTS_3 && m != MI_TRAFFICLIGHTS_4 && m != MI_TRAFFICLIGHTS_5 && m != MI_MLAMPPOST && m != MI_STREETLAMP1 && m != MI_STREETLAMP2)
            goto done;
        hh = ColOf_582(e)->m_vecMax.z - ColOf_582(e)->m_vecMin.z;
        if (2.0 > hh)
            hh = 2.0f;
        CVector c = *Pos_57e(e);
        CColData* cd = mi->m_pColModel->m_pColData;
        if (!cd)
            goto done;
        if ((short)cd->m_nNumBoxes == 1) {
            c.x = (cd->m_pBoxes->m_max.x + cd->m_pBoxes->m_min.x) * 0.5;
            c.y = (cd->m_pBoxes->m_max.y + cd->m_pBoxes->m_min.y) * 0.5;
            c.z = cd->m_pBoxes->m_min.z;
            c = *MultiplyMatrixWithVector(&p, e->GetMatrix(), &c);
        } else if ((short)cd->m_nNumSpheres > 0) {
            c.z = 1000.0f;
            for (int i = 0; i < (short)cd->m_nNumSpheres; i++) {
                CColSphere* s = &cd->m_pSpheres[i]; // col spheres
                if (s->m_center.z < c.z) {
                    c = s->m_center;
                }
            }
            if (c.z < 1000.0) {
                c = *MultiplyMatrixWithVector(&p, e->GetMatrix(), &c);
            }
        }
        p.x = c.x;
        p.y = c.y;
        p.z = e->GetMatrix()->pos.z + hh;
        hh = !ProcessVerticalLine(&p, -1000.0f, &colPoint, (CEntity**)&hh, true, false, false, false, false, false, 0) ? 0.0f : colPoint.point.z;
        hh = hh - ColOf_582(e)->m_vecMin.z;
        e->GetMatrix()->pos.z = hh;
        e->UpdateRW();
        e->UpdateRwFrame();
        goto done;
    }
ground:
    {
        hh = ColOf_582(e)->m_vecMax.z - ColOf_582(e)->m_vecMin.z;
        if (2.0 > hh)
            hh = 2.0f;
        EnsureMatrix_582(e);
        CMatrixLink* m1 = EnsureMatrix_582(e);
        CMatrixLink* m2 = EnsureMatrix_582(e);
        p.x = e->m_matrix->pos.x;
        p.y = m2->pos.y;
        p.z = m1->pos.z + hh;
        hh = !ProcessVerticalLine(&p, -1000.0f, &colPoint, (CEntity**)&hh, true, false, false, false, false, false, 0) ? 0.0f : colPoint.point.z;
        CColModel* col = ColOf_582(e);
        EnsureMatrix_582(e);
        hh = hh - col->m_vecMin.z;
        e->m_matrix->pos.z = hh;
        RwObject* rw = e->m_rwObject;
        if (rw) {
            RwMatrix* rm = &rw->parent->modelling;
            if (e->m_matrix)
                e->m_matrix->UpdateRwMatrix(rm);
            else
                e->m_placement.UpdateRwMatrix(rm);
        }
        e->UpdateRwFrame();
    }
done:
    if (e->m_modelIndex == g_93fe90) {
        EnsureMatrix_582(e);
        CMatrixLink* m1 = EnsureMatrix_582(e);
        CMatrixLink* m2 = EnsureMatrix_582(e);
        p.x = e->m_matrix->pos.x;
        p.y = m2->pos.y;
        p.z = m1->pos.z + 2.0;
        ProcessVerticalLine(&p, -1000.0f, &colPoint, (CEntity**)&hh, true, false, false, false, false, false, 0);
        CColModel* col = ColOf_582(e);
        EnsureMatrix_582(e);
        hh = col->m_vecMax.z - col->m_vecMin.z;
        e->m_matrix->pos.z = (6.0 - 0.5 * hh) + hh * 0.2f; // sic: the hit is not used
    }
}
