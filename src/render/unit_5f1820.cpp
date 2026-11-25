#include "Placeable.h"
#include "Vector.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "Pool.h"
#include <new>
#include <stdlib.h>
#include "Unk_5cd0de.h"

// Unit 0x5f1820-0x5f9b50 (split from unit_5cd0de.cpp; start: low objmap boundary, behaviour agrees): custom
// render pipelines (vehicle, building, env map / specular materials and their pools); likely several objects.
// Placeholder names (Func_<addr>, CUnk_<row>, field_<off>, g_<addr>) wherever no evidence names them.
void Func_8326c0(int, int); // 0x8326c0
void Func_830b90(int, int, int); // 0x830b90
class CUnk_5cd0de;
extern CUnk_5cd0de g_c8fd38; // 0xc8fd38
int Func_763d10(int); // 0x763d10
void Func_82e840(int); // 0x82e840
void Func_82e800(int); // 0x82e800
int Func_82eb70(int, int, int, int, int, int); // 0x82eb70
int Func_82ebb0(int, int, int); // 0x82ebb0
extern int g_c908c0[]; // 0xc908c0
void Func_5f61c0(int); // 0x5f61c0
extern int g_c8fb80; // 0xc8fb80
extern int g_943fec; // 0x943fec
extern int g_c8fb78; // 0xc8fb78
extern int g_c8fb7c; // 0xc8fb7c
void Func_5f2e80(); // 0x5f2e80
void Func_5f1d60(); // 0x5f1d60
int Func_830d20(int, int, int); // 0x830d20
void Func_77e360(int, int, int); // 0x77e360
void Func_5f2cd0(int, int); // 0x5f2cd0
void Func_780f80(int, int, int); // 0x780f80
void Func_5f4440(); // 0x5f4440
extern float g_944004; // 0x944004
extern float g_943ff0; // 0x943ff0
extern short g_944068; // 0x944068
extern float g_c8fd18; // 0xc8fd18
extern float g_944064; // 0x944064
extern float g_c8fd1c; // 0xc8fd1c
extern int g_c8fd28; // 0xc8fd28
extern int g_c8fd2c; // 0xc8fd2c
extern int g_c8fd30; // 0xc8fd30

class CUnk_5cd0de_3 { // placeholder: class unknown (row 0x5cd0de)
public:
    float field_0; // +0x0
    float field_4; // +0x4
    float field_8; // +0x8
    char pad_c[0x4];
    char field_10; // +0x10
};

class CUnk_5cd0de_5 { // placeholder: class unknown (row 0x5cd0de)
public:
    unsigned char Func_5f49f0(int a0);
    unsigned char Func_5f4a80(int a0);
    unsigned char Func_5f4b10(int a0);
    float Func_5f1c60();
    float Func_5f1c80();
    void Func_5f1ca0(float a0);
    void Func_5f1cc0(float a0);
    void Func_5f4a10(int a0, char a1);
    void Func_5f4aa0(int a0, char a1);
    void Func_5f4b30(int a0, char a1);
    char pad_0[0x2];
    char field_2; // +0x2
    char field_3; // +0x3
    unsigned char* field_4; // +0x4
    int field_8; // +0x8
    int field_c; // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
    int field_18; // +0x18
    int field_1c; // +0x1c
    int field_20; // +0x20
};
int  Func_5f5b90();           // 0x5f5b90
int  Func_5f5ff0();           // 0x5f5ff0
unsigned char* Func_82f570(); // 0x82f570 (RenderWare): the device's D3DCAPS9
void PushCurrentTxd();                         // 0x765cd0
void SetCurrentTxd(int slot);                  // 0x766020
void PopCurrentTxd();                          // 0x765ce0

