// Boundary: unproven: objmap low confidence; kept whole, named by its dominant family (CTaskComplexKillPedOnFoot and the kill/destroy/react-to-attack tasks).
// 0x640540-0x6452b8: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Common.h"
#include "Maths.h"
#include "Task.h"
#include "LoadMonitor.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "PedGroup.h"
#include "Event.h"
#include "Weapon.h"
#include "PlayerPed.h"
#include "PlayerInfo.h"
#include "Pad.h"
#include "Vehicle.h"
#include "Object.h"
#include "Bike.h"
#include "Camera.h"
#include "AudioEngine.h"
#include "Wanted.h"
#include "EventGroup.h"
#include "PedModelInfo.h"
#include "ColModel.h"
#include "ColData.h"
#include "ColSphere.h"
#include "events/EventClasses.h"
#include <stdlib.h>
#include <math.h>
#include "BaseModelInfo.h"
#include "IkMgr.h"
#include "Timer.h"
#include "Zone.h"
#include "MeleeCombo.h"
#include "AnimManager.h"
#include "AnimBlendAssocGroup.h"
#include "World.h"
#include "DataGlobals.h"
#include "CollisionTests.h"
#include "events/EventGlobalGroup.h"
#include "Glass.h"
#include "GameLogic.h"
#include "PedObstacleRouting.h"
#include "Stats.h"
#include "Streaming.h"
#include "TaskComplexKillPedSubTasks.h"
#include "TaskSimpleFightCombo.h"

CColPoint gSharedTempColPoints[32]; // 0xc2e008 (name from use: 32 temporary collision points)
CMeleeCombo gMeleeCombos[13]; // 0xca4908
// melee combos: 0x88 each, the anim group at +0x0, a range (float) at +0x4 (GameStartup.cpp)
float CTaskSimpleUseGun::WEAPON_RE_AIM_RATE = 0.96f; // 0x946738 (0.96)
int gChainCountLimit = 2; // 0x94671c (2) combo retries
float gFightTurnToRange = 2.0f; // 0x946bac (2.0) the turn-to range of a targetless fight
float gFightFacingTolerance = 0.2617994f; // 0x946734 (15 degrees) the facing tolerance of the fighting control
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_TaskComplexKillPedOnFoot = 0.0004f; // 0x946654
// 0x89bf00 target: ??__EgGameAccelerationConstX10_TaskComplexKillPedOnFoot@@YAXXZ
float gGameAccelerationConstX10_TaskComplexKillPedOnFoot = gGameAccelerationConst_TaskComplexKillPedOnFoot * 10.0; // 0xca4904

// This unit inlines the dtor (0x5faa00 is its out-of-line copy, in PedMethods.cpp): the local CEventSoundQuiet in FightStrike inlines it.
#ifndef GTA_PORT // the port keeps one body: PedMethods.cpp
inline CEventSoundQuiet::~CEventSoundQuiet() {
    if (m_entity)
        m_entity->CleanUpOldReference(&m_entity);
}
#endif

// This unit inlines the ctors below (0x63d6f0 and 0x63f830 are their out-of-line copies, in other units): it saw inline definitions.
inline CTaskSimpleFightingControl::CTaskSimpleFightingControl(CEntity* target, float a, float b) {
    field_8 = 0;
    field_a = 0;
    m_target = target;
    if (target) {
        target->RegisterReference(&m_target);
    }
    m_angleRad = a;
    field_1c = 0;
    m_maxAttackRange = b;
    field_20 = 0;
    field_18 = 1.0f;
}

inline CTaskSimpleBeKickedOnGround::CTaskSimpleBeKickedOnGround() {
    field_8 = 0;
    m_Anim = nullptr;
}
// The original class stores its room-to-leave-car timer as CTaskTimer (inline zeroing ctor).
// The shared header splits the same 12-byte layout into raw fields; zero it through a
// CTaskTimerData pointer so the compiler treats the member writes as opaque during init.
static __forceinline int InitKillPedTimer_6c4(CTaskComplexKillPedOnFoot* o) {
    CTaskTimerData* t = (CTaskTimerData*)&o->timer_start;
    t->start = 0;
    t->length = 0;
    t->set = false;
    t->reset = false;
    return 0;
}

static inline bool AssocIsFlagSet(const CAnimBlendAssociation* a, unsigned short f) { return (a->flags & f) != 0; }
static inline bool WeaponFlag(const CWeaponInfo* wi, int bit) { return (wi->flags >> bit) & 1; }
static inline bool IkFlag(const CPedIK* ik, int bit) { return (ik->m_flags >> bit) & 1; }
static inline CVector* EntityPos(void* e) {
    CPlaceable* p = (CPlaceable*)e;
    return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
}

// 0x6405c0
int CTaskSimpleBeHit::GetTaskType() { return 1008; }

// the anim-finished callback of CTaskSimpleBeHit (registered with this = the task)
// 0x6406c0
void CTaskSimpleBeHit::FinishAnimBeHitCB(CAnimBlendAssociation* a0, void* data) {
    CTaskSimpleBeHit* p1 = (CTaskSimpleBeHit*)data;
    p1->m_Anim = 0;
    p1->m_bIsFinished = 1;
}

// 0x640980
int CTaskComplexReactToAttack::GetTaskType() { return 1006; }

// 0x640990
CTaskComplexReactToAttack::~CTaskComplexReactToAttack() {
    if (field_14) {
        field_14->CleanUpOldReference((CEntity**)&field_14);
        return;
    }
}

// 0x640c40
CTask* CTaskComplexReactToAttack::ControlSubTask(CPed* p0) {
    if (field_c) {
        return CreateFirstSubTask(p0);
    }
    m_pSubTask->GetTaskType();
    return m_pSubTask;
}

// 0x640d10
int CTaskComplexKillPedOnFoot::GetTaskType() { return 1000; }

// 0x640d20
CTaskComplexKillPedOnFoot::~CTaskComplexKillPedOnFoot() {
    if (m_PedToKill) {
        m_PedToKill->CleanUpOldReference((CEntity**)&m_PedToKill);
        return;
    }
}

// a free __stdcall function on the ped (clears CPed flag 0x400000), not a task method
// 0x640d80
CPed* __stdcall ClearDontAcceptIKLookAts(CPed* p0) {
    p0->m_nThirdPedFlags &= 0xffbfffff;
    return p0;
}

// 0x640e80
int CTaskComplexKillPedOnFootStealth::GetTaskType() { return 1028; }

// 0x640f70
int CTaskComplexKillPedOnFootMelee::GetTaskType() { return 1001; }

// 0x640f80
CTaskComplexKillPedOnFootMelee::~CTaskComplexKillPedOnFootMelee() {
    if (m_target) {
        m_target->CleanUpOldReference((CEntity**)&m_target);
        return;
    }
}

// 0x641130
int CTaskComplexKillPedOnFootArmed::GetTaskType() { return 1002; }

// 0x641140
CTaskComplexKillPedOnFootArmed::~CTaskComplexKillPedOnFootArmed() {
    if (m_target) {
        m_target->CleanUpOldReference((CEntity**)&m_target);
        return;
    }
}

// 0x641810
int CTaskSimpleGangDriveBy::GetTaskType() { return 1022; }

// the anim-finished callback of CTaskSimpleGangDriveBy (registered with this = the task)
// 0x641ba0
void CTaskSimpleGangDriveBy::FinishAnimGangDriveByCB(CAnimBlendAssociation* a0, void* data) {
    CTaskSimpleGangDriveBy* p1 = (CTaskSimpleGangDriveBy*)data;
    if (p1->m_pAnimAssoc == a0) {
        p1->m_pAnimAssoc = 0;
    }
}

// 0x641c30
int CTaskComplexDestroyCar::GetTaskType() { return 1003; }

// 0x641c70
CTaskComplexDestroyCar::~CTaskComplexDestroyCar() {
    if (m_VehicleToDestroy) {
        m_VehicleToDestroy->CleanUpOldReference((CEntity**)&m_VehicleToDestroy);
        return;
    }
}
// 0x6494a0 target: ??_GCTaskComplexDestroyCar@@UAEPAXI@Z

// 0x641d50
int CTaskComplexDestroyCarMelee::GetTaskType() { return 1004; }

// 0x641d60
CTaskComplexDestroyCarMelee::~CTaskComplexDestroyCarMelee() {
    if (m_VehToDestroy) {
        m_VehToDestroy->CleanUpOldReference((CEntity**)&m_VehToDestroy);
        return;
    }
}
// 0x649740 target: ??_GCTaskComplexDestroyCarMelee@@UAEPAXI@Z

// 0x641fd0
int CTaskComplexDestroyCarArmed::GetTaskType() { return 1005; }

// 0x641fe0
CTaskComplexDestroyCarArmed::~CTaskComplexDestroyCarArmed() {
    if (m_VehToDestroy) {
        m_VehToDestroy->CleanUpOldReference((CEntity**)&m_VehToDestroy);
        return;
    }
}

// 0x6420d0
int CTaskComplexRoadRage::GetTaskType() { return 1031; }

// 0x6420e0
CTaskComplexRoadRage::~CTaskComplexRoadRage() {
    if (m_rageWith) {
        m_rageWith->CleanUpOldReference((CEntity**)&m_rageWith);
        return;
    }
}
// 0x649f70 target: ??_GCTaskComplexRoadRage@@UAEPAXI@Z

// 0x64a2f0 target: ??_GCTaskComplexKillAllThreats@@UAEPAXI@Z

// 0x642150
CTaskComplexKillAllThreats::CTaskComplexKillAllThreats(int a0, int a1, int a2) {
    field_c = a0;
    field_10 = a1;
    field_14 = a2;
}

// 0x642180
int CTaskComplexKillAllThreats::GetTaskType() { return 1014; }

// 0x6421f0
CTask* CTaskComplexKillAllThreats::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x642260
int CTaskComplexKillPedGroupOnFoot::GetTaskType() { return 1015; }

// 0x642270
CTaskComplexKillPedGroupOnFoot::~CTaskComplexKillPedGroupOnFoot() {
    if (m_currPedToKill) {
        m_currPedToKill->CleanUpOldReference((CEntity**)&m_currPedToKill);
        return;
    }
}

// 0x6422d0
CTask* CTaskComplexKillPedGroupOnFoot::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x642620
int CTaskSimpleStealthKill::GetTaskType() { return 1027; }

// 0x642630
CTaskSimpleStealthKill::~CTaskSimpleStealthKill() {
    if (m_target) {
        m_target->CleanUpOldReference((CEntity**)&m_target);
    }
    if (m_anim) {
        m_anim->SetDeleteCallback(DefaultAnimCB, 0);
        return;
    }
}
// 0x64a790 target: ??_GCTaskSimpleStealthKill@@UAEPAXI@Z

// the anim-finished callback of CTaskSimpleStealthKill (p0: the finished anim, p1: the task)
// 0x642750
void CTaskSimpleStealthKill::FinishAnimStealthKillCB(CAnimBlendAssociation* p0, void* data) {
    CTaskSimpleStealthKill* p1 = (CTaskSimpleStealthKill*)data;
    if (p0->animId == 348 || p0->animId == 350) {
        p1->field_14 = 1;
    }
    p1->m_anim = 0;
}

// 0x6427f0
int CTaskComplexKillPedFromBoat::GetTaskType() { return 1032; }

// 0x642800
CTaskComplexKillPedFromBoat::~CTaskComplexKillPedFromBoat() {
    if (m_TargetPed) {
        m_TargetPed->CleanUpOldReference((CEntity**)&m_TargetPed);
        return;
    }
}
// 0x64aa20 target: ??_GCTaskComplexKillPedFromBoat@@UAEPAXI@Z

// 0x642b50 target: ??0CTaskComplexSeekCoverUntilTargetDead@@QAE@H@Z
CTaskComplexSeekCoverUntilTargetDead::CTaskComplexSeekCoverUntilTargetDead(int a0) {
    m_groupId = a0;
    m_targetPed = 0;
    m_coverPed = 0;
}

// 0x642b80
int CTaskComplexSeekCoverUntilTargetDead::GetTaskType() { return 1034; }

// 0x642bf0
CTaskComplexSeekCoverUntilTargetDead::~CTaskComplexSeekCoverUntilTargetDead() {
    if (m_targetPed) {
        m_targetPed->CleanUpOldReference((CEntity**)&m_targetPed);
    }
    if (m_coverPed) {
        m_coverPed->CleanUpOldReference((CEntity**)&m_coverPed);
    }
}
// 0x64aa90 target: ??_GCTaskComplexSeekCoverUntilTargetDead@@UAEPAXI@Z

// 0x642c60
CTask* CTaskComplexSeekCoverUntilTargetDead::CreateNextSubTask(CPed* p0) {
    if (m_pSubTask->GetTaskType() == 203) {
        return 0;
    }
    return CreateFirstSubTask(p0);
}

// 0x6430b0
CTask* CTaskSimpleThrowControl::Clone() { return new CTaskSimpleThrowControl(m_TargetEntity, &m_TargetPos); }

// 0x643190
CTask* CTaskSimpleBeHitWhileMoving::Clone() { return new CTaskSimpleBeHitWhileMoving(field_c, field_10); }

// 0x643200
CTask* CTaskSimpleChoking::Clone() { return new CTaskSimpleChoking(m_Attacker, m_IsTeargas); }

