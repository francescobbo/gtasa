#pragma once
// The current text settings of the font code (src/unit_734240.cpp): colour, scale, alignment, wrap, style, ...
// One object: the original's code stores neighbouring bytes with one word store (0x736d30, 0x736ef0) and still
// loads them one by one (0x737050, 0x7380b0), which separate globals or a small array do not give. Name from
// behaviour; fields by offset.
struct CFontDetails {
    unsigned char color[4];     // +0x0
    float scaleX;               // +0x4
    float scaleY;               // +0x8
    float field_c;              // +0xc slant
    float field_10;             // +0x10
    float field_14;             // +0x14
    unsigned char field_18;     // +0x18
    unsigned char centre;       // +0x19
    unsigned char right;        // +0x1a
    unsigned char field_1b;     // +0x1b
    unsigned char field_1c;     // +0x1c
    unsigned char field_1d;     // +0x1d
    unsigned char isShadow;     // +0x1e
    float alphaScale;           // +0x20 color alpha is scaled by this / 255 below 255
    unsigned char field_24[4];  // +0x24 background colour
    float field_28;             // +0x28 wrap x
    float field_2c;             // +0x2c centre size
    float field_30;             // +0x30 right wrap
    unsigned char style;        // +0x34
    unsigned char charSet;      // +0x35
    unsigned char field_36;     // +0x36 shadow
    unsigned char dropColor[4]; // +0x37
    unsigned char field_3b[2];  // +0x3b edge
};
typedef char CFontDetails_size_check[sizeof(CFontDetails) == 0x40 || sizeof(void*) != 4 ? 1 : -1];
extern CFontDetails gFontDetails; // 0xcd2038
