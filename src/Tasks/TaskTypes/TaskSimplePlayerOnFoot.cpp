// 0x6b23a0-0x6b260a: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Crime.h"
#include "Clock.h"
#include "Task.h"
#include "IkMgr.h"
#include "SurfaceInfos.h"
#include "Camera.h"
#include "Weapon.h"
#include "Pad.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "events/EventClasses.h"
#include "PlayerPed.h"
#include "PedIntelligence.h"
#include "tasks/TaskPlaceholders.h"
#include "Event.h"
#include "DamageCalc.h"
#include <new>
#include "TaskManager.h"
#include "EventGroup.h"
#include "PedGroup.h"
#include <math.h>
#include "Timer.h"
#include "AnimBlock.h"
#include "Physical.h"
#include "PlayerInfo.h"
#include "AnimBlendAssocGroup.h"
#include "AnimBlendHierarchy.h"
#include "DataGlobals.h"
#include "AEAudioGameState.h"
#include "Vector2D.h"
#include "GameLogic.h"
#include "GameFlags.h"
#include "WeaponEffects.h"
#include "AnimBlendAggregate.h"
#include "FirstAnimAssociation.h"
#include "Maths.h"
#include "Stats.h"
#include "Streaming.h"

float gDuckExitMoveBlendDelta = 4.0f;                                                            // 0x94928c duck-to-walk/run blend delta name from use: the blend delta of the move anims started when leaving duck
int gLastIdleAnim = -1; // 0x949288 the last idle anim
// ---- for 0x6b2610 (the player's weapon handling on foot)
float gExtinguisherAimAngle = -0.34906587f; // 0x94d9b8
// the walk control from the stick (move blend, heading from the camera), sprint/jump states

// 0x6b23a0
CTaskSimplePlayerOnFoot::CTaskSimplePlayerOnFoot() {
    m_PlayerIdlesAnimBlockId = CAnimManager::GetAnimationBlockIndex("playidles");
    field_14 = 0.0f;
    m_FrameCounter = CTimer::m_FrameCounter;
    field_10 = 0;
    m_LookingAtEntity = 0;
}

// 0x6b2410
int CTaskSimplePlayerOnFoot::GetTaskType() { return 0; }

// 0x6b2430
bool CTaskSimplePlayerOnFoot::MakeAbortable(CPed* ped, int priority, CEvent* event) {
    bool canAbort = false;
    if (priority == 2) {
        ped->m_playerData->m_fMoveBlendRatio = 0.0f;
        CAnimManager::BlendAnimation(ped->m_rwObject, ped->m_animGroup, 3, 1000.0f);
        canAbort = true;
    } else if (priority == 1) {
        if (ped->GetIntelligence()->GetTaskSecondaryAttack()) {
            if (event && event->GetEventPriority() < 0x3d) {
                canAbort = false;
            } else if (event && event->GetEventType() == 9) {
                if (ped->GetIntelligence()->GetTaskSecondaryAttack()->GetTaskType() == 0x3fa || ((CEventDamage*)event)->m_bFallDown)
                    ped->GetIntelligence()->GetTaskSecondaryAttack()->MakeAbortable(ped, 1, event);
                canAbort = true;
            } else if (ped->GetIntelligence()->GetTaskSecondaryAttack()) {
                canAbort = ped->GetIntelligence()->GetTaskSecondaryAttack()->MakeAbortable(ped, 1, event);
            } else {
                canAbort = true;
            }
        } else {
            canAbort = true;
        }
    }

    // Damage and water events can clear weapon targeting after a successful abort.
    if (canAbort == true &&
        (ped->m_pTargetedObject || (ped->m_playerData->m_nPlayerFlags & 8) || gCamera.Using1stPersonWeaponMode()) &&
        event && (event->GetEventType() == 9 || event->GetEventType() == 0x42)) {
        CEventDamage* damage = (CEventDamage*)event;
        if (event->GetEventType() != 9 || (damage->response.field_8 && damage->m_bAddToEventGroup) ||
            (!ped->m_attachedTo && (damage->m_bFallDown || (damage->m_weaponType > 0x2f && damage->m_weaponType != 0x34)))) {
            gCamera.ClearPlayerWeaponMode();
            CWeaponEffects::ClearCrossHair(ped->m_pedType);
            if (ped->m_pTargetedObject)
                ped->m_pTargetedObject->CleanUpOldReference((CEntity**)&ped->m_pTargetedObject);
            ped->m_pTargetedObject = 0;
        }
    }
    return canAbort;
}

static inline CVector* PosOf_6b26(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }

// In the final look test MSVC reuses each matrix register for its position.
// Sharing the local preserves both add/jump paths and the jump table offset.
static inline CVector* LookPos_6b26(CEntity* e) {
    union { CMatrixLink* matrix; CVector* pos; } p;
    p.matrix = e->m_matrix;
    p.pos = p.matrix ? &p.matrix->pos : e->m_placement.GetPos();
    return p.pos;
}

// The inline flag test keeps the original shift and low-bit test.
static inline bool WeaponFlag(const CWeaponInfo* info, int bit) {
    return (info->flags >> bit) & 1;
}

static inline bool WeaponFlagTask(const CTaskSimpleUseGun* t, int bit) {
    return (t->weapon_info->flags >> bit) & 1;
}

