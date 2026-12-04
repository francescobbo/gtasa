#include "Placeable.h"
#include "Fire.h"
#include "AudioEngine.h"
#include "Vector.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include "Matrix.h"
#include "StaticObjects.h"
#include "Object.h"
#include "BaseModelInfo.h"
#include "PtrList.h"
#include "Im3DVertex.h"
#include "SurfaceInfos.h"
#include "ObjectPoolSlot.h"
#include "Sphere.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "RwGlobals.h"

// Unit 0x738350-0x73b280 (split from platform/unit_70a21d.cpp; start: medium objmap boundary): lights.
extern char gPointLights_cd21e0[][0x70]; // 0xcd21e0 (to 0xcd3590)
extern float gLightCentres_cd20c8[10];   // 0xcd20c8
extern float gLc_94d078;                 // 0x94d078
extern float gLc_94d07c;                 // 0x94d07c
extern float gLc_94d080;                 // 0x94d080
extern float gLc_94d084;                 // 0x94d084
extern float gLc_94d088;                 // 0x94d088
extern float gLc_94d08c;                 // 0x94d08c
extern float gLc_94d090;                 // 0x94d090
extern float gLc_94d094;                 // 0x94d094
extern float gLc_94d098;                 // 0x94d098
extern float gLc_94d09c;                 // 0x94d09c
extern float gLc_94d0a0;                 // 0x94d0a0
extern float gLc_94d0a4;                 // 0x94d0a4
extern float gLc_94d0a8;                 // 0x94d0a8
extern float gLc_94d0ac;                 // 0x94d0ac
extern float gLc_94d0b0;                 // 0x94d0b0
extern float gLc_94d0b4;                 // 0x94d0b4
extern float gLc_94d0b8;                 // 0x94d0b8
extern float gLc_94d0bc;                 // 0x94d0bc
extern float gLc_94d0c0;                 // 0x94d0c0
extern float gLc_94d0c4;                 // 0x94d0c4
extern float gLc_94d0c8;                 // 0x94d0c8
extern float gLc_94d0cc;                 // 0x94d0cc
extern float gLc_94d0d0;                 // 0x94d0d0
extern float gLc_94d0d4;                 // 0x94d0d4
extern float gLc_94d0d8;                 // 0x94d0d8
extern float gLc_94d0dc;                 // 0x94d0dc
extern float gLc_94d0e0;                 // 0x94d0e0
extern float gLc_94d0e4;                 // 0x94d0e4
extern float gLc_94d0e8;                 // 0x94d0e8
extern float gLc_94d0ec;                 // 0x94d0ec
// light records cleared; the averages of the three corner points of five light shapes
// 0x738350
void InitLights() {
    for (int i = 0; i < (0xcd3595 - 0xcd21e5) / 0x70; i++)
        gPointLights_cd21e0[i][5] = 0;
    float k = 3.0f;
    gLightCentres_cd20c8[0] = (gLc_94d080 + gLc_94d078 + gLc_94d088) / k;
    gLightCentres_cd20c8[1] = (gLc_94d084 + gLc_94d07c + gLc_94d08c) / k;
    gLightCentres_cd20c8[2] = (gLc_94d090 + gLc_94d098 + gLc_94d0a0) / k;
    gLightCentres_cd20c8[3] = (gLc_94d094 + gLc_94d09c + gLc_94d0a4) / k;
    gLightCentres_cd20c8[4] = (gLc_94d0a8 + gLc_94d0b0 + gLc_94d0b8) / k;
    gLightCentres_cd20c8[5] = (gLc_94d0ac + gLc_94d0b4 + gLc_94d0bc) / k;
    gLightCentres_cd20c8[6] = (gLc_94d0c0 + gLc_94d0c8 + gLc_94d0d0) / k;
    gLightCentres_cd20c8[7] = (gLc_94d0c4 + gLc_94d0cc + gLc_94d0d4) / k;
    gLightCentres_cd20c8[8] = (gLc_94d0d8 + gLc_94d0e0 + gLc_94d0e8) / k;
    gLightCentres_cd20c8[9] = (gLc_94d0dc + gLc_94d0e4 + gLc_94d0ec) / k;
}
extern char gPieces_cd2178[45][0x70];                                        // 0xcd2178 (byte view of g_cd2178 below: matrix +0, velocity
                                                                             // +0x48, spin +0x54, start time +0x60, ground z +0x64, active +0x6d, flag +0x6f)
extern unsigned gTimeMs;                                                     // 0xc0fd74
extern float gTimeStep;                                                      // 0xc0fd50
CVector* CrossProduct_738(CVector* out, const CVector* a, const CVector* b); // 0x5b3220
extern CAudioEngine gAudio;                                                  // 0x93c998
struct CFx_738 {
    void Func_4a6020(CVector* pos, unsigned* color, float size, int a); // 0x4a6020
};
extern CFx_738 gFx; // 0xb125e0
#define PF_738(p, o) (*(float*)((p) + (o)))
// one piece: moved (gravity; slowed when +0x6f), the rows spun; on reaching the ground a sound and,
// unless slowed, four small particles
// 0x738470
void CStatic_738330::Update() {
    if (gTimeMs < startTime)
        return;
    CMatrix& m = *(CMatrix*)this;
    if (slow) {
        m.pos.x = m.pos.x + speed[0] * gTimeStep * 0.35;
        m.pos.y = speed[1] * gTimeStep * 0.35 + m.pos.y;
        m.pos.z = speed[2] * gTimeStep * 0.35 + m.pos.z;
        speed[2] = speed[2] - gTimeStep * 0.01;
    } else {
        m.pos.x = speed[0] * gTimeStep + m.pos.x;
        m.pos.y = speed[1] * gTimeStep + m.pos.y;
        m.pos.z = speed[2] * gTimeStep + m.pos.z;
        speed[2] = speed[2] - gTimeStep * 0.02;
    }
    CVector* s = (CVector*)spin;
    CVector t;
    CVector d = *CrossProduct_738(&t, s, &m.right);
    m.right.x = m.right.x + d.x;
    m.right.y = m.right.y + d.y;
    m.right.z = m.right.z + d.z;
    d = *CrossProduct_738(&t, s, &m.up);
    m.up.x = m.up.x + d.x;
    m.up.y = d.y + m.up.y;
    m.up.z = m.up.z + d.z;
    d = *CrossProduct_738(&t, s, &m.at);
    m.at.x = d.x + m.at.x;
    m.at.y = m.at.y + d.y;
    m.at.z = m.at.z + d.z;
    if (m.pos.z < groundZ) {
        CVector at;
        at.x = m.pos.x;
        at.y = m.pos.y;
        at.z = groundZ;
        active = 0;
        gAudio.ReportGlassCollisionEvent(0x7f, &at);
        if (!slow) {
            unsigned color = 0x20ffffff;
            for (int k = 0; k < 4; k++) {
                float size = (float)(rand() / 32767.0 * 0.04 + 0.02);
                gFx.Func_4a6020(&at, &color, size, 1);
            }
        }
    }
}

