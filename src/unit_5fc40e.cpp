// units.txt row 0x5fc40e-0x5fe210: CPed movement helpers (move speed from the wanted one, buoyancy).
// Placeholder names wherever no evidence names them; fields by offset.
#include <math.h>
#include <stdlib.h>
#include "Task.h"
#include "Placeable.h"
#include "PedIntelligence.h"

extern char g_abaa48_5fd;        // 0xabaa48
extern float gTimeStep_5fd;      // 0xc0fd50
struct CSurfaceInfos_5fd { bool Func_576f10(int surface); }; // 0x576f10
extern CSurfaceInfos_5fd gSurfaceInfos_5fd; // 0xc0c750
struct CVector2D_5fd { float x, y; void Normalise(); float Magnitude(); }; // 0x451f20, 0x4219e0

static inline CVector* PosOf_5fd(CEntity* e) {
    return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
}
static inline CUnk_61bb76* Intel_5fd(CPed* p) { return (CUnk_61bb76*)p->m_intelligence; }
static inline CUnk_6ac4b8_2* Tasks_5fd(CPed* p) { return (CUnk_6ac4b8_2*)((char*)p->m_intelligence + 4); }

// the move speed towards the wanted one (+0x550), relative to what the ped stands on (+0x568), with a
// per-step limit; the heading from +0x558
// 0x5fd7b0
void CPed::Func_5fd7b0() {
    char* self = (char*)this;
    if (g_abaa48_5fd == 1)
        return;
    if (!(field_46c & 1)) {
        if (!Intel_5fd(this)->Func_61d410() && !Intel_5fd(this)->Func_61d4b0()) {
            CTask* t = *(CTask**)((char*)m_intelligence + 0x10);
            if (!t || t->GetTaskType() != 0x6c)
                return;
        }
        if (m_matrix)
            m_matrix->SetRotateZOnly(field_558);
        else
            m_placement.heading = field_558;
        return;
    }
    if (field_fc)
        return;
    if (m_matrix)
        m_matrix->SetRotateZOnly(field_558);
    else
        m_placement.heading = field_558;
    float* want = (float*)(self + 0x550);
    CVector2D_5fd d;
    CPhysical* on = (CPhysical*)field_568;
    if (!on) {
        float* nrm = (float*)(self + 0x578);
        if (!gSurfaceInfos_5fd.Func_576f10(*(unsigned char*)(self + 0xba)) || (nrm[0] == 0.0f && nrm[1] == 0.0f)) {
            d.x = want[0] - m_moveSpeed[0];
            d.y = want[1] - m_moveSpeed[1];
        } else {
            CVector2D_5fd n = {nrm[0], nrm[1]};
            n.Normalise();
            m_moveSpeed[0] = 0.0f;
            m_moveSpeed[1] = 0.0f;
            m_moveSpeed[2] = -0.001f;
            d.x = (float)(n.x * 0.02 + want[0]);
            d.y = (float)(want[1] + n.y * 0.02);
            float dot = d.y * n.y + d.x * n.x;
            if (dot < 0.0f) {
                d.x -= dot * n.x;
                d.y -= dot * n.y;
            }
        }
    } else {
        CVector s;
        if (m_pedType == 0 || m_pedType == 1 || (on->m_typeStatus & 7) != 2 || *(int*)((char*)on + 0x590) != 5) {
            CVector out;
            s = *on->Func_553ca0(&out, *(CVector*)(self + 0x56c));
        } else {
            CVector* p = PosOf_5fd(this);
            CVector* q = PosOf_5fd(on);
            CVector r = {p->x - q->x, p->y - q->y, (float)(p->z - 1.0) - q->z};
            CVector c;
            CVector* w = CrossProduct_5b3220(&c, (CVector*)on->field_50, &r);
            s.x = on->m_moveSpeed[0] + w->x;
            s.y = on->m_moveSpeed[1] + w->y;
            s.z = on->m_moveSpeed[2] + w->z;
            float k = (float)(((CVector*)on->field_50)->MagnitudeSqr() * -1.0);
            s.x = gTimeStep_5fd * (k * r.x) + s.x;
            s.y = r.y * k * gTimeStep_5fd + s.y;
            s.z = gTimeStep_5fd * (k * r.z) + s.z;
            m_moveSpeed[2] = s.z;
        }
        d.x = want[0] + s.x - m_moveSpeed[0];
        d.y = want[1] + s.y - m_moveSpeed[1];
        field_558 = ((CPhysical*)field_568)->field_50[2] * gTimeStep_5fd + field_558;
        field_55c = ((CPhysical*)field_568)->field_50[2] * gTimeStep_5fd + field_55c;
    }
    on = (CPhysical*)field_568;
    float mag, lim;
    if (!on || on->field_fc || ((on->field_40 & 4) && !(on->field_40 & 8))) {
        if (!(field_474 & 0x100000) || on)
            goto apply;
        mag = d.Magnitude();
        lim = (float)(gTimeStep_5fd * 0.01);
        if (mag <= lim)
            goto apply;
    } else {
        mag = d.Magnitude();
        if ((on->m_typeStatus & 7) == 2) {
            if (m_pedState == 0x36)
                lim = (float)(gTimeStep_5fd * 0.002);
            else {
                int vt = *(int*)((char*)on + 0x590);
                lim = mag;
                if (vt == 9 && 0.04f < ((CVector*)on->m_moveSpeed)->MagnitudeSqr())
                    lim = (float)(gTimeStep_5fd * 0.0002);
                else if (vt == 0)
                    lim = (float)(gTimeStep_5fd * 0.01);
            }
        } else
            lim = (float)(gTimeStep_5fd * 0.01);
        if (mag <= lim)
            goto apply;
    }
    d.x = lim / mag * d.x;
    d.y = lim / mag * d.y;
apply:
    m_moveSpeed[0] = d.x + m_moveSpeed[0];
    m_moveSpeed[1] = m_moveSpeed[1] + d.y;
}

