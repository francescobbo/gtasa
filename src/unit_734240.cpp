#include "Entity.h"
#include "Placeable.h"
#include "HudColours.h"
#include "Vector.h"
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
#include "Rgba_72f340.h"
#include "Unk_70a21d.h"
#include "Matrix.h"
#include "Object.h"
#include "Camera.h"
#include "ObjectPoolSlot.h"
#include "RwGlobals.h"
#include "BaseModelInfo.h"

// Unit 0x734240-0x738350 (split from platform/unit_70a21d.cpp; start: medium objmap boundary): road signs, object
// groups, GXT strings and the font; likely several objects.
extern RwGlobals* gRwEngineInstance; // 0xd23664: RenderWare engine instance (function table)

// ---- Font values (DATA\FONTS.DAT, from the strings). Per font 0xd2 bytes: 0xd0 proportional
// widths, the replacement space character (+0xd0) and the unproportional width (+0xd1).
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileClose(FILE* f);                             // 0x548970
void SetWorkDir(const char* dir);                   // 0x548760
char* LoadLine(FILE* f);                            // 0x547000
extern unsigned char gFontProps[2][0xd2];           // 0xcd1e58

extern char g_c33983;  // 0xc33983: widescreen
extern char g_bfc485;  // 0xbfc485
extern float g_ccef30; // 0xccef30: aspect ratio used for the camera

// 0x734240
float Func_734240() {
    // Force the separate x87 store and reload used by the original.
    if (g_c33983) {
        g_ccef30 = 1.6161615f;
        return static_cast<const volatile float&>(g_ccef30);
    }
    if (g_bfc485) {
        g_ccef30 = 1.1363636f;
        return static_cast<const volatile float&>(g_ccef30);
    }
    g_ccef30 = 1.2121211f;
    return static_cast<const volatile float&>(g_ccef30);
}

// 0x7342d0
void Func_7342d0() {}
// the last 16 positions of something moving (one every 2 s) and their times; 0x100 bytes
extern unsigned gTimeMs; // 0xc0fd74
struct CPosHistory_734 {
    __declspec(noinline) void Render(float brightness);
    void Add(CVector p);
    CVector pos[16];   // +0x0
    unsigned time[16]; // +0xc0
};
struct CIm3DVertex_734 {
    CVector pos;
    CVector normal;
    unsigned color;
    float u, v;
}; // 0x24
extern CIm3DVertex_734 gTempVerts[];                             // 0xcef2a8
extern short gLineIndices_94cf18[];                              // 0x94cf18 (0 1 1 2 2 3 ...)
extern RwGlobals* gRwEngineInstance_734;                         // 0xd23664
void* RwIm3DTransform(void* verts, int n, void* ltm, int flags); // 0x823c60
int RwIm3DRenderIndexedPrimitive(int type, void* idx, int n);    // 0x823d60
int RwIm3DEnd();                                                 // 0x823d30
// the trail as a line strip of its recent points, fading over 30 s; points older than that cleared
// 0x734350
void CPosHistory_734::Render(float brightness) {
    int n = 0;
    int a = (int)(brightness * 110.0);
    if (!a)
        return;
    CIm3DVertex_734* v = gTempVerts;
    for (int i = 0; i < 16; i++) {
        unsigned age = gTimeMs - time[i];
        if (age > 30000) {
            time[i] = 0;
            continue;
        }
        if (!time[i])
            continue;
        double f = (30000.0 - age) / 10000.0;
        if (f > 1.0)
            f = 1.0;
        n++;
        v->color = (int)(f * a) << 24 | 0xffffff;
        v->pos = pos[i];
        v++;
    }
    if (n > 1) {
        typedef void (*RS)(int, int);
        ((*(RS*)&gRwEngineInstance_734->dOpenDevice.fpRenderStateSet))(0xc, 1);
        ((*(RS*)&gRwEngineInstance_734->dOpenDevice.fpRenderStateSet))(10, 5);
        ((*(RS*)&gRwEngineInstance_734->dOpenDevice.fpRenderStateSet))(0xb, 6);
        ((*(RS*)&gRwEngineInstance_734->dOpenDevice.fpRenderStateSet))(1, 0);
        if (RwIm3DTransform(gTempVerts, n, 0, 0x18)) {
            RwIm3DRenderIndexedPrimitive(1, gLineIndices_94cf18, n * 2 - 2);
            RwIm3DEnd();
        }
    }
}

// 0x7344b0
void CPosHistory_734::Add(CVector p) {
    bool shifted = false;
    if (time[0] && gTimeMs - time[0] > 2000) {
        shifted = true;
        for (int i = 15; i > 0; i--) {
            pos[i] = pos[i - 1];
            time[i] = time[i - 1];
        }
    }
    pos[0] = p;
    if (shifted || time[0] == 0)
        time[0] = gTimeMs;
}

extern CPosHistory_734 gPlaneTrails_cd1950[3];                                        // 0xcd1950
extern unsigned char gClockHours;                                                     // 0xbfd4c7
void UpdateCoronaCoors_731010(unsigned id, CVector* pos, float farClip, float angle); // 0x731010
void RegisterCorona(unsigned id, void* entity, unsigned char r, unsigned char g, unsigned char b, unsigned char a,
                    CVector* pos, float size, float farClip, unsigned char texture, char flare, char reflection,
                    char checkObstacles, char unk, float angle, char longDistance, float nearClip,
                    char fadeState, float fadeSpeed, char onlyFromBelow, char reflectionDelay); // 0x7310c0
extern CPosHistory_734 gPlaneTrails_cd1950[3];                                                  // 0xcd1950
// 0x7346a0
void Func_7346a0(CVector p, int trail) {
    gPlaneTrails_cd1950[trail].Add(p);
}

// three lights circling in the sky (positions from the time), with trails; at night their coronas
// blink (registered every 0x200 ms phase, else only moved)
// 0x7346d0
void Func_7346d0() {
    unsigned t = gTimeMs;
    float a = (float)((t & 0x1ffff) * 4.793690095539205e-05);
    CVector p;
    p.x = (float)(sinf(a) * 2590.0);
    p.y = (float)(cosf(a) * 2200.0);
    p.z = 550.0f;
    gPlaneTrails_cd1950[0].Add(p);
    unsigned char h = gClockHours;
    if (h > 22 || h < 7) {
        if (t & 0x200)
            RegisterCorona(0x65, 0, 0xff, 0, 0, 0xff, &p, 5.0f, 2000.0f, 1, 0, 0, 0, 0, 0.0f, 0, 1.5f, 0, 15.0f, 0, 0);
        else
            UpdateCoronaCoors_731010(0x65, &p, 2000.0f, 0.0f);
        h = gClockHours;
        t = gTimeMs;
    }
    a = (float)((t & 0x1ffff) * 4.793690095539205e-05);
    p.x = (float)(sinf(a) * 2000.0);
    p.y = (float)(cosf(a) * -2600.0);
    p.z = 500.0f;
    gPlaneTrails_cd1950[1].Add(p);
    if (h > 21 || h < 7) {
        if ((t + 350) & 0x200)
            RegisterCorona(0x66, 0, 0xff, 0xff, 0x80, 0xff, &p, 5.0f, 2000.0f, 1, 0, 0, 0, 0, 0.0f, 0, 1.5f, 0, 15.0f, 0, 0);
        else
            UpdateCoronaCoors_731010(0x66, &p, 2000.0f, 0.0f);
        h = gClockHours;
        t = gTimeMs;
    }
    a = (float)((t & 0x1ffff) * 4.793690095539205e-05);
    p.x = (float)(cosf(a) * 2100.0);
    p.y = (float)(sinf(a) * 1300.0);
    p.z = 600.0f;
    gPlaneTrails_cd1950[2].Add(p);
    if (h > 20 || h < 6) {
        if ((t + 200) & 0x200)
            RegisterCorona(0x67, 0, 0xff, 0xff, 0xff, 0xff, &p, 5.0f, 2000.0f, 1, 0, 0, 0, 0, 0.0f, 0, 1.5f, 0, 15.0f, 0, 0);
        else
            UpdateCoronaCoors_731010(0x67, &p, 2000.0f, 0.0f);
    }
}

