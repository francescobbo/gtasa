// 0x6f0fc0-0x6f3e47: CPlaceable family overrides
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Common.h"
#include "RpAtomic.h"
#include "Vehicle.h"
#include "DataGlobals.h"
#include "Boat.h"
#include "Darkel.h"
#include "RwGlobals.h"
#include "Pool.h"
#include <math.h>
#include "Pad.h"
#include "VehicleInput.h"
#include "Camera.h"
#include "AEAudioGameState.h"
#include "Object.h"
#include "HandlingMgr.h"
#include "ColModel.h"
#include "Fx.h"
#include <stdio.h>
#include <new>
#include "BaseModelInfo.h"
#include "VehicleModelInfo.h"
#include "DataGlobalsC.h"
#include "Pools.h"
#include "Matrix.h"
#include "ControllerCameraDrafts.h"
#include "rw_api.h"
#include "PlayerPed.h"
#include "Wanted.h"
#include "EventGroup.h"
#include "events/EventClasses.h"
#include <stdlib.h>
#include "MouseState.h"
#include "Plane.h"
#include "FindPlayer.h"
#include "ModelInfoClasses.h"
#include "RwHelpers.h"
#include "SimpleBikeAI.h"
#include "Stats.h"
#include "VehicleMissionInputs.h"
#include "VisibilityPlugins.h"
#include "WeaponProjectiles.h"
#ifdef GTA_PORT
#include "Timer.h" // PortK()
#endif


CVehicle* gNearBoats[4]; // 0xca8944
// Draft (haiku workflow): not matched yet.
float gD_00ca88a8; // 0xca88a8
float gD_00ca88ac; // 0xca88ac
float gD_00ca88b0; // 0xca88b0
unsigned int gD_00ca88c0; // 0xca88c0
unsigned int gD_00ca88c4; // 0xca88c4
unsigned int gD_00ca88c8; // 0xca88c8
float gD_00ca88cc; // 0xca88cc
float gD_00ca88d0; // 0xca88d0
float gD_00ca88d4; // 0xca88d4
unsigned int gD_00ca88e4; // 0xca88e4
float gD_00ca88e8; // 0xca88e8
unsigned int gD_00ca88ec; // 0xca88ec
float gD_00ca88f0; // 0xca88f0
float gD_00ca88f4; // 0xca88f4
float gD_00ca88f8; // 0xca88f8
unsigned int gD_00ca8908; // 0xca8908
unsigned int gD_00ca890c; // 0xca890c
float gD_00ca8910; // 0xca8910
float gD_00ca8914; // 0xca8914
float gD_00ca8918; // 0xca8918
float gD_00ca891c; // 0xca891c
unsigned int gD_00ca892c; // 0xca892c
float gD_00ca8930; // 0xca8930
float gD_00ca8934; // 0xca8934
unsigned int gD_00ca8938; // 0xca8938
unsigned int gD_00ca893c; // 0xca893c
unsigned int gD_00ca8940; // 0xca8940
struct RwRaster;
extern RwRaster* gWaterRaster; // 0xcbef38
float gWakeLifetime = 150.0f; // 0x94a624
float g_94a628 = 0.4f; // 0x94a628
float g_94a62c = 0.05f; // 0x94a62c
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_Boat = 0.0004f; // 0x94a600
// 0x89c600 target: ??__EgGameAccelerationConstX10_Boat@@YAXXZ
float gGameAccelerationConstX10_Boat = gGameAccelerationConst_Boat * 10.0; // 0xca88a0
// Draft (haiku workflow): not matched yet. Per-slot shorts at 0xca8954 / 0xca895c, indexed by param_5 * 2.
short g_ca8954[4]; // 0xca8954
short g_ca895c[4]; // 0xca895c
float g_94a630 = 0.6f; // 0x94a630
class CEventGlobalGroup* GetEventGlobalGroup(); // 0x4b31c0
float g_94a620 = 2.0f; // 0x94a620 (before gWakeLifetime 0x94a624, defined here)
// Virtual slots of the new object: +0x10 is slot 4, +0x18 is slot 6.
RwObject* Func_6f0fa0(RwObject* param_1, void* param_2);                                                                   // 0x6f0fa0 (callback)

// 0x6f1060
void CVehicle::ProcessControlCollisionCheck(int a0) {}

// 0x6f1070
bool CVehicle::IsDoorReady(int a0) { return false; }

// 0x6f1080
bool CVehicle::IsDoorFullyOpen(int a0) { return false; }

// 0x6f1090
bool CVehicle::IsDoorClosed(int a0) { return false; }

// 0x6f10a0
bool CVehicle::IsDoorMissing(int a0) { return false; }

// 0x6f10b0
bool CVehicle::IsDoorReadyU32(int a0) { return false; }

// 0x6f10c0
bool CVehicle::IsDoorFullyOpenU32(int a0) { return false; }

// 0x6f10d0
bool CVehicle::IsDoorClosedU32(int a0) { return false; }

// 0x6f10e0
bool CVehicle::IsDoorMissingU32(int a0) { return false; }

// 0x6f10f0
void CVehicle::RemoveRefsToVehicle(CEntity* a0) {}

// 0x6f1100
bool CVehicle::SetUpWheelColModel(CColModel* colModel) { return false; }

// 0x6f1110
bool CVehicle::BurstTyre(unsigned char a0, bool a1) { return false; }

// 0x6f1120
bool CVehicle::IsRoomForPedToLeaveCar(int a0, int a1) { return false; }

// 0x6f1130
void CVehicle::SetupSuspensionLines() {}

// 0x6f1140
void CVehicle::Fix() {}

// 0x6f1150
void CVehicle::SetupDamageAfterLoad() {}

// 0x6f1160
void CVehicle::DoBurstAndSoftGroundRatios() {}

// 0x6f1170
void CVehicle::PlayCarHorn() {}

// 0x6f1180
int CVehicle::GetNumContactWheels() { return 4; }

// 0x6f1190
void CVehicle::VehicleDamage(float impulse, unsigned short piece, CEntity* damager, CVector* position, CVector* normal, int weapon) {}

// 0x6f11a0
void CBoat::ProcessOpenDoor(CPed* a0, int a1, int a2, int a3, float a4) {}

// 0x6f1220
bool CBoat::IsComponentPresent(int a0) { return true; }

static inline CVector* PosOf_6f3(CPlaceable* p) { return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement; }

// 0x6f1230
void CBoat::Render()

