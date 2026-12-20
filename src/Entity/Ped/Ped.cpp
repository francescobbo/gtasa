#include "AEPedAudioEntity.h"
#include "VisibilityPlugins.h"
#include "Common.h"
#include "ColourSet_577.h"
#include "Maths.h"
#include "tasks/TaskSimpleClasses.h"
#include "ColModel.h"
#include "ColData.h"
#include "ColLine.h"
#include "StreamingInfo_407.h"
#include "RealTimeShadowManager.h"
#include "tasks/TaskComplexClasses.h"
#include "AnimBlendAggregate.h"
#include "ModelInfoClasses.h"
#include "ControllerCameraDrafts.h"
#include "PedModelInfo.h"
#include "SurfaceInfos.h"
#include "PlayerPed.h"
#include "PlayerInfo.h"
#include "events/EventClasses.h"
#include "PedIntelligence.h"
#include "Bmx.h"
#include "Automobile.h"
#include "Fire.h"
#include "Clothes.h"
#include "FxManager.h"
#include "TimeInfo.h"
#include "Brains.h"
#include "DataGlobalsC.h"
#include "List.h"
#include "AEAudioGameState.h"
#include "Pools.h"
#include "RpAtomic.h"
#include "CollisionTests.h"
#include "events/EventGlobalGroup.h"
#include "AutoPilot.h"
#include "BlendHelpers.h"
#include "CEventLeaderEntryExit.h"
#include "Conversations.h"
#include "Entity.h"
#include "FirstAnimAssociation.h"
#include "GameFlags.h"
#include "Hash.h"
#include "LoadingScreen.h"
#include "MirrorZone.h"
#include "Ped.h"
#include "PedGroup.h"
#include "PedIK.h"
#include "PedPopulation.h"
#include "PedTypes.h"
#include "PostEffects.h"
#include "Radar.h"
#include "Replay.h"
#include "RwHelpers.h"
#include "RwSkinLights.h"
#include "ScriptBrainsAndTaskHelpers.h"
#include "ShadowLights.h"
#include "Shadows.h"
#include "Stats.h"
#include "Streaming.h"
#include "Timer.h"
#include "WeaponEffects.h"
#include "Weather.h"
#include "World.h"
#include "rw_api.h"
#include "Ped.h"


// 0x5fe210-0x605a20: trivial functions
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.

float gF_945084_5fe = 0.1f; // 0x945084 (0.1: lighting blend per step)
// ped state; dying / dead (0x36, 0x37) drop +0x788 and (flag 0x2000 at +0x474) the ped's blip
CVector aStdBonePosisions[303] = { // 0x9441e0 (CVector per bone id (ids above 31 zero), used before the skin is updated; 303 entries: the next object starts at 0x945014); 303 CVectors (sic)
    CVector(0.0f, 0.0f, 0.0f),
    CVector(0.0f, 0.0f, 0.0f),
    CVector(0.0f, 0.0f, 0.0f),
    CVector(0.0f, 0.0f, 0.4f),
    CVector(0.0f, 0.0f, 0.6f),
    CVector(0.0f, 0.0f, 0.7f),
    CVector(0.0f, 0.0f, 0.8f),
    CVector(0.0f, 0.0f, 0.8f),
    CVector(0.0f, 0.0f, 0.7f),
    CVector(0.1f, 0.0f, 0.6f),
    CVector(0.2f, 0.0f, 0.6f),
    CVector(0.2f, 0.0f, 0.4f),
    CVector(0.2f, 0.0f, 0.0f),
    CVector(0.2f, 0.0f, 0.0f),
    CVector(0.2f, 0.0f, 0.0f),
    CVector(-0.1f, 0.0f, 0.6f),
    CVector(-0.2f, 0.0f, 0.6f),
    CVector(-0.2f, 0.0f, 0.4f),
    CVector(-0.2f, 0.0f, 0.0f),
    CVector(-0.2f, 0.0f, 0.0f),
    CVector(-0.2f, 0.0f, 0.0f),
    CVector(-0.1f, 0.0f, -0.3f),
    CVector(-0.1f, 0.0f, -0.5f),
    CVector(-0.1f, 0.0f, -0.9f),
    CVector(-0.1f, 0.0f, -0.9f),
    CVector(0.1f, 0.0f, -0.3f),
    CVector(0.1f, 0.0f, -0.5f),
    CVector(0.1f, 0.0f, -0.9f),
    CVector(0.1f, 0.0f, -0.9f),
    CVector(0.0f, 0.0f, 0.2f),
    CVector(0.1f, 0.0f, 0.5f),
    CVector(-0.1f, 0.0f, 0.5f),
};
char gNoFootstepParticles; // 0xbfff22 (no footstep particles)
float gF_94508c_601 = 0.3f; // 0x94508c
float gF_945088_601 = -0.2f; // 0x945088
float gF_9441a0_6029 = 0.2f; // 0x9441a0
float gF_9441a4_6029 = 0.1f; // 0x9441a4
float gF_9441a8_6029 = 0.2f; // 0x9441a8
float gF_945090_6029 = 5.0f; // 0x945090
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_Ped1 = 0.0004f; // 0x9441c0 (this unit's copy of a header constant, 0.0004 (header and original name unknown))
// 0x89ba50 target: ??__EgGameAccelerationConstX10_Ped1@@YAXXZ
float gGameAccelerationConstX10_Ped1 = gGameAccelerationConst_Ped1 * 10.0; // 0xc96188 (this unit's copy: base * 10)
float gGameAccelerationConst_Ped2 = 0.0004f; // 0x9450a0 (second copy in this file)
// 0x89ba70 target: ??__EgGameAccelerationConstX10_Ped2@@YAXXZ
float gGameAccelerationConstX10_Ped2 = gGameAccelerationConst_Ped2 * 10.0; // 0xc96710 (second copy in this file)
CColPoint gColPoints_c96190_605[32]; // 0xc96190 32 points: gap 0x580 = 32 * 0x2c (CColPoint), next referenced = next global 0xc96710

// Keep the float arguments and return values of the inlined accessors for the original x87 rounding.
static inline void SetPedBoundRadius(CColModel* col, float r) { col->m_boundSphere.m_radius = r; }
static inline void SetPedBoundMaxZ(CColModel* col, float z) { col->m_vecMax.z = z; }
static inline void SetPedBoundMinZ(CColModel* col, float z) { col->m_vecMin.z = z; }
static inline float PedMax(float a, float b) { return a > b ? a : b; }
static inline float PedMin(float a, float b) { return a < b ? a : b; }
static inline bool PedIsPlayer(CPed* p) { return p->m_pedType == 0 || p->m_pedType == 1; }
static inline CVector& PedPosition(CPed* p) { return *PLACEABLE_POS(p); }
static inline float PedAtan2(float x, float y) { return atan2f(x, y); }
static inline CColData* PedColData(CColModel* col) { return col->m_pColData; }
static inline CBaseModelInfo* PedModelInfo(int model) { return gModelInfos[model]; }
static inline CWeaponInfo* PedWeaponInfo(CTask* task) { return ((CTaskSimpleUseGun*)task)->weapon_info; }

// collision of the ped with e: the ped's col model lines are set up for standing, the points against e
// computed (into cps), the ground taken from the line hit, body part points dropped; returns the count
// 0x5fe210
int CPed::ProcessEntityCollision(CEntity* e, CColPoint* cps) {
    float dist[2] = {1.0f, 1.0f};
    CColPoint lineCp[2];
    CVector slide = CVector(0.0f, 0.0f, 1.0f);
    bool boat = false, testGround = false;
    float groundOffset = CTimer::GetTimeStep() * -0.15f;
    float top = 0.94f;
    CColModel* colModel = PedModelInfo(m_modelIndex)->m_pColModel;
    CColData* colData = PedColData(colModel);
    float aimHeading = -1001.0f;
    if ((m_nThirdPedFlags & 0x8000) && (bool)m_flagBits.bit0) {
        if (PedIsPlayer(this) && gCamera.m_cams[gCamera.m_nActiveCam].m_nMode == 0x35 &&
            GetIntelligence()->GetTaskUseGun() && PedWeaponInfo(GetIntelligence()->GetTaskUseGun()) &&
            (bool)((PedWeaponInfo(GetIntelligence()->GetTaskUseGun())->flags >> 1) & 1)) {
            aimHeading = this->GetHeading();
            SetHeading(PedAtan2(-gCamera.m_cams[gCamera.m_nActiveCam].m_vecFront.x,
                                gCamera.m_cams[gCamera.m_nActiveCam].m_vecFront.y));
        }
        colModel = &gColModelPed2; // a col model used while aiming
        colData = PedColData(colModel);
    }
    if (!(bool)m_flagBits.bit0 && !(bool)((m_physicalFlags >> 16) & 1))
        return 0;
    unsigned char et = e->m_typeStatus & 7;
    if (et == 2 && ((CVehicle*)e)->m_nVehicleType == 5)
        boat = true;
    if (!(m_physicalFlags & 0x19000) && !m_attachedTo && et != 3) {
        if (!(bool)m_flagBits.bit1)
            m_flags |= 2;
        colData->m_pLines[0].start.z = 0.0f;
        testGround = true;
        colData->m_pLines[0].end.z = -1.0f;
        if ((bool)bWasStanding)
            colData->m_pLines[0].end.z = colData->m_pLines[0].end.z + groundOffset;
        CColSphere* sph = colData->m_pSpheres;
        top = sph[2].m_radius + sph[2].m_center.z;
        if (m_nFourthPedFlags & 0x100) {
            float f = (float)((sph[0].m_center.z - sph[0].m_radius) + 1.0);
            colData->m_pLines[1].start.z = top;
            colData->m_pLines[1].start.z = colData->m_pLines[1].start.z - f;
            colData->m_pLines[1].end.z = top;
            colData->m_pLines[1].end.z = f + colData->m_pLines[1].end.z;
        }
        if (m_nFourthPedFlags & 0x100) {
            colData->m_nNoOfLines = 2;
            SetPedBoundRadius(colModel, colData->m_pLines[1].end.z);
            SetPedBoundMaxZ(colModel, colData->m_pLines[1].end.z);
            SetPedBoundMinZ(colModel, colData->m_pLines[0].end.z);
        } else {
            colData->m_nNoOfLines = 1;
            SetPedBoundRadius(colModel, fabsf(colData->m_pLines[0].end.z));
            SetPedBoundMaxZ(colModel, 0.95f);
            SetPedBoundMinZ(colModel, colData->m_pLines[0].end.z);
        }
    } else {
        colData->m_nNoOfLines = 0;
        SetPedBoundRadius(colModel, 1.0f);
        SetPedBoundMaxZ(colModel, 0.95f);
        SetPedBoundMinZ(colModel, -1.0f);
    }
    bool seaBed = false;
    if (GetIsStuck() && (e->m_type == 1 || (((CPhysical*)e)->m_physicalFlags & 4)))
        seaBed = true;
    if (!e->m_matrix) {
        e->AllocateMatrix();
        e->m_placement.UpdateMatrix(e->m_matrix);
    }
    CMatrix* em = e->m_matrix;
    CMatrix* mm = &GetMatrixRef();
    int n = ProcessColModels(mm, colModel, em, e->GetColModel(), cps, lineCp, dist, seaBed);
    float oldZ = GetMatrixRef().pos.z;

    if (testGround) {
        colData->m_nNoOfLines = 0;
        SetPedBoundRadius(colModel, 1.0f);
        SetPedBoundMinZ(colModel, -1.0f);
        SetPedBoundMaxZ(colModel, 0.95f);
        if (dist[0] < 1.0f) {
            bool standing = (bool)bIsStanding;
            if (!standing || GetMatrixRef().pos.z < lineCp[0].point.z + 1.0 ||
                (boat && GetMatrixRef().pos.z < lineCp[0].point.z + 3.0)) {
                bool downwardContact = false;
                for (int i = 0; i < n; i++)
                    if (cps[i].normal.z < -0.867f)
                        downwardContact = true;
                if (PedIsPlayer(this)) {
                    float k = gF_945084_5fe * CTimer::GetTimeStep();
                    m_fContactSurfaceBrightness = (1.0f - k) * m_fContactSurfaceBrightness +
                                                  k * BlendLightingNibbles(lineCp[0].field_24[1], 0.5f);
                } else
                    m_fContactSurfaceBrightness = BlendLightingNibbles(lineCp[0].field_24[1], 0.5f);

                if (!standing && (e->m_type == 2 || e->m_type == 4)) {
                    m_standingOnEntity = e;
                    e->RegisterReference(&m_standingOnEntity);
                    m_contactOffset = lineCp[0].point - *PLACEABLE_POS(e);
                    m_pContactEntity = e;
                    e->RegisterReference(&m_pContactEntity);
                    if ((e->m_typeStatus & 7) == 2 && ((CVehicle*)e)->m_nVehicleType == 5)
                        m_nSecondPedFlags |= 2;
                    else
                        m_nSecondPedFlags &= ~2u;
                    if ((e->m_typeStatus & 7) == 2)
                        m_fContactSurfaceBrightness = ((CPhysical*)m_standingOnEntity)->m_fContactSurfaceBrightness;
                } else {
                    m_pContactEntity = e;
                    e->RegisterReference(&m_pContactEntity);
                    m_nSecondPedFlags &= 0xffffff7d;
                }

                if ((m_nFourthPedFlags & 0x100) && dist[1] < 1.0f && lineCp[1].point.z < m_fCeilingCollisionZ &&
                    (!(e->m_type > 1 && e->m_type < 5) || (((CPhysical*)e)->m_physicalFlags & 8)))
                    m_fCeilingCollisionZ = lineCp[1].point.z;
                unsigned headStuck = (m_nSecondPedFlags >> 21) & 1;
                if ((!headStuck || lineCp[0].point.z + 1.0f < GetMatrixRef().pos.z ||
                     (e->m_type == 1 && DotProduct(lineCp[0].normal, m_vecMoveSpeed) > 0.0f)) &&
                    !downwardContact) {
                    if (m_fCeilingCollisionZ < 99999.992f) {
                        if (top + (lineCp[0].point.z + 1.0f) > m_fCeilingCollisionZ) {
                            slide = lineCp[0].normal;
                            GetMatrixRef().pos.z = PedMin(m_fCeilingCollisionZ - top, lineCp[0].point.z + 1.0f);
                        } else
                            GetMatrixRef().pos.z = lineCp[0].point.z + 1.0f;
                    } else {
                        GetMatrixRef().pos.z = lineCp[0].point.z + 1.0f;
                        if (m_nSecondPedFlags & 0x200000)
                            m_nSecondPedFlags &= ~0x200000u;
                    }
                } else if (headStuck && e->m_type != 2)
                    slide = lineCp[0].normal;
                m_nContactSurface = lineCp[0].surfaceB;
                m_surfaceNormal = lineCp[0].normal;
                if (gSurfaceInfos.IsSteepSlope(m_nContactSurface))
                    m_nSecondPedFlags |= 0x20;
            }
            // Measure landing speed relative to the surface.
            float horizontalLimit = 0.33f, verticalLimit = -0.25f;
            if (m_pedState == 1) {
                horizontalLimit = 0.66f;
                verticalLimit = -0.375f;
            }
            CAnimBlendAssociation* fall = GetAssociation(m_rwObject, 0x78);
            CVector landingSpeed(m_vecMoveSpeed);

            if (e->m_type > 1 && e->m_type < 5) {
                landingSpeed.x -= ((CPhysical*)e)->m_vecMoveSpeed.x;
                landingSpeed.y -= ((CPhysical*)e)->m_vecMoveSpeed.y;
                landingSpeed.z -= ((CPhysical*)e)->m_vecMoveSpeed.z;
            }
            // Steam reuses the horizontal speed slot for the final damage.
            float impact = 0.0f;
            if (!(bool)bWasStanding &&
                (((impact = landingSpeed.Magnitude2D()) > horizontalLimit && !(m_nSecondPedFlags & 0x8000000)) ||
                 landingSpeed.z < verticalLimit) &&
                m_ignoredCollisionEntity != e && (CEntity*)m_pVehicle != e) {
                // Soft surfaces raise the speed thresholds for fall damage.
                float horizontalThreshold = 0.25f, verticalThreshold = -0.25f;
                if (gSurfaceInfos.IsSoftLanding(lineCp[0].surfaceB)) {
                    horizontalThreshold = 0.375f;
                    verticalThreshold = -0.375f;
                }
                float horizontalDamage = 100.0f * PedMax(0.0f, impact - horizontalThreshold);
                impact = horizontalDamage + 400.0f * PedMax(0.0f, verticalThreshold - landingSpeed.z);
                if (landingSpeed.z < -0.6f)
                    impact = 500.0f;
                char dir = 2;
                if (landingSpeed.x > 0.01f || landingSpeed.x < -0.01f || landingSpeed.y > 0.01f ||
                    landingSpeed.y < -0.01f) {
                    CVector dirVec = -1.0f * landingSpeed;
                    float xy[2] = {dirVec.x, dirVec.y};
                    dir = GetDirectionQuadrant(xy);
                }
                CEventDamage ev(e, gTimeMs, 0x36, 3, dir, false, false);
                if (ev.AffectsPed(this)) {
                    CDamageCalc calc(e, impact, 0x36, 3, false);
                    calc.ComputeDamageResponse(this, &ev.response, true);
                    GetIntelligence()->GetEventGroup()->Add((CEvent*)&ev, false);
                }
            } else if (!(bool)bWasStanding && fall && landingSpeed.z < CTimer::GetTimeStep() * -0.016f &&
                       ((CPhysical*)m_pVehicle) != e) {
                // A slower landing during the fall animation still deals fixed damage.
                CEventDamage ev(e, gTimeMs, 0x36, 3, 2, false, false);
                if (ev.AffectsPed(this)) {
                    CDamageCalc calc(e, 15.0f, 0x36, 3, false);
                    calc.ComputeDamageResponse(this, &ev.response, true);
                    GetIntelligence()->GetEventGroup()->Add((CEvent*)&ev, false);
                }
            }
            m_vecMoveSpeed.z = 0.0f;
            bIsStanding = true;
            if (GetMatrixRef().pos.z > oldZ + 0.1f && colData->m_nNoOfLines == 0 && PedIsPlayer(this)) {
                if (!e->m_matrix) {
                    e->AllocateMatrix();
                    e->m_placement.UpdateMatrix(e->m_matrix);
                }
                CMatrix* m2 = e->m_matrix;
                n = ProcessColModels(&GetMatrixRef(), colModel, m2, e->GetColModel(), cps, 0, 0, false);
            }
        } else {
            if ((m_nFourthPedFlags & 0x100) && dist[1] < 1.0f && lineCp[1].point.z < m_fCeilingCollisionZ &&
                (!(unsigned char)e->IsPhysical() || (((CPhysical*)e)->m_physicalFlags & 8))) {
                m_fCeilingCollisionZ = lineCp[1].point.z;
                if (m_nPedFlags & 1) {
                    CVector* p = PLACEABLE_POS(this);
                    if (m_fCeilingCollisionZ < top + p->z)
                        GetMatrixRef().pos.z = m_fCeilingCollisionZ - top;
                }
            }
            m_nSecondPedFlags &= ~2u;
        }
    }
    for (int i = 0; i < n; i++) {
        CColPoint* cp = &cps[i];

        if ((m_nThirdPedFlags & 0x8000) && (m_flags & 1) && cp->field_21 > 2) {
            bool useBlockedPoints = true, useUpperPoints = true;
            bool useLowerPoints = true;
            if (e->m_type == 3) {
                useLowerPoints = false;
                if (((CPed*)e)->m_nThirdPedFlags & 0x100000)
                    useBlockedPoints = false;
                else if (((CPed*)e)->m_nPedFlags & 0x4000000)
                    useUpperPoints = false;
            }

            if (cp->field_21 == 6 && useBlockedPoints && useUpperPoints)
                m_nThirdPedFlags |= 0x10000;
            else if (cp->field_21 == 5 && useBlockedPoints && useUpperPoints)
                m_nThirdPedFlags |= 0x20000;
            else if (cp->field_21 == 8 && useBlockedPoints)
                m_nThirdPedFlags |= 0x40000;
            else if (cp->field_21 == 4 && useLowerPoints)
                m_nThirdPedFlags |= 0x80000;
            if (i < n - 1) {
                for (int j = i; j < n - 1; j++)
                    cps[j].Assign(&cps[j + 1]);
                i--;
            }
            n--;
        } else if ((e->m_typeStatus & 7) == 2 && ((CVehicle*)e)->m_nVehicleSubType == 6 &&
                   (((CPhysical*)e)->m_physicalFlags & 4) && cp->normal.z < 0.0f) {
            cp->normal.z = 0.0f;
            cp->normal.Normalise();
        }
    }
    if (aimHeading > -1000.0) {
        if (m_matrix)
            m_matrix->SetRotateZOnly(aimHeading);
        else
            m_placement.heading = aimHeading;
    }
    if ((e->m_type == 1 || (e->m_flags & 4) || (e->m_flags & 0x40000)) && (bool)bWasStanding) {
        for (int i = 0; i < n; i++) {
            CColPoint* cp = &cps[i];
            CVector normal = cp->normal;
            float magnitude2D = 0.0f;
            if (normal.z < -0.99f && cp->field_21 == 2 && IsPlayer()) {
                magnitude2D = sqrtf(m_vecMoveSpeed.x * m_vecMoveSpeed.x + m_vecMoveSpeed.y * m_vecMoveSpeed.y);
                if (magnitude2D < 0.001f)
                    magnitude2D = 0.001f;
                normal.x = -m_vecMoveSpeed.x / magnitude2D;
                normal.y = -m_vecMoveSpeed.y / magnitude2D;
                GetMatrixRef().pos.z = (float)(GetMatrixRef().pos.z - 0.05f);
                m_nSecondPedFlags |= 0x200020;
            } else {
                magnitude2D = sqrtf(normal.x * normal.x + normal.y * normal.y);
                if (magnitude2D != 0.0f) {
                    normal.x = normal.x / magnitude2D;
                    normal.y = normal.y / magnitude2D;
                }
            }
            normal.Normalise();
            cp->normal = normal;
            if (gSurfaceInfos.IsSteepSlope(cp->surfaceB))
                m_nSecondPedFlags |= 0x20;
        }
    }
    if (slide.z < 1.0f) {
        cps[n].normal.x = slide.x;
        cps[n].normal.y = slide.y;
        cps[n].normal.z = 0.0f;
        cps[n].normal.Normalise();
        cps[n].point = PedPosition(this) - 0.35f * cps[n].normal;
        n++;
        m_nSecondPedFlags |= 0x20;
    }
    if (n > 0 || dist[0] < 1.0f) {
        AddCollidedEntity(e);
        if (e->m_type != 1)
            ((CPhysical*)e)->AddCollidedEntity(this);
        if (n > 0 && (e->m_type == 1 || (e->m_flags & 4) || (e->m_flags & 0x40000)))
            m_flags |= 0x1000;
    }
    return n;
}

