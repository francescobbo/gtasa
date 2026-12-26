// Boundary: unproven: objmap low confidence; split by EntryExit pool and entry/exit helpers (CEntryExit); plus the ShutdownEntryExits/UpdateEntryExits fragment from EntryExitManager.cpp and small CPad/CWeapon fragments. Name is a theme.
#define CEVENTLEADERENTRYEXIT_CTOR_OUT_OF_LINE // 0x440b90 is the out-of-line constructor (the header inlines it elsewhere)
#include "Common.h"
#include "Maths.h"
#include "Matrix.h"
#include "DataGlobals.h"
#include "QuadTreeNode.h"
#include "EntryExit.h"
#include "Rect.h"
#include <math.h>
#include <string.h>
#include <stdlib.h>
// 0x440b90-0x4437ab: trivial functions
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "events/EventClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "Pool.h"
#include "DestroyPool.h"
#include <new>
#include "Zone.h"
#include "DataGlobalsC.h"
#include "StaticObjects.h"
#include "Weapon.h"
#include "Pad.h"
#include "PtrList.h"
#include "Vector2D.h"
#include "Camera.h"
#include "Physical.h"
#include "Ped.h"
#include "Vehicle.h"
#include <stdio.h>
#include "HashSlotAccessors.h"
#include "AEAudioGameState.h"
#include "rw_min.h"
#include "PlayerPed.h"
#include "StreamingInfo_407.h"
#include "PlayerInfo.h"
#include "TaskManager.h"
#include "Text.h"
#include "EventGroup.h"
#include "HandlingMgr.h"
#include "Garage.h"
#include "AudioZones.h"
#include "AudioEngine.h"
#include "PedIntelligence.h"
#include "Acquaintance.h"
#include "tasks/TaskComplexClasses.h"
#include "Automobile.h"
#include "Bike.h"
#include "CivilianPed.h"
#include "Fire.h"
#include "Wanted.h"
#include "Clothes.h"
#include "Timer.h"
#include "PedGroup.h"
#include "PathFind.h"
#include "PathNode.h"
#include "ZoneInfo.h"
#include "PopCycleGroups.h"
#include "RwCamera.h"
#include "Pools.h"
#include "World.h"
#include "Task.h"
#include "Pickups.h"
#include "ColPoint.h"
#include "MouseState.h"
#include "Plane.h"
#include "Boat.h"
#include "Bmx.h"
#include "QuadBike.h"
#include "MonsterTruck.h"
#include "ReplayBlocks.h"
#include "ReplayCursor.h"
#include "ReplayWriter.h"
#include "ControllerConfig.h"
#include "FireMgr.h"
#include "Train.h"
#include "Trailer.h"
#include "Heli.h"
#include "AnimBlendAssoc.h"
#include "CompressedMatrix.h"
#include "RGBA.h"
#include "TheZones.h"
#include "RealTimeShadowManager.h"
#include "MissionCleanup.h"
#include "AERadioTrackManager.h"
#include "PlayerPedData.h"
#include "PopulationCounts.h"
#include "AnimManager.h"
#include "BulletTrace.h"
#include "rw_api.h"
#include "tReplayClothesBlock.h"
#include "tReplayPedBlock.h"
#include "tReplayBulletBlock.h"
#include "MenuMgr.h"
#include "GameLogic.h"
#include "TheScripts.h"
#include "AEAudioPlatform.h"
#include "AnimBlendAggregate.h"
#include "CarCtrl.h"
#include "CarRoadLinks.h"
#include "Clock.h"
#include "CollisionTests.h"
#include "ControllerCameraDrafts.h"
#include "EntryExitManager.h"
#include "FileIO.h"
#include "FindPlayer.h"
#include "Font.h"
#include "GameFlags.h"
#include "Garages.h"
#include "HudDraw.h"
#include "HudMessages.h"
#include "MenuRows.h"
#include "PedPopulation.h"
#include "PedTypes.h"
#include "PostEffects.h"
#include "Radar.h"
#include "Replay.h"
#include "SaveGame.h"
#include "Shopping.h"
#include "Stats.h"
#include "Streaming.h"
#include "TextFunctions.h"
#include "TimeCycle.h"
#include "Timer.h"
#include "WaterLevel.h"
#include "WeaponProjectiles.h"
#include "Weather.h"
#include "AnimBlendCallbacks.h"
#include "C3dMarker.h"
#include "ColourSet.h"
#include "EntityReferences.h"
#include "GangWars.h"
#include "MarkerRecords.h"
#include "MirrorZone.h"
#include "PackedPosAngles.h"
#include "PlaneTrail.h"
#include "RenderList.h"
#include "Restart.h"
#include "Skidmarks.h"
#include "WeaponEffects.h"

