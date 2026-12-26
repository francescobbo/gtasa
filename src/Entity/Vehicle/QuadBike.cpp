// 0x702b60-0x703d96: CPlaceable family overrides
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "QuadBike.h"
#include "Bike.h"
#include "DataGlobals.h"
#include "DataGlobalsC.h"
#include "HandlingMgr.h"
#include "Pad.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "Pickups.h"
#include "rw_api.h"
#include "VehicleInput.h"
#include "VehicleModelInfo.h"


// Draft helpers for raw field access (offsets are the asm's, byte offsets from the object base).

// Globals read by 0x702bf0 / 0x702f70 / 0x703420. Names are addresses; types guessed from the asm
// (double where the asm does an 8-byte x87 load, float otherwise).
bool bDoQuadDamping = 1; // 0x94b4a8
CVector vecQuadResistance = CVector(0.995f, 0.995f, 1.0f); // 0x94b4c4 (0x702c12 copies the three dwords)

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_QuadBike = 0.0004f; // 0x94b4bc (this unit's copy of a header constant, 0.0004 (header and original name unknown))
// 0x89c7d0 target: ??__EgGameAccelerationConstX10_QuadBike@@YAXXZ
float gGameAccelerationConstX10_QuadBike = gGameAccelerationConst_QuadBike * 10.0; // 0xcb9198 (this unit's copy: base * 10)
float g_94b4ac = -0.4f; // 0x94b4ac (read from a writable global in the original, never written)

// 0x702b60
CQuadBike::~CQuadBike() {}

// 0x702bc0
void* CQuadBike::GetRideAnimData() { return &m_RideAnimData; }

// 0x702bd0
void CQuadBike::SetupSuspensionLines() {
    field_9a8 = 1.0f;
    CAutomobile::SetupSuspensionLines();
}

// 0x702be0
void CQuadBike::ResetSuspension() { CAutomobile::ResetSuspension(); }

static inline float QuadAbs(float x) { return fabs(x); }
static inline float QuadPow(float x, float y) { return pow(x, y); }
#define QUAD_MIN(a, b) ((a) < (b) ? (a) : (b))

// Same statements; the PC build keeps the two damping factors in
// memory). vecQuadResistance is the turn resistance vector.
// 0x702bf0
void CQuadBike::ProcessControl() {
    if ((m_typeStatus & 0xf8) == 0 && bDoQuadDamping) {
        float speedMultX = 0.5f;
        float speedMultY = 1.0f;
        CVector turnResistance = vecQuadResistance;
        CVector turnSpeed = Multiply3x3_VM(m_vecTurnSpeed, *m_matrix);

        // a ratio of 1 is a fully extended suspension line: that wheel is off the ground
        if (m_fWheelsSuspensionCompression[0] == 1.0f && m_fWheelsSuspensionCompression[2] == 1.0f) {
            speedMultX = 0.995f;
            if ((m_fWheelsSuspensionCompression[1] < 1.0f || m_fWheelsSuspensionCompression[3] < 1.0f) &&
                m_matrix->up.z > 0.0f) {
                turnResistance.x -= QUAD_MIN(0.07f, 0.25f * QuadAbs(m_BikeHandling->m_fWheelieAng - m_matrix->up.z));
            } else {
                turnResistance.x = 0.995f;
            }
        } else if (m_WheelCounts[1] == 1.0f && m_WheelCounts[3] == 1.0f) { // sic: the contact counters, not the ratios
            speedMultX = 0.995f;
            if (m_matrix->up.z < 0.0f) {
                turnResistance.x *=
                    QUAD_MIN(0.1f, 0.3f * QuadAbs(m_BikeHandling->m_fStoppieAng - m_matrix->up.z)) + 0.9f;
            }
        }

        turnResistance.x *= 1.0f / (1.0f + speedMultX * turnSpeed.x * turnSpeed.x);
        turnResistance.y *= 1.0f / (1.0f + speedMultY * turnSpeed.y * turnSpeed.y);

        turnResistance.x = QuadPow(turnResistance.x, gTimeStep);
        turnResistance.y = QuadPow(turnResistance.y, gTimeStep);

        float turnForceX = turnSpeed.x * turnResistance.x - turnSpeed.x;
        float turnForceY = turnSpeed.y * turnResistance.y - turnSpeed.y;

        turnResistance = -1.0f * GetMatrixRef().at * turnForceY * m_turnMass;
        CVector turnOffset = GetMatrixRef().right + Multiply3x3(GetMatrixRef(), m_vecCentreOfMass);
        ApplyTurnForce(turnResistance, turnOffset);

        turnResistance = GetMatrixRef().at * turnForceX * m_turnMass;
        turnOffset = GetMatrixRef().up + Multiply3x3(GetMatrixRef(), m_vecCentreOfMass);
        ApplyTurnForce(turnResistance, turnOffset);
    }

    CAutomobile::ProcessControl();
}

