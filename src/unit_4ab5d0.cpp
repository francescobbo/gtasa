// units.txt row 0x4ab5d0-0x4af03d: FxInfo_c family ctors and Load slots.
#include "FxInfo.h"
#include <stdlib.h>
#include <math.h>
#include <string.h>
float RwV3dNormalize(CVector* out, const CVector* in);                     // 0x8221c0 (RenderWare)
float RwV3dLength(const CVector* v);                                       // 0x8222d0 (RenderWare)
void RwMatrixUpdate_8260c0(float* m);                                      // 0x8260c0 (RenderWare)
void ClosestPointOnLine(CVector* out, CVector* a, CVector* b, CVector* p); // 0x4ab500 (unit_4ab0fb)
class CEntity;
bool ProcessVerticalLine(CVector* pos, float zStop, void* colPoint, CEntity** hit, bool buildings, bool vehicles,
                         bool peds, bool objects, bool dummies, bool seeThrough, int* poly); // 0x5807f0 vertical line test
extern CVector* gFxWindDir_b1267c;                                                           // 0xb1267c the effects manager's wind direction
extern float* gFxWindStrength_b12680;                                                        // 0xb12680 and strength
// a random unit-cube component in [-1, 1)
#define FX_RAND1() ((rand() % 10000) * 0.0002f - 1.0)
// the lookup time: the system time, or the particle's age over its life
#define FX_T() (m_flag ? sysTime : time / life)

// 0x4ab5d0 target: ??1FxInfo_c@@UAE@XZ

// 0x4ab5e0
void Func_4ab5e0() {}

// 0x4ab5f0
void CFxInfoList::ProcessEmission(float time, float dt, float life, bool flag, FxEmissionInfo* out) {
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
void CFxInfoList::ProcessMovement(float time, float sysTime, float dt, float life, bool flag, FxMovementInfo* out) {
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
void CFxInfoList::ProcessRender(float time, float sysTime, float dt, float life, bool flag, FxRenderInfo* out) {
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
        if (m_infos[i]->m_type & 0xc000)
            m_infos[i]->GetValue(time, sysTime, dt, life, flag, out);
}

// 0x4ab810
void FxInfoEmRate_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    float from = time - dt;
    m_data.GetVal(v, time);
    FxEmissionInfo* e = (FxEmissionInfo*)out;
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
    m_data.m_values = (void**)g_b126fc.GetMem(7 * 4, 4);
}

// 0x4ab990
void FxInfoEmSize_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ab9b0
void FxInfoEmSize_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    m_data.GetVal(v, time);
    FxEmissionInfo* e = (FxEmissionInfo*)out;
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
    m_data.m_values = (void**)g_b126fc.GetMem(2 * 4, 4);
}

// 0x4abac0
void FxInfoEmSpeed_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4abae0
void FxInfoEmSpeed_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    m_data.GetVal(v, time);
    ((FxEmissionInfo*)out)->m_speed = v[0];
    ((FxEmissionInfo*)out)->m_speedBias = v[1];
}

// 0x4abb10
FxInfoEmDir_c::FxInfoEmDir_c() {
    m_type = 0x1010;
    m_data.m_numCurves = 3;
    m_data.m_values = (void**)g_b126fc.GetMem(3 * 4, 4);
}

// 0x4abbd0
void FxInfoEmDir_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4abbf0
void FxInfoEmDir_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    m_data.GetVal(v, time);
    ((FxEmissionInfo*)out)->m_dir.x = v[0];
    ((FxEmissionInfo*)out)->m_dir.y = v[1];
    ((FxEmissionInfo*)out)->m_dir.z = v[2];
}

// 0x4abc30
FxInfoEmAngle_c::FxInfoEmAngle_c() {
    m_type = 0x1020;
    m_data.m_numCurves = 2;
    m_data.m_values = (void**)g_b126fc.GetMem(2 * 4, 4);
}

