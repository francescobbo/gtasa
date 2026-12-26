// Boundary: unproven: objmap low confidence (0x40fb50-0x4137f0 floating, cut by affinity); theme: collision tests
// (sphere/line/box/triangle, sweeps, col-model line of sight) with col accessors and template instances. Kept as one file.
#include "Common.h"
#include "StoredCollPoly.h"
#include "Box.h"
#include "tasks/TaskSimpleClasses.h"
#include "DataGlobals.h"
#include "ColVariant.h"
#include "ColPackedData.h"
#include "ColShortTag.h"
#include "SphereSweepCandidate.h"
#include "tasks/TaskComplexClasses.h"
#include "Ped.h"
#include "TaskManager.h"
#include "SurfaceInfos.h"
#include "Camera.h"
#include "Task.h"
#include "Vector.h"
#include <math.h>
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Pool.h"
#include "ColData.h"
#include "ColLine.h"
#include "ColDisk.h"
#include "ColBox.h"
#include "ColTriangle.h"
#include "ColTrianglePlane.h"
#include "ColFaceGroup.h"
#include "ColPoint.h"
#include "CollisionTests.h"
#include "ColSphere.h"
#include "CompressedVector.h"
#include "Automobile.h"
#include "Bike.h"
#include "PedIntelligence.h"
#include "Matrix.h"
#include "ColModel.h"
#include "BaseModelInfo.h"
#include "Sector.h"
#include "World.h"
#include <new> // the CLinkList Init / Shutdown here call operator new[] / delete[] (??_U 0x852ef2, ??_V 0x8533b5)
#include "ColStore.h"
#include "FindPlayer.h"
#include "IplStore.h"
#include "Streaming.h"
// Ownership inferred from monotone .bss order between surrounding globals.
bool CCollision::bCamCollideWithVehicles = true; // 0x914117
bool CCollision::bCamCollideWithObjects = true; // 0x91411c
bool CCollision::bCamCollideWithBuildings = true; // 0x91411d
bool CCollision::bCamCollideWithPeds = true; // 0x91411e
float CCollision::relVelCamCollisionVehiclesSqr = 0.010000001f; // 0x914120

unsigned char gTopSphereCastTest; // 0x9dd15d
CLinkList<CColData*> gColDataPlanesList; // 0x9dd494

// Unit 0x40ff50-0x419b40 (split from Core/Rect.cpp; start: low objmap boundary, behaviour agrees):
// collision helpers (box, line, plane link lists); most of the range is unwritten.
// ---- Collision model helpers (layout from the code below; names from behaviour).


int gCollisionInMemory; // 0x9dd14c (CCollision::Init)
// the sphere against a box (min, max, surface +0x18, light +0x1a): the box point nearest the centre, if
// within the radius and nearer than *minDistSq, fills the col point (normal from it to the centre, depth)
int gNumLineSphereTests; // 0x9dd148 (+2 per hit)
__declspec(noinline) void Func_410850(const float* box, const float* line, CColPoint* cp); // 0x410850
int gNumTempEntities_9dd154; // 0x9dd154
CEntity* gTempEntities_9dd118[10]; // 0x9dd118
float gPedRadius_93f208 = 1.0f; // 0x93f208
int g_9dd108; // 0x9dd108
int g_9dd10c; // 0x9dd10c
int g_9dd110; // 0x9dd110
int g_9dd114; // 0x9dd114
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_CollisionTests = 0.0004f; // 0x914130
unsigned gStoredTriGuard_9dd590; // 0x9dd590 init guard of the function static below
bool ProcessLineSphere(const float* line, const char* sphere, CColPoint* cp, float* minT);                                                     // 0x411500 (alias)
CStoredCollPoly gStoredTri_9dd564; // 0x9dd564
struct CColTriangle;
int gSweepListCount; // 0x9dd150 records in the sweep list
char g_9dd15c_4196; // 0x9dd15c
CSphereSweepCandidate* gColBufB_9dd144; // 0x9dd144
int gSkipCount_9e053c; // 0x9e053c
CEntity* gSkipEntity_9e0540; // 0x9e0540
int gSkipFrames_914138 = 30; // 0x914138
CSphereSweepCandidate* gColBufA_9dd140; // 0x9dd140
float gSweepEpsilon_914118 = 0.001f; // 0x914118
// 0x899000 target: ??__EgGameAccelerationConstX10_CollisionTests@@YAXXZ
float gGameAccelerationConstX10_CollisionTests = gGameAccelerationConst_CollisionTests * 10.0; // 0x9dd160

// 0x40ffa0
void CBox::Set(const CVector& mn, const CVector& mx) {
    min = mn;
    max = mx;
}

// min / max swapped per axis where inverted
// 0x40ffd0
void CBox::Recalc() {
    if (min.x > max.x) {
        float t = min.x;
        min.x = max.x;
        max.x = t;
    }
    if (min.y > max.y) {
        float t = min.y;
        min.y = max.y;
        max.y = t;
    }
    if (min.z > max.z) {
        float t = min.z;
        min.z = max.z;
        max.z = t;
    }
}

// 0x410080
CColBox* CColBox::Assign(const CColBox* o) {
    m_min = o->m_min;
    m_max = o->m_max;
    *(short*)&m_Surface = *(const short*)&o->m_Surface; // sic: one 16-bit move over m_nMaterial and m_nPiece (0x410080 matches)
    m_Surface.m_nLighting = o->m_Surface.m_nLighting;
    return this;
}

// 0x4100c0
void CColLine::Set(const CVector& a_, const CVector& b_) {
    start = a_;
    end = b_;
}

// 0x410140
float Func_410140(float a0) { return (a0 * a0); }

// 0x410180
float Func_410180(short a0) { return (float)(a0 * 0.0078125); }

// 0x4101e0
float Func_4101e0(short a0) { return (float)(a0 * 0.000244140625); }

// the count at +0 is sign-extended by the original getter
// 0x410310
int CColData::GetNumSpheres() { return (short)m_nNumSpheres; }

// 0x410320
CColSphere* CColData::GetSphere(int i) { return m_pSpheres + i; }

// 0x410380
int CColVariant::Func_410380(int a0) { return field_18 - (a0 * 8 - a0 + (a0 * 8 - a0) + (a0 * 8 - a0 + (a0 * 8 - a0))) - 32; }

// 0x4103b0
void CColLine::Func_4103b0(CColLine* p0) {
    start = p0->start;
}

// copies p0's start into end (the asm reads +0x0 of p0 for both)
// 0x4103e0
void CColLine::Func_4103e0(CColLine* p0) {
    end = p0->start;
}

// 0x410440
void CColPackedData::Func_410440(CColPackedData* p0) {
    field_20 = p0->field_0;
    field_22 = p0->field_2;
}

// 0x410490
void CColVariant::Func_410490(char a0) { field_21 = a0; }

// 0x4104e0
void CColVariant::Func_4104e0(char a0) { field_23 = a0; }

// 0x4104f0
void CColVariant::Func_4104f0(char a0) { field_24 = a0; }

// 0x410500
void CColVariant::Func_410500(char a0) { field_25 = a0; }

// 0x410510
void CColVariant::Func_410510(float a0) { field_28 = a0; }

// 0x410530
bool CColVariant::Func_410530(int a0) {
    field_4 = a0;
    field_0 = 0;
    return true;
}

// 0x410550
bool CColShortTag::Func_410550(short a0) {
    field_8 = a0;
    field_0 = 1;
    return true;
}

// 0x410570
bool CColShortTag::Func_410570(short a0) {
    field_a = a0;
    field_0 = 2;
    return true;
}

// 0x410590
bool CColVariant::Func_410590(short a0) {
    field_c = a0;
    field_0 = 3;
    return true;
}

// 0x410640
void CColVariant::Func_410640(unsigned char a0) { field_1c_b7 = a0; }

// 0x4103a0
int CColVariant::Func_4103a0() { return field_2c; }

// 0x410520
float CColVariant::Func_410520() { return field_28; }

// 0x410660
unsigned CColVariant::Func_410660() { return field_1c_b7; }

// 0x4105b0 target: ??0CMatrix@@QAE@XZ

// 0x410680
float CColPackedData::Func_410680() { return (float)(field_4 * 0.000244140625); }

// 0x4106a0
float CColPackedData::Func_4106a0() { return (float)(field_6 * 0.0078125); }

// 0x411b30
bool Func_411b30(const float* a0, const float* a1) { return TestLineBox(a0, a1); }

// 0x4148a0 target: ?Insert@?$CLinkList@PAVCColData@@@@QAEPAU?$CLinkNode@PAVCColData@@@@ABQAVCColData@@@Z
template CLinkNode<CColData*>* CLinkList<CColData*>::Insert(CColData* const&);

// 0x4100f0 target: ??0CColLine@@QAE@ABUCVector@@0@Z
CColLine::CColLine(const CVector& a_, const CVector& b_) {
    start = a_;
    end = b_;
}

// 0x410120
CMatrixLink* CPlaceable::GetMatrix() {
    if (!m_matrix) {
        AllocateMatrix();
        m_placement.UpdateMatrix(m_matrix);
    }
    return m_matrix;
}

// 0x410150 target: ?DotProduct@@YAMABUCVector@@0@Z

// 0x410200 target: ??H@YA?AUCVector@@ABU0@0@Z

// 0x410240 target: ??G@YA?AUCVector@@ABU0@0@Z

// 0x410280 target: ??D@YA?AUCVector@@MABU0@@Z


// 0x4102e0 target: ??K@YA?AUCVector@@ABU0@M@Z
CVector operator/(const CVector& v, float f) {
    f = 1.0f / f;
    CVector r;
    r.x = f * v.x;
    r.y = f * v.y;
    r.z = f * v.z;
    return r;
}

// compressed vector (shorts, 1/128 units) to floats
// 0x4101a0
void UncompressVector(CVector* out, const short* in) {
    out->x = in[0] * 0.0078125;
    out->y = in[1] * 0.0078125;
    out->z = in[2] * 0.0078125;
}

// with flag 2 (+7) the dword before the array at +0x18, else 0
// 0x410340
int CColData::GetNumFaceGroups() {
    if (m_flags & 2)
        return GetFaceGroupTail()->count;
    return 0;
}

// 0x410400
CVector* CColPoint::Func_410400() { return &normal; }

// 0x410410 target: ??_0CVector@@QAEAAU0@M@Z

// 0x410480
void CColPoint::Func_410480(char v) { surfaceA = v; }

// 0x410780
void Func_410780() {}

// spheres (centre, radius) overlap
// 0x410630
unsigned CMatrix::Func_410630() { return field_1c & 1; }

// 0x4107d0
int TestSphereSphere_4107d0(const float* a, const float* b) {
    CVector d(a[0] - b[0], a[1] - b[1], a[2] - b[2]);
    float r = a[3] + b[3];
    float dd = d.MagnitudeSqr();
    float rr = r * r;
    if (dd < rr)
        return 1;
    return 0;
}

// sphere (centre, radius) overlaps the box (min, max)
// 0x4109f0
bool TestSphereBox(const float* s, const float* b) {
    if (s[0] + s[3] < b[0] || s[0] - s[3] > b[3])
        return false;
    // Keep these locals at their first use to match the x87 load order for Y and Z.
    const float radius = s[3];
    if (radius + s[1] < b[1] || s[1] - s[3] > b[4])
        return false;
    const float& z = s[2];
    if (z + s[3] < b[2] || z - s[3] > b[5])
        return false;
    return true;
}

// 0x410a70
bool ProcessSphereBox(const float* s, const CColBox* box, CColPoint* cp, float* minDistSq) {
    const float* b = &box->m_min.x; // m_min and m_max (0xc bytes each) are contiguous: b[0..2] min, b[3..5] max
    CVector nearP;
    float* np = &nearP.x;
    for (int a = 0; a < 3; a++) {
        if (b[a] > s[a] + s[3] || b[3 + a] < s[a] - s[3])
            return false;
        if (s[a] < b[a])
            np[a] = b[a];
        else if (b[3 + a] < s[a])
            np[a] = b[3 + a];
        else
            np[a] = s[a];
    }
    if (b[0] < s[0] && s[0] < b[3] && b[1] < s[1] && s[1] < b[4] && b[2] < s[2] && s[2] < b[5]) {
        Func_410850(b, s, cp);
        cp->field_28 += s[3];
        cp->point.x -= cp->normal.x * s[3];
        cp->point.y -= cp->normal.y * s[3];
        cp->point.z -= cp->normal.z * s[3];
        const CColSphere* sp = (const CColSphere*)s;
        cp->surfaceA = sp->m_Surface.m_nMaterial;
        cp->field_21 = sp->m_Surface.m_nPiece;
        cp->field_22 = sp->m_Surface.m_nLighting;
        cp->surfaceB = box->m_Surface.m_nMaterial;
        cp->field_24[0] = box->m_Surface.m_nPiece;
        cp->field_24[1] = box->m_Surface.m_nLighting;
        *minDistSq = 0.0f;
        return true;
    }
    CVector d;
    d.x = s[0] - nearP.x;
    d.y = s[1] - nearP.y;
    d.z = s[2] - nearP.z;
    float dsq = d.MagnitudeSqr();
    if (!(*minDistSq > dsq))
        return false;
    float dist = sqrt(dsq);
    if (!(s[3] >= dist))
        return false;
    cp->point = nearP;
    cp->normal = (d / dist);
    const CColSphere* sp = (const CColSphere*)s;
    const CColBox* bx = box;
    cp->surfaceA = sp->m_Surface.m_nMaterial;
    cp->field_21 = sp->m_Surface.m_nPiece;
    cp->field_22 = sp->m_Surface.m_nLighting;
    cp->surfaceB = bx->m_Surface.m_nMaterial;
    cp->field_24[0] = bx->m_Surface.m_nPiece;
    cp->field_24[1] = bx->m_Surface.m_nLighting;
    cp->field_28 = s[3] - dist;
    *minDistSq = dsq;
    return true;
}

// squared distance of p from the segment a-b
// 0x411230
float DistSqPointSegment(const CVector& a, const CVector& b, const CVector& p) {
    CVector ab;
    ab.x = b.x - a.x;
    ab.y = b.y - a.y;
    ab.z = b.z - a.z;
    CVector ap;
    ap.x = p.x - a.x;
    ap.y = p.y - a.y;
    ap.z = p.z - a.z;
    float t = ap.z * ab.z + ab.x * ap.x + ab.y * ap.y;
    if (t <= 0.0f)
        return ap.z * ap.z + ap.y * ap.y + ap.x * ap.x;
    float len = ab.y * ab.y + ab.x * ab.x + ab.z * ab.z;
    if (len <= t) {
        CVector bp;
        bp.x = p.x - b.x;
        bp.y = p.y - b.y;
        bp.z = p.z - b.z;
        return bp.z * bp.z + bp.x * bp.x + bp.y * bp.y;
    }
    float d = ap.y * ap.y + ap.x * ap.x + ap.z * ap.z - t * t / len;
    if (d <= 0.0f)
        return 0.0f;
    return d;
}

// 2D distance of q from the line through p with unit direction d (0 when within rounding)
// 0x411460
float DistToLine2D(float px, float py, float dx, float dy, float qx, float qy) {
    qx = qx - px;
    float ry = qy - py;
    float along = qx * dx + ry * dy;
    float sq = qx * qx + ry * ry - along * along;
    if (sq <= 0.0f)
        return 0.0f;
    return sqrt(sq);
}

// 2D distance of q along the unit direction d from p
// 0x4114d0
float DistAlongLine2D(float px, float py, float dx, float dy, float qx, float qy) {
    float x = qx - px;
    float y = qy - py;
    float projection = x * dx + y * dy;
    return projection;
}

// first intersection of the line (start +0, end +0x10) with the sphere, if nearer than *minT; fills the col
// point (position, normal from the centre, sphere surface +0x23..0x25)
// 0x411500
bool ProcessLineSphere(const float* line, const float* sphere, CColPoint* cp, float* minT) {
    CVector d;
    d.x = line[4] - line[0];
    d.y = line[5] - line[1];
    d.z = line[6] - line[2];
    float dd = d.x * d.x + d.y * d.y + d.z * d.z;
    CVector o;
    o.x = sphere[0] - line[0];
    o.y = sphere[1] - line[1];
    o.z = sphere[2] - line[2];
    float b = -(o.y * d.y + o.x * d.x + o.z * d.z);
    float disc = b * b - (o.x * o.x + o.y * o.y + o.z * o.z - sphere[3] * sphere[3]) * dd;
    if (disc < 0.0f)
        return false;
    float t = (-b - sqrt(disc)) / dd;
    if (t < 0.0f || t > 1.0f || *minT <= t)
        return false;
    CVector p;
    p.x = line[0] + d.x * t;
    p.y = line[1] + (line[5] - line[1]) * t;
    p.z = line[2] + t * (line[6] - line[2]);
    CVector n;
    n.x = p.x - sphere[0];
    n.y = p.y - sphere[1];
    n.z = p.z - sphere[2];
    n.Normalise();
    cp->point = p;
    cp->normal = n;
    const CColSphere* sp = (const CColSphere*)sphere;
    cp->surfaceB = sp->m_Surface.m_nMaterial;
    cp->field_24[0] = sp->m_Surface.m_nPiece;
    cp->field_24[1] = sp->m_Surface.m_nLighting;
    cp->surfaceA = 0;
    cp->field_21 = 0;
    *minT = t;
    gNumLineSphereTests += 2;
    return true;
}

