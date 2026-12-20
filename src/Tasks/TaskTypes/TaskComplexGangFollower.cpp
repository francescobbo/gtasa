// 0x6871a0-0x687414: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Common.h"
#include "Task.h"
#include "DataGlobals.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexSeekEntityXYOffset.h"
#include "IkMgr.h"
#include "Event.h"
#include "events/EventClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "Fx.h"
#include "rw_min.h"
#include "EventGroup.h"
#include "TaskManager.h"
#include "PedIntelligence.h"
#include "Ped.h"
#include "PedGroup.h"
#include <new>
#include "Timer.h"
#include "AnimManager.h"

bool AreAudioFloatsEqual(float a, float b, float eps); // 0x4fa550
bool IsGangAnimBlockWanted();                                    // 0x686ed0
void RequestModel(int id, int flags);           // 0x408b00
int RandomRange(int lo, int hi);                  // 0x407320
CPed* FindGroupChatPartner(CPed* ped, CPedGroup* group);       // 0x687150 a partner in the group
int ChooseStareGesture(CPed* ped, CEntity* held); // 0x686dd0

// 0x6871a0
CTaskComplexGangFollower::CTaskComplexGangFollower(CPedGroup* group, CPed* leader, unsigned char groupIndex, CVector offset, float radius) {
    field_c = group;
    field_10 = leader;
    group_index = groupIndex;
    offset_copy = offset;
    field_20 = offset;
    field_38 = radius;
    bit2 = 1;
    bit4 = 1;
    if (field_10) {
        field_10->RegisterReference((CEntity**)&field_10);
        CEntity* e = (CEntity*)field_10;
        leader_pos = e->m_matrix ? e->m_matrix->pos : *e->m_placement.GetPos();
    }
    bit0 = 0;
    bit1 = 0;
    if (field_10 == (CPed*)FindPlayerPed(0))
        bit3 = 1;
    else
        bit3 = 0;
}

// 0x687290
int CTaskComplexGangFollower::GetTaskType() { return 1207; }

// releases the "gangs" anim block it may hold
// 0x6872a0
CTaskComplexGangFollower::~CTaskComplexGangFollower() {
    if (field_10)
        field_10->CleanUpOldReference((CEntity**)&field_10);
    if (bit0) {
        CAnimManager::RemoveAnimBlockRef(CAnimManager::GetAnimationBlockIndex("gangs"));
        bit0 = 0;
    }
}

// 0x687320
bool CTaskComplexGangFollower::MakeAbortable(CPed* ped, int priority, CEvent* ev) {
    if (m_pSubTask) {
        if (m_pSubTask->MakeAbortable(ped, priority, ev)) {
            ped->m_nFourthPedFlags &= ~0x10000u;
            ped->m_nThirdPedFlags &= ~0x400000u;
            return true;
        }
        return false;
    }
    ped->m_nFourthPedFlags &= ~0x10000u;
    ped->m_nThirdPedFlags &= ~0x400000u;
    return true;
}

// 0x687390
CTask* CTaskComplexGangFollower::Clone() {
    CTaskComplexGangFollower* t = new CTaskComplexGangFollower(field_c, field_10, group_index, field_20, field_38);
    t->bit2 = bit2;
    return t;
}

