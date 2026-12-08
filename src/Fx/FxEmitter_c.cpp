// FxEmitterBP_c and FxEmitter_c at 0x4a81e0-0x4a958f (ctor, operator new, heat haze render, particle alloc, Init/Reset).
// Boundary: unproven: the three files split one address run by class (see FxEmitterBP_c.cpp, FxEmitterParticles.cpp).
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

// 0x4a81e0
FxEmitterBP_c::FxEmitterBP_c() { m_type = 0; }

// 0x4a8210 target: ??2FxEmitterBP_c@@SAPAXI@Z
void* FxEmitterBP_c::operator new(size_t size) { return gFxManager.m_pool.GetMem(size, sizeof(void*)); }

int gFxBlendModes_9157dc[11] = { // 0x9157dc RwBlendFunction by the prim's src/dst blend index (11 entries: an RTTI type descriptor follows at 0x915808)
    rwBLENDZERO, rwBLENDONE, rwBLENDSRCCOLOR, rwBLENDINVSRCCOLOR, rwBLENDSRCALPHA, rwBLENDINVSRCALPHA,
    rwBLENDDESTALPHA, rwBLENDINVDESTALPHA, rwBLENDDESTCOLOR, rwBLENDINVDESTCOLOR, rwBLENDSRCALPHASAT,
};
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
static inline float Clamp01_4a9(float v) {
    if (1.0f < v)
        v = 1.0f;
    if (v < 0.0f)
        v = 0.0f;
    return v;
}
// the heat haze prims: the same sprites (no trails), colour black with the info's alpha
// 0x4a8260
void FxEmitterBP_c::RenderHeatHaze(RwCamera_fx* cam, int a1, float brightness) {
    if (m_particles.count == 0)
        return;
    void* curRaster = *(void**)m_textures[0];
    if (m_particles.count == 0)
        return;
    RwRenderStateSet(0xc, 1);
    RwRenderStateSet(10, 5);
    RwRenderStateSet(0xb, 2);
    FxRenderBegin(curRaster, 0, 1);
    RwMatrix_fx* camMat = &cam->parent->modelling;
    void* raster;
    for (CFxParticle* p = (CFxParticle*)m_particles.head; p; p = (CFxParticle*)p->next) {
        CVector pos;
        if (p->m_local) {
            RwMatrix_fx* lm = gFxManager.FxRwMatrixCreate();
            p->m_system->GetCompositeMatrix(lm);
            RwV3dTransformPoints(&pos, &p->m_pos, 1, lm);
            gFxManager.FxRwMatrixDestroy(lm);
        } else
            pos = p->m_pos;
        float ratio = p->m_time / p->m_life;
        CFxRenderValues rv;
        m_infos.ProcessRender(p->m_system->m_time, ratio, 0.0f, p->m_system->m_bp->m_fLength, 0, &rv);
        RwMatrix_fx* m = gFxManager.FxRwMatrixCreate();
        m->at.z = 1.0f;
        m->flags |= 0x20003;
        m->up.y = 1.0f;
        m->right.x = 1.0f;
        m->up.x = m->right.z = m->right.y = m->at.y = m->at.x = m->up.z = m->pos.z = m->pos.y = m->pos.x = 0.0f;
        CVector at;
        if (!rv.m_hasDir) {
            RwMatrix_fx* src = rv.m_flat ? (RwMatrix_fx*)rv.m_flatMatrix : camMat; // the flat matrix is an RwMatrix (16 words, see FxInfo.h)
            memcpy(m, src, sizeof(RwMatrix_fx));
            at = V3_4a9(src->at.x, src->at.y, src->at.z);
        } else {
            CVector dir = rv.m_dirZero ? p->m_vel : rv.m_dir;
            RwV3dNormalize(&dir, &dir);
            CVector toCam = V3_4a9(pos.x - camMat->pos.x, pos.y - camMat->pos.y, pos.z - camMat->pos.z);
            RwV3dNormalize(&toCam, &toCam);
            CVector right = V3_4a9(dir.y * toCam.z - dir.z * toCam.y, toCam.x * dir.z - dir.x * toCam.z,
                                   dir.x * toCam.y - toCam.x * dir.y);
            m->right.x = right.x;
            m->right.y = right.y;
            m->right.z = right.z;
            m->up.x = dir.x;
            at = V3_4a9(right.z * dir.y - right.y * dir.z, right.x * dir.z - dir.x * right.z, right.y * dir.x - dir.y * right.x);
            m->up.y = dir.y;
            m->up.z = dir.z;
            m->at.x = at.x;
            m->at.y = at.y;
            m->at.z = at.z;
        }
        if (p->m_fixedRot != 0xff) {
            int r = p->m_fixedRot;
            p->m_rotation = (float)r + (float)r;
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
            right = V3_4a9(m->right.x, m->right.y, m->right.z);
            up = V3_4a9(m->up.x, m->up.y, m->up.z);
        } else {
            Func_4a8030(&right, (CVector*)m, &at, p->m_rotation * 0.017453279f);
            up = V3_4a9(right.z * at.y - right.y * at.z, right.x * at.z - at.x * right.z, at.x * right.y - right.x * at.y);
        }
        gFxManager.FxRwMatrixDestroy(m);
        rv.m_sizeX = rv.m_sizeX + rv.m_sizeXBias * (p->m_rand[0] / 255.0f - 0.5);
        rv.m_sizeY = rv.m_sizeY + rv.m_sizeYBias * ((int)p->m_rand[1] / 255.0f - 0.5);
        if (p->m_mult[4] != 0xff) {
            rv.m_sizeX = p->m_mult[4] / 255.0f * rv.m_sizeX;
            rv.m_sizeY = (int)p->m_mult[4] / 255.0f * rv.m_sizeY;
        }
        rv.m_colour[0] = 0;
        rv.m_colour[1] = 0;
        rv.m_colour[2] = 0;
        if (!rv.m_animTex || rv.m_animFrame == 1)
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
            FxRenderBegin(raster, 0, 1); // inlined in the original
        }
        unsigned char cr = rv.m_colour[0], cg = rv.m_colour[1], cb = rv.m_colour[2], ca = rv.m_colour[3];
        float h0 = rv.m_sizeY * rv.m_rect[0];
        CVector u0 = V3_4a9(right.x * 0.0f + up.x * h0, up.y * h0, up.z * h0);
        float h1 = rv.m_rect[1] * rv.m_sizeY;
        CVector u1 = V3_4a9(up.x * h1, up.y * h1, h1 * up.z);
        float w0 = rv.m_sizeX * rv.m_rect[2];
        CVector r0 = V3_4a9(right.x * w0, right.y * w0, right.z * w0);
        float w1 = rv.m_rect[3] * rv.m_sizeX;
        CVector r1 = V3_4a9(right.x * w1, right.y * w1, w1 * right.z);
        FxRenderAddTri(u0.x + pos.x + r0.x, r0.y + u0.y + pos.y, r0.z + pos.z + u0.z,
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

bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
// ages and moves a particle by the movement infos; true when it died (age, or the water rules)
// 0x4a8a50
bool FxEmitterBP_c::UpdateParticle(float dt, CFxParticle* p) {
    CFxSystem* sys = p->m_system;
    dt = sys->m_timeMult / 1000.0 * dt;
    float t = p->m_time + dt;
    p->m_time = t;
    if (p->m_life <= t)
        return true;
    p->m_pos.x = dt * p->m_vel.x + p->m_pos.x;
    p->m_pos.y = p->m_vel.y * dt + p->m_pos.y;
    p->m_pos.z = p->m_vel.z * dt + p->m_pos.z;
    CFxMovementValues mv;
    mv.m_pos = p->m_pos;
    mv.m_vel = p->m_vel;
    float ratio = t / p->m_life;
    m_infos.ProcessMovement(sys->m_time, ratio, dt, sys->m_bp->m_fLength, 0, &mv);
    p->m_pos = mv.m_pos;
    p->m_vel = mv.m_vel;
    if (mv.m_float || mv.m_underwater) {
        float level;
        bool found = GetWaterLevel(p->m_pos.x, p->m_pos.y, p->m_pos.z, &level, true, 0);
        if (mv.m_float && found && p->m_pos.z < level)
            p->m_pos.z = level;
        if (mv.m_underwater) {
            if (!found)
                return true;
            if (level < p->m_pos.z)
                return true;
        }
    }
    if ((0.0f < mv.m_rotSpeed[0] || 0.0f < mv.m_rotSpeed[1]) && (0.0f < mv.m_rotSpeed[2] || 0.0f < mv.m_rotSpeed[3])) {
        unsigned char r = p->m_rand[0];
        if (r < 0x80) {
            p->m_rotation = p->m_mult[5] * (mv.m_rotSpeed[0] + r * (1.0f / 128.0f) * (mv.m_rotSpeed[1] - mv.m_rotSpeed[0])) * dt / 255.0f + p->m_rotation;
            return false;
        }
        p->m_rotation = p->m_rotation - p->m_mult[5] * ((r - 128.0f) * (1.0f / 128.0f) * (mv.m_rotSpeed[3] - mv.m_rotSpeed[2]) + mv.m_rotSpeed[2]) * dt / 255.0f;
        return false;
    }
    if (0.0f < mv.m_rotSpeed[0] || 0.0f < mv.m_rotSpeed[1]) {
        p->m_rotation = p->m_mult[5] * (p->m_rand[0] / 255.0f * (mv.m_rotSpeed[1] - mv.m_rotSpeed[0]) + mv.m_rotSpeed[0]) * dt / 255.0f + p->m_rotation;
        return false;
    }
    if (mv.m_rotSpeed[2] <= 0.0f && mv.m_rotSpeed[3] <= 0.0f)
        return false;
    p->m_rotation = p->m_rotation - p->m_mult[5] * (p->m_rand[0] / 255.0f * (mv.m_rotSpeed[3] - mv.m_rotSpeed[2]) + mv.m_rotSpeed[2]) * dt / 255.0f;
    return false;
}

// 0x4a8db0
bool FxPrimBP_c::HasInfo(int type) {
    for (int i = 0; i < m_infos.m_num; i++)
        if (m_infos.m_infos[i]->m_type == type)
            return true;
    return false;
}

// 0x4a8df0
bool FxEmitterBP_c::FreeAParticle(CFxSystem* sys) {
    for (CFxParticle* p = (CFxParticle*)m_particles.head; p; p = (CFxParticle*)p->next)
        if (p->m_system == sys) {
            m_particles.Remove((CListLink*)p);
            gFxManager.ReturnParticle(p);
            return true;
        }
    return false;
}

// 0x4a8e30
bool FxEmitter_c::Init(FxPrimBP_c* bp, CFxSystem* sys) {
    m_bp = bp;
    m_system = sys;
    m_emitted = 0.0f;
    return true;
}

// 0x4a8e50
void FxEmitter_c::Reset() { m_emitted = 0.0f; }

extern float gSinTable_c40ef0[256];                                                 // 0xc40ef0: sin(i * 2pi / 256)
void Func_4a7f20(CVector* out, CVector* in, CVector* dir);                          // 0x4a7f20 in into the frame around dir
static inline float Rand01_4a8() { return (rand() % 10000) * 0.0001f + 0.0f; }
static inline float RandPm1_4a8() { return (rand() % 10000) * 0.0002f - 1.0f; }
// 0x4a8e60
CFxParticle* FxEmitter_c::CreateParticle(CFxEmitterValues* ev, RwMatrix_fx* mat, CVector* vel, float time, CFxPrtMult* mult, float brightness, bool local) {
    CFxParticle* p = gFxManager.GetParticle(false);
    if (!p) {
        if (!m_system->field_62_b5)
            return 0;
        gFxManager.FreeUpParticle();
        p = gFxManager.GetParticle(false);
        if (!p)
            return 0;
    }
    p->m_life = (RandPm1_4a8() * ev->m_lifeBias + ev->m_life) * mult->m_life;
    p->m_time = 0.0f;
    p->m_system = m_system;
    for (int i = 0; i < 5; i++)
        p->m_mult[i] = (unsigned char)(mult->m_mult[i] * 255.0f);
    p->m_local = local;
    p->m_mult[5] = (unsigned char)(255.0f * mult->m_mult[5]);
    for (int i = 0; i < 3; i++)
        p->m_rand[i] = (unsigned char)((rand() % 10000) * 0.0001 * 255.0 + 0.0);
    p->m_brightness = (unsigned char)(brightness * 100.0f);
    p->m_fixedRot = 0xff;
    p->m_rotation = (ev->m_rotMax - ev->m_rotMin) * Rand01_4a8() + ev->m_rotMin;
    if (p->m_local)
        m_bp->GetRwMatrix(mat);
    float x, y, z;
    if (fabs(ev->m_radius) < 0.001f) {
        x = (ev->m_sizeMax.x - ev->m_sizeMin.x) * Rand01_4a8() + ev->m_sizeMin.x;
        y = (ev->m_sizeMax.y - ev->m_sizeMin.y) * Rand01_4a8() + ev->m_sizeMin.y;
        z = (ev->m_sizeMax.z - ev->m_sizeMin.z) * Rand01_4a8() + ev->m_sizeMin.z;
    } else {
        float rx = RandPm1_4a8();
        float ry = RandPm1_4a8();
        float rz = RandPm1_4a8();
        float inv = 1.0f / (float)sqrt(ry * ry + rx * rx + rz * rz);
        float f = ev->m_radius >= 0.0f ? Rand01_4a8() * inv : inv;
        f = f * ev->m_radius;
        x = f * rx;
        y = f * ry;
        z = f * rz;
    }
    x = ev->m_pos.x + x;
    y = ev->m_pos.y + y;
    z = ev->m_pos.z + z;
    p->m_pos.x = mat->pos.x + x * mat->right.x + y * mat->up.x + z * mat->at.x;
    p->m_pos.y = mat->at.y * z + mat->up.y * y + mat->right.y * x + mat->pos.y;
    p->m_pos.z = z * mat->at.z + mat->pos.z + mat->right.z * x + mat->up.z * y;
    if (!vel) {
        float b = (Rand01_4a8() * 6.2831802f * 256.0f) / TWO_PI;
        float a0 = ev->m_angleMin * 0.017453279f;
        float a = (((rand() % 10000) * 0.0001f * (ev->m_angleMax * 0.017453279f - a0) + a0) * 256.0f) / TWO_PI;
        int ia = (unsigned char)a; // table index: low byte (the original stores it through an unsigned char: inline fistp)
        CVector d;
        d.x = gSinTable_c40ef0[ia] * gSinTable_c40ef0[(unsigned char)(b + 64.0f)];
        d.y = gSinTable_c40ef0[(unsigned char)(a + 64.0f)];
        d.z = gSinTable_c40ef0[ia] * gSinTable_c40ef0[(unsigned char)b];
        CVector axis;
        if (ev->m_dir.x <= 10.0f) {
            axis = ev->m_dir;
            RwV3dNormalize(&axis, &axis);
        } else
            axis = p->m_pos;
        CVector waxis;
        RwV3dTransformVectors(&waxis, &axis, 1, mat);
        CVector v;
        Func_4a7f20(&v, &d, &waxis);
        float speed = RandPm1_4a8() * ev->m_speedBias + ev->m_speed;
        p->m_vel.x = speed * v.x;
        p->m_vel.y = v.y * speed;
        p->m_vel.z = speed * v.z;
    } else
        p->m_vel = *vel;
    p->m_vel.x = m_system->m_velocity.x + p->m_vel.x;
    p->m_vel.y = m_system->m_velocity.y + p->m_vel.y;
    p->m_vel.z = m_system->m_velocity.z + p->m_vel.z;
    ((FxEmitterBP_c*)m_bp)->UpdateParticle(time, p);
    m_bp->m_particles.AddToFront((CListLink*)p);
    return p;
}


// 0x4a9590 target: ??_GFxEmitterBP_c@@UAEPAXI@Z