// 0x5ff670
bool CPed::IsPedInControl() {
    if (!(m_nPedFlags & 1536) && m_pedState != 54 && m_pedState != 55 && m_pedState != 63) {
        return true;
    }
    return false;
}

// drops the held weapon clump (+0x4f4) unless it is of another model than model (-1: any); for players
// also the current weapon's fx system
// 0x5ff6a0
void CPed::RemoveWeaponModel(int model) {
    if (m_pedType == 0 || m_pedType == 1) {
        CWeapon* w = &m_weapons[m_currentWeaponSlot];
        if (w->m_pFxSystem) {
            gFxManager.DestroyFxSystem(w->m_pFxSystem);
            w->m_pFxSystem = 0;
        }
    }
    if (m_pWeaponObject) {
        if (model != -1) {
            CBaseModelInfo* want = gModelInfos[model];
            if (GetClumpModelInfo((RpClump*)m_pWeaponObject) != (void*)want)
                goto done;
        }
        GetClumpModelInfo((RpClump*)m_pWeaponObject)->RemoveRef();
        void* a = GetFirstAtomic(m_pWeaponObject);
        bool skinned = false;
        if (a)
            skinned = RpSkinGeometryGetSkin(((RpAtomic*)a)->geometry) != 0;
        if (skinned)
            RpClumpForAllAtomics((RpClump*)m_pWeaponObject, AtomicRemoveAnimFromSkin, 0);
        RpClumpDestroy((RpClump*)m_pWeaponObject);
        m_pWeaponObject = 0;
        m_pGunflashObject = 0;
    }
done:
    m_nWeaponModelId = -1;
    m_nWeaponGunflashAlphaMP1 = 0;
    m_nWeaponGunflashAlphaMP2 = 0;
}

// skill 0..2 from the player's stat against the weapon infos' thresholds (+0x34 of skills 2 and 1);
// others: 3 for pistols of ped type 6, else +0x72c; 1 outside types 22..32
// 0x5ff7b0
void CPed::AttachHeadClump(int model, bool* visible) {
    if (model != -1) {
        CBaseModelInfo* info = gModelInfos[model];
        if (m_pGogglesObject)
            RemoveHeadClump();
        m_pGogglesObject = info->CreateInstance();
        info->AddRef();
        m_pGogglesState = visible;
        *visible = 1;
    }
}

// 0x5ff800
void CPed::PutOnGoggles() {
    CWeapon* weapon = &m_weapons[GetWeaponInfo(0x2d, 1)->slot];
    if (weapon && (weapon->type == 0x2d || weapon->type == 0x2c)) {
        int model = GetWeaponInfo(weapon->type, 1)->model;
        if (weapon->type == 0x2d)
            AttachHeadClump(model, &gInfraredVision);
        else
            AttachHeadClump(model, &gNightVision);
        weapon->field_15 = 1;
        if (weapon == &m_weapons[m_currentWeaponSlot])
            RemoveWeaponModel(model);
    }
}

// 0x5ff890
unsigned char CPed::GetWeaponSkill(int type) {
    if ((unsigned)(type - 22) <= 10) {
        int pedType = m_pedType;
        if (pedType == 0 || pedType == 1) {
            int stat = GetSkillStatIndex(type);
            int w = GetWeaponInfo(type, 2)->m_nReqStatLevel;
            if (GetStatValue((unsigned short)stat) >= w)
                return 2;
            w = GetWeaponInfo(type, 1)->m_nReqStatLevel;
            if (GetStatValue((unsigned short)stat) >= w)
                return 1;
            return 0;
        }
        if (type != 0x16 || pedType != 6)
            return m_nWeaponSkill;
        return 3;
    }
    return 1;
}

// 0x5ff940
void CPed::SetWeaponSkill(int a0, char a1) {
    if (m_pedType) {
        if (m_pedType != 1) {
            m_nWeaponSkill = a1;
            return;
        }
        return;
    } else {
        return;
    }
}

// collision flags for the pair (this, e): out flags D / f19 / f2a / E as read by 0x55c9d0
// 0x5ff960
void CPed::GetCollisionFlags(CEntity* a0, bool a1, char* a2, char* a3, char* a4, char* a5) {
    CPhysical* e = (CPhysical*)a0;
    bool quiet = a1;
    char* pD = a2;
    char* p19 = a3;
    char* p2a = a4;
    char* pE = a5;
    unsigned char t = e->m_typeStatus & 7;
    if (t == 2 && (m_nSecondPedFlags & 0x80000000) && ((CPhysical*)this->m_pVehicle) == e) {
        *pD = 1;
        goto tail;
    }
    if (((CPhysical*)this->m_ignoredCollisionEntity) == e || e->m_ignoredCollisionEntity == (CEntity*)this) {
        *p19 = 1;
        if ((m_nSecondPedFlags & 0x10) && !(m_nSecondPedFlags & 0x80000000))
            goto tail;
        goto orf;
    }
    if (((CPhysical*)this->m_attachedTo) == e || e->m_attachedTo == (CEntity*)this) {
        *pD = 1;
        goto tail;
    }
    if (this->m_attachedTo && e->m_attachedTo) {
        *pD = 1;
        goto tail;
    }
    unsigned f40 = e->m_physicalFlags;
    if (f40 & 0x20) {
        if ((f40 & 4) || (f40 & 0x40000000)) {
            *p2a = 1;
            goto orf;
        }
        if (quiet) {
            *pD = 1;
            goto orf;
        }
        unsigned char mf = m_flags >> 4;
        unsigned char ef = e->m_flags >> 4;
        if ((mf & 1) || (ef & 1))
            *pE = 1;
        goto orf;
    }
    if (f40 & 0xc0) {
        if (quiet) {
            *p19 = 1;
            goto orf;
        }
        unsigned char mf = m_flags >> 4;
        unsigned char ef = e->m_flags >> 4;
        if ((mf & 1) || (ef & 1))
            *pE = 1;
        goto orf;
    }
    if (t == 4) {
        if ((((CObject*)e)->m_objectFlags & 0x100) && e->m_matrix->at.z < 0.66f) {
            *p19 = 1;
            goto orf;
        }
        if (e->m_modelIndex == 0x156 && e->m_matrix->pos.z < m_matrix->pos.z) {
            *p19 = 1;
            goto orf;
        }
        if (((CObject*)e)->m_objectData->uprootLimit > 0.0f || (f40 & 4)) {
            if (fabsf(e->m_vecMoveSpeed.x) < 0.001f && fabsf(e->m_vecMoveSpeed.y) < 0.001f && fabsf(e->m_vecMoveSpeed.z) < 0.001f) {
                *p2a = 1;
                goto tail;
            }
        }
        unsigned char ef = e->m_flags >> 4;
        if (ef & 1)
            *p2a = 1;
        goto tail;
    } else {
        short mi = e->m_modelIndex;
        if (mi == 0x1b9 || mi == 0x234 || mi == 0x252) {
            *p19 = 1;
            goto orf;
        }
        unsigned char ef = e->m_flags >> 4;
        if (ef & 1)
            *p2a = 1;
        goto tail;
    }
orf:
    m_physicalFlags |= 0x1000;
tail:
    if ((m_pedType == 0 || m_pedType == 1) && m_intelligence->GetTaskClimb())
        m_physicalFlags |= 0x1000;
}

// slot 14 (teleport to x, y, z): tasks flushed (players, or with task 0x2c0), out of the world, moved,
// +0x46c bit 0 and the +0xdc reference cleared, back in the world, move and turn speeds zeroed
// 0x5fff30
void CPed::Teleport(CVector pos, char) {
    int type = this->m_pedType;
    if (type == 0 || type == 1 || (&m_intelligence->m_TaskMgr)->FindActiveTaskByType(0x2c0))
        m_intelligence->FlushImmediately(true);
    WorldRemove(this);
    if (m_matrix) {
        m_matrix->pos.x = pos.x;
        m_matrix->pos.y = pos.y;
        m_matrix->pos.z = pos.z;
    } else {
        m_placement.x = pos.x;
        m_placement.y = pos.y;
        m_placement.z = pos.z;
    }
    CEntity** ref = (&m_collisionEntity);
    m_nPedFlags &= ~1u;
    if (*ref)
        (*ref)->CleanUpOldReference(ref);
    *ref = 0;
    WorldAdd(this);
    m_vecTurnSpeed.z = m_vecTurnSpeed.y = m_vecTurnSpeed.x = m_vecMoveSpeed.z = m_vecMoveSpeed.y = m_vecMoveSpeed.x = 0.0f;
}

// number of physics sub-steps for this frame (from the distance moved)
// 0x5ffbd0
unsigned char CPed::GetCollisionSubSteps(char*, char*) {
    unsigned char n = 1;
    if (!m_attachedTo) {
        CVector* v = (CVector*)(&m_vecMoveSpeed.x);
        if (!m_playerData) {
            float m2 = v->x * v->x + v->y * v->y + v->z * v->z;
            if (!(m2 * gTimeStep * gTimeStep >= 0.09f))
                goto done;
        }
        float d = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
        d = d * gTimeStep;

        if (m_playerData) {
            float t;
            if (m_standingOnEntity) {
                t = (d * 2.0f) / 0.3f;
                float c = ceil(t);
                if (4.0 > c)
                    t = 4.0f;
                else
                    t = ceil(t);
                n = (unsigned char)(int)t;
            } else {
                t = (d / 0.3f);
                float c = ceil(t);
                if (2.0 > c)
                    t = 2.0f;
                else
                    t = ceil(t);
                n = (unsigned char)(int)t;
            }
        } else {
            float t = (float)(d * 1.5 / 0.3f);
            n = (unsigned char)(int)ceil(t);
        }
        if (!m_playerData)
            m_elasticity = m_elasticity + m_elasticity;
    }
done:
    return n;
}

// 0x5ffde0
bool CPed::TurnBody() {
    if (m_pLookTarget) {
        CEntity* target = m_pLookTarget;
        CVector* selfPos = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
        CVector* targetPos = target->m_matrix ? &target->m_matrix->pos : (CVector*)&target->m_placement;
        m_fLookDirection = GetRadianAngleBetweenPoints(targetPos->x, targetPos->y, selfPos->x, selfPos->y);
    }
    float targetAngle = LimitAngle(m_fLookDirection);
    float curHeading = m_fCurrentRotation;
    if (targetAngle <= curHeading + (float)3.1415927410125732) {
        if (targetAngle < curHeading - (float)3.1415927410125732) {
            targetAngle += (float)6.2831854820251465;
        }
    } else {
        targetAngle -= (float)6.2831854820251465;
    }
    float diff = curHeading - targetAngle;
    m_fAimingRotation = targetAngle;
    float absDiff = diff < 0.0f ? -diff : diff;
    float eps = (float)0.05000000074505806;
    bool reached = (absDiff <= eps);
    if (!reached) {
        curHeading -= diff / (float)5.0;
    }
    m_fCurrentRotation = curHeading;
    m_fLookDirection = targetAngle;
    return reached;
}


