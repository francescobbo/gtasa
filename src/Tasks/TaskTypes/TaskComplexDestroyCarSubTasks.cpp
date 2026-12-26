// Boundary: unproven: objmap low confidence; sub-task creators of the destroy-car, road-rage and seek-cover tasks, kept whole with its neighbours' helpers (CTaskTimerData::GetTimeLeft, CTaskSimpleIKChain).
// 0x64d340-0x650e50: trivial virtual overrides
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Task.h"
#include <new>
#include <stdlib.h>
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskComplexSeekEntity.h"
#include "events/EventClasses.h"
#include "Ped.h"
#include "CoverPoint.h"
#include "PedIntelligence.h"
#include "World.h"
#include "PlayerPed.h"
#include "PlayerInfo.h"
#include "InterestingEvents.h"
#include "Weapon.h"
#include "Timer.h"
#include "tasks/TaskTimer.h"
#include "IkMgr.h"
#include "Entity.h"
#include "Vector2D.h"
#include <math.h>
#include "Cover.h"
#include "Maths.h"
#include "Streaming.h"

// Drafts for the Melee/Armed KillPedOnFoot virtuals (Ghidra-based, not matched yet).
// Callees: prototypes guessed from the call sites; placeholders where the asm builds objects.

class CPedGroup;
// Draft helpers for the RoadRage and DestroyCarArmed virtuals below (placeholder signatures).

static inline CWeapon* CurWeapon_64d340(CPed* ped) { return &ped->m_weapons[ped->m_currentWeaponSlot]; }

// This unit inlines the ctor and dtor below (0x63d6f0 and 0x655ec0 are their out-of-line copies, in other units): it saw inline definitions.
inline CTaskSimpleFightingControl::CTaskSimpleFightingControl(CEntity* target, float a, float b) {
    field_a = 0;
    field_8 = 0;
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

inline CTaskSimpleIKChain::~CTaskSimpleIKChain() {
    if (m_IKChain) {
        gIkMgr.RemoveIKChain(m_IKChain);
    }
    if (m_TargetEntity) {
        m_TargetEntity->CleanUpOldReference(&m_TargetEntity);
        return;
    }
}

// 0x64d340
CTask* CTaskComplexKillPedOnFootMelee::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    if (m_target == 0) {
        return 0;
    }
    int r = this->m_pSubTask->GetTaskType();
    if (r > 0x38b) {
        if (r != 0x3fb) {
            return 0; // 0x516 and others
        }
        if (ped->m_nPedFlags & 0x200000) {
            return CreateSubTask(0xca, ped);
        }
        CalculateSearchPositionAndRanges(ped);
        float* pf = (ped->m_matrix == 0) ? &ped->m_placement.x
                                                   : &ped->m_matrix->pos.x;
        float dx = m_targetPos.x - pf[0], dy = m_targetPos.y - pf[1], dz = m_targetPos.z - pf[2];
        if (dx * dx + dy * dy + dz * dz <= m_arriveRange * m_arriveRange) {
            return CreateSubTask(0xca, ped);
        }
        return CreateSubTask(0x38b, ped);
    }
    if (r == 0x38b) {
        return CreateSubTask(0x3fb, ped);
    }
    if (r != 0xca) {
        if (r != 0xcb && r != 0xf4) {
            return 0;
        }
        if ((m_target->m_physicalFlags & 0x100) == 0) { // the target is a ped
            return CreateFirstSubTask(p);
        }
        m_pauseTimer = -1;
        return new CTaskSimpleStandStill(2000, false, false, 8.0f);
    }
    // r == 0xca: ped distance check
    CalculateSearchPositionAndRanges(ped);
    float* pf = (ped->m_matrix == 0) ? &ped->m_placement.x
                                               : &ped->m_matrix->pos.x;
    float dx = m_targetPos.x - pf[0], dy = m_targetPos.y - pf[1], dz = m_targetPos.z - pf[2];
    if (dx * dx + dy * dy + dz * dz <= m_arriveRange * m_arriveRange) {
        return CreateSubTask(0x3fb, ped);
    }
    if ((ped->m_nPedFlags & 0x200000) == 0) {
        return CreateSubTask(0x38b, ped);
    }
    if (m_pauseTimer != -1 && (gTimeMs - m_pauseTimer) > 3000) {
        m_pauseTimer = -1;
        return 0;
    }
    return CreateSubTask(0xca, ped);
}

// 0x64d5b0
CTask* CTaskComplexKillPedOnFootMelee::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    gInterestingEvents.Add(0x13, ped);
    m_bNewTarget = 0;
    GetWeaponInfo(ped->m_weapons[ped->m_currentWeaponSlot].type, 1);
    if (m_target != 0) {
        CalculateSearchPositionAndRanges(ped);
        float* pf = (ped->m_matrix == 0) ? &ped->m_placement.x
                                                   : &ped->m_matrix->pos.x;
        float dx = m_targetPos.x - pf[0], dy = m_targetPos.y - pf[1], dz = m_targetPos.z - pf[2];
        if (dx * dx + dy * dy + dz * dz <= m_arriveRange * m_arriveRange) {
            return CreateSubTask(0x3fb, ped);
        }
        if ((ped->m_nPedFlags & 0x200000) == 0) {
            m_pauseTimer = -1;
            return new CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>(m_target, 50000, 1000, 1.0f, 2.0f, 2.0f, true, true);
        }
        CTaskSimpleStandStill st(0, false, false, 8.0f);
        st.ProcessPed(ped);
        if (m_pauseTimer == -1) {
            m_pauseTimer = gTimeMs;
        }
        return new CTaskSimplePause(100);
    }
    return 0;
}


