// 0x4ab5d0-0x4af03d: FxInfo_c family ctors and Load slots.
// Boundary: unproven: objmap low confidence; one family of RTTI classes (FxInfo_c and its subclasses), CFxInfoList's
// four functions at 0x4ab5e0-0x4ab730 lead the range. The next object is src/Fx/FxInfoList.cpp (0x4af03d).
#include "FxInfo.h"
#include "ColPoint.h"
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "rw_api.h"
#include "World.h"
#ifdef GTA_PORT
#include "Timer.h" // PortK (docs/fps)
#endif
#include "FxGeometry.h"
class CEntity;
// a random unit-cube component in [-1, 1)
#define FX_RAND1() ((rand() % 10000) * 0.0002f - 1.0)
// the lookup time: the system time, or the particle's age over its life
#define FX_T() (m_flag ? sysTime : time / life)

// 0x4ab5d0 target: ??1FxInfo_c@@UAE@XZ

// 0x4ab5e0
CFxInfoList::~CFxInfoList() {}

// 0x4ab5f0
void CFxInfoList::ProcessEmission(float time, float dt, float life, bool flag, CFxEmitterValues* out) {
    out->m_count = dt * 10.0f;
    out->m_radius = 0.0f;
    out->m_sizeMin.x = 0.0f;
    out->m_sizeMin.y = 0.0f;
    out->m_sizeMin.z = 0.0f;
    out->m_sizeMax.x = 0.0f;
    out->m_sizeMax.y = 0.0f;
    out->m_sizeMax.z = 0.0f;
    out->m_speed = 0.0f;
    out->m_speedBias = 0.0f;
    out->m_dir.x = 0.0f;
    out->m_dir.y = 0.0f;
    out->m_dir.z = 1.0f;
    out->m_life = 1.0f;
    out->m_angleMin = 0.0f;
    out->m_angleMax = 0.0f;
    out->m_lifeBias = 0.0f;
    out->m_pos.x = 0.0f;
    out->m_pos.y = 0.0f;
    out->m_pos.z = 0.0f;
    out->m_rotMin = 0.0f;
    out->m_rotMax = 0.0f;
    out->m_weather[0] = 0.0f;
    out->m_weather[1] = 2.0f;
    out->m_weather[3] = 2.0f;
    out->m_weather[2] = 0.0f;
    for (int i = 0; i < field_8; i++)
        if (m_infos[i]->m_type & 0x1000)
            m_infos[i]->GetValue(time, 0.0f, dt, life, flag, out);
}

// 0x4ab6b0
void CFxInfoList::ProcessMovement(float time, float sysTime, float dt, float life, bool flag, CFxMovementValues* out) {
    out->m_rotSpeed[0] = 0.0f;
    out->m_rotSpeed[1] = 0.0f;
    out->m_rotSpeed[2] = 0.0f;
    out->m_rotSpeed[3] = 0.0f;
    out->m_float = false;
    out->m_underwater = false;
    for (int i = field_8; i < field_9; i++)
        if (m_infos[i]->m_type & 0x2000)
            m_infos[i]->GetValue(time, sysTime, dt, life, flag, out);
}

// 0x4ab730
void CFxInfoList::ProcessRender(float time, float sysTime, float dt, float life, bool flag, CFxRenderValues* out) {
    out->m_sizeX = 0.1f;
    out->m_sizeY = 0.1f;
    *(int*)out->m_colour = -1;
    out->m_sizeXBias = 0.0f;
    out->m_colourMode = 0;
    out->m_sizeYBias = 0.0f;
    out->m_heatHaze = 0;
    out->m_selfLit = 0;
    out->m_animTex = 0;
    out->m_rect[0] = 0.5f;
    out->m_trailMode = 0;
    out->m_flat = 0;
    out->m_hasDir = 0;
    out->m_dirZero = 0;
    out->m_smoke = -1;
    out->m_rect[1] = -0.5f;
    out->m_rect[3] = -0.5f;
    out->m_rect[2] = 0.5f;
    for (int i = field_9; i < m_num; i++)
        if ((m_infos[i]->m_type & 0x4000) || (m_infos[i]->m_type & 0x8000))
            m_infos[i]->GetValue(time, sysTime, dt, life, flag, out);
}

