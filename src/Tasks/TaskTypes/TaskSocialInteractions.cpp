// Boundary: unproven: objmap low confidence; named by content (social interaction tasks: seek with XY offset, lean on vehicle, pass object, solicit, signal, stare, gang hassle, hand signal).
// 0x688710-0x690941: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Maths.h"
#include "Common.h"
#include "Task.h"
#include "tasks/TaskComplexSeekEntity.h"
#include "tasks/TaskComplexSeekEntityXYOffset.h"
#include "DataGlobals.h"
#include "IkMgr.h"
#include "TaskManager.h"
#include "EventGroup.h"
#include "Entity.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "Ped.h"
#include "Vehicle.h"
#include "PlayerPed.h"
#include "PlayerInfo.h"
#include "Text.h"
#include <new>
#include <math.h>
#include "PedGroup.h"
#include <stdlib.h>
#include "PedIntelligence.h"
#include "events/EventClasses.h"
#include "EntitySeekPosCalculator.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "Wanted.h"
#include "AnimBlendAssoc.h"
#include "Fx.h"
#include "Timer.h"
#include "AnimManager.h"
#include "Pad.h"
#include "World.h"
#include "AEPedSpeechAudioEntity.h"
#include "CarEnterExit.h" // 0x674f20 CCarEnterExit::GetPositionToOpenCarDoor: the door's world position
#include "Camera.h"
#include "GameLogic.h"
#include "PedPlacement.h"
#include "TheScripts.h"
extern char gCheatActive[0x5c]; // 0x9e0c58

unsigned short gModelId_93ffb0 = 65535; // 0x93ffb0
unsigned short gModelId = 65535; // 0x93ffb4
float RandomFloat(float lo, float hi);                                                     // 0x41cc40
float LimitAngle(float a);                                                              // 0x54ca40
float GetRadianAngleBetweenPoints(float x1, float y1, float x2, float y2);       // 0x54cae0
bool IsEntityPointerValid(CEntity* entity); // 0x542c00
int ChooseStareGesture(CPed* ped, CEntity* held); // 0x686dd0
bool IsGangAnimBlockWanted();                               // 0x686ed0 the gangs anim block is wanted
void RequestModel(int id, int flags);                                         // 0x408b00
float GetRadianAngleBetweenPoints(float x1, float y1, float x2, float y2); // 0x54cae0
float LimitAngle(float a);                                                        // 0x54ca40
// ---- 0x68add0 CTaskComplexGangLeader::ControlSubTask (control)
bool IsGangAnimBlockWanted();                                 // 0x686ed0 the gangs anim block is wanted
void RequestModel(int id, int flags);           // 0x408b00
void StareAtPedSpeech_688(CPed* ped, CPed* target); // 0x686f40
int ChooseStareGesture(CPed* ped, CEntity* held);   // 0x686dd0
int RandomRange(int low, int high);         // 0x407320
int RandomRange(int lo, int hi);              // 0x407320
CAnimBlendAssociation* GetAssociation(RwObject* clump, int id); // 0x4e07c0
int ChooseStareGesture(CPed* ped, CEntity* held); // 0x686dd0
CPed* FindGroupChatPartner(CPed* ped, CPedGroup* g);       // 0x687150 a partner in the group
void ClearPrints(bool keep);                                // 0x6cb810
extern CText gText;                                         // 0x949960
void PrintMessageNow(const char* text, int time, short style, char brief); // 0x6ccaa0
CVector* MultiplyMatrixWithVector(CVector* out, CMatrix* m, CVector* v); // 0x5b3320
void RequestAnim(int i, int flags); // 0x4072c0
bool IsGangAnimBlockWanted();                            // 0x686ed0
float LimitAngle(float);                      // 0x54ca40
float GetRadianAngleBetweenPoints(float, float, float, float); // 0x54cae0
void RequestModel(int, int);                    // 0x408b00
bool PedsInSameGroup(CPed* a, CPed* b);                                                   // 0x613ac0
void IncrementStat(unsigned short stat, float v);                                                   // 0x572cd0 (IncrementStat)
extern float gTimeStep;                                                                            // 0xc0fd50 (time step)

// This unit inlines the ctor (0x6864f0 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexGangLeader::CTaskComplexGangLeader(CPedGroup* g) {
    m_AnimsReferenced = 0;
    m_Gang = g;
}
// 0x4db9e0 DefaultAnimCB (TaskSimpleClasses.h) is the callback; the cast is its (void*, void*) signature                                                           // 0x4db9e0, an empty function used as a callback

// 0x686480 target: ??0CEntitySeekPosCalculatorXYOffset@@QAE@ABUCVector@@@Z
// 0x6864b0 target: ??1CEntitySeekPosCalculatorXYOffset@@QAE@XZ

// 0x688710
CTaskGangHasslePed::CTaskGangHasslePed(CPed* target, int mode, int minTime, int maxTime) {
    m_PedToHassle = target;
    this->mode = mode;
    this->minTime = minTime;
    this->maxTime = maxTime;
    anim_block = 0;
    if (m_PedToHassle)
        m_PedToHassle->RegisterReference((CEntity**)&m_PedToHassle);
}

// 0x688790
int CTaskGangHasslePed::GetTaskType() { return 1212; }

// 0x6887a0
CTaskGangHasslePed::~CTaskGangHasslePed() {
    if (m_PedToHassle) {
        m_PedToHassle->CleanUpOldReference((CEntity**)&m_PedToHassle);
    }
    if (anim_block) {
        int r0 = CAnimManager::GetAnimationBlockIndex("gangs");
        CAnimManager::RemoveAnimBlockRef(r0);
        anim_block = 0;
        return;
    }
}

// 0x689a10
// the anim finish callback of CTaskLeanOnVehicle (p0: the anim association, p1: the task)
void LeanOnVehicleAnimFinishCB(CAnimBlendAssociation* p0, void* data) {
    CTaskLeanOnVehicle* p1 = (CTaskLeanOnVehicle*)data;
    p1->m_LastAnimId = p0->animId;
    if (p1->m_LastAnimId == 305) {
        p0->blendDelta = -1000.0f;
        p1->m_IsFinished = 1;
    }
    if (p1->m_IsLeanOutRequested && p1->m_LastAnimId == 303) {
        p0->blendDelta = -1000.0f;
        p1->m_IsFinished = 1;
    }
    p1->field_14 = 0;
}

// 0x68aa30
CTask* CTaskGangHasslePed::Clone() {
    return new CTaskGangHasslePed(m_PedToHassle, mode, minTime, maxTime);
}

// 0x68ced0 target: ??_GCTaskGangHasslePed@@UAEPAXI@Z

// 0x688a70
CTaskComplexStareAtPed::CTaskComplexStareAtPed(CPedGroup* owner, CPed* target, int time) {
    group = owner;
    if (IsEntityPointerValid(target)) {
        m_pPed = target;
        m_pPed->RegisterReference((CEntity**)&m_pPed);
    } else {
        m_pPed = 0;
    }
    duration = time;
    m_lookInitialised = 0;
    m_animsReferenced = 0;
}

// 0x688b00
int CTaskComplexStareAtPed::GetTaskType() { return 257; }

// 0x688b10
CTaskComplexStareAtPed::~CTaskComplexStareAtPed() {
    if (m_pPed) {
        m_pPed->CleanUpOldReference((CEntity**)&m_pPed);
    }
    if (m_animsReferenced) {
        int r0 = CAnimManager::GetAnimationBlockIndex("gangs");
        CAnimManager::RemoveAnimBlockRef(r0);
        m_animsReferenced = 0;
        return;
    }
}

// 0x688b90
CTask* CTaskComplexStareAtPed::Clone() {
    int remaining = timer.set ? timer.GetTimeLeft() : duration;
    return new CTaskComplexStareAtPed(group, m_pPed, remaining);
}

static inline int StareStandStillTime() {
    float fraction = (float)((rand() & 0xffff) * 0.000030517578125);
    return 500 - (int)(fraction * -1000.0);
}

// 0x688c50
CTask* CTaskComplexStareAtPed::CreateNextSubTask(CPed*) {
    if (m_pSubTask->GetTaskType() == 920) {
        int time = StareStandStillTime();
        return new CTaskSimpleStandStill(time, 0, 0, 8.0f);
    }
    return new CTaskComplexTurnToFaceEntityOrCoord(m_pPed, 0.5f, 0.2f);
}

// 0x688d50
CTask* CTaskComplexStareAtPed::CreateFirstSubTask(CPed*) {
    timer.Set(gTimeMs, duration);
    int time = StareStandStillTime();
    return new CTaskSimpleStandStill(time, 0, 0, 8.0f);
}

// 0x6890d0
CTaskSimpleDoHandSignal::CTaskSimpleDoHandSignal() { field_8 = 0; }

// 0x689110
CTask* CTaskSimpleDoHandSignal::Clone() {
    CTaskSimpleDoHandSignal* t = new CTaskSimpleDoHandSignal();
    t->field_8 = field_8;
    return t;
}

// 0x6897f0
CTaskLeanOnVehicle::CTaskLeanOnVehicle(CVehicle* veh, int duration, char skipLeanIn) {
    m_Vehicle = veh;
    m_LeanAnimDurationInMs = duration;
    m_SkipLeanIn = skipLeanIn;
    field_14 = 0;
    m_LastAnimId = -1;
    m_IsFinished = 0;
    m_IsLeanOutRequested = 0;
    finished = 0;
    if (veh)
        veh->RegisterReference((CEntity**)&m_Vehicle);
}

// 0x6890f0
int CTaskSimpleDoHandSignal::GetTaskType() { return 1214; }

// 0x689180
bool CTaskSimpleDoHandSignal::MakeAbortable(CPed* a, int b, CEvent* c) { return true; }

// the hand signal (secondary slot 4, 0x1aa) started once; done when it is gone
// 0x689190
bool CTaskSimpleDoHandSignal::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (!((CEntity*)ped)->IsOnScreen())
        return true;
    CTask* t = (&ped->m_intelligence->m_TaskMgr)->GetTaskSecondary(4);
    if (!field_8) {
        if (!t) {
            CTask* n = new CTaskComplexPlayHandSignalAnim(-1, 4.0f);
            (&ped->m_intelligence->m_TaskMgr)->SetTaskSecondary(n, 4);
            field_8 = 1;
            return false;
        }
        if (t->GetTaskType() == 0x1aa)
            return true;
        t->MakeAbortable(ped, 1, 0);
        return false;
    }
    if (!t || t->GetTaskType() != 0x1aa)
        return true;
    return false;
}

// 0x689290
CTaskComplexSignalAtPed::CTaskComplexSignalAtPed(CPed* ped, int time, bool b) {
    m_PedToSignalAt = ped;
    m_InitialPause = 0;
    m_PlayAnimAtEnd = b;
    m_AreAnimsReferenced = 0;
    if (ped)
        ped->RegisterReference((CEntity**)&m_PedToSignalAt);
}

// 0x689300
int CTaskComplexSignalAtPed::GetTaskType() { return 1210; }

// 0x689310
CTaskComplexSignalAtPed::~CTaskComplexSignalAtPed() {
    if (m_AreAnimsReferenced) {
        int r0 = CAnimManager::GetAnimationBlockIndex("gangs");
        CAnimManager::RemoveAnimBlockRef(r0);
        m_AreAnimsReferenced = 0;
    }
    if (m_PedToSignalAt) {
        m_PedToSignalAt->CleanUpOldReference((CEntity**)&m_PedToSignalAt);
        return;
    }
}

