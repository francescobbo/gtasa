// Boundary: unproven (objmap low confidence for 0x4b3370-0x4c0b10): split by class, CDamageCalc.

#include "Common.h"
#include "Pad.h"
#include <math.h>
#include "DataGlobals.h"
#include "ColSphere.h"
#include "RdataConsts.h"
#include "DecisionMakers.h"
#include "EventHandler.h"
#include "EventGroup.h"
#include "Ped.h"
#include "IkMgr.h"
#include "Vehicle.h"
#include "C2dEffect.h"
#include "Object.h"
#include <stdlib.h>
#include "Event.h"
#include "EventIntSlot.h"
#include "EventEditableResponse.h"
#include "Pool.h"
#include "events/EventClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "Task.h"
#include "Matrix.h"
#include "Weapon.h"
#include "tasks/TaskSimpleClasses.h"
#include "PedIntelligence.h"
#include "Vector2D.h"
#include "DelayedEvent.h"
#include "MeleeCombo.h"
#include "DamageCalc.h"
#include "PedGroup.h"
#include "Placeable.h"
#include "PlayerInfo.h"
#include "PlayerPed.h"
#include "Bike.h"
#include "Automobile.h"
#include "Wanted.h"
#include "Timer.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "World.h"
#include "AnimBlendAggregate.h"
#include "PedObstacleRouting.h"
#include "PedPopulation.h"

// This unit inlines the dtor (0x4b5190 is its out-of-line copy, in CEvent.cpp): it saw an inline definition.
inline CEventDamage::~CEventDamage() {
    if (m_pSourceEntity) m_pSourceEntity->CleanUpOldReference(&m_pSourceEntity);
}

extern char gCheatActive[0x5c]; // 0x9e0c58
extern ObjectPool<CEventPoolSlot>* g_eventPool; // 0xc018c4
extern float g_c97e7c; // 0xc97e7c (a facing threshold)
extern double g_9158ac; // 0x9158ac
float LimitAngle(float);                                                                // 0x54ca40
// placeholders for the ped / task-manager calls the events make (names from behaviour where noted)
int Func_4b36b0();                         // 0x4b36b0
bool Func_6399d0(CTask* t);                                     // 0x6399d0
int RandomRange(int lo, int hi);                                // 0x407320 random int in [lo, hi)
extern const int g_8b764c;                                      // 0x8b764c
#define INTEL(p) (((CPed*)(p))->GetIntelligence())
#define TASKMGR(p) (&INTEL(p)->m_TaskMgr)
#define ALIVE(p) (((CPed*)(p))->IsAlive())
extern float gRain;     // 0xd0d074
int Func_4c5610(CEvent*); // 0x4c5610
void FlushInformFriendsEvents();        // 0x4b3a70
void FlushInformGroupEvents();        // 0x4b3c00

extern float g_9158a8;             // 0x9158a8
int Func_4b36b0();
void FlushInformFriendsEvents();
void FlushInformGroupEvents();

int AreFriends(CPed* a, CPed* b); // 0x61e110 either respects / likes the other

bool Func_54d7e0();                // 0x54d7e0 (the flag at 0xbffed8)

// 0x4b4bf0 target: ??0CDamageCalc@@QAE@PAVCEntity@@MHH_N@Z
CDamageCalc::CDamageCalc(CEntity* a0, float a1, int a2, int a3, bool a4) {
    field_4 = a1;
    field_0 = a0;
    field_8 = a3;
    field_c = a2;
    field_10 = a4;
}

// 0x4b4c20
CDamageCalc::~CDamageCalc() {}

// name from gta-reversed (by behaviour, signature): CPedDamageResponseCalculator::AccountForPedDamageStats
// 0x4b4c30
void CDamageCalc::AccountForPedDamageStats(CPed* ped, CDamageResponse* resp) {
    bool unchanged = field_4 == g_9158a8;
    if (ped->IsPlayer())
        field_4 = field_4 * 0.33000001311302185; // the original's double constant holds 0.33f's bits
    else
        field_4 = ped->m_pedStats->m_fDefendWeakness * field_4;
    CEntity* src = field_0;
    if (src && src->m_type == 3 && ((CPed*)src)->IsPlayer()) {
        if (!PedsInSameGroup(ped, (CPed*)field_0))
            return;
        if (field_c == 0x33 || field_c == 0x25)
            return;
        if (unchanged)
            return;
    } else {
        if (ped && ped->IsPlayer()) {
            if (!field_0)
                return;
            if (field_0->m_type == 3 && (char)AreFriends(ped, (CPed*)field_0))
                goto scale;
        }
        if (!field_0)
            return;
        if (field_0->m_type != 3)
            return;
        if (ped->m_createdBy != 2)
            return;
        if (!PedsInSameGroup(ped, (CPed*)field_0))
            return;
        if (field_c == 0x33 || field_c == 0x25)
            return;
    }
scale:
    // volatile: the original stores f and reloads it before the compare (codegen only)
    volatile float f = field_4 * 0.1f; // the original's double constant holds 0.1f's bits
    if (f > 12.5)
        f = 12.5f;
    field_4 = f;
}

