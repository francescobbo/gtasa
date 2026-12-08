#pragma once
// name inferred: NOT a CBaseModelInfo: +0 is an int (stored, deleted, incremented; a model info has its vtable there),
// +4 a clump; used only by the model-info functions of Models/ModelInfoClasses.cpp
class CModelInfoSlot {
public:
    void Func_4cfe20(int a0);
    void Func_4cfe80(int a0);
    void Func_4cfee0(int a0);
    void Func_4cff40(int a0);
    void Func_4cffa0(int a0);
    void Func_4d0000(int a0);
    void Func_4d0060(int a0);
    void Func_4d00d0(int a0);
    void Func_4d0110(int a0);
    void Func_4d0130(int a0);
    int field_0; // +0x0
    int field_4; // +0x4
};
typedef char CModelInfoSlot_size_check[sizeof(CModelInfoSlot) == 0x8 || sizeof(void*) != 4 ? 1 : -1];

// 0x4d0db0 is a method of another class: +0 is a pointer it deletes (placeholder name, no evidence for the real one)
class CPtrHolder {
public:
    void Func_4d0db0();
    void* field_0; // +0x0
};
