// Script search lights: point / ped / entity tests, the per-frame update (0x4994b0), 0x499910 (0x4993c0-0x499ad0).
// Boundary: the name is inferred from the functions (no string proves it). The dispatcher 0x499ad0 is in
// src/Scripts/RunningScriptCommands1600.cpp.
// Its own object: every call from here on into 0x4986a0-0x4993c0 stays a call in the original (0x499420 and

// 0x4993c0 call 0x498c60, 248 bytes, which ours inlined into 0x499420 in one unit; 0x499ad0 calls the 40-63-byte
// 0x498640 / 0x498940 / 0x498980 and the 42-byte ctor 0x4986a0). Start: after the template members 0x499120-
// 0x4993b0; end: somewhere up to 0x49ccaf 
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
#include "Heli.h"
#include "ScriptSearchLightTests.h"
#include "ScriptSearchLights.h"
typedef CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset> CSeekRadiusAngle_4986; // vtable 0x8a3c4c

// const-reference view of IsPointWithinSearchLight (0x498c60): lets the caller pass a CVector temporary
static inline bool IsPointWithinSearchLightRef_4993c0(const CVector& p, int idx) { return IsPointWithinSearchLight((CVector*)&p, idx); }
// 0x4993c0
bool IsPedWithinSearchLight(unsigned int param_1, CPed* param_2) {
    int index = GetActualScriptThingIndex(param_1, 2);
    if (index >= 0) {
        const CVector& pos = param_2->m_matrix ? param_2->m_matrix->pos : *param_2->m_placement.GetPos();
        // a CVector temporary as the argument (not a named local) gives the original's store order of the copy
        if (IsPointWithinSearchLightRef_4993c0(CVector(pos), index))
            return true;
    }
    return false;
}

// 0x499420
// point = the 3 dwords at the object's +0x4, or at +0x30 of the object at +0x14 when that is set;
// the first type 2 script thing whose box holds it gives *out = index | its word at +0x4 << 16
char IsEntityWithinAnySearchLight(CPlaceable* a0, int* out) {
    *out = 0xffffffff;
    CVector* src = a0->m_matrix ? &a0->m_matrix->pos : a0->m_placement.GetPos();
    CVector p = *src;
    for (int i = 0; i < 8; i++) {
        if (ScriptSearchLightArray[i].m_bUsed && IsPointWithinSearchLight(&p, i)) {
            unsigned v = (unsigned)ScriptSearchLightArray[i].m_nId << 16;
            *out = v | i;
            return 1;
        }
    }
    return 0;
}

