// Boundary: unproven: CEventVehicleDamageWeapon and CTaskSimpleFight (0x63bb20-0x63cd1e); the rest of CTaskSimpleFight is src/Tasks/TaskTypes/TaskSimpleFight.cpp
// 0x63bb20-0x63cd1e: trivial virtual overrides.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#define CEVENT_EDITABLE_DTOR_OUT_OF_LINE // the CEventSoundQuiet dtor ends by calling the base dtor 0x4b3c80 (the original does)
#include <stdlib.h>
#include "Task.h"
#include "Event.h"
#include "EventGroup.h"
#include "EventEditableResponse.h"
#include "tasks/TaskSimpleClasses.h"
#include "events/EventClasses.h"
#include "Ped.h"
#include "PedStats.h"
#include "PedIntelligence.h"
#include "FxManager.h"
#include "Vector.h"
#include "Vehicle.h"
#include <new>
#include "MeleeCombo.h"
#include "AnimBlock.h"
#include "AnimBlendAssocGroup.h"
#include "Weapon.h"
#include "rw_api.h"
#include "ControllerCameraDrafts.h"
#include "events/EventGlobalGroup.h"
#include "AnimManager.h"
#include "Crime.h"
#include "Clock.h"
#include "PedObstacleRouting.h"
#include "Stats.h"
#include "Streaming.h"
#include "WeaponProjectiles.h"
#include "TaskSimpleFightCombo.h"

// Draft callees (one declaration per address; signatures are Ghidra's, not verified).
int gAeDoubleHitDelaysMs[3] = {300, 400, 500}; // 0x946710

// This unit inlines the dtor below (0x5faa00 is its out-of-line copy, in PedMethods.cpp): it saw an inline definition.
#ifndef GTA_PORT // the port keeps one body: PedMethods.cpp
inline CEventSoundQuiet::~CEventSoundQuiet() {
    if (m_entity)
        m_entity->CleanUpOldReference(&m_entity);
}
#endif

// 0x63bb20
CEventVehicleDamageWeapon::CEventVehicleDamageWeapon(CVehicle* veh, CEntity* by, int weapon)
    : CEventVehicleDamage(veh, by, weapon) {}

// 0x63bb50
CEventVehicleDamageWeapon::~CEventVehicleDamageWeapon() {}

// 0x63bb60
int CEventVehicleDamageWeapon::GetEventType() { return 41; }

// 0x63bb70
CEvent* CEventVehicleDamageWeapon::CloneEditable() { return new CEventVehicleDamageWeapon(field_14, m_attacker, m_weaponType); }

// 0x63bcc0
CTaskSimpleFight::CTaskSimpleFight(CEntity* target, int a, unsigned time) {
    field_8 = 0;
    field_9 = 1;
    field_a = 0;
    anim_group = 0x21;
    field_12 = 0;
    field_14 = 0;
    field_15 = 0;
    m_pTargetEntity = target;
    attack_anim = 0;
    stance_anim = 0;
    m_nComboSet = -1;
    combo_move = -1;
    field_26 = (char)a;
    m_nLastCommand = 0;
    if (m_pTargetEntity) m_pTargetEntity->RegisterReference(&m_pTargetEntity);
    m_nIdlePeriod = time > 60000 ? 60000 : time;
}

// 0x63bd60
int CTaskSimpleFight::GetTaskType() { return 1016; }


// 0x63bd70 target: ??1CTaskSimpleFight@@UAE@XZ
CTaskSimpleFight::~CTaskSimpleFight() {
    if (m_pTargetEntity) m_pTargetEntity->CleanUpOldReference(&m_pTargetEntity);
    if (attack_anim) attack_anim->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
    if (stance_anim) stance_anim->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
    if (field_a != 0 && anim_group != 0x21) {
        CAnimBlock* blk = gAnimAssocGroups[anim_group].block;
        CAnimManager::RemoveAnimBlockRef(blk - gAnimBlocks);
        field_a = 0;
    }
}

