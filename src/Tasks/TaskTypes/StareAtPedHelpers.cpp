// Boundary: unproven: named by content (stare-at-ped gesture and speech helpers used by CTaskComplexStareAtPed).
// units.txt row 0x686d86-0x6871a0 (class unknown).
#include "Common.h"
#include "Ped.h"
#include "DataGlobals.h"
#include "PlayerInfo.h"
#include "PlayerPed.h"
#include "PedGroup.h"
#include "Vehicle.h"
#include <stdlib.h>
extern unsigned char gPlayerIndex; // 0xc100bc
extern CPlayerInfo gPlayerInfos[2]; // 0xc100d0 player infos (the ped at +0)
int IsVeryBusy();                  // 0x4078a0

int RandomRange(int lo, int hi);       // 0x407320
// Animation IDs 299..302 are DRNKBR_PRTL, SMKCIG_PRTL and their _F variants
// in gta-reversed's AnimationEnums.h. Models 103 and 105 select the latter.
// 0x686d90
int ChooseDrinkGesture(CEntity* entity) {
    switch (entity->m_modelIndex) {
        case 103:
        case 105: return 301;
        default: return 299;
    }
}

// 0x686db0
int ChooseSmokeGesture(CEntity* entity) {
    switch (entity->m_modelIndex) {
        case 103:
        case 105: return 302;
        default: return 300;
    }
}

// a gang chat / idle anim id for the ped holding held (bottle, cigarette, else none)
// 0x686dd0
int ChooseStareGesture(CPed* ped, CEntity* held) {
    if (held) {
        if (held->m_modelIndex == gModelId_93ffb0) {
            if (rand() < 0x3fff) {
                switch (ped->m_modelIndex) {
                    case 0x67:
                    case 0x69:
                        return 0x12d;
                }
                return 0x12b;
            }
            float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
            return 0x117 - (int)(r * -4.0);
        }
        if (held->m_modelIndex == gModelId) {
            if (rand() < 0x3fff) {
                switch (ped->m_modelIndex) {
                    case 0x67:
                    case 0x69:
                        return 0x12e;
                }
                return 0x12c;
            }
            return RandomRange(0, 8) + 279;
        }
    }
    float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
    return 0x117 - (int)(r * -8.0);
}

// false while the player drives faster than the limit, or while 0x4078a0 says so
// 0x686ed0
bool IsGangAnimBlockWanted() {
    CPed* ped = gPlayerInfos[gPlayerIndex].m_ped;
    CVehicle* veh = ped->m_pVehicle;
    if ((ped->m_nPedFlags & 0x100) && veh) {
        float sx = veh->m_vecMoveSpeed.x, sy = veh->m_vecMoveSpeed.y, sz = veh->m_vecMoveSpeed.z;
        float s2 = sy * sy + sx * sx + sz * sz;
        if (s2 > 0.040000003f)
            return false;
    }
    if (IsVeryBusy())
        return false;
    return true;
}

// Chooses the gang-specific speech context while a gang ped stares at another gang ped or the player.
// 0x686f40
void StareAtPedSpeech_688(CPed* ped, CPed* target) {
    if (ped->m_pedType < 7 || ped->m_pedType > 16)
        return;
    if ((target->m_pedType < 7 || target->m_pedType > 16) && !target->IsPlayer())
        return;
    if (target->m_pedType == 7) {
        ped->Say(1, 0, 1.0f, 0, 0, 0);
    } else if (target->m_pedType == 8 || target->IsPlayer()) {
        ped->Say(4, 0, 1.0f, 0, 0, 0);
    } else {
        switch (target->m_pedType) {
            case 10: ped->Say(7, 0, 1.0f, 0, 0, 0); break;
            case 11: ped->Say(8, 0, 1.0f, 0, 0, 0); break;
            case 12: ped->Say(6, 0, 1.0f, 0, 0, 0); break;
            case 13: ped->Say(5, 0, 1.0f, 0, 0, 0); break;
            case 14: ped->Say(3, 0, 1.0f, 0, 0, 0); break;
        }
    }
}

// the nearest member of the group within 4 (0x616970), unless the ped is a player
// 0x687150
CPed* FindGroupChatPartner(CPed* ped, CPedGroup* g) {
    float d;
    CPed* p = g->GetClosestGroupPed(ped, &d);
    if (p && d < 4.0f && !ped->IsPlayer())
        return p;
    return 0;
}

// 0x687090
void Func_687090(CPed* param_1, CPed* param_2) {
    int iVar1;
    CPlayerPed* pvVar2;

    if ((((param_1 != 0) && (param_2 != 0)) && (6 < param_1->m_pedType)) &&
        (param_1->m_pedType < 0x11 &&
          ((6 < param_2->m_pedType && (param_2->m_pedType < 0x11)) ||
            (pvVar2 = FindPlayerPed(0),param_2 == pvVar2)))) {
        iVar1 = param_2->m_pedType;
        if (iVar1 == 7) {
            param_1->Say((short)0x11, 0, (float)1.0, '\0', '\0', '\0');
            return;
        }
        if (iVar1 == 9) {
            param_1->Say((short)0x12, 0, (float)1.0, '\0', '\0', '\0');
            return;
        }
        if (iVar1 == 0xe) {
            param_1->Say((short)0x13, 0, (float)1.0, '\0', '\0', '\0');
        }
    }
    return;
}
