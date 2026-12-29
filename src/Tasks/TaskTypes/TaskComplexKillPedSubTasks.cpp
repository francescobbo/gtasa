#include "CopPed.h"
// Boundary: unproven: objmap low confidence; sub-task creators of the kill-ped and destroy-car tasks plus two gun/throw helpers, kept whole.
// 0x6452b8-0x64cec0: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "CarEnterExit.h"
#include "tasks/TaskComplexClasses.h"
#include "Maths.h"
#include "ColModel.h"
#include "ColData.h"
#include "Task.h"
#include "PedIntelligence.h"
#include "PedGroup.h"
#include "Event.h"
#include "Weapon.h"
#include "Common.h"
#include "Pad.h"
#include "Vehicle.h"
#include "Bike.h"
#include "Wanted.h"
#include "Timer.h"
#include "tasks/TaskTimer.h"
#include "EventGroup.h"
#include "DamageCalc.h"
#include "events/EventClasses.h"
#include <stdlib.h>
#include "BaseModelInfo.h"
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"
#include "PlayerPedData.h"
#include "Camera.h"
#include "Vector2D.h"
#include "tasks/TaskComplexSeekEntity.h"
#include <math.h>
#include "MeleeCombo.h"
#include "AnimManager.h"
#include "rw_api.h"
#include "World.h"
#include "RwHelpers.h"
#include "Streaming.h"
#include "TaskComplexKillPedSubTasks.h"
#include "TaskSimpleThrowProjectile.h"
#include "TaskSimpleUseGun.h"
#include "Weather.h"

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_TaskComplexKillPedSubTasks = 0.0004f; // 0x946768
// 0x89bf20 target: ??__EgGameAccelerationConstX10_TaskComplexKillPedSubTasks@@YAXXZ
float gGameAccelerationConstX10_TaskComplexKillPedSubTasks = gGameAccelerationConst_TaskComplexKillPedSubTasks * 10.0; // 0xca4ff0
// global collision models (static initializers)
// 0x89bf40 target: ??__EgStrikeColModel@@YAXXZ
// 0x89dd40 target: ??__FgStrikeColModel@@YAXXZ
CColModel gStrikeColModel; // 0xca505c
// the collision data the model above points to (+0x2c, set by the fight code at 0x63cf50)
// 0x89bf60 target: ??__EgStrikeColData@@YAXXZ
CColData gStrikeColData; // 0xca508c
// melee combos: 0x88 each, the anim group at +0x0 (GameStartup.cpp)
extern const int gStandStillTime = 20000; // 0x8b89c4 the armed kill's stand-still time (.rdata)
const int CTaskComplexSitDownThenIdleThenStandUp::ms_iDuration = 20000;    // 0x8b89c8 next .rdata int after gStandStillTime (the sit-down time of unit_49ccaf.cpp)
int gBurstIntervalMs = 2000; // 0x94674c (2000) the gun control's burst interval (ms)
static float g_fMinTime = 3000.0f;
typedef CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard> CTaskComplexSeekEntityStandard;
// drive-by helpers (0x648750-0x648fd0), addresses per the original
float CTaskSimpleGangDriveBy::ANIM_LOOP_START = 0.2667f; // 0x946750 anim time for SetCurrentTime
float CTaskSimpleGangDriveBy::ANIM_LOOP_END = 0.4333f; // 0x946754 drive-by animation repeat point
float CTaskSimpleGangDriveBy::ANIM_LOOP_FIRE = 0.3f; // 0x946758 drive-by animation fire point
unsigned short gGunFlashDurationMs = 250; // 0x946bb0 the word passed to 0x5fb420 name from use: the duration argument of CPed::DoGunFlash
typedef CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard> CSeekStandard; // ctor 0x46fc70
// placeholders for 0x64a550 / 0x64a680 / 0x64a810 callees (names and signatures unconfirmed)
float CDamageCalc::ms_fStealthKillDamage = 5555.55f; // 0x9158a8 (a float in the 0x4b4bf0 call)
// draft (not matched yet): the free-function callees are placeholders
// (redeclaration of IsPlayer dropped: stubbed above)
void GiveWeapon(int a, int b, int c);          // 0x602450
void SetCurrentWeapon(int a);                        // 0x602660
void* ComputeTargetDoorToExit(void* veh, CPed* ped, int a); // 0x675820

// This unit inlines the ctor (0x46fe80 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimpleCarDriveTimed::CTaskSimpleCarDriveTimed(CVehicle* veh, int time)
    : CTaskSimpleCarDrive(veh, 0, 0), duration(time) {}

// This unit inlines the ctor (0x63d6f0 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimpleFightingControl::CTaskSimpleFightingControl(CEntity* target, float a, float b)
    : field_8(0), field_a(0), m_target(target) {
    if (target) {
        target->RegisterReference(&m_target);
    }
    m_angleRad = a;
    field_1c = 0;
    m_maxAttackRange = b;
    field_20 = 0;
    field_18 = 1.0f;
}

// 0x6463b0
CTask* CTaskComplexReactToAttack::CreateNextSubTask(CPed* p0) {
    if (!field_d) {
        m_pSubTask->GetTaskType();
    }
    return 0;
}

// ---- bulk pass: the rest of the unit, in address order ----

static inline CVector* EntityPos(void* e) {
    CPlaceable* p = (CPlaceable*)e;
    return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
}

// 0x6452c0
void CTaskSimpleUseGun::StartAnim(CPed* ped) {
    CTask* duck = 0;
    if (ped->m_nPedFlags & 0x4000000)
        duck = ped->GetIntelligence()->GetTaskDuck(1);
    if (field_2c) {
        if (field_f == 7 && -8.0f < field_2c->blendDelta && 0.0f < field_2c->blendAmount && m_nLastCommand < 4)
            field_2c->blendDelta = -8.0f;
        field_2c->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        field_2c = 0;
    }
    switch (field_f) {
        case 1:
        case 2:
        case 3: {
            if (field_f == 1) {
                bool ready;
                if (field_14 == 0.0f && field_18 == 0.0f)
                    ready = !duck || !((CTaskSimpleDuck*)duck)->IsTaskInUseByOtherTasks();
                else if (!(weapon_info->flags & 0x20))
                    ready = false;
                else
                    ready = !duck || !((CTaskSimpleDuck*)duck)->IsTaskInUseByOtherTasks();
                if (!ready) {
                    if (m_nLastCommand == 2 || m_nLastCommand == 3)
                        m_nLastCommand = 1;
                    return;
                }
            } else if (duck && ((CTaskSimpleDuck*)duck)->StopFireGun()) {
                return;
            }
            if (field_f == 3)
                field_36 = field_34;
            int id = ((ped->m_nPedFlags & 0x4000000) && (weapon_info->flags & 0x2000)) ? 0xe1 : 0xe0;
            field_2c = CAnimManager::BlendAnimation(ped->m_rwObject, weapon_info->animGroup, id, 8.0f);
            if (m_nLastCommand == 4 && (weapon_info->flags & 0x4000)) {
                field_2c->SetCurrentTime(weapon_info->GetAnimLoopStart((ped->m_nPedFlags >> 26) & 1));
                field_2c->flags &= 0xfffe;
            }
            field_2c->SetFinishCallback(UseGunAnimFinishCB, this);
            break;
        }
        case 4: {
            if (duck && ((CTaskSimpleDuck*)duck)->StopFireGun())
                return;
            if (m_nLastCommand != 4)
                field_36 = (weapon_info->flags & 0x800) ? 2 : 1;
            if (field_36 > 0) {
                int id = ((ped->m_nPedFlags & 0x4000000) && (weapon_info->flags & 0x2000)) ? 0xe3 : 0xe2;
                field_2c = CAnimManager::BlendAnimation(ped->m_rwObject, weapon_info->animGroup, id, 8.0f);
                field_2c->Start(0.0f);
                field_2c->SetFinishCallback(UseGunAnimFinishCB, this);
                field_36--;
            } else {
                field_f = 0;
            }
            break;
        }
        case 5:
            if (duck && ((CTaskSimpleDuck*)duck)->IsTaskInUseByOtherTasks())
                return;
            field_2c = CAnimManager::BlendAnimation(ped->m_rwObject, ((int(*)[0x22])&gMeleeCombos)[12][0], ((ped->m_nPedFlags >> 26) & 1) | 0xd6, 8.0f);
            field_2c->SetFinishCallback(UseGunAnimFinishCB, this);
            break;
        case 0:
        case 6:
            RemoveStanceAnims(ped, 4.0f);
            m_IsFinished = 1;
            break;
        case 7:
            RemoveStanceAnims(ped, 8.0f);
            m_IsFinished = 1;
            break;
    }
    m_nLastCommand = field_f;
    field_f = 0;
}

