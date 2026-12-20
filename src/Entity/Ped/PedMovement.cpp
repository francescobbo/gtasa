// Boundary: unproven: every function is a CPed:: method and the run is contiguous, but objmap gives no split
// inside the CPed run (0x5faa00-0x5fe210). Named by content: movement helpers.
#include "tasks/TaskSimpleClasses.h"
#include "ColPoint.h"
#include "ColModel.h"
#include "Maths.h"
// CPed movement helpers (move speed from the wanted one, buoyancy).
// Placeholder names wherever no evidence names them; fields by offset.
#include <math.h>
#include "SurfaceInfos.h"
#include "AudioEngine.h"
#include "EventGroup.h"
#include <stdlib.h>
#include "Task.h"
#include "PlayerPed.h"
#include "PedIntelligence.h"
#include "Vehicle.h"
#include "Vector2D.h"
#include "Buoyancy.h"
#include "FxManager.h"
#include "PedIntelligence.h"
#include "Pad.h"
#include "Placeable.h"
#include "events/EventClasses.h"
#include "AEAudioGameState.h"
#include "AEAudioPlatform.h"
#include "World.h"
#include "PathFind.h"
#include "PathNode.h"
#include "PedRelations.h"
#include "CarEnterExit.h" // 0x674f20 CCarEnterExit::GetPositionToOpenCarDoor

extern float gTimeStep;             // 0xc0fd50
extern CSurfaceInfos gSurfaceInfos; // 0xc0c750
static inline CVector* PosOf_5fd(CEntity* e) {
    return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
}
static inline CPedIntelligence* Intel_5fd(CPed* p) { return p->m_intelligence; }
static inline CTaskManager* Tasks_5fd(CPed* p) { return &p->m_intelligence->m_TaskMgr; }

