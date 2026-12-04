#include "tasks/TaskSimpleClasses.h"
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
#include "ColModel_41a.h"
#include "ColPoint.h"
#include "CompressedVector.h"
#include "Automobile.h"
#include "Bike.h"
#include "PedIntelligence.h"
#include "Matrix.h"
#include "ColModel.h"
#include "BaseModelInfo.h"
bool TestLineBox_411720(const float*, const float*); // 0x411720
void ColDataFreePlanes(CColData_414*);               // 0x414ab0

// Unit 0x40ff50-0x419b40 (split from unit_40418d.cpp; start: low objmap boundary, behaviour agrees):
// collision helpers (box, line, plane link lists); most of the range is unwritten.
// ---- Collision model helpers (layout from the code below; names from behaviour).
struct CBox_40ffa0 {
    void Recalc(); // 0x40ffd0
    void Set(const CVector& mn, const CVector& mx);
    CVector min, max; // +0x0, +0xc
};

class CUnk_40ff50 { // placeholder: class unknown (row 0x40ff50)
public:
    void Func_410490(char a0);
    void Func_4104e0(char a0);
    void Func_4104f0(char a0);
    void Func_410500(char a0);
    void Func_410510(float a0);
    int Func_410320(int a0);
    bool Func_410530(int a0);
    bool Func_410590(short a0);
    int Func_410380(int a0);
    void Func_410640(unsigned char a0);
    void Func_419b10(int a0);
    char field_0; // +0x0
    char pad_1[0x3];
    int field_4;   // +0x4
    int field_8;   // +0x8
    short field_c; // +0xc
    char pad_e[0x4];
    unsigned short field_12; // +0x12
    char pad_14[0x4];
    int field_18; // +0x18
    unsigned int : 7;
    unsigned int field_1c_b7 : 1; // +0x1c
    unsigned int : 24;
    char pad_20[0x1];
    char field_21; // +0x21
    char pad_22[0x1];
    char field_23; // +0x23
    char field_24; // +0x24
    char field_25; // +0x25
    char pad_26[0x2];
    float field_28; // +0x28
    int field_2c;   // +0x2c
};

class CUnk_40ff50_2 { // placeholder: class unknown (row 0x40ff50)
public:
    void Func_410440(CUnk_40ff50_2* p0);
    float Func_410680();
    float Func_4106a0();
    short field_0; // +0x0
    char field_2;  // +0x2
    char pad_3[0x1];
    short field_4; // +0x4
    short field_6; // +0x6
    char pad_8[0x18];
    short field_20; // +0x20
    char field_22;  // +0x22
};

class CUnk_40ff50_3 { // placeholder: class unknown (row 0x40ff50)
public:
    bool Func_410550(short a0);
    bool Func_410570(short a0);
    char field_0; // +0x0
    char pad_1[0x7];
    short field_8; // +0x8
    short field_a; // +0xa
};

class CUnk_40ff50_4 { // placeholder: class unknown (row 0x40ff50)
public:
    void Func_4103b0(CUnk_40ff50_4* p0);
    void Func_4103e0(CUnk_40ff50_4* p0);
    int field_0; // +0x0
    int field_4; // +0x4
    int field_8; // +0x8
    char pad_c[0x4];
    int field_10; // +0x10
    int field_14; // +0x14
    int field_18; // +0x18
};

// 0x40ffa0
void CBox_40ffa0::Set(const CVector& mn, const CVector& mx) {
    min = mn;
    max = mx;
}

struct CBox_4100c0 {
    CBox_4100c0() {}
    __declspec(noinline) CBox_4100c0(const CVector& a, const CVector& b); // 0x4100f0
    void Set(const CVector& a, const CVector& b);
    CVector a; // +0x0
    float pad_c;
    CVector b; // +0x10
};
// min / max swapped per axis where inverted
// 0x40ffd0
void CBox_40ffa0::Recalc() {
    if (max.x < min.x) {
        float t = min.x;
        min.x = max.x;
        max.x = t;
    }
    if (max.y < min.y) {
        float t = min.y;
        min.y = max.y;
        max.y = t;
    }
    if (max.z < min.z) {
        float t = min.z;
        min.z = max.z;
        max.z = t;
    }
}

// 0x410040
void CColLine_410::Set(const CVector& mn, const CVector& mx, unsigned char m, unsigned char p, unsigned char l) {
    *(CVector*)&d[0] = mn;
    *(CVector*)&d[3] = mx;
    ((unsigned char*)this)[0x18] = m;
    ((unsigned char*)this)[0x19] = p;
    ((unsigned char*)this)[0x1a] = l;
}

// 0x410080
CColLine_410* CColLine_410::Assign(const CColLine_410* o) {
    for (int i = 0; i < 6; i++)
        d[i] = o->d[i];
    s = o->s;
    c = o->c;
    return this;
}

// 0x4100c0
void CBox_4100c0::Set(const CVector& a_, const CVector& b_) {
    a = a_;
    b = b_;
}

void Func_41c180();      // 0x41c180
extern int g_9dd14c_414; // 0x9dd14c
// Doubly linked list of 12-byte nodes (item, prev, next): used head/tail, free head/tail, array.
struct CLinkNode_414800 {
    void* item;
    CLinkNode_414800* prev;
    CLinkNode_414800* next;
    void InsertAfter_4147c0(CLinkNode_414800* n); // 0x4147c0
};
struct CLinkList_414800 {
    void Init(int n);                            // 0x414800
    CLinkNode_414800* Insert(void* const& item); // 0x4148a0 a free node with the item, after the used head (0 if none)
    void Shutdown_414880();                      // 0x414880
    void Remove_4148f0(CLinkNode_414800* n);     // 0x4148f0 back to the free list
    CLinkNode_414800 usedHead, usedTail, freeHead, freeTail;
    CLinkNode_414800* nodes; // +0x30
};

// 0x410140
float Func_410140(float a0) { return (float)(a0 * a0); }

// 0x410180
float Func_410180(short a0) { return (float)(a0 * 0.0078125); }

// 0x4101e0
float Func_4101e0(short a0) { return (float)(a0 * 0.000244140625); }

// 0x410320
int CUnk_40ff50::Func_410320(int a0) { return field_8 + (a0 + a0 * 4) * 4; }

// 0x410380
int CUnk_40ff50::Func_410380(int a0) { return field_18 - (a0 * 8 - a0 + (a0 * 8 - a0) + (a0 * 8 - a0 + (a0 * 8 - a0))) - 32; }

// 0x4103b0
void CUnk_40ff50_4::Func_4103b0(CUnk_40ff50_4* p0) {
    field_0 = p0->field_0;
    field_4 = p0->field_4;
    field_8 = p0->field_8;
}

// 0x4103e0
void CUnk_40ff50_4::Func_4103e0(CUnk_40ff50_4* p0) {
    field_10 = p0->field_0;
    field_14 = p0->field_4;
    field_18 = p0->field_8;
}

// 0x410440
void CUnk_40ff50_2::Func_410440(CUnk_40ff50_2* p0) {
    field_20 = p0->field_0;
    field_22 = p0->field_2;
}

// 0x410490
void CUnk_40ff50::Func_410490(char a0) { field_21 = a0; }

// 0x4104e0
void CUnk_40ff50::Func_4104e0(char a0) { field_23 = a0; }

// 0x4104f0
void CUnk_40ff50::Func_4104f0(char a0) { field_24 = a0; }

// 0x410500
void CUnk_40ff50::Func_410500(char a0) { field_25 = a0; }

// 0x410510
void CUnk_40ff50::Func_410510(float a0) { field_28 = a0; }

// 0x410530
bool CUnk_40ff50::Func_410530(int a0) {
    field_4 = a0;
    field_0 = 0;
    return true;
}

// 0x410550
bool CUnk_40ff50_3::Func_410550(short a0) {
    field_8 = a0;
    field_0 = 1;
    return true;
}

// 0x410570
bool CUnk_40ff50_3::Func_410570(short a0) {
    field_a = a0;
    field_0 = 2;
    return true;
}

// 0x410590
bool CUnk_40ff50::Func_410590(short a0) {
    field_c = a0;
    field_0 = 3;
    return true;
}

// 0x410640
void CUnk_40ff50::Func_410640(unsigned char a0) { field_1c_b7 = a0; }

// 0x410680
float CUnk_40ff50_2::Func_410680() { return (float)(field_4 * 0.000244140625); }

// 0x4106a0
float CUnk_40ff50_2::Func_4106a0() { return (float)(field_6 * 0.0078125); }

// 0x411b30
bool Func_411b30(const float* a0, const float* a1) { return TestLineBox_411720(a0, a1); }

// 0x4148a0
CLinkNode_414800* CLinkList_414800::Insert(void* const& item) {
    CLinkNode_414800* node = freeHead.next;
    if (node == &freeTail)
        return 0;
    node->item = item;
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = usedHead.next;
    usedHead.next->prev = node;
    node->prev = &usedHead;
    usedHead.next = node;
    return node;
}

// 0x4100f0
CBox_4100c0::CBox_4100c0(const CVector& a_, const CVector& b_) {
    a = a_;
    b = b_;
}

// 0x410120
CMatrixLink* CPlaceable::GetMatrix() {
    if (!m_matrix) {
        AllocateMatrix();
        m_placement.UpdateMatrix(m_matrix);
    }
    return m_matrix;
}

// 0x410150
float DotProduct(const CVector& a, const CVector& b) { return a.y * b.y + a.x * b.x + a.z * b.z; }