// 0x6456d0
bool CTaskSimpleGunControl::ProcessPed(CPed* p) {
    if (field_8) {
        CTaskSimpleUseGun* ug = (CTaskSimpleUseGun*)p->m_intelligence->GetTaskUseGun();
        if (ug) {
            char c = ug->field_38;
            if ((unsigned char)c >= 4)
                c = 4;
            ug->field_38 = c;
            ug->m_HasFiredGun = 0;
        }
        if ((p->m_nPedFlags & 0x4000000) && p->m_intelligence->GetTaskDuck(1))
            ((CTaskSimpleDuck*)p->m_intelligence->GetTaskDuck(1))->ForceStopMove();
        return true;
    }
    p->SetMoveState(1);
    short res = 0;
    bool flag = false;
    if (m_firingTask < 6) {
        if (!p->m_intelligence->m_TaskMgr.GetTaskSecondary(0)) {
            CTaskSimpleUseGun* t = new CTaskSimpleUseGun(m_targetEntity, m_targetPos, 1, m_burstAmmoCnt, field_3a);
            p->m_intelligence->m_TaskMgr.SetTaskSecondary(t, 0);
            m_nextAtkTimeMs = 0;
            command_changed = 0;
            field_3a = 0;
        } else if (p->m_intelligence->m_TaskMgr.GetTaskSecondary(0)->GetTaskType() != 0x3f9) {
            p->m_intelligence->m_TaskMgr.GetTaskSecondary(0)->MakeAbortable(p, 1, 0);
            return false;
        } else if (command_changed) {
            m_nextAtkTimeMs = 0;
            command_changed = 0;
            ((CTaskSimpleUseGun*)p->m_intelligence->m_TaskMgr.GetTaskSecondary(0))->Reset(p, m_targetEntity, m_targetPos, 1, m_burstAmmoCnt);
        }
    }
    CTaskSimpleUseGun* ug = (CTaskSimpleUseGun*)p->m_intelligence->GetTaskUseGun();
    int type = p->m_pedType;
    CWeaponInfo* info;
    bool haveInfo = false;
    bool anim = false;
    bool skipUg = false;
    if (type >= 7 && type <= 15) {
        anim = true;
    } else if (type == 6 && p->m_nMoveState == 1 && p->m_nSwimmingMoveState == 1) {
        if (!ug)
            skipUg = true;
        else if (ug->weapon_info && (ug->weapon_info->flags & 2))
            anim = true;
    }
    if (!skipUg) {
        if (anim) {
            CAnimBlendAssociation* a = GetAssociation(p->m_rwObject, 0xbe);
            if (!a || (!(1.0f <= a->blendAmount) && !(a->blendDelta > 0.0f)))
                CAnimManager::BlendAnimation(p->m_rwObject, 0, 0xbe, 4.0f);
        }
        if (ug) {
            field_39 = ug->field_c != 0;
            info = ug->weapon_info;
            haveInfo = info != 0;
        }
    }
    if (!haveInfo)
        info = GetWeaponInfo(p->m_weapons[p->m_currentWeaponSlot].type, p->GetCurrentWeaponSkill());
    if (p->m_weapons[p->m_currentWeaponSlot].state == 2 && (info->flags & 0x1000)) {
        res = 4;
    } else {
        switch (m_firingTask) {
            case 0:
                res = 1;
                break;
            case 1:
            case 2:
                if (m_nextAtkTimeMs == 0) {
                    res = 3;
                } else {
                    res = 1;
                    if (m_firingTask == 1)
                        flag = true;
                }
                break;
            case 3:
                if (gTimeMs >= m_nextAtkTimeMs) {
                    m_nextAtkTimeMs = (unsigned)-1;
                    short clip = info->clipSize;
                    res = 3;
                    m_burstAmmoCnt = clip;
                    if (clip > 1 && (unsigned char)p->m_nWeaponShootingRate < 100) {
                        int n = (unsigned char)p->m_nWeaponShootingRate * 4 / 30;
                        if (clip < n)
                            n = clip;
                        m_burstAmmoCnt = n;
                        if (m_burstAmmoCnt - RandomRange(0, 2) < 1)
                            m_burstAmmoCnt = 1;
                        else
                            m_burstAmmoCnt = m_burstAmmoCnt - RandomRange(0, 2);
                    }
                    if (ug)
                        ug->field_34 = m_burstAmmoCnt;
                } else {
                    if (m_nextAtkTimeMs == (unsigned)-1 && ug && ug->m_nLastCommand != 3)
                        m_nextAtkTimeMs = 0;
                    res = 1;
                }
                break;
            case 4:
                if (ug && ug->m_nLastCommand == 4) {
                    res = 6;
                    m_firingTask = 6;
                } else {
                    res = 3;
                }
                break;
            case 5:
                res = 3;
                break;
            case 6:
                res = 6;
                flag = true;
                break;
        }
    }
    if (m_leisureDurMs > -1) {
#ifdef GTA_PORT
        // Port: the frame's ms truncated from gTimeStep (docs/fps T20): above 30 fps the gTimeMs delta.
        int v = m_leisureDurMs - (PortK() == 1.0f ? (int)(gTimeStep / 50.0 * 1000.0) : (int)(gTimeMs - gPrevTimeInMs));
#else
        int v = m_leisureDurMs - (int)(gTimeStep / 50.0 * 1000.0);
#endif
        m_leisureDurMs = v < 0 ? 0 : v;
    }
    if (flag || m_leisureDurMs == 0) {
        if (!ug || (m_firingTask == 6 && ug->m_IsFinished)) {
            field_8 = 1;
        } else if (ug->m_HasFiredGun && ug->m_nLastCommand != 2 && ug->m_nLastCommand != 3) {
            ug->field_38 = 2;
            ug->m_HasFiredGun = 0;
            field_8 = 1;
        }
        if (field_8) {
            if ((p->m_nPedFlags & 0x4000000) && p->m_intelligence->GetTaskDuck(1))
                ((CTaskSimpleDuck*)p->m_intelligence->GetTaskDuck(1))->ForceStopMove();
            return true;
        }
        if (m_leisureDurMs == 0 && ug) {
            m_firingTask = 6;
            ug->ControlGun(p, m_targetEntity, 6);
        }
    }
    if (m_nextAtkTimeMs == 0) {
        m_nextAtkTimeMs = gBurstIntervalMs;
        if (info->fireType == 2)
            m_nextAtkTimeMs = gBurstIntervalMs * 2;
        float r = (float)(rand() / 32767.0);
        r = (float)(r * 0.5 + 0.75);
        m_nextAtkTimeMs = (unsigned)(r * (float)m_nextAtkTimeMs / ((float)(unsigned char)p->m_nWeaponShootingRate * m_attackIntervalMult / 25.0));
        m_nextAtkTimeMs += gTimeMs;
    }
    short cmd = res;
    flag = false;
    if (cmd == 3 && CTaskSimpleUseGun::RequirePistolWhip(p, m_targetEntity)) {
        cmd = 5;
    } else if ((p->m_nPedFlags & 0x4000000) ? (p->m_nThirdPedFlags & 0x40000) : (p->m_nThirdPedFlags & 0x10000)) {
        cmd = 1;
        flag = true;
    }
    if (ug)
        ug->ControlGun(p, m_targetEntity, (char)cmd);
    CVector d;
    if (!m_targetEntity) {
        if (m_targetPos.x == 0.0f && m_targetPos.y == 0.0f)
            return false;
        CVector* mine = EntityPos(p);
        d.x = m_targetPos.x - mine->x;
        d.y = m_targetPos.y - mine->y;
        d.z = m_targetPos.z - mine->z;
    } else {
        CVector* mine = EntityPos(p);
        CVector* his = EntityPos(m_targetEntity);
        d.x = his->x - mine->x;
        d.y = his->y - mine->y;
        d.z = his->z - mine->z;
    }
    p->m_fAimingRotation = atan2(-d.x, d.y);
    float d2 = d.x * d.x + d.y * d.y + d.z * d.z;
    if (ug) {
        bool aim;
        if (6.0f > d2 && !(ug->m_nLastCommand == 3 && !(info->flags & 0x20)))
            aim = true;
        else
            aim = flag;
        if (aim && !(p->m_nPedFlags & 0x200000)) {
            CVector2D v;
            v.x = 0.0f;
            v.y = 1.0f;
            ug->ControlGunMove(&v);
            return false;
        }
    }
    if (m_targetEntity && !(p->m_nFourthPedFlags & 0x200) && info->range * info->range < d2)
        m_leisureDurMs = 0;
    return false;
}

// 0x645ee0
void CTaskSimpleThrowProjectile::StartThrowAnim(CPed* ped) {
    CWeaponInfo* info = GetWeaponInfo(ped->m_weapons[ped->m_currentWeaponSlot].GetWeaponType(), 1);
    if (!field_9) {
        {
            int group = info->animGroup;
            m_Anim = CAnimManager::BlendAnimation(ped->m_rwObject, group, 0xe4, 16.0f);
        }
    } else {
        if (m_TargetEntity) {
            CVector* mine = EntityPos(ped);
            CVector* his = EntityPos(m_TargetEntity);
            CVector d;
            d.x = his->x - mine->x;
            d.y = his->y - mine->y;
            d.z = his->z - mine->z;
            float dist = d.x * d.x + d.y * d.y + d.z * d.z;
            if (dist > 100.0)
                goto play_e6;
        }
        if (!(m_TargetPos.x == 0.0f && m_TargetPos.y == 0.0f && m_TargetPos.z == 0.0f)) {
            CVector* mine = EntityPos(ped);
            CVector d;
            d.x = m_TargetPos.x - mine->x;
            d.y = m_TargetPos.y - mine->y;
            d.z = m_TargetPos.z - mine->z;
            float dist = d.x * d.x + d.y * d.y + d.z * d.z;
            if (dist > 100.0)
                goto play_e6;
        }
        if (m_bButtonReleased || ped->m_weapons[ped->m_currentWeaponSlot].type == 0x27) {
            {
                int group = info->animGroup;
                m_Anim = CAnimManager::BlendAnimation(ped->m_rwObject, group, 0xe5, 1000.0f);
            }
        } else {
        play_e6:
            {
                int group = info->animGroup;
                m_Anim = CAnimManager::BlendAnimation(ped->m_rwObject, group, 0xe6, 1000.0f);
            }
        }
    }
    m_Anim->SetFinishCallback(ThrowAnimFinishCB, this);
}

// emits the out-of-line copy of CTaskSimpleBeHitWhileMoving's inline ctor, which pulls in its vtable and deleting dtor for 0x6461a0
#pragma inline_depth(0)
CTask* gta_emit_BeHitWhileMoving(int a, int b) { return new CTaskSimpleBeHitWhileMoving(a, b); }
#pragma inline_depth()

// 0x6461a0 target: ??_GCTaskSimpleBeHitWhileMoving@@UAEPAXI@Z


// Inline copy of CTaskComplexReactToAttack::CreateSubTask (0x640a40) with the
// original's case order (EH states: 0xd0 = 0,1; 0x3f0 = 2,3; none = 5).
static inline CTask* ReactToAttack_CreateSubTask(CTaskComplexReactToAttack* self, int type) {
    CTask* result = 0;
    switch (type) {
        case 0xd0:
            if (self->field_1c == 2)
                result = new CTaskComplexFallAndGetUp(0x1a, 0, 1000);
            else
                result = new CTaskComplexFallAndGetUp(0x14, 0, 1000);
            break;
        case 0x3f0:
            if (self->field_14 && self->field_14->m_type == 3)
                result = new CTaskSimpleBeHit(self->field_14, self->field_20, self->field_1c, (int)self->field_18);
            else
                result = new CTaskSimpleBeHit(0, self->field_20, self->field_1c, (int)self->field_18);
            break;
        case 0x999:
            result = new CTaskSimpleStandStill(0, false, false, 8.0f);
            break;
        case 0xc8:
            result = new CTaskSimpleNone;
            break;
    }
    return result;
}

// 0x6463d0
CTask* CTaskComplexReactToAttack::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    field_c = 0;
    if (ped->IsPlayer() && field_10 > 9) {
        CPad* pad = CPad::GetPad(0);
        if (pad->DisablePlayerControls == 0 && (pad->GetTarget() || pad->NewState.LeftStickX || pad->NewState.LeftStickY || pad->NewState.DPadUp || pad->NewState.DPadDown || pad->NewState.DPadLeft || pad->NewState.DPadRight))
            return ReactToAttack_CreateSubTask(this, 0xc8);
    }
    if (field_20 == 3) {
        if ((ped->m_nSecondPedFlags & 0x4000000) && (field_10 == 0x1b || field_10 == 0x19 || (field_10 == 0x18 && !ped->IsPlayer()))) {
            CVector2D d;
            d.y = EntityPos(field_14)->y - EntityPos(ped)->y;
            d.x = EntityPos(field_14)->x - EntityPos(ped)->x;
            d.Normalise();
            ped->m_nPedFlags &= ~1u;
            CVector f;
            f.x = (float)(d.x * -5.0);
            f.y = (float)(-5.0 * d.y);
            f.z = 5.0f;
            ped->ApplyMoveForce(f);
            return ReactToAttack_CreateSubTask(this, 0xd0);
        }
        if (field_10 < 9 && ped->m_fHealth < 30.0)
            return ReactToAttack_CreateSubTask(this, 0xd0);
    }
    return CreateSubTask(0x3f0);
}

// 0x646700
bool CTaskComplexKillPedOnFoot::MakeAbortable(CPed* p, int prio, CEvent* e) {
    p->m_nThirdPedFlags &= 0xffbfffff;
    if (!m_pSubTask)
        return true;
    return m_pSubTask->MakeAbortable(p, prio, e);
}

