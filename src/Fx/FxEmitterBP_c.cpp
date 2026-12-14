// FxEmitterBP_c: CreateInstance, Update, Render at 0x4a9590-0x4aab0f. Boundary: unproven: split by class within one address run.
#include <stdlib.h>
#include "Maths.h"
#include <string.h>
#include <math.h>
#include "Fx.h"
#include "FxManager.h"
#include "FxInfoBase.h"
#include "rw_min.h"
#include "RwGlobals.h"
#include "rw_api.h"
#include "Camera.h"

extern int gFxBlendModes_9157dc[11]; // defined in FxEmitter_c.cpp
extern int gFxBlendModes_9157dc[11]; // defined in FxEmitter_c.cpp
extern float gTimeStep;                         // 0xc0fd50 frame time step (50 = 1 s)
void FxRenderBegin(void* raster, int a1, int a2); // 0x4a7cb0
void FxRenderEnd();                             // 0x4a7ec0
void FxRenderAddTri(float x1, float y1, float z1, float x2, float y2, float z2, float x3, float y3, float z3,
                    float u1, float v1, float u2, float v2, float u3, float v3,
                    int r1, int g1, int b1, int a1, int r2, int g2, int b2, int a2, int r3, int g3, int b3, int a3); // 0x4a7d10
void Func_4a8030(CVector* out, CVector* in, CVector* axis, float angle);                                             // 0x4a8030 in rotated about the unit axis (radians)
static inline CVector V3_4a9(float x, float y, float z) {
    CVector v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}
static __forceinline float Clamp01_4a9(float v) {
    if (1.0f < v)
        v = 1.0f;
    if (v < 0.0f)
        v = 0.0f;
    return v;
}
// 0x4a8230 target: ??0FxEmitter_c@@QAE@XZ

// 0x4a95c0
FxPrim_c* FxEmitterBP_c::CreateInstance() { return new FxEmitter_c; }

// 0x4a9610 target: ??_GFxEmitter_c@@UAEPAXI@Z

// moves the live particles by the infos and kills the expired ones; returns the particle count
// (the original has 0x4a8a50's body inlined here)
// 0x4a9640
void FxEmitterBP_c::Update(float dt) {
    if (m_particles.Func_4b03d0() == 0)
        return;
    CFxParticle* p = (CFxParticle*)m_particles.head;
    while (p) {
        if (p->m_system->m_killStatus == 3)
            p->m_system->m_killStatus = 2;
        if (p->m_system->m_playStatus != 2 && UpdateParticle(dt, p)) {
            CFxParticle* next = (CFxParticle*)p->next;
            m_particles.Remove((CListLink*)p);
            gFxManager.ReturnParticle(p);
            p = next;
            continue;
        }
        p = (CFxParticle*)p->next;
    }
}

