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
#include "DataGlobals.h"
#ifdef GTA_PORT
#include "Timer.h" // PortK (docs/fps)
#endif

extern int gFxBlendModes_9157dc[11]; // 0x9157dc
void FxRenderBegin(void* raster, int a1, int a2); // 0x4a7cb0
void FxRenderEnd();                             // 0x4a7ec0
void FxRenderAddTri(float x1, float y1, float z1, float x2, float y2, float z2, float x3, float y3, float z3,
                    float u1, float v1, float u2, float v2, float u3, float v3,
                    int r1, int g1, int b1, int a1, int r2, int g2, int b2, int a2, int r3, int g3, int b3, int a3); // 0x4a7d10

// Rotate around a unit axis in radians.
// Keep the body here so MSVC sees which registers and vectors it changes in Render.
// 0x4a8030
void RotateAboutAxis(CVector* vecRes, CVector* vec, CVector* axis, float angle) {
    float c = gSinTable[(unsigned int)(angle * 256.0 / TWO_PI + 64.0) & 0xff];
    float s = gSinTable[(unsigned int)(angle * 256.0 / TWO_PI) & 0xff];
    float t = 1.0f - c;

    float txx = t * axis->x * axis->x;
    float tyy = t * axis->y * axis->y;
    float tzz = t * axis->z * axis->z;

    float txy = axis->y * (t * axis->x);
    float txz = t * axis->x * axis->z;
    float tyz = t * axis->y * axis->z;

    float sx = s * axis->x;
    float sy = axis->y * s;
    float sz = s * axis->z;

    float Ax = txx + c;
    float Ay = txy - sz;
    float Az = txz + sy;

    float Bx = txy + sz;
    float By = tyy + c;
    float Bz = tyz - sx;

    float Cx = txz - sy;
    float Cy = tyz + sx;
    float Cz = tzz + c;

    vecRes->x = vec->x * Ax + vec->y * Ay + vec->z * Az;
    vecRes->y = vec->x * Bx + vec->y * By + vec->z * Bz;
    vecRes->z = vec->x * Cx + vec->y * Cy + vec->z * Cz;
}

// 0x4a8230 target: ??0FxEmitter_c@@QAE@XZ

// 0x4a95c0
FxPrim_c* FxEmitterBP_c::CreateInstance() { return new FxEmitter_c; }

// 0x4a9610 target: ??_GFxEmitter_c@@UAEPAXI@Z

