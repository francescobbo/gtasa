#pragma once
#include <stdint.h>
// Name inferred from proximity to the XYOffset destructor (0x6864b0). No caller proves a relationship.
class CSeekPosData {
public:
    void DeadCode_6864c0(int a0, int a1, int a2);
    uintptr_t DeadCode_6864e0(int a0); // the address 8 * a0 + 64 bytes past this (no element type known)
    char pad_0[0x4];
    int field_4; // +0x4
    int field_8; // +0x8
    int field_c; // +0xc
    char pad_10[0x30];
    char field_40[][8]; // +0x40 indexed by 0x6864e0, count unknown
};
