// Boundary: unproven: objmap low confidence; CBike methods of the original 0x6e3e90-0x6eb39e range (process control, contact cleanup, ride animation), named by content. The CBike constructor and placement (0x6eb39e-0x6ee540) are in Bike.cpp; the CHandlingMgr accessor and the RwObject callback at the start were merged in from the fragment Entity/Vehicle/BikeControl.cpp.
#include "CullZones.h"
#include "AnimManager.h"
#include "AnimBlendAggregate.h"
#include "Common.h"
#include "Maths.h"
#include "Bike.h"
#include "DataGlobals.h"
#include "ColSphere.h"
#include "ColData.h"
#include "Buoyancy.h"
#include "rw_min.h"
#include "RideAnimData.h"
#include "AnimBlendAssoc.h"
#include "AnimBlendHierarchy.h"
#include "AnimManager.h"
#include "ColLine.h"
#include "Task.h"
#include "Pad.h"
#include "TaskManager.h"
#include "Automobile.h"
#include "SurfaceInfos.h"
#include "PlayerPed.h"
#include "EventGroup.h"
#include "Fx.h"
#include "events/EventClasses.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include "ColModel.h"
#include "ColData.h"
#include <string.h>
#include "BaseModelInfo.h"
#include "VehicleModelInfo.h"
#include "PedIntelligence.h"
#include "Timer.h"
#include "AEAudioGameState.h"
#include "rw_api.h"
#include "events/EventGlobalGroup.h"
#include "HandlingMgr.h"
#include "CarCtrl.h"
#include "CarRoadLinks.h"
#include "ModelInfoClasses.h"
#include "RwHelpers.h"
#include "Stats.h"
#include "Weather.h"
#include "World.h"
#include "tasks/TaskPlaceholders.h"

CVector gBikeAngularDamping_94a578 = CVector(0.9995f, 0.9f, 0.95f); // 0x94a578
int gBikeWheelStates_6e[2]; // 0xca82fc
static float gBikeWheelDrive_6e;   // 0xca830c
float gBikeStoppieDamping_94a5d4 = 0.05f; // 0x94a5d4
float gBikeWheelieLean_94a5d8 = -0.1f; // 0x94a5d8
float gBikeWheelieMoveScale_94a5dc = 0.01f; // 0x94a5dc
CVector gBmxGripRight_94a590 = CVector(0.25f, 0.29f, 0.525f);  // 0x94a590 (model 510)
CVector gMtbGripRight_94a59c = CVector(0.25f, 0.21f, 0.69f);   // 0x94a59c (model 509)
CVector gBikeGripRight_94a584 = CVector(0.25f, 0.29f, 0.525f); // 0x94a584
CVector gBikeGripBone_94a5b4 = CVector(-0.075f, -0.03f, 0.0f); // 0x94a5b4 (in bone 0x18's space)

// 0x6e3e90
tBikeHandlingData* CHandlingMgr::Func_6e3e90(unsigned char a0) { return &m_aBikeHandling[a0 - 162]; }

// 0x6e3ec0
void Func_6e3ec0(RwObject* param_1, RwObject** param_2) {
    if ((param_1->flags & 4) != 0) {
        *param_2 = param_1;
    }
    return;
}

// 0x6e3ff0
float CBike::GetHeightAboveRoad() { return this->m_fHeightAboveRoad; }

// 0x6e4000
void* CBike::GetRideAnimData() { return &m_rideAnimGroup; }

// 0x6e3ee0
CBike::~CBike() {
    GetVehicleAudio().Terminate();
    ((CRideAnimData*)&m_rideAnimGroup)->~CRideAnimData();
    GetLeanMatrix().~CMatrix();
}

// 0x6e7110 target: ??_GCBike@@UAEPAXI@Z

// 0x6e3f60
void CVehicle::OpenDoor(CPed* ped, int component, int door, float openRatio, bool playSound) {}

// 0x6e3f70
float CVehicle::GetDooorAngleOpenRatioU32(int a0) { return 0.0f; }

// 0x6e3fa0
CVector* CVehicle::AddMovingCollisionSpeed(CVector* out, CVector* point) {
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    return out;
}

// 0x6e3fe0
int CBike::GetNumContactWheels() { return m_nNoOfContactWheels; }

// 0x6e3f80
bool CVehicle::IsOpenTopCar() { return false; }

// 0x6e3f90
void CVehicle::BlowUpCarCutSceneNoExtras(int a0, int a1, int a2, int a3) {}

// 0x6e3fc0
bool CVehicle::SetTowLink(CAutomobile* a0, int a1) { return false; }

// 0x6e3fd0
bool CVehicle::BreakTowLink() { return false; }

// 0x6e4010
void CBike::ProcessOpenDoor(CPed* a0, int a1, int a2, int a3, float a4) {}

// 0x6e4020
bool CBike::IsDoorReady(int a0) { return true; }

// 0x6e4030
bool CBike::IsDoorFullyOpen(int a0) { return false; }

// 0x6e4040
bool CBike::IsDoorClosed(int a0) { return false; }

// 0x6e4050
bool CBike::IsDoorMissing(int a0) { return true; }

// 0x6e4060
bool CBike::IsDoorReadyU32(int a0) { return true; }

// 0x6e4070
bool CBike::IsDoorFullyOpenU32(int a0) { return false; }

// 0x6e4080
bool CBike::IsDoorClosedU32(int a0) { return false; }

// 0x6e4090
bool CBike::IsDoorMissingU32(int a0) { return true; }

// 0x6e46c0
// no caller and no `this` use: a free __stdcall function (not proved to be a method)
int __stdcall Func_6e46c0(int a0, int a1, int a2, int a3) { return a2; }


// 0x6e46d0
void __stdcall Func_6e46d0(CEntity* e) {
    if (e->m_type == 3) {
        for (CAnimBlendAssociation* a = FirstAssocWithFlag(e->m_rwObject, 0x1000); a != 0; a = NextAssocWithFlag(a, 0x1000))
            a->flags |= 4;
    }
}

