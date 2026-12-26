// Boundary: unproven: pursuit-cop picker (first dead cop, else the cop farthest from the player). The original calls 0x57bce0 from 0x57be60; it is a separate object from Wanted.cpp (found by inlining trial).
#include "Common.h"
#include "Ped.h"
#include "PlayerPed.h"
#include "Placeable.h"
#include "PursuitCopSelect.h"

// 0x57bce0
CPed* Func_57bce0(CPlaceable* param_1, CPed** param_2) {
    CPed* iVar1;
    float fVar2;
    CPlaceable* uVar3;
    float* pfVar4;
    float* pfVar5;
    int iVar6;
    CPed* local_c;
    float local_8;

    local_8 = 1.0;
    local_c = 0;
    if (param_1 != 0) {
        pfVar5 = &param_1->m_matrix->pos.x;
        if (param_1->m_matrix == 0) {
            pfVar5 = &param_1->m_placement.x;
        }
        uVar3 = (CPlaceable*)FindPlayerPed(-1);
        if (uVar3->m_matrix == 0) {
            pfVar4 = &uVar3->m_placement.x;
        } else {
            pfVar4 = &uVar3->m_matrix->pos.x;
        }
        local_8 = (pfVar4[2] - pfVar5[2]) * (pfVar4[2] - pfVar5[2]) +
                  (*pfVar4 - *pfVar5) * (*pfVar4 - *pfVar5) +
                  (pfVar4[1] - pfVar5[1]) * (pfVar4[1] - pfVar5[1]);
        if (local_8 < 1.0) {
            local_8 = 1.0;
        }
    }
    iVar6 = 0;
    do {
        iVar1 = param_2[iVar6];
        if (iVar1 != 0) {
            bool alive = iVar1->IsAlive();
            iVar1 = param_2[iVar6];
            if (!alive) {
                return iVar1;
            }
            pfVar5 = &iVar1->m_matrix->pos.x;
            if (iVar1->m_matrix == 0) {
                pfVar5 = &iVar1->m_placement.x;
            }
            uVar3 = (CPlaceable*)FindPlayerPed(-1);
            if (uVar3->m_matrix == 0) {
                pfVar4 = &uVar3->m_placement.x;
            } else {
                pfVar4 = &uVar3->m_matrix->pos.x;
            }
            fVar2 = (pfVar4[2] - pfVar5[2]) * (pfVar4[2] - pfVar5[2]) +
                    (pfVar4[1] - pfVar5[1]) * (pfVar4[1] - pfVar5[1]) +
                    (*pfVar4 - *pfVar5) * (*pfVar4 - *pfVar5);
            if (local_8 < fVar2) {
                local_c = param_2[iVar6];
                local_8 = fVar2;
            }
        }
        iVar6 = iVar6 + 1;
    } while (iVar6 < 10);
    return local_c;
}
