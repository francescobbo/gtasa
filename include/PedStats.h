#pragma once
// One record of DATA\PEDSTATS.DAT (43 of them, array pointer at 0xc98f84; read by 0x5d8d50, defaults set by 0x5dd1c0).
// Names from gta-reversed CPedStat, paired by offset and by the column order of the sscanf in 0x5d8d50.
struct CPedStat {
    unsigned m_nId;               // +0x00 index
    char m_acName[24];            // +0x04
    float m_fFleeDistance;        // +0x1c
    float m_fHeadingChangeRate;   // +0x20
    unsigned char m_nFear;        // +0x24
    unsigned char m_nTemper;      // +0x25
    unsigned char m_nLawfulness;  // +0x26
    unsigned char m_nSexiness;    // +0x27
    float m_fAttackStrength;      // +0x28
    float m_fDefendWeakness;      // +0x2c
    unsigned short m_flags;       // +0x30
    unsigned char m_nDefaultDecisionMaker; // +0x32
    char pad_33;
};
typedef char CPedStat_size_check[sizeof(CPedStat) == 0x34 || sizeof(void*) != 4 ? 1 : -1];
