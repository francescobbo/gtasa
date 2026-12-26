#pragma once
#include "Vector.h"
// the COL2 / COL3 / COL4 file header as the loader reads it (fields by use; the counts and offsets are the ones copied by LoadColVer234_548)
struct tColFileHeader234 {
    CVector boundMin;        // +0x0 copied into the first 0x28 bytes of the CColModel
    CVector boundMax;        // +0xc
    CVector boundCenter;     // +0x18
    float boundRadius;       // +0x24
    short numSpheres;        // +0x28
    short numBoxes;          // +0x2a
    short numTriangles;      // +0x2c
    unsigned char field_2e;  // +0x2e
    char pad_2f;
    unsigned flags;          // +0x30
    int spheresOffset;       // +0x34
    int boxesOffset;         // +0x38
    int linesOffset;         // +0x3c
    int verticesOffset;      // +0x40
    int trianglesOffset;     // +0x44
    int field_48;            // +0x48
    int numShadowTriangles;  // +0x4c
    int shadowVerticesOffset;  // +0x50
    int shadowTrianglesOffset; // +0x54
};
typedef char tColFileHeader234_size_check[sizeof(tColFileHeader234) == 0x58 || sizeof(void*) != 4 ? 1 : -1];