extern float g_d0d074;         // 0xd0d074
extern float gWeatherA;        // 0xd0d050
extern float gWeatherB;        // 0xd0d054
extern unsigned short gSkyBot; // 0xc0f6ca
extern unsigned short gSkyG;   // 0xc0f6cc
extern unsigned short gSkyB;   // 0xc0f6ce
// the three plane trails, as bright as the weather and the sky colour allow
// 0x734590
void RenderPlaneTrails_734590() {
    float b = 1.0f - gWeatherB;
    float f2 = 1.0f - gWeatherA;
    if (b < f2)
        f2 = b;
    float f3 = 1.0f - g_d0d074;
    if (!(f2 < f3))
        f2 = f3;
    unsigned short m = gSkyBot > gSkyG ? gSkyBot : gSkyG;
    if (m > gSkyB)
        m = gSkyBot > gSkyG ? gSkyBot : gSkyG;
    else
        m = gSkyB;
    float s = (float)(m * 0.00390625);
    if (!(s > f2))
        f2 = s;
    if (!(f2 > 0.0001))
        return;
    for (int i = 0; i < 3; i++)
        gPlaneTrails_cd1950[i].Render(f2);
}

extern int gRoadsignRecords_cd1a10[3][0x40]; // 0xcd1a10 (0x100 each, first 0x40 bytes cleared)
// 0x734540
void ClearRoadsigns_734540() {
    for (int r = 0; r < 3; r++)
        for (int k = 0; k < 16; k++)
            gRoadsignRecords_cd1a10[r][k] = 0;
}

void WorldRemove(void* e);    // 0x57c480
extern char gDeletingObjects; // 0xccef44
struct CEntityDel_734 {
    virtual void DeletingDtor(unsigned flags);
};
// a script object group (0x150): active +0x79, counts +0x7c/+0x80/+0x84, objects from +0xa8
struct CObjGroup_734 {
    void Remove();
    char b[0x150];
};
// 0x734ac0
void Func_734ac0() {}

// 0x734b00
void CObjGroup_734::Remove() {
    if (!b[0x79])
        return;
    for (int i = 0; i < *(int*)(b + 0x7c) + *(int*)(b + 0x80) + *(int*)(b + 0x84); i++) {
        void** o = (void**)(b + 0xa8) + i;
        if (*o) {
            WorldRemove(*o);
            gDeletingObjects = 1;
            if (*o)
                ((CEntityDel_734*)*o)->DeletingDtor(1);
            gDeletingObjects = 0;
            *o = 0;
        }
    }
    b[0x79] = 0;
}

void Func_734590_734b(); // 0x734590
// 0x734b80
void Func_734b80() { Func_734590_734b(); }

// 32 records of 0x150 at 0xccef50: active +0x78, objects created +0x79, three object counts
// +0x7c..+0x84, id +0xa4, the objects from +0xa8
struct CUnk_ccef50 {
    void Func_735340();                                                                                           // 0x735340
    void Init(const CVector& a, const CVector& b, const CVector& c, const CVector& d, char flag, CEntity* owner); // 0x734cb0
    CVector p[4];                                                                                                 // +0x0 four points (z lowered by the step model's height)
    CMatrix matrix;                                                                                               // +0x30 heading from p[0] - p[1]
    char active;                                                                                                  // +0x78
    char created;                                                                                                 // +0x79
    char flag;                                                                                                    // +0x7a
    char pad_7b;
    int count[3]; // +0x7c
    char pad_88[8];
    CVector center;    // +0x90 middle of p[0] and p[3]
    float radius;      // +0x9c
    float phase;       // +0xa0 step movement, 0..1
    int id;            // +0xa4 the owner (a registered reference)
    char* objects[42]; // +0xa8
};
typedef char CUnk_ccef50_size_check[sizeof(CUnk_ccef50) == 0x150 || sizeof(void*) != 4 ? 1 : -1];
extern CUnk_ccef50 gRecs_ccef50[32]; // 0xccef50
extern char gDeletingObjects;        // 0xccef44 (set while deleting)
void WorldRemove(char* e);           // 0x57c480
struct CDeletable_734 {
    virtual void Delete(int flags);
};
// deactivates the record(s) this entity owns (+0xa4), deleting their objects
// 0x734b90
void CEntity::Func_734b90() {
    for (int i = 0; i < 32; i++) {
        CUnk_ccef50* r = &gRecs_ccef50[i];
        if (!r->active || r->id != (intptr_t)this)
            continue;
        if (r->created) {
            for (int k = 0; k < r->count[2] + r->count[0] + r->count[1]; k++) {
                if (r->objects[k]) {
                    WorldRemove(r->objects[k]);
                    gDeletingObjects = 1;
                    if (r->objects[k])
                        ((CDeletable_734*)r->objects[k])->Delete(1);
                    gDeletingObjects = 0;
                    r->objects[k] = 0;
                }
            }
            r->created = 0;
        }
        r->active = 0;
    }
}
extern CObjGroup_734 gObjGroups_ccef50[32]; // 0xccef50
// the same for every group (also clearing +0x78)
// 0x734c30
void RemoveAllObjGroups_734c30() {
    for (int g = 0; g < 32; g++) {
        char* b = gObjGroups_ccef50[g].b;
        if (!b[0x79])
            continue;
        for (int i = 0; i < *(int*)(b + 0x80) + *(int*)(b + 0x84) + *(int*)(b + 0x7c); i++) {
            void** o = (void**)(b + 0xa8) + i;
            if (*o) {
                WorldRemove(*o);
                gDeletingObjects = 1;
                if (*o)
                    ((CEntityDel_734*)*o)->DeletingDtor(1);
                gDeletingObjects = 0;
                *o = 0;
            }
        }
        b[0x79] = 0;
        b[0x78] = 0;
    }
}
void ClearSomething_73eab0();             // 0x73eab0
extern CBaseModelInfo* gModelInfos_734[]; // 0xb12818
extern unsigned short gModelId_93fefc;    // 0x93fefc
extern unsigned short gModelId_93ff00;    // 0x93ff00
static inline float Dist_734(const CVector& a, const CVector& b) {
    float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    return sqrt(x * x + y * y + z * z);
}
// four points (lowered by the step model's bounding box top, its col model +0x14), step counts from the
// lengths, heading matrix, bounding sphere; the owner gets a registered reference
// 0x734cb0
void CUnk_ccef50::Init(const CVector& a, const CVector& b, const CVector& c, const CVector& d, char flag_, CEntity* owner) {
    active = 1;
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
    char* colModel = (*(char**)&gModelInfos_734[gModelId_93fefc]->m_pColModel);
    float h = *(float*)(colModel + 0x14);
    p[0].z -= h;
    p[1].z -= h;
    p[2].z -= h;
    p[3].z -= h;
    count[0] = (int)(Dist_734(p[1], p[2]) / 0.4 + 1.0);
    count[1] = 1 - (int)(Dist_734(p[0], p[1]) / -3.2);
    count[2] = 1 - (int)(Dist_734(p[2], p[3]) / -3.2);
    CVector dir;
    dir.x = a.x - b.x;
    dir.y = a.y - b.y;
    dir.z = a.z - b.z;
    dir.z = 0.0f;
    dir.Normalise();
    matrix.at.x = 0.0f;
    matrix.at.y = 0.0f;
    flag = flag_;
    matrix.at.z = 1.0f;
    matrix.up = dir;
    matrix.right.x = dir.y;
    matrix.right.y = -dir.x;
    matrix.right.z = 0.0f;
    matrix.pos.z = 0.0f;
    matrix.pos.y = 0.0f;
    matrix.pos.x = 0.0f;
    center.x = (p[3].x + p[0].x) * 0.5;
    center.y = (p[3].y + p[0].y) * 0.5;
    center.z = (p[0].z + p[3].z) * 0.5;
    radius = Dist_734(p[0], center);
    id = (intptr_t)owner;
    owner->RegisterReference((void**)&id);
}

// a free record set up
// 0x734fe0
void Func_734fe0(CVector* a, CVector* b, CVector* c, CVector* d, bool flag, CEntity* owner) {
    for (int i = 0; i < 32; i++) {
        if (!gRecs_ccef50[i].active) {
            gRecs_ccef50[i].Init(*a, *b, *c, *d, flag, owner);
            return;
        }
    }
}

// 0x734fa0
void Func_734fa0() { RemoveAllObjGroups_734c30(); }