// 0x689390
CTask* CTaskComplexSignalAtPed::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    if (m_pSubTask->GetTaskType() == 0x398) {
        int time = m_InitialPause;
        if (time == -1)
            time = (int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 2000.0);
        return new CTaskSimpleStandStill(time, 0, 0, 8.0f);
    }
    if (m_pSubTask->GetTaskType() == 0xcb)
        return new CTaskSimpleDoHandSignal();
    if (m_pSubTask->GetTaskType() == 0x4be && m_AreAnimsReferenced && m_PlayAnimAtEnd) {
        return new CTaskSimpleRunAnim(0x34, ChooseStareGesture(ped, 0), 4.0f, 0);
    }
    return 0;
}

// 0x689510
CTask* CTaskComplexSignalAtPed::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    if (!m_PedToSignalAt || !IsGangAnimBlockWanted())
        return 0;
    ped->StopHandSignalAnim();
    gIkMgr.LookAt("TaskSignalAtPed", ped, m_PedToSignalAt, 5000, 5, 0, 1, 0.15f, 500, 3, 0);
    return new CTaskComplexTurnToFaceEntityOrCoord(m_PedToSignalAt, 0.5f, 0.2f);
}

// 0x6895e0
CTask* CTaskComplexSignalAtPed::ControlSubTask(CPed* p) {
    CPed* ped = p;
    if (!m_AreAnimsReferenced) {
        if (IsGangAnimBlockWanted()) {
            int i = CAnimManager::GetAnimationBlockIndex("gangs");
            if (gAnimBlocks[i].isLoaded != 1)
                RequestModel(i + 25575, 8);
            else {
                CAnimManager::AddAnimBlockRef(i);
                m_AreAnimsReferenced = 1;
            }
        }
    } else if (!IsGangAnimBlockWanted()) {
        CAnimManager::RemoveAnimBlockRef(CAnimManager::GetAnimationBlockIndex("gangs"));
        m_AreAnimsReferenced = 0;
    }
    if (m_PedToSignalAt) {
        CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        CEntity* t = m_PedToSignalAt;
        CVector* tp = t->m_matrix ? &t->m_matrix->pos : (CVector*)&t->m_placement;
        float dx = tp->x - pp->x;
        float dy = tp->y - pp->y;
        float angle = GetRadianAngleBetweenPoints(dx, dy, 0.0f, 0.0f);
        ped->m_fAimingRotation = LimitAngle(angle);
    }
    return m_pSubTask;
}

// 0x6896d0
CTaskGoToVehicleAndLean::CTaskGoToVehicleAndLean(CVehicle* veh, int a) {
    m_Vehicle = veh;
    m_LeanAnimDurationInMs = a;
    anim_block = 0;
    if (veh)
        veh->RegisterReference((CEntity**)&m_Vehicle);
}

// 0x689730
int CTaskGoToVehicleAndLean::GetTaskType() { return 1216; }

// 0x689740
CTaskGoToVehicleAndLean::~CTaskGoToVehicleAndLean() {
    if (anim_block) {
        int r0 = CAnimManager::GetAnimationBlockIndex("gangs");
        CAnimManager::RemoveAnimBlockRef(r0);
        anim_block = 0;
    }
    if (m_Vehicle) {
        m_Vehicle->CleanUpOldReference((CEntity**)&m_Vehicle);
        return;
    }
}

// 0x6897c0
void CTaskGoToVehicleAndLean::DoTidyUp(CPed* ped) {
    if (m_Vehicle)
        m_Vehicle->m_vehicleLowerFlagBytes[2] &= ~1;
    if (m_pSubTask)
        m_pSubTask->MakeAbortable(ped, 2, 0);
}

// 0x689870
int CTaskLeanOnVehicle::GetTaskType() { return 1217; }

// 0x6898f0
CTask* CTaskLeanOnVehicle::Clone() { return new CTaskLeanOnVehicle(m_Vehicle, m_LeanAnimDurationInMs, m_SkipLeanIn); }

// 0x689880
CTaskLeanOnVehicle::~CTaskLeanOnVehicle() {
    if (m_Vehicle) {
        m_Vehicle->CleanUpOldReference((CEntity**)&m_Vehicle);
    }
    if (field_14) {
        field_14->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        return;
    }
}

// lean against the vehicle: the lean-in anim (0x12f), the looped lean (0x130) for the timer's time, the
// lean-out (0x131); the ped ignores collisions with the vehicle meanwhile (+0x128)
// 0x68d760
bool CTaskLeanOnVehicle::ProcessPed(CPed* p) {
    CPed* ped = p;
    CVehicle* veh = m_Vehicle;
    if (!m_Vehicle)
        finished = 1;
    ped->m_ignoredCollisionEntity = (CEntity*)((intptr_t)veh);
    int animId = -1;
    if (field_14)
        animId = field_14->animId;
    if (finished) {
        ped->m_ignoredCollisionEntity = (CEntity*)(intptr_t)0;
        return true;
    }
    ped->SetMoveState(1);
    if (m_IsFinished && !GetAssociation(ped->m_rwObject, 0x131)) {
        ped->m_ignoredCollisionEntity = (CEntity*)(intptr_t)0;
        return true;
    }
    if (m_IsLeanOutRequested) {
        if (animId == 0x12f) {
            field_14->blendDelta = -8.0f;
        } else if (animId == 0x130) {
            field_14->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
            field_14 = CAnimManager::BlendAnimation(ped->m_rwObject, 0x34, 0x131, 1000.0f);
            field_14->SetFinishCallback(LeanOnVehicleAnimFinishCB, this);
            return false;
        } else if (animId == 0x131) {
            field_14->speed = 3.0f;
        }
    }
    if (!field_14) {
        bool lean = false;
        if (m_LastAnimId == -1) {
            if (!m_SkipLeanIn) {
                void* obj = ped->m_rwObject;
                field_14 = CAnimManager::BlendAnimation(obj, 0x34, 0x12f, 4.0f);
                field_14->SetFinishCallback(LeanOnVehicleAnimFinishCB, this);
                return false;
            }
            lean = true;
        } else if (m_LastAnimId == 0x12f) {
            lean = true;
        }
        if (!lean)
            return false;
        if (m_LeanAnimDurationInMs >= 0) {
            m_LeanTimer.start = gTimeMs;
            m_LeanTimer.length = m_LeanAnimDurationInMs;
            m_LeanTimer.set = true;
        }
        field_14 = CAnimManager::BlendAnimation(ped->m_rwObject, 0x34, 0x130, 1000.0f);
        field_14->SetFinishCallback(LeanOnVehicleAnimFinishCB, this);
    } else if (m_LeanTimer.set && m_LeanTimer.IsOutOfTime() && field_14->animId != 0x131) {
        field_14->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        field_14 = CAnimManager::BlendAnimation(ped->m_rwObject, 0x34, 0x131, 1000.0f);
        field_14->SetFinishCallback(LeanOnVehicleAnimFinishCB, this);
    }
    return false;
}

// 0x689a60
CTaskComplexPassObject::CTaskComplexPassObject(CPed* partner, bool b) {
    field_c = partner;
    m_isPasser = b;
    if (partner)
        field_c->RegisterReference((CEntity**)&field_c);
}

// 0x689ad0
int CTaskComplexPassObject::GetTaskType() { return 1211; }

// 0x689ae0
CTaskComplexPassObject::~CTaskComplexPassObject() {
    if (field_c) {
        field_c->CleanUpOldReference((CEntity**)&field_c);
        return;
    }
}

// 0x689b70
CTask* CTaskComplexPassObject::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    if (field_c && m_pSubTask->GetTaskType() == 0x398) {
        gIkMgr.PointArm("CTaskComplexPassObject", 0, ped, 0, -1, &m_targetPos, 0.25f, 250, 30.0f);
        return new CTaskSimpleStandStill(999999, 0, 0, 8.0f);
    }
    if (gIkMgr.HasChain(0, ped))
        gIkMgr.AbortPointArm(0, ped, 500);
    return 0;
}

// 0x689c60
CTask* CTaskComplexPassObject::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    if (field_c && !ped->IsPlayer() && !field_c->IsPlayer()) {
        m_entityToPass = (m_isPasser ? ped : field_c)->GetHeldEntity();
        if (m_entityToPass)
            m_entityToPass->RegisterReference(&m_entityToPass);
        CPed* partner = field_c;
        CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        CVector* op = partner->m_matrix ? &partner->m_matrix->pos : (CVector*)&partner->m_placement;
        float x = op->x - pp->x;
        float y = op->y - pp->y;
        float z = op->z - pp->z;
        float d2 = y * y + x * x + z * z;
        if (!(2.25f < d2)) {
            m_timer.Set(gTimeMs, 1000);
            float hx = x * 0.5;
            float hy = y * 0.5;
            float hz = z * 0.5;
            op = partner->m_matrix ? &partner->m_matrix->pos : (CVector*)&partner->m_placement;
            m_targetPos.x = op->x + hx;
            m_targetPos.y = op->y + hy;
            m_targetPos.z = op->z + hz;
            return new CTaskComplexTurnToFaceEntityOrCoord(field_c, 0.5f, 0.2f);
        }
    }
    if (gIkMgr.HasChain(0, ped))
        gIkMgr.AbortPointArm(0, ped, 500);
    return 0;
}

// 0x689e50
CTask* CTaskComplexPassObject::ControlSubTask(CPed* p) {
    CPed* ped = p;
    if (field_c) {
        if (m_timer.set && m_timer.IsOutOfTime()) {
            if (!m_isPasser && m_entityToPass) {
                CTaskSimpleHoldEntity* h = (CTaskSimpleHoldEntity*)field_c->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x133);
                if (h) {
                    CEntity* e = h->m_pEntityToHold;
                    h->DropEntity(field_c, false);
                    CVector zero;
                    zero.x = 0.0f;
                    zero.y = 0.0f;
                    zero.z = 0.0f;
                    CTask* t = new CTaskSimpleHoldEntity(e, &zero, 6, 0x10, 0xbf, 0, true);
                    (&ped->m_intelligence->m_TaskMgr)->SetTaskSecondary(t, 4);
                }
            }
        } else
            return m_pSubTask;
    }
    if (gIkMgr.HasChain(0, ped))
        gIkMgr.AbortPointArm(0, ped, 500);
    return 0;
}

// 0x689fa0
CTaskComplexGangJoinRespond::CTaskComplexGangJoinRespond(char a0) {
    m_JoinResponse = a0;
    m_AreAnimsReferenced = 0;
}

// 0x689fd0
int CTaskComplexGangJoinRespond::GetTaskType() { return 1219; }

// 0x689fe0
CTaskComplexGangJoinRespond::~CTaskComplexGangJoinRespond() {
    if (m_AreAnimsReferenced) {
        int r0 = CAnimManager::GetAnimationBlockIndex("gangs");
        CAnimManager::RemoveAnimBlockRef(r0);
        m_AreAnimsReferenced = 0;
    }
}

// 0x68a050
bool CTaskComplexGangJoinRespond::MakeAbortable(CPed* a, int b, CEvent* c) { return true; }

