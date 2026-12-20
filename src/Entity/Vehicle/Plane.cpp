// 0x6fdb00-0x701f84: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include <new>
#include <stdlib.h>
#include "Plane.h"
#include "Automobile.h"
#include "Camera.h"
#include "CarCtrl.h"
#include "ColData.h"
#include "ColLine.h"
#include "ColModel.h"
#include "Common.h"
#include "Darkel.h"
#include "DataGlobals.h"
#include "DataGlobalsC.h"
#include "EffectId.h"
#include "FireMgr.h"
#include "FxManager.h"
#include "HandlingMgr.h"
#include "Pad.h"
#include "PlayerInfo.h"
#include "Pools.h"
#include "rw_api.h"
#include "RwHelpers.h"
#include "Shadows.h"
#include "Stats.h"
#include "Streaming.h"
#include "Timer.h"
#include "Vehicle.h"
#include "VehicleInput.h"
#include "VisibilityPlugins.h"
#include "WeaponProjectiles.h"
#include "World.h"

void RegisterStreak(intptr_t id, unsigned char r, unsigned char g, unsigned char b, unsigned char a, CVector left, CVector right); // 0x74e200

bool CPlane::GenPlane_Active = 1; // 0x94b3e8

// Constant and global placeholders (names by address; float unless noted).
short CPlane::HARRIER_NOZZLE_ROTATE_LIMIT = 5000; // 0x94b3f0 (Planes .data order)
// 0x94b3f8-0x94b404: the propeller speed (min, idle, max, change per frame; names from use), used by CBoat
// (Boat.cpp); they sit in this unit's .data, between 0x94b3f0 and 0x94b428
float CPlane::PLANE_MIN_PROP_SPEED = 0.05f;  // 0x94b3f8 (data layout order)
float CPlane::PLANE_STD_PROP_SPEED = 0.18f;  // 0x94b3fc (data layout order)
float CPlane::PLANE_MAX_PROP_SPEED = 0.34f;  // 0x94b400 (data layout order)
float CPlane::PLANE_ROC_PROP_SPEED = 0.01f;  // 0x94b404 (data layout order)
float gHydraNozzleRotateRate = 25.0f; // 0x94b408

void operator delete[](void* p); // 0x8533b5 (??_V: the original's vector delete; this unit has no <new>)
// names from use: the panel spring/damping passed to CPanel::ProcessPanel, then the limits, damping and
// speed scale of node 23's tilt in PreRender (pitch/roll from the wheel positions, lift from the ride height)
float gPlanePanelSpring = 0.03f;  // 0x94b454
float gPlanePanelDamping = 0.98f;  // 0x94b458
float gPlaneTiltLiftLimit = 1.3f;  // 0x94b45c
float gPlaneTiltRollLimit = 0.1f;  // 0x94b460
float gPlaneTiltPitchLimit = 0.1f;  // 0x94b464
float gPlaneTiltDamping = 0.9f;  // 0x94b468
float gPlaneTiltSpeedScale = 2.0f;  // 0x94b46c
// --- drafts for 0x700590, 0x701310 (Ghidra-based; placeholder names, not matching yet) ---
// (PLANE_DAMAGE_*, the ProcessFlyingCarStuff statics PLANE_{ROLL,PITCH,YAW,THROTTLE}_DAMAGE_*,
// HARRIER_HOVER_THRUST_MULT): same values, same uses
float gPlaneDamageWaveCounterVar = 0.75f; // 0x94b40c
float gPlaneDamageThreshhold = 500.0f; // 0x94b410
float gPlaneDamageScaleMass = 10000.0f; // 0x94b414
float gPlaneDamageDestroyThreshhold = 5000.0f; // 0x94b418
float gHarrierHoverThrustMult = 0.25f; // 0x94b474
float gPlaneRollDamageBounceMult = 10.0f; // 0x94b478
float gPlaneRollDamageBounceVar = 0.002f; // 0x94b47c
float gPlaneRollDamageVar = 0.05f; // 0x94b480
float gPlanePitchDamageBounceMult = 10.0f; // 0x94b484
float gPlanePitchDamageBounceVar = 0.002f; // 0x94b488
float gPlanePitchDamageVar = 0.05f; // 0x94b48c
float gPlaneYawDamageBounceMult = 10.0f; // 0x94b490
float gPlaneYawDamageBounceVar = 0.002f; // 0x94b494
float gPlaneYawDamageVar = 0.05f; // 0x94b498
float gPlaneThrottleDamageMult = 0.2f; // 0x94b49c
int gPlaneThrottleWavePeriod = 2500; // 0x94b4a0
float gPlaneThrottleDamageVar = 0.8f; // 0x94b4a4
float gPlaneTiltSpeedLimit = 0.3f;  // 0x94b470

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_Plane = 0.0004f; // 0x94b428 (this unit's copy of a header constant, 0.0004 (header and original name unknown))
// 0x89c7b0 target: ??__EgGameAccelerationConstX10_Plane@@YAXXZ
float gGameAccelerationConstX10_Plane = gGameAccelerationConst_Plane * 10.0; // 0xcb9190 (this unit's copy: base * 10)
unsigned char gPlaneDoorSlideEnabled; // 0xcb9194 (name from use: model 0x201 doors also slide along y when set)

// 0x6fdb00
CPlane::CPlane(int model, int createdBy) : CAutomobile(model, createdBy, true) {
    CVehicleModelInfo* mi = (CVehicleModelInfo*)gModelInfos[model];
    m_fLeftRightSkid = 0.0f;
    field_98c = 0.0f;
    field_990 = 0.0f;
    m_fAccelerationBreakStatus = 0.0f;
    field_998 = 1.0f;
    m_nVehicleSubType = 4;
    m_StallCounter = 0;
    m_nStartedFlyingTime = 0;
    m_fPropSpeed = 0.0f;
    field_9c8 = 0.0f;
    m_LandingGearAngle = 0.0f;
    m_planeCreationHeading = 0.0f;
    field_9b4 = 0.0f;
    field_9b8 = 0.0f;
    m_maxAltitude = 15.0f;
    field_9ac = 25.0f;
    m_minAltitude = 20.0f;
    field_9bc = 0.0f;
    field_99c = 0.0f;
    if (this->m_modelIndex != 0x21b) {
        m_physicalFlags |= 0x1000000;
    }
    m_vehicleLowerFlagBytes[0] |= 0x40;
    m_vehicleFlagBytes[1] |= 4;
    this->m_nExtendedRemovalRange = 0xff;

    if (model == 0x208 || model == 0x1dc || model == 0x200) {
        this->m_damageManager.SetDoorStatus(2, 0);
        m_doors[2].m_openAngle = 1.8849558f;
        m_doors[2].m_axis = 1;
        m_doors[2].m_dirn = 0x13;
        m_doors[2].m_closedAngle = 0.0f;
    } else if (model == 0x207) {
        this->m_damageManager.SetDoorStatus(2, 0);
        m_doors[2].m_openAngle = -2.3561945f;
        m_doors[2].m_axis = 1;
        m_doors[2].m_closedAngle = 0.0f;
        m_doors[2].m_dirn = 0x12;
        ((RwObject*)GetFirstObject(m_aCarNodes[5]))->flags = 0;
    } else if (model == 0x229) {
        this->m_damageManager.SetDoorStatus(2, 0);
        m_doors[2].m_openAngle = -1.2566371f;
        m_doors[2].m_axis = 2;
        m_doors[2].m_dirn = 0x14;
        m_doors[2].m_closedAngle = 0.0f;
    } else if (model == 0x21b) {
        if (m_panels[0].field_0 == -1) {
            m_panels[0].InitialisePanel(0x15, 1, -0.25f);
        }
    } else if (model == 0x201) {
        this->m_damageManager.SetDoorStatus(2, 0);
        m_doors[2].m_openAngle = 1.8849558f;
        m_doors[2].m_closedAngle = 0.0f;
        m_doors[2].m_dirn = 0x13;
        m_doors[2].m_axis = 1;
        ((RwObject*)GetFirstObject(m_aCarNodes[7]))->flags = 0;
        ((RwObject*)GetFirstObject(m_aCarNodes[4]))->flags = 0;
    }

    for (int i = 0; i < 4; i++) {
        CVector local_20, local_2c;
        mi->GetWheelPosn(i, &local_20, false);
        mi->GetWheelPosn(i, &local_2c, true);
        m_wheelPosition[i] = (m_wheelPosition[i] - local_20.z) + local_2c.z;
    }
    m_planeDamageWave = 0;
    m_pGunParticles = 0;
    m_nFiringMultiplier = 0x10;
    m_FireMissilePressedTime = 0;
    m_LastMissileTarget = 0;
    m_apJettrusParticles[0] = 0;
    m_apJettrusParticles[1] = 0;
    m_apJettrusParticles[2] = 0;
    m_apJettrusParticles[3] = 0;
    m_pSmokeParticle = 0;
    if (this->m_modelIndex == 0x208) {
        m_wMiscComponentAngle = CPlane::HARRIER_NOZZLE_ROTATE_LIMIT;
    }
    field_a00 = 0;
}

// 0x6fde30
bool CPlane::SetUpWheelColModel(CColModel* colModel) { return false; }

// 0x6fde40
bool CPlane::BurstTyre(unsigned char a0, bool a1) { return false; }

// 0x6fde50
CPlane::~CPlane() {
    // +0x9d4: fx systems, one per slot counted by GetPlaneNumGuns; +0x9e8: four; +0x9f8: one
    CFxSystem** fx = this->m_pGunParticles;
    if (fx != 0) {
        for (int i = 0; i < GetPlaneNumGuns(); i++) {
            if (fx[i] != 0) {
                fx[i]->Kill();
                gFxManager.DestroyFxSystem(fx[i]);
            }
        }
        ::operator delete[](fx);
        this->m_pGunParticles = 0;
    }
    CFxSystem** slots = m_apJettrusParticles;
    for (int i = 0; i < 4; i++) {
        if (slots[i] != 0) {
            slots[i]->Kill();
            slots[i] = 0;
        }
    }
    CFxSystem* one = this->m_pSmokeParticle;
    if (one != 0) {
        one->Kill();
        this->m_pSmokeParticle = 0;
    }
    GetVehicleAudio().Terminate();
}