// 0x735310
void InitObjGroups() {
    ClearRoadsigns_734540();
    ClearSomething_73eab0();
    RemoveAllObjGroups_734c30();
    for (int g = 0; g < 32; g++)
        gObjGroups_ccef50[g].Remove();
}
extern char g_abaa48;                            // 0xabaa48
extern CCamera gCamera;                          // 0xbfc448
extern float gTimeStep;                          // 0xc0fd50
extern ObjectPool<CObjectPoolSlot>* gObjectPool; // 0xc018b4
void WorldAdd(CEntity* e);                       // 0x57c410
// CEntity::UpdateRW (0x449e50) as the original inlines it, then the frame and the sector lists
static inline void UpdateStep_735(CObject* o) {
    if (o->m_rwObject) {
        float* rw = (float*)(*(char**)((char*)o->m_rwObject + 4) + 0x10);
        if (o->m_matrix)
            o->m_matrix->UpdateRwMatrix(rw);
        else
            o->m_placement.UpdateRwMatrix(rw);
    }
    o->UpdateRwFrame();
    o->UpdateSectorEntries();
}
// near the camera: the step objects created (when the object pool has room); then the steps moved
// along the three runs by the phase (+0xa0); far away: removed again
// 0x735340
void CUnk_ccef50::Func_735340() {
    if (!created) {
        CVector* cam = gCamera.m_matrix ? &gCamera.m_matrix->pos : (CVector*)&gCamera.m_placement;
        if (Dist_734(*cam, center) < radius + 20.0) {
            int size = gObjectPool->size;
            int used = 0;
            for (int i = 0; i < size; i++)
                if (!gObjectPool->flags[i].free)
                    used++;
            if (size - used > count[0] + count[1] + count[2] + 10) {
                phase = 0.0f;
                created = 1;
                for (int i = 0; i < count[0]; i++) {
                    CObject* o = new CObject(gModelId_93fefc, true);
                    objects[i] = (char*)o;
                    if (o) {
                        o->SetPosnV(&p[1]);
                        WorldAdd((CEntity*)objects[i]);
                        ((CObject*)objects[i])->m_objectType = 5;
                    }
                }
                for (int i = 0; i < count[1] + count[2]; i++) {
                    objects[count[0] + i] = (char*)new CObject(gModelId_93ff00, true);
                    if (objects[count[0] + i]) {
                        CObject* o = (CObject*)objects[count[0] + i];
                        float x = p[1].x, y = p[1].y, z = p[1].z;
                        if (o->m_matrix) {
                            o->m_matrix->pos.x = x;
                            o->m_matrix->pos.y = y;
                            o->m_matrix->pos.z = z;
                        } else {
                            o->m_placement.x = x;
                            o->m_placement.y = y;
                            o->m_placement.z = z;
                        }
                        WorldAdd((CEntity*)objects[count[0] + i]);
                        ((CObject*)objects[count[0] + i])->m_objectType = 5;
                    }
                }
            }
        }
        if (!created)
            return;
    }
    float step = gTimeStep * 0.04;
    if (flag) {
        float v = phase - step + 1.0;
        phase = v - (int)v;
    } else {
        float v = phase + step;
        phase = v - (int)v;
    }
    // the middle run: p[2] back towards p[1]
    for (int i = 0; i < count[0]; i++) {
        CVector dir;
        dir.x = p[2].x - p[1].x;
        dir.y = p[2].y - p[1].y;
        dir.z = p[2].z - p[1].z;
        dir.Normalise();
        float sx = dir.x * 0.016, sy = dir.y * 0.016, sz = dir.z * 0.016;
        if (flag) {
            sx = -sx;
            sy = -sy;
            sz = -sz;
        }
        CObject* o = (CObject*)objects[i];
        if (o) {
            float t = ((i - phase) + 1.0) * 0.4;
            CVector pos;
            pos.x = p[2].x - t * dir.x;
            pos.y = p[2].y - t * dir.y;
            pos.z = p[2].z - t * dir.z;
            o->m_matrix->Func_5b1e10(&matrix);
            o->m_matrix->pos = pos;
            o->m_moveSpeed[0] = sx;
            o->m_moveSpeed[1] = sy;
            o->m_moveSpeed[2] = sz;
            UpdateStep_735(o);
        }
    }
    // the bottom run: from p[0] along p[0] -> p[1]
    for (int i = 0, k = 4; i < count[1]; i++, k += 8) {
        int n = count[0] + i;
        CVector dir;
        dir.x = p[1].x - p[0].x;
        dir.y = p[1].y - p[0].y;
        dir.z = p[1].z - p[0].z;
        dir.Normalise();
        float sx = dir.x * 0.016, sy = dir.y * 0.016, sz = dir.z * 0.016;
        if (flag) {
            sx = -sx;
            sy = -sy;
            sz = -sz;
        }
        if (objects[n]) {
            float t = k * 0.4 + 0.4 * phase;
            CVector pos;
            pos.x = t * dir.x + p[0].x;
            pos.y = t * dir.y + p[0].y;
            pos.z = t * dir.z + p[0].z;
            CObject* o = (CObject*)objects[n];
            o->m_matrix->Func_5b1e10(&matrix);
            o->m_matrix->pos = pos;
            o->m_moveSpeed[0] = sx;
            o->m_moveSpeed[1] = sy;
            o->m_moveSpeed[2] = sz;
            UpdateStep_735(o);
        }
    }
    // the top run: from p[2] along p[2] -> p[3]
    for (int i = 0, k = 4; i < count[2]; i++, k += 8) {
        int n = count[0] + i + count[1];
        CVector dir;
        dir.x = p[3].x - p[2].x;
        dir.y = p[3].y - p[2].y;
        dir.z = p[3].z - p[2].z;
        dir.Normalise();
        float sx = dir.x * 0.016, sy = dir.y * 0.016, sz = dir.z * 0.016;
        if (flag) {
            sx = -sx;
            sy = -sy;
            sz = -sz;
        }
        if (objects[n]) {
            float t = k * 0.4 + 0.4 * phase;
            CVector pos;
            pos.x = t * dir.x + p[2].x;
            pos.y = t * dir.y + p[2].y;
            pos.z = t * dir.z + p[2].z;
            CObject* o = (CObject*)objects[n];
            o->m_matrix->Func_5b1e10(&matrix);
            o->m_matrix->pos = pos;
            o->m_moveSpeed[0] = sx;
            o->m_moveSpeed[1] = sy;
            o->m_moveSpeed[2] = sz;
            UpdateStep_735(o);
        }
    }
    CVector* cam = gCamera.m_matrix ? &gCamera.m_matrix->pos : (CVector*)&gCamera.m_placement;
    if (Dist_734(*cam, center) > radius + 23.0)
        ((CObjGroup_734*)this)->Remove(); // 0x734b00 (the file's other view of this record)
}

// 0x735bc0
void Func_735bc0() {
    Func_7346d0();
    if (g_abaa48 == 1)
        return;
    for (int i = 0; i < 32; i++)
        if (gRecs_ccef50[i].active)
            gRecs_ccef50[i].Func_735340();
}

// GXT (8-bit) string copy
// 0x735c40
void GxtStrcpy(const char* src, char* dst) {
    while (*src)
        *dst++ = *src++;
    *dst = 0;
}

// 0x735c70
char* GxtStrcat_735c70(char* dst, const char* s) {
    char* d = dst;
    while (*d)
        d++;
    GxtStrcpy(s, d);
    return dst;
}

// GXT string copy
// 0x735cb0
void Func_735cb0(char* dst, const char* src) {
    while (*src)
        *dst++ = *src++;
    *dst = 0;
}

// copy to dst + offset (when positive)
// 0x735d00
void Func_735d00(char* dst, const char* src, int offset) {
    if (offset > 0)
        dst += offset;
    while (*src)
        *dst++ = *src++;
    *dst = 0;
}

// copy in upper case
// 0x735d40
void Func_735d40(unsigned char* dst, const unsigned char* src) {
    for (; *src; src++, dst++) {
        unsigned char c = *src;
        if (c >= 'a' && c <= 'z')
            c -= 0x20;
        *dst = c;
    }
    *dst = 0;
}

// in place to lower case
// 0x735da0
void Func_735da0(unsigned char* s) {
    for (; *s; s++)
        if (*s >= 'A' && *s <= 'Z')
            *s += 0x20;
}

// 0x735ce0
int GxtStrlen_735ce0(const char* s) {
    int n = 0;
    while (*s) {
        s++;
        n++;
    }
    return n;
}

// a-z upper-cased in place
// 0x735d70
void StrUpper(char* s) {
    for (; *s; s++)
        if ((unsigned char)*s >= 'a' && (unsigned char)*s <= 'z')
            *s -= 0x20;
}

