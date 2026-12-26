// Boundary: unproven: one object by address run, but it mixes CEventSoundQuiet slots (0x5faa00-0x5faaa0,
// 0x5fab20, 0x5fc2f0, 0x5fc3a0) with CPed methods, so the file is kept whole. Named by the dominant class.

#define CEVENT_EDITABLE_DTOR_OUT_OF_LINE // the CEventSoundQuiet dtor ends by calling the base dtor 0x4b3c80 (the original does)

#include <stdlib.h>
#include "VisibilityPlugins.h"
#include "Common.h"
#include "ColourSet_577.h"
#include "Maths.h"
#include <math.h>
#include "TaskManager.h"
#include "PedGroup.h"
#include "PedIntelligence.h"
#include "Entity.h"
#include "Matrix.h"
#include <string.h>
// 0x5faa00-0x5fc40e: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "events/EventClasses.h"
#include "Ped.h"
#include "Pool.h"
#include "Weapon.h"
#include "Entity.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "Object.h"
#include "Timer.h"
#include "BaseModelInfo.h"
#include "AnimManager.h"
#include "DataGlobalsC.h"
#include "Vehicle.h"
#include "Automobile.h"
#include "PedModelInfo.h"
#include "rw_api.h"
#include "RpAtomic.h"
#include "KeyFrameTrans.h"
#include "AnimBlendAggregate.h"
#include "CarEnterExit.h"
#include "FirstAnimAssociation.h"
#include "RwHelpers.h"
#include "RwSkinLights.h"
#include "Stats.h"
#include "World.h"
#include "Acquaintance.h"
#include "PedMethods.h"

// Owner unknown: these accessors alone establish the two fields.
struct Obj_5fab90 {
    char pad_0[0xc];
    unsigned field_c;
    char pad_10[8];
    char field_18;
};
unsigned short gFlashDuration = 10000; // 0x944198 flash duration
int gFlashAlphaScale = 350; // 0x94507c flash alpha scale
char g_945080 = 1; // 0x945080 (halves the first angle)
int GetAnimHierarchy(int);              // 0x4dbc50
int GetNextAnim(int);              // 0x4e09e0
// this: the ped. Two 16-bit values at +0x504/+0x506 or +0x508/+0x50a (flag picks the pair) from the word at 0x944198
// and that word over a0; then the matrix at +0x4f8 +0x10 turns about the x axis by a random angle in -360..360.
float __CIatan2();                               // 0x8547ea (x87 args: -m[4], m[5], atan2-like)
// The bone's position into pos (in and out). b: the skin's matrices, updated first (0x400 at +0x474); without b the
// offset table through the attached matrix while the skin is not updated.

// 0x5faa00
CEventSoundQuiet::~CEventSoundQuiet() {
    if (m_entity)
        m_entity->CleanUpOldReference(&m_entity);
}

// 0x5faab0 target: ??_GCEventSoundQuiet@@UAEPAXI@Z

// 0x5faa60
int CEventSoundQuiet::GetEventType() { return 62; }

// 0x5faa70
int CEventSoundQuiet::GetLifeTime() { return 0; }

// 0x5faa80
CEntity* CEventSoundQuiet::GetSourceEntity() { return m_entity; }

// 0x5faa90
float CEventSoundQuiet::GetLocalSoundLevel() { return m_fLocalSoundLevel; }

// 0x5faaa0
bool CEventSoundQuiet::CanBeInterruptedBySameEvent() { return true; }

// 0x5fab20
int CEventSoundQuiet::GetEventPriority() { return 8; }

// 0x5fab30
float Func_5fab30() { return gCurColours.m_fIllumination * 255.0 * 0.00390625; }

// 0x5fab50
float Func_5fab50() { return gCurColours.m_fIllumination * 255.0 * 0.00390625; }

// 0x5fab70
float Func_5fab70() { return (float)(gCurColours.m_fIllumination * 255.0 * 0.00390625); }

// 0x5fab90
char __fastcall Func_5fab90(Obj_5fab90* self, int) { return self->field_18; }

// 0x5faba0
unsigned __fastcall Func_5faba0(Obj_5fab90* self, int) { return self->field_c; }

// 0x5fabe0
float CPed::DeadCode_5fabe0() { return m_vecFrictionMoveSpeed.z; }

// 0x5fabf0
void CPed::DeadCode_5fabf0(float a0) { m_vecTurnSpeed.y = a0; }