// 0x4ab810
void FxInfoEmRate_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    float from = time - dt;
    m_data.GetVal(v, time);
    CFxEmitterValues* e = (CFxEmitterValues*)out;
    if (flag) {
        e->m_count = v[0] * dt;
        return;
    }
    if (from < 0.0f) { // the window wraps over the end of the previous loop
        e->m_count = m_data.GetValWindow(0, life, -from);
        e->m_count += m_data.GetValWindow(0, time, from + dt);
    } else
        e->m_count = m_data.GetValWindow(0, time, dt);
}

// 0x4ab8d0
FxInfoEmSize_c::FxInfoEmSize_c() {
    m_type = 0x1004;
    m_data.m_numCurves = 7;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(7 * sizeof(void*), sizeof(void*));
}

// 0x4ab990
void FxInfoEmSize_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ab9b0
void FxInfoEmSize_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    m_data.GetVal(v, time);
    CFxEmitterValues* e = (CFxEmitterValues*)out;
    e->m_radius = v[0];
    e->m_sizeMin.x = v[1];
    e->m_sizeMax.x = v[2];
    e->m_sizeMin.y = v[3];
    e->m_sizeMax.y = v[4];
    e->m_sizeMin.z = v[5];
    e->m_sizeMax.z = v[6];
}

// 0x4aba00
FxInfoEmSpeed_c::FxInfoEmSpeed_c() {
    m_type = 0x1008;
    m_data.m_numCurves = 2;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(2 * sizeof(void*), sizeof(void*));
}

// 0x4abac0
void FxInfoEmSpeed_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4abae0
void FxInfoEmSpeed_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    m_data.GetVal(v, time);
    ((CFxEmitterValues*)out)->m_speed = v[0];
    ((CFxEmitterValues*)out)->m_speedBias = v[1];
}

// 0x4abb10
FxInfoEmDir_c::FxInfoEmDir_c() {
    m_type = 0x1010;
    m_data.m_numCurves = 3;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(3 * sizeof(void*), sizeof(void*));
}

// 0x4abbd0
void FxInfoEmDir_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4abbf0
void FxInfoEmDir_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    m_data.GetVal(v, time);
    ((CFxEmitterValues*)out)->m_dir.x = v[0];
    ((CFxEmitterValues*)out)->m_dir.y = v[1];
    ((CFxEmitterValues*)out)->m_dir.z = v[2];
}

// 0x4abc30
FxInfoEmAngle_c::FxInfoEmAngle_c() {
    m_type = 0x1020;
    m_data.m_numCurves = 2;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(2 * sizeof(void*), sizeof(void*));
}

// 0x4abcf0
void FxInfoEmAngle_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4abd10
void FxInfoEmAngle_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    m_data.GetVal(v, time);
    ((CFxEmitterValues*)out)->m_angleMin = v[0];
    ((CFxEmitterValues*)out)->m_angleMax = v[1];
}

// 0x4abd40
FxInfoEmLife_c::FxInfoEmLife_c() {
    m_type = 0x1040;
    m_data.m_numCurves = 2;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(2 * sizeof(void*), sizeof(void*));
}

// 0x4abe00
void FxInfoEmLife_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4abe20
void FxInfoEmLife_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    m_data.GetVal(v, time);
    ((CFxEmitterValues*)out)->m_life = v[0];
    ((CFxEmitterValues*)out)->m_lifeBias = v[1];
}

// 0x4abe50
FxInfoEmPos_c::FxInfoEmPos_c() {
    m_type = 0x1080;
    m_data.m_numCurves = 3;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(3 * sizeof(void*), sizeof(void*));
}

// 0x4abf10
void FxInfoEmPos_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4abf30
void FxInfoEmPos_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    m_data.GetVal(v, time);
    ((CFxEmitterValues*)out)->m_pos.x = v[0];
    ((CFxEmitterValues*)out)->m_pos.y = v[1];
    ((CFxEmitterValues*)out)->m_pos.z = v[2];
}

// 0x4abf70
FxInfoEmWeather_c::FxInfoEmWeather_c() {
    m_type = 0x1100;
    m_data.m_numCurves = 4;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(4 * sizeof(void*), sizeof(void*));
}

// 0x4ac030
void FxInfoEmWeather_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ac050
void FxInfoEmWeather_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    m_data.GetVal(v, time);
    ((CFxEmitterValues*)out)->m_weather[0] = v[0];
    ((CFxEmitterValues*)out)->m_weather[1] = v[1];
    ((CFxEmitterValues*)out)->m_weather[2] = v[2];
    ((CFxEmitterValues*)out)->m_weather[3] = v[3];
}

