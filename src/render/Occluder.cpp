#include "MotionBlur.h"
#include "Placeable.h"
#include "Maths.h"
#include "DataGlobals.h"
#include "Entity.h"
#include "Vector.h"
#include "Matrix.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "Camera.h"
#include "Zone.h"
#include "AEAudioGameState.h"
#include "Occluder.h"
// Ownership inferred from monotone .bss order between surrounding globals.
float gShakeStrength; // 0xcd4240
short gOccluderListHead_94d168 = -1; // 0x94d168

// Boundary: unproven: objmap low confidence (0x73be00-0x73e810). Occluders: COccluder / CActiveOccluder (by behaviour; see include/Occluder.h). Kept as one object.
int gNumOccluders; // 0xcd4578
int gNumInteriorOccluders; // 0xcd42a4
short gNearOccluders_94d16c = -1; // 0x94d16c
short gFarCursor_94d170 = -1; // 0x94d170
short gFarCursorPrev_94d174 = -1; // 0x94d174
COccluder gOccluders_cd4580[1000]; // 0xcd4580
extern int gNumOccluders;                           // 0xcd4578
COccluder gInteriorOccluders_cd42a8[40]; // 0xcd42a8
extern int gNumInteriorOccluders;                   // 0xcd42a4
CActiveOccluder gActiveOccluders_cd8bd8[28]; // 0xcd8bd8
int gNumActiveOccluders_cd42a0; // 0xcd42a0
bool Func_73c210(CActiveOccluder* a, CActiveOccluder* b); // 0x73c210 (a hidden behind b)
char gCornerOnScreen_cd4290[8]; // 0xcd4290
CVector gCorners_cd9ea8[8]; // 0xcd9ea8 the occluder's corners (world)
CVector gCornersScreen_cd9f18[8]; // 0xcd9f18 and on screen
CVector gOccCentreScreen_cd9f08; // 0xcd9f08
float gOccMinX_cd428c; // 0xcd428c
float gOccMaxX_cd4288; // 0xcd4288
float gOccMinY_cd4284; // 0xcd4284
float gOccMaxY_cd4280; // 0xcd4280
CVector MultiplyMatrixVec(const CMatrix& m, const CVector& v); // 0x5b3320
bool ToScreenScaled_73bb20(CVector* in, RwV3d* out, float* sx, float* sy); // 0x73bb20
bool LineCrossesScreen_73bcb0(float px, float py, float dx, float dy);       // 0x73bcb0
__declspec(noinline) bool ToScreen_73bbd0(CVector* in, CVector* out);
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_Occluder = 0.0004f; // 0x94d110
// 0x89cbb0 target: ??__EgGameAccelerationConstX10_Occluder@@YAXXZ
float gGameAccelerationConstX10_Occluder = gGameAccelerationConst_Occluder * 10.0; // 0xcd41b4

// 0x73be00
void Func_73be00() {
    gNumOccluders = 0;
    gNumInteriorOccluders = 0;
    gOccluderListHead_94d168 = -1; // four shorts (every access in the original is 16-bit), 4 bytes apart
    gNearOccluders_94d16c = -1;
    gFarCursor_94d170 = -1;
    gFarCursorPrev_94d174 = -1;
}

static float WrapAngle_73b(float a) {
    while (a < 0.0f)
        a += 360.0;
    while (a > 360.0f)
        a -= 360.0;
    return a;
}