struct PoolSlot_4422e0;





void operator_delete_arr(void* p);                                                               // 0x8533b5
void CrtFree(void* p);                                                                           // 0x8534bd

// Unit 0x443e60-0x44a000 (split from unit_44ac20.cpp; start: low objmap boundary, behaviour agrees): game-logic
// state (0x4441f0) and more.




// game logic per frame (CGameLogic::Update-like; name unproven): two-player distance warnings, player
// wasted (state 1) / busted (state 2) / too far apart (3) / 4, then the respawn after the fade

// whether the ped may move in dir under the two-player distance limit 0x9146a2 (from the asm): not the
// follow-player and off screen / out of sight -> false; within the limit -> true; else only when dir
// points towards the other player








// ============================================================================
// Drafted functions (25 functions)
// ============================================================================


// GetWeaponInfo (0x7771e0) is declared in Weapon.h                                        // 0x7771e0
int _ftol2_sse();                                                                                       // 0x853e30
CVehicle* CreateCar(int model, CVector pos, bool missionCleanup);                         // 0x434170




void RecordPed_460fb0(char* ped, int index);                     // 0x460fb0



void WorldRemove(void* ent);                                                        // 0x57c480
void WorldAdd(void* ent);                                                           // 0x57c410
void* Func_6009a0(int size, int poolIdx);                                           // 0x6009a0

// Forward declarations for internal drafted functions
__declspec(noinline) bool Func_462670(unsigned int param_1);
__declspec(noinline) bool Func_462780(unsigned int param_1);
int gEntryExitStackPosn;                          // 0x9e22a0
ObjectPool<CEntryExit>* gEntryExits;   // 0x9e22b0
unsigned int gNumVisibleEntryExitEntities;                 // 0x9e22b4
CEntryExit* gEntryExitStack[4]; // 0x9e2200 (0x9e21fc is the element before it)
char gBurglaryHousesEnabled;                         // 0x9e2210

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_EntryExitManager = 0.0004f; // 0x9145ec

// 0x8992d0 target: ??__EgGameAccelerationConstX10_EntryExitManager@@YAXXZ
float gGameAccelerationConstX10_EntryExitManager = gGameAccelerationConst_EntryExitManager * 10.0; // 0x9e21f8

unsigned int gGlobalDraft_9e2214; // 0x9e2214
CEntity* g_9e2218[32];            // 0x9e2218

CQuadTreeNode* gEntryExitTree;   // 0x9e22a8
CEntryExit* gEntryExitActive;    // 0x9e22ac (the entry exit being used)
char gEntryExitsDisabled;                   // 0x9e2212

// the stored weapons of the player ped (StorePedsWeapons 0x444a90, RestorePedsWeapons 0x444ac0)
// 0x899330 target: ??__EgSavedWeapons@@YAXXZ
// 0x89d260 target: ??__FgSavedWeapons@@YAXXZ
CWeapon gSavedWeapons[13]; // 0x9e2458

// time and +0x10 two buttons). Placeholder classes by layout.
struct CUnknownFloatAt12c {
    char pad_0[0x12c];
    float field_12c; // +0x12c
    void Func_443d20();
};
struct CUnknownIntAt10 {
    char pad_0[0x10];
    int field_10; // +0x10
    int Func_443d80();
};

// 0x440e00
void Func_440e00(CEntryExit* param_1) {
    CEntryExit* iVar1 = param_1;
    if (param_1->m_link != 0) {
        iVar1 = param_1->m_link;
    }
    int n = gEntryExitStackPosn;
    if (0 < n && gEntryExitStack[n - 1] == iVar1) {
        gEntryExitStackPosn = n - 1;
        return;
    }
    if (iVar1->field_32 == 0) {
        gEntryExitStackPosn = 0;
        return;
    }
    gEntryExitStack[n] = param_1;
    gEntryExitStackPosn = n + 1;
}

