#include "Entity.h"
#include "DataGlobals.h"
#include "DraftArg.h"
#include "FxQuality.h"
#include "ColData.h"
#include "ColModel.h"
#include "ColTriangle.h"
#include "ColFaceGroup.h"
#include "SurfaceInfos.h"
#include "Camera.h"
#include "Vector.h"
#include "Box.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "Pool.h"
#include <new>
#include <stdlib.h>
#include "CustomCarEnvMapPipeline.h"
#include "PipeObjectKind.h"
#include "D3D9DrawRecord.h"
#include "RxD3D9ResEntryHeader.h"
#include "RwResEntry.h"
#include "RpAtomic.h"
#include "RpTriangle.h"
#include "RpLight.h"
#include "RxPipeline.h"
#include "RwRaster.h"
#include "RwTexture.h"
#include "MaterialPipeParam.h"
#include "RGBAEmptyDtor.h"
#include "Sphere.h"
#include "PlantLocTri.h"
#include "PlantColEntEntry.h"
#include "PPTriPlantBuffer.h"
#include "d3d9_min.h"
#include "BaseModelInfo.h"
#include "VehicleModelInfo.h"
#include "RGBA.h"
#include "StaticObjects.h"
#include "ProcObjMan.h"
#include "Timer.h"
#include "Sector.h"
#include "Zone.h"
#include "FxManager.h"
#include "RwGlobals.h"
#include "DataGlobalsC.h"
#include "rw_api.h"

// Unit 0x5f1820-0x5f9b50 (split from unit_5cd0de.cpp; start: low objmap boundary, behaviour agrees): custom
// render pipelines (vehicle, building, env map / specular materials and their pools); likely several objects.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
void Func_8326c0(int, int);                      // 0x8326c0
void Func_830b90(int, int, int);                 // 0x830b90
extern CPPTriPlantBuffer g_c8fd38;               // 0xc8fd38
int GetPipelineId(RpAtomic* atomic);                   // 0x763d10
void Func_82e840(int);                           // 0x82e840
void Func_82e800(int);                           // 0x82e800
int Func_82eb70(int, int, int, int, int, int);   // 0x82eb70
int Func_82ebb0(int, int, int);                  // 0x82ebb0
extern int g_c908c0[];                           // 0xc908c0
__declspec(noinline) RpAtomic* SetVehiclePipeline_5f61c0(RpAtomic* atomic);   // 0x5f61c0 (defined below; kept out of line: the original calls it)
__declspec(noinline) void Func_5f3a60();                              // 0x5f3a60 (kept out of line: the original calls it)
__declspec(noinline) void Func_5f25b0(int a0);                        // 0x5f25b0 (kept out of line: the original calls it)
__declspec(noinline) void Func_5f4820(CustomEnvMapPipeMaterialData* param_1, float* param_2); // 0x5f4820 (kept out of line: the original calls it)
__declspec(noinline) int Func_5f3850();          // 0x5f3850 (kept out of line: the original calls it)
__declspec(noinline) int Func_5f2bd0();          // 0x5f2bd0 (kept out of line: the original calls it)
extern struct RxPipeline* g_c8fb80;              // 0xc8fb80
extern int gPlugin;                              // 0x943fec
extern int g_c8fb78;                             // 0xc8fb78
extern int g_c8fb7c;                             // 0xc8fb7c
__declspec(noinline) void Func_5f2e80();         // 0x5f2e80
void Func_83a070(void* pipe);                    // 0x83a070
__declspec(noinline) void Func_5f1d60();         // 0x5f1d60
int Func_830d20(int, int, int);                  // 0x830d20
void SetupAtomicPipeline(RpAtomic* atomic, int force); // 0x5f2cd0
void Func_5f4440();                              // 0x5f4440
extern float g_944004;                           // 0x944004
extern float g_943ff0;                           // 0x943ff0
extern short g_944068;                           // 0x944068
extern float g_c8fd18;                           // 0xc8fd18
extern float g_944064;                           // 0x944064
extern float g_c8fd1c;                           // 0xc8fd1c
extern CVector gPlantCam_c8fd28;                 // 0xc8fd28 (+4, +8: the next two floats)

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
void* Func_5f2820(void* stream, int size, RpGeometry* geometry);                     // 0x5f2820
int Func_5f2860(RpGeometry* geometry);                                               // 0x5f2860
void* ReadExtraColours(void* s, int, RpGeometry* geo);                               // 0x5f2880
void* Func_5f4780(void*, int, int);                                                  // 0x5f4780
void* EnvMatPluginFree(void*, int, int);                                                  // 0x5f5130
void* EnvMatCopy(void*, int, int);                                                  // 0x5f5190
void* ReadEnvMat(void* s, int len, char* mat, int offset);                           // 0x5f51f0
void Func_5f48a0();                                                                  // 0x5f48a0
int Func_5f48e0(int data);                                                           // 0x5f48e0
void* Func_5f4910(void*, int, int);                                                  // 0x5f4910
void* EnvAtmPluginFree(void*, int, int);                                                  // 0x5f52d0
void* EnvAtmCopy(void*, int, int);                                                  // 0x5f5320
void* Func_5f4930(void*, int, int);                                                  // 0x5f4930
void* SpecMatPluginFree(void*, int, int);                                                  // 0x5f5370
void* SpecMatCopy(void*, int, int);                                                  // 0x5f53d0
void* ReadSpecMat(void* s, int len, char* mat);                                      // 0x5f5420
void Func_5f4950();                                                                  // 0x5f4950
void Func_5f49c0();                                                                  // 0x5f49c0
extern int gPlugin;                                                                  // 0x943fec
extern int gPlugin_944000;                                                           // 0x944000

// (pool names from the strings). RenderWare pipeline calls are library code; their shapes match
// RxPipelineCreate / Lock / AddFragment / Unlock / FindNodeByName and the D3D9 all-in-one node
// callbacks (from memory, unverified), so they keep placeholder names.

int FindTxdSlot(const char* name);                              // 0x765ea0

// 0x5f1820
void Func_5f1820(float a0) { g_944004 = a0; }

// 0x5f1840
int Func_5f1840() { return Func_5f5b90() != 0; }

// 0x5f1880
int Func_5f1880() { return Func_5f5ff0() != 0; }

int Func_5f5b90();        // 0x5f5b90
extern struct RxPipeline* gPipeBuilding; // 0xc8fbc8
extern struct RxPipeline* g_c8fb80; // 0xc8fb80

// 0x5f1890
void Func_5f1890() { Func_5f4440(); }

// 0x5f18a0
void Func_5f18a0(RpAtomic* a0) { SetVehiclePipeline_5f61c0((RpAtomic*)(intptr_t)(intptr_t)a0); }

void Fn_lit_5f18b0();                        // 0x5f18b0
// 0x5f18b0
// returns whatever the callee left in eax (no return statement, as in the original)
void SetVehiclePipelineCB_5f18b0(RpAtomic* atomic) {
    SetVehiclePipeline_5f61c0(atomic);
}

// 0x5f18d0
int SetVehicleAtomicRender(int a0) {
    RpClumpForAllAtomics((RpClump *)(intptr_t)a0, (RpAtomicCallBack)((intptr_t)Fn_lit_5f18b0), 0);
    return a0;
}

// 0x5f18f0
int SetupMatFxAtomic(RpAtomic* a0) {
    SetVehiclePipeline_5f61c0((RpAtomic*)(intptr_t)(intptr_t)a0);
    return (intptr_t)a0;
}

// 0x5f1910
int IsMatFxAtomic(RpAtomic* a0) { return GetPipelineId((RpAtomic*)(intptr_t)(intptr_t)a0) == 0x53f2009a; }

// 0x5f1930
void Func_5f1930(float a0) { g_944004 = a0; }

RwTexture* CopyTexture_5be1e0(RwTexture* tex);             // 0x5be1e0
// 16 dirt levels of vehiclegrunge256: copy i has each colour scaled by i/16 plus (0xff0 - 0xff*i)/16
// 0x5f1950
void Func_5f1950() { // returns true in the original (unused)
    int slot = FindTxdSlot("vehicle");
    PushCurrentTxd();
    SetCurrentTxd(slot);
    RwTexture* grunge = RwTextureRead("vehiclegrunge256", 0);
    grunge->filter = 2; // sic: a byte store into the low byte of filterAddressing (+0x50)
    int w = grunge->raster->width, h = grunge->raster->height;
    int add = 0xff0;
    for (int i = 0; add > 0; i++, add -= 0xff) {
        gDirtTextures_c8fb38[i] = CopyTexture_5be1e0(grunge);
        RwTextureSetName(gDirtTextures_c8fb38[i], "vehiclegrunge256");
        RwRaster* r = gDirtTextures_c8fb38[i]->raster;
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

int* Func_5f1ac0(int* material, int dirtLevel); // 0x5f1ac0
// 0x5f1b10
RpAtomic* Func_5f1b10(RpAtomic* atomic, int a1) {
    RpGeometryForAllMaterials((RpGeometry *)((intptr_t)atomic->geometry), (RpMaterialCallBack)((intptr_t)Func_5f1ac0), (void *)(intptr_t)a1); // the atomic's geometry
    return atomic;
}


// 0x5f1b40
void SetVehicleDirtLevel_5f1b40(CBaseModelInfo* model, int level) {
    // the caller passes a vehicle model (gModelInfos entry); its m_apDirtMaterials is at +0x230
    void** material = ((CVehicleModelInfo*)model)->m_apDirtMaterials;
    for (int i = 32; i != 0; --i, ++material) {
        if (*material)
            RpMaterialSetTexture((RpMaterial *)(*material), gDirtTextures_c8fb38[level]);
    }
}

// 0x5f1b80
signed char EncodeEnvMapComponent_5f1b80(float component) {
    return (signed char)(component * 8.0);
}

// 0x5f1ba0
float Func_5f1ba0(char a0) { return a0 * 0.125; }


// 0x5f1bc0
int Func_5f1bc0(CMaterialPipeParam* p0) { return p0->field_10; }

// 0x5f1bd0
void Func_5f1bd0(CMaterialPipeParam* p0, int a1) { p0->field_10 = a1; }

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
        Func_83a070(g_c8fb80);
        g_c8fb80 = 0;
    }
}

// 0x5f1d80
bool Func_5f1d80(RpAtomic* atomic) { return g_c8fb80 == atomic->pipeline; }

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
void Func_5f2200(RwResEntry* repEntry, void* object, unsigned char type, unsigned flags); // 0x5f2200
int Func_5f3260(void*, char*, int (*)(void*, char*, int));                          // 0x5f3260
void Func_5f3290(RwResEntry* repEntry, void* object, unsigned char type, unsigned flags); // 0x5f3290
extern int gField_c8fb84;                                                           // 0xc8fb84