typedef void* (*PluginCB)(void* obj, int offset, int size);
int Func_781560(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x781560 (RenderWare)
int Func_781590(unsigned id, void* read, void* write, void* getSize);               // 0x781590 (RenderWare)
int Func_7823e0(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x7823e0 (RenderWare)
int Func_782410(unsigned id, void* read, void* write, void* getSize);               // 0x782410 (RenderWare)
int Func_780590(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x780590 (RenderWare)
void* Func_5f27a0(void*, int, int); // 0x5f27a0
void* Func_5f27c0(void*, int, int); // 0x5f27c0
void Func_5f2820(); // 0x5f2820
void Func_5f2860(); // 0x5f2860
void Func_5f2880(); // 0x5f2880
void* Func_5f4780(void*, int, int); // 0x5f4780
void* Func_5f5130(void*, int, int); // 0x5f5130
void* Func_5f5190(void*, int, int); // 0x5f5190
void Func_5f51f0(); // 0x5f51f0
void Func_5f48a0(); // 0x5f48a0
void Func_5f48e0(); // 0x5f48e0
void* Func_5f4910(void*, int, int); // 0x5f4910
void* Func_5f52d0(void*, int, int); // 0x5f52d0
void* Func_5f5320(void*, int, int); // 0x5f5320
void* Func_5f4930(void*, int, int); // 0x5f4930
void* Func_5f5370(void*, int, int); // 0x5f5370
void* Func_5f53d0(void*, int, int); // 0x5f53d0
void Func_5f5420(); // 0x5f5420
void Func_5f4950(); // 0x5f4950
void Func_5f49c0(); // 0x5f49c0
extern int gPlugin_943fec; // 0x943fec
extern int gPlugin_943ff8; // 0x943ff8
extern int gPlugin_943ffc; // 0x943ffc
extern int gPlugin_944000; // 0x944000
struct CStruct_c8fc78 { unsigned rgba; unsigned char b4; char pad5; short s6; int i8; };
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
struct CPool_5f4c40 : ObjectPool<CEnvMatDataAlloc_8535ae> { CPool_5f4c40(int n, const char* name); bool owns; };
struct CPool_5f4d70 : ObjectPool<CEnvAtmDataAlloc_8535ae> { CPool_5f4d70(int n, const char* name); bool owns; };
struct CPool_5f4ea0 : ObjectPool<CSpecMatDataAlloc_8535ae> { CPool_5f4ea0(int n, const char* name); bool owns; };
int  FindTxdSlot(const char* name); // 0x765ea0
void* RwTextureRead_828300(const char* name, const char* mask); // 0x828300 (RenderWare)

// 0x5f1820
void Func_5f1820(float a0) { g_944004 = a0; }

// 0x5f1840
int Func_5f1840() { return Func_5f5b90() != 0; }

// 0x5f1880
int Func_5f1880() { return Func_5f5ff0() != 0; }

int  Func_5f5b90(); // 0x5f5b90
int  Func_5f3560(); // 0x5f3560 -> CreatePipeline_5f3560
int  Func_5f24d0(); // 0x5f24d0
extern int gField_c8fbc8; // 0xc8fbc8
extern int gField_c8fb80; // 0xc8fb80

// 0x5f1890
void Func_5f1890() { Func_5f4440(); }

// 0x5f18a0
void Func_5f18a0(int a0) { Func_5f61c0(a0); }

void Fn_lit_5f18b0(); // 0x5f18b0
char* SetVehiclePipeline_5f18(char* atomic); // 0x5f61c0
// 0x5f18b0
void* SetVehiclePipelineCB_5f18b0(char* atomic, void*) {
    SetVehiclePipeline_5f18(atomic);
    return atomic;
}

// 0x5f18d0
int Func_5f18d0(int a0) { Func_77e360(a0, (int)Fn_lit_5f18b0, 0); return a0; }

// 0x5f18f0
int Func_5f18f0(int a0) { Func_5f61c0(a0); return a0; }

// 0x5f1910
int Func_5f1910(int a0) { return Func_763d10(a0) == 0x53f2009a; }

// 0x5f1930
void Func_5f1930(float a0) { g_944004 = a0; }

char* CopyTexture_5be1e0(void** tex);                          // 0x5be1e0
void  RwTextureSetName_8280e0(void* tex, const char* name);    // 0x8280e0 (RenderWare)
unsigned char* RwRasterLock_5f1(void* r, int level, int mode); // 0x82fb20 (RenderWare)
void* RwRasterUnlock_5f1(void* r);                             // 0x82f710 (RenderWare)
extern char* gDirtTextures_c8fb38[16];                         // 0xc8fb38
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
        RwTextureSetName_8280e0(gDirtTextures_c8fb38[i], "vehiclegrunge256");
        void* r = *(void**)gDirtTextures_c8fb38[i];
        unsigned char* px = RwRasterLock_5f1(r, 0, 3);
        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++) {
                unsigned char* p = px + (y * w + x) * 4;
                char c = (char)(add / 16);
                for (int k = 0; k < 3; k++)
                    p[k] = (char)((int)(p[k] * i) / 16) + c;
            }
        RwRasterUnlock_5f1(r);
    }
    PopCurrentTxd();
}