// entry exit area test: the rect (+8 x0, +0xc y1, +0x10 x1, +0x14 y0) rotated by +0x1c about its centre, and
// within 1 m of z (+0x18)
// 0x440e50
bool CEntryExit::IsInArea(const CVector* p) {
    if (m_rotation == 0.0f) {
        float x = p->x;
        float y = p->y;
        if (m_entranceRect.left <= x && x <= m_entranceRect.right && m_entranceRect.top <= y && y <= m_entranceRect.bottom && fabs(p->z - m_entranceZ) < 1.0f)
            return true;
        return false;
    }
    CMatrix m;
    m.m_attached = 0;
    m.m_ownsAttached = 0;
    float cx = m_entranceRect.left + (m_entranceRect.right - m_entranceRect.left) * 0.5;
    float cy = (m_entranceRect.bottom - m_entranceRect.top) * 0.5 + m_entranceRect.top;
    CVector d;
    d.x = p->x - cx;
    d.y = p->y - cy;
    d.z = p->z - 0.0;
    m.SetRotateZ(m_rotation);
    CVector t;
    CVector* r = MultiplyMatrixWithVector(&t, &m, &d);
    CVector q;
    q.x = r->x + cx;
    q.y = r->y + cy;
    q.z = r->z + 0.0;
    // two returns in the original (0x441024, 0x441049): each one destroys the matrix (~CMatrix, 0x5b1130) first
    if (m_entranceRect.left <= q.x && q.x <= m_entranceRect.right && m_entranceRect.top <= q.y && q.y <= m_entranceRect.bottom && fabs(p->z - m_entranceZ) < 1.0f)
        return true;
    return false;
}

// 0x441080
char* CEntryExit::GetEntryExitToDisplayNameOf() {
    CEntryExit* p = this;
    if (gCurrentEntryExit->field_32 == 0 || p->m_Name[0] == 0)
        return 0;
    if (p->field_32 == 0)
        return p->m_Name;
    int n = gEntryExitStackPosn;
    if (n <= 1)
        return p->m_Name;
    if (gEntryExitStack[n - 1] != gCurrentEntryExit)
        return p->m_Name;
    return gEntryExitStack[n - 2]->m_Name;
}

// 0x4410c0
void CEntryExit::RequestObjectsInFrustum() {
    float t1 = gCurrentEntryExit->m_ExitPos[1];
    float t2 = gCurrentEntryExit->m_ExitPos[2];
    float v[3];
    v[0] = gCurrentEntryExit->m_ExitPos[0];
    v[1] = t1;
    v[2] = t2;
    RequestObjectsInDirection((CVector*)v, m_ExitAngle, 0x20);
}

// 0x441110
void CEntryExit::RequestAmbientPeds() {
    char* param_1 = m_Name;
    int iVar1;
    int blk[8]; // the callee reads all eight entries

    if (gCurrArea == 0) {
        ReleaseSomePedSlots();
        return;
    }
    iVar1 = _stricmp((const char*)"bar1", (const char*)param_1);
    if (iVar1 == 0) {
        blk[0] = 0xc;
        blk[1] = 0x38;
        blk[2] = 0x5d;
        blk[3] = 0x65;
        blk[4] = 0x14;
        blk[5] = 0x16;
        blk[6] = 0x3a;
        blk[7] = 0x3c;
        SetPedSlots(blk);
    }
    iVar1 = _stricmp((const char*)"strip2", (const char*)param_1);
    if (iVar1 == 0) {
        blk[0] = 0x100;
        blk[1] = 0x101;
        blk[2] = 0xffffffff;
        blk[3] = 0xffffffff;
        blk[4] = 0xffffffff;
        blk[5] = 0xffffffff;
        blk[6] = 0xffffffff;
        blk[7] = 0xffffffff;
        SetPedSlots(blk);
    }
    iVar1 = _stricmp((const char*)"LAstrip", (const char*)param_1);
    if (iVar1 == 0) {
        blk[0] = 0x57;
        blk[1] = 0xf4;
        blk[2] = 0xf6;
        blk[3] = 0xffffffff;
        blk[4] = 0xffffffff;
        blk[5] = 0xffffffff;
        blk[6] = 0xffffffff;
        blk[7] = 0xffffffff;
        SetPedSlots(blk);
    }
    iVar1 = _stricmp((const char*)"MAFCAS", (const char*)param_1);
    if (iVar1 == 0) {
        blk[0] = 9;
        blk[1] = 0x28;
        blk[2] = 0x3b;
        blk[3] = 0x62;
        blk[4] = 0x38;
        blk[5] = 0x52;
        blk[6] = 0x5f;
        blk[7] = 0xe;
        SetPedSlots(blk);
    }
    iVar1 = _stricmp((const char*)"TRICAS", (const char*)param_1);
    if (iVar1 == 0) {
        blk[0] = 0xc;
        blk[1] = 0x14;
        blk[2] = 0x26;
        blk[3] = 0x2b;
        blk[4] = 0x5e;
        blk[5] = 0x5b;
        blk[6] = 0x3a;
        blk[7] = 0x53;
        SetPedSlots(blk);
    }
    return;
}