// 0x5fac00
float CPed::DeadCode_5fac00(float a0) {
    return m_vecTurnSpeed.y += a0;
}

// (CPedType::Initialise + anim offsets), "Ped Init" step
// 0x5fac50
void InitialisePed() {
    InitPedRelations();
    InitInteriorAnimOffsets();
}

// 0x5fac60
void CPed::SetPedStats(int a0) { m_pedStats = gPedStats + a0; }

// 0x5fac90
void CPed::DeleteRwObject() { CPhysical::DeleteRwObject(); }

// 0x5faca0
void CPed::SetMoveState(int a0) { m_nMoveState = a0; }

// out+0x24 = field_518 clamped to -0.3..0.3, plus 1.0 for mission peds (created by 2), else plus 1.2
// less 0.4 x the random seed / 32767
// 0x5facb0
void CPed::SetMoveAnimSpeed(CAnimBlendAssociation* out) {
    float v = this->m_pedIK.m_fSlopePitch;
    float c = v <= 0.3f ? v : 0.3f;
    if (c >= -0.3f)
        c = v <= 0.3f ? v : 0.3f;
    else
        c = -0.3f;
    if (m_createdBy == 2)
        out->speed = c + 1.0;
    else
        out->speed = c + 1.2f - m_randomSeed * 0.4f / 32767.0;
}

// clears flag 1 (+0x2e) of the clump's anims that lack flag 0x10
// 0x5fadb0
void CPed::StopNonPartialAnims() {
    for (CAnimBlendAssociation* a = (CAnimBlendAssociation*)GetAnimHierarchy(m_rwObject); a; a = GetNextAnim(a)) {
        unsigned char flag = a->flags >> 4;
        if (!(flag & 1))
            a->flags &= 0xfffe;
    }
}

// 0x5fadf0
void CPed::RestartNonPartialAnims() {
    CPed* ped = this;
    for (CAnimBlendAssociation* anim = (CAnimBlendAssociation*)GetAnimHierarchy(ped->m_rwObject); anim; anim = GetNextAnim(anim)) {
        unsigned short& flags = anim->flags;
        unsigned char flag = flags >> 4;
        if (!(flag & 1))
            flags |= 1;
    }
}

// 0x5fae60
void CPed::SetLookFlagHeading(float a0, int a1, char a2) {
    if (m_nLookTime >= gTimeMs && !a2) {
        return;
    }
    m_fLookDirection = a0;
    m_nPedFlags = m_nPedFlags & -9 | 4;
    if (m_pLookTarget) {
        m_pLookTarget->CleanUpOldReference(&m_pLookTarget);
    }
    m_pLookTarget = 0;
    m_nLookTime = 0;
    if (m_pedState != 50 && m_pedState != 58 && !(m_nPedFlags & 0x4000000)) {
        m_pedIK.m_flags &= 0xfffffffd;
    }
}

// the quadrant of dir relative to the ped's heading (+0x558): 0..3 by quarter turns from -45 degrees
// 0x5fb010
int CPed::GetDirectionQuadrant(float* dir) {
    float a = atan2f(-dir[0], dir[1]);
    a = a - m_fCurrentRotation;
    a = (a + QUARTER_PI);
    while (a < 0.0f)
        a = (a + TWO_PI);
    int q = (int)(a / HALF_PI);
    if (q > 3)
        q -= ((unsigned)(q - 4) >> 2) * 4 + 4;
    return q;
}

// 0x5fb0a0
char CPed::IsPedShootable() { return m_pedState <= 46; }

// 0x5fb100
bool CPed::CanSetPedState() {
    if (m_pedState != 54 && m_pedState != 55 && m_pedState != 63 && m_pedState != 59 && m_pedState != 57 && m_pedState != 60) {
        return true;
    }
    return false;
}

// 0x5fb160
bool CPed::CanStrafeOrMouseControl() {
    if (m_pedState != 1 && m_pedState != 9 && m_pedState != 8 && m_pedState && m_pedState != 22 && m_pedState != 16 && m_pedState != 17 && m_pedState != 41 && m_pedState != 36) {
        return false;
    }
    return true;
}