extern CStatic_738330 g_cd2178[45]; // 0xcd2178
// a free piece (none: 0)
// 0x738710
CStatic_738330* Func_738710() {
    for (int i = 0; i < 45; i++)
        if (!g_cd2178[i].active)
            return &g_cd2178[i];
    return 0;
}

extern void* gList_cd20f0[31]; // 0xcd20f0
extern unsigned gCount_cd2170; // 0xcd2170
// appends to the list (at most 31)
// 0x738740
void Func_738740(void* e) {
    if (gCount_cd2170 < 31)
        gList_cd20f0[gCount_cd2170++] = e;
}

extern CVector gCamFront_738; // 0xbfcdcc
// alpha from the camera direction reflected about the normal n: (r.x + r.y - r.z) * 0.57, to the 6th power
// 0x738760
unsigned char Func_738760(const CVector* n) {
    CVector c = gCamFront_738;
    float d = c.y * n->y + c.x * n->x + c.z * n->z;
    d = d + d;
    CVector r;
    r.x = c.x - n->x * d;
    r.y = c.y - n->y * d;
    r.z = c.z - d * n->z;
    float v = r.y * 0.57 + r.x * 0.57 - 0.57 * r.z;
    return (unsigned char)(int)(v * v * v * v * v * v * 235.0 + 20.0);
}

// an object hit hard enough (over 50) plays its break sound once (+0x140 bit 4)
// 0x738a10
void Func_738a10(CObject* o, float impulse) {
    if ((o->m_flags & 1) && impulse > 50.0 && !(o->m_objectFlags & 0x10)) {
        CVector* pos = o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
        gAudio.ReportGlassCollisionEvent(0x7b, pos);
        o->m_objectFlags |= 0x10;
    }
}

extern CBaseModelInfo* gModelInfos_738[]; // 0xb12818
extern unsigned short gScanCode;          // 0xc100c0
// the nearest object (of the two model kinds 4 and 5) of the list closer than *dist; each entity once per scan
// 0x738a60
void Func_738a60(CPtrList* list, float* dist, CEntity** out, CVector pos) {
    for (CPtrNode* node = list->head; node;) {
        CEntity* e = (CEntity*)node->item;
        node = node->next;
        if ((e->m_typeStatus & 7) != 4)
            continue;
        char* mi = (char*)gModelInfos_738[e->m_modelIndex]->AsAtomicModelInfoPtr();
        if (!mi)
            continue;
        unsigned short kind = *(unsigned short*)(mi + 0x12) & 0x7800;
        if (kind != 0x2000 && kind != 0x2800)
            continue;
        if (e->m_ScanCode == gScanCode)
            continue;
        e->m_ScanCode = gScanCode;
        CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        float dx = pos.x - p->x, dy = pos.y - p->y, dz = pos.z - p->z;
        float d = sqrt(dy * dy + dx * dx + dz * dz);
        if (d < *dist) {
            *dist = d;
            *out = e;
        }
    }
}

// moves and spins the active pieces (gravity; flag 0x6f: slowed); on reaching the ground: a sound and,
// without the flag, four small particles
// 0x738ba0
void UpdatePieces_738ba0() {
    for (int i = 0; i < 45; i++) {
        char* p = gPieces_cd2178[i];
        if (!p[0x6d] || gTimeMs < *(unsigned*)(p + 0x60))
            continue;
        float ts = gTimeStep;
        if (p[0x6f]) {
            PF_738(p, 0x30) = ts * PF_738(p, 0x48) * 0.35 + PF_738(p, 0x30);
            PF_738(p, 0x34) = PF_738(p, 0x4c) * ts * 0.35 + PF_738(p, 0x34);
            PF_738(p, 0x38) = PF_738(p, 0x38) + PF_738(p, 0x50) * ts * 0.35;
            PF_738(p, 0x50) = PF_738(p, 0x50) - ts * 0.01;
        } else {
            PF_738(p, 0x30) = ts * PF_738(p, 0x48) + PF_738(p, 0x30);
            PF_738(p, 0x34) = PF_738(p, 0x4c) * ts + PF_738(p, 0x34);
            PF_738(p, 0x38) = PF_738(p, 0x50) * ts + PF_738(p, 0x38);
            PF_738(p, 0x50) = PF_738(p, 0x50) - ts * 0.02;
        }
        CVector* spin = (CVector*)(p + 0x54);
        for (int r = 0; r < 3; r++) {
            CVector* row = (CVector*)(p + r * 0x10);
            CVector t;
            CVector d = *CrossProduct_738(&t, spin, row);
            row->x = row->x + d.x;
            row->y = d.y + row->y;
            row->z = row->z + d.z;
        }
        if (PF_738(p, 0x38) < PF_738(p, 0x64)) {
            CVector at;
            at.x = PF_738(p, 0x30);
            at.y = PF_738(p, 0x34);
            at.z = PF_738(p, 0x64);
            p[0x6d] = 0;
            gAudio.ReportGlassCollisionEvent(0x7f, &at);
            if (!p[0x6f]) {
                unsigned color = 0x20ffffff;
                for (int k = 0; k < 4; k++) {
                    float size = (float)(rand() / 32767.0);
                    size = (float)(size * 0.04 + 0.02);
                    gFx.Func_4a6020(&at, &color, size, 1);
                }
            }
        }
    }
}