// ---- Text rendering. Strings are queued in 0xcd1c58 as runs: a 0x30-byte header (the font state)
// then the characters, 4-aligned; 0x737150 draws the queue as glyph quads (0xd012a8 vertices,
// 0xced2a8 indices, flushed by 0x756b20). Fields by offset; names from behaviour.
struct CFontRun { // 0x30 bytes
    int pad_0;
    float x, y;                 // +0x4
    float scaleX, scaleY;       // +0xc
    unsigned char color[4];     // +0x14
    float spacing;              // +0x18: extra width of a space (justified lines)
    float slant;                // +0x1c
    float slantRefX, slantRefY; // +0x20
    unsigned char isShadow;     // +0x28
    unsigned char charSet;      // +0x29
    unsigned char proportional; // +0x2a
    char pad_2b;
    short style;      // +0x2c
    signed char edge; // +0x2e
    char pad_2f;
};
extern CFontRun gRunState_cd2078;                      // 0xcd2078: run being drawn
extern char gFontBuffer_cd1c58[0x1cc];                 // 0xcd1c58
extern char* gFontBufferPtr;                           // 0xcd1c50
extern CFontSprite_737150 gFontSprites_cd20a8[2];      // 0xcd20a8
extern CFontSprite_737150 gButtonSprites_cd1ffc[];     // 0xcd1ffc: ~k~ style button icons
extern unsigned char gFontToken;                       // 0xcd1c54: icon of the current token
extern unsigned char gFontNewLine;                     // 0xcd1c55
extern unsigned char gFontIsShadow_cd2056;             // 0xcd2056
extern unsigned char gFontDropColor[4];                // 0xcd206f
extern unsigned char gFontColor[4];                    // 0xcd2038
extern float gFontScaleX;                              // 0xcd203c
extern float gFontScaleY;                              // 0xcd2040
extern float gFont_cd2044, gFont_cd2048, gFont_cd204c; // slant
extern float gFont_cd2060, gFont_cd2064, gFont_cd2068; // wrap x, centre size, right wrap
extern unsigned char gFont_cd2050, gFont_cd2051[2], gFont_cd2053, gFont_cd2054, gFont_cd2055;
extern unsigned char gFont_cd205c[4]; // background colour
extern unsigned char gFont_cd206c[2]; // style, char set
extern unsigned char gFont_cd206e;    // shadow
extern unsigned char gFont_cd2073[2]; // edge
extern short g_cd20a4;                // 0xcd20a4: style of the queued runs
extern unsigned char gRunColor[4];    // 0xcd208c (= gRunState_cd2078.color)
extern CHudColours gHudColours;       // 0xc3633c
void SetSpriteQuad_757d90(const CRect& rc, const unsigned char* c, float u0, float v0, float u1, float v1,
                          float u2, float v2, float u3, float v3);                                // 0x757d90
void FlushSpriteBuffer_756b20();                                                                  // 0x756b20
void FlushSpriteBatch();                                                                          // 0x753ae0
unsigned char FontMapChar(unsigned char c, char mode);                                            // 0x736b30
float FontCharWidth(unsigned char c);                                                             // 0x737050
float Func_737a70(const char* s, bool full, bool scriptText);                                     // 0x737a70
void PrintStringPart_737440(float x, float y, const char* start, const char* end, float spacing); // 0x737440
void RenderFontBuffer_737150();                                                                   // 0x737150
void DrawRect(const CRect& rc, const CRGBA_72f340& c);                                            // 0x757690
extern int gScreenW;                                                                              // 0xca3db0
extern int gScreenH;                                                                              // 0xca3db4

// width (font units) of a glyph in the queued runs' style
// 0x735dd0
float GlyphWidth_735dd0(unsigned char c) {
    if (c == 0x3f)
        c = 0;
    if (gRunState_cd2078.proportional == 1)
        return gFontProps[g_cd20a4][c];
    return gFontProps[g_cd20a4][0xd1];
}

// 0x735e20
bool LoadFontValues() {
    for (int i = 0; i < 2; i++) {
        memset(gFontProps[i], 0x14, 0xd1);
        gFontProps[i][0xd1] = 0x14;
    }
    unsigned char font = 0;
    SetWorkDir("");
    FILE* f = FileOpen("DATA\\FONTS.DAT", "rb");
    if (!f)
        return false;
    for (char* line = LoadLine(f); line; line = LoadLine(f)) {
        if (*line == '#' || !*line)
            continue;
        char tok[32];
        int v[8];
        sscanf(line, "%s", tok);
        if (!strcmp(tok, "[TOTAL_FONTS]"))
            sscanf(LoadLine(f), "%d", &v[0]);
        else if (!strcmp(tok, "[FONT_ID]")) {
            sscanf(LoadLine(f), "%d", &v[0]);
            font = (unsigned char)v[0];
        } else if (!strcmp(tok, "[REPLACEMENT_SPACE_CHAR]")) {
            sscanf(LoadLine(f), "%d", &v[0]);
            gFontProps[font][0xd0] = (unsigned char)v[0];
        } else if (!strcmp(tok, "[PROP]")) {
            unsigned char* p = gFontProps[font];
            for (int row = 0; row < 0x1a; row++) {
                sscanf(LoadLine(f), "%d  %d  %d  %d  %d  %d  %d  %d", &v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6], &v[7]);
                for (int j = 0; j < 8; j++)
                    *p++ = (unsigned char)v[j];
            }
        } else if (!strcmp(tok, "[UNPROP]")) {
            sscanf(LoadLine(f), "%d", &v[0]);
            gFontProps[font][0xd1] = (unsigned char)v[0];
        }
    }
    FileClose(f);
    return true;
}

// ---- Font settings (placeholder names; one 0x3d-byte block at 0xcd2038).
extern unsigned char gFontColor[4];   // 0xcd2038
extern float gFontScaleX;             // 0xcd203c
extern float gFontScaleY;             // 0xcd2040
extern float gFont_cd2044;            // 0xcd2044
extern float gFont_cd2048;            // 0xcd2048
extern float gFont_cd204c;            // 0xcd204c
extern unsigned char gFont_cd2050;    // 0xcd2050
extern unsigned char gFont_cd2051[2]; // 0xcd2051
extern unsigned char gFont_cd2053;    // 0xcd2053
extern unsigned char gFont_cd2054;    // 0xcd2054
extern unsigned char gFont_cd2055;    // 0xcd2055
extern float gFontAlphaScale;         // 0xcd2058: color alpha is scaled by this / 255 below 255
extern unsigned char gFont_cd205c[4]; // 0xcd205c
extern float gFont_cd2060;            // 0xcd2060
extern float gFont_cd2064;            // 0xcd2064
extern float gFont_cd2068;            // 0xcd2068
extern unsigned char gFont_cd206c[2]; // 0xcd206c
extern unsigned char gFont_cd206e;    // 0xcd206e
extern unsigned char gFont_cd2073[2]; // 0xcd2073

// one glyph quad (or the token's button icon) at (x, y) in the current run state
// 0x736170
void PrintChar_736170(float x, float y, unsigned char c) {
    CFontRun& r = gRunState_cd2078;
    if (y < 0.0f || (float)gScreenH < y || x < 0.0f || (float)gScreenW < x)
        return;
    if (gFontToken) {
        CRect rc;
        rc.left = x;
        rc.top = r.scaleY + r.scaleY + y;
        rc.right = (float)17.0 * r.scaleY + x;
        rc.bottom = r.scaleY * (float)19.0 + y;
        gButtonSprites_cd1ffc[gFontToken].Draw(rc, CRGBA_72f340(0xff, 0xff, 0xff, r.color[3]));
        return;
    }
    bool blank = false;
    unsigned char b = c;
    if (b == 0 || b == 0x3f) {
        b = 0;
        blank = true;
    }
    float gw = (float)(GlyphWidth_735dd0(b) * 0.03125);
    if (r.charSet == 1 && b == 0xd0)
        b = 0;
    float u = (float)(b & 0xf) * (float)0.0625;
    CRect rc;
    float u1, v0, v1, v2, u3, v3, ub, vb;
    if (r.style == 0 || r.style == 1) {
        float v = (float)((b >> 4) / 12.8);
        if (blank)
            return;
        rc.left = x;
        if (r.slant == 0.0f) {
            rc.top = y;
            if (b < 0xc0) {
                rc.right = r.scaleX * (float)32.0 + x;
                rc.bottom = r.scaleY * (float)40.0 * (float)0.5 + y;
                float vb2 = (float)(0.078125 + v) - (float)0.002099999925121665;
                float ur = (u + (float)0.0625) - (float)0.004999999888241291;
                float vt = (float)0.002099999925121665 + v;
                SetSpriteQuad_757d90(rc, gRunColor, u, vt, ur, vt, u, vb2, ur, vb2);
                return;
            }
            rc.right = r.scaleX * (float)32.0 + x;
            rc.bottom = r.scaleY * (float)32.0 * (float)0.5 + y;
            float ur = (u + (float)0.0625) - (float)0.0010000000474974513;
            float vb2 = ((float)0.078125 + v) - (float)0.01600000075995922;
            SetSpriteQuad_757d90(rc, gRunColor, u, v + (float)0.002099999925121665, ur,
                                 v + (float)0.002099999925121665, u, vb2, ur,
                                 ((float)0.078125 + v) - (float)0.014999999664723873);
            return;
        }
        rc.top = y + (float)0.014999999664723873;
        rc.right = r.scaleX * (float)32.0;
        rc.bottom = r.scaleY * (float)40.0 * (float)0.5 + rc.top;
        u1 = (u + (float)0.0625) - (float)0.0010000000474974513;
        vb = (((float)0.078125 + v) - (float)0.002099999925121665) + (float)0.009999999776482582;
        v2 = ((float)0.078125 + v) - (float)0.008999999612569809;
        v1 = v + (float)0.002099999925121665 + (float)0.009999999776482582;
        v0 = v + (float)0.0005499999970197678;
        ub = u1;
    } else {
        float v = (float)(b >> 4) * (float)0.0625;
        if (blank)
            return;
        rc.top = y;
        rc.right = gw * r.scaleX * (float)32.0;
        rc.bottom = r.scaleY * (float)32.0 * (float)0.5 + y;
        v2 = v + (float)0.0625;
        u1 = u + gw * (float)0.0625;
        vb = v2 - (float)9.999999747378752e-05;
        ub = u1 - (float)9.999999747378752e-05;
        v0 = v;
        v1 = v;
    }
    rc.right += x;
    rc.left = x;
    SetSpriteQuad_757d90(rc, gRunColor, u, v0, u1, v1, u, v2, ub, vb);
}