// false in a vehicle (flag 0x100), for a follower of the player's group and for peds created by 2 or 3
// 0x5fb1d0
bool CPed::CanBeRemoved() {
    if (m_nPedFlags & 0x100)
        return false;
    CPed* player = (CPed*)FindPlayerPed(-1);
    CPedGroupMembership* membership = &gPedGroups[player->m_playerData->m_nPlayerGroup].membership;
    if (membership->IsFollower(this))
        return false;
    unsigned int created = (unsigned char)m_createdBy;
    if (--created == 0)
        goto return_true;
    if (--created == 0)
        return false;
    if (--created == 0)
        return false;
return_true:
    return true;
}

// destroys the clump at +0x4fc (model ref dropped, skin anims removed) and clears the byte at *+0x500
// 0x5fb220
bool CPed::CanBeDeleted() {
    switch ((unsigned char)m_createdBy) {
    case 1:
        return true;
    case 2:
        return false;
    case 3:
        return false;
    default:
        return true;
    }
}

// 0x5fb240
void CPed::RemoveHeadClump() {
    void* clump = m_pGogglesObject;
    if (!clump)
        return;
    GetClumpModelInfo((RpClump*)clump)->RemoveRef();
    void* a = GetFirstAtomic(m_pGogglesObject);
    bool hasSkin = a ? (RpSkinGeometryGetSkin(((RpAtomic*)a)->geometry) != 0) : false;
    if (hasSkin)
        RpClumpForAllAtomics((RpClump *)m_pGogglesObject, AtomicRemoveAnimFromSkin, 0);
    RpClumpDestroy((RpClump *)m_pGogglesObject);
    m_pGogglesObject = 0;
    if (m_pGogglesState) {
        *m_pGogglesState = 0;
        m_pGogglesState = 0;
    }
}

// 0x5fb2d0
int CPed::GetWeaponSlot(int a0) { return GetWeaponInfo(a0, 1)->slot; }

// the muzzle flash atomic (+0x4f8) for the left (+0x508) or right (+0x504) hand: alpha from the time
// left (scaled, at most 255; 0 when none), render flag 4; a used-up time (0) becomes -1
// 0x5fb4e0
void CPed::SetGunFlashAlpha(char left) {
    short t = left ? this->m_nWeaponGunflashAlphaMP2 : this->m_nWeaponGunflashAlphaMP1;
    void* fr = this->m_pGunflashObject;
    if (!fr)
        return;
    if (this->m_nWeaponGunflashAlphaMP1 < 0 && this->m_nWeaponGunflashAlphaMP2 < 0)
        return;
    char* a = (char*)GetFirstObject(fr);
    if (a) {
        float v = (float)(t * gFlashAlphaScale / (int)gFlashDuration);
        if (v > 255.0)
            v = 255.0f;
        int alpha = (int)v;
        if (t <= 0)
            alpha = 0;
        SetAtomicAlpha(a, alpha);
        a[2] = 4;
    }
    if (!left) {
        if (this->m_nWeaponGunflashAlphaMP1 == 0)
            this->m_nWeaponGunflashAlphaMP1 = -1;
    } else if (this->m_nWeaponGunflashAlphaMP2 == 0) {
        this->m_nWeaponGunflashAlphaMP2 = -1;
    }
}

// the muzzle flash atomic hidden again (render flags 0, alpha 0)
// 0x5fb5d0
void CPed::ResetGunFlashAlpha() {
    void* fr = this->m_pGunflashObject;
    if (!fr)
        return;
    char* a = (char*)GetFirstObject(fr);
    if (!a)
        return;
    a[2] = 0;
    SetAtomicAlpha(a, 0);
}

// CMaths::Min: the inline call gives the original's clamp blocks
static inline float Min_5fb600(float a, float b) { return a < b ? a : b; }
// the ped's bike skill 0..1: a player's stat 0xe5 / 1000 (at most 1), else 1 for ped type +0x484 2
// 0x5fb600
float CPed::GetBikeRidingSkill() {
    float skill = 0.0f;
    if (this->m_playerData)
        skill = Min_5fb600(1.0f, (float)(GetStatValue(0xe5) / 1000.0));
    else if (m_createdBy == 2)
        skill = 1.0f;
    return skill;
}