// the frame time in ms; inlined here (0x41cbe0 is the out-of-line copy)
static inline unsigned TimeElapsedInMs_6fdf() { return (unsigned)(gTimeStep / 50.0f * 1000.0f); }

// 0x6fdf40
void CPlane::ProcessControl() {
    if ((m_typeStatus & 0xf8) == 0 && (m_modelIndex == 0x200 || m_modelIndex == 0x201)) {
        int playerId = 0;
        if (m_driver && m_driver->m_pedType == 1)
            playerId = 1;
        CPad* pad = CPad::GetPad(playerId);
        if (pad->NewState.ShockButtonR != 0 && pad->OldState.ShockButtonR == 0)
            field_a00 = !field_a00;
    }

    if (field_a00) {
        if ((m_vehicleFlagBytes[0] & 0x10) == 0 || (m_vehicleFlagBytes[3] & 0x40) != 0 || m_driver == 0)
            field_a00 = 0;
    }

    if (m_modelIndex == 0x1cc) {
        for (int i = 0; i < 4; i++)
            m_damageManager.SetWheelStatus(i, 2);
    }

    CAutomobile::ProcessControl();

    if (m_StallCounter > 0) {
        GetVehicleAudio().m_DoCountStalls = m_StallCounter;
        m_StallCounter = 0;
    } else {
        GetVehicleAudio().m_DoCountStalls = m_StallCounter;
    }

    CVehicle::ProcessWeapons();

    if (m_modelIndex == 0x21b) {
        for (int i = 0; i < 4; i++)
            m_WheelStates[i] = 0;
    }

    if (m_pSmokeParticle) {
        field_9fc -= TimeElapsedInMs_6fdf();

        RwMatrix_fx fireMat; // its position row (+0x30) is the particle position
        m_pSmokeParticle->GetCompositeMatrix(&fireMat);

        CVector vel = -m_vecMoveSpeed * 5.0f;

        CFxPrtMult mult(0, 0, 0, 0.2f, 1.0f, 1.0f, 0.1f);
        gFx.prt_smoke_huge->AddParticle((CVector*)&fireMat.pos, &vel, 0, &mult, -1.0f, 1.2f, 0.6f, false);
        gFx.prt_smoke_huge->AddParticle((CVector*)&fireMat.pos, &vel, 0.05f, &mult, -1.0f, 1.2f, 0.6f, false);

        if (field_9fc <= 0 || (m_vehicleFlagBytes[3] & 0x40) != 0) {
            m_pSmokeParticle->Kill();
            m_pSmokeParticle = 0;
        }
    }
}

// the original's clamp macros: the argument is evaluated again in every expansion
#define PL_MIN(a, b) ((a) <= (b) ? (a) : (b))
#define PL_MAX(a, b) ((b) <= (a) ? (a) : (b))