static inline CVector* Pos_687(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
static inline float GetCurrentTime(const CAnimBlendAssociation* anim) { return anim->currentTime; }
static inline void SetOffset(CEntitySeekPosCalculatorXYOffset* calc, CVector offset) { calc->offset = offset; }
static inline float GetSpeed(const CAnimBlendAssociation* anim) { return anim->speed; }
static inline float GetTargetRadius(const CTaskSimpleGoTo* task) { return task->field_18; }

// following the leader: keeps the follow-the-leader subtask's offset / target and anim speed in
// step, streams the "gangs" anims, and now and then looks at, chats with or shares with others
// 0x68b4e0
CTask* CTaskComplexGangFollower::ControlSubTask(CPed* ped) {
    ped->m_nThirdPedFlags &= ~0x400000u;
    if (!field_10) {
        if (m_pSubTask->MakeAbortable(ped, 1, 0)) {
            ped->bMoveAnimSpeedHasBeenSetByTask = false;
            return 0;
        }
        return m_pSubTask;
    }
    if (m_pSubTask->GetTaskType() == 0x2c5)
        return m_pSubTask;
    CAnimBlendAssociation* walk = GetAssociation(ped->m_rwObject, 0);
    int m = field_10->GetIntelligence()->GetMoveStateFromGoToTask();
    bool running = m == 4 || m == 6 || m == 7;
    CalculateOffsetPosition(field_20);
    CVector d;
    d = *PLACEABLE_POS(field_10) - *PLACEABLE_POS(ped);
    d.z = 0.0f;
    float dist2 = d.x * d.x + d.y * d.y + d.z * d.z;
    bool sync = false;
    if (m_pSubTask->GetTaskType() == 0x38b) {
        bool stuck = ped->GetIntelligence()->m_AnotherStaticCounter > 8;
        if (bit2) {
            CTaskComplexSeekEntityXYOffset* seek = (CTaskComplexSeekEntityXYOffset*)m_pSubTask;
            CEntitySeekPosCalculatorXYOffset* calc = &seek->calc;
            SetOffset(calc, field_20); // +0x44 (0x38b task: XYOffset layout)
            seek->radius3 = 2.0f;         // +0x20
            CTask* go = ped->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x384);
            CTask* other = ped->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x38a);
            if (go && !other) {
                CVector target = field_20 + *PLACEABLE_POS(field_10);
                CVector rel = target - *PLACEABLE_POS(ped);
                rel.z = 0.0f;
                if (running) {
                    float plane = -DotProduct(target, field_10->GetMatrixRef().up);
                    float s = DotProduct(*Pos_687(ped), field_10->GetMatrixRef().up) + plane;
                    if (s < 0.0f) {
#ifdef GTA_PORT
                        // Port: the walk-anim speed changed by 0.0125 a frame, 5.5x faster at 165 fps (docs/fps T17).
                        // The step is scaled to the 30 fps step (0.0125 at 30 fps or slower).
                        const float speedInc = 0.0125f * PortK();
#else
#define speedInc 0.0125f
#endif
                        float rm = rel.MagnitudeSqr();
                        CTaskSimpleGoTo* point = (CTaskSimpleGoTo*)go;
                        if (rm <= (GetTargetRadius(point) + 1.0f) * (GetTargetRadius(point) + 1.0f)) {
                            target += field_10->GetMatrixRef().up * 2.0f;
                            if (walk) {
                                float sp = GetSpeed(walk) - speedInc;
                                walk->speed = sp < 0.85f ? 0.85f : sp;
                                sync = true;
                            }
                        } else if (walk) {
                            float sp = walk->speed;
                            ped->SetMoveAnimSpeed(walk);
                            float want = GetSpeed(walk);
                            if (!AreAudioFloatsEqual(sp, want, 0.013f)) {
                                if (sp > want)
                                    sp = (float)(sp - speedInc);
                                else
                                    sp = (float)(sp + speedInc);
                            }
#ifndef GTA_PORT
#undef speedInc
#endif
                            walk->speed = sp;
                            sync = true;
                        }
                    }
                }
                ((CTaskSimpleGoTo*)go)->SetTargetAndRadius(&target, CTaskSimpleGoTo::ms_fTargetRadius, 0);
            }
            if (stuck && dist2 < 64.0f && m_pSubTask->MakeAbortable(ped, 1, 0)) {
                field_20 = d;
                return new CTaskSimpleStandStill(500, 0, 0, 8.0f);
            }
        }
    }
    ped->bMoveAnimSpeedHasBeenSetByTask = sync;
    if (!bit0) {
        if (IsGangAnimBlockWanted()) {
            int i = CAnimManager::GetAnimationBlockIndex("gangs");
            CAnimBlock* block = &gAnimBlocks[i];
            if (block->isLoaded != 1) {
                RequestModel(i + 25575, 8);
            } else {
                CAnimManager::AddAnimBlockRef(i);
                bit0 = 1;
            }
        }
    } else if (!IsGangAnimBlockWanted()) {
        CAnimManager::RemoveAnimBlockRef(CAnimManager::GetAnimationBlockIndex("gangs"));
        bit0 = 0;
    }