void SetWorkDir(const char* dir);                                        // 0x548760
FILE* FileOpen(const char* name, const char* mode);                      // 0x5488a0
char* LoadLine(FILE* f);                                                 // 0x547000
int FileClose(FILE* f);                                                  // 0x548970
extern char gGridRefNames_cd3530[][0x20];                                // 0xcd3530
extern CMatrix* gCamMatrix_738;                                          // 0xbfc45c
extern CVector gCamPos_738;                                              // 0xbfc44c
extern CIm3DVertex gTempVerts_738[];                                     // 0xcef2a8
extern short gTempIndices_738[];                                         // 0xced2a8
extern float gLightShapes_94d078[5][6];                                  // 0x94d078 three 2d corners per shape
extern float gLightCentres_cd20c8[10];                                   // 0xcd20c8
extern int gNumVerts_cd20c0;                                             // 0xcd20c0
extern int gNumIndices_cd20c4;                                           // 0xcd20c4
extern int gNumVerts_cd20b8;                                             // 0xcd20b8
extern int gNumIndices_cd20bc;                                           // 0xcd20bc
void Func_738840();                                                      // 0x738840
void Func_7388d0();                                                      // 0x7388d0
unsigned char Func_738760(const CVector* n);                             // 0x738760
CVector* MultiplyMatrixWithVector(CVector* out, CMatrix* m, CVector* v); // 0x5b3320 rotation plus translation
// the piece's triangle into the first batch (alpha from the view angle, fading in over 500 ms); with
// +0x6e also into the second batch (alpha falling off from 30 to 40 away), uvs from the shape and size
// 0x738e50
void CStatic_738330::Render() {
    CMatrix& m = *(CMatrix*)this;
    CVector pos = m.pos;
    CVector* cam = gCamMatrix_738 ? &gCamMatrix_738->pos : &gCamPos_738;
    float dx = cam->x - pos.x, dy = cam->y - pos.y, dz = cam->z - pos.z;
    float dist = sqrt(dx * dx + dy * dy + dz * dz);
    CVector n = m.up;
    n.Normalise();
    unsigned char a = Func_738760(&n);
    int t = gTimeMs - startTime;
    if (t >= 0 && t > 500)
        t = 500;
    else
        t = t < 0 ? 0 : t;
    unsigned char alpha = (unsigned char)(int)((float)(t / 500.0) * a);
    if (gNumIndices_cd20c4 > 0x7f8 || gNumVerts_cd20c0 > 0x3fb)
        Func_738840();
    if (slow && alpha < 0x40)
        alpha = 0x40;
    unsigned color = ((alpha << 8 | alpha) << 8 | alpha) << 8 | alpha;
    CIm3DVertex* v = &gTempVerts_738[gNumVerts_cd20c0];
    v[0].color = color;
    v[1].color = color;
    v[2].color = color;
    v[0].u = 0.5f;
    v[0].v = 0.5f;
    v[1].u = 0.5f;
    v[1].v = 0.6f;
    v[2].u = 0.6f;
    v[2].v = 0.6f;
    CVector c, r, corner[3];
    for (int k = 0; k < 3; k++) {
        c.x = gLightShapes_94d078[shape][k * 2] - gLightCentres_cd20c8[shape * 2];
        c.y = 0.0f;
        c.z = gLightShapes_94d078[shape][k * 2 + 1] - gLightCentres_cd20c8[shape * 2 + 1];
        corner[k] = *MultiplyMatrixWithVector(&r, &m, &c);
    }
    v = &gTempVerts_738[gNumVerts_cd20c0];
    v[0].pos = corner[0];
    v[1].pos = corner[1];
    v[2].pos = corner[2];
    short base = (short)gNumVerts_cd20c0;
    short* idx = &gTempIndices_738[gNumIndices_cd20c4];
    idx[0] = base;
    idx[1] = base + 1;
    idx[2] = base + 2;
    idx[3] = base;
    idx[4] = base + 2;
    idx[5] = base + 1;
    gNumIndices_cd20c4 += 6;
    gNumVerts_cd20c0 += 3;
    if (field_6e) {
        if (gNumIndices_cd20bc > 0xbf8 || gNumVerts_cd20b8 > 0x5fb)
            Func_7388d0();
        unsigned char b = 0x8c;
        if (dist > 30.0)
            b = (unsigned char)(int)((1.0 - (dist - 30.0) * 4.0 / 40.0) * 140.0);
        unsigned col = ((b << 8 | b) << 8 | b) << 8 | b;
        CIm3DVertex* w = &gTempVerts_738[gNumVerts_cd20b8];
        w[0].color = col;
        w[1].color = col;
        w[2].color = col;
        int n0 = gNumIndices_cd20bc;
        gNumIndices_cd20bc = n0 + 6;
        w[0].u = gLightShapes_94d078[shape][0] * 4.0f * field_68;
        w[0].v = gLightShapes_94d078[shape][1] * 4.0f * field_68;
        w[1].u = gLightShapes_94d078[shape][2] * 4.0f * field_68;
        w[1].v = gLightShapes_94d078[shape][3] * 4.0f * field_68;
        w[2].u = gLightShapes_94d078[shape][4] * 4.0f * field_68;
        w[2].v = 4.0f * gLightShapes_94d078[shape][5] * field_68;
        w[0].pos = corner[0];
        w[1].pos = corner[1];
        w[2].pos = corner[2];
        short b2 = (short)gNumVerts_cd20b8;
        short* j = &gTempIndices_738[n0];
        j[0] = b2 - 0x400;
        j[1] = b2 - 0x3ff;
        j[2] = b2 - 0x3fe;
        j[3] = b2 - 0x400;
        j[4] = b2 - 0x3fe;
        j[5] = b2 - 0x3ff;
        gNumVerts_cd20b8 += 3;
    }
}