static inline RwMatrix* BoneMatrix_5fb(void* hier, int tag) {
    int i = RpHAnimIDGetIndex((RpHAnimHierarchy *)hier, tag);
    return RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)hier) + i;
}
// one twist-bone pass of 0x5fb660: twist = parent the copy of bone `src`, relative to bone `ref`,
// with the Euler angles (order 0x15) round-tripped (the first halved while 0x945080)
static __forceinline void TwistPass_5fb(CMatrix& a, CMatrix& ref, CMatrix& refInv) {
    a = refInv * a;
    float x, y, z;
    a.ConvertToEulerAngles(&x, &y, &z, 0x15);
    if (g_945080)
        x = (float)(x * 0.5);
    a.ConvertFromEulerAngles(x, y, z, 0x15);
    a = ref * a;
    a.UpdateRW();
}
// the two twist bones (tags 0x12e from 0x20 relative to 0x1f, 0x12d from 0x16 relative to 0x15) of a
// skinned clump's hierarchy
// 0x5fb660
void FixClumpTwistBones(RwObject* clump) {
    void* hier = GetAnimHierarchyFromSkinClump(((void*)clump));
    RwMatrix* tw = BoneMatrix_5fb(hier, 0x12e);
    memcpy(tw, BoneMatrix_5fb(hier, 0x20), 0x40);
    CMatrix a(tw, false);
    CMatrix ref(BoneMatrix_5fb(hier, 0x1f), false);
    CMatrix refInv = InvertByValue(&ref);
    TwistPass_5fb(a, ref, refInv);
    tw = BoneMatrix_5fb(hier, 0x12d);
    memcpy(tw, BoneMatrix_5fb(hier, 0x16), 0x40);
    a.Attach(tw, false);
    ref.Attach(BoneMatrix_5fb(hier, 0x15), false);
    refInv = InvertByValue(&ref);
    TwistPass_5fb(a, ref, refInv);
    refInv.~CMatrix();
    ref.~CMatrix();
    a.~CMatrix();
}

// 0x5fb980
void CPed::SetLookTimer(int a0) {
    if (gTimeMs > m_nLookTime) {
        m_nLookTime = gTimeMs + a0;
        return;
    }
}

// 0x5fb9a0
bool CPed::IsPlayer() {
    if (m_pedType && m_pedType != 1) {
        return false;
    }
    return true;
}

// 0x5fba40
void CPed::ResetTurnSpeed() { m_fHeadingChangeRate = m_pedStats->m_fHeadingChangeRate; }

// 0x5fba50
void Func_5fba50(CAnimBlendAssociation* a0, void* p1) {
    CPed* ped = (CPed*)p1;
    ped->m_fHeadingChangeRate = ped->m_pedStats->m_fHeadingChangeRate;
}

// re-sets the model (index -1 first, so it is set up again), state 1 unless 50, re-adds to the world
// 0x5fbe50
void CPed::ReloadModel() {
    int model = m_modelIndex;
    m_modelIndex = -1;
    SetModelIndex(model);
    if (m_pedState != 0x32)
        m_pedState = 1;
    WorldAdd(this);
    m_fHeadingChangeRate = m_pedStats->m_fHeadingChangeRate;
}

// a task's target: +8 of task 0x133/0x134/0x135, else +0xc of task 0x136 (0 without)
// 0x5fc010
CEntity* CPed::GetHeldEntity() {
    CPed* ped = this;
    CTaskManager* tm = &ped->m_intelligence->m_TaskMgr;
    CTask* t = tm->FindActiveTaskByType(0x133);
    if (!t) {
        t = (&ped->m_intelligence->m_TaskMgr)->FindActiveTaskByType(0x134);
        if (!t)
            t = (&ped->m_intelligence->m_TaskMgr)->FindActiveTaskByType(0x135);
    }
    if (t)
        return ((CTaskSimpleHoldEntity*)t)->m_pEntityToHold; // +0x8 (0x133, 0x134, 0x135 are hold tasks)
    t = (&ped->m_intelligence->m_TaskMgr)->FindActiveTaskByType(0x136);
    if (t)
        return ((CTaskComplexGoPickUpEntity*)t)->m_EntityToPickUp; // +0xc of task 0x136 = TASK_COMPLEX_GO_PICKUP_ENTITY (0x133..0x136 = 307..310)
    return 0;
}

// 0x5fbea0
bool CPed::IsAlive() { return m_pedState != 54 && m_pedState != 55; }

// 0x5fbed0
void CPed::UpdateStatEnteringVehicle() {}

// 0x5fbee0
void CPed::UpdateStatLeavingVehicle() {}

