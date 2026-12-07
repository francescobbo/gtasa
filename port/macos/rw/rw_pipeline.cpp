// macOS port: layer 3 of the rendering plan (README.md, "Rendering"): RW's D3D9 atomic pipeline on the port's
// D3D9 device. The game builds its pipelines (src/render/unit_5f1820.cpp: 0x5f24d0, 0x5f3560, 0x5f5af0) from RW's
// all-in-one node 0x78cad0 and replaces its callbacks; librw renders an atomic by calling its pipeline's
// impl.render, which here runs that node (0x78bde0) with the node's callbacks: instance (vertex and index buffers),
// reinstance, lighting and render. The defaults are RW's (0x78c0b0, 0x78ca60, 0x78bbf0, 0x78b5e0).
//
// Each function keeps RW's address in a comment; the asm is the reference (RW 3.6's D3D9 driver, linked into the
// exe). Resource entries are not in RW's budgeted cache (0x83c700): the port keeps each one until its owner
// goes or it is replaced (RwResourcesUseResEntry, the LRU move, is a no-op).
#include <windows.h>
#include <d3d9.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <algorithm>
#include <vector>
#include "rw_api.h"
#include "RwGlobals.h"
#include "RpAtomic.h"
#include "RpGeometry.h"
#include "RpMaterial.h"
#include "RpLight.h"
#include "RwTexture.h"
#include "RwResEntry.h"
#include "RxPipeline.h"
#include "../d3d/d3d9consts.h"
#ifdef RW_GL3
#include "src/gl/rwgl3.h"
#endif

// ---- the driver (rw_internals.cpp) and the game's units ----
D3DCAPS9* Func_82f570();                                                                  // 0x82f570: device caps
int Func_829d40_5f(int stride, int size, IDirect3DVertexBuffer9** outVb, unsigned* outOffset);  // 0x829d40
void Func_829ee0_4d3(int stride, int size, void* vb, unsigned offset);                    // 0x829ee0
int Func_82a240(unsigned size, IDirect3DVertexBuffer9** out);                             // 0x82a240
void Func_82a320_4d3(void* vb);                                                           // 0x82a320
int Func_82f280_5f(D3DVERTEXELEMENT9* elems, void* outDecl);                              // 0x82f280
int Func_82ed70(const void* matrix);                                                      // 0x82ed70
void Func_82ea10(void* indices);                                                          // 0x82ea10
void Func_82e8e0(void* streams, int useOffsets);                                          // 0x82e8e0
void Func_82e7c0(void* decl);                                                             // 0x82e7c0
void Func_82e800(int shader);                                                             // 0x82e800
void Func_82e840(int shader);                                                             // 0x82e840
int Func_82eb70(int type, int baseVertex, int minIndex, int numVertices, int startIndex, int primCount);  // 0x82eb70
int Func_82ebb0(int type, int startVertex, int primCount);                                // 0x82ebb0
void Func_82eeb0(int index, void* light);                                                 // 0x82eeb0
void Func_82f0b0(int index, int enable);                                                  // 0x82f0b0
void SetRenderState(int state, unsigned value);                                           // 0x830b20
void GetRenderState_830b70(int state, int* value);                                        // 0x830b70
void Func_830b90(int stage, int type, int value);                                         // 0x830b90
int Func_830d20(void* surfaceProps, void* colour, int flags);                             // 0x830d20
void Func_8326c0(RwTexture* tex, int stage);                                              // 0x8326c0
void SetAlpha(int on);                                                                    // 0x8328f0
int Func_8329e0();                                                                        // 0x8329e0
bool Func_4d3d10(int n, void** out);  // 0x4d3d10: index buffer from the game's pool (src/Models/unit_4d3c7e.cpp)
void Func_4d3d30(RwResEntry* res);    // 0x4d3d30: the entries' destroy notify (the same unit)
extern float gAmbient_959d58[3];      // 0x959d58: ambient colour for 0x830d20 (src/render/unit_5f1820.cpp)
extern float g_959d64_5f;             // 0x959d64: its alpha

// ---- resource entries (RwResEntry, RW 3.6 rwplcore.h: link, size, owner +0xc, ownerRef +0x10, destroyNotify
// +0x14; the game's header declares owner only). The port keeps ownerRef and destroyNotify in front. ----
struct PortResEntry {
    RwResEntry** ownerRef;
    void (*destroyNotify)(RwResEntry*);
    RwResEntry e;
};
static PortResEntry* Port(RwResEntry* e) { return (PortResEntry*)((char*)e - offsetof(PortResEntry, e)); }
// the bytes of an entry with numMeshes instance records (the header holds the first)
static size_t ResEntrySize(int numMeshes) {
    return offsetof(RwResEntry, header) + offsetof(RxD3D9ResEntryHeader, instData) +
           numMeshes * sizeof(RxD3D9InstanceData);
}
// 0x83c700 RwResourcesAllocateResEntry (owner, ownerRef, size of the data after the base, destroyNotify)
static RwResEntry* AllocResEntry(void* owner, RwResEntry** ownerRef, size_t size, void (*destroy)(RwResEntry*)) {
    PortResEntry* p = (PortResEntry*)calloc(1, offsetof(PortResEntry, e) + size);
    if (!p) return nullptr;
    p->ownerRef = ownerRef;
    p->destroyNotify = destroy;
    p->e.owner = (RwObject*)owner;
    if (ownerRef) *ownerRef = &p->e;
    return &p->e;
}
// 0x83c610 RwResourcesFreeResEntry
static void FreeResEntry(RwResEntry* e) {
    PortResEntry* p = Port(e);
    if (p->destroyNotify) p->destroyNotify(e);
    if (p->ownerRef) *p->ownerRef = nullptr;
    free(p);
}