// 0x63bc20
int CTaskSimpleDuck::IsTaskInUseByOtherTasks() {
    if (field_1c == 0.0f && field_20 == 0.0f && m_DuckAnim &&
        !(m_DuckAnim->blendAmount < 1.0f) && !m_duckFlags[1] && m_ShotWhizzingCounter <= 0)
        return 0;
    return 1;
}

// 0x63bc70
int CTaskSimpleDuck::StopFireGun() {
    if (field_1c == 0.0f && m_DuckAnim && !(m_DuckAnim->blendAmount < 1.0f) &&
        !m_duckFlags[1] && m_ShotWhizzingCounter <= 0)
        return false;
    return true;
}


// 0x63bbd0 target: ??_GCEventVehicleDamageWeapon@@UAEPAXI@Z

// 0x63c060
char CTaskSimpleFight::PickCombo(CPed* ped, char param_3) {
    CPed* param_2 = ped;
    CAnimBlock* pbVar1;
    CWeaponInfo* puVar2;
    const char* blockName;
    int iVar3;
    char cStack0000000b;

    if (param_3 < '\0') {
        iVar3 = this->anim_group;
        if ((iVar3 != 0x21) && (this->field_a == '\0')) {
            pbVar1 = gAnimAssocGroups[iVar3].block;
            if (pbVar1 == 0) {
                blockName = CAnimManager::GetAnimBlockName(iVar3);
                pbVar1 = CAnimManager::GetAnimationBlock(blockName);
            }
            if (pbVar1->isLoaded != 0) {
                CAnimManager::AddAnimBlockRef((int)(pbVar1 - gAnimBlocks));
                this->field_a = 1;
            }
        }
        return '\0';
    }
    if ((param_3 != '\x02') && (param_3 != '\0')) {
        if (param_3 < '\v') {
            return '\0';
        }
        if ('\x0e' < param_3) {
            return '\0';
        }
    }
    puVar2 = GetWeaponInfo(((short)(unsigned int)param_2->m_weapons[ped->m_currentWeaponSlot].type), '\x01');
    cStack0000000b = puVar2->m_nBaseCombo;
    if (param_3 == '\f') {
        cStack0000000b = ped->m_nFightingStyle;
    } else {
        if (cStack0000000b == '\x04') {
            if ((param_3 != '\x02') && (param_3 != '\0')) goto LAB_0063c148;
            cStack0000000b = ped->m_nFightingStyle;
        }
        if ((param_3 == '\0') && ((gMeleeCombos[cStack0000000b - 4].flags & 0x400) == 0)) {
            return '\x04';
        }
    }
LAB_0063c148:
    iVar3 = (int)cStack0000000b;
    if (gMeleeCombos[iVar3 - 4].animGroup == 0x21) {
        return cStack0000000b;
    }
    if (gMeleeCombos[iVar3 - 4].animGroup == this->anim_group) {
        if (this->field_a != '\0') {
            return cStack0000000b;
        }
    } else {
        if (this->field_a != '\0') {
            CAnimManager::RemoveAnimBlockRef((int)(gAnimAssocGroups[this->anim_group].block - gAnimBlocks));
            this->field_a = 0;
        }
        this->anim_group = gMeleeCombos[iVar3 - 4].animGroup;
    }
    pbVar1 = gAnimAssocGroups[this->anim_group].block;
    if (pbVar1 == 0) {
        blockName = CAnimManager::GetAnimBlockName(this->anim_group);
        pbVar1 = CAnimManager::GetAnimationBlock(blockName);
    }
    if (pbVar1->isLoaded == 0) {
        RequestModel((int)(pbVar1 - gAnimBlocks) + 25575, (unsigned int)8);
        if (('\n' < this->field_26) && (this->field_26 < '\x0f')) {
            this->field_26 = 0xb;
        }
        return '\x04';
    }
    CAnimManager::AddAnimBlockRef((int)(pbVar1 - gAnimBlocks));
    this->field_a = 1;
    return cStack0000000b;
}

