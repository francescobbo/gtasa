#pragma once
// Shared by the units split from platform/unit_70a21d.cpp.

class CPool_763530 {
public:
    CPool_763530();                                    // 0x762fc0 clears the start (three of these at 0xd189a8, 0xd189f0, 0xd18a38)
    void* Func_763530(unsigned size);                 // 0x763530
    void Func_763960(void* mem, unsigned size, int a); // 0x763960
    void* Func_763700(void* p, unsigned size);         // 0x763700 (the same heap object as CHeap_7637e0 in app_light.cpp)
    char* field_0;                                     // +0x0 start of the heap's range
    char* field_4;                                     // +0x4 end of the heap's range
};