// 0x68a060
CTask* CTaskComplexGangJoinRespond::CreateNextSubTask(CPed* p) {
    if (m_pSubTask->GetTaskType() == 400)
        return 0;
    if (m_AreAnimsReferenced != 0) {
        if (m_JoinResponse == 1)
            return new CTaskSimpleRunAnim(0x34, 0x132, 4.0f, 0);
        return new CTaskSimpleRunAnim(0x34, 0x133, 4.0f, 0);
    }
    if (++m_NumOfAttempts > 10)
        return 0;
    return new CTaskSimpleStandStill(0xfa, 0, 0, 8.0f);
}

// 0x68a190
CTask* CTaskComplexGangJoinRespond::CreateFirstSubTask(CPed* p) {
    this->m_NumOfAttempts = 0; // +0x10: not declared in the header yet
    return new CTaskComplexTurnToFaceEntityOrCoord((CEntity*)FindPlayerPed(0), 0.5f, 0.2f);
}

#pragma auto_inline(off) // the original calls it, ours inlined it
// 0x68a340
CTaskComplexProstituteSolicit::CTaskComplexProstituteSolicit(CPed* a) {
    client = a;
    m_iLastTimeCarMoving = 0;
    m_iNextTimeToScanForPeds = 0;
    m_iSecondsCounter = 0;
    m_iShaggingFreq = 0x352;
    m_iShagTimeLeft = 0;
    m_solicitFlags = (m_solicitFlags & 0xe2c0) | 0x2c0;
    client->RegisterReference((CEntity**)&client);
}
#pragma auto_inline(on)

// 0x68a3d0
int CTaskComplexProstituteSolicit::GetTaskType() { return 1309; }


// 0x68a4a0
bool CTaskComplexProstituteSolicit::IsTaskValid(CPed* ped, CPed* other) {
    CPed* p = ped;
    CPed* b = other;
    if (FindPlayerPed(-1) != b)
        return false;
    if (b == 0)
        return false;
    if (!(other->m_nPedFlags & 0x100))
        return false;
    if (other->m_pVehicle == 0)
        return false;
    if (other->m_nThirdPedFlags & 0x40)
        return false;
    CPed* t = other->m_playerData->m_pCurrentProstitutePed;
    if (t != 0 && t != p)
        return false;
    if (other->m_pVehicle->GetVehicleAppearance() != 1)
        return false;
    if (other->m_pVehicle->IsUpsideDown())
        return false;
    if (other->m_pVehicle->IsOnItsSide())
        return false;
    CTask* ev = other->m_intelligence->GetTaskManager()->GetSimplestActiveTask();
    if (ev->GetTaskType() != 0x2c5)
        return false;
    CVehicle* c = other->m_pVehicle;
    if (c->m_driver != b)
        return false;
    CVehicle* pt = ped->m_pVehicle;
    if (pt != 0) {
        if (pt != c)
            return false;
        if ((char)pt->m_nNumPassengers != 1)
            return false;
    } else {
        if ((char)c->m_nNumPassengers != 0)
            return false;
    }
    if (c->m_nMaxPassengers < 1)
        return false;
    if ((c->m_pHandling->m_nModelFlags >> 9) & 1)
        return false;
    CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector* bp = other->m_matrix ? &other->m_matrix->pos : (CVector*)&other->m_placement;
    CVector v;
    v.x = bp->x - pp->x;
    v.y = bp->y - pp->y;
    v.z = bp->z - pp->z;
    if (!(v.MagnitudeSqr() <= 100.0))
        return false;
    if (CTheScripts::IsPlayerOnAMission())
        return false;
    if (CGameLogic::IsCoopGameGoingOn())
        return false;
    return true;
}

// the player's +0xa4 ped (via the player data): its event 0x51d (0x61d280) flagged (+0x2c |= 4, +0x2a = 0)
// 0x68a630
void CTaskComplexProstituteSolicit::GetRidOfPlayerProstitute() {
    CPed* p = FindPlayerPed(-1)->m_playerData->m_pCurrentProstitutePed;
    if (!p)
        return;
    CTaskComplexProstituteSolicit* e = (CTaskComplexProstituteSolicit*)p->m_intelligence->FindTaskInAnySlot(0x51d);
    if (!e)
        return;
    e->m_solicitFlags |= 4;
    e->m_iShagTimeLeft = 0;
}

template <> CTask* CTaskComplexSeekEntity<CEntitySeekPosCalculatorXYOffset>::CreateFirstSubTask(CPed*);

// 0x68a680 target: ?SetTrackingEntity@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorXYOffset@@@@QAEXD@Z
template <>
void CTaskComplexSeekEntity<CEntitySeekPosCalculatorXYOffset>::SetTrackingEntity(char a0) { bit3 = a0; }

// 0x68a6a0 target: ?SetMoveState@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorXYOffset@@@@QAEXH@Z
template <>
void CTaskComplexSeekEntity<CEntitySeekPosCalculatorXYOffset>::SetMoveState(int a0) { moveState = a0; }

// 0x68a6b0 target: ?SetGoToPointDistance@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorXYOffset@@@@QAEXM@Z
template <>
void CTaskComplexSeekEntity<CEntitySeekPosCalculatorXYOffset>::SetGoToPointDistance(float a0) { radius3 = a0; }

// 0x68a6c0 target: ??0?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorXYOffset@@@@QAE@PAVCEntity@@HHMMM_N1@Z

// 0x68a790 target: ?GetTaskType@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorXYOffset@@@@UAEHXZ
template <>
int CTaskComplexSeekEntity<CEntitySeekPosCalculatorXYOffset>::GetTaskType() { return 0x38b; }

// 0x68a7a0 target: ??1?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorXYOffset@@@@UAE@XZ

// abort: a non-urgent one stops the time limit; the subtask's answer restarts the retarget timer
// 0x68a800 target: ?MakeAbortable@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorXYOffset@@@@UAE_NPAVCPed@@HPAVCEvent@@@Z
template <>
bool CTaskComplexSeekEntity<CEntitySeekPosCalculatorXYOffset>::MakeAbortable(CPed* ped, int b, CEvent* c) {
    if (!b) {
        time = -1;
        limitTimer.start = gTimeMs;
        limitTimer.length = (unsigned)-1;
        limitTimer.set = true;
    }
    bool aborted = m_pSubTask->MakeAbortable(ped, b, c);
    if (aborted) {
        retargetTimer.start = gTimeMs;
        retargetTimer.length = 0;
        retargetTimer.set = true;
    }
    return aborted;
}

// 0x68a860 target: ??_G?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorXYOffset@@@@UAEPAXI@Z

// 0x68a910
CTask* CTaskComplexGangLeader::Clone() { return new CTaskComplexGangLeader(m_Gang); }

// 0x68ab70
CTask* CTaskGoToVehicleAndLean::Clone() { return new CTaskGoToVehicleAndLean(m_Vehicle, m_LeanAnimDurationInMs); }

// 0x68aaf0
CTask* CTaskComplexSignalAtPed::Clone() { return new CTaskComplexSignalAtPed(m_PedToSignalAt, 0, *(bool*)&m_PlayAnimAtEnd); }

// 0x68acf0
CTask* CTaskComplexProstituteSolicit::Clone() { return new CTaskComplexProstituteSolicit(client); }

// 0x688820
CTask* CTaskGangHasslePed::ControlSubTask(CPed* p) {
    CPed* target = reinterpret_cast<CPed*>(m_PedToHassle);
    if (!target)
        return 0;
    if (m_timer.IsOutOfTime()) {
        if (mode == 2 && m_pSubTask->GetTaskType() != 1000) {
            return new CTaskComplexKillPedOnFoot(target, -1, 0, 0, 0, 1);
        }
        if (mode != 1 && mode != 2)
            return 0;
    }
    bool wantGangAnims = IsGangAnimBlockWanted();
    if (!anim_block && wantGangAnims) {
        int index = CAnimManager::GetAnimationBlockIndex("gangs");
        if (gAnimBlocks[index].isLoaded == 1) {
            CAnimManager::AddAnimBlockRef(index);
            anim_block = 1;
        } else {
            RequestModel(index + 25575, 8);
        }
    } else if (anim_block && !wantGangAnims) {
        CAnimManager::RemoveAnimBlockRef(CAnimManager::GetAnimationBlockIndex("gangs"));
        anim_block = 0;
    }
    CPed* ped = p;
    CTaskManager* manager = ped->m_intelligence->GetTaskManager();
    if (anim_block && !ped->IsPlayingHandSignalAnim() && !manager->GetTaskSecondary(4)) {
#ifdef GTA_PORT
        // Port: the gesture / hand-signal chance was rolled every frame (docs/fps T7). Rolled on 30 fps ticks only
        // (every frame at 30 fps), -1 (no match) on the other frames.
        int roll = Port30Tick() ? RandomRange(0, 200) : -1;
#else
        int roll = RandomRange(0, 200);
#endif
        if (roll >= 51 && roll < 56) {
            CTask* animation = new CTaskSimpleRunAnim(0x34, ChooseStareGesture(ped, 0), 4.0f, 0);
            manager->SetTaskSecondary(animation, 4);
        } else if (roll == 100) {
            CTask* signal = new CTaskComplexPlayHandSignalAnim(-1, 4.0f);
            manager->SetTaskSecondary(signal, 4);
        }
    }
    if (mode == 0)
        ped->Say(0x56, 0, 1.0f, 0, 0, 0);
    else if (mode == 1 || mode == 2)
        StareAtPedSpeech_688(ped, target);
    return m_pSubTask;
}

// Inline copy of SetTargetAndRadius (0x66a600).
static inline void SetTarget_687(CTaskSimpleGoTo* go, const CVector& targetPos, float radius, bool force) {
    if (force || go->m_vecTargetPoint.x != targetPos.x || go->m_vecTargetPoint.y != targetPos.y ||
        go->m_vecTargetPoint.z != targetPos.z || go->field_18 != radius) {
        go->m_vecTargetPoint = targetPos;
        go->field_18 = radius;
        go->m_GoToFlags = (go->m_GoToFlags & 0xf0) | 0x20;
    }
}

// This call preserves ECX at 0x68c305. MSVC needs the setter body in this unit.
// 0x687a90
void CTaskSimpleGoToPointFine::SetTargetPos(CVector targetPos) {
    SetTarget_687(this, targetPos, ms_fTargetRadius, false);
}

// 0x68c200
CTask* CTaskComplexTrackEntity::ControlSubTask(CPed* ped) {
    if (!m_toTrack || (m_timer.set && m_timer.IsOutOfTime())) {
        if (m_pSubTask->MakeAbortable(ped, 1, 0))
            return 0;
        return m_pSubTask;
    }

    CalcTargetPos(ped);
    if (m_pSubTask->GetTaskType() == 0x38a) {
        if (dist_sq > m_rangeMax * m_rangeMax) return 0;
        if (dist_sq < m_rangeMin * m_rangeMin && m_pSubTask->MakeAbortable(ped, 1, 0))
            return CreateNextSubTask(ped);
    } else if (m_pSubTask->GetTaskType() == 0x39e) {
        if (dist_sq >= m_rangeMin * m_rangeMin && m_pSubTask->MakeAbortable(ped, 1, 0))
            return CreateNextSubTask(ped);
        CalcMoveRatio(ped);
        CTaskSimpleGoToPointFine* go = (CTaskSimpleGoToPointFine*)m_pSubTask;
        go->SetTargetPos(entity_pos);
        go->m_fMoveRatio = m_fMoveRatio;
    }
    return m_pSubTask;
}