void Fn_lit_5f1ac0(); // 0x5f1ac0
// 0x5f1b10
CUnk_5cd0de* Func_5f1b10(CUnk_5cd0de* p0, int a1) { Func_780f80(p0->field_18, (int)Fn_lit_5f1ac0, a1); return p0; }

// 0x5f1ba0
float Func_5f1ba0(char a0) { return a0 * 0.125; }

// 0x5f1bc0
int Func_5f1bc0(CUnk_5cd0de_2* p0) { return p0->field_10; }

// 0x5f1bd0
void Func_5f1bd0(CUnk_5cd0de_2* p0, int a1) { p0->field_10 = a1; }

// 0x5f1be0
float CUnk_5cd0de_2::Func_5f1be0() { return field_0 * 0.125; }

// 0x5f1c00
float CUnk_5cd0de_2::Func_5f1c00() { return field_1 * 0.125; }

// 0x5f1c20
void CUnk_5cd0de_2::Func_5f1c20(float a0) { field_0 = (int)(a0 * 8.0); }

// 0x5f1c40
void CUnk_5cd0de_2::Func_5f1c40(float a0) { field_1 = (int)(a0 * 8.0); }

// 0x5f1c60
float CUnk_5cd0de_5::Func_5f1c60() { return field_2 * 0.125; }

// 0x5f1c80
float CUnk_5cd0de_5::Func_5f1c80() { return field_3 * 0.125; }

// 0x5f1ca0
void CUnk_5cd0de_5::Func_5f1ca0(float a0) { field_2 = (int)(a0 * 8.0); }

// 0x5f1cc0
void CUnk_5cd0de_5::Func_5f1cc0(float a0) { field_3 = (int)(a0 * 8.0); }

// 0x5f1ce0
float CUnk_5cd0de_2::Func_5f1ce0() { return field_4 * 0.003921568859368563; }

// 0x5f1d80
bool Func_5f1d80(CUnk_5cd0de* p0) { return g_c8fb80 == p0->field_6c; }

void* Func_83a000();                                        // 0x83a000 (RenderWare pipeline calls, see 0x5f5af0)
void* Func_83b1e0(void* pipe);                              // 0x83b1e0
void* Func_78cad0();                                        // 0x78cad0
void* Func_83b430(void* locked, int a, void* node, int b);  // 0x83b430
void* Func_83a790(void* locked);                            // 0x83a790
void* Func_83b380(void* pipe, void* name, int a, int b);    // 0x83b380
int   Func_78bb80(void* node);                              // 0x78bb80
void  Func_78bb70(void* node, int a);                       // 0x78bb70
void  Func_78bb90(void* node, void* cb);                    // 0x78bb90
void* Func_78bba0(void* node);                              // 0x78bba0
void  Func_78bbd0(void* node, void* cb);                    // 0x78bbd0
void  Func_83a070(void* pipe);                              // 0x83a070
void  Func_5f2160();                                        // 0x5f2160
void  Func_5f2200();                                        // 0x5f2200
void  Func_5f3260();                                        // 0x5f3260
void  Func_5f3290();                                        // 0x5f3290
extern int gField_c8fb84; // 0xc8fb84

// Pipeline with one all-in-one node; plugin id 0x53f20098. The instance callback is the game's
// 0x5f2160 when 0xc8fb84 is set, else the node's own (0x78bba0).
// 0x5f24d0
void* CreatePipeline_5f24d0() {
    char* pipe = (char*)Func_83a000();
    void** def = (void**)Func_78cad0();
    if (!pipe)
        return 0;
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
    return 0;
}

// 0x5f25b0
void Func_5f25b0(int a0) { g_c8fb78 = g_c8fb78 + 1 & 15; g_c8fb7c = a0; }

// 0x5f27a0
void* Func_5f27a0(void* obj, int, int) {
    if (gPlugin_943fec > 0) {
        int* p = (int*)((char*)obj + gPlugin_943fec);
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
    }
    return obj;
}


