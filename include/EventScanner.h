#pragma once
// CEventScanner: the ped intelligence's event scanner, the sub-object at CPedIntelligence +0x18c
// (size 0xd4: the next CPedIntelligence field is at +0x260). Ctor 0x6217d0, called by the intelligence's
// ctor 0x6236b0. Name from gta-reversed (Events/EventScanner.h); the layout is from the asm of
// Construct and Func_6218b0 only. The attractor scanner at +0x1c is CAttractorScanner (0x90, ends at +0xac).
class CPed;
class CEventScanner {
public:
    void Construct();                   // 0x6217d0 sets the next scan time (now + up to 3000 ms) at +0 and zeroes the rest
    void Func_6218b0(CPed* ped, int a); // 0x6218b0 a == 0: the timer at +0x4 restarted, the attractors of the 16 scanned objects looked at
    char pad_0[0x4];
    int field_4;   // +0x4 (CTimer_61fc)
    int field_8;   // +0x8
    short field_c; // +0xc
    char pad_e[0x2];
    int field_10;   // +0x10
    int field_14;   // +0x14
    short field_18; // +0x18
    char pad_1a[0x6];
    int field_20;   // +0x20
    int field_24;   // +0x24
    short field_28; // +0x28
    char pad_2a[0x2];
    int field_2c; // +0x2c
    int field_30; // +0x30
    char pad_34[0x78];
    int field_ac;   // +0xac
    int field_b0;   // +0xb0
    short field_b4; // +0xb4
    char pad_b6[0x2];
    short field_b8; // +0xb8
    char pad_ba[0x2];
    int field_bc;   // +0xbc
    int field_c0;   // +0xc0
    short field_c4; // +0xc4
    char pad_c6[0x2];
    int field_c8;   // +0xc8
    int field_cc;   // +0xcc
    short field_d0; // +0xd0
};
typedef char CEventScanner_size_check[sizeof(CEventScanner) == 0xd4 || sizeof(void*) != 4 ? 1 : -1];