// 0x643710
CTask* CTaskComplexDestroyCarArmed::Clone() { return new CTaskComplexDestroyCarArmed(m_VehToDestroy, field_58, field_5c, field_60); }

// 0x643880
CTask* CTaskComplexKillAllThreats::Clone() { return new CTaskComplexKillAllThreats(field_c, field_10, field_14); }

// ---- bulk pass: the rest of the unit, in address order ----

// 0x640540
CTaskSimpleBeHit::CTaskSimpleBeHit(CEntity* attacker, int a, int b, int c) {
    m_Attacker = attacker;
    m_bIsFinished = 0;
    m_bAnimAdded = 0;
    anim_id = 0xbf;
    m_nAnimGroup = 0;
    m_eHitZone = a;
    m_nHitPower = c;
    m_nDirn = b;
    m_Anim = 0;
    if (attacker)
        attacker->RegisterReference(&m_Attacker);
}

// 0x6405d0
CTaskSimpleBeHit::~CTaskSimpleBeHit() {
    if (m_Anim) {
        m_Anim->blendDelta = -4.0f;
        m_Anim->SetFinishCallback(DefaultAnimCB, 0);
    }
    if (m_Attacker)
        m_Attacker->CleanUpOldReference(&m_Attacker);
}

// 0x640650
bool CTaskSimpleBeHit::MakeAbortable(CPed* ped, int prio, CEvent* e) {
    if (prio == 1 || prio == 2) {
        if (e && e->GetEventPriority() < 0x3e)
            return false;
        if (m_Anim) {
            m_Anim->SetFinishCallback(DefaultAnimCB, 0);
            m_Anim = 0;
        }
        m_bIsFinished = 1;
        return true;
    }
    if (m_Anim && !(m_Anim->flags & 1)) {
        m_Anim->flags |= 4;
        m_Anim->blendDelta = -4.0f;
    }
    return false;
}

// 0x6406e0
void CTaskSimpleBeHit::StartHitAnim(CPed* ped) {
    if (anim_id == 0xbf) {
        CTaskSimpleFight* fight;
        if (m_nDirn == 0 && m_Attacker && (fight = (CTaskSimpleFight*)((CPed*)m_Attacker)->GetIntelligence()->GetTaskFighting()) != 0 && fight->m_nComboSet >= 4 && fight->combo_move <= 2) {
            char combo = fight->m_nComboSet;
            char move = fight->combo_move;
            anim_id = move + 219;
            m_nAnimGroup = ((int(*)[0x22])&gMeleeCombos)[combo - 4][0];
        } else if (m_eHitZone != 3) {
            switch (m_nDirn) {
                case 1: anim_id = 0x21; break;
                case 2: anim_id = 0x22; break;
                case 3: anim_id = 0x23; break;
                default: anim_id = m_nHitPower > 5 ? 0x25 : 0x20; break;
            }
        } else {
            anim_id = 0x20;
        }
    }
    if (!m_bAnimAdded) {
        m_Anim = CAnimManager::BlendAnimation(ped->m_rwObject, m_nAnimGroup, anim_id, 8.0f);
        m_Anim->SetCurrentTime(0.0f);
        m_bAnimAdded = 1;
    } else {
        m_Anim = GetAssociation(ped->m_rwObject, anim_id);
        if (!m_Anim) {
            m_bIsFinished = 1;
            return;
        }
    }
    m_Anim->SetFinishCallback(CTaskSimpleBeHit::FinishAnimBeHitCB, this);
}

// 0x640800
bool CTaskSimpleBeHit::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (m_bIsFinished)
        return true;
    if (m_nDirn == 0 && m_Attacker && !ped->IsPlayer()) {
        CVector* mine = EntityPos(ped);
        CVector* his = EntityPos(m_Attacker);
        CVector d;
        d.x = his->x - mine->x;
        d.y = his->y - mine->y;
        ped->m_fAimingRotation = atan2(-d.x, d.y);
    }
    if (!m_Anim) {
        if (!m_Attacker || !((CPed*)m_Attacker)->IsPlayer() || ped->m_pedType != 8 || (ped->DisableSpeech(1), ped->EnableSpeech(), ped->Say(0x10, 1000, 1.0f, 0, 0, 0) < 0))
            ped->Say(0x159, 0, 1.0f, 0, 0, 0);
        StartHitAnim(ped);
    }
    return false;
}

// 0x640900
CTaskComplexReactToAttack::CTaskComplexReactToAttack(int a, CEntity* attacker, float f, int c, int d) {
    field_c = 0;
    field_d = 0;
    field_10 = a;
    field_14 = attacker;
    field_18 = f;
    field_1c = c;
    field_20 = d;
    if (attacker)
        attacker->RegisterReference(&field_14);
}

// 0x6409f0
bool CTaskComplexReactToAttack::MakeAbortable(CPed* ped, int prio, CEvent* e) {
    if (field_d)
        return true;
    if (prio != 1 && prio != 2)
        return false;
    bool r = m_pSubTask->MakeAbortable(ped, prio, e);
    field_d = r;
    return r;
}

// 0x640a40
CTask* CTaskComplexReactToAttack::CreateSubTask(int type) {
    switch (type) {
        case 0xd0:
            if (field_1c == 2)
                return new CTaskComplexFallAndGetUp(0x1a, 0, 1000);
            return new CTaskComplexFallAndGetUp(0x14, 0, 1000);
        case 0x3f0:
            if (field_14 && field_14->m_type == 3)
                return new CTaskSimpleBeHit(field_14, field_20, field_1c, (int)field_18);
            return new CTaskSimpleBeHit(0, field_20, field_1c, (int)field_18);
        case 0xc8:
            return new CTaskSimpleNone;
        case 0x516:
            return 0;
    }
    return 0;
}

// 0x640c70
CTaskComplexKillPedOnFoot::CTaskComplexKillPedOnFoot(CPed* target, int a, int b, int c, int d, int e)
    : field_c((field_c & 0x8f) | 4), m_PedToKill(target), m_PedFlags(b), m_ActionDelay(c), m_ActionChance(d), m_Competence(e), m_Time(a),
      timer_start(0) {
    InitKillPedTimer_6c4(this);
    if (m_PedToKill)
        m_PedToKill->RegisterReference((CEntity**)&m_PedToKill);
    m_StartTime = gTimeMs;
    field_c &= 0xf7;
}

// 0x640da0
CTaskComplexKillPedOnFootStealth::CTaskComplexKillPedOnFootStealth(CPed* target)
    : CTaskComplexKillPedOnFoot(target, -1, 0, 0, 0, 1),
      target_pos(0.0f, 0.0f, -9999.9f), field_44(-1) {
    if (target)
        target_pos = *EntityPos(target);
}

// 0x640e90 target: ??1CTaskComplexKillPedOnFootStealth@@UAE@XZ

// 0x640ef0
CTaskComplexKillPedOnFootMelee::CTaskComplexKillPedOnFootMelee(CPed* target)
    : m_target(target), m_targetPos(0.0f, 0.0f, 0.0f), m_arriveRange(0.0f), m_attackRange(0.0f), m_attackAngle(0.0f), m_attackPointIndex(-1), m_pauseTimer(-1) {
    field_2c = 0;
    field_30 = 0;
    m_bNewTarget = 0;
    if (m_target)
        m_target->RegisterReference((CEntity**)&m_target);
}

// 0x640fe0
bool CTaskComplexKillPedOnFootMelee::MakeAbortable(CPed* a, int b, CEvent* c) { return m_pSubTask->MakeAbortable(a, b, c); }

// 0x640ff0
void CTaskComplexKillPedOnFootMelee::CalculateSearchPositionAndRanges(CPed* ped) {
    m_attackRange = 8.0f;
    if (ped->GetIntelligence()->GetTaskFighting()) {
        CTaskSimpleFight* fight = (CTaskSimpleFight*)ped->m_intelligence->GetTaskSecondaryAttack();
        m_arriveRange = *(float*)&((int(*)[0x22])&gMeleeCombos)[fight->m_nComboSet - 4 < 0 ? 0 : fight->m_nComboSet - 4][1];
    } else {
        m_arriveRange = *(float*)&((int(*)[0x22])&gMeleeCombos)[0][1];
    }
    if (m_target)
        m_targetPos = *EntityPos(m_target);
}

// 0x641080
CTaskComplexKillPedOnFootArmed::CTaskComplexKillPedOnFootArmed(CPed* target, int a, int b, int c, int d)
    : CTaskComplex(), m_target(target), field_10(0), field_14(0), field_18(0), m_duckingConditions(a), m_lengthOfDuck(b), m_duckChancePerc(c), field_28(0), field_2c(0), m_competence(d), field_32(0), m_bShotFiredByPlayer(0), field_34(0), m_aimImmediate(0), m_losBlockedOurPos(0.0f, 0.0f, -9999.0f), m_losBlockedTargetPos(0.0f, 0.0f, -9999.0f), m_losBlockedTime(0), m_losClearTime(0), field_58(0) {
    if (m_target)
        m_target->RegisterReference((CEntity**)&m_target);
}

// 0x6411a0
bool CTaskComplexKillPedOnFootArmed::MakeAbortable(CPed* ped, int prio, CEvent* e) {
    if (prio == 1) {
        if (e && e->GetEventType() == 0x1f && ((CEventGunAimedAt*)e)->m_AimedBy == m_target)
            return false;
    } else if (prio != 2) {
        return false;
    }
    return m_pSubTask->MakeAbortable(ped, prio, e);
}

// 0x641200
bool CTaskComplexKillPedOnFootArmed::IsPedInLeaderFiringLine(CPed* ped) {
    CPedGroup* group = FindPedGroupOf(ped);
    if (!group)
        return false;
    CPed* leader = group->membership.GetLeader();
    if (!leader || !leader->IsPlayer())
        return false;
    if (leader->m_pTargetedObject && !leader->m_weapons[leader->m_currentWeaponSlot].IsTypeMelee()) {
        CVector* from = EntityPos(leader);
        CVector* aim = EntityPos((void*)leader->m_pTargetedObject);
        CVector dir;
        (void)dir.y; // sic: field-order tie-breaker for x87 scheduling
        dir.x = aim->x - from->x;
        dir.y = aim->y - from->y;
        dir.z = 0.0f;
        dir.Normalise();
        CVector rel;
        {
            CVector* pos = EntityPos(ped);
            rel.x = pos->x - from->x;
            rel.y = pos->y - from->y;
            rel.z = pos->z - from->z;
        }
        float t = DotProduct(rel, dir);
        CVector vPos = dir;
        vPos *= t;
        vPos += *from;
        {
            CVector* pos = EntityPos(ped);
            dir.x = vPos.x - pos->x;
            dir.y = vPos.y - pos->y;
        }
        dir.z = 0.0f;
        float f2 = dir.MagnitudeSqr();
        if (f2 < 4.0f) {
            aim = EntityPos((void*)leader->m_pTargetedObject);
            CVector a;
            (void)a.y; // sic: field-order tie-breaker for x87 scheduling
            a.x = aim->x - from->x;
            a.y = aim->y - from->y;
            a.z = aim->z - from->z;
            CVector b;
            {
                CVector* pos = EntityPos(ped);
                b.x = pos->x - from->x;
                b.y = pos->y - from->y;
                b.z = pos->z - from->z;
            }
            if (DotProduct(b, a) > 0.0f) {
                CVector c;
                c.Difference(*EntityPos(ped), *EntityPos(leader));
                if (c.MagnitudeSqrCall() < 100.0)
                    return true;
            }
        }
    }
    return false;
}
// 0x641460
bool CTaskComplexKillPedOnFootArmed::LineOfSightClearForAttack(CPed* ped) {
    int weaponType = ped->m_weapons[ped->m_currentWeaponSlot].type;
    GetWeaponInfo(weaponType, ped->GetCurrentWeaponSkill());
    float range = 9.0f; // compared with squared distances (sic)
    unsigned interval = 10000;
    if (ped->m_areaCode
        || (m_target && m_target->IsPlayer() && (gCurrArea != 0 || ped->m_createdBy == 2))) {
        interval = 5000;
        if (g_bffc28.m_eProcLevel < 2)
            range = 4.0f;
    }
    if (gTimeMs - m_losClearTime < interval)
        return true;
    CVector d;
    if (gTimeMs - m_losBlockedTime <= interval) {
        bool moved = false;
        if (m_target) {
            CVector* t = EntityPos(m_target);
            d.x = t->x - m_losBlockedTargetPos.x;
            d.y = t->y - m_losBlockedTargetPos.y;
            d.z = t->z - m_losBlockedTargetPos.z;
            if (d.MagnitudeSqr() > range)
                moved = true;
        }
        if (!moved) {
            CVector* p = EntityPos(ped);
            d.x = p->x - m_losBlockedOurPos.x;
            d.y = p->y - m_losBlockedOurPos.y;
            d.z = p->z - m_losBlockedOurPos.z;
            if (!(d.MagnitudeSqr() > range))
                return false;
        }
    }
    d.x = 0.1f;
    d.y = 0.0f;
    d.z = 0.0f;
    CVector to;
    if (ped->m_nPedFlags & 0x4000000) {
        CVector* p = EntityPos(ped);
        to.x = p->x + 0.0f;
        to.y = 0.0f + p->y;
        to.z = (float)(p->z + 0.25);
        d = to;
    } else {
        ped->GetTransformedBonePosition(&d, 5, 0);
    }
    to.x = 0.1f;
    to.y = 0.0f;
    to.z = 0.0f;
    m_target->GetTransformedBonePosition(&to, 5, 0);
    bool inVehicle = m_target && (m_target->m_nPedFlags & 0x100) && m_target->m_pVehicle;
    unsigned char saved;
    if (inVehicle) {
        saved = m_target->m_pVehicle->m_flags & 1;
        m_target->m_pVehicle->m_flags &= ~1u;
    }
    bool clear;
    if (IsLineOfSightClear(&d, &to, 1, 1, 0, 1, 0, 1, 0)) {
        m_losClearTime = gTimeMs;
        m_losBlockedTime = 0;
        clear = true;
    } else {
        m_losClearTime = 0;
        m_losBlockedTime = gTimeMs;
        m_losBlockedTargetPos = *EntityPos(m_target);
        m_losBlockedOurPos = *EntityPos(ped);
        clear = false;
    }
    if (inVehicle) {
        m_target->m_pVehicle->m_flags ^= (saved ^ m_target->m_pVehicle->m_flags) & 1;
    }
    return clear;
}

