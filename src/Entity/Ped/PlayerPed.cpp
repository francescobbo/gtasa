// 0x625f30-0x627771: CPlaceable family overrides
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "VisibilityPlugins.h"
#include "PlayerPed.h"
#include "DataGlobals.h"
#include "PedGroupMembers.h"
#include "PedIntelligence.h"
#include "TaskManager.h"
#include "EventGroup.h"
#include "events/EventClasses.h"
#include "Camera.h"
#include "Object.h"
#include "Pad.h"
#include "Task.h"
#include "PedIntelligence.h"
#include "Wanted.h"
#include "Weapon.h"
#include "PedGroup.h"
#include "Cam.h"
#include "AEAudioPlatform.h"
#include <math.h>
#include "BaseModelInfo.h"
#include "MeleeCombo.h"
#include "AnimManager.h"
#include "AnimBlendAssocGroup.h"
#include "PlayerInfo.h"
#include "Vehicle.h"
#include "Clothes.h"
#include "PedModelInfo.h"
#include "AnimBlendHierarchy.h"
#include "GameLogic.h"
#include "WeaponEffects.h"
#include "AEAudioGameState.h"
#include "Stats.h"
#include "Streaming.h"
#include "World.h"
float g_945b18 = 5.0f; // 0x945b18
class CCamera;
// The four Steam rows agree.
struct SprintControlData {
    float fTapAdd; // +0x0
    float fHoldSub; // +0x4
    float fReleaseSub; // +0x8
    float fThreshold; // +0xc
    float fMaxLimit; // +0x10
    float fEnergyRateStd; // +0x14
    float fEnergyRateBashing; // +0x18
    float fResultMult; // +0x1c
};
typedef char SprintControlData_size_check[sizeof(SprintControlData) == 0x20 ? 1 : -1];
SprintControlData PLAYER_SPRINT_SET[4] = { // 0x945b20 (8 floats, 0x20 bytes per move type; 4 rows: 0x945ba0 holds the 0.0003125f, 0.02f, 27.777779f run that recurs after many units' data)
    {4.0f, 0.7f, 0.2f, 5.0f, 10.0f, 1.0f, 0.5f, 0.3f},
    {4.0f, 0.7f, 0.2f, 5.0f, 10.0f, 0.0f, 0.4f, 1.0f},
    {4.0f, 0.7f, 0.2f, 5.0f, 10.0f, 1.0f, 0.3f, 0.3f},
    {4.0f, 0.7f, 0.2f, 5.0f, 10.0f, 0.0f, 0.0f, 1.0f},
};
unsigned char g_c98f8c_627[8]; // 0xc98f8c (one byte per group member slot)
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_PlayerPed = 0.0004f; // 0x945aec
// 0x89bcd0 target: ??__EgGameAccelerationConstX10_PlayerPed@@YAXXZ
float gGameAccelerationConstX10_PlayerPed = gGameAccelerationConst_PlayerPed * 10.0; // 0xc98f88

// This unit inlines the ctor and dtor (0x6119b0, 0x6119d0 are their out-of-line copies, in PedGroupTaskAllocation.cpp): it saw inline definitions.
inline CEventPlayerCommandToGroupAttack::CEventPlayerCommandToGroupAttack(CPed* target) : CEventPlayerCommandToGroup(0, target) {}
#ifndef GTA_PORT // the port keeps one body: PedGroupTaskAllocation.cpp
inline CEventPlayerCommandToGroupAttack::~CEventPlayerCommandToGroupAttack() {}
#endif

// 0x626010
void CPlayerPed::SetMoveAnim() {}

// 0x626020
void Func_626020(int a0) {
    CPlayerPed** slot = &gPlayerInfos[a0].m_ped;
    CPlayerPed* ped = *slot;
    if (!ped)
        return;
    CVehicle* t = ped->m_pVehicle;
    if (t && t->m_driver == (CPed*)ped) {
        t->m_typeStatus = (t->m_typeStatus & 7) | 0x18;
        ped->m_pVehicle->m_gasPedal = 0.0f;
        ped->m_pVehicle->m_brakePedal = 0.1f;
    }
    WorldRemove(*slot);
    CPlayerPed* obj = *slot;
    if (obj) {
        delete obj;
    }
    *slot = 0;
}

// 0x6260a0
void DeactivatePlayerPed(int a0) { WorldRemove(gPlayerInfos[a0].m_ped); }

// 0x6260c0
void ReactivatePlayerPed(int a0) { WorldAdd(gPlayerInfos[a0].m_ped); }