// 0x64d790
CTask* CTaskComplexKillPedOnFootArmed::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    field_34 = 0; // sic: the original clears +0x34 here (the draft cleared m_competence at +0x30)
    unsigned char skill = ped->GetCurrentWeaponSkill();
    CWeaponInfo* info = GetWeaponInfo(ped->m_weapons[ped->m_currentWeaponSlot].type, skill);
    if (m_target == 0) {
        return 0;
    }
    CPed* target = m_target;
    float* pf = (ped->m_matrix == 0) ? &ped->m_placement.x
                                               : &ped->m_matrix->pos.x;
    float* tf = (target->m_matrix == 0) ? &target->m_placement.x
                                                         : &target->m_matrix->pos.x;
    float dx = tf[0] - pf[0];
    float dy = tf[1] - pf[1];
    float dz = tf[2] - pf[2];
    float dist2 = dx * dx + dy * dy + dz * dz; // stored as a float at [ebp-0x10] (0x64d851)
    float dist = sqrtf(dist2);
    // sic: the original stores the target's weapon test as a byte ([ebp+0xb]); its weapon has no fire type 0
    bool tNoFire = !target->m_weapons[target->m_currentWeaponSlot].IsTypeMelee();
    if (!(ped->m_nPedFlags & 0x200000) && (rand() & 1) && m_competence > 0) {
        bool inRange = (dist > 30.0 /* 0x8a1d48 */) || (dist > 6.0f /* 0x8a2460 */ && tNoFire);
        if (inRange) {
            ped->ReleaseCoverPoint();
            CCoverPoint* cover = CCover::FindAndReserveCoverPoint(ped, tf, 0);
            ped->m_pCoverPoint = cover;
            if (cover != 0) {
                CVector out;
                if (CCover::FindCoordinatesCoverPoint(cover, ped, tf, &out.x)) {
                    out.z = (float)(out.z + 1.0 /* 0x8a1dc0 */);
                    float* pp = (ped->m_matrix == 0) ? &ped->m_placement.x : &ped->m_matrix->pos.x;
                    if (IsLineOfSightClear(&out, (CVector*)pp, true, true, false, false, false, false, false)) {
                        ped->m_intelligence->SetTaskDuckSecondary(0x1770);
                        CTask* goTo = new CTaskSimpleGoToPoint(6, &out, 0.5f /* 0x8a1e20 */, true, false);
                        if (goTo != 0) {
                            return goTo;
                        }
                    } else {
                        ped->ReleaseCoverPoint();
                    }
                } else {
                    ped->ReleaseCoverPoint();
                }
            }
        }
    }
    // 0x64d9d1: common tail, reached from every failed branch above. Skips the line-of-sight test
    // when 0.25 * range * range < dist2 (0x8a23f8 = 0.25; fcompp + jnp, unordered counts as "call").
    float rng = info->m_fTargetRange;
    if (!(0.25 /* 0x8a23f8 */ * rng * rng < dist2)) {
        if (LineOfSightClearForAttack(ped)) { // 0x64d9ef
            return CreateSubTask(0x3fc, ped);
        }
    }
    int type = 0x38b;
    if (ped->m_nPedFlags & 0x600000) {
        if (LineOfSightClearForAttack(ped)) {
            type = 0xca;
        } else {
            type = ((info->flags >> 8) & 1) ? 0xca : 0x3fc;
        }
    }
    return CreateSubTask(type, ped);
}

// 0x64da60
// Written in asm order; comments carry the original addresses.
CTask* CTaskComplexKillPedOnFootArmed::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    if (m_target == 0) {
        return 0;
    }
    CTask* result = 0; // [ebp-0x14]
    int subType = 0;
    bool tNoFire = !m_target->m_weapons[m_target->m_currentWeaponSlot].IsTypeMelee(); // [ebp-0xd]
    unsigned char skill = ped->GetCurrentWeaponSkill();
    CWeaponInfo* info = GetWeaponInfo(ped->m_weapons[ped->m_currentWeaponSlot].type, skill);
    float range = info->m_fTargetRange; // [ebp-0x18]
    float* pf = (ped->m_matrix == 0) ? &ped->m_placement.x : &ped->m_matrix->pos.x;
    float* tf = (m_target->m_matrix == 0) ? &m_target->m_placement.x : &m_target->m_matrix->pos.x;
    float dx = tf[0] - pf[0];
    float dy = tf[1] - pf[1];
    float dz = tf[2] - pf[2];
    float dist = sqrtf(dx * dx + dy * dy + dz * dz);
    int r = m_pSubTask->GetTaskType();
    if (r > 0x387) {
        if (r > 0x3fd) {
            if (r == 0x516) {
                result = 0;
            }
            goto default_e5f1;
        }
        if (r >= 0x3fc) {
            goto case_dd51;
        }
        if (r != 0x38b) {
            goto default_e5f1;
        }
        goto case_ddad;
    }
    if (r == 0x387) {
        goto case_ddad;
    }
    if (r > 0x384) {
        if (r != 0x385) {
            goto default_e5f1;
        }
        goto case_dd51;
    }
    if (r == 0x384) {
        // Original block at 0x64dd05 (not a function entry).
        if (LineOfSightClearForAttack(ped)) {
            goto los_dd14;
        }
        result = CreateSubTask(0xca, ped);
        field_58 = 0;
        return result;
    }
    if (r < 0xca) {
        goto default_e5f1;
    }
    if (r <= 0xcb) {
        if ((ped->m_nPedFlags & 0x600000) == 0) {
            ped->Say(0x90, 0, 1.0f, 0, 0, 0); // 0x60bd00
            subType = 0x38b;
            goto make_dc15;
        }
        // Original block at 0x64dc42 (not a function entry).
        skill = ped->GetCurrentWeaponSkill();
        info = GetWeaponInfo(ped->m_weapons[ped->m_currentWeaponSlot].type, skill);
        float* pf2 = (ped->m_matrix == 0) ? &ped->m_placement.x : &ped->m_matrix->pos.x;
        float* tf2 = (m_target->m_matrix == 0) ? &m_target->m_placement.x : &m_target->m_matrix->pos.x;
        CVector d;
        d.x = tf2[0] - pf2[0];
        d.y = tf2[1] - pf2[1];
        d.z = tf2[2] - pf2[2];
        double rng = info->m_fTargetRange;
        if (d.MagnitudeSqr() < rng * rng && LineOfSightClearForAttack(ped)) { // 0x64dcc4
            result = CreateSubTask(0x3fc, ped);
            field_58 = 0;
            return result;
        }
        result = CreateSubTask(0xca, ped); // 0x64dce9
        field_58 = 0;
        return result;
    }
    if (r != 0x19f) {
        goto default_e5f1;
    }
    result = CreateSubTask(LineOfSightClearForAttack(ped) ? 0x3fc : 0xca, ped);
    ped->m_nPedFlags &= 0xfbffffff;
    field_58 = 0;
    return result;

case_ddad: // 0x387 and 0x38b
    if (LineOfSightClearForAttack(ped)) {
        goto los_dd14;
    }
    subType = 0xca;
make_dc15:
    result = CreateSubTask(subType, ped);
    if (field_58 == 0) {
        field_58 = gTimeMs;
    }
    return result;