// 0x641740
CTaskSimpleGangDriveBy::CTaskSimpleGangDriveBy(CEntity* target, CVector* pos, float f, char a, char b, char c)
    : CTaskSimple(), m_bIsFinished(0), m_bAnimsReferenced(0), m_bSeatRHS(c), m_bInRangeToShoot(0), m_bInWeaponRange(0), m_bReachedAbortRange(0), field_e(0), m_fAbortRange(f), m_nDrivebyStyle(b), m_nFrequencyPercentage(a), m_pTargetEntity(target), m_vecCoords(0.0f, 0.0f, 0.0f) {
    m_nNextCommand = 1;
    m_nLastCommand = 0;
    m_nBurstShots = -1;
    m_nFakeShootDirn = -1;
    m_nAttackTimer = -1;
    m_nLOSCheckTime = 0;
    m_nLOSBlocked = 1;
    m_pAnimAssoc = 0;
    m_nRequiredAnimID = 0xbf;
    m_nRequiredAnimGroup = 0;
    m_pWeaponInfo = 0;
    if (m_pTargetEntity)
        m_pTargetEntity->RegisterReference(&m_pTargetEntity);
    if (pos)
        m_vecCoords = *pos;
}

// 0x641820
CTaskSimpleGangDriveBy::~CTaskSimpleGangDriveBy() {
    if (m_bAnimsReferenced) {
        CAnimBlock* block = gAnimAssocGroups[m_nRequiredAnimGroup].block;
        CAnimManager::RemoveAnimBlockRef(block - gAnimBlocks);
    }
    if (m_pAnimAssoc)
        m_pAnimAssoc->SetDeleteCallback(DefaultAnimCB, 0);
    if (m_pTargetEntity)
        m_pTargetEntity->CleanUpOldReference(&m_pTargetEntity);
}

// 0x6418c0
void CTaskSimpleGangDriveBy::SetupStaticAnimForPlayer(CPed* ped) {
    CCam* cam = &gCamera.m_cams[gCamera.m_nActiveCam];
    short mode = cam->GetMode();
    if (mode != 0x37 && mode != 0x31) {
        m_bInRangeToShoot = 0;
        m_bInWeaponRange = 1;
    } else {
        m_bInRangeToShoot = 1;
        m_bInWeaponRange = 1;
        CVector front = gCamera.m_cams[gCamera.m_nActiveCam].m_vecFront;
        if (gCamera.m_cams[gCamera.m_nActiveCam].GetMode() == 0x31)
            gCamera.m_cams[gCamera.m_nActiveCam].Get_TwoPlayer_AimVector(&front);
        float a = atan2(-front.x, front.y);
        CEntity* veh = (CEntity*)ped->m_pVehicle;
        float h;
        if (veh->m_matrix)
            h = atan2(-veh->m_matrix->up.x, veh->m_matrix->up.y);
        else
            h = veh->m_placement.heading;
        a = a - h;
        if (a > PI)
            a = (a - TWO_PI);
        else if (a < -PI)
            a = (a + TWO_PI);
        a = (a + QUARTER_PI);
        if (a < 0.0f)
            a = (a + TWO_PI);
        switch ((char)(int)(a / HALF_PI)) {
            case 0: m_nRequiredAnimID = m_bSeatRHS ? 0xed : 0xe9; break;
            case 1: m_nRequiredAnimID = m_bSeatRHS ? 0xec : 0xe7; break;
            case 2: m_nRequiredAnimID = m_bSeatRHS ? 0xee : 0xea; break;
            case 3: m_nRequiredAnimID = m_bSeatRHS ? 0xeb : 0xe8; break;
        }
    }
    if (!(CGameLogic::IsCoopGameGoingOn() & 0xff))
        gCamera.SetNewPlayerWeaponMode(0x37, 0, 0);
    CPlayerPedData* data = ped->m_playerData;
    if (data)
        data->m_nPlayerFlags |= 8;
    if (ped->IsPlayer())
        ((CPlayerPed*)ped)->GetPlayerInfoForThisPlayerPed()->m_bCanDoDriveBy = 0;
}

// 0x641aa0
bool CTaskSimpleGangDriveBy::CheckIfThereNoObstaclesForFiring(CPed* ped, CVector* target) {
    if (gTimeMs > (unsigned)m_nLOSCheckTime) {
        m_nLOSBlocked = 0;
        if (m_pTargetEntity) {
            CVector* p = EntityPos(ped);
            CVector from = *p + CVector(0.0f, 0.0f, 0.5f);
            CWorld::pIgnoreEntity = m_pTargetEntity;
            if (!IsLineOfSightClear(&from, target, 1, 0, 0, 0, 0, 1, 0))
                m_nLOSBlocked = 1;
            CWorld::pIgnoreEntity = 0;
        }
        unsigned now = gTimeMs;
        m_nLOSCheckTime = (int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 500.0) + now + 1750;
    }
    return m_nLOSBlocked == 0;
}

// 0x641bc0
CTaskComplexDestroyCar::CTaskComplexDestroyCar(CVehicle* veh, int a, int b, int c) {
    m_VehicleToDestroy = veh;
    field_14 = a;
    field_18 = b;
    field_1c = c;
    if (veh)
        veh->RegisterReference((CEntity**)&m_VehicleToDestroy);
}

// 0x641c40
bool CTaskComplexDestroyCar::MakeAbortable(CPed* ped, int prio, CEvent* e) {
    if (prio != 1 && prio != 2)
        return false;
    return m_pSubTask->MakeAbortable(ped, prio, e);
}

// 0x641cd0
CTaskComplexDestroyCarMelee::CTaskComplexDestroyCarMelee(CVehicle* veh)
    : CTaskComplex(), m_AbortAtLeisure(0), m_HasNewTarget(0), m_VehToDestroy(veh), m_VehPos(0.0f, 0.0f, 0.0f), m_MaxAtkRange(0.0f), m_MaxArriveRange(0.0f), field_2c(0), m_PauseTimer(-1) {
    if (m_VehToDestroy)
        m_VehToDestroy->RegisterReference((CEntity**)&m_VehToDestroy);
}

// 0x641dc0
bool CTaskComplexDestroyCarMelee::MakeAbortable(CPed* p, int prio, CEvent* e) {
    if (prio == 2)
        return m_pSubTask->MakeAbortable(p, 2, e);
    if (prio == 1) {
        CEvent* ev = e;
        if (ev) {
            if (ev->GetEventType() == 1 && m_VehToDestroy && ((CEventVehicleCollision*)ev)->m_vehicle == m_VehToDestroy) {
                CPhysical* veh = (CPhysical*)m_VehToDestroy;
                CVector v = veh->m_vecMoveSpeed;
                float m = v.MagnitudeSqrCall();
                if (m == 0.0f)
                    return false;
                if (m < 0.0225f) {
                    v.Normalise();
                    CVector* vp = EntityPos(m_VehToDestroy);
                    CVector* pp = EntityPos(((void*)p));
                    CVector d = *pp - *vp;
                    if (DotProduct(d, v) > 0.0f)
                        return false;
                }
            }
            if (ev->GetEventType() == 0x38 && m_VehToDestroy && ((CEventPotentialWalkIntoVehicle*)ev)->m_vehicle == m_VehToDestroy)
                return false;
        }
        return m_pSubTask->MakeAbortable(p, 1, e);
    }
    m_AbortAtLeisure = 1;
    return false;
}

// 0x641f30
CTaskComplexDestroyCarArmed::CTaskComplexDestroyCarArmed(CVehicle* veh, int a, int b, int c) {
    m_VehToDestroy = (CVehicle*)((intptr_t)veh);
    for (int i = 0; i < 9; i++)
        field_14[i] = 0.0f;
    field_58 = a;
    field_14[9] = 0.0f;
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
        ((CEntity*)(intptr_t)veh)->RegisterReference((CEntity**)&veh); // sic: registers the argument, not field_10
}

// 0x642040
bool CTaskComplexDestroyCarArmed::MakeAbortable(CPed* ped, int prio, CEvent* e) {
    if (prio != 1 && prio != 2)
        return false;
    return m_pSubTask->MakeAbortable(ped, prio, e);
}

// 0x642070
CTaskComplexRoadRage::CTaskComplexRoadRage(CPed* target) {
    m_rageWith = target;
    if (target)
        target->RegisterReference((CEntity**)&m_rageWith);
}

// 0x642140
bool CTaskComplexRoadRage::MakeAbortable(CPed* a, int b, CEvent* c) { return m_pSubTask->MakeAbortable(a, b, c); }

// 0x6421a0
CPed* CTaskComplexKillAllThreats::FindFirstThreat(CPed* ped) {
    CPed* found = 0;
    CPedAcquaintanceScanner scan;
    scan.m_timer.start = 0;
    scan.m_timer.length = 0;
    scan.m_timer.set = 0;
    scan.m_timer.reset = 0;
    scan.m_bScanAllowedScriptedTask = 0;
    int idx;
    scan.m_bScanAllowedScriptPed = 1;
    scan.m_bScanAllowedInVehicle = 0;
    scan.FindClosestAcquaintance(ped, 4, ped->m_intelligence->m_pedScanner.m_apEntities, 0x10, &found, &idx);
    return found;
}

// 0x642200
CTaskComplexKillPedGroupOnFoot::CTaskComplexKillPedGroupOnFoot(int group, CPed* ped) {
    m_grpId = group;
    m_currPedToKill = ped;
    if (ped)
        ped->RegisterReference((CEntity**)&m_currPedToKill);
}