// 0x6fe1c0
void CPlane::PreRender() {
    CPlane* b = this;
    CMatrix mat; // the local at ebp-0xb8 (0x5b1130 runs at exit): the control surfaces' frame matrix
    RwObject* found = 0;
    CVehicleModelInfo* mi = (CVehicleModelInfo*)gModelInfos[b->m_modelIndex];
    CColModel* colModel = GetColModel();
    CVector v; // an axis, then a position (ebp-0x38)
    CVector p; // ebp-0x58
    CVehicle::PreRender();
    if (b->m_modelIndex == 0x21b) {
        DoHoverSuspensionRatios();
    }
    if (b->m_vehicleFlagBytes[3] & 1) {
        DoBurstAndSoftGroundRatios();
        for (int iVar8 = 0; iVar8 < 4; iVar8++) {
            float fVar9 = 1.0f - m_aSuspensionSpringLength[iVar8] / m_aSuspensionLineLength[iVar8];
            float local_93f578 = (m_fWheelsSuspensionCompression[iVar8] - fVar9) / (1.0f - fVar9);
            CVector v5c;
            mi->GetWheelPosn(iVar8, &v5c, true);
            float local_1c = b->m_pHandling->m_fSuspensionUpperLimit + v5c.z; // handling +0xb8 (tHandlingData)
            if (0.0f < local_93f578) {
                local_1c -= m_aSuspensionSpringLength[iVar8] * local_93f578;
            }
            float pf = local_1c;
            if (local_1c <= m_wheelPosition[iVar8] &&
                ((m_physicalFlags & 0x4000000) == 0 || (m_nHandlingFlags & 0x20000) == 0)) {
                pf = (local_1c - m_wheelPosition[iVar8]) * 0.75 + m_wheelPosition[iVar8];
            }
            m_wheelPosition[iVar8] = pf;
            if (b->m_modelIndex == 0x250) {
                if (1.0f <= m_fWheelsSuspensionCompression[iVar8]) {
                    fVar9 = m_wheelRotation[iVar8] * 0.949999988079071;
                } else {
                    CMatrixLink* v = b->m_matrix; // p[5] = +0x14
                    CVector& n = m_wheelColPoint[iVar8].normal;
                    float t = v->up.z * n.z + n.x * v->up.x + n.y * v->up.y;
                    float x = t < -1.0 ? -1.0f : t;
                    float y = 1.0f;
                    if (x <= 1.0) {
                        y = t < -1.0 ? -1.0f : t;
                    }
                    { float a = asin(y); fVar9 = -a; }
                }
                m_wheelRotation[iVar8] = fVar9;
            }
        }
    }
    int uVar10 = 1;
    UpdateWheelMatrix(4, 1);
    UpdateWheelMatrix(7, 1);
    UpdateWheelMatrix(2, 1);
    if (b->m_modelIndex == 0x208) {
        uVar10 = 3;
    }
    UpdateWheelMatrix(5, uVar10);
    float local_93f578 = m_fPropSpeed * gTimeStep + field_9c8;
    field_9c8 = local_93f578;
    float fVar4 = 6.2831854820251465;
    if (fVar4 < local_93f578) {
        float fVar1 = field_9c8;
        do {
            fVar1 = fVar1 - fVar4;
        } while (fVar4 < fVar1);
        field_9c8 = fVar1;
    }
    if ((m_typeStatus & 0xf8) <= 0x18) {
        CQuaternion q;
        if (m_aCarNodes[16]) {
            mat.Attach(&m_aCarNodes[16]->modelling, false);
            mat.UpdateRW();
            CVector* dummy = &mi->m_pVehicleStruct->m_avDummyPos[11]; // +0x84
            v.x = dummy->x;
            v.y = dummy->y;
            v.z = dummy->z;
            if (v.x == 0.0f && v.y == 0.0f && v.z == 0.0f) {
                v.z = 1.0f;
            } else {
                v.x = v.x - mat.pos.x;
                v.y = v.y - mat.pos.y;
                v.z = v.z - mat.pos.z;
                v.Normalise();
            }
            q.Set(&v, (float)(m_fLeftRightSkid * 0.6981317202250162));
            q.Get(mat.m_attached);
            if (m_modelIndex == 0x21b && m_aCarNodes[24]) {
                mat.Attach(&m_aCarNodes[24]->modelling, false);
                mat.UpdateRW();
                q.Get(mat.m_attached);
            }
        }
        if (m_aCarNodes[20]) {
            float scale = 1.0f;
            float off = 0.0f;
            if (1.0f < m_pFlyingHandlingData->m_fGearDownL && fabs(m_LandingGearAngle) < 1.0f &&
                (m_aCarNodes[21] || m_aCarNodes[22])) {
                off = fabs(m_LandingGearAngle);
                scale = (1.0f - off) * 0.5 + 1.0;
                off = (float)((1.0f - fabs(m_LandingGearAngle)) * 0.30000001192092896);
            }
            mat.Attach(&m_aCarNodes[20]->modelling, false);
            mat.UpdateRW();
            CVector* dummy = &mi->m_pVehicleStruct->m_avDummyPos[9]; // +0x6c
            v.x = dummy->x;
            v.y = dummy->y;
            v.z = dummy->z;
            if (v.x == 0.0f && v.y == 0.0f && v.z == 0.0f) {
                v.x = 1.0f;
            } else {
                v.x = v.x - mat.pos.x;
                v.y = v.y - mat.pos.y;
                v.z = v.z - mat.pos.z;
                v.Normalise();
            }
            q.Set(&v, (float)(off - field_990 * 0.5235987901687622));
            q.Get(mat.m_attached);
            if (1.0f < scale) {
                mat.Update();
                if (v.x == 1.0f) {
                    mat.up.y = mat.up.y * scale;
                } else if (mi->GetFramePos(&p, 0x14)) {
                    p.y = colModel->m_vecMax.y * 0.029999999329447746 * (1.0f - scale) + p.y;
                    mat.SetTranslateOnly(p.x, p.y, p.z);
                }
                mat.UpdateRW();
            }
            if (m_aCarNodes[19]) {
                mat.Attach(&m_aCarNodes[19]->modelling, false);
                mat.UpdateRW();
                v.x = v.x * -1.0;
                q.Set(&v, (float)(field_990 * -0.5235987901687622 - off));
                q.Get(mat.m_attached);
                if (1.0f < scale) {
                    mat.Update();
                    if (-1.0f == v.x) {
                        mat.up.y = mat.up.y * scale;
                    } else if (mi->GetFramePos(&p, 0x13)) {
                        p.y = colModel->m_vecMax.y * 0.029999999329447746 * (1.0f - scale) + p.y;
                        mat.SetTranslateOnly(p.x, p.y, p.z);
                    }
                    mat.UpdateRW();
                }
            }
        }
        if (m_aCarNodes[18]) {
            mat.Attach(&m_aCarNodes[18]->modelling, false);
            mat.UpdateRW();
            CVector* dummy = &mi->m_pVehicleStruct->m_avDummyPos[10]; // +0x78
            v.x = dummy->x;
            v.y = dummy->y;
            v.z = dummy->z;
            if (v.x == 0.0f && v.y == 0.0f && v.z == 0.0f) {
                v.x = 1.0f;
            } else {
                v.x = v.x - mat.pos.x;
                v.y = v.y - mat.pos.y;
                v.z = v.z - mat.pos.z;
                v.Normalise();
            }
            q.Set(&v, (float)(-field_98c * 0.4363323251406352));
            q.Get(mat.m_attached);
            if (m_aCarNodes[17]) {
                mat.Attach(&m_aCarNodes[17]->modelling, false);
                mat.UpdateRW();
                float ang = (float)(field_98c * 0.4363323251406352);
                v.x = v.x * -1.0;
                q.Set(&v, ang);
                q.Get(mat.m_attached);
            }
        }
    }

    // the four propeller blades / wheel pairs: spun about their axis, then the renderable atomic's alpha set
    float spin = 1.0f;
    int i = 12;
    int j = 13;
    for (;;) {
        if (m_aCarNodes[i]) {
            SetComponentRotation(m_aCarNodes[i], 1, (spin + spin) * field_9c8, true);
            found = 0;
            RwFrameForAllObjects(m_aCarNodes[i], (RwObjectCallBack)FindRenderableComponentAtomic, &found);
            if (found) {
                SetAtomicAlpha(found, 0xff);
            }
        }
        if (m_aCarNodes[j]) {
            SetComponentRotation(m_aCarNodes[j], 1, -spin * field_9c8, true);
            found = 0;
            RwFrameForAllObjects(m_aCarNodes[j], (RwObjectCallBack)FindRenderableComponentAtomic, &found);
            if (found) {
                SetAtomicAlpha(found, 0);
            }
        }
        if (i != 12) {
            break;
        }
        i = 14;
        j = 15;
        spin = -1.0f;
    }

    float sa = 0.0f; // the control surface angles per model (a: node 21, b: node 22, c: node 23, d: node 24)
    float sb = 0.0f;
    float sc = 0.0f;
    float sd = 0.0f;
    int axis = 0;   // rotation axis of nodes 21 / 22
    int axis2 = -1; // of nodes 23 / 24, -1: not moved
    switch (m_modelIndex) {
    case 0x1dc:
        axis = 1;
        sa = -1.4835298f;
        sb = 1.4835298f;
        break;
    default:
        goto afterSurfaces;
    case 0x207:
    case 0x241:
        axis = 1;
        sa = -1.4835298f;
        axis2 = 0;
        sb = 1.4835298f;
        sc = 2.268928f;
        break;
    case 0x208:
        axis = 0;
        sa = -1.5707964f;
        axis2 = 0;
        sb = -1.5707964f;
        sc = -1.3962635f;
        sd = 2.268928f;
        break;
    case 0x229:
        axis = 0;
        sa = 1.308997f;
        sb = 1.308997f;
        break;
    case 0x250:
        axis = 0;
        sa = 2.268928f;
        axis2 = 0;
        sb = 2.268928f;
        sc = -2.268928f;
        break;
    }
    SetComponentRotation(m_aCarNodes[21], axis, fabs(m_LandingGearAngle) * sa, true);
    SetComponentRotation(m_aCarNodes[22], axis, sb * fabs(m_LandingGearAngle), true);
    if (axis2 > -1) {
        SetComponentRotation(m_aCarNodes[23], axis2, sc * fabs(m_LandingGearAngle), true);
        if (sd > 0.0f) {
            SetComponentRotation(m_aCarNodes[24], axis2, sd * fabs(m_LandingGearAngle), true);
        }
    }
afterSurfaces:
    if (m_modelIndex == 0x250) {
        SetComponentRotation(m_aCarNodes[24], 0, (m_wMiscComponentAngle * CPlane::ANDROM_COL_ANGLE_MULT), true);
    } else if (m_modelIndex == 0x208) {
        float rot = (float)(m_wMiscComponentAngle * 1.5707963705062866 / (int)CPlane::HARRIER_NOZZLE_ROTATE_LIMIT);
        SetComponentRotation(m_aCarNodes[6], 0, rot, true);
        SetComponentRotation(m_aCarNodes[3], 0, rot, true);
        if (m_vehicleFlagBytes[0] & 0x10) {
            float thrust = (float)((m_fAccelerationBreakStatus + 1.0) * 0.5);
            if ((int)m_wMiscComponentAngle < (int)CPlane::HARRIER_NOZZLE_SWITCH_LIMIT) {
                if (m_pDustParticle) {
                    m_pDustParticle->Kill();
                    m_heliDustFxTimeConst = 0.0f;
                    m_pDustParticle = 0;
                }
            } else {
                DoHeliDustEffect(thrust, 2.0f);
            }
            RwMatrix* mat6 = &m_aCarNodes[6]->modelling;
            RwMatrix* mat3 = &m_aCarNodes[3]->modelling;
            CFxSystem** fxp = m_apJettrusParticles;
            for (int k = 4; k != 0; k--) {
                void* rwm = GetModellingMatrix();
                if (rwm && !*fxp) {
                    CVector zero = CVector(0.0f, 0.0f, 0.0f);
                    CFxSystem* fx = gFxManager.CreateFxSystemByName("jetthrust", &zero, (RwMatrix_fx*)rwm, false);
                    *fxp = fx;
                    if (fx) {
                        fx->Play();
                        fx->SetLocalParticles(true);
                        fx->CopyParentMatrix();
                    }
                }
                fxp++;
            }
            if (m_apJettrusParticles[0]) {
                p.x = 0.7f;
                p.y = -0.45f;
                p.z = 0.05f;
                CMatrix tmp = *m_matrix * *(CMatrix*)mat6;
                m_apJettrusParticles[0]->SetMatrix((RwMatrix*)&tmp);
                m_apJettrusParticles[0]->SetOffsetPos(&p);
                m_apJettrusParticles[0]->SetConstTime(1, thrust);
            }
            if (m_apJettrusParticles[1]) {
                p.x = -0.82f;
                p.y = -0.45f;
                p.z = 0.05f;
                CMatrix tmp = *m_matrix * *(CMatrix*)mat6;
                m_apJettrusParticles[1]->SetMatrix((RwMatrix*)&tmp);
                m_apJettrusParticles[1]->SetOffsetPos(&p);
                m_apJettrusParticles[1]->SetConstTime(1, thrust);
            }
            if (m_apJettrusParticles[2]) {
                p.x = 0.63f;
                p.y = -0.45f;
                p.z = 0.07f;
                CMatrix tmp = *m_matrix * *(CMatrix*)mat3;
                m_apJettrusParticles[2]->SetMatrix((RwMatrix*)&tmp);
                m_apJettrusParticles[2]->SetOffsetPos(&p);
                m_apJettrusParticles[2]->SetConstTime(1, thrust);
            }
            if (m_apJettrusParticles[3]) {
                p.x = -0.75f;
                p.y = -0.45f;
                p.z = 0.07f;
                CMatrix tmp = *m_matrix * *(CMatrix*)mat3;
                m_apJettrusParticles[3]->SetMatrix((RwMatrix*)&tmp);
                m_apJettrusParticles[3]->SetOffsetPos(&p);
                m_apJettrusParticles[3]->SetConstTime(1, thrust);
            }
        } else {
            CFxSystem** fxp = m_apJettrusParticles;
            for (int k = 4; k != 0; k--) {
                if (*fxp) {
                    (*fxp)->Kill();
                    *fxp = 0;
                }
                fxp++;
            }
            if (m_pDustParticle) {
                m_pDustParticle->Kill();
                m_heliDustFxTimeConst = 0.0f;
                m_pDustParticle = 0;
            }
        }
    } else if (m_modelIndex == 0x21b && m_aCarNodes[23]) {
        CColData* colData = GetColModel()->m_pColData;
        mi->GetWheelPosn(0, &p, false);
        mat.Attach(&m_aCarNodes[23]->modelling, false);
        CMatrix* M = m_matrix;
        // clamp(x, -lim, lim) with its argument evaluated again in every expansion, as the original's macros did
        mat.at.y = PL_MAX(PL_MIN(DotProduct(M->up, m_vecMoveSpeed) * gPlaneTiltSpeedScale, gPlaneTiltSpeedLimit), -gPlaneTiltSpeedLimit);
        mat.at.x = PL_MAX(PL_MIN(DotProduct(M->right, m_vecMoveSpeed) * gPlaneTiltSpeedScale, gPlaneTiltSpeedLimit), -gPlaneTiltSpeedLimit);
        float damp = pow(gPlaneTiltDamping, gTimeStep);
        CColLine* lines = colData->m_pLines;
        float pitch = ((m_wheelPosition[2] - m_wheelPosition[3]) + (m_wheelPosition[0] - m_wheelPosition[1])) * 0.5 /
                      (lines[0].start.y - lines[1].start.y);
        if (pitch > gPlaneTiltPitchLimit) {
            pitch = gPlaneTiltPitchLimit;
        } else if (pitch < -gPlaneTiltPitchLimit) {
            pitch = -gPlaneTiltPitchLimit;
        }
        mat.up.z = mat.up.z * damp + pitch * (1.0f - damp);
        lines = colData->m_pLines;
        float roll = ((m_wheelPosition[3] - m_wheelPosition[1]) + (m_wheelPosition[2] - m_wheelPosition[0])) * 0.5 /
                     (lines[3].start.x - lines[1].start.x);
        if (roll > gPlaneTiltRollLimit) {
            roll = gPlaneTiltRollLimit;
        } else if (roll < -gPlaneTiltRollLimit) {
            roll = -gPlaneTiltRollLimit;
        }
        mat.right.z = mat.right.z * damp + roll * (1.0f - damp);
        float height = (float)((m_wheelPosition[0] + m_wheelPosition[2] + m_wheelPosition[1] + m_wheelPosition[3]) * 0.25);
        float wheelSize = mi->m_fWheelSizeFront;
        float lift = 1.0f - (height - p.z) / (wheelSize * 0.5);
        if (gPlaneTiltLiftLimit < lift) {
            lift = gPlaneTiltLiftLimit;
        }
        mat.at.z = damp * mat.at.z + lift * (1.0f - damp);
        mat.UpdateRW();
    }

    CPanel* panel = m_panels;
    for (int k = 3; k != 0; k--) {
        if (panel->field_0 > -1) {
            panel->ProcessPanel(this, m_aCarNodes[panel->field_0], m_moveForce, m_turnForce, gPlanePanelSpring, gPlanePanelDamping);
        }
        panel += 1;
    }
    {
        CVector sum;
        sum.x = m_vecFrictionMoveSpeed.x + m_vecMoveSpeed.x;
        sum.y = m_vecFrictionMoveSpeed.y + m_vecMoveSpeed.y;
        sum.z = m_vecFrictionMoveSpeed.z + m_vecMoveSpeed.z;
        m_moveForce = sum;
    }
    {
        CVector sum;
        sum.x = m_vecTurnSpeed.x + m_vecFrictionTurnSpeed.x;
        sum.y = m_vecTurnSpeed.y + m_vecFrictionTurnSpeed.y;
        sum.z = m_vecTurnSpeed.z + m_vecFrictionTurnSpeed.z;
        m_turnForce = sum;
    }
    if (m_modelIndex == 0x21b) {
        UpdateBmxVehicleShadow(this, 0);
    } else if (m_modelIndex == 0x241 || m_modelIndex == 0x250) {
        UpdateBmxVehicleShadow(this, 5);
    } else {
        UpdateBmxVehicleShadow(this, 3);
    }

    // the shadow lights under the wings (their alpha follows the lift)
    if (!(m_vehicleFlagBytes[3] & 0x40) && m_modelIndex != 0x21b && m_modelIndex != 0x1d0) {
        CMatrix* M = m_matrix;
        float lift = (float)fabs(DotProduct(M->at, m_vecMoveSpeed) * (m_pFlyingHandlingData->m_fAttackLift * 6400.0));
        float alphaF = (float)(lift - 32.0);
        if (alphaF < 0.0) {
            alphaF = 0.0f;
        }
        unsigned char alpha = (unsigned char)(int)alphaF;
        CVector A = mi->m_pVehicleStruct->m_avDummyPos[12]; // +0x90
        CVector B;
        B.x = (float)(A.x - 0.1f);
        B.y = A.y;
        B.z = A.z;
        CVector r1;
        CVector r2;
        CVector tmpv;
        MultiplyMatrixWithVector(&r1, M, &A);
        MultiplyMatrixWithVector(&r2, m_matrix, &B);
        RegisterStreak((intptr_t)this, 0xff, 0xff, 0xff, alpha, r1, r2);
        A.x = -A.x;
        B.x = -B.x;
        CVector* t = MultiplyMatrixWithVector(&tmpv, m_matrix, &A);
        r1.x = t->x;
        r1.y = t->y;
        r1.z = t->z;
        t = MultiplyMatrixWithVector(&tmpv, m_matrix, &B);
        r2.x = t->x;
        r2.y = t->y;
        r2.z = t->z;
        RegisterStreak(MakeEffectId(this, 1), 0xff, 0xff, 0xff, alpha, r1, r2);
    }

    if (field_a00) {
        if (m_modelIndex == 0x200) {
            CFxPrtMult mult(1.0f, 1.0f, 1.0f, 0.4f, 1.0f, 1.0f, 0.2f);
            CVector pos2;
            CVector vel;
            v.x = 0.0f;
            v.y = -0.5f;
            v.z = -0.5f;
            MultiplyMatrixWithVector(&pos2, m_matrix, &v);
            float s = 10.0f;
            float vx = m_vecMoveSpeed.x * s;
            float vy = m_vecMoveSpeed.y * s;
            float vz = s * m_vecMoveSpeed.z;
            vel.x = vx;
            vel.y = vy;
            vel.z = vz - 3.0;
            gFx.prt_smoke_huge->AddParticle(&pos2, &vel, 0.0f, &mult, -1.0f, 1.2f, 0.6f, 0);
        } else if (m_modelIndex == 0x201) {
            CFxPrtMult mult(1.0f, 0.0f, 0.0f, 0.4f, 1.0f, 1.0f, 0.3f);
            CVector pos2;
            CVector vel;
            v.x = 0.0f;
            v.y = -5.0f;
            v.z = 0.0f;
            MultiplyMatrixWithVector(&pos2, m_matrix, &v);
            float s = 10.0f;
            float vx = m_vecMoveSpeed.x * s;
            float vy = m_vecMoveSpeed.y * s;
            float vz = s * m_vecMoveSpeed.z;
            vel.x = vx;
            vel.y = vy;
            vel.z = vz;
            gFx.prt_smoke_huge->AddParticle(&pos2, &vel, 0.0f, &mult, -1.0f, 1.2f, 0.6f, 0);
        }
    }
    if (m_modelIndex == 0x1cc && (m_physicalFlags & 0x100)) {
        DoBoatSplashes(m_fDoomHorizontalRotation);
    }
}
#undef PL_MIN
#undef PL_MAX

