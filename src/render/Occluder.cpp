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

// Boundary: unproven: objmap low confidence (0x73be00-0x73e810). Occluders: COccluder / CActiveOccluder (names as in gta-reversed, by behaviour; see include/Occluder.h). Kept as one object.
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
extern int gScreenH;                                                         // 0xca3db4
bool ToScreenScaled_73bb20(CVector* in, CVector* out, float* sx, float* sy); // 0x73bb20
bool LineCrossesScreen_73bcb0(float px, float py, float dx, float dy);       // 0x73bcb0
__declspec(noinline) bool ToScreen_73bbd0(CVector* in, CVector* out);
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is Android's handlingMgr.h: static const GAME_ACCELERATION_CONST).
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

// the screen point of corner i, or (off screen) of the edge to corner j cut 1.1 in front of the camera
static bool EdgeEnd_73c(int i, int j, CVector* out) {
    if (gCornerOnScreen_cd4290[i]) {
        *out = gCornersScreen_cd9f18[i];
        return true;
    }
    CVector t;
    float zi = MultiplyMatrixWithVector(&t, &gCamera.m_mViewMatrix, &gCorners_cd9ea8[i])->z - 1.1;
    float zj = fabsf(MultiplyMatrixWithVector(&t, &gCamera.m_mViewMatrix, &gCorners_cd9ea8[j])->z - 1.1);
    float f = zj / (fabsf(zi) + zj);
    float g = 1.0f - f;
    CVector p;
    p.x = f * gCorners_cd9ea8[i].x + g * gCorners_cd9ea8[j].x;
    p.y = f * gCorners_cd9ea8[i].y + g * gCorners_cd9ea8[j].y;
    p.z = f * gCorners_cd9ea8[i].z + g * gCorners_cd9ea8[j].z;
    float sx, sy;
    return ToScreenScaled_73bb20(&p, out, &sx, &sy);
}
// adds the screen edge between corners a and b (pointing so the occluder's centre is on its left) to o
// when it crosses the screen; true (the occluder is not usable) when an end can not be projected or the
// edge misses the screen with the screen centre on its outer side; true also when neither corner is on
// screen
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

