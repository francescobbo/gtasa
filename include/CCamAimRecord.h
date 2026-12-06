#pragma once
// Four 0x1c-byte records at 0x93eb48 (the table ends at 0x93ebb8, where the next declared global starts).
// CCam::Process_AimWeapon (0x52ed00) reads record i (aim state 0..3, the int it keeps in iVar10) at
// 0x93eb48 + i * 0x1c; the offsets below are the ones its code reads (base + 0x0 .. + 0x18). Names not proved.
struct CCamAimRecord {
    float field_0;  // +0x0 (0x93eb48 + i * 0x1c)
    float field_4;  // +0x4
    float field_8;  // +0x8
    float field_c;  // +0xc
    float field_10; // +0x10
    float field_14; // +0x14
    float field_18; // +0x18
};
typedef char CCamAimRecord_size_check[sizeof(CCamAimRecord) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
extern CCamAimRecord gCamAimRecords[4]; // 0x93eb48
