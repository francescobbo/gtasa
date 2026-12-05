#include "Entity.h"
#include "DraftArg.h"
#include "FxQuality.h"
#include "ColData.h"
#include "SurfaceInfos.h"
#include "Camera.h"
#include "Vector.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "Pool.h"
#include <new>
#include <stdlib.h>
#include "Unk_5cd0de.h"
#include "CustomEnvMapPipeMaterialData.h"
#include "PPTriPlantBuffer.h"
#include "Unk_unit_5f1820.h"
#include "BaseModelInfo.h"
#include "Rgba_72f340.h"
#include "StaticObjects.h"
#include "ProcObjMan.h"

// Unit 0x5f1820-0x5f9b50 (split from unit_5cd0de.cpp; start: low objmap boundary, behaviour agrees): custom
// render pipelines (vehicle, building, env map / specular materials and their pools); likely several objects.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
void Func_8326c0(int, int);                      // 0x8326c0
void Func_830b90(int, int, int);                 // 0x830b90
extern CPPTriPlantBuffer g_c8fd38;               // 0xc8fd38
int Func_763d10(int);                            // 0x763d10
void Func_82e840(int);                           // 0x82e840
void Func_82e800(int);                           // 0x82e800
int Func_82eb70(int, int, int, int, int, int);   // 0x82eb70
int Func_82ebb0(int, int, int);                  // 0x82ebb0
extern int g_c908c0[];                           // 0xc908c0
void Func_5f61c0(int);                           // 0x5f61c0
__declspec(noinline) int Func_5f3850();          // 0x5f3850 (kept out of line: the original calls it)
__declspec(noinline) int Func_5f2bd0();          // 0x5f2bd0 (kept out of line: the original calls it)
extern int g_c8fb80;                             // 0xc8fb80
extern int gPlugin;                              // 0x943fec
extern int g_c8fb78;                             // 0xc8fb78
extern int g_c8fb7c;                             // 0xc8fb7c
__declspec(noinline) void Func_5f2e80();         // 0x5f2e80
void Func_83a070(void* pipe);                    // 0x83a070
__declspec(noinline) void Func_5f1d60();         // 0x5f1d60
int Func_830d20(int, int, int);                  // 0x830d20
void RpClumpForAllAtomics_77e360(int, int, int); // 0x77e360
void SetupAtomicPipeline(int, int);              // 0x5f2cd0
void Func_780f80(int, int, int);                 // 0x780f80
void Func_5f4440();                              // 0x5f4440
extern float g_944004;                           // 0x944004
extern float g_943ff0;                           // 0x943ff0
extern short g_944068;                           // 0x944068
extern float g_c8fd18;                           // 0xc8fd18
extern float g_944064;                           // 0x944064
extern float g_c8fd1c;                           // 0xc8fd1c
extern CVector gPlantCam_c8fd28;                 // 0xc8fd28 (+4, +8: the next two floats)

// 0x5f3b70 reads a char at +0x10 of an unidentified object (no caller)
// name inferred: only a test of the char at +0x10 against 120 (0x5f3b70)
class CPipeObjectKind_5f3b70 {
public:
    char pad_0[0x10];
    char field_10; // +0x10
};

// name inferred: p0/p1 of the draw helpers 0x5f6200 / 0x5f6260 (header: indexed flag +0x8, primitive type +0xc;
// mesh: draw arguments +0x10..+0x20), a view of the D3D9 instanced resource entry and mesh
class CD3D9DrawRecord_5f6200 {
public:
    char pad_0[0x8];
    int field_8;  // +0x8
    int field_c;  // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
    int field_18; // +0x18
    int field_1c; // +0x1c
    int field_20; // +0x20
};
int Func_5f5b90();            // 0x5f5b90
int Func_5f5ff0();            // 0x5f5ff0
unsigned char* Func_82f570(); // 0x82f570 (RenderWare): the device's D3DCAPS9
void PushCurrentTxd();        // 0x765cd0
void SetCurrentTxd(int slot); // 0x766020
void PopCurrentTxd();         // 0x765ce0

