#include "PlayerInfo.h"
#include "ColourSet_577.h"
#include "Maths.h"
#include "Common.h"
#include <stdlib.h>
#include "DataGlobals.h"
#include "SurfaceInfos.h"
#include "AudioEngine.h"
#include <math.h>
#include <string.h>
#include <stdio.h>
#include "Object.h"
#include "Ped.h"
#include "Vehicle.h"
#include "BaseModelInfo.h"
#include "Rect.h"
#include "Matrix.h"
#include "Camera.h"
#include "World.h"
#include "General.h"
#include "rw_min.h"
#include "ColPoint.h"
#include "ColData.h"
#include "tasks/TaskSimpleClasses.h"
#include "ColModel.h"
#include "ObjectInfo.h"
#include "ColLine.h"
#include "EntryInfoNode.h"
#include "PedIntelligence.h"
#include "RealTimeShadowManager.h"
#include "FxManager.h"
#include "Bike.h"
#include "Automobile.h"
#include "Timer.h"
#include "Sector.h"
#include "Zone.h"
#include "CollisionTests.h"
#include "Glass.h"
#include "Pickups.h"
#include "ModelIndices.h"
#include "TimeCycle.h"
#include "CullZones.h"
#include "CarCtrl.h"
#include "Stats.h"
#include "rw_api.h"
float gHeightTurnScale = 0.00001f; // 0x9400b0
float gHeightDiffLimit = 0.5f; // 0x9400b4
// 0x5531f0-0x5596f8: trivial functions.
// Externs and prototypes live in the headers (World.h, ModelIndices.h, TimeCycle.h, CarCtrl.h, Glass.h, Timer.h ...).

float gPostFxLightBlend = 0.5f; // 0x940060
char gNoMoreCollisionTorque; // 0xc100ba
float gSoftContactMaximumDepth = 0.5f; // 0x940034
float gSoftContactDepthScale = 2.0f; // 0x940038
float gSoftContactDamping = 0.95f; // 0x94003c
float gSoftContactUpwardDamping = 1.05f; // 0x940040
float gSoftContactWheelDamping = 0.4f; // 0x940044
float gSpringDampingFactorLimit = 0.25f; // 0x940048 damping factor limit
float gSpringDampingSpeedFraction = 0.999f; // 0x94004c
float CVehicle::m_fAirResistanceMult = 2.5f; // 0x94b9e8 (data layout order)
float gSlowSpeedFactorA = 0.2f; // 0x9400a0 (slow normal speed: their product)
float gSlowSpeedFactorB = 0.707f; // 0x94009c (slow normal speed: their product)
float gSlowAdhesionFactor = 0.05f; // 0x940098 (adhesion factor then)
float gShiftDepthScale = 1.5f; // 0x9400a8
float gShiftDepthScaleUp = 0.75f; // 0x9400ac
float gShiftSpeedLimit = 1.5f; // 0x9400a4
// a collision point (point, normal) as far as 0x5563b0 reads it here
float gSwingReboundFactor = -0.2f; // 0x9400b8 (swing limit, rebound)
float gSwingLimit = 1.8849558f; // 0x9400bc (swing limit, rebound)
float gRollTurnSpeedLimit = 0.01f; // 0x9400c4
float gRollMoveSpeedLimit = 0.05f; // 0x9400c8
// ---- 0x5596f8-0x5601a0: CPhysical collision (was src/entities/unit_5596f8.cpp; one object with the
// above: CPhysical's vtable slots 0x55e970/0x55ee80/0x55eda0 are here, objmap.py finds no boundary). (the globals of both halves have one name and type each)
RwMatrix* gTmpMatrixA; // 0xbffbf0
float gStepDampingBase = 0.707f; // 0x940030 per-step damping base of 0x55e970
float gElasticityScale = 2.0f; // 0x94002c (2.0: field_9c factor of 0x55ee80)
float gCollisionForceScale = 150.0f; // 0x940050 (150.0)
float gVehicleContactScale = 1.0f; // 0x940054 (1.0)
float gMoveSpeedSqrLimit = 0.02f; // 0x940058 (0.02, move speed squared)
float gTurnSpeedSqrLimit = 0.01f; // 0x94005c (0.01, turn speed squared)
float gVcogMassFactor = 4.0f; // 0x9400cc (4.0)
float gObjectHitForceScale = 0.2f; // 0x9400d0 (0.2)
float gRollDampingBase = 0.5f; // 0x9400c0

// CPhysical ctor: entity base, a unit matrix, mass / turn mass 1, zero velocities and forces
// 0x5531f0
CPhysical::CPhysical() {
    AllocateStaticMatrix();
    m_matrix->SetUnity();
    m_mass = 1.0f;
    m_pMovingList = 0;
    m_turnMass = 1.0f;
    m_restFrames = 0;
    m_numCollidedEntities = 0;
    m_fVelocityFrequency = 1.0f;
    m_airResistance = 0.1f;
    // the speed vectors (move, turn, the two pushes, +0x74, +0x80), each from a zero CVector
    CVector z0 = CVector(0.0f, 0.0f, 0.0f);
    *(CVector*)(&m_vecMoveSpeed.x) = z0;
    CVector z1 = CVector(0.0f, 0.0f, 0.0f);
    *(CVector*)&m_vecTurnSpeed.x = z1;
    CVector z2 = CVector(0.0f, 0.0f, 0.0f);
    *(CVector*)&m_vecFrictionMoveSpeed.x = z2;
    CVector z3 = CVector(0.0f, 0.0f, 0.0f);
    *(CVector*)&m_vecFrictionTurnSpeed.x = z3;
    CVector z4 = CVector(0.0f, 0.0f, 0.0f);
    *(CVector*)&m_vecForce.x = z4;
    CVector z5 = CVector(0.0f, 0.0f, 0.0f);
    *(CVector*)&m_vecTorque.x = z5;
    for (int i = 0; i < 6; i++)
        m_collidedEntities[i] = 0;
    m_collisionImpulse = 0.0f;
    CVector z6 = CVector(0.0f, 0.0f, 0.0f);
    m_collisionPiece = 0;
    m_flags |= 1;
    *(CVector*)&m_vecLastCollisionImpactVelocity.x = z6;
    CVector z7 = CVector(0.0f, 0.0f, 0.0f);
    *(CVector*)&m_vecLastCollisionPosn.x = z7;
    m_fPrevDistFromCam = 100.0f;
    CVector z8 = CVector(0.0f, 0.0f, 0.0f);
    m_movedDistance = 0.0f;
    m_attachQuatW = 0.0f;
    m_attachQuatX = 0.0f;
    m_attachQuatY = 0.0f;
    m_attachQuatZ = 0.0f;
    m_dynamicLighting = 0.0f;
    m_fContactSurfaceBrightness = 1.0f;
    *(CVector*)&m_vecCentreOfMass.x = z8;
    m_collisionEntity = (CEntity*)(intptr_t)0;
    m_attachedTo = (CEntity*)(intptr_t)0;
    m_ignoredCollisionEntity = (CEntity*)(intptr_t)0;
    m_shadow = 0;
    m_physicalFlags = 2;
}

// 0x553420
CPhysical::~CPhysical() {
    if (m_shadow)
        gRealTimeShadows.ReturnRealTimeShadow(m_shadow);
}

// off every sector list (field_b0's nodes); with flag 0x100 the entity's own Remove
// 0x553490
void CPhysical::Remove() {
    if (m_flags & 0x100) {
        CEntity::Remove();
        return;
    }
    CEntryInfoNode* e = m_pCollisionList.first;
    while (e) {
        CPtrListDouble* l = e->list;
        CPtrNodeDouble* n = e->node;
        if (l->first == n)
            l->first = n->next;
        if (n->prev)
            n->prev->next = n->next;
        if (n->next)
            n->next->prev = n->prev;
        PtrNodeDoubleFree(n);
        CEntryInfoNode* node = e;
        e = e->next;
        CEntryInfoList* list = &m_pCollisionList;
        if (list->first == node)
            list->first = node->next;
        if (node->prev)
            node->prev->next = node->next;
        if (node->next)
            node->next->prev = node->prev;
        EntryInfoNodeDelete(node);
    }
}

// moves the entity to the sector lists of its current bound rect, reusing its entry nodes
// (new ones as needed, leftovers freed); with flag 0x100 the entity's own Remove and Add
// 0x553530
void CPhysical::UpdateSectorEntries() {
    if (m_flags & 0x100) {
        CEntity::Remove();
        CEntity::Add();
        return;
    }
    CEntryInfoNode* pOldInfoNode = m_pCollisionList.first;
    CEntryInfoNode* pInfoNode;
    CPtrListDouble* pList;
    CPtrListDouble* pOldList;
    CPtrNodeDouble* pNode;

    CRect rect;
    GetBoundRect(&rect);

    int x0 = (int)floor((float)(rect.left / 50.0 + 60.0));
    int x1 = (int)floor((float)(rect.right / 50.0 + 60.0));
    int y1 = (int)floor((float)(rect.bottom / 50.0 + 60.0));
    int y0 = (int)floor((float)(rect.top / 50.0 + 60.0));

    for (int y = y0; y <= y1; y++) {
        for (int x = x0; x <= x1; x++) {
            CRepeatSector& rsector = gRepeatSectors[(y & 15) * 16 + (x & 15)];
            switch (m_type) {
                case 2: pList = &rsector.lists[0]; break;
                case 3: pList = &rsector.lists[1]; break;
                case 4: pList = &rsector.lists[2]; break;
            }
            if (pOldInfoNode) {
                pOldList = pOldInfoNode->list;
                pNode = pOldInfoNode->node;
                if (pOldList->first == pNode)
                    pOldList->first = pNode->next;
                if (pNode->prev)
                    pNode->prev->next = pNode->next;
                if (pNode->next)
                    pNode->next->prev = pNode->prev;
                pNode->prev = 0;
                pNode->next = pList->first;
                if (pList->first)
                    pList->first->prev = pNode;
                pList->first = pNode;
                pOldInfoNode->sector = &rsector;
                pOldInfoNode->list = pList;
                pOldInfoNode = pOldInfoNode->next;
            } else {
                pNode = new CPtrNodeDouble(this);
                pNode->prev = 0;
                pNode->next = pList->first;
                if (pList->first)
                    pList->first->prev = pNode;
                pList->first = pNode;
                pInfoNode = new CEntryInfoNode(pList, pNode, &rsector);
                pInfoNode->prev = 0;
                pInfoNode->next = m_pCollisionList.first;
                if (m_pCollisionList.first)
                    m_pCollisionList.first->prev = pInfoNode;
                m_pCollisionList.first = pInfoNode;
            }
        }
    }

    pInfoNode = pOldInfoNode;
    while (pInfoNode) {
        pList = pInfoNode->list;
        pNode = pInfoNode->node;
        if (pList->first == pNode)
            pList->first = pNode->next;
        if (pNode->prev)
            pNode->prev->next = pNode->next;
        if (pNode->next)
            pNode->next->prev = pNode->prev;
        PtrNodeDoubleFree(pNode);

        CEntryInfoNode* pOld = pInfoNode;
        pInfoNode = pInfoNode->next;
        if (m_pCollisionList.first == pOld)
            m_pCollisionList.first = pOld->next;
        if (pOld->prev)
            pOld->prev->next = pOld->next;
        if (pOld->next)
            pOld->next->prev = pOld->prev;
        EntryInfoNodeDelete(pOld);
    }
}

// 0x5537f0
void CPhysical::AddToMovingList() {
    if (m_pMovingList || (m_flags & 0x40000))
        return;
    CPtrNodeDouble* n = PtrNodeDoubleAlloc(0xc);
    if (n)
        n->item = this;
    else
        n = 0;
    m_pMovingList = n;
    n->prev = 0;
    n->next = gListMovingEntityPtrs.first;
    if (gListMovingEntityPtrs.first)
        gListMovingEntityPtrs.first->prev = n;
    gListMovingEntityPtrs.first = n;
}

// 0x553850
void CPhysical::RemoveFromMovingList() {
    CPtrNodeDouble* n = (CPtrNodeDouble*)m_pMovingList;
    if (!n)
        return;
    if (gListMovingEntityPtrs.first == n)
        gListMovingEntityPtrs.first = n->next;
    if (n->prev)
        n->prev->next = n->next;
    if (n->next)
        n->next->prev = n->prev;
    PtrNodeDoubleFree((CPtrNodeDouble*)m_pMovingList);
    m_pMovingList = 0;
}

// records the strongest collision of the frame: damage +0xd8, entity +0xdc (a reference), the col
// point's position +0xec, its normal * dir +0xe0, piece +0xf8; an object hit by / hitting a 'A'
// surface gets 0x80000 at +0x140; then a +0x148 byte for flag 0x80 hits by that model
// 0x5538b0
void CPhysical::RecordCollision(float a, CEntity* other, CColPoint* colPoint, float b) {
    CColPoint* cp = colPoint;
    if (a > m_collisionImpulse) {
        m_collisionPiece = cp->field_21;
        m_collisionImpulse = a;
        if (m_collisionEntity)
            m_collisionEntity->CleanUpOldReference((&m_collisionEntity));
        m_collisionEntity = (CEntity*)((intptr_t)other);
        other->RegisterReference((&m_collisionEntity));
        CVector n = CVector(b * cp->normal.x, cp->normal.y * b, b * cp->normal.z);
        *(CVector*)&m_vecLastCollisionPosn.x = cp->point;
        *(CVector*)&m_vecLastCollisionImpactVelocity.x = n;
        if (m_type == 4 && cp->surfaceB == 'A')
            ((CObject*)this)->m_objectFlags |= 0x80000;
        else if (other->m_type == 4 && cp->surfaceA == 'A')
            ((CObject*)other)->m_objectFlags |= 0x80000;
    }
    if ((m_physicalFlags & 0x80) && other->m_modelIndex == MI_POOL_CUE_BALL && m_type == 4)
        ((CObject*)this)->m_lastDamageType = ((CObject*)this)->m_lastDamageType != -1 ? 0x32 : 0x35; // m_type == 4: an object
}

// a move impulse divided by the mass (+0x8c); none with flags 0x60, no z with flag 0x80
// 0x5539e0
void CPhysical::ApplyMoveForce(CVector f) {
    if (m_physicalFlags & 0x60)
        return;
    if (m_physicalFlags & 0x80)
        f.z = 0.0f;
    float inv = 1.0f / m_mass;
    f.x *= inv;
    f.y *= inv;
    f.z *= inv;
    m_vecMoveSpeed.x += f.x;
    m_vecMoveSpeed.y += f.y;
    m_vecMoveSpeed.z += f.z;
}

// a turn impulse only: turn speed += (point - centre of mass) x f / turn mass (+0x90); none with
// flag 0x10, origin centre with 0x40, no z with 0x20
// 0x553a40
void CPhysical::ApplyTurnForce(CVector f, CVector point) {
    unsigned flags = m_physicalFlags;
    if (flags & 0x10)
        return;
    CVector com = CVector(0.0f, 0.0f, 0.0f);
    CVector r; // also the centre of mass's result (the original's slot sharing)
    if (!(m_physicalFlags & 0x40))
        com = *RotateVectorTo(&r, *m_matrix, *(CVector*)&m_vecCentreOfMass.x);
    if (m_physicalFlags & 0x20) {
        f.z = 0.0f;
        point.z = 0.0f;
    }
    r.x = point.x - com.x;
    r.y = point.y - com.y;
    r.z = point.z - com.z;
    float turnMass = m_turnMass;
    CVector d = ::operator*(1.0f / turnMass, CrossProduct(r, f));
    m_vecTurnSpeed.x += d.x;
    m_vecTurnSpeed.y += d.y;
    m_vecTurnSpeed.z += d.z;
}

// an impulse f at a point: move speed += f / mass (none with flags 0x60, no z with 0x80); with
// turn (and not flag 0x10) turn speed += (point - centre of mass) x f / turn mass (+0x90, grown
// by mass * 0.5 * (+0xac)^2 with flag 0x40, which also keeps the centre at the origin; flag 0x20
// drops the z parts)
// The inline CVector operator/ (the out-of-line one, 0x4102e0, is a separate copy)
static inline CVector VecDiv_553b(const CVector& v, float d) {
    float inv = 1.0f / d;
    return CVector(v.x * inv, v.y * inv, v.z * inv);
}

// 0x553b20
void CPhysical::ApplyForce(CVector f, CVector point, bool turn) {
    CVector fm = f;
    if (m_physicalFlags & 0x80)
        fm.z = 0.0f;
    if (!(m_physicalFlags & 0x60)) {
        float inv = 1.0f / m_mass;
        fm.x *= inv;
        fm.y *= inv;
        fm.z *= inv;
        CVector* ms = (CVector*)(&m_vecMoveSpeed.x);
        ms->x += fm.x;
        ms->y += fm.y;
        ms->z += fm.z;
    }
    unsigned flags = m_physicalFlags;
    if ((flags & 0x10) || !turn)
        return;
    CVector com = CVector(0.0f, 0.0f, 0.0f);
    float turnMass = m_turnMass;
    CVector r;
    if (m_physicalFlags & 0x40)
        turnMass = m_mass * 0.5 * m_vecCentreOfMass.z * m_vecCentreOfMass.z + turnMass;
    else
        com = *RotateVectorTo(&r, *m_matrix, *(CVector*)&m_vecCentreOfMass.x);
    if (m_physicalFlags & 0x20) {
        f.z = 0.0f;
        point.z = 0.0f;
    }
    r.x = point.x - com.x;
    r.y = point.y - com.y;
    r.z = point.z - com.z;
    com = VecDiv_553b(CrossProduct(r, f), turnMass);
    m_vecTurnSpeed.x += com.x;
    m_vecTurnSpeed.y += com.y;
    m_vecTurnSpeed.z += com.z;
}

// the speed of the body at point p (relative to the matrix position): move + push speeds plus
// (turn + turn push) x (p - centre of mass; the origin with flag 0x40)
// 0x553ca0 target: ?GetSpeedAtPoint@CPhysical@@QAEPAUCVector@@PAU2@U2@@Z
CVector* CPhysical::GetSpeedAtPoint(CVector* out, CVector p) {
    CVector com = CVector(0.0f, 0.0f, 0.0f);
    if (!(m_physicalFlags & 0x40))
        com = Multiply3x3(GetMatrixRef(), m_vecCentreOfMass);
    const CVector& speed = CrossProduct(m_vecTurnSpeed + m_vecFrictionTurnSpeed, p - com) + m_vecMoveSpeed;
    out->Sum(speed, m_vecFrictionMoveSpeed);
    return out;
}

// GetSpeedAtPoint: the by-value view of 0x553ca0 (Physical.h: the original declared it so; one function there). A
// definition of its own so that both declarations link without the original's code (the 64-bit port: there the
// two forms are not the same ABI); on x86 the ABI is the same (the result through a hidden pointer, returned),
// and the original's callers resolve to 0x553ca0 by address.
CVector CPhysical::GetSpeedAtPoint(CVector point) {
    CVector r;
    GetSpeedAtPoint(&r, point);
    return r;
}

// 0x553d70
void CPhysical::ApplyMoveSpeed() {
    if (!(m_physicalFlags & 8192) && !(m_physicalFlags & 32)) {
        m_matrix->pos.x = m_vecMoveSpeed.x * gTimeStep + m_matrix->pos.x;
        m_matrix->pos.y = m_vecMoveSpeed.y * gTimeStep + m_matrix->pos.y;
        m_matrix->pos.z = m_vecMoveSpeed.z * gTimeStep + m_matrix->pos.z;
        return;
    }
    m_vecMoveSpeed.z = 0.0f;
    m_vecMoveSpeed.y = 0.0f;
    m_vecMoveSpeed.x = 0.0f;
}
// rotates the matrix by the turn speed (+0x50) times the time step (zeroed with flag 0x2000),
// about the centre of mass (+0xa4) unless flags 0x60
// 0x553dd0
void CPhysical::ApplyTurnSpeed() {
    if (m_physicalFlags & 0x2000) {
        m_vecTurnSpeed.z = 0.0f;
        m_vecTurnSpeed.y = 0.0f;
        m_vecTurnSpeed.x = 0.0f;
        return;
    }
    // The parenthesised products and the explicit forms below are only to preserve the original
    // x87 operand order and hash-pool temp keys (the compiler sorts commutative operands by weight).
    CVector w = CVector((m_vecTurnSpeed.x * gTimeStep), (m_vecTurnSpeed.y * gTimeStep), gTimeStep * m_vecTurnSpeed.z);
    CVector r = CrossProduct(w, GetMatrixRef().right);
    GetMatrixRef().right.x += r.x;
    GetMatrixRef().right.y = r.y + GetMatrixRef().right.y;
    GetMatrixRef().right.z = GetMatrixRef().right.z + r.z;
    r = CrossProduct(w, GetMatrixRef().up);
    GetMatrixRef().up.x += r.x;
    GetMatrixRef().up.y += r.y;
    GetMatrixRef().up.z += r.z;
    r = CrossProduct(w, GetMatrixRef().at);
    GetMatrixRef().at.x += r.x;
    GetMatrixRef().at.y = r.y + GetMatrixRef().at.y;
    GetMatrixRef().at.z = r.z + GetMatrixRef().at.z;
    if (!(m_physicalFlags & 0x60)) {
        CVector com = CVector(-m_vecCentreOfMass.x, -m_vecCentreOfMass.y, -m_vecCentreOfMass.z);
        CVector rc, t2;
        r = (t2 = CrossProduct(w, *RotateVectorTo(&rc, *m_matrix, com)));
        GetMatrixRef().pos.x += r.x;
        GetMatrixRef().pos.y += r.y;
        GetMatrixRef().pos.z += r.z;
    }
}

// gravity: as a force at the (rotated) centre of mass (+0xa4) with flag 0x40, else straight on
// the move speed z
// 0x553f70
void CPhysical::ApplyGravity() {
    if (!(m_physicalFlags & 2) || (m_physicalFlags & 0x20))
        return;
    if (m_physicalFlags & 0x40) {
        CVector f = CVector(0.0f, 0.0f, (gTimeStep * -0.008f * m_mass));
        CVector p;
        RotateVectorTo(&p, *m_matrix, *(CVector*)&m_vecCentreOfMass.x);
        ApplyForce(f, p, true);
    } else if (m_flags & 1)
        m_vecMoveSpeed.z -= gTimeStep * 0.008f;
}

// a push impulse (into +0x5c) divided by the mass; none with flags 0x60, no z with flag 0x80
// 0x554020
void CPhysical::ApplyFrictionMoveForce(CVector f) {
    if (m_physicalFlags & 0x60)
        return;
    if (m_physicalFlags & 0x80)
        f.z = 0.0f;
    float inv = 1.0f / m_mass;
    f.x *= inv;
    f.y *= inv;
    f.z *= inv;
    m_vecFrictionMoveSpeed.x += f.x;
    m_vecFrictionMoveSpeed.y += f.y;
    m_vecFrictionMoveSpeed.z += f.z;
}

// the turn part of 0x554180 alone: push turn speed (+0x68) += (point - centre of mass) x f / turn
// mass (none with flag 0x10, origin centre and grown turn mass with 0x40, no z with 0x20)
// 0x554080
void CPhysical::ApplyFrictionTurnForce(CVector f, CVector point) {
    unsigned flags = m_physicalFlags;
    if (flags & 0x10)
        return;
    CVector com = CVector(0.0f, 0.0f, 0.0f);
    float turnMass = m_turnMass;
    CVector r;
    if (m_physicalFlags & 0x40)
        turnMass = m_mass * 0.5 * m_vecCentreOfMass.z * m_vecCentreOfMass.z + turnMass;
    else
        com = *RotateVectorTo(&r, *m_matrix, *(CVector*)&m_vecCentreOfMass.x);
    if (m_physicalFlags & 0x20) {
        f.z = 0.0f;
        point.z = 0.0f;
    }
    r.x = point.x - com.x;
    r.y = point.y - com.y;
    r.z = point.z - com.z;
    const CVector& c = CrossProduct(r, f);
    float inv = 1.0f / turnMass;
    CVector d = CVector(c.x * inv, c.y * inv, c.z * inv);
    m_vecFrictionTurnSpeed.x += d.x;
    m_vecFrictionTurnSpeed.y += d.y;
    m_vecFrictionTurnSpeed.z += d.z;
}

