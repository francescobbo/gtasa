#pragma once
// RenderWare's D3D9 instance-data resource entry: the header the vertex instance callbacks of the pipelines
// (CustomPipelines.cpp: 0x5f1da0, 0x5f2ea0, 0x5f3bf0) fill, followed by one RxD3D9InstanceData per mesh. Names from the
// RenderWare SDK (rwd3d9 RxD3D9ResEntryHeader / RxD3D9VertexStream); the layout is checked against the code: +4 the mesh
// count, +0x10.. two vertex streams of 0x10 bytes, +0x34 an IDirect3DVertexDeclaration9 (GetDeclaration is slot 4 of its
// vtable), +0x3c the vertex count, the mesh entries 9 dwords each from +0x40.
#include "RpMaterial.h"
struct IDirect3DVertexBuffer9;      // d3d9_min.h or the SDK's d3d9.h defines it
struct IDirect3DVertexDeclaration9; // (the same: d3d9_min.h or d3d9.h)
struct RxD3D9VertexStream {
    IDirect3DVertexBuffer9* vertexBuffer; // +0x0 (Lock is slot 0xb, Unlock slot 0xc)
    unsigned offset;               // +0x4 byte offset of the entry's vertices in the buffer
    unsigned stride;               // +0x8 bytes per vertex
    unsigned short geometryFlags;  // +0xc the rpGEOMETRY* parts in the buffer (2 positions, 0x10 texcoords, 4 normals, 8 prelit)
    unsigned char managed;         // +0xe set by the callbacks once the buffer comes from the manager
    char field_f;                  // +0xf
};
// one mesh's instance record (9 dwords); only the fields the callbacks use are named by offset
struct RxD3D9InstanceData {
    int field_0;
    int field_4;  // first vertex of the mesh (scaled by the stride to find its bytes)
    RpMaterial* material; // +0x8 (RW SDK name: the mesh's material; 0x5f2200 reads its texture, colour and surface properties)
    int field_c;  // the prelit colours copy's result (0x5f1da0 and the other two callbacks)
    void* vertexShader; // +0x10 (RW SDK name; 0x5f6200 passes it to _rwD3D9SetVertexShader)
    int field_14; // base vertex: the stream offset in vertices plus field_4
    int field_18; // vertex count
    int field_1c;
    int field_20;
};
struct RxD3D9ResEntryHeader {
    unsigned serialNumber;                 // +0x0
    int numMeshes;                         // +0x4
    void* indexBuffer;                     // +0x8
    unsigned primType;                     // +0xc
    RxD3D9VertexStream vertexStream[2];    // +0x10
    int useOffsets;                        // +0x30
    IDirect3DVertexDeclaration9* vertexDeclaration; // +0x34
    unsigned totalNumIndex;                // +0x38
    int totalNumVertex;                    // +0x3c
    RxD3D9InstanceData instData[1];        // +0x40 numMeshes entries
};
typedef char RxD3D9VertexStream_size_check[sizeof(RxD3D9VertexStream) == 0x10 || sizeof(void*) != 4 ? 1 : -1];
typedef char RxD3D9InstanceData_size_check[sizeof(RxD3D9InstanceData) == 0x24 || sizeof(void*) != 4 ? 1 : -1];
typedef char RxD3D9ResEntryHeader_size_check[sizeof(RxD3D9ResEntryHeader) == 0x64 || sizeof(void*) != 4 ? 1 : -1];