// the line (start +0, end +0x10) touches the box (min, max): an end inside, or a crossing of a face it
// passes through
// 0x411720
bool TestLineBox(const float* l, const float* b) {
    const CVector& lo = *(const CVector*)b;
    const CVector& hi = *(const CVector*)(b + 3);
    const CVector& start = ((const CColLine*)l)->start;
    const CVector& end = ((const CColLine*)l)->end;
    CVector d[4] = {hi - start, start - lo, hi - end, end - lo};

    // Two sign bits per axis identify the faces beyond each endpoint.
    unsigned* p = (unsigned*)d;
    int s = ((p[0] >> 31) << 1) | ((p[1] >> 31) << 3) | ((p[2] >> 31) << 5) | (p[3] >> 31) | ((p[4] >> 31) << 2) |
            ((p[5] >> 31) << 4);
    int e = ((p[6] >> 31) << 1) | ((p[7] >> 31) << 3) | ((p[8] >> 31) << 5) | (p[9] >> 31) | ((p[10] >> 31) << 2) |
            ((p[11] >> 31) << 4);
    if (e & s) // Both endpoints lie outside the same face.
        return false;
    if (e * s == 0) // At least one endpoint is inside.
        return true;
    int bits = s | e;
    CVector rd = end - start;
    float recip, x, y, z, r;

    if (bits & 3) {
        recip = 1.0f / rd.x;
        if (bits & 1) {
            r = d[1].x * -recip;
            y = rd.y * r + start.y;
            z = rd.z * r + start.z;
            if (y > lo.y && y < hi.y && z > lo.z && z < hi.z)
                return true;
        }
        if (bits & 2) {
            r = d[0].x * recip;
            y = rd.y * r + start.y;
            z = rd.z * r + start.z;
            if (y > lo.y && y < hi.y && z > lo.z && z < hi.z)
                return true;
        }
    }
    if (bits & 12) {
        recip = 1.0f / rd.y;
        if (bits & 4) {
            r = d[1].y * -recip;
            x = rd.x * r + start.x;
            z = rd.z * r + start.z;
            if (x > lo.x && x < hi.x && z > lo.z && z < hi.z)
                return true;
        }
        if (bits & 8) {
            r = d[0].y * recip;
            x = rd.x * r + start.x;
            z = rd.z * r + start.z;
            if (x > lo.x && x < hi.x && z > lo.z && z < hi.z)
                return true;
        }
    }
    if (bits & 48) {
        recip = 1.0f / rd.z;
        if (bits & 16) {
            r = d[1].z * -recip;
            x = rd.x * r + start.x;
            y = rd.y * r + start.y;
            if (x > lo.x && x < hi.x && y > lo.y && y < hi.y)
                return true;
        }
        if (bits & 32) {
            r = d[0].z * recip;
            x = rd.x * r + start.x;
            y = rd.y * r + start.y;
            if (x > lo.x && x < hi.x && y > lo.y && y < hi.y)
                return true;
        }
    }
    return false;
}

// For a line starting inside the box, report its start and the closest face.
// 0x410850
void Func_410850(const float* box, const float* line, CColPoint* cp) {
    float x = line[0] - (box[0] + box[3]) * 0.5f;
    float y = line[1] - (box[1] + box[4]) * 0.5f;
    float z = line[2] - (box[2] + box[5]) * 0.5f;
    float dx = x <= 0.0f ? line[0] - box[0] : box[3] - line[0];
    float dy = y <= 0.0f ? line[1] - box[1] : box[4] - line[1];
    float dz = z <= 0.0f ? line[2] - box[2] : box[5] - line[2];
    float* point = &cp->point.x;
    point[0] = line[0];
    point[1] = line[1];
    point[2] = line[2];
    if (dx < dy && dx < dz) {
        point[4] = x <= 0.0f ? -1.0f : 1.0f;
        point[5] = point[6] = 0.0f;
        point[10] = dx;
    } else if (dy < dx && dy < dz) {
        point[4] = point[6] = 0.0f;
        point[5] = y <= 0.0f ? -1.0f : 1.0f;
        point[10] = dy;
    } else {
        point[4] = point[5] = 0.0f;
        point[6] = z <= 0.0f ? -1.0f : 1.0f;
        point[10] = dz;
    }
}
// one face of the box: the line crosses the plane axis = value (min face: sign -1) inside the face and
// earlier than *best
static __forceinline void LineBoxFace_411b(const float* l, const float* b, int a, bool maxFace, float* best, float* hit, float* n) {
    float f, g;
    if (!maxFace) {
        f = b[a] - l[a];
        g = b[a] - l[4 + a];
    } else {
        f = l[a] - b[3 + a];
        g = l[4 + a] - b[3 + a];
    }
    if (!(f * g < 0.0))
        return;
    float t = f / (f - g);
    int u = a == 0 ? 1 : 0, v = a == 2 ? 1 : 2;
    float pu = l[u] + t * (l[4 + u] - l[u]);
    float pv = (l[4 + v] - l[v]) * t + l[v];
    if (b[u] < pu && pu < b[3 + u] && b[v] < pv && pv < b[3 + v] && t < *best) {
        hit[a] = maxFace ? b[3 + a] : b[a];
        hit[u] = pu;
        hit[v] = pv;
        n[0] = n[1] = n[2] = 0.0f;
        n[a] = maxFace ? 1.0f : -1.0f;
        *best = t;
    }
}
// the line (start +0, end +0x10) against a box (min, max, surface +0x18, light +0x1a): a start inside
// gives 0x410850's point at t 0; else the nearest face crossing earlier than *minT fills the col point
// 0x411bd0
bool ProcessLineBox(const float* l, const CColBox* box, CColPoint* cp, float* minT) {
    const float* b = &box->m_min.x;
    float best = 1.0f;
    if (b[0] < l[0] && b[1] < l[1] && b[2] < l[2] && l[0] < b[3] && l[1] < b[4] && l[2] < b[5]) {
        if (l[4] < b[0] || l[5] < b[1] || l[6] < b[2] || b[3] < l[4] || b[4] < l[5] || b[5] < l[6])
            gNumLineSphereTests++;
        Func_410850(b, l, cp);
        cp->surfaceA = 0;
        cp->field_21 = 0;
        cp->surfaceB = box->m_Surface.m_nMaterial;
        cp->field_24[0] = box->m_Surface.m_nPiece;
        cp->field_24[1] = box->m_Surface.m_nLighting;
        *minT = 0.0f;
        return true;
    }
    float hit[3], n[3];
    for (int a = 0; a < 3; a++) {
        LineBoxFace_411b(l, b, a, false, &best, hit, n);
        LineBoxFace_411b(l, b, a, true, &best, hit, n);
    }
    if (!(best < *minT))
        return false;
    float* f = &cp->point.x;
    f[0] = hit[0];
    f[4] = n[0];
    f[5] = n[1];
    f[1] = hit[1];
    f[2] = hit[2];
    f[6] = n[2];
    cp->surfaceB = box->m_Surface.m_nMaterial;
    cp->field_24[0] = box->m_Surface.m_nPiece;
    cp->field_24[1] = box->m_Surface.m_nLighting;
    cp->surfaceA = 0;
    cp->field_21 = 0;
    *minT = best;
    if (b[0] <= l[4] && b[1] <= l[5] && b[2] <= l[6] && l[4] <= b[3] && l[5] <= b[4] && l[6] <= b[5])
        gNumLineSphereTests++;
    else
        gNumLineSphereTests += 2;
    return true;
}

// 2D segments (p, p + d) and (q, q + e) cross (both straddle tests)
// 0x412340
bool TestSegments2D(float px, float py, float dx, float dy, float qx, float qy, float ex, float ey) {
    if ((dy * (qx - px) - dx * (qy - py)) * (dy * (ex + (qx - px)) - (ey + (qy - py)) * dx) <= 0.0f && (ey * (px - qx) - ex * (py - qy)) * ((dx + (px - qx)) * ey - (dy + (py - qy)) * ex) <= 0.0f)
        return true;
    return false;
}

// A triangle hit (tmp, in the triangle model's space) of a disk (0x24 record: centre, radius +0xc, surface
// +0x10..0x12, axis +0x14, half height +0x20): moved into the disk's space by m, a hit near the disk's side
// (normal off the axis, within the height) raises the line distance to the disk's surface there (and
// gives the line point); else, unless the disk's piece is >= 0x11, a deeper hit replaces cp (surface 0x3c)
// 0x4123f0
bool DiskTriangleHit_4123f0(CColPoint* tmp, CMatrix* m, const CColDisk* disk, CColPoint* cp, char* lineHit, float* lineDist, CColPoint* linePoint) {
    CVector t;
    CVector p = *MultiplyMatrixWithVector(&t, m, &tmp->point);
    CVector n = *Multiply3x3_MV(&t, m, &tmp->normal);
    if (fabs(disk->end.y * n.y + disk->end.x * n.x + disk->end.z * n.z) < 0.77f) {
        CVector r;
        r.x = p.x - disk->start.x;
        r.y = p.y - disk->start.y;
        r.z = p.z - disk->start.z;
        if (disk->endRadius > fabs(disk->end.y * r.y + disk->end.x * r.x + disk->end.z * r.z)) {
            float h = sqrt(disk->startRadius * disk->startRadius - r.y * r.y - r.x * r.x) + p.z;
            if (*lineDist <= h) {
                *lineHit = 1;
                *lineDist = h;
                linePoint->Assign(tmp);
                linePoint->field_28 = tmp->field_28;
            }
            return false;
        }
    }
    if (disk->flag < 0x11 && cp->field_28 < tmp->field_28) {
        cp->Assign(tmp);
        cp->field_28 = tmp->field_28;
        cp->surfaceB = 0x3c;
        return true;
    }
    return false;
}

// the line crosses the triangle (0x412b10 without the col point)
// 0x412580
bool TestLineTriangle_412580(const float* l, const CCompressedVector* verts, const CColTriangle* tri,
                             const char* plane_) {
    const CColTrianglePlane& plane = *(const CColTrianglePlane*)plane_;
    CVector normal;
    normal.x = Func_4101e0(plane.normalX);
    normal.y = Func_4101e0(plane.normalY);
    normal.z = Func_4101e0(plane.normalZ);
    float fNormalOffset = Func_410180(plane.dist);

    // Keep the Z product at x87 precision until the dot product is rounded.
    double startZ = normal.z * l[2];
    float fDistanceToPlane1 = (float)(normal.x * l[0] + normal.y * l[1] + startZ) - fNormalOffset;
    float fDistanceToPlane2 = DotProduct(normal, ((const CColLine*)l)->end) - fNormalOffset;
    if (fDistanceToPlane1 * fDistanceToPlane2 <= 0.0) {
        CVector vecDelta = ((const CColLine*)l)->end - ((const CColLine*)l)->start;

        float a = normal.x;
        float b = normal.y;
        float c = normal.z;
        float d = fNormalOffset;

        float t = (d - a * l[0] - b * l[1] - c * l[2]) / (a * vecDelta.x + b * vecDelta.y + c * vecDelta.z);
        CVector vecInter = ((const CColLine*)l)->start + vecDelta * t;

        float fInterA, fInterB;
        float fVertex1A, fVertex1B, fVertex2A, fVertex2B, fVertex3A, fVertex3B;
        // Project onto the other two axes. Reverse the winding for a negative normal.
        // The plane builder only emits axes 0 through 5.
        switch (plane.axis) {
            case 0: // +X
                fVertex1A = Func_410180(verts[tri->m_vertices[0]].y);
                fVertex1B = Func_410180(verts[tri->m_vertices[0]].z);
                fVertex2A = Func_410180(verts[tri->m_vertices[1]].y);
                fVertex2B = Func_410180(verts[tri->m_vertices[1]].z);
                fVertex3A = Func_410180(verts[tri->m_vertices[2]].y);
                fVertex3B = Func_410180(verts[tri->m_vertices[2]].z);
                fInterA = vecInter.y;
                fInterB = vecInter.z;
                break;
            case 1: // -X
                fVertex1A = Func_410180(verts[tri->m_vertices[0]].y);
                fVertex1B = Func_410180(verts[tri->m_vertices[0]].z);
                fVertex3A = Func_410180(verts[tri->m_vertices[1]].y);
                fVertex3B = Func_410180(verts[tri->m_vertices[1]].z);
                fVertex2A = Func_410180(verts[tri->m_vertices[2]].y);
                fVertex2B = Func_410180(verts[tri->m_vertices[2]].z);
                fInterA = vecInter.y;
                fInterB = vecInter.z;
                break;
            case 2: // +Y
                fVertex1A = Func_410180(verts[tri->m_vertices[0]].z);
                fVertex1B = Func_410180(verts[tri->m_vertices[0]].x);
                fVertex2A = Func_410180(verts[tri->m_vertices[1]].z);
                fVertex2B = Func_410180(verts[tri->m_vertices[1]].x);
                fVertex3A = Func_410180(verts[tri->m_vertices[2]].z);
                fVertex3B = Func_410180(verts[tri->m_vertices[2]].x);
                fInterA = vecInter.z;
                fInterB = vecInter.x;
                break;
            case 3: // -Y
                fVertex1A = Func_410180(verts[tri->m_vertices[0]].z);
                fVertex1B = Func_410180(verts[tri->m_vertices[0]].x);
                fVertex3A = Func_410180(verts[tri->m_vertices[1]].z);
                fVertex3B = Func_410180(verts[tri->m_vertices[1]].x);
                fVertex2A = Func_410180(verts[tri->m_vertices[2]].z);
                fVertex2B = Func_410180(verts[tri->m_vertices[2]].x);
                fInterA = vecInter.z;
                fInterB = vecInter.x;
                break;
            case 4: // +Z
                fVertex1A = Func_410180(verts[tri->m_vertices[0]].x);
                fVertex1B = Func_410180(verts[tri->m_vertices[0]].y);
                fVertex2A = Func_410180(verts[tri->m_vertices[1]].x);
                fVertex2B = Func_410180(verts[tri->m_vertices[1]].y);
                fVertex3A = Func_410180(verts[tri->m_vertices[2]].x);
                fVertex3B = Func_410180(verts[tri->m_vertices[2]].y);
                fInterA = vecInter.x;
                fInterB = vecInter.y;
                break;
            case 5: // -Z
                fVertex1A = Func_410180(verts[tri->m_vertices[0]].x);
                fVertex1B = Func_410180(verts[tri->m_vertices[0]].y);
                fVertex3A = Func_410180(verts[tri->m_vertices[1]].x);
                fVertex3B = Func_410180(verts[tri->m_vertices[1]].y);
                fVertex2A = Func_410180(verts[tri->m_vertices[2]].x);
                fVertex2B = Func_410180(verts[tri->m_vertices[2]].y);
                fInterA = vecInter.x;
                fInterB = vecInter.y;
                break;
        }

        if (((fVertex3A - fVertex1A) * (fInterB - fVertex1B) - (fVertex3B - fVertex1B) * (fInterA - fVertex1A)) < 0.0)
            return false;
        if (((fVertex2A - fVertex1A) * (fInterB - fVertex1B) - (fVertex2B - fVertex1B) * (fInterA - fVertex1A)) > 0.0)
            return false;
        if (((fVertex2A - fVertex3A) * (fInterB - fVertex3B) - (fVertex2B - fVertex3B) * (fInterA - fVertex3A)) < 0.0)
            return false;
        return true;
    }
    return false;
}

