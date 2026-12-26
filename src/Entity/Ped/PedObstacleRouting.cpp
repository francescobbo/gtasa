#include "AEPedSpeechAudioEntity.h"
#include <stdlib.h>
#include <float.h>
#include "Common.h"
#include "RpAtomic.h"
#include "ColPoint.h"
#include "Maths.h"
#include "PointRoute.h"
#include "InteriorMgr.h"
#include "SurfaceInfos.h"
#include "Ped.h"
#include "PedAttractorManager.h"
#include "PlayerPed.h"
#include "tasks/TaskPlaceholders.h"
#include <stdio.h>
#include "PedIntelligence.h"
#include "Task.h"
#include "Vector.h"
#include <math.h>
#include "tasks/TaskComplexClasses.h"
#include "BaseModelInfo.h"
#include "Pad.h"
#include "DamageCalc.h"
#include "EventGroup.h"
#include "events/EventClasses.h"
#include "Pools.h"
#include "Vehicle.h"
#include "Automobile.h"
#include "Vector2D.h"
#include "rw_min.h"
#include "ColLine.h"
#include "ColSphere.h"
#include "ColModel.h"
#include "ColData.h"
#include "ColBox.h"
#include "Timer.h"
#include "rw_api.h"
#include "World.h"
#include "PedObstacleRouting.h"
#include "WaterLevel.h"
#include "PedGroup.h"
#include "Crime.h"
#include "RwHelpers.h"
#include "VisibilityPlugins.h"
#include "GameFlags.h"
#include "CollisionTests.h"
#include "ScriptEffects.h"
// Boundary: unproven: one object by the 0x60ba50-0x611790 (no split evidence). Theme: pedestrian
// obstacle routing (detours, outlines, line of sight); CPed methods and CPedAttractorManager ones sit in the same range.
// 0x60ba50-0x611790: trivial functions.
// Names: Func_<addr> and field_<off> elsewhere.
RpClump* pNastyClump; // 0xc96740 the clump the copied atomics go to (0x60bdd0)

float gKnockBackMassCap = 1600.0f; // 0x945304 1600: mass cap of the knock-back impulse
float gKnockBackOffsetShare = 0.25f; // 0x945308 0.25: share of the offset used as the impulse point
float gCarImpulseScale = -0.5f; // 0x94530c -0.5: impulse scale (cars)
float gBikeImpulseScale = -0.75f; // 0x945310 -0.75: impulse scale (vehicle type 9, bikes)
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_PedObstacleRouting1 = 0.0004f; // 0x945240
// 0x89bad0 target: ??__EgGameAccelerationConstX10_PedObstacleRouting1@@YAXXZ
float gGameAccelerationConstX10_PedObstacleRouting1 = gGameAccelerationConst_PedObstacleRouting1 * 10.0; // 0xc9673c
float gGameAccelerationConst_PedObstacleRouting2 = 0.0004f; // 0x9452fc
// 0x89baf0 target: ??__EgGameAccelerationConstX10_PedObstacleRouting2@@YAXXZ
float gGameAccelerationConstX10_PedObstacleRouting2 = gGameAccelerationConst_PedObstacleRouting2 * 10.0; // 0xc96748

// ped joins the attractor of an attractor effect (type 3 at +0xc; a script one or one of e's),
// unless it is with it already; the list by the effect's attractor type (+0x34; 0 and 1 swapped)
// 0x60ba50
CPedAttractor* CPedAttractorManager::RegisterPedWithAttractor(CPed* ped, C2dEffectAttractor* effect, CEntity* entity, int moveState) {
    if (GetEffectIndex(effect) < 0 && !EventAttractorIsEffectActive(entity, (C2dEffect*)effect))
        return 0;
    if (IsPedRegisteredWithEffect(ped, effect, entity))
        return 0;
    if (effect->m_Type != 3)
        return 0;
    switch (effect->type) {
        case 1: return RegisterPed(ped, effect, entity, moveState, &list_00);
        case 0: return RegisterPed(ped, effect, entity, moveState, &list_10);
        case 2: return RegisterPed(ped, effect, entity, moveState, &list_20);
        case 3: return RegisterPed(ped, effect, entity, moveState, &list_30);
        case 4: return RegisterPed(ped, effect, entity, moveState, &list_40);
        case 5: return RegisterPed(ped, effect, entity, moveState, &list_50);
        case 6: return RegisterPed(ped, effect, entity, moveState, &list_60);
        case 7: return RegisterPed(ped, effect, entity, moveState, &list_70);
        case 8: return RegisterPed(ped, effect, entity, moveState, &list_80);
        case 9: return RegisterPed(ped, effect, entity, moveState, &list_90);
    }
    return 0;
}

// the ped arrived at a: 0x60b4f0 on a's list (by its type)
// 0x60bb30
bool CPedAttractorManager::BroadcastArrival(CPed* ped, CPedAttractor* attractor) {
    if (!attractor)
        return false;
    if (!IsPedRegisteredWithAnyEffect(ped))
        return false;
    switch (attractor->GetType()) {
        case 1: return BroadcastArrivalInList(ped, attractor, &list_00);
        case 0: return BroadcastArrivalInList(ped, attractor, &list_10);
        case 2: return BroadcastArrivalInList(ped, attractor, &list_20);
        case 3: return BroadcastArrivalInList(ped, attractor, &list_30);
        case 4: return BroadcastArrivalInList(ped, attractor, &list_40);
        case 5: return BroadcastArrivalInList(ped, attractor, &list_50);
        case 6: return BroadcastArrivalInList(ped, attractor, &list_60);
        case 7: return BroadcastArrivalInList(ped, attractor, &list_70);
        case 8: return BroadcastArrivalInList(ped, attractor, &list_80);
        case 9: return BroadcastArrivalInList(ped, attractor, &list_90);
    }
    return false;
}

// forwarders on a ped to its speech audio entity (+0x294)
// 0x60bc70
char CPed::IsSpeaking() { return m_speechAudio.GetPedTalking(); }

// 0x60bc80
void CPed::DisableSpeech(int curtail) { m_speechAudio.DisablePedSpeech(curtail); }

// 0x60bc90
void CPed::EnableSpeech() { m_speechAudio.EnablePedSpeech(); }

// 0x60bca0
void CPed::DisableAllSpeech(int curtail) { m_speechAudio.DisablePedSpeechForScriptSpeech(curtail); }

// 0x60bcb0
void CPed::EnableAllSpeech() { m_speechAudio.EnablePedSpeechForScriptSpeech(); }

// 0x60bcc0
bool CPed::CanPedHoldConversation() { return m_speechAudio.CanPedHoldConversation(); }

// says sound 0x35 through the speech entity's slot 1
// 0x60bcd0
void CPed::SayScript(int scriptId, int overrideSilence, int forceAudible, int frontEnd) {
    m_speechAudio.AddScriptSayEvent(0x35, scriptId, overrideSilence, forceAudible, frontEnd);
}

// 0x60bd80
// RwFrameForAllObjects callback: clears the object's flags (RwObject flags, +0x2) when a1 is 0
RwObject* SetPedAtomicVisibilityCB(RwObject* object, void* data) {
    if (!data) {
        object->flags = 0;
    }
    return object;
}

// 0x60bda0
RwFrame* RecurseFrameChildrenVisibilityCB(RwFrame* frame, void* data) {
    RwFrameForAllObjects(frame, SetPedAtomicVisibilityCB, data);
    RwFrameForAllChildren(frame, RecurseFrameChildrenVisibilityCB, 0);
    return frame;
}

// 0x60bdd0
RwObject* CloneAtomicToFrameCB(RwObject* object, void* data) {
    RpAtomic* clone = RpAtomicClone((RpAtomic *)object);
    RpAtomicSetFrame(clone, (RwFrame *)data);
    RpClumpAddAtomic(pNastyClump, clone);
    SetAtomicRenderCB(clone, 0);
    return object;
}

// copies a frame (and its atomics, 0x60bdd0) under parent, then its children likewise
// 0x60be10
RwFrame* RecurseFrameChildrenToCloneCB(RwFrame* frame, void* data) {
    RwFrame* f = RwFrameCreate();
    RwFrameAddChild((RwFrame *)data, f);
    RwFrameTransform(f, &frame->modelling, (RwOpCombineType)0);
    RwFrameForAllObjects(frame, CloneAtomicToFrameCB, f);
    RwFrameForAllChildren(frame, RecurseFrameChildrenToCloneCB, f);
    return f;
}

// marks bone frame a0 (+0x488) for removal (flag 0x8000, +0x754)
// 0x60be60
void CPed::RemoveBodyPart(int index, int direction) {
    if (!m_apBones[index]->frame) {
        printf("Trying to remove ped component");
        return;
    }
    if (GetIsOnScreenComplex()) {
        m_nPedFlags |= 0x8000;
        m_nBodypartToRemove = (char)index;
    }
}

// where the head bone (frame 2) is against a point's height: 1 above it (or state 0x2a), 2 within
// 0.2 below, else 0
// 0x60bec0
char CPed::DoesLOSBulletHitPed(CVector* colPos) {
    CVector v;
    v.x = v.y = v.z = 0.0f;
    void* h = GetAnimHierarchyFromSkinClump(m_rwObject);
    int i = RpHAnimIDGetIndex((RpHAnimHierarchy *)h, m_apBones[2]->nodeId);
    RwV3dTransformPoints(&v, &v, 1, RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)h) + i);
    if (m_pedState == 0x2a || v.z > colPos->z)
        return 1;
    if (v.z + (double)0.2f > colPos->z)
        return 2;
    return 0;
}