// the player's weapon on foot: aiming, melee and fire tasks, the aim camera, looking at the target
// 0x6b2610
void CTaskSimplePlayerOnFoot::ProcessPlayerWeapon(CPed* p) {
    static bool FORCE_CROUCH_RELOAD_ANIMS = true; // 0x949286
    CTask* secondary;
    // The in-argument assignments here keep MSVC's scratch register choices.
    // In particular, the constructors must read the target after allocation.
    CEntity* target;
    CPed* ped = p;
    CPad* pad = ped->GetPad();
    CWeapon* active = &ped->GetActiveWeapon();
    int weaponType = active->type;
    CWeaponInfo* info = GetWeaponInfo(weaponType, ped->GetCurrentWeaponSkill());
    CPlayerPedData* data = ped->m_playerData;
    if ((data->m_nPlayerFlags & 4) && !ped->m_pTargetedObject) {
        gCamera.ClearPlayerWeaponMode();
        int type = ped->m_pedType;
        CWeaponEffects::ClearCrossHair(type);
    }
    ped->m_nWeaponAccuracy = ((unsigned char)info->flags & 1) ? 95 : 100;
    if (pad->WeaponJustDown(ped) && (ped->m_pTargetedObject || (gUseMouse3rdPerson && ((CPlayerPed*)ped)->m_p3rdPersonMouseTarget)))
        ((CPlayerPed*)ped)->PlayerHasJustAttackedSomeone();
    // Naming this test and the camera vector z below keeps the x87 operand order.
    bool canAim = !ped->m_pFire && WeaponFlag(info, 2);
    if (canAim) {
        unsigned frame; // Keep the frame read inside the short-circuit test for register allocation.
        if (pad->GetEnterTargeting() || gCamera.m_bFirstPersonExitedForTargeting || (pad->GetTarget() && (frame = m_FrameCounter) < CTimer::m_FrameCounter - 1)) {
            int t = ped->GetActiveWeapon().type;
            if (t == 0x23)
                gCamera.SetNewPlayerWeaponMode(8, 0, 0);
            else if (t == 0x24) {
                data = ped->m_playerData;
                data->m_nFireHSMissilePressedTime = gTimeMs;
                data->m_LastHSMissileTarget = 0;
                gCamera.SetNewPlayerWeaponMode(0x33, 0, 0);
            } else if (t == 0x22)
                gCamera.SetNewPlayerWeaponMode(7, 0, 0);
            else if (t == 0x2b)
                gCamera.SetNewPlayerWeaponMode(0x2e, 0, 0);
            else
                gCamera.SetNewPlayerWeaponMode(0x22, 0, 0);
            ped->SetPedState(0xc);
            return;
        }
        if (!gCamera.Using1stPersonWeaponMode()) {
            int t = ped->GetActiveWeapon().type;
            if (t == 0x23 || t == 0x24 || t == 0x22 || t == 0x2b) {
                if (ped->GetIntelligence()->GetTaskUseGun())
                    ((CTaskSimpleUseGun*)ped->GetIntelligence()->GetTaskUseGun())->PlayerPassiveControlGun();
                ped->m_playerData->m_nPlayerFlags &= ~4;
                return;
            }
        }
    } else if (!pad->GetTarget() && ped->GetActiveWeapon().type == 0x24) {
        data = ped->m_playerData;
        data->m_nFireHSMissilePressedTime = 0;
        data->m_LastHSMissileTarget = 0;
    }

    if (info->fireType == 0) {
        // melee
        char mode = 0;
        CEntity* tgt = 0;
        bool b8 = false;
        CAnimBlendAssociation* assoc;
        if (!ped->m_pTargetedObject && !pad->GetTarget() && !ped->GetIntelligence()->m_TaskMgr.GetTaskSecondary(0)) {
            if (pad->MeleeAttackJustDown(0))
                mode = 0xb;
            assoc = GetAssociation(ped->m_rwObject, 0x15b);
            if (assoc)
                assoc->blendAmount = -2.0f;
        } else {
            if (ped->m_pTargetedObject && ped->m_pTargetedObject->m_type == 3)
                tgt = ped->m_pTargetedObject;
            if (!ped->m_pTargetedObject && gUseMouse3rdPerson && ((CPlayerPed*)ped)->m_p3rdPersonMouseTarget)
                tgt = ((CPlayerPed*)ped)->m_p3rdPersonMouseTarget;
            // Preserve the two animation block reads and MSVC register choices.
            CAnimBlock* block;
            RwObject* clump;
            int index;
            if (tgt && pad->GetTarget() &&
                (data = ped->m_playerData)->m_fMoveBlendRatio < (double)1.9f && ped->m_nMoveState != 7 &&
                !ped->GetIntelligence()->m_TaskMgr.GetTaskSecondary(0) && info->animGroup &&
                gAnimAssocGroups[index = info->animGroup].block &&
                (block = gAnimAssocGroups[info->animGroup].block)->isLoaded &&
                ped->GetIntelligence()->TestForStealthKill(tgt, 0)) {
                if (ped->m_nPedFlags & 0x4000000) {
                    // Both calls in this unit test AL even though the callee returns a full int.
                    if (ped->GetIntelligence()->GetTaskDuck(1) && (unsigned char)((CTaskSimpleDuck*)ped->GetIntelligence()->GetTaskDuck(1))->IsTaskInUseByOtherTasks())
                        assoc = (CAnimBlendAssociation*)GetAnimHierarchy(clump = ped->m_rwObject);
                    else
                        assoc = CAnimManager::BlendAnimation(ped->m_rwObject, index = info->animGroup, 0x15b, 8.0f);
                } else {
                    // Naming the group keeps the standing and crouched calls separate in MSVC.
                    int group = info->animGroup;
                    assoc = CAnimManager::BlendAnimation(ped->m_rwObject, group, 0x15b, 8.0f);
                }
            } else {
                assoc = GetAssociation(ped->m_rwObject, 0x15b);
                if (assoc)
                    assoc->blendAmount = -2.0f;
            }
            if (ped->m_pTargetedObject || pad->GetTarget())
                b8 = true;
            {
                char c = pad->MeleeAttackJustDown(b8);
                if (c && assoc) {
                    float blend = assoc->blendAmount;
                    if (blend > 0.5f && tgt && ped->GetIntelligence()->TestForStealthKill(tgt, 1)) {
                        mode = 0x13;
                        goto melee_task;
                    }
                }
                if (c == 1) {
                    mode = 0xb;
                } else if (c == 4) {
                    mode = 0xc;
                } else if (c == 3) {
                    mode = 2;
                } else {
                    if (pad->GetMeleeAttack(0) && ped->GetActiveWeapon().type == 9 && ped->GetIntelligence()->m_TaskMgr.GetTaskSecondary(0))
                        mode = 0xb;
                    else
                        goto melee_idle;
                }
                // The heavy weapon check is a separate statement after the button chain, as in the original.
                // MSVC threads it back into the c == 4 arm, but the
                // index calculation of the chainsaw test above comes first in the IL, which decides
                // the scratch registers of both.
                if (mode == 0xc) {
                    active = &ped->GetActiveWeapon();
                    weaponType = active->GetWeaponType();
                    // Keep the shift separate so MSVC tests AL.
                    unsigned flags = GetWeaponInfo(weaponType, 1)->flags >> 9;
                    if (flags & 1)
                        mode = 0xb;
                }
            }
        }
        if (!mode)
            goto melee_idle;
    melee_task:
        if (mode == 0x13) {
            // the stealth kill
            CTask* task = new CTaskSimpleStealthKill(1, tgt, info->GetStealthAnimGroup());
            ped->GetIntelligence()->m_TaskMgr.SetTask(task, 3, 0);
            active = &ped->GetActiveWeapon();
            weaponType = active->GetWeaponType();
            CDamageCalc calc(ped, 0.0f, weaponType, 3, false);
            CEventDamage ev(ped, gTimeMs, ped->GetActiveWeapon().GetWeaponType(), 3, 0, false, (((CPed*)tgt)->m_nPedFlags & 0x100) != 0);
            if (ev.AffectsPed(tgt)) {
                calc.ComputeDamageResponse(tgt, &ev.response, false);
                ((CPed*)tgt)->GetIntelligence()->GetEventGroup()->Add(&ev, 0);
                ReportCrime(0x12, tgt, ped);
                ped->m_weaponAudio.AddAudioEvent(0x9c);
            }
            ped->ClearWeaponTarget();
            goto tail;
        }
        if (!ped->GetIntelligence()->m_TaskMgr.GetTaskSecondary(0)) {
            secondary = new CTaskSimpleFight(ped->m_pTargetedObject, mode, 2000);
            goto install;
        } else if (ped->GetIntelligence()->GetTaskFighting()) {
            ((CTaskSimpleFight*)ped->GetIntelligence()->m_TaskMgr.GetTaskSecondary(0))->ControlFight(target = ped->m_pTargetedObject, mode);
        }
        goto tail;
    melee_idle:
        if (ped->GetIntelligence()->GetTaskFighting()) {
            CTask* t = ped->GetIntelligence()->m_TaskMgr.GetTaskSecondary(0);
            if (ped->m_nMoveState == 1 && pad->GetSprint())
                ((CTaskSimpleFight*)t)->ControlFight(ped->GetWeaponLockOnTarget(), 0xf);
            else {
                if ((char)ped->GetPlayerData()->m_nChosenWeapon != ped->m_currentWeaponSlot)
                    ((CTaskSimpleFight*)t)->ControlFight(ped->GetWeaponLockOnTarget(), 1);
                else
                    ((CTaskSimpleFight*)t)->ControlFight(ped->GetWeaponLockOnTarget(), 0);
            }
        }
        goto tail;
    }
    if (info->fireType == 5) {
        if (pad->WeaponJustDown(0)) {
            CWeapon* cw = &ped->GetActiveWeapon();
            if (cw->type != 0x28) {
                if ((unsigned)(cw->type - 0x2c) <= 1 && !ped->GetIntelligence()->m_TaskMgr.primary[3]) {
                    CTask* task = new CTaskComplexUseGoggles();
                    ped->GetIntelligence()->m_TaskMgr.SetTask(task, 3, 0);
                    ped->GetPlayerData()->m_bDontAllowWeaponChange = 1;
                }
            } else {
                cw->Fire(ped, PosOf_6b26(ped), PosOf_6b26(ped), 0, 0, 0);
            }
        }
        goto tail;
    }
    if (pad->GetWeapon(ped)) {
        if (ped->m_nMoveState == 7)
            goto tail;
        data = ped->m_playerData;
        if ((char)data->m_nChosenWeapon != ped->m_currentWeaponSlot)
            goto tail;
        switch (info->fireType) {
            case 1:
            case 3: {
                char how = 2;
                if (CTaskSimpleUseGun::RequirePistolWhip(ped, target = ped->m_pTargetedObject)) {
                    how = 5;
                } else if (ped->GetActiveWeapon().state == 2) {
                    if (!pad->GetTarget() && !ped->m_pTargetedObject && !((data = ped->m_playerData)->m_nPlayerFlags & 8))
                        goto tail;
                    how = 1;
                }
                if (!ped->GetIntelligence()->m_TaskMgr.GetTaskSecondary(0)) {
                    CTask* task = new CTaskSimpleUseGun(target = ped->m_pTargetedObject, CVector(0, 0, 0), how, 1, 0);
                    ped->GetIntelligence()->m_TaskMgr.SetTaskSecondary(task, 0);
                    ped->m_playerData->m_fAttackButtonCounter = 0.0f;
                } else if (ped->GetIntelligence()->m_TaskMgr.GetTaskSecondary(0)->GetTaskType() != 0x3f9) {
                    ped->GetIntelligence()->m_TaskMgr.GetTaskSecondary(0)->MakeAbortable(ped, 1, 0);
                } else if (ped->GetIntelligence()->GetTaskUseGun()) {
                    ((CTaskSimpleUseGun*)ped->GetIntelligence()->m_TaskMgr.GetTaskSecondary(0))->ControlGun(ped, target = ped->m_pTargetedObject, how);
                }
                if (!pad->GetTarget()) {
                    if (ped->GetActiveWeapon().type == 0x2a)
                        ped->GetPlayerData()->m_fLookPitch = -gExtinguisherAimAngle;
                    else
                        ped->GetPlayerData()->m_fLookPitch = 0.0f;
                }
                break;
            }
            case 2: {
                if (ped->GetActiveWeapon().type == 0x23 || ped->GetActiveWeapon().type == 0x24) {
                    char how = 2;
                    if (ped->GetActiveWeapon().GetWeaponState() == 2)
                        how = 1;
                    if (!ped->GetIntelligence()->m_TaskMgr.GetTaskSecondary(0)) {
                        CTask* task = new CTaskSimpleUseGun(target = ped->m_pTargetedObject, CVector(0, 0, 0), how, 1, 0);
                        ped->GetIntelligence()->m_TaskMgr.SetTaskSecondary(task, 0);
                    } else if (ped->GetIntelligence()->m_TaskMgr.GetTaskSecondary(0)->GetTaskType() != 0x3f9) {
                        ped->GetIntelligence()->m_TaskMgr.GetTaskSecondary(0)->MakeAbortable(ped, 1, 0);
                    } else if (ped->GetIntelligence()->GetTaskUseGun()) {
                        ((CTaskSimpleUseGun*)ped->GetIntelligence()->m_TaskMgr.GetTaskSecondary(0))->ControlGun(ped, target = ped->m_pTargetedObject, how);
                    }
                    break;
                }
                if (!ped->GetIntelligence()->m_TaskMgr.GetTaskSecondary(0) && pad->WeaponJustDown(ped)) {
                    secondary = new CTaskSimpleThrowProjectile((CEntity*)0, CVector(0, 0, 0));
                    goto install;
                }
                if (ped->GetIntelligence()->m_TaskMgr.GetTaskSecondary(0) && ped->GetIntelligence()->m_TaskMgr.GetTaskSecondary(0)->GetTaskType() != 0x3fa) {
                    ped->GetIntelligence()->m_TaskMgr.GetTaskSecondary(0)->MakeAbortable(ped, 1, 0);
                    break;
                }
                if (ped->GetIntelligence()->GetTaskThrow()) {
                    CTask* t = ped->GetIntelligence()->m_TaskMgr.GetTaskSecondary(0);
                    ((CTaskSimpleThrowProjectile*)t)->ControlThrow(pad->WeaponJustDown(ped), 0, 0);
                }
                break;
            }
            case 4:
                if (gCamera.m_cams[gCamera.m_nActiveCam].GetMode() == 0x2e && gTimeMs > (unsigned)ped->GetActiveWeapon().field_10) {
                    CVector v;
                    v.x = 0.0f;
                    v.y = 0.0f;
                    v.z = 0.6f;
                    CVector out;
                    CMatrix* mat = ped->m_matrix;
                    v = *MultiplyMatrixWithVector(&out, mat, &v);
                    ped->GetActiveWeapon().Fire(ped, &v, 0, 0, 0, 0);
                }
                break;
        }
    } else if (ped->GetIntelligence()->GetTaskThrow()) {
        ((CTaskSimpleThrowProjectile*)ped->GetIntelligence()->m_TaskMgr.GetTaskSecondary(0))->ControlThrow(1, 0, 0);
    }
    goto tail;
install:
    // The fight and throw paths share this call in the original.
    ped->GetIntelligence()->m_TaskMgr.SetTaskSecondary(secondary, 0);
tail:
    // the reload / crouch anim
    if (ped->GetActiveWeapon().state == 2 && WeaponFlag(info, 12)) {
        if (ped->GetIntelligence()->GetTaskUseGun()) {
            ((CTaskSimpleUseGun*)ped->GetIntelligence()->m_TaskMgr.GetTaskSecondary(0))->ControlGun(ped, target = ped->m_pTargetedObject, 4);
        } else if (ped->m_nPedFlags & 0x4000000) {
            if (info->GetCrouchReloadAnimationID() && FORCE_CROUCH_RELOAD_ANIMS && ped->GetIntelligence()->GetTaskDuck(1) && !(unsigned char)((CTaskSimpleDuck*)ped->GetIntelligence()->GetTaskDuck(1))->IsTaskInUseByOtherTasks() && !GetAssociation(ped->m_rwObject, info->GetCrouchReloadAnimationID())) {
                int group = info->animGroup;
                CAnimManager::BlendAnimation(ped->m_rwObject, group, info->GetCrouchReloadAnimationID(), 4.0f);
            }
        } else {
            int id = WeaponFlag(info, 12) ? 0xe2 : 0;
            if (!GetAssociation(ped->m_rwObject, id)) {
                int anim = WeaponFlag(info, 12) ? 0xe2 : 0;
                int group = info->animGroup;
                CAnimManager::BlendAnimation(ped->m_rwObject, group, anim, 4.0f);
            }
        }
    }
    // Keep this read separate from the flag test after Using1stPersonWeaponMode.
    CPlayerPedData* aimData;
    if (pad->GetTarget() && (char)(aimData = ped->m_playerData)->m_nChosenWeapon == ped->m_currentWeaponSlot && (ped->m_nMoveState != 7 || info->fireType == 0) && !gCamera.Using1stPersonWeaponMode()) {
        if (((unsigned char)info->flags & 1) && !((data = ped->m_playerData)->m_nPlayerFlags & 8)) {
            if (!ped->m_pTargetedObject) {
                if (!gUseMouse3rdPerson) {
                    if (pad->GetEnterTargeting() || gCamera.m_bFirstPersonExitedForTargeting || m_FrameCounter < CTimer::m_FrameCounter - 1)
                        ped->AcquireTarget();
                } else {
                    ped->ClearWeaponTarget();
                }
            } else {
                bool drop = false;
                if (fabsf((float)pad->AimWeaponLeftRight(ped)) > 100.0 || fabsf((float)pad->AimWeaponUpDown(ped)) > 100.0) {
                    if (!(CGameLogic::IsCoopGameGoingOn() & 0xff))
                        drop = true;
                }
                if (!drop) {
                    // Naming the second read keeps MSVC from folding both state checks into one load.
                    CPed* tp;
                    target = ped->m_pTargetedObject;
                    if (!target || gUseMouse3rdPerson == 1) {
                        drop = true;
                    } else if (ped->m_pTargetedObject && ped->m_pTargetedObject->m_type == 3 &&
                               (!PedCanBeTargettedVehicleWise(ped->m_pTargetedObject) ||
                                (!CLocalisation::KickingWhenDown() &&
                                 (((CPed*)ped->m_pTargetedObject)->m_pedState == 0x36 ||
                                  (tp = (CPed*)ped->m_pTargetedObject)->m_pedState == 0x37)))) {
                        drop = true;
                    } else if (ped->ShouldDropTarget(target = ped->m_pTargetedObject, active = &ped->GetActiveWeapon())) {
                        drop = true;
                    } else if (!(ped->m_nPedFlags & 0x40)) {
                        active = &ped->GetActiveWeapon();
                        int currentType = active->type;
                        if (!(GetWeaponInfo(currentType, ped->GetCurrentWeaponSkill())->flags & 1))
                            drop = true;
                    }
                }
                if (drop) {
                    ped->ClearWeaponTarget();
                    ped->m_playerData->m_nPlayerFlags |= 8;
                }
                if (ped->m_pTargetedObject) {
                    if (pad->ShiftTargetLeftJustDown())
                        ped->SwitchTarget(target = ped->m_pTargetedObject, 1);
                    if (pad->ShiftTargetRightJustDown())
                        ped->SwitchTarget(target = ped->m_pTargetedObject, 0);
                }
                CWeapon& current = ped->GetActiveWeapon();
                int currentType = current.type;
                if (GetWeaponInfo(currentType, 1)->fireType == 1) {
                    CPed* tp = (CPed*)ped->m_pTargetedObject;
                    if (tp && tp->m_type == 3 && tp->m_intelligence->IsInSeeingRange(PosOf_6b26(ped))) {
                        CTask* tt = tp->GetIntelligence()->GetActivePrimaryTask();
                        if (!tt || tt->GetTaskType() != 0x259) {
                            if (ped->GetActiveWeapon().type != 0x17)
                                ped->Say(0xb0, 0, 1.0f, 0, 0, 0);
                            CPedGroup* g = FindPedGroupOf(tp);
                            if (g) {
                                if (!PedsInSameGroup(tp, ped)) {
                                    CEvent* e = new CEventGunAimedAt(ped);
                                    CEventGroupEvent ge(tp, e);
                                    g->intel.AddEvent(&ge);
                                }
                            } else {
                                CEventGunAimedAt ev(ped);
                                tp->GetIntelligence()->GetEventGroup()->Add(&ev, 0);
                            }
                        }
                    }
                }
            }
            if (!ped->m_pTargetedObject)
                ped->m_playerData->m_nPlayerFlags |= 8;
        } else if (((data = ped->m_playerData)->m_nPlayerFlags & 8) && ((unsigned char)info->flags & 1) && (pad->ShiftTargetLeftJustDown() || pad->ShiftTargetRightJustDown()) && !gUseMouse3rdPerson) {
            if (ped->m_pTargetedObject) {
                if (pad->ShiftTargetLeftJustDown())
                    ped->SwitchTarget(target = ped->m_pTargetedObject, 1);
                if (pad->ShiftTargetRightJustDown())
                    ped->SwitchTarget(target = ped->m_pTargetedObject, 0);
            } else {
                ped->SwitchTarget(0, pad->ShiftTargetLeftJustDown());
            }
        } else if (WeaponFlag(info, 3) && !ped->m_pTargetedObject && !(ped->m_playerData->m_nPlayerFlags & 8)) {
            ped->m_playerData->m_nPlayerFlags |= 8;
        } else if (gUseMouse3rdPerson && ((data = ped->m_playerData)->m_nPlayerFlags & 8)) {
            bool aiming = true;
            if (info->fireType == 0)
                aiming = false;
            ((CPlayerPed*)ped)->UpdateAimedAtPed(aiming);
        }
        // the aim camera
        if (!ped->m_pTargetedObject && (info->fireType == 0 || info->fireType == 2 || info->fireType == 5))
            goto look;
        if (ped->m_pTargetedObject && (info->fireType != 0 || (ped->m_nPedFlags & 0x4000000)))
            ped->m_playerData->m_nPlayerFlags &= ~8;
        gCamera.SetNewPlayerWeaponMode(0x35, 0, 0);
        if (ped->m_pTargetedObject) {
            gCamera.UpdateAimingCoors(PosOf_6b26(ped->m_pTargetedObject));
        } else {
            CVector v = ped->m_matrix->up;
            data = ped->m_playerData;
            float z = v.z;
            float s = sinf(data->m_fLookPitch);
            v.z = s + z;
            v.x = v.x * 5.0;
            v.y = v.y * 5.0;
            v.z = 5.0 * v.z;
            CVector* pp = LookPos_6b26(ped);
            v.x = v.x + pp->x;
            v.y = pp->y + v.y;
            v.z = pp->z + v.z;
            gCamera.UpdateAimingCoors(&v);
        }
        if (!ped->GetIntelligence()->m_TaskMgr.GetTaskSecondary(0)) {
            CTask* task = new CTaskSimpleUseGun(target = ped->m_pTargetedObject, CVector(0, 0, 0), 1, 1, 0);
            ped->GetIntelligence()->m_TaskMgr.SetTaskSecondary(task, 0);
            goto look;
        }

        goto aim_update;
    }
    if ((pad->GetTarget() || ped->m_attachedTo) && (char)(data = ped->m_playerData)->m_nChosenWeapon == ped->m_currentWeaponSlot && ped->m_nMoveState != 7 && gCamera.Using1stPersonWeaponMode()) {
        if (!ped->GetIntelligence()->m_TaskMgr.GetTaskSecondary(0)) {
            CTask* task = new CTaskSimpleUseGun(target = ped->m_pTargetedObject, CVector(0, 0, 0), 1, 1, 0);
            ped->GetIntelligence()->m_TaskMgr.SetTaskSecondary(task, 0);
            goto look;
        }
    aim_update:
        if (ped->GetIntelligence()->GetTaskUseGun())
            ((CTaskSimpleUseGun*)ped->GetIntelligence()->m_TaskMgr.GetTaskSecondary(0))->ControlGun(ped, target = ped->m_pTargetedObject, 1);
        goto look;
    }
    if ((ped->m_pTargetedObject || (ped->m_playerData->m_nPlayerFlags & 8)) && ped->GetIntelligence()->GetTaskFighting()) {
        if (ped->m_playerData->m_vecFightMovementY < -0.5f)
            ((CTaskSimpleFight*)ped->GetIntelligence()->GetTaskFighting())->ControlFight(0, 0x10);
        else
            ((CTaskSimpleFight*)ped->GetIntelligence()->GetTaskFighting())->ControlFight(0, 0xf);
    }
    if (ped->GetIntelligence()->GetTaskUseGun()) {
        bool moved = false;
        if (!pad->GetWeapon(0)) {
            if ((double)pad->GetPedWalkUpDown() > 50.0 || (double)pad->GetPedWalkUpDown() < -50.0 || (double)pad->GetPedWalkLeftRight() > 50.0 || (double)pad->GetPedWalkLeftRight() < -50.0)
                moved = true;
        }
        if (moved)
            ((CTaskSimpleUseGun*)ped->GetIntelligence()->GetTaskUseGun())->ControlGun(ped, target = ped->m_pTargetedObject, 7);
        else
            ((CTaskSimpleUseGun*)ped->GetIntelligence()->GetTaskUseGun())->PlayerPassiveControlGun();
        if (!WeaponFlag(info, 1) && gCamera.m_cams[gCamera.m_nActiveCam].GetMode() == 4) {
            ped->m_fAimingRotation = atan2(-gCamera.m_cams[gCamera.m_nActiveCam].m_vecFront.x,
                                           gCamera.m_cams[gCamera.m_nActiveCam].m_vecFront.y);
        }
        if (ped->m_pTargetedObject || (ped->m_playerData->m_nPlayerFlags & 8))
            ((CTaskSimpleUseGun*)ped->GetIntelligence()->GetTaskUseGun())->AbortIK(ped);
    }
    if (ped->m_pTargetedObject)
        ped->ClearWeaponTarget();
    ((CPlayerPed*)ped)->ClearAimedAtPed();
    ped->m_playerData->m_nPlayerFlags &= ~8;
look:
    {
        ped->m_playerData->m_playerFlags.hasTarget = ped->m_pTargetedObject != 0;
        bool stealth = false;
        CEntity* t = ped->m_pTargetedObject;
        if (t) {
            if (t->m_type == 3 && ((((CPed*)t)->m_nThirdPedFlags & 0x100000) || ((CPed*)t)->m_pedState == 0x37))
                stealth = true;
            bool lookAt;
            if (info->fireType == 0 && (!ped->GetIntelligence()->GetTaskFighting() || stealth))
                lookAt = true;
            else
                lookAt = !(ped->m_nPedFlags & 0x4000000) && WeaponFlag(info, 1);
            if (lookAt) {
                CVector d = *LookPos_6b26(t) - *LookPos_6b26(ped);
                CVector tmp;
                CVector* fwd = ped->GetForward(&tmp);
                float dot = fwd->y * d.y + d.x * fwd->x + fwd->z * d.z;
                if (dot > 0.0f) {
                    if (!gIkMgr.IsLooking(ped) || gIkMgr.GetLookAtEntity(ped) != t) {
                        int part = -1;
                        if (t->m_type == 3)
                            part = 5;
                        gIkMgr.LookAt("ProcPlyrWeapon", ped, t, 9999999, part, 0, 0, 0.25f, 500, 3, 0);
                    }
                    goto done_looking;
                }
            }
        }
        if (m_LookingAtEntity && gIkMgr.IsLooking(ped) && gIkMgr.GetLookAtEntity(ped) == m_LookingAtEntity)
            gIkMgr.AbortLookAt(ped, 250);
    done_looking:
        m_LookingAtEntity = t;
    }
}