static CVector* EntityPos_499(CEntity* e) {
    return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
}
// turns an entity to face dir (heading about z, pitch about x) at position p
static __forceinline void Face_499(CEntity* e, float pitch, float heading, CVector p) { // the original inlines it at both call sites
    e->m_matrix->SetRotateX(pitch);
    e->m_matrix->RotateZ(heading);
    CVector* q = &e->m_matrix->pos;
    q->x += p.x;
    q->y += p.y;
    q->z += p.z;
    if (e->m_rwObject) {
        RwMatrix* rw = &e->m_rwObject->parent->modelling;
        if (e->m_matrix)
            e->m_matrix->UpdateRwMatrix(rw);
        else
            e->m_placement.UpdateRwMatrix(rw);
    }
    e->UpdateRwFrame();
}
// d = target - pos; true while the target is further than the speed (the per-state distance test)
static __forceinline bool SearchLightFar(const CVector* tgt, const CVector* pos, float speed, CVector& d) {
    d.x = tgt->x - pos->x;
    d.y = tgt->y - pos->y;
    d.z = tgt->z - pos->z;
    return speed < sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
}
// 8 search lights (0x7c): in use, state (0x80 flag | 1 to A, 2 to B, 3 to an entity, 4 to A
// once), the target point moves along the path, then the bulb and the housing are turned to face it
// 0x4994b0
void ProcessAllSearchLights() {
    for (int i = 0; i < 8; i++) {
        tScriptSearchlight& E = ScriptSearchLightArray[i];
        if (!E.m_bUsed || !((signed char)E.m_nCurrentState < 0))
            continue;
        CVector* pos = &E.m_Target;
        CVector* A = &E.m_PathCoord1;
        CVector* B = &E.m_PathCoord2;
        float& speed = E.m_fPathSpeed;
        CVector t;
        int st = E.m_nCurrentState & 0x7f;
        if (st >= 1 && st <= 4) {
            // the original repeats the distance test in each state's case (4 sqrt sites), then joins
#ifdef GTA_PORT
            // Port: the path speed was a distance per frame (docs/fps S1); scaled by the frame, the
            // arrival test uses the same step so the end point stays exact.
            CVector* tgt;
            CVector d;
            bool moving;
            float step = speed * PortK();
            switch (st) {
            case 1:
                tgt = A;
                moving = SearchLightFar(tgt, pos, step, d);
                break;
            case 2:
                tgt = B;
                moving = SearchLightFar(tgt, pos, step, d);
                break;
            case 3:
                tgt = EntityPos_499(E.m_FollowingEntity);
                moving = SearchLightFar(tgt, pos, step, d);
                break;
            default:
                tgt = A;
                moving = SearchLightFar(tgt, pos, step, d);
                break;
            }
            if (moving) {
                d.Normalise();
                pos->x += step * d.x;
                pos->y += step * d.y;
                pos->z += step * d.z;
            } else {
#else
            CVector* tgt;
            CVector d;
            bool moving;
            switch (st) {
            case 1:
                tgt = A;
                moving = SearchLightFar(tgt, pos, speed, d);
                break;
            case 2:
                tgt = B;
                moving = SearchLightFar(tgt, pos, speed, d);
                break;
            case 3:
                tgt = EntityPos_499(E.m_FollowingEntity);
                moving = SearchLightFar(tgt, pos, speed, d);
                break;
            default:
                tgt = A;
                moving = SearchLightFar(tgt, pos, speed, d);
                break;
            }
            if (moving) {
                d.Normalise();
                pos->x += speed * d.x;
                pos->y += speed * d.y;
                pos->z += speed * d.z;
            } else {
#endif
                *pos = *tgt;
                if (st == 1)
                    E.m_nCurrentState = 0x82;
                else if (st == 2)
                    E.m_nCurrentState = 0x81;
                else if (st == 4) {
                    E.m_nCurrentState = 0x80;
                    A->x = A->y = A->z = 0.0f;
                    speed = 0.0f;
                }
            }
        }
        CEntity* ea = E.m_Bulb;
        if (!ea)
            continue;
        CVector* p = EntityPos_499(ea);
        t.x = pos->x - p->x;
        t.y = pos->y - p->y;
        t.z = pos->z - p->z;
        t.Normalise();
        float heading = atan2(-t.x, t.y);
        float pitch = atan2(t.z, sqrt(t.x * t.x + t.y * t.y));
        CVector at = ea->m_matrix->pos;
        Face_499(ea, pitch, heading, at);
        Face_499(E.m_Housing, pitch, heading, at); // the original reuses the first entity's position
    }
}

// 0x499910
void Func_499910() {
    CVector* pfVar1;
    CVector* pfVar2;
    uintptr_t uVar3;
    CPlaceable* pvVar5;
    CVector local_20;
    CVector local_14;
    int local_8;

    uVar3 = 0x216;
    local_8 = 8;
    int i = 0;
    do {
        if (ScriptSearchLightArray[i].m_bUsed != '\0') {
            pvVar5 = ScriptSearchLightArray[i].m_AttachedEntity;
            if ((pvVar5 == 0) && (pvVar5 = ScriptSearchLightArray[i].m_Bulb, pvVar5 == 0)) {
                SearchLightCone(uVar3, ScriptSearchLightArray[i].m_Origin, ScriptSearchLightArray[i].m_Target, ScriptSearchLightArray[i].m_fTargetRadius, 1.0f, ScriptSearchLightArray[i].m_bClipIfColliding, ScriptSearchLightArray[i].m_bEnableShadow, &ScriptSearchLightArray[i].m_TargetSpot, &ScriptSearchLightArray[i].vf64, &ScriptSearchLightArray[i].vf70, 1, ScriptSearchLightArray[i].m_fBaseRadius, 0.0f, 0.0f, 1.0f);
            } else {
                local_14 = ScriptSearchLightArray[i].m_Origin;
                if (pvVar5->m_matrix == 0) {
                    pvVar5->AllocateMatrix();
                    pvVar5->m_placement.UpdateMatrix(pvVar5->m_matrix);
                }
                CVector* pl = &local_14;
                CMatrix* mm = pvVar5->m_matrix;
                local_14 = *Multiply3x3_MV(&local_20, mm, pl);
                if (pvVar5->m_matrix != 0) {
                    pfVar2 = &pvVar5->m_matrix->pos;
                } else {
                    pfVar2 = pvVar5->m_placement.GetPos();
                }
                local_14.x = pfVar2->x + local_14.x;
                local_14.y = pfVar2->y + local_14.y;
                local_14.z = pfVar2->z + local_14.z;
                SearchLightCone(uVar3, local_14, ScriptSearchLightArray[i].m_Target, ScriptSearchLightArray[i].m_fTargetRadius, 1.0f, ScriptSearchLightArray[i].m_bClipIfColliding, ScriptSearchLightArray[i].m_bEnableShadow, &ScriptSearchLightArray[i].m_TargetSpot, &ScriptSearchLightArray[i].vf64, &ScriptSearchLightArray[i].vf70, 1, ScriptSearchLightArray[i].m_fBaseRadius, 0.0f, 0.0f, 1.0f);
            }
        }
        i++;
        uVar3 = uVar3 + 1;
        local_8 = local_8 + -1;
    } while (i < 8);
    return;
}
