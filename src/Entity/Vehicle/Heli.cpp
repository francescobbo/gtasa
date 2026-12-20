// 0x6f8a10-0x6fc2b0: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Heli.h"
#include "AEAudioPlatform.h"
#include "AnimManager.h"
#include "AudioEngine.h"
#include "Automobile.h"
#include "AutoPilot.h"
#include "Camera.h"
#include "CarCtrl.h"
#include "Chain.h"
#include "Clock.h"
#include "CollisionTests.h"
#include "CustomPipelines.h"
#include "Darkel.h"
#include "DataGlobals.h"
#include "DataGlobalsC.h"
#include "Door.h"
#include "EffectId.h"
#include "FindPlayer.h"
#include "FireMgr.h"
#include "Fx.h"
#include "Im3DVertex.h"
#include "InterestingEvents.h"
#include "Pad.h"
#include "PedIntelligence.h"
#include "PedPopulation.h"
#include "PlayerInfo.h"
#include "PlayerPed.h"
#include "RpAtomic.h"
#include "rw_api.h"
#include "Shadows.h"
#include "SpriteDraw.h"
#include "Stats.h"
#include "Streaming.h"
#include "StreamingInfo_407.h"
#include "tasks/TaskComplexClasses.h"
#include "Vector2D.h"
#include "Vehicle.h"
#include "VehicleInput.h"
#include "VisibilityPlugins.h"
#include "Wanted.h"
#ifdef GTA_PORT
#include "Timer.h" // Port30Tick()
#endif
#include "WaterLevel.h"
#include "WeaponProjectiles.h"
#include "Weather.h"
#include "World.h"
#include "ControllerCameraDrafts.h"
#include "Corona.h"

extern unsigned int gUnprovenDraftRecords[]; // keep extern: no use in our source, count not proven (peek: the original also refers to 0xcef2c4) // 0xcef2c0 (9-word records)


bool CHeli::bPoliceHelisAllowed = 1; // 0x94b360

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is handlingMgr.h: static const GAME_ACCELERATION_CONST).
// 0x89c710 target: ??__EgTractionScale_Door@@YAXXZ
float gTractionScale_Door = gGameAccelerationConst_Door * 10.0; // 0xcaca0c (copy: base * 10)
float gGameAccelerationConst_Heli = 0.0004f; // 0x94b374 (this unit's copy of a header constant, 0.0004 (header and original name unknown))
// 0x89c770 target: ??__EgGameAccelerationConstX10_Heli@@YAXXZ
float gGameAccelerationConstX10_Heli = gGameAccelerationConst_Heli * 10.0; // 0xcb904c (this unit's copy: base * 10)
float gHeliRotorSpinRate = 1.66f; // 0x94b39c (name from use: rotor speed to rotor angle step)
float gHeliFirePauseChance = 0.15f; // 0x94b3a0

// 0x6f8bd0
bool CHeli::SetUpWheelColModel(CColModel* colModel) { return false; }

// 0x6f8be0
bool CHeli::BurstTyre(unsigned char a0, bool a1) { return false; }

// 0x6f8bf0 target: ??1CHeli@@UAE@XZ
// Fx systems in the array at +0xa0c (killed, destroyed through the effects manager), then the array
// is freed, then the audio object at +0x138 is stopped, then ~CAutomobile runs.
CHeli::~CHeli() {
    if (this->m_ppGunflashFx != 0) {
        int i = 0;
        int n = GetPlaneNumGuns();
        if (0 < n) {
            do {
                void* fx = this->m_ppGunflashFx[i];
                if (fx != 0) {
                    ((CFxSystem*)fx)->Kill();
                    gFxManager.DestroyFxSystem((CFxSystem*)fx);
                }
                i++;
                n = GetPlaneNumGuns();
            } while (i < n);
        }
        operator delete[](this->m_ppGunflashFx);
        this->m_ppGunflashFx = 0;
    }
    GetVehicleAudio().Terminate();
}

// Draft helpers and callees for 0x6f8cb0 / 0x6f9710 (conventions not verified).
static float Abs_6f8(float f) { return f < 0.0f ? -f : f; }

static inline void SetComponentAlpha(RwFrame* frame, int alpha) {
    void* atomic = 0;
    if (frame) {
        RwFrameForAllObjects(frame, FindRenderableComponentAtomic, &atomic);
        if (atomic)
            SetAtomicAlpha(atomic, alpha);
    }
}

// 0x6f8cb0
void CHeli::Render() {
    CVehicleModelInfo* mi = (CVehicleModelInfo*)gModelInfos[this->m_modelIndex];
    m_nTimeTillWeNeedThisCar = gTimeMs + 3000;
    mi->SetColours(m_nPrimaryColor, m_nSecondaryColor, m_nTertiaryColor, m_nQuaternaryColor);
    SetComponentAlpha(m_aCarNodes[12], 0xff); // +0x678
    SetComponentAlpha(m_aCarNodes[14], 0xff); // +0x680
    SetComponentAlpha(m_aCarNodes[13], 0);    // +0x67c
    SetComponentAlpha(m_aCarNodes[15], 0);    // +0x684
    ((CEntity*)this)->CEntity::Render();
}

// 0x6f8e00
void CHeli::SetupDamageAfterLoad() { m_vehicleFlagBytes[2] &= 0xfe; }

// 0x6f8e10
int InitHelis() {
    CHeli::HeliSearchLights[0].m_vecOrigin.x = 0.0f;
    gHelis[0] = 0;
    CHeli::HeliSearchLights[0].m_vecOrigin.y = 0.0f;
    gHelis[1] = 0;
    CHeli::HeliSearchLights[0].m_vecOrigin.z = 0.0f;
    CHeli::NumberOfSearchLights = 0;
    CHeli::HeliSearchLights[0].m_vecTarget.x = 0.0f;
    CHeli::bPoliceHelisAllowed = 1;
    CHeli::HeliSearchLights[0].m_vecTarget.y = 0.0f;
    CHeli::HeliSearchLights[0].m_vecTarget.z = 0.0f;
    CHeli::HeliSearchLights[0].m_fTargetRadius = 0.0f;
    CHeli::HeliSearchLights[0].m_fPower = 0.0f;
    CHeli::HeliSearchLights[1].m_vecOrigin.x = 0.0f;
    CHeli::HeliSearchLights[1].m_vecOrigin.y = 0.0f;
    CHeli::HeliSearchLights[1].m_vecOrigin.z = 0.0f;
    CHeli::HeliSearchLights[1].m_vecTarget.x = 0.0f;
    CHeli::HeliSearchLights[1].m_vecTarget.y = 0.0f;
    CHeli::HeliSearchLights[1].m_vecTarget.z = 0.0f;
    CHeli::HeliSearchLights[1].m_fTargetRadius = 0.0f;
    CHeli::HeliSearchLights[1].m_fPower = 0.0f;
    return 0;
}

// name unverified: empty, called at the end of pre-render
// 0x6f9070
void SpecialHeliPreRender() {}

// 0x6f9080
// The offset of rope slot 0..3 (anything else: zero) in the heli's frame: the four corners under the body
// (by use: ProcessControl 0x6fb920 sets up a rope at each).
CVector CHeli::FindSwatPositionRelativeToHeli(int slot) {
    CVector v;
    switch (slot) {
        case 3:
            v.x = 1.2f;
            v.y = 1.0f;
            v.z = -0.5f;
            return v;
        case 2:
            v.x = -1.2f;
            v.y = 1.0f;
            v.z = -0.5f;
            return v;
        case 1:
            v.x = 1.2f;
            v.y = -1.0f;
            v.z = -0.5f;
            return v;
        case 0:
            v.x = -1.2f;
            v.y = -1.0f;
            v.z = -0.5f;
            return v;
        default:
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 0.0f;
            return v;
    }
}