#ifdef GTA_PORT
    // Port: the gang-flag, look-at, pass-object, held-object gesture and gesture / hand-signal chances were rolled
    // every frame (docs/fps T7). They roll on the frames of a 30 fps game only (every frame at 30 fps); no
    // RandomRange call on the other frames.
    if (!field_c->field_2d0 && !bit3 && field_c->membership.CountMembers() > 3 && Port30Tick() &&
        RandomRange(0, 2000) == 500)
        bit1 = 1;
#else
    if (!field_c->field_2d0 && !bit3 && field_c->membership.CountMembers() > 3 && RandomRange(0, 2000) == 500)
        bit1 = 1;
#endif
    if (m_exhaleTimer.IsOutOfTime() && ped->m_rwObject) {
        RwMatrix* mat = &ped->m_rwObject->parent->modelling;
        if (mat) {
            CVector v;
            v.x = 0.0f;
            v.y = 0.1f;
            v.z = 0.0f;
            CFxSystem* fx = gFxManager.CreateFxSystemByName("exhale", &v, mat, 0);
            if (fx) {
                fx->AttachToBone(ped, 5);
                fx->PlayAndKill();
            }
            m_exhaleTimer.set = false;
        }
    }
    if (!((CEntity*)ped)->IsVisibleOnScreen())
        return m_pSubTask;
