// Static initializers (and their globals) of unit 0x6eb39e, whose file is being split:
// temporary home, to be merged into the unit's file.
// Also the first game function of the unit written so far (CBike, by the callers' use).
#include "ShadowLights.h"
#include "CarCtrl.h"
#include "WeaponProjectiles.h"
#include "Common.h"
#include "ColourSet_577.h"
#include "Maths.h"
#include "Vector.h"
#include "Darkel.h"
#include "RdataConsts.h"
#include "events/EventClasses.h"
#include "ColPoint.h"
#include "Bike.h"
#include "RideAnimData.h"
#include <new>
#include "Ped.h"
#include "PlayerInfo.h"
#include "PlayerPed.h"

#include "Pad.h"
#include "HandlingMgr.h"
#include "Transmission.h"
#include "Camera.h"
#include "AnimBlock.h"
#include "EventGroup.h"
#include "PedIntelligence.h"

#include "Matrix.h"
#include "ColModel.h"
#include "ColData.h"
#include "ColLine.h"
#include "VehicleModelInfo.h"
#include "Quaternion.h"
#include "rw_min.h"
#include <math.h>
#include <string.h>
#include "RwGlobals.h"
#include "BaseModelInfo.h"
#include "Timer.h"
#include "DataGlobalsC.h"
#include "DataGlobals.h"
#include "CollisionTests.h"
#include "World.h"
#include "MouseState.h"

class CEntity;
// the bike put on the ground: vertical line tests (5 above to 5 below) under its front (col max y) and
// rear (col min y) ends give the wheels' surfaces (+0x544 / +0x570), the touched entity (+0x48c, its
// +0x1c bits 30 / 31 copied) and heights; the matrix pitched to them, the position halfway plus the
// vtable's height above road (slot 53)
// 0x6edb00
void CBike::PlaceOnRoadProperly() {
    CBike* b = this;
    float front = GetColModel()->m_vecMax.y;
    float rear = -GetColModel()->m_vecMin.y;
    CMatrixLink* m = this->m_matrix;
    CVector fwd = CVector(m->up.x, m->up.y, m->up.z);
    float* pos = m ? &m->pos.x : &b->m_placement.x;
    float rx = pos[0] - fwd.x * rear, ry = pos[1] - fwd.y * rear;
    float fx = pos[0] + fwd.x * front, fy = pos[1] + fwd.y * front;
    CColPoint col;
    CEntity* hit;
    CVector p;
    float fz, rz;
    p.x = fx;
    p.y = fy;
    p.z = pos[2] + 5.0f;
    if (ProcessVerticalLine(&p, pos[2] - 5.0f, &col, &hit, 1, 0, 0, 0, 0, 0, 0)) {
        fz = col.point.z;
        this->m_FrontCollPoly.lighting = col.field_24[1];
        this->m_pEntityWeAreOn = hit;
        unsigned hf = hit->m_flags;
        b->m_flags ^= (b->m_flags ^ hf) & 0x40000000;
        b->m_flags = (hf ^ b->m_flags) & 0x7fffffff ^ hf;
    } else {
        fz = pos[2];
    }
    p.x = rx;
    p.y = ry;
    p.z = pos[2] + 5.0f;
    if (ProcessVerticalLine(&p, pos[2] - 5.0f, &col, &hit, 1, 0, 0, 0, 0, 0, 0)) {
        rz = col.point.z;
        this->m_RearCollPoly.lighting = col.field_24[1];
        this->m_pEntityWeAreOn = hit;
        unsigned hf = hit->m_flags;
        b->m_flags ^= (b->m_flags ^ hf) & 0x40000000;
        b->m_flags = (hf ^ b->m_flags) & 0x7fffffff ^ hf;
    } else {
        rz = pos[2];
    }
    double len = rear + front;
    float a = (float)atan((fz - rz) / len);
    float c = cos(a);
    m->right.x = (float)((fy - ry) / len);
    m->right.y = (float)-((fx - rx) / len);
    m->right.z = 0.0f;
    m->up.x = -c * m->right.y;
    m->up.y = c * m->right.x;
    m->up.z = sin(a);
    CVector t;
    CVector* at = (&(t = CrossProduct(m->right, m->up)));
    m->at.x = at->x;
    m->at.y = at->y;
    m->at.z = at->z;
    float nx = (float)((fx + rx) * 0.5), ny = (float)((fy + ry) * 0.5);
    float nz = (float)((fz + rz) * 0.5);
    nz = b->GetHeightAboveRoad() + nz;
    CMatrixLink* mm = this->m_matrix;
    if (mm) {
        mm->pos.x = nx;
        mm->pos.y = ny;
        mm->pos.z = nz;
    } else {
        this->m_placement.x = nx;
        this->m_placement.y = ny;
        this->m_placement.z = nz;
    }
}

// a seat-relative position on the bike in the world as if it stood upright: x along side =
// up x (0,0,1) (plus (col +0x14 - +0xc, i.e. box max z - max x, when positive) times at . side), y along up, z along
// side x up, all of seat - offset, then the bike's position (called from 0x674f20 with the
// entry-point offset and the seat position)
// 0x6ede90
CVector CBike::GetCorrectedWorldDoorPosition(CVector offset, CVector seat) {
    CMatrix* m = this->m_matrix;
    CVector z;
    z.x = 0.0f;
    z.y = 0.0f;
    z.z = 1.0f;
    CVector side, upright;
    side = CrossProduct(m->up, z);
    upright = CrossProduct(side, this->m_matrix->up);
    m = this->m_matrix;
    float k = m->at.y * side.y + m->at.x * side.x + m->at.z * side.z;
    CColModel* col = GetColModel();
    float h = 0.0f;
    if (col->m_vecMax.x < col->m_vecMax.z)
        h = col->m_vecMax.z - col->m_vecMax.x;
    CVector out;
    out.x = 0.0f;
    out.y = 0.0f;
    out.z = 0.0f;
    float t = seat.y - offset.y;
    m = this->m_matrix;
    out.x = out.x + m->up.x * t;
    out.y = out.y + m->up.y * t;
    out.z = out.z + m->up.z * t;
    t = seat.x - offset.x + h * k;
    out.x = out.x + side.x * t;
    out.y = out.y + side.y * t;
    out.z = out.z + side.z * t;
    t = seat.z - offset.z;
    out.x = out.x + upright.x * t;
    out.y = out.y + upright.y * t;
    out.z = out.z + upright.z * t;
    m = this->m_matrix;
    CVector* pos = m ? &m->pos : m_placement.GetPos();
    out.x += pos->x;
    out.y += pos->y;
    out.z += pos->z;
    return out;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
float g_94a570 = 0.0004f; // 0x94a570
// 0x89c5e0 target: ??__EgBikeGripScale@@YAXXZ
float gBikeGripScale = g_94a570 * 10.0; // 0xca8898

// 0x6ee0a0 constructs a bike in a vehicle-pool slot.


// 0x6eca70
void CBike::Render() {
    int previous = 0;
    gRwEngineInstance->dOpenDevice.fpRenderStateGet(0x1e, &previous);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0x1e, (void*)1);
    this->m_nTimeTillWeNeedThisCar = gTimeMs + 3000;
    CBike* rendering = this;
    rendering->CVehicle::Render();
    if (m_nRenderLightsFlags & 1) {
        rendering->CalculateLeanMatrix();
        rendering->RenderLights(0, &GetLeanMatrix(), 1);
    }
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0x1e, (void*)(intptr_t)previous);
}

