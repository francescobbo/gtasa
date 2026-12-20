// Boundary: CBmx (include/Bmx.h), 0x6ee540-0x6f0f6c: the CBmx methods (12 annotated, class from RTTI), address run. The one-function fragment 0x6f0fa0 at the end was split off to RenderWare/RwObjectCallback.cpp (objmap puts 0x6f0fa0 at the start of CVehicle).
#include "Common.h"
#include "Maths.h"
#include "Bmx.h"
#include "RideAnimData.h"
#include "PlayerPed.h"
#include "Transmission.h"
#include "Quaternion.h"
#include "Ped.h"
#include "Pad.h"
#include "AnimBlendAssoc.h"
#include "AnimBlock.h"
#include "AnimBlendHierarchy.h"
#include "tasks/TaskPlaceholders.h"
#include <math.h>
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "ColData.h"
#include "ColLine.h"
#include "rw_min.h"
#include "rw_api.h"
#include "DataGlobals.h"
#include "PathSteering.h"
#include "Shadows.h"
#include "SimpleBikeAI.h"
#include "Stats.h"
#include "VehicleMissionInputs.h"
#ifdef GTA_PORT
#include "Timer.h" // PortK()
#endif


CVector GetBikeFramePosition(RwFrame* frame, RwFrame* root);
class CAnimBlendAssociation;
float gBmxHopPhase_94a5e0 = 1.5707964f; // 0x94a5e0
float gBmxHop_94a5e4 = 0.3f; // 0x94a5e4
float gBmxLean_94a5e8 = 0.07f; // 0x94a5e8
float gBmxHop510_94a5ec = 0.087f; // 0x94a5ec
float gBmxLean510_94a5f0 = 0.02f; // 0x94a5f0
float gBmxLeanPhase_ca889c; // 0xca889c
// the player's pad (0x6260e0); its stick / button readers (Pad.cpp)
char gBmxSuspensionRenderMode_ca88a4; // 0xca88a4

// 0x6ee6d0
CBmx::~CBmx() {
    GetVehicleAudio().Terminate();
}

// 0x6ef2d0 target: ??_GCBmx@@UAEPAXI@Z

// 0x6ee6b0
bool CBmx::SetUpWheelColModel(CColModel* colModel) { return false; }

// 0x6ee6c0
bool CBmx::BurstTyre(unsigned char a0, bool a1) { return false; }

// 0x6ef2b0
float CBmx::FindWheelWidth(int a0) { return 0.07f; }

// 0x6ef2c0
void CBmx::BlowUpCar(CEntity* damager, bool noEffect) {}

// 0x6ef240
void CBmx::GetFrameOffset(float* a0, float* a1) {
    float dx = this->m_aWheelSuspensionHeights[0] - this->m_aWheelOrigHeights[0];
    float dy = this->m_aWheelSuspensionHeights[1] - this->m_aWheelOrigHeights[1];
    *a0 = dy * this->m_fMidWheelFracY + dx * (1.0f - this->m_fMidWheelFracY);
    // the CRT two-argument x87 helper (0x8547ea, _CIatan2 thunk): atan2(dx - dy, wheelbase)
    float diff = dx - dy;
    float angle = (float)atan2((double)diff, (double)this->m_fMidWheelDistY);
    *a1 = angle;
}

// 0x6ee540
CBmx::CBmx(int model, unsigned char createdBy) : CBike(model, createdBy) {
    CVehicleModelInfo* modelInfo = (CVehicleModelInfo*)gModelInfos[model];

    m_nVehicleSubType = 10;

    m_rideAnimGroup = gAnimBlocks[modelInfo->GetAnimFileIndex()].groupId;
    if (m_rideAnimGroup < 7 || m_rideAnimGroup > 9)
        m_rideAnimGroup = 7;

    m_fControlJump = 0.0f;
    m_fControlPedaling = 0.0f;
    m_fSprintLeanAngle = 0.0f;
    m_fCrankAngle = 0.0f;
    m_fPedalAngleL = 0.0f;
    m_fPedalAngleR = 0.0f;

    m_nFixLeftHand = 0;
    m_nFixRightHand = 0;

    m_bIsFreewheeling = false;

    CVector posnF, posnR;
    RwFrame* frame;
    RwFrame* parentFrame;
    RwMatrix tempNodeMatrix;

    frame = m_aBikeNodes[4];
    tempNodeMatrix = frame->modelling;
    parentFrame = (RwFrame*)frame->object[1];
    while (parentFrame) {
        RwMatrixTransform(&tempNodeMatrix, &parentFrame->modelling, rwCOMBINEPOSTCONCAT);
        parentFrame = (RwFrame*)parentFrame->object[1];
        if (parentFrame == frame)
            parentFrame = NULL;
    }
    posnF = *(CVector*)&tempNodeMatrix.pos;

    frame = m_aBikeNodes[5];
    tempNodeMatrix = frame->modelling;
    parentFrame = (RwFrame*)frame->object[1];
    while (parentFrame) {
        RwMatrixTransform(&tempNodeMatrix, &parentFrame->modelling, rwCOMBINEPOSTCONCAT);
        parentFrame = (RwFrame*)parentFrame->object[1];
        if (parentFrame == frame)
            parentFrame = NULL;
    }
    posnR = *(CVector*)&tempNodeMatrix.pos;

    m_fMidWheelDistY = posnF.y - posnR.y;
    m_fMidWheelFracY = posnF.y / m_fMidWheelDistY;
}