// 0x4ac090
FxInfoEmRotation_c::FxInfoEmRotation_c() {
    m_type = 0x1200;
    m_data.m_numCurves = 2;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(2 * sizeof(void*), sizeof(void*));
}

// 0x4ac150
void FxInfoEmRotation_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ac170
void FxInfoEmRotation_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    m_data.GetVal(v, time);
    ((CFxEmitterValues*)out)->m_rotMin = v[0];
    ((CFxEmitterValues*)out)->m_rotMax = v[1];
}

// 0x4ac1a0
FxInfoNoise_c::FxInfoNoise_c() {
    m_type = 0x2001;
    m_data.m_numCurves = 1;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(1 * sizeof(void*), sizeof(void*));
}

// 0x4ac260
void FxInfoNoise_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// a random push of strength curve 0 * dt, keeping the speed
// 0x4ac280
void FxInfoNoise_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    sysTime = FX_T();
    m_data.GetVal(v, sysTime);
    CVector r;
    r.x = FX_RAND1();
    r.y = FX_RAND1();
    r.z = FX_RAND1();
    RwV3dNormalize(&r, &r);
    CFxMovementValues* m = (CFxMovementValues*)out;
#ifdef GTA_PORT
    // Port: a random kick of v * dt per update is a random walk: its spread per second goes with sqrt(dt), so smoke
    // and fire swirl was ~2.3x weaker at 165 fps (docs/fps C20). Above 30 fps the kick is divided by sqrt(PortK())
    // (the same spread per second; unchanged at 30 fps or slower).
    float s = v[0] * dt;
    if (PortK() < 1.0f)
        s /= sqrtf(PortK() > 0.1f ? PortK() : 0.1f);
#else
    float s = v[0] * dt;
#endif
    r.x *= s;
    r.y *= s;
    r.z *= s;
    float speed = RwV3dLength(&m->m_vel);
    m->m_vel.x += r.x;
    m->m_vel.y += r.y;
    m->m_vel.z += r.z;
    if (RwV3dLength(&m->m_vel) > 0.0f)
        RwV3dNormalize(&m->m_vel, &m->m_vel);
    m->m_vel.x *= speed;
    m->m_vel.y *= speed;
    m->m_vel.z *= speed;
}

// 0x4ac3b0
FxInfoForce_c::FxInfoForce_c() {
    m_type = 0x2002;
    m_data.m_numCurves = 3;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(3 * sizeof(void*), sizeof(void*));
}

// 0x4ac470
void FxInfoForce_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ac490
void FxInfoForce_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    sysTime = FX_T();
    m_data.GetVal(v, sysTime);
    CFxMovementValues* m = (CFxMovementValues*)out;
    m->m_vel.x += v[0] * dt;
    m->m_vel.y += v[1] * dt;
    m->m_vel.z += v[2] * dt;
}

// 0x4ac4f0
FxInfoFriction_c::FxInfoFriction_c() {
    m_type = 0x2004;
    m_data.m_numCurves = 1;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(1 * sizeof(void*), sizeof(void*));
}

// 0x4ac5b0
void FxInfoFriction_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ac5d0
void FxInfoFriction_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    sysTime = FX_T();
    m_data.GetVal(v, sysTime);
    float f = pow(v[0], (dt * 50.0f));
    CFxMovementValues* m = (CFxMovementValues*)out;
    m->m_vel.x *= f;
    m->m_vel.y *= f;
    m->m_vel.z *= f;
}

// 0x4ac650
FxInfoAttractPt_c::FxInfoAttractPt_c() {
    m_type = 0x2008;
    m_data.m_numCurves = 4;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(4 * sizeof(void*), sizeof(void*));
}

// 0x4ac710
void FxInfoAttractPt_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// pulls towards the point curves 0..2 (beyond 0.1 of it)
// 0x4ac730
void FxInfoAttractPt_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    sysTime = FX_T();
    m_data.GetVal(v, sysTime);
    CFxMovementValues* m = (CFxMovementValues*)out;
    CVector d;
    d.x = v[0] - m->m_pos.x;
    d.y = v[1] - m->m_pos.y;
    d.z = v[2] - m->m_pos.z;
    float len = RwV3dLength(&d);
    if (len > 0.0f)
        RwV3dNormalize(&d, &d);
    if (len > 0.1f) {
        float s = v[0] * dt; // sic: the strength is curve 0 (the point's x), not curve 3
        d.x *= s;
        d.y *= s;
        d.z *= s;
        m->m_vel.x += d.x;
        m->m_vel.y += d.y;
        m->m_vel.z += d.z;
    }
}