unsigned gBikeRiderCollisionInit_ca8890; // 0xca8890
CColPoint gBikeRiderCollisionPoints_ca8310[32]; // 0xca8310

// 0x6ecb00
int CBike::ProcessEntityCollision(CEntity* other, CColPoint* pointsValue) {
    CColPoint* points = pointsValue;
    unsigned otherType = other->m_typeStatus & 7;
    if ((m_typeStatus >> 3) != 2)
        m_vehicleFlagBytes[3] |= 1;
    CColModel* col = GetColModel();
    CColData* data = col->m_pColData;
    float* ratios = m_suspensionCompression;
    float previous[4];
    memcpy(previous, ratios, sizeof previous);
    if (m_physicalFlags & 0x9000 || otherType == 3)
        data->m_nNoOfLines = 0;
    if (!other->m_matrix) {
        other->AllocateMatrix();
        other->m_placement.UpdateMatrix(other->m_matrix);
    }
    CColModel* otherCol = other->GetColModel();
    CColPoint* wheelPoints = m_wheelColPoints;
    int count = ProcessColModels(m_matrix, col, other->m_matrix, otherCol, points,
                                        wheelPoints, ratios, false);
    CPed* rider = this->m_driver;
    if (rider && m_nTestPedCollision) {
        CColModel* riderCol = rider->GetColModel();
        gBikeRiderCollisionInit_ca8890 |= 1;
        if (!riderCol->m_pColData->m_nNoOfLines) {
            CMatrix riderMatrix(*m_matrix);
            CVehicleModelInfo* model = (CVehicleModelInfo*)gModelInfos[m_modelIndex];
            CVector* dummy = model->m_pVehicleStruct->m_avDummyPos;
            if (model->m_nVehicleType != 5)
                dummy += 4;
            CVector shift;
            Multiply3x3_MV(&shift, m_matrix, dummy);
            riderMatrix.pos = riderMatrix.pos + shift;
            if (!other->m_matrix) {
                other->AllocateMatrix();
                other->m_placement.UpdateMatrix(other->m_matrix);
            }
            int hits = ProcessColModels(&riderMatrix, rider->GetColModel(), other->m_matrix,
                                               other->GetColModel(), gBikeRiderCollisionPoints_ca8310, 0, 0, false);
            if (hits > 0 && m_nTestPedCollision == 1)
                m_nTestPedCollision = 0;
            else {
                for (int i = 0; i < hits && count < 31; ++i) {
                    CColPoint* hit = &gBikeRiderCollisionPoints_ca8310[i];
                    if (hit->field_21) {
                        points[count].Assign(hit);
                        ++count;
                    }
                }
            }
        }
    }

    int wheelHits = 0;
    if (!data->m_nNoOfLines)
        data->m_nNoOfLines = 4;
    else {
        for (int wheel = 0; wheel < 4; ++wheel) {
            if (!(ratios[wheel] < 1.0f && ratios[wheel] < previous[wheel]))
                continue;
            ++wheelHits;
            CColPoint* point = &wheelPoints[wheel];
            m_anCollisionLighting[wheel] = point->field_24[1];
            if (otherType == 2 || otherType == 4) {
                CEntity** contact = &m_aGroundPhysicalPtrs[wheel];
                *contact = other;
                other->RegisterReference(contact);
                m_contactOffsets[wheel] = point->point - *other->GetPosition();
                if (otherType == 2)
                    m_anCollisionLighting[wheel] = ((CVehicle*)other)->m_anCollisionLighting[wheel];
            }
            m_nContactSurface = point->surfaceB;
            if (otherType == 1) {
                this->m_pEntityWeAreOn = other;
                m_flags = (m_flags & ~0xc0000000) | (other->m_flags & 0xc0000000);
            }
        }
    }
    if (count > 0 || wheelHits > 0) {
        AddCollidedEntity(other);
        if (otherType != 1)
            ((CPhysical*)other)->AddCollidedEntity(this);
        if (count > 0 && (otherType == 1 || (otherType == 4 && (((CPhysical*)other)->m_physicalFlags & 4))))
            m_flags |= 0x1000;
    }
    return count;
}

RwFrame* BikeClumpNodes(RwObject* clump, RwFrame** nodes); // 0x4cf4a0
void* RwMalloc(size_t size, unsigned int hint); // 0x778660 (rw_api.h: RwUInt32 hint)



#define BIKE_AT(type, offset) (*(type*)(bike + (offset)))

