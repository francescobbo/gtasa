#pragma once
#include "Vector.h"
// The gang war state as saved (0x58 bytes; save block "GANGWARS", 0x5f1250 / 0x5efb30). Name from gta-reversed CGangWarsSaveStructure (same size, same Construct/Extract pair by behaviour).
class CGangWarsSaveStructure {
public:
    void Construct();      // 0x5ee100 from the globals at 0x9e25e4..0x9e265c
    void Extract();        // 0x5ee220 into them
    unsigned char field_0; // +0x0 0x9e2630
    char pad_1[3];
    int State;            // +0x4 0x9e2604 (gta-reversed, by use)
    int field_8;            // +0x8 0x9e2600
    int field_c;            // +0xc zone info index of 0x9e262c, or -1
    int field_10;           // +0x10 navigation zone index of 0x9e2628, or -1
    CVector StartCoors;     // +0x14 0x9e2648, the player's position when the offensive war started (0x448f50; copied as three dwords)
    int field_20[5];        // +0x20 0x9e2624, 0x9e25f0, 0x9e25f8, 0x9e25f4, 0x9e25ec
    float field_34;         // +0x34 0x9e25e8 (FLD/FSTP, not integer conversion)
    CVector PointOfAttack;       // +0x38 the attack position (0x9e2654, 0x9e2658, 0x9e265c: copied as three dwords, 0x5ee1d2..) (gta-reversed, by use)
    int field_44;           // +0x44 0x9e25e4
    int RadarBlip;           // +0x48 0x9e2638 (gta-reversed, by use)
    unsigned char field_4c; // +0x4c 0x9e2632
    char pad_4d[3];
    float field_50; // +0x50 0x9e263c
    float field_54; // +0x54 0x9e2620
};
typedef char CGangWarsSaveStructure_size_check[sizeof(CGangWarsSaveStructure) == 0x58 || sizeof(void*) != 4 ? 1 : -1];