// 0x6422e0
CTask* CTaskComplexKillPedGroupOnFoot::CreateSubTask(int type, CPed* ped) {
    CTask* result = 0;
    switch (type) {
        case 0x3e8:
            result = new CTaskComplexKillPedOnFoot(m_currPedToKill, -1, 0, 0, 0, 1);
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

// 0x642410
CPed* CTaskComplexKillPedGroupOnFoot::ComputeNearestLivingGroupPed(CPed* ped, char b) {
    CPedGroupMembership* members = &gPedGroups[m_grpId].membership;
    CPed* leaderTarget = 0;
    if (!b) {
        CPedGroup* group = FindPedGroupOf(ped);
        if (group) {
            CPed* leader = group->membership.GetLeader();
            if (leader && leader != ped) {
                leaderTarget = (CPed*)leader->m_pTargetedObject;
                if (!leaderTarget || leaderTarget->m_type != 3)
                    leaderTarget = ComputeNearestLivingGroupPed(leader, 1);
            }
        }
    }
    float best = 3.4028234663852886e+38f;
    CPed* nearest = 0;
    for (int i = 0; i < 8; i++) {
        CPed* m = members->GetMember(i);
        if (!m || m == leaderTarget || !m->IsAlive() || !(m->m_fHealth > 0.0f) || m == ped || PedsInSameGroup(m, ped))
            continue;
        CVector* mp = EntityPos(m);
        CVector* pp = ped->GetPositionCopy();
        CVector d;
        d.x = mp->x - pp->x;
        d.y = mp->y - pp->y;
        d.z = mp->z - pp->z;
        float d2 = d.x * d.x + d.y * d.y + d.z * d.z;
        if (!(d2 < best))
            continue;
        if (m->IsPlayer()) {
            char* info = m->m_playerData ? *(char**)m->m_playerData : 0;
            if ((unsigned char)info[0x18] > 0 && ped->m_pedType != 6 && ped->m_createdBy == 1)
                continue;
        }
        nearest = m;
        best = d2;
    }
    return nearest ? nearest : leaderTarget;
}

// Steam inlines PickCombo for the idle command in both fight methods.
// The other commands still call the out-of-line copy at 0x63c060.
static __forceinline char IdleCombo(CTaskSimpleFight* task, CPed* ped) {
    int weaponType = ped->m_weapons[ped->m_currentWeaponSlot].type;
    char combo = GetWeaponInfo(weaponType, 1)->m_nBaseCombo;
    if (combo == 4)
        combo = ped->m_nFightingStyle;
    if (!(gMeleeCombos[combo - 4].flags & 0x400))
        return 4;
    if (gMeleeCombos[combo - 4].animGroup != 0x21) {
        if (gMeleeCombos[combo - 4].animGroup != task->anim_group) {
            if (task->field_a) {
                CAnimBlock* block = gAnimAssocGroups[task->anim_group].block;
                CAnimManager::RemoveAnimBlockRef(block - gAnimBlocks);
                task->field_a = 0;
            }
            task->anim_group = gMeleeCombos[combo - 4].animGroup;
        } else if (task->field_a) {
            return combo;
        }
        CAnimBlock* block = gAnimAssocGroups[task->anim_group].block;
        if (!block)
            block = CAnimManager::GetAnimationBlock(CAnimManager::GetAnimBlockName(task->anim_group));
        int idx = block - gAnimBlocks;
        if (block->isLoaded) {
            CAnimManager::AddAnimBlockRef(idx);
            task->field_a = 1;
            return combo;
        } else {
            RequestModel(idx + 25575, 8);
            if (task->field_26 >= 11 && task->field_26 <= 14)
                task->field_26 = 11;
            return 4;
        }
    }
    return combo;
}

static float shuffleSideEndTime = 0.4f; // 0x946bb4

// 0x64ab10
bool CTaskSimpleFight::ProcessPed(CPed* ped) {
    if (field_8) {
        if (stance_anim) {
            stance_anim->SetDeleteCallback(DefaultAnimCB, 0);
            if (stance_anim->blendAmount > 0.0f && stance_anim->blendDelta >= 0.0f) {
                CAnimManager::BlendAnimation(ped->m_rwObject, ped->m_animGroup, 3, 8.0f);
            }
            stance_anim = 0;
        }
        return true;
    }
    if (m_nComboSet && field_9)
        field_12 = 0;
    else
#ifdef GTA_PORT
        // Port: the frame's ms truncated from gTimeStep (docs/fps T20): above 30 fps the gTimeMs delta.
        field_12 += PortK() == 1.0f ? (unsigned short)(gTimeStep / 50.0 * 1000.0)
                                    : (unsigned short)(gTimeMs - gPrevTimeInMs);
#else
        field_12 += (unsigned short)(gTimeStep / 50.0 * 1000.0);
#endif
    if (!field_9) {
        if (field_26 < 1)
            return false;
        if (attack_anim && attack_anim->animId == 0x2f)
            return false;
    }
    if (!stance_anim && (m_nLastCommand == 1 || m_nLastCommand == 0xf || m_nLastCommand == 0x10 || m_nLastCommand == 0x11)) {
        field_8 = 1;
    } else if (!stance_anim && !attack_anim && (ped->m_nMoveState <= 4 || !ped->IsPlayer())) {
        m_nComboSet = IdleCombo(this, ped);
        stance_anim = CAnimManager::BlendAnimation(ped->m_rwObject, gMeleeCombos[m_nComboSet - 4].animGroup, 0xdf, 4.0f);
        stance_anim->SetDeleteCallback(FinishMeleeAnimCB, this);
        ped->SetMoveState(1);
        ped->m_nSwimmingMoveState = 1;
        m_nComboSet = 0;
        m_nLastCommand = 0;
    }
    if (anim_group != 0x21 && !field_a)
        PickCombo(ped, -1);
    if (!attack_anim) {
        if (ped->IsPlayer() && field_12 > m_nIdlePeriod && !field_26 && !m_nComboSet)
            field_26 = 1;
        if ((field_26 || m_nComboSet) && m_nLastCommand != 0x10) {
            m_nComboSet = PickCombo(ped, field_26);
            if (ped->IsPlayer()) {
                if (field_26 >= 3 && field_26 <= 6)
                    SetPlayerMoveAnim(ped);
                else
                    StartMove(ped, GetNextComboMove(ped));
            } else {
                StartMove(ped, (short)PickRandomAttack(ped));
            }
        }
    } else {
        // Steam computes the address before the audio call. Keep it as an integer
        // until the combo check, since sets below 4 would point before the array.
        uintptr_t comboAddr = (uintptr_t)gMeleeCombos + (m_nComboSet - 4) * sizeof(CMeleeCombo);
        if (ped->GetActiveWeapon().type == 9)
            ped->m_weaponAudio.AddAudioEvent(0x9a);
        if (m_nComboSet < 4) {
            char c = m_nLastCommand;
            if ((c == 8 || c == 0xa) && attack_anim->currentTime / attack_anim->hier->totalTime > shuffleSideEndTime && attack_anim->blendDelta > -4.0f) {
                attack_anim->blendDelta = -4.0f;
            } else if (c == 3) {
                if (field_26 == 3)
                    field_26 = 0;
                else if (attack_anim->blendDelta > -4.0f)
                    attack_anim->blendDelta = -4.0f;
            }
        } else if (m_nLastCommand == 2) {
            CMeleeCombo* cb = (CMeleeCombo*)comboAddr;
            if (field_26 == 2 && (attack_anim->flags & 1)) {
                if ((attack_anim->currentTime < cb->field_48 && attack_anim->currentTime + attack_anim->timeStep >= cb->field_48) ||
                    (attack_anim->currentTime < cb->field_4c && attack_anim->currentTime + attack_anim->timeStep >= cb->field_4c)) {
                    attack_anim->flags &= 0xfffe;
                    attack_anim->SetCurrentTime(cb->field_48);
                }
            } else if (field_26 != 2) {
                if (!(attack_anim->flags & 1) && attack_anim->blendAmount > 0.0f && attack_anim->blendDelta >= 0.0f)
                    attack_anim->blendDelta = -4.0f;
                if (field_26 >= 0xb) {
                    attack_anim->SetDeleteCallback(DefaultAnimCB, 0);
                    attack_anim = 0;
                }
            }
            if (field_26 == 2)
                field_26 = 0;
        } else {
            CMeleeCombo* cb = (CMeleeCombo*)comboAddr;
            CAnimBlendAssociation* a = attack_anim;
            if (a->blendAmount > 0.9f && a->blendDelta >= 0.0f) {
                int k = combo_move;
                if (a->currentTime > cb->rangeA[k] && a->currentTime - a->timeStep < cb->rangeA[k]) {
                    ped->m_audio.AddAudioEvent(0x3c, 0.0f, 1.0f, 0, 0, cb->animA[k], 0);
                    if (m_nComboSet == 5 && combo_move >= 0 && combo_move <= 2)
                        ped->m_audio.AddAudioEvent(0x3c, 0.0f, 1.0f, 0, 0, cb->animA[combo_move], gAeDoubleHitDelaysMs[combo_move]);
                    if (field_26 >= 0xb && field_26 <= 0xe)
                        field_26 = 0;
                    if (cb->hitLevel[combo_move] != 7) {
                        CVector v;
                        MultiplyMatrixWithVector(&v, ped->m_matrix, &gFightHitOffsets[cb->hitLevel[combo_move]]);
                        if (combo_move == 4)
                            v += ped->m_vecMoveSpeed * gTimeStep;
                        FightStrike(ped, &v);
                    }
                } else if (a->currentTime >= cb->rangeB[k]) {
                    if (field_26 >= 0xb && field_26 <= 0xe) {
                        char mv = combo_move;
                        if (mv == 0 || mv == 1) {
                            m_nComboSet = PickCombo(ped, field_26);
                            if (ped->IsPlayer())
                                StartMove(ped, GetNextComboMove(ped));
                            else
                                StartMove(ped, combo_move + 1);
                        } else if (mv == 3) {
                            if (ped->IsPlayer() && GetNextComboMove(ped) == 3)
                                StartMove(ped, 3);
                        } else if (mv == 4) {
                            if (m_nComboSet == 0xc && ped->IsPlayer()) {
                                attack_anim->SetCurrentTime((float)(cb->rangeA[combo_move] - 0.01f));
                            } else {
                                m_nComboSet = PickCombo(ped, field_26);
                                if (ped->IsPlayer())
                                    StartMove(ped, GetNextComboMove(ped));
                                else
                                    StartMove(ped, combo_move + 1);
                            }
                        }
                    }
                }
            }
        }
    }
    if (m_pTargetEntity) {
        CVector dir;
        dir.Difference(*EntityPos(m_pTargetEntity), *EntityPos(ped));
        float heading = atan2f(-dir.x, dir.y);
        ped->m_fAimingRotation = heading;
    } else if (ped->IsPlayer() && gUseMouse3rdPerson && ((CPlayerPed*)ped)->GetPad()->GetTarget()) {
        CVector dir = gCamera.m_cams[0].m_vecFront;
        float heading = atan2f(-dir.x, dir.y);
        ped->m_fAimingRotation = heading;
    }
    field_9 = 0;
    return false;
}

// 0x64b640
bool CTaskSimpleUseGun::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (field_3a && !gIkMgr.IsLooking(ped))
        field_3a = 0;
    if (field_39 && !gIkMgr.HasChain(0, ped))
        field_39 = 0;
    field_d = 0;
    if (!weapon_info) {
        if (ped->m_playerData && (char)ped->m_playerData->m_nChosenWeapon != ped->m_currentWeaponSlot)
            return false;
        CWeaponInfo* wi = GetWeaponInfo(ped->GetActiveWeapon().GetWeaponType(), ped->GetCurrentWeaponSkill());
        weapon_info = wi;
        if (weapon_info->fireType == 0 || WeaponFlag(weapon_info, 8)) {
            m_IsFinished = 1;
            weapon_info = 0;
            this->AbortIK(ped);
            if (ped->m_playerData)
                ped->m_playerData->m_fAttackButtonCounter = 0.0f;
            return true;
        }
        field_14 = 0.0f;
        field_18 = 0.0f;
    } else if (weapon_info != GetWeaponInfo(ped->GetActiveWeapon().GetWeaponType(), ped->GetCurrentWeaponSkill())) {
        MakeAbortable(ped, 1, 0);
    }
    {
        if (!WeaponFlag(weapon_info, 2) || !ped->m_playerData)
            ped->m_nThirdPedFlags |= 0x8000;
        if (m_IsFinished) {
            RemoveStanceAnims(ped, -4.0f);
            this->AbortIK(ped);
            if (ped->m_playerData)
                ped->m_playerData->m_fAttackButtonCounter = 0.0f;
            return true;
        }
        CPlayerPedData* pd = ped->m_playerData;
        if (pd && 0.0f < pd->m_fAttackButtonCounter)
            pd->m_fAttackButtonCounter = pd->m_fAttackButtonCounter * pow(CTaskSimpleUseGun::WEAPON_RE_AIM_RATE, gTimeStep);
        if (!m_IsInControl) {
            m_HasFiredGun = 0;
            field_14 = 0.0f;
            field_18 = 0.0f;
#ifdef GTA_PORT
            // Port: a frame countdown (255 frames, 1.5 s at 165 fps) before the task ends without a controller
            // (docs/fps T18). It counts 30 fps ticks (every frame at 30 fps); the frames between ticks keep waiting.
            if (!Port30Tick())
                return false;
#endif
            char c = field_38;
            field_38 = c - 1;
            if (c)
                return false;
            m_IsFinished = 1;
            RemoveStanceAnims(ped, -4.0f);
            this->AbortIK(ped);
            if (ped->m_playerData)
                ped->m_playerData->m_fAttackButtonCounter = 0.0f;
            return true;
        }
        field_38 = (char)0xff;
        unsigned duck = (ped->m_nPedFlags >> 26) & 1;
        bool a = duck ? (ped->m_nThirdPedFlags & 0x40000) != 0 : ((ped->m_thirdPedFlagBytes[2] & 1) &&!WeaponFlag(weapon_info, 1));
        if (a) {
            if (m_nLastCommand == 5 || (field_f == 5 && !field_2c)) {
                // fall to the anim step
            } else if (field_2c) {
                field_2c->blendDelta = -4.0f;
                field_2c->flags &= 0xfffe;
                field_2c->flags |= 4;
                this->AbortIK(ped);
                field_c = 1;
                if (m_nLastCommand == 3)
                    m_nLastCommand = 1;
                goto flags;
            } else if (field_f >= 1 && field_f <= 3) {
                this->AbortIK(ped);
                field_c = 1;
                if (m_nLastCommand == 3)
                    m_nLastCommand = 1;
                goto flags;
            }
        } else if (field_f == 5 && m_nLastCommand <= 3) {
            if (field_2c)
                field_2c->SetDeleteCallback(DefaultAnimCB, 0);
            field_2c = 0;
            this->AbortIK(ped);
        }
        if (!field_2c) {
            StartAnim(ped);
            if (!field_2c)
                (this)->AbortIK(ped);
            goto flags;
        }
        {
            CAnimBlendAssociation* an = field_2c;
            if (m_nLastCommand == 4) {
                if (an->animId != 0xe2 && an->animId != 0xe3 && 0.0f <= an->blendDelta)
                    an->blendDelta = -4.0f;
            } else if (m_nLastCommand == 5) {
                unsigned dk = (ped->m_nPedFlags >> 26) & 1;
                CMeleeCombo* cb = &gMeleeCombos[12]; // the gun-fire "combo": strike times rangeA, hit levels hitLevel
                if (0.9f < an->blendAmount && 0.0f <= an->blendDelta && cb->rangeA[dk] < an->currentTime && an->currentTime - an->timeStep < cb->rangeA[dk]) {
                    CVector v;
                    MultiplyMatrixWithVector(&v, (CMatrix*)((CPlaceable*)ped)->m_matrix, &gFightHitOffsets[cb->hitLevel[dk]]);
                    CTaskSimpleFight strike(field_1c, 0xb, 20000);
                    strike.m_nComboSet = 0x10;
                    strike.combo_move = dk;
                    strike.m_nLastCommand = 0xb;
                    strike.attack_anim = field_2c;
                    strike.FightStrike(ped, &v);
                    strike.attack_anim = 0;
                }
                if (field_1c) {
                    CVector* me = EntityPos(ped);
                    CVector* him = EntityPos(field_1c);
                    float dx = him->x - me->x;
                    float dy = him->y - me->y;
                    ped->m_fAimingRotation = atan2f(-dx, dy);
                }
            } else if (m_nLastCommand < 1 || m_nLastCommand > 3 || !(0.0f <= an->blendDelta)) {
                if (m_nLastCommand == 0 && 0.0f < an->blendAmount && 0.0f <= an->blendDelta)
                    an->blendDelta = -4.0f;
            } else {
                char duckArg = (ped->m_nPedFlags >> 26) & 1;
                float A = weapon_info->GetAnimLoopStart(duckArg);
                float B = weapon_info->GetAnimLoopEnd(duckArg);
                float C = weapon_info->GetAnimFireTime(duckArg);
                float D = (float)(C + (B - A) * 0.5);
                int slotState = ped->GetActiveWeapon().GetWeaponState();
                if (m_nLastCommand == 2 || m_nLastCommand == 3) {
                    an = field_2c;
                    if (an->blendAmount < 0.99f || slotState == 2) {
                        if ((an->flags & 1) && A <= an->currentTime && an->currentTime - an->timeStep < A) {
                            an->flags &= 0xfffe;
                            an->SetCurrentTime(A);
                        }
                    } else if (!(an->flags & 1) && A == an->currentTime) {
                        an->flags |= 1;
                    }
                }
                if (!WeaponFlag(weapon_info, 10)) {
                    an = field_2c;
                    if ((an->flags & 1) && C < an->currentTime && an->currentTime - an->timeStep <= C && (m_nLastCommand == 2 || m_nLastCommand == 3)) {
                        field_d |= 1;
                        m_HasFiredGun = 1;
                        if (0 < field_36)
                            field_36--;
                    }
                    if (WeaponFlag(weapon_info, 11) && !(ped->m_nThirdPedFlags & 0x20000) && (an->flags & 1) && D < an->currentTime && an->currentTime - an->timeStep <= D && (m_nLastCommand == 2 || m_nLastCommand == 3)) {
                        field_d |= 2;
                        m_HasFiredGun = 1;
                        if (0 < field_36)
                            field_36--;
                    }
                } else {
                    char st = m_nLastCommand;
                    if ((st == 2 || st == 3) && A < field_2c->currentTime && field_2c->currentTime < B && (field_2c->flags & 1)) {
                        if (!m_HasFiredGun || (st == 3 && field_36 > 0) || field_f == 2 || field_f == 3) {
                            field_d |= 1;
                            m_HasFiredGun = 1;
                            if (st < field_f)
                                m_nLastCommand = field_f;
                            field_f = 0;
                            if (m_nLastCommand == 3 && field_36 > 0)
                                field_36--;
                            else
                                field_36 = 0;
                        } else {
                            field_2c->flags &= 0xfffe;
                            field_2c->blendDelta = -4.0f;
                        }
                    }
                }
                an = field_2c;
                bool playing = (an->flags & 1) != 0;
                if (playing || (m_nLastCommand == 1 && field_f < 2) || (an->hier->totalTime <= an->currentTime && an->blendDelta < 0.0f)) {
                    if (m_nLastCommand == 1 && playing && ((A <= an->currentTime && an->currentTime - an->timeStep < A) || A <= an->timeStep + an->currentTime)) {
                        an->flags &= 0xfffe;
                        an->SetCurrentTime(A);
                    }
                } else {
                    if (m_nLastCommand <= 4 && field_f <= 4) {
                        if (0.0f < an->blendAmount && 0.0f <= an->blendDelta && slotState != 2)
                            an->flags |= 1;
                    } else if (!WeaponFlag(weapon_info, 18)) {
                        an->blendDelta = -4.0f;
                    } else {
                        an->flags |= 1;
                        if (field_2c->currentTime <= A)
                            an->SetCurrentTime(B);
                    }
                    char pend = field_f;
                    if (pend == 2 || pend == 3) {
                        m_nLastCommand = pend;
                        field_f = 0;
                        if (pend == 3)
                            field_36 = field_34;
                    } else if (m_nLastCommand == 1 && pend != 1) {
                        m_nLastCommand = 0;
                    }
                }
                an = field_2c;
                if (B < an->currentTime && an->currentTime - an->timeStep <= B) {
                    char pend = field_f;
                    if (pend == 2 || pend == 3 || (m_nLastCommand == 3 && field_36 > 0 && pend != 4)) {
                        an->SetCurrentTime(A);
                        if (slotState == 2)
                            field_2c->flags &= 0xfffe;
                        else
                            field_2c->flags |= 1;
                        pend = field_f;
                        if (pend == 2 || pend == 3) {
                            if (m_nLastCommand < pend)
                                m_nLastCommand = pend;
                            if (pend == 3 && field_36 == 0)
                                field_36 = field_34;
                            field_f = 0;
                        }
                    } else if (pend == 1) {
                        an->SetCurrentTime(A);
                        field_2c->flags &= 0xfffe;
                        field_f = 0;
                        m_nLastCommand = 1;
                    }
                }
                an = field_2c;
                if ((weapon_info != 0) && weapon_info->m_fBreakoutTime < an->currentTime && field_f == 7) {
                    m_IsFinished = 1;
                    if (!((an->flags >> 10) & 1))
                        an->blendDelta = -4.0f;
                    else
                        an->blendDelta = -1.0f;
                }
            }
            bool lowTarget = false;
            field_e = 0;
            if (IkFlag(&ped->m_pedIK, 2)) {
                CVector v;
                if (field_1c) {
                    if ((field_1c->m_type & 7) == 3) {
                        ((CPed*)field_1c)->GetBonePosition(&v, 3, 0);
                        if (((CPed*)field_1c)->m_fHealth <= 0.0f)
                            lowTarget = true;
                    } else {
                        v = *EntityPos(field_1c);
                    }
                } else if (ped->IsPlayer() && gCamera.m_cams[0].GetMode() == 0x35) {
                    CVector pos = *EntityPos(ped);
                    CVector buf;
                    pos.x = pos.x + 0.0f;
                    pos.y = pos.y + 0.0f;
                    pos.z = (pos.z + 0.7f);
                    gCamera.Find3rdPersonCamTargetVector(20.0f, pos, &buf.x, &v.x);
                } else {
                    v = field_20;
                }
                if (v.x != 0.0f || v.y != 0.0f) {
                    CVector* me = EntityPos(ped);
                    v.x = v.x - me->x;
                    v.y = v.y - me->y;
                    v.z = v.z - me->z;
                    v.Normalise();
                    float ang = atan2f(-v.x, v.y) - ped->m_fCurrentRotation;
                    if (ang > PI)
                        ang = (ang - TWO_PI);
                    else if (ang < -PI)
                        ang = (ang + TWO_PI);
                    if ((float)(2.0071287f - (double)(int)lowTarget * 0.69813174f) < ang || ang < (float)((double)(int)lowTarget * 0.69813174f - 2.268928f))
                        field_e = 1;
                    CVector up = ((CPlaceable*)ped)->GetUp();
                    float dot = DotProduct(v, up);
                    if (lowTarget && dot < -0.8f)
                        field_e = 1;
                }
                if (!(ped->m_nPedFlags & 0x4000000) && (ped->m_thirdPedFlagBytes[2] & 1))
                    field_e = 1;
            }
            if (m_nLastCommand != 0 && m_nLastCommand < 4 && field_e == 0) {
                AimGun(ped);
                goto flags;
            }
        }
        this->AbortIK(ped);
    }
flags:
    {
        if (!WeaponFlag(weapon_info, 1) || (ped->m_nPedFlags & 0x4000000) || m_HasMoveControl)
            SetMoveAnim(ped);
        if (field_f < 6 && (field_f != 4 || (m_nLastCommand != 2 && m_nLastCommand != 3)))
            field_f = 0;
        m_IsInControl = 0;
        return false;
    }
}

// 0x64eca0
bool CTaskSimpleGangDriveBy::ProcessPed(CPed* p) {
    CPed* ped = p;
    CWeaponInfo* wi = GetWeaponInfo(ped->GetActiveWeapon().GetWeaponType(), ped->GetCurrentWeaponSkill());
    if (wi && wi->fireType != 1)
        return true;
    if (ped->m_pVehicle && !ped->m_pVehicle->CanPedLeanOut(ped))
        return true;
    if (m_bIsFinished)
        return true;
    if (!m_nLOSCheckTime) {
        unsigned now = gTimeMs;
        m_nLOSCheckTime = (int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 1000.0) + now;
    }
    if (!m_pWeaponInfo)
        m_pWeaponInfo = GetWeaponInfo(ped->GetActiveWeapon().GetWeaponType(), ped->GetCurrentWeaponSkill());
    if (!(ped->m_nPedFlags & 0x100) || !ped->m_pVehicle || ped->m_fHealth < 1.0f) {
        MakeAbortable(ped, 1, 0);
        return true;
    }
    if (!ped->IsPlayer())
        ped->m_nFourthPedFlags |= 0x100000;
    if (!m_nRequiredAnimGroup) {
        if (ped->m_pVehicle->m_nVehicleSubType == 2) {
            m_nRequiredAnimGroup = 0x4b;
            m_bSeatRHS = 0;
        } else if (ped->m_pVehicle->m_nVehicleType == 9) {
            if (((CBike*)ped->m_pVehicle)->m_rideAnimGroup == 2 && ped->m_pVehicle->m_driver == ped)
                m_nRequiredAnimGroup = 0x4a;
            else
                m_nRequiredAnimGroup = 0x49;
            m_bSeatRHS = 0;
        } else {
            if (ped->m_pVehicle->m_nVehicleSubType == 0) {
                char nDoor;
                if (ped == ped->m_pVehicle->m_passengers[0]) {
                    nDoor = 8;
                    m_bSeatRHS = 1;
                } else if (ped == ped->m_pVehicle->m_passengers[1]) {
                    nDoor = 0xb;
                    m_bSeatRHS = 0;
                } else if (ped == ped->m_pVehicle->m_passengers[2]) {
                    nDoor = 9;
                    m_bSeatRHS = 1;
                } else {
                    goto noWindow;
                }
                ped->m_pVehicle->SetWindowOpenFlag(*(int*)&nDoor);
            noWindow:;
            }
            m_nRequiredAnimGroup = 0x48;
        }
        if (!ped->IsPlayer() && ped->m_pWeaponObject == 0)
            ped->AddWeaponModel(GetWeaponInfo(ped->GetActiveWeapon().GetWeaponType(), 1)->model);
    }
    if (ped->IsPlayer())
        SetupStaticAnimForPlayer(ped);
    else
        SetupStaticAnimForNPC(ped);
    if (m_nRequiredAnimGroup == 0x4a && ped->m_pVehicle->m_nVehicleType == 9)
        ((CBike*)ped->m_pVehicle)->m_nFixLeftHand = 1; // vehicle type 9 is a bike
    if (ManageAnim(ped)) {
        CAnimBlendAssociation* an = m_pAnimAssoc;
        if (AssocIsFlagSet(an, 1) && an->currentTime > CTaskSimpleGangDriveBy::ANIM_LOOP_FIRE && an->currentTime - an->timeStep <= CTaskSimpleGangDriveBy::ANIM_LOOP_FIRE && (m_nLastCommand == 2 || m_nLastCommand == 3))
            FireGun(ped);
        an = m_pAnimAssoc;
        if (!AssocIsFlagSet(an, 1) && m_nAttackTimer <= 0 &&
            (m_nNextCommand == 2 || m_nNextCommand == 3) &&
            (an->currentTime < an->hier->totalTime || an->blendDelta >= 0.0f)) {
            an->flags |= 1;
            unsigned short ammo = (unsigned short)m_pWeaponInfo->clipSize;
            short ammoSigned = (short)ammo;
            m_nBurstShots = (char)RandomRange(1, (int)(ammoSigned * 0.5));
            m_nLastCommand = m_nNextCommand;
            m_nNextCommand = 0;
        } else if (!AssocIsFlagSet(an, 1) && m_nNextCommand == 7) {
            an->flags |= 1;
            m_nLastCommand = m_nNextCommand;
            m_nNextCommand = 7;
        } else if (!AssocIsFlagSet(an, 1) && an->animId != m_nRequiredAnimID) {
            an->flags |= 1;
        } else if (m_nLastCommand == 1 && AssocIsFlagSet(an, 1) && an->animId == m_nRequiredAnimID &&
                   an->currentTime > CTaskSimpleGangDriveBy::ANIM_LOOP_START && an->currentTime - an->timeStep <= CTaskSimpleGangDriveBy::ANIM_LOOP_START) {
            an->flags &= 0xfffe;
            m_pAnimAssoc->SetCurrentTime(CTaskSimpleGangDriveBy::ANIM_LOOP_START);
        }
        an = m_pAnimAssoc;
        if (an->animId == m_nRequiredAnimID && an->currentTime > CTaskSimpleGangDriveBy::ANIM_LOOP_END && an->currentTime - an->timeStep <= CTaskSimpleGangDriveBy::ANIM_LOOP_END) {
            if (ped->GetActiveWeapon().state == 2 && m_nNextCommand <= 2) {
                m_nNextCommand = 2;
                m_nAttackTimer = 2000;
            } else if (((m_nNextCommand == 2 || m_nNextCommand == 3) || (m_nLastCommand == 3 && m_nBurstShots > 0)) && m_bInRangeToShoot) {
                an->SetCurrentTime(CTaskSimpleGangDriveBy::ANIM_LOOP_START);
                m_pAnimAssoc->flags |= 1;
                if (m_nNextCommand > m_nLastCommand)
                    m_nLastCommand = m_nNextCommand;
                m_nNextCommand = 0;
                if (m_nLastCommand == 3)
                    m_nBurstShots--;
                else
                    m_nBurstShots = 0;
            } else if (m_nNextCommand == 1) {
                an->SetCurrentTime(CTaskSimpleGangDriveBy::ANIM_LOOP_START);
                m_pAnimAssoc->flags &= 0xfffe;
                m_nNextCommand = 0;
                m_nLastCommand = 1;
                m_nAttackTimer = -1;
            }
        }
    }
    if (m_nLastCommand != 0 && m_nLastCommand < 4 && m_pAnimAssoc) {
        CAnimBlendAssociation* an = m_pAnimAssoc;
        if (an->blendAmount > 0.5f || (an->blendDelta > 0.0f && !AssocIsFlagSet(an, 1)))
            AimGun(ped);
    }
    unsigned short t = m_nAttackTimer;
    if ((short)t < 0)
        m_nAttackTimer = RandomRange(200, (100 - m_nFrequencyPercentage) * 100);
    else
        m_nAttackTimer = t - GetTimeElapsedInMilliseconds();
    if (ped->IsPlayer() && m_nNextCommand < 4) {
        m_nAttackTimer = 0;
        CPad* pad = ((CPlayerPed*)ped)->GetPad();
        m_nNextCommand = (pad->GetWeapon(ped) != 0) + 1;
    } else if (m_nNextCommand == 0) {
        switch (m_nLastCommand) {
            case 0:
                if (m_bInWeaponRange)
                    m_nNextCommand = 1;
                break;
            case 1:
                if (m_nFrequencyPercentage == 0 && m_bInWeaponRange) {
                    m_nNextCommand = 1;
                } else if (m_bInRangeToShoot) {
                    m_nNextCommand = 3;
                } else if (m_nAttackTimer <= 0) {
                    m_nAttackTimer = GetTimeElapsedInMilliseconds() * 2;
                }
                break;
            case 6:
            case 7:
                m_nNextCommand = 7;
                break;
            default:
                if (m_bInWeaponRange)
                    m_nNextCommand = 1;
                break;
        }
    }
    if (m_nLastCommand != 4 && !m_pAnimAssoc && (m_nLastCommand == 7 || m_nNextCommand == 7))
        m_bIsFinished = 1;
    if (ped->IsPlayer())
        ped->GetActiveWeapon().Update(ped);
    CVehicle* v = ped->m_pVehicle;
    float sp = v->m_vecMoveSpeed.x * v->m_vecMoveSpeed.x + v->m_vecMoveSpeed.y * v->m_vecMoveSpeed.y;
    if (sp > 0.5f) {
        ped->Say(0x1f, 0, 1.0f, 0, 0, 0);
        return false;
    }
    if (sp < 0.01f)
        ped->Say(0x1e, 0, 1.0f, 0, 0, 0);
    return false;
}

// file-local inline copies of CPedIK::SetFlag and the magnitude expression: the inline expansion changes
// the scheduling (the original source saw these bodies inline)
static inline void SetIkFlag(CPedIK* ik, unsigned flag) { ik->m_flags |= flag; }
static inline float StealthDist(const CVector& v) { return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }

// 0x650690
bool CTaskSimpleStealthKill::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (field_14 || !m_target)
        return true;
    if (!m_anim) {
        if (!m_bKeepTargetAlive)
            ped->SetPedState(0x38);
        ManageAnim(ped);
        if (!m_anim && m_bIsFinished)
            return false;
    }
    SetIkFlag(&ped->m_pedIK, 8);
    CVector* me = EntityPos(ped);
    CVector* him = EntityPos(m_target);
    CVector d = *him - *me;
    if (m_bKeepTargetAlive) {
        float dist = StealthDist(d);
        dist = (float)(dist - 1.0);
        if (fabsf(dist) > 0.02f) {
            float lim = (float)(gTimeStep * 0.05f);
            if (dist > lim) dist = lim;
            ped->m_fAnimMovingShiftLocalX = 0.0f;
            ped->m_fAnimMovingShiftLocalY = dist;
        }
        ped->m_fAimingRotation = atan2f(-d.x, d.y);
    } else if (!m_anim || m_anim->animId == 0x15d) {
        d.x = (float)(d.x * -1.0);
        d.y = (float)(d.y * -1.0); // sic: the heading comes out turned half a circle
        ped->m_fAimingRotation = atan2f(-d.x, d.y);
    }
    return false;
}

