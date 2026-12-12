// Boundary: unproven: objmap high confidence for 0x624f50-0x62d160 as one object; kept as the address run 0x627780-0x62c1a0 (CPlayerPed setup, targeting and ProcessControl)
#include "rw_min.h"
#include "RwGlobals.h"
#include "Im3DVertex.h"
#include "Common.h"
#include "ColPoint.h"
#include "Maths.h"
#include "Vehicle.h"
#include "Darkel.h"
#include "AnimBlendAssoc.h"
#include "AnimManager.h"
#include "ControllerCameraDrafts.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "Fire.h"
#include <windows.h>
#include "PlayerData.h"
#include "Membership.h"
#include "TaskManager.h"
#include "Camera.h"
#include "Weapon.h"
#include "ColModel.h"
#include "PedGroup.h"
#include "PedIntelligence.h"
#include "EventGroup.h"
#include "events/EventClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "Pad.h"
#include "AEAudioPlatform.h"
#include "AudioEngine.h"
#include "Object.h"
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "PlayerPed.h"
#include <new>
#include "Timer.h"
#include "Zone.h"
#include "AEAudioGameState.h"
#include "Pools.h"
#include "PlayerInfo.h"
#include "Wanted.h"
#include "World.h"

// This unit inlines the ctor and the dtor (0x6119b0 and 0x6119d0 are their out-of-line copies, in PedGroupTaskAllocation.cpp): it saw inline definitions.
inline CEventPlayerCommandToGroupAttack::CEventPlayerCommandToGroupAttack(CPed* target) : CEventPlayerCommandToGroup(0, target) {}
inline CEventPlayerCommandToGroupAttack::~CEventPlayerCommandToGroupAttack() {}
extern unsigned char gGangColR[12]; // 0x944164
extern unsigned char gGangColG[12]; // 0x944170
extern unsigned char gGangColB[12]; // 0x94417c
extern char gCheatActive[0x5c]; // 0x9e0c58

// Unit 0x627771-0x62d160 (no RTTI): player ped move anims and player setup. objmap puts 0x624f50-0x62d160
// in one object with CPlayerPed, so this may be part of Entity/Ped/PlayerPed.cpp.
void WorldAdd(class CEntity* e);             // 0x57c410
int gPlayerIdleAnimBlock_c98f94; // 0xc98f94
int AddPedGroup();                                                                            // 0x6173e0
float GetStatModifier(int stat);                                                       // 0x570260 (from stat 9)
CAnimBlendAssociation* GetAssociation(RwObject* clump, int id);                                                                                                         // 0x4e07c0
void UpdateRunningStats_627();                                                                                                                             // 0x5732c0
extern float gTimeScale;                                                                                                                                   // 0xc0fd58
float g_945c58_627 = 1.0f; // 0x945c58 (1.0f; the pad turn anim speed is scaled by it)
void Func_5fba50(CAnimBlendAssociation* assoc, void* ped);                                                                                                                 // 0x5fba50 anim delete callback (ResetTurnSpeed)
void Func_5731f0();                                                                                                                                        // 0x5731f0 (sprint stat)
int Func_5bc0b0();                                                                                                                                         // 0x5bc0b0
CAnimBlendAssociation* BlendAnimation_b_627(RwObject* clump, int group, int id, float delta); // 0x4de870 (second name: the original keeps two calls, MSVC merges them)
CEntity* TestSphereAgainstWorld(CVector centre, float radius, CEntity* ignore, bool buildings, bool vehicles, bool peds, bool objects, bool dummies, bool checkTime); // 0x5831a0
static void DeleteAssociation_627(CAnimBlendAssociation* association) {
    delete association;
}

// Player movement animation branches needed by the intro and ordinary on-foot movement.
// 0x627780
void CPlayerPed::Func_627780() {
    RwObject*& clump = this->m_rwObject;
    CAnimBlendAssociation* walk = GetAssociation(clump, 0);
    CAnimBlendAssociation* run = GetAssociation(clump, 1);
    CAnimBlendAssociation* sprint = GetAssociation(clump, 2);
    CAnimBlendAssociation* a5 = GetAssociation(clump, 5);
    CAnimBlendAssociation* idle = GetAssociation(clump, 3);
    CAnimBlendAssociation* a6 = GetAssociation(clump, 6);
    CAnimBlendAssociation* a7 = GetAssociation(clump, 7);
    CAnimBlendAssociation* a89 = GetAssociation(clump, 0x89);
    CAnimBlendAssociation* a8a = GetAssociation(clump, 0x8a);
    CAnimBlendAssociation* a10 = GetAssociation(clump, 10);
    CPlayerPedData* pd = this->m_playerData;
    int& moveState = this->m_nMoveState;
    if (this->m_nSecondPedFlags & 1) {
        if (walk) walk->SetCurrentTime(0.0f);
        if (run) run->SetCurrentTime(0.0f);
        if (sprint) sprint->SetCurrentTime(0.0f);
        this->m_nSecondPedFlags &= ~1u;
    }
    if ((a6 && (a6->flags & 1)) || (a7 && (a7->flags & 1))) {
        // anim 6/7 playing
        moveState = 6;
        if (a6 && !(a6->flags & 1) && a6->currentTime < a6->hier->totalTime)
            a6->flags |= 1;
        goto tail;
    }
    if ((a6 && a6->blendDelta >= 0.0f) || (a7 && a7->blendDelta >= 0.0f)) {
        // anim 6/7 blending in: fade it out and blend the idle anim in
        if (a6) {
            a6->flags |= 4;
            a6->blendAmount = 0.0f;
            a6->blendDelta = -8.0f;
        } else if (a7) {
            a7->flags |= 4;
            a7->blendAmount = 0.0f;
            a7->blendDelta = -8.0f;
        }
        ((CPed*)this)->ResetTurnSpeed();
        if (!idle)
            idle = CAnimManager::BlendAnimation(clump, this->m_animGroup, 3, 8.0f);
        idle->blendAmount = 0.0f;
        idle->blendDelta = 8.0f;
        goto tail;
    }
    if (pd->m_fMoveBlendRatio != 0.0f || sprint) {
        int& group = this->m_animGroup;
        if (idle) {
            if (!a5)
                a5 = CAnimManager::AddAnimation(clump, group, 5);
            else {
                a5->blendAmount = 1.0f;
                a5->blendDelta = 0.0f;
            }
            if (walk) walk->SetCurrentTime(0.0f);
            if (run) run->SetCurrentTime(0.0f);
            DeleteAssociation_627(idle);
            if (a10) a10->blendDelta = -4.0f;
            if (sprint) DeleteAssociation_627(sprint);
            sprint = 0;
            moveState = 4;
        }
        if (a6) {
            DeleteAssociation_627(a6);
            ((CPed*)this)->ResetTurnSpeed();
        }
        if (a7) {
            DeleteAssociation_627(a7);
            ((CPed*)this)->ResetTurnSpeed();
        }
        if (a89) DeleteAssociation_627(a89);
        if (a8a) DeleteAssociation_627(a8a);
        if (!walk) {
            walk = CAnimManager::AddAnimation(clump, group, 0);
            walk->blendAmount = 0.0f;
        }
        if (!run) {
            run = CAnimManager::AddAnimation(clump, group, 1);
            run->blendAmount = 0.0f;
        }
        if (a5 && (!(a5->flags & 1) ||
                   a5->currentTime + a5->timeStep >= a5->hier->totalTime)) {
            DeleteAssociation_627(a5);
            walk->flags |= 1;
            run->flags |= 1;
            a5 = 0;
        }
        if (moveState == 7 && a5)
            moveState = 1;
        if (sprint && !(moveState == 7 && pd->m_fMoveBlendRatio >= 0.4f)) {
            if (sprint->blendAmount == 1.0f) {
                sprint->flags |= 4;
                sprint->blendDelta = -1000.0f;
            } else if (sprint->blendDelta >= 1.0f || sprint->blendAmount >= 0.8f) {
                if (pd->m_fMoveBlendRatio < 0.4f) {
                    // sprint stops: the stop anim 6 (first half of the sprint cycle) or 7
                    int stopId = sprint->currentTime / sprint->hier->totalTime < 0.5 ? 6 : 7;
                    CAnimBlendAssociation* stop = CAnimManager::AddAnimation(clump, 0, stopId);
                    stop->blendAmount = 1.0f;
                    stop->SetDeleteCallback(Func_5fba50, (CTaskSimple*)this); // 0x4d8df0 is the delete-callback setter (the view called it SetFinishCallback)
                    this->m_fHeadingChangeRate = 0.0f;
                    sprint->flags |= 4;
                    sprint->blendDelta = -1000.0f;
                    walk->flags &= 0xfffe;
                    run->flags &= 0xfffe;
                    walk->blendAmount = 0.0f;
                    run->blendAmount = 0.0f;
                    walk->blendDelta = 0.0f;
                    run->blendDelta = 0.0f;
                } else if (sprint->blendDelta >= 0.0f) {
                    sprint->flags |= 4;
                    sprint->blendDelta = -1.0f;
                    run->blendDelta = 1.0f;
                }
            } else if (pd->m_fMoveBlendRatio < 1.0f) {
                sprint->blendDelta = -8.0f;
                run->blendDelta = 8.0f;
            }
            moveState = pd->m_fMoveBlendRatio > 1.0f ? 6 : 4;
        } else if (a5) {
            walk->flags &= 0xfffe;
            run->flags &= 0xfffe;
            walk->blendAmount = 0.0f;
            run->blendAmount = 0.0f;
        } else if (moveState == 7) {
            if (!sprint) {
                if (run->blendAmount < 1.0f) {
                    if (walk->blendAmount == 1.0f && run->blendAmount == 1.0f)
                        walk->blendAmount = 1.0f;
                    if (!(1.0f < run->blendDelta))
                        run = CAnimManager::BlendAnimation(clump, group, 1, 4.0f);
                    pd->m_fMoveBlendRatio = (float)(run->blendDelta + 1.0);
                    goto tail;
                }
                sprint = CAnimManager::BlendAnimation(clump, group, 2, 2.0f);
            } else if (sprint->blendDelta < 1.0f) {
                sprint->blendDelta = 2.0f;
                run->blendDelta = -2.0f;
            }
            if (sprint) {
                Func_5731f0();
                goto tail;
            }
        } else if (pd->m_fMoveBlendRatio < 1.0f) {
            walk->blendAmount = 1.0f;
            run->blendAmount = 0.0f;
            walk->blendDelta = 0.0f;
            run->blendDelta = 0.0f;
            moveState = 4;
        } else if (pd->m_fMoveBlendRatio < 2.0f) {
            walk->blendAmount = (float)(2.0 - pd->m_fMoveBlendRatio);
            run->blendAmount = (float)(pd->m_fMoveBlendRatio - 1.0);
            walk->blendDelta = 0.0f;
            run->blendDelta = 0.0f;
            moveState = 6;
        } else {
            walk->blendAmount = 0.0f;
            run->blendAmount = 1.0f;
            walk->blendDelta = 0.0f;
            run->blendDelta = 0.0f;
            moveState = 6;
            UpdateRunningStats_627();
        }
    } else {
        // no move input, no sprint: the pad turn anims (0x89 / 0x8a), then the idle / aim-less anims
        if (GetPad()->Func_551510() && GetPad()->AimWeaponLeftRight(0) &&
            (unsigned short)gCamera.m_cams[gCamera.m_nActiveCam].GetMode() == 4) {
            CAnimBlendAssociation* turn;
            if ((double)GetPad()->AimWeaponLeftRight(0) < 0.0) {
                turn = a89;
                if (!a89 || a89->blendDelta < 0.0f ||
                    (a89->blendAmount < 1.0f && !(a89->blendDelta > 0.0f)))
                    turn = a89 = CAnimManager::BlendAnimation(clump, 0, 0x89, 16.0f);
            } else {
                turn = a8a;
                if (!a8a || a8a->blendDelta < 0.0f ||
                    (a8a->blendAmount < 1.0f && !(a8a->blendDelta > 0.0f)))
                    turn = a8a = CAnimManager::BlendAnimation(clump, 0, 0x8a, 16.0f);
            }
            turn->speed = (float)(fabsf((float)GetPad()->AimWeaponLeftRight(0)) * g_945c58_627 * 0.0078125);
            if (idle && idle->blendAmount <= 0.01f)
                DeleteAssociation_627(idle);
        } else if (!idle)
            CAnimManager::BlendAnimation(clump, this->m_animGroup, 3, 4.0f);
        if (pd->m_fTimeCanRun < 0.0f) {
            CPedIntelligence* in = this->GetIntelligence();
            if (!in->GetTaskFighting() && !in->GetTaskUseGun() && !in->GetTaskDuck(1) &&
                !in->GetTaskThrow() && !in->GetTaskJetPack()) {
                CVector* p = this->m_matrix ? &this->m_matrix->pos : (CVector*)&this->m_placement;
                if (!TestSphereAgainstWorld(*p, 0.5f, 0, true, false, false, false, false, false)) {
                    if (!a10) {
                        // the original has the two calls, one per branch (the id, not an argument)
                        CAnimBlendAssociation* a;
                        if (Func_5bc0b0() == 0x37)
                            a = CAnimManager::BlendAnimation(clump, 0x4c, 10, 4.0f);
                        else
                            a = BlendAnimation_b_627(clump, 0, 10, 4.0f);
                        a->flags |= 1;
                    }
                    moveState = 1;
                    goto tail;
                }
            }
        }
        if (a10 && a10->blendAmount > 0.0f && a10->blendDelta >= 0.0f) {
            a10->flags &= 0xfffe;
            a10->blendDelta = -2.0f;
        }
        moveState = 1;
    }
tail:
    if (pd->m_nPlayerFlags & 2) {
        float v;
        if (pd->m_nAdrenalineEndTime < gTimeMs && !gCheatActive[71]) {
            gTimeScale = 1.0f;
            pd->m_nPlayerFlags &= ~2u;
            v = 1.0f;
        } else {
            gTimeScale = 1.0f / 3.0f;
            v = 2.0f;
        }
        if (a5) a5->speed = v;
        if (walk) walk->speed = v;
        if (run) run->speed = v;
        if (sprint) sprint->speed = v;
    }
    if (sprint) {
        if ((unsigned short)gCamera.m_cams[gCamera.m_nActiveCam].GetMode() == 0xf) {
            sprint->speed = 0.7f;
            return;
        }
        float s = this->GetButtonSprintResults(0);
        if (s < 1.0) s = 1.0f;
        sprint->speed = s;
    }
}