// 0x4abcf0
void FxInfoEmAngle_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4abd10
void FxInfoEmAngle_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    m_data.GetVal(v, time);
    ((FxEmissionInfo*)out)->m_angleMin = v[0];
    ((FxEmissionInfo*)out)->m_angleMax = v[1];
}

// 0x4abd40
FxInfoEmLife_c::FxInfoEmLife_c() {
    m_type = 0x1040;
    m_data.m_numCurves = 2;
    m_data.m_values = (void**)g_b126fc.GetMem(2 * 4, 4);
}

// 0x4abe00
void FxInfoEmLife_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4abe20
void FxInfoEmLife_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    m_data.GetVal(v, time);
    ((FxEmissionInfo*)out)->m_life = v[0];
    ((FxEmissionInfo*)out)->m_lifeBias = v[1];
}

// 0x4abe50
FxInfoEmPos_c::FxInfoEmPos_c() {
    m_type = 0x1080;
    m_data.m_numCurves = 3;
    m_data.m_values = (void**)g_b126fc.GetMem(3 * 4, 4);
}

// 0x4abf10
void FxInfoEmPos_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4abf30
void FxInfoEmPos_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    m_data.GetVal(v, time);
    ((FxEmissionInfo*)out)->m_pos.x = v[0];
    ((FxEmissionInfo*)out)->m_pos.y = v[1];
    ((FxEmissionInfo*)out)->m_pos.z = v[2];
}

// 0x4abf70
FxInfoEmWeather_c::FxInfoEmWeather_c() {
    m_type = 0x1100;
    m_data.m_numCurves = 4;
    m_data.m_values = (void**)g_b126fc.GetMem(4 * 4, 4);
}

// 0x4ac030
void FxInfoEmWeather_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ac050
void FxInfoEmWeather_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    m_data.GetVal(v, time);
    ((FxEmissionInfo*)out)->m_weather[0] = v[0];
    ((FxEmissionInfo*)out)->m_weather[1] = v[1];
    ((FxEmissionInfo*)out)->m_weather[2] = v[2];
    ((FxEmissionInfo*)out)->m_weather[3] = v[3];
}

// 0x4ac090
FxInfoEmRotation_c::FxInfoEmRotation_c() {
    m_type = 0x1200;
    m_data.m_numCurves = 2;
    m_data.m_values = (void**)g_b126fc.GetMem(2 * 4, 4);
}

// 0x4ac150
void FxInfoEmRotation_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ac170
void FxInfoEmRotation_c::GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) {
    float v[16];
    m_data.GetVal(v, time);
    ((FxEmissionInfo*)out)->m_rotMin = v[0];
    ((FxEmissionInfo*)out)->m_rotMax = v[1];
}

// 0x4ac1a0
FxInfoNoise_c::FxInfoNoise_c() {
    m_type = 0x2001;
    m_data.m_numCurves = 1;
    m_data.m_values = (void**)g_b126fc.GetMem(1 * 4, 4);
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
    FxMovementInfo* m = (FxMovementInfo*)out;
    float s = v[0] * dt;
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
    m_data.m_values = (void**)g_b126fc.GetMem(3 * 4, 4);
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
    FxMovementInfo* m = (FxMovementInfo*)out;
    m->m_vel.x += v[0] * dt;
    m->m_vel.y += v[1] * dt;
    m->m_vel.z += v[2] * dt;
}

// 0x4ac4f0
FxInfoFriction_c::FxInfoFriction_c() {
    m_type = 0x2004;
    m_data.m_numCurves = 1;
    m_data.m_values = (void**)g_b126fc.GetMem(1 * 4, 4);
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
    float f = (float)pow(v[0], (float)(dt * 50.0f));
    FxMovementInfo* m = (FxMovementInfo*)out;
    m->m_vel.x *= f;
    m->m_vel.y *= f;
    m->m_vel.z *= f;
}