// 0x6e4720
void CBike::ReduceHornCounter() {
#ifdef GTA_PORT
    // Port: the honk counted frames (docs/fps V8, S12): 30 fps ticks.
    if (m_hornTimer && Port30Tick()) {
#else
    if (m_hornTimer) {
#endif
        m_hornTimer = m_hornTimer - 1;
        return;
    }
}

// 0x6e4ea0
bool CBike::Func_6e4ea0() {
    if (m_rearWheelContact == 0) return true;
    return false;
}


// 0x6e4740
void CBike::ApplyBuoyancy() {
    CBike* vehicle = this;
    CVector point, force;
    if (!gBuoyancy.ProcessBuoyancy(vehicle, vehicle->m_buoyancyConstant, &point, &force)) {
        m_vehicleFlagBytes[3] &= ~0x40;
        vehicle->m_physicalFlags &= ~0x8000100;
        return;
    }
    vehicle->m_physicalFlags |= 0x8000000;
    vehicle->ApplyMoveForce(force);
    vehicle->ApplyTurnForce(force, point);
    float step = gTimeStep < 0.01f ? 0.01f : gTimeStep;
    float weight = (float)(vehicle->m_mass * 0.00800000037997961);
    float buoyancy = force.z / (step * weight);
    float handlingForce = vehicle->m_buoyancyConstant;
    if (handlingForce < weight)
        buoyancy *= (float)(weight * 1.0499999523162842 / handlingForce);
    if (vehicle->m_physicalFlags & 1)
        buoyancy = (float)(buoyancy * 1.5);
    float damping = (float)(1.0 - buoyancy * (double)0.05f);
    if (damping < 0.5f)
        damping = 0.5f;
    damping = pow(damping, gTimeStep);
    vehicle->m_vecMoveSpeed *= damping;
    vehicle->m_vecTurnSpeed *= damping;
    float* suspension = m_suspensionCompression;
    if (buoyancy <= (double)0.8f && (buoyancy <= (double)0.4f ||
                                     (suspension[0] != 1.0f && suspension[1] != 1.0f && suspension[2] != 1.0f && suspension[3] != 1.0f))) {
        vehicle->m_physicalFlags &= ~0x100;
        m_vehicleFlagBytes[3] &= ~0x40;
        return;
    }
    vehicle->m_physicalFlags |= 0x100;
    m_vehicleFlagBytes[3] |= 0x40;
    if (vehicle->m_vecMoveSpeed.z < (double)-0.1f)
        vehicle->m_vecMoveSpeed.z = -0.1f;
    // Each occupant of a submerged bike: the player's breath runs down; a rider with the wheels all off the
    // ground is knocked off (event 0x35), otherwise a non-player takes drowning damage (weapon 0x35).
    CPed* occupant = this->m_driver;
    if (occupant) {
        occupant->m_physicalFlags |= 0x8000000;
        if (occupant->IsPlayer() || !(m_bikeFlags & 4)) {
            if (occupant->IsPlayer())
                ((CPlayerPed*)occupant)->HandlePlayerBreath(1, 1.0f);
            if (m_suspensionCompression[0] >= 0.0f && m_suspensionCompression[1] >= 0.0f &&
                m_suspensionCompression[2] >= 0.0f && m_suspensionCompression[3] >= 0.0f) {
                float mass = this->m_mass;
                CEventKnockOffBike ev(this, (CVector*)(&m_vecMoveSpeed.x), &m_vecLastCollisionImpactVelocity, mass, 0.0f, 0x35, 0, 0, 0, true, false);
                occupant->m_intelligence->GetEventGroup()->Add((CEvent*)&ev, false);
                m_vehicleFlagBytes[0] &= ~0x10;
            } else if (!occupant->IsPlayer()) {
                CDamageCalc calc(this, gTimeStep, 0x35, 3, false);
                CEventDamage ev(this, gTimeMs, 0x35, 3, 0, false, true);
                if (ev.CEventDamage::AffectsPed(occupant))
                    calc.ComputeDamageResponse(occupant, &ev.response, true);
                else
                    ev.response.field_a = 1;
                occupant->m_intelligence->GetEventGroup()->Add((CEvent*)&ev, false);
            }
        }
    } else
        m_vehicleFlagBytes[0] &= ~0x10;
    for (int seat = 0; seat < m_nMaxPassengers; ++seat) {
        CPed* passenger = m_passengers[seat];
        if (!passenger)
            continue;
        passenger->m_physicalFlags |= 0x8000000;
        if (!passenger->IsPlayer() && (m_bikeFlags & 4))
            continue;
        if (passenger->IsPlayer())
            ((CPlayerPed*)passenger)->HandlePlayerBreath(1, 1.0f);
        if (m_suspensionCompression[0] >= 0.0f && m_suspensionCompression[1] >= 0.0f &&
            m_suspensionCompression[2] >= 0.0f && m_suspensionCompression[3] >= 0.0f) {
            float mass = this->m_mass;
            CEventKnockOffBike ev(this, (CVector*)(&m_vecMoveSpeed.x), &m_vecLastCollisionImpactVelocity, mass, 0.0f, 0x35, 0, 0, 0, false, false);
            passenger->m_intelligence->GetEventGroup()->Add((CEvent*)&ev, false);
        } else if (!passenger->IsPlayer()) {
            CDamageCalc calc(this, gTimeStep, 0x35, 3, false);
            CEventDamage ev(this, gTimeMs, 0x35, 3, 0, false, true);
            if (ev.CEventDamage::AffectsPed(passenger))
                calc.ComputeDamageResponse(passenger, &ev.response, true);
            else
                ev.response.field_a = 1;
            passenger->m_intelligence->GetEventGroup()->Add((CEvent*)&ev, false);
        }
    }
}

// 0x6e4d40
void CBike::ProcessControlCollisionCheck(int applyVelocity) {
    CMatrix saved(*m_matrix);
    m_flags &= ~0x10;
    SkipPhysics();
    m_physicalFlags &= 0xffff6fff;
    m_movedDistance = 0.0f;
    float* suspension = m_suspensionCompression;
    suspension[0] = 1.0f;
    suspension[1] = 1.0f;
    suspension[2] = 1.0f;
    suspension[3] = 1.0f;
    if ((char)applyVelocity) {
        ApplyMoveSpeed();
        ApplyTurnSpeed();
        for (unsigned short i = 0; ProcessCollisionSectors() && i++ < 5;) {
            static_cast<CMatrix&>(*m_matrix) = saved;
            ApplyMoveSpeed();
            ApplyTurnSpeed();
        }
    } else {
        bool collisionFlag = m_flagBits.bit0;
        m_flagBits.bit0 = 0;
        ProcessCollisionSectors();
        m_flagBits.bit0 = collisionFlag;
    }
    m_flags = (m_flags & ~0x10) | 0x20;
}

// 0x6e4ec0
void CBike::RemoveRefsToVehicle(CEntity* contact) {
    CEntity** contacts = (CEntity**)m_aGroundPhysicalPtrs;
    if (contacts[0] == contact)
        contacts[0] = 0;
    if (contacts[1] == contact)
        contacts[1] = 0;
    if (contacts[2] == contact)
        contacts[2] = 0;
    if (contacts[3] == contact)
        contacts[3] = 0;
}

// The world position of bike node a0 (frames at +0x5a0) is written to out; a missing node is reported.
// 0x6e40f0
void CBike::GetComponentWorldPosition(int a0, CVector* out) {
    RwFrame* frame = m_aBikeNodes[a0];
    if (frame) {
        RwMatrix* ltm = RwFrameGetLTM(frame);
        *out = ltm->pos;
    } else
        printf("BikeNode missing: %d %d\n", m_modelIndex, a0);
}

// 0x6e4140
bool CBike::IsComponentPresent(int component) { return (bool)m_aBikeNodes[component]; }

// 0x6e5810
void CBike::Fix() {
    m_vehicleFlagBytes[2] &= ~1;
    m_bikeFlags &= ~0x40;
    this->m_wheelStatus[0] = 0;
    this->m_wheelStatus[1] = 0;
}

// 0x6e5830
void CBike::SetupDamageAfterLoad() {}

// the driver's random remark (speech 0x16) every 45 frames or so, when the bike isn't horn-silenced
// (+0x45c 0 / 0xffff or status 5) and +0x514 is clear: +0x519 counts down, then a new rand() & 0x7f - 0x6a;
// its low 3 bits 2..3 speak only with +0x3db bit 0, 4..7 always
// 0x6e5840
void CBike::PlayCarHorn() {
    unsigned short h = this->m_nAlarmState;
    if (h && h != 0xffff && (m_typeStatus & 0xf8) != 0x28)
        return;
    if (this->m_hornTimer)
        return;
    if (m_nCarHornTimer) {
#ifdef GTA_PORT
        // Port: the delay between honks / remarks counted frames (docs/fps V8): it counts 30 fps ticks.
        if (Port30Tick())
#endif
        m_nCarHornTimer--;
        return;
    }
    unsigned char r = (unsigned char)((rand() & 0x7f) - 106);
    m_nCarHornTimer = r;
    unsigned low = r & 7;
    if (low < 2) {
    } else if (low < 4) {
        if (!this->m_driver || !(m_autoPilot.m_nCarCtrlFlags & 1)) {
            this->m_hornTimer = 0x2d;
            return;
        }
        this->m_driver->Say(0x16, 0, 1.0f, 0, 0, 0);
    } else {
        if (this->m_driver)
            this->m_driver->Say(0x16, 0, 1.0f, 0, 0, 0);
        return;
    }
    this->m_hornTimer = 0x2d;
}

// 0x6e5900
void CBike::PlayHornIfNecessary() {
    if (m_autoPilot.m_nCarCtrlFlags & 3)
        PlayCarHorn();
}

// 0x6e5920
void CBike::CalculateLeanMatrix() {
    if (m_bLeanMatrixCalculated)
        return;
    CBike* vehicle = this;
    float lean = this->m_leanAngle;
    CMatrix rotation;
    rotation.m_attached = 0;
    rotation.m_ownsAttached = 0;
    rotation.SetRotateX((float)(fabsf(lean) * (double)-0.05f));
    rotation.RotateY(lean);
    CMatrix* leanMatrix = &GetLeanMatrix();
    *leanMatrix = *vehicle->m_matrix;
    *leanMatrix = *leanMatrix * rotation;
    float cosine = cos(lean);
    float height = vehicle->GetColModel()->m_vecMin.z;
    // The original does these two vector operators inline (no call to 0x410200 / 0x410280): plain arithmetic here.
    CVector at = vehicle->m_matrix->at;
    CVector delta = CVector((1.0f - cosine) * (height * at.x), (1.0f - cosine) * (height * at.y), (1.0f - cosine) * (height * at.z));
    m_bLeanMatrixCalculated = 1;
    leanMatrix->pos.x += delta.x;
    leanMatrix->pos.y += delta.y;
    leanMatrix->pos.z += delta.z;
}

// 0x6e5aa0
bool CBike::IsRoomForPedToLeaveCar(int a0, int a1) { return true; }

// 0x6e7100
float CBike::FindWheelWidth(int a0) { return 0.15f; }


__forceinline CVector GetBikeFramePosition(RwFrame* frame, RwFrame* root) {
    float matrix[16];
    memcpy(matrix, &frame->modelling, sizeof(matrix));
    for (RwFrame* parent = (RwFrame*)frame->object[1]; parent && parent != root; parent = (RwFrame*)parent->object[1])
        RwMatrixTransform((RwMatrix *)matrix, &parent->modelling, (RwOpCombineType)2);
    CVector position = CVector(matrix[12], matrix[13], matrix[14]);
    return position;
}


// 0x6e7210
void CBike::SetupSuspensionLines() {
    CBaseModelInfo* model = gModelInfos[m_modelIndex];
    CColModel* col = model->m_pColModel;
    CColData* data = col->m_pColData;
    CColLine* lines = data->m_pLines;
    RwFrame* root = this->m_rwObject->parent;
    tHandlingData* handling = m_pHandling;
    bool firstSetup = lines[1].start.z == 99999.99f;
    bool buildLines = lines[0].start.z == 99999.99f;
    for (int i = 0; i < 4; ++i) {
        int wheel = i / 2;
        CVector point;
        if (buildLines) {
            RwFrame* frame;
            float wheelSize;
            // The original keeps one case per line (i), each with its own wheel-size call (0x6e72dd, 0x6e7304,
            // 0x6e731e); the last two cases share the call tail, which the compiler merged.
            switch (i) {
            case 0:
                frame = m_aBikeNodes[4];
                wheelSize = ((CVehicleModelInfo*)model)->GetWheelSize(true) * 0.25;
                break;
            case 1:
                frame = m_aBikeNodes[4];
                wheelSize = ((CVehicleModelInfo*)model)->GetWheelSize(true) * -0.25;
                break;
            case 2:
                frame = m_aBikeNodes[5];
                wheelSize = ((CVehicleModelInfo*)model)->GetWheelSize(false) * 0.25;
                break;
            default:
                frame = m_aBikeNodes[5];
                wheelSize = ((CVehicleModelInfo*)model)->GetWheelSize(false) * -0.25;
                break;
            }
            point = GetBikeFramePosition(frame, root);
            if (!(i & 1))
                m_aWheelOrigHeights[wheel] = point.z;
            if (i == 2) {
                RwFrame* swingArm = this->m_aBikeNodes[3];
                float length = 0.0f;
                if (swingArm) {
                    CVector pivot = GetBikeFramePosition(swingArm, root);
                    float y = point.y - pivot.y;
                    float z = point.z - pivot.z;
                    length = sqrtf(z * z + y * y);
                }
                this->m_fSwingArmLength = length;
            }
            point.y += wheelSize;
        } else {
            point.x = lines[i].start.x;
            point.y = lines[i].start.y;
            point.z = m_aWheelOrigHeights[wheel];
        }
        float upper = handling->m_fSuspensionUpperLimit;
        point.z += upper;
        lines[i].start = point;
        // the lower end uses the model's wheel size again (0x6e7488 / 0x6e7490), not the scaled one above
        point.z = (float)((handling->m_fSuspensionLowerLimit - upper) -
                          ((CVehicleModelInfo*)model)->m_fWheelSize[wheel] * 0.5 + point.z);
        lines[i].end = point;
        m_springLength[i] = upper - handling->m_fSuspensionLowerLimit;
        m_lineLength[i] = lines[i].start.z - lines[i].end.z;
    }
    if (buildLines) {
        CVector fork = GetBikeFramePosition(this->m_aBikeNodes[2], this->m_aBikeNodes[2]);
        this->m_fForkYOffset = fork.y;
        this->m_fForkZOffset = fork.z;
    }
    float height = (float)(((CVehicleModelInfo*)model)->m_fWheelSizeFront * 0.5 +
                           (1.0 - 1.0 / (handling->m_fSuspensionForceLevel * 4.0)) * this->m_springLength[0] - lines[0].start.z);
    this->m_fHeightAboveRoad = height;
    for (int i = 0; i < 2; ++i)
        m_aWheelSuspensionHeights[i] = (float)(((CVehicleModelInfo*)model)->m_fWheelSize[i] * 0.5 - height);
    if (lines[0].end.z < col->m_vecMin.z)
        col->m_vecMin.z = lines[0].end.z;
    float minLength = sqrtf(col->m_vecMin.z * col->m_vecMin.z + col->m_vecMin.x * col->m_vecMin.x +
                            col->m_vecMin.y * col->m_vecMin.y);
    float maxLength = sqrtf(col->m_vecMax.y * col->m_vecMax.y + col->m_vecMax.x * col->m_vecMax.x +
                            col->m_vecMax.z * col->m_vecMax.z);
    // the false arm recomputes the square root (0x6e768c): the original wrote the expression in both arms
    float radius = minLength > maxLength
                       ? minLength
                       : sqrtf(col->m_vecMax.x * col->m_vecMax.x + col->m_vecMax.y * col->m_vecMax.y +
                               col->m_vecMax.z * col->m_vecMax.z);
    if (col->m_boundSphere.m_radius < radius)
        col->m_boundSphere.m_radius = radius;
    if ((handling->m_nModelFlags & 0x40000000) && firstSetup) {
        float clearance = (float)(0.25 - height);
        CColSphere* spheres = data->m_pSpheres;
        for (int i = 0; i < (short)data->m_nNumSpheres; ++i) {
            CColSphere* sphere = spheres + i;
            float& z = sphere->m_center.z;
            float& r = sphere->m_radius;
            if (z - r < clearance) {
                if (r > 0.4f) {
                    r = z - clearance;
                    if (r < 0.4f)
                        r = 0.4f;
                }
                z = r + clearance;
            }
        }
    }
}

// a collision's impulse (by its direction against the bike's axes) knocks the rider (and passenger) off:
// CEventKnockOffBike (weapon 0x31) to each; false when nobody fell
// 0x6e4170
bool ApplyBikeImpact(CVehicle* bike, float impulse, unsigned short piece, CEntity* source, // bikes, and quads (subtype 2) from 0x6d5600
                     CVector* point, CVector* direction) {
    CPed* driver = bike->m_driver;
    float damage = (float)(impulse * 800.0 / bike->m_mass);
    if (!(bike->m_typeStatus & 0xf8)) {
        damage = (float)(damage * 0.75);
        if (driver)
            damage = (float)((1.0 - driver->GetBikeRidingSkill() * 0.5) * damage);
    } else if (driver && (driver->m_nThirdPedFlags & 0x18000000) != 0x10000000)
        damage = (float)((1.0 - driver->GetBikeRidingSkill() * (double)0.6f) * damage);
    driver = bike->m_driver;
    if (!driver || driver->m_pedState != 0x32)
        return false;
    if (!(1e+01f < damage))
        return false;
    CTaskManager* tasks = driver->m_intelligence->GetTaskManager();
    if (tasks->GetActiveTask() && tasks->GetActiveTask()->GetTaskType() == 0x3fe &&
        driver->m_pedType != 6)
        return false;

    CMatrixLink* m = bike->m_matrix;
    CVector& dir = *direction;
    float k;
    float upDot = fabsf(m->up.y * dir.y + dir.x * m->up.x + m->up.z * dir.z);
    if (upDot > 0.8500000238418579) {
        float vertical = dir.y * 0.0f + dir.x * 0.0f + dir.z;
        if (vertical < 0.0f)
            vertical = 0.0f;
        else {
            CVector worldUp = CVector(0.0f, 0.0f, 1.0f);
            vertical = DotProduct(dir, worldUp);
        }
        if (vertical < 0.8500000238418579)
            vertical = 0.0f;
        k = (float)(7.0 * vertical * vertical + (double)0.6f);
    } else
        k = 0.6f;
    float back = 1.5f;
    if (m->at.z < 0.0f)
        k = 5.0f;
    float front = 0.05f;
    if (bike->m_modelIndex == 468 || bike->m_nVehicleSubType == 2) {
        if (bike->m_modelIndex != 468)
            back = 3.0f;
        k = (float)(k * (double)0.65f);
        front = 0.0375f;
    }
    if (bike->m_driver) {
        float up = m->up.y * dir.y + m->up.x * dir.x + m->up.z * dir.z;
        if (up > 0.0f)
            k = (float)((1.0 - bike->m_driver->GetBikeRidingSkill() * (double)0.6f) * k);
    }
    m = bike->m_matrix;
    float along = m->at.y * dir.y + dir.x * m->at.x + m->at.z * dir.z;
    float ahead = along < 0.0f ? 0.0f : along;
    along = m->at.y * dir.y + m->at.x * dir.x + m->at.z * dir.z;
    float behind = along > 0.0f ? 0.0f : along;
    float upAbs = fabsf(m->up.y * dir.y + dir.x * m->up.x + m->up.z * dir.z);
    float rightAbs = fabsf(m->right.y * dir.y + m->right.x * dir.x + m->right.z * dir.z);
    driver = bike->m_driver;
    damage = (float)((rightAbs * (double)0.45f + upAbs * k + ahead * front - behind * back) * damage);
    bool knocked;
    if (driver->IsPlayer() && CamStairsForPlayer() && FindZoneWithStairsAttributeForPlayer()) {
        damage = 0.0f;
        knocked = false;
    } else
        knocked = 75.0f < damage;
    if (!knocked) {
        if ((driver->m_nThirdPedFlags & 0x18000000) != 0x18000000)
            return false;
        if (!(2e+01f < damage))
            return false;
    }
    driver = bike->m_driver;
    if (driver && (driver->m_nThirdPedFlags & 0x18000000) == 0x8000000)
        return false;
    CPed* passenger = bike->m_passengers[0];
    if (passenger && (passenger->m_nThirdPedFlags & 0x18000000) == 0x8000000)
        return false;
    float flat[2] = {(float)(dir.x * -1.0), (float)(dir.y * -1.0)};
    int quadrant = -10;
    if (driver) {
        quadrant = driver->GetDirectionQuadrant(flat);
        CEventKnockOffBike ev(bike, (CVector*)(&bike->m_vecMoveSpeed.x), direction, impulse, (float)(damage * (double)0.05f), 0x31,
                              quadrant, 0, 0, true, false);
        bike->m_driver->m_intelligence->GetEventGroup()->Add((CEvent*)(&ev), false);
    }
    passenger = bike->m_passengers[0];
    if (passenger) {
        if (quadrant == -10)
            quadrant = passenger->GetDirectionQuadrant(flat);
        CEventKnockOffBike ev(bike, (CVector*)(&bike->m_vecMoveSpeed.x), direction, impulse, (float)(damage * (double)0.05f), 0x31,
                              quadrant, 0, 0, false, false);
        bike->m_passengers[0]->m_intelligence->GetEventGroup()->Add((CEvent*)(&ev), false);
    }
    return true;
}

// 0x6e7780
void CBike::VehicleDamage(float impulse, unsigned short, CEntity*, CVector*, CVector*, int) {
    CBike* bike = this;
    if (!(impulse <= 0.0f && 1.0f <= m_collisionImpulse) || !((char)bike->m_vehicleFlagBytes[2] & 0x20))
        return;

    unsigned status = m_typeStatus >> 3;
    impulse = m_collisionImpulse;
    if (status == 0 && GetPercentageProgress() >= 100.0f)
        impulse *= 0.5f;
    unsigned char& bikeFlags = this->m_bikeFlags;
    if (impulse > 20.0f)
        bikeFlags &= ~0x10;
    CEntity* hit = m_collisionEntity;
    ApplyBikeImpact(this, m_collisionImpulse, this->m_collisionPiece, hit,
                    &bike->m_vecLastCollisionPosn, &bike->m_vecLastCollisionImpactVelocity);
    hit = m_collisionEntity;
    if (hit && (hit->m_typeStatus & 7) == 2) {
        bike->m_nLastWeaponDamageType = 0x31;
        this->m_pLastDamageEntity = hit;
        hit->RegisterReference(&bike->m_pLastDamageEntity);
    }
    if ((m_physicalFlags & 0x100000) ||
        (hit && (hit->m_typeStatus & 7) == 1 && DotProduct(this->m_vecLastCollisionImpactVelocity, m_matrix->at) > 0.6f))
        return;

    float& health = this->m_fHealth;
    if (impulse > 25.0f && status != 5) {
        CVehicle* playerVehicle = FindPlayerVehicle(-1, false);
        // The original calls FindPlayerVehicle(-1, false) at each reference (0x560da0 x7): same here.
        if ((bike->m_vehicleFlagBytes[0] & 1) && playerVehicle && hit == FindPlayerVehicle(-1, false) && status != 4 &&
            ((CVector*)(&m_vecMoveSpeed.x))->Magnitude() <= ((CVector*)(&FindPlayerVehicle(-1, false)->m_vecMoveSpeed.x))->Magnitude() &&
            ((CVector*)(&FindPlayerVehicle(-1, false)->m_vecMoveSpeed.x))->Magnitude() > (double)0.1f)
            FindPlayerPed(-1)->RaiseWantedLevel(1);

        float damage = (impulse - 25.0f) * bike->m_pHandling->m_fCollisionDamageMultiplier;
        if (damage > 0.0f) {
            CPed* driver = this->m_driver;
            if (damage > 20.0f && driver && hit && (hit->m_typeStatus & 7) == 2 &&
                (FindPlayerVehicle(-1, false) != this || ((CVehicle*)hit)->m_nCreatedBy != 2) && ((CVehicle*)hit)->m_driver) // hit is a vehicle (type 2)
                driver->Say(0x42, 0, 1.0f, 0, 0, 0);
            float oldHealth = health;
            if (FindPlayerVehicle(-1, false) == this)
                damage = (char)bike->m_vehicleFlagBytes[1] & 0x80 ? damage / 6.0f : damage * 0.5f;
            else if ((char)bike->m_vehicleFlagBytes[1] & 0x80)
                damage /= 12.0f;
            else if (hit && hit == FindPlayerVehicle(-1, false))
                damage /= 1.5f;
            else
                damage *= 0.25f;
            health -= damage;
            if (health <= 1.0f && oldHealth > 1.0f)
                health = 1.0f;
        }
    }
    if (health < 250.0f && !(bikeFlags & 0x40)) {
        this->m_fireTimer = 0.0f;
        bikeFlags |= 0x40;
        this->m_fireDamageEntity = hit;
        if (hit)
            hit->RegisterReference(&bike->m_fireDamageEntity);
    }
}

// 0x6e5090
void CBike::DoBurstAndSoftGroundRatios() {
    CBaseModelInfo* model = gModelInfos[m_modelIndex];
    const CVector& forward = m_matrix->up;
    float speed = fabsf(m_vecMoveSpeed.x * forward.x + m_vecMoveSpeed.y * forward.y + m_vecMoveSpeed.z * forward.z);
    float* ratio = m_suspensionCompression;
    const float* springs = m_springLength;
    const float* rayLengths = m_lineLength;
    const float* spinAngle = m_wheelRotation;
    const float* spinSpeed = m_wheelSpeed;
    bool checkSurface[4] = {true, true, true, true};

    for (int wheel = 0; wheel < 2; ++wheel) {
        int first = wheel * 2;
        int second = first + 1;
        unsigned char state = m_wheelStatus[wheel];
        if (state == 2) {
            ratio[first] = 1.0f;
            ratio[second] = 1.0f;
        } else if (state == 1) {
            float draw = (float)((rand() & 0xffff) * 0.000030517578125);
            unsigned short speedFactor = (unsigned short)(int)(speed * 40.0);
            if ((int)(draw * (speedFactor + 98)) < 100) {
                float adjustment = (float)((rayLengths[first] - springs[first]) * (double)0.2f / rayLengths[first]);
                float firstRatio = ratio[first] + adjustment;
                float secondRatio = ratio[second] + adjustment;
                ratio[first] = firstRatio < 1.0f ? firstRatio : 1.0f;
                ratio[second] = secondRatio < 1.0f ? secondRatio : 1.0f;
            }
        } else if ((ratio[first] < 1.0f && m_wheelColPoints[first].surfaceB == 0xb2) ||
                   (ratio[second] < 1.0f && m_wheelColPoints[second].surfaceB == 0xb2)) {
            float circumferenceScale = (float)(1.5 / (((CVehicleModelInfo*)model)->m_fWheelSize[wheel] * 0.5));
            if (speed > 0.3f)
                circumferenceScale = (float)(speed / (double)0.3f * circumferenceScale);
            float phase = spinAngle[wheel] / circumferenceScale;
            phase -= floor(phase);
            float nextPhase = (spinAngle[wheel] + spinSpeed[wheel] * gTimeStep) / circumferenceScale;
            nextPhase -= floor(nextPhase);
            if ((spinSpeed[wheel] > 0.0f && nextPhase < phase) ||
                (spinSpeed[wheel] < 0.0f && phase < nextPhase)) {
                float adjustment = (float)((rayLengths[first] - springs[first]) * (double)0.3f / rayLengths[first]);
                float firstRatio = ratio[first] - adjustment;
                float secondRatio = ratio[second] - adjustment;
                ratio[first] = firstRatio > (double)0.2f ? firstRatio : 0.2f;
                ratio[second] = secondRatio > (double)0.2f ? secondRatio : 0.2f;
            }
        } else {
            continue;
        }
        checkSurface[first] = false;
        checkSurface[second] = false;
    }

    for (int i = 0; i < 4; ++i) {
        if (!checkSurface[i] || !(ratio[i] < 1.0f) ||
            gSurfaceInfos.GetAdhesionGroup(m_wheelColPoints[i].surfaceB) != CSurfaceEntry::ADHESION_SAND || m_modelIndex == 0x1b0)
            continue;
        float compressionRate = 0.25f;
        unsigned handling = this->m_nHandlingFlags;
        if (handling & 0x200000)
            compressionRate = 0.1f;
        else if (handling & 0x100000)
            compressionRate = 0.15f;
        double strength = 1.0 - speed * (double)0.7f / (double)0.3f - gWetRoads * (double)0.7f;
        if (strength < (double)0.4f)
            strength = (double)0.4f;
        ratio[i] = (float)((rayLengths[i] - springs[i]) * compressionRate * strength / rayLengths[i] + ratio[i]);
        if (ratio[i] > 1.0f)
            ratio[i] = 1.0f;
    }
}


static inline float Square(float x) { return x * x; }

// 0x6e7b10
void CBike::ProcessControl() {
    CColData* collisionData = GetColModel()->m_pColData;
    CBaseModelInfo* model = gModelInfos[m_modelIndex];
    int flags = 0;
    GetVehicleAudio().Service();
    m_hasWheelContactEntity = false;
    m_scannedForPeds = false;
    m_bLeanMatrixCalculated = 0;
    m_nBrakesOn = 0;
    m_bikeFlags &= 0xdf;
    if (gReplayMode == 1)
        return;
    ProcessCarAlarm();
    this->UpdatePreviousDriver();
    UpdateClumpAlpha();
    if (m_driver && (m_driver->IsPlayer() || (m_passengers[0] && m_passengers[0]->IsPlayer()))) {
        if (m_nTestPedCollision == 1)
            m_nTestPedCollision = 2;
        else if (m_nTestPedCollision < 1)
            m_nTestPedCollision = 1;
    } else
        m_nTestPedCollision = 0;
    ProcessAI(&flags);
    unsigned char status = m_status;
    if (status == 2)
        return;

    if ((m_bikeFlags & 0x10) &&
        (fabsf(m_matrix->right.z) > 0.35f || fabsf(m_matrix->up.z) > 0.5f))
        m_bikeFlags &= ~0x10;

    CVector damping;
    // The early initialization gives the resting lean blend its x87 evaluation order at 0x6e85c3.
    float restWeight = 0.0f;
    tHandlingData*& handling = m_pHandling;
    if (!(flags & 2) && !(m_bikeFlags & 0x18)) {
        m_vecCentreOfMass.x = m_pHandling->m_vecCentreOfMass.x;
        m_vecCentreOfMass.y = m_pHandling->m_vecCentreOfMass.y;
        tBikeHandlingData* bikeHandling = m_BikeHandling;
        m_vecCentreOfMass.z = bikeHandling->m_fNoPlayerCOMz;
    } else {
        float dampingScale = 1.0f;
        // Steam copies z before x and y. The wheel calls keep this whole vector live.
        memcpy(&damping.z, &gBikeAngularDamping_94a578.z, sizeof(float));
        memcpy(&damping, &gBikeAngularDamping_94a578, 2 * sizeof(float));
        CVector angular = Multiply3x3_VM(m_vecTurnSpeed, *m_matrix);
        if ((m_typeStatus >> 3) == 0) {
            if (m_suspensionCompression[0] >= 1.0f && m_suspensionCompression[1] >= 1.0f) {
                dampingScale = 100.0f;
                float stat = (float)(GetStatModifier(13) * (double)0.2f);
                if ((m_suspensionCompression[2] < 1.0f || m_suspensionCompression[3] < 1.0f) && m_matrix->up.z > 0.0f) {
                    CMatrix* mm = m_matrix;
                    damping.x -= stat * fabsf(m_BikeHandling->m_fWheelieAng - mm->up.z) > (double)0.05f
                                     ? (double)0.05f
                                     : stat * fabsf(m_BikeHandling->m_fWheelieAng - m_matrix->up.z);
                } else
                    damping.x = 0.98f;
            } else if (m_contactTime[2] <= 0.0f && m_contactTime[3] <= 0.0f) {
                dampingScale = 100.0f;
                float limit = (float)(GetStatModifier(13) * (double)0.075f);
                float stat = (float)(GetStatModifier(13) * 0.25);
                if (m_matrix->up.z < 0.0f) {
                    // The unclamped arm reloads both pitch operands in the original.
                    const float& pitch = m_BikeHandling->m_fStoppieAng;
                    damping.x = (float)(((limit < stat * fabsf((m_BikeHandling->m_fStoppieAng - m_matrix->up.z)) ? limit : stat * fabsf(pitch - m_matrix->up.z)) + (double)0.9f) * damping.x);
                }
            }
        }

        // These groupings and the turn offset below preserve MSVC x87 operand order.
        damping.x = damping.x * (1.0f / ((angular.x * dampingScale) * angular.x + 1.0f));
        damping.y = (1.0f / ((1000.0f * angular.y) * angular.y + 1.0f)) * damping.y;
        damping.x = pow(damping.x, CTimer::GetTimeStep());
        damping.y = pow(damping.y, CTimer::GetTimeStep());
        float rightDelta = angular.x * damping.x - angular.x;
        float forwardDelta = angular.y * damping.y - angular.y;
        CMatrix* matrix = m_matrix;
        CVector turnForce;
        // Each rotation and its force offset share one stack slot at -0x38.
        {
            turnForce = -1.0f * matrix->at * forwardDelta * m_turnMass;
            CVector turnOffset;
            const CVector& rotatedCentre = *RotateVectorTo(&turnOffset, *matrix, m_vecCentreOfMass);
            turnOffset.Set(rotatedCentre.x + matrix->right.x, rotatedCentre.y + matrix->right.y, rotatedCentre.z + matrix->right.z);
            ApplyTurnForce(turnForce, turnOffset);
        }
        matrix = m_matrix;
        const CVector& up = matrix->at;
        turnForce = up * rightDelta * m_turnMass;
        {
            CVector turnOffset;
            const CVector& rotatedCentre = *RotateVectorTo(&turnOffset, *matrix, m_vecCentreOfMass);
            const CVector& forwardAxis = matrix->up;
            turnOffset.Set(matrix->up.x + rotatedCentre.x, (forwardAxis.y + rotatedCentre.y), forwardAxis.z + rotatedCentre.z);
            ApplyTurnForce(turnForce, turnOffset);
        }
        status = m_status;
        if (status != 0) {
            m_vecCentreOfMass = handling->m_vecCentreOfMass;
        }
    }

    // Bind before the first direct gTimeStep read for the multiplier load order at 0x6eb0d0.
    const float& wheelieLean = gBikeWheelieLean_94a5d8;
    CVector motion;
    bool rest = false;
    if (!(bool)((m_flags >> 4) & 1) && (status == 4 || status == 5) && !(m_bikeFlags & 8)) {
        // The original tests the last suspension line four times (sic).
        bool forcedRest = false;
        if (!(m_vehicleFlagBytes[3] & 1) && m_vecMoveSpeed.x == 0.0f &&
            m_vecMoveSpeed.y == 0.0f && m_vecMoveSpeed.z == 0.0f &&
            (m_previousCompression[3] != 1.0f ||
             m_previousCompression[3] != 1.0f ||
             m_previousCompression[3] != 1.0f ||
             m_previousCompression[3] != 1.0f))
            forcedRest = true;
        float velocityThreshold = status == 5 ? 0.006f : 0.003f;
        float turnThreshold = status == 5 ? 0.0015f : 0.003f * 0.3f;
        float maxDistance = status == 5 ? 0.015f : 0.005f;
        CVector& averagedSpeed = m_vecForce;
        motion.Set(averagedSpeed.x + m_vecMoveSpeed.x, averagedSpeed.y + m_vecMoveSpeed.y, averagedSpeed.z + m_vecMoveSpeed.z);
        averagedSpeed = motion / 2.0f;
        CVector& averagedTurn = m_vecTorque;
        motion.Set(m_vecTorque.x + m_vecTurnSpeed.x, averagedTurn.y + m_vecTurnSpeed.y, averagedTurn.z + m_vecTurnSpeed.z);
        averagedTurn = motion / 2.0f;
        // The PC build calls the out-of-line MagnitudeSqr for both averages (0x6e82ab, 0x6e82d8).
        if ((averagedSpeed.MagnitudeSqrCall() <= Square(velocityThreshold * gTimeStep) &&
             averagedTurn.MagnitudeSqrCall() <= Square(turnThreshold * gTimeStep) &&
             GetDistanceTravelled() < maxDistance) ||
            forcedRest) {
#ifdef GTA_PORT
            // Port: the 10-frame wait before a bike is put to rest counted frames (docs/fps V18): 30 fps ticks until
            // it is reached; at rest (10, clamped back each frame) it still counts every frame, as the original.
            if (Port30Tick() || m_restFrames >= 10)
#endif
            ++m_restFrames;
            if (m_restFrames > 10 || forcedRest) {
                if (!MapCouldMoveInThisArea(PLACEABLE_POS(this)->x, PLACEABLE_POS(this)->y)) {
                    if (!forcedRest || m_restFrames > 10)
                        m_restFrames = 10;
                    rest = true;
                    m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
                    m_vecTurnSpeed = CVector(0.0f, 0.0f, 0.0f);
                }
            }
        } else
            m_restFrames = 0;
    }
    for (int i = 0; i < 4; ++i) {
        if (m_aGroundPhysicalPtrs[i]) {
            m_hasWheelContactEntity = true;
            if (bForceProcessControl && (bool)((m_aGroundPhysicalPtrs[i]->m_flags >> 5) & 1)) {
                m_flags |= 0x40;
                return;
            }
        }
    }
    if (m_hasWheelContactEntity) {
        rest = false;
        m_restFrames = 0;
    }
    // The pre-wheel velocity and the later rotated centre share -0x98.
    CVector centre;
    float stoppieDamping;
    this->VehicleDamage(0.0f, 0, 0, 0, 0, 0x31);
    bool horizontalForce = false;
    if (GetDamageImpulseMagnitude() > 0.0f &&
        fabsf(DotProduct(m_vecLastCollisionImpactVelocity, m_matrix->GetRight())) > 0.5f &&
        m_vecMoveSpeed.MagnitudeSqr() < (double)0.1f)
        horizontalForce = true;
    else if (m_bikeFlags & 8)
        horizontalForce = true;

    // End the world-up vector's lifetime before taking the address of the
    // final force point so the earlier division results can share -0xd8.
    {
        CVector worldUp;
        if (rest) {
            SkipPhysics();
            unsigned char tilt = m_bikeFlags >> 4;
            m_vehicleFlagBytes[3] &= 0xde;

            if ((tilt & 1) && m_leanInput < (PI / 9.0f))
                m_leanInput = (float)(m_leanInput + gTimeStep * (double)(PI / 180.0f));
            if (tilt & 1) {
                restWeight = pow(0.97f, gTimeStep);
                // max(-1, min(1, z)) with macro-style double evaluation: the original tests the upper bound twice.
                static const float maxSin = 1.0f;
                float angle = asin(-1.0 > (maxSin < m_matrix->right.z ? maxSin : m_matrix->right.z) ? -1.0f : (maxSin < m_matrix->right.z ? maxSin : m_matrix->right.z));
                m_leanTarget = (float)(restWeight * m_leanTarget - (angle + (double)(PI / 12.0f)) * (1.0 - restWeight));
                m_leanAngle = m_leanTarget;
            }
        } else {
            // Provisional match aid. MSVC counts both flag uses for stack allocation,
            // then merges the tests at 0x6e85f6.
            if (!(m_vehicleFlagBytes[3] & 1)) {
                ProcessControlCollisionCheck(1);
                if (flags & 2)
                    goto steeringDone;
            } else if (flags & 2) {
                goto steeringDone;
            }
            if (!(m_bikeFlags & 0x18)) {
                float& steer = m_steerAngle;
                if (m_matrix->right.z < 0.0f) {
                    if (steer > -0.4363323152065277)
                        steer = (float)(steer - gTimeStep * 0.008726646192371845);
                } else if (steer < 0.4363323152065277)
                    steer = (float)(steer + gTimeStep * 0.008726646192371845);
            }

        steeringDone:
            float savedResistance = m_airResistance;
            if ((m_typeStatus & 0xf8) == 0 && m_driver) {
                CAnimBlendAssociation* GetAssociation(RwObject* clump, int id); // 0x4e07c0
                RwObject* rw = m_driver->m_rwObject;
                CAnimBlendAssociation* animation = GetAssociation(rw, 0xc7);
                if (animation && animation->GetBlendAmount() > 0.5f) {
                    if (animation->GetAnimTime() > (double)0.06f && animation->GetAnimTime() < 0.14f) {
                        bool DoExtraAirResistanceForPlayer(); // 0x7608f0
                        if (DoExtraAirResistanceForPlayer())
                            m_airResistance = (float)(m_airResistance * (double)0.85f);
                        else
                            m_airResistance = (float)(m_airResistance * (double)0.6f);
                        if (GetGasPedal() > 0.5f) {
                            CMatrix* mm = m_matrix;
                            // MSVC calls the visible dot product and keeps the matrix base across the call.
                            if (DotProduct(m_vecMoveSpeed, mm->up) > 0.25f) {
                                float push = (float)(m_mass * (double)0.2f * (double)0.008f * gTimeStep);
                                ApplyMoveForce(push * m_matrix->up);
                                m_bikeFlags |= 0x20;
                            }
                        }
                    }
                }
            }
            unsigned int wasFlag = (m_physicalFlags >> 8) & 1;
            CPhysical::ProcessControl();
            m_airResistance = savedResistance;
            this->ApplyBuoyancy();
            float* springLength = m_springLength;
            if (!wasFlag && (m_physicalFlags & 0x100)) {
                if (m_driver && m_driver->IsPlayer())
                    ((CPlayerPed*)m_driver)->ResetPlayerBreath();
                else {
                    for (int i = 0; i < m_nMaxPassengers; ++i) {
                        if (m_passengers[i] && m_passengers[i]->IsPlayer())
                            ((CPlayerPed*)m_passengers[i])->ResetPlayerBreath();
                    }
                }
            }

            CColLine*& lines = collisionData->m_pLines;
            float* ratio = m_suspensionCompression;
            CVector points[4], axis[4], speed[4];
            float springForce[4];
            // Four explicit stores precede the loop that reads the normalized ratios.
            float emptyRatio = 1.0f - springLength[0] / m_lineLength[0];
            ratio[0] = (ratio[0] - emptyRatio) / (1.0f - emptyRatio);
            emptyRatio = 1.0f - springLength[1] / m_lineLength[1];
            m_suspensionCompression[1] = (m_suspensionCompression[1] - emptyRatio) / (1.0f - emptyRatio);
            emptyRatio = 1.0f - springLength[2] / m_lineLength[2];
            m_suspensionCompression[2] = (m_suspensionCompression[2] - emptyRatio) / (1.0f - emptyRatio);
            emptyRatio = 1.0f - springLength[3] / m_lineLength[3];
            m_suspensionCompression[3] = (m_suspensionCompression[3] - emptyRatio) / (1.0f - emptyRatio);
            CMatrix* suspMatrix;
            for (int i = 0; i < 4; ++i) {
                if (ratio[i] < 1.0f) {
                    points[i] = m_wheelColPoints[i].point - *GetPosition();
                    CColLine* linePtr = lines + i;
                    float lx = linePtr->end.x - linePtr->start.x;
                    float ly = linePtr->end.y - linePtr->start.y;
                    float lz = linePtr->end.z - linePtr->start.z;
                    CVector line(lx, ly, lz);
                    // Both suspension passes copy from the rotation helper's returned pointer.
                    suspMatrix = m_matrix;
                    CVector rotatedAxis;
                    axis[i] = *Multiply3x3_MV(&rotatedAxis, suspMatrix, &line);
                    axis[i].Normalise();
                }
            }
            m_wheelSurface[0] = m_wheelSurface[1] = 0;
            m_bMoreSkidMarks[0] = m_bMoreSkidMarks[1] = 0;
            for (int i = 0; i < 4; ++i) {
                if (m_suspensionCompression[i] < 1.0f) {
                    float bias = handling->m_fSuspensionBiasBetweenFrontAndRear;
                    if (i == 2 || i == 3)
                        bias = 1.0f - bias;
                    if (m_wheelColPoints[i].normal.z > 0.35f)
                        ApplySpringCollision(handling->m_fSuspensionForceLevel, &axis[i], &points[i], m_suspensionCompression[i], bias, &m_wheelColPoints[i].normal, &springForce[i]);
                    else
                        ApplySpringForce(handling->m_fSuspensionForceLevel, &axis[i], &points[i], m_suspensionCompression[i], bias, &springForce[i]);
                    unsigned wheel = i >= 2;
                    // Keep the array base separate for the indexed store at 0x6e8b19.
                    unsigned char* marks = m_bMoreSkidMarks;
                    CSurfaceEntry::SkidmarkType surface = gSurfaceInfos.GetSkidmarkType(m_wheelColPoints[i].surfaceB);
                    m_wheelSurface[wheel] = surface;
                    if (surface == CSurfaceEntry::SKIDMARK_SANDY)
                        marks[wheel] = 1;
                } else {
                    CColLine* line = lines + i;
                    suspMatrix = m_matrix;
                    CVector rotated;
                    points[i] = *Multiply3x3_MV(&rotated, suspMatrix, &line->end);
                }
            }
            {
                CEntity** contacts = m_aGroundPhysicalPtrs;
                for (unsigned short i = 0; i < 4; ++i) {
                    speed[i] = GetSpeedAtPoint(points[i]);
                    CPhysical* contact = static_cast<CPhysical*>(*contacts);
                    if (contact) {
                        speed[i] -= contact->GetSpeedAtPoint(m_contactOffsets[i]);
                    }
                    ++contacts;
                }
            }
            // MSVC orders the wheel force products by the first use of these locals.
            // Set the actual bias and grip after the suspension and transmission calls.
            float rearBrakeBias = 0.0f;
            float grip = 0.0f;
            CVector suspensionNormal;
            if (m_suspensionCompression[0] < 1.0f || m_suspensionCompression[1] < 1.0f) {
                if (m_suspensionCompression[0] < 1.0f)
                    suspensionNormal = m_wheelColPoints[0].normal;
                else
                    suspensionNormal = m_wheelColPoints[1].normal;
                if (suspensionNormal.z > 0.35f) {
                    axis[0] = (-suspensionNormal);
                }
                if (m_suspensionCompression[1] < 1.0f)
                    suspensionNormal = m_wheelColPoints[1].normal;
                else
                    suspensionNormal = m_wheelColPoints[0].normal;
                if (suspensionNormal.z > 0.35f) {
                    axis[1] = (-suspensionNormal);
                }
            }
            if (m_suspensionCompression[2] < 1.0f || m_suspensionCompression[3] < 1.0f) {
                if (m_suspensionCompression[2] < 1.0f)
                    suspensionNormal = m_wheelColPoints[2].normal;
                else
                    suspensionNormal = m_wheelColPoints[3].normal;
                if (suspensionNormal.z > 0.35f) {
                    axis[2] = (-suspensionNormal);
                }
                if (m_suspensionCompression[3] < 1.0f)
                    suspensionNormal = m_wheelColPoints[3].normal;
                else
                    suspensionNormal = m_wheelColPoints[2].normal;
                if (suspensionNormal.z > 0.35f) {
                    axis[3] = (-suspensionNormal);
                }
            }
            {
                // The force pointer is the source-level one and the compression is indexed: the compiler's own pointer for
                // ratio[i] is then initialised after it (store order at 0x6e8f04).
                float* force = springForce;
                for (unsigned short i = 0; i < 4; ++i, ++force) {
                    if (ratio[i] < 1.0f)
                        ApplySpringDamping(handling->m_fSuspensionDampingLevel, *force, &axis[i], &points[i], &speed[i]);
                }
            }
            {
                for (unsigned short i = 0; i < 4; ++i) {
                    speed[i] = GetSpeedAtPoint(points[i]);
                    if (m_aGroundPhysicalPtrs[i]) {
                        speed[i] -= static_cast<CPhysical*>(m_aGroundPhysicalPtrs[i])->GetSpeedAtPoint(m_contactOffsets[i]);
                    }
                }
            }
            // Initialize the lean weight here for the operand order at 0x6ea378.
            float weight = 0.0f;
            float forwardSpeed = DotProduct(m_vecMoveSpeed, GetMatrixRef().up);
            float drive = handling->m_transmissionData.CalcDriveAcceleration(&m_gasPedal, &m_currentGear, &m_gearChangeTime, &forwardSpeed, 0, 0, m_rearWheelContact, gCheatActive[28]);
            drive /= m_fVelocityFrequency;
            float brake = handling->m_fBrakeDeceleration * m_brakePedal * gTimeStep;
            bool plain = (m_typeStatus >> 3) != 0 && (m_typeStatus >> 3) != 8 && (handling->m_nHandlingFlags & 8);
            // Initialize before the grip biases for the front projection and tyre grip x87 load orders.
            float frontProjection = 0.0f;
            float wheelAdhesion = 0.0f;
            float frontBrakeBias = plain ? 1.0f : 2.0f * handling->m_fBrakeBias;
            rearBrakeBias = plain ? 1.0f : 2.0f * (1.0f - handling->m_fBrakeBias);
            float frontGripBias = plain ? 1.0f : 2.0f * handling->m_fTractionBias;
            float rearGripBias = plain ? 1.0f : 2.0f - frontGripBias;

            m_previousRearWheelContact = m_rearWheelContact;
            m_nNoOfContactWheels = m_rearWheelContact = 0;
            for (unsigned short i = 0; i < 4; ++i) {
                if (m_suspensionCompression[i] < 1.0f) {
                    m_contactTime[i] = 4.0f;
                } else {
                    m_contactTime[i] = (m_contactTime[i] - gTimeStep) > 0.0f ? m_contactTime[i] - gTimeStep : 0.0f;
                    if (!(m_contactTime[i] > 0.0f))
                        continue;
                }
                ++m_nNoOfContactWheels;
                if (i == 2 || i == 3)
                    m_rearWheelContact = 1;

                if (m_nNoOfContactWheels == 1) {
                    m_groundNormal = m_wheelColPoints[i].normal;
                } else {
                    m_groundNormal += m_wheelColPoints[i].normal;
                }
            }
            if (m_nNoOfContactWheels != 0) {
                float count = m_nNoOfContactWheels;
                float inverseCount = 1.0f / count;
                m_groundNormal = inverseCount * m_groundNormal;
                if (DotProduct(m_groundNormal, m_matrix->at) < -0.5f) {
                    m_groundNormal *= -1.0f;
                }
            } else {
                m_groundNormal = CVector(0.0f, 0.0f, 1.0f);
            }
            const unsigned char frontLine = m_suspensionCompression[0] < m_suspensionCompression[1] ? 0 : 1;
            // Reuse the damping slot to match. Each wheel overwrites it before reading.
            CVector& wheelSpeed = damping;
            CVector axles[2];
            axles[0].x = 0.0f;
            axles[0].y = lines[0].start.y;
            float wheelDiameter = ((CVehicleModelInfo*)model)->m_fWheelSizeFront;
            axles[0].z = (float)(lines[0].start.z - m_suspensionCompression[frontLine] * m_springLength[0] -
                                 0.5 * wheelDiameter);
            CMatrix* matrix = m_matrix;
            {
                CVector rotated;
                axles[0] = *RotateVectorTo(&rotated, *matrix, axles[0]);
            }
            const unsigned char rearLine = m_suspensionCompression[2] < m_suspensionCompression[3] ? 2 : 3;
            axles[1].x = 0.0f;
            axles[1].y = lines[3].start.y;
            float rearWheelDiameter = ((CVehicleModelInfo*)model)->m_fWheelSizeRear;
            axles[1].z = (float)(lines[2].start.z - m_suspensionCompression[rearLine] * m_springLength[2] -
                                 0.5 * rearWheelDiameter);
            matrix = m_matrix;
            {
                CVector tmp;
                axles[1] = *RotateVectorTo(&tmp, *matrix, axles[1]);
            }
            float& lean = m_leanInput;
            grip = (float)(m_gripScale * gGameAccelerationConstX10_Bike * handling->m_fTractionMultiplier * 0.25);
            const float& steer = m_steerAngle;
            status = m_status;
            if (status != 0 && (m_bikeFlags & 0x10) && !(m_bikeFlags & 8)) {
                if (lean < (PI / 9.0f))
                    lean = (float)(lean + gTimeStep * (double)(PI * 3.0f / 360.0f));
            } else if (fabsf(m_vecMoveSpeed.x) < 0.01f && fabsf(m_vecMoveSpeed.y) < 0.01f && steer == 0.0f) {
                float decay = pow(0.96f, gTimeStep);
                lean *= decay;
            } else {
                float steeringScale;
                if (forwardSpeed > 0.01f && (m_contactTime[0] > 0.0f || m_contactTime[1] > 0.0f) && status == 0) {
                    CColPoint trialPoint;
                    trialPoint.surfaceA = 0x3c;
                    trialPoint.surfaceB = 1;
                    steeringScale = (float)((m_BikeHandling->m_fSpeedSteer * 4.0) * grip * gSurfaceInfos.GetAdhesiveLimit(&trialPoint));
                    if (gSurfaceInfos.GetAdhesionGroup(m_wheelColPoints[rearLine].surfaceB) == CSurfaceEntry::ADHESION_LOOSE || gSurfaceInfos.GetAdhesionGroup(m_wheelColPoints[rearLine].surfaceB) == CSurfaceEntry::ADHESION_SAND)
                        steeringScale *= m_BikeHandling->m_fSlipSteer;
                    // Compare the quotient in x87 precision before rounding the argument to asin.
                    float angle = asin(1.0f < steeringScale / (forwardSpeed * forwardSpeed)
                                                  ? 1.0f
                                                  : steeringScale / (forwardSpeed * forwardSpeed));
                    steeringScale = (float)(angle / (handling->m_fSteeringLock * (double)PI / 180.0));
                    if ((steer < 0.0f && m_leanAngle < 0.0f) || (steer > 0.0f && m_leanAngle > 0.0f))
                        steeringScale += steeringScale;
                    if (1.0f < steeringScale)
                        steeringScale = 1.0f;
                } else
                    steeringScale = 1.0f;
                if ((m_typeStatus & 0xf8) != 0)
                    steeringScale = 1.0f;
                lean = (steer * steeringScale);
            }
            // The handling flags cannot overlap the saved velocity. This lets MSVC
            // read them between the x and y stores at 0x6e94da.
            const tHandlingData* __restrict wheelHandling = handling;
            centre = m_vecMoveSpeed; // Save the speed before either wheel changes it.
            {
                // The front wheel runs on either side of the rear wheel, with different airborne integration.
                float frontWheelSpeed;
                // Declare before rearFirst for the x87 projection at 0x6e97b1.
                const CVector* normal = NULL;
                bool rearFirst = (wheelHandling->m_nHandlingFlags & (1 << 23)) != 0;
                if (!rearFirst) {
                    if (m_contactTime[0] > 0.0f || m_contactTime[1] > 0.0f) {
                        CVector forward;
                        float sine = sin(lean);
                        float cosine = cos(lean);
                        CVector axis(-sine, cosine, 0.0f);
                        {
                            matrix = m_matrix;
                            CVector rotated;
                            forward = *RotateVectorTo(&rotated, *matrix, axis);
                        }
                        normal = &m_wheelColPoints[frontLine].normal;
                        frontProjection = DotProduct(forward, *normal);
                        forward -= frontProjection * (*normal);
                        forward.Normalise();
                        CVector right;
                        right = CrossProduct(forward, *normal);
                        right.Normalise();
                        if (horizontalForce)
                            right.z = 0.0f;

                        gBikeWheelDrive_6e = 0.0f;
                        m_wheelColPoints[frontLine].surfaceA = 0x3c;
                        wheelAdhesion = gSurfaceInfos.GetAdhesiveLimit(&m_wheelColPoints[frontLine]) * grip;
                        float sideGrip = 1.0f;
                        if (m_fBrakingSlide > 0.0f) {
                            switch (gSurfaceInfos.GetAdhesionGroup(m_wheelColPoints[frontLine].surfaceB)) {
                                case CSurfaceEntry::ADHESION_HARD:
                                case CSurfaceEntry::ADHESION_LOOSE:
                                    sideGrip = 0.9f;
                                    break;
                                case CSurfaceEntry::ADHESION_ROAD:
                                    sideGrip = 0.7f;
                                    break;
                            }
                        }
                        if ((m_typeStatus & 0xf8) == 0)
                            wheelAdhesion *= gSurfaceInfos.GetWetMultiplier(m_wheelColPoints[frontLine].surfaceB);
                        if (m_wheelStatus[0] == 1)
                            wheelAdhesion *= (double)0.4f;
                        gBikeWheelStates_6e[0] = m_wheelState[0];
                        wheelSpeed = GetSpeedAtPoint(axles[0]);
                        CPhysical* contact = static_cast<CPhysical*>(m_aGroundPhysicalPtrs[frontLine]);
                        if (contact) {
                            wheelSpeed -= contact->GetSpeedAtPoint(m_contactOffsets[frontLine]);
                        }
                        this->ProcessBikeWheel(&forward, &right, &wheelSpeed, &axles[0], 2, gBikeWheelDrive_6e, frontBrakeBias * brake, wheelAdhesion * frontGripBias, sideGrip, 0, &m_wheelSpeed[0], &gBikeWheelStates_6e[0], 0, m_wheelStatus[0]);
                        if ((flags & 4) && (gBikeWheelStates_6e[0] == 1 || gBikeWheelStates_6e[0] == 2))
                            gBikeWheelStates_6e[0] = 0;
                    } else {
                        frontWheelSpeed = m_wheelSpeed[0];
#ifdef GTA_PORT
                        // Port: the front wheel in the air spun down and turned by fixed steps per frame (docs/fps
                        // V25): steps of a 30 fps frame.
                        if (PortK() == 1.0f)
                            frontWheelSpeed = (float)(frontWheelSpeed * (double)0.95f);
                        else
                            frontWheelSpeed = frontWheelSpeed * powf(0.95f, PortK());
                        m_wheelSpeed[0] = frontWheelSpeed;
                        m_wheelRotation[0] += PortK() == 1.0f ? m_wheelSpeed[0] : m_wheelSpeed[0] * PortK();
#else
                        frontWheelSpeed = (float)(frontWheelSpeed * (double)0.95f);
                        m_wheelSpeed[0] = frontWheelSpeed;
                        m_wheelRotation[0] += m_wheelSpeed[0];
#endif
                    }
                }
                if (m_contactTime[2] > 0.0f || m_contactTime[3] > 0.0f) {
                    const float& turnMass = m_turnMass;
                    float rearAxleGrip = grip;
                    float rearAxleBrake = brake;
                    CVector forward = m_matrix->up;
                    CVector right = m_matrix->GetRight();
                    const CVector& normal = m_wheelColPoints[rearLine].normal;
                    float normalProjection = DotProduct(forward, normal);
                    forward -= normalProjection * normal;
                    forward.Normalise();
                    right = CrossProduct(forward, normal);
                    right.Normalise();
                    if (horizontalForce)
                        right.z = 0.0f;

                    if (m_vehicleFlagBytes[0] & 0x20) {
                        rearAxleBrake = 20000.0f;
                        m_burnout = 1.0f;
                    } else {
                        if (m_nBrakesOn != 0) {
                            rearAxleBrake = 0.0f;
                            rearAxleGrip = 0.0f;
                            float force = steer * turnMass * -0.0007f;
                            ApplyTurnForce(points[2], force * m_matrix->right * gTimeStep); // sic: the original passes the point first
                        } else if (m_burnout < 1.0f && m_gasPedal > 0.75f) {
                            rearAxleGrip *= m_burnout;
                            float force = (1.0f - m_burnout) * steer * turnMass * -0.0007f;
                            ApplyTurnForce(points[2], m_matrix->right * force * gTimeStep); // sic: the original passes the point first
                        }
                    }
                    if (gBikeWheelDrive_6e > 0.0f && brake > 0.0f)
                        brake = 0.0f;
                    gBikeWheelDrive_6e = drive;
                    m_wheelColPoints[rearLine].surfaceA = 0x3c;
                    wheelAdhesion = gSurfaceInfos.GetAdhesiveLimit(&m_wheelColPoints[rearLine]) * rearAxleGrip;
                    float sideGrip = 1.0f;
                    if (m_fBrakingSlide > 0.0f) {
                        switch (gSurfaceInfos.GetAdhesionGroup(m_wheelColPoints[rearLine].surfaceB)) {
                            case CSurfaceEntry::ADHESION_HARD:
                            case CSurfaceEntry::ADHESION_LOOSE:
                                sideGrip = 0.9f;
                                break;
                            case CSurfaceEntry::ADHESION_ROAD:
                                sideGrip = 0.7f;
                                break;
                        }
                    }
                    if ((m_typeStatus & 0xf8) == 0)
                        wheelAdhesion *= gSurfaceInfos.GetWetMultiplier(m_wheelColPoints[rearLine].surfaceB);
                    if (m_wheelStatus[1] == 1)
                        wheelAdhesion = (float)(wheelAdhesion * (double)0.4f);
                    gBikeWheelStates_6e[1] = m_wheelState[1];
                    wheelSpeed = GetSpeedAtPoint(axles[1]);
                    CPhysical* contact = static_cast<CPhysical*>(m_aGroundPhysicalPtrs[rearLine]);
                    if (contact) {
                        wheelSpeed -= contact->GetSpeedAtPoint(m_contactOffsets[rearLine]);
                    }
                    this->ProcessBikeWheel(&forward, &right, &wheelSpeed, &axles[1], 2, gBikeWheelDrive_6e, rearBrakeBias * rearAxleBrake, wheelAdhesion * rearGripBias, sideGrip, 1, &m_wheelSpeed[1], &gBikeWheelStates_6e[1], 1, m_wheelStatus[1]);
                    if ((flags & 4) && (gBikeWheelStates_6e[1] == 1 || gBikeWheelStates_6e[1] == 2))
                        gBikeWheelStates_6e[1] = 0;
                } else {
                    if (m_vehicleFlagBytes[0] & 0x20)
                        m_wheelSpeed[1] = 0.0f;
                    else if (drive != 0.0f) {
#ifdef GTA_PORT
                        // Port: the rear wheel in the air spun up by fixed steps per frame (docs/fps V25): steps of a
                        // 30 fps frame.
                        if (drive > 0.0f) {
                            if (m_wheelSpeed[1] < 1.0f)
                                m_wheelSpeed[1] -= (double)0.1f * PortK();
                        } else if (m_wheelSpeed[1] > -1.0f) {
                            m_wheelSpeed[1] = (float)(m_wheelSpeed[1] + (double)0.05f * PortK());
                        }
#else
                        if (drive > 0.0f) {
                            if (m_wheelSpeed[1] < 1.0f)
                                m_wheelSpeed[1] -= (double)0.1f;
                        } else if (m_wheelSpeed[1] > -1.0f) {
                            m_wheelSpeed[1] = (float)(m_wheelSpeed[1] + (double)0.05f);
                        }
#endif
                    }
                    m_wheelRotation[1] += m_wheelSpeed[1] * gTimeStep;
                }

                if (m_nBrakesOn != 0 && m_wheelState[1] == 1) {
                    m_burnout = (float)(m_burnout - gTimeStep * (double)0.002f);
                    if (m_burnout < 0.0f)
                        m_burnout = 0.0f;
                } else if (m_burnout < 1.0f) {
                    m_burnout = (float)(m_burnout + gTimeStep * (double)0.005f);
                }
                if (rearFirst) {
                    if (m_contactTime[0] > 0.0f || m_contactTime[1] > 0.0f) {
                        float sine = sin(lean);
                        float cosine = cos(lean);
                        CVector axis(-sine, cosine, 0.0f);
                        matrix = m_matrix;
                        CVector forward;
                        {
                            CVector rotated;
                            forward = *Multiply3x3_MV(&rotated, matrix, &axis);
                        }
                        float normalProjection = DotProduct(forward, m_wheelColPoints[frontLine].normal);
                        const CVector& normal = m_wheelColPoints[frontLine].normal;
                        forward -= normalProjection * normal;
                        forward.Normalise();
                        CVector frontRight;
                        frontRight = CrossProduct(forward, normal);
                        frontRight.Normalise();
                        gBikeWheelDrive_6e = 0.0f;
                        m_wheelColPoints[frontLine].surfaceA = 0x3c;
                        wheelAdhesion = gSurfaceInfos.GetAdhesiveLimit(&m_wheelColPoints[frontLine]) * grip;
                        float sideGrip = 1.0f;
                        if (m_fBrakingSlide > 0.0f) {
                            switch (gSurfaceInfos.GetAdhesionGroup(m_wheelColPoints[frontLine].surfaceB)) {
                                case CSurfaceEntry::ADHESION_HARD:
                                case CSurfaceEntry::ADHESION_LOOSE:
                                    sideGrip = 0.9f;
                                    break;
                                case CSurfaceEntry::ADHESION_ROAD:
                                    sideGrip = 0.7f;
                                    break;
                            }
                        }
                        if ((m_typeStatus & 0xf8) == 0)
                            wheelAdhesion *= gSurfaceInfos.GetWetMultiplier(m_wheelColPoints[frontLine].surfaceB);
                        if (m_wheelStatus[0] == 1)
                            wheelAdhesion = (float)(wheelAdhesion * (double)0.4f);
                        gBikeWheelStates_6e[0] = m_wheelState[0];
                        wheelSpeed = GetSpeedAtPoint(axles[0]);
                        CPhysical* contact = static_cast<CPhysical*>(m_aGroundPhysicalPtrs[frontLine]);
                        if (contact) {
                            wheelSpeed -= contact->GetSpeedAtPoint(m_contactOffsets[frontLine]);
                        }
                        this->ProcessBikeWheel(&forward, &frontRight, &wheelSpeed, &axles[0], 2, gBikeWheelDrive_6e, frontBrakeBias * brake, wheelAdhesion * frontGripBias, sideGrip, 0, &m_wheelSpeed[0], &gBikeWheelStates_6e[0], 0, m_wheelStatus[0]);
                        if ((flags & 4) && (gBikeWheelStates_6e[0] == 1 || gBikeWheelStates_6e[0] == 2))
                            gBikeWheelStates_6e[0] = 0;
                    } else {
                        frontWheelSpeed = m_wheelSpeed[0];
                        frontWheelSpeed = (float)(frontWheelSpeed * (double)0.95f);
                        m_wheelSpeed[0] = frontWheelSpeed;
                        m_wheelRotation[0] += frontWheelSpeed * gTimeStep;
                    }
                }
            }
            memset(m_aGroundPhysicalPtrs, 0, sizeof(m_aGroundPhysicalPtrs));
            float adjustment = 0.0f;
            if (m_driver) {
                CAnimBlendAssociation* GetAssociation(RwObject* clump, int id); // 0x4e07c0
                CAnimBlendAssociation* animation = GetAssociation(m_driver->m_rwObject, 0xc3);
                if (animation)
                    adjustment = (float)(animation->GetBlendAmount() * (double)(PI / 18.0f));
            }
            if (horizontalForce) {
                m_groundNormal = CVector(0.0f, 0.0f, 1.0f);
                CMatrix* am = m_matrix;
                CVector right = CrossProduct(am->up, m_groundNormal);
                right.Normalise();
                const CVector& up = m_matrix->up;
                m_groundNormal = CrossProduct(right, up);
                m_groundNormal.Normalise();
            }
            CMatrix* lm;
            float& target = m_leanTarget;
            if (!(flags & 2) && !(m_bikeFlags & 8)) {
                if (m_bikeFlags & 0x10) {
                    weight = pow(0.97f, gTimeStep);
                    lm = m_matrix;
                    float angle = asin(lm->right.z);
                    target = (float)(weight * target - (angle + (double)(PI / 12.0f) + adjustment) * (1.0 - weight));
                } else {
                    weight = pow(0.95f, gTimeStep);
                    target *= weight;
                }
            } else {
                lm = m_matrix;
                m_leanAxis = CrossProduct(lm->up, m_groundNormal);
                m_leanAxis.Normalise();
                float lateral;
                if (m_attachedTo) {
                    lateral = 0.0f;
                } else if (m_nNoOfContactWheels == 0) {
                    lateral = (float)(steer / (handling->m_fSteeringLock * (double)PI / 180.0) * -0.5 * (double)0.008f * gTimeStep);
                } else if (m_physicalFlags & 4) {
                    CVector diff = (centre - m_previousMoveSpeed);
                    m_previousMoveSpeed = centre;
                    lateral = DotProduct(m_leanAxis, diff);
                } else {
                    lateral = DotProduct(m_leanAxis, (m_vecMoveSpeed - centre));
                }
                float minimumStep = (double)0.01f > gTimeStep ? 0.01f : gTimeStep;
                lateral = (float)(lateral / (minimumStep * (double)0.008f));
                if (m_wheelStatus[0] == 1) {
                    if (m_BikeHandling->m_fMaxLean * (double)0.4f < lateral)
                        lateral = (float)(m_BikeHandling->m_fMaxLean * (double)0.4f);
                    else if (lateral < -m_BikeHandling->m_fMaxLean * (double)0.4f)
                        lateral = (float)(-m_BikeHandling->m_fMaxLean * (double)0.4f);
                } else {
                    if (lateral > m_BikeHandling->m_fMaxLean)
                        lateral = m_BikeHandling->m_fMaxLean;
                    else if (lateral < -m_BikeHandling->m_fMaxLean)
                        lateral = -m_BikeHandling->m_fMaxLean;
                }
                weight = pow(m_BikeHandling->m_fDesLean, gTimeStep);
                float angle = asin(lateral);
                target = (float)(weight * target + (1.0 - weight) * (angle - adjustment));
            }
            m_leanAngle = target;
            {
                const int* src = gBikeWheelStates_6e;
                int i = 0;
                do {
                    m_wheelState[i] = *src++;
                    ++i;
                } while (i < 2);
            }
            if (m_gasPedal < 0.0f && m_wheelState[1] == 1)
                m_wheelState[1] = 0;
            if ((m_typeStatus & 0xf8) == 0)
                ProcessSirenAndHorn(1);
#ifdef GTA_PORT
            // Port: the honk counted frames (docs/fps V8, S12): 30 fps ticks.
            else if (m_hornTimer != 0 && Port30Tick())
#else
            else if (m_hornTimer != 0)
#endif
                --m_hornTimer;
        }

        CFxSystem*& fire = m_pFireParticle;
        if (m_fHealth < 250.0f && (m_typeStatus & 0xf8) != 0x28) {
            if (m_nVehicleSubType != 10) {
                RwMatrix_fx* parent = m_rwObject ? &m_rwObject->parent->modelling : 0;
                if (!fire && parent) {
                    CVehicleModelInfo* mi = (CVehicleModelInfo*)gModelInfos[m_modelIndex];
                    CVehicleStructure* modelData = mi->m_pVehicleStruct;
                    CVector offset = modelData->m_avDummyPos[7]; // +0x54 the engine dummy (CVehicleStructure)
                    fire = gFxManager.CreateFxSystemByName("fire_bike", &offset, parent, false);
                    if (fire) {
                        fire->Play();
                        CEventVehicleOnFire event(this);
                        GetEventGlobalGroup()->Add(&event, false);
                    }
                }
            }
            unsigned elapsed = (unsigned)(gTimeStep / 50.0 * 1000.0);
            m_fireTimer += (float)elapsed;
            if (m_fireTimer > 5000.0f)
                BlowUpCar(m_fireDamageEntity, 0);
        } else {
            m_fireTimer = 0.0f;
            if (m_pFireParticle) {
                m_pFireParticle->Kill();
                m_pFireParticle = 0;
            }
        }
        ProcessDelayedExplosion();

        float impact = 0.0f;
        float roughness = 0.0f;
        float speedSquared = m_vecMoveSpeed.MagnitudeSqr();
        for (int i = 0; i < 4; ++i) {
            float delta = m_previousCompression[i] - m_suspensionCompression[i];
            if (delta > 0.3f && (i == 0 || i == 2) && speedSquared > 0.040000003f &&
                ((m_typeStatus >> 3) == 0 || (m_typeStatus >> 3) == 3) && impact < delta)
                impact = delta;
            if (m_suspensionCompression[i] < 1.0f && (m_typeStatus & 0xf8) == 0) {
                unsigned char surface = m_wheelColPoints[i].surfaceB;
                float value = (float)(gSurfaceInfos.GetRoughness(surface) * (double)0.1f);
                if (!(roughness > value))
                    roughness = value;
            }
            m_previousCompression[i] = m_suspensionCompression[i];
            m_suspensionCompression[i] = 1.0f;
        }
        if ((gTimeMs & 0x7ff) > 800) {
            if (roughness >= 0.29f)
                impact = 0.0f;
            roughness = 0.0f;
        }
        if ((impact > 0.0f || roughness > 0.0f) && (m_typeStatus & 0xf8) == 0) {
            float speed = m_vecMoveSpeed.MagnitudeSqr();
            if (speed > 0.010000001f) {
                speed = sqrtf(speed);
                if (impact > 0.0f) {
                    double rate = impact * 200.0 * speed * 2000.0 / m_mass + 100.0;
                    if (rate > 250.0)
                        rate = 250.0;
                    unsigned char frequency = (unsigned char)rate;
                    int duration = (unsigned short)(gTimeStep * 20000.0 / frequency);
                    CPad::GetPad(0)->StartShake(duration, frequency, 0);
                } else {
                    double rate = roughness * 200.0 * speed * 2000.0 / m_mass + 40.0;
                    if (rate > 150.0)
                        rate = 150.0;
                    unsigned char frequency = (unsigned char)rate;
                    int duration = (unsigned short)(gTimeStep * 5000.0 / frequency);
                    CPad::GetPad(0)->StartShake(duration, frequency, 0);
                }
            }
        }

        m_vehicleFlagBytes[3] &= 0xde;
        if (!m_scannedForPeds)
            ScanForPedDanger(this);
        if ((m_physicalFlags & 4) && (m_physicalFlags & 8)) {
            m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
            m_vecTurnSpeed = CVector(0.0f, 0.0f, 0.0f);
            m_vecFrictionMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
            m_vecFrictionTurnSpeed = CVector(0.0f, 0.0f, 0.0f);
        } else if (!rest && (m_gasPedal == 0.0f || (m_typeStatus & 0xf8) == 0x28) &&
                   fabsf(m_vecMoveSpeed.x) < 0.005f && fabsf(m_vecMoveSpeed.y) < 0.005f && fabsf(m_vecMoveSpeed.z) < 0.005f &&
                   (!(m_collisionImpulse > 0.0f) || GetDamageEntity() != FindPlayerPed(-1))) {
            m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
            m_vecTurnSpeed.z = 0.0f;
        }

        if (!(flags & 2) && !(m_bikeFlags & 0x18))
            return;
        float alignment = DotProduct(m_groundNormal, m_matrix->right);
        if (alignment > 1.0f)
            alignment = 1.0f;
        else if (alignment < -1.0f)
            alignment = -1.0f;
        RotateVectorTo(&centre, *m_matrix, m_vecCentreOfMass);
        const CVector& vertical = m_matrix->at;
        // Initializing here gives MSVC the original x87 operand order for the wheelie push at 0x6eb09b.
        float speedMag = 0.0f;
        const CVector& rightAxis = m_matrix->right;
        if (flags & 2) {
            ApplyTurnForce(alignment * -0.07f * m_turnMass * vertical * gTimeStep, centre + rightAxis);
            m_bikeFlags &= 0xef;
        } else {
            ApplyTurnForce(alignment * -0.1f * m_turnMass * vertical * gTimeStep, centre + rightAxis);
        }
        if (m_typeStatus & 0xf8)
            return;
        float* contactTime = m_contactTime;
        if (contactTime[0] <= 0.0f && contactTime[1] <= 0.0f && m_matrix->up.z > 0.0f &&
            (contactTime[2] > 0.0f || contactTime[3] > 0.0f)) {
            float error = m_BikeHandling->m_fWheelieAng - m_matrix->up.z;
            if (error > 0.15f) {
                error = 0.3f - error < 0.0f ? 0.0f : 0.3f - error;
            } else if (error < -0.08f) {
                error = -0.14f - error > 0.0f ? 0.0f : -0.14f - error;
            }
            speedMag = sqrtf(m_vecMoveSpeed.MagnitudeSqr());
            // The original takes a second square root with a fresh float spill.
            const float& limit = speedMag > (double)0.1f ? 0.1f : sqrtf(m_vecMoveSpeed.MagnitudeSqr());
            error = m_BikeHandling->m_fWheelieStabMult * limit * error;
            error *= GetStatModifier(12);
            CVector offset = centre + m_matrix->up;
            float torque = (gTimeStep * 0.5f) * error * m_turnMass;
            // Declare early for x87 order, then reload the matrix after both forces.
            const CVector* right = NULL;
            ApplyTurnForce(torque * m_matrix->at, offset);
            ApplyTurnForce(gTimeStep * 0.5f * m_leanInput * m_BikeHandling->m_fWheelieSteer * m_turnMass * m_matrix->right, centre + m_matrix->up);
            // PC evaluates the magnitude twice here (0x6eb000, 0x6eb030).
            speedMag = sqrtf(m_vecMoveSpeed.MagnitudeSqr());
            right = &m_matrix->right;
            float push = sqrtf(m_vecMoveSpeed.MagnitudeSqr()) *
                         gBikeWheelieMoveScale_94a5dc * gTimeStep * m_leanInput *
                         m_BikeHandling->m_fWheelieSteer * m_mass;
            ApplyMoveForce(push * (*right) * speedMag);
            m_leanAngle += (gTimeStep * wheelieLean) * m_leanInput;
            return;
        }
        if (!(contactTime[2] <= 0.0f && contactTime[3] <= 0.0f && m_matrix->up.z < 0.0f &&
              (contactTime[0] > 0.0f || contactTime[1] > 0.0f)))
            return;
        float error = m_BikeHandling->m_fStoppieAng - m_matrix->up.z;
        if (error > 0.15f) {
            error = 0.3f - error < 0.0f ? 0.0f : 0.3f - error;
        } else if (error < -0.15f) {
            error = -0.3f - error > 0.0f ? 0.0f : -0.3f - error;
        }
        float speed = sqrtf(m_vecMoveSpeed.MagnitudeSqr());
        float limit = speed > 0.1f ? 0.1f : speed;
        error = m_BikeHandling->m_fStoppieStabMult * limit * error;
        error *= GetStatModifier(12);

        ApplyTurnForce(gTimeStep * 0.5f * error * m_turnMass * m_matrix->at, centre + m_matrix->up);
        stoppieDamping = gBikeStoppieDamping_94a5d4 * m_turnMass * gTimeStep * DotProduct(m_vecMoveSpeed, m_matrix->GetRight());
        // World up crossed with the bike's right axis gives the horizontal forward direction.
        worldUp.x = 0.0f;
        worldUp.y = 0.0f;
        worldUp.z = 1.0f;
        CrossProductPtr(&motion, &worldUp, &m_matrix->right);
        motion.Normalise();
    }
    {
        const CVector& point = -motion;
        // The component constructor avoids an extra x87 exchange at 0x6eb354.
        ApplyTurnForce(CVector(-stoppieDamping * m_matrix->right.x,
                               -stoppieDamping * m_matrix->right.y,
                               -stoppieDamping * m_matrix->right.z), point);
    }
}


// a wheel on an adhesion group 4 surface (0x576d40) drags the speed across the at axis (and, with
// gas over 0.3, across the up axis; slow enough: *flags += 4); else a wheel on surface 0xb2 drags it
// 0x6e5500
void CBike::DoSoftGroundResistance(int* flags) {
    float* suspension = m_suspensionCompression;
    unsigned char* surface = &m_wheelColPoints[0].surfaceB; // the wheels' col points, 0x2c apart
    CVector& moveSpeed = m_vecMoveSpeed;
    bool loose = false;
    for (int i = 0; i < 4 && !loose; ++i)
        loose = suspension[i] < 1.0f && gSurfaceInfos.GetAdhesionGroup(surface[i * 0x2c]) == CSurfaceEntry::ADHESION_SAND;
    if (loose) {
        CVector& at = m_matrix->at;
        float along = at.y * moveSpeed.y + moveSpeed.x * at.x + at.z * moveSpeed.z;
        CVector part = CVector(at.x * along, at.y * along, along * at.z);
        CVector drag = CVector(moveSpeed.x - part.x, moveSpeed.y - part.y, moveSpeed.z - part.z);
        if (0.3f < this->m_gasPedal) {
            if (drag.y * drag.y + drag.x * drag.x + drag.z * drag.z < 0.09f)
                *flags += 4;
            CVector& up = m_matrix->up;
            float upward = up.y * drag.y + drag.x * up.x + up.z * drag.z;
            drag.x = drag.x - upward * up.x;
            drag.y = drag.y - up.y * upward;
            drag.z = drag.z - upward * up.z;
        }
        float scale = (float)(m_mass * -0.019999999552965164 * gTimeStep);
        CVector impulse = CVector(scale * drag.x, drag.y * scale, scale * drag.z);
        ApplyMoveForce(impulse);
        return;
    }
    bool sticky = false;
    for (int i = 0; i < 4 && !sticky; ++i)
        sticky = suspension[i] < 1.0f && surface[i * 0x2c] == 0xb2;
    if (sticky) {
        CVector& at = m_matrix->at;
        float along = at.y * moveSpeed.y + at.x * moveSpeed.x + at.z * moveSpeed.z;
        CVector drag = CVector(moveSpeed.x - along * at.x, moveSpeed.y - at.y * along, moveSpeed.z - along * at.z);
        float scale = -CVehicle::ms_fRailTrackResistance * m_mass * gTimeStep;
        CVector impulse = CVector(scale * drag.x, drag.y * scale, scale * drag.z);
        ApplyMoveForce(impulse);
    }
}

static void FallOffBike_6e5(CPed* rider, CVehicle* vehicle, bool driver) {
    CVector dir = CVector(0.0f, 0.0f, 1.0f);
    CEventKnockOffBike ev(vehicle, (CVector*)(&vehicle->m_vecMoveSpeed.x), &dir, 0.0f, 0.0f, 0x36, 2, 0, 0, driver ? true : false, false);
    rider->m_intelligence->GetEventGroup()->Add((CEvent*)(&ev), false);
}

static bool AnimNeedsBlendIn_6e5(CAnimBlendAssociation* anim) {
    return !anim || (!(1.0f <= anim->blendAmount) && !(0.0f < anim->blendDelta));
}

// the rider's anims on a bike (or quad bike, BMX): still (0xc3), reversing (0xc8), steering lean
// (0xc4 / 0xc5 by +0x14), pitch (0xc7 / 0xc6 by +0x18, from wheelies, braking and gas); spinning or
// reversing fast throws the riders off; fast riding twists two of the rider's frames at random
// 0x6e5ab0
// Static there
void ProcessRiderAnims(CPed* ped, CVehicle* vehicle, CRideAnimData* anims, tBikeHandlingData* bikeHandling, int a4) {
    CVehicle* v = vehicle;
    bool player = ped->IsPlayer();
    CBike* bmx = 0; // sic: the name says bmx, the type test is "a bike" (9)
    CAutomobile* car = 0;
    int wheelsOnGround = 0;
    if (vehicle->m_nVehicleType == 9) {
        wheelsOnGround = ((CBike*)vehicle)->m_nNoOfContactWheels;
        bmx = (CBike*)vehicle;
    } else if (vehicle->m_nVehicleType == 0) {
        wheelsOnGround = ((CAutomobile*)vehicle)->m_nNumContactWheels;
        car = (CAutomobile*)vehicle;
    }
    float weight = 1.0f;
    float pitchTarget = 0.0f;
    CAnimBlendAssociation* leanLeft = GetAssociation(ped->m_rwObject, 0xc4);
    CAnimBlendAssociation* leanRight = GetAssociation(ped->m_rwObject, 0xc5);
    CAnimBlendAssociation* still = GetAssociation(ped->m_rwObject, 0xc3);
    CAnimBlendAssociation* pitchForward = 0;
    CAnimBlendAssociation* pitchBack = 0;
    if (player) {
        pitchForward = GetAssociation(ped->m_rwObject, 0xc7);
        pitchBack = GetAssociation(ped->m_rwObject, 0xc6);
    }
    CAnimBlendAssociation* reverse = GetAssociation(ped->m_rwObject, 0xc8);
    CAnimBlendAssociation* getOff = GetAssociation(ped->m_rwObject, 0xca);
    if (!getOff) {
        getOff = GetAssociation(ped->m_rwObject, 0xcb);
        if (!getOff)
            getOff = GetAssociation(ped->m_rwObject, 0xcc);
    }
    CVector& speed = vehicle->m_vecMoveSpeed;
    CMatrixLink* m = vehicle->m_matrix;
    float forward = speed.y * m->up.y + speed.x * m->up.x + speed.z * m->up.z;
    if (vehicle->m_nVehicleSubType == 10 && (reverse || getOff))
        ((CBike*)v)->m_nFixRightHand = 0;

    float spinLimit = (float)((ped->GetBikeRidingSkill() + 1.0) * (double)0.3f);
    float* turn = (&vehicle->m_vecTurnSpeed.x);
    float spin = turn[1] * turn[1] + turn[0] * turn[0] + turn[2] * turn[2];
    if (spin > spinLimit * spinLimit) {
        FallOffBike_6e5(ped, vehicle, true);
        CPed* passenger = vehicle->m_passengers[0];
        if (passenger && passenger != ped)
            FallOffBike_6e5(passenger, vehicle, false);
    }

    if (!getOff && fabsf(forward) < 0.02f) {
        if (AnimNeedsBlendIn_6e5(still))
            still = CAnimManager::BlendAnimation(ped->m_rwObject, anims->animGroup, 0xc3, 2.0f);
    } else {
        bool fade = true;
        if (forward < 0.0f) {
            float limit = (float)((ped->GetBikeRidingSkill() + 1.0) * 3.5);
            if (vehicle->m_nVehicleSubType == 2)
                limit = limit + limit;
            float mass = v->m_pHandling->m_transmissionData.m_MaxReverseVelocity; // +0x8c, the local's name is unverified
            if (forward < limit * mass &&
                ((short)wheelsOnGround > 0 ||
                 (vehicle->m_matrix->at.z < -0.5f && gTimeMs - vehicle->m_lastCollisionTime < 100))) {
                FallOffBike_6e5(ped, vehicle, true);
                CPed* passenger = vehicle->m_passengers[0];
                if (passenger && passenger != ped)
                    FallOffBike_6e5(passenger, vehicle, false);
                fade = false;
            } else if (vehicle->m_gasPedal < 0.0f && mass * 1.5 < forward) {
                if (AnimNeedsBlendIn_6e5(reverse))
                    reverse = CAnimManager::BlendAnimation(ped->m_rwObject, anims->animGroup, 0xc8, 4.0f);
                fade = false;
            } else if (player && forward < 1.5 * mass)
                pitchTarget = -1.0f;
        }
        if (fade) {
            if (still && 0.0f <= still->blendDelta)
                still->blendDelta = -4.0f;
            if (reverse && 0.0f <= reverse->blendDelta)
                reverse->blendDelta = -4.0f;
        }
    }

    double frames = 50.0;
    if (still) {
        float step = (float)(gTimeStepNonClipped / frames);
        float amount = step * still->blendDelta + still->blendAmount;
        if (1.0f < amount)
            amount = 1.0f;
        weight = 1.0f - amount;
    }
    if (getOff) {
        float step = (float)(gTimeStepNonClipped / frames);
        float amount = step * getOff->blendDelta + getOff->blendAmount;
        if (weight < amount)
            amount = weight;
        weight = weight - amount;
    }
    if (reverse) {
        float step = (float)(gTimeStepNonClipped / frames);
        float amount = step * reverse->blendDelta + reverse->blendAmount;
        weight = weight < amount ? 0.0f : weight - amount;
    }

    float steer = anims->leanAngle / bikeHandling->m_fFullAnimLean;
    if (-1.0f == pitchTarget)
        steer = 0.0f;
    else if (steer > 1.0f)
        steer = 1.0f;
    else if (steer < -1.0f)
        steer = -1.0f;
    float keep = (float)pow(0.8600000143051147, (double)gTimeStep);
    anims->animLeanLeft = steer * (1.0f - keep) + anims->animLeanLeft * keep;

    if (!player || vehicle->m_passengers[0]) {
        pitchTarget = 0.0f;
        if (bmx)
            bmx->m_bikeFlags &= 0x7f;
    } else if (-1.0f < pitchTarget) {
        pitchTarget = anims->leanFwd;
        float pitchError = 0.0f;
        bool wheelie = false;
        if (bmx) {
            bmx->m_bikeFlags &= 0x7f;
            float* touch = bmx->m_contactTime;
            float upZ = bmx->m_matrix->up.z;
            if (!(0.0f < touch[0]) && !(0.0f < touch[1]) && 0.0f < upZ && (0.0f < touch[2] || 0.0f < touch[3])) {
                pitchError = bikeHandling->m_fWheelieAng - upZ;
                if (bikeHandling->m_fWheelieAng * 0.5 > pitchError)
                    bmx->m_bikeFlags |= 0x80;
                wheelie = true;
            } else if (!(0.0f < touch[2]) && !(0.0f < touch[3]) && upZ < 0.0f &&
                       (0.0f < touch[0] || 0.0f < touch[1])) {
                float error = bikeHandling->m_fStoppieAng - upZ;
                if (bikeHandling->m_fStoppieAng * (double)0.6f < error)
                    bmx->m_bikeFlags |= 0x80;
            }
        } else if (car) {
            CAutomobile* c = car;
            float upZ = car->m_matrix->up.z;
            if (!(0.0f < c->m_WheelCounts[0]) && !(0.0f < c->m_WheelCounts[1]) && 0.0f < upZ &&
                (0.0f < c->m_WheelCounts[2] || 0.0f < c->m_WheelCounts[3])) {
                pitchError = bikeHandling->m_fWheelieAng - upZ;
                wheelie = true;
            }
        }
        if (wheelie && pitchError < 0.15f) {
            if (!(0.25f < pitchTarget))
                pitchTarget = 0.25f;
        } else if (0.5f < vehicle->m_brakePedal && 0.01f < forward) {
            if (!(pitchTarget > (double)0.1f))
                pitchTarget = 0.1f;
        } else if (0.5f < vehicle->m_gasPedal && pitchTarget <= 0.0f &&
                   forward < v->m_pHandling->m_transmissionData.m_MaxFlatVelocity * (double)0.3f &&
                   !(-0.3f > pitchTarget))
            pitchTarget = -0.3f;
        float absSteer = fabsf(steer);
        if (absSteer > 0.3f) {
            float scale = (float)(1.0 - (absSteer - (double)0.3f) / 0.25999999046325684);
            pitchTarget = 0.0f <= scale ? pitchTarget * scale : pitchTarget * 0.0f;
        }
    }

    if (player) {
        float keepPitch = (float)pow(0.8899999856948853, (double)gTimeStep);
        anims->animLeanFwd = (1.0f - keepPitch) * pitchTarget + anims->animLeanFwd * keepPitch;
    } else
        anims->animLeanFwd = 0.0f;

    float pitchWeight, leanWeight;
    if (0.56f < fabsf(anims->animLeanLeft) || !player) {
        pitchWeight = 0.0f;
        leanWeight = 1.0f;
    } else if (0.56f < fabsf(anims->animLeanFwd)) {
        pitchWeight = 1.0f;
        leanWeight = 0.0f;
    } else {
        pitchWeight = anims->animLeanFwd;
        leanWeight = anims->animLeanLeft;
        float length = sqrtf(leanWeight * leanWeight + pitchWeight * pitchWeight);
        if (length > 0.01f) {
            pitchWeight = fabsf(pitchWeight / length);
            leanWeight = fabsf(leanWeight / length);
        } else {
            pitchWeight = fabsf(pitchWeight);
            leanWeight = fabsf(leanWeight);
        }
    }
    pitchWeight *= weight;
    leanWeight *= weight;

    if (player) {
        if (!pitchForward)
            pitchForward = CAnimManager::AddAnimation(ped->m_rwObject, anims->animGroup,0xc7);
        if (!pitchBack)
            pitchBack = CAnimManager::AddAnimation(ped->m_rwObject, anims->animGroup,0xc6);
        if (0.0f <= anims->animLeanFwd) {
            pitchForward->blendAmount = pitchWeight;
            pitchForward->SetCurrentTime(pitchForward->hier->totalTime * anims->animLeanFwd);
            pitchForward->flags &= 0xfffe;
            pitchBack->blendAmount = 0.0f;
        } else {
            pitchBack->blendAmount = pitchWeight;
            pitchBack->SetCurrentTime(pitchBack->hier->totalTime * -anims->animLeanFwd);
            pitchBack->flags &= 0xfffe;
            pitchForward->blendAmount = 0.0f;
        }
    }
    if (!leanLeft)
        leanLeft = CAnimManager::AddAnimation(ped->m_rwObject, anims->animGroup,0xc4);
    if (!leanRight)
        leanRight = CAnimManager::AddAnimation(ped->m_rwObject, anims->animGroup,0xc5);
    if (0.0f <= anims->animLeanLeft) {
        leanRight->blendAmount = leanWeight;
        leanRight->SetCurrentTime(leanRight->hier->totalTime * anims->animLeanLeft);
        leanRight->flags &= 0xfffe;
        leanLeft->blendAmount = 0.0f;
    } else {
        leanLeft->blendAmount = leanWeight;
        leanLeft->SetCurrentTime(leanLeft->hier->totalTime * -anims->animLeanLeft);
        leanLeft->flags &= 0xfffe;
        leanRight->blendAmount = 0.0f;
    }

    if (forward > 0.3f) {
        float low = (float)(forward * -6.0);
        RtQuat* frame = ped->m_apBones[2]->hanimFrame;
        float random = (float)(rand() / 32767.0);
        float high = (float)(forward * 6.0);
        double range = high - low;
        RtQuatRotate(frame, &gAxisX, (float)(range * random + low), rwCOMBINEPOSTCONCAT);
        random = (float)(rand() / 32767.0);
        RtQuatRotate(frame, &gAxisY, (float)(random * range + low), rwCOMBINEPOSTCONCAT);
        ped->m_nSecondPedFlags |= 0x4000;
    }
}


// the rider's arm bones moved so the hands meet the handlebar grips (+0x7b5 right: bones 0x18..0x1a, 0x17
// two thirds, 0x16 and, for the player, 0x12d one third; +0x7b4 left, mirrored grip: 0x22..0x24, 0x21 3/4,
// (0x20 and 0x12e 0.4); the grip from the model info (+0x5c, +0x78) or the per-model defaults
static void MoveBone_6e6(void* hier, int id, const CVector& delta, float scale) {
    RwMatrix* mat = RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)hier) + RpHAnimIDGetIndex((RpHAnimHierarchy *)hier, id);
    RwV3d& pos = mat->pos;
    pos.x = delta.x * scale + pos.x;
    pos.y = pos.y + delta.y * scale;
    pos.z = pos.z + delta.z * scale;
}