{
    CBoat* param_1 = this;
    void* im3dOk;
    unsigned char local_44[64];

    param_1->m_nTimeTillWeNeedThisCar = gTimeMs + 3000;
    if (gCheatActive[27] == '\0') {
        ((CVehicle*)this)->CVehicle::Render();
    }
    if (this->m_modelIndex != 0x1cc) {
        gD_00ca88c0 = 0xffffffff;
        gD_00ca88e4 = 0xffffffff;
        gD_00ca8908 = 0xffffffff;
        gD_00ca892c = 0xffffffff;
        gD_00ca8938 = 0x20000;
        gD_00ca893c = 0x10001;
        gD_00ca8940 = 0x30002;
        switch (param_1->m_modelIndex) {
            case 0x1ae:
                gD_00ca88a8 = -1.45f;
                gD_00ca88cc = 1.45f;
                gD_00ca88d0 = 1.9f;
                gD_00ca88d4 = 0.96f;
                gD_00ca88f0 = -1.45f;
                gD_00ca8918 = -3.75f;
                gD_00ca891c = 0.96f;
                gD_00ca8914 = 1.45f;
                break;
            case 0x1af:
            case 0x1b0:
            case 0x1b1:
            case 0x1b2:
            case 0x1b3:
            case 0x1b4:
            case 0x1b5:
            case 0x1b6:
            case 0x1b7:
            case 0x1b8:
            case 0x1b9:
            case 0x1ba:
            case 0x1bb:
            case 0x1bc:
            case 0x1bd:
            case 0x1bf:
            case 0x1c0:
            case 0x1c1:
            case 0x1c2:
            case 0x1c3:
            case 0x1c7:
            case 0x1c8:
            case 0x1c9:
            case 0x1ca:
            case 0x1cb:
            case 0x1cc:
            case 0x1cd:
            case 0x1ce:
            case 0x1cf:
            case 0x1d0:
            case 0x1d1:
            case 0x1d2:
            case 0x1d3:
            case 0x1d4:
            case 0x1d5:
            case 0x1d6:
            case 0x1d7:
            case 0x1da:
            case 0x1db:
            case 0x1dc:
            case 0x1dd:
            case 0x1de:
            case 0x1df:
            case 0x1e0:
            case 0x1e1:
            case 0x1e2:
            case 0x1e3:
            case 0x1e5:
            case 0x1e6:
            case 0x1e7:
            case 0x1e8:
            case 0x1e9:
            case 0x1ea:
            case 0x1eb:
            case 0x1ec:
            case 0x1ed:
            case 0x1ee:
            case 0x1ef:
            case 0x1f0:
            case 0x1f1:
            case 0x1f2:
            case 499:
            case 500:
            case 0x1f5:
            case 0x1f6:
            case 0x1f7:
            case 0x1f8:
            case 0x1f9:
            case 0x1fa:
            case 0x1fb:
            case 0x1fc:
            case 0x1fd:
            case 0x1fe:
            case 0x1ff:
            case 0x200:
            case 0x201:
            case 0x202:
            case 0x203:
            case 0x204:
            case 0x205:
            case 0x206:
            case 0x207:
            case 0x208:
            case 0x209:
            case 0x20a:
            case 0x20b:
            case 0x20c:
            case 0x20d:
            case 0x20e:
            case 0x20f:
            case 0x210:
            case 0x211:
            case 0x212:
            case 0x213:
            case 0x214:
            case 0x215:
            case 0x216:
            case 0x217:
            case 0x218:
            case 0x219:
            case 0x21a:
            case 0x21b:
            case 0x21c:
            case 0x21d:
            case 0x21e:
            case 0x21f:
            case 0x220:
            case 0x221:
            case 0x222:
            case 0x223:
            case 0x224:
            case 0x225:
            case 0x226:
            case 0x227:
            case 0x228:
            case 0x229:
            case 0x22a:
            case 0x22b:
            case 0x22c:
            case 0x22d:
            case 0x22e:
            case 0x22f:
            case 0x230:
            case 0x231:
            case 0x232:
            case 0x233:
            case 0x234:
            case 0x235:
            case 0x236:
            case 0x237:
            case 0x238:
            case 0x239:
            case 0x23a:
            case 0x23b:
            case 0x23c:
            case 0x23d:
            case 0x23e:
            case 0x23f:
            case 0x240:
            case 0x241:
            case 0x242:
            case 0x243:
            case 0x244:
            case 0x245:
            case 0x246:
            case 0x247:
            case 0x248:
            case 0x249:
            case 0x24a:
            case 0x24b:
            case 0x24c:
            case 0x24d:
            case 0x24e:
            case 0x24f:
            case 0x250:
            case 0x251:
            case 0x252:
                gD_00ca88c0 = 0xffffffff;
                gD_00ca88e4 = 0xffffffff;
                gD_00ca8908 = 0xffffffff;
                gD_00ca892c = 0xffffffff;
                gD_00ca8938 = 0x20000;
                gD_00ca893c = 0x10001;
                gD_00ca8940 = 0x30002;
                return;
            case 0x1be:
                gD_00ca88a8 = -1.222f;
                gD_00ca88cc = 1.222f;
                gD_00ca88d0 = 2.004f;
                gD_00ca88d4 = 1.409f;
                gD_00ca88f0 = -1.24f;
                gD_00ca8914 = 1.24f;
                gD_00ca8918 = -1.367f;
                gD_00ca891c = 0.846f;
                break;
            case 0x1c4:
                gD_00ca88a8 = -1.15f;
                gD_00ca88cc = 1.15f;
                gD_00ca88d0 = 3.61f;
                gD_00ca88d4 = 1.03f;
                gD_00ca88f0 = -1.15f;
                gD_00ca8918 = 0.06f;
                gD_00ca891c = 1.03f;
                gD_00ca8914 = 1.15f;
                break;
            case 0x1c5:
                gD_00ca88f0 = -1.9f;
                gD_00ca8914 = 1.9f;
                gD_00ca8918 = 2.83f;
                gD_00ca891c = 1.0f;
                gD_00ca88a8 = -1.66f;
                gD_00ca88cc = 1.66f;
                gD_00ca88d0 = -4.48f;
                gD_00ca88d4 = 0.83f;
                break;
            case 0x1c6:
                gD_00ca88a8 = -1.886f;
                gD_00ca88cc = 1.886f;
                gD_00ca88d0 = -2.347f;
                gD_00ca88d4 = 0.787f;
                gD_00ca88f0 = -1.886f;
                gD_00ca891c = 0.842f;
                gD_00ca8914 = 1.886f;
                gD_00ca8918 = -4.67f;
                break;
            case 0x1d8:
                gD_00ca88a8 = -0.663f;
                gD_00ca88cc = 0.663f;
                gD_00ca88d0 = 3.565f;
                gD_00ca88d4 = 0.382f;
                gD_00ca88f0 = -1.087f;
                gD_00ca8914 = 1.087f;
                gD_00ca8918 = 0.831f;
                gD_00ca891c = 0.381f;
                break;
            case 0x1d9:
                gD_00ca88a8 = -0.797f;
                gD_00ca88cc = 0.797f;
                gD_00ca88d0 = 1.641f;
                gD_00ca88d4 = 0.573f;
                gD_00ca88f0 = -0.865f;
                gD_00ca8914 = 0.865f;
                gD_00ca8918 = -1.444f;
                gD_00ca891c = 0.509f;
                break;
            case 0x1e4:
                gD_00ca88a8 = -1.246f;
                gD_00ca88cc = 1.246f;
                gD_00ca88d0 = -1.373f;
                gD_00ca88d4 = 0.787f;
                gD_00ca88f0 = -1.023f;
                gD_00ca8914 = 1.023f;
                gD_00ca8918 = -5.322f;
                gD_00ca891c = 0.787f;
                break;
            case 0x253:
                gD_00ca88a8 = -1.0f;
                gD_00ca88d4 = 0.3f;
                gD_00ca88cc = 1.0f;
                gD_00ca88d0 = 2.5f;
                gD_00ca88f0 = -1.0f;
                gD_00ca8918 = -5.4f;
                gD_00ca891c = 0.3f;
                gD_00ca8914 = 1.0f;
                break;
            default:
                gD_00ca8940 = 0x30002;
                gD_00ca893c = 0x10001;
                gD_00ca8938 = 0x20000;
                gD_00ca892c = 0xffffffff;
                gD_00ca8908 = 0xffffffff;
                gD_00ca88e4 = 0xffffffff;
                gD_00ca88c0 = 0xffffffff;
                return;
        }
        gD_00ca88c4 = 0;
        gD_00ca88c8 = 0;
        gD_00ca88ec = 0;
        gD_00ca890c = 0;
        gD_00ca88e8 = 1.0f;
        gD_00ca8910 = 1.0f;
        gD_00ca8930 = 1.0f;
        gD_00ca8934 = 1.0f;
        gD_00ca88ac = gD_00ca88d0;
        gD_00ca88b0 = gD_00ca88d4;
        gD_00ca88f4 = gD_00ca8918;
        gD_00ca88f8 = gD_00ca891c;
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, gWaterRaster);
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
        RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
        RwRenderStateSet(rwRENDERSTATESRCBLEND, 1);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, 2);
        if (gCheatActive[27] == '\0') {
            ((CMatrix*)param_1->m_matrix)->UpdateRwMatrix((RwMatrix*)local_44);
            im3dOk = RwIm3DTransform(&gD_00ca88a8, 4, local_44, 1);
            if (im3dOk != 0) {
                RwIm3DRenderIndexedPrimitive(3, &gD_00ca8938, 6);
                RwIm3DEnd();
            }
        }
        if (this->m_modelIndex == 0x1d8) {
            gD_00ca88a8 = -1.087f;
            gD_00ca88ac = 0.831f;
            gD_00ca88b0 = 0.381f;
            gD_00ca88cc = 1.087f;
            gD_00ca88d0 = 0.831f;
            gD_00ca88d4 = 0.381f;
            gD_00ca88f0 = -1.097f;
            gD_00ca88f4 = -2.977f;
            gD_00ca88f8 = 0.381f;
            gD_00ca8914 = 1.097f;
            gD_00ca8918 = -2.977f;
            gD_00ca891c = 0.381f;
            gD_00ca88c4 = 0;
            gD_00ca88c8 = 0;
            gD_00ca88e8 = 1.0f;
            gD_00ca8910 = 1.0f;
            gD_00ca8930 = 1.0f;
            gD_00ca8934 = 1.0f;
            gD_00ca88ec = 0;
            gD_00ca890c = 0;
            if (gCheatActive[27] == '\0') {
                ((CMatrix*)param_1->m_matrix)->UpdateRwMatrix((RwMatrix*)local_44);
                im3dOk = RwIm3DTransform(&gD_00ca88a8, 4, local_44, 1);
                if (im3dOk != 0) {
                    RwIm3DRenderIndexedPrimitive(3, &gD_00ca8938, 6);
                    RwIm3DEnd();
                }
            }
        }
        RwRenderStateSet(rwRENDERSTATEFOGENABLE, 1);
        RwRenderStateSet(rwRENDERSTATESRCBLEND, 5);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, 6);
        return;
    }
    return;
}