// idle anims: after 10 s without input one of 4 random "playidles" anims (block streamed in)
// 0x6b3ee0
void CTaskSimplePlayerOnFoot::PlayIdleAnimations(CPed* p) {
    CPed* ped = p;
    CPad* pad = ped->GetPad();
    if (gPlayerInfos[0].m_ped && gPlayerInfos[1].m_ped)
        return;
    if (gCamera.m_WideScreenOn || (ped->m_nPedFlags & 0x4000000) || (ped->m_nFourthPedFlags & 2) || ped->GetIntelligence()->GetTaskHold(0) || pad->DisablePlayerControls || ped->m_nMoveState > 1 || (ped->m_animGroup != 0x36 && ped->m_animGroup != 0x37 && ped->m_animGroup != 0x38))
        pad->SetInputOccured();
    CAnimBlock* block = &gAnimBlocks[m_PlayerIdlesAnimBlockId];
    int anims[8];
    anims[0] = 0x105;
    anims[1] = 0x31;
    anims[2] = 0x106;
    anims[3] = 0x31;
    anims[4] = 0x107;
    anims[5] = 0x31;
    anims[6] = 0x108;
    anims[7] = 0x31;
    int idle = pad->InputHowLongAgo();
    if (idle <= 10000) {
        if (block->isLoaded) {
            SetModelIsDeletable(m_PlayerIdlesAnimBlockId + 25575);
            for (CAnimBlendAssociation* a = (CAnimBlendAssociation*)GetAnimHierarchy(ped->m_rwObject); a; a = GetNextAnim(a))
                if ((a->flags >> 9) & 1)
                    a->blendDelta = -8.0f;
        }
        gLastIdleAnimTime = 0;
        return;
    }
    RequestModel(m_PlayerIdlesAnimBlockId + 25575, 2);
    if (!block->isLoaded)
        return;
    for (CAnimBlendAssociation* a = (CAnimBlendAssociation*)GetAnimHierarchy(ped->m_rwObject); a; a = GetNextAnim(a)) {
        int i = a->hier - gAnimations;
        if (i >= block->firstAnimIdx && i < block->numAnims + block->firstAnimIdx)
            return;
    }
    if (ped->m_nPedFlags & 0xc)
        return;
    if (idle - gLastIdleAnimTime <= 20000)
        return;
    int n;
    do
        n = RandomRange(0, 4);
    while (gLastIdleAnim == n);
    CAnimBlendAssociation* a = CAnimManager::BlendAnimation(ped->m_rwObject, anims[n * 2 + 1], anims[n * 2], 8.0f);
    a->flags |= 0x200;
    gLastIdleAnimTime = idle;
    gLastIdleAnim = n;
    if (0.0f != GetStatValue(0x12f) && gTimeMs > 1200000)
        ped->Say(0x150, 0, 0.2f, 0, 0, 0);
}

