// Unit 0x5fe210–0x605a20: reconstructed game code.
#include <stddef.h> // intptr_t
#include "Ped.h"
#include "Referenced.h"

unsigned int* NextBulkCall_7771e0(int, char); // 0x7771e0

// 0x604ce0
void CPed::Func_604ce0(float param_2) {
    int param_1 = (intptr_t)this;
    unsigned char bVar1;
    unsigned int* pvVar2;

    this->field_73c = param_2;
    this->field_46c = this->field_46c & 0xffffffdf | 0x10;
    (*(unsigned int*)&this->field_748) = 0;
    if ((*(void**)&this->field_738) != (void*)0x0) {
        this->field_738->RemoveReference(&this->field_738);
    }
    (*(unsigned int*)&this->field_738) = 0;
    if ((this->field_46c & 0x4000000) != 0) {
        this->m_member50c.m_flags = this->m_member50c.m_flags & 0xfffffffb;
    }
    bVar1 = this->GetWeaponSkill((int)(*(int*)(param_1 + 0x5a0 + this->m_currentWeaponSlot * 0x1c)));
    pvVar2 = NextBulkCall_7771e0((int)(*(int*)(param_1 + 0x5a0 + this->m_currentWeaponSlot * 0x1c)), (char)(bVar1));
    bool bFlag = (bool)((pvVar2[6] >> 1) & 1);
    if (bFlag) {
        this->m_member50c.m_flags = this->m_member50c.m_flags | 4;
        return;
    }
    this->m_member50c.m_flags = this->m_member50c.m_flags & 0xfffffffb;
    return;
}

// 0x604fc0
void CPed::Func_604fc0() {
    int param_1 = (intptr_t)this;
    void* pvVar1;

    if ((this->m_createdBy != '\x02') &&
        (*(int*)(param_1 + 0x5a0 + this->m_currentWeaponSlot * 0x1c) == 0)) {
        switch ((*(unsigned int*)&this->m_pedType)) {
            case 0x11:
            case 0x14:
            case 0x16:
                if ((((*(unsigned short*)&this->m_randomSeed) & 0x3ff) < 200) && (this->field_710 == 0x37)) {
                    this->SetPendingWeapon(4, 0x32);
                    pvVar1 = NextBulkCall_7771e0((int)(4), (char)('\x01'));
                    this->SetCurrentWeaponSlot(*(int*)((intptr_t)pvVar1 + 0x14));
                }
                if ((((*(unsigned short*)&this->m_randomSeed) & 0x3ff) < 400) && (this->field_710 == 0x37)) {
                    this->SetPendingWeapon(0x16, 0x32);
                    pvVar1 = NextBulkCall_7771e0((int)(0x16), (char)('\x01'));
                    this->SetCurrentWeaponSlot(*(int*)((intptr_t)pvVar1 + 0x14));
                    return;
                }
                break;
            case 7:
            case 8:
            case 9:
            case 10:
            case 0xb:
            case 0xc:
            case 0xd:
            case 0xe:
            case 0xf:
            case 0x10:
                if ((((*(unsigned short*)&this->m_randomSeed) & 0x3ff) < 400) && (this->field_710 == 0x37)) {
                    this->SetPendingWeapon(0x16, 0x32);
                    pvVar1 = NextBulkCall_7771e0((int)(0x16), (char)('\x01'));
                    this->SetCurrentWeaponSlot(*(int*)((intptr_t)pvVar1 + 0x14));
                }
                break;
        }
    }
    return;
}

extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
extern double gBranchDraft_8a1de8;                  // 0x8a1de8
extern double gBranchDraft_8a3520;                  // 0x8a3520
extern float gBranchDraft_8a4448;                   // 0x8a4448
extern float gBranchDraft_8b6e88;                   // 0x8b6e88
extern unsigned int gBranchDraft_c0fd74;            // 0xc0fd74
int* BranchBulkCall_4de870(void*, int, int, float); // 0x4de870
unsigned int* BranchBulkCall_7771e0(int, char);     // 0x7771e0