// 0x6260e0
CPad* CPed::GetPad() {
    if (!m_pedType) {
        return CPad::GetPad(m_pedType);
    }
    if (m_pedType == 1) {
        return CPad::GetPad(m_pedType);
    }
    return 0;
}

// 0x626110
bool CPed::CanPlayerStartMission() {
    if (CGameLogic::GameState || CGameLogic::IsCoopGameGoingOn())
        return false;
    if (!IsPedInControl() && m_pedState != 0x32)
        return false;
    CPedIntelligence* intel = m_intelligence;
    if (intel->m_TaskMgr.primary[0] || intel->m_TaskMgr.primary[2])
        return false;
    CTask* t = intel->m_TaskMgr.primary[3];
    if (t && t->GetTaskType() != 0x2c5)
        return false;
    if ((&intel->m_TaskMgr)->GetTaskSecondary(0))
        return false;
    if (!IsAlive())
        return false;
    return m_intelligence->GetEventGroup()->GetEventOfType(0x20) == 0;
}

// 0x6261a0
bool CPlayerPed::IsHidden() {
    return !(m_nPedFlags & 0x100) && GetTotalLighting() <= (double)0.05f;
}

// the anim block of group id: referenced into *slot once loaded, else requested
static __forceinline void LoadAnimBlock_626(unsigned* slot, int id) {
    CAnimBlock* block = gAnimAssocGroups[id].block;
    if (!block)
        block = CAnimManager::GetAnimationBlock(CAnimManager::GetAnimBlockName(id));
    int i = block - gAnimBlocks;
    if (block->isLoaded == 1) {
        if (!*slot) {
            CAnimManager::AddAnimBlockRef(i);
            *slot = id;
        }
    } else {
        RequestModel(i + 25575, 8);
    }
}

// player move-anim group (+0x4d4) from the camera, task and weapon; requests / references the
// weapon's anim blocks into the player data's +0x48 / +0x4c
// 0x6262a0
char CPed::CanPickUpWeapon(int wt, int b) {
    if (m_pedType == 0 || m_pedType == 1)
        CPad::GetPad(m_pedType);
    int slot = GetWeaponInfo(wt, 1)->slot;
    int cur = m_weapons[slot].type;
    if (cur == wt || cur == 0)
        return 1;
    if ((char)b)
        return 0;
    CPedIntelligence* intel = m_intelligence;
    if (intel->GetTaskJetPack() && m_currentWeaponSlot == slot) {
        if (((*(int*)&GetWeaponInfo(cur, GetWeaponSkill(cur))->flags) >> 1) & 1) {
            if (!(((*(int*)&GetWeaponInfo(cur, GetWeaponSkill(cur))->flags) >> 1) & 1))
                return 0;
        }
    }
    int st = m_pedState;
    if (st == 0x10 || st == 0x16) {
        if (slot == m_currentWeaponSlot)
            return 0;
    }
    return 1;
}