// camera-facing (or flat / directional / trail) sprites, two triangles each, coloured by the render infos;
// smoke leaving particles add one to the front end's smoke system
// 0x4a99f0
void FxEmitterBP_c::Render(RwCamera_fx* cam, int a1, float brightness, bool heatHazePass) {
    bool heatHaze = HasInfo(0x4008);
    if (heatHazePass) {
        if (field_3d)
            RenderHeatHaze(cam, a1, brightness);
        return;
    }
    if (heatHaze) {
        if (m_particles.Func_4b03d0() > 0)
            gFxManager.field_b8 = 1; // a heat haze pass is needed
        return;
    }
    if (m_particles.Func_4b03d0() == 0)
        return;
    void* curRaster = *(void**)m_textures[0];
    if (m_particles.Func_4b03d0() == 0)
        return;
    RwRenderStateSet(0xc, m_bAlphaOn);
    int dst;
    if (m_bAlphaOn) {
        RwRenderStateSet(10, gFxBlendModes_9157dc[(signed char)m_nSrcBlendId]);
        dst = gFxBlendModes_9157dc[(signed char)m_nDstBlendId];
    } else {
        RwRenderStateSet(10, gFxBlendModes_9157dc[1]);
        dst = gFxBlendModes_9157dc[0];
    }
    RwRenderStateSet(0xb, dst);
    FxRenderBegin(curRaster, 0, 1);
    RwMatrix_fx* camMat = &cam->parent->modelling; // the camera frame's matrix
    void* raster;
    for (CFxParticle* p = (CFxParticle*)m_particles.head; p; p = (CFxParticle*)p->next) {
        CVector pos;
        if (p->m_local) {
            RwMatrix_fx* m = gFxManager.FxRwMatrixCreate();
            p->m_system->GetCompositeMatrix(m);
            RwV3dTransformPoints(&pos, &p->m_pos, 1, m);
            gFxManager.FxRwMatrixDestroy(m);
        } else
            pos = p->m_pos;
        CFxRenderValues rv;
        float ratio = p->m_time / p->m_life;
        m_infos.ProcessRender(p->m_system->m_time, ratio, 0.0f, p->m_system->m_bp->m_fLength, 0, &rv);
        if (rv.m_smoke >= 0) {
            float range = rv.m_smokeVals[4];
            float lo = -range;
            float r = rand() / 32767.0f;
            float f = ((range - lo) * r + lo) / 255.0;
            CFxPrtMult mult;
            mult.m_mult[0] = Clamp01_4a9(f + rv.m_smokeVals[0] / 255.0);
            mult.m_mult[1] = Clamp01_4a9(rv.m_smokeVals[1] / 255.0 + f);
            mult.m_mult[2] = Clamp01_4a9(rv.m_smokeVals[2] / 255.0 + f);
            mult.m_mult[3] = rv.m_smokeVals[3] / 255.0;
            mult.m_mult[4] = rv.m_smokeVals[5];
            mult.m_mult[5] = 1.0f;
            mult.m_life = rv.m_smokeVals[6];
            CVector spos = p->m_pos;
            CVector svel = V3_4a9(0.0f, 0.0f, 0.0f);
            gFx.prt_smoke_huge->AddParticle(&spos, &svel, 0.0f, &mult, -1.0f, 1.2f, 0.6f, false);
        }
        RwMatrix_fx* m = gFxManager.FxRwMatrixCreate();
        m->at.z = 1.0f;
        m->flags |= 0x20003;
        m->up.y = 1.0f;
        m->right.x = 1.0f;
        m->up.x = m->right.z = m->right.y = m->at.y = m->at.x = m->up.z = m->pos.z = m->pos.y = m->pos.x = 0.0f;
        CVector at;
        CVector dir, toCam;
        CVector trail;
        if (rv.m_trailMode < 1) {
            if (!rv.m_hasDir) {
                RwMatrix_fx* src = rv.m_flat ? (RwMatrix_fx*)rv.m_flatMatrix : camMat;
                memcpy(m, src, sizeof(RwMatrix_fx));
                at.x = src->at.x;
                at.y = src->at.y;
                at.z = src->at.z;
            } else {
                if (!rv.m_dirZero)
                    dir = rv.m_dir;
                else {
                    dir = p->m_vel;
                    if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f)
                        dir.z = 1.0f;
                }
                RwV3dNormalize(&dir, &dir);
                toCam.x = pos.x - camMat->pos.x;
                toCam.y = pos.y - camMat->pos.y;
                toCam.z = pos.z - camMat->pos.z;
                RwV3dNormalize(&toCam, &toCam);
                goto basis;
            }
        } else {
            if (rv.m_trailMode == 2) {
                float k = gTimeStep / 50.0;
                CVector rel = V3_4a9(p->m_pos.x - camMat->pos.x, p->m_pos.y - camMat->pos.y, p->m_pos.z - camMat->pos.z);
                CVector prev = V3_4a9(p->m_pos.x - k * p->m_vel.x - gCamera.m_cameraMatrixOld.pos.x, p->m_pos.y - p->m_vel.y * k - gCamera.m_cameraMatrixOld.pos.y,
                                      p->m_pos.z - k * p->m_vel.z - gCamera.m_cameraMatrixOld.pos.z);
                trail.x = rv.m_trail * (rel.x - prev.x);
                trail.y = (rel.y - prev.y) * rv.m_trail;
                trail.z = rv.m_trail * (rel.z - prev.z);
            } else {
                CVector prev = V3_4a9(p->m_pos.x - rv.m_trail * p->m_vel.x, p->m_pos.y - p->m_vel.y * rv.m_trail,
                                      p->m_pos.z - p->m_vel.z * rv.m_trail);
                trail.x = p->m_pos.x - prev.x;
                trail.y = p->m_pos.y - prev.y;
                trail.z = p->m_pos.z - prev.z;
            }
            dir = trail;
            if (trail.x == 0.0f && trail.y == 0.0f && trail.z == 0.0f)
                dir.z = 1.0f;
            else
                RwV3dNormalize(&dir, &dir);
            toCam.x = p->m_pos.x - camMat->pos.x;
            toCam.y = p->m_pos.y - camMat->pos.y;
            toCam.z = p->m_pos.z - camMat->pos.z;
            RwV3dNormalize(&toCam, &toCam);
        basis:
            CVector right;
            right.x = dir.y * toCam.z - dir.z * toCam.y;
            m->right.x = right.x;
            right.y = toCam.x * dir.z - dir.x * toCam.z;
            m->right.y = right.y;
            right.z = dir.x * toCam.y - toCam.x * dir.y;
            m->right.z = right.z;
            m->up.x = dir.x;
            m->up.y = dir.y;
            m->up.z = dir.z;
            at.x = right.z * dir.y - right.y * dir.z;
            at.y = right.x * dir.z - dir.x * right.z;
            at.z = right.y * dir.x - dir.y * right.x;
            m->at.x = at.x;
            m->at.y = at.y;
            m->at.z = at.z;
        }
        if (p->m_fixedRot != 0xff) {
            float r = p->m_fixedRot;
            p->m_rotation = r + r;
        }
        if (p->m_rotation < 0.0f) {
            float r = p->m_rotation;
            do
                r = r + 360.0f;
            while (r < 0.0f);
            p->m_rotation = r;
        }
        if (p->m_rotation >= 360.0f) {
            float r = p->m_rotation;
            do
                r = r - 360.0f;
            while (360.0f <= r);
            p->m_rotation = r;
        }
        CVector right, up;
        if (p->m_rotation <= 0.0f) {
            right.x = m->right.x;
            right.y = m->right.y;
            right.z = m->right.z;
            up.x = m->up.x;
            up.y = m->up.y;
            up.z = m->up.z;
        } else {
            Func_4a8030(&right, (CVector*)m, &at, p->m_rotation * 0.017453279f);
            up.x = right.z * at.y - right.y * at.z;
            up.y = right.x * at.z - at.x * right.z;
            up.z = at.x * right.y - right.x * at.y;
        }
        gFxManager.FxRwMatrixDestroy(m);
        rv.m_sizeX = rv.m_sizeX + rv.m_sizeXBias * (p->m_rand[0] / 255.0f - 0.5);
        rv.m_sizeY = rv.m_sizeY + rv.m_sizeYBias * (p->m_rand[1] / 255.0f - 0.5);
        if (p->m_mult[4] != 0xff) {
            rv.m_sizeX = p->m_mult[4] / 255.0f * rv.m_sizeX;
            rv.m_sizeY = p->m_mult[4] / 255.0f * rv.m_sizeY;
        }
        float r = rv.m_colour[0], g = rv.m_colour[1], b = rv.m_colour[2], a = rv.m_colour[3];
        if (rv.m_colourMode == 1) {
            r = r + p->m_rand[0] / 255.0f * (rv.m_colourMax[0] - r);
            g = g + p->m_rand[1] / 255.0f * (rv.m_colourMax[1] - g);
            b = b + p->m_rand[2] / 255.0f * (rv.m_colourMax[2] - b);
        } else if (rv.m_colourMode == 2) {
            float d = rv.m_bright * (p->m_rand[0] * 0.0078125f - 1.0f);
            r = d + r;
            g = d + g;
            b = d + b;
            if (r < 0.0f)
                r = 0.0f;
            if (g < 0.0f)
                g = 0.0f;
            if (b < 0.0f)
                b = 0.0f;
            if (255.0f < r)
                r = 255.0f;
            if (255.0f < g)
                g = 255.0f;
            if (255.0f < b)
                b = 255.0f;
        }
        if (p->m_mult[0] != 0xff)
            r = p->m_mult[0] / 255.0f * r;
        if (p->m_mult[1] != 0xff)
            g = p->m_mult[1] / 255.0f * g;
        if (p->m_mult[2] != 0xff)
            b = p->m_mult[2] / 255.0f * b;
        if (p->m_mult[3] != 0xff)
            a = a * (p->m_mult[3] / 255.0f);
        unsigned char cr, cg, cb;
        if (!rv.m_selfLit) {
            if (p->m_brightness < 0x65)
                brightness = p->m_brightness * 0.01f;
            cr = (unsigned char)(int)(r * brightness);
            cg = (unsigned char)(int)(g * brightness);
            cb = (unsigned char)(int)(brightness * b);
        } else {
            cr = (unsigned char)(int)r;
            cg = (unsigned char)(int)g;
            cb = (unsigned char)(int)b;
        }
        unsigned char ca = (unsigned char)(int)a;
        if (!rv.m_animTex)
            raster = *(void**)m_textures[0];
        else if (rv.m_animFrame == 1)
            raster = *(void**)m_textures[0];
        else if (rv.m_animFrame == 2)
            raster = *(void**)(m_textures[1] ? m_textures[1] : m_textures[0]);
        else if (rv.m_animFrame == 3)
            raster = *(void**)(m_textures[2] ? m_textures[2] : m_textures[0]);
        else if (rv.m_animFrame == 4)
            raster = *(void**)(m_textures[3] ? m_textures[3] : m_textures[0]);
        // sic: any other frame keeps the previous particle's raster (unset for the first)
        if (curRaster != raster) {
            FxRenderEnd();
            curRaster = raster;
            FxRenderBegin(raster, 0, 1);
        }
        if (rv.m_trailMode > 0) {
            rv.m_rect[0] = RwV3dLength(&trail);
            rv.m_rect[1] = 0.0f;
        }
        float h0 = rv.m_sizeY * rv.m_rect[0];
        CVector u0 = V3_4a9(up.x * h0, up.y * h0, up.z * h0);
        float h1 = rv.m_rect[1] * rv.m_sizeY;
        CVector u1 = V3_4a9(up.x * h1, up.y * h1, h1 * up.z);
        float w0 = rv.m_sizeX * rv.m_rect[2];
        CVector r0 = V3_4a9(right.x * w0, right.y * w0, right.z * w0);
        float w1 = rv.m_rect[3] * rv.m_sizeX;
        CVector r1 = V3_4a9(right.x * w1, right.y * w1, w1 * right.z);
        FxRenderAddTri(u0.x + pos.x + r0.x, u0.y + pos.y + r0.y, r0.z + pos.z + u0.z,
                       u1.x + pos.x + r1.x, u1.y + pos.y + r1.y, u1.z + pos.z + r1.z,
                       r1.x + u0.x + pos.x, r1.y + u0.y + pos.y, r1.z + pos.z + u0.z,
                       0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, cr, cg, cb, ca, cr, cg, cb, ca, cr, cg, cb, ca);
        FxRenderAddTri(u1.x + pos.x + r1.x, r1.y + u1.y + pos.y, r1.z + pos.z + u1.z,
                       u0.x + pos.x + r0.x, u0.y + pos.y + r0.y, u0.z + pos.z + r0.z,
                       r0.x + u1.x + pos.x, r0.y + u1.y + pos.y, r0.z + pos.z + u1.z,
                       1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, cr, cg, cb, ca, cr, cg, cb, ca, cr, cg, cb, ca);
    }
    FxRenderEnd();
}

// one particle at a world position (rotation < 0: free rotation)
