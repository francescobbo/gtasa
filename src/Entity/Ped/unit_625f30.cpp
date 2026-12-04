// Unit 0x625f30–0x627771: reconstructed game code.
#include <stddef.h> // intptr_t
#include "PlayerPed.h"

extern float gNextDraft_8a2478;                // 0x8a2478
unsigned int* NextBulkCall_4e07c0(void*, int); // 0x4e07c0
void* NextBulkCall_4ddbd0(int, int);           // 0x4ddbd0
void* NextBulkCall_4ddc10(void*, int, int);    // 0x4ddc10

// 0x6261d0
void CPlayerPed::Func_6261d0() {
    int param_1 = (intptr_t)this;
    int iVar1;
    void* pvVar2;
    void* pvVar3;
    int local_1c[6];

    local_1c[0] = 0;
    local_1c[1] = 1;
    local_1c[2] = 2;
    local_1c[3] = 3;
    local_1c[4] = 5;
    local_1c[5] = 0;
    do {
        iVar1 = local_1c[local_1c[5]];
        pvVar2 = NextBulkCall_4e07c0((void*)(this->m_rwObject), (int)(iVar1));
        if (pvVar2 != (void*)0x0) {
            pvVar3 = NextBulkCall_4ddbd0((int)(this->m_animGroup), (int)(iVar1));
            if (**(int**)((intptr_t)pvVar2 + 0x14) != **(int**)((intptr_t)pvVar3 + 0x10)) {
                pvVar3 = NextBulkCall_4ddc10((void*)(this->m_rwObject), (int)(this->m_animGroup), (int)(iVar1));
                *(unsigned int*)((intptr_t)pvVar3 + 0x1c) = *(unsigned int*)((intptr_t)pvVar2 + 0x1c);
                *(unsigned int*)((intptr_t)pvVar3 + 0x18) = *(unsigned int*)((intptr_t)pvVar2 + 0x18);
                *(unsigned short*)((intptr_t)pvVar2 + 0x2e) = *(unsigned short*)((intptr_t)pvVar2 + 0x2e) | 4;
                *(unsigned int*)((intptr_t)pvVar2 + 0x1c) = -1e+03f;
            }
        }
        local_1c[5] = local_1c[5] + 1;
    } while (local_1c[5] < 5);
    return;
}

class CLayoutBulkCall_57b580 {
public:
    void Call(int); // 0x57b580
};
class CLayoutBulkCall_57b690 {
public:
    void Call(int); // 0x57b690
};

// Field offsets follow the original object layout.
class CLayoutBulkView_625f30 {
public:
    void Func_626b60(int param_2);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x480];
    unsigned int* field_480; // +0x480
};

// 0x626b30
void CPed::SetWantedLevel(int param_2) {
    int param_1 = (intptr_t)this;
    if ((*(unsigned int**)&this->m_playerData) != (unsigned int*)0x0) {
        ((CLayoutBulkCall_57b580*)((unsigned int*)*(*(unsigned int**)&this->m_playerData)))->Call((int)(param_2));
        return;
    }
    ((CLayoutBulkCall_57b580*)((unsigned int*)0x0))->Call((int)(param_2));
    return;
}

// 0x626b60
void CLayoutBulkView_625f30::Func_626b60(int param_2) {
    int param_1 = (intptr_t)this;
    if (this->field_480 != (unsigned int*)0x0) {
        ((CLayoutBulkCall_57b690*)((void*)*this->field_480))->Call((int)(param_2));
        return;
    }
    ((CLayoutBulkCall_57b690*)((void*)0x0))->Call((int)(param_2));
    return;
}

extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
extern double gBranchDraft_8a1dd8;                                                   // 0x8a1dd8
extern float gBranchDraft_c0fd50;                                                    // 0xc0fd50
extern unsigned char gBranchDraft_9e0c96;                                            // 0x9e0c96
float BranchBulkCall_570260(int);                                                    // 0x570260
unsigned char BranchBulkCall_76d6f0(int, int, int, int, unsigned int, unsigned int); // 0x76d6f0