// 0x60bf60
void CPed::RemoveWeaponAnims(int weaponType, float blendDelta) {
    bool missing = false;
    for (int i = 0x22; i; i--) { // sic: the same anim (0xe0) every time
        CAnimBlendAssociation* a = GetAssociation(m_rwObject, 0xe0);
        if (a) {
            a->flags |= 4;
            if (a->flags & 0x10)
                a->blendDelta = blendDelta;
            else
                missing = true;
        }
    }
    if (missing)
        CAnimManager::BlendAnimation(m_rwObject, m_animGroup, 3, -blendDelta);
}

// the head bone (frame 2) is above the ped's position raised by a
// 0x60bfd0
char CPed::IsPedHeadAbovePos(float testHeight) {
    CVector v(0.0f, 0.0f, 0.0f);
    void* h = GetAnimHierarchyFromSkinClump(m_rwObject);
    int i = RpHAnimIDGetIndex((RpHAnimHierarchy *)h, m_apBones[2]->nodeId);
    RwV3dTransformPoints(&v, &v, 1, RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)h) + i);
    CVector* pos = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
    return v.z > pos->z + testHeight;
}

static inline CVector* PlaceablePosition(CPlaceable* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }

// hit by a vehicle (from the collision code); impulse: the collision's, blend: start the fall anim at once
// 0x60c060
void CPed::HandleHitByVehicle(CEntity* by, float impulse, bool blend) {
    CVehicle* veh = (CVehicle*)by;
    if (GetIntelligence()->GetTaskManager()->GetSimplestActiveTask()) {
        int type = GetIntelligence()->GetTaskManager()->GetSimplestActiveTask()->GetTaskType();
        if (type == 0xcf || type == 0xd4) {
            if (!m_ignoredCollisionEntity || !(veh->m_typeStatus & 0xf8))
                m_ignoredCollisionEntity = (CEntity*)((intptr_t)veh);
            return;
        }
        if (type == 0xda)
            return;
    }
    CEntity* e584 = m_pContactEntity;
    if (e584 && (e584->m_typeStatus & 7) == 2) {
        if (((CVehicle*)e584)->m_nVehicleType == 5)
            return;
        if (IsPlayer())
            return;
    } else if (m_pVehicle && m_pVehicle == veh) {
        if (veh->m_nVehicleType == 5)
            return;
        if (veh->m_nVehicleSubType == 4)
            return;
    }
    CTask* t = GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x3ec);
    if (t && ((CTaskComplexDestroyCarMelee*)t)->m_VehToDestroy == veh) {
        CVector s;
        s.x = veh->m_vecMoveSpeed.x;
        s.y = veh->m_vecMoveSpeed.y;
        s.z = veh->m_vecMoveSpeed.z;
        if (s.MagnitudeSqr() < 0.0225f)
            return;
    }
    CVector* vp = PlaceablePosition(veh);
    CVector* pp = PlaceablePosition(this);
    CVector d;
    d.x = pp->x - vp->x;
    d.y = pp->y - vp->y;
    d.z = pp->z - vp->z;
    int animId = 0xbf;
    float animSpeed = 1.0f;
    CVector& vs = *(CVector*)(&veh->m_vecMoveSpeed.x);
    CVector& ms = *(CVector*)(&m_vecMoveSpeed.x);
    if (impulse > 12.0f && !IsPlayer()) {
        unsigned char hitKind = 0; // 1: thrown over the vehicle, 2: front, 3 / 4: side
        unsigned char r = rand() & 3;
        int weapon = 0x31;
        if (veh == FindPlayerVehicle(-1, false)) { // rumble
            float f = vs.Magnitude() * 100.0 * 2000.0 / veh->m_mass + 80.0 < 250.0
                          ? vs.Magnitude() * 100.0 * 2000.0 / veh->m_mass + 80.0
                          : 250.0;
            unsigned char freq = (unsigned char)(int)f;
            CPad::GetPad(0)->StartShake((unsigned short)(40000 / freq), freq, 0);
        }
        m_nPedFlags &= ~1u;
        float dir[2];
        dir[0] = -veh->m_vecMoveSpeed.x;
        dir[1] = -veh->m_vecMoveSpeed.y;
        int quadrant = GetDirectionQuadrant(dir);
        float halfWidth = veh->GetColModel()->m_vecMax.x;
        float side = DotProduct(d, veh->m_matrix->right);
        float up = DotProduct(d, veh->m_matrix->at);
        bool slide = false; // the 0.9 carry without a throw
        bool sound = true;
        if (veh->m_nVehicleSubType == 6) {
            ms.x = (float)(vs.x * 0.9f);
            ms.y = (float)(vs.y * 0.9f);
            ms.z = (float)(vs.z * 0.9f);
            hitKind = 2;
            slide = true;
        } else if (DotProduct(vs, veh->m_matrix->up) >= 0.0f) {
            float a = side < 0.0f ? -side : side;
            if (a > halfWidth * 0.99f) {
                hitKind = side > 0.0f ? 4 : 3;
                float fwd = fabs(DotProduct(d, veh->m_matrix->up));
                if (fwd < veh->GetColModel()->m_vecMax.y * 0.85f) {
                    ms.x = (float)(vs.x * 0.9f);
                    ms.y = (float)(vs.y * 0.9f);
                    ms.z = (float)(vs.z * 0.9f);
                    slide = true;
                }
            } else if (r != 0 && (up <= 0.1f || r <= 1) || (veh->m_pHandlingData[0xcc] & 8)) {
                ms.x = (float)(vs.x * 0.9f);
                ms.y = (float)(vs.y * 0.9f);
                ms.z = (float)(vs.z * 0.9f);
                hitKind = 2;
                slide = true;
            } else { // thrown up over the bonnet
                hitKind = 1;
                float maxY = veh->GetColModel()->m_vecMax.y;
                float minY = veh->GetColModel()->m_vecMin.y;
                float maxZ = veh->GetColModel()->m_vecMax.z;
                CMatrix* m = veh->m_matrix;
                float z, len;
                if (m->up.z < -0.2f) {
                    float t1 = m->up.z * minY;
                    float t2 = m->at.z * maxZ;
                    z = PlaceablePosition(veh)->z + t2;
                    z = z + t1;
                    len = maxY - minY;
                } else if (m->up.z > 0.1f) {
                    float t1 = m->up.z * maxY;
                    float t2 = m->at.z * maxZ;
                    z = PlaceablePosition(veh)->z + t2;
                    z = z + t1;
                    len = maxY;
                    if (z - PlaceablePosition(this)->z > 0.0) {
                        m_matrix->pos.z += (float)((z - PlaceablePosition(this)->z) * 0.5);
                        z = (float)(z + (z - PlaceablePosition(this)->z) * 0.25);
                    }
                } else {
                    float t2 = m->at.z * maxZ;
                    z = PlaceablePosition(veh)->z + t2;
                    len = veh->GetColModel()->m_vecMax.y;
                }
                float time = (float)((double)len / vs.Magnitude());
                float lift = (z - PlaceablePosition(this)->z) / time;
                lift = (float)(((rand() & 0xff) * 0.002 + 1.5) * lift);
                CVector n = vs;
                n.Normalise();
                float k = (float)(0.2f * lift);
                ms.x = n.x * k;
                ms.y = n.y * k;
                ms.z = n.z * k + lift;
                quadrant += 2;
                if (quadrant > 3)
                    quadrant -= 4;
                if (veh->m_nVehicleType == 0) {
                    CPhysical* bonnet = ((CAutomobile*)veh)->DetachBonnet();
                    if (bonnet) {
                        CMatrix* vm = veh->m_matrix;
                        CVector v;
                        if (rand() & 1) {
                            v.x = (float)(ms.x + vm->right.x * 0.1f) + (float)(vm->at.x * 0.5);
                            v.y = (float)(ms.y + vm->right.y * 0.1f) + (float)(vm->at.y * 0.5);
                            v.z = (float)(ms.z + vm->right.z * 0.1f) + (float)(vm->at.z * 0.5);
                        } else {
                            v.x = (float)(ms.x - vm->right.x * 0.1f) + (float)(vm->at.x * 0.5);
                            v.y = (float)(ms.y - vm->right.y * 0.1f) + (float)(vm->at.y * 0.5);
                            v.z = (float)(ms.z - vm->right.z * 0.1f) + (float)(vm->at.z * 0.5);
                        }
                        *(CVector*)(&bonnet->m_vecMoveSpeed.x) = v;
                        CVector f;
                        f.x = (float)(vm->at.x * 10.0);
                        f.y = (float)(vm->at.y * 10.0);
                        f.z = (float)(vm->at.z * 10.0);
                        bonnet->ApplyTurnForce(f, vm->up);
                    }
                }
                vp = PlaceablePosition(veh);
                pp = PlaceablePosition(this);
                d.x = pp->x - vp->x;
                d.y = pp->y - vp->y;
                d.z = pp->z - vp->z;
                if (CLocalisation::KnockDownPeds())
                    veh->GetVehicleAudio().AddAudioEvent(0x7a, 0.0f);
                sound = false;
            }
        }
        if (slide) {
            ms.z = 0.0f;
            weapon = 0x32;
            if (quadrant == 1 || quadrant == 3)
                quadrant = 2;
        }
        if (sound && CLocalisation::KnockDownPeds())
            veh->GetVehicleAudio().AddAudioEvent(0x77, 0.0f);
        if (veh->m_driver)
            ReportCrime(m_pedType == 6 ? 0xb : 0xa, this, veh->m_driver);
        CDamageCalc calc(veh, 1000.0f, weapon, 3, false);
        CEventDamage ev((CEntity*)veh, gTimeMs, weapon, 3, quadrant, false, (m_nPedFlags >> 8) & 1);
        unsigned char r3 = rand() & 3;
        switch (quadrant) {
            case 0:
                if (hitKind == 3)
                    animId = r3 > 1 ? 0x19 : 0x18;
                else if (hitKind == 4 && r3 > 1)
                    animId = 0x1b;
                else
                    animId = 0x18;
                break;
            case 1:
                animId = 0x16;
                break;
            case 2:
                if (hitKind == 3 && r3 > 1)
                    animId = 0x16;
                else if (hitKind == 4 && r3 > 1)
                    animId = 0x17;
                else
                    animId = 0x1a;
                break;
            case 3:
                animId = 0x17;
                break;
        }
        if (ev.AffectsPed(this)) {
            float delta;
            if (weapon == 0x31) {
                delta = (float)(vs.Magnitude() * 8.0 + 4.0);
            } else {
                delta = (float)(vs.Magnitude() * 12.0 + 4.0);
                animSpeed = (float)(vs.Magnitude() * 16.0 + 1.0);
            }
            calc.ComputeDamageResponse(this, &ev.response, true);
            ev.m_fAnimBlend = delta;
            ev.m_nAnimGroup = 0;
            ev.m_fAnimSpeed = animSpeed;
            ev.m_nAnimID = animId;
            if (blend) {
                CAnimManager::BlendAnimation(m_rwObject, 0, animId, delta)->speed = animSpeed;
                ev.m_bAnimAdded = 1;
            }
            GetIntelligence()->GetEventGroup()->Add(&ev, false);
            if (!m_ignoredCollisionEntity)
                m_ignoredCollisionEntity = (CEntity*)((intptr_t)veh);
            if (hitKind == 1) {
                m_nSecondPedFlags |= 0x10;
                m_intelligence->m_collisionScanner.busy = 1;
            } else {
                m_nSecondPedFlags &= ~0x10u;
                m_intelligence->m_collisionScanner.busy = 1;
            }
        } else {
            m_nSecondPedFlags &= ~0x10u;
        }
        Say(0x156, 0, 1.0f, 0, 0, 0);
    } else {
        if ((m_vecLastCollisionImpactVelocity.z >= -0.8f || impulse <= 3.0f) && (impulse <= 6.0f || IsPlayer() && impulse <= 10.0f))
            return;
        m_nPedFlags &= ~1u;
        float dir[2];
        dir[0] = -veh->m_vecMoveSpeed.x;
        dir[1] = -veh->m_vecMoveSpeed.y;
        int quadrant = GetDirectionQuadrant(dir);
        float dmg = 30.0f;
        if (IsPlayer() && veh->m_nVehicleSubType == 6)
            dmg = 150.0f;
        CDamageCalc calc(veh, dmg, 0x31, 3, false);
        CEventDamage ev((CEntity*)veh, gTimeMs, 0x31, 3, quadrant, false, (m_nPedFlags >> 8) & 1);
        quadrant += 24;
        if (ev.AffectsPed(this)) {
            calc.ComputeDamageResponse(this, &ev.response, true);
            ev.m_fAnimBlend = 8.0f;
            ev.m_nAnimGroup = 0;
            ev.m_fAnimSpeed = 1.0f;
            ev.m_nAnimID = quadrant;
            if (blend) {
                CAnimManager::BlendAnimation(m_rwObject, 0, quadrant, 8.0f)->speed = 1.0f;
                ev.m_bAnimAdded = 1;
            }
            GetIntelligence()->GetEventGroup()->Add(&ev, false);
            if (!IsPlayer() || (m_flags & 0x1000) || veh->m_nVehicleSubType == 6 || m_vecLastCollisionImpactVelocity.z < -0.8f)
                m_ignoredCollisionEntity = (CEntity*)((intptr_t)veh);
            m_intelligence->m_collisionScanner.busy = 1;
        }
        m_nSecondPedFlags &= ~0x10u;
        if (veh->m_nVehicleSubType == 6) {
            if (m_flags & 0x1000) {
                ms.x = ms.y = ms.z = 0.0f;
            } else {
                CVector n = vs;
                n.Normalise();
                float k = DotProduct(ms, n);
                ms.x -= n.x * k;
                ms.y -= n.y * k;
                ms.z -= n.z * k;
                ms.x += vs.x * 0.3f;
                ms.y += vs.y * 0.3f;
                ms.z += vs.z * 0.3f;
            }
        } else if (!(m_flags & 0x1000)) {
            ms.x = vs.x * 0.75f;
            ms.y = vs.y * 0.75f;
            ms.z = vs.z * 0.75f;
        }
        ms.z = 0.0f;
        if (CLocalisation::KnockDownPeds())
            veh->GetVehicleAudio().AddAudioEvent(0x79, 0.0f);
        Say(0x159, 0, 1.0f, 0, 0, 0);
    }
    // knock the vehicle back: across its up axis (at), at a point a quarter of the way to the ped
    CMatrix* m = veh->m_matrix;
    float along = DotProduct(m->at, d);
    d.x -= m->at.x * along;
    d.y -= m->at.y * along;
    d.z -= m->at.z * along;
    CVector n = d;
    n.Normalise();
    float f = DotProduct(vs, n);
    if (!(m_nSecondPedFlags & 0x10))
        n.z = n.z - 0.2f;
    f *= veh->m_nVehicleType == 9 ? gBikeImpulseScale : gCarImpulseScale;
    CVector point;
    point.x = gKnockBackOffsetShare * d.x;
    point.y = d.y * gKnockBackOffsetShare;
    point.z = gKnockBackOffsetShare * d.z;
    float mass = gKnockBackMassCap > veh->m_mass ? veh->m_mass : gKnockBackMassCap;
    float ratio = veh->m_mass / gKnockBackMassCap;
    if (ratio > 1.0)
        ratio = 1.0f;
    f = f * mass * ratio;
    CVector force;
    force.x = f * n.x;
    force.y = f * n.y;
    force.z = n.z * f;
    veh->ApplyForce(force, point, true);
}