static void MoveArm_6e6(void* hier, CMatrix* handlebar, CVector grip, const int* bones, double upper, double shoulder,
                        int playerBone, bool player) {
    CVector target;
    target = *MultiplyMatrixWithVector(&target, handlebar, &grip);
    RwMatrix* handMat = RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)hier) + RpHAnimIDGetIndex((RpHAnimHierarchy *)hier, bones[0]);
    RwV3d& hand = handMat->pos;
    CVector delta = CVector(target.x - hand.x, target.y - hand.y, target.z - hand.z);
    MoveBone_6e6(hier, bones[0], delta, 1.0f);
    MoveBone_6e6(hier, bones[1], delta, 1.0f);
    MoveBone_6e6(hier, bones[2], delta, 1.0f);
    MoveBone_6e6(hier, bones[3], delta, (float)upper);
    MoveBone_6e6(hier, bones[4], delta, (float)shoulder);
    if (player)
        MoveBone_6e6(hier, playerBone, delta, (float)shoulder);
}

// 0x6e6780
void CBike::FixHandsToBars(CPed* ped) {
    if (!m_nFixRightHand && !m_nFixLeftHand)
        return;
    CMatrix handlebar;
    handlebar.m_attached = 0;
    handlebar.m_ownsAttached = 0;
    CMatrix frame;
    frame.m_attached = 0;
    frame.m_ownsAttached = 0;
    RwFrame* rwFrame = m_aBikeNodes[1];
    if (rwFrame) {
        frame.Attach(&rwFrame->modelling, false);
        handlebar = *((CEntity*)this)->m_matrix;
        handlebar = handlebar * frame;
        void* hier = GetAnimHierarchyFromSkinClump(ped->m_rwObject);
        short model = this->m_modelIndex;
        CVector grip = ((CVehicleModelInfo*)gModelInfos[model])->m_pVehicleStruct->m_avDummyPos[10]; // +0x78
        if (grip.x == 0.0f && grip.y == 0.0f && grip.z == 0.0f) {
            if (model == 510)
                grip = gBmxGripRight_94a590;
            else if (model == 509)
                grip = gMtbGripRight_94a59c;
            else
                grip = gBikeGripRight_94a584;
        } else {
            int bone = RpHAnimIDGetIndex((RpHAnimHierarchy *)hier, 0x18);
            RwMatrix* matrices = RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)hier);
            CVector local = gBikeGripBone_94a5b4;
            CMatrix hand(matrices + bone, false);
            CVector out;
            local = *Multiply3x3_MV(&out, &hand, &local);
            local = (out = Multiply3x3_VM(local, handlebar));
            grip.x = local.x + grip.x;
            grip.y = local.y + grip.y;
            grip.z = local.z + grip.z;
            hand.~CMatrix();
        }
        bool player = ped->IsPlayer();
        if (m_nFixRightHand) {
            static const int right[5] = {0x18, 0x19, 0x1a, 0x17, 0x16};
            MoveArm_6e6(hier, &handlebar, grip, right, 0.6669999957084656, 0.3330000042915344, 0x12d, player);
        }
        if (m_nFixLeftHand) {
            grip.x = (float)(grip.x * -1.0);
            static const int left[5] = {0x22, 0x23, 0x24, 0x21, 0x20};
            MoveArm_6e6(hier, &handlebar, grip, left, 0.75, 0.4000000059604645, 0x12e, player);
        }
        m_nFixLeftHand = m_nFixRightHand = 0;
    }
    handlebar.~CMatrix();
    frame.~CMatrix();
}