// adds an occlusion volume (needs at least two non-zero sizes)
// 0x73be40
void AddOccluder(float x, float y, float z, float w, float l, float h, float rz, float ry, float rx,
                 int flags, bool interior) {
    int il = (int)fabsf(l), iw = (int)fabsf(w), ih = (int)fabsf(h);
    int zeros = 0;
    if (!il)
        zeros = 1;
    if (!iw)
        zeros++;
    if (!ih)
        zeros++;
    if (zeros > 1)
        return;
    rz = WrapAngle_73b(rz) * (PI / 180.0f);
    ry = WrapAngle_73b(ry) * (PI / 180.0f);
    rx = WrapAngle_73b(rx) * (PI / 180.0f);
    COccluder* o;
    // the store block is written out once per list: the original has two copies (one per branch), 6 casts each
    if (!interior) {
        if (gNumOccluders >= 1000)
            return;
        o = &gOccluders_cd4580[gNumOccluders];
        o->x = (short)(x * 4.0);
        o->y = (short)(y * 4.0);
        o->z = (short)(z * 4.0);
        o->length = (short)(il * 4.0);
        o->width = (short)(iw * 4.0);
        o->height = (short)(ih * 4.0);
        o->rotX = (unsigned char)(int)(rx * 40.743663787841797);
        o->rotY = (unsigned char)(int)(ry * 40.743663787841797);
        o->rotZ = (unsigned char)(int)(rz * 40.743663787841797);
        if (flags)
            o->flagsAndNext |= 0x8000;
        else
            o->flagsAndNext &= 0x7fff;
        o->flagsAndNext ^= (o->flagsAndNext ^ gOccluderListHead_94d168) & 0x7fff;
        gOccluderListHead_94d168 = (short)gNumOccluders;
        gNumOccluders++;
    } else {
        if (gNumInteriorOccluders >= 40)
            return;
        o = &gInteriorOccluders_cd42a8[gNumInteriorOccluders];
        o->x = (short)(x * 4.0);
        o->y = (short)(y * 4.0);
        o->z = (short)(z * 4.0);
        o->length = (short)(il * 4.0);
        o->width = (short)(iw * 4.0);
        o->height = (short)(ih * 4.0);
        o->rotX = (unsigned char)(int)(rx * 40.743663787841797);
        o->rotY = (unsigned char)(int)(ry * 40.743663787841797);
        o->rotZ = (unsigned char)(int)(rz * 40.743663787841797);
        gNumInteriorOccluders++;
    }
}

static inline short NextOccluder_73e(int i) { return (short)(gOccluders_cd4580[i].flagsAndNext << 1) >> 1; }
static inline void SetNextOccluder_73e(int i, unsigned short n) {
    gOccluders_cd4580[i].flagsAndNext ^= (gOccluders_cd4580[i].flagsAndNext ^ n) & 0x7fff;
}
// within 250 of the camera, less half its larger horizontal size
// 0x73c1e0
bool Func_73c1e0(float a0, float a1, float a2, float a3, float a4, float a5, float a6) {
    if ((a4 - a0) * a3 - (a5 - a1) * a2 < a6) {
        return false;
    }
    return true;
}

// 0x73dbd0
bool COccluder::IsNearCamera() {
    float l = length * 0.25f;
    float w = width * 0.25f;
    float r = l > w ? l : w;
    CVector centre(x * 0.25f, y * 0.25f, z * 0.25f);
    CVector* cam = (gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos());
    CVector d(cam->x - centre.x, cam->y - centre.y, cam->z - centre.z);
    float distanceSquared = (d.y * d.y + d.x * d.x) + d.z * d.z;
    return sqrtf(distanceSquared) - r * 0.5 < 250.0;
}

// both ends of every screen line of a lie on the inner side of every line of b (no lines: true when b
// has none either)
// 0x73c210
bool Func_73c210(CActiveOccluder* a, CActiveOccluder* b) {
    if (!a->numLines)
        return b->numLines == 0;
    for (int i = 0; i < a->numLines; i++) {
        COccluderLine* la = &a->lines[i];
        for (int j = 0; j < b->numLines; j++) {
            COccluderLine* lb = &b->lines[j];
            if ((la->ox - lb->ox) * lb->dy - (la->oy - lb->oy) * lb->dx < 0.0f)
                return false;
            float ex = la->dx * la->len + la->ox;
            float ey = la->dy * la->len + la->oy;
            if ((ex - lb->ox) * lb->dy - (ey - lb->oy) * lb->dx < 0.0f)
                return false;
        }
    }
    return true;
}