// 0x60d070
float CVector2D::MagnitudeSqr() { return (y * y + x * x); }

// 0x60d090 target: ?Scale@CVector@@QAEXABU1@M@Z

// 0x60d0f0
CVector* CPointRoute::Get(int index) { return &points[index]; }

// 0x60d120
void CPointRoute::Remove(int index) {
    for (; index < count - 1; index++)
        points[index] = points[index + 1];
    count--;
}

// the quadrant (0 front, 1 left, 2 behind, 3 right) of target as seen from the ped's heading (+0x558)
// 0x60d170
int ComputePedShotSide(CPed* ped, CVector* shotOrigin) {
    CVector* pos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    float dx = shotOrigin->x - pos->x;
    float dy = shotOrigin->y - pos->y;
    float a = atan2(-dx, dy);
    a = a - ped->m_fCurrentRotation;
    a = (a + QUARTER_PI);
    if (a < 0.0f)
        a = (a + TWO_PI);
    return (int)(a / HALF_PI);
}

// the outline's centre (x, y) at height z
// 0x60d3c0
void ComputeEntityBoundingBoxCentreUncached(float height, CVector* corners, CVector* centre) {
    centre->x = centre->y = 0.0f;
    centre->z = height;
    centre->x += corners[0].x;
    centre->y += corners[0].y;
    centre->x += corners[1].x;
    centre->y += corners[1].y;
    centre->x += corners[2].x;
    centre->y += corners[2].y;
    centre->x += corners[3].x;
    centre->y += corners[3].y;
    centre->x *= 0.25;
    centre->y *= 0.25;
}

// line of sight from e's position (raised 0.75) to target; with facing, only targets in front
// edge normals and plane distances of a 4-corner outline (each edge from the previous corner)
// 0x60d430
void ComputeEntityBoundingBoxPlanesUncached(float height, CVector* corners, CVector* normals, float* ds) {
    CVector prev = corners[3];
    for (int i = 0; i < 4; i++) {
        CVector dir(corners[i].x - prev.x, corners[i].y - prev.y, corners[i].z - prev.z);
        dir.Normalise();
        CVector n(dir.y, -dir.x, 0.0f);
        normals[i] = n;
        float d = normals[i].y * prev.y + normals[i].x * prev.x + normals[i].z * prev.z;
        ds[i] = -d;
        prev = corners[i];
    }
}

// line of sight from e's position to the end of its up axis (other: flag 0x400000 = never)
// 0x60d900
bool CanPedJumpObstacleAhead(CEntity* ped, CEntity* entity) {
    if (entity->m_flags & 0x400000)
        return false;
    CVector* pos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector p;
    p.x = ped->m_matrix->up.x + pos->x; // sic: the matrix is used even when there is none
    p.y = ped->m_matrix->up.y + pos->y;
    p.z = ped->m_matrix->up.z + pos->z;
    return IsLineOfSightClear(pos, &p, 1, 0, 0, 1, 0, 0, 0);
}