// 0x6ff910
void CPlane::Render() {
    this->m_nTimeTillWeNeedThisCar = gTimeMs + 3000; // the declared field_4d0 sits at +0xd20 here (CAutomobile is larger than the pads assume)
    CVehicle::Render();
}

// 0x6ff930
void CPlane::IsAlreadyFlying() { m_nStartedFlyingTime = gTimeMs + -20000; }

// 0x6ff9c0
void CPlane::SetupDamageAfterLoad() { m_vehicleFlagBytes[2] &= 0xfe; }

// 0x6ff9d0
void CPlane::SetGearUp() {
    m_LandingGearAngle = 1.0f;
    m_airResistance = m_pHandling->m_fDragMult * 0.5 / 1000.0 * m_pFlyingHandlingData->m_fGearUpR; // handling +0x10 drag, flying +0x30
    m_damageManager.m_anWheelsStatus[0] = 2; // DT_WHEEL_MISSING
    m_damageManager.m_anWheelsStatus[1] = 2;
    m_damageManager.m_anWheelsStatus[2] = 2;
    m_damageManager.m_anWheelsStatus[3] = 2;
}

// 0x6ffa10
void CPlane::SetGearDown() {
    m_LandingGearAngle = 0.0f;
    m_airResistance = m_pHandling->m_fDragMult * 0.5 / 1000.0;
    m_damageManager.m_anWheelsStatus[0] = 0; // DT_WHEEL_INTACT
    m_damageManager.m_anWheelsStatus[1] = 0;
    m_damageManager.m_anWheelsStatus[2] = 0;
    m_damageManager.m_anWheelsStatus[3] = 0;
}

// same 3 stores, same caller
// 0x6ffb30
void InitPlaneGenerationAndRemoval() {
    CPlane::GenPlane_Status = 0;
    CPlane::GenPlane_LastTimeGenerated = 0;
    CPlane::GenPlane_Active = 1;
}