// the move speed towards the wanted one (+0x550), relative to what the ped stands on (+0x568), with a
// per-step limit; the heading from +0x558
// 0x5fd7b0
void CPed::UpdateMoveSpeed() {
    if (gReplayMode == 1)
        return;
    if (!(m_nPedFlags & 1)) {
        if (!Intel_5fd(this)->GetTaskSwim() && !Intel_5fd(this)->GetTaskJetPack()) {
            CTask* t = m_intelligence->m_TaskMgr.primary[3];
            if (!t || t->GetTaskType() != 0x6c)
                return;
        }
        if (m_matrix)
            m_matrix->SetRotateZOnly(m_fCurrentRotation);
        else
            m_placement.heading = m_fCurrentRotation;
        return;
    }
    if (m_attachedTo)
        return;
    if (m_matrix)
        m_matrix->SetRotateZOnly(m_fCurrentRotation);
    else
        m_placement.heading = m_fCurrentRotation;
    CVector2D d;
    CPhysical* on = (CPhysical*)m_standingOnEntity;
    if (!on) {
        if (!gSurfaceInfos.IsSteepSlope(this->m_nContactSurface) || (m_surfaceNormal.x == 0.0f && m_surfaceNormal.y == 0.0f)) {
            d.x = m_fAnimMovingShiftX - m_vecMoveSpeed.x;
            d.y = m_fAnimMovingShiftY - m_vecMoveSpeed.y;
        } else {
            CVector2D n;
            n.x = m_surfaceNormal.x;
            n.y = m_surfaceNormal.y;
            n.Normalise();
            m_vecMoveSpeed.x = 0.0f;
            m_vecMoveSpeed.y = 0.0f;
            m_vecMoveSpeed.z = -0.001f;
            d.x = m_fAnimMovingShiftX + n.x * 0.02f;
            d.y = m_fAnimMovingShiftY + n.y * 0.02f;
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
            s = *on->GetSpeedAtPoint(&out, this->m_contactOffset);
        } else {
            CVector* p = PosOf_5fd(this);
            CVector* q = PosOf_5fd(on);
            CVector r = CVector(p->x - q->x, p->y - q->y, (float)(p->z - 1.0) - q->z);
            CVector c;
            CVector* w = (&(c = CrossProduct(*((CVector*)(&on->m_vecTurnSpeed.x)), r)));
            s.x = on->m_vecMoveSpeed.x + w->x;
            s.y = on->m_vecMoveSpeed.y + w->y;
            s.z = on->m_vecMoveSpeed.z + w->z;
            float k = (float)(((CVector*)(&on->m_vecTurnSpeed.x))->MagnitudeSqr() * -1.0);
            s.x = gTimeStep * (k * r.x) + s.x;
            s.y = r.y * k * gTimeStep + s.y;
            s.z = gTimeStep * (k * r.z) + s.z;
            m_vecMoveSpeed.z = s.z;
        }
        d.x = m_fAnimMovingShiftX + s.x - m_vecMoveSpeed.x;
        d.y = m_fAnimMovingShiftY + s.y - m_vecMoveSpeed.y;
        m_fCurrentRotation = ((CPhysical*)m_standingOnEntity)->m_vecTurnSpeed.z * gTimeStep + m_fCurrentRotation;
        m_fAimingRotation = ((CPhysical*)m_standingOnEntity)->m_vecTurnSpeed.z * gTimeStep + m_fAimingRotation;
    }
    on = (CPhysical*)m_standingOnEntity;
    float mag, lim;
    if (!on || on->m_attachedTo || ((on->m_physicalFlags & 4) && !(on->m_physicalFlags & 8))) {
        if (!(m_nThirdPedFlags & 0x100000) || on)
            goto apply;
        mag = d.Magnitude();
        lim = (float)(gTimeStep * 0.01f);
        if (mag <= lim)
            goto apply;
    } else {
        mag = d.Magnitude();
        if ((on->m_typeStatus & 7) == 2) {
            if (m_pedState == 0x36)
                lim = (float)(gTimeStep * 0.002f);
            else {
                int vt = ((CVehicle*)on)->m_nVehicleType;
                lim = mag;
                if (vt == 9 && 0.04f < ((CVector*)(&on->m_vecMoveSpeed.x))->MagnitudeSqr())
                    lim = (float)(gTimeStep * (double)0.00020000001f);
                else if (vt == 0)
                    lim = (float)(gTimeStep * 0.01f);
            }
        } else
            lim = (float)(gTimeStep * 0.01f);
        if (mag <= lim)
            goto apply;
    }
    d.x = lim / mag * d.x;
    d.y = lim / mag * d.y;
apply:
    m_vecMoveSpeed.x = d.x + m_vecMoveSpeed.x;
    m_vecMoveSpeed.y = m_vecMoveSpeed.y + d.y;
}

float Func_578d80();                                                                      // 0x578d80
float Func_578da0();                                                                      // 0x578da0
float Func_578dc0();                                                                      // 0x578dc0
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
extern CAudioEngine AudioEngine; // 0x93c998

// CPed::IsPlayer (out-of-line copy: 0x5fb9a0), inlined in the original; its bool result gives the original's block order
static inline bool IsPlayer_5fc410(CPed* p) { return p->m_pedType == 0 || p->m_pedType == 1; }

// The Android vehicle type, active task and event helpers inline here in Steam.
static inline int BaseVehicleType_5fd(CVehicle* vehicle) { return vehicle->m_nVehicleType; }
static inline CTask* ActiveTask_5fd(CPedIntelligence* intel) { return intel->m_TaskMgr.GetSimplestActiveTask(); }
static inline void AddEvent_5fd(CPedIntelligence* intel, CEvent& event) { intel->m_eventGroup.Add(&event, false); }