// the line against one triangle (vertices: 3 shorts of 1/128; triangle: 3 vertex indices, surface +6,
// light +7; plane: normal 3 shorts of 1/4096, distance short of 1/128, projection axis byte +8): a hit nearer
// than *minT fills the col point and, when given, the stored triangle (vertices, +0x24 set, light +0x28)
// 0x412b10
bool ProcessLineTriangle(const float* l, const CCompressedVector* verts, const CColTriangle* tri, const char* plane_,
                         CColPoint* cp, float* minT, CStoredCollPoly* stored) {
    const CColTrianglePlane& plane = *(const CColTrianglePlane*)plane_;
    CVector normal;
    normal.x = Func_4101e0(plane.normalX);
    normal.y = Func_4101e0(plane.normalY);
    normal.z = Func_4101e0(plane.normalZ);
    float fNormalOffset = Func_410180(plane.dist);

    const CVector& start = ((const CColLine*)l)->start;
    const CVector& end = ((const CColLine*)l)->end;
    float fDistanceToPlane1 = DotProduct(normal, start) - fNormalOffset;
    float fDistanceToPlane2 = DotProduct(normal, end) - fNormalOffset;
    if (fDistanceToPlane1 * fDistanceToPlane2 <= 0.0) {
        CVector vecDelta = end - start;

        float a = normal.x;
        float b = normal.y;
        float c = normal.z;
        float d = fNormalOffset;

        float t = (d - a * start.x - b * start.y - c * start.z) / (a * vecDelta.x + b * vecDelta.y + c * vecDelta.z);
        CVector vecInter = start + vecDelta * t;

        float fInterA, fInterB;
        float fVertex1A, fVertex1B, fVertex2A, fVertex2B, fVertex3A, fVertex3B;
        // Project onto the other two axes. Reverse the winding for a negative normal.
        // The plane builder only emits axes 0 through 5.
        switch (plane.axis) {
            case 0: // +X
                fVertex1A = Func_410180(verts[tri->m_vertices[0]].y);
                fVertex1B = Func_410180(verts[tri->m_vertices[0]].z);
                fVertex2A = Func_410180(verts[tri->m_vertices[1]].y);
                fVertex2B = Func_410180(verts[tri->m_vertices[1]].z);
                fVertex3A = Func_410180(verts[tri->m_vertices[2]].y);
                fVertex3B = Func_410180(verts[tri->m_vertices[2]].z);
                fInterA = vecInter.y;
                fInterB = vecInter.z;
                break;
            case 1: // -X
                fVertex1A = Func_410180(verts[tri->m_vertices[0]].y);
                fVertex1B = Func_410180(verts[tri->m_vertices[0]].z);
                fVertex3A = Func_410180(verts[tri->m_vertices[1]].y);
                fVertex3B = Func_410180(verts[tri->m_vertices[1]].z);
                fVertex2A = Func_410180(verts[tri->m_vertices[2]].y);
                fVertex2B = Func_410180(verts[tri->m_vertices[2]].z);
                fInterA = vecInter.y;
                fInterB = vecInter.z;
                break;
            case 2: // +Y
                fVertex1A = Func_410180(verts[tri->m_vertices[0]].z);
                fVertex1B = Func_410180(verts[tri->m_vertices[0]].x);
                fVertex2A = Func_410180(verts[tri->m_vertices[1]].z);
                fVertex2B = Func_410180(verts[tri->m_vertices[1]].x);
                fVertex3A = Func_410180(verts[tri->m_vertices[2]].z);
                fVertex3B = Func_410180(verts[tri->m_vertices[2]].x);
                fInterA = vecInter.z;
                fInterB = vecInter.x;
                break;
            case 3: // -Y
                fVertex1A = Func_410180(verts[tri->m_vertices[0]].z);
                fVertex1B = Func_410180(verts[tri->m_vertices[0]].x);
                fVertex3A = Func_410180(verts[tri->m_vertices[1]].z);
                fVertex3B = Func_410180(verts[tri->m_vertices[1]].x);
                fVertex2A = Func_410180(verts[tri->m_vertices[2]].z);
                fVertex2B = Func_410180(verts[tri->m_vertices[2]].x);
                fInterA = vecInter.z;
                fInterB = vecInter.x;
                break;
            case 4: // +Z
                fVertex1A = Func_410180(verts[tri->m_vertices[0]].x);
                fVertex1B = Func_410180(verts[tri->m_vertices[0]].y);
                fVertex2A = Func_410180(verts[tri->m_vertices[1]].x);
                fVertex2B = Func_410180(verts[tri->m_vertices[1]].y);
                fVertex3A = Func_410180(verts[tri->m_vertices[2]].x);
                fVertex3B = Func_410180(verts[tri->m_vertices[2]].y);
                fInterA = vecInter.x;
                fInterB = vecInter.y;
                break;
            case 5: // -Z
                fVertex1A = Func_410180(verts[tri->m_vertices[0]].x);
                fVertex1B = Func_410180(verts[tri->m_vertices[0]].y);
                fVertex3A = Func_410180(verts[tri->m_vertices[1]].x);
                fVertex3B = Func_410180(verts[tri->m_vertices[1]].y);
                fVertex2A = Func_410180(verts[tri->m_vertices[2]].x);
                fVertex2B = Func_410180(verts[tri->m_vertices[2]].y);
                fInterA = vecInter.x;
                fInterB = vecInter.y;
                break;
        }

        if (((fVertex3A - fVertex1A) * (fInterB - fVertex1B) - (fVertex3B - fVertex1B) * (fInterA - fVertex1A)) < 0.0)
            return false;
        if (((fVertex2A - fVertex1A) * (fInterB - fVertex1B) - (fVertex2B - fVertex1B) * (fInterA - fVertex1A)) > 0.0)
            return false;
        if (!(((fVertex2A - fVertex3A) * (fInterB - fVertex3B) - (fVertex2B - fVertex3B) * (fInterA - fVertex3A)) <
              0.0) &&
            t < *minT) {
            // Steam recomputes the hit point here.
            cp->point = start + (end - start) * t;
            cp->normal = normal;
            cp->surfaceB = tri->m_nMaterial;
            cp->field_24[0] = 0;
            cp->field_24[1] = tri->m_nLighting;
            cp->surfaceA = 0;
            cp->field_21 = 0;
            if (stored) {
                UncompressVector(&stored->verts[0], &verts[tri->m_vertices[0]].x);
                UncompressVector(&stored->verts[1], &verts[tri->m_vertices[1]].x);
                UncompressVector(&stored->verts[2], &verts[tri->m_vertices[2]].x);
                stored->valid = 1;
                stored->lighting = tri->m_nLighting;
            }
            *minT = t;
            return true;
        }
    }
    return false;
}

// box around a sphere (centre, radius) and a point, grown by the radius
// 0x4136e0
void BoxFromSphereAndPoint_4136e0(float* box, const float* s, const float* p) {
    float r = s[3];
    if (s[0] < p[0]) {
        box[0] = s[0] - r;
        box[3] = p[0] + r;
    } else {
        box[0] = p[0] - r;
        box[3] = s[0] + r;
    }
    if (s[1] < p[1]) {
        box[1] = s[1] - r;
        box[4] = p[1] + r;
    } else {
        box[1] = p[1] - r;
        box[4] = s[1] + r;
    }
    if (s[2] < p[2]) {
        box[2] = s[2] - r;
        box[5] = r + p[2];
    } else {
        box[2] = p[2] - r;
        box[5] = r + s[2];
    }
}

// peds (flag 0x80 of +0x1c) in the sectors of the last sweep (0x419630) within 0x93f208 (2D) of pos are
// taken off the collision (flag cleared, kept in the temp list 0x9dd118 for 0x413b90), with an entity of
// their intelligence (0x61d390 +8)
// 0x413980
bool RemovePedsFromSweep(const CVector* pos, const CVector* dir, float* /*nearestDist*/) {
    if (!CCollision::bCamCollideWithPeds)
        return false;
    bool any = false;
    for (int y = g_9dd110; y <= g_9dd108; y++)
        for (int x = g_9dd114; x <= g_9dd10c; x++) {
            float r2 = gPedRadius_93f208 * gPedRadius_93f208;
            CPtrNodeDouble* n = gRepeatSectors[(y & 0xf) * 16 + (x & 0xf)].lists[1].first;
            CVector d2 = *dir;
            d2.z = 0.0f;
            bool hit = false;
            d2.Normalise();
            if (!n)
                continue;
            for (; n; n = n->next) {
                CEntity* e = (CEntity*)n->item;
                if (e->m_ScanCode == gScanCode)
                    continue;
                e->m_ScanCode = gScanCode;
                if (!(e->m_flags >> 7 & 1) || CWorld::pIgnoreEntity == e || ((CPed*)e)->IsPlayer())
                    continue;
                CVector c;
                CVector* bc = ((CPed*)e)->GetBoundCentre(&c);
                float dx = pos->x - bc->x;
                float dy = pos->y - bc->y;
                float dd = dx * dx + dy * dy;
                if (!(r2 > dd) || !(GetNearestDistanceOfPedSphereToCameraNearClip((CPed*)e) <= 0.0f))
                    continue;
                gTempEntities_9dd118[gNumTempEntities_9dd154] = e;
                e->RegisterReference(&gTempEntities_9dd118[gNumTempEntities_9dd154]);
                hit = true;
                gNumTempEntities_9dd154++;
                CTaskSimpleHoldEntity* o = (CTaskSimpleHoldEntity*)((CPed*)e)->GetIntelligence()->GetTaskHold(0);
                if (o) {
                    CEntity* e2 = o->m_pEntityToHold;
                    if (e2 && (e2->m_flags >> 7 & 1)) {
                        e2->m_flags &= ~0x80u;
                        gTempEntities_9dd118[gNumTempEntities_9dd154] = e2;
                        e2->RegisterReference(&gTempEntities_9dd118[gNumTempEntities_9dd154]);
                        gNumTempEntities_9dd154++;
                    }
                }
                e->m_flags &= ~0x80u;
            }
            if (hit)
                any = true;
        }
    return any;
}

// 0x413b90
void ClearTempEntities() {
    for (int i = 0; i < gNumTempEntities_9dd154; i++)
        if (gTempEntities_9dd118[i]) {
            gTempEntities_9dd118[i]->m_flags |= 0x80;
            if (gTempEntities_9dd118[i])
                gTempEntities_9dd118[i]->CleanUpOldReference(&gTempEntities_9dd118[i]);
            gTempEntities_9dd118[i] = 0;
        }
    gNumTempEntities_9dd154 = 0;
}

// the sphere moving from its centre to p hits the box (the box grown by the radius against the line)
// 0x413bf0
bool TestSphereSweepBox_413bf0(const float* s, const CVector& p, const CColBox* box) {
    CColBox b = *box;
    float r = s[3];
    b.m_min.x -= r;
    b.m_min.y -= r;
    b.m_min.z -= r;
    b.m_max.x += r;
    b.m_max.y += r;
    b.m_max.z += r;
    CColLine line(*(const CVector*)s, p);
    return TestLineBox(&line.start.x, &b.m_min.x) ? true : false;
}

// Project onto the plane that drops the normal's dominant coordinate.
// 0x413d40
int DominantNormalPlane_413d40(const CVector& normal) {
    CVector absoluteNormal(fabsf(normal.x), fabsf(normal.y), fabsf(normal.z));
    if (absoluteNormal.x > absoluteNormal.y && absoluteNormal.x > absoluteNormal.z)
        return 0;
    if (absoluteNormal.z < absoluteNormal.y)
        return 2;
    return 4;
}

// 0x413dc0
bool PointInProjectedTriangle_413dc0(const CVector& point, const CColTriangle*,
                                     const CVector& normal, const CVector* vertices) {
    int plane = DominantNormalPlane_413d40(normal);
    int u = plane == 0 ? 1 : 0;
    int v = plane == 4 ? 1 : 2;
    const float* p = &point.x;
    bool firstSide = false;
    for (int i = 0; i < 3; ++i) {
        const float* a = &vertices[i].x;
        const float* b = &vertices[(i + 1) % 3].x;
        float side = (b[v] - a[v]) * (p[u] - a[u]) - (b[u] - a[u]) * (p[v] - a[v]);
        bool positive = plane == 2 ? side <= 0.0f : side >= 0.0f;
        if (i == 0)
            firstSide = positive;
        else if (positive != firstSide)
            return false;
    }
    return true;
}

// Squared distance between the centre's sweep segment and one triangle edge.
// 0x4140e0
float SweepEdgeDistanceSq_4140e0(const CVector& start, const CVector& a, const CVector& b,
                                 const CVector& move, float moveLengthSq) {
    CVector v = b - a;
    CVector w = start - a;
    float bDot = DotProduct(v, move);
    float c = DotProduct(v, v);
    float d = DotProduct(w, move);
    float e = DotProduct(v, w);
    float D = moveLengthSq * c - bDot * bDot;
    float sc, sN, sD = D;
    float tc, tN, tD = D;

    if (D < 0.00001f) {
        sN = 0.0f;
        sD = 1.0f;
        tN = e;
        tD = c;
    } else {
        sN = bDot * e - c * d;
        tN = moveLengthSq * e - bDot * d;
        if (sN < 0.0f) {
            sN = 0.0f;
            tN = e;
            tD = c;
        } else if (sN > sD) {
            sN = sD;
            tN = e + bDot;
            tD = c;
        }
    }

    if (tN < 0.0f) {
        tN = 0.0f;
        if (-d < 0.0f)
            sN = 0.0f;
        else if (-d > moveLengthSq)
            sN = sD;
        else {
            sN = -d;
            sD = moveLengthSq;
        }
    } else if (tN > tD) {
        tN = tD;
        float x = bDot - d;
        if (x < 0.0f)
            sN = 0.0f;
        else if (x > moveLengthSq)
            sN = sD;
        else {
            sN = x;
            sD = moveLengthSq;
        }
    }

    sc = fabsf(sN) < 0.00001f ? 0.0f : sN / sD;
    tc = fabsf(tN) < 0.00001f ? 0.0f : tN / tD;

    CVector dP = w + sc * move - tc * v;
    return dP.MagnitudeSqr();
}

// 0x413fc0
void SelectClosestOfThree(const CVector* candidates, CVector* point) {
    const CVector first = CVector(
        point->x - candidates[0].x, point->y - candidates[0].y, point->z - candidates[0].z);
    float firstDistance = first.MagnitudeSqr();
    const CVector second = CVector(
        point->x - candidates[1].x, point->y - candidates[1].y, point->z - candidates[1].z);
    float secondDistance = second.MagnitudeSqr();
    const CVector third = CVector(
        point->x - candidates[2].x, point->y - candidates[2].y, point->z - candidates[2].z);
    float thirdDistance = third.MagnitudeSqr();
    if (firstDistance < secondDistance) {
        if (thirdDistance > firstDistance) {
            *point = candidates[0];
            return;
        }
    } else if (thirdDistance > secondDistance) {
        *point = candidates[1];
        return;
    }
    *point = candidates[2];
}

// Face intersection first, then the distances to the three edges.
// 0x4143c0
bool TestSphereSweepTriangle_4143c0(const float* a, const float* b, const CColTriangle* tri,
                                    const CColTrianglePlane* plane, const CCompressedVector* verts) {
    CVector move = *(const CVector*)b - *(const CVector*)a;
    // Keep the X and Z field references on either side of ratio for MSVC's x87 stack order.
    (void)move.x;
    float lengthSq = move.MagnitudeSqr();
    CVector vertices[3], normal, point, start = *(const CVector*)a;
    float ratio = 0.0f;
    float radius = a[3];
    (void)move.z;
    normal.x = Func_4101e0(plane->normalX);
    normal.y = Func_4101e0(plane->normalY);
    normal.z = Func_4101e0(plane->normalZ);
    float distance = DotProduct(start, normal) - Func_410180(plane->dist);
    UncompressVector(&vertices[0], &verts[tri->m_vertices[0]].x);
    if (fabsf(distance) > radius) {
        point = start - radius * normal;
        CVector d = vertices[0] - point;
        float toPlane = DotProduct(d, normal);
        if (toPlane > 0.0f)
            return false;
        float approach = DotProduct(normal, move);
        if (toPlane <= approach)
            return false;
        ratio = toPlane / approach;
        point += move * ratio;
    } else {
        point = start - distance * normal;
    }
    UncompressVector(&vertices[1], &verts[tri->m_vertices[1]].x);
    UncompressVector(&vertices[2], &verts[tri->m_vertices[2]].x);
    if (PointInProjectedTriangle_413dc0(point, tri, normal, vertices))
        return true;
    radius *= radius;
    if (SweepEdgeDistanceSq_4140e0(start, vertices[0], vertices[1], move, lengthSq) < radius)
        return true;
    if (SweepEdgeDistanceSq_4140e0(start, vertices[2], vertices[1], move, lengthSq) < radius)
        return true;
    return SweepEdgeDistanceSq_4140e0(start, vertices[0], vertices[2], move, lengthSq) < radius;
}

// 0x414800 target: ?Init@?$CLinkList@PAVCColData@@@@QAEXH@Z
template void CLinkList<CColData*>::Init(int);

// 0x414940
void Func_414940() {
    gColDataPlanesList.Init(0x32);
    gCollisionInMemory = 0;
    Func_41c180();
}
// the col data's triangle planes: an existing link moves to the front of the used list; else a free link
// (or the oldest used one, whose planes are dropped) is taken and the planes are calculated
// 0x4149b0
void ColDataGetTrianglePlanes(CColData* d) {
    if (!(short)d->m_nNumTriangles)
        return;
    CLinkNode<CColData*>* pLink;
    if (d->m_pTrianglePlanes) {
        pLink = d->GetLinkPtr();
        pLink->Remove();
        gColDataPlanesList.usedHead.InsertAfter(pLink);
        return;
    }
    CLinkNode<CColData*>* n = gColDataPlanesList.freeHead.next;
    if (n != &gColDataPlanesList.freeTail) {
        n->data = d;
        n->Remove();
        gColDataPlanesList.usedHead.InsertAfter(n);
        pLink = n;
    } else {
        CLinkNode<CColData*>* old = gColDataPlanesList.usedTail.prev;
        old->data->RemoveTrianglePlanes();
        old->Remove();
        gColDataPlanesList.freeHead.InsertAfter(old);
        pLink = gColDataPlanesList.Insert(d);
    }
    d->CalculateTrianglePlanes();
    d->SetLinkPtr(pLink);
}

// gives the triangle planes' link back to the free list, then frees them
// 0x414ab0
void ColDataFreePlanes(CColData* d) {
    if (!d->m_pTrianglePlanes)
        return;
    CLinkNode<CColData*>* n = d->GetLinkPtr();
    n->Remove();
    gColDataPlanesList.freeHead.InsertAfter(n);
    d->RemoveTrianglePlanes();
}

// sphere a against sphere b, if nearer than *minDistSq: col point on a towards b, normal from b, depth
// 0x414b00
bool ProcessSphereSphere_414b00(const float* a, const float* b, CColPoint* cp, float* minDistSq) {
    CVector d;
    d.x = a[0] - b[0];
    d.y = a[1] - b[1];
    d.z = a[2] - b[2];
    float dist = sqrt(d.x * d.x + d.y * d.y + d.z * d.z) - b[3];
    float depth = a[3] - dist;
    if (dist < 0.0f)
        dist = 0.0f;
    float dsq = dist * dist;
    if (!(*minDistSq > dsq) || !(a[3] > dist))
        return false;
    d.Normalise();
    CVector p;
    p.x = a[0] - dist * d.x;
    p.y = a[1] - d.y * dist;
    p.z = a[2] - dist * d.z;
    cp->point = p;
    cp->normal = d;
    const CColSphere* sa = (const CColSphere*)a;
    const CColSphere* sb = (const CColSphere*)b;
    cp->surfaceA = sa->m_Surface.m_nMaterial;
    cp->field_21 = sa->m_Surface.m_nPiece;
    cp->field_22 = sa->m_Surface.m_nLighting;
    cp->surfaceB = sb->m_Surface.m_nMaterial;
    cp->field_24[0] = sb->m_Surface.m_nPiece;
    cp->field_24[1] = sb->m_Surface.m_nLighting;
    cp->field_28 = depth;
    *minDistSq = dsq;
    return true;
}

