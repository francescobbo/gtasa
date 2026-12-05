#pragma once
// An IPL definition (0x34-byte slots of the pool at 0x95bbbc). Layout from CIplDef_405 (IplStore.cpp).
class CIplDef {
public:
    float left, bottom, right, top; // +0x0
    char name[0x12];                // +0x10
    short minBuilding, maxBuilding; // +0x22
    short minDummy, maxDummy;       // +0x26
    short field_2a;                 // +0x2a: -1
    char isInterior;                  // +0x2c (gta-reversed, by use)
    char loaded;                  // +0x2d (loaded, 0x5f1150) (gta-reversed, by use)
    char field_2e;                  // +0x2e
    char disableDynamicStreaming;                  // +0x2f: 1 (gta-reversed, by use)
    char ignoreWhenDeleted;                  // +0x30 (gta-reversed, by use)
    char isLarge;                  // +0x31 (gta-reversed, by use)
    short pad_32;
};
typedef char CIplDef_size_check[sizeof(CIplDef) == 0x34 || sizeof(void*) != 4 ? 1 : -1];