// 0x4ac650
FxInfoAttractPt_c::FxInfoAttractPt_c() {
    m_type = 0x2008;
    m_data.m_numCurves = 4;
    m_data.m_values = (void**)g_b126fc.GetMem(4 * 4, 4);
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
    FxMovementInfo* m = (FxMovementInfo*)out;
    CVector d;
    d.x = v[0] - m->m_pos.x;
    d.y = v[1] - m->m_pos.y;
    d.z = v[2] - m->m_pos.z;
    float len = RwV3dLength(&d);
    if (0.0f < len)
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
    m_data.m_values = (void**)g_b126fc.GetMem(7 * 4, 4);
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
    FxMovementInfo* m = (FxMovementInfo*)out;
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
    if (0.0f < len)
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
    m_data.m_values = (void**)g_b126fc.GetMem(3 * 4, 4);
}

// 0x4acaa0
void FxInfoGroundCollide_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4acac0
FxInfoWind_c::FxInfoWind_c() {
    m_type = 0x2040;
    m_data.m_numCurves = 1;
    m_data.m_values = (void**)g_b126fc.GetMem(1 * 4, 4);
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
    FxMovementInfo* m = (FxMovementInfo*)out;
    float s = v[0] * *gFxWindStrength_b12680 * dt;
    m->m_vel.x += gFxWindDir_b1267c->x * s;
    m->m_vel.y += gFxWindDir_b1267c->y * s;
    m->m_vel.z += gFxWindDir_b1267c->z * s;
}

// 0x4acc20
FxInfoJitter_c::FxInfoJitter_c() {
    m_type = 0x2080;
    m_data.m_numCurves = 1;
    m_data.m_values = (void**)g_b126fc.GetMem(1 * 4, 4);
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
    float s = v[0] * dt;
    r.x *= s;
    r.y *= s;
    r.z *= s;
    FxMovementInfo* m = (FxMovementInfo*)out;
    m->m_pos.x += r.x;
    m->m_pos.y += r.y;
    m->m_pos.z += r.z;
}

// 0x4acdf0
FxInfoRotSpeed_c::FxInfoRotSpeed_c() {
    m_type = 0x2100;
    m_data.m_numCurves = 4;
    m_data.m_values = (void**)g_b126fc.GetMem(4 * 4, 4);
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
    FxMovementInfo* m = (FxMovementInfo*)out;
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
    ((FxMovementInfo*)out)->m_float = true;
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
    ((FxMovementInfo*)out)->m_underwater = true;
}

// 0x4ad0e0
FxInfoColour_c::FxInfoColour_c() {
    m_type = 0x4001;
    m_data.m_numCurves = 4;
    m_data.m_values = (void**)g_b126fc.GetMem(4 * 4, 4);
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
    FxRenderInfo* r = (FxRenderInfo*)out;
    r->m_colour[0] = (unsigned char)v[0];
    r->m_colour[1] = (unsigned char)v[1];
    r->m_colour[2] = (unsigned char)v[2];
    r->m_colour[3] = (unsigned char)v[3];
}

// 0x4ad280
FxInfoSize_c::FxInfoSize_c() {
    m_type = 0x4002;
    m_data.m_numCurves = 4;
    m_data.m_values = (void**)g_b126fc.GetMem(4 * 4, 4);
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
    FxRenderInfo* r = (FxRenderInfo*)out;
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
    m_data.m_values = (void**)g_b126fc.GetMem(4 * 4, 4);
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
    FxRenderInfo* r = (FxRenderInfo*)out;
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
    ((FxRenderInfo*)out)->m_heatHaze = 1;
}

// 0x4ad5e0
FxInfoTrail_c::FxInfoTrail_c() {
    m_type = 0x4010;
    m_data.m_numCurves = 2;
    m_data.m_values = (void**)g_b126fc.GetMem(2 * 4, 4);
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
    FxRenderInfo* r = (FxRenderInfo*)out;
    r->m_trail = v[0];
    r->m_trailMode = 1;
    if (v[1] > 0.1f)
        r->m_trailMode = 2;
}

// 0x4ad720
FxInfoFlat_c::FxInfoFlat_c() {
    m_type = 0x4020;
    m_data.m_numCurves = 9;
    m_data.m_values = (void**)g_b126fc.GetMem(9 * 4, 4);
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
    FxRenderInfo* r = (FxRenderInfo*)out;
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
    RwMatrixUpdate_8260c0(r->m_flatMatrix);
}