// ---- custom pipelines (exe bring-up): pipeline ids 0x53f20098 (vertex colours), 0x53f2009a
// (vehicle), 0x53f2009c (building); per-material env-map data (plugin 0x943ff8, 0xc-byte pool
// entries, default 0xc8fc78), per-geometry extra colours (0x943fec), specular data (0x944000).
struct CEnvMatPool_5f4 {
    void* New();
    char* objects;
    unsigned char* flags;
    int size;
    int firstFree;
};
extern CEnvMatPool_5f4* gEnvMatPool_5f4;  // 0xc8fc88
extern int gDefaultEnvMat_5f4[3];         // 0xc8fc78
extern int gPluginMatFx_d266ac;           // 0xd266ac
extern int gPipeVcol_c8fb80;              // 0xc8fb80
extern int gPipeBuilding_c8fbc8;          // 0xc8fbc8
extern int gPipeVehicle_c8fc84;           // 0xc8fc84
int  GetPipelineId_5f(void* atomic);              // 0x763d10
void SetPipelineId_5f(void* atomic, int id);      // 0x763d30
int  RpMatFXMaterialGetEffects_5f(void* mat);     // 0x846970
void RpGeometryForAllMaterials_5f(void* geo, void* (*cb)(char*, void*), void* data); // 0x780f80
void RpGeometryLockUnlock_5f(void* geo, int flags); // 0x78d0b0
void* DuplicateEnvMat_5f50e0(int** slot);
void  SetEnvMapTexture_5f5d90(char* mat, int tex);

void* RwMalloc_5f28(int size, int hint);   // 0x778660
int   RwStreamRead_5f28(void* s, void* buf, int len); // 0x8211e0
// extra vertex colours read: a flag, then the night colours; the day colours start as the prelit ones
// 0x5f2880
void* ReadExtraColours_5f2880(void* s, int, char* geo) {
    int* p = (int*)(gPlugin_943fec + geo);
    int flag;
    RwStreamRead_5f28(s, &flag, 4);
    if (!flag)
        return s;
    int nv = *(int*)(geo + 0x14);
    p[0] = (int)RwMalloc_5f28(nv * 4, 0);
    int day = (int)RwMalloc_5f28(nv * 4, 0);
    *(float*)&p[2] = 1.0f;
    p[1] = day;
    RwStreamRead_5f28(s, (void*)p[0], nv * 4);
    unsigned char* pre = *(unsigned char**)(geo + 0x30);
    nv = *(int*)(geo + 0x14);
    if (pre) {
        unsigned char* d = *(unsigned char**)(gPlugin_943fec + 4 + geo);
        for (int i = 0; i < nv; i++, pre += 4, d += 4) {
            d[0] = pre[0];
            d[2] = pre[2];
            d[1] = pre[1];
            d[3] = pre[3];
        }
    }
    return s;
}

// extra vertex colours of the geometry (night colours)
// 0x5f2940
int GetExtraColours_5f2940(char* geo) { return *(int*)(gPlugin_943fec + geo); }

// 0x5f2960
int Func_5f2960(int a0) { return g_943fec + a0 + 8; }

// 0x5f2bd0
int Func_5f2bd0() {
    gField_c8fb80 = (int)CreatePipeline_5f24d0();
    return gField_c8fb80 != 0;
}