los_dd14:
    result = CreateSubTask(0x3fc, ped);
    field_58 = 0;
    return result;

case_dd51: // 0x385, 0x3fc, 0x3fd
    if (ped->m_nPedFlags & 0x200000) {
        goto set_e583;
    }
    if (dist < 3.0f /* 0x8a1d44 */) {
        result = CreateSubTask(0x3fc, ped);
        goto after_de74;
    }
    {
        double a = (double)range * 0.800000011920929 /* 0x8a1f60 */;
        double m = (a >= 23.0 /* 0x8a2350 */) ? 23.0 : a;
        if (!(m < dist)) {
            goto near_de84;
        }
        if (ped->m_nPedFlags & 0x400000) {
            goto set_e583;
        }
        double b = (double)range * 0.6000000238418579 /* 0x8a23c8 */;
        float v = (float)((b >= 20.0 /* 0x8a1d50 */) ? 20.0 : b);
        result = new CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>(m_target, 50000, 1000, v, 2.0f, 2.0f, true, true);
    }
after_de74:
    if (result != 0) {
        goto roll_e59b;
    }
set_e583:
    result = CreateSubTask(0xca, ped); // 0x64e583
    field_14 = gTimeMs;
roll_e59b:
    if ((rand() & 1) && m_competence > 0 && !(ped->m_nPedFlags & 0x1000000)) {
        CCoverPoint* cp = ped->m_pCoverPoint;
        if (cp == 0 || (cp->field_1 != 1 && cp->field_1 != 2)) {
            ped->m_intelligence->SetTaskDuckSecondary(0x1770);
            field_58 = 0;
            return result;
        }
    }
default_e5f1:
    field_58 = 0;
    return result;

near_de84:
    {
        CTaskSimpleGunControl* gc = (CTaskSimpleGunControl*)m_pSubTask; // type 0x3fc: the gun control task (+0x39 = field_39)
        if (m_pSubTask->GetTaskType() == 0x3fc && gc->field_39 != 0 && !(ped->m_nPedFlags & 0x600000)) {
            ped->Say(0x90, 0, 1.0f, 0, 0, 0); // 0x60bd00
            result = new CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>(m_target, 50000, 1000, 2.0f, 2.0f, 2.0f, true, true);
            if (result != 0) {
                goto roll_e59b;
            }
            goto tail_e187;
        }
        if (tNoFire && ped->m_pCoverPoint != 0) {
            CCoverPoint* cp = ped->m_pCoverPoint;
            float* t = (m_target->m_matrix == 0) ? &m_target->m_placement.x : &m_target->m_matrix->pos.x;
            if (!CCover::DoesCoverPointStillProvideCover(cp, t[0], t[1], t[2])) {
                goto tail_e187;
            }
            CVector out;
            t = (m_target->m_matrix == 0) ? &m_target->m_placement.x : &m_target->m_matrix->pos.x;
            if (!CCover::FindCoordinatesCoverPoint(ped->m_pCoverPoint, ped, t, &out.x)) {
                goto tail_e187;
            }
            float* pp = (ped->m_matrix == 0) ? &ped->m_placement.x : &ped->m_matrix->pos.x;
            CVector dlt;
            dlt.x = pp[0] - out.x;
            dlt.y = pp[1] - out.y;
            dlt.z = pp[2] - out.z;
            if (!(dlt.Magnitude2D() < 0.75f /* 0x8a22e0 */)) {
                goto drop_e179;
            }
            cp = ped->m_pCoverPoint;
            if (cp->field_1 == 0) {
                if (!(12.0f /* 0x8a1f58 */ > dist)) {
                    goto drop_e179;
                }
                if (ped->m_nPedFlags & 0x1000000) {
                    goto drop_e179;
                }
                if (rand() & 3) {
                    goto drop_e179;
                }
                if (ped->m_intelligence->m_TaskMgr.GetTaskSecondary(1) != 0) { // 0x6ad9d0
                    goto drop_e179;
                }
                ped->Say(0x55, 0, 1.0f, 0, 0, 0);
                result = new CTaskSimpleDuck(0, 0x9c4, -1); // 0x6c0290
            } else {
                if (rand() & 1) {
                    goto drop_e179;
                }
                if ((info->flags >> 8) & 1) {
                    goto drop_e179;
                }
                CTaskSimpleGunControl* g = new CTaskSimpleGunControl(m_target, (CVector*)0, (CVector*)0, (unsigned char)3, (short)5, -1); // 0x63eff0
                result = g;
                g->field_3a = (m_aimImmediate != 0);
                m_aimImmediate = 0;
                field_10 = gTimeMs + 5000;
                field_14 = gTimeMs;
                field_2c = gTimeMs + 2500;
                m_strafeSide = 1;
                field_32 = 1;
                if (ped->m_pCoverPoint->field_1 == 1) {
                    m_strafeSide = 0;
                }
                ped->m_intelligence->ClearTaskDuckSecondary(); // 0x61d740
            }
            if (result != 0) {
                goto roll_e59b;
            }
            ped->ReleaseCoverPoint(); // 0x64e16b
            goto tail_e187;
        }
    }
    goto tail_e187;
drop_e179:
    ped->ReleaseCoverPoint(); // 0x64e17b
tail_e187:
    if (m_competence > 0 && 6.0f /* 0x8a2460 */ < dist && tNoFire && (rand() & 1)) {
        ped->ReleaseCoverPoint();
        float* t = (m_target->m_matrix == 0) ? &m_target->m_placement.x : &m_target->m_matrix->pos.x;
        CCoverPoint* cp = CCover::FindAndReserveCoverPoint(ped, t, m_competence == 2);
        ped->m_pCoverPoint = cp;
        if (cp != 0) {
            CVector out;
            t = (m_target->m_matrix == 0) ? &m_target->m_placement.x : &m_target->m_matrix->pos.x;
            if (CCover::FindCoordinatesCoverPoint(cp, ped, t, &out.x)) {
                out.z = (float)(out.z + 1.0 /* 0x8a1dc0 */);
                t = (m_target->m_matrix == 0) ? &m_target->m_placement.x : &m_target->m_matrix->pos.x;
                CVector d;
                d.x = out.x - t[0];
                d.y = out.y - t[1];
                d.z = out.z - t[2];
                if (d.Magnitude2D() < (double)range * 0.75 /* 0x8a30c0 */) {
                    float* pp = (ped->m_matrix == 0) ? &ped->m_placement.x : &ped->m_matrix->pos.x;
                    if (IsLineOfSightClear(&out, (CVector*)pp, true, true, false, false, false, false, false)) {
                        if (FindPedGroupOf(ped) != 0) {
                            ped->Say(0x41, 0, 1.0f, 0, 0, 0);
                        }
                        ped->m_intelligence->SetTaskDuckSecondary(0x1770);
                        result = new CTaskSimpleGoToPoint(6, &out, 0.5f /* 0x8a1e20 */, true, false);
                        if (result != 0) {
                            goto roll_e59b;
                        }
                        goto after_e335;
                    }
                }
            }
            ped->ReleaseCoverPoint(); // 0x64e389
        }
    }