// 0x4ad880
FxInfoDir_c::FxInfoDir_c() {
    m_type = 0x4040;
    m_data.m_numCurves = 3;
    m_data.m_values = (void**)g_b126fc.GetMem(3 * 4, 4);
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
    FxRenderInfo* r = (FxRenderInfo*)out;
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
    m_data.m_values = (void**)g_b126fc.GetMem(1 * 4, 4);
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
    FxRenderInfo* r = (FxRenderInfo*)out;
    r->m_animTex = 1;
    r->m_animFrame = (int)v[0];
}

// 0x4adb10
FxInfoColourRange_c::FxInfoColourRange_c() {
    m_type = 0x4100;
    m_data.m_numCurves = 7;
    m_data.m_values = (void**)g_b126fc.GetMem(7 * 4, 4);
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
    FxRenderInfo* r = (FxRenderInfo*)out;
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
    ((FxRenderInfo*)out)->m_selfLit = 1;
}

// 0x4addf0
FxInfoColourBright_c::FxInfoColourBright_c() {
    m_type = 0x4400;
    m_data.m_numCurves = 5;
    m_data.m_values = (void**)g_b126fc.GetMem(5 * 4, 4);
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
    FxRenderInfo* r = (FxRenderInfo*)out;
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
    m_data.m_values = (void**)g_b126fc.GetMem(8 * 4, 4);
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
    FxRenderInfo* r = (FxRenderInfo*)out;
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
    m_data.m_values = (void**)g_b126fc.GetMem(1 * 4, 4);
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
    FxMovementInfo* m = (FxMovementInfo*)out;
    CVector start = m->m_pos;
    char colPoint[0x2c];
    CEntity* hit;
    if (!ProcessVerticalLine(&start, start.z - m->m_vel.z, colPoint, &hit, true, false, false, false, false, false, 0))
        return;
    float groundZ = *(float*)(colPoint + 0x8);
    CVector n = *(CVector*)(colPoint + 0x10);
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

extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
extern void* gDraftVtable_8a4180[]; // 0x8a4180

// Field offsets follow the original object layout.
class CEhBulkView_4ab5d0 {
public:
    void Func_4ab940();
    void Func_4aba70();
    void Func_4abb80();
    void Func_4abca0();
    void Func_4abdb0();
    void Func_4abec0();
    void Func_4abfe0();
    void Func_4ac100();
    void Func_4ac210();
    void Func_4ac420();
    void Func_4ac560();
    void Func_4ac6c0();
    void Func_4ac870();
    void Func_4aca50();
    void Func_4acb30();
    void Func_4acc90();
    void Func_4ace60();
    void Func_4acf80();
    void Func_4ad060();
    void Func_4ad150();
    void Func_4ad2f0();
    void Func_4ad440();
    void Func_4ad560();
    void Func_4ad650();
    void Func_4ad790();
    void Func_4ad8f0();
    void Func_4ada50();
    void Func_4adb80();
    void Func_4add80();
    void Func_4ade60();
    void Func_4ae040();
    void Func_4ae1a0();
};

// 0x4ab940
void CEhBulkView_4ab5d0::Func_4ab940() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfo32_c*)(param_1 + 2))->FxInterpInfo32_c::~FxInterpInfo32_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x8850c8, "unwritten exception cleanup for 0x4ab940");
    }
}

// 0x4aba70
void CEhBulkView_4ab5d0::Func_4aba70() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfo32_c*)(param_1 + 2))->FxInterpInfo32_c::~FxInterpInfo32_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x885108, "unwritten exception cleanup for 0x4aba70");
    }
}

// 0x4abb80
void CEhBulkView_4ab5d0::Func_4abb80() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfo32_c*)(param_1 + 2))->FxInterpInfo32_c::~FxInterpInfo32_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x885148, "unwritten exception cleanup for 0x4abb80");
    }
}