// like 0x553b20 (always with turn) but into the push speeds (+0x5c move, +0x68 turn)
// 0x554180
void CPhysical::ApplyFrictionForce(CVector f, CVector point) {
    CVector fm = f;
    if (m_physicalFlags & 0x80)
        fm.z = 0.0f;
    if (!(m_physicalFlags & 0x60)) {
        float inv = 1.0f / m_mass;
        fm.x *= (inv * 1); // sic: "* 1" only to match (it reorders the later adds; found by permute.py)
        fm.y *= inv;
        fm.z *= inv;
        CVector* ms = (CVector*)&m_vecFrictionMoveSpeed.x;
        ms->x += fm.x;
        ms->y += fm.y;
        ms->z += fm.z;
    }
    unsigned flags = m_physicalFlags;
    if (flags & 0x10)
        return;
    CVector com = CVector(0.0f, 0.0f, 0.0f);
    float turnMass = m_turnMass;
    CVector r;
    if (m_physicalFlags & 0x40)
        turnMass = m_mass * 0.5 * m_vecCentreOfMass.z * m_vecCentreOfMass.z + turnMass;
    else
        com = *RotateVectorTo(&r, *m_matrix, *(CVector*)&m_vecCentreOfMass.x);
    if (m_physicalFlags & 0x20) {
        f.z = 0.0f;
        point.z = 0.0f;
    }
    r.x = point.x - com.x;
    r.y = point.y - com.y;
    r.z = point.z - com.z;
    const CVector& c = CrossProduct(r, f);
    float inv = 1.0f / turnMass;
    CVector d = CVector(c.x * inv, c.y * inv, c.z * inv);
    m_vecFrictionTurnSpeed.x += d.x;
    m_vecFrictionTurnSpeed.y += d.y;
    m_vecFrictionTurnSpeed.z += d.z;
}

// the per-frame reset of 0x559670 without the physics step: flags cleared, the touched entity
// (+0xdc) dropped, the push speeds (+0x5c, +0x68) zeroed
// 0x5542f0
void CPhysical::SkipPhysics() {
    if (m_type != 3 && m_type != 2)
        m_physicalFlags &= ~0x100u;
    m_flags &= 0xffffef97;
    if ((m_typeStatus & 0xf8) == 0x10)
        return;
    m_physicalFlags &= 0xfffffdff;
    m_collisionImpulse = 0.0f;
    m_numCollidedEntities = 0;
    m_collisionPiece = 0;
    if (m_collisionEntity)
        m_collisionEntity->CleanUpOldReference((&m_collisionEntity));
    CVector zero = CVector(0.0f, 0.0f, 0.0f);
    *(CVector*)&m_vecFrictionTurnSpeed.x = zero;
    CVector zero2 = CVector(0.0f, 0.0f, 0.0f);
    m_collisionEntity = (CEntity*)(intptr_t)0;
    *(CVector*)&m_vecFrictionMoveSpeed.x = zero2;
}

// a collision with e: flag 0x200 and the time (+0x3c); vehicles hitting each other get +0x45c
// 15000 if unset; with flag 0x10000000, e joins the list of up to 6 collided entities (+0xbc)
// 0x5543a0
void CPhysical::AddCollidedEntity(CEntity* e) {
    m_physicalFlags |= 0x200;
    m_lastCollisionTime = gTimeMs;
    if (m_type == 2 && e->m_type == 2) {
        if (*(&((CVehicle*)this)->m_nAlarmState) == 0xffff)
            *(&((CVehicle*)this)->m_nAlarmState) = 15000;
        if (*(&((CVehicle*)e)->m_nAlarmState) == 0xffff)
            *(&((CVehicle*)e)->m_nAlarmState) = 15000;
    }
    if (!(bool)((m_physicalFlags >> 28) & 1))
        return;
    unsigned char n = m_numCollidedEntities;
    for (int i = 0; i < m_numCollidedEntities; i++)
        if (m_collidedEntities[i] == e)
            return;
    if (n < 6) {
        m_collidedEntities[n] = e;
        m_numCollidedEntities++;
    }
}

// whether e is on the collided-entity list (+0xbc, count +0xb9; kept only with flag 0x10000000)
// 0x554450
bool CPhysical::HasCollidedWith(CEntity* e) {
    if (!(bool)((m_physicalFlags >> 28) & 1)) // bool: shr/test as in the original
        return false;
    for (int i = 0; i < m_numCollidedEntities; i++)
        if (m_collidedEntities[i] == e)
            return true;
    return false;
}

// whether an object (entity type 4) is on the collided-entity list
// 0x5544a0
bool CPhysical::HasCollidedWithObject() {
    if (!(bool)((m_physicalFlags >> 28) & 1))
        return false;
    for (int i = 0; i < m_numCollidedEntities; i++)
        if (m_collidedEntities[i] && m_collidedEntities[i]->m_type == 4)
            return true;
    return false;
}

// 1 / (|(r - centre of mass) x dir|^2 / turn mass + 1 / mass): the mass felt at r along dir
// (__forceinline: the original has no function for it, every use is expanded in place, 0x5568e0)
static __forceinline float EffectiveMassAt(CPhysical* p, const CVector& r, CVector* dir, bool origin40 = false, bool roundSquares = false) {
    CVector tmp;
    CVector com = *Multiply3x3_MV(&tmp, p->m_matrix, (CVector*)&p->m_vecCentreOfMass.x);
    if (origin40 && (p->m_physicalFlags & 0x40))
        com.x = com.y = com.z = 0.0f;
    CVector rc = CVector(r.x - com.x, r.y - com.y, r.z - com.z);
    CVector c;
    c = CrossProduct(rc, *dir);
    if (roundSquares) {
        volatile float square = c.y * c.y + c.x * c.x + c.z * c.z;
        return 1.0f / (square / p->m_turnMass + 1.0f / p->m_mass);
    }
    return 1.0f / ((c.y * c.y + c.x * c.x + c.z * c.z) / p->m_turnMass + 1.0f / p->m_mass);
}

// 0x5544e0
bool CPhysical::ApplyStaticCollision(CEntity* other, CColPoint* colPoint, float* impulse) {
    CColPoint* cp = colPoint;
    if (m_physicalFlags & 0x10) {
        CVector* normal = &cp->normal;
        float velocity = DotProduct(*(CVector*)(&m_vecMoveSpeed.x), *normal);
        if (velocity < 0.0f) {
            float imp = *impulse = m_mass * -velocity;
            CVector force = CVector(normal->x * imp, normal->y * imp, imp * normal->z);
            ApplyMoveForce(force);
            AudioEngine.ReportCollision(this, other, cp->surfaceA, cp->surfaceB, cp, normal, *impulse / m_mass, 1.0f, false, false);
            return true;
        }
        return false;
    } else {
        CVector r;
        r.x = cp->point.x - m_matrix->pos.x;
        r.y = cp->point.y - m_matrix->pos.y;
        r.z = cp->point.z - m_matrix->pos.z;
        CVector* normal;
        CVector direction;
        float velocity;
        {
            CVector speed = GetSpeedAtPoint(r);
            normal = &cp->normal;
            direction = *normal;
            velocity = DotProduct(speed, direction);
        }
        if (velocity < 0.0f) {
            CVector com;
            Multiply3x3_MV(&com, m_matrix, (CVector*)&m_vecCentreOfMass.x);
            CVector t;
            float mass;
            {
                CVector dist;
                dist.x = r.x - com.x;
                dist.y = r.y - com.y;
                dist.z = r.z - com.z;
                CVector* c = (&(t = CrossProduct(dist, direction)));
                mass = c->y * c->y + c->x * c->x + c->z * c->z;
            }
            mass = 1.0f / (mass / m_turnMass + 1.0f / m_mass);
            float imp = *impulse = -((1.0f + m_elasticity) * velocity * mass);
            CVector force;
            force.x = direction.x * imp;
            force.y = direction.y * imp;
            force.z = direction.z * imp;
            if (m_type == 2 && direction.z < 0.7f)
                force.z = force.z * 0.3f;
            if (!(m_physicalFlags & 4))
                ApplyForce(force, r, !(m_type == 2 && gNoMoreCollisionTorque));
            AudioEngine.ReportCollision(this, other, cp->surfaceA, cp->surfaceB, cp, normal, *impulse / mass, 1.0f, false, false);
            return true;
        }
        return false;
    }
}

// The inline local keeps the clamped depth ahead of the scale in the x87 multiply.
static inline float SoftContactImpulse(const CColPoint& point, float mass) {
    float depth = gSoftContactMaximumDepth < point.field_28 ? gSoftContactMaximumDepth : point.field_28;
    return depth * gSoftContactDepthScale * mass * (double)0.008f * gTimeStep;
}

// 0x5547c0
bool CPhysical::ApplySoftCollision(CEntity* other, CColPoint* colPoint, float* impulse) {
    CColPoint* cp = colPoint;
    if (m_physicalFlags & 0x10)
        ApplyStaticCollision(other, colPoint, impulse); // sic: continue with soft contact too
    CVector r = cp->point - m_matrix->pos;
    CVector speed = GetSpeedAtPoint(r);
    CVector normal = cp->normal;
    float damping = gSoftContactDamping;
    if (m_type == 2 && ((CVehicle*)this)->m_nVehicleSubType == 1) {
        float upward = DotProduct(normal, m_matrix->at);
        if (upward < -0.9f)
            return false;
        if (upward < 0.0f) {
            normal -= upward * m_matrix->at;
            normal.Normalise();
        } else if (upward > 0.5f)
            damping = gSoftContactUpwardDamping;
    }
    float velocity = DotProduct(speed, normal);
    CVector com = Multiply3x3(GetMatrixRef(), m_vecCentreOfMass);
    if (m_physicalFlags & 0x40)
        com = CVector(0.0f, 0.0f, 0.0f);
    float mass = 1.0f / (1.0f / m_mass + CrossProduct(r - com, normal).MagnitudeSqr() / m_turnMass);
    if (m_type == 2 && ((CVehicle*)this)->m_nVehicleSubType == 0 && cp->field_21 >= 13 && cp->field_21 <= 16) {
        float imp = *impulse = cp->field_28 * gSoftContactDepthScale * mass * (double)0.008f * gTimeStep;
        if (velocity < 0.0f)
            *impulse = imp - velocity * gSoftContactWheelDamping * mass;
        float side = DotProduct(normal, m_matrix->right);
        side *= 0.9f;
        normal -= side * m_matrix->right;
    } else {
        float imp = *impulse = SoftContactImpulse(*cp, mass);
        if (velocity < 0.0f)
            *impulse = imp - velocity * damping * mass;
        else {
            *impulse = 0.0f;
        }
    }
    if (*impulse == 0.0f)
        return false;
    CVector force = normal * *impulse;
    ApplyForce(force, r, true);
    if (*impulse < 0.0f)
        *impulse *= -1.0;
    return true;
}

// 0x554ba0
bool CPhysical::ApplySpringForce(float strength, CVector* dir, CVector* point, float frac,
                                 float bias, float* force) {
    frac = 1.0f - frac;
    if (frac <= 0.0f) return true;
    float step = gTimeStep < 3.0f ? gTimeStep : 3.0f;
    double mass = m_mass * (double)0.008f;
    float impulse = (mass + mass) * strength * frac * step * bias;
    *force = impulse;
    impulse = -impulse;
    CVector spring = CVector(impulse * dir->x, dir->y * impulse, impulse * dir->z);
    ApplyForce(spring, *point, true);
    return true;
}

// a spring at point along dir (flipped to oppose normal): compression 1 - frac; force
// 2 * 0.008 * mass * strength * compression * min(step, 3) * bias (0.75 with flag 1) into *force
// 0x554c70
bool CPhysical::ApplySpringCollision(float strength, CVector* normal, CVector* point, float frac, float bias, CVector* dir, float* force) {
    // parentheses around the subtraction keep the original x87/optimizer key order
    float fCompression = (1.0f - frac);
    if (fCompression <= 0.0f)
        return true;
    float d = normal->y * dir->y + normal->x * dir->x + normal->z * dir->z;
    if (d > 0.0f) {
        dir->x *= -1.0;
        dir->y *= -1.0;
        dir->z *= -1.0;
    }
    float step = gTimeStep < 3.0f ? gTimeStep : 3.0f;
    double mass = m_mass * (double)0.008f;
    *force = (mass + mass) * strength * fCompression * step * bias;
    if (m_physicalFlags & 1)
        *force = *force * 0.75;
    float k = *force;
    CVector imp = CVector(k * dir->x, dir->y * k, k * dir->z);
    ApplyForce(imp, *point, true);
    return true;
}

// spring damping at point along normal: an impulse against the point's speed there (limited so
// it doesn't reverse it; at most |speedLimit| * 0x94004c)
// 0x554da0
bool CPhysical::ApplySpringDamping(float damping, float speedLimit, CVector* normal, CVector* point, CVector* springDir) {
    float d = springDir->y * normal->y + normal->x * springDir->x + springDir->z * normal->z;
    CVector r; // also the point's speed (the original's slot sharing)
    CVector* v = GetSpeedAtPoint(&r, *point);
    float vn = v->y * normal->y + normal->x * v->x + v->z * normal->z;
    float step = gTimeStep < 3.0f ? gTimeStep : 3.0f;
    float k = step * damping;
    if (m_physicalFlags & 1)
        k = k + k;
    if (k > gSpringDampingFactorLimit)
        k = gSpringDampingFactorLimit;
    else {
        float lo = -gSpringDampingFactorLimit;
        if (k < lo)
            k = lo;
    }
    float a = -d * k;
    if (a > 0.0f && a + vn > 0.0f) {
        if (vn < 0.0f)
            a = -vn;
        else
            a = 0.0f;
    } else if (a < 0.0f && a + vn < 0.0f) {
        if (vn > 0.0f)
            a = -vn;
        else
            a = 0.0f;
    }
    CVector com;
    Multiply3x3_MV(&com, m_matrix, (CVector*)&m_vecCentreOfMass.x);
    r.x = point->x - com.x;
    r.y = point->y - com.y;
    r.z = point->z - com.z;
    float sq = CrossProduct(r, *normal).MagnitudeSqr();
    float eff = 1.0f / (sq / m_turnMass + 1.0f / m_mass);
    a = eff * a;
    if (a > fabs(speedLimit) * gSpringDampingSpeedFraction) a = fabs(speedLimit) * gSpringDampingSpeedFraction;
    r.x = normal->x * a;
    r.y = a * normal->y;
    r.z = a * normal->z;
    ApplyForce(r, *point, true);
    return true;
}

// another spring damping at point along normal (against the point's speed plus dir . normal),
// limited by the turn mass felt at point; the second argument is unused
// 0x554ff0
bool CPhysical::ApplySpringDampingOld(float damping, float unused, CVector* normal, CVector* point, CVector* dir) {
    float d = dir->y * normal->y + normal->x * dir->x + dir->z * normal->z;
    CVector r; // the point's speed, then the force (the original's slot sharing)
    CVector* v = GetSpeedAtPoint(&r, *point);
    float vn = v->y * normal->y + normal->x * v->x + v->z * normal->z;
    d = (vn + d) * 0.5;
    float step = gTimeStep < 3.0f ? gTimeStep : 3.0f;
    float f = -damping * d * m_mass * step * (double)0.53f;
    if (m_physicalFlags & 1)
        f = f * 2.0;
    float sq = point->x * point->x + point->y * point->y + point->z * point->z;
    float ratio = m_turnMass / ((sq + 1.0) * 2.0 * m_mass);
    if (ratio > 1.0f)
        ratio = 1.0f;
    float g = f / (m_mass * vn) < 0.0f ? -(f / (m_mass * vn)) : f / (m_mass * vn);
    if (g > ratio)
        f = ratio * f / g;
    r.x = normal->x * f;
    r.y = f * normal->y;
    r.z = f * normal->z;
    ApplyForce(r, *point, true);
    return true;
}

// e taken out of the collided-entity list (+0xbc, count +0xb9), the later ones moved down
// 0x5551a0
void CPhysical::RemoveCollidedEntity(CEntity* e) {
    for (short i = 0; i < m_numCollidedEntities;) {
        if (m_collidedEntities[i] == e) {
            for (short j = i; j < m_numCollidedEntities - 1; j++)
                m_collidedEntities[j] = m_collidedEntities[j + 1];
            m_numCollidedEntities--;
        } else {
            i++;
        }
    }
}


// detaches the entity (+0xfc) with a push: a vehicle attached to a vehicle whose col models still
// touch ignores it for collisions (+0x128); the entity is taken out of and put back into the world,
// then gets the speed of what it was attached to plus strength along the attached matrix's up row
// turned by a and b (with push also a turn impulse); flag 4 entities stop (objects with an object
// mass under 99998 take it and lose flag 4)
// 0x555210
void CPhysical::DetachFromEntityWithPush(float a, float b, float strength, bool push) {
    CEntity* to = m_attachedTo;
    CMatrix rot;
    CMatrix m;
    if (m_type == 2 && to && to->m_type == 2) {
        CColModel* col = GetColModel();
        CColData* data = col->m_pColData;
        if (data) {
            int saved = (char)data->m_nNoOfLines;
            data->m_nNoOfLines = 0;
            if (!to->m_matrix) {
                to->AllocateMatrix();
                to->m_placement.UpdateMatrix(to->m_matrix);
            }
            CMatrix* m2 = to->m_matrix;
            CMatrix* m1 = m_matrix;

            if (ProcessColModels(m1, col, m2, to->GetColModel(), gSharedTempColPoints, 0, 0, 0))

                m_ignoredCollisionEntity = (CEntity*)((intptr_t)to);
            else if (((intptr_t)m_ignoredCollisionEntity) == (intptr_t)to)
                m_ignoredCollisionEntity = (CEntity*)(intptr_t)0;
            data->m_nNoOfLines = saved;
        } else if (((intptr_t)m_ignoredCollisionEntity) == (intptr_t)to)
            m_ignoredCollisionEntity = (CEntity*)(intptr_t)0;
    } else
        m_ignoredCollisionEntity = (CEntity*)((intptr_t)to);
    rot.ResetOrientation();
    rot.RotateZ(b);
    rot.RotateX(a);
    if (!to->m_matrix) {
        to->AllocateMatrix();
        to->m_placement.UpdateMatrix(to->m_matrix);
    }
    CMatrix* tm = to->m_matrix;
    m = *tm;
    m = m * rot;
    CVector v = m.up;
    v.x *= strength;
    v.y *= strength;
    v.z *= strength;
    WorldRemove(this);
    SetIsStatic(0);
    m_physicalFlags &= ~0x2000000u;
    WorldAdd(this);
    if (m_physicalFlags & 4) {
        if (m_type == 4 && ((CObject*)this)->m_objectData->mass < 99998.0f) {
            m_physicalFlags &= ~4u;
            m_mass = ((CObject*)this)->m_objectData->mass;
            m_turnMass = ((CObject*)this)->m_objectData->turnMass;
        } else {
            m_physicalFlags |= 8;
            CVector zero = CVector(0.0f, 0.0f, 0.0f);
            *(CVector*)(&m_vecTurnSpeed.x) = zero;
            *(CVector*)(&m_vecMoveSpeed.x) = zero;
            push = false;
        }
    }
    if (!(m_physicalFlags & 4)) {
        CPhysical* p = (CPhysical*)m_attachedTo;
        unsigned char type = p->m_type; // a local only for the code order (0x555210 matches with it)
        if (type > 1 && p->m_type < 5) {
            CVector* ms = (CVector*)(&m_vecMoveSpeed.x);
            *ms = *(CVector*)(&p->m_vecMoveSpeed.x);
            ms->x += v.x;
            ms->y += v.y;
            ms->z += v.z;
        }
    }
    if (push) {
        float hx = v.x * 0.5, hy = v.y * 0.5, hz = v.z * 0.5;
        CVector half = CVector(hx, hy, hz);
        ApplyTurnForce(v, half);
    }
    m_attachQuatW = 0.0f;
    m_attachedTo = (CEntity*)(intptr_t)0;
    m_attachQuatX = 0.0f;
    m_attachQuatY = 0.0f;
    m_attachQuatZ = 0.0f;
    CVector zero = CVector(0.0f, 0.0f, 0.0f);
    *(CVector*)m_attachOffset = zero;
}

// detaches the entity (+0xfc): not static, flag 0x2000000 cleared; with flag 4 it stops (flag 8,
// zero speeds), else a vehicle it was attached to hands over its speeds; the attachment cleared;
// objects get their elasticity back from their object data (+0x160)
// 0x5555a0
void CPhysical::DetachFromEntity() {
    SetIsStatic(0);
    m_physicalFlags &= ~0x2000000u;
    *(&m_restFrames) = 0;
    if (m_physicalFlags & 4) {
        m_physicalFlags |= 8;
        CVector zero = CVector(0.0f, 0.0f, 0.0f);
        *(CVector*)(&m_vecTurnSpeed.x) = zero;
        *(CVector*)(&m_vecMoveSpeed.x) = zero;
    } else {
        CPhysical* a = (CPhysical*)m_attachedTo;
        if (a->m_type == 2) {
            *(CVector*)(&m_vecMoveSpeed.x) = *(CVector*)(&a->m_vecMoveSpeed.x);
            *(CVector*)(&m_vecTurnSpeed.x) = *(CVector*)(&a->m_vecTurnSpeed.x);
        }
    }
    m_attachQuatW = 0.0f;
    m_ignoredCollisionEntity = (CEntity*)(intptr_t)0;
    m_attachQuatX = 0.0f;
    m_attachedTo = (CEntity*)(intptr_t)0;
    m_attachQuatY = 0.0f;
    m_attachQuatZ = 0.0f;
    CVector zero = CVector(0.0f, 0.0f, 0.0f);
    *(CVector*)m_attachOffset = zero;
    if (m_type == 4)
        m_elasticity = ((CObject*)this)->m_objectData->elasticity;
}

// the lighting from the collision (+0x12c) plus a third of the three time-cycle values; outside
// (not interior) blended by 0x940060 with the two colour sums / 765
// 0x5556a0
float CPhysical::GetLighting(bool interior) {
    float l = m_fContactSurfaceBrightness;
    double s = GetAmbientRed_BeforeBrightness();
    s += GetAmbientGreen_BeforeBrightness();
    float a = (float)((GetAmbientBlue_BeforeBrightness() + s) * 0.33333298563957214);
    l += a;
    if (!interior) {
        float c1 = (float)((gCurColours.m_fPostFx[1] + gCurColours.m_fPostFx[0] + gCurColours.m_fPostFx[2]) / 765.0);
        float o = (gPostFxLightBlend * c1 + (1.0f - gPostFxLightBlend)) * l;
        float c2 = (float)((gCurColours.m_fPostFx[5] + gCurColours.m_fPostFx[4] + gCurColours.m_fPostFx[6]) / 765.0);
        l = gPostFxLightBlend * c2 + o;
    }
    return l;
}

// 0x555750
float CPhysical::GetTotalLighting() {
    bool interior = false;
    if (m_areaCode) // area
        interior = true;
    else if (m_type == 3) {
        CPlayerPedData* pd = ((CPed*)this)->m_playerData;
        if (pd && (gCurrArea || pd->m_bForceInteriorLighting))
            interior = true;
    }
    float l = GetLighting(interior);
    float total = m_dynamicLighting + l;
    return total;
}

// whether a hit of the given type (0..0x36) affects the entity: false when the flag that covers
// the type's group (0x200000, bit 23, 0x80000, 0x40000, 0x100000) is set; for some groups
// *flag (cleared first) is set to 1
// 0x5557b0
bool CPhysical::CanPhysicalBeDamaged(int type, bool* flag) {
    if (flag)
        *flag = false;
    switch (type) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            if (m_physicalFlags & 0x200000)
                return false;
            break;
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1a:
        case 0x1b:
        case 0x1c:
        case 0x1d:
        case 0x1e:
        case 0x1f:
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x26:
        case 0x34:
            if (m_physicalFlags & 0x40000)
                return false;
            goto hit;
        case 0x25:
            if (m_physicalFlags & 0x80000)
                return false;
            break;
        case 0x10:
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x23:
        case 0x24:
        case 0x27:
        case 0x28:
        case 0x33:
            if ((bool)((m_physicalFlags >> 23) & 1))
                return false;
            goto hit;
        case 0x12:
            if ((bool)((m_physicalFlags >> 23) & 1))
                return false;
            if (m_physicalFlags & 0x80000)
                return false;
        hit:
            if (flag) {
                *flag = true;
                return true;
            }
            break;
        case 0x31:
        case 0x32:
        case 0x36:
            if (m_physicalFlags & 0x100000)
                return false;
            break;
    }
    return true;
}

// scalar deleting dtor (the vtable slot 0)
// 0x5558a0 target: ??_GCPhysical@@UAEPAXI@Z