// 0x5fbfa0
void CPed::ReleaseCoverPoint() {
    if (m_pCoverPoint) {
        m_pCoverPoint->ReleaseCoverPointForPed(this);
        m_pCoverPoint = 0;
        return;
    }
}

// Releases the held entity, optionally removing it from the world.
// 0x5fc090
void CPed::ReleaseHeldEntity(int remove) {
    CTaskSimpleHoldEntity* task = (CTaskSimpleHoldEntity*)m_intelligence->FindTaskActiveByType(0x133);
    if (!task)
        task = (CTaskSimpleHoldEntity*)m_intelligence->FindTaskActiveByType(0x134);
    if (!task)
        task = (CTaskSimpleHoldEntity*)m_intelligence->FindTaskActiveByType(0x135);
    if (!task)
        return;
    CEntity* entity = task->m_pEntityToHold;
    task->DropEntity(this, true);
    if (entity && static_cast<unsigned char>(remove) &&
        (entity->m_type != 4 || ((CObject*)entity)->m_objectType != 2)) {
        entity->DeleteRwObject();
        WorldRemove(entity);
        delete entity;
    }
}

// 0x5fc1b0
void CPed::StopHandSignalAnim() {
    CTask* task = GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x1aa);
    if (task)
        task->MakeAbortable(this, 1, 0);
}


// Y translation per second of the ped's walk animation (group animation 0).
// 0x5fc1e0
float CPed::GetWalkAnimationSpeed() {
    CPed* ped = this;
    CAnimBlendHierarchy* hierarchy = CAnimManager::GetAnimAssociation(ped->m_animGroup, 0)->hier;
    CAnimBlendSequence* sequence = hierarchy->seqs;
    CAnimManager::UncompressAnimation(hierarchy);
    short count = sequence->numFrames;
    if (count > 0) {
        char* frames = sequence->frames;
        int idx = count - 1;
        char* last = ((sequence->flags >> 1) & 1) ? frames + idx * 0x20 : frames + idx * 0x14;
        // The original rounds the component and each arithmetic result to float.
        // last / frames: trans.y of a KeyFrameTrans (0x20 stride) when the flags have 2; without it the
        // 0x14-stride frames are read at the same +0x18 (the original's bytes, kept)
        volatile float y = ((KeyFrameTrans*)last)->trans.y;
        y = y - ((KeyFrameTrans*)frames)->trans.y;
        y = y / hierarchy->totalTime;
        return y;
    }
    return 0.0f;
}

// 0x5fc260 target: ?GetId@?$ObjectPool@VCPed@@@@QAEHH@Z
template int ObjectPool<CPed>::GetId(int i);

// position from the entity (its matrix, else the placement) when time is -1, time then now
// 0x5fc2f0
CEventSoundQuiet::CEventSoundQuiet(CEntity* entity, float level, int time, CVector* pos) {
    m_fLocalSoundLevel = level;
    m_startTimeInMs = time;
    m_entity = entity;
    m_position = *pos;
    if (entity)
        m_entity->RegisterReference(&m_entity);
    if (m_startTimeInMs == -1) {
        m_startTimeInMs = gTimeMs;
        CPlaceable* e = (CPlaceable*)m_entity;
        CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        m_position = *p;
    }
}

// 0x5fc3a0
CEvent* CEventSoundQuiet::CloneEditable() { return new CEventSoundQuiet(m_entity, m_fLocalSoundLevel, m_startTimeInMs, &m_position); }

// 0x5fc190
bool CPed::IsPlayingHandSignalAnim() {
    CPed* ped = this;
    CTask* task = (&ped->m_intelligence->m_TaskMgr)->FindActiveTaskByType(0x1aa);
    return task ? true : false;
}

// 0x5fc280 target: ?SetUsedAt@?$ObjectPool@VCPed@@@@QAEXH@Z
template void ObjectPool<CPed>::SetUsedAt(int handle);


// 0x5fb1a0
RpAtomic* Func_5fb1a0(RpAtomic* param_1, int param_2) {
    int iVar1;

    iVar1 = GetAtomicFlags(param_1);
    param_1->object.flags = (unsigned char)((iVar1 != param_2) - 1U & 4); // RwObject::flags at +2
    return param_1;
}

// 0x5fabb0
void CPedIntelligence::Func_5fabb0(CTask* param_2) {
    (&this->m_TaskMgr)->SetTaskSecondary(param_2, 3);
    return;
}