// in water: buoyancy force, splash on entering, the in-water event or the swim task's timer
// 0x5fdc70
void CPed::ProcessBuoyancy() {
    float k = 1.1f;
    if (m_nPedFlags & 0x100)
        return;
    if (m_pedState == 0x37 || m_pedState == 0x36)
        k = 1.8f;
    float buoyancy = m_mass * 0.008f * k;
    CVector centre, force;
    if (gBuoyancy.ProcessBuoyancy(this, buoyancy, &centre, &force)) {
        if ((m_nPedFlags & 1) && m_pContactEntity) {
            CPhysical* v = (CPhysical*)m_pContactEntity;
            if ((v->m_typeStatus & 7) == 2 && BaseVehicleType_5fd((CVehicle*)v) == 5 && !(v->m_physicalFlags & 0x20000000)) {
                m_physicalFlags &= ~0x100u;
                if (Intel_5fd(this)->GetTaskSwim()) {
                    float step = gTimeStep;
                    ((CTaskSimpleSwim*)ActiveTask_5fd(GetIntelligence()))->m_fSwimStopTime += step;
                }
                return;
            }
        }
        if (m_playerData) {
            CVector pos = *PosOf_5fd(this);
            // Keep the two assignments separate to match the x87 operand order after the boat check.
            float endZ = pos.z;
            endZ = (float)(endZ - 3.0);
            CColPoint colPoint;
            CEntity* hit;
            if (ProcessVerticalLine(&pos, endZ, &colPoint, &hit, false, true, false, false, false, false, false) &&
                (hit->m_typeStatus & 7) == 2 && BaseVehicleType_5fd((CVehicle*)hit) == 5 &&
                !(((CPhysical*)hit)->m_physicalFlags & 0x20000000) && hit->GetMatrix()->at.z > 0.0f) {
                m_physicalFlags &= ~0x100u;
                return;
            }
        }
        Func_578d80();
        Func_578da0();
        Func_578dc0();
        rand();
        if (!(m_physicalFlags & 0x8000000) && m_vecMoveSpeed.z < -0.01f) {
            CVector at = *PosOf_5fd(this) + m_vecMoveSpeed * gTimeStep * 4.0f;
            float level;
            if (GetWaterLevel(at.x, at.y, at.z, &level, true, 0)) {
                at.z = level;
                gFx.TriggerWaterSplash(&at);
                AudioEngine.ReportWaterSplash(this, -100.0f, 1);
            }
        }
        m_physicalFlags |= 0x8000100;
        ApplyMoveForce(force);
        if (force.z / m_mass > gTimeStep * 0.008f || gBuoyancy.m_fWaterLevel > PosOf_5fd(this)->z + 0.6f) {
            bool stop = false;
            if (IsPlayer_5fc410(this)) {
                if (Intel_5fd(this)->GetTaskSwim()) {
                    ((CTaskSimpleSwim*)ActiveTask_5fd(GetIntelligence()))->m_fSwimStopTime = 0.0f;
                    stop = true;
                } else if (ActiveTask_5fd(GetIntelligence()) && ActiveTask_5fd(GetIntelligence())->GetTaskType() == 0xfe)
                    stop = true;
                else {
                    CEventInWater ev((float)(force.z / (m_mass * 0.008f * gTimeStep)));
                    AddEvent_5fd(GetIntelligence(), ev);
                }
                m_nPedFlags &= ~1u;
                m_nSecondPedFlags |= 0x80000;
            } else {
                m_nPedFlags &= ~1u;
                m_nSecondPedFlags |= 0x80000;
                CEventInWater ev(0.75f);
                AddEvent_5fd(GetIntelligence(), ev);
            }
            if (stop)
                return;
            float f = pow(0.9f, gTimeStep);
            m_vecMoveSpeed.x = f * m_vecMoveSpeed.x;
            m_vecMoveSpeed.y = m_vecMoveSpeed.y * f;
            if (m_vecMoveSpeed.z < 0.0f)
                m_vecMoveSpeed.z = f * m_vecMoveSpeed.z;
        } else if ((m_nPedFlags & 1) && Intel_5fd(this)->GetTaskSwim()) {
            float step = gTimeStep;
            ((CTaskSimpleSwim*)ActiveTask_5fd(GetIntelligence()))->m_fSwimStopTime += step;
        } else if (GetPlayerData()) {
            CVector mouth(0.0f, 0.0f, 0.1f);
            GetTransformedBonePosition(&mouth, 5, 0);
            if (mouth.z < gBuoyancy.m_fWaterLevel)
                ((CPlayerPed*)this)->HandlePlayerBreath(1, 1.0f);
        }
    } else {
        m_physicalFlags &= ~0x8000000u;
        if (Intel_5fd(this)->GetTaskSwim())
            ((CTaskSimpleSwim*)ActiveTask_5fd(GetIntelligence()))->m_fSwimStopTime = 1000.0f;
    }
}


