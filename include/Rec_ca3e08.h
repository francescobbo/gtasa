#pragma once
#include "Vector.h"
class CEntity;
class CPed;
// A record of the table at 0xca3e08 (100 of 0x1c; src/unit_638000.cpp has the same struct for its own uses):
// a type (1: vehicle, 2: object, 3: a model's 2d effect of type 9, see 0x638aa0), two bytes, a position and an
// entity. The ped's +0x788 points at one; 0x638830 clears the record's two references (+0x14, +0x18) that hold the ped.
// Names unknown.
struct CRec_ca3e08 {
    void Func_638830(CPed* ped); // 0x638830
    void Func_6387f0(CPed* ped); // 0x6387f0 (partial: the ped into +0x14 / +0x18, or the unwritten path)
    char used;                   // +0x0 the type, 0 = free
    char field_1;                // +0x1
    unsigned char field_2;       // +0x2 (heading byte for type 3)
    char pad_3;
    CVector pos;     // +0x4
    CEntity* entity; // +0x10 registered reference
    int field_14;    // +0x14
    int field_18;    // +0x18
};
typedef char CRec_ca3e08_size_check[sizeof(CRec_ca3e08) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