static __forceinline float BmxAnimationSine_6ee(CAnimBlendAssociation* animation, float phase) {
    float time = animation->currentTime;
    float duration = animation->hier->totalTime;
    return sinf((time * TWO_PI / duration + phase));
}

// 0x6ee730
void CBmx::ProcessControl() {
    CBike::ProcessControl();

    if (GetWasPostponed())
        return;

    if (m_status == 0 && m_driver) {
        CAnimBlendAssociation* pAnimSprint = GetAssociation(m_driver->m_rwObject, 0xd0);
        if (pAnimSprint && pAnimSprint->blendAmount > 0.01f) {
            float fSprintMult = gBmxHop_94a5e4;
            if (m_modelIndex == 510)
                fSprintMult = gBmxHop510_94a5ec;
            m_fSprintLeanAngle = pAnimSprint->blendAmount * fSprintMult *
                                 BmxAnimationSine_6ee(pAnimSprint, gBmxHopPhase_94a5e0);
        } else {
            float fPedalLeanMult = gBmxLean_94a5e8;
            if (m_modelIndex == 510)
                fPedalLeanMult = gBmxLean510_94a5f0;
            pAnimSprint = GetAssociation(m_driver->m_rwObject, 0xcf);
            if (pAnimSprint && pAnimSprint->blendAmount > 0.01f)
                m_leanAngle += fPedalLeanMult * pAnimSprint->blendAmount *
                               BmxAnimationSine_6ee(pAnimSprint, gBmxLeanPhase_ca889c);
#ifdef GTA_PORT
            // Port: the sprint lean relaxed by a fixed factor per frame (docs/fps V27): the factor of a 30 fps frame.
            m_fSprintLeanAngle *= PortK() == 1.0f ? 0.95f : powf(0.95f, PortK());
#else
            m_fSprintLeanAngle *= 0.95f;
#endif
        }
    }
}

static bool BmxAnimNeedsBlendIn_6ee(CAnimBlendAssociation* anim) {
    return !anim || (!(1.0f <= anim->blendAmount) && !(0.0f < anim->blendDelta));
}

static float BmxAnimPhase_6ee(CAnimBlendAssociation* anim) {
    return (0.0f - anim->currentTime * TWO_PI / anim->hier->totalTime);
}