// The repEntry fields (RpGeometry +0x58, RpAtomic +0x14) and the D3D9 usage flags (plugin 0xd1e230) as port
// plugins: librw has neither. An owner's entry goes with it.
struct PortGeometryRes {
    RwResEntry* repEntry;
    uint32_t usageFlags;  // rpD3D9GEOMETRYUSAGE_*: the lock flags whose data goes in a dynamic stream
};
struct PortAtomicRes {
    RwResEntry* repEntry;
};
static int32_t gGeometryResOffset = -1, gAtomicResOffset = -1, gLightExtOffset = -1;
static PortGeometryRes& GeometryRes(void* g) { return *(PortGeometryRes*)((char*)g + gGeometryResOffset); }
static PortAtomicRes& AtomicRes(void* a) { return *(PortAtomicRes*)((char*)a + gAtomicResOffset); }
// RxD3D9InstanceData fields by offset (include/RxD3D9ResEntryHeader.h), RW's names: field_0 numIndex, field_4
// minVert, field_c vertexAlpha, field_10 vertexShader, field_14 baseIndex, field_18 numVertices, field_1c
// startIndex, field_20 numPrimitives; RxD3D9VertexStream field_f dynamicLock
enum { kMaxDeclLength = 64 };  // MAXD3DDECLLENGTH

static void* ResZero(void* object, int32_t offset, int32_t size) {
    memset((char*)object + offset, 0, size);
    return object;
}
static void* ResFree(void* object, int32_t offset, int32_t) {
    RwResEntry** ref = (RwResEntry**)((char*)object + offset);
    if (*ref) FreeResEntry(*ref);
    return object;
}
static void* ResCopyNone(void* dst, void*, int32_t offset, int32_t size) {  // a copy instances its own
    memset((char*)dst + offset, 0, size);
    return dst;
}

// 0x78d0b0 / 0x78d0d0: RpD3D9GeometrySetUsageFlags / GetUsageFlags
void RpGeometryLockUnlock_5f(void* geo, int flags) { GeometryRes(geo).usageFlags = flags; }
static uint32_t GeometryUsageFlags(void* geo) { return GeometryRes(geo).usageFlags; }

// ---- geometries with a dynamic stream (0xd1e068): RW re-instances them after a device reset ----
static std::vector<RpGeometry*> gDynamicGeometries;
// 0x783160
static void AddDynamicGeometry(RpGeometry* g) {
    if (std::find(gDynamicGeometries.begin(), gDynamicGeometries.end(), g) == gDynamicGeometries.end())
        gDynamicGeometries.push_back(g);
}
// 0x7831d0
void Func_7831d0_4d3(RpGeometry* g) {
    auto it = std::find(gDynamicGeometries.begin(), gDynamicGeometries.end(), g);
    if (it != gDynamicGeometries.end()) gDynamicGeometries.erase(it);
}

// ---- vertex data into a locked stream (0x7872c0 positions/normals, 0x788cd0 texcoords, 0x7892d0 colours) ----
// 0x7872c0: RwV3d to a declaration type. The original handles every D3DDECLTYPE (jump table 0x787964); the
// port's instance callbacks use FLOAT3 and DEC3N.
void Func_7872c0_5f(unsigned char type, void* dst, void* src, int count, int stride) {
    const float* s = (const float*)src;
    char* d = (char*)dst;
    switch (type) {
    case D3DDECLTYPE_FLOAT3:
        for (int i = 0; i < count; i++, s += 3, d += stride) memcpy(d, s, 12);
        return;
    case D3DDECLTYPE_DEC3N:  // three 10-bit signed fields, x lowest, scaled by 511 (0x8c09ec)
        for (int i = 0; i < count; i++, s += 3, d += stride) {
            int x = (int)lrintf(s[0] * 511.0f), y = (int)lrintf(s[1] * 511.0f), z = (int)lrintf(s[2] * 511.0f);
            *(uint32_t*)d = ((((uint32_t)z & 0x3ff) << 10 | ((uint32_t)y & 0x3ff)) << 10) | ((uint32_t)x & 0x3ff);
        }
        return;
    default:
        GTA_PORT_TODO("rw: a vector declaration type other than FLOAT3 / DEC3N (0x7872c0)");
    }
}
// 0x788cd0: RwTexCoords to a declaration type (the same table shape)
void Func_788cd0_5f(unsigned char type, void* dst, void* src, int count, int stride) {
    const float* s = (const float*)src;
    char* d = (char*)dst;
    if (type != D3DDECLTYPE_FLOAT2) GTA_PORT_TODO("rw: a texcoord declaration type other than FLOAT2 (0x788cd0)");
    for (int i = 0; i < count; i++, s += 2, d += stride) memcpy(d, s, 8);
}
// 0x7892d0: RwRGBA to D3DCOLOR; returns whether any alpha is not 0xff
int Func_7892d0_5f(void* dst, void* src, int count, int stride) {
    const uint8_t* s = (const uint8_t*)src;
    char* d = (char*)dst;
    uint8_t alpha = 0xff;
    for (int i = 0; i < count; i++, s += 4, d += stride) {
        *(uint32_t*)d = (uint32_t)s[3] << 24 | (uint32_t)s[0] << 16 | (uint32_t)s[1] << 8 | s[2];
        alpha &= s[3];
    }
    return alpha != 0xff;
}