// 0x646740
CTask* CTaskComplexKillPedOnFoot::CreateSubTask(int type, CPed* ped) {
    CTask* result;
    switch (type) {
        case 0x2c0:
            result = new CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, 1, 1);
            break;
        case 0x2bf:
            result = new CTaskComplexDragPedFromCar(m_PedToKill, 0);
            timer_start = gTimeMs;
            timer_duration = 2000;
            timer_started = 1;
            break;
        case 0x3e9:
            result = new CTaskComplexKillPedOnFootMelee(m_PedToKill);
            timer_start = gTimeMs;
            timer_duration = 2000;
            timer_started = 1;
            break;
        case 0x3ea: {
            CTaskComplexKillPedOnFootArmed* a = new CTaskComplexKillPedOnFootArmed(m_PedToKill, m_PedFlags, m_ActionDelay, m_ActionChance, m_Competence);
            a->m_aimImmediate = (field_c >> 4) & 1; // sic: also when the allocation failed
            field_c &= 0xef;
            timer_start = gTimeMs;
            timer_duration = 2000;
            timer_started = 1;
            result = a;
            break;
        }
        case 0xcb:
            result = new CTaskSimpleStandStill(0, 0, 0, 8.0f);
            break;
        case 0x3eb:
            result = new CTaskComplexDestroyCar(m_PedToKill->m_pVehicle, 0, 0, 0);
            break;
        case 0x2cf:
            result = new CTaskSimpleCarDriveTimed(ped->m_pVehicle, 2000);
            break;
        case 0x4ba: {
            CPed* target = m_PedToKill;
            if (target == (CPed*)FindPlayerPed(0)) {
                ped->Say(0x103, 0, 1.0f, 0, 0, 0);
            } else if (!FindPedGroupOf(target) || FindPedGroupOf(m_PedToKill)->membership.GetLeader() != (CPed*)FindPlayerPed(0)) {
                ped->Say(0x102, 0, 1.0f, 0, 0, 0);
            }
            int time = RandomRange(0, 1500);
            result = new CTaskComplexSignalAtPed(m_PedToKill, time, 1);
            break;
        }
        case 0xca: {
            CTaskSimpleStandStill still(0, 0, 0, 8.0f);
            still.ProcessPed(ped);
            if ((field_c & 0x20) && (field_c & 0x40))
                result = new CTaskSimplePause(10000);
            else
                result = new CTaskSimplePause(2000);
            break;
        }
        case 0xc8:
            result = new CTaskSimpleNone;
            break;
        case 0x516:
            ped->m_nThirdPedFlags &= 0xffbfffff;
            result = 0;
            break;
        default:
            result = 0;
            break;
    }
    return result;
}

static inline CWanted* WantedForTarget(CPed* ped) { return ped->m_playerData ? ped->m_playerData->m_pWanted : 0; }

static inline CVector2D ConvertTo2D(const CVector& v) { return CVector2D(v.x, v.y); }

// MSVC sees the body here but calls the out-of-line copy at 0x4219e0.
// This lets it retain the vehicle across the speed check.
inline float CVector2D::Magnitude() { return sqrtf(x * x + y * y); }

// 0x646b90
CTask* CTaskComplexKillPedOnFoot::ControlSubTask(CPed* pPed) {
    int newTaskType = 0xc8;
    CTask* pNewSubTask;
    pPed->m_nThirdPedFlags |= 0x400000; // bDontAcceptIKLookAts
    if (m_PedToKill == 0)
        newTaskType = 0x516;
    else if (m_pSubTask->GetTaskType() == 0xca) {
        if (m_bWaitForPlayerToBeSafe && m_bWaitingForPlayerToBeSafe && !(FindPlayerWanted(-1)->m_Flags & 4)) {
            CTaskSimplePause* pTaskPause = (CTaskSimplePause*)m_pSubTask;
            pTaskPause->MakeAbortable(pPed, 1, 0);
        }
        return m_pSubTask;
    } else {
        if (m_Time > 0 && gTimeMs > (unsigned)m_StartTime + m_Time) {
            if (m_pSubTask->MakeAbortable(pPed, 1, 0))
                return CreateSubTask(0xcb, pPed);
        } else if (m_bNewTarget) {
            if (m_pSubTask->MakeAbortable(pPed, 1, 0))
                return CreateFirstSubTask(pPed);
        } else {
            if (!m_bTargetKilled) {
                if (m_PedToKill->m_fHealth <= 0.0f) {
                    if (m_pSubTask->MakeAbortable(pPed, 1, 0)) {
                        m_bTargetKilled = true;
                        if (m_pSubTask->GetTaskType() == 0x4ba)
                            return m_pSubTask;
                        if (pPed->GetPedType() == 6 && !m_PedToKill->IsPlayer())
                            pPed->Say(0xe, 0, 1.0f, false, false, false);
                        if (pPed->m_nFourthPedFlags & 0x1000)
                            return CreateSubTask(0x4ba, pPed);
                        return CreateSubTask(0xc8, pPed);
                    }
                } else if (m_PedToKill->IsPlayer() &&
                           ((WantedForTarget(m_PedToKill)->m_Flags & 4) ||
                            (pPed->GetPedType() == 6 && ((CCopPed*)pPed)->m_bDontPursuit &&
                             FindPlayerWanted(-1)->m_ChanceOnRoadBlock == 0)) &&
                           m_pSubTask->GetTaskType() != 0xca) {
                    if (m_bWaitForPlayerToBeSafe) {
                        newTaskType = 0xca;
                        if (WantedForTarget(m_PedToKill)->m_Flags & 4)
                            m_bWaitingForPlayerToBeSafe = true;
                    } else
                        newTaskType = 0xca;
                }
            }
            if (newTaskType == 0xc8) {
                switch (m_pSubTask->GetTaskType()) {
                    case 0x2bf:
                        if (m_PedToKill->bInVehicle && m_PedToKill->m_pVehicle &&
                            (m_PedToKill->m_pVehicle->IsDriver(m_PedToKill) ||
                             m_PedToKill->m_pVehicle->IsPassenger(m_PedToKill))) {
                            CVector2D vec2DCarSpeed = ConvertTo2D(m_PedToKill->m_pVehicle->m_vecMoveSpeed);
                            if (vec2DCarSpeed.Magnitude() > 0.1f)
                                newTaskType = 0x3eb;
                            else if (((CTaskTimerData*)&timer_start)->IsOutOfTime() && m_PedToKill->m_pVehicle &&
                                     (m_PedToKill->m_pVehicle->IsPassenger(m_PedToKill) ||
                                      m_PedToKill->m_pVehicle->IsDriver(m_PedToKill))) {
                                m_bRoomToDragPedOutOfCar = CCarEnterExit::IsRoomForPedToLeaveCar(
                                    m_PedToKill->m_pVehicle,
                                    ComputeTargetDoorToExit(m_PedToKill->m_pVehicle, m_PedToKill), 0);
                                if (!m_bRoomToDragPedOutOfCar) {
                                    newTaskType = 0x3eb;
                                }
                                timer_start = gTimeMs;
                                timer_duration = 2000;
                                timer_started = 1;
                            }
                        }
                        break;
                    case 0x3e9:
                        ((CTaskComplexKillPedOnFootMelee*)m_pSubTask)
                            ->SetShotFiredByPlayerFlag(m_bShotFiredByPlayerFlag);
                        if (!pPed->GetActiveWeapon().IsTypeMelee()) {
                            newTaskType = 0x3ea;
                            break;
                        }
                        if (m_PedToKill->bInVehicle && (m_PedToKill->m_pVehicle->m_nVehicleSubType == 4 ||
                                                        m_PedToKill->m_pVehicle->m_nVehicleSubType == 3))
                            newTaskType = 0x3eb;
                        else if (m_PedToKill->bInVehicle && m_PedToKill->m_pVehicle &&
                                 m_PedToKill->m_pVehicle->GetBaseVehicleType() != 5 && !pPed->bStayInSamePlace &&
                                 m_PedToKill->m_pVehicle->CanPedOpenLocks(pPed)) {
                            m_bRoomToDragPedOutOfCar = CCarEnterExit::IsRoomForPedToLeaveCar(
                                m_PedToKill->m_pVehicle, ComputeTargetDoorToExit(m_PedToKill->m_pVehicle, m_PedToKill),
                                0);
                            newTaskType = m_bRoomToDragPedOutOfCar ? 0x2bf : 0x3eb;
                        }
                        break;
                    case 0x3ea:
                        ((CTaskComplexKillPedOnFootArmed*)m_pSubTask)
                            ->SetShotFiredByPlayerFlag(m_bShotFiredByPlayerFlag);
                        if (pPed->GetActiveWeapon().IsTypeMelee() && !pPed->IsPlayer())
                            newTaskType = 0x3e9;
                        else if (pPed->GetActiveWeapon().total == 0 && !pPed->IsPlayer()) {
                            int i;
                            for (i = 0; i < 13; i++) {
                                if (pPed->m_weapons[i].total > 0) {
                                    pPed->SetCurrentWeaponSlot(i);
                                    break;
                                }
                            }
                            if (i == 13) {
                                pPed->SetCurrentWeapon(0);
                                newTaskType = 0x3e9;
                            }
                        }
                        if (m_PedToKill->bInVehicle && m_PedToKill->m_pVehicle &&
                            (m_PedToKill->m_pVehicle->IsDriver(m_PedToKill) ||
                             m_PedToKill->m_pVehicle->IsPassenger(m_PedToKill))) {
                            CVector2D vec2DCarSpeed = ConvertTo2D(m_PedToKill->m_pVehicle->m_vecMoveSpeed);
                            if (m_PedToKill->m_pVehicle->m_nVehicleSubType == 4 ||
                                m_PedToKill->m_pVehicle->m_nVehicleSubType == 3)
                                newTaskType = 0x3eb;
                            else {
                                if (m_PedToKill->m_pVehicle->GetBaseVehicleType() != 9 &&
                                    m_PedToKill->m_pVehicle->GetBaseVehicleType() != 5 && !pPed->bStayInSamePlace &&
                                    vec2DCarSpeed.Magnitude() <= 0.1f &&
                                    m_PedToKill->m_pVehicle->CanPedOpenLocks(pPed)) {
                                    m_bRoomToDragPedOutOfCar = CCarEnterExit::IsRoomForPedToLeaveCar(
                                        m_PedToKill->m_pVehicle,
                                        ComputeTargetDoorToExit(m_PedToKill->m_pVehicle, m_PedToKill), 0);
                                    newTaskType = m_bRoomToDragPedOutOfCar ? 0x2bf : 0x3eb;
                                }
                            }
                        }
                        break;
                    case 0x3eb:
                        if (!m_PedToKill->bInVehicle)
                            newTaskType = pPed->m_weapons[pPed->m_currentWeaponSlot].IsTypeMelee() ? 0x3e9 : 0x3ea;
                        else if (m_PedToKill->m_pVehicle && !CCarEnterExit::IsVehicleHealthy(m_PedToKill->m_pVehicle))
                            newTaskType = 0x4ba;
                        else if (!(m_PedToKill->m_nPedFlags & 0x20000000)) {
                            CVector2D vec2DCarSpeed = ConvertTo2D(m_PedToKill->m_pVehicle->m_vecMoveSpeed);
                            if (m_PedToKill->m_pVehicle->m_nVehicleSubType != 4 &&
                                m_PedToKill->m_pVehicle->m_nVehicleSubType != 3 &&
                                m_PedToKill->m_pVehicle->GetBaseVehicleType() != 9 &&
                                m_PedToKill->m_pVehicle->GetBaseVehicleType() != 5) {
                                if (!pPed->bStayInSamePlace && vec2DCarSpeed.Magnitude() <= 0.1f &&
                                    m_PedToKill->m_pVehicle->CanPedOpenLocks(pPed)) {
                                    if (!m_bRoomToDragPedOutOfCar) {
                                        if (((CTaskTimerData*)&timer_start)->IsOutOfTime()) {
                                            m_bRoomToDragPedOutOfCar = CCarEnterExit::IsRoomForPedToLeaveCar(
                                                m_PedToKill->m_pVehicle,
                                                ComputeTargetDoorToExit(m_PedToKill->m_pVehicle, m_PedToKill), 0);
                                            if (m_bRoomToDragPedOutOfCar) {
                                                newTaskType = 0x2bf;
                                            }
                                            timer_start = gTimeMs;
                                            timer_duration = 2000;
                                            timer_started = 1;
                                        }
                                    } else
                                        newTaskType = 0x2bf;
                                }
                            }
                        }
                        break;
                }
            }
            m_bShotFiredByPlayerFlag = false;
        }
    }
    if (m_PedToKill && m_PedToKill->m_pContactEntity && pPed->m_pContactEntity &&
        m_PedToKill->m_pContactEntity->m_areaCode != pPed->m_pContactEntity->m_areaCode) {
        CEventAreaCodes event(m_PedToKill);
        pPed->GetIntelligence()->GetEventGroup()->Add(&event, false);
    }
    if (newTaskType != 0xc8 && m_pSubTask->MakeAbortable(pPed, 1, 0)) {
        pNewSubTask = CreateSubTask(newTaskType, pPed);
        return pNewSubTask;
    }
    if (m_PedToKill)
        CTaskComplexGangLeader::DoGangAttackSpeech(pPed, m_PedToKill);
    return m_pSubTask;
}