// Fight movement from the stick while 0x61d2d0 is active.
// The shared command tail follows the original branch structure.
// Fight movement from the stick; ProcessPed calls it while the fight task runs)
// 0x6b4150
void CTaskSimplePlayerOnFoot::PlayerControlFighter(CPed* p) {
    CPed* ped = p;
    CTaskSimpleFight* fight = (CTaskSimpleFight*)ped->GetIntelligence()->GetTaskFighting();
    if (!fight)
        return;
    int wiFirst = GetWeaponInfo(ped->m_weapons[ped->m_currentWeaponSlot].type, 1)->fireType;
    bool armed = false;
    if (wiFirst != 0) armed = true;
    CPad* pad = ped->GetPad();
    int command = 0;
    float mag;
    float delta;
    float square;
    float rawX = (float)pad->GetPedWalkLeftRight();
    float rawY = (float)pad->GetPedWalkUpDown();
    CVector2D stick;
    stick.x = 0.0078125 * rawX;
    stick.y = 0.0078125 * rawY;
    float maxStep = gTimeStep * 0.07000000029802322;

    if (IsOtherPlayerPed(ped)) {
        square = stick.x * stick.x + stick.y * stick.y;
        mag = sqrtf(square);
        if (mag > 0.0f) {
            float h = GetRadianAngleBetweenPoints(0.0f, 0.0f, -stick.x, stick.y);
            h -= gCamera.Orientation;
            h = LimitAngle(h);
            float s = sinf(h), c = cosf(h);
            CVector dir(-s, c, 0.0f);
            if (IsPlayerAllowedToGoInThisDirection(ped, dir, 0.0f)) {
                stick.x = DotProduct(dir, ped->m_matrix->right) * mag;
                stick.y = -DotProduct(dir, ped->m_matrix->up) * mag;
            } else {
                stick.x = stick.y = 0.0f;
            }
        }
    } else if (ped->m_pTargetedObject != 0 || (gUseMouse3rdPerson && pad->GetTarget())) {
        square = stick.x * stick.x + stick.y * stick.y;
        mag = sqrtf(square);
        if (mag > 0.0f) {
            if (mag > 1.0f) mag = 1.0f;
            float h = GetRadianAngleBetweenPoints(0.0f, 0.0f, -stick.x, stick.y);
            h -= gCamera.Orientation;
            h = LimitAngle(h);
            float s = sinf(h), c = cosf(h);
            CVector dir(-s, c, 0.0f);
            stick.x = DotProduct(dir, ped->m_matrix->right) * mag;
            stick.y = -DotProduct(dir, ped->m_matrix->up) * mag;
        }
    }

    if (ped->m_pTargetedObject != 0 || (gUseMouse3rdPerson && pad->GetTarget())) {
        delta = stick.y - ped->m_playerData->m_vecFightMovementY;
        if (fabsf(delta) > maxStep) {
            if (delta > 0.0f) ped->m_playerData->m_vecFightMovementY += maxStep;
            else ped->m_playerData->m_vecFightMovementY -= maxStep;
        } else ped->m_playerData->m_vecFightMovementY = stick.y;
        delta = stick.x - ped->m_playerData->m_vecFightMovementX;
        if (fabsf(delta) > maxStep) {
            if (delta > 0.0f) ped->m_playerData->m_vecFightMovementX += maxStep;
            else ped->m_playerData->m_vecFightMovementX -= maxStep;
        } else ped->m_playerData->m_vecFightMovementX = stick.x;

        CEntity* target = ped->m_pTargetedObject;
        if (target) {
            CVector* a = ped->m_matrix ? &ped->m_matrix->pos : ped->m_placement.GetPos();
            CVector* b = target->m_matrix ? &target->m_matrix->pos : target->m_placement.GetPos();
            CVector distance = *b - *a;
            if (DotProduct(distance, distance) > 16.0f && fight->m_nLastCommand < 0xb)
                goto targetRun;
        }
        if (!pad->GetSprint() && !armed)
            goto fightMovement;
targetRun:
        if (pad->GetSprint()) {
            command = 17;
            goto submitCommand;
        }
        if (stick.y < -0.5f) {
            command = 16;
            goto submitCommand;
        }
        command = 15;
        goto submitCommand;
    }

    {
        float angle = GetRadianAngleBetweenPoints(0.0f, 0.0f, -rawX, rawY);
        square = stick.x * stick.x + stick.y * stick.y;
        mag = sqrtf(square);
        if (mag > 1.0f) mag = 1.0f;
        if (mag == 0.0f) {
            ped->m_playerData->m_vecFightMovementX = 0.0f;
            ped->m_playerData->m_vecFightMovementY = 0.0f;
        } else if (stick.y <= 0.0f) {
            delta = -mag - ped->m_playerData->m_vecFightMovementY;
            if (fabsf(delta) > maxStep) {
                if (delta > 0.0f) ped->m_playerData->m_vecFightMovementY += maxStep;
                else ped->m_playerData->m_vecFightMovementY -= maxStep;
            } else ped->m_playerData->m_vecFightMovementY = -mag;
            ped->m_playerData->m_vecFightMovementX = 0.0f;
            ped->m_fAimingRotation = LimitAngle(angle - gCamera.Orientation);
        }

        if (!ped->m_pTargetedObject && stick.y <= 0.0f && fight->m_nLastCommand < 0xb)
            field_10 = (unsigned)field_10 + GetTimeElapsedInMilliseconds();
        else
            field_10 = 0;
        if (!pad->GetSprint() && !pad->GetDuck() && !armed && !(stick.y > 0.0f) && (float)(unsigned)field_10 < 2000.0)
            goto fightMovement;
        pad->GetSprint();
        command = mag > 0.5f ? 16 : 15;
        if (pad->DuckJustDown() && CTaskSimpleDuck::CanPedDuck(ped)) {
            ped->GetIntelligence()->SetTaskDuckSecondary(0);
            command = 18;
            goto submitCommand;
        }
    }
submitCommand:
    if (command)
        fight->ControlFight(0, command);
    return;
fightMovement:
    CTaskSimpleFight* movementTask = fight;
    CPlayerPedData* movement = ped->m_playerData;
    if (fabsf(movement->m_vecFightMovementY) > 0.0f &&
        fabsf(movement->m_vecFightMovementX) < fabsf(movement->m_vecFightMovementY)) {
        if (movement->m_vecFightMovementY < 0.0f)
            movementTask->ControlFight(0, 3);
        else
            movementTask->ControlFight(0, 5);
    } else if (fabsf(movement->m_vecFightMovementX) > 0.0f) {
        if (movement->m_vecFightMovementX > 0.0f)
            movementTask->ControlFight(0, 6);
        else
            movementTask->ControlFight(0, 4);
    }
}