// 0x68cf60
CTask* CTaskGangHasslePed::CreateNextSubTask(CPed*) {
    float random = (float)(rand() / 32767.0);
    float radius = (float)(random + random + 3.0);
    if (m_pSubTask->GetTaskType() == 1000)
        return 0;
    return new CTaskComplexSeekEntityStandard(m_PedToHassle, 999999, 1000, radius, 2.0f, 2.0f, false, true);
}

// CGeneral::GetRandomNumberInRange(int, int), inlined: the bounds are loaded before the rand() call
static inline int RandRangeInt_68d020(int lo, int hi) {
    float fraction = (float)((rand() & 0xffff) * 3.0517578125e-05);
    return lo + (int)(fraction * (hi - lo));
}
// CTaskTimer::Set, inlined
static inline void TimerSet_68d020(CTaskGangHasslePed* t, int start, int interval) {
    t->m_timer.start = start;
    t->m_timer.length = interval;
    t->m_timer.set = true;
}
// 0x68d020
CTask* CTaskGangHasslePed::CreateFirstSubTask(CPed*) {
    if (!m_PedToHassle)
        return 0;
    float random = (float)(rand() / 32767.0);
    float radius = (float)(random + random + 3.0);
    TimerSet_68d020(this, gTimeMs, RandRangeInt_68d020(minTime, maxTime));
    return new CTaskComplexSeekEntityStandard(m_PedToHassle, 999999, 1000, radius, 2.0f, 2.0f, false, true);
}

// 0x688e00
CTask* CTaskComplexStareAtPed::ControlSubTask(CPed* p) {
    CPed* ped = p;
    bool expired = false;
    if (timer.set) {
        if (timer.reset) {
            timer.start = gTimeMs;
            timer.reset = 0;
        }
        expired = timer.start + timer.length <= gTimeMs;
    }
    if (!m_animsReferenced) {
        if (IsGangAnimBlockWanted()) {
            int index = CAnimManager::GetAnimationBlockIndex("gangs");
            if (gAnimBlocks[index].isLoaded == 1) {
                CAnimManager::AddAnimBlockRef(index);
                m_animsReferenced = 1;
            } else {
                RequestModel(index + 25575, 8);
            }
        }
    } else if (!IsGangAnimBlockWanted()) {
        CAnimManager::RemoveAnimBlockRef(CAnimManager::GetAnimationBlockIndex("gangs"));
        m_animsReferenced = 0;
    }

    CPed* target = m_pPed;
    if (target && !expired) {
        StareAtPedSpeech_688(ped, target);
        // two LookAt calls in the original: the first look, then a retarget
        if (!m_lookInitialised) {
            gIkMgr.LookAt("TaskStareAtPed", ped, target, 9999999, 5, 0, true,
                                 0.15f, 500, 3, 0);
            m_lookInitialised = 1;
        } else if (gIkMgr.GetLookAtEntity(ped) != target) {
            gIkMgr.LookAt("TaskStareAtPed", ped, target, 9999999, 5, 0, true,
                                 0.15f, 500, 3, 0);
        }
        if (m_animsReferenced && m_pPed && group && group->membership.GetLeader()) {
            // GetPosition inlined for both, and the operator- written out, as in the original
            CVector* a = m_pPed->m_matrix ? &m_pPed->m_matrix->pos : (CVector*)&m_pPed->m_placement;
            CPed* leader = group->membership.GetLeader();
            CVector* b = leader->m_matrix ? &leader->m_matrix->pos : (CVector*)&leader->m_placement;
            CVector distance = CVector(a->x - b->x, a->y - b->y, a->z - b->z);
            if (distance.MagnitudeSqr() < 64.0f) {
                CTaskManager* manager = &ped->m_intelligence->m_TaskMgr;
#ifdef GTA_PORT
                // Port: per-frame gesture chance, rolled on 30 fps ticks only (docs/fps T7).
                if (!manager->GetTaskSecondary(4) && Port30Tick() && RandomRange(0, 100) == 50) {
#else
                if (!manager->GetTaskSecondary(4) && RandomRange(0, 100) == 50) {
#endif
                    CTask* gesture = new CTaskSimpleRunAnim(0x34, ChooseStareGesture(ped, 0), 4.0f, 0);
                    manager->SetTaskSecondary(gesture, 4);
                }
                return m_pSubTask;
            }
        }
    }
    if (gIkMgr.IsLooking(ped))
        gIkMgr.AbortLookAt(ped, 500);
    return 0;
}

// the gangs anims are kept loaded while wanted; a wandering leader that waited (+0x10 timer) and
// is near its point stops (500 ms) and the group's default tasks become type 5; the smoke exhale
// fx after the +0x28 timer; the slot-11 look-around; while visible, now and then a look at a
// member; with the anims and a held drink / cigarette: drinking / smoking speech, and rarely a
// pass to a free partner (CEventPassObject + task 0x689a60) or a facial anim; empty-handed now
// and then an idle anim or a hand signal in the attack slot
static inline CPedGroupMembership* Members_68a(CPedGroup* group) { return &group->membership; }

// 0x68add0
CTask* CTaskComplexGangLeader::ControlSubTask(CPed* p) {
    CPed* ped = p;
    ped->m_nThirdPedFlags &= ~0x400000u;
    if (!m_AnimsReferenced) {
        if (IsGangAnimBlockWanted()) {
            int i = CAnimManager::GetAnimationBlockIndex("gangs");
            CAnimBlock* block = &gAnimBlocks[i];
            if (block->isLoaded != 1)
                RequestModel(i + 25575, 8);
            else {
                CAnimManager::AddAnimBlockRef(i);
                m_AnimsReferenced = 1;
            }
        }
    } else if (!IsGangAnimBlockWanted()) {
        CAnimManager::RemoveAnimBlockRef(CAnimManager::GetAnimationBlockIndex("gangs"));
        m_AnimsReferenced = 0;
    }
  // Steam keeps the virtual call and the EH state for the wander allocation,
    // but compiles out the entire node check and the allocation itself.
    const bool checkNearbyNodes = false;
    if (m_pSubTask->GetTaskType() == 0xcb && checkNearbyNodes)
        return new CTaskComplexWanderGang(4, (unsigned char)RandomRange(0, 8), 5000, true, 0.05f);
    if (m_pSubTask->GetTaskType() == 0x390 && timer.set) {
        if (timer.IsOutOfTime() && ((CTaskComplexWander*)m_pSubTask)->GetDistSqOfClosestPathNodeToPed(ped) < 2.0f) {
            m_Gang->intel.SetDefaultTaskAllocatorType(5);
            return new CTaskSimpleStandStill(500, 0, 0, 8.0f);
        }
    }
    if (timer_28.set) {
        if (timer_28.IsOutOfTime()) {
            CVector off;
            off.x = 0.0f;
            off.y = 0.1f;
            off.z = 0.0f;
            if (ped->m_rwObject) {
                RwMatrix* frame = &ped->m_rwObject->parent->modelling;
                if (frame) {
                    CFxSystem* fx = gFxManager.CreateFxSystemByName("exhale", &off, frame, 0);
                    if (fx) {
                        fx->AttachToBone(ped, 5);
                        fx->PlayAndKill();
                    }
                    timer_28.set = 0;
                }
            }
        }
    }
    ScanForStuff(ped);
    if (ped->IsVisibleOnScreen()) {
#ifdef GTA_PORT
        // Port: the look-at, pass-object, held-object gesture and gesture / hand-signal chances were rolled every
        // frame (docs/fps T7). They roll on 30 fps ticks only (every frame at 30 fps); no rand() on other frames.
        if (!gIkMgr.IsLooking(ped) && Port30Tick()) {
#else
        if (!gIkMgr.IsLooking(ped)) {
#endif
            float f = (float)((rand() & 0xffff) * (1.0 / 32768.0));
            if ((int)(f * 100.0) > 0x5f) {
                float time = (float)RandomRange(3000, 5000);
                int member = RandomRange(0, 8);
                CPed* m = Members_68a(m_Gang)->GetMember(member);
                if (m && m != ped)
                    gIkMgr.LookAt("TaskGangLeader", ped, m, (int)time, 5, 0, 1, 0.15f, 500, 3, 0);
            }
        }
        if (m_AnimsReferenced && ped->m_nMoveState < 6) {
            CEntity* held = ped->GetHeldEntity();
            if (held) {
                CAnimBlendAssociation* drink = GetAssociation(ped->m_rwObject, 0x12b);
                CAnimBlendAssociation* smoke = GetAssociation(ped->m_rwObject, 0x12c);
                CAnimBlendAssociation* drinkFat = GetAssociation(ped->m_rwObject, 0x12d);
                CAnimBlendAssociation* smokeFat = GetAssociation(ped->m_rwObject, 0x12e);
                if (drink || smoke || drinkFat || smokeFat) {
                    if (gIkMgr.IsLooking(ped))
                        gIkMgr.AbortLookAt(ped, 0xfa);
                    ped->m_nThirdPedFlags |= 0x400000;

                    if (((smoke && smoke->GetAnimTime() < 0.5f) || (smokeFat && smokeFat->GetAnimTime() < 0.5f)) &&
                        !timer_28.set) {
                        timer_28.Set(gTimeMs, 2700);
                    }
                }

                if (held->m_modelIndex == gModelId_93ffb0)
                    ped->Say(0x17, 0, 0.2f, 0, 0, 0);
                else if (held->m_modelIndex == gModelId)
                    ped->Say(200, 0, 0.2f, 0, 0, 0);
                if (!ped->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x4bb)) {
#ifdef GTA_PORT
                    if (Port30Tick() && RandomRange(0, 500) == 200) {
#else
                    if (RandomRange(0, 500) == 200) {
#endif
                        if (!(drink || smoke || drinkFat || smokeFat)) {
                            CPed* partner = FindGroupChatPartner(ped, m_Gang);
                            if (partner && !partner->GetHeldEntity() && !partner->GetActiveWeapon().GetWeaponType()) {
                                if (held->m_modelIndex == gModelId_93ffb0)
                                    partner->Say(0x18, 0, 1.0f, 0, 0, 0);
                                else if (held->m_modelIndex == gModelId)
                                    partner->Say(0xc9, 0, 1.0f, 0, 0, 0);
                                CEventPassObject ev(ped, false);
                                partner->GetIntelligence()->AddEvent(&ev, 0);
                                return new CTaskComplexPassObject(partner, true);
                            }
                        }
#ifdef GTA_PORT
                    } else if (Port30Tick() && RandomRange(0, 100) == 0x32) {
#else
                    } else if (RandomRange(0, 100) == 0x32) {
#endif
                        CTask* f = ped->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x133);
                        if (f)
                            ((CTaskSimpleHoldEntity*)f)->PlayAnim(ChooseStareGesture(ped, held), 0x34);
                    }
                }
            } else if (!ped->IsPlayingHandSignalAnim() &&
                       !ped->GetIntelligence()->GetTaskManager()->GetTaskSecondary(4)) {
#ifdef GTA_PORT
                int r = Port30Tick() ? RandomRange(0, 500) : -1; // -1: no match on non-tick frames
#else
                int r = RandomRange(0, 500);
#endif
                if (r > 50 && r < 56)
                    ped->GetIntelligence()->GetTaskManager()->SetTaskSecondary(
                        new CTaskSimpleRunAnim(0x34, ChooseStareGesture(ped, 0), 4.0f, 0), 4);
                else if (r == 100)
                    ped->GetIntelligence()->GetTaskManager()->SetTaskSecondary(
                        new CTaskComplexPlayHandSignalAnim(-1, 4.0f), 4);
            }
        }
    }
    return m_pSubTask;
}

// 0x68d120 target: ??_GCTaskComplexStareAtPed@@UAEPAXI@Z

// 0x68d1b0 target: ??_GCTaskSimpleDoHandSignal@@UAEPAXI@Z

// 0x68d1e0 target: ??_GCTaskComplexSignalAtPed@@UAEPAXI@Z

// 0x68d270 target: ??_GCTaskGoToVehicleAndLean@@UAEPAXI@Z

// 0x68d300
bool CTaskGoToVehicleAndLean::MakeAbortable(CPed* ped, int prio, CEvent* ev) {
    if (prio == 2) {
        m_pSubTask->MakeAbortable(ped, 2, ev);
        DoTidyUp(ped);
        return true;
    }
    if (m_pSubTask->MakeAbortable(ped, prio, ev)) {
        DoTidyUp(ped);
        return true;
    }
    return false;
}

// Shared by the drafts 0x68d3a0, 0x68f7d0 and 0x68fc60 (draft pass, callee shapes are guesses).
// GetTaskType: the value the original compares with event ids.
static int SlotCall4_688(CTask* obj) {
    return obj->GetTaskType();
}

// 0x68d3a0
CTask* CTaskGoToVehicleAndLean::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    if (m_Vehicle == 0) {
        if (m_pSubTask) m_pSubTask->MakeAbortable(ped, 2, 0);
        return 0;
    }
    int id = SlotCall4_688(m_pSubTask);
    if (id == 0x387) {
        CMatrix* d = ((CEntity*)m_Vehicle)->m_matrix;
        float x = d->right.x, y = d->right.y;
        if (field_15 == 0) {
            x = -x;
            y = -y;
        }
        float ang = GetRadianAngleBetweenPoints(x, y, 0, 0);
        LimitAngle(ang);
        return new CTaskSimpleAchieveHeading(ang, 0.5f, 0.2f);
    }
    if (id != 0x386 && SlotCall4_688(m_pSubTask) != 0xcb) {
        DoTidyUp(ped);
        return 0;
    }
    if (anim_block == 0) {
        return new CTaskSimpleStandStill(500, 0, 0, 8.0f);
    }
    return new CTaskLeanOnVehicle(m_Vehicle, m_LeanAnimDurationInMs, 0);
}

