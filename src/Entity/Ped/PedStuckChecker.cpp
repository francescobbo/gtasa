// Boundary: unproven: objmap low confidence (one object 0x61aec0-0x624ec0 per objmap); address run, named by dominant class
#define CEVENT_DTOR_OUT_OF_LINE // the original calls the CEvent dtor (0x4b3770) from these
#define CEVENTESCALATOR_CTOR_INLINE // the original inlines the CEventEscalator ctor into Clone
#define CEVENT_CTOR_OUT_OF_LINE // the original calls the CEvent ctor (0x4b3720) in CEventEscalator::Clone
#include "Ped.h"
#include <float.h>
#include "ColPoint.h"
#include "Maths.h"
#include "PedGroup.h"
#include "Clothes.h"
#include "Common.h"
#include <new>
#include "AnimBlendAggregate.h"
#include "PedObstacleRouting.h"
#include "DamageCalc.h"
#include "AttractorScanner.h"
#include "EntityScanner.h"
#include "Vehicle.h"
#include "Object.h"
#include "IkMgr.h"
#include "Fx.h"
#include "PedAttractorManager.h"
#include "EventHandler.h"
#include "TaskManager.h"
#include "EventGroup.h"
#include "Event.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include "PedIntelligence.h"
#include "tasks/TaskSimpleClasses.h"
#include "PedGroup.h"
#include "FireMgr.h"
#include "events/EventClasses.h"
#include "Task.h"
#include "Timer.h"
#include "DecisionMakers.h"
#include "RwCamera.h"
#include "Pool.h"
#include "Bike.h"
#include "tasks/TaskComplexClasses.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "Pool.h"
#include "InterestingEvents.h"
#include "LoadMonitor.h"
#include "Sector.h"
#include "Scripted2dEffects.h"
#include "AnimBlock.h"
#include "DataGlobalsC.h"
#include "Pools.h"
#include "DecisionChoice.h"
#include "Camera.h"
#include "Cam.h"
#include "rw_api.h"
#include "World.h"
#include "events/EventGlobalGroup.h"
#include "PedIntelligenceProcess.h"
// Declarations the other pieces of the old Entity/Ped/PedIntelligenceCore.cpp had at file level.
// 0x61bb76-0x622500: trivial functions
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
// ---- 0x61fc70

static inline CVector* Pos_61f(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }


// the scanner's 16 entities and its closest one released
// 0x61f030
bool CPedStuckChecker::TestPedStuck(CPed* ped, CEventGroup* events) {
    if (!(ped->m_flags & 1) || ped->m_attachedTo || ped->m_pedState == 0x36 || ped->m_pedState == 0x37) {
        *(int*)&count = 0;
        return false;
    }
    if ((ped->m_nPedFlags & 1) || (bool)((ped->m_nPedFlags >> 1) & 1))
        goto reset;
    if (!(ped->m_collisionEntity && ped->m_collisionImpulse > 0.0f)) {
        if (!ped->IsPlayer() || !((ped->m_flags >> 4) & 1))
            goto reset;
    }
    {
        CPedIntelligence* in = ped->m_intelligence;
        if (in->GetTaskSwim() || ped->m_intelligence->GetTaskJetPack() || ped->m_intelligence->GetTaskClimb())
            goto reset;
    }
    {
        CVector delta;
        delta.x = delta.y = delta.z = 0.0f;
        if (count <= 10000 && count) {
            CVector* p = Pos_61f(ped);
            count++;
            delta.x = p->x - lastPos.x;
            delta.y = p->y - lastPos.y;
            delta.z = p->z - lastPos.z;
        } else {
            *(int*)&count = 1;
            lastPos = *Pos_61f(ped);
        }
        float ts = gTimeStep;
        float step = 0.01f > ts ? 0.01f : ts;
        double cnt = count;
        bool stuckGround = false;
        if (50.0 / (step * 4.0) < cnt && delta.MagnitudeSqr() < cnt * 0.01f)
            stuckGround = true;
        unsigned char surf = ped->m_numCollidedEntities;
        if (!stuckGround && surf > 1) {
            float st2 = 0.01f > ts ? 0.01f : ts;
            if (50.0 / (st2 * 2.0) < cnt && cnt * 0.004f > fabsf(delta.z))
                stuckGround = true;
            else
                goto done;
        }
        if (stuckGround) {
            if ((ped->m_randomSeed + CTimer::m_FrameCounter + 3) & 7) {
                state = 1;
                goto done;
            }
            CVector* p = Pos_61f(ped);
            CVector up = *p;
            up.z = up.z + 1.0f;
            float zMin = Pos_61f(ped)->z - 1.0f;
            CColPoint cp;
            CEntity* hit;
            if (!ProcessVerticalLine(&up, zMin, &cp, &hit, 1, 1, 0, 1, 0, 0, 0))
                goto done;
            float gz = cp.point.z;
            if ((ped->m_nSecondPedFlags & 0x200000) && !(Pos_61f(ped)->z > gz + 1.0)) {
                ped->m_nPedFlags |= 1;
                *(int*)&count = 0;
                goto done;
            }
            CEntity* gnd = ped->m_collisionEntity;
            if (ped->m_collisionImpulse > 0.0f && gnd && gnd->m_type == 3 && 0.3f < ped->m_vecLastCollisionImpactVelocity.z) {
                ped->m_nPedFlags |= 1;
                *(int*)&count = 0;
                goto done;
            }
            up.z = (float)(gz + 1.0);
            ((CPlaceable*)ped)->SetPosnV(&up);
            if (ped->m_nSecondPedFlags & 0x200000) {
                ped->m_nPedFlags |= 1;
                ped->m_nSecondPedFlags &= ~0x200000;
            } else {
                ped->m_nPedFlags |= 1;
            }
            *(int*)&count = 0;
            goto done;
        }
        // surface 0 / 1: only on a building
        if (surf != 1)
            goto done;
        {
            CEntity* on = ped->m_collidedEntities[0];
            if (!on || on->m_type != 1)
                goto done;
            float st2 = 0.01f > ts ? 0.01f : ts;
            if (!(cnt > 50.0 / (st2 * 2.0)) || !(cnt * 0.004f > fabsf(delta.z)))
                goto done;
        }
        {
            CVector side;
            side.x = -delta.y;
            side.y = delta.x;
            side.z = 1.0f;
            side.Normalise();
            CColPoint cp1, cp2;
            CEntity* hit;
            CVector* p = Pos_61f(ped);
            CVector probe;
            probe.x = p->x + side.x;
            probe.y = p->y + side.y;
            probe.z = p->z + side.z;
            float z1 = 5001.0f;
            if (ProcessVerticalLine(&probe, -20.0f, &cp1, &hit, 1, 0, 0, 0, 0, 0, 0)) {
                p = Pos_61f(ped);
                probe.x = side.x + p->x;
                probe.y = p->y + side.y;
                probe.z = p->z + side.z;
                if (IsLineOfSightClear(Pos_61f(ped), &probe, 1, 1, 0, 1, 0, 0, 0))
                    z1 = cp1.point.z;
            }
            p = Pos_61f(ped);
            probe.x = p->x - side.x;
            probe.y = p->y - side.y;
            probe.z = p->z - side.z;
            float z2 = 5002.0f;
            if (ProcessVerticalLine(&probe, -20.0f, &cp2, &hit, 1, 0, 0, 0, 0, 0, 0)) {
                p = Pos_61f(ped);
                probe.x = p->x - side.x;
                probe.y = p->y - side.y;
                probe.z = p->z - side.z;
                if (IsLineOfSightClear(Pos_61f(ped), &probe, 1, 1, 0, 1, 0, 0, 0))
                    z2 = cp2.point.z;
            }
            short side_ = 0;
            if (z1 > 5000.0f && z2 > 5000.0f) {
                side_ = -1;
            } else {
                float zb = Pos_61f(ped)->z - 1.0f;
                if (zb < z1 && 5000.0f > z1 && (5001.0f > z2 || z2 > z1))
                    side_ = 1;
                else if (z2 > Pos_61f(ped)->z - 1.0f && 5001.0f > z2)
                    side_ = 2;
                if (side_ > 0 && !(ped->m_nSecondPedFlags & 0x200000)) {
                    CEntity* gnd = ped->m_collisionEntity;
                    if (!(ped->m_collisionImpulse > 0.0f && gnd && gnd->m_type == 3 && 0.3f < ped->m_vecLastCollisionImpactVelocity.z)) {
                        ((CPlaceable*)ped)->SetPosnV(side_ == 2 ? &cp2.point : &cp1.point);
                        CVector* q = Pos_61f(ped);
                        q->z = (float)(q->z + 1.0);
                    }
                }
            }
            if (z1 < z2) {
                side.x = side.x * -1.0;
                side.y = side.y * -1.0;
                side.z = side.z * -1.0;
            }
            side.z = 1.0f;
            CVector push;
            push.x = side.x * 4.0;
            push.y = side.y * 4.0;
            push.z = 4.0f;
            ((CPhysical*)ped)->ApplyMoveForce(push);
            if (side_ > -1) {
                p = Pos_61f(ped);
                CVector np;
                np.x = side.x * 0.25 + p->x;
                np.y = side.y * 0.25 + p->y;
                np.z = side.z * 0.25 + p->z;
                ((CPlaceable*)ped)->SetPosnV(&np);
                float h = GetRadianAngleBetweenPoints(side.x, side.y, 0.0f, 0.0f);
                ped->m_fCurrentRotation = h;
                h = LimitAngle(h);
                ped->m_fCurrentRotation = h;
                ped->m_fAimingRotation = h;
                ped->SetOrientation(0.0f, 0.0f, h);
            }
            state = 2;
        }
    }
done:
    if (!state)
        return false;
    if (events->GetEventOfType(0x42) && 1.0f < ((CEventInWater*)events->GetEventOfType(0x42))->m_acceleration) {
        ped->m_nPedFlags &= ~1;
        return false;
    }
    {
        CEventStuckInAir ev(ped);
        events->Add((CEvent*)&ev, 0);
    }
    return true;
reset:
    *(int*)&count = 0;
    return false;
}

// the attractor effects (type 3 entries of the model's 2d effects) of the list's entities: objects
// only when visible or flag 0x40000 and not 0x40 at +0x140; +0x37 bit 0 effects only on objects
// with +0x140 bit 24 (the flag carries over to later entities, sic)

