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
#include "Unk_70a21d.h"
#include "RwGlobals.h"

// Unit 0x763a90-0x763c20 (split from platform/unit_70a21d.cpp; start: medium objmap boundary).
extern RwGlobals* gRwEngineInstance;                                                 // 0xd23664: RenderWare engine instance (function table)
int Func_825a70(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x825a70
int Func_83bdd0(unsigned id, void* read, void* write, void* getSize);                // 0x83bdd0
extern int gPlugin_d13c6c;                                                           // 0xd13c6c
extern RwGlobals* gRwEngineInstance;                                                 // 0xd23664

// ---- Plugin 0x253f2fe: a 0x18-byte name string (callbacks below, then the registration).
void* Func_821340(void* stream, const void* buf, int len); // 0x821340 (RenderWare): stream write
void* RwStreamRead(void* stream, void* buf, int len);      // 0x8211e0 (RenderWare): stream read
extern RwGlobals* gRwEngineInstance;                       // 0xd23664: +0x120 strlen

// ctor: empty string.
// 0x763a90
void* Func_763a90(void* obj, int, int) {
    if (gPlugin_d13c6c > 0)
        ((char*)obj)[gPlugin_d13c6c] = 0;
    return obj;
}

// 0x763ab0
void* Func_763ab0(void* obj, int, int) { return obj; }

// copy (dst, src).
// 0x763ac0
void* Func_763ac0(void* dst, int src, int) {
    strncpy((char*)dst + gPlugin_d13c6c, (char*)src + gPlugin_d13c6c, 0x17);
    return dst;
}

// stream write (stream, length, object).
// 0x763af0
void* Func_763af0(void* stream, int len, void* obj) {
    Func_821340(stream, (char*)obj + gPlugin_d13c6c, len);
    return stream;
}

// stream read (stream, length, object), NUL-terminated.
// 0x763b20
void* Func_763b20(void* stream, int len, void* obj) {
    char* name = (char*)obj + gPlugin_d13c6c;
    RwStreamRead(stream, name, len);
    name[len] = 0;
    return stream;
}

// stream size: the name's length.
// 0x763b50
int Func_763b50(void* obj) {
    char* name = (char*)obj + gPlugin_d13c6c;
    if (!name)
        return 0;
    return (*(int (**)(const char*))&gRwEngineInstance->stringFuncs.vecStrlen)(name);
}

// Plugin 0x253f2fe (0x18 bytes) with stream callbacks.
// 0x763b80
int Func_763b80() {
    gPlugin_d13c6c = Func_825a70(0x18, 0x253f2fe, Func_763a90, Func_763ab0, Func_763ac0);
    Func_83bdd0(0x253f2fe, Func_763b20, Func_763af0, Func_763b50);
    return gPlugin_d13c6c != -1;
}

// the frame's node name (frame plugin at 0xd13c6c), 0 without the plugin
// 0x763c00
char* GetFrameNodeName(char* frame) { return gPlugin_d13c6c > 0 ? frame + gPlugin_d13c6c : 0; }

// set the frame's node name: copy up to 0x17 chars, always NUL-terminated at [0x17].
// 0x763bd0
void Func_763bd0(int frame, int name) {
    char* dst = (char*)frame + gPlugin_d13c6c;
    if (gPlugin_d13c6c > 0) {
        strncpy(dst, (const char*)name, 0x17);
        dst[0x17] = '\0';
    }
}