// ---- lights (0x78a3b0..0x78aef7): each RpLight gets a D3D light index (plugin 0x505: index, attenuation);
// the lights of an atomic are collected, then enabled and the last atomic's others disabled ----
struct PortLightExt {
    int32_t index;           // -1: none yet
    float attenuation[3];    // constant, linear, quadratic: 1, 0, 5 (0x78a3b0)
};
static PortLightExt& LightExt(void* l) { return *(PortLightExt*)((char*)l + gLightExtOffset); }
static std::vector<int> gFreeLightIndices;  // 0xd1e20c, count 0xd1e200
static int gNextLightIndex;                 // 0xd1e208
static std::vector<int> gLightsNow, gLightsBefore;  // 0xd1e210 / 0xd1e214, 0xd1e21c / 0xd1e220
static int gMaxLights;                      // 0xd1e1fc: caps MaxActiveLights, 0 = no limit
static void* LightCtor(void* l, int32_t, int32_t) {  // 0x78a3b0
    PortLightExt& e = LightExt(l);
    e.index = -1;
    e.attenuation[0] = 1.0f;
    e.attenuation[1] = 0.0f;
    e.attenuation[2] = 5.0f;
    return l;
}
static void* LightDtor(void* l, int32_t, int32_t) {  // 0x78a3e0: the index is free again; the last one frees all
    PortLightExt& e = LightExt(l);
    if (e.index >= 0) {
        if ((int)gFreeLightIndices.size() >= gNextLightIndex - 1) {
            gFreeLightIndices.clear();
            gNextLightIndex = 0;
        } else {
            gFreeLightIndices.push_back(e.index);
        }
    }
    return l;
}
static void* LightCopy(void* dst, void* src, int32_t, int32_t) {  // 0x78a4d0: all four words, the index too (sic)
    LightExt(dst) = LightExt(src);
    return dst;
}
static int LightIndex(PortLightExt& e) {
    if (e.index < 0) {
        if (!gFreeLightIndices.empty()) {
            e.index = gFreeLightIndices.back();
            gFreeLightIndices.pop_back();
        } else {
            e.index = gNextLightIndex++;
        }
    }
    return e.index;
}
static rw::Light* L(RpLight* l) { return (rw::Light*)l; }
// 0x78aa50: a directional light (template 0xd1e190: specular and ambient black, direction = the frame's at)
int Func_78aa50_5f(RpLight* light) {
    PortLightExt& e = LightExt(light);
    int index = LightIndex(e);
    D3DLIGHT9 d = {};
    d.Type = D3DLIGHT_DIRECTIONAL;
    d.Diffuse = {L(light)->color.red, L(light)->color.green, L(light)->color.blue, 1.0f};
    d.Specular.a = d.Ambient.a = 1.0f;
    rw::Matrix* ltm = L(light)->getFrame()->getLTM();
    d.Direction = {ltm->at.x, ltm->at.y, ltm->at.z};
    Func_82eeb0(index, &d);
    gLightsNow.push_back(index);
    return 1;
}
// 0x78ab80: a point (0x80), spot (0x81) or soft spot (0x82) light (template 0xd1e128, falloff 1); 0 for another
// type or a zero radius
static int SetLocalLight(rw::Light* light) {
    PortLightExt& e = LightExt(light);
    int index = LightIndex(e);
    D3DLIGHT9 d = {};
    d.Diffuse = {light->color.red, light->color.green, light->color.blue, 1.0f};
    d.Specular.a = d.Ambient.a = 1.0f;
    d.Falloff = 1.0f;
    rw::Matrix* ltm = light->getFrame()->getLTM();
    d.Position = {ltm->pos.x, ltm->pos.y, ltm->pos.z};
    float radius = light->radius;
    d.Range = radius;
    if (radius == 0.0f) return 0;
    d.Attenuation0 = e.attenuation[0];
    d.Attenuation1 = e.attenuation[1] / radius;
    d.Attenuation2 = e.attenuation[2] / (radius * radius);
    switch (light->getType()) {
    case rw::Light::POINT:
        d.Type = D3DLIGHT_POINT;
        break;
    case rw::Light::SPOT: {
        d.Type = D3DLIGHT_SPOT;
        d.Direction = {ltm->at.x, ltm->at.y, ltm->at.z};
        float cone = 2.0f * light->getAngle();  // 0x7862d0: acos(-minusCosAngle)
        d.Theta = cone < 3.1415927f ? cone : cone - 0.001f;
        d.Phi = cone;
        break;
    }
    case rw::Light::SOFTSPOT:
        d.Type = D3DLIGHT_SPOT;
        d.Direction = {ltm->at.x, ltm->at.y, ltm->at.z};
        d.Theta = 0.0f;
        d.Phi = 2.0f * light->getAngle();
        break;
    default:
        return 0;
    }
    Func_82eeb0(index, &d);
    gLightsNow.push_back(index);
    return 1;
}
// 0x78adf0: with lights, enables the collected ones (at most the device's), disables the last call's others,
// and turns D3D lighting on; without, turns it off
void Func_78adf0_5f(int anyLight, int) {
    if (!anyLight) {
        SetRenderState(D3DRS_LIGHTING, 0);
        return;
    }
    if (gMaxLights > 0 && (int)gLightsNow.size() > gMaxLights) gLightsNow.resize(gMaxLights);
    for (int index : gLightsBefore)
        if (std::find(gLightsNow.begin(), gLightsNow.end(), index) == gLightsNow.end()) Func_82f0b0(index, 0);
    if (!gLightsNow.empty()) {
        for (int index : gLightsNow) Func_82f0b0(index, 1);
        std::swap(gLightsNow, gLightsBefore);
    } else {
        gLightsBefore.clear();
    }
    gLightsNow.clear();
    SetRenderState(D3DRS_LIGHTING, 1);
}

// ---- the all-in-one node: private data {instance, reinstance, lighting, render} (node +0x14 in RW) ----
typedef int (*InstanceCB)(void* object, RxD3D9ResEntryHeader* header, int reinstance);
typedef int (*ReinstanceCB)(void* object, RwResEntry* entry, InstanceCB instance);
typedef void (*LightingCB)(void* object);
typedef void (*RenderCB)(RwResEntry* entry, void* object, unsigned char type, unsigned flags);
struct PortNodeData {
    InstanceCB instance;
    ReinstanceCB reinstance;
    LightingCB lighting;
    RenderCB render;
};
struct PortPipeline : RxPipeline {
    int hasNode;
    PortNodeData node;
};
// 0x94dc88: the node definition; the game reads its name (the first word) to find the node
struct PortNodeDefinition {
    const char* name;
};
static PortNodeDefinition gAllInOneDefinition = {"nodeD3D9AtomicAllInOne.csl"};
void* Func_78cad0() { return &gAllInOneDefinition; }  // 0x78cad0: RxNodeDefinitionGetD3D9AtomicAllInOne

// 0x78bb70..0x78bbd0: RxD3D9AllInOne{Set,Get}{Instance,Reinstance}CallBack, SetRenderCallBack
static PortNodeData* Node(void* node) { return (PortNodeData*)node; }
void Func_78bb70(void* node, void* cb) { Node(node)->instance = (InstanceCB)cb; }
void* Func_78bb80(void* node) { return (void*)Node(node)->instance; }
void Func_78bb90(void* node, void* cb) { Node(node)->reinstance = (ReinstanceCB)cb; }
void* Func_78bba0(void* node) { return (void*)Node(node)->reinstance; }
void Func_78bbd0(void* node, void* cb) { Node(node)->render = (RenderCB)cb; }

// ---- instancing ----
static rw::Atomic* A(void* a) { return (rw::Atomic*)a; }

