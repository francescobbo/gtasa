// units.txt row 0x6a4e46-0x6a51e0: unit not yet named (draft, generated from Ghidra output).
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Ped.h"
#include "RdataConsts.h"
#include "DraftArg.h"
#include "ControllerCameraDrafts.h"

extern const float g_948de8 = 1.5f; // 0x948de8
extern const float g_948dec = 4.0f; // 0x948dec
extern const float g_948df0 = 0.375f; // 0x948df0
extern const float g_948df4 = 0.5f; // 0x948df4

char IsLineOfSightClear(float* a, float* b, char c, char d, char e, char f, char g, char h, char i); // 0x583820

// 0x6a4e50
unsigned char Func_6a4e50(CPed* ped, int* a, unsigned char* b) {
    CPed* self = ped;
    int perm[4] = {0, 1, 2, 3};
    CMatrixLink* pm;  // the matrix (right/up rows)
    CVector* pv7;     // the position (matrix pos, else the placeable's own)
    CVector* pv6;
    float local_10, local_c, local_8;
    float local_1c, local_18, local_14;
    float local_2c, local_28, local_24;
    float local_44, local_40, local_3c;
    float local_50, local_4c, local_48;
    float local_38, local_34, local_30;
    float local_94, local_90, local_8c;
    float local_84, local_80, local_88;
    float local_54, local_20;
    char cVar3;
    int iVar8;
    float fVar1, fVar2;

    if ((ped->m_nPedFlags & 0x100) != 0) return 0;
    if ((self->m_physicalFlags & 0x100) != 0) return 0;

    pm = ped->m_matrix; // the matrix (right at +0x0, up at +0x10); pv7 takes the position below

    // shuffle the four indices with pairs of random picks
    iVar8 = 8;
    do {
        unsigned int r0 = DraftCall_00853e0c();
        unsigned int r1 = DraftCall_00853e0c();
        int t = perm[r0 & 3];
        iVar8 = iVar8 - 1;
        perm[r0 & 3] = perm[r1 & 3];
        perm[r1 & 3] = t;
    } while (iVar8 != 0);

    for (iVar8 = 0; iVar8 < 2; iVar8++) {
        fVar2 = (float)-1.0;
        *a = perm[iVar8];
        switch (perm[iVar8]) {
            case 0:
                local_10 = pm->up.x;
                local_c = pm->up.y;
                local_8 = pm->up.z;
                break;
            case 1:
                local_10 = pm->right.x * fVar2;
                local_c = pm->right.y * fVar2;
                local_8 = fVar2 * pm->right.z;
                break;
            case 2:
                local_10 = pm->up.x * fVar2;
                local_c = pm->up.y * fVar2;
                local_8 = fVar2 * pm->up.z;
                break;
            case 3:
                local_10 = pm->right.x;
                local_c = pm->right.y;
                local_8 = pm->right.z;
                break;
            default:
                break;
        }
        local_2c = g_948de8 * local_10;
        local_28 = local_c * g_948de8;
        local_24 = g_948de8 * local_8;
        pv6 = ped->GetPosition();
        local_50 = pv6->x + 0.0f;
        local_4c = pv6->y + 0.0f;
        local_48 = pv6->z + g_948df0;
        local_44 = local_50 + local_2c;
        local_40 = local_4c + local_28;
        local_30 = local_48 + local_24;
        local_3c = local_30 - g_948dec;
        local_38 = local_44;
        local_34 = local_40;
        cVar3 = IsLineOfSightClear(&local_38, &local_44, 1, 1, 0, 1, 0, 0, 0);
        if (cVar3 != 0) {
            local_1c = local_10 * (float)0.699999988079071;
            local_18 = local_c * (float)0.699999988079071;
            local_14 = (float)0.699999988079071 * local_8;
            local_94 = local_1c + local_38;
            local_90 = local_18 + local_34;
            local_8c = local_14 + local_30;
            pv6 = ped->GetPosition();
            local_84 = pv6->y + 0.0f;
            local_80 = pv6->z + g_948df0;
            local_88 = pv6->x + 0.0f;
            local_54 = local_84;
            local_20 = local_80;
            cVar3 = IsLineOfSightClear(&local_94, &local_88, 1, 1, 0, 1, 0, 0, 0);
            if (cVar3 != 0) {
                pv7 = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&self->m_placement;
                local_40 = pv7->y - 0.0f;
                local_3c = pv7->z - g_948df4;
                local_44 = pv7->x - 0.0f;
                local_2c = g_948de8 * local_10;
                local_28 = local_c * g_948de8;
                local_24 = local_8 * g_948de8;
                pv6 = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&self->m_placement;
                local_1c = local_10 * (float)0.699999988079071;
                local_18 = local_c * (float)0.699999988079071;
                local_14 = local_8 * (float)0.699999988079071;
                local_10 = local_1c + (pv6->x - 0.0f) + local_2c;
                local_c = local_18 + (pv6->y - 0.0f) + local_28;
                local_8 = local_14 + (pv6->z - g_948df4) + local_24;
                local_20 = local_3c;
                cVar3 = IsLineOfSightClear(&local_44, &local_10, 1, 1, 0, 1, 0, 0, 0);
                *b = (cVar3 == 0);
                return 1;
            }
        }
    }
    return 0;
}
