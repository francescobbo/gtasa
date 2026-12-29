// Boundary: unproven: objmap low confidence; kept whole (211 functions), named by its largest class (CTaskComplexUseMobilePhone); also the Use* and InWater/Sunbathe/DieInCar tasks.
// 0x656b20-0x65d753: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#define CTASK_PLAYERONFIRE_INLINE // the original inlines the CTaskSimplePlayerOnFire ctor (out-of-line copy 0x6559b0)
#include "Task.h"
#include "IkMgr.h"
#include "PedAttractorManager.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "StaticObjects.h"
#include "Event.h"
#include "PedIntelligence.h"
#include "tasks/TaskPlaceholders.h"
#include "PedGroup.h"
#include "InterestingEvents.h"
#include <new>
#include <string.h>
#include "events/EventClasses.h"
#include "EventHandler.h"
#include "EventGroup.h"
#include <stdlib.h>
#include "AnimManager.h"
#include "PedAttractor.h"
#include "ScriptedBrainEntry.h"
#include "Object.h"
#include "Fire.h"
#include "Ped.h"
#include "Camera.h"
#include "Matrix.h"
#include "Vehicle.h"
#include "Timer.h"
#include "Brains.h"
#include "tasks/TaskComplexClasses.h"
#include "Scripted2dEffects.h"
#include "ScriptedEffectPairs.h"
#include "DataGlobalsC.h"
#include "Common.h"
#include "GameFlags.h"
#include "HudDraw.h"
#include "PedPopulation.h"
#include "ScriptEffects.h"
#include "Stats.h"
#include "Streaming.h"
#include "TaskComplexUseMobilePhone.h"
#include "TaskSimpleDie.h"

// Declarations of functions and globals defined in other units
CPedAttractorManager* GetPedAttractorManager(); // 0x608cd0
int IsSunbathingWeather();  // 0x654450 sunbathing weather (10:00-17:59, sunny)

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_TaskComplexUseMobilePhone1 = 0.0004f; // 0x946bc8
// 0x89bf70 target: ??__EgGameAccelerationConstX10_TaskComplexUseMobilePhone1@@YAXXZ
float gGameAccelerationConstX10_TaskComplexUseMobilePhone1 = gGameAccelerationConst_TaskComplexUseMobilePhone1 * 10.0; // 0xca5100
// 0x89bf90 target: ??__EgSequences@@YAXXZ
// 0x89dd70 target: ??__FgSequences@@YAXXZ
CTaskComplexSequence gSequences[0x40]; // 0xca5108
float gGameAccelerationConst_TaskComplexUseMobilePhone2 = 0.0004f; // 0x94759c
// 0x89c000 target: ??__EgGameAccelerationConstX10_TaskComplexUseMobilePhone2@@YAXXZ
float gGameAccelerationConstX10_TaskComplexUseMobilePhone2 = gGameAccelerationConst_TaskComplexUseMobilePhone2 * 10.0; // 0xca6408
// 0x89bfc0 target: ??__EgScriptedBrains@@YAXXZ
// 0x89dd50 target: ??__FgScriptedBrains@@YAXXZ
CScriptedBrainEntry gScriptedBrains[48]; // 0xca6108

// This unit inlines the ctor (0x654b70 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexWaitForDryWeather::CTaskComplexWaitForDryWeather() {}
// CTaskSimpleStandStill's ctor and dtor: the original defines them in the object that spans
// 0x6513d0-0x65d753 (out-of-line copies 0x651550/0x6515a0, inlined into Clone 0x658270, the
// local at 0x657b35 and ??_G 0x659e00). Our split units can't share a TU, so they're inline here.
inline CTaskSimpleStandStill::CTaskSimpleStandStill(int time, bool looped, bool idle, float blend)
    : field_8(time), field_18(looped), ends_with_idle_anim(idle), blend_delta(blend) {}
#ifndef GTA_PORT // the port keeps one body: TaskSimpleDie.cpp
inline CTaskSimpleStandStill::~CTaskSimpleStandStill() {}
#endif
// This unit inlines the ctor (0x6517c0 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimpleSetStayInSamePlace::CTaskSimpleSetStayInSamePlace(char stayInSamePlace) { m_StayInSamePlace = stayInSamePlace; }

// This unit inlines the ctor (0x651840 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimpleSetKindaStayInSamePlace::CTaskSimpleSetKindaStayInSamePlace(char kindaStayInSamePlace) { m_bKindaStayInSamePlace = kindaStayInSamePlace; }

// This unit inlines the ctor (0x6518c0 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimpleDuckToggle::CTaskSimpleDuckToggle(int toggle) { field_8 = toggle; }

// This unit inlines the ctor (0x651c20 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimpleDie::CTaskSimpleDie(int group, int id, float blend, float speed)
    : m_blendDelta(blend), m_animGroupId(group), m_animSpeed(speed), m_animHierarchy(0),
      m_animFlags(0), m_animId(id) {
    m_nFlags &= 0xfc;
    m_animAssociation = 0;
}

// This unit inlines the ctor (0x651d00 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimpleDie::CTaskSimpleDie(void* hier, int flags, float blend, float speed) {
    m_animGroupId = 0;
    m_animId = 0xf;
    m_animHierarchy = (CAnimBlendHierarchy*)hier;
    m_animFlags = flags;
    m_blendDelta = blend;
    m_animSpeed = speed;
    m_animAssociation = 0;
    m_nFlags &= 0xfc;
}

// This unit inlines the ctor (0x652150 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimpleDrown::CTaskSimpleDrown() : CTaskSimpleDie(0, 0x8c, 4.0f, 0.0f) {
    m_bShouldExecute = 1;
}

// This unit inlines the ctor (0x651f00 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexDieInCar::CTaskComplexDieInCar(int weapon) : m_nWeaponType(weapon) {}

// This unit inlines the ctor (0x652200 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimpleDrownInCar::CTaskSimpleDrownInCar() {}

// This unit inlines the ctor (0x652310 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexDie::CTaskComplexDie(int weaponType, int animGroup, int animId, float blendDelta, float animSpeed, unsigned char flagBit0, unsigned char flagBit1, int fallToDeathDir, unsigned char flagBit2) {
    m_nWeaponType = weaponType;
    m_nAnimGroup = animGroup;
    m_nAnimID = animId;
    m_fBlendDelta = blendDelta;
    m_fAnimSpeed = animSpeed;
    m_nFlags = ((flagBit2 & 1) + (flagBit2 & 1) | flagBit1 & 1) + ((flagBit2 & 1) + (flagBit2 & 1) | flagBit1 & 1) | flagBit0 & 1 | m_nFlags & -8;
    m_nFallToDeathDir = fallToDeathDir;
}

// This unit inlines the ctor (0x6528a0 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimpleDead::CTaskSimpleDead(int timeOfDeathMs, char flag) {
    m_TimeOfDeathMs = timeOfDeathMs;
    field_c = (flag & 1) + (flag & 1) | field_c & 249 | 1;
}

// This unit inlines the ctor (0x652fb0 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimpleTired::CTaskSimpleTired(int time)
    : m_TiredDurationMs(time), m_TiredAnim(0) {}

// This unit inlines the ctor (0x6530d0 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimpleSitDown::CTaskSimpleSitDown(char sitOnStep) {
    m_sitOnStep = sitOnStep;
    m_animFinished = 0;
    m_anim = 0;
}

// This unit inlines the ctor (0x653210 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimpleSitIdle::CTaskSimpleSitIdle(int time, bool flag)
    : m_bSitAfterStep(flag), m_durationMs(time), m_anim(0) {}

// This unit inlines the ctor (0x6533a0 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimpleStandUp::CTaskSimpleStandUp(char sitAfterStep) {
    m_sitAfterStep = sitAfterStep;
    m_hasAnimFinished = 0;
    m_anim = 0;
}

// This unit inlines the ctor (0x653540 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexSitDownThenIdleThenStandUp::CTaskComplexSitDownThenIdleThenStandUp(int durationMs, char sitOnStep, char doInstantly) {
    m_durationMs = durationMs;
    m_sitOnStep = sitOnStep;
    m_doInstantly = doInstantly;
    m_animBlockRefAdded = 0;
}

// This unit inlines the ctor (0x653860 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexObserveTrafficLights::CTaskComplexObserveTrafficLights() {}

// This unit inlines the ctor (0x653a20 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexObserveTrafficLightsAndAchieveHeading::CTaskComplexObserveTrafficLightsAndAchieveHeading(int durationMs, float targetHeading) {
    m_fTargetHeading = targetHeading;
    m_nDurationInMs = durationMs;
}

// This unit inlines the ctor (0x653ca0 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexCrossRoadLookAndAchieveHeading::CTaskComplexCrossRoadLookAndAchieveHeading(int duration, float targetHeading) {
    m_fTargetHeading = targetHeading;
    m_nDuration = duration;
}

// This unit inlines the ctor (0x653f40 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimpleTurn180::CTaskSimpleTurn180() {
    field_8 = 0;
    field_c = 0;
}

// This unit inlines the ctor (0x654000 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexHitResponse::CTaskComplexHitResponse(int hitSide) { m_HitSide = hitSide; }

// This unit inlines the ctor (0x654060 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexHitByGunResponse::CTaskComplexHitByGunResponse(int hitSide) { m_HitSide = hitSide; }

// This unit inlines the ctor (0x654510 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexUseEffect::CTaskComplexUseEffect(C2dEffectAttractor* fx, CEntity* e) {
    m_2dFx = fx;
    m_Entity = e;
    m_PedAttractor = 0;
    m_Ped = 0;
    m_MoveState = 4;
    m_bAbort = false;
    if (e)
        e->RegisterReference((CEntity**)&m_Entity);
}

// This unit inlines the ctor (0x654920 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexWaitAtAttractor::CTaskComplexWaitAtAttractor(CPedAttractor* attractor, int slot) {
    m_attractor = (CPedAttractor*)(intptr_t)attractor;
    m_slot = slot;
}

// This unit inlines the ctor (0x654a20 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexUseAttractor::CTaskComplexUseAttractor(CPedAttractor* attractor) { m_attractor = (CPedAttractor*)(intptr_t)attractor; }

// This unit inlines the ctor (0x654c80 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexWaitForBus::CTaskComplexWaitForBus() { m_BusToWaitFor = nullptr; }

// This unit inlines the ctor (0x654dc0 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimpleWaitForBus::CTaskSimpleWaitForBus() { m_bus = 0; }