// 0x6b4900
void CTaskSimplePlayerOnFoot::PlayerControlZeldaWeapon(CPed* p) {
    CPed* ped = p;
    CPedIntelligence* in = ped->GetIntelligence();
    CTask* t = in->GetTaskUseGun();
    if (!t)
        return;
    if (((intptr_t)ped->m_attachedTo) != 0)
        return;
    CPad* pad = ped->GetPad();
    // the stick (or the mouse-aim values) is the move; only for the other player is it re-aimed to the camera
    CVector2D move(0.0f, 0.0f);
    if (!((((CTaskSimpleUseGun*)t)->weapon_info->flags >> 2) & 1) || IsOtherPlayerPed(ped)) {
        move.x = (float)pad->GetPedWalkLeftRight();
        move.y = (float)pad->GetPedWalkUpDown();
    } else if (gCamera.Using1stPersonWeaponMode()) {
        move.x = (float)(short)pad->FirstPersonWalkLeftRight(ped);
        move.y = (float)(short)pad->FirstPersonWalkUpDown(ped);
    }
    move.x = (float)(0.0078125 * move.x);
    move.y = (float)(0.0078125 * move.y);
    if (IsOtherPlayerPed(ped)) {
        float mag = sqrtf(move.x * move.x + move.y * move.y);
        if (mag > 0.0f) {
            float h = LimitAngle(GetRadianAngleBetweenPoints(0, 0, -move.x, move.y) - gCamera.Orientation);
            float s = sinf(h), c = cosf(h);
            if (ped->m_pTargetedObject == 0) {
                ped->m_fAimingRotation = h;
                if (!IsPlayerAllowedToGoInThisDirection(ped, CVector(-s, c, 0.0f), 0.0f))
                    mag = 0.0f;
                move.x = 0.0f;
                move.y = -mag;
            } else {
                if (!IsPlayerAllowedToGoInThisDirection(ped, CVector(-s, c, 0.0f), 0.0f))
                    mag = 0.0f;
                CMatrix* mtx = ped->m_matrix;
                float tx = mtx->right.y * c + mtx->right.x * -s + mtx->right.z * 0.0f;
                float ty = mtx->up.y * c + mtx->up.x * -s + mtx->up.z * 0.0f;
                move.x = mag * tx;
                move.y = -(mag * ty);
            }
        }
        if (ped->m_pTargetedObject) {
            CEntity* tg = ped->m_pTargetedObject;
            CVector* tp = tg->m_matrix ? &tg->m_matrix->pos : (CVector*)&tg->m_placement;
            CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
            ped->m_fAimingRotation = (float)atan2(-(tp->x - pp->x), tp->y - pp->y);
        }
    }
    {
        float len = sqrtf(move.x * move.x + move.y * move.y);
        if (len > 1.0f) {
            float inv = 1.0f / len;
            move.x *= inv;
            move.y *= inv;
        }
    }
    ((CTaskSimpleUseGun*)t)->ControlGunMove(&move); // 0x63dbe0 this = the task from 0x61d310
    if (pad->DuckJustDown() && CTaskSimpleDuck::CanPedDuck(ped))
        ped->GetIntelligence()->SetTaskDuckSecondary(0);
}