// name from gta-reversed (by behaviour, signature): CPedDamageResponseCalculator::AccountForPedArmour
// 0x4b4d60
void CDamageCalc::AccountForPedArmour(CPed* ped, CDamageResponse* resp) {
    if (ped->m_fArmour != 0.0f && field_c != 0x35 && field_c != 0x36) {
        if ((CPed*)FindPlayerPed(-1) == ped)
            gPlayerInfos[gPlayerIndex].m_nLastTimeArmourLost = gTimeMs;
        if (field_4 <= ped->m_fArmour) {
            resp->field_4 = field_4;
            ped->m_fArmour -= field_4;
            field_4 = 0.0f;
            return;
        }
        field_4 -= ped->m_fArmour;
        resp->field_4 = ped->m_fArmour;
        ped->m_fArmour = 0.0f;
    }
}

// name from gta-reversed (by behaviour, signature): CPedDamageResponseCalculator::ComputeWillForceDeath
// 0x4b4e20
bool CDamageCalc::ComputeWillForceDeath(CPed* ped, CDamageResponse* resp) {
    volatile bool result = false; // the original keeps it in its stack slot ([ebp-1]), no free register
    if (ped->m_nSecondPedFlags & 0x1000)
        return false;
    switch (field_c) {
        case 8: {
            CEntity* src = field_0;
            if (!src || src->m_type != 3 || !((CPed*)src)->IsPlayer())
                goto done;
            CPed* p = (CPed*)field_0;
            if (!p->GetIntelligence()->GetTaskFighting())
                goto done;
            if (((CTaskSimpleFight*)p->GetIntelligence()->GetTaskFighting())->m_nComboSet != 11)
                goto done;
            if (((CTaskSimpleFight*)p->GetIntelligence()->GetTaskFighting())->combo_move == 2 && (rand() & 1))
                break;
            if (rand() & 7)
                goto done;
            result = true;
            return result;
        }
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1a:
        case 0x1b:
        case 0x1c:
        case 0x1d:
        case 0x1e:
        case 0x1f:
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x26:
        case 0x34: {
            int chance;
            if (ped->IsPlayer() || (ped->m_nSecondPedFlags & 0x1000))
                chance = 1;
            else if (field_c == 0x22 || field_c == 0x21)
                chance = 0;
            else
                chance = rand() & 7;
            if (!((ped->m_nPedFlags & 0x100) && ped->m_pVehicle && !ped->IsPlayer() && !(ped->m_nSecondPedFlags & 0x1000))) {
                if (!ped->IsPlayer() && field_0 && field_0->m_type == 3 && ((CPed*)field_0)->IsPlayer()) {
                    CPlayerPedData* data = ((CPed*)field_0)->m_playerData;
                    if (data->m_nTargetBone == 5 || (data->m_nPlayerFlags & 8))
                        goto headshot;
                }
                if (chance)
                    goto done;
            }
        headshot:
            if (field_8 != 9)
                goto done;
            result = true;
            return result;
        }
        case 0x10:
        case 0x23:
        case 0x24:
        case 0x27:
        case 0x33:
            if (!Func_54d7e0())
                goto done;
            if (ped->IsPlayer())
                goto done;
            if (ped->m_nPedFlags & 0x100)
                goto done;
            if (!(field_4 + 1.0 > ped->m_fHealth))
                goto done;
            break;
        default:
            goto done;
    }
    result = true;
done:
    return result;
}

// name from gta-reversed (by behaviour, signature): CPedDamageResponseCalculator::IsBleedingWeapon
// 0x4b5030
bool CDamageCalc::IsBleedingWeapon(CPed* ped) {
    if (ped->IsPlayer())
        return false;
    if (field_c == 4 || field_c == 8 || field_c == 9)
        return true;
    return false;
}