// 0x600030
bool CPed::IsPointerValid() {
    int index = gPedPool->GetRef(this) >> 8;
    if (index < 0 || index >= 140)
        return false;
    if (m_pCollisionList.first == 0 && this != FindPlayerPed(-1))
        return false;
    return true;
}

// the ped pool's next free slot after the last one (wrapping once), marked used with a new generation
// 0x600870 target: ?New@?$ObjectPool@VCPed@@@@QAEPAVCPed@@XZ
template CPed* ObjectPool<CPed>::New();

// 0x6008d0 target: ?Delete@?$ObjectPool@VCPed@@@@QAEXPAVCPed@@@Z
template void ObjectPool<CPed>::Delete(CPed*);

// 0x600900 target: ?IsValidPointer@?$ObjectPool@VCPed@@@@QAE_NPAVCPed@@@Z
template bool ObjectPool<CPed>::IsValidPointer(CPed*);

// ped added at the front of the list gWeaponPedsForPC (nothing when no node is free); CLinkList::Insert inlined
// 0x600940
void AddWeaponPedForPC(CPed* ped) {
    CLinkList<CPed*>& l = gWeaponPedsForPC;
    CLinkNode<CPed*>* n = l.freeHead.next;
    if (n == &l.freeTail)
        return;
    n->data = ped;
    n->Remove();
    l.usedHead.InsertAfter(n);
}

// 0x600990 target: ??2CPed@@SAPAXI@Z
void* CPed::operator new(size_t size) {
    (void)size;
    return gPedPool->New();
}

// 0x6009a0 target: ??2CPed@@SAPAXIH@Z
void* CPed::operator new(size_t size, int handle) {
    (void)size;
    return gPedPool->NewAt(handle);
}

// 0x600a00 target: ??3CPed@@SAXPAX@Z
void CPed::operator delete(void* p) {
    gPedPool->Delete((CPed*)p);
}

// 0x600a40 target: ??3CPed@@SAXPAXH@Z
void CPed::operator delete(void* p, int handle) {
    (void)handle;
    gPedPool->Delete((CPed*)p);
}

// created by (1 random, 2 mission): the decision maker follows (mission peds -1, player types -2)
// 0x600a80
void CPed::SetCharCreatedBy(char by) {
    m_createdBy = by;
    int dm;
    if (m_pedType == 0 || m_pedType == 1)
        dm = -2;
    else if (by == 2)
        dm = -1;
    else
        dm = (signed char)m_pedStats->m_nDefaultDecisionMaker;
    CPedIntelligence* intel = m_intelligence;
    intel->SetPedDecisionMakerType(dm);
    if (m_createdBy == 2) {
        m_intelligence->SetSeeingRange(30.0f);
        m_intelligence->SetHearingRange(30.0f);
        if (m_pedType != 0 && m_pedType != 1) {
            CPedIntelligence* in = m_intelligence;
            in->m_fDmRadius = 0.0f;
            in->m_nDmNumPedsToScan = 0;
        }
    }
}

// clears ped flag 0x10 (sets 0x20) with its state; the player's +0x54 value zeroed
// 0x5fafd0
void CPed::ClearAimFlag() {
    unsigned f = m_nPedFlags;
    if (f & 0x10) {
        m_nPedFlags = (f & ~0x10u) | 0x20;
        CPedIK& ik = m_pedIK; // reference keeps the IK store after the flags store (aliasing)
        ik.m_flags &= ~4u;
        m_nLookTime = 0;
    }
    CPlayerPedData* pd = m_playerData;
    if (pd)
        pd->m_fLookPitch = 0.0f;
}

// clears ped flag 4 (sets 8) with a 2 s (players) / 4 s timer; repeated while the state is 2 or 3
// 0x5fd600
void CPed::ClearLookFlag() {
    while (m_nPedFlags & 4) {
        m_nSecondPedFlags &= ~0x800u;
        unsigned f = (m_nPedFlags & ~4u) | 8;
        m_nPedFlags = f;
        int st = m_pedState;
        if (st != 0x32 && st != 0x3a && !(f & 0x4000000))
            m_pedIK.m_flags &= ~2u;
        int t = m_pedType;
        m_nLookTime = gTimeMs + ((t == 0 || t == 1) ? 2000 : 4000);
        st = m_pedState;
        if (st != 3 && st != 2)
            break;
    }
}

static __forceinline float Heading_600(CPlaceable* p) {
    return p->m_matrix ? atan2f(-p->m_matrix->up.x, p->m_matrix->up.y) : p->m_placement.heading;
}
// the ped onto its seat (driver +0x460, passengers +0x464..+0x46c of the vehicle at +0x58c): the
// vehicle's matrix moved by the seat offset of the vehicle model (bike lean / model 0x214 tilt
// applied first), turned for the seat kind 0xd, and the heading
// 0x600090
void CPed::SetPositionInVehicle() {
    if (gReplayMode == 1)
        return;
    CVehicle* v = m_pVehicle;
    CVehicleModelInfo* mi = (CVehicleModelInfo*)gModelInfos[v->m_modelIndex];
    CMatrix m(*v->m_matrix);
    CMatrix tmp;
    tmp.m_attached = 0;
    tmp.m_ownsAttached = 0;
    CVector off;
    CVector* seats = mi->m_pVehicleStruct->m_avDummyPos;
    CVector* front = mi->m_nVehicleType == 5 ? seats : &seats[4];
    CPed* self = this;
    if (self == v->m_driver) {
        off = *front;
        if (v->m_nVehicleType != 5 && v->m_nVehicleType != 9)
            off.x = -off.x;
        if (v->m_nVehicleSubType == 10) {
            float a = fabsf(((CBmx*)v)->m_fControlJump);
            off.z = (float)(off.z - a * 0.001f);
        }
    } else if (self == v->m_passengers[0]) {
        if (v->m_nVehicleType == 9 || v->m_nVehicleSubType == 2)
            off = seats[5];
        else
            off = *front;
    } else if (self == v->m_passengers[1]) {
        off = seats[5];
        off.x = -off.x;
    } else if (self == v->m_passengers[2])
        off = seats[5];
    else
        off = *front;
    if (v->m_nVehicleType == 9) {
        ((CBike*)v)->CalculateLeanMatrix();
        m = *(CMatrix*)((CBike*)v)->m_mLeanMatrixStorage;
    } else if (v->m_modelIndex == 0x214) {
        float h = 0.0f;
        if (((CAutomobile*)v)->m_aCarNodes[1]) {
            tmp.Attach(&((CAutomobile*)v)->m_aCarNodes[1]->modelling, false);
            h = tmp.pos.z;
            tmp.Detach();
        }
        tmp.SetTranslate(0.0f, 0.0f, -h);
        tmp.RotateY(((CAutomobile*)v)->m_fDoomVerticalRotation);
        tmp.pos.x = tmp.pos.x + 0.0f;
        tmp.pos.y = tmp.pos.y + 0.0f;
        tmp.pos.z = tmp.pos.z + h;
        m = m * tmp;
    }
    CVector d;
    CVector add = *Multiply3x3_MV(&d, &m, &off);
    m.pos.x = m.pos.x + add.x;
    m.pos.y = m.pos.y + add.y;
    m.pos.z = m.pos.z + add.z;
    tmp.SetUnity();
    v = m_pVehicle;
    if (v->m_pHandlingData[0xde] == 0xd) {
        if (self == v->m_passengers[1]) {
            m_fCurrentRotation = (Heading_600((CPlaceable*)v) - HALF_PI);
            tmp.SetTranslate(0.0f, 0.0f, 0.0f);
            tmp.RotateZ(-HALF_PI);
            tmp.pos.x = tmp.pos.x + 0.0f;
            tmp.pos.y = (float)(tmp.pos.y + 0.6000000238418579);
            tmp.pos.z = tmp.pos.z + 0.0f;
            m = m * tmp;
        } else if (self == v->m_passengers[2]) {
            m_fCurrentRotation = ((CPlaceable*)v)->GetHeading() + HALF_PI;
            tmp.SetTranslate(0.0f, 0.0f, 0.0f);
            tmp.RotateZ(HALF_PI);
            m *= tmp;
        } else
            m_fCurrentRotation = Heading_600((CPlaceable*)v); // inlined at 0x600486, not the GetHeading call of the case above
    } else
        m_fCurrentRotation = ((CPlaceable*)v)->GetHeading(); // a call here (0x60047f is the case above)
    m_fAimingRotation = m_fCurrentRotation;
    SetMatrix(&m);
}

// the bone's position: from the skin's matrices (updated first when update), else from the offset table
// 0x600510
void CPed::GetBonePosition(CVector* out, int bone, bool update) {
    if (update) {
        if (!(m_nThirdPedFlags & 0x400)) {
            UpdateRpHAnim();
            m_nThirdPedFlags |= 0x400;
        }
    } else if (!(m_nThirdPedFlags & 0x400)) {
        CVector t;
        *out = *MultiplyMatrixWithVector(&t, m_matrix, aStdBonePosisions + bone);
        return;
    }
    void* h = GetAnimHierarchyFromSkinClump(m_rwObject);
    if (!h) {
        *out = m_matrix ? m_matrix->pos : *(CVector*)&m_placement;
        return;
    }
    int idx = RpHAnimIDGetIndex((RpHAnimHierarchy*)h, bone);
    RwMatrix* mats = RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy*)h);
    *out = mats[idx].pos;
}

// a new object of model at the ped, added to the world and held (task 0x133 secondary slot 4); 0 when
// the ped already holds one (unless replace)
// 0x6005e0
CObject* CPed::CreateHeldObject(int model, char replace) {
    CTaskManager* tm = &m_intelligence->m_TaskMgr;
    CTask* held = tm->FindActiveTaskByType(0x133);
    bool dropped = false;
    if (this->GetHeldEntity() && replace) {
        ReleaseHeldEntity(1);
        dropped = true;
    }
    if (held && !dropped)
        return 0;
    CObject* o = new CObject(model, false);
    CVector* p = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
    float px = p->x, py = p->y, pz = p->z;
    if (o->m_matrix) {
        o->m_matrix->pos.x = px;
        o->m_matrix->pos.y = py;
        o->m_matrix->pos.z = pz;
    } else {
        o->m_placement.x = px;
        o->m_placement.y = py;
        o->m_placement.z = pz;
    }
    WorldAdd(o);
    CVector off = CVector(0.0f, 0.0f, 0.0f);
    CTaskSimpleHoldEntity* t = new CTaskSimpleHoldEntity(o, &off, 6, 0x10, 0xbf, 0, 1);
    (&m_intelligence->m_TaskMgr)->SetTaskSecondary((CTask*)t, 4);
    return o;
}

// 0x600740
void CPed::SetPedState(int s) {
    if (s == 0x37 || s == 0x36) {
        if (m_pCoverPoint) {
            m_pCoverPoint->ReleaseCoverPointForPed(this);
            m_pCoverPoint = 0;
        }
        if (m_nThirdPedFlags & 0x2000) {
            ObjectPool<CPed>* pool = gPedPool;
            int i = pool->GetIndex(this);
            ClearBlip(2, (i << 8) + pool->GetFlagsByte(i));
        }
    }
    m_pedState = s;
}

// the ped's model: entity part, anim clump data and bone frames, stats from the model info, decision
// maker, a random shock value (20..69, 0..24 for two model groups, 400 with 3%), idle anim group
// behavioural
// 0x600b20
void CPed::SetModelIndex(int id) {
    m_flags |= 0x80;
    CPhysical::SetModelIndex(id);
    InitClumpAnimData(m_rwObject);
    GetPedNodeFrames(m_rwObject, (CAnimBlendFrameData**)m_apBones);
    CPedModelInfo* mi = (CPedModelInfo*)gModelInfos[m_modelIndex];
    CPedStat* stats = gPedStats + mi->m_nStatType;
    m_pedStats = stats;
    m_fHeadingChangeRate = stats->m_fHeadingChangeRate;
    int type = m_pedType;
    int dm;
    if (type == 0 || type == 1)
        dm = -2;
    else if (m_createdBy == 2)
        dm = -1;
    else
        dm = (signed char)m_pedStats->m_nDefaultDecisionMaker;
    m_intelligence->SetPedDecisionMakerType(dm);
    short shock;
    if (IsModelInGroupOfType(m_modelIndex, 1) || IsModelInGroupOfType(m_modelIndex, 6))
        shock = rand() % 50 + 20;
    else
        shock = rand() % 25;
    m_nMoneyCount = shock;
    float r = (float)(rand() & 0xffff) * (float)(1.0 / 32768.0);
    if ((int)(r * 100.0) < 3)
        m_nMoneyCount = 400;
    m_animGroup = mi->m_nAnimType;
    CAnimManager::AddAnimation(m_rwObject, mi->m_nAnimType, 3);
    int st = m_pedState;
    if (st == 0x32 || st == 0x3a || (m_nPedFlags & 0x4000000))
        m_pedIK.m_flags |= 2;
    CAnimBlendClumpData* clumpData = *RWPLUGINOFFSET(CAnimBlendClumpData*, m_rwObject, gPluginAnim);
    clumpData->pedPosition = &m_fAnimMovingShiftLocalX;
    if (!mi->m_pHitColModel)
        mi->CreateHitColModelSkinned(m_rwObject);
    UpdateRpHAnim();
}

// blends the move anim for the move state (+0x534) when it changed (+0x538 the last one)
// 0x600cb0
void CPed::SetMoveAnim() {
    if (m_pedState == 0x36 || m_pedState == 0x37 || (m_nPedFlags & 0x4000000) || m_attachedTo)
        return;
    int ms = m_nMoveState;
    if (m_nSwimmingMoveState == ms) {
        if (ms < 4)
            return;
        if (!(this->m_pedIK.m_fSlopePitch > 0.01f) && !(this->m_pedIK.m_fSlopePitch < -0.01f))
            return;
        int id = 0;
        if (ms == 6)
            id = 1;
        else if (ms == 7)
            id = 2;
        CAnimBlendAssociation* a = GetAssociation(m_rwObject, id);
        if (a && !(*((unsigned char*)&m_nFourthPedFlags + 2) & 1)) // byte 0x47a bit 0
            SetMoveAnimSpeed(a);
        return;
    }
    if (ms == 0) {
        m_nSwimmingMoveState = 0;
        return;
    }
    int group = m_animGroup;
    m_nSwimmingMoveState = ms;
    if (ms == 4 || ms == 6 || ms == 7) {
        for (CAnimBlendAssociation* a = FirstAssocWithFlag(m_rwObject, 0x10); a; a = NextAssocWithFlag(a, 0x10)) {
            unsigned short fl = a->flags;
            bool b3 = (fl >> 3) & 1;
            bool b10 = (fl >> 10) & 1;
            if (!b3 && !b10) {
                a->blendDelta = -2.0f;
                a->flags = fl | 4;
            }
        }
        ClearAimFlag();
        ClearLookFlag();
    }
    CAnimBlendAssociation* a;
    switch (m_nMoveState) {
        case 1: a = CAnimManager::BlendAnimation(m_rwObject, group, 3, 4.0f); break;
        case 2: a = CAnimManager::BlendAnimation(m_rwObject, 0, 0x89, 16.0f); break;
        case 3: a = CAnimManager::BlendAnimation(m_rwObject, 0, 0x8a, 16.0f); break;
        case 4: a = CAnimManager::BlendAnimation(m_rwObject, group, 0, 1.0f); break;
        case 6:
            if (m_pedState == 9)
                a = CAnimManager::BlendAnimation(m_rwObject, group, 1, 3.0f);
            else
                a = CAnimManager::BlendAnimation(m_rwObject, group, 1, 1.0f);
            break;
        case 7:
            CPed* leader;
            if (IsInPedGroup(this) && (&FindPedGroupOf(this)->membership)->GetLeader() && (leader = (&FindPedGroupOf(this)->membership)->GetLeader(), leader->m_nMoveState >= 6))
                a = CAnimManager::BlendAnimation(m_rwObject, 0x36, 2, 1.0f);
            else
                a = CAnimManager::BlendAnimation(m_rwObject, group, 2, 1.0f);
            break;
        default:
            return;
    }
    if (a && !(*((unsigned char*)&m_nFourthPedFlags + 2) & 1)) // byte 0x47a bit 0
        SetMoveAnimSpeed(a);
}

