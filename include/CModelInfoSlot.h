#pragma once
// name inferred: NOT a CBaseModelInfo: +0 is an int (stored, deleted, incremented; a model info has its vtable there),
// +4 a clump; used only by the model-info functions of Models/ModelInfoClasses.cpp
class CModelInfoSlot {
public:
    void Func_4d0120();
    void Func_4d0130(int a0);
    CModelInfoSlot* Func_4d0140();
    int field_0; // +0x0
    int field_4; // +0x4
};
typedef char CModelInfoSlot_size_check[sizeof(CModelInfoSlot) == 0x8 || sizeof(void*) != 4 ? 1 : -1];

// 0x4d0db0 is a method of another class: +0 is a pointer it deletes (placeholder name, no evidence for the real one)
class CPtrHolder {
public:
    CPtrHolder* Func_4d0a80();
    void Func_4d0db0();
    void* field_0; // +0x0
};