void Func_78b580(void* object, unsigned char type); // 0x78b580
__declspec(noinline) int Func_5f6200(CD3D9DrawRecord* p0, CD3D9DrawRecord* p1); // 0x5f6200
int Func_5f6260(CD3D9DrawRecord* p0, CD3D9DrawRecord* p1, char a2, RwTexture* a3);     // 0x5f6260
void GetRenderState_830b70(int state, int* value);                          // 0x830b70 (RwD3D9GetRenderState)
void SetRenderState(int state, unsigned value);                             // 0x830b20 (RwD3D9SetRenderState)
void Func_82ea10(int decl);                                                 // 0x82ea10
void Func_82e8e0(void* streams, int a);                                     // 0x82e8e0
void Func_82e7c0(int indices);                                              // 0x82e7c0
void SetAlpha(int alpha);                                                   // 0x8328f0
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
void Func_5f2200(RwResEntry* repEntry, void* object, unsigned char type, unsigned flags) {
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
    RxD3D9ResEntryHeader* header = &repEntry->header;
    RxD3D9InstanceData* mesh = header->instData;
    if (header->indexBuffer)
        Func_82ea10((intptr_t)header->indexBuffer);
    Func_82e8e0(header->vertexStream, header->useOffsets);
    Func_82e7c0((intptr_t)header->vertexDeclaration);
    for (int n = header->numMeshes; n > 0; n--, mesh++) {
        RpMaterial* mat = mesh->material;
        CustomEnvMapPipeMaterialData* env = *RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, mat, gPlugin_943ff8);
        unsigned char mflags = *(unsigned char*)&mat->surfaceProps[1]; // sic: the specular slot holds the pipeline's flag word
        Func_830b90(1, 1, 1);
        Func_830b90(2, 1, 1);
        if (mflags & 1) {
            gRwEngineInstance->dOpenDevice.fpRenderStateSet(2, (void*)1);
            g_c8fb88 = (float)(env->scaleX * 0.125);
            g_c8fb9c = (float)(env->scaleY * 0.125);
            g_c8fbc4 = 1.0f;
            g_c8fbb0 = 1.0f;
            Func_8326c0((int)(intptr_t)env->Texture, 1);
            int f = (int)((float)(env->shininess * 0.003921568859368563) * 254.0);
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
        SetAlpha(mesh->field_c == 0 && mesh->material->color.alpha == 0xff ? 0 : 1);
        if (plain)
            Func_5f6200((CD3D9DrawRecord*)header, (CD3D9DrawRecord*)mesh);
        else {
            if (lighting)
                Func_830d20((intptr_t)mesh->material->surfaceProps, (intptr_t)&mesh->material->color, flags);
            Func_5f6260((CD3D9DrawRecord*)header, (CD3D9DrawRecord*)mesh, (char)flags, mesh->material->texture);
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
    RxPipeline* pipe = (RxPipeline*)Func_83a000();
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
            pipe->field_2c = 0x53f20098;
            pipe->field_30 = 0x53f20098;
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

// prelit colours = night * balance + day * (1 - balance), balance clamped to 0..1
// 0x5f25d0
void Func_5f25d0(RpAtomic* atomic, float balance) {
    RpGeometry* geo = atomic->geometry;
    *RWPLUGINOFFSET(float, geo, gPlugin + 8) = balance;
    unsigned char* night = *RWPLUGINOFFSET(unsigned char*, geo, gPlugin);
    unsigned char* pre = (unsigned char*)geo->preLitLum;
    unsigned char* day = *RWPLUGINOFFSET(unsigned char*, geo, gPlugin + 4);
    int nv = geo->numVertices;
    RpGeometry* g = RpGeometryLock(geo, 8);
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
    RpGeometryUnlock((g));
}

// 0x5f27a0
void* Func_5f27a0(void* obj, int, int) {
    if (gPlugin > 0) {
        int* p = RWPLUGINOFFSET(int, obj, gPlugin);
        memset(p, 0, 12);
    }
    return obj;
}

// ---- custom pipelines (exe bring-up): pipeline ids 0x53f20098 (vertex colours), 0x53f2009a
// (vehicle), 0x53f2009c (building); per-material env-map data (plugin 0x943ff8, 0xc-byte pool
// entries, default 0xc8fc78), per-geometry extra colours (0x943fec), specular data (0x944000).
extern CustomEnvMapPipeMaterialDataPool* gEnvMatPool_5f4;                                            // 0xc8fc88
extern struct RxPipeline* g_c8fb80;                                                  // 0xc8fb80
extern struct RxPipeline* gPipeBuilding;                                             // 0xc8fbc8
void SetPipelineId(RpAtomic* atomic, int id);                                            // 0x763d30
void RpGeometryLockUnlock_5f(void* geo, int flags);                                  // 0x78d0b0
CustomEnvMapPipeMaterialData* DuplicateEnvMat(CustomEnvMapPipeMaterialData** slot);
void SetEnvMapTexture_5f5d90(RpMaterial* mat, RwTexture* tex);

// frees the night and day colours
// 0x5f27c0
void* Func_5f27c0(char* geo) {
    void* night = *RWPLUGINOFFSET(void*, geo, gPlugin);
    if (night) {
        RwFree(night);
        *RWPLUGINOFFSET(void*, geo, gPlugin) = 0;
    }
    void* day = *RWPLUGINOFFSET(void*, geo, gPlugin + 4);
    if (day) {
        RwFree(day);
        *RWPLUGINOFFSET(void*, geo, gPlugin + 4) = 0;
    }
    return geo;
}


// 0x5f2820
void* Func_5f2820(void* stream, int, RpGeometry* geometry) {
    const void* const* colours = *RWPLUGINOFFSET(const void* const*, geometry, gPlugin);
    RwStreamWrite((RwStream *)stream, colours, 4);
    if (*colours)
        RwStreamWrite((RwStream *)stream, *colours, geometry->numVertices * 4);
    return stream;
}

// 0x5f2860
int Func_5f2860(RpGeometry* geometry) {
    if (!geometry)
        return 0;
    return geometry->numVertices * 8 + 4;
}

// extra vertex colours read: a flag, then the night colours; the day colours start as the prelit ones
// 0x5f2880
void* ReadExtraColours(void* s, int, RpGeometry* geo) {
    RpGeometry* g = geo;
    RwStreamRead((RwStream *)s, &geo, 4); // the flag goes into the geo slot
    if (geo) {
        *RWPLUGINOFFSET(void*, g, gPlugin) = RwMalloc(g->numVertices * 4, 0);
        *RWPLUGINOFFSET(void*, g, gPlugin + 4) = RwMalloc(g->numVertices * 4, 0);
        *RWPLUGINOFFSET(float, g, gPlugin + 8) = 1.0f;
        RwStreamRead((RwStream *)s, *RWPLUGINOFFSET(void*, g, gPlugin), g->numVertices * 4);
        unsigned char* pre = (unsigned char*)g->preLitLum;
        int nv = g->numVertices;
        if (pre) {
            unsigned char* d = *RWPLUGINOFFSET(unsigned char*, g, gPlugin + 4);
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
int GetExtraColours_5f2940(RpGeometry* geo) { return *RWPLUGINOFFSET(int, geo, gPlugin); }

// 0x5f2960
int Func_5f2960(int a0) { return gPlugin + a0 + 8; }

// 0x5f2a50
float GetEnvMapScaleX_5f2a50(const char* material) {
    const signed char* env = *RWPLUGINOFFSET(const signed char*, material, gPlugin_943ff8);
    if (!env)
        return 0.0f;
    return (float)(env[0] * 0.125);
}

// 0x5f2a80
float GetEnvMapScaleY_5f2a80(const char* material) {
    const signed char* env = *RWPLUGINOFFSET(const signed char*, material, gPlugin_943ff8);
    if (!env)
        return 0.0f;
    return (float)(env[1] * 0.125);
}

// 0x5f2af0
float GetEnvMapTranslationX_5f2af0(const char* material) {
    const signed char* env = *RWPLUGINOFFSET(const signed char*, material, gPlugin_943ff8);
    if (!env)
        return 0.0f;
    return (float)(env[2] * 0.125);
}

// 0x5f2b20
float GetEnvMapTranslationY_5f2b20(const char* material) {
    const signed char* env = *RWPLUGINOFFSET(const signed char*, material, gPlugin_943ff8);
    if (!env)
        return 0.0f;
    return (float)(env[3] * 0.125);
}

// 0x5f2ba0
float GetEnvMapShininess_5f2ba0(const char* material) {
    const unsigned char* env = *RWPLUGINOFFSET(const unsigned char*, material, gPlugin_943ff8);
    if (!env)
        return 0.0f;
    return (float)(env[4] * 0.003921568859368563);
}

// 0x5f2bd0
int Func_5f2bd0() {
    g_c8fb80 = (RxPipeline*)CreatePipeline_5f24d0();
    return g_c8fb80 != 0;
}

// material setup for the building pipelines: env map texture from matfx (flagged as wrap), and
// flag 1 when the material has an env map with a non-zero coefficient
static void SetupEnvMaterial_5f2(RpMaterial* mat) {
    *(unsigned*)&mat->surfaceProps[1] = 0; // sic: the specular slot holds the pipeline's flag word
    if (RpMatFXMaterialGetEffects(mat) == 2) {
        CustomEnvMapPipeMaterialData* e = DuplicateEnvMat(RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, mat, gPlugin_943ff8));
        if (e) {
            RwTexture* tex = (*RWPLUGINOFFSET(RwTexture**, mat, gPluginMatFx_d266ac))[1];
            e->Texture = tex;
            if (tex)
                tex->filterAddressing = (tex->filterAddressing & 0xffff0000) | 0x1102; // low 16 bits only, as the short store
        }
    }
    CustomEnvMapPipeMaterialData* e = *RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, mat, gPlugin_943ff8);
    unsigned f = 0;
    if (e && e->shininess * 0.003921569f != 0.0f && e->Texture)
        f = 1;
    *(unsigned*)&mat->surfaceProps[1] = (*(unsigned*)&mat->surfaceProps[1] & 0xfffffff8) | f; // sic: the specular slot holds the pipeline's flag word
}
// 0x5f2bf0
void* SetupVcolMaterialCB_5f2bf0(RpMaterial* mat, void*) {
    SetupEnvMaterial_5f2(mat);
    return mat;
}

// 0x5f2c90
RpAtomic* SetVcolPipeline_5f2c90(RpAtomic* atomic) {
    RpGeometry* geo = atomic->geometry;
    RpGeometryForAllMaterials(geo, (RpMaterialCallBack)SetupVcolMaterialCB_5f2bf0, 0);
    RpGeometryLockUnlock_5f(((void*)geo), 8);
    atomic->pipeline = g_c8fb80;
    SetPipelineId(atomic, 0x53f20098);
    return atomic;
}

// re-blends an atomic of the vertex-colour pipeline when the balance moved by more than 0.01: at once
// in its 1/16 frame slot (by address), when every atomic is due, when forced, or when it moved > 0.3
// 0x5f2cd0
void SetupAtomicPipeline(RpAtomic* a, int force) {
    RpAtomic* atomic = a; // the slot test below hashes the atomic's address
    if (!atomic || g_c8fb80 != a->pipeline)
        return;
    float d = fabs(*RWPLUGINOFFSET(float, a->geometry, gPlugin + 8) - g_943ff0);
    if (!(d > 0.01f) && !force)
        return;
    if (((uintptr_t)atomic / 0x70 & 0xf) == (unsigned)g_c8fb78 || g_c8fb7c || force) {
        Func_5f25d0(a, g_943ff0);
        return;
    }
    if (d > 0.3f)
        Func_5f25d0(a, g_943ff0);
}

// 0x5f2da0
int Func_5f2da0(int a0, int* p1) {
    SetupAtomicPipeline((RpAtomic*)(intptr_t)a0, *p1); // RpClumpForAllAtomics callback: the atomic arrives as an int
    return a0;
}

// 0x5f2dc0
void SetupClumpAtomicPipelines_5f2dc0(int clump, int pipeline) {
    RpClumpForAllAtomics((RpClump *)(intptr_t)clump, (RpAtomicCallBack)((intptr_t)Func_5f2da0), (void *)((intptr_t)&pipeline));
}

// Plugin 0x253f2f9 (0xc bytes) with stream callbacks.
// 0x5f2de0
int Func_5f2de0() {
    gPlugin = -1;
    gPlugin = Func_781560(0xc, 0x253f2f9, Func_5f27a0, Func_5f27c0, 0);
    if (gPlugin != -1 && Func_781590(0x253f2f9, ReadExtraColours, Func_5f2820, Func_5f2860) < 0)
        gPlugin = -1;
    return gPlugin != -1;
}

// 0x5f2e80
void Func_5f2e80() {
    if (gPipeBuilding) {
        Func_83a070(gPipeBuilding);
        gPipeBuilding = 0;
    }
}

// Pipeline with callbacks 0x5f3260 / 0x5f3290; plugin id 0x53f2009c.
// 0x5f3560
void* CreatePipeline_5f3560() {
    RxPipeline* pipe = (RxPipeline*)Func_83a000();
    void** def = (void**)Func_78cad0();
    if (pipe) {
        void* locked = Func_83b1e0(pipe);
        if (locked && Func_83b430(locked, 0, def, 0) && Func_83a790(locked)) {
            void* node = Func_83b380(pipe, *def, 0, 0);
            Func_78bb70(node, Func_78bb80(node));
            Func_78bb90(node, Func_5f3260);
            Func_78bbd0(node, Func_5f3290);
            pipe->field_2c = 0x53f2009c;
            pipe->field_30 = 0x53f2009c;
            return pipe;
        }
        Func_83a070(pipe);
    }
    return 0;
}

// 0x5f3850
int Func_5f3850() {
    gPipeBuilding = (RxPipeline*)CreatePipeline_5f3560();
    return gPipeBuilding != 0;
}

// 0x5f3870
void* SetupBuildingMaterialCB_5f3870(RpMaterial* mat, void*) {
    SetupEnvMaterial_5f2(mat);
    return mat;
}
// 0x5f3910
RpAtomic* SetBuildingPipeline_5f3910(RpAtomic* atomic) {
    RpGeometryForAllMaterials(atomic->geometry, (RpMaterialCallBack)SetupBuildingMaterialCB_5f3870, 0);
    atomic->pipeline = gPipeBuilding;
    SetPipelineId(atomic, 0x53f2009c);
    return atomic;
}
int GetExtraColours_5f2940_alias(RpGeometry* geo); // 0x5f2940 (alias: the original calls it from another object file; defined above it would be inlined, or allocated for)
RpAtomic* SetVcolPipeline_5f2c90_alias(RpAtomic* atomic);     // 0x5f2c90 (alias: keeps the call)
RpAtomic* SetBuildingPipeline_5f3910_alias(RpAtomic* atomic); // 0x5f3910 (alias: keeps the call)
// geometries with extra colours get the vertex-colour pipeline, others the building one
// 0x5f39d0
void SetupBuildingAtomic(RpAtomic* atomic) {
    RpGeometry* geo = atomic->geometry;
    if (GetExtraColours_5f2940_alias(geo) && geo->preLitLum) {
        SetVcolPipeline_5f2c90_alias(atomic);
        return;
    }
    SetBuildingPipeline_5f3910_alias(atomic);
}
// a building atomic: already on a building pipeline, or has extra colours and prelit colours
// 0x5f3a10
int IsBuildingAtomic(RpAtomic* atomic) {
    int id = GetPipelineId(atomic);
    RpGeometry* geo = atomic->geometry;
    if (id == 0x53f2009c || id == 0x53f20098)
        return 1;
    return GetExtraColours_5f2940_alias(geo) && geo->preLitLum;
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

// 0x5f3b40
void Func_5f3b40() {
    Func_5f3a60();
    Func_5f25b0(0);
}

// 0x5f3b50
int Func_5f3b50(CMaterialPipeParam* p0) { return p0->field_10; }

// 0x5f3b60
void Func_5f3b60(CMaterialPipeParam* p0, int a1) { p0->field_10 = a1; }

// 0x5f3b70
bool Func_5f3b70(CPipeObjectKind* p0) { return p0->field_10 == 120; }

static inline RwMatrix* AtomicLTM_5f4(RpAtomic* atomic) {
    RpClump* clump = atomic->clump;
    return RwFrameGetLTM(clump ? clump->object.parent : atomic->parent);
}
// the env-map texture offsets from the atomic's position modulo the env data's tile size
// (bytes +2 / +3 * 0.125 * 50). In the original env is in eax, the atomic in ecx and out in esi
// (only 0x5f5490 calls it), here plain arguments.
// 0x5f3fd0
static int Func_5f3fd0(CustomEnvMapPipeMaterialData* env, RpAtomic* atomic, float* out) {
    float sx = (float)(env->transScaleX * 0.125) * 50.0f;
    float sy = (float)(env->transScaleY * 0.125) * 50.0f;
    RpClump* clump = atomic->clump;
    RwMatrix* m;
    if (clump)
        m = RwFrameGetLTM(clump->object.parent);
    else
        m = RwFrameGetLTM(atomic->parent);
    CVector pos = m->pos; // the original copies the 3 floats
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
static bool Func_5f40a0(RpAtomic* atomic, float* out, CustomEnvMapPipeAtomicData* state, CustomEnvMapPipeMaterialData* env) {
    RwMatrix* m = AtomicLTM_5f4(atomic);
    float sx = (float)(env->transScaleX * 0.125) * 50.0f;
    float sy = (float)(env->transScaleY * 0.125) * 50.0f;
    float px = m->pos.x, py = m->pos.y;
    float phase = state->OffsetU;
    short frame = gRwEngineInstance->renderFrame;
    if (env->renderFrameCount != frame) {
        env->renderFrameCount = frame;
        float sumNew = Tri_5f4(py, sy) + Tri_5f4(px, sx);
        float lastX = state->PrevPosX, lastY = state->PrevPosY;
        float sumOld = Tri_5f4(lastY, sy) + Tri_5f4(lastX, sx);
        CVector d = {px - lastX, py - lastY, 0.0f};
        bool forward = true;
        if (0.0f < d.x * d.x + d.y * d.y + 0.0f * 0.0f) {
            CVector up = {m->up.x, m->up.y, m->up.z};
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
        state->OffsetU = phase;
        state->PrevPosX = px;
        state->PrevPosY = py;
    }
    float v = m->at.y + m->at.x;
    if (!(v < 0.1))
        v = 0.1f;
    if (!(0.0f < v))
        v = 0.0f;
    if (m->at.z < 0.0f)
        v = 1.0f - v;
    out[0] = -phase;
    out[1] = v;
    return true;
}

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
    const signed char* env = *RWPLUGINOFFSET(const signed char*, material, gPlugin_943ff8);
    if (!env)
        return 0.0f;
    return (float)(env[0] * 0.125);
}

// 0x5f3700
float GetEnvMapScaleY_5f3700(const char* material) {
    const signed char* env = *RWPLUGINOFFSET(const signed char*, material, gPlugin_943ff8);
    if (!env)
        return 0.0f;
    return (float)(env[1] * 0.125);
}

// 0x5f3770
float GetEnvMapTranslationX_5f3770(const char* material) {
    const signed char* env = *RWPLUGINOFFSET(const signed char*, material, gPlugin_943ff8);
    if (!env)
        return 0.0f;
    return (float)(env[2] * 0.125);
}

// 0x5f37a0
float GetEnvMapTranslationY_5f37a0(const char* material) {
    const signed char* env = *RWPLUGINOFFSET(const signed char*, material, gPlugin_943ff8);
    if (!env)
        return 0.0f;
    return (float)(env[3] * 0.125);
}

// 0x5f3820
float GetEnvMapShininess_5f3820(const char* material) {
    const unsigned char* env = *RWPLUGINOFFSET(const unsigned char*, material, gPlugin_943ff8);
    if (!env)
        return 0.0f;
    return (float)(env[4] * 0.003921568859368563);
}

// the directional light 0xc8fc10 from the RW directional light's frame "at" (normalised), fixed colours
// 0x5f4440
void Func_5f4440() {
    memset(&gLight_c8fc10, 0, 0x68);
    RwFrame* frame = gDirLight->object.parent; // the light's frame at +0x4
    CVector d = frame->modelling.at;           // +0x30 of the frame: the modelling matrix's at vector
    d.Normalise();
    gLight_c8fc10.Direction.x = d.x;
    gLight_c8fc10.Type = 3; // D3DLIGHT_DIRECTIONAL
    gLight_c8fc10.Direction.y = d.y;
    gLight_c8fc10.Direction.z = d.z;
    gLight_c8fc10.Diffuse.b = gLight_c8fc10.Diffuse.g = gLight_c8fc10.Diffuse.r = 0.25f;
    gLight_c8fc10.Diffuse.a = 1.0f;
    gLight_c8fc10.Ambient.b = gLight_c8fc10.Ambient.g = gLight_c8fc10.Ambient.r = 0.75f;
    gLight_c8fc10.Ambient.a = 1.0f;
    gLight_c8fc10.Specular.b = gLight_c8fc10.Specular.g = gLight_c8fc10.Specular.r = 0.65f;
    gLight_c8fc10.Specular.a = 1.0f;
    gLight_c8fc10.Range = 1000.0f;
    gLight_c8fc10.Falloff = 0.0f;
    gLight_c8fc10.Attenuation1 = 0.0f;
    gLight_c8fc10.Attenuation2 = 0.0f;
    gLight_c8fc10.Attenuation0 = 1.0f;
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
    const signed char* env = *RWPLUGINOFFSET(const signed char*, material, gPlugin_943ff8);
    if (!env)
        return 0.0f;
    return (float)(env[0] * 0.125);
}

// 0x5f45f0
float GetEnvMapScaleY_5f45f0(const char* material) {
    const signed char* env = *RWPLUGINOFFSET(const signed char*, material, gPlugin_943ff8);
    if (!env)
        return 0.0f;
    return (float)(env[1] * 0.125);
}

// 0x5f4620
float GetEnvMapTranslationX_5f4620(const char* material) {
    const signed char* env = *RWPLUGINOFFSET(const signed char*, material, gPlugin_943ff8);
    if (!env)
        return 0.0f;
    return (float)(env[2] * 0.125);
}

// 0x5f4650
float GetEnvMapTranslationY_5f4650(const char* material) {
    const signed char* env = *RWPLUGINOFFSET(const signed char*, material, gPlugin_943ff8);
    if (!env)
        return 0.0f;
    return (float)(env[3] * 0.125);
}

// 0x5f4680
float GetEnvMapShininess_5f4680(const char* material) {
    const unsigned char* env = *RWPLUGINOFFSET(const unsigned char*, material, gPlugin_943ff8);
    if (!env)
        return 0.0f;
    return (float)(env[4] * 0.003921568859368563);
}

// 0x5f4720
void SetSpecularity_5f4720(char* material, float value) {
    float* spec = *RWPLUGINOFFSET(float*, material, gPlugin_944000);
    if (spec)
        *spec = value;
}

// 0x5f4740
float GetSpecularity_5f4740(const char* material) {
    const float* spec = *RWPLUGINOFFSET(const float*, material, gPlugin_944000);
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
    p0->Texture = nullptr;
    p0->renderFrameCount = 0;
    return p0;
}

// 0x5f4780
void* Func_5f4780(void* obj, int offset, int) {
    *RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, obj, offset) = &gDefaultEnvMat_5f4;
    return obj;
}
// env-map data from the file form: scales * 8, shininess * 255, the texture
// 0x5f47a0
void PackEnvMat_5f47a0(const EnvMapPipeMaterialDataBuffer* f, CustomEnvMapPipeMaterialData* out) {
    out->scaleX = (signed char)(int)(f->scaleX * 8.0);
    out->scaleY = (signed char)(int)(f->scaleY * 8.0);
    out->transScaleX = (signed char)(int)(f->transScaleX * 8.0);
    out->transScaleY = (signed char)(int)(f->transScaleY * 8.0);
    out->shininess = (unsigned char)(int)(f->shininess * 255.0);
    out->Texture = f->texture;
    out->renderFrameCount = 0;
}

// 0x5f4910
void* Func_5f4910(void* obj, int offset, int) {
    *RWPLUGINOFFSET(int, obj, offset) = 0;
    return obj;
}
// 0x5f4930
void* Func_5f4930(void* obj, int, int) {
    *RWPLUGINOFFSET(int, obj, gPlugin_944000) = 0;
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
// 0x5f49f0 target: ?GetId@?$ObjectPool@VCustomEnvMapPipeMaterialData@@@@QAEHH@Z
template int ObjectPool<CustomEnvMapPipeMaterialData>::GetId(int i);

// 0x5f4a10 target: ?SetFreeAt@?$ObjectPool@VCustomEnvMapPipeMaterialData@@@@QAEXH_N@Z
template void ObjectPool<CustomEnvMapPipeMaterialData>::SetFreeAt(int i, bool v);

// 0x5f4a40 target: ?SetIdAt@?$ObjectPool@VCustomEnvMapPipeMaterialData@@@@QAEXHE@Z
template void ObjectPool<CustomEnvMapPipeMaterialData>::SetIdAt(int i, unsigned char id);

// 0x5f4a80 target: ?GetId@?$ObjectPool@UCustomEnvMapPipeAtomicData@@@@QAEHH@Z
template int ObjectPool<CustomEnvMapPipeAtomicData>::GetId(int i);

// 0x5f4aa0 target: ?SetFreeAt@?$ObjectPool@UCustomEnvMapPipeAtomicData@@@@QAEXH_N@Z
template void ObjectPool<CustomEnvMapPipeAtomicData>::SetFreeAt(int i, bool v);

// 0x5f4ad0 target: ?SetIdAt@?$ObjectPool@UCustomEnvMapPipeAtomicData@@@@QAEXHE@Z
template void ObjectPool<CustomEnvMapPipeAtomicData>::SetIdAt(int i, unsigned char id);

// 0x5f4b10 target: ?GetId@?$ObjectPool@UCustomSpecMapPipeMaterialData@@@@QAEHH@Z
template int ObjectPool<CustomSpecMapPipeMaterialData>::GetId(int i);

// 0x5f4b30 target: ?SetFreeAt@?$ObjectPool@UCustomSpecMapPipeMaterialData@@@@QAEXH_N@Z
template void ObjectPool<CustomSpecMapPipeMaterialData>::SetFreeAt(int i, bool v);

// 0x5f4b60 target: ?SetIdAt@?$ObjectPool@UCustomSpecMapPipeMaterialData@@@@QAEXHE@Z
template void ObjectPool<CustomSpecMapPipeMaterialData>::SetIdAt(int i, unsigned char id);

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
CustomEnvMapPipeMaterialDataPool::CustomEnvMapPipeMaterialDataPool(int n, const char* name) {
    objects = new CustomEnvMapPipeMaterialData[n];
    flags = reinterpret_cast<PoolFlags*>(new PoolFlagsArray[n]);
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

// 0x5f4ce0 target: ?New@?$ObjectPool@VCustomEnvMapPipeMaterialData@@@@QAEPAVCustomEnvMapPipeMaterialData@@XZ
template CustomEnvMapPipeMaterialData* ObjectPool<CustomEnvMapPipeMaterialData>::New();

// 0x5f4d40 target: ?Delete@?$ObjectPool@VCustomEnvMapPipeMaterialData@@@@QAEXPAVCustomEnvMapPipeMaterialData@@@Z
template void ObjectPool<CustomEnvMapPipeMaterialData>::Delete(CustomEnvMapPipeMaterialData* p);

// 0x5f4d70
CustomEnvMapPipeAtomicDataPool::CustomEnvMapPipeAtomicDataPool(int n, const char* name) {
    objects = new CustomEnvMapPipeAtomicData[n];
    flags = reinterpret_cast<PoolFlags*>(new PoolFlagsArray[n]);
    ownsArrays = true;
    size = n;
    firstFree = -1;
    for (int i = 0; n > i; i++) {
        flags[i].free = 1;
        flags[i].id = 0;
    }
}

extern CustomEnvMapPipeAtomicDataPool* gEnvAtmPool_5f4; // 0xc8fc8c
// pool New (see include/Pool.h)
// 0x5f4dd0 target: ?Flush@?$ObjectPool@UPoolSlot_5f4dd0@@@@QAEXXZ
struct PoolSlot_5f4dd0;
FLUSH_SCALAR_DELETE(PoolSlot_5f4dd0)

// 0x5f4e10 target: ?New@?$ObjectPool@UCustomEnvMapPipeAtomicData@@@@QAEPAUCustomEnvMapPipeAtomicData@@XZ
template CustomEnvMapPipeAtomicData* ObjectPool<CustomEnvMapPipeAtomicData>::New();

// 0x5f4e70 target: ?Delete@?$ObjectPool@UCustomEnvMapPipeAtomicData@@@@QAEXPAUCustomEnvMapPipeAtomicData@@@Z
template void ObjectPool<CustomEnvMapPipeAtomicData>::Delete(CustomEnvMapPipeAtomicData* p);

// 0x5f4ea0
CustomSpecMapPipeMaterialDataPool::CustomSpecMapPipeMaterialDataPool(int n, const char* name) {
    objects = new CustomSpecMapPipeMaterialData[n];
    flags = reinterpret_cast<PoolFlags*>(new PoolFlagsArray[n]);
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
void Func_5f5490(RwResEntry* repEntry, char* atomic, unsigned char type, unsigned flags); // 0x5f5490
int Func_5f4530();                                                                  // 0x5f4530: device supports the effect?

// pool New (see include/Pool.h)
// 0x5f4f00 target: ?Flush@?$ObjectPool@UPoolSlot_5f4f00@@@@QAEXXZ
struct PoolSlot_5f4f00;
FLUSH_SCALAR_DELETE(PoolSlot_5f4f00)

// 0x5f4f40 target: ?New@?$ObjectPool@UCustomSpecMapPipeMaterialData@@@@QAEPAUCustomSpecMapPipeMaterialData@@XZ
template CustomSpecMapPipeMaterialData* ObjectPool<CustomSpecMapPipeMaterialData>::New();

// a private copy of the default env-map data for the material
// 0x5f50e0
CustomEnvMapPipeMaterialData* DuplicateEnvMat(CustomEnvMapPipeMaterialData** slot) {
    CustomEnvMapPipeMaterialData* e = *slot;
    if (e == &gDefaultEnvMat_5f4) {
        e = gEnvMatPool_5f4->New();
        *slot = e;
        if (!e)
            return 0;
        e->dword[0] = gDefaultEnvMat_5f4.dword[0];
        e->dword[1] = gDefaultEnvMat_5f4.dword[1];
        e->dword[2] = gDefaultEnvMat_5f4.dword[2];
    }
    return e;
}

// env-map material plugin destructor (the shared default stays)
// 0x5f5130
void* EnvMatPluginFree(char* mat, int offset, int) {
    CustomEnvMapPipeMaterialData* e = *RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, mat, offset);
    if (e != &gDefaultEnvMat_5f4 && e) {
        gEnvMatPool_5f4->Delete(e);
        *RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, mat, offset) = 0;
    }
    return mat;
}
// copy
// 0x5f5190
void* EnvMatCopy(char* dst, const char* src, int offset, int size) {
    void* s = *RWPLUGINOFFSET(void*, src, offset);
    void* d = *RWPLUGINOFFSET(void*, dst, offset);
    if (s) {
        if (!d) {
            d = gEnvMatPool_5f4->New();
            *RWPLUGINOFFSET(void*, dst, offset) = d;
            if (!d) {
                *RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, dst, offset) = &gDefaultEnvMat_5f4;
                return dst;
            }
        }
        memcpy(d, s, size);
    }
    return dst;
}

// env-map material read: the default data is shared, anything else gets a pool entry
// 0x5f51f0
void* ReadEnvMat(void* s, int len, char* mat, int offset) {
    EnvMapPipeMaterialDataBuffer f;
    CustomEnvMapPipeMaterialData e;
    RwStreamRead((RwStream *)s, &f, len);
    PackEnvMat_5f47a0(&f, &e);
    for (int i = 0; i < 3; i++)
        if (e.dword[i] != gDefaultEnvMat_5f4.dword[i]) {
            CustomEnvMapPipeMaterialData* p = gEnvMatPool_5f4->New();
            *RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, mat, offset) = p;
            if (p) {
                p->dword[0] = e.dword[0];
                p->dword[1] = e.dword[1];
                p->dword[2] = e.dword[2];
                return s;
            }
            break;
        }
    *RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, mat, offset) = &gDefaultEnvMat_5f4;
    return s;
}

// atomic env-map plugin destructor / copy
// 0x5f52d0
void* EnvAtmPluginFree(char* atomic, int offset, int) {
    CustomEnvMapPipeAtomicData* e = *RWPLUGINOFFSET(CustomEnvMapPipeAtomicData*, atomic, offset);
    if (e) {
        gEnvAtmPool_5f4->Delete(e);
        *RWPLUGINOFFSET(CustomEnvMapPipeAtomicData*, atomic, offset) = 0;
    }
    return atomic;
}
// 0x5f5320
void* EnvAtmCopy(char* dst, const char* src, int offset, int size) {
    void* s = *RWPLUGINOFFSET(void*, src, offset);
    if (s) {
        void* d = *RWPLUGINOFFSET(void*, dst, offset);
        if (!d) {
            d = gEnvAtmPool_5f4->New();
            *RWPLUGINOFFSET(void*, dst, offset) = d;
            if (!d)
                return dst;
        }
        memcpy(d, s, size);
    }
    return dst;
}
// specular material plugin destructor / copy (the texture is shared, ref counted at +0x54)
// 0x5f5370
void* SpecMatPluginFree(char* mat, int, int) {
    int off = gPlugin_944000;
    CustomSpecMapPipeMaterialData* e = *RWPLUGINOFFSET(CustomSpecMapPipeMaterialData*, mat, off);
    if (e) {
        if (e->Texture) {
            RwTextureDestroy(e->Texture);
            e->Texture = 0;
        }
        g_c8fc90_5f->Delete(e);
        *RWPLUGINOFFSET(CustomSpecMapPipeMaterialData*, mat, off) = 0;
    }
    return mat;
}
// 0x5f53d0
void* SpecMatCopy(char* dst, const char* src, int, int) {
    CustomSpecMapPipeMaterialData* s = *RWPLUGINOFFSET(CustomSpecMapPipeMaterialData*, src, gPlugin_944000);
    CustomSpecMapPipeMaterialData** pd = RWPLUGINOFFSET(CustomSpecMapPipeMaterialData*, dst, gPlugin_944000);
    CustomSpecMapPipeMaterialData* d = *pd;
    if (s) {
        if (!d) {
            d = g_c8fc90_5f->New();
            *pd = d;
            if (!d)
                return dst;
        }
        d->Specularity = s->Specularity;
        RwTexture* t = s->Texture;
        d->Texture = t;
        if (t)
            t->refCount++;
    }
    return dst;
}

// specular material read: level and texture name; an entry only for a non-zero level and a texture
// 0x5f5420
void* ReadSpecMat(void* s, int len, char* mat) {
    CustomSpecMapPipeMaterialData** p = RWPLUGINOFFSET(CustomSpecMapPipeMaterialData*, mat, gPlugin_944000);
    struct {
        float level;
        char name[24];
    } f;
    RwTexture* t;
    CustomSpecMapPipeMaterialData* e; // pool entry: level, texture (+4)
    RwStreamRead((RwStream *)s, &f, len);
    if (f.level != 0.0f && (t = RwTextureRead(f.name, 0)) != 0 && (*p = (e = g_c8fc90_5f->New())) != 0) {
        e->Texture = t;
        e->Specularity = f.level;
    }
    return s;
}

// The pipeline: one all-in-one node with two game callbacks; plugin id 0x53f2009a.
unsigned GetAtomicFlags(void* atomic);                                                             // 0x766a00 (pipeline flags: 0x2000/0x4000 no env map, bit 14)
void Func_82eeb0(int index, void* light);                                                          // 0x82eeb0 (RwD3D9SetLight)
void Func_82f0b0(int index, int enable);                                                           // 0x82f0b0 (RwD3D9EnableLight)
void Func_82ebe0(int state, void* matrix);                                                         // 0x82ebe0 (RwD3D9SetTransform)
extern float gEnvMatrix_c8fcd8[16];                                                                // 0xc8fcd8 texture matrix of the env map stage
extern float gEnvMatrix_c8fc98[16];                                                                // 0xc8fc98 texture matrix of the moving env map stage
bool Func_5f6350(float* surf, unsigned char* colour, unsigned flags, float specular, float power); // 0x5f6350
__declspec(noinline) int Func_5f6650();                                                            // 0x5f6650
// the vehicle pipeline's render callback: per mesh the env map (flag 1), the moving env map (flag 2,
// when the geometry flag 0x80), the specular light (flag 4, with the fx quality >= 2 or else by the
// flag), then the material (0x5f6350) and 0x5f6260 / 0x5f6200
// 0x5f5490
void Func_5f5490(RwResEntry* repEntry, char* atomic, unsigned char type, unsigned flags) {
    float k = (float)(g_944004 * 1.850000023841858);
    int lighting = 0;
    unsigned geoFlags = ((RpAtomic*)atomic)->geometry->flags;
    char noEnv = (GetAtomicFlags(atomic) & 0x6000) != 0;
    char bit14 = (GetAtomicFlags(atomic) >> 14) & 1;
    Func_78b580(atomic, type);
    GetRenderState_830b70(0x89, &lighting);
    char lightOff = !(gDirLight->object.flags & 1) && bit14;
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
    RxD3D9ResEntryHeader* header = &repEntry->header;
    RxD3D9InstanceData* mesh = header->instData;
    if (header->indexBuffer)
        Func_82ea10((intptr_t)header->indexBuffer);
    Func_82e8e0(header->vertexStream, header->useOffsets);
    Func_82e7c0((intptr_t)header->vertexDeclaration);
    for (int n = header->numMeshes; n > 0; n--, mesh++) {
        RpMaterial* mat = mesh->material;
        unsigned mflags = *(unsigned*)&mat->surfaceProps[1]; // sic: the specular slot holds the pipeline's flag word
        CustomEnvMapPipeMaterialData* env = *RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, mat, gPlugin_943ff8);
        char useEnv = (mflags & 1) && !noEnv;
        char useMoving = (mflags & 2) && !noEnv && ((geoFlags >> 7) & 1);
        char specOn;
        float spec, power;
        if (gFx.GetFxQuality() >= 2)
            specOn = (mflags >> 2) & 1;
        else
            specOn = (mflags & 4) && !noEnv;
        if (specOn && lighting && !lightOff) {
            CustomSpecMapPipeMaterialData* sp = *RWPLUGINOFFSET(CustomSpecMapPipeMaterialData*, mat, gPlugin_944000);
            Func_82eeb0(1, &gLight_c8fc10);
            Func_82f0b0(1, 1);
            spec = (sp->Specularity + sp->Specularity) * k;
            if (!(spec < 1.0f))
                spec = 1.0f;
            power = (float)(sp->Specularity * 100.0);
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
            gRwEngineInstance->dOpenDevice.fpRenderStateSet(2, (void*)1);
            float off[2] = {0.0f, 0.0f};
            gEnvMatrix_c8fcd8[0] = (float)(env->scaleX * 0.125);
            gEnvMatrix_c8fcd8[5] = (float)(env->scaleY * 0.125);
            gEnvMatrix_c8fcd8[15] = 1.0f;
            gEnvMatrix_c8fcd8[10] = 1.0f;
            Func_5f3fd0(env, (RpAtomic*)atomic, off);
            gEnvMatrix_c8fcd8[8] = off[0];
            gEnvMatrix_c8fcd8[9] = off[1];
            Func_82ebe0(0x11, gEnvMatrix_c8fcd8);
            Func_8326c0((int)(intptr_t)env->Texture, 1);
            int f = (int)((float)(env->shininess * 0.003921568859368563) * 254.0 * k);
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
            gRwEngineInstance->dOpenDevice.fpRenderStateSet(2, (void*)1);
            float off[2] = {0.0f, 0.0f};
            CustomEnvMapPipeAtomicData** ps = RWPLUGINOFFSET(CustomEnvMapPipeAtomicData*, atomic, gPlugin_943ffc);
            if (!*ps) {
                CustomEnvMapPipeAtomicData* st = gEnvAtmPool_5f4->New();
                *ps = st;
                if (st) {
                    st->OffsetU = 0.0f;
                    st->PrevPosY = 0.0f;
                    st->PrevPosX = 0.0f;
                    Func_5f40a0((RpAtomic*)atomic, off, st, env);
                }
            } else
                Func_5f40a0((RpAtomic*)atomic, off, *ps, env);
            gEnvMatrix_c8fc98[15] = 1.0f;
            gEnvMatrix_c8fc98[10] = 1.0f;
            gEnvMatrix_c8fc98[5] = 1.0f;
            gEnvMatrix_c8fc98[0] = 1.0f;
            gEnvMatrix_c8fc98[8] = off[0];
            gEnvMatrix_c8fc98[9] = off[1];
            Func_82ebe0(0x11, gEnvMatrix_c8fc98);
            Func_8326c0((int)(intptr_t)env->Texture, 1);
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
        SetAlpha(mesh->field_c == 0 && mesh->material->color.alpha == 0xff ? 0 : 1);
        if (!plain) {
            if (lighting) {
                unsigned c;
                memcpy(&c, &mesh->material->color, sizeof c);
                switch (c & 0xffffff) {
                    case 0xaf00ff:
                    case 0xc8ff00:
                    case 0xff00ff:
                    case 0xffff00:
                    case 0xff3c:
                    case 0x3cff:
                    case 0xafff:
                    case 0xffb9:
                        c = (unsigned)mesh->material->color.alpha << 24; // the special (selectable) colours
                        break;
                }
                Func_5f6350(mesh->material->surfaceProps, (unsigned char*)&c, flags, spec, power);
            }
            Func_5f6260((CD3D9DrawRecord*)header, (CD3D9DrawRecord*)mesh, (char)flags, mesh->material->texture);
        } else
            Func_5f6200((CD3D9DrawRecord*)header, (CD3D9DrawRecord*)mesh);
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
    RxPipeline* pipe = (RxPipeline*)Func_83a000();
    if (pipe) {
        void* locked = Func_83b1e0(pipe);
        if (locked) {
            void** def = (void**)Func_78cad0();
            if (Func_83a790(Func_83b430(locked, 0, def, 0))) {
                void* node = Func_83b380(pipe, *def, 0, 0);
                Func_78bb70(node, Func_78bb80(node));
                Func_78bb90(node, Func_5f3fa0);
                Func_78bbd0(node, Func_5f5490);
                pipe->field_2c = 0x53f2009a;
                pipe->field_30 = 0x53f2009a;
                return pipe;
            }
        }
        Func_83a070(pipe);
    }
    return 0;
}


// 0x5f5b90
int Func_5f5b90() {
    gPipeVehicle_c8fc84 = CreateEnvMapPipeline();
    if (!gPipeVehicle_c8fc84 || !Func_5f4530())
        return 0;
    memset(&gLight_c8fc10, 0, 0x68);
    gEnvMatPool_5f4 = new CustomEnvMapPipeMaterialDataPool(0x1000, "CustomEnvMapPipeMatDataPool");
    gEnvAtmPool_5f4 = new CustomEnvMapPipeAtomicDataPool(0x400, "CustomEnvMapPipeAtmDataPool");
    g_c8fc90_5f = new CustomSpecMapPipeMaterialDataPool(0x1000, "CustomSpecMapPipeMaterialDataPool");
    return 1;
}

unsigned char* Func_82f570(); // 0x82f570 (RenderWare): the device's D3DCAPS9

// the material's env-map texture (from matfx, or tex); data without a texture or coefficient goes
// back to the default
// 0x5f5d90
void SetEnvMapTexture_5f5d90(RpMaterial* mat, RwTexture* tex) {
    CustomEnvMapPipeMaterialData** slot = RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, mat, gPlugin_943ff8);
    CustomEnvMapPipeMaterialData* e = *slot;
    if (e == &gDefaultEnvMat_5f4) {
        e = gEnvMatPool_5f4->New();
        *slot = e;
        if (!e)
            return;
        e->dword[0] = gDefaultEnvMat_5f4.dword[0];
        e->dword[1] = gDefaultEnvMat_5f4.dword[1];
        e->dword[2] = gDefaultEnvMat_5f4.dword[2];
    }
    if (!e)
        return;
    if (!tex) {
        RwTexture* t = mat ? (*RWPLUGINOFFSET(RwTexture**, mat, gPluginMatFx_d266ac))[1] : 0;
        e->Texture = t;
        CustomEnvMapPipeMaterialDataPool* p = gEnvMatPool_5f4;
        float coef = e->shininess * 0.003921568859368563;
        if (!t || coef == 0.0f) {
            p->Delete(e);
            *slot = &gDefaultEnvMat_5f4;
            e = &gDefaultEnvMat_5f4;
        }
    } else
        e->Texture = (RwTexture*)(intptr_t)(intptr_t)tex;
    if (e->Texture)
        e->Texture->filterAddressing = (e->Texture->filterAddressing & 0xffff0000) | 0x1102; // low 16 bits only, as the short store
}

// Plugins 0x253f2fc, 0x253f2f4, 0x253f2f6.
// 0x5f5ff0
int Func_5f5ff0() {
    gPlugin_943ff8 = Func_7823e0(4, 0x253f2fc, Func_5f4780, EnvMatPluginFree, EnvMatCopy);
    if (gPlugin_943ff8 < 0)
        return 0;
    if (Func_782410(0x253f2fc, ReadEnvMat, Func_5f48a0, Func_5f48e0) < 0) {
        gPlugin_943ff8 = -1;
        return 0;
    }
    gDefaultEnvMat_5f4.dword[0] = 0x08080808;
    gDefaultEnvMat_5f4.shininess = 0xff;
    gDefaultEnvMat_5f4.Texture = 0;
    gDefaultEnvMat_5f4.renderFrameCount = 0;
    gPlugin_943ffc = Func_780590(4, 0x253f2f4, Func_5f4910, EnvAtmPluginFree, EnvAtmCopy);
    if (gPlugin_943ffc < 0)
        return 0;
    gPlugin_944000 = Func_7823e0(4, 0x253f2f6, Func_5f4930, SpecMatPluginFree, SpecMatCopy);
    if (gPlugin_944000 < 0)
        return 0;
    if (Func_782410(0x253f2f6, ReadSpecMat, Func_5f4950, Func_5f49c0) < 0) {
        gPlugin_944000 = -1;
        return 0;
    }
    return 1;
}

static __forceinline float EnvCoef_5f60(CustomEnvMapPipeMaterialData* e) {
    float a = e->shininess * 0.003921568859368563;
    return a;
}
static __forceinline float SpecCoef_5f60(CustomSpecMapPipeMaterialData* s) { return s->Specularity; }
// vehicle material: env map (flag 1, or 2 for "x..." textures), specular (flag 4)
// 0x5f60f0
void* SetupVehicleMaterialCB_5f60f0(RpMaterial* mat, void*) {
    *(unsigned*)&mat->surfaceProps[1] = 0; // sic: the specular slot holds the pipeline's flag word
    if (RpMatFXMaterialGetEffects(mat) == 2)
        SetEnvMapTexture_5f5d90(mat, 0);
    CustomEnvMapPipeMaterialData* e = *RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, mat, gPlugin_943ff8);
    unsigned f = 0;
    if (e) {
        float a = EnvCoef_5f60(e);
        if (a != 0.0f && e && e->Texture) {
            RwTexture* t = e->Texture;
            f = (t->field_10 == 'x') + 1;
        }
    }
    CustomSpecMapPipeMaterialData* s = *RWPLUGINOFFSET(CustomSpecMapPipeMaterialData*, mat, gPlugin_944000);
    if (s) {
        float v = SpecCoef_5f60(s);
        if (v != 0.0f && s && s->Texture)
            f |= 4;
    }
    *(unsigned*)&mat->surfaceProps[1] = (*(unsigned*)&mat->surfaceProps[1] & 0xfffffff8) | f; // sic: the specular slot holds the pipeline's flag word
    return mat;
}
// 0x5f61c0
RpAtomic* SetVehiclePipeline_5f61c0(RpAtomic* atomic) {
    RpGeometryForAllMaterials(atomic->geometry, (RpMaterialCallBack)SetupVehicleMaterialCB_5f60f0, 0);
    atomic->pipeline = (RxPipeline*)gPipeVehicle_c8fc84;
    SetPipelineId(atomic, 0x53f2009a);
    return atomic;
}

// 0x5f6200
int Func_5f6200(CD3D9DrawRecord* p0, CD3D9DrawRecord* p1) {
    Func_82e840(0);
    Func_82e800(p1->field_10);
    if (p0->field_8) {
        return Func_82eb70(p0->field_c, p1->field_14, 0, p1->field_18, p1->field_1c, p1->field_20);
    }
    return Func_82ebb0(p0->field_c, p1->field_14, p1->field_20);
}

// 0x5f6260
int Func_5f6260(CD3D9DrawRecord* p0, CD3D9DrawRecord* p1, char a2, RwTexture* a3) {
    if ((a2 & 132)) {
        Func_8326c0(((intptr_t)a3), 0);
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

// 0x5f67d0
RpMaterial* Func_5f67d0(RpMaterial* obj, int* src) {
    RwTexture* v = (RwTexture*)g_c8fd20;
    obj->color = *(RwRGBA*)src;
    if (obj->texture != v)
        RpMaterialSetTexture(obj, v);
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

static inline float Rand01_5f6() { return (float)(rand() / 32767.0); }
// draws count batched plants (0x5c each): within the fade distance (0x944064, halved at low fx
// quality, + 20), alpha faded over the last 20 m, the colour by the light byte; each instance (count
// +0x32) at a random point of the triangle (+0, +0xc, +0x18), beyond the near limit (0xc8fd1c - 2),
// scaled and bent (wind 0xc8fd18) at random, through the atomic's render callback (+0x48)
// 0x5f68d0
int Func_5f68d0(CPPTriPlant* p, int count, RpAtomic** atomics, int a3) {
    float* cam = &gPlantCam_c8fd28.x;
    for (int i = 0; i < count; i++, p++) {
        float dx = p->centre.x - cam[0], dy = p->centre.y - cam[1], dz = p->centre.z - cam[2];
        float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
        float fade = gFx.GetFxQuality() >= 2 ? g_944064 : (float)(g_944064 * 0.5);
        float farDist = (float)(fade + 20.0);
        if (farDist < dist)
            continue;
        RpAtomic* atomic = atomics[p->model];
        RwFrame* frame = atomic->parent;
        RwMatrix* m = &frame->modelling;
        srand((int)(__int64)p->seed);
        unsigned char alpha = p->colour[3];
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
        float lf = (float)(unsigned char)p->intensity;
        if (!(lf < 255.0))
            lf = 255.0f;
        unsigned light = (unsigned short)(int)lf;
        unsigned char c[4];
        c[0] = (unsigned char)(((unsigned char)p->colour[0] * light) >> 8);
        c[2] = (unsigned char)(((unsigned char)p->colour[2] * light) >> 8);
        c[1] = (unsigned char)(((unsigned char)p->colour[1] * light) >> 8);
        c[3] = alpha;
        g_c8fd20 = p->texture;
        RpGeometryForAllMaterials(atomic->geometry, (RpMaterialCallBack)((intptr_t)Func_5f67d0), (void *)((intptr_t)c));
        int n = p->count;
        if (n <= 0)
            continue;
        double k = 1.0 - 0.0;
        for (; n; n--) {
            float r1 = Rand01_5f6();
            float r2 = Rand01_5f6();
            float v = (float)(r2 * k + 0.0f);
            float u = (float)(k * r1 + 0.0f);
            CVector pos;
            Func_5f6690(&pos, &p->v1, &p->v2, &p->v3, u, v);
            float ex = pos.x - cam[0], ey = pos.y - cam[1], ez = pos.z - cam[2];
            float d = (float)sqrt(ex * ex + ey * ey + ez * ez);
            if (d < (float)(g_c8fd1c - 2.0)) {
                rand();
                rand();
                rand();
                continue;
            }
            RwFrameTranslate(frame, &pos, (RwOpCombineType)0);
            float sxy = (float)(Rand01_5f6() * k + 0.0) * p->scale_var_xy + p->scale_xy;
            m->right.x *= sxy;
            m->up.y *= sxy;
            float sz = (float)(Rand01_5f6() * k + 0.0) * p->scale_var_z + p->scale_z;
            m->at.z *= sz;
            float w = (float)(((float)(Rand01_5f6() * k + 0.0) * p->wind_bend_var + 1.0) * (p->wind_bend_scale * g_c8fd18));
            m->at.x = w;
            m->at.y = w;
            RwMatrixUpdate(m);
            atomic->renderCallBack(atomic);
        }
    }
    return 1;
}

int Func_5f68d0(CPPTriPlant* plants, int count, RpAtomic** atomics, int a3); // 0x5f68d0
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
    Func_5f68d0(m_Buffer, m_CurrentIndex, (RpAtomic**)tex, 0);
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
void Func_5f6e80(CPPTriPlant* plant, int set) {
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
extern CPlantLocTri* gPlantFree54_c908d4;     // 0xc908d4
extern CPlantLocTri* gPlantLists_c908d8[4];   // 0xc908d8
extern CPlantLocTri g_c90998[256];            // 0xc90998 (defined below)
extern CPlantColEntEntry g_c95d98[40];        // 0xc95d98 (defined below)

// 0x5f7270
CPlantColEntEntry* FindPlantRecordForEntity(CEntity* entity) {
    for (CPlantColEntEntry* record = g_c908ec_5f; record; record = record->m_next) {
        if (record->m_entity == entity)
            return record;
    }
    return 0;
}

struct CPlantSurfProp;
CPlantSurfProp* GetSurfaceEntry(unsigned short surface); // 0x729660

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
void Func_5f72d0(CPlantLocTri** from, CPlantLocTri** to, CPlantLocTri* r) {
    MoveRec_5f7(*from, *to, r);
}

// 0x5f7440
void CPlantLocTri::Func_5f7440() {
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
    CPlantSurfProp* s = GetSurfaceEntry(m_surface);
    MoveRec_5f7(gPlantLists_c908d8[s->m_SlotId], gPlantFree54_c908d4, this);
    m_flags &= 0xf8;
    m_surface = 0xff;
}

// 0x5f7540
CPlantColEntEntry* CPlantColEntEntry::AddEntry(CEntity* e) {
    m_entity = e;
    e->RegisterReference((CEntity**)this);
    CColData* tris = e->GetColModel()->m_pColData;
    if (!tris)
        return 0;
    short n = tris->m_nNumTriangles;
    if (n <= 0)
        return 0;
    int count = n;
    m_numTris = n;
    m_tris = (CPlantLocTri**)RwMalloc(count * 4, 0);
    for (int i = 0; i < count; i++)
        m_tris[i] = 0;
    MoveRec_5f7(g_c908e8_5f, g_c908ec_5f, this);
    return this;
}

// 0x5f7610
void CPlantColEntEntry::ReleaseEntry() {
    if (m_tris) {
        for (int i = 0; i < m_numTris; i++) {
            CPlantLocTri* t = m_tris[i];
            if (t)
                t->Func_5f7440();
        }
        RwFree(m_tris);
        m_tris = 0;
        m_numTris = 0;
    }
    if (m_entity) {
        m_entity->CleanUpOldReference((CEntity**)this);
        m_entity = 0;
    }
    MoveRec_5f7(g_c908ec_5f, g_c908e8_5f, this);
}

// flag 0x200 (+0x12) when a collision face has a surface with procedural objects
// 0x5f7390
bool SetProcObjFlag(CBaseModelInfo* mi) {
    mi->m_nFlags &= 0xfdff;
    CColData* data = mi->m_pColModel->m_pColData;
    if (!data)
        return false;
    short n = data->m_nNumTriangles;
    if (!n)
        return false;
    for (int i = 0; i < n; i++) {
        CColTriangle* face = data->m_pTriangles + i;
        // the calls return bool in al (header declares int): test the low byte
        if ((unsigned char)gSurfaceInfos_c0c750.IsProcObjSurface1(face->m_nMaterial)) {
            mi->m_nFlags |= 0x200;
            return true;
        }
        if ((unsigned char)gSurfaceInfos_c0c750.IsProcObjSurface2(face->m_nMaterial)) {
            mi->m_nFlags |= 0x200;
            return true;
        }
    }
    return false;
}

// ---- Procedural plants (PLANTS.DAT, models\grass): the init path 0x5f9030-0x5f9b40. RenderWare
// calls by address (placeholder names; the comments give the RW API the arguments fit).
void* Func_780f50_5f9(void* geometry, void* triangle);                                   // 0x780f50 (triangle's material)
void* GetFirstAtomic(void* clump);                                                       // 0x761690
void Func_761be0(RpAtomic* atomic, int a1);                                                  // 0x761be0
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

extern int gNumPlantSurfs_cc5dcc;                          // 0xcc5dcc
extern void** gGrassTexSets_c90930[4];                     // 0xc90930
extern void* gGrassAtomics1_c90950[4];                     // 0xc90950
extern void** gGrassAtomicSets_c90980[4];                  // 0xc90980
extern void* gGrassShadowTex_c960c4;                       // 0xc960c4 gras07Si
__declspec(noinline) bool Func_5f6890(int a0, int a1);     // 0x5f6890
__declspec(noinline) void Func_5f67a0(float a0, float a1); // 0x5f67a0
CPlantSurfProp* GetSurfaceEntry(unsigned short surface);   // 0x729660 (0 past 0xb2)

extern char gCamMat[], gCamMatrix2[];                        // 0xbfce94 0xbfcedc
extern char g_bfcdb8;                                        // 0xbfcdb8 (the second frustum is tested too)
__declspec(noinline) void Func_5f6e80(CPPTriPlant* plant, int set); // 0x5f6e80
// draws the four plant lists: each visible placement (3 plant kinds of its surface, 0x28 each from
// +4) as a 0x5c-byte batch entry, coloured by the record's day/night light byte (+0x47) and 0x943ff0
// 0x5f7860
void Func_5f7860() {
    if (!gFx.GetFxQuality())
        return;
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTIONREF, 0);
    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTION, 8);
    for (int set = 0; set < 4; set++) {
        void** tex = gGrassTexSets_c90930[set];
        CPlantLocTri* first = gPlantLists_c908d8[set];
        int batchSet = 0;
        switch (set) {
            case 0: batchSet = 0; break;
            case 1: batchSet = 1; break;
            case 2: batchSet = 2; break;
            case 3: batchSet = 3; break;
        }
        for (CPlantLocTri* e = first; e; e = e->m_next) {
            if (!(e->m_flags & 1))
                continue;
            CPlantSurfProp* s = GetSurfaceEntry(e->m_surface);
            for (int k = 0; k < 3; k++) {
                CPlantSurfPropPlantData* def = &s->m_e[k];
                float r = e->m_radius;
                if (!gCamera.IsSphereVisibleM((CVector*)&e->field_0[9], r, gCamMat) && !(g_bfcdb8 && gCamera.IsSphereVisibleM((CVector*)&e->field_0[9], r, gCamMatrix2)))
                    continue;
                if (def->field_0 == 0xffff)
                    continue;
                CPPTriPlant rec;
                memcpy(&rec, e->field_0, 0x24);
                memcpy(&rec.centre, e->field_0 + 9, 0xc);
                rec.model = def->field_0;
                rec.count = (unsigned short)((&e->field_40)[k] + 8) & 0xfff8;
                rec.scale_xy = def->field_c;
                rec.scale_z = def->field_10;
                rec.texture = tex[def->field_2];
                rec.colour[0] = def->m_colour.r;
                rec.colour[1] = def->m_colour.g;
                rec.colour[2] = def->m_colour.b;
                rec.colour[3] = def->m_colour.a;
                unsigned char lb = e->m_nLighting;
                float lo = (float)((lb & 0xf) * 0.5 / 15.0);
                float g = g_943ff0;
                float hi = (float)((lb >> 4) * 0.5 / 15.0);
                float x = (1.0f - g) * lo + g * hi;
                unsigned lit = (unsigned char)(int)(x * 255.0);
                rec.colour[0] = (unsigned char)(rec.colour[0] * lit >> 8);
                rec.colour[1] = (unsigned char)(rec.colour[1] * lit >> 8);
                rec.colour[2] = (unsigned char)(rec.colour[2] * lit >> 8);
                rec.seed = (&e->field_34)[k];
                rec.intensity = def->field_8;
                rec.scale_var_xy = def->field_14;
                rec.intensity_var = def->field_9;
                rec.scale_var_z = def->field_18;
                rec.wind_bend_scale = def->field_20;
                rec.wind_bend_var = def->field_24;
                Func_5f6e80(&rec, batchSet);
            }
        }
        Func_5f6f00();
    }
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTION, 7);
    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTIONREF, 0);
}

// squared distance from p to the entity's bounding sphere surface (to its centre when inside); the
// original passes the entity in eax and p in ebx

// 0x5f7be0
float Func_5f7be0(CEntity* e, CVector* p) {
    CVector c;
    CColModel* col = e->GetColModel();
    if (e->m_matrix) {
        CVector local = col->m_boundSphereCenter;
        CVector tmp;
        c = *MultiplyMatrixWithVector(&tmp, (CMatrix*)e->m_matrix, &local);
    } else {
        TransformSimple(&c, &e->m_placement, &col->m_boundSphereCenter);
    }
    CVector d;
    d.x = p->x - c.x;
    d.y = p->y - c.y;
    d.z = p->z - c.z;
    float r = col->m_boundSphereRadius;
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
void Func_5f7d40(CPlantColEntEntry* r, CVector* cam, int a2, int first, int last) {
    (r->m_entity)->GetColModel();
    for (int i = first; i <= last; i++) {
        CPlantLocTri* t = r->m_tris[i];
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
float Func_5f8050(CPlantLocTri* r) {
    CVector a, b, n;
    a.x = r->field_0[3] - r->field_0[0];
    a.y = r->field_0[4] - r->field_0[1];
    a.z = r->field_0[5] - r->field_0[2];
    b.x = r->field_0[6] - r->field_0[0];
    b.y = r->field_0[7] - r->field_0[1];
    b.z = r->field_0[8] - r->field_0[2];
    CrossProduct(&n, &a, &b);
    return sqrtf(n.z * n.z + n.x * n.x + n.y * n.y) * 0.5;
}

// fills a triangle record (corners, centre, radius, plant counts from area x density per kind) and moves
// it from the free list to its type's list (or list 3); 0 when no plant would grow there
// 0x5f80e0
CPlantLocTri* CPlantLocTri::Func_5f80e0(CVector* v0, CVector* v1, CVector* v2, unsigned char surface, unsigned char lighting, unsigned char flag0, unsigned char flag1) {
    CVector a = *v0, b = *v1, e = *v2;
    *(CVector*)&field_0[0] = a;
    *(CVector*)&field_0[3] = b;
    *(CVector*)&field_0[6] = e;
    m_surface = surface;
    m_nLighting = lighting;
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
        CPlantSurfProp* s = GetSurfaceEntry(surface);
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
            Func_5f72d0(&gPlantFree54_c908d4, &gPlantLists_c908d8[s->m_SlotId], this);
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
// keeps the entity records of the buildings within 340 of cam (in the current area or area 13) whose
// model has flag 0x200 and drops the others (all when unloadAll); false when the records ran out
// 0x5f83d0
bool Func_5f83d0(CVector* cam, char unloadAll) {
    if (unloadAll) {
        for (CPlantColEntEntry* r = g_c908ec_5f; r;) {
            CPlantColEntEntry* next = r->m_next;
            if (!r->m_entity)
                r->ReleaseEntry();
            r = next;
        }
        return true;
    }
    for (CPlantColEntEntry* r = g_c908ec_5f; r;) {
        CPlantColEntEntry* next = r->m_next;
        if (!r->m_entity || Func_5f7be0(r->m_entity, cam) > 115600.0 ||
            (r->m_entity->m_areaCode != gCurrArea && r->m_entity->m_areaCode != 13))
            r->ReleaseEntry();
        r = next;
    }
    if (!g_c908e8_5f)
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
            for (CPtrNode* n = gSectors[cy * 120 + cx].buildings.head; n;) {
                CEntity* e = (CEntity*)n->item;
                n = n->next;
                if (e->m_flags & 0x4000000)
                    continue;
                if (e->m_ScanCode == gScanCode)
                    continue;
                e->m_ScanCode = gScanCode;
                unsigned char area = e->m_areaCode;
                if (area != gCurrArea && area != 13)
                    continue;
                CBaseModelInfo* mi = gModelInfos[e->m_modelIndex];
                if (mi->GetModelType() != 1 || !(mi->m_nFlags & 0x200))
                    continue;
                CPlantColEntEntry* r;
                for (r = g_c908ec_5f; r; r = r->m_next)
                    if (r->m_entity == e)
                        break;
                if (r)
                    continue;
                if (Func_5f7be0(e, cam) <= 115600.0) {
                    if (!g_c908e8_5f)
                        return false;
                    g_c908e8_5f->AddEntry(e);
                    if (!g_c908e8_5f)
                        return false;
                }
            }
        }
    }
    return true;
}

void TransformPoints(CVector* out, int n, CMatrix* m, CVector* in); // 0x55fb20 n points through m
bool TestSphereBox(CSphere* s, CBox* b);                               // 0x4109f0
void Func_5f7d40(CPlantColEntEntry* r, CVector* cam, int a2, int first, int last); // 0x5f7d40
void Func_5f86e0(CPlantColEntEntry* r, CVector* cam, int a2, int first, int last); // 0x5f86e0
// takes triangle records for first..last (frame slot a2, or all for 0xfafafafa) that have none, when a
// corner, the centre or an edge midpoint is within 100 of cam and the surface grows plants or objects
// 0x5f86e0
void Func_5f86e0(CPlantColEntEntry* r, CVector* cam, int a2, int first, int last) {
    CEntity* e = r->m_entity;
    CColData* data = e->GetColModel()->m_pColData;
    if (!data)
        return;
    for (int i = first; i <= last; i++) {
        if ((a2 != 0xfafafafa && a2 != (i & 7)) || r->m_tris[i] || !gPlantFree54_c908d4)
            continue;
        CColTriangle* tri = data->m_pTriangles + i;
        CVector in[3];
        data->GetVertex(&in[0], tri->m_vertices[0]);
        data->GetVertex(&in[1], tri->m_vertices[1]);
        data->GetVertex(&in[2], tri->m_vertices[2]);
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
        unsigned char surface = tri->m_nMaterial;
        unsigned char plants = (unsigned char)gSurfaceInfos_c0c750.IsProcObjSurface1(surface);
        unsigned char objects = (unsigned char)gSurfaceInfos_c0c750.IsProcObjSurface2(surface);
        CPlantLocTri* t = gPlantFree54_c908d4;
        if (!plants && !objects)
            continue;
        if (!t->Func_5f80e0(&v[0], &v[1], &v[2], surface, tri->m_nLighting, plants, objects))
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
    for (CPlantColEntEntry* r = g_c908ec_5f; r; r = r->m_next) {
        CEntity* e = r->m_entity;
        CColData* data = e->GetColModel()->m_pColData;
        if (!data || (short)data->m_nNumTriangles != r->m_numTris)
            continue;
        int last = r->m_numTris - 1;
        Func_5f7d40(r, cam, a2, 0, last);
        if (data->field_7 & 2) {
            int n = data->GetFaceGroupCountUnchecked();
            int k = 0;
            if (n > 0) do {
                    CColFaceGroup* grp = data->GetFaceGroup(k);
                    CVector pts[2];
                    memcpy(pts, grp, sizeof(pts));
                    if (!e->m_matrix) {
                        e->AllocateMatrix();
                        e->m_placement.UpdateMatrix(e->m_matrix);
                    }
                    CVector out[2];
                    TransformPoints(out, 2, e->m_matrix, pts);
                    CBox box;
                    box.Set(out[0], out[1]);
                    box.Recalc();
                    CSphere s;
                    s.Set(100.0f, *cam);
                    if (TestSphereBox(&s, &box))
                        Func_5f86e0(r, cam, a2, grp->m_nFirstTriangle, grp->m_nLastTriangle);
                    k++;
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
        for (CPlantColEntEntry* r = g_c908ec_5f; r;) {
            CPlantColEntEntry* next = r->m_next;
            if (!r->m_entity)
                r->ReleaseEntry();
            r = next;
        }
    }
    Func_5f8d20(cam, g_c960c0++ & 7);
    return true;
}

// material callback: colour from *data, texture gras07Si
// 0x5f9030
void* Func_5f9030(void* material, void* data) {
    RwRGBA c = *(RwRGBA*)data;
    void* tex = gGrassShadowTex_c960c4;
    ((RpMaterial*)material)->color = c;
    RpMaterialSetTexture((RpMaterial *)material, (RwTexture *)tex);
    return material;
}

// a non-native geometry is replaced by a copy (vertices, texcoords, triangles, materials)
// 0x5f9080
void* Func_5f9080(RpAtomic* atomic) {
    RpGeometry* g = atomic->geometry;
    if (g->flags & 8)
        return (void*)atomic; // sic: the original returns whatever eax holds here; callers ignore it
    RpMorphTarget* morph = g->morphTarget;
    int numVerts = g->numVertices;
    int numTris = g->numTriangles;
    RpGeometry* ng = RpGeometryCreate(numVerts, numTris, 0xd);
    void* tc = g->texCoords[0];
    void* ntc = ng->texCoords[0];
    memcpy(ng->morphTarget->verts, morph->verts, numVerts * 0xc);
    memcpy(ntc, tc, numVerts * 8);
    RpTriangle* tri = (RpTriangle*)g->triangles;
    RpTriangle* ntri = (RpTriangle*)ng->triangles;
    memcpy(ntri, tri, numTris * 8);
    if (numTris > 0) {
        int i = numTris;
        do {
            RpGeometryTriangleSetMaterial(ng, ntri, (RpMaterial *)(Func_780f50_5f9(g, tri)));
            tri++;
            ntri++;
        } while (--i != 0);
    }
    RpGeometryUnlock(ng);
    ng->flags |= 2;
    RpAtomicSetGeometry((atomic), ng, 1);
    return (void*)atomic;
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
        void* s = RwStreamOpen((RwStreamType)2, (RwStreamAccessType)1, path);
        if (s && RwStreamFindChunk((RwStream *)s, 0x10, 0, 0))
            clump = RpClumpStreamRead((RwStream *)s);
        RwStreamClose((RwStream *)s, 0);
        RpAtomic* a = (RpAtomic*)GetFirstAtomic(clump);
        Func_761be0(a, 4);
        Func_5f9080(a);
        RpGeometry* g = a->geometry;
        RpGeometryLock(g, 0xfff);
        g->flags = g->flags & ~0x30 | 0x40;
        RpGeometryUnlock(g);
        int white = -1; // 0xffffffff: CRGBA(0xff, 0xff, 0xff, 0xff) as one dword
        if (g->flags & 8) {
            RpGeometryLock(g, 0xfff);
            int* prelit = (int*)g->preLitLum;
            if (prelit) {
                int k = g->numVertices;
                if (k > 0)
                    while (k--)
                        *prelit++ = white;
            }
            RpGeometryUnlock(g);
        }
        white = colour;
        RpGeometryForAllMaterials(a->geometry, (RpMaterialCallBack)Func_5f9030, &white);
        RpAtomic* c = RpAtomicClone((a));
        RpClumpDestroy((RpClump *)clump);
        Func_761be0(c, 2);
        RpAtomicSetFrame((c), RwFrameCreate());
        *out++ = (void*)c;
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
        CPlantSurfPropPlantData* e = 0;
        lineNo++;
        if (strcmp(line, ";the end") == 0)
            break;
        if (*line == ';')
            continue;
        unsigned col = 0;
        char delims[3] = " \t";
        char* tok = strtok(line, delims);
        CPlantSurfProp* surf = 0;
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
                        surf = &g_cc4230_5f[gNumPlantSurfs_cc5dcc++];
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
                case 2: surf->m_SlotId = (short)atoi(tok); break;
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
    // the loop ends at the count's address (0xcc5dcc) = the table's start (0xcc4230) + 0x1b9c
    for (CPlantSurfProp* s = g_cc4230_5f; s < g_cc4230_5f + 0x1b9c / sizeof(CPlantSurfProp); s++) {
        s->m_SlotId = 0;
        for (int k = 0; k < 3; k++) {
            CPlantSurfPropPlantData* e = &s->m_e[k];
            e->field_0 = 0xffff;
            e->field_2 = 0;
            e->m_colour = CRGBA(0xff, 0xff, 0xff, 0xff);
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
    gPlantFree54_c908d4 = g_c90998;
    for (int i = 0; i < 256; i++) {
        CPlantLocTri* r = &g_c90998[i];
        for (int k = 0; k < 12; k++)
            r->field_0[k] = 0.0f;
        r->m_surface = 0;
        r->field_40 = 0;
        r->field_42 = 0;
        r->field_44 = 0;
        r->m_prev = i == 0 ? 0 : &g_c90998[i - 1];
        r->m_next = i == 255 ? 0 : &g_c90998[i + 1];
    }
    g_c908ec_5f = 0;
    g_c908e8_5f = g_c95d98;
    for (int i = 0; i < 40; i++) {
        CPlantColEntEntry* r = &g_c95d98[i];
        r->m_entity = 0;
        r->m_tris = 0;
        r->m_numTris = 0;
        r->m_prev = i == 0 ? 0 : &g_c95d98[i - 1];
        r->m_next = i == 39 ? 0 : &g_c95d98[i + 1];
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
    t = RwTextureRead("txgrass0_0", 0);
    ((char*)t)[0x50] = 2;
    ((char*)t)[0x51] = 0x11;
    gGrassTex_c908f0[0] = t;
    t = RwTextureRead("txgrass0_1", 0);
    ((char*)t)[0x50] = 2;
    ((char*)t)[0x51] = 0x11;
    gGrassTex_c908f0[1] = t;
    t = RwTextureRead("txgrass0_2", 0);
    ((char*)t)[0x50] = 2;
    ((char*)t)[0x51] = 0x11;
    gGrassTex_c908f0[2] = t;
    t = RwTextureRead("txgrass0_3", 0);
    ((char*)t)[0x50] = 2;
    ((char*)t)[0x51] = 0x11;
    gGrassTex_c908f0[3] = t;
    t = RwTextureRead("txgrass1_0", 0);
    ((char*)t)[0x50] = 2;
    ((char*)t)[0x51] = 0x11;
    gGrassTex_c908f0[4] = t;
    t = RwTextureRead("txgrass1_1", 0);
    ((char*)t)[0x50] = 2;
    ((char*)t)[0x51] = 0x11;
    gGrassTex_c908f0[5] = t;
    t = RwTextureRead("txgrass1_2", 0);
    ((char*)t)[0x50] = 2;
    ((char*)t)[0x51] = 0x11;
    gGrassTex_c908f0[6] = t;
    t = RwTextureRead("txgrass1_3", 0);
    ((char*)t)[0x50] = 2;
    ((char*)t)[0x51] = 0x11;
    gGrassTex_c908f0[7] = t;
    t = RwTextureRead("gras07Si", 0);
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
CStaticLifetimeAnchor gStatic_89b900;
// 0x5f6f70
CPlantLocTri::CPlantLocTri() {}
// 0x89b940 target: ??__Eg_c90998@@YAXXZ
// 0x89dac0 target: ??__Fg_c90998@@YAXXZ
CPlantLocTri g_c90998[256]; // 0xc90998
// 0x5f6f50
CPlantColEntEntry::CPlantColEntEntry() {}
// 0x89b970 target: ??__Eg_c95d98@@YAXXZ
// 0x89dae0 target: ??__Fg_c95d98@@YAXXZ
CPlantColEntEntry g_c95d98[40]; // 0xc95d98

// 0x89b910 target: ??__Eg_c90990@@YAXXZ
// 0x89dab0 target: ??__Fg_c90990@@YAXXZ
CRGBAGlobal g_c90990(255, 255, 255, 255); // 0xc90990

// 0x5f6f80
CPlantLocTri::~CPlantLocTri() {}

// 0x5f6f60
CPlantColEntEntry::~CPlantColEntEntry() {}

extern double gDraft_8a1ed8;       // 0x8a1ed8
extern double gDraft_8afa50;       // 0x8afa50

// 0x5f29f0
RwTexture* Func_5f29f0(RpMaterial* param_1) {
    if (*RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, param_1, gPlugin_943ff8) == 0) {
        return 0;
    }
    return (*RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, param_1, gPlugin_943ff8))->Texture;
}

// 0x5f3670
RwTexture* Func_5f3670(RpMaterial* param_1) {
    if (*RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, param_1, gPlugin_943ff8) == 0) {
        return 0;
    }
    return (*RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, param_1, gPlugin_943ff8))->Texture;
}

// 0x5f45a0
RwTexture* Func_5f45a0(RpMaterial* param_1) {
    if (*RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, param_1, gPlugin_943ff8) == 0) {
        return 0;
    }
    return (*RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, param_1, gPlugin_943ff8))->Texture;
}

// 0x5f4700
RwTexture* Func_5f4700(RpMaterial* param_1) {
    if (*RWPLUGINOFFSET(CustomSpecMapPipeMaterialData*, param_1, gPlugin_944000) == 0) {
        return 0;
    }
    return (*RWPLUGINOFFSET(CustomSpecMapPipeMaterialData*, param_1, gPlugin_944000))->Texture;
}

// 0x5f4820
void Func_5f4820(CustomEnvMapPipeMaterialData* param_1, float* param_2) {
    double fVar1 = 0.125; // kept as a double on the x87 stack (no float rounding of the scale)
    *param_2 = (float)(int)param_1->scaleX * fVar1;
    param_2[1] = (float)(int)param_1->scaleY * fVar1;
    param_2[2] = (float)(int)param_1->transScaleX * fVar1;
    param_2[3] = (float)(int)param_1->transScaleY * fVar1;
    param_2[4] = (float)(unsigned char)param_1->shininess * 0.003921568859368563;
    param_2[5] = *(float*)&param_1->Texture; // sic: the Texture pointer's bits, as the stream's float
    return;
}

// 0x5f4fa0 target: ?Delete@?$ObjectPool@UCustomSpecMapPipeMaterialData@@@@QAEXPAUCustomSpecMapPipeMaterialData@@@Z
template void ObjectPool<CustomSpecMapPipeMaterialData>::Delete(CustomSpecMapPipeMaterialData* p);

// 0x5f5290
// returns the slot's pointer (eax is live at every exit in the original)
CustomEnvMapPipeAtomicData* Func_5f5290(RpAtomic* param_1) {
    CustomEnvMapPipeAtomicData** slot = RWPLUGINOFFSET(CustomEnvMapPipeAtomicData*, param_1, gPlugin_943ffc);
    CustomEnvMapPipeAtomicData* p = *slot;
    if (p == 0) {
        p = gEnvAtmPool_5f4->New();
        *slot = p;
        if (p == 0)
            return p;
        // float zeros: the original stores them with fldz/fst (OffsetU, PrevPosY, PrevPosX)
        p->OffsetU = 0.0f;
        p->PrevPosY = 0.0f;
        p->PrevPosX = 0.0f;
    }
    return p;
}


// 0x5f46b0
void Func_5f46b0(RpMaterial* param_1, RwTexture* param_2) {
    CustomSpecMapPipeMaterialData* s = *RWPLUGINOFFSET(CustomSpecMapPipeMaterialData*, param_1, gPlugin_944000);
    if (s != 0) {
        if (param_2 != 0) {
            if (s->Texture != 0) {
                RwTextureDestroy(s->Texture);
                s->Texture = 0;
            }
            s->Texture = param_2;
            param_2->refCount = param_2->refCount + 1;
        }
        if (s->Texture != 0) {
            s->Texture->filterAddressing = (s->Texture->filterAddressing & 0xffff0000) | 0x1102; // low 16 bits only, as the short store
        }
    }
    return;
}

// 0x5f48a0
RwStream* Func_5f48a0(RwStream* param_1, unsigned int param_2, RpMaterial* param_3, int param_4) {
    float local_1c[6];
    CustomEnvMapPipeMaterialData* p = *RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, param_3, param_4);
    CustomEnvMapPipeMaterialData* q;
    if (p)
        q = p;
    else
        q = 0;
    Func_5f4820(q, local_1c);
    RwStreamWrite(param_1, local_1c, param_2);
    return param_1;
}


void* CrtMemcpy_854880(void* dst, const void* src, unsigned int n); // 0x854880
// 0x5f4950
RwStream* Func_5f4950(RwStream* param_1, unsigned int param_2, RpMaterial* param_3) {
    struct {
        float f;
        unsigned int b[6];
    } s;
    CustomSpecMapPipeMaterialData* puVar1 = *RWPLUGINOFFSET(CustomSpecMapPipeMaterialData*, param_3, gPlugin_944000);
    s.f = 0.0f;
    s.b[0] = 0;
    s.b[1] = 0;
    s.b[2] = 0;
    s.b[3] = 0;
    s.b[4] = 0;
    s.b[5] = 0;
    if (puVar1) {
        s.f = puVar1->Specularity;
        if (puVar1->Texture) {
            CrtMemcpy_854880(s.b, &puVar1->Texture->field_10, 0x18); // the texture's name
        }
    }
    RwStreamWrite(param_1, &s, (unsigned int)(param_2));
    return param_1;
}

CustomEnvMapPipeMaterialData* DuplicateEnvMat(CustomEnvMapPipeMaterialData** slot); // 0x5f50e0

// 0x5f29a0
void Func_5f29a0(RpMaterial* param_1, RwTexture* param_2) {
    CustomEnvMapPipeMaterialData* e = DuplicateEnvMat(RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, param_1, gPlugin_943ff8));
    if (e) {
        RwTexture* o = param_2; // the RwTexture
        if (!o && param_1) {
            RwTexture** matfx = *RWPLUGINOFFSET(RwTexture**, param_1, gPluginMatFx_d266ac);
            o = matfx[1];
        }
        e->Texture = o;
        if (o) {
            o->filterAddressing = (o->filterAddressing & 0xffff0000) | 0x1102; // the texture's filter / addressing, low 16 bits
        }
    }
}

// 0x5f3620
void Func_5f3620(RpMaterial* param_1, RwTexture* param_2) {
    CustomEnvMapPipeMaterialData* dst = DuplicateEnvMat(RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, param_1, gPlugin_943ff8));
    if (dst) {
        if (param_2 == 0 && param_1 != 0) {
            RwTexture** matfx = *RWPLUGINOFFSET(RwTexture**, param_1, gPluginMatFx_d266ac);
            param_2 = matfx[1];
        }
        dst->Texture = param_2;
        if (param_2)
            param_2->filterAddressing = (param_2->filterAddressing & 0xffff0000) | 0x1102; // low 16 bits (p[0x28])
    }
}

void Func_5f5ca0();                       // 0x5f5ca0

// 0x5f1850
void Func_5f1850() {
    RwTexture** piVar1;

    piVar1 = gDirtTextures_c8fb38;
    do {
        if (*piVar1 != 0) {
            RwTextureDestroy(*piVar1);
            *piVar1 = 0;
        }
        piVar1 = piVar1 + 1;
    } while (piVar1 < gDirtTextures_c8fb38 + 16);
    Func_5f5ca0();
    return;
}

// 0x5f3b90
unsigned int Func_5f3b90(CustomEnvMapPipeMaterialData* param_1) {
    int i = 0;
    unsigned int uVar2;

    uVar2 = 0xc;
    do {
        if (param_1->dword[i] != gDefaultEnvMat_5f4.dword[i]) {
            return 0;
        }
        uVar2 = uVar2 - 4;
        i = i + 1;
    } while (uVar2 >= 4);
    return 1;
}

extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
CustomEnvMapPipeMaterialData* DuplicateEnvMat(CustomEnvMapPipeMaterialData** slot); // 0x5f50e0

// Field offsets follow the original object layout.
void CrtFree(void* p); // 0x8534bd
// 0x5f2ab0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void Func_5f2ab0(RpMaterial* param_1, float a, float b) {
    CustomEnvMapPipeMaterialData* p = DuplicateEnvMat(RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, param_1, gPlugin_943ff8));
    if (p) {
        int x = (int)(a * 8.0);
        p->transScaleX = x;
        int y = (int)(8.0 * b);
        p->transScaleY = y;
    }
}