// 0x6f1a00
void CBoat::ProcessControlInputs(int control) {
    unsigned char pad = (unsigned char)control;
    m_PadNum = pad;
    if (pad > 3)
        m_PadNum = 3;

#ifdef GTA_PORT
    // Port: the brake pedal eased 10% toward the input per frame, with no time step (docs/fps V14).
    m_brakePedal += (CPad::GetPad(pad)->GetBrake() / 255.0f - m_brakePedal) *
                    (PortK() == 1.0f ? 0.1f : 1.0f - powf(0.9f, PortK()));
#else
    m_brakePedal += (CPad::GetPad(pad)->GetBrake() / 255.0f - m_brakePedal) * 0.1f;
#endif
    m_brakePedal = INPUT_MIN(INPUT_MAX(m_brakePedal, 0.0f), 1.0f);
    if (m_brakePedal < 0.05f) {
        m_brakePedal = 0.0f;
        m_gasPedal = CPad::GetPad(pad)->GetAccelerate() / 255.0f;
    } else {
        m_gasPedal = -m_brakePedal * 0.3f;
    }

    if (gUseMouse3rdPerson && CVehicle::m_bEnableMouseSteering) {
        if (MouseMovement(CPad::GetPad(pad)).x != 0.0f || (fabsf(m_fRawSteerAngle) > 0.0f && CVehicle::m_nLastControlInput == 2 &&
             !CPad::GetPad(pad)->GetSteeringLeftRight())) {
            if (!CPad::GetPad(pad)->NewState.m_bVehicleMouseLook)
                m_fRawSteerAngle -= MouseMovement(CPad::GetPad(pad)).x * 0.0035f;
            CVehicle::m_nLastControlInput = 2;
            if (fabsf(m_fRawSteerAngle) < 0.5f || CPad::GetPad(pad)->NewState.m_bVehicleMouseLook)
                m_fRawSteerAngle *= pow(0.985f, InputStep());
        } else if (CPad::GetPad(pad)->GetSteeringLeftRight() || CVehicle::m_nLastControlInput != 2) {
            m_fRawSteerAngle += (-CPad::GetPad(pad)->GetSteeringLeftRight() * (1.0f / 128.0f) - m_fRawSteerAngle) * 0.2f * InputStep();
            CVehicle::m_nLastControlInput = 0;
        }
    } else {
        m_fRawSteerAngle += (-CPad::GetPad(pad)->GetSteeringLeftRight() * (1.0f / 128.0f) - m_fRawSteerAngle) * 0.2f * InputStep();
        CVehicle::m_nLastControlInput = 0;
    }

    m_fRawSteerAngle = InputMax(-1.0f, InputMin(1.0f, m_fRawSteerAngle));
    float steer;
    if (m_fRawSteerAngle >= 0.0f)
        steer = m_fRawSteerAngle * m_fRawSteerAngle;
    else
        steer = -m_fRawSteerAngle * m_fRawSteerAngle;
    m_steerAngle = steer * (m_pHandling->m_fSteeringLock * PI / 180.0f);
}

// 0x6f1e60
bool Func_6f1e60(float param_1, float param_2, float param_3, CVehicle** param_4) {
    unsigned char local_5 = 0;
    if (gNearBoats[0] == 0) {
        return false;
    }
    for (short sVar6 = 0; sVar6 < 4; sVar6++) {
        CVehicle* iVar1 = gNearBoats[sVar6];
        if (iVar1 == 0) {
            break;
        }
        CBoat* b = (CBoat*)iVar1;
        unsigned short count = ((CBoat*)iVar1)->m_NumWakeCoords;
        for (int local_c = 0; local_c < (int)count; local_c++) {
            float fVar2 = (float)local_c * g_94a628 +
                          (gWakeLifetime - ((CBoat*)iVar1)->m_WakePtCounters[local_c]) * g_94a62c + param_3;
            if (fabsf(b->m_WakeCoords[local_c][0] - param_1) < fVar2 &&
                fabsf(b->m_WakeCoords[local_c][1] - param_2) < fVar2) {
                param_4[local_5] = iVar1;
                local_5 = 1;
                break;
            }
        }
    }
    return local_5 != 0;
}