// 0x6f9120
void SwitchPoliceHelis(bool a0) { CHeli::bPoliceHelisAllowed = a0; }

// 0x6f8e90
void AddHeliSearchLight(CVector* origin, CVector* target, float radius, float power, uintptr_t coronaIndex, unsigned char param_6, unsigned char drawShadow) {
    // the component order only approximates the original's temporaries (y, z of the origin first); not matched
    int i = CHeli::NumberOfSearchLights;
    float oy = origin->y;
    float oz = origin->z;
    HeliSearchLight* l = &CHeli::HeliSearchLights[i];
    l->m_vecOrigin.x = origin->x;
    float ty = target->y;
    float tz = target->z;
    l->m_vecOrigin.y = oy;
    l->m_vecOrigin.z = oz;
    l->m_vecTarget.x = target->x;
    CHeli::NumberOfSearchLights = i + 1;
    l->m_vecTarget.y = ty;
    l->m_vecTarget.z = tz;
    l->m_fTargetRadius = radius;
    l->m_fPower = power;
    l->m_nCoronaIndex = coronaIndex;
    l->field_24 = param_6;
    l->m_bDrawShadow = drawShadow;
}

// 0x6f8de0
void CHeli::Fix() {
    m_damageManager.Reset();
    m_vehicleFlagBytes[2] &= 0xfe;
}

// 0x6f9130 target: ??_GCHeli@@UAEPAXI@Z

// 0x6f8a10
CHeli::CHeli(int param_2, unsigned int param_3) : CAutomobile(param_2, (int)param_3, true) {
    unsigned int uVar1;
    float fVar1;
    int iVar2;

    this->field_988 = this->field_988 & 0xfc;
    this->field_98c = 0;
    this->m_physicalFlags |= 0x1000000;
    this->field_990 = 0;
    this->field_994 = 0;
    this->m_fAccelerationBreakStatus = 0;
    this->field_99c = 0;
    this->field_9a0 = 0;
    this->m_nVehicleSubType = 3;
    this->field_9a4 = 0;
    fVar1 = 10.0f; // the original keeps this float (fst/fstp), not an integer
    this->m_fMinAltitude = fVar1;
    this->m_fMaxAltitude = fVar1;
    this->field_9ac = fVar1;
    this->field_9b4 = 0;
    this->m_fSearchLightIntensity = 0;
    if (param_2 == 0x1a9) {
        this->m_damageManager.SetDoorStatus(2, 0);
        this->m_doors[2].m_openAngle = 0.9424779f;
        this->m_doors[2].m_axis = 1;
        this->m_doors[2].m_closedAngle = 0;
        this->m_doors[2].m_dirn = 0x13;
    }
    this->field_9b9 = 4;
    this->field_9ba[0] = 0;
    this->field_9ba[1] = 0;
    this->field_9ba[2] = 0;
    this->field_9ba[3] = 0;
    this->m_nSearchLightTimer = gTimeMs;
    this->m_aSearchLightHistoryX[0] = 0;
    this->m_aSearchLightHistoryY[0] = 0;
    this->m_aSearchLightHistoryX[1] = 0;
    this->m_aSearchLightHistoryY[1] = 0;
    this->m_aSearchLightHistoryX[2] = 0;
    this->m_aSearchLightHistoryY[2] = 0;
    this->m_aSearchLightHistoryX[3] = 0;
    this->m_aSearchLightHistoryY[3] = 0;
    this->m_aSearchLightHistoryX[4] = 0;
    this->m_aSearchLightHistoryY[4] = 0;
    this->m_aSearchLightHistoryX[5] = 0;
    this->m_aSearchLightHistoryY[5] = 0;
    this->field_a04 = 0;
    uVar1 = gTimeMs;
    this->m_vehicleLowerFlagBytes[0] = this->m_vehicleLowerFlagBytes[0] | 0x40;
    this->field_a08 = uVar1;
    this->m_autoPilot.m_ucHeliTargetDist2 = 10;
    this->m_ppGunflashFx = 0;
    this->field_9b8 = 0;
    this->m_nFiringMultiplier = 0x10;
    this->field_a11 = 0;
    iVar2 = rand();
    // the original stores this float as is (fstp to +0xa14); the draft's unsigned conversion was wrong
    this->field_a14 = ((float)iVar2 / (float)32767.0) * (float)6.0 + (float)2.0;
}

// The RW engine's render-state setter (+0x20 of the engine instance), reloaded on every call as in the original.

// 0x6f8f40
void Pre_SearchLightCone() {
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEGOURAUD);
    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTION, 7);
    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTIONREF, 0);
}

// 0x6f8ff0
void Post_SearchLightCone() {
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLBACK);
    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTION, 5);
    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTIONREF, 2);
}

// 0x6f9160
void CHeli::ProcessControlInputs(int control) {
    unsigned char pad = (unsigned char)control;
    CPad* p = CPad::GetPad(pad);
    m_fAccelerationBreakStatus = (p->GetAccelerate() - p->GetBrake()) / 255.0f;

    if (gUseMouse3rdPerson && CVehicle::m_bEnableMouseFlying) {
        if (MouseMovement(CPad::GetPad(pad)).x != 0.0f || MouseMovement(CPad::GetPad(pad)).y != 0.0f ||
            ((fabs(field_994) > 0.0f || fabs(field_990) > 0.0f) && CVehicle::m_nLastControlInput == 2 &&
             !CPad::GetPad(pad)->GetSteeringLeftRight() && !CPad::GetPad(pad)->GetSteeringUpDown())) {
            CVehicle::m_nLastControlInput = 2;
            if (!CPad::GetPad(pad)->NewState.m_bVehicleMouseLook) {
                field_994 -= MouseMovement(CPad::GetPad(pad)).x * 0.0025f;
                field_990 += MouseMovement(CPad::GetPad(pad)).y * 0.0025f;
            }
            // Promoting the float base to double keeps the later hover dot products in x87 order.
            if (fabs(field_994) < 0.5f)
                field_994 *= (float)pow((double)0.98f, (double)InputStep());
            if (fabs(field_990) < 0.5f)
                field_990 *= (float)pow((double)0.98f, (double)InputStep());
        } else if (p->GetSteeringLeftRight() || p->GetSteeringUpDown() || CVehicle::m_nLastControlInput != 2) {
            CVehicle::m_nLastControlInput = 0;
            field_990 = p->GetSteeringUpDown() / 128.0f;
            field_994 = -p->GetSteeringLeftRight() / 128.0f;
        }
    } else {
        CVehicle::m_nLastControlInput = 0;
        field_990 = p->GetSteeringUpDown() / 128.0f;
        field_994 = -p->GetSteeringLeftRight() / 128.0f;
    }

    field_990 = InputMax(-1.0f, InputMin(1.0f, field_990));
    field_994 = InputMax(-1.0f, InputMin(1.0f, field_994));
    field_98c = p->GetLookRight();
    if (p->GetLookLeft())
        field_98c = -1.0f;

    if (p->GetHorn() && GetMatrixRef().at.z > 0.0f) {
        field_98c = 0.0f;
        CVector axis = CrossProduct(CVector(0.0f, 0.0f, 1.0f), GetMatrixRef().right);
        axis.Normalise();
        field_990 = INPUT_MAX(-2.0f, INPUT_MIN(2.0f, DotProduct(m_vecMoveSpeed, axis) * m_pFlyingHandlingData->m_fPitchStab));
        axis = CrossProduct(GetMatrixRef().up, CVector(0.0f, 0.0f, 1.0f));
        axis.Normalise();
        field_994 = INPUT_MAX(-2.0f, INPUT_MIN(2.0f, DotProduct(m_vecMoveSpeed, axis) * m_pFlyingHandlingData->m_fRollStab));
    }
    m_steerAngle = 0.0f;
    m_brakePedal = 1.0f;
    m_gasPedal = 0.0f;
    m_vehicleFlagBytes[0] &= ~0x20;
    if (p->DisablePlayerControls) {
        ((CPed*)FindPlayerPed(-1))->KeepAreaAroundPlayerClear();
        float speed = m_vecMoveSpeed.Magnitude();
        if (speed > 0.28f)
            m_vecMoveSpeed = m_vecMoveSpeed * (0.28f / speed);
    }
    if (m_fHealth < 250.0f) {
        m_fAccelerationBreakStatus = -0.1f;
        field_98c += 0.5f;
    }
}