// 0x6425b0
CTaskSimpleStealthKill::CTaskSimpleStealthKill(char a, CEntity* target, int b) {
    m_bKeepTargetAlive = a;
    m_target = (CPed*)target;
    m_animGrpId = b;
    field_14 = 0;
    m_bIsFinished = 0;
    m_anim = 0;
    field_1c = 0;
    if (target)
        target->RegisterReference((CEntity**)&m_target);
}

// 0x6426a0
bool CTaskSimpleStealthKill::MakeAbortable(CPed* ped, int prio, CEvent* e) {
    if (prio == 2) {
        if (m_anim) {
            m_anim->blendDelta = -1000.0f;
            m_anim->SetDeleteCallback(DefaultAnimCB, 0);
            m_anim = 0;
        }
        field_14 = 1;
        return true;
    }
    if (prio == 1 && !m_bKeepTargetAlive && m_anim && m_anim->animId == 0x15e && e && e->GetEventType() == 9 && ((CEventDamage*)e)->m_pSourceEntity == m_target) {
        field_14 = 1;
        m_anim->SetDeleteCallback(DefaultAnimCB, 0);
        m_anim = 0;
        return true;
    }
    return false;
}

// 0x642790
CTaskComplexKillPedFromBoat::CTaskComplexKillPedFromBoat(CPed* target) {
    m_TargetPed = target;
    if (target)
        target->RegisterReference((CEntity**)&m_TargetPed);
}