// 0x6264a0
void CPlayerPed::Func_6264a0() {
    CPlayerPedData* pd = m_playerData;
    int group = m_animGroup;
    float f50 = pd->m_fFPSMoveHeading;
    bool cameraPath;
    if (f50 > -0.8726646304130554 && f50 < 0.8726646304130554)
        cameraPath = false;
    else
        cameraPath = ((CCam*)gCamera.m_cams)[gCamera.m_nActiveCam].Using3rdPersonMouseCam() && CanStrafeOrMouseControl();
    if (cameraPath) {
        if (group == 0x36)
            goto player1;
        goto add;
    }
    group = 0;
    if (m_pWeaponObject) {
        CBaseModelInfo* a = GetClumpModelInfo((RpClump*)m_pWeaponObject);
        if (a && a->GetModelType() == 4) {
            group = ((CPedModelInfo*)a)->m_nAnimType;
            if (group == 0x23 || group == 0x24) {
                group = 0x39;
                goto add;
            }
        }
    }
    if (m_intelligence->GetTaskJetPack()) {
        group = 0x46;
        goto set;
    }
    if (group == 5 || group == 6 || group == 7) {
        group = 0x3f;
        goto add;
    }
    if (group == 9 || group == 0x25 || group == 0x26) {
        group = 0x42;
        goto add;
    }
    if (group == 0x1f || group == 0x1e || group == 0x1b || group == 0x19 || group == 0x22 || group == 0x21) {
        group = 0x3c;
        goto add;
    }
    if (m_playerData->m_pPedClothesDesc->HasBalaclava()) {
        group = 0x45;
        goto set;
    }
    group = 0x36;
player1:
    if (m_pedType == 1) {
        int g = ((CPedModelInfo*)gModelInfos[m_modelIndex])->m_nAnimType;
        if (g != 0x36) {
            group = g;
            goto set;
        }
    }
add:
    group = group + CClothes::GetDefaultPlayerMotionGroup() - 54;
set:
    if (m_animGroup != group) {
        m_animGroup = group;
        UpdatePlayerInfo();
    }
    int weapon = m_weapons[m_currentWeaponSlot].type;
    CWeaponInfo* wi = GetWeaponInfo(weapon, GetCurrentWeaponSkill());
    bool drop48 = false;
    bool drop4c = false;
    if (wi->fireType == 0 && !(m_nPedFlags & 0x100)) {
        char slot = wi->m_nBaseCombo;
        if (slot == 4) {
            if (m_playerData->m_nMeleeWeaponAnimReferenced)
                drop48 = true;
        } else {
            int cur = m_playerData->m_nMeleeWeaponAnimReferenced;
            int id = gMeleeCombos[slot - 4].animGroup;
            if (id != cur) {
                if (cur)
                    drop48 = true;
                LoadAnimBlock_626(&m_playerData->m_nMeleeWeaponAnimReferenced, id);
            }
        }
        unsigned char slot2 = m_nFightingStyle;
        if (slot2 == 4) {
            if (m_playerData->m_nMeleeWeaponAnimReferencedExtra)
                drop4c = true;
        } else {
            int cur = m_playerData->m_nMeleeWeaponAnimReferencedExtra;
            int id = gMeleeCombos[slot2 - 4].animGroup;
            if (id != cur) {
                if (cur)
                    drop4c = true;
                LoadAnimBlock_626(&m_playerData->m_nMeleeWeaponAnimReferencedExtra, id);
            }
        }
        if (!drop48)
            goto skip48;
    } else {
        drop4c = true;
    }
    {
        int id = m_playerData->m_nMeleeWeaponAnimReferenced;
        if (id) {
            CAnimManager::RemoveAnimBlockRef(gAnimAssocGroups[id].block - gAnimBlocks);
            m_playerData->m_nMeleeWeaponAnimReferenced = 0;
        }
    }
skip48:
    if (drop4c) {
        int id = m_playerData->m_nMeleeWeaponAnimReferencedExtra;
        if (id) {
            CAnimManager::RemoveAnimBlockRef(gAnimAssocGroups[id].block - gAnimBlocks);
            m_playerData->m_nMeleeWeaponAnimReferencedExtra = 0;
        }
    }
}

// 0x626880
void CPed::ClearWeaponTarget() {
    if (!m_pedType || m_pedType == 1) {
        if (m_pTargetedObject) {
            m_pTargetedObject->CleanUpOldReference(&m_pTargetedObject);
        }
        m_pTargetedObject = 0;
        gCamera.ClearPlayerWeaponMode();
        CWeaponEffects::ClearCrossHair(m_pedType);
    }
}

// 0x626af0
void CPlayerPed::ClearAimedAtPed() {
    if (m_p3rdPersonMouseTarget) {
        m_p3rdPersonMouseTarget->CleanUpOldReference(&m_p3rdPersonMouseTarget);
        m_p3rdPersonMouseTarget = 0;
        return;
    }
}


// 0x626a10
float CPlayerPed::FindTargetPriority(CPed* p) {
    CPed* e = p;
    float r = 0.1f;
    switch (e->m_typeStatus & 7) {
        case 3:
            if (p->m_createdBy == 2)
                r = 0.25f;
            if (p->m_pedType == 8)
                r = 0.06f;
            if (PedsInSameGroup((CPed*)this, p))
                r = 0.05f;
            if (p->m_intelligence->GetTaskManager()->FindActiveTaskByType(1000) ||
                p->m_intelligence->GetTaskManager()->FindActiveTaskByType(1101))
                r = 0.8f;
            if (p->m_nSecondPedFlags & 0x20000000)
                r = 1.0f;
            return r;
        case 4: {
            unsigned char t = ((CObject*)p)->m_objectType; // entity type 4 is an object: +0x13c
            return (t == 2 || t == 6) ? r : 0.0f;
        }
    }
    return r;
}