// the RwPrimitiveType of a mesh header (RW's table at globals +0xd27d80 by the flags' low byte)
static int MeshPrimType(uint32_t flags) {
    switch (flags & 0xff) {
    case 0x00: return 3;  // rwPRIMTYPETRILIST
    case 0x01: return 4;  // rwPRIMTYPETRISTRIP
    case 0x02: return 5;  // rwPRIMTYPETRIFAN
    case 0x04: return 1;  // rwPRIMTYPELINELIST
    case 0x08: return 2;  // rwPRIMTYPEPOLYLINE
    case 0x10: return 6;  // rwPRIMTYPEPOINTLIST
    }
    return 0;
}
static const int kD3DPrimType[7] = {0, D3DPT_LINELIST, D3DPT_LINESTRIP, D3DPT_TRIANGLELIST, D3DPT_TRIANGLESTRIP,
                                    D3DPT_TRIANGLEFAN, D3DPT_POINTLIST};  // 0x8c0aac

// 0x78b020: a strip as a list without its degenerate triangles, minus the first vertex; returns the indices
static unsigned StripToList(uint16_t* dst, const uint16_t* src, unsigned numIndices, unsigned minVert) {
    unsigned n = 0;
    for (unsigned i = 0; i + 2 < numIndices; i++) {
        uint16_t a = src[i], b = src[i + 1], c = src[i + 2];
        if (a == b || a == c || b == c) continue;
        if (i & 1) {
            dst[0] = c - minVert, dst[1] = b - minVert, dst[2] = a - minVert;
        } else {
            dst[0] = a - minVert, dst[1] = b - minVert, dst[2] = c - minVert;
        }
        dst += 3;
        n += 3;
    }
    return n;
}
// 0x78af90: triangles by their sorted indices
static int CompareTriangles(const void* pa, const void* pb) {
    uint16_t a[3], b[3];
    memcpy(a, pa, 6);
    memcpy(b, pb, 6);
    std::sort(a, a + 3);
    std::sort(b, b + 3);
    if (a[0] != b[0]) return a[0] - b[0];
    if (a[1] != b[1]) return a[1] - b[1];
    return a[2] - b[2];
}

// 0x78b150 (_rxD3D9Instance): the entry for a mesh header: the index buffer (strips with more indices than
// the triangles' list become a list), per mesh the vertex range and primitive count, then the instance callback
static RwResEntry* D3D9Instance(void* object, void* owner, unsigned char type, RwResEntry** ref, rw::MeshHeader* mh,
                                InstanceCB instance, int native) {
    size_t size = ResEntrySize(mh->numMeshes);
    RwResEntry* entry = native ? AllocResEntry(nullptr, ref, size, Func_4d3d30)  // RwMalloc'd, owner 0
                               : AllocResEntry(owner, ref, size, Func_4d3d30);
    if (!entry) return nullptr;
    RxD3D9ResEntryHeader* h = &entry->header;
    h->serialNumber = mh->serialNum;
    h->numMeshes = mh->numMeshes;
    rw::Mesh* meshes = mh->getMeshes();
    uint16_t* indices = nullptr;
    int toList = 0;
    int rwType = MeshPrimType(mh->flags);
    if (!(mh->flags & 0x100)) {  // rpMESHHEADERUNINDEXED
        for (int i = 0; i < mh->numMeshes; i++) h->totalNumIndex += meshes[i].numIndices;
        if (h->totalNumIndex) {
            if (rwType == 4) {
                unsigned numTriangles = 0x55555555;
                if (type == 1) numTriangles = A(object)->geometry->numTriangles;
                else if (type == 0xff) GTA_PORT_TODO("rw: instancing a world sector (0x78b150)");
                if (h->totalNumIndex > 3 * numTriangles) {
                    toList = 1;
                    h->totalNumIndex = 3 * numTriangles;
                }
            }
            if (Func_4d3d10(h->totalNumIndex, &h->indexBuffer))
                ((IDirect3DIndexBuffer9*)h->indexBuffer)->Lock(0, 0, (void**)&indices, 0);
        }
    }
    h->primType = toList ? D3DPT_TRIANGLELIST : kD3DPrimType[rwType];
    memset(h->vertexStream, 0, sizeof h->vertexStream);
    h->vertexDeclaration = nullptr;
    unsigned startIndex = 0, firstVertex = 0;
    for (int i = 0; i < mh->numMeshes; i++) {
        rw::Mesh* m = &meshes[i];
        RxD3D9InstanceData* inst = &h->instData[i];
        unsigned n = m->numIndices;
        if (mh->flags & 0x100) {
            inst->field_18 = n;
            inst->field_4 = firstVertex;
            firstVertex += n;
        } else if (n) {
            unsigned lo = 0xffffffff, hi = 0;
            for (unsigned k = 0; k < n; k++) lo = std::min<unsigned>(lo, m->indices[k]), hi = std::max<unsigned>(hi, m->indices[k]);
            inst->field_18 = hi - lo + 1;
            inst->field_4 = lo;
        } else {
            inst->field_18 = 0;
            inst->field_4 = 0;
        }
        inst->material = (RpMaterial*)m->material;
        inst->field_c = 0;
        inst->field_10 = 0;
        if (indices) {
            inst->field_1c = startIndex;
            if (toList) {
                n = StripToList(indices, m->indices, n, inst->field_4);
            } else if (inst->field_4) {
                for (unsigned k = 0; k < n; k++) indices[k] = m->indices[k] - inst->field_4;
            } else {
                memcpy(indices, m->indices, n * 2);
            }
            inst->field_0 = n;
            if (h->primType == D3DPT_TRIANGLELIST) qsort(indices, n / 3, 6, CompareTriangles);
            indices += n;
            startIndex += n;
        } else {
            inst->field_1c = 0;
            inst->field_0 = 0;
        }
        switch (h->primType) {
        case D3DPT_LINELIST: inst->field_20 = n / 2; break;
        case D3DPT_LINESTRIP: inst->field_20 = n - 1; break;
        case D3DPT_TRIANGLELIST: inst->field_20 = n / 3; break;
        case D3DPT_TRIANGLESTRIP:
        case D3DPT_TRIANGLEFAN: inst->field_20 = n - 2; break;
        default: inst->field_20 = 0; break;  // point lists too (sic)
        }
        inst->field_14 = 0;
    }
    if (indices) ((IDirect3DIndexBuffer9*)h->indexBuffer)->Unlock();
    if (instance && !instance(object, h, 0)) {
        FreeResEntry(entry);
        return nullptr;
    }
    return entry;
}

