// units.txt row 0x5fc40e-0x5fe210: CPed movement helpers (move speed from the wanted one, buoyancy).
// Placeholder names wherever no evidence names them; fields by offset.
#include "DraftArg.h"
#include <math.h>
#include "SurfaceInfos.h"
#include "AudioEngine.h"
#include "EventGroup.h"
#include <stdlib.h>
#include "Task.h"
#include "PlayerPed.h"
#include "PedIntelligence.h"
#include "Vehicle.h"

extern char g_abaa48;               // 0xabaa48
extern float gTimeStep;             // 0xc0fd50
extern CSurfaceInfos gSurfaceInfos; // 0xc0c750
struct CVector2D_5fd {
    float x, y;
    void Normalise();  // 0x451f20
    float Magnitude(); // 0x4219e0
};

static inline CVector* PosOf_5fd(CEntity* e) {
    return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
}
static inline CPedIntelligence* Intel_5fd(CPed* p) { return (CPedIntelligence*)p->m_intelligence; }
static inline CTaskManager* Tasks_5fd(CPed* p) { return (CTaskManager*)((char*)p->m_intelligence + 4); }

// the move speed towards the wanted one (+0x550), relative to what the ped stands on (+0x568), with a
// per-step limit; the heading from +0x558
// 0x5fd7b0
void CPed::UpdateMoveSpeed() {
    char* self = (char*)this;
    if (g_abaa48 == 1)
        return;
    if (!(field_46c & 1)) {
        if (!Intel_5fd(this)->GetTaskSwim() && !Intel_5fd(this)->GetTaskJetPack()) {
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
    if (m_attachedTo)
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
        if (!gSurfaceInfos.Func_576f10((*(unsigned char*)&this->m_nContactSurface)) || (nrm[0] == 0.0f && nrm[1] == 0.0f)) {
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
        if (m_pedType == 0 || m_pedType == 1 || (on->m_typeStatus & 7) != 2 || ((CVehicle*)on)->m_nVehicleType != 5) {
            CVector out;
            s = *on->GetSpeedAtPoint(&out, (*(CVector*)&this->field_56c));
        } else {
            CVector* p = PosOf_5fd(this);
            CVector* q = PosOf_5fd(on);
            CVector r = {p->x - q->x, p->y - q->y, (float)(p->z - 1.0) - q->z};
            CVector c;
            CVector* w = CrossProduct_5b3220(&c, (CVector*)on->m_turnSpeed, &r);
            s.x = on->m_moveSpeed[0] + w->x;
            s.y = on->m_moveSpeed[1] + w->y;
            s.z = on->m_moveSpeed[2] + w->z;
            float k = (float)(((CVector*)on->m_turnSpeed)->MagnitudeSqr() * -1.0);
            s.x = gTimeStep * (k * r.x) + s.x;
            s.y = r.y * k * gTimeStep + s.y;
            s.z = gTimeStep * (k * r.z) + s.z;
            m_moveSpeed[2] = s.z;
        }
        d.x = want[0] + s.x - m_moveSpeed[0];
        d.y = want[1] + s.y - m_moveSpeed[1];
        field_558 = ((CPhysical*)field_568)->m_turnSpeed[2] * gTimeStep + field_558;
        field_55c = ((CPhysical*)field_568)->m_turnSpeed[2] * gTimeStep + field_55c;
    }
    on = (CPhysical*)field_568;
    float mag, lim;
    if (!on || on->m_attachedTo || ((on->m_physicalFlags & 4) && !(on->m_physicalFlags & 8))) {
        if (!(field_474 & 0x100000) || on)
            goto apply;
        mag = d.Magnitude();
        lim = (float)(gTimeStep * 0.01);
        if (mag <= lim)
            goto apply;
    } else {
        mag = d.Magnitude();
        if ((on->m_typeStatus & 7) == 2) {
            if (m_pedState == 0x36)
                lim = (float)(gTimeStep * 0.002);
            else {
                int vt = ((CVehicle*)on)->m_nVehicleType;
                lim = mag;
                if (vt == 9 && 0.04f < ((CVector*)on->m_moveSpeed)->MagnitudeSqr())
                    lim = (float)(gTimeStep * 0.0002);
                else if (vt == 0)
                    lim = (float)(gTimeStep * 0.01);
            }
        } else
            lim = (float)(gTimeStep * 0.01);
        if (mag <= lim)
            goto apply;
    }
    d.x = lim / mag * d.x;
    d.y = lim / mag * d.y;
apply:
    m_moveSpeed[0] = d.x + m_moveSpeed[0];
    m_moveSpeed[1] = m_moveSpeed[1] + d.y;
}

struct CBuoyancy_5fd {
    bool Func_6f8240(CPhysical* e, float f, CVector* centre, CVector* force); // 0x6f8240
};
extern CBuoyancy_5fd gBuoyancy; // 0xcac938
extern float gWaterLevel_5fd;   // 0xcac99c (set by 0x6f8240)
bool ProcessVerticalLine(CVector* pos, float zStop, void* colPoint, CEntity** hit, bool b0, bool b1, bool b2,
                         bool b3, bool b4, bool b5, int* b6); // 0x5807f0 (last arg: passed on as 0x4162c0's stored-triangle pointer)
struct CPlaceable_410 {
    CMatrix* GetMatrix(); // 0x410120
};
float Func_578d80();                                                                      // 0x578d80
float Func_578da0();                                                                      // 0x578da0
float Func_578dc0();                                                                      // 0x578dc0
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
struct CFx_5fd {
    void Func_4a7890(CVector* pos); // 0x4a7890 (splash)
};
extern CFx_5fd gFx;         // 0xb125e0
extern CAudioEngine gAudio; // 0x93c998
// CEventInWater (EventClasses.h) is abstract there; built and destroyed by hand in a local buffer
struct CEventInWater_5fd {
    void Ctor(float f); // 0x4b8c80
    void Dtor();        // 0x4b8cd0
    char d[0x40];
};
struct CTaskSwim_5fd {
    char pad[0x54];
    float field_54;
};

// in water: buoyancy force, splash on entering, the in-water event or the swim task's timer
// 0x5fdc70
void CPed::ProcessBuoyancy() {
    char* self = (char*)this;
    float k = 1.1f;
    if (field_46c & 0x100)
        return;
    if (m_pedState == 0x37 || m_pedState == 0x36)
        k = 1.8f;
    k = (float)(m_mass * 0.008 * k);
    CVector centre, force;
    if (!gBuoyancy.Func_6f8240(this, k, &centre, &force)) {
        m_physicalFlags &= ~0x8000000u;
        if (Intel_5fd(this)->GetTaskSwim())
            ((CTaskSwim_5fd*)Tasks_5fd(this)->GetSimplestActiveTask())->field_54 = 1000.0f;
        return;
    }
    if ((field_46c & 1) && field_584) {
        CPhysical* v = (CPhysical*)field_584;
        if ((v->m_typeStatus & 7) == 2 && ((CVehicle*)v)->m_nVehicleType == 5 && !(v->m_physicalFlags & 0x20000000)) {
            m_physicalFlags &= ~0x100u;
            if (Intel_5fd(this)->GetTaskSwim()) {
                float ts = gTimeStep;
                CTaskSwim_5fd* t = (CTaskSwim_5fd*)Tasks_5fd(this)->GetSimplestActiveTask();
                t->field_54 = ts + t->field_54;
            }
            return;
        }
    }
    if (m_playerData) {
        CVector pos = *PosOf_5fd(this);
        char colPoint[0x2c];
        CEntity* hit;
        if (ProcessVerticalLine(&pos, (float)(pos.z - 3.0), colPoint, &hit, false, true, false, false, false, false, false) && (hit->m_typeStatus & 7) == 2 && ((CVehicle*)hit)->m_nVehicleType == 5 && !(((CPhysical*)hit)->m_physicalFlags & 0x20000000) && 0.0f < ((CPlaceable_410*)hit)->GetMatrix()->at.z) {
            m_physicalFlags &= ~0x100u;
            return;
        }
    }
    Func_578d80();
    Func_578da0();
    Func_578dc0();
    rand();
    if (!(m_physicalFlags & 0x8000000) && m_moveSpeed[2] < -0.01f) {
        float ts = gTimeStep;
        CVector d = {ts * m_moveSpeed[0], m_moveSpeed[1] * ts, ts * m_moveSpeed[2]};
        d.x = (float)(d.x * 4.0);
        d.y = (float)(d.y * 4.0);
        d.z = (float)(4.0 * d.z);
        CVector* p = PosOf_5fd(this);
        CVector q = {d.x + p->x, p->y + d.y, p->z + d.z};
        CVector at = q;
        float level = q.z;
        if (GetWaterLevel(q.x, q.y, q.z, &level, true, 0)) {
            at.z = level;
            gFx.Func_4a7890(&at);
            gAudio.ReportWaterSplash(this, -100.0f, 1);
        }
    }
    m_physicalFlags |= 0x8000100;
    ApplyMoveForce(force);
    if (!(gTimeStep * 0.008 < force.z / m_mass) && !(PosOf_5fd(this)->z + 0.6 < gWaterLevel_5fd)) {
        if ((field_46c & 1) && Intel_5fd(this)->GetTaskSwim()) {
            float ts = gTimeStep;
            CTaskSwim_5fd* t = (CTaskSwim_5fd*)Tasks_5fd(this)->GetSimplestActiveTask();
            t->field_54 = ts + t->field_54;
            return;
        }
        if (!m_playerData)
            return;
        CVector off = {0.0f, 0.0f, 0.1f};
        GetTransformedBonePosition(&off, 5, 0);
        if (gWaterLevel_5fd <= off.z)
            return;
        ((CPlayerPed*)this)->Func_627620(1, 1.0f);
        return;
    }
    bool stop = false;
    if (m_pedType != 0 && m_pedType != 1) {
        field_46c &= ~1u;
        field_470 |= 0x80000;
        CEventInWater_5fd ev;
        ev.Ctor(0.75f);
        ((CEventGroup*)((char*)m_intelligence + 0x68))->Add((CEvent*)(&ev), false);
        ev.Dtor();
    } else {
        if (Intel_5fd(this)->GetTaskSwim()) {
            ((CTaskSwim_5fd*)Tasks_5fd(this)->GetSimplestActiveTask())->field_54 = 0.0f;
            stop = true;
        } else if (Tasks_5fd(this)->GetSimplestActiveTask() && Tasks_5fd(this)->GetSimplestActiveTask()->GetTaskType() == 0xfe)
            stop = true;
        else {
            CEventInWater_5fd ev;
            ev.Ctor((float)(force.z / (m_mass * 0.008 * gTimeStep)));
            ((CEventGroup*)((char*)m_intelligence + 0x68))->Add((CEvent*)(&ev), false);
            ev.Dtor();
        }
        field_46c &= ~1u;
        field_470 |= 0x80000;
        if (stop)
            return;
    }
    float f = (float)pow(0.9f, gTimeStep);
    m_moveSpeed[0] = f * m_moveSpeed[0];
    m_moveSpeed[1] = m_moveSpeed[1] * f;
    if (m_moveSpeed[2] < 0.0f)
        m_moveSpeed[2] = f * m_moveSpeed[2];
}

class CTypedBulkCall_61ce70 {
public:
    void Call(int); // 0x61ce70
};

// 0x5fc410
void CPed::Func_5fc410() {
    int param_1 = (intptr_t)this;
    if ((this->m_pedType != 0) && (this->m_pedType != 1)) {
        if (this->m_createdBy != '\x02') {
            ((CTypedBulkCall_61ce70*)((*(int*)&this->m_intelligence)))->Call((int)((int)*(char*)((*(int*)&this->m_pedStats) + 0x32)));
            return;
        }
        ((CTypedBulkCall_61ce70*)((*(int*)&this->m_intelligence)))->Call((int)(-1));
        return;
    }
    ((CTypedBulkCall_61ce70*)((*(int*)&this->m_intelligence)))->Call((int)(-2));
    return;
}

// Callees and pinned constants of 0x5fc460, 0x5fc570 and 0x5fd040 (names by address, not checked against other units).
float Func_54ced0(float, float, float, float);                                                  // 0x54ced0 (atan2-like)
extern double gAngK_8a1fa8;                                                                     // 0x8a1fa8
extern double gAngD_8a2b68;                                                                     // 0x8a2b68
extern double gPi_8a1fb0;                                                                       // 0x8a1fb0
extern float gRadius_8a1fc8;                                                                    // 0x8a1fc8
extern double gOrigin_8a2570;                                                                   // 0x8a2570
extern double gStep_8a1dd0;                                                                     // 0x8a1dd0
extern double gLift_8a1dc0;                                                                     // 0x8a1dc0
extern double gEps_8b6ef8;                                                                      // 0x8b6ef8
extern double gSpan_8a2220;                                                                     // 0x8a2220
extern double gDelta_8a1e28;                                                                    // 0x8a1e28
extern double gDelta_8a2490;                                                                    // 0x8a2490
extern float gRadius_8a23c0;                                                                    // 0x8a23c0
CVector Func_674f20(CVehicle* vehicle, int door);                                               // 0x674f20
char Func_583820(CVector* a, CVector* b, bool, bool, bool, bool, bool, bool, bool);             // 0x583820
CEntity* Func_5831a0(float, float, float, float, CEntity*, bool, bool, bool, bool, bool, bool); // 0x5831a0 first entity in the sphere
void Func_624a40(CVector* p);                                                                   // 0x624a40
int Func_853e30();                                                                              // 0x853e30 (_ftol2_sse; the draft takes its result as the new best distance)

static float Wrap_5fc40e(float v, float pi) {
    if (v <= pi) {
        if (v < 0.0f)
            v = v + pi;
    } else
        v = v - pi;
    return v;
}

// 0x5fc460
// Is the bearing from this ped to `other` out of the window `limit` around the heading (+0x558)?
// Draft: the x87 compare flags packed into the original's return value are reduced to a bool.
bool CPed::Func_5fc460(CEntity* other, float limit) {
    char* self = (char*)this;
    CVector* a = PosOf_5fd(other);
    CVector* b = PosOf_5fd((CEntity*)self);
    float pi = (float)gPi_8a1fb0;
    float t = (float)(Func_54ced0(a->x, a->y, b->x, b->y) * gAngK_8a1fa8 / gAngD_8a2b68);
    t = Wrap_5fc40e(t, pi);
    float d = t - Wrap_5fc40e(this->field_558, pi);
    if (d < 0.0f)
        d = -d;
    if (limit < d || limit == d) {
        float r = pi - limit;
        if (d < r || d == r)
            return false;
    }
    return true;
}

// true when a vehicle-relative spot p is clear: ground probe, then the line test to the vehicle (no write)
static bool ClearAt_5fc40e(CPed* ped, CVector* vehPos, CVector p) {
    ped->SetPosnV(&p);
    if (ped->ProcessCollisionSectors())
        return false;
    return Func_583820(vehPos, &p, 1, 0, 0, 1, 0, 0, 0) != 0;
}

// 0x5fc570
// Draft of the placement search: the door spot, else the vehicle-side candidates in the original's order.
// Not reproduced: the fallback search (b set, nothing clear) and the flag/x87 details; the ped's
// position is written only where the original writes it (the side candidates).
bool CPed::PlaceClearOfVehicle(int door, CVehicle* v, bool b) {
    CPed* self = (CPed*)((char*)this);
    CEntity* veh = (CEntity*)v;
    CVector vehPos, pedPos, cur, tmp;
    CVector* pp = PosOf_5fd(this);
    float* vi;
    float* m;
    float* pf;
    float param2 = (float)door;
    float t, step, lift;
    bool ok = false;
    int k;

    if (!veh) {
        veh = (((CEntity*)this->field_58c));
        if (!veh)
            return false;
    }
    if ((*(unsigned char*)&this->field_474) & 1)
        return true;

    vi = (float*)veh->GetColModel();
    m = (*(float**)&veh->m_matrix);
    vehPos = *PosOf_5fd(veh);
    pedPos = *pp;
    unsigned char keepBit = (*(unsigned char*)&this->m_flags) & 1;
    (*(unsigned char*)&this->m_flags) &= 0xfe;
    self->m_physicalFlags |= 0x10000;
    (*(int*)&this->m_moveSpeed[0]) = 0;
    (*(int*)&this->m_moveSpeed[1]) = 0;
    (*(int*)&this->m_moveSpeed[2]) = 0;

    // the door spot: the vehicle's own door point, or the boat-special spots
    if (!((CVehicle*)veh)->Func_70be70() || ((CVehicle*)veh)->m_nVehicleType == 9) {
        if (param2 != 0.0f) {
            tmp = Func_674f20((CVehicle*)veh, (int)param2);
            pf = (float*)&tmp;
            cur.x = pf[0];
            cur.y = pf[1];
            cur.z = pf[2];
            ok = ClearAt_5fc40e(this, &vehPos, cur);
            if (!ok && ((CVehicle*)veh)->m_nVehicleType == 9 && (door == 10 || door == 11)) {
                tmp = Func_674f20((CVehicle*)veh, door == 11 ? 9 : 8);
                pf = (float*)&tmp;
                cur.x = pf[0];
                cur.y = pf[1];
                cur.z = pf[2];
                ok = ClearAt_5fc40e(this, &vehPos, cur);
            }
        }
    } else {
        cur.x = vehPos.x;
        cur.y = vehPos.y;
        cur.z = vi[3] + (float)gLift_8a1dc0 + vehPos.z;
        ok = ClearAt_5fc40e(this, &vehPos, cur);
    }

    if (!ok) {
        // side candidates: the ped's own offset projected on the vehicle's first axis, then the sweep
        float off = -vi[2] < vi[5] ? vi[5] : -vi[2];
        float dist = (float)(fabs(m[2]) * off + (vi[0] - (float)gEps_8b6ef8));
        if (door == 8 || door == 9)
            dist = (float)gEps_8b6ef8 + vi[3];
        float dot = dist - (m[2] * (pedPos.z - vehPos.z) + m[0] * (pedPos.x - vehPos.x) +
                            m[1] * (pedPos.y - vehPos.y));
        cur.x = pedPos.x + dot * m[0];
        cur.y = pedPos.y + m[1] * dot;
        cur.z = pedPos.z + dot * m[2];
        ok = ClearAt_5fc40e(this, &vehPos, cur);

        if (!ok) {
            step = (vi[4] - vi[1]) / (float)gSpan_8a2220;
            for (k = 0; k < 4 && !ok; k++) {
                t = (float)k * step + vi[1];
                cur.x = vehPos.x + dist * m[0] + t * m[4];
                cur.y = vehPos.y + dist * m[1] + t * m[5];
                cur.z = vehPos.z + dist * m[2] + t * m[6];
                *pp = cur;
                ok = ClearAt_5fc40e(this, &vehPos, cur);
            }
        }
        if (!ok) {
            t = vi[1] - (float)gEps_8b6ef8;
            cur.x = vehPos.x + t * m[4];
            cur.y = vehPos.y + t * m[5];
            cur.z = vehPos.z + t * m[6];
            ok = ClearAt_5fc40e(this, &vehPos, cur);
        }
        if (!ok) {
            t = vi[4] + (float)gEps_8b6ef8;
            cur.x = vehPos.x + t * m[4];
            cur.y = vehPos.y + t * m[5];
            cur.z = vehPos.z + t * m[6];
            ok = ClearAt_5fc40e(this, &vehPos, cur);
        }
        if (!ok) {
            cur.x = vehPos.x - dist * m[0] + vi[1] * m[4];
            cur.y = vehPos.y - dist * m[1] + vi[1] * m[5];
            cur.z = vehPos.z - dist * m[2] + vi[1] * m[6];
            ok = ClearAt_5fc40e(this, &vehPos, cur);
        }
        if (!ok) {
            cur.x = vehPos.x - dist * m[0] + vi[4] * m[4];
            cur.y = vehPos.y - dist * m[1] + vi[4] * m[5];
            cur.z = vehPos.z - dist * m[2] + vi[4] * m[6];
            ok = ClearAt_5fc40e(this, &vehPos, cur);
        }
        if (!ok && ((CVehicle*)veh)->m_nVehicleType == 0) {
            lift = vi[5];
            cur.x = vehPos.x + lift * m[8];
            cur.y = vehPos.y + lift * m[9];
            cur.z = vehPos.z + lift * m[10];
            CVector c2;
            c2.x = cur.x;
            c2.y = cur.y;
            c2.z = cur.z + (float)gLift_8a1dc0;
            ok = ClearAt_5fc40e(this, &vehPos, c2);
        }
    }

    // flags back (bit 0 of +0x1c restored, +0x40 bit 16 cleared)
    (*(unsigned char*)&this->m_flags) = ((*(unsigned char*)&this->m_flags) & 0xfe) | keepBit;
    self->m_physicalFlags &= 0xfffeffff;
    if (!ok) {
        if (!b)
            return false;
        gta_missing_at(0x5fce2b, "PlaceClearOfVehicle: fallback search (0x453020) not written");
    }
    this->field_474 |= 1;
    (*(int*)&this->m_moveSpeed[0]) = 0;
    (*(int*)&this->m_moveSpeed[1]) = 0;
    (*(int*)&this->m_moveSpeed[2]) = 0;
    (*(int*)&this->m_turnSpeed[0]) = 0;
    (*(int*)&this->m_turnSpeed[1]) = 0;
    (*(int*)&this->m_turnSpeed[2]) = 0;
    if (((CVehicle*)veh)->m_nVehicleType != 9 || b) {
        *(int*)&((CVehicle*)veh)->m_moveSpeed[0] = 0;
        *(int*)&((CVehicle*)veh)->m_moveSpeed[1] = 0;
        *(int*)&((CVehicle*)veh)->m_moveSpeed[2] = 0;
        *(int*)&((CVehicle*)veh)->m_turnSpeed[0] = 0;
        *(int*)&((CVehicle*)veh)->m_turnSpeed[1] = 0;
        *(int*)&((CVehicle*)veh)->m_turnSpeed[2] = 0;
        *(float*)&((CVehicle*)veh)->m_moveSpeed[2] = 0.0f - (float)gDelta_8a1e28;
    }
    return true;
}

// 0x5fd040
// Grid search (15 x 15 steps) around the ped for a free spot; the nearer candidate that passes the
// line test wins, the other class is the fallback. Both candidates are written to the ped.
void CPed::MoveToNearbyFreeSpot() {
    float best1 = 999.0f, best2 = 999.0f;
    CVector c1, c2;
    bool got1 = false, got2 = false;
    CEntity* lastProbe = (CEntity*)(intptr_t)0xf; // the original keeps the last second-probe result in edi (starts as 0xf)
    CVector* me = PosOf_5fd(this);
    float y = me->y - (float)gOrigin_8a2570;
    float z = me->z;

    for (int iy = 15; iy != 0; iy--) {
        float* ref = (float*)this->GetPosition();
        CVector p = {ref[0] - (float)gOrigin_8a2570, y, z};
        for (int ix = 15; ix != 0; ix--) {
            Func_624a40(&p);
            if (Func_5831a0(p.x, p.y, p.z, (float)gRadius_8a1fc8, this, 1, 0, 0, 1, 0, 0) == 0) {
                ref = (float*)this->GetPosition();
                float d = (p.z - ref[2]) * (p.z - ref[2]) + (p.x - ref[0]) * (p.x - ref[0]) +
                          (p.y - ref[1]) * (p.y - ref[1]);
                lastProbe = Func_5831a0(p.x, p.y, p.z, (float)gRadius_8a1fc8, this, 0, 1, 0, 0, 0, 0);
                if (lastProbe == 0) {
                    if (d < best1) {
                        best1 = (float)Func_853e30();
                        c1 = p;
                        got1 = true;
                    }
                } else if (d < best2) {
                    best2 = (float)Func_853e30();
                    c2 = p;
                    got2 = true;
                }
            }
            p.x = p.x + (float)gStep_8a1dd0;
        }
        y = (float)gStep_8a1dd0 + y;
    }

    if (got1) {
        *PosOf_5fd(this) = c1;
        return;
    }
    if (!got2)
        return;
    float* vi = (float*)lastProbe->GetColModel(); // sic: edi = the last second probe's entity (ecx of 0x545010)
    c2.z = c2.z + vi[5];
    *PosOf_5fd(this) = c2;
}

class CNextBulkCall_550650 {
public:
    short Call(); // 0x550650
};
class CNextBulkCall_550700 {
public:
    short Call(); // 0x550700
};
extern float gNextDraft_8a3410;                        // 0x8a3410
extern float gNextDraft_8b6f00;                        // 0x8b6f00
float NextBulkCall_54ca40(float);                      // 0x54ca40
float NextBulkCall_54cae0(float, float, float, float); // 0x54cae0
unsigned short* NextBulkCall_550530(int);              // 0x550530

// Field offsets follow the original object layout.
extern const float g_8a1d68;                                                                                                  // 0x8a1d68
extern float gFlt_8a1bc4;                                                                                                     // 0x8a1bc4
char Func_584a90(float* a, float* b, void* cp, void* hit, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12); // 0x584a90 (line of sight)
class CSightCheck_5fd {
public:
    bool Func_5fd2b0(CEntity* other, bool flag);
};

// 0x5fd2b0
bool CSightCheck_5fd::Func_5fd2b0(CEntity* other, bool flag) {
    CEntity* self = (CEntity*)this;
    float* sp = (float*)PosOf_5fd(self);
    float* op = (float*)PosOf_5fd(other);
    float* up = (float*)((char*)self->m_matrix + 0x10);
    float dx = op[0] - sp[0];
    float dy = op[1] - sp[1];
    if (!flag) {
        if (dy * up[1] + dx * up[0] < g_8a1d68)
            return false;
        float dist = sqrt(dy * dy + dx * dx);
        if (gFlt_8a1bc4 <= dist)
            return false;
    }
    float from[3] = {sp[0], sp[1], sp[2] + 1.0f};
    float to[3] = {op[0], op[1], op[2]};
    if ((((unsigned char*)other)[0x36] & 7) == 3)
        to[2] += 1.0f;
    char cp[44];
    // sic: the original passes the address of its bool argument as the hit-entity slot
    char hit = Func_584a90(from, to, cp, (void*)&flag, 1, 0, 0, flag, 0, 0, 0, flag);
    return hit == 0;
}

struct CSortByDist_5fd {
    float* GetRefPos(); // 0x404b30
    void Sort(CEntity** arr, int lo, int hi);
};

static float DistTo_5fd(float* ref, CEntity* e) {
    float* p = (float*)PosOf_5fd(e);
    float dx = ref[0] - p[0];
    float dy = ref[1] - p[1];
    float dz = ref[2] - p[2];
    return sqrt(dx * dx + dy * dy + dz * dz);
}

// 0x5fd430
void CSortByDist_5fd::Sort(CEntity** arr, int lo, int hi) {
    while (lo < hi) {
        int i = lo;
        int j = hi;
        float pivot = DistTo_5fd((float*)PosOf_5fd((CEntity*)this), arr[(lo + hi) / 2]);
        do {
            while (DistTo_5fd(GetRefPos(), arr[i]) < pivot)
                i++;
            while (pivot < DistTo_5fd(GetRefPos(), arr[j]))
                j--;
            if (j < i)
                break;
            CEntity* t = arr[i];
            arr[i] = arr[j];
            arr[j] = t;
            j--;
            i++;
        } while (i <= j);
        Sort(arr, lo, j);
        lo = i;
    }
}

// 0x5fd6a0
long double CPed::Func_5fd6a0(float param_2) {
    int param_1 = (intptr_t)this;
    int iVar1;
    float fVar2;
    short sVar3;
    void* pvVar4;
    long double fVar5;

    if (((this->m_pedType == 0) || (this->m_pedType == 1)) &&
        ((*(int*)&this->m_playerData) != 0)) {
        pvVar4 = NextBulkCall_550530((int)(0));
        sVar3 = ((CNextBulkCall_550650*)(pvVar4))->Call();
        fVar2 = (float)(int)sVar3;
        pvVar4 = NextBulkCall_550530((int)(0));
        sVar3 = ((CNextBulkCall_550700*)(pvVar4))->Call();
        if ((float)(int)sVar3 == 0.0) {
            if (fVar2 <= 0.0) {
                if (fVar2 < 0.0) {
                    *(unsigned int*)((*(int*)&this->m_playerData) + 0x50) = 1.5707964f;
                }
            } else {
                *(unsigned int*)((*(int*)&this->m_playerData) + 0x50) = -1.5707964f;
            }
        } else {
            iVar1 = (*(int*)&this->m_playerData);
            fVar5 = (long double)NextBulkCall_54cae0((float)(0), (float)(0), (float)(-fVar2), (float)((float)(int)sVar3));
            *(float*)(iVar1 + 0x50) = (float)fVar5;
        }
        fVar5 = (long double)NextBulkCall_54ca40((float)(*(float*)((*(int*)&this->m_playerData) + 0x50) + param_2));
        return fVar5;
    }
    return (long double)0;
}
