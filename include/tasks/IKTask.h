#pragma once
// The secondary IK task (class name from src/Ragdoll/unit_6355d0.cpp). Its +0x8 holds four element
// pointers (the IK chain tasks). Layout proved by the methods in src/unit_655d1f.cpp only.
// The 0x1c-byte allocation in 0x636750 is larger than the named fields; the trailing 4 bytes are unnamed.
struct CIKTask_636 {
    void Func_655da0(int i);            // 0x655da0 delete element i and clear its slot
    int Func_655d70(void* elem, int i); // 0x655d70 store elem at slot i (i < 0: first free slot); returns the slot
    char Func_655dd0(int i);            // 0x655dd0 slot i is empty
    void* Func_655df0(int i);           // 0x655df0 element i
    char pad_0[0x8];
    void* field_8[4]; // +0x8: four element pointers
};