// 0x78ca30: declaration elements by stream, then offset
static int CompareElements(const void* pa, const void* pb) {
    const D3DVERTEXELEMENT9* a = (const D3DVERTEXELEMENT9*)pa;
    const D3DVERTEXELEMENT9* b = (const D3DVERTEXELEMENT9*)pb;
    if (a->Stream != b->Stream) return a->Stream - b->Stream;
    return a->Offset - b->Offset;
}
static const D3DVERTEXELEMENT9* FindElement(const D3DVERTEXELEMENT9* e, BYTE usage, BYTE index) {
    for (; e->Type != D3DDECLTYPE_UNUSED; e++)
        if (e->Usage == usage && e->UsageIndex == index) return e;
    return nullptr;
}

// 0x78c0b0: RW's default instance callback. The first time: the declaration (positions, normals, prelit,
// texcoords, tangents; with two streams the parts the usage flags name go in the dynamic stream 0) and the vertex
// buffers; then the locked parts of the vertex data.
static int DefaultInstance(void* object, RxD3D9ResEntryHeader* h, int reinstance) {
    rw::Atomic* atomic = A(object);
    rw::Geometry* g = atomic->geometry;
    uint32_t flags = g->flags;
    uint32_t usage = GeometryUsageFlags(g);
    int numTex = g->numTexCoordSets;
    D3DCAPS9* caps = Func_82f570();
    D3DVERTEXELEMENT9 el[kMaxDeclLength + 1];
    unsigned numStreams;
    if (!reinstance) {
        h->totalNumVertex = g->numVertices;
        for (int i = 0; i < 2; i++) {
            RxD3D9VertexStream* s = &h->vertexStream[i];
            if (s->vertexBuffer) {
                if (s->managed)
                    Func_829ee0_4d3(s->stride, h->totalNumVertex * s->stride, s->vertexBuffer, s->offset);
                else if (s->offset == 0 && !s->field_f)
                    Func_82a320_4d3(s->vertexBuffer);
            }
            memset(s, 0, sizeof *s);
        }
        int two = 0;
        RxPipeline* pipe = (RxPipeline*)atomic->pipeline;
        if ((g->numMorphTargets > 1 || (usage & 0xfff)) && (caps->DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT) &&
            !(pipe && pipe->pluginID == 0x12e)) {
            if (g->numMorphTargets > 1) usage |= 6;  // positions and normals
            two = 1;
            numStreams = 2;
            AddDynamicGeometry((RpGeometry*)g);
        } else {
            numStreams = 1;
        }
        auto stream = [&](uint32_t bits) -> WORD { return (usage & bits) ? 0 : (WORD)(numStreams - 1); };
        unsigned n = 0;
        auto add = [&](WORD st, BYTE type, BYTE use, BYTE index, unsigned size, uint16_t gflag) {
            RxD3D9VertexStream* s = &h->vertexStream[st];
            el[n++] = {st, (WORD)s->stride, type, D3DDECLMETHOD_DEFAULT, use, index};
            s->stride += size;
            s->geometryFlags |= gflag;
        };
        int dec3n = (caps->DeclTypes & D3DDTCAPS_DEC3N) != 0;
        add(stream(2), D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_POSITION, 0, 12, 2);
        if (flags & rw::Geometry::NORMALS)
            add(stream(4), dec3n ? D3DDECLTYPE_DEC3N : D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_NORMAL, 0, dec3n ? 4 : 12, 4);
        if (flags & rw::Geometry::PRELIT) add(stream(8), D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_COLOR, 0, 4, 8);
        for (int i = 0; i < numTex; i++)
            add(stream(0x10u << i), D3DDECLTYPE_FLOAT2, D3DDECLUSAGE_TEXCOORD, (BYTE)i, 8, (uint16_t)(0x10 << i));
        if ((usage & 0x10000) && numTex > 0)  // tangents
            add(stream(0xff2), dec3n ? D3DDECLTYPE_DEC3N : D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_TANGENT, 0, dec3n ? 4 : 12, 0);
        while (numStreams > 1 && h->vertexStream[numStreams - 1].stride == 0) numStreams--;
        qsort(el, n, sizeof el[0], CompareElements);
        el[n] = {0xff, 0, D3DDECLTYPE_UNUSED, 0, 0, 0};
        Func_82f280_5f(el, &h->vertexDeclaration);
        for (unsigned i = 0; i < numStreams; i++) {
            RxD3D9VertexStream* s = &h->vertexStream[i];
            int size = h->totalNumVertex * s->stride;
            int ok;
            if (!two || (i != 0 && (caps->DevCaps2 & D3DDEVCAPS2_STREAMOFFSET))) {
                s->managed = 1;
                ok = Func_829d40_5f(s->stride, size, (IDirect3DVertexBuffer9**)&s->vertexBuffer, &s->offset);
            } else {
                s->managed = 0;
                ok = Func_82a240(size, (IDirect3DVertexBuffer9**)&s->vertexBuffer);
            }
            if (!ok) return 0;
        }
        if (numStreams > 1) {
            if (caps->DevCaps2 & D3DDEVCAPS2_STREAMOFFSET) h->useOffsets = 1;
            for (int i = 0; i < h->numMeshes; i++) h->instData[i].field_14 = h->instData[i].field_4;
        } else {
            h->useOffsets = 0;
            for (int i = 0; i < h->numMeshes; i++)
                h->instData[i].field_14 = h->vertexStream[0].offset / h->vertexStream[0].stride + h->instData[i].field_4;
        }
    } else {
        UINT count = kMaxDeclLength + 1;
        ((IDirect3DVertexDeclaration9*)h->vertexDeclaration)->GetDeclaration(el, &count);
        numStreams = 0;
        for (const D3DVERTEXELEMENT9* e = el; e->Type != D3DDECLTYPE_UNUSED; e++)
            if (e->Stream >= numStreams) numStreams = e->Stream + 1;
    }

    // lock what changed (everything the first time); a dynamic stream is refilled whole
    char* locked[2] = {nullptr, nullptr};
    uint32_t lockFlags;
    if (!reinstance) {
        lockFlags = 0xfff;
        for (unsigned i = 0; i < numStreams; i++) {
            RxD3D9VertexStream* s = &h->vertexStream[i];
            ((IDirect3DVertexBuffer9*)s->vertexBuffer)->Lock(s->offset, h->totalNumVertex * s->stride, (void**)&locked[i], D3DLOCK_NOSYSLOCK);
        }
    } else {
        lockFlags = g->lockedSinceInst;
        for (unsigned i = 0; i < numStreams; i++) {
            RxD3D9VertexStream* s = &h->vertexStream[i];
            if (lockFlags != 0xfff && !(lockFlags & s->geometryFlags)) continue;
            DWORD how = D3DLOCK_NOSYSLOCK;
            if (!s->managed) {
                how = D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK;
                lockFlags |= s->geometryFlags;
            }
            ((IDirect3DVertexBuffer9*)s->vertexBuffer)->Lock(s->offset, h->totalNumVertex * s->stride, (void**)&locked[i], how);
        }
    }
    if (g->numMorphTargets != 1) GTA_PORT_TODO("rw: morph target interpolation (0x78c0b0 with 0x788350)");
    rw::MorphTarget* morph = &g->morphTargets[0];
    auto dst = [&](const D3DVERTEXELEMENT9* e) { return locked[e->Stream] + e->Offset; };
    auto stride = [&](const D3DVERTEXELEMENT9* e) { return (int)h->vertexStream[e->Stream].stride; };
    if (lockFlags & 2) {
        const D3DVERTEXELEMENT9* e = FindElement(el, D3DDECLUSAGE_POSITION, 0);
        Func_7872c0_5f(e->Type, dst(e), morph->vertices, h->totalNumVertex, stride(e));
    }
    if ((flags & rw::Geometry::NORMALS) && (lockFlags & 4)) {
        const D3DVERTEXELEMENT9* e = FindElement(el, D3DDECLUSAGE_NORMAL, 0);
        Func_7872c0_5f(e->Type, dst(e), morph->normals, h->totalNumVertex, stride(e));
    }
    if (flags & rw::Geometry::PRELIT) {
        if (lockFlags & 8) {
            const D3DVERTEXELEMENT9* e = FindElement(el, D3DDECLUSAGE_COLOR, 0);
            int st = stride(e);
            for (int i = 0; i < h->numMeshes; i++) {
                RxD3D9InstanceData* inst = &h->instData[i];
                inst->field_c = Func_7892d0_5f(dst(e) + inst->field_4 * st, &g->colors[inst->field_4], inst->field_18, st);
            }
        }
    } else if (!reinstance) {
        for (int i = 0; i < h->numMeshes; i++) h->instData[i].field_c = 0;
    }
    if (numTex && (lockFlags & 0xff0)) {
        for (int i = 0; i < numTex; i++) {
            if (!(lockFlags & (0x10u << i))) continue;
            const D3DVERTEXELEMENT9* e = FindElement(el, D3DDECLUSAGE_TEXCOORD, (BYTE)i);
            Func_788cd0_5f(e->Type, dst(e), g->texCoords[i], h->totalNumVertex, stride(e));
        }
    }
    if ((usage & 0x10000) && numTex && (lockFlags & 0xff2)) GTA_PORT_TODO("rw: tangents (0x789610)");
    for (unsigned i = 0; i < numStreams; i++)
        if (locked[i]) ((IDirect3DVertexBuffer9*)h->vertexStream[i].vertexBuffer)->Unlock();
    return 1;
}

