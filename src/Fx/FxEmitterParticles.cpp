// FxEmitter_c particle code at 0x4aab10-0x4ab0fb (AddParticle, AddParticleMat, CreateParticles, Update). Boundary: unproven: split by class.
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
#include "Weather.h"

#ifdef GTA_PORT
extern float gTimeStep; // 0xc0fd50
// Port: game code adds most single particles once per frame (exhaust, engine smoke, wheel spray, splashes, wakes,
// bubbles) with no timer: the original's frame limiter held that to 30 a second. Above 30 fps a particle is kept
// with the chance 30 / fps (time step / (50 / 30)), so the rate per second stays the original's. One-shot bursts
// are thinned the same way above 30 fps. A private generator: the game's rand() sequence is left alone.
static bool PortFxParticleDue() {
    const float kStep30 = 50.0f / 30.0f;
    if (gTimeStep >= kStep30)
        return true;
    static unsigned s = 0x9e3779b9u;
    s ^= s << 13;
    s ^= s >> 17;
    s ^= s << 5;
    return (float)(s >> 8) * (1.0f / 16777216.0f) < gTimeStep / kStep30;
}
#endif


// 0x4aab10
void FxEmitter_c::AddParticle(CVector* pos, CVector* vel, float time, CFxPrtMult* mult, float rotation, float brightness, bool local) {
#ifdef GTA_PORT
    if (!PortFxParticleDue())
        return;
#endif
    CFxEmitterValues ev;
    m_bp->m_infos.ProcessEmission(0.0f, 0.0f, m_system->m_bp->m_fLength, m_system->field_52, &ev);
    RwMatrix_fx* m = gFxManager.FxRwMatrixCreate();
    RwMatrix_fx* sysMat = gFxManager.FxRwMatrixCreate();
    RwMatrix_fx* posMat = gFxManager.FxRwMatrixCreate();
    posMat->at.z = 1.0f;
    posMat->up.y = 1.0f;
    posMat->flags |= 0x20003;
    posMat->right.x = 1.0f;
    posMat->up.x = posMat->right.z = posMat->right.y = posMat->at.y = posMat->at.x = posMat->up.z = posMat->pos.z = posMat->pos.y = posMat->pos.x = 0.0f;
    posMat->pos.x = pos->x;
    posMat->pos.y = pos->y;
    posMat->pos.z = pos->z;
    RwMatrixUpdate(posMat);
    if (m_system->m_parent)
        RwMatrixMultiply(sysMat, posMat, m_system->m_parent);
    else
        memcpy(sysMat, posMat, sizeof(RwMatrix_fx));
    RwMatrix_fx* primMat = gFxManager.FxRwMatrixCreate();
    m_bp->GetRwMatrix(primMat);
    RwMatrixMultiply(m, primMat, sysMat);
    gFxManager.FxRwMatrixDestroy(primMat);
    CFxParticle* p = CreateParticle(&ev, m, vel, time, mult, brightness, local);
    if (p && rotation >= 0.0f)
        p->m_fixedRot = (unsigned char)(int)(rotation * 0.5);
    gFxManager.FxRwMatrixDestroy(posMat);
    gFxManager.FxRwMatrixDestroy(sysMat);
    gFxManager.FxRwMatrixDestroy(m);
}