typedef void* (*PluginCB)(void* obj, int offset, int size);
int Func_781560(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x781560 (RenderWare)
int Func_781590(unsigned id, void* read, void* write, void* getSize);                // 0x781590 (RenderWare)
int Func_7823e0(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x7823e0 (RenderWare)
int Func_782410(unsigned id, void* read, void* write, void* getSize);                // 0x782410 (RenderWare)
int Func_780590(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x780590 (RenderWare)
void* Func_5f27a0(void*, int, int);                                                  // 0x5f27a0
void* Func_5f27c0(void*, int, int);                                                  // 0x5f27c0
void* Func_5f2820(void* stream, int size, const char* geometry);                     // 0x5f2820
int Func_5f2860(const char* geometry);                                               // 0x5f2860
void Func_5f2880();                                                                  // 0x5f2880
void* Func_5f4780(void*, int, int);                                                  // 0x5f4780
void* Func_5f5130(void*, int, int);                                                  // 0x5f5130
void* Func_5f5190(void*, int, int);                                                  // 0x5f5190
void Func_5f51f0();                                                                  // 0x5f51f0
void Func_5f48a0();                                                                  // 0x5f48a0
int Func_5f48e0(int data);                                                           // 0x5f48e0
void* Func_5f4910(void*, int, int);                                                  // 0x5f4910
void* Func_5f52d0(void*, int, int);                                                  // 0x5f52d0
void* Func_5f5320(void*, int, int);                                                  // 0x5f5320
void* Func_5f4930(void*, int, int);                                                  // 0x5f4930
void* Func_5f5370(void*, int, int);                                                  // 0x5f5370
void* Func_5f53d0(void*, int, int);                                                  // 0x5f53d0
void Func_5f5420();                                                                  // 0x5f5420
void Func_5f4950();                                                                  // 0x5f4950
void Func_5f49c0();                                                                  // 0x5f49c0
extern int gPlugin;                                                                  // 0x943fec
extern int gPlugin_943ff8;                                                           // 0x943ff8
extern int gPlugin_943ffc;                                                           // 0x943ffc
extern int gPlugin_944000;                                                           // 0x944000
struct CStruct_c8fc78 {
    unsigned rgba;
    unsigned char b4;
    char pad5;
    short s6;
    int i8;
};
extern CStruct_c8fc78 gField_c8fc78; // 0xc8fc78: defaults set with plugin 0x253f2f4

// (pool names from the strings). RenderWare pipeline calls are library code; their shapes match
// RxPipelineCreate / Lock / AddFragment / Unlock / FindNodeByName and the D3D9 all-in-one node
// callbacks (from memory, unverified), so they keep placeholder names.

struct CPoolFlagStorage_8535ae {
    PoolFlags flag;
    static void* operator new[](size_t size); // 0x8535ae
};
struct CEnvMatDataAlloc_8535ae {
    char b[12];
    static void* operator new[](size_t size); // 0x8535ae
};
struct CEnvAtmDataAlloc_8535ae {
    char b[12];
    static void* operator new[](size_t size); // 0x8535ae
};
struct CSpecMatDataAlloc_8535ae {
    char b[8];
    static void* operator new[](size_t size); // 0x8535ae
};
struct CPool_5f4c40 : ObjectPool<CEnvMatDataAlloc_8535ae> {
    CPool_5f4c40(int n, const char* name);
};
struct CPool_5f4d70 : ObjectPool<CEnvAtmDataAlloc_8535ae> {
    CPool_5f4d70(int n, const char* name);
};
struct CPool_5f4ea0 : ObjectPool<CSpecMatDataAlloc_8535ae> {
    CPool_5f4ea0(int n, const char* name);
};
int FindTxdSlot(const char* name);                              // 0x765ea0
void* RwTextureRead_828300(const char* name, const char* mask); // 0x828300 (RenderWare)

// 0x5f1820
void Func_5f1820(float a0) { g_944004 = a0; }

// 0x5f1840
int Func_5f1840() { return Func_5f5b90() != 0; }

// 0x5f1880
int Func_5f1880() { return Func_5f5ff0() != 0; }

int Func_5f5b90();        // 0x5f5b90
int Func_5f3560();        // 0x5f3560 -> CreatePipeline_5f3560
int Func_5f24d0();        // 0x5f24d0
extern int gPipeBuilding; // 0xc8fbc8
extern int g_c8fb80;      // 0xc8fb80

// 0x5f1890
void Func_5f1890() { Func_5f4440(); }

// 0x5f18a0
void Func_5f18a0(int a0) { Func_5f61c0(a0); }

void Fn_lit_5f18b0();                        // 0x5f18b0
char* SetVehiclePipeline_5f18(char* atomic); // 0x5f61c0
// 0x5f18b0
// returns whatever the callee left in eax (no return statement, as in the original)
void SetVehiclePipelineCB_5f18b0(char* atomic) {
    SetVehiclePipeline_5f18(atomic);
}

// 0x5f18d0
int SetVehicleAtomicRender(int a0) {
    RpClumpForAllAtomics_77e360(a0, (intptr_t)Fn_lit_5f18b0, 0);
    return a0;
}

// 0x5f18f0
int SetupMatFxAtomic(int a0) {
    Func_5f61c0(a0);
    return a0;
}

// 0x5f1910
int IsMatFxAtomic(int a0) { return Func_763d10(a0) == 0x53f2009a; }

// 0x5f1930
void Func_5f1930(float a0) { g_944004 = a0; }

char* CopyTexture_5be1e0(void** tex);                      // 0x5be1e0
void RwTextureSetName(void* tex, const char* name);        // 0x8280e0 (RenderWare)
unsigned char* RwRasterLock(void* r, int level, int mode); // 0x82fb20 (RenderWare)
void* RwRasterUnlock(void* r);                             // 0x82f710 (RenderWare)
extern char* gDirtTextures_c8fb38[16];                     // 0xc8fb38
// 16 dirt levels of vehiclegrunge256: copy i has each colour scaled by i/16 plus (0xff0 - 0xff*i)/16
// 0x5f1950
void Func_5f1950() { // returns true in the original (unused)
    int slot = FindTxdSlot("vehicle");
    PushCurrentTxd();
    SetCurrentTxd(slot);
    void** grunge = (void**)RwTextureRead_828300("vehiclegrunge256", 0);
    ((char*)grunge)[0x50] = 2;
    int w = *(int*)((char*)*grunge + 0xc), h = *(int*)((char*)*grunge + 0x10);
    int add = 0xff0;
    for (int i = 0; add > 0; i++, add -= 0xff) {
        gDirtTextures_c8fb38[i] = CopyTexture_5be1e0(grunge);
        RwTextureSetName(gDirtTextures_c8fb38[i], "vehiclegrunge256");
        void* r = *(void**)gDirtTextures_c8fb38[i];
        unsigned char* px = RwRasterLock(r, 0, 3);
        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++) {
                unsigned char* p = px + (y * w + x) * 4;
                char c = (char)(add / 16);
                for (int k = 0; k < 3; k++)
                    p[k] = (char)((int)(p[k] * i) / 16) + c;
            }
        RwRasterUnlock(r);
    }
    PopCurrentTxd();
}

void Fn_lit_5f1ac0(); // 0x5f1ac0
// 0x5f1b10
char* Func_5f1b10(char* atomic, int a1) {
    Func_780f80((intptr_t)*(void**)(atomic + 0x18), (intptr_t)Fn_lit_5f1ac0, a1); // the atomic's geometry, +0x18 as in SetVcolPipeline_5f2c90
    return atomic;
}

void* ApplyDirtMaterialTexture_5f1(void* material, void* texture); // 0x7823b0

// 0x5f1b40
void SetVehicleDirtLevel_5f1b40(void* model, int level) {
    void** material = (void**)((char*)model + 0x230);
    for (int i = 32; i != 0; --i, ++material) {
        if (*material)
            ApplyDirtMaterialTexture_5f1(*material, gDirtTextures_c8fb38[level]);
    }
}

// 0x5f1b80
signed char EncodeEnvMapComponent_5f1b80(float component) {
    return (signed char)(component * 8.0);
}

// 0x5f1ba0
float Func_5f1ba0(char a0) { return a0 * 0.125; }

// 0x5f1bc0
int Func_5f1bc0(CMaterialPipeParam_5f1bc0* p0) { return p0->field_10; }

// 0x5f1bd0
void Func_5f1bd0(CMaterialPipeParam_5f1bc0* p0, int a1) { p0->field_10 = a1; }

// 0x5f1be0
float CustomEnvMapPipeMaterialData::Func_5f1be0() { return scaleX * 0.125; }

// 0x5f1c00
float CustomEnvMapPipeMaterialData::Func_5f1c00() { return scaleY * 0.125; }

// 0x5f1c20
void CustomEnvMapPipeMaterialData::Func_5f1c20(float a0) { scaleX = (int)(a0 * 8.0); }

// 0x5f1c40
void CustomEnvMapPipeMaterialData::Func_5f1c40(float a0) { scaleY = (int)(a0 * 8.0); }

// 0x5f1c60
float CustomEnvMapPipeMaterialData::Func_5f1c60() { return transScaleX * 0.125; }

// 0x5f1c80
float CustomEnvMapPipeMaterialData::Func_5f1c80() { return transScaleY * 0.125; }

// 0x5f1ca0
void CustomEnvMapPipeMaterialData::Func_5f1ca0(float a0) { transScaleX = (int)(a0 * 8.0); }

// 0x5f1cc0
void CustomEnvMapPipeMaterialData::Func_5f1cc0(float a0) { transScaleY = (int)(a0 * 8.0); }

// 0x5f1ce0
float CustomEnvMapPipeMaterialData::Func_5f1ce0() { return shininess * 0.003921568859368563; }

// 0x5f1d60
void Func_5f1d60() {
    if (g_c8fb80) {
        Func_83a070((void*)g_c8fb80);
        g_c8fb80 = 0;
    }
}

// 0x5f1d80
bool Func_5f1d80(char* atomic) { return g_c8fb80 == *(int*)(atomic + 0x6c); } // raw offset like SetVcolPipeline_5f2c90: RpAtomic.h has no pipeline field

void* Func_83a000();                                                                // 0x83a000 (RenderWare pipeline calls, see 0x5f5af0)
void* Func_83b1e0(void* pipe);                                                      // 0x83b1e0
void* Func_78cad0();                                                                // 0x78cad0
void* Func_83b430(void* locked, int a, void* node, int b);                          // 0x83b430
void* Func_83a790(void* locked);                                                    // 0x83a790
void* Func_83b380(void* pipe, void* name, int a, int b);                            // 0x83b380
int Func_78bb80(void* node);                                                        // 0x78bb80
void Func_78bb70(void* node, int a);                                                // 0x78bb70
void Func_78bb90(void* node, void* cb);                                             // 0x78bb90
void* Func_78bba0(void* node);                                                      // 0x78bba0
void Func_78bbd0(void* node, void* cb);                                             // 0x78bbd0
int Func_5f2160(void*, char*, int (*)(void*, char*, int));                          // 0x5f2160
void Func_5f2200(char* repEntry, void* object, unsigned char type, unsigned flags); // 0x5f2200
int Func_5f3260(void*, char*, int (*)(void*, char*, int));                          // 0x5f3260
void Func_5f3290(char* repEntry, void* object, unsigned char type, unsigned flags); // 0x5f3290
extern int gField_c8fb84;                                                           // 0xc8fb84

void Func_78b580(void* object, unsigned char type); // 0x78b580
struct CD3D9DrawRecord_5f6200;
__declspec(noinline) int Func_5f6200(CD3D9DrawRecord_5f6200* p0, CD3D9DrawRecord_5f6200* p1); // 0x5f6200
int Func_5f6260(CD3D9DrawRecord_5f6200* p0, CD3D9DrawRecord_5f6200* p1, char a2, int a3);     // 0x5f6260
void GetRenderState_830b70(int state, int* value);                          // 0x830b70 (RwD3D9GetRenderState)
void SetRenderState(int state, unsigned value);                             // 0x830b20 (RwD3D9SetRenderState)
void Func_82ea10(int decl);                                                 // 0x82ea10
void Func_82e8e0(void* streams, int a);                                     // 0x82e8e0
void Func_82e7c0(int indices);                                              // 0x82e7c0
void SetAlpha(int alpha);                                                   // 0x8328f0
extern char* g_d23664;                                                      // 0xd23664 a table of functions (+0x20 called with 2, 1)
extern float g_c8fb88, g_c8fb9c, g_c8fbb0, g_c8fbc4;                        // 0xc8fb88 0xc8fb9c 0xc8fbb0 0xc8fbc4 (env-map texture matrix)
// 0x5f2160
int Func_5f2160(void* atomic, char* object, int (*callback)(void*, char*, int)) {
    if (callback && !callback(atomic, object + 0x18, 1))
        return 0;
    return 1;
}

// the env-map pipeline's render callback: per mesh (0x24 each from +0x58) the env-map stage (texture
// factor from the material's shininess, scales into 0xc8fb88 / 0xc8fb9c), then 0x5f6200 (no lighting,
// texturing off) or 0x5f6260
// 0x5f2200
void Func_5f2200(char* repEntry, void* object, unsigned char type, unsigned flags) {
    int lighting = 0;
    Func_78b580(object, type);
    GetRenderState_830b70(0x89, &lighting);
    bool plain;
    if (!lighting && !(flags & 8)) {
        plain = true;
        Func_8326c0(0, 0);
        SetRenderState(0x3c, 0xff000000);
        Func_830b90(0, 1, 3);
        Func_830b90(0, 3, 3);
        Func_830b90(0, 4, 3);
        Func_830b90(0, 6, 3);
    } else
        plain = false;
    char* header = repEntry + 0x18;
    char* mesh = header + 0x40;
    if (*(int*)(header + 8))
        Func_82ea10(*(int*)(header + 8));
    Func_82e8e0(header + 0x10, *(int*)(header + 0x30));
    Func_82e7c0(*(int*)(header + 0x34));
    for (int n = *(int*)(header + 4); n > 0; n--, mesh += 0x24) {
        char* mat = *(char**)(mesh + 8);
        char* env = *(char**)(mat + gPlugin_943ff8);
        unsigned char mflags = mat[0x10];
        Func_830b90(1, 1, 1);
        Func_830b90(2, 1, 1);
        if (mflags & 1) {
            (*(void (**)(int, int))(g_d23664 + 0x20))(2, 1);
            g_c8fb88 = (float)(env[0] * 0.125);
            g_c8fb9c = (float)(env[1] * 0.125);
            g_c8fbc4 = 1.0f;
            g_c8fbb0 = 1.0f;
            Func_8326c0(*(int*)(env + 8), 1);
            int f = (int)((float)((unsigned char)env[4] * 0.003921568859368563) * 254.0);
            if (f > 0xff)
                f = 0xff;
            unsigned c = (unsigned char)f;
            SetRenderState(0x3c, ((c | 0xffffff00) << 8 | c) << 8 | c);
            Func_830b90(1, 1, 0x19);
            Func_830b90(1, 0x1a, 1);
            Func_830b90(1, 2, 2);
            Func_830b90(1, 3, 0);
            Func_830b90(1, 4, 3);
            Func_830b90(1, 5, 2);
            Func_830b90(1, 6, 1);
            Func_830b90(1, 0xb, 0x10001);
            Func_830b90(1, 0x18, 0);
            Func_830b90(2, 1, 1);
        }
        SetAlpha(*(int*)(mesh + 0xc) == 0 && (unsigned char)(*(char**)(mesh + 8))[7] == 0xff ? 0 : 1);
        if (plain)
            Func_5f6200((CD3D9DrawRecord_5f6200*)header, (CD3D9DrawRecord_5f6200*)mesh);
        else {
            if (lighting)
                Func_830d20((intptr_t)(*(char**)(mesh + 8) + 0xc), (intptr_t)(*(char**)(mesh + 8) + 4), flags);
            Func_5f6260((CD3D9DrawRecord_5f6200*)header, (CD3D9DrawRecord_5f6200*)mesh, (char)flags, **(int**)(mesh + 8));
        }
    }
    Func_830b90(1, 1, 1);
    Func_830b90(1, 4, 1);
    Func_830b90(1, 0xb, 1);
    Func_830b90(1, 0x18, 0);
}

// Pipeline with one all-in-one node; plugin id 0x53f20098. The instance callback is the game's
// 0x5f2160 when 0xc8fb84 is set, else the node's own (0x78bba0).
// 0x5f24d0
void* CreatePipeline_5f24d0() {
    char* pipe = (char*)Func_83a000();
    void** def = (void**)Func_78cad0();
    if (pipe) {
        void* locked = Func_83b1e0(pipe);
        if (locked && Func_83b430(locked, 0, def, 0) && Func_83a790(locked)) {
            void* node = Func_83b380(pipe, *def, 0, 0);
            if (gField_c8fb84) {
                Func_78bb70(node, Func_78bb80(node));
                Func_78bb90(node, Func_5f2160);
            } else {
                Func_78bb70(node, Func_78bb80(node));
                Func_78bb90(node, Func_78bba0(node));
            }
            Func_78bbd0(node, Func_5f2200);
            *(unsigned*)(pipe + 0x2c) = 0x53f20098;
            *(unsigned*)(pipe + 0x30) = 0x53f20098;
            return pipe;
        }
        Func_83a070(pipe);
    }
    return 0;
}

// 0x5f25b0
void Func_5f25b0(int a0) {
    g_c8fb78 = g_c8fb78 + 1 & 15;
    g_c8fb7c = a0;
}

void* RpGeometryLock_5f2(void* geometry, int lockMode); // 0x780fc0
void* RpGeometryUnlock_5f2(void* geometry);             // 0x780ff0
// prelit colours = night * balance + day * (1 - balance), balance clamped to 0..1
// 0x5f25d0
void Func_5f25d0(char* atomic, float balance) {
    char* geo = *(char**)(atomic + 0x18);
    *(float*)(gPlugin + geo + 8) = balance;
    unsigned char* night = *(unsigned char**)(gPlugin + geo);
    unsigned char* pre = *(unsigned char**)(geo + 0x30);
    unsigned char* day = *(unsigned char**)(gPlugin + 4 + geo);
    int nv = *(int*)(geo + 0x14);
    void* g = RpGeometryLock_5f2(geo, 8);
    if (balance < 0.0f)
        balance = 0.0f;
    else if (balance > 1.0f)
        balance = 1.0f;
    float inv = 1.0f - balance;
    for (int i = 0; i < nv; i++) {
        pre[i * 4 + 0] = (unsigned char)(night[i * 4 + 0] * balance + day[i * 4 + 0] * inv);
        pre[i * 4 + 2] = (unsigned char)(night[i * 4 + 2] * balance + day[i * 4 + 2] * inv);
        pre[i * 4 + 1] = (unsigned char)(night[i * 4 + 1] * balance + day[i * 4 + 1] * inv);
        pre[i * 4 + 3] = (unsigned char)(night[i * 4 + 3] * balance + day[i * 4 + 3] * inv);
    }
    RpGeometryUnlock_5f2(g);
}

// 0x5f27a0
void* Func_5f27a0(void* obj, int, int) {
    if (gPlugin > 0) {
        int* p = (int*)((char*)obj + gPlugin);
        memset(p, 0, 12);
    }
    return obj;
}

// ---- custom pipelines (exe bring-up): pipeline ids 0x53f20098 (vertex colours), 0x53f2009a
// (vehicle), 0x53f2009c (building); per-material env-map data (plugin 0x943ff8, 0xc-byte pool
// entries, default 0xc8fc78), per-geometry extra colours (0x943fec), specular data (0x944000).
struct CEnvMatPool_5f4 {
    void Delete(void* object); // 0x5f4d40
    void* New();
    char* objects;
    unsigned char* flags;
    int size;
    int firstFree;
};
extern CEnvMatPool_5f4* gEnvMatPool_5f4;                                             // 0xc8fc88
extern int gDefaultEnvMat_5f4[3];                                                    // 0xc8fc78
extern int gPluginMatFx_d266ac;                                                      // 0xd266ac
extern int g_c8fb80;                                                                 // 0xc8fb80
extern int gPipeBuilding;                                                            // 0xc8fbc8
extern int gPipeVehicle_c8fc84;                                                      // 0xc8fc84
int GetPipelineId_5f(void* atomic);                                                  // 0x763d10
void SetPipelineId(void* atomic, int id);                                            // 0x763d30
int RpMatFXMaterialGetEffects(void* mat);                                            // 0x846970
void RpGeometryForAllMaterials_5f(void* geo, void* (*cb)(char*, void*), void* data); // 0x780f80
void RpGeometryLockUnlock_5f(void* geo, int flags);                                  // 0x78d0b0
void* DuplicateEnvMat_5f50e0(int** slot);
void SetEnvMapTexture_5f5d90(char* mat, int tex);

void* RwMalloc_5f28(int size, int hint);       // 0x778660
int RwStreamRead(void* s, void* buf, int len); // 0x8211e0
void RwFree_5f2(void* p);                      // 0x778680
// frees the night and day colours
// 0x5f27c0
void* Func_5f27c0(char* geo) {
    void* night = *(void**)(gPlugin + geo);
    if (night) {
        RwFree_5f2(night);
        *(void**)(gPlugin + geo) = 0;
    }
    void* day = *(void**)(gPlugin + 4 + geo);
    if (day) {
        RwFree_5f2(day);
        *(void**)(gPlugin + 4 + geo) = 0;
    }
    return geo;
}

void* Func_821340(void* stream, const void* data, int size); // 0x821340

// 0x5f2820
void* Func_5f2820(void* stream, int, const char* geometry) {
    const void* const* colours = *(const void* const**)(gPlugin + geometry);
    Func_821340(stream, colours, 4);
    if (*colours)
        Func_821340(stream, *colours, *(const int*)(geometry + 0x14) * 4);
    return stream;
}

// 0x5f2860
int Func_5f2860(const char* geometry) {
    if (!geometry)
        return 0;
    return *(const int*)(geometry + 0x14) * 8 + 4;
}

// extra vertex colours read: a flag, then the night colours; the day colours start as the prelit ones
// 0x5f2880
void* ReadExtraColours_5f2880(void* s, int, char* geo) {
    int* p = (int*)(gPlugin + (intptr_t)geo);
    char* g = geo;
    RwStreamRead(s, &geo, 4); // the flag goes into the geo slot
    if (geo) {
        p[0] = (intptr_t)RwMalloc_5f28(*(int*)(g + 0x14) * 4, 0);
        p[1] = (intptr_t)RwMalloc_5f28(*(int*)(g + 0x14) * 4, 0);
        *(float*)&p[2] = 1.0f;
        RwStreamRead(s, (void*)p[0], *(int*)(g + 0x14) * 4);
        unsigned char* pre = *(unsigned char**)(g + 0x30);
        int nv = *(int*)(g + 0x14);
        if (pre) {
            unsigned char* d = *(unsigned char**)(gPlugin + 4 + (intptr_t)g);
            for (int i = 0; i < nv; i++) {
                d[i * 4 + 0] = pre[i * 4 + 0];
                d[i * 4 + 2] = pre[i * 4 + 2];
                d[i * 4 + 1] = pre[i * 4 + 1];
                d[i * 4 + 3] = pre[i * 4 + 3];
            }
        }
    }
    return s;
}

// extra vertex colours of the geometry (night colours)
// 0x5f2940
int GetExtraColours_5f2940(char* geo) { return *(int*)(gPlugin + geo); }

// 0x5f2960
int Func_5f2960(int a0) { return gPlugin + a0 + 8; }

// 0x5f2a50
float GetEnvMapScaleX_5f2a50(const char* material) {
    const signed char* env = *(const signed char**)(gPlugin_943ff8 + material);
    if (!env)
        return 0.0f;
    return (float)(env[0] * 0.125);
}

// 0x5f2a80
float GetEnvMapScaleY_5f2a80(const char* material) {
    const signed char* env = *(const signed char**)(gPlugin_943ff8 + material);
    if (!env)
        return 0.0f;
    return (float)(env[1] * 0.125);
}

// 0x5f2af0
float GetEnvMapTranslationX_5f2af0(const char* material) {
    const signed char* env = *(const signed char**)(gPlugin_943ff8 + material);
    if (!env)
        return 0.0f;
    return (float)(env[2] * 0.125);
}

// 0x5f2b20
float GetEnvMapTranslationY_5f2b20(const char* material) {
    const signed char* env = *(const signed char**)(gPlugin_943ff8 + material);
    if (!env)
        return 0.0f;
    return (float)(env[3] * 0.125);
}

// 0x5f2ba0
float GetEnvMapShininess_5f2ba0(const char* material) {
    const unsigned char* env = *(const unsigned char**)(gPlugin_943ff8 + material);
    if (!env)
        return 0.0f;
    return (float)(env[4] * 0.003921568859368563);
}

// 0x5f2bd0
int Func_5f2bd0() {
    g_c8fb80 = (intptr_t)CreatePipeline_5f24d0();
    return g_c8fb80 != 0;
}

// material setup for the building pipelines: env map texture from matfx (flagged as wrap), and
// flag 1 when the material has an env map with a non-zero coefficient
static void SetupEnvMaterial_5f2(char* mat) {
    *(int*)(mat + 0x10) = 0;
    if (RpMatFXMaterialGetEffects(mat) == 2) {
        int* e = (int*)DuplicateEnvMat_5f50e0((int**)(gPlugin_943ff8 + mat));
        if (e) {
            int tex = *(int*)(*(char**)(gPluginMatFx_d266ac + mat) + 4);
            e[2] = tex;
            if (tex)
                *(short*)(tex + 0x50) = 0x1102;
        }
    }
    char* e = *(char**)(gPlugin_943ff8 + mat);
    unsigned f = 0;
    if (e && (unsigned char)e[4] * 0.003921568859368563f != 0.0f && *(int*)(e + 8))
        f = 1;
    *(unsigned*)(mat + 0x10) = (*(unsigned*)(mat + 0x10) & 0xfffffff8) | f;
}
// 0x5f2bf0
void* SetupVcolMaterialCB_5f2bf0(char* mat, void*) {
    SetupEnvMaterial_5f2(mat);
    return mat;
}

// 0x5f2c90
char* SetVcolPipeline_5f2c90(char* atomic) {
    void* geo = *(void**)(atomic + 0x18);
    RpGeometryForAllMaterials_5f(geo, SetupVcolMaterialCB_5f2bf0, 0);
    RpGeometryLockUnlock_5f(geo, 8);
    *(int*)(atomic + 0x6c) = g_c8fb80;
    SetPipelineId(atomic, 0x53f20098);
    return atomic;
}

// re-blends an atomic of the vertex-colour pipeline when the balance moved by more than 0.01: at once
// in its 1/16 frame slot (by address), when every atomic is due, when forced, or when it moved > 0.3
// 0x5f2cd0
void SetupAtomicPipeline(char* atomic, int force) {
    if (!atomic || g_c8fb80 != *(int*)(atomic + 0x6c))
        return;
    float d = fabs(*(float*)(*(char**)(atomic + 0x18) + 8 + gPlugin) - g_943ff0);
    if (!(d > 0.01f) && !force)
        return;
    if (((uintptr_t)atomic / 0x70 & 0xf) == (unsigned)g_c8fb78 || g_c8fb7c || force) {
        Func_5f25d0(atomic, g_943ff0);
        return;
    }
    if (d > 0.3f)
        Func_5f25d0(atomic, g_943ff0);
}

// 0x5f2da0
int Func_5f2da0(int a0, int* p1) {
    SetupAtomicPipeline(a0, *p1);
    return a0;
}

// 0x5f2dc0
void SetupClumpAtomicPipelines_5f2dc0(int clump, int pipeline) {
    RpClumpForAllAtomics_77e360(clump, (intptr_t)Func_5f2da0, (intptr_t)&pipeline);
}

// Plugin 0x253f2f9 (0xc bytes) with stream callbacks.
// 0x5f2de0
int Func_5f2de0() {
    gPlugin = -1;
    gPlugin = Func_781560(0xc, 0x253f2f9, Func_5f27a0, Func_5f27c0, 0);
    if (gPlugin != -1 && Func_781590(0x253f2f9, Func_5f2880, Func_5f2820, Func_5f2860) < 0)
        gPlugin = -1;
    return gPlugin != -1;
}

// 0x5f2e80
void Func_5f2e80() {
    if (gPipeBuilding) {
        Func_83a070((void*)gPipeBuilding);
        gPipeBuilding = 0;
    }
}

// Pipeline with callbacks 0x5f3260 / 0x5f3290; plugin id 0x53f2009c.
// 0x5f3560
void* CreatePipeline_5f3560() {
    char* pipe = (char*)Func_83a000();
    void** def = (void**)Func_78cad0();
    if (pipe) {
        void* locked = Func_83b1e0(pipe);
        if (locked && Func_83b430(locked, 0, def, 0) && Func_83a790(locked)) {
            void* node = Func_83b380(pipe, *def, 0, 0);
            Func_78bb70(node, Func_78bb80(node));
            Func_78bb90(node, Func_5f3260);
            Func_78bbd0(node, Func_5f3290);
            *(unsigned*)(pipe + 0x2c) = 0x53f2009c;
            *(unsigned*)(pipe + 0x30) = 0x53f2009c;
            return pipe;
        }
        Func_83a070(pipe);
    }
    return 0;
}

// 0x5f3850
int Func_5f3850() {
    gPipeBuilding = (intptr_t)CreatePipeline_5f3560();
    return gPipeBuilding != 0;
}

// 0x5f3870
void* SetupBuildingMaterialCB_5f3870(char* mat, void*) {
    SetupEnvMaterial_5f2(mat);
    return mat;
}
// 0x5f3910
char* SetBuildingPipeline_5f3910(char* atomic) {
    RpGeometryForAllMaterials_5f(*(void**)(atomic + 0x18), SetupBuildingMaterialCB_5f3870, 0);
    *(int*)(atomic + 0x6c) = gPipeBuilding;
    SetPipelineId(atomic, 0x53f2009c);
    return atomic;
}
// geometries with extra colours get the vertex-colour pipeline, others the building one
int GetExtraColours_5f2940_alias(char* geo);          // 0x5f2940 (alias: the definition above would be inlined)
char* SetVcolPipeline_5f2c90_alias(char* atomic);     // 0x5f2c90 (alias: keeps the call)
char* SetBuildingPipeline_5f3910_alias(char* atomic); // 0x5f3910 (alias: keeps the call)
// 0x5f39d0
void SetupBuildingAtomic(char* atomic) {
    char* geo = *(char**)(atomic + 0x18);
    if (GetExtraColours_5f2940_alias(geo) && *(int*)(geo + 0x30)) {
        SetVcolPipeline_5f2c90_alias(atomic);
        return;
    }
    SetBuildingPipeline_5f3910_alias(atomic);
}
// a building atomic: already on a building pipeline, or has extra colours and prelit colours
int GetExtraColours_5f2940_alias(char* geo); // 0x5f2940 (alias: the definition above would be inlined)
// 0x5f3a10
int IsBuildingAtomic(char* atomic) {
    int id = GetPipelineId_5f(atomic);
    char* geo = *(char**)(atomic + 0x18);
    if (id == 0x53f2009c || id == 0x53f20098)
        return 1;
    return GetExtraColours_5f2940_alias(geo) && *(int*)(geo + 0x30);
}

// 0x5f3950
void Func_5f3950(float a0) { g_943ff0 = a0; }

// 0x5f3960
void Func_5f3960(float a0) { g_943ff0 = a0; }

// 0x5f3990
int Func_5f3990() {
    if (!Func_5f3850())
        return 0;
    return Func_5f2bd0() != 0;
}

// 0x5f39b0
void Func_5f39b0() {
    Func_5f2e80();
    Func_5f1d60();
}

// 0x5f39c0
int Func_5f39c0() { return Func_5f2de0() != 0; }

extern unsigned short gClockSeconds; // 0xbfd4c4 clock seconds
extern unsigned char gClockMinutes;  // 0xbfd4c6 clock minutes
extern unsigned char gClockHours;    // 0xbfd4c7 clock hours
// day/night balance from the clock: 1 before 6:00, fading to 0 by 7:00, 0 until 20:00, back to 1 by 21:00
// an inline helper returning float gives the original's rounding through a stack slot
static __forceinline float DayNightBalance_5f3() {
    float t = gClockMinutes + ((gClockHours << 4) - gClockHours) * 4 + gClockSeconds / 60.0;
    if (!(t < 360.0f)) {
        if (t < 420.0)
            return (420.0 - t) / 60.0;
        if (t < 1200.0f)
            return 0.0f;
        if (t < 1260.0f)
            return 1.0 - (1260.0 - t) / 60.0;
    }
    return 1.0f;
}
// 0x5f3a60
void Func_5f3a60() {
    float r = DayNightBalance_5f3();
    g_943ff0 = r;
}

void Func_5f3a60_alias();       // 0x5f3a60 (alias: the definition above would be inlined)
void Func_5f25b0_alias(int a0); // 0x5f25b0 (alias)
// 0x5f3b40
void Func_5f3b40() {
    Func_5f3a60_alias();
    Func_5f25b0_alias(0);
}

// 0x5f3b50
int Func_5f3b50(CMaterialPipeParam_5f1bc0* p0) { return p0->field_10; }

// 0x5f3b60
void Func_5f3b60(CMaterialPipeParam_5f1bc0* p0, int a1) { p0->field_10 = a1; }

// 0x5f3b70
bool Func_5f3b70(CPipeObjectKind_5f3b70* p0) { return p0->field_10 == 120; }

void* RwFrameGetLTM(void* frame); // 0x8251a0
extern char* g_d23664_5f4;        // 0xd23664 (+8: the frame counter, a short)
static inline float* AtomicLTM_5f4(char* atomic) {
    char* clump = *(char**)(atomic + 0x3c);
    return (float*)RwFrameGetLTM(clump ? *(void**)(clump + 4) : *(void**)(atomic + 4));
}
// the env-map texture offsets from the atomic's position modulo the env data's tile size
// (bytes +2 / +3 * 0.125 * 50). In the original env is in eax, the atomic in ecx and out in esi
// (only 0x5f5490 calls it), here plain arguments.
// 0x5f3fd0
static int Func_5f3fd0(signed char* env, char* atomic, float* out) {
    float sx = (float)(env[2] * 0.125) * 50.0f;
    float sy = (float)(env[3] * 0.125) * 50.0f;
    char* clump = *(char**)(atomic + 0x3c);
    float* m;
    if (clump)
        m = (float*)RwFrameGetLTM(*(void**)(clump + 4));
    else
        m = (float*)RwFrameGetLTM(*(void**)(atomic + 4));
    struct V3 {
        float x, y, z;
    } pos = *(V3*)(m + 12); // the original copies the 3 floats
    float px = pos.x, py = pos.y;
    out[0] = -((px - (float)((int)(px / sx) * sx)) / sx);
    out[1] = -((py - (float)((int)(py / sy) * sy)) / sy);
    return true;
}

static inline float Tri_5f4(float p, float size) {
    int i = (int)(p / size);
    float f = fabsf((float)((float)(i * size) - p) / size);
    return (i & 1) ? f : 1.0f - f;
}
// the "moving" env-map offset: state (phase, last x, last y) advances once a frame by how far the
// triangle-wave position moved, backwards when moving against the matrix's up row; out = (-phase,
// the at row's x + y clamped to 0..0.1, flipped when at.z < 0). In the original state is in ebx, env
// in edi and the atomic in ecx (only 0x5f5490 calls it), here plain arguments.
// 0x5f40a0
static bool Func_5f40a0(char* atomic, float* out, float* state, signed char* env) {
    float* m = AtomicLTM_5f4(atomic);
    float sx = (float)(env[2] * 0.125) * 50.0f;
    float sy = (float)(env[3] * 0.125) * 50.0f;
    float px = m[12], py = m[13];
    float phase = state[0];
    short frame = *(short*)(g_d23664_5f4 + 8);
    if (*(short*)(env + 6) != frame) {
        *(short*)(env + 6) = frame;
        float sumNew = Tri_5f4(py, sy) + Tri_5f4(px, sx);
        float lastX = state[1], lastY = state[2];
        float sumOld = Tri_5f4(lastY, sy) + Tri_5f4(lastX, sx);
        CVector d = {px - lastX, py - lastY, 0.0f};
        bool forward = true;
        if (0.0f < d.x * d.x + d.y * d.y + 0.0f * 0.0f) {
            CVector up = {m[4], m[5], m[6]};
            d.Normalise();
            up.Normalise();
            if (d.x * up.x + up.y * d.y + d.z * up.z < 0.0f)
                forward = false;
        }
        if (forward) {
            phase = fabsf(sumOld - sumNew) + phase;
            if (!(phase < 1.0f))
                phase = (float)(phase - 1.0);
        } else {
            phase = phase - fabsf(sumOld - sumNew);
            if (phase < 0.0f)
                phase = (float)(phase + 1.0);
        }
        state[0] = phase;
        state[1] = px;
        state[2] = py;
    }
    float v = m[9] + m[8];
    if (!(v < 0.1))
        v = 0.1f;
    if (!(0.0f < v))
        v = 0.0f;
    if (m[10] < 0.0f)
        v = 1.0f - v;
    out[0] = -phase;
    out[1] = v;
    return true;
}

extern float gLight_c8fc10[26]; // 0xc8fc10 a D3DLIGHT9 (0x68 bytes) as floats
extern char* gDirLight_5f4;     // 0xd13c44 RpLight (+4 its frame)
// 0x5f3260
int Func_5f3260(void* atomic, char* object, int (*callback)(void*, char*, int)) {
    if (callback && !callback(atomic, object + 0x18, 1))
        return 0;
    return 1;
}

// 0x5f3fa0
int Func_5f3fa0(void* atomic, char* object, int (*callback)(void*, char*, int)) {
    if (callback && !callback(atomic, object + 0x18, 1))
        return 0;
    return 1;
}

// 0x5f36d0
float GetEnvMapScaleX_5f36d0(const char* material) {
    const signed char* env = *(const signed char**)(gPlugin_943ff8 + material);
    if (!env)
        return 0.0f;
    return (float)(env[0] * 0.125);
}

// 0x5f3700
float GetEnvMapScaleY_5f3700(const char* material) {
    const signed char* env = *(const signed char**)(gPlugin_943ff8 + material);
    if (!env)
        return 0.0f;
    return (float)(env[1] * 0.125);
}

// 0x5f3770
float GetEnvMapTranslationX_5f3770(const char* material) {
    const signed char* env = *(const signed char**)(gPlugin_943ff8 + material);
    if (!env)
        return 0.0f;
    return (float)(env[2] * 0.125);
}

// 0x5f37a0
float GetEnvMapTranslationY_5f37a0(const char* material) {
    const signed char* env = *(const signed char**)(gPlugin_943ff8 + material);
    if (!env)
        return 0.0f;
    return (float)(env[3] * 0.125);
}

// 0x5f3820
float GetEnvMapShininess_5f3820(const char* material) {
    const unsigned char* env = *(const unsigned char**)(gPlugin_943ff8 + material);
    if (!env)
        return 0.0f;
    return (float)(env[4] * 0.003921568859368563);
}

// the directional light 0xc8fc10 from the RW directional light's frame "at" (normalised), fixed colours
// 0x5f4440
void Func_5f4440() {
    memset(gLight_c8fc10, 0, 0x68);
    char* frame = *(char**)(gDirLight_5f4 + 4);
    CVector d = *(CVector*)(frame + 0x30);
    d.Normalise();
    gLight_c8fc10[16] = d.x;      // +0x40 Direction
    *(int*)&gLight_c8fc10[0] = 3; // D3DLIGHT_DIRECTIONAL
    gLight_c8fc10[17] = d.y;
    gLight_c8fc10[18] = d.z;
    gLight_c8fc10[3] = gLight_c8fc10[2] = gLight_c8fc10[1] = 0.25f; // +0x4 Diffuse
    gLight_c8fc10[4] = 1.0f;
    gLight_c8fc10[11] = gLight_c8fc10[10] = gLight_c8fc10[9] = 0.75f; // +0x24 Ambient
    gLight_c8fc10[12] = 1.0f;
    gLight_c8fc10[7] = gLight_c8fc10[6] = gLight_c8fc10[5] = 0.65f; // +0x14 Specular
    gLight_c8fc10[8] = 1.0f;
    gLight_c8fc10[19] = 1000.0f; // +0x4c Range
    gLight_c8fc10[20] = 0.0f;
    gLight_c8fc10[22] = 0.0f;
    gLight_c8fc10[23] = 0.0f;
    gLight_c8fc10[21] = 1.0f;
}

// Device caps check for the effect: D3DCAPS9 +0x94 > 1, +0x98 >= 2, bits 13 and 24 of +0x90, then
// bit 9 of +0x38 (TextureOpCaps / blend stages / caps; raw offsets).
// 0x5f4530 target: ?Func_5f4530@@YAHXZ
__declspec(noinline) int Func_5f4530() {
    unsigned* c = (unsigned*)Func_82f570();
    if ((int)c[0x94 / 4] > 1) {
        bool ge2 = c[0x98 / 4] >= 2;
        unsigned v = c[0x90 / 4];
        unsigned b24 = (v >> 24) & 1;
        unsigned b13 = (v >> 13) & 1;
        if (ge2 && b13 && b24)
            return (unsigned char)(c[0x38 / 4] >> 9) & 1;
    }
    return 0;
}

// 0x5f45c0
float GetEnvMapScaleX_5f45c0(const char* material) {
    const signed char* env = *(const signed char**)(gPlugin_943ff8 + material);
    if (!env)
        return 0.0f;
    return (float)(env[0] * 0.125);
}

// 0x5f45f0
float GetEnvMapScaleY_5f45f0(const char* material) {
    const signed char* env = *(const signed char**)(gPlugin_943ff8 + material);
    if (!env)
        return 0.0f;
    return (float)(env[1] * 0.125);
}

// 0x5f4620
float GetEnvMapTranslationX_5f4620(const char* material) {
    const signed char* env = *(const signed char**)(gPlugin_943ff8 + material);
    if (!env)
        return 0.0f;
    return (float)(env[2] * 0.125);
}

// 0x5f4650
float GetEnvMapTranslationY_5f4650(const char* material) {
    const signed char* env = *(const signed char**)(gPlugin_943ff8 + material);
    if (!env)
        return 0.0f;
    return (float)(env[3] * 0.125);
}

// 0x5f4680
float GetEnvMapShininess_5f4680(const char* material) {
    const unsigned char* env = *(const unsigned char**)(gPlugin_943ff8 + material);
    if (!env)
        return 0.0f;
    return (float)(env[4] * 0.003921568859368563);
}

// 0x5f4720
void SetSpecularity_5f4720(char* material, float value) {
    float* spec = *(float**)(gPlugin_944000 + material);
    if (spec)
        *spec = value;
}

// 0x5f4740
float GetSpecularity_5f4740(const char* material) {
    const float* spec = *(const float**)(gPlugin_944000 + material);
    if (!spec)
        return 0.0f;
    return *spec;
}

// 0x5f4760
CustomEnvMapPipeMaterialData* Func_5f4760(CustomEnvMapPipeMaterialData* p0) {
    p0->scaleX = 8;
    p0->scaleY = 8;
    p0->transScaleX = 8;
    p0->transScaleY = 8;
    p0->shininess = 255;
    p0->field_8 = 0;
    p0->renderFrameCount = 0;
    return p0;
}

extern char gDefaultEnvMat_c8fc78[]; // 0xc8fc78
// 0x5f4780
void* Func_5f4780(void* obj, int offset, int) {
    *(char**)((char*)obj + offset) = gDefaultEnvMat_c8fc78;
    return obj;
}
struct CEnvMatFile_5f4 {
    float scaleX, scaleY, transX, transY, shininess;
    int texture;
};
// env-map data from the file form: scales * 8, shininess * 255, the texture
// 0x5f47a0
void PackEnvMat_5f47a0(const CEnvMatFile_5f4* f, unsigned char* out) {
    out[0] = (unsigned char)(int)(f->scaleX * 8.0);
    out[1] = (unsigned char)(int)(f->scaleY * 8.0);
    out[2] = (unsigned char)(int)(f->transX * 8.0);
    out[3] = (unsigned char)(int)(f->transY * 8.0);
    out[4] = (unsigned char)(int)(f->shininess * 255.0);
    *(int*)(out + 8) = f->texture;
    *(short*)(out + 6) = 0;
}

// 0x5f4910
void* Func_5f4910(void* obj, int offset, int) {
    *(int*)((char*)obj + offset) = 0;
    return obj;
}
// 0x5f4930
void* Func_5f4930(void* obj, int, int) {
    *(int*)((char*)obj + gPlugin_944000) = 0;
    return obj;
}

// 0x5f48e0
int Func_5f48e0(int data) { return data ? 0x18 : 0; }

// 0x5f48f0
CVector* Func_5f48f0(CVector* p0) {
    p0->x = 0.0f;
    p0->z = 0.0f;
    p0->y = 0.0f;
    return p0;
}

// The flag accessors of the three pools (env map material, env map atmosphere, spec map material), as explicit
// instantiations (see unit_5bfb00.cpp). Which triplet belongs to which pool is assumed (the bodies are identical):
// the pools' order of construction (0x5f4c40, 0x5f4d70, 0x5f4ea0).
// 0x5f49f0 target: ?GetId@?$ObjectPool@UCEnvMatDataAlloc_8535ae@@@@QAEHH@Z
template int ObjectPool<CEnvMatDataAlloc_8535ae>::GetId(int i);

// 0x5f4a10 target: ?SetFreeAt@?$ObjectPool@UCEnvMatDataAlloc_8535ae@@@@QAEXH_N@Z
template void ObjectPool<CEnvMatDataAlloc_8535ae>::SetFreeAt(int i, bool v);

// 0x5f4a40 target: ?SetIdAt@?$ObjectPool@UCEnvMatDataAlloc_8535ae@@@@QAEXHE@Z
template void ObjectPool<CEnvMatDataAlloc_8535ae>::SetIdAt(int i, unsigned char id);

// 0x5f4a80 target: ?GetId@?$ObjectPool@UCEnvAtmDataAlloc_8535ae@@@@QAEHH@Z
template int ObjectPool<CEnvAtmDataAlloc_8535ae>::GetId(int i);

// 0x5f4aa0 target: ?SetFreeAt@?$ObjectPool@UCEnvAtmDataAlloc_8535ae@@@@QAEXH_N@Z
template void ObjectPool<CEnvAtmDataAlloc_8535ae>::SetFreeAt(int i, bool v);

// 0x5f4ad0 target: ?SetIdAt@?$ObjectPool@UCEnvAtmDataAlloc_8535ae@@@@QAEXHE@Z
template void ObjectPool<CEnvAtmDataAlloc_8535ae>::SetIdAt(int i, unsigned char id);

// 0x5f4b10 target: ?GetId@?$ObjectPool@UCSpecMatDataAlloc_8535ae@@@@QAEHH@Z
template int ObjectPool<CSpecMatDataAlloc_8535ae>::GetId(int i);

// 0x5f4b30 target: ?SetFreeAt@?$ObjectPool@UCSpecMatDataAlloc_8535ae@@@@QAEXH_N@Z
template void ObjectPool<CSpecMatDataAlloc_8535ae>::SetFreeAt(int i, bool v);

// 0x5f4b60 target: ?SetIdAt@?$ObjectPool@UCSpecMatDataAlloc_8535ae@@@@QAEXHE@Z
template void ObjectPool<CSpecMatDataAlloc_8535ae>::SetIdAt(int i, unsigned char id);

// These six pools free their arrays with the scalar operator delete (0x8534bd) where the generic
// ObjectPool::Flush (Pool.h) calls the array one (0x8533b5): same body, other callee.
#define FLUSH_SCALAR_DELETE(T)  \
    template <>                 \
    struct PoolFreesScalar<T> { \
        enum { value = 1 };     \
    };                          \
    template void ObjectPool<T>::Flush();

// Pool constructors (all slots free; the name is unused).
// 0x5f4b80 target: ?Flush@?$ObjectPool@UPoolSlot_5f4b80@@@@QAEXXZ
struct PoolSlot_5f4b80;
FLUSH_SCALAR_DELETE(PoolSlot_5f4b80)

// 0x5f4bc0 target: ?Flush@?$ObjectPool@UPoolSlot_5f4bc0@@@@QAEXXZ
struct PoolSlot_5f4bc0;
FLUSH_SCALAR_DELETE(PoolSlot_5f4bc0)

// 0x5f4c00 target: ?Flush@?$ObjectPool@UPoolSlot_5f4c00@@@@QAEXXZ
struct PoolSlot_5f4c00;
FLUSH_SCALAR_DELETE(PoolSlot_5f4c00)

// 0x5f4c40
CPool_5f4c40::CPool_5f4c40(int n, const char* name) {
    objects = new CEnvMatDataAlloc_8535ae[n];
    flags = reinterpret_cast<PoolFlags*>(new CPoolFlagStorage_8535ae[n]);
    ownsArrays = true;
    size = n;
    firstFree = -1;
    for (int i = 0; n > i; i++) {
        flags[i].free = 1;
        flags[i].id = 0;
    }
}

// pool New (see include/Pool.h)
// 0x5f4ca0 target: ?Flush@?$ObjectPool@UPoolSlot_5f4ca0@@@@QAEXXZ
struct PoolSlot_5f4ca0;
FLUSH_SCALAR_DELETE(PoolSlot_5f4ca0)

// 0x5f4ce0
void* CEnvMatPool_5f4::New() {
    struct Slot {
        char data[12];
    };
    ObjectPool<Slot>* pool = reinterpret_cast<ObjectPool<Slot>*>(this);
    bool wrapped = false;
    do {
        if (++firstFree == size) {
            firstFree = 0;
            if (wrapped)
                return 0;
            wrapped = true;
        }
    } while (!PoolIsFree(pool, firstFree));
    PoolSetFree(pool, firstFree, false);
    PoolSetId(pool, firstFree, PoolGetId(pool, firstFree) + 1);
    return objects + firstFree * 12;
}

// 0x5f4d40
void CEnvMatPool_5f4::Delete(void* object) {
    int index = ((char*)object - objects) / 12;
    flags[index] |= 0x80;
    if (index < firstFree)
        firstFree = index;
}

// 0x5f4d70
CPool_5f4d70::CPool_5f4d70(int n, const char* name) {
    objects = new CEnvAtmDataAlloc_8535ae[n];
    flags = reinterpret_cast<PoolFlags*>(new CPoolFlagStorage_8535ae[n]);
    ownsArrays = true;
    size = n;
    firstFree = -1;
    for (int i = 0; n > i; i++) {
        flags[i].free = 1;
        flags[i].id = 0;
    }
}

struct CEnvAtmPool_5f4 {
    void Delete(void* object); // 0x5f4e70
    void* New();
    char* objects;
    unsigned char* flags;
    int size;
    int firstFree;
};
extern CEnvAtmPool_5f4* gEnvAtmPool_5f4; // 0xc8fc8c
// pool New (see include/Pool.h)
// 0x5f4dd0 target: ?Flush@?$ObjectPool@UPoolSlot_5f4dd0@@@@QAEXXZ
struct PoolSlot_5f4dd0;
FLUSH_SCALAR_DELETE(PoolSlot_5f4dd0)

// 0x5f4e10
void* CEnvAtmPool_5f4::New() {
    struct Slot {
        char data[12];
    };
    ObjectPool<Slot>* pool = reinterpret_cast<ObjectPool<Slot>*>(this);
    bool wrapped = false;
    do {
        if (++firstFree == size) {
            firstFree = 0;
            if (wrapped)
                return 0;
            wrapped = true;
        }
    } while (!PoolIsFree(pool, firstFree));
    PoolSetFree(pool, firstFree, false);
    PoolSetId(pool, firstFree, PoolGetId(pool, firstFree) + 1);
    return objects + firstFree * 12;
}

// 0x5f4e70
void CEnvAtmPool_5f4::Delete(void* object) {
    int index = ((char*)object - objects) / 12;
    flags[index] |= 0x80;
    if (index < firstFree)
        firstFree = index;
}

// 0x5f4ea0
CPool_5f4ea0::CPool_5f4ea0(int n, const char* name) {
    objects = new CSpecMatDataAlloc_8535ae[n];
    flags = reinterpret_cast<PoolFlags*>(new CPoolFlagStorage_8535ae[n]);
    ownsArrays = true;
    size = n;
    firstFree = -1;
    for (int i = 0; n > i; i++) {
        flags[i].free = 1;
        flags[i].id = 0;
    }
}

void* Func_83a000();                                                                // 0x83a000
void* Func_83b1e0(void* pipe);                                                      // 0x83b1e0
void* Func_78cad0();                                                                // 0x78cad0
void* Func_83b430(void* locked, int a, void* node, int b);                          // 0x83b430
void* Func_83a790(void* locked);                                                    // 0x83a790
void* Func_83b380(void* pipe, void* name, int a, int b);                            // 0x83b380
int Func_78bb80(void* node);                                                        // 0x78bb80
void Func_78bb70(void* node, int a);                                                // 0x78bb70
void Func_78bb90(void* node, void* cb);                                             // 0x78bb90
void Func_78bbd0(void* node, void* cb);                                             // 0x78bbd0
void Func_83a070(void* pipe);                                                       // 0x83a070: pipeline destroy
int Func_5f3fa0(void*, char*, int (*)(void*, char*, int));                          // 0x5f3fa0
void Func_5f5490(char* repEntry, char* atomic, unsigned char type, unsigned flags); // 0x5f5490
int Func_5f4530();                                                                  // 0x5f4530: device supports the effect?

struct CSpecPool_5f4 {
    void* New();
    char* objects;
    unsigned char* flags;
    int size;
    int firstFree;
    void Delete(char* object) {
        int index = (int)(object - objects) >> 3;
        flags[index] |= 0x80;
        if (index < firstFree)
            firstFree = index;
    }
};
extern CSpecPool_5f4* gSpecPool_5f4; // 0xc8fc90
// pool New (see include/Pool.h)
// 0x5f4f00 target: ?Flush@?$ObjectPool@UPoolSlot_5f4f00@@@@QAEXXZ
struct PoolSlot_5f4f00;
FLUSH_SCALAR_DELETE(PoolSlot_5f4f00)

// 0x5f4f40
void* CSpecPool_5f4::New() {
    struct Slot {
        char data[8];
    };
    ObjectPool<Slot>* pool = reinterpret_cast<ObjectPool<Slot>*>(this);
    bool wrapped = false;
    do {
        if (++firstFree == size) {
            firstFree = 0;
            if (wrapped)
                return 0;
            wrapped = true;
        }
    } while (!PoolIsFree(pool, firstFree));
    PoolSetFree(pool, firstFree, false);
    PoolSetId(pool, firstFree, PoolGetId(pool, firstFree) + 1);
    return objects + firstFree * 8;
}

// a private copy of the default env-map data for the material
// 0x5f50e0
void* DuplicateEnvMat_5f50e0(int** slot) {
    int* e = *slot;
    if (e == gDefaultEnvMat_5f4) {
        e = (int*)gEnvMatPool_5f4->New();
        *slot = e;
        if (!e)
            return 0;
        e[0] = gDefaultEnvMat_5f4[0];
        e[1] = gDefaultEnvMat_5f4[1];
        e[2] = gDefaultEnvMat_5f4[2];
    }
    return e;
}

// env-map material plugin destructor (the shared default stays)
// 0x5f5130
void* EnvMatDtor_5f5130(char* mat, int offset, int) {
    int* e = *(int**)(mat + offset);
    if (e != gDefaultEnvMat_5f4 && e) {
        CEnvMatPool_5f4* p = gEnvMatPool_5f4;
        int i = (int)((char*)e - p->objects) / 0xc;
        p->flags[i] |= 0x80;
        if (i < p->firstFree)
            p->firstFree = i;
        *(int**)(mat + offset) = 0;
    }
    return mat;
}
// copy
// 0x5f5190
void* EnvMatCopy_5f5190(char* dst, const char* src, int offset, int size) {
    void* s = *(void**)(src + offset);
    void* d = *(void**)(dst + offset);
    if (s) {
        if (!d) {
            d = gEnvMatPool_5f4->New();
            *(void**)(dst + offset) = d;
            if (!d) {
                *(int**)(dst + offset) = gDefaultEnvMat_5f4;
                return dst;
            }
        }
        memcpy(d, s, size);
    }
    return dst;
}

extern CPool_5f4c40* gEnvMatPool; // 0xc8fc88
// env-map material read: the default data is shared, anything else gets a pool entry
// 0x5f51f0
void* ReadEnvMat_5f51f0(void* s, int len, char* mat, int offset) {
    CEnvMatFile_5f4 f;
    int e[3];
    RwStreamRead(s, &f, len);
    PackEnvMat_5f47a0(&f, (unsigned char*)e);
    for (int i = 0; i < 3; i++)
        if (e[i] != gDefaultEnvMat_5f4[i]) {
            int* p = (int*)gEnvMatPool->New();
            *(int**)(mat + offset) = p;
            if (p) {
                p[0] = e[0];
                p[1] = e[1];
                p[2] = e[2];
                return s;
            }
            break;
        }
    *(int**)(mat + offset) = gDefaultEnvMat_5f4;
    return s;
}

void* RwTextureRead_5f54(const char* name, const char* mask); // 0x828300
// atomic env-map plugin destructor / copy
// 0x5f52d0
void* EnvAtmDtor_5f52d0(char* atomic, int offset, int) {
    char* e = *(char**)(atomic + offset);
    if (e) {
        CEnvAtmPool_5f4* p = gEnvAtmPool_5f4;
        int i = (int)(e - p->objects) / 0xc;
        p->flags[i] |= 0x80;
        if (i < p->firstFree)
            p->firstFree = i;
        *(void**)(atomic + offset) = 0;
    }
    return atomic;
}
// 0x5f5320
void* EnvAtmCopy_5f5320(char* dst, const char* src, int offset, int size) {
    void* s = *(void**)(src + offset);
    if (s) {
        void* d = *(void**)(dst + offset);
        if (!d) {
            d = gEnvAtmPool_5f4->New();
            *(void**)(dst + offset) = d;
            if (!d)
                return dst;
        }
        memcpy(d, s, size);
    }
    return dst;
}
void RwTextureDestroy(void* t); // 0x828060
// specular material plugin destructor / copy (the texture is shared, ref counted at +0x54)
// 0x5f5370
void* SpecMatDtor_5f5370(char* mat, int, int) {
    int off = gPlugin_944000;
    char* e = *(char**)(off + mat);
    if (e) {
        if (*(void**)(e + 4)) {
            RwTextureDestroy(*(void**)(e + 4));
            *(void**)(e + 4) = 0;
        }
        gSpecPool_5f4->Delete(e);
        *(void**)(off + mat) = 0;
    }
    return mat;
}
// 0x5f53d0
void* SpecMatCopy_5f53d0(char* dst, const char* src, int, int) {
    int* s = *(int**)(gPlugin_944000 + src);
    int** pd = (int**)(gPlugin_944000 + dst);
    int* d = *pd;
    if (s) {
        if (!d) {
            d = (int*)gSpecPool_5f4->New();
            *pd = d;
            if (!d)
                return dst;
        }
        *reinterpret_cast<float*>(d) = *reinterpret_cast<const float*>(s);
        int t = s[1];
        d[1] = t;
        if (t)
            (*(int*)(t + 0x54))++;
    }
    return dst;
}

// specular material read: level and texture name; an entry only for a non-zero level and a texture
// 0x5f5420
void* ReadSpecMat_5f5420(void* s, int len, char* mat) {
    float** p = (float**)(gPlugin_944000 + mat);
    struct {
        float level;
        char name[24];
    } f;
    void* t;
    struct SpecEntry {
        float level;
        void* texture;
    }* e; // pool entry: level, texture (+4)
    RwStreamRead(s, &f, len);
    if (f.level != 0.0f && (t = RwTextureRead_5f54(f.name, 0)) != 0 && (*p = (float*)(e = (SpecEntry*)gSpecPool_5f4->New())) != 0) {
        e->texture = t;
        e->level = f.level;
    }
    return s;
}

// The pipeline: one all-in-one node with two game callbacks; plugin id 0x53f2009a.
unsigned GetAtomicFlags(void* atomic);                                                             // 0x766a00 (pipeline flags: 0x2000/0x4000 no env map, bit 14)
void Func_82eeb0(int index, void* light);                                                          // 0x82eeb0 (RwD3D9SetLight)
void Func_82f0b0(int index, int enable);                                                           // 0x82f0b0 (RwD3D9EnableLight)
void Func_82ebe0(int state, void* matrix);                                                         // 0x82ebe0 (RwD3D9SetTransform)
extern CFxQuality gFx_5f5;                                                                         // 0xb125e0
extern char* gDirLight_5f5;                                                                        // 0xd13c44
extern float gEnvMatrix_c8fcd8[16];                                                                // 0xc8fcd8 texture matrix of the env map stage
extern float gEnvMatrix_c8fc98[16];                                                                // 0xc8fc98 texture matrix of the moving env map stage
bool Func_5f6350(float* surf, unsigned char* colour, unsigned flags, float specular, float power); // 0x5f6350
__declspec(noinline) int Func_5f6650();                                                            // 0x5f6650
// the vehicle pipeline's render callback: per mesh the env map (flag 1), the moving env map (flag 2,
// when the geometry flag 0x80), the specular light (flag 4, with the fx quality >= 2 or else by the
// flag), then the material (0x5f6350) and 0x5f6260 / 0x5f6200
// 0x5f5490
void Func_5f5490(char* repEntry, char* atomic, unsigned char type, unsigned flags) {
    float k = (float)(g_944004 * 1.850000023841858);
    int lighting = 0;
    unsigned geoFlags = *(unsigned*)(*(char**)(atomic + 0x18) + 8);
    char noEnv = (GetAtomicFlags(atomic) & 0x6000) != 0;
    char bit14 = (GetAtomicFlags(atomic) >> 14) & 1;
    Func_78b580(atomic, type);
    GetRenderState_830b70(0x89, &lighting);
    char lightOff = !(gDirLight_5f5[2] & 1) && bit14;
    int plain;
    if (!lighting && !(flags & 8)) {
        plain = 1;
        Func_8326c0(0, 0);
        SetRenderState(0x3c, 0xff000000);
        Func_830b90(0, 1, 3);
        Func_830b90(0, 3, 3);
        Func_830b90(0, 4, 3);
        Func_830b90(0, 6, 3);
    } else
        plain = 0;
    char* header = repEntry + 0x18;
    char* mesh = header + 0x40;
    if (*(int*)(header + 8))
        Func_82ea10(*(int*)(header + 8));
    Func_82e8e0(header + 0x10, *(int*)(header + 0x30));
    Func_82e7c0(*(int*)(header + 0x34));
    for (int n = *(int*)(header + 4); n > 0; n--, mesh += 0x24) {
        char* mat = *(char**)(mesh + 8);
        unsigned mflags = *(unsigned*)(mat + 0x10);
        signed char* env = *(signed char**)(mat + gPlugin_943ff8);
        char useEnv = (mflags & 1) && !noEnv;
        char useMoving = (mflags & 2) && !noEnv && ((geoFlags >> 7) & 1);
        char specOn;
        float spec, power;
        if (gFx_5f5.GetFxQuality() >= 2)
            specOn = (mflags >> 2) & 1;
        else
            specOn = (mflags & 4) && !noEnv;
        if (specOn && lighting && !lightOff) {
            float* sp = *(float**)(mat + gPlugin_944000);
            Func_82eeb0(1, gLight_c8fc10);
            Func_82f0b0(1, 1);
            spec = (sp[0] + sp[0]) * k;
            if (!(spec < 1.0f))
                spec = 1.0f;
            power = (float)(sp[0] * 100.0);
            SetRenderState(0x1d, 1);
            SetRenderState(0x8e, 0);
            SetRenderState(0x92, 0);
        } else {
            SetRenderState(0x1d, 0);
            spec = 0.0f;
            power = 0.0f;
        }
        Func_830b90(1, 1, 1);
        Func_830b90(2, 1, 1);
        if (useEnv && !lightOff) {
            (*(void (**)(int, int))(g_d23664 + 0x20))(2, 1);
            float off[2] = {0.0f, 0.0f};
            gEnvMatrix_c8fcd8[0] = (float)(env[0] * 0.125);
            gEnvMatrix_c8fcd8[5] = (float)(env[1] * 0.125);
            gEnvMatrix_c8fcd8[15] = 1.0f;
            gEnvMatrix_c8fcd8[10] = 1.0f;
            Func_5f3fd0(env, atomic, off);
            gEnvMatrix_c8fcd8[8] = off[0];
            gEnvMatrix_c8fcd8[9] = off[1];
            Func_82ebe0(0x11, gEnvMatrix_c8fcd8);
            Func_8326c0(*(int*)(env + 8), 1);
            int f = (int)((float)((unsigned char)env[4] * 0.003921568859368563) * 254.0 * k);
            if (f > 0xff)
                f = 0xff;
            unsigned c = (unsigned char)f;
            SetRenderState(0x3c, ((c | 0xffffff00) << 8 | c) << 8 | c);
            Func_830b90(1, 1, 0x19);
            Func_830b90(1, 0x1a, 1);
            Func_830b90(1, 2, 2);
            Func_830b90(1, 3, 3);
            Func_830b90(1, 4, 3);
            Func_830b90(1, 5, 2);
            Func_830b90(1, 6, 1);
            Func_830b90(1, 0xb, 0x10001);
            Func_830b90(1, 0x18, 0x103);
            Func_830b90(2, 1, 1);
        }
        if (useMoving && !lightOff) {
            (*(void (**)(int, int))(g_d23664 + 0x20))(2, 1);
            float off[2] = {0.0f, 0.0f};
            float** ps = (float**)(atomic + gPlugin_943ffc);
            if (!*ps) {
                float* st = (float*)gEnvAtmPool_5f4->New();
                *ps = st;
                if (st) {
                    st[0] = 0.0f;
                    st[2] = 0.0f;
                    st[1] = 0.0f;
                    Func_5f40a0(atomic, off, st, env);
                }
            } else
                Func_5f40a0(atomic, off, *ps, env);
            gEnvMatrix_c8fc98[15] = 1.0f;
            gEnvMatrix_c8fc98[10] = 1.0f;
            gEnvMatrix_c8fc98[5] = 1.0f;
            gEnvMatrix_c8fc98[0] = 1.0f;
            gEnvMatrix_c8fc98[8] = off[0];
            gEnvMatrix_c8fc98[9] = off[1];
            Func_82ebe0(0x11, gEnvMatrix_c8fc98);
            Func_8326c0(*(int*)(env + 8), 1);
            int a = (int)(k * 24.0);
            if (a > 0xff)
                a = 0xff;
            SetRenderState(0x3c, a << 24 | 0xffffff);
            Func_830b90(1, 1, 0xe);
            Func_830b90(1, 2, 2);
            Func_830b90(1, 3, 1);
            Func_830b90(1, 4, 3);
            Func_830b90(1, 5, 2);
            Func_830b90(1, 6, 1);
            Func_830b90(1, 0xb, 1);
            Func_830b90(1, 0x18, 2);
            Func_830b90(2, 1, 1);
        }
        SetAlpha(*(int*)(mesh + 0xc) == 0 && (unsigned char)(*(char**)(mesh + 8))[7] == 0xff ? 0 : 1);
        if (!plain) {
            if (lighting) {
                unsigned c = *(unsigned*)(*(char**)(mesh + 8) + 4);
                switch (c & 0xffffff) {
                    case 0xaf00ff:
                    case 0xc8ff00:
                    case 0xff00ff:
                    case 0xffff00:
                    case 0xff3c:
                    case 0x3cff:
                    case 0xafff:
                    case 0xffb9:
                        c = (unsigned)(unsigned char)(*(char**)(mesh + 8))[7] << 24; // the special (selectable) colours
                        break;
                }
                Func_5f6350((float*)(*(char**)(mesh + 8) + 0xc), (unsigned char*)&c, flags, spec, power);
            }
            Func_5f6260((CD3D9DrawRecord_5f6200*)header, (CD3D9DrawRecord_5f6200*)mesh, (char)flags, **(int**)(mesh + 8));
        } else
            Func_5f6200((CD3D9DrawRecord_5f6200*)header, (CD3D9DrawRecord_5f6200*)mesh);
        if (specOn && lighting) {
            SetRenderState(0x1d, 0);
            Func_82f0b0(1, 0);
        }
    }
    Func_5f6650();
    Func_830b90(1, 1, 1);
    Func_830b90(1, 4, 1);
    Func_830b90(1, 0xb, 1);
    Func_830b90(1, 0x18, 0);
}

// 0x5f5af0
void* CreateEnvMapPipeline() {
    char* pipe = (char*)Func_83a000();
    if (pipe) {
        void* locked = Func_83b1e0(pipe);
        if (locked) {
            void** def = (void**)Func_78cad0();
            if (Func_83a790(Func_83b430(locked, 0, def, 0))) {
                void* node = Func_83b380(pipe, *def, 0, 0);
                Func_78bb70(node, Func_78bb80(node));
                Func_78bb90(node, Func_5f3fa0);
                Func_78bbd0(node, Func_5f5490);
                *(unsigned*)(pipe + 0x2c) = 0x53f2009a;
                *(unsigned*)(pipe + 0x30) = 0x53f2009a;
                return pipe;
            }
        }
        Func_83a070(pipe);
    }
    return 0;
}

extern void* gEnvMapPipeline;      // 0xc8fc84
extern char gEnvMapState[0x68];    // 0xc8fc10
extern CPool_5f4c40* gEnvMatPool;  // 0xc8fc88
extern CPool_5f4d70* gEnvAtmPool;  // 0xc8fc8c
extern CPool_5f4ea0* gSpecMatPool; // 0xc8fc90

// 0x5f5b90
int Func_5f5b90() {
    gEnvMapPipeline = CreateEnvMapPipeline();
    if (!gEnvMapPipeline || !Func_5f4530())
        return 0;
    memset(gEnvMapState, 0, 0x68);
    gEnvMatPool = new CPool_5f4c40(0x1000, "CustomEnvMapPipeMatDataPool");
    gEnvAtmPool = new CPool_5f4d70(0x400, "CustomEnvMapPipeAtmDataPool");
    gSpecMatPool = new CPool_5f4ea0(0x1000, "CustomSpecMapPipeMaterialDataPool");
    return 1;
}

unsigned char* Func_82f570(); // 0x82f570 (RenderWare): the device's D3DCAPS9

// the material's env-map texture (from matfx, or tex); data without a texture or coefficient goes
// back to the default
// 0x5f5d90
void SetEnvMapTexture_5f5d90(char* mat, int tex) {
    int** slot = (int**)(gPlugin_943ff8 + mat);
    int* e = *slot;
    if (e == gDefaultEnvMat_5f4) {
        e = (int*)gEnvMatPool_5f4->New();
        *slot = e;
        if (!e)
            return;
        e[0] = gDefaultEnvMat_5f4[0];
        e[1] = gDefaultEnvMat_5f4[1];
        e[2] = gDefaultEnvMat_5f4[2];
    }
    if (!e)
        return;
    if (!tex) {
        int t = mat ? *(int*)(*(char**)(gPluginMatFx_d266ac + mat) + 4) : 0;
        e[2] = t;
        CEnvMatPool_5f4* p = gEnvMatPool_5f4;
        float coef = *(unsigned char*)(e + 1) * 0.003921568859368563;
        if (!t || coef == 0.0f) {
            int i = (int)((char*)e - p->objects) / 0xc;
            p->flags[i] |= 0x80;
            if (i < p->firstFree)
                p->firstFree = i;
            *slot = gDefaultEnvMat_5f4;
            e = gDefaultEnvMat_5f4;
        }
    } else
        e[2] = tex;
    if (e[2])
        *(short*)(e[2] + 0x50) = 0x1102;
}

// Plugins 0x253f2fc, 0x253f2f4, 0x253f2f6.
// 0x5f5ff0
int Func_5f5ff0() {
    gPlugin_943ff8 = Func_7823e0(4, 0x253f2fc, Func_5f4780, Func_5f5130, Func_5f5190);
    if (gPlugin_943ff8 < 0)
        return 0;
    if (Func_782410(0x253f2fc, Func_5f51f0, Func_5f48a0, Func_5f48e0) < 0) {
        gPlugin_943ff8 = -1;
        return 0;
    }
    gField_c8fc78.rgba = 0x08080808;
    gField_c8fc78.b4 = 0xff;
    gField_c8fc78.i8 = 0;
    gField_c8fc78.s6 = 0;
    gPlugin_943ffc = Func_780590(4, 0x253f2f4, Func_5f4910, Func_5f52d0, Func_5f5320);
    if (gPlugin_943ffc < 0)
        return 0;
    gPlugin_944000 = Func_7823e0(4, 0x253f2f6, Func_5f4930, Func_5f5370, Func_5f53d0);
    if (gPlugin_944000 < 0)
        return 0;
    if (Func_782410(0x253f2f6, Func_5f5420, Func_5f4950, Func_5f49c0) < 0) {
        gPlugin_944000 = -1;
        return 0;
    }
    return 1;
}

static __forceinline float EnvCoef_5f60(char* e) {
    float a = (unsigned char)e[4] * 0.003921568859368563;
    return a;
}
static __forceinline float SpecCoef_5f60(float* s) { return s[0]; }
// vehicle material: env map (flag 1, or 2 for "x..." textures), specular (flag 4)
// 0x5f60f0
void* SetupVehicleMaterialCB_5f60f0(char* mat, void*) {
    *(int*)(mat + 0x10) = 0;
    if (RpMatFXMaterialGetEffects(mat) == 2)
        SetEnvMapTexture_5f5d90(mat, 0);
    char* e = *(char**)(gPlugin_943ff8 + mat);
    unsigned f = 0;
    if (e) {
        float a = EnvCoef_5f60(e);
        if (a != 0.0f && e && *(int*)(e + 8)) {
            char* t = e ? *(char**)(e + 8) : e;
            f = (t[0x10] == 'x') + 1;
        }
    }
    float* s = *(float**)(gPlugin_944000 + mat);
    if (s) {
        float v = SpecCoef_5f60(s);
        if (v != 0.0f && s && *(int*)(s + 1))
            f |= 4;
    }
    *(unsigned*)(mat + 0x10) = (*(unsigned*)(mat + 0x10) & 0xfffffff8) | f;
    return mat;
}
// 0x5f61c0
char* SetVehiclePipeline_5f61c0(char* atomic) {
    RpGeometryForAllMaterials_5f(*(void**)(atomic + 0x18), SetupVehicleMaterialCB_5f60f0, 0);
    *(int*)(atomic + 0x6c) = gPipeVehicle_c8fc84;
    SetPipelineId(atomic, 0x53f2009a);
    return atomic;
}

// 0x5f6200
int Func_5f6200(CD3D9DrawRecord_5f6200* p0, CD3D9DrawRecord_5f6200* p1) {
    Func_82e840(0);
    Func_82e800(p1->field_10);
    if (p0->field_8) {
        return Func_82eb70(p0->field_c, p1->field_14, 0, p1->field_18, p1->field_1c, p1->field_20);
    }
    return Func_82ebb0(p0->field_c, p1->field_14, p1->field_20);
}

// 0x5f6260
int Func_5f6260(CD3D9DrawRecord_5f6200* p0, CD3D9DrawRecord_5f6200* p1, char a2, int a3) {
    if ((a2 & 132)) {
        Func_8326c0(a3, 0);
        Func_830b90(0, 1, 4);
        Func_830b90(0, 2, 2);
        Func_830b90(0, 3, 0);
        Func_830b90(0, 4, 4);
        Func_830b90(0, 5, 2);
        Func_830b90(0, 6, 0);
    } else {
        Func_8326c0(0, 0);
        Func_830b90(0, 1, 3);
        Func_830b90(0, 3, 0);
        Func_830b90(0, 4, 3);
        Func_830b90(0, 6, 0);
    }
    Func_82e840(0);
    Func_82e800(p1->field_10);
    if (p0->field_8) {
        return Func_82eb70(p0->field_c, p1->field_14, 0, p1->field_18, p1->field_1c, p1->field_20);
    }
    return Func_82ebb0(p0->field_c, p1->field_14, p1->field_20);
}

extern char g_lit_944054[];        // 0x944054
extern char g_lit_944060[];        // 0x944060
extern float gMaterial_944010[17]; // 0x944010 a D3DMATERIAL9: diffuse, ambient, specular, emissive, power
extern float gAmbient_959d58[3];   // 0x959d58 the ambient light colour
void Func_830c80(void* material);  // 0x830c80 (RwD3D9SetMaterial)
// the D3D material for an env/specular mesh from the surface properties (ambient, specular, diffuse)
// and the colour: plain white diffuse (ambient light scaled) unless flag 0x40 with a colour, then
// coloured; with flag 8 the colour goes to the emissive term and the ambient render state
// 0x5f6350
bool Func_5f6350(float* surf, unsigned char* colour, unsigned flags, float specular, float power) {
    float* mat = gMaterial_944010;
    unsigned bits = flags & 0x48;
    mat[10] = mat[9] = mat[8] = specular;
    mat[16] = power;
    if (!(bits & 0x40) || *(int*)colour == -1) {
        mat[0] = surf[2];
        mat[3] = 1.0f;
        mat[1] = mat[0];
        mat[2] = mat[0];
        SetRenderState(0x8b, 0xffffffff);
        SetRenderState(0x93, 0);
        if (!(bits & 8)) {
            SetRenderState(0x8d, 0);
            SetRenderState(0x94, 0);
            mat[12] = mat[13] = mat[14] = 0.0f;
        } else {
            SetRenderState(0x8d, 1);
            SetRenderState(0x94, 1);
        }
        if (surf[0] == 1.0f) {
            mat[4] = gAmbient_959d58[0];
            mat[5] = gAmbient_959d58[1];
            mat[6] = gAmbient_959d58[2];
        } else {
            mat[4] = surf[0] * gAmbient_959d58[0];
            mat[5] = surf[0] * gAmbient_959d58[1];
            mat[6] = surf[0] * gAmbient_959d58[2];
        }
    } else {
        double k = 0.003921568859368563;
        float d = surf[2] * k;
        mat[0] = d * colour[0];
        mat[1] = colour[1] * d;
        mat[2] = colour[2] * d;
        mat[3] = colour[3] * k;
        float a = k * surf[0];
        if (!(bits & 8)) {
            SetRenderState(0x8b, 0xffffffff);
            SetRenderState(0x8d, 0);
            SetRenderState(0x93, 0);
            SetRenderState(0x94, 0);
            mat[4] = a * colour[0] * gAmbient_959d58[0];
            mat[5] = colour[1] * gAmbient_959d58[1] * a;
            mat[6] = colour[2] * gAmbient_959d58[2] * a;
            mat[12] = mat[13] = mat[14] = 0.0f;
        } else {
            SetRenderState(0x8b, (unsigned)colour[3] << 24 | (unsigned)colour[0] << 16 | (unsigned)colour[1] << 8 | colour[2]);
            SetRenderState(0x8d, 1);
            SetRenderState(0x93, 1);
            SetRenderState(0x94, 0);
            mat[4] = mat[5] = mat[6] = 0.0f;
            mat[12] = a * colour[0] * gAmbient_959d58[0];
            mat[13] = colour[1] * gAmbient_959d58[1] * a;
            mat[14] = colour[2] * gAmbient_959d58[2] * a;
        }
    }
    Func_830c80(gMaterial_944010);
    return true;
}

// 0x5f6650
int Func_5f6650() { return Func_830d20((intptr_t)g_lit_944054, (intptr_t)g_lit_944060, 32); }

// the point of triangle (a, b, c) at barycentric (u, v), folded back into the triangle when u + v > 1
// 0x5f6670
void CPPTriPlantBuffer::SetType(int set) {
    m_PlantModelsSet = set;
}

// The adjacent getter supplies the exact boundary of 0x5f6670.
// 0x5f6680
int CPPTriPlantBuffer::GetType() {
    return m_PlantModelsSet;
}

// 0x5f6690
void Func_5f6690(CVector* out, CVector* a, CVector* b, CVector* c, float u, float v) {
    if (1.0f < u + v) {
        u = 1.0f - u;
        v = 1.0f - v;
    }
    float w = 1.0f - u - v;
    out->x = a->x * w + b->x * u + c->x * v;
    out->y = a->y * w + b->y * u + c->y * v;
    out->z = a->z * w + b->z * u + c->z * v;
}

// 0x5f6750
void Func_5f6750() {}

// 0x5f6760
void Func_5f6760(short a0) { g_944068 = a0; }

// 0x5f6770
void Func_5f6770(CVector* p0) {
    gPlantCam_c8fd28 = *p0;
}

// 0x5f67a0
void Func_5f67a0(float a0, float a1) {
    g_c8fd1c = a0;
    g_944064 = a1;
}

// 0x5f67c0
void Func_5f67c0(float a0) { g_c8fd18 = a0; }

void Func_7823b0_5f6(void* material, void* texture); // 0x7823b0 (RpMaterialSetTexture)
extern void* g_c8fd20;                               // 0xc8fd20 (a texture)
// 0x5f67d0
int* Func_5f67d0(int* obj, int* src) {
    void* v = g_c8fd20;
    obj[1] = *src;
    if ((void*)obj[0] != v)
        Func_7823b0_5f6(obj, v);
    return obj;
}

// 0x5f6840
bool CPPTriPlantBuffer::SetPlantModelsTab(int a0, void** a1) {
    if ((unsigned)a0 >= 4) {
        return false;
    }
    m_pPlantModelsTab[a0] = a1;
    return true;
}

// 0x5f6870
void** CPPTriPlantBuffer::GetPlantModelsTab(int a0) {
    if ((unsigned)a0 >= 4) {
        return 0;
    }
    return m_pPlantModelsTab[a0];
}

// 0x5f6890
bool Func_5f6890(int a0, int a1) {
    if ((unsigned)a0 >= 4) {
        return false;
    }
    g_c908c0[a0] = a1;
    return true;
}

// 0x5f68b0
int Func_5f68b0(int a0) {
    if ((unsigned)a0 >= 4) {
        return 0;
    }
    return g_c908c0[a0];
}

void* RwFrameTranslate(void* frame, CVector* v, int combine); // 0x825640
void RwMatrixUpdate_8260c0(float* m);                         // 0x8260c0
extern CFxQuality gFx_5f6;                                    // 0xb125e0
static inline float Rand01_5f6() { return (float)(rand() / 32767.0); }
// draws count batched plants (0x5c each): within the fade distance (0x944064, halved at low fx
// quality, + 20), alpha faded over the last 20 m, the colour by the light byte; each instance (count
// +0x32) at a random point of the triangle (+0, +0xc, +0x18), beyond the near limit (0xc8fd1c - 2),
// scaled and bent (wind 0xc8fd18) at random, through the atomic's render callback (+0x48)
// 0x5f68d0
int Func_5f68d0(char* p, int count, char** atomics, int a3) {
    float* cam = &gPlantCam_c8fd28.x;
    for (int i = 0; i < count; i++, p += 0x5c) {
        float dx = *(float*)(p + 0x24) - cam[0], dy = *(float*)(p + 0x28) - cam[1], dz = *(float*)(p + 0x2c) - cam[2];
        float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
        float fade = gFx_5f6.GetFxQuality() >= 2 ? g_944064 : (float)(g_944064 * 0.5);
        float farDist = (float)(fade + 20.0);
        if (farDist < dist)
            continue;
        char* atomic = atomics[*(unsigned short*)(p + 0x30)];
        char* frame = *(char**)(atomic + 4);
        float* m = (float*)(frame + 0x10);
        srand((int)(__int64)*(float*)(p + 0x48));
        unsigned char alpha = p[0x43];
        if (fade <= dist) {
            float t = (float)((farDist - dist) / 20.0 * alpha);
            t = floorf(t);
            float f = (float)(int)t;
            if (!(f < 255.0))
                f = 255.0f;
            float f2 = (float)(int)f;
            if (!(0.0f < f2))
                f2 = 0.0f;
            alpha = (unsigned char)(int)f2;
        }
        float lf = (float)(unsigned char)p[0x44];
        if (!(lf < 255.0))
            lf = 255.0f;
        unsigned light = (unsigned short)(int)lf;
        unsigned char c[4];
        c[0] = (unsigned char)(((unsigned char)p[0x40] * light) >> 8);
        c[2] = (unsigned char)(((unsigned char)p[0x42] * light) >> 8);
        c[1] = (unsigned char)(((unsigned char)p[0x41] * light) >> 8);
        c[3] = alpha;
        g_c8fd20 = *(void**)(p + 0x3c);
        Func_780f80(*(int*)(atomic + 0x18), (intptr_t)Func_5f67d0, (intptr_t)c);
        int n = *(unsigned short*)(p + 0x32);
        if (n <= 0)
            continue;
        double k = 1.0 - 0.0;
        for (; n; n--) {
            float r1 = Rand01_5f6();
            float r2 = Rand01_5f6();
            float v = (float)(r2 * k + 0.0f);
            float u = (float)(k * r1 + 0.0f);
            CVector pos;
            Func_5f6690(&pos, (CVector*)p, (CVector*)(p + 0xc), (CVector*)(p + 0x18), u, v);
            float ex = pos.x - cam[0], ey = pos.y - cam[1], ez = pos.z - cam[2];
            float d = (float)sqrt(ex * ex + ey * ey + ez * ez);
            if (d < (float)(g_c8fd1c - 2.0)) {
                rand();
                rand();
                rand();
                continue;
            }
            RwFrameTranslate(frame, &pos, 0);
            float sxy = (float)(Rand01_5f6() * k + 0.0) * *(float*)(p + 0x4c) + *(float*)(p + 0x34);
            m[0] *= sxy;
            m[5] *= sxy;
            float sz = (float)(Rand01_5f6() * k + 0.0) * *(float*)(p + 0x50) + *(float*)(p + 0x38);
            m[10] *= sz;
            float w = (float)(((float)(Rand01_5f6() * k + 0.0) * *(float*)(p + 0x58) + 1.0) * (*(float*)(p + 0x54) * g_c8fd18));
            m[8] = w;
            m[9] = w;
            RwMatrixUpdate_8260c0(m);
            (*(void (**)(char*))(atomic + 0x48))(atomic);
        }
    }
    return 1;
}

int Func_5f68d0(char* plants, int count, char** atomics, int a3); // 0x5f68d0
// draws the batched plants (0x5c each from +4) with the texture of the current set (+0xb84 index into
// +0xb88), the rand state kept across the draw
// 0x5f6d70
void CPPTriPlantBuffer::Flush() {
    if (m_CurrentIndex <= 0)
        return;
    void** tex;
    switch (m_PlantModelsSet) {
        case 0: tex = m_pPlantModelsTab[0]; break;
        case 1: tex = m_pPlantModelsTab[1]; break;
        case 2: tex = m_pPlantModelsTab[2]; break;
        case 3: tex = m_pPlantModelsTab[3]; break;
        default: tex = 0;
    }
    int seed = rand();
    Func_5f68d0((char*)m_Buffer, m_CurrentIndex, (char**)tex, 0);
    m_CurrentIndex = 0;
    srand(seed);
}

// 0x5f6df0
CPPTriPlant* CPPTriPlantBuffer::GetPPTriPlantPtr(int a0) {
    if (m_CurrentIndex + a0 > 32) {
        Flush();
    }
    return &m_Buffer[m_CurrentIndex];
}

// 0x5f6e20
void CPPTriPlantBuffer::ChangeCurrentPlantModelsSet(int set) {
    if (m_PlantModelsSet != set) {
        Flush();
        m_PlantModelsSet = set;
    }
}

// 0x5f6e50
void CPPTriPlantBuffer::IncreaseBufferIndex(int set, int count) {
    if (m_PlantModelsSet == set) {
        m_CurrentIndex += count;
        if (m_CurrentIndex >= 32)
            Flush();
    }
}

// adds a plant (0x5c bytes) to the batch 0xc8fd38, flushing it on a new texture set and when full
// 0x5f6e80
void Func_5f6e80(void* plant, int set) {
    int& curSet = g_c8fd38.m_PlantModelsSet;
    int& count = g_c8fd38.m_CurrentIndex;
    if (curSet != set) {
        g_c8fd38.Flush();
        curSet = set;
    }
    if (count + 1 > 0x20)
        g_c8fd38.Flush();
    memcpy(&g_c8fd38.m_Buffer[count], plant, 0x5c);
    if (curSet == set && ++count > 0x1f)
        g_c8fd38.Flush();
}

// 0x5f6f00 target: ?Func_5f6f00@@YAXXZ
__declspec(noinline) void Func_5f6f00() { g_c8fd38.Flush(); }

// 0x5f6f20
void CBaseModelInfo::Func_5f6f20(int a0) {
    if (a0) {
        m_nFlags |= 512;
        return;
    }
    m_nFlags &= 65023;
}

extern CSurfaceInfos gSurfaceInfos_c0c750; // 0xc0c750
// ---- Procedural plants, per-frame part. Two kinds of records, each in free/used lists linked by
// next/prev: 0x54-byte triangle records (free list 0xc908d4, used lists per plant type 0xc908d8) and
// 0x14-byte entity records (free 0xc908e8, used 0xc908ec) holding one triangle record per col triangle.
struct CPlantRec54_5f9 {
    float field_0[12];       // +0x0 corners, then the centre (+0x24)
    float m_radius;          // +0x30
    float field_34;          // +0x34 random 0..1
    float field_38;          // +0x38 random 0..1
    float field_3c;          // +0x3c random 0..1
    short field_40;          // +0x40
    short field_42;          // +0x42
    short field_44;          // +0x44
    unsigned char m_surface; // +0x46 (0xfe / 0xff when released)
    unsigned char pad_47;    // +0x47 (lighting byte)
    unsigned char m_flags;   // +0x48 bits 0-2
    char pad_49[3];
    CPlantRec54_5f9* m_next;                                                                                                                                      // +0x4c
    CPlantRec54_5f9* m_prev;                                                                                                                                      // +0x50
    void Func_5f7440();                                                                                                                                           // 0x5f7440 back to the free list
    CPlantRec54_5f9* Func_5f80e0(CVector* v0, CVector* v1, CVector* v2, unsigned char surface, unsigned char lighting, unsigned char flag0, unsigned char flag1); // 0x5f80e0
};
typedef char CPlantRec54_5f9_size_check[sizeof(CPlantRec54_5f9) == 0x54 || sizeof(void*) != 4 ? 1 : -1];
struct CPlantRec14_5f9 {
    CEntity* m_entity;        // +0x0 (registered reference)
    CPlantRec54_5f9** m_tris; // +0x4
    unsigned short m_numTris; // +0x8
    char pad_a[2];
    CPlantRec14_5f9* m_next;                                       // +0xc
    CPlantRec14_5f9* m_prev;                                       // +0x10
    __declspec(noinline) CPlantRec14_5f9* Func_5f7540(CEntity* e); // 0x5f7540 takes it for e (0 without col triangles)
    void Func_5f7610();                                            // 0x5f7610 back to the free list
};
extern CPlantRec54_5f9* gPlantFree54_c908d4;     // 0xc908d4
extern CPlantRec54_5f9* gPlantLists_c908d8[4];   // 0xc908d8
extern CPlantRec14_5f9* gPlantFree14_c908e8;     // 0xc908e8
extern CPlantRec14_5f9* gPlantUsed14_c908ec;     // 0xc908ec
extern CPlantRec54_5f9 gPlantRecs54_c90998[256]; // 0xc90998
extern CPlantRec14_5f9 gPlantRecs14_c95d98[40];  // 0xc95d98

// 0x5f7270
CPlantRec14_5f9* FindPlantRecordForEntity(CEntity* entity) {
    for (CPlantRec14_5f9* record = gPlantUsed14_c908ec; record; record = record->m_next) {
        if (record->m_entity == entity)
            return record;
    }
    return 0;
}

struct CPlantSurf_5f9;
CPlantSurf_5f9* GetSurfaceEntry(unsigned short surface); // 0x729660
void RwFree_5f7(void* p);                                // 0x778680
void* RwMalloc_5f7(int size, int hint);                  // 0x778660

// unlink r from (head, prev/next) and put it at the front of to
template <class T>
static __forceinline void MoveRec_5f7(T*& from, T*& to, T* r) {
    if (!r->m_prev) {
        from = r->m_next;
        if (from)
            from->m_prev = 0;
    } else if (!r->m_next) {
        r->m_prev->m_next = 0;
    } else {
        r->m_next->m_prev = r->m_prev;
        r->m_prev->m_next = r->m_next;
    }
    r->m_next = to;
    r->m_prev = 0;
    to = r;
    if (r->m_next)
        r->m_next->m_prev = r;
}

// the plant colours from the time cycle's ambient colour (x 2.5 x 255 + 64, at most 255)
extern unsigned char gPlantColour_c90990[3]; // 0xc90990
float Func_578d80();                         // 0x578d80
float Func_578da0();                         // 0x578da0
float Func_578dc0();                         // 0x578dc0
// 0x5f6fd0
void Func_5f6fd0() {
    CVector c;
    c.x = Func_578d80();
    c.y = Func_578da0();
    c.z = Func_578dc0();
    c.x *= 2.5;
    c.y *= 2.5;
    c.z *= 2.5;
    unsigned short r = (unsigned short)(c.x * 255.0) + 0x40;
    unsigned short g = (unsigned short)(c.y * 255.0) + 0x40;
    unsigned short b = (unsigned short)(c.z * 255.0) + 0x40;
    if (r > 0xff)
        r = 0xff;
    if (g > 0xff)
        g = 0xff;
    if (b > 0xff)
        b = 0xff;
    gPlantColour_c90990[0] = (unsigned char)r;
    gPlantColour_c90990[1] = (unsigned char)g;
    gPlantColour_c90990[2] = (unsigned char)b;
}

extern float gWind;                 // 0xd0d040
extern unsigned gTimeMs;            // 0xc0fd74
extern float gWindTable_93f6f8[16]; // 0x93f6f8
// the plants' wind bending: an interpolated table walk in strong wind, a slow sine otherwise
// 0x5f70c0
float Func_5f70c0() {
    static unsigned s_offset = rand();
    if (gWind >= 0.5f) {
        unsigned u = s_offset + gTimeMs * 8 & 0xffff;
        unsigned k = (u >> 12 & 0xf) + 1;
        float f = (float)((u & 0xfff) * (1.0 / 4096));
        float w = (1.0f - f) * gWindTable_93f6f8[k - 1] + 1.0f + f * gWindTable_93f6f8[k & 0xf];
        return w * 0.015 * gWind;
    }
    if (gWind >= 0.2)
        return sin((float)((gTimeMs & 0xfff) * 0.0015332)) * 0.008;
    return sin((float)((gTimeMs & 0xfff) * 0.0015332)) * 0.005;
}

// 0x5f72d0
void Func_5f72d0(CPlantRec54_5f9** from, CPlantRec54_5f9** to, CPlantRec54_5f9* r) {
    MoveRec_5f7(*from, *to, r);
}

// 0x5f7440
void CPlantRec54_5f9::Func_5f7440() {
    field_40 = 0;
    field_42 = 0;
    field_44 = 0;
    if (m_flags & 4)
        g_c44d20.Func_5bb430(this);
    if ((m_flags & 2) && !(m_flags & 1)) {
        MoveRec_5f7(gPlantLists_c908d8[3], gPlantFree54_c908d4, this);
        m_flags &= 0xf8;
        m_surface = 0xfe;
        return;
    }
    unsigned short* s = (unsigned short*)GetSurfaceEntry(m_surface);
    MoveRec_5f7(gPlantLists_c908d8[*s], gPlantFree54_c908d4, this);
    m_flags &= 0xf8;
    m_surface = 0xff;
}

// 0x5f7540
CPlantRec14_5f9* CPlantRec14_5f9::Func_5f7540(CEntity* e) {
    m_entity = e;
    e->RegisterReference((CEntity**)this);
    char* tris = *(char**)(((CEntity*)e)->GetColModel() + 0x2c);
    if (!tris)
        return 0;
    short n = *(short*)(tris + 4);
    if (n <= 0)
        return 0;
    int count = n;
    m_numTris = n;
    m_tris = (CPlantRec54_5f9**)RwMalloc_5f7(count * 4, 0);
    for (int i = 0; i < count; i++)
        m_tris[i] = 0;
    MoveRec_5f7(gPlantFree14_c908e8, gPlantUsed14_c908ec, this);
    return this;
}

// 0x5f7610
void CPlantRec14_5f9::Func_5f7610() {
    if (m_tris) {
        for (int i = 0; i < m_numTris; i++) {
            CPlantRec54_5f9* t = m_tris[i];
            if (t)
                t->Func_5f7440();
        }
        RwFree_5f7(m_tris);
        m_tris = 0;
        m_numTris = 0;
    }
    if (m_entity) {
        m_entity->CleanUpOldReference((CEntity**)this);
        m_entity = 0;
    }
    MoveRec_5f7(gPlantUsed14_c908ec, gPlantFree14_c908e8, this);
}

// flag 0x200 (+0x12) when a collision face has a surface with procedural objects
// 0x5f7390
bool SetProcObjFlag(char* mi) {
    *(unsigned short*)(mi + 0x12) &= 0xfdff;
    char* data = *(char**)(*(char**)(mi + 0x14) + 0x2c);
    if (!data)
        return false;
    short n = *(short*)(data + 4);
    if (!n)
        return false;
    for (int i = 0; i < n; i++) {
        char* face = *(char**)(data + 0x18) + i * 8;
        // the calls return bool in al (header declares int): test the low byte
        if ((unsigned char)gSurfaceInfos_c0c750.IsProcObjSurface1((unsigned char)face[6])) {
            *(unsigned short*)(mi + 0x12) |= 0x200;
            return true;
        }
        if ((unsigned char)gSurfaceInfos_c0c750.IsProcObjSurface2((unsigned char)face[6])) {
            *(unsigned short*)(mi + 0x12) |= 0x200;
            return true;
        }
    }
    return false;
}

// ---- Procedural plants (PLANTS.DAT, models\grass): the init path 0x5f9030-0x5f9b40. RenderWare
// calls by address (placeholder names; the comments give the RW API the arguments fit).
void Func_7823b0_5f9(void* material, void* texture);                                     // 0x7823b0 (RpMaterialSetTexture)
void* RpGeometryCreate_781280(int numVerts, int numTris, int flags);                     // 0x781280 (RpGeometryCreate)
void* Func_780f50_5f9(void* geometry, void* triangle);                                   // 0x780f50 (triangle's material)
void RpTriangleSetMaterial(void* geometry, void* triangle, void* material);              // 0x780eb0
void* Func_780fc0_5f9(void* geometry, int lockMode);                                     // 0x780fc0 (RpGeometryLock)
void* Func_780ff0_5f9(void* geometry);                                                   // 0x780ff0 (RpGeometryUnlock)
void RpAtomicSetGeometry_77e530(void* atomic, void* geometry, int assumeSame);           // 0x77e530 (RpAtomicSetGeometry)
void* RwStreamOpen(int type, int access, const void* data);                              // 0x821700
int RwStreamFindChunk_821ae0(void* stream, int type, unsigned* size, unsigned* version); // 0x821ae0 (RwStreamFindChunk)
void* RpClumpStreamRead(void* s);                                                        // 0x77fc10
void RwStreamClose(void* s, void* data);                                                 // 0x821630
void* GetFirstAtomic(void* clump);                                                       // 0x761690
void Func_761be0(void* atomic, int a1);                                                  // 0x761be0
void Func_780f80_5f9(void* geometry, void* (*cb)(void*, void*), void* data);             // 0x780f80 (for all materials)
void* RpAtomicClone(void* a);                                                            // 0x77e650
void RpClumpDestroy(void* c);                                                            // 0x77eb00
void* RwFrameCreate_824c20();                                                            // 0x824c20
void RpAtomicSetFrame_780710(void* atomic, void* frame);                                 // 0x780710 (RpAtomicSetFrame)
void* RwTextureRead_5f9(const char* name, const char* mask);                             // 0x828300
void MakeSpaceFor(unsigned size);                                                        // 0x40f2e0: make streaming space
void Func_407e80();                                                                      // 0x407e80
void Func_407e90();                                                                      // 0x407e90
void PushCurrentTxd();                                                                   // 0x765cd0
void PopCurrentTxd();                                                                    // 0x765ce0
int FindTxdSlot(const char* name);                                                       // 0x765ea0
int AddTxdSlot(const char* name);                                                        // 0x7662c0
bool LoadTxd(int slot, const char* path);                                                // 0x7666f0
void AddTxdRef(int slot);                                                                // 0x766060
void SetCurrentTxd(int slot);                                                            // 0x766020
void SetWorkDir(const char* dir);                                                        // 0x548760
FILE* FileOpen(const char* name, const char* mode);                                      // 0x5488a0
char* LoadLine(FILE* f);                                                                 // 0x547000
int FileClose(FILE* f);                                                                  // 0x548970
extern CSurfaceInfos gSurfaceInfos2_c0c750;                                              // 0xc0c750

// one plant kind of a surface (0x28 bytes); PLANTS.DAT columns 3-17
struct CPlantSurfEntry_5f9 {
    unsigned short field_0; // +0x0 (col 3)
    unsigned short field_2; // +0x2 (col 4)
    CRGBA_72f340 m_colour;  // +0x4 (cols 5, 6, 7, 10)
    unsigned char field_8;  // +0x8 (col 8)
    unsigned char field_9;  // +0x9 (col 9)
    float field_c;          // +0xc (col 11)
    float field_10;         // +0x10 (col 12)
    float field_14;         // +0x14 (col 13)
    float field_18;         // +0x18 (col 14)
    float field_1c;         // +0x1c (col 17)
    float field_20;         // +0x20 (col 15)
    float field_24;         // +0x24 (col 16)
};
struct CPlantSurf_5f9 {
    short field_0; // +0x0 (col 2)
    char pad_2[2];
    CPlantSurfEntry_5f9 m_e[3]; // +0x4 (col 1 picks one)
};
typedef char CPlantSurf_5f9_size_check[sizeof(CPlantSurf_5f9) == 0x7c || sizeof(void*) != 4 ? 1 : -1];
extern CPlantSurf_5f9* gPlantSurfBySurface[0xb2];          // 0xcc3f68
extern CPlantSurf_5f9 gPlantSurfs_cc4230[57];              // 0xcc4230
extern int gNumPlantSurfs_cc5dcc;                          // 0xcc5dcc
extern void* gGrassTex_c908f0[8];                          // 0xc908f0 txgrass0_0..txgrass1_3
extern void** gGrassTexSets_c90930[4];                     // 0xc90930
extern void* gGrassAtomics0_c90940[4];                     // 0xc90940
extern void* gGrassAtomics1_c90950[4];                     // 0xc90950
extern void** gGrassAtomicSets_c90980[4];                  // 0xc90980
extern void* gGrassShadowTex_c960c4;                       // 0xc960c4 gras07Si
__declspec(noinline) bool Func_5f6890(int a0, int a1);     // 0x5f6890
__declspec(noinline) void Func_5f67a0(float a0, float a1); // 0x5f67a0
CPlantSurf_5f9* GetSurfaceEntry(unsigned short surface);   // 0x729660 (0 past 0xb2)

extern CFxQuality gFx_5f7;                                   // 0xb125e0
extern CCamera gCamera;                                      // 0xbfc448
extern char gCamMat[], gCamMatrix2[];                        // 0xbfce94 0xbfcedc
extern char g_bfcdb8;                                        // 0xbfcdb8 (the second frustum is tested too)
extern char* g_d23664_5f78;                                  // 0xd23664 a table of functions (+0x20: render state)
__declspec(noinline) void Func_5f6e80(void* plant, int set); // 0x5f6e80
static inline void Rs_5f78(int a, int b) { (*(void (**)(int, int))(g_d23664_5f78 + 0x20))(a, b); }
// draws the four plant lists: each visible placement (3 plant kinds of its surface, 0x28 each from
// +4) as a 0x5c-byte batch entry, coloured by the record's day/night light byte (+0x47) and 0x943ff0
// 0x5f7860
void Func_5f7860() {
    if (!gFx_5f7.GetFxQuality())
        return;
    Rs_5f78(8, 0);
    Rs_5f78(6, 1);
    Rs_5f78(0xc, 1);
    Rs_5f78(10, 5);
    Rs_5f78(0xb, 6);
    Rs_5f78(0xe, 1);
    Rs_5f78(0x1e, 0);
    Rs_5f78(0x1d, 8);
    for (int set = 0; set < 4; set++) {
        void** tex = gGrassTexSets_c90930[set];
        char* first = (char*)gPlantLists_c908d8[set];
        int batchSet = 0;
        switch (set) {
            case 0: batchSet = 0; break;
            case 1: batchSet = 1; break;
            case 2: batchSet = 2; break;
            case 3: batchSet = 3; break;
        }
        for (char* e = first; e; e = *(char**)(e + 0x4c)) {
            if (!(e[0x48] & 1))
                continue;
            char* def = (char*)GetSurfaceEntry((unsigned char)e[0x46]) + 0x14;
            for (int k = 0; k < 3; k++, def += 0x28) {
                float r = *(float*)(e + 0x30);
                if (!gCamera.IsSphereVisibleM((CVector*)(e + 0x24), r, gCamMat) && !(g_bfcdb8 && gCamera.IsSphereVisibleM((CVector*)(e + 0x24), r, gCamMatrix2)))
                    continue;
                if (*(unsigned short*)(def - 0x10) == 0xffff)
                    continue;
                char rec[0x5c];
                memcpy(rec, e, 0x24);
                memcpy(rec + 0x24, e + 0x24, 0xc);
                *(short*)(rec + 0x30) = *(short*)(def - 0x10);
                *(unsigned short*)(rec + 0x32) = (unsigned short)(*(short*)(e + 0x40 + 2 * k) + 8) & 0xfff8;
                *(float*)(rec + 0x34) = *(float*)(def - 4);
                *(float*)(rec + 0x38) = *(float*)def;
                *(void**)(rec + 0x3c) = tex[*(unsigned short*)(def - 0xe)];
                *(unsigned*)(rec + 0x40) = *(unsigned*)(def - 0xc);
                unsigned char lb = (unsigned char)e[0x47];
                float lo = (float)((lb & 0xf) * 0.5 / 15.0);
                float g = g_943ff0;
                float hi = (float)((lb >> 4) * 0.5 / 15.0);
                float x = (1.0f - g) * lo + g * hi;
                unsigned lit = (unsigned char)(int)(x * 255.0);
                rec[0x40] = (char)((unsigned char)rec[0x40] * lit >> 8);
                rec[0x41] = (char)((unsigned char)rec[0x41] * lit >> 8);
                rec[0x42] = (char)((unsigned char)rec[0x42] * lit >> 8);
                *(float*)(rec + 0x48) = *(float*)(e + 0x34 + 4 * k);
                rec[0x44] = def[-8];
                *(float*)(rec + 0x4c) = *(float*)(def + 4);
                rec[0x45] = def[-7];
                *(float*)(rec + 0x50) = *(float*)(def + 8);
                *(float*)(rec + 0x54) = *(float*)(def + 0x10);
                *(float*)(rec + 0x58) = *(float*)(def + 0x14);
                Func_5f6e80(rec, batchSet);
            }
        }
        Func_5f6f00();
    }
    Rs_5f78(8, 1);
    Rs_5f78(6, 1);
    Rs_5f78(0x1d, 7);
    Rs_5f78(0x1e, 0);
}

// squared distance from p to the entity's bounding sphere surface (to its centre when inside); the
// original passes the entity in eax and p in ebx

// 0x5f7be0
float Func_5f7be0(CEntity* e, CVector* p) {
    CVector c;
    float* col = (float*)((CEntity*)e)->GetColModel();
    if (e->m_matrix) {
        CVector local;
        local.x = col[6];
        local.y = col[7];
        local.z = col[8];
        CVector tmp;
        c = *MultiplyMatrixWithVector(&tmp, (CMatrix*)e->m_matrix, &local);
    } else {
        TransformSimple_55fe30(&c.x, (float*)&e->m_placement, col + 6);
    }
    CVector d;
    d.x = p->x - c.x;
    d.y = p->y - c.y;
    d.z = p->z - c.z;
    float r = col[9];
    float sum = d.x * d.x + d.y * d.y + d.z * d.z;
    float dist = (float)sqrt(sum);
    if (r < dist) {
        dist = dist - r;
        return dist * dist;
    }
    return dist * dist;
}

static __forceinline float DistSqr_5f7(const CVector* a, float x, float y, float z) {
    float dx = a->x - x, dy = a->y - y, dz = a->z - z;
    return dz * dz + dy * dy + dx * dx;
}
// releases the triangle records of first..last (in frame slot a2, or all for 0xfafafafa) whose corners,
// centre and edge midpoints are all at least 100 from cam; flags pending object records first
// 0x5f7d40
void Func_5f7d40(CPlantRec14_5f9* r, CVector* cam, int a2, int first, int last) {
    ((CEntity*)r->m_entity)->GetColModel();
    for (int i = first; i <= last; i++) {
        CPlantRec54_5f9* t = r->m_tris[i];
        if (t && (t->m_flags & 2) && !(t->m_flags & 4) && g_c44d20.Func_5bb3e0(t))
            t->m_flags |= 4;
        if ((a2 != 0xfafafafa && a2 != (i & 7)) || !r->m_tris[i])
            continue;
        float* p = r->m_tris[i]->field_0;
        CVector d0, d1, d2;
        d0.x = cam->x - p[0];
        d0.y = cam->y - p[1];
        d0.z = cam->z - p[2];
        d1.x = cam->x - p[3];
        d1.y = cam->y - p[4];
        d1.z = cam->z - p[5];
        d2.x = cam->x - p[6];
        d2.y = cam->y - p[7];
        d2.z = cam->z - p[8];
        CVector m01, m12, m20;
        m01.x = (d0.x + d1.x) * 0.5f;
        m01.y = (d0.y + d1.y) * 0.5f;
        m01.z = (d0.z + d1.z) * 0.5f;
        m12.x = (d2.x + d1.x) * 0.5f;
        m12.y = (d2.y + d1.y) * 0.5f;
        m12.z = (d2.z + d1.z) * 0.5f;
        m20.x = (d2.x + d0.x) * 0.5f;
        m20.y = (d2.y + d0.y) * 0.5f;
        m20.z = (d2.z + d0.z) * 0.5f;
        if (DistSqr_5f7(&d0, 0, 0, 0) >= 10000.0f && DistSqr_5f7(&d1, 0, 0, 0) >= 10000.0f &&
            DistSqr_5f7(&d2, 0, 0, 0) >= 10000.0f && DistSqr_5f7(cam, p[9], p[10], p[11]) >= 10000.0f &&
            DistSqr_5f7(&m01, 0, 0, 0) >= 10000.0f && DistSqr_5f7(&m12, 0, 0, 0) >= 10000.0f &&
            DistSqr_5f7(&m20, 0, 0, 0) >= 10000.0f) {
            r->m_tris[i]->Func_5f7440();
            r->m_tris[i] = 0;
        }
    }
}

// triangle area; the original passes the record in eax
// 0x5f8050
float Func_5f8050(CPlantRec54_5f9* r) {
    CVector a, b, n;
    a.x = r->field_0[3] - r->field_0[0];
    a.y = r->field_0[4] - r->field_0[1];
    a.z = r->field_0[5] - r->field_0[2];
    b.x = r->field_0[6] - r->field_0[0];
    b.y = r->field_0[7] - r->field_0[1];
    b.z = r->field_0[8] - r->field_0[2];
    CrossProduct_5b3220(&n, &a, &b);
    return sqrtf(n.z * n.z + n.x * n.x + n.y * n.y) * 0.5;
}

// fills a triangle record (corners, centre, radius, plant counts from area x density per kind) and moves
// it from the free list to its type's list (or list 3); 0 when no plant would grow there
// 0x5f80e0
CPlantRec54_5f9* CPlantRec54_5f9::Func_5f80e0(CVector* v0, CVector* v1, CVector* v2, unsigned char surface, unsigned char lighting, unsigned char flag0, unsigned char flag1) {
    CVector a = *v0, b = *v1, e = *v2;
    *(CVector*)&field_0[0] = a;
    *(CVector*)&field_0[3] = b;
    *(CVector*)&field_0[6] = e;
    m_surface = surface;
    pad_47 = lighting;
    m_flags = (flag1 & 1) * 2 | m_flags & 0xf8 | flag0 & 1;
    CVector* c = (CVector*)&field_0[9];
    c->x = v1->x + v0->x + v2->x;
    c->y = v2->y + v1->y + v0->y;
    c->z = v2->z + v0->z + v1->z;
    c->x *= 0.333333;
    c->y *= 0.333333;
    c->z *= 0.333333;
    CVector d;
    d.x = c->x - field_0[0];
    d.y = c->y - field_0[1];
    d.z = c->z - field_0[2];
    m_radius = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) * 1.75;
    if (!(m_flags & 2) || (m_flags & 1)) {
        CPlantSurf_5f9* s = GetSurfaceEntry(surface);
        float area = Func_5f8050(this);
        unsigned short n0 = (unsigned short)(area * s->m_e[0].field_1c);
        unsigned short n1 = (unsigned short)(area * s->m_e[1].field_1c);
        unsigned short n2 = (unsigned short)(area * s->m_e[2].field_1c);
        if (n2 + n1 + n0 > 0) {
            double k = 1.0 - 0.0;
            field_34 = (float)(rand() / 32767.0) * k + 0.0;
            field_38 = (float)(rand() / 32767.0) * k + 0.0;
            float f = (float)(rand() / 32767.0);
            field_42 = n1;
            field_40 = n0;
            field_44 = n2;
            field_3c = f * k + 0.0;
            Func_5f72d0(&gPlantFree54_c908d4, &gPlantLists_c908d8[*(unsigned short*)(char*)s], this);
            return this;
        }
        if (!(m_flags & 2))
            return 0;
        m_flags &= 0xfe;
    }
    Func_5f72d0(&gPlantFree54_c908d4, &gPlantLists_c908d8[3], this);
    return this;
}

extern unsigned short gScanCode; // 0xc100c0
void ClearScanCodes();           // 0x57c660
extern int gCurrArea;            // 0xbffbe4
struct CPtrNode_5f8 {
    CEntity* item;
    CPtrNode_5f8* next;
};
extern CPtrNode_5f8* gSectors[120 * 120][2]; // 0xc103f0 (first list: buildings)
class CModelInfoVirt_5f8 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual char GetModelType(); // slot 4 (1 = atomic)
};
extern CModelInfoVirt_5f8* gModelInfos[20000]; // 0xb12818
// keeps the entity records of the buildings within 340 of cam (in the current area or area 13) whose
// model has flag 0x200 and drops the others (all when unloadAll); false when the records ran out
// 0x5f83d0
bool Func_5f83d0(CVector* cam, char unloadAll) {
    if (unloadAll) {
        for (CPlantRec14_5f9* r = gPlantUsed14_c908ec; r;) {
            CPlantRec14_5f9* next = r->m_next;
            if (!r->m_entity)
                r->Func_5f7610();
            r = next;
        }
        return true;
    }
    for (CPlantRec14_5f9* r = gPlantUsed14_c908ec; r;) {
        CPlantRec14_5f9* next = r->m_next;
        if (!r->m_entity || Func_5f7be0(r->m_entity, cam) > 115600.0 ||
            (r->m_entity->m_areaCode != gCurrArea && r->m_entity->m_areaCode != 13))
            r->Func_5f7610();
        r = next;
    }
    if (!gPlantFree14_c908e8)
        return true;
    float x = cam->x, y = cam->y;
    int x0 = (int)(float)floor((float)((x - 340.0) / 50.0 + 60.0));
    if (x0 <= 0)
        x0 = 0;
    int y0 = (int)(float)floor((float)((y - 340.0) / 50.0 + 60.0));
    if (y0 <= 0)
        y0 = 0;
    int x1 = (int)(float)floor((float)((x + 340.0) / 50.0 + 60.0));
    if (x1 >= 119)
        x1 = 119;
    int y1 = (int)(float)floor((float)((y + 340.0) / 50.0 + 60.0));
    if (y1 >= 119)
        y1 = 119;
    if (gScanCode < 0xffff)
        gScanCode++;
    else {
        ClearScanCodes();
        gScanCode = 1;
    }
    for (int sy = y0; sy <= y1; sy++) {
        for (int sx = x0; sx <= x1; sx++) {
            int cx = sx <= 0 ? 0 : sx;
            if (cx >= 119)
                cx = 119;
            int cy = sy <= 0 ? 0 : sy;
            if (cy >= 119)
                cy = 119;
            for (CPtrNode_5f8* n = gSectors[cy * 120 + cx][0]; n;) {
                CEntity* e = n->item;
                n = n->next;
                if (e->m_flags & 0x4000000)
                    continue;
                if (e->m_ScanCode == gScanCode)
                    continue;
                e->m_ScanCode = gScanCode;
                unsigned char area = e->m_areaCode;
                if (area != gCurrArea && area != 13)
                    continue;
                CModelInfoVirt_5f8* mi = gModelInfos[e->m_modelIndex];
                if (mi->GetModelType() != 1 || !(((CBaseModelInfo*)mi)->m_nFlags & 0x200))
                    continue;
                CPlantRec14_5f9* r;
                for (r = gPlantUsed14_c908ec; r; r = r->m_next)
                    if (r->m_entity == e)
                        break;
                if (r)
                    continue;
                if (Func_5f7be0(e, cam) <= 115600.0) {
                    if (!gPlantFree14_c908e8)
                        return false;
                    gPlantFree14_c908e8->Func_5f7540(e);
                    if (!gPlantFree14_c908e8)
                        return false;
                }
            }
        }
    }
    return true;
}

