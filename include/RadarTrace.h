#pragma once
#include "Vector.h"
class CEntryExit;
// A radar blip (0x28 bytes, 175 at 0xc36858; save block "RADAR", 0x5f1580 / 0x5f10f0). Name and layout: gta-reversed tRadarTrace (Radar.h, size 0x28).
// The flag bytes stay plain bytes (the code tests and sets their bits with masks; names of the bits from gta-reversed):
//   +0x25: bit 0 bright, bit 1 in use (m_bTrackingBlip), bit 2 short range, bit 3 friendly, bit 4 blip remain,
//          bit 5 fade, bits 6-7 coord blip appearance
//   +0x26: bits 0-1 display flag, bits 2-5 type, bits 6-7 appearance
class tRadarTrace {
public:
    int m_nColour;           // +0x0
    int m_nEntityHandle;     // +0x4
    CVector m_vPosition;     // +0x8
    unsigned short m_nCounter; // +0x14 generation of the handle (handle = counter << 16 | index)
    short pad_16;
    float m_fSphereRadius;   // +0x18 the marker's scale (1 when reset)
    short m_nBlipSize;       // +0x1c
    short pad_1e;
    CEntryExit* m_entryExit; // +0x20 saved as its pool index + 1 (gta-reversed m_pEntryExit)
    char m_nBlipSprite;      // +0x24 (plain char: the code sign-extends the three bytes)
    char m_flags;            // +0x25 bit 1 cleared while saving unless the type is 4 or 5
    unsigned char m_type;    // +0x26 bits 2..5 the type (unsigned: 0x5a5c8a loads it with movzx and shifts right)
    char pad_27;
};
typedef char tRadarTrace_size_check[sizeof(tRadarTrace) == 0x28 || sizeof(void*) != 4 ? 1 : -1];

extern tRadarTrace gRadarTraces[175]; // 0xc36858 (gta-reversed CRadar::ms_RadarTrace)
