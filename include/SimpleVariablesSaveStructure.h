#pragma once
#include <windows.h>

// Save block 0 ("SIMPLE_VARIABLES" in 0x5ec310's block names): built on the stack by the save and load
// code (0x5ece00, 0x5ed1d0), 0x138 bytes written to / read from the save file. Name from gta-reversed CSimpleVariablesSaveStructure (same size, same Construct/Extract pair by behaviour).
class CSimpleVariablesSaveStructure {
public:
    void Construct();           // 0x5ed5f0 fill from the game state
    void Extract(int* version); // 0x5ed920 apply to the game state

    int m_nVersionId;            // +0x0 version (0x5ec960) (gta-reversed, by use)
    char m_szSaveName[0x64];     // +0x4 GXT save name (gta-reversed, by use)
    unsigned char field_68; // +0x68
    char pad_69[3];
    int field_6c;           // +0x6c
    float field_70;         // +0x70
    float field_74;         // +0x74
    float field_78;         // +0x78
    int field_7c;           // +0x7c
    int m_nLastClockTick;           // +0x80 (gta-reversed, by use)
    unsigned char m_nGameMonth; // +0x84 (gta-reversed, by use)
    unsigned char m_nGameDays; // +0x85 (gta-reversed, by use)
    unsigned char m_nGameHours; // +0x86 (gta-reversed, by use)
    unsigned char m_nGameMinutes; // +0x87 (gta-reversed, by use)
    unsigned char m_nGameDayOfWeek; // +0x88 (gta-reversed, by use)
    unsigned char field_89; // +0x89
    unsigned char field_8a; // +0x8a
    unsigned char field_8b; // +0x8b
    unsigned char field_8c; // +0x8c
    unsigned char field_8d; // +0x8d
    short m_nPadMode;         // +0x8e (gta-reversed, by use)
    bool field_90;          // +0x90
    char pad_91[3];
    unsigned m_nTimeInMilliseconds; // +0x94 (gta-reversed, by use)
    float m_fTimeScale;    // +0x98 (gta-reversed, by use)
    float field_9c;    // +0x9c
    float field_a0;    // +0xa0
    unsigned m_nFrameCounter; // +0xa4 (gta-reversed, by use)
    short field_a8;    // +0xa8
    short field_aa;    // +0xaa
    short field_ac;    // +0xac
    char pad_ae[2];
    float field_b0; // +0xb0
    int field_b4;   // +0xb4
    float field_b8; // +0xb8
    int field_bc;   // +0xbc
    int field_c0;   // +0xc0
    int field_c4;   // +0xc4
    bool field_c8;  // +0xc8
    char pad_c9[3];
    int field_cc;  // +0xcc
    bool field_d0; // +0xd0
    char pad_d1[3];
    float field_d4; // +0xd4
    int field_d8;   // +0xd8
    int field_dc;   // +0xdc
    char field_e0;  // +0xe0
    char field_e1;  // +0xe1
    char pad_e2[2];
    int field_e4;  // +0xe4
    int field_e8;  // +0xe8
    char field_ec; // +0xec
    char field_ed; // +0xed
    char field_ee; // +0xee
    char pad_ef[0x2d];
    unsigned char field_11c; // +0x11c
    char pad_11d;
    SYSTEMTIME m_systemTime; // +0x11e save time (read back by 0x636f30) (gta-reversed, by use)
    int field_130;        // +0x130
    char field_134;       // +0x134
    bool field_135;       // +0x135
    bool field_136;       // +0x136
    char pad_137;
};
typedef char CSimpleVariablesSaveStructure_size_check[sizeof(CSimpleVariablesSaveStructure) == 0x138 || sizeof(void*) != 4 ? 1 : -1];