// This unit inlines the ctor (0x655250 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexBeInGroup::CTaskComplexBeInGroup(int groupId, char isLeader) {
    // This unit inlines the ctor; retail stores the leader byte before the pointer fields.
    m_bIsLeader = isLeader;
    m_nGroupId = groupId;
    m_Ped = nullptr;
    m_MainTask = nullptr;
    m_SecondaryTask = nullptr;
    m_nMainTaskId = 200;
    m_nSecondaryTaskSlot = -1;
}

// This unit inlines the ctor (0x6555d0 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexUsePairedAttractor::CTaskComplexUsePairedAttractor(CPedAttractor* attractor) {
    m_Attractor = attractor;
    m_Partner = 0;
    we_lead = 0;
    field_18 = 0;
    slot_index = 0;
    field_20 = 0;
}

// This unit inlines the ctor (0x655680 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexAttractorPartnerWait::CTaskComplexAttractorPartnerWait(char isLeader, const CScriptedEffectPair* fxPair) {
    m_IsLeader = isLeader;
    field_10 = fxPair;
}

// This unit inlines the ctor (0x6556f0 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexUseAttractorPartner::CTaskComplexUseAttractorPartner(char isLeader, const CScriptedEffectPair* fxPair) {
    m_IsLeader = isLeader;
    m_CurrentFxPair = fxPair;
}

// This unit inlines the ctor (0x655760 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexUseScriptedAttractor::CTaskComplexUseScriptedAttractor(CPedAttractor* attractor) { m_attractor = (CPedAttractor*)(intptr_t)attractor; }

// This unit inlines the ctor (0x6557c0 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexOnFire::CTaskComplexOnFire() {}


// This unit inlines the ctor (0x494050 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimplePause::CTaskSimplePause(int duration) : m_PauseIntervalMs(duration) {}


// This unit inlines the dtor (0x651d50 is its out-of-line copy, in TaskSimpleDie.cpp): the deleting dtors of the
// derived classes inline the base dtor chain in the original.
#ifndef GTA_PORT // the port keeps one body: TaskSimpleDie.cpp
inline CTaskSimpleDie::~CTaskSimpleDie() {
    if (m_animAssociation) m_animAssociation->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
}
#endif

// This unit inlines the dtor (0x651ea0 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimpleDieInCar::~CTaskSimpleDieInCar() {}

// This unit inlines the dtor (0x6521a0 is its out-of-line copy, in another unit): it saw an inline definition.
#ifndef GTA_PORT // the port keeps one body: TaskSimpleDie.cpp
inline CTaskSimpleDrown::~CTaskSimpleDrown() {}
#endif

// 0x656b20
CTaskSimpleClearLookAt::CTaskSimpleClearLookAt() {}

// 0x656b40
int CTaskSimpleClearLookAt::GetTaskType() { return 270; }

// 0x656b60
bool CTaskSimpleClearLookAt::MakeAbortable(CPed* a, int b, CEvent* c) { return true; }

// 0x656ba0
CTaskComplexUseClosestFreeScriptedAttractor::CTaskComplexUseClosestFreeScriptedAttractor(int unused) { field_c = 4; }

// 0x656bc0
int CTaskComplexUseClosestFreeScriptedAttractor::GetTaskType() { return 258; }

// 0x656be0
CTask* CTaskComplexUseClosestFreeScriptedAttractor::CreateNextSubTask(CPed* p) { return 0; }

// 0x656d40
CTask* CTaskComplexUseClosestFreeScriptedAttractor::ControlSubTask(CPed* p) { return m_pSubTask; }

#pragma inline_depth(0)
// emits the out-of-line copy of CTaskComplexUseMobilePhone::CTaskComplexUseMobilePhone for 0x656d50
CTask* Emit_CTaskComplexUseMobilePhone_ctor(int time) {
    return new CTaskComplexUseMobilePhone(time);
}
#pragma inline_depth()

// 0x656d50 target: ??0CTaskComplexUseMobilePhone@@QAE@H@Z

// 0x656d80
int CTaskComplexUseMobilePhone::GetTaskType() { return 1600; }

// 0x656ee0
void CTaskComplexUseMobilePhone::Stop(CPed* ped) {
    if (m_IsQuitting)
        return;
    m_IsQuitting = 1;
    MakeAbortable(ped, 0, 0);
}

// 0x6573f0
CTaskComplexUseGoggles::CTaskComplexUseGoggles() {}

// 0x657410
int CTaskComplexUseGoggles::GetTaskType() { return 1604; }

// 0x6575d0
CTaskComplexInWater::CTaskComplexInWater() {}

// 0x6575f0
int CTaskComplexInWater::GetTaskType() { return 268; }

// 0x657910
CTask* CTaskComplexInWater::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x657980
int CTaskComplexUseSequence::GetTaskType() { return 275; }

// 0x657a40
CTask* CTaskComplexUseSequence::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x657ad0
int CTaskSimpleWaitUntilAreaCodesMatch::GetTaskType() { return 1307; }

// 0x657ae0
bool CTaskSimpleWaitUntilAreaCodesMatch::MakeAbortable(CPed* ped, int priority, CEvent* event) { return priority == 2; }

// the ped's scripted brain task in the 48 x 0x10 table at 0xca6108 ({ped (referenced), .., task}):
// replaces (deletes) the old one or takes a free entry; none free: the task is deleted, 0
// (CScriptedBrainEntry and its table are in ScriptedBrainEntry.h)
// 0x657c60
CTask* SetScriptedBrainTask(CPed* ped, void* t) {
    CTask* task = (CTask*)t;
    int freeSlot = -1;
    for (int i = 0; i < 48; i++) {
        CEntity* e = gScriptedBrains[i].ped;
        if (!e && freeSlot == -1)
            freeSlot = i;
        if (e == (CEntity*)ped) {
            if (gScriptedBrains[i].task)
                delete gScriptedBrains[i].task;
            gScriptedBrains[i].task = task;
            return task;
        }
    }
    if (freeSlot == -1) {
        if (task)
            delete task;
        return 0;
    }
    CScriptedBrainEntry* b = &gScriptedBrains[freeSlot];
    b->ped = (CEntity*)ped;
    ((CEntity*)ped)->RegisterReference(&b->ped);
    if (b->task)
        delete b->task;
    b->task = task;
    return task;
}

// 0x657e50
int CTaskComplexUseScriptedBrain::GetTaskType() { return 1800; }

// 0x657e60
CTaskComplexUseScriptedBrain::~CTaskComplexUseScriptedBrain() {
    if (m_currTask) {
        ClearScriptedBrainByTask(m_currTask);
        m_currTask = 0;
        return;
    }
}

// 0x658270
CTask* CTaskSimpleStandStill::Clone() {
    return new CTaskSimpleStandStill(field_8, field_18, ends_with_idle_anim, blend_delta);
}

// 0x658c80
CTask* CTaskComplexSunbathe::Clone() { return new CTaskComplexSunbathe(m_pTowel, m_bStartStanding); }

// 0x658cf0
CTask* CTaskComplexUseEffect::Clone() { return new CTaskComplexUseEffect(m_2dFx, m_Entity); }

// 0x658e00
int CTaskComplexUseEffectRunning::GetTaskType() { return 259; }

// 0x659490
CTask* CTaskComplexBeInGroup::Clone() {
    return new CTaskComplexBeInGroup(m_nGroupId, m_bIsLeader);
}

// 0x659040
int CTaskComplexUseEffectSprinting::GetTaskType() { return 260; }

// 0x659820
CTask* CTaskSimpleClearLookAt::Clone() { return new CTaskSimpleClearLookAt(); }

// 0x659950
CTask* CTaskComplexUseGoggles::Clone() { return new CTaskComplexUseGoggles(); }

// 0x6599a0
CTask* CTaskComplexInWater::Clone() { return new CTaskComplexInWater(); }

// 0x659c10
CTask* CTaskSimpleHitFromFront::Clone() { return new CTaskSimpleHitFromFront(); }

// 0x65aad0
bool CTaskSimpleStandUp::ProcessPed(CPed* ped) {
    if (m_hasAnimFinished) {
        return true;
    }
    if (!m_anim) {
        StartAnim(ped);
    }
    return false;
}

// ---- 0x65b640 CTaskComplexUseAttractor::CreateFirstSubTask (the class is in TaskComplexUseAttractor.cpp)
// ---- 0x65ab80 CTaskComplexSitDownThenIdleThenStandUp::CreateNextSubTask (class in TaskSimpleStandUp.cpp)
// after the stand-still: down (or straight to the idle with +0x11), unless the anims are wanted and
// not loaded yet (another stand-still); down, idle, up, then done
// 0x65ab80
CTask* CTaskComplexSitDownThenIdleThenStandUp::CreateNextSubTask(CPed* ped) {
    switch (m_pSubTask->GetTaskType()) {
        case 0xcb:
            // the original repeats the sit-down / sit-idle pair in each branch of m_sitOnStep (no shared tail)
            if (m_sitOnStep) {
                if (!m_animBlockRefAdded)
                    return new CTaskSimpleStandStill(100, false, false, 8.0f);
                if (!m_doInstantly)
                    return new CTaskSimpleSitDown(m_sitOnStep);
                return new CTaskSimpleSitIdle(m_durationMs, m_sitOnStep);
            }
            if (!m_doInstantly)
                return new CTaskSimpleSitDown(m_sitOnStep);
            return new CTaskSimpleSitIdle(m_durationMs, m_sitOnStep);
        case 0xdc:
            return new CTaskSimpleSitIdle(m_durationMs, m_sitOnStep);
        case 0xdd:
            return new CTaskSimpleStandUp(m_sitOnStep);
        // the original's dispatch table spans 0xcb..0xde: the in-between task types and 0xde
        // each map to the shared "no next sub task" label (byte table 0x65adec: 4 4 ... 4)
        case 0xcc: case 0xcd: case 0xce: case 0xcf: case 0xd0: case 0xd1:
        case 0xd2: case 0xd3: case 0xd4: case 0xd5: case 0xd6: case 0xd7:
        case 0xd8: case 0xd9: case 0xda: case 0xdb: case 0xde:
            return 0;
    }
    return 0;
}

