// Boundary: unproven: objmap medium confidence (start of 0x419b40 object); collision RW plugin (register/read/write/copy callbacks, SetColModelInfo).

#include "Placeable.h"
#include "ColFileHeader.h"
#include "Box.h"
#include "ColData.h"
#include "ColTriangle.h"
#include "CompressedVector.h"
#include "ColBox.h"
#include "ColPoint.h"
#include "ColModel.h"
#include "ColTrianglePlane.h"
#include "Vector.h"
#include <math.h>
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Pool.h"
#include "ColDisk.h"
#include "ColLine.h"
#include "ColSphere.h"
#include "BaseModelInfo.h"
#include "StreamingInfo_407.h"
#include "DataGlobalsC.h"
#include "AEAudioPlatform.h"
#include "rw_api.h"

void* ColPluginDestructCB(void* obj, RwInt32, RwInt32);                              // 0x419b60
void* ColPluginCopy(void* dst, const void* src, RwInt32, RwInt32);                   // 0x419b50
RwInt32 Func_419cf0(const void* obj, RwInt32 offset, RwInt32 size);                  // 0x419cf0 (the stream size callback)
int gPlugin_9e0544; // 0x9e0544

// collision plugin: constructor / destructor / copy do nothing (0x419d00 registers 0x419b60 as the destructor and
// 0x419b50 as the copy: the RpClumpRegisterPlugin argument order)
// 0x419b40
void* ColPluginConstructCB_419b40(void* obj, RwInt32, RwInt32) { return obj; }

// 0x419b50
void* ColPluginCopy(void* dst, const void* src, RwInt32, RwInt32) { return dst; }

// 0x419b60
void* ColPluginDestructCB(void* obj, RwInt32, RwInt32) { return obj; }

CBaseModelInfo* gColPluginModelInfo_419; // 0x9e0548
void Func_7786f0();                                                                  // 0x7786f0
void Func_778700();                                                                  // 0x778700

// collision chunk in a model file (COLL / COL2 / COL3 / COL4), given to the model info being read
// 0x419b70
RwStream* ReadColPlugin(RwStream* s, RwInt32 len, void*, RwInt32, RwInt32) {
    Func_7786f0();
    CColFileHeader* buf = (CColFileHeader*)gColPluginBuf.bytes;
    RwStreamRead(s, buf, len);
    CColModel* col = new CColModel;
    char* body = buf->body; // after the chunk's file header (tag, size, name, model id)
    int size = buf->size - 0x18;
    switch ((unsigned)buf->tag) { // unsigned: the original tests the tag with `ja` (0x419bd7)
        case 0x4c4c4f43: LoadCollisionModel(body, col, 0); break;           // "COLL"
        case 0x324c4f43: LoadCollisionModelVer2(body, size, col, 0); break; // "COL2"
        case 0x334c4f43: LoadCollisionModelVer3(body, size, col, 0); break; // "COL3"
        case 0x344c4f43: LoadCollisionModelVer4(body, size, col, 0); break; // "COL4"
        default: LoadCollisionModel(gColPluginBuf.bytes, col, 0); break;
    }
    col->MakeMultipleAlloc();
    gColPluginModelInfo_419->SetColModel(col, true);
    gColPluginModelInfo_419->m_nFlags |= 0x800;
    Func_778700();
    return s;
}

// Rockstar RenderWare plugin 0x253f2fa (no data) with stream callbacks.
// 0x419ce0
RwStream* ColPluginStreamWriteCB(RwStream* stream, RwInt32, const void*, RwInt32, RwInt32) { return stream; }

// the stream size callback: -1
// 0x419cf0
RwInt32 Func_419cf0(const void* obj, RwInt32 offset, RwInt32 size) { return -1; }

// 0x419d00
bool Func_419d00() {
    gPlugin_9e0544 = RpClumpRegisterPlugin(0, 0x253f2fa, ColPluginConstructCB_419b40, ColPluginDestructCB, ColPluginCopy);
    RpClumpRegisterPluginStream(0x253f2fa, ReadColPlugin, ColPluginStreamWriteCB, Func_419cf0);
    return true;
}

// Allocates a collision model's data block: 0x30-byte header, then spheres (0x14), boxes (0x20, or
// 0x24 with disks), lines (0x1c), vertices (6 bytes, padded to 4) and triangles (8).
// 0x419d40
void SetColModelInfo(CClumpModelInfo* mi) { gColPluginModelInfo_419 = (CBaseModelInfo*)mi; }

// Retail leaf entries return incoming ECX without accessing storage. The owning
// types are unestablished; fastcall adapters preserve the observed x86 ABI.
// 0x419d60
void* __fastcall Func_419d60(void* self) { return self; }