// 0x642860
CTask* CTaskComplexKillPedFromBoat::CreateNextSubTask(CPed* p) { return new CTaskSimpleStandStill(0, true, false, 8.0f); }

// 0x6428d0
CTask* CTaskComplexKillPedFromBoat::CreateFirstSubTask(CPed* p) {
    p->m_nPedFlags |= 0x200000;
    return new CTaskSimpleStandStill(0, true, false, 8.0f);
}

// 0x642950
CTask* CTaskComplexKillPedFromBoat::ControlSubTask(CPed* p) {
    CTask* sub = m_pSubTask;
    int type = sub->GetTaskType();
    CPed* ped = p;
    switch (type) {
        case 0xcb:
            if (ped->m_pedType == 6 && m_TargetPed && m_TargetPed->IsPlayer() && FindPlayerWanted(-1)->m_WantedLevel != 0 && m_pSubTask->MakeAbortable(ped, 1, 0))
                sub = new CTaskComplexKillPedOnFoot(m_TargetPed, -1, 0, 0, 0, 1);
            return sub;
        case 0x3e8:
            if (ped->m_pedType == 6) {
                if (m_TargetPed && m_TargetPed->IsPlayer()) {
                    if ((m_TargetPed->m_nPedFlags & 0x100) && m_TargetPed->m_pVehicle) {
                        if (m_TargetPed->m_pVehicle->m_vehicleAudio.m_AuSettings.VehicleAudioType == 3)
                            AudioEngine.SayPedless(0x34, 0xad, ped, 0, 1.0f, 0, 0, 0);
                    } else if (m_TargetPed->m_physicalFlags & 0x100) {
                        AudioEngine.SayPedless(0x34, 0xaf, ped, 0, 1.0f, 0, 0, 0);
                    }
                }
                if (ped->m_pedType == 6 && m_TargetPed && m_TargetPed->IsPlayer() && FindPlayerWanted(-1)->m_WantedLevel == 0 && m_pSubTask->MakeAbortable(ped, 1, 0))
                    sub = new CTaskSimpleStandStill(0, true, false, 8.0f);
            }
            return sub;
    }
    return sub;
}

// 0x642b20
bool CTaskSimpleSetCharIgnoreWeaponRangeFlag::ProcessPed(CPed* p) {
    struct FourthFlagsBits { unsigned int pad : 9; unsigned int bIgnoreWeaponRange : 1; };
    ((FourthFlagsBits*)&p->m_nFourthPedFlags)->bIgnoreWeaponRange = (unsigned char)field_8;
    return true;
}

// 0x642b90 target: ??0CTaskComplexSeekCoverUntilTargetDead@@QAE@PAVCPed@@@Z
CTaskComplexSeekCoverUntilTargetDead::CTaskComplexSeekCoverUntilTargetDead(CPed* target) {
    m_groupId = -1;
    m_targetPed = target;
    m_coverPed = 0;
    if (target)
        target->RegisterReference((CEntity**)&m_targetPed);
}

// 0x642c90
CPed* CTaskComplexSeekCoverUntilTargetDead::FindLiveGroupMember() {
    CPed* ped = 0;
    if (m_groupId >= 0) {
        CPedGroupMembership* mem = &gPedGroups[m_groupId].membership;
        CPed* p = mem->GetLeader();
        if (p && p->IsAlive())
            ped = p;
        else {
            for (int i = 0; i < 7; i++) {
                CPedGroupMembership* members = &gPedGroups[m_groupId].membership;
                CPed* pMember = members->GetMember(i);
                if (pMember && pMember->IsAlive()) {
                    ped = pMember;
                    break;
                }
            }
        }
    } else if (m_targetPed && m_targetPed->IsAlive()) {
        ped = m_targetPed;
    }
    return ped;
}

// 0x642d20
CPed* CTaskComplexSeekCoverUntilTargetDead::GetCoverPed(CPed* ped) {
    float best = 3.4028234663852886e+38f;
    CPed* nearest = 0;
    CPedGroup* group = FindPedGroupOf(ped);
    if (group) {
        int i = 0;
        CPedGroupMembership* members = &group->membership;
        for (; i < 8; i++) {
            CPed* m = members->GetMember(i);
            if (!m || m == ped || m->m_weapons[m->m_currentWeaponSlot].IsTypeMelee() || !m->IsAlive())
                continue;
            CVector* mp = EntityPos(m);
            CVector* pp = ped->GetPosition();
            CVector d = *pp - *mp;
            float d2 = d.MagnitudeSqr();
            if (d2 < best) {
                best = d2;
                nearest = m;
            }
        }
    }
    return nearest;
}

// 0x642e20
CTask* CTaskSimpleFight::Clone() { return new CTaskSimpleFight(m_pTargetEntity, m_nLastCommand, m_nIdlePeriod); }

// 0x642e90
CTask* CTaskSimpleFightingControl::Clone() { return new CTaskSimpleFightingControl(m_target, m_angleRad, m_maxAttackRange); }

// 0x642f30
CTask* CTaskSimpleUseGun::Clone() {
    return new CTaskSimpleUseGun(field_1c, field_20, m_nLastCommand, field_34, field_3b);
}

// 0x642fc0
CTask* CTaskSimpleGunControl::Clone() {
    CTaskSimpleGunControl* t = new CTaskSimpleGunControl(m_targetEntity, &m_targetPos, &m_moveTarget, m_firingTask, m_burstAmmoCnt, m_leisureDurMs);
    t->field_3a = field_3a; // sic: also when the allocation failed
    return t;
}

// 0x643030
CTask* CTaskSimpleThrowProjectile::Clone() { return new CTaskSimpleThrowProjectile(m_TargetEntity, m_TargetPos); }

// 0x643120
CTask* CTaskSimpleBeKickedOnGround::Clone() { return new CTaskSimpleBeKickedOnGround; }

static inline void SetBeHitAnimAdded(CTaskSimpleBeHit* t, int id, int group, char added) {
    t->anim_id = id;
    t->m_nAnimGroup = group;
    t->m_bAnimAdded = added;
}
// 0x643270
CTask* CTaskSimpleBeHit::Clone() {
    CTaskSimpleBeHit* t = new CTaskSimpleBeHit(m_Attacker, m_eHitZone, m_nDirn, m_nHitPower);
    SetBeHitAnimAdded(t, anim_id, m_nAnimGroup, m_bAnimAdded);
    return t;
}

// 0x643330
CTask* CTaskComplexReactToAttack::Clone() {
    return new CTaskComplexReactToAttack(field_10, field_14, field_18, field_1c, field_20);
}