// 0x702f70
void CQuadBike::ProcessControlInputs(int control) {
    CAutomobile::ProcessControlInputs(control);
    unsigned char pad = (unsigned char)control;

    if (gUseMouse3rdPerson && CVehicle::m_bEnableMouseSteering) {
        if (MouseMovement(CPad::GetPad(pad)).x != 0.0f || MouseMovement(CPad::GetPad(pad)).y != 0.0f ||
            (QuadAbs(m_fRawSteerAngle) > 0.0f && CVehicle::m_nLastControlInput == 2 &&
             !CPad::GetPad(pad)->GetSteeringLeftRight() && !CPad::GetPad(pad)->GetSteeringUpDown())) {
            CVehicle::m_nLastControlInput = 2;
            if (!CPad::GetPad(pad)->NewState.m_bVehicleMouseLook)
                m_RideAnimData.leanFwd -= MouseMovement(CPad::GetPad(pad)).y * 0.0035f;
            if (QuadAbs(m_RideAnimData.leanFwd) < 0.35f || CPad::GetPad(pad)->NewState.m_bVehicleMouseLook)
                m_RideAnimData.leanFwd *= pow(0.98f, InputStep());
        } else if (CPad::GetPad(pad)->GetSteeringUpDown() || CVehicle::m_nLastControlInput != 2) {
            CVehicle::m_nLastControlInput = 0;
            m_RideAnimData.leanFwd += (-CPad::GetPad(pad)->GetSteeringUpDown() * (1.0f / 128.0f) - m_RideAnimData.leanFwd) * 0.2f * InputStep();
        }
    } else {
        m_RideAnimData.leanFwd += (-CPad::GetPad(pad)->GetSteeringUpDown() * (1.0f / 128.0f) - m_RideAnimData.leanFwd) * 0.2f * InputStep();
    }

    m_RideAnimData.leanFwd = INPUT_MIN(INPUT_MAX(m_RideAnimData.leanFwd, -1.0f), 1.0f);
    if (CPad::GetPad(pad)->DisablePlayerControls)
        m_RideAnimData.leanFwd = 0.0f;
}

// 0x7031c0
void CQuadBike::ProcessSuspension() { CAutomobile::ProcessSuspension(); }

// 0x7031d0
void CQuadBike::ProcessDrivingAnims(CPed* a0, unsigned char a1) {
    if (!(m_flags & 0x20000)) {
        ProcessRiderAnims(a0, this, &m_RideAnimData, m_BikeHandling, 0);
        return;
    }
}