// 0x4412c0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CEntryExit::Func_4412c0(float* param_2) {
    char* param_1 = m_Name;
    int cVar1;
    int iVar2;

    gInPoliceStation = 0;
    if (gCurrArea == 0) {
        gNumberOfPedsInUseInterior = 0;
        CreateWaitingCoppers(*(CVector*)param_2, (float)(gCurrentEntryExit->m_ExitAngle * 3.1415927410125732 / 180.0));
        return;
    }
    iVar2 = _stricmp((const char*)"POLICE1", (const char*)param_1);
    if (iVar2 != 0) {
        iVar2 = _stricmp((const char*)"POLICE2", (const char*)param_1);
        if (iVar2 != 0) {
            iVar2 = _stricmp((const char*)"POLICE3", (const char*)param_1);
            if (iVar2 != 0) {
                iVar2 = _stricmp((const char*)"POLICE4", (const char*)param_1);
                if (iVar2 != 0) goto LAB_00441375;
            }
        }
    }
    gInPoliceStation = 1;
LAB_00441375:
    if (m_link != 0) {
        cVar1 = m_link->field_36;
    } else {
        cVar1 = field_36;
    }
    gNumberOfPedsInUseInterior = cVar1;
    PopulateInterior(cVar1, *(CVector*)param_2);
}

// 0x441440
void CEntryExit::Func_441440(CVector* pos) {
    CVector v;
    v.x = (float)((m_entranceRect.right + m_entranceRect.left) * 0.5);
    v.y = (float)((m_entranceRect.top + m_entranceRect.bottom) * 0.5);
    v.z = m_entranceZ;
    CEntryExit* e = this->m_link ? this->m_link : this;
    if (e->field_32) {
        float x = pos->x + v.x;
        pos->x = x;
        float y = pos->y + v.y;
        pos->y = y;
        float z = v.z + pos->z;
        pos->z = z;
        v.x = e->m_ExitPos[0];
        v.y = e->m_ExitPos[1];
        v.z = e->m_ExitPos[2];
        pos->x = x - v.x;
        pos->y = y - v.y;
        pos->z = z - v.z;
    }
}

// 0x441770
void Func_441770() {
    CEntity* pvVar1;
    int iVar2;
    CPlayerPed* pvVar3;
    int iVar4;
    CEntity** piVar5;

    piVar5 = &gColPluginBuf.entities[64];
    iVar2 = GetObjectsInFrustum(piVar5, 6.0f, (RwMatrix*)0);
    pvVar3 = FindPlayerPed(-1);
    iVar4 = 0;
    gNumVisibleEntryExitEntities = 0;
    if (iVar2 != 0) {
        do {
            iVar2 = iVar2 + -1;
            if (iVar4 >= 0x20)
                break;
            pvVar1 = *piVar5;
            if ((pvVar1->m_areaCode == gCurrArea) && (pvVar1 != (void*)pvVar3)) {
                g_9e2218[iVar4] = pvVar1;
                gNumVisibleEntryExitEntities = iVar4 + 1;
                pvVar1->m_areaCode = 0xd;
                iVar4 = gNumVisibleEntryExitEntities;
            }
            piVar5 = piVar5 + 1;
        } while (iVar2 != 0);
    }
    gGlobalDraft_9e2214 = gCurrArea;
    return;
}

// 0x441810
void ResetAreaCodeForVisibleObjects() {
    if (gNumVisibleEntryExitEntities != 0) {
        do {
        gNumVisibleEntryExitEntities = gNumVisibleEntryExitEntities + -1;
        g_9e2218[gNumVisibleEntryExitEntities]->m_areaCode = (unsigned char)gGlobalDraft_9e2214;
        } while (gNumVisibleEntryExitEntities != 0);
    }
    gNumVisibleEntryExitEntities--;
    return;
}

// 0x441860 target: ?IsFreeAt@?$ObjectPool@VCEntryExit@@@@QAE_NH@Z
template bool ObjectPool<CEntryExit>::IsFreeAt(int i);

// 0x441880 target: ?SetCreating@?$ObjectPool@VCEntryExit@@@@QAEX_N@Z
template void ObjectPool<CEntryExit>::SetCreating(bool v);

// 0x441890 target: ?GetIndex@?$ObjectPool@VCEntryExit@@@@QAEHPAVCEntryExit@@@Z
template int ObjectPool<CEntryExit>::GetIndex(CEntryExit*);

// 0x4418c0 target: ?GetAt@?$ObjectPool@VCEntryExit@@@@QAEPAVCEntryExit@@H@Z
template CEntryExit* ObjectPool<CEntryExit>::GetAt(int i);

// 0x4418f0 target: ?GetId@?$ObjectPool@VCEntryExit@@@@QAEHH@Z
template int ObjectPool<CEntryExit>::GetId(int i);

// 0x441910 target: ?SetFreeAt@?$ObjectPool@VCEntryExit@@@@QAEXH_N@Z
template void ObjectPool<CEntryExit>::SetFreeAt(int i, bool v);