void TransformPoints(CVector* out, int n, CMatrix* m, CVector* in); // 0x55fb20 n points through m
// kept: the shared CBox has a constructor (0x41a870), which a local would run; the original's locals have none
struct CBox_5f8 {
    void Set(const CVector& mn, const CVector& mx); // 0x40ffa0
    void Recalc();                                  // 0x40ffd0 min/max sorted per axis
    CVector mn, mx;
};
// kept: the shared CColSphere is 0x14 bytes (surface part); the original's local is 0x10, so 0x5f8d20 loses match
struct CSphere_5f8 {
    void Set(float r, const CVector& c); // 0x41aa60
    CVector c;
    float r;
};
bool TestSphereBox(CSphere_5f8* s, CBox_5f8* b);                                 // 0x4109f0
void Func_5f7d40(CPlantRec14_5f9* r, CVector* cam, int a2, int first, int last); // 0x5f7d40
void Func_5f86e0(CPlantRec14_5f9* r, CVector* cam, int a2, int first, int last); // 0x5f86e0
// takes triangle records for first..last (frame slot a2, or all for 0xfafafafa) that have none, when a
// corner, the centre or an edge midpoint is within 100 of cam and the surface grows plants or objects
// 0x5f86e0
void Func_5f86e0(CPlantRec14_5f9* r, CVector* cam, int a2, int first, int last) {
    CEntity* e = r->m_entity;
    char* data = *(char**)(((CEntity*)e)->GetColModel() + 0x2c);
    if (!data)
        return;
    for (int i = first; i <= last; i++) {
        if ((a2 != 0xfafafafa && a2 != (i & 7)) || r->m_tris[i] || !gPlantFree54_c908d4)
            continue;
        unsigned short* tri = (unsigned short*)(*(char**)(data + 0x18) + i * 8);
        CVector in[3];
        ((CColData*)data)->GetVertex(&in[0], tri[0]);
        ((CColData*)data)->GetVertex(&in[1], tri[1]);
        ((CColData*)data)->GetVertex(&in[2], tri[2]);
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix(e->m_matrix);
        }
        CVector v[3];
        TransformPoints(v, 3, e->m_matrix, in);
        CVector c;
        c.x = (v[2].x + v[0].x + v[1].x) * 0.333333;
        c.y = (v[2].y + v[0].y + v[1].y) * 0.333333;
        c.z = (v[2].z + v[0].z + v[1].z) * 0.333333;
        CVector d0, d1, d2, dc;
        d0.x = cam->x - v[0].x;
        d0.y = cam->y - v[0].y;
        d0.z = cam->z - v[0].z;
        d1.x = cam->x - v[1].x;
        d1.y = cam->y - v[1].y;
        d1.z = cam->z - v[1].z;
        d2.x = cam->x - v[2].x;
        d2.y = cam->y - v[2].y;
        d2.z = cam->z - v[2].z;
        dc.x = cam->x - c.x;
        dc.y = cam->y - c.y;
        dc.z = cam->z - c.z;
        CVector m01, m12, m20;
        m01.x = (d0.x + d1.x) * 0.5f;
        m01.y = (d0.y + d1.y) * 0.5f;
        m01.z = (d0.z + d1.z) * 0.5f;
        m12.x = (d2.x + d1.x) * 0.5f;
        m12.y = (d2.y + d1.y) * 0.5f;
        m12.z = (d2.z + d1.z) * 0.5f;
        m20.x = (d2.x + d0.x) * 0.5f;
        m20.y = (d2.y + d0.y) * 0.5f;
        m20.z = (d2.z + d0.z) * 0.5f;
        if (!(DistSqr_5f7(&d0, 0, 0, 0) < 10000.0f || DistSqr_5f7(&d1, 0, 0, 0) < 10000.0f ||
              DistSqr_5f7(&d2, 0, 0, 0) < 10000.0f || DistSqr_5f7(&dc, 0, 0, 0) < 10000.0f ||
              DistSqr_5f7(&m01, 0, 0, 0) < 10000.0f || DistSqr_5f7(&m12, 0, 0, 0) < 10000.0f ||
              DistSqr_5f7(&m20, 0, 0, 0) < 10000.0f))
            continue;
        unsigned char surface = ((unsigned char*)tri)[6];
        unsigned char plants = (unsigned char)gSurfaceInfos_c0c750.IsProcObjSurface1(surface);
        unsigned char objects = (unsigned char)gSurfaceInfos_c0c750.IsProcObjSurface2(surface);
        CPlantRec54_5f9* t = gPlantFree54_c908d4;
        if (!plants && !objects)
            continue;
        if (!t->Func_5f80e0(&v[0], &v[1], &v[2], surface, ((unsigned char*)tri)[7], plants, objects))
            continue;
        r->m_tris[i] = t;
        if (!(t->m_flags & 2))
            continue;
        if (g_c44d20.Func_5bb3e0(t))
            t->m_flags |= 4;
        else if (!(t->m_flags & 1)) {
            t->Func_5f7440();
            r->m_tris[i] = 0;
        }
    }
}