// 0x6ee0a0
CBike::CBike(int model, unsigned char createdBy) : CVehicle(createdBy) {
    this->GetLeanMatrix().m_ownsAttached = 0;
    this->GetLeanMatrix().m_attached = 0;
    ::new (&m_rideAnimGroup) CRideAnimData();
    CVehicleModelInfo* modelInfo = (CVehicleModelInfo*)gModelInfos[model];
    unsigned char handlingId = modelInfo->m_nHandlingId;
    if (modelInfo->m_nVehicleType == 9) {
        int group = modelInfo->GetAnimFileIndex();
        int anim = gAnimBlocks[group].groupId;
        this->m_rideAnimGroup = anim >= 2 && anim <= 6 ? anim : 2;
    }
    this->m_fireTimer = 0.0f;
    this->m_nVehicleSubType = this->m_nVehicleType = 9;
    this->m_nBrakesOn = 0;
    this->m_bikeFlags = 0;
    this->CVehicle::SetModelIndex(model);
    for (int i = 0; i < 10; ++i)
        m_aBikeNodes[i] = 0;
    BikeClumpNodes(this->m_rwObject, m_aBikeNodes);
    tHandlingData* handling = &gHandlingMgr.m_aVehicleHandling[handlingId];
    this->m_pHandling = handling;
    this->m_BikeHandling = &gHandlingMgr.m_aBikeHandling[handlingId - 162];
    this->m_nHandlingFlags = handling->m_nHandlingFlags;
    this->m_pFlyingHandlingData = gHandlingMgr.Func_6f88f0(handlingId);
    this->m_fBrakeCount = 20.0f;
    modelInfo->ChooseVehicleColour((char*)&m_nPrimaryColor, (char*)&m_nSecondaryColor, (char*)&m_nTertiaryColor, (char*)&m_nQuaternaryColor, 1);
    this->m_fSwingArmLength = this->m_fForkYOffset = this->m_fForkZOffset = 0.0f;
    float steeringAngle = (float)(modelInfo->m_fBikeSteerAngle * PI / 180.0);
    this->m_fSteerAngleTan = tanf(steeringAngle);
    this->m_nFixLeftHand = 0;
    this->m_nFixRightHand = 0;
    this->m_mass = handling->m_fMass;
    this->m_turnMass = handling->m_fTurnMass;
    this->m_vecCentreOfMass.x = handling->m_vecCentreOfMass.x;
    this->m_vecCentreOfMass.y = handling->m_vecCentreOfMass.y;
    this->m_vecCentreOfMass.z = 0.1f;
    float drag = handling->m_fDragMult;
    this->m_airResistance = drag > 0.01f ? (float)(drag * 0.5 / 1000.0) : drag;
    this->m_elasticity = 0.05f;
    this->m_buoyancyConstant = handling->m_fBuoyancyConstant;
    this->m_fireDamageEntity = 0;
    this->m_pWhoInstalledBombOnMe = 0;
    this->m_brakePedal = 0.0f;
    this->m_steerAngle = 0.0f;
    this->m_gasPedal = 0.0f;
    this->m_GasPedalAudioRevs = 0.0f;
    this->m_burnout = 1.0f;
    this->m_fBrakingSlide = this->m_PrevSpeed = 0.0f;
    for (int i = 0; i < 2; ++i) {
        m_wheelSurface[i] = 0;
        m_wheelRotation[i] = m_wheelSpeed[i] = 0.0f;
        m_wheelState[i] = 0;
        m_bWheelBloody[i] = m_bMoreSkidMarks[i] = m_wheelStatus[i] = 0;
    }
    for (int i = 0; i < 4; ++i) {
        m_suspensionCompression[i] = m_previousCompression[i] = 1.0f;
        m_contactTime[i] = 0.0f;
        m_aGroundPhysicalPtrs[i] = 0;
        m_contactOffsets[i].x = m_contactOffsets[i].y = m_contactOffsets[i].z = 0.0f;
    }
    this->m_nNoOfContactWheels = 0;
    this->m_rearWheelContact = 0;
    this->m_fHeightAboveRoad = 0.0f;
    this->m_previousRearWheelContact = 0;
    this->m_gripScale = 1.0f;
    CColModel* col = modelInfo->m_pColModel;
    CColData* colData = col->m_pColData;
    CColLine*& lines = colData->m_pLines;
    const float uninitialisedLine = 99999.99f;
    if (!lines) {
        colData->m_nNoOfLines = 4;
        lines = (CColLine*)RwMalloc(4 * sizeof(CColLine), 0);
        lines[1].start.z = uninitialisedLine;
    }
    lines[0].start.z = uninitialisedLine;
    this->CBike::SetupSuspensionLines();
    this->m_autoPilot.m_nCarMission = 0;
    this->m_autoPilot.m_nTempAction = 0;
    this->m_autoPilot.m_nCarCtrlFlags &= 0xfb;
    this->m_vehicleFlagBytes[1] &= 0xf0;
    this->m_autoPilot.m_nTimeToStartMission = gTimeMs;
    this->m_typeStatus = (this->m_typeStatus & 7) | 0x10;
    this->m_nNumPassengers = this->m_bLeanMatrixCalculated = 0;
    GetLeanMatrix() = *this->m_matrix;
    this->m_previousMoveSpeed.x = this->m_previousMoveSpeed.y = this->m_previousMoveSpeed.z = 0.0f;
    GetVehicleAudio().Initialise((CVehicle*)this);
}

#undef BIKE_AT

void UpdateSimpleBikeAI(CVehicle* vehicle); // 0x41ea40
void MoveSimpleBike(CVehicle* vehicle);     // 0x438c50
void DriveBikeAI(CVehicle* vehicle);        // 0x43a050
extern char gUseCarAI[16];                   // 0x9f50c0
extern float gTimeStep;                     // 0xc0fd50
float Max(float a, float b);                // 0x421950 (the larger)
float GetStatModifier(int which);           // 0x570260

