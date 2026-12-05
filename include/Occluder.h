#pragma once
#include "Vector.h"
// Occlusion volumes (0x12): centre * 4, length / width / height * 4 (shorts), angles (bytes, 256 per
// turn), and (outside volumes only) flags bit 15 + link to the previous one. 1000 outside at 0xcd4580
// (count 0xcd4578), 40 interior at 0xcd42a8 (count 0xcd42a4). Names COccluder / CActiveOccluder as in gta-reversed
// (paired by behaviour); fields by offset.
struct CActiveOccluder;
struct COccluder {
    bool MakeActive(CActiveOccluder* a);            // 0x73c800
    bool IsNearCamera();                            // 0x73dbd0
    bool AddEdge(int a, int b, CActiveOccluder* o); // 0x73c2d0
    short x, y, z, length, width, height;
    unsigned char rotZ, rotY, rotX, pad;
    unsigned short flagsAndNext;
};
// Active (on-screen) occluders: 28 of 0xac at 0xcd8bd8 (count 0xcd42a0); +0x78 its distance (short).
struct COccluderLine {
    float ox, oy, dx, dy, len;
}; // 0x14: screen line, d normalised
struct CActiveOccluder {
    bool ScreenPointInside(float x, float y, float r); // 0x73c7a0 (screen point)
    bool PointBehind(CVector p, float r);              // 0x73dcc0
    COccluderLine lines[6];                            // +0x0
    short dist;                                        // +0x78
    char numLines;                                     // +0x7a
    char numPlanes;                                    // +0x7b
    CVector normals[3];                                // +0x7c facing sides, normalised
    float planeDist[3];                                // +0xa0 normal . a point of that side
};
typedef char CActiveOccluder_size_check[sizeof(CActiveOccluder) == 0xac || sizeof(void*) != 4 ? 1 : -1];
