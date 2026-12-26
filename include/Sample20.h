#pragma once
#include "PosWithFixedPoint.h"
// A 20-byte track sample of PlaceSampleOnSegment (Vehicle.cpp, 0x71fc50): two shorts (a grid cell; the function compares
// them to place a point on the segment between two samples) and a position with fixed-point bytes, which it
// interpolates (0x71fb10). The role of the shorts is not proved yet, so they are named by offset.
struct Sample20 {
    short field_0;            // +0x0
    short field_2;            // +0x2
    CPosWithFixedPoint pos;   // +0x4 x, y, z, and two fixed-point bytes
};
typedef char Sample20_size_check[sizeof(Sample20) == 0x14 || sizeof(void*) != 4 ? 1 : -1];