float GroundZ(float x, float y, float z, bool* found, CEntity** hit); // 0x582a50 ground z
CStatic_738330* Func_738710();                                        // 0x738710
// breaks a pane (corner pos, sides s1 and s2) into pieces: a grid of up to 3x3 (1x1 when limit) cells of
// five shapes each, thrown with speed plus a random part (and push away from centre); mode 1 delays each
// piece by its distance from centre
// 0x739380
void Func_739380(int mode, CVector pos, CVector s1, CVector s2, CVector speed, CVector centre, float push,
                 char flag6e, bool limit, int mult, char slow) {
    float len1 = sqrt(s1.x * s1.x + s1.y * s1.y + s1.z * s1.z);
    float len2 = sqrt(s2.x * s2.x + s2.y * s2.y + s2.z * s2.z);
    float f1 = len1 + 0.75;
    if (!(1.0f <= f1))
        f1 = 1.0f;
    unsigned n1 = (unsigned)f1 * mult;
    float f2 = len2 + 0.75;
    if (!(1.0f <= f2))
        f2 = 1.0f;
    unsigned n2 = (unsigned)f2 * mult;
    if (n1 > 3)
        n1 = 3;
    if (n2 > 3)
        n2 = 3;
    if (limit) {
        if (n1 > 1)
            n1 = 1;
        if (n2 > 1)
            n2 = 1;
    }
    float fn1 = (float)n1;
    float step1 = len1 / fn1;
    float fn2 = (float)n2;
    float step2 = len2 / fn2;
    bool found;
    float groundZ = GroundZ(pos.x, pos.y, pos.z, &found, 0);
    if (!found)
        groundZ = pos.z - 2.0;
    for (unsigned i = 0; i < n1; i++) {
        float o1 = (float)i * len1 / fn1;
        for (unsigned j = 0; j < n2; j++) {
            float o2 = (float)j * len2 / fn2;
            for (unsigned k = 0; k < 5; k++) {
                CStatic_738330* p = Func_738710();
                if (!p)
                    continue;
                CMatrix& m = *(CMatrix*)p;
                p->shape = (unsigned char)k;
                m.right.x = s2.x * step2 / len2;
                m.right.y = s2.y * step2 / len2;
                m.right.z = s2.z * step2 / len2;
                m.at.x = s1.x * step1 / len1;
                m.at.y = s1.y * step1 / len1;
                m.at.z = s1.z * step1 / len1;
                CVector t;
                CVector up = *CrossProduct_738(&t, &m.right, &m.at);
                up.Normalise();
                m.up = up;
                float cy = gLightCentres_cd20c8[k * 2 + 1], cx = gLightCentres_cd20c8[k * 2];
                m.pos.x = pos.x + s1.x / len1 * (o1 + step1 * cy) + s2.x / len2 * (o2 + step2 * cx);
                m.pos.y = s2.y / len2 * (step2 * cx + o2) + s1.y / len1 * (cy * step1 + o1) + pos.y;
                m.pos.z = s1.z / len1 * (cy * step1 + o1) + pos.z + s2.z / len2 * (cx * step2 + o2);
                int r0 = rand();
                int r1 = rand();
                p->speed[0] = (int)((r1 & 0x7f) - 0x40) * 0.0015 + speed.x;
                p->speed[1] = speed.y + 0.0015 * (int)((r0 & 0x7f) - 0x40);
                p->speed[2] = speed.z + 0.0;
                if (push != 0.0f) {
                    CVector d;
                    d.x = m.pos.x - centre.x;
                    d.y = m.pos.y - centre.y;
                    d.z = m.pos.z - centre.z;
                    d.Normalise();
                    p->speed[0] = p->speed[0] + push * d.x;
                    p->speed[1] = d.y * push + p->speed[1];
                    p->speed[2] = push * d.z + p->speed[2];
                }
                int r2 = rand();
                int r3 = rand();
                int r4 = rand();
                p->spin[0] = (int)((r4 & 0x7f) - 0x40) * 0.002f;
                p->spin[1] = (int)((r3 & 0x7f) - 0x40) * 0.002f;
                p->spin[2] = 0.002f * (int)((r2 & 0x7f) - 0x40);
                if (mode == 0) {
                    p->startTime = gTimeMs;
                } else if (mode == 1) {
                    float dx = m.pos.x - centre.x, dy = m.pos.y - centre.y, dz = m.pos.z - centre.z;
                    float d = sqrt(dz * dz + dx * dx + dy * dy);
                    p->startTime = (unsigned)((float)gTimeMs + d * 100.0);
                } else if (mode == 2) {
                    p->startTime = gTimeMs;
                }
                p->groundZ = groundZ;
                p->field_68 = step1;
                p->field_6e = flag6e;
                p->slow = slow;
                p->active = 1;
            }
        }
    }
}

