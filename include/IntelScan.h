#pragma once
class CPed;
// CIntelScan: shared class of the units' copies CIntelScan_622, CIntelScan_623 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CIntelScan {
public:
    // a 0x10-byte scanner state built on the stack by 0x6421a0
    void Func_6240a0(CPed* ped, int type, void* list, int n, int* found, int* idx); // 0x6240a0
    int Func_623b80(CPed* ped, int type, int prev, CPed* other, int* found, int* idx); // 0x623b80
    bool Func_623150(CPed* ped, int type, CPed* other);                                // 0x623150
    int field_0;                                                                    // +0x0
    int field_4;                                                                    // +0x4
    short field_8;                                                                  // +0x8
    char pad_a[0x2];
    short field_c; // +0xc
    char field_e;  // +0xe
    char pad_f;
};