// 0x703200
void CQuadBike::Fix() {
    CDamageManager* dmg = &m_damageManager;
    dmg->Reset();
    dmg->SetDoorStatus(2, 4);
    dmg->SetDoorStatus(3, 4);
    dmg->SetDoorStatus(4, 4);
    dmg->SetDoorStatus(5, 4);
    m_vehicleFlagBytes[2] &= 0xfe;
    RpClumpForAllAtomics((RpClump*)m_rwObject, SetAtomicRenderByFlags, (void*)2);
    dmg->SetWheelStatus(0, 0);
    dmg->SetWheelStatus(1, 0);
    dmg->SetWheelStatus(2, 0);
    dmg->SetWheelStatus(3, 0);
}

// 0x7032b0
void CQuadBike::SetupDamageAfterLoad() {
    if (m_aCarNodes[12]) { // front bumper
        CAutomobile::SetBumperDamage(5, 0);
    }
    if (m_aCarNodes[13]) { // rear bumper
        CAutomobile::SetDoorDamage(0, 0);
        return;
    }
}

// 0x7032e0
CQuadBike::CQuadBike(int model, int createdBy) : CAutomobile(model, createdBy, false) {
    CVehicleModelInfo* mi = (CVehicleModelInfo*)gModelInfos[model];
    m_RideAnimData.animGroup = 10;
    field_9b4 = field_9b0 = field_9ac = 0.0f;
    int idx = (unsigned char)mi->m_nHandlingId; // low byte of the handling id (+0x4a)
    m_BikeHandling = &gHandlingMgr.m_aBikeHandling[idx - 162]; // bike ids start at 162
    field_9a8 = 1.0f;
    m_nVehicleSubType = 2;
    CAutomobile::SetupSuspensionLines();
    m_QuadFlags &= 0xfe;
    m_steerAngle = 0.0f;
}

// 0x7033b0 target: ??_GCQuadBike@@UAEPAXI@Z

// Draft helpers for 0x703420 / 0x703b50 (thiscall callees are declared as free functions for now).