// 0x4ac800
FxInfoAttractLine_c::FxInfoAttractLine_c() {
    m_type = 0x2010;
    m_data.m_numCurves = 7;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(7 * sizeof(void*), sizeof(void*));
}

// 0x4ac8c0
void FxInfoAttractLine_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// pulls towards the nearest point of the line curves 0..2 - 3..5, strength curve 6
// 0x4ac8e0
void FxInfoAttractLine_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    sysTime = FX_T();
    m_data.GetVal(v, sysTime);
    CFxMovementValues* m = (CFxMovementValues*)out;
    CVector a, b, p, d;
    a.x = v[0];
    a.y = v[1];
    a.z = v[2];
    b.x = v[3];
    b.y = v[4];
    b.z = v[5];
    ClosestPointOnLine(&p, &a, &b, &m->m_pos);
    d.x = p.x - m->m_pos.x;
    d.y = p.y - m->m_pos.y;
    d.z = p.z - m->m_pos.z;
    float len = RwV3dLength(&d);
    if (len > 0.0f)
        RwV3dNormalize(&d, &d);
    if (len > 0.1f) {
        float s = v[6] * dt;
        d.x *= s;
        d.y *= s;
        d.z *= s;
        m->m_vel.x += d.x;
        m->m_vel.y += d.y;
        m->m_vel.z += d.z;
    }
}

// 0x4ac9e0
FxInfoGroundCollide_c::FxInfoGroundCollide_c() {
    m_type = 0x2020;
    m_data.m_numCurves = 3;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(3 * sizeof(void*), sizeof(void*));
}

// 0x4acaa0
void FxInfoGroundCollide_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4acac0
FxInfoWind_c::FxInfoWind_c() {
    m_type = 0x2040;
    m_data.m_numCurves = 1;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(1 * sizeof(void*), sizeof(void*));
}

// 0x4acb80
void FxInfoWind_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4acba0
void FxInfoWind_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    sysTime = FX_T();
    m_data.GetVal(v, sysTime);
    CFxMovementValues* m = (CFxMovementValues*)out;
    float s = v[0] * *gFxManager.m_windStrength * dt;
    m->m_vel.x += gFxManager.m_windDir->x * s;
    m->m_vel.y += gFxManager.m_windDir->y * s;
    m->m_vel.z += gFxManager.m_windDir->z * s;
}

// 0x4acc20
FxInfoJitter_c::FxInfoJitter_c() {
    m_type = 0x2080;
    m_data.m_numCurves = 1;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(1 * sizeof(void*), sizeof(void*));
}

// 0x4acce0
void FxInfoJitter_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4acd00
void FxInfoJitter_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    sysTime = FX_T();
    m_data.GetVal(v, sysTime);
    CVector r;
    r.x = FX_RAND1();
    r.y = FX_RAND1();
    r.z = FX_RAND1();
    RwV3dNormalize(&r, &r);
#ifdef GTA_PORT
    // Port: random-walk jitter scaled to the same spread per second, as in FxInfoNoise_c (docs/fps C20).
    float s = v[0] * dt;
    if (PortK() < 1.0f)
        s /= sqrtf(PortK() > 0.1f ? PortK() : 0.1f);
#else
    float s = v[0] * dt;
#endif
    r.x *= s;
    r.y *= s;
    r.z *= s;
    CFxMovementValues* m = (CFxMovementValues*)out;
    m->m_pos.x += r.x;
    m->m_pos.y += r.y;
    m->m_pos.z += r.z;
}

// 0x4acdf0
FxInfoRotSpeed_c::FxInfoRotSpeed_c() {
    m_type = 0x2100;
    m_data.m_numCurves = 4;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(4 * sizeof(void*), sizeof(void*));
}

// 0x4aceb0
void FxInfoRotSpeed_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4aced0
void FxInfoRotSpeed_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    sysTime = FX_T();
    m_data.GetVal(v, sysTime);
    CFxMovementValues* m = (CFxMovementValues*)out;
    m->m_rotSpeed[0] = v[0];
    m->m_rotSpeed[1] = v[1];
    m->m_rotSpeed[2] = v[2];
    m->m_rotSpeed[3] = v[3];
}