// 0x4abca0
void CEhBulkView_4ab5d0::Func_4abca0() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfoFloat_c*)(param_1 + 2))->FxInterpInfoFloat_c::~FxInterpInfoFloat_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x885188, "unwritten exception cleanup for 0x4abca0");
    }
}

// 0x4abdb0
void CEhBulkView_4ab5d0::Func_4abdb0() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfoU255_c*)(param_1 + 2))->FxInterpInfoU255_c::~FxInterpInfoU255_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x8851c8, "unwritten exception cleanup for 0x4abdb0");
    }
}

// 0x4abec0
void CEhBulkView_4ab5d0::Func_4abec0() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfoFloat_c*)(param_1 + 2))->FxInterpInfoFloat_c::~FxInterpInfoFloat_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x885208, "unwritten exception cleanup for 0x4abec0");
    }
}

// 0x4abfe0
void CEhBulkView_4ab5d0::Func_4abfe0() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfoFloat_c*)(param_1 + 2))->FxInterpInfoFloat_c::~FxInterpInfoFloat_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x885248, "unwritten exception cleanup for 0x4abfe0");
    }
}

// 0x4ac100
void CEhBulkView_4ab5d0::Func_4ac100() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfoFloat_c*)(param_1 + 2))->FxInterpInfoFloat_c::~FxInterpInfoFloat_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x885288, "unwritten exception cleanup for 0x4ac100");
    }
}

// 0x4ac210
void CEhBulkView_4ab5d0::Func_4ac210() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfo32_c*)(param_1 + 2))->FxInterpInfo32_c::~FxInterpInfo32_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x8852c8, "unwritten exception cleanup for 0x4ac210");
    }
}

// 0x4ac420
void CEhBulkView_4ab5d0::Func_4ac420() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfo32_c*)(param_1 + 2))->FxInterpInfo32_c::~FxInterpInfo32_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x885308, "unwritten exception cleanup for 0x4ac420");
    }
}

// 0x4ac560
void CEhBulkView_4ab5d0::Func_4ac560() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfo32_c*)(param_1 + 2))->FxInterpInfo32_c::~FxInterpInfo32_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x885348, "unwritten exception cleanup for 0x4ac560");
    }
}

// 0x4ac6c0
void CEhBulkView_4ab5d0::Func_4ac6c0() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfo32_c*)(param_1 + 2))->FxInterpInfo32_c::~FxInterpInfo32_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x885388, "unwritten exception cleanup for 0x4ac6c0");
    }
}

// 0x4ac870
void CEhBulkView_4ab5d0::Func_4ac870() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfo32_c*)(param_1 + 2))->FxInterpInfo32_c::~FxInterpInfo32_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x8853c8, "unwritten exception cleanup for 0x4ac870");
    }
}

// 0x4aca50
void CEhBulkView_4ab5d0::Func_4aca50() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfo32_c*)(param_1 + 2))->FxInterpInfo32_c::~FxInterpInfo32_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x885408, "unwritten exception cleanup for 0x4aca50");
    }
}

// 0x4acb30
void CEhBulkView_4ab5d0::Func_4acb30() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfo32_c*)(param_1 + 2))->FxInterpInfo32_c::~FxInterpInfo32_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x885448, "unwritten exception cleanup for 0x4acb30");
    }
}

// 0x4acc90
void CEhBulkView_4ab5d0::Func_4acc90() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfo32_c*)(param_1 + 2))->FxInterpInfo32_c::~FxInterpInfo32_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x885488, "unwritten exception cleanup for 0x4acc90");
    }
}

// 0x4ace60
void CEhBulkView_4ab5d0::Func_4ace60() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfoFloat_c*)(param_1 + 2))->FxInterpInfoFloat_c::~FxInterpInfoFloat_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x8854c8, "unwritten exception cleanup for 0x4ace60");
    }
}

// 0x4acf80
void CEhBulkView_4ab5d0::Func_4acf80() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfoFloat_c*)(param_1 + 2))->FxInterpInfoFloat_c::~FxInterpInfoFloat_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x885508, "unwritten exception cleanup for 0x4acf80");
    }
}

