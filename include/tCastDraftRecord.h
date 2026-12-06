#pragma once
// One 0x7c-byte entry of the table at 0xb0c704 (gCastDraft_b0c704), walked by 0x499910 (eight entries).
// Role not known yet: the fields are what that draft reads (offsets from its dword pointer arithmetic).
#include "Vector.h"

class CPlaceable;

struct tCastDraftRecord {
    unsigned char field_0; // +0x00 active flag: 0x499910 skips the entry when 0
    unsigned char field_1; // +0x01 byte argument of Func_6fa220
    unsigned char field_2; // +0x02 byte argument of Func_6fa220
    char pad_3[5];         // +0x03
    CVector field_8;       // +0x08 vector argument of Func_6fa220 (by value)
    CVector field_14;      // +0x14 vector argument of Func_6fa220 (by value)
    char pad_20[0xc];      // +0x20
    float field_2c;        // +0x2c float argument of Func_6fa220
    float field_30;        // +0x30 float argument of Func_6fa220
    char pad_34[0x10];     // +0x34
    CPlaceable* field_44;  // +0x44 entity (its m_matrix at +0x14 is allocated on first use)
    char pad_48[0xc];      // +0x48
    CPlaceable* field_54;  // +0x54 second entity, used when field_44 is null
    CVector field_58;      // +0x58 vector argument of Func_6fa220
    CVector field_64;      // +0x64 vector argument of Func_6fa220
    CVector field_70;      // +0x70 vector argument of Func_6fa220
};
typedef char tCastDraftRecord_size_check[sizeof(tCastDraftRecord) == 0x7c || sizeof(void*) != 4 ? 1 : -1];