// 0x6b4c50
void CTaskSimplePlayerOnFoot::PlayerControlDucked(CPed* p) {
    CPed* ped = p;
    CTaskManager* tm = &ped->m_intelligence->m_TaskMgr;
    CTaskSimpleDuck* duck = (CTaskSimpleDuck*)tm->GetTaskSecondary(1);
    if (!duck)
        return;
    CPad* pad = ped->GetPad();
    if (duck->m_duckFlags[0] != 0 || duck->m_duckFlags[1] != 0)
        return;

    float x = 0.0078125f * (float)pad->GetPedWalkLeftRight();
    float y = 0.0078125f * (float)pad->GetPedWalkUpDown();
    float speed = sqrtf(x * x + y * y);
    if (ped->m_attachedTo)
        speed = 0.0f;
    else if (speed > 1.0f)
        speed = 1.0f;

    if (pad->DuckJustDown() || pad->GetSprint() || pad->JumpJustDown() || pad->ExitVehicleJustDown() || !CTaskSimpleDuck::CanPedDuck(ped)) {
        ped->m_intelligence->ClearTaskDuckSecondary();
        CTask* gunTask = ped->m_intelligence->GetTaskUseGun();
        CTaskSimpleUseGun* gun = (CTaskSimpleUseGun*)gunTask;
        if (gun && !((gun->weapon_info->flags >> 1) & 1)) {
            if (speed <= 0.5f)
                return;
            CAnimBlendAssociation* anim = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x32, gDuckExitMoveBlendDelta);
            anim->flags |= 1;
            ped->m_playerData->m_fMoveBlendRatio = 1.0f;
            CVector2D move(1.0f, 0.0f);
            gun->ControlGunMove(&move);
            return;
        }
        if (speed <= 0.5f)
            return;
        bool sprint = pad->GetSprint();
        CAnimBlendAssociation* anim = CAnimManager::BlendAnimation(
            ped->m_rwObject, ped->m_animGroup, sprint ? 1 : 0, gDuckExitMoveBlendDelta);
        anim->flags |= 1;
        ped->m_playerData->m_fMoveBlendRatio = 1.5f;
        ped->m_nMoveState = sprint ? 6 : 4;
        ped->m_nSwimmingMoveState = sprint ? 6 : 4;
        return;
    }

    CVector2D move(x, y);
    bool targeted = pad->GetTarget();
    bool melee = targeted && ped->GetActiveWeapon().IsTypeMelee();
    if (!targeted || melee) {
        if (speed > 0.0f) {
            float heading = LimitAngle(GetRadianAngleBetweenPoints(0.0f, 0.0f, -x, y) - gCamera.Orientation);
            ped->m_fAimingRotation = heading;
            float s = sinf(heading), c = cosf(heading);
            if (!IsPlayerAllowedToGoInThisDirection(ped, CVector(-s, c, 0.0f), 0.0f))
                speed = 0.0f;
        }
        move.x = 0.0f;
        move.y = -speed;
        ped->m_playerData->m_fMoveBlendRatio = speed;
        duck->ControlDuckMove(move);
        return;
    }

    if (IsOtherPlayerPed(ped)) {
        float heading = LimitAngle(GetRadianAngleBetweenPoints(0.0f, 0.0f, -x, y) - gCamera.Orientation);
        float s = sinf(heading), c = cosf(heading);
        CVector direction(-s, c, 0.0f);
        if (!IsPlayerAllowedToGoInThisDirection(ped, direction, 0.0f))
            speed = 0.0f;
        CMatrix* matrix = ped->m_matrix;
        move.x = speed * (c * matrix->right.y - s * matrix->right.x + matrix->right.z * 0.0f);
        move.y = -speed * (matrix->up.z * 0.0f + matrix->up.y * c - matrix->up.x * s);
        if (ped->m_pTargetedObject) {
            CVector delta;
            delta.x = ped->m_pTargetedObject->GetPosition()->x - ped->GetPosition()->x;
            delta.y = ped->m_pTargetedObject->GetPosition()->y - ped->GetPosition()->y;
            ped->m_fAimingRotation = atan2f(-delta.x, delta.y);
        } else {
            ped->m_fAimingRotation = heading;
        }
    }
    duck->ControlDuckMove(move);
    ped->m_playerData->m_fMoveBlendRatio = 0.0f;
}