// 0x627620
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CPlayerPed::Func_627620(char p_param_2, float param_3) {
    char param_2 = (char)p_param_2;
    int param_1 = (intptr_t)this;
    unsigned int* puVar1;
    float fVar2;
    int iVar3;
    long double fVar4;
    unsigned int uVar5;
    unsigned int uVar6;

    if ((param_2 == '\0') || (gBranchDraft_9e0c96 != '\0')) {
        fVar2 = *(float*)((*(int*)&this->m_playerData) + 0x44);
        fVar4 = (long double)BranchBulkCall_570260((int)(8));
        if ((long double)fVar2 < fVar4) {
            *(float*)((*(int*)&this->m_playerData) + 0x44) =
                (param_3 + param_3) * gBranchDraft_c0fd50 + *(float*)((*(int*)&this->m_playerData) + 0x44);
        }
        puVar1 = (unsigned int*)((*(int*)&this->m_playerData) + 0x34);
        *puVar1 = *puVar1 & 0xffffff7f;
        return;
    }
    iVar3 = (*(int*)&this->m_playerData);
    if ((0.0 < *(float*)(iVar3 + 0x44)) && ((this->field_470 & 0x100000) != 0)) {
        fVar2 = *(float*)(iVar3 + 0x44) - gBranchDraft_c0fd50 * param_3;
        if (fVar2 < (float)gBranchDraft_8a1dd8) {
            *(unsigned int*)(iVar3 + 0x44) = 0;
            puVar1 = (unsigned int*)((*(int*)&this->m_playerData) + 0x34);
            *puVar1 = *puVar1 & 0xffffff7f;
            return;
        }
        *(float*)(iVar3 + 0x44) = fVar2;
        puVar1 = (unsigned int*)((*(int*)&this->m_playerData) + 0x34);
        *puVar1 = *puVar1 & 0xffffff7f;
        return;
    }
    uVar6 = 0;
    uVar5 = 3;
    iVar3 = (gta_missing_at(0x6276d0, "unwritten call in bulk reconstruction"), (int)0);
    BranchBulkCall_76d6f0((int)(param_1), (int)(param_1), (int)(0x35), (int)(iVar3), (unsigned int)(uVar5), (unsigned int)(uVar6));
    puVar1 = (unsigned int*)((*(int*)&this->m_playerData) + 0x34);
    *puVar1 = *puVar1 & 0xffffff7f;
    return;
}

class CCastBulkCall_602970 {
public:
    unsigned char Call(); // 0x602970
};
extern double gCastDraft_8a1dd0;              // 0x8a1dd0
extern double gCastDraft_8a1fc0;              // 0x8a1fc0
extern float gCastDraft_8a23c4;               // 0x8a23c4
extern float gCastDraft_945c4c;               // 0x945c4c
extern float gCastDraft_945c50;               // 0x945c50
extern float gCastDraft_945c54;               // 0x945c54
unsigned int* CastBulkCall_7771e0(int, char); // 0x7771e0

// 0x6268d0
float CPed::GetCrosshairScale() {
    void* param_1 = (void*)this;
    int iVar1;
    float fVar2;
    unsigned char bVar3;
    int* piVar4;
    float local_8;

    iVar1 = *(int*)((intptr_t)param_1 + *(char*)((intptr_t)param_1 + 0x718) * 0x1c + 0x5a0);
    bVar3 = ((CCastBulkCall_602970*)(param_1))->Call();
    piVar4 = reinterpret_cast<int*>(CastBulkCall_7771e0((int)(iVar1), (char)(bVar3)));
    local_8 = (float)gCastDraft_8a1dd0 / (float)piVar4[0xe];
    if (*piVar4 != 0) {
        if (((iVar1 == 0x19) || (iVar1 == 0x1a)) || (iVar1 == 0x1b)) {
            local_8 = gCastDraft_945c4c * local_8;
        } else {
            fVar2 = gCastDraft_945c54 / (float)piVar4[2];
            if (1.0 < fVar2) {
                fVar2 = 1.0;
            }
            local_8 = (*(float*)(*(int*)((intptr_t)param_1 + 0x480) + 0x2c) * gCastDraft_945c50 + 1.0) *
                      fVar2 * local_8;
            if ((*(unsigned int*)((intptr_t)param_1 + 0x46c) & 0x4000000) != 0) {
                local_8 = (float)gCastDraft_8a1dd0 * local_8;
            }
        }
        if (local_8 < (float)gCastDraft_8a1fc0) {
            local_8 = gCastDraft_8a23c4;
        }
        return (long double)local_8;
    }
    return (long double)0;
}