// the first sub task by the attractor's type (none: the manager is told the ped is done); the
// ped's +0x474 bit 21 is cleared
// 0x65b640
CTask* CTaskComplexUseAttractor::CreateFirstSubTask(CPed* ped) {
    gInterestingEvents.Add(3, ped);
    CTask* t = 0;
    CPedAttractor* a = m_attractor;
    switch (a->GetType()) {
        case 0: {
            t = new CTaskSimpleUseAtm();
            break;
        }
        case 1:
        case 9: {
            int time = RandomRange(0, 100) > 0x28 ? 9999999 : RandomRange(15000, 60000);
            t = new CTaskComplexSitDownThenIdleThenStandUp(time, m_attractor->GetType() == 9, (ped->m_nThirdPedFlags >> 21) & 1);
            break;
        }
        case 2: {
            t = new CTaskComplexWaitForBus();
            break;
        }
        case 3: {
            int time = RandomRange(6000, 12000);
            t = new CTaskSimpleStandStill(time, false, false, 8.0f);
            break;
        }
        case 4: {
            t = new CTaskComplexWaitForDryWeather();
            break;
        }
        case 5: {
            if ((ped->m_nThirdPedFlags & 0x800000) || !gBrains.HasAttractorScriptBrainWithThisNameLoaded(m_attractor->field_84))
                break;
            CEntity* e = m_attractor->m_Entity;
            if (!e)
                break;
            if ((e->m_typeStatus & 7) != 4 || ((CObject*)e)->m_objectFlagBits.bit24)
                gBrains.StartAttractorScriptBrainWithThisName(m_attractor->field_84, ped, (ped->m_nThirdPedFlags >> 21) & 1);
            ClearScriptedBrainByPed((CEntity*)ped);
            t = new CTaskComplexUseScriptedBrain(m_attractor->field_84);
            break;
        }
        case 6: {
            int time = RandomRange(3000, 6000);
            t = new CTaskSimpleStandStill(time, false, false, 8.0f);
            break;
        }
        case 7: {
            t = new CTaskComplexUseScriptedAttractor(m_attractor);
            break;
        }
        case 8: {
            t = new CTaskComplexSunbathe(0, 1);
            break;
        }
    }
    if (!t)
        GetPedAttractorManager()->BroadcastDeparture(ped, m_attractor);
    ped->m_nThirdPedFlags &= ~0x200000u;
    return t;
}

// 0x65bad0
CTaskComplexSequence::~CTaskComplexSequence() {
    for (int i = 0; i < 8; i++) {
        if (tasks[i])
            delete tasks[i];
        tasks[i] = 0;
    }
    m_CurrTaskIdx = 0;
    m_RepeatMode = 0;
    m_RepeatedCnt = 0;
}

// 0x65bb50
CTask* CTaskComplexSequence::CreateNextSubTask(CPed* ped) { return (CTask*)CloneNextTask(ped, &m_CurrTaskIdx, &m_RepeatedCnt); }

// 0x65bb70
CTask* CTaskComplexSequence::CreateFirstSubTask(CPed* p) {
    int& index = m_CurrTaskIdx;
    if (!tasks[index])
        return 0;
    return tasks[index]->Clone();
}

// 0x65bbc0
CTask* CTaskComplexBeInGroup::ControlSubTask(CPed* ped) {
    MonitorSecondaryGroupTask(ped);
    return (CTask*)MonitorMainGroupTask(ped);
}

// 0x65c4f0 target: ??_GCTaskSimpleIKManager@@UAEPAXI@Z

// 0x65c630
bool CTaskSimpleIKChain::MakeAbortable(CPed* ped, int priority, CEvent* event) {
    if (priority == 2) {
        return true;
    }
    if (!m_IsBlendingOut) {
        if (m_Duration == -1) {
            m_Duration = 0;
        }
        m_EndTime = gTimeMs + 250;
        m_IsBlendingOut = 1;
    }
    return false;
}

// 0x65c670 (CTaskSimpleIKLookAt's deleting dtor) is annotated in TaskSimpleIKChain.cpp, which emits the class's vtable

// 0x65c7e0 target: ??_GCTaskSimpleClearLookAt@@UAEPAXI@Z

// 0x65c810 target: ??_GCTaskComplexUseClosestFreeScriptedAttractor@@UAEPAXI@Z

// 0x65ca00 target: ??_GCTaskComplexUseGoggles@@UAEPAXI@Z

// 0x65ca30 target: ??_GCTaskComplexInWater@@UAEPAXI@Z

// 0x65cde0
bool CTaskSimpleSitDown::ProcessPed(CPed* ped) {
    if (m_animFinished) {
        return true;
    }
    if (!m_anim) {
        StartAnim(ped);
    }
    return false;
}

// 0x65d3d0 target: ??_GCTaskComplexSequence@@UAEPAXI@Z

// 0x650e00
CScriptedBrainEntry::CScriptedBrainEntry() {
    ped = 0;
    task = 0;
}

// 0x650e10
CScriptedBrainEntry::~CScriptedBrainEntry() {}

// ---- bulk pass (agent 9): the rest of the row, written onto the real classes

// 0x656b70
bool CTaskSimpleClearLookAt::ProcessPed(CPed* ped) {
    if (gIkMgr.IsLooking(ped))
        gIkMgr.AbortLookAt(ped, 500);
    return true;
}

// 0x656bd0 target: ??1CTaskComplexUseClosestFreeScriptedAttractor@@UAE@XZ

// the nearest free script attractor (of the 64) the ped may use: by model (flag +0x20) or ped type
// (-2 entries), with room in the attractor manager
// 0x656bf0
char* __stdcall FindClosestScriptAttractor(CPed* ped) {
    float best = 3.402823466e+38f;
    char* found = 0;
    for (int i = 0; i < 64; i++) {
        if (!g_cc6090[i])
            continue;
        tUserList* rec = &gScriptedUserLists[i];
        char* fx = gScriptAttractors[i];
        if (rec->m_bUseList) {
            int j;
            for (j = 0; j < 4; j++)
                if (ped->m_modelIndex == rec->m_UserTypes[j])
                    break;
            if (j == 4) {
                for (j = 0; j < 4; j++)
                    if (rec->m_UserTypes[j] == -2 && rec->m_UserTypesByPedType[j] == ped->m_pedType)
                        break;
                if (j == 4)
                    continue;
            }
        }
        CVector* pos = ped->GetPositionCopy(); // the original calls the 0x4701d0 copy here (same body as GetPosition)
        CVector d;
        d.x = pos->x - ((float*)fx)[0];
        d.y = pos->y - ((float*)fx)[1];
        d.z = pos->z - ((float*)fx)[2];
        float dist = d.x * d.x + d.y * d.y + d.z * d.z;
        if (dist < best) {
            CMatrix m;
            m.m_attached = 0;
            m.m_ownsAttached = 0;
            m.SetScaleUniform(1.0f);
            if (GetPedAttractorManager()->HasSpace((C2dEffectAttractor*)fx, 0)) {
                found = fx;
                best = dist;
            }
        }
    }
    return found;
}

// puts the phone away: model removed, the saved weapon back
// 0x656da0
void CTaskComplexUseMobilePhone::RemovePhoneModel(CPed* ped) {
    ped->RemoveWeaponModel(330);
    ped->SetCurrentWeapon(ped->m_nSavedWeapon);
    ped->m_nSavedWeapon = 55;
    if (ped->m_playerData)
        ped->m_playerData->m_bDontAllowWeaponChange = 0;
}

// 0x656df0
bool CTaskComplexUseMobilePhone::MakeAbortable(CPed* p, int b, CEvent* e) {
    CPed* ped = p;
    CEvent* ev = e;
    if (b == 2) {
        bool r = m_pSubTask->MakeAbortable(p, 2, e);
        if (r) {
            ped->m_nFourthPedFlags &= ~2u;
            ped->m_nThirdPedFlags &= ~0x400000u;
            if (ped->m_nSavedWeapon != 55)
                RemovePhoneModel(ped);
        }
        return r;
    }
    if (m_pSubTask->GetTaskType() == 0xca) {
        ped->m_nFourthPedFlags &= ~2u;
        ped->m_nThirdPedFlags &= ~0x400000u;
        return true;
    }
    if (ev) {
        if (ev->GetEventType() == 0x3a && ped->IsPlayer())
            return true;
        m_IsAborting = 1;
    }
    m_Timer.Set(gTimeMs, m_Duration);
    if (m_pSubTask->GetTaskType() == 0x643)
        m_pSubTask->MakeAbortable(p, b, e);
    return false;
}

// 0x656f00
CTask* CTaskComplexUseMobilePhone::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    switch (m_pSubTask->GetTaskType()) {
        case 0x642:
            if (m_Duration >= 0) {
                m_Timer.start = gTimeMs;
                m_Timer.length = m_Duration;
                m_Timer.set = 1;
            }
            return new CTaskSimpleRunAnim(0, 0x93, 4.0f, 0x641, "PhoneChat", 0);
        case 0x641:
            return new CTaskSimpleRunAnim(0, 0x92, 4.0f, 0x643, "PhoneOut", 0);
        case 0xca:
            m_IsAborting = 0;
            m_Timer.set = 0;
            if (!m_IsQuitting)
                return CreateFirstSubTask(p);
            break;
        case 0x643:
            if (!m_IsQuitting && m_IsAborting)
                return new CTaskSimplePause(1000);
            break;
        default:
            return 0;
    }
    ped->m_nFourthPedFlags &= ~2u;
    ped->m_nThirdPedFlags &= ~0x400000u;
    return 0;
}

// 0x6570e0
CTask* CTaskComplexUseMobilePhone::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    ped->m_nFourthPedFlags |= 2;
    ped->m_nThirdPedFlags |= 0x400000;
    if (ped->IsPlayer())
        ped->ClearWeaponTarget();
    CTaskSimpleRunAnim* t = 0;
    if (ped->m_nSavedWeapon == 55) {
        ped->m_nSavedWeapon = ped->m_weapons[ped->m_currentWeaponSlot].type;
        ped->SetCurrentWeapon(0);
    }
    if (ped->m_playerData)
        ped->m_playerData->m_bDontAllowWeaponChange = 1;
    if (ped->IsPlayer())
        gCamera.ClearPlayerWeaponMode();
    CTaskSimpleStandStill stand(0, false, false, 8.0f);
    stand.ProcessPed(p);
    t = new CTaskSimpleRunAnim(0, 0x91, 4.0f, 0x642, "PhoneIn", 0);
    return (CTask*)t;
}