// 0x6433d0
CTask* CTaskComplexKillPedOnFoot::Clone() {
    CTaskComplexKillPedOnFoot* t = new CTaskComplexKillPedOnFoot(m_PedToKill, m_Time, m_PedFlags, m_ActionDelay, m_ActionChance, m_Competence);
    struct KillFlagsBits {
        unsigned char pad : 4;
        unsigned char b4 : 1;
        unsigned char b5 : 1;
    };
    ((KillFlagsBits*)&t->field_c)->b4 = ((KillFlagsBits*)&field_c)->b4;
    ((KillFlagsBits*)&t->field_c)->b5 = ((KillFlagsBits*)&field_c)->b5;
    return t;
}

// 0x643460
CTask* CTaskComplexKillPedOnFootStealth::Clone() { return new CTaskComplexKillPedOnFootStealth(m_PedToKill); }

// 0x6434c0
CTask* CTaskComplexKillPedOnFootMelee::Clone() { return new CTaskComplexKillPedOnFootMelee(m_target); }

// 0x643570
CTask* CTaskComplexKillPedOnFootArmed::Clone() {
    CTaskComplexKillPedOnFootArmed* t = new CTaskComplexKillPedOnFootArmed(m_target, m_duckingConditions, m_lengthOfDuck, m_duckChancePerc, (int)(signed char)m_competence);
    t->m_aimImmediate = m_aimImmediate;
    return t;
}

// 0x6435e0
CTask* CTaskComplexDestroyCar::Clone() { return new CTaskComplexDestroyCar(m_VehicleToDestroy, field_14, field_18, field_1c); }

// 0x643670
CTask* CTaskComplexDestroyCarMelee::Clone() { return new CTaskComplexDestroyCarMelee(m_VehToDestroy); }

// 0x643780
CTask* CTaskComplexRoadRage::Clone() { return new CTaskComplexRoadRage(m_rageWith); }

// 0x643800
CTask* CTaskSimpleGangDriveBy::Clone() {
    CTaskSimpleGangDriveBy* t = new CTaskSimpleGangDriveBy(m_pTargetEntity, &m_vecCoords, m_fAbortRange, m_nFrequencyPercentage, m_nDrivebyStyle, m_bSeatRHS);
    t->field_e = field_e;
    return t;
}

// 0x6438f0
CTask* CTaskComplexKillPedGroupOnFoot::Clone() { return new CTaskComplexKillPedGroupOnFoot(m_grpId, m_currPedToKill); }

// 0x643970
CTask* CTaskSimpleStealthKill::Clone() { return new CTaskSimpleStealthKill(m_bKeepTargetAlive, m_target, m_animGrpId); }

// 0x643a10
CTask* CTaskComplexKillPedFromBoat::Clone() { return new CTaskComplexKillPedFromBoat(m_TargetPed); }

// 0x643a90
CTask* CTaskComplexSeekCoverUntilTargetDead::Clone() {
    if (m_groupId >= 0)
        return new CTaskComplexSeekCoverUntilTargetDead(m_groupId);
    return new CTaskComplexSeekCoverUntilTargetDead(m_targetPed);
}

// 0x643b70 target: ??_GCTaskSimpleFight@@UAEPAXI@Z

// 0x643ba0
bool CTaskSimpleFight::MakeAbortable(CPed* p, int prio, CEvent* e) {
    CPed* ped = p;
    if (prio != 1 && prio != 2) {
        field_26 = 1;
        return false;
    }
    CEvent* ev = e;
    if (ev && (ev->GetEventPriority() <= 0x1f || ev->GetEventPriority() == 0x3c))
        return false;
    if (attack_anim) {
        if (prio == 2)
            attack_anim->blendDelta = -1000.0f;
        attack_anim->SetDeleteCallback(DefaultAnimCB, 0);
        attack_anim = 0;
    }
    if (stance_anim) {
        stance_anim->SetDeleteCallback(DefaultAnimCB, 0);
        if (stance_anim->blendAmount > 0.0f && stance_anim->blendDelta >= 0.0f) {
            if (prio == 2)
                CAnimManager::BlendAnimation(ped->m_rwObject, ped->m_animGroup, 3, 1000.0f);
            else
                CAnimManager::BlendAnimation(ped->m_rwObject, ped->m_animGroup, 3, 16.0f);
        }
        stance_anim = 0;
    }
    if (ped && ped->IsPlayer()) {
        CPlayerPedData* pd = ped->m_playerData;
        pd->m_vecFightMovementX = 0.0f;
        pd->m_vecFightMovementY = 0.0f;
        SetPlayerMoveAnim(ped);
    }
    field_8 = 1;
    return true;
}

// 0x643cd0
void CTaskSimpleFight::StartMove(CPed* ped, int move) {
    if (move < 0) {
        field_26 = 0;
        return;
    }
    if (attack_anim) {
        attack_anim->SetDeleteCallback(DefaultAnimCB, 0);
        attack_anim = 0;
    }
    char state = field_26;
    switch (state) {
        case 11:
        case 12:
        case 13:
        case 14: {
            combo_move = (char)move;
            field_14 = 1;
            attack_anim = CAnimManager::BlendAnimation(ped->m_rwObject,
                gMeleeCombos[m_nComboSet - 4].animGroup, (char)move + 214, 8.0f);
            attack_anim->SetFinishCallback(FinishMeleeAnimCB, this);
            if (combo_move == 3 && attack_anim->currentTime != 0.0f)
                attack_anim->SetCurrentTime(gMeleeCombos[m_nComboSet - 4].field_44);
            if (ped->m_playerData) {
                float speed = GetStatModifier(3);
                attack_anim->speed = speed;
                if (combo_move < 4)
                    ped->SetMoveState(1);
            }
            break;
        }
        case 0: {
            m_nComboSet = 0;
            combo_move = 0;
            field_14 = 0;
            if (ped->m_nMoveState >= 4 && ped->IsPlayer()) {
                field_8 = 1;
                break;
            }
            m_nComboSet = IdleCombo(this, ped);
            if (!stance_anim) {
                stance_anim = CAnimManager::BlendAnimation(ped->m_rwObject, gMeleeCombos[m_nComboSet - 4].animGroup, 0xdf, 8.0f);
                stance_anim->SetDeleteCallback(FinishMeleeAnimCB, this);
            } else if (stance_anim->blendAmount < 1.0f && stance_anim->blendDelta <= 0.0f) {
                stance_anim = CAnimManager::BlendAnimation(ped->m_rwObject, gMeleeCombos[m_nComboSet - 4].animGroup, 0xdf, 8.0f);
            }
            if (ped->IsPlayer()) {
                CPlayerPedData* pd = ped->m_playerData;
                pd->m_vecFightMovementX = 0.0f;
                pd->m_vecFightMovementY = 0.0f;
                SetPlayerMoveAnim(ped);
            }
            m_nComboSet = 0;
            break;
        }
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10: {
            if (ped->IsPlayer())
                break;
            field_14 = 0;
            m_nComboSet = 1;
            if (field_26 == 7) {
                combo_move = 0;
                attack_anim = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x2d, 8.0f);
            } else if (field_26 == 9) {
                combo_move = 2;
                attack_anim = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x2e, 8.0f);
            } else {
                if (field_26 == 8)
                    combo_move = 1;
                else if (field_26 == 10)
                    combo_move = 2;
                else
                    combo_move = field_26 - 3;
                attack_anim = CAnimManager::BlendAnimation(ped->m_rwObject, 0, combo_move + 41, 8.0f);
            }
            if (field_26 == 3) {
                attack_anim->SetDeleteCallback(FinishMeleeAnimCB, this);
                attack_anim->flags |= 4;
            } else {
                attack_anim->flags &= 0xfffd;
                attack_anim->flags &= 0xffdf;
                attack_anim->flags |= 8;
                attack_anim->SetFinishCallback(FinishMeleeAnimCB, this);
            }
            break;
        }
        case 2: {
            combo_move = 0;
            field_14 = 0;
            if (!(gMeleeCombos[m_nComboSet - 4].flags & 0x200))
                m_nComboSet = 4;
            attack_anim = CAnimManager::BlendAnimation(ped->m_rwObject, gMeleeCombos[m_nComboSet - 4].animGroup, 0xde, 8.0f);
            attack_anim->SetFinishCallback(FinishMeleeAnimCB, this);
            break;
        }
        case 1:
        case 15:
        case 16:
        case 17:
        case 18: {
            if (ped->m_playerData) {
                CPlayerPedData* pd = ped->m_playerData;
                pd->m_vecFightMovementX = 0.0f;
                pd->m_vecFightMovementY = 0.0f;
                SetPlayerMoveAnim(ped);
                if (state == 0x11)
                    ped->m_playerData->m_fMoveBlendRatio = 2.0f;
                else if (state == 0x10)
                    ped->m_playerData->m_fMoveBlendRatio = 1.0f;
            } else {
                if (state == 0x11)
                    ped->SetMoveState(6);
                else if (state == 0x10)
                    ped->SetMoveState(4);
                else
                    ped->SetMoveState(1);
                ped->m_nSwimmingMoveState = ped->m_nMoveState;
            }
            if (state == 0x11)
                CAnimManager::BlendAnimation(ped->m_rwObject, ped->m_animGroup, 1, 8.0f);
            else if (state == 0x10)
                CAnimManager::BlendAnimation(ped->m_rwObject, ped->m_animGroup, 0, 8.0f);
            else if (state == 0xf)
                CAnimManager::BlendAnimation(ped->m_rwObject, ped->m_animGroup, 3, 4.0f);
            else if (state == 0x12 && (ped->m_nPedFlags & 0x4000000) && ped->GetIntelligence()->GetTaskDuck(1))
                CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x37, 4.0f);
            else
                CAnimManager::BlendAnimation(ped->m_rwObject, ped->m_animGroup, 3, 2.0f);
            if (stance_anim)
                stance_anim->flags &= 0xfffe;
            else
                field_8 = 1;
            field_26 = 0x10;
            break;
        }
    }
    m_nLastCommand = field_26;
    field_26 = 0;
}