static inline float OccMin(float a, float b) {
    if (a < b)
        return a;
    return b;
}
static inline float OccMax(float a, float b) {
    if (a > b)
        return a;
    return b;
}
// a point is on the inner side of a line 
static inline bool IsPointInsideLine(float ox, float oy, float dx, float dy, float px, float py, float r) {
    if ((px - ox) * dy - (py - oy) * dx < r)
        return false;
    return true;
}

// adds the screen edge between corners a and b (pointing so the occluder's centre is on its left) to o
// when it crosses the screen; true (the occluder is not usable) when an end can not be projected or the
// edge misses the screen with the screen centre on its outer side; true also when neither corner is on
// screen
// 0x73c2d0
bool COccluder::AddEdge(int a, int b, CActiveOccluder* __restrict o) {
    CVector p1, p2;
    float sx, ox; // reuse the unused Y scale for the line origin to match the stack layout
    float d1, d2, f;
    if (!gCornerOnScreen_cd4290[a] && !gCornerOnScreen_cd4290[b])
        return true;
    // Match MSVC's stack reuse by starting each screen point's scope after
    // the camera-space calculations. Both paths write the whole point.
    if (gCornerOnScreen_cd4290[a])
        goto firstOnScreen;
    d1 = fabsf(MultiplyMatrixVec(gCamera.m_mViewMatrix, gCorners_cd9ea8[a]).z - (double)1.1f);
    d2 = fabsf(MultiplyMatrixVec(gCamera.m_mViewMatrix, gCorners_cd9ea8[b]).z - (double)1.1f);
    {
        RwV3d s1;
        f = d2 / (d1 + d2);
        p1 = gCorners_cd9ea8[a] * f + gCorners_cd9ea8[b] * (1.0f - f);
        if (!ToScreenScaled_73bb20(&p1, &s1, &sx, &ox))
            return true;
        goto secondCorner;
    firstOnScreen:
        s1 = gCornersScreen_cd9f18[a];
    secondCorner:
        if (gCornerOnScreen_cd4290[b])
            goto secondOnScreen;
        d1 = fabsf(MultiplyMatrixVec(gCamera.m_mViewMatrix, gCorners_cd9ea8[a]).z - (double)1.1f);
        d2 = fabsf(MultiplyMatrixVec(gCamera.m_mViewMatrix, gCorners_cd9ea8[b]).z - (double)1.1f);
        f = d2 / (d1 + d2);
        p2 = gCorners_cd9ea8[a] * f + gCorners_cd9ea8[b] * (1.0f - f);
        {
            RwV3d s2;
            if (!ToScreenScaled_73bb20(&p2, &s2, &sx, &ox))
                return true;
            goto projected;
        secondOnScreen:
            s2 = gCornersScreen_cd9f18[b];
        projected:
            gOccMinX_cd428c = OccMin(gOccMinX_cd428c, s1.x);
            gOccMinX_cd428c = OccMin(gOccMinX_cd428c, s2.x);
            gOccMaxX_cd4288 = OccMax(gOccMaxX_cd4288, s1.x);
            gOccMaxX_cd4288 = OccMax(gOccMaxX_cd4288, s2.x);
            gOccMinY_cd4284 = OccMin(gOccMinY_cd4284, s1.y);
            gOccMinY_cd4284 = OccMin(gOccMinY_cd4284, s2.y);
            gOccMaxY_cd4280 = OccMax(gOccMaxY_cd4280, s1.y);
            gOccMaxY_cd4280 = OccMax(gOccMaxY_cd4280, s2.y);
            ox = s1.x;
            float oy = s1.y;
            float dx = s2.x - s1.x;
            float dy = s2.y - s1.y;
            if (!IsPointInsideLine(ox, oy, dx, dy, gOccCentreScreen_cd9f08.x, gOccCentreScreen_cd9f08.y, 0.0f)) {
                ox += dx;
                oy += dy;
                dx = -dx;
                dy = -dy;
            }
            o->lines[o->numLines].len = sqrtf(dx * dx + dy * dy);
            dx /= o->lines[o->numLines].len;
            dy /= o->lines[o->numLines].len;
            o->lines[o->numLines].ox = ox;
            o->lines[o->numLines].oy = oy;
            o->lines[o->numLines].dx = dx;
            o->lines[o->numLines].dy = dy;
            if (!LineCrossesScreen_73bcb0(ox, oy, dx, dy)) {
                if (IsPointInsideLine(ox, oy, dx, dy, gScreenW * 0.5f, gScreenH * 0.5f, 0.0f))
                    return false;
                return true;
            }
        }
    }
    o->numLines++;
    return false;
}

