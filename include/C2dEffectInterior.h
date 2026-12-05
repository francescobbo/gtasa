#pragma once
#include "Vector.h"
// The interior 2d effect (type 5) as the interior code reads it. Names from gta-reversed (2dEffect.h: tEffectInterior,
// C2dEffectBase, C2dEffectInterior); the layout is proved by the units 0x5a6240 / 0x5a74b0: +0xc = 5 is tested by
// 0x5ae3e0 / 0x5ae680, width / depth / height at +0x12 .. +0x14 (the box read by Interior_c at m_box + 2 .. 4), the
// seed at +0x2e, the status byte at +0x2f (passed to the furniture lookups 0x5a6670 / 0x5a66b0 as their flag), the rotation at +0x30 (0x5a6970).
struct tEffectInterior {
    unsigned char m_type;      // +0x0
    signed char m_groupId;     // +0x1 compared with InteriorGroup_c::m_groupId by InteriorManager_c::Update
    unsigned char m_width;     // +0x2
    unsigned char m_depth;     // +0x3
    unsigned char m_height;    // +0x4
    signed char m_door;        // +0x5
    signed char m_lDoorStart;  // +0x6
    signed char m_lDoorEnd;    // +0x7
    signed char m_rDoorStart;  // +0x8
    signed char m_rDoorEnd;    // +0x9
    signed char m_tDoorStart;  // +0xa
    signed char m_tDoorEnd;    // +0xb
    signed char m_lWindowStart; // +0xc
    signed char m_lWindowEnd;   // +0xd
    signed char m_rWindowStart; // +0xe
    signed char m_rWindowEnd;   // +0xf
    signed char m_tWindowStart; // +0x10
    signed char m_tWindowEnd;   // +0x11
    signed char m_noGoLeft[3];   // +0x12
    signed char m_noGoBottom[3]; // +0x15
    signed char m_noGoWidth[3];  // +0x18
    signed char m_noGoDepth[3];  // +0x1b
    unsigned char m_seed;      // +0x1e
    unsigned char m_status;    // +0x1f
    float m_rot;               // +0x20
};
typedef char tEffectInterior_size_check[sizeof(tEffectInterior) == 0x24 || sizeof(void*) != 4 ? 1 : -1];

struct C2dEffectBase {
    CVector m_Pos;          // +0x0
    unsigned char m_Type;   // +0xc (e2dEffectType: read as a byte by 0x5ae3e0; 5 = interior)
    char pad_d[3];
};
typedef char C2dEffectBase_size_check[sizeof(C2dEffectBase) == 0x10 || sizeof(void*) != 4 ? 1 : -1];

struct C2dEffectInterior : C2dEffectBase, tEffectInterior {};