// 0x5f3730
void Func_5f3730(RpMaterial* mat, float a, float b) {
    CustomEnvMapPipeMaterialDataBits* p = (CustomEnvMapPipeMaterialDataBits*)DuplicateEnvMat(RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, mat, gPlugin_943ff8));
    if (p) {
        p->transScaleX = (int)(a * 8.0);
        p->transScaleY = (int)(8.0 * b);
    }
}

// 0x5f4fc0 target: ?ScalarDeleting@?$ObjectPool@VCustomEnvMapPipeMaterialData@@@@QAEPAU1@D@Z
template <>
struct PoolFreesScalar<CustomEnvMapPipeMaterialData> {
    enum { value = 1 };
};
template ObjectPool<CustomEnvMapPipeMaterialData>* ObjectPool<CustomEnvMapPipeMaterialData>::ScalarDeleting(char flags);

// 0x5f5020 target: ?ScalarDeleting@?$ObjectPool@UCustomEnvMapPipeAtomicData@@@@QAEPAU1@D@Z
template <>
struct PoolFreesScalar<CustomEnvMapPipeAtomicData> {
    enum { value = 1 };
};
template ObjectPool<CustomEnvMapPipeAtomicData>* ObjectPool<CustomEnvMapPipeAtomicData>::ScalarDeleting(char flags);

