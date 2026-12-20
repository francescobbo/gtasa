// Boundary: unproven: objmap high confidence for 0x624f50-0x62d160 as one object; kept as the address run 0x6261d0-0x627620 (CPlayerPed info, CPed wanted level and crosshair scale)
// Unit 0x625f30–0x627771: reconstructed game code.
#include <stddef.h> // intptr_t
#include "PlayerPed.h"
#include "Wanted.h"
#include "Weapon.h"
#include "AnimBlendAssoc.h"
#include "AnimStaticAssoc.h"
#include "AnimManager.h"
#include "DataGlobals.h"
#include "Stats.h"
#include "WeaponProjectiles.h"
#include "tasks/TaskPlaceholders.h"
#ifdef GTA_PORT
#include "Timer.h"
#endif


float gCastDraft_945c4c = 1.0f; // 0x945c4c
float gCastDraft_945c50 = 0.5f; // 0x945c50
float gCastDraft_945c54 = 15.0f; // 0x945c54

// 0x6261d0
void CPlayerPed::UpdatePlayerInfo() {
    int iVar1;
    CAnimBlendAssociation* pvVar2;
    CAnimBlendStaticAssociation* pvVar3;
    CAnimBlendAssociation* pvVar4;
    int local_1c[6];

    local_1c[0] = 0;
    local_1c[1] = 1;
    local_1c[2] = 2;
    local_1c[3] = 3;
    local_1c[4] = 5;
    local_1c[5] = 0;
    do {
        iVar1 = local_1c[local_1c[5]];
        pvVar2 = GetAssociation(this->m_rwObject, iVar1);
        if (pvVar2 != (void*)0x0) {
            pvVar3 = CAnimManager::GetAnimAssociation(this->m_animGroup, iVar1);
            if (pvVar2->hier->hash != pvVar3->hier->hash) {
                pvVar4 = CAnimManager::AddAnimation((void*)this->m_rwObject, this->m_animGroup, iVar1);
                pvVar4->blendDelta = pvVar2->blendDelta;
                pvVar4->blendAmount = pvVar2->blendAmount;
                pvVar2->flags = pvVar2->flags | 4;
                pvVar2->blendDelta = -1e+03f;
            }
        }
        local_1c[5] = local_1c[5] + 1;
    } while (local_1c[5] < 5);
    return;
}

// 0x626b30
void CPed::SetWantedLevel(int param_2) {
    // sic: retail makes this call with null this when player data is absent; the target dereferences it.
    CWanted* wanted = m_playerData ? m_playerData->m_pWanted : 0;
    wanted->SetWantedLevel(param_2);
}

// 0x626b60
void CPed::RaiseWantedLevel(int param_2) {
    // sic: retail makes this call with null this when player data is absent; the target dereferences it.
    CWanted* wanted = m_playerData ? m_playerData->m_pWanted : 0;
    wanted->SetWantedLevelNoDrop(param_2);
}

// 0x627620
// The player's breath (m_fBreath): under water (a set, cheat 62 off) it runs down by rate * time step while
// bit 20 of field_470 is set and some is left; otherwise drowning damage (weapon 0x35) of 3 per unit. Out of
// water it refills at twice the rate up to stat modifier 8. Either way flag 0x80 of the player data is cleared.
void CPlayerPed::HandlePlayerBreath(char underWater, float rate) {
    if (underWater && !gCheatActive[62]) {
        float loss = gTimeStep * rate;
        if (m_playerData->m_fBreath > 0.0f && (this->m_nSecondPedFlags & 0x100000)) {
            float breath = m_playerData->m_fBreath - loss;
            m_playerData->m_fBreath = 0.0 > breath ? 0.0f : breath;
        } else {
#ifdef GTA_PORT
            // Port: the drowning damage per frame was truncated to an int, 0 above ~150 fps (docs/fps P1). Above
            // 30 fps the damage of one 30 fps frame is spread over the frames; one player breathes, so one static.
            if (PortK() == 1.0f) {
                GenerateDamageEvent(this, this, 0x35, (int)(loss * 3.0), 3, 0);
            } else {
                static float s_drownAcc;
                s_drownAcc += (float)(int)((50.0f / 30.0f) * rate * 3.0) * PortK();
                int damage = (int)s_drownAcc;
                if (damage > 0) {
                    s_drownAcc -= (float)damage;
                    GenerateDamageEvent(this, this, 0x35, damage, 3, 0);
                }
            }
#else
            GenerateDamageEvent(this, this, 0x35, (int)(loss * 3.0), 3, 0);
#endif
        }
    } else if (m_playerData->m_fBreath < GetStatModifier(8)) {
        m_playerData->m_fBreath = (rate + rate) * gTimeStep + m_playerData->m_fBreath;
    }
    m_playerData->m_nPlayerFlags &= 0xffffff7f;
}

// 0x6268d0
float CPed::GetCrosshairScale() {
    CPed* param_1 = this;
    int iVar1;
    float fVar2;
    unsigned char bVar3;
    CWeaponInfo* piVar4;
    float local_8;

    iVar1 = m_weapons[m_currentWeaponSlot].type;
    bVar3 = param_1->GetCurrentWeaponSkill();
    piVar4 = GetWeaponInfo(iVar1, (char)bVar3);
    local_8 = (float)0.5 / piVar4->m_fAccuracy;
    if (piVar4->fireType != 0) {
        if (((iVar1 == 0x19) || (iVar1 == 0x1a)) || (iVar1 == 0x1b)) {
            local_8 = gCastDraft_945c4c * local_8;
        } else {
            fVar2 = gCastDraft_945c54 / piVar4->range;
            if (1.0 < fVar2) {
                fVar2 = 1.0;
            }
            local_8 = (param_1->m_playerData->m_fAttackButtonCounter * gCastDraft_945c50 + 1.0) *
                      fVar2 * local_8;
            if ((param_1->m_nPedFlags & 0x4000000) != 0) {
                local_8 = (float)0.5 * local_8;
            }
        }
        if (local_8 < (float)0.20000000298023224) {
            local_8 = 0.2f;
        }
        return (long double)local_8;
    }
    return (long double)0;
}