// 0x410200 target: ??H@YA?AUCVector@@ABU0@0@Z
CVector operator+(const CVector& a, const CVector& b) {
    CVector r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

// 0x410240 target: ??G@YA?AUCVector@@ABU0@0@Z
CVector operator-(const CVector& a, const CVector& b) {
    CVector r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

// 0x410280 target: ??D@YA?AUCVector@@MABU0@@Z
CVector operator*(float f, const CVector& v) {
    CVector r;
    r.x = f * v.x;
    r.y = v.y * f;
    r.z = f * v.z;
    return r;
}

__declspec(noinline) CVector* DivideVector(CVector* out, const CVector* v, float f); // 0x4102e0

// v / f into out (the callers' view: struct return through out); returns out
// 0x4102e0
CVector* DivideVector(CVector* out, const CVector* v, float f) {
    f = 1.0f / f;
    out->x = f * v->x;
    out->y = v->y * f;
    out->z = f * v->z;
    return out;
}

// compressed vector (shorts, 1/128 units) to floats
// 0x4101a0
void UncompressVector_4101a0(CVector* out, const short* in) {
    out->x = in[0] * 0.0078125;
    out->y = in[1] * 0.0078125;
    out->z = in[2] * 0.0078125;
}

// with flag 2 (+7) the dword before the array at +0x18, else 0
// 0x410340
int CColData_414::Func_410340() {
    if (b[7] & 2)
        return (*(int**)(b + 0x18))[-1];
    return 0;
}

// 0x2c-byte records at vehicle +0x724 (vehicle code 0x6d30ec, unoptimised); class unknown
struct CUnk_410400 {
    char* Func_410400();      // address of +0x10
    void Func_410480(char v); // +0x20
};
// 0x410400
char* CUnk_410400::Func_410400() { return (char*)this + 0x10; }

// 0x410410 target: ??_0CVector@@QAEAAU0@M@Z
CVector& CVector::operator/=(float f) {
    float g = 1.0f / f;
    x = x * g;
    y = y * g;
    z = z * g;
    return *this;
}

// 0x410480
void CUnk_410400::Func_410480(char v) { ((char*)this)[0x20] = v; }

// 0x410780
void Func_410780() {}

// spheres (centre, radius) overlap
// 0x4107d0
int TestSphereSphere_4107d0(const float* a, const float* b) {
    CVector d;
    d.x = a[0] - b[0];
    d.y = a[1] - b[1];
    d.z = a[2] - b[2];
    float r = a[3] + b[3];
    float dd = d.MagnitudeSqrInline();
    float rr = r * r;
    if (dd < rr)
        return 1;
    return 0;
}

// sphere (centre, radius) overlaps the box (min, max)
// 0x4109f0
bool TestSphereBox(const float* s, const float* b) {
    if (b[0] <= s[0] + s[3] && b[3] >= s[0] - s[3] && b[1] <= s[3] + s[1] && b[4] >= s[1] - s[3] && b[2] <= s[2] + s[3] && b[5] >= s[2] - s[3])
        return true;
    return false;
}

// the sphere against a box (min, max, surface +0x18, light +0x1a): the box point nearest the centre, if
// within the radius and nearer than *minDistSq, fills the col point (normal from it to the centre, depth)
// 0x410a70
bool ProcessSphereBox_410a70(const float* s, const char* box, char* cp, float* minDistSq) {
    const float* b = (const float*)box;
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
    *(CVector*)cp = nearP;
    DivideVector((CVector*)(cp + 0x10), &d, dist);
    *(short*)(cp + 0x20) = *(short*)(s + 4);
    cp[0x22] = ((char*)s)[0x12];
    *(short*)(cp + 0x23) = *(short*)(box + 0x18);
    cp[0x25] = box[0x1a];
    *(float*)(cp + 0x28) = s[3] - dist;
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
    qx = qx - px;
    float a = qx * dx;
    qx = qy - py;
    qx = a + qx * dy;
    return qx;
}

extern int gNumLineSphereTests; // 0x9dd148 (+2 per hit)
// first intersection of the line (start +0, end +0x10) with the sphere, if nearer than *minT; fills the col
// point (position, normal from the centre, sphere surface +0x23..0x25)
// 0x411500
bool ProcessLineSphere_411500(const float* line, const float* sphere, char* cp, float* minT) {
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
    *(CVector*)cp = p;
    *(CVector*)(cp + 0x10) = n;
    *(short*)(cp + 0x23) = *(short*)(sphere + 4);
    cp[0x25] = ((char*)sphere)[0x12];
    *(short*)(cp + 0x20) = 0;
    *minT = t;
    gNumLineSphereTests += 2;
    return true;
}

static inline unsigned SignBit_4117(float f) { return *(unsigned*)&f >> 31; }
// outside code of a point: bit 0/1 below min.x / above max.x, 2/3 for y, 4/5 for z (sign bits of the
// differences, as the original computes them)
static inline unsigned OutCode_4117(const float* p, const float* b) {
    return SignBit_4117(p[0] - b[0]) | SignBit_4117(b[3] - p[0]) << 1 | SignBit_4117(p[1] - b[1]) << 2 | SignBit_4117(b[4] - p[1]) << 3 | SignBit_4117(p[2] - b[2]) << 4 | SignBit_4117(b[5] - p[2]) << 5;
}
// the line (start +0, end +0x10) touches the box (min, max): an end inside, or a crossing of a face it
// passes through
// 0x411720
bool TestLineBox_411720(const float* l, const float* b) {
    unsigned c1 = OutCode_4117(l, b);
    unsigned c2 = OutCode_4117(l + 4, b);
    if (c1 & c2)
        return false;
    if (c2 * c1 == 0)
        return true;
    unsigned c = c1 | c2;
    float dx = l[4] - l[0], dy = l[5] - l[1], dz = l[6] - l[2];
    float t, u, v;
    if (c & 3) {
        if (c & 1) {
            t = -(1.0f / dx) * (l[0] - b[0]);
            u = l[1] + t * dy;
            v = t * dz + l[2];
            if (b[1] < u && b[4] > u && b[2] < v && b[5] > v)
                return true;
        }
        if (c & 2) {
            t = (1.0f / dx) * (b[3] - l[0]);
            u = l[1] + t * dy;
            v = t * dz + l[2];
            if (b[1] < u && b[4] > u && b[2] < v && b[5] > v)
                return true;
        }
    }
    if (c & 0xc) {
        if (c & 4) {
            t = -(1.0f / dy) * (l[1] - b[1]);
            u = t * dx + l[0];
            v = t * dz + l[2];
            if (b[0] < u && b[3] > u && b[2] < v && b[5] > v)
                return true;
        }
        if (c & 8) {
            t = (1.0f / dy) * (b[4] - l[1]);
            u = t * dx + l[0];
            v = t * dz + l[2];
            if (b[0] < u && b[3] > u && b[2] < v && b[5] > v)
                return true;
        }
    }
    if (c & 0x30) {
        if (c & 0x10) {
            t = -(1.0f / dz) * (l[2] - b[2]);
            u = t * dx + l[0];
            v = t * dy + l[1];
            if (b[0] < u && b[3] > u && b[1] < v && b[4] > v)
                return true;
        }
        if (c & 0x20) {
            t = (1.0f / dz) * (b[5] - l[2]);
            u = l[0] + t * dx;
            v = dy * t + l[1];
            if (b[0] < u && b[3] > u && b[1] < v && b[4] > v)
                return true;
        }
    }
    return false;
}

__declspec(noinline) void Func_410850(const float* box, const float* line, char* cp); // 0x410850

// For a line starting inside the box, report its start and the closest face.
// 0x410850
void Func_410850(const float* box, const float* line, char* cp) {
    float x = line[0] - (box[0] + box[3]) * 0.5f;
    float y = line[1] - (box[1] + box[4]) * 0.5f;
    float z = line[2] - (box[2] + box[5]) * 0.5f;
    float dx = x <= 0.0f ? line[0] - box[0] : box[3] - line[0];
    float dy = y <= 0.0f ? line[1] - box[1] : box[4] - line[1];
    float dz = z <= 0.0f ? line[2] - box[2] : box[5] - line[2];
    float* point = reinterpret_cast<float*>(cp);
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
static void LineBoxFace_411b(const float* l, const float* b, int a, bool maxFace, float* best, float* hit, float* n) {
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
bool ProcessLineBox_411bd0(const float* l, const char* box, char* cp, float* minT) {
    const float* b = (const float*)box;
    float best = 1.0f;
    if (b[0] < l[0] && b[1] < l[1] && b[2] < l[2] && l[0] < b[3] && l[1] < b[4] && l[2] < b[5]) {
        if (l[4] < b[0] || l[5] < b[1] || l[6] < b[2] || b[3] < l[4] || b[4] < l[5] || b[5] < l[6])
            gNumLineSphereTests++;
        Func_410850(b, l, cp);
        *(short*)(cp + 0x20) = 0;
        *(short*)(cp + 0x23) = *(short*)(box + 0x18);
        cp[0x25] = box[0x1a];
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
    float* f = (float*)cp;
    f[0] = hit[0];
    f[4] = n[0];
    f[5] = n[1];
    f[1] = hit[1];
    f[2] = hit[2];
    f[6] = n[2];
    *(short*)(cp + 0x23) = *(short*)(box + 0x18);
    cp[0x25] = box[0x1a];
    *(short*)(cp + 0x20) = 0;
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

// col point copy without the depth (defined in unit_419b40.cpp)
struct CColPoint_41a {
    CColPoint_41a& operator=(const CColPoint_41a& o); // 0x41aa00
    float d[11];
};
// A triangle hit (tmp, in the triangle model's space) of a disk (0x24 record: centre, radius +0xc, surface
// +0x10..0x12, axis +0x14, half height +0x20): moved into the disk's space by m, a hit near the disk's side
// (normal off the axis, within the height) raises the line distance to the disk's surface there (and
// gives the line point); else, unless the disk's piece is >= 0x11, a deeper hit replaces cp (surface 0x3c)
// 0x4123f0
bool DiskTriangleHit_4123f0(const char* tmp, CMatrix* m, const char* disk, char* cp, char* lineHit, float* lineDist, char* linePoint) {
    CColPoint_41a* cp_t = (CColPoint_41a*)cp;
    CColPoint_41a* linePoint_t = (CColPoint_41a*)linePoint;
    CColPoint_41a* tmp_t = (CColPoint_41a*)tmp;
    const float* d = (const float*)disk;
    CVector t;
    CVector p = *MultiplyMatrixWithVector(&t, m, (CVector*)(char*)tmp_t);
    CVector n = *Multiply3x3_MV(&t, m, (CVector*)((char*)tmp_t + 0x10));
    if (fabs(d[6] * n.y + d[5] * n.x + d[7] * n.z) < 0.77f) {
        CVector r;
        r.x = p.x - d[0];
        r.y = p.y - d[1];
        r.z = p.z - d[2];
        if (d[8] > fabs(d[6] * r.y + d[5] * r.x + d[7] * r.z)) {
            float h = sqrt(d[3] * d[3] - r.y * r.y - r.x * r.x) + p.z;
            if (*lineDist <= h) {
                *lineHit = 1;
                *lineDist = h;
                *(CColPoint_41a*)(char*)linePoint_t = *(const CColPoint_41a*)(char*)tmp_t;
                linePoint_t->d[10] = (*(const float*)&tmp_t->d[10]);
            }
            return false;
        }
    }
    if ((unsigned char)disk[0x11] < 0x11 && cp_t->d[10] < (*(const float*)&tmp_t->d[10])) {
        *(CColPoint_41a*)(char*)cp_t = *(const CColPoint_41a*)(char*)tmp_t;
        cp_t->d[10] = (*(const float*)&tmp_t->d[10]);
        ((char*)cp_t)[0x23] = 0x3c;
        return true;
    }
    return false;
}

// the line crosses the triangle (0x412b10 without the col point)
// 0x412580
bool TestLineTriangle_412580(const float* l, const char* verts, const char* tri_, const char* plane_) {
    const unsigned short* tri = (const unsigned short*)tri_;
    const short* pl = (const short*)plane_;
    float nx = pl[0] * 0.000244140625, ny = pl[1] * 0.000244140625, nz = pl[2] * 0.000244140625;
    float d = pl[3] * 0.0078125;
    float s = nz * l[2] + ny * l[1] + nx * l[0];
    if (!((s - d) * ((nz * l[6] + ny * l[5] + l[4] * nx) - d) <= 0.0))
        return false;
    float dx = l[4] - l[0];
    float t = (((d - nx * l[0]) - ny * l[1]) - nz * l[2]) / ((l[5] - l[1]) * ny + dx * nx + (l[6] - l[2]) * nz);
    float px = l[0] + t * dx;
    float py = (l[5] - l[1]) * t + l[1];
    float pz = t * (l[6] - l[2]) + l[2];
    const short* va = (const short*)(verts + tri[0] * 6);
    const short* vb = (const short*)(verts + tri[1] * 6);
    const short* vc = (const short*)(verts + tri[2] * 6);
    int u, v; // projection: the two axes kept
    float p0, p1;
    bool swap;
    switch (((const char*)pl)[8]) {
        case 0:
            u = 1;
            v = 2;
            p0 = py;
            p1 = pz;
            swap = false;
            break;
        case 1:
            u = 1;
            v = 2;
            p0 = py;
            p1 = pz;
            swap = true;
            break;
        case 2:
            u = 2;
            v = 0;
            p0 = pz;
            p1 = px;
            swap = false;
            break;
        case 3:
            u = 2;
            v = 0;
            p0 = pz;
            p1 = px;
            swap = true;
            break;
        case 4:
            u = 0;
            v = 1;
            p0 = px;
            p1 = py;
            swap = false;
            break;
        case 5:
            u = 0;
            v = 1;
            p0 = px;
            p1 = py;
            swap = true;
            break;
        default: return false; // shortcut: the original reads uninitialised values here; axes are always 0..5
    }
    if (swap) {
        const short* t2 = vb;
        vb = vc;
        vc = t2;
    }
    float a0 = va[u] * 0.0078125, a1 = va[v] * 0.0078125;
    float b0 = vb[u] * 0.0078125, b1 = vb[v] * 0.0078125;
    float c0 = vc[u] * 0.0078125, c1 = vc[v] * 0.0078125;
    if ((c0 - a0) * (p1 - a1) - (c1 - a1) * (p0 - a0) < 0.0)
        return false;
    if ((b0 - a0) * (p1 - a1) - (b1 - a1) * (p0 - a0) > 0.0)
        return false;
    if (!((p1 - c1) * (b0 - c0) - (p0 - c0) * (b1 - c1) >= 0.0))
        return false;
    return true;
}

// the line against one triangle (vertices: 3 shorts of 1/128; triangle: 3 vertex indices, surface +6,
// light +7; plane: normal 3 shorts of 1/4096, distance short of 1/128, projection axis byte +8): a hit nearer
// than *minT fills the col point and, when given, the stored triangle (vertices, +0x24 set, light +0x28)
// 0x412b10
bool ProcessLineTriangle_412b10(const float* l, const char* verts, const char* tri_, const char* plane_, char* cp, float* minT, int* stored) {
    const unsigned short* tri = (const unsigned short*)tri_;
    const short* pl = (const short*)plane_;
    float nx = pl[0] * 0.000244140625, ny = pl[1] * 0.000244140625, nz = pl[2] * 0.000244140625;
    float d = pl[3] * 0.0078125;
    float s = nz * l[2] + ny * l[1] + nx * l[0];
    if (!((s - d) * ((nz * l[6] + ny * l[5] + l[4] * nx) - d) <= 0.0))
        return false;
    float dx = l[4] - l[0];
    float t = (((d - nx * l[0]) - ny * l[1]) - nz * l[2]) / ((l[5] - l[1]) * ny + dx * nx + (l[6] - l[2]) * nz);
    float px = l[0] + t * dx;
    float py = (l[5] - l[1]) * t + l[1];
    float pz = t * (l[6] - l[2]) + l[2];
    const short* va = (const short*)(verts + tri[0] * 6);
    const short* vb = (const short*)(verts + tri[1] * 6);
    const short* vc = (const short*)(verts + tri[2] * 6);
    int u, v; // projection: the two axes kept
    float p0, p1;
    bool swap;
    switch (((const char*)pl)[8]) {
        case 0:
            u = 1;
            v = 2;
            p0 = py;
            p1 = pz;
            swap = false;
            break;
        case 1:
            u = 1;
            v = 2;
            p0 = py;
            p1 = pz;
            swap = true;
            break;
        case 2:
            u = 2;
            v = 0;
            p0 = pz;
            p1 = px;
            swap = false;
            break;
        case 3:
            u = 2;
            v = 0;
            p0 = pz;
            p1 = px;
            swap = true;
            break;
        case 4:
            u = 0;
            v = 1;
            p0 = px;
            p1 = py;
            swap = false;
            break;
        case 5:
            u = 0;
            v = 1;
            p0 = px;
            p1 = py;
            swap = true;
            break;
        default: return false; // shortcut: the original reads uninitialised values here; axes are always 0..5
    }
    if (swap) {
        const short* t2 = vb;
        vb = vc;
        vc = t2;
    }
    float a0 = va[u] * 0.0078125, a1 = va[v] * 0.0078125;
    float b0 = vb[u] * 0.0078125, b1 = vb[v] * 0.0078125;
    float c0 = vc[u] * 0.0078125, c1 = vc[v] * 0.0078125;
    if ((c0 - a0) * (p1 - a1) - (c1 - a1) * (p0 - a0) < 0.0)
        return false;
    if ((b0 - a0) * (p1 - a1) - (b1 - a1) * (p0 - a0) > 0.0)
        return false;
    if (!((p1 - c1) * (b0 - c0) - (p0 - c0) * (b1 - c1) >= 0.0) || !(t < *minT))
        return false;
    float* f = (float*)cp;
    f[0] = l[0] + dx * t;
    f[1] = (l[5] - l[1]) * t + l[1];
    f[2] = (l[6] - l[2]) * t + l[2];
    f[4] = nx;
    f[5] = ny;
    f[6] = nz;
    cp[0x23] = (char)tri[3];
    cp[0x24] = 0;
    cp[0x25] = tri_[7];
    *(short*)(cp + 0x20) = 0;
    if (stored) {
        UncompressVector_4101a0((CVector*)stored, (const short*)(verts + tri[0] * 6));
        UncompressVector_4101a0((CVector*)(stored + 3), (const short*)(verts + tri[1] * 6));
        UncompressVector_4101a0((CVector*)(stored + 6), (const short*)(verts + tri[2] * 6));
        ((char*)stored)[0x24] = 1;
        stored[10] = (unsigned char)tri_[7];
    }
    *minT = t;
    return true;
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

extern int gNumTempEntities_9dd154;                                    // 0x9dd154
extern CEntity* gTempEntities_9dd118[];                                // 0x9dd118
extern char g_91411e;                                                  // 0x91411e
extern float gPedRadius_93f208;                                        // 0x93f208
extern int g_9dd108_4139, g_9dd10c_4139, g_9dd110_4139, g_9dd114_4139; // 0x9dd108, 0x9dd10c, 0x9dd110, 0x9dd114
struct CPtrNode_4139 {
    CEntity* item;
    CPtrNode_4139* next;
};
extern CPtrNode_4139* gRepeatSectors_4139[16 * 16][3]; // 0xc2c5f0
extern unsigned short gCurrentScanCode_4139;           // 0xc100c0
extern CEntity* gIgnoredEntity_4139;                   // 0xc100b0
struct CPedIntelligence_4139 {
    char* Func_61d390(int a); // 0x61d390
};
float Func_519e30_4139(CEntity* ped); // 0x519e30
// peds (flag 0x80 of +0x1c) in the sectors of the last sweep (0x419630) within 0x93f208 (2D) of pos are
// taken off the collision (flag cleared, kept in the temp list 0x9dd118 for 0x413b90), with an entity of
// their intelligence (0x61d390 +8)
// 0x413980
bool RemovePedsFromSweep(const float* pos, const CVector* dir) {
    if (!g_91411e)
        return false;
    bool any = false;
    for (int y = g_9dd110_4139; y <= g_9dd108_4139; y++)
        for (int x = g_9dd114_4139; x <= g_9dd10c_4139; x++) {
            float r2 = gPedRadius_93f208 * gPedRadius_93f208;
            CPtrNode_4139* n = gRepeatSectors_4139[(y & 0xf) * 16 + (x & 0xf)][1];
            CVector d2 = *dir;
            d2.z = 0.0f;
            bool hit = false;
            d2.Normalise();
            if (!n)
                continue;
            for (; n; n = n->next) {
                CEntity* e = n->item;
                if (e->m_ScanCode == gCurrentScanCode_4139)
                    continue;
                e->m_ScanCode = gCurrentScanCode_4139;
                if (!(e->m_flags >> 7 & 1) || gIgnoredEntity_4139 == e || ((CPed*)e)->IsPlayer())
                    continue;
                CVector c;
                CVector* bc = ((CPed*)e)->GetBoundCentre(&c);
                float dx = pos[0] - bc->x;
                float dy = pos[1] - bc->y;
                float dd = dx * dx + dy * dy;
                if (!(r2 > dd) || !(Func_519e30_4139(e) <= 0.0f))
                    continue;
                gTempEntities_9dd118[gNumTempEntities_9dd154] = e;
                e->RegisterReference((void**)&gTempEntities_9dd118[gNumTempEntities_9dd154]);
                hit = true;
                gNumTempEntities_9dd154++;
                char* o = ((CPedIntelligence_4139*)(char*)((CPed*)e)->m_intelligence)->Func_61d390(0);
                if (o) {
                    CEntity* e2 = *(CEntity**)(o + 8);
                    if (e2 && (e2->m_flags >> 7 & 1)) {
                        e2->m_flags &= ~0x80u;
                        gTempEntities_9dd118[gNumTempEntities_9dd154] = e2;
                        e2->RegisterReference((void**)&gTempEntities_9dd118[gNumTempEntities_9dd154]);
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
                gTempEntities_9dd118[i]->CleanUpOldReference((void**)&gTempEntities_9dd118[i]);
            gTempEntities_9dd118[i] = 0;
        }
    gNumTempEntities_9dd154 = 0;
}

// CBox_4100c0 seen without its ctor body: the original calls 0x4100f0 here
struct CColLineAlias_413 {
    __declspec(noinline) CColLineAlias_413(const CVector& a, const CVector& b); // 0x4100f0
    CVector a;
    float pad_c;
    CVector b;
    float pad_1c;
};
bool TestLineBox_413(const CColLineAlias_413* line, const float* box); // 0x411720 (alias: called, not inlined)
// the sphere moving from its centre to p hits the box (the box grown by the radius against the line)
// 0x413bf0
bool TestSphereSweepBox_413bf0(const float* s, const CVector& p, const float* box) {
    float r = s[3];
    float b[7];
    memcpy(b, box, sizeof(b));
    b[0] -= r;
    b[1] -= r;
    b[2] -= r;
    b[3] += r;
    b[4] += r;
    b[5] += r;
    CColLineAlias_413 line(*(const CVector*)s, p);
    return TestLineBox_413(&line, b) != 0;
}

// Project onto the plane that drops the normal's dominant coordinate.
// 0x413d40
int DominantNormalPlane_413d40(const CVector& normal) {
    float x = fabsf(normal.x);
    float y = fabsf(normal.y);
    float z = fabsf(normal.z);
    if (y < x && z < x)
        return 0;
    if (z < y)
        return 2;
    return 4;
}

// 0x413dc0
bool PointInProjectedTriangle_413dc0(const CVector& point, const char*,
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
    CVector edge = b - a;
    CVector offset = start - a;
    float edgeMove = DotProduct(edge, move);
    float edgeLengthSq = edge.MagnitudeSqrInline();
    float offsetMove = DotProduct(offset, move);
    float offsetEdge = DotProduct(offset, edge);
    const float epsilon = 0.00001f;
    float moveDenominator = moveLengthSq * edgeLengthSq - edgeMove * edgeMove;
    float edgeDenominator = edgeLengthSq;
    float moveNumerator = 0.0f;
    float edgeNumerator = offsetEdge;
    if (moveDenominator < epsilon) {
        moveDenominator = 1.0f;
    } else {
        edgeDenominator = moveDenominator;
        moveNumerator = offsetEdge * edgeMove - offsetMove * edgeLengthSq;
        edgeNumerator = offsetEdge * moveLengthSq - offsetMove * edgeMove;
        if (moveNumerator < 0.0f) {
            moveNumerator = 0.0f;
            edgeNumerator = offsetEdge;
        } else if (moveDenominator < moveNumerator) {
            moveNumerator = moveDenominator;
            edgeNumerator = offsetEdge + edgeMove;
            edgeDenominator = edgeLengthSq;
        }
    }

    if (edgeNumerator < 0.0f || edgeDenominator < edgeNumerator) {
        if (edgeNumerator < 0.0f) {
            edgeNumerator = 0.0f;
            moveNumerator = -offsetMove;
        } else {
            edgeNumerator = edgeDenominator;
            moveNumerator = edgeMove - offsetMove;
        }
        if (moveNumerator < 0.0f)
            moveNumerator = 0.0f;
        else if (moveNumerator <= moveLengthSq)
            moveDenominator = moveLengthSq;
        else
            moveNumerator = moveDenominator;
    }

    float alongMove = fabsf(moveNumerator) < epsilon ? 0.0f : moveNumerator / moveDenominator;
    float alongEdge = fabsf(edgeNumerator) < epsilon ? 0.0f : edgeNumerator / edgeDenominator;
    CVector separation = alongMove * move + offset - alongEdge * edge;
    return separation.MagnitudeSqrInline();
}

// 0x413fc0
void SelectClosestOfThree(const CVector* candidates, CVector* point) {
    const CVector first = {
        point->x - candidates[0].x, point->y - candidates[0].y, point->z - candidates[0].z};
    float firstDistance = first.MagnitudeSqrInline();
    const CVector second = {
        point->x - candidates[1].x, point->y - candidates[1].y, point->z - candidates[1].z};
    float secondDistance = second.MagnitudeSqrInline();
    const CVector third = {
        point->x - candidates[2].x, point->y - candidates[2].y, point->z - candidates[2].z};
    float thirdDistance = third.MagnitudeSqrInline();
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
bool TestSphereSweepTriangle_4143c0(const float* a, const float* b, const char* tri,
                                    const char* plane, const char* verts) {
    const CVector& start = *(const CVector*)a;
    CVector move = *(const CVector*)b - start;
    float radius = a[3];
    const short* packedPlane = (const short*)plane;
    CVector normal = {packedPlane[0] * 0.000244140625f, packedPlane[1] * 0.000244140625f,
                      packedPlane[2] * 0.000244140625f};
    float distance = DotProduct(normal, start) - packedPlane[3] * 0.0078125f;
    CVector vertices[3];
    const unsigned short* indices = (const unsigned short*)tri;
    for (int i = 0; i < 3; ++i) {
        const short* packed = (const short*)(verts + 6 * indices[i]);
        vertices[i].x = packed[0] * 0.0078125f;
        vertices[i].y = packed[1] * 0.0078125f;
        vertices[i].z = packed[2] * 0.0078125f;
    }

    CVector point;
    if (fabsf(distance) <= radius) {
        point = start - distance * normal;
    } else {
        CVector closest = start - radius * normal;
        float toPlane = DotProduct(vertices[0] - closest, normal);
        if (toPlane > 0.0f)
            return false;
        float approach = DotProduct(move, normal);
        if (toPlane <= approach)
            return false;
        point = (toPlane / approach) * move + closest;
    }
    if (PointInProjectedTriangle_413dc0(point, tri, normal, vertices))
        return true;
    const float lengthSq = move.MagnitudeSqrInline();
    radius *= radius;
    return SweepEdgeDistanceSq_4140e0(start, vertices[0], vertices[1], move, lengthSq) < radius || SweepEdgeDistanceSq_4140e0(start, vertices[2], vertices[1], move, lengthSq) < radius || SweepEdgeDistanceSq_4140e0(start, vertices[0], vertices[2], move, lengthSq) < radius;
}

// n nodes, all on the free list
// 0x414800
void CLinkList_414800::Init(int n) {
    nodes = new CLinkNode_414800[n];
    freeHead.next = &freeTail;
    usedHead.next = &usedTail;
    usedTail.prev = &usedHead;
    freeTail.prev = &freeHead;
    for (int i = n - 1; i >= 0; i--) {
        CLinkNode_414800* p = &nodes[i];
        p->next = freeHead.next;
        freeHead.next->prev = p;
        p->prev = &freeHead;
        freeHead.next = p;
    }
}

extern CLinkList_414800 gList_9dd494; // 0x9dd494
// 0x414940
void Func_414940() {
    gList_9dd494.Init(0x32);
    g_9dd14c_414 = 0;
    Func_41c180();
}
extern CLinkNode_414 gPlanesFreeHead_9dd4ac;  // 0x9dd4ac
extern CLinkNode_414* gPlanesFreeNext_9dd4b4; // 0x9dd4b4 (= gPlanesFreeHead_9dd4ac.next)
// the col data's triangle planes: an existing link moves to the front of the used list; else a free link
// (or the oldest used one, whose planes are dropped) is taken and the planes are calculated
// 0x4149b0
void ColDataGetTrianglePlanes_4149b0(CColData_414* d) {
    if (!*(short*)(d->b + 4))
        return;
    CLinkNode_414800* n;
    if (*(void**)(d->b + 0x1c)) {
        n = (CLinkNode_414800*)d->GetPlanesLink();
        n->next->prev = n->prev;
        n->prev->next = n->next;
        n->next = gList_9dd494.usedHead.next;
        gList_9dd494.usedHead.next->prev = n;
        n->prev = &gList_9dd494.usedHead;
        gList_9dd494.usedHead.next = n;
        return;
    }
    n = gList_9dd494.freeHead.next;
    if (n != &gList_9dd494.freeTail) {
        n->item = d;
        n->next->prev = n->prev;
        n->prev->next = n->next;
        n->next = gList_9dd494.usedHead.next;
        gList_9dd494.usedHead.next->prev = n;
        n->prev = &gList_9dd494.usedHead;
        gList_9dd494.usedHead.next = n;
    } else {
        CLinkNode_414800* old = gList_9dd494.usedTail.prev;
        ((CColData_414*)old->item)->RemoveTrianglePlanes();
        old->next->prev = old->prev;
        old->prev->next = old->next;
        old->next = gList_9dd494.freeHead.next;
        gList_9dd494.freeHead.next->prev = old;
        old->prev = &gList_9dd494.freeHead;
        gList_9dd494.freeHead.next = old;
        n = gList_9dd494.Insert((void* const&)d);
    }
    d->CalculateTrianglePlanes();
    d->SetLinkPtr((CLinkNode_414*)n);
}

// gives the triangle planes' link back to the free list, then frees them
// 0x414ab0
void ColDataFreePlanes(CColData_414* d) {
    if (!*(void**)(d->b + 0x1c))
        return;
    CLinkNode_414* n = d->GetPlanesLink();
    n->next->prev = n->prev;
    n->prev->next = n->next;
    n->next = gPlanesFreeNext_9dd4b4;
    gPlanesFreeNext_9dd4b4->prev = n;
    n->prev = &gPlanesFreeHead_9dd4ac;
    gPlanesFreeNext_9dd4b4 = n;
    d->RemoveTrianglePlanes();
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_914130; // 0x914130
struct CColSphere_4192 {
    void Set(float r, const CVector& c, unsigned char material, unsigned char flag, unsigned char light); // 0x41aa80
    CVector center;
    float radius;
    unsigned char material, flag, light, pad;
};
struct CPtrNode_4192 {
    char* item;
    CPtrNode_4192* next;
};
extern CPtrNode_4192* gSectors[120 * 120][2];            // 0xc103f0: buildings, dummies
extern unsigned short gCurrentScanCode_4192;             // 0xc100c0
extern char* gIgnoredEntity_c100b0;                      // 0xc100b0
extern CBaseModelInfo* gModelInfos[20000];               // 0xb12818
char* FindPlayerVehicle_560da0(int player, bool remote); // 0x560da0
bool TestSphereEntity_418950(void* a, void* b, char* e); // 0x418950
// sphere a against sphere b, if nearer than *minDistSq: col point on a towards b, normal from b, depth
// 0x414b00
bool ProcessSphereSphere_414b00(const float* a, const float* b, char* cp, float* minDistSq) {
    CVector d;
    d.x = a[0] - b[0];
    d.y = a[1] - b[1];
    d.z = a[2] - b[2];
    float dist = sqrt(d.x * d.x + d.y * d.y + d.z * d.z) - b[3];
    float depth = a[3] - dist;
    if (0.0f > dist)
        dist = 0.0f;
    float dsq = dist * dist;
    if (!(*minDistSq > dsq) || !(a[3] > dist))
        return false;
    d.Normalise();
    CVector p;
    p.x = a[0] - dist * d.x;
    p.y = a[1] - d.y * dist;
    p.z = a[2] - dist * d.z;
    *(CVector*)cp = p;
    *(CVector*)(cp + 0x10) = d;
    *(short*)(cp + 0x20) = *(short*)(a + 4);
    cp[0x22] = ((char*)a)[0x12];
    *(short*)(cp + 0x23) = *(short*)(b + 4);
    cp[0x25] = ((char*)b)[0x12];
    *(float*)(cp + 0x28) = depth;
    *minDistSq = dsq;
    return true;
}

// The sphere (centre, radius) in a triangle's frame, as 0x414c50 and 0x415290 both compute it inline
// (triangle layout as 0x412b10): A at (0, 0), B at (0, len) along the normalised AB, C at (cx, cy), the
// centre at (sx, sy); pd is the centre's signed plane distance.
struct SphereTriFrame_414c {
    CVector n, va, vb, vc, ab, ac, as; // ab, ac not normalised
    float pd, len, sx, sy, cx, cy;
    double crossAB, crossAC, crossBC; // crossAC is C x S (>= 0: inside AC); 0x414c50 uses -crossAC for the distance
    double bsx, bsy, bcx, bcy;        // S - B, C - B
    bool inAB, inAC, inBC;
};
static void PlaneDist_414c(SphereTriFrame_414c& f, const float* s, const char* plane_) {
    const short* pl = (const short*)plane_;
    f.n.x = pl[0] * 0.000244140625;
    f.n.y = pl[1] * 0.000244140625;
    f.n.z = pl[2] * 0.000244140625;
    f.pd = s[0] * f.n.x + s[1] * f.n.y + s[2] * f.n.z - pl[3] * 0.0078125;
}
static void TriFrame_414c(SphereTriFrame_414c& f, const float* s, const char* verts, const char* tri_) {
    const unsigned short* tri = (const unsigned short*)tri_;
    const short* sa = (const short*)(verts + tri[0] * 6);
    const short* sb = (const short*)(verts + tri[1] * 6);
    const short* sc = (const short*)(verts + tri[2] * 6);
    f.va.x = sa[0] * 0.0078125;
    f.va.y = sa[1] * 0.0078125;
    f.va.z = sa[2] * 0.0078125;
    f.vb.x = sb[0] * 0.0078125;
    f.vb.y = sb[1] * 0.0078125;
    f.vb.z = sb[2] * 0.0078125;
    f.vc.x = sc[0] * 0.0078125;
    f.vc.y = sc[1] * 0.0078125;
    f.vc.z = sc[2] * 0.0078125;
    f.ab.x = f.vb.x - f.va.x;
    f.ab.y = f.vb.y - f.va.y;
    f.ab.z = f.vb.z - f.va.z;
    f.len = sqrt(f.ab.y * f.ab.y + f.ab.x * f.ab.x + f.ab.z * f.ab.z);
    float inv = 1.0f / f.len;
    CVector e2;
    e2.x = inv * f.ab.x;
    e2.y = inv * f.ab.y;
    e2.z = inv * f.ab.z;
    CVector e1;
    CrossProduct_5b3220(&e1, &e2, &f.n);
    f.ac.x = f.vc.x - f.va.x;
    f.ac.y = f.vc.y - f.va.y;
    f.ac.z = f.vc.z - f.va.z;
    f.cy = f.ac.y * e2.y + f.ac.x * e2.x + f.ac.z * e2.z;
    f.cx = f.ac.y * e1.y + f.ac.x * e1.x + f.ac.z * e1.z;
    f.as.x = s[0] - f.va.x;
    f.as.y = s[1] - f.va.y;
    f.as.z = s[2] - f.va.z;
    f.sy = f.as.y * e2.y + f.as.x * e2.x + f.as.z * e2.z;
    f.sx = f.as.y * e1.y + f.as.x * e1.x + f.as.z * e1.z;
    f.crossAB = f.sx * f.len - f.sy * 0.0f;
    f.crossAC = (double)(f.cx * f.sy) - (double)(f.cy * f.sx);
    f.bsx = f.sx - 0.0f;
    f.bsy = f.sy - f.len;
    f.bcx = f.cx - 0.0f;
    f.bcy = f.cy - f.len;
    f.crossBC = f.bsx * f.bcy - f.bsy * f.bcx;
    f.inAB = f.crossAB >= 0.0f;
    f.inAC = f.crossAC >= 0.0f;
    f.inBC = f.crossBC >= 0.0f;
}
// the centre q against the 2D edge from its start along d (cross: q x d's area): -1 before the start,
// 1 past the end, else 0 with t and the distance (in-plane edge distance combined with the plane distance)
static int EdgeDist_414c(double qx, double qy, double dx, double dy, double cross, float pd, float* t, float* dist) {
    float lsq = (float)(dx * dx + dy * dy);
    *t = (float)((qx * dx + qy * dy) / lsq);
    if (*t <= 0.0f)
        return -1;
    if (*t >= 1.0f)
        return 1;
    float h = (float)(cross / sqrt(lsq));
    *dist = sqrt(h * h + pd * pd);
    return 0;
}

// the sphere (centre, radius) touches one triangle: distance to the plane (centre over the triangle), to
// the nearest edge or the nearest vertex, below the radius
// 0x414c50
bool TestSphereTriangle(const float* s, const char* verts, const char* tri, const char* plane) {
    SphereTriFrame_414c f;
    PlaneDist_414c(f, s, plane);
    float apd = fabs(f.pd);
    if (s[3] < apd)
        return false;
    TriFrame_414c(f, s, verts, tri);
    const CVector& c = *(const CVector*)s;
    float dist, t;
    switch (f.inAB + f.inAC + f.inBC) {
        case 0:
            return false;
        case 1: // nearest a vertex
            if (f.inAB)
                dist = (c - f.vc).Magnitude();
            else if (f.inAC)
                dist = (c - f.vb).Magnitude();
            else
                dist = f.as.Magnitude();
            break;
        case 2: // nearest an edge
            if (!f.inAB) {
                int e = EdgeDist_414c(f.sx, f.sy, 0.0f, f.len, f.crossAB, f.pd, &t, &dist);
                if (e < 0)
                    dist = f.as.Magnitude();
                else if (e > 0)
                    dist = (c - f.vb).Magnitude();
            } else if (!f.inAC) {
                int e = EdgeDist_414c(f.sx, f.sy, f.cx, f.cy, -f.crossAC, f.pd, &t, &dist);
                if (e < 0)
                    dist = f.as.Magnitude();
                else if (e > 0)
                    dist = (c - f.vc).Magnitude();
            } else {
                int e = EdgeDist_414c(f.bsx, f.bsy, f.bcx, f.bcy, f.crossBC, f.pd, &t, &dist);
                if (e < 0)
                    dist = (c - f.vb).Magnitude();
                else if (e > 0)
                    dist = (c - f.vc).Magnitude();
            }
            break;
        default: // 3: over the triangle
            dist = apd;
            break;
    }
    return s[3] > dist;
}

// the same as 0x414c50 with a col point: when the nearest triangle point is within the radius and its
// squared distance below *minDistSq, the col point gets it, the normal towards the centre, the sphere's
// surface/piece/light and the triangle's surface (+0x23; +0x24 = 0, +0x25 untouched) and the depth
// 0x415290
bool ProcessSphereTriangle_415290(const float* s, const char* verts, const char* tri, const char* plane, char* cp, float* minDistSq) {
    SphereTriFrame_414c f;
    PlaneDist_414c(f, s, plane);
    float apd = fabs(f.pd);
    if (s[3] < apd)
        return false;
    if (*minDistSq < f.pd * f.pd)
        return false;
    TriFrame_414c(f, s, verts, tri);
    const CVector& c = *(const CVector*)s;
    float dist, t;
    CVector p; // the nearest triangle point
    switch (f.inAB + f.inAC + f.inBC) {
        case 0:
            return false; // shortcut: the original goes on with stale values here; unreachable for a triangle
        case 1:
            if (f.inAB) {
                p = f.vc;
                dist = (c - f.vc).Magnitude();
            } else if (f.inAC) {
                p = f.vb;
                dist = (c - f.vb).Magnitude();
            } else {
                p = f.va;
                dist = f.as.Magnitude();
            }
            break;
        case 2: {
            const CVector* p0; // edge start, end, unnormalised direction
            const CVector* p1;
            CVector d;
            int e;
            if (!f.inAB) {
                p0 = &f.va;
                p1 = &f.vb;
                d = f.ab;
                e = EdgeDist_414c(f.sx, f.sy, 0.0f, f.len, f.crossAB, f.pd, &t, &dist);
            } else if (!f.inAC) {
                p0 = &f.va;
                p1 = &f.vc;
                d = f.ac;
                e = EdgeDist_414c(f.sx, f.sy, f.cx, f.cy, -f.crossAC, f.pd, &t, &dist);
            } else {
                p0 = &f.vb;
                p1 = &f.vc;
                d = f.vc - f.vb;
                e = EdgeDist_414c(f.bsx, f.bsy, f.bcx, f.bcy, f.crossBC, f.pd, &t, &dist);
            }
            if (e < 0) {
                p = *p0;
                dist = (c - *p0).Magnitude();
            } else if (e > 0) {
                p = *p1;
                dist = (c - *p1).Magnitude();
            } else
                p = *p0 + t * d;
            break;
        }
        default: // 3: over the triangle, the centre projected onto the plane
            dist = apd;
            p.x = s[0] - f.n.x * f.pd;
            p.y = s[1] - f.n.y * f.pd;
            p.z = s[2] - f.n.z * f.pd;
            break;
    }
    float dsq = dist * dist;
    if (!(s[3] > dist) || !(*minDistSq > dsq))
        return false;
    CVector nrm = c - p;
    nrm.Normalise();
    *(CVector*)cp = p;
    *(CVector*)(cp + 0x10) = nrm;
    *(short*)(cp + 0x20) = *(short*)(s + 4);
    cp[0x22] = ((char*)s)[0x12];
    cp[0x23] = tri[6];
    cp[0x24] = 0;
    *(float*)(cp + 0x28) = s[3] - dist;
    *minDistSq = dsq;
    return true;
}

extern CSurfaceInfos gSurfaceInfos_4162;                                                                                                       // 0xc0c750
extern unsigned gStoredTriGuard_9dd590;                                                                                                        // 0x9dd590: init guard of the function static below
extern int gStoredTri_9dd564[11];                                                                                                              // 0x9dd564
#define gStoredTriSet_9dd588 (((char*)gStoredTri_9dd564)[0x24])                                                                                // 0x9dd588 (set by 0x412b10): one name with the array (no alias assumption)
bool ProcessLineSphere_4162(const float* line, const char* sphere, char* cp, float* minT);                                                     // 0x411500 (alias)
bool ProcessLineBox_411bd0(const float* line, const char* box, char* cp, float* minT);                                                         // 0x411bd0
bool ProcessLineTriangle_412b10(const float* line, const char* verts, const char* tri, const char* plane, char* cp, float* minT, int* stored); // 0x412b10
CVector* Func_5b3260_4162(CVector* out, const CMatrix* m, const CVector* v);                                                                   // 0x5b3260 rotation only
CVector* Func_5b3320_4162(CVector* out, const CMatrix* m, const CVector* v);                                                                   // 0x5b3320
extern CSurfaceInfos gSurfaceInfos_415;                                                                                                        // 0xc0c750
bool ProcessLineSphere_4150(const float* line, const char* sphere, char* cp, float* minT);                                                     // 0x411500 (alias)
// 0x415ae0
bool TestLineSphere(const float* line, const char* sphere) {
    const float* s = reinterpret_cast<const float*>(sphere);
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
bool TestLineBox_415(const float* line, const char* box);                   // 0x411720 (alias: called)
CVector* Func_5b3320_415(CVector* out, const CMatrix* m, const CVector* v); // 0x5b3320
CVector* Func_5b3260_415(CVector* out, const CMatrix* m, const CVector* v); // 0x5b3260
CMatrix* Func_5b1b70_415(const CMatrix* m, CMatrix* out);                   // 0x5b1b70
// the line in the col model's space (the inverse of m); shortcut: the original keeps the inverse in a
// function static at 0x9dd4c8 (0x9dd518 for 0x416040), a local here; upgrade if anything reads it there
static CColLineAlias_413 LineToModel_415(const float* line, const CMatrix* m) {
    CMatrix inv;
    inv.m_attached = 0;
    inv.m_ownsAttached = 0;
    Func_5b1b70_415(m, &inv);
    CVector t1, t2;
    CVector* e = Func_5b3320_415(&t1, &inv, (const CVector*)(line + 4));
    return CColLineAlias_413(*Func_5b3320_415(&t2, &inv, (const CVector*)line), *e);
}

// distance of p from the segment a-b
// 0x415cd0
float DistToLine(const CVector* a, const CVector* b, const CVector* p) {
    float lx = b->x - a->x, ly = b->y - a->y, lz = b->z - a->z;
    float vx = p->x - a->x, vy = p->y - a->y, vz = p->z - a->z;
    float dot = vx * lx + vy * ly + vz * lz;
    if (dot <= 0.0f)
        return (float)sqrt(vx * vx + vy * vy + vz * vz);
    float len2 = lx * lx + ly * ly + lz * lz;
    if (dot >= len2) {
        float wx = p->x - b->x, wy = p->y - b->y, wz = p->z - b->z;
        return (float)sqrt(wx * wx + wy * wy + wz * wz);
    }
    float r = vx * vx + vy * vy + vz * vz - dot * dot / len2;
    if (r <= 0.0f)
        return 0.0f;
    return (float)sqrt(r);
}
static bool SkipSurface_415(char seeThrough, char shootThrough, int s) {
    return (seeThrough && gSurfaceInfos_415.IsSeeThrough(s)) || (shootThrough && gSurfaceInfos_415.IsShootThrough(s));
}
// the line (world space) hits anything of the col model placed by m (optionally ignoring see-through /
// shoot-through surfaces)
// 0x415e40
bool TestLineOfSightColModel(const float* line, const CMatrix* m, const char* cm, char seeThrough, char shootThrough) {
    CColData_414* data = ((CColData_414*)(*(char**)(cm + 0x2c)));
    if (!(char*)data)
        return false;
    CColLineAlias_413 lm = LineToModel_415(line, m);
    CColLineAlias_413* l = &lm;
    if (!TestLineBox_415((const float*)l, cm))
        return false;
    for (int i = 0; i < *(short*)(char*)data; i++) {
        char* s = data->field_8 + i * 0x14;
        if (!SkipSurface_415(seeThrough, shootThrough, (unsigned char)s[0x10]) && TestLineSphere((const float*)l, s))
            return true;
    }
    for (int i = 0; i < (*(short*)&data->b[2]); i++) {
        char* b = data->field_c + i * 0x1c;
        if (!SkipSurface_415(seeThrough, shootThrough, (unsigned char)b[0x18]) && TestLineBox_415((const float*)l, b))
            return true;
    }
    ColDataGetTrianglePlanes_4149b0((CColData_414*)(char*)data);
    for (int i = 0; i < (*(short*)&data->b[4]); i++) {
        char* tri = data->field_18 + i * 8;
        if (!SkipSurface_415(seeThrough, shootThrough, (unsigned char)tri[6]) && TestLineTriangle_412580((const float*)l, data->field_14, tri, data->field_1c + i * 10))
            return true;
    }
    return false;
}

// the same as 0x4162c0 without the stored triangle, counting triangle hits (0x9dd148)
// 0x416040
bool ProcessLineOfSightColModel2(const float* line, const CMatrix* m, const char* cm, char* cp, float* minT, char seeThrough, char shootThrough) {
    CColData_414* data = ((CColData_414*)(*(char**)(cm + 0x2c)));
    if (!(char*)data)
        return false;
    CColLineAlias_413 lm = LineToModel_415(line, m);
    CColLineAlias_413* l = &lm;
    if (!TestLineBox_415((const float*)l, cm))
        return false;
    float t = *minT;
    for (int i = 0; i < *(short*)(char*)data; i++) {
        char* s = data->field_8 + i * 0x14;
        if (!SkipSurface_415(seeThrough, shootThrough, (unsigned char)s[0x10]))
            ProcessLineSphere_4150((const float*)l, s, cp, &t);
    }
    for (int i = 0; i < (*(short*)&data->b[2]); i++) {
        char* b = data->field_c + i * 0x1c;
        if (!SkipSurface_415(seeThrough, shootThrough, (unsigned char)b[0x18]))
            ProcessLineBox_411bd0((const float*)l, b, cp, &t);
    }
    ColDataGetTrianglePlanes_4149b0((CColData_414*)(char*)data);
    for (int i = 0; i < (*(short*)&data->b[4]); i++) {
        char* tri = data->field_18 + i * 8;
        if (!SkipSurface_415(seeThrough, shootThrough, (unsigned char)tri[6]) && ProcessLineTriangle_412b10((const float*)l, data->field_14, tri, data->field_1c + i * 10, cp, &t, 0))
            gNumLineSphereTests++;
    }
    if (!(t < *minT))
        return false;
    CVector tmp;
    *(CVector*)cp = *Func_5b3320_415(&tmp, m, (CVector*)cp);
    *(CVector*)(cp + 0x10) = *Func_5b3260_415(&tmp, m, (CVector*)(cp + 0x10));
    *minT = t;
    return true;
}

// the line (world space) against a col model placed by the matrix: spheres, boxes, then triangles (planes
// computed first), optionally skipping see-through surfaces; a hit nearer than *minT gives the col point
// in world space (and the hit triangle, with its vertices transformed, in stored when given)
// 0x4162c0
bool ProcessLineOfSightColModel(const float* line, const CMatrix* m, const char* cm, char* cp, float* minT, char seeThrough, char unused, int* stored) {
    CColData_414* data = ((CColData_414*)(*(char**)(cm + 0x2c)));
    if (!(char*)data)
        return false;
    if (!(gStoredTriGuard_9dd590 & 1))
        gStoredTriGuard_9dd590 |= 1;
    float l[8];
    float dx = line[0] - m->pos.x, dy = line[1] - m->pos.y, dz = line[2] - m->pos.z;
    l[0] = dz * m->right.z + dy * m->right.y + dx * m->right.x;
    l[1] = m->up.z * dz + dy * m->up.y + m->up.x * dx;
    l[2] = dy * m->at.y + m->at.x * dx + m->at.z * dz;
    dx = line[4] - m->pos.x;
    float ey = line[5] - m->pos.y;
    float ez = line[6] - m->pos.z;
    l[4] = ez * m->right.z + ey * m->right.y + dx * m->right.x;
    l[5] = m->up.z * ez + ey * m->up.y + m->up.x * dx;
    l[6] = ey * m->at.y + m->at.x * dx + m->at.z * ez;
    if (!TestLineBox_411720(l, (const float*)cm))
        return false;
    float t = *minT;
    for (int i = 0; i < *(short*)(char*)data; i++) {
        char* s = data->field_8 + i * 0x14;
        if (!seeThrough || !gSurfaceInfos_4162.IsSeeThrough((unsigned char)s[0x10]))
            ProcessLineSphere_4162(l, s, cp, &t);
    }
    for (int i = 0; i < (*(short*)&data->b[2]); i++) {
        char* b = data->field_c + i * 0x1c;
        if (!seeThrough || !gSurfaceInfos_4162.IsSeeThrough((unsigned char)b[0x18]))
            ProcessLineBox_411bd0(l, b, cp, &t);
    }
    ColDataGetTrianglePlanes_4149b0((CColData_414*)(char*)data);
    gStoredTriSet_9dd588 = 0;
    for (int i = 0; i < (*(short*)&data->b[4]); i++) {
        char* tri = data->field_18 + i * 8;
        if (!seeThrough || !gSurfaceInfos_4162.IsSeeThrough((unsigned char)tri[6]))
            ProcessLineTriangle_412b10(l, data->field_14, tri, data->field_1c + i * 10, cp, &t, gStoredTri_9dd564);
    }
    if (!(t < *minT))
        return false;
    CVector tmp;
    *(CVector*)cp = *Func_5b3320_4162(&tmp, m, (CVector*)cp);
    *(CVector*)(cp + 0x10) = *Func_5b3260_4162(&tmp, m, (CVector*)(cp + 0x10));
    if (gStoredTriSet_9dd588 && stored) {
        memcpy(stored, gStoredTri_9dd564, 0x2c);
        *(CVector*)stored = *Func_5b3320_4162(&tmp, m, (CVector*)stored);
        *(CVector*)(stored + 3) = *Func_5b3320_4162(&tmp, m, (CVector*)(stored + 3));
        *(CVector*)(stored + 6) = *Func_5b3320_4162(&tmp, m, (CVector*)(stored + 6));
    }
    *minT = t;
    return true;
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
    n = *CrossProduct_5b3220(&n, &ac, &ab);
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
bool TestSphereSweepSphere_416ad0(const float* a, const float* b, const char* sphere) {
    const CColSphere_4192& target = *(const CColSphere_4192*)sphere;
    if ((unsigned char)TestSphereSphere_4107d0(a, &target.center.x))
        return true;
    if ((unsigned char)TestSphereSphere_4107d0(b, &target.center.x))
        return true;
    CColLineAlias_413 line(*(const CVector*)a, *(const CVector*)b);
    CColSphere_4192 expanded = target;
    expanded.radius += a[3];
    if (TestLineSphere(&line.a.x, (const char*)&expanded))
        return true;
    return false;
}

// 0x416b50
void ClosestPointOnSegment_416b50(const CVector* point, const CVector* start, const CVector* end, CVector* out) {
    CVector offset = {point->x - start->x, point->y - start->y, point->z - start->z};
    CVector direction = {end->x - start->x, end->y - start->y, end->z - start->z};
    float length = (float)sqrt(direction.MagnitudeSqrInline());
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
    CVector projected = {
        direction.x * projection, direction.y * projection, direction.z * projection};
    CVector result = {start->x + projected.x, projected.y + start->y, start->z + projected.z};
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

// The candidate list is grouped by entity. Continuation records carry a null entity;
// the triangle index is complemented for a test in the reverse direction.
struct CSphereSweepCandidate {
    enum Type { End = 0,
                Triangle = 1,
                Sphere = 2,
                Box = 3 };
    unsigned char type;      // +0
    CEntity* entity;         // +4
    unsigned short triangle; // +8
    unsigned short sphere;   // +0xa
    unsigned short box;      // +0xc
};
typedef char CSphereSweepCandidate_size_check[sizeof(CSphereSweepCandidate) == 0x10 || sizeof(void*) != 4 ? 1 : -1];

// 0x416d60
bool TestSphereSweepList_416d60(const CColSphere_4192* sphere, const CVector* move,
                                int count, const CSphereSweepCandidate* in, int* countOut,
                                CSphereSweepCandidate* out) {
    CColSphere_4192 start = *sphere;
    float endX = sphere->center.x + move->x;
    float endY = sphere->center.y + move->y;
    float endZ = sphere->center.z + move->z;
    CVector endCenter = {endX, endY, endZ};
    CColSphere_4192 end;
    end.center = endCenter;
    end.radius = sphere->radius;
    CColSphere_4192 baseStart = start;
    CColSphere_4192 baseEnd = end;
    const CColData_414* data; // sic: unset while the list starts with a continuation record
    const char* vertices;
    const char* triangles;
    const char* planes;

    const CSphereSweepCandidate* c = in;
    for (int i = 0; i < count; ++i, ++c) {
        const CSphereSweepCandidate& candidate = *c;
        if (candidate.entity) {
            CEntity* entity = candidate.entity;
            start = baseStart;
            end = baseEnd;
            CMatrix* transform = entity->GetMatrix();
            data = (const CColData_414*)((const CColModel_41a*)entity->GetColModel())->data;
            if (!data)
                continue;
            vertices = *(const char* const*)(data->b + 0x14);
            triangles = *(const char* const*)(data->b + 0x18);
            planes = *(const char* const*)(data->b + 0x1c);
            CMatrix inverse;
            inverse.m_attached = 0;
            inverse.m_ownsAttached = 0;
            Invert(*transform, inverse);
            CColLineAlias_413 world(start.center, end.center);
            CVector ta, tb;
            CColLineAlias_413 local(*MultiplyMatrixWithVector(&ta, &inverse, &world.a), *MultiplyMatrixWithVector(&tb, &inverse, &world.b));
            start.center = local.a;
            end.center = local.b;
            int n = *countOut;
            out[n].entity = entity;
            out[n].type = CSphereSweepCandidate::End;
        }

        switch (candidate.type) {
            case CSphereSweepCandidate::Triangle: {
                unsigned short index = candidate.triangle;
                if (index < 0x7fff) {
                    if (!TestSphereSweepTriangle_4143c0(&start.center.x, &end.center.x, triangles + index * 8,
                                                        planes + index * 10, vertices))
                        continue;
                    int n = (*countOut)++;
                    out[n].triangle = index;
                    out[n].type = CSphereSweepCandidate::Triangle;
                } else {
                    index = 0xffff - index;
                    // the reverse direction: the sweep from the end back to the start
                    if (!TestSphereSweepTriangle_4143c0(&end.center.x, &start.center.x, triangles + index * 8,
                                                        planes + index * 10, vertices))
                        continue;
                    int n = (*countOut)++;
                    out[n].triangle = 0xffff - index;
                    out[n].type = CSphereSweepCandidate::Triangle;
                }
                break;
            }
            case CSphereSweepCandidate::Sphere: {
                unsigned short index = candidate.sphere;
                const char* spheres = *(const char* const*)(data->b + 8);
                if (!TestSphereSweepSphere_416ad0(&start.center.x, &end.center.x, spheres + index * 0x14))
                    continue;
                int n = (*countOut)++;
                out[n].sphere = index;
                out[n].type = CSphereSweepCandidate::Sphere;
                break;
            }
            case CSphereSweepCandidate::Box: {
                unsigned short index = candidate.box;
                const char* boxes = *(const char* const*)(data->b + 0xc);
                if (!TestSphereSweepBox_413bf0(&start.center.x, end.center, (const float*)(boxes + index * 0x1c)))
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
void ColModelGetTrianglePlanes(CColModel_41a* m) {
    if (m->data)
        ColDataGetTrianglePlanes_4149b0((CColData_414*)m->data);
}

// ProcessColModels scratch (statics of 0x417140; names from use). Sphere records are 0x14 bytes
// (centre, radius, surface +0x10, piece +0x11, light +0x12).
// shortcut: the two matrices are function statics in the original (init guard 0x9e0538 bits 8/0x10 clear
// their attached rw matrix and register atexit dtors 0x89d170/0x89d160; bits 1/2/4 guard trivially
// constructed ones); here they are used in place without the guard, which only matters for the dtors.
extern CMatrix gColMatAtoB_9e04f0;  // 0x9e04f0 inverse(B) * A
extern CMatrix gColMatBtoA_9e04a8;  // 0x9e04a8 inverse(A) * B
extern char gColSpheresA_9dfaa8[];  // 0x9dfaa8 A's spheres (or disks) in B's space, 128 records
extern int gColSphereIdxA_9df8a8[]; // 0x9df8a8 A's spheres touching B's box (128)
extern char gColSpheresB_9deea8[];  // 0x9deea8 B's spheres, then B's disks, in A's space (128 records)
extern int gColSphereIdxB_9deca8[]; // 0x9deca8 B's spheres touching A's box (128)
extern int gColBoxIdxB_9deba8[];    // 0x9deba8 B's boxes touching A's bounding sphere (64)
extern int gColTriIdxB_9de248[];    // 0x9de248 B's triangles touching A's bounding sphere (600)
extern char gColLineHit_9de238[];   // 0x9de238 per line of A: hit
extern float gColLinesA_9de038[];   // 0x9de038 A's lines in B's space (start +0, end +0x10; 16)
extern int gColLineIdx_9ddff8[];    // 0x9ddff8 A's lines tested (all of them)
extern int gColTriIdxA_9dd698[];    // 0x9dd698 A's triangles touching B's bounding sphere (600)
extern int gColBoxIdxA_9dd598[];    // 0x9dd598 A's boxes touching B's bounding sphere
// a sphere / disk record (centre, radius, surface) copied with its centre moved by m
static void SphereToSpace_417(char* out, const char* in, CMatrix* m) {
    CVector t;
    *(float*)(out + 0xc) = *(const float*)(in + 0xc);
    *(CVector*)out = *MultiplyMatrixWithVector(&t, m, (CVector*)in);
    *(short*)(out + 0x10) = *(const short*)(in + 0x10);
    out[0x12] = in[0x12];
}
static void PointToWorld_417(char* cp, CMatrix* m) {
    CVector t;
    *(CVector*)cp = *MultiplyMatrixWithVector(&t, m, (CVector*)cp);
    *(CVector*)(cp + 0x10) = *Multiply3x3_MV(&t, m, (CVector*)(cp + 0x10));
}
// the disk's surface height over a hit point p (disk space): the disk sphere's top above p's xy
static float DiskHeight_417(const char* disk, const CVector& p) {
    const float* d = (const float*)disk;
    float dy = p.y - d[1];
    float dx = p.x - d[0];
    return sqrt(d[3] * d[3] - dy * dy - dx * dx) + p.z;
}
static void SetSurfaceA_417(char* cp, const char* s) {
    *(short*)(cp + 0x20) = *(const short*)(s + 0x10);
    cp[0x22] = s[0x12];
}

// Collision of col model A (placed by mA) against col model B (placed by mB): A's spheres against B's
// spheres, disks, boxes and triangles (in B's space), A's lines (or disks: their hits set the line
// distances, e.g. wheels) against B, then B's spheres against A's triangles and boxes (in A's space,
// surfaces swapped back). Col points (0x2c each, up to 32) in world space; returns their number. With
// split, hits of A spheres with piece <= 2 each get their own col point.
// 0x417120
void Func_417120(CUnk_40ff50* p0) {
    if (p0->field_2c) {
        ColDataFreePlanes((CColData_414*)p0->field_2c);
    }
}

// 0x417140
int ProcessColModels_417140(CMatrix* mA, char* cmA, CMatrix* mB, char* cmB, char* points, char* linePoints, float* lineDists, bool split) {
    char* dA = *(char**)(cmA + 0x2c);
    CColData_414* dB = ((CColData_414*)(*(char**)(cmB + 0x2c)));
    if (!dA || !(char*)dB)
        return 0;
    CMatrix tmp;
    CVector t;
    gColMatAtoB_9e04f0.Func_5b1e10(Func_5b1b70(mB, &gColMatAtoB_9e04f0));
    gColMatAtoB_9e04f0.Func_5b1e10(Func_5b2590(&tmp, &gColMatAtoB_9e04f0, mA));
    tmp.Func_5b1130();
    float sA[4]; // A's bounding sphere in B's space
    sA[3] = *(float*)(cmA + 0x24);
    *(CVector*)sA = *MultiplyMatrixWithVector(&t, &gColMatAtoB_9e04f0, (CVector*)(cmA + 0x18));
    if (!TestSphereBox(sA, (float*)cmB))
        return 0;
    gColMatBtoA_9e04a8.Func_5b1e10(Func_5b1b70(mA, &gColMatBtoA_9e04a8));
    gColMatBtoA_9e04a8.Func_5b1e10(Func_5b2590(&tmp, &gColMatBtoA_9e04a8, mB));
    tmp.Func_5b1130();

    for (int i = 0; i < *(short*)dA; i++)
        SphereToSpace_417(gColSpheresA_9dfaa8 + i * 0x14, *(char**)(dA + 8) + i * 0x14, &gColMatAtoB_9e04f0);
    int nSphA = 0;
    for (int i = 0; i < *(short*)dA; i++)
        if (TestSphereBox((float*)(gColSpheresA_9dfaa8 + i * 0x14), (float*)cmB))
            gColSphereIdxA_9df8a8[nSphA++] = i;
    for (int i = 0; i < *(short*)(char*)dB; i++)
        SphereToSpace_417(gColSpheresB_9deea8 + i * 0x14, dB->field_8 + i * 0x14, &gColMatBtoA_9e04a8);
    int nSphB = 0;
    for (int i = 0; i < *(short*)(char*)dB; i++)
        if (TestSphereBox((float*)(gColSpheresB_9deea8 + i * 0x14), (float*)cmA))
            gColSphereIdxB_9deca8[nSphB++] = i;
    if (!nSphA && !dA[6] && !nSphB)
        return 0;

    int nDiskB = 0;
    if ((((char*)dB)[7] & 1) && ((char*)dB)[6]) {
        for (int i = 0; i < ((char*)dB)[6]; i++)
            SphereToSpace_417(gColSpheresB_9deea8 + (*(short*)(char*)dB + i) * 0x14, dB->field_10 + i * 0x24, &gColMatBtoA_9e04a8);
        int* idx = gColSphereIdxB_9deca8; // sic: overwrites the sphere list from its start, disk numbers unshifted
        for (int i = 0; i < ((char*)dB)[6]; i++)
            if (TestSphereBox((float*)(gColSpheresB_9deea8 + (*(short*)(char*)dB + i) * 0x14), (float*)cmA)) {
                nDiskB++;
                *idx++ = i;
                if (idx >= gColSphereIdxB_9deca8 + 128)
                    break;
            }
    }
    int nBoxB = 0;
    for (int i = 0; i < (*(short*)&dB->b[2]); i++)
        if (TestSphereBox(sA, (float*)(dB->field_c + i * 0x1c))) {
            gColBoxIdxB_9deba8[nBoxB++] = i;
            if (nBoxB >= 64)
                break;
        }
    ColDataGetTrianglePlanes_4149b0((CColData_414*)(char*)dB);
    char* planesB = dB->field_1c;
    int nTriB = 0;
    if ((*(short*)&dB->b[4])) {
        if (((char*)dB)[7] & 2) {
            // triangle sections (0x1c: box, first +0x18, last +0x1a) stored backwards before the triangles
            for (int s = 0; s < ((CColData_414*)(char*)dB)->Func_410340(); s++) {
                const char* sec = dB->field_18 - 0x20 - s * 0x1c;
                if (!TestSphereBox(sA, (const float*)sec))
                    continue;
                for (int i = *(short*)(sec + 0x18); i <= *(short*)(sec + 0x1a); i++)
                    if (TestSphereTriangle(sA, dB->field_14, dB->field_18 + i * 8, dB->field_1c + i * 10)) {
                        gColTriIdxB_9de248[nTriB++] = i;
                        if (nTriB >= 0x257)
                            break;
                    }
            }
        } else {
            for (int i = 0; i < (*(short*)&dB->b[4]); i++)
                if (TestSphereTriangle(sA, dB->field_14, dB->field_18 + i * 8, dB->field_1c + i * 10)) {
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
    *(float*)(points + 0x28) = -1.0f;
    for (int k = 0; k < nSphA; k++) {
        float minD = 1e24f;
        const char* sphA = *(char**)(dA + 8) + gColSphereIdxA_9df8a8[k] * 0x14;
        const float* s = (const float*)(gColSpheresA_9dfaa8 + gColSphereIdxA_9df8a8[k] * 0x14);
        bool hit = false;
        for (int j = 0; j < nSphB; j++) {
            int idx = gColSphereIdxB_9deca8[j];
            const char* o;
            if (idx < *(short*)(char*)dB)
                o = dB->field_8 + idx * 0x14;
            else if ((((char*)dB)[7] & 1) && ((char*)dB)[6])
                o = dB->field_10 + (idx - *(short*)(char*)dB) * 0x24;
            else
                continue;
            if (ProcessSphereSphere_414b00(s, (const float*)o, points + n * 0x2c, &minD))
                hit = true;
        }
        char* cp = points + n * 0x2c;
        for (int j = 0; j < nBoxB; j++)
            if (ProcessSphereBox_410a70(s, dB->field_c + gColBoxIdxB_9deba8[j] * 0x1c, cp, &minD)) {
                SetSurfaceA_417(cp, sphA);
                if (!split || (unsigned char)sphA[0x11] > 2 || n >= 31)
                    hit = true;
                else {
                    n++;
                    minD = 1e24f;
                    cp = points + n * 0x2c;
                    hit = false;
                    *(float*)(cp + 0x28) = -1.0f;
                }
            }
        cp = points + n * 0x2c;
        for (int j = 0; j < nTriB; j++) {
            int ti = gColTriIdxB_9de248[j];
            if (ProcessSphereTriangle_415290(s, dB->field_14, dB->field_18 + ti * 8, dB->field_1c + ti * 10, cp, &minD)) {
                if (!split || (unsigned char)sphA[0x11] > 2 || n >= 31)
                    hit = true;
                else {
                    n++;
                    minD = 1e24f;
                    cp = points + n * 0x2c;
                    hit = false;
                    *(float*)(cp + 0x28) = -1.0f;
                }
            }
        }
        if (hit) {
            if (n >= 31)
                break;
            n++;
            *(float*)(points + n * 0x2c + 0x28) = -1.0f;
        }
    }

    // A's lines or disks against B
    if (!(dA[7] & 1)) {
        for (int i = 0; i < dA[6]; i++) {
            const char* l = *(char**)(dA + 0x10) + i * 0x20;
            *(CVector*)(gColLinesA_9de038 + i * 8) = *MultiplyMatrixWithVector(&t, &gColMatAtoB_9e04f0, (CVector*)l);
            *(CVector*)(gColLinesA_9de038 + i * 8 + 4) = *MultiplyMatrixWithVector(&t, &gColMatAtoB_9e04f0, (CVector*)(l + 0x10));
        }
        int nLines = 0;
        for (int i = 0; i < dA[6]; i++) {
            gColLineIdx_9ddff8[i] = i;
            nLines = i + 1;
        }
        for (int k = 0; k < nLines; k++) {
            int li = gColLineIdx_9ddff8[k];
            const float* l = gColLinesA_9de038 + li * 8;
            char* lp = linePoints + li * 0x2c;
            gColLineHit_9de238[k] = 0;
            for (int j = 0; j < nSphB; j++)
                if (ProcessLineSphere_411500(l, (const float*)(dB->field_8 + gColSphereIdxB_9deca8[j] * 0x14), lp, &lineDists[li]))
                    gColLineHit_9de238[k] = 1;
            for (int j = 0; j < nBoxB; j++)
                if (ProcessLineBox_411bd0(l, dB->field_c + gColBoxIdxB_9deba8[j] * 0x1c, lp, &lineDists[li]))
                    gColLineHit_9de238[k] = 1;
            for (int j = 0; j < nTriB; j++) {
                int ti = gColTriIdxB_9de248[j];
                if (ProcessLineTriangle_412b10(l, dB->field_14, dB->field_18 + ti * 8, dB->field_1c + ti * 10, lp, &lineDists[li], 0))
                    gColLineHit_9de238[k] = 1;
            }
            if (gColLineHit_9de238[k])
                PointToWorld_417(linePoints + gColLineIdx_9ddff8[k] * 0x2c, mB);
        }
    } else {
        for (int i = 0; i < dA[6]; i++)
            *(float*)(*(char**)(dA + 0x10) + i * 0x24 + 8) = lineDists[i]; // the disk centre's z from the line distance
        for (int i = 0; i < dA[6]; i++)
            SphereToSpace_417(gColSpheresA_9dfaa8 + i * 0x14, *(char**)(dA + 0x10) + i * 0x24, &gColMatAtoB_9e04f0);
        char* cp = points + n * 0x2c;
        for (int i = 0; i < dA[6]; i++) {
            const char* disk = *(char**)(dA + 0x10) + i * 0x24;
            const float* s = (const float*)(gColSpheresA_9dfaa8 + i * 0x14);
            CColPoint_41a* lp = ((CColPoint_41a*)(linePoints + i * 0x2c));
            float* ld = &lineDists[i];
            gColLineHit_9de238[i] = 0;
            *(float*)(cp + 0x28) = -1.0f;
            if (!TestSphereBox(s, (float*)cmB))
                continue;
            float minD = 1e24f, best = 1e24f;
            bool hit = false;
            for (int j = 0; j < nSphB; j++)
                if (ProcessSphereSphere_414b00(s, (const float*)(dB->field_8 + gColSphereIdxB_9deca8[j] * 0x14), cp, &minD)) {
                    CVector p = *MultiplyMatrixWithVector(&t, &gColMatBtoA_9e04a8, (CVector*)cp);
                    CVector unused;
                    Multiply3x3_MV(&unused, &gColMatBtoA_9e04a8, (CVector*)(cp + 0x10)); // result unused in the original
                    float h = DiskHeight_417(disk, p);
                    if (*ld <= h) {
                        gColLineHit_9de238[i] = 1;
                        *ld = h;
                        *(CColPoint_41a*)(char*)lp = *(CColPoint_41a*)cp;
                        lp->d[10] = *(float*)(cp + 0x28);
                        SetSurfaceA_417((char*)lp, disk);
                    }
                    minD = 1e24f;
                }
            for (int j = 0; j < nBoxB; j++) {
                if (ProcessSphereBox_410a70(s, dB->field_c + gColBoxIdxB_9deba8[j] * 0x1c, cp, &minD)) {
                    CVector p = *MultiplyMatrixWithVector(&t, &gColMatBtoA_9e04a8, (CVector*)cp);
                    CVector nrm = *Multiply3x3_MV(&t, &gColMatBtoA_9e04a8, (CVector*)(cp + 0x10));
                    if (((const float*)disk)[2] <= p.z || nrm.z <= 0.5f) {
                        if (best > minD) {
                            best = minD;
                            SetSurfaceA_417(cp, disk);
                            hit = true;
                        }
                    } else {
                        float h = DiskHeight_417(disk, p);
                        if (*ld <= h) {
                            if (h - *ld > (float)(((const float*)disk)[3] * 0.35)) {
                                SetSurfaceA_417(cp, disk);
                                best = minD;
                                hit = true;
                            }
                            gColLineHit_9de238[i] = 1;
                            *ld = h;
                            *(CColPoint_41a*)(char*)lp = *(CColPoint_41a*)cp;
                            lp->d[10] = *(float*)(cp + 0x28);
                            SetSurfaceA_417((char*)lp, disk);
                        }
                    }
                }
                minD = 1e24f;
            }
            char tcp[0x2c];
            memcpy(tcp, cp, 0x2c);
            for (int j = 0; j < nTriB; j++) {
                int ti = gColTriIdxB_9de248[j];
                *(float*)(tcp + 0x28) = -1.0f;
                if (ProcessSphereTriangle_415290(s, dB->field_14, dB->field_18 + ti * 8, dB->field_1c + ti * 10, tcp, &minD)) {
                    const short* pl = (const short*)(planesB + ti * 10);
                    float nx = pl[0] * 0.000244140625;
                    float ny = pl[1] * 0.000244140625;
                    float nz = pl[2] * 0.000244140625;
                    if (0.3f < nz && mB->at.z > 0.9) { // a flat enough triangle on an upright B: its own normal
                        ((float*)tcp)[4] = nx;
                        ((float*)tcp)[5] = ny;
                        ((float*)tcp)[6] = nz;
                    }
                    if (DiskTriangleHit_4123f0(tcp, &gColMatBtoA_9e04a8, disk, cp, &gColLineHit_9de238[i], ld, (char*)lp))
                        hit = true;
                }
            }
            if (hit && n < 31) {
                n++;
                *(float*)(points + n * 0x2c + 0x28) = -1.0f;
                cp = points + n * 0x2c;
            }
            if (gColLineHit_9de238[i])
                PointToWorld_417((char*)lp, mB);
            else
                *ld = -1e8f;
        }
    }
    for (int i = 0; i < n; i++)
        PointToWorld_417(points + i * 0x2c, mB);

    // B's spheres against A's triangles and boxes
    int nRev = 0;
    if (nSphB > 0 && (*(short*)(dA + 4) || *(short*)(dA + 2))) {
        float sB[4]; // B's bounding sphere in A's space
        sB[3] = *(float*)(cmB + 0x24);
        *(CVector*)sB = *MultiplyMatrixWithVector(&t, &gColMatBtoA_9e04a8, (CVector*)(cmB + 0x18));
        int nTriA = 0, nBoxA = 0;
        if (*(short*)(dA + 4)) {
            if (*(char**)(cmA + 0x2c))
                ColDataGetTrianglePlanes_4149b0(*(CColData_414**)(cmA + 0x2c));
            for (int i = 0; i < *(short*)(dA + 4); i++)
                if (TestSphereTriangle(sB, *(char**)(dA + 0x14), *(char**)(dA + 0x18) + i * 8, *(char**)(dA + 0x1c) + i * 10)) {
                    gColTriIdxA_9dd698[nTriA++] = i;
                    if (nTriA >= 0x257)
                        break;
                }
        }
        for (int i = 0; i < *(short*)(dA + 2); i++)
            if (TestSphereBox(sB, (float*)(*(char**)(dA + 0xc) + i * 0x1c)))
                gColBoxIdxA_9dd598[nBoxA++] = i;
        int nB = nSphB - nDiskB;
        if (nTriA) {
            char* cp = points + n * 0x2c;
            *(float*)(cp + 0x28) = -1.0f;
            for (int k = 0; k < nB; k++) {
                float minD = 1e24f;
                bool hit = false;
                const float* s = (const float*)(gColSpheresB_9deea8 + gColSphereIdxB_9deca8[k] * 0x14);
                for (int j = 0; j < nTriA; j++) {
                    int ti = gColTriIdxA_9dd698[j];
                    if (ProcessSphereTriangle_415290(s, *(char**)(dA + 0x14), *(char**)(dA + 0x18) + ti * 8, *(char**)(dA + 0x1c) + ti * 10, cp, &minD))
                        hit = true;
                }
                if (hit) {
                    float* nrm = (float*)(cp + 0x10);
                    nrm[0] = (float)(nrm[0] * -1.0);
                    nrm[1] = (float)(nrm[1] * -1.0);
                    nrm[2] = (float)(nrm[2] * -1.0);
                    if (n >= 31)
                        break;
                    nRev++;
                    n++;
                    *(float*)(points + n * 0x2c + 0x28) = -1.0f;
                    cp = points + n * 0x2c;
                }
            }
        }
        if (nBoxA && nB > 0) {
            for (int k = 0; k < nB; k++) {
                float minD = 1e24f;
                const char* sphB = dB->field_8 + gColSphereIdxB_9deca8[k] * 0x14;
                const float* s = (const float*)(gColSpheresB_9deea8 + gColSphereIdxB_9deca8[k] * 0x14);
                char* cp = points + n * 0x2c;
                for (int j = 0; j < nBoxA; j++) {
                    const char* box = *(char**)(dA + 0xc) + gColBoxIdxA_9dd598[j] * 0x1c;
                    if (ProcessSphereBox_410a70(s, box, cp, &minD)) {
                        *(short*)(cp + 0x20) = *(const short*)(box + 0x18);
                        cp[0x22] = box[0x1a];
                        *(short*)(cp + 0x23) = *(const short*)(sphB + 0x10);
                        cp[0x25] = sphB[0x12];
                        float* nrm = (float*)(cp + 0x10);
                        nrm[0] = (float)(nrm[0] * -1.0);
                        nrm[1] = (float)(nrm[1] * -1.0);
                        nrm[2] = (float)(nrm[2] * -1.0);
                        if (n >= 31)
                            break;
                        nRev++;
                        n++;
                        *(float*)(points + n * 0x2c + 0x28) = -1.0f;
                        cp = points + n * 0x2c;
                    }
                }
            }
        }
    }
    // the B-against-A points: into world space by A's matrix, surfaces swapped to A, B
    for (int i = n - nRev; i < n; i++) {
        char* cp = points + i * 0x2c;
        PointToWorld_417(cp, mA);
        short s = *(short*)(cp + 0x20);
        char l = cp[0x22];
        *(short*)(cp + 0x20) = *(short*)(cp + 0x23);
        *(short*)(cp + 0x23) = s;
        cp[0x22] = cp[0x25];
        cp[0x25] = l;
    }
    return n;
}

extern int g_9dd150_4196;                                               // 0x9dd150: records in the sweep list
extern char g_9dd15c_4196;                                              // 0x9dd15c
extern char* gColBufB_9dd144;                                           // 0x9dd144
extern CCamera gCamera;                                                 // 0xbfc448
bool TestLineBox_4189(const CColLineAlias_413* line, const float* box); // 0x411720 (alias: called)
// a hit record in the sweep list (0x10 each): type (1 triangle, 2 sphere, 3 box), the entity (first record
// of an entity only), triangle +8 (negative: back face), sphere +0xa, box +0xc
static bool AddSweepHit_4189(char* list, char& first, CEntity* e, int type, int field, short idx) {
    int n = g_9dd150_4196;
    if (n >= 0x63)
        return false;
    list[n * 0x10] = 0;
    if (!first) {
        *(CEntity**)(list + n * 0x10 + 4) = e;
        first = 1;
    } else
        *(CEntity**)(list + n * 0x10 + 4) = 0;
    n = g_9dd150_4196++;
    *(short*)(list + n * 0x10 + field) = idx;
    list[n * 0x10] = (char)type;
    return true;
}
// the sphere moving from its centre to p against one entity's col model (in model space): spheres,
// triangles (both faces when 0x9dd15c is set and the face is near vertical) and boxes hit are added to the
// sweep list; true when the list is full or something was added
// 0x418950
bool TestSphereEntity_418950(void* sphere_, void* p_, char* ent) {
    const float* sphere = (const float*)sphere_;
    const CVector& p = *(const CVector*)p_;
    CEntity* e = (CEntity*)ent;
    char first = 0;
    if (!(e->m_flags & 1) || gCamera.Func_519690(e))
        return false;
    CMatrix inv;
    inv.m_attached = 0;
    inv.m_ownsAttached = 0;
    Func_5b1b70(e->GetMatrix(), &inv);
    CColLineAlias_413 world(*(const CVector*)sphere, p);
    CVector t1, t2;
    CVector* b = MultiplyMatrixWithVector(&t1, &inv, &world.b);
    CColLineAlias_413 local(*MultiplyMatrixWithVector(&t2, &inv, &world.a), *b);
    CColSphere_4192 sa, sb;
    sa.Set(sphere[3], local.a, 0, 0, 0xff);
    sb.Set(sphere[3], local.b, 0, 0, 0xff);
    CColModel* cm = (CColModel*)(((CEntity*)e)->GetColModel());
    CColData_414* data = ((CColData_414*)((*(char**)&cm->m_pColData)));
    if (!(char*)data)
        return false;
    CColLine_410 box;
    box.Set(*(CVector*)((char*)cm), cm->m_vecMax, 0, 0, 0xff);
    if (!TestSphereSweepBox_413bf0(&sa.center.x, sb.center, (const float*)&box))
        return false;
    char* list = gColBufB_9dd144;
    for (int i = *(short*)(char*)data - 1; i >= 0; i--)
        if (TestSphereSweepSphere_416ad0(&sa.center.x, &sb.center.x, data->field_8 + i * 0x14) && !AddSweepHit_4189(list, first, e, 2, 0xa, (short)i))
            return true;
    char backFaces = g_9dd15c_4196;
    if ((*(char**)&cm->m_pColData))
        ColDataGetTrianglePlanes_4149b0((*(CColData_414**)&cm->m_pColData));
    char* verts = data->field_14;
    char* planes = data->field_1c;
    char* tris = data->field_18;
    if ((*(short*)&data->b[4])) {
        if (!(((char*)data)[7] & 2)) {
            for (int i = (*(short*)&data->b[4]) - 1; i >= 0; i--) {
                char* tri = tris + i * 8;
                char* pl = planes + i * 10;
                if (TestSphereSweepTriangle_4143c0(&sa.center.x, &sb.center.x, tri, pl, verts) && !AddSweepHit_4189(list, first, e, 1, 8, (short)i))
                    return true;
                if (backFaces && fabs((float)(*(short*)(pl + 4) * 0.000244140625)) < 0.05f && TestSphereSweepTriangle_4143c0(&sb.center.x, &sa.center.x, tri, pl, verts) && !AddSweepHit_4189(list, first, e, 1, 8, (short)(-1 - i)))
                    return true;
            }
        } else {
            for (int k = 0; k < ((CColData_414*)(char*)data)->Func_410340(); k++) {
                char* sec = data->field_18 - k * 0x1c;
                CColLine_410 sb2;
                sb2.Set(*(CVector*)(sec - 0x20), *(CVector*)(sec - 0x14), 0, 0, 0xff);
                if (!TestSphereSweepBox_413bf0(&sa.center.x, sb.center, (const float*)&sb2))
                    continue;
                for (int i = *(short*)(sec - 8); i <= *(short*)(sec - 6); i++) {
                    char* tri = tris + i * 8;
                    char* pl = planes + i * 10;
                    if (TestSphereSweepTriangle_4143c0(&sa.center.x, &sb.center.x, tri, pl, verts) && !AddSweepHit_4189(list, first, e, 1, 8, (short)i))
                        return true;
                    if (backFaces && fabs((float)(*(short*)(pl + 4) * 0.000244140625)) < 0.05f && TestSphereSweepTriangle_4143c0(&sb.center.x, &sa.center.x, tri, pl, verts) && !AddSweepHit_4189(list, first, e, 1, 8, (short)(-1 - i)))
                        return true;
                }
            }
        }
    }
    for (int i = (*(short*)&data->b[2]) - 1; i >= 0; i--) {
        float bx[7];
        memcpy(bx, data->field_c + i * 0x1c, sizeof(bx));
        float r = sa.radius;
        bx[0] -= r;
        bx[1] -= r;
        bx[2] -= r;
        bx[3] = r + bx[3];
        bx[4] += r;
        bx[5] = r + bx[5];
        CColLineAlias_413 line(sa.center, sb.center);
        if (TestLineBox_4189(&line, bx) && !AddSweepHit_4189(list, first, e, 3, 0xc, (short)i))
            return true;
    }
    return first != 0;
}

// the sphere against the buildings of sector (x, y) (clamped): entities not scanned yet whose bounding
// sphere it overlaps are tested with 0x418950
// 0x419230
bool TestSphereSectorBuildings_419230(int x, int y, int unused, const float* sphere, void* a, void* b) {
    x = x > 0 ? x : 0;
    if (x >= 119)
        x = 119;
    y = y > 0 ? y : 0;
    if (y >= 119)
        y = 119;
    CPtrNode_4192* n = gSectors[y * 120 + x][0];
    bool hit = false;
    char* v = FindPlayerVehicle_560da0(-1, false);
    bool skipFlagged = v && (v[0x43] & 1);
    for (; n; n = n->next) {
        CEntity* e = ((CEntity*)(n->item));
        if (e->m_ScanCode == gCurrentScanCode_4192)
            continue;
        e->m_ScanCode = gCurrentScanCode_4192;
        if (skipFlagged && ((CEntity*)(char*)e)->Func_5426b0())
            continue;
        if (gIgnoredEntity_c100b0 == (char*)e)
            continue;
        float r = *(float*)((*(char**)&gModelInfos[e->m_modelIndex]->m_pColModel) + 0x24);
        CVector c;
        CColSphere_4192 s;
        s.Set(r, *((CEntity*)(char*)e)->GetBoundCentre(&c), 0, 0, 0xff);
        if ((unsigned char)TestSphereSphere_4107d0(sphere, &s.center.x) && TestSphereEntity_418950(a, b, (char*)e))
            hit = true;
    }
    return hit;
}

extern CPtrNode_4192* gRepeatSectors_4193[16 * 16][3]; // 0xc2c5f0: vehicles, peds, objects
extern int gSkipCount_9e053c;                          // 0x9e053c
extern char* gSkipEntity_9e0540;                       // 0x9e0540
extern int gSkipFrames_914138;                         // 0x914138
extern float g_914120;                                 // 0x914120
bool IsObjectIgnored(char* e);                         // 0x57d140
// the sphere against the vehicles of repeat sector (x, y): the ignored entity's vehicle (one of 4 slots at
// +0x8e8 of type 0 or +0x7c0 of type 9) is skipped for 0x914138 calls; with pos, vehicles too far are skipped
// 0x419350
bool TestSphereSectorVehicles_419350(int x, int y, int unused, const float* sphere, void* a, void* b, const float* pos) {
    bool hit = false;
    for (CPtrNode_4192* n = gRepeatSectors_4193[(y & 0xf) * 16 + (x & 0xf)][0]; n; n = n->next) {
        char* e = n->item;
        if (*(unsigned short*)(e + 0x2c) == gCurrentScanCode_4192)
            continue;
        *(unsigned short*)(e + 0x2c) = gCurrentScanCode_4192;
        if (gIgnoredEntity_c100b0 == e)
            continue;
        if (gIgnoredEntity_c100b0) {
            char** slots = 0;
            if (*(int*)(e + 0x590) == 0)
                slots = (char**)(e + 0x8e8);
            else if (*(int*)(e + 0x590) == 9)
                slots = (char**)(e + 0x7c0);
            if (slots) {
                int i;
                for (i = 0; i < 4; i++)
                    if (slots[i] == gIgnoredEntity_c100b0)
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
            d.x = pos[0] - *(float*)(e + 0x44);
            d.y = pos[1] - *(float*)(e + 0x48);
            d.z = pos[2] - *(float*)(e + 0x4c);
            if (d.MagnitudeSqrInline() >= g_914120)
                continue;
        }
        float r = *(float*)((*(char**)&gModelInfos[*(short*)(e + 0x22)]->m_pColModel) + 0x24);
        CVector c;
        CColSphere_4192 s;
        s.Set(r, *((CEntity*)e)->GetBoundCentre(&c), 0, 0, 0xff);
        if (TestSphereSphere_4107d0(sphere, &s.center.x) && TestSphereEntity_418950(a, b, e))
            hit = true;
    }
    return hit;
}

// the same against the objects of repeat sector (x, y), skipping ignored objects (0x57d140)
// 0x419550
bool TestSphereSectorObjects_419550(int x, int y, int unused, const float* sphere, void* a, void* b) {
    bool hit = false;
    for (CPtrNode_4192* n = gRepeatSectors_4193[(y & 0xf) * 16 + (x & 0xf)][2]; n; n = n->next) {
        CEntity* e = ((CEntity*)(n->item));
        if (e->m_ScanCode == gCurrentScanCode_4192)
            continue;
        e->m_ScanCode = gCurrentScanCode_4192;
        if (IsObjectIgnored((char*)e) || gIgnoredEntity_c100b0 == (char*)e)
            continue;
        float r = *(float*)((*(char**)&gModelInfos[e->m_modelIndex]->m_pColModel) + 0x24);
        CVector c;
        CColSphere_4192 s;
        s.Set(r, *((CEntity*)(char*)e)->GetBoundCentre(&c), 0, 0, 0xff);
        if ((unsigned char)TestSphereSphere_4107d0(sphere, &s.center.x) && TestSphereEntity_418950(a, b, (char*)e))
            hit = true;
    }
    return hit;
}

extern int g_9dd108_4196, g_9dd10c_4196, g_9dd110_4196, g_9dd114_4196; // 0x9dd108, 0x9dd10c, 0x9dd110, 0x9dd114
extern int g_9dd150_4196;                                              // 0x9dd150
extern char g_9dd15c_4196;                                             // 0x9dd15c
extern char g_91411c, gTestBuildings_91411d, g_914117;                 // 0x91411c, 0x91411d, 0x914117
char* FindPlayerPed(int player);                                       // 0x560ee0
CVector* FindPlayerSpeed(int player);                                  // 0x560d60
void ClearScanCodes();                                                 // 0x57c660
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
    CColSphere_4192 s;
    s.Set(sqrt(d.x * d.x + d.y * d.y + d.z * d.z) * 0.5, c, 0, 0, 0xff);
    float t = box[0] / 50.0 + 60.0;
    int x0 = (int)(float)floor(t);
    x0 = x0 > 0 ? x0 : 0;
    t = box[1] / 50.0 + 60.0;
    int y0 = (int)(float)floor(t);
    y0 = y0 > 0 ? y0 : 0;
    t = box[3] / 50.0 + 60.0;
    int x1 = (int)(float)floor(t);
    if (x1 >= 119)
        x1 = 119;
    t = box[4] / 50.0 + 60.0;
    int y1 = (int)(float)floor(t);
    if (y1 >= 119)
        y1 = 119;
    g_9dd10c_4196 = x1;
    g_9dd108_4196 = y1;
    g_9dd110_4196 = y0;
    g_9dd114_4196 = x0;
    if (gCurrentScanCode_4192 < 0xffff)
        gCurrentScanCode_4192++;
    else {
        ClearScanCodes();
        gCurrentScanCode_4192 = 1;
    }
    char testObjects = g_91411c;
    g_9dd150_4196 = 0;
    bool hit = false;
    char testBuildings = gTestBuildings_91411d;
    char testVehicles = g_914117;
    char* saved = gIgnoredEntity_c100b0;
    if (!gIgnoredEntity_c100b0) {
        CPed* ped = (CPed*)(FindPlayerPed(0));
        CTask* task = ((CTaskManager*)((*(char**)&ped->m_intelligence) + 4))->FindActiveTaskByType(0x2bd);
        if (task || (task = ((CTaskManager*)((*(char**)&ped->m_intelligence) + 4))->FindActiveTaskByType(0x2bc)))
            gIgnoredEntity_c100b0 = (char*)((CTaskComplexEnterCar*)task)->Func_65df20();
    }
    CVector v;
    CVector* pv = 0;
    if (FindPlayerVehicle_560da0(0, false)) {
        v = *FindPlayerSpeed(0);
        pv = &v;
    }
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++) {
            if (testBuildings) {
                g_9dd15c_4196 = 1;
                if (TestSphereSectorBuildings_419230(x, y, (intptr_t)box, &s.center.x, (void*)sphere, (void*)p))
                    hit = true;
                g_9dd15c_4196 = 0;
            }
            if (testVehicles && TestSphereSectorVehicles_419350(x, y, (intptr_t)box, &s.center.x, (void*)sphere, (void*)p, (const float*)pv))
                hit = true;
            if (testObjects && TestSphereSectorObjects_419550(x, y, (intptr_t)box, &s.center.x, (void*)sphere, (void*)p))
                hit = true;
        }
    gIgnoredEntity_c100b0 = saved;
    return hit;
}

extern char* gColBufA_9dd140;      // 0x9dd140
extern char* gColBufB_9dd144;      // 0x9dd144
extern float gSweepEpsilon_914118; // 0x914118
extern float g_bfc0a0;             // 0xbfc0a0
// the sphere moving from its centre to p: on a hit, the first fraction (from t0) where it collides is found
// by bisection over the entities collected by 0x419630 (two 1600-byte buffers on the stack)
// 0x4199c0
bool SphereCastVsWorld(const float* sphere, const float* p, float* outT, float t0) {
    CSphereSweepCandidate bufA[100], bufB[100];
    gColBufB_9dd144 = (char*)bufB;
    gColBufA_9dd140 = (char*)bufA;
    bool hit = TestSphereSweepWorld_419630(sphere, p);
    if (hit) {
        CVector dir;
        dir.x = p[0] - sphere[0];
        CColSphere_4192 s = {};
        s.center.x = sphere[0];
        s.center.y = sphere[1];
        int n = g_9dd150_4196;
        s.center.z = sphere[2];
        dir.y = p[1] - sphere[1];
        dir.z = p[2] - sphere[2];
        float lo = t0, hi = 1.0f, range = 1.0f - t0, mid;
        float eps = gSweepEpsilon_914118;
        float r = sphere[3];
        CSphereSweepCandidate* cur = (CSphereSweepCandidate*)gColBufB_9dd144;
        CSphereSweepCandidate* other = (CSphereSweepCandidate*)gColBufA_9dd140;
        do {
            mid = range * 0.5 + lo;
            s.radius = mid * r;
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
        g_bfc0a0 = s.radius;
    }
    return hit;
}

// 0x419b10
void CUnk_40ff50::Func_419b10(int a0) {
    if (a0) {
        field_12 |= 2048;
    } else {
        field_12 &= 63487;
    }
}

// 0x899000 target: ??__Eg_9dd160@@YAXXZ
float g_9dd160 = g_914130 * 10.0; // 0x9dd160

// ---- written by the second bulk pass (address order) ----

void LoadCollisionAt_40ff(CVector pos, int area);    // 0x41b5f0
void LoadIpls_40ff(CVector pos, char noLookAhead);   // 0x405270
void LoadAllRequestedModels_40ff(bool onlyPriority); // 0x40fc00
// collision and IPLs around pos requested, then everything loaded
// 0x40ff50
void LoadSceneCollision_40ff50(CVector* pos) {
    LoadCollisionAt_40ff(*pos, 1);
    LoadIpls_40ff(*pos, 1);
    LoadAllRequestedModels_40ff(false);
}

// 0x4102b0 target: ??D@YA?AUCVector@@ABU0@M@Z
CVector operator*(const CVector& v, float f) {
    CVector r;
    r.x = f * v.x;
    r.y = v.y * f;
    r.z = f * v.z;
    return r;
}

#pragma inline_depth(0)
// emits the out-of-line copy of CVector::operator+= for 0x410350
CVector& EmitVectorAddAssign_410350(CVector& a, const CVector& b) { return a += b; }
#pragma inline_depth()

// out-of-line copy of the inline CVector::operator+= (Vector.h); nothing here makes the compiler emit it
// 0x410350 target: ??YCVector@@QAEAAU0@ABU0@@Z

// the surface triplets (type, piece, light) of the two sides, copied as 3 bytes
// 0x410460
void CColPoint::GetSurfaceA_410460(unsigned char* out) {
    out[0] = surfaceA;
    out[1] = field_21;
    out[2] = field_22;
}

// 0x4104a0
void CColPoint::SetSurfaceB_4104a0(const unsigned char* in) {
    surfaceB = in[0];
    field_24[0] = in[1];
    field_24[1] = in[2];
}

// 0x4104c0
void CColPoint::GetSurfaceB_4104c0(unsigned char* out) {
    out[0] = surfaceB;
    out[1] = field_24[0];
    out[2] = field_24[1];
}

// 0x4105d0 target: ??XCMatrix@@QAEAAV0@ABV0@@Z
CMatrix& CMatrix::operator*=(const CMatrix& m) {
    CMatrix t;
    Func_5b1e10(Func_5b2590(&t, this, (CMatrix*)&m));
    return *this;
}

// 0x4106c0
CVector CCompressedVector::Uncompress() const {
    CVector r;
    r.x = x * 0.0078125;
    r.y = y * 0.0078125;
    r.z = z * 0.0078125;
    return r;
}

// the task manager at +4 (CUnk_6ac4b8_2)
// 0x410760
CTask* CUnk_61bb76::FindTaskByType_410760(int type) { return ((CUnk_6ac4b8_2*)&field_4)->FindTaskByType(type); }

extern CVector gCamSource_bfcdec; // 0xbfcdec
// collision around the camera (area 0) requested and loaded
// 0x410790
void LoadCollisionAroundCamera_410790() {
    LoadCollisionAt_40ff(gCamSource_bfcdec, 0);
    LoadAllRequestedModels_40ff(false);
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
float DistToLine_411380(const CVector* a, const CVector* b, const CVector* p) {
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
bool ProcessVerticalLineTriangle_413180(const float* l, const char* verts, const char* tri_, const char* plane_, char* cp, float* minT, int* stored) {
    const unsigned short* tri = (const unsigned short*)tri_;
    const short* va = (const short*)(verts + tri[0] * 6);
    const short* vb = (const short*)(verts + tri[1] * 6);
    const short* vc = (const short*)(verts + tri[2] * 6);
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
    switch (((const char*)pl)[8]) {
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
    float* f = (float*)cp;
    f[0] = l[0] + (l[4] - l[0]) * t;
    f[1] = (l[5] - l[1]) * t + l[1];
    f[2] = (l[6] - l[2]) * t + l[2];
    f[4] = nx;
    f[5] = ny;
    f[6] = nz;
    cp[0x23] = (char)tri[3];
    cp[0x24] = 0;
    cp[0x25] = tri_[7];
    *(short*)(cp + 0x20) = 0;
    if (stored) {
        float* s = (float*)stored;
        s[0] = ax;
        s[1] = ay;
        s[2] = az;
        s[3] = bx;
        s[4] = by;
        s[5] = bz;
        s[6] = cx;
        s[7] = cy;
        s[8] = cz;
        ((char*)stored)[0x24] = 1;
        s[10] = (float)(unsigned char)tri_[7];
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
bool RemovePedsFromSweepSector_4137f0(int x, int y, const float* pos, const CVector* dir) {
    float r2 = gPedRadius_93f208 * gPedRadius_93f208;
    CPtrNode_4139* n = gRepeatSectors_4139[(y & 0xf) * 16 + (x & 0xf)][1];
    CVector d2 = *dir;
    d2.z = 0.0f;
    bool hit = false;
    d2.Normalise();
    for (; n; n = n->next) {
        CEntity* e = n->item;
        if (e->m_ScanCode == gCurrentScanCode_4139)
            continue;
        e->m_ScanCode = gCurrentScanCode_4139;
        if (!(e->m_flags >> 7 & 1) || gIgnoredEntity_4139 == e || ((CPed*)e)->IsPlayer())
            continue;
        CVector c;
        CVector* bc = ((CPed*)e)->GetBoundCentre(&c);
        float dx = pos[0] - bc->x;
        float dy = pos[1] - bc->y;
        if (!(dx * dx + dy * dy < r2) || !(Func_519e30_4139(e) <= 0.0f))
            continue;
        gTempEntities_9dd118[gNumTempEntities_9dd154] = e;
        e->RegisterReference((void**)&gTempEntities_9dd118[gNumTempEntities_9dd154]);
        hit = true;
        gNumTempEntities_9dd154++;
        char* o = ((CPedIntelligence_4139*)(char*)((CPed*)e)->m_intelligence)->Func_61d390(0);
        if (o) {
            CEntity* e2 = *(CEntity**)(o + 8);
            if (e2 && (e2->m_flags >> 7 & 1)) {
                e2->m_flags &= ~0x80u;
                gTempEntities_9dd118[gNumTempEntities_9dd154] = e2;
                e2->RegisterReference((void**)&gTempEntities_9dd118[gNumTempEntities_9dd154]);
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

// 0x4147c0
void CLinkNode_414800::InsertAfter_4147c0(CLinkNode_414800* n) {
    n->next = next;
    next->prev = n;
    n->prev = this;
    next = n;
}

// 0x414880
void CLinkList_414800::Shutdown_414880() {
    operator delete[](nodes);
    nodes = 0;
}

// 0x4148f0
void CLinkList_414800::Remove_4148f0(CLinkNode_414800* n) {
    n->next->prev = n->prev;
    n->prev->next = n->next;
    freeHead.InsertAfter_4147c0(n);
}

void Func_41c260_4149();                    // 0x41c260
extern CLinkList_414800 gPlanesList_9dd494; // 0x9dd494 (used head; used tail at 0x9dd4a0, its prev +4)
// every col model's triangle planes freed, then the planes list
// 0x414960
void ShutdownCollision_414960() {
    for (CLinkNode_414800* n = gPlanesList_9dd494.usedTail.prev; n != &gPlanesList_9dd494.usedHead; n = n->prev)
        if (n->item)
            ((CColData_414*)n->item)->RemoveTrianglePlanes();
    gPlanesList_9dd494.Shutdown_414880();
    Func_41c260_4149();
}

// the entity's col model against a sphere: spheres, boxes, triangles (with the data's flag 2 only those of
// the boxes hit), true on the first hit. sic: the sphere argument is never used, the test sphere is left
// unset (the original builds the inverse matrix and drops it)
// 0x418ff0
bool TestSphereEntity_418ff0(const float* unused, char* ent) {
    CEntity* e = (CEntity*)ent;
    if (!(e->m_flags & 1) || gCamera.Func_519690(e))
        return false;
    if (!e->m_matrix) {
        e->AllocateMatrix();
        e->m_placement.UpdateMatrix(e->m_matrix);
    }
    {
        CMatrix inv;
        inv.m_attached = 0;
        inv.m_ownsAttached = 0;
        Func_5b1b70(e->m_matrix, &inv);
    }
    float s[5]; // sic: never set
    CColData_414* data = ((CColData_414*)(*(char**)(e->GetColModel() + 0x2c)));
    if (!(char*)data)
        return false;
    for (int i = *(short*)(char*)data - 1; i >= 0; i--)
        if (TestSphereSphere_4107d0(s, (const float*)(data->field_8 + i * 0x14)))
            return true;
    for (int i = (*(short*)&data->b[2]) - 1; i >= 0; i--)
        if (TestSphereBox(s, (const float*)(data->field_c + i * 0x1c)))
            return true;
    if ((char*)data)
        ColDataGetTrianglePlanes_4149b0((CColData_414*)(char*)data);
    char* verts = data->field_14;
    char* tris = data->field_18;
    char* planes = data->field_1c;
    if (!(*(short*)&data->b[4]))
        return false;
    if (!(((char*)data)[7] & 2)) {
        for (int i = (*(short*)&data->b[4]) - 1; i >= 0; i--)
            if (TestSphereTriangle(s, verts, tris + i * 8, planes + i * 10))
                return true;
        return false;
    }
    for (int k = 0; k < ((CColData_414*)(char*)data)->Func_410340(); k++) {
        char* box = data->field_18 - k * 0x1c - 0x20;
        if (!TestSphereBox(s, (const float*)box))
            continue;
        for (int i = *(short*)(box + 0x18); i <= *(short*)(box + 0x1a); i++)
            if (TestSphereTriangle(s, verts, tris + i * 8, planes + i * 10))
                return true;
    }
    return false;
}