// 0x5f5080 target: ?ScalarDeleting@?$ObjectPool@UCustomSpecMapPipeMaterialData@@@@QAEPAU1@D@Z
template <>
struct PoolFreesScalar<CustomSpecMapPipeMaterialData> {
    enum { value = 1 };
};
template ObjectPool<CustomSpecMapPipeMaterialData>* ObjectPool<CustomSpecMapPipeMaterialData>::ScalarDeleting(char flags);

// 0x5f49d0 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_5f49d0@@@@QAE_NH@Z
struct PoolSlot_5f49d0;
template bool ObjectPool<PoolSlot_5f49d0>::IsFreeAt(int i);

// 0x5f4a60 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_5f4a60@@@@QAE_NH@Z
struct PoolSlot_5f4a60;
template bool ObjectPool<PoolSlot_5f4a60>::IsFreeAt(int i);

// 0x5f4af0 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_5f4af0@@@@QAE_NH@Z
struct PoolSlot_5f4af0;
template bool ObjectPool<PoolSlot_5f4af0>::IsFreeAt(int i);

// ---- Drafted functions (26 unstarted functions) ----

// 0x5f1ac0
int* Func_5f1ac0(int* material, int dirtLevel) {
    if (*material != 0) {
        int cmp = ((int (*)(int, const char*))gRwEngineInstance->stringFuncs.vecStrcmp)(*material + 0x10, "vehiclegrunge256");
        if (cmp == 0) {
            RpMaterialSetTexture((RpMaterial *)material, gDirtTextures_c8fb38[dirtLevel]);
        }
    }
    return material;
}