// 0x6f9710
// Draft: per-frame update of the vehicle's effect and speed-bucket state (SEH frame omitted).
// Transcribed from the Ghidra draft, not matched.
void CHeli::ProcessFlyingCarStuff() {
    CHeli* self = this;
    unsigned char b5;
    float fv;
    float f4;
    float local_93f584;
    float local_93f578;
    float local_1c;
    CVector axis; // the rotor's axis (one vector: the original passes its address to 0x5b3260)
    float local_2c;
    float local_30;
    float local_34;
    float local_38;
    float local_3c;
    CVector tmp;
    float* pf;
    float* pa;
    float* pb;
    int* pv;
    RpAtomic* obj;

    b5 = (unsigned char)(char)self->m_typeStatus >> 3;
    if (b5 != 0 && b5 != 8 && b5 != 3) {
        if ((self->m_pHandling->m_nModelFlags & 0x2000000) == 0) return;
        self->m_vehicleFlagBytes[0] = (unsigned char)(self->m_vehicleFlagBytes[0] & 0xef);
        fv = gTimeStep * 0.0005499999970197678;
        if (this->m_wheelSpeed[1] <= fv) {
            this->m_wheelSpeed[1] = 0.0f;
        } else {
            self->m_restFrames = 0;
            this->m_wheelSpeed[1] -= fv;
        }
        goto LAB_6f9b1d;
    }
    if (this->m_wheelSpeed[1] < 0.2199999988079071 && (this->m_physicalFlags & 0x100) == 0) {
        short ty = this->m_modelIndex;
        fv = this->m_wheelSpeed[1] + ((ty == 0x1d1 || ty == 0x1f5) ? 0.003000000026077032 : 0.0010000000474974513);
        this->m_wheelSpeed[1] = fv;
    }
    if (0.15f < this->m_wheelSpeed[1]) {
        bool bVar3 = false;
        short ty = this->m_modelIndex;
        int mode;
        if ((this->m_physicalFlags & 0x8000000) != 0 && (ty == 0x1bf || ty == 0x1a1)) bVar3 = true;
        if ((self->m_vehicleLowerFlagBytes[0] & 0x80) == 0) {
            if ((((unsigned char)(char)self->m_nNumContactWheels > 3 || bVar3) && this->m_fAccelerationBreakStatus <= 0.0f) &&
                Abs_6f8(this->m_vecMoveSpeed.x) <= 0.02f &&
                Abs_6f8(this->m_vecMoveSpeed.y) <= 0.02f &&
                Abs_6f8(this->m_vecMoveSpeed.z) <= 0.02f)
                goto LAB_6f9915;
            mode = 6;
        } else {
            mode = 2;
        }
        ((CVehicle*)self)->FlyingControl(mode, this->field_98c, this->field_990, this->field_994, this->m_fAccelerationBreakStatus);
    }

LAB_6f9915:
    if (0.015000000596046448 < self->m_wheelSpeed[1] && self->m_aCarNodes[12] != 0) {
        local_93f578 = 0.0f;
        CMatrix mat1; // local at ebp-0xc8: attached fields cleared, then Attach (0x5b2470); ~CMatrix (0x5b1130) at the end of the block
        mat1.m_attached = 0;
        mat1.m_ownsAttached = 0;
        mat1.Attach(&self->m_aCarNodes[12]->modelling, false);
        obj = 0;
        RwFrameForAllObjects(self->m_aCarNodes[12],FindRenderableComponentAtomic, &obj);
        if (obj != 0) {
            if ((obj->flags & 2) != 0) _rpAtomicResyncInterpolatedSphere(obj);
            local_93f578 = obj->radius;
        }
        fv = local_93f578;
        if (0.1f < local_93f578) {
            short ty = this->m_modelIndex;
            local_93f578 = 1.0f;
            f4 = 0.9f;
            if (ty == 0x1d1 || ty == 0x1f5) local_93f578 = f4;
            else if (ty == 0x1d5 || ty == 0x1bf) local_93f578 = 0.8f;
            else if (ty == 0x1a9) local_93f578 = 0.5f;
            b5 = (unsigned char)(char)self->m_typeStatus >> 3;
            if (b5 == 0 || b5 == 8)
            {
                CVector uninitialised; // sic: the original passes an uninitialised stack CVector here (the draft saw zeros)
                DoBladeCollision(self, 0, uninitialised, self->m_matrix, -3, fv, local_93f578);
            }
        }
        b5 = (unsigned char)(char)self->m_typeStatus >> 3;
        if ((b5 != 0 && b5 != 3) || this->m_wheelSpeed[1] <= 0.007500000298023224) {
            if (b5 == 2) {
                pv = (self->m_matrix == 0) ? (int*)&self->m_placement.x : (int*)&self->m_matrix->pos.x;
                RegisterOneWindModifier(*(float*)&pv[0], *(float*)&pv[1], *(float*)&pv[2], 1, 1.0f);
            }
        } else {
            local_93f584 = this->m_wheelSpeed[1] / 0.15000000596046448;
            local_93f578 = local_93f584;
            if (1.0 < local_93f584) local_93f578 = 1.0f;
            pv = (self->m_matrix == 0) ? (int*)&self->m_placement.x : (int*)&self->m_matrix->pos.x;
            RegisterOneWindModifier(*(float*)&pv[0], *(float*)&pv[1], *(float*)&pv[2], 1, local_93f578);
        }
    }

LAB_6f9b1d:
    if (this->m_modelIndex != 0x1d1 && this->m_modelIndex != 0x1f5 &&
        this->m_wheelSpeed[1] < 0.154f && 0.0044f < this->m_wheelSpeed[1] &&
        self->m_aCarNodes[12] != 0) {
        pa = (self->m_matrix == 0) ? &self->m_placement.x : &self->m_matrix->pos.x;
        pb = (gCamera.m_matrix == 0) ? (&gCamera.m_placement.x) : &gCamera.m_matrix->pos.x;
        local_2c = pb[0] - pa[0];
        local_30 = pb[1] - pa[1];
        local_93f584 = pb[2] - pa[2];
        local_93f578 = local_93f584 * local_93f584 + local_2c * local_2c + local_30 * local_30;
        if (local_93f578 < 400.0 &&
            (local_1c = Abs_6f8(this->m_fPropRotate - this->m_wheelRotation[1]), 0.5235988f < local_1c)) {
            CMatrix mat2; // local at ebp-0x80 (a second, unused CMatrix temp at ebp-0x11c is not written)
            mat2.m_attached = 0;
            mat2.m_ownsAttached = 0;
            mat2.Attach(&self->m_aCarNodes[12]->modelling, false);
            axis.x = mat2.right.x;
            axis.y = mat2.right.y;
            axis.z = mat2.right.z;
            pf = &Multiply3x3_MV(&tmp, self->m_matrix, &axis)->x;
            axis.x = pf[0];
            axis.y = pf[1];
            axis.z = pf[2];
            local_93f578 = sqrt(local_93f578);
            local_1c = local_93f578;
            if (local_93f578 < 0.009999999776482582) local_1c = 0.01f;
            local_1c = 1.0f / local_1c;
            local_3c = local_1c * local_2c;
            local_38 = local_1c * local_30;
            local_34 = local_1c * local_93f584;
            local_93f584 = Abs_6f8(axis.z * local_34 + axis.x * local_3c + axis.y * local_38);
            if (0.949999988079071 < local_93f584) {
                self->GetVehicleAudio().AddAudioEvent(0x5e, 0.0f);
                self->m_fPropRotate = self->m_wheelRotation[1];
            }
        }
    }
}

