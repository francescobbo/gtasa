// 0x4986a0-0x49ccaf: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Common.h"
#include "Maths.h"
#include "ScriptParam.h"
#include "RunningScript.h"
#include "Pickups.h"
#include "rw_min.h"
#include "VehicleModelInfo.h"
#include "Fx.h"
#include "Pools.h"
#include "MissionCleanup.h"
#include "PedIntelligence.h"
#include "Ped.h"
#include "Matrix.h"
#include "AEAudioPlatform.h"
#include "Entity.h"
#include "Task.h"
#include <new>
#include "PedAttractorManager.h"
#include "IkMgr.h"
#include "Sequence.h"
#include "Camera.h"
#include "PlayerInfo.h"
#include "Automobile.h"
#include "Weapon.h"
#include "PedGroup.h"
#include "PlayerPedData.h"
#include "FxManager.h"
#include <math.h>
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskComplexSeekEntity.h"
#include "BaseModelInfo.h"
#include "Timer.h"
#include "tasks/TaskComplexClasses.h"
#include "Scripted2dEffects.h"
#include "DataGlobalsC.h"
#include "DataGlobals.h"
#include "ScriptModelList.h"
#include "TheScriptsData.h"
#include "CShortArrayHolder.h"
#include "TheScripts.h"
#include "PedRelations.h"
#include "Checkpoints.h"
#include "MarkerRecords.h"
#include "ScriptSearchLights.h"


tScriptCheckpoint gScrN[0x14]; // 0xabba00
tScriptEffectSystem gScriptFx[0x20]; // 0xabbaa0
tScriptSearchlight ScriptSearchLightArray[8]; // 0xb0c6c0
short gNumberOfScriptCheckpoints; // 0xabb9f8
typedef CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset> CSeekRadiusAngle_4986; // vtable 0x8a3c4c

// CVector is an aggregate (C++03): the original's CVector(x, y, z) temporaries
static inline CVector MakeVector(float x, float y, float z) {
    CVector v = CVector(x, y, z);
    return v;
}

// 0x498940
int GetScriptFxHandle(CFxSystem* param_1) {
    char cVar1;
    unsigned int uVar2;

    uVar2 = 0;
    cVar1 = gScriptFx[0].m_bUsed;
    while ((cVar1 != '\0' && (uVar2 < 0x20))) {
        uVar2 = uVar2 + 1;
        cVar1 = gScriptFx[uVar2].m_bUsed;
    }
    gScriptFx[uVar2].m_bUsed = 1;
    gScriptFx[uVar2].m_pFxSystem = (void*)(intptr_t)param_1;
    return GetScriptThingHandle_488ad0(uVar2, (unsigned char)1);
}



// 0x498980
void CTheScripts::RemoveScriptEffectSystem(int handle) {
    int i = GetActualScriptThingIndex(handle, 1);
    if (i != -1) {
        gScriptFx[i].m_bUsed = 0;
        gScriptFx[i].m_pFxSystem = 0;
    }
}

static void DropRef_4989(CEntity** r) {
    if (*r)
        (*r)->CleanUpOldReference(r);
    *r = 0;
}

// 0x4989b0
// script thing creation (type 2 table, 0xb0c6c0): the first free 0x7c record gets flag bytes 1,0,1,0x80, the position (+0x8), a/b/c/d/e (+0x14..+0x24), zeroed
// floats +0x28..+0x40, the entity ref veh at +0x44 (registered), refs at +0x48/+0x4c/+0x50/+0x54 dropped,
// then 0x488ad0(slot, 2) is returned
int AddScriptSearchLight(CVector pos, void* veh, float a, float b, float c, float d, float e) {
    int i = 0;
    // sic: 0x4989c8 advances before testing. A full table reads and writes index 8.
    if (ScriptSearchLightArray[0].m_bUsed != 0) {
        unsigned off = 0;
        do {
            if (off > 0x3df)
                break;
            i++;
            off += 0x7c;
        } while (ScriptSearchLightArray[i].m_bUsed != 0);
    }
    tScriptSearchlight& r = ScriptSearchLightArray[i];
    r.m_bUsed = 1;
    r.m_bClipIfColliding = 0;
    r.m_bEnableShadow = 1;
    r.m_nCurrentState = 0x80;
    r.m_Origin.x = pos.x;
    r.m_Origin.y = pos.y;
    r.m_Origin.z = pos.z;
    r.m_Target.x = a;
    r.m_Target.y = b;
    r.m_Target.z = c;
    r.m_fTargetRadius = d;
    r.m_fBaseRadius = e;
    float* path = &r.m_PathCoord1.x;
    for (int k = 0; k < 7; k++)
        path[k] = 0.0f;
    DropRef_4989(&r.m_FollowingEntity);
    DropRef_4989(&r.m_AttachedEntity);
    r.m_AttachedEntity = (CEntity*)veh;
    if (veh)
        ((CEntity*)veh)->RegisterReference(&r.m_AttachedEntity);
    DropRef_4989(&r.m_Tower);
    DropRef_4989(&r.m_Housing);
    DropRef_4989(&r.m_Bulb);
    NumberOfScriptSearchLights++;
    return GetScriptThingHandle_488ad0((unsigned int)i, (unsigned char)2);
}