// the occluder as seen from the camera: its silhouette edges on screen and its camera-facing sides; false
// when its centre is not between -150 and 300 in front, an edge can not be used or it covers too little
// of the screen (box: 15% x 10%, flat: 10% x 7%)
// 0x73c800
bool COccluder::MakeActive(CActiveOccluder* o) {
    o->numLines = 0;
    CVector c, a, b, k, t;
    c.x = x * 0.25f;
    c.y = y * 0.25f;
    c.z = z * 0.25f;
    float sx, sy;
    if (!ToScreenScaled_73bb20(&c, &gOccCentreScreen_cd9f08, &sx, &sy))
        return false;
    if (gOccCentreScreen_cd9f08.z < -150.0f || gOccCentreScreen_cd9f08.z > 300.0f)
        return false;
    float l = length * 0.25f, w = width * 0.25f, h = height * 0.25f;
    o->dist = (short)(int)(gOccCentreScreen_cd9f08.z - sqrtf(w * w + l * l + h * h));
    CMatrix rx, ry, rz, m;
    rx.m_attached = 0;
    rx.m_ownsAttached = 0;
    ry.m_attached = 0;
    ry.m_ownsAttached = 0;
    rz.m_attached = 0;
    rz.m_ownsAttached = 0;
    m.m_attached = 0;
    m.m_ownsAttached = 0;
    rx.SetRotateX(rotX * 0.02454369328916073);
    ry.SetRotateY(rotY * 0.02454369328916073);
    rz.SetRotateZ(rotZ * 0.02454369328916073);
    m = ry * rx * rz;
    gOccMinY_cd4284 = gOccMinX_cd428c = 999999.875f;
    gOccMaxY_cd4280 = gOccMaxX_cd4288 = -999999.875f;
    if (l == 0.0f || w == 0.0f || h == 0.0f) {
        CVector u, v;
        if (l == 0.0f) {
            u.x = w * 0.5f;
            u.y = 0.0f;
            u.z = 0.0f;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = h * 0.5f;
        } else if (w == 0.0f) {
            u.x = 0.0f;
            u.y = l * 0.5f;
            u.z = 0.0f;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = h * 0.5f;
        } else {
            u.x = 0.0f;
            u.y = l * 0.5f;
            u.z = 0.0f;
            v.x = w * 0.5f;
            v.y = 0.0f;
            v.z = 0.0f;
        }
        a = *MultiplyMatrixWithVector(&t, &m, &u);
        b = *MultiplyMatrixWithVector(&t, &m, &v);
        gCorners_cd9ea8[0].x = c.x + a.x + b.x;
        gCorners_cd9ea8[0].y = c.y + a.y + b.y;
        gCorners_cd9ea8[0].z = c.z + a.z + b.z;
        gCorners_cd9ea8[1].x = c.x - a.x + b.x;
        gCorners_cd9ea8[1].y = c.y - a.y + b.y;
        gCorners_cd9ea8[1].z = c.z - a.z + b.z;
        gCorners_cd9ea8[2].x = c.x - a.x - b.x;
        gCorners_cd9ea8[2].y = c.y - a.y - b.y;
        gCorners_cd9ea8[2].z = c.z - a.z - b.z;
        gCorners_cd9ea8[3].x = c.x + a.x - b.x;
        gCorners_cd9ea8[3].y = c.y + a.y - b.y;
        gCorners_cd9ea8[3].z = c.z + a.z - b.z;
        for (int i = 0; i < 4; i++) {
            CVector p = gCorners_cd9ea8[i];
            gCornerOnScreen_cd4290[i] = ToScreenScaled_73bb20(&p, &gCornersScreen_cd9f18[i], &sx, &sy);
        }
        if (AddEdge(0, 1, o) || AddEdge(1, 2, o) || AddEdge(2, 3, o) || AddEdge(3, 0, o))
            return false;
        if (!((float)gScreenW * 0.1f <= gOccMaxX_cd4288 - gOccMinX_cd428c) ||
            !((float)gScreenH * 0.07f <= gOccMaxY_cd4280 - gOccMinY_cd4284))
            return false;
        CVector n;
        n = CrossProduct(a, b);
        n.Normalise();
        o->normals[0] = n;
        o->numPlanes = 1;
        o->planeDist[0] = n.z * c.z + n.y * c.y + n.x * c.x;
        return true;
    }
    CVector u, v, q;
    u.x = 0.0f;
    u.y = l * 0.5f;
    u.z = 0.0f;
    v.x = w * 0.5f;
    v.y = 0.0f;
    v.z = 0.0f;
    q.x = 0.0f;
    q.y = 0.0f;
    q.z = h * 0.5f;
    a = *MultiplyMatrixWithVector(&t, &m, &u);
    b = *MultiplyMatrixWithVector(&t, &m, &v);
    k = *MultiplyMatrixWithVector(&t, &m, &q);
    CVector side[6];
    side[0] = a;
    side[1].x = -a.x;
    side[1].y = -a.y;
    side[1].z = -a.z;
    side[2] = b;
    side[3].x = -b.x;
    side[3].y = -b.y;
    side[3].z = -b.z;
    side[4] = k;
    side[5].x = -k.x;
    side[5].y = -k.y;
    side[5].z = -k.z;
    CVector* cam = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    bool f[6];
    for (int i = 0; i < 6; i++)
        f[i] = (c.z + side[i].z - cam->z) * side[i].z + (c.y + side[i].y - cam->y) * side[i].y +
                   (c.x + side[i].x - cam->x) * side[i].x <
               0.0f;
    for (int i = 0; i < 8; i++) {
        float sa = i & 1 ? -1.0f : 1.0f, sb = i & 2 ? -1.0f : 1.0f, sk = i & 4 ? -1.0f : 1.0f;
        gCorners_cd9ea8[i].x = c.x + sa * a.x + sb * b.x + sk * k.x;
        gCorners_cd9ea8[i].y = c.y + sa * a.y + sb * b.y + sk * k.y;
        gCorners_cd9ea8[i].z = c.z + sa * a.z + sb * b.z + sk * k.z;
    }
    for (int i = 0; i < 8; i++) {
        CVector p = gCorners_cd9ea8[i];
        gCornerOnScreen_cd4290[i] = ToScreenScaled_73bb20(&p, &gCornersScreen_cd9f18[i], &sx, &sy);
    }
    // the silhouette: edges between a side facing the camera and one facing away
    // the original unrolls this loop: twelve AddEdge call sites, in this order (f[a] != f[b] -> AddEdge(c, d))
    if (f[2] != f[0] && AddEdge(0, 4, o))
        return false;
    if (f[3] != f[0] && AddEdge(2, 6, o))
        return false;
    if (f[4] != f[0] && AddEdge(0, 2, o))
        return false;
    if (f[5] != f[0] && AddEdge(4, 6, o))
        return false;
    if (f[2] != f[1] && AddEdge(1, 5, o))
        return false;
    if (f[3] != f[1] && AddEdge(3, 7, o))
        return false;
    if (f[4] != f[1] && AddEdge(1, 3, o))
        return false;
    if (f[5] != f[1] && AddEdge(5, 7, o))
        return false;
    if (f[4] != f[2] && AddEdge(0, 1, o))
        return false;
    if (f[4] != f[3] && AddEdge(2, 3, o))
        return false;
    if (f[5] != f[3] && AddEdge(6, 7, o))
        return false;
    if (f[5] != f[2] && AddEdge(4, 5, o))
        return false;
    if (!((float)gScreenW * 0.15f <= gOccMaxX_cd4288 - gOccMinX_cd428c) ||
        !((float)gScreenH * 0.1f <= gOccMaxY_cd4280 - gOccMinY_cd4284))
        return false;
    o->numPlanes = 0;
    for (int i = 0; i < 6; i++) {
        if (!f[i])
            continue;
        CVector n = side[i];
        CVector p;
        p.x = n.x + c.x;
        p.y = n.y + c.y;
        p.z = n.z + c.z;
        n.Normalise();
        o->normals[o->numPlanes] = n;
        o->planeDist[o->numPlanes] = n.z * p.z + n.y * p.y + n.x * p.x;
        o->numPlanes++;
    }
    return true;
}