// per entity record: all its col triangles, or for col models with bounding boxes of triangle ranges
// (flag 2 of +7) only the ranges whose box is within 100 of cam
// 0x5f8d20
bool Func_5f8d20(CVector* cam, int a2) {
    for (CPlantRec14_5f9* r = gPlantUsed14_c908ec; r; r = r->m_next) {
        CEntity* e = r->m_entity;
        char* data = *(char**)(((CEntity*)e)->GetColModel() + 0x2c);
        if (!data || *(short*)(data + 4) != r->m_numTris)
            continue;
        int last = r->m_numTris - 1;
        Func_5f7d40(r, cam, a2, 0, last);
        if (data[7] & 2) {
            int n = *(int*)(*(char**)(data + 0x18) - 4);
            int off = 0;
            if (n > 0) do {
                    char* g = *(char**)(data + 0x18) - off;
                    CVector pts[2];
                    memcpy(pts, g - 0x20, sizeof(pts));
                    if (!e->m_matrix) {
                        e->AllocateMatrix();
                        e->m_placement.UpdateMatrix(e->m_matrix);
                    }
                    CVector out[2];
                    TransformPoints(out, 2, e->m_matrix, pts);
                    CBox_5f8 box;
                    box.Set(out[0], out[1]);
                    box.Recalc();
                    CSphere_5f8 s;
                    s.Set(100.0f, *cam);
                    if (TestSphereBox(&s, &box))
                        Func_5f86e0(r, cam, a2, *(short*)(g - 8), *(short*)(g - 6));
                    off += 0x1c;
                } while (--n != 0);
        } else {
            Func_5f86e0(r, cam, a2, 0, last);
        }
    }
    return true;
}

