#pragma once
// RenderWare SDK (rwplcore.h): the data a plugin registered on an object, at the offset the registration returned
#define RWPLUGINOFFSET(_type, _base, _offset) ((_type*)((unsigned char*)(_base) + (_offset)))
// RenderWare's frame (RW SDK layout and names); only the members our code reads, the size is open.
#include "Vector.h"
// RwV3d: in the SDK a struct of 3 float, and the game's CVector derives from it. Here it is the same type as
// CVector (which must stay an aggregate, so it cannot have a base class): a CVector* goes to the RW API with no cast.
typedef CVector RwV3d;
struct RwMatrix { // RW SDK: right/up/at/pos with flags and padding words
    RwV3d right;
    unsigned int flags;
    RwV3d up;
    unsigned int pad1;
    RwV3d at;
    unsigned int pad2;
    RwV3d pos;
    unsigned int pad3;
};
struct RwFrame;
struct RwObject {
    unsigned char type, subType, flags, privateFlags;
    RwFrame* parent;
}; // RW SDK
#ifdef GTA_PORT
#include "../port/posix/rw/port_rw_min.h" // the librw-backed version (port/posix/rw/rwport_base.h)
#else
struct RwFrame {
    void* object[2];          // +0x0 RwObject
    void* inDirtyListLink[2]; // +0x8 RwLLLink
    RwMatrix modelling;       // +0x10 the frame's local matrix
    RwMatrix ltm;             // +0x50 the local-to-world matrix
    char field_90[0x10];      // +0x90 not read yet
    RwFrame* field_a0;        // +0xa0 the frame 0x547320 puts a cloned atomic on (passed to RpAtomicSetFrame)
};
#endif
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