void Func_775fa0(int pedType);                                  // 0x775fa0
// the change to a new weapon type: the old one put away, the clip refilled up to its size, aiming
// dropped for a weapon that cannot aim
// 0x628270
void CPlayerPed::Func_628270(int type) {
    CWeapon* w = &m_weapons[m_currentWeaponSlot];
    if (w)
        w->StopWeaponEffect();
    if (m_pedState == 0xc)
        gCamera.ClearPlayerWeaponMode();
    ((CPed*)this)->SetCurrentWeapon(type);
    m_playerData->m_nChosenWeapon = m_currentWeaponSlot;
    m_playerData->m_fAttackButtonCounter = 0.0f;
    CWeaponInfo* info = GetWeaponInfo_7771e0(m_weapons[m_currentWeaponSlot].type, GetCurrentWeaponSkill());
    CWeapon* cw = &m_weapons[m_currentWeaponSlot];
    int clip = info->clipSize;
    cw->inClip = cw->total < clip ? cw->total : clip;
    unsigned flags = info->flags;
    if (!(flags & 1) && (m_pedType == 0 || m_pedType == 1)) {
        if (m_pTargetedObject)
            m_pTargetedObject->CleanUpOldReference(&m_pTargetedObject);
        m_pTargetedObject = 0;
        gCamera.ClearPlayerWeaponMode();
        Func_775fa0(m_pedType);
    }
    if (!((info->flags >> 3) & 1))
        m_playerData->m_nPlayerFlags &= ~8;
    CAnimBlendAssociation* a = GetAssociation(m_rwObject, 0xe0);
    if (a)
        a->flags |= 9;
    gCamera.ClearPlayerWeaponMode();
}

// Aim-at-ped target tracking: a line test (peds only, ignoring this ped) along the aim; a living ped hit
// becomes the target (+0x79c, held 1 s via +0x7a0) and, for a gun that can aim, gets a gun-aimed-at event
// (through its group when it has one). Not matched yet.
void Func_57c3b0();                                                                                         // 0x57c3b0 resets the line test's ignored entity
extern CEntity* gIgnoredEntity;                                                                           // 0xc100b0
extern char g_c100b7;                                                                                       // 0xc100b7

// 0x6284a0
void CPlayerPed::UpdateAimedAtPed(bool b) {
    CPed* target = nullptr;
    if (!g_bfc063) {
        if (m_p3rdPersonMouseTarget && (unsigned)m_nMouseTargetExpiryTime < gTimeMs)
            m_p3rdPersonMouseTarget = 0;
        return;
    }
    CWeapon* rec = &m_weapons[m_currentWeaponSlot]; // weapon slot record, stride 0x1c
    float range = GetWeaponInfo_7771e0(rec->type, this->GetCurrentWeaponSkill())->m_fTargetRange;
    float* posBase = this->m_matrix ? &this->m_matrix->pos.x : &m_placement.x;
    CVector src;
    src.x = posBase[0];
    src.y = posBase[1];
    src.z = posBase[2];
    CVector start, end;
    if (b) {
        gCamera.Func_521880(range, *(CVector*)posBase, &start.x, &end.x);
    } else {
        // the active camera's source and front
        start = gCamera.m_cams[gCamera.m_nActiveCam].m_vecSource;
        CVector front = gCamera.m_cams[gCamera.m_nActiveCam].m_vecFront;
        float dot = front.y * (start.y - src.y) + front.x * (start.x - src.x) + front.z * (start.z - src.z);
        if (dot < 0.0f) { // the camera behind the ped: start level with it
            start.x -= dot * front.x;
            start.y -= dot * front.y;
            start.z -= dot * front.z;
        }
        end.x = start.x + range * front.x;
        end.y = start.y + range * front.y;
        end.z = start.z + range * front.z;
    }
    CColPoint colPoint;
    CEntity* hit = nullptr;
    gIgnoredEntity = this;
    g_c100b7 = 1;
    if (ProcessLineOfSight(&start, &end, &colPoint, &hit, false, false, true, false, false, false, false, false) &&
        hit != this && ((CPed*)hit)->IsAlive())
        target = (CPed*)hit;
    Func_57c3b0();
    if (!target) {
        if (m_p3rdPersonMouseTarget && (unsigned)m_nMouseTargetExpiryTime < gTimeMs)
            m_p3rdPersonMouseTarget = 0;
        return;
    }
    if (target != (CPed*)m_p3rdPersonMouseTarget) {
        if (m_p3rdPersonMouseTarget)
            m_p3rdPersonMouseTarget->CleanUpOldReference(&m_p3rdPersonMouseTarget);
        m_p3rdPersonMouseTarget = target;
        ((CEntity*)target)->RegisterReference(&m_p3rdPersonMouseTarget);
    }
    m_nMouseTargetExpiryTime = gTimeMs + 1000;
    if (GetWeaponInfo_7771e0(rec->type, 1)->fireType == 0) // melee
        return;
    if (!((*(unsigned char*)&GetWeaponInfo_7771e0(rec->type, this->GetCurrentWeaponSkill())->flags) & 1))
        return;
    CPedIntelligence* tIntel = target->m_intelligence;
    if (!tIntel->IsInSeeingRange((CVector*)posBase))
        return;
    CTask* task = tIntel->m_TaskMgr.primary[0]; // the first primary task
    if (!task)
        task = tIntel->m_TaskMgr.primary[1];
    if (!task)
        task = tIntel->m_TaskMgr.primary[2];
    if (task && task->GetTaskType() == 0x259)
        return;
    if (rec->type != 0x17)
        Say(0xb0, 0, 1.0f, 0, 0, 0);
    CPedGroup* group = FindPedGroupOf(target);
    if (group) {
        if (PedsInSameGroup(target, this))
            return;
        CEventGroupEvent ge(target, new CEventGunAimedAt(this));
        group->intel.AddEvent(&ge);
    } else {
        CEventGunAimedAt ev(this);
        tIntel->GetEventGroup()->Add(&ev, false);
    }
}

// A triangle marker (Im3D, health colour: red at 0 to green at full) over the aimed-at ped's head, scaled with
// the distance, facing the camera; the vertices are pulled one unit towards the camera.
// 0x628900
void CPlayerPed::RenderAimedAtPedMarker() {
    if (m_p3rdPersonMouseTarget) {
        RwRenderStateSet(8, 0);
        RwRenderStateSet(6, 1);
        RwRenderStateSet(10, 5);
        RwRenderStateSet(0xb, 6);
        RwRenderStateSet(0xc, 1);
        RwRenderStateSet(1, 0);
        RwRenderStateSet(0x1d, 8);
        CPed* target = (CPed*)m_p3rdPersonMouseTarget;
        float health = target->m_fHealth / target->m_fMaxHealth;
        if (health > 1.0f)
            health = 1.0f;
        unsigned char r, g, b;
        if (health <= 0.0f) {
            r = g = b = 0;
        } else {
            r = (unsigned char)(int)((1.0f - health) * 255.0 + health * 0.0f);
            g = (unsigned char)(int)(health * 255.0 + (1.0f - health) * 0.0f);
            b = (unsigned char)(int)((1.0f - health) * 0.0f + health * 0.0f);
        }
        CVector d = *PLACEABLE_POS(target) - *PLACEABLE_POS(this);
        float dist = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) - 10.0f;
        if (dist <= 0.0f)
            dist = 0.0f;
        float scale = dist * 0.02f;
        if (scale > 1.0f)
            scale = 1.0f;
        scale = scale * 0.825f + 0.175f;
        CVector right;
        if (gCamera.m_matrix) {
            right = gCamera.m_matrix->right;
        } else {
            right.x = cosf(gCamera.m_placement.heading);
            right.y = sinf(gCamera.m_placement.heading);
            right.z = 0.0f;
        }
        right *= scale;
        CVector zAxis;
        zAxis.x = 0.0f;
        zAxis.y = 0.0f;
        zAxis.z = 1.0f;
        CVector up = zAxis * scale;
        CVector* pos = PLACEABLE_POS(target);
        CVector a = *pos + zAxis;
        CVector v0, v1, v2;
        if (target->m_pedType == 7) { // the point faces down
            v0 = a;
            v1 = a - right + up;
            v2 = a + right + up;
        } else { // the point faces up
            v0 = a + up;
            v1 = a + right;
            v2 = a - right;
        }
        CVector w = *PLACEABLE_POS(&gCamera) - v0;
        w.Normalise();
        v0 += w;
        w = *PLACEABLE_POS(&gCamera) - v1;
        w.Normalise();
        v1 += w;
        w = *PLACEABLE_POS(&gCamera) - v2;
        w.Normalise();
        v2 += w;
        gTempVerts[0].pos = v0;
        gTempVerts[1].pos = v1;
        gTempVerts[2].pos = v2;
        gTempVerts[0].color = 0xff000000 | r << 16 | g << 8 | b;
        gTempVerts[1].color = r << 16 | g << 8 | b;
        gTempVerts[2].color = r << 16 | g << 8 | b;
        gTempIndices[0] = 0;
        gTempIndices[1] = 1;
        gTempIndices[2] = 2;
        if (RwIm3DTransform(gTempVerts, 3, 0, 0x18)) {
            RwIm3DRenderIndexedPrimitive(3, gTempIndices, 3);
            RwIm3DEnd();
        }
        RwRenderStateSet(1, 0);
        RwRenderStateSet(8, 1);
        RwRenderStateSet(6, 1);
        RwRenderStateSet(10, 5);
        RwRenderStateSet(0xb, 6);
        RwRenderStateSet(0xc, 0);
        RwRenderStateSet(0x1d, 5);
    }
}

