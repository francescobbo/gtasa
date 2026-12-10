#pragma once
// name inferred: NOT a CBaseModelInfo: +0 is an int (stored, deleted, incremented; a model info has its vtable there),
// +4 a clump; used only by the model-info functions of Models/ModelInfoClasses.cpp
class CModelInfoSlot {
public:
    void Func_4cfe00();
    void* Func_4cfe10();
    void Func_4cfe20(int a0);
    void Func_4cfe60();
    void* Func_4cfe70();
    void Func_4cfe80(int a0);
    void Func_4cfec0();
    void* Func_4cfed0();
    void Func_4cfee0(int a0);
    void Func_4cff20();
    void* Func_4cff30();
    void Func_4cff40(int a0);
    void Func_4cff80();
    void* Func_4cff90();
    void Func_4cffa0(int a0);
    void Func_4cffe0();
    void* Func_4cfff0();
    void Func_4d0000(int a0);
    void Func_4d0040();
    void* Func_4d0050();
    void Func_4d0060(int a0);
    void Func_4d00a0();
    void* Func_4d00b0();
    void Func_4d00d0(int a0);
    void Func_4d00e0();
    void* Func_4d00f0();
    void Func_4d0110(int a0);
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
