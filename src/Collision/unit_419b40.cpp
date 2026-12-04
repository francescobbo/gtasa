#include "Placeable.h"
#include "ColData.h"
#include "Vector.h"
#include <math.h>
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Pool.h"
#include "ColModel_41a.h"
#include "ColDisk.h"
#include "StreamingInfo_407.h"

// Unit 0x419b40-0x41b0e0 (split from unit_40418d.cpp; start: medium objmap boundary): collision RW plugin,
// col model data, col model pool.
typedef void* (*PluginCB)(void* obj, int offset, int size);
int Func_7805c0(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x7805c0 (RenderWare)
int Func_780660(unsigned id, void* read, void* write, void* getSize);                // 0x780660 (RenderWare)
void* Func_419b40(void*, int, int);                                                  // 0x419b40
void* Func_419b60(void*, int, int);                                                  // 0x419b60
void* Func_419b50(void*, int, int);                                                  // 0x419b50
void Func_419b70();                                                                  // 0x419b70
void Func_419ce0();                                                                  // 0x419ce0
void Func_419cf0();                                                                  // 0x419cf0
extern int gPlugin_9e0544;                                                           // 0x9e0544
extern CLinkNode_414 gPlanesFreeHead_9dd4ac;                                         // 0x9dd4ac
extern CLinkNode_414* gPlanesFreeNext_9dd4b4;                                        // 0x9dd4b4 (= gPlanesFreeHead_9dd4ac.next)
void ColDataFreePlanes_414ab0(CColData_414* d);                                      // (unit_40ff50.cpp)

class CUnk_419b40_2 { // placeholder: class unknown (row 0x419b40)
public:
    bool Func_41a7e0(int a0);
    void Func_41a850(int a0, char a1);
    char pad_0[0x4];
    PoolFlags* field_4; // +0x4
};

class CUnk_419b40_3 { // placeholder: class unknown (row 0x419b40)
public:
    int Func_41a800(int a0);
    void Func_41a820(int a0, char a1);
    char pad_0[0x4];
    unsigned char* field_4; // +0x4
};

class CUnk_419b40_4 { // placeholder: class unknown (row 0x419b40)
public:
    void Func_41ab10(CUnk_419b40_4* p0, CUnk_419b40_4* p1);
    void Func_41ab40(CUnk_419b40_4* p0, CUnk_419b40_4* p1);
    float field_0; // +0x0
    float field_4; // +0x4
    float field_8; // +0x8
};

// collision plugin: constructor / destructor / copy do nothing
// 0x419b40
void* ColPluginCtor_419b40(void* obj, int, int) { return obj; }
// 0x419b50
void* ColPluginDtor_419b50(void* obj, int, int) { return obj; }
// 0x419b60
void* ColPluginCopy_419b60(void* obj, int, int) { return obj; }

extern int gColPluginBuf[];                                                          // 0xd19c28: scratch buffer the chunk is read into
extern char* gColPluginModelInfo_419;                                                // 0x9e0548
void Func_7786f0();                                                                  // 0x7786f0
void Func_778700();                                                                  // 0x778700
int RwStreamRead(void* s, void* buf, int len);                                       // 0x8211e0
void LoadCollisionModel(const void* buf, void* col, const char* name);               // 0x547620
void LoadCollisionModelVer2(const void* buf, int size, void* col, const char* name); // 0x547e90
void LoadCollisionModelVer3(const void* buf, int size, void* col, const char* name); // 0x547ca0
void LoadCollisionModelVer4(const void* buf, int size, void* col, const char* name); // 0x547ab0
struct CColModelNew_419 {
    CColModelNew_419(); // 0x41a8c0
    char b[0x30];
};
void* ColModelNew_419(size_t n); // 0x41a9b0
struct CModelInfoCol_419 {
    void SetColModel(void* col, bool owns); // 0x4cebb0
};
struct CColModelMA_419 {
    void MakeMultipleAlloc(); // 0x41a4c0
};
// collision chunk in a model file (COLL / COL2 / COL3 / COL4), given to the model info being read
// 0x419b70
void* ReadColPlugin_419b70(void* s, int len) {
    Func_7786f0();
    RwStreamRead(s, gColPluginBuf, len);
    CColModelNew_419* col = (CColModelNew_419*)ColModelNew_419(0x30);
    if (col)
        col->CColModelNew_419::CColModelNew_419();
    char* body = (char*)gColPluginBuf + 0x20;
    int size = gColPluginBuf[1] - 0x18;
    switch (gColPluginBuf[0]) {
        case 0x4c4c4f43: LoadCollisionModel(body, col, 0); break;           // "COLL"
        case 0x324c4f43: LoadCollisionModelVer2(body, size, col, 0); break; // "COL2"
        case 0x334c4f43: LoadCollisionModelVer3(body, size, col, 0); break; // "COL3"
        case 0x344c4f43: LoadCollisionModelVer4(body, size, col, 0); break; // "COL4"
        default: LoadCollisionModel(gColPluginBuf, col, 0); break;
    }
    ((CColModelMA_419*)col)->MakeMultipleAlloc();
    ((CModelInfoCol_419*)gColPluginModelInfo_419)->SetColModel(col, true);
    *(unsigned short*)(gColPluginModelInfo_419 + 0x12) |= 0x800;
    Func_778700();
    return s;
}

// Rockstar RenderWare plugin 0x253f2fa (no data) with stream callbacks.
// 0x419ce0
void* ColPluginCtor_419ce0(void* obj, int, int) { return obj; }

// 0x419d00
bool Func_419d00() {
    gPlugin_9e0544 = Func_7805c0(0, 0x253f2fa, Func_419b40, Func_419b60, Func_419b50);
    Func_780660(0x253f2fa, Func_419b70, Func_419ce0, Func_419cf0);
    return true;
}

void* MemAlloc(size_t size, int hint); // 0x778660

// Allocates a collision model's data block: 0x30-byte header, then spheres (0x14), boxes (0x20, or
// 0x24 with disks), lines (0x1c), vertices (6 bytes, padded to 4) and triangles (8).
struct CColData_41a600 {
    short numSpheres;       // +0x0
    short numLines;         // +0x2
    short numTriangles;     // +0x4
    unsigned char numBoxes; // +0x6
    unsigned char flags;    // +0x7: bit 0 disks
    void* spheres;          // +0x8
    void* lines;            // +0xc
    void* boxes;            // +0x10
    void* vertices;         // +0x14
    void* triangles;        // +0x18
    void* field_1c;         // +0x1c
};
struct CColModel_41a600 {
    CColModel_41a600& operator=(const CColModel_41a600& m); // 0x41a540
    void AllocateData_41a5a0();                             // 0x41a5a0 an empty data block
    void AllocateData_41a730(int size);                     // 0x41a730 one block of size bytes (flag 2)
    void AllocateData(int spheres, int lines, int boxes, int verts, int tris, bool disks);
    float box[6];    // +0x0
    float sphere[4]; // +0x18
    char pad_28[1];
    unsigned char flags; // +0x29
    char pad_2a[2];
    CColData_41a600* data; // +0x2c
};
void ColDataFreeBlock_414ab0(void* data); // 0x414ab0
void MemFree(void* p);                    // 0x778680
void MemFree(void* p);                    // 0x778680
extern void* g_9e0548_419;                // 0x9e0548: model info whose collision is being read
// 0x419d40
void SetColModelInfo(void* mi) { g_9e0548_419 = mi; }

// CColData_414 seen with its (out-of-line) default ctor: everything cleared, flags bits 0-2 too
struct CColDataCtor_419 {
    CColDataCtor_419();
    char b[0x30];
};
// 0x419d90
CColDataCtor_419::CColDataCtor_419() {
    b[7] &= 0xf8;
    *(int*)b = 0;
    *(short*)(b + 4) = 0;
    b[6] = 0;
    int* p = (int*)b;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    p[10] = 0;
    p[11] = 0;
}

// frees the arrays of separately allocated collision data
// 0x419dc0
void CColData_414::RemoveVolumes() {
    void** p = (void**)b;
    if (p[2]) MemFree(p[2]);
    if (p[4]) MemFree(p[4]);
    if (p[3]) MemFree(p[3]);
    if (p[5]) MemFree(p[5]);
    if (p[6]) MemFree(p[6]);
    if (p[0xb]) MemFree(p[0xb]);
    if (p[10]) MemFree(p[10]);
    ColDataFreePlanes_414ab0(this);
    b[6] = 0;
    p[2] = p[4] = p[3] = p[5] = p[6] = p[0xb] = p[10] = 0;
    p[0] = 0;
    *(short*)(p + 1) = 0;
}

void* RwMalloc_419(int size, int hint); // 0x778660
void RwFree_419(void* p);               // 0x778680
// collision data with separately allocated arrays (shadow mesh at +0x20.. when flag 4)
struct CColDataFull_419 {
    CColDataFull_419* Copy(const CColDataFull_419* o);
    short numSpheres, numLines, numTris;
    unsigned char numBoxes, flags;
    char* spheres; // +0x8, 0x14 each
    char* lines;   // +0xc, 0x1c each
    char* boxes;   // +0x10, 0x20 (0x24 with flag 1)
    char* verts;   // +0x14, 6 each
    char* tris;    // +0x18, 8 each
    int pad_1c;
    int numShadowTris; // +0x20
    int field_24;
    char* shadowVerts; // +0x28
    char* shadowTris;  // +0x2c
};
static int MaxIndex_419(const char* tris, int n) {
    unsigned short m = 0;
    for (int i = 0; i < n; i++) {
        const unsigned short* t = (const unsigned short*)(tris + i * 8);
        if (m < t[0]) m = t[0];
        if (m < t[1]) m = t[1];
        if (m < t[2]) m = t[2];
    }
    return (unsigned short)(m + 1);
}
// deep copy of o (arrays reallocated when the counts differ)
// 0x419e70
CColDataFull_419* CColDataFull_419::Copy(const CColDataFull_419* o) {
    if (!o->numSpheres) {
        numSpheres = 0;
        if (spheres) RwFree_419(spheres);
        spheres = 0;
    } else {
        if (numSpheres != o->numSpheres) {
            numSpheres = o->numSpheres;
            if (spheres) RwFree_419(spheres);
            spheres = (char*)RwMalloc_419(numSpheres * 0x14, 0);
        }
        for (int i = 0; i < numSpheres; i++)
            memcpy(spheres + i * 0x14, o->spheres + i * 0x14, 0x14);
    }
    int boxSize = (o->flags & 1) ? 0x24 : 0x20;
    if (!o->numBoxes) {
        numBoxes = 0;
        if (boxes) RwFree_419(boxes);
        boxes = 0;
    } else {
        if (numBoxes != o->numBoxes || (flags & 1) != (o->flags & 1)) {
            numBoxes = o->numBoxes;
            if (boxes) RwFree_419(boxes);
            boxes = (char*)RwMalloc_419((signed char)numBoxes * boxSize, 0);
        }
        for (int i = 0; i < (signed char)numBoxes; i++)
            memcpy(boxes + i * boxSize, o->boxes + i * boxSize, boxSize);
    }
    flags ^= (flags ^ o->flags) & 1;
    flags ^= (o->flags ^ flags) & 4;
    if (!o->numLines) {
        numLines = 0;
        if (lines) RwFree_419(lines);
        lines = 0;
    } else {
        if (numLines != o->numLines) {
            numLines = o->numLines;
            if (lines) RwFree_419(lines);
            lines = (char*)RwMalloc_419(numLines * 0x1c, 0);
        }
        for (int i = 0; i < numLines; i++)
            ((CColLine_410*)(lines + i * 0x1c))->Assign((const CColLine_410*)(o->lines + i * 0x1c));
    }
    if (!o->numTris) {
        numTris = 0;
        if (tris) RwFree_419(tris);
        tris = 0;
        if (verts) RwFree_419(verts);
        verts = 0;
    } else {
        int nv = MaxIndex_419(o->tris, o->numTris);
        if (verts) RwFree_419(verts);
        if (nv) {
            verts = (char*)RwMalloc_419(nv * 6, 0);
            memcpy(verts, o->verts, nv * 6);
        }
        if (numTris != o->numTris) {
            numTris = o->numTris;
            if (tris) RwFree_419(tris);
            tris = (char*)RwMalloc_419(numTris * 8, 0);
        }
        memcpy(tris, o->tris, numTris * 8);
    }
    if (o->numShadowTris && (o->flags & 4)) {
        int nv = MaxIndex_419(o->shadowTris, o->numShadowTris);
        if (shadowVerts) RwFree_419(shadowVerts);
        if (nv) {
            shadowVerts = (char*)RwMalloc_419(nv * 6, 0);
            memcpy(shadowVerts, o->shadowVerts, nv * 6);
        }
        if (numShadowTris != o->numShadowTris) {
            numShadowTris = o->numShadowTris;
            if (shadowTris) RwFree_419(shadowTris);
            shadowTris = (char*)RwMalloc_419(numShadowTris * 8, 0);
        }
        memcpy(shadowTris, o->shadowTris, numShadowTris * 8);
        field_24 = o->field_24;
        return this;
    }
    numShadowTris = 0;
    field_24 = 0;
    if (shadowTris) RwFree_419(shadowTris);
    shadowTris = 0;
    if (shadowVerts) RwFree_419(shadowVerts);
    shadowVerts = 0;
    return this;
}

struct CColTrianglePlane_41a {
    void Set(const char* verts, const char* tri);
}; // 0x41c350 (10 bytes)
// a plane per triangle, in one block with room for the planes' link pointer after them (0x41a440)
// 0x41a320
void CColData_414::CalculateTrianglePlanes() {
    char* planes = (char*)MemAlloc((*(short*)(b + 4) * 5 + 5) * 2, 0);
    *(char**)(b + 0x1c) = planes;
    for (int i = 0; i < *(short*)(b + 4); i++)
        ((CColTrianglePlane_41a*)(*(char**)(b + 0x1c) + i * 10))->Set(*(char**)(b + 0x14), *(char**)(b + 0x18) + i * 8);
}

// vertex i (+0x14, 3 shorts of 1/128)
// 0x41a380
void CColData_414::GetVertex(CVector* out, int i) {
    short* v = (short*)(*(char**)(b + 0x14) + i * 6);
    float s = 0.0078125;
    out->x = v[0] * s;
    out->y = v[1] * s;
    out->z = v[2] * s;
}

// vertex i of the second (shadow) mesh (+0x28, 3 shorts of 1/128)
// 0x41a3d0
void CColData_414::GetShadowVertex(CVector* out, int i) {
    short* v = (short*)(*(char**)(b + 0x28) + i * 6);
    float s = 0.0078125;
    out->x = v[0] * s;
    out->y = v[1] * s;
    out->z = v[2] * s;
}

void Free_41a(void* p); // 0x778680
// 0x41a420
void CColData_414::RemoveTrianglePlanes() {
    if (*(void**)(b + 0x1c))
        Free_41a(*(void**)(b + 0x1c));
    *(void**)(b + 0x1c) = 0;
}

// the planes' link pointer, in the 4-aligned slot after the last plane
// 0x41a440
void CColData_414::SetLinkPtr(CLinkNode_414* n) {
    *(CLinkNode_414**)((uintptr_t)(*(char**)(b + 0x1c) + *(short*)(b + 4) * 10 + 3) & ~3u) = n;
}

// 0x41a460
CLinkNode_414* CColData_414::GetPlanesLink() {
    return *(CLinkNode_414**)((uintptr_t)(*(char**)(b + 0x1c) + *(short*)(b + 4) * 10 + 3) & ~3u);
}

// 0x41a480
CColModel_41a::~CColModel_41a() {
    if (!(flags & 4) || !data)
        return;
    if (flags & 2) {
        ColDataFreeBlock_414ab0(data);
        MemFree(data);
        return;
    }
    data->RemoveVolumes();
    operator delete(data);
}

// data allocated in one block (flag 2) becomes separately allocated arrays
struct CColModelMA_41a {
    void MakeMultipleAlloc();
    char b[0x30];
};
// 0x41a4c0
void CColModelMA_41a::MakeMultipleAlloc() {
    if (!(b[0x29] & 2))
        return;
    CColDataFull_419* d = (CColDataFull_419*)operator new(0x30);
    if (d)
        memset(d, 0, 0x30); // sic: the original clears the fields one by one (flags too, low 3 bits)
    d->Copy(*(CColDataFull_419**)(b + 0x2c));
    RwFree_419(*(void**)(b + 0x2c));
    b[0x29] &= 0xfd;
    *(CColDataFull_419**)(b + 0x2c) = d;
}

// 0x41a600
void CColModel_41a600::AllocateData(int spheres, int lines, int boxes, int verts, int tris, bool disks) {
    flags |= 2;
    int o = spheres * 20 + 0x30;
    int ob = o + (disks ? boxes * 36 : boxes * 32);
    data = (CColData_41a600*)MemAlloc(((ob + lines * 28 + verts * 6 + 3) & ~3) + tris * 8, 0);
    char* base = (char*)data;
    data->numSpheres = (short)spheres;
    data->numBoxes = (unsigned char)boxes;
    data->numLines = (short)lines;
    data->numTriangles = (short)tris;
    data->spheres = base + 0x30;
    if (boxes) {
        data->boxes = base + o;
        o += disks ? boxes * 36 : boxes * 32;
    } else
        data->boxes = 0;
    if (lines) {
        data->lines = base + o;
        o += lines * 28;
    } else
        data->lines = 0;
    if (verts) {
        data->vertices = base + o;
        o = (verts * 6 + o + 3) & ~3;
    } else
        data->vertices = 0;
    data->triangles = tris ? base + o : 0;
    data->field_1c = 0;
    data->flags = (data->flags & ~1) | (disks & 1);
}

struct CColSphere_41aa60 {
    void Set(float r, const CVector& c);
    void Set(float r, const CVector& c, unsigned char material, unsigned char flag, unsigned char light);
    bool IntersectRay(const CVector* from, const CVector* dir, CVector* in, CVector* out); // 0x41aba0
    bool IsPointWithin(const CVector* p);                                                  // 0x41acf0
    bool IntersectSphere(const CColSphere_41aa60* o);                                      // 0x41ad60
    bool IntersectLine(const CVector* a, const CVector* b, CVector* in, CVector* out);     // 0x41add0
    CVector center;                                                                        // +0x0
    float radius;                                                                          // +0xc
    unsigned char material;                                                                // +0x10
    unsigned char flag;                                                                    // +0x11
    unsigned char light;                                                                   // +0x12
};
void ColDataFreePlanes_41a(void* d); // 0x414ab0
// frees the collision data (+0x2c): one block, or the separate arrays
// 0x41a750
void CColModel_41a::RemoveCollisionVolumes() {
    if (!data)
        return;
    if (flags & 2) {
        ColDataFreePlanes_41a(data);
        MemFree(data);
        data = 0;
        return;
    }
    ((CColData*)data)->RemoveVolumes();
    operator delete(data);
    data = 0;
}

// six floats: 1, 1, 1, -1, -1, -1 (an empty box: min above max); class unknown (ctors at 0x5475f0..)
struct CUnk_41a870 {
    CUnk_41a870();
    float v[6];
};
// 0x41a7e0
bool CUnk_419b40_2::Func_41a7e0(int a0) { return field_4[a0].free; }

// 0x41a800
int CUnk_419b40_3::Func_41a800(int a0) { return field_4[a0] & 127; }

// 0x41a820
void CUnk_419b40_3::Func_41a820(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
    } else {
        field_4[a0] &= 127;
    }
}