void UncompressVector_4101a0(CVector* out, const short* in); // 0x4101a0
// an object made of one quad (2 col triangles) breaks: its bottom edge from vertex 0 to the vertex
// farthest from it, its height from the vertices' z range; a sound, then pieces (hard hits: thrown at
// once, else falling from the hit point outwards); +0x140 bit 5 marks it broken, collision off
// 0x739910
void Func_739910(CObject* o, float force, CVector speed, CVector centre, int limit) {
    if (o->m_objectFlags & 0x20)
        return;
    o->m_objectFlags |= 0x10;
    char* colModel = (*(char**)&gModelInfos_738[o->m_modelIndex]->m_pColModel);
    char* colData = *(char**)(colModel + 0x2c);
    if (colData && *(short*)(colData + 4) == 2) {
        const short* cv = *(short**)(colData + 0x14);
        CVector v[4];
        v[0].x = cv[0] * 0.0078125;
        v[0].y = cv[1] * 0.0078125;
        v[0].z = cv[2] * 0.0078125;
        UncompressVector_4101a0(&v[1], cv + 3);
        cv = *(short**)(colData + 0x14);
        UncompressVector_4101a0(&v[2], cv + 6);
        UncompressVector_4101a0(&v[3], cv + 9);
        float a = v[2].z <= v[3].z ? v[2].z : v[3].z;
        float b = v[1].z <= v[0].z ? v[1].z : v[0].z;
        float minZ = a;
        if (b < a)
            minZ = b;
        float maxZ = v[3].z;
        if (v[3].z < v[2].z)
            maxZ = v[2].z;
        float c = v[1].z;
        if (v[1].z < v[0].z)
            c = v[0].z;
        if (maxZ < c)
            maxZ = c;
        int farIdx = 1;
        float dx = v[1].x - v[0].x, dy = v[1].y - v[0].y;
        float best = sqrt(dx * dx + dy * dy);
        for (int i = 2; i < 4; i++) {
            dx = v[i].x - v[0].x;
            dy = v[i].y - v[0].y;
            float d = sqrt(dx * dx + dy * dy);
            if (best < d) {
                best = d;
                farIdx = i;
            }
        }
        CVector p0, p1, l;
        l.x = v[0].x;
        l.y = v[0].y;
        l.z = minZ;
        if (!o->m_matrix) {
            o->AllocateMatrix();
            o->m_placement.UpdateMatrix(o->m_matrix);
        }
        MultiplyMatrixWithVector(&p0, o->m_matrix, &l);
        l.x = v[farIdx].x;
        l.y = v[farIdx].y;
        l.z = minZ;
        if (!o->m_matrix) {
            o->AllocateMatrix();
            o->m_placement.UpdateMatrix(o->m_matrix);
        }
        MultiplyMatrixWithVector(&p1, o->m_matrix, &l);
        CVector edge, up;
        CVector* pos = o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
        gAudio.ReportGlassCollisionEvent(0x7e, pos);
        edge.x = p1.x - p0.x;
        edge.y = p1.y - p0.y;
        edge.z = p1.z - p0.z;
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = maxZ - minZ;
        char flag6e = (o->m_objectFlags >> 4) & 1;
        if (force > 300.0f)
            Func_739380(0, p0, up, edge, speed, centre, 0.1f, flag6e, limit, 1, 0);
        else
            Func_739380(1, p0, edge, up, speed, centre, 0.1f, flag6e, limit, 1, 0);
    }
    o->m_objectFlags |= 0x20;
    o->m_flags &= ~0x81;
}

// a glass-like object (model kinds 4/5, collision on) hit by a shot: the first hit only marks it,
// later ones break it one time in four
// 0x739d60
void Func_739d60(CObject* o, CVector centre) {
    if ((o->m_typeStatus & 7) != 4)
        return;
    char* mi = (char*)gModelInfos_738[o->m_modelIndex]->AsAtomicModelInfoPtr();
    if (!mi)
        return;
    unsigned short kind = *(unsigned short*)(mi + 0x12) & 0x7800;
    if ((kind == 0x2000 || kind == 0x2800) && (o->m_flags & 1)) {
        if (!(o->m_objectFlags & 0x10)) {
            o->m_objectFlags |= 0x10;
            return;
        }
        if ((rand() & 3) == 2) {
            CVector zero;
            zero.x = 0.0f;
            zero.y = 0.0f;
            zero.z = 0.0f;
            Func_739910(o, 0.0f, zero, centre, 0);
        }
    }
}

// an explosion at pos: within 10 the object breaks (thrown away, 0.3 / distance), within 30 it is marked
// 0x739e30
void Func_739e30(CObject* o, CVector pos) {
    if (!(o->m_flags & 1))
        return;
    CMatrixLink* m = o->m_matrix;
    CVector* p = m ? &m->pos : (CVector*)&o->m_placement;
    CVector d;
    d.x = p->x - pos.x;
    d.y = p->y - pos.y;
    d.z = p->z - pos.z;
    float dist = sqrt(d.y * d.y + d.x * d.x + d.z * d.z);
    if (dist < 10.0f) {
        float f = 0.3 / dist;
        CVector* c = m ? &m->pos : (CVector*)&o->m_placement;
        CVector v;
        v.x = f * d.x;
        v.y = d.y * f;
        v.z = f * d.z;
        Func_739910(o, 10000.0f, v, *c, 1);
        return;
    }
    if (dist < 30.0)
        o->m_objectFlags |= 0x10;
}