// 0x5fc410
void CPed::SetPedDefaultDecisionMaker() {
    if (IsPlayer_5fc410(this))
        m_intelligence->SetPedDecisionMakerType(-2);
    else if (m_createdBy != 2)
        m_intelligence->SetPedDecisionMakerType((signed char)m_pedStats->m_nDefaultDecisionMaker);
    else
        m_intelligence->SetPedDecisionMakerType(-1);
}

// Callees and pinned constants of 0x5fc460, 0x5fc570 and 0x5fd040 (names by address, not checked against other units).
float GetAngleBetweenPoints(float x1, float y1, float x2, float y2);
extern int __cdecl _ftol2_sse(...); // 0x853e30 (_ftol2_sse; the draft takes its result as the new best distance)                                                  // 0x54ced0 (atan2-like)
CEntity* TestSphereAgainstWorld(CVector centre, float radius, CEntity* ignore, bool buildings, bool vehicles, bool peds, bool objects, bool dummies, bool checkTime); // 0x5831a0 first entity in the sphere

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
bool CPed::CanSeeEntity(CEntity* other, float limit) {
    CVector* a = PosOf_5fd(other);
    CVector* b = PosOf_5fd(this);
    float pi = (float)6.2831854820251465;
    float t = (float)(GetAngleBetweenPoints(a->x, a->y, b->x, b->y) * 3.1415927410125732 / 180.0);
    t = Wrap_5fc40e(t, pi);
    float d = t - Wrap_5fc40e(this->m_fCurrentRotation, pi);
    if (d < 0.0f)
        d = -d;
    if (limit < d || limit == d) {
        float r = pi - limit;
        if (d < r || d == r)
            return false;
    }
    return true;
}

// true when the ped (already at the spot p) is clear: ground probe, then the line test to the vehicle
// (the original inlines both helpers at every candidate)
static __forceinline bool Probe_5fc570(CPed* ped, CVector* vehPos, CVector* p) {
    if (ped->ProcessCollisionSectors())
        return false;
    return IsLineOfSightClear(vehPos, p, 1, 0, 0, 1, 0, 0, 0) != 0;
}

// the same after moving the ped to p
static __forceinline bool ClearAt_5fc40e(CPed* ped, CVector* vehPos, CVector* p) {
    ped->SetPosnV(p);
    return Probe_5fc570(ped, vehPos, p);
}

