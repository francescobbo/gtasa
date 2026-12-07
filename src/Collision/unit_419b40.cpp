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

// Unit 0x419b40-0x41b0e0 (split from unit_40418d.cpp; start: medium objmap boundary): collision RW plugin,
// col model data, col model pool.
typedef void* (*PluginCB)(void* obj, int offset, int size);
int Func_7805c0(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x7805c0 (RenderWare)
int Func_780660(unsigned id, void* read, void* write, void* getSize);                // 0x780660 (RenderWare)
void* ColPluginCopy(void*, int, int);                                                  // 0x419b60
void* ColPluginDestructCB(void*, int, int);                                                  // 0x419b50
void Func_419cf0();                                                                  // 0x419cf0
int gPlugin_9e0544; // 0x9e0544
void ColDataFreePlanes_414ab0(CColData* d);                                          // (unit_40ff50.cpp)

// collision plugin: constructor / destructor / copy do nothing
// 0x419b40
void* ColPluginConstructCB_419b40(void* obj, int, int) { return obj; }
// 0x419b50
void* ColPluginDestructCB(void* obj, int, int) { return obj; }
// 0x419b60
void* ColPluginCopy(void* obj, int, int) { return obj; }

CBaseModelInfo* gColPluginModelInfo_419; // 0x9e0548
void Func_7786f0();                                                                  // 0x7786f0
void Func_778700();                                                                  // 0x778700
int RwStreamRead(void* s, void* buf, int len);                                       // 0x8211e0
// collision chunk in a model file (COLL / COL2 / COL3 / COL4), given to the model info being read
// 0x419b70
void* ReadColPlugin(void* s, int len) {
    Func_7786f0();
    CColFileHeader* buf = (CColFileHeader*)gColPluginBuf.bytes;
    RwStreamRead(s, buf, len);
    CColModel* col = new CColModel;
    char* body = buf->body; // after the chunk's file header (tag, size, name, model id)
    int size = buf->size - 0x18;
    switch (buf->tag) {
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
void* ColPluginStreamWriteCB(void* obj, int, int) { return obj; }

// 0x419d00
bool Func_419d00() {
    gPlugin_9e0544 = Func_7805c0(0, 0x253f2fa, ColPluginConstructCB_419b40,ColPluginCopy, ColPluginDestructCB);
    Func_780660(0x253f2fa, ReadColPlugin, ColPluginStreamWriteCB, Func_419cf0);
    return true;
}

// Allocates a collision model's data block: 0x30-byte header, then spheres (0x14), boxes (0x20, or
// 0x24 with disks), lines (0x1c), vertices (6 bytes, padded to 4) and triangles (8).
void ColDataFreePlanes(void* data); // 0x414ab0
// 0x419d40
void SetColModelInfo(CClumpModelInfo* mi) { gColPluginModelInfo_419 = (CBaseModelInfo*)mi; }

// 0x419d90
CColData::CColData() {
    field_7 &= 0xf8;
    m_nNumSpheres = 0;
    m_nNumBoxes = 0;
    m_nNumTriangles = 0;
    field_6 = 0;
    field_8 = 0;
    field_c = 0;
    m_pLines = 0;
    m_pVertices = 0;
    m_pTriangles = 0;
    m_pTrianglePlanes = 0;
    m_nNumShadowTriangles = 0;
    m_nNumShadowVertices = 0;
    m_pShadowVertices = 0;
    m_pShadowTriangles = 0;
}

// frees the arrays of separately allocated collision data
// 0x419dc0
void CColData::RemoveVolumes() {
    if (m_pSpheres) RwFree(m_pSpheres);
    if (m_pLines) RwFree(m_pLines);
    if (m_pBoxes) RwFree(m_pBoxes);
    if (m_pVertices) RwFree(m_pVertices);
    if (m_pTriangles) RwFree(m_pTriangles);
    if (m_pShadowTriangles) RwFree(m_pShadowTriangles);
    if (m_pShadowVertices) RwFree(m_pShadowVertices);
    ColDataFreePlanes_414ab0(this);
    field_6 = 0;
    m_pSpheres = 0;
    m_pLines = 0;
    m_pBoxes = 0;
    m_pVertices = 0;
    m_pTriangles = 0;
    m_pShadowTriangles = 0;
    m_pShadowVertices = 0;
    m_nNumSpheres = 0;
    m_nNumBoxes = 0;
    m_nNumTriangles = 0;
}

static int MaxIndex_419(const CColTriangle* tris, int n) {
    unsigned short m = 0;
    for (int i = 0; i < n; i++) {
        const CColTriangle* t = &tris[i];
        if (m < t->m_vertices[0]) m = t->m_vertices[0];
        if (m < t->m_vertices[1]) m = t->m_vertices[1];
        if (m < t->m_vertices[2]) m = t->m_vertices[2];
    }
    return (unsigned short)(m + 1);
}
// deep copy of o (arrays reallocated when the counts differ)
// 0x419e70
CColData* CColData::Copy(const CColData* o) {
    if (!o->m_nNumSpheres) {
        m_nNumSpheres = 0;
        if (m_pSpheres) RwFree(m_pSpheres);
        m_pSpheres = 0;
    } else {
        if (m_nNumSpheres != o->m_nNumSpheres) {
            m_nNumSpheres = o->m_nNumSpheres;
            if (m_pSpheres) RwFree(m_pSpheres);
            m_pSpheres = (CColSphere*)RwMalloc(m_nNumSpheres * sizeof(CColSphere), 0);
        }
        for (int i = 0; i < m_nNumSpheres; i++)
            memcpy(m_pSpheres + i, o->m_pSpheres + i, sizeof(CColSphere));
    }
    int boxSize = (o->field_7 & 1) ? sizeof(CColDisk) : sizeof(CColLine);
    if (!o->field_6) {
        field_6 = 0;
        if (field_10) RwFree(field_10);
        field_10 = 0;
    } else {
        if (field_6 != o->field_6 || (field_7 & 1) != (o->field_7 & 1)) {
            field_6 = o->field_6;
            if (field_10) RwFree(field_10);
            field_10 = (char*)RwMalloc((signed char)field_6 * boxSize, 0);
        }
        for (int i = 0; i < (signed char)field_6; i++)
            memcpy(field_10 + i * boxSize, o->field_10 + i * boxSize, boxSize);
    }
    field_7 ^= (field_7 ^ o->field_7) & 1;
    field_7 ^= (o->field_7 ^ field_7) & 4;
    if (!o->m_nNumBoxes) {
        m_nNumBoxes = 0;
        if (m_pBoxes) RwFree(m_pBoxes);
        m_pBoxes = 0;
    } else {
        if (m_nNumBoxes != o->m_nNumBoxes) {
            m_nNumBoxes = o->m_nNumBoxes;
            if (m_pBoxes) RwFree(m_pBoxes);
            m_pBoxes = (CColBox*)RwMalloc(m_nNumBoxes * sizeof(CColBox), 0);
        }
        for (int i = 0; i < m_nNumBoxes; i++)
            m_pBoxes[i].Assign(&o->m_pBoxes[i]);
    }
    if (!o->m_nNumTriangles) {
        m_nNumTriangles = 0;
        if (m_pTriangles) RwFree(m_pTriangles);
        m_pTriangles = 0;
        if (m_pVertices) RwFree(m_pVertices);
        m_pVertices = 0;
    } else {
        int nv = MaxIndex_419(o->m_pTriangles, o->m_nNumTriangles);
        if (m_pVertices) RwFree(m_pVertices);
        if (nv) {
            m_pVertices = RwMalloc(nv * sizeof(CCompressedVector), 0);
            memcpy(m_pVertices, o->m_pVertices, nv * sizeof(CCompressedVector));
        }
        if (m_nNumTriangles != o->m_nNumTriangles) {
            m_nNumTriangles = o->m_nNumTriangles;
            if (m_pTriangles) RwFree(m_pTriangles);
            m_pTriangles = (CColTriangle*)RwMalloc(m_nNumTriangles * sizeof(CColTriangle), 0);
        }
        memcpy(m_pTriangles, o->m_pTriangles, m_nNumTriangles * sizeof(CColTriangle));
    }
    if (o->m_nNumShadowTriangles && (o->field_7 & 4)) {
        int nv = MaxIndex_419((const CColTriangle*)o->m_pShadowTriangles, o->m_nNumShadowTriangles);
        if (m_pShadowVertices) RwFree(m_pShadowVertices);
        if (nv) {
            m_pShadowVertices = RwMalloc(nv * sizeof(CCompressedVector), 0);
            memcpy(m_pShadowVertices, o->m_pShadowVertices, nv * sizeof(CCompressedVector));
        }
        if (m_nNumShadowTriangles != o->m_nNumShadowTriangles) {
            m_nNumShadowTriangles = o->m_nNumShadowTriangles;
            if (m_pShadowTriangles) RwFree(m_pShadowTriangles);
            m_pShadowTriangles = RwMalloc(m_nNumShadowTriangles * sizeof(CColTriangle), 0);
        }
        memcpy(m_pShadowTriangles, o->m_pShadowTriangles, m_nNumShadowTriangles * 8);
        m_nNumShadowVertices = o->m_nNumShadowVertices;
        return this;
    }
    m_nNumShadowTriangles = 0;
    m_nNumShadowVertices = 0;
    if (m_pShadowTriangles) RwFree(m_pShadowTriangles);
    m_pShadowTriangles = 0;
    if (m_pShadowVertices) RwFree(m_pShadowVertices);
    m_pShadowVertices = 0;
    return this;
}

// a plane per triangle, in one block with room for the planes' link pointer after them (0x41a440): the padding to
// the pointer's alignment, the pointer, and 3 more bytes (10 in all for the original's 32-bit pointer)
// 0x41a320
void CColData::CalculateTrianglePlanes() {
    char* planes = (char*)RwMalloc((short)m_nNumTriangles * sizeof(CColTrianglePlane) + (sizeof(void*) - 1) +
                                       sizeof(CLinkNode<CColData*>*) + 3,
                                   0);
    m_pTrianglePlanes = planes;
    for (int i = 0; i < (short)m_nNumTriangles; i++)
        ((CColTrianglePlane*)m_pTrianglePlanes + i)->Set((CCompressedVector*)m_pVertices, m_pTriangles + i);
}

// vertex i (+0x14, 3 shorts of 1/128)
// 0x41a380
void CColData::GetVertex(CVector* out, int i) {
    CCompressedVector* v = (CCompressedVector*)m_pVertices + i;
    float s = 0.0078125;
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

// vertex i of the second (shadow) mesh (+0x28, 3 shorts of 1/128)
// 0x41a3d0
void CColData::GetShadowVertex(CVector* out, int i) {
    CCompressedVector* v = (CCompressedVector*)m_pShadowVertices + i;
    float s = 0.0078125;
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

void RwFree(void* p); // 0x778680
// 0x41a420
void CColData::RemoveTrianglePlanes() {
    if (m_pTrianglePlanes)
        RwFree(m_pTrianglePlanes);
    m_pTrianglePlanes = 0;
}

// the planes' link pointer, in the pointer-aligned slot after the last plane
static inline CLinkNode<CColData*>** LinkSlot_41a(void* planes, short n) {
    return (CLinkNode<CColData*>**)(((uintptr_t)((char*)planes + n * sizeof(CColTrianglePlane)) + sizeof(void*) - 1) &
                                    ~(uintptr_t)(sizeof(void*) - 1));
}

// 0x41a440
void CColData::SetLinkPtr(CLinkNode<CColData*>* n) { *LinkSlot_41a(m_pTrianglePlanes, (short)m_nNumTriangles) = n; }

// 0x41a460
CLinkNode<CColData*>* CColData::GetLinkPtr() { return *LinkSlot_41a(m_pTrianglePlanes, (short)m_nNumTriangles); }

// 0x41a480
CColModel::~CColModel() {
    if (!(m_flags & 4) || !m_pColData)
        return;
    if (m_flags & 2) {
        ColDataFreePlanes(m_pColData);
        RwFree(m_pColData);
        return;
    }
    m_pColData->RemoveVolumes();
    ::operator delete(m_pColData);
}

// data allocated in one block (flag 2) becomes separately allocated arrays
// 0x41a4c0
void CColModel::MakeMultipleAlloc() {
    if (!(m_flags & 2))
        return;
    CColData* d = new CColData; // the constructor clears every field, flags bits 0-2 too
    d->Copy(m_pColData);
    RwFree(m_pColData);
    m_flags &= 0xfd;
    m_pColData = d;
}

// 0x41a600
void CColModel::AllocateData(int spheres, int boxes, int lines, int verts, int tris, bool disks) {
    m_flags |= 2;
    int o = spheres * sizeof(CColSphere) + sizeof(CColData);
    int ob = o + (disks ? lines * sizeof(CColDisk) : lines * sizeof(CColLine));
    char* raw = (char*)RwMalloc(((ob + boxes * sizeof(CColBox) + verts * sizeof(CCompressedVector) + 3) & ~3) +
                                    tris * sizeof(CColTriangle),
                                0);
    m_pColData = (CColData*)raw;
    CColData* base = m_pColData;
    m_pColData->m_nNumSpheres = (short)spheres;
    m_pColData->field_6 = (unsigned char)lines;
    m_pColData->m_nNumBoxes = (short)boxes;
    m_pColData->m_nNumTriangles = (short)tris;
    m_pColData->m_pSpheres = (CColSphere*)(base + 1); // the spheres follow the header
    if (lines) {
        m_pColData->field_10 = raw + o;
        o += disks ? lines * sizeof(CColDisk) : lines * sizeof(CColLine);
    } else
        m_pColData->field_10 = 0;
    if (boxes) {
        // raw: the arrays sit one after the other in the one block allocated for the collision data
        m_pColData->m_pBoxes = (CColBox*)(raw + o);
        o += boxes * sizeof(CColBox);
    } else
        m_pColData->m_pBoxes = 0;
    if (verts) {
        m_pColData->m_pVertices = raw + o;
        o = (verts * sizeof(CCompressedVector) + o + 3) & ~3;
    } else
        m_pColData->m_pVertices = 0;
    // raw: the same block
    m_pColData->m_pTriangles = tris ? (CColTriangle*)(raw + o) : 0;
    m_pColData->m_pTrianglePlanes = 0;
    m_pColData->field_7 = (m_pColData->field_7 & ~1) | (disks & 1);
}

void ColDataFreePlanes(void* d); // 0x414ab0
// frees the collision data (+0x2c): one block, or the separate arrays
// 0x41a750
void CColModel::RemoveCollisionVolumes() {
    if (!m_pColData)
        return;
    if (m_flags & 2) {
        ColDataFreePlanes(m_pColData);
        RwFree(m_pColData);
        m_pColData = 0;
        return;
    }
    m_pColData->RemoveVolumes();
    ::operator delete(m_pColData);
    m_pColData = 0;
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
CBoundingBox::CBoundingBox() {
    min.x = 1.0f;
    min.y = 1.0f;
    max.x = -1.0f;
    min.z = 1.0f;
    max.y = -1.0f;
    max.z = -1.0f;
}

// 0x41a8c0
CColModel::CColModel() {
    m_vecMin.x = 1.0f;
    m_vecMin.y = 1.0f;
    m_vecMin.z = 1.0f;
    m_vecMax.x = -1.0f;
    m_vecMax.y = -1.0f;
    m_colSlot = 0;
    m_pColData = 0;
    m_vecMax.z = -1.0f;
    m_flags = (m_flags & 0xfc) | 4;
}

ObjectPool<CColModel>* gColModelPool_c018bc; // 0xc018bc
// col model pool New (see include/Pool.h)
// 0x41a920 target: ?New@?$ObjectPool@VCColModel@@@@QAEPAVCColModel@@XZ
template CColModel* ObjectPool<CColModel>::New();

// CColModel operator new: from the col model pool
// 0x41a9b0 target: ??2CColModel@@SAPAXI@Z
void* CColModel::operator new(size_t) { return gColModelPool_c018bc->New(); }

// CColModel operator delete: back to the col model pool
// 0x41a9c0 target: ??3CColModel@@SAXPAX@Z
void CColModel::operator delete(void* p) { gColModelPool_c018bc->Delete((CColModel*)p); }

// col point copy: position, normal, surface / piece / light of both sides, depth
// 0x41aa00
CColPoint* CColPoint::Assign(const CColPoint* o) {
    point.x = o->point.x;
    point.y = o->point.y;
    point.z = o->point.z;
    normal.x = o->normal.x;
    normal.y = o->normal.y;
    normal.z = o->normal.z;
    surfaceA = o->surfaceA;   // surfaceA, field_21 (the original copies both bytes as one short)
    field_21 = o->field_21;
    field_22 = o->field_22;
    surfaceB = o->surfaceB;       // surfaceB, field_24[0] (the original copies both bytes as one short)
    field_24[0] = o->field_24[0];
    field_24[1] = o->field_24[1];
    field_28 = o->field_28;
    return this;
}

// 0x41aa60 target: ?Set@CSphere@@QAEXMABUCVector@@@Z
void CSphere::Set(float r, const CVector& c) {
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
void CVector::Sum(CVector* p0, CVector* p1) {
    x = p0->x + p1->x;
    y = p0->y + p1->y;
    z = p0->z + p1->z;
}

// 0x41ab40
void CVector::Difference(CVector* p0, CVector* p1) {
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
    m_pColData = (CColData*)RwMalloc(size, 0);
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

void RequestModel_408b00(int id, int flags);         // 0x408b00
void RemoveModel_408cd0(int id);                     // 0x408cd0
// streaming ids 25000.. are the col files
// 0x41b080
void RequestCol_41b080(int slot, int flags) { RequestModel_408b00(slot + 25000, flags); }

// 0x41b0a0
void RemoveCol_41b0a0(int slot) { RemoveModel_408cd0(slot + 25000); }

// 0x41b0c0
int GetColFlags_41b0c0(int slot) { return gStreamingInfo[slot + 25000].flags; }