// the rider's pedalling (0xcf), sprint (0xd0), lean / jump (0xc4 / 0xc5 / 0xc7) and get-off
// (0xca..0xcc) anims drive the pedal crank angle (+0x820, the pedals +0x824 / +0x828)
// 0x6ee880
void CBmx::ProcessDrivingAnims(CPed* a0, unsigned char a1) {
    CPed* ped = a0;
    if ((m_flags & 0x20000) && (!ped || !ped->IsPlayer()))
        return;
    float& crank = this->m_fCrankAngle;
    this->m_nFixLeftHand = 1;
    this->m_nFixRightHand = 1;
    CAnimBlendAssociation* standing = GetAssociation(ped->m_rwObject, 0xce);
    if (standing) {
        crank = ((1.0f - standing->blendAmount) * crank + standing->blendAmount * HALF_PI);
    } else {
        if (ped->m_playerData)
            ped->SetMoveState(0);
        CVector& speed = this->m_vecMoveSpeed;
        float forward = speed.y * m_matrix->up.y + m_matrix->up.x * speed.x + speed.z * m_matrix->up.z;
        CAnimBlendAssociation* pedal = GetAssociation(ped->m_rwObject, 0xcf);
        CAnimBlendAssociation* sprint = GetAssociation(ped->m_rwObject, 0xd0);
        CAnimBlendAssociation* animC4 = GetAssociation(ped->m_rwObject, 0xc4);
        CAnimBlendAssociation* animC5 = GetAssociation(ped->m_rwObject, 0xc5);
        CAnimBlendAssociation* animC7 = GetAssociation(ped->m_rwObject, 0xc7);
        CAnimBlendAssociation* getOff = GetAssociation(ped->m_rwObject, 0xca);
        if (!getOff) {
            getOff = GetAssociation(ped->m_rwObject, 0xcb);
            if (!getOff)
                getOff = GetAssociation(ped->m_rwObject, 0xcc);
        }
        float& sprintLevel = this->m_fControlPedaling;
        float leanLimit = 5.0f < sprintLevel ? 0.7f : 0.4f;
        if (leanLimit > fabsf(this->m_leanAngle) && this->m_leanFwd < leanLimit &&
            forward > 0.01f && !getOff) {
            float rate, rateLimit;
            if (m_modelIndex == 510) {
                unsigned char gear = this->m_currentGear;
                if (gear < 1)
                    rate = 0.0f;
                else
                    rate = (float)(forward * 5.0 /
                                   (gear * this->m_pHandling->m_transmissionData.m_MaxFlatVelocity - 0.25));
                rateLimit = 2.0f;
            } else {
                rate = (float)(forward * 3.0);
                rateLimit = 2.5f;
            }
            bool blendedIn = false;
            if (5.0f < sprintLevel && rateLimit > rate) {
                if (BmxAnimNeedsBlendIn_6ee(sprint)) {
                    sprint = CAnimManager::BlendAnimation(ped->m_rwObject, this->m_rideAnimGroup, 0xd0, 4.0f);
                    blendedIn = true;
                }
                sprint->flags |= 1;
                if (pedal) {
                    pedal->flags |= 1;
                    pedal->speed = rate;
                } else {
                    sprint->speed = rate;
                    pedal = sprint;
                }
            } else if (this->m_gasPedal != 0.0f || 0.0f < sprintLevel || (m_typeStatus & 0xf8) == 0x10) {
                if (BmxAnimNeedsBlendIn_6ee(pedal)) {
                    pedal = CAnimManager::BlendAnimation(ped->m_rwObject, this->m_rideAnimGroup, 0xcf, 4.0f);
                    pedal->speed = rate;
                    pedal->flags |= 1;
                    blendedIn = true;
                } else {
                    pedal->flags |= 1;
                    pedal->speed = rate;
                }
            } else {
                if (BmxAnimNeedsBlendIn_6ee(pedal)) {
                    pedal = CAnimManager::BlendAnimation(ped->m_rwObject, this->m_rideAnimGroup, 0xcf, 4.0f);
                    blendedIn = true;
                }
                pedal->flags &= 0xfffe;
                if (!(this->m_vehicleFlagBytes[0] & 0x20)) {
                    float* contact = &this->m_previousCompression[0];
                    if (contact[0] < 1.0f || contact[1] < 1.0f || contact[2] < 1.0f || contact[3] < 1.0f)
                        this->m_bIsFreewheeling = 1;
                }
            }
            if (pedal) {
                float start = -1000.0f;
                if (blendedIn) {
                    if (animC4 && 0.5f < animC4->blendAmount)
                        start = 3.1415927f;
                    else if (animC5 && 0.5f < animC5->blendAmount)
                        start = 0.0f;
                    else if (animC7 && 0.5f < animC7->blendAmount)
                        start = 1.5707964f;
                }
                if (start > -1000.0) {
                    float phase = ((0.0f - start) / TWO_PI);
                    if (phase < 0.0f)
                        phase = (float)(phase + 1.0);
                    pedal->SetCurrentTime(phase * pedal->hier->totalTime);
                    crank = phase;
                } else
                    crank = BmxAnimPhase_6ee(pedal);
            } else
                crank = pow(0.97f, gTimeStep) * crank;
            if (fabsf(this->m_animLeanLeft) > (double)0.05f || fabsf(this->m_animLeanFwd) > (double)0.05f) {
#ifdef GTA_PORT
                // Port: the ride lean poses relaxed by a fixed factor per frame (docs/fps V27): the factor of a 30 fps
                // frame.
                const double leanDecay = PortK() == 1.0f ? 0.949999988079071 : pow(0.95, (double)PortK());
                this->m_animLeanLeft = (float)(this->m_animLeanLeft * leanDecay);
                this->m_animLeanFwd = (float)(leanDecay * this->m_animLeanFwd);
#else
                this->m_animLeanLeft = (float)(this->m_animLeanLeft * 0.949999988079071);
                this->m_animLeanFwd = (float)(0.949999988079071 * this->m_animLeanFwd);
#endif
            }
        } else {
            bool fading = false;
            if (pedal && 0.0f <= pedal->blendDelta && 0.0f < pedal->blendAmount)
                fading = true;
            else if (sprint && 0.0f <= sprint->blendDelta && 0.0f < sprint->blendAmount)
                fading = true;
            if (fading) {
                if (pedal) {
                    pedal->blendDelta = -8.0f;
                    pedal->flags &= 0xfffe;
                }
                if (sprint) {
                    sprint->blendDelta = -8.0f;
                    sprint->flags &= 0xfffe;
                }
#ifdef GTA_PORT
                // Port: the ride lean poses relaxed by a fixed factor per frame (docs/fps V27): the factor of a 30 fps
                // frame.
                const double leanDecay = PortK() == 1.0f ? 0.949999988079071 : pow(0.95, (double)PortK());
                this->m_animLeanLeft = (float)(this->m_animLeanLeft * leanDecay);
                this->m_animLeanFwd = (float)(leanDecay * this->m_animLeanFwd);
#else
                this->m_animLeanLeft = (float)(this->m_animLeanLeft * 0.949999988079071);
                this->m_animLeanFwd = (float)(0.949999988079071 * this->m_animLeanFwd);
#endif
            } else
                ProcessRiderAnims(ped, this, (CRideAnimData*)&this->m_rideAnimGroup, this->m_BikeHandling, 0);
            CAnimBlendAssociation* driving = pedal ? pedal : sprint;
            crank = driving ? BmxAnimPhase_6ee(driving) : 0.0f;
            if (animC4 && animC4->blendAmount > (double)0.1f) {
                this->m_bIsFreewheeling = 1;
                crank = ((1.0f - animC4->blendAmount) * crank + animC4->blendAmount * PI);
            } else if (animC5 && animC5->blendAmount > (double)0.1f) {
                this->m_bIsFreewheeling = 1;
                crank = (float)((1.0f - animC5->blendAmount) * crank + animC5->blendAmount * 0.0);
            } else if (animC7 && animC7->blendAmount > (double)0.1f)
                crank = ((1.0f - animC7->blendAmount) * crank + animC7->blendAmount * HALF_PI);
            else
                crank = pow(0.97f, gTimeStep) * crank;
            if (getOff) {
                this->m_nFixRightHand = 0;
                this->m_bIsFreewheeling = 1;
            }
        }
        if (ped->IsPlayer()) {
            unsigned char& bikeFlags = this->m_bikeFlags;
            bikeFlags &= 0x7f;
            float* wheelTouch = &this->m_contactTime[0];
            float upZ = m_matrix->up.z;
            tBikeHandlingData* bikeHandling = this->m_BikeHandling;
            if (!(0.0f < wheelTouch[0]) && !(0.0f < wheelTouch[1]) && 0.0f < upZ &&
                (0.0f < wheelTouch[2] || 0.0f < wheelTouch[3])) {
                if (bikeHandling->m_fWheelieAng * 0.5 > (bikeHandling->m_fWheelieAng - upZ))
                    bikeFlags |= 0x80;
            } else if (!(0.0f < wheelTouch[2]) && !(0.0f < wheelTouch[3]) && upZ < 0.0f &&
                       (0.0f < wheelTouch[0] || 0.0f < wheelTouch[1])) {
                if (bikeHandling->m_fStoppieAng * 0.6000000238418579 < (bikeHandling->m_fStoppieAng - upZ))
                    bikeFlags |= 0x80;
            }
        }
    }
    this->m_fPedalAngleL = -crank;
    this->m_fPedalAngleR = -crank;
}