// 0x657220
CTask* CTaskComplexUseMobilePhone::ControlSubTask(CPed* p) {
    CPed* ped = p;
    CTask* t = m_pSubTask;
    if (ped->m_playerData)
        ped->m_playerData->m_bDontAllowWeaponChange = 1;
    if (m_pSubTask->GetTaskType() != 0xca) {
        CAnimBlendAssociation* in = GetAssociation(ped->m_rwObject, 0x91);
        CAnimBlendAssociation* out = GetAssociation(ped->m_rwObject, 0x92);
        if (in) {
            if (in->currentTime >= (double)0.85f)
                ped->AddWeaponModel(330);
        } else if (out) {
            if (out->currentTime >= 1.566 && out->currentTime - out->timeStep < 1.566)
                RemovePhoneModel(ped);
        } else if (m_Timer.set) {
            if (m_Timer.reset) {
                m_Timer.start = gTimeMs;
                m_Timer.reset = 0;
            }
            if ((unsigned)(m_Timer.length + m_Timer.start) <= gTimeMs)
                t = new CTaskSimpleRunAnim(0, 0x92, 4.0f, 0x643, "PhoneOut", 0);
        }
    }
    if (ped->m_playerData) {
        ped->m_playerData->m_bPlayerSprintDisabled = 1;
        if (ped->m_playerData->m_fTimeCanRun < 0.0f)
            ped->m_playerData->m_fTimeCanRun = 0.0f;
        CTaskSimplePlayerOnFoot* onFoot = (CTaskSimplePlayerOnFoot*)ped->m_intelligence->FindTaskInAnySlot(0);
        if (onFoot)
            onFoot->PlayerControlZelda(ped, 1);
        ped->m_playerData->m_bPlayerSprintDisabled = 0;
    }
    return t;
}


// 0x657430
bool CTaskComplexUseGoggles::MakeAbortable(CPed* a, int b, CEvent* c) { return m_pSubTask->MakeAbortable(a, b, c); }

// 0x657440
CTask* CTaskComplexUseGoggles::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    switch (m_pSubTask->GetTaskType()) {
        case 0x645:
            ped->PutOnGoggles();
            ped->m_weaponAudio.AddAudioEvent(0x91);
            break;
        case 0x646:
            ped->TakeOffGoggles();
            break;
    }
    return 0;
}

// 0x657490
CTask* CTaskComplexUseGoggles::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    ped->m_playerData->m_bDontAllowWeaponChange = 1;
    if (!ped->m_pGogglesObject)
        return new CTaskSimpleRunAnim(0x20, 0xe0, 4.0f, 0x645, "GogglesOn", 0);
    return new CTaskSimpleRunAnim(0x20, 0xe0, 4.0f, 0x646, "GogglesOff", 0);
}

// 0x657550
CTask* CTaskComplexUseGoggles::ControlSubTask(CPed* p) {
    CPed* ped = p;
    CTask* t = m_pSubTask;
    ped->m_playerData->m_bDontAllowWeaponChange = 1;
    if (ped->m_playerData) {
        ped->m_playerData->m_bPlayerSprintDisabled = 1;
        if (ped->m_playerData->m_fTimeCanRun < 0.0f)
            ped->m_playerData->m_fTimeCanRun = 0.0f;
        CTaskSimplePlayerOnFoot* onFoot = (CTaskSimplePlayerOnFoot*)ped->m_intelligence->FindTaskInAnySlot(0);
        if (onFoot)
            onFoot->PlayerControlZelda(ped, 1);
        ped->m_playerData->m_bPlayerSprintDisabled = 0;
    }
    return t;
}

// out of the water by climbing (the swim task found a climb point), else done
// 0x657610
CTask* CTaskComplexInWater::CreateNextSubTask(CPed* p) {
    CTask* next = 0;
    if (m_pSubTask->GetTaskType() == 0x518) {
        CTaskSimpleSwim* swim = (CTaskSimpleSwim*)m_pSubTask;
        if (swim->m_pEntity) {
            p->m_nPedFlags |= 0x200;
            unsigned char how = 1;
            if (swim->climb_point.z - PLACEABLE_POS(p)->z < CTaskSimpleClimb::ms_fMinForStretchGrab)
                how = 2;
            next = new CTaskSimpleClimb(swim->m_pEntity, &swim->climb_point.x, swim->climb_heading, swim->field_4c, how, 0);
        }
    }
    return next;
}

// swims (players, swimmer models, group members following a player leader, mission peds going to a
// point), dies (+0x470 bit 20), else a plain anim
// 0x657700
CTask* CTaskComplexInWater::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    if (ped->IsPlayer() || IsSunbather(ped->m_modelIndex))
        return new CTaskSimpleSwim(0, 0);
    if (ped->m_nSecondPedFlags & 0x100000)
        return new CTaskComplexDie(0x35, 0, 0x8c, 4.0f, 0.0f, 0, 0, 0, 0);
    CPedGroup* g = FindPedGroupOf(ped);
    if (g && g->membership.GetLeader() && g->membership.GetLeader()->m_playerData)
        return new CTaskSimpleSwim(0, g->membership.GetLeader());
    if (ped->m_createdBy == 2 && ped->m_intelligence->FindTaskInAnySlot(900)) {
        CVector target = ((CTaskSimpleGoToPoint*)ped->m_intelligence->FindTaskInAnySlot(900))->m_vecTargetPoint;
        return new CTaskSimpleSwim(&target, 0);
    }
    return new CTaskSimpleRunAnim(0, 0xe, 8.0f, 0);
}

// 0x657920
bool CTaskSimpleSetCharDecisionMaker::ProcessPed(CPed* p) {
    p->m_intelligence->SetPedDecisionMakerType(m_decisionMaker);
    return true;
}

// 0x657940
CTaskComplexUseSequence::CTaskComplexUseSequence(int seq) {
    m_nSequenceIndex = seq;
    field_10 = 0;
    nested_progress = -1;
    field_18 = 0;
    CTaskComplexSequence* s = &gSequences[seq];
    s->m_RefCnt++;
}

// 0x657990
CTask* CTaskComplexUseSequence::CreateNextSubTask(CPed* p) {
    if (m_nSequenceIndex == -1)
        return 0;
    return (CTask*)gSequences[m_nSequenceIndex].CloneNextTask(p, &field_10, &field_18);
}

// CTaskComplexSequence::CreateFirstSubTask(ped, progress&, repeatProgress&), inlined here.
static inline CTask* SequenceFirstSubTask(CTaskComplexSequence* seq, CPed* ped, int& progress, int& repeat) {
    if (0 == seq->tasks[progress])
        return 0;
    else
        return seq->tasks[progress]->Clone();
}
// 0x6579d0
CTask* CTaskComplexUseSequence::CreateFirstSubTask(CPed* p) {
    if (m_nSequenceIndex == -1)
        return 0;
    CTask* t = SequenceFirstSubTask(&gSequences[m_nSequenceIndex], p, field_10, field_18);
    if (nested_progress != -1 && t && t->GetTaskType() == 0x113) {
        ((CTaskComplexUseSequence*)t)->field_10 = nested_progress;
        ((CTaskComplexUseSequence*)t)->nested_progress = -1;
    }
    return t;
}

// 0x657a50
CTaskSimpleWaitUntilAreaCodesMatch::CTaskSimpleWaitUntilAreaCodesMatch(CPed* ped)
    : CTaskSimpleStandStill(1000, true, false, 8.0f) {
    m_pedToWaitFor = ped;
    if (ped)
        ped->RegisterReference((CEntity**)&m_pedToWaitFor);
}

// 0x657af0
CTaskSimpleWaitUntilAreaCodesMatch::~CTaskSimpleWaitUntilAreaCodesMatch() {
    if (m_pedToWaitFor)
        m_pedToWaitFor->CleanUpOldReference((CEntity**)&m_pedToWaitFor);
}

// stands until the ped is in the target's area (or the global override 0x9e22a4 is off)
// 0x657b50
bool CTaskSimpleWaitUntilAreaCodesMatch::ProcessPed(CPed* p) {
    if (!m_pedToWaitFor)
        return true;
    if (gEntryExitState) {
        if (!(p->m_nPedFlags & 0x100))
            return CTaskSimpleStandStill::ProcessPed(p);
        return false;
    }
    if (m_pedToWaitFor->m_areaCode == p->m_areaCode)
        return true;
    if (!(p->m_nPedFlags & 0x100))
        return CTaskSimpleStandStill::ProcessPed(p);
    return false;
}

// 0x657ba0
bool CTaskSimpleWaitUntilLeaderAreaCodesMatch::MakeAbortable(CPed* p, int b, CEvent* ev) {
    if (b == 2) {
        p->m_flags |= 1;
        return true;
    }
    return false;
}

// 0x657bc0
bool CTaskSimpleWaitUntilLeaderAreaCodesMatch::ProcessPed(CPed* p) {
    CPed* ped = p;
    bool done;
    if (!m_pedToWaitFor) {
        ped->m_flags |= 1;
        return true;
    }
    if (!gEntryExitState && m_pedToWaitFor->m_areaCode == ped->m_areaCode) {
        ped->m_flags |= 1;
        return true;
    }
    if (!(ped->m_nPedFlags & 0x100)) {
        done = CTaskSimpleStandStill::ProcessPed(p);
        if (done) {
            ped->m_flags |= 1;
            return done;
        }
    } else
        done = false;
    if (!leader_task_found) {
        CTaskManager* mgr = ped->GetIntelligence()->GetTaskManager(); // the task manager (+0x4)
        if (mgr->FindActiveTaskByType(GetTaskType())) {
            leader_task_found = 1;
            ped->m_flags &= ~1u;
        }
    }
    return done;
}

// the scripted brain table (0xca6108, 48 entries): by ped / by task
// 0x657d00
CTask* GetScriptedBrainTask(void* ped) {
    CTask* task = 0;
    for (int i = 0; i < 48; i++) {
        if (gScriptedBrains[i].ped == (CEntity*)ped) {
            task = gScriptedBrains[i].task;
            break;
        }
    }
    return task;
}

// 0x657d30
void ClearScriptedBrainByTask(CTask* task) {
    for (int i = 0; i < 48; i++) {
        if (task == gScriptedBrains[i].task) {
            if (gScriptedBrains[i].task)
                delete gScriptedBrains[i].task;
            gScriptedBrains[i].task = 0;
            if (gScriptedBrains[i].ped) {
                gScriptedBrains[i].ped->CleanUpOldReference(&gScriptedBrains[i].ped);
                gScriptedBrains[i].ped = 0;
            }
            return;
        }
    }
}

