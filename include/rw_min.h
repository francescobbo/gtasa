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