// 0x5fc570
// Draft of the placement search: the door spot, else the vehicle-side candidates in the original's order.
// Not reproduced: the fallback search (b set, nothing clear) and the flag/x87 details; the ped's
// position is written only where the original writes it (the side candidates).
bool CPed::PlaceClearOfVehicle(int door, CVehicle* v, bool b) {
    CPed* self = this;
    CEntity* veh = (CEntity*)v;
    CVector vehPos, pedPos, cur, tmp;
    CColModel* vi;
    CMatrix* m;
    float t, step, lift;
    bool ok = false;
    int k;

    if (!veh) {
        veh = ((CEntity*)this->m_pVehicle);
        if (!veh)
            return false;
    }
    if (this->m_nThirdPedFlags & 1)
        return true;

    vi = veh->GetColModel();
    m = veh->m_matrix;
    vehPos = veh->m_matrix ? veh->m_matrix->pos : *veh->m_placement.GetPos();
    pedPos = *PosOf_5fd(this);
    unsigned char keepBit = this->m_flagBits.bit0;
    this->m_flagBits.bit0 = 0;
    self->m_physicalFlags |= 0x10000;
    CWorld::pIgnoreEntity = veh;
    this->m_vecMoveSpeed.x = 0.0f;
    this->m_vecMoveSpeed.y = 0.0f;
    this->m_vecMoveSpeed.z = 0.0f;

    // the door spot: the vehicle's own door point, or the boat-special spots
    if (!((CVehicle*)veh)->IsOnItsSide() || ((CVehicle*)veh)->m_nVehicleType == 9) {
        if (door != 0) {
            CCarEnterExit::GetPositionToOpenCarDoor(&tmp, (CVehicle*)veh, door);
            cur.x = tmp.x;
            cur.y = tmp.y;
            cur.z = tmp.z;
            ok = ClearAt_5fc40e(this, &vehPos, &cur);
            if (!ok && ((CVehicle*)veh)->m_nVehicleType == 9 && (door == 10 || door == 11)) {
                CCarEnterExit::GetPositionToOpenCarDoor(&tmp, (CVehicle*)veh, door == 11 ? 9 : 8);
                cur.x = tmp.x;
                cur.y = tmp.y;
                cur.z = tmp.z;
                this->SetPosnV(&cur);
                if (!this->ProcessCollisionSectors())
                    goto los_5fc766;
            }
        }
    } else {
        cur.x = vehPos.x;
        cur.y = vehPos.y;
        cur.z = vi->m_vecMax.x + (float)1.0 + vehPos.z;
        this->SetPosnV(&cur);
        if (!this->ProcessCollisionSectors()) {
        los_5fc766:
            ok = IsLineOfSightClear(&vehPos, &cur, 1, 0, 0, 1, 0, 0, 0) != 0;
        }
    }

    if (!ok) {
        // side candidates: the ped's own offset projected on the vehicle's first axis, then the sweep
        float off = -vi->m_vecMin.z < vi->m_vecMax.z ? vi->m_vecMax.z : -vi->m_vecMin.z;
        float dist = (fabs(m->right.z) * off + (vi->m_vecMin.x - (float)0.35499998927116394));
        if (door == 8 || door == 9)
            dist = (float)0.35499998927116394 + vi->m_vecMax.x;
        float dot = dist - (m->right.z * (pedPos.z - vehPos.z) + m->right.x * (pedPos.x - vehPos.x) +
                            m->right.y * (pedPos.y - vehPos.y));
        cur.x = pedPos.x + dot * m->right.x;
        cur.y = pedPos.y + m->right.y * dot;
        cur.z = pedPos.z + dot * m->right.z;
        ok = ClearAt_5fc40e(this, &vehPos, &cur);

        if (!ok) {
            step = (vi->m_vecMax.y - vi->m_vecMin.y) / (float)3.0;
            for (k = 0; k < 4 && !ok; k++) {
                t = (float)k * step + vi->m_vecMin.y;
                cur.x = vehPos.x + dist * m->right.x + t * m->up.x;
                cur.y = vehPos.y + dist * m->right.y + t * m->up.y;
                cur.z = vehPos.z + dist * m->right.z + t * m->up.z;
                *PosOf_5fd(this) = cur;
                ok = Probe_5fc570(this, &vehPos, &cur);
            }
        }
        if (!ok) {
            t = vi->m_vecMin.y - (float)0.35499998927116394;
            cur.x = vehPos.x + t * m->up.x;
            cur.y = vehPos.y + t * m->up.y;
            cur.z = vehPos.z + t * m->up.z;
            *PosOf_5fd(this) = cur;
            ok = Probe_5fc570(this, &vehPos, &cur);
        }
        if (!ok) {
            t = vi->m_vecMax.y + (float)0.35499998927116394;
            cur.x = vehPos.x + t * m->up.x;
            cur.y = vehPos.y + t * m->up.y;
            cur.z = vehPos.z + t * m->up.z;
            *PosOf_5fd(this) = cur;
            ok = Probe_5fc570(this, &vehPos, &cur);
        }
        if (!ok) {
            cur.x = vehPos.x - dist * m->right.x + vi->m_vecMin.y * m->up.x;
            cur.y = vehPos.y - dist * m->right.y + vi->m_vecMin.y * m->up.y;
            cur.z = vehPos.z - dist * m->right.z + vi->m_vecMin.y * m->up.z;
            *PosOf_5fd(this) = cur;
            ok = Probe_5fc570(this, &vehPos, &cur);
        }
        if (!ok) {
            cur.x = vehPos.x - dist * m->right.x + vi->m_vecMax.y * m->up.x;
            cur.y = vehPos.y - dist * m->right.y + vi->m_vecMax.y * m->up.y;
            cur.z = vehPos.z - dist * m->right.z + vi->m_vecMax.y * m->up.z;
            *PosOf_5fd(this) = cur;
            ok = Probe_5fc570(this, &vehPos, &cur);
        }
        if (!ok && ((CVehicle*)veh)->m_nVehicleType == 0) {
            lift = vi->m_vecMax.z;
            cur.x = vehPos.x + lift * m->at.x;
            cur.y = vehPos.y + lift * m->at.y;
            cur.z = vehPos.z + lift * m->at.z;
            CVector c2;
            c2.x = cur.x;
            c2.y = cur.y;
            c2.z = cur.z + (float)1.0;
            ok = ClearAt_5fc40e(this, &vehPos, &c2);
        }
    }

    // flags back (bit 0 of +0x1c restored, +0x40 bit 16 cleared)
    this->m_flagBits.bit0 = keepBit;
    CWorld::pIgnoreEntity = 0;
    self->m_physicalFlags &= 0xfffeffff;
    if (!ok) {
        if (!b)
            return false;
        // fallback: the nearer of the closest car node and ped node to the vehicle
        CNodeAddress carNode = gPaths.FindNodeClosestToCoors(vehPos, 1, 999999.9f, 0, 0, 0, 0, 0);
        CNodeAddress pedNode = gPaths.FindNodeClosestToCoors(vehPos, 0, 999999.9f, 0, 0, 0, 0, 0);
        bool haveCar = false;
        if (carNode.m_wAreaId != 0xffff) {
            haveCar = true;
            cur = (gPaths.NodesOf(carNode.m_wAreaId) + carNode.m_wNodeId)->GetPos();
        }
        if (pedNode.m_wAreaId != 0xffff) {
            CPathNode* pn = gPaths.NodesOf(pedNode.m_wAreaId) + pedNode.m_wNodeId;
            CVector d1, d2; // operator- is inline in the original
            CVector pnPos = pn->GetPos();
            d1.x = pnPos.x - vehPos.x;
            d1.y = pnPos.y - vehPos.y;
            d1.z = pnPos.z - vehPos.z;
            d2.x = cur.x - vehPos.x;
            d2.y = cur.y - vehPos.y;
            d2.z = cur.z - vehPos.z;
            if (d1.Magnitude2D() < d2.Magnitude2D())
                cur = pn->GetPos();
        } else if (!haveCar)
            return false;
        CPedPlacement::FindZCoorForPed(&cur);
        this->SetPosnV(&cur);
        float heading = veh->GetHeading();
        if (this->m_matrix)
            this->m_matrix->SetRotateZOnly(heading);
        else
            this->m_placement.heading = heading;
        this->m_nThirdPedFlags |= 1;
        this->m_vecMoveSpeed.x = 0.0f;
        this->m_vecMoveSpeed.y = 0.0f;
        this->m_vecMoveSpeed.z = 0.0f;
        this->m_vecTurnSpeed.x = 0.0f;
        this->m_vecTurnSpeed.y = 0.0f;
        this->m_vecTurnSpeed.z = 0.0f;
        *(int*)&((CVehicle*)veh)->m_vecMoveSpeed.x = 0;
        *(int*)&((CVehicle*)veh)->m_vecMoveSpeed.y = 0;
        *(int*)&((CVehicle*)veh)->m_vecMoveSpeed.z = 0;
        *(int*)&((CVehicle*)veh)->m_vecTurnSpeed.x = 0;
        *(int*)&((CVehicle*)veh)->m_vecTurnSpeed.y = 0;
        *(int*)&((CVehicle*)veh)->m_vecTurnSpeed.z = 0;
        *(&((CVehicle*)veh)->m_vecMoveSpeed.z) = 0.0f + 0.02f;
        return true;
    }
    this->m_nThirdPedFlags |= 1;
    this->m_vecMoveSpeed.x = 0.0f;
    this->m_vecMoveSpeed.y = 0.0f;
    this->m_vecMoveSpeed.z = 0.0f;
    this->m_vecTurnSpeed.x = 0.0f;
    this->m_vecTurnSpeed.y = 0.0f;
    this->m_vecTurnSpeed.z = 0.0f;
    if (((CVehicle*)veh)->m_nVehicleType != 9 || b) {
        *(int*)&((CVehicle*)veh)->m_vecMoveSpeed.x = 0;
        *(int*)&((CVehicle*)veh)->m_vecMoveSpeed.y = 0;
        *(int*)&((CVehicle*)veh)->m_vecMoveSpeed.z = 0;
        *(int*)&((CVehicle*)veh)->m_vecTurnSpeed.x = 0;
        *(int*)&((CVehicle*)veh)->m_vecTurnSpeed.y = 0;
        *(int*)&((CVehicle*)veh)->m_vecTurnSpeed.z = 0;
        *(&((CVehicle*)veh)->m_vecMoveSpeed.z) = 0.0f - (float)0.05000000074505806;
    }
    return true;
}