// 0x5fac20
CPedIntelligence* CPedIntelligence::Func_5fac20(unsigned char param_2) {
    this->~CPedIntelligence();
    if ((param_2 & 1) != 0) {
        PedIntelligenceDelete(this);
    }
    return this;
}

// 0x5fb2f0
void CPed::AddWeaponAmmo(int param_2, int param_3) {
    CPed* param_1 = this;
    int* piVar2;
    unsigned int uVar3;
    int iVar5;

    CWeaponInfo* info = GetWeaponInfo(((short)param_2), '\x01');
    uVar3 = (unsigned int)info->slot;
    if (uVar3 != 0xffffffff) {
        piVar2 = &param_1->m_weapons[uVar3].total;
        *piVar2 = *piVar2 + param_3;
        CWeapon* w = &param_1->m_weapons[uVar3];
        iVar5 = w->total;
        if (0x1869e < iVar5) {
            iVar5 = 99999;
        }
        w->total = iVar5;
        if ((w->state == 3) && (0 < iVar5)) {
            w->state = 0;
        }
    }
    return;
}

// 0x5fb360
void CPed::SetAmmo(unsigned int param_2, int param_3) {
    CPed* param_1 = this;
    CWeaponInfo* info;
    int iVar3;

    info = GetWeaponInfo(((short)param_2), '\x01');
    if (info->slot != -1) {
        // sic: the typed m_weapons[slot] form scores 13%, the offset form it replaced scored 56%
        CWeapon* w = &param_1->m_weapons[info->slot];
        w->total = param_3;
        if (0x1869e < param_3) {
            param_3 = 99999;
        }
        w->total = param_3;
        iVar3 = w->inClip;
        if (param_3 < w->inClip) {
            iVar3 = param_3;
        }
        w->inClip = iVar3;
        if ((w->state == 3) && (0 < param_3)) {
            w->state = 0;
        }
    }
    return;
}


// 0x5fba70
void CPed::SetRadioStation() {
    CPedModelInfo* iVar1;
    int iVar2;

    iVar1 = (CPedModelInfo*)gModelInfos[this->m_modelIndex];
    if ((((this->m_pedType != 0) && (this->m_pedType != 1)) &&
         (this->m_pVehicle != 0)) &&
        (this->m_pVehicle->m_driver == this)) {
        iVar2 = rand();
        if (iVar2 < 0x3fff) {
            this->m_pVehicle->m_vehicleAudio.m_AuSettings.RadioStation = iVar1->m_nRadio1;
            return;
        }
        this->m_pVehicle->m_vehicleAudio.m_AuSettings.RadioStation = iVar1->m_nRadio2;
    }
    return;
}

// 0x5fb9c0
void Func_5fb9c0(RwObject* param_1, const char* param_2) {
    int iVar1;
    CAnimBlock* pbVar2;
    CAnimBlendAssociation* iVar3;

    pbVar2 = CAnimManager::GetAnimationBlock(param_2);
    for (iVar3 = (CAnimBlendAssociation*)GetAnimHierarchy(param_1); iVar3 != 0; iVar3 = GetNextAnim(iVar3)) {
        iVar1 = (int)(iVar3->hier - gAnimations);
        if ((iVar1 >= pbVar2->firstAnimIdx) &&
            (iVar1 < pbVar2->numAnims + pbVar2->firstAnimIdx)) {
            // sic: the original stores the bits of -1000.0f (blendDelta is a float)
            iVar3->blendDelta = -1e+03f;
        }
    }
    return;
}

// 0x5fabd0
void CPedIntelligence::Func_5fabd0(CTask* param_2, int param_3) {
    (&this->m_TaskMgr)->SetTaskSecondary(param_2, param_3);
    return;
}

// 0x5faef0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CPed::SetLookFlagEntity(CEntity* param_2, unsigned int param_3, char param_4) {
    CEntity** piVar1;

    if ((this->m_nLookTime < gTimeMs) || (param_4 != '\0')) {
        piVar1 = &this->m_pLookTarget;
        this->m_nPedFlags = this->m_nPedFlags & 0xfffffff7 | 4;
        if (*piVar1 != 0) {
            (*piVar1)->CleanUpOldReference(piVar1);
        }
        *piVar1 = param_2;
        param_2->RegisterReference(piVar1);
        this->m_fLookDirection = 999999.0f;
        this->m_nLookTime = 0;
        if (((this->m_pedState != 0x32) && (this->m_pedState != 0x3a)) &&
            ((this->m_nPedFlags & 0x4000000) == 0)) {
            this->m_pedIK.m_flags = this->m_pedIK.m_flags & 0xfffffffd;
        }
    }
    return;
}