// 0x5f1d00
void __fastcall Func_5f1d00(char* self, int, float shininess) {
    ((unsigned char*)self)[4] = (unsigned char)(shininess * 255.0);
}

void Func_829ee0_4d3(int stride, int size, void* vb, unsigned offset);               // 0x829ee0
int Func_82f280_5f(D3DVERTEXELEMENT9* elems, void* outDecl);                       // 0x82f280
int Func_829d40_5f(int stride, int size, void** outVb, unsigned* outOffset);          // 0x829d40
void Func_7872c0_5f(unsigned char type, void* dst, void* src, int count, int stride); // 0x7872c0
void Func_788cd0_5f(unsigned char type, void* dst, void* src, int count, int stride); // 0x788cd0
int Func_7892d0_5f(void* dst, void* src, int count, int stride);                      // 0x7892d0

// 0x5f1da0
int Func_5f1da0(RpAtomic* atomic, RxD3D9ResEntryHeader* resEntryHeader, int reinstance) {
    RpGeometry* geo = atomic->geometry;
    unsigned int geoFlags = geo->flags;
    RpMorphTarget* morphTarget = geo->morphTarget;
    bool hasTexCoords = (geoFlags & 0x84) != 0;
    unsigned char hasNormals = (unsigned char)((geoFlags >> 4) & 1);
    unsigned char hasPrelit = (unsigned char)((geoFlags >> 3) & 1);
    D3DVERTEXELEMENT9 elems[5];

    if (reinstance == 0) {
        int numVerts = geo->numVertices;
        void** vbPtr = &resEntryHeader->vertexStream[0].vertexBuffer;
        resEntryHeader->totalNumVertex = numVerts;
        if (*vbPtr != 0) {
            Func_829ee0_4d3(resEntryHeader->vertexStream[0].stride, resEntryHeader->vertexStream[0].stride * numVerts, *vbPtr, resEntryHeader->vertexStream[0].offset);
            *vbPtr = 0;
        }
        unsigned short offset = 0xc;
        resEntryHeader->vertexStream[0].offset = 0;
        elems[0].Stream = 0;
        elems[0].Offset = 0;
        elems[0].Type = 2;
        elems[0].Method = 0;
        elems[0].Usage = 0;
        elems[0].UsageIndex = 0;
        int idx = 1;
        resEntryHeader->vertexStream[0].stride = 0xc;
        resEntryHeader->vertexStream[0].geometryFlags = 2; // one dword store in the original (+0x1c: geometryFlags, managed, field_f = 2, 0, 0)
        resEntryHeader->vertexStream[0].managed = 0;
        resEntryHeader->vertexStream[0].field_f = 0;

        if (hasTexCoords) {
            elems[1].Stream = 0;
            elems[1].Offset = 0xc;
            elems[1].Type = 1;
            elems[1].Method = 0;
            elems[1].Usage = 5;
            elems[1].UsageIndex = 0;
            idx = 2;
            offset = 0x14;
            resEntryHeader->vertexStream[0].stride = 0x14;
            resEntryHeader->vertexStream[0].geometryFlags = 0x12;
        }
        if (hasNormals) {
            resEntryHeader->vertexStream[0].stride += 0xc;
            elems[idx].Stream = 0;
            elems[idx].Offset = offset;
            elems[idx].Type = 2;
            elems[idx].Method = 0;
            elems[idx].Usage = 3;
            elems[idx].UsageIndex = 0;
            idx++;
            offset += 0xc;
            resEntryHeader->vertexStream[0].geometryFlags |= 4;
        }
        if (hasPrelit) {
            resEntryHeader->vertexStream[0].stride += 4;
            elems[idx].Stream = 0;
            elems[idx].Offset = offset;
            elems[idx].Type = 4;
            elems[idx].Method = 0;
            elems[idx].Usage = 10;
            elems[idx].UsageIndex = 0;
            idx++;
            resEntryHeader->vertexStream[0].geometryFlags |= 8;
        }
        elems[idx].Stream = 0xff;
        elems[idx].Offset = 0;
        elems[idx].Type = 0x11;
        elems[idx].Method = 0;
        elems[idx].Usage = 0;
        elems[idx].UsageIndex = 0;

        if (!Func_82f280_5f(elems, &resEntryHeader->vertexDeclaration))
            return 0;
        resEntryHeader->vertexStream[0].managed = 1;
        if (!Func_829d40_5f(resEntryHeader->vertexStream[0].stride, resEntryHeader->totalNumVertex * resEntryHeader->vertexStream[0].stride, vbPtr, &resEntryHeader->vertexStream[0].offset))
            return 0;

        int numMeshes = resEntryHeader->numMeshes;
        resEntryHeader->useOffsets = 0;
        if (numMeshes > 0) {
            RxD3D9InstanceData* meshBaseVert = resEntryHeader->instData;
            unsigned baseOffset = resEntryHeader->vertexStream[0].offset / resEntryHeader->vertexStream[0].stride;
            for (int i = 0; i < numMeshes; i++, meshBaseVert++) {
                meshBaseVert->field_14 = (int)baseOffset + meshBaseVert->field_4;
            }
        }
    } else {
        unsigned numElems = 0;
        void* decl = resEntryHeader->vertexDeclaration;
        (*(void(__stdcall**)(void*, D3DVERTEXELEMENT9*, unsigned*))(*(void***)decl + 4))(decl, elems, &numElems);
    }

    char* lockedData = 0;
    unsigned short lockFlags;
    void* vb = resEntryHeader->vertexStream[0].vertexBuffer;
    if (reinstance == 0) {
        lockFlags = 0xfff;
        (*(void(__stdcall**)(void*, unsigned, unsigned, char**, unsigned))(*(void***)vb + 0xb))(
            vb, resEntryHeader->vertexStream[0].offset, resEntryHeader->vertexStream[0].stride * resEntryHeader->totalNumVertex, &lockedData, 0x800);
    } else {
        lockFlags = geo->lockedSinceLastInst;
        if (lockFlags != 0xfff && (lockFlags & resEntryHeader->vertexStream[0].geometryFlags) == 0)
            return 1;
        (*(void(__stdcall**)(void*, unsigned, unsigned, char**, unsigned))(*(void***)vb + 0xb))(
            vb, resEntryHeader->vertexStream[0].offset, resEntryHeader->vertexStream[0].stride * resEntryHeader->totalNumVertex, &lockedData, 0x800);
    }

    if (lockedData != 0) {
        if ((lockFlags & 2) != 0) {
            int i = 0;
            while (elems[i].Usage != 0 || elems[i].UsageIndex != 0) i++;
            Func_7872c0_5f(elems[i].Type, lockedData + elems[i].Offset, morphTarget->verts, resEntryHeader->totalNumVertex, resEntryHeader->vertexStream[elems[i].Stream].stride);
        }
        if (hasTexCoords && (lockFlags & 0x10) != 0) {
            int i = 0;
            while (elems[i].Usage != 5 || elems[i].UsageIndex != 0) i++;
            Func_788cd0_5f(elems[i].Type, lockedData + elems[i].Offset, geo->texCoords[0], resEntryHeader->totalNumVertex, resEntryHeader->vertexStream[elems[i].Stream].stride);
        }
        if (hasNormals && (lockFlags & 4) != 0) {
            int i = 0;
            while (elems[i].Usage != 3 || elems[i].UsageIndex != 0) i++;
            Func_7872c0_5f(elems[i].Type, lockedData + elems[i].Offset, morphTarget->normals, resEntryHeader->totalNumVertex, resEntryHeader->vertexStream[elems[i].Stream].stride);
        }
        if (hasPrelit && (lockFlags & 8) != 0) {
            int i = 0;
            while (elems[i].Usage != 10 || elems[i].UsageIndex != 0) i++;
            char* extraColors = *RWPLUGINOFFSET(char*, geo, gPlugin);
            int numMeshes = resEntryHeader->numMeshes;
            int stride = resEntryHeader->vertexStream[0].stride;
            RxD3D9InstanceData* mesh = resEntryHeader->instData;
            for (int m = 0; m < numMeshes; m++, mesh++) {
                mesh->field_c = Func_7892d0_5f(lockedData + elems[i].Offset + mesh->field_4 * stride, extraColors + mesh->field_4 * 4, mesh->field_18, stride);
            }
        }
        (*(void(__stdcall**)(void*))(*(void***)vb + 0xc))(vb);
    }
    return 1;
}