extern CSurfaceInfos gSurfaceInfos;        // 0xc0c750
void ColModelGetTrianglePlanes(char* col); // 0x417100
// a vehicle's windscreen breaks: the first two glass triangles of its col model, measured along two
// directions in the plane of the first one; pieces from the corner nearest both, with its speed
// 0x739f50
void Func_739f50(CPhysical* veh) {
    char* col = veh->GetColModel();
    char* data = *(char**)(col + 0x2c);
    unsigned short* first = 0;
    if (!data || *(short*)(data + 4) < 2)
        return;
    int firstIdx = -1;
    for (int i = 0; i < *(short*)(data + 4); i++) {
        if (!gSurfaceInfos.Func_576f30(*(unsigned char*)(*(char**)(data + 0x18) + i * 8 + 6)))
            continue;
        if (!first) {
            first = (unsigned short*)(*(char**)(data + 0x18) + i * 8);
            firstIdx = (unsigned short)i;
            continue;
        }
        unsigned short* second = (unsigned short*)(*(char**)(data + 0x18) + i * 8);
        if (!second)
            return;
        ColModelGetTrianglePlanes(col);
        char* planes = *(char**)(data + 0x1c);
        if (!planes)
            return;
        short* pn = (short*)(planes + (short)firstIdx * 10);
        CVector n, t;
        n.x = pn[0] * 0.000244140625;
        n.y = pn[1] * 0.000244140625;
        n.z = pn[2] * 0.000244140625;
        n = *Multiply3x3_MV(&t, veh->m_matrix, &n);
        CVector a = *CrossProduct_738(&t, (CVector*)veh->m_matrix, &n);
        a.Normalise();
        CVector b = *CrossProduct_738(&t, &n, &veh->m_matrix->at);
        b.Normalise();
        CVector v[6];
        short* verts = *(short**)(data + 0x14);
        unsigned short ids[6] = {first[0], first[1], first[2], second[0], second[1], second[2]};
        for (int k = 0; k < 6; k++) {
            short* c = verts + ids[k] * 3;
            v[k].x = c[0] * 0.0078125;
            v[k].y = c[1] * 0.0078125;
            v[k].z = c[2] * 0.0078125;
        }
        for (int k = 0; k < 6; k++)
            v[k] = *MultiplyMatrixWithVector(&t, veh->m_matrix, &v[k]);
        float pa[6], pb[6];
        for (int k = 0; k < 6; k++) {
            pa[k] = a.z * v[k].z + v[k].x * a.x + v[k].y * a.y;
            pb[k] = b.z * v[k].z + b.x * v[k].x + b.y * v[k].y;
        }
        short best = 0;
        float bestSum = pa[0] + pb[0];
        float maxA = pa[0], maxB = pb[0];
        for (short k = 1; k < 6; k++) {
            float sum = pb[k] + pa[k];
            if (sum < bestSum) {
                bestSum = sum;
                best = k;
            }
            if (maxA < pa[k])
                maxA = pa[k];
            if (maxB < pb[k])
                maxB = pb[k];
        }
        float lenA = maxA - pa[best];
        float lenB = maxB - pb[best];
        CVector* pos = veh->m_matrix ? &veh->m_matrix->pos : (CVector*)&veh->m_placement;
        gAudio.ReportGlassCollisionEvent(0x7e, pos);
        float hb = lenB * 0.5;
        float ha = lenA * 0.5;
        CVector centre;
        centre.x = ha * a.x + v[best].x + b.x * hb;
        centre.y = v[best].y + a.y * ha + b.y * hb;
        centre.z = v[best].z + a.z * ha + b.z * hb;
        CVector s1, s2, speed;
        s1.x = a.x * lenA;
        s1.y = a.y * lenA;
        s1.z = lenA * a.z;
        s2.x = lenB * b.x;
        s2.y = b.y * lenB;
        s2.z = b.z * lenB;
        speed.x = veh->m_moveSpeed[0];
        speed.y = veh->m_moveSpeed[1];
        speed.z = veh->m_moveSpeed[2];
        Func_739380(2, v[best], s1, s2, speed, centre, 0.1f, 0, 0, 2, 1);
        return;
    }
}

extern CPtrList gRepeatSectors_738[16 * 16][3]; // 0xc2c5f8
extern CPtrList gSectors_738[120][120][2];      // 0xc103f0 (buildings, dummies)
void ClearScanCodes();                          // 0x57c660
static inline int SectorIndex_73a(float f) { return (int)floor(f / 50.0 + 60.0); }
// whether the nearest glass object within 20 of (x, y, z) (repeat sectors and sector dummies around it)
// is already broken
// 0x73a6d0
bool Func_73a6d0(float x, float y, float z) {
    float dist = 20.0f;
    CEntity* found = 0;
    float x1 = x + 30.0, y0 = y - 30.0;
    int sx0 = SectorIndex_73a(x - 30.0);
    sx0 = sx0 < 1 ? 0 : sx0;
    int sy0 = SectorIndex_73a(y0);
    sy0 = sy0 < 1 ? 0 : sy0;
    int sx1 = SectorIndex_73a(x1);
    if (sx1 > 0x76)
        sx1 = 0x77;
    int sy1 = SectorIndex_73a(y + 30.0);
    if (sy1 > 0x76)
        sy1 = 0x77;
    if (gScanCode < 0xffff) {
        gScanCode++;
    } else {
        ClearScanCodes();
        gScanCode = 1;
    }
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    for (int sy = sy0; sy <= sy1; sy++) {
        for (int sx = sx0; sx <= sx1; sx++) {
            int cx = sx < 1 ? 0 : sx;
            if (cx > 0x76)
                cx = 0x77;
            int cy = sy < 1 ? 0 : sy;
            if (cy > 0x76)
                cy = 0x77;
            Func_738a60(&gRepeatSectors_738[(sy & 0xf) * 16 + (sx & 0xf)][0], &dist, &found, pos);
            Func_738a60(&gSectors_738[cy][cx][1], &dist, &found, pos);
        }
    }
    if (found && (found->m_typeStatus & 7) != 5)
        return ((CObject*)found)->m_objectFlags >> 5 & 1;
    return false;
}