// the sphere (centre, radius) touches one triangle: distance to the plane (centre over the triangle), to
// the nearest edge or the nearest vertex, below the radius
// 0x414c50
bool TestSphereTriangle(const float* s, const CCompressedVector* verts, const CColTriangle* tri,
                        const CColTrianglePlane* plane) {
    const CVector& center = *(const CVector*)s;
    CVector normal(Func_4101e0(plane->normalX), Func_4101e0(plane->normalY), Func_4101e0(plane->normalZ));
    float fDistanceToPlane = DotProduct(center, normal) - Func_410180(plane->dist);
    if (fabsf(fDistanceToPlane) > s[3])
        return false;

    CVector vec1, vec2, vec3;
    UncompressVector(&vec1, &verts[tri->m_vertices[0]].x);
    UncompressVector(&vec2, &verts[tri->m_vertices[1]].x);
    UncompressVector(&vec3, &verts[tri->m_vertices[2]].x);

    // Use the first edge as the A axis in the triangle plane.
    CVector vecAxisA = vec2 - vec1;
    float fMagnitude = sqrtf(vecAxisA.MagnitudeSqr());
    vecAxisA /= fMagnitude;

    CVector vecAxisB = CrossProduct(vecAxisA, normal);

    float fCoorVec1A = fMagnitude;
    float fCoorVec1B = 0.0f;

    CVector vec = vec3 - vec1;
    float fCoorVec2A = DotProduct(vec, vecAxisA);
    float fCoorVec2B = DotProduct(vec, vecAxisB);

    vec = center - vec1;
    float fCoorPointA = DotProduct(vec, vecAxisA);
    float fCoorPointB = DotProduct(vec, vecAxisB);

    // Count the edges for which the projected centre is on the inside.
    int nNoOfEdgesWithin = 0;
    bool bWithin1 = false;
    bool bWithin2 = false;

    if ((fCoorVec1A * fCoorPointB - fCoorPointA * fCoorVec1B) >= 0.0f) {
        nNoOfEdgesWithin++;
        bWithin1 = true;
    }
    if ((fCoorPointA * fCoorVec2B - fCoorVec2A * fCoorPointB) >= 0.0f) {
        nNoOfEdgesWithin++;
        bWithin2 = true;
    }
    if (((fCoorVec2A - fCoorVec1A) * (fCoorPointB - fCoorVec1B) -
         (fCoorVec2B - fCoorVec1B) * (fCoorPointA - fCoorVec1A)) >= 0.0f)
        nNoOfEdgesWithin++;

    // Mention Y here so MSVC orders the x87 loads for both the length and the division above.
    (void)vecAxisA.y;

    float fFinalDistance;

    switch (nNoOfEdgesWithin) {
        case 3: // Inside the face
            fFinalDistance = fabsf(fDistanceToPlane);
            break;
        case 2: // Project onto the outside edge and clamp to its endpoints.
            if (!bWithin1) {
                float fLengthSqr = fCoorVec1A * fCoorVec1A + fCoorVec1B * fCoorVec1B;
                float fOnAxis = (fCoorVec1A * fCoorPointA + fCoorVec1B * fCoorPointB) / fLengthSqr;

                if (fOnAxis <= 0.0f)
                    fFinalDistance = (center - vec1).Magnitude();
                else if (fOnAxis >= 1.0f)
                    fFinalDistance = (center - vec2).Magnitude();
                else {
                    float fToLineDist = (fCoorVec1A * fCoorPointB - fCoorPointA * fCoorVec1B) / sqrtf(fLengthSqr);
                    fFinalDistance = sqrtf(fToLineDist * fToLineDist + fDistanceToPlane * fDistanceToPlane);
                }
            } else if (!bWithin2) {
                float fLengthSqr = fCoorVec2A * fCoorVec2A + fCoorVec2B * fCoorVec2B;
                float fOnAxis = (fCoorVec2A * fCoorPointA + fCoorVec2B * fCoorPointB) / fLengthSqr;

                if (fOnAxis <= 0.0f)
                    fFinalDistance = (center - vec1).Magnitude();
                else if (fOnAxis >= 1.0f)
                    fFinalDistance = (center - vec3).Magnitude();
                else {
                    float fToLineDist = (fCoorVec2A * fCoorPointB - fCoorPointA * fCoorVec2B) / sqrtf(fLengthSqr);
                    fFinalDistance = sqrtf(fToLineDist * fToLineDist + fDistanceToPlane * fDistanceToPlane);
                }
            } else {
                float fDeltaA = fCoorVec2A - fCoorVec1A;
                float fDeltaB = fCoorVec2B - fCoorVec1B;
                float fLengthSqr = fDeltaA * fDeltaA + fDeltaB * fDeltaB;
                float fOnAxis =
                    (fDeltaA * (fCoorPointA - fCoorVec1A) + fDeltaB * (fCoorPointB - fCoorVec1B)) / fLengthSqr;

                if (fOnAxis <= 0.0f)
                    fFinalDistance = (center - vec2).Magnitude();
                else if (fOnAxis >= 1.0f)
                    fFinalDistance = (center - vec3).Magnitude();
                else {
                    float fToLineDist = (fDeltaA * (fCoorPointB - fCoorVec1B) - fDeltaB * (fCoorPointA - fCoorVec1A)) /
                                        sqrtf(fLengthSqr);
                    fFinalDistance = sqrtf(fToLineDist * fToLineDist + fDistanceToPlane * fDistanceToPlane);
                }
            }
            break;
        case 1: // The nearest point is the vertex opposite the inside edge.
            if (bWithin1)
                fFinalDistance = (center - vec3).Magnitude();
            else if (bWithin2)
                fFinalDistance = (center - vec2).Magnitude();
            else
                fFinalDistance = (center - vec1).Magnitude();
            break;
        case 0:
            return false;
    }

    if (fFinalDistance < s[3])
        return true;
    return false;
}

static inline float CollisionSquare(float x) { return x * x; }

// the same as 0x414c50 with a col point: when the nearest triangle point is within the radius and its
// squared distance below *minDistSq, the col point gets it, the normal towards the centre, the sphere's
// surface/piece/light and the triangle's surface (+0x23; +0x24 = 0, +0x25 untouched) and the depth
// 0x415290
bool ProcessSphereTriangle(const float* s, const char* packed, const CColTriangle* tri, const char* pl, CColPoint* cp,
                           float* minDistSq) {
    const CColTrianglePlane* plane = (const CColTrianglePlane*)pl;

    CVector normal(Func_4101e0(plane->normalX), Func_4101e0(plane->normalY), Func_4101e0(plane->normalZ));
    // As in TestLineTriangle, round only after summing all three products.
    double centerZ = s[2] * normal.z;
    float fDistanceToPlane = (float)(s[0] * normal.x + s[1] * normal.y + centerZ) - Func_410180(plane->dist);
    if (fabsf(fDistanceToPlane) > s[3] || CollisionSquare(fDistanceToPlane) > *minDistSq)
        return false;

    CVector vec1, vec2, vec3;
    const CCompressedVector* verts = (const CCompressedVector*)packed;
    const CCompressedVector& first = verts[tri->m_vertices[0]];
    vec1.x = Func_410180(first.x);
    vec1.y = Func_410180(first.y);
    vec1.z = Func_410180(first.z);
    UncompressVector(&vec2, &verts[tri->m_vertices[1]].x);
    UncompressVector(&vec3, &verts[tri->m_vertices[2]].x);

    // Use the first edge as the A axis in the triangle plane.
    CVector vecAxisA = vec2 - vec1;
    float fMagnitude = sqrtf(vecAxisA.MagnitudeSqr());
    vecAxisA /= fMagnitude;

    CVector vecAxisB = CrossProduct(vecAxisA, normal);

    float fCoorVec1A = fMagnitude;
    float fCoorVec1B = 0.0f;

    CVector vec = vec3 - vec1;
    float fCoorVec2A = DotProduct(vec, vecAxisA);
    float fCoorVec2B = DotProduct(vec, vecAxisB);

    vec = ((const CColSphere*)s)->m_center - vec1;
    float fCoorPointA = DotProduct(vec, vecAxisA);
    float fCoorPointB = DotProduct(vec, vecAxisB);

    // Count the edges for which the projected centre is on the inside.
    int nNoOfEdgesWithin = 0;
    bool bWithin1 = false;
    bool bWithin2 = false;

    if ((fCoorVec1A * fCoorPointB - fCoorPointA * fCoorVec1B) >= 0.0f) {
        nNoOfEdgesWithin++;
        bWithin1 = true;
    }
    if ((fCoorPointA * fCoorVec2B - fCoorVec2A * fCoorPointB) >= 0.0f) {
        nNoOfEdgesWithin++;
        bWithin2 = true;
    }
    if (((fCoorVec2A - fCoorVec1A) * (fCoorPointB - fCoorVec1B) -
         (fCoorVec2B - fCoorVec1B) * (fCoorPointA - fCoorVec1A)) >= 0.0f)
        nNoOfEdgesWithin++;

    // First explicit field uses here keep MSVC's x87 load order in the projections.
    (void)vecAxisB.y;
    (void)vecAxisA.z;
    float fFinalDistance;
    CVector vecFinalPoint;

    // No default in the original, even for a degenerate triangle with no inside edges. // sic
    switch (nNoOfEdgesWithin) {
        case 3:
            fFinalDistance = fabsf(fDistanceToPlane);
            vecFinalPoint = ((const CColSphere*)s)->m_center - normal * fDistanceToPlane;
            break;
        case 2:
            if (!bWithin1) {
                float fLengthSqr = fCoorVec1A * fCoorVec1A + fCoorVec1B * fCoorVec1B;
                float fOnAxis = (fCoorVec1A * fCoorPointA + fCoorVec1B * fCoorPointB) / fLengthSqr;

                if (fOnAxis <= 0.0f) {
                    fFinalDistance = (((const CColSphere*)s)->m_center - vec1).Magnitude();
                    vecFinalPoint = vec1;
                } else if (fOnAxis >= 1.0f) {
                    fFinalDistance = (((const CColSphere*)s)->m_center - vec2).Magnitude();
                    vecFinalPoint = vec2;
                } else {
                    float fToLineDist = (fCoorVec1A * fCoorPointB - fCoorPointA * fCoorVec1B) / sqrtf(fLengthSqr);
                    fFinalDistance = sqrtf(fDistanceToPlane * fDistanceToPlane + fToLineDist * fToLineDist);
                    CVector delta = vec2 - vec1;
                    CVector offset(delta.x * fOnAxis, delta.y * fOnAxis, delta.z * fOnAxis);
                    vecFinalPoint = vec1 + offset;
                }
            } else if (!bWithin2) {
                float fLengthSqr = fCoorVec2A * fCoorVec2A + fCoorVec2B * fCoorVec2B;
                float fOnAxis = (fCoorVec2A * fCoorPointA + fCoorVec2B * fCoorPointB) / fLengthSqr;

                if (fOnAxis <= 0.0f) {
                    fFinalDistance = (((const CColSphere*)s)->m_center - vec1).Magnitude();
                    vecFinalPoint = vec1;
                } else if (fOnAxis >= 1.0f) {
                    fFinalDistance = (((const CColSphere*)s)->m_center - vec3).Magnitude();
                    vecFinalPoint = vec3;
                } else {
                    float fToLineDist = (fCoorVec2A * fCoorPointB - fCoorPointA * fCoorVec2B) / sqrtf(fLengthSqr);
                    fFinalDistance = sqrtf(fDistanceToPlane * fDistanceToPlane + fToLineDist * fToLineDist);
                    CVector delta = vec3 - vec1;
                    CVector offset(delta.x * fOnAxis, delta.y * fOnAxis, delta.z * fOnAxis);
                    vecFinalPoint = vec1 + offset;
                }
            } else {
                float fDeltaA = fCoorVec2A - fCoorVec1A;
                float fDeltaB = fCoorVec2B - fCoorVec1B;
                float fLengthSqr = fDeltaA * fDeltaA + fDeltaB * fDeltaB;
                float fOnAxis =
                    (fDeltaA * (fCoorPointA - fCoorVec1A) + fDeltaB * (fCoorPointB - fCoorVec1B)) / fLengthSqr;

                if (fOnAxis <= 0.0f) {
                    fFinalDistance = (((const CColSphere*)s)->m_center - vec2).Magnitude();
                    vecFinalPoint = vec2;
                } else if (fOnAxis >= 1.0f) {
                    fFinalDistance = (((const CColSphere*)s)->m_center - vec3).Magnitude();
                    vecFinalPoint = vec3;
                } else {
                    float fToLineDist = (fDeltaA * (fCoorPointB - fCoorVec1B) - fDeltaB * (fCoorPointA - fCoorVec1A)) /
                                        sqrtf(fLengthSqr);
                    fFinalDistance = sqrtf(fDistanceToPlane * fDistanceToPlane + fToLineDist * fToLineDist);
                    CVector delta = vec3 - vec2;
                    CVector offset(delta.x * fOnAxis, delta.y * fOnAxis, delta.z * fOnAxis);
                    vecFinalPoint = vec2 + offset;
                }
            }
            break;
        case 1:
            if (bWithin1) {
                fFinalDistance = (((const CColSphere*)s)->m_center - vec3).Magnitude();
                vecFinalPoint = vec3;
            } else if (bWithin2) {
                fFinalDistance = (((const CColSphere*)s)->m_center - vec2).Magnitude();
                vecFinalPoint = vec2;
            } else {
                fFinalDistance = (((const CColSphere*)s)->m_center - vec1).Magnitude();
                vecFinalPoint = vec1;
            }
            break;
    }

    float dsq = fFinalDistance * fFinalDistance;
    if (fFinalDistance < s[3] && dsq < *minDistSq) {
        CVector nrm = ((const CColSphere*)s)->m_center - vecFinalPoint;
        nrm.Normalise();
        cp->point = vecFinalPoint;
        cp->normal = nrm;
        const CColSphere* sp = (const CColSphere*)s;
        memcpy(&cp->surfaceA, &sp->m_Surface, 3);
        cp->surfaceB = tri->m_nMaterial;
        cp->field_24[0] = 0;
        cp->field_28 = s[3] - fFinalDistance;
        *minDistSq = dsq;
        return true;
    }
    return false;
}

#define gStoredTriSet_9dd588 (gStoredTri_9dd564.valid)                                                                               // 0x9dd588 (set by 0x412b10): one name with the array (no alias assumption)
// 0x415ae0
bool TestLineSphere(const float* line, const float* sphere) {
    const float* s = sphere;
    float dx = line[4] - line[0], dy = line[5] - line[1], dz = line[6] - line[2];
    float length = sqrtf(dx * dx + dy * dy + dz * dz);
    float x = s[0] - line[0], y = s[1] - line[1], z = s[2] - line[2];
    if (length < 0.000001f)
        return s[3] * s[3] >= z * z + x * x + y * y;
    float b = -2.0f * (z * dz + x * dx + y * dy);
    float a = length * length;
    float dot = line[2] * s[2] + line[0] * s[0] + line[1] * s[1];
    float c = (s[2] * s[2] + s[1] * s[1] + s[0] * s[0] +
               line[2] * line[2] + line[1] * line[1] + line[0] * line[0]) -
              (dot + dot) - s[3] * s[3];
    float discriminant = b * b - a * 4.0f * c;
    if (!(discriminant >= 0.0f))
        return false;
    float t = (-b - sqrtf(discriminant)) / (a + a);
    return t >= 0.0f && t <= 1.0f;
}
// the line in the col model's space (the inverse of m); shortcut: the original keeps the inverse in a
// function static at 0x9dd4c8 (0x9dd518 for 0x416040), a local here; upgrade if anything reads it there
static CColLine LineToModel_415(const CColLine* line, const CMatrix* m) {
    CMatrix inv;
    inv.m_attached = 0;
    inv.m_ownsAttached = 0;
    InvertMatrix((CMatrix*)m, &inv);
    CVector t1, t2;
    CVector* e = MultiplyMatrixWithVector(&t1, &inv, (CVector*)&line->end);
    return CColLine(*MultiplyMatrixWithVector(&t2, &inv, (CVector*)&line->start), *e);
}

// distance of p from the segment a-b
// 0x415cd0
float DistToLine(const CVector* a, const CVector* b, const CVector* p) {
    float lx = b->x - a->x, ly = b->y - a->y, lz = b->z - a->z;
    float vx = p->x - a->x, vy = p->y - a->y, vz = p->z - a->z;
    float dot = vx * lx + vy * ly + vz * lz;
    if (dot <= 0.0f)
        return sqrt(vx * vx + vy * vy + vz * vz);
    float len2 = lx * lx + ly * ly + lz * lz;
    if (dot >= len2) {
        float wx = p->x - b->x, wy = p->y - b->y, wz = p->z - b->z;
        return sqrt(wx * wx + wy * wy + wz * wz);
    }
    float r = vx * vx + vy * vy + vz * vz - dot * dot / len2;
    if (r <= 0.0f)
        return 0.0f;
    return sqrt(r);
}
static bool SkipSurface_415(char seeThrough, char shootThrough, int s) {
    return (seeThrough && gSurfaceInfos.IsSeeThrough(s)) || (shootThrough && gSurfaceInfos.IsShootThrough(s));
}
// the line (world space) hits anything of the col model placed by m (optionally ignoring see-through /
// shoot-through surfaces)
// 0x415e40
bool TestLineOfSightColModel(const float* line, const CMatrix* m, const CColModel* cm, char seeThrough, char shootThrough) {
    CColData* data = cm->m_pColData;
    if (!data)
        return false;
    static CMatrix matTransform; // 0x9dd4c8 (guard 0x9dd510 bit 1, atexit dtor 0x89d140)
    Invert(*m, matTransform);
    const CColLine* l = (const CColLine*)line;
    CVector t1, t2;
    CVector* e = MultiplyMatrixWithVector(&t1, &matTransform, (CVector*)&l->end);
    CColLine lineTransform(*MultiplyMatrixWithVector(&t2, &matTransform, (CVector*)&l->start), *e);
    if (!TestLineBox(&lineTransform.start.x, &cm->m_vecMin.x))
        return false;
    for (int i = 0; i < (short)data->m_nNumSpheres; i++) {
        if (seeThrough && gSurfaceInfos.IsSeeThrough(data->m_pSpheres[i].m_Surface.m_nMaterial))
            continue;
        if (shootThrough && gSurfaceInfos.IsShootThrough(data->m_pSpheres[i].m_Surface.m_nMaterial))
            continue;
        if (TestLineSphere(&lineTransform.start.x, &data->m_pSpheres[i].m_center.x))
            return true;
    }
    for (int i = 0; i < (short)data->m_nNumBoxes; i++) {
        if ((seeThrough && gSurfaceInfos.IsSeeThrough(data->m_pBoxes[i].m_Surface.m_nMaterial)) ||
            (shootThrough && gSurfaceInfos.IsShootThrough(data->m_pBoxes[i].m_Surface.m_nMaterial)))
            continue;
        if (TestLineBox(&lineTransform.start.x, &data->m_pBoxes[i].m_min.x))
            return true;
    }
    ColDataGetTrianglePlanes(data);
    for (int i = 0; i < (short)data->m_nNumTriangles; i++) {
        if ((seeThrough && gSurfaceInfos.IsSeeThrough(data->m_pTriangles[i].m_nMaterial)) ||
            (shootThrough && gSurfaceInfos.IsShootThrough(data->m_pTriangles[i].m_nMaterial)))
            continue;
        if (TestLineTriangle_412580(&lineTransform.start.x, (const CCompressedVector*)data->m_pVertices, data->m_pTriangles + i,
                                    (const char*)((const CColTrianglePlane*)data->m_pTrianglePlanes + i)))
            return true;
    }
    return false;
}