struct CFontRunCopy_7365e0 {
    CFontRunCopy_7365e0& Copy(const CFontRun* src);
}; // the run state at 0xcd2078
// 0x7365e0
CFontRunCopy_7365e0& CFontRunCopy_7365e0::Copy(const CFontRun* src) {
    CFontRun& d = *(CFontRun*)this; // field by field, as the original
    d.pad_0 = src->pad_0;
    d.x = src->x;
    d.y = src->y;
    d.scaleX = src->scaleX;
    d.scaleY = src->scaleY;
    d.color[0] = src->color[0];
    d.color[1] = src->color[1];
    d.color[2] = src->color[2];
    d.color[3] = src->color[3];
    d.spacing = src->spacing;
    d.slant = src->slant;
    d.slantRefX = src->slantRefX;
    d.slantRefY = src->slantRefY;
    d.isShadow = src->isShadow;
    d.charSet = src->charSet;
    d.proportional = src->proportional;
    d.style = src->style;
    d.edge = src->edge;
    return *this;
}

// the end of the word: first ' ', '~' or terminator
// 0x736660
const char* Func_736660(const char* s) {
    while (*s != ' ' && *s && *s != '~')
        s++;
    return s;
}

// parses a ~x~ token at s: icon tokens set 0xcd1c54, colour tokens change *color (unless shadow);
// returns the character after the token
// 0x736690
const char* ParseToken_736690(const char* s, unsigned char* color, char isShadow, char* letter) {
    const char* p = s + 1;
    CRGBA_72f340 t(0, 0, 0, 0);
    int hud = -1;
    switch (*p) {
        case '<': gFontToken = 3; break;
        case '>': gFontToken = 4; break;
        case 'A':
        case 'a': gFontToken = 0xb; break;
        case 'B':
        case 'b': hud = 2; goto colour;
        case 'C':
        case 'c': gFontToken = 0xe; break;
        case 'D':
        case 'd': gFontToken = 2; break;
        case 'G':
        case 'g': hud = 1; goto colour;
        case 'H':
        case 'h':
            if (!isShadow) {
                float k = (float)1.5;
                float r = color[0] * k, g = color[1] * k, b = color[2] * k;
                CRGBA_72f340 c((unsigned char)(unsigned)(r >= 255.0f ? 255.0f : r), (unsigned char)(unsigned)(g >= 255.0f ? 255.0f : g),
                               (unsigned char)(int)(b >= 255.0f ? 255.0f : b), color[3]); // truncating, as the original
                color[0] = c.r;
                color[1] = c.g;
                color[2] = c.b;
                color[3] = c.a;
            }
            goto letter;
        case 'J':
        case 'j': gFontToken = 0xc; break;
        case 'K':
        case 'k': gFontToken = 9; break;
        case 'M':
        case 'm': gFontToken = 10; break;
        case 'N':
        case 'n': gFontNewLine = 1; break;
        case 'O':
        case 'o': gFontToken = 6; break;
        case 'P':
        case 'p': hud = 7; goto colour;
        case 'Q':
        case 'q': gFontToken = 7; break;
        case 'R':
        case 'r': hud = 0; goto colour;
        case 'S':
        case 's': hud = 4; goto colour;
        case 'T':
        case 't': gFontToken = 8; break;
        case 'U':
        case 'u': gFontToken = 1; break;
        case 'V':
        case 'v': gFontToken = 0xd; break;
        case 'W':
        case 'w': hud = 4; goto colour;
        case 'X':
        case 'x': gFontToken = 5; break;
        case 'Y':
        case 'y': hud = 0xb; goto colour;
        case 'l': hud = 5; goto colour;
        default:
            break;
        colour:
            if (!isShadow) {
                CRGBA_72f340* c = gHudColours.GetRGB(&t, (unsigned char)hud, color[3]);
                color[0] = c->r;
                color[1] = c->g;
                color[2] = c->b;
                color[3] = c->a;
            }
        letter:
            if (letter)
                *letter = *p;
            break;
    }
    while (*p != '~')
        p++;
    return *p ? p + 1 : p + 2;
}

// removes the ~x~ format tokens in place
// 0x736ab0
void Func_736ab0(char* s) {
    char buf[256];
    Func_735cb0(buf, s);
    int n = 0;
    for (char* p = buf; *p; p++) {
        if (*p == '~') {
            p++;
            while (*p != '~')
                p++;
        } else {
            s[n++] = *p;
        }
    }
    s[n] = 0;
}

// character code -> glyph index for the alternative character sets (mode 1: extra remaps)
// 0x736b30
unsigned char FontMapChar(unsigned char c, char mode) {
    if (mode == 1) {
        if (c == 0x1a) return 0x9a;
        if (c >= 8 && c <= 9) {
            c += 0x56;
            return c;
        }
        if (c == 4) return 0x5d;
        if (c == 7) return 0xce;
        if (c == 0xe) return 0xcf;
        if (c == 1) return 0xd0;
    }
    if (c == 0x8f) return 0xcd;
    if (c == 0x1f) return 0x5b;
    if (c == 6) return 0xa;
    if (c == 0x3e) return 0x20;
    if (c >= 0x10 && c <= 0x19) {
        c -= 0x80;
        return c;
    }
    if (c >= 0x21 && c <= 0x3a) {
        c += 0x7a;
        return c;
    }
    if (c >= 0x41 && c <= 0x5a) {
        c += 0x5a;
        return c;
    }
    if (c >= 0x60 && c <= 0x76) {
        c += 0x55;
        return c;
    }
    if (c >= 0x77 && c <= 0x8c) {
        c += 0x3e;
        return c;
    }
    if (c >= 0x8d && c <= 0x8e) return 0xcc;
    return c;
}

extern unsigned short gCharRemap_94cf70[0x80]; // 0x94cf70: for characters 0x80..0xff (low byte used)
// character -> font character: 0x80 and up through the table, the rest unchanged
// 0x736be0
unsigned char ToGameChar(unsigned char c) {
    if (c >= 0x80)
        c = (unsigned char)gCharRemap_94cf70[c - 0x80];
    return c;
}

struct CFontSpriteShutdown {
    void Delete(); // 0x756980
    void* texture;
};
extern CFontSpriteShutdown gFontsForShutdown[2]; // 0xcd20a8
extern CFontSpriteShutdown gSprites[4];          // 0xcd2000
extern bool gFontsLoaded;                        // 0xcd1c56
int FindTxdSlot(const char* name);               // 0x765ea0
void RemoveTxdSlot(int slot);                    // 0x766310

// 0x7360e0
void FreeFontSprites_54b(bool buttonsOnly) {
    if (!buttonsOnly) {
        if (gFontsLoaded) {
            gFontsForShutdown[0].Delete();
            gFontsForShutdown[1].Delete();
            RemoveTxdSlot(FindTxdSlot("fonts"));
        }
        if (!gFontsLoaded)
            return;
    }
    for (int i = 0; i < 4; ++i)
        gSprites[i].Delete();
    RemoveTxdSlot(FindTxdSlot("ps2btns"));
    if (!buttonsOnly)
        gFontsLoaded = false;
}

// 0x736c00
void FontSetScale(float x, float y) {
    gFontScaleX = x;
    gFontScaleY = y;
}

extern signed char gLanguage; // 0xc339bc
// scale, x narrowed (* 0.8) for languages 1..4
// 0x736c20
void Func_736c20(float x, float y) {
    switch (gLanguage) {
        case 1: x *= 0.8f; break; // four identical cases: the original has a 4-entry jump table
        case 2: x *= 0.8f; break;
        case 3: x *= 0.8f; break;
        case 4: x *= 0.8f; break;
    }
    gFontScaleX = x;
    gFontScaleY = y;
}