// material setup for the building pipelines: env map texture from matfx (flagged as wrap), and
// flag 1 when the material has an env map with a non-zero coefficient
static void SetupEnvMaterial_5f2(char* mat) {
    *(int*)(mat + 0x10) = 0;
    if (RpMatFXMaterialGetEffects_5f(mat) == 2) {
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
    *(int*)(atomic + 0x6c) = gPipeVcol_c8fb80;
    SetPipelineId_5f(atomic, 0x53f20098);
    return atomic;
}

// 0x5f2da0
int Func_5f2da0(int a0, CUnk_5cd0de* p1) { Func_5f2cd0(a0, p1->field_0); return a0; }

// Plugin 0x253f2f9 (0xc bytes) with stream callbacks.
// 0x5f2de0
int Func_5f2de0() {
    gPlugin_943fec = -1;
    gPlugin_943fec = Func_781560(0xc, 0x253f2f9, Func_5f27a0, Func_5f27c0, 0);
    if (gPlugin_943fec != -1 && Func_781590(0x253f2f9, Func_5f2880, Func_5f2820, Func_5f2860) < 0)
        gPlugin_943fec = -1;
    return gPlugin_943fec != -1;
}

// Pipeline with callbacks 0x5f3260 / 0x5f3290; plugin id 0x53f2009c.
// 0x5f3560
void* CreatePipeline_5f3560() {
    char* pipe = (char*)Func_83a000();
    void** def = (void**)Func_78cad0();
    if (!pipe)
        return 0;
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
    return 0;
}

// 0x5f3850
int Func_5f3850() {
    gField_c8fbc8 = (int)CreatePipeline_5f3560();
    return gField_c8fbc8 != 0;
}

// 0x5f3870
void* SetupBuildingMaterialCB_5f3870(char* mat, void*) {
    SetupEnvMaterial_5f2(mat);
    return mat;
}
// 0x5f3910
char* SetBuildingPipeline_5f3910(char* atomic) {
    RpGeometryForAllMaterials_5f(*(void**)(atomic + 0x18), SetupBuildingMaterialCB_5f3870, 0);
    *(int*)(atomic + 0x6c) = gPipeBuilding_c8fbc8;
    SetPipelineId_5f(atomic, 0x53f2009c);
    return atomic;
}
// geometries with extra colours get the vertex-colour pipeline, others the building one
// 0x5f39d0
void SetupBuildingAtomic_5f39d0(char* atomic) {
    char* geo = *(char**)(atomic + 0x18);
    if (GetExtraColours_5f2940(geo) && *(int*)(geo + 0x30)) {
        SetVcolPipeline_5f2c90(atomic);
        return;
    }
    SetBuildingPipeline_5f3910(atomic);
}
// a building atomic: already on a building pipeline, or has extra colours and prelit colours
// 0x5f3a10
int IsBuildingAtomic_5f3a10(char* atomic) {
    int id = GetPipelineId_5f(atomic);
    char* geo = *(char**)(atomic + 0x18);
    if (id == 0x53f2009c || id == 0x53f20098)
        return 1;
    return GetExtraColours_5f2940(geo) && *(int*)(geo + 0x30);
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
void Func_5f39b0() { Func_5f2e80(); Func_5f1d60(); }

// 0x5f39c0
int Func_5f39c0() { return Func_5f2de0() != 0; }

// 0x5f3b50
int Func_5f3b50(CUnk_5cd0de_2* p0) { return p0->field_10; }

// 0x5f3b60
void Func_5f3b60(CUnk_5cd0de_2* p0, int a1) { p0->field_10 = a1; }

// 0x5f3b70
bool Func_5f3b70(CUnk_5cd0de_3* p0) { return p0->field_10 == 120; }

// Device caps check for the effect: D3DCAPS9 +0x94 > 1, +0x98 >= 2, bits 13 and 24 of +0x90, then
// bit 9 of +0x38 (TextureOpCaps / blend stages / caps; raw offsets).
// 0x5f4530
int Func_5f4530() {
    unsigned* c = (unsigned*)Func_82f570();
    if ((int)c[0x94 / 4] > 1 && c[0x98 / 4] >= 2 && ((c[0x90 / 4] >> 13) & 1) && ((c[0x90 / 4] >> 24) & 1))
        return (c[0x38 / 4] >> 9) & 1;
    return 0;
}

// 0x5f4760
CUnk_5cd0de* Func_5f4760(CUnk_5cd0de* p0) { p0->field_0 = 0x8080808; p0->field_4 = 255; p0->field_8 = 0; p0->field_6 = 0; return p0; }

extern char gDefaultEnvMat_c8fc78[]; // 0xc8fc78
// 0x5f4780
void* Func_5f4780(void* obj, int offset, int) {
    *(char**)((char*)obj + offset) = gDefaultEnvMat_c8fc78;
    return obj;
}
struct CEnvMatFile_5f4 { float scaleX, scaleY, transX, transY, shininess; int texture; };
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

// 0x5f48f0
CUnk_5cd0de_3* Func_5f48f0(CUnk_5cd0de_3* p0) { p0->field_0 = 0.0f; p0->field_8 = 0.0f; p0->field_4 = 0.0f; return p0; }

// 0x5f49f0
unsigned char CUnk_5cd0de_5::Func_5f49f0(int a0) { return field_4[a0] & 127; }

// 0x5f4a10
void CUnk_5cd0de_5::Func_5f4a10(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x5f4a80
unsigned char CUnk_5cd0de_5::Func_5f4a80(int a0) { return field_4[a0] & 127; }

// 0x5f4aa0
void CUnk_5cd0de_5::Func_5f4aa0(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x5f4b10
unsigned char CUnk_5cd0de_5::Func_5f4b10(int a0) { return field_4[a0] & 127; }

// 0x5f4b30
void CUnk_5cd0de_5::Func_5f4b30(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// Pool constructors (all slots free; the name is unused).
// 0x5f4c40
CPool_5f4c40::CPool_5f4c40(int n, const char* name) {
    objects = new CEnvMatDataAlloc_8535ae[n];
    flags = reinterpret_cast<PoolFlags*>(new CPoolFlagStorage_8535ae[n]);
    owns = true;
    size = n;
    firstFree = -1;
    for (int i = 0; n > i; i++) {
        flags[i].free = 1;
        flags[i].id = 0;
    }
}

// pool New (see include/Pool.h)
// 0x5f4ce0
void* CEnvMatPool_5f4::New() {
    struct Slot { char data[12]; };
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

// 0x5f4d70
CPool_5f4d70::CPool_5f4d70(int n, const char* name) {
    objects = new CEnvAtmDataAlloc_8535ae[n];
    flags = reinterpret_cast<PoolFlags*>(new CPoolFlagStorage_8535ae[n]);
    owns = true;
    size = n;
    firstFree = -1;
    for (int i = 0; n > i; i++) {
        flags[i].free = 1;
        flags[i].id = 0;
    }
}

struct CEnvAtmPool_5f4 {
    void* New();
    char* objects;
    unsigned char* flags;
    int size;
    int firstFree;
};
extern CEnvAtmPool_5f4* gEnvAtmPool_5f4; // 0xc8fc8c
// pool New (see include/Pool.h)
// 0x5f4e10
void* CEnvAtmPool_5f4::New() {
    struct Slot { char data[12]; };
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

// 0x5f4ea0
CPool_5f4ea0::CPool_5f4ea0(int n, const char* name) {
    objects = new CSpecMatDataAlloc_8535ae[n];
    flags = reinterpret_cast<PoolFlags*>(new CPoolFlagStorage_8535ae[n]);
    owns = true;
    size = n;
    firstFree = -1;
    for (int i = 0; n > i; i++) {
        flags[i].free = 1;
        flags[i].id = 0;
    }
}

void* Func_83a000();                                        // 0x83a000
void* Func_83b1e0(void* pipe);                              // 0x83b1e0
void* Func_78cad0();                                        // 0x78cad0
void* Func_83b430(void* locked, int a, void* node, int b);  // 0x83b430
void* Func_83a790(void* locked);                            // 0x83a790
void* Func_83b380(void* pipe, void* name, int a, int b);    // 0x83b380
int   Func_78bb80(void* node);                              // 0x78bb80
void  Func_78bb70(void* node, int a);                       // 0x78bb70
void  Func_78bb90(void* node, void* cb);                    // 0x78bb90
void  Func_78bbd0(void* node, void* cb);                    // 0x78bbd0
void  Func_83a070(void* pipe);                              // 0x83a070: pipeline destroy
void  Func_5f3fa0();                                        // 0x5f3fa0
void  Func_5f5490();                                        // 0x5f5490
int   Func_5f4530();                                        // 0x5f4530: device supports the effect?

struct CSpecPool_5f4 {
    void* New();
    char* objects;
    unsigned char* flags;
    int size;
    int firstFree;
};
extern CSpecPool_5f4* gSpecPool_5f4; // 0xc8fc90
// pool New (see include/Pool.h)
// 0x5f4f40
void* CSpecPool_5f4::New() {
    struct Slot { char data[8]; };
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
    if (*slot == gDefaultEnvMat_5f4) {
        int* e = (int*)gEnvMatPool_5f4->New();
        *slot = e;
        if (!e)
            return 0;
        e[0] = gDefaultEnvMat_5f4[0];
        e[1] = gDefaultEnvMat_5f4[1];
        e[2] = gDefaultEnvMat_5f4[2];
    }
    return *slot;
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

// env-map material read: the default data is shared, anything else gets a pool entry
// 0x5f51f0
void* ReadEnvMat_5f51f0(void* s, int len, char* mat, int offset) {
    CEnvMatFile_5f4 f;
    int e[3];
    RwStreamRead_5f28(s, &f, len);
    PackEnvMat_5f47a0(&f, (unsigned char*)e);
    for (int i = 0; i < 3; i++)
        if (e[i] != gDefaultEnvMat_5f4[i]) {
            int* p = (int*)gEnvMatPool_5f4->New();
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
    void* d = *(void**)(dst + offset);
    if (s) {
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
void RwTextureDestroy_5f53(void* t); // 0x828060
// specular material plugin destructor / copy (the texture is shared, ref counted at +0x54)
// 0x5f5370
void* SpecMatDtor_5f5370(char* mat, int, int) {
    char* e = *(char**)(gPlugin_944000 + mat);
    if (e) {
        if (*(void**)(e + 4)) {
            RwTextureDestroy_5f53(*(void**)(e + 4));
            *(void**)(e + 4) = 0;
        }
        CSpecPool_5f4* p = gSpecPool_5f4;
        int i = (int)(e - p->objects) >> 3;
        p->flags[i] |= 0x80;
        if (i < p->firstFree)
            p->firstFree = i;
        *(void**)(gPlugin_944000 + mat) = 0;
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
    struct { float level; char name[24]; } f;
    RwStreamRead_5f28(s, &f, len);
    if (f.level != 0.0f) {
        void* t = RwTextureRead_5f54(f.name, 0);
        if (t) {
            float* e = (float*)gSpecPool_5f4->New();
            *p = e;
            if (e) {
                *(void**)&e[1] = t;
                e[0] = f.level;
            }
        }
    }
    return s;
}

// The pipeline: one all-in-one node with two game callbacks; plugin id 0x53f2009a.
// 0x5f5af0
void* CreateEnvMapPipeline() {
    char* pipe = (char*)Func_83a000();
    if (!pipe)
        return 0;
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
    return 0;
}

extern void* gEnvMapPipeline;          // 0xc8fc84
extern char  gEnvMapState[0x68];       // 0xc8fc10
extern CPool_5f4c40* gEnvMatPool;      // 0xc8fc88
extern CPool_5f4d70* gEnvAtmPool;      // 0xc8fc8c
extern CPool_5f4ea0* gSpecMatPool;     // 0xc8fc90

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
        if (!t || *(unsigned char*)(e + 1) * 0.003921568859368563f == 0.0f) {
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

// vehicle material: env map (flag 1, or 2 for "x..." textures), specular (flag 4)
// 0x5f60f0
void* SetupVehicleMaterialCB_5f60f0(char* mat, void*) {
    *(int*)(mat + 0x10) = 0;
    if (RpMatFXMaterialGetEffects_5f(mat) == 2)
        SetEnvMapTexture_5f5d90(mat, 0);
    char* e = *(char**)(gPlugin_943ff8 + mat);
    unsigned f = 0;
    if (e && (unsigned char)e[4] * 0.003921568859368563f != 0.0f && *(int*)(e + 8))
        f = (*(char*)(*(int*)(e + 8) + 0x10) == 'x') + 1;
    float* s = *(float**)(gPlugin_944000 + mat);
    if (s && s[0] != 0.0f && s[1] != 0.0f) {
        *(unsigned*)(mat + 0x10) = (*(unsigned*)(mat + 0x10) & 0xfffffff8) | f | 4;
        return mat;
    }
    *(unsigned*)(mat + 0x10) = (*(unsigned*)(mat + 0x10) & 0xfffffff8) | f;
    return mat;
}
// 0x5f61c0
char* SetVehiclePipeline_5f61c0(char* atomic) {
    RpGeometryForAllMaterials_5f(*(void**)(atomic + 0x18), SetupVehicleMaterialCB_5f60f0, 0);
    *(int*)(atomic + 0x6c) = gPipeVehicle_c8fc84;
    SetPipelineId_5f(atomic, 0x53f2009a);
    return atomic;
}

// 0x5f6200
int Func_5f6200(CUnk_5cd0de_5* p0, CUnk_5cd0de_5* p1) {
    Func_82e840(0);
    Func_82e800(p1->field_10);
    if (p0->field_8) {
        return Func_82eb70(p0->field_c, p1->field_14, 0, p1->field_18, p1->field_1c, p1->field_20);
    }
    return Func_82ebb0(p0->field_c, p1->field_14, p1->field_20);
}

// 0x5f6260
int Func_5f6260(CUnk_5cd0de_5* p0, CUnk_5cd0de_5* p1, char a2, int a3) {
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

extern char g_lit_944054[]; // 0x944054
extern char g_lit_944060[]; // 0x944060
// 0x5f6650
int Func_5f6650() { return Func_830d20((int)g_lit_944054, (int)g_lit_944060, 32); }

// 0x5f6750
void Func_5f6750() {}

// 0x5f6760
void Func_5f6760(short a0) { g_944068 = a0; }

// 0x5f6770
void Func_5f6770(CUnk_5cd0de_4* p0) { g_c8fd28 = p0->field_0; g_c8fd2c = p0->field_4; g_c8fd30 = p0->field_8; }

// 0x5f67a0
void Func_5f67a0(float a0, float a1) { g_c8fd1c = a0; g_944064 = a1; }

// 0x5f67c0
void Func_5f67c0(float a0) { g_c8fd18 = a0; }

// 0x5f6840
bool CUnk_5cd0de::Func_5f6840(int a0, int a1) {
    if ((unsigned)a0 >= 4) {
        return false;
    }
    field_b88[a0] = a1;
    return true;
}

// 0x5f6870
int CUnk_5cd0de::Func_5f6870(int a0) {
    if ((unsigned)a0 >= 4) {
        return 0;
    }
    return field_b88[a0];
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

// 0x5f6df0
int CUnk_5cd0de::Func_5f6df0(int a0) {
    if (field_0 + a0 > 32) {
        Func_5f6d70();
    }
    return field_0 * 92 + (int)this + 4;
}

// 0x5f6f00
void Func_5f6f00() { g_c8fd38.Func_5f6d70(); }

// 0x5f6f20
void CUnk_5cd0de::Func_5f6f20(int a0) {
    if (a0) {
        field_12 |= 512;
        return;
    }
    field_12 &= 65023;
}

struct CSurfaceInfos_5f7 {
    int IsProcObjSurface1(int surface); // 0x577170
    int IsProcObjSurface2(int surface); // 0x577190
};
extern CSurfaceInfos_5f7 gSurfaceInfos_c0c750; // 0xc0c750
// flag 0x200 (+0x12) when a collision face has a surface with procedural objects
// 0x5f7390
bool SetProcObjFlag_5f7390(char* mi) {
    *(unsigned short*)(mi + 0x12) &= 0xfdff;
    char* data = *(char**)(*(char**)(mi + 0x14) + 0x2c);
    if (!data)
        return false;
    short n = *(short*)(data + 4);
    if (!n)
        return false;
    for (int i = 0; i < n; i++) {
        char* faces = *(char**)(data + 0x18);
        if (gSurfaceInfos_c0c750.IsProcObjSurface1((unsigned char)faces[6 + i * 8]) ||
            gSurfaceInfos_c0c750.IsProcObjSurface2((unsigned char)faces[i * 8 + 6])) {
            *(unsigned short*)(mi + 0x12) |= 0x200;
            return true;
        }
    }
    return false;
}

// 0x5f9690
bool Func_5f9690() { return true; }

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_943fe0; // 0x943fe0
// 0x89b8c0 target: ??__Eg_c8fb34@@YAXXZ
float g_c8fb34 = g_943fe0 * 10.0; // 0xc8fb34
extern float g_944078; // 0x944078
// 0x89b8e0 target: ??__Eg_c8fd24@@YAXXZ
float g_c8fd24 = g_944078 * 10.0; // 0xc8fd24
extern float g_9440c4; // 0x9440c4
// 0x89b9a0 target: ??__Eg_c960c8@@YAXXZ
float g_c960c8 = g_9440c4 * 10.0; // 0xc960c8
extern float g_9440e8; // 0x9440e8
// 0x89b9c0 target: ??__Eg_c960cc@@YAXXZ
float g_c960cc = g_9440e8 * 10.0; // 0xc960cc

#include "StaticObjects.h"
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

#include "Rgba_72f340.h"
// the colour object's class has an empty dtor (atexit of a `ret`, 0x89dab0), which the shared CRGBA_72f340
// does not declare: a derived placeholder gives the same code (unidiomatic, only to match)
struct CRGBA_c90990 : CRGBA_72f340 { CRGBA_c90990(unsigned char r, unsigned char g, unsigned char b, unsigned char a) : CRGBA_72f340(r, g, b, a) {} ~CRGBA_c90990() {} };
// 0x89b910 target: ??__Eg_c90990@@YAXXZ
// 0x89dab0 target: ??__Fg_c90990@@YAXXZ
CRGBA_c90990 g_c90990(255, 255, 255, 255); // 0xc90990
