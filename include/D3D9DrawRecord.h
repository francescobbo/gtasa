#pragma once
// A view of the D3D9 instanced resource entry (p0) and mesh (p1) the draw helpers 0x5f6200 / 0x5f6260 take
// (header: indexed flag +0x8, primitive type +0xc; mesh: draw arguments +0x10..+0x20). Name inferred.
class CD3D9DrawRecord {
public:
    char pad_0[0x8];
    int field_8;  // +0x8
    int field_c;  // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
    int field_18; // +0x18
    int field_1c; // +0x1c
    int field_20; // +0x20
};