// 0x736c70
void Func_736c70(float a, float b) {
    gFont_cd2048 = a;
    gFont_cd204c = b;
}

// 0x736c90
void Func_736c90(float a) { gFont_cd2044 = a; }

// 0x736ca0
void FontSetColor(CRGBA_72f340 c) {
    gFontColor[0] = c.r;
    gFontColor[1] = c.g;
    gFontColor[2] = c.b;
    gFontColor[3] = c.a;
    if (gFontAlphaScale < 255.0) {
        float t = gFontAlphaScale * gFontColor[3];
        gFontColor[3] = (unsigned char)(int)(t / 255.0);
    }
}

// 0x736d30
void Font_736d30(unsigned char a) {
    switch (a) {
        case 2:
            gFont_cd206c[0] = 0;
            gFont_cd206c[1] = 2;
            break;
        case 3:
            gFont_cd206c[0] = 1;
            gFont_cd206c[1] = 1;
            break;
        default:
            gFont_cd206c[0] = a;
            gFont_cd206c[1] = 0;
    }
}

// 0x736d70
void Font_736d70(float a) { gFont_cd2060 = a; }

// 0x736d80
void Font_736d80(float a) { gFont_cd2064 = a; }

// 0x736d90
void Font_736d90(float a) { gFont_cd2068 = a; }

// 0x736da0
void Func_736da0(float a) { gFontAlphaScale = a; }

extern unsigned char gFontDropColor[4]; // 0xcd206f
// drop shadow colour; its alpha follows the font alpha scale (of the font colour's alpha)
// 0x736db0
void Font_736db0(CRGBA_72f340 c) {
    gFontDropColor[0] = c.r;
    gFontDropColor[1] = c.g;
    gFontDropColor[2] = c.b;
    gFontDropColor[3] = c.a;
    if (gFontAlphaScale < 255.0) {
        float t = gFontAlphaScale * gFontColor[3];
        gFontDropColor[3] = (unsigned char)(int)(t / 255.0);
    }
}

// 0x736e40
void Func_736e40(unsigned char a) {
    gFont_cd2073[0] = 0;
    gFont_cd2073[1] = 0;
    gFont_cd206e = a;
}

// 0x736e60
void Font_736e60(unsigned char edge) {
    gFont_cd206e = 0;
    gFont_cd2073[0] = edge;
    gFont_cd2073[1] = edge;
}

// 0x736e80
void Font_736e80(unsigned char a) { gFont_cd2055 = a; }

// 0x736e90
void Font_736e90(unsigned char a, unsigned char b) {
    gFont_cd2053 = a;
    gFont_cd2054 = b;
}

// 0x736eb0
void Func_736eb0(CRGBA_72f340 c) {
    gFont_cd205c[0] = c.r;
    gFont_cd205c[1] = c.g;
    gFont_cd205c[2] = c.b;
    gFont_cd205c[3] = c.a;
}

// 0x736ee0
void FontSetBackground(unsigned char a) { gFont_cd2050 = a; }

// 0..2 -> (1,0) (0,0) (0,1) at 0xcd2051.
// 0x736ef0
void Font_736ef0(unsigned char a) {
    switch (a) {
        case 0:
            gFont_cd2051[0] = 1;
            gFont_cd2051[1] = 0;
            break;
        case 1:
            gFont_cd2051[0] = 0;
            gFont_cd2051[1] = 0;
            break;
        case 2:
            gFont_cd2051[0] = 0;
            gFont_cd2051[1] = 1;
            break;
    }
}

extern unsigned char gFont_cd206e; // 0xcd206e
extern unsigned char gFontNewLine; // 0xcd1c55
extern unsigned char gFontToken;   // 0xcd1c54
extern short g_cd2073;             // 0xcd2073
extern short g_cd20a4;             // 0xcd20a4
extern char* gFontBufferPtr;       // 0xcd1c50: write pointer into the buffer at 0xcd1c58
extern char g_cd1c58[];            // 0xcd1c58
void Func_753b70();                // 0x753b70
struct CScriptText_736f50 {        // 0x44 bytes at 0xb08d40 (script text lines)
    float scale;                   // +0x0
    char pad_4[0x18];
    unsigned char proportional; // +0x1c
    char pad_1d[5];
    signed char edge; // +0x22
    char pad_23[5];
    int style; // +0x28
    char pad_2c[0x18];
};
extern CScriptText_736f50 gScriptText[]; // 0xb08d40
extern unsigned short gScriptTextIndex;  // 0xabc4d8
// font character remap: 0x91 -> '@', beyond 0x9b -> 0
// 0x736f30
unsigned char Func_736f30(unsigned char c) {
    if (c == 0x91)
        return 0x40;
    if (c > 0x9b)
        c = 0;
    return c;
}

// glyph width of a script-text character (current script text line's style)
// 0x736f50
float ScriptTextCharWidth(unsigned char c) {
    if (c == '?')
        c = 0;
    CScriptText_736f50& t = gScriptText[gScriptTextIndex];
    unsigned char prop = t.proportional;
    signed char edge = t.edge;
    float scale = t.scale;
    unsigned style;
    unsigned idx;
    if (t.style == 2) {
        style = 0;
        idx = FontMapChar(c, 2);
    } else if (t.style == 3) {
        style = 1;
        idx = FontMapChar(c, 1);
    } else {
        style = (unsigned char)t.style;
        idx = c;
        if (c == 0x91)
            idx = 0x40;
        else if (c > 0x9b)
            idx = 0;
    }
    if (prop)
        return ((float)edge + gFontProps[style][idx & 0xff]) * scale;
    return ((float)edge + gFontProps[style][0xd1]) * scale;
}

extern unsigned char gFontCharSet_cd206d; // 0xcd206d (= gFont_cd206c[1])
extern signed char gFontEdge_cd2073;      // 0xcd2073 (= gFont_cd2073[0])
// glyph width of a character in the current font settings
// 0x737050
float FontCharWidth(unsigned char c) {
    if (c == 0x3f)
        c = 0;
    if (gFontCharSet_cd206d)
        c = FontMapChar(c, gFontCharSet_cd206d);
    else if (c == 0x91)
        c = 0x40;
    else if (c > 0x9b)
        c = 0;
    if (gFont_cd2055)
        return ((float)gFontProps[gFont_cd206c[0]][c] + (float)gFontEdge_cd2073) * gFontScaleX;
    return ((float)gFontProps[gFont_cd206c[0]][0xd1] + (float)gFontEdge_cd2073) * gFontScaleX;
}

// per-frame reset of the text state (0xcd1c50 buffer), then the screen z range
// 0x737110
void Func_737110() {
    gFont_cd206e = 0;
    gFontNewLine = 0;
    gFontToken = 0;
    gFont_cd2073[0] = 0;
    gFont_cd2073[1] = 0;
    g_cd20a4 = -1;
    gFontBufferPtr = g_cd1c58;
    Func_753b70();
}