// 0x6eb3b0
bool CBike::ProcessAI(int* flags) {
    CVehicle* vehicle = (CVehicle*)this;
    CVehicleModelInfo* model = (CVehicleModelInfo*)gModelInfos[vehicle->m_modelIndex];
    unsigned char& input = this->m_vehicleFlagBytes[0];
    unsigned char& bikeFlags = this->m_bikeFlags;
    float& gas = this->m_gasPedal;
    float& brake = this->m_brakePedal;
    int& hazardTimer = this->m_hornTimer;
    this->m_autoPilot.m_nCarCtrlFlags &= 0xfc;
    signed char recording = this->m_autoPilot.m_vehicleRecordingId;
    if (recording >= 0 && !gUseCarAI[recording]) {
        *flags += 2;
        return false;
    }
    unsigned status = m_typeStatus >> 3;
    switch (status) {
        case 0:
            *flags += 2;
            bikeFlags &= ~8;
            if (FindPlayerPed(-1)->m_pedState != 0x3d && FindPlayerPed(-1)->m_pedState != 0x3a) {
                if (this->m_driver) {
                    if (gPlayerInfos[0].m_ped == (CPlayerPed*)this->m_driver)
                        ProcessControlInputs(0);
                    else if (gPlayerInfos[1].m_ped == (CPlayerPed*)this->m_driver)
                        ProcessControlInputs(1);
                }
                float& lean = this->m_leanFwd;
                tBikeHandlingData* bikeHandling = this->m_BikeHandling;
                if (lean < 0.0f) {
                    this->m_vecCentreOfMass.y = bikeHandling->m_fLeanBakCOM * lean + this->m_pHandling->m_vecCentreOfMass.y;
                    if ((brake == 0.0f && !(input & 0x20)) || !this->m_nNoOfContactWheels) {
                        float mag = m_vecMoveSpeed.Magnitude();
                        float limit = mag > 0.1f ? 0.1f : mag;
                                                float t = (Max((float)(limit / 0.1f), gas) * 0.5 + gas * 0.5) * (m_turnMass * lean * bikeHandling->m_fLeanBakForce * limit);
                        float force = GetStatModifier(11) * t;
                        CVector point = CVector(m_matrix->up.x + this->m_vecCentreOfMass.x, this->m_vecCentreOfMass.y + m_matrix->up.y, this->m_vecCentreOfMass.z + m_matrix->up.z);
                        force = -force * gTimeStep;
                        CVector turn = CVector(force * m_matrix->at.x, force * m_matrix->at.y, force * m_matrix->at.z);
                        ApplyTurnForce(turn, point);
                    }
                } else {
                    this->m_vecCentreOfMass.y = bikeHandling->m_fLeanFwdCOM * lean + this->m_pHandling->m_vecCentreOfMass.y;
                    if (brake < 0.0f || !this->m_nNoOfContactWheels) {
                        float mag = m_vecMoveSpeed.Magnitude();
                        float limit = mag > 0.1f ? 0.1f : mag;
                                                float t = (Max((float)(limit / 0.1f), brake) * 0.5 + brake * 0.5) * (m_turnMass * lean * bikeHandling->m_fLeanFwdForce * limit);
                        float force = GetStatModifier(11) * t;
                        CVector point = CVector(m_matrix->up.x + this->m_vecCentreOfMass.x, this->m_vecCentreOfMass.y + m_matrix->up.y, this->m_vecCentreOfMass.z + m_matrix->up.z);
                        force = -force * gTimeStep;
                        CVector turn = CVector(force * m_matrix->at.x, force * m_matrix->at.y, force * m_matrix->at.z);
                        ApplyTurnForce(turn, point);
                    }
                }
                PruneReferences();
                if (!(m_typeStatus & 0xf8))
                    this->DoDriveByShootings();
                DoSoftGroundResistance(flags);
            }
            if (CPad::GetPad(0)->CarGunJustDown())
                ActivateBomb();
            break;
        case 1:
            *flags += 2;
            break;
        case 2: {
            UpdateSimpleBikeAI(vehicle);
            vehicle->CPhysical::ProcessControl();
            MoveSimpleBike(vehicle);
            this->m_previousRearWheelContact = this->m_rearWheelContact;
            this->m_nNoOfContactWheels = 2;
            this->m_rearWheelContact = 2;
            CTransmission* transmission = &m_pHandling->m_transmissionData;
            transmission->CalcGear((float)(this->m_autoPilot.m_speed / 50.0), this->m_currentGear);
            for (int i = 0; i < 2; ++i) {
                float step = gTimeStep;
                float radius = (float)((&model->m_fWheelSizeFront)[i] * 0.5);
                float rotation = this->ProcessWheelRotation(0, &vehicle->m_matrix->up, &m_vecMoveSpeed, radius);
                m_wheelRotation[i] += rotation * step;
            }
            if (this->m_autoPilot.m_nCarCtrlFlags & 3)
                vehicle->PlayCarHorn();
            if (hazardTimer)
                --hazardTimer;
            this->m_vehicleFlagBytes[3] &= 0xde;
            bikeFlags &= 0x7f;
            break;
        }
        case 3:
        case 12:
            UpdateSimpleBikeAI(vehicle);
            DriveBikeAI(vehicle);
            if (this->m_autoPilot.m_nCarCtrlFlags & 3)
                vehicle->PlayCarHorn();
            *flags += 2;
            bikeFlags &= 0x7f;
            if (!(this->m_vehicleFlagBytes[2] & 8)) {
                bikeFlags &= 0xf7;
                break;
            }
            input |= 0x20;
            gas = 0.0f;
            brake = 1.0f;
            break;
        case 4: {
            brake = 0.0f;
            CVector& speed = m_vecMoveSpeed;
            if (speed.MagnitudeSqr() < 0.01f || (bikeFlags & 0x10))
                input |= 0x20;
            else
                input &= ~0x20;
            gas = 0.0f;
            hazardTimer = 0;
            bool immobile = (this->m_vehicleFlagBytes[2] & 8) != 0;
            if ((this->m_driver || this->m_passengers[0] || immobile) && !(bikeFlags & 0x10))
                *flags += 2;
            bikeFlags &= 0x7f;
            this->m_animLeanLeft = this->m_animLeanFwd = 0.0f;
            if (immobile) {
                input |= 0x20;
                gas = 0.0f;
                brake = 1.0f;
            }
            break;
        }
        case 5:
            input |= 0x20;
            bikeFlags &= 0x7f;
            brake = 0.05f;
            hazardTimer = 0;
            this->m_steerAngle = gas = 0.0f;
            this->m_animLeanLeft = this->m_animLeanFwd = 0.0f;
            break;
        case 9:
            if (m_vecMoveSpeed.MagnitudeSqr() >= 0.01f) {
                input &= ~0x20;
                brake = 0.0f;
            } else {
                input |= 0x20;
                brake = 1.0f;
            }
            this->m_steerAngle = gas = 0.0f;
            hazardTimer = 0;
            *flags += 2;
            bikeFlags &= 0x7f;
            break;
    }
    return true;
}

// the rider's pad (0x550530, Pad.cpp): stick, pedal and button readers
extern char gEnableMouseSteering;                  // 0xcb92d2
float gBikeSteerSquared_ca8894; // 0xca8894
extern int gGameLogicState;            // 0x9e2358

