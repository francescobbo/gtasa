#pragma once
// RenderWare RpHAnimHierarchy (names from the RenderWare 3 SDK, only the members the game code reads; RpSkinAtomicGetHAnimHierarchy
// 0x7fbd50 returns it): the node count at +0x4 and the node info array at +0x10 (0x10 bytes each, node id first), as read
// by 0x5bd020. The rest of the RenderWare layout is library code and is not reconstructed here.
struct RpHAnimNodeInfo {
    int nodeID;    // +0x0
    int nodeIndex; // +0x4
    int flags;     // +0x8
    void* pFrame;  // +0xc RwFrame
};
#ifdef GTA_PORT
#include "../port/posix/rw/port_RpHAnimHierarchy.h" // the librw-backed version (port/posix/rw/rwport_base.h)
#else
struct RtAnimInterpolator { // RW SDK; only what the game reads
    void* pCurrentAnim;           // +0x0 RtAnimAnimation*, destroyed by 0x762330
    char pad_4[0x20 - 0x4];
    int field_20;                 // +0x20 read as int by 0x5bf730 (SDK member not named here)
    int maxInterpKeyFrameSize;    // +0x24 bytes per interpolated key frame (0x4e0cb0 indexes the frames with it)
    char pad_28[0x4c - 0x28];
    char interpKeyFrames[1];      // +0x4c the interpolated key frames start here (RW allocates them behind the struct)
};
struct RpHAnimHierarchy {
    unsigned flags;               // +0x0
    int numNodes;                 // +0x4
    void* pMatrixArray;           // +0x8
    void* pMatrixArrayUnaligned;  // +0xc
    RpHAnimNodeInfo* pNodeInfo;   // +0x10
    void* parentFrame;            // +0x14
    void* parentHierarchy;        // +0x18
    int rootParentOffset;         // +0x1c
    RtAnimInterpolator* currentAnim; // +0x20
};
#endif
typedef char RpHAnimNodeInfo_size_check[sizeof(RpHAnimNodeInfo) == 0x10 || sizeof(void*) != 4 ? 1 : -1];
