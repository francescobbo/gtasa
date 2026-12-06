#pragma once
// RenderWare RpGeometry and RpMorphTarget (names from the RenderWare 3 SDK; only the members the game's own pipeline
// code (src/render/unit_5f1820.cpp, unit_5bb5d7.cpp, unit_760c90.cpp) reads, each checked against its use there: the
// vertex count at +0x14, the rpGEOMETRY* flag bits at +0x8 (normals 0x10, prelit 8, textured 4 / 0x80), the prelit
// colours at +0x30, the texture coordinate sets from +0x34, the morph target array at +0x5c).
// The rest of the RenderWare layout is library code and is not reconstructed here.
#include "RpMaterialList.h"
struct RpGeometry;
struct RpMorphTarget {
    RpGeometry* parentGeom; // +0x0
    float boundingSphere[4]; // +0x4 RwSphere: centre, radius
    void* verts;             // +0x14 RwV3d array
    void* normals;           // +0x18 RwV3d array
};
struct RpGeometry {
    char object[8];            // +0x0 RwObject
    unsigned flags;            // +0x8 rpGEOMETRY* bits
    unsigned short lockedSinceLastInst; // +0xc
    short refCount;            // +0xe
    int numTriangles;          // +0x10
    int numVertices;           // +0x14
    int numMorphTargets;       // +0x18
    int numTexCoordSets;       // +0x1c
    RpMaterialList matList;    // +0x20
    void* triangles;           // +0x2c RpTriangle array
    void* preLitLum;           // +0x30 RwRGBA array
    void* texCoords[8];        // +0x34 RwTexCoords arrays, one per set
    void* mesh;                // +0x54 RpMeshHeader
    void* repEntry;            // +0x58 RwResEntry
    RpMorphTarget* morphTarget; // +0x5c
};
typedef char RpGeometry_size_check[sizeof(RpGeometry) == 0x60 || sizeof(void*) != 4 ? 1 : -1];