after_e335:
    if (10.0f /* 0x8a1f80 */ < dist) {
        int roll = rand() & 3;
        if (roll == 0) {
            if (!(ped->m_nPedFlags & 0x400000)) {
                float f = (float)(dist - 4.0 /* 0x8a1de8 */);
                ped->Say(0x90, 0, 1.0f, 0, 0, 0);
                result = new CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>(m_target, 50000, 1000, f, 2.0f, 2.0f, true, true);
            }
        } else if (roll == 1) {
            if (!(ped->m_nPedFlags & 0x400000)) {
                m_strafeSide = 2;
                field_2c = gTimeMs + 2000;
                field_32 = 0;
            }
        }
    }
    if (5.0f /* 0x8a2240 */ < dist) { // 0x64e418
        if ((rand() & 3) == 0) {
            m_strafeSide = 0;
            if (rand() & 1) {
                m_strafeSide = 1;
            }
            CMatrix* m = ped->m_matrix; // sic: read without the null test the position above has
            float* pp = (m == 0) ? &ped->m_placement.x : &m->pos.x;
            CVector pos;
            pos.x = pp[0];
            pos.y = pp[1];
            pos.z = pp[2];
            CVector off;
            off.y = (float)(m->right.y * 2.5 /* 0x8a2378 */);
            off.z = (float)(m->right.z * 2.5);
            off.x = (float)(m->right.x * 2.5);
            CVector p1;
            if (m_strafeSide == 1) {
                p1.x = off.x + pos.x;
                p1.y = pos.y + off.y;
                p1.z = pos.z + off.z;
                if (!IsLineOfSightClear(&pos, &p1, true, true, false, true, false, false, false)) {
                    m_strafeSide = 0;
                }
            } else {
                p1.x = pos.x - off.x;
                p1.y = pos.y - off.y;
                p1.z = pos.z - off.z;
                if (!IsLineOfSightClear(&pos, &p1, true, true, false, true, false, false, false)) {
                    m_strafeSide = 1;
                }
            }
            field_2c = gTimeMs + 2000;
            field_32 = 0;
        }
    }
    if (result != 0) { // 0x64e52f
        goto roll_e59b;
    }
    if (LineOfSightClearForAttack(ped)) {
        result = CreateSubTask(0x3fc, ped);
        goto after_de74;
    }
    if ((rand() & 3) == 0) {
        m_strafeSide = rand() < 0x3fff;
        field_2c = gTimeMs + 2000;
        field_32 = 0;
    }
    goto set_e583;
}