// keeps target out of the sphere as seen from e: result in clipped, the way round in out
// 0x60d670
bool FindSphereDetour(CEntity* e, CColSphere* s, CVector* from, CVector* target, CVector* clipped, CVector* out) {
    CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
    *clipped = *target;
    CVector dir, in, exit;
    if (s->IsPointWithin(target)) {
        dir.x = target->x - from->x;
        dir.y = target->y - from->y;
        dir.z = target->z - from->z;
        dir.Normalise();
        if (s->IntersectRay(p, &dir, &in, &exit))
            *clipped = exit;
    }
    dir.x = clipped->x - p->x;
    dir.y = clipped->y - p->y;
    dir.z = clipped->z - p->z;
    dir.Normalise();
    if (!s->IntersectRay(clipped, &dir, &in, &exit)) {
        *out = *clipped;
        return false;
    }
    CVector a, b;
    a.x = clipped->x - p->x;
    a.y = clipped->y - p->y;
    a.z = clipped->z - p->z;
    b.x = in.x - p->x;
    b.y = in.y - p->y;
    b.z = in.z - p->z;
    // Both squared lengths are rounded to float before the compare (the original stores and
    // reloads each one through the same dead argument slot).
    float aSq = a.MagnitudeSqr();
    float bSq = b.MagnitudeSqr();
    if (aSq < bSq) {
        *out = *clipped;
        return false;
    }
    if (s->IntersectRay(p, &dir, &in, &exit)) {
        CVector d;
        d.x = s->m_center.x - p->x;
        d.y = s->m_center.y - p->y;
        d.z = s->m_center.z - p->z;
        float t = d.y * dir.y + d.x * dir.x + d.z * dir.z;
        CVector q = dir;
        q *= t;
        q += *p;
        d.x = q.x - s->m_center.x;
        d.y = q.y - s->m_center.y;
        d.z = q.z - s->m_center.z;
        d.Normalise();
        float r = s->m_radius;
        d *= r;
        out->x = s->m_center.x + d.x;
        out->y = s->m_center.y + d.y;
        out->z = s->m_center.z + d.z;
    }
    return true;
}

// 0x60d970
bool CanPedTargetPoint(CEntity* ped, CVector* target, char useDirectionTest) {
    CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector d;
    d.x = target->x - p->x;
    d.y = target->y - p->y;
    d.z = target->z - p->z;
    if (useDirectionTest) {
        CMatrixLink* m = ped->m_matrix;
        float dot = m->up.y * d.y + m->up.x * d.x + m->up.z * d.z;
        if (dot < 0.0f)
            return false;
    }
    float dist2 = d.x * d.x + d.y * d.y + d.z * d.z;
    if (dist2 > 1600.0)
        return false;
    p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector from;
    from.x = p->x + 0.0f;
    from.y = p->y + 0.0f;
    from.z = p->z + 0.75;
    return IsLineOfSightClear(&from, target, 1, 0, 0, 1, 0, 1, 0);
}

// 0x60da60
bool CanPedTargetPed(CEntity* targetter, CPed* targettee, char useDirectionTest) {
    CVector* p = targettee->m_matrix ? &targettee->m_matrix->pos : (CVector*)&targettee->m_placement;
    CVector t;
    t.x = p->x + 0.0f;
    t.y = p->y + 0.0f;
    t.z = p->z + 0.75;
    if ((&targettee->m_intelligence->m_TaskMgr)->GetTaskSecondary(1))
        t.z = t.z - 1.0;
    return CanPedTargetPoint(targetter, &t, useDirectionTest);
}

// whether there is no ground below the ped (and nothing around its feet); false in a vehicle
// and during some tasks
// 0x60dae0
bool IsPedInAir(CPed* ped) {
    if (ped->m_nPedFlags & 0x100)
        return false;
    CPedIntelligence* intel = ped->m_intelligence;
    if ((&intel->m_TaskMgr)->GetActiveTask()) {
        if (intel->GetTaskSwim())
            return false;
        if (intel->GetTaskJetPack())
            return false;
        if ((&intel->m_TaskMgr)->GetSimplestActiveTask()->GetTaskType() == 0xfe)
            return false;
    }
    bool special = false;
    if ((&ped->m_intelligence->m_TaskMgr)->GetActiveTask()) {
        CTask* t = (&ped->m_intelligence->m_TaskMgr)->GetActiveTask();
        if (t->GetTaskType() == 0xd3)
            special = true;
    }
    CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector pos = *p;
    p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    float zMin = p->z - 1.5;
    CColPoint colPoint;
    CEntity* hit;
    bool found = ProcessVerticalLine(&pos, zMin, &colPoint, &hit, 1, 1, 0, 1, 0, 0, 0);
    if (!found && special == found) {
        pos.z = pos.z - 1.0;
        if (TestSphereAgainstWorld(pos, 0.15f, ped, 1, 0, 0, 0, 0, 0))
            found = true;
    }
    return !found;
}

// walkability from a to b: 0 height difference over maxDz, 1 clear line, 2 water without ground,
// 3 no ground or a step over 1, 4 walkable; sampled at most maxSteps times
// world-space bounding box min / max update from one transformed local box (lo, hi), counted
// only when its z range reaches [zLo, zHi]
static __forceinline void ExpandBoundingBox(CVector* mn, CVector* mx, CVector* lo, CVector* hi) {
    float v;
    v = lo->x;
    v = v > mn->x ? mn->x : v;
    mn->x = v;
    v = lo->y;
    v = v > mn->y ? mn->y : v;
    mn->y = v;
    v = lo->z;
    v = v > mn->z ? mn->z : v;
    mn->z = v;
    v = hi->x;
    v = v < mx->x ? mx->x : v;
    mx->x = v;
    v = hi->y;
    v = v < mx->y ? mx->y : v;
    mx->y = v;
    v = hi->z;
    v = v < mx->z ? mx->z : v;
    mx->z = v;
}

// a line of sight test (buildings and objects); returns the line test counter
// 0x60dc60
int ComputeBuildingHitPoints(CVector* start, CVector* target) {
    CColPoint colPoint;
    CEntity* hit;
    ProcessLineOfSight(start, target, &colPoint, &hit, 1, 0, 0, 0, 1, 0, 0, 0);
    return CWorld::ms_iProcessLineNumCrossings;
}

// the side of e (0 front, 1 left, 2 back, 3 right: 0x60d2d0) facing against dir most
// 0x60dca0
int ComputePedHitSideFromVelocity(CPhysical* ped, CVector* hitVel) {
    CVector v;
    v.x = hitVel->x * -1.0;
    v.y = hitVel->y * -1.0;
    v.z = hitVel->z * -1.0;
    v.Normalise();
    CVector sides[4];
    ComputeEntityDirs(ped, sides);
    float best = -1.0f;
    int idx;
    float d = sides[0].x * v.x + sides[0].y * v.y + sides[0].z * v.z;
    if (d >= best) {
        best = d;
        idx = 0;
    }
    d = sides[1].x * v.x + sides[1].y * v.y + sides[1].z * v.z;
    if (d >= best) {
        best = d;
        idx = 1;
    }
    d = sides[2].x * v.x + sides[2].y * v.y + sides[2].z * v.z;
    if (d >= best) {
        best = d;
        idx = 2;
    }
    d = sides[3].x * v.x + sides[3].y * v.y + sides[3].z * v.z;
    if (d >= best)
        return 3;
    return idx;
}