// 0x441940 target: ?SetIdAt@?$ObjectPool@VCEntryExit@@@@QAEXHE@Z
template void ObjectPool<CEntryExit>::SetIdAt(int i, unsigned char id);

// 0x441960 target: ?Flush@?$ObjectPool@VCEntryExit@@@@QAEXXZ
template void ObjectPool<CEntryExit>::Flush();

// 0x4419a0
CEntryExit* Func_4419a0(int a0) {
    if (gEntryExits->flags[a0].free) {
        return 0;
    }
    return &gEntryExits->objects[a0];
}

// Entry/exits (0x3c, pool gEntryExits at 0x9e22b0): name +0 (8), area rect +8..+0x14, z +0x18, angle +0x1c,
// exit +0x20..+0x28, exit angle +0x2c, flags +0x30, area +0x32, extra colour bytes +0x33..+0x36,
// linked entry/exit +0x38. Fields by offset.
// entry exits (0x3c each, pool at 0x9e22b0): name (8 chars) +0, flags +0x30
// sets or clears flag bits on every entry exit with this name
// 0x4419d0
void SetEntryExitFlagByName(const char* name, int flag, char on) { // int: the callers push the full dword, ~flag reads it
    int n = gEntryExits->size;
    for (int i = 0; i < n; i++) {
        if (gEntryExits->flags[i].free)
            continue;
        CEntryExit* e = &gEntryExits->objects[i];
        if (!_strnicmp(e->m_Name, name, 8)) {
            if (on)
                e->m_Flags |= flag;
            else
                e->m_Flags &= ~flag;
        }
    }
}

// sets or clears flag bits of one entry exit (a free slot writes through NULL, sic)
// 0x441a40
void SetEntryExitFlag(int i, unsigned short flag, char on) {
    CEntryExit* e = gEntryExits->flags[i].free ? 0 : &gEntryExits->objects[i];
    if (on) {
        e->m_Flags |= flag;
        return;
    }
    e->m_Flags &= ~flag;
}

// last entry/exit named name whose flags include all of want and none of reject
// 0x441a80 target: ?FindEntryExit@@YAHPBDEE@Z
__declspec(noinline) int FindEntryExit(const char* name, unsigned char want, unsigned char reject) {
    int i = gEntryExits->size;
    while (i) {
        i--;
        CEntryExit* e = gEntryExits->flags[i].free ? 0 : &gEntryExits->objects[i];
        if (e && (e->m_Flags & want) == want && !(reject & e->m_Flags) &&
            !_strnicmp(e->m_Name, name, 8))
            return i;
    }
    return -1;
}

// links every entry/exit with flag 4 and no partner to the one with its name
// 0x441b50
void LinkEntryExits() {
    int i = gEntryExits->size;
    while (i) {
        i--;
        CEntryExit* e = gEntryExits->flags[i].free ? 0 : &gEntryExits->objects[i];
        if (!e || !(e->m_Flags & 4) || e->m_link)
            continue;
        int j = FindEntryExit(e->m_Name, 0, 4);
        if (j == -1)
            continue;
        CEntryExit* o = gEntryExits->flags[j].free ? 0 : &gEntryExits->objects[j];
        e->m_link = o;
        if (!o->m_link)
            o->m_link = e;
        o->m_TimeOn = 0;
        o->m_TimeOff = 0x18;
    }
}

// undoes the stacked entry exits' offsets on pos (newest first): +centre of the entrance rect and its z,
// - the exit position (+0x20) of the linked one (+0x38, or itself) when it is enabled (+0x32)
// 0x441c00
void TransformEntryExitPosition(CVector* pos) {
    for (int i = gEntryExitStackPosn; i;) {
        CEntryExit* e = gEntryExitStack[--i];
        CVector c; // CVector locals, as in the original frame
        c.x = (e->m_entranceRect.right + e->m_entranceRect.left) * 0.5;
        c.y = (e->m_entranceRect.bottom + e->m_entranceRect.top) * 0.5;
        c.z = e->m_entranceZ;
        CEntryExit* l = e->m_link ? e->m_link : e;
        if (l->field_32) {
            float tx = pos->x + c.x;
            pos->x = tx;
            float ty = pos->y + c.y;
            pos->y = ty;
            float tz = pos->z + c.z;
            pos->z = tz;
            CVector d;
            d.x = l->m_ExitPos[0];
            d.y = l->m_ExitPos[1];
            d.z = l->m_ExitPos[2];
            pos->x -= d.x;
            pos->y -= d.y;
            pos->z -= d.z;
        }
    }
}

