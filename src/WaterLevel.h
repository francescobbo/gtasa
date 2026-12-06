#pragma once
#include "RGBA.h"
// Water (data\water.dat): the record types of the vertex, quad and triangle tables (names: gta-reversed's CRenPar,
// CWaterVertex, CWaterQuad, CWaterTriangle, same fields by behaviour). Tables: src/WaterLevel.cpp.
struct CRenPar {
    float z, bigWaves, smallWaves;
    union {
        struct {
            signed char flowX, flowY;
            short pad;
        };
        int flow; // the three as one word (0x7275e0 passes it whole)
    };
};
struct CWaterVertex {
    short x, y;
    CRenPar p;
};
struct CWaterQuad {
    short v[4];
    unsigned short flags;
};
struct CWaterTriangle {
    short v[3];
    unsigned short flags;
};
typedef char CWaterVertex_size_check[sizeof(CWaterVertex) == 0x14 || sizeof(void*) != 4 ? 1 : -1];
// one vertex record of data\water.dat as the file stores it (x, y, z, flow, wave sizes), converted to CWaterVertex on load
struct CWaterFileVertex {
    float x, y, z, flowX, flowY, bigWaves, smallWaves;
};
extern CRGBA gWaterColour_723;   // 0xcbd800 (time-cycle water colour, bytes r, g, b, a)
extern CRGBA gWaterColour_cbbffc; // 0xcbbffc (copy of it; the colour of the mode-1 vertices)