// 0x73bbd0
bool ToScreen_73bbd0(CVector* in, CVector* out) {
    CVector view;
    *out = *MultiplyMatrixWithVector(&view, &gCamera.m_mViewMatrix, in);
    if (out->z > 1.0f) {
        float scale = 1.0f / out->z;
        out->x *= scale * gScreenW;
        out->y *= scale * gScreenH;
        return true;
    }
    return false;
}

// 0x73c7a0
bool CActiveOccluder::ScreenPointInside(float x, float y, float radius) {
    for (int i = 0; i < numLines; ++i) {
        const COccluderLine& line = lines[i];
        if ((x - line.ox) * line.dy - (y - line.oy) * line.dx < radius)
            return false;
    }
    return true;
}

// 0x73dcc0
bool CActiveOccluder::PointBehind(CVector p, float radius) {
    for (int i = 0; i < numPlanes; ++i) {
        const CVector& n = normals[i];
        float dot = ((p.x * n.x + p.y * n.y) + p.z * n.z);
        float distance = dot - planeDist[i];
        const CVector& camera = gCamera.m_matrix ? gCamera.m_matrix->pos : *reinterpret_cast<const CVector*>(&gCamera.m_placement);
        float dotc = camera.x * n.x + camera.y * n.y + camera.z * n.z;
        float cameraDistance = dotc - planeDist[i];
        if (distance * cameraDistance >= 0.0f || fabsf(distance) < radius)
            return false;
    }
    return true;
}

