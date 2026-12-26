#include "Placeable.h"
#include "Vector.h"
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
#include "rw_min.h"
#include "rw_api.h"

// Unit 0x763a90-0x763c20 (split from Entity/Vehicle/VehicleRender.cpp; start: medium objmap boundary).
int gPlugin_d13c6c; // 0xd13c6c

// ---- Plugin 0x253f2fe: a 0x18-byte name string (callbacks below, then the registration).

// ctor: empty string.
// 0x763a90
void* Func_763a90(void* obj, RwInt32, RwInt32) {
    if (gPlugin_d13c6c > 0)
        ((char*)obj)[gPlugin_d13c6c] = 0;
    return obj;
}

// 0x763ab0
void* Func_763ab0(void* obj, RwInt32, RwInt32) { return obj; }

// copy (dst, src).
// 0x763ac0
void* Func_763ac0(void* dst, const void* src, RwInt32, RwInt32) {
    strncpy(RWPLUGINOFFSET(char, dst, gPlugin_d13c6c), RWPLUGINOFFSET(char, src, gPlugin_d13c6c), 0x17);
    return dst;
}

// stream write (stream, length, object).
// 0x763af0
RwStream* Func_763af0(RwStream* stream, RwInt32 len, const void* obj, RwInt32, RwInt32) {
    RwStreamWrite(stream, (const char*)obj + gPlugin_d13c6c, len);
    return stream;
}

// stream read (stream, length, object), NUL-terminated.
// 0x763b20
RwStream* Func_763b20(RwStream* stream, RwInt32 len, void* obj, RwInt32, RwInt32) {
    char* name = (char*)obj + gPlugin_d13c6c;
    RwStreamRead(stream, name, len);
    name[len] = 0;
    return stream;
}

// stream size: the name's length.
// 0x763b50
RwInt32 NodeNameStreamGetSize(const void* obj, RwInt32, RwInt32) {
    const char* name = (const char*)obj + gPlugin_d13c6c;
    if (name)
        return gRwEngineInstance->stringFuncs.vecStrlen(name);
    return 0;
}

// Plugin 0x253f2fe (0x18 bytes) with stream callbacks.
// 0x763b80
int Func_763b80() {
    gPlugin_d13c6c = RwFrameRegisterPlugin(0x18, 0x253f2fe, Func_763a90, Func_763ab0, Func_763ac0);
    RwFrameRegisterPluginStream(0x253f2fe, Func_763b20, Func_763af0, NodeNameStreamGetSize);
    return gPlugin_d13c6c != -1;
}

// the frame's node name (frame plugin at 0xd13c6c), 0 without the plugin
// 0x763c00
const char* GetFrameNodeName(void* frame) { return gPlugin_d13c6c > 0 ? (const char*)frame + gPlugin_d13c6c : 0; }


// set the frame's node name: copy up to 0x17 chars, always NUL-terminated at [0x17].
// 0x763bd0
void Func_763bd0(char* frame, const char* name) {
    char* dst = frame + gPlugin_d13c6c;
    if (gPlugin_d13c6c > 0) {
        strncpy(dst, name, 0x17);
        dst[0x17] = '\0';
    }
}