// moves the live particles by the infos and kills the expired ones; returns the particle count
// (the original has 0x4a8a50's body inlined here)
// 0x4a9640
void FxEmitterBP_c::Update(float dt) {
    if (m_particles.GetCount() == 0)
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

static inline bool HasHeatHaze(const CFxInfoList& infos) {
    for (int i = 0; i < infos.m_num; ++i)
        if (infos.m_infos[i]->m_type == 0x4008)
            return true;
    return false;
}

// camera-facing (or flat / directional / trail) sprites, two triangles each, coloured by the render infos;
// smoke leaving particles add one to the front end's smoke system
// 0x4a99f0
void FxEmitterBP_c::Render(RwCamera_fx* cam, int a1, float brightness, bool heatHazePass) {
    bool heatHaze = HasHeatHaze(m_infos);
    if (heatHazePass) {
        if (field_3d)
            RenderHeatHaze(cam, a1, brightness);
        return;
    }
    if (heatHaze) {
        if (m_particles.GetCount() > 0)
            gFxManager.field_b8 = 1; // a heat haze pass is needed
        return;
    }
    if (m_particles.GetCount() == 0)
        return;
    void* curRaster = *(void**)m_textures[0];
    if (m_particles.GetCount() == 0)
        return;
    RwRenderStateSet(0xc, m_bAlphaOn);
    if (m_bAlphaOn) {
        RwRenderStateSet(10, gFxBlendModes_9157dc[(signed char)m_nSrcBlendId]);
        RwRenderStateSet(11, gFxBlendModes_9157dc[(signed char)m_nDstBlendId]);
    } else {
        RwRenderStateSet(10, gFxBlendModes_9157dc[1]);
        RwRenderStateSet(11, gFxBlendModes_9157dc[0]);
    }
    FxRenderBegin(curRaster, 0, 1);
    RwMatrix_fx* camMat = &cam->parent->modelling; // the camera frame's matrix
    CFxRenderValues rv;
    CVector pos;
    CVector up, right, at;
    // Separate camera vectors keep the two normalization calls independent for MSVC.
    CVector toCam1, toCam2;
    void* raster;
    for (CFxParticle* p = (CFxParticle*)m_particles.head; p; p = (CFxParticle*)p->next) {
        CVector trail;
        if (p->m_local) {
            RwMatrix_fx* m = gFxManager.FxRwMatrixCreate();
            p->m_system->GetCompositeMatrix(m);
            RwV3dTransformPoints(&pos, &p->m_pos, 1, m);
            gFxManager.FxRwMatrixDestroy(m);
        } else
            pos = p->m_pos;

        float ratio = p->m_time / p->m_life;
        m_infos.ProcessRender(p->m_system->m_time, ratio, 0.0f, p->m_system->m_bp->m_fLength, 0, &rv);
        if (rv.m_smoke > -1) {
            float lo = -rv.m_smokeVals[4];
            float range = rv.m_smokeVals[4];
            float r = rand() / 32767.0;
            float f = (range - lo) * r + lo;
            f /= 255.0;
            CFxPrtMult mult;
            mult.m_mult[0] = f + rv.m_smokeVals[0] / 255.0 > 1.0 ? 1.0 : f + rv.m_smokeVals[0] / 255.0;
            if (0.0f > mult.m_mult[0])
                mult.m_mult[0] = 0.0f;
            mult.m_mult[1] = rv.m_smokeVals[1] / 255.0 + f > 1.0 ? 1.0 : rv.m_smokeVals[1] / 255.0 + f;
            if (0.0f > mult.m_mult[1])
                mult.m_mult[1] = 0.0f;
            mult.m_mult[2] = 1.0 < rv.m_smokeVals[2] / 255.0 + f ? 1.0 : rv.m_smokeVals[2] / 255.0 + f;
            if (0.0f > mult.m_mult[2])
                mult.m_mult[2] = 0.0f;
            mult.m_mult[3] = rv.m_smokeVals[3] / 255.0;
            mult.m_mult[4] = rv.m_smokeVals[5];
            mult.m_mult[5] = 1.0f;
            mult.m_life = rv.m_smokeVals[6];
            CVector spos = p->m_pos;
            CVector svel(0.0f, 0.0f, 0.0f);
            gFx.prt_smoke_huge->AddParticle(&spos, &svel, 0.0f, &mult, -1.0f, 1.2f, 0.6f, false);
        }
        RwMatrix_fx* m = gFxManager.FxRwMatrixCreate();
        m->at.z = 1.0f;
        m->flags |= 0x20003;
        m->up.y = 1.0f;
        m->right.x = 1.0f;
        m->pos.x = m->pos.y = m->pos.z = m->up.z = m->at.x = m->at.y = m->right.y = m->right.z = m->up.x = 0.0f;

        if (rv.m_trailMode > 0) {
            if (rv.m_trailMode == 2) {
#ifdef GTA_PORT
                // Port: the streak is one frame of motion (the particle's and the camera's), 5.5x shorter at 165 fps
                // (docs/fps C19). Above 30 fps both are scaled to a 30 fps frame (camera part at most 10x).
                CVector oldCam = gCamera.m_cameraMatrixOld.pos;
                if (PortK() < 1.0f) {
                    k = (50.0f / 30.0f) / 50.0f;
                    const float camMul = 1.0f / (PortK() > 0.1f ? PortK() : 0.1f);
                    oldCam.x = camMat->pos.x + (oldCam.x - camMat->pos.x) * camMul;
                    oldCam.y = camMat->pos.y + (oldCam.y - camMat->pos.y) * camMul;
                    oldCam.z = camMat->pos.z + (oldCam.z - camMat->pos.z) * camMul;
                }
                CVector rel = V3_4a9(p->m_pos.x - camMat->pos.x, p->m_pos.y - camMat->pos.y, p->m_pos.z - camMat->pos.z);
                CVector prev = V3_4a9(p->m_pos.x - k * p->m_vel.x - oldCam.x, p->m_pos.y - p->m_vel.y * k - oldCam.y,
                                      p->m_pos.z - k * p->m_vel.z - oldCam.z);
#else
#endif
                CVector rel = CVector(p->m_pos) - (const CVector&)camMat->pos;
                CVector current = p->m_pos;
                float step = (float)(gTimeStep / 50.0);
                CVector prev = current - CVector(p->m_vel) * step;
                prev -= gCamera.m_cameraMatrixOld.pos;
                trail = (rel - prev) * rv.m_trail;
            } else {
                CVector prev = p->m_pos;
                prev.x -= p->m_vel.x * rv.m_trail;
                prev.y -= p->m_vel.y * rv.m_trail;
                prev.z -= p->m_vel.z * rv.m_trail;
                trail.x = p->m_pos.x - prev.x;
                trail.y = p->m_pos.y - prev.y;
                trail.z = p->m_pos.z - prev.z;
            }
            up = trail;
            if (up.x == 0.0f && up.y == 0.0f && up.z == 0.0f)
                up.z = 1.0f;
            else
                RwV3dNormalize(&up, &up);
            CVector& toCam = toCam1;
            toCam.x = p->m_pos.x - camMat->pos.x;
            toCam.y = p->m_pos.y - camMat->pos.y;
            toCam.z = p->m_pos.z - camMat->pos.z;
            RwV3dNormalize(&toCam, &toCam);
            right.x = up.y * toCam.z - up.z * toCam.y;
            right.y = up.z * toCam.x - up.x * toCam.z;
            right.z = up.x * toCam.y - up.y * toCam.x;
            at.x = up.y * right.z - up.z * right.y;
            at.y = up.z * right.x - up.x * right.z;
            at.z = up.x * right.y - up.y * right.x;
            m->right = right;
            m->up = up;
            m->at = at;
        } else if (rv.m_hasDir) {
            if (rv.m_dirZero) {
                up = p->m_vel;
                if (up.x == 0.0f && up.y == 0.0f && up.z == 0.0f)
                    up.z = 1.0f;
            } else {
                up.x = rv.m_dir.x;
                up.y = rv.m_dir.y;
                up.z = rv.m_dir.z;
            }
            RwV3dNormalize(&up, &up);
            CVector& toCam = toCam2;
            toCam.x = pos.x - camMat->pos.x;
            toCam.y = pos.y - camMat->pos.y;
            toCam.z = pos.z - camMat->pos.z;
            RwV3dNormalize(&toCam, &toCam);
            right.x = up.y * toCam.z - up.z * toCam.y;
            right.y = up.z * toCam.x - up.x * toCam.z;
            right.z = up.x * toCam.y - up.y * toCam.x;
            at.x = up.y * right.z - up.z * right.y;
            at.y = up.z * right.x - up.x * right.z;
            at.z = up.x * right.y - up.y * right.x;
            m->right = right;
            m->up = up;
            m->at = at;
        } else if (rv.m_flat) {
            memcpy(m, rv.m_flatMatrix, sizeof(*m));
            at = ((RwMatrix_fx*)rv.m_flatMatrix)->at;
        } else {
            *m = *camMat;
            at = camMat->at;
        }
        if (p->m_fixedRot != 0xff) {
            p->m_rotation = p->m_fixedRot * 2.0f;
        }
        while (p->m_rotation < 0.0f)
            p->m_rotation += 360.0;
        while (p->m_rotation >= 360.0f)
            p->m_rotation -= 360.0;
        if (p->m_rotation > 0.0f) {
            RotateAboutAxis(&right, (CVector*)&m->right, &at, p->m_rotation * (double)(3.14159f / 180.0f));
            up.x = right.z * at.y - right.y * at.z;
            up.y = right.x * at.z - at.x * right.z;
            up.z = at.x * right.y - right.x * at.y;
        } else {
            right = m->right;
            up = m->up;
        }
        gFxManager.FxRwMatrixDestroy(m);
        rv.m_sizeX = rv.m_sizeX + rv.m_sizeXBias * (p->m_rand[0] / 255.0 - 0.5);
        rv.m_sizeY = rv.m_sizeY + rv.m_sizeYBias * (p->m_rand[1] / 255.0 - 0.5);
        if (p->m_mult[4] < 255) {
            rv.m_sizeX = p->m_mult[4] / 255.0 * rv.m_sizeX;
            rv.m_sizeY = p->m_mult[4] / 255.0 * rv.m_sizeY;
        }
        float r = rv.m_colour[0], g = rv.m_colour[1], b = rv.m_colour[2], a = rv.m_colour[3];
        if (rv.m_colourMode == 1) {
            r = r + p->m_rand[0] / 255.0 * (rv.m_colourMax[0] - r);
            g = g + p->m_rand[1] / 255.0 * (rv.m_colourMax[1] - g);
            b = b + p->m_rand[2] / 255.0 * (rv.m_colourMax[2] - b);
        } else if (rv.m_colourMode == 2) {
            float d = p->m_rand[0] * 0.0078125 - 1.0;
            d *= rv.m_bright;
            r = d + r;
            g = d + g;
            b = d + b;
            if (0.0f > r)
                r = 0.0f;
            if (0.0f > g)
                g = 0.0f;
            if (0.0f > b)
                b = 0.0f;
            if (255.0f < r)
                r = 255.0f;
            if (255.0f < g)
                g = 255.0f;
            if (255.0f < b)
                b = 255.0f;
        }
        if (p->m_mult[0] < 255)
            r = p->m_mult[0] / 255.0 * r;
        if (p->m_mult[1] < 255)
            g = p->m_mult[1] / 255.0 * g;
        if (p->m_mult[2] < 255)
            b = p->m_mult[2] / 255.0 * b;
        if (p->m_mult[3] < 255)
            a = a * (p->m_mult[3] / 255.0);
        if (rv.m_selfLit) {
            rv.m_colour[0] = (unsigned char)(int)r;
            rv.m_colour[1] = (unsigned char)(int)g;
            rv.m_colour[2] = (unsigned char)(int)b;
        } else {
            if (p->m_brightness <= 100)
                brightness = p->m_brightness * (double)0.01f;
            rv.m_colour[0] = (unsigned char)(int)(r * brightness);
            rv.m_colour[1] = (unsigned char)(int)(g * brightness);
            rv.m_colour[2] = (unsigned char)(int)(brightness * b);
        }
        rv.m_colour[3] = (unsigned char)(int)a;
        if (rv.m_animTex) {
            if (rv.m_animFrame == 1)
                raster = *(void**)m_textures[0];
            else if (rv.m_animFrame == 2) {
                if (m_textures[1])
                    raster = *(void**)m_textures[1];
                else
                    raster = *(void**)m_textures[0];
            } else if (rv.m_animFrame == 3) {
                if (m_textures[2])
                    raster = *(void**)m_textures[2];
                else
                    raster = *(void**)m_textures[0];
            } else if (rv.m_animFrame == 4) {
                if (m_textures[3])
                    raster = *(void**)m_textures[3];
                else
                    raster = *(void**)m_textures[0];
            }
        } else
            raster = *(void**)m_textures[0];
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
        CVector u0;
        u0.x = up.x * (rv.m_sizeY * rv.m_rect[0]);
        u0.y = up.y * (rv.m_sizeY * rv.m_rect[0]);
        u0.z = up.z * (rv.m_sizeY * rv.m_rect[0]);
        CVector u1;
        u1.x = up.x * (rv.m_rect[1] * rv.m_sizeY);
        u1.y = up.y * (rv.m_rect[1] * rv.m_sizeY);
        u1.z = up.z * (rv.m_rect[1] * rv.m_sizeY);
        CVector r0;
        r0.x = right.x * (rv.m_sizeX * rv.m_rect[2]);
        r0.y = right.y * (rv.m_sizeX * rv.m_rect[2]);
        r0.z = right.z * (rv.m_sizeX * rv.m_rect[2]);
        CVector r1;
        r1.x = right.x * (rv.m_rect[3] * rv.m_sizeX);
        r1.y = right.y * (rv.m_rect[3] * rv.m_sizeX);
        r1.z = right.z * (rv.m_rect[3] * rv.m_sizeX);
        FxRenderAddTri(pos.x + u0.x + r0.x, pos.y + u0.y + r0.y, pos.z + u0.z + r0.z,
                       pos.x + u1.x + r1.x, pos.y + u1.y + r1.y, pos.z + u1.z + r1.z,
                       pos.x + u0.x + r1.x, pos.y + u0.y + r1.y, pos.z + u0.z + r1.z,
                       0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f,
                       rv.m_colour[0], rv.m_colour[1], rv.m_colour[2], rv.m_colour[3],
                       rv.m_colour[0], rv.m_colour[1], rv.m_colour[2], rv.m_colour[3],
                       rv.m_colour[0], rv.m_colour[1], rv.m_colour[2], rv.m_colour[3]);
        FxRenderAddTri(pos.x + u1.x + r1.x, pos.y + u1.y + r1.y, pos.z + u1.z + r1.z,
                       pos.x + u0.x + r0.x, pos.y + u0.y + r0.y, pos.z + u0.z + r0.z,
                       pos.x + u1.x + r0.x, pos.y + u1.y + r0.y, pos.z + u1.z + r0.z,
                       1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
                       rv.m_colour[0], rv.m_colour[1], rv.m_colour[2], rv.m_colour[3],
                       rv.m_colour[0], rv.m_colour[1], rv.m_colour[2], rv.m_colour[3],
                       rv.m_colour[0], rv.m_colour[1], rv.m_colour[2], rv.m_colour[3]);
    }
    FxRenderEnd();
}