static inline float Clamp1_600f(float x) { return x < -1.0 ? -1.0f : (x > 1.0 ? 1.0f : x); }
// turns the heading (+0x558) towards the wanted one (+0x55c) at the turn rate (+0x560, degrees), the
// move state's turn variants, the slope lean (+0x518 / +0x520) and the wanted move speed (+0x550)
// 0x600f10
void CPed::UpdateHeadingAndLean() {
    float& lean518 = this->m_pedIK.m_fSlopePitch;
    float& lean520 = this->m_pedIK.m_fSlopeRoll;
    CVector& n = this->m_surfaceNormal;
    if (!(m_nPedFlags & 0x600) && m_pedState != 0x36 && m_pedState != 0x37 && m_pedState != 0x3f) {
        float want = m_fAimingRotation;
        float rate = m_fHeadingChangeRate * PI / 180.0 * gTimeStep;
        m_fCurrentRotation = LimitAngle(m_fCurrentRotation);
        float w = LimitAngle(want);
        if (w > m_fCurrentRotation + PI)
            w = w - TWO_PI;
        else if (w < m_fCurrentRotation - PI)
            w = w + TWO_PI;
        float d = w - m_fCurrentRotation;
        bool player = m_pedType == 0 || m_pedType == 1;
        if (player)
            m_fHeadingChangeBlend = 1.0f;
        else if (0.0f < d && m_fHeadingChangeBlend < 0.0f)
            m_fHeadingChangeBlend = 0.1f;
        else if (d < 0.0f && 0.0f < m_fHeadingChangeBlend)
            m_fHeadingChangeBlend = -0.1f;
        bool turned = false;
        float a = fabsf(m_fHeadingChangeBlend);
        if (d > rate * a) {
            m_fCurrentRotation = a * rate + m_fCurrentRotation;
            m_fHeadingChangeBlend = (float)(gTimeStep * 0.1f + m_fHeadingChangeBlend);
            if (m_fHeadingChangeBlend > 1.0f)
                m_fHeadingChangeBlend = 1.0f;
            turned = true;
        } else if (d < (float)(a * -1.0) * rate) {
            m_fCurrentRotation = m_fCurrentRotation - a * rate;
            m_fHeadingChangeBlend = (float)(m_fHeadingChangeBlend - gTimeStep * 0.1f);
            if (m_fHeadingChangeBlend < -1.0f)
                m_fHeadingChangeBlend = -1.0f;
            turned = true;
        } else if (player || fabsf(d) <= (float)(rate * 0.1f)) {
            m_fCurrentRotation = m_fCurrentRotation + d;
            float k = fabsf(d) / rate;
            if (k < 0.1f)
                k = 0.1f;
            m_fHeadingChangeBlend = k;
        } else {
#ifdef GTA_PORT
            // Port: half the heading error per frame, 5.5x faster at 165 fps (docs/fps P20). Above 30 fps the
            // error left (and the blend) is 0.5^K a frame.
            if (PortK() == 1.0f) {
                m_fCurrentRotation = (float)(m_fCurrentRotation + d * 0.5);
                m_fHeadingChangeBlend = (float)(0.5 * m_fHeadingChangeBlend);
            } else {
                float h = powf(0.5f, PortK());
                m_fCurrentRotation = m_fCurrentRotation + d * (1.0f - h);
                m_fHeadingChangeBlend = h * m_fHeadingChangeBlend;
            }
#else
            m_fCurrentRotation = (float)(m_fCurrentRotation + d * 0.5);
            m_fHeadingChangeBlend = (float)(0.5 * m_fHeadingChangeBlend);
#endif
        }
        if (!player && (m_nMoveState == 1 || m_nMoveState == 0) && turned && !m_intelligence->GetTaskUseGun() && !m_intelligence->GetTaskFighting())
            m_nMoveState = 0.0f < d ? 2 : 3;
        else if (m_nMoveState == 2 || m_nMoveState == 3)
            m_nMoveState = 1;
        this->m_pedIK.m_fBodyRoll = 0.0f;
    }
    CMatrix* m = m_matrix;
    float dF = m->up.y * n.y + m->up.x * n.x + m->up.z * n.z;
    float dR = m->right.y * n.y + m->right.x * n.x + m->right.z * n.z;
    if ((this->m_pedIK.m_flags >> 3) & 1) {
        float k = 0.0f;
        if (m_pedState != 0x36 && !(m_nThirdPedFlags & 0x100000)) {
            if (m_nMoveState < 4 || gSurfaceInfos.IsStairs(this->m_nContactSurface) || (m_nFourthPedFlags & 0x4000)) {
                if (lean518 != 0.0f || lean520 != 0.0f)
                    k = pow(0.9f, gTimeStep);
                if (fabsf(lean518) <= 0.01f)
                    lean518 = 0.0f;
                else
                    lean518 = k * lean518;
                if (fabsf(lean520) <= 0.02f)
                    lean520 = 0.0f;
                else
                    lean520 = k * lean520;
                goto vel;
            }
            lean520 = 0.0f;
        } else
            lean520 = asinf(Clamp1_600f(dR));
#ifdef GTA_PORT
        // Port: a per-frame 0.75/0.25 blend, 5.5x faster at 165 fps (docs/fps P20). Above 30 fps: weight 0.75^K.
        if (PortK() == 1.0f) {
            lean518 = (float)(lean518 * 0.75 + asinf(Clamp1_600f(dF)) * 0.25);
        } else {
            float w = powf(0.75f, PortK());
            lean518 = lean518 * w + asinf(Clamp1_600f(dF)) * (1.0f - w);
        }
#else
        lean518 = (float)(lean518 * 0.75 + asinf(Clamp1_600f(dF)) * 0.25);
#endif
    } else if (m_nMoveState >= 4 && m_pedType != 0 && m_pedType != 1) {
        if (fabsf(lean520) > 0.02f)
            lean520 = pow(0.9f, gTimeStep) * lean520;
        lean520 = 0.0f; // sic: the decayed value is overwritten
    }
vel:
    {
        float c = 1.0f - dF * dF;
        if (c < 0.0)
            c = 0.0f;
        float sF = sqrtf(c);
        float c2 = 1.0f - dR * dR;
        if (c2 < 0.0)
            c2 = 0.0f;
        m_fAnimMovingShiftX = 0.0f;
        m_fAnimMovingShiftY = 0.0f;
        float s1 = m_fAnimMovingShiftLocalY * sF;
        m_fAnimMovingShiftX = m_fAnimMovingShiftX + s1 * m_matrix->up.x;
        m_fAnimMovingShiftY = m_fAnimMovingShiftY + s1 * m_matrix->up.y;
        float s2 = sqrtf(c2) * m_fAnimMovingShiftLocalX;
        m_fAnimMovingShiftX = m_fAnimMovingShiftX + s2 * m_matrix->right.x;
        m_fAnimMovingShiftY = m_fAnimMovingShiftY + s2 * m_matrix->right.y;
        if (!(gTimeStep < 0.01f) || gSlowMotionActive) {
            float f = 1.0f / gTimeStep;
            m_fAnimMovingShiftX = m_fAnimMovingShiftX * f;
            m_fAnimMovingShiftY = f * m_fAnimMovingShiftY;
        } else {
            m_fAnimMovingShiftX = (float)(m_fAnimMovingShiftX * 0.01f);
            m_fAnimMovingShiftY = (float)(0.01f * m_fAnimMovingShiftY);
        }
    }
}

static inline float Jitter_5ff(double k, double c) {
    float r = (float)(rand() / 32767.0);
    return (float)(r * k - c);
}
static __forceinline bool NearCamera_5ff(CPed* p, CVector* foot) {
    if (!p->IsOnScreen())
        return false;
    CPlaceable* cam = &gCamera;
    CVector* c = cam->m_matrix ? &cam->m_matrix->pos : (CVector*)&cam->m_placement;
    float dx = foot->x - c->x, dy = foot->y - c->y;
    return !(dx * dx + dy * dy + 0.0f * 0.0f > 100.0);
}
// static: the only caller is 0x601700 (ours) and the original passes the foot in esi and the count in
// eax, a register convention only the compiler can pick for a file-local function.
// count dust puffs at the foot (jittered by +-0.1 in x/y), each still and moving up the ped's up axis
// 0x5ff2b0
static void FootstepDustParticles(CPed* p, CVector* foot, int count) {
    if (!NearCamera_5ff(p, foot))
        return;
    CFxPrtMult mult(1.0f, 1.0f, 1.0f, 0.1f, 0.15f, 0.0f, 0.15f);
    if (count > 0) do {
            CVector pos = *foot;
            pos.x = Jitter_5ff(0.2f, 0.1f) + pos.x;
            pos.y = Jitter_5ff(0.2f, 0.1f) + pos.y;
            CVector still = CVector(0.0f, 0.0f, 0.0f);
            CMatrix* m = p->m_matrix;
            CVector up = CVector((float)(m->up.x * 1.5), (float)(m->up.y * 1.5), (float)(m->up.z * 1.5));
            gFx.prt_splash->AddParticle(&pos, &still, 0.0f, (&mult), -1.0f, 1.2f, 0.6f, 0);
            gFx.prt_splash->AddParticle(&pos, &up, 0.0f, (&mult), -1.0f, 1.2f, 0.6f, 0);
        } while (--count != 0);
}

// count surface particles (when the ground surface wants them) at the foot, drifting +-0.15 in x/y
// 0x5ff490
static void FootstepSurfaceParticles(CPed* p, CVector* foot, int count) {
    if (!NearCamera_5ff(p, foot))
        return;
    CFxPrtMult mult(1.0f, 1.0f, 1.0f, 0.1f, 0.15f, 0.0f, 0.15f);
    if (!gSurfaceInfos.ProducesFootDust(p->m_nContactSurface))
        return;
    for (; count > 0; count--) {
        CVector pos = *foot;
        pos.x = Jitter_5ff(0.2f, 0.1f) + pos.x;
        pos.y = Jitter_5ff(0.2f, 0.1f) + pos.y;
        CVector vel;
        vel.x = Jitter_5ff(0.3f, 0.15f);
        vel.y = Jitter_5ff(0.3f, 0.15f);
        vel.z = 0.0f;
        if (!gNoFootstepParticles)
            gFx.prt_smokeII_3_expand->AddParticle(&pos, &vel, 0.0f, (&mult), -1.0f, 1.2f, 0.6f, 0);
    }
}
// a footstep of foot (1 left, 0 right): footprint / blood / dust particles, 0x5ff2b0 / 0x5ff490 at the
// foot, the step timers when moving, and a splash in water
// 0x601650
void CPed::ApplyPedHeading() {
    if (gReplayMode != 1 && !(m_nPedFlags & 0x600) &&
        m_pedState != 0x36 && m_pedState != 0x37 && m_pedState != 0x3f)
        SetOrientation(0.0f, 0.0f, m_fCurrentRotation);
}

// 0x601700
void CPed::AddFootstepEffects(int foot, int moving) {
    if (!(m_nThirdPedFlags & 0x400) || (m_flags & 0x800000))
        return;
    CVector pos;
    if (foot)
        GetBonePosition(&pos, 0x2b, false);
    else
        GetBonePosition(&pos, 0x35, false);
    CMatrix* m = m_matrix;
    CVector up = m->up, right = m->right;
    pos.z = (float)(pos.z - 0.1f);
    CVector o = CVector((float)(up.x * 0.2f), (float)(up.y * 0.2f), (float)(0.2f * up.z));
    pos.x = o.x + pos.x;
    pos.y = pos.y + o.y;
    pos.z = o.z + pos.z;
    if ((m_nPedFlags & 0x10000000) && BloodOn()) {
        AddPermanentShadow(1, gShadowTextures[8], &pos, (float)(0.26f * up.x), (float)(up.y * 0.26f),
                        (float)(0.14f * right.x), (float)(right.y * 0.14f), 0xff, 200, 0, 0, 4.0f, 3000, 1.0f);
        if ((unsigned)m_nDeathTimeMS <= 0x14) {
            m_nPedFlags &= ~0x10000000u;
            m_nDeathTimeMS = 0;
        } else
            m_nDeathTimeMS -= 20;
    }
    if (gSurfaceInfos.LeavesFootsteps(this->m_nContactSurface)) {
        CVector* p = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
        CPlaceable* cam = &gCamera;
        CVector* c = cam->m_matrix ? &cam->m_matrix->pos : (CVector*)&cam->m_placement;
        float dx = c->x - p->x, dy = c->y - p->y;
        if (sqrtf(dy * dy + dx * dx) < 10.0f) {
            bool player = m_pedType == 0 || m_pedType == 1;
            AddPermanentShadow(1, gShadowTextures[1], &pos, (float)(-0.26f * up.x), (float)(up.y * -0.26f),
                            (float)(-0.1f * right.x), (float)(right.y * -0.1f), 0x78, 0xfa, 0xfa, 0x32, 4.0f,
                            (player ? 3000 : 0) + 2000, 1.0f);
        }
    }
    if (0.1f < gRain && !WheelEffectsInterior() && !PlayerNoRain() && !gCurrArea && !WeAreInInteriorTransition())
        FootstepDustParticles(this, &pos, 4);
    FootstepSurfaceParticles(this, &pos, 4);
    if (moving) {
        m_Wobble = TWO_PI;
        this->m_WobbleSpeed =
            (float)((m_fAnimMovingShiftX * m_fAnimMovingShiftX + m_fAnimMovingShiftY * m_fAnimMovingShiftY) * 20.0 + 0.4f);
    }
    CVector* target;
    CVector q;
    if (!(m_physicalFlags & 0x100)) {
        if (!gSurfaceInfos.IsShallowWater(this->m_nContactSurface))
            return;
        q.x = pos.x;
        q.y = pos.y;
        q.z = gF_94508c_601 + pos.z;
        CVector t;
        CVector* f = GetForward(&t);
        float k = gF_945088_601;
        q.x = f->x * k + q.x;
        q.y = q.y + f->y * k;
        q.z = k * f->z + q.z;
        target = &q;
    } else {
        CVector p = m_matrix ? m_matrix->pos : *(CVector*)&m_placement;
        float wl = (float)(p.z + 1.5);
        GetWaterLevel(p.x, p.y, wl, &wl, true, 0);
        float ts = gTimeStep;
        float dx = ts * m_vecMoveSpeed.x, dy = ts * m_vecMoveSpeed.y;
        q.x = (float)(dx * 2.0) + p.x;
        q.y = (float)(2.0 * dy) + p.y;
        q.z = wl;
        if (p.z - 0.4f <= wl)
            return;
        target = &q;
    }
    gFx.TriggerFootSplash(target);
    m_audio.AddAudioEvent(0x36, 0.0f, 1.0f, 0, 0x27, 0, 0);
}

