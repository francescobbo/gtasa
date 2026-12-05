#pragma once
// MIXED placeholder, reduced: the membership bodies (0x6120b0 / 0x6120c0 / 0x6120d0) are CPedGroupMembership
// methods and 0x612d90 is CPedGroupIntelligence::Func_612d90 (PedGroup.h). What is left: 0x611aa0 / 0x611bf0
// (unreferenced setters of field_0, owner not identified).
// name inferred: two setters of the int at +0, placed beside the CPedGroupDefaultTaskAllocator subclasses (0x611aa0 / 0x611bf0); no caller
class CTaskAllocatorIntSlot {
public:
    void Func_611aa0(int a0);
    void Func_611bf0(int a0);
    int field_0; // +0x0
};
typedef char CTaskAllocatorIntSlot_size_check[sizeof(CTaskAllocatorIntSlot) == 4 || sizeof(void*) != 4 ? 1 : -1];
