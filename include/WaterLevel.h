#pragma once
// Water (data\water.dat): the record types of the vertex, quad and triangle tables (names: gta-reversed's CRenPar,
// CWaterVertex, CWaterQuad, CWaterTriangle, same fields by behaviour). Tables: src/WaterLevel.cpp.
struct CRenPar {
    float z, bigWaves, smallWaves;
    signed char flowX, flowY;
    short pad;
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
