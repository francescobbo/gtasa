#pragma once
// One script text line (0x44 bytes; gTextLineCol_b08d5d_478[index], 0xb08d5d). Names come from the script opcodes
// that use it (0x7fc, 0x81c: "current script text line"); only what the code writes is declared, paired by offset.
// Packed: the ints sit at +0xf, +0x13, +0x1f and +0x23, which are not aligned.
#include "RGBA.h"
#pragma pack(push, 1)
struct ScriptTextLine {
    CRGBA m_color;              // +0x0 r, g, b, a (0x81c sets them from params 1..4)
    unsigned char field_4;      // +0x4
    unsigned char field_5;      // +0x5 set from script param 0 (0x81c)
    unsigned char field_6[9];   // +0x6
    int field_f;                // +0xf set from script param 0 (0x7fc)
    int field_13;               // +0x13 set from script param 1 (0x7fc)
    char m_key[8];              // +0x17 the text key (0x7fc copies it here)
    int field_1f;               // +0x1f the whole part of the number (0x7fc)
    int field_23;               // +0x23 the fraction scaled by 10^digits (0x7fc)
    char field_27[0x44 - 0x27]; // +0x27
};
#pragma pack(pop)
typedef char ScriptTextLine_size_check[sizeof(ScriptTextLine) == 0x44 || sizeof(void*) != 4 ? 1 : -1];