// the bunny hop anim's (0xce) finish callback (set in 0x6ef340): with both wheels down, the bike
// is pushed along its up axis by the charge (+0x814) and turned about it
// 0x6ef0e0
void BmxHopFinished_6ef(CAnimBlendAssociation* anim, void* data) {
    CBmx* bmx = (CBmx*)data;
    if (!(0.0f < bmx->m_contactTime[0]) && !(0.0f < bmx->m_contactTime[1]))
        return;
    if (!(0.0f < bmx->m_contactTime[2]) && !(0.0f < bmx->m_contactTime[3]))
        return;
    float charge = (float)(bmx->m_fControlJump / 25.0);
    float hop = (1.0f < charge ? 1.0f : charge) + 1.0f;
    if (!(bmx->m_typeStatus & 0xf8))
        hop *= GetStatModifier(6);
    if (gCheatActive[49])
        hop = (float)(hop * 5.0);
    float force = (float)(hop * 0.05999999865889549 * bmx->m_mass);
    CVector& at = bmx->m_matrix->at;
    CVector push = CVector(force * at.x, force * at.y, force * at.z);
    bmx->ApplyMoveForce(push);
    float turn = (float)(hop * 0.009999999776482582 * bmx->m_turnMass);
    CVector point = bmx->m_matrix->up;
    CVector spin = CVector(turn * bmx->m_matrix->at.x, turn * bmx->m_matrix->at.y, turn * bmx->m_matrix->at.z);
    bmx->ApplyTurnForce(spin, point);
}

// the player's bunny hop: holding the button (pad +0x8) charges +0x814 (to 25) through the 0xce anim,
// releasing it plays the rest at 1.5 with the push callback
// 0x6ef340
void CBmx::Func_6ef340() {
    CPed* driver = this->m_driver;
    float& charge = this->m_fControlJump;
    CAnimBlendAssociation* hop = 0;
    if (driver)
        hop = GetAssociation(driver->m_rwObject, 0xce);
    if ((m_typeStatus & 0xf8) || !this->m_driver || !this->m_driver->IsPlayer()) {
        if (hop) {
            hop->flags |= 5;
            hop->blendDelta = -8.0f;
        }
        return;
    }
    CPad* pad = ((CPlayerPed*)this->m_driver)->GetPad();
    if (pad->NewState.LeftShoulder1 && !pad->OldState.LeftShoulder1 && !pad->DisablePlayerControls && charge == 0.0f) {
        charge += gTimeStep;
        hop = CAnimManager::BlendAnimation(this->m_driver->m_rwObject, this->m_rideAnimGroup, 0xce, 8.0f);
        hop->SetCurrentTime(0.0f);
        hop->flags &= 0xfffe;
    }
    bool fade = true;
    if (0.0f < charge) {
        if (!pad->DisablePlayerControls) {
            if (!hop) {
                charge = 0.0f;
                return;
            }
            fade = false;
            if (pad->NewState.LeftShoulder1) {
                if (!(hop->flags & 1)) {
                    charge = (charge + gTimeStep);
                    if (25.0 < charge)
                        charge = 25.0f;
                    hop->SetCurrentTime((float)(charge * 0.20000000298023224 / 25.0));
                }
            } else if (!(hop->flags & 1)) {
                if (hop->currentTime < 0.20000000298023224) {
                    float left = (float)((0.20000000298023224 - hop->currentTime) / 0.20000000298023224);
                    hop->SetCurrentTime((float)(0.20000000298023224 +
                                                (float)((hop->hier->totalTime - 0.20000000298023224) * left)));
                }
                hop->flags |= 1;
                hop->speed = 1.5f;
                hop->SetFinishCallback((AnimCallback)BmxHopFinished_6ef, (CTaskSimple*)this);
            }
        } else
            charge = 0.0f;
    }
    if (fade) {
        if (!hop)
            return;
        hop->flags |= 5;
        hop->blendDelta = -8.0f;
    }
    if (0.5f < hop->blendAmount) {
        this->m_gasPedal = 0.0f;
        ((CPed*)FindPlayerPed(-1))->m_playerData->m_fMoveSpeed = 0.0f;
        if (!(this->m_vehicleFlagBytes[0] & 0x20)) {
            float* suspension = &this->m_suspensionCompression[0];
            if (suspension[0] < 1.0f || suspension[1] < 1.0f || suspension[2] < 1.0f || suspension[3] < 1.0f)
                this->m_bIsFreewheeling = 1;
        }
    }
}