// 0x657da0
void ClearScriptedBrainByPed(CEntity* ped) {
    for (int i = 0; i < 48; i++) {
        if (ped == gScriptedBrains[i].ped) {
            if (gScriptedBrains[i].task)
                delete gScriptedBrains[i].task;
            gScriptedBrains[i].task = 0;
            if (gScriptedBrains[i].ped) {
                gScriptedBrains[i].ped->CleanUpOldReference(&gScriptedBrains[i].ped);
                gScriptedBrains[i].ped = 0;
            }
            return;
        }
    }
}

// 0x657e10
CTaskComplexUseScriptedBrain::CTaskComplexUseScriptedBrain(const char* name) {
    m_aborting = 0;
    m_currTask = 0;
    strcpy(m_Name, name);
}

// a script command event carrying a 0xe9 task stops the brain
// 0x657ec0
bool CTaskComplexUseScriptedBrain::MakeAbortable(CPed* a, int b, CEvent* e) {
    CEvent* ev = e;
    if (ev && ev->GetEventType() == 0x20) {
        CTask* t = ((CEventScriptCommand*)ev)->m_task;
        if (t && t->GetTaskType() == 0xe9) {
            m_aborting = 1;
            return false;
        }
    }
    return m_pSubTask->MakeAbortable(a, b, e);
}

// 0x657f20
CTask* CTaskComplexUseScriptedBrain::CreateNextSubTask(CPed* ped) {
    if (m_currTask) {
        ClearScriptedBrainByTask(m_currTask);
        m_currTask = 0;
    }
    if (m_pSubTask->GetTaskType() == 0x709)
        return 0;
    CTask* t = GetScriptedBrainTask(((void*)ped));
    m_currTask = t;
    if (t)
        return t->Clone();
    return new CTaskSimplePause(2000);
}

// 0x658010
CTask* CTaskComplexUseScriptedBrain::CreateFirstSubTask(CPed* ped) {
    CTask* t = GetScriptedBrainTask(((void*)ped));
    if (t) {
        m_currTask = t;
        return t->Clone();
    }
    m_currTask = 0;
    return new CTaskSimplePause(2000);
}

// a new brain task for the ped replaces the running one (when it can stop)
// 0x6580e0
CTask* CTaskComplexUseScriptedBrain::ControlSubTask(CPed* ped) {
    CTask* t = GetScriptedBrainTask(((void*)ped));
    if (t != m_currTask && m_pSubTask->MakeAbortable(ped, 1, 0)) {
        m_currTask = t;
        if (!t)
            return 0;
        return t->Clone();
    }
    return m_pSubTask;
}


// 0x658150
CTask* CTaskSimpleSetStayInSamePlace::Clone() { return new CTaskSimpleSetStayInSamePlace(m_StayInSamePlace); }

// 0x6581b0
CTask* CTaskSimpleSetKindaStayInSamePlace::Clone() { return new CTaskSimpleSetKindaStayInSamePlace(m_bKindaStayInSamePlace); }

// 0x658210
CTask* CTaskSimpleDuckToggle::Clone() { return new CTaskSimpleDuckToggle(field_8); }

// 0x658320
CTask* CTaskSimpleDie::Clone() {
    if (m_animHierarchy)
        return new CTaskSimpleDie(m_animHierarchy, m_animFlags, m_blendDelta, m_animSpeed);
    return new CTaskSimpleDie(m_animGroupId, m_animId, m_blendDelta, m_animSpeed);
}

// 0x658430
CTask* CTaskSimpleDrown::Clone() { return new CTaskSimpleDrown(); }


// 0x658540
CTask* CTaskComplexDieInCar::Clone() { return new CTaskComplexDieInCar(m_nWeaponType); }

// 0x6585c0
CTask* CTaskSimpleDrownInCar::Clone() { return new CTaskSimpleDrownInCar(); }

// 0x658610
CTask* CTaskComplexDie::Clone() {
    // Retail extracts these bit flags with logical right shifts.
    return new CTaskComplexDie(m_nWeaponType, m_nAnimGroup, m_nAnimID, m_fBlendDelta, m_fAnimSpeed, m_nFlags & 1, ((unsigned)m_nFlags >> 1) & 1,
                               m_nFallToDeathDir, ((unsigned)m_nFlags >> 2) & 1);
}

// 0x6586f0
CTask* CTaskSimpleDead::Clone() { return new CTaskSimpleDead(m_TimeOfDeathMs, (((unsigned char)field_c) >> 1) & 1); }

// 0x658770
CTask* CTaskSimpleTired::Clone() { return new CTaskSimpleTired(m_TiredDurationMs); }

// 0x6587f0
CTask* CTaskSimpleSitDown::Clone() { return new CTaskSimpleSitDown(m_sitOnStep); }

// 0x658870
CTask* CTaskSimpleSitIdle::Clone() { return new CTaskSimpleSitIdle(m_durationMs, *(bool*)&m_bSitAfterStep); }

// 0x658900
CTask* CTaskSimpleStandUp::Clone() { return new CTaskSimpleStandUp(m_sitAfterStep); }

// 0x658980
CTask* CTaskComplexSitDownThenIdleThenStandUp::Clone() {
    return new CTaskComplexSitDownThenIdleThenStandUp(m_durationMs, m_sitOnStep, m_doInstantly);
}

// 0x658a00
CTask* CTaskComplexObserveTrafficLights::Clone() { return new CTaskComplexObserveTrafficLights(); }

// 0x658a70
CTask* CTaskComplexObserveTrafficLightsAndAchieveHeading::Clone() {
    return new CTaskComplexObserveTrafficLightsAndAchieveHeading(m_nDurationInMs, m_fTargetHeading);
}

// 0x658ae0
CTask* CTaskComplexCrossRoadLookAndAchieveHeading::Clone() {
    return new CTaskComplexCrossRoadLookAndAchieveHeading(m_nDuration, m_fTargetHeading);
}

// 0x658b50
CTask* CTaskSimpleTurn180::Clone() { return new CTaskSimpleTurn180(); }

// 0x658bc0
CTask* CTaskComplexHitResponse::Clone() { return new CTaskComplexHitResponse(m_HitSide); }

// 0x658c20
CTask* CTaskComplexHitByGunResponse::Clone() { return new CTaskComplexHitByGunResponse(m_HitSide); }

// 0x658d80
CTaskComplexUseEffectRunning::CTaskComplexUseEffectRunning(C2dEffectAttractor* fx, CEntity* e) : CTaskComplexUseEffect(fx, e) { m_MoveState = 6; }

// 0x658e10
CTaskComplexUseEffectRunning::~CTaskComplexUseEffectRunning() {}

// 0x658e90
CTask* CTaskComplexUseEffectRunning::Clone() { return new CTaskComplexUseEffectRunning(m_2dFx, m_Entity); }

// 0x658f30 target: ??_GCTaskComplexUseEffectRunning@@UAEPAXI@Z

// 0x658fc0
CTaskComplexUseEffectSprinting::CTaskComplexUseEffectSprinting(C2dEffectAttractor* fx, CEntity* e) : CTaskComplexUseEffect(fx, e) { m_MoveState = 7; }

// 0x659050
CTaskComplexUseEffectSprinting::~CTaskComplexUseEffectSprinting() {}

// 0x6590d0
CTask* CTaskComplexUseEffectSprinting::Clone() { return new CTaskComplexUseEffectSprinting(m_2dFx, m_Entity); }

// 0x659170 target: ??_GCTaskComplexUseEffectSprinting@@UAEPAXI@Z

// 0x659200
CTask* CTaskComplexWaitAtAttractor::Clone() { return new CTaskComplexWaitAtAttractor(m_attractor, m_slot); }

// 0x659270
CTask* CTaskComplexUseAttractor::Clone() { return new CTaskComplexUseAttractor(m_attractor); }

// 0x6592d0
CTask* CTaskComplexWaitForDryWeather::Clone() { return new CTaskComplexWaitForDryWeather(); }

// 0x659320
CTask* CTaskComplexWaitForBus::Clone() { return new CTaskComplexWaitForBus(); }

// 0x659390
CTask* CTaskSimpleWaitForBus::Clone() { return new CTaskSimpleWaitForBus(); }

// 0x659400
CTask* CTaskSimpleWaitForPizza::Clone() { return new CTaskSimpleWaitForPizza(); }

// 0x659510
CTask* CTaskComplexUsePairedAttractor::Clone() { return new CTaskComplexUsePairedAttractor(m_Attractor); }

// 0x659590
CTask* CTaskComplexAttractorPartnerWait::Clone() { return new CTaskComplexAttractorPartnerWait(m_IsLeader, field_10); }

// 0x659600
CTask* CTaskComplexUseAttractorPartner::Clone() { return new CTaskComplexUseAttractorPartner(m_IsLeader, m_CurrentFxPair); }

// 0x659670
CTask* CTaskComplexUseScriptedAttractor::Clone() { return new CTaskComplexUseScriptedAttractor(m_attractor); }

// 0x6596d0
CTask* CTaskComplexOnFire::Clone() { return new CTaskComplexOnFire(); }

// 0x659720
CTask* CTaskSimplePlayerOnFire::Clone() { return new CTaskSimplePlayerOnFire(); }

// emitted with the vtable in the ctor's unit

// 0x659870
CTask* CTaskComplexUseClosestFreeScriptedAttractor::Clone() { return new CTaskComplexUseClosestFreeScriptedAttractor(4); }

// 0x6598d0
CTask* CTaskComplexUseMobilePhone::Clone() { return new CTaskComplexUseMobilePhone(m_Duration); }

// 0x6599f0
CTask* CTaskComplexUseSequence::Clone() {
    CTaskComplexUseSequence* t = new CTaskComplexUseSequence(m_nSequenceIndex);
    t->field_10 = field_10; // sic: no null check
    t->nested_progress = nested_progress;
    return t;
}

// 0x659a80
CTask* CTaskSimpleWaitUntilAreaCodesMatch::Clone() { return new CTaskSimpleWaitUntilAreaCodesMatch(m_pedToWaitFor); }

// 0x659b30
CTask* CTaskComplexUseScriptedBrain::Clone() { return new CTaskComplexUseScriptedBrain(m_Name); }