// 0x647560
CTask* CTaskComplexKillPedOnFootMelee::CreateSubTask(int type, CPed* ped) {
    switch (type) {
        case 0x3fb:
            m_pauseTimer = -1;
            return new CTaskSimpleFightingControl(m_target, m_attackAngle, m_attackRange);
        case 0xca: {
            {
                CTaskSimpleStandStill still(0, 0, 0, 8.0f);
                still.ProcessPed(ped);
            }
            if (m_pauseTimer == -1)
                m_pauseTimer = gTimeMs;
            return new CTaskSimplePause(100);
        }
        case 0x38b:
            m_pauseTimer = -1;
            return new CTaskComplexSeekEntityStandard(m_target, 50000, 1000, 1.0f, 2.0f, 2.0f, 1, 1);
        case 0xf4: {
            m_pauseTimer = -1;
            CTaskComplexSequence* seq = new CTaskComplexSequence;
            seq->AddTask(new CTaskComplexTurnToFaceEntityOrCoord(m_target, 0.5f, 0.2f));
            seq->AddTask(new CTaskSimpleShakeFist);
            return seq;
        }
        case 0xcb:
            m_pauseTimer = -1;
            return new CTaskSimpleStandStill(2000, 0, 0, 8.0f);
        case 0x516:
            m_pauseTimer = -1;
            return 0;
    }
    return 0;
}

// 0x647850
CTask* CTaskComplexKillPedOnFootMelee::ControlSubTask(CPed* ped) {
    CTask* result = m_pSubTask;
    ped->Say(0x59, 0, 1.0f, 0, 0, 0);
    if (m_bNewTarget)
        return CreateFirstSubTask(ped);
    if (!m_target || m_target->m_fHealth <= 0.0f) {
        result = 0;
    } else {
    switch (m_pSubTask->GetTaskType()) {
        case 0x3fb:
            if (m_target->m_physicalFlags & 0x100) {
                if (m_pSubTask->MakeAbortable(ped, 1, 0))
                    result = CreateSubTask(0xf4, ped);
            } else {
                CalculateSearchPositionAndRanges(ped);
                CVector* mine = EntityPos(ped);
                CVector d;
                d.x = m_targetPos.x - mine->x;
                d.y = m_targetPos.y - mine->y;
                d.z = m_targetPos.z - mine->z;
                double r = m_attackRange;
                if (d.MagnitudeSqr() > r * r && m_pSubTask->MakeAbortable(ped, 1, 0)) {
                    if (!(ped->m_nPedFlags & 0x200000))
                        result = CreateSubTask(0x38b, ped);
                    else
                        result = CreateSubTask(0xca, ped);
                }
            }
            break;
        case 0x38b:
        case 0xca:
            if (m_target->m_physicalFlags & 0x100) {
                if (m_pSubTask->MakeAbortable(ped, 1, 0))
                    result = CreateSubTask(0xf4, ped);
            } else {
                CalculateSearchPositionAndRanges(ped);
                CVector* mine = EntityPos(ped);
                CVector d;
                d.x = m_targetPos.x - mine->x;
                d.y = m_targetPos.y - mine->y;
                d.z = m_targetPos.z - mine->z;
                double r = m_arriveRange;
                if (d.MagnitudeSqr() < r * r && m_pSubTask->MakeAbortable(ped, 1, 0))
                    result = CreateSubTask(0x3fb, ped);
            }
            break;
        case 0xf4:
        case 0xcb:
            if (!(m_target->m_physicalFlags & 0x100) && m_pSubTask->MakeAbortable(ped, 1, 0))
                result = CreateSubTask(0x3fb, ped);
            break;
    }
    }
    return result;
}

// This unit inlines the CTaskSimpleGunControl ctor (0x63eff0 is its out-of-line copy, in another unit).
__forceinline CTaskSimpleGunControl::CTaskSimpleGunControl(CEntity* e, CVector* pos, CVector* movePos,
                                                         unsigned char c, short d, int time)
    : m_targetPos(0.0f, 0.0f, 0.0f), m_moveTarget(0.0f, 0.0f, 0.0f) {
    field_8 = 0;
    m_targetEntity = e;
    if (e)
        e->RegisterReference(&m_targetEntity);
    m_firingTask = c;
    m_burstAmmoCnt = d;
    m_attackIntervalMult = 1.0f;
    m_nextAtkTimeMs = 0;
    m_leisureDurMs = time;
    command_changed = 1;
    field_39 = 0;
}

// 0x647ae0
CTask* CTaskComplexKillPedOnFootArmed::CreateSubTask(int type, CPed* ped) {
    CWeapon* wpn = &ped->m_weapons[ped->m_currentWeaponSlot];
    int weapon = wpn->type;
    CWeaponInfo* info = GetWeaponInfo(weapon, ped->GetCurrentWeaponSkill());
    CTask* result;
    switch (type) {
        case 0x3fc: {
            if ((char)(info->flags >> 8) & 1) {
                result = new CTaskSimpleThrowControl(m_target, 0);
            } else {
                char cmd = 3;
                if (!LineOfSightClearForAttack(ped))
                    cmd = 0;
                CTaskSimpleGunControl* gc = new CTaskSimpleGunControl(m_target, (CVector*)0, (CVector*)0, (unsigned char)cmd, (short)5, -1);
                gc->field_3a = m_aimImmediate != 0; // sic: also when the allocation failed
                m_aimImmediate = 0;
                unsigned now = gTimeMs;
                field_10 = (int)((float)((float)(rand() & 0xffff) * 3.0517578125e-05) * 4000.0) + now + 4000;
                if (FindPedGroupOf(ped))
                    ped->Say(0xcf, 0, 1.0f, 0, 0, 0);
                result = gc;
            }
            field_14 = gTimeMs;
            m_losBlockedTime = 0;
            break;
        }
        case 0xcb:
            result = new CTaskSimpleStandStill(*(volatile const int*)&gStandStillTime, 0, 0, 8.0f);
            break;
        case 0xca: {
            {
                CTaskSimpleStandStill still(0, 0, 0, 8.0f);
                still.ProcessPed(ped);
            }
            result = new CTaskSimplePause(100);
            break;
        }
        case 0x19f:
            result = new CTaskSimpleDuck(0, (unsigned short)m_lengthOfDuck, -1);
            break;
        case 0x38b: {
            float t;
            if (field_58 == 0)
                t = 0.0f;
            else
                t = (float)(gTimeMs - field_58);
            CTask* task;
            if (g_fMinTime > t) {
                task = new CTaskComplexSeekEntityStandard(m_target, 50000, 1000, 6.0f, 2.0f, 2.0f, 1, 1);
            } else if (t > 8000.0) {
                CVector* mine = EntityPos(ped);
                CVector* his = EntityPos(m_target);
                CVector d;
                d.x = his->x - mine->x;
                d.y = his->y - mine->y;
                d.z = 0.0f;
                d.Normalise();
                CVector side(-d.y, d.x, 0.0f);
                side.x = side.x * 1.5;
                side.y = side.y * 1.5;
                side.z = side.z * 1.5;
                his = EntityPos(m_target);
                CVector left;
                left.x = side.x + his->x;
                left.y = his->y + side.y;
                left.z = his->z + side.z;
                his = EntityPos(m_target);
                CVector right;
                right.x = his->x - side.x;
                right.y = his->y - side.y;
                right.z = his->z - side.z;
                if (IsLineOfSightClear(EntityPos(m_target), &left, 1, 1, 0, 0, 1, 0, 0))
                    task = new CTaskComplexGoToPointAndStandStill(6, &left, 0.5f, 2.0f, 0, 0);
                else if (IsLineOfSightClear(EntityPos(m_target), &right, 1, 1, 0, 0, 1, 0, 0))
                    task = new CTaskComplexGoToPointAndStandStill(6, &right, 0.5f, 2.0f, 0, 0);
                else
                    task = new CTaskComplexSeekEntityStandard(m_target, 50000, 1000, 1.0f, 2.0f, 2.0f, 1, 1);
            } else {
                float r = (float)(6.0 - (t - 3000.0) * 5.0 / 5000.0);
                task = new CTaskComplexSeekEntityStandard(m_target, 50000, 1000, r, 2.0f, 2.0f, 1, 1);
            }
            result = task;
            if (m_target && m_target->IsPlayer()) {
                if (ped->m_pedType == 6) {
                    if (FindPlayerWanted(-1)->m_NumCopsInPursuit > 1) {
                        if (ped->Say(0x2b, 0, 1.0f, 0, 0, 0) >= 0)
                            m_target->Say(0x2c, 0xdac, 1.0f, 0, 0, 0);
                    } else if (ped->Say(0xc7, 0, 1.0f, 0, 0, 0) >= 0) {
                        m_target->Say(0x2c, 0xdac, 1.0f, 0, 0, 0);
                    }
                } else if (FindPedGroupOf(ped)) {
                    ped->Say(0x2b, 0, 1.0f, 0, 0, 0);
                }
            }
            break;
        }
        case 0x516:
            result = 0;
            break;
        default:
            result = 0;
            break;
    }
    return result;
}
static inline float VehicleHeading(CEntity* veh) {
    if (veh->m_matrix)
        return atan2(-veh->m_matrix->up.x, veh->m_matrix->up.y);
    return veh->m_placement.heading;
}