// 0x68d5b0
CVector CTaskGoToVehicleAndLean::CalcTargetPos(CPed* p) {
    CPed* ped = p;
    CEntity* veh = (CEntity*)m_Vehicle;
    CColModel* box = gModelInfos[veh->m_modelIndex]->m_pColModel;
    float bmin[3], bmax[3];
    bmin[0] = box->m_vecMin.x;
    bmin[1] = box->m_vecMin.y;
    bmin[2] = box->m_vecMin.z;
    bmax[0] = box->m_vecMax.x;
    bmax[1] = box->m_vecMax.y;
    bmax[2] = box->m_vecMax.z;
    CVector off;
    off.x = 0.0f;
    off.y = 0.0f;
    off.z = 0.0f;
    CVector* vp = veh->m_matrix ? &veh->m_matrix->pos : (CVector*)&veh->m_placement;
    CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector d;
    d.x = pp->x - vp->x;
    d.y = pp->y - vp->y;
    d.z = pp->z - vp->z;
    CVector r;
    if (veh->m_matrix) {
        r = veh->m_matrix->right;
    } else {
        r.x = cosf(veh->m_placement.heading);
        r.y = sinf(veh->m_placement.heading);
        r.z = 0.0f;
    }
    float dot = r.y * d.y + r.x * d.x + r.z * d.z;
    if (dot > 0.0f) {
        field_15 = 1;
        off.x = bmax[0] + 0.5;
    } else {
        field_15 = 0;
        off.x = bmin[0] - 0.5;
    }
    CVector out;
    MultiplyMatrixWithVector(&out, (CMatrix*)veh->m_matrix, &off);
    return out;
}

// 0x68d8f0 target: ??_GCTaskComplexPassObject@@UAEPAXI@Z

// the subtask of a type: stand still (0xcb), pause (0xdb), a look-at-and-stand sequence (0xf4),
// leave car (0x2c0), go to the entity's point (0x387 / 0x38a), look at it (0x398)
// 0x68da50
CEntitySeekPosCalculatorXYOffset& CEntitySeekPosCalculatorXYOffset::CopyOffset(const CEntitySeekPosCalculatorXYOffset& other) {
    offset = other.offset;
    return *this;
}

// 0x68da70 target: ?Clone@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorXYOffset@@@@UAEPAVCTask@@XZ
template <>
CTask* CTaskComplexSeekEntity<CEntitySeekPosCalculatorXYOffset>::Clone() {
    CTaskComplexSeekEntityXYOffset* t = new CTaskComplexSeekEntityXYOffset(entity, time, retargetTime, radius, radius2, field_24, bit0, true);
    t->calc.offset = calc.offset;
    t->moveState = moveState;
    t->bit3 = bit3;
    t->radius3 = radius3;
    t->moveState = moveState;
    return t;
}

// CreateSubTask inlines the Timed ctor (the original calls base ctor 0x65fb50 with (veh, 0, 0), then
// stores the Timed vtable and the fields); this unit defines it inline so the base call is emitted here.
inline CTaskSimpleCarDriveTimed::CTaskSimpleCarDriveTimed(CVehicle* veh, int time)
    : CTaskSimpleCarDrive(veh, 0, 0), duration(time) {}

// 0x68db20 target: ?CreateSubTask@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorXYOffset@@@@QAEPAVCTask@@HPAVCPed@@@Z
template CTask* CTaskComplexSeekEntity<CEntitySeekPosCalculatorXYOffset>::CreateSubTask(int, CPed*);

// 0x68e030
CTask* CTaskGoToVehicleAndLean::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    if (m_Vehicle && !(m_Vehicle->m_vehicleLowerFlagBytes[2] & 1)) {
        m_Vehicle->m_vehicleLowerFlagBytes[2] |= 1;
        lean_pos = CalcTargetPos(ped);
        CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        if ((lean_pos - *pp).MagnitudeSqr() < 1.0f)
            return 0;
        return new CTaskComplexGoToPointAndStandStill(4, &lean_pos, 0.05f, 2.0f, 0, 1);
    }
    if (m_Vehicle)
        m_Vehicle->m_vehicleLowerFlagBytes[2] &= ~1;
    if (m_pSubTask)
        m_pSubTask->MakeAbortable(ped, 2, 0);
    return 0;
}

// 0x68e170
CTask* CTaskGoToVehicleAndLean::ControlSubTask(CPed* p) {
    CPed* ped = p;
    CPhysical* veh = (CPhysical*)m_Vehicle;
    if (!veh) {
        if (m_pSubTask)
            m_pSubTask->MakeAbortable(ped, 2, 0);
        return 0;
    }
    if (ped->m_intelligence->m_AnotherStaticCounter > CPedIntelligence::ms_iStaticCounterStuckCount) {
        ((CVehicle*)veh)->m_vehicleLowerFlagBytes[2] &= ~1;
        if (m_pSubTask)
            m_pSubTask->MakeAbortable(ped, 2, 0);
        return 0;
    }
    CVector* vp = veh->m_matrix ? &veh->m_matrix->pos : (CVector*)&veh->m_placement;
    CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    {
        CVector rel;
        rel.x = pp->x - vp->x;
        rel.y = pp->y - vp->y;
        rel.z = pp->z - vp->z;
        CVector* s = &veh->GetSpeedAtPoint(rel);
        if (m_Vehicle->m_driver || sqrtf(s->y * s->y + s->x * s->x + s->z * s->z) > 0.01f) {
            if (m_pSubTask->MakeAbortable(ped, 1, 0)) {
                DoTidyUp(ped);
                return 0;
            }
        }
    }
    CVector lp = CalcTargetPos(ped);
    CVector d;
    d.x = lp.x - lean_pos.x;
    d.y = lp.y - lean_pos.y;
    d.z = lp.z - lean_pos.z;
    float d2 = d.y * d.y + d.x * d.x + d.z * d.z;
    if (d2 > 0.1f * 0.1f && m_pSubTask->MakeAbortable(ped, 1, 0)) {
        DoTidyUp(ped);
        return 0;
    }
    if (!anim_block) {
        if (IsGangAnimBlockWanted()) {
            int i = CAnimManager::GetAnimationBlockIndex("gangs");
            if (gAnimBlocks[i].isLoaded != 1) {
                RequestAnim(i, 8);
                return m_pSubTask;
            }
            CAnimManager::AddAnimBlockRef(i);
            anim_block = 1;
            return m_pSubTask;
        }
    } else if (!IsGangAnimBlockWanted()) {
        CAnimManager::RemoveAnimBlockRef(CAnimManager::GetAnimationBlockIndex("gangs"));
        anim_block = 0;
    }
    return m_pSubTask;
}

// 0x68e380 target: ?SetEntitySeekPosCalculator@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorXYOffset@@@@QAEXPAVCEntitySeekPosCalculatorXYOffset@@@Z
template <>
void CTaskComplexSeekEntity<CEntitySeekPosCalculatorXYOffset>::SetEntitySeekPosCalculator(CEntitySeekPosCalculatorXYOffset* p0) { calc.offset = p0->offset; }

// the next subtask after the current one ends
// 0x68e3a0 target: ?CreateNextSubTask@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorXYOffset@@@@UAEPAVCTask@@PAVCPed@@@Z
template <>
CTask* CTaskComplexSeekEntity<CEntitySeekPosCalculatorXYOffset>::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    if (!entity)
        return 0;
    switch (m_pSubTask->GetTaskType()) {
        case 0xf4:
            return 0;
        case 0xcb:
            if (ped->m_attachedTo) {
                return new CTaskSimpleStandStill(2000, 0, 0, 8.0f);
            }
            return CreateFirstSubTask(ped);
        case 0xdb: {
            CTaskSimpleStandStill still(-1, 0, 0, 8.0f);
            still.ProcessPed(ped);
            return 0;
        }
        case 0x2c0:
            if (ped->m_nPedFlags & 0x100)
                return 0;
            return CreateSubTask(0x2cf, ped);
        case 0x2cf:
            return CreateFirstSubTask(ped);
        case 0x387:
        case 0x38a: {
            CVector pt;
            calc.Compute(ped, entity, &pt);
            CVector* q = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
            float dx = q->x - pt.x;
            float dy = q->y - pt.y;
            float d2 = dy * dy + dx * dx + 0.0f;
            float r2 = radius * radius;
            if (!(r2 < d2)) {
                if (bit1) {
                    bit2 = true;
                    return new CTaskComplexTurnToFaceEntityOrCoord(entity, 0.5f, 0.2f);
                }
                bit2 = true;
                return 0;
            }
            if (radius3 != 0.0f) {
                if (!(radius3 * radius3 < d2)) {
                    calc.Compute(ped, entity, &pt);
                    CTaskComplexGoToPointAndStandStill* t = new CTaskComplexGoToPointAndStandStill(moveState, &pt, radius, radius2, 0, 0);
                    t->m_bTrackingEntity = bit3;
                    return t;
                }
                // the far case repeats the last return (two FollowNodeRoute sites, as in CreateFirstSubTask)
                calc.Compute(ped, entity, &pt);
                return new CTaskComplexFollowNodeRoute(moveState, &pt, radius, radius2, field_24, 0, -1, 1);
            }
            calc.Compute(ped, entity, &pt);
            return new CTaskComplexFollowNodeRoute(moveState, &pt, radius, radius2, field_24, 0, -1, 1);
        }
    }
    return 0;
}