// 0x73c2d0
bool COccluder::AddEdge(int a, int b, CActiveOccluder* o) {
    if (!gCornerOnScreen_cd4290[a] && !gCornerOnScreen_cd4290[b])
        return true;
    CVector sa, sb;
    if (!EdgeEnd_73c(a, b, &sa) || !EdgeEnd_73c(b, a, &sb))
        return true;
    float m = sa.x <= gOccMinX_cd428c ? sa.x : gOccMinX_cd428c;
    gOccMinX_cd428c = sb.x <= m ? sb.x : m;
    m = gOccMaxX_cd4288 <= sa.x ? sa.x : gOccMaxX_cd4288;
    gOccMaxX_cd4288 = m <= sb.x ? sb.x : m;
    m = sa.y <= gOccMinY_cd4284 ? sa.y : gOccMinY_cd4284;
    gOccMinY_cd4284 = sb.y <= m ? sb.y : m;
    m = gOccMaxY_cd4280 <= sa.y ? sa.y : gOccMaxY_cd4280;
    gOccMaxY_cd4280 = m <= sb.y ? sb.y : m;
    float ox = sa.x, oy = sa.y;
    float dx = sb.x - sa.x, dy = sb.y - sa.y;
    if (dy * (gOccCentreScreen_cd9f08.x - sa.x) - dx * (gOccCentreScreen_cd9f08.y - sa.y) < 0.0) {
        ox = dx + sa.x;
        oy = dy + sa.y;
        dx = -dx;
        dy = -dy;
    }
    COccluderLine* l = &o->lines[o->numLines];
    l->len = sqrtf(dx * dx + dy * dy);
    dx /= l->len;
    dy /= l->len;
    l->ox = ox;
    l->oy = oy;
    l->dx = dx;
    l->dy = dy;
    if (LineCrossesScreen_73bcb0(ox, oy, dx, dy)) {
        o->numLines++;
        return false;
    }
    if (((float)gScreenW * 0.5f - ox) * dy - ((float)gScreenH * 0.5f - oy) * dx < 0.0)
        return true;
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
    if (!(out->z > 1.0f))
        return false;
    float scale = 1.0f / out->z;
    out->x = out->x * scale * gScreenW;
    out->y = scale * gScreenH * out->y;
    return true;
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
        float distance = p.z * n.z + p.x * n.x + p.y * n.y - planeDist[i];
        const CVector& camera = gCamera.m_matrix ? gCamera.m_matrix->pos : *reinterpret_cast<const CVector*>(&gCamera.m_placement);
        float cameraDistance = camera.z * n.z + camera.x * n.x + camera.y * n.y - planeDist[i];
        if (distance * cameraDistance >= 0.0f || fabsf(distance) < radius)
            return false;
    }
    return true;
}
static bool CornerHidden_73d(CActiveOccluder* o, CVector* p) {
    CVector s;
    return ToScreen_73bbd0(p, &s) && o->ScreenPointInside(s.x, s.y, 0.0f) &&
           o->PointBehind(*p, 0.0f);
}
// hidden behind an active occluder: its bounding sphere is, or the corners min, max, (min.x, max.y, max.z)
// and (max.x, min.y, min.z) of its box are (enough for boxes up to 60 x 60 or 30 high), plus
// (min.x, min.y, max.z) and (max.x, min.y, max.z)
// 0x73dda0
bool CEntity::IsOccluded() {
    CVector c, s, p;
    float sx, sy;
    GetBoundCentreNoReturn(&c); // the original calls 0x543d50 here, not GetBoundCentre (0x543cd0)
    if (!gNumActiveOccluders_cd42a0 || !ToScreenScaled_73bb20(&c, &s, &sx, &sy))
        return false;
    if (!(sx < sy))
        sy = sx;
    float r = gModelInfos[m_modelIndex]->m_pColModel->m_boundSphere.m_radius * sy * 0.9f;
    for (int i = 0; i < gNumActiveOccluders_cd42a0; i++) {
        CActiveOccluder* o = &gActiveOccluders_cd8bd8[i];
        CColModel* cm = gModelInfos[m_modelIndex]->m_pColModel;
        if (!(o->dist < s.z - cm->m_boundSphere.m_radius))
            continue;
        if (o->ScreenPointInside(s.x, s.y, r) && o->PointBehind(c, cm->m_boundSphere.m_radius))
            return true;
        if (!o->ScreenPointInside(s.x, s.y, 0.0f))
            continue;
        bool vis = false;
        CVector q;
        if (!m_matrix) {
            AllocateMatrix();
            m_placement.UpdateMatrix(m_matrix);
        }
        MultiplyMatrixWithVector(&p, m_matrix, &cm->m_vecMin);
        if (!CornerHidden_73d(o, &p))
            vis = true;
        cm = gModelInfos[m_modelIndex]->m_pColModel;
        if (!m_matrix) {
            AllocateMatrix();
            m_placement.UpdateMatrix(m_matrix);
        }
        p = *MultiplyMatrixWithVector(&q, m_matrix, &cm->m_vecMax);
        if (vis || !CornerHidden_73d(o, &p))
            vis = true;
        cm = gModelInfos[m_modelIndex]->m_pColModel;
        CVector k1;
        k1.x = cm->m_vecMin.x;
        k1.y = cm->m_vecMax.y;
        k1.z = cm->m_vecMax.z;
        if (!m_matrix) {
            AllocateMatrix();
            m_placement.UpdateMatrix(m_matrix);
        }
        p = *MultiplyMatrixWithVector(&q, m_matrix, &k1);
        if (vis || !CornerHidden_73d(o, &p))
            vis = true;
        cm = gModelInfos[m_modelIndex]->m_pColModel;
        CVector k2;
        k2.x = cm->m_vecMax.x;
        k2.y = cm->m_vecMin.y;
        k2.z = cm->m_vecMin.z;
        if (!m_matrix) {
            AllocateMatrix();
            m_placement.UpdateMatrix(m_matrix);
        }
        p = *MultiplyMatrixWithVector(&q, m_matrix, &k2);
        if (vis || !CornerHidden_73d(o, &p))
            continue;
        cm = gModelInfos[m_modelIndex]->m_pColModel;
        if ((cm->m_vecMax.x - cm->m_vecMin.x <= 60.0 && cm->m_vecMax.y - cm->m_vecMin.y <= 60.0) || cm->m_vecMax.z - cm->m_vecMin.z <= 30.0)
            return true;
        CVector k3;
        k3.x = cm->m_vecMin.x;
        k3.y = cm->m_vecMin.y;
        k3.z = cm->m_vecMax.z;
        p = *MultiplyMatrixWithVector(&q, GetMatrix(), &k3);
        if (!CornerHidden_73d(o, &p))
            vis = true;
        cm = gModelInfos[m_modelIndex]->m_pColModel;
        CVector k4;
        k4.x = cm->m_vecMax.x;
        k4.y = cm->m_vecMin.y;
        k4.z = cm->m_vecMax.z;
        p = *MultiplyMatrixWithVector(&q, GetMatrix(), &k4);
        if (!vis && CornerHidden_73d(o, &p))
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