// 0x4ad060
void CEhBulkView_4ab5d0::Func_4ad060() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfoU255_c*)(param_1 + 2))->FxInterpInfoU255_c::~FxInterpInfoU255_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x885548, "unwritten exception cleanup for 0x4ad060");
    }
}

// 0x4ad150
void CEhBulkView_4ab5d0::Func_4ad150() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfoU255_c*)(param_1 + 2))->FxInterpInfoU255_c::~FxInterpInfoU255_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x885588, "unwritten exception cleanup for 0x4ad150");
    }
}

// 0x4ad2f0
void CEhBulkView_4ab5d0::Func_4ad2f0() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfo32_c*)(param_1 + 2))->FxInterpInfo32_c::~FxInterpInfo32_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x8855c8, "unwritten exception cleanup for 0x4ad2f0");
    }
}

// 0x4ad440
void CEhBulkView_4ab5d0::Func_4ad440() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfo255_c*)(param_1 + 2))->FxInterpInfo255_c::~FxInterpInfo255_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x885608, "unwritten exception cleanup for 0x4ad440");
    }
}

// 0x4ad560
void CEhBulkView_4ab5d0::Func_4ad560() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfo255_c*)(param_1 + 2))->FxInterpInfo255_c::~FxInterpInfo255_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x885648, "unwritten exception cleanup for 0x4ad560");
    }
}

// 0x4ad650
void CEhBulkView_4ab5d0::Func_4ad650() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfoU255_c*)(param_1 + 2))->FxInterpInfoU255_c::~FxInterpInfoU255_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x885688, "unwritten exception cleanup for 0x4ad650");
    }
}

// 0x4ad790
void CEhBulkView_4ab5d0::Func_4ad790() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfoFloat_c*)(param_1 + 2))->FxInterpInfoFloat_c::~FxInterpInfoFloat_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x8856c8, "unwritten exception cleanup for 0x4ad790");
    }
}

// 0x4ad8f0
void CEhBulkView_4ab5d0::Func_4ad8f0() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfoFloat_c*)(param_1 + 2))->FxInterpInfoFloat_c::~FxInterpInfoFloat_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x885708, "unwritten exception cleanup for 0x4ad8f0");
    }
}

// 0x4ada50
void CEhBulkView_4ab5d0::Func_4ada50() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfo32_c*)(param_1 + 2))->FxInterpInfo32_c::~FxInterpInfo32_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x885748, "unwritten exception cleanup for 0x4ada50");
    }
}

// 0x4adb80
void CEhBulkView_4ab5d0::Func_4adb80() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfoU255_c*)(param_1 + 2))->FxInterpInfoU255_c::~FxInterpInfoU255_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x885788, "unwritten exception cleanup for 0x4adb80");
    }
}

// 0x4add80
void CEhBulkView_4ab5d0::Func_4add80() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfoU255_c*)(param_1 + 2))->FxInterpInfoU255_c::~FxInterpInfoU255_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x8857c8, "unwritten exception cleanup for 0x4add80");
    }
}

// 0x4ade60
void CEhBulkView_4ab5d0::Func_4ade60() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfoU255_c*)(param_1 + 2))->FxInterpInfoU255_c::~FxInterpInfoU255_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x885808, "unwritten exception cleanup for 0x4ade60");
    }
}

// 0x4ae040
void CEhBulkView_4ab5d0::Func_4ae040() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfoU255_c*)(param_1 + 2))->FxInterpInfoU255_c::~FxInterpInfoU255_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x885848, "unwritten exception cleanup for 0x4ae040");
    }
}

// 0x4ae1a0
void CEhBulkView_4ab5d0::Func_4ae1a0() {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        ((FxInterpInfoFloat_c*)(param_1 + 2))->FxInterpInfoFloat_c::~FxInterpInfoFloat_c();
        *param_1 = (uintptr_t)gDraftVtable_8a4180;
        return;
    } catch (...) {
        gta_missing_at(0x885888, "unwritten exception cleanup for 0x4ae1a0");
    }
}