// 0x78ca60: RW's default reinstance callback: the instance callback again, for what was locked
static int DefaultReinstance(void* object, RwResEntry* entry, InstanceCB instance) {
    rw::Geometry* g = A(object)->geometry;
    if (g->numMorphTargets == 1) {
        if (instance && !instance(object, &entry->header, 1)) return 0;
        return 1;
    }
    if ((PORT_ATOMIC_EXT(object).interpolatorFlags & 1) || g->lockedSinceInst) {
        uint16_t was = g->lockedSinceInst;
        g->lockedSinceInst |= 6;
        DefaultInstance(object, &entry->header, 1);
        g->lockedSinceInst = was;
    }
    return 1;
}

// 0x78bbf0: RW's default lighting callback. Ambient lights of the world add up into the ambient colour,
// directional ones become D3D lights (for a geometry with normals), and so do the local lights whose sphere
// meets the atomic's. RW finds local lights through the atomic's world sectors; librw keeps one list per world.
static void DefaultLighting(void* object) {
    rw::Atomic* atomic = A(object);
    uint32_t flags = atomic->geometry->flags;
    rw::World* world = (rw::World*)gRwEngineInstance->curWorld;
    if (!(flags & rw::Geometry::LIGHT) || !world) {
        Func_78adf0_5f(0, 1);
        return;
    }
    gAmbient_959d58[0] = gAmbient_959d58[1] = gAmbient_959d58[2] = 0.0f;
    g_959d64_5f = 1.0f;
    int anyLight = 0;
    FORLIST(lnk, world->globalLights) {
        rw::Light* l = rw::Light::fromWorld(lnk);
        if (!(l->getFlags() & rw::Light::LIGHTATOMICS)) continue;
        if (l->getType() == rw::Light::DIRECTIONAL) {
            if (!(flags & rw::Geometry::NORMALS)) continue;
            Func_78aa50_5f((RpLight*)l);
        } else {
            gAmbient_959d58[0] += l->color.red;
            gAmbient_959d58[1] += l->color.green;
            gAmbient_959d58[2] += l->color.blue;
        }
        anyLight = 1;
    }
    SetRenderState(D3DRS_AMBIENT, anyLight ? 0xffffffff : 0);
    if (flags & rw::Geometry::NORMALS) {
        rw::Sphere* s = atomic->getWorldBoundingSphere();
        FORLIST(lnk, world->localLights) {
            rw::Light* l = rw::Light::fromWorld(lnk);
            if (!(l->getFlags() & rw::Light::LIGHTATOMICS)) continue;
            rw::V3d* p = &l->getFrame()->getLTM()->pos;
            float dx = s->center.x - p->x, dy = s->center.y - p->y, dz = s->center.z - p->z;
            float r = l->radius + s->radius;
            if (r * r > dx * dx + dy * dy + dz * dz) anyLight |= SetLocalLight(l);
        }
    }
    Func_78adf0_5f(anyLight, 1);
}