// 0x6ffb80
void CPlane::ProcessControlInputs(int control) {
    unsigned char pad = (unsigned char)control;
    float forward = DotProduct(m_vecMoveSpeed, GetMatrixRef().up);

    if (gUseMouse3rdPerson && CVehicle::m_bEnableMouseFlying) {
        if (MouseMovement(CPad::GetPad(pad)).x != 0.0f || MouseMovement(CPad::GetPad(pad)).y != 0.0f ||
            ((fabsf(field_990) > 0.0f || fabsf(field_98c) > 0.0f) && CVehicle::m_nLastControlInput == 2 &&
             !CPad::GetPad(pad)->GetSteeringLeftRight() && !CPad::GetPad(pad)->GetSteeringUpDown())) {
            CVehicle::m_nLastControlInput = 2;
            if (!CPad::GetPad(pad)->NewState.m_bVehicleMouseLook) {
                field_990 += MouseMovement(CPad::GetPad(pad)).x * 0.0015f;
                field_98c += MouseMovement(CPad::GetPad(pad)).y * 0.0015f;
            }
            if (fabsf(field_990) < 0.15f)
                field_990 *= pow(0.99f, InputStep());
            if (fabsf(field_98c) < 0.15f)
                field_98c *= pow(0.99f, InputStep());
        } else if (CPad::GetPad(pad)->GetSteeringLeftRight() || CPad::GetPad(pad)->GetSteeringUpDown() || CVehicle::m_nLastControlInput != 2) {
            CVehicle::m_nLastControlInput = 0;
            field_990 += (CPad::GetPad(pad)->GetSteeringLeftRight() / 128.0f - field_990) * 0.2f * InputStep();
            field_98c += (CPad::GetPad(pad)->GetSteeringUpDown() / 128.0f - field_98c) * 0.2f * InputStep();
        }
    } else {
        CVehicle::m_nLastControlInput = 0;
        field_990 += (CPad::GetPad(pad)->GetSteeringLeftRight() / 128.0f - field_990) * 0.2f * InputStep();
        field_98c += (CPad::GetPad(pad)->GetSteeringUpDown() / 128.0f - field_98c) * 0.2f * InputStep();
    }
    field_990 = INPUT_MIN(INPUT_MAX(field_990, -1.0f), 1.0f);
    field_98c = INPUT_MIN(INPUT_MAX(field_98c, -1.0f), 1.0f);

    if (m_modelIndex == 0x21b) {
        m_fLeftRightSkid += (CPad::GetPad(pad)->GetSteeringLeftRight() / 128.0f - m_fLeftRightSkid) * 0.2f * InputStep();
        m_fLeftRightSkid = INPUT_MIN(INPUT_MAX(m_fLeftRightSkid, -1.0f), 1.0f);
    } else {
        float yaw = CPad::GetPad(pad)->GetLookRight();
        if (CPad::GetPad(pad)->GetLookLeft())
            yaw = -1.0f;
        m_fLeftRightSkid += (yaw - m_fLeftRightSkid) * 0.2f * InputStep();
        m_fLeftRightSkid = INPUT_MIN(INPUT_MAX(m_fLeftRightSkid, -1.0f), 1.0f);
    }

    m_steerAngle = -m_fLeftRightSkid * (m_pHandling->m_fSteeringLock * PI / 180.0f) * INPUT_MAX(0.1f, 1.0f - forward);
    if (m_modelIndex == 0x21b && CPad::GetPad(pad)->GetHandBrake()) {
        m_steerAngle *= 1.5f;
        m_fLeftRightSkid *= 1.5f;
    }
    m_fAccelerationBreakStatus = (CPad::GetPad(pad)->GetAccelerate() - CPad::GetPad(pad)->GetBrake()) / 255.0f;

    CPad* p = CPad::GetPad(pad);
    if (p->NewState.ShockButtonR && !p->OldState.ShockButtonR &&
        m_fWheelsSuspensionCompression[0] == 1.0f && m_fWheelsSuspensionCompression[1] == 1.0f &&
        m_fWheelsSuspensionCompression[2] == 1.0f && m_fWheelsSuspensionCompression[3] == 1.0f &&
        m_pFlyingHandlingData->m_fGearUpR < 1.0f && m_modelIndex != 0x1d0) {
        if (m_LandingGearAngle == 0.0f) {
            m_LandingGearAngle += InputStep() * 0.02f;
            m_damageManager.m_anWheelsStatus[0] = 2;
            m_damageManager.m_anWheelsStatus[1] = 2;
            m_damageManager.m_anWheelsStatus[2] = 2;
            m_damageManager.m_anWheelsStatus[3] = 2;

        } else if (m_LandingGearAngle == 1.0f) {
            m_LandingGearAngle = InputStep() * 0.02f - 1.0f;
        } else {
            m_LandingGearAngle *= -1.0f;
        }
    } else if (m_LandingGearAngle < 0.0f) {
        m_LandingGearAngle += InputStep() * 0.02f;
        if (m_LandingGearAngle >= 0.0f)
            SetGearDown();
    } else if (m_LandingGearAngle > 0.0f && m_LandingGearAngle < 1.0f) {
        m_LandingGearAngle += InputStep() * 0.02f;
        if (m_LandingGearAngle >= 1.0f)
            SetGearUp();
    }

    if (m_modelIndex == 0x208 && fabsf((float)CPad::GetPad(pad)->GetCarGunUpDown()) > 10.0f) {
        m_wMiscComponentAnglePrev = m_wMiscComponentAngle;
        // The original reads the pad again when the new angle is nonnegative.
        m_wMiscComponentAngle = INPUT_MAX(0, m_wMiscComponentAngle +
            (short)(CPad::GetPad(pad)->GetCarGunUpDown() * gHydraNozzleRotateRate * InputStep() / 128.0f));
        if (m_wMiscComponentAngle > CPlane::HARRIER_NOZZLE_ROTATE_LIMIT)
            m_wMiscComponentAngle = CPlane::HARRIER_NOZZLE_ROTATE_LIMIT;
    }

    m_vehicleFlagBytes[0] &= ~0x20;
    m_gasPedal = 0.0f;
    if (forward > 0.0f && CPad::GetPad(pad)->GetBrake()) {
        if (forward > 0.35f)
            m_brakePedal = CPad::GetPad(pad)->GetBrake() * 0.5f / 255.0f;
        else
            m_brakePedal = CPad::GetPad(pad)->GetBrake() / 255.0f;
    } else if (m_vecMoveSpeed.Magnitude() < 0.1f && CPad::GetPad(pad)->GetBrake() < 10 &&
               CPad::GetPad(pad)->GetAccelerate() < 10) {
        m_brakePedal = 0.5f;
    } else {
        m_brakePedal = 0.0f;
    }
    if (CPad::GetPad(pad)->DisablePlayerControls) {
        m_brakePedal = 1.0f;
        m_vehicleFlagBytes[0] |= 0x20;
        m_gasPedal = 0.0f;
        ((CPed*)FindPlayerPed(-1))->KeepAreaAroundPlayerClear();
        // Expanding Magnitude here preserves the original x87 order.
        float speed = sqrtf(m_vecMoveSpeed.x * m_vecMoveSpeed.x + m_vecMoveSpeed.y * m_vecMoveSpeed.y +
                            m_vecMoveSpeed.z * m_vecMoveSpeed.z);
        if (speed > 0.28f)
            m_vecMoveSpeed = m_vecMoveSpeed * (0.28f / speed);
    }
}

// the number of vehicles of subclass type 3 or 4 (+0x594: helicopters and planes)
// 0x7018c0
int CountAircraft() {
    int n = 0;
    for (int i = gVehiclePool->size; i != 0;) {
        i--;
        CVehicle* v = (gVehiclePool->GetFlagsByte(i) & 0x80) ? 0 : (CVehicle*)&gVehiclePool->objects[i];
        if (v) {
            int t = v->m_nVehicleSubType;
            if (t == 3 || t == 4)
                n++;
        }
    }
    return n;
}