// 0x64e600
CTask* CTaskComplexKillPedOnFootArmed::ControlSubTask(CPed* pPed) {
    CTask* pNewSubtask = m_pSubTask;
    CWeaponInfo* pWeaponInfo = GetWeaponInfo(pPed->GetActiveWeapon().GetWeaponType(), pPed->GetCurrentWeaponSkill());
    if (field_34)
        return CreateFirstSubTask(pPed);
    if (m_target == 0 || m_target->m_fHealth <= 0.0f)
        pNewSubtask = 0;
    else {
        if ((m_duckingConditions & 4) && gTimeMs > (unsigned)field_28 + m_lengthOfDuck + 2000 &&
            !(pPed->m_nPedFlags & 0x4000000)) {
            if ((*PLACEABLE_POS(m_target) - *PLACEABLE_POS(pPed)).MagnitudeSqr() < 400.0f &&
                (unsigned)RandomRange(0, 100) < (unsigned)m_duckChancePerc)
                pPed->GetIntelligence()->SetTaskDuckSecondary((unsigned short)m_lengthOfDuck);
            field_28 = gTimeMs;
        } else if ((m_duckingConditions & 1) && m_bShotFiredByPlayer) {
            if ((unsigned)RandomRange(0, 100) < (unsigned)m_duckChancePerc) {
                if (pPed->GetIntelligence()->GetTaskDuck(true))
                    ((CTaskSimpleDuck*)pPed->GetIntelligence()->GetTaskDuck(true))->RestartTimer(m_lengthOfDuck);
                else
                    pPed->GetIntelligence()->SetTaskDuckSecondary((unsigned short)m_lengthOfDuck);
            }
        }
        CTaskSimpleDuck* pDuckTask = (CTaskSimpleDuck*)pPed->GetIntelligence()->GetTaskDuck(true);
        if (pDuckTask)
            pDuckTask->m_duckFlags[3] = 1;
        if (pNewSubtask == m_pSubTask) {
            switch (m_pSubTask->GetTaskType()) {
                case 0x38b: {
                    bool bStopAndAttack = false;

                    if (!pPed->bStayInSamePlace && (*PLACEABLE_POS(m_target) - *PLACEABLE_POS(pPed)).Magnitude() <
                                                       pWeaponInfo->m_fTargetRange * 0.5f) {
                        if (DotProduct(m_target->m_vecMoveSpeed, pPed->m_matrix->up) < 0.0f)
                            bStopAndAttack = true;
                        else if (gTimeMs - (unsigned)field_14 > 2000)
                            bStopAndAttack = true;
                    }
                    if (IsPedInLeaderFiringLine(pPed))
                        pNewSubtask = CreateSubTask(0x3fc, pPed);
                    else if ((bStopAndAttack || pPed->bStayInSamePlace) && LineOfSightClearForAttack(pPed))
                        pNewSubtask = CreateSubTask(0x3fc, pPed);
                    else if (m_target->bIsInWater && LineOfSightClearForAttack(pPed))
                        pNewSubtask = CreateSubTask(0x3fc, pPed);
                    else if (FindPedGroupOf(pPed))
                        pPed->Say(0x41, 0, 1.0f, false, false, false);
                    break;
                }
                case 0x3fc: {
                    float fRange2Target = (*PLACEABLE_POS(m_target) - *PLACEABLE_POS(pPed)).Magnitude();
                    if (fRange2Target > pWeaponInfo->m_fTargetRange ||
                        (fRange2Target > pWeaponInfo->m_fTargetRange * 0.5f && !pPed->bStayInSamePlace &&
                         gTimeMs > (unsigned)field_14 + 2500) ||
                        (fRange2Target > 4.0f && !pPed->bStayInSamePlace && gTimeMs > (unsigned)field_10)) {
                        CTaskSimpleGunControl* task = (CTaskSimpleGunControl*)m_pSubTask;
                        if (task->m_firingTask != 6) {
                            task->m_firingTask = 6;
                            task->m_nextAtkTimeMs = 0;
                        }
                    } else if (!LineOfSightClearForAttack(pPed)) {
                        CTaskSimpleGunControl* task = (CTaskSimpleGunControl*)m_pSubTask;
                        if (task->m_firingTask != 6) {
                            task->m_firingTask = 6;
                            task->m_nextAtkTimeMs = 0;
                        }
                    }
                    CTaskSimpleUseGun* pGunTask = (CTaskSimpleUseGun*)pPed->GetIntelligence()->GetTaskUseGun();
                    if (pGunTask) {
                        if (FindPedGroupOf(pPed))
                            pPed->Say(0xcf, 0, 1.0f, false, false, false);
                        CVector2D MoveDir(0.0f, 0.0f);
                        if (m_target->bIsInWater) {
                            MoveDir.x = 0.0f;
                            MoveDir.y = 0.0f;
                        } else {
                            if (gTimeMs < (unsigned)field_2c && !pPed->bStayInSamePlace) {
                                switch ((unsigned char)m_strafeSide) {
                                    case 0:
                                        MoveDir.x = -1.0f;
                                        MoveDir.y = 0.0f;
                                        break;
                                    case 1:
                                        MoveDir.x = 1.0f;
                                        MoveDir.y = 0.0f;
                                        break;
                                    case 2:
                                        MoveDir.x = 0.0f;
                                        MoveDir.y = -1.0f;
                                        break;
                                    case 3:
                                        MoveDir.x = 0.0f;
                                        MoveDir.y = 1.0f;
                                        break;
                                }
                            } else if (fRange2Target < 4.0f && !pPed->bStayInSamePlace) {
                                MoveDir.x = 0.0f;
                                MoveDir.y = 1.0f;
                            } else if (field_32) {
                                switch ((unsigned char)m_strafeSide) {
                                    case 0:
                                        m_strafeSide = 1;
                                        break;
                                    case 1:
                                        m_strafeSide = 0;
                                        break;
                                    case 2:
                                        m_strafeSide = 3;
                                        break;
                                    case 3:
                                        m_strafeSide = 2;
                                        break;
                                }
                                field_32 = false;
                                field_2c = gTimeMs + 2500;
                            }
                        }
                        if (pDuckTask) {
                            if (m_strafeSide == 0 || m_strafeSide == 1) {
                                if (gTimeMs > (unsigned)field_18 + 3000) {
                                    pDuckTask->ControlDuckMove(MoveDir);
                                    field_18 = gTimeMs;
                                } else {
                                    MoveDir.x = 0.0f;
                                    MoveDir.y = 0.0f;
                                    pDuckTask->ControlDuckMove(MoveDir);
                                }
                            } else
                                pDuckTask->ControlDuckMove(MoveDir);
                        } else {
                            // Only this call takes the local's address. Keep the water test
                            // ahead of both initial stores as in Steam (0x64e8b5).
                            CVector2D* __restrict move = &MoveDir;
                            pGunTask->ControlGunMove(move);
                        }
                    }
                    break;
                }
            }
        }
    }
    return pNewSubtask;
}

// 0x64eb80
bool CTaskSimpleGangDriveBy::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (b != 1 && b != 2) {
        m_nNextCommand = 6;
        return false;
    }
    if (c != 0) {
        // GetEventType (CEvent slot 1)
        if (c->GetEventType() == 9) {
            CEventDamage* dmg = (CEventDamage*)c; // type 9 is CEventDamage (GetEventType)
            if (dmg->response.field_8 == 0 || dmg->m_bAddToEventGroup == 0) {
                return false;
            }
        }
    }
    m_nNextCommand = 7;
    if (ManageAnim(a)) {
        m_nLastCommand = m_nNextCommand;
        if (b == 2) {
            m_pAnimAssoc->blendDelta = -1000.0f;
        } else if (!(m_pAnimAssoc->flags & 1)) {
            m_pAnimAssoc->flags |= 1;
        }
    }
    CPlayerPedData* playerData = a->m_playerData;
    if (playerData) {
        playerData->m_nPlayerFlags |= 8;
    }
    if (a->IsPlayer()) {
        ((CPlayerPed*)a)->GetPlayerInfoForThisPlayerPed()->m_bCanDoDriveBy = 1;
    }
    if (m_pAnimAssoc) {
        if (!(m_pAnimAssoc->flags & 1)) {
            if (m_pAnimAssoc->blendDelta > 0.0f || (m_pAnimAssoc->blendAmount > 0.0f && m_pAnimAssoc->blendDelta >= 0.0f)) {
                m_pAnimAssoc->blendDelta = -8.0f;
            }
        }
        m_pAnimAssoc->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        this->m_pAnimAssoc = 0;
    }
    this->m_bIsFinished = 1;
    return true;
}

// 0x64f320
CTask* CTaskComplexDestroyCar::CreateNextSubTask(CPed* p) {
    int r = this->m_pSubTask->GetTaskType();
    if (r > 0x2c0) {
        return 0;
    }
    if (r == 0x2c0) {
        if (!CurWeapon_64d340(p)->IsTypeMelee())
            return new CTaskComplexDestroyCarArmed(this->m_VehicleToDestroy, this->field_14,
                               this->field_18, this->field_1c);
        return new CTaskComplexDestroyCarMelee(this->m_VehicleToDestroy);
    }
    if (r == 0xd0 || r != 0x2bf) {
        return 0;
    }
    if (!CurWeapon_64d340(p)->IsTypeMelee())
        return new CTaskComplexDestroyCarArmed(this->m_VehicleToDestroy, this->field_14,
                           this->field_18, this->field_1c);
    return new CTaskComplexDestroyCarMelee(this->m_VehicleToDestroy);
}