// e's ground outline at height z: 4 corners of its (0.35 enlarged) box seen from above; tall
// objects use only the col boxes / spheres within 1 of z
// 0x60ddc0
bool ComputeEntityBoundingBoxCornersUncached(float height, CEntity* entity, CVector* corners) {
    if (entity->m_type == 1 && (entity->m_flags & 0x400000) && g_interiorMan.GetBoundingBox(entity, corners)) {
        corners[0].z = height;
        corners[1].z = height;
        corners[2].z = height;
        corners[3].z = height;
        return true;
    }
    if (!entity->m_matrix) {
        entity->AllocateMatrix();
        entity->m_placement.UpdateMatrix(entity->m_matrix);
    }
    CColModel* col = gModelInfos[entity->m_modelIndex]->m_pColModel;
    CColData* data = col->m_pColData;
    CMatrix* m = entity->m_matrix;
    bool tall = col->m_vecMax.z - col->m_vecMin.z > 6.0;
    CVector mn, mx;
    if (entity->m_type == 4 && data && tall && (data->m_nNumBoxes || data->m_nNumSpheres)) {
        mn.x = mn.y = mn.z = FLT_MAX;
        mx.x = mx.y = mx.z = -3.402823466e+38f;
        float zLo = height - 1.0f;
        float zHi = height + 1.0f;
        CVector wLo, wHi;
        for (int i = 0; i < data->m_nNumBoxes; i++) {
            CColBox* b = &data->m_pBoxes[i];
            wLo.FromMultiply(m, &b->m_min);
            wHi.FromMultiply(m, &b->m_max);
            if ((zLo <= wLo.z || zLo <= wHi.z) && (wLo.z <= zHi || wHi.z <= zHi))
                ExpandBoundingBox(&mn, &mx, &b->m_min, &b->m_max);
        }
        for (int i = 0; i < data->m_nNumSpheres; i++) {
            CColSphere* sp = &data->m_pSpheres[i];
            CVector* c = &sp->m_center;
            float r = sp->m_radius;
            CVector lo, hi;
            lo.x = c->x - r;
            lo.y = c->y - r;
            lo.z = c->z - r;
            hi.x = r + c->x;
            hi.y = r + c->y;
            hi.z = r + c->z;
            wLo.FromMultiply(m, &lo);
            wHi.FromMultiply(m, &hi);
            if ((zLo <= wLo.z || zLo <= wHi.z) && (wLo.z <= zHi || wHi.z <= zHi))
                ExpandBoundingBox(&mn, &mx, &lo, &hi);
        }
    } else {
        mn = col->m_vecMin;
        mx = col->m_vecMax;
    }
    float k = gArse1;
    mn.x = mn.x - k;
    mn.y = mn.y - k;
    mn.z = mn.z - k;
    mx.x = k + mx.x;
    mx.y = k + mx.y;
    mx.z = k + mx.z;
    float r2 = m->right.x * m->right.x + m->right.y * m->right.y;
    float u2 = m->up.x * m->up.x + m->up.y * m->up.y;
    float a2 = m->at.x * m->at.x + m->at.y * m->at.y;
    float hx = (mx.x - mn.x) * 0.5;
    float hy = (mx.y - mn.y) * 0.5;
    float hz = (mx.z - mn.z) * 0.5;
    CVector mid;
    mid.x = (mx.x + mn.x) * 0.5;
    mid.y = (mx.y + mn.y) * 0.5;
    mid.z = (mx.z + mn.z) * 0.5;
    CVector c;
    c.FromMultiply(m, &mid);
    float ex = hx * r2 * 2.0;
    float ey = hy * u2 * 2.0;
    float ez = hz * a2 * 2.0;
    // the axis with the longest ground projection runs along the outline
    CVector* main;
    CVector* o1;
    CVector* o2;
    float hMain, h1, h2;
    if (ey < ex && ez < ex) {
        main = &m->right;
        hMain = hx;
        o1 = &m->up;
        h1 = hy;
        o2 = &m->at;
        h2 = hz;
    } else if (ez < ey) {
        main = &m->up;
        hMain = hy;
        o1 = &m->right;
        h1 = hx;
        o2 = &m->at;
        h2 = hz;
    } else {
        main = &m->at;
        hMain = hz;
        o1 = &m->right;
        h1 = hx;
        o2 = &m->up;
        h2 = hy;
    }
    CVector dir;
    dir.x = main->x;
    dir.y = main->y;
    dir.z = 0.0f;
    CVector half;
    half.x = dir.x * hMain;
    half.y = dir.y * hMain;
    half.z = hMain * 0.0;
    CVector p1, p2;
    p1.x = c.x + half.x;
    p1.y = c.y + half.y;
    p1.z = c.z + half.z;
    p2.x = c.x - half.x;
    p2.y = c.y - half.y;
    p2.z = c.z - half.z;
    dir.Normalise();
    float along1 = (o1->x * dir.x + o1->y * dir.y) * h1;
    float perp1 = (o1->y * dir.x - o1->x * dir.y) * h1;
    float along2 = (o2->y * dir.y + o2->x * dir.x) * h2;
    float perp2 = (o2->y * dir.x - o2->x * dir.y) * h2;
    if (along1 < 0.0f) along1 = -along1;
    if (along2 < 0.0f) along2 = -along2;
    float sumAlong = along2 + along1;
    if (perp1 < 0.0f) perp1 = -perp1;
    if (perp2 < 0.0f) perp2 = -perp2;
    float sumPerp = perp2 + perp1;
    CVector side;
    side.x = dir.y * sumPerp;
    side.y = -dir.x * sumPerp;
    side.z = sumPerp * 0.0;
    CVector along;
    along.x = dir.x * sumAlong;
    along.y = dir.y * sumAlong;
    along.z = dir.z * sumAlong;
    CVector t;
    t.x = along.x + p1.x;
    t.y = p1.y + along.y;
    t.z = p1.z + along.z;
    corners[0].x = t.x - side.x;
    corners[0].y = t.y - side.y;
    corners[0].z = t.z - side.z;
    t.x = p2.x - along.x;
    t.y = p2.y - along.y;
    t.z = p2.z - along.z;
    corners[1].x = t.x - side.x;
    corners[1].y = t.y - side.y;
    corners[1].z = t.z - side.z;
    corners[2].x = t.x + side.x;
    corners[2].y = t.y + side.y;
    corners[2].z = t.z + side.z;
    t.x = along.x + p1.x;
    t.y = along.y + p1.y;
    t.z = along.z + p1.z;
    corners[3].x = t.x + side.x;
    corners[3].y = t.y + side.y;
    corners[3].z = t.z + side.z;
    corners[3].z = height;
    corners[2].z = height;
    corners[1].z = height;
    corners[0].z = height;
    return true;
}


// 0x60e940
void ComputeEntityBoundingBoxPlanesUncachedAll(float height, CEntity* entity, CVector* normals, float* ds) {
    CVector corners[4];
    ComputeEntityBoundingBoxCornersUncached(height, entity, corners);
    ComputeEntityBoundingBoxPlanesUncached(height, corners, normals, ds);
}

// 0x60ed80
bool GetIsLineOfSightClear(CVector* start, CVector* target, CEntity* entity) {
    CColLine line(*start, *target);
    CColModel* col = gModelInfos[entity->m_modelIndex]->m_pColModel;
    if (!entity->m_matrix) {
        entity->AllocateMatrix();
        entity->m_placement.UpdateMatrix(entity->m_matrix);
    }
    CMatrix* matrix = entity->m_matrix;
    return !TestLineOfSightColModel(&line.start.x, matrix, col, 0, 0);
}

// 0x60edf0
int IsWanderPathClear(CVector* start, CVector* end, float maxHeightChange, int maxNoOfSamples) {
    float dz = fabsf(start->z - end->z);
    if (maxHeightChange < dz)
        return 0;
    float z = end->z > start->z ? start->z : end->z;
    CVector from, to;
    from.x = start->x;
    from.y = start->y;
    from.z = z;
    to.x = end->x;
    to.y = end->y;
    to.z = z;
    if (!IsLineOfSightClear(&from, &to, 1, 0, 0, 0, 0, 0, 0))
        return 1;
    CVector dir;
    dir.x = end->x - start->x;
    dir.y = end->y - start->y;
    dir.z = end->z - start->z;
    float len = sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    float c = floor(len);
    int n = (int)c;
    if (n > maxNoOfSamples)
        n = maxNoOfSamples;
    if (n == 0)
        return 4;
    dir.Normalise();
    CColPoint colPoint;
    for (int i = 1; i < n; i++) {
        float f = (float)i;
        CVector step;
        step.x = f * dir.x;
        step.y = f * dir.y;
        step.z = f * dir.z;
        CVector p;
        p.x = start->x + step.x;
        p.y = step.y + start->y;
        p.z = step.z + start->z;
        float level;
        if (GetWaterLevel(p.x, p.y, p.z, &level, 0, 0)) {
            CVector w;
            w.x = p.x;
            w.y = p.y;
            w.z = level;
            float zMin = end->z < start->z ? start->z : end->z;
            CEntity* hit = 0;
            if (!ProcessVerticalLine(&w, zMin, &colPoint, &hit, 1, 0, 0, 0, 0, 0, 0))
                return 2;
        }
    }
    CColPoint ground;
    CEntity* hit = 0;
    if (!ProcessVerticalLine(start, (float)(start->z - 5.0), &ground, &hit, 1, 0, 0, 0, 0, 0, 0))
        return 3;
    float top = ground.point.z + 0.5;
    for (int i = 1; i < n; i++) {
        float f = (float)i;
        CVector p;
        p.x = start->x + f * dir.x;
        p.y = f * dir.y + start->y;
        p.z = top;
        if (!ProcessVerticalLine(&p, (float)(top - 2.0), &ground, &hit, 1, 0, 0, 0, 0, 0, 0))
            return 3;
        float gz = ground.point.z;
        if (!(fabsf(gz - top) <= 1.0f))
            return 3;
        top = gz + 0.5;
    }
    return 4;
}

// whether ped, against building with the collision normal n (b unused), should go up (climb or step):
// Keep the endpoint temporary alive only for the line test so the ground check can reuse its slot.
static inline bool IsLineClearForJump(CVector& from, CVector&& to) {
    return IsLineOfSightClear(&from, &to, 1, 0, 0, 1, 0, 0, 0);
}

// Four-argument overload.
// Never for temporary buildings, always in shallow water. Otherwise a line
// from the ped (its first col sphere's bottom against n, or lowered by 0.15 when not in group 0) along
// a direction (forward, or -n flattened when n.z > 0.5) must be clear, with ground found within 3
// below a point 3 directions ahead
// 0x60f140
bool CanPedJumpObstacle(CEntity* ped, CEntity* building, CVector* n, CVector* b) {
    CVector pos = *PlaceablePosition(ped);
    CVector dir = ped->m_matrix->up;
    if (building->m_flags & 0x400000)
        return false;
    if (gSurfaceInfos.IsShallowWater(((CPhysical*)ped)->m_nContactSurface))
        return true;
    if (n->z > 0.17f) {
        if (n->z > 0.9f)
            return false;
        CColData* data = gModelInfos[ped->m_modelIndex]->m_pColModel->m_pColData;
        CColSphere* sphere = data->m_pSpheres;
        pos.z += sphere->m_center.z - sphere->m_radius * n->z;
        float len = sqrtf(n->x * n->x + n->y * n->y);
        if (n->z > 0.5f) {
            dir.x = -n->x;
            dir.y = -n->y;
            dir.z = 0.0f;
            dir /= len;
            dir += dir * len * data->m_pSpheres->m_radius;
            float s = 4.0 < 2.0 / len ? 4.0 : 2.0 / len;
            dir *= s;
        } else {
            dir += dir * len * data->m_pSpheres->m_radius;
        }
    } else if (!IsInPedGroup((CPed*)ped)) {
        pos.z -= 0.15f;
    }
    if (IsLineClearForJump(pos, pos + dir)) {
        CVector ahead = dir * 3.0f + pos;
        bool found = false;
        float drop = ahead.z - GroundZ(ahead.x, ahead.y, ahead.z, &found, 0);
        if (found && drop < 3.0f)
            return true;
    }
    return false;
}