// 0x63bfa0
long double CTaskSimpleFight::GetStrikeDamage(CPed* param_2) {
    unsigned char bVar1;
    int iVar2;
    bool bVar3;
    long double fVar4;
    float local_8;

    bVar1 = gMeleeCombos[this->m_nComboSet - 4].damage[this->combo_move];
    local_8 = (float)bVar1;
    bVar3 = param_2->IsPlayer();
    if (!bVar3) {
        iVar2 = param_2->m_weapons[param_2->m_currentWeaponSlot].type;
        if (iVar2 == 1) {
            return (long double)(local_8 * (float)1.5);
        }
        if (iVar2 == 0) {
            local_8 = param_2->m_pedStats->m_fAttackStrength * local_8;
        }
        return (long double)local_8;
    }
    if ((param_2->m_playerData->m_nPlayerFlags & 2) != 0) {
        return (long double)5e+01f;
    }
    fVar4 = (long double)GetStatModifier(4);
    return (long double)(float)(fVar4 * (long double)bVar1);
}


// 0x63be20
bool CTaskSimpleFight::ControlFight(CEntity* target, char mode) {
    CEntity* old = this->m_pTargetEntity;
    this->field_9 = 1;
    if (target != old) {
        if (old != 0) {
            old->CleanUpOldReference(&this->m_pTargetEntity);
        }
        this->m_pTargetEntity = target;
        if (target != 0) {
            target->RegisterReference((CEntity**)&this->m_pTargetEntity);
        }
    }
    if (mode > this->field_26) {
        this->field_26 = mode;
    }
    return true;
}

// 0x63be90
// thiscall (ecx = the fight task), four stack arguments (ret 0x10): the two peds and the opponent's combo / hit counter.
unsigned char CTaskSimpleFight::BeHitWhileBlocking(CPed* param_2, CPed* param_3, char param_4, char param_5) {
    CTaskSimpleFight* param_1 = this;
    if (param_1->m_nLastCommand != 2) return 0;
    CAnimBlendAssociation* obj = param_1->attack_anim;
    if (obj == 0 || (obj->flags & 1)) return 0;
    float fVar2 = obj->currentTime;
    float fVar3 = obj->hier->totalTime;
    if (!(fVar3 >= fVar2 && fVar3 != fVar2)) return 0;

    CMatrixLink* iVar5 = param_2->m_matrix;
    float* pfVar7 = &iVar5->pos.x;
    if (iVar5 == 0) pfVar7 = &param_2->m_placement.x;
    float* pfVar6 = &param_3->m_matrix->pos.x;
    if (param_3->m_matrix == 0) pfVar6 = &param_3->m_placement.x;
    fVar2 = iVar5->up.z * (pfVar6[2] - pfVar7[2]) + iVar5->up.x * (pfVar6[0] - pfVar7[0]) +
            iVar5->up.y * (pfVar6[1] - pfVar7[1]);
    if (param_4 == 8 || param_4 == 10 || param_4 == 11 || param_4 == 12) {
        char cVar4 = param_1->m_nComboSet;
        if (cVar4 < 8 || cVar4 > 12 || cVar4 == 9) return 0;
    }
    if (param_4 == 9) {
        char cVar4 = param_1->m_nComboSet;
        if (cVar4 < 8 || cVar4 > 12) return 0;
    } else if (param_4 == 7 && param_5 == 1) {
        return 0;
    }
    if (fVar2 >= 0.3f) {
        param_1->attack_anim->flags |= 1;
        return 1;
    }
    return 0;
}

