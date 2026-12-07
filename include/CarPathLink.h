#pragma once
// CCarPathLink: shared class of the units' copies CCarPathLink_41c7, CCarPathLink_42f, CCarPathLink_431, CCarPathLink_451, CCarPathLink_4a3 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
#include "AutoPilot.h"
class CCarPathLink {
public:
    float OneWayLaneOffset(); // 0x451470  (from unit_41b0e0.cpp)
    // layout (0xe bytes each, the table gCarPathLinks at 0x9e73b4 per area) from the traffic light code in unit_49f47b.cpp
    short x, y;                     // +0x0 (x 8)
    CAutoPilotNodeAddress node;     // +0x4
    signed char dirX;               // +0x8 (x 100)
    signed char dirY;               // +0x9
    unsigned char field_a;          // +0xa the width byte (OneWayLaneOffset)
    unsigned char field_b;         // +0xb bit 6: the light faces the link's node
    unsigned char flags;            // +0xc bits 0-1: light kind (1 / 2: which of 0x4a3790 / 0x4a37d0)
    char pad_d;
};
typedef char CCarPathLink_size_check[sizeof(CCarPathLink) == 0xe || sizeof(void*) != 4 ? 1 : -1];
extern CCarPathLink* gCarPathLinks[72]; // 0x9e73b4 (ThePaths +0x924: one table per area)