// 0x498b20
void RemoveScriptSearchLight(int handle) {
    int i = GetActualScriptThingIndex(handle, 2);
    if (i == -1)
        return;
    tScriptSearchlight& r = ScriptSearchLightArray[i];
    r.m_bUsed = 0;
    r.m_bClipIfColliding = 0;
    r.m_bEnableShadow = 1;
    r.m_nCurrentState = 0;
    float* f = &r.m_Origin.x;
    for (int k = 0; k < 15; k++)
        f[k] = 0.0f;
    DropRef_4989(&r.m_FollowingEntity);
    DropRef_4989(&r.m_AttachedEntity);
    DropRef_4989(&r.m_Tower);
    DropRef_4989(&r.m_Housing);
    DropRef_4989(&r.m_Bulb);
    NumberOfScriptSearchLights--;
}

// a type 3 script thing (handle) freed: 0x74f3a0 on its data, the count lowered
// 0x498c60
// point inside the oriented box of script thing idx: p - origin projected on both axes (each axis
// normalised, divided by its old length), inside when the squared sum is <= 1
bool IsPointWithinSearchLight(CVector* p, int idx) {
    bool inside = false;
    CVector a = ScriptSearchLightArray[idx].vf64;
    CVector b = ScriptSearchLightArray[idx].vf70;
    float lenA = a.NormaliseAndMag();
    float lenB = b.NormaliseAndMag();
    CVector q;
    q.x = p->x - ScriptSearchLightArray[idx].m_TargetSpot.x;
    q.y = p->y - ScriptSearchLightArray[idx].m_TargetSpot.y;
    q.z = p->z - ScriptSearchLightArray[idx].m_TargetSpot.z;
    float u = a.x * q.x + a.y * q.y + a.z * q.z;
    u /= lenA;
    float v = b.x * q.x + b.y * q.y + b.z * q.z;
    v /= lenB;
    if (u * u + v * v <= 1.0)
        inside = true;
    return inside;
}


// 0x498d60
// script thing: stores the two points and the flag, then drops the reference in slot +0x48;
// flag 0x82 when the second point is closer to (ex, ey) than the first
void MoveSearchLightBetweenTwoPoints(int handle, float p2, float p3, float p4, float p5, float p6, float p7, float p8) {
    int idx = GetActualScriptThingIndex(handle, 2);
    if (idx < 0) return;
    tScriptSearchlight& e = ScriptSearchLightArray[idx];
    CEntity** slot = &e.m_FollowingEntity;
    float ex = e.m_Target.x;
    float ey = e.m_Target.y;
    float dx1 = ex - p2, dy1 = ey - p3;
    float dx2 = ex - p5, dy2 = ey - p6;
    e.m_PathCoord1.x = p2;
    e.m_PathCoord1.y = p3;
    e.m_PathCoord1.z = p4;
    e.m_PathCoord2.x = p5;
    e.m_PathCoord2.y = p6;
    e.m_PathCoord2.z = p7;
    e.m_nCurrentState = (dx2 * dx2 + dy2 * dy2 < dx1 * dx1 + dy1 * dy1) ? (char)0x82 : (char)0x81;
    e.m_fPathSpeed = p8;
    if (*slot != 0) (*slot)->CleanUpOldReference(slot);
    *slot = 0;
}

// 0x498e40
void MoveSearchLightToEntity(int handle, CPed* a1, float a2) {
    int idx = GetActualScriptThingIndex(handle, 2);
    if (idx < 0) return;
    tScriptSearchlight& e = ScriptSearchLightArray[idx];
    CEntity** slot = &e.m_FollowingEntity;
    e.m_nCurrentState = 0x83;
    float z = 0.0f;
    e.m_PathCoord1.x = z;
    e.m_PathCoord1.y = z;
    e.m_PathCoord1.z = z;
    e.m_PathCoord2.x = z;
    e.m_PathCoord2.y = z;
    e.m_PathCoord2.z = z;
    CEntity* cur = *slot;
    e.m_fPathSpeed = a2;
    if (cur != 0) cur->CleanUpOldReference(slot);
    *slot = (CEntity*)(intptr_t)a1;
    ((CEntity*)(intptr_t)a1)->RegisterReference(slot);
}