// the player's pad into steering (+0x58c), lean (+0x650), gas / brake and handbrake
// 0x6ecef0
void CBike::ProcessControlInputs(int a0) {
    unsigned char padIndex = (unsigned char)a0;
    CVector& speed = m_vecMoveSpeed;
    unsigned char& input = this->m_vehicleFlagBytes[0];
    float& steer = this->m_fRawSteerAngle;
    float& lean = this->m_leanFwd;
    float& gas = this->m_gasPedal;
    float& brake = this->m_brakePedal;
    float forward = m_matrix->up.y * speed.y + m_matrix->up.x * speed.x + m_matrix->up.z * speed.z;
    if (CPad::GetPad(padIndex)->GetExitVehicle())
        input |= 0x20;
    else
        input ^= (((CPad::GetPad(padIndex)->GetHandBrake() != 0) << 5) ^ input) & 0x20;

    if (gUseMouse3rdPerson && gEnableMouseSteering) {
        CPad::GetPad(padIndex);
        bool mouse = true;
        if (gMouseCur.x == 0.0f && (CPad::GetPad(padIndex), gMouseCur.y == 0.0f)) {
            if (!(0.0f < fabsf(steer)) || d6c_cb92d4 != 2 ||
                CPad::GetPad(padIndex)->GetSteeringLeftRight() || CPad::GetPad(padIndex)->GetSteeringUpDown()) {
                if (!CPad::GetPad(padIndex)->GetSteeringLeftRight() && !CPad::GetPad(padIndex)->GetSteeringUpDown() &&
                    d6c_cb92d4 == 2)
                    goto clamp;
                mouse = false;
            }
        }
        if (mouse) {
            d6c_cb92d4 = 2;
            if (!CPad::GetPad(padIndex)->NewState.m_bVehicleMouseLook) {
                CPad::GetPad(padIndex);
                steer = (float)(steer - gMouseCur.x * 0.0035000001080334187);
                CPad::GetPad(padIndex);
                lean = (float)(lean - gMouseCur.y * 0.0035000001080334187);
            }
            if (fabsf(steer) < 0.35f || CPad::GetPad(padIndex)->NewState.m_bVehicleMouseLook)
                steer *= (float)pow((double)0.98f, (double)gTimeStep);
            if (fabsf(lean) < 0.35f || CPad::GetPad(padIndex)->NewState.m_bVehicleMouseLook)
                lean *= (float)pow((double)0.98f, (double)gTimeStep);
            goto clamp;
        }
        d6c_cb92d4 = 0;
    }
    {
        float step = gTimeStep;
        steer = (float)((-CPad::GetPad(padIndex)->GetSteeringLeftRight() / 128.0 - steer) * 0.2f * step + steer);
        step = gTimeStep;
        lean = (float)((-CPad::GetPad(padIndex)->GetSteeringUpDown() / 128.0 - lean) * 0.2f * step + lean);
    }
clamp:
    if (steer <= -1.0f)
        steer = -1.0f;
    else if (steer >= 1.0f)
        steer = 1.0f;
    if (lean <= -1.0f)
        lean = -1.0f;
    else if (lean >= 1.0f)
        lean = 1.0f;

    float pedal = (float)((CPad::GetPad(padIndex)->GetAccelerate() - CPad::GetPad(padIndex)->GetBrake()) / 255.0);
    float absForward = forward < 0.0f ? -forward : forward;
    if (absForward < 0.01f) {
        if (CPad::GetPad(padIndex)->GetAccelerate() > 150.0 && CPad::GetPad(padIndex)->GetBrake() > 150.0 &&
            this->m_nVehicleSubType != 10) {
            gas = (float)(CPad::GetPad(padIndex)->GetAccelerate() / 255.0);
            brake = (float)(CPad::GetPad(padIndex)->GetBrake() / 255.0);
            this->m_nBrakesOn = 1;
        } else {
            gas = pedal;
            brake = 0.0f;
        }
    } else if (forward < 0.0f ? pedal >= 0.0f : pedal < 0.0f) {
        gas = 0.0f;
        brake = forward < 0.0f ? pedal : -pedal;
    } else {
        gas = pedal;
        brake = 0.0f;
    }

    gBikeSteerSquared_ca8894 = steer >= 0.0f ? steer * steer : -steer * steer;
    signed char recording = this->m_autoPilot.m_vehicleRecordingId;
    if (recording < 0 || gUseCarAI[recording])
        this->m_steerAngle = (float)(m_pHandling->m_fSteeringLock * PI /
                                     180.0 * gBikeSteerSquared_ca8894);
    if (this->m_vehicleFlagBytes[1] & 0x10) {
        if ((gTimeMs & 0x3c00) < 0x3000)
            gas = 1.0f;
        if ((unsigned char)((gTimeMs >> 10) + 6 & 0xf) < 0xc)
            brake = 0.0f;
        input &= ~0x20;
        if (gTimeMs & 0x800)
            this->m_steerAngle = (this->m_steerAngle + 0.08f);
        else
            this->m_steerAngle = (this->m_steerAngle - 0.03f);
    }
    if (CPad::GetPad(0)->DisablePlayerControls && gGameLogicState != 2) {
        input |= 0x20;
        brake = 1.0f;
        gas = 0.0f;
        ((CPed*)FindPlayerPed(-1))->Func_6290b0();
        float magnitude = sqrtf(speed.MagnitudeSqr());
        if (magnitude > 0.28f) {
            float scale = (float)(0.2800000011920929 / magnitude);
            speed.x = scale * speed.x;
            speed.y = speed.y * scale;
            speed.z = scale * speed.z;
        }
    }
}


void WorldAdd(class CEntity* e); // 0x57c410
void WorldRemove(class CEntity* e); // 0x57c480

// 0x6ebac0
void CBike::Teleport(CVector pos, char param_5) {
    CBike* param_1 = this;
    WorldRemove(param_1);
    if (this->m_matrix == 0) {
        m_placement.x = pos.x;
        m_placement.y = pos.y;
        m_placement.z = pos.z;
    } else {
        this->m_matrix->pos.x = pos.x;
        this->m_matrix->pos.y = pos.y;
        this->m_matrix->pos.z = pos.z;
    }
    if (param_5 != '\0') {
        this->SetOrientation(0.0f, 0.0f, 0.0f);
    }
    this->m_vecMoveSpeed.x = 0.0f;
    this->m_vecMoveSpeed.y = 0.0f;
    this->m_vecMoveSpeed.z = 0.0f;
    this->m_vecTurnSpeed.x = 0.0f;
    this->m_vecTurnSpeed.y = 0.0f;
    this->m_vecTurnSpeed.z = 0.0f;
    this->m_wheelRotation[0] = 0.0f;
    this->m_wheelRotation[1] = 0.0f;
    this->m_wheelState[0] = 0;
    this->m_wheelState[1] = 0;
    this->m_suspensionCompression[0] = 1.0f;
    this->m_suspensionCompression[1] = 1.0f;
    this->m_suspensionCompression[2] = 1.0f;
    this->m_suspensionCompression[3] = 1.0f;
    this->m_contactTime[0] = 0.0f;
    this->m_contactTime[1] = 0.0f;
    this->m_contactTime[2] = 0.0f;
    this->m_contactTime[3] = 0.0f;
    WorldAdd(param_1);
    return;
}

void ProcessRiderAnims(CPed* ped, CVehicle* vehicle, CRideAnimData* anims, tBikeHandlingData* bikeHandling, int a4); // 0x6e5ab0

// 0x6ee060
void CBike::ProcessDrivingAnims(CPed* param_2, int unused0) {
    if (((m_flags & 0x20000) == 0) || ((m_typeStatus & 0xf8) == 0)) {
        ProcessRiderAnims((CPed*)((intptr_t)param_2), (CVehicle*)this, (CRideAnimData*)&m_rideAnimGroup, m_BikeHandling, 0);
    }
    return;
}