// 0x659bf0
bool CTaskSimpleHitFromFront::IsInterruptable(void* p) { return false; }

// emits the out-of-line copy of ??_GCTaskSimpleHitByGunFromRight (0x659dd0): its ctor is inline here
#pragma inline_depth(0)
CTask* EmitHitByGunFromRight(int k) { // not in the original: only makes the compiler emit the copy
    if (k == 0) return new CTaskSimpleHitByGunFromRight();
    return 0;
}
#pragma inline_depth()

// the deleting dtors (slot 0) of the classes above
// 0x659c80 target: ??_GCTaskSimpleHitFromFront@@UAEPAXI@Z
// 0x659cb0 target: ??_GCTaskSimpleHitFromBack@@UAEPAXI@Z
// 0x659ce0 target: ??_GCTaskSimpleHitFromLeft@@UAEPAXI@Z
// 0x659d10 target: ??_GCTaskSimpleHitFromRight@@UAEPAXI@Z
// 0x659dd0 target: ??_GCTaskSimpleHitByGunFromRight@@UAEPAXI@Z
// 0x659e00 target: ??_GCTaskSimpleStandStill@@UAEPAXI@Z

// 0x659f30
void CTaskSimpleDie::StartDeathAnim(CPed* p) {
    CPed* ped = p;
    if (m_animHierarchy)
        m_animAssociation = CAnimManager::BlendAnimation(ped->m_rwObject, m_animHierarchy, m_animFlags, m_blendDelta);
    else
        m_animAssociation = CAnimManager::BlendAnimation(ped->m_rwObject, m_animGroupId, m_animId, m_blendDelta);
    m_animAssociation->SetFinishCallback(DieAnimFinishCallback, this);
    m_animAssociation->flags &= ~8;
    if (m_animSpeed > 0.0f)
        m_animAssociation->speed = m_animSpeed;
    ped->ResetPedStateAndMovement();
    ped->m_fHealth = 0.0f;
    ped->StopNonPartialAnims();
    ped->m_nDeathTimeMS = gTimeMs;
}

// 0x65a040 target: ??_GCTaskComplexDieInCar@@UAEPAXI@Z

// 0x651fd0
CTask* CTaskComplexDieInCar::CreateSubTask(int type, CPed* ped) {
    CTask* task = 0;
    switch (type) {
        case 0x2c5:
            task = new CTaskSimpleCarDrive(ped->m_pVehicle, 0, 0);
            break;
        case 0x2c1:
            task = new CTaskComplexLeaveCarAndDie(ped->m_pVehicle, 0, 0);
            break;
        case 0xd6:
            if (ped->m_pVehicle->IsDriver(ped))
                task = new CTaskSimpleDieInCar(0, 0xbb);
            else
                task = new CTaskSimpleDieInCar(0, 0xbc);
            break;
        case 0x516:
            task = 0;
            break;
    }
    return task;
}

// the other occupants are told of the death (event 9), then out of the car and die, or sit dead
// 0x65a070
CTask* CTaskComplexDieInCar::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    ped->SetPedState(0x36);
    CEvent* ev = ped->GetIntelligence()->GetEventHandler()->history.GetCurrentEvent();
    if (ev && ev->GetEventType() == 9) {
        CPed* driver = ped->m_pVehicle->m_driver;
        if (driver && driver != ped) {
            CEvent* e = ev->Clone();
            ((CEventEditableResponse*)e)->m_bAddToEventGroup = 0;
            driver->GetIntelligence()->GetEventGroup()->Add(e, false);
            delete e;
        }
        for (int i = 0; i < ped->m_pVehicle->m_nMaxPassengers; i++) {
            CPed* pass = ped->m_pVehicle->m_passengers[i];
            if (pass && pass != ped) {
                CEvent* e = ev->Clone();
                ((CEventEditableResponse*)e)->m_bAddToEventGroup = 0;
                pass->GetIntelligence()->GetEventGroup()->Add(e, false);
                delete e;
            }
        }
    }
    if ((ped->m_nFourthPedFlags & 0x80) || m_nWeaponType == 0x33 ||
        ped->m_pVehicle->m_nVehicleSubType == 4 || ped->m_pVehicle->m_nVehicleSubType == 3)
        return CreateSubTask(0xd6, ped);
    if (ped->m_pVehicle->CanPedStepOutCar(0))
        return CreateSubTask(0x2c1, ped);
    if (ped->m_pVehicle->GetVehicleAppearance() == 1 && ped->m_pVehicle->m_driver == ped) {
        StopVehicle(ped->m_pVehicle);
        timer.start = gTimeMs;
        timer.length = 2000;
        timer.set = 1;
        return CreateSubTask(0x2c5, ped);
    }
    return CreateSubTask(0xd6, ped);
}

// after the 2 s drive: out of the car and die (or the sub task 0xd6)
static inline bool TaskTimerOut(CTaskTimer& t) {
    if (t.set) {
        if (t.reset) {
            t.start = gTimeMs;
            t.reset = false;
        }
        return t.start + t.length <= gTimeMs;
    }
    return false;
}

// 0x65a370
CTask* CTaskComplexDieInCar::ControlSubTask(CPed* p) {
    CPed* ped = p;
    CTask* t = m_pSubTask;
    if (t->GetTaskType() == 0x2c5 && TaskTimerOut(timer)) {
        if (ped->m_createdBy != 2 && !ped->m_pVehicle->CanPedStepOutCar(0))
            return CreateSubTask(0xd6, ped);
        return CreateSubTask(0x2c1, ped);
    }
    return t;
}

// 0x65a490
CTask* CTaskComplexDieInCar::CreateNextSubTask(CPed* p) {
    CTask* next = 0;
    switch (m_pSubTask->GetTaskType()) {
        case 0x2c1:
            if (p->m_pVehicle && (p->m_nPedFlags & 0x100)) {
                next = CreateSubTask(0xd6, p);
                break;
            }
        case 0xd6:
            next = 0;
            break;
    }
    return next;
}

// 0x65a4f0 target: ??_GCTaskSimpleDrown@@UAEPAXI@Z
// 0x65a5f0 target: ??_GCTaskSimpleTired@@UAEPAXI@Z

// 0x65a620
bool CTaskSimpleTired::ProcessPed(CPed* ped) {
    if (!m_TiredAnim)
        StartAnim(ped);
    if (TaskTimerOut(m_Timer)) {
        MakeAbortable(ped, 0, 0);
        return true;
    }
    return false;
}

// 0x65a6f0
void CTaskSimpleSitDown::StartAnim(CPed* p) {
    CPed* ped = p;
    CAnimBlendAssociation* a;
    if (m_sitOnStep)
        a = CAnimManager::BlendAnimation(ped->m_rwObject, 0x35, 0x134, 4.0f);
    else
        a = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x94, 4.0f);
    m_anim = a;
    a->SetFinishCallback(CTaskSimpleSitDown::FinishAnimSitDownCB, this);
}

// 0x65af00
void CTaskSimpleTurn180::StartTurnAnim(CPed* p) {
    CAnimBlendAssociation* a = CAnimManager::BlendAnimation(p->m_rwObject, 0, 0x88, 4.0f);
    field_c = a;
    a->SetFinishCallback(CTaskSimpleTurn180::FinishAnimTurn180CB, this);
}


// 0x65af70
CTask* CTaskComplexHitResponse::CreateFirstSubTask(CPed* p) {
    switch (m_HitSide) {
        case 0:
            return new CTaskSimpleHitFromFront();
        case 1:
            return new CTaskSimpleHitFromLeft();
        case 2:
            return new CTaskSimpleHitFromBack();
        case 3:
            return new CTaskSimpleHitFromRight();
    }
    return 0;
}

// 0x65b150 target: ??_GCTaskComplexSunbathe@@UAEPAXI@Z

// keeps the anim blocks referenced once loaded (requests them until then); out of the sun: stop
// 0x65b180
CTask* CTaskComplexSunbathe::ControlSubTask(CPed* p) {
    CPed* ped = p;
    if (m_bAborted)
        return 0;
    if (!m_bBeachAnimsReferenced) {
        if (m_pBeachAnimBlock->isLoaded) {
            CAnimManager::AddAnimBlockRef(m_BeachAnimBlockIndex);
            m_bBeachAnimsReferenced = 1;
        } else
            RequestModel(m_BeachAnimBlockIndex + 25575, 8);
    }
    if (!m_bSunbatheAnimsReferenced && ShouldLoadSunbatheAnims()) {
        if (m_pSunbatheAnimBlock->isLoaded) {
            CAnimManager::AddAnimBlockRef(m_SunbatheAnimBlockIndex);
            m_bSunbatheAnimsReferenced = 1;
        } else
            RequestModel(m_SunbatheAnimBlockIndex + 25575, 8);
    }
    if (field_d) {
        ped->m_pedIK.m_flags |= 8;
        ped->m_nThirdPedFlags |= 0x100000;
    }
    if (!(unsigned char)IsSunbathingWeather()) {
        if (sunbathe_time.set) {
            sunbathe_time.reset = 1;
            // matching-only: volatile load keeps the reset store before the time read
            int elapsed = *(volatile unsigned*)&gTimeMs - sunbathe_time.start;
            sunbathe_time.length -= elapsed;
        }
        if (m_pSubTask->GetTaskType() == 0x1a2)
            m_pSubTask->MakeAbortable(p, 0, 0);
    }
    return m_pSubTask;
}