// 0x5fd040
// Grid search (15 x 15 steps) around the ped for a free spot; the nearer candidate that passes the
// line test wins, the other class is the fallback. Both candidates are written to the ped.
void CPed::MoveToNearbyFreeSpot() {
    int best1 = 999, best2 = 999; // ints in the original: fild + the converted squared distance
    CVector c1, c2;
    bool got1 = false, got2 = false;
    CEntity* lastProbe = (CEntity*)(intptr_t)0xf; // the original keeps the last second-probe result in edi (starts as 0xf)
    CVector* me = PosOf_5fd(this);
    float y = me->y - (float)3.5;
    float z = me->z;

    for (int iy = 15; iy != 0; iy--) {
        CVector* ref = this->GetPosition();
        CVector p = CVector(ref->x - (float)3.5, y, z);
        for (int ix = 15; ix != 0; ix--) {
            CPedPlacement::FindZCoorForPed(&p);
            if (TestSphereAgainstWorld(p, 0.6f, this, 1, 0, 0, 1, 0, 0) == 0) {
                ref = this->GetPosition();
                float d = (p.z - ref->z) * (p.z - ref->z) + (p.x - ref->x) * (p.x - ref->x) +
                          (p.y - ref->y) * (p.y - ref->y);
                lastProbe = TestSphereAgainstWorld(p, 0.6f, this, 0, 1, 0, 0, 0, 0);
                if (lastProbe == 0) {
                    if (d < best1) {
                        best1 = (int)d;
                        c1 = p;
                        got1 = true;
                    }
                } else if (d < best2) {
                    best2 = (int)d;
                    c2 = p;
                    got2 = true;
                }
            }
            p.x = p.x + (float)0.5;
        }
        y = (float)0.5 + y;
    }

    if (got1) {
        *PosOf_5fd(this) = c1;
        return;
    }
    if (!got2)
        return;
    CColModel* vi = lastProbe->GetColModel(); // sic: edi = the last second probe's entity (ecx of 0x545010)
    c2.z = c2.z + vi->m_vecMax.z;
    *PosOf_5fd(this) = c2;
}

