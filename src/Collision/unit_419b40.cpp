#include "Placeable.h"
#include "Box.h"
#include "ColData.h"
#include "ColModel.h"
#include "ColTrianglePlane.h"
#include "Vector.h"
#include <math.h>
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Pool.h"
#include "ColModel_41a.h"
#include "ColDisk.h"
#include "ColSphere.h"
#include "ModelInfo.h"
#include "StreamingInfo_407.h"
#include "DataGlobalsC.h"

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

// collision plugin: constructor / destructor / copy do nothing
// 0x419b40
void* ColPluginConstructCB_419b40(void* obj, int, int) { return obj; }
// 0x419b50
void* ColPluginDestructCB_419b50(void* obj, int, int) { return obj; }
// 0x419b60
void* ColPluginCopy_419b60(void* obj, int, int) { return obj; }

extern char* gColPluginModelInfo_419;                                                // 0x9e0548
void Func_7786f0();                                                                  // 0x7786f0
void Func_778700();                                                                  // 0x778700
int RwStreamRead(void* s, void* buf, int len);                                       // 0x8211e0
void LoadCollisionModel(const void* buf, void* col, const char* name);               // 0x547620
void LoadCollisionModelVer2(const void* buf, int size, void* col, const char* name); // 0x547e90
void LoadCollisionModelVer3(const void* buf, int size, void* col, const char* name); // 0x547ca0
void LoadCollisionModelVer4(const void* buf, int size, void* col, const char* name); // 0x547ab0
void* ColModelNew_41a9b0(size_t); // 0x41a9b0
// collision chunk in a model file (COLL / COL2 / COL3 / COL4), given to the model info being read
// 0x419b70
void* ReadColPlugin_419b70(void* s, int len) {
    Func_7786f0();
    RwStreamRead(s, ((int*)gColPluginBuf), len);
    CColModel* col = (CColModel*)ColModelNew_41a9b0(0x30);
    if (col)
        col->CColModel::CColModel();
    char* body = (char*)((int*)gColPluginBuf) + 0x20;
    int size = ((int*)gColPluginBuf)[1] - 0x18;
    switch (((int*)gColPluginBuf)[0]) {
        case 0x4c4c4f43: LoadCollisionModel(body, col, 0); break;           // "COLL"
        case 0x324c4f43: LoadCollisionModelVer2(body, size, col, 0); break; // "COL2"
        case 0x334c4f43: LoadCollisionModelVer3(body, size, col, 0); break; // "COL3"
        case 0x344c4f43: LoadCollisionModelVer4(body, size, col, 0); break; // "COL4"
        default: LoadCollisionModel(((int*)gColPluginBuf), col, 0); break;
    }
    col->MakeMultipleAlloc();
    ((CModelInfo*)gColPluginModelInfo_419)->SetColModel(col, true);
    *(unsigned short*)(gColPluginModelInfo_419 + 0x12) |= 0x800;
    Func_778700();
    return s;
}

// Rockstar RenderWare plugin 0x253f2fa (no data) with stream callbacks.
// 0x419ce0
void* ColPluginStreamWriteCB_419ce0(void* obj, int, int) { return obj; }

// 0x419d00
bool Func_419d00() {
    gPlugin_9e0544 = Func_7805c0(0, 0x253f2fa, Func_419b40, Func_419b60, Func_419b50);
    Func_780660(0x253f2fa, Func_419b70, Func_419ce0, Func_419cf0);
    return true;
}

void* MemAlloc(size_t size, int hint); // 0x778660

// Allocates a collision model's data block: 0x30-byte header, then spheres (0x14), boxes (0x20, or
// 0x24 with disks), lines (0x1c), vertices (6 bytes, padded to 4) and triangles (8).
void ColDataFreeBlock_414ab0(void* data); // 0x414ab0
void MemFree(void* p);                    // 0x778680
void MemFree(void* p);                    // 0x778680
// 0x419d40
void SetColModelInfo(void* mi) { gColPluginModelInfo_419 = (char*)mi; }