// 0x78b580: D3D clipping off for an atomic whose bounding sphere is inside the camera's frustum (0x82f580); a
// world sector (its bounding box, 0x82f5e0) is not rendered through these pipelines on the port
void Func_78b580(void* object, unsigned char type) {
    int inside = 0;
    rw::Camera* cam = (rw::Camera*)gRwEngineInstance->curCamera;
    if (type == 1)
        inside = cam && cam->frustumTestSphere(A(object)->getWorldBoundingSphere()) == rw::Camera::SPHEREINSIDE;
    else
        GTA_PORT_TODO("rw: a world sector's frustum test (0x82f5e0)");
    SetRenderState(D3DRS_CLIPPING, !inside);
}

// 0x4d40b0 on a librw raster: does the texture's raster have alpha?
static int TextureHasAlpha(RwTexture* tex) {
#ifdef RW_GL3
    using namespace rw::gl3;
    rw::Raster* r = ((rw::Texture*)tex)->raster;
    return r && GETGL3RASTEREXT(r)->hasAlpha;
#else
    (void)tex;
    return 0;
#endif
}

static void Draw(RxD3D9ResEntryHeader* h, RxD3D9InstanceData* inst) {
    Func_82e800((int)(intptr_t)inst->field_10);
    if (h->indexBuffer)
        Func_82eb70(h->primType, inst->field_14, 0, inst->field_18, inst->field_1c, inst->field_20);
    else
        Func_82ebb0(h->primType, inst->field_14, inst->field_20);
}