float LimitAngle(float);                      // 0x54ca40
float GetRadianAngleBetweenPoints(float x1, float y1, float x2, float y2); // 0x54cae0

// Field offsets follow the original object layout.
// 0x5fd2b0
bool CPed::OurPedCanSeeThisEntity(CEntity* other, bool flag) {
    CEntity* self = (CEntity*)this;
    CVector* sp = PosOf_5fd(self);
    CVector* op = PosOf_5fd(other);
    float* up = &self->m_matrix->up.x;
    float dx = op->x - sp->x;
    float dy = op->y - sp->y;
    if (!flag) {
        if (dy * up[1] + dx * up[0] < 0.0f)
            return false;
        float dist = sqrt(dy * dy + dx * dx);
        if (40.0f <= dist)
            return false;
    }
    float from[3] = {sp->x, sp->y, sp->z + 1.0f};
    float to[3] = {op->x, op->y, op->z};
    if ((other->m_typeStatus & 7) == 3)
        to[2] += 1.0f;
    CColPoint cp;
    // sic: the original passes the address of its bool argument as the hit-entity slot
    char hit = ProcessLineOfSight((CVector*)from, (CVector*)to, &cp, (CEntity**)&flag, 1, 0, 0, flag, 0, 0, 0, flag);
    return hit == 0;
}