// the first subtask: pause without an entity, leave the car, stand when near (radius), else go
// to its point (stand still within radius3, any means beyond or without radius3)
// 0x68e7a0 target: ?CreateFirstSubTask@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorXYOffset@@@@UAEPAVCTask@@PAVCPed@@@Z
template <>
CTask* CTaskComplexSeekEntity<CEntitySeekPosCalculatorXYOffset>::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    retargetTimer.start = gTimeMs;
    retargetTimer.length = retargetTime;
    retargetTimer.set = true;
    if (time != -1) {
        limitTimer.start = gTimeMs;
        limitTimer.length = time;
        limitTimer.set = true;
    }
    if (!entity) {
        return new CTaskSimpleTired(1000);
    }
    if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle) {
        return new CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, 1, 0);
    }
    CVector pt;
    calc.Compute(ped, entity, &pt);
    CVector* q = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    float dx = q->x - pt.x;
    float dy = q->y - pt.y;
    float d2 = dx * dx + dy * dy + 0.0f;
    if (d2 < radius * radius) {
        bit2 = true;
        ped->SetMoveState(1);
        return CreateSubTask(0xf4, ped);
    }
    if (radius3 != 0.0f) {
        // its own vector: the original's far / near sites use one slot (-0x18) and the last return another (-0x30)
        CVector nearPt;
        if (d2 <= radius3 * radius3) {
            calc.Compute(ped, entity, &nearPt);
            CTaskComplexGoToPointAndStandStill* t = new CTaskComplexGoToPointAndStandStill(moveState, &nearPt, radius, radius2, 0, 0);
            t->m_bTrackingEntity = bit3;
            return t;
        }
        // the far case writes the same return again (two FollowNodeRoute sites: 0x68e95d and 0x68ea5b)
        calc.Compute(ped, entity, &nearPt);
        return new CTaskComplexFollowNodeRoute(moveState, &nearPt, radius, radius2, field_24, 0, -1, 1);
    }
    CVector farPt;
    calc.Compute(ped, entity, &farPt);
    return new CTaskComplexFollowNodeRoute(moveState, &farPt, radius, radius2, field_24, 0, -1, 1);
}

#include "tasks/TaskComplexSeekEntityControl.h"

// 0x68eae0 target: ?ControlSubTask@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorXYOffset@@@@UAEPAVCTask@@PAVCPed@@@Z
template CTask* CTaskComplexSeekEntity<CEntitySeekPosCalculatorXYOffset>::ControlSubTask(CPed*);

// ---- 0x68f230 CTaskComplexGangFollower::CreateNextSubTask (next subtask)
// no leader: none; a leaving member (bit 1) at task 0x4ba leaves the group and wanders (slot 4);
// too long out of range (+0x274 > 30) or the leader at walk (0x38b while its state < 4): stand
// (the player leader gets speech 0x5a); after a stand / 0x1aa: a signal at the leader (bit 1), a
// look at a member (1 in 30) or a pause; drive (0x2c5): the first subtask again; bit 2: seek the
// leader at the offset; else stand
// 0x68f230
CTask* CTaskComplexGangFollower::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    if (!field_10) {
        ped->m_nFourthPedFlags &= ~0x10000u;
        return 0;
    }
    bool far = ped->m_intelligence->m_AnotherStaticCounter > CPedIntelligence::ms_iStaticCounterStuckCount;
    if (bit1 && m_pSubTask->GetTaskType() == 0x4ba) {
        field_c->membership.RemoveMemberPed(ped);
        CTask* t = new CTaskComplexWanderGang(4, (unsigned char)RandomRange(0, 8), 30000, true, 0.5f);
        (&ped->m_intelligence->m_TaskMgr)->SetTask(t, 4, 0);
        ped->m_nFourthPedFlags &= ~0x10000u;
        return 0;
    }
    if (far || (m_pSubTask->GetTaskType() == 0x38b && field_10->m_nMoveState < 4)) {
        if (field_10 && field_10->IsPlayer())
            ped->Say(0x5a, 0, 0.3f, 0, 0, 0);
        return new CTaskSimpleStandStill(500, 0, 0, 8.0f);
    }
    if (m_pSubTask->GetTaskType() == 0xcb || m_pSubTask->GetTaskType() == 0x1aa) {
        if (bit1)
            return new CTaskComplexSignalAtPed(field_10, -1, 0);
        if (RandomRange(0, 0x1e) == 0x14) {
            CPed* o = field_c->membership.GetMember(RandomRange(0, field_c->membership.CountMembers()));
            if (o == ped)
                o = field_c->membership.GetLeader();
            if (o)
                return new CTaskComplexTurnToFaceEntityOrCoord(o, 0.5f, 0.2f);
        }
        return new CTaskSimplePause(0x32);
    }
    if (m_pSubTask->GetTaskType() == 0x2c5)
        return CreateFirstSubTask(ped);
    if (bit2) {
        CTaskComplexSeekEntityXYOffset* t = new CTaskComplexSeekEntityXYOffset((CEntity*)field_10, 50000, 1000, 0.5f, 5.0f, 2.0f, 0, 0);
        CEntitySeekPosCalculatorXYOffset calculator(field_20);
        t->calc = calculator;
        t->bit3 = true;
        t->moveState = 7;
        return t;
    }
    return new CTaskSimpleStandStill(500, 0, 0, 8.0f);
}

// the first subtask: none without a leader; drive along in the leader's car, leave another car,
// seek the leader (when far, see +0x274) or stand still
// 0x68f5e0
CTask* CTaskComplexGangFollower::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    if (!field_10) {
        ped->m_nFourthPedFlags &= ~0x10000;
        return 0;
    }
    bool inCar = (ped->m_nPedFlags >> 8) & 1;
    if (inCar && ped->m_pVehicle && ((intptr_t)field_10->m_pVehicle) == ((intptr_t)ped->m_pVehicle)) {
        return new CTaskSimpleCarDrive(ped->m_pVehicle, 0, 0);
    }
    if (inCar && ped->m_pVehicle) {
        return new CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, 1, 0);
    }
    if (bit2 && ped->m_intelligence->m_AnotherStaticCounter <= CPedIntelligence::ms_iStaticCounterStuckCount) {
        CTaskComplexSeekEntityXYOffset* t = new CTaskComplexSeekEntityXYOffset((CEntity*)field_10, 50000, 1000, 0.5f, 5.0f, 2.0f, 0, 1);
        CEntitySeekPosCalculatorXYOffset calculator(field_20);
        t->calc = calculator;
        t->bit3 = true;
        t->moveState = 7;
        return t;
    }
    return new CTaskSimpleStandStill(500, 0, 0, 8.0f);
}


// 0x68cdc0
void CTaskGangHassleVehicle::CalcTargetOffset() {
    float fVar2;
    float fVar3;
    int iVar4;

    this->tracked_offset.z = 0.0f;
    this->tracked_offset.y = 0.0f;
    this->tracked_offset.x = 0.0f;
    CVector colMin = gModelInfos[this->m_Vehicle->m_modelIndex]->m_pColModel->m_vecMin;
    CVector colMax = gModelInfos[this->m_Vehicle->m_modelIndex]->m_pColModel->m_vecMax;
    fVar2 = colMin.y;
    fVar3 = colMax.y;
    iVar4 = this->m_nHasslePosId;
    if (iVar4 == 0) {
        this->tracked_offset.x = (colMin.x - this->m_fOffsetX) + 0.0;
        this->tracked_offset.y = fVar3 * (float)0.5 + 0.0;
        return;
    }
    if (iVar4 == 1) {
        this->tracked_offset.x = this->m_fOffsetX + colMax.x + 0.0;
        this->tracked_offset.y = fVar3 * (float)0.5 + 0.0;
        return;
    }
    if (iVar4 == 2) {
        this->tracked_offset.x = (colMin.x - this->m_fOffsetX) + 0.0;
        this->tracked_offset.y = fVar2 * (float)0.5 + 0.0;
        return;
    }
    if (iVar4 == 3) {
        this->tracked_offset.x = this->m_fOffsetX + colMax.x + 0.0;
        this->tracked_offset.y = fVar2 * (float)0.5 + 0.0;
        return;
    }
    if (iVar4 == 4) {
        this->tracked_offset.y = (fVar2 - this->m_fOffsetX) + (float)0.0;
        return;
    }
    if (iVar4 == 5) {
        this->tracked_offset.y = this->m_fOffsetX + fVar3 + (float)0.0;
    }
    return;
}

// the dtor of CTaskComplexProstituteSolicit (its deleting dtor is generated)
// 0x68a3e0
CTaskComplexProstituteSolicit::~CTaskComplexProstituteSolicit() {
    CPed* iVar1;
    CPlayerPed* uVar2;
    CPed** puVar3;

    uVar2 = FindPlayerPed((int)0xffffffff);
    if (uVar2 != 0) {
        iVar1 = uVar2->m_playerData->m_pCurrentProstitutePed;
        puVar3 = &uVar2->m_playerData->m_pCurrentProstitutePed;
        if (iVar1 != 0) {
            ((CEntity*)iVar1)->CleanUpOldReference((CEntity**)puVar3);
            *puVar3 = 0;
        }
        if ((this->m_solicitFlags & 0x100) != 0) {
            this->m_solicitFlags = this->m_solicitFlags & 0xfeff;
        }
    }
}

// 0x68da20 target: ??_GCTaskComplexProstituteSolicit@@UAEPAXI@Z

// 0x68c190 is the deleting dtor of CTaskComplexTrackEntity (generated; annotated in TaskComplexTrackEntity.cpp)