// by-value view of 0x5b3320 (same x86 ABI as MultiplyMatrixWithVector)
CVector MultiplyMatrixVec(const CMatrix& m, const CVector& v); // 0x5b3320

// the same as 0x4162c0 without the stored triangle, counting triangle hits (0x9dd148)
// 0x416040
bool ProcessLineOfSightColModel2(const float* line, const CMatrix* m, const CColModel* cm, CColPoint* cp, float* minT, char seeThrough, char shootThrough) {
    static CMatrix matTransform; // 0x9dd518 (guard 0x9dd560 bit 1, atexit dtor)
    CColData* data = cm->m_pColData;
    if (!data)
        return false;
    CColData& col = *data;
    Invert(*m, matTransform);
    CColLine lineTransform(MultiplyMatrixVec(matTransform, ((const CColLine*)line)->start),
                           MultiplyMatrixVec(matTransform, ((const CColLine*)line)->end));
    if (!TestLineBox(&lineTransform.start.x, &cm->m_vecMin.x))
        return false;
    float t = *minT;
    for (int i = 0; i < (short)col.m_nNumSpheres; i++) {
        if (seeThrough && gSurfaceInfos.IsSeeThrough(col.m_pSpheres[i].m_Surface.m_nMaterial))
            continue;
        if (shootThrough && gSurfaceInfos.IsShootThrough(col.m_pSpheres[i].m_Surface.m_nMaterial))
            continue;
        ProcessLineSphere(&lineTransform.start.x, &col.m_pSpheres[i].m_center.x, cp, &t);
    }
    for (int i = 0; i < (short)col.m_nNumBoxes; i++) {
        if (seeThrough && gSurfaceInfos.IsSeeThrough(col.m_pBoxes[i].m_Surface.m_nMaterial))
            continue;
        if (shootThrough && gSurfaceInfos.IsShootThrough(col.m_pBoxes[i].m_Surface.m_nMaterial))
            continue;
        ProcessLineBox(&lineTransform.start.x, &col.m_pBoxes[i], cp, &t);
    }
    ColDataGetTrianglePlanes(data);
    for (int i = 0; i < (short)col.m_nNumTriangles; i++) {
        if (seeThrough && gSurfaceInfos.IsSeeThrough(col.m_pTriangles[i].m_nMaterial))
            continue;
        if (shootThrough && gSurfaceInfos.IsShootThrough(col.m_pTriangles[i].m_nMaterial))
            continue;
        if (ProcessLineTriangle(&lineTransform.start.x, (const CCompressedVector*)col.m_pVertices, col.m_pTriangles + i, (char*)col.m_pTrianglePlanes + i * sizeof(CColTrianglePlane), cp, &t, 0))
            gNumLineSphereTests++;
    }
    if (t < *minT) {
        cp->point = MultiplyMatrixVec(*m, cp->point);
        cp->normal = Multiply3x3(*m, cp->normal);
        *minT = t;
        return true;
    }
    return false;
}

// the line (world space) against a col model placed by the matrix: spheres, boxes, then triangles (planes
// computed first), optionally skipping see-through surfaces; a hit nearer than *minT gives the col point
// in world space (and the hit triangle, with its vertices transformed, in stored when given)
// 0x4162c0
bool ProcessLineOfSightColModel(const float* line, const CMatrix* m, const CColModel* cm, CColPoint* cp, float* minT, char seeThrough, char unused, CStoredCollPoly* stored) {
    CColData* data = cm->m_pColData;
    if (!data)
        return false;
    static CStoredCollPoly TempStoredPoly; // 0x9dd564 (guard 0x9dd590 bit 1)
    float dx, dy, dz;
    CColLine TempLine;
    int i;
    const CColLine* l = (const CColLine*)line;
    dx = l->start.x - m->pos.x;
    dy = l->start.y - m->pos.y;
    dz = l->start.z - m->pos.z;
    TempLine.start.x = dx * m->right.x + dy * m->right.y + dz * m->right.z;
    TempLine.start.y = dx * m->up.x + dy * m->up.y + dz * m->up.z;
    TempLine.start.z = dx * m->at.x + dy * m->at.y + dz * m->at.z;
    dx = l->end.x - m->pos.x;
    dy = l->end.y - m->pos.y;
    dz = l->end.z - m->pos.z;
    TempLine.end.x = dx * m->right.x + dy * m->right.y + dz * m->right.z;
    TempLine.end.y = dx * m->up.x + dy * m->up.y + dz * m->up.z;
    TempLine.end.z = dx * m->at.x + dy * m->at.y + dz * m->at.z;
    if (!TestLineBox(&TempLine.start.x, &cm->m_vecMin.x))
        return false;
    float t = *minT;
    for (i = 0; i < (short)data->m_nNumSpheres; i++) {
        if (seeThrough && gSurfaceInfos.IsSeeThrough(data->m_pSpheres[i].m_Surface.m_nMaterial))
            continue;
        ProcessLineSphere(&TempLine.start.x, &data->m_pSpheres[i].m_center.x, cp, &t);
    }
    for (i = 0; i < (short)data->m_nNumBoxes; i++) {
        if (seeThrough && gSurfaceInfos.IsSeeThrough(data->m_pBoxes[i].m_Surface.m_nMaterial))
            continue;
        ProcessLineBox(&TempLine.start.x, &data->m_pBoxes[i], cp, &t);
    }
    ColDataGetTrianglePlanes(data);
    TempStoredPoly.valid = 0;
    for (i = 0; i < (short)data->m_nNumTriangles; i++) {
        if (seeThrough && gSurfaceInfos.IsSeeThrough(data->m_pTriangles[i].m_nMaterial))
            continue;
        ProcessLineTriangle(&TempLine.start.x, (const CCompressedVector*)data->m_pVertices, data->m_pTriangles + i, (char*)data->m_pTrianglePlanes + i * sizeof(CColTrianglePlane), cp, &t, &TempStoredPoly);
    }
    if (t < *minT) {
        cp->point = MultiplyMatrixVec(*m, cp->point);
        cp->normal = Multiply3x3(*m, cp->normal);
        if (TempStoredPoly.valid && stored) {
            *stored = TempStoredPoly;
            stored->verts[0] = MultiplyMatrixVec(*m, stored->verts[0]);
            stored->verts[1] = MultiplyMatrixVec(*m, stored->verts[1]);
            stored->verts[2] = MultiplyMatrixVec(*m, stored->verts[2]);
        }
        *minT = t;
        return true;
    }
    return false;
}

// the vertical line from pos down (or up) to z against the stored triangle (3 vertices, valid flag +0x24,
// cleared when missed): the crossing point goes to out
// 0x4165f0
bool ProcessVerticalLineStoredTri(const float* pos, float z, CVector* out, float* tri) {
    if (!((char*)tri)[0x24])
        return false;
    CVector ab, ac;
    ab.x = tri[3] - tri[0];
    ab.y = tri[4] - tri[1];
    ab.z = tri[5] - tri[2];
    ac.x = tri[6] - tri[0];
    ac.y = tri[7] - tri[1];
    ac.z = tri[8] - tri[2];
    CVector n;
    n = (n = CrossProduct(ac, ab));
    n.Normalise();
    float d = n.z * tri[2] + n.y * tri[1] + n.x * tri[0];
    int axis;
    if (fabs(n.x) > fabs(n.y) && fabs(n.x) > fabs(n.z))
        axis = n.x <= 0.0f ? 1 : 0;
    else if (fabs(n.y) <= fabs(n.z))
        axis = n.z <= 0.0f ? 5 : 4;
    else
        axis = n.y <= 0.0f ? 3 : 2;
    float sx = pos[0], sy = pos[1], sz = pos[2];
    float s = sx * n.x + sy * n.y + sz * n.z - d;
    if ((n.z * z + sx * n.x + sy * n.y - d) * s <= 0.0) {
        float t = (((d - sx * n.x) - sy * n.y) - sz * n.z) / (0.0f * n.y + 0.0f * n.x + (z - sz) * n.z);
        CVector p;
        p.x = sx + t * 0.0f;
        p.y = sy + t * 0.0f;
        p.z = (z - sz) * t + sz;
        int u, v, b = 3, c = 6;
        float p0, p1;
        switch (axis) {
            case 0:
                u = 1;
                v = 2;
                p0 = p.y;
                p1 = p.z;
                break;
            case 1:
                u = 1;
                v = 2;
                p0 = p.y;
                p1 = p.z;
                b = 6;
                c = 3;
                break;
            case 2:
                u = 2;
                v = 0;
                p0 = p.z;
                p1 = p.x;
                break;
            case 3:
                u = 2;
                v = 0;
                p0 = p.z;
                p1 = p.x;
                b = 6;
                c = 3;
                break;
            case 4:
                u = 0;
                v = 1;
                p0 = p.x;
                p1 = p.y;
                break;
            default:
                u = 0;
                v = 1;
                p0 = p.x;
                p1 = p.y;
                b = 6;
                c = 3;
                break;
        }
        float a0 = tri[u], a1 = tri[v], b0 = tri[b + u], b1 = tri[b + v], c0 = tri[c + u], c1 = tri[c + v];
        if (!((c0 - a0) * (p1 - a1) - (c1 - a1) * (p0 - a0) < 0.0) && !((b0 - a0) * (p1 - a1) - (b1 - a1) * (p0 - a0) > 0.0) && (p1 - c1) * (b0 - c0) - (p0 - c0) * (b1 - c1) >= 0.0) {
            *out = p;
            return true;
        }
    }
    ((char*)tri)[0x24] = 0;
    return false;
}

// 0x416ad0
bool TestSphereSweepSphere_416ad0(const float* a, const float* b, const CColSphere* sphere) {
    const CColSphere& target = *sphere;
    if ((unsigned char)TestSphereSphere_4107d0(a, &target.m_center.x))
        return true;
    if ((unsigned char)TestSphereSphere_4107d0(b, &target.m_center.x))
        return true;
    CColLine line(*(const CVector*)a, *(const CVector*)b);
    CColSphere expanded = target;
    expanded.m_radius += a[3];
    if (TestLineSphere(&line.start.x, &expanded.m_center.x))
        return true;
    return false;
}

// 0x416b50
void ClosestPointOnSegment_416b50(const CVector* point, const CVector* start, const CVector* end, CVector* out) {
    CVector offset = CVector(point->x - start->x, point->y - start->y, point->z - start->z);
    CVector direction = CVector(end->x - start->x, end->y - start->y, end->z - start->z);
    float length = sqrt(direction.MagnitudeSqr());
    float reciprocalLength = 1.0f / length;
    // The original normalises even a zero-length segment.
    direction.x *= reciprocalLength;
    direction.y *= reciprocalLength;
    direction.z *= reciprocalLength;
    float projection = direction.x * offset.x + direction.y * offset.y + direction.z * offset.z;
    if (projection < 0.0f) {
        *out = *start;
        return;
    }
    if (projection > length) {
        *out = *end;
        return;
    }
    CVector projected = CVector(
        direction.x * projection, direction.y * projection, direction.z * projection);
    CVector result = CVector(start->x + projected.x, projected.y + start->y, start->z + projected.z);
    *out = result;
}

// 0x416cc0
void ClosestPointsOnTriangleEdges_416cc0(const void*, const CVector* corners,
                                         const CVector* point, CVector* closest) {
    ClosestPointOnSegment_416b50(point, &corners[1], &corners[0], &closest[0]);
    ClosestPointOnSegment_416b50(point, &corners[2], &corners[1], &closest[1]);
    ClosestPointOnSegment_416b50(point, &corners[0], &corners[2], &closest[2]);
}

// 0x416d10
void ProjectPointOntoTriangleEdges_416d10(const void*, const CVector* corners, CVector* point) {
    CVector closest[3];
    ClosestPointOnSegment_416b50(point, &corners[1], &corners[0], &closest[0]);
    ClosestPointOnSegment_416b50(point, &corners[2], &corners[1], &closest[1]);
    ClosestPointOnSegment_416b50(point, &corners[0], &corners[2], &closest[2]);
    SelectClosestOfThree(closest, point);
}

// 0x416d60
bool TestSphereSweepList_416d60(const CColSphere* sphere, const CVector* move,
                                int count, const CSphereSweepCandidate* in, int* countOut,
                                CSphereSweepCandidate* out) {
    CColSphere start = *sphere;
    float endX = sphere->m_center.x + move->x;
    float endY = sphere->m_center.y + move->y;
    float endZ = sphere->m_center.z + move->z;
    CVector endCenter = CVector(endX, endY, endZ);
    CColSphere end;
    end.m_center = endCenter;
    end.m_radius = sphere->m_radius;
    CColSphere baseStart = start;
    CColSphere baseEnd = end;
    const CColData* data; // sic: unset while the list starts with a continuation record
    const CCompressedVector* vertices;
    CColTriangle* triangles;
    const CColTrianglePlane* planes;

    const CSphereSweepCandidate* c = in;
    for (int i = 0; i < count; ++i, ++c) {
        const CSphereSweepCandidate& candidate = *c;
        if (candidate.entity) {
            CEntity* entity = candidate.entity;
            start = baseStart;
            end = baseEnd;
            CMatrix* transform = entity->GetMatrix();
            data = (const CColData*)entity->GetColModel()->m_pColData;
            if (!data)
                continue;
            vertices = (const CCompressedVector*)data->m_pVertices;
            triangles = data->m_pTriangles;
            planes = (const CColTrianglePlane*)data->m_pTrianglePlanes;
            CMatrix inverse;
            inverse.m_attached = 0;
            inverse.m_ownsAttached = 0;
            Invert(*transform, inverse);
            CColLine world(start.m_center, end.m_center);
            CVector ta, tb;
            CColLine local(*MultiplyMatrixWithVector(&ta, &inverse, &world.start), *MultiplyMatrixWithVector(&tb, &inverse, &world.end));
            start.m_center = local.start;
            end.m_center = local.end;
            int n = *countOut;
            out[n].entity = entity;
            out[n].type = CSphereSweepCandidate::End;
        }

        switch (candidate.type) {
            case CSphereSweepCandidate::Triangle: {
                unsigned short index = candidate.triangle;
                if (index < 0x7fff) {
                    if (!TestSphereSweepTriangle_4143c0(&start.m_center.x, &end.m_center.x, triangles + index,
                                                        planes + index, vertices))
                        continue;
                    int n = (*countOut)++;
                    out[n].triangle = index;
                    out[n].type = CSphereSweepCandidate::Triangle;
                } else {
                    index = 0xffff - index;
                    // the reverse direction: the sweep from the end back to the start
                    if (!TestSphereSweepTriangle_4143c0(&end.m_center.x, &start.m_center.x, triangles + index,
                                                        planes + index, vertices))
                        continue;
                    int n = (*countOut)++;
                    out[n].triangle = 0xffff - index;
                    out[n].type = CSphereSweepCandidate::Triangle;
                }
                break;
            }
            case CSphereSweepCandidate::Sphere: {
                unsigned short index = candidate.sphere;
                CColSphere* spheres = data->m_pSpheres;
                if (!TestSphereSweepSphere_416ad0(&start.m_center.x, &end.m_center.x, spheres + index))
                    continue;
                int n = (*countOut)++;
                out[n].sphere = index;
                out[n].type = CSphereSweepCandidate::Sphere;
                break;
            }
            case CSphereSweepCandidate::Box: {
                unsigned short index = candidate.box;
                CColBox* boxes = data->m_pBoxes;
                if (!TestSphereSweepBox_413bf0(&start.m_center.x, end.m_center, boxes + index))
                    continue;
                int n = (*countOut)++;
                out[n].box = index;
                out[n].type = CSphereSweepCandidate::Box;
                break;
            }
            default:
                continue;
        }
        int n = *countOut;
        out[n].type = CSphereSweepCandidate::End;
        out[n].entity = 0;
    }
    return *countOut > 0;
}

// 0x417100
void ColModelGetTrianglePlanes(CColModel* m) {
    if (m->m_pColData)
        ColDataGetTrianglePlanes(m->m_pColData);
}

// ProcessColModels scratch (statics of 0x417140; names from use). Sphere records are 0x14 bytes
// (centre, radius, surface +0x10, piece +0x11, light +0x12).
// They are function statics of 0x417140 (in its body): init guard 0x9e0538, bits 1/2/4 for the CColSphere /
// CColLine arrays (empty ctors), bits 8/0x10 for the two matrices (attached rw matrix cleared, atexit dtors
// 0x89d170/0x89d160). The plain int / char arrays have no guard; they sit with the others in .bss.
// a sphere / disk record (centre, radius, surface) copied with its centre moved by m
static void SphereToSpace_417(CColSphere* out, CColSphere* in, CMatrix* m) {
    CVector t;
    out->m_radius = in->m_radius;
    out->m_center = *MultiplyMatrixWithVector(&t, m, &in->m_center);
    out->m_Surface.m_nMaterial = in->m_Surface.m_nMaterial;
    out->m_Surface.m_nPiece = in->m_Surface.m_nPiece;
    out->m_Surface.m_nLighting = in->m_Surface.m_nLighting;
}
// the same for a disk (its start sphere; material, flag and light are the surface bytes)
static void DiskToSpace_417(CColSphere* out, CColDisk* in, CMatrix* m) {
    CVector t;
    out->m_radius = in->startRadius;
    out->m_center = *MultiplyMatrixWithVector(&t, m, &in->start);
    out->m_Surface.m_nMaterial = in->material;
    out->m_Surface.m_nPiece = in->flag;
    out->m_Surface.m_nLighting = in->light;
}
static void PointToWorld_417(CColPoint* cp, CMatrix* m) {
    CVector t;
    cp->point = *MultiplyMatrixWithVector(&t, m, &cp->point);
    cp->normal = *Multiply3x3_MV(&t, m, &cp->normal);
}
// the disk's surface height over a hit point p (disk space): the disk sphere's top above p's xy
static float DiskHeight_417(const CColDisk* disk, const CVector& p) {
    float dy = p.y - disk->start.y;
    float dx = p.x - disk->start.x;
    return sqrt(disk->startRadius * disk->startRadius - dy * dy - dx * dx) + p.z;
}
static void SetSurfaceA_417(CColPoint* cp, const CColSphere* s) {
    cp->surfaceA = s->m_Surface.m_nMaterial;
    cp->field_21 = s->m_Surface.m_nPiece;
    cp->field_22 = s->m_Surface.m_nLighting;
}
static void SetSurfaceDisk_417(CColPoint* cp, const CColDisk* s) {
    cp->surfaceA = s->material;
    cp->field_21 = s->flag;
    cp->field_22 = s->light;
}