// move anim speed (player data +0x14): twice the 2d distance to target (at least 2), else by the
// move state (+0x534: 4 -> 1, 6 -> 1.8, 7 -> 2.5, other 0); then 0x627780
// Draft (0x628f80): is the aimed-at target out of reach or no longer valid. Approximate; not matched yet.
float Func_76de70(CEntity* a, CEntity* b);  // 0x76de70
unsigned char Func_4a3410(CEntity* e);                     // 0x4a3410 the glass's alpha
bool IsGlassBreakable(CEntity* e);                        // 0x4a3130

// 0x628f80
bool CPed::ShouldDropTarget(CEntity* target, CWeapon* w) {
    if (!target->m_flagBits.bit7) return true;
    float scale = Func_76de70(target, (CEntity*)w);
    CPed* tp = (CPed*)target;
    CVector* p = this->m_matrix ? &this->m_matrix->pos : (CVector*)&this->m_placement;
    CVector* q = tp->m_matrix ? &tp->m_matrix->pos : (CVector*)&tp->m_placement;
    float d[3] = {q->x - p->x, q->y - p->y, q->z - p->z};
    int other = w->type;
    unsigned char skill = this->GetWeaponSkill(other);
    float range = GetWeaponInfo_7771e0(other, skill)->m_fTargetRange;
    float dist = sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    if (dist > range * scale) return true;
    if (other == 0x29 && (target->m_typeStatus & 7) == 1 && IsGlassBreakable(target) &&
        Func_4a3410(target) == 0xff)
        return true;
    CVector at = *q;
    return !((CPlayerPed*)this)->CanIKReachThisTarget(at, w, 0);
}

// Draft (0x6290b0): group-member loop that tells members to re-target. Approximate; not matched yet.
extern const int g_8ba7a8;   // 0x8ba7a8
extern float g_9484d4; // 0x9484d4
void RemoveDistantCar(CVehicle* vehicle); // 0x426990

// 0x6290b0
void CPed::Func_6290b0() {
    CPedIntelligence* intel = m_intelligence;
    for (int i = 0; i < 16; i++) {
        CEntity* ped = intel->m_pedScanner.m_apEntities[i];
        if (!ped || ((CPed*)ped)->m_createdBy != 1) continue;
        if (((CPed*)ped)->m_nPedFlags & 0x100) continue;
        if (!((CPed*)ped)->IsAlive()) continue;
        if (gPedGroups[0].membership.IsMember((CPed*)ped)) continue;
        if (!((CPed*)ped)->IsOnScreen()) {
            ped->MarkForRemoval(); // CEntity slot 21 (0x403eb0; CPed overrides it at 0x603fc0)
            continue;
        }
        if (((CPed*)ped)->m_nFourthPedFlags & 0x10) continue;
        CPedIntelligence* pedGroup = ((CPed*)ped)->m_intelligence;
        CTaskComplexSmartFleeEntity* task = (CTaskComplexSmartFleeEntity*)pedGroup->Func_61d280(0x38f);
        if (task && task->m_fleeFrom == this) continue;
        CEvent* ev = pedGroup->GetEventGroup()->GetEventOfType(0x20);
        if (ev) {
            // the script-command event (type 0x20) holds the task it hands over (+0x10)
            CTask* scriptTask = ((CEventScriptCommand*)ev)->m_task;
            if (scriptTask && scriptTask->GetTaskType() == 0x38f) continue;
        }
        // the flee task and the script-command event that hands it to the ped's event group
        CTaskComplexSmartFleeEntity* nt = new CTaskComplexSmartFleeEntity((CEntity*)this, false, 1000.0f, 100000, g_8ba7a8, g_9484d4);
        nt->m_moveState = 4; // sic: written whether or not the allocation succeeded
        CEventScriptCommand command(3, nt, false);
        pedGroup->GetEventGroup()->Add(&command, false);
    }

    // Update nearby vehicles around the ped, or around its vehicle when it is in one.
    CPlaceable* distanceEntity = ((m_nPedFlags & 0x100) && m_pVehicle) ? (CPlaceable*)m_pVehicle : (CPlaceable*)this;
    CVector* distancePos = distanceEntity->m_matrix ? &distanceEntity->m_matrix->pos : (CVector*)&distanceEntity->m_placement;
    CVector centre = *distancePos;
    CVector* queryPos = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
    CVector queryCentre = *queryPos;
    CEntity* nearby[6];
    short count = 0;
    FindObjectsInRange_57dc80(&queryCentre, 15.0f, true, &count, 6, nearby, false, true, false, false, false);
    for (int i = 0; i < count; ++i) {
        CVehicle* vehicle = (CVehicle*)nearby[i];
        if (vehicle->m_nCreatedBy == 2)
            continue;
        unsigned char modelType = vehicle->m_typeStatus >> 3;
        if (modelType == 0 || modelType == 9)
            continue;

        CPlaceable* vehiclePlace = (CPlaceable*)vehicle;
        CVector* vehiclePos = vehiclePlace->m_matrix ? &vehiclePlace->m_matrix->pos : (CVector*)&vehiclePlace->m_placement;
        float dx = vehiclePos->x - centre.x;
        float dy = vehiclePos->y - centre.y;
        float dz = vehiclePos->z - centre.z;
        float distanceSquared = dx * dx + dy * dy + dz * dz;
        if (distanceSquared > 25.0f) {
            vehicle->m_autoPilot.m_nTempAction = 1;
            vehicle->m_autoPilot.m_nTempActionTime = gTimeMs + 5000;
        } else {
            float facingDot = -dx * vehiclePlace->m_matrix->up.x - dy * vehiclePlace->m_matrix->up.y;
            vehicle->m_autoPilot.m_nTempAction = facingDot > 0.0f ? 3 : 9;
            vehicle->m_autoPilot.m_nTempActionTime = gTimeMs + 2000;
        }
        RemoveDistantCar(vehicle);
    }
}

// 0x629410
void CPlayerPed::SetPlayerMoveBlendRatio(CVector* target) {
    CPed* ped = (CPed*)this;
    if (target) {
        CVector* pos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        float d[2];
        d[0] = target->x - pos->x;
        d[1] = target->y - pos->y;
        ped->m_playerData->m_fMoveBlendRatio = sqrt(d[1] * d[1] + d[0] * d[0]) * 2.0f;
        if (2.0f >= ped->m_playerData->m_fMoveBlendRatio)
            ped->m_playerData->m_fMoveBlendRatio = 2.0f;
    } else {
        switch (ped->m_nMoveState) {
            case 4: ped->m_playerData->m_fMoveBlendRatio = 1.0f; break;
            case 6: ped->m_playerData->m_fMoveBlendRatio = 1.8f; break;
            case 7: ped->m_playerData->m_fMoveBlendRatio = 2.5f; break;
            default: ped->m_playerData->m_fMoveBlendRatio = 0.0f; break;
        }
    }
    Func_627780();
}

float __fastcall Func_7772e0(CWeaponInfo* info);                                   // 0x7772e0 the weapon's reach
void Func_73b830();                      // 0x73b830
void RemoveAllAssociations(RwObject* clump); // 0x4e0de0
void* EventNew(int size);                // 0x4bd3d0
extern float gTimeScale;                                      // 0xc0fd58
// player data +0x34 flag 0x200 set / cleared; set (without 0x400) makes the player's group active
// (allocator 5) with a gather command when the attack command test (0x4b3c90) allows it
// behavioural (the original has an EH frame)
// 0x629740
void CPed::Func_629740(bool on) {
    if (!on) {
        this->m_playerData->m_nPlayerFlags &= ~0x200u;
        return;
    }
    this->m_playerData->m_nPlayerFlags |= 0x200;
    CPlayerPedData* data = this->m_playerData;
    if (data->m_nPlayerFlags & 0x400)
        return;
    gPedGroups[data->m_nPlayerGroup].m_bMembersEnterLeadersVehicle = 1;
    gPedGroups[this->m_playerData->m_nPlayerGroup].intel.SetDefaultTaskAllocatorType(5);
    CEventPlayerCommandToGroupAttack ev(0);
    ev.ComputeResponseTaskTypeForGroup(&gPedGroups[this->m_playerData->m_nPlayerGroup]);
    if (ev.WillRespond()) {
        CEventPlayerCommandToGroupGather* e = new CEventPlayerCommandToGroupGather(0);
        e->field_e = ev.field_e;
        CEventGroupEvent ge(this, e);
        gPedGroups[this->m_playerData->m_nPlayerGroup].intel.AddEvent((CEvent*)&ge);
    }
}

// player data +0x34 flag 0x400 set / cleared; set (without 0x200) makes the player's group inactive
// 0x6298c0
void CPed::Func_6298c0(bool on) {
    CPlayerPed* p = (CPlayerPed*)this;
    if (on) {
        p->m_playerData->m_nPlayerFlags |= 0x400;
        if (!(p->m_playerData->m_nPlayerFlags & 0x200)) {
            gPedGroups[p->m_playerData->m_nPlayerGroup].m_bMembersEnterLeadersVehicle = 0;
            gPedGroups[p->m_playerData->m_nPlayerGroup].intel.SetDefaultTaskAllocatorType(5);
        }
    } else
        p->m_playerData->m_nPlayerFlags &= ~0x400u;
}

bool IsGlassBreakable(CEntity* e); // 0x4a3130
// 0x629d70
void CPlayerPed::Func_629d70() {
    if (gPedGroups[m_playerData->m_nPlayerGroup].membership.CountFollowers() < 1)
        return;
    if (!gPedGroups[m_playerData->m_nPlayerGroup].m_bMembersEnterLeadersVehicle)
        return;
    gPedGroups[m_playerData->m_nPlayerGroup].intel.FlushTasks_614450();
    CObject* t = (CObject*)m_pTargetedObject;
    if (g_bfc063 != 0 && t == 0)
        t = (CObject*)m_p3rdPersonMouseTarget;
    CPed* target = 0;
    if (t != 0 && (t->m_typeStatus & 7) == 3) {
        target = (CPed*)t;
    } else {
        if (t != 0) {
            if (IsGlassBreakable((CEntity*)t))
                return;
            if ((t->m_typeStatus & 7) == 4 &&
                t->CanBeTargetted())
                return;
        }
        target = Func_629540();
    }
    if (target != 0)
        gPedGroups[m_playerData->m_nPlayerGroup].PlayerGaveCommand_Attack(this, target);
}

// player ped initial state: flags, ped state 1, player on-foot task, secondary task 3, and (not
// a group member, no flag 0x400) its ped group made active with a gather command.
// behavioural (the original has an EH frame)
// 0x629e50
void CPlayerPed::SetInitialState(bool groupMember) {
    CPlayerPed* p = this;
    Func_73b830();
    gTimeScale = 1.0f;
    this->m_flags |= 1;
    this->m_physicalFlags |= 2;
    p->ClearAimFlag();
    p->ClearLookFlag();
    this->m_nPedFlags |= 0x2000;
    if (this->m_pFire)
        this->m_pFire->Func_549220();
    p->SetPedState(1);
    p->SetMoveState(1);
    this->m_nPedFlags &= 0xfbffffff;
    this->m_nThirdPedFlags = (this->m_nThirdPedFlags & 0xffffffbd) | 0x4000000;
    this->m_intelligence->FlushIntelligence();
    RemoveAllAssociations(this->m_rwObject);
    CTask* t = new CTaskSimplePlayerOnFoot;
    this->m_intelligence->GetTaskManager()->SetTask(t, 4, 0);
    CPlayerPedData* data = this->m_playerData;
    this->m_nPedFlags &= 0xffefffff;
    this->m_animGroup = 0x36;
    if (data)
        data->m_nPlayerFlags &= ~2u;
    this->Func_627780();
    this->m_pedStats->m_nTemper = 0x32;
    if (this->m_attachedTo && !(this->m_flags & 1))
        this->m_flags |= 1;
    this->m_attachedTo = (CEntity*)(intptr_t)0;
    this->m_attachSavedAmmo = 0;
    t = new CTaskComplexFacial;
    this->m_intelligence->GetTaskManager()->SetTaskSecondary(t, 3);
    data = this->m_playerData;
    if (!groupMember && !(data->m_nPlayerFlags & 0x400)) {
        int g = data->m_nPlayerGroup;
        gPedGroups[g].m_bMembersEnterLeadersVehicle = 1;
        g = this->m_playerData->m_nPlayerGroup;
        gPedGroups[g].intel.SetDefaultTaskAllocatorType(5);
        CEventPlayerCommandToGroupAttack ev(0);
        ev.ComputeResponseTaskTypeForGroup(&gPedGroups[this->m_playerData->m_nPlayerGroup]);
        if (ev.WillRespond()) {
            CEventPlayerCommandToGroupGather* e = new CEventPlayerCommandToGroupGather(0);
            e->field_e = ev.field_e;
            CEventGroupEvent ge(this, e);
            gPedGroups[this->m_playerData->m_nPlayerGroup].intel.AddEvent((CEvent*)&ge);
        }
    }
    if (this->m_playerData)
        ((CPlayerData*)this->m_playerData)->Func_562070();
}

