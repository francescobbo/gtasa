#pragma once
// RenderWare's frame (RW SDK layout and names); only the members our code reads, the size is open.
struct RwFrame;
struct RwObject {
    unsigned char type, subType, flags, privateFlags;
    RwFrame* parent;
}; // RW SDK
struct RwFrame {
    void* object[2];          // +0x0 RwObject
    void* inDirtyListLink[2]; // +0x8 RwLLLink
    float modelling[16];      // +0x10 RwMatrix, the frame's local matrix
    float ltm[16];            // +0x50 RwMatrix, the local-to-world matrix
};
struct RwMemory {
    void* start;     // +0x0
    unsigned length; // +0x4
}; // RW SDK: the memory block a memory RwStream reads
struct RwChunkHeaderInfo {
    int type, length, version, buildNum, isComplex;
}; // RW SDK (RwStreamReadChunkHeaderInfo)
// RenderWare / RenderWare toolkit functions linked from the RW library (minimal declarations, by address).
void* RwFrameGetLTM(void* frame);                                // 0x8251a0
void* RtQuatConvertFromMatrix(void* quat, const void* rwMatrix); // 0x81fdd0
// RenderWare immediate-mode 3D (RW SDK names and signatures; RwBool = int, RwImVertexIndex = unsigned short).
void* RwIm3DTransform(void* verts, unsigned numVerts, void* ltm, unsigned flags);       // 0x823c60
int RwIm3DEnd();                                                                        // 0x823d30
int RwIm3DRenderIndexedPrimitive(int primType, void* indices, int numIndices);          // 0x823d60 (indices: RwImVertexIndex*; the callers' arrays are short and unsigned short)
int RwIm3DRenderPrimitive(int primType);                                                // 0x823ec0
int RwIm3DRenderLine(int vert1, int vert2);                                             // 0x824110