// 0x626b90
void CPlayerPed::Func_626b90(int level) {
    CWanted* w = m_playerData ? m_playerData->m_pWanted : 0;
    w->CheatWantedLevel(level);
}

// 0x626bd0
bool CPlayerPed::CanIKReachThisTarget(CVector at, CWeapon* weapon, int a5) {
    int type = weapon->type;
    CWeaponInfo* info = GetWeaponInfo(type, (char)GetWeaponSkill(type));
    if (info->flags & 2)
        return true;
    CMatrix* m = m_matrix;
    double dz = m->pos.z - at.z;
    float dx = at.x - m->pos.x;
    float dy = at.y - m->pos.y;
    float dist = sqrt(dx * dx + dy * dy);
    if (dist < dz)
        return false;
    return true;
}

// 0x626c50
CPlayerInfo* CPlayerPed::GetPlayerInfoForThisPlayerPed() {
    for (int i = 0; i < 2; i++)
        if (gPlayerInfos[i].m_ped == this)
            return &gPlayerInfos[i];
    return 0;
}

// 0x626c80
void CPed::DoStuffToGoOnFire() {
    if (m_pedState == 12) {
        gCamera.ClearPlayerWeaponMode();
        return;
    }
}

// 0x626cd0
void CPlayerPed::ClearAdrenaline() {
    if ((m_playerData->m_nPlayerFlags & 2)) {
        if (m_playerData->m_nAdrenalineEndTime) {
            m_playerData->m_nAdrenalineEndTime = 0;
            gTimeScale = 1.0f;
        }
        return;
    } else {
        return;
    }
}

// 0x626d00
void CPlayerPed::DisbandPlayerGroup() {
    int n = gPedGroups[m_playerData->m_nPlayerGroup].membership.CountFollowers();
    if (n > 0) {
        if (n <= 1)
            Say(0x96, 0, 1.0f, 0, 0, 0);
        else
            Say(0x95, 0, 1.0f, 0, 0, 0);
    }
    gPedGroups[m_playerData->m_nPlayerGroup].membership.RemoveFollowers_616c90(true);
}

// 0x626d70
void CPlayerPed::MakeGroupRespondToPlayerTakingDamage(CEventDamage* e) {
    CEntity* by = e->m_pSourceEntity;
    if (!by)
        return;
    if (gPedGroups[m_playerData->m_nPlayerGroup].membership.CountFollowers() < 1)
        return;
    if (!gPedGroups[m_playerData->m_nPlayerGroup].m_bMembersEnterLeadersVehicle)
        return;
    CPedGroupIntelligence* intel = &gPedGroups[m_playerData->m_nPlayerGroup].intel;
    CEvent* src = (CEvent*)e;
    CEventGroupEvent ev(this, src->Clone());
    intel->AddEvent(&ev);
}

// 0x6270d0
void CPlayerPed::MakePlayerGroupDisappear() {
    for (int i = 0; i < 7; i++) { // the leader (7) is not visited
        CPedGroupMembership* g = &gPedGroups[m_playerData->m_nPlayerGroup].membership;
        CPed* m = g->GetMember(i);
        if (m && m->m_createdBy != 2) {
            m->m_flags &= ~0x81u;
            g_c98f8c_627[i] = (m->m_nThirdPedFlags >> 14) & 1;
            m->m_nThirdPedFlags |= 0x4000;
        }
    }
}

// the player group's members (not mission peds): flags +0x1c 0x80 (and 1 on foot), +0x474 bit 0x4000
// from the slot's byte
// 0x627140
void CPed::MakePlayerGroupReappear() {
    for (int i = 0; i < 8; i++) {
        CPed* m = gPedGroups[m_playerData->m_nPlayerGroup].membership.GetMember(i);
        if (m && m->m_createdBy != 2) {
            m->m_flags |= 0x80;
            if (!(m->m_nPedFlags & 0x100))
                m->m_flags |= 1;
            m->m_nThirdPedFlags ^= ((unsigned)g_c98f8c_627[i] << 14 ^ m->m_nThirdPedFlags) & 0x4000;
        }
    }
}