// Collects up to four vehicles of type 5 (+0x590) with +0x644 set that lie in front of the camera
// (-15..100 along its x/y direction) within 80 units; when full, the nearest listed one is replaced
// by a nearer one or by one whose status bits are 0.
// 0x6f1dc0
// The debug display labels steering lock "Rudder Angle". The argument selects the direction.
void CBoat::AdjustRudderAngle(const bool* increase) {
    float step = -1.0f;
    if (*increase)
        step = 1.0f;
    if (m_CurrentField == 4)
        m_pHandling->m_fSteeringLock += step;
}

// 0x6f3810
void FillBoatList() {
    gNearBoats[0] = 0;
    gNearBoats[1] = 0;
    gNearBoats[2] = 0;
    gNearBoats[3] = 0;
    short n = 0;
    float camX = PosOf_6f3(&gCamera)->x;
    float camY = PosOf_6f3(&gCamera)->y;
    float dirX = gCamera.m_cameraMatrix.up.x;
    float dirY = gCamera.m_cameraMatrix.up.y;
    float len = sqrtf(dirX * dirX + dirY * dirY);
    if (len > 0.0f) {
        dirX /= len;
        dirY /= len;
    }
    for (int i = gVehiclePool->size; i != 0;) {
        i--;
        CVehicle* v = (CVehicle*)gVehiclePool->GetAt(i);
        if (v == 0 || v->m_nVehicleType != 5 || ((CBoat*)v)->m_NumWakeCoords == 0)
            continue;
        float dx = PosOf_6f3(v)->x - camX;
        float dy = PosOf_6f3(v)->y - camY;
        float dot = dx * dirX + dy * dirY;
        if (dot <= 100.0 && dot >= -15.0) {
            float d2 = dx * dx + dy * dy;
            if (d2 <= 6400.0) {
                if (n < 4) {
                    gNearBoats[n++] = v;
                } else {
                    short best = -1;
                    float bestD2 = 999999.9f;
                    for (short j = 0; j < 4; j++) {
                        float ex = PosOf_6f3(gNearBoats[j])->x - camX;
                        float ey = PosOf_6f3(gNearBoats[j])->y - camY;
                        float e2 = ex * ex + ey * ey;
                        if (e2 < bestD2) {
                            best = j;
                            bestD2 = e2;
                        }
                    }
                    if (best != -1 && (d2 < bestD2 || v->m_status == 0))
                        gNearBoats[best] = v;
                }
            }
        }
    }
}

// 0x6f1e00
void CBoat::PruneWakeTrail() {
    CBoat* param_1 = this;
    float* pfVar1;
    unsigned short uVar2;

    uVar2 = 0;
    while (true) {
        pfVar1 = &param_1->m_WakePtCounters[(unsigned int)uVar2];
        if (param_1->m_WakePtCounters[(unsigned int)uVar2] <= 0.0) {
            this->m_NumWakeCoords = uVar2;
            return;
        }
        if (*pfVar1 <= gTimeStep) break;
        uVar2 = uVar2 + 1;
        *pfVar1 = *pfVar1 - gTimeStep;
        if (0x1f < uVar2) {
            return;
        }
    }
    param_1->m_WakePtCounters[(unsigned int)uVar2] = 0.0f;
    this->m_NumWakeCoords = uVar2;
    return;
}

// 0x6f1f80
long double Func_6f1f80(float param_1, float param_2, unsigned int param_3, CBoat* param_4, short param_5, char param_6) {
    (void)param_3;
    if (param_6 == 0) {
        if (g_ca8954[param_5] > 0) return 0.0L;
    } else {
        g_ca8954[param_5] = 0;
        g_ca895c[param_5] = 8;
    }
    float fVar6 = g_94a62c;
    float fVar5 = g_94a628;
    if (param_4->m_NumWakeCoords != 0) {
        int i = 0;
        do {
            float fVar4 = (float)i * fVar5 + (gWakeLifetime - param_4->m_WakePtCounters[i]) * fVar6;
            fVar4 = fVar4 * fVar4;
            float fVar3 = param_4->m_WakeCoords[i][0] - param_1;
            float fVar2 = param_4->m_WakeCoords[i][1] - param_2;
            fVar2 = fVar3 * fVar3 + fVar2 * fVar2;
            if (fVar2 < fVar4) {
                // the inside of a hit circle: distance from the point, scaled by the slot's ramp
                g_ca895c[param_5] = 0;
                fVar5 =(gWakeLifetime - param_4->m_WakePtCounters[i]) * gWakeCounterScale + sqrtf(fVar2) * g_94a630;
                if (fVar5 <= 1.0f) return 1.0L - fVar5;
                return 0.0L;
            }
            fVar2 = fVar2 - fVar4;
            short cur = g_ca895c[param_5];
            short v = cur;
            bool store = true;
            if (fVar2 <= 20.0f) {
                if (10.0f < fVar2) {
                    if (v > 2) v = 2;
                } else if (20.0f < fVar2) {
                    if (v > 1) v = 1;
                } // sic: dead as written in the original
                else
                    store = false;
            } else if (v > 3) {
                v = 3;
            }
            if (store) g_ca895c[param_5] = v;
            i++;
        } while (i < (int)param_4->m_NumWakeCoords);
    }
    return 0.0L;
}

// CVehicle::GetHeightAboveRoad (vtable slot 53, inherited by CBoat): a number from the model's col model.
// 0x6f21c0
float CVehicle::GetHeightAboveRoad() {
    return (float)(gModelInfos[this->m_modelIndex]->m_pColModel->m_vecMin.z * -1.0);
}

// 0x6f21f0 target: ??_GCBoat@@UAEPAXI@Z

// 0x6f2220
void CBoat::SetModelIndex(int param_2) {
    CBoat* param_1 = this;
    CVehicle::SetModelIndex(param_2);
    this->m_BoatNodes[0] = 0;
    this->m_BoatNodes[1] = 0;
    this->m_BoatNodes[2] = 0;
    this->m_BoatNodes[3] = 0;
    this->m_BoatNodes[4] = 0;
    this->m_BoatNodes[5] = 0;
    this->m_BoatNodes[6] = 0;
    this->m_BoatNodes[7] = 0;
    this->m_BoatNodes[8] = 0;
    this->m_BoatNodes[9] = 0;
    this->m_BoatNodes[10] = 0;
    this->m_BoatNodes[11] = 0;
    BikeClumpNodes(this->m_rwObject, param_1->m_BoatNodes);
    return;
}

// a + b: inline in the original (CVector here is an aggregate)
static inline CVector V3_6f2(const float& x, const float& y, const float& z) {
    CVector r;
    r.x = x;
    r.y = y;
    r.z = z;
    return r;
}
static inline CVector AddV_6f2(const CVector& a, const CVector& b) {
    float x = a.x + b.x;
    float y = a.y + b.y;
    float z = a.z + b.z;
    return V3_6f2(x, y, z);
}