// Field offsets follow the original object layout.

// 0x6e71a0
void CBike::SetModelIndex(int index) {
    CVehicle::SetModelIndex(index);
    for (int i = 0; i < 10; i++)
        m_aBikeNodes[i] = NULL;
    BikeClumpNodes(m_rwObject, m_aBikeNodes);
}

// 0x6e4f10
bool CBike::SetUpWheelColModel(CColModel* colModel) {
    CColModel* param_2 = colModel;
    CVehicleModelInfo* iVar1;
    RwFrame* iVar2;
    CColData* puVar3;
    CColModel* puVar4;
    RwMatrix local_5c;
    CVector local_1c;
    float local_10;
    CColData* local_c;
    RwFrame* local_8;

    local_8 = this->m_aBikeNodes[1];
    local_c = param_2->m_pColData;
    iVar1 = (CVehicleModelInfo*)gModelInfos[this->m_modelIndex];
    puVar4 = GetColModel();
    param_2->m_boundSphere.m_center.x = puVar4->m_boundSphere.m_center.x;
    param_2->m_boundSphere.m_center.y = puVar4->m_boundSphere.m_center.y;
    param_2->m_boundSphere.m_center.z = puVar4->m_boundSphere.m_center.z;
    param_2->m_boundSphere.m_radius = puVar4->m_boundSphere.m_radius;
    param_2->m_vecMin.x = puVar4->m_vecMin.x;
    param_2->m_vecMin.y = puVar4->m_vecMin.y;
    param_2->m_vecMin.z = puVar4->m_vecMin.z;
    param_2->m_vecMax.x = puVar4->m_vecMax.x;
    param_2->m_vecMax.y = puVar4->m_vecMax.y;
    param_2->m_vecMax.z = puVar4->m_vecMax.z;
    iVar2 = this->m_aBikeNodes[4];
    local_5c = iVar2->modelling;
    iVar2 = (RwFrame*)iVar2->object[1]; // the parent frame
    do {
        if (iVar2 == 0) break;
        RwMatrixTransform(&local_5c, (const RwMatrix *)&iVar2->modelling, (RwOpCombineType)2);
        iVar2 = (RwFrame*)iVar2->object[1];
    } while ((intptr_t)iVar2 != (intptr_t)local_8);
    local_1c.x = local_5c.pos.x;
    local_1c.y = local_5c.pos.y;
    local_10 = iVar1->m_fWheelSizeFront * (float)0.5;
    local_1c.z = local_5c.pos.z;
    local_c->m_pSpheres[0].Set(local_10, local_1c, (unsigned char)0x43, (unsigned char)0xd, (unsigned char)0xff);
    iVar2 = this->m_aBikeNodes[5];
    local_5c = iVar2->modelling;
    iVar2 = (RwFrame*)iVar2->object[1]; // the parent frame
    do {
        if (iVar2 == 0) break;
        RwMatrixTransform(&local_5c, (const RwMatrix *)&iVar2->modelling, (RwOpCombineType)2);
        iVar2 = (RwFrame*)iVar2->object[1];
    } while ((intptr_t)iVar2 != (intptr_t)local_8);
    puVar3 = local_c;
    local_1c.x = local_5c.pos.x;
    local_1c.y = local_5c.pos.y;
    local_1c.z = local_5c.pos.z;
    local_c->m_pSpheres[1].Set(iVar1->m_fWheelSizeRear * (float)0.5, local_1c, (unsigned char)0x43, (unsigned char)0xf, (unsigned char)0xff);
    puVar3->m_nNumSpheres = 2;
    return 1;
}