// Collision of col model A (placed by mA) against col model B (placed by mB): A's spheres against B's
// spheres, disks, boxes and triangles (in B's space), A's lines (or disks: their hits set the line
// distances, e.g. wheels) against B, then B's spheres against A's triangles and boxes (in A's space,
// surfaces swapped back). Col points (0x2c each, up to 32) in world space; returns their number. With
// split, hits of A spheres with piece <= 2 each get their own col point.
// 0x417120
void ColModelFreePlanes(CColModel* p0) {
    if (p0->m_pColData) {
        ColDataFreePlanes(p0->m_pColData);
    }
}

// 0x89d170 target: ??__FgColMatAtoB_9e04f0@?1??ProcessColModels@@YAHPAVCMatrix@@PAVCColModel@@01PAVCColPoint@@2PAM_N@Z@YAXXZ
// 0x89d160 target: ??__FgColMatBtoA_9e04a8@?1??ProcessColModels@@YAHPAVCMatrix@@PAVCColModel@@01PAVCColPoint@@2PAM_N@Z@YAXXZ
// 0x417140
int ProcessColModels(CMatrix* mA, CColModel* cmA, CMatrix* mB, CColModel* cmB, CColPoint* points, CColPoint* linePoints, float* lineDists, bool split) {
    static CColSphere gColSpheresA_9dfaa8[128]; // 0x9dfaa8 A's spheres (or disks) in B's space (guard 0x9e0538 bit 1)
    static CColSphere gColSpheresB_9deea8[128]; // 0x9deea8 B's spheres, then B's disks, in A's space (bit 2)
    static CColLine gColLinesA_9de038[16];      // 0x9de038 A's lines in B's space (bit 4)
    static CMatrix gColMatAtoB_9e04f0;          // 0x9e04f0 inverse(B) * A (bit 8, atexit dtor 0x89d170)
    static CMatrix gColMatBtoA_9e04a8;          // 0x9e04a8 inverse(A) * B (bit 0x10, atexit dtor 0x89d160)
    static int gColSphereIdxA_9df8a8[128];      // 0x9df8a8 A's spheres touching B's box
    static int gColSphereIdxB_9deca8[128];      // 0x9deca8 B's spheres touching A's box
    static int gColBoxIdxB_9deba8[64];          // 0x9deba8 B's boxes touching A's bounding sphere
    static int gColTriIdxB_9de248[600];         // 0x9de248 B's triangles touching A's bounding sphere
    static char gColLineHit_9de238[16];         // 0x9de238 per line of A: hit
    static int gColLineIdx_9ddff8[16];          // 0x9ddff8 A's lines tested (all of them)
    static int gColTriIdxA_9dd698[600];         // 0x9dd698 A's triangles touching B's bounding sphere
    static int gColBoxIdxA_9dd598[64];          // 0x9dd598 A's boxes touching B's bounding sphere
    CColData* dA = cmA->m_pColData;
    CColData* dB = cmB->m_pColData;
    if (!dA || !dB)
        return 0;
    CVector t;
    gColMatAtoB_9e04f0 = *InvertMatrix(mB, &gColMatAtoB_9e04f0);
    gColMatAtoB_9e04f0 = gColMatAtoB_9e04f0 * *mA;
    float sA[4]; // A's bounding sphere in B's space
    sA[3] = cmA->m_boundSphere.m_radius;
    *(CVector*)sA = *MultiplyMatrixWithVector(&t, &gColMatAtoB_9e04f0, &cmA->m_boundSphere.m_center);
    if (!TestSphereBox(sA, &cmB->m_vecMin.x))
        return 0;
    gColMatBtoA_9e04a8 = *InvertMatrix(mA, &gColMatBtoA_9e04a8);
    gColMatBtoA_9e04a8 = gColMatBtoA_9e04a8 * *mB;

    for (int i = 0; i < (short)dA->m_nNumSpheres; i++)
        SphereToSpace_417(gColSpheresA_9dfaa8 + i, dA->m_pSpheres + i, &gColMatAtoB_9e04f0);
    int nSphA = 0;
    for (int i = 0; i < (short)dA->m_nNumSpheres; i++)
        if (TestSphereBox(&gColSpheresA_9dfaa8[i].m_center.x, &cmB->m_vecMin.x))
            gColSphereIdxA_9df8a8[nSphA++] = i;
    for (int i = 0; i < (short)dB->m_nNumSpheres; i++)
        SphereToSpace_417(gColSpheresB_9deea8 + i, dB->m_pSpheres + i, &gColMatBtoA_9e04a8);
    int nSphB = 0;
    for (int i = 0; i < (short)dB->m_nNumSpheres; i++)
        if (TestSphereBox(&gColSpheresB_9deea8[i].m_center.x, &cmA->m_vecMin.x))
            gColSphereIdxB_9deca8[nSphB++] = i;
    if (!nSphA && !dA->m_nNoOfLines && !nSphB)
        return 0;

    int nDiskB = 0;
    if ((dB->m_flags & 1) && dB->m_nNoOfLines) {
        for (int i = 0; i < dB->m_nNoOfLines; i++)
            DiskToSpace_417(gColSpheresB_9deea8 + ((short)dB->m_nNumSpheres + i), dB->m_pDisks + i, &gColMatBtoA_9e04a8);
        int* idx = gColSphereIdxB_9deca8; // sic: overwrites the sphere list from its start, disk numbers unshifted
        for (int i = 0; i < dB->m_nNoOfLines; i++)
            if (TestSphereBox(&gColSpheresB_9deea8[(short)dB->m_nNumSpheres + i].m_center.x, &cmA->m_vecMin.x)) {
                nDiskB++;
                *idx++ = i;
                if (idx >= gColSphereIdxB_9deca8 + 128)
                    break;
            }
    }
    int nBoxB = 0;
    for (int i = 0; i < (short)dB->m_nNumBoxes; i++)
        if (TestSphereBox(sA, &dB->m_pBoxes[i].m_min.x)) {
            gColBoxIdxB_9deba8[nBoxB++] = i;
            if (nBoxB >= 64)
                break;
        }
    ColDataGetTrianglePlanes(dB);
    CColTrianglePlane* planesB = (CColTrianglePlane*)dB->m_pTrianglePlanes;
    int nTriB = 0;
    if ((short)dB->m_nNumTriangles) {
        if (dB->m_flags & 2) {
            // triangle sections (0x1c: box, first +0x18, last +0x1a) stored backwards before the triangles
            for (int s = 0; s < dB->GetNumFaceGroups(); s++) {
                const CColFaceGroup* sec = dB->GetFaceGroup(s);
                if (!TestSphereBox(sA, &sec->m_min.x))
                    continue;
                for (int i = sec->m_nFirstTriangle; i <= sec->m_nLastTriangle; i++)
                    if (TestSphereTriangle(sA, (const CCompressedVector*)dB->m_pVertices, dB->m_pTriangles + i, planesB + i)) {
                        gColTriIdxB_9de248[nTriB++] = i;
                        if (nTriB >= 0x257)
                            break;
                    }
            }
        } else {
            for (int i = 0; i < (short)dB->m_nNumTriangles; i++)
                if (TestSphereTriangle(sA, (const CCompressedVector*)dB->m_pVertices, dB->m_pTriangles + i, planesB + i)) {
                    gColTriIdxB_9de248[nTriB++] = i;
                    if (nTriB >= 0x257)
                        break;
                }
        }
    }
    if (!nSphB && !nBoxB && !nTriB)
        return 0;

    // A's spheres against B
    int n = 0;
    points->field_28 = -1.0f;
    for (int k = 0; k < nSphA; k++) {
        float minD = 1e24f;
        const CColSphere* sphA = dA->m_pSpheres + gColSphereIdxA_9df8a8[k];
        const float* s = &gColSpheresA_9dfaa8[gColSphereIdxA_9df8a8[k]].m_center.x;
        bool hit = false;
        for (int j = 0; j < nSphB; j++) {
            int idx = gColSphereIdxB_9deca8[j];
            const float* o;
            if (idx < (short)dB->m_nNumSpheres)
                o = &dB->m_pSpheres[idx].m_center.x;
            else if ((dB->m_flags & 1) && dB->m_nNoOfLines)
                o = &dB->m_pDisks[idx - (short)dB->m_nNumSpheres].start.x;
            else
                continue;
            if (ProcessSphereSphere_414b00(s, o, points + n, &minD))
                hit = true;
        }
        CColPoint* cp = points + n;
        for (int j = 0; j < nBoxB; j++)
            if (ProcessSphereBox(s, dB->m_pBoxes + gColBoxIdxB_9deba8[j], cp, &minD)) {
                SetSurfaceA_417(cp, sphA);
                if (!split || sphA->m_Surface.m_nPiece > 2 || n >= 31)
                    hit = true;
                else {
                    n++;
                    minD = 1e24f;
                    cp = points + n;
                    hit = false;
                    cp->field_28 = -1.0f;
                }
            }
        cp = points + n;
        for (int j = 0; j < nTriB; j++) {
            int ti = gColTriIdxB_9de248[j];
            if (ProcessSphereTriangle(s, (char*)dB->m_pVertices, dB->m_pTriangles + ti, (char*)dB->m_pTrianglePlanes + ti * sizeof(CColTrianglePlane), cp, &minD)) {
                if (!split || sphA->m_Surface.m_nPiece > 2 || n >= 31)
                    hit = true;
                else {
                    n++;
                    minD = 1e24f;
                    cp = points + n;
                    hit = false;
                    cp->field_28 = -1.0f;
                }
            }
        }
        if (hit) {
            if (n >= 31)
                break;
            n++;
            points[n].field_28 = -1.0f;
        }
    }

    // A's lines or disks against B
    if (!(dA->m_flags & 1)) {
        for (int i = 0; i < dA->m_nNoOfLines; i++) {
            CColLine* l = dA->m_pLines + i;
            gColLinesA_9de038[i].start = *MultiplyMatrixWithVector(&t, &gColMatAtoB_9e04f0, &l->start);
            gColLinesA_9de038[i].end = *MultiplyMatrixWithVector(&t, &gColMatAtoB_9e04f0, &l->end);
        }
        int nLines = 0;
        for (int i = 0; i < dA->m_nNoOfLines; i++) {
            gColLineIdx_9ddff8[i] = i;
            nLines = i + 1;
        }
        for (int k = 0; k < nLines; k++) {
            int li = gColLineIdx_9ddff8[k];
            const float* l = &gColLinesA_9de038[li].start.x;
            CColPoint* lp = linePoints + li;
            gColLineHit_9de238[k] = 0;
            for (int j = 0; j < nSphB; j++)
                if (ProcessLineSphere(l, &dB->m_pSpheres[gColSphereIdxB_9deca8[j]].m_center.x, lp, &lineDists[li]))
                    gColLineHit_9de238[k] = 1;
            for (int j = 0; j < nBoxB; j++)
                if (ProcessLineBox(l, dB->m_pBoxes + gColBoxIdxB_9deba8[j], lp, &lineDists[li]))
                    gColLineHit_9de238[k] = 1;
            for (int j = 0; j < nTriB; j++) {
                int ti = gColTriIdxB_9de248[j];
                if (ProcessLineTriangle(l, (const CCompressedVector*)dB->m_pVertices, dB->m_pTriangles + ti, (char*)dB->m_pTrianglePlanes + ti * sizeof(CColTrianglePlane), lp, &lineDists[li], 0))
                    gColLineHit_9de238[k] = 1;
            }
            if (gColLineHit_9de238[k])
                PointToWorld_417(linePoints + gColLineIdx_9ddff8[k], mB);
        }
    } else {
        for (int i = 0; i < dA->m_nNoOfLines; i++)
            dA->m_pDisks[i].start.z = lineDists[i]; // the disk centre's z from the line distance
        for (int i = 0; i < dA->m_nNoOfLines; i++)
            DiskToSpace_417(gColSpheresA_9dfaa8 + i, dA->m_pDisks + i, &gColMatAtoB_9e04f0);
        CColPoint* cp = (points + n);
        for (int i = 0; i < dA->m_nNoOfLines; i++) {
            const CColDisk* disk = dA->m_pDisks + i;
            const float* s = &gColSpheresA_9dfaa8[i].m_center.x;
            CColPoint* lp = linePoints + i;
            float* ld = &lineDists[i];
            gColLineHit_9de238[i] = 0;
            cp->field_28 = -1.0f;
            if (!TestSphereBox(s, &cmB->m_vecMin.x))
                continue;
            float minD = 1e24f, best = 1e24f;
            bool hit = false;
            for (int j = 0; j < nSphB; j++)
                if (ProcessSphereSphere_414b00(s, &dB->m_pSpheres[gColSphereIdxB_9deca8[j]].m_center.x, cp, &minD)) {
                    CVector p = *MultiplyMatrixWithVector(&t, &gColMatBtoA_9e04a8, &cp->point);
                    CVector unused;
                    Multiply3x3_MV(&unused, &gColMatBtoA_9e04a8, &cp->normal); // result unused in the original
                    float h = DiskHeight_417(disk, p);
                    if (*ld <= h) {
                        gColLineHit_9de238[i] = 1;
                        *ld = h;
                        lp->Assign(cp);
                        lp->field_28 = cp->field_28;
                        SetSurfaceDisk_417(lp, disk);
                    }
                    minD = 1e24f;
                }
            for (int j = 0; j < nBoxB; j++) {
                if (ProcessSphereBox(s, dB->m_pBoxes + gColBoxIdxB_9deba8[j], cp, &minD)) {
                    CVector p = *MultiplyMatrixWithVector(&t, &gColMatBtoA_9e04a8, &cp->point);
                    CVector nrm = *Multiply3x3_MV(&t, &gColMatBtoA_9e04a8, &cp->normal);
                    if (disk->start.z <= p.z || nrm.z <= 0.5f) {
                        if (best > minD) {
                            best = minD;
                            SetSurfaceDisk_417(cp, disk);
                            hit = true;
                        }
                    } else {
                        float h = DiskHeight_417(disk, p);
                        if (*ld <= h) {
                            if (h - *ld > (float)(disk->startRadius * 0.35f)) {
                                SetSurfaceDisk_417(cp, disk);
                                best = minD;
                                hit = true;
                            }
                            gColLineHit_9de238[i] = 1;
                            *ld = h;
                            lp->Assign(cp);
                            lp->field_28 = cp->field_28;
                            SetSurfaceDisk_417(lp, disk);
                        }
                    }
                }
                minD = 1e24f;
            }
            CColPoint tcp;
            memcpy(&tcp, cp, 0x2c);
            for (int j = 0; j < nTriB; j++) {
                int ti = gColTriIdxB_9de248[j];
                tcp.field_28 = -1.0f;
                if (ProcessSphereTriangle(s, (char*)dB->m_pVertices, dB->m_pTriangles + ti, (char*)dB->m_pTrianglePlanes + ti * sizeof(CColTrianglePlane), &tcp, &minD)) {
                    const CColTrianglePlane* pl = planesB + ti;
                    float nx = pl->normalX * 0.000244140625;
                    float ny = pl->normalY * 0.000244140625;
                    float nz = pl->normalZ * 0.000244140625;
                    if (0.3f < nz && mB->at.z > 0.9f) { // a flat enough triangle on an upright B: its own normal
                        tcp.normal.x = nx;
                        tcp.normal.y = ny;
                        tcp.normal.z = nz;
                    }
                    if (DiskTriangleHit_4123f0(&tcp, &gColMatBtoA_9e04a8, disk, cp, &gColLineHit_9de238[i], ld, lp))
                        hit = true;
                }
            }
            if (hit && n < 31) {
                n++;
                points[n].field_28 = -1.0f;
                cp = (points + n);
            }
            if (gColLineHit_9de238[i])
                PointToWorld_417(lp, mB);
            else
                *ld = -1e8f;
        }
    }
    for (int i = 0; i < n; i++)
        PointToWorld_417(points + i, mB);

    // B's spheres against A's triangles and boxes
    int nRev = 0;
    if (nSphB > 0 && ((short)dA->m_nNumTriangles || (short)dA->m_nNumBoxes)) {
        float sB[4]; // B's bounding sphere in A's space
        sB[3] = cmB->m_boundSphere.m_radius;
        *(CVector*)sB = *MultiplyMatrixWithVector(&t, &gColMatBtoA_9e04a8, &cmB->m_boundSphere.m_center);
        int nTriA = 0, nBoxA = 0;
        if ((short)dA->m_nNumTriangles) {
            if (cmA->m_pColData)
                ColDataGetTrianglePlanes(cmA->m_pColData);
            for (int i = 0; i < (short)dA->m_nNumTriangles; i++)
                if (TestSphereTriangle(sB, (const CCompressedVector*)dA->m_pVertices, dA->m_pTriangles + i, (const CColTrianglePlane*)dA->m_pTrianglePlanes + i)) {
                    gColTriIdxA_9dd698[nTriA++] = i;
                    if (nTriA >= 0x257)
                        break;
                }
        }
        for (int i = 0; i < (short)dA->m_nNumBoxes; i++)
            if (TestSphereBox(sB, &dA->m_pBoxes[i].m_min.x))
                gColBoxIdxA_9dd598[nBoxA++] = i;
        int nB = nSphB - nDiskB;
        if (nTriA) {
            CColPoint* cp = points + n;
            cp->field_28 = -1.0f;
            for (int k = 0; k < nB; k++) {
                float minD = 1e24f;
                bool hit = false;
                const float* s = &gColSpheresB_9deea8[gColSphereIdxB_9deca8[k]].m_center.x;
                for (int j = 0; j < nTriA; j++) {
                    int ti = gColTriIdxA_9dd698[j];
                    if (ProcessSphereTriangle(s, (char*)dA->m_pVertices, dA->m_pTriangles + ti, (char*)dA->m_pTrianglePlanes + ti * sizeof(CColTrianglePlane), cp, &minD))
                        hit = true;
                }
                if (hit) {
                    float* nrm = &cp->normal.x;
                    nrm[0] = (float)(nrm[0] * -1.0);
                    nrm[1] = (float)(nrm[1] * -1.0);
                    nrm[2] = (float)(nrm[2] * -1.0);
                    if (n >= 31)
                        break;
                    nRev++;
                    n++;
                    points[n].field_28 = -1.0f;
                    cp = points + n;
                }
            }
        }
        if (nBoxA && nB > 0) {
            for (int k = 0; k < nB; k++) {
                float minD = 1e24f;
                const CColSphere* sphB = dB->m_pSpheres + gColSphereIdxB_9deca8[k];
                const float* s = &gColSpheresB_9deea8[gColSphereIdxB_9deca8[k]].m_center.x;
                CColPoint* cp = points + n;
                for (int j = 0; j < nBoxA; j++) {
                    const CColBox* box = dA->m_pBoxes + gColBoxIdxA_9dd598[j];
                    if (ProcessSphereBox(s, box, cp, &minD)) {
                        cp->surfaceA = box->m_Surface.m_nMaterial;
                        cp->field_21 = box->m_Surface.m_nPiece;
                        cp->field_22 = box->m_Surface.m_nLighting;
                        cp->surfaceB = sphB->m_Surface.m_nMaterial;
                        cp->field_24[0] = sphB->m_Surface.m_nPiece;
                        cp->field_24[1] = sphB->m_Surface.m_nLighting;
                        float* nrm = &cp->normal.x;
                        nrm[0] = (float)(nrm[0] * -1.0);
                        nrm[1] = (float)(nrm[1] * -1.0);
                        nrm[2] = (float)(nrm[2] * -1.0);
                        if (n >= 31)
                            break;
                        nRev++;
                        n++;
                        points[n].field_28 = -1.0f;
                        cp = points + n;
                    }
                }
            }
        }
    }
    // the B-against-A points: into world space by A's matrix, surfaces swapped to A, B
    for (int i = n - nRev; i < n; i++) {
        CColPoint* cp = points + i;
        PointToWorld_417(cp, mA);
        unsigned char surf = cp->surfaceA;
        unsigned char piece = cp->field_21;
        unsigned char l = cp->field_22;
        cp->surfaceA = cp->surfaceB;
        cp->field_21 = cp->field_24[0];
        cp->surfaceB = surf;
        cp->field_24[0] = piece;
        cp->field_22 = cp->field_24[1];
        cp->field_24[1] = l;
    }
    return n;
}

