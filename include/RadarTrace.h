#pragma once
class CEntryExit;
// A radar blip (0x28 bytes, 175 at 0xc36858; save block "RADAR", 0x5f1580 / 0x5f10f0). Name and layout: gta-reversed tRadarTrace (Radar.h, size 0x28).
class tRadarTrace {
public:
    char pad_0[0x20];
    CEntryExit* m_entryExit; // +0x20 saved as its pool index + 1
    unsigned char field_24;  // +0x24
    unsigned char m_flags;   // +0x25 bit 1 cleared while saving unless the type is 4 or 5
    unsigned char m_type;    // +0x26 bits 2..5 the type
    char pad_27;
};
typedef char tRadarTrace_size_check[sizeof(tRadarTrace) == 0x28 || sizeof(void*) != 4 ? 1 : -1];