// 0x648750
// Loads the anim block, blends in the drive-by anim and returns whether the shot is ready.
bool CTaskSimpleGangDriveBy::ManageAnim(CPed* ped) {
    CAnimBlock* block = gAnimAssocGroups[m_nRequiredAnimGroup].block;
    if (!block)
        block = CAnimManager::GetAnimationBlock(CAnimManager::GetAnimBlockName(m_nRequiredAnimGroup));
    int blockIdx = block - gAnimBlocks;
    if (block->isLoaded != 1) {
        RequestModel(blockIdx + 25575, 8);
        return false;
    }
    if (!m_bAnimsReferenced) {
        CAnimManager::AddAnimBlockRef(blockIdx);
        m_bAnimsReferenced = 1;
    }
    int animId = m_nRequiredAnimID;
    if (animId == 0xbf && !m_pAnimAssoc)
        return false;

    if ((!m_pAnimAssoc && m_nAttackTimer <= 0 && m_bInWeaponRange) ||
        (m_pAnimAssoc && m_pAnimAssoc->animId != animId &&
         (m_nNextCommand == 1 || m_nNextCommand == 2 || m_nNextCommand == 3) &&
         m_nLastCommand < 4)) {
        bool replacing = false;
        if (m_pAnimAssoc) {
            m_pAnimAssoc->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
            m_pAnimAssoc->flags &= ~1;
            replacing = true;
        }
        m_pAnimAssoc = CAnimManager::BlendAnimation(ped->m_rwObject, m_nRequiredAnimGroup, m_nRequiredAnimID, 4.0f);
        m_pAnimAssoc->SetDeleteCallback(CTaskSimpleGangDriveBy::FinishAnimGangDriveByCB, this);
        if (m_nNextCommand == 3 && m_nBurstShots <= 1) {
            // Preserve the unsigned word read before the signed argument conversion.
            unsigned short clip = m_pWeaponInfo->clipSize;
            m_nBurstShots = (char)RandomRange(2, (short)clip);
        }
        if (replacing) {
            m_pAnimAssoc->SetCurrentTime(CTaskSimpleGangDriveBy::ANIM_LOOP_START);
            m_pAnimAssoc->flags &= ~1;
            m_nNextCommand = 0;
            m_nLastCommand = 1;
            if (!ped->IsPlayer())
                m_nAttackTimer = 100;
        } else {
            m_nLastCommand = m_nNextCommand;
            m_nNextCommand = 0;
        }
    }
    CAnimBlendAssociation* anim = m_pAnimAssoc;
    if (anim && anim->blendAmount > 0.8999999761581421 && anim->blendDelta >= 0.0f)
        return true;
    return false;
}

// 0x6481d0
void CTaskSimpleGangDriveBy::SetupStaticAnimForNPC(CPed* ped) {
    float range = m_pWeaponInfo->range;
    CVector d;
    CEntity* target = m_pTargetEntity;
    if (target) {
        CVector* mine = EntityPos(ped);
        if (!target->m_matrix) {
            target->AllocateMatrix();
            target->m_placement.UpdateMatrix(target->m_matrix);
        }
        CVector p;
        CVector* tp = MultiplyMatrixWithVector(&p, target->m_matrix, &m_vecCoords);
        d = *tp - *mine;
    } else {
        CVector* mine = EntityPos(ped);
        d = m_vecCoords - *mine;
    }
    float dist = sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    float ang = atan2(-d.x, d.y);
    ang = ang - VehicleHeading((CEntity*)ped->m_pVehicle);
    if (ang > PI)
        ang = (ang - TWO_PI);
    else if (ang < -PI)
        ang = (ang + TWO_PI);
    m_bInRangeToShoot = 0;
    m_bInWeaponRange = range > dist ? 1 : 0;
    if (!m_bReachedAbortRange) {
        if (m_fAbortRange > dist)
            m_bReachedAbortRange = 1;
    } else if (m_fAbortRange < dist) {
        m_nNextCommand = 7;
        return;
    }
    if (m_pTargetEntity) {
        CEntity* t = m_pTargetEntity;
        if (t->m_type == 3 && !(0.0f < ((CPed*)t)->m_fHealth)) {
            m_nNextCommand = 7;
            return;
        }
        if (t->m_type == 2 && !(0.0f < ((CVehicle*)t)->m_fHealth)) { // the vehicle's health
            m_nNextCommand = 7;
            return;
        }
    }
    CVector* mine = EntityPos(ped);
    CVector at;
    at.x = mine->x + d.x;
    at.y = mine->y + d.y;
    at.z = mine->z + d.z;
    if (!CheckIfThereNoObstaclesForFiring(ped, &at)) {
        m_bInRangeToShoot = 0;
        return;
    }
    char side = m_nDrivebyStyle;
    char quad = -1;
    char lr = 0;
    char fb = 0;
    if (side != 0 && side != 1 && side != 5 && side != 6) {
        float a = (ang + QUARTER_PI);
        if (a < 0.0f)
            a = (a + TWO_PI);
        quad = (char)(int)(a / HALF_PI);
        if ((PI / 12.0f) < ang && 2.8797934f > ang)
            lr = -1;
        else if (-(PI / 12.0f) > ang && -2.8797934f < ang)
            lr = 1;
        if (1.3089969f > ang && -1.3089969f < ang)
            fb = -1;
        else if (ang > (PI * 7.0f / 12.0f) && ang < -(PI * 7.0f / 12.0f)) // sic: never both
            fb = 1;
    }
    char cmd = -1;
    switch (side) {
        case 0: cmd = 1; break;
        case 1: cmd = 3; break;
        case 2:
        case 3:
        case 4:
            if (m_nRequiredAnimID == 0xbf) {
                if (side == 2)
                    cmd = 1;
                else if (side == 3)
                    cmd = 3;
                else if (lr == -1)
                    cmd = 1;
                else if (lr == 1)
                    cmd = 3;
            } else if (quad == 1) {
                cmd = quad;
            } else if (quad == 3) {
                cmd = quad;
            }
            break;
        case 5: cmd = 0; break;
        case 6: cmd = 2; break;
        case 7:
            if (m_nRequiredAnimID == 0xbf) {
                if (fb == -1)
                    cmd = 0;
                else if (fb == 1)
                    cmd = 2;
            } else if (quad == 0) {
                cmd = 0;
            } else if (quad == 2) {
                cmd = quad;
            }
            break;
        case 8: cmd = quad; break;
    }
    switch (cmd) {
        case 0:
            m_nRequiredAnimID = m_bSeatRHS ? 0xed : 0xe9;
            if (range > dist && !(ang < -QUARTER_PI) && !(ang > QUARTER_PI))
                m_bInRangeToShoot = 1;
            break;
        case 1:
            m_nRequiredAnimID = m_bSeatRHS ? 0xec : 0xe7;
            if (range > dist && !(ang < QUARTER_PI) && !(ang > (PI * 3.0f / 4.0f)))
                m_bInRangeToShoot = 1;
            break;
        case 2:
            m_nRequiredAnimID = m_bSeatRHS ? 0xee : 0xea;
            if (range > dist && (-(PI * 3.0f / 4.0f) <= ang || !(ang > (PI * 3.0f / 4.0f))))
                m_bInRangeToShoot = 1;
            break;
        case 3:
            m_nRequiredAnimID = m_bSeatRHS ? 0xeb : 0xe8;
            if (range > dist && !(-(PI * 3.0f / 4.0f) > ang) && !(ang > -QUARTER_PI))
                m_bInRangeToShoot = 1;
            break;
    }
}

// (hand-bone muzzle, aim point on the vehicle box by side, gun flash 250)
// 0x648900
// Fires the drive-by shot. The aim line runs from the muzzle (the weapon's fire offset through the ped's hand bone) to the
// target (the camera's aim line for a player in cam modes 0x31 / 0x37, else the target entity / offset). The aim point is
// where that line leaves the vehicle's bounding box on the side the ped shoots to (right, left, back, else front), or the
// muzzle when the line does not head that way.
void CTaskSimpleGangDriveBy::FireGun(CPed* ped) {
    CVector muzzle = m_pWeaponInfo->m_vecFireOffset;
    void* hier = GetAnimHierarchyFromSkinClump(ped->m_rwObject);
    int bone = RpHAnimIDGetIndex((RpHAnimHierarchy *)hier, ped->m_apBones[6]->nodeId);
    RwV3dTransformPoints(&muzzle, &muzzle, 1, (const RwMatrix *)(RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)hier) + bone));

    CVehicle* veh = ped->m_pVehicle;
    CColModel* box = gModelInfos[veh->m_modelIndex]->m_pColModel;
    CVector* vehPos = veh->m_matrix == nullptr ? (CVector*)&veh->m_placement
                                               : &veh->m_matrix->pos;
    CVector dir;
    dir.x = muzzle.x - vehPos->x;
    dir.y = muzzle.y - vehPos->y;
    dir.z = muzzle.z - vehPos->z;

    CVector aim; // the aim direction
    CVector aimPoint;
    if (ped->IsPlayer()) {
        float range = 20.0f;
        CCam* cam = &gCamera.m_cams[gCamera.m_nActiveCam];
        unsigned short mode = cam->m_nMode;
        if (mode == 0x31) {
            CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
            CVector* src = cam->GetSource();
            CVector d = CVector(pp->x - src->x, pp->y - src->y, pp->z - src->z);
            range = sqrt(d.y * d.y + d.x * d.x + d.z * d.z);
            range = (float)(range + 20.0);
        } else if (mode != 0x37) {
            return;
        }
        CVector start;
        gCamera.Find3rdPersonCamTargetVector(range, muzzle, &start.x, &aim.x);
        aim.x = aim.x - muzzle.x;
        aim.y = aim.y - muzzle.y;
        aim.z = aim.z - muzzle.z;
        ped->m_playerData->m_fAttackButtonCounter = 0.0f;
    } else {
        CEntity* target = m_pTargetEntity;
        if (target) {
            if (!target->m_matrix) {
                target->AllocateMatrix();
                target->m_placement.UpdateMatrix(target->m_matrix);
            }
            CVector p;
            CVector* tp = MultiplyMatrixWithVector(&p, target->m_matrix, &m_vecCoords);
            aim.x = tp->x - muzzle.x;
            aim.y = tp->y - muzzle.y;
            aim.z = tp->z - muzzle.z;
        } else {
            aim.x = m_vecCoords.x - muzzle.x;
            aim.y = m_vecCoords.y - muzzle.y;
            aim.z = m_vecCoords.z - muzzle.z;
        }
    }
    aim.Normalise();

    aimPoint = muzzle;
    CMatrix* vm;
    float d;
    unsigned short animId = m_pAnimAssoc ? (unsigned short)m_pAnimAssoc->animId : 0;
    if ((m_pAnimAssoc && (animId == 0xe7 || animId == 0xec)) || m_nFakeShootDirn == 1) {
        // right side: the plane x = min.x - 0.2 in the vehicle's frame
        vm = ped->m_pVehicle->m_matrix;
        d = vm->right.y * aim.y + vm->right.x * aim.x + vm->right.z * aim.z;
        d = -d;
        if (d > 0.1f) {
            float S = vm->right.y * dir.y + vm->right.x * dir.x + vm->right.z * dir.z;
            float X = (float)(box->m_vecMin.x - S - 0.2f);
            float f = X / d;
            aimPoint.x = aim.x * f + muzzle.x;
            aimPoint.y = aim.y * f + muzzle.y;
            aimPoint.z = aim.z * f + muzzle.z;
        }
    } else if ((m_pAnimAssoc && (animId == 0xeb || animId == 0xe8)) || m_nFakeShootDirn == 3) {
        // left side: the plane x = max.x + 0.2
        vm = ped->m_pVehicle->m_matrix;
        d = vm->right.y * aim.y + vm->right.x * aim.x + vm->right.z * aim.z;
        if (d > 0.1f) {
            float S = vm->right.y * dir.y + vm->right.x * dir.x + vm->right.z * dir.z;
            float X = (float)(box->m_vecMax.x - S + 0.2f);
            float f = X / d;
            aimPoint.x = aim.x * f + muzzle.x;
            aimPoint.y = aim.y * f + muzzle.y;
            aimPoint.z = aim.z * f + muzzle.z;
        }
    } else if ((m_pAnimAssoc && (animId == 0xea || animId == 0xee)) || m_nFakeShootDirn == 2) {
        // back: the plane y = min.y - 0.2 (the matrix's up row is the vehicle's heading)
        vm = ped->m_pVehicle->m_matrix;
        d = vm->up.y * aim.y + vm->up.x * aim.x + vm->up.z * aim.z;
        d = -d;
        if (d > 0.1f) {
            float S = vm->up.y * dir.y + vm->up.x * dir.x + vm->up.z * dir.z;
            float X = (float)(box->m_vecMin.y - S - 0.2f);
            float f = X / d;
            aimPoint.x = aim.x * f + muzzle.x;
            aimPoint.y = aim.y * f + muzzle.y;
            aimPoint.z = aim.z * f + muzzle.z;
        }
    } else {
        // front: the plane y = max.y + 0.2
        vm = ped->m_pVehicle->m_matrix;
        d = DotProduct(aim, vm->up);
        if (d > 0.1f) {
            float X = (float)((double)box->m_vecMax.y - DotProduct(dir, vm->up) + 0.2f);
            float f = X / d;
            aimPoint.x = aim.x * f + muzzle.x;
            aimPoint.y = aim.y * f + muzzle.y;
            aimPoint.z = aim.z * f + muzzle.z;
        }
    }

    ped->m_pedIK.m_flags |= 1;
    CEntity* target = m_pTargetEntity;
    CWeapon* weapon = &ped->m_weapons[ped->m_currentWeaponSlot];
    if (m_vecCoords.x == 0.0f && m_vecCoords.y == 0.0f && m_vecCoords.z == 0.0f) {
        weapon->Fire(ped, &muzzle, &muzzle, target, 0, &aimPoint);
    } else {
        CVector tgtOff = m_vecCoords;
        if (target) {
            if (!target->m_matrix) {
                target->AllocateMatrix();
                target->m_placement.UpdateMatrix(target->m_matrix);
            }
            tgtOff = *MultiplyMatrixWithVector(&aim, target->m_matrix, &tgtOff);
        }
        weapon->Fire(ped, &muzzle, &muzzle, target, &tgtOff, &aimPoint);
    }
    ped->DoGunFlash(gGunFlashDurationMs, 0);
}