// ---- for 0x62a550 / 0x62adb0
class CTask;
bool Func_625f00();                                             // 0x625f00
unsigned GetRealFrameMilliseconds();                                         // 0x468270
int CGameLogic_IsCoopGameGoingOn();                                              // 0x444000
int GetPedTypeBit(int pedType);                                 // 0x6251d0 the ped type's bit
extern float gTimeStep_c0fd4c;  // 0xc0fd4c
static inline CPedGroupIntelligence* GroupIntel_62a5(CPlayerPedData* pd) { return &gPedGroups[pd->m_nPlayerGroup].intel; }
static inline CPedGroupMembership* GroupMembers_62a5(CPlayerPedData* pd) { return &gPedGroups[pd->m_nPlayerGroup].membership; }

// the group buttons: held to the end (1.2 s) 0x626d00; tapped, a recruit / follow-me command (with
// a remark by distance), or the disband; every 32 frames the gang (type 8) acquaintance to type 6
// follows the player's wanted level
// 0x62a550
void CPlayerPed::Func_62a550(CPad* p) {
    CPad* pad = p;
    if (gReplayMode == 1)
        return;
    CEntity* tgt = m_pTargetedObject;
    if (g_bfc063 && !tgt)
        tgt = m_p3rdPersonMouseTarget;
    if (!FindPlayerVehicle(-1, false)) {
if (pad->Func_551bf0()) {
            CPlayerPedData* pd = m_playerData;
            pd->m_nPadUpPressedInMilliseconds += (short)(int)(gTimeStep_c0fd4c / 50.0 * 1000.0);
            pd = m_playerData;
            if (pd->m_nPadUpPressedInMilliseconds == 1200 && !(pd->m_nPlayerFlags & 0x100))
                (this)->DisbandPlayerGroup();
        } else {
            CPlayerPedData* pd = m_playerData;
            unsigned short t = pd->m_nPadUpPressedInMilliseconds;
            if (t && t < 1200) {
                if (tgt && tgt->m_type == 3 && (((CPed*)tgt)->m_pedType == 8 || Func_625f00())) {
                    if (!(pd->m_nPlayerFlags & 0x100))
                        (this)->Func_629930(tgt);
                } else if (!(pd->m_nPlayerFlags & 0x400) && GroupMembers_62a5(pd)->CountFollowers()) {
                    gPedGroups[m_playerData->m_nPlayerGroup].m_bMembersEnterLeadersVehicle = 1;
                    GroupIntel_62a5(m_playerData)->SetDefaultTaskAllocatorType(5);
                    CEventPlayerCommandToGroupAttack ev(0);
                    ev.ComputeResponseTaskTypeForGroup(&gPedGroups[m_playerData->m_nPlayerGroup]);
                    if (ev.WillRespond()) {
                        CEventPlayerCommandToGroupGather* e = new CEventPlayerCommandToGroupGather(0);
                        e->field_e = ev.field_e;
                        CEventGroupEvent ge(this, e);
                        gPedGroups[m_playerData->m_nPlayerGroup].intel.AddEvent((CEvent*)&ge);
                    }
                    int n = GroupMembers_62a5(m_playerData)->CountFollowers();
                    if (n > 0) {
                        float d = gPedGroups[m_playerData->m_nPlayerGroup].FindDistanceToFurthestMember();
                        int id;
                        if (n <= 1)
                            id = d < 3.0f ? 0x9c : d < 10.0f ? 0x9a
                                                             : 0x98;
                        else
                            id = d < 3.0f ? 0x9b : d < 10.0f ? 0x99
                                                             : 0x97;
                        Say(id, 0, 1.0f, 0, 0, 0);
                    }
                }
            }
            m_playerData->m_nPadUpPressedInMilliseconds = 0;
        }
    }
    if (m_playerData->m_nPlayerFlags & 0x100)
        return;
    if (!FindPlayerVehicle(-1, false)) {
if (pad->Func_551c10()) {
            CPlayerPedData* pd = m_playerData;
            pd->m_nPadDownPressedInMilliseconds += GetRealFrameMilliseconds();
            if (m_playerData->m_nPadDownPressedInMilliseconds >= 1200)
                (this)->DisbandPlayerGroup();
        } else {
            CPlayerPedData* pd = m_playerData;
            unsigned short t = pd->m_nPadDownPressedInMilliseconds;
            if (t && t < 1200) {
                if (tgt && tgt->m_type == 3 && ((CPed*)tgt)->m_pedType == 8) {
                    this->Func_629930(tgt);
                } else if (!(pd->m_nPlayerFlags & 0x200) && GroupMembers_62a5(pd)->CountFollowers()) {
                    gPedGroups[m_playerData->m_nPlayerGroup].m_bMembersEnterLeadersVehicle = 0;
                    GroupIntel_62a5(m_playerData)->SetDefaultTaskAllocatorType(5);
                    int n = GroupMembers_62a5(m_playerData)->CountFollowers();
                    if (n > 0) {
                        gPedGroups[m_playerData->m_nPlayerGroup].FindDistanceToFurthestMember();
                        Say(n <= 1 ? 0xa0 : 0x9f, 0, 1.0f, 0, 0, 0);
                    }
                }
            }
            m_playerData->m_nPadDownPressedInMilliseconds = 0;
        }
    }
    if ((gFrameCounter & 0x1f) != 6)
        return;
    ObjectPool<CPed>* pool = gPedPool;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i].free)
            continue;
        CPed* ped = ((CPed*)(&pool->objects[i]));
        if (!ped || ped->m_pedType != 8)
            continue;
        CPlayerPed* pp = FindPlayerPed(-1);
        CWanted* w = ((CPed*)pp)->m_playerData ? ((CPed*)pp)->m_playerData->m_pWanted : 0;
        if (w->m_WantedLevel > 0)
            ped->m_acquaintance.SetAsAcquaintance(4, GetPedTypeBit(6));
        else
            ped->m_acquaintance.ClearAsAcquaintance(4, GetPedTypeBit(6));
        pool = gPedPool;
    }
}

// CPlayerPed ctor: player data, model 0, initial state; a non-group player gets its own ped group
// (led by it); health from the stats
// 0x62aac0
void CPlayerPed::Func_62aac0() { Func_629d70(); }

// 0x62aad0
CPlayerPed::CPlayerPed(int idx, bool groupMember) : CPed(0) {
    m_playerData = &gPlayerInfos[idx].m_PlayerData;
    gPlayerInfos[idx].m_PlayerData.Func_564830();
    SetModelIndex(0);
    SetInitialState(groupMember);
    CEntity** ref = &m_pTargetedObject;
    if (*ref)
        (*ref)->CleanUpOldReference(ref);
    *ref = 0;
    SetPedState(1);
    gPlayerIdleAnimBlock_c98f94 = CAnimManager::GetAnimationBlockIndex("playidles");
    if (!groupMember) {
        CPlayerPedData* data = m_playerData;
        data->m_nPlayerGroup = AddPedGroup();
        int g = m_playerData->m_nPlayerGroup;
        gPedGroups[g].intel.SetDefaultTaskAllocatorType(5);
        gPedGroups[m_playerData->m_nPlayerGroup].field_2d0 = 1;
        gPedGroups[m_playerData->m_nPlayerGroup].membership.SetLeader(this);
        gPedGroups[m_playerData->m_nPlayerGroup].Process();
        m_playerData->m_nPlayerFlags &= 0xfffffeff;
        m_playerData->m_nPlayerFlags &= 0xfffffdff;
        m_playerData->m_nPlayerFlags &= 0xfffffbff;
    }
    float h = GetStatModifier(9);
    m_fMaxHealth = h;
    m_fHealth = h;
    m_nFightingStyle = 0xf; // the original stores the short 0xf0f over +0x72d / +0x72e
    m_nAllowedAttackMoves = 0xf;
    m_p3rdPersonMouseTarget = 0;
    m_nMouseTargetExpiryTime = 0;
    m_speechAudio.Initialise(this);
    CPedIntelligence* in = m_intelligence;
    in->m_fDmRadius = 30.0f;
    in->m_nDmNumPedsToScan = 2;
    m_nFourthPedFlags ^= ((unsigned)(unsigned char)groupMember << 0x15 ^ m_nFourthPedFlags) & 0x200000;
}

// player ped idx created (index 1: the second player's ped type) and added to the world
// 0x62aca0
void SetupPlayerPed(int idx) {
    CPlayerPed* p = new CPlayerPed(idx, false); // CPed::operator new (0x600990)
    gPlayerInfos[idx].m_ped = p;
    if (idx == 1)
        p->m_pedType = 1;
    p = gPlayerInfos[idx].m_ped;
    CMatrix* mat = p->m_matrix;
    if (!mat)
        p->m_placement.heading = 0.0f;
    else {
        float x = mat->pos.x, y = mat->pos.y, z = mat->pos.z;
        mat->SetRotateXYZ(0, 0, 0);
        CMatrixLink* m2 = p->m_matrix;
        m2->pos.x += x;
        m2->pos.y += y;
        m2->pos.z = z + m2->pos.z;
    }
    WorldAdd(gPlayerInfos[idx].m_ped);
    gPlayerInfos[idx].m_ped->m_nWeaponAccuracy = 100;
    gPlayerInfos[idx].m_nPlayerState = 0;
}