// 0x64f4e0
CTask* CTaskComplexDestroyCar::CreateFirstSubTask(CPed* p) {
    field_c = 0;
    if (this->m_VehicleToDestroy == 0) {
        return 0;
    }
    CPed* ped = p;
    if ((intptr_t)ped->m_pVehicle == 0 || (ped->m_nPedFlags & 0x100) == 0) {
        if (!CurWeapon_64d340(p)->IsTypeMelee())
            return new CTaskComplexDestroyCarArmed(this->m_VehicleToDestroy, this->field_14,
                               this->field_18, this->field_1c);
        return new CTaskComplexDestroyCarMelee(this->m_VehicleToDestroy);
    }
    return new CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, 1, 0);
}

// 0x64f610
CTask* CTaskComplexDestroyCarMelee::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    m_HasNewTarget = 0;
    GetWeaponInfo(ped->m_weapons[ped->m_currentWeaponSlot].type, 1);
    CalculateSearchPositionAndRanges((CEntity*)ped);
    CMatrixLink* pedPos = ped->m_matrix;
    CVector* pfv = pedPos == 0 ? (CVector*)&ped->m_placement : &pedPos->pos;
    float* pf = &pfv->x;
    float* tf = &this->m_VehToDestroy->GetPosition()->x;
    float dz = tf[2] - pf[2];
    if (dz * dz + (tf[0] - pf[0]) * (tf[0] - pf[0]) + (tf[1] - pf[1]) * (tf[1] - pf[1]) <=
        this->m_MaxArriveRange * this->m_MaxArriveRange) {
        float ang = GetRadianAngleBetweenPoints(this->m_VehPos.x, this->m_VehPos.y, pf[0], pf[1]);
        ped->m_fAimingRotation = ang;
        this->m_PauseTimer = -1;
        // draft: CTaskSimpleFightingControl(target, +0x24, +0x20) inlined in the original
        return new CTaskSimpleFightingControl((CEntity*)this->m_VehToDestroy,
                                              this->m_MaxAtkAngleRad, this->m_MaxAtkRange);
    }
    if ((ped->m_nPedFlags & 0x200000) != 0) {
        return CreateSubTask(0xca, ped);
    }
    this->m_PauseTimer = -1;
    return new CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>(this->m_VehToDestroy, 50000, 1000, 1.0f, 2.0f, 2.0f, true, true);
}

// Draft helpers for the DestroyCar melee/armed virtuals below.

// Entity position: the matrix's +0x30 row, or the entity's own +4 when it has no matrix.
static float* EntityPos_64d340(CPhysical* e) {
    CMatrixLink* m = e->m_matrix;
    return m ? &m->pos.x : &e->m_placement.x;
}

// Squared distance from the ped to the vehicle.
static float DistSq_64d340(CPed* ped, CVehicle* veh) {
    float* a = EntityPos_64d340((CPhysical*)veh);
    float* b = EntityPos_64d340((CPhysical*)ped);
    float dx = a[0] - b[0], dy = a[1] - b[1], dz = a[2] - b[2];
    return dx * dx + dy * dy + dz * dz;
}

// new 0x18 CTaskSimple with the 0x64 field at +0x14 (both armed paths).
static void* NewTaskSimple18_64d340() {
    return new CTaskSimplePause(0x64);
}

// new 0x4c task that starts on the vehicle (the 46fc70 call of the melee and armed paths).
static void* SpawnVehicleTask_64d340(CVehicle* veh) {
    return new CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>(veh, 50000, 1000, 1.0f, 2.0f, 2.0f, true, true);
}

// 0x64f850
CTask* CTaskComplexDestroyCarMelee::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    if (m_AbortAtLeisure != 0) {
        return 0;
    }
    CTask* holder = this->m_pSubTask;
    int r = holder->GetTaskType();
    if (r == 0xca || r == 0x3fb) {
        if (ped->m_nPedFlags & 0x200000) {
            int* t = &m_PauseTimer;
            if (*t != -1 && (gTimeMs - *t) > 3000) {
                *t = -1;
                return 0;
            }
            return CreateSubTask(0xca, ped);
        }
        CalculateSearchPositionAndRanges((CEntity*)ped);
        this->m_PauseTimer = -1;
        return (CTask*)SpawnVehicleTask_64d340(this->m_VehToDestroy);
    }
    if (r > 0x38b) {
        return 0;
    }
    if (r == 0x38b) {
        return CreateSubTask(0x3fb, ped);
    }
    if (r != 0x387) {
        return 0;
    }
    CalculateSearchPositionAndRanges((CEntity*)ped);
    // draft: the original compares the squared distance with the range (+0x20) squared;
    // the exact branch sense is not verified yet
    CVehicle* veh = this->m_VehToDestroy;
    float d2 = DistSq_64d340(ped, veh);
    float range = this->m_MaxAtkRange;
    if (d2 < range * range) {
        return CreateSubTask(0x3fb, ped);
    }
    if (ped->m_nPedFlags & 0x200000) {
        return CreateSubTask(0xca, ped);
    }
    return CreateSubTask(0x38b, ped);
}

// 0x64fa50
CTask* CTaskComplexDestroyCarMelee::ControlSubTask(CPed* p) {
    CPed* ped = p;
    CTask* holder = this->m_pSubTask;
    if (this->m_HasNewTarget != 0) {
        return CreateFirstSubTask(p);
    }
    CVehicle* veh = this->m_VehToDestroy;
    if (!(veh->m_fHealth > 0.0f)) {
        return 0;
    }
    int r = holder->GetTaskType();
    if (r != 0x387 && r != 0x38b && r != 0x3fb) {
        return holder; // sic: the original returns the holder here
    }
    CalculateSearchPositionAndRanges((CEntity*)ped);
    float d2 = DistSq_64d340(ped, veh);
    float range = this->m_MaxAtkRange;
    if (r == 0x3fb) {
        float dist = sqrtf(d2);
        if ((double)range + 0.6000000238418579 < (double)dist) {
            return CreateSubTask(0x38b, ped);
        }
        // holder is the fighting-control sub-task (type 0x3fb, see Func_649840)
        ((CTaskSimpleFightingControl*)holder)->m_angleRad = this->m_MaxAtkAngleRad;
        ((CTaskSimpleFightingControl*)holder)->m_maxAttackRange = range;
        return holder;
    }
    if (d2 < range * range) {
        return CreateSubTask(0x3fb, ped);
    }
    return holder; // sic
}