// 0x6b50f0
void CTaskSimplePlayerOnFoot::PlayerControlZelda(CPed* p, char noJump) {
    CPed* ped = p;
    float camHeading = gCamera.Orientation;
    CPlayerPedData* pd = ped->m_playerData;
    pd->m_vecFightMovementX = 0.0f;
    pd->m_vecFightMovementY = 0.0f;
    CPad* pad = ped->GetPad();
    float x = (float)pad->GetPedWalkLeftRight();
    float y = (float)pad->GetPedWalkUpDown();
    float len = sqrt(y * y + x * x);
    float speed = len / 60.0;
    if (ped->m_attachedTo)
        speed = 0.0f;
    if (pad->NewState.m_bPedWalk && speed > 1.0f) {
        speed = 1.0f;
    } else if (!(speed > 0.0f)) {
        ped->m_playerData->m_fMoveBlendRatio = 0.0f;
        goto weapon;
    }
    {
        float h = GetRadianAngleBetweenPoints(0.0f, 0.0f, -x, y) - camHeading;
        h = LimitAngle(h);
        ped->m_fAimingRotation = h;
        float c = cos(h);
        float sn = sin(h);
        CVector dir;
        dir.x = -sn;
        dir.y = c;
        dir.z = 0.0f;
        if (!IsPlayerAllowedToGoInThisDirection(ped, dir, 0.0f)) {
            ped->m_playerData->m_fMoveBlendRatio = 0.0f;
            goto weapon;
        }
        float step = gTimeStep * 0.07f;
        float* blend = &ped->m_playerData->m_fMoveBlendRatio;
        if (speed - *blend > step)
            *blend = step + *blend;
        else if (-step > speed - *blend)
            *blend = *blend - step;
        else
            *blend = speed;
    }
weapon:
    if (!((GetWeaponInfo(ped->m_weapons[ped->m_currentWeaponSlot].type, 1)->flags >> 9) & 1)) {
        CEntity* v = ped->m_standingOnEntity;
        if (!v || !(((CPhysical*)v)->m_physicalFlags & 4) || (((CPhysical*)v)->m_physicalFlags & 8)) {
            CPedIntelligence* in = ped->GetIntelligence();
            if (!in->GetTaskHold(0) || !((CTaskSimpleHoldEntity*)in->GetTaskHold(0))->m_pAnimBlendAssociation) {
                CAnimBlendAssocGroup* g = &gAnimAssocGroups[ped->m_animGroup];
                if (!ped->m_playerData->m_bPlayerSprintDisabled && !gSurfaceInfos.CantSprintOn(ped->m_nContactSurface) && g->GetAnimation(1)->hier != g->GetAnimation(2)->hier) {
                    if (((CPlayerPed*)ped)->ControlButtonSprint(0) >= 1.0f)
                        ped->m_nMoveState = 7;
                } else if (pad->GetSprint()) {
                    ped->m_nMoveState = 6;
                }
            }
        }
    }
    ((CPlayerPed*)ped)->SetRealMoveAnim();
    GetAssociation(ped->m_rwObject, 0xb);
    GetAssociation(ped->m_rwObject, 0xc);
    if (pad->DuckJustDown() && CTaskSimpleDuck::CanPedDuck(ped)) {
        if (noJump)
            goto idle;
        ped->GetIntelligence()->SetTaskDuckSecondary(0);
    } else if (noJump) {
        goto idle;
    }
    if (!(ped->m_nPedFlags & 0x200) && !((GetWeaponInfo(ped->m_weapons[ped->m_currentWeaponSlot].type, 1)->flags >> 9) & 1) && pad->JumpJustDown() && !pad->GetTarget() && !ped->m_attachedTo) {
        unsigned short mode = gCamera.m_cams[gCamera.m_nActiveCam].m_nMode;
        if (mode != 7 && mode != 8 && mode != 0x33 && mode != 0x22 && mode != 0x2d && mode != 0x2e) {
            ((CPlayerPed*)ped)->ClearWeaponTarget();
            CTaskManager* tm = &ped->m_intelligence->m_TaskMgr;
            if (tm->GetActiveTask() && tm->GetActiveTask()->GetTaskType() != 0xd3)
                tm->SetTask(new CTaskComplexJump(0), 3, 0);
        }
    }
idle:
    PlayIdleAnimations(ped);
    ped->m_pedIK.m_flags |= 8;
}