extern float g_959d64_5f;      // 0x959d64
int Func_78aa50_5f(int);       // 0x78aa50
void Func_78adf0_5f(int, int); // 0x78adf0

// 0x5f2190
void Func_5f2190(RpAtomic* atomic) {
    if ((atomic->geometry->flags & 0x20) != 0) {
        gAmbient_959d58[0] = gAmbientLight->field_18[0];
        gAmbient_959d58[1] = gAmbientLight->field_18[1];
        gAmbient_959d58[2] = gAmbientLight->field_18[2];
        g_959d64_5f = 1.0f;
        int light = Func_78aa50_5f((int)(intptr_t)gDirLight);
        Func_78adf0_5f(light, 1);
        return;
    }
    Func_78adf0_5f(0, 1);
    SetRenderState(0x8b, 0);
}

__declspec(noinline) CustomEnvMapPipeMaterialData* DuplicateEnvMat(CustomEnvMapPipeMaterialData** slot);
// 0x5f2a10
void Func_5f2a10(char* material, float scaleX, float scaleY) {
    CustomEnvMapPipeMaterialData* env = DuplicateEnvMat(RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, material, gPlugin_943ff8));
    if (env != 0) {
        env->scaleX = (signed char)(int)(scaleX * 8.0f);
        env->scaleY = (signed char)(int)(scaleY * 8.0f);
    }
}

