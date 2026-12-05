#pragma once

// A door at vehicle +0x5b8.
struct CDoor_6cf {
    float Func_6f62d0();           // 0x6f62d0 the open ratio
    bool Func_6f6320();            // 0x6f6320
    bool Func_6f6300();            // 0x6f6300 fully shut
    bool Func_6f6360();            // 0x6f6360
    float Func_6f63a0();           // 0x6f63a0
    float Func_6f63d0();           // 0x6f63d0
    void Func_6f6400(float ratio); // 0x6f6400
    bool Func_6f6a90();            // 0x6f6a90
    bool Func_6f6ae0();            // 0x6f6ae0
    void Func_6f6270(float ratio); // 0x6f6270
    void Func_6f5ab0(void* veh, void* a, void* b, void* pos); // 0x6f5ab0 (the door's motion, thiscall)
    bool Func_6f5ab0(class CAutomobile* automobile, struct CVector* previousMove, struct CVector* previousTurn, struct CVector* position); // 0x6f5ab0 swung shut (the typed form; the void* one above is Boat's call)
    bool Func_6f5ff0(class CAutomobile* automobile, struct CVector* previousMove, struct CVector* previousTurn, struct CVector* position); // 0x6f5ff0 knocked open
    float field_0;                 // +0x0 open angle
    float field_4;                 // +0x4
    unsigned char field_8;         // +0x8 flags
    char pad_9;
    unsigned char field_a; // +0xa the axis of field_c
    char field_b;          // +0xb door motion state
    float field_c;         // +0xc the angle
    float field_10;        // +0x10 previous angle
    float field_14;        // +0x14 angular speed
};
typedef char CDoor_6cf_size_check[sizeof(CDoor_6cf) == 0x18 || sizeof(void*) != 4 ? 1 : -1];
