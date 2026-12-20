// 0x653210-0x653308: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "IkMgr.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskPlaceholders.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include <stdlib.h>
#include "Timer.h"
#include "Streaming.h"

// the anim started on the first call; now and then (5%) a look-at, 3..8 s: the scanned closest ped
// (intelligence +0x124) when in front and 25% luck, else a spot 1..5 ahead and up to 4 aside; done
// when the timer runs out (the look-at ended)

// CTaskSimpleSitIdle (0x20) as raw views: the header's class has no fields or slots yet, so the
// original vtable is stored and no vtable of ours is emitted. +0x8 a flag (seat anims), +0xc the
// time, +0x10 the anim, +0x14 start, +0x18 duration, +0x1c started
// 0x653210
CTaskSimpleSitIdle::CTaskSimpleSitIdle(int time, bool flag)
    : m_bSitAfterStep(flag), m_durationMs(time), m_anim(0) {}

// 0x653250
int CTaskSimpleSitIdle::GetTaskType() { return 221; }

// 0x653270
void CTaskSimpleSitIdle::RestartTimer(int a0) {
    m_durationMs = a0;
    m_Timer.start = gTimeMs;
    m_Timer.length = a0;
    m_Timer.set = 1;
}

// urgent: the anim blended out fast (-1000) and dropped, the look-at ended within 750 ms, true;
// else the timer made endless and restarted, false
// 0x653290
bool CTaskSimpleSitIdle::MakeAbortable(CPed* ped, int prio, CEvent* e) {
    CTaskSimpleSitIdle* t = this;
    if (prio == 2) {
        CAnimBlendAssociation* anim = t->m_anim;
        if (anim) {
            anim->blendDelta = -1000.0f;
            t->m_anim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
            t->m_anim = (CAnimBlendAssociation*)(intptr_t)0;
        }
        if (gIkMgr.IsLooking(ped))
            gIkMgr.AbortLookAt(ped, 0x2ee);
        return true;
    }
    t->m_durationMs = -1;
    t->m_Timer.start = gTimeMs;
    t->m_Timer.length = -1;
    t->m_Timer.set = 1;
    return false;
}

// 0x65a750 target: ??_GCTaskSimpleSitIdle@@UAEPAXI@Z

// 0x65a780
bool CTaskSimpleSitIdle::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (!this->m_anim)
        this->StartIdleAnim(ped);
#ifdef GTA_PORT
    // Port: the look-at chance was rolled every frame (docs/fps T10). It rolls on 30 fps ticks only (every frame at
    // 30 fps); no rand() call on the other frames.
    if (!gIkMgr.IsLooking(ped) && Port30Tick()) {
#else
    if (!gIkMgr.IsLooking(ped)) {
#endif
        float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
        if ((int)(r * 100.0) < 5) {
            CEntity* other = ped->m_intelligence->m_pedScanner.GetClosestPedInRange();
            r = (float)((rand() & 0xffff) * 3.0517578125e-05);
            float time = (float)(3000 - (int)(r * -5000.0));
            bool done = false;
            if (other) {
                CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
                CVector* op = other->m_matrix ? &other->m_matrix->pos : (CVector*)&other->m_placement;
                CVector d;
                d.x = op->x - pp->x;
                d.y = op->y - pp->y;
                d.z = op->z - pp->z;
                CVector fo;
                CVector* f = ((CPlaceable*)ped)->GetForward(&fo);
                float dot = f->y * d.y + f->x * d.x + f->z * d.z;
                if (dot > 0.2f && RandomRange(0, 100) < 0x19) {
                    gIkMgr.LookAt("TaskSitIdle", ped, other, (int)time, 5, 0, 0, 0.25f, 0x2ee, 3, 0);
                    done = true;
                }
            }
            if (!done) {
                CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
                CVector at = *pp;
                float s = (float)(rand() / 32767.0 * 4.0 + 1.0);
                CVector fo;
                CVector* f = ((CPlaceable*)ped)->GetForward(&fo);
                at.x = f->x * s + at.x;
                at.y = at.y + f->y * s;
                at.z = at.z + s * f->z;
                s = (float)(rand() / 32767.0 * 8.0 - 4.0);
                CVector rt = ped->GetRight();
                at.x = rt.x * s + at.x;
                at.y = rt.y * s + at.y;
                at.z = s * rt.z + at.z;
                gIkMgr.LookAt("TaskSitIdle", ped, 0, (int)time, -1, &at, 0, 0.25f, 0x2ee, 3, 0);
            }
        }
    }
    if (this->m_Timer.set) {
        if (this->m_Timer.reset) {
            this->m_Timer.start = gTimeMs;
            this->m_Timer.reset = 0;
        }
        if ((unsigned)(this->m_Timer.length + this->m_Timer.start) <= gTimeMs) {
            if (gIkMgr.IsLooking(ped))
                gIkMgr.AbortLookAt(ped, 0x2ee);
            return true;
        }
    }
    return false;
}