// the vehicle's heading: atan2(-up.x, up.y) of its matrix, else the placement's
static inline float VehHeading_6452(CVehicle* v) {
    return v->m_matrix ? atan2(-v->m_matrix->up.x, v->m_matrix->up.y) : v->m_placement.heading;
}

// 0x648fd0
// Points the ped's arm (the member at +0x50c, 0x619b30) at the shot's target `off`: the target is the aim line's end
// for a player (cam modes 0x31 / 0x37), else the target entity's bone / position / the offset field_38 through its matrix.
void CTaskSimpleGangDriveBy::AimGun(CPed* ped) {
    CVector off = CVector(0.0f, 0.0f, 0.0f);
    ped->m_pedIK.m_flags &= 0xfffffffb;
    float pitch = 0.0f;
    if (ped->IsPlayer()) {
        float range = 20.0f;
        CCam* cam = &gCamera.m_cams[gCamera.m_nActiveCam];
        unsigned short mode = cam->m_nMode;
        if (mode == 0x31) {
            CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
            CVector* src = cam->GetSource();
            CVector d = CVector(pp->x - src->x, pp->y - src->y, pp->z - src->z);
            range = sqrt(d.y * d.y + d.x * d.x + d.z * d.z);
            range = (float)(range + 20.0);
        } else if (mode != 0x37) {
            return;
        }
        CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        CVector w = CVector(pp->x, pp->y, (float)(pp->z + 0.699999988079071));
        gCamera.Find3rdPersonCamTargetVector(range, w, &w.x, &off.x);
    } else {
        CEntity* t = m_pTargetEntity;
        bool zero = m_vecCoords.x == 0.0f && m_vecCoords.y == 0.0f && m_vecCoords.z == 0.0f;
        if (t) {
            if (zero) {
                if ((t->m_typeStatus & 7) == 3) {
                    ((CPed*)t)->GetBonePosition(&off, 3, false);
                } else {
                    CVector* tp = t->m_matrix ? &t->m_matrix->pos : (CVector*)&t->m_placement;
                    off = *tp;
                }
            } else {
                if (!t->m_matrix) {
                    t->AllocateMatrix();
                    t->m_placement.UpdateMatrix(t->m_matrix);
                }
                CVector p;
                CVector* tp = MultiplyMatrixWithVector(&p, t->m_matrix, &m_vecCoords);
                off = *tp;
            }
        } else if (!zero) {
            off = m_vecCoords;
        }
    }
    CVector bone = CVector(0.0f, 0.0f, 0.0f);
    ped->GetBonePosition(&bone, 0x16, false);
    CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    bone.x = pp->x;
    bone.y = pp->y;
    float ang = GetRadianAngleBetweenPoints(off.x, off.y, bone.x, bone.y);
    CVehicle* veh = ped->m_pVehicle;
    if (veh && veh->m_nVehicleType == 9) {
        float dx = bone.x - off.x;
        float dy = bone.y - off.y;
        float dist = sqrt(dx * dx + dy * dy);
        pitch = GetRadianAngleBetweenPoints(off.z, dist, bone.z, 0.0f);
        float s = sin(ang - VehHeading_6452(veh));
        pitch = s * ((CBike*)veh)->m_leanAngle + pitch;
        float c = cos(ang - VehHeading_6452(veh));
        float t = veh->m_matrix->up.z; // sic: no null check, as in the original
        float v1 = (-1.0 <= t) ? t : -1.0f;
        float v2 = (v1 <= 1.0) ? ((t >= -1.0) ? t : -1.0f) : 1.0f;
        pitch = asin(v2) * c + pitch; // 0x8545b0 (_CIasin: name from its use as the pitch)
    }
    bool flag = false;
    unsigned short anim = (unsigned short)m_pAnimAssoc->animId;
    if (anim == 0xe7 || anim == 0xec) {
        flag = true;
        ang = (float)(ang - 1.5707963705062866);
        pitch = (float)(pitch * -1.0);
    } else if (anim == 0xeb || anim == 0xe8) {
        flag = true;
        ang = (float)(ang + 1.5707963705062866);
    } else if (anim == 0xea || anim == 0xee) {
        ang = (float)(ang - 3.1415927410125732);
        pitch = (float)(pitch * -1.0);
    }
    ped->m_pedIK.PointGunInDirection(ang, pitch, flag, -1.0f);
}

// 0x649510
CTask* CTaskComplexDestroyCar::CreateSubTask(int type, CPed* ped) {
    switch (type) {
        case 0x2c0:
            return new CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, 1, 0);
        case 0x3ec:
            return new CTaskComplexDestroyCarMelee(m_VehicleToDestroy);
        case 0x3ed:
            return new CTaskComplexDestroyCarArmed(m_VehicleToDestroy, field_14, field_18, field_1c);
        case 0x516:
            return 0;
    }
    return 0;
}

// 0x649620
CTask* CTaskComplexDestroyCar::ControlSubTask(CPed* ped) {
    // the vehicle's float at +0x4c0 must be positive
    if (!m_VehicleToDestroy || m_VehicleToDestroy->m_fHealth <= 0.0f) // DestroyCar: field_10 is the vehicle
        return 0;
    if (field_c)
        return CreateFirstSubTask(ped);
    int next;
    switch (m_pSubTask->GetTaskType()) {
        case 0x3ec:
            if (ped->m_weapons[ped->m_currentWeaponSlot].IsTypeMelee())
                return m_pSubTask;
            next = 0x3ed;
            break;
        case 0x3ed: {
            if (ped->m_weapons[ped->m_currentWeaponSlot].total != 0)
                return m_pSubTask;
            if (ped->IsPlayer())
                return m_pSubTask;
            int i;
            for (i = 0; i < 13; i++) {
                if (ped->m_weapons[i].total > 0) {
                    ped->SetCurrentWeaponSlot(i);
                    break;
                }
            }
            if (i != 13)
                return m_pSubTask;
            ped->SetCurrentWeaponSlot(0);
            next = 0x3ec;
            break;
        }
        default:
            return m_pSubTask;
    }
    if (m_pSubTask->MakeAbortable(ped, 1, 0))
        return CreateSubTask(next, ped);
    return m_pSubTask;
}

// The deleting dtors 0x6494a0, 0x649740, 0x649f70, 0x64a790, 0x64aa20 and 0x64aa90 (each with its ~ inlined) are
// annotated in src/Tasks/TaskTypes/TaskComplexKillPedOnFoot.cpp, which defines those dtors: one definition per dtor (the 64-bit
// link sees both files), and the ??_G sits with the dtor's body (probably one original object with this range).

// 0x649840
CTask* CTaskComplexDestroyCarMelee::CreateSubTask(int type, CPed* a) {
    switch (type) {
        case 0x3fb:
            m_PauseTimer = -1;
            return new CTaskSimpleFightingControl(m_VehToDestroy, m_MaxAtkAngleRad, m_MaxAtkRange);
        case 0xca: {
            {
                CTaskSimpleStandStill stand(0, false, false, 8.0f);
                stand.ProcessPed(a);
            }
            if (m_PauseTimer == -1)
                m_PauseTimer = (int)gTimeMs;
            return new CTaskSimplePause(100);
        }
        case 0x387:
            m_PauseTimer = -1;
            return new CTaskComplexGoToPointAndStandStill(6, &m_VehPos, 0.25f, 0.5f, 0, 0);
        case 0x38b:
            m_PauseTimer = -1;
            // shortcut: the sub-task is returned through a cast, the stand-in struct is not a CTask
            return (CTask*)new CSeekStandard((CEntity*)m_VehToDestroy, 0xc350, 0x3e8, 1.0f, 2.0f, 2.0f, 1, 1);
        case 0x516:
            m_PauseTimer = -1;
            return 0;
    }
    return 0;
}

// 0x6497b0
void CTaskComplexDestroyCarMelee::CalculateSearchPositionAndRanges(CEntity* e) {
    m_VehPos = *EntityPos(m_VehToDestroy);
    CVector* p = EntityPos(((void*)e));
    CVector d;
    d.x = p->x - m_VehPos.x;
    d.y = p->y - m_VehPos.y;
    CBaseModelInfo* model = gModelInfos[((CEntity*)m_VehToDestroy)->m_modelIndex];
    float z = (float)(model->m_pColModel->m_boundSphere.m_radius + 0.3499999940395355);
    m_MaxAtkRange = z;
    m_MaxArriveRange = z;
    this->m_MaxAtkAngleRad = atan2(d.x, -d.y);
}


// 0x649b00
void CTaskComplexDestroyCarArmed::CalculateSearchPositionAndRanges(CPed* p) {
    CVector* a = EntityPos(((void*)p));
    *(CVector*)&field_14[0] = *a;
    CVector* b = EntityPos((void*)m_VehToDestroy);
    *(CVector*)&field_14[3] = *b;
    *(CVector*)&field_14[6] = *(CVector*)&field_14[3] - *(CVector*)&field_14[0];
    m_PedVehDist = sqrt(field_14[6] * field_14[6] + field_14[7] * field_14[7] + field_14[8] * field_14[8]);
    CPed* ped = p;
    int weapon = ped->m_weapons[ped->m_currentWeaponSlot].type;
    CWeaponInfo* info = GetWeaponInfo(weapon, ped->GetCurrentWeaponSkill());
    field_14[9] = info->range * 0.5f;
    m_fWeaponRangeClamped = field_14[9] * 0.9f < 0.8f ? 0.8f : field_14[9] * 0.9f;
    field_14[9] *= 1.1f;
}

