#pragma once
#include "Vector.h"
#include "Matrix.h"
#include "Entity.h"

struct CUnk_6ac610 {
    bool Func_6ac610(void* ped, CVector* pos, float heading);
    char pad_0[0x24];
    CEntity* field_24; // +0x24
};

struct CTaskSimpleJump_6ac {
    bool Func_6a94c0(void* ped); // 0x6a94c0
    void Func_6a92e0(void* ped); // 0x6a92e0
    void Func_6a52c0(void* ped); // 0x6a52c0
    bool Func_6acd70(void* ped); // 0x6acd70 (CTaskSimpleJump::ProcessPed)
    char pad_0[0x8];
    CVector field_8;        // +0x8
    float field_14;         // +0x14
    unsigned char field_18; // +0x18
    char pad_19[0x3];
    void* field_1c;         // +0x1c
    unsigned char field_20; // +0x20
    unsigned char field_21; // +0x21
    unsigned char field_22; // +0x22
    unsigned char field_23; // +0x23
    unsigned char field_24; // +0x24
    char pad_25[0x3];
    int field_28; // +0x28
};

struct CEventSoundQuiet_6ac {
    void Func_5fc2f0(void* ped, float radius, int startTime, CVector* pos); // 0x5fc2f0
    void Func_4b3c80();                                                     // 0x4b3c80
    void Func_5faa00();                                                     // 0x5faa00
    char data[0x2c];
};

struct CPad_6ac {
    bool Func_551180(); // 0x551180
    bool Func_5511a0(); // 0x5511a0
    bool Func_550ae0(); // 0x550ae0
};

struct CPhysical_6ac {
    CVector* Func_553ca0(CVector* out, float x, float y, float z); // 0x553ca0
    void Func_4259e0(CVector* pos);                                // 0x4259e0
    void Func_43bee0(float x, float y, float z);                   // 0x43bee0
    CPad_6ac* Func_6260e0();                                       // 0x6260e0
};

struct CTaskSimpleClimb_6ac {
    void Func_6a99f0(void* ped);                              // 0x6a99f0
    void Func_6a5a30(void* ped);                              // 0x6a5a30
    bool Func_6ac610(void* ped, CVector* pos, float heading); // 0x6ac610
};