// 0x6f9d40
// shortcut: draft, not matched (18% by bytes). Calls equal the original's (the four hardpoint blocks are unrolled).
// The original's stack frame (local_98 buffer, SEH frame, the 0x5b1130 cleanup) and the four-slot float loop
// at +0x838 are only approximated here.
void CHeli::PreRender() {
    int iVar7 = 0;
    CMatrix mat; // the local at ebp-0x68: its two attached fields are cleared at entry, 0x5b1130 runs at exit
    mat.m_attached = 0;
    mat.m_ownsAttached = 0;
    float tmp[3]; // local_1c..local_93f584
    float pos[3]; // local_24..local_1c's head: scratch positions
    float fVar1, fVar2, fVar3;
    CVector buf98;
    short sh;

    CVehicle::PreRender();
    sh = m_modelIndex;
    CVehicleModelInfo* mi = (CVehicleModelInfo*)gModelInfos[sh];

    if (field_a11 != 0 && 0.0f < m_fSearchLightIntensity && GetIsTimeInRange(0x13, 6) != 0) {
        CVector v8c = CVector(0.0f, 3.5f, -0.3f);
        CVector v7c = CVector(m_vecSearchLightTarget[0], m_vecSearchLightTarget[1], m_vecSearchLightTarget[2]);
        pos[0] = v7c.x;
        pos[1] = v7c.y;
        CVector* vp = MultiplyMatrixWithVector(&buf98, m_matrix, &v8c);
        AddHeliSearchLight(vp, &v7c, 20.0f, m_fSearchLightIntensity, MakeEffectId(this, 0xb), 1, 1);
    }

    GetColModel();

    if (((char)m_vehicleFlagBytes[3] & 1) != 0) {
        this->DoBurstAndSoftGroundRatios(); // vtable slot 0xd0 (inherited from CAutomobile)
        do {
            fVar2 = 1.0f - m_aSuspensionSpringLength[iVar7] / m_aSuspensionLineLength[iVar7];
            pos[1] = (m_fWheelsSuspensionCompression[iVar7] - fVar2) / (1.0f - fVar2);
            mi->GetWheelPosn(iVar7, (CVector*)tmp, true);
            pos[0] = m_pHandling->m_fSuspensionUpperLimit + tmp[2];
            if (0.0f < pos[1]) pos[0] = pos[0] - m_aSuspensionSpringLength[iVar7] * pos[1];
            fVar2 = pos[0];
            if (pos[0] <= m_wheelPosition[iVar7] &&
                ((m_physicalFlags & 0x4000000u) == 0 || (m_nHandlingFlags & 0x20000u) == 0)) {
                fVar2 = (pos[0] - m_wheelPosition[iVar7]) * 0.75 + m_wheelPosition[iVar7];
            }
            m_wheelPosition[iVar7] = fVar2;
            iVar7++;
        } while (iVar7 < 4);
    }

    UpdateWheelMatrix(4, 1);
    UpdateWheelMatrix(7, 1);
    UpdateWheelMatrix(2, 1);
    UpdateWheelMatrix(5, 1);

    if (sh != 0x1d1 && sh != 0x1f5) {
        DoHeliDustEffect(1.0f, 1.0f);
    }

    // m_wheelSpeed[1] (+0x84c) is the rotor speed here: field_9a0 / field_9a4 are the two rotor angles
    if (sh == 0x1d5 || sh == 0x1bf || sh == 0x1e7 || sh == 0x1e8 || sh == 0x1f1) {
        fVar1 = field_9a0;
        fVar2 = gHeliRotorSpinRate * m_wheelSpeed[1];
    } else {
        fVar1 = field_9a0;
        fVar2 = m_wheelSpeed[1];
    }
    field_9a0 = fVar1 - gTimeStep * fVar2;
    if (field_9a0 < -6.2831854820251465) {
        fVar3 = field_9a0;
        do {
            fVar3 = fVar3 + 6.2831854820251465;
        } while (fVar3 < -6.2831854820251465);
        field_9a0 = fVar3;
    }

    fVar3 = m_wheelSpeed[1];
    if (sh == 0x1a9) {
        fVar3 = fVar3 * 1.2000000476837158;
    } else if (sh == 0x1a1) {
        fVar3 = fVar3 + fVar3;
    } else {
        fVar3 = fVar3 * 2.299999952316284;
    }
    field_9a4 = field_9a4 - fVar3 * gTimeStep;
    if (field_9a4 < -6.2831854820251465) {
        fVar3 = field_9a4;
        do {
            fVar3 = fVar3 + 6.2831854820251465;
        } while (fVar3 < -6.2831854820251465);
        field_9a4 = fVar3;
    }

    // The four hardpoint blocks are unrolled in the original (no loop): m_aCarNodes[12..15] at +0x678..+0x684.
    // Blocks 1 and 2 rotate about Z by field_9a0 (0x5b2040), blocks 3 and 4 about X by field_9a4 (0x5b1f60).
    // Each block: Attach (0x5b2470), keep the frame's position, rotate (translation cleared), add it back, UpdateRW (0x5b1e00).
    if (m_aCarNodes[12] != 0) {
        mat.Attach(&m_aCarNodes[12]->modelling, false);
        tmp[0] = mat.pos.x;
        tmp[1] = mat.pos.y;
        tmp[2] = mat.pos.z;
        mat.SetRotateZ(field_9a0);
        mat.pos.x = mat.pos.x + tmp[0];
        mat.pos.y = mat.pos.y + tmp[1];
        mat.pos.z = mat.pos.z + tmp[2];
        mat.UpdateRW();
    }
    if (m_aCarNodes[13] != 0) { // block 2, +0x67c
        mat.Attach(&m_aCarNodes[13]->modelling, false);
        tmp[0] = mat.pos.x;
        tmp[1] = mat.pos.y;
        tmp[2] = mat.pos.z;
        mat.SetRotateZ(field_9a0);
        mat.pos.x = mat.pos.x + tmp[0];
        mat.pos.y = mat.pos.y + tmp[1];
        mat.pos.z = mat.pos.z + tmp[2];
        mat.UpdateRW();
    }
    if (m_aCarNodes[14] != 0) { // block 3, +0x680
        mat.Attach(&m_aCarNodes[14]->modelling, false);
        tmp[0] = mat.pos.x;
        tmp[1] = mat.pos.y;
        tmp[2] = mat.pos.z;
        mat.SetRotateX(field_9a4);
        mat.pos.x = mat.pos.x + tmp[0];
        mat.pos.y = mat.pos.y + tmp[1];
        mat.pos.z = mat.pos.z + tmp[2];
        mat.UpdateRW();
    }
    if (m_aCarNodes[15] != 0) { // block 4, +0x684
        mat.Attach(&m_aCarNodes[15]->modelling, false);
        tmp[0] = mat.pos.x;
        tmp[1] = mat.pos.y;
        tmp[2] = mat.pos.z;
        mat.SetRotateX(field_9a4);
        mat.pos.x = mat.pos.x + tmp[0];
        mat.pos.y = mat.pos.y + tmp[1];
        mat.pos.z = mat.pos.z + tmp[2];
        mat.UpdateRW();
    }

    UpdateBmxVehicleShadow(this, 2);
}

