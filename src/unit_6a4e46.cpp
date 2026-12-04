// units.txt row 0x6a4e46-0x6a51e0: unit not yet named (draft, generated from Ghidra output).
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Ped.h"
#include "DraftArg.h"

extern const double g_8a1df8; // 0x8a1df8
extern const double g_8a2270; // 0x8a2270
extern const float g_948de8;  // 0x948de8
extern const float g_948dec;  // 0x948dec
extern const float g_948df0;  // 0x948df0
extern const float g_948df4;  // 0x948df4

unsigned int Func_853e0c();                                                                   // 0x853e0c
char Func_583820(float* a, float* b, char c, char d, char e, char f, char g, char h, char i); // 0x583820

// 0x6a4e50
unsigned char Func_6a4e50(CPed* ped, int* a, unsigned char* b) {
    CPed* self = ped;
    int perm[4] = {0, 1, 2, 3};
    float* pfVar7;
    float* pfVar6;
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

    if ((ped->field_46c & 0x100) != 0) return 0;
    if ((self->m_physicalFlags & 0x100) != 0) return 0;

    pfVar7 = (*(float**)&ped->m_matrix);

    // shuffle the four indices with pairs of random picks
    iVar8 = 8;
    do {
        unsigned int r0 = Func_853e0c();
        unsigned int r1 = Func_853e0c();
        int t = perm[r0 & 3];
        iVar8 = iVar8 - 1;
        perm[r0 & 3] = perm[r1 & 3];
        perm[r1 & 3] = t;
    } while (iVar8 != 0);

    for (iVar8 = 0; iVar8 < 2; iVar8++) {
        fVar2 = (float)g_8a1df8;
        *a = perm[iVar8];
        switch (perm[iVar8]) {
            case 0:
                local_10 = pfVar7[4];
                local_c = pfVar7[5];
                local_8 = pfVar7[6];
                break;
            case 1:
                local_10 = pfVar7[0] * fVar2;
                local_c = pfVar7[1] * fVar2;
                local_8 = fVar2 * pfVar7[2];
                break;
            case 2:
                local_10 = pfVar7[4] * fVar2;
                local_c = pfVar7[5] * fVar2;
                local_8 = fVar2 * pfVar7[6];
                break;
            case 3:
                local_10 = pfVar7[0];
                local_c = pfVar7[1];
                local_8 = pfVar7[2];
                break;
            default:
                break;
        }
        local_2c = g_948de8 * local_10;
        local_28 = local_c * g_948de8;
        local_24 = g_948de8 * local_8;
        pfVar6 = (float*)ped->GetPosition();
        local_50 = pfVar6[0] + 0.0f;
        local_4c = pfVar6[1] + 0.0f;
        local_48 = pfVar6[2] + g_948df0;
        local_44 = local_50 + local_2c;
        local_40 = local_4c + local_28;
        local_30 = local_48 + local_24;
        local_3c = local_30 - g_948dec;
        local_38 = local_44;
        local_34 = local_40;
        cVar3 = Func_583820(&local_38, &local_44, 1, 1, 0, 1, 0, 0, 0);
        if (cVar3 != 0) {
            local_1c = local_10 * (float)g_8a2270;
            local_18 = local_c * (float)g_8a2270;
            local_14 = (float)g_8a2270 * local_8;
            local_94 = local_1c + local_38;
            local_90 = local_18 + local_34;
            local_8c = local_14 + local_30;
            pfVar6 = (float*)ped->GetPosition();
            local_84 = pfVar6[1] + 0.0f;
            local_80 = pfVar6[2] + g_948df0;
            local_88 = pfVar6[0] + 0.0f;
            local_54 = local_84;
            local_20 = local_80;
            cVar3 = Func_583820(&local_94, &local_88, 1, 1, 0, 1, 0, 0, 0);
            if (cVar3 != 0) {
                int iVar = (*(int*)&ped->m_matrix);
                pfVar7 = (float*)(iVar + 0x30);
                if (iVar == 0) pfVar7 = (float*)((char*)self + 4);
                local_40 = pfVar7[1] - 0.0f;
                local_3c = pfVar7[2] - g_948df4;
                local_44 = pfVar7[0] - 0.0f;
                local_2c = g_948de8 * local_10;
                local_28 = local_c * g_948de8;
                local_24 = local_8 * g_948de8;
                pfVar6 = (float*)(iVar + 0x30);
                if (iVar == 0) pfVar6 = (float*)((char*)self + 4);
                local_1c = local_10 * (float)g_8a2270;
                local_18 = local_c * (float)g_8a2270;
                local_14 = local_8 * (float)g_8a2270;
                local_10 = local_1c + (pfVar6[0] - 0.0f) + local_2c;
                local_c = local_18 + (pfVar6[1] - 0.0f) + local_28;
                local_8 = local_14 + (pfVar6[2] - g_948df4) + local_24;
                local_20 = local_3c;
                cVar3 = Func_583820(&local_44, &local_10, 1, 1, 0, 1, 0, 0, 0);
                *b = (cVar3 == 0);
                return 1;
            }
        }
    }
    return 0;
}