// one particle at a world matrix
// 0x4aacb0
void FxEmitter_c::AddParticleMat(RwMatrix_fx* mat, CVector* vel, float time, CFxPrtMult* mult, float rotation, float brightness, bool local) {
#ifdef GTA_PORT
    if (!PortFxParticleDue())
        return;
#endif
    CFxEmitterValues ev;
    m_bp->m_infos.ProcessEmission(0.0f, 0.0f, m_system->m_bp->m_fLength, m_system->field_52, &ev);
    RwMatrix_fx* m = gFxManager.FxRwMatrixCreate();
    RwMatrix_fx* sysMat = gFxManager.FxRwMatrixCreate();
    RwMatrix_fx* posMat = gFxManager.FxRwMatrixCreate();
    posMat->flags |= 0x20003;
    posMat->at.z = 1.0f;
    posMat->up.y = 1.0f;
    posMat->right.x = 1.0f;
    posMat->up.x = posMat->right.z = posMat->right.y = posMat->at.y = posMat->at.x = posMat->up.z = posMat->pos.z = posMat->pos.y = posMat->pos.x = 0.0f;
    memcpy(posMat, mat, sizeof(RwMatrix_fx));
    RwMatrixUpdate(posMat);
    if (m_system->m_parent)
        RwMatrixMultiply(sysMat, posMat, m_system->m_parent);
    else
        memcpy(sysMat, posMat, sizeof(RwMatrix_fx));
    RwMatrix_fx* primMat = gFxManager.FxRwMatrixCreate();
    m_bp->GetRwMatrix(primMat);
    RwMatrixMultiply(m, primMat, sysMat);
    gFxManager.FxRwMatrixDestroy(primMat);
    CFxParticle* p = CreateParticle(&ev, m, vel, time, mult, brightness, local);
    if (p && rotation >= 0.0f)
        p->m_fixedRot = (unsigned char)(int)(rotation * 0.5);
    gFxManager.FxRwMatrixDestroy(posMat);
    gFxManager.FxRwMatrixDestroy(sysMat);
    gFxManager.FxRwMatrixDestroy(m);
}

// this frame's share of the emission rate (faded out between the prim's near and far camera distance),
// emitted while the weather is inside the infos' ranges
// 0x4aae50
void FxEmitter_c::CreateParticles(float time, float dt) {
    CFxEmitterValues ev;
    m_bp->m_infos.ProcessEmission(time, dt, m_system->m_bp->m_fLength, m_system->field_52, &ev);
    float rateMult = m_system->m_rateMult / 1000.0;
    float nearDist = (unsigned short)m_bp->field_38 * 0.015625;
    float farDist = (unsigned short)m_bp->field_3a * 0.015625;
    float fade;
    if (nearDist > m_system->m_camDist)
        fade = 1.0f;
    else if (farDist < m_system->m_camDist)
        fade = 0.0f;
    else
        fade = 1.0f - (m_system->m_camDist - nearDist) / (farDist - nearDist);
    m_emitted = ev.m_count * fade * rateMult + m_emitted;
    if (ev.m_weather[0] > gWind || ev.m_weather[1] < gWind || ev.m_weather[2] > gRain || ev.m_weather[3] < gRain ||
        m_emitted < 1.0f)
        return;
    RwMatrix_fx* m = gFxManager.FxRwMatrixCreate();
    RwMatrix_fx* sysMat = gFxManager.FxRwMatrixCreate();
    RwMatrixUpdate(&m_system->m_local);
    if (m_system->m_parent)
        RwMatrixMultiply(sysMat, &m_system->m_local, m_system->m_parent);
    else
        memcpy(sysMat, &m_system->m_local, sizeof(RwMatrix_fx));
    RwMatrix_fx* primMat = gFxManager.FxRwMatrixCreate();
    m_bp->GetRwMatrix(primMat);
    RwMatrixMultiply(m, primMat, sysMat);
    gFxManager.FxRwMatrixDestroy(primMat);
    for (int i = 0; i < (int)m_emitted; i++) {
        CFxPrtMult mult;
        CreateParticle(&ev, m, 0, (float)i * dt / m_emitted, &mult, 1.2f, m_system->field_62_b1);
    }
    m_emitted = m_emitted - (int)m_emitted;
    gFxManager.FxRwMatrixDestroy(sysMat);
    gFxManager.FxRwMatrixDestroy(m);
}

// 0x4ab0d0
void FxEmitter_c::Update(float time, float dt) {
    if (m_enabled && !m_system->field_62_b3)
        CreateParticles(time, dt);
}