// 0x498ea0
void MoveSearchLightToPointAndStop(int handle, float a1, float a2, float a3, float a4) {
    int idx = GetActualScriptThingIndex(handle, 2);
    if (idx < 0) return;
    tScriptSearchlight& e = ScriptSearchLightArray[idx];
    CEntity** slot = &e.m_FollowingEntity;
    e.m_PathCoord1.x = a1;
    e.m_PathCoord1.y = a2;
    e.m_PathCoord1.z = a3;
    float z = 0.0f;
    e.m_PathCoord2.x = z;
    e.m_PathCoord2.y = z;
    e.m_PathCoord2.z = z;
    CEntity* cur = *slot;
    e.m_fPathSpeed = a4;
    e.m_nCurrentState = 0x84;
    if (cur != 0) cur->CleanUpOldReference(slot);
    *slot = 0;
}

// release the old reference in the slot, store v, take a reference to v (the 0x498f00 step)
static void SetScriptRef_498f00(CEntity** slot, CEntity* v) {
    if (*slot != 0) (*slot)->CleanUpOldReference(slot);
    *slot = v;
    if (*slot != 0) (*slot)->RegisterReference(slot);
}

// 0x498f00
// sets the script thing's three floats, then its four reference slots: +0x44 is cleared, +0x4c/+0x50/+0x54 take the args
void AttachSearchlightToSearchlightObject(int handle, CCutsceneObject* a, CCutsceneObject* b, CCutsceneObject* c, float x, float y, float z) {
    int idx = GetActualScriptThingIndex(handle, 2);
    if (idx < 0) return;
    tScriptSearchlight& e = ScriptSearchLightArray[idx];
    float* o = &e.m_Origin.x;
    o[0] = x;
    o[1] = y;
    o[2] = z;
    SetScriptRef_498f00(&e.m_AttachedEntity, 0);
    SetScriptRef_498f00(&e.m_Tower, (CEntity*)(intptr_t)a);
    SetScriptRef_498f00(&e.m_Housing, (CEntity*)(intptr_t)b);
    SetScriptRef_498f00(&e.m_Bulb, (CEntity*)(intptr_t)c);
}

// Draft: CTaskComplexSeekEntity<RadiusAngleOffset> (vtable 0x8a3c4c), layout from the template.

// 0x498fb0
unsigned int Func_498fb0(float x, float y, float z, float toX, float toY, float toZ, float radius, unsigned int type) {
    unsigned int i = 0;
    while (gScrN[i].m_bUsed && i < 0x14) {
        i++;
    }
    gScrN[i].m_bUsed = 1;
    int handle = GetScriptThingHandle_488ad0((int)i, (unsigned char)3);
    CVector pos = MakeVector(x, y, z);
    CVector to = MakeVector(toX, toY, toZ);
    unsigned char a, b, g, r; // sic: left unset for a type above 8 (the original passes whatever its argument slots hold)
    switch (type) {
        case 0:
        case 1:
        case 2:
            a = 0x20;
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            a = 0x60;
            break;
        default:
            goto switchD_00499040_default;
    }
    b = 0;
    g = 0;
    r = 0xff;
switchD_00499040_default:
    CCheckpoint* pCheckpoint = CCheckpoints::PlaceMarker(handle, (short)type, &pos, &to, radius, r, g, b, a, (short)0x400, 0.075f, (short)0);
    gNumberOfScriptCheckpoints = gNumberOfScriptCheckpoints + 1;
    gScrN[i].m_Checkpoint = pCheckpoint;
    return (unsigned int)handle;
}

// 0x4990c0
void RemoveScriptCheckpoint(int handle) {
    int i = GetActualScriptThingIndex(handle, 3);
    if (i == -1)
        return;
    gScrN[i].m_bUsed = 0;
    CCheckpoint* d = gScrN[i].m_Checkpoint;
    if (d)
        Func_74f3a0(d->m_ID, d->m_Type);
    // The count is decremented as an unsigned short (mov eax,0xffff; add word,ax); a short gives dec.
    // The global is declared short in other units, so only this use is unsigned.
    --*(unsigned short*)&gNumberOfScriptCheckpoints;
    gScrN[i].m_Checkpoint = 0;
}