// 0x65b270
CTask* CTaskComplexSunbathe::CreateSubTask(int type, CPed* p) {
    if (m_pSubTask && m_pSubTask->GetTaskType() == type)
        return m_pSubTask;
    switch (type) {
        case 0x1ad: {
            int anim;
            if (anim_variant == 0)
                anim = RandomRange(0, 3) + 254;
            else if (anim_variant == 2)
                anim = RandomRange(0, 3) + 257;
            else
                anim = 0x1ad;
            return new CTaskSimpleRunAnim(0x30, anim, 4.0f, 0x1ad, "idle sunbathing", 1);
        }
        case 0xca:
            if ((!m_pSunbatheAnimBlock->isLoaded && ShouldLoadSunbatheAnims()) || !m_pBeachAnimBlock->isLoaded)
                return new CTaskSimplePause(10000);
            return new CTaskSimplePause(RandomRange(1000, 5000));
        case 0x1a2: {
            int v = anim_variant;
            int time;
            if (!m_pSunbatheAnimBlock->isLoaded || (v != 0 && v != 2))
                time = sunbathe_time.GetTimeLeft() + 1000;
            else {
                int hi = sunbathe_time.GetTimeLeft() + 1000 < 12001 ? sunbathe_time.GetTimeLeft() + 1000 : 12000;
                time = RandomRange(3000, hi);
            }
            return new CTaskSimpleRunTimedAnim(0x2f, v + 239, 4.0f, -4.0f, time, 0x1a2, "sunbathe", 1);
        }
        case 0x1ac:
            return new CTaskSimpleRunAnim(0x30, anim_variant + 244, 4.0f, 0x1ac, "start sunbathing", 1);
        case 0x1ae:
            return new CTaskSimpleRunAnim(0x30, anim_variant + 249, 4.0f, 0x1ae, "stop sunbathing", 0);
        case 0x516:
            return 0;
    }
    return 0;
}

// 0x65ba00
CTask* CTaskComplexWaitForBus::CreateFirstSubTask(CPed* p) { return new CTaskSimpleWaitForBus(); }

// 0x65baa0 target: ??_GCTaskSimpleWaitForPizza@@UAEPAXI@Z

// 0x65ce70
CTask* CTaskComplexSunbathe::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    if (ped->m_pedType == 0x16 || ped->m_pedType == 5)
        gInterestingEvents.Add(2, ped);
    CTask* r = 0;
    int now = gTimeMs;
    switch (m_pSubTask->GetTaskType()) {
        case 0xca:
            if (!field_d) {
                if (m_pSunbatheAnimBlock->isLoaded && m_pBeachAnimBlock->isLoaded) {
                    if (!m_pSubTask || m_pSubTask->GetTaskType() != 0x1ac)
                        return new CTaskSimpleRunAnim(0x30, anim_variant + 244, 4.0f, 0x1ac, "start sunbathing", 1);
                    return m_pSubTask;
                }
                goto keepGetUp;
            }
            if (!ShouldLoadSunbatheAnims() || !m_pSunbatheAnimBlock->isLoaded)
                goto keepGetUp2;
            break;
        default:
            return r;
        case 0x1a2:
            if (!m_pSunbatheAnimBlock->isLoaded)
                return CreateSubTask(0xca, p);
            if ((unsigned char)IsSunbathingWeather() && !sunbathe_time.IsOutOfTime() && (anim_variant == 0 || anim_variant == 2))
                return CreateSubTask(0x1ad, p);
            break;
        case 0x1ac:
            if (m_pBeachAnimBlock->isLoaded) {
                int len = RandomRange(20000, 100000);
                sunbathe_time.start = now;
                sunbathe_time.length = len;
                sunbathe_time.set = 1;
                r = CreateSubTask(0x1a2, p);
                field_d = 1;
                return r;
            }
        keepGetUp2:
            if (!m_pSubTask)
                return 0;
            if (m_pSubTask->GetTaskType() != 0x516)
                return 0;
            return m_pSubTask;
        case 0x1ad:
            if (m_pBeachAnimBlock->isLoaded)
                return CreateSubTask(0x1a2, p);
        keepGetUp:
            if (!m_pSubTask || m_pSubTask->GetTaskType() != 0x516)
                return 0;
            return m_pSubTask;
        case 0x1ae:
            if (!m_pSubTask || m_pSubTask->GetTaskType() != 0x516)
                r = 0;
            else
                r = m_pSubTask;
            field_d = 0;
            return r;
    }
    return CreateSubTask(0x1ae, p);
}

// picks the anim variant (by ped type / model, randomly), requests the anim blocks, then starts
// 0x65d1c0
CTask* CTaskComplexSunbathe::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    rand();
    if (ped->m_pedType == 5) {
        float r = (float)((rand() & 0xffff) * (1.0 / 32768.0));
        anim_variant = 2 - (int)(r * -3.0);
    } else if (IsSunbather(ped->m_modelIndex))
        anim_variant = rand() < 0x3fff;
    else
        anim_variant = 1;
    if (!m_pBeachAnimBlock->isLoaded)
        RequestModel(m_BeachAnimBlockIndex + 25575, 8);
    if (!m_pSunbatheAnimBlock->isLoaded)
        RequestModel(m_SunbatheAnimBlockIndex + 25575, 8);
    field_d = 0;
    bool sun = ShouldLoadSunbatheAnims();
    if (m_bStartStanding && sun) {
        if (!m_pTowel && m_pSunbatheAnimBlock->isLoaded) {
            if (m_pSubTask && m_pSubTask->GetTaskType() == 0x1ac)
                return m_pSubTask;
            int anim = anim_variant + 244;
            return new CTaskSimpleRunAnim(0x30, anim, 4.0f, 0x1ac, "start sunbathing", 1);
        }
        return CreateSubTask(0xca, p);
    }
    if (!sun && !m_pBeachAnimBlock->isLoaded)
        return 0;
    if (!m_pBeachAnimBlock->isLoaded) {
        if (sun)
            return CreateSubTask(0xca, p);
        return 0;
    }
    sunbathe_time.start = gTimeMs;
    float r2 = (float)((rand() & 0xffff) * (1.0 / 32768.0));
    sunbathe_time.length = 20000 - (int)(r2 * -80000.0);
    sunbathe_time.set = 1;
    field_d = 1;
    return CreateSubTask(0x1a2, p);
}

static CTaskManager* TaskMgrOf(CPed* ped) { return &ped->m_intelligence->m_TaskMgr; }

// 0x65bc10
void CTaskComplexUsePairedAttractor::SeekPartnership(CPed* ped) {
    CScriptedEffectPairs* recs = GetScriptedEffectPairs((C2dEffectAttractor*)m_Attractor->m_Fx);
    if (recs->NumPairs > 0) {
        int i = 0;
        do {
            int slot = (slot_index + 4 + i) % 4;
            CScriptedEffectPair* rec = &recs->Pairs[slot];
            if (rec->Effects[0].Effect != -1 && rec->Effects[1].Effect != -1) {
                char* fx = gScriptAttractors[rec->Effects[1].Effect];
                CPed* other = GetPedAttractorManager()->GetPedUsingEffect((C2dEffectAttractor*)fx, 0);
                if (other) {
                    CTaskComplexUsePairedAttractor* t = (CTaskComplexUsePairedAttractor*)TaskMgrOf(other)->FindActiveTaskByType(0xf6);
                    if (t && !t->m_Partner && !m_Partner) {
                        slot_index = slot;
                        m_Partner = other;
                        other->RegisterReference((CEntity**)&m_Partner);
                        we_lead = 1;
                        field_18 = rec;
                        t->m_Partner = ped;
                        ped->RegisterReference((CEntity**)&t->m_Partner);
                        t->we_lead = 0;
                        t->field_18 = rec;
                    }
                }
            }
            i++;
        } while (i < 4);
    }
}

// 0x65bd10
CTask* CTaskComplexUsePairedAttractor::ControlSubTask(CPed* ped) {
    CTask* sub = m_pSubTask;
    int type = sub->GetTaskType();
    if (type == 0xf7) {
        if (!m_Partner)
            goto abort;
        if (TaskMgrOf(m_Partner)->FindActiveTaskByType(0xf6)) {
            if (TaskMgrOf(m_Partner)->FindActiveTaskByType(0xf7))
                return sub;
            if (TaskMgrOf(m_Partner)->FindActiveTaskByType(0xf8))
                return sub;
        }
    } else if (type == 0xf8) {
        if (!m_Partner) {
            we_lead = 0;
            field_18 = 0;
        } else {
            if (!TaskMgrOf(m_Partner)->FindActiveTaskByType(0xf6)) {
                ClearPartnership();
                goto abort;
            }
            if (!TaskMgrOf(m_Partner)->FindActiveTaskByType(we_lead ? 0xf8 : 0xf7))
                return sub;
        }
    } else {
        if (type != 0xf9)
            return sub;
        if (!m_Partner) {
            SeekPartnership(ped);
            if (!m_Partner)
                return sub;
        }
        if (!field_18->UsePartnerImmediately)
            return sub;
        m_pSubTask->MakeAbortable(ped, 0, 0);
        return sub;
    }
    m_pSubTask->MakeAbortable(ped, 0, 0);
    return sub;
abort:
    m_pSubTask->MakeAbortable(ped, 0, 0);
    return sub;
}

// 0x65be70
CTaskComplex* CTaskComplexUsePairedAttractor::CreateSubTask(int type, CPed* ped) {
    switch (type) {
        case 0xf9:
            if (m_Partner) {
                m_Partner->CleanUpOldReference((CEntity**)&m_Partner);
                m_Partner = 0;
            }
            we_lead = 0;
            field_18 = 0;
            return new CTaskComplexUseScriptedAttractor(m_Attractor);
        case 0xf7:
            if (!we_lead)
                TaskMgrOf(m_Partner)->FindActiveTaskByType(0xf6);
            return new CTaskComplexUseAttractorPartner(we_lead, field_18);
        case 0xf8:
            if (!we_lead)
                TaskMgrOf(m_Partner)->FindActiveTaskByType(0xf6);
            return new CTaskComplexAttractorPartnerWait(we_lead, field_18);
        case 0x516:
            GetPedAttractorManager()->BroadcastDeparture(ped, m_Attractor);
            break;
    }
    return 0;
}

// 0x65c060
CTask* CTaskComplexAttractorPartnerWait::CreateFirstSubTask(CPed* ped) {
    int seq = m_IsLeader ? field_10->Effects[0].WaitingTask : field_10->Effects[1].WaitingTask;
    return new CTaskComplexUseSequence(seq);
}

// 0x65c140
CTask* CTaskComplexUseAttractorPartner::CreateFirstSubTask(CPed* ped) {
    int seq = m_IsLeader ? m_CurrentFxPair->Effects[0].PartnerTask : m_CurrentFxPair->Effects[1].PartnerTask;
    return new CTaskComplexUseSequence(seq);
}

// the sequence of the script effect this attractor is on
// 0x65c220
CTask* CTaskComplexUseScriptedAttractor::CreateFirstSubTask(CPed* ped) {
    for (int i = 0; i < 0x40; i++) {
        if (gScriptAttractors[i] == m_attractor->m_Fx)
            return new CTaskComplexUseSequence(gScrIds[i]);
    }
    return 0;
}