// Field offsets follow the original object layout.

// 0x603eb0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CPed::Func_603eb0(unsigned int param_2) {
    int param_1 = (intptr_t)this;
    unsigned int* puVar1;
    int iVar2;

    if (((((this->field_46c & 0x600) == 0) &&
          (iVar2 = this->m_pedState, iVar2 != 0x36)) &&
         (iVar2 != 0x37)) &&
        ((iVar2 != 0x3f &&
          ((*(unsigned int*)&this->m_pedState) = 2, (*(unsigned int*)&this->field_748) < gBranchDraft_c0fd74)))) {
        this->field_46c = this->field_46c & 0xfffffff7 | 4;
        puVar1 = (unsigned int*)(param_1 + 0x738);
        if ((*(void**)&this->field_738) != (void*)0x0) {
            this->field_738->RemoveReference(&this->field_738);
        }
        *puVar1 = param_2;
        ((CEntity*)(uintptr_t)param_2)->RegisterReference((void**)puVar1);
        this->field_73c = gBranchDraft_8a4448;
        (*(unsigned int*)&this->field_748) = 0;
        if (((this->m_pedState != 0x32) && (this->m_pedState != 0x3a)) &&
            ((this->field_46c & 0x4000000) == 0)) {
            this->m_member50c.m_flags = this->m_member50c.m_flags & 0xfffffffd;
        }
    }
    return;
}

// 0x604310
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CPed::DetachFromEntity() {
    CPed* param_1 = (CPed*)(intptr_t)((intptr_t)this);
    int iVar1;
    float fVar2;
    float fVar3;
    void* pvVar4;

    pvVar4 = (((void*)this->m_attachedTo));
    this->m_attachedTo = 0;
    if (this->m_pedState == 0x36) {
        this->m_ignoredCollisionEntity = (CEntity*)pvVar4;
        fVar2 = (float)gBranchDraft_8a1de8;
        if (*(int*)((intptr_t)pvVar4 + 0x14) == 0) {
            ((CEntity*)pvVar4)->AllocateMatrix();
            ((CEntity*)pvVar4)->m_placement.UpdateMatrix((CMatrix*)(*(void**)((intptr_t)pvVar4 + 0x14)));
        }
        iVar1 = *(int*)((intptr_t)pvVar4 + 0x14);
        fVar3 = (float)gBranchDraft_8a3520;
        (gta_missing_at(0x6043c3, "unwritten call in bulk reconstruction"));
        this->field_46c = this->field_46c & 0xfffffffe;
        return;
    }
    if (this->m_pedState != 0x37) {
        BranchBulkCall_4de870((void*)(this->m_rwObject), (int)(this->m_animGroup), (int)(3), (float)(gBranchDraft_8b6e88));
        *(unsigned int*)(((int)(intptr_t)param_1) + 0x1c) = *(unsigned int*)(((int)(intptr_t)param_1) + 0x1c) | 1;
        if (this->field_70c != 0x37) {
            *(unsigned int*)(((int)(intptr_t)param_1) + 0x5a8 + this->m_currentWeaponSlot * 0x1c) = 0;
            *(unsigned int*)(((int)(intptr_t)param_1) + 0x5ac + this->m_currentWeaponSlot * 0x1c) = 0;
            pvVar4 = BranchBulkCall_7771e0((int)(this->field_70c), (char)('\x01'));
            this->SetCurrentWeaponSlot(*(int*)((intptr_t)pvVar4 + 0x14));
            *(unsigned int*)(((int)(intptr_t)param_1) + 0x5ac + this->m_currentWeaponSlot * 0x1c) =
                (*(unsigned int*)&this->field_784);
            (*(unsigned int*)&this->field_70c) = 0x37;
        }
        if ((this->m_pedType == 0) || (this->m_pedType == 1)) {
            this->ClearWeaponTarget();
        }
    }
    return;
}