// Draft (Ghidra + asm). The original's SEH frame and local event lifetimes are simplified here.
// 0x626e40
void CPlayerPed::TellGroupToStartFollowingPlayer(bool a1, bool a2, bool a3) {
    CPlayerPedData* pd = m_playerData;
    if ((pd->m_nPlayerFlags & 0x200) && !a1)
        return;
    if ((pd->m_nPlayerFlags & 0x400) && a1)
        return;
    int idx = pd->m_nPlayerGroup;
    if (!a3 && !gPedGroups[idx].membership.CountFollowers())
        return;
    gPedGroups[idx].m_bMembersEnterLeadersVehicle = a1;
    gPedGroups[idx].intel.SetDefaultTaskAllocatorType(5);
    if (a1) {
        short local32 = 0; // sic: the original reads an uninitialised stack word here
        CEventPlayerCommandToGroupAttack oa(0); // ctor 0x6119b0 (base 0x4b9dc0 inlined; the asm stores the vtable 0x8b739c), dtor 0x4b9e60
        oa.ComputeResponseTaskTypeForGroup(&gPedGroups[idx]);      // 0xc96780 + idx * 0x2d4 (asm: the event is the receiver)
        if (oa.WillRespond()) {
            CEventPlayerCommandToGroupGather* ev = new CEventPlayerCommandToGroupGather(0);
            ev->field_e = local32;
            CEventGroupEvent ge(this, ev);     // ctor 0x4b5800, dtor 0x4b58a0
            gPedGroups[idx].intel.AddEvent(&ge);
        }
    }
    // one CountFollowers call for the whole block (the original reuses its result)
    int n = a2 ? gPedGroups[idx].membership.CountFollowers() : 0;
    if (a2 && n > 0) {
        float f = gPedGroups[idx].FindDistanceToFurthestMember();
        int id;
        if (!a1) {
            id = n < 2 ? 0xa0 : 0x9f;
        } else if (n < 2) {
            id = f < 3.0f ? 0x9c : (10.0f <= f ? 0x98 : 0x9a);
        } else {
            id = f < 3.0f ? 0x9b : (10.0f <= f ? 0x97 : 0x99);
        }
        Say(id, 0, 1.0f, 0, 0, 0);
    }
}

// 0x6271c0
void CPlayerPed::ResetSprintEnergy() {
    CPlayerPedData* pd = m_playerData;
    pd->m_fTimeCanRun = GetStatModifier(7);
}

static __forceinline float SprintMax(float a, float b) { return a > b ? a : b; }
static __forceinline float SprintMin(float a, float b) { return a < b ? a : b; }

// 0x6271e0
bool CPlayerPed::HandleSprintEnergy(bool use, float rate) {
    float step = gTimeStep * rate;
    if (use) {
        if (gPlayerInfos[gPlayerIndex].m_bDoesNotGetTired || (GetPlayerData()->m_nPlayerFlags & 2) || rate == 0.0f)
            return true;
        if (GetPlayerData()->m_fTimeCanRun > -150.0f) {
            GetPlayerData()->m_fTimeCanRun = SprintMax(-150.0f, GetPlayerData()->m_fTimeCanRun - step);
            return true;
        }
    } else if (GetPlayerData()->m_fTimeCanRun < GetStatModifier(7)) {
        GetPlayerData()->m_fTimeCanRun += gTimeStep * rate * 0.5f;
    }
    return false;
}

// the sprint factor for move type `type` (params of 0x20 bytes at 0x945b20): the +0x1c sprint
// value grows with the sprint button, drains otherwise, and costs energy (0x6271e0)
// 0x6272f0
float CPlayerPed::ControlButtonSprint(int type) {
    if (!GetPlayerData())
        return 0.0f;
    CPad* pad = GetPad();
    bool canSprint = false;
    if (GetPlayerData()->m_bPlayerSprintDisabled)
        canSprint = false;
    else if (GetPlayerData()->m_fMoveSpeed > 0.0f || GetPlayerData()->m_fTimeCanRun > 0.0f)
        canSprint = true;
    bool held;
    bool tapped;
    if (type == 1) {
        held = pad->GetAccelerate() != 0;
        tapped = pad->GetAccelerateJustDown();
    } else {
        held = pad->GetSprint();
        tapped = pad->SprintJustDown();
    }
    // The shared local lets MSVC merge the tap and hold stores.
    float counter;
    if (tapped && canSprint) {
        counter = SprintMin(PLAYER_SPRINT_SET[type].fMaxLimit,
                            GetPlayerData()->m_fMoveSpeed + PLAYER_SPRINT_SET[type].fTapAdd);
        GetPlayerData()->m_fMoveSpeed = counter;
    } else if (held && canSprint) {
        counter = SprintMax(1.0f, GetPlayerData()->m_fMoveSpeed - PLAYER_SPRINT_SET[type].fHoldSub * gTimeStep);
        GetPlayerData()->m_fMoveSpeed = counter;
    } else if (GetPlayerData()->m_fMoveSpeed > 0.0f) {
        counter = SprintMax(0.0f, GetPlayerData()->m_fMoveSpeed - PLAYER_SPRINT_SET[type].fReleaseSub * gTimeStep);
        GetPlayerData()->m_fMoveSpeed = counter;
    }

    float mult = 0.0f;
    float cost = 1.0f;
    if (GetPlayerData()->m_fMoveSpeed > PLAYER_SPRINT_SET[type].fThreshold) {
        mult = GetPlayerData()->m_fMoveSpeed / PLAYER_SPRINT_SET[type].fThreshold;
        cost = PLAYER_SPRINT_SET[type].fEnergyRateBashing;
    } else if (GetPlayerData()->m_fMoveSpeed > 0.0f && canSprint) {
        mult = 1.0f;
        cost = PLAYER_SPRINT_SET[type].fEnergyRateStd;
    }
    if (mult > 0.0f) {
        if (HandleSprintEnergy(true, cost))
            return 1.0f + SprintMax(0.0f, mult - 1.0f) * PLAYER_SPRINT_SET[type].fResultMult;
        GetPlayerData()->m_fMoveSpeed = 0.0f;
    }
    return 0.0f;
}

