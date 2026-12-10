// Boundary: unproven: the stream readers 0x760c90-0x761230 and Func_761fd0 share the stream globals
// (gIntArr_d137a4, gStreamingFrameList, gStreamHeader, gStreamValue) and the bone table (gRec_d137b0, gBuilt_d13bb0).

#include "Placeable.h"
#include "ColourSet_577.h"
#include "DraftArg.h"
#include "IntArrayDraft.h"
#include "Vector.h"
#include "RpAtomic.h"
#include "RpLight.h"
#include "RpHAnimHierarchy.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "RwGlobals.h"
#include "DataGlobalsC.h"
#include "rw_api.h"
#include "RwTexDictionary.h"
#include "RwStream.h"
#include "BoneTableEntry.h"
#include "RwHelpers.h"

// Ownership inferred from monotone data order; see build/global-ownership/batch02/plan.json.
DWORD g_lastPhysUsed; // 0xd137ac , previous result of GetPhysMemoryUsedDelta
IntArrayDraft gIntArr_d137a4; // 0xd137a4
rwFrameList gStreamingFrameList; // 0xd13798 (the frame list of the clump being streamed)
int gIndex_94d810 = -1; // 0x94d810
int gFlag_d1379c; // 0xd1379c

// Draft: the original takes the stream in ebx and the array in edi, returns the array or 0.
// 0x760c90
static IntArrayDraft* Func_760c90(IntArrayDraft* arr, RwStream* stream) {
    int a, b, n;
    gIndex_94d810 = 0;
    if (RwStreamFindChunk(stream, 1, (RwUInt32 *)(&a), (RwUInt32 *)(&b)) == 0)
        return nullptr;
    if (RwStreamRead(stream, &n, 4) != 4)
        return nullptr;
    gIndex_94d810 = n / 2;
    arr->count = n;
    if (n > 0) {
        arr->data = (void**)RwMalloc(n * sizeof(void*), 0);
        if (arr->data == nullptr)
            return nullptr;
        memset(arr->data, 0, n * sizeof(void*));
    } else {
        arr->data = nullptr;
    }
    for (int i = 0; i < gIndex_94d810; i++) {
        int tmp;
        if (RwStreamFindChunk(stream, 0xf, 0, (RwUInt32 *)(&tmp)) == 0)
            return nullptr;
        RpGeometry* v = RpGeometryStreamRead(stream);
        arr->data[i] = v;
        if (v == 0)
            return nullptr;
    }
    return arr;
}

// 0x760d60
static IntArrayDraft* Func_760d60(IntArrayDraft* arr, RwStream* stream) {
    int i = gIndex_94d810;
    if (i < arr->count) {
        do {
            int found;
            if (RwStreamFindChunk(stream, 0xf, 0, (RwUInt32 *)(&found)) == 0)
                return nullptr;
            RpGeometry* v = RpGeometryStreamRead(stream);
            arr->data[i] = v;
            if (v == 0)
                return nullptr;
            i++;
        } while (i < arr->count);
    }
    return arr;
}

// Internal helper: its only calls are in this unit; internal linkage lets MSVC use the original ESI argument.
// 0x760e90
static IntArrayDraft* Func_760e90(IntArrayDraft* arr) {
    if (arr->count != 0) {
        for (int i = 0; i < arr->count; i++) {
            if (arr->data[i] != 0)
                RpGeometryDestroy((RpGeometry *)arr->data[i]);
        }
        RwFree((void *)((intptr_t)arr->data));
    }
    arr->count = 0;
    return arr;
}

unsigned gStreamHeader[3]; // 0xd1378c 12-byte header read by Func_761070
unsigned gStreamValue; // 0xd137a0 set from the stream by Func_761070

// Draft: the original takes the stream in eax, the frame array in ebx and the geometry array as its stack argument.
// Internal helper: only called in this unit, with the original stream/frame register arguments.
// 0x760db0
static RpAtomic* Func_760db0(RwStream* stream, rwFrameList* frames, IntArrayDraft* geoms) {
    int size, version;
    int buf[4];
    if (RwStreamFindChunk(stream, 1, (RwUInt32 *)(&size), (RwUInt32 *)(&version)) == 0)
        return nullptr;
    if (size != RwStreamRead(stream, buf, size))
        return nullptr;
    RpAtomic* atomic = RpAtomicCreate();
    if (atomic == nullptr)
        return nullptr;
    atomic->object.flags = ((unsigned char*)buf)[8];
    if (frames->numFrames != 0)
        RpAtomicSetFrame(atomic, frames->frames[buf[0]]);
    if (geoms->count != 0) {
        RpAtomicSetGeometry(atomic, (RpGeometry *)geoms->data[buf[1]], 0);
        return atomic;
    }
    if (RwStreamFindChunk(stream, 0xf, 0, (RwUInt32 *)(&version)) == 0)
        goto fail;
    RpGeometry* geom = RpGeometryStreamRead(stream);
    if (geom == 0)
        goto fail;
    RpAtomicSetGeometry(atomic, geom, 0);
    RpGeometryDestroy(geom);
    return atomic;
fail:
    RpAtomicDestroy(atomic);
    return nullptr;
}