// 0x65d400
CTask* CTaskComplexUsePairedAttractor::CreateNextSubTask(CPed* ped) {
    CTaskComplexUseScriptedAttractor* t = 0;
    int type = m_pSubTask->GetTaskType();
    if (type != 0xf7) {
        if (type == 0xf8) {
            if (m_Partner) {
                if (!we_lead)
                    TaskMgrOf(m_Partner)->FindActiveTaskByType(0xf6);
                return new CTaskComplexUseAttractorPartner(we_lead, field_18);
            }
            we_lead = 0;
            field_18 = 0;
        } else {
            if (type != 0xf9)
                return 0;
            field_20++;
            if (m_Partner) {
                if (!we_lead)
                    TaskMgrOf(m_Partner)->FindActiveTaskByType(0xf6);
                return new CTaskComplexAttractorPartnerWait(we_lead, field_18);
            }
            if (!gScrFlags_cc5ed0[GetEffectIndex((C2dEffectAttractor*)m_Attractor->m_Fx)]) {
                GetPedAttractorManager()->BroadcastDeparture(ped, m_Attractor);
                return 0;
            }
            if (m_Partner) {
                m_Partner->CleanUpOldReference((CEntity**)&m_Partner);
                m_Partner = 0;
            }
            we_lead = 0;
            field_18 = 0;
        }
        return new CTaskComplexUseScriptedAttractor(m_Attractor);
    }
    int next;
    if (we_lead) {
        slot_index = (slot_index + 5) % 4;
        if (we_lead) {
            next = field_18->Effects[0].PartnerUseMode;
            goto have;
        }
    }
    next = field_18->Effects[1].PartnerUseMode;
have:
    if (next == 0)
        GetPedAttractorManager()->BroadcastDeparture(ped, m_Attractor);
    else if (next == 1) {
        if (m_Partner) {
            m_Partner->CleanUpOldReference((CEntity**)&m_Partner);
            m_Partner = 0;
        }
        we_lead = 0;
        field_18 = 0;
        t = new CTaskComplexUseScriptedAttractor(m_Attractor);
    }
    if (m_Partner) {
        m_Partner->CleanUpOldReference((CEntity**)&m_Partner);
        m_Partner = 0;
    }
    we_lead = 0;
    field_18 = 0;
    return (CTask*)t;
}

// 0x65d6c0
CTask* CTaskComplexUsePairedAttractor::CreateFirstSubTask(CPed* ped) {
    if (m_Partner) {
        m_Partner->CleanUpOldReference((CEntity**)&m_Partner);
        m_Partner = 0;
    }
    we_lead = 0;
    field_18 = 0;
    return new CTaskComplexUseScriptedAttractor(m_Attractor);
}


// Cases inferred from the two tasks CreateSubTask can produce. Keep the
// assignments separate to match the four-byte stack slot MSVC leaves behind.
// 0x65c320
CTask* CTaskComplexOnFire::CreateNextSubTask(CPed* p) {
    CTask* next = 0;
    switch (m_pSubTask->GetTaskType()) {
        case 0x38f:
            next = 0;
            break;
        case 0xd9:
            next = 0;
            break;
    }
    return next;
}


// 0x65c340
CTask* CTaskComplexOnFire::CreateFirstSubTask(CPed* p) {
    return new CTaskComplexSmartFleeEntity((CEntity*)FindPlayerPed(-1), 0, 1000.0f, 100000, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
}

// a fireproof ped puts its fire out; burning: screams, and the fire's creator gets the damage event
// 0x65c3c0
CTask* CTaskComplexOnFire::ControlSubTask(CPed* p) {
    CPed* ped = p;
    CTask* sub = m_pSubTask;
    if ((ped->m_physicalFlags & 0x100) && ped->m_pFire)
        ped->m_pFire->Extinguish();
    if (m_pSubTask->GetTaskType() == 0x38f) {
        if (!ped->m_pFire) {
            if (m_pSubTask->MakeAbortable(p, 1, 0))
                return 0;
        } else {
            if (CLocalisation::PedsOnFire())
                ped->Say(0x15a, 0, 0.1f, 0, 0, 0);
            float out[3];
            out[0] = 0.0f;
            out[1] = 0.0f;
            *(int*)&out[2] = 0;
            CTaskComplexOnFire::ComputeFireDamage(ped, out);
            if (*(char*)&out[2] && m_pSubTask->MakeAbortable(p, 1, 0)) {
                void* t = CreateSubTask(0xd9);
                CEventHandler::RegisterKill(ped, ped->m_pFire->m_EntityStartedFire, 0x12, 0);
                return (CTask*)t;
            }
        }
    }
    return sub;
}

// 0x65c4c0 target: ??_GCTaskSimplePlayerOnFire@@UAEPAXI@Z

// 0x65c520
CTask* CTaskSimpleIKManager::Clone() {
    CTaskSimpleIKManager* m = new CTaskSimpleIKManager();
    for (int i = 0; i < 4; i++) {
        if (m_IKChainTasks[i]) {
            CTaskSimpleIKChain* t = (CTaskSimpleIKChain*)m_IKChainTasks[i]->Clone();
            if (i < 0) { // the inlined add-chain's "any free slot" path (never taken here)
                for (int j = 0; j < 4; j++) {
                    if (!m->m_IKChainTasks[j]) {
                        m->m_IKChainTasks[j] = t;
                        break;
                    }
                }
            } else
                m->m_IKChainTasks[i] = t;
        }
    }
    return m;
}

// 0x65c5f0
void CTaskSimpleIKManager::BlendSlotOut(int slot, int time) {
    CTaskSimpleIKChain* c = m_IKChainTasks[slot];
    if (!c->m_IsBlendingOut) {
        if (c->m_Duration == -1)
            c->m_Duration = 0;
        c->m_EndTime = gTimeMs + time;
        c->m_IsBlendingOut = 1;
    }
}

// emitted with the vtables in the ctors' units
// 0x65c770 target: ??_GCTaskSimpleTriggerLookAt@@UAEPAXI@Z

// uses the closest free script attractor (with an effect task of the wanted kind)
// 0x65c840
CTask* CTaskComplexUseClosestFreeScriptedAttractor::CreateFirstSubTask(CPed* ped) {
    char* fx = FindClosestScriptAttractor(ped);
    if (!fx)
        return 0;
    gInterestingEvents.Add(3, ped);
    switch (field_c) {
        case 4:
            return new CTaskComplexUseEffect((C2dEffectAttractor*)fx, 0);
        case 6:
            return new CTaskComplexUseEffectRunning((C2dEffectAttractor*)fx, 0);
        case 7:
            return new CTaskComplexUseEffectSprinting((C2dEffectAttractor*)fx, 0);
    }
    return new CTaskComplexUseEffect((C2dEffectAttractor*)fx, 0);
}

// 0x65c9d0 target: ??_GCTaskComplexUseMobilePhone@@UAEPAXI@Z

// releases the script sequence (flushed once unused and closed)
// 0x65ca60
CTaskComplexUseSequence::~CTaskComplexUseSequence() {
    if (m_nSequenceIndex != -1) {
        CTaskComplexSequence* s = &gSequences[m_nSequenceIndex];
        if (--s->m_RefCnt == 0 && s->m_bFlushTasks) {
            s->m_bFlushTasks = 0;
            s->ClearTasks();
        }
    }
}

// 0x65cad0
bool CTaskComplexUseSequence::MakeAbortable(CPed* p, int b, CEvent* e) {
    CEvent* ev = e;
    bool r = m_pSubTask->MakeAbortable(p, b, e);
    if (r && ev && ev->GetEventType() == 9 && ((CEventDamage*)ev)->response.field_8 && ((CEventDamage*)ev)->m_bAddToEventGroup) {
        CTaskComplexSequence* s = &gSequences[m_nSequenceIndex];
        if (--s->m_RefCnt == 0 && s->m_bFlushTasks) {
            s->m_bFlushTasks = 0;
            s->ClearTasks();
        }
        m_nSequenceIndex = -1;
    }
    return r;
}

// 0x65cb50 target: ??_GCTaskSimpleWaitUntilAreaCodesMatch@@UAEPAXI@Z
// 0x65cbd0 target: ??_GCTaskComplexUseScriptedBrain@@UAEPAXI@Z

// plays the death anim once; when it finished (or with anim 0xbf) the death event goes to the ped
// 0x65cc50
bool CTaskSimpleDie::ProcessPed(CPed* p) {
    CPed* ped = p;
    ped->m_pedIK.m_flags |= 8;
    if (!(m_nFlags & 1) && m_animId != 0xbf) {
        if (!m_animAssociation) {
            StartDeathAnim(p);
            ped->SetPedState(0x36);
        }
        return false;
    }
    ped->m_nFourthPedFlags |= 0x20;
    if (!(m_nFlags & 2)) {
        unsigned pf = ped->m_physicalFlags;
        if (!(pf & 0x100) && (ped->m_flags & 1) && !(pf & 0x2000)) {
            if (!(ped->m_nPedFlags & 1))
                return false;
            if (ped->m_standingOnEntity && !ped->IsPlayer() && !(((CPhysical*)ped->m_standingOnEntity)->m_physicalFlags & 4))
                return false;
        }
        CEventDeath ev(m_animId == 0x8c);
        ped->GetIntelligence()->GetEventGroup()->Add(&ev, false);
        m_nFlags |= 2;
        ped->m_nFourthPedFlags &= ~0x20u;
    }
    return false;
}

// 0x65cd70
bool CTaskSimpleDieInCar::ProcessPed(CPed* ped) { return CTaskSimpleDie::ProcessPed(ped); }

// 0x65cd80
bool CTaskSimpleDrown::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (m_bShouldExecute) {
        ped->SetPedState(0x36);
        ped->m_nPedFlags &= ~0x200u;
        if (ped == (CPed*)FindPlayerPed(-1))
            IncrementStat(0xaa, 1.0f);
        m_bShouldExecute = 0;
    }
    return CTaskSimpleDie::ProcessPed(p);
}

// 0x65ce10
bool CTaskSimpleTurn180::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (field_8) {
        ped->ResetTurnSpeed();
        return true;
    }
    if (!field_c) {
        ped->m_fHeadingChangeRate = 0.0f;
        StartTurnAnim(p);
    }
    return false;
}

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x65d760 target: ??_GCTaskComplexUseSequence@@UAEPAXI@Z