// the ped nearest to p
// 0x60f450
CPed* GetNearestPed(CVector* vPos) {
    float best = FLT_MAX;
    CPed* found = 0;
    for (int i = gPedPool->size; i;) {
        i--;
        if (gPedPool->flags[i].free)
            continue;
        CPed* ped = ((CPed*)(&gPedPool->objects[i]));
        if (!ped)
            continue;
        CVector* pos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        CVector d;
        d.x = vPos->x - pos->x;
        d.y = vPos->y - pos->y;
        d.z = vPos->z - pos->z;
        float dist = d.x * d.x + d.y * d.y + d.z * d.z;
        if (dist < best) {
            best = dist;
            found = ped;
        }
    }
    return found;
}

// 0x60f510
int ComputePedHitSide(CPed* ped, CPhysical* physical) { return ComputePedHitSideFromVelocity((CPhysical*)ped, &physical->m_vecMoveSpeed); }

// 0x60f530
bool ComputeEntityBoundingBoxCorners(float height, CVehicle* entity, CVector* corners) { return ComputeEntityBoundingBoxCornersUncached(height, (CEntity*)entity, corners); }

// edge normals and plane distances of e's outline at height z
// 0x60f550
void ComputeEntityBoundingBoxPlanes(float height, CEntity* entity, CVector* normals, float* ds) {
    CVector corners[4];
    ComputeEntityBoundingBoxCornersUncached(height, entity, corners);
    ComputeEntityBoundingBoxPlanesUncached(height, corners, normals, ds);
}

// 0x60f590
CVector* ComputeEntityBoundingBoxSegmentPlanes(float height, CEntity* entity, CVector* normals, float* ds) { return ComputeEntityBoundingBoxSegmentPlanesUncachedAll(height, entity, normals, ds); }

// the normal of e's outline edge 1 or 3 that ped is on the outer side of (else the nearer one)
// 0x60f5f0
void ComputeMoveDirToAvoidEntity(CEntity* ped, CEntity* entity, CVector* moveDir) {
    CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    float z = pp->z;
    CVector corners[4];
    ComputeEntityBoundingBoxCornersUncached(z, entity, corners);
    CVector normals[4];
    float dists[4];
    ComputeEntityBoundingBoxPlanesUncached(z, corners, normals, dists);
    pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    float a = pp->y * normals[1].y + pp->x * normals[1].x + pp->z * normals[1].z;
    a = a + dists[1];
    pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    float b = pp->y * normals[3].y + normals[3].x * pp->x + pp->z * normals[3].z;
    b = b + dists[3];
    if (a > 0.0f)
        *moveDir = normals[1];
    else if (b > 0.0f)
        *moveDir = normals[3];
    else if (a > b)
        *moveDir = normals[1];
    else
        *moveDir = normals[3];
}