// 0x6fa220
// one search light: a corona at the origin (by how much it faces the camera), the light cone from a circle of
// baseRadius at the origin to a circle of targetRadius around the far point, cut at the target's height, drawn as
// an Im3D strip; returns the target (clipped by the world), and two rim points relative to it; with drawShadow
// also the light's spot as a shadow near the camera. clip, a10 and the last three floats are not read.
// (id, position, target, radius, brightness, ...)
void SearchLightCone(uintptr_t id, CVector origin, CVector target, float targetRadius, float power, unsigned char clip,
                 unsigned char drawShadow, CVector* outTarget, CVector* outRimA, CVector* outRimB, unsigned int a10,
                 float baseRadius, float a12, float a13, float a14) {
    CVector dir = CVector(target.x - origin.x, target.y - origin.y, target.z - origin.z);
    dir.Normalise();
    CVector ext = CVector(dir.x * 3.0, dir.y * 3.0, dir.z * 3.0);
    target.x = ext.x + target.x;
    target.y = ext.y + target.y;
    target.z = target.z + ext.z;
    CColPoint cp;
    CEntity* hit;
    if (ProcessLineOfSight(&origin, &target, &cp, &hit, true, false, false, false, false, false, false, false))
        target = cp.point;
    ext.x = dir.x * 100.0;
    ext.y = dir.y * 100.0;
    ext.z = dir.z * 100.0;
    CVector farEnd = CVector(ext.x + origin.x, ext.y + origin.y, ext.z + origin.z);
    CVector* cam = PLACEABLE_POS(&gCamera);
    CVector toCam = CVector(cam->x - origin.x, cam->y - origin.y, cam->z - origin.z);
    toCam.Normalise();
    float facing = DotProduct(toCam, dir);
    if (facing < 0.0f)
        facing = 0.0f;
    facing = facing * facing * facing * facing * facing * facing;
    RegisterCorona(id, 0, 200, 200, 255, (unsigned char)(int)(facing * 255.0), &origin, facing * 20.0, 100.0f, 0, 0, 1, 0, 0,
                   0.0f, 0, 1.5f, 0, 15.0f, 0, 0);

    gNumTempIndices = 0;
    float maxShade = 0.0f;
    gNumTempVerts = 0;
    float fade[82];
    float shade[82];
    CVector rimA, rimB;
    for (int i = 0; i <= 40; i++) {
        CVector up = CVector(0.0f, 0.0f, 1.0f);
        CVector side;
        side = CrossProduct(dir, up);
        side.Normalise();
        CVector side2;
        side2 = CrossProduct(side, dir);
        side2.Normalise();
        float angle = i * 0.15707963705062866;
        float s = sin(angle);
        float c = cos(angle);
        CVector a = CVector(side.x * s, side.y * s, side.z * s);
        CVector ab = CVector(a.x * baseRadius, a.y * baseRadius, a.z * baseRadius);
        CVector p = CVector(ab.x + origin.x, ab.y + origin.y, ab.z + origin.z);
        CVector b = CVector(side2.x * c, side2.y * c, side2.z * c);
        CVector bb = CVector(b.x * baseRadius, b.y * baseRadius, b.z * baseRadius);
        p.x = bb.x + p.x;
        p.y = bb.y + p.y;
        p.z = bb.z + p.z;
        CVector at = CVector(a.x * targetRadius, a.y * targetRadius, a.z * targetRadius);
        CVector q = CVector(at.x + farEnd.x, at.y + farEnd.y, at.z + farEnd.z);
        CVector bt = CVector(b.x * targetRadius, b.y * targetRadius, b.z * targetRadius);
        q.x = bt.x + q.x;
        q.y = bt.y + q.y;
        q.z = bt.z + q.z;
        // where the edge p..q reaches the target's height
        float t = (p.z - target.z) / (p.z - q.z);
        CVector pq = CVector(q.x - p.x, q.y - p.y, q.z - p.z);
        CVector off = CVector(pq.x * t, pq.y * t, pq.z * t);
        CVector e = CVector(off.x + p.x, off.y + p.y, off.z + p.z);
        q = e;
        switch (i) {
        case 0:
        case 10:
            break;
        case 20:
            rimA = e;
            break;
        case 30:
            rimB = e;
            break;
        }
        CVector seg = CVector(e.x - p.x, e.y - p.y, e.z - p.z);
        if (sqrt(seg.x * seg.x + seg.y * seg.y + seg.z * seg.z) > 100.0) {
            CVector n = seg;
            n.Normalise();
            CVector n100 = CVector(n.x * 100.0, n.y * 100.0, n.z * 100.0);
            CVector clipped = CVector(p.x + n100.x, p.y + n100.y, p.z + n100.z);
            q = clipped;
        }
        gTempVerts[gNumTempVerts].pos.x = p.x;
        gTempVerts[gNumTempVerts].pos.y = p.y;
        gTempVerts[gNumTempVerts].pos.z = p.z;
        gTempVerts[gNumTempVerts + 1].pos.x = q.x;
        gTempVerts[gNumTempVerts + 1].pos.y = q.y;
        gTempVerts[gNumTempVerts + 1].pos.z = q.z;
        float bright = gfLaRiotsLightMult * 0.15000000596046448 + 0.1f;
        CVector rel = CVector(p.x - origin.x, p.y - origin.y, p.z - origin.z);
        rel.Normalise();
        float f = rel.x * toCam.x + rel.y * toCam.y + rel.z * toCam.z;
        if (f < 0.0f)
            f = -f;
        f = f * f;
        if (maxShade < f)
            maxShade = f;
        int n = gNumTempVerts;
        fade[n] = bright;
        shade[n] = f;
        shade[n + 1] = f;
        fade[n + 1] = 0.0f;
        if (i != 40) {
            gTempIndices[gNumTempIndices] = n;
            gTempIndices[gNumTempIndices + 1] = n + 3;
            gTempIndices[gNumTempIndices + 2] = n + 1;
            gNumTempIndices += 3;
            if (0.0f < baseRadius) {
                gTempIndices[gNumTempIndices] = n;
                gTempIndices[gNumTempIndices + 1] = n + 2;
                gTempIndices[gNumTempIndices + 2] = n + 3;
                gNumTempIndices += 3;
            }
        }
        gNumTempVerts = n + 2;
    }
    for (int k = 0; k < gNumTempVerts; k++) {
        float v = shade[k] * fade[k] / maxShade;
        unsigned char rg = (unsigned char)(int)(v * 200.0);
        unsigned char b = (unsigned char)(int)(v * 255.0);
        gTempVerts[k].color = (rg << 16) | (rg << 8) | b;
    }
    if (gNumTempIndices > 0 && RwIm3DTransform(gTempVerts, gNumTempVerts, 0, 0x18)) {
        RwIm3DRenderIndexedPrimitive(3, gTempIndices, gNumTempIndices);
        RwIm3DEnd();
    }
    *outTarget = target;
    outRimA->x = rimA.x - target.x;
    outRimA->y = rimA.y - target.y;
    outRimA->z = rimA.z - target.z;
    outRimB->x = rimB.x - target.x;
    outRimB->y = rimB.y - target.y;
    outRimB->z = rimB.z - target.z;
    if (drawShadow) {
        CVector spot = CVector(target.x, target.y, target.z + 5.0);
        float ax = outRimA->x * 1.2000000476837158;
        float ay = outRimA->y * 1.2000000476837158;
        float bx = outRimB->x * 1.2000000476837158;
        float by = outRimB->y * 1.2000000476837158;
        if (sqrt(ay * ay + ax * ax) < 100.0 && sqrt(by * by + bx * bx) < 100.0) {
            CVector* cp2 = PLACEABLE_POS(&gCamera);
            CVector d = CVector(target.x - cp2->x, target.y - cp2->y, 0.0f);
            float dist = sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
            if (dist <= 25.0) {
                float strength = (1.0 - dist * 0.03999999910593033) * power;
                power = strength * 0.5;
                unsigned char rg = (unsigned char)(int)(power * 200.0);
                StoreShadowToBeRendered(2, gShadowTextures[5], &spot, ax, ay, bx, by, (short)(power * 128.0), rg, rg,
                                        (unsigned char)(int)(power * 255.0), 15.0f, 1, 1.0f, 0, 0);
            }
        }
    }
}