// This unit inlines the CTaskSimplePause ctor (0x494050 is its out-of-line copy, in another unit): 0x649c20 has it inline.
inline CTaskSimplePause::CTaskSimplePause(int duration) : m_PauseIntervalMs(duration) {}

// This unit inlines the CTaskSimpleGunControl ctor that 0x649c20 builds (the original never calls 0x63eff0 there).
__forceinline CTaskSimpleGunControl::CTaskSimpleGunControl(CEntity* e, int)
    : m_targetPos(0.0f, 0.0f, 0.0f), m_moveTarget(0.0f, 0.0f, 0.0f) {
    field_8 = 0;
    m_targetEntity = e;
    if (e)
        e->RegisterReference(&m_targetEntity);
    m_burstAmmoCnt = 5;
    m_firingTask = 3;
    m_attackIntervalMult = 1.0f;
    m_nextAtkTimeMs = 0;
    m_leisureDurMs = 5000;
    command_changed = 1;
    field_39 = 0;
}

// 0x649c20
void* CTaskComplexDestroyCarArmed::CreateSubTask(int a, CPed* p) {
    // the original takes the type first and the ped second
    switch (a) {
        case 0x3fc: {
            CPed* ped = p;
            CWeapon* wpn = &ped->m_weapons[ped->m_currentWeaponSlot];
            int weapon = wpn->type;
            CWeaponInfo* info = GetWeaponInfo(weapon, ped->GetCurrentWeaponSkill());
            if ((char)(info->flags >> 8) & 1)
                return new CTaskSimpleThrowControl((CEntity*)m_VehToDestroy, 0);
            return new CTaskSimpleGunControl((CEntity*)m_VehToDestroy, 0);
        }
        case 0xca:
            return new CTaskSimplePause(100);
        case 0x387:
            return new CTaskComplexGoToPointAndStandStill(6, (CVector*)&field_14[3], 0.5f, 2.0f, 0, 0);
        case 0x38b:
            return new CSeekStandard((CEntity*)m_VehToDestroy, 50000, 1000, 1.0f, 2.0f, 2.0f, 1, 1);
        case 0x516:
            return 0;
    }
    return 0;
}

// 0x649ea0
CTask* CTaskComplexDestroyCarArmed::ControlSubTask(CPed* p0) {
    if (!m_VehToDestroy)
        return 0;
    CTask* res = m_pSubTask;
    if (field_c) // +0xc a bool
        return CreateFirstSubTask(p0);
    if (m_VehToDestroy->m_fHealth <= 0.0f) {
        res = 0;
    } else {
        switch (m_pSubTask->GetTaskType()) {
            case 0x387:
                CalculateSearchPositionAndRanges(p0);
                if (m_PedVehDist < field_4c)
                    goto hit; // sic: the original's two tests share one tail
                break;
            case 0x38b:
                CalculateSearchPositionAndRanges(p0);
                break;
            default:
                goto done;
        }
        if (m_PedVehDist < field_14[9] || (p0->m_nPedFlags & 0x200000)) {
        hit:
            p0->SetMoveState(1);
            res = (CTask*)CreateSubTask(0x3fc, p0);
        }
    done:;
    }
    return res;
}

static __forceinline CTask* KillAllThreats_CreateKillPedTask(CTaskComplexKillAllThreats* self, CPed* threat) {
    return new CTaskComplexKillPedOnFoot(threat, -1, self->field_c, self->field_10, self->field_14, 1);
}
// 0x64a320
CTask* CTaskComplexKillAllThreats::CreateNextSubTask(CPed* p) {
    CPed* threat = 0;
    switch (m_pSubTask->GetTaskType()) {
        case 1000:
            threat = FindFirstThreat(p);
            if (threat)
                return new CTaskComplexKillPedOnFoot(threat, -1, field_c, field_10, field_14, 1);
            break;
        case 0xcb:
            return 0;
    }
    return (CTask*)threat;
}
static inline CPed* KillAllThreats_FindFirstThreat(CPed* ped) {
    CPed* found = 0;
    CPedAcquaintanceScanner scan;
    scan.m_timer.start = 0;
    scan.m_timer.length = 0;
    scan.m_timer.set = 0;
    scan.m_timer.reset = 0;
    scan.m_bScanAllowedScriptPed = 1;
    scan.m_bScanAllowedInVehicle = 0;
    scan.m_bScanAllowedScriptedTask = 0;
    int idx;
    scan.FindClosestAcquaintance(ped, 4, ped->m_intelligence->m_pedScanner.m_apEntities, 0x10, &found, &idx);
    return found;
}
// 0x64a3e0
CTask* CTaskComplexKillAllThreats::CreateFirstSubTask(CPed* p) {
    CPed* threat = KillAllThreats_FindFirstThreat(p);
    if (threat != 0) {
        return new CTaskComplexKillPedOnFoot(threat, -1, field_c, field_10, field_14, 1);
    }
    return new CTaskSimpleStandStill(0, false, false, 8.0f);
}
// 0x649fe0
CTask* CTaskComplexRoadRage::CreateSubTask(int type, CPed* ped) {
    if (!m_rageWith)
        return 0;
    switch (type) {
        case 1000:
            return new CTaskComplexKillPedOnFoot(m_rageWith, -1, 0, 0, 0, 1);
        case 0x2c0:
            return new CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, 1, 0);
        case 0x398:
            return new CTaskComplexTurnToFaceEntityOrCoord(m_rageWith, 0.5f, 0.2f);
        case 0x12e:
            return new CTaskSimpleShakeFist();
        case 0x38b:
            if (m_rageWith->m_pVehicle) {
                CBaseModelInfo* model = gModelInfos[((CEntity*)m_rageWith->m_pVehicle)->m_modelIndex];
                CColModel* col = model->m_pColModel;
                float r = col->m_boundSphere.m_radius;
                return new CSeekStandard((CEntity*)m_rageWith->m_pVehicle, 20000, 1000, r + (float)1.0, 2.0f, 2.0f, 1, 1);
            }
            return new CTaskComplexKillPedOnFoot(m_rageWith, -1, 0, 0, 0, 1);
        case 0x3eb:
            if (m_rageWith->m_pVehicle)
                return new CTaskComplexDestroyCar(m_rageWith->m_pVehicle, 0, 0, 0);
            return new CTaskComplexKillPedOnFoot(m_rageWith, -1, 0, 0, 0, 1);
        case 0x2bd:
            return new CTaskComplexEnterCarAsDriver(ped->m_pVehicle);
        case 0x516:
            return 0;
    }
    return 0;
}

// Inline copy of CTaskComplexKillPedGroupOnFoot::CreateSubTask (0x6422e0) with the
// original's case order (EH state numbers: 0x3e8 = 0, 0x1a6 = 1, 0xc8 = 2).
static inline CTask* KillPedGroupOnFoot_CreateSubTask(CTaskComplexKillPedGroupOnFoot* self, int type, CPed* ped) {
    CTask* result = 0;
    switch (type) {
        case 0x3e8:
            result = new CTaskComplexKillPedOnFoot(self->m_currPedToKill, -1, 0, 0, 0, 1);
            break;
        case 0x1a6:
            result = new CTaskSimpleLookAbout(RandomRange(3000, 4000));
            break;
        case 0xc8:
            result = new CTaskSimpleNone;
            break;
        case 0x516:
            return 0;
    }
    return result;
}

// 0x64a550
CTask* CTaskComplexKillPedGroupOnFoot::CreateNextSubTask(CPed* p) {
    if (m_currPedToKill) {
        m_currPedToKill->CleanUpOldReference((CEntity**)&m_currPedToKill);
        m_currPedToKill = 0;
    }
    CTask* result = 0;
    switch (m_pSubTask->GetTaskType()) {
        case 0xc8:
        case 0x1a6:
            result = KillPedGroupOnFoot_CreateSubTask(this, 0x516, p);
            break;
        case 1000:
            m_currPedToKill = ComputeNearestLivingGroupPed(p, 0);
            if (!m_currPedToKill)
                result = KillPedGroupOnFoot_CreateSubTask(this, 0x1a6, p);
            else {
                m_currPedToKill->RegisterReference((CEntity**)&m_currPedToKill);
                result = KillPedGroupOnFoot_CreateSubTask(this, 1000, p);
            }
            break;
    }
    return result;
}

// 0x64a680
CTask* CTaskComplexKillPedGroupOnFoot::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    if (m_currPedToKill == 0) {
        m_currPedToKill = ComputeNearestLivingGroupPed(ped, 0);
        if (!m_currPedToKill)
            return KillPedGroupOnFoot_CreateSubTask(this, 0xc8, p);
        m_currPedToKill->RegisterReference((CEntity**)&m_currPedToKill);
        return KillPedGroupOnFoot_CreateSubTask(this, 1000, p);
    }
    if (PedsInSameGroup(ped, m_currPedToKill))
        return KillPedGroupOnFoot_CreateSubTask(this, 0xc8, p);
    return KillPedGroupOnFoot_CreateSubTask(this, 1000, p);
}

// 0x64a810
// The stealth kill's per-frame step: plays the kill anim (0x15c/0x15d/0x15e by state) and, on the 0x15e one, applies
// the damage (a CDamageCalc and a CEventDamage on the victim's event group). The +0x8 flag, +0xc ped, +0x10 group
// index and +0x18 result are read straight from the object.
void CTaskSimpleStealthKill::ManageAnim(CPed* arg2) {
    int idx = this->m_animGrpId;
    CAnimBlock* grp = gAnimAssocGroups[idx].block;
    if (grp != 0 && grp->isLoaded != 0) {
        if (this->m_bKeepTargetAlive) {
            this->m_anim = CAnimManager::BlendAnimation(arg2->m_rwObject, idx, 0x15c, 8.0f);
        } else if (this->m_bIsFinished == 0) {
            this->m_anim = CAnimManager::BlendAnimation(arg2->m_rwObject, idx, 0x15d, 8.0f);
        } else {
            this->m_anim = CAnimManager::BlendAnimation(arg2->m_rwObject, idx, 0x15e, 8.0f);
            CPed* ent = this->m_target;
            CWeapon* wpn = &ent->m_weapons[(signed char)ent->m_currentWeaponSlot];
            CDamageCalc calc((CEntity*)ent, CDamageCalc::ms_fStealthKillDamage, wpn->type, 3, false);
            ent = this->m_target;
            wpn = &ent->m_weapons[(signed char)ent->m_currentWeaponSlot];
            int wpnType = wpn->type;
            CEventDamage ev((CEntity*)ent, gTimeMs, wpnType, 3, 0, false, (arg2->m_nPedFlags >> 8) & 1);
            if (ev.AffectsPed(arg2)) {
                calc.ComputeDamageResponse((CEntity*)arg2, &ev.response, true);
                ev.m_fAnimBlend = 8.0f;
                ev.m_bAnimAdded = 1;
                ev.m_nAnimGroup = this->m_animGrpId;
                ev.m_fAnimSpeed = 1.0f;
                ev.m_nAnimID = 0x15e;
                arg2->m_intelligence->AddEvent(&ev, false);
            }
        }
        m_anim->SetFinishCallback(CTaskSimpleStealthKill::FinishAnimStealthKillCB, this);
        this->m_bIsFinished = 1;
        return;
    }
#ifdef GTA_PORT
    // Port: the frame's ms truncated from gTimeStep (docs/fps T20, the stealth kill's 10 s limit): above 30 fps the
    // gTimeMs delta.
    this->field_1c += PortK() == 1.0f ? (int)(gTimeStep / 50.0 * 1000.0) : (int)(gTimeMs - gPrevTimeInMs);
#else
    this->field_1c += (int)(gTimeStep / 50.0 * 1000.0);
#endif
    if (10000 < this->field_1c)
        this->field_14 = 1;
}