static inline bool Usable_62a(CPed* ped, int i) {
    return ped->m_weapons[i].type && ped->m_weapons[i].HasWeaponAmmoToBeUsed();
}
// the weapon switch buttons: the next / previous usable weapon slot (+0x20 of the player data); an
// empty gun falls back to a lower slot; the change is made unless an aim task blocks it
// 0x62adb0
void CPlayerPed::Func_62adb0(CPad* p) {
    CPad* pad = p;
    if (CDarkel::FrenzyOnGoing() & 0xff)
        return;
    if (m_attachedTo)
        return;
    if (m_intelligence->GetTaskJetPack())
        return;
    CPlayerPedData* pd = m_playerData;
    if (!m_pTargetedObject && !(pd->m_nPlayerFlags & 8) && !pd->m_bDontAllowWeaponChange && !(pd->m_nPlayerFlags & 0x800)) {
        if (pad->CycleWeaponRightJustDown()) {
            short m = gCamera.field_830;
            if (m != 0x22 && m != 0x2a && m != 7 && m != 0x27 && m != 8 && m != 0x28 && m != 0x33 && m != 0x34 && m != 0x2e) {
                m_playerData->m_nChosenWeapon = m_currentWeaponSlot + 1;
                for (; (char)m_playerData->m_nChosenWeapon < 13; m_playerData->m_nChosenWeapon++) {
                    if (m_weapons[(char)m_playerData->m_nChosenWeapon].type &&
                        m_weapons[(char)m_playerData->m_nChosenWeapon].HasWeaponAmmoToBeUsed()) {
                        if (!(CGameLogic_IsCoopGameGoingOn() & 0xff))
                            goto picked;
                        if ((&m_weapons[((char)m_playerData->m_nChosenWeapon)])->Func_771290())
                            goto picked;
                    }
                }
                m_playerData->m_nChosenWeapon = 0;
            }
        } else if (pad->CycleWeaponLeftJustDown()) {
            short m = gCamera.field_830;
            if (m != 0x22 && m != 7 && m != 8 && m != 0x33 && m != 0x2e) {
                m_playerData->m_nChosenWeapon = m_currentWeaponSlot - 1;
                for (;;) {
                    if ((char)m_playerData->m_nChosenWeapon < 0)
                        m_playerData->m_nChosenWeapon = 12;
                    if (!(char)m_playerData->m_nChosenWeapon)
                        break;
                    if (m_weapons[(char)m_playerData->m_nChosenWeapon].type &&
                        m_weapons[(char)m_playerData->m_nChosenWeapon].HasWeaponAmmoToBeUsed()) {
                        if (!(CGameLogic_IsCoopGameGoingOn() & 0xff))
                            break;
                        if ((&m_weapons[((char)m_playerData->m_nChosenWeapon)])->Func_771290())
                            break;
                    }
                    m_playerData->m_nChosenWeapon--;
                }
            }
        }
    }
picked:
    if (!GetWeaponInfo_7771e0(m_weapons[m_currentWeaponSlot].type, 1)->fireType)
        goto change;
    if (pad->GetWeapon(this) && m_weapons[m_currentWeaponSlot].type == 0x26)
        goto change;
    if (m_weapons[m_currentWeaponSlot].total > 0)
        goto change;
    {
        short m = gCamera.field_830;
        if (m == 0x22 || m == 7 || m == 8 || m == 0x33)
            return;
    }
    if (m_weapons[m_currentWeaponSlot].type == 0x28 && m_weapons[8].type == 0x27)
        m_playerData->m_nChosenWeapon = 8;
    else
        m_playerData->m_nChosenWeapon = m_currentWeaponSlot - 1;
    for (;;) {
        signed char c = (char)m_playerData->m_nChosenWeapon;
        if (c < 0) {
            m_playerData->m_nChosenWeapon = 0;
            break;
        }
        if (c == 5 && m_weapons[5].type == 5)
            break;
        if (m_weapons[c].total > 0 && c != 0x12 && c != 0x11 && c != 0x10)
            break;
        m_playerData->m_nChosenWeapon--;
    }
change:
    if ((char)m_playerData->m_nChosenWeapon == m_currentWeaponSlot)
        return;
    {
        CPedIntelligence* in = m_intelligence;
        if (in->GetTaskUseGun()) {
            char b = ((CTaskSimpleUseGun*)in->GetTaskUseGun())->field_10;
            if (b == 2 || b == 3)
                return;
            CTask* t = in->GetTaskUseGun();
            if (((CTaskSimpleUseGun*)t)->field_10 == 4 && ((CTaskSimpleUseGun*)t)->field_2c)
                return;
        }
    }
    Func_60bf60(m_currentWeaponSlot, -1000.0f);
    signed char s = (char)m_playerData->m_nChosenWeapon;
    if (s != -1)
        (this)->Func_628270(m_weapons[s].type);
}

// ---- 0x62c1a0 the player's per-frame control
void Func_73b830();                                                              // 0x73b830
void Func_73b7e0(float f);                                                       // 0x73b7e0
float GetStatModifier(int stat);                                                     // 0x570260
int Func_57d1a0(CPed* ped);                                                      // 0x57d1a0 the player index
void Func_4255a0(CVehicle* veh);                                                       // 0x4255a0
bool GetWaterLevel(float x, float y, float z, float* level, bool a, CVector* n); // 0x725b30
float RandomFloat(float lo, float hi);                                           // 0x41cc40 random float
int RandomRange(int lo, int hi);                                                 // 0x407320
char Func_440df0();                                                              // 0x440df0
float LimitAngle(float a);                                                       // 0x54ca40
extern float gTimeStep;                                                          // 0xc0fd50 time step
// the player's per-frame control: timers, the base ped control, aiming / heading from the
// camera, standing still, breath under water and remarks to the group
// 0x62c1a0
void CPlayerPed::ProcessControl() {
    CPlayerPed* self = this;
    CPlayerPedData* pd = m_playerData;
    if (pd->m_nCarDangerCounter)
        pd->m_nCarDangerCounter--;
    if (!m_playerData->m_nCarDangerCounter)
        m_playerData->m_pDangerCar = 0;
    pd = m_playerData;
    if ((char)pd->m_nFadeDrunkenness) {
        if ((int)pd->m_nDrunkenness - 1 > 0) {
            pd->m_nDrunkenness--;
        } else {
            pd->m_nDrunkenness = 0;
            Func_73b830();
            m_playerData->m_nFadeDrunkenness = 0;
        }
    }
    if ((char)m_playerData->m_nDrunkenness)
        Func_73b7e0((float)(m_playerData->m_nDrunkenness / 255.0));
    pd = m_playerData;
    if ((pd->m_nPlayerFlags & 0x80)) {
        double v = pd->m_fBreath;
        if (GetStatModifier(8) > v)
            m_playerData->m_fBreath = gTimeStep + gTimeStep + m_playerData->m_fBreath;
        m_playerData->m_nPlayerFlags &= ~0x80;
    }
    m_playerData->m_nPlayerFlags |= 0x80;
    CPed::ProcessControl();
    m_nFourthPedFlags |= 0x100;
    if ((m_flags >> 6) & 1)
        return;
    CPad* pad;
    if (m_pedType == 0)
        pad = CPad::GetPad(0);
    else if (m_pedType == 1)
        pad = CPad::GetPad(1);
    else
        pad = 0;
    ((CWanted*)(m_playerData ? *(char**)m_playerData : 0))->Func_57beb0(); // m_playerData->m_wanted (PlayerData.h)
    self->PruneReferences();
    if (m_weapons[m_currentWeaponSlot].type == 0x26) {
        // weapon 0x26 (name unproven): the gun spin (player data +0x64, spins up while the fire anim of
        // the use-gun task (0x61d310 +0x2c) is before the info's +0x44, down otherwise) and its sound
        CWeaponInfo* info = GetWeaponInfo_7771e0(0x26, 1);
        CPedIntelligence* in = m_intelligence;
        CAnimBlendAssociation* fire = 0;
        if (in->GetTaskUseGun())
            fire = ((CTaskSimpleUseGun*)in->GetTaskUseGun())->field_2c;
        if (fire && fire->currentTime - fire->timeStep < info->m_fAnimLoopEnd) {
            if (m_playerData->m_fGunSpinSpeed < 0.45f) {
                m_playerData->m_fGunSpinSpeed = (float)(gTimeStep * 0.025f + m_playerData->m_fGunSpinSpeed);
                if (m_playerData->m_fGunSpinSpeed > 0.45f)
                    m_playerData->m_fGunSpinSpeed = 0.45f;
            }
            if (pad->GetWeapon(this) && m_weapons[m_currentWeaponSlot].total > 0 &&
                !(info->m_fAnimLoopStart > fire->currentTime))
                m_weaponAudio.Func_4f1c70(0x96);
            else
                m_weaponAudio.Func_4f1c70(0x97);
        } else if (m_playerData->m_fGunSpinSpeed > 0.0f) {
            m_playerData->m_fGunSpinSpeed = (float)(m_playerData->m_fGunSpinSpeed - gTimeStep * 0.003f);
            if (m_playerData->m_fGunSpinSpeed < 0.0f)
                m_playerData->m_fGunSpinSpeed = 0.0f;
        }
    }
    if (m_weapons[m_currentWeaponSlot].type == 9 && m_pedState != 0x10 && !(m_nPedFlags & 0x100))
        m_intelligence->GetTaskSwim();
    if (m_pTargetedObject) {
        // the lock-on marker (crosshair slot of the ped type, 0x775f30) at the target's predicted position,
        // coloured red -> green by its health, sized by the distance
        if (m_p3rdPersonMouseTarget) {
            m_p3rdPersonMouseTarget->CleanUpOldReference(&m_p3rdPersonMouseTarget);
            m_p3rdPersonMouseTarget = 0;
        }
        CVector pos;
        pos.x = pos.y = pos.z = 0.0f;
        CEntity* tgt = m_pTargetedObject;
        float health = 1.0f;
        unsigned char tt = tgt->m_type;
        if (tt == 3) {
            CPed* tp = (CPed*)tgt;
            int wt = m_weapons[m_currentWeaponSlot].type;
            CWeaponInfo* info = GetWeaponInfo_7771e0(wt, GetCurrentWeaponSkill());
            tp = (CPed*)m_pTargetedObject;
            health = tp->m_fHealth / tp->m_fMaxHealth;
            float range = Func_7772e0(info);
            CPlayerPedData* pd = m_playerData;
            if (tp->IsAlive() && GetWeaponInfo_7771e0(m_weapons[m_currentWeaponSlot].type, 1)->fireType == 1) {
                CVector d;
                CVector* mine = PLACEABLE_POS(this);
                CVector* his = PLACEABLE_POS(tp);
                d.x = his->x - mine->x;
                d.y = his->y - mine->y;
                d.z = his->z - mine->z;
                float dist2 = d.x * d.x + d.y * d.y + d.z * d.z;
                if (dist2 < range * range) {
                    m_playerData->m_nTargetBone = 5;
                    m_playerData->m_vecTargetBoneOffset[0] = 0.05f;
                } else {
                    m_playerData->m_nTargetBone = 3;
                    m_playerData->m_vecTargetBoneOffset[0] = 0.2f;
                }
            } else {
                m_playerData->m_nTargetBone = 3;
                m_playerData->m_vecTargetBoneOffset[0] = 0.2f;
            }
            pd = m_playerData;
            pos.x = pd->m_vecTargetBoneOffset[0];
            pos.y = pd->m_vecTargetBoneOffset[1];
            pos.z = pd->m_vecTargetBoneOffset[2];
            tp->GetTransformedBonePosition(&pos, pd->m_nTargetBone, false);
            if (health > 0.0f && !(tp->m_nPedFlags & 0x100) && tp->m_nMoveState != 1) {
                pos.x += tp->m_vecMoveSpeed.x * gTimeStep;
                pos.y += tp->m_vecMoveSpeed.y * gTimeStep;
                pos.z += tp->m_vecMoveSpeed.z * gTimeStep;
            } else if ((tp->m_nPedFlags & 0x100) && tp->m_pVehicle) {
                CVehicle* v = tp->m_pVehicle;
                float sx = v->m_vecMoveSpeed.x + v->m_vecTurnSpeed.x;
                float sy = v->m_vecMoveSpeed.y + v->m_vecTurnSpeed.y;
                float sz = v->m_vecMoveSpeed.z + v->m_vecTurnSpeed.z;
                pos.x += sx * gTimeStep;
                pos.y += sy * gTimeStep;
                pos.z += sz * gTimeStep;
            }
        } else if (tt == 2) {
            CVehicle* v = (CVehicle*)tgt;
            health = (float)(v->m_fHealth / 1000.0);
            float sx = v->m_vecMoveSpeed.x + v->m_vecTurnSpeed.x;
            float sy = v->m_vecMoveSpeed.y + v->m_vecTurnSpeed.y;
            float sz = v->m_vecMoveSpeed.z + v->m_vecTurnSpeed.z;
            float mx = sx * gTimeStep;
            float my = sy * gTimeStep;
            float mz = sz * gTimeStep;
            CVector* p = PLACEABLE_POS(v);
            pos.x = p->x + mx;
            pos.y = p->y + my;
            pos.z = p->z + mz;
        } else if (tt == 4) {
            CObject* o = (CObject*)tgt;
            health = (float)(o->m_health / 1000.0);
            float mx = o->m_vecMoveSpeed.x * gTimeStep;
            float my = o->m_vecMoveSpeed.y * gTimeStep;
            float mz = o->m_vecMoveSpeed.z * gTimeStep;
            CVector* p = PLACEABLE_POS(o);
            pos.x = p->x + mx;
            pos.y = p->y + my;
            pos.z = p->z + mz;
        } else {
            CVector* p = PLACEABLE_POS(tgt);
            pos.x = p->x;
            pos.y = p->y;
            pos.z = p->z;
        }
        unsigned char cr, cg, cb;
        if (tt == 3 || tt == 2 || tt == 4) {
            if (health > 0.0f) {
                if (health > 1.0f)
                    health = 1.0f;
                float q = 1.0f - health;
                cr = (unsigned char)(int)(q * 255.0 + health * 0.0f);
                cg = (unsigned char)(int)(health * 255.0 + q * 0.0f);
                cb = (unsigned char)(int)(q * 0.0f + health * 0.0f);
            } else {
                cr = cg = cb = 0;
            }
        } else {
            float q = 1.0f - health;
            cr = (unsigned char)(int)(q * 255.0 + health * 0.0f);
            cg = (unsigned char)(int)(health * 255.0 + q * 0.0f);
            cb = (unsigned char)(int)(q * 0.0f + health * 0.0f);
        }
        CVector* me = PLACEABLE_POS(this);
        CVector d2;
        d2.x = pos.x - me->x;
        d2.y = pos.y - me->y;
        d2.z = pos.z - me->z;
        float dist = sqrt(d2.x * d2.x + d2.y * d2.y + d2.z * d2.z);
        float size = (float)(1.0 - dist / 50.0);
        Func_775f30(m_pedType, pos, cr, cg, cb, 0xff, size, 0);
    }
    {
        int s = m_nMoveState;
        if (s == 6) {
            self->HandleSprintEnergy(0, 0.3f);
        } else if (s == 0) {
            if ((m_nPedFlags & 0x100) && m_pVehicle && m_pVehicle->m_nVehicleSubType != 0xa)
                self->HandleSprintEnergy(0, 1.0f);
        } else if (s != 7) {
            self->HandleSprintEnergy(0, 1.0f);
        }
    }
    (&m_weapons[m_currentWeaponSlot])->Update(this);
    if (m_pedState == 0x37 || m_pedState == 0x36) {
        self->ClearWeaponTarget();
        return;
    }
    if (pad) {
        if (pad->Func_550c60(this)) {
            int t = m_weapons[m_currentWeaponSlot].type;
            if ((!gCamera.Using1stPersonWeaponMode() || m_weapons[m_currentWeaponSlot].state == 3) && !m_intelligence->GetTaskSwim()) {
                if (t == 0x22)
                    AudioEngine.ReportFrontendAudioEvent(0x29, 0.0f, 1.0f);
                else if (t == 0x23 || t == 0x24)
                    AudioEngine.ReportFrontendAudioEvent(0x2a, 0.0f, 1.0f);
            }
        }
        if (self->IsPedShootable() && m_pedState != 0x24 && !gPlayerInfos[Func_57d1a0(this)].m_pRemoteVehicle)
            self->Func_62adb0(pad);
    }
    self->Func_6264a0();
    if (pad) {
        CCam* cam = &gCamera.m_cams[gCamera.m_nActiveCam];
        if (cam->GetMode() == 4 && !cam->m_nDirectionWasLooking) {
            m_nLookTime = 0;
            cam = &gCamera.m_cams[gCamera.m_nActiveCam];
            float y = -cam->m_vecFront.x;
            float x = cam->m_vecFront.y;
            float h = atan2(y, x);
            float want = LimitAngle(h);
            float diff = fabsf(want - m_fCurrentRotation);
            if (m_pedState == 0x10) {
                self->ClearLookFlag();
            } else if (!(diff > (PI / 6.0f)) || !(5.759587f > diff)) {
                self->ClearLookFlag();
            } else {
                float h2 = want;
                if (2.617994f < diff && diff < (PI * 7.0f / 6.0f)) {
                    float a = LimitAngle((float)(m_fCurrentRotation - 2.6179940700531006));
                    float b = LimitAngle((float)(m_fCurrentRotation + 2.6179940700531006));
                    if (m_fLookDirection != 999999.0 && !(m_nPedFlags & 0x4000000)) {
                        float da = fabsf(a - m_fLookDirection);
                        float db = fabsf(b - m_fLookDirection);
                        h2 = da > db ? b : a;
                    } else {
                        h2 = a;
                    }
                }
                self->Func_5fae60(h2, 1, 0);
                // the original widens the unsigned to float first (fadd DWORD 2^32) and converts back with an
                // inline fistp QWORD (unsigned result), not _ftol2: (unsigned int) of the double product
                self->SetLookTimer((unsigned int)((float)Func_41cbe0() * 5.0));
            }
        }
    }
    if (m_nMoveState == 7 && (m_nPedFlags & 4)) {
        self->ClearLookFlag();
        self->SetLookTimer(0xfa);
    }
    {
        float mx = this->m_vecMoveSpeed.x;
        float my = this->m_vecMoveSpeed.y;
        float sp = sqrtf(mx * mx + my * my);
        pd = m_playerData;
        if (sp < 0.1f) {
            unsigned t = pd->m_nStandStillTimer;
            if (!t)
                pd->m_nStandStillTimer = gTimeMs + 500;
            else if (gTimeMs > t)
                pd->m_nPlayerFlags |= 1;
        } else {
            pd->m_nStandStillTimer = 0;
            m_playerData->m_nPlayerFlags &= ~1;
        }
    }
    if (m_playerData->m_bDontAllowWeaponChange && IsPlayer() && !CPad::GetPad(0)->GetTarget())
        m_playerData->m_bDontAllowWeaponChange = 0;
    if (m_pedState != 0xc && m_weapons[m_currentWeaponSlot].state == 1)
        m_playerData->m_nLastTimeFiring = gTimeMs;
    self->Func_62a550(pad);
    if (m_nPedFlags & 0x100)
        Func_4255a0(m_pVehicle);
    if (!(m_flags & 0x80))
        self->UpdateRpHAnim();
    if (m_nPedFlags & 0x100) {
        CPad* p0 = CPad::GetPad(0);
        if (p0->field_12 && !p0->field_42)
            m_playerData->m_bPlayersGangActive = 0;
        else if (CPad::GetPad(0)->Func_54f9d0())
            m_playerData->m_bPlayersGangActive = 1;
    }
    // how far under water (+0x8e, 0..100)
    if (this->m_physicalFlags & 0x100) {
        CVector* p = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
        float x = p->x, y = p->y, z = p->z;
        float zz = (float)(z + 1.5);
        if (GetWaterLevel(x, y, zz, &m_playerData->m_fWaterHeight, 1, 0)) {
            float lo = self->GetColModel()->m_vecMin.z + z;
            float hi = self->GetColModel()->m_vecMax.z + z;
            float lvl = m_playerData->m_fWaterHeight;
            if (hi > lvl) {
                if (lo < lvl)
                    m_playerData->m_nWaterCoverPerc = (char)(int)((lvl - lo) / (hi - lo) * 100.0);
                else
                    m_playerData->m_nWaterCoverPerc = 0;
            } else {
                m_playerData->m_nWaterCoverPerc = 0x64;
            }
        } else {
            this->m_physicalFlags &= ~0x100;
        }
    } else {
        m_playerData->m_nWaterCoverPerc = 0;
    }
    // now and then a remark to the group, and its followers answer
    if (!(gFrameCounter & 0x7f) && !FindPlayerVehicle(-1, false)) {
        int g = m_playerData->m_nPlayerGroup;
        if (gPedGroups[g].m_bMembersEnterLeadersVehicle) {
            int n = gPedGroups[g].membership.CountFollowers();
            if (n > 0) {
                float a = gPedGroups[m_playerData->m_nPlayerGroup].FindDistanceToNearestMember(0);
                if (a > 20.0f) {
                    float b = gPedGroups[m_playerData->m_nPlayerGroup].FindDistanceToNearestMember(0);
                    if (b < 100.0 && !gCurrArea) {
                        Say(n == 1 ? 0x9e : 0x9d, 0, 1.0f, 0, 0, 0);
                        for (int i = 0; i < 7; i++) {
                            CPed* m = gPedGroups[m_playerData->m_nPlayerGroup].membership.GetMember(i);
                            if (m && RandomFloat(0.0f, 1.0f) < 0.5f)
                                m->Say(0x5c, RandomRange(3000, 4500), 1.0f, 0, 0, 0);
                        }
                    }
                }
            }
        }
    }
    if (!(m_nPedFlags & 0x100) && self->GetTotalLighting() <= 0.05f && !Func_440df0())
        Say(0x152, 0, 1.0f, 0, 0, 0);
}


