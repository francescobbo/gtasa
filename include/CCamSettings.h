#pragma once
// The 0x9c-byte camera settings record at 0xbfd238 (not part of gCamera). Its defaults are written by
// CCamera::SetDefaultCamSettings (0x51aaf0) and scaled by CCamera::RandomizeCamSettings (0x51a9c0), both called through a
// CCamera pointer to 0xbfd238. Field offsets and types from those two functions' stores; names not proved.
struct CCamSettings {
    CCamSettings();   // 0x524420 (the static initializer's element constructor: the defaults, CCamera::SetDefaultCamSettings through a CCamera pointer)
    ~CCamSettings();  // 0x51a9b0 (empty)
    float field_0;          // +0x0 float by use in 0x527df0 (draft)
    float field_4;          // +0x4 float by use in 0x527df0 (draft)
    float field_8;          // +0x8 float by use in 0x527df0 (draft)
    float field_c;          // +0xc float by use in 0x527df0 (draft)
    float field_10;         // +0x10 float by use in 0x527df0 (draft)
    float field_14;         // +0x14 float by use in 0x527df0 (draft)
    float field_18;         // +0x18
    float field_1c;         // +0x1c
    float field_20;         // +0x20
    float field_24;         // +0x24
    float field_28;         // +0x28
    float field_2c;         // +0x2c
    float field_30;         // +0x30
    float field_34;         // +0x34
    float field_38;         // +0x38
    float field_3c;         // +0x3c
    unsigned char field_40; // +0x40
    char pad_41[3];         // +0x41
    int field_44;           // +0x44
    int field_48;           // +0x48
    float field_4c;         // +0x4c float by use in 0x527df0 (draft)
    float field_50;         // +0x50 float by use in 0x527df0 (draft)
    float field_54;         // +0x54 float by use in 0x527df0 (draft)
    int field_58;           // +0x58
    unsigned char field_5c; // +0x5c
    char pad_5d[3];         // +0x5d
    int field_60;           // +0x60
    int field_64;           // +0x64
    float field_68;         // +0x68
    float field_6c;         // +0x6c
    float field_70;         // +0x70
    float field_74;         // +0x74
    float field_78;         // +0x78
    float field_7c;         // +0x7c
    unsigned char field_80; // +0x80 (0x51aaf0 clears this byte and the next with one word store)
    unsigned char field_81; // +0x81
    char pad_82[2];         // +0x82
    float field_84;         // +0x84 float by use in 0x527df0 (draft)
    unsigned char field_88; // +0x88
    char pad_89[3];         // +0x89
    int field_8c;           // +0x8c an int by 0x527df0's asm (the time stored when field_88 is set, read back with fild)
    int field_90;           // +0x90 int by use in 0x527df0 (draft)
    float field_94;         // +0x94
    int field_98;           // +0x98
};
typedef char CCamSettings_size_check[sizeof(CCamSettings) == 0x9c || sizeof(void*) != 4 ? 1 : -1];
