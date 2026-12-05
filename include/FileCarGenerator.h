#pragma once
// CFileCarGenerator: the IPL "cars" record (0x30 bytes) read by the IPL loaders and handed to 0x547920:
// position, angle (radians), model, colours, flags, alarm, lock, delays. Name: gta-reversed's CFileCarGenerator,
// paired by behaviour (AddCarGenerator takes these fields in this order).
struct CFileCarGenerator {
    float x, y, z, angle; // +0x0
    int model;            // +0x10
    int c1, c2;           // +0x14 colours
    int flags;            // +0x1c bit 0 force spawn, bit 1 (passed on as the last argument)
    int alarm, lock;      // +0x20
    int minDelay, maxDelay; // +0x28
};
typedef char CFileCarGenerator_size_check[sizeof(CFileCarGenerator) == 0x30 || sizeof(void*) != 4 ? 1 : -1];
void AddCarGenerator_547920(CFileCarGenerator* c, int ipl); // 0x547920