// 0x64fc10
CTask* CTaskComplexDestroyCarArmed::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    CVehicle* veh = this->m_VehToDestroy;
    if (veh == 0) {
        return 0;
    }
    CTask* holder = this->m_pSubTask;
    int r = holder->GetTaskType();
    if (r > 0x38b) {
        if (r < 0x3fc || r > 0x3fd) {
            return 0;
        }
        if (ped->m_nPedFlags & 0x200000) {
            return (CTask*)new CTaskSimplePause(0x64);
        }
        CalculateSearchPositionAndRanges(ped);
        return (CTask*)new CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>((CEntity*)veh, 50000, 1000, 1.0f, 2.0f, 2.0f, true, true);
    }
    if (r == 0x38b) {
        return (CTask*)this->CreateSubTask(0x3fc, ped);
    }
    if (r == 0x387) {
        return (CTask*)this->CreateSubTask(0x3fc, ped);
    }
    if (r != 0xca) {
        return 0;
    }
    if (ped->m_nPedFlags & 0x200000) {
        int wtype = ped->m_weapons[(signed char)ped->m_currentWeaponSlot].type;
        unsigned char skill = ped->GetCurrentWeaponSkill();
        CWeaponInfo* info = GetWeaponInfo(wtype, (char)skill);
        float range = info->m_fTargetRange;
        // DistSq_64d340 inlined (the original has no call here)
        CMatrixLink* vm = ((CPhysical*)veh)->m_matrix;
        CMatrixLink* pm = ((CPhysical*)ped)->m_matrix;
        float* a = vm ? &vm->pos.x : &((CPhysical*)veh)->m_placement.x;
        float* b = pm ? &pm->pos.x : &((CPhysical*)ped)->m_placement.x;
        float dx = a[0] - b[0], dy = a[1] - b[1], dz = a[2] - b[2];
        float d2 = dx * dx + dy * dy + dz * dz;
        if (range * range <= d2) {
            return (CTask*)new CTaskSimplePause(0x64);
        }
        return (CTask*)this->CreateSubTask(0x3fc, ped);
    }
    CalculateSearchPositionAndRanges(ped);
    return (CTask*)new CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>((CEntity*)veh, 50000, 1000, 1.0f, 2.0f, 2.0f, true, true);
}


// 0x64fee0
CTask* CTaskComplexDestroyCarArmed::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    if (this->m_VehToDestroy == 0) {
        return 0;
    }
    field_c = 0;
    int wtype = ped->m_weapons[(signed char)ped->m_currentWeaponSlot].type;
    unsigned char skill = ped->GetCurrentWeaponSkill();
    GetWeaponInfo(wtype, (char)skill); // asm calls it, result unused
    CalculateSearchPositionAndRanges(ped);
    if (this->m_fWeaponRangeClamped < this->m_PedVehDist) {
        if (ped->m_nPedFlags & 0x200000) {
            return (CTask*)NewTaskSimple18_64d340();
        }
        if (m_bGotoPointAndStandStill == 0) {
            return (CTask*)SpawnVehicleTask_64d340(this->m_VehToDestroy);
        }
        return new CTaskComplexGoToPointAndStandStill(6, (CVector*)&field_14[3], 0.5f, 2.0f, 0, 0);
    }
    float ang = GetRadianAngleBetweenPoints(this->field_14[3], this->field_14[4],
                            this->field_14[0], this->field_14[1]);
    ped->m_fAimingRotation = ang;
    return (CTask*)this->CreateSubTask(0x3fc, ped);
}

// 0x6500f0
CTask* CTaskComplexRoadRage::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    CPed* tgt = this->m_rageWith;
    if (tgt == 0) {
        return 0;
    }
    if (ped->m_pVehicle == 0) {
        return 0;
    }
    if ((ped->m_nPedFlags & 0x100) == 0) {
        return 0;
    }
    if (tgt->m_pedType == 6) {
        return 0;
    }
    char cVar3 = 0;
    bool skipAnim = false;
    if (ped->m_pedType < 7 || ped->m_pedType > 0x10) {
        if (RandomRange(0, 100) > 0x31) {
            skipAnim = true;
        } else {
            int roll = RandomRange(0, 100);
            cVar3 = roll < 0x22 ? 5 : (char)(2 + (roll > 0x42) * 4);
            ped->SetPendingWeapon(cVar3, 1);
        }
    } else {
        ped->SetPendingWeapon(0x16, 2000);
        cVar3 = 0x16;
    }
    if (!skipAnim) {
        ped->SetCurrentWeapon(cVar3);
    }
    gInterestingEvents.Add(0x12, ped);
    if ((tgt->m_nPedFlags & 0x100) == 0) {
        return CreateSubTask(1000, ped);
    }
    // placement form kept: `new CTaskComplexLeaveCar(...)` gives the original's code and EH state here, but the
    // draft's % drops (19.7% -> 19.6%: the pop order of the unmatched rest)
    void* t = CTask::operator new(sizeof(CTaskComplexLeaveCar));
    if (t != 0) {
        return ::new (t) CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, 1, 0);
    }
    return 0;
}

// 0x650250
CTask* CTaskComplexRoadRage::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    CPed* tgt = this->m_rageWith;
    if (tgt == 0) {
        return 0;
    }
    CTask* holder = this->m_pSubTask;
    int r = holder->GetTaskType();
    if (r < 0x38c) {
        if (r != 0x38b) {
            if (r == 0x12e) {
                return CreateSubTask(0x38b, ped);
            }
            if (r == 0x2bd) {
                if (ped->m_pVehicle != 0) {
                    ped->m_pVehicle->m_autoPilot.m_nCarMission = 1;
                    ped->m_pVehicle->m_autoPilot.m_nCruiseSpeed = 10;
                }
                return 0;
            }
            if (r != 0x2c0) {
                return 0;
            }
            if ((ped->m_nPedFlags & 0x100) == 0) {
                return CreateSubTask(0x398, ped);
            }
            return 0;
        }
        if ((tgt->m_nPedFlags & 0x100) != 0 && tgt->m_pVehicle != 0) {
            int* piVar1 = &ped->m_weapons[(signed char)ped->m_currentWeaponSlot].type;
            if (piVar1 != 0 && *piVar1 != 0) {
                return CreateSubTask(0x3eb, ped);
            }
        }
        return new CTaskComplexKillPedOnFoot(tgt, -1, 0, 0, 0, 1);
    }
    if (r != 0x398) {
        return 0;
    }
    return new CTaskSimpleShakeFist();
}