// 0x4acf20
FxInfoFloat_c::FxInfoFloat_c() {
    m_type = 0x2200;
    m_data.m_numCurves = 0;
}

// 0x4acfd0
void FxInfoFloat_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4acff0
void FxInfoFloat_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    ((CFxMovementValues*)out)->m_float = true;
}

// 0x4ad000
FxInfoUnderwater_c::FxInfoUnderwater_c() {
    m_type = 0x2400;
    m_data.m_numCurves = 0;
}

// 0x4ad0b0
void FxInfoUnderwater_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ad0d0
void FxInfoUnderwater_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    ((CFxMovementValues*)out)->m_underwater = true;
}

// 0x4ad0e0
FxInfoColour_c::FxInfoColour_c() {
    m_type = 0x4001;
    m_data.m_numCurves = 4;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(4 * sizeof(void*), sizeof(void*));
}

// 0x4ad1a0
void FxInfoColour_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ad1c0
void FxInfoColour_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    sysTime = FX_T();
    m_data.GetVal(v, sysTime);
    CFxRenderValues* r = (CFxRenderValues*)out;
    r->m_colour[0] = (unsigned char)v[0];
    r->m_colour[1] = (unsigned char)v[1];
    r->m_colour[2] = (unsigned char)v[2];
    r->m_colour[3] = (unsigned char)v[3];
}

// 0x4ad280
FxInfoSize_c::FxInfoSize_c() {
    m_type = 0x4002;
    m_data.m_numCurves = 4;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(4 * sizeof(void*), sizeof(void*));
}

// 0x4ad340
void FxInfoSize_c::Load(FILE* f, int version) {
    if (version < 105)
        m_data.m_numCurves = 2;
    m_data.Load(f);
}

// 0x4ad360
void FxInfoSize_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    sysTime = FX_T();
    m_data.GetVal(v, sysTime);
    CFxRenderValues* r = (CFxRenderValues*)out;
    r->m_sizeX = v[0];
    r->m_sizeY = v[1];
    if (m_data.m_numCurves == 4) {
        r->m_sizeXBias = v[2];
        r->m_sizeYBias = v[3];
    } else {
        r->m_sizeXBias = 0.0f;
        r->m_sizeYBias = 0.0f;
    }
}

// 0x4ad3d0
FxInfoSpriteRect_c::FxInfoSpriteRect_c() {
    m_type = 0x4004;
    m_data.m_numCurves = 4;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(4 * sizeof(void*), sizeof(void*));
}

// 0x4ad490
void FxInfoSpriteRect_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ad4b0
void FxInfoSpriteRect_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    sysTime = FX_T();
    m_data.GetVal(v, sysTime);
    CFxRenderValues* r = (CFxRenderValues*)out;
    r->m_rect[0] = v[0];
    r->m_rect[1] = v[1];
    r->m_rect[2] = v[2];
    r->m_rect[3] = v[3];
}

// 0x4ad500
FxInfoHeatHaze_c::FxInfoHeatHaze_c() {
    m_type = 0x4008;
    m_data.m_numCurves = 0;
}

// 0x4ad5b0
void FxInfoHeatHaze_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ad5d0
void FxInfoHeatHaze_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    ((CFxRenderValues*)out)->m_heatHaze = 1;
}

// 0x4ad5e0
FxInfoTrail_c::FxInfoTrail_c() {
    m_type = 0x4010;
    m_data.m_numCurves = 2;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(2 * sizeof(void*), sizeof(void*));
}

// 0x4ad6a0
void FxInfoTrail_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ad6c0
void FxInfoTrail_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    sysTime = FX_T();
    m_data.GetVal(v, sysTime);
    CFxRenderValues* r = (CFxRenderValues*)out;
    r->m_trail = v[0];
    r->m_trailMode = 1;
    if (v[1] > 0.1f)
        r->m_trailMode = 2;
}

// 0x4ad720
FxInfoFlat_c::FxInfoFlat_c() {
    m_type = 0x4020;
    m_data.m_numCurves = 9;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(9 * sizeof(void*), sizeof(void*));
}

