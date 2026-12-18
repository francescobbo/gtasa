#pragma once
#include "Vector.h"
// Cull zones (names from gta-reversed's CCullZones; layouts from the exe's code): a parallelogram (corner,
// two edge vectors, as shorts), z range and flags. Plain zones (0x12 bytes) at 0xd0dc08 (count 0xd13780),
// tunnel / mirror-attribute zones (0x12) at 0xd0d938 (count 0xd13778), mirror zones (0x18) at 0xd0d278
// (count 0xd1377c).
struct CCullZone {
    short x, y;          // +0x0 the corner
    short ax, ay;        // +0x4 first edge vector
    short bx, by;        // +0x8 second edge vector
    short zBottom, zTop; // +0xc
    unsigned short flags; // +0x10
    CVector* FindCenter(CVector* out);                    // 0x75fea0 the zone's centre (written to out, returned)
    void FindBoundingBox(CVector* lo, CVector* hi);            // 0x75ff20 the zone's bounding box (min, max)
    bool IsPointWithin(float x, float y, float z);           // 0x760010 is (x, y, z) inside the zone
};
typedef char CCullZone_size_check[sizeof(CCullZone) == 0x12 || sizeof(void*) != 4 ? 1 : -1];
// a mirror zone: a cull zone with the mirror plane's v and normal
struct CCullZoneReflection {
    short x, y, ax, ay, bx, by, zBottom, zTop; // +0x0 as in CCullZone
    float mirrorV;                             // +0x10
    signed char nx, ny, nz;                    // +0x14
    unsigned char flags;                       // +0x17
};
typedef char CCullZoneReflection_size_check[sizeof(CCullZoneReflection) == 0x18 || sizeof(void*) != 4 ? 1 : -1];
