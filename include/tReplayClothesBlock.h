#pragma once
// a replay record of type 0x13 (0x78 bytes): the ped's CClothes (0x70 bytes at +4, then two floats as shorts at +0x74/+0x76)
struct tReplayClothesBlock {
    char type;      // +0x0 = 0x13
    char pad_1[3];
    int clothes[28]; // +0x4 CClothes::field_0
    short field_74; // +0x74 (short of CClothes::field_70)
    short field_76; // +0x76 (short of CClothes::field_74)
};
typedef char tReplayClothesBlock_size_check[sizeof(tReplayClothesBlock) == 0x78 || sizeof(void*) != 4 ? 1 : -1];