// 0x68a220
CTask* CTaskComplexGangJoinRespond::ControlSubTask(CPed* p_param_2) {
    CPed* param_2 = p_param_2;
    bool bVar1;
    CPlayerPed* pvVar2;
    float* pfVar3;
    int iVar4;
    float* pfVar5;
    long double fVar6;
    CVector local_10;

    pfVar5 = &param_2->m_matrix->pos.x;
    if ((intptr_t)param_2->m_matrix == 0) {
        pfVar5 = &param_2->m_placement.x;
    }
    pvVar2 = FindPlayerPed((-1));
    if (pvVar2->m_matrix) {
        pfVar3 = &pvVar2->m_matrix->pos.x;
    } else {
        pfVar3 = &pvVar2->m_placement.x;
    }
    local_10.x = *pfVar3 - *pfVar5;
    local_10.y = pfVar3[1] - pfVar5[1];
    local_10.z = 0;
    local_10.Normalise();
    fVar6 = (long double)GetRadianAngleBetweenPoints(local_10.x, local_10.y, (float)0, (float)0);
    fVar6 = (long double)LimitAngle(((float)fVar6));
    param_2->m_fAimingRotation = (float)fVar6;
    if (this->m_AreAnimsReferenced == '\0') {
        bVar1 = IsGangAnimBlockWanted();
        if (bVar1) {
            iVar4 = CAnimManager::GetAnimationBlockIndex("gangs");
            if (gAnimBlocks[iVar4].isLoaded != '\x01') {
                RequestModel((iVar4 + 25575), 8);
                return this->m_pSubTask;
            }
            CAnimManager::AddAnimBlockRef(iVar4);
            this->m_AreAnimsReferenced = 1;
            return this->m_pSubTask;
        }
    } else {
        bVar1 = IsGangAnimBlockWanted();
        if (!bVar1) {
            iVar4 = CAnimManager::GetAnimationBlockIndex("gangs");
            CAnimManager::RemoveAnimBlockRef(iVar4);
            this->m_AreAnimsReferenced = 0;
        }
    }
    return this->m_pSubTask;
}


// 0x6899b0
bool CTaskLeanOnVehicle::MakeAbortable(CPed* p_param_2, int param_3, CEvent* unused0) {
    CPed* param_2 = p_param_2;
    if (param_3 == 2) {
        if (this->field_14 != 0) {
            this->field_14->blendDelta = -1e+03f;
            this->field_14->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
            this->field_14 = 0;
        }
        this->finished = 1;
        param_2->m_ignoredCollisionEntity = 0;
        return 1;
    }
    this->m_IsLeanOutRequested = 1;
    return 0;
}


// (not inlined into ControlSubTask: the original calls it; probably a unit boundary)
#pragma auto_inline(off)
// Draft: event 0x38b builds the seek task from the matrix and bone positions, 0x398 a look-at, 0x2d5/0xcb/700/0x2c0 the
// other task ctors. The unchecked write into the seek task after a failed allocation is the original's (sic).
// 0x68f7d0
CTask* CTaskComplexProstituteSolicit::CreateSubTask(int param_2, CPed* param_3) {
    CTaskComplexSeekEntityXYOffset* iVar1 = 0;
    if (param_2 > 0x2d5) {
        if (param_2 == 0x38b) {
            CEntity* obj = this->client->m_pVehicle;
            CMatrix m;
            CVector a, b, t, out;
            InvertMatrix(obj->m_matrix, &m);
            CCarEnterExit::GetPositionToOpenCarDoor(&a, (CVehicle*)obj, 10);
            CCarEnterExit::GetPositionToOpenCarDoor(&b, (CVehicle*)obj, 8);
            CMatrixLink* tgt = param_3->m_matrix;
            float* tp = tgt == 0 ? &param_3->m_placement.x : &tgt->pos.x;
            float dbx = tp[0] - b.x, dby = tp[1] - b.y, dbz = tp[2] - b.z;
            float dax = tp[0] - a.x, day = tp[1] - a.y, daz = tp[2] - a.z;
            CVector pos;
            if (dbx * dbx + dby * dby + dbz * dbz <= dax * dax + day * day + daz * daz)
                pos = *MultiplyMatrixWithVector(&out, &m, &b);
            else
                pos = *MultiplyMatrixWithVector(&out, &m, &a);
            CTaskComplexSeekEntityXYOffset* seek =
                new CTaskComplexSeekEntityXYOffset((CEntity*)(intptr_t)obj, 50000, 1000, 1.0f, 2.0f, 2.0f, 0, 0);
            seek->calc.offset = pos; // sic: unchecked when the allocation failed
            // m's dtor (0x5b1130) runs at scope exit
            iVar1 = seek;
        } else if (param_2 == 0x398) {
            return new CTaskComplexTurnToFaceEntityOrCoord(this->client, 0.5f, 0.2f);
        }
        return iVar1;
    }
    if (param_2 == 0x2d5) {
        this->m_solicitFlags = (this->m_solicitFlags & 0xfffd) | 1;
        return new CTaskComplexCarDrive(this->client->m_pVehicle);
    }
    if (param_2 == 0xcb) {
        return new CTaskSimpleStandStill(5000, 0, 0, 8.0f);
    }
    if (param_2 == 700) {
        return new CTaskComplexEnterCarAsPassenger(this->client->m_pVehicle, 8, false);
    }
    if (param_2 != 0x2c0) return 0;
    return new CTaskComplexLeaveCar(this->client->m_pVehicle, 0, 0, 1, 0);
}
#pragma auto_inline(on)

// 0x68fb70
// Partial reconstruction. Unwritten call paths stop at their original addresses.
CTask* CTaskComplexProstituteSolicit::CreateFirstSubTask(CPed* p_param_2) {
    CPed* param_2 = p_param_2;
    CVehicle* iVar1;
    CMatrixLink* iVar2;
    CPlayerPedData* pdata;
    float* puVar4;

    if (!CTaskComplexProstituteSolicit::IsTaskValid(param_2, this->client)) {
        this->m_solicitFlags = this->m_solicitFlags | 4;
        return (CTask*)(intptr_t)0;
    }
    iVar1 = this->client->m_pVehicle;
    iVar2 = iVar1->m_matrix;
    if (iVar2 != 0) {
        puVar4 = &iVar2->pos.x;
    } else {
        puVar4 = &iVar1->m_placement.x;
    }
    m_InitialVehiclePos = *(CVector*)puVar4;
    this->client->m_playerData->m_pCurrentProstitutePed = param_2;
    pdata = FindPlayerPed((-1))->m_playerData;
    ((CEntity*)pdata->m_pCurrentProstitutePed)->RegisterReference((CEntity**)&pdata->m_pCurrentProstitutePed);
    if (this->client->m_playerData->m_pLastProstituteShagged != param_2) {
        if (this->client->m_playerData->m_pLastProstituteShagged != 0) {
            ((CEntity*)this->client->m_playerData->m_pLastProstituteShagged)->CleanUpOldReference((CEntity**)&this->client->m_playerData->m_pLastProstituteShagged);
        }
        this->client->m_playerData->m_pLastProstituteShagged = param_2;
        ((CEntity*)this->client->m_playerData->m_pLastProstituteShagged)->RegisterReference((CEntity**)&this->client->m_playerData->m_pLastProstituteShagged);
    }
    return this->CreateSubTask(0x38b, param_2);
}

// 0x68fc60
// Draft: a dispatch on slot 4 of the sub task (event ids 0x2d5, 0xcb, 700, 0x2c0, 0x38b, 0x398). Callee shapes guessed;
// the bulk-call `this` for 0x68f7d0 is assumed to be the view itself (Ghidra shows it as an argument).
CTask* CTaskComplexProstituteSolicit::CreateNextSubTask(CPed* p_param_2) {
    CPed* param_2 = p_param_2;
    if (this->client == 0) return (CTask*)(intptr_t)0;
    if ((char)CTaskComplexProstituteSolicit::IsTaskValid((CPed*)(intptr_t)param_2, this->client) == 0) this->m_solicitFlags |= 4;
    int id = SlotCall4_688(this->m_pSubTask);
    if (id < 0x2d6) {
        if (id != 0x2d5) {
            if (id == 0xcb) {
                if (this->m_solicitFlags & 0x400) {
                    if (gCheatActive[90] == 0) {
                        if (FindPlayerPed(-1)->GetPlayerInfoForThisPlayerPed()->m_nMoney < 0x14) {
                            ClearPrints(0);
                            PrintMessageNow(gText.Get("PROS_06"), 2000, 1, 1);
                            PrintMessageNow(gText.Get("PROS_09"), 3000, 1, 1);
                            return (CTask*)(intptr_t)0;
                        }
                    }
                    return new CTaskComplexEnterCarAsPassenger(this->client->m_pVehicle, 8, false);
                }
            } else {
                if (id == 700) {
                    ((CPed*)(intptr_t)param_2)->Say(0xc5, 0, 1.0f, 0, 0, 0);
                    CVehicle* obj = this->client->m_pVehicle;
                    CMatrixLink* b = obj->m_matrix;
                    float* pu = b == 0 ? &obj->m_placement.x : &b->pos.x;
                    m_InitialVehiclePos.x = pu[0];
                    m_InitialVehiclePos.y = pu[1];
                    m_InitialVehiclePos.z = pu[2];
                    return this->CreateSubTask(0x2d5, param_2);
                }
                if (id != 0x2c0) return (CTask*)(intptr_t)0;
                gIkMgr.LookAt("TaskProzzy", param_2, this->client, 2500, -1, 0, 0,
                                     0.25f, 500, 3, 0);
            }
            return (CTask*)(intptr_t)0;
        }
        return new CTaskComplexLeaveCar(this->client->m_pVehicle, 0, 0, 1, 0);
    }
    if (id == 0x38b) {
        gIkMgr.LookAt("TaskProzzy", param_2, this->client, 5000, -1, 0, 0,
                             0.25f, 500, 3, 0);
        return new CTaskComplexTurnToFaceEntityOrCoord(this->client, 0.5f, 0.2f);
    }
    if (id != 0x398) return (CTask*)(intptr_t)0;
    ((CPed*)(intptr_t)param_2)->Say(0xc0, 0, 1.0f, 0, 0, 0);
    PrintMessageNow(gText.Get("PROS_04"), 5000, 1, 1);
    return new CTaskSimpleStandStill(5000, 0, 0, 8.0f);
}