// 0x6ef610
void CBmx::PreRender() {
    CVehicle::PreRender();
    CColModel* colModel = GetColModel();
    CColData* colData = colModel->m_pColData;
    float* suspension = &this->m_suspensionCompression[0];
    float* contact = &this->m_previousCompression[0];
    float* wheelAngle = &this->m_wheelRotation[0];
    float* wheelTurn = &this->m_wheelSpeed[0];
    float* wheelHeight = &this->m_aWheelSuspensionHeights[0];
    float* restHeight = &this->m_aWheelOrigHeights[0];
    float* springLength = &this->m_springLength[0];
    float* lineLength = &this->m_lineLength[0];

    if (this->m_vehicleFlagBytes[3] & 1) {
        DoBurstAndSoftGroundRatios();
        CColLine* lines = colData->m_pLines;
        for (int wheel = 0; wheel < 2; ++wheel) {
            int i = wheel * 2;
            float start = (float)(1.0 - springLength[i] / lineLength[i]);
            float compressed = suspension[i] <= suspension[i + 1] ? suspension[i] : suspension[i + 1];
            float fraction = (float)((compressed - start) / (1.0 - start));
            float height = lines[i].start.z;
            if (fraction > 0.0f)
                height -= springLength[i] * fraction;
#ifdef GTA_PORT
            // Port: the visual wheel heights followed the suspension by a fixed blend per frame (docs/fps V26): the
            // blend of a 30 fps frame.
            wheelHeight[wheel] = (float)(wheelHeight[wheel] + (height - wheelHeight[wheel]) *
                                                                  (PortK() == 1.0f ? 0.75 : 1.0 - pow(0.25, (double)PortK())));
#else
            wheelHeight[wheel] = (float)(wheelHeight[wheel] + (height - wheelHeight[wheel]) * 0.75);
#endif
        }
    }

    unsigned status = m_typeStatus >> 3;
    float lean = this->m_leanAngle;
    if (status <= 3) {
        CVector& velocity = this->m_vecMoveSpeed;
        float speed = sqrtf(velocity.MagnitudeSqr());
        for (int wheel = 0; wheel < 2; ++wheel) {
            int ray = wheel == 0 ? 0 : 3;
            int alternate = wheel == 0 ? 1 : 2;
            if (!(contact[ray] >= 1.0f) && contact[alternate] < 1.0f)
                ray = alternate;
            int effects = wheel == 0 || this->m_wheelState[1] == 3 ? 4 : 0;
            char* flags = (char*)&m_bWheelBloody[wheel];
            if (*flags)
                effects += 1;
            if (flags[2])
                effects += 2;
            CColPoint* point = &m_wheelColPoints[ray];
            float offset = (float)(GetColModel()->m_vecMin.z * (double)0.8f * sinf(lean));
            CVector position = *(CVector*)point + offset * m_matrix->right;
            this->AddSingleWheelParticles(m_wheelState[wheel], m_wheelStatus[wheel],
                                  contact[ray], speed, ((void*)point), &position, lean > 0.0f ? -1.0f : 1.0f,
                                  wheel, m_wheelSurface[wheel], flags, effects);
        }
    }

    this->m_bLeanMatrixCalculated = 0;
    ((CBike*)this)->CalculateLeanMatrix();
    UpdateBmxVehicleShadow(this, 1);

    CColLine* lines = colData->m_pLines;
    CVehicleModelInfo* model = (CVehicleModelInfo*)gModelInfos[m_modelIndex];
    float steering = this->m_steerAngle;
    CVector steer = CVector(-sinf(steering), cosf(steering), 0.0f);
    CVector frontDirection;
    Multiply3x3_MV(&frontDirection, m_matrix, &steer);
    CVector rearDirection = m_matrix->up;
    for (int wheel = 0; wheel < 2; ++wheel) {
        int i = wheel * 2;
        if (!(m_contactTime[i] > 0.0f || m_contactTime[i + 1] > 0.0f))
            continue;
        float fraction = contact[i + 1] <= contact[i] ? contact[i + 1] : contact[i];
        float radius = (float)(model->m_fWheelSize[wheel] * 0.5);
        CVector point = CVector(0.0f, (float)((lines[i + 1].start.y + lines[i].start.y) * 0.5),
                         (float)(lines[i].start.z - springLength[i] * fraction - model->m_fWheelSizeFront * 0.5));
        CVector speed;
        GetSpeedAtPoint(&speed, point);
        wheelTurn[wheel] = ((CVehicle*)this)->ProcessWheelRotation(wheel == 0 ? 0 : this->m_wheelState[1],
                                                 wheel == 0 ? &frontDirection : &rearDirection, &speed, radius);
        wheelAngle[wheel] += wheelTurn[wheel] * gTimeStep;
    }

    CMatrix frame;
    frame.m_attached = 0;
    frame.m_ownsAttached = 0;
    RwFrame** nodes = &this->m_aBikeNodes[1];
    if (nodes[1]) {
        frame.Attach(&nodes[1]->modelling, false);
        CVector position = frame.pos;
        float rotationStorage[16];
        CMatrix rotation;
        rotation.m_attached = (RwMatrix*)rotationStorage;
        rotation.m_ownsAttached = 0;
        rotation.SetUnity();
        rotation.UpdateRW();
        float rake = (float)(model->m_fBikeSteerAngle * (double)PI / 180.0);
        CVector axis = CVector(0.0f, sinf(rake), -cosf(rake));
        axis.Normalise();
        CQuaternion q;
        q.Set(&axis, -this->m_leanInput);
        q.Get(rotation.m_attached);
        rotation.Update();
        frame.SetUnity();
        frame = frame * rotation;
        frame.pos = position + frame.pos;
        frame.UpdateRW();
        if (nodes[5]) {
            frame.Attach(&nodes[5]->modelling, false);
            position = frame.pos;
            status = m_typeStatus >> 3;
            if (status == 4 || status == 5) {
                frame.SetUnity();
                frame = frame * rotation;
                frame.pos = position + frame.pos;
            } else {
                frame.SetTranslate(position.x, position.y, position.z);
            }
            frame.UpdateRW();
        }
        rotation.~CMatrix();
    }

    if (nodes[2]) {
        float pitch = -asinf((wheelHeight[1] - restHeight[1]) / this->m_fSwingArmLength);
        frame.Attach(&nodes[2]->modelling, false);
        CVector position = frame.pos;
        frame.SetRotateXYZ(pitch, 0.0f, 0.0f);
        frame.pos = position + frame.pos;
        frame.UpdateRW();
    }

    for (int wheel = 0; wheel < 2; ++wheel) {
        frame.Attach(&nodes[3 + wheel]->modelling, false);
        CVector position = frame.pos;
        if (gBmxSuspensionRenderMode_ca88a4) {
            if (wheel == 0) {
                position.z = wheelHeight[0] - this->m_fForkZOffset;
                float drawY = (float)((lines[1].start.y + lines[0].start.y) * 0.5 - this->m_fForkYOffset);
                position.y = drawY - (wheelHeight[0] - restHeight[0]) * this->m_fSteerAngleTan;
            } else if (!nodes[2]) {
                position.z = wheelHeight[1];
            }
        }
        if (m_wheelStatus[wheel] == 1) {
            float wobble = (float)(sinf(wheelAngle[wheel]) * (double)(wheel == 0 ? 0.02f : 0.04f));
            frame.SetRotateXYZ(wheelAngle[wheel], 0.0f, wobble);
        } else {
            frame.SetRotateX(wheelAngle[wheel]);
        }
        frame.pos = position + frame.pos;
        frame.UpdateRW();
    }

    if (nodes[0]) {
        float height = 0.0f;
        float slope = 0.0f;
        if (!gBmxSuspensionRenderMode_ca88a4) {
            float front = wheelHeight[0] - restHeight[0];
            float rear = wheelHeight[1] - restHeight[1];
            float balance = this->m_fMidWheelFracY;
            height = (float)(front * (1.0 - balance) + rear * balance);
            slope = atan2f(front - rear, this->m_fMidWheelDistY);
        }
        frame.Attach(&nodes[0]->modelling, false);
        CVector position = frame.pos;
        position.z = (float)(colModel->m_vecMin.z * (double)0.9f * (1.0 - cosf(lean)) + height);
        frame.SetRotateX((float)(slope - fabsf(lean) * (double)0.05f));
        frame.RotateY(this->m_fSprintLeanAngle + lean);
        frame.pos = position + frame.pos;
        frame.UpdateRW();
    }

    for (int node = 6; node <= 8; ++node) {
        if (!nodes[node])
            continue;
        frame.Attach(&nodes[node]->modelling, false);
        CVector position = frame.pos;
        frame.SetRotateXYZ(m_fCrankAndPedalAngles[node - 6], 0.0f, 0.0f);
        frame.pos = position + frame.pos;
        frame.UpdateRW();
    }
    frame.~CMatrix();
}