// the nearest entry exit (2D, from the centre of its entrance rect) within r of pos whose area (+0x32, the
// linked one's) is not `area`; its pool index, or -1
// 0x441ff0
int FindNearestEntryExit(const float* pos, float r, int area) {
    CEntryExit* best = 0;
    CPtrList list;
    CRect rect;
    struct {
        float x, y;
    } p = {pos[0], pos[1]}; // the 2D position (an unnamed local struct)
    rect.left = p.x - r;
    rect.top = p.y - r;
    rect.right = r + p.x;
    rect.bottom = r + p.y;
    r = r + r;
    gEntryExitTree->GetAllMatching(rect, &list);
    for (CPtrNode* n = list.head; n;) {
        CEntryExit* e = (CEntryExit*)n->item;
        n = n->next;
        unsigned int a = (unsigned char)e->field_32;
        if (e->m_link)
            a = (unsigned char)e->m_link->field_32;
        if (a == (unsigned)area)
            continue;
        float cx = (e->m_entranceRect.right + e->m_entranceRect.left) * 0.5;
        float cy = (e->m_entranceRect.bottom + e->m_entranceRect.top) * 0.5;
        float dy = p.y - cy;
        float d = sqrt((p.x - cx) * (p.x - cx) + dy * dy);
        if (d < r) {
            best = e;
            r = d;
        }
    }
    if (best)
        return (int)(best - gEntryExits->objects);
    return -1;
}

// 0x4422e0 target: ?Flush@?$ObjectPool@UPoolSlot_4422e0@@@@QAEXXZ
template void ObjectPool<PoolSlot_4422e0>::Flush(); // a second Flush instance: another pool type, unknown
// pool New (see include/Pool.h)
// 0x442320 target: ?New@?$ObjectPool@VCEntryExit@@@@QAEPAVCEntryExit@@XZ
template CEntryExit* ObjectPool<CEntryExit>::New();
// deletes entry exit i (out of the quad tree, back to the pool) when in use
// 0x442380 target: ?Delete@?$ObjectPool@VCEntryExit@@@@QAEXPAVCEntryExit@@@Z
template void ObjectPool<CEntryExit>::Delete(CEntryExit*);

// entry/exit manager: a 4-level quad tree over the map and a pool of 400 entry/exits (0x3c bytes)
// 0x4423b0
void Func_4423b0() {
    CRect r = {-3000.0f, 3000.0f, 3000.0f, -3000.0f};
    gEntryExitTree = new CQuadTreeNode(r, 4);
    gEntryExitState = 0;
    gEntryExitsDisabled = 0;
    gEntryExitStackPosn = 0;
    gBurglaryHousesEnabled = 0;
    ObjectPool<CEntryExit>* p = new ObjectPool<CEntryExit>;
    if (p) {
        p->objects = new CEntryExit[400];
        p->flags = new PoolFlags[400];
        p->ownsArrays = true;
        p->size = 400;
        p->firstFree = -1;
        // unrolled 5x in the original
        for (int i = 0; i < 400; i += 5) {
            p->flags[i].free = 1;
            p->flags[i].id = 0;
            p->flags[i + 1].free = 1;
            p->flags[i + 1].id = 0;
            p->flags[i + 2].free = 1;
            p->flags[i + 2].id = 0;
            p->flags[i + 3].free = 1;
            p->flags[i + 3].id = 0;
            p->flags[i + 4].free = 1;
            p->flags[i + 4].id = 0;
        }
    }
    gEntryExits = p;
    p->creating = 1;
}

// 0x442540 target: ?ScalarDeleting@?$ObjectPool@VCEntryExit@@@@QAEPAU1@D@Z
template ObjectPool<CEntryExit>* ObjectPool<CEntryExit>::ScalarDeleting(char flags);
// 0x4425a0
void SetEntryExitFlag4000ByName(const char* name, char on) { SetEntryExitFlagByName(name, 0x4000, on); }

// adds an entry/exit (area centre, angle in degrees, size; exit point and angle); returns its index
// 0x4425c0
void SetEntryExitFlag4000(int i, char on) {
    SetEntryExitFlag(i, 0x4000, on);
}

