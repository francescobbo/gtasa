#pragma once
// CUpgradeLinks: the vehicle linked-upgrade list (global 0xbc5e00). Its layout matches the copies
// CUpgradeLinks_5d0 (FileLoader.cpp), CUpgradeLinks_lb7 (src/unit_49ccaf.cpp) and
// CVehicleLinkedUpgrades_71d (src/Entity/Vehicle/Vehicle.cpp); the field layout is from the
// asm of 0x4d16d0 and 0x4d1700 (Models/VehicleTextures.cpp). Names: Add is the name of the copy
// in FileLoader.cpp; FindOtherUpgrade is the name gta-reversed gives the same routine (by behaviour;
// the addresses there are of another version and are not used).
class CUpgradeLinks {
public:
    void Add(short a0, short a1);   // 0x4d16d0 appends a pair
    short FindOtherUpgrade(short id); // 0x4d1700 reads a word argument; partner in any pair, -1 none
    short field_0[30];              // +0x0
    short field_3c[30];             // +0x3c
    int field_78;                   // +0x78 number of pairs
};
typedef char CUpgradeLinks_size_check[sizeof(CUpgradeLinks) == 0x7c || sizeof(void*) != 4 ? 1 : -1];
extern CUpgradeLinks gUpgradeLinks; // 0xbc5e00 (defined in Vehicle.cpp)