// 0x63c220
void CTaskSimpleFight::SetPlayerMoveAnim(CPed* arg2) {
    CAnimBlendAssociation* iVar5 = GetAssociation(arg2->m_rwObject,0x29);
    CAnimBlendAssociation* iVar6 = GetAssociation(arg2->m_rwObject,0x2a);
    CAnimBlendAssociation* local_8 = GetAssociation(arg2->m_rwObject,0x2b);
    CAnimBlendAssociation* iVar7 = GetAssociation(arg2->m_rwObject,0x2c);
    float fightLen = 0.0f; // the length of the fight stick (x, y), the asm stores the sum of squares first
    if (this->field_26 != 0 || this->m_nComboSet != 0) {
        float sumSq = arg2->m_playerData->m_vecFightMovementX * arg2->m_playerData->m_vecFightMovementX +
                      arg2->m_playerData->m_vecFightMovementY * arg2->m_playerData->m_vecFightMovementY;
        fightLen = sqrt(sumSq);
    }
    if ((this->field_26 != 0 || this->m_nComboSet != 0) &&
        0.1f <= fightLen) {
        float a10 = arg2->m_playerData->m_vecFightMovementY, a0c = arg2->m_playerData->m_vecFightMovementX;
        float fVar2 = (a10 < 0 ? -a10 : a10) + (a0c < 0 ? -a0c : a0c);
        float fVar3 = arg2->m_playerData->m_vecFightMovementX / fVar2;
        fVar2 = arg2->m_playerData->m_vecFightMovementY / fVar2;
        if (fVar3 <= 0.0f) {
            if (fVar3 < 0.0f) {
                if (iVar7 != 0) iVar7->blendAmount = 0.0f;
                if (iVar6 == 0) iVar6 = CAnimManager::AddAnimation(arg2->m_rwObject, 0, 0x2a);
                iVar6->blendAmount = -fVar3;
            }
        } else {
            if (iVar6 != 0) iVar6->blendAmount = 0.0f;
            if (iVar7 == 0) iVar7 = CAnimManager::AddAnimation(arg2->m_rwObject, 0, 0x2c);
            iVar7->blendAmount = fVar3;
        }
        if (fVar2 >= 0.0f) {
            if (fVar2 > 0.0f) {
                if (iVar5 != 0) iVar5->blendAmount = 0.0f;
                if (local_8 == 0) local_8 = CAnimManager::AddAnimation(arg2->m_rwObject, 0, 0x2b);
                local_8->blendAmount = fVar2;
            }
        } else {
            if (local_8 != 0) local_8->blendAmount = 0.0f;
            if (iVar5 == 0) iVar5 = CAnimManager::AddAnimation(arg2->m_rwObject, 0, 0x29);
            iVar5->blendAmount = -fVar2;
        }
        this->m_nComboSet =1;
        this->m_nLastCommand = this->field_26;
        this->field_26 = 0;
        return;
    }
    float uVar4 = -8.0f;
    if (iVar5 != 0) iVar5->blendDelta = uVar4;
    if (iVar6 != 0) iVar6->blendDelta = uVar4;
    if (local_8 != 0) local_8->blendDelta = uVar4;
    if (iVar7 != 0) iVar7->blendDelta = uVar4;
    this->m_nComboSet =0;
    this->field_26 = 0;
    this->m_nLastCommand = 0;
}
// 0x63c450
// Partial draft. The SEH frame (ExceptionList, cleanup funclets) and the stack CEventSoundQuiet
// object are not reconstructed; the calls that use them are kept. Args of BeHitWhileBlocking not reconciled.
CPed* CTaskSimpleFight::FightHitPed(CPed* arg2, CPed* arg3, CVector* arg4, CVector* arg5, int arg6) {
    CPed* param_2 = arg2;
    CPed* param_3 = arg3;
    short param_6 = (short)arg6;
    CPed* saved = param_2;
    if (arg3->IsPlayer()) {
        CTask* piVar3 = param_3->m_intelligence->GetTaskManager()->GetActiveTask();
        int r = piVar3->GetTaskType();
        if (r == 0xcd) return 0;
    }
    if (param_3->m_intelligence->GetTaskFighting() != 0) {
        unsigned int uVar10 = (unsigned char)this->combo_move;
        unsigned int uVar5 = (unsigned char)this->m_nComboSet;
        CTask* fightTask = param_3->m_intelligence->GetTaskFighting();
        if (((CTaskSimpleFight*)fightTask)->BeHitWhileBlocking(param_3, param_2, uVar5, uVar10)) {
            int idx = this->m_nComboSet - 4;
            arg2->m_audio.AddAudioEvent(gMeleeCombos[idx].animB[this->combo_move], -9.0f, 1.0f, arg3, 0, 0, 0);
            if (this->m_nComboSet != 5) return 0;
            char cv = this->combo_move;
            if (cv < 0 || cv > 2) return 0;
            arg2->m_audio.AddAudioEvent(gMeleeCombos[idx].animB[cv], -9.0f, 1.0f, arg3, 0, 0, gAeDoubleHitDelaysMs[cv]);
            return (CPed*)0;
        }
    }
    GetWeaponInfo((int)(unsigned int)param_2->m_weapons[arg2->m_currentWeaponSlot].type, 1);
    int iVar4 = this->m_nComboSet - 4;
    unsigned int uVar6 = (int)GetStrikeDamage(param_2); // the damage: the function returns it in st0
    this->field_14 = 0xff;
    CVector* iVar7 = (arg2->m_matrix == 0) ? (CVector*)&param_2->m_placement : &arg2->m_matrix->pos;
    unsigned int uVar8 = ComputePedShotSide(param_3, iVar7);
    long long local_18 = (long long)uVar8 << 32;
    unsigned int slot = (unsigned int)param_2->m_weapons[arg2->m_currentWeaponSlot].type;
    char cVar2 = GenerateDamageEvent(param_3, param_2, slot, uVar6, param_6, uVar8);
    char cStack17 = cVar2 != 0;
    if (param_2->m_weapons[arg2->m_currentWeaponSlot].type == 9) arg2->m_weaponAudio.AddAudioEvent(0x9b);

    if ((unsigned int)((unsigned long long)local_18 >> 32) == 0) {
        cVar2 = this->combo_move;
        if (this->m_nComboSet == 5 && cVar2 >= 0 && cVar2 < 3) {
            arg2->m_audio.AddAudioEvent(gMeleeCombos[iVar4].animA[cVar2], 0.0f, 1.0f, arg3, 0, 0, 0);
            uVar6 = gAeDoubleHitDelaysMs[this->combo_move];
            uVar8 = gMeleeCombos[iVar4].animA[this->combo_move];
        } else if (this->m_nComboSet == 7 && this->combo_move == 1) {
            arg2->m_audio.AddAudioEvent(gMeleeCombos[iVar4].animA[1], 0.0f, 1.0f, arg3, 0, 0, gAeDoubleHitDelaysMs[1]);
            int i7 = this->combo_move;
            float fVar1 = (float)gAeDoubleHitDelaysMs[i7];
            if (gAeDoubleHitDelaysMs[i7] < 0) fVar1 = fVar1 + 4294967300.0f;
            uVar8 = gMeleeCombos[iVar4].animA[i7];
            float scaled = fVar1 * (float)2.799999952316284;
            local_18 = (long long)(scaled >= 0 ? scaled + 0.5f : scaled - 0.5f);
            uVar6 = (unsigned int)local_18;
        } else {
            uVar8 = gMeleeCombos[iVar4].animA[this->combo_move];
            uVar6 = 0;
        }
    } else {
        arg2->m_audio.AddAudioEvent(gMeleeCombos[iVar4].animB[this->combo_move], 0.0f, 1.0f, arg3, 0, 0, 0);
        cVar2 = this->combo_move;
        if (this->m_nComboSet != 5 || cVar2 < 0 || cVar2 > 2) goto skip_final;
        uVar6 = gAeDoubleHitDelaysMs[cVar2];
        uVar8 = gMeleeCombos[iVar4].animB[cVar2];
    }
    arg2->m_audio.AddAudioEvent(uVar8, 0.0f, 1.0f, arg3, 0, 0, uVar6);
skip_final:
    if (arg2->IsPlayer()) arg2->Say(0x59, 0, 1.0f, 0, 0, 0);

    float quietPos[3] = {0.0f, 0.0f, 0.0f};
    local_18 = 0;
    CEventSoundQuiet local_60((CEntity*)arg2, 55.0f, -1, (CVector*)quietPos); // the stack event (0x5fc2f0); its dtor does the reference cleanup + 0x4b3c80
    uVar6 = 0;
    GetEventGlobalGroup()->Add((CEvent*)&local_60, uVar6 != 0);
    cVar2 = this->m_nComboSet;
    int limit;
    if (cVar2 >= 8 && cVar2 <= 12) {
        limit = 100;
    } else if (cVar2 == 4 && this->combo_move == 4) {
        limit = -1;
    } else {
        limit = (int)(100.0 - arg3->m_fHealth);
    }
    if ((int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 100.0) < limit) {
        CVector local_34 = *arg4;
        CVector local_28;
        CMatrixLink* ent = arg3->m_matrix;
        float* pfVar9 = (ent == 0) ? &param_3->m_placement.x : &ent->pos.x;
        CMatrixLink* ent2 = saved->m_matrix;
        float* pfVar11 = (ent2 == 0) ? &saved->m_placement.x : &ent2->pos.x;
        local_28.x = pfVar11[0] - pfVar9[0];
        local_28.y = pfVar11[1] - pfVar9[1];
        local_28.z = pfVar11[2] - pfVar9[2];
        local_28.Normalise();
        if (!arg3->IsAlive()) {
            local_28.x = 0.0f;
            local_28.y = 0.0f;
            local_28.z = 2.0f;
        }
        cVar2 = this->m_nComboSet;
        uVar6 = 8;
        if (cVar2 >= 8 && cVar2 <= 12) {
            uVar6 = 0x10;
            if (arg3->IsAlive()) {
                float f = (float)1.5;
                local_28.x *= f;
                local_28.y *= f;
                local_28.z *= f;
            }
        }
        gFx.AddBlood(&local_34, &local_28, uVar6, arg3->m_fContactSurfaceBrightness);
    }
    return cStack17 ? param_3 : 0;
}


