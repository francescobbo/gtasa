#pragma once
// On-screen text records (GXT text with its numbers), from the exe bring-up of src/unit_6cb669.cpp.
// Names: gta-reversed's CMessages (tMessage, tBigMessage, PreviousBriefs), paired by behaviour only.
// 0x30-byte records: 8 timed messages at 0xca7340 (gOnscreenTimers), then 7 groups of 4 big messages at 0xca74c0.
struct tMessage {
    char* field_0; // +0x0: GXT text
    short field_4; // +0x4
    char pad_6[2];
    unsigned field_8; // +0x8 duration (ms)
    unsigned field_c; // +0xc start time
    int num[6];       // +0x10: numbers for ~1~
    char* field_28;   // +0x28: string for ~a~
    char field_2c;    // +0x2c also added to the brief list
    char pad_2d[3];
};
typedef char tMessage_size_check[sizeof(tMessage) == 0x30 || sizeof(void*) != 4 ? 1 : -1];
// 0x20-byte records, 0x14 of them at 0xca70c0 (the brief list, newest first)
struct tPreviousBrief {
    const char* m_pText;   // +0x0 text (GXT key; names from gta-reversed's tPreviousBrief)
    int m_nNumber[6];      // +0x4
    const char* m_pString; // +0x1c string
};
typedef char tPreviousBrief_size_check[sizeof(tPreviousBrief) == 0x20 || sizeof(void*) != 4 ? 1 : -1];
extern tPreviousBrief gPreviousBriefs[0x14]; // 0xca70c0 (name from gta-reversed's CMessages::PreviousBriefs)
extern tMessage gOnscreenTimers[8]; // 0xca7340
extern tMessage gArr_ca74c0[7][4];  // 0xca74c0