// a hit record in the sweep list (0x10 each): type (1 triangle, 2 sphere, 3 box), the entity (first record
// of an entity only), triangle +8 (negative: back face), sphere +0xa, box +0xc
static __forceinline bool AddSweepHit_4189(CSphereSweepCandidate* list, char& first, CEntity* e, int type,
                             unsigned short CSphereSweepCandidate::*field, short idx) {
    int n = gSweepListCount;
    if (n >= 0x63)
        return false;
    list[n].type = 0;
    if (!first) {
        list[n].entity = e;
        first = 1;
    } else
        list[n].entity = 0;
    n = gSweepListCount++;
    list[n].*field = (unsigned short)idx;
    list[n].type = (unsigned char)type;
    return true;
}
// the sphere moving from its centre to p against one entity's col model (in model space): spheres,
// triangles (both faces when 0x9dd15c is set and the face is near vertical) and boxes hit are added to the
// sweep list; true when the list is full or something was added
// the moving sphere against one entity
// 0x418950
bool SphereCastVsEntity(void* sphere_, void* p_, CEntity* ent) {
    const float* sphere = (const float*)sphere_;
    const CVector& p = *(const CVector*)p_;
    CEntity* e = ent;
    char first = 0;
    if (!(e->m_flags & 1) || gCamera.IsExtraEntityToIgnore(e))
        return false;
    CMatrix inv;
    inv.m_attached = 0;
    inv.m_ownsAttached = 0;
    InvertMatrix(e->GetMatrix(), &inv);
    CColLine world(*(const CVector*)sphere, p);
    CVector t1, t2;
    CVector* b = MultiplyMatrixWithVector(&t1, &inv, &world.end);
    CColLine local(*MultiplyMatrixWithVector(&t2, &inv, &world.start), *b);
    CColSphere sa, sb;
    sa.Set(sphere[3], local.start, 0, 0, 0xff);
    sb.Set(sphere[3], local.end, 0, 0, 0xff);
    CColModel* cm = e->GetColModel();
    CColData* data = cm->m_pColData;
    if (!data)
        return false;
    CColBox box;
    box.Set(*(CVector*)cm, cm->m_vecMax, 0, 0, 0xff);
    if (!TestSphereSweepBox_413bf0(&sa.m_center.x, sb.m_center, &box))
        return false;
    CSphereSweepCandidate* list = gColBufB_9dd144;
    for (int i = (short)data->m_nNumSpheres - 1; i >= 0; i--)
        if (TestSphereSweepSphere_416ad0(&sa.m_center.x, &sb.m_center.x, data->m_pSpheres + i) && !AddSweepHit_4189(list, first, e, 2, &CSphereSweepCandidate::sphere, (short)i))
            return true;
    char backFaces = g_9dd15c_4196;
    if (cm->m_pColData)
        ColDataGetTrianglePlanes(cm->m_pColData);
    CCompressedVector* verts = (CCompressedVector*)data->m_pVertices;
    CColTrianglePlane* planes = (CColTrianglePlane*)data->m_pTrianglePlanes;
    CColTriangle* tris = data->m_pTriangles;
    if ((short)data->m_nNumTriangles) {
        if (!((char)data->m_flags & 2)) {
            for (int i = (short)data->m_nNumTriangles - 1; i >= 0; i--) {
                CColTriangle* tri = tris + i;
                CColTrianglePlane* pl = planes + i;
                if (TestSphereSweepTriangle_4143c0(&sa.m_center.x, &sb.m_center.x, tri, pl, verts) && !AddSweepHit_4189(list, first, e, 1, &CSphereSweepCandidate::triangle, (short)i))
                    return true;
                if (backFaces && fabs((float)(pl->normalZ * 0.000244140625)) < 0.05f && TestSphereSweepTriangle_4143c0(&sb.m_center.x, &sa.m_center.x, tri, pl, verts) && !AddSweepHit_4189(list, first, e, 1, &CSphereSweepCandidate::triangle, (short)(-1 - i)))
                    return true;
            }
        } else {
            for (int k = 0; k < data->GetNumFaceGroups(); k++) {
                CColFaceGroup* grp = data->GetFaceGroup(k);
                CColBox sb2;
                sb2.Set(grp->m_min, grp->m_max, 0, 0, 0xff);
                if (!TestSphereSweepBox_413bf0(&sa.m_center.x, sb.m_center, &sb2))
                    continue;
                for (int i = grp->m_nFirstTriangle; i <= grp->m_nLastTriangle; i++) {
                    CColTriangle* tri = tris + i;
                    CColTrianglePlane* pl = planes + i;
                    if (TestSphereSweepTriangle_4143c0(&sa.m_center.x, &sb.m_center.x, tri, pl, verts) && !AddSweepHit_4189(list, first, e, 1, &CSphereSweepCandidate::triangle, (short)i))
                        return true;
                    if (backFaces && fabs((float)(pl->normalZ * 0.000244140625)) < 0.05f && TestSphereSweepTriangle_4143c0(&sb.m_center.x, &sa.m_center.x, tri, pl, verts) && !AddSweepHit_4189(list, first, e, 1, &CSphereSweepCandidate::triangle, (short)(-1 - i)))
                        return true;
                }
            }
        }
    }
    for (int i = (short)data->m_nNumBoxes - 1; i >= 0; i--) {
        float bx[7];
        memcpy(bx, data->m_pBoxes + i, sizeof(bx));
        float r = sa.m_radius;
        bx[0] -= r;
        bx[1] -= r;
        bx[2] -= r;
        bx[3] = r + bx[3];
        bx[4] += r;
        bx[5] = r + bx[5];
        CColLine line(sa.m_center, sb.m_center);
        if (TestLineBox(&line.start.x, bx) && !AddSweepHit_4189(list, first, e, 3, &CSphereSweepCandidate::box, (short)i))
            return true;
    }
    return first != 0;
}