struct CBuoyancy_5fd { bool Func_6f8240(CPhysical* e, float f, CVector* centre, CVector* force); }; // 0x6f8240
extern CBuoyancy_5fd gBuoyancy_5fd;  // 0xcac938
extern float gWaterLevel_5fd;        // 0xcac99c (set by 0x6f8240)
bool ProcessVerticalLine_5fd(CVector* pos, float zStop, void* colPoint, CEntity** hit, bool b0, bool b1, bool b2,
                             bool b3, bool b4, bool b5, int* b6); // 0x5807f0 (last arg: passed on as 0x4162c0's stored-triangle pointer)
struct CPlaceable_410 { CMatrix* GetMatrix(); }; // 0x410120
float Func_578d80_5fd();             // 0x578d80
float Func_578da0_5fd();             // 0x578da0
float Func_578dc0_5fd();             // 0x578dc0
bool GetWaterLevel_5fd(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
struct CFx_5fd { void Func_4a7890(CVector* pos); }; // 0x4a7890 (splash)
extern CFx_5fd gFx_5fd;              // 0xb125e0
struct CAudio_5fd { void Func_513060(CPed* p, float v, int a); }; // 0x513060
extern CAudio_5fd gAudio_5fd;        // 0x93c998
struct CEventGroup_5fd { void* Add(void* e, bool b); }; // 0x4b2b30
// CEventInWater (EventClasses.h) is abstract there; built and destroyed by hand in a local buffer
struct CEventInWater_5fd { void Ctor(float f); void Dtor(); char d[0x40]; }; // 0x4b8c80, 0x4b8cd0
struct CTaskSwim_5fd { char pad[0x54]; float field_54; };
struct CPlayerPed_5fd { void Func_627620(int a, float f); }; // 0x627620

// in water: buoyancy force, splash on entering, the in-water event or the swim task's timer
// 0x5fdc70
void CPed::Func_5fdc70() {
    char* self = (char*)this;
    float k = 1.1f;
    if (field_46c & 0x100)
        return;
    if (m_pedState == 0x37 || m_pedState == 0x36)
        k = 1.8f;
    k = (float)(field_8c * 0.008 * k);
    CVector centre, force;
    if (!gBuoyancy_5fd.Func_6f8240(this, k, &centre, &force)) {
        field_40 &= ~0x8000000u;
        if (Intel_5fd(this)->Func_61d410())
            ((CTaskSwim_5fd*)Tasks_5fd(this)->Func_6adb90())->field_54 = 1000.0f;
        return;
    }
    if ((field_46c & 1) && field_584) {
        CPhysical* v = (CPhysical*)field_584;
        if ((v->m_typeStatus & 7) == 2 && *(int*)((char*)v + 0x590) == 5 && !(v->field_40 & 0x20000000)) {
            field_40 &= ~0x100u;
            if (Intel_5fd(this)->Func_61d410()) {
                float ts = gTimeStep_5fd;
                CTaskSwim_5fd* t = (CTaskSwim_5fd*)Tasks_5fd(this)->Func_6adb90();
                t->field_54 = ts + t->field_54;
            }
            return;
        }
    }
    if (m_playerData) {
        CVector pos = *PosOf_5fd(this);
        char colPoint[0x2c];
        CEntity* hit;
        if (ProcessVerticalLine_5fd(&pos, (float)(pos.z - 3.0), colPoint, &hit, false, true, false, false, false, false, false)
            && (hit->m_typeStatus & 7) == 2 && *(int*)((char*)hit + 0x590) == 5
            && !(((CPhysical*)hit)->field_40 & 0x20000000) && 0.0f < ((CPlaceable_410*)hit)->GetMatrix()->at.z) {
            field_40 &= ~0x100u;
            return;
        }
    }
    Func_578d80_5fd();
    Func_578da0_5fd();
    Func_578dc0_5fd();
    rand();
    if (!(field_40 & 0x8000000) && m_moveSpeed[2] < -0.01f) {
        float ts = gTimeStep_5fd;
        CVector d = {ts * m_moveSpeed[0], m_moveSpeed[1] * ts, ts * m_moveSpeed[2]};
        d.x = (float)(d.x * 4.0);
        d.y = (float)(d.y * 4.0);
        d.z = (float)(4.0 * d.z);
        CVector* p = PosOf_5fd(this);
        CVector q = {d.x + p->x, p->y + d.y, p->z + d.z};
        CVector at = q;
        float level = q.z;
        if (GetWaterLevel_5fd(q.x, q.y, q.z, &level, true, 0)) {
            at.z = level;
            gFx_5fd.Func_4a7890(&at);
            gAudio_5fd.Func_513060(this, -100.0f, 1);
        }
    }
    field_40 |= 0x8000100;
    Func_5539e0(force);
    if (!(gTimeStep_5fd * 0.008 < force.z / field_8c) && !(PosOf_5fd(this)->z + 0.6 < gWaterLevel_5fd)) {
        if ((field_46c & 1) && Intel_5fd(this)->Func_61d410()) {
            float ts = gTimeStep_5fd;
            CTaskSwim_5fd* t = (CTaskSwim_5fd*)Tasks_5fd(this)->Func_6adb90();
            t->field_54 = ts + t->field_54;
            return;
        }
        if (!m_playerData)
            return;
        CVector off = {0.0f, 0.0f, 0.1f};
        Func_5fbef0(&off, 5, 0);
        if (gWaterLevel_5fd <= off.z)
            return;
        ((CPlayerPed_5fd*)this)->Func_627620(1, 1.0f);
        return;
    }
    bool stop = false;
    if (m_pedType != 0 && m_pedType != 1) {
        field_46c &= ~1u;
        field_470 |= 0x80000;
        CEventInWater_5fd ev;
        ev.Ctor(0.75f);
        ((CEventGroup_5fd*)((char*)m_intelligence + 0x68))->Add(&ev, false);
        ev.Dtor();
    } else {
        if (Intel_5fd(this)->Func_61d410()) {
            ((CTaskSwim_5fd*)Tasks_5fd(this)->Func_6adb90())->field_54 = 0.0f;
            stop = true;
        } else if (Tasks_5fd(this)->Func_6adb90() && Tasks_5fd(this)->Func_6adb90()->GetTaskType() == 0xfe)
            stop = true;
        else {
            CEventInWater_5fd ev;
            ev.Ctor((float)(force.z / (field_8c * 0.008 * gTimeStep_5fd)));
            ((CEventGroup_5fd*)((char*)m_intelligence + 0x68))->Add(&ev, false);
            ev.Dtor();
        }
        field_46c &= ~1u;
        field_470 |= 0x80000;
        if (stop)
            return;
    }
    float f = (float)pow(0.9f, gTimeStep_5fd);
    m_moveSpeed[0] = f * m_moveSpeed[0];
    m_moveSpeed[1] = m_moveSpeed[1] * f;
    if (m_moveSpeed[2] < 0.0f)
        m_moveSpeed[2] = f * m_moveSpeed[2];
}