// 0x5faf80
void CPed::SetLookTarget(CEntity* param_2) {
    CEntity** piVar1;

    this->m_nPedFlags = this->m_nPedFlags & 0xffffffdf | 0x10;
    piVar1 = &this->m_pLookTarget;
    if (*piVar1 != 0) {
        (*piVar1)->CleanUpOldReference(piVar1);
    }
    *piVar1 = param_2;
    param_2->RegisterReference(piVar1);
    this->m_nLookTime = 0;
}

// 0x5fb3e0
// Returns whether slot GetWeaponInfo(param_2, 1)->slot names param_2 in the table at +0x5a0 (stride 28).
bool CPed::DoWeHaveWeaponAvailable(int param_2) {
    int idx = GetWeaponInfo(param_2, 1)->slot;
    if (idx != -1) {
        if (m_weapons[idx].type == param_2)
            return true;
    }
    return false;
}

// 0x5fb420 target: ?DoGunFlash@CPed@@QAE_NHD@Z
bool CPed::DoGunFlash(int a0, char a1) {
    CPed* ped = this;
    if (ped->m_pWeaponObject == 0 || ped->m_pGunflashObject == 0)
        return false;
    if (a1) {
        ped->m_nWeaponGunflashAlphaMP2 = gFlashDuration;
        ped->m_nWeaponGunFlashAlphaProgMP2 = (unsigned short)((int)gFlashDuration / a0);
    } else {
        ped->m_nWeaponGunflashAlphaMP1 = gFlashDuration;
        ped->m_nWeaponGunFlashAlphaProgMP1 = (unsigned short)((int)gFlashDuration / a0);
    }
    float t = (float)(rand() / 32767.0);
    float angle = (float)(t * 720.0 - 360.0);
    RwMatrixRotate(&((RwFrame*)ped->m_pGunflashObject)->modelling, &gAxisX, angle, (RwOpCombineType)1);
    return true;
}

// 0x5fbad0
// Draft, not matched yet. Stack slots and the x87 callee signatures are guesses from Ghidra. The ped's matrix follows
// the attached entity (model 0x220 with a frame at +0x69c through its LTM), else the attached entity's own matrix.
void CPed::PositionOnAttachedEntity() {
    CEntity* att = this->m_attachedTo;
    if (!att) return;
    CMatrix mat;     // asm -0x6c
    CMatrix seg;     // asm -0xc0
    CVector out;     // asm -0x78
    CVector off;     // asm -0x24: offset handed to 0x5b3260
    float h;
    // sic: the entity is read as an automobile only when its model is 0x220
    if (att->m_modelIndex != 0x220 || ((CAutomobile*)att)->m_aCarNodes[21] == 0 ||
        m_attachOffset.z < -900.0) {
        if (att->m_matrix == 0) {
            ((CPlaceable*)att)->AllocateMatrix();
            att->m_placement.UpdateMatrix(att->m_matrix);
        }
        mat = *att->m_matrix;
        off.x = m_attachOffset.x;
        off.y = m_attachOffset.y;
        off.z = m_attachOffset.z;
    } else {
        mat.Attach(RwFrameGetLTM(((CAutomobile*)att)->m_aCarNodes[21]), false);
        mat.Detach();
        off.x = m_attachOffset.x;
        off.y = m_attachOffset.y;
        off.z = (float)(m_attachOffset.z + 1000.0);
    }
    // the offset, rotated by the entity's matrix, moves the matrix's position (asm -0x3c = mat + 0x30)
    CVector* d = Multiply3x3_MV(&out, &mat, &off);
    mat.pos.x = d->x + mat.pos.x;
    mat.pos.y = d->y + mat.pos.y;
    mat.pos.z = d->z + mat.pos.z;
    h = atan2(-mat.up.x, mat.up.y);
    float x = LimitAngle(h);
    // m_pedType 0 and 1 (players) skip the heading lerp below
    if (this->m_pedType != 0 && this->m_pedType != 1) {
        short t = m_attachType;
        float tgt;
        if (t == 1)
            tgt = x + (float)1.5707963705062866;
        else if (t == 2)
            tgt = x + (float)3.1415927410125732;
        else {
            tgt = x;
            if (t == 3)
                tgt = x - (float)1.5707963705062866;
        }
        h = x;
        float cur = LimitAngle(m_fCurrentRotation);
        tgt = LimitAngle(tgt);
        m_fCurrentRotation = cur;
        float diff = tgt - cur;
        if (diff <= (float)3.1415927410125732) {
            if (diff < (float)-3.1415927410125732)
                diff = diff + (float)6.2831854820251465;
        } else {
            diff = diff - (float)6.2831854820251465;
        }
        if (diff <= m_attachHeadingRange) {
            if (diff < -m_attachHeadingRange)
                m_fCurrentRotation = cur - m_attachHeadingRange;
        } else {
            m_fCurrentRotation = cur + m_attachHeadingRange;
        }
        m_fCurrentRotation = LimitAngle(m_fCurrentRotation);
    }
    seg.SetRotateZ(m_fCurrentRotation - h);
    mat = mat * seg;
    this->SetMatrix(&mat);
    CEntity* a2 = this->m_attachedTo;
    unsigned char bVar6 = a2->m_typeStatus & 7;
    if (bVar6 == 2 || bVar6 == 4) {
        // copies the attached entity's +0x44..0x58 into the ped (six dwords)
        CPhysical* att = (CPhysical*)a2;
        this->m_vecMoveSpeed = att->m_vecMoveSpeed;
        this->m_vecTurnSpeed = att->m_vecTurnSpeed;
    }
    m_nPedFlags |= 1;
    m_standingOnEntity = 0;
}