// the square around the bounding sphere (col model radius +0x24)
// 0x555920
CRect* CPhysical::GetBoundRect(CRect* rect) {
    CVector c;
    GetBoundCentre(&c);
    float r = gModelInfos[m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
    rect->left = c.x - r;
    rect->top = c.y - r;
    rect->right = c.x + r;
    rect->bottom = c.y + r;
    return rect;
}

// onto the repeat-sector lists (16 x 16 of 50 units) the bound rect covers, one entry node each;
// with flag 0x100 the entity's own Add
// CWorld::GetRepeatSector: masking x and y apart (x + y * 16) gives the original's registers
static inline CRepeatSector& GetRepeatSector_5559(int x, int y) {
    x = x & 15;
    y = y & 15;
    return gRepeatSectors[x + y * 16];
}

// 0x555980
void CPhysical::Add() {
    if (m_flags & 0x100) {
        CEntity::Add();
        return;
    }
    CRect r;
    GetBoundRect(&r);
    int x0 = (int)floor((float)(r.left / 50.0 + 60.0));
    int y0 = (int)floor((float)(r.top / 50.0 + 60.0));
    int x1 = (int)floor((float)(r.right / 50.0 + 60.0));
    int y1 = (int)floor((float)(r.bottom / 50.0 + 60.0));
    for (int y = y0; y <= y1; y++) {
        for (int x = x0; x <= x1; x++) {
            CRepeatSector& rs = GetRepeatSector_5559(x, y);
            CPtrListDouble* list; // sic: unset for other entity types
            switch (m_type) {
            case 2:
                list = &rs.lists[0];
                break;
            case 3:
                list = &rs.lists[1];
                break;
            case 4:
                list = &rs.lists[2];
                break;
            }
            m_pCollisionList.InsertItem(list, this, &rs);
        }
    }
}

// air resistance on the move (+0x44) and turn (+0x50) speeds with the coefficient +0x98: above
// 0.1 (and not a vehicle) a plain decay, else by the speed (2.5x for some vehicles while 0x7608f0)
// 0x555b90
void CPhysical::ApplyAirResistance() {
    if (m_airResistance > 0.1f && m_type != 2) {
        float f = pow(m_airResistance, gTimeStep);
        CVector* ms = (CVector*)(&m_vecMoveSpeed.x);
        CVector* ts = (CVector*)(&m_vecTurnSpeed.x);
        ms->x *= f;
        ms->y *= f;
        ms->z *= f;
        ts->x *= f;
        ts->y *= f;
        ts->z *= f;
        return;
    }
    float s = sqrt(m_vecMoveSpeed.y * m_vecMoveSpeed.y + m_vecMoveSpeed.x * m_vecMoveSpeed.x + m_vecMoveSpeed.z * m_vecMoveSpeed.z);
    s *= m_airResistance;
    if (DoExtraAirResistanceForPlayer() && m_type == 2) {
        int t = ((CVehicle*)this)->m_nVehicleSubType;
        if (t == 0 || t == 9)
            s = CVehicle::m_fAirResistanceMult * s;
    }
    s = 1.0f - s;
    float f = pow(s, gTimeStep);
    m_vecMoveSpeed.x *= f;
    m_vecMoveSpeed.y *= f;
    m_vecMoveSpeed.z *= f;
#ifdef GTA_PORT
    // Port: the turn speed decay 0.99 was per frame, with no time step (docs/fps P3).
    float td = PortK() == 1.0f ? 0.99f : powf(0.99f, PortK());
    m_vecTurnSpeed.x *= td;
    m_vecTurnSpeed.y *= td;
    m_vecTurnSpeed.z *= td;
#else
    m_vecTurnSpeed.x *= 0.99f;
    m_vecTurnSpeed.y *= 0.99f;
    m_vecTurnSpeed.z *= 0.99f;
#endif
}

// a collision with other at cp (point +0, normal +0x10, surfaces +0x20 / +0x23) against a body
// that doesn't move: the impulse (elastic, or the slow-contact damping of objects / some
// vehicles) into impulse; its speed changes go to moveOut / turnOut (flags 0xe0: applied at once,
// flag 0x10: only a move impulse); the collision sound. False when already moving apart.
// 0x555cd0
bool CPhysical::ApplyBuildingCollision(CEntity* other, CColPoint* colPoint, float* impulse, CVector* moveOut, CVector* turnOut) {
    CColPoint* cp = colPoint;
    CEntity* att = m_attachedTo;
    if (att && att->m_type > 1 && att->m_type < 5 && att->m_type != 3) {
        float dummy = 0.0f;
        ((CPhysical*)att)->ApplySoftCollision(other, colPoint, &dummy); // receiver is the attachment (ecx = [esi+0xfc])
    }
    if (m_physicalFlags & 0x10) {
        CVector* normal = &cp->normal;
        float vn = DotProduct(*(CVector*)(&m_vecMoveSpeed.x), *normal);
        if (vn < 0.0f) {
            float imp = *impulse = -vn * m_mass;
            CVector f = CVector(normal->x * imp, normal->y * imp, imp * normal->z);
            ApplyMoveForce(f);
            AudioEngine.ReportCollision(this, other, cp->surfaceA, cp->surfaceB, cp, normal, *impulse / m_mass, 1.0f, false, false);
            return true;
        }
        return false;
    }
    float ry = cp->point.y - m_matrix->pos.y;
    float rz = cp->point.z - m_matrix->pos.z;
    float rx = cp->point.x - m_matrix->pos.x;
    CVector r = CVector(rx, ry, rz);
    CVector nn;
    float vn;
    {
        CVector speed = GetSpeedAtPoint(r);
        if ((m_physicalFlags & 0x4000000) && m_type == 2 && cp->surfaceA == 'A') {
            CVector tmp;
            // m_type == 2: a vehicle. Virtual call, vtable slot 49 (+0xc4) = AddMovingCollisionSpeed.
            CVector* w = ((CVehicle*)this)->AddMovingCollisionSpeed(&tmp, &r);
            speed.x += w->x;
            speed.y += w->y;
            speed.z += w->z;
        }
        nn = cp->normal;
        vn = nn.x * speed.x + nn.y * speed.y + speed.z * nn.z;
    }
    if (!(vn < 0.0f))
        return false;
    float mass;
    {
        CVector com;
        Multiply3x3_MV(&com, m_matrix, (CVector*)&m_vecCentreOfMass.x);
        if (m_physicalFlags & 0x40) {
            CVector zero = CVector(0.0f, 0.0f, 0.0f);
            com = zero;
        }
        CVector dist;
        dist.x = r.x - com.x;
        dist.y = r.y - com.y;
        dist.z = r.z - com.z;
        CVector t;
        CVector* c = (&(t = CrossProduct(dist, nn)));
        float sq = c->y * c->y + c->x * c->x + c->z * c->z;
        mass = 1.0f / (sq / m_turnMass + 1.0f / m_mass);
    }
    float limit = gTimeStep * 0.008f;
    short mode = 0;
    if (m_type == 4) {
        mode = 1;
        limit = limit * 1.3f;
    } else if (m_type == 2 && !(m_physicalFlags & 0x100)) {
        int vtype = ((CVehicle*)this)->m_nVehicleType;
        if (vtype == 9 && ((unsigned char)(m_typeStatus >> 3) == 4 || (unsigned char)(m_typeStatus >> 3) == 5)) {
            mode = 3;
            limit = limit * 1.7f;
        } else if (vtype == 5) {
            mode = 4;
            limit = limit * 1.5f;
        } else if (m_matrix->at.z < -0.3f) {
            mode = 2;
            limit = limit * 1.4f;
        }
    }
    float volume = 1.0f;
    if (mode == 1) {
        if (!(bool)((m_flags >> 3) & 1) && fabsf(m_vecMoveSpeed.x) < limit && fabsf(m_vecMoveSpeed.y) < limit && fabsf(m_vecMoveSpeed.z) < limit * 2.0f) {
            *impulse = vn * -0.98f * mass; // sic: overwritten by the elastic impulse below
            volume = 0.0f;
        }
    } else if (mode == 3 && fabsf(m_vecMoveSpeed.x) < limit && fabsf(m_vecMoveSpeed.y) < limit && fabsf(m_vecMoveSpeed.z) < limit * 2.0f || mode == 2 && fabsf(m_vecMoveSpeed.x) < limit && fabsf(m_vecMoveSpeed.y) < limit && fabsf(m_vecMoveSpeed.z) < limit * 2.0f || mode == 4 && fabsf(m_vecMoveSpeed.x) < limit && fabsf(m_vecMoveSpeed.y) < limit && fabsf(m_vecMoveSpeed.z) < limit * 2.0f) {
        *impulse = vn * -0.95f * mass;
        volume = 0.0f;
        goto applied;
    }
    {
        *impulse = -((1.0f + (m_type == 2 && ((CVehicle*)this)->m_nVehicleType == 5 && (cp->surfaceB == '+' || nn.z < 0.5f) ? m_elasticity * 2.0f : m_elasticity)) * vn * mass);
    }
applied:
    {
        float imp = *impulse;
        CVector force = CVector(imp * nn.x, nn.y * imp, imp * nn.z);
        if (!(m_physicalFlags & 0xe0)) {
            CVector dv;
            dv = (force / m_mass);
            if (m_type == 2) {
                if ((bool)((m_flags >> 12) & 1) && (((CVector*)(&m_vecMoveSpeed.x))->MagnitudeSqr() > 0.1f || other->m_type != 1 && !(((CPhysical*)other)->m_physicalFlags & 4))) {
                    *moveOut += dv;
                } else {
                    CVector s = CVector(dv.x * 1.2f, dv.y * 1.2f, 1.2f * dv.z);
                    *moveOut += s;
                }
                force.x = force.x * 0.8f;
                force.y = force.y * 0.8f;
                force.z = 0.8f * force.z;
            } else {
                *moveOut += dv;
            }
            CVector com;
            Multiply3x3_MV(&com, m_matrix, (CVector*)&m_vecCentreOfMass.x);
            CVector dist;
            dist.x = r.x - com.x;
            dist.y = r.y - com.y;
            dist.z = r.z - com.z;
            CVector t, dt;
            dt = ((t = CrossProduct(dist, force)) / m_turnMass);
            turnOut->x = turnOut->x + dt.x;
            turnOut->y = dt.y + turnOut->y;
            turnOut->z = turnOut->z + dt.z;
        } else
            ApplyForce(force, r, true);
    }
    AudioEngine.ReportCollision(this, other, cp->surfaceA, cp->surfaceB, cp, &cp->normal, *impulse / mass, volume, false, false);
    return true;
}

// friction at a collision point (cp: point +0, normal +0x10, surfaces +0x20 / +0x23) limited by
// maxImpulse: the tangential speed there is taken out (0x554180), with sparks for fast scrapes
// on hard surfaces; with flag 0x10 only the move push (+0x5c) is changed. False when nothing moved.
static inline CVector SubVectorsLocal(const CVector& a, const CVector& b) {
    CVector r = CVector(a.x - b.x, a.y - b.y, a.z - b.z);
    return r;
}
static inline CVector AddVectorsLocal(const CVector& a, const CVector& b) {
    CVector r = CVector(a.x + b.x, a.y + b.y, a.z + b.z);
    return r;
}
static inline CVector ScaleVectorByLocal(float f, const CVector& a) {
    CVector r = CVector(f * a.x, f * a.y, f * a.z);
    return r;
}
// 0x5563b0
bool CPhysical::ApplyFriction(float maxImpulse, CColPoint* colPoint) {
    if (m_physicalFlags & 4)
        return false;
    if (m_physicalFlags & 0x10) {
        CVector* n = &colPoint->normal;
        float vn = m_vecMoveSpeed.y * n->y + m_vecMoveSpeed.x * n->x + m_vecMoveSpeed.z * n->z;
        CVector t = SubVectorsLocal(*(CVector*)(&m_vecMoveSpeed.x), ScaleVectorByLocal(vn, *n));
        float speed = sqrt(t.x * t.x + t.y * t.y + t.z * t.z);
        if (speed > 0.0f) {
            float inv = 1.0f / speed;
            CVector dir = ScaleVectorByLocal(inv, t);
            float imp = -speed;
            maxImpulse = gTimeStep / m_mass * maxImpulse;
            float lim = -maxImpulse;
            if (imp < lim)
                imp = lim;
            CVector f = ScaleVectorByLocal(imp, dir);
            m_vecFrictionMoveSpeed.x = f.x + m_vecFrictionMoveSpeed.x;
            m_vecFrictionMoveSpeed.y = f.y + m_vecFrictionMoveSpeed.y;
            m_vecFrictionMoveSpeed.z += 0.0;
            return true;
        }
        return false;
    }
    CColPoint* cp = colPoint;
    CVector rel = SubVectorsLocal(cp->point, m_matrix->pos);
    CVector v;
    GetSpeedAtPoint(&v, rel);
    CVector* n = &cp->normal;
    float vn = n->y * v.y + n->x * v.x + n->z * v.z;
    CVector t = SubVectorsLocal(v, ScaleVectorByLocal(vn, *n));
    float speed = sqrt(t.x * t.x + t.y * t.y + t.z * t.z);
    if (speed > 0.0f) {
        float inv = 1.0f / speed;
        CVector dir = CVector(inv * t.x, inv * t.y, inv * t.z);
        CVector com;
        RotateVectorTo(&com, *m_matrix, *(CVector*)&m_vecCentreOfMass.x);
        CVector r = CVector(rel.x - com.x, rel.y - com.y, rel.z - com.z);
        CVector tmp;
        float msq = (tmp = CrossProduct(r, dir)).MagnitudeSqr();
        float eff = 1.0f / (msq / m_turnMass + 1.0f / m_mass);
        float imp = -speed * eff;
#ifdef GTA_PORT
        // Port: the rigid-body friction limit is an impulse per frame, with no time step (the 0x10 branch above has
        // one) (docs/fps P6): scaled to the frame.
        maxImpulse = -maxImpulse * PortK();
#else
        maxImpulse = -maxImpulse;
#endif
        if (imp < maxImpulse)
            imp = maxImpulse;
        ApplyFrictionForce(ScaleVectorByLocal(imp, dir), rel);
        if (0.1f < speed && gSurfaceInfos.GetFrictionEffect(cp->surfaceB) != CSurfaceEntry::FRICTION_NONE && (gSurfaceInfos.GetFrictionEffect(cp->surfaceA) == CSurfaceEntry::FRICTION_SPARKS || m_type == 2)) {
            if (m_type == 2 && ((CVehicle*)this)->m_nVehicleSubType == 10 && ((CVehicle*)this)->m_driver && fabs(DotProduct(*n, *(CVector*)m_matrix)) < 0.8666999936103821)
                return true;
            CVector vel = dir;
            float s = 0.25 * speed;
            CVector across = ScaleVectorByLocal(s, dir);
            CVector perp;
            perp = CrossProduct(*n, *((CVector*)(&m_vecMoveSpeed.x)));
            float size = speed * 12.5;
            CVector nv = ScaleVectorByLocal(0.1f, *n);
            vel.x = nv.x + vel.x;
            vel.y = nv.y + vel.y;
            vel.z = nv.z + vel.z;
            perp.Normalise();
            for (int i = 0; i < 8; i++) {
                float k = rand() / 32767.0;
                k = k * 0.4f - 0.2f;
                CVector p = ScaleVectorByLocal(k, perp);
                CVector pos = CVector(p.x + cp->point.x, p.y + cp->point.y, p.z + cp->point.z);
                gFx.AddSparks(&pos, &vel, size, 1, across, 0, 0.1f, 1.0f);
            }
        }
        return true;
    }
    return false;
}

// friction between this and the physical other at cp (point +0, normal +0x10), limited by
// adhesion: both tangential speeds move to their mass-weighted common speed. Bodies with flag 0x10
// only get a push move impulse (0x554020), the others a push at the point (0x554180, not with flag
// 4). False when nothing changed. (The original clamps the impulse of this twice and leaves other's
// unclamped when both have flag 0x10.)
// 0x5568e0
bool CPhysical::ApplyFrictionBetween(CEntity* otherE, float adhesion, CColPoint* colPoint) {
    CPhysical* o = (CPhysical*)otherE;
    unsigned simple = (m_physicalFlags >> 4) & 1;
    if (simple && (o->m_physicalFlags & 0x10)) {
        CVector* n = &colPoint->normal;
        CVector* ms = (CVector*)(&m_vecMoveSpeed.x);
        CVector* os = (CVector*)(&o->m_vecMoveSpeed.x);
        float va = ms->x * n->x + ms->y * n->y + ms->z * n->z;
        float vb = os->x * n->x + os->y * n->y + os->z * n->z;
        CVector ta = SubVectorsLocal(*ms, ScaleVectorByLocal(va, *n));
        CVector tb = SubVectorsLocal(*os, ScaleVectorByLocal(vb, *n));
        float sa = sqrt(ta.x * ta.x + ta.y * ta.y + ta.z * ta.z);
        float sb = sqrt(tb.x * tb.x + tb.y * tb.y + tb.z * tb.z);
        float inv = 1.0f / sa;
        CVector dir = ScaleVectorByLocal(inv, ta);
        float ma = m_mass, mb = o->m_mass;
        float vc = (sb * mb + ma * sa) / (mb + ma);
        if (sa - vc > 0.0) {
            float ia = (vc - sa) * ma;
            float ib = (vc - sb) * mb;
            adhesion = gTimeStep * adhesion;
            float lim = -adhesion;
            if (ia < lim)
                ia = lim;
            if (ia < lim) // sic: the same clamp twice
                ia = lim;
            ApplyFrictionMoveForce(ScaleVectorByLocal(ia, dir));
            o->ApplyFrictionMoveForce(ScaleVectorByLocal(ib, dir));
            return true;
        }
        return false;
    }
    if (simple) {
        CVector* p = (CVector*)colPoint;
        CVector* n = &colPoint->normal;
        if ((o->m_typeStatus & 7) == 2)
            return false;
        CVector rb = CVector(p->x - o->m_matrix->pos.x, p->y - o->m_matrix->pos.y, p->z - o->m_matrix->pos.z);
        CVector b;
        o->GetSpeedAtPoint(&b, rb);
        float va = m_vecMoveSpeed.z * n->z + n->y * m_vecMoveSpeed.y + m_vecMoveSpeed.x * n->x;
        float vb = b.z * n->z + b.x * n->x + b.y * n->y;
        CVector ta = CVector(m_vecMoveSpeed.x - va * n->x, m_vecMoveSpeed.y - n->y * va, m_vecMoveSpeed.z - va * n->z);
        CVector tb = CVector(b.x - vb * n->x, b.y - n->y * vb, b.z - vb * n->z);
        float sa = sqrtf(ta.x * ta.x + ta.y * ta.y + ta.z * ta.z);
        float sb = sqrtf(tb.x * tb.x + tb.y * tb.y + tb.z * tb.z);
        float inv = 1.0f / sa;
        CVector dir = CVector(inv * ta.x, inv * ta.y, inv * ta.z);
        float ma = m_mass;
        float mb = EffectiveMassAt(o, rb, &dir);
        float vc = (sb * mb + sa * ma) / (mb + ma);
        if (!(sa - vc > 0.0))
            return false;
        float ia = (vc - sa) * ma;
        float ib = (vc - sb) * mb;
        adhesion = gTimeStep * adhesion;
        if (ia < -adhesion)
            ia = -adhesion;
        if (adhesion < ib)
            ib = adhesion;
        CVector fa = CVector(dir.x * ia, dir.y * ia, dir.z * ia);
        CVector fb = CVector(ib * dir.x, dir.y * ib, dir.z * ib);
        ApplyFrictionMoveForce(fa);
        if (o->m_physicalFlags & 4)
            return true;
        o->ApplyFrictionForce(fb, rb);
        return true;
    }
    if (o->m_physicalFlags & 0x10) {
        CVector* p = (CVector*)colPoint;
        CVector* n = &colPoint->normal;
        if ((m_typeStatus & 7) == 2)
            return false;
        CVector ra = CVector(p->x - m_matrix->pos.x, p->y - m_matrix->pos.y, p->z - m_matrix->pos.z);
        CVector a;
        GetSpeedAtPoint(&a, ra);
        float va = a.z * n->z + a.y * n->y + a.x * n->x;
        float vb = n->z * o->m_vecMoveSpeed.z + o->m_vecMoveSpeed.y * n->y + o->m_vecMoveSpeed.x * n->x;
        CVector ta = CVector(a.x - va * n->x, a.y - n->y * va, a.z - va * n->z);
        CVector tb = CVector(o->m_vecMoveSpeed.x - vb * n->x, o->m_vecMoveSpeed.y - n->y * vb, o->m_vecMoveSpeed.z - vb * n->z);
        float sa = sqrtf(ta.x * ta.x + ta.y * ta.y + ta.z * ta.z);
        float sb = sqrtf(tb.x * tb.x + tb.y * tb.y + tb.z * tb.z);
        float inv = 1.0f / sa;
        CVector dir = CVector(inv * ta.x, ta.y * inv, inv * ta.z);
        float ma = EffectiveMassAt(this, ra, &dir);
        float mb = o->m_mass;
        float vc = (sb * mb + sa * ma) / (mb + ma);
        if (!(sa - vc > 0.0))
            return false;
        float ia = (vc - sa) * ma;
        float ib = (vc - sb) * mb;
        adhesion = gTimeStep * adhesion;
        if (ia < -adhesion)
            ia = -adhesion;
        if (adhesion < ib)
            ib = adhesion;
        CVector fa = CVector(dir.x * ia, dir.y * ia, dir.z * ia);
        CVector fb = CVector(ib * dir.x, dir.y * ib, dir.z * ib);
        if (!(m_physicalFlags & 4))
            ApplyFrictionForce(fa, ra);
        o->ApplyFrictionMoveForce(fb);
        return true;
    }
    CVector* p = (CVector*)colPoint;
    CVector* n = &colPoint->normal;
    CVector ra = CVector(p->x - m_matrix->pos.x, p->y - m_matrix->pos.y, p->z - m_matrix->pos.z);
    CVector rb = CVector(p->x - o->m_matrix->pos.x, p->y - o->m_matrix->pos.y, p->z - o->m_matrix->pos.z);
    CVector a, b;
    GetSpeedAtPoint(&a, ra);
    o->GetSpeedAtPoint(&b, rb);
    float va = a.z * n->z + a.x * n->x + a.y * n->y;
    float vb = b.z * n->z + b.x * n->x + b.y * n->y;
    if (fabsf(va) < gSlowSpeedFactorB * gSlowSpeedFactorA)
        adhesion = gSlowAdhesionFactor * adhesion;
    CVector ta = CVector(a.x - va * n->x, a.y - n->y * va, a.z - va * n->z);
    CVector tb = CVector(b.x - vb * n->x, b.y - n->y * vb, b.z - vb * n->z);
    float sa = sqrtf(ta.x * ta.x + ta.y * ta.y + ta.z * ta.z);
    float sb = sqrtf(tb.x * tb.x + tb.y * tb.y + tb.z * tb.z);
    float inv = 1.0f / sa;
    CVector dir = CVector(inv * ta.x, ta.y * inv, inv * ta.z);
    float ma = EffectiveMassAt(this, ra, &dir);
    float mb = EffectiveMassAt(o, rb, &dir);
    float vc = (sb * mb + sa * ma) / (mb + ma);
    if (!(sa - vc > 0.0))
        return false;
    float ia = (vc - sa) * ma;
    float ib = (vc - sb) * mb;
    if (ia < -adhesion)
        ia = -adhesion;
    if (adhesion < ib)
        ib = adhesion;
    CVector fa = CVector(dir.x * ia, dir.y * ia, dir.z * ia);
    CVector fb = CVector(ib * dir.x, dir.y * ib, dir.z * ib);
    if (!(m_physicalFlags & 4))
        ApplyFrictionForce(fa, ra);
    if (o->m_physicalFlags & 4)
        return true;
    o->ApplyFrictionForce(fb, rb);
    return true;
}

// the shift out of everything this overlaps in sector (x, y) (repeat-sector objects, peds,
// vehicles, then the world sector's buildings): the normals of the col points (skipping pieces
// 13..16) summed, capped to unit length and scaled by the deepest point; vehicles also get a
// little move speed. False when nothing was hit
static inline CVector ScaleVectorLocal(const CVector& v, float f) {
    CVector r = CVector(v.x * f, v.y * f, v.z * f);
    return r;
}
// 0x5575f0
bool CPhysical::ProcessShiftSector(int x, int y) {
    CVector shift = CVector(0.0f, 0.0f, 0.0f);
    float maxDepth = 0.0f;
    char skip = 0, skipCol = 0, b25 = 0, b1d = 0;
    float radius = gModelInfos[m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
    int pass = 4;
    unsigned hits = 0;
    CVector centre;
    GetBoundCentreNoReturn(&centre);
    int cx = x <= 0 ? 0 : x;
    cx = cx < 0x77 ? cx : 0x77;
    int cy = y <= 0 ? 0 : y;
    cy = cy < 0x77 ? cy : 0x77;
    CPtrNode** sector = &gSectors[cx + cy * 120].buildings.head;
    CPtrNodeDouble** rep = &gRepeatSectors[(y & 15) * 16 + (x & 15)].lists[0].first;
    CColPoint cps[32];
    void** list;
    do {
        switch (--pass) {
            case 0: list = (void**)sector; break;
            case 1: list = (void**)rep; break;
            case 2: list = (void**)&rep[1]; break;
            case 3: list = (void**)&rep[2]; break;
        }
        for (void** n = (void**)*list; n;) {
            CEntity* e = (CEntity*)n[0];
            n = (void**)n[1];
            CEntity* er = e;
            skipCol = 0;
            skip = 0;
            bool solid = (e->m_typeStatus & 7) == 1 || ((e->m_typeStatus & 7) == 4 && (((CPhysical*)er)->m_physicalFlags & 4)) || ((m_typeStatus & 7) == 3 && (e->m_typeStatus & 7) == 4 && ((e->m_flags & 4) || (e->m_flags & 0x40000)) && !(((CObject*)er)->m_objectFlags & 0x40));
            if (e == this || e->m_ScanCode == gScanCode || !e->m_flagBits.bit0 || ((bool)((m_flags >> 12) & 1) && !solid) || !e->IsPointInBoundSphere(&centre, radius))
                continue;
            if ((e->m_typeStatus & 7) == 1) {
                unsigned fl = m_physicalFlags;
                skipCol = 0;
                if ((fl & 4) && !((m_typeStatus & 7) == 2 && ((CVehicle*)this)->m_nVehicleSubType != 6))
                    skip = 1;
                else if (m_attachedTo && (m_attachedTo->m_typeStatus & 7) > 1 && (m_attachedTo->m_typeStatus & 7) < 5 && (((CPhysical*)m_attachedTo)->m_physicalFlags & 4))
                    skip = 1;
                else if (this->m_ignoredCollisionEntity == e)
                    skip = 1;
                else if ((char)fl < 0 && !(fl & 2))
                    skip = 1;
                else if ((fl & 0x1000000) && m_status != 0 && m_status != 8 && e->DoesNotCollideWithFlyers())
                    skip = 1;
            } else
                GetCollisionFlags(e, 1, &skip, &skipCol, &b1d, &b25);
            if ((m_typeStatus & 7) == 3)
                m_physicalFlags |= 0x1000;
            if (skipCol || skip)
                continue;
            e->m_ScanCode = gScanCode;
            int num = ProcessEntityCollision(e, (CColPoint*)cps);
            for (int i = 0; i < num; i++) {
                CVector& nrm = cps[i].normal;
                if (!(cps[i].field_28 > 0.0f) || (cps[i].field_24[0] >= 13 && cps[i].field_24[0] <= 16))
                    continue;
                hits++;
                if ((m_typeStatus & 7) == 2 && (e->m_typeStatus & 7) == 3 && nrm.z < 0.0f) {
                    CVector t = CVector(nrm.x, nrm.y, nrm.z * 0.0f);
                    shift.x = t.x + shift.x;
                    shift.y = t.y + shift.y;
                    shift.z = t.z + shift.z;
                } else {
                    if ((m_typeStatus & 7) == 3 && (e->m_typeStatus & 7) == 4 && (((CPhysical*)er)->m_physicalFlags & 0x20) && fabsf(nrm.z) > 0.1f)
                        continue;
                    shift.x = nrm.x + shift.x;
                    shift.y = nrm.y + shift.y;
                    shift.z = nrm.z + shift.z;
                }
                if (cps[i].field_28 > maxDepth)
                    maxDepth = cps[i].field_28;
            }
        }
        list++; // sic: dead (the pointer is reassigned at the top of the loop)
    } while (pass);
    if (hits > 0) {
        float len = sqrt(shift.x * shift.x + shift.y * shift.y + shift.z * shift.z);
        if (len > 1.0f) {
            float inv = 1.0f / len;
            shift.x *= inv;
            shift.y *= inv;
            shift.z *= inv;
        }
        CVector d;
        if (shift.z < -0.5f) {
            d = ScaleVectorLocal(ScaleVectorLocal(shift, maxDepth), gShiftDepthScaleUp);
        } else if ((m_typeStatus & 7) == 3) {
            float s = gShiftDepthScale * maxDepth;
            if (s < 0.005f)
                s = 0.005f;
            if (s > 0.3f)
                s = 0.3f;
            d = ScaleVectorLocal(shift, s);
        } else {
            d = ScaleVectorLocal(ScaleVectorLocal(shift, maxDepth), gShiftDepthScale);
        }
        CVector* p = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
        CVector np = AddVectorsLocal(d, *p);
        if (m_matrix) {
            m_matrix->pos.x = np.x;
            m_matrix->pos.y = np.y;
            m_matrix->pos.z = np.z;
        } else {
            CVector* pp = (CVector*)&m_placement;
            pp->x = np.x;
            pp->y = np.y;
            pp->z = np.z;
        }
        if ((m_typeStatus & 7) == 2 && 0.0f < gShiftSpeedLimit) {
            if (0.0f > shift.z)
                shift.z = 0.0f;
            CVector u = ScaleVectorLocal(ScaleVectorLocal(shift, 0.008), gTimeStep);
            m_vecMoveSpeed.x = u.x + m_vecMoveSpeed.x;
            m_vecMoveSpeed.y = u.y + m_vecMoveSpeed.y;
            m_vecMoveSpeed.z = m_vecMoveSpeed.z + u.z;
        }
        return true;
    }
    return false;
}

// collision points against another entity (its matrix made if missing); both remember the hit,
// and a building / fixed entity marks this one (0x1000)
// 0x557c30
int CPhysical::ProcessEntityCollision(CEntity* other, CColPoint* colPoints) {
    if (!other->m_matrix) {
        other->AllocateMatrix();
        other->m_placement.UpdateMatrix(other->m_matrix);
    }
    CMatrix* m2 = other->m_matrix;
    CColModel* col = gModelInfos[m_modelIndex]->m_pColModel;
    CMatrix* m1 = m_matrix;
    int n = ProcessColModels(m1, col, m2, other->GetColModel(), colPoints, 0, 0, false);
    if (n > 0) {
        AddCollidedEntity(other);
        if (other->m_type != 1)
            ((CPhysical*)other)->AddCollidedEntity(this);
        if (other->m_type == 1 || (other->m_flags & 4) || (other->m_flags & 0x40000))
            m_flags |= 0x1000;
    }
    return n;
}

// places the entity where it is attached (+0xfc at the offset +0x100, rotated by the quaternion
// +0x118 or else by the angles +0x10c); objects attached to vehicles are kept non static. Some
// vehicles (models 0x196, 0x212, others when tipped over or hit hard) drop it again (0x5555a0,
// a random push; vehicles on vehicles 0x555210). With flag 0x40 it is pulled there by forces and
// turned towards the attached entity's heading, else it gets that entity's speeds
// the collision impulse as a float return (the original reads it through a rounded temporary)
static inline float CollisionImpulseOf(CPhysical* p) { return p->m_collisionImpulse; }
// 0x557f10
void CPhysical::UpdateAttachedPosition() {
    CPhysical* to = (CPhysical*)m_attachedTo;
    if (!to)
        return;
    CMatrix newMat;
    CMatrix rot;
    if (!to->m_matrix) {
        to->AllocateMatrix();
        to->m_placement.UpdateMatrix(to->m_matrix);
    }
    CMatrix m(*to->m_matrix);
    to = (CPhysical*)m_attachedTo;
    if (to->m_type == 2 && ((CVehicle*)to)->m_nVehicleType == 9) {
        ((CBike*)to)->CalculateLeanMatrix();
        m = *(CMatrix*)((CBike*)to)->m_mLeanMatrixStorage;
    } else if (m_type == 4 && to->m_modelIndex == 0x212 && ((CAutomobile*)to)->m_aCarNodes[20])
        m.UpdateMatrix((CMatrix*)RwFrameGetLTM(((CAutomobile*)to)->m_aCarNodes[20]));
    if (m_attachQuatX == 0.0f && m_attachQuatY == 0.0f && m_attachQuatZ == 0.0f) {
        if (m_physicalFlags & 0x40)
            newMat = *m_matrix;
        else {
            rot.ResetOrientation();
            rot.RotateByVector((CVector*)&m_attachOffset[3]);
            newMat = m;
            newMat *= rot;
        }
        CVector tmp;
        CVector* p = Multiply3x3_MV(&tmp, &m, (CVector*)m_attachOffset);
        float px = p->x + m.pos.x;
        float py = p->y + m.pos.y;
        float pz = p->z + m.pos.z;
        newMat.pos.x = px;
        newMat.pos.y = py;
        newMat.pos.z = pz;
    } else {
        float s = 2.0 / (m_attachQuatX * m_attachQuatX + m_attachQuatY * m_attachQuatY + m_attachQuatZ * m_attachQuatZ + m_attachQuatW * m_attachQuatW);
        float x2 = m_attachQuatX * s, y2 = m_attachQuatY * s, z2 = s * m_attachQuatZ;
        float wx = x2 * m_attachQuatW, wy = y2 * m_attachQuatW, wz = z2 * m_attachQuatW;
        float xx = m_attachQuatX * x2, yy = m_attachQuatY * y2, zz = m_attachQuatZ * z2;
        float yz = z2 * m_attachQuatY, xz = m_attachQuatZ * x2, xy = y2 * m_attachQuatX;
        float rw[16]; // a RenderWare matrix: right, flags, up, -, at, -, pos, -
        rw[0] = 1.0f - (yy + zz);
        rw[1] = wz + xy;
        rw[2] = xz - wy;
        ((int*)rw)[3] = 3;
        rw[4] = xy - wz;
        rw[5] = 1.0f - (xx + zz);
        rw[6] = wx + yz;
        rw[8] = xz + wy;
        rw[9] = yz - wx;
        rw[10] = 1.0f - (yy + xx);
        rw[12] = 0.0f;
        rw[13] = 0.0f;
        rw[14] = 0.0f;
        newMat.UpdateMatrix((CMatrix*)rw);
        newMat = m * newMat;
        CVector p = m * *(CVector*)m_attachOffset;
        newMat.SetTranslateOnly(p.x, p.y, p.z);
    }
    SetMatrix(&newMat);
    if (m_type == 4) {
        if ((m_flags & 4) || (m_flags & 0x40000))
            SetIsStatic(0);
        m_physicalFlags |= 0x2000000;
        *(&m_restFrames) = 0;
    }
    to = (CPhysical*)m_attachedTo;
    if (to->m_type == 2 && (m_type == 4 || m_type == to->m_type)) {
        short mi = to->m_modelIndex;
        if (mi == 0x196 || mi == 0x212) {
            CAutomobile* car = (CAutomobile*)to; // pair: +0x86c and +0x86e
            if (mi == 0x196) {
                if (car->m_wMiscComponentAngle != 0 && car->m_wMiscComponentAngle != car->m_wMiscComponentAnglePrev)
                    goto drop;
                if (0.0f < CollisionImpulseOf(this) && m_collisionEntity && m_collisionEntity->m_type == 1)
                    goto drop;
            } else if (mi == 0x212) {
                if (car->m_wMiscComponentAngle == 0 && car->m_wMiscComponentAnglePrev != 0)
                    goto drop;
                if (CollisionImpulseOf(this) > m_mass * 0.1f && m_collisionEntity && m_collisionEntity->m_type == 1)
                    goto drop;
            }
            if (0.0f < CollisionImpulseOf(to) && to->m_matrix->at.z < 0.1f)
                goto drop;
            if (1.0f < CollisionImpulseOf(to) && to->m_matrix->up.z > 0.87f)
                goto drop;
            if (CollisionImpulseOf(to) > 500.0 && DotProduct(*(CVector*)(&to->m_vecLastCollisionImpactVelocity.x), to->m_matrix->at) < 0.7f && ((CVector*)(&to->m_vecMoveSpeed.x))->MagnitudeSqr() < 0.09f)
                goto drop;
            goto attached;
        drop:
            DetachFromEntity();
            if (!(m_physicalFlags & 4)) {
                float r = RandomFloat(-1.0f, 1.0f);
                CMatrix* tm = to->GetMatrix();
                CVector a = CVector(tm->right.x * r, tm->right.y * r, r * tm->right.z);
                tm = to->GetMatrix();
                CVector b = CVector(r * tm->up.x, tm->up.y * r, r * tm->up.z);
                CVector d = CVector(b.x + a.x, b.y + a.y, b.z + a.z);
                float k = m_mass * 0.01f;
                CVector f = CVector(d.x * k, d.y * k, k * d.z);
                ApplyMoveForce(f);
                if (car->m_wMiscComponentAngle > car->m_wMiscComponentAnglePrev) {
                    tm = to->GetMatrix();
                    float k2 = m_mass * 0.02f;
                    CVector g = CVector(k2 * tm->at.x, tm->at.y * k2, k2 * tm->at.z);
                    ApplyMoveForce(g);
                }
            }
            return;
        }
        if (m_type == 2) {
            if (fabs(to->GetMatrix()->right.z) > 0.707f || fabs(to->GetMatrix()->up.z) > 0.707f) {
                DetachFromEntityWithPush(0.0f, 0.0f, 1.0f, false);
                return;
            }
        }
    } else if (m_modelIndex == 0x16b && to->m_type == 4 && !(to->m_flags & 1)) {
        DetachFromEntity();
        m_flags |= 1;
        return;
    }
attached:
    if (m_physicalFlags & 0x40) {
        CVector* p = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
        float dx = p->x - ((float*)m_attachOffset)[3];
        float dy = p->y - ((float*)m_attachOffset)[4];
        float dz = p->z - ((float*)m_attachOffset)[5];
        CVector d = CVector(dx, dy, dz);
        *(CVector*)&m_attachOffset[3] = *(m_matrix ? &m_matrix->pos : (CVector*)&m_placement);
        float len2 = dx * dx + dy * dy + dz * dz;
        if (len2 > 4.0f) {
            float inv = 2.0 / sqrtf(len2);
            d.x = inv * dx;
            d.y = inv * dy;
            d.z = inv * dz;
        }
        float step = gTimeStep;
        if (1.0f > step)
            step = 1.0f;
        float inv = 1.0f / step;
        CVector v = CVector(inv * d.x, inv * d.y, inv * d.z);
        CVector dv = CVector(v.x - m_vecMoveSpeed.x, v.y - m_vecMoveSpeed.y, v.z - m_vecMoveSpeed.z);
        *(CVector*)(&m_vecMoveSpeed.x) = v;
        float k = -m_mass;
        CVector f = CVector(k * dv.x, k * dv.y, k * dv.z);
        CVector c = RotateVector(*m_matrix, *(CVector*)&m_vecCentreOfMass.x);
        ApplyForce(f, c, true);
        to = (CPhysical*)m_attachedTo;
        if (to->m_type == 2 || to->m_type == 4) {
            if ((to->m_flags & 1) && !(to->m_physicalFlags & 4)) {
                CVector* tp = to->m_matrix ? &to->m_matrix->pos : (CVector*)&to->m_placement;
                CVector* mp = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
                CVector r = CVector(c.x + mp->x - tp->x, mp->y + c.y - tp->y, mp->z + c.z - tp->z);
                CVector nf = CVector(-f.x, -f.y, -f.z);
                to->ApplyForce(nf, r, true);
            }
            to = (CPhysical*)m_attachedTo;
            float h1 = to->m_matrix ? atan2(-to->m_matrix->up.x, to->m_matrix->up.y) : to->m_placement.heading;
            float h0 = m_matrix ? atan2(-m_matrix->up.x, m_matrix->up.y) : m_placement.heading;
            float dh = h1 - h0;
            if (dh > PI)
                dh -= TWO_PI;
            else if (dh < -PI)
                dh += TWO_PI;
            if (dh > gHeightDiffLimit)
                dh = gHeightDiffLimit;
            else if (dh < -gHeightDiffLimit)
                dh = -gHeightDiffLimit;
            m_vecTurnSpeed.z += dh * m_mass * gHeightTurnScale;
        }
    } else {
        to = (CPhysical*)m_attachedTo;
        if (to->m_type == 2 || to->m_type == 4) {
            CVector* tp = to->m_matrix ? &to->m_matrix->pos : (CVector*)&to->m_placement;
            CVector* mp = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
            CVector r = CVector(mp->x - tp->x, mp->y - tp->y, mp->z - tp->z);
            CVector tmp;
            *(CVector*)(&m_vecMoveSpeed.x) = *to->GetSpeedAtPoint(&tmp, r);
            *(CVector*)(&m_vecTurnSpeed.x) = *(CVector*)(&((CPhysical*)m_attachedTo)->m_vecTurnSpeed.x);
        }
    }
}

// b put at the point offset in a's frame plus a's move speed over 0.9 of the time step, with a's
// matrix and move speed (out of the world and back in around it)
// 0x557ce0
void CPhysical::PlaceAttached(CPhysical* a, CPhysical* b, CVector offset) {
    CVector pos = *a->m_matrix * offset;
    float t = gTimeStep * (double)0.9f;
    CVector v = CVector(a->m_vecMoveSpeed.x * t, a->m_vecMoveSpeed.y * t, t * a->m_vecMoveSpeed.z);
    pos.x = (v.x * 1) + pos.x;
    pos.y += v.y;
    pos.z += v.z;
    WorldRemove(b);
    b->m_matrix->CMatrix::operator=(*a->m_matrix);
    if (b->m_matrix) {
        b->m_matrix->pos.x = pos.x;
        b->m_matrix->pos.y = pos.y;
        b->m_matrix->pos.z = pos.z;
    } else {
        b->m_placement.x = pos.x;
        b->m_placement.y = pos.y;
        b->m_placement.z = pos.z;
    }
    *(CVector*)(&b->m_vecMoveSpeed.x) = *(CVector*)(&a->m_vecMoveSpeed.x);
    if (b->m_rwObject) {
        RwMatrix* rw = &b->m_rwObject->parent->modelling;
        if (b->m_matrix)
            b->m_matrix->UpdateRwMatrix(rw);
        else
            b->m_placement.UpdateRwMatrix(rw);
    }
    b->UpdateRwFrame();
    WorldAdd(b);
}

// a hit against the ground or a wall: normal (x, y, z) at *point (or the bottom of the bounding
// sphere along the normal), with the given elasticity and (above 0) friction; the impulse returned
// 0x557df0
float CPhysical::ApplyStaticHit(CVector normal, float elasticity, float friction, CVector* point) {
    float impulse = 0.0f;
    float savedElasticity = m_elasticity;
    CColPoint cp;
    cp.normal = normal;
    if (point)
        cp.point = *point;
    else {
        CVector p = m_matrix ? m_matrix->pos : *(CVector*)&m_placement;
        float r = GetColModel()->m_boundSphere.m_radius;
        CVector d = CVector(normal.x * r, normal.y * r, r * normal.z);
        p.x -= d.x;
        p.y -= d.y;
        p.z -= d.z;
        cp.point = p;
    }
    m_elasticity = elasticity;
    if (ApplyStaticCollision(this, &cp, &impulse) && friction > 0.0f)
        ApplyFriction(friction, &cp);
    m_elasticity = savedElasticity;
    return impulse;
}

// moves by the speeds over the time step. A swinging object (flag 0x20, type 4, +0x158 the rest
// heading) stops at +-1.885 rad from it (turn speed * -0.2 on the bounce); flag 0x80 confines the
// entity to the box 0x9408b8.. (x, y; floor z 0x9408cc), bouncing off its walls.
// The bounded path follows the decompiler draft closely; its compares were not all re-checked.
// 0x558b70
void CPhysical::ApplySpeed() {
    float tx, ty, rem;
    float step = gTimeStep;
    unsigned f = m_physicalFlags;
    if (f & 0x80) {
        CMatrix* m = m_matrix;
        if (f & 2) {
            if (m_vecMoveSpeed.z * gTimeStep + m->pos.z < gSnookerTableBounds[5]) {
                m->pos.z = gSnookerTableBounds[5];
                {
                    CVector zero = CVector(0.0f, 0.0f, 0.0f);
                    *(CVector*)(&m_vecMoveSpeed.x) = zero;
                }
                {
                    CVector zero = CVector(0.0f, 0.0f, 0.0f);
                    *(CVector*)(&m_vecTurnSpeed.x) = zero;
                }
            }
        } else {
            tx = 1000.0f;
            ty = 1000.0f;
            if (m_vecMoveSpeed.x * gTimeStep + m->pos.x > gSnookerTableBounds[0] && m_vecMoveSpeed.x > 0.0f)
                tx = (gSnookerTableBounds[0] - m->pos.x) / m_vecMoveSpeed.x;
            else if (m_vecMoveSpeed.x * gTimeStep + m->pos.x < gSnookerTableBounds[3] && m_vecMoveSpeed.x < 0.0f)
                tx = (gSnookerTableBounds[3] - m->pos.x) / m_vecMoveSpeed.x;
            if (m_vecMoveSpeed.y * gTimeStep + m->pos.y > gSnookerTableBounds[1] && m_vecMoveSpeed.y > 0.0f)
                ty = (gSnookerTableBounds[1] - m->pos.y) / m_vecMoveSpeed.y;
            else if (m_vecMoveSpeed.y * gTimeStep + m->pos.y < gSnookerTableBounds[4] && m_vecMoveSpeed.y < 0.0f)
                ty = (gSnookerTableBounds[4] - m->pos.y) / m_vecMoveSpeed.y;
            bool wideY = true;
            if (gSnookerTableBounds[1] - gSnookerTableBounds[4] > gSnookerTableBounds[0] - gSnookerTableBounds[3])
                wideY = false;
            CVector n = CVector(0.0f, 0.0f, 0.0f);
            float impact = 0.0f;
            if (tx < ty && tx < 1000.0) {
                impact = fabs(m_vecMoveSpeed.x);
                n.x = m_vecMoveSpeed.x <= 0.0f ? 1.0f : -1.0f;
                SetTimeStep(tx);
                ApplyMoveSpeed();
                ApplyTurnSpeed();
                m = m_matrix;
                if (gSnookerTableBounds[1] - 0.06f < m->pos.y || m->pos.y < gSnookerTableBounds[4] + 0.06f || (!wideY && m->pos.y > (gSnookerTableBounds[4] + gSnookerTableBounds[1]) * 0.5f - 0.06f && m->pos.y < (gSnookerTableBounds[4] + gSnookerTableBounds[1]) * 0.5f + 0.06f)) {
                    m_physicalFlags |= 2;
                    float v = step * m_vecMoveSpeed.x;
                    if (v > 0.03f)
                        m_vecMoveSpeed.x = 0.03f / step;
                    else if (v < -0.03f)
                        m_vecMoveSpeed.x = -0.03f / step;
                } else
                    m_vecMoveSpeed.x *= -1.0f;
                rem = step - tx;
            } else {
                if (ty >= 1000.0)
                    goto common;
                impact = fabs(m_vecMoveSpeed.y);
                n.y = m_vecMoveSpeed.y <= 0.0f ? 1.0f : -1.0f;
                SetTimeStep(ty);
                ApplyMoveSpeed();
                ApplyTurnSpeed();
                m = m_matrix;
                if (gSnookerTableBounds[0] - 0.06f < m->pos.x || m->pos.x < gSnookerTableBounds[3] + 0.06f || (wideY && m->pos.x > (gSnookerTableBounds[3] + gSnookerTableBounds[0]) * 0.5f - 0.06f && m->pos.x < (gSnookerTableBounds[3] + gSnookerTableBounds[0]) * 0.5f + 0.06f)) {
                    m_physicalFlags |= 2;
                    float v = step * m_vecMoveSpeed.y;
                    if (v > 0.03f)
                        m_vecMoveSpeed.y = 0.03f / step;
                    else if (v < -0.03f)
                        m_vecMoveSpeed.y = -0.03f / step;
                } else
                    m_vecMoveSpeed.y *= -1.0f;
                rem = step - ty;
            }
            SetTimeStep(rem);
            if (impact > 0.0f) {
                float r = gModelInfos[m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
                CVector* p = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
                CColPoint cp;
                cp.point.x = p->x - r * n.x;
                cp.point.y = p->y - r * n.y;
                cp.point.z = p->z - (float)(r * 0.0);
                cp.normal = n;
                ApplyFriction(impact * 10.0f, &cp);
                if (m_type == 4) {
                    AudioEngine.ReportMissionAudioEventAtObject(0x3f8, this);
                    signed char& b = ((CObject*)this)->m_lastDamageType; // m_type == 4: an object
                    b = (b == -1) * 4 + 50;
                }
            }
        }
    } else if ((f & 0x20) && m_type == 4 && ((CObject*)this)->m_restHeading > -1000.0) {
        float rest = ((CObject*)this)->m_restHeading;
        float h = GetHeading();
        if (h > rest + PI)
            h -= 2 * PI;
        else if (h < rest - PI)
            h += 2 * PI;
        float t = -1000.0f;
        if (m_vecTurnSpeed.z > 0.0f && gTimeStep * m_vecTurnSpeed.z + h > gSwingLimit + rest)
            t = (gSwingLimit + rest - h) / m_vecTurnSpeed.z;
        else if (m_vecTurnSpeed.z < 0.0f && gTimeStep * m_vecTurnSpeed.z + h < rest - gSwingLimit)
            t = (rest - gSwingLimit - h) / m_vecTurnSpeed.z;
        if (-gTimeStep < t) {
            SetTimeStep(t);
            ApplyTurnSpeed();
            m_vecTurnSpeed.z = gSwingReboundFactor * m_vecTurnSpeed.z;
            SetTimeStep(step - t);
            m_physicalFlags |= 0x40000000;
        }
        ApplyMoveSpeed();
        ApplyTurnSpeed();
        SetTimeStep(step);
        if (((CObject*)this)->m_objectFlags & 0x4000) {
            float h2 = GetHeading();
            if (rest > h2 + PI)
                h2 += 2 * PI;
            else if (rest < h2 - PI)
                h2 -= 2 * PI;
            float d1 = h - rest, d2 = h2 - rest;
            if (fabs(d1) < 0.001f)
                d1 = 0.0f;
            if (fabs(d2) < 0.001f)
                d2 = 0.0f;
            if (d2 * d1 < 0.0)
                m_vecTurnSpeed.z = 0.0f;
        }
        return;
    }
common:
    if (!(m_physicalFlags & 0x2000) && !(m_physicalFlags & 0x20)) {
        m_matrix->pos.x = gTimeStep * m_vecMoveSpeed.x + m_matrix->pos.x;
        m_matrix->pos.y = m_vecMoveSpeed.y * gTimeStep + m_matrix->pos.y;
        m_matrix->pos.z = m_vecMoveSpeed.z * gTimeStep + m_matrix->pos.z;
    } else {
        m_vecMoveSpeed.z = 0.0f;
        m_vecMoveSpeed.y = 0.0f;
        m_vecMoveSpeed.x = 0.0f;
    }
    ApplyTurnSpeed();
    if (step <= 0.00001f)
        gTimeStep = 0.00001f;
    else
        gTimeStep = step;
}

// per-frame reset and the physics step: flags cleared, the touched entity (+0xdc) dropped,
// 0x559450, then gravity (0x553f70) and 0x555b90 unless sitting on something without flag 0x40
// with flag 0x80 friction against the ground under the centre (0x5563b0) and the z turn decayed;
// then the accumulated move / turn pushes (+0x5c, +0x68) applied and cleared; a still, upright
// vehicle of kind 9 in status 4 slows down by 0x9400c0
// 0x559450
void CPhysical::ApplyFrictionSpeeds() {
    if (m_physicalFlags & 0x80) {
        float r = gModelInfos[m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
        CVector d = CVector(0.0 * r, 0.0 * r, r);
        CVector* pos = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
        CColPoint cp;
        CVector p = CVector(pos->x - d.x, pos->y - d.y, pos->z - d.z);
        cp.point = p;
        CVector n = CVector(0.0f, 0.0f, 1.0f);
        cp.normal = n;
        ApplyFriction(gTimeStep * (double)0.001f, &cp);
        m_vecTurnSpeed.z *= pow(0.98f, gTimeStep);
    }
    m_vecMoveSpeed.x = m_vecMoveSpeed.x + m_vecFrictionMoveSpeed.x;
    m_vecMoveSpeed.y += m_vecFrictionMoveSpeed.y;
    m_vecMoveSpeed.z += m_vecFrictionMoveSpeed.z;
    m_vecTurnSpeed.x += m_vecFrictionTurnSpeed.x;
    m_vecTurnSpeed.y += m_vecFrictionTurnSpeed.y;
    m_vecTurnSpeed.z += m_vecFrictionTurnSpeed.z;
    CVector zero = CVector(0.0f, 0.0f, 0.0f);
    *(CVector*)&m_vecFrictionMoveSpeed.x = zero;
    CVector zero2 = CVector(0.0f, 0.0f, 0.0f);
    *(CVector*)&m_vecFrictionTurnSpeed.x = zero2;
    if (m_type == 2 && ((CVehicle*)this)->m_nVehicleType == 9 && !(m_physicalFlags & 0x80000000) && (m_typeStatus & 0xf8) == 0x20 && fabs(m_matrix->at.z) < 0.707f) {
        double a = gRollMoveSpeedLimit;
        if (a * a > ((CVector*)(&m_vecMoveSpeed.x))->MagnitudeSqr()) {
            double b = gRollTurnSpeedLimit;
            if (b * b > ((CVector*)(&m_vecTurnSpeed.x))->MagnitudeSqr()) {
                float f = pow(gRollDampingBase, gTimeStep);
                m_vecMoveSpeed.x *= f;
                m_vecMoveSpeed.y *= f;
                m_vecMoveSpeed.z *= f;
            }
        }
    }
}

// 0x5593d0
void CPhysical::UnapplySpeed() {
    CVector* ms = (CVector*)(&m_vecMoveSpeed.x);
    CVector* ts = (CVector*)(&m_vecTurnSpeed.x);
    ms->x *= -1.0;
    ms->y *= -1.0;
    ms->z *= -1.0;
    ts->x *= -1.0;
    ts->y *= -1.0;
    ts->z *= -1.0;
    ApplySpeed();
    ms->x *= -1.0;
    ms->y *= -1.0;
    ms->z *= -1.0;
    ts->x *= -1.0;
    ts->y *= -1.0;
    ts->z *= -1.0;
    m_flags &= ~0x20u;
}

// 0x559670
void CPhysical::ProcessControl() {
    if (m_type != 3)
        m_physicalFlags &= ~0x100u;
    m_flags &= 0xffffef97;
    if ((m_typeStatus & 0xf8) == 0x10)
        return;
    m_physicalFlags &= 0xbffffdff;
    m_collisionImpulse = 0.0f;
    m_numCollidedEntities = 0;
    m_collisionPiece = 0;
    if (m_collisionEntity)
        m_collisionEntity->CleanUpOldReference((&m_collisionEntity));
    m_collisionEntity = (CEntity*)(intptr_t)0;
    ApplyFrictionSpeeds();
    if (!m_attachedTo || (m_physicalFlags & 0x40)) {
        ApplyGravity();
        ApplyAirResistance();
    }
}

static inline int CurrentPlayerIndex() { return gPlayerIndex; }

// bumps the scan code (0x57c660 clears every entity's when it wraps)
static inline void NextScanCode() {
    if (gScanCode < 0xffff)
        gScanCode++;
    else {
        ClearScanCodes();
        gScanCode = 1;
    }
}

// col point layout used here: +0 point, +0x10 normal, +0x18 normal.z, +0x20 / +0x23 surfaces (A / B)
static inline CVector* ColPointNormal(CColPoint* cp) { return &cp->normal; }
static inline float DotWithColPointNormal(const CVector& v, CColPoint* cp) {
    return v.x * ColPointNormal(cp)->x + v.y * ColPointNormal(cp)->y + v.z * ColPointNormal(cp)->z;
}
static inline CVector ScaleColPointNormal(CColPoint* cp, float k) {
    CVector r = CVector(ColPointNormal(cp)->x * k, ColPointNormal(cp)->y * k, ColPointNormal(cp)->z * k);
    return r;
}
// the speed of e at the offset r (plus the vehicle slot-49 extra on surface 0x41)
// (__forceinline: the original has no function for it, every use is expanded in place)
static __forceinline CVector SpeedAtContact(CPhysical* e, CVector r, unsigned char surf) {
    CVector out, v;
    v = *e->GetSpeedAtPoint(&out, r);
    if ((e->m_physicalFlags & 0x4000000) && (e->m_typeStatus & 7) == 2 && surf == 0x41) {
        CVector* w = ((CVehicle*)e)->AddMovingCollisionSpeed(&out, &r);
        v.x += w->x;
        v.y += w->y;
        v.z += w->z;
    }
    return v;
}
// (__forceinline: the original has no function for it; its two sites share the stat call's tail)
static __forceinline void RecordHavocHit() {
    gPlayerInfos[CurrentPlayerIndex()].m_nHavocCaused += 2;
    IncrementStat(0x7d,(float)(rand() % 30 + 30));
}


// Matching-only: same as CVector::operator+= with reversed arguments and 15 dead frame slots;
// this gives 0x559700 the original's x87 operand order and symbol-key phase.
static inline CVector& AddSpeedK(const CVector& rhs, CVector& lhs) {
    int q0 = 0, q1 = 0, q2 = 0, q3 = 0, q4 = 0, q5 = 0, q6 = 0, q7 = 0, q8 = 0, q9 = 0, q10 = 0, q11 = 0, q12 = 0, q13 = 0, q14 = 0;
    lhs.x += rhs.x;
    lhs.y += rhs.y;
    lhs.z += rhs.z;
    return lhs;
}
// Matching-only: DotProduct with 24 dead frame slots to place the operand-order keys.
static inline float DotProductVB(const CVector& a, const CVector& b) {
    int h0 = 0, h1 = 0, h2 = 0, h3 = 0, h4 = 0, h5 = 0, h6 = 0, h7 = 0, h8 = 0, h9 = 0, h10 = 0, h11 = 0, h12 = 0, h13 = 0, h14 = 0, h15 = 0, h16 = 0, h17 = 0, h18 = 0, h19 = 0, h20 = 0, h21 = 0, h22 = 0, h23 = 0;
    return a.y * b.y + a.x * b.x + a.z * b.z;
}
// the collision response between this and other at colPoint; a / b get the two impulses
// 0x559700
bool CPhysical::ApplyCollision(CPhysical* pPhysical, CColPoint& colPoint, float& fImpulseMagnitudeA,
                               float& fImpulseMagnitudeB) {
    CVector vecOffsetA;
    CVector vecOffsetB;
    CVector vecSpeedA;
    CVector vecSpeedB;
    CVector vecForceA;
    CVector vecForceB;
    float Vb, Va;
    float Va2, Vb2;
    float Vcog;
    float E;
    float Mb, Ma;
    float TurnMassA, TurnMassB;
    float MassMultA;
    float MassMultB = 1.0f;
    bool bThisStandingOnPhysical = false;
    bool bPhysicalStandingOnThis = false;
    bool bPhysicalMovingInfiniteMass = false;
    // Matching-only frame-key padding for the operand-order phase.
    int pad0 = 0, pad1 = 0, pad2 = 0, pad3 = 0, pad4 = 0;

    if ((pPhysical->m_physicalFlags & 0x10) && !(m_physicalFlags & 0x20)) {
        MassMultA = 10.0f;
        if ((pPhysical->m_typeStatus & 7) == 3 && (CPhysical*)((CPed*)pPhysical)->m_standingOnEntity == this)
            bPhysicalStandingOnThis = true;
    } else {
        if (m_physicalFlags & 1)
            MassMultA = 2.0f;
        else
            MassMultA = 1.0f;
    }

    if (m_physicalFlags & 0x10) {
        if ((m_typeStatus & 7) == 3 && ((CPed*)this)->IsPlayer() && (pPhysical->m_typeStatus & 7) == 2 &&
            (pPhysical->m_status == 4 || pPhysical->m_status == 5 || (m_flags & 0x1000)))
            // Matching-only extra parentheses: restore the original's temporary-key phase.
            MassMultB = 1.0f / ((((pPhysical->m_mass - 2000.0f) < 0.0f ? 0.0f : ((pPhysical->m_mass - 2000.0f))) * 0.0002f + 1.0f));
        else if (!(pPhysical->m_physicalFlags & 0x20))
            MassMultB = 10.0f;

        if ((m_typeStatus & 7) == 3 && (CPhysical*)((CPed*)this)->m_standingOnEntity == pPhysical) {
            MassMultB = 10.0f;
            bThisStandingOnPhysical = true;
        }
    } else if ((m_typeStatus & 7) == 2 && ((CVehicle*)this)->m_pVehicleBeingTowed)
        MassMultB = (((CVehicle*)this)->m_pVehicleBeingTowed->m_mass + m_mass) / m_mass;
    else {
        if (pPhysical->m_physicalFlags & 1)
            MassMultB = 2.0f;
        else
            MassMultB = 1.0f;
    }

    if (((pPhysical->m_physicalFlags & 4) && !(pPhysical->m_physicalFlags & 8)) ||
        (pPhysical->m_attachedTo && !(pPhysical->m_physicalFlags & 0x40))) {
        bPhysicalMovingInfiniteMass = true;
        bThisStandingOnPhysical = false;
    }

    CVector vecCOMa = Multiply3x3_MV(*m_matrix, m_vecCentreOfMass);
    CVector vecCOMb = Multiply3x3_MV(*pPhysical->m_matrix, pPhysical->m_vecCentreOfMass);

    if (m_physicalFlags & 0x40)
        vecCOMa = CVector(0.0f, 0.0f, 0.0f);

    if (pPhysical->m_physicalFlags & 0x40)
        vecCOMb = CVector(0.0f, 0.0f, 0.0f);

    if (((m_typeStatus & 7) == 2 && (pPhysical->m_typeStatus & 7) == 4 && (((CObject*)pPhysical)->m_objectFlags & 0x100)) ||
        ((pPhysical->m_typeStatus & 7) == 2 && (m_typeStatus & 7) == 4 && (((CObject*)this)->m_objectFlags & 0x100)))
        colPoint.normal.z = 0.0f;

    if (((pPhysical->m_flags & 4) || (pPhysical->m_flags & 0x40000)) && !bPhysicalMovingInfiniteMass) {
        if (m_physicalFlags & 0x10) {
            float fSpeedAlongNormal = DotProduct(m_vecMoveSpeed, colPoint.normal);
            if (fSpeedAlongNormal < 0.0f) {
                if ((pPhysical->m_typeStatus & 7) != 4) {
                    // Early return first, as the original: keeps the scratch-register rotation aligned.
                    if (pPhysical->m_physicalFlags & 4)
                        return ApplyStaticCollision(pPhysical, &colPoint, &fImpulseMagnitudeA);
                    pPhysical->SetIsStatic(0);
                } else {
                    CObject* pObject = (CObject*)pPhysical;

                    fImpulseMagnitudeA = -fSpeedAlongNormal * m_mass;
                    fImpulseMagnitudeB = fImpulseMagnitudeA;

                    if (!(pPhysical->m_physicalFlags & 4) && pObject->m_objectData->uprootLimit < 9999.0f &&
                        fImpulseMagnitudeA > pObject->m_objectData->uprootLimit) {
                        if (IsGlassModel(pObject))
                            WindowRespondsToCollision(pObject, fImpulseMagnitudeA, m_vecMoveSpeed, colPoint.point, 0);
                        else if (!(pPhysical->m_physicalFlags & 4)) {
                            pPhysical->SetIsStatic(0);
                            gPlayerInfos[CurrentPlayerIndex()].m_nHavocCaused += 2;
                            IncrementStat(0x7d, (float)(rand() % 30 + 30));
                        }
                    } else
                        return ApplyStaticCollision(pPhysical, &colPoint, &fImpulseMagnitudeA);
                }
            }
        } else {
            vecOffsetA = colPoint.point - m_matrix->pos;
            {
                CVector t;
                vecSpeedA = *GetSpeedAtPoint(&t, vecOffsetA);
            }
            if ((m_physicalFlags & 0x4000000) && (m_typeStatus & 7) == 2 && colPoint.surfaceA == 0x41)
                {
                    CVector t;
                    AddSpeedK(*((CVehicle*)this)->AddMovingCollisionSpeed(&t, &vecOffsetA), vecSpeedA);
                }

            float fSpeedAlongNormal = DotProduct(vecSpeedA, colPoint.normal);

            if (fSpeedAlongNormal < 0.0f) {
                if ((pPhysical->m_typeStatus & 7) != 4) {
                    if (!(pPhysical->m_physicalFlags & 4)) {
                        pPhysical->SetIsStatic(0);
                        gPlayerInfos[CurrentPlayerIndex()].m_nHavocCaused += 2;
                        IncrementStat(0x7d, (float)(rand() % 30 + 30));
                    } else
                        return ApplyStaticCollision(pPhysical, &colPoint, &fImpulseMagnitudeA);
                } else {
                    CObject* pObject = (CObject*)pPhysical;

                    float fMass = 1.0f / (1.0f / m_mass + CrossProduct(vecOffsetA - vecCOMa, colPoint.normal).MagnitudeSqrCall() / m_turnMass);

                    if (GetHasHitWall())
                        fImpulseMagnitudeA = fSpeedAlongNormal * -1.0 * fMass;
                    else
                        fImpulseMagnitudeA = -((1.0f + m_elasticity) * fSpeedAlongNormal * fMass);
                    fImpulseMagnitudeB = fImpulseMagnitudeA;

                    float fSmashMult = 1.0f;
                    if ((m_typeStatus & 7) == 2 && ((CVehicle*)this)->m_nVehicleSubType == 9)
                        fSmashMult = 3.0f;

                    if (pObject->m_damageEffect && fSmashMult * fImpulseMagnitudeA > 20.0) {
                        pObject->ObjectDamage(fSmashMult * fImpulseMagnitudeA, &colPoint.point, &colPoint.normal, this, 0x37);
                        if (!(pObject->m_flags & 1)) {
                            if (!(m_physicalFlags & 4))
                                ApplyForce(colPoint.normal * fImpulseMagnitudeA / (2.0f * pObject->m_objectData->colDamageMultiplier), vecOffsetA, true);

                            AudioEngine.ReportCollision(this, pPhysical, colPoint.surfaceA, colPoint.surfaceB, &colPoint.point, &colPoint.normal,
                                                        fImpulseMagnitudeA / fMass * 2.0f * pObject->m_objectData->colDamageMultiplier,
                                                        1.0f, false, false);
                            return false;
                        }
                    }

                    if (!(pPhysical->m_physicalFlags & 4) && pObject->m_objectData->uprootLimit < 9999.0f &&
                        (fImpulseMagnitudeA > pObject->m_objectData->uprootLimit || (GetIsStuck() && GetHasHitWall()))) {
                        if (IsGlassModel(pObject))
                            WindowRespondsToCollision(pObject, fImpulseMagnitudeA, m_vecMoveSpeed, colPoint.point, 0);
                        else
                            pPhysical->SetIsStatic(0);

                        if (pObject->m_modelIndex == MI_FIRE_HYDRANT && !(pObject->m_objectFlags & 0x40)) {
                            gFx.TriggerWaterHydrant(pObject->m_matrix ? &pObject->m_matrix->pos : (CVector*)&pObject->m_placement);
                            pObject->m_objectFlags |= 0x40;
                        } else if ((pObject->m_modelIndex == MI_PARKINGMETER || pObject->m_modelIndex == MI_PARKINGMETER2) &&
                                   !(pObject->m_objectFlags & 0x40)) {
                            int rr = rand();
                            CVector* op = pObject->m_matrix ? &pObject->m_matrix->pos : (CVector*)&pObject->m_placement;
                            CPickups::CreateSomeMoney(*op, rr % 100);
                            pObject->m_objectFlags |= 0x40;
                        } else if ((pObject->m_typeStatus & 7) == 4 && !pObject->m_objectData->causesExplosion)
                            pObject->m_objectFlags |= 0x40;

                        if (!(m_physicalFlags & 4) && pObject->m_objectData->uprootLimit > 200.0f)
                            ApplyForce(gObjectHitForceScale * colPoint.normal * fImpulseMagnitudeA, vecOffsetA, true);
                    } else {
                        if (IsGlassModel(pObject))
                            WindowRespondsToSoftCollision(pObject, fImpulseMagnitudeA);

                        return ApplyStaticCollision(pPhysical, &colPoint, &fImpulseMagnitudeA);
                    }
                }
            }
        }

        if ((pPhysical->m_flags & 4) || (pPhysical->m_flags & 0x40000))
            return false;

        if (!(pPhysical->m_physicalFlags & 4))
            pPhysical->AddToMovingList();
    }

    if (((m_physicalFlags >> 4) & 1) && (pPhysical->m_physicalFlags & 0x10)) {
        Va = DotProduct(m_vecMoveSpeed, colPoint.normal);
        Vb = DotProduct(pPhysical->m_vecMoveSpeed, colPoint.normal);

        Ma = m_mass;
        Mb = pPhysical->m_mass;

        bool bForceSecondPedResponse = false;

        if ((m_physicalFlags & 4) || (m_physicalFlags & 0x2000)) {
            Vcog = Va;
            bForceSecondPedResponse = true;
        } else if ((pPhysical->m_physicalFlags & 4) || (pPhysical->m_physicalFlags & 0x2000))
            Vcog = Vb;
        else if (((CPed*)this)->m_nThirdPedFlags & 0x80000000) {
            Vcog = (gVcogMassFactor * Ma * Va + Mb * Vb) / (gVcogMassFactor * Ma + Mb);
            bForceSecondPedResponse = true;
        } else
            Vcog = Vb < 0.0f ? Vb : 0.0f;

        if (Va - Vcog < 0.0f) {
            E = (m_elasticity + pPhysical->m_elasticity) * 0.5f;

            if (GetHasHitWall())
                Va2 = Vcog;
            else
                Va2 = Vcog - E * (Va - Vcog);

            fImpulseMagnitudeA = (Va2 - Va) * Ma;

            vecSpeedA = colPoint.normal * fImpulseMagnitudeA;
            if (!(m_physicalFlags & 4) && !(m_physicalFlags & 0x2000)) {
                ApplyMoveForce(vecSpeedA);

                AudioEngine.ReportCollision(this, pPhysical, colPoint.surfaceA, colPoint.surfaceB, &colPoint.point, &colPoint.normal, fImpulseMagnitudeA / Ma,
                                            1.0f, false, false);
            }

            if (bForceSecondPedResponse) {
                if (pPhysical->GetHasHitWall())
                    Vb2 = Vcog;
                else
                    Vb2 = Vcog - E * (Vb - Vcog);

                fImpulseMagnitudeB = -(Vb2 - Vb) * Mb;

                vecSpeedB = colPoint.normal * -fImpulseMagnitudeB;
                if (!(pPhysical->m_physicalFlags & 4) && !(pPhysical->m_physicalFlags & 0x2000)) {
                    if (pPhysical->GetIsInSafePosition())
                        pPhysical->UnapplySpeed();

                    pPhysical->ApplyMoveForce(vecSpeedB);

                    AudioEngine.ReportCollision(pPhysical, this, colPoint.surfaceB, colPoint.surfaceA, &colPoint.point, &colPoint.normal, fImpulseMagnitudeB / Mb,
                                                1.0f, false, false);
                }
            }
            return true;
        }
        return false;
    } else if ((m_physicalFlags >> 4) & 1) {
        vecOffsetB = colPoint.point - pPhysical->m_matrix->pos;
        {
            CVector t;
            vecSpeedB = *pPhysical->GetSpeedAtPoint(&t, vecOffsetB);
        }
        if ((pPhysical->m_physicalFlags & 0x4000000) && (pPhysical->m_typeStatus & 7) == 2 && colPoint.surfaceB == 0x41)
            {
                CVector t;
                AddSpeedK(*((CVehicle*)pPhysical)->AddMovingCollisionSpeed(&t, &vecOffsetB), vecSpeedB);
            }

        Va = DotProduct(m_vecMoveSpeed, colPoint.normal);
        Vb = DotProductVB(vecSpeedB, colPoint.normal);

        Ma = MassMultA * m_mass;
        if (pPhysical->m_physicalFlags & 0x20)
            Mb = 1.0f / (CrossProduct(vecOffsetB - vecCOMb, colPoint.normal).MagnitudeSqr() / (MassMultB * pPhysical->m_turnMass));
        else
            Mb = 1.0f / (1.0f / (MassMultB * pPhysical->m_mass) +
                         CrossProduct(vecOffsetB - vecCOMb, colPoint.normal).MagnitudeSqr() / (MassMultB * pPhysical->m_turnMass));

        if (bPhysicalMovingInfiniteMass)
            Vcog = Vb;
        else
            Vcog = (Ma * Va + Mb * Vb) / (Ma + Mb);

        if (Va - Vcog < 0.0f) {
            E = (m_elasticity + pPhysical->m_elasticity) * 0.5f;

            if (GetHasHitWall())
                Va2 = Vcog;
            else
                Va2 = Vcog - E * (Va - Vcog);

            if (pPhysical->GetHasHitWall())
                Vb2 = Vcog;
            else
                Vb2 = Vcog - E * (Vb - Vcog);

            fImpulseMagnitudeA = (Va2 - Va) * Ma;
            fImpulseMagnitudeB = -(Vb2 - Vb) * Mb;

            vecForceA = colPoint.normal * (fImpulseMagnitudeA / MassMultA);
            vecForceB = colPoint.normal * -(fImpulseMagnitudeB / MassMultB);

            if (!(m_physicalFlags & 4)) {
                if (vecForceA.z < 0.0f)
                    vecForceA.z = 0.0f;

                if (bThisStandingOnPhysical) {
                    vecForceA.x *= 2.0f;
                    vecForceA.y *= 2.0f;
                }

                ApplyMoveForce(vecForceA);
            }

            if (!(pPhysical->m_physicalFlags & 4) && !bThisStandingOnPhysical) {
                if (pPhysical->GetIsInSafePosition())
                    pPhysical->UnapplySpeed();

                pPhysical->ApplyForce(vecForceB, vecOffsetB, true);
            }

            AudioEngine.ReportCollision(this, pPhysical, colPoint.surfaceA, colPoint.surfaceB, &colPoint.point, &colPoint.normal, fImpulseMagnitudeA / Ma, 1.0f,
                                        false, false);
            AudioEngine.ReportCollision(pPhysical, this, colPoint.surfaceB, colPoint.surfaceA, &colPoint.point, &colPoint.normal, fImpulseMagnitudeB / Mb, 1.0f,
                                        false, false);
            return true;
        }
        return false;
    } else if (pPhysical->m_physicalFlags & 0x10) {
        vecOffsetA = colPoint.point - m_matrix->pos;
        {
            CVector t;
            vecSpeedA = *GetSpeedAtPoint(&t, vecOffsetA);
        }
        if ((m_physicalFlags & 0x4000000) && (m_typeStatus & 7) == 2 && colPoint.surfaceA == 0x41)
            {
                CVector t;
                AddSpeedK(*((CVehicle*)this)->AddMovingCollisionSpeed(&t, &vecOffsetA), vecSpeedA);
            }

        Va = DotProduct(vecSpeedA, colPoint.normal);
        Vb = DotProduct(pPhysical->m_vecMoveSpeed, colPoint.normal);

        if (m_physicalFlags & 0x20)
            Ma = 1.0f / (CrossProduct(vecOffsetA - vecCOMa, colPoint.normal).MagnitudeSqr() / (MassMultA * m_turnMass));
        else
            Ma = 1.0f / (1.0f / (MassMultA * m_mass) +
                         CrossProduct(vecOffsetA - vecCOMa, colPoint.normal).MagnitudeSqr() / (MassMultA * m_turnMass));
        Mb = MassMultB * pPhysical->m_mass;

        Vcog = (Ma * Va + Mb * Vb) / (Ma + Mb);

        if (Va - Vcog < 0.0f) {
            E = (m_elasticity + pPhysical->m_elasticity) * 0.5f;

            if (GetHasHitWall())
                Va2 = Vcog;
            else
                Va2 = Vcog - E * (Va - Vcog);

            if (pPhysical->GetHasHitWall())
                Vb2 = Vcog;
            else
                Vb2 = Vcog - E * (Vb - Vcog);

            fImpulseMagnitudeA = (Va2 - Va) * Ma;
            fImpulseMagnitudeB = -(Vb2 - Vb) * Mb;

            vecForceA = colPoint.normal * (fImpulseMagnitudeA / MassMultA);
            vecForceB = colPoint.normal * (-fImpulseMagnitudeB / MassMultB);

            if (!(m_physicalFlags & 4) && !bPhysicalStandingOnThis) {
                if (vecForceA.z < 0.0f)
                    vecForceA.z = 0.0f;
                ApplyForce(vecForceA, vecOffsetA, true);
            }

            if (!(pPhysical->m_physicalFlags & 4)) {
                if (vecForceB.z < 0.0f) {
                    vecForceB.z = 0.0f;
                    if (fabs(Va) < 0.01)
                        vecForceB *= 0.5f;
                }

                if (bPhysicalStandingOnThis) {
                    vecForceB.x *= 2.0f;
                    vecForceB.y *= 2.0f;
                }

                if (pPhysical->GetIsInSafePosition())
                    pPhysical->UnapplySpeed();

                pPhysical->ApplyMoveForce(vecForceB);
            }

            AudioEngine.ReportCollision(this, pPhysical, colPoint.surfaceA, colPoint.surfaceB, &colPoint.point, &colPoint.normal, fImpulseMagnitudeA / Ma, 1.0f,
                                        false, false);
            AudioEngine.ReportCollision(pPhysical, this, colPoint.surfaceB, colPoint.surfaceA, &colPoint.point, &colPoint.normal, fImpulseMagnitudeB / Mb, 1.0f,
                                        false, false);
            return true;
        }
        return false;
    } else {
        vecOffsetA = colPoint.point - m_matrix->pos;
        vecOffsetB = colPoint.point - pPhysical->m_matrix->pos;

        {

            CVector t;

            vecSpeedA = *GetSpeedAtPoint(&t, vecOffsetA);

        }
        if ((m_physicalFlags & 0x4000000) && (m_typeStatus & 7) == 2 && colPoint.surfaceA == 0x41)
            {
                CVector t;
                AddSpeedK(*((CVehicle*)this)->AddMovingCollisionSpeed(&t, &vecOffsetA), vecSpeedA);
            }

        {

            CVector t;

            vecSpeedB = *pPhysical->GetSpeedAtPoint(&t, vecOffsetB);

        }
        if ((pPhysical->m_physicalFlags & 0x4000000) && (pPhysical->m_typeStatus & 7) == 2 && colPoint.surfaceB == 0x41)
            {
                CVector t;
                AddSpeedK(*((CVehicle*)pPhysical)->AddMovingCollisionSpeed(&t, &vecOffsetB), vecSpeedB);
            }

        Va = DotProduct(vecSpeedA, colPoint.normal);
        Vb = DotProductVB(vecSpeedB, colPoint.normal);

        if (m_physicalFlags & 0x20)
            Ma = 1.0f / (CrossProduct(vecOffsetA - vecCOMa, colPoint.normal).MagnitudeSqr() / (MassMultA * m_turnMass));
        else
            Ma = 1.0f / (1.0f / (MassMultA * m_mass) +
                         CrossProduct(vecOffsetA - vecCOMa, colPoint.normal).MagnitudeSqr() / (MassMultA * m_turnMass));

        if (pPhysical->m_physicalFlags & 0x20)
            Mb = 1.0f / (CrossProduct(vecOffsetB - vecCOMb, colPoint.normal).MagnitudeSqr() / (MassMultB * pPhysical->m_turnMass));
        else
            Mb = 1.0f / (1.0f / (MassMultB * pPhysical->m_mass) +
                         CrossProduct(vecOffsetB - vecCOMb, colPoint.normal).MagnitudeSqr() / (MassMultB * pPhysical->m_turnMass));

        Vcog = (Ma * Va + Mb * Vb) / (Ma + Mb);

        if (Va - Vcog < 0.0f) {
            E = (m_elasticity + pPhysical->m_elasticity) * 0.5f;

            if (GetHasHitWall())
                Va2 = Vcog;
            else
                Va2 = Vcog - E * (Va - Vcog);

            if (pPhysical->GetHasHitWall())
                Vb2 = Vcog;
            else
                Vb2 = Vcog - E * (Vb - Vcog);

            fImpulseMagnitudeA = (Va2 - Va) * Ma;
            fImpulseMagnitudeB = -(Vb2 - Vb) * Mb;

            vecForceA = colPoint.normal * (fImpulseMagnitudeA / MassMultA);
            vecForceB = colPoint.normal * (-fImpulseMagnitudeB / MassMultB);

            if ((m_typeStatus & 7) == 2 && !GetHasHitWall() && !(m_physicalFlags & 4)) {
                if (colPoint.normal.z < 0.7f)
                    vecForceA.z *= 0.3f;

                if (m_status == 0)
                    vecOffsetA *= 0.8f;

                if (gNoMoreCollisionTorque)
                    ApplyFrictionForce(-0.3f * vecForceA, vecOffsetA);
            }

            if ((pPhysical->m_typeStatus & 7) == 2 && !pPhysical->GetHasHitWall() && !(pPhysical->m_physicalFlags & 4)) {
                if (colPoint.normal.z * -1.0f < 0.7f)
                    vecForceB.z *= 0.3f;

                if (pPhysical->m_status == 0)
                    vecOffsetB *= 0.8f;

                if (gNoMoreCollisionTorque)
                    pPhysical->ApplyFrictionForce(-0.3f * vecForceB, vecOffsetB);
            }

            if (gCheatActive[54]) {
                if ((CPhysical*)FindPlayerVehicle(-1, false) == this && (pPhysical->m_typeStatus & 7) == 2 &&
                    ((CVehicle*)pPhysical)->m_nCreatedBy != 2)
                    pPhysical->m_physicalFlags &= ~2u;

                if ((CPhysical*)FindPlayerVehicle(-1, false) == pPhysical && (m_typeStatus & 7) == 2 &&
                    ((CVehicle*)this)->m_nCreatedBy != 2)
                    m_physicalFlags &= ~2u;
            }

            if (!(m_physicalFlags & 4))
                ApplyForce(vecForceA, vecOffsetA, true);

            if (!(pPhysical->m_physicalFlags & 4)) {
                if (pPhysical->GetIsInSafePosition())
                    pPhysical->UnapplySpeed();

                pPhysical->ApplyForce(vecForceB, vecOffsetB, true);
            }

            AudioEngine.ReportCollision(this, pPhysical, colPoint.surfaceA, colPoint.surfaceB, &colPoint.point, &colPoint.normal, fImpulseMagnitudeA / Ma, 1.0f,
                                        false, false);
            AudioEngine.ReportCollision(pPhysical, this, colPoint.surfaceB, colPoint.surfaceA, &colPoint.point, &colPoint.normal, fImpulseMagnitudeB / Mb, 1.0f,
                                        false, false);
            return true;
        }
    }

    return false;
}

// one col point loop of 0x55de60
static __forceinline void CollideAllPoints(CPhysical* self, CEntity* e, CColPoint* pts, int n, bool apply,
                                        float* a, float* b) {
    for (int i = 0; i < n; i++) {
        CColPoint* cp = &pts[i];
        if (self->ApplyCollision((CPhysical*)e, *cp, *a, *b)) {
            self->RecordCollision(*a, e, cp, 1.0f);
            ((CPhysical*)e)->RecordCollision(*b, self, cp, -1.0f);
            if (apply) {
                float f = gSurfaceInfos.GetAdhesiveLimit(cp) / n;
                if (self->ApplyFrictionBetween(e, f, cp)) {
                    self->m_flags |= 8;
                    e->m_flags |= 8;
                }
            }
        }
    }
}

// the vehicles (+0) and objects (+8) lists of a repeat sector against this
static inline bool IsSurfaceRange13To16(unsigned char v) { return v >= 0xd && v <= 0x10; }

// the col point loop shared by the three "not both static" cases of 0x55c9d0
static __forceinline float ContactMass(CPhysical* body, const CVector& offset, CColPoint* contact, float scale) {
    CVector cross;
    cross = CrossProduct(offset, *ColPointNormal(contact));
    return (float)(1.0 / (cross.MagnitudeSqr() / (scale * body->m_turnMass) + 1.0 / (body->m_mass * scale)));
}

static void ReportContactSound(CPhysical* first, CPhysical* second, CColPoint* contact, bool reverse, float speed) {
    CColPoint* surface = contact;
    AudioEngine.ReportCollision(first, second, reverse ? surface->surfaceB : surface->surfaceA, reverse ? surface->surfaceA : surface->surfaceB,
                           ((void*)contact), ColPointNormal(contact), speed, 1.0f, false, false);
}

static __forceinline void ScaleVehicleContactForce(CPhysical* body, CVector& force, CVector& offset,
                                    float normalZ, double threshold) {
    if ((body->m_typeStatus & 7) == 2 && !(body->m_flags & 0x1000)) {
        if (normalZ < threshold)
            force.z *= 0.3f;
        if (!body->m_status)
            offset = 0.8f * offset;
        if (gNoMoreCollisionTorque)
            body->ApplyFrictionForce(-0.3f * force, offset);
    }
}

// CPhysical::ApplySoftCollision(CPhysical*, CColPoint&, float&, float&) (same mass multipliers, standing-on flags); 'Between' keeps it distinct from the 3-argument overload at 0x5547c0
// 0x55b230
bool CPhysical::ApplySoftCollisionBetween(CEntity* entity, void* contact, float* a, float* b) {
    CPhysical* other = static_cast<CPhysical*>(entity);
    unsigned char* surfaces = static_cast<unsigned char*>(contact);
    bool linearA = (m_physicalFlags & 0x10) != 0;
    bool linearB = (other->m_physicalFlags & 0x10) != 0;
    bool fixedB = (other->m_physicalFlags & 4) && !(other->m_physicalFlags & 8);
    float factorA = (m_physicalFlags & 1) ? 2.0f : 1.0f;
    float factorB = (other->m_physicalFlags & 1) ? 2.0f : 1.0f;
    bool onA = false, onB = false;
    if (linearB && !(m_physicalFlags & 0x60)) {
        factorA = 10.0f;
        onA = ((intptr_t)reinterpret_cast<CPed*>(other)->m_standingOnEntity) == (intptr_t)this;
    }
    if (linearA && !(other->m_physicalFlags & 0x60)) {
        factorB = 10.0f;
        if ((m_typeStatus & 7) == 3) {
            CPed* ped = reinterpret_cast<CPed*>(this);
            onB = ((intptr_t)ped->m_standingOnEntity) == (intptr_t)other;
            if (ped->IsPlayer() && (other->m_typeStatus & 7) == 2 &&
                (other->m_status == 4 || other->m_status == 5 || (m_flags & 0x1000))) {
                double excess = other->m_mass - 2000.0;
                factorB = (float)(1.0 / ((excess > 0.0 ? excess : 0.0) * (double)0.0002f + 1.0));
            }
        }
    }
    if (fixedB)
        onB = false;

    CVector offsetA = *static_cast<CVector*>(contact) - m_matrix->pos;
    CVector centreA = CVector(0.0f, 0.0f, 0.0f), centreB = centreA;
    if (!(m_physicalFlags & 0x40))
        Multiply3x3_MV(&centreA, m_matrix, reinterpret_cast<CVector*>(&m_vecCentreOfMass.x));
    if (!(other->m_physicalFlags & 0x40))
        Multiply3x3_MV(&centreB, other->m_matrix, reinterpret_cast<CVector*>(&other->m_vecCentreOfMass.x));
    if ((other->m_flags & 0x40004) && !fixedB) {
        if (linearA)
            return ApplySoftCollision(other, (CColPoint*)contact, a);
        CVector speed = *GetSpeedAtPoint(&speed, offsetA);
        float normalSpeed = DotWithColPointNormal(speed, (CColPoint*)contact);
        if (normalSpeed < 0.0f) {
            if ((other->m_typeStatus & 7) == 4) {
                float mass = ContactMass(this, offsetA - centreA, (CColPoint*)contact, 1.0f);
                *a = (m_flags & 0x1000) ? -normalSpeed * mass : -(1.0f + m_elasticity) * normalSpeed * mass;
                *b = *a;
                if (reinterpret_cast<CObject*>(other)->m_damageEffect && *a > 20.0f) {
                    reinterpret_cast<CObject*>(other)->ObjectDamage(*a, contact, ColPointNormal((CColPoint*)contact), this, 0x37);
                    if (!(other->m_flags & 1)) {
                        if (!(m_physicalFlags & 4))
                            ApplyForce(ScaleColPointNormal((CColPoint*)contact, *a * 0.2f), offsetA, true);
                        ReportContactSound(this, other, (CColPoint*)contact, false, 0.2f * *a / mass);
                        return false;
                    }
                }
                CObjectInfo* info = ((CObject*)other)->m_objectData;
                if ((*a <= info->uprootLimit && !(m_flags & 0x10)) ||
                    (other->m_physicalFlags & 4)) {
                    if (IsGlassModel(other))
                        WindowRespondsToSoftCollision((CObject*)other, *a);
                    CVector force = ScaleColPointNormal((CColPoint*)contact, *a);
                    bool vehicle = (m_typeStatus & 7) == 2;
                    if (vehicle && ColPointNormal((CColPoint*)contact)->z < 0.7f)
                        force.z *= 0.3f;
                    if (!(m_physicalFlags & 4))
                        ApplyForce(force, offsetA, !(vehicle && gNoMoreCollisionTorque));
                    ReportContactSound(this, other, (CColPoint*)contact, false, *a / mass);
                    return true;
                }
                if (IsGlassModel(other))
                    WindowRespondsToCollision((CObject*)other, *a, *reinterpret_cast<CVector*>((&m_vecMoveSpeed.x)),
                                *static_cast<CVector*>(contact), 0);
                else if (!(other->m_physicalFlags & 4))
                    other->SetIsStatic(0);
                unsigned model = other->m_modelIndex;
                unsigned& objFlags = ((CObject*)other)->m_objectFlags;
                if (model == MI_FIRE_HYDRANT && !(objFlags & 0x40)) {
                    gFx.TriggerWaterHydrant(other->GetPosition());
                    objFlags |= 0x40;
                } else if ((model == MI_PARKINGMETER || model == MI_PARKINGMETER2) && !(objFlags & 0x40)) {
                    int count = rand() % 100;
                    CPickups::CreateSomeMoney(*other->GetPosition(), count);
                    objFlags |= 0x40;
                } else if (!gModelInfos[model]->AsAtomicModelInfoPtr()) {
                    objFlags |= 0x40;
                }
            } else if (!(other->m_physicalFlags & 4)) {
                other->SetIsStatic(0);
                RecordHavocHit();
            }
        }
        if (other->m_flags & 0x40004)
            return false;
        if (!(other->m_physicalFlags & 4))
            other->AddToMovingList();
    }

    CVector speedA = linearA ? *reinterpret_cast<CVector*>((&m_vecMoveSpeed.x))
                             : SpeedAtContact(this, offsetA, surfaces[0x20]);
    float uA = DotWithColPointNormal(speedA, (CColPoint*)contact);
    float restitution = (float)((m_elasticity + other->m_elasticity) * 0.5);
    if (linearA && linearB) {
        float uB = DotWithColPointNormal(*reinterpret_cast<CVector*>((&other->m_vecMoveSpeed.x)), (CColPoint*)contact);
        bool both = reinterpret_cast<CPed*>(this)->m_pedState == 0xb;
        float massA = m_mass, massB = other->m_mass;
        float shared = both ? (uA * (massA + massA) + massB * uB) / (massB + massA + massA)
                            : (uB < 0.0f ? uB : 0.0f);
        if (!(uA - shared < 0.0f))
            return false;
        float vA = (m_flags & 0x1000) ? shared : shared - restitution * (uA - shared);
        *a = (vA - uA) * massA;
        if (!(m_physicalFlags & 4))
            ApplyMoveForce(ScaleColPointNormal((CColPoint*)contact, *a));
        ReportContactSound(this, other, (CColPoint*)contact, false, *a / massA);
        if (both && uB - shared < 0.0f) {
            float vB = (other->m_flags & 0x1000) ? shared : shared - restitution * (uB - shared);
            *b = -((vB - uB) * massB);
            if (!(other->m_physicalFlags & 4))
                other->ApplyMoveForce(ScaleColPointNormal((CColPoint*)contact, -*b));
            ReportContactSound(other, this, (CColPoint*)contact, true, *b / massB);
        }
        return true;
    }

    CVector offsetB = *static_cast<CVector*>(contact) - other->m_matrix->pos;
    CVector speedB = linearB ? *reinterpret_cast<CVector*>((&other->m_vecMoveSpeed.x))
                             : SpeedAtContact(other, offsetB, surfaces[0x23]);
    float uB = DotWithColPointNormal(speedB, (CColPoint*)contact);
    float massA = linearA ? m_mass * factorA : ContactMass(this, offsetA - centreA, (CColPoint*)contact, factorA);
    float massB = linearB ? other->m_mass * factorB : ContactMass(other, offsetB - centreB, (CColPoint*)contact, factorB);
    float shared = linearA && fixedB ? uB : (uA * massA + uB * massB) / (massA + massB);
    if (!(uA - shared < 0.0f))
        return false;
    float vA = (m_flags & 0x1000) ? shared : shared - restitution * (uA - shared);
    float vB = (other->m_flags & 0x1000) ? shared : shared - restitution * (uB - shared);
    *a = (vA - uA) * massA;
    *b = -((vB - uB) * massB);
    CVector forceA = ScaleColPointNormal((CColPoint*)contact, *a / factorA);
    CVector forceB = ScaleColPointNormal((CColPoint*)contact, -*b / factorB);
    if (linearA) {
        if (!(m_physicalFlags & 4)) {
            if (forceA.z < 0.0f) forceA.z = 0.0f;
            if (onB) {
                forceA.x *= 2.0f;
                forceA.y *= 2.0f;
            }
            ApplyMoveForce(forceA);
        }
        if (!(other->m_physicalFlags & 4) && !onB)
            other->ApplyForce(forceB, offsetB, true);
    } else if (linearB) {
        if (!(m_physicalFlags & 4) && !onA) {
            if (forceA.z < 0.0f) forceA.z = 0.0f;
            ApplyForce(forceA, offsetA, true);
        }
        if (!(other->m_physicalFlags & 4)) {
            if (forceB.z < 0.0f) {
                forceB.z = 0.0f;
                if (fabs(uA) < 0.01) {
                    forceB.x *= 0.5f;
                    forceB.y *= 0.5f;
                }
            }
            if (onA) {
                forceB.x *= 2.0f;
                forceB.y *= 2.0f;
            }
            other->ApplyMoveForce(forceB);
        }
    } else {
        float normalZ = ColPointNormal((CColPoint*)contact)->z;
        ScaleVehicleContactForce(this, forceA, offsetA, normalZ, (double)0.7f);
        ScaleVehicleContactForce(other, forceB, offsetB, -normalZ, (double)0.7f);
        if (!(m_physicalFlags & 4))
            ApplyForce(forceA, offsetA, true);
        if (!(other->m_physicalFlags & 4)) {
            if (other->m_flags & 0x20) { // UnapplySpeed inlined here (the original does not call it)
                CVector* ms = (CVector*)(&other->m_vecMoveSpeed.x);
                CVector* ts = (CVector*)(&other->m_vecTurnSpeed.x);
                ms->x *= -1.0;
                ms->y *= -1.0;
                ms->z *= -1.0;
                ts->x *= -1.0;
                ts->y *= -1.0;
                ts->z *= -1.0;
                other->ApplySpeed();
                ms->x *= -1.0;
                ms->y *= -1.0;
                ms->z *= -1.0;
                ts->x *= -1.0;
                ts->y *= -1.0;
                ts->z *= -1.0;
                other->m_flags &= ~0x20u;
            }
            other->ApplyForce(forceB, offsetB, true);
        }
    }
    ReportContactSound(this, other, (CColPoint*)contact, false, *a / massA);
    ReportContactSound(other, this, (CColPoint*)contact, true, *b / massB);
    return true;
}

static __forceinline void CollideMovingPoints(CPhysical* self, CEntity* e, CColPoint* cp, int n, char ignoreE, bool test24,
                                            float* a, float* b, float* maxA, float* maxB, int* count) {
    for (int i = 0; i < n; i++, cp++) {
        if (!ignoreE && !IsSurfaceRange13To16(cp->field_21) && !(test24 ? IsSurfaceRange13To16(cp->field_24[0]) : IsSurfaceRange13To16(cp->field_21))) { // sic: 2nd test of +0x21 in one case
            if (self->ApplyCollision((CPhysical*)e, *cp, *a, *b)) {
                if (*maxA < *a)
                    *maxA = *a;
                if (*maxB < *b)
                    *maxB = *b;
                self->RecordCollision(*a, e, cp, 1.0f);
                ((CPhysical*)e)->RecordCollision(*b, self, cp, -1.0f);
                float f = gSurfaceInfos.GetAdhesiveLimit(cp) / n;
                if ((self->m_typeStatus & 7) == 2 && (e->m_typeStatus & 7) == 2 && (gMoveSpeedSqrLimit < ((CVector*)(&self->m_vecMoveSpeed.x))->MagnitudeSqr() || gTurnSpeedSqrLimit < ((CVector*)(&self->m_vecTurnSpeed.x))->MagnitudeSqr()))
                    f = gVehicleContactScale * *a * f;
                if (e->IsStaticOrWaitingForCollision()) {
                    if (self->ApplyFriction(f, cp))
                        self->m_flags |= 8;
                } else if (self->ApplyFrictionBetween(e, f, cp)) {
                    self->m_flags |= 8;
                    e->m_flags |= 8;
                }
            }
        } else {
            (*count)++;
            self->ApplySoftCollisionBetween(e, cp, a, b);
            if (IsSurfaceRange13To16(cp->field_24[0]))
                ((CPhysical*)e)->RecordCollision(*b, self, cp, -1.0f);
        }
    }
}

// an object hit by a vehicle: crushed (0x5b7ee0, 50) when the vehicle is above the object's box top
// collision of this against the entity lists of sector (x, y) and its repeat sector
// 0x55c9d0
bool CPhysical::ProcessCollisionSector(int x, int y) {
    static CColPoint colPoints[32]; // 0xc00aa0
    CColPoint* cps = colPoints;
    float a = -1.0f, b = -1.0f;
    char D = 0, f19 = 0, f2a = 0, E = 0;
    float radius = gModelInfos[m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
    int list = 4;
    bool result = false;
    CVector centre;
    GetBoundCentreNoReturn(&centre);
    int cx = x > 0 ? x : 0;
    if (cx >= 0x77)
        cx = 0x77;
    int cy = y > 0 ? y : 0;
    if (cy >= 0x77)
        cy = 0x77;
    CPtrNode** sector = &gSectors[cx + cy * 120].buildings.head;
    CPtrNodeDouble** rsector = &gRepeatSectors[(y & 15) * 16 + (x & 15)].lists[0].first;
    void** head;
    do {
        list--;
        switch (list) {
            case 0: head = (void**)(rsector + 1); break;
            case 1: head = (void**)(rsector + 2); break;
            case 2: head = (void**)rsector; break;
            case 3: head = (void**)sector; break;
        }
        for (void** node = (void**)*head; node;) {
            CEntity* e = (CEntity*)node[0];
            node = (void**)node[1];
            if (!(e->m_flags & 1) || e == this || e->m_ScanCode == gScanCode)
                continue;
            CPhysical* pe = (CPhysical*)e;
            if (e->IsPointInBoundSphere(&centre, radius)) {
                m_physicalFlags &= ~0x1000u;
                unsigned f40 = m_physicalFlags;
                D = 0;
                f19 = 0;
                f2a = 0;
                E = 0;
                if ((e->m_typeStatus & 7) == 1) {
                    f19 = 0;
                    if ((f40 & 0x40) && (bool)((m_flags >> 4) & 1))
                        E = 1;
                    CPhysical* v;
                    if ((f40 & 4) && ((m_typeStatus & 7) != 2 || ((CVehicle*)this)->m_nVehicleSubType == 6))
                        D = 1;
                    else if ((v = (CPhysical*)m_attachedTo) != 0 && (v->m_typeStatus & 7) > 1 && (v->m_typeStatus & 7) < 5 && (v->m_physicalFlags & 4))
                        D = 1;
                    else if (m_ignoredCollisionEntity == e)
                        D = 1;
                    else if ((f40 & 0x80) && !(f40 & 2))
                        D = 1;
                    else if ((f40 & 0x1000000) && m_status != 0 && m_status != 8 && e->DoesNotCollideWithFlyers())
                        D = 1;
                } else
                    GetCollisionFlags(e, 0, &D, &f19, &f2a, &E);

                if (m_flagBits.bit0 && !f19 && !D) {
                    if ((e->m_typeStatus & 7) != 1 && !(pe->m_physicalFlags & 8) && !f2a) {
                        e->m_ScanCode = gScanCode;
                        int n = ProcessEntityCollision(e, cps);
                        int count = 0;
                        if (n <= 0)
                            continue;
                        float maxA = 0.0f, maxB = 0.0f;
                        if ((bool)((m_flags >> 3) & 1) && (bool)((e->m_flags >> 3) & 1)) {
                            CColPoint* cp = cps;
                            for (int i = n; i; i--, cp++) {
                                if (!E && !IsSurfaceRange13To16(cp->field_21) && !IsSurfaceRange13To16(cp->field_24[0])) {
                                    if (!ApplyCollision((CPhysical*)e, *cp, a, b))
                                        continue;
                                    if (maxA < a)
                                        maxA = a;
                                    if (maxB < b)
                                        maxB = b;
                                    RecordCollision(a, e, cp, 1.0f);
                                } else {
                                    count++;
                                    ApplySoftCollisionBetween(e, cp, &a, &b);
                                    if (!IsSurfaceRange13To16(cp->field_24[0]))
                                        continue;
                                }
                                pe->RecordCollision(b, this, cp, -1.0f);
                            }
                        } else if ((bool)((m_flags >> 3) & 1)) {
                            CVector v5c = *(CVector*)&m_vecFrictionMoveSpeed.x, v68 = *(CVector*)&m_vecFrictionTurnSpeed.x;
                            m_flags &= ~8u;
                            {
                                CVector zero = CVector(0.0f, 0.0f, 0.0f);
                                *(CVector*)&m_vecFrictionMoveSpeed.x = zero;
                            }
                            {
                                CVector zero = CVector(0.0f, 0.0f, 0.0f);
                                *(CVector*)&m_vecFrictionTurnSpeed.x = zero;
                            }
                            CollideMovingPoints(this, e, cps, n, E, true, &a, &b, &maxA, &maxB, &count);
                            if (!(bool)((m_flags >> 3) & 1)) {
                                m_flags |= 8;
                                *(CVector*)&m_vecFrictionMoveSpeed.x = v5c;
                                *(CVector*)&m_vecFrictionTurnSpeed.x = v68;
                            }
                        } else if ((bool)((e->m_flags >> 3) & 1)) {
                            CVector v5c = pe->m_vecFrictionMoveSpeed, v68 = pe->m_vecFrictionTurnSpeed;
                            e->m_flags &= ~8u;
                            {
                                CVector zero = CVector(0.0f, 0.0f, 0.0f);
                                pe->m_vecFrictionMoveSpeed = zero;
                            }
                            {
                                CVector zero = CVector(0.0f, 0.0f, 0.0f);
                                pe->m_vecFrictionTurnSpeed = zero;
                            }
                            CollideMovingPoints(this, e, cps, n, E, true, &a, &b, &maxA, &maxB, &count);
                            if (!(bool)((e->m_flags >> 3) & 1)) {
                                e->m_flags |= 8;
                                pe->m_vecFrictionMoveSpeed = v5c;
                                pe->m_vecFrictionTurnSpeed = v68;
                            }
                        } else
                            CollideMovingPoints(this, e, cps, n, E, false, &a, &b, &maxA, &maxB, &count);

                        unsigned char te = e->m_typeStatus & 7, tt = m_typeStatus & 7;
                        if (te == 3 && tt == 2 && (!((CPed*)e)->IsPlayer() || ((e->m_flags & 0x1000) && 0.0025f < ((CVector*)(&m_vecMoveSpeed.x))->MagnitudeSqr())))
                            ((CPed*)e)->HandleHitByVehicle(this, maxB, 0);
                        else if (tt == 3 && te == 2 && ((CVehicle*)e)->m_nVehicleSubType == 6 && (0.2f < DotProduct(*(CVector*)(&pe->m_vecMoveSpeed.x), *(CVector*)&m_vecLastCollisionImpactVelocity.x) || ((((CPed*)this)->m_nThirdPedFlags & 0x100000) && 0.0005f < ((CVector*)(&pe->m_vecMoveSpeed.x))->MagnitudeSqr())))
                            ((CPed*)this)->HandleHitByVehicle(e, maxA + maxA, 0);
                        else if (te == 4 && (e->m_flags & 1) && tt == 2) {
                            unsigned char c = ((CObject*)e)->m_damageEffect;
                            if (c && 20.0f < maxB)
                                ((CObject*)e)->ObjectDamage(maxB, cps, &cps->normal, this, 0x32);
                            else if (c >= 0x14) {
                                // crushed (0x5b7ee0, 50) unless this vehicle is above the object's box
                                CMatrix inv;
                                CColModel* box = gModelInfos[e->m_modelIndex]->m_pColModel;
                                float dx = box->m_vecMax.x - box->m_vecMin.x, dy = box->m_vecMax.y - box->m_vecMin.y, dz = box->m_vecMax.z - box->m_vecMin.z;
                                CVector d = CVector(dx, dy, dz);
                                CVector t;
                                d = *MultiplyMatrixWithVector(&t, e->m_matrix, &d);
                                if (GetPosition()->z <= d.z) {
                                    inv = *InvertMatrix(m_matrix, &inv);
                                    if (!(0.0f > MultiplyMatrixWithVector(&t, &inv, &d)->z))
                                        goto noCrush1;
                                }
                                ((CObject*)e)->ObjectDamage(50.0f, cps, &cps->normal, this, 0x32);
                            noCrush1:;
                            }
                        } else if (tt == 4 && (m_flags & 1) && te == 2) {
                            if (((CObject*)this)->m_damageEffect && 20.0f < maxB)
                                ((CObject*)this)->ObjectDamage(maxB, cps, &cps->normal, e, 0x32);
                            else if (((CVehicle*)e)->m_vehicleAudio.m_Sound.field_4_lo >= 0x14) { // sic: the vehicle's byte +0x144
                                CMatrix inv;
                                CColModel* box = gModelInfos[m_modelIndex]->m_pColModel;
                                float dx = box->m_vecMax.x - box->m_vecMin.x, dy = box->m_vecMax.y - box->m_vecMin.y, dz = box->m_vecMax.z - box->m_vecMin.z;
                                CVector d = CVector(dx, dy, dz);
                                CVector t;
                                d = *MultiplyMatrixWithVector(&t, m_matrix, &d);
                                CVector* pos = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
                                if (!(pos->z > d.z)) {
                                    inv = *InvertMatrix(e->m_matrix, &inv);
                                    if (!(0.0f > MultiplyMatrixWithVector(&t, &inv, &d)->z))
                                        goto noCrush2;
                                }
                                ((CObject*)this)->ObjectDamage(50.0f, cps, &cps->normal, e, 0x32);
                            noCrush2:;
                            }
                        }
                        if (e->m_status == 2) {
                            e->m_status = 3;
                            if (e->m_type == 2)
                                SlowVehicleAtPathNode((CVehicle*)e);
                        }
                        if (gSecondShift)
                            result = true;
                        else if (count < n)
                            return true;
                    } else {
                        // against a building / fixed entity: only this moves
                        e->m_ScanCode = gScanCode;
                        int n = ProcessEntityCollision(e, cps);
                        if (n <= 0)
                            continue;
                        float maxA = 0.0f;
                        CVector move = CVector(0.0f, 0.0f, 0.0f), turn = CVector(0.0f, 0.0f, 0.0f);
                        unsigned char hits = 0;
                        CColPoint* cp = cps;
                        if ((m_flags >> 3) & 1) {
                            for (int i = n; i; i--, cp++) {
                                if (!E && !IsSurfaceRange13To16(cp->field_21)) {
                                    if (ApplyBuildingCollision(e, cp, &a, &move, &turn)) {
                                        hits++;
                                        if (maxA < a)
                                            maxA = a;
                                        if (!((m_typeStatus & 7) == 2 && ((CVehicle*)this)->m_nVehicleType == 5 && cp->surfaceB == 0x2b))
                                            RecordCollision(a, e, cp, 1.0f);
                                    }
                                } else
                                    ApplySoftCollision(e, cp, &a);
                            }
                        } else {
                            for (int i = n; i; i--, cp++) {
                                float f;
                                if (!E && !IsSurfaceRange13To16(cp->field_21)) {
                                    if (!ApplyBuildingCollision(e, cp, &a, &move, &turn))
                                        continue;
                                    hits++;
                                    if (maxA < a)
                                        maxA = a;
                                    f = gSurfaceInfos.GetAdhesiveLimit(cp) / n;
                                    if ((m_typeStatus & 7) == 2) {
                                        if (((CVehicle*)this)->m_nVehicleType == 5 && cp->surfaceB == 0x2b)
                                            f = 0.0f;
                                        else
                                            RecordCollision(a, e, cp, 1.0f);
                                        if (m_modelIndex == 0x1b9)
                                            f = f * 0.2f;
                                        else if (((CVehicle*)this)->m_nVehicleType == 5) {
                                            if (!(0.6f < cp->normal.z))
                                                f = 0.0f;
                                            else if (gSurfaceInfos.GetAdhesionGroup(cp->surfaceB) == CSurfaceEntry::ADHESION_LOOSE || gSurfaceInfos.GetAdhesionGroup(cp->surfaceB) == CSurfaceEntry::ADHESION_SAND)
                                                f = f * 3.0f;
                                        } else if (((CVehicle*)this)->m_nVehicleSubType != 6) {
                                            unsigned char st = m_status;
                                            if (st == 5)
                                                f = f * 3.0f;
                                            else if (0.3f < m_matrix->at.z && !(gMoveSpeedSqrLimit <= ((CVector*)(&m_vecMoveSpeed.x))->MagnitudeSqr()) && !(gTurnSpeedSqrLimit <= ((CVector*)(&m_vecTurnSpeed.x))->MagnitudeSqr()))
                                                f = 0.0f;
                                            else if (st == 4 || DotProduct(cp->normal, m_matrix->at) < 0.707f)
                                                f = gCollisionForceScale * a / m_mass * f;
                                        }
                                        if ((m_typeStatus & 7) == 2 && ((CVehicle*)this)->m_nVehicleSubType == 6)
                                            f = f + f;
                                    } else {
                                        f = gCollisionForceScale * a * f;
                                        RecordCollision(a, e, cp, 1.0f);
                                    }
                                } else {
                                    if (!ApplySoftCollision(e, cp, &a) || (cp->surfaceA == 0x3c && cp->surfaceB == 0x3c))
                                        continue;
                                    f = gSurfaceInfos.GetAdhesiveLimit(cp);
                                }
                                if (ApplyFriction(f, cp))
                                    m_flags |= 8;
                            }
                        }
                        if (hits == 0)
                            continue;
                        float inv = 1.0f / hits;
                        m_vecMoveSpeed.x += move.x * inv;
                        m_vecMoveSpeed.y += move.y * inv;
                        m_vecMoveSpeed.z += move.z * inv;
                        m_vecTurnSpeed.x += turn.x * inv;
                        m_vecTurnSpeed.y += turn.y * inv;
                        m_vecTurnSpeed.z += turn.z * inv;
                        if (!gNoMoreCollisionTorque && m_status == 0 && (m_typeStatus & 7) == 2 && 0.2f < fabsf(m_vecMoveSpeed.x) && 0.2f < fabsf(m_vecMoveSpeed.y) && !(m_physicalFlags & 0x100)) {
                            float fn = (float)n;
                            m_vecFrictionMoveSpeed.x -= move.x * 0.3f / fn;
                            m_vecFrictionMoveSpeed.y -= move.y * 0.3f / fn;
                            CVector tt = CVector(turn.x * -0.3f, turn.y * -0.3f, turn.z * -0.3f);
                            CVector q;
                            CVector* p = (&(q = (tt / fn)));
                            m_vecFrictionTurnSpeed.x += p->x;
                            m_vecFrictionTurnSpeed.y += p->y;
                            m_vecFrictionTurnSpeed.z += p->z;
                        }
                        if ((e->m_typeStatus & 7) == 4 && ((CObject*)e)->m_damageEffect && 20.0f < maxA)
                            ((CObject*)e)->ObjectDamage(maxA, cps, &cps->normal, this, 0x37);
                        if (!gSecondShift)
                            return true;
                        result = true;
                        continue;
                    }
                } else {
                    e->m_ScanCode = gScanCode;
                    if (!D) {
                        int n = ProcessEntityCollision(e, cps);
                        if ((m_physicalFlags & 0x10000) && !f19 && n > 0)
                            return true;
                        if (n == 0 && m_ignoredCollisionEntity == e && (CPhysical*)FindPlayerPed(-1) == this)
                            m_ignoredCollisionEntity = (CEntity*)(intptr_t)0;
                    }
                }
            } else {
                if (m_ignoredCollisionEntity == e && m_attachedTo != e)
                    m_ignoredCollisionEntity = (CEntity*)(intptr_t)0;
                unsigned char t = e->m_typeStatus & 7;
                if (t > 1 && t < 5 && ((CPhysical*)pe->m_ignoredCollisionEntity) == this && ((CPhysical*)pe->m_attachedTo) != this)
                    pe->m_ignoredCollisionEntity = (CEntity*)(intptr_t)0;
            }
        }
    } while (list);
    return result;
}

// 0x55de60
bool CPhysical::ProcessCollisionRepeatSector(CPtrListDouble* lists) {
    static CColPoint colPoints[32]; // 0xc01028
    float a = -1.0f, b = -1.0f;
    int i = 2;
    if (!(m_flags & 1))
        return false;
    float radius = gModelInfos[m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
    CVector centre;
    GetBoundCentreNoReturn(&centre);
    CPtrListDouble* list;
    do {
        i--;
        switch (i) {
            case 0: list = &lists[0]; break;
            case 1: list = &lists[2]; break;
        }
        CPtrNodeDouble* node = list->first;
        while (node) {
            CEntity* e = (CEntity*)node->item;
            node = node->next;
            bool skip = false;
            if ((e->m_typeStatus & 7) == 4 && (((CObject*)e)->m_objectFlags & 0x100)) {
                if (!e->m_matrix) {
                    e->AllocateMatrix();
                    e->m_placement.UpdateMatrix(e->m_matrix);
                }
                if (e->m_matrix->at.z < 0.66f)
                    skip = true;
            }
            if (e == this || skip || e->m_ScanCode == gScanCode || !(e->m_flags & 1) || !e->IsPointInBoundSphere(&centre, radius))
                continue;
            e->m_ScanCode = gScanCode;
            int n = ProcessEntityCollision(e, colPoints);
            if (n <= 0)
                continue;
            CPhysical* p = (CPhysical*)e;
            if ((bool)((m_flags >> 3) & 1) && (bool)((e->m_flags >> 3) & 1))
                CollideAllPoints(this, e, colPoints, n, false, &a, &b);
            else if ((bool)((m_flags >> 3) & 1)) {
                CVector v5c = *(CVector*)&m_vecFrictionMoveSpeed.x, v68 = *(CVector*)&m_vecFrictionTurnSpeed.x;
                m_flags &= ~8u;
                {
                    CVector zero = CVector(0.0f, 0.0f, 0.0f);
                    *(CVector*)&m_vecFrictionMoveSpeed.x = zero;
                }
                {
                    CVector zero = CVector(0.0f, 0.0f, 0.0f);
                    *(CVector*)&m_vecFrictionTurnSpeed.x = zero;
                }
                CollideAllPoints(this, e, colPoints, n, true, &a, &b);
                if (!(bool)((m_flags >> 3) & 1)) {
                    m_flags |= 8;
                    *(CVector*)&m_vecFrictionMoveSpeed.x = v5c;
                    *(CVector*)&m_vecFrictionTurnSpeed.x = v68;
                }
            } else if ((bool)((e->m_flags >> 3) & 1)) {
                CVector v5c = p->m_vecFrictionMoveSpeed, v68 = p->m_vecFrictionTurnSpeed;
                e->m_flags &= ~8u;
                {
                    CVector zero = CVector(0.0f, 0.0f, 0.0f);
                    p->m_vecFrictionMoveSpeed = zero;
                }
                {
                    CVector zero = CVector(0.0f, 0.0f, 0.0f);
                    p->m_vecFrictionTurnSpeed = zero;
                }
                CollideAllPoints(this, e, colPoints, n, true, &a, &b);
                if (!(bool)((e->m_flags >> 3) & 1)) {
                    e->m_flags |= 8;
                    p->m_vecFrictionMoveSpeed = v5c;
                    p->m_vecFrictionTurnSpeed = v68;
                }
            } else
                CollideAllPoints(this, e, colPoints, n, true, &a, &b);
            if (e->m_status == 2) {
                e->m_status = 3;
                if (e->m_type == 2)
                    SlowVehicleAtPathNode((CVehicle*)e);
            }
            return true;
        }
    } while (i);
    return false;
}

// attaches the entity to e at offset (e's frame) with the rotation (rx, ry, rz) (or, with flag
// 0x40, its current position); a fixed (flag 4) entity is freed of flag 8, an object attached to a
// moving fixed physical becomes fixed itself (mass and turn mass 99999.9); e is ignored for
// collisions; then placed (0x557f10). Returns e
// 0x55e370
CPhysical* CPhysical::AttachToEntity(CPhysical* e, float ox, float oy, float oz, float rx, float ry, float rz) {
    if (!e)
        return 0;
    m_attachedTo = (CEntity*)((intptr_t)e);
    e->RegisterReference((&m_attachedTo));
    m_attachOffset[0] = *(int*)&ox;
    m_attachOffset[1] = *(int*)&oy;
    m_attachOffset[2] = *(int*)&oz;
    if ((m_physicalFlags >> 6) & 1) {
        CVector* p = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
        m_attachOffset[3] = *(int*)&p->x; // sic: float bits copied with an int move (0x55e370 matches)
        m_attachOffset[4] = *(int*)&p->y; // sic: float bits copied with an int move (0x55e370 matches)
        m_attachOffset[5] = *(int*)&p->z; // sic: float bits copied with an int move (0x55e370 matches)
    } else {
        m_attachOffset[3] = *(int*)&rx;
        m_attachOffset[4] = *(int*)&ry;
        m_attachOffset[5] = *(int*)&rz;
    }
    m_attachQuatW = 0.0f;
    m_attachQuatX = 0.0f;
    m_ignoredCollisionEntity = (CEntity*)(intptr_t)m_attachedTo;
    m_attachQuatY = 0.0f;
    m_attachQuatZ = 0.0f;
    if (m_physicalFlags & 4)
        m_physicalFlags &= ~8u;
    else if (e->m_type > 1 && e->m_type < 5 && (e->m_physicalFlags & 4) && m_type == 4 && !((m_physicalFlags >> 6) & 1)) {
        m_physicalFlags |= 4;
        m_mass = 99999.9f;
        m_turnMass = 99999.9f;
    }
    UpdateAttachedPosition();
    return e;
}

// attaches the entity to e keeping its place: the offset (or e's frame of the entity's position)
// and the rotation quaternion (or the entity's rotation relative to e's matrix) given or taken;
// objects on model 0x212 vehicles use that vehicle's frame +0x698; then as 0x55e370
// 0x55e490
CPhysical* CPhysical::AttachToEntityKeeping(CPhysical* e, CVector* offset, float* quat) {
    if (!e)
        return 0;
    m_attachedTo = (CEntity*)((intptr_t)e);
    e->RegisterReference((&m_attachedTo));
    if (!e->m_matrix) {
        e->AllocateMatrix();
        e->m_placement.UpdateMatrix(e->m_matrix);
    }
    CMatrix* em = e->m_matrix;
    CMatrix m(*em);
    if (m_type == 4 && e->m_modelIndex == 0x212 && ((CAutomobile*)e)->m_aCarNodes[20])
        m.UpdateMatrix((CMatrix*)RwFrameGetLTM(((CAutomobile*)e)->m_aCarNodes[20]));
    if (offset)
        *(CVector*)m_attachOffset = *offset;
    else {
        CVector* p = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
        float dx = p->x - m.pos.x;
        float dy = p->y - m.pos.y;
        float dz = p->z - m.pos.z;
        ((float*)m_attachOffset)[0] = m.right.y * dy + dx * m.right.x + m.right.z * dz;
        ((float*)m_attachOffset)[1] = m.up.x * dx + m.up.y * dy + m.up.z * dz;
        ((float*)m_attachOffset)[2] = dx * m.at.x + m.at.y * dy + m.at.z * dz;
    }
    if (quat) {
        memcpy(&m_attachQuatX, quat, 16); // the quaternion copied as raw bits

    } else {
        CMatrix inv;
        Invert(m, inv);
        inv = inv * *m_matrix;

        RwMatrix rw;
        inv.CopyToRwMatrix(&rw);
        RtQuatConvertFromMatrix(&m_attachQuatX, &rw);
    }
    if (m_physicalFlags & 4)
        m_physicalFlags &= ~8u;
    else if (e->m_type > 1 && e->m_type < 5 && (e->m_physicalFlags & 4) && m_type == 4 && !(m_physicalFlags & 0x40)) {
        m_physicalFlags |= 4;
        m_mass = 99999.9f;
        m_turnMass = 99999.9f;
    }
    if (m_physicalFlags & 0x40) {
        CVector* p = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
        *(CVector*)&m_attachOffset[3] = *p;
    }
    m_ignoredCollisionEntity = (CEntity*)(intptr_t)m_attachedTo;
    UpdateAttachedPosition();
    return e;
}

// 0x55e750
bool CPhysical::ProcessCollisionSectors() {
    m_flags &= ~2u;

    if ((m_typeStatus & 7) == 3) {
        CPed* ped = (CPed*)this;
        if (((intptr_t)m_attachedTo) == 0 && !(m_physicalFlags & 0x19000)) {
            ped->m_standingOnEntity = 0;
            if (*(unsigned char*)&ped->m_nPedFlags & 1) // sic: byte read (0x55e750 matches)
                ped->m_nPedFlags = ped->m_nPedFlags & ~1u | 2;
        }
    }
    if ((m_typeStatus & 7) == 3 && ((CPed*)this)->IsPlayer() && ((CPed*)this)->m_intelligence->GetTaskClimb()) {
        char t = ((CTaskSimpleClimb*)((CPed*)this)->m_intelligence->GetTaskClimb())->m_HeightForPos;
        if (t == 1 || t == 2 || t == 3 || t == 5)
            m_physicalFlags |= 0x1000;
    }
    NextScanCode();
    CRect r;
    GetBoundRect(&r);
    int x0 = (int)floor((float)(r.left / 50.0 + 60.0)), x1 = (int)floor((float)(r.right / 50.0 + 60.0));
    int y1 = (int)floor((float)(r.bottom / 50.0 + 60.0)), y0 = (int)floor((float)(r.top / 50.0 + 60.0));
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++)
            if (ProcessCollisionSector(x, y))
                return true;
    return false;
}

// 0x55e910
bool CPhysical::ProcessCollisionEntrySectors() {
    m_flags &= ~2u;
    NextScanCode();
    CEntryInfoNode* n = m_pCollisionList.first;
    while (n) {
        void* s = n->sector;
        if (ProcessCollisionRepeatSector((CPtrListDouble*)s))
            return true;
        n = n->next;
    }
    return false;
}

static inline void AssignMatrix(CMatrix* m, const CMatrix& v) { *m = v; }
static inline void ScaleFloat3(float* v, float f) {
    v[0] *= f;
    v[1] *= f;
    v[2] *= f;
}
#define Sector_55(f) ((int)floor((float)((f) / 50.0 + 60.0)))

// 0x55e970
void CPhysical::ProcessShift() {
    CRect r;
    GetBoundRect(&r);
    m_movedDistance = 0.0f;
    if (m_status == 2 || (m_physicalFlags & 0x20) || (m_physicalFlags & 0x40) || (m_physicalFlags & 0x80)) {
        if ((m_physicalFlags & 0x20) || (m_physicalFlags & 0x40) || (m_physicalFlags & 0x80)) {
            CVector zero = CVector(0.0f, 0.0f, 0.0f);
            *(CVector*)&m_vecTurnSpeed.x = zero;
        }
        m_flagBits.bit4 = 0;
        m_flagBits.bit5 = 1;
        UpdateSectorEntries();
        return;
    }
    if ((bool)((m_flags >> 12) & 1)) {
        CPhysical* v;
        if (((m_typeStatus & 7) == 3 && (!(v = (CPhysical*)((CPed*)this)->m_standingOnEntity) || !(v->m_physicalFlags & 4) || (v->m_physicalFlags & 8))) || gSecondShift) {
            float f = pow(gStepDampingBase, gTimeStep);
            m_vecMoveSpeed.x *= f;
            m_vecMoveSpeed.y *= f;
            m_vecMoveSpeed.z *= f;
            f = pow(gStepDampingBase, gTimeStep);
            m_vecTurnSpeed.x *= f;
            m_vecTurnSpeed.y *= f;
            m_vecTurnSpeed.z *= f;
        }
    }
    CMatrix saved(*m_matrix);
    ApplySpeed();
    m_matrix->Reorthogonalise();
    IncrementScanCode();
    bool hit = false;
    if ((m_typeStatus & 7) == 2)
        m_physicalFlags |= 0x8000;
    int x0 = Sector_55(r.left), y0 = Sector_55(r.top), x1 = Sector_55(r.right), y1 = Sector_55(r.bottom);
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++)
            if (ProcessShiftSector(x, y))
                hit = true;
    m_physicalFlags &= ~0x8000u;
    if (hit || (m_typeStatus & 7) == 2) {
        NextScanCode();
        hit = false;
        int x0 = Sector_55(r.left), y0 = Sector_55(r.top), x1 = Sector_55(r.right), y1 = Sector_55(r.bottom);
        for (int y = y0; y <= y1; y++)
            for (int x = x0; x <= x1; x++)
                if (ProcessCollisionSector(x, y)) {
                    if (!gSecondShift) {
                        AssignMatrix(m_matrix, saved);
                        return;
                    }
                    hit = true;
                }
        if (hit) {
            AssignMatrix(m_matrix, saved);
            return;
        }
    }
    m_flagBits.bit4 = 0;
    m_flagBits.bit5 = 1;
    {
        float dx = m_matrix->pos.x - saved.pos.x, dy = m_matrix->pos.y - saved.pos.y, dz = m_matrix->pos.z - saved.pos.z;
        m_movedDistance = sqrtf(dx * dx + dy * dy + dz * dz);
    }
    UpdateSectorEntries();
}

// slot 13: a trial collision test (optionally after a move, 0x558b70) with flag 1 of +0x1c off and
// +0x40 0x11000 on (a ped's +0x474 bit 15 off), the matrix restored afterwards; the 0x55e750 result
// 0x55eda0
bool CPhysical::TestCollision(int moveFirst) {
    CMatrix saved(*m_matrix);
    unsigned char keep = m_flagBits.bit0;
    m_flagBits.bit0 = 0;
    m_physicalFlags |= 0x11000;
    bool flagged = false;
    unsigned* f474 = &((CPed*)this)->m_nThirdPedFlags; // only used when m_type == 3 (a ped)
    unsigned char type = m_type;
    if (type == 3 && (*f474 & 0x8000)) {
        flagged = true;
        *f474 &= ~0x8000u;
    }
    if ((char)moveFirst)
        ApplySpeed();
    bool r = ProcessCollisionSectors();
    m_physicalFlags &= ~0x11000u;
    m_flagBits.bit0 = keep;
    m_matrix->CMatrix::operator=(saved);
    if (flagged)
        *f474 |= 0x8000;
    return r;
}

// 0x55ee80
void CPhysical::ProcessCollision() {
    m_physicalFlags &= ~0x9000u;
    m_movedDistance = 0.0f;
    if (!(bool)m_flagBits.bit0 || (m_physicalFlags & 0x20000)) {
        m_flagBits.bit4 = 0;
        m_flagBits.bit5 = 1;
        UpdateSectorEntries();
        return;
    }
    if (m_status == 2) {
        if (ProcessCollisionEntrySectors() && m_status == 2) {
            m_status = 3;
            if (m_type == 2)
                SlowVehicleAtPathNode((CVehicle*)this);
        }
        m_flagBits.bit4 = 0;
        m_flagBits.bit5 = 1;
        UpdateSectorEntries();
        return;
    }
    if (m_status == 12) { // Ghost vehicles use the road height for each suspension line.
        CColPoint* cps;
        float* ratios;
        CVector* offsets;
        if (((CVehicle*)this)->m_nVehicleSubType == 0) {
            cps = ((CAutomobile*)this)->m_wheelColPoint;
            ratios = ((CAutomobile*)this)->m_fWheelsSuspensionCompression;
            offsets = ((CAutomobile*)this)->m_vWheelCollisionPos;
            ((CAutomobile*)this)->m_apWheelCollisionEntity[0] = 0;
            ((CAutomobile*)this)->m_apWheelCollisionEntity[1] = 0;
            ((CAutomobile*)this)->m_apWheelCollisionEntity[2] = 0;
            ((CAutomobile*)this)->m_apWheelCollisionEntity[3] = 0;
        } else {
            cps = ((CBike*)this)->m_wheelColPoints;
            ratios = ((CBike*)this)->m_suspensionCompression;
            offsets = ((CBike*)this)->m_contactOffsets;
            ((CBike*)this)->m_aGroundPhysicalPtrs[0] = 0;
            ((CBike*)this)->m_aGroundPhysicalPtrs[1] = 0;
            ((CBike*)this)->m_aGroundPhysicalPtrs[2] = 0;
            ((CBike*)this)->m_aGroundPhysicalPtrs[3] = 0;
        }
        CColData* col = GetColModel()->m_pColData;
        for (int i = 0; i < col->GetLineCount(); i++) {
            CColLine* line = &col->m_pLines[i];
            // Keep the two transform buffers distinct from the endpoint copies, as in Steam.
            CVector start, end;
            CVector p0 = *MultiplyMatrixWithVector(&start, &GetMatrixRef(), &line->start);
            CVector p1 = *MultiplyMatrixWithVector(&end, &GetMatrixRef(), &line->end);
            cps[i].normal = CVector(0.0f, 0.0f, 1.0f);
            cps[i].surfaceA = 60;
            cps[i].surfaceB = 1;
            cps[i].field_28 = 0.0f;
            float h = FindGhostRoadHeight(this);
            if (h > p0.z) {
                ratios[i] = 0.0f;
                cps[i].point = p0;
            } else if (h > p1.z) {
                ratios[i] = (p0.z - h) / (p0.z - p1.z);
                cps[i].point = p0 + ratios[i] * (p1 - p0);
            } else {
                ratios[i] = 1.0f;
                cps[i].point = p1;
            }
            offsets[i] = cps[i].point - *GetPosition();
        }
        m_vecMoveSpeed.z = 0.0f;
        m_vecTurnSpeed.y = 0.0f;
        m_vecTurnSpeed.x = 0.0f;
        m_flagBits.bit4 = 0;
        m_flagBits.bit5 = 1;
        CVector up = CVector(0.0f, 0.0f, 1.0f);
        GetMatrixRef().ForceUpVector(up);
        CMatrix* m = m_matrix;
        m->pos.z = ((CVehicle*)this)->GetHeightAboveRoad() + FindGhostRoadHeight(this);
        ApplySpeed();
        GetMatrixRef().Reorthogonalise();
        UpdateSectorEntries();
        ((CVehicle*)this)->m_vehicleFlagBytes[3] |= 1;
        return;
    }
    CVehicle* self = (CVehicle*)this; // only dereferenced when m_type == 2 (a vehicle)
    float savedElasticity = m_elasticity;
    char preCheckFullSpeed = 0, preCheckHalfSpeed = 0;
    CVector savedSpeed = m_vecMoveSpeed;
    float step = gTimeStep;
    CMatrix saved(GetMatrixRef());
    unsigned char steps = GetCollisionSubSteps(&preCheckFullSpeed, &preCheckHalfSpeed);
    float subStep = step / steps;
    if (preCheckFullSpeed) {
        ApplySpeed();
        GetMatrixRef().Reorthogonalise();
        m_physicalFlags &= ~0x9000u;
        bool usesCol = m_flagBits.bit0;
        m_flagBits.bit0 = 0;
        m_physicalFlags |= 0x10000;
        if (ProcessCollisionSectors()) {
            m_flagBits.bit0 = usesCol;
            m_physicalFlags &= ~0x10000u;
            GetMatrixRef() = saved;
            m_vecMoveSpeed = savedSpeed;
            if (m_type == 2 && (self->m_vehicleFlagBytes[0] & 1))
                m_elasticity *= gElasticityScale;
        } else {
            m_flagBits.bit0 = usesCol;
            m_physicalFlags &= ~0x10000u;
            if (m_type == 2)
                self->m_vehicleFlagBytes[3] |= 1;
            goto done;
        }
    }
    // Test intermediate positions, restoring the transform after each step.
    for (unsigned short i = 1; i < steps; i++) {
        float t = i * subStep;
        if (t <= 0.00001f)
            t = 0.00001f;
        gTimeStep = t;
        ApplySpeed();
        if (!ProcessCollisionSectors()) {
            if (m_type == 3 && m_vecMoveSpeed.z == 0.0f && !(bool)((CPed*)this)->bWasStanding &&
                (((CPed*)this)->m_pedFlagBytes[0] & 1))
                saved.pos.z = GetMatrixRef().pos.z;
            GetMatrixRef() = saved;
            SetTimeStep(step);
        } else {
            if (m_type == 3 && m_vecMoveSpeed.z == 0.0f && !(bool)((CPed*)this)->bWasStanding &&
                (((CPed*)this)->m_pedFlagBytes[0] & 1))
                saved.pos.z = GetMatrixRef().pos.z;
            GetMatrixRef() = saved;
            SetTimeStep(step);
            m_elasticity = savedElasticity;
            return;
        }
        if (m_type == 2) {
            int vt = ((CVehicle*)this)->m_nVehicleType;
            if (vt == 0) {
                for (unsigned short j = 0; j < 4; j++)
                    ((CAutomobile*)this)->m_fWheelsSuspensionCompression[j] = 1.0f;
            } else if (vt == 9) {
                for (unsigned short j = 0; j < 4; j++)
                    ((CBike*)this)->m_suspensionCompression[j] = 1.0f;
            } else if (vt == 11) {
                for (unsigned short j = 0; j < 3; j++)
                    ((CAutomobile*)this)->m_fWheelsSuspensionCompression[j] = 1.0f;
            }
        }
    }
    ApplySpeed();
    GetMatrixRef().Reorthogonalise();
    m_physicalFlags &= ~0x9000u;
    if (m_vecMoveSpeed.x == 0.0f && m_vecMoveSpeed.y == 0.0f && m_vecMoveSpeed.z == 0.0f && m_vecTurnSpeed.x == 0.0f &&
        m_vecTurnSpeed.y == 0.0f && m_vecTurnSpeed.z == 0.0f && !(m_physicalFlags & 0x800) && m_status != 0 &&
        !(m_type == 2 && (self->m_vehicleLowerFlagBytes[0] & 2)) &&
        !(m_type == 3 && (((CPed*)this)->IsPlayer() || (((CPed*)this)->m_nThirdPedFlags & 0x8000) ||
                          !(((CPed*)this)->m_pedFlagBytes[0] & 1)))) {
        if (m_type == 3)
            ((CPed*)this)->bIsStanding = 1;
    } else {
        if (m_type == 2)
            self->m_vehicleFlagBytes[3] |= 1;
        if (ProcessCollisionSectors()) {
            GetMatrixRef() = saved;
            m_elasticity = savedElasticity;
            return;
        }
    }
done:
    m_flagBits.bit4 = 0;
    m_flagBits.bit5 = 1;
    m_physicalFlags &= ~0x800u;
    m_movedDistance = (GetMatrixRef().pos - saved.pos).Magnitude();
    m_physicalFlags &= ~0x1000u;
    m_elasticity = savedElasticity;
    UpdateSectorEntries();
}

// moves the first free link to the front of the keep list (0 when none is free)
static inline void UnlinkMatrixLink(CMatrixLink* l) {
    l->next->prev = l->prev;
    l->prev->next = l->next;
}
static inline void LinkMatrixLinkAfter(CMatrixLink* l, CMatrixLink* where) {
    l->next = where->next;
    where->next->prev = l;
    l->prev = where;
    where->next = l;
}
// 0x55f850
CMatrixLink* CMatrixLinkList::AddToList() {
    CMatrixLink* l = freeHead.next;
    if (l != &freeTail) {
        UnlinkMatrixLink(l);
        LinkMatrixLinkAfter(l, &keepHead);
        return l;
    }
    return 0;
}

// debug text of the link lists: "Free n, Used n, Used2 n" (Used2 is the keep list)
// 0x55fa40
void PrintPoolUsage(char* out) {
    CMatrixLink* p = gMatrixLinks.keepHead.next;
    int keep = 0;
    if (p != &gMatrixLinks.keepTail) {
        do {
            p = p->next;
            keep++;
        } while (p != &gMatrixLinks.keepTail);
    }
    p = gMatrixLinks.usedHead.next;
    int used = 0;
    if (p != &gMatrixLinks.usedTail) {
        do {
            p = p->next;
            used++;
        } while (p != &gMatrixLinks.usedTail);
    }
    p = gMatrixLinks.freeHead.next;
    int freeCount = 0;
    if (p != &gMatrixLinks.freeTail) {
        do {
            p = p->next;
            freeCount++;
        } while (p != &gMatrixLinks.freeTail);
    }
    sprintf(out, "Free %d, Used %d, Used2 %d", freeCount, used, keep);
}

// n points through the matrix's rw copy (0x8225d0), out[i] from in[i]
// 0x55fac0
void TransformVectors(CVector* out, int n, CMatrix* m, CVector* in) {
    m->CopyToRwMatrix(gTmpMatrixA);
    RwMatrixUpdate(gTmpMatrixA);
    for (; n; n--, in++)
        RwV3dTransformVector(out++, in, gTmpMatrixA);
}

// the same through 0x822570
// 0x55fb20
void TransformPoints(CVector* out, int n, CMatrix* m, CVector* in) {
    m->CopyToRwMatrix(gTmpMatrixA);
    RwMatrixUpdate(gTmpMatrixA);
    for (; n; n--, in++)
        RwV3dTransformPoint(out++, in, gTmpMatrixA);
}

// 0x55fe30
void TransformSimple(CVector* out, const CSimpleTransform* t, const CVector* v) {
    float c = cosf(t->heading), s = sinf(t->heading);
    out->x = t->x + (c * v->x - s * v->y);
    out->y = c * v->y + v->x * s + t->y;
    out->z = t->z + v->z;
}

// rotation about z by heading plus the position, into the rw matrix
// 0x560070
void CSimpleTransform::UpdateRwMatrix(RwMatrix* rw) {
    float c = cosf(heading);
    float s = sinf(heading);
    rw->right.x = c;
    rw->right.y = s;
    rw->right.z = 0.0f;
    rw->up.x = -s;
    rw->up.y = c;
    rw->up.z = 0.0f;
    rw->at.x = 0.0f;
    rw->at.y = 0.0f;
    rw->at.z = 1.0f;
    rw->pos.x = x;
    rw->pos.y = y;
    rw->pos.z = z;
    RwMatrixUpdate(rw);
}
#pragma auto_inline(off) // another object in the original: its callers here call it
// 0x5600f0
void CSimpleTransform::UpdateMatrix(CMatrix* m) {
    m->SetTranslate(x, y, z);
    m->SetRotateZOnly(heading);
}
#pragma auto_inline(on)


// this = the matrix's position and heading (atan2(-up.x, up.y)) (name ours)
// 0x55fc60
void CSimpleTransform::SetFromMatrix(CMatrix* m) {
    x = m->pos.x;
    y = m->pos.y;
    z = m->pos.z;
    heading = atan2(-m->up.x, m->up.y);
}

// p0 = p2 rotated by p1's heading, then moved by p1's position
// 0x55fdc0
void DeadCode_55fdc0(CVector* out, CSimpleTransform* t, CVector* in) {
    out->x = in->x * cos(t->heading) - sin(t->heading) * in->y + t->x;
    out->y = sin(t->heading) * in->x + cos(t->heading) * in->y + t->y;
    out->z = t->z + in->z;
}

// p0 = p2 rotated by p1's heading
// 0x55ff30
void DeadCode_55ff30(CVector* out, CSimpleTransform* t, CVector* in) {
    out->x = in->x * cos(t->heading) - sin(t->heading) * in->y;
    out->y = sin(t->heading) * in->x + cos(t->heading) * in->y;
    out->z = in->z;
}

// 0x55ff90
void DeadCode_55ff90(CVector* out, CSimpleTransform* t, CVector* in) {
    out->x = in->x * cos(t->heading) - sin(t->heading) * in->y;
    out->y = sin(t->heading) * in->x + cos(t->heading) * in->y;
    out->z = in->z;
}

// 0x55fff0
void TransformVectorsSimple(CVector* out, int n, CSimpleTransform* t, CVector* in) {
    if (n) {
        int i;
        for (i = 0; i < n; i++) {
            out[i].x = in[i].x * cos(t->heading) - in[i].y * sin(t->heading);
            out[i].y = in[i].x * sin(t->heading) + in[i].y * cos(t->heading);
            out[i].z = in[i].z;
        }
    }
}

// 0x560130
void CSimpleTransform::Invert(const CSimpleTransform* orig) {
    x = -orig->x * cos(orig->heading) - orig->y * sin(orig->heading);
    y = sin(orig->heading) * orig->x - cos(orig->heading) * orig->y;
    z = -orig->z;
    heading = -orig->heading;
}

// 0x55f730
void CMatrixLinkList::DeadCode_55f730(CMatrixLink* link) {
    link->next = usedHead.next;
    usedHead.next->prev = link;
    link->prev = &usedHead;
    usedHead.next = link;
    return;
}

// 0x55f8a0
void CMatrixLinkList::MoveToList1(CMatrixLink* link) {
    link->next->prev = link->prev;
    link->prev->next = link->next;
    link->next = usedHead.next;
    usedHead.next->prev = link;
    link->prev = &usedHead;
    usedHead.next = link;
    return;
}

// 0x55f8d0
void CMatrixLinkList::MoveToList2(CMatrixLink* pLink) {
    pLink->next->prev = pLink->prev;
    pLink->prev->next = pLink->next;
    CMatrixLink* head = &keepHead;
    pLink->next = head->next;
    head->next->prev = pLink;
    pLink->prev = head;
    head->next = pLink;
}

// 0x55f910
void CMatrixLinkList::MoveToFreeList(CMatrixLink* pLink) {
    pLink->next->prev = pLink->prev;
    pLink->prev->next = pLink->next;
    CMatrixLink* head = &freeHead;
    pLink->next = head->next;
    head->next->prev = pLink;
    pLink->prev = head;
    head->next = pLink;
}

// 0x55fc00
CMatrix* CMatrix::DeadCode_55fc00(float s) {
    m_attached = 0;
    m_ownsAttached = 0;
    SetScaleUniform(s);
    return this;
}

// 0x55fc30
void CMatrix::DeadCode_55fc30(const CVector* v) {
    SetTranslate(v->x, v->y, v->z);
    return;
}

// 0x55fea0
// Rotates a run of float triples about the Y axis, from the 0x4 slot of the
// source buffer into the destination, plus offset (t[0..2]).
// Angle is t[3]; cos and sin are the calls at 0x854350 and 0x854480.
void TransformPointsSimple(float* out, int n, float* t, float* in) {
    float fVar3 = cosf(t[3]);
    float fVar4 = sinf(t[3]);
    if (n != 0) {
        float* pfVar1 = out + 2; // dst + 0x8 bytes
        float* pfVar2 = in + 1; // src + 0x4 bytes
        do {
            n = n + -1;
            pfVar1[-2] = (pfVar2[-1] * fVar3 -
                          *pfVar2 * fVar4) +
                         *t;
            pfVar1[-1] = *pfVar2 * fVar3 +
                         pfVar2[-1] * fVar4 +
                         t[1];
            *pfVar1 = pfVar2[1] + t[2];
            pfVar1 = pfVar1 + 3;
            pfVar2 = pfVar2 + 3;
        } while (n != 0);
    }
}

// 0x55f720 target: ??1CMatrixLink@@QAE@XZ
// implicit CMatrixLink dtor (element dtor of the array below): a jmp to ~CMatrix (0x5b1130); no body
// 0x55f770 target: ??_ECMatrixLink@@QAEPAXI@Z
// Compiler-generated vector deleting dtor of CMatrixLink[] (element dtor 0x55f720). Emitted by the
// delete[] in the helper below; the helper is not annotated and has no original of its own.
void DeleteMatrixLinkArray(CMatrixLink* p) { delete[] p; }