// 0x68ff70
CTask* CTaskComplexProstituteSolicit::ControlSubTask(CPed* pPed) {
    if (m_bHavingSex && !m_bSexCamModeEnabled)
        m_bSexCamModeEnabled = true;
    else if (!m_bHavingSex && m_bSexCamModeEnabled)
        m_bSexCamModeEnabled = false;

    int iNewSubTaskType = 200;

    if (IsTaskValid(pPed, client) == false) {
        m_bSexCamModeEnabled = false;
        m_bHadEnough = true;
    }

#ifdef GTA_PORT
    // Port: the frame's ms truncated from gTimeStep (docs/fps T20): above 30 fps the gTimeMs delta.
    int iTimeDeltaInMs = PortK() == 1.0f ? (int)((float)(gTimeStep / 50.0f) * 1000.0f) : (int)(gTimeMs - gPrevTimeInMs);
#else
    int iTimeDeltaInMs = (int)((float)(gTimeStep / 50.0f) * 1000.0f);
#endif

    if (m_bHadEnough) {
        if (m_iShagTimeLeft) {
            m_iShagTimeLeft -= iTimeDeltaInMs;
            if (m_iShagTimeLeft > 0)
                return m_pSubTask;

            SetCJMood(9, 120000, -1, -1, -1);

            client->Say(0xb, 0, 1.0f, false, false, false);

            m_iShagTimeLeft = 0;
        } else if (m_pSubTask->GetTaskType() != 0x2c0)
            iNewSubTaskType = 0x2c0;
    } else if (m_pSubTask->GetTaskType() == 0xcb) {
        if (gPads[0].ConversationYesJustDown()) {
            m_bAgreedToSex = true;
            if (client)
                client->Say(0xc4, 0, 1.0f, false, false, false);
            return CreateNextSubTask(pPed);
        } else if (gPads[0].ConversationNoJustDown()) {
            if (client)
                client->Say(0xc3, 0, 1.0f, false, false, false);
            m_bHadEnough = true;
        }
    } else if (m_pSubTask->GetTaskType() == 0x38b || m_pSubTask->GetTaskType() == 0x2bc) {
        CVector vDiff = *PLACEABLE_POS(client->m_pVehicle) - m_InitialVehiclePos;
        float fDistSqr = vDiff.MagnitudeSqr();
        if (fDistSqr > 16.0f)
            m_bHadEnough = true;
    } else if (m_pSubTask->GetTaskType() == 0x2d5) {
        unsigned iTimeInMs = gTimeMs;

        if (gCamera.m_nWhoIsInControlOfTheCamera == 1) {
            m_iLastTimeCarMoving = iTimeInMs;
            m_bWaitAfterEnteringCar = true;
            m_bSexCamModeEnabled = false;
            m_bNoMoreHealth = true;
            m_iShagTimeLeft = 8000;

            return m_pSubTask;
        }

        CVector vSpeedPerSec = client->m_pVehicle->m_vecMoveSpeed * 50.0f;
        float fVelSqr = vSpeedPerSec.MagnitudeSqr();
        bool bCarIsStopped = fVelSqr < 0.5625f; // 0.75 m/s squared

        if (!bCarIsStopped || m_bWaitAfterEnteringCar) {
            m_iLastTimeCarMoving = iTimeInMs;
            m_bWaitAfterEnteringCar = false;
        }

        CWanted* pWanted = FindPlayerWanted(-1);

        if (iTimeInMs > m_iNextTimeToScanForPeds) {
            m_bPedsNearby = false;
            m_bPedsReallyNear = false;
            m_bCopNearby = false;
            m_iNextTimeToScanForPeds = iTimeInMs + 1000;

            CPedIntelligence* pPedAI = pPed->GetIntelligence();
            for (int i = 0; i < 16; i++) {
                CPed* pNearbyPed = (CPed*)pPedAI->m_pedScanner.m_apEntities[i];
                if (pNearbyPed == 0 || pNearbyPed == client || pNearbyPed->GetPedType() == 0x16)
                    continue;

                CVector vDiff = *PLACEABLE_POS(pNearbyPed) - *pPed->GetPosition();
                float fDistSqr = vDiff.MagnitudeSqr();

                if (fDistSqr < 56.25f)
                    m_bPedsReallyNear = true;

                if (fDistSqr < 400.0f)
                    m_bPedsNearby = true;

                if (pNearbyPed->GetPedType() == 6 && m_bHavingSex && pWanted && pWanted->m_WantedLevel < 1) {
                    // Name the client only for the collision change to match MSVC's register choices.
                    CPed* punter = client;
                    bool bUsesCol = punter->m_pVehicle->m_flagBits.bit0;
                    punter->m_pVehicle->m_flagBits.bit0 = false;

                    bool bLOS = IsLineOfSightClear(PLACEABLE_POS(pNearbyPed), PLACEABLE_POS(client), true, true, false,
                                                   true, false, true, false);

                    client->m_pVehicle->m_flagBits.bit0 = bUsesCol;

                    if (bLOS)
                        m_bCopNearby = true;
                }
            }
        }

        if (m_bWaitingToStopInSecludedSpot) {
            if (bCarIsStopped && iTimeInMs - m_iLastTimeCarMoving > 4000) {
                if (!m_bPedsNearby) {
                    m_bWaitingToStopInSecludedSpot = false;
                    m_bHavingSex = true;
                    m_iSecondsCounter = iTimeInMs;
                    char* text = gText.Get("PROS_02");
                    PrintMessageNow(text, 2000, 1, true);
                } else if (!m_bHavePrintedSecludedMessage) {
                    char* text = gText.Get("PROS_01");
                    PrintMessageNow(text, 3000, 1, true);
                    m_bHavePrintedSecludedMessage = true;
                }
            }
        } else if (m_bHavingSex) {
            if (m_bFirstTime) {
                m_bFirstTime = false;
                m_iShagTimeLeft = 15000;
                IncrementStat(0xbe, 1.0f);
            }

            bool bPadQuitPressed = gPads[0].GetAccelerate() || gPads[0].GetBrake();
            unsigned iRand = rand(); // sic: the quarter/eighth thresholds below assume a 31-bit rand
            bool bInterrupted = false;

            if (m_bCopNearby && pWanted && pWanted->m_WantedLevel < 1) {
                FindPlayerWanted(-1)->SetWantedLevel(1);
                bInterrupted = true;
            }

            if (bPadQuitPressed || m_bPedsReallyNear || bInterrupted) {
                m_bHavingSex = false;
                m_iLastTimeCarMoving = iTimeInMs;
                m_bWaitingToStopInSecludedSpot = true;
                m_bNoMoreHealth = true;

                if (bPadQuitPressed && (iRand < 0x1fffffff || m_iShagTimeLeft < 3000)) {
                    m_bHadEnough = true;
                    m_iShagTimeLeft = 0;
                    char* text = gText.Get("PROS_09");
                    PrintMessageNow(text, 3000, 1, true);
                } else if (!bPadQuitPressed && m_iShagTimeLeft < 3000) {
                    m_bHadEnough = true;
                    m_iShagTimeLeft = 0;
                } else if (!bPadQuitPressed) {
                    char* text = gText.Get("PROS_01");
                    PrintMessageNow(text, 3000, 1, true);
                    m_iShagTimeLeft = 8000;
                } else
                    m_iShagTimeLeft = 8000;
            } else {
                m_iShaggingFreq -= iTimeDeltaInMs;
                if (m_iShaggingFreq <= 0) {
                    float fRand = RandomFloat(-0.5f, -0.9f);

                    if (m_iShagTimeLeft > 10000)
                        m_iShaggingFreq = 850;
                    else if (m_iShagTimeLeft > 5000)
                        m_iShaggingFreq = 450;
                    else if (m_iShagTimeLeft > 1000)
                        m_iShaggingFreq = 120;
                    else {
                        m_iShaggingFreq = 850;
                        fRand *= 0.5f;
                        CPad::GetPad(0)->StartShake(1000, 120, 0);
                    }

                    CVehicle* vehicle = client->m_pVehicle;
                    CVector vVehiclePos = *PLACEABLE_POS(vehicle);
                    CVector vPedPos = *PLACEABLE_POS(client);

                    float fVehicleMass = vehicle->m_mass;
                    float fPunterMass = client->m_mass;
                    float mass = fVehicleMass / 15.0f;
                    float fForceVal = Max(150.0f < mass ? 150.0f : mass, fPunterMass);

                    vehicle->ApplyTurnForceAtPoint(
                        0.0f, 0.0f, fRand * fForceVal,
                        ((iRand & 1) ? vPedPos.x - vVehiclePos.x : PLACEABLE_POS(pPed)->x - vVehiclePos.x),
                        ((iRand & 1) ? vPedPos.y - vVehiclePos.y : PLACEABLE_POS(pPed)->y - vVehiclePos.y), 0.0f);

                    client->m_pVehicle->m_vehicleAudio.AddAudioEvent(0x6c, 0.0f);

                    if (m_bDoSexAudio && iRand > 0xfffffff) {
                        if ((iRand & 0xffff) < 255)
                            pPed->Say(0x70, 0, 0.5f, false, false, false);
                        else
                            pPed->Say(0x74, 0, 0.5f, false, false, false);
                    }
                }

                m_iShagTimeLeft -= iTimeDeltaInMs;
                if (m_iShagTimeLeft <= 0) {
                    m_iShagTimeLeft = 3000;
                    m_bHavingSex = false;
                    m_bHadEnough = true;
                }

                if (iTimeInMs - m_iSecondsCounter > 1000) {
                    m_iSecondsCounter = iTimeInMs;

                    CPlayerInfo* pPlayerInfo = ((CPlayerPed*)client)->GetPlayerInfoForThisPlayerPed();

                    if (gCheatActive[90])
                        pPlayerInfo->m_nMoney += 2;
                    else if (pPlayerInfo->m_nMoney >= 2) {
                        pPlayerInfo->m_nMoney -= 2;

                        IncrementStat(0x21, 2.0f);

                        pPed->m_nMoneyCount++;
                    } else {
                        pPlayerInfo->m_nMoney = 0;
                        m_bHavingSex = false;
                        m_bHadEnough = true;
                        m_iShagTimeLeft = 0;

                        ClearPrints(false);

                        char* text = gText.Get("PROS_06");
                        PrintMessageNow(text, 2000, 1, true);
                        text = gText.Get("PROS_09");
                        PrintMessageNow(text, 3000, 1, true);
                    }

                    if (!m_bNoMoreHealth)
                        pPlayerInfo->AddHealth(2);
                }
            }
        }
    }

    if (iNewSubTaskType != 200) {
        if (m_pSubTask->MakeAbortable(pPed, 1, 0))
            return CreateSubTask(iNewSubTaskType, pPed);
    }

    return m_pSubTask;
}

// Draft (batch 0x689b40/0x68a470, first pass).
// 0x689b40
void CTaskComplexPassObject::AbortIK(CPed* p) {
    if (gIkMgr.HasChain(0, p)) gIkMgr.AbortPointArm(0, p, 500);
}

// 0x68a470
bool CTaskComplexProstituteSolicit::MakeAbortable(CPed* a, int b, CEvent* c) {
    CTask* obj = this->m_pSubTask;
    bool r = obj->MakeAbortable(a, b, c);
    if (r) m_solicitFlags &= 0xfeff;
    return r;
}

// 0x68a8e0 target: ?GetSeekPos@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorXYOffset@@@@QAE?AUCVector@@PAVCPed@@@Z

// 0x68a9a0
CTask* CTaskSimpleGoToPointFine::Clone() { return new CTaskSimpleGoToPointFine(m_fMoveRatio, m_vecTargetPoint, field_18, 0); }

// 0x68abf0
CTask* CTaskComplexPassObject::Clone() { return new CTaskComplexPassObject(field_c, *(bool*)&m_isPasser); }

// 0x68ac90
CTask* CTaskComplexGangJoinRespond::Clone() { return new CTaskComplexGangJoinRespond(m_JoinResponse); }

// 0x68c010 target: ??_GCTaskSimpleGoToPointFine@@UAEPAXI@Z

// 0x68c040
bool CTaskSimpleGoToPointFine::MakeAbortable(CPed* a, int b, CEvent* c) {
    CPed* ped = a;
    AbortLook(ped);
    ped->SetMoveState(1);
    ped->SetMoveAnim();
    ped->SetMoveState(move_state);
    ped->SetMoveAnim();
    return true;
}

// the deleting dtor of CTaskLeanOnVehicle (generated from the dtor above)
// 0x68d6e0 target: ??_GCTaskLeanOnVehicle@@UAEPAXI@Z

// 0x68d9a0 target: ??_GCTaskComplexGangJoinRespond@@UAEPAXI@Z

// 0x68d960
bool CTaskComplexPassObject::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (gIkMgr.HasChain(0, a)) {
        gIkMgr.AbortPointArm(0, a, 500);
    }
    return true;
}