extern unsigned short gPlantFrame_c908d0;           // 0xc908d0
extern unsigned char g_c960c0;                      // 0xc960c0
extern unsigned char g_c960c1;                      // 0xc960c1
__declspec(noinline) void Func_5f6760(short a0);    // 0x5f6760
__declspec(noinline) void Func_5f6770(CVector* p0); // 0x5f6770
__declspec(noinline) void Func_5f67c0(float a0);    // 0x5f67c0
// 0x5f8ea0
bool Func_5f8ea0(CVector* cam) {
    volatile float t; // round-trips through a frame slot as the original does
    Func_5f6760(++gPlantFrame_c908d0);
    Func_5f6770(cam);
    Func_5f6fd0();
    t = Func_5f70c0();
    Func_5f67c0(t);
    Func_5f83d0(cam, 0);
    Func_5f8d20(cam, 0xfafafafa);
    return true;
}

// the plant manager update: entity records every 32nd frame, the triangles of one frame slot in 8
// 0x5f8f00
bool Func_5f8f00(CVector* cam) {
    volatile float t; // round-trips through a frame slot as the original does
    Func_5f6760(++gPlantFrame_c908d0);
    Func_5f6770(cam);
    Func_5f6fd0();
    t = Func_5f70c0();
    Func_5f67c0(t);
    if ((++g_c960c1 & 0x1f) == 0) {
        Func_5f83d0(cam, 0);
    } else {
        for (CPlantRec14_5f9* r = gPlantUsed14_c908ec; r;) {
            CPlantRec14_5f9* next = r->m_next;
            if (!r->m_entity)
                r->Func_5f7610();
            r = next;
        }
    }
    Func_5f8d20(cam, g_c960c0++ & 7);
    return true;
}