// 0x6fad60
// Draft, not matched: a new police (0x1e8) or news (0x1f1) heli 250 units from the player, at a random angle.
CHeli* GenerateHeli(CPlayerPed* ped, bool police) {
    CHeli* heli = police ? new CHeli(0x1e8, 4) : new CHeli(0x1f1, 4);

    CPlaceable* tp = (CPlaceable*)ped; // the target: only its position is read (matrix at +0x14, or the placement at +4)
    CVector p = *PLACEABLE_POS(tp);
    float ang = (rand() & 0xff) * 0.024531250819563866; // (2 pi / 256, as a float)
    p.x = cos(ang) * 250.0 + p.x;
    p.y = sin(ang) * 250.0 + p.y;
    if (p.x < -3000.0f || p.x > 3000.0f || p.y < -3000.0f || p.y > 3000.0f) {
        ang = ang + 3.1415927410125732;
        p = *PLACEABLE_POS(tp);
        p.x = cos(ang) * 250.0 + p.x;
        p.y = sin(ang) * 250.0 + p.y;
    }
    p.z = p.z + 50.0;
    // the distance to the map point (-2322, -1653) in 2d: float differences, a float sum, then sqrt(float)
    CVector2D d(p.x - -2322.0, p.y - -1653.0);
    float dist = sqrt(d.x * d.x + d.y * d.y);
    if (dist < 350.0f) {
        p = *PLACEABLE_POS(tp);
        p.z = p.z + 200.0;
        p.z = p.z > 560.0f ? p.z : 560.0f;
    }
    float h = FindGroundZFor2DCoord(p.x, p.y) + 20.0;
    h = h < p.z ? p.z : h;
    heli->m_matrix->SetTranslate(p.x, p.y, h);

    heli->m_vehicleFlagBytes[0] = (char)(heli->m_vehicleFlagBytes[0] | 8);
    heli->m_typeStatus = (char)(((char)heli->m_typeStatus & 7) | 0x18);
    for (int c = 0; c < 2; c++) {
        if (gHelis[c] == 0) break;
    }

    if (!police) {
        heli->m_autoPilot.m_nCarMission = 0x28;
        heli->m_autoPilot.m_nCruiseSpeed = 0x46;
    } else {
        heli->m_autoPilot.m_nCarMission = 0x29;
        heli->m_autoPilot.m_TargetEntity = (CEntity*)FindPlayerPed(-1);
        heli->m_autoPilot.m_nCruiseSpeed = 0x23;
    }
    heli->m_autoPilot.m_TargetEntity = (CEntity*)ped;
    heli->m_fMaxAltitude = 20.0f;
    heli->m_fMinAltitude = 12.0f;
    if (police) {
        heli->m_fMaxAltitude = 30.0f;
        heli->m_fMinAltitude = 27.0f;
    }

    CMatrix* m = heli->m_matrix;
    heli->m_wheelSpeed[1] = 0.165f;
    m->right.x = sin(ang);
    m->right.y = -cos(ang);
    m->right.z = 0.0f;
    m->up.x = -m->right.y;
    m->up.y = m->right.x;
    m->up.z = 0.0f;
    m->at.x = 0.0f;
    m->at.y = 0.0f;
    m->at.z = 1.0f;

    WorldAdd(heli);
    ((CVehicle*)heli)->SetUpDriver(-1, 0, 0);
    return heli;
}

// 0x6fb110
// Draft: the segment from..to is tested against the two helicopter slots. The sqrt-and-compare shape is
// approximate (the original keeps a double copy of dz in the dy slot).
unsigned char TestSniperCollision(float* from, float* to) {
    float dx = to[0] - from[0];
    float dy = to[1] - from[1];
    float dz = to[2] - from[2];
    float len = sqrt(dx * dx + dy * dy + dz * dz);
    double lim = (double)dz;
    if ((double)len * 0.5 <= lim) {
        return 0;
    }
    unsigned char hit = 0;
    CHeli** slots = gHelis;
    for (int i = 0; i < 2; i++) {
        CHeli* h = slots[i];
        if (h == 0 || (h->m_physicalFlags & 0x40000) != 0) {
            continue;
        }
        float v[3];
        v[0] = -0.43f;
        v[1] = 1.49f;
        v[2] = 1.5f;
        float out[3];
        MultiplyMatrixWithVector((CVector*)out, h->m_matrix, (CVector*)v);
        float t = DistToLine((CVector*)from, (CVector*)to, (CVector*)out);
        if (!(t >= 0.800000011920929)) {
            continue;
        }
        int r = rand();
        int lt = (r < 0x3fff) ? 1 : 0;
        h->m_fRotationBalance = (float)((double)lt * 0.1f - 0.05000000074505806);
        CPlayerPed* res = FindPlayerPed(-1);
        h->BlowUpCar(res, false); // vtable slot 0xa4: pushes 0, -1; FindPlayerPed pops -1
        h->field_9b9 = 0;
        hit = 1;
    }
    return hit;
}

// Draft of 0x6fb260 (a CHeli member: thiscall, drafted as __fastcall with one ignored register). It
// builds a matrix-rotated probe point, checks ground and water, then spawns the crew.

// 0x6fb260
unsigned char __fastcall SendDownSwat(CHeli* self) {
    CPlaceable* pp = (CPlaceable*)self->m_autoPilot.m_TargetEntity; // only its position is read
    float* tgt;
    if (pp->m_matrix != 0) {
        tgt = &pp->m_matrix->pos.x;
    } else {
        tgt = &pp->m_placement.x;
    }
    if (self->field_9b9 == 0) return 0;
    if ((self->m_physicalFlags & 0x100) != 0) return 0;
    if (gStreamingInfo[285].loadState != 1) return 0;
#ifdef GTA_PORT
    // Port: the 1/128 chance to drop a SWAT member was rolled every frame (docs/fps V11): on 30 fps ticks only.
    if (!Port30Tick() || (rand() & 0x7f) != 0) return 0;
#else
    if ((rand() & 0x7f) != 0) return 0;
#endif

    CMatrixLink* hp = self->m_matrix;
    float* src = (hp != 0) ? &hp->pos.x : &self->m_placement.x;
    float dx = src[0] - tgt[0];
    float dy = src[1] - tgt[1];
    float dz = src[2] - tgt[2];
    float dist = sqrt(dx * dx + dy * dy + dz * dz);
    if (!((double)dist > 50.0)) return 0;
    if (!((double)((CVector*)(&self->m_vecMoveSpeed.x))->Magnitude() > 0.1f)) return 0;

    char mat[sizeof(CMatrix)]; // 0x48 on x86; the 64-bit CMatrix is larger (a stack overrun)
    new (mat) CMatrix(*hp);
    CVector R = Multiply3x3_MV(*(CMatrix*)mat, self->FindSwatPositionRelativeToHeli(self->field_9b9 - 1));
    float P[3];
    P[0] = src[0] + R.x;
    P[1] = src[1] + R.y;
    P[2] = src[2] + R.z;
    float gz = GroundZ(P[0], P[1], P[2], 0, 0);
    double d = (double)(tgt[2] - gz);
    if (!(d >= 0.0)) d = -d;
    if (!(d >= 2.5)) {
        ((CMatrix*)mat)->~CMatrix();
        return 0;
    }
    float level = 0.0f;
    if (GetWaterLevelNoWaves(P[0], P[1], P[2], &level, 0, 0) && !((double)gz > (double)level)) {
        ((CMatrix*)mat)->~CMatrix();
        return 0;
    }
    // 0x6fb44e: the crew member rappels down the rope on the slot just taken
    CVector pv = *(CVector*)P;
    if (SetupChain(MakeEffectId(self, self->field_9b9 - 1), 8, pv, 0, 0, 0, 0, 20000) < 0) {
        ((CMatrix*)mat)->~CMatrix();
        return 0;
    }
    CPed* ped = AddPed(6, 3, (CVector*)P, true);
    CTaskComplexSequence* seq = new CTaskComplexSequence();
    seq->AddTask(new CTaskComplexUseSwatRope(MakeEffectId(self, self->field_9b9 - 1), (CVehicle*)self));
    seq->AddTask(new CTaskComplexWanderCop(4, (unsigned char)RandomRange(0, 8)));
    ped->m_intelligence->GetTaskManager()->SetTask(seq, 3, 0);
    ped->m_flagBits.bit0 = 0;
    self->field_9b9--;
    self->field_9ba[self->field_9b9] = 0xaa;
    CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x98, 4.0f);
    ((CMatrix*)mat)->~CMatrix();
    return 1;
}