int GxtStrlen(const char* s);               // 0x6cb670
void ExpandKeyTokens(char* s);              // 0x6cbc50
extern CFontRunCopy_7365e0 gRunCopy_cd2078; // 0xcd2078
// draws the queued runs (one texture per style), then empties the queue
// 0x737150
void RenderFontBuffer_737150() {
    if (gFontBufferPtr == gFontBuffer_cd1c58)
        return;
    gFontSprites_cd20a8[g_cd20a4].SetRenderState();
    (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(0xc, 1);
    CFontRun& r = gRunState_cd2078;
    gRunCopy_cd2078.Copy((const CFontRun*)gFontBuffer_cd1c58);
    unsigned char col[4] = {r.color[0], r.color[1], r.color[2], r.color[3]};
    float x = r.x, y = r.y;
    char* p = gFontBuffer_cd1c58 + 0x30;
    while (p < gFontBufferPtr) {
        if (!*p) {
            char* q;
            do {
                q = p;
                p = q + 1;
            } while ((uintptr_t)p & 3);
            if (gFontBufferPtr <= p)
                break;
            gRunCopy_cd2078.Copy((const CFontRun*)p);
            col[0] = r.color[0];
            col[1] = r.color[1];
            col[2] = r.color[2];
            col[3] = r.color[3];
            x = r.x;
            y = r.y;
            p = q + 0x31;
        }
        gFontToken = 0;
        while (*p == '~' && !gFontToken) {
            p = (char*)ParseToken_736690(p, col, r.isShadow, 0);
            if (!r.isShadow) {
                r.color[0] = col[0];
                r.color[1] = col[1];
                r.color[2] = col[2];
                r.color[3] = col[3];
            }
        }
        unsigned char b = *p - 0x20;
        if (!r.charSet) {
            if (b == 0x91)
                b = 0x40;
            else if (b > 0x9b)
                b = 0;
        } else
            b = FontMapChar(b, r.charSet);
        if (r.slant != 0.0f)
            y = r.slantRefY + (r.slantRefX - x) * r.slant;
        if (!gFontToken || !r.isShadow)
            PrintChar_736170(x, y, b);
        float adv;
        if (!gFontToken) {
            unsigned i = b == 0x3f ? 0 : b;
            unsigned char w = r.proportional == 1 ? gFontProps[r.style][i] : gFontProps[r.style][0xd1];
            adv = ((float)r.edge + (float)w) * r.scaleX;
        } else
            adv = (float)r.edge + r.scaleY * (float)17.0;
        x = adv + x;
        if (!b)
            x = r.spacing + x;
        if (!*p) {
            if (gFontToken) {
                gFontToken = 0;
                gFontSprites_cd20a8[g_cd20a4].SetRenderState();
            }
        } else if (!gFontToken)
            p++;
        else {
            gFontToken = 0;
            gFontSprites_cd20a8[g_cd20a4].SetRenderState();
        }
    }
    FlushSpriteBatch();
    FlushSpriteBuffer_756b20();
    gFontBufferPtr = gFontBuffer_cd1c58;
}

// queues one line run [start, end) at (x, y) (shadow or 8-way outline runs first)
// 0x737440
void PrintStringPart_737440(float x, float y, const char* start, const char* end, float spacing) {
    unsigned char saved[4] = {gFontColor[0], gFontColor[1], gFontColor[2], gFontColor[3]};
    if (g_cd20a4 != gFont_cd206c[0]) {
        RenderFontBuffer_737150();
        g_cd20a4 = gFont_cd206c[0];
    }
    float kx = (float)gScreenW / (float)640.0, ky = (float)gScreenH / (float)448.0;
    if (!gFont_cd206e) {
        signed char e = (signed char)gFont_cd2073[0];
        if (e) {
            unsigned char c[4] = {gFontColor[0], gFontColor[1], gFontColor[2], gFontColor[3]};
            gFontColor[0] = gFontDropColor[0];
            gFontColor[1] = gFontDropColor[1];
            gFontColor[2] = gFontDropColor[2];
            gFontColor[3] = gFontDropColor[3];
            gFontIsShadow_cd2056 = 1;
            gFont_cd2073[0] = 0;
            if (gFont_cd2044 != 0.0f) {
                gFont_cd2048 = kx * e + gFont_cd2048;
                gFont_cd204c = ky * e + gFont_cd204c;
            }
            PrintStringPart_737440(kx * e + x, y - ky * e, start, end, spacing);
            PrintStringPart_737440(x - kx * e, y - ky * e, start, end, spacing);
            PrintStringPart_737440(kx * e + x, y + ky * e, start, end, spacing);
            PrintStringPart_737440(x - kx * e, y + ky * e, start, end, spacing);
            PrintStringPart_737440(kx * e + x, y, start, end, spacing);
            PrintStringPart_737440(x - kx * e, y, start, end, spacing);
            PrintStringPart_737440(x, ky * e + y, start, end, spacing);
            PrintStringPart_737440(x, y - ky * e, start, end, spacing);
            gFontColor[0] = c[0];
            gFontColor[1] = c[1];
            gFontColor[2] = c[2];
            gFontColor[3] = c[3];
            gFontIsShadow_cd2056 = 0;
            gFont_cd2073[0] = e;
        }
    } else {
        signed char sh = (signed char)gFont_cd206e;
        unsigned char c[4] = {gFontColor[0], gFontColor[1], gFontColor[2], gFontColor[3]};
        gFontColor[0] = gFontDropColor[0];
        gFontColor[1] = gFontDropColor[1];
        gFontColor[2] = gFontDropColor[2];
        gFontColor[3] = gFontDropColor[3];
        gFontIsShadow_cd2056 = 1;
        gFont_cd206e = 0;
        if (gFont_cd2044 != 0.0f) {
            gFont_cd2048 = kx * sh + gFont_cd2048;
            gFont_cd204c = ky * sh + gFont_cd204c;
        }
        PrintStringPart_737440(kx * sh + x, ky * sh + y, start, end, spacing);
        gFontColor[0] = c[0];
        gFontColor[1] = c[1];
        gFontColor[2] = c[2];
        gFontColor[3] = c[3];
        gFontIsShadow_cd2056 = 0;
        gFont_cd206e = sh;
    }
    if (gFontBuffer_cd1c58 + 0x1cc - end + start <= gFontBufferPtr)
        RenderFontBuffer_737150();
    CFontRun* h = (CFontRun*)gFontBufferPtr;
    char* d = gFontBufferPtr + 0x30;
    gFontBufferPtr = d;
    h->x = x;
    h->y = y;
    h->scaleX = gFontScaleX;
    h->scaleY = gFontScaleY;
    h->color[0] = gFontColor[0];
    h->color[1] = gFontColor[1];
    h->color[2] = gFontColor[2];
    h->color[3] = gFontColor[3];
    h->spacing = spacing;
    h->slant = gFont_cd2044;
    h->slantRefX = gFont_cd2048;
    h->slantRefY = gFont_cd204c;
    h->charSet = gFont_cd206c[1];
    h->proportional = gFont_cd2055;
    h->style = gFont_cd206c[0];
    h->isShadow = gFontIsShadow_cd2056;
    h->edge = (signed char)gFont_cd2073[1];
    unsigned char col[4] = {saved[0], saved[1], saved[2], saved[3]};
    const char* s = start;
    while (s < end) {
        if (*s == '~') {
            unsigned char t[4] = {gFontColor[0], gFontColor[1], gFontColor[2], gFontColor[3]};
            const char* n = ParseToken_736690(s, t, gRunState_cd2078.isShadow, 0);
            if (!gFontIsShadow_cd2056 && !gFontToken) {
                gFontColor[0] = t[0];
                gFontColor[1] = t[1];
                gFontColor[2] = t[2];
                col[0] = t[0];
                col[1] = t[1];
                col[2] = t[2];
                col[3] = gFontColor[3];
            }
            gFontToken = 0;
            for (; s != n; s++)
                *gFontBufferPtr++ = *s;
        } else
            *gFontBufferPtr++ = *s++;
    }
    d = gFontBufferPtr;
    *d = 0;
    do
        d++;
    while ((uintptr_t)d & 3);
    gFontBufferPtr = d;
    if (!gFontIsShadow_cd2056) {
        gFontColor[0] = col[0];
        gFontColor[1] = col[1];
        gFontColor[2] = col[2];
        gFontColor[3] = col[3];
    }
}

// width of a string up to the first space (whole string with `full`); ~x~ tokens are skipped
// 0x737a70
float Func_737a70(const char* s, bool full, bool scriptText) {
    float w = 0.0f;
    bool token = false, any = false;
    char buf[400];
    int len = (unsigned short)GxtStrlen(s);
    int i;
    for (i = 0; i < (len > 399 ? 399 : len); i++)
        buf[i] = s[i];
    buf[i] = 0;
    ExpandKeyTokens(buf);
    const char* p = buf;
    for (;;) {
        if (*p == ' ' && !full)
            break;
        if (!*p)
            break;
        if (*p == '~') {
            if (!full && (token || any))
                break;
            p++;
            while (*p != '~')
                p++;
            p++;
            if (any || *p == '~')
                token = true;
        } else {
            if (!full && *p == ' ' && token)
                break;
            if (!scriptText)
                w += FontCharWidth(*p - 0x20);
            else
                w += ScriptTextCharWidth(*p - 0x20);
            p++;
            any = true;
        }
    }
    return w;
}

void Func_737150(); // 0x737150: render the queued text
// 0x737b80
void FontRender() { Func_737150(); }

extern char g_bfe9b0[]; // 0xbfe9b0
// lays out a string into lines (wrap at 0xcd2060 / centre size 0xcd2064 / right wrap 0xcd2068,
// justify 0xcd2050); queues them when `draw`; returns the line count
// 0x737b90
int ProcessString_737b90(char draw, float x0, float y, const char* s) {
    char carry[256];
    float lineWidth = 0.0f;
    short words = 0;
    int lines = 0;
    char first = 1;
    unsigned char colorLetter = 0;
    float cx = 0.0f;
    if (!gFont_cd2051[0] && !gFont_cd2051[1])
        cx = x0;
    const char* lineStart = s;
    unsigned char saved[4] = {gFontColor[0], gFontColor[1], gFontColor[2], gFontColor[3]};
    while (*s) {
        gFontToken = 0;
        float ww = Func_737a70(s, false, false);
        float before = cx;
        if (*s == '~') {
            const char* p = s + 1;
            switch (p[0]) {
                case '<': gFontToken = 3; break;
                case '>': gFontToken = 4; break;
                case 'A':
                case 'a': gFontToken = 0xb; break;
                case 'B':
                case 'G':
                case 'H':
                case 'P':
                case 'R':
                case 'S':
                case 'W':
                case 'Y':
                case 'b':
                case 'g':
                case 'h':
                case 'l':
                case 'p':
                case 'r':
                case 's':
                case 'w':
                case 'y':
                    colorLetter = p[0];
                    break;
                case 'C':
                case 'c': gFontToken = 0xe; break;
                case 'D':
                case 'd': gFontToken = 2; break;
                case 'J':
                case 'j': gFontToken = 0xc; break;
                case 'K':
                case 'k': gFontToken = 9; break;
                case 'M':
                case 'm': gFontToken = 10; break;
                case 'N':
                case 'n': gFontNewLine = 1; break;
                case 'O':
                case 'o': gFontToken = 6; break;
                case 'Q':
                case 'q': gFontToken = 7; break;
                case 'T':
                case 't': gFontToken = 8; break;
                case 'U':
                case 'u': gFontToken = 1; break;
                case 'V':
                case 'v': gFontToken = 0xd; break;
                case 'X':
                case 'x': gFontToken = 5; break;
            }
            while (*p != '~')
                p++;
            if (!*p)
                p++;
            s = p + 1;
        }
        float maxX;
        if (!gFont_cd2051[0])
            maxX = gFont_cd2051[1] ? x0 - gFont_cd2068 : gFont_cd2060;
        else
            maxX = gFont_cd2064;
        cx += ww;
        if ((maxX < cx && !first) || gFontNewLine) {
            float spacing = 0.0f, lx;
            if (gFontToken)
                s -= 3;
            const char* lineEnd = gFontNewLine ? s - 3 : s;
            if (gFont_cd2050 && !gFont_cd2051[0]) {
                spacing = (gFont_cd2060 - lineWidth) / (float)(int)words;
                lx = gFont_cd2051[1] ? x0 - (before - FontCharWidth(0)) : x0;
            } else if (gFont_cd2051[0])
                lx = x0 - before * (float)0.5;
            else
                lx = gFont_cd2051[1] ? x0 - (before - FontCharWidth(0)) : x0;
            lines++;
            if (draw)
                PrintStringPart_737440(lx, y, lineStart, lineEnd, spacing);
            if (colorLetter) {
                sprintf(g_bfe9b0, "~%c~", colorLetter);
                strcpy(carry, g_bfe9b0);
                if (gFontNewLine)
                    lineEnd += 3;
                strcat(carry, lineEnd);
                s = carry;
                colorLetter = 0;
            }
            gFontNewLine = 0;
            y = gFontScaleY + gFontScaleY + (float)32.0 * gFontScaleY * (float)0.5 + y;
            cx = gFont_cd2051[0] || gFont_cd2051[1] ? 0.0f : x0;
            lineStart = s;
            words = 0;
            first = 1;
            lineWidth = 0.0f;
        } else {
            while (*s != ' ' && *s && *s != '~')
                s++;
            if (*s) {
                if (!first)
                    words++;
                if (*s != '~') {
                    s++;
                    cx = FontCharWidth(0) + cx;
                }
                first = 0;
                lineWidth = cx;
            } else {
                float lx;
                if (!gFont_cd2051[0])
                    lx = gFont_cd2051[1] ? x0 - cx : x0;
                else
                    lx = x0 - cx * (float)0.5;
                lines++;
                if (draw)
                    PrintStringPart_737440(lx, y, lineStart, s, 0.0f);
            }
        }
        if (gFontToken)
            gFontToken = 0;
    }
    if (draw)
        FontSetColor(*(CRGBA_72f340*)saved);
    return (unsigned short)lines;
}

// 0x738050
short GetNumberLines_738050(float x, float y, const char* s) { return (short)ProcessString_737b90(0, x, y, s); }

extern unsigned char gFontCentre_cd2051;                               // 0xcd2051 (= gFont_cd2051[0])
extern unsigned char gFontRight_cd2052;                                // 0xcd2052 (= gFont_cd2051[1])
extern unsigned char gFontCentre_cd2051;                               // 0xcd2051 (= gFont_cd2051[0])
extern unsigned char gFontRight_cd2052;                                // 0xcd2052 (= gFont_cd2051[1])
int ProcessString_737b90(char draw, float x0, float y, const char* s); // 0x737b90
// draws the string
// 0x738080
void Func_738080(float x, float y, const char* s) {
    ProcessString_737b90(1, x, y, s);
}

// bounding rect of a string drawn at (x, y)
// 0x7380b0
void GetTextRect_7380b0(CRect* r, float x, float y, const char* s) {
    unsigned char n = (unsigned char)ProcessString_737b90(0, x, y, s);
    if (gFontCentre_cd2051) {
        r->left = x - (gFont_cd2064 * 0.5f + 4.0f);
        r->right = gFont_cd2064 * 0.5f + 4.0f + x;
    } else {
        if (gFontRight_cd2052) {
            r->left = gFont_cd2068 - 4.0f;
            r->right = x + 4.0f;
        } else {
            r->left = x - 4.0f;
            r->right = gFont_cd2060 + 4.0f;
        }
    }
    r->bottom = y - 4.0f;
    r->top = 4.0f + (y + n * (gFontScaleY * 2 + 32.0f * gFontScaleY * 0.5f));
}

extern unsigned char gRunColor[4]; // 0xcd208c
struct CMenu_738180 {
    void DrawWindow_587b40(CRect* r, const char* title, int a, CRGBA_72f340 c, int b, bool d); // 0x587b40
};
extern CMenu_738180 gMenu; // 0xc33938 (the front end menu, a thiscall target)
// 0x738180
void PrintString(float x, float y, const char* s) {
    if (*s == '*' || !*s)
        return;
    if (gFont_cd2053) {
        CRect r = {1000000.0f, -1000000.0f, -1000000.0f, 1000000.0f};
        gRunColor[0] = gFontColor[0];
        gRunColor[1] = gFontColor[1];
        gRunColor[2] = gFontColor[2];
        GetTextRect_7380b0(&r, x, y, s);
        if (gFont_cd2054) {
            r.bottom -= 1.0f;
            r.top += 1.0f;
            r.left -= 1.0f;
            r.right += 1.0f;
            gMenu.DrawWindow_587b40(&r, 0, 0, *(CRGBA_72f340*)gFont_cd205c, 0, true);
        } else
            DrawRect(r, *(CRGBA_72f340*)gFont_cd205c);
        gFont_cd2053 = 0;
    }
    ProcessString_737b90(1, x, y, s);
}

// the string printed with its last line at y (y raised by the line count times the line height, and
// for slanted text 0xcd2044 the slant at x)
// 0x738290
void PrintStringFromBottom_738290(float x, float y, const char* s) {
    short n = (short)ProcessString_737b90(0, x, y, s);
    float yy = (float)(y - n * (gFontScaleY + gFontScaleY + 32.0 * gFontScaleY * 0.5));
    if (gFont_cd2044 != 0.0f)
        yy = yy - ((gFont_cd2048 - x) * gFont_cd2044 + gFont_cd204c);
    PrintString(x, yy, s);
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94cf64; // 0x94cf64
// 0x89ca90 target: ??__Eg_ccef48@@YAXXZ
float g_ccef48 = g_94cf64 * 10.0; // 0xccef48

#include "StaticObjects.h"
#include "Matrix.h"
void RemoveAllObjGroups_734c30(); // 0x734c30
// the object is not identifiable: its dtor is empty
// 0x89cae0 target: ??__EgStatic_89cae0@@YAXXZ
// 0x89e000 target: ??__FgStatic_89cae0@@YAXXZ
CStaticE_89cae0 gStatic_89cae0;
// the object is not identifiable: its dtor is empty
// 0x89caf0 target: ??__EgStatic_89caf0@@YAXXZ
// 0x89e010 target: ??__FgStatic_89caf0@@YAXXZ
CStaticE_89caf0 gStatic_89caf0;
// 0x89cb00 target: ??__Eg_cd20a8@@YAXXZ
// 0x89dfc0 target: ??__Fg_cd20a8@@YAXXZ
CStatic_756970 g_cd20a8[2]; // 0xcd20a8
// 0x89cb30 target: ??__Eg_cd1ffc@@YAXXZ
// 0x89dfe0 target: ??__Fg_cd1ffc@@YAXXZ
CStatic_756970 g_cd1ffc[15]; // 0xcd1ffc

// 0x738340
CStatic_738330::~CStatic_738330() {
    ((CMatrix*)this)->Func_5b1130();
}