// 0x6f2270
// The steering parts, the two propeller pairs (still prop node 8/10 fades out as the moving one 9/11 fades
// in with the engine speed), the door of model 0x1e4, the radar dish of models 0x1ae/0x1c5/0x1c6, the
// "boat_prop" effects at nodes 8 and 10 while the boat is in water (flag 0x100), then the splashes.
void CBoat::PreRender() {
    CVehicle::PreRender();
    this->m_fContactSurfaceBrightness = 0.5f;
    CMatrix mat;
    RpAtomic* atomic = 0;
    SetComponentRotation(this->m_BoatNodes[3], 2, -this->m_steerAngle, true);
    SetComponentRotation(this->m_BoatNodes[6], 2, -this->m_steerAngle, true);
    SetComponentRotation(this->m_BoatNodes[7], 2, -this->m_steerAngle, true);

    // 1 - min(engine speed * 2 / (pi / 8), 1) as 0..255
    int alpha = (int)((1.0f - (1.0f < this->m_EngineSpeed * 2.0f / 0.39269909262657166 ? 1.0f : this->m_EngineSpeed * 2.0f / 0.39269909262657166)) * 255.0);
    float dir = 1.0f;
    this->m_PropellerAngle = this->m_EngineSpeed * gTimeStep + this->m_PropellerAngle;
    while (this->m_PropellerAngle > 6.2831854820251465)
        this->m_PropellerAngle = this->m_PropellerAngle - 6.2831854820251465;
    int still = 8;
    int moving = still + 1;
again: // the original's loop over the two pairs (not aligned as a loop top)
    if (this->m_BoatNodes[still]) {
        SetComponentRotation(this->m_BoatNodes[still], 1, (dir + dir) * this->m_PropellerAngle, true);
        atomic = 0;
        RwFrameForAllObjects(this->m_BoatNodes[still], (RwObjectCallBack)FindRenderableComponentAtomic, &atomic);
        if (atomic)
            SetAtomicAlpha(atomic, alpha);
    }
    if (this->m_BoatNodes[moving]) {
        SetComponentRotation(this->m_BoatNodes[moving], 1, -dir * this->m_PropellerAngle, true);
        atomic = 0;
        RwFrameForAllObjects(this->m_BoatNodes[moving], (RwObjectCallBack)FindRenderableComponentAtomic, &atomic);
        if (atomic) {
            int a = 150 - alpha;
            SetAtomicAlpha(atomic, a < 0 ? 0 : a);
        }
    }
    if (still == 8) {
        dir = -1.0f;
        still = 10;
        moving = still + 1;
        goto again;
    }

    if (this->m_modelIndex == 0x1e4 && this->m_BoatNodes[4]) {
        mat.Attach(&this->m_BoatNodes[4]->modelling, false);
        float rot[3] = {};
        CVector pos = mat.pos;
        CVector worldPos;
        Multiply3x3_MV(&worldPos, this->m_matrix, &pos);
        m_BoatDoor.Process((CAutomobile*)this, &field_610, &field_61c, &worldPos);
        rot[m_BoatDoor.m_axis] = m_BoatDoor.m_angle;
        mat.SetRotateXYZ(rot[0], rot[1], rot[2]);
        mat.pos.x += pos.x;
        mat.pos.y += pos.y;
        mat.pos.z += pos.z;
        mat.UpdateRW();
    }
    if (this->m_modelIndex == 0x1ae || this->m_modelIndex == 0x1c5 || this->m_modelIndex == 0x1c6) {
        if (this->m_BoatNodes[1]) {
            SetComponentRotation(this->m_BoatNodes[1], 2, this->m_Scan, true);
            if (gCheatActive[27])
                ((RpAtomic*)GetFirstObject(this->m_BoatNodes[1]))->renderCallBack((RpAtomic*)GetFirstObject(this->m_BoatNodes[1]));
        }
        this->m_Scan = gTimeStep * 0.019999999552965164 + this->m_Scan;
    }

    field_610 = AddV_6f2(m_vecMoveSpeed, m_vecFrictionMoveSpeed);
    field_61c = AddV_6f2(m_vecTurnSpeed, m_vecFrictionTurnSpeed);
    float speed = sqrt(m_vecMoveSpeed.MagnitudeSqr());
    for (int i = 0; i < 2; i++) {
        RwMatrix* m = (RwMatrix*)GetModellingMatrix();
        if (!field_628[i] && m && this->m_BoatNodes[8 + 2 * i]) {
            CVector origin;
            origin.x = origin.y = origin.z = 0.0f;
            RwV3d p = RwFrameGetLTM(this->m_BoatNodes[8 + 2 * i])->pos;
            m->pos.x = p.x;
            m->pos.y = p.y;
            m->pos.z = p.z;
            RwMatrixUpdate(m);
            field_628[i] = gFxManager.CreateFxSystemByName("boat_prop", &origin, m, false);
            if (field_628[i]) {
                field_628[i]->Play();
                field_628[i]->SetLocalParticles(true);
                field_628[i]->CopyParentMatrix();
            }
        }
        if (field_628[i]) {
            if (!(this->m_physicalFlags & 0x100)) {
                if (field_628[i]->GetPlayStatus() == 0)
                    field_628[i]->Stop();
            } else {
                if (field_628[i]->GetPlayStatus() == 1)
                    field_628[i]->Play();
                RwV3d p = RwFrameGetLTM(this->m_BoatNodes[8 + 2 * i])->pos;
                m->pos.x = p.x;
                m->pos.y = p.y;
                m->pos.z = p.z;
                RwMatrixUpdate(m);
                field_628[i]->SetMatrix(m);
                float t = speed + speed;
                field_628[i]->SetConstTime(1, 1.0f < t ? 1.0f : t);
            }
        }
    }
    DoBoatSplashes(sqrt(field_630.MagnitudeSqr()));
}

// 0x6f31d0
void CBoat::Teleport(CVector pos, char param_5) {
    CBoat* param_1 = this;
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
        ((CEntity*)param_1)->SetOrientation(0.0f, 0.0f, 0.0f);
    }
    this->m_vecMoveSpeed.x = 0.0f;
    this->m_vecMoveSpeed.y = 0.0f;
    this->m_vecMoveSpeed.z = 0.0f;
    this->m_vecTurnSpeed.x = 0.0f;
    this->m_vecTurnSpeed.y = 0.0f;
    this->m_vecTurnSpeed.z = 0.0f;
    WorldAdd(param_1);
    return;
}


// 0x6f11f0
void CBoat::GetComponentWorldPosition(int param_2, CVector* out) {
    CBoat* param_1 = this;
    RwMatrix* iVar3;

    iVar3 = RwFrameGetLTM(param_1->m_BoatNodes[param_2]);
    CVector position = iVar3->pos; // the matrix's pos (+0x30)
    *out = position;
    return;
}