// 0x62a0f0
void CPlayerPed::Func_62a0f0(int param_2) {
    CPlayerPed* param_1 = this;
    if (param_2 != -1) {
        param_1->Func_628270((int)((unsigned int)param_1->m_weapons[param_2].type));
    }
    return;
}


// draft: nearest eligible ped to the player's point, scanning gPedPool from the last slot down.
// Constants are the original's float/double literals (names unproven).
CVector* FindPlayerCoors_560ce0(CVector*, int);                       // 0x560ce0
float DistToLine(const CVector* a, const CVector* b, const CVector* p); // 0x415cd0
// 0x629540
CPed* CPed::Func_629540() {
    CPlayerPedData* pd = this->m_playerData;
    CVector origin;
    FindPlayerCoors_560ce0(&origin, -1);
    float probe[3] = {origin.x + gCamera.field_974.up.x * (float)100.0,
                      origin.y + gCamera.field_974.up.y * (float)100.0,
                      0.0f};
    float best = 99999.9f;
    ObjectPool<CPed>* pool = gPedPool;
    CPed* bestPed = 0;
    int count = pool->size;
    if (count == 0)
        return 0;
    for (int i = count - 1; i >= 0; i--) {
        CPed* ped = ((CPed*)(&pool->objects[i]));
        if (pool->flags[i].free || ped == 0) // 0x6295dd: the null test of the slot pointer (pool base + offset)
            continue;
        if (ped->IsPlayer() || !ped->IsAlive() || gPedGroups[pd->m_nPlayerGroup].membership.IsMember(ped))
            continue;
        if (ped->m_pedType == 8)
            continue;
        float* pos = (intptr_t)ped->m_matrix == 0 ? &ped->m_placement.x : &ped->m_matrix->pos.x;
        float dist = DistToLine(&origin, (CVector*)probe, (CVector*)pos);
        float dx = pos[0] - origin.x;
        float dy = pos[1] - origin.y;
        float len = sqrtf(dx * dx + dy * dy);
        if (len > 20.0f)
            dist += (float)((len - 20.0) * 0.20000000298023224);
        int type = ped->m_pedType;
        if (type > 6 && type < 0x11) {
            float f = (float)(dist * 0.5 - 2.0);
            dist = f > 0.0f ? f : 0.0f;
        }
        if (dist < best) {
            best = dist;
            bestPed = ped;
        }
    }
    return bestPed;
}

// draft: the player takes over a ped's group (the CODEPLR branch) or, when the ped is not one
// to take over, plays the short event branch. Callee roles are inferred from their use only.
void SetCJMood(short mood, int time, short a, short b, short c); // 0x4eed60
int Func_5701b0();                                     // 0x5701b0
float Func_56f540(unsigned short a0);                           // 0x56f540
void IncrementStat_572cd0(unsigned short stat, float v);                          // 0x572cd0
void DisplayStatUpdate(int how, unsigned stat, float value); // 0x572370
int SetEntityBlip(int type, int entity, int unused, int display, const char* unusedName); // 0x5a0b70
void ChangeBlipScale(int handle, int scale);                            // 0x5a0ea0
void ChangeBlipColour(unsigned handle, int colour);                       // 0x5a0c80
void Func_5a10a0(int handle, char on);                            // 0x5a10a0