// material callback: colour from *data, texture gras07Si
// 0x5f9030
void* Func_5f9030(void* material, void* data) {
    CRGBA_72f340 c = *(CRGBA_72f340*)data;
    void* tex = gGrassShadowTex_c960c4;
    *(CRGBA_72f340*)((char*)material + 4) = c;
    Func_7823b0_5f9(material, tex);
    return material;
}

// a non-native geometry is replaced by a copy (vertices, texcoords, triangles, materials)
// 0x5f9080
void* Func_5f9080(void* atomic) {
    char* g = *(char**)((char*)atomic + 0x18);
    if (*(unsigned char*)(g + 8) & 8)
        return atomic; // sic: the original returns whatever eax holds here; callers ignore it
    char* morph = *(char**)(g + 0x5c);
    int numVerts = *(int*)(g + 0x14);
    int numTris = *(int*)(g + 0x10);
    char* ng = (char*)RpGeometryCreate_781280(numVerts, numTris, 0xd);
    void* tc = *(void**)(g + 0x34);
    void* ntc = *(void**)(ng + 0x34);
    memcpy(*(void**)(*(char**)(ng + 0x5c) + 0x14), *(void**)(morph + 0x14), numVerts * 0xc);
    memcpy(ntc, tc, numVerts * 8);
    char* tri = *(char**)(g + 0x2c);
    char* ntri = *(char**)(ng + 0x2c);
    memcpy(ntri, tri, numTris * 8);
    if (numTris > 0) {
        int ntriOff = ntri - tri;
        int i = numTris;
        do {
            RpTriangleSetMaterial(ng, tri + ntriOff, Func_780f50_5f9(g, tri));
            tri += 8;
        } while (--i != 0);
    }
    Func_780ff0_5f9(ng);
    *(unsigned*)(ng + 8) |= 2;
    RpAtomicSetGeometry_77e530(atomic, ng, 1);
    return atomic;
}

// loads the four grass models of names into out
// 0x5f91b0
bool Func_5f91b0(void** out, const char** names) {
    char path[132];
    int colour = 0x32000000;
    for (int n = 4; n != 0; n--) {
        sprintf(path, "models\\grass\\%s", *names++);
        void* clump = 0;
        SetLastError(0);
        void* s = RwStreamOpen(2, 1, path);
        if (s && RwStreamFindChunk_821ae0(s, 0x10, 0, 0))
            clump = RpClumpStreamRead(s);
        RwStreamClose(s, 0);
        void* a = GetFirstAtomic(clump);
        Func_761be0(a, 4);
        Func_5f9080(a);
        char* g = *(char**)((char*)a + 0x18);
        Func_780fc0_5f9(g, 0xfff);
        *(unsigned*)(g + 8) = *(unsigned*)(g + 8) & ~0x30 | 0x40;
        Func_780ff0_5f9(g);
        int white = *(int*)&CRGBA_72f340(0xff, 0xff, 0xff, 0xff);
        if (*(unsigned char*)(g + 8) & 8) {
            Func_780fc0_5f9(g, 0xfff);
            int* prelit = *(int**)(g + 0x30);
            if (prelit) {
                int k = *(int*)(g + 0x14);
                if (k > 0)
                    while (k--)
                        *prelit++ = white;
            }
            Func_780ff0_5f9(g);
        }
        white = colour;
        Func_780f80_5f9(*(void**)((char*)a + 0x18), Func_5f9030, &white);
        void* c = RpAtomicClone(a);
        RpClumpDestroy(clump);
        Func_761be0(c, 2);
        RpAtomicSetFrame_780710(c, RwFrameCreate_824c20());
        *out++ = c;
    }
    return true;
}

// PLANTS.DAT: one line per surface and plant kind, 18 columns, until ";the end"
// 0x5f9370 target: ?Func_5f9370@@YA_NPBD@Z
__declspec(noinline) bool Func_5f9370(const char* name) {
    char msg[128];
    SetWorkDir("DATA");
    FILE* f = FileOpen(name, "r");
    SetWorkDir("");
    int lineNo = 0;
    for (char* line = LoadLine(f); line; line = LoadLine(f)) {
        CPlantSurfEntry_5f9* e = 0;
        lineNo++;
        if (strcmp(line, ";the end") == 0)
            break;
        if (*line == ';')
            continue;
        unsigned col = 0;
        char delims[3] = " \t";
        char* tok = strtok(line, delims);
        CPlantSurf_5f9* surf = 0;
        do {
            switch (col) {
                case 0: {
                    unsigned short id = (unsigned short)gSurfaceInfos2_c0c750.GetSurfaceIdFromName(tok);
                    if (!id) {
                        sprintf(msg, "Unknown surface name '%s' in 'Plants.dat' (line %d)! See Andrzej to fix this.", tok, lineNo);
                        return false;
                    }
                    surf = GetSurfaceEntry(id);
                    if (!surf) {
                        if ((unsigned)gNumPlantSurfs_cc5dcc > 0x38)
                            return false;
                        surf = &gPlantSurfs_cc4230[gNumPlantSurfs_cc5dcc++];
                        gPlantSurfBySurface[id] = surf;
                        if (!surf)
                            return false;
                    }
                    break;
                }
                case 1: {
                    unsigned short k = (unsigned short)atoi(tok);
                    if (k > 2)
                        k = 0;
                    e = &surf->m_e[k];
                    break;
                }
                case 2: surf->field_0 = (short)atoi(tok); break;
                case 3: e->field_0 = (unsigned short)atoi(tok); break;
                case 4: e->field_2 = (unsigned short)atoi(tok); break;
                case 5: e->m_colour.r = (unsigned char)atoi(tok); break;
                case 6: e->m_colour.g = (unsigned char)atoi(tok); break;
                case 7: e->m_colour.b = (unsigned char)atoi(tok); break;
                case 8: e->field_8 = (unsigned char)atoi(tok); break;
                case 9: e->field_9 = (unsigned char)atoi(tok); break;
                case 10: e->m_colour.a = (unsigned char)atoi(tok); break;
                case 11: e->field_c = (float)atof(tok); break;
                case 12: e->field_10 = (float)atof(tok); break;
                case 13: e->field_14 = (float)atof(tok); break;
                case 14: e->field_18 = (float)atof(tok); break;
                case 15: e->field_20 = (float)atof(tok); break;
                case 16: e->field_24 = (float)atof(tok); break;
                case 17: e->field_1c = (float)atof(tok); break;
            }
            tok = strtok(0, delims);
            col++;
        } while (tok);
        if (col < 18)
            return false;
    }
    FileClose(f);
    return true;
}

// 0x5f96a0 target: ?Func_5f96a0@@YA_NXZ
__declspec(noinline) bool Func_5f96a0() { // kept out of line: Func_5f9750 calls it
    for (int i = 0; i < 0xb2; i++)
        gPlantSurfBySurface[i] = 0;
    gNumPlantSurfs_cc5dcc = 0;
    for (CPlantSurf_5f9* s = gPlantSurfs_cc4230; s < (CPlantSurf_5f9*)&gNumPlantSurfs_cc5dcc; s++) {
        s->field_0 = 0;
        for (int k = 0; k < 3; k++) {
            CPlantSurfEntry_5f9* e = &s->m_e[k];
            e->field_0 = 0xffff;
            e->field_2 = 0;
            e->m_colour = CRGBA_72f340(0xff, 0xff, 0xff, 0xff);
            e->field_8 = 0xff;
            e->field_9 = 0;
            e->field_c = 1.0f;
            e->field_10 = 1.0f;
            e->field_14 = 0.0f;
            e->field_18 = 0.0f;
            e->field_1c = 0.0f;
            e->field_20 = 0.0f;
            e->field_24 = 0.0f;
        }
    }
    return Func_5f9370("PLANTS.DAT") != false;
}

// 0x5f9750
bool Func_5f9750() {
    if (!Func_5f96a0())
        return false;
    gPlantLists_c908d8[0] = 0;
    gPlantLists_c908d8[1] = 0;
    gPlantLists_c908d8[2] = 0;
    gPlantLists_c908d8[3] = 0;
    gPlantFree54_c908d4 = gPlantRecs54_c90998;
    for (int i = 0; i < 256; i++) {
        CPlantRec54_5f9* r = &gPlantRecs54_c90998[i];
        for (int k = 0; k < 12; k++)
            r->field_0[k] = 0.0f;
        r->m_surface = 0;
        r->field_40 = 0;
        r->field_42 = 0;
        r->field_44 = 0;
        r->m_prev = i == 0 ? 0 : &gPlantRecs54_c90998[i - 1];
        r->m_next = i == 255 ? 0 : &gPlantRecs54_c90998[i + 1];
    }
    gPlantUsed14_c908ec = 0;
    gPlantFree14_c908e8 = gPlantRecs14_c95d98;
    for (int i = 0; i < 40; i++) {
        CPlantRec14_5f9* r = &gPlantRecs14_c95d98[i];
        r->m_entity = 0;
        r->m_tris = 0;
        r->m_numTris = 0;
        r->m_prev = i == 0 ? 0 : &gPlantRecs14_c95d98[i - 1];
        r->m_next = i == 39 ? 0 : &gPlantRecs14_c95d98[i + 1];
    }
    return true;
}

// the plant manager init: lists, PLANTS.DAT, the grass txd and textures, the 2x4 grass models
// 0x5f9900
bool Func_5f9900() {
    if (!Func_5f9750())
        return false;
    MakeSpaceFor(0x8800);
    Func_407e80();
    PushCurrentTxd();
    int slot = FindTxdSlot("grass_pc");
    if (slot == -1)
        slot = AddTxdSlot("grass_pc");
    LoadTxd(slot, "models\\grass\\plant1.txd");
    AddTxdRef(slot);
    SetCurrentTxd(slot);
    // unrolled in the original
    void* t;
    t = RwTextureRead_5f9("txgrass0_0", 0);
    ((char*)t)[0x50] = 2;
    ((char*)t)[0x51] = 0x11;
    gGrassTex_c908f0[0] = t;
    t = RwTextureRead_5f9("txgrass0_1", 0);
    ((char*)t)[0x50] = 2;
    ((char*)t)[0x51] = 0x11;
    gGrassTex_c908f0[1] = t;
    t = RwTextureRead_5f9("txgrass0_2", 0);
    ((char*)t)[0x50] = 2;
    ((char*)t)[0x51] = 0x11;
    gGrassTex_c908f0[2] = t;
    t = RwTextureRead_5f9("txgrass0_3", 0);
    ((char*)t)[0x50] = 2;
    ((char*)t)[0x51] = 0x11;
    gGrassTex_c908f0[3] = t;
    t = RwTextureRead_5f9("txgrass1_0", 0);
    ((char*)t)[0x50] = 2;
    ((char*)t)[0x51] = 0x11;
    gGrassTex_c908f0[4] = t;
    t = RwTextureRead_5f9("txgrass1_1", 0);
    ((char*)t)[0x50] = 2;
    ((char*)t)[0x51] = 0x11;
    gGrassTex_c908f0[5] = t;
    t = RwTextureRead_5f9("txgrass1_2", 0);
    ((char*)t)[0x50] = 2;
    ((char*)t)[0x51] = 0x11;
    gGrassTex_c908f0[6] = t;
    t = RwTextureRead_5f9("txgrass1_3", 0);
    ((char*)t)[0x50] = 2;
    ((char*)t)[0x51] = 0x11;
    gGrassTex_c908f0[7] = t;
    t = RwTextureRead_5f9("gras07Si", 0);
    ((char*)t)[0x50] = 2;
    ((char*)t)[0x51] = 0x11;
    gGrassShadowTex_c960c4 = t;
    PopCurrentTxd();
    Func_407e90();
    gGrassTexSets_c90930[0] = &gGrassTex_c908f0[0];
    gGrassTexSets_c90930[1] = &gGrassTex_c908f0[4];
    gGrassTexSets_c90930[2] = &gGrassTex_c908f0[0];
    gGrassTexSets_c90930[3] = &gGrassTex_c908f0[4];
    const char* names0[4] = {"grass0_1.dff", "grass0_2.dff", "grass0_3.dff", "grass0_4.dff"};
    if (!Func_5f91b0(gGrassAtomics0_c90940, names0))
        return false;
    const char* names1[4] = {"grass1_1.dff", "grass1_2.dff", "grass1_3.dff", "grass1_4.dff"};
    if (!Func_5f91b0(gGrassAtomics1_c90950, names1))
        return false;
    gGrassAtomicSets_c90980[0] = gGrassAtomics0_c90940;
    gGrassAtomicSets_c90980[1] = gGrassAtomics1_c90950;
    gGrassAtomicSets_c90980[2] = gGrassAtomics0_c90940;
    gGrassAtomicSets_c90980[3] = gGrassAtomics1_c90950;
    Func_5f6890(0, (intptr_t)gGrassAtomics0_c90940);
    Func_5f6890(1, (intptr_t)gGrassAtomicSets_c90980[0]);
    Func_5f6890(2, (intptr_t)gGrassAtomicSets_c90980[0]);
    Func_5f6890(3, (intptr_t)gGrassAtomicSets_c90980[0]);
    Func_5f67a0(3.0f, 60.0f);
    return true;
}

// 0x5f9690
bool Func_5f9690() { return true; }

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_943fe0; // 0x943fe0
// 0x89b8c0 target: ??__Eg_c8fb34@@YAXXZ
float g_c8fb34 = g_943fe0 * 10.0; // 0xc8fb34
extern float g_944078;            // 0x944078
// 0x89b8e0 target: ??__Eg_c8fd24@@YAXXZ
float g_c8fd24 = g_944078 * 10.0; // 0xc8fd24
extern float g_9440c4;            // 0x9440c4
// 0x89b9a0 target: ??__Eg_c960c8@@YAXXZ
float g_c960c8 = g_9440c4 * 10.0; // 0xc960c8
extern float g_9440e8;            // 0x9440e8
// 0x89b9c0 target: ??__Eg_c960cc@@YAXXZ
float g_c960cc = g_9440e8 * 10.0; // 0xc960cc

// the object is not identifiable: its dtor is empty
// 0x89b900 target: ??__EgStatic_89b900@@YAXXZ
// 0x89daa0 target: ??__FgStatic_89b900@@YAXXZ
CStaticE_89b900 gStatic_89b900;
// 0x5f6f70
CStatic_5f6f70::CStatic_5f6f70() {}
// 0x89b940 target: ??__Eg_c90998@@YAXXZ
// 0x89dac0 target: ??__Fg_c90998@@YAXXZ
CStatic_5f6f70 g_c90998[256]; // 0xc90998
// 0x5f6f50
CStatic_5f6f50::CStatic_5f6f50() {}
// 0x89b970 target: ??__Eg_c95d98@@YAXXZ
// 0x89dae0 target: ??__Fg_c95d98@@YAXXZ
CStatic_5f6f50 g_c95d98[40]; // 0xc95d98

// the colour object's class has an empty dtor (atexit of a `ret`, 0x89dab0), which the shared CRGBA_72f340
// does not declare: a derived placeholder gives the same code (unidiomatic, only to match)
struct CRGBA_c90990 : CRGBA_72f340 {
    CRGBA_c90990(unsigned char r, unsigned char g, unsigned char b, unsigned char a) : CRGBA_72f340(r, g, b, a) {}
    ~CRGBA_c90990() {}
};
// 0x89b910 target: ??__Eg_c90990@@YAXXZ
// 0x89dab0 target: ??__Fg_c90990@@YAXXZ
CRGBA_c90990 g_c90990(255, 255, 255, 255); // 0xc90990

// 0x5f6f80
CStatic_5f6f70::~CStatic_5f6f70() {}

// 0x5f6f60
CStatic_5f6f50::~CStatic_5f6f50() {}

extern double gDraft_8a1ed8;       // 0x8a1ed8
extern double gDraft_8afa50;       // 0x8afa50
extern unsigned int gDraft_943ff8; // 0x943ff8
extern unsigned int gDraft_944000; // 0x944000

// Field offsets follow the original object layout.
class CBulkView_5f1820 {
public:
    void Func_5f4fa0(int param_2);
};

// 0x5f29f0
unsigned int Func_5f29f0(int param_1) {
    if (*(int*)(gDraft_943ff8 + param_1) == 0) {
        return 0;
    }
    return *(unsigned int*)(*(int*)(gDraft_943ff8 + param_1) + 8);
}

// 0x5f3670
unsigned int Func_5f3670(int param_1) {
    if (*(int*)(gDraft_943ff8 + param_1) == 0) {
        return 0;
    }
    return *(unsigned int*)(*(int*)(gDraft_943ff8 + param_1) + 8);
}

// 0x5f45a0
unsigned int Func_5f45a0(int param_1) {
    if (*(int*)(gDraft_943ff8 + param_1) == 0) {
        return 0;
    }
    return *(unsigned int*)(*(int*)(gDraft_943ff8 + param_1) + 8);
}

// 0x5f4700
unsigned int Func_5f4700(int param_1) {
    if (*(int*)(gDraft_944000 + param_1) == 0) {
        return 0;
    }
    return *(unsigned int*)(*(int*)(gDraft_944000 + param_1) + 4);
}

// 0x5f4820
void Func_5f4820(char* param_1, float* param_2) {
    double fVar1 = 0.125; // kept as a double on the x87 stack (no float rounding of the scale)
    *param_2 = (float)(int)*param_1 * fVar1;
    param_2[1] = (float)(int)param_1[1] * fVar1;
    param_2[2] = (float)(int)param_1[2] * fVar1;
    param_2[3] = (float)(int)param_1[3] * fVar1;
    param_2[4] = (float)(unsigned char)param_1[4] * 0.003921568859368563;
    param_2[5] = *(float*)(param_1 + 8);
    return;
}

// 0x5f4fa0
void CBulkView_5f1820::Func_5f4fa0(int param_2) {
    int* param_1 = (int*)this;
    int iVar1;

    iVar1 = param_2 - *param_1 >> 3;
    *(unsigned char*)(param_1[1] + iVar1) = *(unsigned char*)(param_1[1] + iVar1) | 0x80;
    if (iVar1 < param_1[3]) {
        param_1[3] = iVar1;
    }
    return;
}

class CTypedBulkCall_5f4e10 {
public:
    int Call(); // 0x5f4e10
};
extern unsigned int gTypedDraft_943ffc; // 0x943ffc
extern unsigned int gTypedDraft_c8fc8c; // 0xc8fc8c

// 0x5f5290
// returns the slot's pointer (eax is live at every exit in the original)
float* Func_5f5290(int param_1) {
    float** slot = (float**)(gTypedDraft_943ffc + param_1);
    float* p = *slot;
    if (p == 0) {
        p = (float*)((CTypedBulkCall_5f4e10*)(gTypedDraft_c8fc8c))->Call();
        *slot = p;
        if (p == 0)
            return p;
        // float zeros: the original stores them with fldz/fst
        p[0] = 0.0f;
        p[2] = 0.0f;
        p[1] = 0.0f;
    }
    return p;
}

extern unsigned int gMoreDraft_944000;                                         // 0x944000
unsigned int* MoreBulkCall_821340(unsigned int*, unsigned int*, unsigned int); // 0x821340
unsigned int MoreBulkCall_828060(int*);                                        // 0x828060
void MoreBulkCall_5f4820(char*, float*);                                       // 0x5f4820

// 0x5f46b0
void Func_5f46b0(int param_1, int param_2) {
    int iVar1;

    iVar1 = *(int*)(gMoreDraft_944000 + param_1);
    if (iVar1 != 0) {
        if (param_2 != 0) {
            if (*(int*)(iVar1 + 4) != 0) {
                MoreBulkCall_828060((int*)(*(int*)(iVar1 + 4)));
                *(unsigned int*)(iVar1 + 4) = 0;
            }
            *(int*)(iVar1 + 4) = param_2;
            *(int*)(param_2 + 0x54) = *(int*)(param_2 + 0x54) + 1;
        }
        if (*(int*)(iVar1 + 4) != 0) {
            *(unsigned short*)(*(int*)(iVar1 + 4) + 0x50) = 0x1102;
        }
    }
    return;
}

// 0x5f48a0
unsigned int Func_5f48a0(unsigned int param_1, unsigned int param_2, int param_3, int param_4) {
    float local_1c[6];
    char* p = *(char**)(param_4 + param_3);
    char* q;
    if (p)
        q = p;
    else
        q = 0;
    MoreBulkCall_5f4820(q, local_1c);
    MoreBulkCall_821340((unsigned int*)param_1, (unsigned int*)local_1c, param_2);
    return param_1;
}