// 0x703420
// draft: x87 operand order is not reconstructed; the matrix/ped thiscalls are free-function stand-ins.
bool CQuadBike::ProcessAI(int* flags) {
    float& param_2 = *(float*)&flags; // the original reuses the argument slot as a float local
    if (this->m_typeStatus & 0xf8)
        return CAutomobile::ProcessAI(*(int**)&param_2); // the slot param_2 reuses still holds the flags pointer
    ((CEntity*)this)->GetColModel(); // the original's result is dead here (ret is never read)
    signed char cVar4 = this->m_autoPilot.m_vehicleRecordingId;
    this->m_autoPilot.m_nCarCtrlFlags &= 0xfc;
    if (cVar4 < 0 || gUseCarAI[cVar4] != 0) {
        CVector* com = &this->m_pHandling->m_vecCentreOfMass;
        this->m_vecCentreOfMass.x = com->x;
        this->m_vecCentreOfMass.y = com->y;
        this->m_vecCentreOfMass.z = com->z;
        CPed* ped = this->m_driver;
        if (ped && ped->IsPlayer()) {
            ((CEntity*)this)->PruneReferences();
            if (ped->m_intelligence->m_TaskMgr.FindActiveTaskByType(0x329) == 0 && ped->m_intelligence->m_TaskMgr.FindActiveTaskByType(0x337) == 0 && ped->m_intelligence->m_TaskMgr.FindActiveTaskByType(0x339) == 0 &&
                ped->m_pedState != 0x3f) {
                CPad* local = 0;
                if (ped && ped->IsPlayer()) {
                    ProcessControlInputs((unsigned char)ped->m_pedType);
                    local = ped->GetPad();
                }
                CMatrixLink* frame = this->m_matrix;
                param_2 = 0.0f;
                float dot = DotProduct(m_vecTurnSpeed, frame->right);
                tBikeHandlingData* drv = this->m_BikeHandling; // +0x988 block (f262)
                if (0.0f <= this->m_RideAnimData.leanFwd || drv->m_fLeanBakCOM <= dot) {
                    if (0.0f < this->m_RideAnimData.leanFwd && -drv->m_fLeanFwdCOM < dot) {
                        if (this->m_nNumContactWheels == 0)
                            param_2 = this->m_turnMass * this->m_RideAnimData.leanFwd * 0.001500000013038516;
                        else if (0.0f < this->m_brakePedal) {
                            double t = m_vecMoveSpeed.Magnitude();
                            t = (t <= 0.1f) ? m_vecMoveSpeed.Magnitude() : (double)0.1f;
                            param_2 = this->m_turnMass * this->m_RideAnimData.leanFwd * drv->m_fLeanFwdForce * (float)t;
                        }
                        float fVar3 = -param_2 * gTimeStep;
                        CVector force = CVector(fVar3 * frame->at.x, frame->at.y * fVar3,
                                         fVar3 * frame->at.z);
                        CVector point = CVector(frame->up.x + this->m_vecCentreOfMass.x,
                                         this->m_vecCentreOfMass.y + frame->up.y,
                                         this->m_vecCentreOfMass.z + frame->up.z);
                        ApplyTurnForce(force, point);
                    }
                } else {
                    if (this->m_nNumContactWheels == 0)
                        param_2 = this->m_turnMass * this->m_RideAnimData.leanFwd * 0.001500000013038516;
                    else if (this->m_brakePedal == 0.0f && (this->m_vehicleFlagBytes[0] & 0x20) == 0) {
                        double t = m_vecMoveSpeed.Magnitude();
                        t = (t <= 0.1f) ? m_vecMoveSpeed.Magnitude() : (double)0.1f;
                        param_2 = this->m_turnMass * this->m_RideAnimData.leanFwd * drv->m_fLeanBakForce * (float)t;
                    }
                    float fVar3 = -param_2 * gTimeStep;
                    CVector force = CVector(fVar3 * frame->at.x, frame->at.y * fVar3,
                                     fVar3 * frame->at.z);
                    CVector point = CVector(frame->up.x + this->m_vecCentreOfMass.x,
                                     this->m_vecCentreOfMass.y + frame->up.y,
                                     this->m_vecCentreOfMass.z + frame->up.z);
                    ApplyTurnForce(force, point);
                }
                if (this->m_fWheelsSuspensionCompression[0] == 1.0f && this->m_fWheelsSuspensionCompression[1] == 1.0f &&
                    this->m_fWheelsSuspensionCompression[2] == 1.0f && this->m_fWheelsSuspensionCompression[3] == 1.0f && local != 0) {
                    param_2 = (float)local->GetSteeringLeftRight() * 0.0078125;
                    if (gUseMouse3rdPerson != 0 && QuadAbs(param_2) < 0.05f) {
                        param_2 = gMouseCur.x * 0.009999999776482582;
                        if (param_2 < -1.5)
                            param_2 = -1.5f;
                    }
                    if (1.5 < param_2)
                        param_2 = 1.5f;
                }
                // Lateral pass: the probe vector is frame+0x10 (flag 0x20 clear) or frame+0x20 (flag set).
                int probe = (this->m_vehicleFlagBytes[0] & 0x20) ? 0x20 : 0x10;
                if ((this->m_vehicleFlagBytes[0] & 0x20) == 0 && local->GetAccelerate() != 0) {
                    // steering-lock branch: no lateral force
                } else {
                    float dot2 = DotProduct(m_vecTurnSpeed, probe == 0x20 ? frame->at : frame->up);
                    if ((dot2 < 0.029999999329447746 && param_2 < 0.0f) || (-0.029999999329447746 < dot2 && 0.0f < param_2)) {
                        float fVar3 = param_2 * gTimeStep * 0.001500000013038516 * this->m_turnMass;
                        CVector force = CVector(fVar3 * frame->right.x, frame->right.y * fVar3,
                                         fVar3 * frame->right.z);
                        CVector point = CVector(this->m_vecCentreOfMass.x + (probe == 0x20 ? frame->at : frame->up).x,
                                         this->m_vecCentreOfMass.y + (probe == 0x20 ? frame->at : frame->up).y,
                                         this->m_vecCentreOfMass.z + (probe == 0x20 ? frame->at : frame->up).z);
                        ApplyTurnForce(force, point);
                    }
                }
                double k = pow((double)drv->m_fDesLean, (double)gTimeStep);
                this->m_RideAnimData.leanAngle = (float)k * this->m_RideAnimData.leanAngle -
                                         ((drv->m_fFullAnimLean * this->m_steerAngle) /
                                          ((this->m_pHandling->m_fSteeringLock * 3.1415927410125732) / 180.0)) *
                                             (1.0f - (float)k);
                DoDriveByShootings();
                if (gCheatActive[34] != 0) {
                    this->DoHoverSuspensionRatios(); // vtable slot 0x114 / 4 (CAutomobile::DoHoverSuspensionRatios, 0x6d2340)
                    return false; // al is 0 here (the original returns ret with its low byte cleared)
                }
            }
        } else {
            this->m_vehicleFlagBytes[0] |= 0x20;
            this->m_brakePedal = 1.0f;
            this->m_gasPedal = 0.0f;
        }
    }
    return false; // al is 0 here (the original returns ret with its low byte cleared)
}