// 0x629930
void CPlayerPed::Func_629930(CEntity* e) {
    CPed* ped = (CPed*)e;
    if (ped->m_nFourthPedFlags & 0x400) {
        this->Say(0x52, 0, 1.0f, 0, 0, 0);
        return;
    }
    if (ped->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(1000) != 0)
        return;
    if (ped->m_pedType != 8 && gCheatActive[76] == 0 && gCheatActive[77] == 0 && gCheatActive[78] == 0)
        return;
    if (gPedGroups[this->m_playerData->m_nPlayerGroup].membership.IsMember(ped))
        return;
    SetCJMood(-1, 10000, 1, -1, -1);
    this->Say(0x7f, 0, 1.0f, 1, 0, 0);
    int n = Func_5701b0();
    int cap = this->m_playerData->m_nScriptLimitToGangSize;
    if (n >= cap)
        n = cap;
    if (Func_56f540(0xb5) == 1.0f || Func_56f540(0xb5) == 2.0f)
        n = 0;
    if ((gCheatActive[76] == 0 && gCheatActive[77] == 0 && gCheatActive[78] == 0) ||
        gPedGroups[this->m_playerData->m_nPlayerGroup].membership.CountFollowers() > 6) {
        if (gPedGroups[this->m_playerData->m_nPlayerGroup].membership.CountFollowers() >= n ||
            gPedGroups[this->m_playerData->m_nPlayerGroup].membership.CountFollowers() >= n) {
            // the ped refuses
            ped->Say(0x7d, 0x9c4, 1.0f, 1, 0, 0);
            CEventDontJoinPlayerGroup refuse(this);
            ped->GetIntelligence()->GetEventGroup()->Add(&refuse, false);
            return;
        }
    }
    CPedGroup* oldGroup = FindPedGroupOf(ped);
    if (oldGroup)
        oldGroup->membership.Func_616d30(ped);
    CEventScriptCommand command(3, new CTaskComplexBeInGroup(((CPed*)FindPlayerPed(-1))->m_playerData->m_nPlayerGroup, 0), false);
    ped->GetIntelligence()->GetEventGroup()->Add(&command, false);
    gPedGroups[this->m_playerData->m_nPlayerGroup].membership.AddFollower(ped);
    gPedGroups[this->m_playerData->m_nPlayerGroup].Process();
    ped->Func_605100();
    CEventGroupEvent joined(this, new CEventNewGangMember((CEntity*)ped));
    gPedGroups[this->m_playerData->m_nPlayerGroup].intel.AddEvent(&joined);
    ped->m_nSecondPedFlags &= 0xffefffffu;
    IncrementStat_572cd0(0xee, 1.0f);
    DisplayStatUpdate(1, 0x150, 1.0f);
    int idx = gPedPool->GetIndex(ped);
    unsigned rgb = (((unsigned)gGangColR[1] << 24) | ((unsigned)gGangColG[1] << 16) | ((unsigned)gGangColB[1] << 8)) | 0xff;
    // the slot's flag byte: id in bits 0-6, free in bit 7 (struct PoolFlags)
    unsigned flagByte = (unsigned)gPedPool->flags[idx].id | ((unsigned)gPedPool->flags[idx].free << 7);
    int snd = SetEntityBlip(2, flagByte + idx * 0x100, rgb, 2, "CODEPLR");
    ChangeBlipScale(snd, 2);
    ChangeBlipColour(snd, rgb);
    Func_5a10a0(snd, 1);
    ped->m_nThirdPedFlags |= 0x2000;
    gPedGroups[this->m_playerData->m_nPlayerGroup].membership.m_separationRange = 120.0f;
    ped->Say(0x7e, 0x9c4, 1.0f, 1, 0, 0);
}

// draft: keeps the best candidate `other` for `self` (ecx): within maxDist, not blocked by the
// weapon test 0x628f80, scored by the heading difference to `angle`. Ghidra types param_2 as float;
// it is used as a pointer here. Scoring and the weight formula are reconstructed from the asm shape.
float gAngNorm_945afc = 140.0f; // 0x945afc
float GetATanOfXY(float x, float y);    // 0x54cbd0 (atan2-like)
bool Func_6283b0(CEntity* param_1, CEntity* param_2); // 0x6283b0

// 0x62a120
void CPed::Func_62a120(CEntity* other, CEntity** outIdx, float* outBest, float maxDist, float angle, int unused) { // ret 0x18: the caller pushes a sixth argument (0), never read
    (void)unused;
    CPed* self = this;
    float dx0 = 0.0f, dy0 = 0.0f;
    float* ps = this->m_matrix == 0 ? &self->m_placement.x : &this->m_matrix->pos.x;
    float* po = other->m_matrix == 0 ? &other->m_placement.x : &other->m_matrix->pos.x;
    dx0 = po[0] - ps[0];
    dy0 = po[1] - ps[1];
    float dist = sqrtf(dx0 * dx0 + dy0 * dy0);
    if (dist > maxDist)
        return;
    if (this->ShouldDropTarget(other,&this->m_weapons[this->m_currentWeaponSlot]))
        return;
    float heading = GetATanOfXY(dx0, dy0);
    float d = heading - angle;
    while (d > 3.1415927410125732)
        d -= 6.2831854820251465;
    while (d < -3.1415927410125732)
        d += 6.2831854820251465;
    d = d * 57.2957763671875;
    if (d < 0.0f)
        d = -d;
    float weight = 1.0f - d / gAngNorm_945afc;
    if (dist > 1.0f)
        weight = (1.0f / sqrtf(dist)) * weight;
    float score = ((CPlayerPed*)this)->FindTargetPriority((CPed*)other) * weight;
    if (*outBest < score && !Func_6283b0(self, other)) {
        *outBest = score;
        *outIdx = other;
    }
}

// 0x6283b0
bool Func_6283b0(CEntity* param_1, CEntity* param_2) {
    CEntity* iVar1;
    bool bVar2;
    CVector* puVar3;
    CColPoint local_48;
    CVector local_1c;
    CVector local_10;

    iVar1 = param_1;
    if ((param_1->m_typeStatus & 7) == 3) {
        ((CPed*)param_1)->GetBonePosition_600510(&local_10, 4, false);
        if ((((CPed*)iVar1)->m_nPedFlags & 0x4000000) != 0) {
            local_10.z = local_10.z + (float)0.3499999940395355;
        }
    } else {
        if (param_1->m_matrix == 0) {
            puVar3 = param_1->m_placement.GetPos();
        } else {
            puVar3 = &param_1->m_matrix->pos;
        }
        local_10.x = puVar3->x;
        local_10.y = puVar3->y;
        local_10.z = puVar3->z;
    }
    iVar1 = param_2;
    if ((param_2->m_typeStatus & 7) == 3) {
        ((CPed*)param_2)->GetBonePosition_600510(&local_1c, 4, false);
    } else {
        if (param_2->m_matrix == 0) {
            puVar3 = param_2->m_placement.GetPos();
        } else {
            puVar3 = &param_2->m_matrix->pos;
        }
        local_1c.x = puVar3->x;
        local_1c.y = puVar3->y;
        local_1c.z = puVar3->z;
    }
    bVar2 = ProcessLineOfSight(&local_10, &local_1c, &local_48, &param_1, true, false, false, true, false, false, false, true);
    if (!bVar2) {
        return false;
    }
    return param_1 != iVar1;
}


// 0x62a330
void CPed::Func_62a330(CEntity* other, CEntity** outIdx, float* outBest, float maxDist, float angle, char wantNegative) {
    CPed* self = this;
    float* ps = this->m_matrix == 0 ? &self->m_placement.x : &this->m_matrix->pos.x;
    float* po = other->m_matrix == 0 ? &other->m_placement.x : &other->m_matrix->pos.x;
    CSimpleTransform* camPlacement = &gCamera.m_placement;
    float* pc = gCamera.m_matrix == 0 ? &camPlacement->x : &gCamera.m_matrix->pos.x;
    float dx0 = po[0] - ps[0];
    float dy0 = po[1] - ps[1];
    float dz0 = po[2] - ps[2];
    float dist = sqrtf(dx0 * dx0 + dy0 * dy0 + dz0 * dz0);
    if (dist > maxDist)
        return;
    if (this->ShouldDropTarget(other, &this->m_weapons[(unsigned char)this->m_currentWeaponSlot]))
        return;
    float d = GetATanOfXY(po[0] - pc[0], po[1] - pc[1]) - angle;
    while (d > 3.1415927410125732)
        d -= 6.2831854820251465;
    while (d < -3.1415927410125732)
        d += 6.2831854820251465;
    float a = d < 0.0f ? -d : d;
    if (a >= 0.8726646304130554)
        return;
    float score;
    if (!wantNegative)
        score = d < 0.0f ? d : -100000.0f;
    else
        score = d > 0.0f ? -d : -100000.0f;
    if (*outBest < score) {
        *outBest = score;
        *outIdx = other;
    }
}

float GetRadianAngleBetweenPoints_54cae0(float x1, float y1, float x2, float y2); // 0x54cae0
float LimitAngle(float a);               // 0x54ca40
float g_945af8_627 = 90.0f; // 0x945af8
float g_945b00_627 = 3.0f; // 0x945b00
extern char g_9e2365; // 0x9e2365
void FindObjectsInRange_57dc80(CVector* c, float r, bool a2, short* count, short max, CEntity** out, bool a6, bool a7, bool a8, bool a9, bool a10); // 0x57dc80

