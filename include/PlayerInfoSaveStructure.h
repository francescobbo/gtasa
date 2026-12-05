#pragma once
class CPlayerInfo;
// A player's saved state (0x28 bytes; CPlayerInfo save / load 0x5ef730 / 0x5ef770). Name from gta-reversed CPlayerInfoSaveStructure (same size, same Construct/Extract pair by behaviour).
class CPlayerInfoSaveStructure {
public:
    void Construct(CPlayerInfo* info); // 0x5edf70 from the player info
    void Extract(CPlayerInfo* info);   // 0x5ee030 into the player info
    int field_0;                       // +0x0 CPlayerInfo +0xb8
    unsigned short field_4;            // +0x4 CPlayerInfo +0x130
    unsigned char field_6;             // +0x6 CPlayerInfo +0xdc (player state)
    char pad_7;
    float field_8;          // +0x8 CPlayerInfo +0x134
    int field_c;            // +0xc CPlayerInfo +0xbc
    unsigned char field_10; // +0x10 CPlayerInfo +0x144
    char pad_11[3];
    int field_14;           // +0x14 CPlayerInfo +0xc0
    int field_18;           // +0x18 CPlayerInfo +0xc4
    bool field_1c;          // +0x1c CPlayerInfo +0x14c
    bool field_1d;          // +0x1d CPlayerInfo +0x14d
    unsigned char field_1e; // +0x1e CPlayerInfo +0x14e
    unsigned char field_1f; // +0x1f CPlayerInfo +0x14f
    unsigned char field_20; // +0x20 CPlayerInfo +0x150
    bool field_21;          // +0x21 CPlayerInfo +0x151
    bool field_22;          // +0x22 CPlayerInfo +0x152
    bool field_23;          // +0x23 CPlayerInfo +0x153
    unsigned char field_24; // +0x24 CPlayerInfo +0x154
    char pad_25;
    short field_26; // +0x26 CPlayerInfo +0x156
};
typedef char CPlayerInfoSaveStructure_size_check[sizeof(CPlayerInfoSaveStructure) == 0x28 || sizeof(void*) != 4 ? 1 : -1];