// the sphere against the buildings of sector (x, y) (clamped): entities not scanned yet whose bounding
// sphere it overlaps are tested with 0x418950
// 0x419230
bool TestSphereSectorBuildings(int x, int y, void* unused, const float* sphere, void* a, void* b) {
    x = x > 0 ? x : 0;
    if (x >= 119)
        x = 119;
    y = y > 0 ? y : 0;
    if (y >= 119)
        y = 119;
    CPtrNode* n = gSectors[y * 120 + x].buildings.head;
    bool hit = false;
    CVehicle* v = FindPlayerVehicle(-1, false);
    bool skipFlagged = v && v->m_physicalFlagBit24;
    for (; n; n = n->next) {
        CEntity* e = ((CEntity*)n->item);
        if (e->m_ScanCode == gScanCode)
            continue;
        e->m_ScanCode = gScanCode;
        if (skipFlagged && e->DoesNotCollideWithFlyers())
            continue;
        if (CWorld::pIgnoreEntity == e)
            continue;
        float r = gModelInfos[e->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
        CVector c;
        CColSphere s;
        s.Set(r, *e->GetBoundCentre(&c), 0, 0, 0xff);
        if ((unsigned char)TestSphereSphere_4107d0(sphere, &s.m_center.x) && SphereCastVsEntity(a, b, e))
            hit = true;
    }
    return hit;
}

// the sphere against the vehicles of repeat sector (x, y): the ignored entity's vehicle (one of 4 slots at
// +0x8e8 of type 0 or +0x7c0 of type 9) is skipped for 0x914138 calls; with pos, vehicles too far are skipped
// 0x419350
bool TestSphereSectorVehicles_419350(int x, int y, void* unused, const float* sphere, void* a, void* b, const CVector* pos) {
    bool hit = false;
    for (CPtrNodeDouble* n = gRepeatSectors[(y & 0xf) * 16 + (x & 0xf)].lists[0].first; n; n = n->next) {
        CEntity* e = (CEntity*)n->item;
        if (e->m_ScanCode == gScanCode)
            continue;
        e->m_ScanCode = gScanCode;
        if (CWorld::pIgnoreEntity == e)
            continue;
        if (CWorld::pIgnoreEntity) {
            CEntity** slots = 0;
            if (((CVehicle*)e)->m_nVehicleType == 0)
                slots = ((CAutomobile*)e)->m_apWheelCollisionEntity;
            else if (((CVehicle*)e)->m_nVehicleType == 9)
                slots = ((CBike*)e)->m_aGroundPhysicalPtrs;
            if (slots) {
                int i;
                for (i = 0; i < 4; i++)
                    if (slots[i] == CWorld::pIgnoreEntity)
                        break;
                if (i < 4) {
                    gSkipCount_9e053c = gSkipFrames_914138;
                    gSkipEntity_9e0540 = e;
                    continue;
                }
            }
        }
        if (gSkipEntity_9e0540 == e) {
            if (gSkipCount_9e053c-- == 0)
                gSkipEntity_9e0540 = 0;
            continue;
        }
        if (pos) {
            CVector d;
            d.x = pos->x - ((CPhysical*)e)->m_vecMoveSpeed.x;
            d.y = pos->y - ((CPhysical*)e)->m_vecMoveSpeed.y;
            d.z = pos->z - ((CPhysical*)e)->m_vecMoveSpeed.z;
            if (d.MagnitudeSqr() >= CCollision::relVelCamCollisionVehiclesSqr)
                continue;
        }
        float r = gModelInfos[e->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
        CVector c;
        CColSphere s;
        s.Set(r, *e->GetBoundCentre(&c), 0, 0, 0xff);
        if (TestSphereSphere_4107d0(sphere, &s.m_center.x) && SphereCastVsEntity(a, b, e))
            hit = true;
    }
    return hit;
}

// the same against the objects of repeat sector (x, y), skipping ignored objects (0x57d140)
// 0x419550
bool TestSphereSectorObjects_419550(int x, int y, void* unused, const float* sphere, void* a, void* b) {
    bool hit = false;
    for (CPtrNodeDouble* n = gRepeatSectors[(y & 0xf) * 16 + (x & 0xf)].lists[2].first; n; n = n->next) {
        CEntity* e = ((CEntity*)n->item);
        if (e->m_ScanCode == gScanCode)
            continue;
        e->m_ScanCode = gScanCode;
        if (IsObjectIgnored(e) || CWorld::pIgnoreEntity == e)
            continue;
        float r = gModelInfos[e->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
        CVector c;
        CColSphere s;
        s.Set(r, *e->GetBoundCentre(&c), 0, 0, 0xff);
        if ((unsigned char)TestSphereSphere_4107d0(sphere, &s.m_center.x) && SphereCastVsEntity(a, b, e))
            hit = true;
    }
    return hit;
}

// the sphere moving from its centre to p against buildings, vehicles and objects of every sector its swept
// box touches (flags 0x91411d / 0x914117 / 0x91411c); the player's task entity (tasks 0x2bd, 0x2bc) is ignored
// 0x419630
bool TestSphereSweepWorld_419630(const float* sphere, const float* p) {
    float box[6];
    BoxFromSphereAndPoint_4136e0(box, sphere, p);
    CVector d;
    d.x = box[3] - box[0];
    d.y = box[4] - box[1];
    d.z = box[5] - box[2];
    CVector half;
    half.x = d.x * 0.5;
    half.y = d.y * 0.5;
    half.z = d.z * 0.5;
    CVector c;
    c.x = half.x + box[0];
    c.y = half.y + box[1];
    c.z = half.z + box[2];
    CColSphere s;
    s.Set(sqrt(d.x * d.x + d.y * d.y + d.z * d.z) * 0.5, c, 0, 0, 0xff);
    float t = box[0] / 50.0 + 60.0;
    int x0 = (int)floor(t);
    x0 = x0 > 0 ? x0 : 0;
    t = box[1] / 50.0 + 60.0;
    int y0 = (int)floor(t);
    y0 = y0 > 0 ? y0 : 0;
    t = box[3] / 50.0 + 60.0;
    int x1 = (int)floor(t);
    if (x1 >= 119)
        x1 = 119;
    t = box[4] / 50.0 + 60.0;
    int y1 = (int)floor(t);
    if (y1 >= 119)
        y1 = 119;
    g_9dd10c = x1;
    g_9dd108 = y1;
    g_9dd110 = y0;
    g_9dd114 = x0;
    if (gScanCode < 0xffff)
        gScanCode++;
    else {
        ClearScanCodes();
        gScanCode = 1;
    }
    char testObjects = CCollision::bCamCollideWithObjects;
    gSweepListCount = 0;
    bool hit = false;
    char testBuildings = CCollision::bCamCollideWithBuildings;
    char testVehicles = CCollision::bCamCollideWithVehicles;
    CEntity* saved = CWorld::pIgnoreEntity;
    if (!CWorld::pIgnoreEntity) {
        CPed* ped = (CPed*)FindPlayerPed(0);
        CTask* task = ped->m_intelligence->GetTaskManager()->FindActiveTaskByType(0x2bd);
        if (task || (task = ped->m_intelligence->GetTaskManager()->FindActiveTaskByType(0x2bc)))
            CWorld::pIgnoreEntity = (CEntity*)((CTaskComplexEnterCar*)task)->GetCameraAvoidVehicle();
    }
    CVector v;
    CVector* pv = 0;
    if (FindPlayerVehicle(0, false)) {
        v = *FindPlayerSpeed(0);
        pv = &v;
    }
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++) {
            if (testBuildings) {
                g_9dd15c_4196 = 1;
                if (TestSphereSectorBuildings(x, y, box, &s.m_center.x, (void*)sphere, (void*)p))
                    hit = true;
                g_9dd15c_4196 = 0;
            }
            if (testVehicles && TestSphereSectorVehicles_419350(x, y, box, &s.m_center.x, (void*)sphere, (void*)p, pv))
                hit = true;
            if (testObjects && TestSphereSectorObjects_419550(x, y, box, &s.m_center.x, (void*)sphere, (void*)p))
                hit = true;
        }
    CWorld::pIgnoreEntity = saved;
    return hit;
}

// the sphere moving from its centre to p: on a hit, the first fraction (from t0) where it collides is found
// by bisection over the entities collected by 0x419630 (two 1600-byte buffers on the stack)
// 0x4199c0
bool CameraConeCastVsWorldCollision(const float* sphere, const float* p, float* outT, float t0) {
    CSphereSweepCandidate bufA[100], bufB[100];
    gColBufB_9dd144 = bufB;
    gColBufA_9dd140 = bufA;
    bool hit = TestSphereSweepWorld_419630(sphere, p);
    if (hit) {
        CVector dir;
        dir.x = p[0] - sphere[0];
        CColSphere s = CColSphere();
        s.m_center.x = sphere[0];
        s.m_center.y = sphere[1];
        int n = gSweepListCount;
        s.m_center.z = sphere[2];
        dir.y = p[1] - sphere[1];
        dir.z = p[2] - sphere[2];
        float lo = t0, hi = 1.0f, range = 1.0f - t0, mid;
        float eps = gSweepEpsilon_914118;
        float r = sphere[3];
        CSphereSweepCandidate* cur = gColBufB_9dd144;
        CSphereSweepCandidate* other = gColBufA_9dd140;
        do {
            mid = range * 0.5 + lo;
            s.m_radius = mid * r;
            int nOut = 0;
            CVector move;
            move.x = dir.x * mid;
            move.y = dir.y * mid;
            move.z = mid * dir.z;
            if (TestSphereSweepList_416d60(&s, &move, n, cur, &nOut, other)) {
                hi = mid;
                n = nOut;
                CSphereSweepCandidate* t = cur;
                cur = other;
                other = t;
            } else
                lo = mid;
            range = hi - lo;
        } while (eps < range);
        *outT = mid;
        gLastRadiusUsedInCollisionPreventionOfCamera = s.m_radius;
    }
    return hit;
}

// 0x419b10
void CColVariant::Func_419b10(int a0) {
    if (a0) {
        field_12 |= 2048;
    } else {
        field_12 &= 63487;
    }
}

// ---- written by the second bulk pass (address order) ----

// collision and IPLs around pos requested, then everything loaded
// 0x40ff50
void LoadSceneCollision(CVector* pos) {
    LoadCollisionAt(*pos, 1);
    LoadIpls(*pos, 1);
    LoadAllRequestedModels(false);
}

// 0x4102b0 target: ??D@YA?AUCVector@@ABU0@M@Z

#pragma inline_depth(0)
// emits the out-of-line copy of CVector::operator+= for 0x410350
CVector& EmitVectorAddAssign_410350(CVector& a, const CVector& b) { return a += b; }
#pragma inline_depth()

// out-of-line copy of the inline CVector::operator+= (Vector.h); nothing here makes the compiler emit it
// 0x410350 target: ??YCVector@@QAEAAU0@ABU0@@Z

// the surface triplets (type, piece, light) of the two sides, copied as 3 bytes
// 0x410460
unsigned char* CColPoint::GetSurfaceA_410460(unsigned char* out) {
    unsigned char surface[3];
    memcpy(surface, &surfaceA, 3);
    memcpy(out, surface, 3);
    return out;
}

// 0x4104a0
void CColPoint::SetSurfaceB_4104a0(const unsigned char* in) {
    memcpy(&surfaceB, in, sizeof(unsigned short)); // sic: the original copies the first two bytes as one word
    field_24[1] = in[2];
}

// 0x4104c0
unsigned char* CColPoint::GetSurfaceB_4104c0(unsigned char* out) {
    unsigned char surface[3];
    memcpy(surface, &surfaceB, 3);
    memcpy(out, surface, 3);
    return out;
}

// 0x4105d0 target: ??XCMatrix@@QAEAAV0@ABV0@@Z
CMatrix& CMatrix::operator*=(const CMatrix& m) {
    *this = *this * m;
    return *this;
}

// 0x4106c0
CVector CCompressedVector::Uncompress() const {
    CVector r;
    r.x = x * 0.000244140625;
    r.y = y * 0.000244140625;
    r.z = z * 0.000244140625;
    return r;
}

// the task manager at +4 (CTaskManager)
// 0x410760
CTask* CPedIntelligence::FindTaskByType_410760(int type) { return m_TaskMgr.FindActiveTaskByType(type); }

// collision around the camera (area 0) requested and loaded
// 0x410790
void LoadCollisionAroundCamera() {
    LoadCollisionAt(gCamera.m_cameraMatrix.pos, 0);
    LoadAllRequestedModels(false);
}

// p inside the triangle tri[0..2] (barycentric test, p assumed in the plane)
// 0x4110a0
bool __stdcall PointInTriangle_4110a0(const CVector* p, const CVector* tri) {
    float ax = tri[1].x - tri[0].x, ay = tri[1].y - tri[0].y, az = tri[1].z - tri[0].z;
    float bx = tri[2].x - tri[0].x, by = tri[2].y - tri[0].y, bz = tri[2].z - tri[0].z;
    float aa = ay * ay + ax * ax + az * az;
    float bb = bz * bz + by * by + bx * bx;
    float ab = bz * az + by * ay + bx * ax;
    float pa = (p->x - tri[0].x) * ax + (p->y - tri[0].y) * ay + (p->z - tri[0].z) * az;
    float pb = (p->x - tri[0].x) * bx + (p->y - tri[0].y) * by + bz * (p->z - tri[0].z);
    float u = bb * pa - ab * pb;
    if (u < 0.0f)
        return false;
    float v = aa * pb - ab * pa;
    if (v < 0.0f)
        return false;
    return v + u <= aa * bb - ab * ab;
}

// distance of p from the line through a and b
// 0x411380
float DistToInfiniteLine(const CVector* a, const CVector* b, const CVector* p) {
    float lx = b->x - a->x, ly = b->y - a->y, lz = b->z - a->z;
    float px = p->x - a->x, py = p->y - a->y, pz = p->z - a->z;
    float d = pz * lz + lx * px + ly * py;
    float r = (py * py + px * px + pz * pz) - d * d / (lz * lz + ly * ly + lx * lx);
    if (r <= 0.0f)
        return 0.0f;
    return sqrt(r);
}

// the line (start +0, end +0x10) inside the box (min +0, max +0xc) in x / y at its start, overlapping in z
// 0x411b40
bool TestVerticalLineBox_411b40(const float* l, const float* box) {
    if (!(l[0] > box[0]) || !(l[1] > box[1]) || !(l[0] < box[3]) || !(l[1] < box[4]))
        return false;
    float lo, hi;
    if (l[6] <= l[2]) {
        hi = l[2];
        lo = l[6];
    } else {
        hi = l[6];
        lo = l[2];
    }
    if (box[5] >= lo && box[2] <= hi)
        return true;
    return false;
}

// 0x412b10 for a vertical line (x / y of the start): quick x / y rejection first
// 0x413180
bool ProcessVerticalLineTriangle_413180(const float* l, const CCompressedVector* verts, const CColTriangle* tri, const char* plane_, CColPoint* cp, float* minT, CStoredCollPoly* stored) {
    const short* va = &verts[tri->m_vertices[0]].x;
    const short* vb = &verts[tri->m_vertices[1]].x;
    const short* vc = &verts[tri->m_vertices[2]].x;
    float ax = va[0] * 0.0078125, ay = va[1] * 0.0078125, az = va[2] * 0.0078125;
    float bx = vb[0] * 0.0078125, by = vb[1] * 0.0078125, bz = vb[2] * 0.0078125;
    float cx = vc[0] * 0.0078125, cy = vc[1] * 0.0078125, cz = vc[2] * 0.0078125;
    if (ax <= l[0]) {
        if (bx < l[0] && cx < l[0])
            return false;
    } else if (l[0] < bx && l[0] < cx)
        return false;
    if (ay <= l[1]) {
        if (by < l[1] && cy < l[1])
            return false;
    } else if (l[1] < by && l[1] < cy)
        return false;
    const short* pl = (const short*)plane_;
    float nx = pl[0] * 0.000244140625, ny = pl[1] * 0.000244140625, nz = pl[2] * 0.000244140625;
    float d = pl[3] * 0.0078125;
    if (!(((nx * l[4] + ny * l[5] + nz * l[6]) - d) * ((l[2] * nz + l[1] * ny + l[0] * nx) - d) <= 0.0f))
        return false;
    float px = l[0];
    float py = l[1];
    float t = (((d - l[0] * nx) - l[1] * ny) - l[2] * nz) / ((l[6] - l[2]) * nz);
    float pz = (l[6] - l[2]) * t + l[2];
    float p0, p1, a0, a1, b0, b1, c0, c1;
    switch (((const unsigned char*)pl)[8]) { // unsigned: the original loads the plane's axis byte with movzx
        case 0:
            p0 = py;
            p1 = pz;
            a0 = ay;
            a1 = az;
            b0 = by;
            b1 = bz;
            c0 = cy;
            c1 = cz;
            break;
        case 1:
            p0 = py;
            p1 = pz;
            a0 = ay;
            a1 = az;
            b0 = cy;
            b1 = cz;
            c0 = by;
            c1 = bz;
            break;
        case 2:
            p0 = pz;
            p1 = px;
            a0 = az;
            a1 = ax;
            b0 = bz;
            b1 = bx;
            c0 = cz;
            c1 = cx;
            break;
        case 3:
            p0 = pz;
            p1 = px;
            a0 = az;
            a1 = ax;
            b0 = cz;
            b1 = cx;
            c0 = bz;
            c1 = bx;
            break;
        case 4:
            p0 = px;
            p1 = py;
            a0 = ax;
            a1 = ay;
            b0 = bx;
            b1 = by;
            c0 = cx;
            c1 = cy;
            break;
        case 5:
            p0 = px;
            p1 = py;
            a0 = ax;
            a1 = ay;
            b0 = cx;
            b1 = cy;
            c0 = bx;
            c1 = by;
            break;
        default: return false; // shortcut: the original reads uninitialised values here; axes are always 0..5
    }
    if ((c0 - a0) * (p1 - a1) - (c1 - a1) * (p0 - a0) < 0.0)
        return false;
    if ((b0 - a0) * (p1 - a1) - (b1 - a1) * (p0 - a0) > 0.0)
        return false;
    if (!((p1 - c1) * (b0 - c0) - (p0 - c0) * (b1 - c1) >= 0.0) || !(t < *minT))
        return false;
    float* f = &cp->point.x;
    f[0] = l[0] + (l[4] - l[0]) * t;
    f[1] = (l[5] - l[1]) * t + l[1];
    f[2] = (l[6] - l[2]) * t + l[2];
    f[4] = nx;
    f[5] = ny;
    f[6] = nz;
    cp->surfaceB = tri->m_nMaterial;
    cp->field_24[0] = 0;
    cp->field_24[1] = tri->m_nLighting;
    cp->surfaceA = 0;
    cp->field_21 = 0;
    if (stored) {
        stored->verts[0].x = ax;
        stored->verts[0].y = ay;
        stored->verts[0].z = az;
        stored->verts[1].x = bx;
        stored->verts[1].y = by;
        stored->verts[1].z = bz;
        stored->verts[2].x = cx;
        stored->verts[2].y = cy;
        stored->verts[2].z = cz;
        stored->valid = 1;
        stored->lighting = tri->m_nLighting;
    }
    *minT = t;
    return true;
}

// e is the entity a wheel of the vehicle stands on (automobiles +0x8e8, bikes +0x7c0)
// 0x413790
bool IsWheelEntity_413790(CEntity* e, CVehicle* v) {
    if (!e || !v)
        return false;
    if (v->m_nVehicleType == 0) {
        for (int i = 0; i < 4; i++)
            if (((CAutomobile*)v)->m_apWheelCollisionEntity[i] == e)
                return true;
        return false;
    }
    if (v->m_nVehicleType == 9)
        for (int i = 0; i < 4; i++)
            if (((CBike*)v)->m_aGroundPhysicalPtrs[i] == e)
                return true;
    return false;
}

// 0x413980 for one repeat sector
// 0x4137f0
bool RemovePedsFromSweepSector_4137f0(int x, int y, const CVector* pos, const CVector* dir) {
    float r2 = gPedRadius_93f208 * gPedRadius_93f208;
    CPtrNodeDouble* n = gRepeatSectors[(y & 0xf) * 16 + (x & 0xf)].lists[1].first;
    CVector d2 = *dir;
    d2.z = 0.0f;
    bool hit = false;
    d2.Normalise();
    for (; n; n = n->next) {
        CEntity* e = (CEntity*)n->item;
        if (e->m_ScanCode == gScanCode)
            continue;
        e->m_ScanCode = gScanCode;
        if (!(e->m_flags >> 7 & 1) || CWorld::pIgnoreEntity == e || ((CPed*)e)->IsPlayer())
            continue;
        CVector c;
        CVector* bc = ((CPed*)e)->GetBoundCentre(&c);
        float dx = pos->x - bc->x;
        float dy = pos->y - bc->y;
        if (!(dx * dx + dy * dy < r2) || !(GetNearestDistanceOfPedSphereToCameraNearClip((CPed*)e) <= 0.0f))
            continue;
        gTempEntities_9dd118[gNumTempEntities_9dd154] = e;
        e->RegisterReference(&gTempEntities_9dd118[gNumTempEntities_9dd154]);
        hit = true;
        gNumTempEntities_9dd154++;
        CTaskSimpleHoldEntity* o = (CTaskSimpleHoldEntity*)((CPed*)e)->GetIntelligence()->GetTaskHold(0);
        if (o) {
            CEntity* e2 = o->m_pEntityToHold;
            if (e2 && (e2->m_flags >> 7 & 1)) {
                e2->m_flags &= ~0x80u;
                gTempEntities_9dd118[gNumTempEntities_9dd154] = e2;
                e2->RegisterReference(&gTempEntities_9dd118[gNumTempEntities_9dd154]);
                gNumTempEntities_9dd154++;
            }
        }
        e->m_flags &= ~0x80u;
    }
    return hit;
}

// the line from p along dir hits the plane (point q, normal n) within it; p moves to the hit
// 0x413c70
bool MoveToPlane_413c70(CVector* p, const CVector* dir, int unused, const CVector* n, const CVector* q) {
    float a = (q->z - p->z) * n->z + (q->y - p->y) * n->y + n->x * (q->x - p->x);
    if (a > 0.0f)
        return false;
    float b = dir->z * n->z + dir->x * n->x + dir->y * n->y;
    if (a >= b)
        return false;
    a = a / b;
    p->x = p->x + a * dir->x;
    p->y = dir->y * a + p->y;
    p->z = p->z + a * dir->z;
    return true;
}

// 0x4147c0 target: ?InsertAfter@?$CLinkNode@PAVCColData@@@@QAEXPAU1@@Z
template void CLinkNode<CColData*>::InsertAfter(CLinkNode<CColData*>*);

// 0x414880 target: ?Shutdown@?$CLinkList@PAVCColData@@@@QAEXXZ
template void CLinkList<CColData*>::Shutdown();

// 0x4148f0 target: ?Remove@?$CLinkList@PAVCColData@@@@QAEXPAU?$CLinkNode@PAVCColData@@@@@Z
template void CLinkList<CColData*>::Remove(CLinkNode<CColData*>*);

// every col model's triangle planes freed, then the planes list
// (same body)
// 0x414960
void ShutdownCollision() {
    for (CLinkNode<CColData*>* n = gColDataPlanesList.usedTail.prev; n != &gColDataPlanesList.usedHead; n = n->prev)
        if (n->data)
            n->data->RemoveTrianglePlanes();
    gColDataPlanesList.Shutdown();
    Func_41c260_4149();
}

// the entity's col model against a sphere: spheres, boxes, triangles (with the data's flag 2 only those of
// the boxes hit), true on the first hit. sic: the sphere argument is never used, the test sphere is left
// unset (the original builds the inverse matrix and drops it)
// 0x418ff0
bool TestSphereEntity_418ff0(const float* unused, CEntity* ent) {
    CEntity* e = ent;
    if (!(e->m_flags & 1) || gCamera.IsExtraEntityToIgnore(e))
        return false;
    if (!e->m_matrix) {
        e->AllocateMatrix();
        e->m_placement.UpdateMatrix(e->m_matrix);
    }
    {
        CMatrix inv;
        inv.m_attached = 0;
        inv.m_ownsAttached = 0;
        InvertMatrix(e->m_matrix, &inv);
    }
    float s[5]; // sic: never set
    CColData* data = e->GetColModel()->m_pColData;
    if (!data)
        return false;
    for (int i = (short)data->m_nNumSpheres - 1; i >= 0; i--)
        if (TestSphereSphere_4107d0(s, &data->m_pSpheres[i].m_center.x))
            return true;
    for (int i = (short)data->m_nNumBoxes - 1; i >= 0; i--)
        if (TestSphereBox(s, &data->m_pBoxes[i].m_min.x))
            return true;
    if (data)
        ColDataGetTrianglePlanes(data);
    CCompressedVector* verts = (CCompressedVector*)data->m_pVertices;
    CColTriangle* tris = data->m_pTriangles;
    CColTrianglePlane* planes = (CColTrianglePlane*)data->m_pTrianglePlanes;
    if (!(short)data->m_nNumTriangles)
        return false;
    if (!((char)data->m_flags & 2)) {
        for (int i = (short)data->m_nNumTriangles - 1; i >= 0; i--)
            if (TestSphereTriangle(s, verts, tris + i, planes + i))
                return true;
        return false;
    }
    for (int k = 0; k < data->GetNumFaceGroups(); k++) {
        CColFaceGroup* box = data->GetFaceGroup(k);
        if (!TestSphereBox(s, &box->m_min.x))
            continue;
        for (int i = box->m_nFirstTriangle; i <= box->m_nLastTriangle; i++)
            if (TestSphereTriangle(s, verts, tris + i, planes + i))
                return true;
    }
    return false;
}

// 0x4103d0
CVector* CColLine::GetStart() { return &start; }

// Retail leaf entries return incoming ECX without accessing storage. The owning
// types are unestablished; fastcall adapters preserve the observed x86 ABI.
// 0x410270
void* __fastcall Func_410270(void* self) { return self; }

// 0x410720
void* __fastcall Func_410720(void* self) { return self; }

// 0x4136c0
void* __fastcall Func_4136c0(void* self) { return self; }

// 0x4136d0
void* __fastcall Func_4136d0(void* self) { return self; }

// 0x413970
void* __fastcall Func_413970(void* self) { return self; }

// 0x414790
void* __fastcall Func_414790(void* self) { return self; }

// 0x414930
void* __fastcall Func_414930(void* self) { return self; }

// 0x416ab0
void* __fastcall Func_416ab0(void* self) { return self; }

// 0x416ac0
void* __fastcall Func_416ac0(void* self) { return self; }
