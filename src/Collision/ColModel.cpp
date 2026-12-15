// Boundary: 0x419d70-0x41b080 (one unit): CColData (0x419d70-0x41a480: triangle planes, link slot, vertices, copy) and
// CColModel (0x41a480-0x41b080: allocation, pool). Unproven: objmap medium for CColData, low for CColModel. Name by class.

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
#include "rw_api.h"


// ---- written by the second bulk pass (address order) ----

// n rounded up to a multiple of 4
// 0x419d70
int Align4_419d70(int n) { return (n + 3) & ~3; }


// 0x419d90
CColData::CColData() {
    m_nNumSpheres = 0;
    m_nNumBoxes = 0;
    m_nNumTriangles = 0;
    m_nNoOfLines = 0;
    m_flags &= 0xf8;
    m_pSpheres = 0;
    m_pBoxes = 0;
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
    ColDataFreePlanes(this);
    m_nNoOfLines = 0;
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
    int boxSize = (o->m_flags & 1) ? sizeof(CColDisk) : sizeof(CColLine);
    if (!o->m_nNoOfLines) {
        m_nNoOfLines = 0;
        if (m_pLines) RwFree(m_pLines);
        m_pLines = 0;
    } else {
        if (m_nNoOfLines != o->m_nNoOfLines || (m_flags & 1) != (o->m_flags & 1)) {
            m_nNoOfLines = o->m_nNoOfLines;
            if (m_pLines) RwFree(m_pLines);
            m_pLines = (CColLine*)RwMalloc(m_nNoOfLines * boxSize, 0);
        }
        for (int i = 0; i < m_nNoOfLines; i++)
            memcpy((char*)m_pLines + i * boxSize, (char*)o->m_pLines + i * boxSize, boxSize); // raw: a line or disk selected by the collision flags
    }
    m_flags ^= (m_flags ^ o->m_flags) & 1;
    m_flags ^= (o->m_flags ^ m_flags) & 4;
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
    if (o->m_nNumShadowTriangles && (o->m_flags & 4)) {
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

// box and sphere, then a deep copy of the data (0x419e70) when this model has data
// 0x41a540 target: ??4CColModel@@QAEAAV0@ABV0@@Z
CColModel& CColModel::operator=(const CColModel& m) {
    m_boundSphere = m.m_boundSphere;
    m_vecMin = m.m_vecMin;
    m_vecMax = m.m_vecMax;
    if (m_pColData)
        m_pColData->Copy(m.m_pColData);
    return *this;
}

// 0x41a5a0
void CColModel::AllocateData_41a5a0() {
    m_flags &= ~2;
    m_pColData = new CColData;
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
    m_pColData->m_nNoOfLines = (unsigned char)lines;
    m_pColData->m_nNumBoxes = (short)boxes;
    m_pColData->m_nNumTriangles = (short)tris;
    m_pColData->m_pSpheres = (CColSphere*)(base + 1); // the spheres follow the header
    if (lines) {
        m_pColData->m_pLines = (CColLine*)(raw + o); // raw: line or disk array after the header and spheres
        o += disks ? lines * sizeof(CColDisk) : lines * sizeof(CColLine);
    } else
        m_pColData->m_pLines = 0;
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
    m_pColData->m_flags = (m_pColData->m_flags & ~1) | (disks & 1);
}

// 0x41a730
void CColModel::AllocateData_41a730(int size) {
    m_flags |= 2;
    m_pColData = (CColData*)RwMalloc(size, 0);
}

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
    min = CVector(1.0f, 1.0f, 1.0f);
    max = CVector(-1.0f, -1.0f, -1.0f);
}

// 0x41a8c0
CColModel::CColModel() {
    m_vecMin = CVector(1.0f, 1.0f, 1.0f);
    m_vecMax = CVector(-1.0f, -1.0f, -1.0f);
    m_colSlot = 0;
    m_pColData = 0;
    m_flags = (m_flags & 0xfc) | 4;
}

ObjectPool<CColModel>* gColModelPool; // 0xc018bc name: Android CPools::ms_pColModelPool

// col model pool New (see include/Pool.h)
// 0x41a920 target: ?New@?$ObjectPool@VCColModel@@@@QAEPAVCColModel@@XZ
template CColModel* ObjectPool<CColModel>::New();

// col model pool Delete (0x30-byte slots, see include/Pool.h)
// 0x41a980 target: ?Delete@?$ObjectPool@VCColModel@@@@QAEXPAVCColModel@@@Z
template void ObjectPool<CColModel>::Delete(CColModel*);

// CColModel operator new: from the col model pool
// 0x41a9b0 target: ??2CColModel@@SAPAXI@Z
void* CColModel::operator new(size_t) { return gColModelPool->New(); }

// CColModel operator delete: back to the col model pool
// 0x41a9c0 target: ??3CColModel@@SAXPAX@Z
void CColModel::operator delete(void* p) { gColModelPool->Delete((CColModel*)p); }

// col point copy: position, normal, surface / piece / light of both sides, depth
// 0x41aa00
CColPoint* CColPoint::Assign(const CColPoint* o) {
    point = o->point;
    normal = o->normal;
    *(unsigned short*)&surfaceA = *(const unsigned short*)&o->surfaceA; // sic: copied as one word
    field_22 = o->field_22;
    *(unsigned short*)&surfaceB = *(const unsigned short*)&o->surfaceB; // sic: copied as one word
    field_24[1] = o->field_24[1];
    field_28 = o->field_28;
    return this;
}

// 0x41aa60 target: ?Set@CSphere@@QAEXMABUCVector@@@Z
void CSphere::Set(float r, const CVector& c) {
    m_radius = r;
    m_center = c;
}

// 0x41aa80 target: ?Set@CColSphere@@QAEXMABUCVector@@EEE@Z
void CColSphere::Set(float r, const CVector& c, unsigned char m, unsigned char f, unsigned char l) {
    m_radius = r;
    m_center = c;
    m_Surface.m_nMaterial = m;
    m_Surface.m_nPiece = f;
    m_Surface.m_nLighting = l;
}

bool SolveQuadratic(float a, float b, float c, float* t1, float* t2); // 0x54ce50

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

// 0x41ab10 target: ?Sum@CVector@@QAEXABU1@0@Z

// 0x41ab40 target: ?Difference@CVector@@QAEXABU1@0@Z

// 0x41ab70 target: ??XCVector@@QAEAAU0@M@Z

void RequestModel_408b00(int id, int flags);         // 0x408b00
void StreamingRemoveModel(int id);                     // 0x408cd0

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
    CVector delta = m_center - *p;
    float distanceSquared = delta.MagnitudeSqr();
    float radiusSquared = m_radius * m_radius;
    return distanceSquared < radiusSquared;
}

// 0x41ad60
bool CColSphere::IntersectSphere(const CColSphere* o) {
    CVector delta(m_center.x - o->m_center.x, m_center.y - o->m_center.y, m_center.z - o->m_center.z);
    const float d2 = delta.MagnitudeSqr();
    const float r2 = (m_radius + o->m_radius) * (m_radius + o->m_radius);
    bool intersects = false;
    if (d2 < r2)
        intersects = true;
    return intersects;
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
    float len = sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    d.Normalise();
    float k = rx * d.x + ry * d.y + rz * d.z;
    k = k + k;
    float disc = k * k - ((ry * ry + rx * rx + rz * rz) - r * r) * 4.0f;
    if (!(disc >= 0.0f))
        return false;
    float s = sqrt(disc);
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

// Small out-of-line accessors recovered from retail; original owning type is unestablished.
// 0x41b040
unsigned Func_41b040() { return 0xff; }