// 0x78b5e0: RW's default render callback. Unlit geometry without prelight draws black (texture alpha only);
// otherwise per mesh the material (lit) or its colour as texture factor (modulated), the texture, and the
// texture stages for that combination.
static void DefaultRender(RwResEntry* entry, void* object, unsigned char type, unsigned flags) {
    Func_82e840(0);
    Func_78b580(object, type);
    RxD3D9ResEntryHeader* h = &entry->header;
    if (h->indexBuffer) Func_82ea10(h->indexBuffer);
    Func_82e8e0(h->vertexStream, h->useOffsets);
    Func_82e7c0(h->vertexDeclaration);
    int lighting;
    GetRenderState_830b70(D3DRS_LIGHTING, &lighting);
    if (!lighting && !(flags & rw::Geometry::PRELIT)) {
        int dither, shade;
        GetRenderState_830b70(D3DRS_DITHERENABLE, &dither);
        GetRenderState_830b70(D3DRS_SHADEMODE, &shade);
        SetAlpha(0);
        SetRenderState(D3DRS_TEXTUREFACTOR, 0xff000000);
        SetRenderState(D3DRS_DITHERENABLE, 0);
        SetRenderState(D3DRS_SHADEMODE, D3DSHADE_FLAT);
        Func_830b90(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
        Func_830b90(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        Func_830b90(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);
        Func_830b90(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
        Func_830b90(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        Func_830b90(0, D3DTSS_ALPHAARG2, D3DTA_TFACTOR);
        Func_8326c0(nullptr, 0);
        int textureAlpha = 0;
        for (int i = 0; i < h->numMeshes; i++) {
            RxD3D9InstanceData* inst = &h->instData[i];
            RwTexture* tex = inst->material->texture;
            if ((flags & 0x84) && tex && TextureHasAlpha(tex)) {
                Func_8326c0(tex, 0);
                if (!textureAlpha) {
                    Func_830b90(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                    textureAlpha = 1;
                }
            } else if (textureAlpha) {
                textureAlpha = 0;
                Func_830b90(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                Func_8326c0(nullptr, 0);
            }
            Draw(h, inst);
        }
        SetRenderState(D3DRS_DITHERENABLE, dither);
        SetRenderState(D3DRS_SHADEMODE, shade);
        return;
    }
    int alpha = Func_8329e0();
    unsigned last = 0x80000000;  // the stage set-up of the last mesh: 1 texture, 2 texture factor
    for (int i = 0; i < h->numMeshes; i++) {
        RxD3D9InstanceData* inst = &h->instData[i];
        RpMaterial* mat = inst->material;
        unsigned now = 0;
        if (mat->color.alpha == 0xff && !inst->field_c) {
            if (alpha) SetAlpha(alpha = 0);
        } else if (!alpha) {
            SetAlpha(alpha = 1);
        }
        if (lighting) {
            Func_830d20(mat->surfaceProps, &mat->color, flags);
        } else if ((flags & rw::Geometry::MODULATE) && *(uint32_t*)&mat->color != 0xffffffff) {
            RwRGBA c = mat->color;
            SetRenderState(D3DRS_TEXTUREFACTOR, D3DCOLOR_ARGB(c.alpha, c.red, c.green, c.blue));
            now = 2;
        }
        if (mat->texture && (flags & 0x84)) {
            Func_8326c0(mat->texture, 0);
            now |= 1;
        } else {
            Func_8326c0(nullptr, 0);
        }
        if (now != last) {
            if (now & 1) {
                if (!(last & 1)) {
                    Func_830b90(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                    Func_830b90(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                    Func_830b90(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                    Func_830b90(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                    Func_830b90(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                    Func_830b90(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                }
            } else if (now & 2) {
                Func_830b90(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                Func_830b90(0, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
                Func_830b90(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);
                Func_830b90(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                Func_830b90(0, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
                Func_830b90(0, D3DTSS_ALPHAARG2, D3DTA_TFACTOR);
            } else {
                Func_830b90(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
                Func_830b90(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                Func_830b90(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                Func_830b90(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            }
            if (now == 3) {  // texture, then the texture factor in stage 1
                Func_830b90(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
                Func_830b90(1, D3DTSS_COLORARG1, D3DTA_CURRENT);
                Func_830b90(1, D3DTSS_COLORARG2, D3DTA_TFACTOR);
                Func_830b90(1, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                Func_830b90(1, D3DTSS_ALPHAARG1, D3DTA_CURRENT);
                Func_830b90(1, D3DTSS_ALPHAARG2, D3DTA_TFACTOR);
            } else if (last == 3) {
                Func_830b90(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
                Func_830b90(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
            }
            last = now;
        }
        Draw(h, inst);
    }
    if (last == 3) {
        Func_830b90(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
        Func_830b90(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
    }
}

// 0x78bde0: the all-in-one node's body. The entry is the geometry's (one morph target) or the atomic's; a stale
// one (another mesh serial) goes, a locked one is reinstanced, a missing one instanced. Then lighting, the world
// transform (NORMALIZENORMALS for a lit atomic whose matrix is not orthonormal), and the render callback.
static int AllInOne(PortNodeData* node, rw::Atomic* atomic) {
    rw::Geometry* g = atomic->geometry;
    if (g->numVertices <= 0 || g->meshHeader->numMeshes == 0) return 1;
    uint32_t flags = g->flags;
    RwResEntry* entry;
    if (flags & rw::Geometry::NATIVE) {
        entry = GeometryRes(g).repEntry;
    } else {
        void* owner = atomic;
        RwResEntry** ref = &AtomicRes(atomic).repEntry;
        if (g->numMorphTargets == 1) {
            owner = g;
            ref = &GeometryRes(g).repEntry;
        }
        entry = *ref;
        if (entry && entry->header.serialNumber != g->meshHeader->serialNum) {
            FreeResEntry(entry);
            entry = nullptr;
        }
        if (entry) {
            if (g->lockedSinceInst || g->numMorphTargets != 1) {
                if (node->reinstance && !node->reinstance(atomic, entry, node->instance)) {
                    FreeResEntry(entry);
                    return 0;
                }
                PORT_ATOMIC_EXT(atomic).interpolatorFlags &= ~1u;
                g->lockedSinceInst = 0;
            }
        } else {
            entry = D3D9Instance(atomic, owner, 1, ref, g->meshHeader, node->instance, (flags >> 25) & 1);
            if (!entry) return 0;
            g->lockedSinceInst = 0;
        }
    }
    if (flags & rw::Geometry::NATIVEINSTANCE) return 1;
    if (node->lighting) node->lighting(atomic);
    rw::Matrix* ltm = atomic->getFrame()->getLTM();
    Func_82ed70(ltm);
    int lighting, normalize = 0;
    GetRenderState_830b70(D3DRS_LIGHTING, &lighting);
    if (lighting && !(ltm->flags & 0x20001)) {  // neither rwMATRIXTYPENORMAL nor identity
        const rw::V3d* rows[3] = {&ltm->right, &ltm->up, &ltm->at};
        for (const rw::V3d* v : rows) {
            float l2 = v->x * v->x + v->y * v->y + v->z * v->z;
            if (l2 > 1.1f || l2 < 0.9f) normalize = 1;
        }
    }
    SetRenderState(D3DRS_NORMALIZENORMALS, normalize);
    if (node->render) node->render(entry, atomic, 1, flags);
    return 1;
}
static void PipelineRender(rw::ObjPipeline* pipe, rw::Atomic* atomic) {
    PortPipeline* p = (PortPipeline*)pipe;
    if (p->hasNode) AllInOne(&p->node, atomic);
}
static void PipelineNothing(rw::ObjPipeline*, rw::Atomic*) {}

// ---- pipelines (RW's RxPipeline API, as far as the game uses it: one all-in-one node) ----
// 0x83a000 RxPipelineCreate
void* Func_83a000() {
    PortPipeline* p = new PortPipeline();
    p->init(rw::platform);
    p->impl.instance = PipelineNothing;
    p->impl.uninstance = PipelineNothing;
    p->impl.render = PipelineRender;
    return (RxPipeline*)p;
}
// 0x83a070 RxPipelineDestroy
void Func_83a070(void* pipe) { delete (PortPipeline*)(RxPipeline*)pipe; }
// 0x83b1e0 RxPipelineLock: the locked pipeline is the pipeline
void* Func_83b1e0(void* pipe) { return pipe; }
// 0x83b430 RxLockedPipeAddFragment(locked, firstIndex, definition, end): the node, with its defaults (0x78c080)
void* Func_83b430(void* locked, int, void* definition, int) {
    if (!locked) return nullptr;
    if (definition != &gAllInOneDefinition) GTA_PORT_TODO("rw: a pipeline node other than the D3D9 atomic all-in-one");
    PortPipeline* p = (PortPipeline*)(RxPipeline*)locked;
    p->hasNode = 1;
    p->node = {DefaultInstance, DefaultReinstance, DefaultLighting, DefaultRender};
    return locked;
}
// 0x83a790 RxLockedPipeUnlock
void* Func_83a790(void* locked) { return locked; }
// 0x83b380 RxPipelineFindNodeByName(pipe, name, start, index)
void* Func_83b380(void* pipe, void* name, int, int) {
    PortPipeline* p = (PortPipeline*)(RxPipeline*)pipe;
    if (!p || !p->hasNode || strcmp((const char*)name, gAllInOneDefinition.name) != 0) return nullptr;
    return &p->node;
}

// ---- start-up: the plugins above (rwapi.cpp RegisterPortPlugins), and the light state RW sets when the
// device opens (0x78a5e0) ----
void PortRegisterPipelinePlugins(uint32_t vendor) {
    gGeometryResOffset = rw::Geometry::registerPlugin(sizeof(PortGeometryRes), vendor | 4, ResZero, ResFree, nullptr);
    gAtomicResOffset = rw::Atomic::registerPlugin(sizeof(PortAtomicRes), vendor | 5, ResZero, ResFree, ResCopyNone);
    gLightExtOffset = rw::Light::registerPlugin(sizeof(PortLightExt), vendor | 6, LightCtor, LightDtor, LightCopy);
}
void PortPipelineDeviceOpen() {
    gFreeLightIndices.clear();
    gNextLightIndex = 0;
    gLightsNow.clear();
    gLightsBefore.clear();
    gMaxLights = Func_82f570()->MaxActiveLights;
    gAmbient_959d58[0] = gAmbient_959d58[1] = gAmbient_959d58[2] = 0.0f;
    g_959d64_5f = 1.0f;
}
