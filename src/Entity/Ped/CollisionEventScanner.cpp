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
#include "PedTypes.h"
#include "WeaponProjectiles.h"
#include "PedIntelligenceCore.h"
#include "PedIntelligenceProcess.h"
// Declarations the other pieces of the old Entity/Ped/PedIntelligenceCore.cpp had at file level.
// 0x61bb76-0x622500: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.


// the scanner's 16 entities and its closest one released
// 0x620a50
void CCollisionEventScanner::ScanForCollisionEvents(CPed* ped, CEventGroup* events) {
    CPed* pp = ped;
    float& d8 = ped->m_collisionImpulse;
    CVector* normal = &pp->m_vecLastCollisionImpactVelocity;
    CVector* point = &pp->m_vecLastCollisionPosn;
    if (!ped->m_collisionEntity || d8 == 0.0f) {
        busy = 0;
        return;
    }
    int mode;
    {
        CTask* t = (&ped->m_intelligence->m_TaskMgr)->GetSimplestActiveTask();
        mode = (t && CTask::IsGoToTask(t)) ? ((CTaskSimpleGoTo*)t)->move_state : 1;
    }
    CEntity* e = ped->m_collisionEntity;
    switch (e->m_type) {
        case 2: { // a vehicle
            if (busy)
                break;
            CVector* ms = &((CVehicle*)e)->m_vecMoveSpeed;
            float vm2 = ms->MagnitudeSqr();
            if (((CVehicle*)e)->m_nVehicleSubType == 6 && (((CVehicle*)e)->m_physicalFlags & 4) && ((ped->m_flags >> 4) & 1) && (ped->m_nPedFlags & 1) && !ped->m_standingOnEntity && vm2 > 0.0001f)
                ped->HandleHitByVehicle(e, 15.0f, 0);
            CEntity* fc = ped->m_attachedTo;
            if (0.0025f < vm2) {
                float imp = d8;
                if (ped->m_nPedFlags & 1) {
                    float dot = ped->m_fAnimMovingShiftY * normal->y + ped->m_fAnimMovingShiftX * normal->x;
                    if (dot < 0.0f) {
                        float v = dot * ped->m_mass + imp;
                        imp = 0.0f > v ? 0.0f : v;
                    }
                }
                if (ped->IsPlayer()) {
                    if (20.0f < imp)
                        imp = 20.0f;
                    float h = e->GetHeading();
                    CColModel* col = e->GetColModel();
                    CVector mn = *(CVector*)col;
                    CVector mx = e->GetColModel()->m_vecMax;
                    CVector sum;
                    sum.x = mn.x + mx.x;
                    sum.y = mn.y + mx.y;
                    sum.z = mn.z + mx.z;
                    CVector c = sum / 2.0f;
                    CVector w;
                    c = *MultiplyMatrixWithVector(&w, e->m_matrix, &c);
                    CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
                    CVector d;
                    d.x = c.x - p->x;
                    d.y = c.y - p->y;
                    d.z = c.z - p->z;
                    float a = atan2(-d.x, d.y);
                    float ang = LimitAngle(h - a);
                    float b = atan2(mx.x - mn.x, mx.y - mn.y);
                    CVector* ep = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
                    p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
                    CVector dir;
                    dir.x = p->x - ep->x;
                    dir.y = p->y - ep->y;
                    dir.z = p->z - ep->z;
                    dir.Normalise();
                    float aa = fabsf(ang);
                    float dot;
                    if (b > aa || PI - b < aa) {
                        dot = DotProduct(dir, *ms);
                    } else if (0.0f < ang) {
                        CVector r;
                        r.x = e->m_matrix->right.x * -1.0;
                        r.y = e->m_matrix->right.y * -1.0;
                        r.z = -1.0 * e->m_matrix->right.z;
                        dot = DotProduct(r, *ms);
                    } else {
                        dot = DotProduct(e->m_matrix->right, *ms);
                    }
                    if (!(dot > 0.1f))
                        break;
                    ped->HandleHitByVehicle(e, imp, 0);
                    break;
                }
                if (fc && fc->m_type == 2) {
                    int r = ComputePedHitSide(ped, (CPhysical*)e);
                    float dmg = d8;
                    CDamageResponse resp;
                    CDamageCalc calc(e, dmg, 0x31, 3, false);
                    CEventDamage ev(e, gTimeMs, 0x31, 3, (unsigned char)r, false, ((ped->m_nPedFlags >> 8) & 1) != 0);
                    if (ev.AffectsPed(ped))
                        calc.ComputeDamageResponse(ped, &resp, true);
                    break;
                }
                ped->HandleHitByVehicle(e, d8, 0);
                break;
            }
            if (fc && fc->m_type == 2) {
                int r = ComputePedHitSide(ped, (CPhysical*)e);
                float dmg = d8;
                CDamageResponse resp;
                CDamageCalc calc(e, dmg, 0x31, 3, false);
                CEventDamage ev(e, gTimeMs, 0x31, 3, (unsigned char)r, false, ((ped->m_nPedFlags >> 8) & 1) != 0);
                if (ev.AffectsPed(ped))
                    calc.ComputeDamageResponse(ped, &resp, true);
                break;
            }
            if (ped->IsPlayer())
                break;
            {
                int r = ped->m_intelligence->GetMoveStateFromGoToTask();
                char ev[0x40];
                // explicit ctor / dtor calls on a raw buffer (MSVC extension): the original's code has no null check
                // (placement new) and no EH state for it (a local object)
                ((CEventVehicleCollision*)ev)->CEventVehicleCollision::CEventVehicleCollision(ped->m_collisionPiece, d8, e, *normal, *point, r, 0);
                events->Add((CEvent*)ev, 0);
                ((CEventVehicleCollision*)ev)->CEventVehicleCollision::~CEventVehicleCollision();
            }
            break;
        }
        case 3: { // a ped
            CPed* op = (CPed*)e;
            int r = op->m_intelligence->GetMoveStateFromGoToTask();
            if (ped->IsPlayer()) {
                CEventPlayerCollisionWithPed ev(ped->m_collisionPiece, d8, (CPed*)e, normal, point, (short)mode, (short)r);
                events->Add(&ev, 0);
                op->Say(0x1c, 0, 1.0f, 0, 0, 0);
            } else if (op->IsPlayer()) {
                CEventPedCollisionWithPlayer ev(ped->m_collisionPiece, d8, (CPed*)e, normal, point, (short)mode, (short)r);
                events->Add(&ev, 0);
                ped->m_intelligence->IncrementAngerAtPlayer(1);
                ped->Say(0x1c, 0, 1.0f, 0, 0, 0);
                if (ped->m_acquaintance.GetAcquaintances(4) & GetPedTypeBit(op->m_pedType)) {
                    CEventAcquaintancePedHate h(op);
                    events->Add(&h, 0);
                }
            } else {
                CEventPedCollisionWithPed ev(ped->m_collisionPiece, d8, (CPed*)e, normal, point, (short)mode, (short)r);
                events->Add(&ev, 0);
            }
            // the other ped hears of it too, unless it had its own collision
            if (op->m_collisionEntity)
                break;
            CVector n;
            n.x = normal->x * -1.0;
            n.y = normal->y * -1.0;
            n.z = -1.0 * normal->z;
            CEventGroup* oe = op->m_intelligence->GetEventGroup();
            if (op->IsPlayer()) {
                CEventPlayerCollisionWithPed ev(ped->m_collisionPiece, d8, ped, &n, point, (short)mode, (short)r);
                oe->Add(&ev, 0);
            } else if (ped->IsPlayer()) {
                CEventPedCollisionWithPlayer ev(ped->m_collisionPiece, d8, ped, &n, point, (short)mode, (short)r);
                oe->Add(&ev, 0);
                op->m_intelligence->IncrementAngerAtPlayer(1);
                if (op->m_acquaintance.GetAcquaintances(4) & GetPedTypeBit(ped->m_pedType)) {
                    CEventAcquaintancePedHate h(ped);
                    oe->Add(&h, 0);
                }
            } else {
                CEventPedCollisionWithPed ev(ped->m_collisionPiece, d8, ped, &n, point, (short)mode, (short)r);
                oe->Add(&ev, 0);
            }
            break;
        }
        case 4: { // an object
            bool moving = ped->m_nPedFlags & 1;
            float imp = d8;
            if (moving && !e->IsStaticOrWaitingForCollision()) {
                float dot = ped->m_fAnimMovingShiftY * normal->y + normal->x * ped->m_fAnimMovingShiftX;
                if (dot < 0.0f) {
                    float v = dot * ped->m_mass + imp;
                    imp = v < 0.0 ? 0.0f : v;
                }
            }
            float limit = ped->m_playerData ? gPlayerImpactLimit : gPedImpactLimit;
            if (limit < imp && !e->IsStaticOrWaitingForCollision() && moving && e != ped->m_pContactEntity && !(((CPhysical*)e)->m_attachedTo && (intptr_t)e == ((intptr_t)((CPhysical*)e)->m_attachedTo))) {
                imp = gImpactScale / limit * imp;
                float dir[2];
                dir[0] = -normal->x;
                dir[1] = -normal->y;
                int dirIdx = ped->GetDirectionQuadrant(dir);
                GenerateDamageEvent(ped, e, 0x36, (int)imp, 3, dirIdx);
                ped->m_ignoredCollisionEntity = e;
                break;
            }
            CEventObjectCollision ev(ped->m_collisionPiece, d8, (CPed*)e, normal, point, mode);
            events->Add(&ev, 0);
            break;
        }
        case 1: { // a building
            char ev[0x40];
            ((CEventBuildingCollision*)ev)->CEventBuildingCollision::CEventBuildingCollision(ped->m_collisionPiece, d8, e, &normal->x, &point->x, (short)mode);
            events->Add((CEvent*)ev, 0);
            ((CEventBuildingCollision*)ev)->CEventBuildingCollision::~CEventBuildingCollision();
            break;
        }
    }
    // the player's pad rumble and a quiet sound event for a hard hit
    CPlayerPedData* pd = ped->m_playerData;
    if (pd) {
        CEntity* dc = ped->m_collisionEntity;
        if ((dc->m_type == 1 || dc->m_type == 4) && pd->m_pPedClothesDesc->HasBalaclava()) {
            dc = ped->m_collisionEntity;
            unsigned char t = dc->m_type;
            float level;
            if (t > 1 && t < 5 && (((CPhysical*)dc)->m_physicalFlags & 0x20)) {
                if (!(gMinTurnSpeedForHitSound < fabsf(((CPhysical*)dc)->m_vecTurnSpeed.z)) || !(gTimeMs > gLastTurningHitSoundTime + 2000))
                    goto out;
                gLastTurningHitSoundTime = gTimeMs;
                level = 40.0f;
            } else {
                if (!(gMinHitSoundImpact < d8) || !(gTimeMs > gLastHitSoundTime + 1000))
                    goto out;
                level = gHardHitSoundImpact < d8 ? 40.0f : 30.0f;
                gLastHitSoundTime = gTimeMs;
                if (!(0.0f < level))
                    goto out;
            }
            CVector zero;
            zero.x = zero.y = zero.z = 0.0f;
            char ev[0x40];
            ((CEventSoundQuiet*)ev)->CEventSoundQuiet::CEventSoundQuiet(ped, level, -1, &zero);
            GetEventGlobalGroup()->Add((CEvent*)ev, 0);
            ((CEventSoundQuiet*)ev)->CEventSoundQuiet::~CEventSoundQuiet();
        }
    }
out:
    busy = 0;
}