// 0x5f2b50
void Func_5f2b50(char* material, float shininess) {
    CustomEnvMapPipeMaterialData* env = DuplicateEnvMat(RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, material, gPlugin_943ff8));
    if (env != 0) {
        env->shininess = (unsigned char)(int)(shininess * 255.0f);
    }
}

// 0x5f2ea0
int Func_5f2ea0(RpAtomic* atomic, RxD3D9ResEntryHeader* resEntryHeader, int reinstance) {
    RpGeometry* geo = atomic->geometry;
    unsigned int geoFlags = geo->flags;
    RpMorphTarget* morphTarget = geo->morphTarget;
    bool hasTexCoords = (geoFlags & 0x84) != 0;
    unsigned char hasNormals = (unsigned char)((geoFlags >> 4) & 1);
    unsigned char hasPrelit = (unsigned char)((geoFlags >> 3) & 1);
    D3DVERTEXELEMENT9 elems[5];

    if (reinstance == 0) {
        int numVerts = geo->numVertices;
        void** vbPtr = &resEntryHeader->vertexStream[0].vertexBuffer;
        resEntryHeader->totalNumVertex = numVerts;
        if (*vbPtr != 0) {
            Func_829ee0_4d3(resEntryHeader->vertexStream[0].stride, resEntryHeader->vertexStream[0].stride * numVerts, *vbPtr, resEntryHeader->vertexStream[0].offset);
            *vbPtr = 0;
        }
        resEntryHeader->vertexStream[0].offset = 0;
        elems[0].Stream = 0;
        elems[0].Offset = 0;
        elems[0].Type = 2;
        elems[0].Method = 0;
        elems[0].Usage = 0;
        elems[0].UsageIndex = 0;
        int idx = 1;
        unsigned short offset = 0xc;
        resEntryHeader->vertexStream[0].stride = 0xc;
        resEntryHeader->vertexStream[0].geometryFlags = 2; // one dword store in the original (+0x1c: geometryFlags, managed, field_f = 2, 0, 0)
        resEntryHeader->vertexStream[0].managed = 0;
        resEntryHeader->vertexStream[0].field_f = 0;

        if (hasTexCoords) {
            elems[1].Stream = 0;
            elems[1].Offset = 0xc;
            elems[1].Type = 1;
            elems[1].Method = 0;
            elems[1].Usage = 5;
            elems[1].UsageIndex = 0;
            idx = 2;
            offset = 0x14;
            resEntryHeader->vertexStream[0].stride = 0x14;
            resEntryHeader->vertexStream[0].geometryFlags = 0x12;
        }
        if (hasNormals) {
            resEntryHeader->vertexStream[0].stride += 0xc;
            elems[idx].Stream = 0;
            elems[idx].Offset = offset;
            elems[idx].Type = 2;
            elems[idx].Method = 0;
            elems[idx].Usage = 3;
            elems[idx].UsageIndex = 0;
            idx++;
            offset += 0xc;
            resEntryHeader->vertexStream[0].geometryFlags |= 4;
        }
        if (hasPrelit) {
            resEntryHeader->vertexStream[0].stride += 0xc;
            elems[idx].Stream = 0;
            elems[idx].Offset = offset;
            elems[idx].Type = 4;
            elems[idx].Method = 0;
            elems[idx].Usage = 10;
            elems[idx].UsageIndex = 0;
            idx++;
            resEntryHeader->vertexStream[0].geometryFlags |= 8;
        }
        elems[idx].Stream = 0xff;
        elems[idx].Offset = 0;
        elems[idx].Type = 0x11;
        elems[idx].Method = 0;
        elems[idx].Usage = 0;
        elems[idx].UsageIndex = 0;

        if (!Func_82f280_5f(elems, &resEntryHeader->vertexDeclaration))
            return 0;
        resEntryHeader->vertexStream[0].managed = 1;
        if (!Func_829d40_5f(resEntryHeader->vertexStream[0].stride, resEntryHeader->totalNumVertex * resEntryHeader->vertexStream[0].stride, vbPtr, &resEntryHeader->vertexStream[0].offset))
            return 0;

        int numMeshes = resEntryHeader->numMeshes;
        resEntryHeader->useOffsets = 0;
        if (numMeshes > 0) {
            RxD3D9InstanceData* meshBaseVert = resEntryHeader->instData;
            unsigned baseOffset = resEntryHeader->vertexStream[0].offset / resEntryHeader->vertexStream[0].stride;
            for (int i = 0; i < numMeshes; i++, meshBaseVert++) {
                meshBaseVert->field_14 = (int)baseOffset + meshBaseVert->field_4;
            }
        }
    } else {
        unsigned numElems = 0;
        void* decl = resEntryHeader->vertexDeclaration;
        (*(void(__stdcall**)(void*, D3DVERTEXELEMENT9*, unsigned*))(*(void***)decl + 4))(decl, elems, &numElems);
    }

    char* lockedData = 0;
    unsigned short lockFlags;
    void* vb = resEntryHeader->vertexStream[0].vertexBuffer;
    if (reinstance == 0) {
        lockFlags = 0xfff;
        (*(void(__stdcall**)(void*, unsigned, unsigned, char**, unsigned))(*(void***)vb + 0xb))(
            vb, resEntryHeader->vertexStream[0].offset, resEntryHeader->vertexStream[0].stride * resEntryHeader->totalNumVertex, &lockedData, 0x800);
    } else {
        lockFlags = geo->lockedSinceLastInst;
        if (lockFlags != 0xfff && (lockFlags & resEntryHeader->vertexStream[0].geometryFlags) == 0)
            return 1;
        (*(void(__stdcall**)(void*, unsigned, unsigned, char**, unsigned))(*(void***)vb + 0xb))(
            vb, resEntryHeader->vertexStream[0].offset, resEntryHeader->vertexStream[0].stride * resEntryHeader->totalNumVertex, &lockedData, 0x800);
    }

    if (lockedData != 0) {
        if ((lockFlags & 2) != 0) {
            int i = 0;
            while (elems[i].Usage != 0 || elems[i].UsageIndex != 0) i++;
            Func_7872c0_5f(elems[i].Type, lockedData + elems[i].Offset, morphTarget->verts, resEntryHeader->totalNumVertex, resEntryHeader->vertexStream[elems[i].Stream].stride);
        }
        if (hasTexCoords && (lockFlags & 0x10) != 0) {
            int i = 0;
            while (elems[i].Usage != 5 || elems[i].UsageIndex != 0) i++;
            Func_788cd0_5f(elems[i].Type, lockedData + elems[i].Offset, geo->texCoords[0], resEntryHeader->totalNumVertex, resEntryHeader->vertexStream[elems[i].Stream].stride);
        }
        if (hasNormals && (lockFlags & 4) != 0) {
            int i = 0;
            while (elems[i].Usage != 3 || elems[i].UsageIndex != 0) i++;
            Func_7872c0_5f(elems[i].Type, lockedData + elems[i].Offset, morphTarget->normals, resEntryHeader->totalNumVertex, resEntryHeader->vertexStream[elems[i].Stream].stride);
        }
        if (hasPrelit && (lockFlags & 8) != 0) {
            int i = 0;
            while (elems[i].Usage != 10 || elems[i].UsageIndex != 0) i++;
            char* prelit = (char*)geo->preLitLum;
            int numMeshes = resEntryHeader->numMeshes;
            int stride = resEntryHeader->vertexStream[0].stride;
            RxD3D9InstanceData* mesh = resEntryHeader->instData;
            for (int m = 0; m < numMeshes; m++, mesh++) {
                mesh->field_c = Func_7892d0_5f(lockedData + elems[i].Offset + mesh->field_4 * stride, prelit + mesh->field_4 * 4, mesh->field_18, stride);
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
void Func_5f3290(RwResEntry* repEntry, void* object, unsigned char type, unsigned flags) {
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
    RxD3D9ResEntryHeader* header = &repEntry->header;
    RxD3D9InstanceData* mesh = header->instData;
    if (header->indexBuffer)
        Func_82ea10((intptr_t)header->indexBuffer);
    Func_82e8e0(header->vertexStream, header->useOffsets);
    Func_82e7c0((intptr_t)header->vertexDeclaration);
    for (int n = header->numMeshes; n > 0; n--, mesh++) {
        RpMaterial* mat = mesh->material;
        CustomEnvMapPipeMaterialData* env = *RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, mat, gPlugin_943ff8);
        unsigned char mflags = *(unsigned char*)&mat->surfaceProps[1]; // sic: the specular slot holds the pipeline's flag word
        Func_830b90(1, 1, 1);
        Func_830b90(2, 1, 1);
        if (mflags & 1) {
            gRwEngineInstance->dOpenDevice.fpRenderStateSet(2, (void*)1);
            g_c8fbd0_5f = (float)(env->scaleX * 0.125);
            g_c8fbe4_5f = (float)(env->scaleY * 0.125);
            g_c8fc0c_5f = 1.0f;
            g_c8fbf8_5f = 1.0f;
            Func_8326c0((int)(intptr_t)env->Texture, 1);
            int f = (int)((float)(env->shininess * 0.003921568859368563) * 254.0);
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
        SetAlpha(mesh->field_c == 0 && mesh->material->color.alpha == 0xff ? 0 : 1);
        if (plain)
            Func_5f6200((CD3D9DrawRecord*)header, (CD3D9DrawRecord*)mesh);
        else {
            if (lighting)
                Func_830d20((intptr_t)mesh->material->surfaceProps, (intptr_t)&mesh->material->color, flags);
            Func_5f6260((CD3D9DrawRecord*)header, (CD3D9DrawRecord*)mesh, (char)flags, mesh->material->texture);
        }
    }
    Func_830b90(1, 1, 1);
    Func_830b90(1, 4, 1);
    Func_830b90(1, 0xb, 1);
    Func_830b90(1, 0x18, 0);
}

__declspec(noinline) CustomEnvMapPipeMaterialData* DuplicateEnvMat(CustomEnvMapPipeMaterialData** slot);
// 0x5f3690
void Func_5f3690(char* material, float scaleX, float scaleY) {
    CustomEnvMapPipeMaterialData* env = DuplicateEnvMat(RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, material, gPlugin_943ff8));
    if (env != 0) {
        env->scaleX = (signed char)(int)(scaleX * 8.0f);
        env->scaleY = (signed char)(int)(scaleY * 8.0f);
    }
}

// 0x5f37d0
void Func_5f37d0(char* material, float shininess) {
    CustomEnvMapPipeMaterialData* env = DuplicateEnvMat(RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, material, gPlugin_943ff8));
    if (env != 0) {
        env->shininess = (unsigned char)(int)(shininess * 255.0f);
    }
}

// 0x5f3bf0
int Func_5f3bf0(RpAtomic* atomic, RxD3D9ResEntryHeader* resEntryHeader, int reinstance) {
    RpGeometry* geo = atomic->geometry;
    unsigned int geoFlags = geo->flags;
    RpMorphTarget* morphTarget = geo->morphTarget;
    bool hasTexCoords1 = (geoFlags & 0x84) != 0;
    unsigned char hasTexCoords2 = (unsigned char)((geoFlags >> 7) & 1);
    unsigned char hasNormals = (unsigned char)((geoFlags >> 4) & 1);
    D3DVERTEXELEMENT9 elems[5];

    if (reinstance == 0) {
        int numVerts = geo->numVertices;
        resEntryHeader->totalNumVertex = numVerts;
        if (resEntryHeader->vertexStream[0].vertexBuffer != 0) {
            Func_829ee0_4d3(resEntryHeader->vertexStream[0].stride, resEntryHeader->vertexStream[0].stride * numVerts, resEntryHeader->vertexStream[0].vertexBuffer, resEntryHeader->vertexStream[0].offset);
            resEntryHeader->vertexStream[0].vertexBuffer = 0;
        }
        unsigned* vbOffsetPtr = &resEntryHeader->vertexStream[0].offset;
        *vbOffsetPtr = 0;
        elems[0].Stream = 0;
        elems[0].Offset = 0;
        elems[0].Type = 2;
        elems[0].Method = 0;
        elems[0].Usage = 0;
        elems[0].UsageIndex = 0;
        int idx = 1;
        unsigned short offset = 0xc;
        resEntryHeader->vertexStream[0].stride = 0xc;
        *(unsigned*)&resEntryHeader->vertexStream[0].geometryFlags = 2; // sic: one 32-bit store over geometryFlags and managed (the three fields would be three stores)

        if (hasTexCoords1) {
            elems[1].Stream = 0;
            elems[1].Offset = 0xc;
            elems[1].Type = 1;
            elems[1].Method = 0;
            elems[1].Usage = 5;
            elems[1].UsageIndex = 0;
            idx = 2;
            offset = 0x14;
            resEntryHeader->vertexStream[0].stride = 0x14;
            resEntryHeader->vertexStream[0].geometryFlags = 0x12;
        }
        if (hasTexCoords2) {
            resEntryHeader->vertexStream[0].stride += 8;
            elems[idx].Stream = 0;
            elems[idx].Offset = offset;
            elems[idx].Type = 1;
            elems[idx].Method = 0;
            elems[idx].Usage = 5;
            elems[idx].UsageIndex = 1;
            idx++;
            offset += 8;
            resEntryHeader->vertexStream[0].geometryFlags |= 0x20;
        }
        if (hasNormals) {
            resEntryHeader->vertexStream[0].stride += 0xc;
            elems[idx].Stream = 0;
            elems[idx].Offset = offset;
            elems[idx].Type = 2;
            elems[idx].Method = 0;
            elems[idx].Usage = 3;
            elems[idx].UsageIndex = 0;
            idx++;
            resEntryHeader->vertexStream[0].geometryFlags |= 4;
        }
        elems[idx].Stream = 0xff;
        elems[idx].Offset = 0;
        elems[idx].Type = 0x11;
        elems[idx].Method = 0;
        elems[idx].Usage = 0;
        elems[idx].UsageIndex = 0;

        if (!Func_82f280_5f(elems, &resEntryHeader->vertexDeclaration))
            return 0;
        resEntryHeader->vertexStream[0].managed = 1;
        if (!Func_829d40_5f(resEntryHeader->vertexStream[0].stride, resEntryHeader->totalNumVertex * resEntryHeader->vertexStream[0].stride, &resEntryHeader->vertexStream[0].vertexBuffer, vbOffsetPtr))
            return 0;

        int numMeshes = resEntryHeader->numMeshes;
        resEntryHeader->useOffsets = 0;
        if (numMeshes > 0) {
            RxD3D9InstanceData* meshBaseVert = resEntryHeader->instData;
            unsigned baseOffset = *vbOffsetPtr / resEntryHeader->vertexStream[0].stride;
            for (int i = 0; i < numMeshes; i++, meshBaseVert++) {
                meshBaseVert->field_14 = (int)baseOffset + meshBaseVert->field_4;
            }
        }
    } else {
        unsigned numElems = 0;
        void* decl = resEntryHeader->vertexDeclaration;
        (*(void(__stdcall**)(void*, D3DVERTEXELEMENT9*, unsigned*))(*(void***)decl + 4))(decl, elems, &numElems);
    }

    void* vb = resEntryHeader->vertexStream[0].vertexBuffer;
    char* lockedData = 0;
    unsigned short lockFlags;
    if (reinstance == 0) {
        lockFlags = 0xfff;
        (*(void(__stdcall**)(void*, unsigned, unsigned, char**, unsigned))(*(void***)vb + 0xb))(
            vb, resEntryHeader->vertexStream[0].offset, resEntryHeader->vertexStream[0].stride * resEntryHeader->totalNumVertex, &lockedData, 0x800);
    } else {
        lockFlags = geo->lockedSinceLastInst;
        if (lockFlags != 0xfff && (lockFlags & resEntryHeader->vertexStream[0].geometryFlags) == 0)
            return 1;
        (*(void(__stdcall**)(void*, unsigned, unsigned, char**, unsigned))(*(void***)vb + 0xb))(
            vb, resEntryHeader->vertexStream[0].offset, resEntryHeader->vertexStream[0].stride * resEntryHeader->totalNumVertex, &lockedData, 0x800);
    }

    if (lockedData != 0) {
        if ((lockFlags & 2) != 0) {
            int i = 0;
            while (elems[i].Usage != 0 || elems[i].UsageIndex != 0) i++;
            Func_7872c0_5f(elems[i].Type, lockedData + elems[i].Offset, morphTarget->verts, resEntryHeader->totalNumVertex, resEntryHeader->vertexStream[elems[i].Stream].stride);
        }
        if (hasTexCoords1 && (lockFlags & 0x10) != 0) {
            int i = 0;
            while (elems[i].Usage != 5 || elems[i].UsageIndex != 0) i++;
            Func_788cd0_5f(elems[i].Type, lockedData + elems[i].Offset, geo->texCoords[0], resEntryHeader->totalNumVertex, resEntryHeader->vertexStream[elems[i].Stream].stride);
        }
        if (hasTexCoords2 && (lockFlags & 0x20) != 0) {
            int i = 0;
            while (elems[i].Usage != 5 || elems[i].UsageIndex != 1) i++;
            Func_788cd0_5f(elems[i].Type, lockedData + elems[i].Offset, geo->texCoords[1], resEntryHeader->totalNumVertex, resEntryHeader->vertexStream[elems[i].Stream].stride);
        }
        if (hasNormals && (lockFlags & 4) != 0) {
            int i = 0;
            while (elems[i].Usage != 3 || elems[i].UsageIndex != 0) i++;
            Func_7872c0_5f(elems[i].Type, lockedData + elems[i].Offset, morphTarget->normals, resEntryHeader->totalNumVertex, resEntryHeader->vertexStream[elems[i].Stream].stride);
        }
        (*(void(__stdcall**)(void*))(*(void***)vb + 0xc))(vb);
    }
    return 1;
}

void CrtFree(void* p);     // 0x8534bd

// 0x5f5ca0
void Func_5f5ca0() {
    CustomEnvMapPipeMaterialDataPool* pool = gEnvMatPool_5f4;
    if (pool != 0) {
        if (pool->size > 0) {
            if (pool->ownsArrays) {
                CrtFree(pool->objects);
                CrtFree(pool->flags);
            }
            pool->objects = 0;
            pool->flags = 0;
            pool->size = 0;
            pool->firstFree = 0;
        }
        CrtFree(pool);
    }
    gEnvMatPool_5f4 = 0;

    CustomEnvMapPipeAtomicDataPool* atmPool = gEnvAtmPool_5f4;
    if (atmPool != 0) {
        if (atmPool->size > 0) {
            if (atmPool->ownsArrays) {
                CrtFree(atmPool->objects);
                CrtFree(atmPool->flags);
            }
            atmPool->objects = 0;
            atmPool->flags = 0;
            atmPool->size = 0;
            atmPool->firstFree = 0;
        }
        CrtFree(atmPool);
    }
    gEnvAtmPool_5f4 = 0;

    CustomSpecMapPipeMaterialDataPool* specPool = g_c8fc90_5f;
    if (specPool != 0) {
        if (specPool->size > 0) {
            if (specPool->ownsArrays) {
                CrtFree(specPool->objects);
                CrtFree(specPool->flags);
            }
            specPool->objects = 0;
            specPool->flags = 0;
            specPool->size = 0;
            specPool->firstFree = 0;
        }
        CrtFree(specPool);
    }
    g_c8fc90_5f = 0;

    if (gPipeVehicle_c8fc84 != 0) {
        Func_83a070(gPipeVehicle_c8fc84);
        gPipeVehicle_c8fc84 = 0;
    }
}

// 0x5f5e70
void Func_5f5e70(char* material, float scaleX, float scaleY) {
    CustomEnvMapPipeMaterialData** slot = RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, material, gPlugin_943ff8);
    CustomEnvMapPipeMaterialData* env = *slot;
    if (env == &gDefaultEnvMat_5f4) {
        env = gEnvMatPool_5f4->New();
        *slot = env;
        if (!env)
            return;
        env->dword[0] = gDefaultEnvMat_5f4.dword[0];
        env->dword[1] = gDefaultEnvMat_5f4.dword[1];
        env->dword[2] = gDefaultEnvMat_5f4.dword[2];
    }
    if (env != 0) {
        env->scaleX = (signed char)(int)(scaleX * 8.0f);
        env->scaleY = (signed char)(int)(scaleY * 8.0f);
    }
}

// 0x5f5ee0
void Func_5f5ee0(char* material, float transX, float transY) {
    CustomEnvMapPipeMaterialData** slot = RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, material, gPlugin_943ff8);
    CustomEnvMapPipeMaterialData* env = *slot;
    if (env == &gDefaultEnvMat_5f4) {
        env = gEnvMatPool_5f4->New();
        *slot = env;
        if (!env)
            return;
        env->dword[0] = gDefaultEnvMat_5f4.dword[0];
        env->dword[1] = gDefaultEnvMat_5f4.dword[1];
        env->dword[2] = gDefaultEnvMat_5f4.dword[2];
    }
    if (env != 0) {
        env->transScaleX = (signed char)(int)(transX * 8.0f);
        env->transScaleY = (signed char)(int)(transY * 8.0f);
    }
}