// Draft helpers for 0x650420 / 0x650840 / 0x650a30 (placeholder signatures; thiscall callees take the object as the first arg).

// Position of an entity: the placeable at +0x14 (+0x30) if present, else its own +4.
static float* Pos_650420(CEntity* e) {
    return e->m_matrix ? &e->m_matrix->pos.x : &e->m_placement.GetPos()->x;
}

static float Dist2_650420(float* p, float* q) {
    return (p[2] - q[2]) * (p[2] - q[2]) + (p[0] - q[0]) * (p[0] - q[0]) + (p[1] - q[1]) * (p[1] - q[1]);
}

// 0x650420
CTask* CTaskComplexRoadRage::ControlSubTask(CPed* ped) {
    CTaskComplexRoadRage* self = this;
    CTaskComplexRoadRage* s = self;
    CPed* p = ped;
    CTask* holder = s->m_pSubTask;
    CPed* tgt = s->m_rageWith;
    CTask* ret = holder;
    if (tgt == 0) {
        holder->MakeAbortable(ped, 0, 0);
        return holder;
    }
    int r = holder->GetTaskType();
    if (r == 1000) {
        if (p->m_pVehicle != 0) {
            float d2 = Dist2_650420(Pos_650420(p), Pos_650420(tgt));
            if (400.0 < d2) {
                ret = new CTaskComplexEnterCarAsDriver(p->m_pVehicle);
            }
        }
    } else if (r == 0x3eb) {
        if ((tgt->m_nPedFlags & 0x100) == 0) {
            return new CTaskComplexKillPedOnFoot(tgt, -1, 0, 0, 0, 1);
        }
        if (p->m_pVehicle != 0) {
            float d2 = Dist2_650420(Pos_650420(p), Pos_650420(tgt));
            if (400.0 < d2) {
                ret = new CTaskComplexEnterCarAsDriver(p->m_pVehicle);
            }
        }
    }
    return ret;
}

// 0x650840
CTask* CTaskComplexSeekCoverUntilTargetDead::CreateFirstSubTask(CPed* a_) {
    CTaskComplexSeekCoverUntilTargetDead* self = this;
    CPed* a = a_;
    CTaskComplexSeekCoverUntilTargetDead* s = self;
    CEntity** ref1 = (CEntity**)&s->m_targetPed;
    CEntity** ref2 = (CEntity**)&s->m_coverPed;
    if (*ref1 != 0) (*ref1)->CleanUpOldReference(ref1);
    if (*ref2 != 0) (*ref2)->CleanUpOldReference(ref2);
    *ref2 = (CEntity*)self->GetCoverPed(a);
    *ref1 = (CEntity*)self->FindLiveGroupMember();
    CTaskComplexSequence* ret = 0;
    if (*ref2 != 0 && *ref1 != 0) {
        (*ref1)->RegisterReference(ref1);
        (*ref2)->RegisterReference(ref2);
        ret = new CTaskComplexSequence();
        // the seek sub-task (RadiusAngleOffset instance, 0x54 bytes): calc (+0x40) holds radius (+0x44) and angle (+0x48)
        CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>* seek =
            new CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>(*ref2, 50000, 1000, 1.0f, 2.0f, 2.0f, true, true);
        seek->calc.radius = 1.5f;
        seek->calc.angle = 3.1415927f;
        ret->AddTask(seek);
        ret->AddTask(new CTaskComplexTurnToFaceEntityOrCoord(*ref1, 0.5f, 0.2f));
        ret->AddTask(new CTaskSimpleStandStill(2000, false, false, 8.0f));
        return ret;
    }
    return 0;
}

// 0x650a30
CTask* CTaskComplexSeekCoverUntilTargetDead::ControlSubTask(CPed* ped) {
    CTaskComplexSeekCoverUntilTargetDead* self = this;
    CTaskComplexSeekCoverUntilTargetDead* s = self;
    CPed* p = ped;
    CEntity** ref1 = (CEntity**)&s->m_targetPed;
    CEntity** ref2 = (CEntity**)&s->m_coverPed;
    CTask* holder = s->m_pSubTask;
    if (*ref1 == 0 || !((CPed*)*ref1)->IsAlive()) {
        if (*ref1 != 0) (*ref1)->CleanUpOldReference(ref1);
        *ref1 = (CEntity*)self->FindLiveGroupMember();
        if (*ref1 != 0) (*ref1)->RegisterReference(ref1);
        if (*ref1 == 0) {
            if (holder->MakeAbortable(p, 1, 0)) {
                return new CTaskSimpleStandStill(-1, false, false, 8.0f);
            }
        }
    }
    if (*ref2 != 0 && ((CPed*)*ref2)->IsAlive()) return holder;
    if (*ref2 != 0) (*ref2)->CleanUpOldReference(ref2);
    *ref2 = (CEntity*)self->FindLiveGroupMember();
    if (*ref2 != 0) (*ref2)->RegisterReference(ref2);
    if (*ref2 == 0) {
        if (holder->MakeAbortable(p, 1, 0)) {
            return new CTaskSimpleStandStill(-1, false, false, 8.0f);
        }
    } else if (holder->MakeAbortable(p, 1, 0)) {
        CTaskComplexSequence* uVar5 = new CTaskComplexSequence();
        // the seek sub-task (RadiusAngleOffset instance, 0x54 bytes): calc (+0x40) holds radius (+0x44) and angle (+0x48)
        CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>* seek =
            new CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>(*ref2, 50000, 1000, 1.0f, 2.0f, 2.0f, true, true);
        seek->calc.radius = 1.5f;
        seek->calc.angle = 3.1415927f;
        uVar5->AddTask(seek);
        uVar5->AddTask(new CTaskComplexTurnToFaceEntityOrCoord(*ref1, 0.5f, 0.2f));
        uVar5->AddTask(new CTaskSimpleStandStill(2000, false, false, 8.0f));
        return uVar5;
    }
    return holder;
}

// 0x650d40
int CTaskTimerData::GetTimeLeft() {
    if (set) {
        return length - gTimeMs + start;
    }
    return 0;
}

// 0x650dd0
CTaskSimpleIKChain::CTaskSimpleIKChain() {}

// 0x650df0
int CTaskSimpleIKChain::GetTaskType() { return 264; }

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x6597a0 target: ??_GCTaskSimpleIKChain@@UAEPAXI@Z