// 0x6fb5d0
// Draft. Every branch is written from the asm; the float stores are plain.
void CHeli::BlowUpCar(CEntity* damager, bool noEffect) {
    CHeli* self = this;
    if (!((char)self->m_vehicleFlagBytes[2] & 0x20)) return;
    if (((char)self->m_typeStatus & 0xf8) != 0) {
        short t = this->m_modelIndex;
        if ((char)self->m_autoPilot.m_nCarMission != ':' && t != 0x1d1 && t != 0x1f5) {
            self->m_autoPilot.m_nCarMission = ':';
            this->m_fHealth = 0.0f;
            return;
        }
    }
    CPlayerPed* p1 = FindPlayerPed(-1);
    if (damager == (CEntity*)p1 || damager == FindPlayerVehicle(-1, false)) {
        CPlayerInfo& player = gPlayerInfos[gPlayerIndex];
        player.m_nHavocCaused += 20;
        player.m_fCurrentChaseValue = (float)(player.m_fCurrentChaseValue + 10.0);
        int r = rand();
        IncrementStat(0x7d, (float)(r % 6000 + 4000));
    }
    if (this->m_modelIndex == 0x1e8) CWanted::bUseNewsHeliInAdditionToPolice = 0;
    if (((char)self->m_typeStatus & 0xf8) == 0) {
        self->m_flags &= 0xffffff7e;
        this->m_vecMoveSpeed.z = 0.0f;
        this->m_vecMoveSpeed.y = 0.0f;
        this->m_vecMoveSpeed.x = 0.0f;
        this->m_vecTurnSpeed.z = 0.0f;
        this->m_vecTurnSpeed.y = 0.0f;
        this->m_vecTurnSpeed.x = 0.0f;
    }
    self->m_physicalFlags |= 0x20000000;
    self->m_typeStatus = (char)(((char)self->m_typeStatus & 7) | 0x28);
    this->m_nTimeWhenBlowedUp = gTimeMs;
    SetClumpForAllAtomicsFlag(this->m_rwObject, 0x4000);
    m_damageManager.FuckCarCompletely(false);
    short t2 = this->m_modelIndex;
    if (t2 != 0x1d1 && t2 != 0x1f5) {
        SetBumperDamage(5, 0);
        SetBumperDamage(6, 0);
        for (int i = 0; i <= 5; i++) SetDoorDamage(i, 0);
        SpawnFlyingComponent(5, 1);
        void* out = 0;
        RwFrameForAllObjects(this->m_aCarNodes[5], FindRenderableComponentAtomic, &out);
        if (out) ((char*)out)[2] = 0;
    }
    self->m_bombFlags &= 0xf8;
    this->m_fHealth = 0.0f;
    this->m_wBombTimer = 0;
    // One anchor pointer (object+0x30, or self+4 when there is no object) feeds all the reads below.
    CVector* p = this->m_matrix ? &this->m_matrix->pos : (CVector*)&self->m_placement;
    gCamera.CamShake(0.4f, p->x, p->y, p->z);
    ((CVehicle*)self)->KillPedsInVehicle();
    self->m_vehicleFlagBytes[0] &= 0xaf;
    unsigned char al = self->m_vehicleFlagBytes[0];
    self->m_bombFlags &= 0xe7;
    self->m_vehicleLowerFlagBytes[1] &= 0x7f;
    self->m_autoFlags &= 0xfe;
    if (al & 2) {
        al &= 0xfd;
        self->m_vehicleFlagBytes[0] = (char)al;
        gCarCounts[5]--;
    }
    al = self->m_vehicleFlagBytes[0];
    if (al & 4) {
        al &= 0xfb;
        self->m_vehicleFlagBytes[0] = (char)al;
        gCarCounts[6]--;
    }
    ((CVehicle*)self)->ChangeLawEnforcerState(0);
    gFireManager.StartFire((CPhysical*)self, damager, 0.8f, 1, 0x1b58, 0);
    CDarkel::RegisterCarBlownUpByPlayer((CVehicle*)self, 0);
    short t3 = this->m_modelIndex;
    int type = (t3 == 0x1d1 || t3 == 0x1f5) ? 0xc : 7;
    CVector pos = *p;
    AddExplosion(self, damager, type, pos, 0, 1, -1.0f, 0);
    (void)noEffect;
}

// a random float in [lo, hi]: inline in the original (rand() / 32767.0 scaled)
static inline float RandomFloat_6fc(float lo, float hi) {
    float r = rand() / 32767.0;
    return (hi - lo) * r + lo;
}

// Both calls inline the wanted lookup. The original assumes the player has data.
static inline int HeliWantedLevel(CPlayerPed* player) {
    CWanted* wanted = player->m_playerData ? player->m_playerData->m_pWanted : 0;
    return wanted->m_WantedLevel;
}

static inline const CVector& HeliPos(CHeli* h) { return *PLACEABLE_POS(h); }
// Keep the returned reference for the copy into SetupChain's by-value argument.
static inline const CVector& HeliWorld(CVector& out, CMatrix& m, const CVector& v) {
    return *MultiplyMatrixWithVector(&out, &m, (CVector*)&v);
}

// The inline timer reads affect MSVC's x87 operand order earlier in ProcessControl.
static inline unsigned HeliNow() { return gTimeMs; }
static inline unsigned HeliPrev() { return gPrevTimeInMs; }
static inline float HeliSqrt(float x) { return sqrt(x); }