// 0x419d90
CColData::CColData() {
    char* b = (char*)this;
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
static int MaxIndex_419(const void* tris, int n) {
    unsigned short m = 0;
    for (int i = 0; i < n; i++) {
        const unsigned short* t = (const unsigned short*)((const char*)tris + i * 8);
        if (m < t[0]) m = t[0];
        if (m < t[1]) m = t[1];
        if (m < t[2]) m = t[2];
    }
    return (unsigned short)(m + 1);
}
// deep copy of o (arrays reallocated when the counts differ)
// 0x419e70
CColData* CColData::Copy(const CColData* o) {
    if (!o->m_nNumSpheres) {
        m_nNumSpheres = 0;
        if (m_pSpheres) RwFree_419(m_pSpheres);
        m_pSpheres = 0;
    } else {
        if (m_nNumSpheres != o->m_nNumSpheres) {
            m_nNumSpheres = o->m_nNumSpheres;
            if (m_pSpheres) RwFree_419(m_pSpheres);
            m_pSpheres = (CColSphere*)RwMalloc_419(m_nNumSpheres * 0x14, 0);
        }
        for (int i = 0; i < m_nNumSpheres; i++)
            memcpy(((char*)m_pSpheres) + i * 0x14, ((char*)o->m_pSpheres) + i * 0x14, 0x14);
    }
    int boxSize = (o->field_7 & 1) ? 0x24 : 0x20;
    if (!o->field_6) {
        field_6 = 0;
        if (field_10) RwFree_419(field_10);
        field_10 = 0;
    } else {
        if (field_6 != o->field_6 || (field_7 & 1) != (o->field_7 & 1)) {
            field_6 = o->field_6;
            if (field_10) RwFree_419(field_10);
            field_10 = (char*)RwMalloc_419((signed char)field_6 * boxSize, 0);
        }
        for (int i = 0; i < (signed char)field_6; i++)
            memcpy(field_10 + i * boxSize, o->field_10 + i * boxSize, boxSize);
    }
    field_7 ^= (field_7 ^ o->field_7) & 1;
    field_7 ^= (o->field_7 ^ field_7) & 4;
    if (!o->m_nNumBoxes) {
        m_nNumBoxes = 0;
        if (m_pBoxes) RwFree_419(m_pBoxes);
        m_pBoxes = 0;
    } else {
        if (m_nNumBoxes != o->m_nNumBoxes) {
            m_nNumBoxes = o->m_nNumBoxes;
            if (m_pBoxes) RwFree_419(m_pBoxes);
            m_pBoxes = (CColBox*)RwMalloc_419(m_nNumBoxes * 0x1c, 0);
        }
        for (int i = 0; i < m_nNumBoxes; i++)
            ((CColLine_410*)(((char*)m_pBoxes) + i * 0x1c))->Assign((const CColLine_410*)(((char*)o->m_pBoxes) + i * 0x1c));
    }
    if (!o->m_nNumTriangles) {
        m_nNumTriangles = 0;
        if (m_pTriangles) RwFree_419(m_pTriangles);
        m_pTriangles = 0;
        if (m_pVertices) RwFree_419(m_pVertices);
        m_pVertices = 0;
    } else {
        int nv = MaxIndex_419(o->m_pTriangles, o->m_nNumTriangles);
        if (m_pVertices) RwFree_419(m_pVertices);
        if (nv) {
            m_pVertices = RwMalloc_419(nv * 6, 0);
            memcpy(m_pVertices, o->m_pVertices, nv * 6);
        }
        if (m_nNumTriangles != o->m_nNumTriangles) {
            m_nNumTriangles = o->m_nNumTriangles;
            if (m_pTriangles) RwFree_419(m_pTriangles);
            m_pTriangles = (CColTriangle*)RwMalloc_419(m_nNumTriangles * 8, 0);
        }
        memcpy(m_pTriangles, o->m_pTriangles, m_nNumTriangles * 8);
    }
    if (o->m_nNumShadowTriangles && (o->field_7 & 4)) {
        int nv = MaxIndex_419(o->m_pShadowTriangles, o->m_nNumShadowTriangles);
        if (m_pShadowVertices) RwFree_419(m_pShadowVertices);
        if (nv) {
            m_pShadowVertices = RwMalloc_419(nv * 6, 0);
            memcpy(m_pShadowVertices, o->m_pShadowVertices, nv * 6);
        }
        if (m_nNumShadowTriangles != o->m_nNumShadowTriangles) {
            m_nNumShadowTriangles = o->m_nNumShadowTriangles;
            if (m_pShadowTriangles) RwFree_419(m_pShadowTriangles);
            m_pShadowTriangles = RwMalloc_419(m_nNumShadowTriangles * 8, 0);
        }
        memcpy(m_pShadowTriangles, o->m_pShadowTriangles, m_nNumShadowTriangles * 8);
        field_24 = o->field_24;
        return this;
    }
    m_nNumShadowTriangles = 0;
    field_24 = 0;
    if (m_pShadowTriangles) RwFree_419(m_pShadowTriangles);
    m_pShadowTriangles = 0;
    if (m_pShadowVertices) RwFree_419(m_pShadowVertices);
    m_pShadowVertices = 0;
    return this;
}

// a plane per triangle, in one block with room for the planes' link pointer after them (0x41a440)
// 0x41a320
void CColData_414::CalculateTrianglePlanes() {
    char* planes = (char*)MemAlloc((*(short*)(b + 4) * 5 + 5) * 2, 0);
    *(char**)(b + 0x1c) = planes;
    for (int i = 0; i < *(short*)(b + 4); i++)
        ((CColTrianglePlane*)(*(char**)(b + 0x1c) + i * 10))->Set(*(char**)(b + 0x14), *(char**)(b + 0x18) + i * 8);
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
// 0x41a4c0
void CColModel::MakeMultipleAlloc() {
    if (!(m_flags & 2))
        return;
    CColData* d = (CColData*)operator new(0x30);
    if (d)
        memset(d, 0, 0x30); // sic: the original clears the fields one by one (flags too, low 3 bits)
    d->Copy(m_pColData);
    RwFree_419(m_pColData);
    m_flags &= 0xfd;
    m_pColData = d;
}

// 0x41a600
void CColModel::AllocateData(int spheres, int boxes, int lines, int verts, int tris, bool disks) {
    m_flags |= 2;
    int o = spheres * 20 + 0x30;
    int ob = o + (disks ? lines * 36 : lines * 32);
    m_pColData = (CColData*)MemAlloc(((ob + boxes * 28 + verts * 6 + 3) & ~3) + tris * 8, 0);
    char* base = (char*)m_pColData;
    m_pColData->m_nNumSpheres = (short)spheres;
    m_pColData->field_6 = (unsigned char)lines;
    m_pColData->m_nNumBoxes = (short)boxes;
    m_pColData->m_nNumTriangles = (short)tris;
    m_pColData->m_pSpheres = (CColSphere*)(base + 0x30);
    if (lines) {
        m_pColData->field_10 = base + o;
        o += disks ? lines * 36 : lines * 32;
    } else
        m_pColData->field_10 = 0;
    if (boxes) {
        m_pColData->m_pBoxes = (CColBox*)(base + o);
        o += boxes * 28;
    } else
        m_pColData->m_pBoxes = 0;
    if (verts) {
        m_pColData->m_pVertices = base + o;
        o = (verts * 6 + o + 3) & ~3;
    } else
        m_pColData->m_pVertices = 0;
    m_pColData->m_pTriangles = tris ? (CColTriangle*)(base + o) : 0;
    m_pColData->m_pTrianglePlanes = 0;
    m_pColData->field_7 = (m_pColData->field_7 & ~1) | (disks & 1);
}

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

// the col model pool's members, out of line (0x30-byte slots, pool pointer 0xc018bc)
// 0x41a7e0 target: ?IsFreeAt@?$ObjectPool@VCColModel@@@@QAE_NH@Z
template bool ObjectPool<CColModel>::IsFreeAt(int i);
// 0x41a800 target: ?GetId@?$ObjectPool@VCColModel@@@@QAEHH@Z
template int ObjectPool<CColModel>::GetId(int i);
// 0x41a820 target: ?SetFreeAt@?$ObjectPool@VCColModel@@@@QAEXH_N@Z
template void ObjectPool<CColModel>::SetFreeAt(int i, bool v);
// 0x41a850 target: ?SetIdAt@?$ObjectPool@VCColModel@@@@QAEXHE@Z
template void ObjectPool<CColModel>::SetIdAt(int i, unsigned char id);

// 0x41a870
CBox::CBox() {
    min.x = 1.0f;
    min.y = 1.0f;
    max.x = -1.0f;
    min.z = 1.0f;
    max.y = -1.0f;
    max.z = -1.0f;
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

extern ObjectPool<CColModel>* gColModelPool_c018bc; // 0xc018bc
// col model pool New (see include/Pool.h)
// 0x41a920 target: ?New@?$ObjectPool@VCColModel@@@@QAEPAVCColModel@@XZ
template CColModel* ObjectPool<CColModel>::New();

// CColModel operator new: from the col model pool
// 0x41a9b0
void* ColModelNew_41a9b0(size_t) { return gColModelPool_c018bc->New(); }

// CColModel operator delete: back to the col model pool
// 0x41a9c0
void ColModelDelete(void* p) { gColModelPool_c018bc->Delete((CColModel*)p); }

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

// 0x41aa60 target: ?Set@CColSphere@@QAEXMABUCVector@@@Z
void CColSphere::Set(float r, const CVector& c) {
    m_radius = r;
    m_center = c;
}

// 0x41aa80 target: ?Set_41aa80@CColSphere@@QAEXMABUCVector@@EEE@Z
void CColSphere::Set_41aa80(float r, const CVector& c, unsigned char m, unsigned char f, unsigned char l) {
    m_radius = r;
    m_center = c;
    m_Surface.m_nMaterial = m;
    m_Surface.m_nPiece = f;
    m_Surface.m_nLighting = l;
}

bool SolveQuadratic(float a, float b, float c, float* t1, float* t2); // 0x54ce50
// where the ray from + t * dir meets the sphere (both roots)
// 0x41ab10
void CVector::Func_41ab10(CVector* p0, CVector* p1) {
    x = p0->x + p1->x;
    y = p0->y + p1->y;
    z = p0->z + p1->z;
}

// 0x41ab40
void CVector::Func_41ab40(CVector* p0, CVector* p1) {
    x = p0->x - p1->x;
    y = p0->y - p1->y;
    z = p0->z - p1->z;
}

// 0x41aba0
bool CColSphere::IntersectRay(const CVector* from, const CVector* dir, CVector* in, CVector* out) {
    float dx = from->x - m_center.x, dy = from->y - m_center.y, dz = from->z - m_center.z;
    float b = dy * dir->y + dx * dir->x + dz * dir->z;
    float bb = b + b;
    float c = (dz * dz + dx * dx + dy * dy) - m_radius * m_radius;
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
bool CColSphere::IsPointWithin(const CVector* p) {
    if ((m_center.z - p->z) * (m_center.z - p->z) + (m_center.y - p->y) * (m_center.y - p->y) + (m_center.x - p->x) * (m_center.x - p->x) < m_radius * m_radius)
        return true;
    return false;
}

// 0x41ad60
bool CColSphere::IntersectSphere(const CColSphere* o) {
    float d = (m_center.z - o->m_center.z) * (m_center.z - o->m_center.z) + (m_center.y - o->m_center.y) * (m_center.y - o->m_center.y) + (m_center.x - o->m_center.x) * (m_center.x - o->m_center.x);
    float r = (o->m_radius + m_radius) * (o->m_radius + m_radius);
    return r > d;
}

// where the segment a-b enters (in) and leaves (out) the sphere, clipped to the segment
// 0x41add0
bool CColSphere::IntersectLine(const CVector* a, const CVector* b, CVector* in, CVector* out) {
    float r = m_radius;
    float rx = a->x - m_center.x, ry = a->y - m_center.y, rz = a->z - m_center.z;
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
// 0x41a540 target: ??4CColModel@@QAEAAV0@ABV0@@Z
CColModel& CColModel::operator=(const CColModel& m) {
    m_boundSphereCenter.x = m.m_boundSphereCenter.x;
    m_boundSphereCenter.y = m.m_boundSphereCenter.y;
    m_boundSphereCenter.z = m.m_boundSphereCenter.z;
    m_boundSphereRadius = m.m_boundSphereRadius;
    m_vecMin.x = m.m_vecMin.x;
    m_vecMin.y = m.m_vecMin.y;
    m_vecMin.z = m.m_vecMin.z;
    m_vecMax.x = m.m_vecMax.x;
    m_vecMax.y = m.m_vecMax.y;
    m_vecMax.z = m.m_vecMax.z;
    if (m_pColData)
        m_pColData->Copy(m.m_pColData);
    return *this;
}

// 0x41a5a0
void CColModel::AllocateData_41a5a0() {
    m_flags &= ~2;
    m_pColData = new CColData;
}

// 0x41a730
void CColModel::AllocateData_41a730(int size) {
    m_flags |= 2;
    m_pColData = (CColData*)RwMalloc_419(size, 0);
}

// col model pool Delete (0x30-byte slots, see include/Pool.h)
// 0x41a980 target: ?Delete@?$ObjectPool@VCColModel@@@@QAEXPAVCColModel@@@Z
template void ObjectPool<CColModel>::Delete(CColModel*);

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
// streaming ids 25000.. are the col files
// 0x41b080
void RequestCol_41b080(int slot, int flags) { RequestModel_41b(slot + 25000, flags); }

// 0x41b0a0
void RemoveCol_41b0a0(int slot) { RemoveModel_41b(slot + 25000); }

// 0x41b0c0
int GetColFlags_41b0c0(int slot) { return gStreamingInfo[slot + 25000].flags; }
