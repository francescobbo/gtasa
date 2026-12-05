#pragma once
// The object data records at 0xc41b18 (0x50 bytes each, index from the model info's +0x10; record 0 is
// the default): mass, turn mass, three more physics floats, then bytes +0x1c (into CObject +0x144) and
// +0x1d (the kind: 6 swinging, 7 swinging with flag 0x4000, 8 flag 0x40, 9 flag 0x80).
struct CObjectInfo {
    float mass;     // +0x0
    float turnMass; // +0x4
    float field_8;  // +0x8 -> CPhysical +0x98
    float field_c;  // +0xc -> +0x9c
    float field_10; // +0x10 -> +0xa0
    char pad_14[0x8];
    unsigned char field_1c; // +0x1c
    unsigned char kind;     // +0x1d
    char pad_1e[0x32];
};
typedef char CObjectInfo_size_check[sizeof(CObjectInfo) == 0x50 || sizeof(void*) != 4 ? 1 : -1];