// Drafts: callee conventions not verified yet.
float g_94a558 = 0.02f; // 0x94a558
float g_94a55c = 0.3f; // 0x94a55c minimum speed for the wheel knock-off event
float g_94a560 = 0.55f; // 0x94a560 stricter minimum for a bike with no type-status bits
void d6c_766980(RwObject* clump, int flags); // 0x766980
float __CIcos();                                                                                // 0x854350
float Func_854480();                                                                                // 0x854480
float __CIasin();                                                                                // 0x8545b0
float RandomFloat(float lo, float hi);                                                              // 0x41cc40
void UpdateBmxVehicleShadow(CVehicle* vehicle, int kind);                                                     // 0x74b5d0 (RealTimeShadow.cpp)

// thiscall helpers of other classes, called on the bike (this is passed in ecx)

// 0x6ed600
void CBike::BlowUpCar(CEntity* damager, bool noEffect) {
    if ((m_vehicleFlagBytes[2] & 0x20) == 0) return;
    m_physicalFlags |= 0x20000000;
    m_vecMoveSpeed.z += (float)0.12999999523162842;
    m_typeStatus = (m_typeStatus & 7) | 0x28;
    d6c_766980(m_rwObject, 0x4000);
    CMatrixLink* mat = m_matrix;
    m_fHealth = 0;
    m_wBombTimer = 0;
    float* p = mat != 0 ? &mat->pos.x : &m_placement.x;
    gCamera.CamShake(0.4f, p[0], p[1], p[2]);
    this->Func_70bd20();
    m_bombFlags &= 0xe7;
    m_vehicleFlagBytes[0] &= 0xaf;
    this->ChangeLawEnforcerState(0);
    p = m_matrix != 0 ? &m_matrix->pos.x : &m_placement.x;
    CVector at;
    at.x = p[0];
    at.y = p[1];
    at.z = p[2];
    AddExplosion(this, damager, 4, at, 0, 1, -1.0f, noEffect);
    CDarkel::RegisterCarBlownUpByPlayer(this, 0);
}

// 0x6ed710
// shortcut: the original's EH frame and its two local event objects (local_a0, local_64) are not modelled
bool CBike::BurstTyre(int a0, int a1) {
    if ((m_vehicleFlagBytes[3] & 0x80) != 0 || (m_physicalFlags & 0x20000000) != 0) return false;
    unsigned wheel = (unsigned char)a0;
    if (wheel == 0xd) wheel = 0;
    else if (wheel == 0xf) wheel = 1;
    bool result = false;
    if (m_wheelStatus[wheel] == 0) {
        m_wheelStatus[wheel] = 1;
        GetVehicleAudio().AddAudioEvent(0x5a, 0.0f);
        if ((m_typeStatus & 0xf8) == 0x10) SlowVehicleAtPathNode(this);
        if (a1 != 0) {
            CMatrix* m = m_matrix;
            float f = RandomFloat(-g_94a558, g_94a558);
            float fx = f * m_mass;
            {
                CVector force = CVector(fx * m->right.x, m->right.y * fx, fx * m->right.z);
                this->ApplyMoveForce(force);
            }
            f = RandomFloat(-g_94a558, g_94a558);
            fx = f * m_turnMass;
            {
                CVector force = CVector(fx * m->right.x, m->right.y * fx, fx * m->right.z);
                CVector point = CVector(m->up.x, m->up.y, m->up.z);
                this->ApplyTurnForce(force, point);
            }
        }
        result = true;
    }
    if (m_driver != 0) {
        if (wheel == 0) {
            if (1.0f <= m_previousCompression[0] && 1.0f <= m_previousCompression[1]) return result;
        } else {
            if (1.0f <= m_previousCompression[2] && 1.0f <= m_previousCompression[3]) return result;
        }
        // The original uses the 3D speed to suppress wheel-off events below 0.3, or below 0.55
        // when the bike's type-status high bits are clear.
        double speed = sqrt((double)m_vecMoveSpeed.x * m_vecMoveSpeed.x +
                            (double)m_vecMoveSpeed.y * m_vecMoveSpeed.y +
                            (double)m_vecMoveSpeed.z * m_vecMoveSpeed.z);
        if (speed <= g_94a55c || (!(m_typeStatus & 0xf8) && speed <= g_94a560))
            return result;
        // draft: the wheel 0 / wheel 1 event bodies below are the original's, not checked
        if (wheel == 0) {
            CEventKnockOffBike ev(this, &m_vecMoveSpeed, (CVector*)(&m_vecLastCollisionImpactVelocity.x), 0.0f, 0.0f, 0x31, 0, 0, 0, true, false);
            m_driver->m_intelligence->GetEventGroup()->Add((CEvent*)&ev, false);
            if (m_passengers[0] != 0) {
                CEventKnockOffBike ev2(this, &m_vecMoveSpeed, (CVector*)(&m_vecLastCollisionImpactVelocity.x), 0.0f, 0.0f, 0x31, 0, 0, 0, false, false);
                m_passengers[0]->m_intelligence->GetEventGroup()->Add((CEvent*)&ev2, false);
            }
            return result;
        }
        CMatrix* m = m_matrix;
        float f = (g_94a558 + g_94a558) * m_turnMass;
        {
            CVector force = CVector(f * m->right.x, m->right.y * f, f * m->right.z);
            CVector point = CVector(m->up.x, m->up.y, m->up.z);
            this->ApplyTurnForce(force, point);
        }
    }
    return result;
}

extern float gTimeStep;  // 0xc0fd50 (time step)
float g_94a574 = 0.00555556f; // 0x94a574
// thiscall members of CVehicle called on the bike (Vehicle.cpp has them under these class names)
void RegisterCorona(uintptr_t id, void* entity, unsigned char r, unsigned char g, unsigned char b, unsigned char a,
                    CVector* pos, float size, float farClip, unsigned char texture, char flare, char reflection,
                    char checkObstacles, char unk, float angle, char longDistance, float nearClip,
                    char fadeState, float fadeSpeed, char onlyFromBelow, char reflectionDelay); // 0x7310c0