static float DistTo_5fd(CVector* ref, CEntity* e) {
    CVector* p = PosOf_5fd(e);
    float dx = ref->x - p->x;
    float dy = ref->y - p->y;
    float dz = ref->z - p->z;
    return sqrt(dx * dx + dy * dy + dz * dz);
}

// 0x5fd430
void CPed::SortEntitiesByDistance(CEntity** arr, int lo, int hi) {
    while (lo < hi) {
        int i = lo;
        int j = hi;
        float pivot = DistTo_5fd(PosOf_5fd((CEntity*)this), arr[(lo + hi) / 2]);
        do {
            while (DistTo_5fd(GetPosition(), arr[i]) < pivot)
                i++;
            while (pivot < DistTo_5fd(GetPosition(), arr[j]))
                j--;
            if (j < i)
                break;
            CEntity* t = arr[i];
            arr[i] = arr[j];
            arr[j] = t;
            j--;
            i++;
        } while (i <= j);
        SortEntitiesByDistance(arr, lo, j);
        lo = i;
    }
}

// 0x5fd6a0
long double CPed::WorkOutHeadingForMovingFirstPerson(float param_2) {
    int iVar1;
    float fVar2;
    short sVar3;
    CPad* pvVar4;
    long double fVar5;

    if (((this->m_pedType == 0) || (this->m_pedType == 1)) &&
        (this->m_playerData != 0)) {
        pvVar4 = CPad::GetPad(0);
        sVar3 = pvVar4->GetPedWalkLeftRight();
        fVar2 = (float)(int)sVar3;
        pvVar4 = CPad::GetPad(0);
        sVar3 = pvVar4->GetPedWalkUpDown();
        if ((float)(int)sVar3 == 0.0) {
            if (fVar2 <= 0.0) {
                if (fVar2 < 0.0) {
                    this->m_playerData->m_fFPSMoveHeading = HALF_PI;
                }
            } else {
                this->m_playerData->m_fFPSMoveHeading = -HALF_PI;
            }
        } else {
            fVar5 = (long double)GetRadianAngleBetweenPoints((float)0, (float)0, (-fVar2), ((float)(int)sVar3));
            this->m_playerData->m_fFPSMoveHeading = (float)fVar5;
        }
        fVar5 = (long double)LimitAngle((this->m_playerData->m_fFPSMoveHeading + param_2));
        return fVar5;
    }
    return (long double)0;
}