#ifdef GTA_PORT
#include <math.h>
// Port: a damaged control surface cut its input by (1 - cnt * 0.2) per frame, with no time step, while the recovery
// toward the stick is time-scaled (docs/fps V15). The cut is the 30 fps frame's, raised to the frame's scale.
static double PortPlaneDamageCut(double cut) { return (PortK() == 1.0f || cut <= 0.0) ? cut : pow(cut, (double)PortK()); }
#endif
// 0x700590
void CPlane::ProcessFlyingCarStuff() {
    CPlane* s = this;
    if ((gTimeStep < 0.0f) != (gTimeStep == 0.0f))
        return;
    unsigned int iVar7 = (unsigned int)((gTimeStep / 50.0) * 1000.0); // inline fistp: an unsigned conversion
    float lo = 1.0f - gPlaneDamageWaveCounterVar;
    float hi = gPlaneDamageWaveCounterVar + 1.0f;
    int iVar6 = rand();
    s->m_planeDamageWave += (unsigned int)((float)iVar7 * (lo + (float)(iVar6 / 32767.0) * (hi - lo)));

    float speed2 = s->m_vecMoveSpeed.x * s->m_vecMoveSpeed.x + s->m_vecMoveSpeed.y * s->m_vecMoveSpeed.y + s->m_vecMoveSpeed.z * s->m_vecMoveSpeed.z;
    float local_10 = (1.0f < (float)(sqrt(speed2) * 3.0)) ? 1.0f : (float)(sqrt(s->m_vecMoveSpeed.y * s->m_vecMoveSpeed.y + s->m_vecMoveSpeed.x * s->m_vecMoveSpeed.x + s->m_vecMoveSpeed.z * s->m_vecMoveSpeed.z) * 3.0); // the original calls sqrt twice (the second sum is recomputed in another order: asm 0x700693)

    float fx = s->m_fLeftRightSkid, fy = s->field_98c, fz = s->field_990;
    if (s->m_fHealth < 250.0 && (s->m_typeStatus & 0xf8) == 0) {
        (&s->m_damageManager)->SetAeroplaneCompStatus(0xc, 2);
        (&s->m_damageManager)->SetAeroplaneCompStatus(0xd, 2);
        fx = fx + 0.5;
        if (fabsf(((CPlaceable*)s)->GetRoll()) < 2.3561945f)
            fz = fz + 0.75;
        if (1.5707963705062866 < fabsf(((CPlaceable*)s)->GetRoll()))
            fy = fy + 0.5;
    }

    if (s->m_modelIndex != 0x1d0) {
        for (int local_30 = 0xc; local_30 < 0x19; local_30++) {
            int cnt = (&s->m_damageManager)->GetAeroplaneCompStatus(local_30);
            if (s->m_aCarNodes[local_30] == 0 || cnt <= 0)
                continue;
            int iVar13 = -1;
            for (int i = 0; i < 4; i++) {
                if (s->m_panels[i].field_0 == local_30) {
                    iVar13 = i;
                    break;
                }
            }
            // shortcut: Ghidra's local_93f584 / local_24 aliasing is not recovered; the per-case
            // terms below follow the asm's shape, not its exact x87 order
            float local_93f584;
            switch (local_30) {
                case 0xc:
                case 0xd:
                case 0xe:
                case 0xf: {
                    if (0.0f < s->m_fAccelerationBreakStatus) {
                        float lo2 = 1.0f - gPlaneThrottleDamageVar;
                        float hi2 = gPlaneThrottleDamageVar + 1.0f;
                        float t = (float)rand() / 32767.0;
                        float fc = (float)cnt;
                        float a = (float)s->m_planeDamageWave;
                        if (s->m_planeDamageWave < 0)
                            a += 4294967300.0f;
                        float b = (float)gPlaneThrottleWavePeriod;
                        if (gPlaneThrottleWavePeriod < 0)
                            b += 4294967300.0f;
                        float sn = sin((float)((a * 6.2831854820251465) / b));
                        float w = lo2 + t * (hi2 - lo2);
                        s->m_fAccelerationBreakStatus = fc * gPlaneThrottleDamageMult * fc * gTimeStep * w * (sn - 1.0) + s->m_fAccelerationBreakStatus;
                    }
                    local_93f584 = (float)cnt * 0.5;
                    break;
                }
                case 0x10: {
#ifdef GTA_PORT
                    // Port: the yaw cut per frame (docs/fps V15).
                    s->m_fLeftRightSkid = PortPlaneDamageCut(1.0f - (float)cnt * 0.20000000298023224) * s->m_fLeftRightSkid;
#else
                    s->m_fLeftRightSkid = (1.0f - (float)cnt * 0.20000000298023224) * s->m_fLeftRightSkid;
#endif
                    float lo3 = -gPlaneYawDamageVar;
                    float hi3 = gPlaneYawDamageVar;
                    float t = (float)rand() / 32767.0;
                    float cur = (float)(cnt * cnt) * local_10 * (lo3 + t * (hi3 - lo3)) * gTimeStep + s->m_fLeftRightSkid;
                    s->m_fLeftRightSkid = cur;
                    if (iVar13 >= 0) {
                        float lo4 = -gPlaneYawDamageBounceVar;
                        float t2 = (float)rand() / 32767.0;
                        float v = lo4 + t2 * (gPlaneYawDamageBounceVar - lo4);
                        CPanel* slot = &s->m_panels[iVar13]; // iVar13 is 0..3: the 4th entry is past the 3 declared panels (sic)
                        slot->angularVelocity.y = v * (float)(cnt * cnt) * local_10 * gTimeStep + slot->angularVelocity.y;
                        if (local_30 == 0x13) {
                            fx = slot->rotation.y * gPlaneYawDamageBounceMult + fx;
                            local_93f584 = (float)cnt;
                            break;
                        }
                        fx = fx - slot->rotation.y * gPlaneYawDamageBounceMult;
                    }
                    local_93f584 = (float)cnt;
                    break;
                }
                case 0x11:
                case 0x12: {
#ifdef GTA_PORT
                    // Port: the pitch cut per frame (docs/fps V15).
                    s->field_98c = PortPlaneDamageCut(1.0f - (float)cnt * 0.20000000298023224) * s->field_98c;
#else
                    s->field_98c = (1.0f - (float)cnt * 0.20000000298023224) * s->field_98c;
#endif
                    float lo3 = -gPlanePitchDamageVar;
                    float t = (float)rand() / 32767.0;
                    float cur = (float)(cnt * cnt) * local_10 * (lo3 + t * (gPlanePitchDamageVar - lo3)) * gTimeStep + s->field_98c;
                    s->field_98c = cur;
                    if (iVar13 >= 0) {
                        float lo4 = -gPlanePitchDamageBounceVar;
                        float t2 = (float)rand() / 32767.0;
                        float v = lo4 + t2 * (gPlanePitchDamageBounceVar - lo4);
                        CPanel* slot = &s->m_panels[iVar13]; // iVar13 is 0..3: the 4th entry is past the 3 declared panels (sic)
                        slot->angularVelocity.y = v * (float)(cnt * cnt) * local_10 * gTimeStep + slot->angularVelocity.y;
                        if (local_30 == 0x13)
                            fy = slot->rotation.y * gPlanePitchDamageBounceMult + fy;
                        else
                            fy = fy - slot->rotation.y * gPlanePitchDamageBounceMult;
                    }
                    local_93f584 = (float)cnt * 0.15000000596046448;
                    break;
                }
                case 0x13:
                case 0x14: {
#ifdef GTA_PORT
                    // Port: the roll cut per frame (docs/fps V15).
                    s->field_990 = PortPlaneDamageCut(1.0f - (float)cnt * 0.20000000298023224) * s->field_990;
#else
                    s->field_990 = (1.0f - (float)cnt * 0.20000000298023224) * s->field_990;
#endif
                    float lo3 = -gPlaneRollDamageVar;
                    float t = (float)rand() / 32767.0;
                    float cur = (float)(cnt * cnt) * local_10 * (lo3 + t * (gPlaneRollDamageVar - lo3)) * gTimeStep + s->field_990;
                    s->field_990 = cur;
                    if (iVar13 >= 0) {
                        float lo4 = -gPlaneRollDamageBounceVar;
                        float t2 = (float)rand() / 32767.0;
                        float v = lo4 + t2 * (gPlaneRollDamageBounceVar - lo4);
                        CPanel* slot = &s->m_panels[iVar13]; // iVar13 is 0..3: the 4th entry is past the 3 declared panels (sic)
                        slot->angularVelocity.y = v * (float)(cnt * cnt) * local_10 * gTimeStep + slot->angularVelocity.y;
                        if (local_30 == 0x13)
                            fz = slot->rotation.y * gPlaneRollDamageBounceMult + fz;
                        else
                            fz = fz - slot->rotation.y * gPlaneRollDamageBounceMult;
                    }
                    local_93f584 = (float)cnt * 0.25;
                    break;
                }
                default:
                    continue;
            }

            // smoke from a damaged component, only near the camera (0x700c26..0x700f13)
            if (!(0.0f < local_93f584))
                continue;
            if ((s->m_vehicleFlagBytes[3] & 0x40) != 0)
                continue;
            if (!(0.3f < local_10) && (rand() & 7) != 0) // 0x8bd090
                continue;
            float* cam = gCamera.m_matrix ? &gCamera.m_matrix->pos.x : &gCamera.m_placement.x;
            CVector* pp = ((CPlaceable*)s)->GetPosition();
            CVector d;
            d.x = pp->x - cam[0];
            d.y = pp->y - cam[1];
            d.z = pp->z - cam[2];
            float distSq = d.z * d.z + d.y * d.y + d.x * d.x;
            if (distSq < 6400.0 && (s->m_typeStatus & 0xf8) != 0)
                continue;
            RwFrame* node = s->m_aCarNodes[local_30];
            if (node == 0)
                continue;
            CVector npos = node->modelling.pos; // frame position (+0x40..+0x48), as at 0x6ffxxx above
            CVector out;
            CVector pos = *MultiplyMatrixWithVector(&out, s->m_matrix, &npos);
            float buf[7]; // 0x4b2990 fills the 7 floats of a CFxPrtMult (r g b a size rotation life)
            new (buf) CFxPrtMult(0.0f, 0.0f, 0.0f, 0.2f, 1.0f, 1.0f, local_93f584);
            CVector v0;
            v0.x = (float)(s->m_vecMoveSpeed.x * 0.25);
            v0.y = (float)(s->m_vecMoveSpeed.y * 0.25);
            v0.z = (float)(s->m_vecMoveSpeed.z * 0.25);
            CVector vel;
            vel.x = (float)(v0.x * 50.0);
            vel.y = (float)(v0.y * 50.0);
            vel.z = (float)(v0.z * 50.0);
            vel.x = (float)((float)(rand() / 32767.0) * 0.20000004768371582 + 0.8999999761581421) * vel.x;
            vel.y = (float)((float)(rand() / 32767.0) * 0.20000004768371582 + 0.8999999761581421) * vel.y;
            vel.z = (float)((float)(rand() / 32767.0) * 0.20000004768371582 + 0.8999999761581421) * vel.z;
            float unused = 0.0f + (float)(rand() / 32767.0) * (1.0f - 0.0f); // sic: the result is never read
            (void)unused;
            float jlo = -local_93f584;
            float jw = local_93f584 - jlo;
            pos.x = jlo + (float)(rand() / 32767.0) * jw + pos.x;
            pos.y = jlo + (float)(rand() / 32767.0) * jw + pos.y;
            pos.z = jlo + (float)(rand() / 32767.0) * jw + pos.z;
            gFx.prt_smoke_huge->AddParticle(&pos, &vel, 0.0f, (CFxPrtMult*)buf, -1.0f, 1.2f, 0.6f, false); // gFx + 0x20 = 0xb12600
        }
    }

    // tail: water/ground surface state and the speed-based drag
    unsigned char bVar5 = s->m_typeStatus;
    unsigned char bVar11 = bVar5 >> 3;
    if (bVar11 != 0 && bVar11 != 8 && bVar11 != 3) {
        float fVar4 = 0.0010000000474974513 * gTimeStep;
        if (s->m_fPropSpeed <= fVar4) {
            s->m_vehicleFlagBytes[0] = s->m_vehicleFlagBytes[0] & 0xef;
            s->m_fPropSpeed = 0.0f;
            return;
        }
        if (CPlane::PLANE_STD_PROP_SPEED < s->m_fPropSpeed) {
            s->m_restFrames = 0;
            s->m_fPropSpeed = s->m_fPropSpeed - gTimeStep * 0.003000000026077032;
            return;
        }
        s->m_restFrames = 0;
        s->m_fPropSpeed = s->m_fPropSpeed - fVar4;
        return;
    }
    float target = CPlane::PLANE_STD_PROP_SPEED;
    if (s->m_fAccelerationBreakStatus > 0.0f)
        target = (CPlane::PLANE_MAX_PROP_SPEED - CPlane::PLANE_STD_PROP_SPEED) * s->m_fAccelerationBreakStatus + CPlane::PLANE_STD_PROP_SPEED;
    else if (s->m_fAccelerationBreakStatus < 0.0f)
        target = (CPlane::PLANE_STD_PROP_SPEED - CPlane::PLANE_MIN_PROP_SPEED) * s->m_fAccelerationBreakStatus + CPlane::PLANE_STD_PROP_SPEED;
    if (bVar11 == 0 || bVar11 == 8) {
        char cVar1 = (s->m_modelIndex != 0x1d0) * 2 + 1;
        float* base = (intptr_t)s->m_matrix == 0 ? &s->m_placement.z : &s->m_matrix->pos.z; // z of the placement or of the matrix position
        float fVar15 = HeightAboveCeiling(*base, cVar1);
        if (0.0f < fVar15) {
            base = (intptr_t)s->m_matrix == 0 ? &s->m_placement.z : &s->m_matrix->pos.z;
            fVar15 = HeightAboveCeiling(*base, cVar1);
            float k = fVar15 / 50.0;
            if (k < 0.0)
                k = 0.0f;
            target = k * target;
            base = (intptr_t)s->m_matrix == 0 ? &s->m_placement.z : &s->m_matrix->pos.z;
            fVar15 = HeightAboveCeiling(*base, cVar1);
            s->m_fAccelerationBreakStatus = s->m_fAccelerationBreakStatus - fVar15 / 25.0;
            if (s->m_fAccelerationBreakStatus < -1.0)
                s->m_fAccelerationBreakStatus = -1.0f;
        }
    }
    bVar5 = (s->m_vehicleFlagBytes[3] >> 6) & 1;
    s->m_fPropSpeed = (target - s->m_fPropSpeed) * CPlane::PLANE_ROC_PROP_SPEED * gTimeStep + s->m_fPropSpeed;
    if (bVar5 != 0) {
        s->m_vehicleFlagBytes[0] = s->m_vehicleFlagBytes[0] & 0xef;
        s->m_fPropSpeed = 0.0f;
        s->m_fAccelerationBreakStatus = 0.0f;
    }
    if (s->m_modelIndex == 0x1d0) {
        if (bVar5 == 0 && (s->m_vehicleFlagBytes[0] & 0x10) != 0) {
            ((CVehicle*)s)->FlyingControl(1, fx, fy, fz, s->m_fAccelerationBreakStatus);
            return;
        }
    } else if ((s->m_vehicleFlagBytes[0] & 0x10) != 0) {
        if (s->m_fPropSpeed <= CPlane::PLANE_MIN_PROP_SPEED) {
            float fVar3 = s->m_vecMoveSpeed.y * s->m_vecMoveSpeed.y + s->m_vecMoveSpeed.x * s->m_vecMoveSpeed.x + s->m_vecMoveSpeed.z * s->m_vecMoveSpeed.z;
            if (fVar3 <= 0.05)
                return;
        }
        if (s->m_modelIndex == 0x208 && (s->m_typeStatus & 0xf8) == 0 &&
            (int)CPlane::HARRIER_NOZZLE_SWITCH_LIMIT <= (int)(unsigned short)(short)s->m_wMiscComponentAngle) {
            tFlyingHandlingData* saved = ((CVehicle*)s)->m_pFlyingHandlingData;
            ((CVehicle*)s)->m_pFlyingHandlingData = gHandlingMgr.GetFlyingPointer((unsigned char)(short)((CVehicleModelInfo*)gModelInfos[0x1a9])->m_nHandlingId); // model 425 (0xb12ebc = gModelInfos[0x1a9])
            if (s->m_fAccelerationBreakStatus > 0.0f || (s->m_nNumContactWheels < 4 && ((int)s->m_physicalFlags & 0x8000000) == 0)) {
                float fVar3 = s->m_fAccelerationBreakStatus * gHarrierHoverThrustMult;
                ((CVehicle*)s)->FlyingControl(6, fx, fy, -fz, fVar3);
            }
            ((CVehicle*)s)->m_pFlyingHandlingData = saved;
            return;
        }
        ((CVehicle*)s)->FlyingControl(3, fx, fy, fz, s->m_fAccelerationBreakStatus);
    }
}
// 0x701310
void CPlane::VehicleDamage(float p2, unsigned short p3, CEntity* damager, CVector* position, CVector* normal, int p7) {
    CEntity* p4 = damager;
    float* p5 = &position->x;
    float p6; // a float local here (assigned before its first read)
    CPlane* s = this;
    float local_93f584 = 0.333f; // the literal 0x8bc5b8 (shared with CAutomobile::VehicleDamage)
    float local_10 = gPlaneDamageThreshhold;
    char local_5 = 0;
    float local_c = gPlaneDamageDestroyThreshhold;
    (void)p3;
    if (s->m_modelIndex == 0x21b) {
        ((CAutomobile*)this)->CAutomobile::VehicleDamage(p2, p3, damager, position, normal, p7);
        return;
    }
    if ((s->m_vehicleFlagBytes[2] & 0x20) != 0 &&
        (((s->m_typeStatus & 0xf8) == 0 || ((int)s->m_physicalFlags & 0x400000) == 0) ||
         (intptr_t)s->m_collisionEntity == (intptr_t)FindPlayerPed(-1) || (intptr_t)s->m_collisionEntity == (intptr_t)FindPlayerVehicle(-1, false))) {
        float fVar1;
        if (p2 == 0.0f) {
            p2 = s->m_collisionImpulse; // asm: fld dword [+0xd8]
            local_93f584 = 1.0f;
            float fVar3 = s->m_mass / gPlaneDamageScaleMass; // asm: fld dword [+0x8c]
            fVar1 = fVar3;
            if (fVar3 < 1.0)
                fVar1 = 1.0f;
            p5 = &s->m_vecLastCollisionPosn.x;
            local_10 = fVar1 * local_10;
            local_c = fVar3 * local_c;
            if (p2 <= 0.0f)
                return;
            if (((int)s->m_physicalFlags & 0x100000) != 0)
                return;
            fVar1 = 1.0f;
            if ((intptr_t)s->m_collisionEntity != 0 && (fVar1 = local_93f584, (((CPlane*)(intptr_t)s->m_collisionEntity)->m_typeStatus & 7) == 3))
                return;
        } else {
            char damaged; // the original keeps it in p2's stack slot (p2 is not read again before it is set)
            char c = ((CVehicle*)this)->CanVehicleBeDamaged(p4, p7, &damaged);
            if (c == 0)
                return;
            if (p7 != 0x13 && p7 != 0x14 && p7 != 0x15 && p7 != 0x33)
                return;
            p2 = 0.0f;
            local_5 = 1;
            fVar1 = local_93f584;
        }
        local_93f584 = fVar1;
        float fv = s->m_pHandling->m_fCollisionDamageMultiplier * p2; // handling +0xc8
        p6 = s->m_fHealth;
        float fVar1b = s->m_fHealth; // asm: fld dword [+0x4c0]
        float fVar3;
        if (FindPlayerVehicle(-1, false) == s) {
            if ((s->m_vehicleFlagBytes[1] & 0x80) == 0)
                fVar3 = fv * 0.5;
            else
                fVar3 = fv / 6.0;
        } else if ((s->m_vehicleFlagBytes[1] & 0x80) == 0) {
            CEntity* iVar10 = s->m_collisionEntity;
            if (iVar10 == 0 || (intptr_t)iVar10 != (intptr_t)FindPlayerVehicle(-1, false))
                fVar3 = fv * 0.25;
            else
                fVar3 = fv / 1.5;
        } else {
            fVar3 = fv / 12.0;
        }
        s->m_fHealth = fVar1b - fVar3; // asm: fstp dword [+0x4c0]
        if (s->m_fHealth <= 0.0f && 0.0f < p6)
            s->m_fHealth = 1.0f; // same bits as the 0x3f800000 store
        if (local_c < p2 || (s->m_fHealth <= 1.0f && 0.0f < p6)) {
            s->BlowUpCar(s, false);
        } else if ((((local_10 < p2) || (local_5 != 0)) && ((s->m_typeStatus & 0xf8) != 0x28)) &&
                   (1000.0 < s->m_mass)) {
            // nearest target: the difference of p5 and the placement's position, turned by 0x5b32c0 (Multiply3x3_VM)
            CVector diff;  // ebp-0x1c
            CVector rot;   // ebp-0x4c, the 0x5b32c0 out
            CVector* base = s->m_matrix ? &s->m_matrix->pos : s->m_placement.GetPos();
            diff.x = p5[0] - base->x;
            diff.y = p5[1] - base->y;
            diff.z = p5[2] - base->z;
            diff = rot = Multiply3x3_VM(diff, *s->m_matrix);
            float best = 1000.0f; // 0x8bd06c
            int nearest = -1;
            for (int i = 12; i < 0x19; i++) { // m_aCarNodes[12..24] (+0x678..), the car nodes' frames
                RwFrame* f = s->m_aCarNodes[i];
                if (f == 0)
                    continue;
                RwV3d* ep = &f->modelling.pos; // frame position (LTM translation, read by the original at +0x40..+0x48)
                CVector d;                                 // ebp-0x40
                d.x = ep->x - diff.x;
                d.y = ep->y - diff.y;
                d.z = ep->z - diff.z;
                float dist = d.MagnitudeSqr(); // 0x406f30
                if (dist < best * best) {
                    nearest = i;
                    best = sqrtf(dist); // 0x853d40
                }
            }
            if (nearest <= -1)
                return;
            if (nearest == 0x10 && (rand() & 1)) { // 0x853e0c (a random roll)
                if (s->m_aCarNodes[17] != 0 && (rand() & 1))
                    nearest = 0x11;
                else if (s->m_aCarNodes[18] != 0)
                    nearest = 0x12;
            }
            if (s->m_damageManager.ProgressAeroplaneDamage((char)nearest)) { // 0x6f5780
                if (s->m_damageManager.GetAeroplaneCompStatus((char)nearest) == 1 && (unsigned)(nearest - 16) <= 6) { // 0x6f5600
                    // the bouncing panels (m_panels at +0x6ac, stride 0x20; the original reads 4 entries): a free one
                    // (id -1) is set by 0x6f6470 with -0.02f, the same id already present leaves them as they are
                    CPanel* pan = s->m_panels;
                    for (int k = 0; k <= 3; k++, pan++) {
                        short id = pan->field_0;
                        if (id == -1) {
                            pan->InitialisePanel((unsigned short)nearest, 0, -0.02f); // 0x6f6470
                            break;
                        }
                        if (id == nearest)
                            break;
                    }
                } else if (s->m_damageManager.GetAeroplaneCompStatus((char)nearest) == 2) { // 0x6f5600 (second call)
                    s->SetComponentVisibility(s->m_aCarNodes[nearest], 2); // 0x70c870
                }
            }
            // 70178a: the damage particles (0x6d4cc0) at p5 (the placement's +0xec for a zero p2), weapon p7
            p2 = local_93f584 * p2;
            CVector* drawPos = (CVector*)p5;
            s->dmgDrawCarCollidingParticles(drawPos, p2, p7); // 0x6d4cc0
            // the smoke effect on the car node nearest (0x4b1a10 kills the old one)
            CVector off = s->m_aCarNodes[nearest]->modelling.pos; // ebp-0x28
            if (s->m_pSmokeParticle) {
                s->m_pSmokeParticle->Kill(); // 0x4b1a10
                s->m_pSmokeParticle = 0;
            }
            if (s->m_rwObject == 0)
                return;
            RwFrame* frm = s->m_rwObject->parent;
            if (!frm)
                return;
            CFxSystem* fx = gFxManager.CreateFxSystemByName("fire_med", &off, &frm->modelling, false); // 0x4b1200
            s->m_pSmokeParticle = fx;
            if (fx == 0)
                return;
            fx->Play(); // 0x4b1910
            // the velocity of the plane (+0x44..+0x4c) times 5.0 (0x8a1f28)
            CVector* vel = &s->m_vecMoveSpeed;
            CVector v;
            v.x = (float)(vel->x * 5.0);
            v.y = (float)(vel->y * 5.0);
            v.z = (float)(vel->z * 5.0);
            fx->SetVelAdd(&v);         // 0x4b1dc0
            fx->SetLocalParticles(true); // 0x4b1fc0
            s->field_9fc = RandomRange(2000, 4000); // 0x407320
        }
    }
    (void)local_5;
    (void)p5;
}

