#pragma once
// RenderWare RpGeometry and RpMorphTarget (names from the RenderWare 3 SDK; only the members the game's own pipeline
// code (src/render/CustomPipelines.cpp, Entity/Ped/Clothes.cpp, RwHelpers.cpp) reads, each checked against its use there: the
// vertex count at +0x14, the rpGEOMETRY* flag bits at +0x8 (normals 0x10, prelit 8, textured 4 / 0x80), the prelit
// colours at +0x30, the texture coordinate sets from +0x34, the morph target array at +0x5c).
// The rest of the RenderWare layout is library code and is not reconstructed here.
#include "RpMaterialList.h"
#include "rw_min.h" // RwV3d
struct RpGeometry;
struct RpMesh {
    void* indices;      // +0x0 RxVertexIndex*
    unsigned numIndices; // +0x4
    RpMaterial* material; // +0x8
}; // RW SDK; the meshes follow their RpMeshHeader at +0x10 (read by 0x4d2e50)
struct RpMeshHeader {
    unsigned flags;              // +0x0
    unsigned short numMeshes;    // +0x4
    unsigned short serialNum;    // +0x6
    unsigned totalIndicesInMesh; // +0x8
    unsigned firstMeshOffset;    // +0xc
    RpMesh meshes[1];            // +0x10 numMeshes of them (RW SDK: reached through firstMeshOffset)
};
struct RpMorphTarget {
    RpGeometry* parentGeom; // +0x0
    float boundingSphere[4]; // +0x4 RwSphere: centre, radius
    RwV3d* verts;            // +0x14
    RwV3d* normals;          // +0x18
};
#ifdef GTA_PORT
#include "../port/posix/rw/port_RpGeometry.h" // the librw-backed version (port/posix/rw/rwport_base.h)
#else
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
    RpMeshHeader* mesh;        // +0x54
    struct RwResEntry* repEntry; // +0x58 RwResEntry (RwResEntry.h)
    RpMorphTarget* morphTarget; // +0x5c
};
#endif
typedef char RpGeometry_size_check[sizeof(RpGeometry) == 0x60 || sizeof(void*) != 4 ? 1 : -1];