// a footstep: player loudness event, footstep sound (0x36 left / 0x37 right) and 0x601700; the fat
// stats (record +0x820) walk with other sounds (0x38 / 0x39); landing (task 0xf2) also steps
// 0x601ba0
void CPed::ProcessFootsteps() {
    CAEPedAudioEntity* au = &m_audio;
    CAnimBlendAssociation* a = (CAnimBlendAssociation*)GetAnimHierarchy(m_rwObject);
    float sumWalk = 0.0f, sumOther = 0.0f;
    CAnimBlendAssociation* walk = 0;
    char idleId = 0;
    int id0 = a->animId;
    if (id0 == 0 || id0 == 1 || id0 == 2)
        idleId = 1;
    bool fat = m_pedStats == &gPedStats[40];
    if ((m_nPedFlags & 0x10000000) && m_nDeathTimeMS && (unsigned)m_nDeathTimeMS < 300) {
        if (--m_nDeathTimeMS == 0)
            m_nPedFlags &= ~0x10000000u;
    }
    if (!(m_nPedFlags & 1))
        return;
    do {
        unsigned short fl = a->flags;
        if ((fl >> 8) & 1) {
            walk = a;
            sumWalk = a->blendAmount + sumWalk;
        } else if (!((fl >> 10) & 1) && a->animId != 0xdf && (((unsigned char)fl >> 4) & 1 || !(m_nPedFlags & 0x4000000)))
            sumOther = a->blendAmount + sumOther;
        a = GetNextAnim(a);
    } while (a);
    if (!walk || !(0.5f < sumWalk) || !(1.0f > sumOther))
        goto land;
    {
        float len = walk->hier->totalTime;
        float t1 = (float)(len * 0.0666666701436f);
        float t2 = (float)(len * 0.5 + t1);
        unsigned crouch = (m_nPedFlags >> 26) & 1;
        if (crouch) {
            t1 = (float)(t1 + 0.2000000029802f);
            t2 = (float)(0.2000000029802f + t2);
        }
        float cur = walk->currentTime, step = walk->timeStep;
        if (fat) {
            float thr = walk->animId == 0 ? 0.53333336f : 0.33333334f;
            float k;
            switch (gSurfaceInfos.GetAdhesionGroup(this->m_nContactSurface)) {
                case CSurfaceEntry::ADHESION_LOOSE:
                    if (rand() & 0x7f) {
                        m_fAnimMovingShiftLocalX = (float)(m_fAnimMovingShiftLocalX * 0.5);
                        m_fAnimMovingShiftLocalY = (float)(0.5 * m_fAnimMovingShiftLocalY);
                    }
                    k = 0.5f;
                    break;
                case CSurfaceEntry::ADHESION_SAND:
                    if (rand() & 0x3f) {
                        m_fAnimMovingShiftLocalX = (float)(m_fAnimMovingShiftLocalX * 0.2000000029802f);
                        m_fAnimMovingShiftLocalY = (float)(0.2000000029802f * m_fAnimMovingShiftLocalY);
                    }
                    k = 0.2f;
                    break;
                case CSurfaceEntry::ADHESION_WET:
                    m_fAnimMovingShiftLocalX = (float)(m_fAnimMovingShiftLocalX * 0.3000000119209f);
                    m_fAnimMovingShiftLocalY = (float)(0.3000000119209f * m_fAnimMovingShiftLocalY);
                    k = 0.2f;
                    break;
                default:
                    k = 1.0f;
            }
            if (!(0.2000000029802f < k))
                goto land;
            // the event body is written out per branch: the original repeats it for 0x38 and 0x39
            if (0.0f < cur && !(cur - step > 0.0)) {
                if (this->m_audio.m_bCanAddEvent) {
                    float v = walk->animId == 0 ? 0.75f : 1.0f;
                    float r = log10(v);
                    r = (float)(r * 20.0);
                    au->AddAudioEvent(0x38, r, v, 0, 0, 0, 0);
                }
            } else if (thr < cur && !(cur - step > thr)) {
                if (this->m_audio.m_bCanAddEvent) {
                    float v = walk->animId == 0 ? 0.75f : 1.0f;
                    float r = log10(v);
                    r = (float)(r * 20.0);
                    au->AddAudioEvent(0x39, r, v, 0, 0, 0, 0);
                }
            } else
                goto land;
            goto land;
        }
        int foot;
        if (!(cur < t1) && cur - step < t1) {
            foot = 1;
            if (IsPlayer() && m_playerData) {
                bool b = m_playerData->m_pPedClothesDesc->HasBalaclava();
                int ms = m_nMoveState;
                float loud;
                bool ev = false;
                if (ms >= 5 && ms <= 6) {
                    float f14 = m_playerData->m_fMoveBlendRatio;
                    if (!(2.0f > f14)) {
                        loud = b ? 55.0f : 45.0f;
                        ev = true;
                    } else if (b && 1.1f < f14) {
                        loud = (float)((f14 - 1.0) * 20.0 + 30.0);
                        ev = 0.0f < loud;
                    } else if (1.5f < f14) {
                        loud = (float)((f14 - 1.0) * 15.0 + 30.0);
                        ev = 0.0f < loud;
                    }
                } else if (ms == 7) {
                    loud = b ? 65.0f : 55.0f;
                    ev = true;
                }
                if (ev) {
                    CVector zero = CVector(0.0f, 0.0f, 0.0f);
                    CEventSoundQuiet e(this, loud, -1, &zero);
                    GetEventGlobalGroup()->Add(&e, false);
                }
            }
        } else if (!(t2 > cur) && cur - step < t2)
            foot = 0;
        else
            goto land;
        float s1 = 0.0f, s2;
        if (m_nPedFlags & 0x4000000) {
            s1 = -18.0f;
            s2 = 0.8f;
        } else {
            switch (m_nMoveState) {
                case 6:
                    s1 = -6.0f;
                    s2 = 1.1f;
                    break;
                case 7: s2 = 1.2f; break;
                default:
                    s1 = -12.0f;
                    s2 = 0.9f;
                    break;
            }
            if (m_animGroup == 0x45) {
                s1 = (float)(s1 - 6.0);
                s2 = (float)(s2 - 0.1000000014901f);
            }
        }
        // written out per foot: the original repeats the event and the effect for 0x36 and 0x37
        if (foot) {
            if (this->m_audio.m_bCanAddEvent)
                au->AddAudioEvent(0x36, s1, s2, 0, 0, 0, 0);
            AddFootstepEffects(1, idleId);
        } else {
            if (this->m_audio.m_bCanAddEvent)
                au->AddAudioEvent(0x37, s1, s2, 0, 0, 0, 0);
            AddFootstepEffects(0, idleId);
        }
    }
land:
    if (m_nPedFlags & 0x400) {
        CTask* t = (&m_intelligence->m_TaskMgr)->GetSimplestActiveTask();
        if (t->GetTaskType() == 0xf2) {
            if (((CTaskSimpleLand*)t)->RightFootLanded())
                AddFootstepEffects(0, 1);
            else if (((CTaskSimpleLand*)t)->LeftFootLanded())
                AddFootstepEffects(1, 1);
        }
    }
}

// the held weapon clump of model (frame "gunflash"); a player with a molotov (0x12, model 0x158) also
// gets the molotov_flame effect on bone 0x18
// 0x602290
void CPed::AddWeaponModel(int model) {
    if (model == -1 || m_weapons[m_currentWeaponSlot].field_15)
        return;
    CBaseModelInfo* mi = gModelInfos[model];
    if (m_pWeaponObject)
        RemoveWeaponModel(-1);
    m_pWeaponObject = mi->CreateInstance();
    if (m_pWeaponObject)
        m_pGunflashObject = GetFrameFromName(m_pWeaponObject, "gunflash");
    else
        m_pGunflashObject = 0;
    mi->AddRef();
    m_nWeaponModelId = model;
    if (m_pedType != 0 && m_pedType != 1)
        return;
    CWeapon* w = &m_weapons[m_currentWeaponSlot];
    if (w->type != 0x12 || model != 0x158 || w->m_pFxSystem)
        return;
    void* h = GetAnimHierarchyFromSkinClump(m_rwObject);
    int bone = RpHAnimIDGetIndex((RpHAnimHierarchy*)h, 0x18);
    RwMatrix* mats = RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy*)h);
    CVector pos;
    pos.x = pos.y = pos.z = 0.0f;
    w->m_pFxSystem = gFxManager.CreateFxSystemByName("molotov_flame", &pos, (mats + bone), false);
    if (w->m_pFxSystem) {
        w->m_pFxSystem->SetLocalParticles(1);
        w->m_pFxSystem->CopyParentMatrix();
        w->m_pFxSystem->Play();
    }
}

// makes slot current: the old weapon's clump dropped, the new one's created; the player data's +0x20
// follows (the original returns no value; callers ignore it)
// 0x6025c0
void CPed::SetCurrentWeaponSlot(int slot) {
    if (slot == -1)
        return;
    if (m_weapons[m_currentWeaponSlot].type)
        RemoveWeaponModel(GetWeaponInfo(m_weapons[m_currentWeaponSlot].type, 1)->model);
    m_currentWeaponSlot = (char)slot;
    if (m_playerData)
        m_playerData->m_nChosenWeapon = (char)slot;
    if (m_weapons[slot].type) {
        int currentWeapon = m_weapons[m_currentWeaponSlot].type;
        CWeaponInfo* info = GetWeaponInfo(currentWeapon, 1);
        AddWeaponModel(info->model);
    }
}

// 0x6023d0
void CPed::TakeOffGoggles() {
    CWeapon* weapon = &m_weapons[GetWeaponInfo(0x2d, 1)->slot];
    if (weapon && (weapon->type == 0x2d || weapon->type == 0x2c)) {
        int model = GetWeaponInfo(weapon->type, 1)->model;
        RemoveHeadClump();
        weapon->field_15 = 0;
        if (weapon == &m_weapons[m_currentWeaponSlot])
            AddWeaponModel(model);
    }
}

// gives the ped a weapon: same type adds ammo (max 99999), else the slot's old weapon is replaced
// (ammo kept for slots 3-5); returns the slot
// 0x602450
int CPed::GiveWeapon(int type, int ammo, int unused) {
#define W m_weapons
    int slot = GetWeaponInfo(type, 1)->slot;
    if (W[slot].type == type) {
        if (slot == 10)
            return 10;
        W[slot].total += ammo;
        int t = W[slot].total;
        if (t >= 99999)
            t = 99999;
        W[slot].total = t;
        W[slot].Reload(this);
        if (W[slot].state == 3 && W[slot].total > 0)
            W[slot].state = 0;
    } else {
        if (W[slot].type) {
            if (slot == 3 || slot == 4 || slot == 5)
                ammo += W[slot].total;
            RemoveWeaponModel(GetWeaponInfo(W[slot].type, 1)->model);
            int newSlot = GetWeaponInfo(type, 1)->slot;
            if (newSlot == GetWeaponInfo(0x2d, 1)->slot)
                RemoveHeadClump();
            W[slot].Shutdown();
        }
        W[slot].Initialise(type, ammo, this);
        if (slot == m_currentWeaponSlot && !(m_nPedFlags & 0x100)) {
            int active = W[m_currentWeaponSlot].type;
            CWeaponInfo* info = GetWeaponInfo(active, 1);
            AddWeaponModel(info->model);
        }
    }
    if (W[slot].state != 3)
        W[slot].state = 0;
    return slot;
#undef W
}

// 0x602660
void CPed::SetCurrentWeapon(int type) {
    int slot = GetWeaponInfo(type, 1)->slot;
    SetCurrentWeaponSlot(slot);
}

// 0x602690
void CPed::RemoveWeapon(int type) {
    int slot = GetWeaponInfo(type, 1)->slot;
    if (slot != -1) {
        CWeapon* weapon = &m_weapons[slot];
        if (weapon->type == type) {
            if (m_currentWeaponSlot == slot) {
                CWeaponInfo* info = GetWeaponInfo(0, 1);
                SetCurrentWeaponSlot(info->slot);
            }
            weapon->Shutdown();
            if (type == 0x2c || type == 0x2d)
                RemoveHeadClump();
        }
    }
}

// all weapons removed: held clump dropped, every slot shut down, the unarmed slot made current
// 0x602710
void CPed::RemoveAllWeapons() {
    RemoveWeaponModel(-1);
    RemoveHeadClump();
    for (int i = 0; i < 13; i++)
        m_weapons[i].Shutdown();
    SetCurrentWeaponSlot(GetWeaponInfo(0, 1)->slot);
}

// entering a vehicle (player data +0x34 |= 0x800): a player may keep a drive-by weapon (slot 4 types
// 0x1c/0x20, 0x1d unless a0 is 1; else with a0 1 the slot 2 one); the others drop the held clump
// 0x602760
void CPed::RemoveWeaponWhenEnteringVehicle(int a0) {
    if (m_playerData)
        m_playerData->m_nPlayerFlags |= 0x800;
    if (m_nSavedWeapon != 0x37)
        return;
    int slot;
    if ((m_pedType == 0 || m_pedType == 1) && ((CPlayerPed*)this)->GetPlayerInfoForThisPlayerPed()->m_bCanDoDriveBy) {
        int t = m_weapons[4].type;
        if (t == 0x1c || t == 0x20 || (a0 != 1 && t == 0x1d)) {
            if (m_weapons[4].total > 0) {
                slot = 4;
                goto give;
            }
        }
        if (a0 == 1 && m_weapons[3].type == 0x1a && m_weapons[3].total > 0) {
            slot = 2; // sic: also for the slot 3 weapon
            goto give;
        }
        if (a0 == 1 && m_weapons[2].type == 0x16 && m_weapons[2].total > 0) {
            slot = 2;
            goto give;
        }
    }
    RemoveWeaponModel(GetWeaponInfo(m_weapons[m_currentWeaponSlot].type, 1)->model);
    return;
give:
    if (m_nSavedWeapon == 0x37)
        m_nSavedWeapon = m_weapons[m_currentWeaponSlot].type;
    int currentSlot = GetWeaponInfo(m_weapons[slot].type, 1)->slot;
    SetCurrentWeaponSlot(currentSlot);
}

// 0x602890
void CPed::RestoreSavedWeapon() {
    CPed* ped = this;
    if (ped->m_playerData)
        ped->m_playerData->m_nPlayerFlags &= ~0x800u;
    if (ped->m_pedType == 0 || ped->m_pedType == 1) {
        int saved = ped->m_nSavedWeapon;
        if (saved != 0x37) {
            ped->SetCurrentWeaponSlot(GetWeaponInfo(saved, 1)->slot);
            ped->m_nSavedWeapon = 0x37;
            return;
        }
    }
    int type = ped->m_weapons[ped->m_currentWeaponSlot].type;
    ped->AddWeaponModel(GetWeaponInfo(type, 1)->model);
}

// 0x602910
void CPed::SaveWeaponAndSelectUnarmed() {
    m_nSavedWeapon = m_weapons[m_currentWeaponSlot].type;
    SetCurrentWeaponSlot(0);
}

// 0x602940
void CPed::RestoreSavedWeaponSlot() {
    if (m_nSavedWeapon != 0x37) {
        SetCurrentWeaponSlot(GetWeaponInfo(m_nSavedWeapon, 1)->slot);
        m_nSavedWeapon = 0x37;
    }
}

// 0x602970
unsigned char CPed::GetCurrentWeaponSkill() { return GetWeaponSkill(m_weapons[m_currentWeaponSlot].type); }