// whether the camera is within 200 of (-1073, -675, 50) or inside one of two x / y boxes
// gates every generated plane
// 0x701910
bool AreWeInNoPlaneZone() {
    CVector c = *(gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos());
    CVector d;
    d.x = (float)(c.x - -1073.0);
    d.y = (float)(c.y - -675.0);
    d.z = (float)(c.z - 50.0);
    float dist = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    if (dist < 200.0)
        return true;
    if (c.x > -2743.0f && c.x < -2626.0f && c.y > 1300.0f && c.y < 2200.0f)
        return true;
    if (c.x > -1668.0 && c.x < -1122.0f && c.y > 541.0f && c.y < 1118.0f)
        return true;
    return false;
}

// switching off (when on): every vehicle of kind 3 / 4 (+0x594) with +0x4a4 == 1 removed and deleted
// gates models 0x241 / 0x250 only
// 0x701a30
bool AreWeInNoBigPlaneZone() {
    CVector c = *(gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos());
    float dx = (float)(c.x - 1522.0);
    float dy = (float)(c.y + 1237.0);
    float d2 = dx * dx + dy * dy;
    float d = sqrt(d2);
    if (d < 800.0)
        return true;
    dx = (float)(c.x + 1836.0);
    dy = (float)(c.y - 659.0);
    d2 = dx * dx + dy * dy;
    d = sqrt(d2);
    if (d < 800.0)
        return true;
    return false;
}