#ifdef GTA_PORT
    // Port: per-frame chance, rolled on 30 fps ticks only (docs/fps T7).
    if (!gIkMgr.IsLooking(ped) && Port30Tick() && RandomRange(0, 100) > 0x5f) {
#else
    if (!gIkMgr.IsLooking(ped) && RandomRange(0, 100) > 0x5f) {
#endif
        float t = (float)RandomRange(3000, 5000);
        float fi = (float)RandomRange(0, 8);
        CPedGroup* group = field_c;
        CPed* who = group->membership.GetMember((int)fi);
        if (who == ped)
            who = field_10;
        if (who)
            gIkMgr.LookAt("TaskGangFollower", ped, who, (int)t, 5, 0, 1, 0.15f, 500, 3, 0);
    }
    if (!bit0 || ped->m_nMoveState >= 6)
        return m_pSubTask;
    CEntity* held = ped->GetHeldEntity();
    if (held) {
        CAnimBlendAssociation* a1 = GetAssociation(ped->m_rwObject, 0x12b);
        CAnimBlendAssociation* a2 = GetAssociation(ped->m_rwObject, 0x12c);
        CAnimBlendAssociation* a3 = GetAssociation(ped->m_rwObject, 0x12d);
        CAnimBlendAssociation* a4 = GetAssociation(ped->m_rwObject, 0x12e);
        if (a1 || a2 || a3 || a4) {
            if (gIkMgr.IsLooking(ped))
                gIkMgr.AbortLookAt(ped, 250);
            ped->m_nThirdPedFlags |= 0x400000;
        }
        if (a2 || a4) {
            if ((a2 && GetCurrentTime(a2) < 0.5f) || (a4 && GetCurrentTime(a4) < 0.5f)) {
                if (!m_exhaleTimer.set)
                    m_exhaleTimer.Set(gTimeMs, 2700);
            }
        }
        if (ped->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x4bb))
            return m_pSubTask;
#ifdef GTA_PORT
        // Port: per-frame chance, rolled on 30 fps ticks only (docs/fps T7).
        if (Port30Tick() && RandomRange(0, 500) == 200) {
#else
        if (RandomRange(0, 500) == 200) {
#endif
            if (a1 || a2 || a3 || a4)
                return m_pSubTask;
            CPed* partner = FindGroupChatPartner(ped, field_c);
            if (!partner || partner->GetHeldEntity() || partner->m_weapons[partner->m_currentWeaponSlot].type)
                return m_pSubTask;
            int model = held->m_modelIndex;
            if (model == gModelId_93ffb0) {
                if (RandomRange(0, 500) < 250)
                    partner->Say(0x18, 0, 1.0f, 0, 0, 0);
                else
                    ped->Say(0x17, 0x5dc, 1.0f, 0, 0, 0);
            } else if (model == gModelId) {
                if (RandomRange(0, 500) < 250)
                    partner->Say(0xc9, 0, 1.0f, 0, 0, 0);
                else
                    ped->Say(0xc8, 0x5dc, 1.0f, 0, 0, 0);
            }
            CEventPassObject ev(ped, false);
            partner->GetIntelligence()->GetEventGroup()->Add(&ev, 0);
            return new CTaskComplexPassObject(partner, 1);
        }
#ifdef GTA_PORT
        // Port: per-frame chance, rolled on 30 fps ticks only (docs/fps T7).
        if (Port30Tick() && RandomRange(0, 100) == 50) {
#else
        if (RandomRange(0, 100) == 50) {
#endif
            CTask* hs = ped->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x133);
            if (hs)
                ((CTaskSimpleHoldEntity*)hs)->PlayAnim(ChooseStareGesture(ped, held), 0x34);
        }
        return m_pSubTask;
    }
    if (ped->IsPlayingHandSignalAnim() || ped->GetIntelligence()->GetTaskManager()->GetTaskSecondary(4))
        return m_pSubTask;
#ifdef GTA_PORT
    // Port: one roll feeds the gesture (51..55) and the hand signal (100); rolled on 30 fps ticks only, -1 (no
    // match) on the other frames (docs/fps T7).
    int r = Port30Tick() ? RandomRange(0, 500) : -1;
#else
    int r = RandomRange(0, 500);
#endif
    if ((unsigned)(r - 51) <= 4) {
        ped->GetIntelligence()->GetTaskManager()->SetTaskSecondary(new CTaskSimpleRunAnim(0x34, ChooseStareGesture(ped, 0), 4.0f, 0), 4);
        if (ped->m_nMoveState == 1)
            switch (RandomRange(0, 10)) {
                case 0: case 1: case 2:
                    ped->Say(0x2d, 0, 1.0f, 0, 0, 0);
                    break;
                case 3: case 4: case 5: case 6: case 7:
                    ped->Say(0xa6, 0, 1.0f, 0, 0, 0);
                    break;
                case 8:
                    ped->Say(0x18, 0, 1.0f, 0, 0, 0);
                    break;
                case 9:
                    ped->Say(0xc9, 0, 1.0f, 0, 0, 0);
                    break;
            }
    } else if (r == 100 && ped->m_nMoveState == 1) {
        ped->GetIntelligence()->GetTaskManager()->SetTaskSecondary(new CTaskComplexPlayHandSignalAnim(-1, 4.0f), 4);
        switch (RandomRange(0, 10)) {
            case 0: case 1: case 2:
                ped->Say(0x2d, 0, 1.0f, 0, 0, 0);
                break;
            case 3: case 4: case 5: case 6: case 7:
                ped->Say(0xa6, 0, 1.0f, 0, 0, 0);
                break;
            case 8:
                ped->Say(0x18, 0, 1.0f, 0, 0, 0);
                break;
            case 9:
                ped->Say(0xc9, 0, 1.0f, 0, 0, 0);
                break;
        }
    }
    return m_pSubTask;
}

// 0x68b450 target: ??_GCTaskComplexGangFollower@@UAEPAXI@Z