// Draft, not matched. Not reconstructed: the SEH frame, the float returned by GetStrikeDamage (used
// as 1.0f here), the stack CEventVehicleDamageWeapon objects (their calls are kept), and the
// exact argument packing of the vtable call. Kept as the Ghidra shape.
// 0x63ca30
void CTaskSimpleFight::FightHitCar(CPed* ped, CEntity* veh, CVector* pos, CVector* normal, short piece, unsigned char surface) {
    CVehicle* vehicle = (CVehicle*)veh; // proved: the vehicle's health is read here, its driver / passengers told below
    float before = vehicle->m_fHealth;
    GetStrikeDamage(ped);
    int slot = ped->m_weapons[ped->m_currentWeaponSlot].type;
    if (slot == 9) {
        RpHAnimHierarchy* ev = (RpHAnimHierarchy*)GetAnimHierarchyFromSkinClump(ped->m_rwObject);
        int idx = RpHAnimIDGetIndex(ev, 0x18);
        RwMatrix* base = RpHAnimHierarchyGetMatrixArray(ev);
        CVector direction(base[idx].at.x, base[idx].at.y, base[idx].at.z);
        CVector across(0.0f, 0.0f, 0.0f);
        gFx.AddSparks(pos, &direction, 2.0f, 32, across, 1, 0.3f, 1.0f);
    } else {
        vehicle->VehicleDamage(1.0f, piece, ped, pos, normal, slot);
    }
    ReportCrime(0x15, vehicle, ped);
    if (vehicle->m_driver != 0) { // the driver is told
        CEventVehicleDamageWeapon ev(vehicle, ped, 5);
        vehicle->m_driver->m_intelligence->GetEventGroup()->Add(&ev, false);
    }
    for (int i = 0; i < (int)vehicle->m_nMaxPassengers; i++) { // and each passenger
        CPed* pass = vehicle->m_passengers[i];
        if (pass != 0) {
            CEventVehicleDamageWeapon ev(vehicle, ped, 5);
            pass->m_intelligence->GetEventGroup()->Add(&ev, false);
        }
    }
    if (vehicle->m_fHealth < before) {
        vehicle->m_nLastWeaponDamageType = (unsigned char)slot;
        vehicle->m_pLastDamageEntity = ped;
        ped->RegisterReference(&vehicle->m_pLastDamageEntity);
    }
    if (ped->m_weapons[ped->m_currentWeaponSlot].type == 9) ped->m_weaponAudio.AddAudioEvent(0x9b);
    ped->m_audio.AddAudioEvent(gMeleeCombos[m_nComboSet - 4].animA[combo_move], 0.0f, 1.0f, veh, surface, 0, 0);
    gFx.AddPunchImpact(pos, normal, 4);
}