// 0x442610
int AddEntryExit(float x, float y, float z, float angle, float w, float h, float, float ex, float ey,
                 float ez, float eangle, int area, unsigned flags, char c1, char c2, int c3, char c4,
                 const char* name) { // int area: 0x5430a0 pushes a sign-extended short; only the low byte is read
    CEntryExit* e = gEntryExits->New();
    if (!e)
        return 0;
    unsigned short f = (unsigned short)flags;
    unsigned special = flags & 0x1000;
    if (flags & 0x1000) {
        c2 = 0;
        c3 = 0x18;
    }
    if ((flags & 0x400) && rand() < 0x3fff) {
        c2 = 0;
        c3 = 0;
    }
    if (gBurglaryHousesEnabled || !special)
        f |= 0x4000;
    float hw = w * 0.5f, hh = h * 0.5f;
    e->field_32 = area;
    e->field_36 = c4;
    e->m_SkyColor = c1;
    e->m_TimeOn = c2;
    e->m_TimeOff = c3;
    e->m_Flags = f;
    e->m_entranceRect.left = x - hw;
    e->m_link = 0;
    e->m_entranceRect.top = y - hh;
    e->m_entranceRect.right = x + hw;
    e->m_entranceRect.bottom = y + hh;
    e->m_entranceZ = z + 1.0f;
    e->m_rotation = angle * PI / 180.0f;
    e->m_ExitPos[0] = ex;
    e->m_ExitPos[1] = ey;
    e->m_ExitPos[2] = ez + 1.0f;
    e->m_ExitAngle = eangle;
    if (!name)
        e->m_Name[0] = 0;
    else
        strncpy(e->m_Name, name, 8);
    float c[2][3] = {{-w * 0.5f, -h * 0.5f, 0.0f}, {hw, hh, 0.0f}};
    CMatrix m;
    m.m_attached = 0;
    m.m_ownsAttached = 0;
    m.SetRotateZ(angle); // sic: degrees here
    for (int i = 0; i < 2; i++) {
        CVector t;
        CVector* p = MultiplyMatrixWithVector(&t, &m, (CVector*)c[i]);
        c[i][0] = p->x;
        c[i][1] = p->y;
        c[i][2] = p->z;
        c[i][0] += x;
        c[i][1] += y;
    }
    CRect r;
    r.right = c[0][0];
    r.left = c[1][0];
    if (c[0][0] < c[1][0]) {
        r.right = c[1][0];
        r.left = c[0][0];
    }
    r.bottom = c[0][1];
    r.top = c[1][1];
    if (c[0][1] < c[1][1]) {
        r.bottom = c[1][1];
        r.top = c[0][1];
    }
    gEntryExitTree->AddItem(e, &r);
    if (e->m_Flags & 4) {
        int i = FindEntryExit(e->m_Name, 0, 4);
        if (i != -1) {
            CEntryExit* o = gEntryExits->flags[i].free ? 0 : &gEntryExits->objects[i];
            e->m_link = o;
            if (!o->m_link)
                o->m_link = e;
            o->m_TimeOn = 0;
            o->m_TimeOff = 0x18;
        }
    }
    return e - gEntryExits->objects;
}

template <class P> static inline bool PoolFree_4428(P* p, int i) { PoolFlags f = p->flags[i]; return f.free; }
template <class P> static inline CEntryExit* PoolSlot_4428(P* p, int i) { return PoolFree_4428(p, i) ? 0 : &p->objects[i]; }
// 0x4428b0
void RemoveEntryExit(int i) {
    if (!PoolFree_4428(gEntryExits, i)) {
        CEntryExit* e = PoolSlot_4428(gEntryExits, i);
        gEntryExitTree->DeleteItem(e);
        gEntryExits->Delete(e);
    }
}

// 0x4437b0
void ShutdownEntryExitManager() {
    int i = gEntryExits->GetSize();
    while (i--) {
        CEntryExit* e = gEntryExits->GetAt(i);
        if (e)
            gEntryExitTree->DeleteItem(e);
    }
    DestroyPool(gEntryExits);
    delete gEntryExitTree;
    gEntryExitTree = 0;
    gEntryExitStackPosn = 0;
}

// 0x443870
void ShutdownEntryExitManagerForRestart() {
    int i = gEntryExits->GetSize();
    while (i--) {
        CEntryExit* entry = gEntryExits->GetAt(i);
        if (entry) {
            entry->m_Flags |= 0x4000;
            if (entry->m_Flags & 0x8000)
                RemoveEntryExit(i);
        }
    }
    EnableBurglaryHouses(0);
    if (gEntryExitActive != 0) {
        ResetAreaCodeForVisibleObjects();
        gEntryExitState = 0;
        gEntryExitActive = 0;
    }
    gEntryExitStackPosn = 0;
    gEntryExitsDisabled = 0;
}