extern char* gMathDraft_944000;                                                // 0x944000
unsigned int* MathBulkCall_821340(unsigned int*, unsigned int*, unsigned int); // 0x821340

void* CrtMemcpy_854880(void* dst, const void* src, unsigned int n); // 0x854880
// 0x5f4950
unsigned int Func_5f4950(unsigned int param_1, unsigned int param_2, int param_3) {
    struct In {
        float f;
        char* p;
    };
    struct {
        float f;
        unsigned int b[6];
    } s;
    In* puVar1 = *(In**)(gMathDraft_944000 + param_3);
    s.f = 0.0f;
    s.b[0] = 0;
    s.b[1] = 0;
    s.b[2] = 0;
    s.b[3] = 0;
    s.b[4] = 0;
    s.b[5] = 0;
    if (puVar1) {
        s.f = puVar1->f;
        if (puVar1->p) {
            CrtMemcpy_854880(s.b, puVar1->p + 0x10, 0x18);
        }
    }
    MathBulkCall_821340((unsigned int*)(param_1), (unsigned int*)(&s), (unsigned int)(param_2));
    return param_1;
}

extern unsigned int gNextDraft_943ff8;    // 0x943ff8
extern unsigned int gNextDraft_d266ac;    // 0xd266ac
void* NextBulkCall_5f50e0(unsigned int*); // 0x5f50e0

struct Fld5f29a0 {
    int pad[2];
    Fld5f29a0* f8;
    char pad2[0x44];
    unsigned short w50;
};

// 0x5f29a0
void Func_5f29a0(int param_1, int param_2) {
    Fld5f29a0* e = (Fld5f29a0*)NextBulkCall_5f50e0((unsigned int*)(gNextDraft_943ff8 + param_1));
    if (e) {
        Fld5f29a0* o = (Fld5f29a0*)param_2;
        if (!o && param_1) {
            o = (Fld5f29a0*)*(int*)(*(int*)(gNextDraft_d266ac + param_1) + 4);
        }
        e->f8 = o;
        if (o) {
            (*(short*)&o->w50) = 0x1102;
        }
    }
}

// 0x5f3620
void Func_5f3620(int param_1, int param_2) {
    int* dst = (int*)NextBulkCall_5f50e0((unsigned int*)((void*)(gNextDraft_943ff8 + param_1)));
    if (dst) {
        if (param_2 == 0 && param_1 != 0)
            param_2 = *(int*)(*(int*)(gNextDraft_d266ac + param_1) + 4);
        dst[2] = param_2;
        unsigned short* p = (unsigned short*)param_2;
        if (p)
            p[0x28] = 0x1102;
    }
}

extern int gLayoutDraft_c8fb38;           // 0xc8fb38
extern int gLayoutDraft_c8fc78;           // 0xc8fc78
unsigned int LayoutBulkCall_828060(int*); // 0x828060
void LayoutBulkCall_5f5ca0();             // 0x5f5ca0

// 0x5f1850
void Func_5f1850() {
    int* piVar1;

    piVar1 = &gLayoutDraft_c8fb38;
    do {
        if (*piVar1 != 0) {
            LayoutBulkCall_828060((int*)(*piVar1));
            *piVar1 = 0;
        }
        piVar1 = piVar1 + 1;
    } while (piVar1 < &gLayoutDraft_c8fb38 + 16);
    LayoutBulkCall_5f5ca0();
    return;
}

// 0x5f3b90
unsigned int Func_5f3b90(int param_1) {
    int* piVar1;
    unsigned int uVar2;

    piVar1 = &gLayoutDraft_c8fc78;
    uVar2 = 0xc;
    int delta = param_1 - (intptr_t)piVar1; // hoisted: the original keeps param - &g in a register
    do {
        if (*(int*)(delta + (intptr_t)piVar1) != *piVar1) {
            return 0;
        }
        uVar2 = uVar2 - 4;
        piVar1 = piVar1 + 1;
    } while (uVar2 >= 4);
    return 1;
}

extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
extern unsigned int gBranchDraft_943ff8;    // 0x943ff8
void* BranchBulkCall_5f50e0(unsigned int*); // 0x5f50e0

// Field offsets follow the original object layout.
void Func_8534bd_5f(void* p); // 0x8534bd
class CBranchBulkView_5f1820 {
public:
    void* field_0;          // +0x0
    void* field_4;          // +0x4
    int field_8;            // +0x8
    int field_c;            // +0xc
    unsigned char field_10; // +0x10
    unsigned int* Func_5f4fc0(unsigned char param_2);
    unsigned int* Func_5f5020(unsigned char param_2);
    unsigned int* Func_5f5080(unsigned char param_2);
};

// 0x5f2ab0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void Func_5f2ab0(int param_1, float a, float b) {
    char* p = (char*)BranchBulkCall_5f50e0((unsigned int*)(gBranchDraft_943ff8 + param_1));
    if (p) {
        int x = (int)(a * 8.0);
        p[2] = x;
        int y = (int)(8.0 * b);
        p[3] = y;
    }
}

// +2/+3 are int 8-bit bitfields: only these make the float conversion call _ftol2_sse (see FxInfo.h)
struct Bulk5f3730 {
    int f0 : 8;
    int f1 : 8;
    int f2 : 8;
    int f3 : 8;
};

// 0x5f3730
void Func_5f3730(int offset, float a, float b) {
    Bulk5f3730* p = (Bulk5f3730*)BranchBulkCall_5f50e0((unsigned int*)(gBranchDraft_943ff8 + offset));
    if (p) {
        p->f2 = (int)(a * 8.0);
        p->f3 = (int)(8.0 * b);
    }
}

// 0x5f4fc0
unsigned int* CBranchBulkView_5f1820::Func_5f4fc0(unsigned char param_2) {
    if (field_8 > 0) {
        if (field_10) {
            Func_8534bd_5f(field_0);
            Func_8534bd_5f(field_4);
        }
        field_0 = 0;
        field_4 = 0;
        field_8 = 0;
        field_c = 0;
    }
    if (param_2 & 1)
        Func_8534bd_5f(this);
    return (unsigned int*)this;
}

// 0x5f5020
unsigned int* CBranchBulkView_5f1820::Func_5f5020(unsigned char param_2) {
    if (field_8 > 0) {
        if (field_10) {
            Func_8534bd_5f(field_0);
            Func_8534bd_5f(field_4);
        }
        field_0 = 0;
        field_4 = 0;
        field_8 = 0;
        field_c = 0;
    }
    if (param_2 & 1)
        Func_8534bd_5f(this);
    return (unsigned int*)this;
}

// 0x5f5080
unsigned int* CBranchBulkView_5f1820::Func_5f5080(unsigned char param_2) {
    if (field_8 > 0) {
        if (field_10) {
            Func_8534bd_5f(field_0);
            Func_8534bd_5f(field_4);
        }
        field_0 = 0;
        field_4 = 0;
        field_8 = 0;
        field_c = 0;
    }
    if (param_2 & 1)
        Func_8534bd_5f(this);
    return (unsigned int*)this;
}

class CSharedCode_403f40 {
public:
    bool CallShared_403f40(int); // 0x403f40
};

// Field offsets follow the original object layout.
class CSharedBulkView_5f1820 {
public:
    bool Func_5f49d0(int arg0);
    bool Func_5f4a60(int arg0);
    bool Func_5f4af0(int arg0);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x4];
    int field_4; // +0x4
};

// 0x5f49d0
bool CSharedBulkView_5f1820::Func_5f49d0(int arg0) {
    // bit 7 of the byte at arg0 + this->+4
    return (*(unsigned char*)(arg0 + this->field_4)) >> 7;
}

// 0x5f4a60
bool CSharedBulkView_5f1820::Func_5f4a60(int arg0) {
    // bit 7 of the byte at arg0 + this->+4
    return (*(unsigned char*)(arg0 + this->field_4)) >> 7;
}

// 0x5f4af0
bool CSharedBulkView_5f1820::Func_5f4af0(int arg0) {
    // bit 7 of the byte at arg0 + this->+4
    return (*(unsigned char*)(arg0 + this->field_4)) >> 7;
}

// ---- Drafted functions (26 unstarted functions) ----

// 0x5f1ac0
int* Func_5f1ac0(int* material, int dirtLevel) {
    if (*material != 0) {
        int cmp = (*(int (**)(int, const char*))(g_d23664 + 0x114))(*material + 0x10, "vehiclegrunge256");
        if (cmp == 0) {
            ApplyDirtMaterialTexture_5f1(material, gDirtTextures_c8fb38[dirtLevel]);
        }
    }
    return material;
}

// 0x5f1d00
void __fastcall Func_5f1d00(char* self, int, float shininess) {
    ((unsigned char*)self)[4] = (unsigned char)(shininess * 255.0);
}

void Func_829ee0_5f(int stride, int size, void* vb, unsigned offset);                 // 0x829ee0
int Func_82f280_5f(D3DVertexElem_5f1820* elems, void* outDecl);                       // 0x82f280
int Func_829d40_5f(int stride, int size, void** outVb, unsigned* outOffset);          // 0x829d40
void Func_7872c0_5f(unsigned char type, void* dst, void* src, int count, int stride); // 0x7872c0
void Func_788cd0_5f(unsigned char type, void* dst, void* src, int count, int stride); // 0x788cd0
int Func_7892d0_5f(void* dst, void* src, int count, int stride);                      // 0x7892d0

// 0x5f1da0
int Func_5f1da0(char* atomic, char* resEntryHeader, int reinstance) {
    unsigned int* geo = *(unsigned int**)(atomic + 0x18);
    unsigned int geoFlags = geo[2];
    unsigned short* morphTarget = (unsigned short*)geo[0x17];
    bool hasTexCoords = (geoFlags & 0x84) != 0;
    unsigned char hasNormals = (unsigned char)((geoFlags >> 4) & 1);
    unsigned char hasPrelit = (unsigned char)((geoFlags >> 3) & 1);
    D3DVertexElem_5f1820 elems[5];

    if (reinstance == 0) {
        int numVerts = (int)geo[5];
        void** vbPtr = (void**)(resEntryHeader + 0x10);
        *(int*)(resEntryHeader + 0x3c) = numVerts;
        if (*vbPtr != 0) {
            Func_829ee0_5f(*(int*)(resEntryHeader + 0x18), *(int*)(resEntryHeader + 0x18) * numVerts, *vbPtr, *(unsigned*)(resEntryHeader + 0x14));
            *vbPtr = 0;
        }
        unsigned short offset = 0xc;
        *(unsigned*)(resEntryHeader + 0x14) = 0;
        elems[0].stream = 0;
        elems[0].offset = 0;
        elems[0].type = 2;
        elems[0].method = 0;
        elems[0].usage = 0;
        elems[0].usageIndex = 0;
        int idx = 1;
        *(int*)(resEntryHeader + 0x18) = 0xc;
        *(unsigned*)(resEntryHeader + 0x1c) = 2;

        if (hasTexCoords) {
            elems[1].stream = 0;
            elems[1].offset = 0xc;
            elems[1].type = 1;
            elems[1].method = 0;
            elems[1].usage = 5;
            elems[1].usageIndex = 0;
            idx = 2;
            offset = 0x14;
            *(int*)(resEntryHeader + 0x18) = 0x14;
            *(unsigned short*)(resEntryHeader + 0x1c) = 0x12;
        }
        if (hasNormals) {
            *(int*)(resEntryHeader + 0x18) += 0xc;
            elems[idx].stream = 0;
            elems[idx].offset = offset;
            elems[idx].type = 2;
            elems[idx].method = 0;
            elems[idx].usage = 3;
            elems[idx].usageIndex = 0;
            idx++;
            offset += 0xc;
            *(unsigned short*)(resEntryHeader + 0x1c) |= 4;
        }
        if (hasPrelit) {
            *(int*)(resEntryHeader + 0x18) += 4;
            elems[idx].stream = 0;
            elems[idx].offset = offset;
            elems[idx].type = 4;
            elems[idx].method = 0;
            elems[idx].usage = 10;
            elems[idx].usageIndex = 0;
            idx++;
            *(unsigned short*)(resEntryHeader + 0x1c) |= 8;
        }
        elems[idx].stream = 0xff;
        elems[idx].offset = 0;
        elems[idx].type = 0x11;
        elems[idx].method = 0;
        elems[idx].usage = 0;
        elems[idx].usageIndex = 0;

        if (!Func_82f280_5f(elems, resEntryHeader + 0x34))
            return 0;
        *(unsigned char*)(resEntryHeader + 0x1e) = 1;
        if (!Func_829d40_5f(*(int*)(resEntryHeader + 0x18), *(int*)(resEntryHeader + 0x3c) * *(int*)(resEntryHeader + 0x18), vbPtr, (unsigned*)(resEntryHeader + 0x14)))
            return 0;

        int numMeshes = *(int*)(resEntryHeader + 4);
        *(int*)(resEntryHeader + 0x30) = 0;
        if (numMeshes > 0) {
            int* meshBaseVert = (int*)(resEntryHeader + 0x54);
            unsigned baseOffset = *(unsigned*)(resEntryHeader + 0x14) / *(unsigned*)(resEntryHeader + 0x18);
            for (int i = 0; i < numMeshes; i++, meshBaseVert += 9) {
                *meshBaseVert = (int)baseOffset + meshBaseVert[-4];
            }
        }
    } else {
        unsigned numElems = 0;
        void* decl = *(void**)(resEntryHeader + 0x34);
        (*(void(__stdcall**)(void*, D3DVertexElem_5f1820*, unsigned*))(*(void***)decl + 4))(decl, elems, &numElems);
    }

    char* lockedData = 0;
    unsigned short lockFlags;
    void* vb = *(void**)(resEntryHeader + 0x10);
    if (reinstance == 0) {
        lockFlags = 0xfff;
        (*(void(__stdcall**)(void*, unsigned, unsigned, char**, unsigned))(*(void***)vb + 0xb))(
            vb, *(unsigned*)(resEntryHeader + 0x14), *(int*)(resEntryHeader + 0x18) * *(int*)(resEntryHeader + 0x3c), &lockedData, 0x800);
    } else {
        lockFlags = *(unsigned short*)(geo + 3);
        if (lockFlags != 0xfff && (lockFlags & *(unsigned short*)(resEntryHeader + 0x1c)) == 0)
            return 1;
        (*(void(__stdcall**)(void*, unsigned, unsigned, char**, unsigned))(*(void***)vb + 0xb))(
            vb, *(unsigned*)(resEntryHeader + 0x14), *(int*)(resEntryHeader + 0x18) * *(int*)(resEntryHeader + 0x3c), &lockedData, 0x800);
    }

    if (lockedData != 0) {
        if ((lockFlags & 2) != 0) {
            int i = 0;
            while (elems[i].usage != 0 || elems[i].usageIndex != 0) i++;
            Func_7872c0_5f(elems[i].type, lockedData + elems[i].offset, *(void**)(morphTarget + 10), *(int*)(resEntryHeader + 0x3c), *(int*)(resEntryHeader + 0x18 + elems[i].stream * 0x10));
        }
        if (hasTexCoords && (lockFlags & 0x10) != 0) {
            int i = 0;
            while (elems[i].usage != 5 || elems[i].usageIndex != 0) i++;
            Func_788cd0_5f(elems[i].type, lockedData + elems[i].offset, (void*)geo[0xd], *(int*)(resEntryHeader + 0x3c), *(int*)(resEntryHeader + 0x18 + elems[i].stream * 0x10));
        }
        if (hasNormals && (lockFlags & 4) != 0) {
            int i = 0;
            while (elems[i].usage != 3 || elems[i].usageIndex != 0) i++;
            Func_7872c0_5f(elems[i].type, lockedData + elems[i].offset, *(void**)(morphTarget + 0xc), *(int*)(resEntryHeader + 0x3c), *(int*)(resEntryHeader + 0x18 + elems[i].stream * 0x10));
        }
        if (hasPrelit && (lockFlags & 8) != 0) {
            int i = 0;
            while (elems[i].usage != 10 || elems[i].usageIndex != 0) i++;
            char* extraColors = *(char**)(gPlugin + (char*)geo);
            int numMeshes = *(int*)(resEntryHeader + 4);
            int stride = *(int*)(resEntryHeader + 0x18);
            int* mesh = (int*)(resEntryHeader + 0x44);
            for (int m = 0; m < numMeshes; m++, mesh += 9) {
                mesh[2] = Func_7892d0_5f(lockedData + elems[i].offset + mesh[0] * stride, extraColors + mesh[0] * 4, mesh[5], stride);
            }
        }
        (*(void(__stdcall**)(void*))(*(void***)vb + 0xc))(vb);
    }
    return 1;
}

extern char* g_d13c40_5f;      // 0xd13c40
extern int g_d13c44_5f;        // 0xd13c44
extern int g_959d58_5f;        // 0x959d58
extern int g_959d5c_5f;        // 0x959d5c
extern int g_959d60_5f;        // 0x959d60
extern float g_959d64_5f;      // 0x959d64
int Func_78aa50_5f(int);       // 0x78aa50
void Func_78adf0_5f(int, int); // 0x78adf0

// 0x5f2190
void Func_5f2190(char* atomic) {
    if ((*(unsigned char*)(*(char**)(atomic + 0x18) + 8) & 0x20) != 0) {
        gAmbient_959d58[0] = *(float*)(g_d13c40_5f + 0x18);
        gAmbient_959d58[1] = *(float*)(g_d13c40_5f + 0x1c);
        gAmbient_959d58[2] = *(float*)(g_d13c40_5f + 0x20);
        g_959d64_5f = 1.0f;
        int light = Func_78aa50_5f(g_d13c44_5f);
        Func_78adf0_5f(light, 1);
        return;
    }
    Func_78adf0_5f(0, 1);
    SetRenderState(0x8b, 0);
}

__declspec(noinline) void* DuplicateEnvMat_5f50e0(int** slot);
// 0x5f2a10
void Func_5f2a10(char* material, float scaleX, float scaleY) {
    signed char* env = (signed char*)DuplicateEnvMat_5f50e0((int**)(gPlugin_943ff8 + material));
    if (env != 0) {
        env[0] = (signed char)(int)(scaleX * 8.0f);
        env[1] = (signed char)(int)(scaleY * 8.0f);
    }
}

// 0x5f2b50
void Func_5f2b50(char* material, float shininess) {
    unsigned char* env = (unsigned char*)DuplicateEnvMat_5f50e0((int**)(gPlugin_943ff8 + material));
    if (env != 0) {
        env[4] = (unsigned char)(int)(shininess * 255.0f);
    }
}

// 0x5f2ea0
int Func_5f2ea0(char* atomic, char* resEntryHeader, int reinstance) {
    unsigned int* geo = *(unsigned int**)(atomic + 0x18);
    unsigned int geoFlags = geo[2];
    unsigned short* morphTarget = (unsigned short*)geo[0x17];
    bool hasTexCoords = (geoFlags & 0x84) != 0;
    unsigned char hasNormals = (unsigned char)((geoFlags >> 4) & 1);
    unsigned char hasPrelit = (unsigned char)((geoFlags >> 3) & 1);
    D3DVertexElem_5f1820 elems[5];

    if (reinstance == 0) {
        int numVerts = (int)geo[5];
        void** vbPtr = (void**)(resEntryHeader + 0x10);
        *(int*)(resEntryHeader + 0x3c) = numVerts;
        if (*vbPtr != 0) {
            Func_829ee0_5f(*(int*)(resEntryHeader + 0x18), *(int*)(resEntryHeader + 0x18) * numVerts, *vbPtr, *(unsigned*)(resEntryHeader + 0x14));
            *vbPtr = 0;
        }
        *(unsigned*)(resEntryHeader + 0x14) = 0;
        elems[0].stream = 0;
        elems[0].offset = 0;
        elems[0].type = 2;
        elems[0].method = 0;
        elems[0].usage = 0;
        elems[0].usageIndex = 0;
        int idx = 1;
        unsigned short offset = 0xc;
        *(int*)(resEntryHeader + 0x18) = 0xc;
        *(unsigned*)(resEntryHeader + 0x1c) = 2;

        if (hasTexCoords) {
            elems[1].stream = 0;
            elems[1].offset = 0xc;
            elems[1].type = 1;
            elems[1].method = 0;
            elems[1].usage = 5;
            elems[1].usageIndex = 0;
            idx = 2;
            offset = 0x14;
            *(int*)(resEntryHeader + 0x18) = 0x14;
            *(unsigned short*)(resEntryHeader + 0x1c) = 0x12;
        }
        if (hasNormals) {
            *(int*)(resEntryHeader + 0x18) += 0xc;
            elems[idx].stream = 0;
            elems[idx].offset = offset;
            elems[idx].type = 2;
            elems[idx].method = 0;
            elems[idx].usage = 3;
            elems[idx].usageIndex = 0;
            idx++;
            offset += 0xc;
            *(unsigned short*)(resEntryHeader + 0x1c) |= 4;
        }
        if (hasPrelit) {
            *(int*)(resEntryHeader + 0x18) += 0xc;
            elems[idx].stream = 0;
            elems[idx].offset = offset;
            elems[idx].type = 4;
            elems[idx].method = 0;
            elems[idx].usage = 10;
            elems[idx].usageIndex = 0;
            idx++;
            *(unsigned short*)(resEntryHeader + 0x1c) |= 8;
        }
        elems[idx].stream = 0xff;
        elems[idx].offset = 0;
        elems[idx].type = 0x11;
        elems[idx].method = 0;
        elems[idx].usage = 0;
        elems[idx].usageIndex = 0;

        if (!Func_82f280_5f(elems, resEntryHeader + 0x34))
            return 0;
        *(unsigned char*)(resEntryHeader + 0x1e) = 1;
        if (!Func_829d40_5f(*(int*)(resEntryHeader + 0x18), *(int*)(resEntryHeader + 0x3c) * *(int*)(resEntryHeader + 0x18), vbPtr, (unsigned*)(resEntryHeader + 0x14)))
            return 0;

        int numMeshes = *(int*)(resEntryHeader + 4);
        *(int*)(resEntryHeader + 0x30) = 0;
        if (numMeshes > 0) {
            int* meshBaseVert = (int*)(resEntryHeader + 0x54);
            unsigned baseOffset = *(unsigned*)(resEntryHeader + 0x14) / *(unsigned*)(resEntryHeader + 0x18);
            for (int i = 0; i < numMeshes; i++, meshBaseVert += 9) {
                *meshBaseVert = (int)baseOffset + meshBaseVert[-4];
            }
        }
    } else {
        unsigned numElems = 0;
        void* decl = *(void**)(resEntryHeader + 0x34);
        (*(void(__stdcall**)(void*, D3DVertexElem_5f1820*, unsigned*))(*(void***)decl + 4))(decl, elems, &numElems);
    }

    char* lockedData = 0;
    unsigned short lockFlags;
    void* vb = *(void**)(resEntryHeader + 0x10);
    if (reinstance == 0) {
        lockFlags = 0xfff;
        (*(void(__stdcall**)(void*, unsigned, unsigned, char**, unsigned))(*(void***)vb + 0xb))(
            vb, *(unsigned*)(resEntryHeader + 0x14), *(int*)(resEntryHeader + 0x18) * *(int*)(resEntryHeader + 0x3c), &lockedData, 0x800);
    } else {
        lockFlags = *(unsigned short*)(geo + 3);
        if (lockFlags != 0xfff && (lockFlags & *(unsigned short*)(resEntryHeader + 0x1c)) == 0)
            return 1;
        (*(void(__stdcall**)(void*, unsigned, unsigned, char**, unsigned))(*(void***)vb + 0xb))(
            vb, *(unsigned*)(resEntryHeader + 0x14), *(int*)(resEntryHeader + 0x18) * *(int*)(resEntryHeader + 0x3c), &lockedData, 0x800);
    }

    if (lockedData != 0) {
        if ((lockFlags & 2) != 0) {
            int i = 0;
            while (elems[i].usage != 0 || elems[i].usageIndex != 0) i++;
            Func_7872c0_5f(elems[i].type, lockedData + elems[i].offset, *(void**)(morphTarget + 10), *(int*)(resEntryHeader + 0x3c), *(int*)(resEntryHeader + 0x18 + elems[i].stream * 0x10));
        }
        if (hasTexCoords && (lockFlags & 0x10) != 0) {
            int i = 0;
            while (elems[i].usage != 5 || elems[i].usageIndex != 0) i++;
            Func_788cd0_5f(elems[i].type, lockedData + elems[i].offset, (void*)geo[0xd], *(int*)(resEntryHeader + 0x3c), *(int*)(resEntryHeader + 0x18 + elems[i].stream * 0x10));
        }
        if (hasNormals && (lockFlags & 4) != 0) {
            int i = 0;
            while (elems[i].usage != 3 || elems[i].usageIndex != 0) i++;
            Func_7872c0_5f(elems[i].type, lockedData + elems[i].offset, *(void**)(morphTarget + 0xc), *(int*)(resEntryHeader + 0x3c), *(int*)(resEntryHeader + 0x18 + elems[i].stream * 0x10));
        }
        if (hasPrelit && (lockFlags & 8) != 0) {
            int i = 0;
            while (elems[i].usage != 10 || elems[i].usageIndex != 0) i++;
            char* prelit = (char*)geo[0xc];
            int numMeshes = *(int*)(resEntryHeader + 4);
            int stride = *(int*)(resEntryHeader + 0x18);
            int* mesh = (int*)(resEntryHeader + 0x44);
            for (int m = 0; m < numMeshes; m++, mesh += 9) {
                mesh[2] = Func_7892d0_5f(lockedData + elems[i].offset + mesh[0] * stride, prelit + mesh[0] * 4, mesh[5], stride);
            }
        }
        (*(void(__stdcall**)(void*))(*(void***)vb + 0xc))(vb);
    }
    return 1;
}