// 0x4ad7e0
void FxInfoFlat_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ad800
void FxInfoFlat_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    sysTime = FX_T();
    m_data.GetVal(v, sysTime);
    CFxRenderValues* r = (CFxRenderValues*)out;
    r->m_flatMatrix[0] = v[0];
    r->m_flatMatrix[1] = v[1];
    r->m_flat = 1;
    r->m_flatMatrix[2] = v[2];
    r->m_flatMatrix[4] = v[3];
    r->m_flatMatrix[5] = v[4];
    r->m_flatMatrix[6] = v[5];
    r->m_flatMatrix[8] = v[6];
    r->m_flatMatrix[9] = v[7];
    r->m_flatMatrix[10] = v[8];
    RwMatrixUpdate((RwMatrix *)r->m_flatMatrix);
}

// 0x4ad880
FxInfoDir_c::FxInfoDir_c() {
    m_type = 0x4040;
    m_data.m_numCurves = 3;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(3 * sizeof(void*), sizeof(void*));
}

// 0x4ad940
void FxInfoDir_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ad960
void FxInfoDir_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    sysTime = FX_T();
    m_data.GetVal(v, sysTime);
    CFxRenderValues* r = (CFxRenderValues*)out;
    r->m_dir.x = v[0];
    r->m_dir.y = v[1];
    r->m_hasDir = 1;
    r->m_dir.z = v[2];
    if (RwV3dLength(&r->m_dir) < 0.001f)
        r->m_dirZero = 1;
}

// 0x4ad9e0
FxInfoAnimTexture_c::FxInfoAnimTexture_c() {
    m_type = 0x4080;
    m_data.m_numCurves = 1;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(1 * sizeof(void*), sizeof(void*));
}

// 0x4adaa0
void FxInfoAnimTexture_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4adac0
void FxInfoAnimTexture_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    sysTime = FX_T();
    m_data.GetVal(v, sysTime);
    CFxRenderValues* r = (CFxRenderValues*)out;
    r->m_animTex = 1;
    r->m_animFrame = (int)v[0];
}

// 0x4adb10
FxInfoColourRange_c::FxInfoColourRange_c() {
    m_type = 0x4100;
    m_data.m_numCurves = 7;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(7 * sizeof(void*), sizeof(void*));
}

// 0x4adbd0
void FxInfoColourRange_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4adbf0
void FxInfoColourRange_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    sysTime = FX_T();
    m_data.GetVal(v, sysTime);
    CFxRenderValues* r = (CFxRenderValues*)out;
    r->m_colourMode = 1;
    r->m_colour[0] = (unsigned char)v[0];
    r->m_colour[1] = (unsigned char)v[2];
    r->m_colour[2] = (unsigned char)v[4];
    r->m_colour[3] = (unsigned char)v[6];
    r->m_colourMax[0] = (unsigned char)v[1];
    r->m_colourMax[1] = (unsigned char)v[3];
    r->m_colourMax[2] = (unsigned char)v[5];
}

// 0x4add20
FxInfoSelfLit_c::FxInfoSelfLit_c() {
    m_type = 0x4200;
    m_data.m_numCurves = 0;
}

// 0x4addd0
void FxInfoSelfLit_c::Load(FILE* f, int version) {
}

// 0x4adde0
void FxInfoSelfLit_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    ((CFxRenderValues*)out)->m_selfLit = 1;
}

// 0x4addf0
FxInfoColourBright_c::FxInfoColourBright_c() {
    m_type = 0x4400;
    m_data.m_numCurves = 5;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(5 * sizeof(void*), sizeof(void*));
}

// 0x4adeb0
void FxInfoColourBright_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4aded0
void FxInfoColourBright_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    sysTime = FX_T();
    m_data.GetVal(v, sysTime);
    CFxRenderValues* r = (CFxRenderValues*)out;
    r->m_colourMode = 2;
    r->m_colour[0] = (unsigned char)v[0];
    r->m_colour[1] = (unsigned char)v[1];
    r->m_colour[2] = (unsigned char)v[2];
    r->m_colour[3] = (unsigned char)v[3];
    r->m_bright = (unsigned char)v[4];
}

// 0x4adfd0
FxInfoSmoke_c::FxInfoSmoke_c() {
    m_type = 0x8001;
    m_data.m_numCurves = 8;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(8 * sizeof(void*), sizeof(void*));
}

