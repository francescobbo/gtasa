// units.txt row 0x4b25f0-0x4b2940: CFxSystem's ctor, IsVisible and Update (include/Fx.h).
// Boundary: unproven: objmap low confidence; the class is CFxSystem (src/Fx/FxSystem.cpp holds the rest of its range).
// The ctor (0x4b25f0) is the one-function fragment Fx/FxSystemUpdate.cpp that sat between FxSystem.cpp and these two; its sound
// entity member's inline ctor stores the CAEFireAudioEntity vtable.
#include <string.h>
#include <stdlib.h>
#include "Fx.h"
#include "rw_min.h"
#include "UnidentifiedObjects.h"

// 0x4b25f0
CFxSystem::CFxSystem() {
    field_62_b5 = 0;
    m_bp = 0;
    m_sphere = 0;
}

// 0x4b2620
bool CFxSystem::IsVisible() {
    CFxSphere s(true);
    if (GetBoundingSphereWld(&s) && !gFxManager.GetFrustumInfo()->IsCollision(&s))
        return false;
    return true;
}

void RwMatrixMultiply(RwMatrix_fx* dst, RwMatrix_fx* a, RwMatrix_fx* b); // 0x8260d0
float RwV3dLength(const CVector* v);                                     // 0x8222d0
// per frame: kill states, distance culling (blueprint +0x1a nonzero), time and looping by play mode
// (blueprint +0x1a: 0 once, 1 hold, 2 loop, 3 replay when the camera comes back), then the prims
// 0x4b2660
bool CFxSystem::Update(RwCamera_fx* cam, float dt) {
    if (m_killStatus == 3)
        return true;
    if (m_killStatus == 2) {
        m_killStatus = 3;
        return false;
    }
    RwMatrix_fx* m = gFxManager.FxRwMatrixCreate();
    if (m_parent)
        RwMatrixMultiply(m, &m_local, m_parent);
    else
        memcpy(m, &m_local, sizeof(RwMatrix_fx));
    float prevDist = m_camDist;
    RwFrame* frame = cam->parent;
    gFxManager.FxRwMatrixDestroy(m); // sic: m is still read below
    CVector* pos = &m->pos;
    CVector d;
    d.x = frame->modelling.pos.x - pos->x;
    d.y = frame->modelling.pos.y - pos->y;
    d.z = frame->modelling.pos.z - pos->z;
    m_camDist = RwV3dLength(&d);
    float cullDist = (unsigned short)m_bp->field_18 * 0.00390625;
    bool culled = false;
    if (m_bp->field_1a) {
        if (m_camDist < cullDist && IsVisible())
            culled = false;
        else
            culled = true;
    }
    if (!culled && m_playStatus == 0) {
        dt = m_timeMult / 1000.0 * dt;
        if (field_52)
            m_time = (unsigned short)field_5c * 0.00390625;
        else
            m_time = m_time + dt;
        CFxSystemBP* bp = m_bp;
        char mode = bp->field_1a;
        if (mode == 2 && 0.0f < bp->m_fLoopIntervalMin) {
            if (bp->m_fLength < m_time)
                field_62_b3 = 1;
            float end = m_loopInterval + bp->m_fLength;
            if (m_time > end) {
                m_time = m_time - end;
                m_loopInterval = ((rand() % 10000) * 0.0001f + 0.0f) * (bp->m_fLoopLength - bp->m_fLoopIntervalMin) + bp->m_fLoopIntervalMin;
                field_62_b3 = 0;
            }
        } else if (bp->m_fLength < m_time) {
            if (mode == 0) {
                if (m_killStatus == 1) {
                    Stop();
                    m_killStatus = 2;
                } else
                    Stop();
            } else if (mode == 1)
                m_time = bp->m_fLength;
            else if (mode == 2)
                m_time = m_time - bp->m_fLength;
            else if (mode == 3)
                Stop();
        }
        if (field_62_b4)
            dt = dt + 0.25f;
        for (int i = 0; i < m_bp->m_numPrims; i++)
            m_prims[i]->Update(m_time, dt);
    } else if (m_playStatus == 1) {
        if (cullDist > m_camDist && !(prevDist < cullDist) && m_bp->field_1a == 3)
            Play();
    }
    field_62_b4 = culled;
    if (m_playStatus == 0)
        DoFxAudio(*pos);
    return false;
}