// 0x627570
float CPlayerPed::GetButtonSprintResults(int a0) {
    if (m_playerData->m_fMoveSpeed > g_945b18) {
        return (float)(1.0f + PLAYER_SPRINT_SET[a0].fResultMult * (0.0 > (float)(m_playerData->m_fMoveSpeed / g_945b18 - 1.0f) ? 0.0f : (float)(m_playerData->m_fMoveSpeed / g_945b18 - 1.0f)));
    }
    if (m_playerData->m_fMoveSpeed > 0.0f) {
        return 1.0f;
    }
    return 0.0f;
}

// 0x626ca0
void CPed::AnnoyPlayerPed(bool a0) {
    if ((signed char)m_pedStats->m_nTemper < 52) {
        m_pedStats->m_nTemper++;
    } else if (a0) {
        if ((signed char)m_pedStats->m_nTemper < 55)
            m_pedStats->m_nTemper++;
        else
            m_pedStats->m_nTemper = 46;
    }
}

// 0x6275f0
void CPlayerPed::ResetPlayerBreath() {
    CPlayerPedData* pd = m_playerData;
    pd->m_fBreath = GetStatModifier(8);
    m_playerData->m_nPlayerFlags &= 0xffffff7f;
}

// 0x6269c0
bool PedCanBeTargettedVehicleWise(CEntity* e) { // callers test al
    CPed* ped = (CPed*)e;
    if (!(ped->m_nPedFlags & 0x100))
        return true;
    CVehicle* v = ped->m_pVehicle;
    if (v && (v->m_nVehicleType == 9 || (v->m_vehicleLowerFlagBytes[1] & 4)))
        return true;
    return false;
}

// CPlayerPed destructor body: vptr store, anim block refs, group, CPed base dtor (no SEH frame here).
// 0x625f30
CPlayerPed::~CPlayerPed() {
    CPlayerPedData* p = m_playerData;
    if (p->m_nMeleeWeaponAnimReferenced) {
        int idx = p->m_nMeleeWeaponAnimReferenced;
        CAnimManager::RemoveAnimBlockRef(gAnimAssocGroups[idx].block - gAnimBlocks);
        m_playerData->m_nMeleeWeaponAnimReferenced = 0;
    }
    p = m_playerData;
    if (p->m_nMeleeWeaponAnimReferencedExtra) {
        int idx = p->m_nMeleeWeaponAnimReferencedExtra;
        CAnimManager::RemoveAnimBlockRef(gAnimAssocGroups[idx].block - gAnimBlocks);
        m_playerData->m_nMeleeWeaponAnimReferencedExtra = 0;
    }
    if (!(m_nFourthPedFlags & 0x200000))
        RemoveGroup(m_playerData->m_nPlayerGroup);
}
// 0x626390
void CPlayerPed::PickWeaponAllowedFor2Player() {
    unsigned int uVar1;

    uVar1 = this->m_weapons[(char)this->m_playerData->m_nChosenWeapon].Func_771290();
    if ((char)uVar1 == '\0') {
        this->m_playerData->m_nChosenWeapon = 0;
    }
    return;
}

// 0x627750 target: ??_GCPlayerPed@@UAEPAXI@Z