// 0x41a850
void CUnk_419b40_2::Func_41a850(int a0, char a1) { field_4[a0].id = a1; }

// 0x41a870
CUnk_41a870::CUnk_41a870() {
    v[0] = 1.0f;
    v[1] = 1.0f;
    v[3] = -1.0f;
    v[2] = 1.0f;
    v[4] = -1.0f;
    v[5] = -1.0f;
}

// 0x41a8c0
CColModel_41a::CColModel_41a() {
    boxMin[0] = 1.0f;
    boxMin[1] = 1.0f;
    boxMin[2] = 1.0f;
    boxMax[0] = -1.0f;
    boxMax[1] = -1.0f;
    slot = 0;
    data = 0;
    boxMax[2] = -1.0f;
    flags = (flags & 0xfc) | 4;
}

struct CPoolRaw_41a {
    void* New();
    void Delete_41a980(void* p); // 0x41a980
    void* objects;
    unsigned char* flags;
    int size;
    int firstFree;
};
extern CPoolRaw_41a* gColModelPool_c018bc; // 0xc018bc
// col model pool New (see include/Pool.h)
// 0x41a920
void* CPoolRaw_41a::New() {
    struct Slot {
        char data[0x30];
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
    return (char*)objects + firstFree * 0x30;
}

extern CPoolRaw_41a* gColModelPool_41a; // 0xc018bc
// CColModel operator new: from the col model pool
// 0x41a9b0
void* ColModelNew_41a9b0(size_t) { return gColModelPool_41a->New(); }

// CColModel operator delete: back to the col model pool
// 0x41a9c0
void ColModelDelete(void* p) {
    CPoolRaw_41a* pool = gColModelPool_c018bc;
    int i = ((char*)p - (char*)pool->objects) / 0x30;
    pool->flags[i] |= 0x80;
    if (i < pool->firstFree)
        pool->firstFree = i;
}

// col point copy: position, normal, surface / piece / light of both sides, depth
struct CColPoint_41a {
    CColPoint_41a& operator=(const CColPoint_41a& o);
    float d[11];
};
// 0x41aa00 target: ??4CColPoint_41a@@QAEAAU0@ABU0@@Z
CColPoint_41a& CColPoint_41a::operator=(const CColPoint_41a& o) {
    d[0] = o.d[0];
    d[1] = o.d[1];
    d[2] = o.d[2];
    d[4] = o.d[4];
    d[5] = o.d[5];
    d[6] = o.d[6];
    *(short*)&d[8] = *(const short*)&o.d[8];
    ((char*)this)[0x22] = ((const char*)&o)[0x22];
    *(short*)((char*)this + 0x23) = *(const short*)((const char*)&o + 0x23);
    ((char*)this)[0x25] = ((const char*)&o)[0x25];
    d[10] = o.d[10];
    return *this;
}

// 0x41aa60 target: ?Set@CColSphere_41aa60@@QAEXMABUCVector@@@Z
void CColSphere_41aa60::Set(float r, const CVector& c) {
    radius = r;
    center = c;
}

// 0x41aa80 target: ?Set@CColSphere_41aa60@@QAEXMABUCVector@@EEE@Z
void CColSphere_41aa60::Set(float r, const CVector& c, unsigned char m, unsigned char f, unsigned char l) {
    radius = r;
    center = c;
    material = m;
    flag = f;
    light = l;
}

bool SolveQuadratic(float a, float b, float c, float* t1, float* t2); // 0x54ce50
// where the ray from + t * dir meets the sphere (both roots)
// 0x41ab10
void CUnk_419b40_4::Func_41ab10(CUnk_419b40_4* p0, CUnk_419b40_4* p1) {
    field_0 = p0->field_0 + p1->field_0;
    field_4 = p0->field_4 + p1->field_4;
    field_8 = p0->field_8 + p1->field_8;
}

// 0x41ab40
void CUnk_419b40_4::Func_41ab40(CUnk_419b40_4* p0, CUnk_419b40_4* p1) {
    field_0 = p0->field_0 - p1->field_0;
    field_4 = p0->field_4 - p1->field_4;
    field_8 = p0->field_8 - p1->field_8;
}

// 0x41aba0
bool CColSphere_41aa60::IntersectRay(const CVector* from, const CVector* dir, CVector* in, CVector* out) {
    float dx = from->x - center.x, dy = from->y - center.y, dz = from->z - center.z;
    float b = dy * dir->y + dx * dir->x + dz * dir->z;
    float bb = b + b;
    float c = (dz * dz + dx * dx + dy * dy) - radius * radius;
    float t1, t2;
    if (!SolveQuadratic(1.0f, bb, c, &t1, &t2))
        return false;
    in->x = from->x + t1 * dir->x;
    in->y = from->y + dir->y * t1;
    in->z = from->z + t1 * dir->z;
    out->x = from->x + t2 * dir->x;
    out->y = from->y + dir->y * t2;
    out->z = from->z + t2 * dir->z;
    return true;
}

// 0x41acf0
bool CColSphere_41aa60::IsPointWithin(const CVector* p) {
    if ((center.z - p->z) * (center.z - p->z) + (center.y - p->y) * (center.y - p->y) + (center.x - p->x) * (center.x - p->x) < radius * radius)
        return true;
    return false;
}

// 0x41ad60
bool CColSphere_41aa60::IntersectSphere(const CColSphere_41aa60* o) {
    float d = (center.z - o->center.z) * (center.z - o->center.z) + (center.y - o->center.y) * (center.y - o->center.y) + (center.x - o->center.x) * (center.x - o->center.x);
    float r = (o->radius + radius) * (o->radius + radius);
    return r > d;
}

// where the segment a-b enters (in) and leaves (out) the sphere, clipped to the segment
// 0x41add0
bool CColSphere_41aa60::IntersectLine(const CVector* a, const CVector* b, CVector* in, CVector* out) {
    float r = radius;
    float rx = a->x - center.x, ry = a->y - center.y, rz = a->z - center.z;
    CVector d;
    d.x = b->x - a->x;
    d.y = b->y - a->y;
    d.z = b->z - a->z;
    float len = (float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    d.Normalise();
    float k = rx * d.x + ry * d.y + rz * d.z;
    k = k + k;
    float disc = k * k - ((ry * ry + rx * rx + rz * rz) - r * r) * 4.0f;
    if (!(disc >= 0.0f))
        return false;
    float s = (float)sqrt(disc);
    float t2 = (s - k) * 0.5f;
    float t1 = 0.5f * (-k - s);
    if (!(len >= t1))
        return false;
    if (t2 < 0.0f)
        return false;
    *out = *b;
    if (t2 < len) {
        out->x = a->x + d.x * t2;
        out->y = a->y + t2 * d.y;
        out->z = a->z + d.z * t2;
    }
    *in = *a;
    if (!(0.0f >= t1)) {
        in->x = a->x + d.x * t1;
        in->y = a->y + t1 * d.y;
        in->z = d.z * t1 + a->z;
    }
    return true;
}

// ---- written by the second bulk pass (address order) ----

// n rounded up to a multiple of 4
// 0x419d70
int Align4_419d70(int n) { return (n + 3) & ~3; }

// box and sphere, then a deep copy of the data (0x419e70) when this model has data
// 0x41a540 target: ??4CColModel_41a600@@QAEAAU0@ABU0@@Z
CColModel_41a600& CColModel_41a600::operator=(const CColModel_41a600& m) {
    sphere[0] = m.sphere[0];
    sphere[1] = m.sphere[1];
    sphere[2] = m.sphere[2];
    sphere[3] = m.sphere[3];
    box[0] = m.box[0];
    box[1] = m.box[1];
    box[2] = m.box[2];
    box[3] = m.box[3];
    box[4] = m.box[4];
    box[5] = m.box[5];
    if (data)
        ((CColDataFull_419*)data)->Copy((const CColDataFull_419*)m.data);
    return *this;
}

// 0x41a5a0
void CColModel_41a600::AllocateData_41a5a0() {
    flags &= ~2;
    data = (CColData_41a600*)new CColDataCtor_419;
}

// 0x41a730
void CColModel_41a600::AllocateData_41a730(int size) {
    flags |= 2;
    data = (CColData_41a600*)RwMalloc_419(size, 0);
}

// col model pool Delete (0x30-byte slots, see include/Pool.h)
// 0x41a980
void CPoolRaw_41a::Delete_41a980(void* p) {
    int i = ((char*)p - (char*)objects) / 0x30;
    flags[i] |= 0x80;
    if (i < firstFree)
        firstFree = i;
}

// 0x41aac0
void CColDisk::Set(float startRadius, const CVector& start, const CVector& end, float endRadius,
                   unsigned char material, unsigned char flag, unsigned char light) {
    this->startRadius = startRadius;
    this->start = start;
    this->end = end;
    this->endRadius = endRadius;
    this->material = material;
    this->flag = flag;
    this->light = light;
}

// 0x41ab70 target: ??XCVector@@QAEAAU0@M@Z
CVector& CVector::operator*=(float f) {
    x = f * x;
    y = y * f;
    z = f * z;
    return *this;
}

void RequestModel_41b(int id, int flags);            // 0x408b00
void RemoveModel_41b(int id);                        // 0x408cd0
extern CStreamingInfo_407 gStreamingInfo_41b[26316]; // 0x95c8a0
// streaming ids 25000.. are the col files
// 0x41b080
void RequestCol_41b080(int slot, int flags) { RequestModel_41b(slot + 25000, flags); }

// 0x41b0a0
void RemoveCol_41b0a0(int slot) { RemoveModel_41b(slot + 25000); }

// 0x41b0c0
int GetColFlags_41b0c0(int slot) { return gStreamingInfo_41b[slot + 25000].flags; }