// 0x5fbe10
// Partial reconstruction: the 0x40a1a0 call and the virtual 0x20 slot are kept as calls.
void CPed::Undress(const char* param_2) {
    int iVar1 = (int)m_modelIndex;
    DeleteRwObject();
    if ((m_pedType == 0) || (m_pedType == 1)) {
        iVar1 = 0;
    }
    void RequestSpecialModel(int id, const char* name, int flags); // 0x40a1a0
    RequestSpecialModel(iVar1, param_2, 0xc);
    WorldRemove((CEntity*)this);
}

// 0x5fbef0 target: ?GetTransformedBonePosition@CPed@@QAEXPAUCVector@@H_N@Z
void CPed::GetTransformedBonePosition(CVector* pos, int bone, bool b) {
    if (b) {
        if (!(m_nThirdPedFlags & 0x400)) {
            UpdateRpHAnim();
            m_nThirdPedFlags |= 0x400;
        }
    } else if (!(m_nThirdPedFlags & 0x400)) {
        CVector t;
        CMatrixLink* m = m_matrix;
        CVector* src = MultiplyMatrixWithVector(&t, m, aStdBonePosisions + bone);
        *pos = *src;
        return;
    }
    void* hier = GetAnimHierarchyFromSkinClump(m_rwObject);
    int idx = RpHAnimIDGetIndex((RpHAnimHierarchy *)hier, bone);
    RwMatrix* mats = RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)hier);
    RwMatrix* m = &mats[idx];
    RwV3dTransformPoints(pos, pos, 1, m);
}

// this: the ped. Held-entity task lookups (0x133, 0x134, 0x135 in order) through the task manager at +0x47c+4.
// 0x5fbfc0
CTask* CPed::FindHeldEntityTask() {
    CTask* task = m_intelligence->m_TaskMgr.FindActiveTaskByType(0x133);
    if (!task)
        task = m_intelligence->m_TaskMgr.FindActiveTaskByType(0x134);
    if (!task)
        task = m_intelligence->m_TaskMgr.FindActiveTaskByType(0x135);
    return task;
}

// 0x5fc130
bool CPed::CanThrowHeldEntity() {
    CPed* ped = this;
    CTask* t = (&ped->m_intelligence->m_TaskMgr)->FindActiveTaskByType(0x133);
    if (!t)
        t = (&ped->m_intelligence->m_TaskMgr)->FindActiveTaskByType(0x134);
    if (!t)
        t = (&ped->m_intelligence->m_TaskMgr)->FindActiveTaskByType(0x135);
    if (t)
        return ((CTaskSimpleHoldEntity*)t)->CanThrowEntity();
    return false;
}