// 0x6fb920
void CHeli::ProcessControl() {
    CAutomobile::ProcessControl();
    if (!(m_vehicleFlagBytes[0] & 0x10)) {
        CFxSystem* fx = m_pDustParticle;
        if (fx) {
            fx->Kill();
            m_heliDustFxTimeConst = 0.0f;
            m_pDustParticle = 0;
        }
    }
    int playerId = 0;
    if (m_driver && m_driver->m_pedType == 1)
        playerId = 1;
    if (CPad::GetPad(playerId)->HornJustDown())
        field_a11 = !field_a11;

    bool useLight = false;
    bool trackPlayer = false;
    if (!(m_physicalFlags & 0x20000000) && !PlayerNoRain()) {
        CPhysical* target; // Only read when useLight is set.
        if (m_autoPilot.m_nCarMission == 0x28 &&
            !(FindPlayerVehicle(-1, false) && (FindPlayerVehicle(-1, false)->m_nVehicleSubType == 3 ||
                                             FindPlayerVehicle(-1, false)->m_nVehicleSubType == 4))) {
            useLight = true;
            trackPlayer = true;
            target = (CPhysical*)FindPlayerEntity(-1);
        } else if (m_autoPilot.m_nCarMission == 0x27 && m_autoPilot.m_TargetEntity && (field_988 & 2)) {
            useLight = true;
            trackPlayer = false;
            target = (CPhysical*)m_autoPilot.m_TargetEntity;
        } else if (!(m_typeStatus & 0xf8) && m_modelIndex == 0x1f1 && field_a11) {
            useLight = true;
            trackPlayer = false;
            target = 0;
        }
        if (m_physicalFlags & 0x100)
            trackPlayer = useLight = false;
        field_a11 = useLight;

        if (useLight) {
            int limit; // sic: the switch leaves this unset for levels outside 0..6.
            CVector pos, velocity;
            if (target) {
                pos = *PLACEABLE_POS(target);
                velocity = target->m_vecMoveSpeed;
            } else {
                CVector forward;
                pos = HeliPos(this) + *GetForward(&forward) * 10.0f + GetUp() * -30.0f;
                velocity = m_vecMoveSpeed;
            }

            // Sample the predicted position once a second, two seconds ahead.
            int dt = gTimeMs - m_nSearchLightTimer;
            while (dt > 1000) {
                for (int i = 4; i >= 0; --i) {
                    m_aSearchLightHistoryX[i + 1] = m_aSearchLightHistoryX[i];
                    m_aSearchLightHistoryY[i + 1] = m_aSearchLightHistoryY[i];
                }
                m_aSearchLightHistoryX[0] = pos.x + velocity.x * 50.0f * 2.0f;
                m_aSearchLightHistoryY[0] = pos.y + velocity.y * 50.0f * 2.0f;
                dt -= 1000;
                m_nSearchLightTimer += 1000;
            }
            float t = dt / 1000.0f;
            float sumX = m_aSearchLightHistoryX[1] * t + m_aSearchLightHistoryX[2] * (1.0f - t);
            m_vecSearchLightTarget[0] = sumX;
            float sumY = m_aSearchLightHistoryY[1] * t + m_aSearchLightHistoryY[2] * (1.0f - t);
            m_vecSearchLightTarget[1] = sumY;
            m_vecSearchLightTarget[2] = pos.z;

            float dist = HeliSqrt((sumX - PLACEABLE_POS(this)->x) * (sumX - PLACEABLE_POS(this)->x) +
                                  (sumY - PLACEABLE_POS(this)->y) * (sumY - PLACEABLE_POS(this)->y));
            if (dist > 60.0f)
                m_fSearchLightIntensity = 0.0f;
            else if (dist < 40.0f)
                m_fSearchLightIntensity = 1.0f;
            else
                m_fSearchLightIntensity = 1.0f - (dist - 40.0f) / 20.0f;

            float dx = pos.x - sumX;
            float dy = pos.y - sumY;
            float distSq = dx * dx + dy * dy;
            if (m_fSearchLightIntensity < 0.9f || distSq > 49.0f) {
                field_a04 = gTimeMs;
                m_nTimeForMinigunFiring = field_a04;
            } else {
                unsigned now = gTimeMs;
                if (now > field_a08)
                    field_a08 = now + 4500 + (rand() & 0xfff);
            }

            if (trackPlayer) {
                switch (HeliWantedLevel(FindPlayerPed(-1))) {
                case 0: case 1: case 2: limit = 999999; break;
                case 3: limit = 10000; break;
                case 4: limit = 5000; break;
                case 5: limit = 3500; break;
                case 6: limit = 2000; break;
                }
                if (HeliWantedLevel(FindPlayerPed(-1)) != 0)
                    AudioEngine.SayPedless(0x34, 0xae, (CPed*)this, 0, 1.0f, 0, 0, 0);
                if (NoPolice())
                    limit /= 2;
                if (target != FindPlayerPed(-1))
                    limit = 5000;
                // Keep this reference and the matrix local for MSVC to emit ADD at 0x6fbedb.
                unsigned& lastTime = field_a04;
                if (!(FindPlayerWanted(-1)->m_Flags & 7)) {
                    CMatrix* matrix = m_matrix;
                    CVector origin = MultiplyMatrixWithVector(*matrix, CVector(0.0f, 3.5f, -1.0f));
                    if (HeliNow() > lastTime + limit && HeliPrev() <= lastTime + limit) {
                        if (!IsLineOfSightClear(&origin, &pos, true, false, false, false, false, false, false)) {
                            field_a04 = gTimeMs;
                            m_nTimeForMinigunFiring = field_a04;
                        }
                    }
                    if (HeliNow() > lastTime + limit && HeliNow() > m_nTimeForMinigunFiring) {
                        CVector aim, direction, start;
                        aim = pos;
                        aim.x += ((rand() & 0xff) - 128) * 0.02f;
                        aim.y += ((rand() & 0xff) - 128) * 0.02f;
                        direction = pos - origin;
                        direction.Normalise();
                        aim += direction * 3.0f;
                        start = origin;
                        start += direction * 3.0f;
                        FireOneInstantHitRound(&start, &aim, 0x14);
                        AudioEngine.ReportWeaponEvent(0x91, 0x1f, (CEntity*)this);
                        if (RandomFloat(0.0f, 1.0f) < gHeliFirePauseChance)
                            m_nTimeForMinigunFiring = gTimeMs + 400;
                        else
                            m_nTimeForMinigunFiring = gTimeMs + 150;
                    }
                } else {
                    field_a04 = gTimeMs;
                    m_nTimeForMinigunFiring = field_a04;
                }
            }
        }
    } else {
        m_fSearchLightIntensity = 0.0f;
    }

    // 0x6fc0e3: tail, shared by every path above.
    if (m_autoPilot.m_nCarMission == 0x28 && field_9b9 > 0) {
        SendDownSwat(this);
        gInterestingEvents.Add(0x1a, (CPed*)this);
    }
    // the four ropes (field_9ba[i]: frames left): rope i (id: the heli's address + i) hangs from the slot's
    // offset; on its last frame its top gets the heli's speed at that offset (z cleared)
    for (int i = 0; i < 4; i++) {
        if (field_9ba[i]) {
#ifdef GTA_PORT
            // Port: the rope's 170 frames counted frames (docs/fps V10): 30 fps ticks; the rope still follows every frame.
            if (Port30Tick())
#endif
            field_9ba[i]--;
            CMatrix* mat = m_matrix;
            CVector world;
            SetupChain((intptr_t)this + i, 8, HeliWorld(world, *mat, FindSwatPositionRelativeToHeli(i)), 0, 0, 0, 0, 20000);
            if (!field_9ba[i]) {
                CVector sp = Multiply3x3_MV(*m_matrix, FindSwatPositionRelativeToHeli(i) * 0.05f);
                sp.z = 0.0f;
                SetRopeSpeed((intptr_t)this + i, sp);
            }
        }
    }
    UpdateWinch(this);
    ProcessWeapons();
    if (gInterestingEvents.m_scanFlags & 1) {
        float steps = gTimeStep / 50.0;
        float chance = steps / 10.0;
        if (trackPlayer)
            chance = chance + chance;
        if (RandomFloat_6fc(0.0f, 1.0f) < chance)
            gInterestingEvents.Add(0x15, (CPed*)this);
    }
}