// 0x701af0
void SwitchAmbientPlanes(bool on) {
    if (CPlane::GenPlane_Active && !on) {
        for (int i = gVehiclePool->size; i != 0;) {
            i--;
            CVehiclePoolSlot* v = gVehiclePool->GetAt(i);
            if (!v)
                continue;
            int k = v->m_nVehicleSubType;
            if ((k == 3 || k == 4) && (char)v->m_nCreatedBy == 1) {
                WorldRemove((CEntity*)v);
                delete v;
            }
        }
    }
    CPlane::GenPlane_Active = on;
}

// the handles at +0x460..+0x480 get bit 2 of their +0x474 flags; then the vehicle state is reset and
// the sound/fire bookkeeping runs (a player-ped-only path is skipped for model 0x1d0)
// 0x701bb0
void CPlane::BlowUpCar(CEntity* damager, bool noEffect) {
    CPlane* p = this;
    if (!(p->m_vehicleFlagBytes[2] & 0x20))
        return;
    if ((p->m_typeStatus & 0xf8) != 0 && p->m_autoPilot.m_nCarMission != 0x39 && p->m_modelIndex != 0x1d0) {
        p->m_autoPilot.m_nCarMission = 0x39;
        p->m_fHealth = 0.0f;
        return;
    }
    CEntity* iVar4 = damager;
    if (damager == (CEntity*)FindPlayerPed(-1) || damager == FindPlayerVehicle(-1, false)) {
        CPlayerInfo& info = gPlayerInfos[gPlayerIndex];
        info.m_nHavocCaused += 20;
        info.m_fCurrentChaseValue = (float)(info.m_fCurrentChaseValue + 10.0);
        int r = rand();
        int stat = r % 6000 + 4000;
        IncrementStat(0x7d,(float)stat);
    }
    if ((p->m_typeStatus & 0xf8) == 0) {
        for (int i = 0; i < 9; i++) {
            // +0x460 is m_driver, +0x464.. the eight m_passengers (the same slots AtI reads)
            CPed* h = i == 0 ? p->m_driver : p->m_passengers[i - 1];
            if (h)
                h->m_nThirdPedFlags |= 2;
        }
        p->m_flags &= 0xffffff7e;
        p->m_vecMoveSpeed.z = 0.0f;
        p->m_vecMoveSpeed.y = 0.0f;
        p->m_vecMoveSpeed.x = 0.0f;
        p->m_vecTurnSpeed.z = 0.0f;
        p->m_vecTurnSpeed.y = 0.0f;
        p->m_vecTurnSpeed.x = 0.0f;
    }
    p->m_physicalFlags |= 0x20000000;
    p->m_typeStatus = (p->m_typeStatus & 7) | 0x28;
    p->m_nTimeWhenBlowedUp = gTimeMs;
    SetClumpForAllAtomicsFlag((RwObject*)(intptr_t)p->m_rwObject, 0x4000);
    (&p->m_damageManager)->FuckCarCompletely(false);
    if (p->m_modelIndex != 0x1d0) {
        SetBumperDamage(5, 0);
        SetBumperDamage(6, 0);
        SetDoorDamage(0, 0);
        SetDoorDamage(1, 0);
        SetDoorDamage(2, 0);
        SetDoorDamage(3, 0);
        SetDoorDamage(4, 0);
        SetDoorDamage(5, 0);
        SpawnFlyingComponent(5, 1);
        if ((intptr_t)p->m_aCarNodes[5] != 0) {
            RwObject* atomic = 0;
            RwFrameForAllObjects(p->m_aCarNodes[5], (RwObjectCallBack)FindRenderableComponentAtomic, &atomic);
            if (atomic != 0)
                atomic->flags = 0; // RwObject flags (+2)
        }
    }
    CMatrixLink* iVar3 = p->m_matrix;
    p->m_bombFlags &= 0xf8;
    p->m_fHealth = 0.0f;
    p->m_wBombTimer = 0;
    CVector* v = iVar3 != 0 ? &iVar3->pos : p->m_placement.GetPos();
    gCamera.CamShake(0.4f, v->x, v->y, v->z);
    KillPedsInVehicle();
    p->m_vehicleFlagBytes[0] &= 0xaf;
    p->m_bombFlags &= 0xe7;
    p->m_vehicleLowerFlagBytes[1] &= 0x7f;
    p->m_autoFlags &= 0xfe;
    p->field_a00 = 0;
    if (p->m_vehicleFlagBytes[0] & 2) {
        p->m_vehicleFlagBytes[0] &= 0xfd;
        gCarCounts[5]--;
    }
    if (p->m_vehicleFlagBytes[0] & 4) {
        p->m_vehicleFlagBytes[0] &= 0xfb;
        gCarCounts[6]--;
    }
    ChangeLawEnforcerState(0);
    gFireManager.StartFire((CPhysical*)iVar4, (CEntity*)this, 0.8f, 1, 7000, 0);
    CDarkel::RegisterCarBlownUpByPlayer((CVehicle*)this, 0);
    intptr_t iVar5 = (intptr_t)p->m_matrix;
    v = iVar5 != 0 ? &p->m_matrix->pos : p->m_placement.GetPos();
    unsigned int uVar7 = (p->m_modelIndex == 0x1d0) ? 0xc : 7;
    AddExplosion((CEntity*)(intptr_t)this, iVar4, (int)uVar7, *v, 0, 1, -1.0f, 0);
}

// 0x6ff950
void CPlane::Fix() {
    CPlane* param_1 = (CPlane*)(intptr_t)this;
    (&param_1->m_damageManager)->Reset();
    if ((param_1->m_pHandling->m_nModelFlags & 0x100) != 0) {
        (&param_1->m_damageManager)->SetDoorStatus(2, 4);
        (&param_1->m_damageManager)->SetDoorStatus(3, 4);
        (&param_1->m_damageManager)->SetDoorStatus(4, 4);
        (&param_1->m_damageManager)->SetDoorStatus(5, 4);
    }
    this->m_vehicleFlagBytes[2] = this->m_vehicleFlagBytes[2] & 0xfe;
    return;
}

// 0x6ffb50 target: ??_GCPlane@@UAEPAXI@Z

// 0x6ffa40
void CPlane::OpenDoor(CPed* param_2, int param_3, int param_4, float param_5, bool param_6) {
    CPlane* param_1 = this;

    CAutomobile::OpenDoor(param_2, param_3, param_4, param_5, param_6);
    if ((this->m_modelIndex == 0x201) && (gPlaneDoorSlideEnabled != '\0')) {
        CMatrix m(&param_1->m_aCarNodes[param_3]->modelling, false);
        CVector v = m.pos;
        float angle = param_1->m_doors[param_4].m_angle;
        float y = (angle - param_1->m_doors[param_4].m_prevAngle) + m.pos.y;
        v.y = y;
        m.SetTranslate(v.x, v.y, v.z);
        m.UpdateRW();
    }
    return;
}