// 0x6442c0
bool CTaskSimpleFight::FightStrike(CPed* ped, CVector* pos) {
    CVector vecDelta;
    unsigned char nHit = false;
    unsigned char nColPieceType = 0;
    unsigned char nSwingMissed = true;
    float fTempDist;
    float fSphereDist = 0.0f;
    float fBoundCentreDist = 0.0f;
    GetWeaponInfo(ped->m_weapons[ped->m_currentWeaponSlot].type, 1);
    CMeleeCombo& currentCombo = gMeleeCombos[m_nComboSet - 4];
    CMatrix matTestPoint;
    if (ped == FindPlayerPed(-1) && ped->m_weapons[ped->m_currentWeaponSlot].type)
        CGlass::BreakGlassPhysically(pos->x, pos->y, pos->z, currentCombo.radius[combo_move]);
    CPedIntelligence* intel = ped->m_intelligence;
    CEntity** ppClosePeds = intel->m_pedScanner.m_apEntities;
    CEntity** ppCloseCars = intel->m_vehicleScanner.m_apEntities;
    CEntity* ppCloseObjects[16];
    short nNumObj = 0;
    CPed* pConnectWithPed = NULL;
    if (ped->IsPlayer())
        FindObjectsByPositionInRange(pos, 5.0f, 1, &nNumObj, 0x10, ppCloseObjects, 0, 0, 0, 1, 0);
    FightSetUpCol(currentCombo.radius[combo_move]);
    CMatrix matTestStrike(*ped->m_matrix);
    matTestStrike.SetTranslateOnly(pos->x, pos->y, pos->z);
    for (int i = 0; i < 2 * 16 + nNumObj; i++) {
        CEntity* pCloseEntity;
        CPed* pHitPed = NULL;
        CVehicle* pHitCar = NULL;
        CObject* pHitObj = NULL;
        if (i < 16) {
            pCloseEntity = ppClosePeds[i];
            pHitPed = (CPed*)pCloseEntity;
        } else if (i < 32) {
            pCloseEntity = ppCloseCars[i - 16];
            pHitCar = (CVehicle*)pCloseEntity;
        } else {
            pCloseEntity = ppCloseObjects[i - 32];
            pHitObj = (CObject*)pCloseEntity;
        }
        if (pCloseEntity == NULL)
            continue;
        fSphereDist = currentCombo.radius[combo_move] +
            gModelInfos[pCloseEntity->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
        if (pHitPed && currentCombo.hitLevel[combo_move] >= 4)
            fSphereDist += currentCombo.radius[combo_move] * 0.5;
        if ((pHitPed && ((pHitPed->m_flags & 1) || !pHitPed->IsAlive() ||
                         ((pHitPed->m_nPedFlags & 0x100) && pHitPed->m_pVehicle &&
                          pHitPed->m_pVehicle->m_nVehicleType == 9))) ||
            (pHitCar && pHitCar->m_nVehicleType == 0) ||
            (pHitObj && (pHitObj->m_flags & 1))) {
            if (pHitPed) {
                CVector boundCentre;
                CVector* bc = pCloseEntity->GetBoundCentre(&boundCentre);
                float dx = bc->x - pos->x;
                float dy = bc->y - pos->y;
                fBoundCentreDist = dx * dx + dy * dy;
            } else {
                CVector boundCentre;
                CVector* bc = pCloseEntity->GetBoundCentre(&boundCentre);
                float dx = bc->x - pos->x;
                float dy = bc->y - pos->y;
                float dz = bc->z - pos->z;
                fBoundCentreDist = dx * dx + dy * dy + dz * dz;
            }
            if (fBoundCentreDist < fSphereDist * fSphereDist) {
                if (pHitPed) {
                    int nCountLoops = 0;
                    CColData* pColData = ((CPedModelInfo*)gModelInfos[pHitPed->m_modelIndex])
                        ->AnimatePedColModelSkinnedWorld(pHitPed->m_rwObject)->m_pColData;
                    nHit = false;
                    while (nCountLoops < 2) {
                        short nSpheres = pColData->m_nNumSpheres;
                        for (int j = 0; j < nSpheres; j++) {
                            vecDelta = pColData->m_pSpheres[j].m_center - *pos;
                            fTempDist = vecDelta.MagnitudeSqr();
                            fSphereDist = pColData->m_pSpheres[j].m_radius + currentCombo.radius[combo_move];
                            fSphereDist *= fSphereDist;
                            if (fTempDist < fSphereDist) {
                                nColPieceType = 3;
                                CPed* pTempPed = FightHitPed(ped, pHitPed, pos, &vecDelta, nColPieceType);
                                if (pTempPed)
                                    pConnectWithPed = pTempPed;
                                nSwingMissed = false;
                                nHit = true;
                                break;
                            }
                        }
                        if (!nHit && currentCombo.hitLevel[combo_move] >= 4) {
                            *pos += ped->m_matrix->up * 1.5 * currentCombo.radius[combo_move];
                            nCountLoops++;
                        } else {
                            nCountLoops = 10;
                        }
                    }
                } else {
                    if (!pCloseEntity->m_matrix) {
                        pCloseEntity->AllocateMatrix();
                        pCloseEntity->m_placement.UpdateMatrix(pCloseEntity->m_matrix);
                    }
                    CMatrixLink* m = pCloseEntity->m_matrix;
                    if (ProcessColModels(&matTestStrike, &gStrikeColModel, m, pCloseEntity->GetColModel(),
                                         gSharedTempColPoints, 0, 0, 0) > 0) {
                        if (pHitCar)
                            FightHitCar(ped, pHitCar, &gSharedTempColPoints[0].point, &gSharedTempColPoints[0].normal,
                                        gSharedTempColPoints[0].field_24[0], gSharedTempColPoints[0].surfaceB);
                        else if (pHitObj)
                            FightHitObj(ped, pHitObj, &gSharedTempColPoints[0].point, &gSharedTempColPoints[0].normal,
                                        gSharedTempColPoints[0].field_24[0], gSharedTempColPoints[0].surfaceB);
                    }
                }
            }
        }
    }
    if (nSwingMissed && ped->IsPlayer()) {
        CVector zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        CEventSoundQuiet ev(ped, 40.0f, -1, &zero);
        GetEventGlobalGroup()->Add(&ev, 0);
    }
    if (m_nComboSet == 7 && combo_move == 1 && attack_anim && (!pConnectWithPed ||
        !GetAssociation(pConnectWithPed->m_rwObject, 0xdc))) {
        attack_anim->blendDelta = -4.0f;
        attack_anim->flags &= 0xfffe;
        attack_anim->flags |= 4;
    }
    ped->m_lastMeleeStrikePos = *pos;
    return false;
}

static inline float WrapAngle(float a) {
    if (a > PI)
        a = (a - TWO_PI);
    else if (a < -PI)
        a = (a + TWO_PI);
    return a;
}

// 0x644930
short CTaskSimpleFight::GetNextComboMove(CPed* ped) {
    short res = -1;
    short most = 0;
    bool noTarget = true;
    if (m_pTargetEntity)
        noTarget = false;
    if (!(field_26 >= 11 && field_26 <= 14 && m_nComboSet >= 4))
        res = 1;
    unsigned char fl = (unsigned char)gMeleeCombos[m_nComboSet - 4].flags;
    if (m_nComboSet > 4 && m_nComboSet <= 7)
        fl &= (unsigned char)ped->m_nAllowedAttackMoves;
    if (res < 0) {
        if (attack_anim && combo_move != 3 && combo_move != 4) {
            ped->SetMoveState(1);
            if (fl & 2)
                most = 2;
            else if (fl & 1)
                most = 1;
            if (FindTargetOnGround(ped)) {
                res = -1;
            } else if (field_26 != m_nLastCommand && field_15 <= gChainCountLimit) {
                field_15++;
                int v = field_26 - m_nLastCommand + combo_move;
                if (v & 1)
                    res = 0;
                else
                    if (v & 2) res = 1; else res = 2;
                if (res > most)
                    res = 0;
            } else {
                res = (short)(combo_move + 1);
                if (res > most)
                    res = -1;
            }
        } else if (ped->m_nMoveState > 4) {
            if (!(fl & 8))
                m_nComboSet = 4;
            res = 4;
        } else if (FindTargetOnGround(ped)) {
            if (attack_anim && field_26 != m_nLastCommand)
                return -1;
            if (!(fl & 4))
                m_nComboSet = 4;
            else if (m_pTargetEntity && m_pTargetEntity->m_type == 3 && (((CPed*)m_pTargetEntity)->m_nPedFlags & 0x4000000))
                m_nComboSet = 4;
            return 3;
        } else {
            field_15 = 0;
            res = 0;
        }
    }
    if (noTarget) {
        float bestAngle = -1000.0f;
        float angle;
        float best = 1000.0f;
        float diff;
        CEntity** peds = ped->m_intelligence->m_pedScanner.m_apEntities;
        for (int i = 0; i < 0x10; i++) {
            if (!peds[i] || !((CPed*)peds[i])->IsAlive())
                continue;
            CPed* p = (CPed*)peds[i];
            CVector* pp = EntityPos(p);
            CVector* mine = ped->GetPosition();
            CVector d;
            d.x = pp->x - mine->x;
            d.y = pp->y - mine->y;
            d.z = pp->z - mine->z;
            float distSq = d.x * d.x + d.y * d.y + d.z * d.z;
            if (!(distSq < gFightTurnToRange * gFightTurnToRange))
                continue;
            double y = EntityPos(p)->y;
            float ry = (float)(y - ped->GetPosition()->y);
            CVector* ppos = EntityPos(p);
            CVector* pedpos = ped->GetPosition();
            float rx = ppos->x - pedpos->x;
            angle = atan2(-rx, ry);
            diff = angle - ped->m_fCurrentRotation;
            if (diff > PI)
                diff -= TWO_PI;
            else if (diff < -PI)
                diff += TWO_PI;
            if (fabsf(diff) < best) {
                best = fabsf(diff);
                bestAngle = angle;
            }
        }
        if (bestAngle > -10.0f)
            ped->m_fAimingRotation = bestAngle;
    }
    return res;
}

// 0x644cb0
int CTaskSimpleFight::PickRandomAttack(CPed* ped) {
    unsigned char fl = *(unsigned char*)&((int(*)[0x22])&gMeleeCombos)[m_nComboSet - 4][0x21];
    if (m_nComboSet > 4 && m_nComboSet <= 7)
        fl &= ped->m_nAllowedAttackMoves;
    float r = (float)(rand() / 32767.0);
    float min = 0.0f;
    float max = 1.0f;
    r = (max - min) * r + min;
    if (r > 0.800000011920929 && (fl & 2)) {
        if (!(fl & 0x40))
            return 2;
        CPed* t = (CPed*)m_pTargetEntity;
        if (!t || t->m_type != 3 || !t->m_playerData || t->GetWantedLevel() <= 0 || !(t->m_fHealth > 20.0f))
            return 2;
    } else if (FindTargetOnGround(ped) && (fl & 4)) {
        return 3;
    }
    if (r > 0.5f && (fl & 1))
        return 1;
    return 0;
}

// 0x644e20
int CTaskSimpleFightingControl::CalcMoveCommand(CPed* ped) {
    if (!m_target)
        return -1;
    CVector vecDiff = *EntityPos(m_target) - *EntityPos(ped);
    float fRangeDiff = vecDiff.Magnitude();
    float fAngleDiff = atan2f(-vecDiff.x, vecDiff.y) - ped->m_fCurrentRotation;
    if (fAngleDiff > PI)
        fAngleDiff -= TWO_PI;
    else if (fAngleDiff < -PI)
        fAngleDiff += TWO_PI;
    float fHeadingDiff = fabsf(fAngleDiff);
    if (fHeadingDiff > gFightFacingTolerance) {
#ifdef GTA_PORT
        // Port: the frame's ms truncated from gTimeStep (docs/fps T20): above 30 fps the gTimeMs delta.
        field_1c += PortK() == 1.0f ? (unsigned int)(gTimeStep / 50.0 * 1000.0) : gTimeMs - gPrevTimeInMs;
#else
        field_1c += (unsigned int)(gTimeStep / 50.0 * 1000.0);
#endif
        return 0;
    } else if ((m_target->m_type & 7) == 3) {
#ifdef GTA_PORT
        // Port: the step in/out and sidestep chances were rolled every frame (docs/fps T4). They roll on the
        // frames of a 30 fps game only (every frame at 30 fps); no rand() call on the other frames.
        bool tick30 = Port30Tick();
        bool bNecessaryMoveFwd = tick30 && (rand() & 15) == 0;
#else
        bool bNecessaryMoveFwd = (rand() & 15) == 0;
#endif
        if (fRangeDiff - m_maxAttackRange > 0.1f) {
            return 3;
        } else if (fRangeDiff - m_maxAttackRange > -0.1f) {
            if (bNecessaryMoveFwd)
                return 7;
        } else if (fRangeDiff < 0.8f) {
            if (bNecessaryMoveFwd)
                return 9;
#ifdef GTA_PORT
        } else if (tick30 && (rand() & 63) == 0) {
            return 8;
        } else if (tick30 && (rand() & 63) == 0) {
            return 10;
        }
#else
        } else if ((rand() & 63) == 0) {
            return 8;
        } else if ((rand() & 63) == 0) {
            return 10;
        }
#endif
    } else if ((m_target->m_type & 7) == 2) {
        CVector normals[4];
        float dists[4];
        ComputeEntityBoundingBoxPlanes(EntityPos(m_target)->z, m_target, normals, dists);
        int iSide = FindObjectOutlineSide(EntityPos(ped), m_target);
        CVector* ppos = EntityPos(ped);
        CVector* n = &normals[iSide];
        float fDist = DotProduct(*n, *ppos) + dists[iSide];
        if (fDist > 0.7f)
            return 3;
    } else {
        if (fRangeDiff - m_maxAttackRange > 0.3f)
            return 3;
    }
    return -1;
}

// 0x645130
void CTaskSimpleUseGun::Reset(CPed* ped, CEntity* target, CVector v, int unused, short b) {
    field_20 = v;
    field_34 = b;
    field_36 = 0;
    field_c = 0;
    field_38 = -1;
    AbortIK(ped);
    field_39 = 0;
    field_3a = 0;
    if (target != field_1c) {
        if (field_1c)
            field_1c->CleanUpOldReference(&field_1c);
        field_1c = target;
        if (target)
            target->RegisterReference(&field_1c);
    }
}

// 0x6451a0
bool CTaskSimpleUseGun::MakeAbortable(CPed* p, int prio, CEvent* e) {
    CPed* ped = p;
    if (prio != 1 && prio != 2) {
        field_f = 6;
        return false;
    }
    RemoveStanceAnims(ped, -4.0f);
    if (prio == 2)
        CAnimManager::BlendAnimation(ped->m_rwObject, ped->m_animGroup, 3, 1000.0f);
    if (field_2c) {
        if (prio == 2)
            field_2c->blendDelta = -1000.0f;
        field_2c->SetDeleteCallback(DefaultAnimCB, 0);
        field_2c = 0;
    }
    m_IsFinished = 1;
    AbortIK(ped);
    if (ped->m_playerData)
        ped->m_playerData->m_fAttackButtonCounter = 0.0f;
    return true;
}

// 0x645250
bool CTaskSimpleUseGun::SetPedPosition(void* p) {
    CPed* ped = (CPed*)p;
    int type = ped->m_weapons[ped->m_currentWeaponSlot].type;
    if (weapon_info == GetWeaponInfo(type, ped->GetCurrentWeaponSkill())) {
        if (field_d & 1)
            FireGun(ped, 0);
        if (field_d & 2)
            FireGun(ped, 1);
        field_d = 0;
    }
    return false;
}

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x646340 target: ??_GCTaskComplexReactToAttack@@UAEPAXI@Z

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x646690 target: ??_GCTaskComplexKillPedOnFoot@@UAEPAXI@Z

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x6474f0 target: ??_GCTaskComplexKillPedOnFootMelee@@UAEPAXI@Z

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x647a70 target: ??_GCTaskComplexKillPedOnFootArmed@@UAEPAXI@Z

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x647480 target: ??_GCTaskComplexKillPedOnFootStealth@@UAEPAXI@Z

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x6462b0 target: ??_GCTaskSimpleBeHit@@UAEPAXI@Z

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x6481a0 target: ??_GCTaskSimpleGangDriveBy@@UAEPAXI@Z