// ??_G copies of dtors whose class lives in src/Tasks/TaskTypes/TaskComplexKillPedOnFoot.cpp: ctor and dtor are redefined `inline`
// (COMDAT, no link clash) so this TU emits the vtable and the deleting dtor with the dtor inlined.
inline CTaskComplexDestroyCarArmed::CTaskComplexDestroyCarArmed(CVehicle* veh, int a, int b, int c) {
    m_VehToDestroy = (CVehicle*)((intptr_t)veh);
    for (int i = 0; i < 10; i++)
        field_14[i] = 0.0f;
    field_58 = a;
    m_fWeaponRangeClamped = 0.0f;
    field_5c = b;
    m_PedVehDist = 0.0f;
    field_4c = 0.0f;
    field_3c = 0;
    field_44 = 0;
    m_bGotoPointAndStandStill = 0;
    field_54 = -1;
    field_60 = c;
    if (veh)
        ((CEntity*)(intptr_t)veh)->RegisterReference((CEntity**)&veh); // sic
}
#ifndef GTA_PORT // the port keeps one body: TaskComplexKillPedOnFoot.cpp
inline CTaskComplexDestroyCarArmed::~CTaskComplexDestroyCarArmed() {
    if (m_VehToDestroy) {
        m_VehToDestroy->CleanUpOldReference((CEntity**)&m_VehToDestroy);
        return;
    }
}
#endif
inline CTaskComplexKillPedGroupOnFoot::CTaskComplexKillPedGroupOnFoot(int group, CPed* ped) {
    m_grpId = group;
    m_currPedToKill = ped;
    if (ped)
        ped->RegisterReference((CEntity**)&m_currPedToKill);
}
#ifndef GTA_PORT // the port keeps one body: TaskComplexKillPedOnFoot.cpp
inline CTaskComplexKillPedGroupOnFoot::~CTaskComplexKillPedGroupOnFoot() {
    if (m_currPedToKill) {
        m_currPedToKill->CleanUpOldReference((CEntity**)&m_currPedToKill);
        return;
    }
}
#endif
// reference the inline ctors so the vtables and ??_G are emitted
CTask* Emit_CTaskComplexDestroyCarArmed(CVehicle* a, int b, int c, int d) { return new CTaskComplexDestroyCarArmed(a, b, c, d); }
CTask* Emit_CTaskComplexKillPedGroupOnFoot(int g, CPed* p) { return new CTaskComplexKillPedGroupOnFoot(g, p); }

// 0x649a90 target: ??_GCTaskComplexDestroyCarArmed@@UAEPAXI@Z
// 0x64a4e0 target: ??_GCTaskComplexKillPedGroupOnFoot@@UAEPAXI@Z

// 0x64c4b0
CTask* CTaskComplexKillPedOnFoot::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    if (!m_PedToKill) {
        ped->m_nThirdPedFlags &= ~0x400000;
        return 0;
    }
    int type = m_pSubTask->GetTaskType();
    if (type > 0x2c0) {
        if (type > 0x3eb) return 0;
        if (type == 0x2cf) {
            return new CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, 1, 1);
        }
        if (type != 0x3eb && (unsigned)(type - 0x3e9) > 1) return 0;
        ped->m_nThirdPedFlags &= ~0x400000;
        return 0;
    }
    if (type == 0x2c0) {
        CPed* local14 = 0;
        if (m_PedToKill->IsPlayer()) local14 = m_PedToKill; // ecx = the target (field_10), not the ped
        if (ped->m_nPedFlags & 0x100) {
            return new CTaskSimpleCarDriveTimed(ped->m_pVehicle, 2000);
        }
        // The original equips selected peds when the target is wanted or has just
        // left a different entity. Keep the range and creation checks from 0x64c8a7.
        CVector* mine = EntityPos(ped);
        CVector* theirs = EntityPos(m_PedToKill);
        float dx = theirs->x - mine->x;
        float dy = theirs->y - mine->y;
        float dz = theirs->z - mine->z;
        float dist = sqrtf(dx * dx + dy * dy + dz * dz);
        if (local14 &&
            (NoPolice() || (local14->m_standingOnEntity != 0 &&
                               local14->m_standingOnEntity != ped->m_standingOnEntity && 5.0f > dist)) &&
            (local14->m_playerData->m_nPlayerFlags & 1) &&
            ((unsigned)(ped->m_pedType - 7) <= 9 || ped->m_pedType == 6) && ped->m_createdBy != 2) {
            ped->GiveWeapon(0x16, 0x3e8, 1);
            ped->SetCurrentWeapon(0x16);
            ped->SetMoveState(1);
        }
        if (!ped->m_weapons[ped->m_currentWeaponSlot].IsTypeMelee()) {
            return new CTaskComplexKillPedOnFootArmed(m_PedToKill, 0, 0, 0, 0);
        }
        return new CTaskComplexKillPedOnFootMelee(m_PedToKill);
    }
    if (type < 0xcc) {
        if (type == 0xcb || type == 200) {
            ped->m_nThirdPedFlags &= ~0x400000;
            return 0;
        }
        if (type != 0xca) return 0;
        if (ped->m_pedType == 6 && ((CCopPed*)ped)->m_bDontPursuit) {
            CWanted* wanted = FindPlayerWanted(-1);
            if (wanted->m_ChanceOnRoadBlock > 0) {
                CTaskComplexKillPedOnFootArmed* armed = new CTaskComplexKillPedOnFootArmed(
                    m_PedToKill, m_PedFlags, m_ActionDelay, m_ActionChance, m_Competence);
                armed->m_aimImmediate = (field_c >> 4) & 1; // sic: no null check, as in 0x64c58a
                field_c &= ~0x10;
                timer_start = gTimeMs; // 0x64c591: the timer is armed for 2000 ms
                timer_duration = 2000;
                timer_started = 1;
                return armed;
            }
            CTaskSimpleStandStill still(0, 0, 0, 8.0f);
            still.ProcessPed(ped);
            return (field_c & 0x60) == 0x60 ? (CTask*)new CTaskSimplePause(10000)
                                            : (CTask*)new CTaskSimplePause(2000);
        }
        if ((field_c & 0x60) == 0x60 && !(FindPlayerWanted(-1)->m_Flags & 4)) {
            field_c &= ~0x40;
            return CreateFirstSubTask(ped);
        }
        ped->m_nThirdPedFlags &= ~0x400000;
        return 0;
    }
    if (type != 0x2bf) return 0;
    if (((CTaskComplexDragPedFromCar*)m_pSubTask)->flag_10_2) { // the sub task has type 0x2bf (drag ped from car)
        return new CTaskComplexDestroyCar(m_PedToKill->m_pVehicle, 0, 0, 0);
    }
    if (ped->m_weapons[ped->m_currentWeaponSlot].IsTypeMelee()) {
        return 0;
    }
    return 0;
}


// 0x64ca10
CTask* CTaskComplexKillPedOnFoot::CreateFirstSubTask(CPed* p) {
    CTask* result = 0;
    CPed* ped = p;
    field_c = (field_c & ~2) | 4;
    CPed* player = 0;
    if (m_PedToKill == 0) {
        ped->m_nThirdPedFlags &= ~0x400000;
        return 0;
    }
    if (m_PedToKill->m_fHealth <= 0.0f) {
        field_c |= 8;
    }
    CVector* mine = EntityPos(ped);
    CVector* theirs = EntityPos(m_PedToKill);
    float dx = theirs->x - mine->x;
    float dy = theirs->y - mine->y;
    float dz = theirs->z - mine->z;
    float dist = sqrtf(dx * dx + dy * dy + dz * dz);
    if (m_PedToKill->IsPlayer()) {
        player = m_PedToKill;
    }
    if (ped->m_pVehicle != 0 && (ped->m_nPedFlags & 0x100)) {
        result = CreateSubTask(0x2c0, ped);
    } else {
        if (player != 0 &&
            (NoPolice() || (m_PedToKill->m_standingOnEntity != 0 &&
                               m_PedToKill->m_standingOnEntity != ped->m_standingOnEntity && 5.0f > dist)) &&
            (player->m_playerData->m_nPlayerFlags & 1) &&
            ((unsigned)(ped->m_pedType - 7) <= 9 || ped->m_pedType == 6) && ped->m_createdBy != 2) {
            ped->GiveWeapon(0x16, 0x3e8, 1);
            ped->SetCurrentWeapon(0x16);
            ped->SetMoveState(1);
        }
        if ((m_PedToKill->m_nPedFlags & 0x100) && m_PedToKill->m_pVehicle != 0 &&
            (m_PedToKill->m_pVehicle->IsDriver(m_PedToKill) || m_PedToKill->m_pVehicle->IsPassenger(m_PedToKill))) {
            CVehicle* veh = m_PedToKill->m_pVehicle;
            field_c |= 4;
            CVector2D spd(veh->m_vecMoveSpeed.x, veh->m_vecMoveSpeed.y);
            if (veh->m_nVehicleSubType == 3 || veh->m_nVehicleSubType == 4) {
                result = CreateSubTask(0x3eb, ped);
            } else {
                bool destroy = false;
                if (ped->m_nPedFlags & 0x200000) {
                    destroy = true;
                } else if (!(spd.Magnitude() > 0.1f /* 0x8a1d10 */)) {
                    destroy = true;
                } else if (!veh->CanPedOpenLocks(ped)) {
                    destroy = true;
                } else if (veh->m_nVehicleType == 9 &&
                           !ped->m_weapons[ped->m_currentWeaponSlot].IsTypeMelee()) {
                    destroy = true;
                } else if (veh->m_nVehicleType == 5) {
                    destroy = true;
                } else {
                    unsigned char r = CCarEnterExit::IsRoomForPedToLeaveCar(veh, ComputeTargetDoorToExit(veh, m_PedToKill), 0);
                    // sic: the original keeps only bit 2 of the result (r * 4 xor field_c, masked, xor field_c)
                    field_c ^= ((r << 2) ^ field_c) & 4;
                    if (!(field_c & 4)) {
                        destroy = true;
                    }
                }
                if (destroy) {
                    result = CreateSubTask(0x3eb, ped);
                } else if (!(m_PedToKill->m_nPedFlags & 0x20000000)) {
                    result = CreateSubTask(0x2bf, ped);
                } else {
                    result = CreateSubTask(0x3eb, ped);
                }
            }
        } else {
            if (ped->m_weapons[ped->m_currentWeaponSlot].IsTypeMelee())
                result = CreateSubTask(0x3e9, ped);
            else
                result = CreateSubTask(0x3ea, ped);
        }
    }
    ped->ReleaseHeldEntity(1); // sic: the original calls CPed 0x5fc090(1) on every path that got past the target check
    return result;
}