// 0x4ae090
void FxInfoSmoke_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ae0b0
void FxInfoSmoke_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    sysTime = FX_T();
    m_data.GetVal(v, sysTime);
    CFxRenderValues* r = (CFxRenderValues*)out;
    r->m_smoke = (int)v[0];
    r->m_smokeVals[0] = v[1];
    r->m_smokeVals[1] = v[2];
    r->m_smokeVals[2] = v[3];
    r->m_smokeVals[3] = v[4];
    r->m_smokeVals[4] = v[5];
    r->m_smokeVals[5] = v[6];
    r->m_smokeVals[6] = v[7];
}

// 0x4ae130
FxInfoEmRate_c::FxInfoEmRate_c() {
    m_type = 0x1001;
    m_data.m_numCurves = 1;
    m_data.m_values = (void**)gFxManager.m_pool.GetMem(1 * sizeof(void*), sizeof(void*));
}

// 0x4ab7f0
void FxInfoEmRate_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ae1f0 target: ??_GFxInfoEmRate_c@@UAEPAXI@Z

// 0x4ae250 target: ??_GFxInfoEmSize_c@@UAEPAXI@Z

// 0x4ae2b0 target: ??_GFxInfoEmSpeed_c@@UAEPAXI@Z

// 0x4ae310 target: ??_GFxInfoEmDir_c@@UAEPAXI@Z

// 0x4ae370 target: ??_GFxInfoEmAngle_c@@UAEPAXI@Z

// 0x4ae3d0 target: ??_GFxInfoEmLife_c@@UAEPAXI@Z

// 0x4ae430 target: ??_GFxInfoEmPos_c@@UAEPAXI@Z

// 0x4ae490 target: ??_GFxInfoEmWeather_c@@UAEPAXI@Z

// 0x4ae4f0 target: ??_GFxInfoEmRotation_c@@UAEPAXI@Z

// 0x4ae550 target: ??_GFxInfoNoise_c@@UAEPAXI@Z

// 0x4ae5b0 target: ??_GFxInfoForce_c@@UAEPAXI@Z

// 0x4ae610 target: ??_GFxInfoFriction_c@@UAEPAXI@Z

// 0x4ae670 target: ??_GFxInfoAttractPt_c@@UAEPAXI@Z

// 0x4ae6d0 target: ??_GFxInfoAttractLine_c@@UAEPAXI@Z

// 0x4ae730 target: ??_GFxInfoGroundCollide_c@@UAEPAXI@Z

// bounces off the ground below (vertical line test, buildings only): reflected by curve 0, a random
// spread of curve 2 * dt * 5, scaled by curve 1, the particle put on the ground
// 0x4ae790
void FxInfoGroundCollide_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    sysTime = FX_T();
    CFxMovementValues* m = (CFxMovementValues*)out;
    CVector start = m->m_pos;
    CColPoint colPoint;
    CEntity* hit;
    if (!ProcessVerticalLine(&start, start.z - m->m_vel.z, &colPoint, &hit, true, false, false, false, false, false, 0))
        return;
    float groundZ = colPoint.point.z;
    CVector n = colPoint.normal;
    if (start.z < groundZ || !(m->m_pos.z < groundZ))
        return;
    m_data.GetVal(v, sysTime);
    CVector d = m->m_vel;
    float k = (n.x * d.x + n.y * d.y + n.z * d.z) * 2 * v[0];
    float keep = v[1];
    d.x = d.x - n.x * k;
    d.y = d.y - n.y * k;
    d.z = d.z - n.z * k;
    CVector r;
    r.x = FX_RAND1();
    r.y = FX_RAND1();
    r.z = FX_RAND1();
    RwV3dNormalize(&r, &r);
    float s = v[2] * dt * 5.0f;
    r.x *= s;
    r.y *= s;
    r.z *= s;
    float speed = RwV3dLength(&d);
    d.x += r.x;
    d.y += r.y;
    d.z += r.z;
    RwV3dNormalize(&d, &d);
    d.x *= speed;
    d.y *= speed;
    d.z *= speed;
    m->m_vel.x = keep * d.x;
    m->m_vel.y = keep * d.y;
    m->m_vel.z = keep * d.z;
    m->m_pos.z = groundZ;
}

// 0x4ae9e0 target: ??_GFxInfoWind_c@@UAEPAXI@Z

// 0x4aea40 target: ??_GFxInfoJitter_c@@UAEPAXI@Z

// 0x4aeaa0 target: ??_GFxInfoRotSpeed_c@@UAEPAXI@Z