// entry exits: markers for the enabled ones (flag 0x4000) within 40 m in view ahead of the camera (time
// window, area), then the one the player stands in starts its transition; state 3 -> 4 when none
// 0x443960
void UpdateEntryExits() {
    char busy = 0;
    if (gCutsceneProcessing || (*(short*)&CPad::GetPad(0)->DisablePlayerControls) || CGameLogic::IsCoopGameGoingOn() || gReplayMode == 1 || gEntryExitsDisabled)
        busy = 1;
    if (!gEntryExitState) {
        CPtrList list;
        CVector* cam = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
        float cx = cam->x + gCamera.m_cameraMatrix.up.x * 30.0;
        float cy = cam->y + gCamera.m_cameraMatrix.up.y * 30.0;
        CRect r;
        r.left = cx - 30.0;
        r.top = cy - 30.0;
        r.right = cx + 30.0;
        r.bottom = cy + 30.0;
        gEntryExitTree->GetAllMatching(r, &list);
        for (CPtrNode* n = list.head; n; n = n->next) {
            CEntryExit* e = (CEntryExit*)n->item;
            if (!(e->m_Flags & 0x4000))
                continue;
            bool sameArea = (unsigned char)e->field_32 == gCurrArea;
            if (e->m_link ? !sameArea : sameArea)
                continue;
            CVector p;
            p.x = (e->m_entranceRect.right + e->m_entranceRect.left) * 0.5;
            p.y = (e->m_entranceRect.top + e->m_entranceRect.bottom) * 0.5;
            p.z = e->m_entranceZ;
            if (!gCamera.IsSphereVisibleM(&p, 1.0f, &gCamera.m_matInverse) && (!gCamera.m_bMirrorActive || !gCamera.IsSphereVisibleM(&p, 1.0f, &gCamera.m_matMirrorInverse)))
                continue;
            if (busy || !GetIsTimeInRange(e->m_TimeOn, e->m_TimeOff))
                continue;
            cam = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
            float dx = p.x - cam->x, dy = p.y - cam->y;
            float d = dx * dx + dy * dy + 0.0f * 0.0f;
            if (!(d < 1600.0))
                continue;
            p.z = (float)(p.z + 1.0);
            PlaceMarkerCone((intptr_t)e, &p, 2.0f, 0xff, 0xff, 0, 0xff, 0x400, 1.0f, 5, 0);
        }
    }
    CPed* player = (CPed*)FindPlayerPed(-1);
    if (gEntryExitActive) {
        if (gEntryExitActive->TransitionFinished(player))
            gEntryExitActive = 0;
        return;
    }
    CPtrList list;
    CVector pos;
    if (player->m_nPedFlags & 0x100) {
        CVehicle* v = player->m_pVehicle;
        pos = v->m_matrix ? v->m_matrix->pos : *v->m_placement.GetPos();
    } else
        pos = player->m_matrix ? player->m_matrix->pos : *player->m_placement.GetPos();
    CVector2D p2;
    p2.x = pos.x;
    p2.y = pos.y;
    gEntryExitTree->GetAllMatchingPos(&p2.x, &list);
    bool inside = false;
    for (CPtrNode* n = list.head; n; n = n->next) {
        CEntryExit* e = (CEntryExit*)n->item;
        if (!e->IsInArea(&pos) || !(e->m_Flags & 0x4000))
            continue;
        inside = true;
        if (!busy && e->TransitionStarted(player)) {
            gEntryExitActive = e;
            return;
        }
    }
    if (!inside)
        gEntryExitState = gEntryExitState == 3 ? 4 : 0;
}

// Unit 0x4437ab-0x443e60 (split from unit_44ac20.cpp; end: low objmap boundary).
// 0x443d40
int CPad::DPadRightJustDown() {
    if (NewState.DPadRight && !OldState.DPadRight) {
        return 1;
    }
    return 0;
}

// 0x443d20 and 0x443d80: accessors with no caller, of classes not known (folded code; not CPad, whose +0x12c is a
// 0x443d20
void CUnknownFloatAt12c::Func_443d20() { field_12c = 0.0f; }

// (DisablePlayerControls |= 0x100; the pair of EnableControlsShortCut)
// 0x443d60
void CPad::DisableControlsShortCut() { DisablePlayerControls |= 0x100; }

// DisablePlayerControls &= ~0x100
// 0x443d70
void CPad::EnableControlsShortCut() { DisablePlayerControls &= 0xfeff; }

// 0x443d80
int CUnknownIntAt10::Func_443d80() { return field_10; }

// 0x443d90
void CPhysical::SetMoveSpeed(float x, float y, float z) {
    float v[3] = {x, y, z};
    memcpy((&m_vecMoveSpeed.x), v, sizeof v);
}

// 0x443dc0
void CWeapon::Func_443dc0(CWeapon* p0) {
    type = p0->type;
    state = p0->state;
    inClip = p0->inClip;
    total = p0->total;
    field_10 = p0->field_10;
}

// 0x443df0
CWeapon::~CWeapon() {} // also the element dtor of the stored weapons (gSavedWeapons, GangWars.cpp)

// 0x443e00
void CWeapon::Func_443e00(char a0) { m_bFirstPersonWeaponModeSelected = a0; }

// 0x443e10
int CPackedFieldView::Func_443e10(int a0) { return field_0[a0]; }
