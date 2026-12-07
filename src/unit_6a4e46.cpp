// units.txt row 0x6a4e46-0x6a51e0: unit not yet named (draft, generated from Ghidra output).
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Ped.h"
#include "RdataConsts.h"
#include "DraftArg.h"
#include "ControllerCameraDrafts.h"
#include "World.h"

const float g_948de8 = 1.5f; // 0x948de8
const float g_948dec = 4.0f; // 0x948dec
const float g_948df0 = 0.375f; // 0x948df0
const float g_948df4 = 0.5f; // 0x948df4


// 0x6a4e50
unsigned char Func_6a4e50(CPed* ped, int* a, unsigned char* b) {
    CPed* self = ped;
    int perm[4] = {0, 1, 2, 3};
    CMatrixLink* pm;  // the matrix (right/up rows)
    CVector* pv7;     // the position (matrix pos, else the placeable's own)
    CVector* pv6;
    CVector dir;      // the side picked: up, -right, -up or right
    CVector seven;    // dir * 0.7
    CVector off;      // dir * 1.5
    CVector low;      // the probe's end 4 below its start; later the position 0.5 down
    CVector base;     // the position 0.375 up
    CVector start;    // base + off
    CVector ahead;    // start + dir * 0.7
    CVector chest;    // the position 0.375 up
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
                dir.x = pm->up.x;
                dir.y = pm->up.y;
                dir.z = pm->up.z;
                break;
            case 1:
                dir.x = pm->right.x * fVar2;
                dir.y = pm->right.y * fVar2;
                dir.z = fVar2 * pm->right.z;
                break;
            case 2:
                dir.x = pm->up.x * fVar2;
                dir.y = pm->up.y * fVar2;
                dir.z = fVar2 * pm->up.z;
                break;
            case 3:
                dir.x = pm->right.x;
                dir.y = pm->right.y;
                dir.z = pm->right.z;
                break;
            default:
                break;
        }
        off.x = g_948de8 * dir.x;
        off.y = dir.y * g_948de8;
        off.z = g_948de8 * dir.z;
        pv6 = ped->GetPosition();
        base.x = pv6->x + 0.0f;
        base.y = pv6->y + 0.0f;
        base.z = pv6->z + g_948df0;
        low.x = base.x + off.x;
        low.y = base.y + off.y;
        start.z = base.z + off.z;
        low.z = start.z - g_948dec;
        start.x = low.x;
        start.y = low.y;
        cVar3 = IsLineOfSightClear(&start, &low, 1, 1, 0, 1, 0, 0, 0);
        if (cVar3 != 0) {
            seven.x = dir.x * (float)0.699999988079071;
            seven.y = dir.y * (float)0.699999988079071;
            seven.z = (float)0.699999988079071 * dir.z;
            ahead.x = seven.x + start.x;
            ahead.y = seven.y + start.y;
            ahead.z = seven.z + start.z;
            pv6 = ped->GetPosition();
            chest.y = pv6->y + 0.0f;
            chest.z = pv6->z + g_948df0;
            chest.x = pv6->x + 0.0f;
            cVar3 = IsLineOfSightClear(&ahead, &chest, 1, 1, 0, 1, 0, 0, 0);
            if (cVar3 != 0) {
                pv7 = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&self->m_placement;
                low.y = pv7->y - 0.0f;
                low.z = pv7->z - g_948df4;
                low.x = pv7->x - 0.0f;
                off.x = g_948de8 * dir.x;
                off.y = dir.y * g_948de8;
                off.z = dir.z * g_948de8;
                pv6 = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&self->m_placement;
                seven.x = dir.x * (float)0.699999988079071;
                seven.y = dir.y * (float)0.699999988079071;
                seven.z = dir.z * (float)0.699999988079071;
                dir.x = seven.x + (pv6->x - 0.0f) + off.x;
                dir.y = seven.y + (pv6->y - 0.0f) + off.y;
                dir.z = seven.z + (pv6->z - g_948df4) + off.z;
                cVar3 = IsLineOfSightClear(&low, &dir, 1, 1, 0, 1, 0, 0, 0);
                *b = (cVar3 == 0);
                return 1;
            }
        }
    }
    return 0;
}