extern float g_c8fbd0_5f; // 0xc8fbd0
extern float g_c8fbe4_5f; // 0xc8fbe4
extern float g_c8fbf8_5f; // 0xc8fbf8
extern float g_c8fc0c_5f; // 0xc8fc0c

// 0x5f3290
void Func_5f3290(char* repEntry, void* object, unsigned char type, unsigned flags) {
    int lighting = 0;
    Func_78b580(object, type);
    GetRenderState_830b70(0x89, &lighting);
    bool plain;
    if (!lighting && !(flags & 8)) {
        plain = true;
        Func_8326c0(0, 0);
        SetRenderState(0x3c, 0xff000000);
        Func_830b90(0, 1, 3);
        Func_830b90(0, 3, 3);
        Func_830b90(0, 4, 3);
        Func_830b90(0, 6, 3);
    } else {
        plain = false;
    }
    char* header = repEntry + 0x18;
    char* mesh = header + 0x40;
    if (*(int*)(header + 8))
        Func_82ea10(*(int*)(header + 8));
    Func_82e8e0(header + 0x10, *(int*)(header + 0x30));
    Func_82e7c0(*(int*)(header + 0x34));
    for (int n = *(int*)(header + 4); n > 0; n--, mesh += 0x24) {
        char* mat = *(char**)(mesh + 8);
        char* env = *(char**)(mat + gPlugin_943ff8);
        unsigned char mflags = mat[0x10];
        Func_830b90(1, 1, 1);
        Func_830b90(2, 1, 1);
        if (mflags & 1) {
            (*(void (**)(int, int))(g_d23664 + 0x20))(2, 1);
            g_c8fbd0_5f = (float)(env[0] * 0.125);
            g_c8fbe4_5f = (float)(env[1] * 0.125);
            g_c8fc0c_5f = 1.0f;
            g_c8fbf8_5f = 1.0f;
            Func_8326c0(*(int*)(env + 8), 1);
            int f = (int)((float)((unsigned char)env[4] * 0.003921568859368563) * 254.0);
            if (f > 0xff)
                f = 0xff;
            unsigned c = (unsigned char)f;
            SetRenderState(0x3c, ((c | 0xffffff00) << 8 | c) << 8 | c);
            Func_830b90(1, 1, 0x19);
            Func_830b90(1, 0x1a, 1);
            Func_830b90(1, 2, 2);
            Func_830b90(1, 3, 3);
            Func_830b90(1, 4, 3);
            Func_830b90(1, 5, 2);
            Func_830b90(1, 6, 1);
            Func_830b90(1, 0xb, 0x10001);
            Func_830b90(1, 0x18, 0);
            Func_830b90(2, 1, 1);
        }
        SetAlpha(*(int*)(mesh + 0xc) == 0 && (unsigned char)(*(char**)(mesh + 8))[7] == 0xff ? 0 : 1);
        if (plain)
            Func_5f6200((CD3D9DrawRecord_5f6200*)header, (CD3D9DrawRecord_5f6200*)mesh);
        else {
            if (lighting)
                Func_830d20((intptr_t)(*(char**)(mesh + 8) + 0xc), (intptr_t)(*(char**)(mesh + 8) + 4), flags);
            Func_5f6260((CD3D9DrawRecord_5f6200*)header, (CD3D9DrawRecord_5f6200*)mesh, (char)flags, **(int**)(mesh + 8));
        }
    }
    Func_830b90(1, 1, 1);
    Func_830b90(1, 4, 1);
    Func_830b90(1, 0xb, 1);
    Func_830b90(1, 0x18, 0);
}

__declspec(noinline) void* DuplicateEnvMat_5f50e0(int** slot);
// 0x5f3690
void Func_5f3690(char* material, float scaleX, float scaleY) {
    signed char* env = (signed char*)DuplicateEnvMat_5f50e0((int**)(gPlugin_943ff8 + material));
    if (env != 0) {
        env[0] = (signed char)(int)(scaleX * 8.0f);
        env[1] = (signed char)(int)(scaleY * 8.0f);
    }
}

// 0x5f37d0
void Func_5f37d0(char* material, float shininess) {
    unsigned char* env = (unsigned char*)DuplicateEnvMat_5f50e0((int**)(gPlugin_943ff8 + material));
    if (env != 0) {
        env[4] = (unsigned char)(int)(shininess * 255.0f);
    }
}

// 0x5f3bf0
int Func_5f3bf0(char* atomic, char* resEntryHeader, int reinstance) {
    char* geo = *(char**)(atomic + 0x18);
    unsigned int geoFlags = *(unsigned int*)(geo + 8);
    char* morphTarget = *(char**)(geo + 0x5c);
    bool hasTexCoords1 = (geoFlags & 0x84) != 0;
    unsigned char hasTexCoords2 = (unsigned char)((geoFlags >> 7) & 1);
    unsigned char hasNormals = (unsigned char)((geoFlags >> 4) & 1);
    D3DVertexElem_5f1820 elems[5];

    if (reinstance == 0) {
        int numVerts = *(int*)(geo + 0x14);
        *(int*)(resEntryHeader + 0x3c) = numVerts;
        if (*(void**)(resEntryHeader + 0x10) != 0) {
            Func_829ee0_5f(*(int*)(resEntryHeader + 0x18), *(int*)(resEntryHeader + 0x18) * numVerts, *(void**)(resEntryHeader + 0x10), *(unsigned*)(resEntryHeader + 0x14));
            *(void**)(resEntryHeader + 0x10) = 0;
        }
        unsigned* vbOffsetPtr = (unsigned*)(resEntryHeader + 0x14);
        *vbOffsetPtr = 0;
        elems[0].stream = 0;
        elems[0].offset = 0;
        elems[0].type = 2;
        elems[0].method = 0;
        elems[0].usage = 0;
        elems[0].usageIndex = 0;
        int idx = 1;
        unsigned short offset = 0xc;
        *(int*)(resEntryHeader + 0x18) = 0xc;
        *(unsigned*)(resEntryHeader + 0x1c) = 2;

        if (hasTexCoords1) {
            elems[1].stream = 0;
            elems[1].offset = 0xc;
            elems[1].type = 1;
            elems[1].method = 0;
            elems[1].usage = 5;
            elems[1].usageIndex = 0;
            idx = 2;
            offset = 0x14;
            *(int*)(resEntryHeader + 0x18) = 0x14;
            *(unsigned short*)(resEntryHeader + 0x1c) = 0x12;
        }
        if (hasTexCoords2) {
            *(int*)(resEntryHeader + 0x18) += 8;
            elems[idx].stream = 0;
            elems[idx].offset = offset;
            elems[idx].type = 1;
            elems[idx].method = 0;
            elems[idx].usage = 5;
            elems[idx].usageIndex = 1;
            idx++;
            offset += 8;
            *(unsigned short*)(resEntryHeader + 0x1c) |= 0x20;
        }
        if (hasNormals) {
            *(int*)(resEntryHeader + 0x18) += 0xc;
            elems[idx].stream = 0;
            elems[idx].offset = offset;
            elems[idx].type = 2;
            elems[idx].method = 0;
            elems[idx].usage = 3;
            elems[idx].usageIndex = 0;
            idx++;
            *(unsigned short*)(resEntryHeader + 0x1c) |= 4;
        }
        elems[idx].stream = 0xff;
        elems[idx].offset = 0;
        elems[idx].type = 0x11;
        elems[idx].method = 0;
        elems[idx].usage = 0;
        elems[idx].usageIndex = 0;

        if (!Func_82f280_5f(elems, resEntryHeader + 0x34))
            return 0;
        *(unsigned char*)(resEntryHeader + 0x1e) = 1;
        if (!Func_829d40_5f(*(int*)(resEntryHeader + 0x18), *(int*)(resEntryHeader + 0x3c) * *(int*)(resEntryHeader + 0x18), (void**)(resEntryHeader + 0x10), vbOffsetPtr))
            return 0;

        int numMeshes = *(int*)(resEntryHeader + 4);
        *(int*)(resEntryHeader + 0x30) = 0;
        if (numMeshes > 0) {
            int* meshBaseVert = (int*)(resEntryHeader + 0x54);
            unsigned baseOffset = *vbOffsetPtr / *(unsigned*)(resEntryHeader + 0x18);
            for (int i = 0; i < numMeshes; i++, meshBaseVert += 9) {
                *meshBaseVert = (int)baseOffset + meshBaseVert[-4];
            }
        }
    } else {
        unsigned numElems = 0;
        void* decl = *(void**)(resEntryHeader + 0x34);
        (*(void(__stdcall**)(void*, D3DVertexElem_5f1820*, unsigned*))(*(void***)decl + 4))(decl, elems, &numElems);
    }

    void* vb = *(void**)(resEntryHeader + 0x10);
    char* lockedData = 0;
    unsigned short lockFlags;
    if (reinstance == 0) {
        lockFlags = 0xfff;
        (*(void(__stdcall**)(void*, unsigned, unsigned, char**, unsigned))(*(void***)vb + 0xb))(
            vb, *(unsigned*)(resEntryHeader + 0x14), *(int*)(resEntryHeader + 0x18) * *(int*)(resEntryHeader + 0x3c), &lockedData, 0x800);
    } else {
        lockFlags = *(unsigned short*)(geo + 0xc);
        if (lockFlags != 0xfff && (lockFlags & *(unsigned short*)(resEntryHeader + 0x1c)) == 0)
            return 1;
        (*(void(__stdcall**)(void*, unsigned, unsigned, char**, unsigned))(*(void***)vb + 0xb))(
            vb, *(unsigned*)(resEntryHeader + 0x14), *(int*)(resEntryHeader + 0x18) * *(int*)(resEntryHeader + 0x3c), &lockedData, 0x800);
    }

    if (lockedData != 0) {
        if ((lockFlags & 2) != 0) {
            int i = 0;
            while (elems[i].usage != 0 || elems[i].usageIndex != 0) i++;
            Func_7872c0_5f(elems[i].type, lockedData + elems[i].offset, *(void**)(morphTarget + 0x14), *(int*)(resEntryHeader + 0x3c), *(int*)(resEntryHeader + 0x18 + elems[i].stream * 0x10));
        }
        if (hasTexCoords1 && (lockFlags & 0x10) != 0) {
            int i = 0;
            while (elems[i].usage != 5 || elems[i].usageIndex != 0) i++;
            Func_788cd0_5f(elems[i].type, lockedData + elems[i].offset, *(void**)(geo + 0x34), *(int*)(resEntryHeader + 0x3c), *(int*)(resEntryHeader + 0x18 + elems[i].stream * 0x10));
        }
        if (hasTexCoords2 && (lockFlags & 0x20) != 0) {
            int i = 0;
            while (elems[i].usage != 5 || elems[i].usageIndex != 1) i++;
            Func_788cd0_5f(elems[i].type, lockedData + elems[i].offset, *(void**)(geo + 0x38), *(int*)(resEntryHeader + 0x3c), *(int*)(resEntryHeader + 0x18 + elems[i].stream * 0x10));
        }
        if (hasNormals && (lockFlags & 4) != 0) {
            int i = 0;
            while (elems[i].usage != 3 || elems[i].usageIndex != 0) i++;
            Func_7872c0_5f(elems[i].type, lockedData + elems[i].offset, *(void**)(morphTarget + 0x18), *(int*)(resEntryHeader + 0x3c), *(int*)(resEntryHeader + 0x18 + elems[i].stream * 0x10));
        }
        (*(void(__stdcall**)(void*))(*(void***)vb + 0xc))(vb);
    }
    return 1;
}

void Func_8534bd_5f(void* p);     // 0x8534bd
extern unsigned int* g_c8fc8c_5f; // 0xc8fc8c
extern unsigned int* g_c8fc90_5f; // 0xc8fc90

// 0x5f5ca0
void Func_5f5ca0() {
    unsigned int* pool = (unsigned int*)gEnvMatPool_5f4;
    if (pool != 0) {
        if ((int)pool[2] > 0) {
            if (*(char*)(pool + 4) != 0) {
                Func_8534bd_5f((void*)pool[0]);
                Func_8534bd_5f((void*)pool[1]);
            }
            pool[0] = 0;
            pool[1] = 0;
            pool[2] = 0;
            pool[3] = 0;
        }
        Func_8534bd_5f(pool);
    }
    gEnvMatPool_5f4 = 0;

    pool = g_c8fc8c_5f;
    if (pool != 0) {
        if ((int)pool[2] > 0) {
            if (*(char*)(pool + 4) != 0) {
                Func_8534bd_5f((void*)pool[0]);
                Func_8534bd_5f((void*)pool[1]);
            }
            pool[0] = 0;
            pool[1] = 0;
            pool[2] = 0;
            pool[3] = 0;
        }
        Func_8534bd_5f(pool);
    }
    g_c8fc8c_5f = 0;

    pool = g_c8fc90_5f;
    if (pool != 0) {
        if ((int)pool[2] > 0) {
            if (*(char*)(pool + 4) != 0) {
                Func_8534bd_5f((void*)pool[0]);
                Func_8534bd_5f((void*)pool[1]);
            }
            pool[0] = 0;
            pool[1] = 0;
            pool[2] = 0;
            pool[3] = 0;
        }
        Func_8534bd_5f(pool);
    }
    g_c8fc90_5f = 0;

    if (gPipeVehicle_c8fc84 != 0) {
        Func_83a070((void*)gPipeVehicle_c8fc84);
        gPipeVehicle_c8fc84 = 0;
    }
}

// 0x5f5e70
void Func_5f5e70(char* material, float scaleX, float scaleY) {
    int** slot = (int**)(gPlugin_943ff8 + material);
    int* env = *slot;
    if (env == gDefaultEnvMat_5f4) {
        env = (int*)gEnvMatPool_5f4->New();
        *slot = env;
        if (!env)
            return;
        env[0] = gDefaultEnvMat_5f4[0];
        env[1] = gDefaultEnvMat_5f4[1];
        env[2] = gDefaultEnvMat_5f4[2];
    }
    if (env != 0) {
        ((signed char*)env)[0] = (signed char)(int)(scaleX * 8.0f);
        ((signed char*)env)[1] = (signed char)(int)(scaleY * 8.0f);
    }
}

// 0x5f5ee0
void Func_5f5ee0(char* material, float transX, float transY) {
    int** slot = (int**)(gPlugin_943ff8 + material);
    int* env = *slot;
    if (env == gDefaultEnvMat_5f4) {
        env = (int*)gEnvMatPool_5f4->New();
        *slot = env;
        if (!env)
            return;
        env[0] = gDefaultEnvMat_5f4[0];
        env[1] = gDefaultEnvMat_5f4[1];
        env[2] = gDefaultEnvMat_5f4[2];
    }
    if (env != 0) {
        ((signed char*)env)[2] = (signed char)(int)(transX * 8.0f);
        ((signed char*)env)[3] = (signed char)(int)(transY * 8.0f);
    }
}

// 0x5f5f50
void Func_5f5f50(char* material, float shininess) {
    int** slot = (int**)(gPlugin_943ff8 + material);
    int* env = *slot;
    if (env == gDefaultEnvMat_5f4) {
        env = (int*)gEnvMatPool_5f4->New();
        *slot = env;
        if (!env)
            return;
        env[0] = gDefaultEnvMat_5f4[0];
        env[1] = gDefaultEnvMat_5f4[1];
        env[2] = gDefaultEnvMat_5f4[2];
    }
    if (env != 0) {
        ((unsigned char*)env)[4] = (unsigned char)(int)(shininess * 255.0f);
    }
}

extern int g_c8fd20_5f; // 0xc8fd20
void Func_5f67d0_cb();  // 0x5f67d0

// 0x5f6800
void Func_5f6800(char* atomic, int data, int val) {
    g_c8fd20_5f = val;
    Func_780f80(*(int*)(atomic + 0x18), (intptr_t)Func_5f67d0_cb, (intptr_t)&data);
}

extern CCamera gCamera_5f; // 0xbfc448 (ecx of 0x421df0)
extern char g_bfce94_5f[]; // 0xbfce94
extern char g_bfcdb8_5f;   // 0xbfcdb8
extern char g_bfcedc_5f[]; // 0xbfcedc

// 0x5f7210
int Func_5f7210(char* obj) {
    float radius = *(float*)(obj + 0x30);
    if (gCamera_5f.IsSphereVisibleM((CVector*)(obj + 0x24), radius, g_bfce94_5f) != 0)
        return 1;
    if (g_bfcdb8_5f != 0 && gCamera_5f.IsSphereVisibleM((CVector*)(obj + 0x24), radius, g_bfcedc_5f) != 0)
        return 1;
    return 0;
}

// 0x5f7330
void Func_5f7330(char** srcList, char** dstList, char* node) {
    char* prev = *(char**)(node + 0x10);
    if (prev == 0) {
        char* next = *(char**)(node + 0xc);
        *srcList = next;
        if (next != 0)
            *(char**)(next + 0x10) = 0;
    } else if (*(char**)(node + 0xc) == 0) {
        *(char**)(prev + 0xc) = 0;
    } else {
        *(char**)(*(char**)(node + 0xc) + 0x10) = prev;
        *(char**)(*(char**)(node + 0x10) + 0xc) = *(char**)(node + 0xc);
    }
    *(char**)(node + 0xc) = *dstList;
    *(char**)(node + 0x10) = 0;
    *dstList = node;
    if (*(char**)(node + 0xc) != 0)
        *(char**)(*(char**)(node + 0xc) + 0x10) = node;
}

extern int* g_c908e8_5f;       // 0xc908e8
extern int* g_c908ec_5f;       // 0xc908ec
extern int g_c908f0_5f[16];    // 0xc908f0
extern int g_c90940_5f[16];    // 0xc90940
void Func_780710_5f(int, int); // 0x780710
void Func_824db0_5f(int);      // 0x824db0
int Func_77e5b0_5f(int);       // 0x77e5b0
void Func_828060_5f(int);      // 0x828060
void Func_766310_5f(int);      // 0x766310

// 0x5f76c0
void Func_5f76c0() {
    CPlantRec14_5f9* node = gPlantUsed14_c908ec;
    while (node != 0) {
        CPlantRec14_5f9* next = node->m_next;
        node->Func_5f7610();
        node = next;
    }
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            int atomic = g_c90940_5f[j * 4 + i];
            if (atomic != 0) {
                int frame = *(int*)(atomic + 4);
                if (frame != 0) {
                    Func_780710_5f(atomic, 0);
                    Func_824db0_5f(frame);
                }
                Func_77e5b0_5f(g_c90940_5f[j * 4 + i]);
                g_c90940_5f[j * 4 + i] = 0;
            }
        }
    }
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (g_c908f0_5f[j * 4 + i] != 0) {
                Func_828060_5f(g_c908f0_5f[j * 4 + i]);
                g_c908f0_5f[j * 4 + i] = 0;
            }
        }
    }
    int slot = FindTxdSlot("grass_pc");
    if (slot != -1) {
        Func_766310_5f(slot);
    }
}

// 0x5f7cc0
int* Func_5f7cc0(int id, char searchActive) {
    if (searchActive != 0) {
        for (int* active = g_c908ec_5f; active != 0; active = (int*)active[3]) {
            if (*active == id)
                return active;
        }
    }
    int* freeHead = g_c908e8_5f;
    // the id is passed to CPlantRec14_5f9::Func_5f7540 as the entity pointer (same bits)
    if (freeHead != 0 && ((CPlantRec14_5f9*)freeHead)->Func_5f7540((CEntity*)id) != 0)
        return freeHead;
    return 0;
}

void __fastcall Func_5f7610_node(CPlantRec14_5f9* r); // 0x5f7610

// 0x5f7d10
void Func_5f7d10(CEntity* e) {
    for (CPlantRec14_5f9* r = gPlantUsed14_c908ec; r != 0; r = r->m_next) {
        if (r->m_entity == e) {
            Func_5f7610_node(r);
            return;
        }
    }
}

void Func_5f7d40_5f(int*, int, int, int, int); // 0x5f7d40
void Func_5f86e0_5f(int*, int, int, int, int); // 0x5f86e0
extern float g_8a24c8_5f;                      // 0x8a24c8

// 0x5f8bc0
int Func_5f8bc0(int* param_1, int param_2, int param_3) {
    CEntity* entity = *(CEntity**)param_1;
    int colModel = *(int*)(entity->GetColModel() + 0x2c);
    if (colModel != 0) {
        if ((int)*(short*)(colModel + 4) == (unsigned int)*(unsigned short*)(param_1 + 2)) {
            int maxIdx = *(unsigned short*)(param_1 + 2) - 1;
            Func_5f7d40_5f(param_1, param_2, param_3, 0, maxIdx);
            if ((*(unsigned char*)(colModel + 7) & 2) == 0) {
                Func_5f86e0_5f(param_1, param_2, param_3, 0, maxIdx);
            } else {
                int count = *(int*)(*(int*)(colModel + 0x18) - 4);
                if (count > 0) {
                    int offset = 0;
                    do {
                        int box = *(int*)(colModel + 0x18) - offset;
                        unsigned int boxData[6];
                        boxData[0] = *(unsigned int*)(box - 0x20);
                        boxData[1] = *(unsigned int*)(box - 0x1c);
                        boxData[2] = *(unsigned int*)(box - 0x18);
                        boxData[3] = *(unsigned int*)(box - 0x14);
                        boxData[4] = *(unsigned int*)(box - 0x10);
                        boxData[5] = *(unsigned int*)(box - 0x0c);
                        if ((*(int*)&entity->m_matrix) == 0) {
                            entity->AllocateMatrix();
                            entity->m_placement.UpdateMatrix(entity->m_matrix);
                        }
                        CVector vec2[2]; // the two transformed corners (vecA, vecB)
                        CSphere_5f8 sphere;
                        CBox_5f8 boxOut;
                        TransformPoints(vec2, 2, entity->m_matrix, (CVector*)boxData);
                        boxOut.Set(vec2[0], vec2[1]);
                        boxOut.Recalc();
                        sphere.Set(g_8a24c8_5f, *(CVector*)param_2);
                        if (TestSphereBox(&sphere, &boxOut) != 0) {
                            Func_5f86e0_5f(param_1, param_2, param_3, (int)*(short*)(box - 8), (int)*(short*)(box - 6));
                        }
                        offset += 0x1c;
                        count--;
                    } while (count != 0);
                    return 1;
                }
            }
            return 1;
        }
    }
    return 0;
}

int Func_821700_5f(int, int, const char*); // 0x821700
int Func_821ae0_5f(int, int, int, int);    // 0x821ae0
int Func_77fc10_5f(int);                   // 0x77fc10
void Func_821630_5f(int, int);             // 0x821630

// 0x5f8fb0
int Func_5f8fb0(const char* filename) {
    int clump = 0;
    SetLastError(0);
    int stream = Func_821700_5f(2, 1, filename);
    if (stream != 0) {
        if (Func_821ae0_5f(stream, 0x10, 0, 0) != 0) {
            clump = Func_77fc10_5f(stream);
        }
    }
    Func_821630_5f(stream, 0);
    return clump;
}

void Func_5f9030_cb(); // 0x5f9030

// 0x5f9060
void __fastcall Func_5f9060(char* atomic, int, int data) {
    Func_780f80(*(int*)(atomic + 0x18), (intptr_t)Func_5f9030_cb, (intptr_t)&data);
}

// 0x5f9170
// original takes geo in esi (static in an unseen caller's unit), color on the stack
int Func_5f9170(char* geo, unsigned int color) {
    if ((geo[8] & 8) != 0) {
        RpGeometryLock_5f2(geo, 0xfff);
        unsigned int* prelit = *(unsigned int**)(geo + 0x30);
        if (prelit != 0) {
            int count = *(int*)(geo + 0x14);
            for (int i = 0; i < count; i++) {
                prelit[i] = color;
            }
        }
        RpGeometryUnlock_5f2(geo);
        return 1;
    }
    return 0;
}

extern int g_cc5dcc_5f;              // 0xcc5dcc
extern void* g_cc3f68_5f[];          // 0xcc3f68
extern unsigned short g_cc4230_5f[]; // 0xcc4230

// 0x5f9330
unsigned short* Func_5f9330(unsigned short index, char reset) {
    if (reset != 0) {
        g_cc5dcc_5f = 0;
    } else {
        if ((unsigned int)g_cc5dcc_5f < 0x39) {
            unsigned int offset = g_cc5dcc_5f * 0x7c;
            unsigned int slot = (uintptr_t)g_cc4230_5f + offset;
            g_cc5dcc_5f++;
            g_cc3f68_5f[index] = (unsigned short*)slot;
            return (unsigned short*)slot;
        }
    }
    return 0;
}