// Draft: the original takes the stream as its one stack argument and returns a bool in al.
// Callees and globals for the drafts 0x760ee0, 0x761120 and 0x761fd0 (defined elsewhere).
IntArrayDraft* Func_760be0(IntArrayDraft* arr, RwStream* stream); // 0x760be0 (written in Weather.cpp; the original takes arr in ebx, stream in edi)
BoneTableEntry gRec_d137b0[64]; // 0xd137b0 per bone: parent index, position relative to the parent (built once by Func_761fd0); 64: the gap to gBuilt_d13bb0
char gBuilt_d13bb0; // 0xd13bb0 set once by Func_761fd0

// 0x760ee0
void* Func_760ee0(RwStream* stream) {
    int size, version, tmp;
    int hdr[3];
    rwFrameList lock;
    IntArrayDraft geoms; // -0x20: the original's 8-byte array (ebx to 760be0, pushed to 760db0, esi to 760e90)
    if (RwStreamFindChunk(stream, 1, (RwUInt32 *)(&size), (RwUInt32 *)(&version)) == 0)
        return nullptr;
    if (RwStreamRead(stream, hdr, 0xc) != 0xc)
        return nullptr;
    RpClump* clump = RpClumpCreate();
    if (clump == nullptr)
        return nullptr;
    if (RwStreamFindChunk(stream, 0xe, 0, (RwUInt32 *)(&tmp)) == 0)
        return nullptr; // sic: the clump is not destroyed on this path
    if (_rwFrameListStreamRead(stream, &lock) == 0) {
        RpClumpDestroy(clump);
        return nullptr;
    }
    if (RwStreamFindChunk(stream, 0x1a, 0, (RwUInt32 *)(&tmp)) == 0) {
        _rwFrameListDeinitialize(&lock);
        RpClumpDestroy(clump);
        return nullptr;
    }
    if (Func_760be0(&geoms, stream) == 0) {
        _rwFrameListDeinitialize(&lock);
        RpClumpDestroy(clump);
        return nullptr;
    }
    clump->object.parent = lock.frames[0];
    for (int i = 0; i < hdr[0]; i++) {
        if (RwStreamFindChunk(stream, 0x14, 0, (RwUInt32 *)(&tmp)) == 0) {
            Func_760e90(&geoms);
            _rwFrameListDeinitialize(&lock);
            RpClumpDestroy(clump);
            return nullptr;
        }
        RpAtomic* atomic = Func_760db0(stream, &lock, &geoms);
        if (atomic == nullptr) {
            Func_760e90(&geoms);
            _rwFrameListDeinitialize(&lock);
            RpClumpDestroy(clump);
            return nullptr;
        }
        RpClumpAddAtomic(clump, atomic);
    }
    Func_760e90(&geoms);
    _rwFrameListDeinitialize(&lock);
    return clump;
}

// 0x761070
char Func_761070(void* stream) {
    int a, b, c;
    if (RwStreamFindChunk((RwStream *)stream, 1, (RwUInt32 *)(&a), (RwUInt32 *)(&b)) == 0)
        return 0;
    if (RwStreamRead((RwStream *)stream, gStreamHeader, 0xc) != 0xc)
        return 0;
    if (RwStreamFindChunk((RwStream *)stream, 0xe, 0, (RwUInt32 *)(&c)) == 0)
        return 0;
    if (_rwFrameListStreamRead((RwStream *)stream, &gStreamingFrameList) == 0)
        return 0;
    if (RwStreamFindChunk((RwStream *)stream, 0x1a, 0, (RwUInt32 *)(&c)) == 0) {
        _rwFrameListDeinitialize(&gStreamingFrameList);
        return 0;
    }
    if (Func_760c90(&gIntArr_d137a4, (RwStream *)stream) == nullptr) {
        _rwFrameListDeinitialize(&gStreamingFrameList);
        return 0;
    }
    gStreamValue = ((RwStream *)stream)->memoryPosition;
    return 1;
}

// 0x761120
void* Func_761120(void* stream) {
    RpClump* clump = RpClumpCreate();
    if (clump == nullptr)
        return nullptr;
    RwStreamSkip((RwStream *)stream, (int)gStreamValue - (int)((RwStream *)stream)->memoryPosition);
    rwFrameList* lock = &gStreamingFrameList;
    if (Func_760d60(&gIntArr_d137a4, (RwStream *)stream) == nullptr)
        goto fail;
    clump->object.parent = lock->frames[0];
    for (int i = 0; i < (int)gStreamHeader[0]; i++) {
        int sz;
        if (RwStreamFindChunk((RwStream *)stream, 0x14, 0, (RwUInt32 *)(&sz)) == 0)
            goto fail;
        RpAtomic* atomic = Func_760db0((RwStream *)stream, lock, &gIntArr_d137a4);
        if (atomic == nullptr) {
            Func_760e90(&gIntArr_d137a4);
            _rwFrameListDeinitialize(lock);
            RpClumpDestroy(clump);
            return nullptr;
        }
        RpClumpAddAtomic(clump, atomic);
    }
    Func_760e90(&gIntArr_d137a4);
    _rwFrameListDeinitialize(lock);
    return clump;
fail:
    Func_760e90(&gIntArr_d137a4);
    _rwFrameListDeinitialize(lock);
    RpClumpDestroy(clump);
    return nullptr;
}

// 0x761230
void Func_761230() {
    Func_760e90(&gIntArr_d137a4);
    _rwFrameListDeinitialize(&gStreamingFrameList);
    gFlag_d1379c = 0;
}
