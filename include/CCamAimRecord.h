#pragma once
// Four 0x1c-byte records at 0x93eb48 (the table ends at 0x93ebb8, where the next declared global starts).
// CCam::Process_AimWeapon (0x52ed00) reads record i (aim state 0..3, the int it keeps in iVar10) at
// 0x93eb48 + i * 0x1c; the offsets below are the ones its code reads (base + 0x0 .. + 0x18). Names from Android AIMWEAPON_SETTING_* in Core/Camera.cpp.
struct CCamAimRecord {
    float dist;  // +0x0 (0x93eb48 + i * 0x1c)
    float distAlpha;  // +0x4
    float alphaDistMult;  // +0x8
    float alphaDefault;  // +0xc
    float height; // +0x10
    float alphaMax; // +0x14
    float alphaMin; // +0x18
};
typedef char CCamAimRecord_size_check[sizeof(CCamAimRecord) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
extern CCamAimRecord gCamAimRecords[4]; // 0x93eb48