static CVector* Pos_6029(CPlaceable* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
static __forceinline float RandAround_6029(float k, float c) { // in [1 - k c, 1 + k c]; the original inlines it (9 rand calls at 0x602990)
    float lo = 1.0f - k * c, hi = k * c + 1.0f;
    float r = (float)(rand() / 32767.0);
    return (hi - lo) * r + lo;
}
static void ScaleBone_6029(void* hier, int bone, CVector* s) {
    int i = RpHAnimIDGetIndex((RpHAnimHierarchy*)hier, bone);
    RwMatrixScale(RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy*)hier) + i, (RwV3d*)s, rwCOMBINEPRECONCAT);
}
static void RotateBone_6029(void* hier, int bone, CVector* axis, float a, int combine) {
    int i = RpHAnimIDGetIndex((RpHAnimHierarchy*)hier, bone);
    RwMatrixRotate(RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy*)hier) + i, (RwV3d*)axis, a, (RwOpCombineType)combine);
}
// per-frame pre-render: the attractor / script tasks' pre-render hooks, the head look-at (0x61a140),
// the anim hierarchy, the minigun barrel spin, real-time or static shadow, wobble scales of the
// skeleton when shaken by a nearby explosion or a moving boat, the body armour vest's flattening, the
// hit recoil (+0x758) and the camera shake twitch, blood from a wounded head, water splashes from the
// player's collision spheres when standing in shallow water, a fire's smoke and the car's lighting
// 0x602990
void CPed::DoPreRender() {
    CPed* p = this; // only for DoShadowThisFrame(char*) (0x7462e0, RealTimeShadow.cpp)
    CPedIntelligence* intel = m_intelligence;
    if (intel->GetTaskSwim()) {
        ((CTaskSimpleSwim*)m_intelligence->GetTaskSwim())->ApplyRollAndPitch(this);
        this->m_pedIK.m_flags &= ~8u;
    } else if (m_intelligence->GetTaskJetPack()) {
        ((CTaskSimpleJetPack*)m_intelligence->GetTaskJetPack())->ApplyRollAndPitch(this);
        this->m_pedIK.m_flags &= ~8u;
    }
    if (m_intelligence->GetTaskInAir()) {
        ((CTaskSimpleInAir*)m_intelligence->GetTaskInAir())->ApplyRollAndPitch(this);
        this->m_pedIK.m_flags &= ~8u;
    } else if ((this->m_pedIK.m_flags >> 3 & 1) || (this->m_pedType != 0 && this->m_pedType != 1 && this->m_pedIK.m_fSlopePitch != 0.0f)) {
        m_pedIK.PitchForSlope();
    }
    this->m_nThirdPedFlags |= 0x400;
    UpdateRpHAnim();
    RwObject* clump4f4 = (RwObject*)this->m_pWeaponObject;
    if (!CTimer::bSkipProcessThisFrame && clump4f4 && m_playerData && m_weapons[m_currentWeaponSlot].type == 0x26) {
        RwFrame* f = (RwFrame*)GetFrameFromName(((void*)clump4f4), "minigun2");
        if (f) {
            float a = (float)(m_playerData->m_fGunSpinSpeed * gTimeStep * 180.0 / PI);
            RwMatrixRotate(&f->modelling, (RwV3d*)&gAxisX, a, rwCOMBINEPRECONCAT);
        }
    }
    if ((m_flags & 0x80) && (short)gCurColours.field_48_32) {
        char task2bd = 0, inCarTask = 0;
        CTask* t2bd = 0;
        CTaskManager* tm = &m_intelligence->m_TaskMgr;
        if (this->m_nPedFlags & 0x100) {
            if (tm->FindActiveTaskByType(0x2c0))
                inCarTask = 1;
            else if ((&m_intelligence->m_TaskMgr)->FindActiveTaskByType(0x2bf))
                inCarTask = 1;
        } else {
            t2bd = tm->FindActiveTaskByType(0x2bd);
            if (t2bd)
                task2bd = 1;
        }
        bool realTime = gFx.GetFxQuality() == 3 || (gFx.GetFxQuality() == 2 && this->m_pedType == 0);
        bool doStatic = true;
        if (realTime) {
            CVector b;
            GetBonePosition(&b, 0, false);
            CVector* c = Pos_6029(&gCamera);
            float d2 = (b.y - c->y) * (b.y - c->y) + (b.x - c->x) * (b.x - c->x);
            if (gRtShadowRange2 < d2 || (m_physicalFlags & 0x100)) {
                doStatic = false;
            } else {
                char bl = 1;
                if (this->m_nPedFlags & 0x100) {
                    bl = 0;
                    CVehicle* v = this->m_pVehicle;
                    if (v) {
                        int k = v->m_nVehicleSubType;
                        if (k == 10 || k == 9 || k == 2)
                            bl = 1;
                    }
                }
                if (task2bd) {
                    bl = 0;
                    CVehicle* v = ((CTaskComplexEnterCar*)t2bd)->m_Car; // task 0x2bd (CTaskComplexEnterCarAsDriver) has its car at +0xc
                    if (v) {
                        int k = v->m_nVehicleSubType;
                        if (k == 10 || k == 9 || k == 2)
                            bl = 1;
                    }
                }
                GetBonePosition(&b, 3, false);
                bool sel;
                if (IsAlive() && !(Pos_6029(this)->z - 0.20000000298023224 > b.z))
                    sel = bl != 0;
                else
                    sel = (this->m_nPedFlags & 0x4000000) != 0;
                if (!sel) {
                    doStatic = false;
                } else {
                    gRealTimeShadows.DoShadowThisFrame((CPhysical*)p);
                    if (m_shadow)
                        doStatic = false;
                }
            }
        }
        if (doStatic && (!(this->m_nPedFlags & 0x100) || inCarTask)) {
            int i = gTimeCycleIndex;
            StoreShadowForPedObject((CEntity*)this, gShadowDisplacementX[i], gShadowDisplacementY[i], gShadowFrontX[i], gShadowFrontY[i],
                        gShadowSideX[i], gShadowSideY[i]);
        }
    }
    if (this->m_modelIndex == 0) {
        FixClumpTwistBones(m_rwObject);
        m_flags |= 0x800000;
    }
    void* hier = GetAnimHierarchyFromSkinClump(m_rwObject);
    float wobble = 1.0f;
    char nearBlast = 0, onBoat = 0;
    if (this->m_pedType == 0 || this->m_pedType == 1) {
        CVector pos = *Pos_6029(this);
        if (FindWindModifier(pos, &wobble, &wobble) && !PlayerNoRain())
            nearBlast = 1;
    }
    if (m_pedState == 0x32) {
        CVehicle* v = this->m_pVehicle;
        if (v) {
            if (v->m_nVehicleType == 9 || (v->m_nVehicleType == 0 && v->IsOpenTopCar()))
                onBoat = 1;
        }
    }
    bool vest = false;
    if (m_playerData) {
        unsigned a = (unsigned)m_playerData->m_pPedClothesDesc->field_0[0];
        if (a == HashKeyUpper("vest"))
            vest = true;
        else if ((unsigned)m_playerData->m_pPedClothesDesc->field_0[0] == HashKeyUpper("torso"))
            vest = true;
    }
    if (!vest && (nearBlast || onBoat)) {
        float c = 0.0f;
        if (onBoat) {
            CVehicle* v = this->m_pVehicle;
            CMatrix* m = v->m_matrix;
            c = v->m_vecMoveSpeed.y * m->up.y + v->m_vecMoveSpeed.x * m->up.x + v->m_vecMoveSpeed.z * m->up.z;
        }
        if (nearBlast) {
            float d = fabs(wobble - 1.0f);
            if (c < d)
                c = d;
        }
        CVector s;
        s.x = RandAround_6029(gF_9441a0_6029, c);
        s.y = RandAround_6029(gF_9441a0_6029, c);
        s.z = RandAround_6029(gF_9441a0_6029, c);
        ScaleBone_6029(hier, 4, &s);
        s.x = RandAround_6029(gF_9441a4_6029, c);
        s.y = RandAround_6029(gF_9441a4_6029, c);
        s.z = RandAround_6029(gF_9441a4_6029, c);
        ScaleBone_6029(hier, 0x1f, &s);
        ScaleBone_6029(hier, 0x15, &s);
        if (onBoat || !m_intelligence->GetTaskJetPack())
            ScaleBone_6029(hier, 3, &s);
        s.x = RandAround_6029(gF_9441a8_6029, c);
        s.y = RandAround_6029(gF_9441a8_6029, c);
        s.z = RandAround_6029(gF_9441a8_6029, c);
        ScaleBone_6029(hier, 0x20, &s);
        ScaleBone_6029(hier, 0x16, &s);
    }
    if ((this->m_nPedFlags & 0x8000) && m_nBodypartToRemove == 2) {
        CVector z0 = CVector(0.0f, 0.0f, 0.0f);
        ScaleBone_6029(hier, 5, &z0);
        ScaleBone_6029(hier, 8, &z0);
        ScaleBone_6029(hier, 6, &z0);
        ScaleBone_6029(hier, 7, &z0);
    }
    CVector axisZ = CVector(0.0f, 0.0f, 1.0f);
    if (m_Wobble > 0.0f) {
        float a = -sin(m_Wobble) * gF_945090_6029;
        m_Wobble = m_Wobble - this->m_WobbleSpeed * gTimeStep;
        if (this->m_pedType != 0 && this->m_pedType != 1) {
            RotateBone_6029(hier, 0x12e, &axisZ, a, 1);
            RotateBone_6029(hier, 0x12d, &axisZ, a, 1);
        }
        RotateBone_6029(hier, 0xc9, &axisZ, a, 1);
    }
    if (gEarthquake > 0.0f) {
        float lo = -gEarthquake, hi = gEarthquake;
        float r = (float)(rand() / 32767.0);
        float a = (float)(((hi - lo) * r + lo) * 0.0024999999441206455);
        // the original unrolls these eleven bone rotations (0x6032c7 onward, ten more sites than a loop)
        RotateBone_6029(hier, 0x2a, &axisZ, a, 2);
        RotateBone_6029(hier, 0x34, &axisZ, a, 2);
        RotateBone_6029(hier, 0x21, &axisZ, a, 2);
        RotateBone_6029(hier, 0x17, &axisZ, a, 2);
        RotateBone_6029(hier, 0x20, &axisZ, a, 2);
        RotateBone_6029(hier, 0x16, &axisZ, a, 2);
        RotateBone_6029(hier, 0x2b, &axisZ, a, 2);
        RotateBone_6029(hier, 0x35, &axisZ, a, 2);
        RotateBone_6029(hier, 0x22, &axisZ, a, 2);
        RotateBone_6029(hier, 0x18, &axisZ, a, 2);
        RotateBone_6029(hier, 5, &axisZ, a, 2);
    }
    if ((this->m_nPedFlags & 0x8000) && m_nBodypartToRemove == 2 && m_pedState != 0x37 && !(m_nFourthPedFlags & 0x20) && (CTimer::m_FrameCounter & 7) > 3) {
        void* h = GetAnimHierarchyFromSkinClump(m_rwObject);
        int i = RpHAnimIDGetIndex((RpHAnimHierarchy*)h, 5);
        RwMatrix* bm = RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy*)h) + i;
        CVector bp = CVector(bm->pos.x, bm->pos.y, bm->pos.z);
        CVector dir;
        dir.y = (float)(m_matrix->at.y * 0.6000000238418579);
        dir.z = (float)(m_matrix->at.z * 0.6000000238418579);
        dir.x = (float)(0.6000000238418579 * m_matrix->at.x);
        gFx.AddBlood(&bp, &dir, 0x10, m_fContactSurfaceBrightness);
    }
    if (0.30000001192092896 < gRain && gCamera.SoundDistUp > 15.0 && !(this->m_nPedFlags & 0x100) && !gCurrArea && Pos_6029(this)->z < 900.0 && !WheelEffectsInterior()) {
        CVector* c = Pos_6029(&gCamera);
        CVector* me = Pos_6029(this);
        CVector d = CVector(c->x - me->x, c->y - me->y, c->z - me->z);
        if (d.Magnitude() < 25.0) {
            CBaseModelInfo* mi = gModelInfos[this->m_modelIndex];
            ((CPedModelInfo*)mi)->AnimatePedColModelSkinnedWorld(m_rwObject);
            CColModel* col = ((CPedModelInfo*)mi)->m_pHitColModel;
            bool still = true;
            CVector sp = *FindPlayerSpeed(-1);
            if (fabs(sp.x) > 0.05000000074505806 || fabs(sp.y) > 0.05000000074505806 || m_pedState == 0x2a || m_pedState == 0x36 || m_pedState == 0x37 || m_pedState == 0x10 || m_pedState == 0x11 || !this->IsPedHeadAbovePos(0.3f) || GetAssociation(m_rwObject, 10))
                still = false;
            CColData* cd = col->m_pColData;
            if (still && (short)cd->m_nNumSpheres > 0) {
                int n = (short)cd->m_nNumSpheres;
                for (int k = 0; k < n; k++) {
                    CColSphere* sph = &cd->m_pSpheres[k];
                    unsigned char piece = sph->m_Surface.m_nPiece;
                    if (piece < 5 || (piece > 6 && piece != 9))
                        continue;
                    CFxPrtMult mult(1.0f, 1.0f, 1.0f, 0.35f, 0.01f, 0.0f, 0.03f);
                    CVector pp = sph->m_center;
                    pp.x = RandomFloat(-0.08f, 0.08f) + pp.x;
                    pp.y = RandomFloat(-0.08f, 0.08f) + pp.y;
                    pp.z = (float)(sph->m_radius * 0.75 + pp.z);
                    CVector vel = CVector((float)(sp.x * 50.0), (float)(sp.y * 50.0), (float)(50.0 * sp.z));
                    gFx.prt_splash->AddParticle(&pp, &vel, 0.0f, (&mult), -1.0f, 1.2f, 0.6f, 0);
                }
            }
        }
    }
    if (m_playerData && (char)m_playerData->m_nWetness > 0 && (unsigned char)(char)m_playerData->m_nWaterCoverPerc < 0x1e) {
        CFxPrtMult mult(1.0f, 1.0f, 1.0f, 0.2f, 0.15f, 0.0f, 0.1f);
        CVector pp = *Pos_6029(this);
        pp.x = (float)((float)(rand() / 32767.0) * 0.6000000238418579 - 0.30000001192092896) + pp.x;
        pp.y = (float)((float)(rand() / 32767.0) * 0.6000000238418579 - 0.30000001192092896) + pp.y;
        pp.z = (float)((float)(rand() / 32767.0) * 1.0000000149011612 - 0.800000011920929) + pp.z;
        CVector vel = CVector(0.0f, 0.0f, 0.0f);
        mult.m_mult[3] = (float)((char)m_playerData->m_nWetness / 100.0 * mult.m_mult[3]);
        gFx.prt_watersplash->AddParticle(&pp, &vel, 0.0f, (&mult), -1.0f, 1.2f, 0.6f, 0);
    }
    if ((this->m_nPedFlags & 0x100) && this->m_pVehicle)
        m_fContactSurfaceBrightness = this->m_pVehicle->m_fContactSurfaceBrightness;
}

// slot 18 (render): unless flagged (+0x474 bit 1) or culled (a passenger seen from beyond the vehicle's
// LOD distance), the entity render (wrapped by 0x7404e0 / 0x7405d0 when 0x742760), the weapon (0x5fb5d0
// via 0x600940), the head-attached clump (+0x4fc at bone 5) and the 0x517 task's 0x6ab620; render
// state 0x1e kept for ped types 0 / 1
// 0x603ae0
void CPed::Render() {
    int saved = 1;
    int type = this->m_pedType;
    if (type == 0 || type == 1) {
        gRwEngineInstance->dOpenDevice.fpRenderStateGet(0x1e, &saved);
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(0x1e, (void*)1);
    }
    if (m_nThirdPedFlags & 2)
        return;
    if (!(m_flags & 0x80) && (!gRenderingMirror || gMirrorsOn == 2))
        return;
    if ((m_nPedFlags & 0x100) && this->m_pVehicle && !m_intelligence->GetTaskManager()->FindActiveTaskByType(0x2c0) && !m_intelligence->GetTaskManager()->FindActiveTaskByType(0x338)) {
        if (!(m_nPedFlags & 0x2000))
            return;
        CVehicle* veh = this->m_pVehicle;
        int vt = veh->m_nVehicleType;
        if (vt != 9 && veh->m_nVehicleSubType != 2 && !IsPlayer()) {
            CVector* me = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
            CVector* cam = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
            CVector d;
            d.x = cam->x - me->x;
            d.y = cam->y - me->y;
            d.z = cam->z - me->z;
            float d2 = d.MagnitudeSqr();
            double lod = gCamera.LODDistMultiplier;
            if (vt == 5)
                lod = lod * 40.0;
            else
                lod = lod * 25.0;
            if (d2 > lod * lod)
                return;
        }
    }
    if (PickupSpecialCoronaZone()) {
        InfraredPedColour(this);
        NightVisionSetLights();
        CEntity::Render();
        InfraredSetLights();
    } else {
        CEntity::Render();
    }
    bool showWeapon = true;
    if (m_playerData && !(m_playerData->m_nPlayerFlags & 0x1000))
        showWeapon = false;
    if (m_pWeaponObject && showWeapon && (!(m_physicalFlags & 0x100) || !m_intelligence->GetTaskSwim()) && !m_intelligence->GetTaskHold(0)) {
        AddWeaponPedForPC(this);
        if (this->m_nWeaponGunflashAlphaMP1 > 0 || this->m_nWeaponGunflashAlphaMP2 > 0)
            ResetGunFlashAlpha();
    }
    if (this->m_pGogglesObject) {
        void* h = GetAnimHierarchyFromSkinClump(this->m_rwObject);
        int i = RpHAnimIDGetIndex((RpHAnimHierarchy*)h, 5);
        RwMatrix* mats = RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy*)h) + i;
        RwFrame* frame = ((RwObject*)this->m_pGogglesObject)->parent;
        frame->modelling = *mats; // the 16 words of the bone's matrix (0x40 bytes), as before
        CVector v;
        v.x = 0.0f;
        v.y = 0.084f;
        v.z = 0.0f;
        RwV3dTransformPoints(&v, &v, 1, mats);
        frame->modelling.pos = v;
        RwFrameUpdateObjects(frame);
        RpClumpRender((RpClump*)this->m_pGogglesObject);
    }
    if (m_intelligence->GetTaskJetPack())
        ((CTaskSimpleJetPack*)m_intelligence->GetTaskJetPack())->RenderJetPack(this);
    m_nThirdPedFlags |= 0x20000000;
    type = this->m_pedType;
    if (type == 0 || type == 1)
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(0x1e, (void*)(intptr_t)saved);
}

// 0x603e00
void CPed::SetLook(float a0) {
    if (!(m_nPedFlags & 1536) && m_pedState != 54 && m_pedState != 55 && m_pedState != 63) {
        m_pedState = 3;
        if (m_nLookTime < gTimeMs) {
            m_fLookDirection = a0;
            m_nPedFlags = m_nPedFlags & -9 | 4;
            if (m_pLookTarget) {
                m_pLookTarget->CleanUpOldReference(&m_pLookTarget);
            }
            m_pLookTarget = 0;
            m_nLookTime = 0;
            if (m_pedState != 50 && m_pedState != 58 && !(m_nPedFlags & 0x4000000)) {
                m_pedIK.m_flags &= 0xfffffffd;
            }
            return;
        } else {
            return;
        }
    } else {
        return;
    }
}

// leaves the vehicle the ped is in (driver or passenger); mission peds (created by 2) go to state 0x37
// 0x603eb0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CPed::SetLookEntity(CEntity* param_2) {
    CPed* param_1 = this;
    CEntity** puVar1;
    int iVar2;

    if (((((this->m_nPedFlags & 0x600) == 0) &&
          (iVar2 = this->m_pedState, iVar2 != 0x36)) &&
         (iVar2 != 0x37)) &&
        (iVar2 != 0x3f &&
          ((this->m_pedState = 2), this->m_nLookTime < gTimeMs))) {
        this->m_nPedFlags = this->m_nPedFlags & 0xfffffff7 | 4;
        puVar1 = &this->m_pLookTarget;
        if (this->m_pLookTarget != 0) {
            this->m_pLookTarget->CleanUpOldReference(&this->m_pLookTarget);
        }
        *puVar1 = (CEntity*)(uintptr_t)(intptr_t)param_2;
        ((CEntity*)(uintptr_t)(intptr_t)param_2)->RegisterReference(puVar1);
        this->m_fLookDirection = 999999.0f;
        this->m_nLookTime = 0;
        if (((this->m_pedState != 0x32) && (this->m_pedState != 0x3a)) &&
            ((this->m_nPedFlags & 0x4000000) == 0)) {
            this->m_pedIK.m_flags = this->m_pedIK.m_flags & 0xfffffffd;
        }
    }
    return;
}

// 0x603f80
bool IsPedPoolPointerValid(CPed* ped) {
    return gPedPool->IsValidPointer(ped);
}