// 0x6f0360
bool CBmx::ProcessAI(int* flags) {
    CPed* driver = this->m_driver;
    unsigned char& input = this->m_vehicleFlagBytes[0];
    unsigned char& bikeFlags = this->m_bikeFlags;
    float& gas = this->m_gasPedal;
    float& brake = this->m_brakePedal;
    float& sprint = this->m_fControlPedaling;
    this->m_autoPilot.m_nCarCtrlFlags &= 0xfc;
    this->m_bIsFreewheeling = 0;
    unsigned status = m_typeStatus >> 3;
    CVector& speed = this->m_vecMoveSpeed;
    bool immobile = (this->m_vehicleFlagBytes[2] & 8) != 0;
    switch (status) {
        case 0:
            *flags += 2;
            bikeFlags &= ~8;
            if (!driver || !driver->IsPlayer())
                break;
            {
                ProcessControlInputs((unsigned char)driver->m_pedType);
                CPlayerPed* player = (CPlayerPed*)this->m_driver;
                CPad* pad = player->GetPad();
                float lean = this->m_leanFwd;
                tBikeHandlingData* bikeHandling = this->m_BikeHandling;
                tHandlingData* handling = this->m_pHandling;
                CVector& com = this->m_vecCentreOfMass;
                if (lean < 0.0f) {
                    com.y = bikeHandling->m_fLeanBakCOM * lean + handling->m_vecCentreOfMass.y;
                    if ((brake == 0.0f && !(input & 0x20)) || !this->m_nNoOfContactWheels) {
                        // the limit is written in both arms of the model test: the original computes it
                        // twice (two Magnitude calls in each arm, 0x6f045e..0x6f04c6)
                        float force = this->m_modelIndex == 468
                                          ? (float)((gas * 0.7f + 0.3f) * lean * m_turnMass * bikeHandling->m_fLeanBakForce *
                                                    (speed.Magnitude() > 0.1f ? 0.1f : speed.Magnitude()))
                                          : (float)((gas * 0.5 + 0.5) * lean * m_turnMass * bikeHandling->m_fLeanBakForce *
                                                    (speed.Magnitude() > 0.1f ? 0.1f : speed.Magnitude()));
                        CVector point = CVector(com.x + m_matrix->up.x, com.y + m_matrix->up.y, com.z + m_matrix->up.z);
                        force = -force * gTimeStep;
                        CVector turn = CVector(force * m_matrix->at.x, force * m_matrix->at.y, force * m_matrix->at.z);
                        ApplyTurnForce(turn, point);
                    }
                } else {
                    com.y = bikeHandling->m_fLeanFwdCOM * lean + handling->m_vecCentreOfMass.y;
                    if (brake < 0.0f || !this->m_nNoOfContactWheels) {
                        float limit = speed.Magnitude() > 0.1f ? 0.1f : speed.Magnitude();
                        CVector point = CVector(com.x + m_matrix->up.x, m_matrix->up.y + com.y, m_matrix->up.z + com.z);
                        float force = m_turnMass * lean * bikeHandling->m_fLeanFwdForce * limit;
                        force = -force * gTimeStep;
                        CVector turn = CVector(force * m_matrix->at.x, force * m_matrix->at.y, force * m_matrix->at.z);
                        ApplyTurnForce(turn, point);
                    }
                }
                PruneReferences();
                if (!(m_typeStatus & 0xf8))
                    this->DoDriveByShootings();
                DoSoftGroundResistance(flags);
                float* suspension = &this->m_suspensionCompression[0];
                if (suspension[0] == 1.0f && suspension[1] == 1.0f && suspension[2] == 1.0f && suspension[3] == 1.0f) {
                    float spin = DotProduct(*(CVector*)&m_vecTurnSpeed.x, m_matrix->at);
                    if ((spin < 0.04f && pad->GetSteeringLeftRight() < 0.0) ||
                        (spin > -0.04f && pad->GetSteeringLeftRight() > 0.0)) {
                        float step = gTimeStep;
                        CMatrixLink* matrix = m_matrix;
                        CVector point = matrix->up;
                        float force = (float)(pad->GetSteeringLeftRight() * 0.0078125 * step * 0.002f * m_turnMass);
                        CVector turn = CVector(force * matrix->right.x, force * matrix->right.y, force * matrix->right.z);
                        ApplyTurnForce(turn, point);
                    }
                }
                Func_6ef340();
                CAnimBlendAssociation* hop = GetAssociation(this->m_driver->m_rwObject, 0xd0);
                if (player->ControlButtonSprint(1) > 1.2f ||
                    (player->GetButtonSprintResults(1) > 1.0f && hop && hop->blendAmount > 0.5f)) {
                    bikeFlags |= 0x20;
                    sprint = player->m_playerData->m_fMoveSpeed;
                } else {
                    float rate = (float)(1.0 - pad->GetAccelerate() / 255.0 * 0.5);
                    if (rate < 0.5f)
                        rate = 0.5f;
                    player->HandleSprintEnergy(false, rate);
                    if (player->GetButtonSprintResults(1) > 0.0f) {
                        sprint = 4.9f;
                        if (gas == 0.0f && brake == 0.0f)
                            gas = 1.0f;
                    } else if (player->m_playerData->m_fTimeCanRun < 0.0f) {
                        if (pad->GetAccelerateJustDown())
                            sprint = 4.9f;
                        else {
                            float decayed = (float)(sprint - 0.4000000059604645);
                            if (decayed < 0.0)
                                decayed = 0.0f;
                            sprint = decayed;
                        }
                    } else
                        sprint = 0.0f;
                }
                UpdateCyclingStats((bikeFlags >> 5) & 1, this);
                if (pad->CarGunJustDown())
                    ActivateBomb(); // CVehicle::ActivateBomb, 0x70c650 (the CVehicle declaration; CBmx had its own copy)
            }
            break;
        case 1:
            *flags += 2;
            break;
        case 2: {
            UpdateSimpleBikeAI(this);
            CPhysical::ProcessControl();
            MoveSimpleBike(this);
            this->m_previousRearWheelContact = this->m_rearWheelContact;
            this->m_nNoOfContactWheels = 2;
            this->m_rearWheelContact = 2;
            CTransmission* transmission = &this->m_pHandling->m_transmissionData;
            transmission->CalcGear((float)(this->m_autoPilot.m_speed / 50.0), this->m_currentGear);
            CVehicleModelInfo* model = (CVehicleModelInfo*)gModelInfos[m_modelIndex];
            // two explicit statements: the original does not unroll a loop here (0x6f0a23, 0x6f0a59)
            float frontRadius = (float)(model->m_fWheelSizeFront * 0.5);
            m_wheelRotation[0] +=
                ((CVehicle*)this)->ProcessWheelRotation(0, &m_matrix->up, &speed, frontRadius);
            float rearRadius = (float)(model->m_fWheelSizeRear * 0.5);
            m_wheelRotation[1] +=
                ((CVehicle*)this)->ProcessWheelRotation(0, &m_matrix->up, &speed, rearRadius);
            ((CBike*)this)->PlayHornIfNecessary();
            ((CBike*)this)->ReduceHornCounter();
            this->m_vehicleFlagBytes[3] &= 0xde;
            sprint = 0.0f;
            bikeFlags &= ~0x80;
            break;
        }
        case 3:
            UpdateSimpleBikeAI(this);
            DriveBikeAI(this);
            ((CBike*)this)->PlayHornIfNecessary();
            *flags += 2;
            bikeFlags &= ~0x80;
            if (this->m_vehicleFlagBytes[2] & 8) {
                input |= 0x20;
                gas = 0.0f;
                brake = 1.0f;
            } else
                bikeFlags &= ~8;
            if (sprint > 0.0f) {
                // the original subtracts in double with the step widened from 0.02f/0.01f (the
                // constants 0x8a2490 / 0x8a1ef0), so the product stays unrounded and the step is
                // multiplied in each arm of the test (three fmul qword sites, 0x6f0b1a..0x6f0b33)
                if (sprint > 5.0f)
                    sprint -= (double)gTimeStep * (double)0.02f;
                else if (this->m_vehicleLowerFlagBytes[3] & 2)
                    sprint -= (double)gTimeStep * (double)0.02f;
                else
                    sprint -= (double)gTimeStep * (double)0.01f;
                if (sprint < 0.0f)
                    sprint = 0.0f;
            }
            break;
        case 4:
            brake = 0.0f;
            if (speed.MagnitudeSqr() < 0.01f || (bikeFlags & 0x10))
                input |= 0x20;
            else
                input &= ~0x20;
            gas = 0.0f;
            this->m_hornTimer = 0;
            if ((driver || this->m_passengers[0] || immobile) && !(bikeFlags & 0x10))
                *flags += 2;
            bikeFlags &= ~0x80;
            this->m_animLeanLeft = this->m_animLeanFwd = sprint = 0.0f;
            if (immobile) {
                input |= 0x20;
                brake = 1.0f;
            }
            break;
        case 5:
            input |= 0x20;
            bikeFlags &= ~0x80;
            brake = 0.05f;
            this->m_hornTimer = 0;
            this->m_steerAngle = gas = sprint = 0.0f;
            this->m_animLeanLeft = this->m_animLeanFwd = 0.0f;
            break;
        case 9:
            if (speed.MagnitudeSqr() >= 0.01f) {
                input &= ~0x20;
                brake = 0.0f;
            } else {
                input |= 0x20;
                brake = 1.0f;
            }
            this->m_steerAngle = gas = sprint = 0.0f;
            this->m_hornTimer = 0;
            *flags += 2;
            bikeFlags &= ~0x80;
            break;
    }

    driver = this->m_driver;
    if (driver) {
        CAnimBlendAssociation* enter = GetAssociation(driver->m_rwObject, 0xc7);
        if (!enter || enter->blendAmount < 0.5f)
            enter = GetAssociation(driver->m_rwObject, 0xc6);
        CAnimBlendAssociation* exit = GetAssociation(driver->m_rwObject, 0xca);
        if (!exit || exit->blendAmount < 0.5f)
            exit = GetAssociation(driver->m_rwObject, 0xcb);
        if (!exit || exit->blendAmount < 0.5f)
            exit = GetAssociation(driver->m_rwObject, 0xcc);
        if ((enter && enter->blendAmount > 0.5f) ||
            (exit && exit->blendAmount > 0.5f)) {
            gas = 0.0f;
            if (!(input & 0x20)) {
                float* suspension = m_suspensionCompression;
                if (suspension[0] < 1.0f || suspension[1] < 1.0f ||
                    suspension[2] < 1.0f || suspension[3] < 1.0f)
                    this->m_bIsFreewheeling = 1;
            }
            return true;
        }
    }
    if (sprint > 5.0f &&
        !(this->m_suspensionCompression[2] >= 1.0f && this->m_suspensionCompression[3] >= 1.0f)) {
        float scale = (float)((2.3999996185302734 -
                               DotProduct(speed, m_matrix->up) / this->m_pHandling->m_transmissionData.m_MaxFlatVelocity) *
                              1.5);
        if (scale > 2.0f)
            scale = 2.0f;
        else if (scale < 0.0f)
            scale = 0.0f;
        if ((m_typeStatus >> 3) == 0)
            scale *= GetStatModifier(5);
        else if (this->m_vehicleLowerFlagBytes[3] & 2)
            scale *= 1.25f;
        scale = (float)(scale * 0.30000001192092896 * m_mass * 0.00800000037997961 * gTimeStep);
        CVector impulse = CVector(scale * m_matrix->up.x, scale * m_matrix->up.y, scale * m_matrix->up.z);
        ApplyMoveForce(impulse);
    }
    return true;
}