static inline CColModel* OcclusionBounds(int modelIndex) {
    return gModelInfos[modelIndex]->m_pColModel;
}

// hidden behind an active occluder: its bounding sphere is, or the corners min, max, (min.x, max.y, max.z)
// and (max.x, min.y, min.z) of its box are (enough for boxes up to 60 x 60 or 30 high), plus
// (min.x, min.y, max.z) and (max.x, min.y, max.z)
// 0x73dda0
bool CEntity::IsOccluded() {
    CVector c, s;
    // The loop reuses the projection outputs' stack slots.
    float scale;
    {
        float sx, sy;
        GetBoundCentreNoReturn(&c); // the original calls 0x543d50 here, not GetBoundCentre (0x543cd0)
        if (!gNumActiveOccluders_cd42a0 || !ToScreenScaled_73bb20(&c, &s, &sx, &sy))
            return false;
        scale = sx > sy ? sx : sy;
    }
    float r = gModelInfos[m_modelIndex]->m_pColModel->m_boundSphere.m_radius * scale * (double)0.9f;
    for (int i = 0; i < gNumActiveOccluders_cd42a0; i++) {
        CActiveOccluder* o = &gActiveOccluders_cd8bd8[i];
        CBaseModelInfo* model = gModelInfos[m_modelIndex];
        // Keep the collision model through the sphere tests, then reload the box from the model.
        CColModel* cm = gModelInfos[m_modelIndex]->m_pColModel;
        if (!(s.z - cm->m_boundSphere.m_radius > o->dist))
            continue;
        if (o->ScreenPointInside(s.x, s.y, r) && o->PointBehind(c, cm->m_boundSphere.m_radius))
            return true;
        if (!o->ScreenPointInside(s.x, s.y, 0.0f))
            continue;

        bool vis = false;
        CVector p, screen;
        cm = model->m_pColModel;
        if (!m_matrix) {
            AllocateMatrix();
            m_placement.UpdateMatrix(m_matrix);
        }
        MultiplyMatrixWithVector(&p, m_matrix, &cm->m_vecMin);
        if (!ToScreen_73bbd0(&p, &screen) ||
            !o->ScreenPointInside(screen.x, screen.y, 0.0f) || !o->PointBehind(p, 0.0f))
            vis = true;

        cm = gModelInfos[m_modelIndex]->m_pColModel;
        if (!m_matrix) {
            AllocateMatrix();
            m_placement.UpdateMatrix(m_matrix);
        }
        // GetMatrixRef keeps the matrix and output arguments in the original registers.
        CVector q0;
        p = *MultiplyMatrixWithVector(&q0, &GetMatrixRef(), &cm->m_vecMax);
        if (vis || !ToScreen_73bbd0(&p, &screen) ||
            !o->ScreenPointInside(screen.x, screen.y, 0.0f) || !o->PointBehind(p, 0.0f))
            vis = true;

        cm = gModelInfos[m_modelIndex]->m_pColModel;
        CVector k1(cm->m_vecMin.x, cm->m_vecMax.y, cm->m_vecMax.z);
        if (!m_matrix) {
            AllocateMatrix();
            m_placement.UpdateMatrix(m_matrix);
        }
        CVector q1;
        p = *MultiplyMatrixWithVector(&q1, &GetMatrixRef(), &k1);
        // The redundant assignment keeps BL live and matches the original jump target.
        if (vis)
            vis = true;
        else if (!ToScreen_73bbd0(&p, &screen) ||
            !o->ScreenPointInside(screen.x, screen.y, 0.0f) || !o->PointBehind(p, 0.0f))
            vis = true;

        cm = gModelInfos[m_modelIndex]->m_pColModel;
        CVector k2(cm->m_vecMax.x, cm->m_vecMin.y, cm->m_vecMin.z);
        if (!m_matrix) {
            AllocateMatrix();
            m_placement.UpdateMatrix(m_matrix);
        }
        CVector q2;
        p = *MultiplyMatrixWithVector(&q2, &GetMatrixRef(), &k2);
        if (vis || !ToScreen_73bbd0(&p, &screen) ||
            !o->ScreenPointInside(screen.x, screen.y, 0.0f) || !o->PointBehind(p, 0.0f))
            continue;

        if (!((OcclusionBounds(m_modelIndex)->m_vecMax.x - OcclusionBounds(m_modelIndex)->m_vecMin.x > 60.0 ||
               OcclusionBounds(m_modelIndex)->m_vecMax.y - OcclusionBounds(m_modelIndex)->m_vecMin.y > 60.0) &&
              OcclusionBounds(m_modelIndex)->m_vecMax.z - OcclusionBounds(m_modelIndex)->m_vecMin.z > 30.0))
            return true;

        cm = gModelInfos[m_modelIndex]->m_pColModel;
        CVector k3(cm->m_vecMin.x, cm->m_vecMin.y, cm->m_vecMax.z);
        CVector q3;
        p = *MultiplyMatrixWithVector(&q3, GetMatrix(), &k3);
        if (!ToScreen_73bbd0(&p, &screen) ||
            !o->ScreenPointInside(screen.x, screen.y, 0.0f) || !o->PointBehind(p, 0.0f))
            vis = true;

        cm = gModelInfos[m_modelIndex]->m_pColModel;
        CVector k4(cm->m_vecMax.x, cm->m_vecMin.y, cm->m_vecMax.z);
        CVector q4;
        p = *MultiplyMatrixWithVector(&q4, GetMatrix(), &k4);
        if (!vis && ToScreen_73bbd0(&p, &screen) &&
            o->ScreenPointInside(screen.x, screen.y, 0.0f) && o->PointBehind(p, 0.0f))
            return true;
    }
    return false;
}