// 0x603fc0
void CPed::MarkForRemoval() {
    m_flags |= 0x800;
    if (!(m_nPedFlags & 0x100))
        return;
    CVehicle* veh = m_pVehicle;
    if (!veh)
        return;
    if (veh->m_driver == this) {
        if (veh->m_driver)
            veh->m_driver->CleanUpOldReference((CEntity**)&veh->m_driver);
        m_pVehicle->m_driver = 0;
        if (m_pedType == 0 || m_pedType == 1) {
            if ((m_pVehicle->m_typeStatus & 0xf8) != 0x28)
                m_pVehicle->m_typeStatus = (char)m_pVehicle->m_typeStatus & 7 | 0x20;
        }
    } else
        veh->RemovePassenger(this);
    m_nPedFlags &= ~0x100u;
    if (IsVehiclePointerValid(m_pVehicle) && m_pVehicle)
        ((CEntity*)m_pVehicle)->CleanUpOldReference((CEntity**)&m_pVehicle);
    m_pVehicle = (CVehicle*)(intptr_t)0;
    if (m_createdBy == 2) {
        if (m_pCoverPoint) {
            m_pCoverPoint->ReleaseCoverPointForPed(this);
            m_pCoverPoint = 0;
        }
        if (m_nThirdPedFlags & 0x2000) {
            int idx = gPedPool->GetIndex(this);
            ClearBlip(2, (idx << 8) + gPedPool->GetFlagsByte(idx));
        }
        m_pedState = 0x37;
        return;
    }
    m_pedState = 0;
}

// CPed ctor: physical base, audio entities, weapons, flags, ped type's acquaintances, intelligence
// and its default tasks (non-player peds hate the player when 0x9e0c67). The member objects
// (audio entities, +0x50c, weapons) are constructed before the body, in offset order as in the original.

// 0x6040f0
CEntity* CPed::AttachPedToEntity(CEntity* entity, CVector offset, int heading, float angle, int weapon) {
    if (!entity)
        return 0;
    if (m_nPedFlags & 0x100)
        return 0;
    m_attachedTo = entity;
    entity->RegisterReference((&m_attachedTo));
    m_attachHeadingRange = angle;
    m_attachOffset = offset;
    m_attachType = (short)heading;
    int pedType = m_pedType;
    if (pedType == 0 || pedType == 1) {
        m_flags &= ~1u;
    } else if ((entity->m_typeStatus & 7) == 2) {
        this->m_ignoredCollisionEntity = entity;
    }
    if (m_nSavedWeapon == 0x37) {
        CWeapon* cur = &m_weapons[(int)m_currentWeaponSlot];
        m_nSavedWeapon = cur->type;
        m_attachSavedAmmo = cur->total;
    }
    if (pedType != 0 && pedType != 1) {
        GiveWeapon(weapon, 30000, 1);
        CWeaponInfo* info = GetWeaponInfo(weapon, 1);
        SetCurrentWeaponSlot(info->slot);
        PositionOnAttachedEntity();
        return entity;
    }
    if (weapon != 0) {
        GiveWeapon(weapon, 30000, 1);
    }
    m_playerData->m_nChosenWeapon = (unsigned char)weapon;
    ((CPlayerPed*)this)->MakeChangesForNewWeapon(weapon);
    short camMode;
    if (weapon == 0x2b) {
        camMode = 0x2e;
    } else {
        if (entity->m_modelIndex == 0x152) {
            CWeaponInfo* info = GetWeaponInfo(weapon, 1);
            if (((info->flags >> 2) & 1) == 0) {
                gCamera.SetNewPlayerWeaponMode(0x41, 0, 0);
                m_playerData->m_nPlayerFlags |= 8u;
                m_pedState = 0xc;
                PositionOnAttachedEntity();
                return entity;
            }
        }
        camMode = 0x2d;
    }
    gCamera.SetNewPlayerWeaponMode(camMode, 0, 0);
    m_pedState = 0xc;
    PositionOnAttachedEntity();
    return entity;
}

// 0x6042b0
CEntity* CPed::AttachPedToBike(CEntity* entity, CVector offset, int heading, float angle, float extra, int weapon) {
    if (!AttachPedToEntity(entity, offset, heading, angle, weapon))
        return 0;
    this->m_attachPitchRange = extra;
    return entity;
}

// 0x604310
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CPed::DetachFromEntity() {
    CPed* param_1 = this;
    CMatrixLink* iVar1;
    float fVar2;
    float fVar3;
    CEntity* pvVar4;

    pvVar4 = this->m_attachedTo;
    this->m_attachedTo = 0;
    if (this->m_pedState == 0x36) {
        this->m_ignoredCollisionEntity = pvVar4;
        fVar2 = (float)4.0;
        if (pvVar4->m_matrix == 0) {
            pvVar4->AllocateMatrix();
            pvVar4->m_placement.UpdateMatrix((CMatrix*)pvVar4->m_matrix);
        }
        iVar1 = pvVar4->m_matrix;
        // 0x6043c3: a move impulse from the attached entity's up vector, scaled by -4 and lifted by 4 in z
        CVector shove = CVector(iVar1->up.x * -4.0f + 0.0f, iVar1->up.y * -4.0f + 0.0f, iVar1->up.z * -4.0f + 4.0f);
        this->ApplyMoveForce(shove);
        this->m_nPedFlags = this->m_nPedFlags & 0xfffffffe;
        return;
    }
    if (this->m_pedState != 0x37) {
        CAnimManager::BlendAnimation((void*)this->m_rwObject, this->m_animGroup, 3, 1000.0f);
        this->m_flags = this->m_flags | 1;
        if (this->m_nSavedWeapon != 0x37) {
            this->m_weapons[this->m_currentWeaponSlot].inClip = 0;
            this->m_weapons[this->m_currentWeaponSlot].total = 0;
            CWeaponInfo* pWeaponInfo = GetWeaponInfo(this->m_nSavedWeapon, '\x01');
            this->SetCurrentWeaponSlot(pWeaponInfo->slot);
            this->m_weapons[this->m_currentWeaponSlot].total =
                this->m_attachSavedAmmo;
            this->m_nSavedWeapon = 0x37;
        }
        if ((this->m_pedType == 0) || (this->m_pedType == 1)) {
            this->ClearWeaponTarget();
        }
    }
    return;
}

// Inline audio member destructors: this unit emits their out-of-line copies for
// CPed's lifetime/exception cleanup, while normal member teardown is inlined.
// 0x5fa920 target: ??1CAEPedAudioEntity@@QAE@XZ
// 0x5fa9e0 target: ??1CAEPedWeaponAudioEntity@@QAE@XZ

// 0x6044a0
CPed::CPed(int pedType) : m_fAnimMovingShiftLocalX(0.0f), m_fAnimMovingShiftLocalY(0.0f), m_acquaintance(), m_pedIK(this), m_fHealth(100.0f), m_fMaxHealth(100.0f), m_fArmour(0.0f), m_pedType(pedType) {
    m_physicalFlags |= 0x10000010;
    m_typeStatus = (m_typeStatus & 0xfb) | 3;
    m_createdBy = 1;
    m_pVehicle = (CVehicle*)(intptr_t)0;
    field_52c = 0;
    m_nUnconsciousTimer = 0;
    m_nAttackTimer = 0;
    m_nLookTime = 0;
    m_nDeathTimeMS = 0;
    m_fAnimMovingShiftX = 0.0f;
    m_fAnimMovingShiftY = 0.0f;
    m_fCurrentRotation = 0.0f;
    m_standingOnEntity = 0;
    m_nWeaponShootingRate = 0x28;
    m_fHeadingChangeRate = 15.0f;
    field_594 = 0;
    m_ignoredCollisionEntity = (CEntity*)(intptr_t)0;
    m_fHeadingChangeBlend = 0.1f;
    m_nSwimmingMoveState = 0;
    m_pFire = 0;
    m_pTargetedObject = 0;
    m_fAimingRotation = 0;
    m_pLookTarget = 0;
    {
        CVector v0 = CVector(0.0f, 0.0f, 0.0f); // the original's ctor builds the vector in a temporary
        m_contactOffset = v0;
    }
    {
        CVector v1 = CVector(0.0f, 0.0f, 1.0f);
        m_surfaceNormal = v1;
    }
    m_fireDmgMult = 1.0f;
    m_fLookDirection = 0.0f;
    m_fCeilingCollisionZ = 99999.99f;
    m_mass = 70.0f;
    m_turnMass = 100.0f;
    m_pedState = 1;
    m_nMoveState = 1;
    m_airResistance = 0.0057142857f;
    m_pContactEntity = (CEntity*)(intptr_t)0;
    m_nBodypartToRemove = (char)0xff;
    m_elasticity = 0.05f;
    m_nPedFlags = (m_nPedFlags & 0xfffe2000) | 0x2000;
    int r = rand();
    m_nThirdPedFlags = (m_nThirdPedFlags & 0x20000000) | 0x4000000;
    m_nPedFlags = (((r & 3) == 0 | 0xffffc000) << 0x11) | (m_nPedFlags & 0x1ffff);
    m_nSecondPedFlags = 0x6100000;
    m_nFourthPedFlags = (m_nFourthPedFlags & 0xffc21020) | 0x21000;
    m_weaponAudio.Initialise(this);
    m_audio.Initialise(this);
    CAcquaintance* acq = GetPedDecisionMaker(m_pedType);
    for (int k = 0; k < 5; k++)
        m_acquaintance.m_bits[k] = acq->m_bits[k];
    m_nSavedWeapon = 0x37;
    m_nDelayedWeapon = 0x37;
    m_currentWeaponSlot = 0;
    for (int i = 0; i < 13; i++) {
        m_weapons[i].type = 0;
        m_weapons[i].state = 0;
        m_weapons[i].inClip = 0;
        m_weapons[i].total = 0;
        m_weapons[i].field_10 = 0;
    }
    m_nWeaponSkill = 1; // the original stores the short 0x401 over +0x72c / +0x72d
    m_nFightingStyle = 4;
    m_nAllowedAttackMoves = 0;
    GiveWeapon(0, 0, 1);
    *(float*)&field_468 = 0.0f;
    m_nWeaponAccuracy = 0x3c;
    m_nLastWeaponDamage = (char)0xff;
    m_pLastEntityDamage = (CPed*)(intptr_t)0;
    m_nLastDamageTime = 0;
    m_attachedTo = (CEntity*)(intptr_t)0;
    m_attachSavedAmmo = 0;
    field_460 = 0;
    m_nWeaponModelId = -1;
    m_nMoneyCount = 0;
    m_nBleedingFrames = 0;
    m_nTimeTillWeNeedThisPed = 0;
    m_VehDeadInFrontOf = 0;
    m_pWeaponObject = 0; // the original clears six dwords (+0x4f4..+0x508); the last two are the short pairs field_504/506 and field_508/50a
    m_pGunflashObject = 0;
    m_pGogglesObject = 0;
    m_pGogglesState = 0;
    m_nWeaponGunflashAlphaMP1 = 0;
    m_nWeaponGunFlashAlphaProgMP1 = 0;
    m_nWeaponGunflashAlphaMP2 = 0;
    m_nWeaponGunFlashAlphaProgMP2 = 0;
    m_pCoverPoint = 0;
    m_pEnex = (void*)(intptr_t)0;
    field_798 = -1;
    m_intelligence = new CPedIntelligence(this);
    m_playerData = 0;
    if (m_pedType != 0 && m_pedType != 1) {
        CTaskComplexFacial* t = new CTaskComplexFacial();
        (&m_intelligence->m_TaskMgr)->SetTaskSecondary((CTask*)t, 3);
    }
    CTaskSimpleStandStill* t = new CTaskSimpleStandStill(0, 1, 0, 8.0f);
    (&m_intelligence->m_TaskMgr)->SetTask((CTask*)t, 4, 0);
    m_Wobble = 0;
    m_fRemovalDistMultiplier = 1.0f;
    m_StreamedScriptBrainToLoad = -1;
    PedStatsInit(this, 0);
    m_nThirdPedFlags &= 0xdfffffff;
    m_nFourthPedFlags &= 0xffffffdf;
    if (gCheatActive[15] && m_pedType != 0 && m_pedType != 1) {
        m_acquaintance.SetAsAcquaintance(4, GetPedTypeBit(0));
        CEventAcquaintancePedHate ev((CPed*)FindPlayerPed(-1));
        m_intelligence->GetEventGroup()->Add((CEvent*)(&ev), 0);
    }
}

// The compiler inlines the audio member destructors into this teardown.
// 0x604a80
CPed::~CPed() {
    RecordPedDeleted(this);
    if (*((unsigned char*)&m_nThirdPedFlags + 3) & 1) { // byte 0x477 bit 0
        ClearModelFlag4(gBrains.m_aScriptForBrains[m_StreamedScriptBrainToLoad].m_StreamedScriptIndex + 26230);
        m_nThirdPedFlags &= ~0x1000000u;
        RemoveFromWaitingForBrain(this, m_StreamedScriptBrainToLoad);
        m_StreamedScriptBrainToLoad = -1;
    }
    WorldRemove(this);
    int idx = gPedPool->GetIndex(this);
    ClearBlip(2, (idx << 8) + (gPedPool->flags[idx].id | (gPedPool->flags[idx].free << 7))); // the flag byte: id (7 bits) and free (bit 7)
    ClearConversationsForPed(this);
    if (m_pVehicle)
        ((CEntity*)m_pVehicle)->CleanUpOldReference((CEntity**)&m_pVehicle);
    m_pVehicle = (CVehicle*)(intptr_t)0;
    if (m_pFire)
        m_pFire->Extinguish();
    if (m_pCoverPoint) {
        m_pCoverPoint->ReleaseCoverPointForPed(this);
        m_pCoverPoint = 0;
    }
    RemoveWeaponModel(-1);
    RemoveHeadClump();
    for (int i = 0; i < 13; i++)
        m_weapons[i].Shutdown();
    SetCurrentWeaponSlot(GetWeaponInfo(0, 1)->slot);
    if (m_nSecondPedFlags & 0x10000)
        gNumMiamiViceCops--;
    PedStatsInit(this, 1);
    m_speechAudio.Terminate();
    m_weaponAudio.Terminate();
    m_audio.Terminate();
    if (m_intelligence) {
        CPedIntelligence* in = m_intelligence;
        in->~CPedIntelligence();
        PedIntelligenceDelete(in);
    }
    if (m_pLookTarget)
        m_pLookTarget->CleanUpOldReference((CEntity**)&m_pLookTarget);
    // the members' destructors (weapons, then the three audio entities) run here
}

// 0x6051b0 target: ??_GCPed@@UAEPAXI@Z

static inline float PedPow_6052(float x, float y) { return pow(x, y); }

static inline CColModel* ColModel_6052(int model) { return gModelInfos[model]->m_pColModel; }
// 0x605200
void CPed::ProcessControl() {
    m_audio.UpdateWindRush();
    if (m_pedType == 0 || m_pedType == 1) {
        CWeapon* w = &m_weapons[m_currentWeaponSlot];
        if (w->type == 0x12) {
            if (!(m_nThirdPedFlags & 2) && (m_flags & 0x80) && (!(m_physicalFlags & 0x100) || !m_intelligence->GetTaskSwim()) && m_pWeaponObject) {
                if (!w->m_pFxSystem) {
                    RwObject* clump = m_rwObject;
                    void* hierarchy = GetAnimHierarchyFromSkinClump(clump);
                    int bone = RpHAnimIDGetIndex((RpHAnimHierarchy*)hierarchy, 0x18);
                    RwMatrix* handMat = &RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy*)hierarchy)[bone];
                    CVector pos(0.0f, 0.0f, 0.0f);
                    w->m_pFxSystem = gFxManager.CreateFxSystemByName("molotov_flame", &pos, handMat, false);
                    if (w->m_pFxSystem) {
                        w->m_pFxSystem->SetLocalParticles(1);
                        w->m_pFxSystem->CopyParentMatrix();
                        w->m_pFxSystem->Play();
                    }
                }
            } else if (w->m_pFxSystem) {
                gFxManager.DestroyFxSystem(w->m_pFxSystem);
                w->m_pFxSystem = 0;
            }
        }
    }
    if (m_nFourthPedFlags & 0x200000)
        return;
    if (m_nThirdPedFlags & 0x1000) {
        if (gCurrArea)
            return;
        CVector v;
        if (FindPlayerCoors(&v, -1)->z > 950.0f)
            return;
    }
    if ((m_randomSeed + CTimer::m_FrameCounter) % 32 == 0)
        PruneReferences();
    RwObject* clump = m_rwObject;
    int a = GetClumpPluginInt(clump);
#ifdef GTA_PORT
    // Port: the fade stepped the alpha +16 / -8 per frame, 5.5x faster at 165 fps (docs/fps P18). It steps on 30 fps
    // ticks only (every frame at 30 fps or slower). The if below and its else-if are the body of this if.
    if (Port30Tick())