// 0x62b200
// The target acquisition of the player ped: keeps the held target while in range, else picks the best candidate
// (breakable glass for weapon 0x29, then the ped, object and (coop) vehicle pools) and registers it in field_71c.
bool CPed::AcquireTarget() {
    CPed* p = this;
    CPed* self = p;
    unsigned weapon = (unsigned int)self->m_weapons[self->m_currentWeaponSlot].type;
    CWeaponInfo* wp = GetWeaponInfo_7771e0((int)weapon, this->GetCurrentWeaponSkill());
    float range = wp->m_fTargetRange;
    CEntity** slot = &self->m_pTargetedObject;
    if (*slot != 0) {
        CEntity* target = *slot;
        float dx = PLACEABLE_POS(target)->x - PLACEABLE_POS(this)->x;
        float dy = PLACEABLE_POS(target)->y - PLACEABLE_POS(this)->y;
        float dist = sqrtf(dx * dx + dy * dy);
        if (dist <= wp->m_fTargetRange * Func_76de70(target, p))
            return true;
        target->CleanUpOldReference(slot);
        *slot = 0;
        return false;
    }
    CVector probe, dv;
    float ox, oy;
    float best = -10000.0f;
    CEntity* chosen = 0;
    float heading = GetATanOfXY(self->m_matrix->up.x, self->m_matrix->up.y);
    CPad* pad; // sic: the original calls through a null pad for a non-player ped
    if (self->m_pedType == 0)
        pad = CPad::GetPad(0);
    else if (self->m_pedType == 1)
        pad = CPad::GetPad(1);
    else
        pad = 0;
    float a = (float)fabs((double)pad->Func_550650());
    if (a > 60.0 || (a = (float)fabs((double)pad->Func_550700())) > 60.0) {
        float t = GetRadianAngleBetweenPoints_54cae0(0.0f, 0.0f, (float)-pad->Func_550650(), (float)pad->Func_550700()) - gCamera.field_150;
        heading = LimitAngle((float)(t + 1.5707963705062866));
    }
    if (self->m_weapons[self->m_currentWeaponSlot].type == 0x29) {
        CMatrix* m = self->m_matrix;
        float h2 = m ? atan2(-m->up.x, m->up.y) : self->m_placement.heading;
        float bestD = 3.1415927410125732f;
        CVector off;
        off.x = m->up.x * 8.0;
        off.y = m->up.y * 8.0;
        off.z = m->up.z * 8.0;
        CVector* pp = PLACEABLE_POS(this);
        float py = pp->y + off.y;
        float pz = pp->z + off.z;
        probe.x = pp->x + off.x;
        probe.y = py;
        probe.z = pz;
        CEntity* list[16];
        short count;
        CEntity* bestC = 0;
        FindObjectsInRange_57dc80(&probe, 8.0f, false, &count, 15, list, true, false, false, false, false);
        for (int i = 0; i < count; i++) {
            if (IsGlassBreakable(list[i]) && (unsigned char)Func_4a3410(list[i]) < 0xff) {
                CEntity* e = list[i];
                CVector* ep = PLACEABLE_POS(e);
                CVector* me = this->GetPosition();
                CVector d;
                d.x = ep->x - me->x;
                d.y = ep->y - me->y;
                d.z = ep->z - me->z;
                float s2 = d.x * d.x + d.y * d.y + d.z * d.z;
                if (s2 < range * range) {
                    float ang = atan2(-d.x, d.y) - h2;
                    if (ang < -3.1415927410125732)
                        ang += 6.2831854820251465;
                    else if (ang > 3.1415927410125732)
                        ang -= 6.2831854820251465;
                    if (bestD > ang || bestC == 0) {
                        bestD = ang;
                        bestC = e;
                    }
                }
            }
        }
        if (bestC != 0 && !Func_6283b0(this, bestC)) {
            CEntity** s = &self->m_pTargetedObject;
            if (*s != 0)
                (*s)->CleanUpOldReference(s);
            *s = bestC;
            bestC->RegisterReference(s);
            self->m_playerData->m_bDontAllowWeaponChange = 1;
            return true;
        }
    }
    // the ped pool
    {
        ObjectPool<CPed>* pool = gPedPool;
        int i = pool->size;
        if (i != 0) {
            do {
                i--;
                if (pool->flags[i].free)
                    continue;
                CPed* o = ((CPed*)(&pool->objects[i]));
                if (o == 0 || o == this)
                    continue;
                if (o->m_pedState == 0x36 || o->m_pedState == 0x37)
                    continue;
                if (o->m_nPedFlags & 0x100) {
                    CVehicle* v = o->m_pVehicle;
                    if (v == 0)
                        continue;
                    if (v->m_nVehicleType != 9 && !(v->m_vehicleLowerFlagBytes[1] & 4))
                        continue;
                }
                if (o->m_nSecondPedFlags & 0x10000000)
                    continue;
                if ((o->m_pedType == 0 || o->m_pedType == 1) && g_9e2365 != 0)
                    continue;
                if (PedsInSameGroup(o, this))
                    continue;
                CVector* ay = PLACEABLE_POS(o);
                CVector* ax = PLACEABLE_POS(o);
                CVector* p1 = this->GetPosition();
                float dy = ay->y - this->GetPosition()->y;
                float dx = ax->x - p1->x;
                float d = GetATanOfXY(dx, dy) - heading;
                while (d > 3.1415927410125732)
                    d -= 6.2831854820251465;
                while (d < -3.1415927410125732)
                    d += 6.2831854820251465;
                float ad = d < 0.0f ? -d : d;
                if (ad >= gAngNorm_945afc * 0.008726646192371845)
                    continue;
                CVector fwd = self->m_matrix->up;
                fwd.Normalise();
                float kx = fwd.x * g_945b00_627;
                float ky = fwd.y * g_945b00_627;
                CVector* sp = this->GetPosition();
                ox = sp->x - kx;
                oy = sp->y - ky;
                CVector* op2 = PLACEABLE_POS(o);
                d = GetATanOfXY(op2->x - ox, op2->y - oy) - heading;
                while (d > 3.1415927410125732)
                    d -= 6.2831854820251465;
                while (d < -3.1415927410125732)
                    d += 6.2831854820251465;
                ad = d < 0.0f ? -d : d;
                if (ad >= g_945af8_627 * 0.008726646192371845)
                    continue;
                CVector* cp = PLACEABLE_POS(o);
                CVector* tp = this->GetPosition();
                dv.x = cp->x - tp->x;
                dv.y = cp->y - tp->y;
                dv.z = cp->z - tp->z;
                float lim = Func_76de70(o, this) * wp->m_fTargetRange;
                if (lim > dv.Magnitude())
                    this->Func_62a120(o, &chosen, &best, lim, heading, 0);
            } while (i != 0);
        }
    }
    // the object pool
    {
        ObjectPool<CCutsceneObject>* pool = gObjectPool;
        int i = pool->size;
        if (i != 0) {
            do {
                i--;
                if (pool->flags[i].free)
                    continue;
                CCutsceneObject* o = &pool->objects[i];
                if (o == 0)
                    continue;
                if (!((CObject*)o)->CanBeTargetted())
                    continue;
                if (o->m_objectFlags & 0x40)
                    continue;
                if (o->m_rwObject == 0)
                    continue;
                CVector* op = PLACEABLE_POS(o);
                if (((CPlayerPed*)this)->CanIKReachThisTarget(*op, &self->m_weapons[self->m_currentWeaponSlot], 1))
                    this->Func_62a120(o, &chosen, &best, wp->m_fTargetRange, heading, 1);
            } while (i != 0);
        }
    }
    if (CGameLogic_IsCoopGameGoingOn() & 0xff) {
        ObjectPool<CVehiclePoolSlot>* pool = gVehiclePool;
        int i = pool->size;
        if (i != 0) {
            do {
                i--;
                if (pool->flags[i].free)
                    continue;
                CVehiclePoolSlot* o = &pool->objects[i];
                if (o == 0)
                    continue;
                if (o->m_physicalFlags & 0x20000000)
                    continue;
                if (o->m_nVehicleSubType == 10)
                    continue;
                CVector* op = PLACEABLE_POS(o);
                if (((CPlayerPed*)this)->CanIKReachThisTarget(*op, &self->m_weapons[self->m_currentWeaponSlot], 1))
                    this->Func_62a120(o, &chosen, &best, wp->m_fTargetRange, heading, 1);
            } while (i != 0);
        }
    }
    if (chosen == 0)
        return false;
    CEntity** s2 = &self->m_pTargetedObject;
    if ((chosen->m_typeStatus & 7) == 3) {
        if (*s2 != 0)
            (*s2)->CleanUpOldReference(s2);
        *s2 = chosen;
        chosen->RegisterReference(s2);
        self->m_playerData->m_bDontAllowWeaponChange = 1;
        return true;
    }
    if (*s2 != 0)
        (*s2)->CleanUpOldReference(s2);
    *s2 = chosen;
    chosen->RegisterReference(s2);
    self->m_playerData->m_bDontAllowWeaponChange = 1;
    return true;
}

// 0x62bc00
void CPed::SwitchTarget(CEntity* target, int wantNegative) {
    CPed* self = this;
    int weaponType = self->m_weapons[self->m_currentWeaponSlot].type;
    unsigned char skill = self->GetCurrentWeaponSkill();
    CWeaponInfo* weaponInfo = GetWeaponInfo_7771e0(weaponType, skill);
    float bestScore = -10000.0f;
    CEntity* chosen = 0;

    // The original also evaluates this angle and discards it before choosing the camera-relative heading.
    GetATanOfXY(self->m_matrix->up.x, self->m_matrix->up.y);
    float heading;
    if (target) {
        CVector* targetPos = target->m_matrix ? &target->m_matrix->pos : (CVector*)&target->m_placement;
        CVector* cameraPos = gCamera.m_matrix ? &gCamera.m_matrix->pos : (CVector*)&gCamera.m_placement;
        heading = GetATanOfXY(targetPos->x - cameraPos->x, targetPos->y - cameraPos->y);
    } else {
        heading = GetATanOfXY(gCamera.field_974.up.x, gCamera.field_974.up.y);
    }

    // The ped pool is traversed from the last slot down, as in the original.
    ObjectPool<CPed>* peds = gPedPool;
    for (int i = peds->size - 1; i >= 0; --i) {
        if (peds->flags[i].free)
            continue;
        CPed* other = (CPed*)&peds->objects[i];
        if (!other || other == self || other == target)
            continue;
        if (other->m_pedState == 54 || other->m_pedState == 55)
            continue;
        if (other->m_nPedFlags & 0x100) {
            CVehicle* vehicle = other->m_pVehicle;
            if (!vehicle)
                continue;
            if (vehicle->m_nVehicleType != 9 && !(vehicle->m_vehicleLowerFlagBytes[1] & 4))
                continue;
        }
        if (other->m_nSecondPedFlags & 0x10000000)
            continue;
        if (PedsInSameGroup(other, self))
            continue;
        if ((other->m_pedType == 0 || other->m_pedType == 1) && g_9e2365)
            continue;
        if (Func_6283b0(self, other))
            continue;
        CVector point = other->m_matrix ? other->m_matrix->pos : *other->m_placement.GetPos();
        CWeapon* currentWeapon = &self->m_weapons[self->m_currentWeaponSlot];
        if (!((CPlayerPed*)self)->CanIKReachThisTarget(point, currentWeapon, 1))
            continue;
        float range = weaponInfo->m_fTargetRange * Func_76de70(other, self);
        self->Func_62a330(other, &chosen, &bestScore, range, heading, (char)wantNegative);
    }

    // The object pool contains the full object subclasses in 0x19c-byte slots.
    ObjectPool<CCutsceneObject>* objects = gObjectPool;
    for (int i = objects->size - 1; i >= 0; --i) {
        if (objects->flags[i].free)
            continue;
        CObject* object = (CObject*)&objects->objects[i];
        if (!object || !object->CanBeTargetted() || (object->m_objectFlags & 0x40) || !object->m_rwObject)
            continue;
        CVector point = object->m_matrix ? object->m_matrix->pos : *object->m_placement.GetPos();
        CWeapon* currentWeapon = &self->m_weapons[self->m_currentWeaponSlot];
        if (!((CPlayerPed*)self)->CanIKReachThisTarget(point, currentWeapon, 1))
            continue;
        float range = weaponInfo->m_fTargetRange * Func_76de70(object, self);
        self->Func_62a330(object, &chosen, &bestScore, range, heading, (char)wantNegative);
    }

    // Vehicles are candidates only in cooperative play.
    if (CGameLogic_IsCoopGameGoingOn() & 0xff) {
        ObjectPool<CVehiclePoolSlot>* vehicles = gVehiclePool;
        for (int i = vehicles->size - 1; i >= 0; --i) {
            if (vehicles->flags[i].free)
                continue;
            CVehicle* vehicle = (CVehicle*)&vehicles->objects[i];
            if (!vehicle || (vehicle->m_physicalFlags & 0x20000000) || vehicle->m_nVehicleSubType == 10)
                continue;
            CVector point = vehicle->m_matrix ? vehicle->m_matrix->pos : *vehicle->m_placement.GetPos();
            CWeapon* currentWeapon = &self->m_weapons[self->m_currentWeaponSlot];
            if (!((CPlayerPed*)self)->CanIKReachThisTarget(point, currentWeapon, 1))
                continue;
            float range = weaponInfo->m_fTargetRange * Func_76de70(vehicle, self);
            self->Func_62a330(vehicle, &chosen, &bestScore, range, heading, (char)wantNegative);
        }
    }

    if (!chosen)
        return;

    // A selected ped receives a gun-aimed event when this weapon has a fire type.
    if ((chosen->m_typeStatus & 7) == 3) {
        int currentWeaponType = self->m_weapons[self->m_currentWeaponSlot].type;
        CWeaponInfo* firingInfo = GetWeaponInfo_7771e0(currentWeaponType, 1);
        if (firingInfo->fireType != 0) {
            CPed* chosenPed = (CPed*)chosen;
            CPedGroup* group = FindPedGroupOf(chosenPed);
            if (group) {
                if (!PedsInSameGroup(chosenPed, self)) {
                    CEventGunAimedAt* aimed = new CEventGunAimedAt(self);
                    CEventGroupEvent grouped(chosenPed, aimed);
                    group->intel.AddEvent(&grouped);
                }
            } else {
                CEventGunAimedAt aimed(self);
                chosenPed->GetIntelligence()->GetEventGroup()->Add(&aimed, false);
            }
        }
    }

    CEntity** slot = &self->m_pTargetedObject;
    if (*slot)
        (*slot)->CleanUpOldReference(slot);
    *slot = chosen;
    chosen->RegisterReference(slot);
    self->m_playerData->m_bDontAllowWeaponChange = 1;
}

// The random range 0x62e760 / 0x631af0 (Entity/Ped/PedPopulation.cpp) loads from memory: named constants defined outside that
// unit. Owner inferred from the .rdata position (after this unit's data, before Entity/Ped/PedPopulation.cpp's), not proven.
extern const int g_8b7348_62d = 1; // 0x8b7348
extern const int g_8b734c_62d = 5; // 0x8b734c