// the bike before drawing: suspension heights, wheel effects (0x718b30), lean matrix, exhaust (0x718490),
// model 0x20b's siren coronas and light, lights and shadow, the wheel spins, then the frames: forks steered
// about the steering axis (a quaternion), rear forks / swing arm, wheels, mudguard and the chassis leaned
// 0x6ebbd0
void CBike::PreRender() {
    CVehicle::PreRender();
    CColModel* colModel = GetColModel();
    CColData* colData = colModel->m_pColData;
    CColLine* lines = colData->m_pLines;
    if (m_vehicleFlagBytes[3] & 1) {
        DoBurstAndSoftGroundRatios();
        float a = 1.0f - m_springLength[0] / m_lineLength[0];
        float lo = m_suspensionCompression[0] <= m_suspensionCompression[1] ? m_suspensionCompression[0] : m_suspensionCompression[1];
        a = (lo - a) / (1.0f - a);
        float target = lines[0].start.z;
        if (a > 0.0f)
            target -= m_springLength[0] * a;
        m_aWheelSuspensionHeights[0] = (float)((target - m_aWheelSuspensionHeights[0]) * 0.75 + m_aWheelSuspensionHeights[0]);
        a = 1.0f - m_springLength[2] / m_lineLength[2];
        lo = m_suspensionCompression[2] <= m_suspensionCompression[3] ? m_suspensionCompression[2] : m_suspensionCompression[3];
        a = (lo - a) / (1.0f - a);
        target = lines[2].start.z;
        if (a > 0.0f)
            target -= m_springLength[2] * a;
        m_aWheelSuspensionHeights[1] = (float)((target - m_aWheelSuspensionHeights[1]) * 0.75 + m_aWheelSuspensionHeights[1]);
    }
    unsigned char status = m_typeStatus >> 3;
    if (status == 3 || status == 0 || status == 1 || status == 2) {
        bool rearState2 = m_wheelState[1] == 2;
        float speed = sqrtf(m_vecMoveSpeed.z * m_vecMoveSpeed.z + m_vecMoveSpeed.x * m_vecMoveSpeed.x +
                            m_vecMoveSpeed.y * m_vecMoveSpeed.y);
        for (int wheel = 0; wheel < 2; wheel++) {
            int line; // the wheel's suspension line used: the second when only the first is compressed
            if (wheel == 0)
                line = (m_previousCompression[0] >= 1.0f && m_previousCompression[1] < 1.0f) ? 1 : 0;
            else
                line = (m_previousCompression[3] >= 1.0f && m_previousCompression[2] < 1.0f) ? 2 : 3;
            int effects = (wheel == 0 && !rearState2) ? 4 : 0;
            CColModel* wheelCol = GetColModel();
            float side = (float)(wheelCol->m_vecMin.z * 0.800000011920929 * sin(m_leanAngle));
            CVector pos = m_wheelColPoints[line].point;
            pos.x = side * m_matrix->right.x + pos.x;
            pos.y = m_matrix->right.y * side + pos.y;
            pos.z = side * m_matrix->right.z + pos.z;
            if (m_bWheelBloody[wheel])
                effects++;
            if (m_bMoreSkidMarks[wheel])
                effects += 2;
            float leanSide = m_leanAngle <= 0.0f ? 1.0f : -1.0f;
            this->AddSingleWheelParticles(m_wheelState[wheel], m_wheelStatus[wheel], m_previousCompression[line], speed, &m_wheelColPoints[line], &pos, leanSide, wheel, m_wheelSurface[wheel], (char*)&m_bWheelBloody[wheel], effects);
        }
    }
    m_bLeanMatrixCalculated = 0;
    CalculateLeanMatrix();
    float fwdSpeed = (m_matrix->up.y * m_vecMoveSpeed.y + m_vecMoveSpeed.x * m_matrix->up.x + m_matrix->up.z * m_vecMoveSpeed.z) / g_94a574;
    if ((m_vehicleFlagBytes[0] & 0x10) && !(m_pHandling->m_nModelFlags & 0x1000) && fwdSpeed < 130.0f && !(m_vehicleFlagBytes[3] & 0x40))
        Func_718490();
    AddDamagedVehicleParticles();
    if (m_modelIndex == 0x20b && (m_vehicleLowerFlagBytes[1] & 0x80) && (m_vehicleFlagBytes[0] & 0x10) && !(m_physicalFlags & 0x20000000)) {
        // the siren: a red and a blue corona alternating every 0x100 ms, and a light mixing both
        CVector blueAt, redAt;
        blueAt.x = 0.28f;
        blueAt.y = 0.6f;
        blueAt.z = 0.3f;
        redAt.x = -0.28f;
        redAt.y = 0.6f;
        redAt.z = 0.3f;
        unsigned t = gTimeMs & 0x1ff;
        unsigned char red, blue = 0xff;
        unsigned char level = (unsigned char)(int)(gCurColours.m_fSpriteBrightness / 10.0 * 255.0);
        if (t < 0x100) {
            red = (unsigned char)t;
            blue -= red;
            // the corona ids are the bike's address plus 0x15 / 0x16, as in the original
            RegisterCorona((uintptr_t)this + 0x15, this, level, 0, 0, 0xff, &redAt, 0.4f, 40.0f, 0, 0, 0, 0, 0, 0.0f,
                           0, 1.5f, 0, 30.0f, 0, 1);
        } else {
            red = (unsigned char)-(int)t;
            blue -= red;
            RegisterCorona((uintptr_t)this + 0x16, this, 0, 0, level, 0xff, &blueAt, 0.4f, 40.0f, 0, 0, 0, 0, 0, 0.0f,
                           0, 1.5f, 0, 30.0f, 0, 1);
        }
        const CVector& p = *GetPosition();
        float lx = (float)(m_matrix->at.x * 0.5) + (p.x + m_matrix->up.x);
        float ly = (float)(m_matrix->at.y * 0.5) + (m_matrix->up.y + p.y);
        float lz = (float)(m_matrix->at.z * 0.5) + (m_matrix->up.z + p.z);
        CVector l = CVector(lx, ly, lz);
        CVector dir = CVector(0.0f, 0.0f, 0.0f);
        AddLight(0, l, dir, 10.0f, (float)(red * 0.0009765625), 0.0f, (float)(blue * 0.0009765625),
                 0, 1, 0);
    }
    DoVehicleLights(&GetLeanMatrix(), 4);
    UpdateBmxVehicleShadow(this, 1);

    CMatrix mat;
    mat.m_attached = 0; // the original's local starts detached (our CMatrix() leaves these unset)
    mat.m_ownsAttached = 0;
    CVehicleModelInfo* mi = (CVehicleModelInfo*)gModelInfos[m_modelIndex];
    // the wheels' spin: the front wheel rolls along the steered direction, the rear along the bike's
    CVector steerDir, steerLocal;
    steerLocal.x = -sin(m_steerAngle);
    steerLocal.y = cos(m_steerAngle);
    steerLocal.z = 0.0f;
    Multiply3x3_MV(&steerDir, m_matrix, &steerLocal);
    CVector rearDir = m_matrix->up;
    CVector at, wheelSpeed;
    if (m_contactTime[0] > 0.0f || m_contactTime[1] > 0.0f) {
        at.x = 0.0f;
        at.y = (float)((lines[1].start.y + lines[0].start.y) * 0.5);
        float lo = m_previousCompression[1] < m_previousCompression[0] || m_previousCompression[1] == m_previousCompression[0]
                       ? m_previousCompression[1]
                       : m_previousCompression[0];
        at.z = lines[0].start.z - m_springLength[0] * lo - (float)(mi->m_fWheelSizeFront * 0.5);
        wheelSpeed = *GetSpeedAtPoint(&wheelSpeed, at);
        float spin = ProcessWheelRotation(0, &steerDir, &wheelSpeed, (float)(mi->m_fWheelSizeFront * 0.5));
        m_wheelSpeed[0] = spin;
        m_wheelRotation[0] = spin * gTimeStep + m_wheelRotation[0];
    }
    if (m_contactTime[2] > 0.0f || m_contactTime[3] > 0.0f) {
        at.x = 0.0f;
        at.y = (float)((lines[3].start.y + lines[2].start.y) * 0.5);
        float lo = m_previousCompression[3] < m_previousCompression[2] || m_previousCompression[3] == m_previousCompression[2]
                       ? m_previousCompression[3]
                       : m_previousCompression[2];
        at.z = lines[2].start.z - m_springLength[2] * lo - (float)(mi->m_fWheelSizeFront * 0.5); // sic: the front size
        wheelSpeed = *GetSpeedAtPoint(&wheelSpeed, at);
        float spin = ProcessWheelRotation(m_wheelState[1], &rearDir, &wheelSpeed, (float)(mi->m_fWheelSizeRear * 0.5));
        m_wheelSpeed[1] = spin;
        m_wheelRotation[1] = spin * gTimeStep + m_wheelRotation[1];
    }

    CVector saved;
    if (m_aBikeNodes[2]) {
        // front forks: turned about the steering axis (the model's steer angle from vertical) by the bar angle
        mat.Attach(&m_aBikeNodes[2]->modelling, false);
        saved = mat.pos;
        RwMatrix rwSteer;
        CMatrix steer;
        steer.m_attached = &rwSteer;
        steer.m_ownsAttached = 0;
        steer.SetUnity();
        steer.UpdateRW();
        float c = (float)cos(mi->m_fBikeSteerAngle * PI / 180.0);
        float s = (float)sin(mi->m_fBikeSteerAngle * PI / 180.0);
        CVector axis;
        axis.x = 0.0f;
        axis.y = s;
        axis.z = -c;
        axis.Normalise();
        CQuaternion q;
        q.Set(&axis, -m_leanInput);
        q.Get(&rwSteer);
        steer.Func_5b1db0();
        mat.SetUnity();
        mat = mat * steer;
        mat.pos.x += saved.x;
        mat.pos.y += saved.y;
        mat.pos.z += saved.z;
        mat.UpdateRW();
        if (m_aBikeNodes[7]) {
            // handlebars: steered with the forks unless the bike is wrecked (status 4 / 5 are, sic, the steered ones)
            mat.Attach(&m_aBikeNodes[7]->modelling, false);
            saved = mat.pos;
            unsigned char st = m_typeStatus >> 3;
            if (st == 4 || st == 5) {
                mat.SetUnity();
                mat = mat * steer;
                mat.pos.x += saved.x;
                mat.pos.y += saved.y;
                mat.pos.z += saved.z;
            } else {
                mat.SetTranslate(mat.pos.x, mat.pos.y, mat.pos.z);
            }
            mat.UpdateRW();
        }
    }
    if (m_aBikeNodes[3]) {
        // rear forks (swing arm): pitched by the rear suspension
        float angle = (float)(asin((m_aWheelSuspensionHeights[1] - m_aWheelOrigHeights[1]) / m_fSwingArmLength) * -1.0);
        mat.Attach(&m_aBikeNodes[3]->modelling, false);
        saved = mat.pos;
        mat.SetRotateXYZ(angle, 0.0f, 0.0f);
        mat.pos.x += saved.x;
        mat.pos.y += saved.y;
        mat.pos.z += saved.z;
        mat.UpdateRW();
    }
    // front wheel: on the forks (the offsets along the steering axis), spinning; a burst tyre wobbles
    mat.Attach(&m_aBikeNodes[4]->modelling, false);
    saved = mat.pos;
    saved.z = m_aWheelSuspensionHeights[0] - m_fForkZOffset;
    saved.y = (float)((lines[1].start.y + lines[0].start.y) * 0.5) - m_fForkYOffset - (m_aWheelSuspensionHeights[0] - m_aWheelOrigHeights[0]) * m_fSteerAngleTan;
    if (m_wheelStatus[0] == 1)
        mat.SetRotateXYZ(m_wheelRotation[0], 0.0f, (float)(sin(m_wheelRotation[0]) * 0.05000000074505806));
    else
        mat.SetRotateX(m_wheelRotation[0]);
    mat.pos.x += saved.x;
    mat.pos.y += saved.y;
    mat.pos.z += saved.z;
    mat.UpdateRW();
    // mudguard: where the front wheel is, not turned
    mat.Attach(&m_aBikeNodes[6]->modelling, false);
    mat.pos = saved;
    mat.UpdateRW();
    // rear wheel: spinning; a burst tyre wobbles
    mat.Attach(&m_aBikeNodes[5]->modelling, false);
    saved = mat.pos;
    if (m_wheelStatus[1] == 1)
        mat.SetRotateXYZ(m_wheelRotation[1], 0.0f, (float)(sin(m_wheelRotation[1]) * 0.07000000029802322));
    else
        mat.SetRotateX(m_wheelRotation[1]);
    mat.pos.x += saved.x;
    mat.pos.y += saved.y;
    mat.pos.z += saved.z;
    mat.UpdateRW();
    if (m_aBikeNodes[1]) {
        // chassis: leaned, lowered by the lean
        mat.Attach(&m_aBikeNodes[1]->modelling, false);
        saved = mat.pos;
        float c = cos(m_leanAngle);
        saved.z = (float)(colModel->m_vecMin.z * 0.8999999761581421) * (1.0f - c);
        mat.SetRotateX((float)(fabs(m_leanAngle) * -0.05000000074505806));
        mat.RotateY(m_leanAngle);
        mat.pos.x += saved.x;
        mat.pos.y += saved.y;
        mat.pos.z += saved.z;
        mat.UpdateRW();
    }
}