#endif
    if (m_nSecondPedFlags & 8) {
        a -= 8;
        if (a < 0)
            a = 0;
    } else if (a < 0xff) {
        a += 16;
        if (a > 0xff)
            a = 0xff;
    }
    SetClumpPluginInt(m_rwObject, a);
    unsigned secondFlags = m_nSecondPedFlags;
    if ((secondFlags & 0x80000000) && ((m_nPedFlags & 1) || (secondFlags & 0x80000)) && !m_standingOnEntity &&
        !(secondFlags & 0x200000) && m_fCeilingCollisionZ == 99999.992f && m_vecMoveSpeed.MagnitudeSqr() < 0.01f) {
        if (m_pVehicle) {
            if (!ProcessColModels(&GetMatrixRef(), ColModel_6052(m_modelIndex), &m_pVehicle->GetMatrixRef(),
                                  ColModel_6052(m_pVehicle->m_modelIndex), gColPoints_c96190_605, 0, 0, false)) {
                m_nSecondPedFlags &= 0x7fffffff;
                m_ignoredCollisionEntity = 0;
            }
        } else
            m_nSecondPedFlags = secondFlags & 0x7fffffff;
    }
    if ((m_nSecondPedFlags & 0x200000) && (m_nFourthPedFlags & 0x100)) {
        if (m_fCeilingCollisionZ > PLACEABLE_POS(this)->z + 1.5f)
            m_nSecondPedFlags &= ~0x200000u;
    }
    // Share these locals between the two fades. MSVC uses the full time for
    // the comparison and the low word for the second multiply at each store.
    short elapsed;
    unsigned ms;
    short rate;
    short t = m_nWeaponGunflashAlphaMP1;
    m_nPedFlags &= 0xfffefffd;
    m_fCeilingCollisionZ = 99999.992f;
    m_physicalFlags &= ~0x100u;
    m_nSecondPedFlags &= ~0x80000u;
    m_nThirdPedFlags &= 0x7ffffffe;
    m_nFourthPedFlags &= 0xffefbeff;
    if (t > 0) {
        ms = GetTimeElapsedInMilliseconds();
        elapsed = (short)ms;
        rate = m_nWeaponGunFlashAlphaProgMP1;
        if ((unsigned)(int)t > (rate * ms))
            m_nWeaponGunflashAlphaMP1 = t - rate * elapsed;
        else
            m_nWeaponGunflashAlphaMP1 = 0;
    }
    t = m_nWeaponGunflashAlphaMP2;
    if (t > 0) {
        ms = GetTimeElapsedInMilliseconds();
        elapsed = (short)ms;
        rate = m_nWeaponGunFlashAlphaProgMP2;
        if ((unsigned)(int)t > (rate * ms))
            m_nWeaponGunflashAlphaMP2 = t - rate * elapsed;
        else
            m_nWeaponGunflashAlphaMP2 = 0;
    }
    if (!(m_nPedFlags & 1)) {
        // Clears only bit 21.
        // Overwrite the redundant first clear with the saved flags to get
        // MSVC's load, AND and store at 0x60558d.
        secondFlags = m_nSecondPedFlags;
        m_nSecondPedFlags &= ~0x80000u;
        m_nSecondPedFlags = secondFlags & ~0x200000u;
    }
    if (m_createdBy == 2 && (CPed*)FindPlayerPed(-1) != this) {
        CPedGroupMembership& members = gPedGroups[FindPlayerPed(-1)->m_playerData->m_nPlayerGroup].membership;
        if ((char)members.IsMember(this))
            m_nFourthPedFlags &= ~0x100u;
    }
    ProcessBuoyancy();
#ifdef GTA_PORT
    // Port: wetness stepped +-1 per frame, 5.5x faster at 165 fps (docs/fps P19). It steps on 30 fps ticks only.
    if (m_playerData && Port30Tick()) {
#else
    if (m_playerData) {
#endif
        if ((m_physicalFlags & 0x100) && m_playerData->m_nWaterCoverPerc > 0x32) {
            if ((char)m_playerData->m_nWetness < 0x64)
                m_playerData->m_nWetness++;
        } else {
            if ((char)m_playerData->m_nWetness > 0)
                m_playerData->m_nWetness--;
        }
    }
    if ((m_nPedFlags & 1) && !bForceProcessControl && m_standingOnEntity) {
        if (m_standingOnEntity->GetIsInSafePosition() ||
            (((char)m_standingOnEntity->m_typeStatus & 7) == 2 && ((CVehicle*)m_standingOnEntity)->m_nVehicleSubType == 6)) {
            m_flags |= 0x40;
            return;
        }
    }
    m_intelligence->ProcessFirst();
    bool standing = m_nPedFlags & 1;
    if (!standing && m_vecMoveSpeed.z > 0.25f) {
        if (m_playerData)
            m_vecMoveSpeed.z = 0.25f;
        else {
            // The reference preserves the x87 multiply order.
            const CVector& speed = m_vecMoveSpeed;
            m_vecMoveSpeed = speed * PedPow_6052(0.95f, gTimeStep);
        }
    }
    if (m_pedType != 0 && m_pedType != 1 && standing && m_vecMoveSpeed.x == 0.0f && m_vecMoveSpeed.y == 0.0f && m_vecMoveSpeed.z == 0.0f && (m_nMoveState == 1 || m_nMoveState == 0) && m_fAnimMovingShiftLocalX == 0.0f && m_fAnimMovingShiftLocalY == 0.0f && m_pedState != 0x29 && !(m_nPedFlags & 0x200) && !m_standingOnEntity)
        SkipPhysics();
    else
        CPhysical::ProcessControl();
    GivePendingWeapon();
    ProcessFootsteps();
    m_nThirdPedFlags &= 0xffef7fff;
    m_intelligence->Process();
    if (m_pedState != 0x37)
        UpdateHeadingAndLean();
    UpdateMoveSpeed();
    SetMoveAnim();
    m_nThirdPedFlags &= 0xfff0ffff;
    if (((m_nPedFlags & 0x40000) || m_nBleedingFrames) && BloodOn() && !(m_nPedFlags & 0x100)) {
#ifdef GTA_PORT
        // Port: the bleed counted frames (200 frames, 1.2 s at 165 fps instead of 6.7 s) and a blood pool came every
        // 4th frame, 5.5x as many per second at 165 fps (docs/fps P9). Above 30 fps both count 30 fps ticks. The
        // tick count is kept once per frame (keyed on the frame counter: every ped shares it, as the frame counter).
        static unsigned s_bleedFrame, s_bleedTicks;
        if (s_bleedFrame != CTimer::m_FrameCounter) {
            s_bleedFrame = CTimer::m_FrameCounter;
            s_bleedTicks += PortTicks30();
        }
        if (m_nBleedingFrames && Port30Tick())
            m_nBleedingFrames--;
        if (PortK() == 1.0f ? !(CTimer::m_FrameCounter & 3) : Port30Tick() && !(s_bleedTicks & 3)) {
#else
        if (m_nBleedingFrames)
            m_nBleedingFrames--;
        if (!(CTimer::m_FrameCounter & 3)) {
#endif
            CPlaceable* cam = &gCamera;
            CVector* c = cam->m_matrix ? &cam->m_matrix->pos : (CVector*)&cam->m_placement;
            CVector* p = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
            CVector d = CVector(p->x - c->x, p->y - c->y, p->z - c->z);
            if (d.MagnitudeSqr() < 2500.0f) {
                CVector q;
                float size = (rand() & 127) * 0.0015f + 0.15f;
                q.x = GetMatrixRef().pos.x + ((rand() & 127) - 64) * 0.007f;
                q.y = GetMatrixRef().pos.y + ((rand() & 127) - 64) * 0.007f;
                q.z = GetMatrixRef().pos.z + 1.0f;
                int life = (rand() & 0xfff) + 2000;
                AddPermanentShadow(1, gShadowTextures[8], &q, size, 0.0f, 0.0f, -size, 0xff, 200, 0, 0, 4.0f, life, 1.0f);
            }
        }
    }
    if (m_nPedFlags & 0x100) {
        if (!m_pVehicle) {
            m_nPedFlags &= ~0x100u;
            goto said;
        }
        PedStatsInit(this, 1);
    } else
        PedStatsInit(this, 0);
said:
#ifdef GTA_PORT
    // Port: the 0x51 remark came when (seed + frame counter) was a multiple of 16384 frames, 5.5x more often at
    // 165 fps (docs/fps P15). Above 30 fps a counter of 30 fps ticks stands in for the frame counter (kept once per
    // frame, keyed on the frame counter: shared by every ped, as the frame counter is).
    static unsigned s_remarkFrame, s_remarkTicks;
    if (s_remarkFrame != CTimer::m_FrameCounter) {
        s_remarkFrame = CTimer::m_FrameCounter;
        s_remarkTicks += PortTicks30();
    }
    if ((PortK() == 1.0f ? ((m_randomSeed + CTimer::m_FrameCounter) & 0x3fff) == 0
                         : Port30Tick() && ((m_randomSeed + s_remarkTicks) & 0x3fff) == 0) &&
        (m_nFourthPedFlags & 0x400))
#else
    if (((m_randomSeed + CTimer::m_FrameCounter) & 0x3fff) == 0 && (m_nFourthPedFlags & 0x400))
#endif
        Say(0x51, 0, 1.0f, 0, 0, 0);
    if (m_weapons[m_currentWeaponSlot].type == 9 && m_pedState != 0x10 && !(m_nPedFlags & 0x100) && !m_intelligence->GetTaskSwim())
        m_weaponAudio.AddAudioEvent(0x99);
    m_weaponAudio.Service();
}

// 0x604ce0
void CPed::SetLookHeading(float param_2) {
    unsigned char bVar1;
    CWeaponInfo* pvVar2;

    this->m_fLookDirection = param_2;
    this->m_nPedFlags = this->m_nPedFlags & 0xffffffdf | 0x10;
    this->m_nLookTime = 0;
    if (this->m_pLookTarget != 0) {
        this->m_pLookTarget->CleanUpOldReference(&this->m_pLookTarget);
    }
    this->m_pLookTarget = 0;
    if ((this->m_nPedFlags & 0x4000000) != 0) {
        this->m_pedIK.m_flags = this->m_pedIK.m_flags & 0xfffffffb;
    }
    bVar1 = this->GetWeaponSkill(this->m_weapons[this->m_currentWeaponSlot].type);
    pvVar2 = GetWeaponInfo(this->m_weapons[this->m_currentWeaponSlot].type, (char)bVar1);
    bool bFlag = (bool)((pvVar2->flags >> 1) & 1);
    if (bFlag) {
        this->m_pedIK.m_flags = this->m_pedIK.m_flags | 4;
        return;
    }
    this->m_pedIK.m_flags = this->m_pedIK.m_flags & 0xfffffffb;
    return;
}

// 0x604db0
bool CPed::CanWeRunAndFireWithWeapon() {
    int type = m_weapons[(int)m_currentWeaponSlot].type;
    unsigned char skill = GetWeaponSkill(type);
    int type2 = m_weapons[(int)m_currentWeaponSlot].type;
    CWeaponInfo* info = GetWeaponInfo(type2, (char)skill);
    unsigned char result = (info->flags >> 1);
    result &= 1;
    return result;
}

// 0x604e10
void CPed::GivePendingWeapon() {
    if (m_nDelayedWeapon == 0x37)
        return;
    int m1 = GetWeaponInfo(m_nDelayedWeapon, 1)->model;
    int m2 = GetWeaponInfo(m_nDelayedWeapon, 1)->model2;
    if (m1 != -1)
        RequestModel(m1, 8);
    if (m2 != -1)
        RequestModel(m2, 8);
    if ((m1 == -1 || gStreamingInfo[m1].loadState == 1) && (m2 == -1 || gStreamingInfo[m2].loadState == 1)) {
        GiveWeapon(m_nDelayedWeapon, m_nDelayedWeaponAmmo, 1);
        m_nDelayedWeapon = 0x37;
    }
}

// 0x604eb0
void CPed::SetPendingWeapon(int type, int ammo) {
    if (m_pedType != 0 && m_pedType != 1) {
        CTask* t = m_intelligence->GetTaskHold(0);
        if (t && ((CTaskSimpleHoldEntity*)t)->m_pEntityToHold && ((CTaskSimpleHoldEntity*)t)->m_nBoneFrameId == 6)
            ReleaseHeldEntity(1);
    }
    if (m_nDelayedWeapon == 0x37) {
        m_nDelayedWeapon = type;
        m_nDelayedWeaponAmmo = ammo;
        GivePendingWeapon();
    }
}

// slot 17: 0x602990 unless in state 0x32
// 0x604f20
void CPed::PreRender() {
    if (m_pedState != 0x32)
        (this)->DoPreRender();
}

// 0x604f30
bool IsPedPointerValid(CPed* ped) {
    int index = gPedPool->GetIndex(ped); // the slot number (0x7c4 bytes each)
    if (index < 0 || index >= gPedPool->size || gPedPool->flags[index].free)
        return false;
    if (ped->m_nPedFlags & 0x100) {
        CEntity* vehicle = (CEntity*)ped->m_pVehicle;
        if (vehicle)
            return IsEntityPointerValid(vehicle);
    }
    if (ped->m_pCollisionList.first == 0) {
        if (ped != FindPlayerPed(-1))
            return false;
    }
    return true;
}

// 0x604fc0
void CPed::GiveWeaponAtStartOfFight() {
    CWeaponInfo* pvVar1;

    if ((this->m_createdBy != '\x02') &&
        (this->m_weapons[this->m_currentWeaponSlot].type == 0)) {
        switch (this->m_pedType) {
            case 0x11:
            case 0x14:
            case 0x16:
                if (((this->m_randomSeed & 0x3ff) < 200) && (this->m_nDelayedWeapon == 0x37)) {
                    this->SetPendingWeapon(4, 0x32);
                    pvVar1 = GetWeaponInfo(4, '\x01');
                    this->SetCurrentWeaponSlot(pvVar1->slot);
                }
                if (((this->m_randomSeed & 0x3ff) < 400) && (this->m_nDelayedWeapon == 0x37)) {
                    this->SetPendingWeapon(0x16, 0x32);
                    pvVar1 = GetWeaponInfo(0x16, '\x01');
                    this->SetCurrentWeaponSlot(pvVar1->slot);
                    return;
                }
                break;
            case 7:
            case 8:
            case 9:
            case 10:
            case 0xb:
            case 0xc:
            case 0xd:
            case 0xe:
            case 0xf:
            case 0x10:
                if (((this->m_randomSeed & 0x3ff) < 400) && (this->m_nDelayedWeapon == 0x37)) {
                    this->SetPendingWeapon(0x16, 0x32);
                    pvVar1 = GetWeaponInfo(0x16, '\x01');
                    this->SetCurrentWeaponSlot(pvVar1->slot);
                }
                break;
        }
    }
    return;
}

// 0x6016a0
void CPed::ResetPedStateAndMovement() {
    int flags = m_nPedFlags;
    if ((flags & 1536) || m_pedState == 54 || m_pedState == 55 || m_pedState == 63) {
        if (m_pedState != 55)
            return;
    }
    m_pedState = 0;
    m_nMoveState = 0;
    m_nPedFlags = flags | 8192;
    m_nSecondPedFlags &= 0x7fffffef;
    m_ignoredCollisionEntity = 0;
}

// CLinkList<T>::Insert(const T&) of a list of 4-byte items (the used head's next at +0x8, the free head's next
// at +0x20, the free tail at +0x24: LinkList.h's layout); the item type is not known, no caller.
// 0x6007c0 target: ?Insert@?$CLinkList@I@@QAEPAU?$CLinkNode@I@@ABI@Z
template CLinkNode<unsigned int>* CLinkList<unsigned int>::Insert(const unsigned int&);

// 0x600810 target: ?NewAt@?$ObjectPool@VCPed@@@@QAEPAVCPed@@H@Z
template CPed* ObjectPool<CPed>::NewAt(int);


// 0x605100
void CPed::GiveWeaponWhenJoiningGang() {
    CWeaponInfo* pvW;

    if ((this->m_weapons[this->m_currentWeaponSlot].type == 0) &&
        (this->m_nDelayedWeapon == 0x37)) {
        if (gCheatActive[77] != '\0') {
            SetPendingWeapon(0x1e, 200);
            pvW = GetWeaponInfo(0x1e, '\x01');
            SetCurrentWeaponSlot(pvW->slot);
            return;
        }
        if (gCheatActive[78] != '\0') {
            SetPendingWeapon(0x23, 200);
            pvW = GetWeaponInfo(0x23, '\x01');
            SetCurrentWeaponSlot(pvW->slot);
            return;
        }
        SetPendingWeapon(0x16, 200);
        pvW = GetWeaponInfo(0x16, '\x01');
        SetCurrentWeaponSlot(pvW->slot);
    }
    return;
}