// 0x5f5f50
void Func_5f5f50(char* material, float shininess) {
    CustomEnvMapPipeMaterialData** slot = RWPLUGINOFFSET(CustomEnvMapPipeMaterialData*, material, gPlugin_943ff8);
    CustomEnvMapPipeMaterialData* env = *slot;
    if (env == &gDefaultEnvMat_5f4) {
        env = gEnvMatPool_5f4->New();
        *slot = env;
        if (!env)
            return;
        env->dword[0] = gDefaultEnvMat_5f4.dword[0];
        env->dword[1] = gDefaultEnvMat_5f4.dword[1];
        env->dword[2] = gDefaultEnvMat_5f4.dword[2];
    }
    if (env != 0) {
        env->shininess = (unsigned char)(int)(shininess * 255.0f);
    }
}


// 0x5f6800
void Func_5f6800(RpAtomic* atomic, int data, int val) {
    g_c8fd20 = (void*)(intptr_t)val;
    RpGeometryForAllMaterials((RpGeometry *)((intptr_t)(atomic)->geometry), (RpMaterialCallBack)((intptr_t)Func_5f67d0), (void *)((intptr_t)&data));
}

extern char g_bfce94_5f[]; // 0xbfce94
extern char g_bfcdb8_5f;   // 0xbfcdb8
extern char g_bfcedc_5f[]; // 0xbfcedc

// 0x5f7210
int Func_5f7210(CPlantLocTri* obj) {
    float radius = obj->m_radius;
    if (gCamera.IsSphereVisibleM((CVector*)&obj->field_0[9], radius, g_bfce94_5f) != 0)
        return 1;
    if (g_bfcdb8_5f != 0 && gCamera.IsSphereVisibleM((CVector*)&obj->field_0[9], radius, g_bfcedc_5f) != 0)
        return 1;
    return 0;
}

// 0x5f7330
void Func_5f7330(CPlantColEntEntry** srcList, CPlantColEntEntry** dstList, CPlantColEntEntry* node) {
    // moves the entry from the head-linked list *srcList to the head of *dstList
    CPlantColEntEntry* prev = node->m_prev;
    if (prev == 0) {
        CPlantColEntEntry* next = node->m_next;
        *srcList = next;
        if (next != 0)
            next->m_prev = 0;
    } else if (node->m_next == 0) {
        prev->m_next = 0;
    } else {
        node->m_next->m_prev = prev;
        node->m_prev->m_next = node->m_next;
    }
    node->m_next = *dstList;
    node->m_prev = 0;
    *dstList = node;
    if (node->m_next != 0)
        node->m_next->m_prev = node;
}

void RemoveTxdSlot(int);      // 0x766310

// 0x5f76c0
void Func_5f76c0() {
    CPlantColEntEntry* node = g_c908ec_5f;
    while (node != 0) {
        CPlantColEntEntry* next = node->m_next;
        node->ReleaseEntry();
        node = next;
    }
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            RpAtomic* atomic = (RpAtomic*)gGrassAtomics0_c90940[j * 4 + i];
            if (atomic != 0) {
                RwFrame* frame = atomic->parent;
                if (frame != 0) {
                    RpAtomicSetFrame(atomic, 0);
                    RwFrameDestroy(frame);
                }
                RpAtomicDestroy((RpAtomic*)gGrassAtomics0_c90940[j * 4 + i]);
                gGrassAtomics0_c90940[j * 4 + i] = 0;
            }
        }
    }
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if ((int)(intptr_t)gGrassTex_c908f0[j * 4 + i] != 0) {
                RwTextureDestroy((RwTexture *)(gGrassTex_c908f0[j * 4 + i]));
                gGrassTex_c908f0[j * 4 + i] = 0;
            }
        }
    }
    int slot = FindTxdSlot("grass_pc");
    if (slot != -1) {
        RemoveTxdSlot(slot);
    }
}

// 0x5f7cc0
CPlantColEntEntry* Func_5f7cc0(CEntity* id, char searchActive) {
    if (searchActive != 0) {
        for (CPlantColEntEntry* active = g_c908ec_5f; active != 0; active = active->m_next) {
            if ((int)(intptr_t)active->m_entity == (intptr_t)id)
                return active;
        }
    }
    CPlantColEntEntry* freeHead = g_c908e8_5f;
    // the id is passed to CPlantColEntEntry::AddEntry as the entity pointer (same bits)
    if (freeHead != 0 && freeHead->AddEntry(id) != 0)
        return freeHead;
    return 0;
}


void __fastcall Func_5f7610_node(CPlantColEntEntry* r); // 0x5f7610 (alias: keeps the call, which is not inlined in the original)

// 0x5f7d10
void Func_5f7d10(CEntity* e) {
    for (CPlantColEntEntry* r = g_c908ec_5f; r != 0; r = r->m_next) {
        if (r->m_entity == e) {
            Func_5f7610_node(r);
            return;
        }
    }
}

extern float g_8a24c8_5f;                      // 0x8a24c8

// 0x5f8bc0
int Func_5f8bc0(CPlantColEntEntry* param_1, CVector* param_2, int param_3) {
    CEntity* entity = param_1->m_entity;
    CColData* colModel = entity->GetColModel()->m_pColData;
    if (colModel != 0) {
        if ((int)(short)colModel->m_nNumTriangles == (unsigned int)param_1->m_numTris) {
            int maxIdx = param_1->m_numTris - 1;
            Func_5f7d40(param_1, param_2, param_3, 0, maxIdx);
            if ((colModel->field_7 & 2) == 0) {
                Func_5f86e0(param_1, param_2, param_3, 0, maxIdx);
            } else {
                int count = colModel->GetNumFaceGroups();
                if (count > 0) {
                    int k = 0;
                    do {
                        CColFaceGroup* box = colModel->GetFaceGroup(k);
                        CVector boxData[2];
                        boxData[0] = box->m_min;
                        boxData[1] = box->m_max;
                        if (entity->m_matrix == 0) {
                            entity->AllocateMatrix();
                            entity->m_placement.UpdateMatrix(entity->m_matrix);
                        }
                        CVector vec2[2]; // the two transformed corners (vecA, vecB)
                        CSphere sphere;
                        CBox boxOut;
                        TransformPoints(vec2, 2, entity->m_matrix, boxData);
                        boxOut.Set(vec2[0], vec2[1]);
                        boxOut.Recalc();
                        sphere.Set(g_8a24c8_5f, *param_2);
                        if (TestSphereBox(&sphere, &boxOut) != 0) {
                            Func_5f86e0(param_1, param_2, param_3, (int)box->m_nFirstTriangle, (int)box->m_nLastTriangle);
                        }
                        k++;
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


// 0x5f8fb0
int Func_5f8fb0(const char* filename) {
    int clump = 0;
    SetLastError(0);
    int stream = (int)(intptr_t)(RwStreamOpen((RwStreamType)2, (RwStreamAccessType)1, filename));
    if (stream != 0) {
        if (RwStreamFindChunk((RwStream *)((void*)(intptr_t)stream), 0x10, 0, 0) != 0) {
            clump = (int)(intptr_t)(RpClumpStreamRead((RwStream *)(intptr_t)stream));
        }
    }
    RwStreamClose((RwStream *)(intptr_t)stream, 0);
    return clump;
}


// 0x5f9060 target: ?Func_5f9060@@YAXXZ
// ABI (not expressible): atomic in ecx, one stack argument, plain `ret` (caller pops): a custom convention
// (neither thiscall, cdecl nor fastcall). Dead: no call and no data reference in the exe.
// Naked, so the plain `ret` is ours (sic).
void __declspec(naked) Func_5f9060() {
    __asm {
        push ebp
        mov ebp, esp
        mov edx, [ecx+0x18]
        lea eax, [ebp+8]
        push eax
        push offset Func_5f9030
        push edx
        call RpGeometryForAllMaterials
        add esp, 0xc
        pop ebp
        ret
    }
}

// 0x5f9170
// original takes geo in esi (static in an unseen caller's unit), color on the stack
int Func_5f9170(RpGeometry* geo, unsigned int color) {
    if ((geo->flags & 8) != 0) {
        RpGeometryLock(geo, 0xfff);
        unsigned int* prelit = (unsigned int*)geo->preLitLum;
        if (prelit != 0) {
            int count = geo->numVertices;
            for (int i = 0; i < count; i++) {
                prelit[i] = color;
            }
        }
        RpGeometryUnlock(geo);
        return 1;
    }
    return 0;
}

extern int g_cc5dcc_5f;              // 0xcc5dcc

// 0x5f9330
CPlantSurfProp* Func_5f9330(unsigned short index, char reset) {
    if (reset != 0) {
        g_cc5dcc_5f = 0;
    } else {
        if ((unsigned int)g_cc5dcc_5f < 0x39) {
            CPlantSurfProp* slot = &g_cc4230_5f[g_cc5dcc_5f]; // record count * 0x7c bytes into the table
            g_cc5dcc_5f++;
            gPlantSurfBySurface[index] = slot;
            return slot;
        }
    }
    return 0;
}