// 0x6b5570
bool CTaskSimplePlayerOnFoot::ProcessPed(CPed* pPed) {
    CPlayerPed* pPlayerPed = (CPlayerPed*)pPed;
    if (pPlayerPed->GetPad()) {
        bool bWasMoving = pPlayerPed->GetMoveState() >= 4;
        if (pPlayerPed->m_weapons[pPlayerPed->m_currentWeaponSlot].type == 9) {
            if (pPlayerPed->GetIntelligence()->GetTaskFighting() &&
                ((CTaskSimpleFight*)pPlayerPed->GetIntelligence()->GetTaskFighting())->combo_move == 4)
                bWasMoving = true;
        }
        pPlayerPed->SetMoveState(1);
        if (pPlayerPed->m_nPedFlags & 0x4000000)
            PlayerControlDucked(pPlayerPed);
        else if (pPlayerPed->GetIntelligence()->GetTaskFighting() && !bWasMoving)
            PlayerControlFighter(pPlayerPed);
        else if (pPlayerPed->GetIntelligence()->GetTaskUseGun() &&
                 ((CTaskSimpleUseGun*)pPlayerPed->GetIntelligence()->GetTaskUseGun())->weapon_info &&
                 !WeaponFlagTask((CTaskSimpleUseGun*)pPlayerPed->GetIntelligence()->GetTaskUseGun(), 1))
            PlayerControlZeldaWeapon(pPlayerPed);
        else
            PlayerControlZelda(pPlayerPed, 0);
        ProcessPlayerWeapon(pPlayerPed);
        m_FrameCounter = CTimer::m_FrameCounter;
        return false;
    } else {
        m_FrameCounter = CTimer::m_FrameCounter;
        return false;
    }
}

// 0x6b8270 target: ??_GCTaskSimplePlayerOnFoot@@UAEPAXI@Z