// whether p is inside e's outline (at ped's height), once within e's bounding radius
// 0x60f700
bool LiesInsideBoundingBox(CEntity* ped, CVector* pos, CEntity* entity) {
    CVector* q = entity->m_matrix ? &entity->m_matrix->pos : (CVector*)&entity->m_placement;
    CVector d;
    d.x = pos->x - q->x;
    d.y = pos->y - q->y;
    d.z = pos->z - q->z;
    float r = gModelInfos[entity->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
    float dist2 = d.z * d.z + d.x * d.x + d.y * d.y;
    if (!(dist2 < r * r))
        return false;
    CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    float z = pp->z;
    CVector corners[4];
    ComputeEntityBoundingBoxCornersUncached(z, entity, corners);
    CVector normals[4];
    float dists[4];
    ComputeEntityBoundingBoxPlanesUncached(z, corners, normals, dists);
    for (int i = 0; i < 4; i++) {
        float v = normals[i].y * pos->y + normals[i].x * pos->x + normals[i].z * pos->z;
        v = v + dists[i];
        if (v > 0.0f)
            return false;
    }
    return true;
}

// p (with radius r) is inside e's outline (within 3 in height and in its bounding range)
// 0x60f820
bool IsEntityBlockingTarget(CEntity* entity, CVector* point, float radius) {
    CVector* pos = entity->m_matrix ? &entity->m_matrix->pos : (CVector*)&entity->m_placement;
    float dx = pos->x - point->x;
    float dy = pos->y - point->y;
    float dz = fabs(pos->z - point->z);
    if (dz > 3.0f)
        return false;
    double rad = gModelInfos[entity->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
    double rr = radius;
    float len = sqrt(dx * dx + dy * dy);
    if (len > rr * rr + rad * rad) // sic: a distance against squared radii
        return false;
    float half = (float)(radius * 0.5);
    float z = (entity->m_matrix ? &entity->m_matrix->pos : (CVector*)&entity->m_placement)->z;
    CVector corners[4];
    ComputeEntityBoundingBoxCornersUncached(z, entity, corners);
    CVector normals[4];
    float dists[4];
    ComputeEntityBoundingBoxPlanesUncached(z, corners, normals, dists);
    for (int i = 0; i < 4; i++) {
        float d = normals[i].y * point->y + normals[i].x * point->x + normals[i].z * point->z;
        d = d + dists[i];
        if (d + half > 0.0f)
            return false;
    }
    return true;
}

// the centre of e's outline at height z (two identical copies)
// 0x60f9b0
void ComputeEntityBoundingBoxCentre(float height, CEntity* entity, CVector* centre) {
    CVector corners[4];
    ComputeEntityBoundingBoxCornersUncached(height, entity, corners);
    ComputeEntityBoundingBoxCentreUncached(height, corners, centre);
}

// 0x60fa90
void ComputeEntityBoundingBoxCentreUncachedAll(float height, CEntity* entity, CVector* centre) {
    CVector corners[4];
    ComputeEntityBoundingBoxCornersUncached(height, entity, corners);
    ComputeEntityBoundingBoxCentreUncached(height, corners, centre);
}

// a sphere round e's outline at ped's height (centre of the corners, radius 1.1 times the farthest)
// 0x60fad0
void ComputeEntityBoundingSphere(CEntity* ped, CEntity* entity, CColSphere* sphere) {
    CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector a[4];
    ComputeEntityBoundingBoxCornersUncached(pp->z, entity, a);
    pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    float z = pp->z;
    CVector b[4];
    ComputeEntityBoundingBoxCornersUncached(z, entity, b);
    CVector c;
    c.z = z;
    c.x = b[0].x + 0.0f;
    c.y = 0.0f + b[0].y;
    c.x = b[1].x + c.x;
    c.y = b[1].y + c.y;
    c.x = b[2].x + c.x;
    c.y = b[2].y + c.y;
    c.x = b[3].x + c.x;
    c.y = b[3].y + c.y;
    c.x = c.x * 0.25;
    c.y = 0.25 * c.y;
    float best = 0.0f;
    for (int i = 0; i < 4; i++) {
        CVector d(a[i].x - c.x, a[i].y - c.y, a[i].z - c.z);
        float d2 = d.MagnitudeSqr();
        if (d2 > best)
            best = d2;
    }
    float r = sqrtf(best);
    sphere->Set(r * 1.1f, c, 0, 0, (unsigned char)0xff);
}

// Planes through the outline's centre and each corner, used to classify directions.
// 0x60d500
CVector* ComputeEntityBoundingBoxSegmentPlanesUncached(const CVector* corners, const CVector* centre, CVector* normals, float* ds) {
    for (int i = 0; i < 4; ++i) {
        CVector n = CVector(-(corners[i].y - centre->y), corners[i].x - centre->x, 0.0f);
        normals[i] = n;
        ds[i] = -DotProduct(corners[i], n);
    }
    return normals;
}

// 0x60d200
int ComputeEntityHitSideFromPlanes(const CVector* pos, const CVector* normals, const float* ds) {
    for (int i = 0; i < 4; ++i) {
        int previous = (i + 3) & 3;
        if (DotProduct(*pos, normals[previous]) + ds[previous] >= 0.0f &&
            DotProduct(*pos, normals[i]) + ds[i] < 0.0f)
            return i;
    }
    return 0;
}

// 0x60d2d0
void ComputeEntityDirs(CPhysical* entity, CVector* dirs) {
    CVector forward, right;
    if (entity->m_matrix) {
        forward = entity->m_matrix->up;
        right = entity->m_matrix->right;
    } else {
        float heading = entity->m_placement.heading;
        forward.x = -sin(heading);
        forward.y = cos(heading);
        forward.z = 0.0f;
        right.x = forward.y;
        right.y = -forward.x;
        right.z = 0.0f;
    }
    dirs[0] = forward;
    dirs[1].x = -right.x;
    dirs[1].y = -right.y;
    dirs[1].z = -right.z;
    dirs[2].x = -forward.x;
    dirs[2].y = -forward.y;
    dirs[2].z = -forward.z;
    dirs[3] = right;
}

// 0x60e980
CVector* ComputeEntityBoundingBoxSegmentPlanesUncachedAll(float height, CEntity* entity, CVector* normals, float* ds) {
    CVector corners[4];
    ComputeEntityBoundingBoxCornersUncached(height, entity, corners);
    CVector centre = CVector(0.0f, 0.0f, height);
    for (int i = 0; i < 4; ++i) {
        centre.x += corners[i].x;
        centre.y += corners[i].y;
    }
    centre.x *= 0.25f;
    centre.y *= 0.25f;
    return ComputeEntityBoundingBoxSegmentPlanesUncached(corners, &centre, normals, ds);
}

// Closest point on the outline, using corners if none of the edge projections fall on an edge.
// 0x60ea20
bool ComputeClosestSurfacePointFromCorners(const CVector* pos, const CVector* corners, CVector* closestPoint) {
    float best = FLT_MAX;
    bool found = false;
    for (int i = 0; i < 4; ++i) {
        const CVector& origin = corners[i];
        CVector edge = corners[(i + 1) % 4] - origin;
        const float length = sqrtf(edge.x * edge.x + edge.y * edge.y + edge.z * edge.z);
        const float reciprocal = 1.0f / length;
        edge.x *= reciprocal;
        edge.y *= reciprocal;
        edge.z *= reciprocal;
        const CVector delta = *pos - origin;
        const float projection = delta.y * edge.y + delta.x * edge.x + delta.z * edge.z;
        if (projection >= 0.0f && projection <= length) {
            const CVector offset = projection * edge;
            const CVector projected = origin + offset;
            const CVector d = *pos - projected;
            const float dist = d.x * d.x + d.y * d.y + d.z * d.z;
            if (dist < best) {
                *closestPoint = projected;
                best = dist;
                found = true;
            }
        }
    }
    if (!found) {
        for (int i = 0; i < 4; ++i) {
            const CVector d = corners[i] - *pos;
            const float dist = d.x * d.x + d.y * d.y + d.z * d.z;
            if (dist < best) {
                *closestPoint = corners[i];
                best = dist;
                found = true;
            }
        }
    }
    return found;
}

// 0x60f5b0
bool NearestObjectOutlinePoint(const CVector* point, CEntity* entity, CVector* closest) {
    CVector corners[4];
    ComputeEntityBoundingBoxCornersUncached(point->z, entity, corners);
    return ComputeClosestSurfacePointFromCorners(point, corners, closest);
}

// 0x60f970
int FindObjectOutlineSide(const CVector* point, CEntity* entity) {
    CVector normals[4];
    float offsets[4];
    ComputeEntityBoundingBoxSegmentPlanesUncachedAll(point->z, entity, normals, offsets);
    return ComputeEntityHitSideFromPlanes(point, normals, offsets);
}

// 0x60f9f0
bool NearestObjectOutlinePointToPed(CEntity* subject, CEntity* entity, CVector* closest) {
    const CVector* point = subject->m_matrix ? &subject->m_matrix->pos : (CVector*)&subject->m_placement;
    CVector corners[4];
    ComputeEntityBoundingBoxCornersUncached(point->z, entity, corners);
    return ComputeClosestSurfacePointFromCorners(point, corners, closest);
}

// 0x60fa40
int ComputeEntityHitSideOfPed(CPed* ped, CPhysical* entity) {
    const CVector* point = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector normals[4];
    float offsets[4];
    ComputeEntityBoundingBoxSegmentPlanesUncachedAll(point->z, entity, normals, offsets);
    return ComputeEntityHitSideFromPlanes(point, normals, offsets);
}

static CEntity* FindDetourBlocker(CEntity* ped, CEntity* obstacle, CVector* path, int count,
                                 const CVector& centre, int& blockedAt) {
    for (int i = 1; i < count; ++i) {
        CVector from = path[i - 1];
        CVector to = path[i];
        CVector direction = CVector(to.x - from.x, to.y - from.y, 0.0f);
        direction.Normalise();
        CVector shift = CVector(0.5f * direction.y, -0.5f * direction.x, 0.0f);
        if (DotProduct(to - centre, shift) < 0.0f)
            shift = -1.0f * shift;
        CEntity* hit = 0;
        CColPoint point;
        if (!ProcessLineOfSight(&from, &to, &point, &hit, 1, 1, 1, 1, 0, 0, 0, 0)) {
            from = from + shift;
            to = to + shift;
            if (!ProcessLineOfSight(&from, &to, &point, &hit, 1, 1, 1, 1, 0, 0, 0, 0))
                continue;
        }
        if (hit == ped || hit == obstacle)
            continue;
        if (hit->m_type == 3 && reinterpret_cast<CPed*>(hit)->m_nMoveState != 1) {
            if (!hit->m_matrix) {
                hit->AllocateMatrix();
                hit->m_placement.UpdateMatrix(hit->m_matrix);
            }
            if (DotProduct(path[i] - path[i - 1], hit->m_matrix->up) >= 0.0f)
                continue;
        }
        blockedAt = i;
        return hit;
    }
    return 0;
}

static float ComputeDetourLength(const CVector* path, int count) {
    float length = 0.0f;
    for (int i = 1; i < count; ++i)
        length += (path[i] - path[i - 1]).Magnitude();
    return length;
}

// 0x60fd00
unsigned char ComputeRouteRoundEntityBoundingBox(CEntity* ped, const CVector* from, CEntity* obstacle, const CVector* to,
                          CPointRoute* route, int direction) {
    route->count = 0;
    float z = (ped->m_matrix ? ped->m_matrix->pos : *reinterpret_cast<CVector*>(&ped->m_placement)).z;
    CVector corners[4], normals[4];
    float offsets[4];
    float savedMargin = gArse1;
    gArse1 = 0.2f;
    ComputeEntityBoundingBoxCornersUncached(z, obstacle, corners);
    ComputeEntityBoundingBoxPlanesUncached(z, corners, normals, offsets);
    gArse1 = savedMargin;
    for (int i = 0; i < 4; ++i)
        if (DotProduct(*from, normals[i]) + offsets[i] > 0.0f &&
            DotProduct(*to, normals[i]) + offsets[i] > 0.0f)
            return 0;
    CVector sectors[4];
    float sectorOffsets[4];
    ComputeEntityBoundingBoxSegmentPlanesUncachedAll(z, obstacle, sectors, sectorOffsets);
    if (ComputeEntityHitSideFromPlanes(from, sectors, sectorOffsets) == ComputeEntityHitSideFromPlanes(to, sectors, sectorOffsets))
        return 0;
    ComputeEntityBoundingBoxCornersUncached(z, obstacle, corners);
    ComputeEntityBoundingBoxPlanesUncached(z, corners, normals, offsets);
    CVector a = *from, b = *to, delta = b - a;
    bool touches = false;
    for (int i = 0; i < 4; ++i) {
        float x = DotProduct(a, normals[i]) + offsets[i];
        float y = DotProduct(b, normals[i]) + offsets[i];
        int sideA = x > 0.2f ? 1 : (x < -0.2f ? -1 : 0);
        int sideB = y > 0.2f ? 1 : (y < -0.2f ? -1 : 0);
        if (sideA < 0 && sideB > 0)
            b = *from + (-((DotProduct(*from, normals[i]) + offsets[i]) / DotProduct(delta, normals[i]))) * delta;
        else if (sideA > 0 && sideB < 0)
            a = *from + (-((DotProduct(*from, normals[i]) + offsets[i]) / DotProduct(delta, normals[i]))) * delta;
        else if (sideA >= 0 && sideB >= 0) {
            touches = true;
            if (!sideA)
                a = a + (0.2f - x) * normals[i];
            if (!sideB)
                b = b + (0.2f - y) * normals[i];
        }
    }
    if (!touches) {
        CColSphere sphere;
        ComputeEntityBoundingSphere(ped, obstacle, &sphere);
        CVector ray = CVector(delta.x, delta.y, 0.0f);
        if (ray.MagnitudeSqr() == 0.0f)
            return 0;
        ray.Normalise();
        CVector origin = *from;
        if (!sphere.IntersectRay(&origin, &ray, &a, &b))
            return 0;
    }

    CVector origin = a;
    delta = b - a;
    int entry = -1, exit = -1;
    for (int i = 0; i < 4; ++i) {
        float x = DotProduct(a, normals[i]) + offsets[i];
        float y = DotProduct(b, normals[i]) + offsets[i];
        if (x > 0.0f && y <= 0.0f) {
            a = origin + (-((DotProduct(origin, normals[i]) + offsets[i]) / DotProduct(delta, normals[i]))) * delta;
            entry = i;
        } else if (x <= 0.0f && y > 0.0f) {
            b = origin + (-((DotProduct(origin, normals[i]) + offsets[i]) / DotProduct(delta, normals[i]))) * delta;
            exit = i;
        }
    }
    if (entry < 0 || exit < 0)
        return 0;

    CVector paths[2][6];
    int counts[2];
    for (int side = 0; side < 2; ++side) {
        CVector* path = paths[side];
        int step = side ? 1 : 3;
        int corner = (entry + (side ? 4 : 3)) & 3;
        int end = (exit + (side ? 3 : 4)) & 3;
        int count = 1;
        path[0] = *from;
        for (;;) {
            path[count++] = corners[corner];
            if (corner == end)
                break;
            corner = (corner + step) & 3;
        }
        path[count++] = *to;
        counts[side] = count;
    }
    int selected = direction == 1 ? 0 : 1;
    if (!direction) {
        CVector centre = 0.25f * (corners[0] + corners[1] + corners[2] + corners[3]);
        int firstBlock = 0, secondBlock = 0;
        CEntity* first = FindDetourBlocker(ped, obstacle, paths[0], counts[0], centre, firstBlock);
        CEntity* second = FindDetourBlocker(ped, obstacle, paths[1], counts[1], centre, secondBlock);
        if (!first && second)
            selected = 0;
        else if (first && !second)
            selected = 1;
        else if (first && second && firstBlock == 1 && secondBlock > 1)
            selected = 1;
        else if (first && second && secondBlock == 1 && firstBlock > 1)
            selected = 0;
        else if (first != second) {
            float radius0 = gModelInfos[first->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
            float radius1 = gModelInfos[second->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
            selected = radius1 <= radius0 ? 1 : 0;
        } else
            selected = ComputeDetourLength(paths[1], counts[1]) <= ComputeDetourLength(paths[0], counts[0]) ? 1 : 0;
    }
    for (int i = 1; i < counts[selected]; ++i)
        route->points[route->count++] = paths[selected][i];
    if (route->count > 1) {
        ComputeEntityBoundingBoxSegmentPlanesUncachedAll(from->z, obstacle, sectors, sectorOffsets);
        int startSector = ComputeEntityHitSideFromPlanes(from, sectors, sectorOffsets);
        ComputeEntityBoundingBoxSegmentPlanesUncachedAll(route->points[1].z, obstacle, sectors, sectorOffsets);
        if (startSector == ComputeEntityHitSideFromPlanes(&route->points[1], sectors, sectorOffsets)) {
            for (int i = 1; i < route->count; ++i)
                route->points[i - 1] = route->points[i];
            --route->count;
        }
    }
    --route->count;
    return static_cast<unsigned char>(selected + 1);
}

// 0x611710
unsigned char BuildObjectDetour(CPed* ped, CEntity* obstacle, void* to, void* route, int direction) {
    CEntity* entity = static_cast<CEntity*>(ped);
    CVector* from = entity->m_matrix ? &entity->m_matrix->pos : reinterpret_cast<CVector*>(&entity->m_placement);
    return ComputeRouteRoundEntityBoundingBox(entity, from, obstacle, static_cast<CVector*>(to),
                       static_cast<CPointRoute*>(route), direction);
}

// the length of the part of the line ped -> target inside e's outline: false (and len) when the
// line crosses it, true when it misses the bounding sphere or stays outside one edge
// 0x610fd0
bool GetIsLineOfSightClearForPed(CEntity* ped, CVector* target, CEntity* entity, float* intersectionLength) {
    CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector a = *pp;
    CVector b = *target;
    CColSphere sphere;
    ComputeEntityBoundingSphere(ped, entity, &sphere);
    CVector dir;
    dir.x = b.x - a.x;
    dir.y = b.y - a.y;
    dir.z = b.z - a.z;
    dir.NormaliseAndMag();
    CVector in, out;
    if (!sphere.IntersectRay(&a, &dir, &in, &out))
        return true;
    pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    float z = pp->z;
    CVector corners[4];
    ComputeEntityBoundingBoxCornersUncached(z, entity, corners);
    CVector normals[4];
    float dists[4];
    ComputeEntityBoundingBoxPlanesUncached(z, corners, normals, dists);
    *intersectionLength = 0.0f;
    float eps = gArse1;
    bool crosses = true;
    for (int i = 0; i < 4; i++) {
        float va = normals[i].y * a.y + normals[i].x * a.x + normals[i].z * a.z;
        va = va + dists[i];
        float vb = normals[i].y * b.y + normals[i].x * b.x + normals[i].z * b.z;
        vb = vb + dists[i];
        int sa = 0;
        if (eps < va)
            sa = 1;
        else if (-eps > va)
            sa = -1;
        int sb = 0;
        if (vb > eps)
            sb = 1;
        else if (-eps > vb)
            sb = -1;
        if (sa >= 0 && sb >= 0) {
            crosses = false;
            return !crosses;
        }
        if (sa > 0) {
            float den = normals[i].y * dir.y + normals[i].x * dir.x + normals[i].z * dir.z;
            if (fabsf(den) > 0.001f) {
                float t = -(va / den);
                CVector step;
                step.x = dir.x * t;
                step.y = dir.y * t;
                step.z = dir.z * t;
                a.x = a.x + step.x;
                a.y = a.y + step.y;
                a.z = a.z + step.z;
            }
        } else if (sb > 0) {
            float den = normals[i].y * dir.y + normals[i].x * dir.x + normals[i].z * dir.z;
            if (fabsf(den) > 0.001f) {
                float t = -(va / den);
                CVector step;
                step.x = dir.x * t;
                step.y = dir.y * t;
                step.z = dir.z * t;
                b.x = step.x + a.x;
                b.y = step.y + a.y;
                b.z = step.z + a.z;
            }
        }
    }
    CVector d;
    d.x = b.x - a.x;
    d.y = b.y - a.y;
    d.z = b.z - a.z;
    *intersectionLength = sqrtf(d.y * d.y + d.x * d.x + d.z * d.z);
    return !crosses;
}

// target pushed out of the outlines of the entities in the ped's two scanners (within 50 of the
// ped), then stepped back towards the ped while the counter test passes (up to 15 steps)
// 0x611320
void ComputeClearTarget(CPed* ped, CVector* target, CVector* clearTarget) {
    *clearTarget = *target;
    CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector d;
    d.x = clearTarget->x - p->x;
    d.y = clearTarget->y - p->y;
    float d2s = d.x * d.x + d.y * d.y;
    if (d2s > 2.5e+03f)
        return;
    // the original writes the inner body twice, once per scanner (two calls of each helper)
    CEntity** list;
    list = ped->m_intelligence->m_vehicleScanner.m_apEntities;
    for (int i = 0; i < 16; i++) {
        CEntity* e = list[i];
        if (!e)
            continue;
        CVector* q = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        d.x = q->x - clearTarget->x;
        d.y = q->y - clearTarget->y;
        d.z = q->z - clearTarget->z;
        float d2 = d.z * d.z + d.x * d.x + d.y * d.y;
        float len;
        if (d2 < 25.0 && LiesInsideBoundingBox(ped, clearTarget, e) && !GetIsLineOfSightClearForPed(ped, clearTarget, e, &len)) {
            CVector dir;
            dir.x = clearTarget->x - p->x;
            dir.y = clearTarget->y - p->y;
            dir.z = clearTarget->z - p->z;
            dir.Normalise();
            float k = gArse1 + len;
            dir.x = k * dir.x;
            dir.y = dir.y * k;
            dir.z = k * dir.z;
            clearTarget->x = clearTarget->x - dir.x;
            clearTarget->y = clearTarget->y - dir.y;
            clearTarget->z = clearTarget->z - dir.z;
        }
    }
    list = ped->m_intelligence->m_pedScanner.m_apEntities;
    for (int i = 0; i < 16; i++) {
        CEntity* e = list[i];
        if (!e)
            continue;
        CVector* q = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        d.x = q->x - clearTarget->x;
        d.y = q->y - clearTarget->y;
        d.z = q->z - clearTarget->z;
        float d2 = d.z * d.z + d.x * d.x + d.y * d.y;
        float len;
        if (d2 < 25.0 && LiesInsideBoundingBox(ped, clearTarget, e) && !GetIsLineOfSightClearForPed(ped, clearTarget, e, &len)) {
            CVector dir;
            dir.x = clearTarget->x - p->x;
            dir.y = clearTarget->y - p->y;
            dir.z = clearTarget->z - p->z;
            dir.Normalise();
            float k = gArse1 + len;
            dir.x = k * dir.x;
            dir.y = dir.y * k;
            dir.z = k * dir.z;
            clearTarget->x = clearTarget->x - dir.x;
            clearTarget->y = clearTarget->y - dir.y;
            clearTarget->z = clearTarget->z - dir.z;
        }
    }
    CVector step;
    step.x = p->x - clearTarget->x;
    step.y = p->y - clearTarget->y;
    step.z = p->z - clearTarget->z;
    step.Normalise();
    float k = gArse1;
    step.x = k * step.x;
    step.y = step.y * k;
    step.z = k * step.z;
    int n = 1 - (int)(-5.0 / k);
    for (int i = 0; i < n; i++) {
        d.x = p->x - clearTarget->x;
        d.y = p->y - clearTarget->y;
        d.z = p->z - clearTarget->z;
        float d2 = d.x * d.x + d.y * d.y + d.z * d.z;
        if (!(d2 < 25.0))
            return;
        float dot = d.z * step.z + step.y * d.y + d.x * step.x;
        if (dot < 0.0f)
            return;
        CColPoint colPoint;
        CEntity* hit;
        ProcessLineOfSight(p, clearTarget, &colPoint, &hit, 1, 0, 0, 0, 1, 0, 0, 0);
        if (CWorld::ms_iProcessLineNumCrossings % 2 != 1) // sic: the counter, not the line test's result
            return;
        clearTarget->x = step.x + clearTarget->x;
        clearTarget->y = step.y + clearTarget->y;
        clearTarget->z = clearTarget->z + step.z;
    }
}

// Small out-of-line accessors recovered from retail; original owning type is unestablished.
// 0x60d0d0
unsigned DeadCode_60d0d0() { return 0x10; }