// 0x703b50
// The three frame blocks (m_aCarNodes[15], [14], [17]) share one shape: Attach the frame's modelling
// matrix (temporary at ebp-0x74), turn it by an angle (SetRotateY or SetRotateZ clears the translation),
// put the saved translation back, UpdateRW. The x87 atan2 arguments are not reproduced: as in
// Trailer.cpp / CarCtrl.cpp the call stands for the original's x87 operands.
void CQuadBike::PreRender() {
    CAutomobile::PreRender();
    CBaseModelInfo* mi = gModelInfos[this->m_modelIndex];
    CVector wheel;
    ((CVehicleModelInfo*)mi)->GetWheelPosn(1, &wheel, false);
    UpdateComponentTilt(this->m_aCarNodes[16], this->m_wheelPosition[1], this->m_wheelPosition[3], wheel, false);
    ((CVehicleModelInfo*)mi)->GetWheelPosn(0, &wheel, false);
    CMatrix mat; // ebp-0x74; the inline ctor makes no call, the dtor is the last call of the function
    if (this->m_aCarNodes[15] != 0) {
        // h = m_wheelPosition[0] - wheel.z; ang = atan2(h, |wheel.x|) (x87 operands)
        mat.Attach(&this->m_aCarNodes[15]->modelling, false);
        CVector saved = mat.pos;
        float ang = atan2f(this->m_wheelPosition[0] - wheel.z, fabsf(wheel.x));
        mat.SetRotateY(ang);
        mat.pos.x += saved.x;
        mat.pos.y += saved.y;
        mat.pos.z += saved.z;
        mat.UpdateRW();
    }
    if (this->m_aCarNodes[14] != 0) {
        // h = m_wheelPosition[2] - wheel.z; the angle is negated before SetRotateY (fchs)
        mat.Attach(&this->m_aCarNodes[14]->modelling, false);
        CVector saved = mat.pos;
        float ang = atan2f(this->m_wheelPosition[2] - wheel.z, fabsf(wheel.x));
        mat.SetRotateY(-ang);
        mat.pos.x += saved.x;
        mat.pos.y += saved.y;
        mat.pos.z += saved.z;
        mat.UpdateRW();
    }
    if (this->m_aCarNodes[17] != 0) {
        mat.Attach(&this->m_aCarNodes[17]->modelling, false);
        float heading = this->m_RideAnimData.animLeanLeft * g_94b4ac;
        CVector saved = mat.pos;
        mat.SetRotateZ(heading);
        mat.pos.x += saved.x;
        mat.pos.y += saved.y;
        mat.pos.z += saved.z;
        mat.UpdateRW();
    }
}