// name from gta-reversed (by behaviour, signature): CPedDamageResponseCalculator::ComputeWillKillPed
// 0x4bada0
void CDamageCalc::ComputeWillKillPed(CPed* ped, CDamageResponse* resp, bool speech) {
    if (ped->IsPlayer() && gCheatActive[61] && field_c < 0x2f)
        return;
    float oldHealth = ped->m_fHealth;
    resp->field_9 = ComputeWillForceDeath(ped, resp);
    if (gCheatActive[67] && (field_c == 0 || field_c == 1 || field_c == 0x2e))
        field_4 = ped->m_fHealth;
    if (resp->field_9)
        goto killed;
    if (field_c == 0x36 && field_10) {
        resp->field_8 = 0;
        float h = ped->m_fHealth - field_4;
        if (h < 5.0)
            h = 5.0;
        ped->m_fHealth = h;
        resp->field_0 = oldHealth - h;
        if (!speech)
            return;
    } else {
        if (ped->m_fHealth - field_4 < 1.0)
            goto killed;
        resp->field_8 = 0;
        resp->field_0 = field_4;
        float h = ped->m_fHealth - field_4;
        ped->m_fHealth = h;
        if (!speech)
            return;
        if (field_c == 0x35) {
            ped->Say(0x165, 0, 1.0f, 0, 0, 0);
            return;
        }
        if (5.0f <= field_4 || h <= 10.0f) {
            ped->Say(0x158, 0, 1.0f, 0, 0, 0);
            return;
        }
    }
    ped->Say(0x159, 0, 1.0f, 0, 0, 0);
    return;
killed:
    resp->field_8 = 1;
    resp->field_0 = ped->m_fHealth;
    ped->m_fHealth = 0.0f;
}

// name from gta-reversed (by behaviour, signature): CPedDamageResponseCalculator::ComputeDamageResponse (our class: CDamageCalc)
// 0x4bdb30
void CDamageCalc::ComputeDamageResponse(CEntity* target, CDamageResponse* response, bool speech) {
    if (response->field_a)
        return;
    CPed* ped = (CPed*)target;
    response->field_0 = 0.0f;
    response->field_4 = 0.0f;
    response->field_8 = 0;
    response->field_9 = 0;
    response->field_a = 1; // 0x4bdb69 writes 0x01010000: +0xa = 1, +0xb = 1
    response->field_b = 1;
    AccountForPedDamageStats(ped, response);
    AccountForPedArmour(ped, response);
    ComputeWillKillPed(ped, response, speech);
    if (field_0) {
        CEntity* src = field_0;
        if (src == (CEntity*)FindPlayerPed(-1) || (src = field_0, src == (CEntity*)FindPlayerVehicle(-1, false))) {
            if (src != (CEntity*)ped && response->field_0 + response->field_4 > 3.0)
                gPlayerInfos[gPlayerIndex].m_nHavocCaused++;
        }
    }
    if (ped == (CPed*)FindPlayerPed(-1))
        ((CPed*)FindPlayerPed(-1))->AnnoyPlayerPed(false);
    if (ped->IsPlayer() && field_0 && field_0->m_type == 3) {
        auto flags = ped->m_nPedFlags; // a copy reproduces the original's operand order (shape only)
        CEventDamage ev(field_0, 0, field_c, field_8, 0, false, (flags >> 8) & 1);
        ((CPlayerPed*)ped)->MakeGroupRespondToPlayerTakingDamage(&ev);
    }
    if (response->field_0 + response->field_4 > 0.0) {
        if (!ped->IsPlayer() && (field_c == 4 || field_c == 8 || field_c == 9))
            ped->m_nBleedingFrames = (char)200;
        if (ped == (CPed*)FindPlayerPed(-1))
            gPlayerInfos[gPlayerIndex].m_nLastTimeEnergyLost = gTimeMs;
        ped->m_nLastWeaponDamage = (char)field_c;
        if (field_0) {
            ped->m_pLastEntityDamage = (CPed*)((intptr_t)field_0);
            field_0->RegisterReference((CEntity**)&ped->m_pLastEntityDamage);
            ped->m_nLastDamageTime = gTimeMs;
            CEntity* src = field_0;
            if (src->m_type == 3 && ((CPed*)src)->IsPlayer()) {
                int idx = ((CPed*)FindPlayerPed(-1))->m_playerData->m_nPlayerGroup; // the player's group
                gPedGroups[idx].membership.IsMember(ped);
            }
        }
    }
}