// a sphere (centre p, radius r) hidden behind one of the active occluders nearer than it
// 0x73e3d0
bool Func_73e3d0(CVector p, float r) {
    if (!gNumActiveOccluders_cd42a0)
        return false;
    CVector in = p, out;
    float sx, sy;
    if (!ToScreenScaled_73bb20(&in, &out, &sx, &sy))
        return false;
    if (sy < sx)
        sy = sx;
    float screenR = r * sy;
    double nearZ = out.z - r;
    for (int i = 0; i < gNumActiveOccluders_cd42a0; i++) {
        CActiveOccluder* o = &gActiveOccluders_cd8bd8[i];
        if ((double)o->dist < nearZ && o->ScreenPointInside(out.x, out.y, screenR) && o->PointBehind(p, r))
            return true;
    }
    return false;
}

// per frame: moves up to 16 far occluders near the camera to the near list, makes the near ones that
// are no longer near far again, turns near (or, in interiors, all interior) occluders into active ones,
// then drops active occluders hidden behind a closer one
// 0x73e4f0
void UpdateOccluders() {
    int n = 0;
    gNumActiveOccluders_cd42a0 = 0;
    if (gCurrArea) {
        for (int i = 0; i < gNumInteriorOccluders; i++)
            if (n < 28 && gInteriorOccluders_cd42a8[i].MakeActive(&gActiveOccluders_cd8bd8[n]))
                n = ++gNumActiveOccluders_cd42a0;
            else
                n = gNumActiveOccluders_cd42a0;
    } else {
        if (gFarCursor_94d170 == -1) {
            gFarCursorPrev_94d174 = -1;
            gFarCursor_94d170 = gOccluderListHead_94d168;
        }
        for (int k = 0; k < 16 && gFarCursor_94d170 != -1; k++) {
            short c = gFarCursor_94d170;
            if (gOccluders_cd4580[c].IsNearCamera()) {
                if (gFarCursorPrev_94d174 == -1)
                    gOccluderListHead_94d168 = NextOccluder_73e(c);
                else
                    SetNextOccluder_73e(gFarCursorPrev_94d174, gOccluders_cd4580[c].flagsAndNext);
                gFarCursor_94d170 = NextOccluder_73e(c);
                SetNextOccluder_73e(c, gNearOccluders_94d16c);
                gNearOccluders_94d16c = c;
            } else {
                gFarCursorPrev_94d174 = c;
                gFarCursor_94d170 = NextOccluder_73e(c);
            }
        }
        short prev = -1;
        for (short c = gNearOccluders_94d16c; c != -1;) {
            if (n < 28 && gOccluders_cd4580[c].MakeActive(&gActiveOccluders_cd8bd8[n]))
                n = ++gNumActiveOccluders_cd42a0;
            else
                n = gNumActiveOccluders_cd42a0;
            if (!gOccluders_cd4580[c].IsNearCamera()) {
                if (prev == -1)
                    gNearOccluders_94d16c = NextOccluder_73e(c);
                else
                    SetNextOccluder_73e(prev, gOccluders_cd4580[c].flagsAndNext);
                short next = NextOccluder_73e(c);
                SetNextOccluder_73e(c, gOccluderListHead_94d168);
                gOccluderListHead_94d168 = c;
                c = next;
            } else {
                prev = c;
                c = NextOccluder_73e(c);
            }
        }
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            CActiveOccluder* a = &gActiveOccluders_cd8bd8[i];
            if (i != j && gActiveOccluders_cd8bd8[j].dist < a->dist && Func_73c210(a, &gActiveOccluders_cd8bd8[j])) {
                if (i < n - 1)
                    memcpy(a, a + 1, (n - 1 - i) * sizeof(CActiveOccluder));
                i--;
                n--;
                gNumActiveOccluders_cd42a0 = n;
                j = n;
            }
        }
}