// 0x6f0fc0
CBoat::~CBoat() {
    int iVar1;
    CFxSystem** puVar2;

    if (m_pFireParticle != 0) {
        m_pFireParticle->Kill();
        m_pFireParticle = 0;
    }
    puVar2 = field_628;
    iVar1 = 2;
    do {
        if (*puVar2 != 0) {
            (*puVar2)->Kill();
            *puVar2 = 0;
        }
        puVar2 = puVar2 + 1;
        iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
    GetVehicleAudio().Terminate();
    return;
}

// 0x6f1d60
void CBoat::DisplayHandlingData() {
    char local_44[64];

    sprintf((char*)local_44, (const char*)"Thrust %3.2f", (double)(m_pHandling->m_transmissionData.m_EngineAcceleration * m_pHandling->m_fMass));
    sprintf((char*)local_44, (const char*)"Rudder Angle  %3.2f", (double)m_pHandling->m_fSteeringLock);
    return;
}

static inline int BoatWantedLevel(CPlayerPed* player) {
    CWanted* wanted = player->m_playerData ? player->m_playerData->m_pWanted : 0;
    return wanted->m_WantedLevel;
}

// Steam evaluates the position accessors again on both arms of the sign test.
#define BOAT_ABS(x) ((x) < 0.0f ? -(x) : (x))

// 0x6f2860
void CBoat::ProcessControl() {
    GetVehicleAudio().Service();
    PruneWakeTrail();
    ProcessDelayedExplosion();

    if (m_physicalFlags & 0x20000000) {
        if (m_buoyancyConstant > m_mass * 0.008f * 100.0f / 125.0f)
#ifdef GTA_PORT
            // Port: the sinking boat lost a fixed buoyancy step per frame, with no time step (docs/fps V19).
            m_buoyancyConstant = (float)(m_buoyancyConstant - m_mass * 0.001f * 0.008f * PortK());
#else
            m_buoyancyConstant = (float)(m_buoyancyConstant - m_mass * 0.001f * 0.008f);
#endif
    }

    if (BoatWantedLevel(FindPlayerPed(-1)) > 0 && m_modelIndex == 0x1ae) {
        CVehicle* vehicle = FindPlayerVehicle(-1, false);
        if (vehicle && vehicle->GetVehicleAppearance() == 4) {
            signed char mission = (signed char)m_autoPilot.m_nCarMission;
            if (mission >= 2 && (mission <= 5 || mission == 0x15)) {
                unsigned now = gTimeMs;
                if (now > (unsigned)m_NextTalkTimer)
                    m_NextTalkTimer = now + 4500 + (rand() & 0xfff);
            }
        }
    }
    UpdateClumpAlpha();
    ProcessCarAlarm();

    switch (m_typeStatus >> 3) {
        case 0: // STATUS_PLAYER
            m_nBoatFlags &= 0xfb;
            m_LockedHeading = -9999.99f;
            if (m_driver) {
                int pad = m_driver->m_pedType;
                ProcessControlInputs(pad);
            }
            if (m_modelIndex == 0x1ae)
                Func_772770();
            DoDriveByShootings();
            break;
        default:
            break;
        case 2: // STATUS_SIMPLE
            m_nBoatFlags &= 0xfb;
            m_LockedHeading = -9999.99f;
            UpdateSimpleBikeAI(this);
            CPhysical::ProcessControl();
            m_nBoatFlags |= 3;
            m_physicalFlags |= 0x100;
            return;
        case 3: // STATUS_PHYSICS
            m_nBoatFlags &= 0xfb;
            m_LockedHeading = -9999.99f;
            UpdateSimpleBikeAI(this);
            DriveBikeAI(this);
            break;
        case 4:
        case 5: { // abandoned / wrecked: drifts, and stops when far from the player
            m_nBoatFlags |= 3;
            m_steerAngle = 0.0f;
            m_physicalFlags |= 0x100;
            m_vehicleFlagBytes[0] &= 0xdf;
            m_brakePedal = 0.5f;
            m_gasPedal = 0.0f;
            CVector* pos = PosOf_6f3(this);
            const CVector* player = FindMapPlayerPosition(0);
            CVector d = *pos - *player;
            if (d.MagnitudeCall() > 150.0f) {
                m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
                m_vecTurnSpeed = CVector(0.0f, 0.0f, 0.0f);
                return;
            }
            break;
        }
    }

    // engine speed follows the throttle (status 0 / 3), else it dies down
    unsigned char status = m_typeStatus >> 3;
    if (status == 0 || status == 8 || status == 3) {
        float target = 0.0f;
        float rate = CPlane::PLANE_ROC_PROP_SPEED;
        if (m_modelIndex == 0x1cc)
            target = CPlane::PLANE_STD_PROP_SPEED;
        else if (m_gasPedal != 0.0f)
            rate = (float)(CPlane::PLANE_ROC_PROP_SPEED * 5.0);
        if (m_gasPedal > 0.0f)
            target = (CPlane::PLANE_MAX_PROP_SPEED - CPlane::PLANE_STD_PROP_SPEED) * m_gasPedal + CPlane::PLANE_STD_PROP_SPEED;
        else if (m_gasPedal < 0.0f)
            target = (CPlane::PLANE_STD_PROP_SPEED - CPlane::PLANE_MIN_PROP_SPEED) * m_gasPedal + CPlane::PLANE_STD_PROP_SPEED;
        m_EngineSpeed = (target - m_EngineSpeed) * rate * gTimeStep + m_EngineSpeed;
    } else if (m_EngineSpeed > 0.0f) {
#ifdef GTA_PORT
        // Port: the engine of an undriven boat wound down by a fixed factor per frame (docs/fps V28): the factor of a
        // 30 fps frame.
        m_EngineSpeed = (float)(m_EngineSpeed * (PortK() == 1.0f ? 0.95f : powf(0.95f, PortK())));
#else
        m_EngineSpeed = (float)(m_EngineSpeed * 0.95f);
#endif
    }

    // collision damage
    float dmg = GetDamageImpulseMagnitude() * m_pHandling->m_fCollisionDamageMultiplier;
    if (25.0 < dmg && status != 5 && 250.0 <= m_fHealth) {
        float oldHealth = m_fHealth;
        if (status == 0 && 100.0 <= GetPercentageProgress())
            dmg = (float)(dmg * 0.5);
        if (this == FindPlayerVehicle(-1, false)) {
            if (!(m_vehicleFlagBytes[1] & 0x80))
                m_fHealth = (float)(m_fHealth - (dmg - 25.0) * 0.5);
            else
                m_fHealth = (float)(m_fHealth - (dmg - 25.0) / 6.0);
        } else {
            if (60.0 < dmg && m_driver)
                m_driver->Say(0x44, 0, 1.0f, 0, 0, 0);
            if (!(m_vehicleFlagBytes[1] & 0x80))
                m_fHealth = (float)(m_fHealth - (dmg - 25.0) * 0.25);
            else
                m_fHealth = (float)(m_fHealth - (dmg - 25.0) / 12.0);
        }
        if (m_fHealth <= 0.0f && oldHealth > 0.0f) {
            m_fHealth = 1.0f;
            m_pKiller = GetDamageEntity();
        }
    }

    // burning: below 460 health, near the camera, with a fire system on the boat; it blows up when the timer runs out
    if (m_fHealth <= 460.0 && (m_typeStatus & 0xf8) != 0x28) {
        if (BOAT_ABS(PosOf_6f3(this)->x - PosOf_6f3(&gCamera)->x) < 200.0f &&
            BOAT_ABS(PosOf_6f3(this)->y - PosOf_6f3(&gCamera)->y) < 200.0f) {
            CVector off;
            switch (m_modelIndex) {
            case 0x1c4: off = CVector(0.4f, -2.4f, 0.8f); break;
            case 0x1c5: off = CVector(2.0f, -1.0f, 0.5f); break;
            default: off = CVector(-1.5f, -0.5f, 1.2f); break;
            }
            off.z += 1.0f;
            if (m_fHealth < 250.0) {
                if (!m_pFireParticle && m_rwObject && &m_rwObject->parent->modelling) {
                    m_pFireParticle = gFxManager.CreateFxSystemByName("fire_car", &off, &m_rwObject->parent->modelling, 0);
                    if (m_pFireParticle) {
                        m_pFireParticle->Play();
                        CEventVehicleOnFire ev(this);
                        ((CEventGroup*)GetEventGlobalGroup())->Add(&ev, false);
                    }
                }
                m_BlowUpTimer = (float)GetTimeElapsedInMilliseconds() + m_BlowUpTimer;
                if (m_BlowUpTimer > 5000.0f)
                    BlowUpCar(m_pKiller, false);
            }
        }
    } else {
        m_BlowUpTimer = 0.0f;
        if (m_pFireParticle) {
            m_pFireParticle->Kill();
            m_pFireParticle = 0;
        }
    }

    bool hitWall = (m_flags >> 12 & 1) != 0;
    bool grounded = false;
    if (GetDamageImpulseMagnitude() > 0.0f && 0.1f < m_vecLastCollisionImpactVelocity.z)
        grounded = true;
    CPhysical::ProcessControl();
    ProcessBoatControl(m_BoatHandling, &m_PrevVolume, hitWall, grounded);

    if (m_modelIndex == 0x1cc) {
        // The reference preserves the x87 order of the squared components.
        const CVector& speed = m_vecMoveSpeed;
        if (m_EngineSpeed > CPlane::PLANE_MIN_PROP_SPEED || speed.MagnitudeSqr() > 0.05)
            FlyingControl(3, -9999.99f, -9999.99f, -9999.99f, -9999.99f);
    } else if (gCheatActive[0x23]) {
        FlyingControl(5, -9999.99f, -9999.99f, -9999.99f, -9999.99f);
    }

    // anchored: the boat holds its heading
    if (m_nBoatFlags & 4) {
        m_vecMoveSpeed.x = 0.0f;
        m_vecMoveSpeed.y = 0.0f;
        if (m_LockedHeading == -9999.99f) {
            CMatrix* m = m_matrix;
            m_LockedHeading = m ? atan2(-m->up.x, m->up.y) : m_placement.heading;
            return;
        }
        CMatrix* m = m_matrix;
        float heading = m ? atan2(-m->up.x, m->up.y) : m_placement.heading;
        float turn = m_LockedHeading - heading;
        CVector saved = *PosOf_6f3(this);
        m->RotateZ(turn);
        m_matrix->pos.x = saved.x;
        m_matrix->pos.y = saved.y;
        m_matrix->pos.z = saved.z;
    }
}

#undef BOAT_ABS

// Draft (haiku workflow, 0x6f3290 / 0x6f3640 / 0x6f3a90): not matched yet. Calls and field
// stores follow the original's order; the SEH frame, the x87 branch details and the pushed
// argument blocks of the 0x769940 / 0x4408d0 calls are approximate.

// the position block of a vehicle-like object: its frame's +0x30 when it has one, else own +4
static CVector* Pos_6f3290(CPlaceable* p) {
    CMatrix* f = p->m_matrix;
    return f ? &f->pos : p->m_placement.GetPos();
}

// 0x6f3290
void CBoat::BlowUpCar(CEntity* damager, bool noEffect) {
    if (!(m_vehicleFlagBytes[2] & 0x20)) return;
    m_vecMoveSpeed.z = m_vecMoveSpeed.z + (float)0.12999999523162842;
    m_typeStatus = (unsigned char)((m_typeStatus & 0x7) | 0x28);
    m_physicalFlags |= 0x20000000;
    SetClumpForAllAtomicsFlag(m_rwObject, 0x4000);
    m_fHealth = 0.0f;
    m_wBombTimer = 0;

    CVector* P = PosOf_6f3(this);
    gCamera.CamShake(0.4f, P->x, P->y, P->z);
    ((CVehicle*)this)->KillPedsInVehicle();
    m_bombFlags &= 0xe7;
    m_vehicleFlagBytes[0] &= 0xaf;
    ((CVehicle*)this)->ChangeLawEnforcerState(0);

    P = PosOf_6f3(this);
    AddExplosion(this, damager, 6, *P, 0, 1, -1.0f, noEffect);
    CDarkel::RegisterCarBlownUpByPlayer(this, 0);

    RwFrame* h = m_BoatNodes[1];
    if (h == 0) return;
    RwObject* out = 0;
    RwFrameForAllObjects(h, Func_6f0fa0, &out);
    if (out == 0) return;

    CObject* obj = new CObject();
    if (!obj) return;

    obj->SetModelIndexNoCreate(0x17b);
    obj->RefModelInfo(m_modelIndex);

    RwMatrix* fr = RwFrameGetLTM(m_BoatNodes[1]);
    RwFrame* dst = RwFrameCreate();
    RwObject* r = (RwObject*)RpAtomicClone((RpAtomic *)out) /* the original reuses the dead argument slot for 'out' */;
    dst->modelling = *fr; // rep movsd of the 64-byte matrix
    RpAtomicSetFrame((RpAtomic *)((intptr_t)r), dst);
    SetAtomicRenderCB((RpAtomic*)r, 0);
    ((CEntity*)obj)->AttachToRwObject(r, true);

    obj->m_mass = 10.0f;
    obj->m_flags |= 0x80000;
    obj->m_turnMass = 25.0f;
    obj->m_airResistance = 0.99f;
    obj->m_elasticity = 0.1f;
    obj->m_buoyancyConstant = 0.10666668f;
    gNumTempObjects++;
    obj->m_objectType = 3;
    obj->SetIsStatic(0);
    obj->m_objectFlags &= 0xfffffffeu;
    obj->m_removalTime = gTimeMs + 20000;
    obj->m_vecMoveSpeed.x = m_vecMoveSpeed.x;
    obj->m_vecMoveSpeed.y = m_vecMoveSpeed.y;
    obj->m_vecMoveSpeed.z = m_vecMoveSpeed.z;

    // approximate branch: the x87 test against frame +0x28 picks one of two constants
    CMatrixLink* frm = m_matrix;
    float f28 = frm ? frm->at.z : 0.0f;
    obj->m_vecMoveSpeed.z = (0.0f > f28) ? 0.3f : 0.0f;

    float k1 = (float)2.0;
    obj->m_vecTurnSpeed.x = 0.5f;
    obj->m_vecTurnSpeed.y = m_vecTurnSpeed.y * k1;
    obj->m_vecTurnSpeed.z = obj->m_vecTurnSpeed.y * m_vecTurnSpeed.z;

    // the unit direction from this object's position to the one at +0x14 (Normalise on a stack vector)
    CVector* Pb = Pos_6f3290(obj);
    float vec[3];
    vec[0] = Pb->x - m_placement.x;
    vec[1] = Pb->y - m_placement.y;
    vec[2] = Pb->z - m_placement.z;
    ((CVector*)vec)->Normalise();
    CMatrix* F = obj->m_matrix;
    F->pos.x += vec[0];
    F->pos.y += vec[1];
    F->pos.z += vec[2];

    WorldAdd((CEntity*)obj);
    RwObject* out2 = 0;
    RwFrameForAllObjects(m_BoatNodes[1], Func_6f0fa0, &out2);
    if (out2) out2->flags = 0;
}

// 0x6f3640
void CBoat::AddWakePoint(float a0, float a1, float a2) {
    (void)a2; // third argument of the ret 0xc, not read
    float A = this->m_vecMoveSpeed.y;
    float B = this->m_vecMoveSpeed.x;
    float C = this->m_vecMoveSpeed.z;
    float len = (float)sqrt((double)(A * A + B * B + C * C));
    unsigned char bl = (unsigned char)(int)(len * 100.0);

    if (this->m_WakePtCounters[0] <= 0.0f) {
        this->m_WakeFlags[0] = bl;
        this->m_WakeCoords[0][0] = a0;
        this->m_WakeCoords[0][1] = a1;
        this->m_NumWakeCoords = 1;
        this->m_WakePtCounters[0] = gWakeLifetime;
        return;
    }

    // the history ring: a new sample is kept only when it moved far enough (threshold approximate)
    CVector* P = PosOf_6f3(this);
    float sy = this->m_placement.y - this->m_WakeCoords[0][1];
    float sx = this->m_placement.x - this->m_WakeCoords[0][0];
    float px = P->x - this->m_WakeCoords[0][0];
    if (sy * sy + sx * px <= g_94a620) return;

    unsigned short n = this->m_NumWakeCoords;
    unsigned short dx;
    if ((m_typeStatus & 0xf8) == 0) dx = n < 0x1f ? n : 0x1f;
    else if (m_nCreatedBy == 2) dx = n < 0x14 ? n : 0x14;
    else dx = n < 0xf ? n : 0xf;

    // shift every sample up one entry
    while (dx != 0) {
        m_WakeCoords[dx][0] = m_WakeCoords[dx - 1][0];
        m_WakeCoords[dx][1] = m_WakeCoords[dx - 1][1];
        m_WakePtCounters[dx] = m_WakePtCounters[dx - 1];
        m_WakeFlags[dx] = m_WakeFlags[dx - 1];
        dx--;
    }

    this->m_WakeCoords[0][0] = a0;
    this->m_WakeCoords[0][1] = a1;
    this->m_WakeFlags[0] = bl;
    this->m_WakePtCounters[0] = gWakeLifetime;
    if (n < 0x20) this->m_NumWakeCoords = (unsigned short)(n + 1);
}

// 0x6f3a90
CBoat::CBoat(int model, int createdBy) : CVehicle((unsigned char)createdBy) {
    CBoat* p = this;
    m_BoatDoor.m_openAngle = 0.0f;
    m_BoatDoor.m_closedAngle = 0.0f;
    m_BoatDoor.m_dirn = 0;
    m_BoatDoor.m_axis = 0;
    m_BoatDoor.m_doorState = 0;
    m_BoatDoor.m_angle = 0.0f;
    m_BoatDoor.m_prevAngle = 0.0f;
    m_BoatDoor.m_angVel = 0.0f;

    CVehicleModelInfo* mi = (CVehicleModelInfo*)gModelInfos[model];
    unsigned char kind = (unsigned char)(short)mi->m_nHandlingId;
    this->m_Scan = 0.0f;
    this->m_EngineSpeed = 0.0f;
    this->m_PropellerAngle = 0.0f;
    this->m_nVehicleSubType = 5;
    this->m_nVehicleType = 5;
    field_610.x = 0.0f;
    field_610.y = 0.0f;
    field_610.z = 0.0f;
    field_61c.x = 0.0f;
    field_61c.y = 0.0f;
    field_61c.z = 0.0f;
    this->m_PadNum = 0;
    this->m_NextTalkTimer = gTimeMs;
    CVehicle::SetModelIndex(model);
    for (int i = 0; i < 12; i++) m_BoatNodes[i] = 0;

    BikeClumpNodes(this->m_rwObject, p->m_BoatNodes);

    tHandlingData* e = &gHandlingMgr.m_aVehicleHandling[kind];
    p->m_pHandling = e;
    this->m_nHandlingFlags = e->m_nHandlingFlags;
    this->m_pFlyingHandlingData = gHandlingMgr.GetFlyingPointer(kind);
    this->m_BoatHandling = gHandlingMgr.GetBoatPointer(kind);
    mi->ChooseVehicleColour((char*)&p->m_nPrimaryColor, (char*)&p->m_nSecondaryColor, (char*)&p->m_nTertiaryColor, (char*)&p->m_nQuaternaryColor, 1);

    this->m_mass = e->m_fMass;
    this->m_turnMass = (float)(e->m_fTurnMass * 0.5);
    this->m_vecCentreOfMass.x = e->m_vecCentreOfMass.x;
    this->m_vecCentreOfMass.y = e->m_vecCentreOfMass.y;
    this->m_vecCentreOfMass.z = e->m_vecCentreOfMass.z;
    this->m_elasticity = 0.1f;
    this->m_buoyancyConstant = e->m_fBuoyancyConstant;
    this->m_airResistance = e->m_fDragMult; // approximate: the x87 divide branch is not written

    this->m_nBoatFlags |= 7;
    p->m_physicalFlags |= 0x8000100;
    this->m_steerAngle = 0.0f;
    this->m_gasPedal = 0.0f;
    this->m_brakePedal = 0.0f;
    this->m_fRawSteerAngle = 0.0f;
    this->m_CurrentField = 0;
    this->m_NumWakeCoords = 0;
    this->m_PrevVolume = 7.0f;
    this->m_TimeOfLastParticle = 0;
    this->m_pKiller = 0;
    this->m_LockedHeading = -9999.99f;
    this->m_BlowUpTimer = 0.0f;
    for (int i = 0; i < 32; i++) m_WakePtCounters[i] = 0.0f;
    this->m_nAmmoInClip = 0x14;
    this->m_BoatDoor.m_axis = 2;

    float pending;
    if ((unsigned short)this->m_modelIndex == 0x1e4) {
        this->m_BoatDoor.m_openAngle = 0.31415927f;
        this->m_BoatDoor.m_dirn = 4;
        pending = -0.31415927f;
    } else {
        this->m_BoatDoor.m_openAngle = 0.62831855f;
        this->m_BoatDoor.m_dirn = 3;
        pending = -0.62831855f;
    }
    this->m_BoatDoor.m_closedAngle = pending;

    p->GetVehicleAudio().Initialise(this);
    this->field_628[1] = 0;
    this->field_628[0] = 0;
}