extern ObjectPool<CObjectPoolSlot>* gObjectPool_738;                                            // 0xc018b4
extern unsigned gLastGlassHit_cd3528;                                                           // 0xcd3528
bool TestSphereTriangle(const float* s, const char* verts, const char* tri, const char* plane); // 0x414c50
// a sphere (radius r) at (x, y, z): every glass object (model kinds 4/5, collision on) whose triangles it
// touches is hit: the first time marked with a sound, else broken into falling pieces; at most every 1000 ms
// 0x73aa80
void Func_73aa80(float x, float y, float z, float r) {
    ObjectPool<CObjectPoolSlot>* pool = gObjectPool_738;
    int i = pool->size;
    if (gTimeMs < gLastGlassHit_cd3528 + 1000 && gTimeMs >= gLastGlassHit_cd3528)
        return;
    CSphere sphere;
    sphere.radius = r;
    while (i != 0) {
        i--;
        if (pool->flags[i].free)
            continue;
        CObject* o = (CObject*)&pool->objects[i];
        if (!o || (o->m_typeStatus & 7) != 4)
            continue;
        char* mi = (char*)gModelInfos_738[o->m_modelIndex]->AsAtomicModelInfoPtr();
        if (!mi)
            continue;
        unsigned short kind = *(unsigned short*)(mi + 0x12) & 0x7800;
        if ((kind != 0x2000 && kind != 0x2800) || !(o->m_flags & 1))
            continue;
        char* col = (*(char**)&gModelInfos_738[o->m_modelIndex]->m_pColModel);
        char* data = *(char**)(col + 0x2c);
        if (!data || *(short*)(data + 4) < 2)
            continue;
        CMatrixLink* m = o->m_matrix;
        bool hit = false;
        CVector* p = m ? &m->pos : (CVector*)&o->m_placement;
        float dx = x - p->x, dy = y - p->y, dz = z - p->z;
        sphere.center.x = dy * m->right.y + dx * m->right.x + dz * m->right.z;
        sphere.center.y = o->m_matrix->up.z * dz + o->m_matrix->up.x * dx + o->m_matrix->up.y * dy;
        sphere.center.z = dz * o->m_matrix->at.z + o->m_matrix->at.y * dy + o->m_matrix->at.x * dx;
        ColModelGetTrianglePlanes((*(char**)&gModelInfos_738[o->m_modelIndex]->m_pColModel));
        for (int t = 0; t < *(short*)(data + 4); t++)
            if (TestSphereTriangle(&sphere.center.x, *(char**)(data + 0x14), *(char**)(data + 0x18) + t * 8,
                                   *(char**)(data + 0x1c) + t * 10))
                hit = true;
        if (!hit)
            continue;
        gLastGlassHit_cd3528 = gTimeMs;
        if (!(o->m_objectFlags & 0x10)) {
            CVector* pos = o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
            gAudio.ReportGlassCollisionEvent(0x7b, pos);
            o->m_objectFlags |= 0x10;
            continue;
        }
        const short* cv = *(short**)(data + 0x14);
        CVector v[4];
        for (int k = 0; k < 4; k++) {
            v[k].x = cv[k * 3] * 0.0078125;
            v[k].y = cv[k * 3 + 1] * 0.0078125;
            v[k].z = cv[k * 3 + 2] * 0.0078125;
        }
        float a = v[3].z < v[2].z ? v[3].z : v[2].z;
        float b = v[1].z < v[0].z ? v[1].z : v[0].z;
        float minZ = b < a ? b : a;
        float maxZ = v[3].z < v[2].z ? v[2].z : v[3].z;
        float c = v[1].z < v[0].z ? v[0].z : v[1].z;
        if (maxZ < c)
            maxZ = c;
        int farIdx = 1;
        float ex = v[1].x - v[0].x, ey = v[1].y - v[0].y;
        float best = sqrt(ex * ex + ey * ey);
        for (int k = 2; k < 4; k++) {
            ex = v[k].x - v[0].x;
            ey = v[k].y - v[0].y;
            float d = sqrt(ex * ex + ey * ey);
            if (best < d) {
                best = d;
                farIdx = k;
            }
        }
        CVector l, p0, p1;
        l.x = v[0].x;
        l.y = v[0].y;
        l.z = minZ;
        MultiplyMatrixWithVector(&p0, o->m_matrix, &l);
        l.x = v[farIdx].x;
        l.y = v[farIdx].y;
        l.z = minZ;
        MultiplyMatrixWithVector(&p1, o->m_matrix, &l);
        CVector* pos = o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
        gAudio.ReportGlassCollisionEvent(0x7e, pos);
        CVector up, edge, zero, centre;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        edge.x = p1.x - p0.x;
        edge.y = p1.y - p0.y;
        edge.z = p1.z - p0.z;
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = maxZ - minZ;
        centre.x = x;
        centre.y = y;
        centre.z = z;
        Func_739380(1, p0, up, edge, zero, centre, 0.1f, (o->m_objectFlags >> 4) & 1, 0, 1, 0);
        o->m_objectFlags |= 0x20;
        o->m_flags &= ~0x81;
    }
}

// the grid square of (x, y): 600-unit cells from -3000, the row counted from the top
// 0x73b110
void Func_73b110(float x, float y, char* col, char* row) {
    *col = (char)(int)((x + 3000.0) / 600.0);
    *row = 9 - (char)(int)((3000.0 + y) / 600.0);
}

CVector* FindPlayerCoors_560ce0(CVector* out, int player); // 0x560ce0
// the same for the player
// 0x73b180
void Func_73b180(char* col, char* row) {
    CVector a, b;
    FindPlayerCoors_560ce0(&a, -1);
    CVector* p = FindPlayerCoors_560ce0(&b, -1);
    float y = p->y;
    *col = (char)(int)((p->x + 3000.0) / 600.0);
    *row = 9 - (char)(int)((3000.0 + y) / 600.0);
}

extern char g_8a1d6c[]; // 0x8a1d6c ""
// the grid square's name: "" inside the 10x10 grid (sic: not the loaded name), else 0
// 0x73b220
char* Func_73b220(unsigned char col, unsigned char row) {
    if (col < 10 && row < 10)
        return g_8a1d6c;
    return 0;
}

extern char gGridRefNames_cd3530[][0x20]; // 0xcd3530
// the grid square's name as a number
// 0x73b240
int Func_73b240(unsigned char col, unsigned char row) {
    if (col < 10 && row < 10)
        return atoi(gGridRefNames_cd3530[col * 10 + row]);
    return 0;
}

// DATA\GRIDREF.DAT: "<letter><number> name" grid square names (lower case)
// 0x73b050
void LoadGridRefs() {
    char c = 0;
    int n = 0;
    char name[0x20];
    SetWorkDir("");
    FILE* f = FileOpen("DATA\\GRIDREF.DAT", "rb");
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#' || !*l)
            continue;
        sscanf(l, "%c%d %s", &c, &n, name);
        strcpy(gGridRefNames_cd3530[(unsigned char)c * 10 + n - 0x28b], _strlwr(name));
    }
    FileClose(f);
}