// 0x4aeb00 target: ??_GFxInfoFloat_c@@UAEPAXI@Z

// 0x4aeb60 target: ??_GFxInfoUnderwater_c@@UAEPAXI@Z

// 0x4aebc0 target: ??_GFxInfoColour_c@@UAEPAXI@Z

// 0x4aec20 target: ??_GFxInfoSize_c@@UAEPAXI@Z

// 0x4aec80 target: ??_GFxInfoSpriteRect_c@@UAEPAXI@Z

// 0x4aece0 target: ??_GFxInfoHeatHaze_c@@UAEPAXI@Z

// 0x4aed40 target: ??_GFxInfoTrail_c@@UAEPAXI@Z

// 0x4aeda0 target: ??_GFxInfoFlat_c@@UAEPAXI@Z

// 0x4aee00 target: ??_GFxInfoDir_c@@UAEPAXI@Z

// 0x4aee60 target: ??_GFxInfoAnimTexture_c@@UAEPAXI@Z

// 0x4aeec0 target: ??_GFxInfoColourRange_c@@UAEPAXI@Z

// 0x4aef20 target: ??_GFxInfoSelfLit_c@@UAEPAXI@Z

// 0x4aef80 target: ??_GFxInfoColourBright_c@@UAEPAXI@Z

// 0x4aefe0 target: ??_GFxInfoSmoke_c@@UAEPAXI@Z

// The out-of-line dtors below are the implicit ones (emitted next to each class's ctor; unreferenced in the original:
// only the scalar deleting dtors above run).
// 0x4ab940 target: ??1FxInfoEmSize_c@@UAE@XZ

// 0x4aba70 target: ??1FxInfoEmSpeed_c@@UAE@XZ

// 0x4abb80 target: ??1FxInfoEmDir_c@@UAE@XZ

// 0x4abca0 target: ??1FxInfoEmAngle_c@@UAE@XZ

// 0x4abdb0 target: ??1FxInfoEmLife_c@@UAE@XZ

// 0x4abec0 target: ??1FxInfoEmPos_c@@UAE@XZ

// 0x4abfe0 target: ??1FxInfoEmWeather_c@@UAE@XZ

// 0x4ac100 target: ??1FxInfoEmRotation_c@@UAE@XZ

// 0x4ac210 target: ??1FxInfoNoise_c@@UAE@XZ

// 0x4ac420 target: ??1FxInfoForce_c@@UAE@XZ

// 0x4ac560 target: ??1FxInfoFriction_c@@UAE@XZ

// 0x4ac6c0 target: ??1FxInfoAttractPt_c@@UAE@XZ

// 0x4ac870 target: ??1FxInfoAttractLine_c@@UAE@XZ

// 0x4aca50 target: ??1FxInfoGroundCollide_c@@UAE@XZ

// 0x4acb30 target: ??1FxInfoWind_c@@UAE@XZ

// 0x4acc90 target: ??1FxInfoJitter_c@@UAE@XZ

// 0x4ace60 target: ??1FxInfoRotSpeed_c@@UAE@XZ

// 0x4acf80 target: ??1FxInfoFloat_c@@UAE@XZ

// 0x4ad060 target: ??1FxInfoUnderwater_c@@UAE@XZ

// 0x4ad150 target: ??1FxInfoColour_c@@UAE@XZ

// 0x4ad2f0 target: ??1FxInfoSize_c@@UAE@XZ

// 0x4ad440 target: ??1FxInfoSpriteRect_c@@UAE@XZ

// 0x4ad560 target: ??1FxInfoHeatHaze_c@@UAE@XZ

// 0x4ad650 target: ??1FxInfoTrail_c@@UAE@XZ

// 0x4ad790 target: ??1FxInfoFlat_c@@UAE@XZ

// 0x4ad8f0 target: ??1FxInfoDir_c@@UAE@XZ

// 0x4ada50 target: ??1FxInfoAnimTexture_c@@UAE@XZ

// 0x4adb80 target: ??1FxInfoColourRange_c@@UAE@XZ

// 0x4add80 target: ??1FxInfoSelfLit_c@@UAE@XZ

// 0x4ade60 target: ??1FxInfoColourBright_c@@UAE@XZ

// 0x4ae040 target: ??1FxInfoSmoke_c@@UAE@XZ

// 0x4ae1a0 target: ??1FxInfoEmRate_c@@UAE@XZ
