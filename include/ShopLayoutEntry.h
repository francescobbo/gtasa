#pragma once
// One 0x18-byte entry of the shop layout table at 0xb0ff38 (six ints in the original's loop stride; name from the
// use of 0x4a0d20, which returns the 8 characters at +0x10 as the entry's name). Field meanings are not proven:
// +0 is the key every lookup compares; +4, +8 and +0xc are values read by the shop code (Fx/CFx.cpp).
struct ShopLayoutEntry {
    int id;                 // +0x0 the key
    int field_4;            // +0x4
    int field_8;            // +0x8
    int field_c;            // +0xc
    unsigned char name[8];  // +0x10 the entry's name
};
typedef char ShopLayoutEntry_size_check[sizeof(ShopLayoutEntry) == 0x18 || sizeof(void*) != 4 ? 1 : -1];
int ResolveNameToKey(const char* name, int section); // 0x4a09d0 an item name of the price section (hash, weapon type, model id) to its key (Fx/NameToKey.cpp)