extern RwGlobals* gRwEngineInstance;                             // 0xd23664
void* RwIm3DTransform(void* verts, int n, void* ltm, int flags); // 0x823c60
int RwIm3DRenderIndexedPrimitive(int type, void* idx, int n);    // 0x823d60
int RwIm3DEnd();                                                 // 0x823d30
typedef void (*RS_738)(int, int);
#define RENDERSTATE_738(a, b) (*(RS_738*)&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(a, b)
extern char gTempVerts[];      // 0xcef2a8
extern short gTempIndices[];   // 0xced2a8
extern int gNumVerts_cd20c0;   // 0xcd20c0
extern int gNumIndices_cd20c4; // 0xcd20c4
extern int* gTex;              // 0xcdb304
// flushes the buffered additive triangles (from vertex 0) with the texture at 0xcdb304
// 0x738840
void Func_738840() {
    if (!gNumVerts_cd20c0)
        return;
    RENDERSTATE_738(10, 2);
    RENDERSTATE_738(0xb, 2);
    RENDERSTATE_738(1, *gTex);
    if (RwIm3DTransform(gTempVerts, gNumVerts_cd20c0, 0, 1)) {
        RwIm3DRenderIndexedPrimitive(3, gTempIndices, gNumIndices_cd20c4);
        RwIm3DEnd();
    }
    gNumIndices_cd20c4 = 0;
    gNumVerts_cd20c0 = 0;
}

extern char gTempVerts_cf82a8[];    // 0xcf82a8 (vertex 0x400 of the buffer)
extern short gTempIndices_cee2a8[]; // 0xcee2a8 (index 0x800)
extern int gNumVerts_cd20b8;        // 0xcd20b8
extern int gNumIndices_cd20bc;      // 0xcd20bc
extern int* gTex_cdb318;            // 0xcdb318
// the same for the alpha-blended batch starting at vertex 0x400 / index 0x800
// 0x7388d0
void Func_7388d0() {
    if (gNumVerts_cd20b8 == 0x400)
        return;
    RENDERSTATE_738(1, *gTex_cdb318);
    RENDERSTATE_738(10, 5);
    RENDERSTATE_738(0xb, 6);
    if (RwIm3DTransform(gTempVerts_cf82a8, gNumVerts_cd20b8 - 0x400, 0, 1)) {
        RwIm3DRenderIndexedPrimitive(3, gTempIndices_cee2a8, gNumIndices_cd20bc - 0x800);
        RwIm3DEnd();
    }
    gNumVerts_cd20b8 = 0x400;
    gNumIndices_cd20bc = 0x800;
}

extern char gTempVerts_cfcaa8[];    // 0xcfcaa8 (vertex 0x600)
extern short gTempIndices_ceeaa8[]; // 0xceeaa8 (index 0xc00)
extern int gNumVerts_cd20b0;        // 0xcd20b0
extern int gNumIndices_cd20b4;      // 0xcd20b4
extern int* gTex_cdb308;            // 0xcdb308
// and for the batch starting at vertex 0x600 / index 0xc00
// 0x738970
void Func_738970() {
    if (gNumVerts_cd20b0 == 0x600)
        return;
    RENDERSTATE_738(1, *gTex_cdb308);
    RENDERSTATE_738(10, 5);
    RENDERSTATE_738(0xb, 6);
    if (RwIm3DTransform(gTempVerts_cfcaa8, gNumVerts_cd20b0 - 0x600, 0, 1)) {
        RwIm3DRenderIndexedPrimitive(3, gTempIndices_ceeaa8, gNumIndices_cd20b4 - 0xc00);
        RwIm3DEnd();
    }
    gNumVerts_cd20b0 = 0x600;
    gNumIndices_cd20b4 = 0xc00;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94d0fc; // 0x94d0fc
// 0x89cb60 target: ??__Eg_cd2174@@YAXXZ
float g_cd2174 = g_94d0fc * 10.0; // 0xcd2174

#include "StaticObjects.h"
// 0x738330
CStatic_738330::CStatic_738330() {
    field_40 = 0;
    field_44 = 0;
}
// 0x89cb80 target: ??__Eg_cd2178@@YAXXZ
// 0x89e020 target: ??__Fg_cd2178@@YAXXZ
CStatic_738330 g_cd2178[45]; // 0xcd2178

extern unsigned short gSkyBot; // 0xc0f6ca
extern unsigned short gSkyG;   // 0xc0f6cc
extern unsigned short gSkyB;   // 0xc0f6ce
// renders the 45 records at 0xcd2178 that are on (+0x6d), with fog in the sky colour, then the
// three batches
// 0x73a930
void Func_73a930() {
    gNumVerts_cd20c0 = 0;
    gNumIndices_cd20c4 = 0;
    gNumVerts_cd20b8 = 0x400;
    gNumIndices_cd20bc = 0x800;
    gNumVerts_cd20b0 = 0x600;
    gNumIndices_cd20b4 = 0xc00;
    RENDERSTATE_738(8, 0);
    RENDERSTATE_738(9, 2);
    RENDERSTATE_738(0xe, 1);
    RENDERSTATE_738(0xf, (((unsigned)gSkyBot | 0xffffff00) << 8 | gSkyG) << 8 | gSkyB);
    RENDERSTATE_738(10, 2);
    RENDERSTATE_738(0xb, 2);
    RENDERSTATE_738(0xc, 1);
    for (int i = 0; i < 45; i++)
        if (((char*)&g_cd2178[i])[0x6d])
            g_cd2178[i].Render();
    Func_738840();
    Func_7388d0();
    Func_738970();
    RENDERSTATE_738(8, 1);
    RENDERSTATE_738(6, 1);
    RENDERSTATE_738(10, 5);
    RENDERSTATE_738(0xb, 6);
    RENDERSTATE_738(0xe, 0);
}
