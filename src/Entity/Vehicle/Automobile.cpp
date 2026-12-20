// 0x6cfae0-0x6e3e57: trivial functions
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#define CEVENT_VEHDMGCOLL_INLINE // 0x6d5600 inlines the Collision event ctor/dtor
#include <new>
#include "Automobile.h"
#include "AEAudioGameState.h"
#include "AudioEngine.h"
#include "AutoPilot.h"
#include "Bike.h"
#include "Buoyancy.h"
#include "CarCtrl.h"
#include "CarRoadLinks.h"
#include "ColData.h"
#include "ColDisk.h"
#include "ColLine.h"
#include "CollisionTests.h"
#include "ColModel.h"
#include "ColourSet_577.h"
#include "Common.h"
#include "Crime.h"
#include "Darkel.h"
#include "DataGlobalsC.h"
#include "EffectId.h"
#include "events/EventClasses.h"
#include "events/EventGlobalGroup.h"
#include "FindPlayer.h"
#include "FireMgr.h"
#include "FxManager.h"
#include "GameFlags.h"
#include "GameLogic.h"
#include "Garage.h"
#include "Glass.h"
#include "HandlingMgr.h"
#include "Heli.h"
#include "InterestingEvents.h"
#include "Maths.h"
#include "MenuRows.h"
#include "ModelInfoClasses.h"
#include "MonsterTruck.h"
#include "Pad.h"
#include "PathSteering.h"
#include "PedIntelligence.h"
#include "Pickups.h"
#include "PlayerInfo.h"
#include "PlayerPed.h"
#include "Pools.h"
#include "Replay.h"
#include "RpAtomic.h"
#include "rw_api.h"
#include "RwHelpers.h"
#include "ScriptFieldAccessors.h"
#include "Sector.h"
#include "ShadowLights.h"
#include "Shadows.h"
#include "SimpleBikeAI.h"
#include "Stats.h"
#include "Streaming.h"
#include "SurfaceInfos.h"
#include "TimeCycle.h"
#include "VehicleInput.h"
#include "VehicleMissionInputs.h"
#include "VehicleModelInfo.h"
#include "VisibilityPlugins.h"
#ifdef GTA_PORT
#include "Timer.h" // PortK()
#endif
#include "Wanted.h"
#include "WaterLevel.h"
#include "WeaponProjectiles.h"
#include "Weather.h"
#include "World.h"

#ifdef GTA_PORT
// Port: a frame index for frame-counter throttles (docs/fps V30): m_FrameCounter itself at 30 fps or slower; above,
// it counts 30 fps ticks. Static, as the frame counter is global: it advances once per frame, for every vehicle.
// Returns false on frames that are not a 30 fps tick (then no throttle is due).
static bool PortFrame30(unsigned* frame) {
    static unsigned s_frame30;
    static unsigned s_lastFrame = ~0u;
    if (CTimer::m_FrameCounter != s_lastFrame) {
        s_lastFrame = CTimer::m_FrameCounter;
        if (PortK() == 1.0f)
            s_frame30 = CTimer::m_FrameCounter;
        else
            s_frame30 += PortTicks30();
    }
    *frame = s_frame30;
    return PortK() == 1.0f || Port30Tick();
}
#endif

void FindObjectsByPositionInRange(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                               bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x57dc80
void RegisterCorona(uintptr_t id, void* entity, unsigned char r, unsigned char g, unsigned char b, unsigned char a,
                    CVector* pos, float size, float farClip, unsigned char texture, char flare, char reflection,
                    char checkObstacles, char unk, float angle, char longDistance, float nearClip,
                    char fadeState, float fadeSpeed, char onlyFromBelow, char reflectionDelay); // 0x7310c0

static RwTexture* pOldMatTexture; // 0xca8080 the plate material's own texture (file-static; 0x6d0b50 stores it after the refCount increment)
bool CAutomobile::m_sAllTaxiLights; // 0xca8078

float CMonsterTruck::DUMPER_COL_ANGLEMULT = 0.0002f; // 0x94b3a4 (model 0x196)
float CPlane::ANDROM_COL_ANGLE_MULT = 0.00015f; // 0x94b3ec (Planes .data order, model 0x250)

// --- ProcessControl (0x6dfe40) and its callees ---
extern float gTractionScale_Automobile;                                           // 0xca8084 (dynamically initialised at the end of this file)
float gSpinDampTurnFactor = 5.0f; // 0x94a538 (name from use)
float gSpinDampBase = 0.985f; // 0x94a53c (name from use)
float gHighSpeedGripMult = 4.0f; // 0x94a540 (name from use)
float CVehicle::WHEELSPIN_TARGET_RATE = 1.0f; // 0x94b9d8 (Vehicle .data order)
float CVehicle::WHEELSPIN_INAIR_TARGET_RATE = 10.0f; // 0x94b9dc (Vehicle .data order)
float CVehicle::WHEELSPIN_RISE_RATE = 0.95f; // 0x94b9e0 (Vehicle .data order)
float CVehicle::WHEELSPIN_FALL_RATE = 0.7f; // 0x94b9e4 (Vehicle .data order)
CSurfaceInfos gSurfaceInfos; // 0xc0c750

// --- slot 66 (0x6e2e00), called first by ProcessControl ---
float CAR_BALANCE_MULT = 0.08f; // 0x94a3f0 (Automobile .data order)

// --- slot 22 (0x6db560): collision with another entity ---
CColPoint aAutomobileColPoints[12]; // 0xca8088 (528 bytes: 12 entries, up to the next global at 0xca8298); the line col points of ProcessColModels, 0x6db786 reads the first 4
float gWheelSinkOffset; // 0xca82a4 (name from use: never written, subtracted from the wheel sink depth)
unsigned short TOWTRUCK_HOIST_DOWN_LIMIT = 20000; // 0x94a3f4 tow arm: the 20000 end of its range; (Automobile .data order)
unsigned short gTowArmLowAngle = 10000; // 0x94a3f8 tow arm: lowest while towing
// --- effects ---
// --- 0x6d2c90: one axle ---
// --- 0x6d6d70: buoyancy ---
// --- slot 70 (0x6de250): suspension springs ---
float ROLL_ONTO_WHEELS_FORCE = 0.0025f; // 0x94a428 (Automobile .data order)
// --- slot 56 (0x6d5600): collision damage ---
float FRONT_DAMAGE_MAG_MIN_BONNET = 0.3f; // 0x94a408 (Automobile .data order)
float FRONT_DAMAGE_MAG_MIN_WSCREEN = 0.2f; // 0x94a40c (Automobile .data order)
float FRONT_DAMAGE_MAG_MIN_WING = 0.35f; // 0x94a410 (Automobile .data order)
float gCopCarRoofHitMinImpulse = 0.1f; // 0x94a4f0 (name from use)
float gCopCarRoofHitNormalLimit = 0.4f; // 0x94a4f4 (name from use)

// --- 0x6d7f30 / 0x6d84f0: doors and wheels of PreRender (0x6d8e40) ---
float gOpenDoorPosShift = 0.05f; // 0x94a4f8 (name from use: shift of an open front door's position)
float gBigRearWheelSize = 1.7f; // 0x94a500 (name from use: model 0x214 rear wheel size)
float gBigRearWheelPosScale = 0.45f; // 0x94a4fc (name from use: model 0x214 rear wheel height factor)
// --- slot 17 (0x6d8e40): PreRender ---
float TOWTRUCK_ROT_ANGLE = 0.4f; // 0x94a3fc (Automobile .data order)
float gMoveSpeedPerKmh = 0.00555556f; // 0x94a43c (name from use: 1 / 180, move speed to km/h)
float TOWTRUCK_WIRE_LENGTH = 1.0f; // 0x94a400 (Automobile .data order)
float gMiscTiltSmoothing = 0.95f; // 0x94a514 (name from use: per-step blend of m_fDoomVerticalRotation)
float gMiscTiltLimit = 0.5235988f; // 0x94a518 (name from use: 30 degrees, cap of the tilt)
int gSuspensionMiscNodes4[4] = {20, 22, 21, 23}; // 0x94a504 frame nodes (0x238 / 0x1b2) (name from use: frame nodes moved with the 4 suspension lines (models 0x238 / 0x1b2))
int gSuspensionMiscNodes3[3] = {21, 0, 22}; // 0x94a51c frame nodes (0x1a8) (name from use: frame nodes moved with the suspension lines (model 0x1a8))
float g_94a528 = 0.2f; // 0x94a528 (max suspension depth; read from a writable global in the original, never written)
float g_94a52c = 0.1f; // 0x94a52c (the original reads this threshold from a writable global; never written)
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
float gTractionBase_Automobile = 0.0004f; // 0x94a438 (this unit's copy of a header constant, 0.0004 (header and original name unknown))
// 0x89c580 target: ??__EgTractionScale_Automobile@@YAXXZ
float gTractionScale_Automobile = gTractionBase_Automobile * 10.0; // 0xca8084 (this unit's copy: base * 10, used as the traction scale)
CVector vecTURRET_CENTRE = CVector(0.0f, -1.394f, 2.296f); // 0x94a458 (vecTURBAR = vecBARREL_END - vecTURRET_CENTRE)
CVector vecBARREL_END = CVector(0.0f, 2.95f, 2.97f); // 0x94a464
// 0x89c5a0 target: ??__EvecTURBAR@@YAXXZ
CVector vecTURBAR = CVector(vecBARREL_END.x - vecTURRET_CENTRE.x, vecBARREL_END.y - vecTURRET_CENTRE.y, // 0xca8298
                            vecBARREL_END.z - vecTURRET_CENTRE.z);
float fBurstForceMult = 0.03f; // 0x94a420 (Automobile .data order)
unsigned int TIGER_GUNFIRE_RATE = 60; // 0x94a424 (Automobile .data order)
CVector PACKER_COL_PIVOT = CVector(0.0f, 0.0f, 2.0f); // 0x94a440 (used for model 0x1bb; 0x6cfb88 copies the three dwords)
CVector TIGER_GUN_POS = CVector(0.0f, 0.5f, 0.2f); // 0x94a470 (gun offset, used with TIGER_GUNFIRE_RATE; 0x6dcf68 copies the three dwords)
float gForkliftCollisionForceMult = 2.0f; // 0x94a4b8 (name from use: force scale of the moving collision of model 0x212)
float gRearSteerReturnRate = 0.9f; // 0x94a530 (name from use: decay of m_f2ndSteerAngle)
float gRearSteerSmoothing = 0.9f; // 0x94a534 (name from use: blend of m_f2ndSteerAngle toward the steer angle)
float gSteerInputSquared; // 0xca82a8 (name from use: signed square of m_fRawSteerAngle)
typedef int (*RSGet_6d0)(int, void*);

// 0x6cfd20
float CAutomobile::GetMovingCollisionOffset() {
    if (m_wMiscComponentAngle) {
        if (m_modelIndex == 406 && m_aCarNodes[22]) {
            return (m_wMiscComponentAngle * CMonsterTruck::DUMPER_COL_ANGLEMULT);
        }
        if (m_modelIndex == 443) {
            return (float)(m_wMiscComponentAngle * -9.999999747378752e-05);
        }
        if (m_modelIndex == 486 && m_aCarNodes[20]) {
            return (float)(m_wMiscComponentAngle * 0.00019999999494757503);
        }
        if (m_modelIndex == 592 && m_aCarNodes[24]) {
            return (m_wMiscComponentAngle * CPlane::ANDROM_COL_ANGLE_MULT);
        }
        if (m_modelIndex == 530) {
            return (float)(m_wMiscComponentAngle * 0.0006000000284984708);
        }
    }
    return 0.0f;
}

// 0x6cfe00
void CAutomobile::GetComponentWorldPosition(int component, CVector* out) {
    RwFrame* frame = m_aCarNodes[component];
    if (frame) {
        CVector position = ((CMatrix*)RwFrameGetLTM(((void*)frame)))->pos;
        *out = position;
    }
}

// 0x6cfe40
bool CAutomobile::IsComponentPresent(int component) {
    if (m_aCarNodes[component] != 0)
        return true;
    return false;
}

// 0x6cfe60
float CAutomobile::GetDooorAngleOpenRatio(int a0) { return m_doors[a0].GetAngleOpenRatio(); }

// 0x6cfe80
bool CAutomobile::IsDoorReady(int door) {
    if (m_doors[door].IsClosed() || IsDoorMissing(door))
        return true;
    return false;
}

// 0x6cfec0
bool CAutomobile::IsDoorFullyOpen(int door) {
    if (m_doors[door].IsFullyOpen() || IsDoorMissing(door))
        return true;
    return false;
}

// 0x6cff00
bool CAutomobile::IsDoorClosed(int a0) { return m_doors[a0].IsClosed() ? true : false; }

// 0x6cff20
bool CAutomobile::IsDoorMissing(int a0) { return (unsigned char)m_damageManager.GetDoorStatus(a0) == 4 ? true : false; }

// 0x6cff40
bool CAutomobile::IsOpenTopCar() {
    if ((m_modelIndex == 0x1e0 && this->m_anExtras[0] && this->m_anExtras[1]) || (m_modelIndex == 0x1b7 && this->m_anExtras[0] && this->m_anExtras[1]))
        return true;
    return false;
}

// 0x6d0050
void CAutomobile::SetHeliOrientation(float a0) { m_fForcedOrientation = a0; }

// 0x6d0060
void CAutomobile::ClearHeliOrientation() { m_fForcedOrientation = -1.0f; }

// 0x6d0590
RpMaterial* ClearMatFXCallback(RpMaterial* a0) { // a material callback (RpMaterialCallBack; the data argument is unused)
    RpMatFXMaterialSetEffects(a0, 0);
    return a0;
}

// the vehicle pushed out of collisions (up to 5 steps back along its move) or only tested
// 0x6d05d0
void CAutomobile::ProcessControlCollisionCheck(int applyVelocity) {
    CMatrix saved = GetMatrixRef();
    m_flags &= ~0x10;
    SkipPhysics();
    m_physicalFlags &= 0xffff6fff;
    this->m_movedDistance = 0.0f;
    for (int i = 0; i < 4; ++i)
        m_fWheelsSuspensionCompression[i] = 1.0f;
    if ((char)applyVelocity) {
        ApplyMoveSpeed();
        ApplyTurnSpeed();
        for (unsigned short i = 0; ProcessCollisionSectors() && i++ < 5;) {
            GetMatrixRef() = saved;
            ApplyMoveSpeed();
            ApplyTurnSpeed();
        }
    } else {
        unsigned char b = m_flags & 1;
        m_flags &= ~1;
        ProcessCollisionSectors();
        m_flagBits.bit0 = b; // bitfield store of the saved bit
    }
    m_flags = (m_flags & ~0x10) | 0x20;
}

// --- 0x6d0760: render ---
// RpAtomicRender of the frame's first atomic (the macro evaluates its argument twice)
#define RENDER_FIRST_6d0(frame) (((RpAtomic*)GetFirstObject(frame))->renderCallBack((RpAtomic*)GetFirstObject(frame)))

static inline float Max_6d0(float a, float b) { return a > b ? a : b; }

// 0x6d0760
void CAutomobile::Render() {
    this->m_nTimeTillWeNeedThisCar = gTimeMs + 3000;
    int saved = 1;
    gRwEngineInstance->dOpenDevice.fpRenderStateGet(0x1e, &saved);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0x1e, (void*)(intptr_t)1);
    if (gCheatActive[27]) {
        RENDER_FIRST_6d0(this->m_aCarNodes[4]);
        RENDER_FIRST_6d0(this->m_aCarNodes[7]);
        RENDER_FIRST_6d0(this->m_aCarNodes[2]);
        RENDER_FIRST_6d0(this->m_aCarNodes[5]);
        if (this->m_aCarNodes[3])
            RENDER_FIRST_6d0(this->m_aCarNodes[3]);
        if (this->m_aCarNodes[6])
            RENDER_FIRST_6d0(this->m_aCarNodes[6]);
    } else {
        CVehicle::Render();
    }
    if (m_modelIndex == 0x1b0) {
        // the tank: its wheel frame drawn once at each of 8 suspension lines (4..7 the left frame, 8..11 the right)
        CColData* col = GetColModel()->m_pColData;
        float r[12];
        r[4] = this->m_doors[4].m_openAngle;
        r[5] = this->m_doors[4].m_closedAngle;
        r[6] = this->m_doors[4].m_angle;
        r[7] = this->m_doors[4].m_prevAngle;
        r[8] = this->m_doors[5].m_openAngle;
        r[9] = this->m_doors[5].m_closedAngle;
        r[10] = this->m_doors[5].m_angle;
        r[11] = this->m_doors[5].m_prevAngle;
        for (int i = 4; i < 12; i++) {
            float t = Max_6d0(0.0f, r[i] - (this->m_aSuspensionLineLength[0] - this->m_aSuspensionSpringLength[0]) / this->m_aSuspensionLineLength[0]);
            const CColLine& line = col->m_pLines[i];
            CVector p = t * line.end + (1.0f - t) * line.start;
            if (i < 8) {
                p -= CVector(this->m_aCarNodes[7]->modelling.pos);
                RwMatrixTranslate(&this->m_aCarNodes[7]->modelling, &p, (RwOpCombineType)2);
                RwFrameUpdateObjects(this->m_aCarNodes[7]);
                RENDER_FIRST_6d0(this->m_aCarNodes[7]);
                p *= -1.0f;
                RwMatrixTranslate(&this->m_aCarNodes[7]->modelling, &p, (RwOpCombineType)2);
            } else {
                p -= CVector(this->m_aCarNodes[4]->modelling.pos);
                RwMatrixTranslate(&this->m_aCarNodes[4]->modelling, &p, (RwOpCombineType)2);
                RwFrameUpdateObjects(this->m_aCarNodes[4]);
                RENDER_FIRST_6d0(this->m_aCarNodes[4]);
                p *= -1.0f;
                RwMatrixTranslate(&this->m_aCarNodes[4]->modelling, &p, (RwOpCombineType)2);
            }
        }
    }
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0x1e, (void*)(intptr_t)saved);
    unsigned short id = m_modelIndex;
    if (id != 0x1b9 && id != 0xfffe && id != 0x1b0 && !(this->m_vehicleLowerFlagBytes[0] & 0x80) && GetVehicleAppearance() != 3) {
        if (this->m_nRenderLightsFlags & 1)
            ((CBike*)this)->RenderLights(0, m_matrix, 1);
        if (this->m_nRenderLightsFlags & 2)
            ((CBike*)this)->RenderLights(0, m_matrix, 0);
    }
}

// 0x6d0b50
void CAutomobile::CustomCarPlate_BeforeRenderingStart(CVehicleModelInfo* model) {
    RpMaterial* material = (RpMaterial*)model->m_pPlateMaterial;
    if (material) {
        pOldMatTexture = material->texture;
        ++pOldMatTexture->refCount;
        RpMaterialSetTexture(material, m_pCustomCarPlate);
    }
}

// 0x6d0b80
void CAutomobile::CustomCarPlate_AfterRenderingStop(CVehicleModelInfo* model) {
    if (model->m_pPlateMaterial) {
        RpMaterialSetTexture((RpMaterial *)((intptr_t)model->m_pPlateMaterial), pOldMatTexture);
        RwTextureDestroy(pOldMatTexture);
        pOldMatTexture = 0;
        return;
    }
}

// 0x6d0c80
void CAutomobile::RemoveRefsToVehicle(CEntity* a0) {
    if (this->m_apWheelCollisionEntity[0] == a0)
        this->m_apWheelCollisionEntity[0] = 0;
    if (this->m_apWheelCollisionEntity[1] == a0)
        this->m_apWheelCollisionEntity[1] = 0;
    if (this->m_apWheelCollisionEntity[2] == a0)
        this->m_apWheelCollisionEntity[2] = 0;
    if (this->m_apWheelCollisionEntity[3] == a0)
        this->m_apWheelCollisionEntity[3] = 0;
}

// 0x6d12b0
void CAutomobile::FixTyre(int wheel) {
    m_damageManager.SetWheelStatus(wheel, 0);
}

// 0x6d14b0
void CAutomobile::SetTaxiLight(char a0) { m_autoFlags = (m_autoFlags & ~1) | (a0 & 1); }

// 0x6d14d0
void SetAllTaxiLights(bool a0) { CAutomobile::m_sAllTaxiLights = a0; }

// the driver says something (speech 0x16) at random intervals (+0x519 a countdown, +0x514 a delay)
// 0x6d14e0
void CAutomobile::PlayCarHorn() {
    unsigned short h = this->m_nAlarmState;
    if ((h == 0 || h == 0xffff || (this->m_typeStatus & 0xf8) == 0x28) && !this->m_hornTimer) {
        if (this->m_nCarHornTimer) {
#ifdef GTA_PORT
            // Port: the delay between honks / remarks counted frames (docs/fps V8): it counts 30 fps ticks.
            if (Port30Tick())
#endif
            this->m_nCarHornTimer--;
        } else {
            unsigned char r = (rand() & 0x7f) - 106;
            this->m_nCarHornTimer = r;
            unsigned k = r & 7;
            if (k < 2) {
                this->m_hornTimer = 0x2d;
            } else if (k < 4) {
                if (this->m_driver && (this->m_autoPilot.m_nCarCtrlFlags & 1))
                    this->m_driver->Say(0x16, 0, 1.0f, 0, 0, 0);
                this->m_hornTimer = 0x2d;
            } else if (this->m_driver) {
                this->m_driver->Say(0x16, 0, 1.0f, 0, 0, 0);
            }
        }
    }
}

// 0x6d15a0
void CAutomobile::PlayHornIfNecessary() {
    if ((m_autoPilot.m_nCarCtrlFlags & 3) && !HasCarStoppedBecauseOfLight())
        PlayCarHorn();
}

// 0x6d15d0
bool CAutomobile::IsRoomForPedToLeaveCar(int a0, int a1) { return true; }

// doors 2 and 3 swung shut over 500 ms after the time at +0x870 (+0x874: close them at once)
// 0x6d15e0
void CAutomobile::SetBusDoorTimer(int time, char status) {
    if ((unsigned)time < 1000)
        time = 1000;
    if (status == 0)
        m_nBusDoorTimerStart = gTimeMs;
    else
        m_nBusDoorTimerStart = gTimeMs - 500;
    m_nBusDoorTimerEnd = m_nBusDoorTimerStart + time;
}

// 0x6d1620
void CAutomobile::ProcessAutoBusDoors() {
    unsigned t = this->m_nBusDoorTimerEnd;
    if (t > gTimeMs) {
        if (!t || gTimeMs <= t - 500)
            return;
        float a;
        if (!IsDoorMissing(2) && !(this->m_nGettingInFlags & 1)) {
            if (!IsDoorClosed(2)) {
                // (float) of the unsigned: `fadd DWORD` 2^32f, kept unrounded on the x87 stack
                a = (float)(1.0 - (float)(gTimeMs - this->m_nBusDoorTimerEnd + 500) / 500.0);
            } else {
                this->m_nBusDoorTimerEnd = gTimeMs;
                a = 0.0f;
            }
            OpenDoor(0, 0xa, 2, a, 1);
        }
        if (!IsDoorMissing(3) && !(this->m_nGettingInFlags & 4)) {
            if (!IsDoorClosed(3)) {
                // (float) of the unsigned: `fadd DWORD` 2^32f, kept unrounded on the x87 stack
                a = (float)(1.0 - (float)(gTimeMs - this->m_nBusDoorTimerEnd + 500) / 500.0);
            } else {
                this->m_nBusDoorTimerEnd = gTimeMs;
                a = 0.0f;
            }
            OpenDoor(0, 8, 3, a, 1);
        }
    } else if (this->m_nBusDoorTimerStart) {
        float zero = 0.0f;
        if (!IsDoorMissing(2) && !(this->m_nGettingInFlags & 1))
            OpenDoor(0, 0xa, 2, zero, 1);
        if (!IsDoorMissing(3) && !(this->m_nGettingInFlags & 4))
            OpenDoor(0, 8, 3, zero, 1);
        this->m_nBusDoorTimerStart = 0;
        this->m_nBusDoorTimerEnd = 0;
    }
}

// a jump when the player's pad asks for it (0x550910) and the car stands on its wheels
// 0x6d17f0
void CAutomobile::BoostJumpControl() {
    CPed* d = this->m_driver;
    if (!d || !d->IsPlayer() || !((CPlayerPed*)this->m_driver)->GetPad())
        return;
    if (!((CPlayerPed*)this->m_driver)->GetPad()->HornJustDown())
        return;
    // sic: the same wheel four times
    if (!(this->m_fWheelsSuspensionCompression[0] < 1.0f && this->m_fWheelsSuspensionCompression[0] < 1.0f && this->m_fWheelsSuspensionCompression[0] < 1.0f && this->m_fWheelsSuspensionCompression[0] < 1.0f))
        return;
    float k = m_mass * 0.15000000596046448;
    float z = 0.0 * k;
    CVector up;
    up.x = z;
    up.y = z;
    up.z = k;
    ApplyMoveForce(up);
    CMatrix* m = m_matrix;
    CVector point;
    point.x = m->up.x;
    point.y = m->up.y;
    point.z = m->up.z;
    float t = m_turnMass * 0.009999999776482582;
    CVector f;
    f.x = m->at.x * t;
    f.y = m->at.y * t;
    f.z = m->at.z * t;
    ApplyTurnForce(f, point);
}

// 0x6d1be0
void CAutomobile::StopNitroEffect() {
    if (m_exhaustNitroFxSystem[0]) {
        m_exhaustNitroFxSystem[0]->Kill();
        m_exhaustNitroFxSystem[0] = 0;
    }
    if (m_exhaustNitroFxSystem[1]) {
        m_exhaustNitroFxSystem[1]->Kill();
        m_exhaustNitroFxSystem[1] = 0;
        return;
    }
}

// nitro: n > 0 fills it (n shots), n < 0 empties it, 0 runs it (+0x8a4: 1 ready, < 0 burning, 0..1 recharging)
// 0x6d1c20
void CAutomobile::NitrousControl(int a0) {
    signed char n = (signed char)a0;
    CPad* pad = 0;
    if (!(m_typeStatus & 0xf8) && this->m_driver->IsPlayer())
        pad = ((CPlayerPed*)this->m_driver)->GetPad();
    if (n > 0) {
        this->m_nHandlingFlags |= 0x80000;
        this->m_fTireTemperature = 1.0f;
        this->m_nNitroBoosts = n;
    } else if (n < 0) {
        this->m_nHandlingFlags &= 0xfff7ffff;
        this->m_fTireTemperature = 1.0f;
        this->m_nNitroBoosts = 0;
    } else if (this->m_fTireTemperature == 1.0f && this->m_nNitroBoosts > 0) {
        if ((m_typeStatus & 0xf8) != 0x18 &&
            (!pad || !pad->GetCarGunFired() || pad->GetLookLeft() || pad->GetLookRight() || pad->GetLookBehindForCar()))
            goto killFx;
        {
            signed char c = this->m_nNitroBoosts;
            this->m_fTireTemperature = -1.0e-6f;
            if (c < 0x65)
                this->m_nNitroBoosts = c - 1;
        }
    } else if (this->m_fTireTemperature < 0.0f) {
        float v = this->m_fTireTemperature - gTimeStep * 0.0010000000474974513;
        this->m_fTireTemperature = v;
        if (v < -1.0f) {
            this->m_fTireTemperature = 1.0e-6f;
            if (!this->m_nNitroBoosts) {
                this->m_nHandlingFlags &= 0xfff7ffff;
                ((CVehicle*)this)->RemoveUpgrade(0xf);
                this->m_fTireTemperature = 1.0f;
            }
        }
        float gas = this->m_gasPedal;
        if (0.0f < gas)
            DoNitroEffect(fabsf(gas) * 0.5 + 0.5);
        else
            DoNitroEffect(0.5f);
        return;
    } else {
        float x = 1.0f - this->m_gasPedal;
        if (x < 0.25)
            x = 0.25f;
        float v = gTimeStep * 0.0010000000474974513 * x + this->m_fTireTemperature;
        this->m_fTireTemperature = v;
        if (!(v <= 1.0f))
            this->m_fTireTemperature = 1.0f;
        DoNitroEffect((float)((1.0f - this->m_fTireTemperature) * 0.5));
        return;
    }
killFx:
    if (this->m_exhaustNitroFxSystem[0]) {
        this->m_exhaustNitroFxSystem[0]->Kill();
        this->m_exhaustNitroFxSystem[0] = 0;
    }
    if (this->m_exhaustNitroFxSystem[1]) {
        this->m_exhaustNitroFxSystem[1]->Kill();
        this->m_exhaustNitroFxSystem[1] = 0;
    }
}

// the tow truck's arm (+0x86c) moved by the player's pad; at the top, a vehicle whose tow bar is near the hitch
// gets hooked (slot 61 on it)
// 0x6d1ea0
void CAutomobile::TowTruckControl() {
    if ((m_typeStatus & 0xf8) || !this->m_driver || !this->m_driver->IsPlayer())
        return;
    CPad* p = ((CPlayerPed*)this->m_driver)->GetPad();
    if (!p)
        return;
    if (fabsf((float)p->GetCarGunUpDown()) > 10.0f) {
        int lim = 0;
        if (this->m_pVehicleBeingTowed)
            lim = gTowArmLowAngle;
        if ((double)p->GetCarGunUpDown() > 0.0) {
            float ts = gTimeStep;
            if (lim > (int)this->m_wMiscComponentAngle - (int)(p->GetCarGunUpDown() * 2.0 * ts))
                this->m_wMiscComponentAngle = (unsigned short)lim;
            else {
                short d = (short)(int)(p->GetCarGunUpDown() * 2.0 * ts);
                this->m_wMiscComponentAngle = this->m_wMiscComponentAngle - d;
            }
        } else if (this->m_wMiscComponentAngle < TOWTRUCK_HOIST_DOWN_LIMIT) {
            lim = TOWTRUCK_HOIST_DOWN_LIMIT;
            float ts = gTimeStep;
            if (lim < (int)this->m_wMiscComponentAngle - (int)(p->GetCarGunUpDown() * 6.0 * ts))
                this->m_wMiscComponentAngle = lim;
            else {
                short d = (short)(int)(p->GetCarGunUpDown() * 6.0 * ts);
                this->m_wMiscComponentAngle = this->m_wMiscComponentAngle - d;
            }
        }
    }
    if (this->m_wMiscComponentAngle != TOWTRUCK_HOIST_DOWN_LIMIT || this->m_pVehicleBeingTowed)
        return;
    CVector bar = CVector(0.0f, 0.0f, 0.0f), hitch = CVector(0.0f, 0.0f, 0.0f);
    if (!GetTowBarPos(&hitch, false, this))
        return;
    short n;
    CEntity* list[16];
    FindObjectsByPositionInRange(&hitch, 10.0f, 1, &n, 16, list, 0, 1, 0, 0, 0);
    for (short i = 0; i < n; i++) {
        CAutomobile* v = (CAutomobile*)list[i];
        if (v == this)
            continue;
        if (!v->GetTowHitchPos(&bar, true, this) || (v->m_vehicleFlagBytes[0] & 8))
            continue;
        CVector d;
        d.x = bar.x - hitch.x;
        d.y = bar.y - hitch.y;
        d.z = bar.z - hitch.z;
        if (d.Magnitude2D() < 0.5f && fabsf(d.z) < 1.0f) {
            v->SetTowLink(this, 0);
            this->m_wMiscComponentAngle += 0xff9c; // -100
            return;
        }
    }
}

// name from behaviour: returns its third argument; no caller found in src/
// 0x6d2200
int CAutomobile::DeadReturnThirdArg(int a0, int a1, int a2) { return a2; }

// 0x6d2210
void CAutomobile::PopBootUsingPhysics() {
    CDamageManager* damage = &m_damageManager;
    switch (damage->GetDoorStatus(1)) {
        case 0:
            damage->SetDoorStatus(1, 1);
            // Fall through to advance the door state again.
        case 2:
            damage->SetDoorStatus(1, 3);
            this->m_doors[1].m_angVel = -2.0f;
            return;
        default:
            this->m_doors[1].m_angVel = -2.0f;
            return;
    }
}

// per wheel: the suspension compression (+0x7d4) jolted: full for a missing wheel, random bumps for a burst
// tyre, bumpiness on surface class 4 (handling flags 0x100000 / 0x200000 soften it, model 0x1b0 exempt), and
// the bumps of surface 0xb2 at the wheel's rotation period
// 0x6d2550
void CAutomobile::DoBurstAndSoftGroundRatios() {
    CVehicleModelInfo* mi = (CVehicleModelInfo*)gModelInfos[m_modelIndex];
    CMatrixLink* m = m_matrix;
    float speed = fabs(m_vecMoveSpeed.x * m->up.x + m_vecMoveSpeed.y * m->up.y + m_vecMoveSpeed.z * m->up.z);
    for (int i = 0; i < 4; i++) {
        float* comp = &this->m_fWheelsSuspensionCompression[i];
        float len1 = this->m_aSuspensionLineLength[i];
        CDamageManager* dm = &m_damageManager;
        if (dm->GetWheelStatus(i) == 2) {
            *comp = 1.0f;
        } else if (dm->GetWheelStatus(i) == 1) {
            float r = (rand() & 0xffff) * 3.0517578125e-05;
            if ((int)(r * ((unsigned short)(speed * 40.0) + 98)) < 100) {
                *comp = (this->m_aSuspensionLineLength[i] - this->m_aSuspensionSpringLength[i]) * 0.25 / this->m_aSuspensionLineLength[i] + *comp;
                if (*comp > 1.0f)
                    *comp = 1.0f;
            }
        } else if (*comp < 1.0f && gSurfaceInfos.GetAdhesionGroup(this->m_wheelColPoint[i].surfaceB) == CSurfaceEntry::ADHESION_SAND && m_modelIndex != 0x1b0) {
            float k = 0.3f;
            unsigned f = this->m_nHandlingFlags;
            if (f & 0x200000)
                k = 0.15f;
            else if (f & 0x100000)
                k = 0.2f;
            float b = 1.0 - speed * 0.699999988079071 / 0.30000001192092896 - gWetRoads * 0.699999988079071;
            if (b < 0.4000000059604645)
                b = 0.4000000059604645;
            *comp = (this->m_aSuspensionLineLength[i] - this->m_aSuspensionSpringLength[i]) * (k * b) / this->m_aSuspensionLineLength[i] + *comp;
            if (*comp > 1.0f)
                *comp = 1.0f;
        } else if (*comp < 1.0f && this->m_wheelColPoint[i].surfaceB == 0xb2) {
            float rad = (i == 0 || i == 2) ? mi->m_fWheelSizeFront : mi->m_fWheelSizeRear;
            float per = 1.5 / (rad * 0.5);
            if (speed > 0.3f)
                per = speed / 0.30000001192092896 * per;
            float rot = this->m_wheelRotation[i];
            float x = rot / per;
            float a = x - floor(x);
            float ws = this->m_wheelSpeed[i];
            float y = (gTimeStep * ws + rot) / per;
            float c = y - floor(y);
            if ((ws > 0.0f && c < a) || (ws < 0.0f && a < c)) {
                float n = *comp - (this->m_aSuspensionLineLength[i] - this->m_aSuspensionSpringLength[i]) * 0.30000001192092896 / this->m_aSuspensionLineLength[i];
                if (n <= 0.20000000298023224)
                    n = 0.2f;
                *comp = n;
            }
        }
    }
}

// drag on soft ground (surface class 4: sand, ...) or on surface 0xb2: the horizontal speed slowed
// 0x6d2890
void CAutomobile::DoSoftGroundResistance(int* flags) {
    // the original unrolls the four wheel checks (surfaces 0x747, 0x773, 0x79f, 0x7cb)
    bool soft = (
        this->m_fWheelsSuspensionCompression[0] < 1.0f && \
        gSurfaceInfos.GetAdhesionGroup(this->m_wheelColPoint[0].surfaceB) == CSurfaceEntry::ADHESION_SAND) || \
        (
            this->m_fWheelsSuspensionCompression[1] < 1.0f && \
            gSurfaceInfos.GetAdhesionGroup(this->m_wheelColPoint[1].surfaceB) == CSurfaceEntry::ADHESION_SAND
        ) || (
            this->m_fWheelsSuspensionCompression[2] < 1.0f && \
            gSurfaceInfos.GetAdhesionGroup(this->m_wheelColPoint[2].surfaceB) == CSurfaceEntry::ADHESION_SAND
        ) || (
            this->m_fWheelsSuspensionCompression[3] < 1.0f && \
            gSurfaceInfos.GetAdhesionGroup(this->m_wheelColPoint[3].surfaceB) == CSurfaceEntry::ADHESION_SAND
        );
    short m = m_modelIndex;
    if (soft) {
        if (m == 0x1b9 || m == 0x1b0)
            return;
        CMatrix* mt = m_matrix;
        float d = mt->at.y * m_vecMoveSpeed.y + m_vecMoveSpeed.x * mt->at.x + mt->at.z * m_vecMoveSpeed.z;
        CVector h;
        h.x = m_vecMoveSpeed.x - mt->at.x * d;
        h.y = m_vecMoveSpeed.y - mt->at.y * d;
        h.z = m_vecMoveSpeed.z - mt->at.z * d;
        float sq = h.x * h.x + h.y * h.y + h.z * h.z;
        float k;
        if (0.09f < sq) {
            float sp = sqrtf(sq);
            float inv = 1.0f / sp;
            h.x = h.x * 0.3f * inv;
            h.y = h.y * 0.3f * inv;
            h.z = h.z * 0.3f * inv;
            float v = 1.0f - (sp + sp);
            k = (0.2f <= v ? v : 0.2f) * 0.004999999888241291;
        } else {
            this->m_autoFlags |= 0x40;
            k = 0.005f;
        }
        if (this->m_nHandlingFlags & 0x200000)
            k = 0.3f * k;
        else if (this->m_nHandlingFlags & 0x100000)
            k = k * 0.6000000238418579;
        if (0.2f < gWetRoads)
            k = (1.2000000476837158 - gWetRoads) * k;
        k = m_mass * -k * gTimeStep;
        CVector f;
        f.x = h.x * k;
        f.y = h.y * k;
        f.z = h.z * k;
        ApplyMoveForce(f);
        *flags |= 8;
        return;
    }
    bool b2 = (this->m_fWheelsSuspensionCompression[0] < 1.0f && this->m_wheelColPoint[0].surfaceB == 0xb2) || (this->m_fWheelsSuspensionCompression[1] < 1.0f && this->m_wheelColPoint[1].surfaceB == 0xb2) || (this->m_fWheelsSuspensionCompression[2] < 1.0f && this->m_wheelColPoint[2].surfaceB == 0xb2) || (this->m_fWheelsSuspensionCompression[3] < 1.0f && this->m_wheelColPoint[3].surfaceB == 0xb2);
    if (!b2 || m == 0x1b9 || m == 0x1b0)
        return;
    CMatrix* mt = m_matrix;
    float d = mt->at.y * m_vecMoveSpeed.y + mt->at.x * m_vecMoveSpeed.x + mt->at.z * m_vecMoveSpeed.z;
    CVector h;
    h.x = m_vecMoveSpeed.x - mt->at.x * d;
    h.y = m_vecMoveSpeed.y - mt->at.y * d;
    h.z = m_vecMoveSpeed.z - mt->at.z * d;
    float k = m_mass * -CVehicle::ms_fRailTrackResistance * gTimeStep;
    CVector f;
    f.x = h.x * k;
    f.y = h.y * k;
    f.z = h.z * k;
    ApplyMoveForce(f);
}

// one axle (front: wheels 0 and 2, rear: 1 and 3): drive, brake and steering forces through 0x710d00 per wheel on the
// ground, the handbrake, and the spin of wheels in the air

// 0x6d2c90
void CAutomobile::ProcessCarWheelPair(int w1, int w2, float steer, CVector* speeds, CVector* points, float traction,
                              float accel, float brake, char front) {
    unsigned char hid = this->m_pHandling->m_nVehicleId;
    char driven = 0;
    // 0x6cde50 / 0x6cde70 on the handling manager: drive type not 'R' / not 'F'
    if (front) {
        if (gHandlingMgr.HasFrontWheelDrive(hid))
            driven = 1;
    } else if (gHandlingMgr.HasRearWheelDrive(hid)) {
        driven = 1;
    }
    float bias = this->m_pHandling->m_fSuspensionBiasBetweenFrontAndRear * 2.0;
    if (!front)
        bias = 2.0 - bias;
    if (!front) {
        if (((this->m_vehicleFlagBytes[0] >> 5) & 1) && !(this->m_nHandlingFlags & 0x40)) {
            brake = 20000.0f;
        } else if (driven && this->m_doingBurnout) {
            brake = 0.0f;
            traction = 0.0f;
            double f = -0.002f * m_turnMass;
            float q = (float)(3000.0 / m_turnMass);
            float s = (float)(Min(1.0f, q) * f);
#ifdef GTA_PORT
            // Port: the burnout yaw impulse was applied per frame, with no time step (docs/fps V6).
            s *= PortK();
#endif
            CVector force = (this->m_steerAngle * s) * m_matrix->right;
            ApplyTurnForce(points[w1], force); // sic: argument order as the original
        } else if (!(this->m_nHandlingFlags & 0x80000) && gHandlingMgr.HasRearWheelDrive(hid)) { // 0x6cde70: drive type != 'F'
            traction = traction * this->m_fTireTemperature;
        }
    }
    if (this->m_WheelCounts[w1] > 0.0 || this->m_WheelCounts[w2] > 0.0) {
        char haveSteer = 0;
        float sn = 0.0f, cs = 0.0f;
        if (steer > -100.0) {
            haveSteer = 1;
            sn = Sin(steer);
            cs = Cos(steer);
        }
        unsigned char st = m_typeStatus >> 3;
        char fixed = st != 0 && st != 8 && (this->m_nHandlingFlags & 8);
        tHandlingData* hd = this->m_pHandling;
        float brakeBias, tracBias;
        if (front) {
            brakeBias = fixed ? 1.0 : hd->m_fBrakeBias * 2.0;
            tracBias = fixed ? 1.0 : hd->m_fTractionBias * 2.0;
        } else {
            brakeBias = fixed ? 1.0 : 2.0 - hd->m_fBrakeBias * 2.0;
            tracBias = fixed ? 1.0 : 2.0 - hd->m_fTractionBias * 2.0;
        }
        for (int k = 0; k < 2; k++) {
            int w = k == 0 ? w1 : w2;
            if (!(this->m_WheelCounts[w] > 0.0))
                continue;
            float thrust = driven ? accel : 0.0f;
            CColPoint* cp = &this->m_wheelColPoint[w];
            CVector* n = &cp->normal;
            CVector fwd = m_matrix->up;
            float d = DotProduct(fwd, *n);
            fwd -= d * *n;
            fwd.Normalise();
            CVector right, tmp;
            right = (tmp = CrossProduct(fwd, *n));
            right.Normalise();
            if (haveSteer && (k == 1 || m_modelIndex != 0x208)) {
                CVector nf = cs * fwd - sn * right;
                right = sn * fwd + cs * right;
                fwd = nf;
            }
            cp->surfaceA = 0x3c;
            float adh = gSurfaceInfos.GetAdhesiveLimit(cp) * traction;
            if (!(m_typeStatus & 0xf8)) {
                unsigned char sb = cp->surfaceB;
                adh = gSurfaceInfos.GetWetMultiplier(sb) * adh;
                float c = (1.0f - this->m_fWheelsSuspensionCompression[w]) * 4.0 * this->m_pHandling->m_fSuspensionForceLevel * bias;
                adh = Min(c, 2.0f) * adh;
                if ((this->m_nHandlingFlags & 0x200000) && gSurfaceInfos.GetAdhesionGroup(sb) > CSurfaceEntry::ADHESION_ROAD)
                    adh = adh * 1.399999976158142;
                else if ((this->m_nHandlingFlags & 0x100000) && gSurfaceInfos.GetAdhesionGroup(sb) > CSurfaceEntry::ADHESION_ROAD)
                    adh = adh * 1.149999976158142;
            }
            int state = this->m_WheelStates[w];
            CVehicle* vw = this;
            if (m_damageManager.GetWheelStatus(w) == 1)
                vw->ProcessWheel(&fwd, &right, &speeds[w], &points[w], this->m_nNumContactWheels, thrust, brake * brakeBias,
                                adh * this->m_damageManager.m_fWheelDamageEffect * tracBias, (unsigned char)w, &this->m_fWheelBurnoutSpeed[w], &state, 1);
            else
                vw->ProcessWheel(&fwd, &right, &speeds[w], &points[w], this->m_nNumContactWheels, thrust, brake * brakeBias,
                                adh * tracBias, (unsigned char)w, &this->m_fWheelBurnoutSpeed[w], &state, 0);
            if (!driven || 0.0 <= this->m_gasPedal || state != 1)
                this->m_WheelStates[w] = state;
            else
                this->m_WheelStates[w] = 0;
        }
    }
    if (!front && !(this->m_nHandlingFlags & 0x80000)) {
        if (this->m_doingBurnout && driven && (this->m_WheelStates[1] == 1 || this->m_WheelStates[3] == 1)) {
            this->m_fTireTemperature = GetTimeStepOutOfLine() * 0.0010000000474974513 + this->m_fTireTemperature;
            if (3.0 < this->m_fTireTemperature)
                this->m_fTireTemperature = 3.0f;
        } else if (1.0 < this->m_fTireTemperature) {
            float h = this->m_fTireTemperature;
            this->m_fTireTemperature = (float)(1.0 + PowOutOfLine(0.995f, GetTimeStepOutOfLine()) * (h - 1.0));
        }
    }
    if (!(this->m_pHandling->m_nModelFlags & 0x2000000)) {
        for (int k = 0; k < 2; k++) {
            int w = k == 0 ? w1 : w2;
            if (!(this->m_WheelCounts[w] <= 0.0))
                continue;
            float* spin = &this->m_wheelSpeed[w];
#ifdef GTA_PORT
            // Port: wheels in the air spun down / up by fixed steps per frame (docs/fps V25): steps of a 30 fps frame.
            const float portK = PortK();
            if (!driven || accel == 0.0f) {
                *spin = portK == 1.0f ? *spin * 0.949999988079071 : *spin * powf(0.95f, portK);
            } else if (accel <= 0.0) {
                if (-1.0 < *spin)
                    *spin = *spin + 0.05000000074505806 * portK;
            } else if (*spin < 1.0) {
                *spin = *spin - 0.1f * portK;
            }
#else
            if (!driven || accel == 0.0f) {
                *spin = *spin * 0.949999988079071;
            } else if (accel <= 0.0) {
                if (-1.0 < *spin)
                    *spin = *spin + 0.05000000074505806;
            } else if (*spin < 1.0) {
                *spin = *spin - 0.1f;
            }
#endif
            this->m_wheelRotation[w] = GetTimeStepOutOfLine() * *spin + this->m_wheelRotation[w];
        }
    }
}

// the front / rear wheel size scaled by the handling's wheel-size flags (+0x38c), model 0x23b x 1.5
// 0x6d3ef0
float CAutomobile::GetCarPitch() {
    CMatrix* matrix = m_matrix;
    float flat = (matrix->up.x * matrix->up.x + matrix->up.y * matrix->up.y);
    flat = sqrt(flat);
    if (matrix->at.z < 0.0f)
        flat = (float)(flat * -1.0);
    return atan2(matrix->up.z, flat);
}

// 0x6d3e80
float CAutomobile::GetCarRoll() {
    CMatrix* matrix = m_matrix;
    float flat = (matrix->right.x * matrix->right.x + matrix->right.y * matrix->right.y);
    flat = sqrt(flat);
    if (matrix->at.z < 0.0f)
        flat = (float)(flat * -1.0);
    float radians = atan2(matrix->right.z, flat);
    return (float)(radians * 180.0 / 3.1415927410125732);
}

// 0x6d3f50
float CAutomobile::FindWheelWidth(int a0) {
    short id = m_modelIndex;
    CVehicleModelInfo* mi = (CVehicleModelInfo*)gModelInfos[id];
    float s = !(char)a0 ? mi->m_fWheelSizeFront : mi->m_fWheelSizeRear;
    s = s / 0.699999988079071 * 0.25;
    if ((char)a0) {
        if (this->m_nHandlingFlags & 0xf000) {
            if (this->m_nHandlingFlags & 0x1000)
                s = s * 0.6499999761581421;
            else if (this->m_nHandlingFlags & 0x2000)
                s = s * 0.800000011920929;
            else if (this->m_nHandlingFlags & 0x4000)
                s = s * 1.100000023841858;
            else if (this->m_nHandlingFlags & 0x8000)
                s = s * 1.25;
        }
    } else {
        if (this->m_nHandlingFlags & 0xf00) {
            if (this->m_nHandlingFlags & 0x100)
                s = s * 0.6499999761581421;
            else if (this->m_nHandlingFlags & 0x200)
                s = s * 0.800000011920929;
            else if (this->m_nHandlingFlags & 0x400)
                s = s * 1.100000023841858;
            else if (this->m_nHandlingFlags & 0x800)
                s = s * 1.25;
        }
    }
    if (id == 0x23b)
        s = s * 1.5;
    return s;
}

// in the air: no wheel touching and moving (flag 0x2000: always; 0x100: never)
// 0x6d4060
bool CAutomobile::IsInAir() {
    if (m_physicalFlags & 0x2000)
        return true;
    if (m_physicalFlags & 0x100)
        return false;
    if (this->m_fWheelsSuspensionCompression[0] < 1.0f || this->m_fWheelsSuspensionCompression[1] < 1.0f || this->m_fWheelsSuspensionCompression[2] < 1.0f || this->m_fWheelsSuspensionCompression[3] < 1.0f)
        return false;
    if (m_vecMoveSpeed.x != 0.0f || m_vecMoveSpeed.y != 0.0f)
        return true;
    if (m_vecMoveSpeed.z == 0.0f)
        return false;
    return true;
}

// the effects at +0x57c, +0x978, +0x97c killed, the audio entity destroyed, then ~CVehicle
// 0x6d40e0
CAutomobile::~CAutomobile() {
    if (m_pFireParticle) {
        m_pFireParticle->Kill();
        m_pFireParticle = 0;
    }
    if (this->m_exhaustNitroFxSystem[0]) {
        this->m_exhaustNitroFxSystem[0]->Kill();
        this->m_exhaustNitroFxSystem[0] = 0;
    }
    if (this->m_exhaustNitroFxSystem[1]) {
        this->m_exhaustNitroFxSystem[1]->Kill();
        this->m_exhaustNitroFxSystem[1] = 0;
    }
    GetVehicleAudio().Terminate();
}

// 0x6d4180
void* CVehicle::GetRideAnimData() { return 0; }

// 0x6d4190
void CVehicle::MarkForRemoval() {}

// 0x6d41a0
int CAutomobile::GetNumContactWheels() { return this->m_nNumContactWheels; }

// 0x6d41b0
float CAutomobile::GetHeightAboveRoad() { return this->m_fFrontHeightAboveRoad; }

// 0x6d4270
bool CAutomobile::IsDoorReadyU32(int component) {
    bool result = false;
    switch (component) {
        case 10: return IsDoorReady(2);
        case 8: return IsDoorReady(3);
        case 11: return IsDoorReady(4);
        case 9: return IsDoorReady(5);
        case 18: result = true; break;
    }
    return result;
}

// 0x6d4390
bool CAutomobile::IsDoorClosedU32(int a0) {
    bool r = false;
    switch (a0) {
        case 10: r = IsDoorClosed(2); break;
        case 8: r = IsDoorClosed(3); break;
        case 11: r = IsDoorClosed(4); break;
        case 9: r = IsDoorClosed(5); break;
        case 18: r = false; break;
    }
    return r;
}

// 0x6d4420
bool CAutomobile::IsDoorMissingU32(int a0) {
    bool r = false;
    switch (a0) {
        case 10: return IsDoorMissing(2);
        case 8: return IsDoorMissing(3);
        case 11: return IsDoorMissing(4);
        case 9: return IsDoorMissing(5);
        case 18: r = true; break;
    }
    return r;
}

// 0x6d44b0
void CAutomobile::SetModelIndex(int model) {
    CVehicle::SetModelIndex(model);
    this->SetupModelNodes();
}

// the suspension lines of the col model (allocated here the first time), their lengths and the
// ride height (+0x898 / +0x89c); the bounding sphere grown to cover the box; low spheres lifted
// 0x6d44d0
void CAutomobile::SetupSuspensionLines() {
    CVehicleModelInfo* mi = (CVehicleModelInfo*)gModelInfos[m_modelIndex];
    CColModel* col = GetColModel();
    CColData* data = col->m_pColData;
    bool allocated = false;
    if (!data->m_pLines) {
        data->m_nNoOfLines = m_modelIndex == 0x1b0 ? 12 : 4;
        data->m_pLines = (CColLine*)RwMalloc(data->m_nNoOfLines * sizeof(CColLine), 0);
        allocated = true;
    }
    tHandlingData* hd = this->m_pHandling;
    for (short i = 0; i < 4; i++) {
        CVector pos;
        mi->GetWheelPosn(i, &pos, 0);
        if (this->m_nVehicleSubType == 2) {
            if (pos.x > 0.0f)
                pos.x = (float)(pos.x + 0.15000000596046448);
            else
                pos.x = (float)(pos.x - 0.15000000596046448);
        }
        m_wheelPosition[i] = pos.z;
        hd = this->m_pHandling;
        pos.z = pos.z + hd->m_fSuspensionUpperLimit;
        CColLine* l = data->m_pLines + i;
        l->start = pos;
        float scale = (i == 0 || i == 2) ? mi->m_fWheelSizeFront : mi->m_fWheelSizeRear;
        hd = this->m_pHandling;
        pos.z = (hd->m_fSuspensionLowerLimit - hd->m_fSuspensionUpperLimit) - scale * 0.5 + pos.z;
        l->end = pos;
        hd = this->m_pHandling;
        m_aSuspensionSpringLength[i] = hd->m_fSuspensionUpperLimit - hd->m_fSuspensionLowerLimit;
        m_aSuspensionLineLength[i] = l->start.z - l->end.z;
    }
    if (GetVehicleAppearance() != 5)
        GetVehicleAppearance(); // sic: both results unused
    CColLine* lines = data->m_pLines;
    hd = this->m_pHandling;
    float bias = hd->m_fSuspensionForceLevel * 4.0;
    float x = (1.0f - 1.0f / bias) * this->m_aSuspensionSpringLength[0];
    float s40 = mi->m_fWheelSizeFront;
    this->m_fFrontHeightAboveRoad = (x - lines[0].start.z) + s40 * 0.5;
    float y = (1.0f - 1.0f / (hd->m_fSuspensionForceLevel * 4.0)) * this->m_aSuspensionSpringLength[3];
    float s44 = mi->m_fWheelSizeRear;
    this->m_fRearHeightAboveRoad = (y - lines[3].start.z) + s44 * 0.5;
    for (short i = 0; i < 4; i++) {
        float sc = (i == 0 || i == 2) ? mi->m_fWheelSizeFront : mi->m_fWheelSizeRear;
        m_wheelPosition[i] = sc * 0.5 - this->m_fFrontHeightAboveRoad;
    }
    CVector* mn = (CVector*)col;
    CVector* mx = &col->m_vecMax;
    if (mn->z > lines[0].end.z)
        mn->z = lines[0].end.z;
    float r1 = sqrtf(mn->x * mn->x + mn->y * mn->y + mn->z * mn->z);
    float r2 = sqrtf(mx->x * mx->x + mx->y * mx->y + mx->z * mx->z);
    float r = r2 < r1 ? r1 : sqrtf(mx->x * mx->x + mx->y * mx->y + mx->z * mx->z);
    if (r > col->m_boundSphere.m_radius)
        col->m_boundSphere.m_radius = r;
    if (m_modelIndex == 0x1b9) {
        col->m_boundSphere.m_radius = 2.0f;
        for (short i = 0; i < data->m_nNumSpheres; i++)
            data->m_pSpheres[i].m_radius = 0.3f;
    }
    if ((this->m_pHandling->m_nModelFlags & 0x40000000) && allocated) {
        float t = m_modelIndex == 0x23b ? 0.12f : 0.25f;
        float d = t - this->m_fFrontHeightAboveRoad;
        for (int i = 0; i < data->m_nNumSpheres; i++) {
            CColSphere* sp = &data->m_pSpheres[i];
            float* sz = &sp->m_center.z;
            float* sr = &sp->m_radius;
            if (!(*sz - *sr < d))
                continue;
            if (*sr > 0.4000000059604645) {
                float v = *sz - d;
                *sr = v < 0.4000000059604645 ? 0.4f : v;
            }
            *sz = *sr + d;
        }
    }
    if (m_modelIndex == 0x1b0) {
        int k = 0;
        for (int base = 0; base < 4; base += 2) {
            for (int n = 1; n <= 4; n++) {
                float b = (float)n * 0.20000000298023224;
                float a = 1.0f - b;
                CColLine* L = data->m_pLines;
                k++;
                CColLine* o = &L[3 + k];
                o->start.x = L[base].start.x * a + L[base + 1].start.x * b;
                o->start.y = L[base].start.y * a + L[base + 1].start.y * b;
                o->start.z = L[base].start.z * a + L[base + 1].start.z * b;
                L = data->m_pLines;
                o = &L[3 + k];
                o->end.x = L[base].end.x * a + L[base + 1].end.x * b;
                o->end.y = L[base].end.y * a + L[base + 1].end.y * b;
                o->end.z = L[base].end.z * a + L[base + 1].end.z * b;
            }
        }
    }
}

// a door (a2) of the frame node a1 swung to the ratio a3 (a float); on opening / shutting the door
// status follows, with the sound (a4) and a quiet-sound event by the ped a0
// 0x6d4a20
void CAutomobile::OpenDoor(CPed* ped, int component, int door, float openRatio, bool playSound) {
    void* frame = this->m_aCarNodes[component];
    if (!frame)
        return;
    CMatrix m(&((RwFrame*)frame)->modelling, false);
    CVector pos = m.pos;
    float rot[3];
    rot[0] = rot[1] = rot[2] = 0.0f;
    CDoor* pDoor = &m_doors[door];
    bool wasShut = false;
    if (pDoor->IsClosed()) {
        RwFrameForAllObjects(this->m_aCarNodes[component], ClearAtomicFlagCB, (void *)(intptr_t)0x400);
        wasShut = true;
    }
    pDoor->Open(openRatio);
    if (wasShut) {
        float ang = m_doors[door].m_angle;
        float shut = m_doors[door].m_closedAngle;
        if (shut != ang) {
            RwFrameForAllObjects(this->m_aCarNodes[component], SetAtomicFlagCB, (void *)(intptr_t)0x400);
            if (playSound) {
                GetVehicleAudio().AddAudioEvent(door + 78, 0.0f);
                if (ped) {
                    CVector z;
                    z.x = z.y = z.z = 0.0f;
                    CEventSoundQuiet ev(ped, 60.0f, -1, &z);
                    ((CEventGroup*)GetEventGlobalGroup())->Add(&ev, false);
                }
            }
        }
    } else if (openRatio == 0.0f) {
        CDamageManager* dm = &m_damageManager;
        if (dm->GetDoorStatus(door) == 1)
            dm->SetDoorStatus(door, 0);
        else if (dm->GetDoorStatus(door) == 3)
            dm->SetDoorStatus(door, 2);
        if (playSound) {
            GetVehicleAudio().AddAudioEvent(door + 84, 0.0f);
            if (ped) {
                CVector z;
                z.x = z.y = z.z = 0.0f;
                CEventSoundQuiet ev(ped, 120.0f, -1, &z);
                ((CEventGroup*)GetEventGlobalGroup())->Add(&ev, false);
            }
        }
    }
    CDoor* d = &m_doors[door];
    float ang = d->m_angle;
    rot[d->m_axis] = ang;
    m.SetRotateXYZ(rot[0], rot[1], rot[2]);
    m.pos.x += pos.x;
    m.pos.y += pos.y;
    m.pos.z += pos.z;
    m.UpdateRW();
    m.~CMatrix();
}

// a hit at pos: sparks (unless weapon 0 / 0xe), smoke puffs, and debris in the car's first colour when fast
// 0x6d4cc0
void CAutomobile::dmgDrawCarCollidingParticles(CVector* pos, float imp, int weapon) {
    if (!IsOnScreen())
        return;
    int n = (int)imp;
    if (weapon != 0 && weapon != 0xe) {
        CVector dir = *(CVector*)(&m_vecMoveSpeed.x);
        float size = dir.NormaliseAndMag() * -10.0;
        CVector p = *pos;
        gFx.AddSparks(&p, &dir, size, (n / 10 + 4) & 0x3f, *(CVector*)(&m_vecMoveSpeed.x), 1, 0.3f, 1.0f);
    }
    CFxPrtMult mult(0.4f, 0.4f, 0.4f, 0.6f, 0.4f, 1.0f, 0.1f);
    CVector vel = CVector(0.0f, 0.0f, 0.0f);
    CVector* tp = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
    CVector rel;
    rel.x = pos->x - tp->x;
    rel.y = pos->y - tp->y;
    rel.z = pos->z - tp->z;
    CVector off;
    off.x = rel.x * 0.699999988079071;
    off.y = rel.y * 0.699999988079071;
    off.z = rel.z * 0.699999988079071;
    tp = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
    CVector p2;
    p2.y = tp->y + off.y;
    p2.z = tp->z + off.z;
    p2.x = tp->x + off.x;
    CVector step;
    step.x = gTimeStep * m_vecMoveSpeed.x;
    step.y = gTimeStep * m_vecMoveSpeed.y;
    step.z = gTimeStep * m_vecMoveSpeed.z;
    float sq = step.x * step.x + step.y * step.y + step.z * step.z;
    float len = sqrt(sq);
    int puffs = (int)(len * 4.0);
    if (puffs < 1)
        puffs = 1;
    for (int i = puffs; i > 0; i--)
        gFx.prt_smoke_huge->AddParticle(&p2, &vel, 0.0f, &mult, -1.0f, 1.2f, 0.6f, 0);
    if (((CVector*)(&m_vecMoveSpeed.x))->MagnitudeSqr() > 0.0625f) {
        unsigned c = gCarColours[this->m_nPrimaryColor];
        unsigned char rgba[4];
        *(unsigned*)rgba = c;
        rgba[0] = (unsigned char)(int)((c & 0xff) * m_fContactSurfaceBrightness);
        rgba[1] = (unsigned char)(int)((c >> 8 & 0xff) * m_fContactSurfaceBrightness);
        rgba[2] = (unsigned char)(int)((c >> 16 & 0xff) * m_fContactSurfaceBrightness);
        gFx.AddDebris(&p2, rgba, 0.06f, n / 100 + 1);
    }
}

// the engine fire below health 250, a damaged engine losing health, then 0x70b320
// 0x6d5000
void CAutomobile::ProcessCarOnFireAndExplode(char a0) {
    CDamageManager* dm = &m_damageManager;
    unsigned char engine = (unsigned char)dm->GetEngineStatus();
    int fire;
    if (this->m_fHealth < 250.0 && (m_typeStatus & 0xf8) != 0x28 && !(this->m_vehicleFlagBytes[3] & 0x40)) {
        fire = 0; // 1: "fire_car", 2: "fire_large"
        if (!m_pFireParticle && this->m_nVehicleSubType != 4 && this->m_nVehicleSubType != 3)
            fire = 1;
        if (this->m_nVehicleSubType != 4 && this->m_nVehicleSubType != 3) {
            float t = (float)GetTimeElapsedInMilliseconds() + this->m_fBurnTimer;
            this->m_fBurnTimer = t;
            if (t > 5000.0f)
                BlowUpCar(this->field_928, 0);
        } else {
            if (!this->m_fireParticleCounter)
                this->m_fireParticleCounter = IsInAir() ? 2 : 1;
            if (a0) {
                BlowUpCar(this->field_928, 0);
            } else {
                unsigned short m = m_modelIndex;
                bool isSmall = false;
                if (m == 0x1d0 || m == 0x1d1 || m == 0x1f5 || m == 0x1b9 || m == 0x234)
                    isSmall = true;
                if (this->m_fireParticleCounter != 1 && !isSmall)
                    this->m_fBurnTimer = (float)GetTimeElapsedInMilliseconds() * 0.2f + this->m_fBurnTimer;
                else
                    this->m_fBurnTimer = (float)GetTimeElapsedInMilliseconds() + this->m_fBurnTimer;
                if (!(this->m_fBurnTimer > 5000.0f)) {
                    CFxPrtMult mult(0.0f, 0.0f, 0.0f, 0.4f, 1.0f, 1.0f, 0.3f);
                    float hi = 0.5f;
                    if (isSmall) {
                        float* md = mult.m_mult;
                        if ((m_typeStatus & 0xf8) == 0x40) {
                            md[3] = 0.5f;
                            md[4] = 0.1f;
                            md[6] = 0.1f;
                        } else {
                            md[3] = 0.15f;
                            md[4] = 0.3f;
                            md[6] = 0.3f;
                        }
                    }
                    if (!(CTimer::m_FrameCounter & 1)) {
                        CVector* tp = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
                        CVector pos = *tp, vel;
                        if (isSmall) {
                            vel.x = RandomFloat(-0.5f, hi);
                            vel.y = RandomFloat(-0.5f, 0.5f);
                            vel.z = RandomFloat(0.0f, 0.4f);
                            pos.x = RandomFloat(-0.7f, 0.7f) + pos.x;
                            pos.y = RandomFloat(-0.7f, 0.7f) + pos.y;
                        } else {
                            vel.x = RandomFloat(-1.5f, 1.5f);
                            vel.y = RandomFloat(-1.5f, 1.5f);
                            vel.z = RandomFloat(0.0f, 1.0f);
                            pos.x = RandomFloat(-2.0f, 2.0f) + pos.x;
                            pos.y = RandomFloat(-2.0f, 2.0f) + pos.y;
                        }
                        gFx.prt_smoke_huge->AddParticle(&pos, &vel, 0.0f, &mult, -1.0f, 1.2f, 0.6f, 0);
                    }
                } else {
                    BlowUpCar(this->field_928, 0);
                }
                // BlowUpCar can change both status and model. Read them again here.
                unsigned char st = m_typeStatus >> 3;
                if (st == 0 || st == 8) {
                    if (!m_pFireParticle && m_fBurnTimer > 2500.0f)
                        fire = 2;
                } else {
                    unsigned short model = m_modelIndex;
#ifdef GTA_PORT
                    // Port: the 3/250 explosion chance of a burning AI vehicle was rolled every frame (docs/fps V13):
                    // on 30 fps ticks only.
                    if (model != 0x1d0 && model != 0x1d1 && model != 0x1f5 && model != 0x1b9 && model != 0x234 &&
                        Port30Tick() && RandomRange(0, 250) < 3)
#else
                    if (model != 0x1d0 && model != 0x1d1 && model != 0x1f5 && model != 0x1b9 && model != 0x234 &&
                        RandomRange(0, 250) < 3)
#endif
                        AddExplosion(this, field_928, 2, *PLACEABLE_POS(this), 0, 1, -1.0f, 0);
                }
            }
        }
        if (fire) {
            CVehicleModelInfo* model = (CVehicleModelInfo*)gModelInfos[m_modelIndex];
            CVector off = model->m_pVehicleStruct->m_avDummyPos[7];
            RwObject* rw = m_rwObject;
            if (rw && &rw->parent->modelling) {
                RwMatrix_fx* mat = &rw->parent->modelling;
                if (fire == 1)
                    m_pFireParticle = gFxManager.CreateFxSystemByName("fire_car", &off, mat, 0);
                else if (fire == 2)
                    m_pFireParticle = gFxManager.CreateFxSystemByName("fire_large", &off, mat, 0);
            }
            if (m_pFireParticle) {
                m_pFireParticle->Play();
                CEventVehicleOnFire ev(this);
                ((CEventGroup*)GetEventGlobalGroup())->Add((CEvent*)(&ev), 0);
            }
        }
        if (m_pFireParticle) {
            CVector v;
            v = m_vecMoveSpeed * 50.0f;
            m_pFireParticle->SetVelAdd(&v);
        }
    } else {
        this->m_fBurnTimer = 0.0f;
        if (m_pFireParticle) {
            m_pFireParticle->Kill();
            m_pFireParticle = 0;
        }
    }
    if (engine > 0xe1 && this->m_fHealth > 250.0)
#ifdef GTA_PORT
        // Port: the health drain of a broken engine was 2.0 per frame, with no time step (docs/fps V1).
        this->m_fHealth = this->m_fHealth - 2.0 * PortK();
#else
        this->m_fHealth = this->m_fHealth - 2.0;
#endif
    ((CVehicle*)this)->ProcessDelayedExplosion();
}

// 0x6d5600
void CAutomobile::VehicleDamage(float imp, unsigned short piece, CEntity* by, CVector* pos, CVector* normal, int weapon) {
    // the arguments: impulse, piece (word), damager, position, normal, weapon type
    float scale = 0.333f;
    float minImpulse = 25.0f;
    if (!(this->m_vehicleFlagBytes[2] & 0x20))
        return;
    if (imp == 0.0f) {
        // the collision of this physics step
        imp = this->m_collisionImpulse;
        piece = this->m_collisionPiece;
        by = this->m_collisionEntity;
        scale = 1.0f;
        pos = &this->m_vecLastCollisionPosn;
        normal = &this->m_vecLastCollisionImpactVelocity;
        minImpulse = m_mass / 1500.0 * 25.0;
        if (m_matrix->at.z < 0.0f && FindPlayerVehicle(-1, false) != this) {
            if (this->m_autoFlags & 8)
                return;
            unsigned char st = m_typeStatus >> 3;
            if (st == 8)
                return;
            if (m_physicalFlags & 0x100)
                return;
            if (st != 5) {
                float h = this->m_fHealth - gTimeStep * 4.0;
                if (!(0.0f <= h))
                    h = 0.0f;
                this->m_fHealth = h;
            }
        }
        if (imp == 0.0f)
            return;
        if (m_physicalFlags & 0x100000)
            return;
        if (this->m_nVehicleSubType == 2 &&
            ApplyBikeImpact(this, this->m_collisionImpulse, this->m_collisionPiece, this->m_collisionEntity, pos, normal))
            return;
        float d = DotProduct(*normal, m_matrix->up);
        float lim = gCopCarRoofHitNormalLimit;
        if ((m_typeStatus & 0xf8) == 0x18 && this->m_nCreatedBy != 2 && d < -lim && gCopCarRoofHitMinImpulse < imp / m_mass) {
            this->m_autoPilot.m_nTempAction = 0x13;
            this->m_autoPilot.m_nTempActionTime = gTimeMs + 4000;
        }
        if (gCurrArea) {
            float ad = fabsf(d);
            if (ad > lim) {
                if (!by)
                    goto notBuilding;
                if ((by->m_typeStatus & 7) == 2)
                    imp = imp * 0.3330000042915344;
            }
        }
        if (!by)
            goto notBuilding;
        if ((by->m_typeStatus & 7) == 3 && (((CPed*)by)->m_nPedFlags & 1)) {
            // a ped pushing: its own push along its forward axis
            CMatrix* bm = ((CPlaceable*)by)->m_matrix;
            float k = ((CPed*)by)->m_fAnimMovingShiftLocalY;
            CVector v;
            v.x = bm->up.x * k;
            v.y = bm->up.y * k;
            v.z = bm->up.z * k;
            float dd = DotProduct(v, *normal);
            if (dd < 0.0f) {
                float n = dd * ((CPhysical*)by)->m_mass + imp;
                imp = 0.0f <= n ? n : 0.0f;
            }
        }
    } else {
        char out = 0;
        if (!((CVehicle*)this)->CanVehicleBeDamaged(by, weapon, &out))
            return;
    }
    if (by && (by->m_typeStatus & 7) == 1) {
        CMatrix* m = m_matrix;
        float dd = m->at.y * normal->y + normal->x * m->at.x + m->at.z * normal->z;
        if (dd > 0.6f)
            return;
    }
notBuilding:
    if (m_typeStatus & 0xf8) {
        if ((m_physicalFlags & 0x400000) && by && by != (CEntity*)FindPlayerPed(-1) && by != FindPlayerVehicle(-1, false))
            return;
    }
    if (!(m_typeStatus & 0xf8)) {
        if (!(GetPercentageProgress() < 100.0))
            imp = imp * 0.5;
    }
    if (by && (by == this->m_pTowingVehicle || by == this->m_pVehicleBeingTowed))
        return;
    if (minImpulse < imp && (m_typeStatus & 0xf8) != 0x28) {
        if ((this->m_vehicleFlagBytes[0] & 1) && FindPlayerVehicle(-1, false) && by == FindPlayerVehicle(-1, false) &&
            (m_typeStatus & 0xf8) != 0x20) {
            CPhysical* pv = (CPhysical*)FindPlayerVehicle(-1, false);
            float a = ((CVector*)(&m_vecMoveSpeed.x))->Magnitude();
            if (a <= ((CVector*)(&pv->m_vecMoveSpeed.x))->Magnitude() &&
                ((CVector*)(&((CPhysical*)FindPlayerVehicle(-1, false))->m_vecMoveSpeed.x))->Magnitude() > 0.1f)
                FindPlayerPed(-1)->RaiseWantedLevel(1);
        }
        if (!(m_typeStatus & 0xf8) && imp > 50.0) {
            float f = imp * 0.4f * 2000.0 / m_mass + 100.0;
            if (250.0 < f)
                f = 250.0;
            unsigned char freq = (unsigned char)(int)f;
            CPad::GetPad(0)->StartShake((unsigned short)(40000 / freq), freq, 2000);
        }
        if (by && (by->m_typeStatus & 7) == 2) {
            this->m_nLastWeaponDamageType = 0x31;
            this->m_pLastDamageEntity = by;
            by->RegisterReference((&m_pLastDamageEntity));
        }
        CDamageManager* dm = &m_damageManager;
        int wheels[4];
        for (int i = 0; i < 4; i++)
            wheels[i] = dm->GetLightStatus(i);
        if (!(m_typeStatus & 0xf8))
            gPlayerInfos[gPlayerIndex].m_nVehicleTimeCounter = gTimeMs;
        float sq = ((CVector*)(&m_vecMoveSpeed.x))->MagnitudeSqr();
        if (sq > 0.00039999998989515007)
            dmgDrawCarCollidingParticles(pos, scale * imp, weapon);
        if (0.0f < m_matrix->at.z || 0.3f < sq) {
            float mult = this->m_pHandling->m_fCollisionDamageMultiplier;
            unsigned flags = 0;
            switch (piece) {
                case 1:
                    dm->ApplyDamage(this, 5, (float)(imp * 4.0), mult);
                    break;
                case 2:
                    dm->ApplyDamage(this, 6, (float)(imp * 4.0), mult);
                    break;
                case 3: {
                    dm->ApplyDamage(this, 0x10, (float)(imp * 4.0), mult);
                    CMatrix* m = m_matrix;
                    float dn = DotProduct(*normal, m->right);
                    CVector* p = m ? &m->pos : (CVector*)&m_placement;
                    CVector rel;
                    rel.x = pos->x - p->x;
                    rel.y = pos->y - p->y;
                    rel.z = pos->z - p->z;
                    float q = DotProduct(rel, m->right);
                    q = q / GetColModel()->m_vecMax.x;
                    if (q > 0.7f || (q > 0.5f && dn < -0.5f && m_mass * FRONT_DAMAGE_MAG_MIN_WING < imp))
                        flags = 8;
                    else if (q < -0.7f || (q < -0.5f && dn > 0.5f && imp > m_mass * FRONT_DAMAGE_MAG_MIN_WING))
                        flags = 4;
                    if (dm->GetPanelStatus(5) >= 1 && (m_mass * FRONT_DAMAGE_MAG_MIN_BONNET < imp || (weapon < 0x2f && !(rand() & 3))))
                        flags |= 1;
                    if (dm->GetPanelStatus(5) >= 2 && m_mass * FRONT_DAMAGE_MAG_MIN_WSCREEN < imp)
                        flags |= 2;
                    if (flags & 1)
                        dm->ApplyDamage(this, 5, (float)(imp * 4.0), this->m_pHandling->m_fCollisionDamageMultiplier);
                    if (flags & 4)
                        dm->ApplyDamage(this, 0xb, (float)(imp * 4.0), this->m_pHandling->m_fCollisionDamageMultiplier);
                    if (flags & 8)
                        dm->ApplyDamage(this, 0xc, (float)(imp * 4.0), this->m_pHandling->m_fCollisionDamageMultiplier);
                    if (flags & 2)
                        dm->ApplyDamage(this, 0xf, (float)(imp * 4.0), this->m_pHandling->m_fCollisionDamageMultiplier);
                    break;
                }
                case 4: {
                    dm->ApplyDamage(this, 0x11, (float)(imp * 4.0), mult);
                    CMatrix* m = m_matrix;
                    CVector* p = m ? &m->pos : (CVector*)&m_placement;
                    CVector rel;
                    rel.x = pos->x - p->x;
                    rel.y = pos->y - p->y;
                    rel.z = pos->z - p->z;
                    float q = DotProduct(rel, m->right);
                    q = q / GetColModel()->m_vecMax.x;
                    bool c = this->m_vehicleFlagBytes[1] & 1;
                    if (c && q > 0.1f && m_mass * FRONT_DAMAGE_MAG_MIN_WING < imp)
                        flags = 0x40;
                    else if (c && q < -0.1f && imp > m_mass * FRONT_DAMAGE_MAG_MIN_WING)
                        flags = 0x20;
                    if (dm->GetPanelStatus(6) < 2)
                        flags |= 0x10;
                    if (flags & 0x10)
                        dm->ApplyDamage(this, 6, (float)(imp * 4.0), this->m_pHandling->m_fCollisionDamageMultiplier);
                    if (flags & 0x20)
                        dm->ApplyDamage(this, 9, (float)(imp * 4.0), this->m_pHandling->m_fCollisionDamageMultiplier);
                    if (flags & 0x40)
                        dm->ApplyDamage(this, 10, (float)(imp * 4.0), this->m_pHandling->m_fCollisionDamageMultiplier);
                    break;
                }
                case 5:
                    dm->ApplyDamage(this, 7, (float)(imp * 4.0), mult);
                    break;
                case 6:
                    dm->ApplyDamage(this, 8, (float)(imp * 4.0), mult);
                    break;
                case 7:
                    dm->ApplyDamage(this, 9, (float)(imp * 4.0), mult);
                    break;
                case 8:
                    dm->ApplyDamage(this, 10, (float)(imp * 4.0), mult);
                    break;
                case 9:
                    dm->ApplyDamage(this, 0xb, (float)(imp * 4.0), mult);
                    break;
                case 10:
                    dm->ApplyDamage(this, 0xc, (float)(imp * 4.0), mult);
                    break;
                case 19:
                    dm->ApplyDamage(this, 0xf, (float)(imp * 4.0), mult);
                    break;
            }
        }
        // the damage to the health
        imp = imp - minImpulse;
        imp = imp * this->m_pHandling->m_fCollisionDamageMultiplier;
        imp = imp * 0.6000000238418579;
        imp = imp * scale;
        short m = m_modelIndex;
        if (m == 0x1ac && this->m_collisionEntity && !(this->m_collisionEntity->m_typeStatus & 0xf8))
            imp = imp * 7.0;
        if (m == 0x1d1 || m == 0x1f5 || m == 0x234)
            imp = imp * 30.0;
        CAutomobile* other = ((CAutomobile*)this->m_collisionEntity);
        if (other && other->m_modelIndex == 0x1b0)
            imp = imp * 15.0;
        if (0.0f < imp) {
            if (other && (other->m_typeStatus & 7) == 2 && other->m_driver && this->m_driver &&
                imp > 5.0f) {
                CVehicle* a = other;
                CVehicle* b = this;
                CVector rel;
                rel.x = other->m_vecMoveSpeed.x - m_vecMoveSpeed.x;
                rel.y = other->m_vecMoveSpeed.y - m_vecMoveSpeed.y;
                rel.z = other->m_vecMoveSpeed.z - m_vecMoveSpeed.z;
                if (DotProduct(this->m_vecLastCollisionImpactVelocity, rel) < 0.0f) {
                    a = this;
                    b = other;
                }
                CEventVehicleDamageCollision ev(a, b, 0x31);
                CPedIntelligence* intel = a->m_driver->m_intelligence;
                intel->GetEventGroup()->Add((CEvent*)(&ev), 0);
                ((CVehicle*)this)->ReactToVehicleDamage(a->m_driver);
            }
            if (imp > 5.0f) {
                CEntity* o = this->m_collisionEntity;
                if (this->m_driver && o && (o->m_typeStatus & 7) == 2 &&
                    (FindPlayerVehicle(-1, false) != this || ((CVehicle*)o)->m_nCreatedBy != 2) && ((CVehicle*)o)->m_driver) {
                    short s = GetVehicleAudio().GetVehicleSoundCategory();
                    this->m_driver->Say(s == 0 ? 0x43 : s == 1 ? 0x42
                                                               : 0x44,
                                        0, 0.66f, 0, 0, 0);
                }
                if (FindPlayerVehicle(-1, false) == this && o) {
                    CPed* p = ((CVehicle*)this)->PickRandomPassenger();
                    if (p)
                        p->Say((o->m_typeStatus & 7) == 3 ? 0x24 : 0x1d, 0, 1.0f, 0, 0, 0);
                }
                gInterestingEvents.Add(0x11, (CPed*)this);
            }
            short oldHealth = (short)this->m_fHealth;
            float h = this->m_fHealth;
            if (FindPlayerVehicle(-1, false) == this) {
                if (this->m_vehicleFlagBytes[1] & 0x80)
                    h = h - imp / 6.0;
                else
                    h = h - imp * 0.5;
            } else if (!(this->m_vehicleFlagBytes[1] & 0x80)) {
                CEntity* o = this->m_collisionEntity;
                if (o && o == FindPlayerVehicle(-1, false))
                    h = h - imp / 1.5;
                else
                    h = h - imp * 0.25;
            } else {
                h = h - imp / 12.0;
            }
            this->m_fHealth = h;
            CEntity* o = this->m_collisionEntity;
            if (gCheatActive[52] && o && o == FindPlayerVehicle(-1, false)) {
                BlowUpCar(this->m_collisionEntity, 0);
            } else if (this->m_fHealth <= 0.0f && oldHealth > 0) {
                this->m_fHealth = 1.0f;
                o = this->m_collisionEntity;
                if (o && o->m_modelIndex == 0x1b0 && FindPlayerVehicle(-1, false) != this)
                    BlowUpCar(this->m_collisionEntity, 0);
            }
        }
        for (int i = 0; i < 4; i++) {
            if (wheels[i] != 1 && dm->GetLightStatus(i) == 1) {
                GetVehicleAudio().AddAudioEvent(0x5c, 0.0f); // a tyre burst
                break;
            }
        }
    }
    CDamageManager* dm = &m_damageManager;
    float h = this->m_fHealth;
    if (h < 250.0) {
        if (dm->GetEngineStatus() < 0xe1) {
            dm->SetEngineStatus(0xe1);
            this->m_fBurnTimer = 0.0f;
            CEntity* o = this->m_collisionEntity;
            this->field_928 = o;
            if (o)
                o->RegisterReference((&field_928));
            CPed* p = ((CVehicle*)this)->PickRandomPassenger();
            if (p)
                p->Say(0x21, 0x5dc, 1.0f, 0, 0, 0);
        }
    } else if (m_modelIndex == 0x1a8 && h < 600.0f) {
        // one call site in the original: the value is picked first (200 below 400, else 100)
        dm->SetEngineStatus(h < 400.0 ? 200 : 100);
    }
}

// 0x6d65d0
void CAutomobile::ProcessFlyingCarStuff() {
    unsigned char st = m_typeStatus >> 3;
    if (st != 0 && st != 8 && st != 3)
        return;
    if (!gCheatActive[48])
        return;
    float sp = sqrtf(m_vecMoveSpeed.y * m_vecMoveSpeed.y + m_vecMoveSpeed.x * m_vecMoveSpeed.x + m_vecMoveSpeed.z * m_vecMoveSpeed.z);
    if (!(sp > 0.0f))
        return;
    if (!(gTimeStep > 0.0f))
        return;
    FlyingControl(3, -9999.99f, -9999.99f, -9999.99f, -9999.99f);
}

// DotProduct declared nothrow here (and CObject::SetCentreOfMass in Object.h): the original has no EH state
// for SpawnFlyingComponent's local CMatrix, so the calls in its lifetime were known not to throw (matching only)
// a CVector temporary from three floats (the original's vector temporaries share one stack slot)
static inline CVector MakeVector(float x, float y, float z) {
    CVector v = CVector(x, y, z);
    return v;
}
static inline float SqCar(float x) { return x * x; }                   // the original rounds x and x*x to float
static inline float MinCar(float a, float b) { return a < b ? a : b; } // the original rounds the result to float
// 0x6d6670
CPhysical* CAutomobile::SpawnFlyingComponent(int node, int type) {
    if (gNumTempObjects >= 150)
        return 0;
    void** frames = (void**)m_aCarNodes;
    if (!frames[node])
        return 0;
    void* atomic = 0;
    RwFrameForAllObjects((RwFrame *)frames[node], FindRenderableComponentAtomic, &atomic);
    if (!atomic)
        return 0;

    gObjectPool->creating = true;
    CObject* component = new CObject;
    gObjectPool->creating = false;
    if (!component)
        return 0;

    CMatrix* frameMatrix = (CMatrix*)RwFrameGetLTM(frames[node]);
    CVector lift; // also the case-0 offset: one stack slot for both in the original (matching only)
    if (node == 0x12) {
        component->SetModelIndexNoCreate(0x179);
    } else {
        switch (type) {
            case 1:
                component->SetModelIndexNoCreate(0x17b);
                break;
            case 3: {
                component->SetModelIndexNoCreate(0x179);
                component->SetCentreOfMass(0.0f, 0.4f, 0.0f);
                break;
            }
            case 4: {
                component->SetModelIndexNoCreate(0x17a);
                component->SetCentreOfMass(0.0f, -0.3f, 0.0f);
                break;
            }
            case 2: {
                component->SetModelIndexNoCreate(0x176);
                component->SetCentreOfMass(0.0f, -0.5f, 0.0f);
                component->m_flags |= 0x4000;
                break;
            }
            case 0: {
                component->SetModelIndexNoCreate(0x177);
                CMatrix transform((RwMatrix*)frameMatrix, false);
                CVector* pos = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
                lift.x = transform.pos.x - pos->x;
                lift.y = transform.pos.y - pos->y;
                lift.z = transform.pos.z - pos->z;
                component->SetCentreOfMass(-DotProduct(lift, m_matrix->right), 0.0f, 0.0f);
                break;
            }
            default:
                component->SetModelIndexNoCreate(0x178);
                break;
        }
    }
    component->RefModelInfo(m_modelIndex);

    RwFrame* frame = RwFrameCreate();
    atomic = RpAtomicClone((RpAtomic *)atomic);
    memcpy(&frame->modelling, frameMatrix, sizeof(RwMatrix)); // the RwMatrix part of the CMatrix (0x40 of 0x48)
    RpAtomicSetFrame((RpAtomic *)atomic, frame);
    SetAtomicRenderCB((RpAtomic*)atomic, 0);
    component->AttachToRwObject((RwObject*)atomic, true);

    component->m_mass = 10.0f;
    component->m_flags |= 0x80000;
    component->m_turnMass = 25.0f;
    component->m_airResistance = 0.97f;
    component->m_objectType = 3;
    component->m_elasticity = 0.1f;
    component->m_buoyancyConstant = 0.10666668f;
    component->SetIsStatic(0);
    component->m_objectFlags = (component->m_objectFlags & ~1u) | 0x80;
    component->m_nCarColor[0] = this->m_nPrimaryColor;
    component->m_nCarColor[1] = this->m_nSecondaryColor;
    component->SetRemapTexture((RwTexture*)this->m_pRemapTexture, this->m_nPreviousRemapTxd);

    ++gNumTempObjects;
    if (gNumTempObjects > 20)
        component->m_removalTime = (unsigned)((float)gTimeMs + 4000.0);
    else if (gNumTempObjects > 10)
        component->m_removalTime = (unsigned)((float)gTimeMs + 10000.0);
    else
        component->m_removalTime = gTimeMs + 20000;

    *(CVector*)(&component->m_vecMoveSpeed.x) = *(CVector*)(&m_vecMoveSpeed.x);
    if (component->m_vecMoveSpeed.z > 0.0f)
        component->m_vecMoveSpeed.z *= 1.5;
    else if (m_matrix->at.z > 0.0f && (type == 3 || type == 4 || node == 0x12))
        component->m_vecMoveSpeed.z = 0.03999999910593033 - (float)(component->m_vecMoveSpeed.z * 1.5);
    else
        component->m_vecMoveSpeed.z *= 0.25;
    component->m_vecMoveSpeed.x *= 0.75;
    component->m_vecMoveSpeed.y *= 0.75;
    *(CVector*)(&component->m_vecTurnSpeed.x) = MakeVector(m_vecTurnSpeed.x * 2.0, m_vecTurnSpeed.y * 2.0, m_vecTurnSpeed.z * 2.0);

    CVector* pos = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
    CVector* partPos = component->m_matrix ? &component->m_matrix->pos : (CVector*)&component->m_placement;
    float dy = partPos->y - pos->y;
    float dz = partPos->z - pos->z;
    CVector direction = CVector(partPos->x - pos->x, dy, dz);
    direction.Normalise();
    if (type == 3 || type == 4 || node == 0x12) {
        CVector* up = &m_matrix->at;
        direction.x = up->x + direction.x;
        direction.y = up->y + direction.y;
        direction.z = up->z + direction.z;
        if (m_matrix->at.z > 0.0f) {
            float speed = sqrtf(m_vecMoveSpeed.x * m_vecMoveSpeed.x + m_vecMoveSpeed.y * m_vecMoveSpeed.y);
            // Matching: only this matrix read needs to be independent of the stores to lift.
            CObject* __restrict part = component;
            CMatrix* cm = part->m_matrix;
            lift.Scale(m_matrix->at, speed);
            cm->AddTranslation(lift);
        }
    }
    component->ApplyMoveForce(direction);

    if (type == 1) {
        component->m_turnMass = 5.0f;
        component->m_vecTurnSpeed.x = 0.5f;
        component->m_airResistance = 0.99f;
    }
    if ((m_typeStatus & 0xf8) == 0x28 && IsVisibleOnScreen()) {
        CVector* vehicle = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
        CVector* camera = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
        CVector toCam = MakeVector(camera->x - vehicle->x, camera->y - vehicle->y, camera->z - vehicle->z);
        float dot = toCam.y * direction.y + toCam.x * direction.x + toCam.z * direction.z;
        if (dot > -0.5f) {
            vehicle = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
            camera = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
            direction = MakeVector(camera->x - vehicle->x, camera->y - vehicle->y, camera->z - vehicle->z);
            direction.Normalise();
            direction.z += 0.30000001192092896;
            component->ApplyMoveForce(MakeVector(direction.x * 5.0, direction.y * 5.0, direction.z * 5.0));
        }
    }
    CMatrix* vehicleMatrix = m_matrix;
    CColModel* partCollision = gModelInfos[component->m_modelIndex]->m_pColModel;
    CMatrix* partMatrix = component->m_matrix;
    if (ProcessColModels(partMatrix, partCollision, vehicleMatrix, GetColModel(),
                                gSharedTempColPoints, 0, 0, false) > 0)
        component->m_ignoredCollisionEntity = (CEntity*)((intptr_t)this);
    if (m_physicalFlags & 0x20000000)
        component->m_physicalFlags |= 0x20000000;
    WorldAdd(component);
    return component;
}

// the in-water part of 0x6d6d70 (one function in the original; split here for readability)
void CAutomobile::ProcessBuoyancyInWater(CVector* point, CVector* force) {
    if (this->m_nVehicleSubType == 4 && m_vecMoveSpeed.z < -1.0f)
        BlowUpCar(this, 0);
    m_physicalFlags |= 0x8000000;
    float k = gTimeStep;
    if (k < 0.009999999776482582)
        k = 0.01f;
    double a = m_mass * 0.00800000037997961;
    float r = force->z / (k * a);
    if (m_buoyancyConstant < a)
        r = a * 1.0499999523162842 / m_buoyancyConstant * r;
    if (m_physicalFlags & 1)
        r = r * 1.5;
    float d = 1.0 - r * 0.05000000074505806;
    if (d < 0.5)
        d = 0.5f;
    d = powf(d, gTimeStep);
    if (m_modelIndex != 0x21b || !(0.3f < m_matrix->at.z) || (this->m_vehicleFlagBytes[3] & 0x40)) {
        m_vecMoveSpeed.x *= d;
        m_vecMoveSpeed.y *= d;
        m_vecMoveSpeed.z *= d;
        m_vecTurnSpeed.x *= d;
        m_vecTurnSpeed.y *= d;
        m_vecTurnSpeed.z *= d;
    }
    bool skip = false; // bl
    if ((this->m_pHandling->m_nModelFlags & 0x2000000) && 0.15f < this->m_wheelSpeed[1]) {
        if (m_modelIndex == 0x1bf || m_modelIndex == 0x1a1) {
            if (3.0f < r) {
                skip = true;
                this->m_wheelSpeed[1] = 0.0f;
            }
        } else {
            float q = r * 8.0;
            if (!(1.0f <= q))
                q = 1.0f;
            CVector v, out;
            v.x = force->x * -2.0;
            v.y = force->y * -2.0;
            v.z = force->z * -2.0;
            ApplyMoveForce((out = (v / q)));
            m_vecTurnSpeed.x *= d;
            m_vecTurnSpeed.y *= d;
            m_vecTurnSpeed.z *= d;
            if (!(r > 0.8999999761581421))
                return;
            skip = true;
            this->m_wheelSpeed[1] = 0.0f;
        }
    }
    m_physicalFlags |= 0x8000000;
    ApplyMoveForce(*force);
    ApplyTurnForce(*force, *point);
    short m = m_modelIndex;
    if ((m == 0x1bf || m == 0x1a1) && r < 3.0f && (-0.5f < m_matrix->at.z || r < 0.6f)) {
        m_physicalFlags &= ~0x100;
        this->m_vehicleFlagBytes[3] &= 0xbf;
        return;
    }
    if ((gCheatActive[34] || m == 0x21b) && !(m_typeStatus & 0xf8) && 0.3f < m_matrix->at.z && !(this->m_vehicleFlagBytes[3] & 0x40)) {
        m_physicalFlags &= ~0x100;
        this->m_vehicleFlagBytes[3] &= 0xbf;
        return;
    }
    if (!skip && r < 1.0f) {
        if (r <= 0.6f || (this->m_fWheelsSuspensionCompression[0] != 1.0f && this->m_fWheelsSuspensionCompression[1] != 1.0f && this->m_fWheelsSuspensionCompression[2] != 1.0f && this->m_fWheelsSuspensionCompression[3] != 1.0f)) {
            m_physicalFlags &= ~0x100;
            this->m_vehicleFlagBytes[3] &= 0xbf;
            return;
        }
    }
    // in water
    m_physicalFlags |= 0x100;
    this->m_vehicleFlagBytes[3] |= 0x40;
    if (m_vecMoveSpeed.z < -0.1)
        m_vecMoveSpeed.z = -0.1f;
    double a2 = m_mass * 0.00800000037997961;
    if (a2 * 100.0 / 125.0 < m_buoyancyConstant)
#ifdef GTA_PORT
        // Port: the buoyancy loss in water was a fixed step per frame, with no time step (docs/fps V5).
        m_buoyancyConstant = m_buoyancyConstant - m_mass * 0.0010000000474974513 * a2 * PortK();
#else
        m_buoyancyConstant = m_buoyancyConstant - m_mass * 0.0010000000474974513 * a2;
#endif
    if (m_buoyancyConstant < a2)
        this->m_vehicleFlagBytes[0] &= 0xef;
    // the occupants: drowning damage (peds), or a hit when a bike-type vehicle lands in water
    for (int i = -1; i < (int)this->m_nMaxPassengers; i++) {
        CPed* p = i < 0 ? this->m_driver : this->m_passengers[i];
        if (!p)
            continue;
        ((CPhysical*)p)->m_physicalFlags |= 0x8000000;
        if (!p->IsPlayer() && (this->m_autoFlags & 4))
            continue;
        if (this->m_nVehicleSubType == 2 && this->m_fWheelsSuspensionCompression[0] == 1.0f && this->m_fWheelsSuspensionCompression[1] == 1.0f && this->m_fWheelsSuspensionCompression[2] == 1.0f &&
            this->m_fWheelsSuspensionCompression[3] == 1.0f) {
            CVector dir;
            dir.x = -m_vecMoveSpeed.x;
            dir.y = -m_vecMoveSpeed.y;
            dir.z = -m_vecMoveSpeed.z;
            dir.Normalise();
            CEventKnockOffBike ev(this, (CVector*)(&m_vecMoveSpeed.x), &dir, ((CVector*)(&m_vecMoveSpeed.x))->Magnitude() * m_mass, 0.0f, 0x35, 0, 0, 0, false, false);
            p->m_intelligence->GetEventGroup()->Add((CEvent*)(&ev), 0);
            if (p->IsPlayer())
                ((CPlayerPed*)p)->HandlePlayerBreath(1, 1.0f);
            if (i < 0)
                this->m_vehicleFlagBytes[0] &= 0xef;
        } else if (p->IsPlayer()) {
            ((CPlayerPed*)p)->HandlePlayerBreath(1, 1.0f);
        } else {
            CDamageCalc calc(this, gTimeStep, 0x35, 3, 0);
            CEventDamage ev((CEntity*)this, gTimeMs, 0x35, 3, 0, 0, 1);
            if (ev.AffectsPed(p))
                calc.ComputeDamageResponse(p, &ev.response, 1);
            else
                ev.response.field_a = 1;
            p->m_intelligence->GetEventGroup()->Add((CEvent*)(&ev), 0);
        }
    }
}

// in water: buoyancy, damage to the occupants; out of it: the turn resistance back
// 0x6d6d70
void CAutomobile::ProcessBuoyancy() {
    GetAmbientRed_Obj(); // sic: the three results and the rand() are unused
    GetAmbientGreen_Obj();
    GetAmbientBlue_Obj();
    rand();
    CVector point, force;
    if (gBuoyancy.ProcessBuoyancy(this, m_buoyancyConstant, &point, &force)) {
        ProcessBuoyancyInWater(&point, &force);
        return;
    }
    this->m_vehicleFlagBytes[3] &= 0xbf;
    m_physicalFlags &= 0xf7fffeff;
    m_buoyancyConstant = this->m_pHandling->m_fBuoyancyConstant;
    for (int i = 0; i < 4; i++) {
        if (this->m_fWheelsSuspensionCompression[i] < 1.0f && gSurfaceInfos.IsWater(this->m_wheelColPoint[i].surfaceB)) {
            CMatrix* m = m_matrix;
            CVector* cp = &this->m_wheelColPoint[i].point;
            CVector up, p, tmp;
            up.x = m->at.x * 0.3f;
            up.y = m->at.y * 0.3f;
            up.z = m->at.z * 0.3f;
            p.x = cp->x + up.x;
            p.y = cp->y + up.y;
            p.z = up.z + cp->z;
            CVector* pos = GetPosition();
            CVector rel;
            rel.x = p.x - pos->x;
            rel.y = p.y - pos->y;
            rel.z = p.z - pos->z;
            GetSpeedAtPoint(&tmp, rel); // sic: unused
        }
    }
}

// a door (node a0, door a1): shut ones knocked open by a hard hit, open ones swung (the bonnet catches the
// wind and may fly off: door 0 with +0x5c3 == 1 above 0.4 forward speed)
// 0x6d7f30
void CAutomobile::ProcessSwingingDoor(int node, int door) {
    CDamageManager* dm = &m_damageManager;
    unsigned char st = dm->GetDoorStatus(door);
    void* frame = this->m_aCarNodes[node];
    if (!frame)
        return;
    if (st != 1 && st != 3) {
        if (st >= 3)
            return;
        float imp = this->m_collisionImpulse;
        if (!(imp > 100.0) || door < 1)
            return;
        unsigned char s = m_typeStatus >> 3;
        if (s != 0 && s != 3)
            return;
    }
    CMatrix m1(&((RwFrame*)frame)->modelling, false);
    CVector pos = m1.pos;
    CDoor* d = &m_doors[door];
    if ((st == 0 || st == 2) && this->CanDoorsBeDamaged()) {
        CVector w;
        Multiply3x3_MV(&w, m_matrix, &pos);
        if (d->ProcessImpact(this, &this->m_moveForce, &this->m_turnForce, &w)) {
            st++;
            dm->SetDoorStatus(door, st);
        }
    }
    if (st == 1 || st == 3) {
        CMatrix m2(&this->m_aCarNodes[node]->modelling, false);
        float rot[3];
        rot[0] = rot[1] = rot[2] = 0.0f;
        CVector pos2 = m2.pos;
        if (door == 0 && (this->m_doors[0].m_dirn & 0xf) == 1) {
            float a = this->m_doors[0].m_angle;
            float s = sin(a);
            float k = (s + 0.1f) * gOpenDoorPosShift;
            CMatrixLink* m = m_matrix;
            float ux = k * m->up.x;
            float uy = m->up.y * k;
            float uz = k * m->up.z;
            float dot = m_vecMoveSpeed.x * ux + m_vecMoveSpeed.y * uy + m_vecMoveSpeed.z * uz;
            this->m_doors[0].m_angVel = dot + this->m_doors[0].m_angVel;
        }
        CVector w;
        Multiply3x3_MV(&w, m_matrix, &pos2);
        if (d->Process(this, &this->m_moveForce, &this->m_turnForce, &w)) {
            st--;
            dm->SetDoorStatus(door, st);
            GetVehicleAudio().AddAudioEvent(door + 84, 0.0f);
        }
        CDoor* dd = &m_doors[door];
        float ang = dd->m_angle;
        rot[dd->m_axis] = ang;
        m2.SetRotateXYZ(rot[0], rot[1], rot[2]);
        m2.pos.x += pos2.x;
        m2.pos.y += pos2.y;
        m2.pos.z += pos2.z;
        m2.UpdateRW();
        if (door == 0 && this->m_doors[0].m_doorState == 1) {
            CMatrixLink* m = m_matrix;
            float fwd = m->up.x * m_vecMoveSpeed.x + m->up.y * m_vecMoveSpeed.y + m->up.z * m_vecMoveSpeed.z;
            if (fwd > 0.4000000059604645) {
                CPhysical* obj = SpawnFlyingComponent(0x10, 2);
                GetVehicleAudio().AddFlyingComponentEvent(0x5d, obj);
                this->SetComponentVisibility(this->m_aCarNodes[16], 0);
                dm->SetDoorStatus(0, 4);
                if (obj) {
                    CMatrixLink* mm = m_matrix;
                    CVector v;
                    if (rand() & 1) {
                        v.x = (float)(m_vecMoveSpeed.x * 0.4000000059604645) + (float)(mm->right.x * 0.1f);
                        v.y = (float)(m_vecMoveSpeed.y * 0.4000000059604645) + (float)(mm->right.y * 0.1f);
                        v.z = (float)(m_vecMoveSpeed.z * 0.4000000059604645) + (float)(mm->right.z * 0.1f);
                    } else {
                        v.x = (float)(m_vecMoveSpeed.x * 0.4000000059604645) - (float)(mm->right.x * 0.1f);
                        v.y = (float)(m_vecMoveSpeed.y * 0.4000000059604645) - (float)(mm->right.y * 0.1f);
                        v.z = (float)(m_vecMoveSpeed.z * 0.4000000059604645) - (float)(mm->right.z * 0.1f);
                    }
                    v.x = v.x + (float)(mm->at.x * 0.5);
                    v.y = v.y + (float)(mm->at.y * 0.5);
                    v.z = v.z + (float)(mm->at.z * 0.5);
                    *(CVector*)(&obj->m_vecMoveSpeed.x) = v;
                    CMatrixLink* m3 = m_matrix;
                    CVector t;
                    t.x = (float)(m3->at.x * 10.0);
                    t.y = (float)(m3->at.y * 10.0);
                    t.z = (float)(m3->at.z * 10.0);
                    obj->ApplyTurnForce(t, m3->up);
                }
            }
        }
        m2.~CMatrix();
    }
    m1.~CMatrix();
}

// 0x6d8450
CPhysical* CAutomobile::DetachBonnet() {
    CDamageManager* damage = &m_damageManager;
    if (this->m_aCarNodes[16] && (damage->GetDoorStatus(0) == 1 || damage->GetDoorStatus(0) == 3) && this->m_doors[0].m_angle > this->m_doors[0].m_openAngle * 0.4000000059604645) {
        CPhysical* bonnet = SpawnFlyingComponent(0x10, 2);
        GetVehicleAudio().AddFlyingComponentEvent(0x5d, bonnet);
        SetComponentVisibility(this->m_aCarNodes[16], 0);
        damage->SetDoorStatus(0, 4);
        return bonnet;
    }
    return 0;
}

// a wheel frame (node a0: 2 / 5 the front, 3 / 4 / 6 / 7 the rear wheels, right / left): scaled to the wheel
// size, spun (+0x828) and steered (+0x494, +0x498), placed at the suspension height (+0x838), cambered;
// flags a1: 1 no camber, 2 no steering, 4 / 8 (the wheels-on-water cheat) no tilt / no splash
// 0x6d84f0
void CAutomobile::UpdateWheelMatrix(int node, int a1) {
    if (!this->m_aCarNodes[node])
        return;
    bool front = false;
    bool rear = false;
    CMatrix m;
    m.m_attached = 0;
    m.m_ownsAttached = 0;
    CVehicleModelInfo* mi = (CVehicleModelInfo*)gModelInfos[m_modelIndex];
    float side, steer;
    int w;
    unsigned hf;
    switch (node) {
        case 5:
            side = -1.0f;
            w = 0;
            front = true;
            if (this->m_nHandlingFlags & 0x20)
                goto pi;
            steer = this->m_steerAngle;
            goto steered;
        case 2:
            side = 1.0f;
            w = 2;
            front = true;
            if (this->m_nHandlingFlags & 0x20)
                goto zero;
            steer = this->m_steerAngle;
            goto steered;
        case 6:
        case 7:
            hf = this->m_nHandlingFlags;
            side = -1.0f;
            w = 1;
            rear = true;
            if (hf & 0x20) {
                steer = -this->m_steerAngle;
                goto steered;
            }
            if (!(hf & 0x40))
                goto pi;
            steer = this->m_f2ndSteerAngle;
            goto steered;
        case 3:
        case 4:
            hf = this->m_nHandlingFlags;
            side = 1.0f;
            w = 3;
            rear = true;
            if (hf & 0x20) {
                steer = -this->m_steerAngle;
                goto steered;
            }
            if (!(hf & 0x40))
                goto zero;
            steer = this->m_f2ndSteerAngle;
            goto steered;
        default:
            m.~CMatrix();
            return;
    }
steered:
    if (steer == 0.0f || (a1 & 2)) {
        if (side < 0.0f) {
        pi:
            steer = PI;
        } else {
        zero:
            steer = 0.0f;
        }
    } else if (side < 0.0f) {
        if (rear ? steer > 0.0f : steer < 0.0f)
            steer = steer * 0.6000000238418579;
        steer = steer + PI;
    } else if (rear ? steer < 0.0f : steer > 0.0f) {
        steer = steer * 0.6000000238418579;
    }
    m.Attach(&this->m_aCarNodes[node]->modelling, false);
    CVector pos = m.pos;
    pos.z = this->m_wheelPosition[w];
    float size = this->m_fWheelScale;
    float scale = 1.0f;
    if (mi->m_nWheelModelIndex == -1) {
        if (rear)
            size = mi->m_fWheelSizeRear / mi->m_fWheelSizeFront * size;
        scale = mi->m_fWheelSizeFront / (this->m_fWheelScale * 0.699999988079071);
    } else {
        size = rear ? mi->m_fWheelSizeRear : mi->m_fWheelSizeFront;
    }
    unsigned short id = m_modelIndex;
    if (id == 0x214 && (node == 6 || node == 3)) {
        size = gBigRearWheelSize / mi->m_fWheelSizeFront;
        pos.z = (gBigRearWheelSize - mi->m_fWheelSizeRear) * gBigRearWheelPosScale + pos.z;
        if (side < 0.0f)
            steer = steer - PI;
        steer = steer * 0.5;
        if (side < 0.0f)
            steer = steer + PI;
    } else if (id == 0x201 && node == 5) {
        steer = 0.0f;
    }
    if (this->m_nVehicleSubType == 1 || this->m_nVehicleSubType == 2) {
        scale = 1.0f;
    } else if (rear && (this->m_nHandlingFlags & 0xf000)) {
        unsigned f = this->m_nHandlingFlags;
        if (f & 0x1000)
            scale = scale * 0.6499999761581421;
        else if (f & 0x2000)
            scale = scale * 0.800000011920929;
        else if (f & 0x4000)
            scale = scale * 1.100000023841858;
        else if (f & 0x8000)
            scale = scale * 1.25;
    } else if (front && (this->m_nHandlingFlags & 0xf00)) {
        unsigned f = this->m_nHandlingFlags;
        if (f & 0x100)
            scale = scale * 0.6499999761581421;
        else if (f & 0x200)
            scale = scale * 0.800000011920929;
        else if (f & 0x400)
            scale = scale * 1.100000023841858;
        else if (f & 0x800)
            scale = scale * 1.25;
    }
    if (id == 0x23b)
        scale = scale * 3.0;
    m.SetScale(size * scale, size, size);
    if (this->m_nVehicleSubType == 3) {
        m.Rotate(0.0f, 0.0f, steer);
    } else if (m_damageManager.GetWheelStatus(w) == 1) {
        float spin = this->m_wheelRotation[w] * side;
        float wobble = sin(spin) * 0.30000001192092896 + steer;
        m.Rotate(spin, 0.0f, wobble);
    } else {
        m.Rotate(this->m_wheelRotation[w] * side, 0.0f, steer);
    }
    unsigned mf;
    if ((this->m_autoFlags & 0x80) || (this->m_nHandlingFlags & 0x20000) || ((mf = this->m_pHandling->m_nModelFlags) & 0x20000) && front || (mf & 0x200000) && rear) {
        // the axle tilt from the two suspension heights
        int other = w > 1 ? w - 2 : w + 2;
        float half = fabs(pos.y);
        float dz = this->m_wheelPosition[w] - this->m_wheelPosition[other];
        float t = dz * (side * -1.0);
        float ang = atan2(t, half + half);
        m.RotateY(ang);
    } else if ((gCheatActive[34] || m_modelIndex == 0x21b) && this->m_fWheelsSuspensionCompressionPrev[w] < 1.0f && !(this->m_vehicleFlagBytes[3] & 0x40)) {
        // wheels on water: tilted flat, with a splash
        if (!(a1 & 4))
            m.RotateY(side * -HALF_PI);
        if (!(a1 & 8)) {
            CFxPrtMult mult(1.0f, 1.0f, 1.0f, 0.2f, 0.5f, 0.0f, 0.05f);
            CVector cp = this->m_wheelColPoint[w].point;
            CMatrixLink* mm = m_matrix;
            CVector a, b, v;
            a.x = mm->right.x * side;
            a.y = mm->right.y * side;
            a.z = mm->right.z * side;
            b.x = (float)(m_vecMoveSpeed.x * 0.5);
            b.y = (float)(m_vecMoveSpeed.y * 0.5);
            b.z = (float)(m_vecMoveSpeed.z * 0.5);
            v.x = b.x + a.x;
            v.y = b.y + a.y;
            v.z = b.z + a.z;
            unsigned char surf = this->m_wheelColPoint[w].surfaceB;
            if (gSurfaceInfos.IsWater(surf)) {
                if ((CTimer::m_FrameCounter - 1) & 1) {
                    v.z = v.z + 2.0;
                    gFx.prt_watersplash->AddParticle(&cp, &v, 0.0f, &mult, -1.0f, 1.2f, 0.6f, 0);
                } else {
                    gFx.prt_smoke_huge->AddParticle(&cp, &v, 0.0f, &mult, -1.0f, 1.2f, 0.6f, 0);
                }
            } else if (gSurfaceInfos.IsSand(surf)) {
                CFxPrtMult mult2(0.81f, 0.67f, 0.57f, 0.35f, 0.5f, 0.0f, 0.05f);
                gFx.prt_sand->AddParticle(&cp, &v, 0.0f, &mult2, -1.0f, 1.2f, 0.6f, 0);
            }
        }
    } else if (!(a1 & 1) && !(front && (mf & 0x10000)) && !(rear && (mf & 0x100000))) {
        // camber
        double h = this->m_fFrontHeightAboveRoad + pos.z;
        float d = (float)(h - mi->GetWheelSize(front) * 0.5);
        float v = (float)(side * -1.0) * d;
        if (v < -1.0)
            v = -1.0f;
        else if (v > 1.0f)
            v = 1.0f;
        if ((front && (mf & 0x80000)) || (rear && (mf & 0x800000)))
            m.RotateY(-asin(v));
        else
            m.RotateY(asin(v));
    }
    m.pos.x += pos.x;
    m.pos.y += pos.y;
    m.pos.z += pos.z;
    m.UpdateRW();
    m.~CMatrix();
}

// 0x6d8e40
void CAutomobile::PreRender() {
    CVehicle::PreRender();
    if (gCheatActive[34])
        DoHoverSuspensionRatios();
    CColData* col = GetColModel()->m_pColData;
    CVehicle* veh = (CVehicle*)this;
    CDamageManager* dm = &m_damageManager;
    if ((this->m_vehicleFlagBytes[3] & 1) && this->m_nVehicleSubType != 1) {
        // the suspension heights (+0x838) eased towards the compressed lines
        DoBurstAndSoftGroundRatios();
        CColLine* lines = col->m_pLines;
        for (int i = 0; i < 4; i++) {
            float r = 1.0f - this->m_aSuspensionSpringLength[i] / this->m_aSuspensionLineLength[i];
            float t = (this->m_fWheelsSuspensionCompression[i] - r) / (1.0f - r);
            float z = lines[i].start.z;
            if (t > 0.0f)
                z = z - this->m_aSuspensionSpringLength[i] * t;
            if (this->m_fWheelsSuspensionCompression[i] < 1.0f && this->m_wheelPosition[i] < z)
                this->m_wheelPosition[i] = z;
            else
#ifdef GTA_PORT
                // Port: the visual wheel height followed the suspension by a fixed blend per frame (docs/fps V26):
                // the blend of a 30 fps frame.
                this->m_wheelPosition[i] = (z - this->m_wheelPosition[i]) *
                                               (PortK() == 1.0f ? 0.75 : 1.0 - pow(0.25, (double)PortK())) +
                                           this->m_wheelPosition[i];
#else
                this->m_wheelPosition[i] = (z - this->m_wheelPosition[i]) * 0.75 + this->m_wheelPosition[i];
#endif
        }
    }
    CMatrixLink* mm = m_matrix;
    float fwd = (mm->up.x * m_vecMoveSpeed.x + mm->up.y * m_vecMoveSpeed.y + mm->up.z * m_vecMoveSpeed.z) / gMoveSpeedPerKmh;
    float speed = sqrt(m_vecMoveSpeed.x * m_vecMoveSpeed.x + m_vecMoveSpeed.y * m_vecMoveSpeed.y + m_vecMoveSpeed.z * m_vecMoveSpeed.z);
    unsigned short id = m_modelIndex;
    if (id != 0xfffe && id != 0x21b && id != 0x1b9) {
        if ((this->m_typeStatus & 0xf8) == 0x10) {
            // the wheels' col points placed under the wheel frames
            static const int nodes[4] = {5, 7, 2, 4}; // indices into m_aCarNodes (the offsets 0x65c, 0x664, 0x650, 0x658)
            CMatrix m;
            m.m_attached = 0;
            m.m_ownsAttached = 0;
            for (int k = 3; k >= 0; k--) {
                int i = k == 3 ? 3 : k == 2 ? 1
                                 : k == 1   ? 2
                                            : 0; // order: 3, 1, 2, 0
                m.Attach(&this->m_aCarNodes[nodes[i]]->modelling, false);
                CVector p = m.pos;
                p.z = this->m_wheelPosition[i] * 1.5;
                CVector w;
                this->m_wheelColPoint[i].point = *MultiplyMatrixWithVector(&w, m_matrix, &p);
                this->m_wheelColPoint[i].surfaceB = 0;
            }
            m.~CMatrix();
        }
        unsigned char st = m_typeStatus >> 3;
        if (st == 3 || st == 0 || st == 1 || st == 2) {
            bool skid = this->m_WheelStates[1] == 2 || this->m_WheelStates[3] == 2;
            for (int i = 0; i < 4; i++) {
                int s = 0;
                if ((i == 0 || i == 2) && !skid)
                    s = 4;
                char* f = &m_wheelSkidmarkBloodState[i];
                if (f[0])
                    s++;
                if (f[4])
                    s += 2;
                float side = (i == 0 || i == 1) ? -1.0f : 1.0f;
                CColPoint* cp = &m_wheelColPoint[i];
                veh->AddSingleWheelParticles(this->m_WheelStates[i], dm->GetWheelStatus(i), this->m_fWheelsSuspensionCompressionPrev[i], speed, ((void*)cp),
                                 (CVector*)cp, side, i, this->m_wheelSkidmarkType[i], f, s);
            }
        }
    }
    if (this->m_aCarNodes[3]) {
        // the middle wheels of 6-wheelers
        for (int k = 0; k < 2; k++) {
            int w = k == 0 ? 1 : 3;
            char* f = &m_wheelSkidmarkBloodState[w];
            int s = f[0] ? 1 : 0;
            if (f[4])
                s += 2;
            CMatrixLink* m = m_matrix;
            CVector* cp = &this->m_wheelColPoint[w].point;
            CVector p;
            p.x = cp->x + (float)(m->up.x * 2.0);
            p.y = cp->y + (float)(m->up.y * 2.0);
            p.z = cp->z + (float)(m->up.z * 2.0);
            veh->AddSingleWheelParticles(this->m_WheelStates[w], dm->GetWheelStatus(w), this->m_fWheelsSuspensionCompressionPrev[w], speed, cp, &p, 1.0f,
                             k == 0 ? 5 : 6, this->m_wheelSkidmarkType[w], f, s);
        }
    }
    if (!WheelEffectsInterior() && !PlayerNoRain() && fabs(fwd) < 20.0f && 0.02f < gRain && !gCurrArea)
        veh->AddWaterSplashParticles();
    if ((this->m_vehicleFlagBytes[0] & 0x10) && !(this->m_pHandling->m_nModelFlags & 0x1000) && fwd < 130.0f && !(this->m_vehicleFlagBytes[3] & 0x40) && !(this->m_vehicleLowerFlagBytes[2] & 0x80))
        veh->AddExhaustParticles();
    veh->AddDamagedVehicleParticles();
    switch (m_modelIndex) {
        case 0x197:
        case 0x1a0:
        case 0x1ab:
        case 0x254:
        case 0x255:
        case 0x256:
        case 0x257:
            if (this->m_vehicleLowerFlagBytes[1] & 0x80) {
                // the siren: two colours flashing in turn, a light and 4 coronas along a bar from a to b
                unsigned char r1 = 0, r2 = 0, g2 = 0, b2 = 0;
                CVector a, b;
                switch (m_modelIndex) {
                    case 0x257:
                        a.x = 0.7f;
                        a.y = -0.1f;
                        a.z = 1.2f;
                        b.x = -0.7f;
                        b.y = -0.1f;
                        b.z = 1.2f;
                        r1 = 0xff;
                        b2 = 0xff;
                        break;
                    case 0x254:
                    case 0x255:
                    case 0x256:
                        a.x = 0.7f;
                        a.y = -0.4f;
                        a.z = 1.0f;
                        b.x = -0.7f;
                        b.y = -0.4f;
                        b.z = 1.0f;
                        r1 = 0xff;
                        b2 = 0xff;
                        break;
                    case 0x1ab:
                        a.x = 0.55f;
                        a.y = 1.1f;
                        a.z = 1.4f;
                        b.x = -0.55f;
                        b.y = 1.1f;
                        b.z = 1.4f;
                        r1 = 0xff;
                        b2 = 0xff;
                        break;
                    case 0x1a0:
                        a.x = 0.6f;
                        a.y = 0.9f;
                        a.z = 1.2f;
                        b.x = -0.6f;
                        b.y = 0.9f;
                        b.z = 1.2f;
                        r1 = 0xff;
                        r2 = 0xff;
                        g2 = 0xff;
                        b2 = 0xff;
                        break;
                    case 0x197:
                        a.x = 0.9f;
                        a.y = 3.2f;
                        a.z = 1.3f;
                        b.x = -0.9f;
                        b.y = 3.2f;
                        b.z = 1.3f;
                        r1 = 0xff;
                        r2 = 0xff;
                        g2 = 0xff;
                        break;
                }
                unsigned t = gTimeMs & 0x3ff;
                unsigned char lr, lg, lb;
                if (t < 0x200) {
                    lr = r1 / 6;
                    lg = 0;
                    lb = 0;
                } else {
                    lr = r2 / 6;
                    lg = g2 / 6;
                    lb = b2 / 6;
                }
                t &= 0x1ff;
                if (t < 100) {
                    double f = t / 100.0;
                    lr = (unsigned char)(lr * f);
                    lg = (unsigned char)(lg * f);
                    lb = (unsigned char)(lb * f);
                } else if (t > 0x19c) {
                    double f = (0x200 - t) / 100.0;
                    lr = (unsigned char)(lr * f);
                    lg = (unsigned char)(lg * f);
                    lb = (unsigned char)(lb * f);
                }
                CVector lp = *GetPosition();
                CMatrixLink* lm = m_matrix;
                lp.x = lp.x + (float)(lm->at.x * 2.0);
                lp.y = lp.y + (float)(lm->at.y * 2.0);
                lp.z = lp.z + (float)(lm->at.z * 2.0);
                CVector dir = CVector(0.0f, 0.0f, 0.0f);
                AddLight(0, lp, dir, 10.0f, (float)(lr / 200.0), (float)(lg / 200.0),
                         (float)(lb / 200.0), 0, 1, 0);
                float br = (float)(gCurColours.m_fSpriteBrightness / 10.0);
                r1 = (unsigned char)(r1 * br);
                unsigned char z1 = (unsigned char)(0.0f * br); // the first colour's green and blue
                r2 = (unsigned char)(r2 * br);
                g2 = (unsigned char)(g2 * br);
                b2 = (unsigned char)(b2 * br);
                for (int i = 0; i < 4; i++) {
                    float w = (float)(3.0 - i);
                    float x = a.x * (float)i + b.x * w;
                    float y = a.y * (float)i + b.y * w;
                    float zz = a.z * (float)i + b.z * w;
                    CVector q;
                    q.x = (float)(x * 0.3333333432674408);
                    q.y = (float)(y * 0.3333333432674408);
                    q.z = (float)(zz * 0.3333333432674408);
                    switch (((gTimeMs + i * 0x40) >> 8) & 3) {
                        case 0:
                            RegisterCorona(MakeEffectId(this, i + 21), this, r1, z1, z1, 0xff, &q, 0.4f,
                                           (float)(gCamera.LODDistMultiplier * 150.0), 0, 0, 0, 0, 0, 0.0f, 0, 1.5f, 0, 15.0f, 0, 1);
                            break;
                        case 2:
                            RegisterCorona(MakeEffectId(this, i + 21), this, r2, g2, b2, 0xff, &q, 0.4f,
                                           (float)(gCamera.LODDistMultiplier * 150.0), 0, 0, 0, 0, 0, 0.0f, 0, 1.5f, 0, 15.0f, 0, 1);
                            break;
                    }
                }
            }
            break;
        case 0x1a4:
        case 0x1b6:
            if (this->m_autoFlags & 1) {
                // the taxi light
                CVector off;
                off.x = 0.0f;
                off.y = m_modelIndex == 0x1a4 ? -0.4f : 0.0f;
                off.z = m_modelIndex == 0x1a4 ? 0.95f : 0.85f;
                CVector p;
                MultiplyMatrixWithVector(&p, m_matrix, &off);
                unsigned char c = (unsigned char)(int)((float)(gCurColours.m_fSpriteBrightness / 10.0) * 100.0);
                float farClip = (float)(gCamera.LODDistMultiplier * 150.0);
                RegisterCorona(MakeEffectId(this, 0x11), this, c, c, 0, 0xff, &off, 0.8f, farClip, 1, 0, 1, 0, 0, 0.0f, 0,
                               1.5f, 0, 15.0f, 0, 1);
                CVector dir = CVector(0.0f, 0.0f, 0.0f);
                AddLight(0, p, dir, 10.0f, 0.1f, 0.1f, 0.05f, 0, 1, 0);
            }
            break;
        case 0x1ea:
            if (this->m_vehicleLowerFlagBytes[1] & 0x80) {
                CVector off;
                off.x = 0.0f;
                off.y = 1.2f;
                off.z = 0.5f;
                if (gTimeMs & 0x100) {
                    CMatrixLink* m = m_matrix;
                    CVector cf;
                    CVector* f = gCamera.GetForward(&cf);
                    float d = m->up.x * f->x + m->up.y * f->y + m->up.z * f->z;
                    if (d < 0.0f) {
                        float farClip = (float)(gCamera.LODDistMultiplier * 150.0);
                        RegisterCorona(MakeEffectId(this, 0x15), this, 0, 0, 0xff, 0xff, &off, 0.4f, farClip, 0, 0, 0, 0, 0,
                                       0.0f, 0, 1.5f, 0, 15.0f, 0, 1);
                    }
                }
            }
            break;
    }
    id = m_modelIndex;
    if (id != 0x1b9 && id != 0xfffe && id != 0x1b0 && !(this->m_vehicleLowerFlagBytes[0] & 0x80) && GetVehicleAppearance() != 3)
        veh->DoVehicleLights(m_matrix, (m_modelIndex == 0x214 || m_modelIndex == 0x1d7) ? 0 : 3);
    if ((CAutomobile*)FindPlayerVehicle(-1, false) != this || !gCamera.GetLookingForwardFirstPerson())
        UpdateBmxVehicleShadow(this, ((this->m_vehicleLowerFlagBytes[0] & 0x80) && this->m_nVehicleSubType != 0) ? 4 : 0);
    CMatrix m;
    m.m_attached = 0;
    m.m_ownsAttached = 0;
    CVehicleModelInfo* mi = (CVehicleModelInfo*)gModelInfos[m_modelIndex];
    if (m_modelIndex == 0x1b0)
        veh->SetComponentRotation(this->m_aCarNodes[16], 2, this->m_fDoomVerticalRotation, true);
    bool rearOnly = (this->m_pHandling->m_nModelFlags & 0x2000000) != 0;
    // the rolling directions of the front (steered) and rear wheels
    float c = cos(this->m_steerAngle);
    float s = sin(this->m_steerAngle);
    CVector v;
    v.x = -s;
    v.y = c;
    v.z = 0.0f;
    CVector frontDir, rearDir;
    Multiply3x3_MV(&frontDir, m_matrix, &v);
    CMatrixLink* ml = m_matrix;
    rearDir = ml->up;
    unsigned hf = this->m_nHandlingFlags;
    if (hf & 0x20) {
        frontDir = ml->up;
        c = cos(this->m_steerAngle);
        s = sin(this->m_steerAngle);
        CVector r;
        r.x = s;
        r.y = c;
        r.z = 0.0f;
        CVector w;
        rearDir = *Multiply3x3_MV(&w, ml, &r);
    } else if ((hf & 0x40) && this->m_f2ndSteerAngle != 0.0f) {
        c = cos(this->m_f2ndSteerAngle);
        s = sin(this->m_f2ndSteerAngle);
        CVector r;
        r.x = -s;
        r.y = c;
        r.z = 0.0f;
        CVector w;
        rearDir = *Multiply3x3_MV(&w, ml, &r);
    }
    CVector wheelSpeed[4];
    for (unsigned short i = 0; i < 4; i++) {
        if (this->m_WheelCounts[i] > 0.0f && (!rearOnly || i == 0 || i == 2)) {
            CVector* c0 = GetPosition();
            CVector* cp = &this->m_wheelColPoint[i].point;
            CVector d;
            d.x = cp->x - c0->x;
            d.y = cp->y - c0->y;
            d.z = cp->z - c0->z;
            wheelSpeed[i] = veh->GetSpeedAtPoint(d);
            CVector* dir;
            float r;
            if (i == 0 || i == 2) {
                dir = &frontDir;
                r = mi->m_fWheelSizeFront * 0.5;
            } else {
                dir = &rearDir;
                r = mi->m_fWheelSizeRear * 0.5;
            }
            this->m_wheelSpeed[i] = this->ProcessWheelRotation(this->m_WheelStates[i], dir, &wheelSpeed[i], r);
            this->m_wheelRotation[i] = this->m_wheelSpeed[i] * gTimeStep + this->m_wheelRotation[i];
        }
    }
    int wf = m_modelIndex == 0x1b0 ? 7 : 0;
    UpdateWheelMatrix(2, wf);
    UpdateWheelMatrix(5, wf);
    UpdateWheelMatrix(4, wf);
    UpdateWheelMatrix(7, wf);
    if (this->m_aCarNodes[3])
        UpdateWheelMatrix(3, wf);
    if (this->m_aCarNodes[6])
        UpdateWheelMatrix(6, wf);
    if (m_modelIndex != 0x1b0) {
        ProcessSwingingDoor(10, 2);
        ProcessSwingingDoor(8, 3);
        ProcessSwingingDoor(11, 4);
        ProcessSwingingDoor(9, 5);
        ProcessSwingingDoor(0x10, 0);
        ProcessSwingingDoor(0x11, 1);
        for (int k = 0; k < 3; k++) {
            short node = m_panels[k].field_0;
            if (node > -1)
                m_panels[k].ProcessPanel(this, this->m_aCarNodes[node], this->m_moveForce, this->m_turnForce, -1.0f, -1.0f);
        }
        int node = m_modelIndex == 0x220 ? 0x15 : 1;
        if (m_swingingChassis.m_doorState == 1 && this->m_aCarNodes[node]) {
            // the swinging part at +0x70c (a door)
            m.Attach(&this->m_aCarNodes[node]->modelling, false);
            float rot[3];
            rot[0] = rot[1] = rot[2] = 0.0f;
            CVector pos = m.pos;
            CVector w;
            Multiply3x3_MV(&w, m_matrix, &pos);
            m_swingingChassis.Process(this, &this->m_moveForce, &this->m_turnForce, &w);
            float a = m_swingingChassis.m_angle;
            rot[m_swingingChassis.m_axis] = a;
            m.SetRotateXYZ(rot[0], rot[1], rot[2]);
            if (m_modelIndex == 0x220)
                m.RotateX((float)this->m_wMiscComponentAngle * -9.999999747378752e-05);
            m.pos.x += pos.x;
            m.pos.y += pos.y;
            m.pos.z += pos.z;
            m.UpdateRW();
        }
    }
    // the speeds as of this frame (+0x5c / +0x68 the frame's speed changes)
    CVector ns;
    ns.x = this->m_vecFrictionMoveSpeed.x + m_vecMoveSpeed.x;
    ns.y = this->m_vecFrictionMoveSpeed.y + m_vecMoveSpeed.y;
    ns.z = this->m_vecFrictionMoveSpeed.z + m_vecMoveSpeed.z;
    this->m_moveForce = ns;
    ns.x = this->m_vecTurnSpeed.x + this->m_vecFrictionTurnSpeed.x;
    ns.y = this->m_vecTurnSpeed.y + this->m_vecFrictionTurnSpeed.y;
    ns.z = this->m_vecTurnSpeed.z + this->m_vecFrictionTurnSpeed.z;
    this->m_turnForce = ns;
    switch (m_modelIndex) {
        case 0x1a8: {
            float f = fabs(this->m_gasPedal) > 0.0f ? (float)(gTimeStep * 0.5) : (float)(gTimeStep * 0.30000001192092896);
            veh->SetComponentRotation(this->m_aCarNodes[20], 1, f, false);
            veh->SetComponentRotation(this->m_aCarNodes[24], 1, (float)(f * 1.5), false);
            GetColModel(); // sic: unused
            CColLine* lines = col->m_pLines;
            // nodes 21 / 22 tilted to the suspension heights
            for (int i = 0; i < 3; i++) {
                int n = gSuspensionMiscNodes3[i];
                if (n && this->m_aCarNodes[n]) {
                    m.Attach(&this->m_aCarNodes[n]->modelling, false);
                    float d = lines[i].start.y - m.pos.y;
                    float h = this->m_wheelPosition[i] - (lines[i].start.z - this->m_pHandling->m_fSuspensionUpperLimit);
                    m.up.z = h / d;
                    m.UpdateRW();
                }
            }
            CVector p;
            mi->GetWheelPosn(1, &p, false);
            UpdateComponentTilt(this->m_aCarNodes[23], this->m_wheelPosition[1], this->m_wheelPosition[3], p, false);
            break;
        }
        case 0x1e6:
            veh->SetComponentRotation(this->m_aCarNodes[20], 0, (float)this->m_wMiscComponentAngle * 0.00019999999494757503, true);
            break;
        case 0x20c:
            if ((this->m_typeStatus & 0xf8) == 0x28)
                break;
            veh->SetComponentRotation(this->m_aCarNodes[20], 0, -(PI / 18.0f), true);
            this->m_fPropRotate = ((float)this->m_wMiscComponentAngle / (float)DEFAULT_COLLISION_EXTENDLIMIT + 0.5) * 0.019999999552965164 * gTimeStep + this->m_fPropRotate;
            veh->SetComponentRotation(m_aCarNodes[21], 1, this->m_fPropRotate, true);
            veh->SetComponentRotation(m_aCarNodes[21], 0, -(PI / 18.0f), false);
            break;
        case 0x1bb:
            veh->SetComponentRotation(this->m_aCarNodes[20], 0, (float)this->m_wMiscComponentAngle * -9.999999747378752e-05, true);
            break;
        case 0x20d: {
            float a = (float)this->m_wMiscComponentAngle * TOWTRUCK_ROT_ANGLE / (float)TOWTRUCK_HOIST_DOWN_LIMIT;
            veh->SetComponentRotation(this->m_aCarNodes[20], 0, a, true);
            CAutomobile* tw = (CAutomobile*)this->m_pVehicleBeingTowed;
            if (tw) {
                // the tow arm aimed at the towed vehicle's hitch
                a = (float)(a * -1.0);
                CVector p1, p2;
                if (!tw->GetTowHitchPos(&p1, true, this))
                    break;
                if (!GetTowBarPos(&p2, true, tw))
                    break;
                p1.x = p1.x - p2.x;
                p1.y = p1.y - p2.y;
                p1.z = p1.z - p2.z;
                CMatrixLink* tm = m_matrix;
                float u = (tm->up.y * p1.y + tm->up.x * p1.x + tm->up.z * p1.z) / TOWTRUCK_WIRE_LENGTH;
                veh->SetComponentRotation(m_aCarNodes[21], 0, asin(u) + a, true);
                tm = m_matrix;
                float r = -(tm->right.y * p1.y + tm->right.x * p1.x + tm->right.z * p1.z) / TOWTRUCK_WIRE_LENGTH;
                veh->SetComponentRotation(m_aCarNodes[21], 1, asin(r), false);
            } else {
                veh->SetComponentRotation(m_aCarNodes[21], 0, -a, true);
                if (m_panels[0].field_0 == 0x15) {
                    m.Attach(&this->m_aCarNodes[21]->modelling, false);
                    m.at.y = m_panels[0].rotation.x + m.at.y;
                    m.at.x = m_panels[0].rotation.y + m.at.x;
                    m.UpdateRW();
                }
            }
            break;
        }
        case 0x213:
            veh->SetComponentRotation(this->m_aCarNodes[20], 0, (float)this->m_wMiscComponentAngle * TOWTRUCK_ROT_ANGLE / (float)TOWTRUCK_HOIST_DOWN_LIMIT, true);
            break;
        case 0x212:
            if (this->m_aCarNodes[20]) {
                // the fork raised from frame 0x14's position
                CVector p = GetFrameById(gModelInfos[0x212]->m_pRwObject, 0x14)->modelling.pos;
                p.z = (float)(this->m_wMiscComponentAngle * 0.0006000000284984708 + p.z);
                m.Attach(&this->m_aCarNodes[20]->modelling, false);
                m.SetTranslateOnly(p.x, p.y, p.z);
                m.UpdateRW();
            }
            break;
        case 0x214: {
            if (this->m_fPropRotate > TWO_PI)
                this->m_fPropRotate = (this->m_fPropRotate - TWO_PI);
            CMatrixLink* cm = m_matrix;
            float fs = cm->up.y * m_vecMoveSpeed.y + cm->up.x * m_vecMoveSpeed.x + cm->up.z * m_vecMoveSpeed.z;
            float w = fs > 0.1f ? 0.1f : fs;
            if (w < 0.0)
                w = 0.0f;
            this->m_fPropRotate = this->m_fPropRotate - w * gTimeStep;
            veh->SetComponentRotation(m_aCarNodes[21], 0, this->m_fPropRotate, true);
            CVector q;
            mi->GetWheelPosn(0, &q, false);
            m.Attach(&this->m_aCarNodes[20]->modelling, false);
            float h = (float)((this->m_wheelPosition[2] + this->m_wheelPosition[0]) * 0.5);
            float d = this->m_wheelPosition[0] - this->m_wheelPosition[2];
            h = h - q.z;
            float y = m.pos.y - q.y;
            float pitch = -atan2(h, y);
            float qx = fabs(q.x);
            float roll = atan2(d, qx + qx);
            veh->SetComponentRotation(this->m_aCarNodes[20], 0, (pitch + PI), true);
            veh->SetComponentRotation(this->m_aCarNodes[20], 1, roll, false);
            float s = 0.0f;
            cm = m_matrix;
            if (0.0f < cm->at.z && !this->m_nGettingInFlags && !this->m_nGettingOutFlags) {
                s = asin(cm->right.z);
                if (s > gMiscTiltLimit)
                    s = gMiscTiltLimit;
                else if (s < -gMiscTiltLimit)
                    s = -gMiscTiltLimit;
            }
            float k = pow(gMiscTiltSmoothing, gTimeStep);
            this->m_fDoomVerticalRotation = (1.0f - k) * s + this->m_fDoomVerticalRotation * k;
            veh->SetComponentRotation(this->m_aCarNodes[1], 1, this->m_fDoomVerticalRotation, true);
            break;
        }
        case 0x238:
        case 0x1b2: {
            GetColModel(); // sic: unused
            CColLine* lines = col->m_pLines;
            for (int i = 0; i < 4; i++) {
                RwFrame* fr = this->m_aCarNodes[gSuspensionMiscNodes4[i]];
                if (fr) {
                    m.Attach(&fr->modelling, false);
                    float d = lines[i].start.x - m.pos.x;
                    float h = this->m_wheelPosition[i] - (lines[i].start.z - this->m_pHandling->m_fSuspensionUpperLimit);
                    m.right.z = h / d;
                    m.UpdateRW();
                }
            }
            float f = fabs(this->m_gasPedal) > 0.0f ? (float)(gTimeStep * 0.5) : (float)(gTimeStep * 0.30000001192092896);
            veh->SetComponentRotation(this->m_aCarNodes[24], 1, f, false);
            break;
        }
        case 0x1b0:
        case 0x259:
            veh->SetComponentRotation(this->m_aCarNodes[20], 2, this->m_fDoomVerticalRotation, true);
            veh->SetComponentRotation(m_aCarNodes[21], 0, this->m_fDoomHorizontalRotation, true);
            break;
        case 0x197:
            veh->SetComponentRotation(this->m_aCarNodes[20], 0, this->m_fDoomHorizontalRotation, true);
            veh->SetComponentRotation(this->m_aCarNodes[20], 2, this->m_fDoomVerticalRotation, false);
            break;
        case 0x1dd:
            veh->SetComponentRotation(this->m_aCarNodes[20], 0, this->m_fPropRotate, true);
            break;
    }
    if (m_modelIndex == 0x1ef || ((this->m_nHandlingFlags & 0x10000) && (this->m_nHandlingFlags & 0x20000) && this->m_nVehicleSubType == 0)) {
        CVector p;
        mi->GetWheelPosn(0, &p, false);
        UpdateComponentTilt(this->m_aCarNodes[20], this->m_wheelPosition[0], this->m_wheelPosition[2], p, true);
        mi->GetWheelPosn(1, &p, false);
        UpdateComponentTilt(m_aCarNodes[21], this->m_wheelPosition[1], this->m_wheelPosition[3], p, false);
    }
    m.~CMatrix();
}

// 0x6db560
int CAutomobile::ProcessEntityCollision(CEntity* other, CColPoint* cps) {
    if ((m_typeStatus & 0xf8) != 0x10)
        m_vehicleFlagBytes[3] |= 1;
    CColModel* col = GetColModel();
    CColData* data = col->m_pColData;
    int numLines = data->m_nNoOfLines;
    int n = 0, wheelHits = 0;
    // one ratio per suspension line: 4 wheels, plus 8 more for the Rhino (0x1b0), whose col model has 12 lines
    // The Rhino stores the extra suspension ratios in the unused rear doors.
    float ratios[12], oldRatios[12];
    for (int i = 0; i < 4; i++) {
        ratios[i] = m_fWheelsSuspensionCompression[i];
        oldRatios[i] = m_fWheelsSuspensionCompression[i];
    }
    if (m_modelIndex == 0x1b0) {
        ratios[4] = m_doors[4].m_openAngle;
        ratios[5] = m_doors[4].m_closedAngle;
        ratios[6] = m_doors[4].m_angle;
        ratios[7] = m_doors[4].m_prevAngle;
        ratios[8] = m_doors[5].m_openAngle;
        ratios[9] = m_doors[5].m_closedAngle;
        ratios[10] = m_doors[5].m_angle;
        ratios[11] = m_doors[5].m_prevAngle;
        for (int i = 4; i < 12; ++i)
            oldRatios[i] = ratios[i];
    }
    if (((m_physicalFlags & 0x8000) || (m_physicalFlags & 0x1000)) || (other->m_typeStatus & 7) == 3 ||
        (m_modelIndex == -2 && (other->m_typeStatus & 7) == 2))
        data->m_nNoOfLines = 0; // no suspension lines against this one
    int savedThis = -1, savedOther = -1;
    if (m_pTowingVehicle == other || m_pVehicleBeingTowed == other) {
        // Skip triangle contacts between the two vehicles while towing.
        savedThis = (short)data->m_nNumTriangles;
        data->m_nNumTriangles = 0;
        savedOther = (short)other->GetColModel()->m_pColData->m_nNumTriangles;
        other->GetColModel()->m_pColData->m_nNumTriangles = 0;
    }
    if ((m_typeStatus & 0xf8) != 0x60) {
        if (!other->m_matrix) {
            other->AllocateMatrix();
            other->m_placement.UpdateMatrix(other->m_matrix);
        }
        n = ProcessColModels(&GetMatrixRef(), col, &other->GetMatrixRef(), other->GetColModel(), cps,
                             aAutomobileColPoints, ratios, 0);
    } else {
        n = 0;
    }
    if (savedOther >= 0)
        other->GetColModel()->m_pColData->m_nNumTriangles = (short)savedOther;
    if (savedThis >= 0)
        data->m_nNumTriangles = (unsigned short)savedThis;
    if (!data->m_nNoOfLines) {
        data->m_nNoOfLines = numLines;
    } else {
        for (int i = 0; i < 4; i++) {
            if (ratios[i] < 1.0f && ratios[i] < m_fWheelsSuspensionCompression[i]) {
                m_fWheelsSuspensionCompression[i] = ratios[i];

                m_wheelColPoint[i].Assign(&aAutomobileColPoints[i]);
                wheelHits++;
                m_anCollisionLighting[i] = m_wheelColPoint[i].field_24[1];

                unsigned char t = other->m_typeStatus & 7;
                if (t == 2 || t == 4) {
                    m_apWheelCollisionEntity[i] = other;
                    other->RegisterReference(&m_apWheelCollisionEntity[i]);
                    m_vWheelCollisionPos[i] = m_wheelColPoint[i].point - *other->GetPosition();
                    if ((other->m_typeStatus & 7) == 2)
                        m_anCollisionLighting[i] = ((CVehicle*)other)->m_anCollisionLighting[i];
                }
                m_nContactSurface = m_wheelColPoint[i].surfaceB;
                if ((other->m_typeStatus & 7) == 1) {
                    m_pEntityWeAreOn = other;
                    m_flags = (m_flags & ~0x40000000) | (other->m_flags & 0x40000000);
                    m_flags = (m_flags & 0x7fffffff) | (other->m_flags & 0x80000000);
                }
            }
        }
        if (m_modelIndex == 0x1b0) {
            // Split off the last ratio so MSVC keeps it on the x87 stack across the door stores.
            for (int i = 4; i < 11; ++i)
                ratios[i] = MinCar(ratios[i], oldRatios[i]);
            float last = MinCar(ratios[11], oldRatios[11]);
            ratios[11] = last;
            m_doors[4].m_openAngle = ratios[4];
            m_doors[4].m_closedAngle = ratios[5];
            m_doors[4].m_angle = ratios[6];
            m_doors[4].m_prevAngle = ratios[7];
            m_doors[5].m_openAngle = ratios[8];
            m_doors[5].m_closedAngle = ratios[9];
            m_doors[5].m_angle = ratios[10];
            m_doors[5].m_prevAngle = last;
        }
    }
    // the forklift (0x212) drops col points of surface 0x41 against objects while it does not move
    if (m_modelIndex == 0x212 && n > 0 && (other->m_typeStatus & 7) == 4 && !m_wMiscComponentAngle &&
        !m_wMiscComponentAnglePrev) {
        for (int i = 0; i < n; i++) {
            if (cps[i].surfaceA == 0x41) {
                if (i < n - 1) {
                    for (int j = i; j < n - 1; j++)
                        cps[j].Assign(&cps[j + 1]);
                    i--;
                }
                n--;
            }
        }
    }
    if (n > 0 || wheelHits > 0) {
        AddCollidedEntity(other);
        if ((other->m_typeStatus & 7) != 1)
            ((CPhysical*)other)->AddCollidedEntity(this);
        if (n > 0) {
            unsigned char t = other->m_typeStatus & 7;
            if (t == 1 || (t == 4 && (((CPhysical*)other)->m_physicalFlags & 4)))
                m_flags |= 0x1000;
        }
    }
    if (wheelHits > 0 && (other->m_typeStatus & 7) == 1 && m_pHandling->m_fSuspensionHighSpdComDamp > 0.0f) {
        // wheels pushed in hard against a building: extra col points (suspension damage)
        for (int i = 0; i < 4; i++) {
            float oldRatio = 1.0f - m_aSuspensionSpringLength[i] / m_aSuspensionLineLength[i];
            oldRatio = oldRatio + (1.0f - oldRatio) * m_fWheelsSuspensionCompressionPrev[i];
            if (oldRatios[i] < oldRatio)
                oldRatio = oldRatios[i];
            if (!((oldRatio - m_fWheelsSuspensionCompression[i]) * m_aSuspensionLineLength[i] > g_94a52c))
                continue;
            if (m_damageManager.GetWheelStatus(i))
                continue;
            if (gSurfaceInfos.GetAdhesionGroup(m_wheelColPoint[i].surfaceB) == CSurfaceEntry::ADHESION_SAND)
                continue;
            if (m_wheelColPoint[i].surfaceB == 0xb2)
                continue;
            CColPoint* out = &cps[n];
            out->Assign(&m_wheelColPoint[i]);
            // Keep the repeated expressions to match the original clamping and rounding.
            float depth =
                g_94a528 <
                        ((oldRatio - m_fWheelsSuspensionCompression[i]) * m_aSuspensionLineLength[i] - gWheelSinkOffset)
                    ? g_94a528
                    : ((oldRatio - m_fWheelsSuspensionCompression[i]) * m_aSuspensionLineLength[i] - gWheelSinkOffset);
            float forwardSpeed = 0.3f < fabsf(DotProduct(m_vecMoveSpeed, GetMatrixRef().up))
                                     ? 0.3f
                                     : fabsf(DotProduct(m_vecMoveSpeed, GetMatrixRef().up));
            float normalAlignment = fabsf(DotProduct(out->normal, GetMatrixRef().at));
            depth *= normalAlignment * forwardSpeed / 0.3f;
            out->field_28 = depth * m_pHandling->m_fSuspensionHighSpdComDamp;
            if (i == 0)
                out->field_21 = 0xd;
            else if (i == 1)
                out->field_21 = 0xf;
            else if (i == 2)
                out->field_21 = 0xe;
            else
                out->field_21 = 0x10;
            out->surfaceA = 0x3c;
            out->surfaceB = 0x3c;
            if (n < 0x1f) {
                n++;
            }
        }
    }
    return n;
}

// the player's car (driven, with a siren/horn word at +0x45c, not wrecked) closer than 20: wanted level from 0x626b60
// 0x6dc560
void CAutomobile::PopDoor(int node, int door, bool detach) {
    CDamageManager* damage = &m_damageManager;
    if ((unsigned char)damage->GetDoorStatus(door) != 4) {
        if (detach) {
            switch (node) {
                case 0: {
                    CPhysical* flying = SpawnFlyingComponent(0, 3);
                    GetVehicleAudio().AddFlyingComponentEvent(0x5d, flying);
                    break;
                }
                case 1:
                    SpawnFlyingComponent(1, 4);
                    break;
                default:
                    SpawnFlyingComponent(node, 2);
                    break;
            }
        }
        damage->SetDoorStatus(door, 4);
        CVehicle::SetComponentVisibility(m_aCarNodes[node], 0);
    }
}

// 0x6dc660
void CAutomobile::ScanForCrimes() {
    if (!FindPlayerVehicle(-1, false) || FindPlayerVehicle(-1, false)->m_nVehicleType)
        return;
    CAutomobile* pv = (CAutomobile*)FindPlayerVehicle(-1, false);
    unsigned short w = pv->m_nAlarmState;
    if (!w || w == 0xffff || (pv->m_typeStatus & 0xf8) == 0x28)
        return;
    CVector* me = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
    CPlaceable* p = (CPlaceable*)FindPlayerVehicle(-1, false);
    CVector* pp = p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
    CVector d;
    d.x = pp->x - me->x;
    d.y = pp->y - me->y;
    d.z = pp->z - me->z;
    float distanceSquared = d.y * d.y + d.x * d.x + d.z * d.z;
    if (distanceSquared < 400.0)
        gPlayerInfos[gPlayerIndex].m_ped->RaiseWantedLevel(1);
}

// the car set down on the ground under its front and rear suspension lines (the closer of the hits from
// 5 above / below), the matrix built from the two points; +0x48c the ground entity (tunnel flags copied)
// 0x6ddb50
void CAutomobile::AutomobileSetup() {
    CColLine* lines = GetColModel()->m_pColData->m_pLines;
    float front = lines[0].start.y;
    float rear = -lines[3].start.y;
    CMatrixLink* m = m_matrix;
    CVector fwd = m->up;
    CVector* pos = m ? &m->pos : m_placement.GetPos();
    CVector rp, fp;
    rp.x = pos->x - rear * fwd.x;
    rp.y = pos->y - fwd.y * rear;
    fp.x = pos->x + front * fwd.x;
    fp.y = front * fwd.y + pos->y;
    fp.z = (m ? &m->pos : m_placement.GetPos())->z;
    CColPoint cp;
    CEntity* hit;
    float z;
    bool found = false;
    if (ProcessVerticalLine(&fp, fp.z + 5.0, &cp, &hit, 1, 0, 0, 0, 0, 0, 0)) {
        z = cp.point.z;
        this->m_pEntityWeAreOn = hit;
        found = true;
        m_flags ^= (m_flags ^ hit->m_flags) & 0x40000000;
        m_flags = ((hit->m_flags ^ m_flags) & 0x7fffffff) ^ hit->m_flags;
    }
    if (ProcessVerticalLine(&fp, fp.z - 5.0, &cp, &hit, 1, 0, 0, 0, 0, 0, 0)) {
        if (!found || fabs(fp.z - cp.point.z) < fabs(fp.z - z)) {
            z = cp.point.z;
            this->m_pEntityWeAreOn = hit;
            m_flags ^= (m_flags ^ hit->m_flags) & 0x40000000;
            m_flags = ((hit->m_flags ^ m_flags) & 0x7fffffff) ^ hit->m_flags;
        }
        fp.z = z;
        this->m_FrontCollPoly.lighting = cp.field_24[1];
    } else if (found) {
        fp.z = z;
        this->m_FrontCollPoly.lighting = cp.field_24[1];
    }
    rp.z = (m_matrix ? &m_matrix->pos : m_placement.GetPos())->z;
    found = false;
    if (ProcessVerticalLine(&rp, rp.z + 5.0, &cp, &hit, 1, 0, 0, 0, 0, 0, 0)) {
        z = cp.point.z;
        this->m_pEntityWeAreOn = hit;
        found = true;
        m_flags ^= (m_flags ^ hit->m_flags) & 0x40000000;
        m_flags = ((hit->m_flags ^ m_flags) & 0x7fffffff) ^ hit->m_flags;
    }
    if (ProcessVerticalLine(&rp, rp.z - 5.0, &cp, &hit, 1, 0, 0, 0, 0, 0, 0)) {
        if (!found || fabs(rp.z - cp.point.z) < fabs(rp.z - z)) {
            z = cp.point.z;
            this->m_pEntityWeAreOn = hit;
            m_flags ^= (m_flags ^ hit->m_flags) & 0x40000000;
            m_flags = ((hit->m_flags ^ m_flags) & 0x7fffffff) ^ hit->m_flags;
        }
        rp.z = z;
        this->m_RearCollPoly.lighting = cp.field_24[1];
    } else if (found) {
        rp.z = z;
        this->m_RearCollPoly.lighting = cp.field_24[1];
    }
    fp.z = GetHeightAboveRoad() + fp.z;
    rp.z = this->m_fRearHeightAboveRoad + rp.z;
    float len = rear + front;
    double dl = len;
    m_matrix->right.x = (fp.y - rp.y) / len;
    m_matrix->right.y = -((fp.x - rp.x) / len);
    m_matrix->right.z = 0.0f;
    CVector d;
    d.x = fp.x - rp.x;
    d.y = fp.y - rp.y;
    d.z = fp.z - rp.z;
    d.Normalise();
    m_matrix->up.x = d.x;
    m_matrix->up.y = d.y;
    m_matrix->up.z = d.z;
    CVector a;
    a = CrossProduct(m_matrix->right, m_matrix->up);
    m_matrix->at.x = a.x;
    m_matrix->at.y = a.y;
    m_matrix->at.z = a.z;
    CVector s;
    s.x = rear * fp.x + front * rp.x;
    s.y = rear * fp.y + front * rp.y;
    s.z = rear * fp.z + front * rp.z;
    float inv = 1.0f / (float)dl;
    CVector np;
    np.x = s.x * inv;
    np.y = s.y * inv;
    np.z = s.z * inv;
    if (m_matrix) {
        m_matrix->pos.x = np.x;
        m_matrix->pos.y = np.y;
        m_matrix->pos.z = np.z;
    } else {
        *m_placement.GetPos() = np;
    }
    if (this->m_nVehicleSubType == 4)
        ((CPlane*)this)->m_planeCreationHeading = GetATanOfXY(m_matrix->up.x, m_matrix->up.y);
}

// the by-value view of Multiply3x3_MV (same ABI: hidden result pointer); ProcessSuspension's register picks
// match only with it
// GetMatrix().GetRight() / GetForward() / GetUp() as inline calls: their symbols set the x87 operand
// orders in ProcessSuspension (c2scope symkeys levers); a direct m_matrix->field read does not match
static __forceinline CVector& SusRight(CMatrix& m) { return m.right; }
static __forceinline CVector& SusFwd(CMatrix& m) { return m.up; }
static __forceinline CVector& SusUp(CMatrix& m) { return m.at; }
static __forceinline CMatrix& SusMat(CAutomobile* a) { return *a->m_matrix; }
// the suspension: spring and damping forces per wheel (the Rhino, model 0x1b0, runs it three times, the later
// passes with its middle wheels: the rear doors' extra wheel positions and collision lines 4-11); a force that
// rolls a car stuck on one side back onto its wheels.
// 0x6de250
void CAutomobile::ProcessSuspension() {
    float aWheelSpringForces[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    float aWheelRatios[4] = {m_fWheelsSuspensionCompression[0], m_fWheelsSuspensionCompression[1],
                             m_fWheelsSuspensionCompression[2], m_fWheelsSuspensionCompression[3]};
    CVector aWheelSpeeds[4];
    CVector aWheelDirections[4];
    CVector aWheelOffsets[4];

    float fForwardSpeed = fabsf(DotProduct(m_vecMoveSpeed, SusFwd(SusMat(this))));

    int nLoops = 1;
    if (m_modelIndex == 0x1b0 && gReplayMode != 1)
        nLoops = 3;

    while (nLoops > 0) {
        const CVector& vecUp = SusUp(SusMat(this));
        for (int i = 0; i < 4; i++) {
            aWheelDirections[i] = -1.0f * vecUp;

            if (aWheelRatios[i] < 1.0f)
                aWheelOffsets[i] = m_wheelColPoint[i].point - *GetPosition();
            else
                aWheelOffsets[i] = CVector(0.0f, 0.0f, 0.0f);
        }

        for (int i = 0; i < 4; i++) {
            if (aWheelRatios[i] < 1.0f) {
                float fSusBias = m_pHandling->m_fSuspensionBiasBetweenFrontAndRear;
                if (i == 1 || i == 3)
                    fSusBias = 1.0f - fSusBias;

                if ((m_nHandlingFlags & 0x10000) && (m_nHandlingFlags & 0x20000) && (m_nHandlingFlags & 8) &&
                    (m_typeStatus & 0xf8) == 0x18)
                    fSusBias = 0.5f;

                float fSusForce = m_pHandling->m_fSuspensionForceLevel;
                if ((m_nHandlingFlags & 0x20000) && fabsf(fForwardSpeed) < 0.15f) {
                    if (m_nHandlingFlags & 0x10000)
                        fSusForce *= 1.5f;
                } else if (m_modelIndex == 0x21b) {
                    fSusForce *= 1.0f + 0.25f * fabsf(((CPlane*)this)->m_fAccelerationBreakStatus);
                }

                if (gCheatActive[34] || m_modelIndex == 0x21b)
                    ApplySpringForce(fSusForce, &aWheelDirections[i], &aWheelOffsets[i], aWheelRatios[i], fSusBias,
                                     &aWheelSpringForces[i]);
                else
                    ApplySpringCollision(fSusForce, &aWheelDirections[i], &aWheelOffsets[i], aWheelRatios[i], fSusBias,
                                         &m_wheelColPoint[i].normal, &aWheelSpringForces[i]);
            }
        }

        for (int i = 0; i < 4; i++) {
            aWheelSpeeds[i] = GetSpeedAtPoint(aWheelOffsets[i]);
            if (m_apWheelCollisionEntity[i])
                aWheelSpeeds[i] -= ((CPhysical*)m_apWheelCollisionEntity[i])->GetSpeedAtPoint(m_vWheelCollisionPos[i]);

            if (m_fWheelsSuspensionCompression[i] < 1.0f && m_wheelColPoint[i].normal.z > 0.35f)
                aWheelDirections[i] = -m_wheelColPoint[i].normal;
        }

        for (int i = 0; i < 4; i++) {
            float fSusDamping = m_pHandling->m_fSuspensionDampingLevel;
            if ((m_nHandlingFlags & 0x20000) && fSusDamping > 0.1f && fabsf(fForwardSpeed) < 0.15f)
                fSusDamping = 0.1f;

            if (aWheelRatios[i] < 0.99999f && !(m_autoFlags & 0x80))
                ApplySpringDamping(fSusDamping, aWheelSpringForces[i], &aWheelDirections[i], &aWheelOffsets[i],
                                   &aWheelSpeeds[i]);
        }

        nLoops--;

        if (m_modelIndex == 0x1b0 && nLoops > 0) {
            CColData* pColData = GetColModel()->m_pColData;
            float fDummy1, fDummy2;
            int nLineIndex[4] = {4, 7, 8, 11};

            // CDoor::GetExtraWheelPositions, inlined
            if (nLoops == 2) {
                aWheelRatios[0] = m_doors[4].m_openAngle;
                fDummy1 = m_doors[4].m_closedAngle;
                fDummy2 = m_doors[4].m_angle;
                aWheelRatios[1] = m_doors[4].m_prevAngle;
                aWheelRatios[2] = m_doors[5].m_openAngle;
                fDummy1 = m_doors[5].m_closedAngle;
                fDummy2 = m_doors[5].m_angle;
                aWheelRatios[3] = m_doors[5].m_prevAngle;
            } else if (nLoops == 1) {
                fDummy1 = m_doors[4].m_openAngle;
                aWheelRatios[0] = m_doors[4].m_closedAngle;
                aWheelRatios[1] = m_doors[4].m_angle;
                fDummy2 = m_doors[4].m_prevAngle;
                fDummy1 = m_doors[5].m_openAngle;
                aWheelRatios[2] = m_doors[5].m_closedAngle;
                aWheelRatios[3] = m_doors[5].m_angle;
                fDummy2 = m_doors[5].m_prevAngle;
                nLineIndex[0] = 5;
                nLineIndex[1] = 6;
                nLineIndex[2] = 9;
                nLineIndex[3] = 10;
            } else
                continue;

            for (int i = 0; i < 4; i++) {
                aWheelOffsets[i] = pColData->m_pLines[nLineIndex[i]].start +
                                   CVector(0.0f, 0.0f, -aWheelRatios[i] * m_aSuspensionLineLength[i]);
                aWheelOffsets[i] = Multiply3x3(SusMat(this), aWheelOffsets[i]);
                fDummy1 = 1.0f - m_aSuspensionSpringLength[i] / m_aSuspensionLineLength[i];
                aWheelRatios[i] = (aWheelRatios[i] - fDummy1) / (1.0f - fDummy1);
            }
        }
    }

    static const float BILLS_EXTENSION_LIMIT = 1.0f; // named only to match (a separate x87 constant)
    float fRoll = -1111.1f;
    float fSpeedLimit = 0.02f;
    float fRollForce = ROLL_ONTO_WHEELS_FORCE;
    if ((m_typeStatus >> 3) != 0 && (m_typeStatus >> 3) != 8) {
        fSpeedLimit = 0.04f;
        fRollForce *= 2.0f;
    }

    if (fForwardSpeed < fSpeedLimit && m_fWheelsSuspensionCompression[0] == BILLS_EXTENSION_LIMIT &&
        m_fWheelsSuspensionCompression[1] == BILLS_EXTENSION_LIMIT &&
        (m_fWheelsSuspensionCompression[2] < BILLS_EXTENSION_LIMIT || m_fWheelsSuspensionCompression[3] < BILLS_EXTENSION_LIMIT)) {
        fRoll = 1.0f;
    } else if (fForwardSpeed < fSpeedLimit && m_fWheelsSuspensionCompression[2] == BILLS_EXTENSION_LIMIT &&
               m_fWheelsSuspensionCompression[3] == BILLS_EXTENSION_LIMIT &&
               (m_fWheelsSuspensionCompression[0] < BILLS_EXTENSION_LIMIT || m_fWheelsSuspensionCompression[1] < BILLS_EXTENSION_LIMIT)) {
        fRoll = -1.0f;
    }

    if (fRoll > -1000.0) {
        CVector vecTempRight = CrossProduct(SusFwd(SusMat(this)), CVector(0.0f, 0.0f, 1.0f));
        if (fabsf(DotProduct(SusRight(SusMat(this)), vecTempRight)) < 0.6f) {
            CVector vecRollForce = fRollForce * fRoll * m_turnMass * SusUp(SusMat(this));
            CVector vecRollPoint = gModelInfos[m_modelIndex]->m_pColModel->m_vecMax.x * SusRight(SusMat(this));
            ApplyTurnForce(vecRollForce, vecRollPoint);
            vecRollForce = fRollForce * fRoll * m_mass * CrossProduct(CVector(0.0f, 0.0f, 1.0f), SusFwd(SusMat(this)));
            ApplyMoveForce(vecRollForce);
        }
    }
}

// 0x6def80
CAutomobile::CAutomobile(int model, int createdBy, bool setupSuspension) : CVehicle(createdBy) {
    m_damageManager.Reset();
    this->m_damageManager.m_fWheelDamageEffect = 0.5f;
    memset(m_doors, 0, 0x90);
    m_panels[0].field_0 = -1;
    m_panels[2].field_0 = -1;
    m_panels[1].field_0 = -1;
    // m_swingingChassis (0x18 bytes at 0x70c): the original zeroes it as six dwords
    m_swingingChassis.m_openAngle = 0.0f;
    m_swingingChassis.m_closedAngle = 0.0f;
    m_swingingChassis.m_dirn = 0;
    m_swingingChassis.m_axis = 0;
    m_swingingChassis.m_doorState = 0;
    m_swingingChassis.m_angle = 0.0f;
    m_swingingChassis.m_prevAngle = 0.0f;
    m_swingingChassis.m_angVel = 0.0f;
    CVehicleModelInfo* mi = (CVehicleModelInfo*)gModelInfos[model];
    int handlingId = (short)mi->m_nHandlingId;
    this->m_fBurnTimer = 0.0f;
    this->m_nVehicleSubType = 0;
    this->m_nVehicleType = 0;
    this->m_doingBurnout = 0;
    if (CAutomobile::m_sAllTaxiLights)
        this->m_autoFlags |= 1;
    else
        this->m_autoFlags &= ~1;
    this->m_autoFlags = (this->m_autoFlags & 1) | 0x30;
    CVehicle::SetModelIndex(model);
    this->SetupModelNodes();
    tHandlingData* h = &gHandlingMgr.m_aVehicleHandling[(unsigned char)handlingId];
    this->m_pHandling = h;
    this->m_nHandlingFlags = h->m_nHandlingFlags;
    if ((h->m_nHandlingFlags & 0x10000) && !(rand() & 3))
        AddVehicleUpgrade(gModel);
    tFlyingHandlingData* fh = gHandlingMgr.GetFlyingPointer((unsigned char)handlingId);
    this->m_fBrakeCount = 20.0f;
    this->m_GasPedalAudioRevs = 0.0f;
    this->m_fIntertiaValue1 = 0.0f;
    this->m_pFlyingHandlingData = fh;
    this->m_fIntertiaValue2 = 0.0f;
    mi->ChooseVehicleColour((char*)&m_nPrimaryColor, (char*)&m_nSecondaryColor, (char*)&m_nTertiaryColor, (char*)&m_nQuaternaryColor, 1);
    // door / panel setup (angles from the model flags at handling +0xcc)
    this->m_vehicleFlagBytes[1] &= 0xf0;
    unsigned mf = this->m_pHandling->m_nModelFlags;
    if (mf & 1) this->m_vehicleFlagBytes[1] |= 1;
    if (mf & 8) this->m_vehicleFlagBytes[1] |= 4;
    if (mf & 2) this->m_vehicleFlagBytes[1] |= 2;
    if (mf & 4) this->m_vehicleFlagBytes[1] |= 8;
    const float A = -(PI * 2.0f / 5.0f), B = (PI * 2.0f / 5.0f), C = -HALF_PI, D = HALF_PI;
    const float E = -0.94247788f, F = 0.94247788f;
    this->m_doors[2].m_axis = 2;
    bool wide = (this->m_vehicleFlagBytes[1] & 2) != 0;
    this->m_doors[2].m_openAngle = wide ? C : A;
    this->m_doors[2].m_dirn = 0x14;
    this->m_doors[2].m_closedAngle = 0.0f;
    this->m_doors[3].m_dirn = 0x14;
    this->m_doors[3].m_openAngle = wide ? D : B;
    this->m_doors[3].m_closedAngle = 0.0f;
    this->m_doors[3].m_axis = 2;
    if (this->m_modelIndex == 0x1b0) {
        this->m_doors[4].m_openAngle = 1.0f;
        this->m_doors[4].m_closedAngle = 1.0f;
        this->m_doors[4].m_angle = 1.0f;
        this->m_doors[4].m_prevAngle = 1.0f;
        this->m_doors[5].m_openAngle = 1.0f;
        this->m_doors[5].m_closedAngle = 1.0f;
        this->m_doors[5].m_angle = 1.0f;
        this->m_doors[5].m_prevAngle = 1.0f;
        ((char*)GetFirstObject(this->m_aCarNodes[6]))[2] = 0;
        ((char*)GetFirstObject(this->m_aCarNodes[3]))[2] = 0;
    } else {
        this->m_doors[4].m_axis = 2;
        if (this->m_vehicleFlagBytes[1] & 1) {
            this->m_doors[4].m_openAngle = C;
            this->m_doors[4].m_dirn = 0x10;
            this->m_doors[5].m_dirn = 0x13;
            this->m_doors[4].m_closedAngle = 0.0f;
            this->m_doors[5].m_openAngle = D;
        } else {
            this->m_doors[4].m_dirn = 0x14;
            this->m_doors[4].m_openAngle = A;
            this->m_doors[4].m_closedAngle = 0.0f;
            this->m_doors[5].m_dirn = 0x14;
            this->m_doors[5].m_openAngle = B;
        }
        this->m_doors[5].m_axis = 2;
        this->m_doors[5].m_closedAngle = 0.0f;
    }
    mf = this->m_pHandling->m_nModelFlags;
    this->m_doors[0].m_axis = 0;
    if (mf & 0x10) {
        this->m_doors[0].m_openAngle = E;
        this->m_doors[0].m_dirn = 0x24;
    } else {
        this->m_doors[0].m_openAngle = F;
        this->m_doors[0].m_dirn = 0x21;
    }
    this->m_doors[0].m_closedAngle = 0.0f;
    mf = this->m_pHandling->m_nModelFlags;
    if (mf & 0x20) {
        this->m_doors[1].m_dirn = 0x15;
        this->m_doors[1].m_openAngle = A;
    } else if (mf & 0x40) {
        this->m_doors[1].m_dirn = 0x12;
        this->m_doors[1].m_openAngle = D;
    } else {
        this->m_doors[1].m_dirn = 0x14;
        this->m_doors[1].m_openAngle = E;
    }
    this->m_doors[1].m_axis = 0;
    this->m_doors[1].m_closedAngle = 0.0f;
    if (this->m_pHandling->m_nModelFlags & 0x100) {
        CDamageManager* dm = &m_damageManager;
        dm->SetDoorStatus(2, 4);
        dm->SetDoorStatus(3, 4);
        dm->SetDoorStatus(4, 4);
        dm->SetDoorStatus(5, 4);
    }
    float* r = this->DoorRotation;
    for (int n = 6; n; n--, r++) {
        float f = (float)(rand() / 32767.0);
        *r = (float)(f * 0.30000001192092896 - 0.15000000596046448);
    }
    short m = this->m_modelIndex;
    if (m == 0x20d && this->m_aCarNodes[21]) {
        if (m_panels[0].field_0 == -1)
            m_panels[0].InitialisePanel(0x15, 2, 1.0f);
    } else if (m == 0x213 && this->m_aCarNodes[17]) {
        if (m_panels[0].field_0 == -1)
            m_panels[0].InitialisePanel(0x11, 1, 1.0f);
    }
    if (this->m_nHandlingFlags & 0x10000000) {
        float v = 0.02f;
        m_swingingChassis.m_doorState = 1;
        m = this->m_modelIndex;
        if (m == 0x256 || m == 0x1a3)
            v = 0.03f;
        else if (m == 0x199)
            v = 0.01f;
        m_swingingChassis.m_axis = 2;
        this->m_swingingChassis.m_dirn = 0xc4;
        m_swingingChassis.m_openAngle = (v * PI);
        m_swingingChassis.m_closedAngle = (-v * PI);
    } else if (this->m_modelIndex == 0x220) {
        m_swingingChassis.m_openAngle = (PI / 10.0f);
        this->m_swingingChassis.m_dirn = 0x184;
        m_swingingChassis.m_axis = 2;
        m_swingingChassis.m_doorState = 1;
        m_swingingChassis.m_closedAngle = -(PI / 10.0f);
    }
    // m_moveForce and m_turnForce (0x8b4..0x8cb): zeroed as six floats
    m_moveForce.x = m_moveForce.y = m_moveForce.z = 0.0f;
    m_turnForce.x = m_turnForce.y = m_turnForce.z = 0.0f;
    tHandlingData* hd = this->m_pHandling;
    this->m_mass = hd->m_fMass;
    this->m_turnMass = hd->m_fTurnMass;
    this->m_vecCentreOfMass.x = hd->m_vecCentreOfMass.x;
    this->m_vecCentreOfMass.y = hd->m_vecCentreOfMass.y;
    this->m_elasticity = 0.05f;
    this->m_vecCentreOfMass.z = hd->m_vecCentreOfMass.z;
    this->m_buoyancyConstant = hd->m_fBuoyancyConstant;
    if (0.01f < hd->m_fDragMult)
        this->m_airResistance = (float)(hd->m_fDragMult * 0.5 / 1000.0);
    else
        this->m_airResistance = hd->m_fDragMult;
    this->m_wMiscComponentAngle = 0;
    this->m_wMiscComponentAnglePrev = 0;
    this->m_fRotationBalance = 0.0f;
    this->m_nBusDoorTimerEnd = 0;
    this->m_fAircraftGoToHeading = 0.0f;
    this->m_nBusDoorTimerStart = 0;
    this->m_steerAngle = 0.0f;
    this->field_928 = 0;
    this->m_gasPedal = 0.0f;
    this->m_brakePedal = 0.0f;
    this->m_GasPedalAudioRevs = 0.0f;
    this->m_PrevSpeed = 0.0f;
    for (int i = 0; i < 4; i++) {
        this->m_apWheelCollisionEntity[i] = 0;
        this->m_vWheelCollisionPos[i].x = 0.0f;
        this->m_vWheelCollisionPos[i].y = 0.0f;
        this->m_vWheelCollisionPos[i].z = 0.0f;
        this->m_fWheelsSuspensionCompression[i] = 1.0f;
        this->m_fWheelsSuspensionCompressionPrev[i] = 1.0f;
        this->m_WheelStates[i] = 0;
        this->m_wheelSkidmarkType[i] = 0;
        this->m_WheelCounts[i] = 0.0f;
        this->m_wheelRotation[i] = 0.0f;
        this->m_wheelSpeed[i] = 0.0f;
        this->m_fWheelBurnoutSpeed[i] = 0.0f;
        m_wheelSkidmarkBloodState[i] = 0;
    }
    this->m_fFrontHeightAboveRoad = 0.0f;
    this->m_wheelCountPair = 0;
    this->m_fRearHeightAboveRoad = 0.0f;
    this->m_NumDriveWheelsOnGroundLastFrame = 0;
    this->m_fCarTraction = 1.0f;
    this->m_fTireTemperature = 1.0f;
    if (setupSuspension)
        SetupSuspensionLines();
    this->m_typeStatus = (this->m_typeStatus & 7) | 0x10;
    this->m_nNumPassengers = 0;
    if (this->m_nDoorLock == 1 && IsLawEnforcementVehicle())
        this->m_nDoorLock = 5;
    m = this->m_modelIndex;
    this->m_fDoomVerticalRotation = 0.0f;
    this->m_harvesterParticleCounter = 0;
    this->m_fDoomHorizontalRotation = 0.05f;
    this->m_fPropRotate = 0.0f;
    this->m_fForcedOrientation = -1.0f;
    this->RightDoorOpenForDriveBys = 0.0f;
    this->LeftDoorOpenForDriveBys = 0.0f;
    if ((unsigned short)m == 0xfffe) {
        // the frames at +0x650 / +0x65c: the second hidden, the first moved next to it
        ((char*)GetFirstObject(this->m_aCarNodes[5]))[2] = 0;
        if ((unsigned short)this->m_modelIndex == 0xfffe) { // sic: tested again
            CMatrix a;
            a.m_attached = 0;
            a.m_ownsAttached = 0;
            a.Attach(&this->m_aCarNodes[2]->modelling, 0);
            CMatrix b(&this->m_aCarNodes[5]->modelling, 0);
            a.SetTranslate(b.pos.x + 0.1f, 0.0f, b.pos.z);
            a.UpdateRW();
            b.~CMatrix();
            a.~CMatrix();
        }
    } else if (m == 0x1b0)
        this->m_physicalFlags |= 0x840000;
    this->m_exhaustNitroFxSystem[0] = 0;
    this->m_exhaustNitroFxSystem[1] = 0;
    GetVehicleAudio().Initialise(this);
    this->m_heliDustFxTimeConst = 0.0f;
    this->m_fireParticleCounter = 0;
}

// 0x6df890 target: ??_GCAutomobile@@UAEPAXI@Z

// 0x6dfe40
void CAutomobile::ProcessControl() {
    // Naming this constant keeps MSVC from hoisting a shared fld1.
    static const float fullExtension = 1.0f;
    char forceExplosion = 0; // [ebp-0x24] for 0x6d5000
    int flags = 0;
    if (m_vehicleLowerFlagBytes[3] & 2)
        flags = 1;
    CColData* colData = GetColModel()->m_pColData;
    m_autoFlags &= 0xbf;
    m_vehicleLowerFlagBytes[0] &= 0xfd;
    m_doingBurnout = 0;
    m_vehicleFlagBytes[1] &= 0xdf;
    GetVehicleAudio().Service();
    int type = m_nVehicleSubType;
    if (type == 4 || type == 3) {
        char c = m_autoPilot.m_nCarMission;
        if ((c == 0x39 || c == 0x3a ||
             ((m_typeStatus & 0xf8) == 0 && m_fHealth < 250.0 && m_fireParticleCounter == 2)) &&
            (m_typeStatus & 0xf8) != 0x28 &&
            ((m_collisionImpulse > 0.0f && m_vecLastCollisionImpactVelocity.z > 0.0f) || !IsInAir()) &&
            (m_vecMoveSpeed.z >= 0.0f || (m_physicalFlags & 0x100)))
            forceExplosion = 1;
    }
    if (gCheatActive[91] && (m_typeStatus & 0xf8) == 0 && (m_modelIndex == 0x1a4 || m_modelIndex == 0x1b6))
        flags += 0x10;
    if (gCheatActive[53] || (flags & 0x10)) {
        m_nHandlingFlags |= 0x80000;
        m_nNitroBoosts = 0x65;
    }
    if (m_vehicleFlagBytes[1] & 2)
        ProcessAutoBusDoors();
    ProcessCarAlarm();
    UpdateClumpAlpha();
    UpdatePassengerList();
    if (m_driver) {
        if (!(m_vehicleLowerFlagBytes[0] & 0x20) && (m_bombFlags & 7) == 5) {
            m_wBombTimer = 1000;
            CEntity* e = m_pWhoInstalledBombOnMe;
            m_pWhoDetonatedMe = e;
            if (e)
                e->RegisterReference((&m_pWhoDetonatedMe));
        }
        m_vehicleLowerFlagBytes[0] |= 0x20;
    } else {
        m_vehicleLowerFlagBytes[0] &= 0xdf;
    }
    if (m_nNumPassengers > 0 && IsUpsideDown())
        IsStillAndNotOnItsSide();
    if (ProcessAI(&flags))
        return;
    bool stopped = false;

    unsigned char status = m_typeStatus >> 3;
    if (status == 4 || status == 5) {
        char forceStop = 0;
        if (!(m_vehicleFlagBytes[3] & 1) && m_vecMoveSpeed.x == 0.0f && m_vecMoveSpeed.y == 0.0f &&
            m_vecMoveSpeed.z == 0.0f &&
            // sic: the same wheel (+0x7f0) four times
            (m_fWheelsSuspensionCompressionPrev[3] != fullExtension ||
             m_fWheelsSuspensionCompressionPrev[3] != fullExtension ||
             m_fWheelsSuspensionCompressionPrev[3] != fullExtension ||
             m_fWheelsSuspensionCompressionPrev[3] != fullExtension))
            forceStop = 1;
        float moveLimit, turnLimit, forceLimit;
        if (m_nVehicleSubType == 4) {
            if (GetDamageImpulseMagnitude() > 0.0f && GetDamageEntity() && (GetDamageEntity()->m_typeStatus & 7) == 2)
                moveLimit = 0.003f;
            else
                moveLimit = 0.009f;
            turnLimit = 0.003f;
            forceLimit = 0.1f;
        } else if (status == 5) {
            moveLimit = 0.006f;
            turnLimit = 0.0015f;
            forceLimit = 0.015f;
        } else {
            moveLimit = 0.003f;
            turnLimit = 0.00090000004f;
            forceLimit = 0.005f;
        }
        // Keep separate references for the x87 operand order before and after averaging.
        const CVector& previousForce = m_vecForce;
        m_vecForce = (previousForce + m_vecMoveSpeed) * 0.5f;
        m_vecTorque = (m_vecTurnSpeed + m_vecTorque) * 0.5f;
        const CVector& velocity = m_vecForce;
        if ((velocity.MagnitudeSqr() <= SqCar(gTimeStep * moveLimit) &&
             m_vecTorque.MagnitudeSqr() <= SqCar(gTimeStep * turnLimit) &&
             GetDistanceTravelled() < forceLimit &&
             !(GetDamageImpulseMagnitude() > 0.0f && GetDamageEntity() && (GetDamageEntity()->m_typeStatus & 7) == 3) &&
             !((m_physicalFlags & 0x100) && (*PLACEABLE_POS(this) - *PLACEABLE_POS(&gCamera)).MagnitudeSqr() < 2500.0f)) ||
            forceStop) {
#ifdef GTA_PORT
            // Port: the 10-frame wait before a car is put to rest counted frames (docs/fps V18): 30 fps ticks until
            // it is reached; at rest (10, clamped back each frame) it still counts every frame, as the original.
            if (Port30Tick() || m_restFrames >= 10)
#endif
            m_restFrames++;
            if (m_restFrames > 10 || forceStop) {
                if (!MapCouldMoveInThisArea(PLACEABLE_POS(this)->x, PLACEABLE_POS(this)->y)) {
                    if (!forceStop || m_restFrames > 10)
                        m_restFrames = 10;
                    stopped = 1;
                    m_vecMoveSpeed = MakeVector(0.0f, 0.0f, 0.0f);
                    m_vecTurnSpeed = MakeVector(0.0f, 0.0f, 0.0f);
                }
            }
        } else {
            m_restFrames = 0;
        }
        if ((m_pHandling->m_nModelFlags & 0x2000000) && m_wheelSpeed[1] > 0.0f) {
            stopped = 0;
            m_restFrames = 0;
        } else if ((m_modelIndex == 0x1bf || m_modelIndex == 0x1a1) && !(char&)m_nNumContactWheels && m_collisionImpulse <= 0.0f) {
            stopped = 0;
            m_restFrames = 0;
        } else if (m_modelIndex == 0x21b ||
                   (gCheatActive[34] && ((m_fWheelsSuspensionCompression[0] < 1.0f && (char)m_wheelColPoint[0].surfaceB == 0x27) ||
                                      (m_fWheelsSuspensionCompression[1] < 1.0f && (char)m_wheelColPoint[1].surfaceB == 0x27) ||
                                      (m_fWheelsSuspensionCompression[2] < 1.0f && (char)m_wheelColPoint[2].surfaceB == 0x27) ||
                                      (m_fWheelsSuspensionCompression[3] < 1.0f && (char)m_wheelColPoint[3].surfaceB == 0x27)))) {
            stopped = 0;
            m_restFrames = 0;
        }
    }
    for (int i = 0; i < 4; i++) {
        if (m_apWheelCollisionEntity[i]) {
            m_vehicleLowerFlagBytes[0] |= 2;
            if (!bForceProcessControl && (bool)((m_apWheelCollisionEntity[i]->m_flags >> 5) & 1)) {
                m_flags |= 0x40;
                return;
            }
        }
    }
    if (m_vehicleLowerFlagBytes[0] & 2) {
        stopped = 0;
        m_restFrames = 0;
    }
    VehicleDamage(0.0f, 0, 0, 0, 0, 0x31);
    status = m_typeStatus >> 3;
    if (status == 0 && (m_modelIndex == 0x197 || m_modelIndex == 0x259)) {
        FireTruckControl(0);
    } else if (m_modelIndex == 0x1b0 || m_modelIndex == 0x234) {
        TankControl();
    } else if (m_modelIndex == 0x1bb || m_modelIndex == 0x1e6 || m_modelIndex == 0x196 || m_modelIndex == 0x20c || m_modelIndex == 0x250 || m_modelIndex == 0x212) {
        if (UpdateMovingCollision(-1.0f))
            stopped = 0;
    } else if (m_modelIndex == 0x20d || m_modelIndex == 0x213) {
        TowTruckControl();
    } else if (m_nHandlingFlags & 0x20000) {
        HydraulicControl();
    } else if ((gCheatActive[28] || (flags & 0x10)) && status == 0 &&
               ((CVector*)(&m_vecMoveSpeed.x))->MagnitudeSqr() > 0.2f * 0.2f) {
        BoostJumpControl();
    }
    if (m_nHandlingFlags & 0x80000) {
        NitrousControl(0);
    } else {
        if (m_exhaustNitroFxSystem[0]) {
            m_exhaustNitroFxSystem[0]->Kill();
            m_exhaustNitroFxSystem[0] = 0;
        }
        if (m_exhaustNitroFxSystem[1]) {
            m_exhaustNitroFxSystem[1]->Kill();
            m_exhaustNitroFxSystem[1] = 0;
        }
    }
    if (FindPlayerVehicle(-1, false) == this && CPad::GetPad(0)->CarGunJustDown()) {
        unsigned char b = m_bombFlags;
        if ((b & 7) == 1) {
            m_bombFlags = (b & 0xfc) | 4;
            m_wBombTimer = 7000;
            m_pWhoDetonatedMe = (CEntity*)FindPlayerPed(-1);
            ShowGarageMessage("GA_12", -1, 3000, -1);
        } else if ((b & 7) == 2) {
            m_bombFlags = (b & 0xfd) | 5;
            ShowGarageMessage("GA_12", -1, 3000, -1);
        }
    }

    if (stopped) {
        SkipPhysics();
        m_vehicleFlagBytes[3] &= 0xde;
        m_fTireTemperature = 1.0f;
    } else {
        if (!(m_vehicleFlagBytes[3] & 1))
            ProcessControlCollisionCheck(1);
        bool wasCollided = (m_physicalFlags >> 8) & 1;
        bool flag1c = (m_flags >> 12) & 1;
        bool onGround = false;
        if (m_collisionImpulse > 0.0f && m_vecLastCollisionImpactVelocity.z > (double)0.1f)
            onGround = true;
        CPhysical::ProcessControl();
        if (m_modelIndex == 0x1cc) {
            int id = (short)((CVehicleModelInfo*)gModelInfos[0x1cc])->m_nHandlingId;
            ProcessBoatControl(gHandlingMgr.GetBoatPointer(id),
                               &m_fDoomVerticalRotation, flag1c, onGround);
            if (m_physicalFlags & 0x100)
                m_physicalFlags |= 0x8000000;
            else
                m_physicalFlags &= ~0x8000000;
        } else {
            ProcessBuoyancy();
        }
        if (!wasCollided && (m_physicalFlags & 0x100)) {
            CPed* driver = m_driver;
            if (driver && driver->IsPlayer()) {
                ((CPlayerPed*)m_driver)->ResetPlayerBreath();
            } else {
                for (int i = 0; i < m_nMaxPassengers; i++) {
                    CPed* p = m_passengers[i];
                    if (p && p->IsPlayer())
                        ((CPlayerPed*)m_passengers[i])->ResetPlayerBreath();
                }
            }
        }
        if (m_modelIndex == 0x1d0)
            ProcessFlyingCarStuff();
        if (!(m_autoFlags & 0x80)) {
            for (int i = 0; i < 4; i++) {
                float k = 1.0f - m_aSuspensionSpringLength[i] / m_aSuspensionLineLength[i];
                m_fWheelsSuspensionCompression[i] = (m_fWheelsSuspensionCompression[i] - k) / (1.0f - k);
            }
        }
        ProcessSuspension();
        // the wheel contact points (offsets from the centre) and their speeds
        CVector pts[4], speeds[4];
        for (int i = 0; i < 4; i++) {
            if (m_fWheelsSuspensionCompression[i] < 1.0f) {
                m_wheelSkidmarkMuddy[i] = 0;
                CSurfaceEntry::SkidmarkType s = gSurfaceInfos.GetSkidmarkType(m_wheelColPoint[i].surfaceB);
                m_wheelSkidmarkType[i] = s;
                if (s == CSurfaceEntry::SKIDMARK_SANDY)
                    m_wheelSkidmarkMuddy[i] = 1;
                CVector* pos = GetPosition();
                CVector* cp = &m_wheelColPoint[i].point;
                pts[i] = MakeVector(cp->x - pos->x, cp->y - pos->y, cp->z - pos->z);
            } else if (colData->m_flags & 1) {
                CVector tmp;
                pts[i] = colData->m_pDisks[i].start;
                pts[i].z -= colData->m_pDisks[i].startRadius;
                pts[i] = *Multiply3x3_MV(&tmp, &GetMatrixRef(), &pts[i]);
            } else {
                CVector tmp;
                CColLine* line = colData->m_pLines + i;
                pts[i] = *Multiply3x3_MV(&tmp, &GetMatrixRef(), &line->end);
            }
        }
        for (int i = 0; i < 4; i++) {
            speeds[i] = GetSpeedAtPoint(pts[i]);
            if (m_apWheelCollisionEntity[i]) {
                speeds[i] -= ((CPhysical*)m_apWheelCollisionEntity[i])->GetSpeedAtPoint(m_vWheelCollisionPos[i]);
                m_apWheelCollisionEntity[i] = 0;
            }
        }
        const CVector& move = m_vecMoveSpeed;
        float fwdSpeed = DotProduct(move, m_matrix->up);
        if ((m_vehicleFlagBytes[3] & 0x20) && m_gasPedal > (double)0.4f && m_brakePedal < (double)0.1f &&
            fwdSpeed > 0.15f && this == FindPlayerVehicle(-1, false) &&
            gCamera.m_cams[gCamera.m_nActiveCam].GetMode() != 0x10) {
            if ((m_typeStatus & 0xf8) == 0 && !(m_pHandling->m_nModelFlags & 2)) {
                unsigned t = m_nBusDoorTimerEnd;
                if (t) {
                    if (t > (unsigned)(gTimeStep / 50.0 * 1000.0))
                        m_nBusDoorTimerEnd = t - GetTimeElapsedInMilliseconds();
                    else
                        m_nBusDoorTimerEnd = 0;
                } else {
                    m_nBusDoorTimerEnd = 1000;
                }
            }
            if ((m_fWheelsSuspensionCompression[0] < 1.0f || m_fWheelsSuspensionCompression[2] < 1.0f) && (m_fWheelsSuspensionCompression[1] < 1.0f || m_fWheelsSuspensionCompression[3] < 1.0f)) {
#ifdef GTA_PORT
                // Port: the gear-change pitch impulse was applied per frame, with no time step (docs/fps V7).
                ApplyTurnForce(-0.008f * MinCar(m_turnMass, 2500.0f) * PortK() * GetMatrixRef().at, -1.0f * GetMatrixRef().up);
#else
                ApplyTurnForce(-0.008f * MinCar(m_turnMass, 2500.0f) * GetMatrixRef().at, -1.0f * GetMatrixRef().up);
#endif
            }
        }
        float brakeForce = m_pHandling->m_fBrakeDeceleration * m_brakePedal * gTimeStep;
        m_NumDriveWheelsOnGroundLastFrame = m_NumDriveWheelsOnGround;
        m_nNumContactWheels = 0;
        m_NumDriveWheelsOnGround = 0;
        for (int i = 0; i < 4; i++) {
            if (m_fWheelsSuspensionCompression[i] < 1.0f)
                m_WheelCounts[i] = 4.0f;
            else
                m_WheelCounts[i] = m_WheelCounts[i] - gTimeStep > 0.0f ? m_WheelCounts[i] - gTimeStep : 0.0f;
            if (m_WheelCounts[i] > 0.0f) {
                m_nNumContactWheels++;
                switch (m_pHandling->m_transmissionData.m_nDriveType) {
                    case '4':
                        m_NumDriveWheelsOnGround++;
                        break;
                    case 'F':
                        if (i == 0 || i == 2)
                            m_NumDriveWheelsOnGround++;
                        break;
                    case 'R':
                        if (i == 1 || i == 3)
                            m_NumDriveWheelsOnGround++;
                        break;
                }
            }
        }
        unsigned char gearState = 0;
        if ((m_nHandlingFlags & 0x80000) && m_fTireTemperature < 0.0f)
            gearState = 2;
        else if ((flags & 1) || gCheatActive[28])
            gearState = 1;
        float accel = 0.0f;
        if ((m_vehicleFlagBytes[0] & 0x10) && !(m_pHandling->m_nModelFlags & 0x6000000)) {
            accel = m_pHandling->m_transmissionData.CalcDriveAcceleration(&m_gasPedal, &m_currentGear, &m_gearChangeTime, &fwdSpeed, &m_fIntertiaValue1, &m_fIntertiaValue2, m_NumDriveWheelsOnGround, gearState);
            accel = accel / m_fVelocityFrequency;
        }
        float traction;
        if ((m_typeStatus & 0xf8) == 0x18)
            traction = m_fCarTraction * gTractionScale_Automobile * m_pHandling->m_fTractionMultiplier * 0.25;
        else
            traction = m_pHandling->m_fTractionMultiplier * gTractionScale_Automobile * 0.25;
        traction = traction / m_fVelocityFrequency;
        if (gCheatActive[28])
            traction = 4.0 * traction;
        else if (m_modelIndex == 0x21b && ((CPlane*)this)->m_fAccelerationBreakStatus == 0.0f)
            traction = 4.0 * traction;
        if (this != FindPlayerVehicle(-1, false) && ((flags & 1) || gCheatActive[28])) {
            traction = traction * (double)1.2f;
            accel = accel * (double)1.4f;
            if ((flags & 2) || gCheatActive[28]) {
                traction = traction * (double)1.3f;
                accel = (double)1.4f * accel;
            }
        }
        if (gHighSpeedGripMult > 0.0f) {
            float factor;
            if (fwdSpeed > 0.01f && (m_WheelCounts[0] > 0.0f || m_WheelCounts[1] > 0.0f) && (m_typeStatus & 0xf8) == 0) {
                float sideSpeed = DotProduct(move, m_matrix->right);
                CColPoint cp;
                cp.surfaceA = 0x3c;
                cp.surfaceB = 1;
                float q = gHighSpeedGripMult * 4.0 * traction * gSurfaceInfos.GetAdhesiveLimit(&cp);
                q = q / (fwdSpeed * fwdSpeed);
                factor = (1.0 < q) ? 1.0f : q;
                float a = asin(factor);
                factor = a / (m_pHandling->m_fSteeringLock * PI / 180.0);
                if ((m_steerAngle < 0.0f && sideSpeed > (double)0.05f) || (m_steerAngle > 0.0f && sideSpeed < (double)-0.05f) || (m_vehicleFlagBytes[0] & 0x20))
                    factor = 1.0f;
                if (1.0 < factor)
                    factor = 1.0f;
            } else {
                factor = 1.0f;
            }
            m_steerAngle = factor * m_steerAngle;
        }
        bool rearFirst = (m_nHandlingFlags >> 23) & 1;
        float angle;
        if (!rearFirst) {
            angle = (m_nHandlingFlags & 0x20) ? -999.0f : m_steerAngle;
            ProcessCarWheelPair(0, 2, angle, speeds, pts, traction, accel, brakeForce, 1);
        }
        if (m_nHandlingFlags & 0x20)
            angle = -m_steerAngle;
        else if (m_nHandlingFlags & 0x40)
            angle = m_f2ndSteerAngle;
        else
            angle = -999.0f;
        ProcessCarWheelPair(1, 3, angle, speeds, pts, traction, accel, brakeForce, 0);
        if (rearFirst) {
            angle = (m_nHandlingFlags & 0x20) ? -999.0f : m_steerAngle;
            ProcessCarWheelPair(0, 2, angle, speeds, pts, traction, accel, brakeForce, 1);
        }
        status = m_typeStatus >> 3;
        if (status == 0) {
            ((CVehicle*)this)->ProcessSirenAndHorn(!(m_nHandlingFlags & 0x20000) && !gCheatActive[28] && !(flags & 0x10));
        } else {
            unsigned short w = m_nAlarmState;
#ifdef GTA_PORT
            // Port: the 45-frame honk (and its pattern index) counted frames (docs/fps V8, S12): 30 fps ticks.
            if ((w == 0 || w == 0xffff || status == 5) && m_hornTimer && Port30Tick())
#else
            if ((w == 0 || w == 0xffff || status == 5) && m_hornTimer)
#endif
                m_hornTimer--;
        }
        if (m_modelIndex != 0x1d0)
            ProcessFlyingCarStuff();
    }
    ProcessCarOnFireAndExplode(forceExplosion);
#ifdef GTA_PORT
    // Port: traffic was cleared for the player's siren every 8th frame (docs/fps V30): every 8th 30 fps frame.
    unsigned sirenFrame30;
    if ((m_vehicleLowerFlagBytes[1] & 0x80) && PortFrame30(&sirenFrame30) && (sirenFrame30 & 7) == 5 && UsesSiren() &&
        m_modelIndex != 0x1a7 && FindPlayerVehicle(-1, false) == this)
#else
    if ((m_vehicleLowerFlagBytes[1] & 0x80) && (CTimer::m_FrameCounter & 7) == 5 && UsesSiren() &&
        m_modelIndex != 0x1a7 && FindPlayerVehicle(-1, false) == this)
#endif
        MakeWayForCarWithSiren(this);

    // wheel compression and skid effects (pad shake), the averaged wheel spin
    float maxCompress = 0.0f, maxSkid = 0.0f;
    float speedSq = m_vecMoveSpeed.y * m_vecMoveSpeed.y + m_vecMoveSpeed.x * m_vecMoveSpeed.x + m_vecMoveSpeed.z * m_vecMoveSpeed.z;
    float spin = 0.0f;
    for (int i = 0; i < 4; i++) {
        float d = m_fWheelsSuspensionCompressionPrev[i] - m_fWheelsSuspensionCompression[i];
#ifdef GTA_PORT
        // Port: the bump rumble compared the suspension change of one frame with 0.3 (docs/fps V29): the change is
        // taken per 30 fps frame (also the rumble strength below).
        if (PortK() != 1.0f)
            d /= PortK();
#endif
        if (d > 0.3f && !(flags & 8) && speedSq > 0.2f * 0.2f) {
            m_damageManager.GetWheelStatus(i); // sic: result unused
            if (d > maxCompress)
                maxCompress = d;
        }
        if (m_fWheelsSuspensionCompression[i] < 1.0f && (m_typeStatus & 0xf8) == 0) {
            float s = (float)gSurfaceInfos.GetRoughness(m_wheelColPoint[i].surfaceB) * (double)0.1f;
            if (!(maxSkid > s))
                maxSkid = s;
        }
        if (m_WheelCounts[i] <= 0.0f && (m_gasPedal > 0.5f || m_gasPedal < -0.5f) &&
            (((i == 0 || i == 2) && gHandlingMgr.m_aVehicleHandling[*m_pHandlingData].m_transmissionData.m_nDriveType != 'R') ||
             ((i == 1 || i == 3) && gHandlingMgr.m_aVehicleHandling[*m_pHandlingData].m_transmissionData.m_nDriveType != 'F')))
            spin = spin + CVehicle::WHEELSPIN_INAIR_TARGET_RATE;
        else if (m_WheelStates[i] == 1) // +0x968
            spin = spin + CVehicle::WHEELSPIN_TARGET_RATE;
        m_fWheelsSuspensionCompressionPrev[i] = m_fWheelsSuspensionCompression[i];
        m_fWheelsSuspensionCompression[i] = 1.0f;
    }
    if (m_pHandling->m_transmissionData.m_nDriveType == '4')
        spin = spin * 0.25;
    else
        spin = spin * 0.5;
    float r;
    if (spin < m_fWheelSpinForAudio)
        r = pow(CVehicle::WHEELSPIN_FALL_RATE, gTimeStep);
    else
        r = pow(CVehicle::WHEELSPIN_RISE_RATE, gTimeStep);
    m_fWheelSpinForAudio = (1.0f - r) * spin + m_fWheelSpinForAudio * r;
    if ((gTimeMs & 0x7ff) > 800) {
        if (maxSkid >= 0.29f)
            maxCompress = 0.0f;
        maxSkid = 0.0f;
    }
    if (!(flags & 8) && (maxCompress > 0.0f || maxSkid > 0.0f) && (m_typeStatus & 0xf8) == 0) {
        float s = m_vecMoveSpeed.y * m_vecMoveSpeed.y + m_vecMoveSpeed.x * m_vecMoveSpeed.x + m_vecMoveSpeed.z * m_vecMoveSpeed.z;
        if (s > 0.1f * 0.1f) {
            s = sqrtf(s);
            // Promoting the truncated duration to int keeps the two StartShake calls separate.
            if (maxCompress > 0.0f) {
                double f = maxCompress * 200.0 * s * 2000.0 / m_mass + 100.0;
                if (250.0 < f)
                    f = 250.0;
                unsigned char freq = (unsigned char)(int)f;
                int time = (unsigned short)(int)(gTimeStep * 20000.0 / (int)freq);
                CPad::GetPad(0)->StartShake(time, freq, 0);
            } else {
                double f = maxSkid * 200.0 * s * 2000.0 / m_mass + 40.0;
                if (150.0 < f)
                    f = 150.0;
                unsigned char freq = (unsigned char)(int)f;
                int time = (unsigned short)(int)(gTimeStep * 5000.0 / (int)freq);
                CPad::GetPad(0)->StartShake(time, freq, 0);
            }
        }
    }
    m_vehicleFlagBytes[3] &= 0xde;
    if (!(m_vehicleFlagBytes[1] & 0x20))
        ScanForPedDanger(this);

    // 0x20000 handling flag: self-righting torque when slow (remote / player steering hard)
    if (m_nHandlingFlags & 0x20000) {
        float sp = sqrtf(m_vecMoveSpeed.y * m_vecMoveSpeed.y + m_vecMoveSpeed.x * m_vecMoveSpeed.x + m_vecMoveSpeed.z * m_vecMoveSpeed.z);
        if (sp < (double)0.2f) {
            bool apply = false;
            // sic: no check for index -1, which reads the row before the table
            if ((m_typeStatus >> 3) == 3 &&
                ((CVehicle::m_aSpecialHydraulicData[m_vehicleSpecialColIndex][6] > 0.5f && CVehicle::m_aSpecialHydraulicData[m_vehicleSpecialColIndex][7] > 0.5f) ||
                 (CVehicle::m_aSpecialHydraulicData[m_vehicleSpecialColIndex][8] > 0.5f && CVehicle::m_aSpecialHydraulicData[m_vehicleSpecialColIndex][9] > 0.5f))) {
                apply = true;
            } else if ((m_typeStatus >> 3) == 0 && m_driver && m_driver->IsPlayer()) {
                CPad* pad = ((CPlayerPed*)m_driver)->GetPad();
                if (fabsf((float)pad->GetCarGunLeftRight()) > 50.0 && fabsf((float)pad->GetCarGunUpDown()) < 50.0)
                    apply = true;
            }
            if (apply) {
                CMatrix* mt = m_matrix;
                float t = DotProduct(m_vecTurnSpeed, mt->up);
                float p = pow(gSpinDampBase, gTimeStep);
                p = p / (t * gSpinDampTurnFactor * t + 1.0);
                p = pow(p, gTimeStep);
                // Read x before computing the change to match the x87 order of both vector scales.
                CVector axis;
                axis.x = mt->at.x;
                float change = t * p - t;
                axis.x *= -1.0f;
                axis.y = -1.0f * mt->at.y;
                axis.z = -1.0f * mt->at.z;
                CVector v;
                v.x = change * axis.x;
                v.y = change * axis.y;
                v.z = change * axis.z;
                CVector force;
                force.Scale(v, m_turnMass);
                // sic: the right vector, not the position
                CVector tmp;
                CVector point = mt->right + *Multiply3x3_MV(&tmp, mt, &m_vecCentreOfMass);
                ApplyTurnForce(force, point);
            }
        }
    }

    // towing: the vehicle at +0x4c4 tows this one / the one at +0x4c8 is towed
    CPhysical* tower = m_pTowingVehicle;
    if (tower) {
        if ((m_typeStatus & 0xf8) == 0x50) {
            const CVector& speed = m_vecMoveSpeed;
            bool moving = false;
            if (tower->m_vecMoveSpeed.x != 0.0f || tower->m_vecMoveSpeed.y != 0.0f || tower->m_vecMoveSpeed.z != 0.0f ||
                speed.MagnitudeSqr() > 0.1f * 0.1f) {
                moving = true;
                ((CBike*)tower)->UpdateTractorLink(0, 0);
            }
            ((CBike*)this)->UpdateTrailerLink(0, 0);
            if (m_pTowingVehicle && (m_typeStatus & 0xf8) == 0x50) {
                if (moving)
                    ((CBike*)m_pTowingVehicle)->UpdateTractorLink(0, 1);
                ((CBike*)this)->UpdateTrailerLink(0, 1);
            }
        } else {
            BreakTowLink();
        }
    } else {
        CEntity* towed = m_pVehicleBeingTowed;
        if (towed) {
            if ((towed->m_typeStatus & 0xf8) != 0x50) {
                towed->CleanUpOldReference((CEntity**)&m_pVehicleBeingTowed);
                m_pVehicleBeingTowed = 0;
            } else if ((CAutomobile*)((CVehicle*)towed)->m_pTowingVehicle == this) {
                RemoveFromMovingList();
                AddToMovingList();
            }
        }
    }

    if ((m_physicalFlags & 4) && (m_physicalFlags & 8)) {
        // one zero vector per assignment, as the original (see matching-patterns "zero vector")
        m_vecMoveSpeed = MakeVector(0.0f, 0.0f, 0.0f);
        m_vecTurnSpeed = MakeVector(0.0f, 0.0f, 0.0f);
        m_vecFrictionMoveSpeed = MakeVector(0.0f, 0.0f, 0.0f);
        m_vecFrictionTurnSpeed = MakeVector(0.0f, 0.0f, 0.0f);
    } else if (!stopped && (m_gasPedal == 0.0f || (m_typeStatus & 0xf8) == 0x28) &&
               fabsf(m_vecMoveSpeed.x) < 0.005f && fabsf(m_vecMoveSpeed.y) < 0.005f && fabsf(m_vecMoveSpeed.z) < 0.005f &&
               !(m_collisionImpulse > 0.0f && GetDamageEntity() == (CEntity*)FindPlayerPed(-1)) &&
               !(m_nVehicleSubType == 4 && ((CPlane*)this)->m_fAccelerationBreakStatus != 0.0f) &&
               !(m_nVehicleSubType == 3 && ((CHeli*)this)->m_fAccelerationBreakStatus != 0.0f) &&
               ((float)m_wMiscComponentAngle == 0.0f || m_wMiscComponentAngle == m_wMiscComponentAnglePrev) &&
               !(m_physicalFlags & 0x100) &&
               (!m_pTowingVehicle || (m_pTowingVehicle->m_vecMoveSpeed.x == 0.0f &&
                                      m_pTowingVehicle->m_vecMoveSpeed.y == 0.0f &&
                                      m_pTowingVehicle->m_vecMoveSpeed.z == 0.0f)) &&
               (m_fWheelsSuspensionCompressionPrev[0] < 1.0f || m_fWheelsSuspensionCompressionPrev[1] < 1.0f || m_fWheelsSuspensionCompressionPrev[2] < 1.0f || m_fWheelsSuspensionCompressionPrev[3] < 1.0f)) {
        if (m_modelIndex == 0x21b ||
            (gCheatActive[34] && ((m_fWheelsSuspensionCompressionPrev[0] < 1.0f && (char)m_wheelColPoint[0].surfaceB == 0x27) ||
                               (m_fWheelsSuspensionCompressionPrev[1] < 1.0f && (char)m_wheelColPoint[1].surfaceB == 0x27) ||
                               (m_fWheelsSuspensionCompressionPrev[2] < 1.0f && (char)m_wheelColPoint[2].surfaceB == 0x27) ||
                               (m_fWheelsSuspensionCompressionPrev[3] < 1.0f && (char)m_wheelColPoint[3].surfaceB == 0x27)))) {
            m_restFrames = 0;
        } else {
            m_vecMoveSpeed = MakeVector(0.0f, 0.0f, 0.0f);
            m_vecTurnSpeed.z = 0.0f;
        }
    }
    if (gEarthquake > 0.0f) {
        CVector* p = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
        CVector pos = *p;
        float hi = gEarthquake * 0.5;
        float rr = (float)(rand() / 32767.0);
        float dz = (hi - 0.0f) * rr + 0.0f;
        pos.z = dz + pos.z;
        if (m_matrix) {
            m_matrix->pos.x = pos.x;
            m_matrix->pos.y = pos.y;
            m_matrix->pos.z = pos.z;
        } else {
            ((CVector*)&m_placement)->x = pos.x;
            ((CVector*)&m_placement)->y = pos.y;
            ((CVector*)&m_placement)->z = pos.z;
        }
    }
    if (m_modelIndex == 0x214)
        ProcessHarvester();
    if (m_modelIndex == 0x1b0 && (m_vecMoveSpeed.x != 0.0f || m_vecMoveSpeed.y != 0.0f || m_vecMoveSpeed.z != 0.0f ||
                                  m_vecTurnSpeed.x != 0.0f || m_vecTurnSpeed.y != 0.0f || m_vecTurnSpeed.z != 0.0f)) {
        m_doors[4].m_openAngle = 1.0f;
        m_doors[4].m_closedAngle = 1.0f;
        m_doors[4].m_angle = 1.0f;
        m_doors[4].m_prevAngle = 1.0f;
        m_doors[5].m_openAngle = 1.0f;
        m_doors[5].m_closedAngle = 1.0f;
        m_doors[5].m_angle = 1.0f;
        m_doors[5].m_prevAngle = 1.0f;
    }
}
// a vehicle on the list whose wheel (touching, or any for status 2) lies inside this car's bounding box
// 0x6e2640
short CAutomobile::RcbanditCheck1CarWheels(CRepeatSector* list) {
    static CMatrix inv; // 0xca82b0 in the original (guarded static)
    CColModel* col = gModelInfos[m_modelIndex]->m_pColModel;
    for (CPtrNodeDouble* node = list->lists[0].first; node;) {
        CAutomobile* v = (CAutomobile*)node->item;
        node = node->next;
        if (v == this || v->m_nVehicleType || v->m_modelIndex == 0x1b9 || v->m_ScanCode == gScanCode)
            continue;
        v->m_ScanCode = gScanCode;
        CVector* vp = v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement;
        CVector* mp = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
        float dx = mp->x - vp->x;
        if (dx < 0.0)
            dx = -dx;
        if (!(dx < 10.0))
            continue;
        float dy = mp->y - vp->y;
        if (dy < 0.0)
            dy = -dy;
        if (!(dy < 10.0))
            continue;
        CVehicleModelInfo* mi = (CVehicleModelInfo*)gModelInfos[v->m_modelIndex];
        for (int i = 0; i < 4; i++) {
            if (!(v->m_fWheelsSuspensionCompressionPrev[i] < 1.0f) && (v->m_typeStatus & 0xf8) != 0x10)
                continue;
            CVector wp, t1;
            mi->GetWheelPosn(i, &wp, 0);
            inv = *InvertMatrix(m_matrix, &inv);
            float sphere[4];
            CVector* w = MultiplyMatrixWithVector(&t1, v->m_matrix, &wp);
            CVector t2;
            CVector* l = MultiplyMatrixWithVector(&t2, &inv, w);
            sphere[0] = l->x;
            sphere[1] = l->y;
            sphere[2] = l->z;
            sphere[3] = (float)(mi->GetWheelSize(1) * 0.25);
            if (TestSphereBox(sphere, &col->m_vecMin.x))
                return 1;
        }
    }
    return 0;
}

// any entity on the repeat sectors within 2 units of the car (0x6e2640 per sector list)
// 0x6e2c30
short CAutomobile::RcbanditCheckHitWheels() {
    float x0 = (m_matrix ? &m_matrix->pos : (CVector*)&m_placement)->x - 2.0;
    float x1 = (m_matrix ? &m_matrix->pos : (CVector*)&m_placement)->x + 2.0;
    float y0 = (m_matrix ? &m_matrix->pos : (CVector*)&m_placement)->y - 2.0;
    float y1 = (m_matrix ? &m_matrix->pos : (CVector*)&m_placement)->y + 2.0;
    int xMin = (int)floor((float)(x0 / 50.0 + 60.0));
    if (xMin <= 0)
        xMin = 0;
    int yMin = (int)floor((float)(y0 / 50.0 + 60.0));
    if (yMin <= 0)
        yMin = 0;
    int xMax = (int)floor((float)(x1 / 50.0 + 60.0));
    if (xMax >= 0x77)
        xMax = 0x77;
    int yMax = (int)floor((float)(y1 / 50.0 + 60.0));
    if (yMax >= 0x77)
        yMax = 0x77;
    if (gScanCode < 0xffff) {
        gScanCode++;
    } else {
        ClearScanCodes();
        gScanCode = 1;
    }
    for (int y = yMin; y <= yMax; y++)
        for (int x = xMin; x <= xMax; x++)
            if (RcbanditCheck1CarWheels(&gRepeatSectors[(y & 0xf) * 16 + (x & 0xf)]))
                return 1;
    return 0;
}

// 0x6e2e00
bool CAutomobile::ProcessAI(int* flags) {
    CColModel* col = GetColModel();
    m_autoPilot.m_nCarCtrlFlags &= 0xfc;
    signed char area = m_autoPilot.m_vehicleRecordingId;
    if (area >= 0 && !gUseCarAI[area])
        return false;
    if (FindPlayerVehicle(-1, false) && this != FindPlayerVehicle(-1, false)) {
        CPlayerPedData* player = ((CPed*)FindPlayerPed(-1))->m_playerData;
        CWanted* wanted = player ? player->m_pWanted : 0;
        // The original assumes that the player always has wanted data.
        if (wanted->m_WantedLevel > 3) {
            char c = m_autoPilot.m_nCarMission;
            if ((c == 2 || c == 4 || c == 3 || c == 5) &&
                FindPlayerSpeed(-1)->Magnitude() > 0.3f) {
                *flags |= 1;
                CVector tmp;
                if ((FindPlayerSpeed(-1)->Magnitude() > 0.4f && m_vecMoveSpeed.Magnitude() < 0.3f) ||
                    (*PLACEABLE_POS(this) - *FindPlayerCoors(&tmp, -1)).Magnitude() > 50.0f)
                    *flags |= 2;
                goto flagsDone;
            }
        }
    }
    if (m_modelIndex == 0x1b9 && (m_typeStatus & 0xf8) != 0x40)
        *flags |= 1;
flagsDone:
    {
        if (!(*flags & 1) && !gCheatActive[28]) {
            if ((m_typeStatus & 0xf8) == 0x18) {
                if (m_nHandlingFlags & 0x10000) {
                    if (m_autoPilot.m_nCarMission && col->m_pColData && col->m_pColData->m_nNoOfLines > 0) {
                        m_vecCentreOfMass.y = (col->m_pColData->m_pLines[1].start.y + col->m_pColData->m_pLines[0].start.y) * 0.5;
                        m_nHandlingFlags |= 8;
                    } else {
                        m_vecCentreOfMass = m_pHandling->m_vecCentreOfMass;
                        m_nHandlingFlags &= ~8;
                    }
                }
                if (m_nHandlingFlags & 4) {
                    m_vecCentreOfMass.z = (col->m_vecMin.z - m_pHandling->m_vecCentreOfMass.z) * 0.4f + m_pHandling->m_vecCentreOfMass.z;
                }
            } else {
                m_vecCentreOfMass = m_pHandling->m_vecCentreOfMass;
            }
        } else {
            m_vecCentreOfMass.z = m_aSuspensionSpringLength[0] * 0.3f - m_fFrontHeightAboveRoad;
        }
    }
    unsigned char st = m_typeStatus >> 3;
    if (st != 4 && st != 5 && st != 0 && st != 8 && st != 9 && (m_vehicleFlagBytes[0] & 1))
        ScanForCrimes();
    if ((m_vehicleLowerFlagBytes[0] & 8) && !(m_vehicleLowerFlagBytes[0] & 4) && m_nCreatedBy != 2 && m_autoPilot.m_nCarMission == 1 &&
        !((m_randomSeed + CTimer::m_FrameCounter) & 0xf) && m_modelIndex != 0x1a4 && m_modelIndex != 0x1b6) {
        CVector* pos = PLACEABLE_POS(this);
        CVector target = *pos + GetMatrixRef().up * 10.0f + GetMatrixRef().right * 3.0f;
        CColPoint cp;
        CEntity* hit = 0;
        if (ProcessLineOfSight(pos, &target, &cp, &hit, 1, 1, 1, 0, 0, 0, 0, 0)) {
            if (hit == this)
                GetCarToParkAtCoors(this, &target);
        } else {
            GetCarToParkAtCoors(this, &target);
        }
    }
    bool remote = false;
    switch (m_typeStatus >> 3) {
        case 8:
            if (CPad::GetPad(0)->CarGunJustDown() && !CVehicle::bDisableRemoteDetonation) {
                BlowUpCar(FindPlayerPed(-1), 0);
                TakeRemoteControlledCarFromPlayer(1);
            }
            if (m_modelIndex == 0x1b9 && !CVehicle::bDisableRemoteDetonationOnContact) {
                CVector tmp;
                FindPlayerCoors(&tmp, -1); // sic: unused
                if (RcbanditCheckHitWheels() || (m_physicalFlags & 0x100)) {
                    TakeRemoteControlledCarFromPlayer(1);
                    BlowUpCar(FindPlayerPed(-1), 0);
                }
            }
            if (gPlayerInfos[gPlayerIndex].m_pRemoteVehicle == this) {
                remote = true;
                goto control;
            }
            // fall through
        case 0: {
            CPed* d = m_driver;
            if (!d)
                return false;
            int s = d->m_pedState;
            if (s == 0x3d || s == 0x3a || s == 0x3f)
                return false;
        }
        control:
            {
                CPad* pad = 0;
                if (m_driver)
                    pad = ((CPlayerPed*)m_driver)->GetPad();
                PruneReferences();
                int mode;
                if (remote) {
                    mode = FindPlayerByRemoteVehicle(this);
                    if (mode >= 0)
                        ProcessControlInputs(mode);
                } else {
                    mode = m_driver->m_pedType;
                    if (mode == 0 || mode == 1)
                        ProcessControlInputs(mode);
                }
                if ((m_typeStatus & 0xf8) == 0 && m_nVehicleSubType != 3 && (m_modelIndex == 0x21b || m_nVehicleSubType != 4) &&
                    m_modelIndex != 0x259 && m_modelIndex != 0x1b0)
                    DoDriveByShootings();
                // centre of mass height: shifted by the pad after a while in the air
                unsigned airTime = gPlayerInfos[gPlayerIndex].m_nCarLess3WheelCounter;
                if (airTime > 500 && m_nVehicleSubType != 3 && m_nVehicleSubType != 4) {
                    unsigned u = airTime - 500;
                    if (u >= 1000)
                        u = 1000;
                    float f = (float)u / 500.0;
                    if (m_matrix->at.z > -0.4f && pad) {
                        if (!(m_matrix->right.z > 0.0f))
                            f = f * -1.0;
                        m_vecCentreOfMass.z = pad->GetSteeringLeftRight() * 0.0078125 * (CAR_BALANCE_MULT * f) * col->m_vecMax.z + m_pHandling->m_vecCentreOfMass.z;
                    } else {
                        m_vecCentreOfMass.z = m_pHandling->m_vecCentreOfMass.z - CAR_BALANCE_MULT * 0.5 * col->m_vecMax.z;
                    }
                } else {
                    m_vecCentreOfMass.z = m_pHandling->m_vecCentreOfMass.z;
                }
                if (!m_nNumContactWheels && pad && m_nVehicleSubType != 3 && m_nVehicleSubType != 4) {
                    // in-air control
                    float k;
                    if (m_nVehicleSubType == 1)
                        k = 0.0025f;
                    else
                        k = GetStatModifier(0xe) * 0.0007f;
                    float massRatio = 3000.0f / m_turnMass;
                    float ratio = 1.0f < massRatio ? 1.0f : massRatio;
                    k *= m_turnMass * ratio;
                    float sx = pad->GetSteeringLeftRight() * 0.0078125;
                    float sy = pad->GetSteeringUpDown() * 0.0078125;
                    // Keep the centre reference and the three vector expressions separate for MSVC x87 ordering.
                    const CVector& centre = m_vecCentreOfMass;
                    if (gUseMouse3rdPerson && fabsf(sx) < 0.05f && fabsf(sy) < 0.05f) {
                        float mx = gMouseCur.x * 0.02f;
                        float x = -1.5f > mx ? -1.5f : mx;
                        sx = 1.5f < x ? 1.5f : x;
                        float my = gMouseCur.y * 0.02f;
                        float y = -1.5f > my ? -1.5f : my;
                        sy = 1.5f < y ? 1.5f : y;
                    }
                    float d;
                    if (pad->GetHandBrake()) {
                        d = DotProduct(m_vecTurnSpeed, m_matrix->at);
                        if ((d < 0.02f && sx < 0.0f) || (d > -0.02f && sx > 0.0f)) {
                            ApplyTurnForce(k * (sx * gTimeStep) * m_matrix->right, m_matrix->up + centre);
                        }
                    } else if (!pad->GetAccelerate()) {
                        d = DotProduct(m_vecTurnSpeed, m_matrix->up);
                        if ((d < 0.02f && sx < 0.0f) || (d > -0.02f && sx > 0.0f)) {
                            ApplyTurnForce(k * (sx * gTimeStep) * m_matrix->right, m_matrix->at + centre);
                        }
                    }
                    if (!pad->GetAccelerate()) {
                        d = DotProduct(m_vecTurnSpeed, GetMatrixRef().right);
                        if ((d < 0.02f && sy < 0.0f) || (d > -0.02f && sy > 0.0f)) {
                            ApplyTurnForce(m_matrix->at * (k * (sy * gTimeStep)), m_matrix->up + centre);
                        }
                    }
                }
                DoSoftGroundResistance(flags);
                break;
            }
        case 2: {
            UpdateSimpleBikeAI(this);
            CPhysical::ProcessControl();
            MoveSimpleBike(this);

            float speed = m_autoPilot.m_speed / 50.0f;
            m_NumDriveWheelsOnGroundLastFrame = m_NumDriveWheelsOnGround;
            m_nNumContactWheels = 4;
            m_NumDriveWheelsOnGround = 4;
            m_pHandling->m_transmissionData.CalcGear(speed, m_currentGear);
            float v = ProcessWheelRotation(0, &GetMatrixRef().up, &m_vecMoveSpeed, 0.35f);
            m_wheelRotation[0] = v + m_wheelRotation[0];
            m_wheelRotation[1] = v + m_wheelRotation[1];
            m_wheelRotation[2] = v + m_wheelRotation[2];
            m_wheelRotation[3] = v + m_wheelRotation[3];
            PlayHornIfNecessary();
#ifdef GTA_PORT
            // Port: the honk counted frames (docs/fps V8, S12): 30 fps ticks.
            if (m_hornTimer && Port30Tick())
#else
            if (m_hornTimer)
#endif
                m_hornTimer--;
            m_vehicleFlagBytes[3] &= 0xde;
            return true;
        }
        case 3:
        case 12: {
            UpdateSimpleBikeAI(this);
            DriveBikeAI(this);
            ReconsiderRoute(this);
            PlayHornIfNecessary();
            if (m_vehicleFlagBytes[2] & 8) {
                m_vehicleFlagBytes[0] |= 0x20;
                m_gasPedal = 0.0f;
                m_brakePedal = 1.0f;
            }
            if ((m_fWheelsSuspensionCompression[0] < 1.0f && gSurfaceInfos.GetAdhesionGroup(m_wheelColPoint[0].surfaceB) == CSurfaceEntry::ADHESION_SAND) ||
                (m_fWheelsSuspensionCompression[1] < 1.0f && gSurfaceInfos.GetAdhesionGroup(m_wheelColPoint[1].surfaceB) == CSurfaceEntry::ADHESION_SAND) ||
                (m_fWheelsSuspensionCompression[2] < 1.0f && gSurfaceInfos.GetAdhesionGroup(m_wheelColPoint[2].surfaceB) == CSurfaceEntry::ADHESION_SAND) ||
                (m_fWheelsSuspensionCompression[3] < 1.0f && gSurfaceInfos.GetAdhesionGroup(m_wheelColPoint[3].surfaceB) == CSurfaceEntry::ADHESION_SAND)) {
                short m = m_modelIndex;
                if (m == 0x1b9 || m == 0x1ef || m == 0x1a8)
                    break;
                m_autoFlags |= 0x40;
                if (gWetRoads > 0.0f)
                    ApplyMoveForce(m_vecMoveSpeed * ((1.0f - gWetRoads) * -0.005f * m_mass * gTimeStep));
                else
                    ApplyMoveForce(m_vecMoveSpeed * (m_mass * -0.005f * gTimeStep));
            }
            break;
        }
        case 4: {
            for (int i = 0; i < 4; i++)
                if (m_apWheelCollisionEntity[i])
                    m_vehicleLowerFlagBytes[0] |= 2;
            int type = m_nVehicleSubType;
            if (type == 3 || (type == 4 && m_vecMoveSpeed.MagnitudeSqr() < 0.1f))
                m_brakePedal = 1.0f;
            if (m_vehicleLowerFlagBytes[0] & 2)
                m_brakePedal = 0.5f;
            else if (m_vecMoveSpeed.MagnitudeSqr() < 0.01f)
                m_brakePedal = 0.2f;
            else
                m_brakePedal = 0.0f;
            unsigned short w = m_nAlarmState;
            m_steerAngle = 0.0f;
            m_vehicleFlagBytes[0] &= 0xdf;
            m_gasPedal = 0.0f;
            if (w == 0 || w == 0xffff || (m_typeStatus & 0xf8) == 0x28)
                m_hornTimer = 0;
            if (m_vehicleFlagBytes[2] & 8) {
                m_gasPedal = 0.0f;
                m_vehicleFlagBytes[0] |= 0x20;
                m_brakePedal = 1.0f;
            }
            break;
        }
        case 9: {
            const CVector& velocity = m_vecMoveSpeed;
            if (velocity.MagnitudeSqr() < 0.01f ||
                (m_driver && m_driver->IsPlayer() &&
                 (m_driver->m_pedState == 0x3f ||
                  m_driver->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x337) ||
                  m_driver->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x339) ||
                  m_driver->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x329)))) {
                m_brakePedal = 1.0f;
                m_gasPedal = 0.0f;
                m_vehicleFlagBytes[0] |= 0x20;
            } else {
                m_vehicleFlagBytes[0] &= 0xdf;
                m_brakePedal = 0.0f;
            }
            m_steerAngle = 0.0f;
            m_gasPedal = 0.0f;
            if (!(char)HasActiveAlarm())
                m_hornTimer = 0;
            return false;
        }
        case 5:
            m_brakePedal = 0.05f;
            m_vehicleFlagBytes[0] |= 0x20;
            m_steerAngle = 0.0f;
            m_gasPedal = 0.0f;
            if (!(char)HasActiveAlarm())
                m_hornTimer = 0;
            break;
        case 10:
            m_vehicleFlagBytes[0] &= 0xdf;
            m_brakePedal = 0.0f;
            m_steerAngle = 0.0f;
            m_gasPedal = 0.0f;
            if (!m_pTowingVehicle)
                BreakTowLink();
            break;
    }
    return false;
}

// 0x6d06e0
void CAutomobile::ResetSuspension() {
    for (int i = 0; i < 4; ++i) {
        m_fWheelsSuspensionCompression[i] = 1.0f;
        m_WheelCounts[i] = 0.0f;
        m_wheelRotation[i] = 0.0f;
        m_WheelStates[i] = 0;
    }
}


// 0x6dc5f0
void CAutomobile::PopPanel(int param_2, unsigned int param_3, char param_4) {
    CAutomobile* param_1 = this;
    unsigned int uVar1;
    int iVar2;

    uVar1 = (&param_1->m_damageManager)->GetPanelStatus((int)param_3);
    if ((char)uVar1 != '\x03') {
        if (param_4 != '\0') {
            switch (param_2) {
                case 5:
                case 6:
                    param_1->SpawnFlyingComponent(param_2, 0);
                    break;
                default:
                    param_1->SpawnFlyingComponent(param_2, 5);
                    break;
            }
        }
        (&param_1->m_damageManager)->SetPanelStatus((char)param_3, 3);
        ((CVehicle*)param_1)->SetComponentVisibility((void*)((intptr_t)param_1->m_aCarNodes[param_2]), 0);
    }
    return;
}

// 0x6e2570
void CAutomobile::SetupDamageAfterLoad() {
    CAutomobile* param_1 = this;
    if (this->m_aCarNodes[12] != 0) {
        SetBumperDamage(5, 0);
    }
    if (this->m_aCarNodes[16] != 0) {
        param_1->SetDoorDamage(0, '\0');
    }
    if (this->m_aCarNodes[13] != 0) {
        SetBumperDamage(6, 0);
    }
    if (this->m_aCarNodes[17] != 0) {
        param_1->SetDoorDamage(1, '\0');
    }
    if (this->m_aCarNodes[10] != 0) {
        param_1->SetDoorDamage(2, '\0');
    }
    if (this->m_aCarNodes[8] != 0) {
        param_1->SetDoorDamage(3, '\0');
    }
    if (this->m_aCarNodes[11] != 0) {
        param_1->SetDoorDamage(4, '\0');
    }
    if (this->m_aCarNodes[9] != 0) {
        param_1->SetDoorDamage(5, '\0');
    }
    if (this->m_aCarNodes[15] != 0) {
        param_1->SetPanelDamage(0, '\0');
    }
    if (this->m_aCarNodes[14] != 0) {
        param_1->SetPanelDamage(1, '\0');
    }
    return;
}


// 0x6df8c0
void CAutomobile::SetBumperDamage(int param_2_, char param_3) {
    unsigned int param_2 = param_2_;
    CAutomobile* param_1 = this;
    char cVar1;
    unsigned int uVar2;
    RwFrame* pNode;

    uVar2 = (&param_1->m_damageManager)->GetPanelStatus(((char)param_2));
    cVar1 = (char)uVar2;
    uVar2 = CDamageManager::GetCarNodeIndexFromPanel(param_2);
    pNode = param_1->m_aCarNodes[uVar2];
    if ((pNode != 0) &&
        (((unsigned int)((CVehicleModelInfo*)gModelInfos[this->m_modelIndex])->m_pVehicleStruct->field_310 &
          1 << ((unsigned char)uVar2 & 0x1f)) != 0)) {
        if (cVar1 == '\x02') {
            if ((this->m_pHandling->m_nModelFlags & 0x10000000) == 0) {
                // sic: 0x6df95c includes a fourth slot. Its first short overlaps the
                // chassis open angle and its final two floats overlap the wheel point.
                CPanel overflow;
                for (int i = 0; i <= 3; ++i) {
                    CPanel* panel = &overflow;
                    if (i < 3)
                        panel = &m_panels[i];
                    else
                        memcpy(&overflow.field_0, &m_swingingChassis.m_openAngle, sizeof(overflow.field_0));
                    if (panel->field_0 == -1) {
                        panel->InitialisePanel((unsigned short)uVar2, 0, (float)rand() / 32767.0f * -0.3f - 0.2f);
                        if (i == 3) {
                            memcpy(&m_swingingChassis, &overflow, sizeof(m_swingingChassis));
                            m_wheelColPoint[0].point.x = overflow.angularVelocity.y;
                            m_wheelColPoint[0].point.y = overflow.angularVelocity.z;
                        }
                        return;
                    }
                    if ((int)panel->field_0 == uVar2) break;
                }
            }
        } else {
            if (cVar1 == '\x01') {
                ((CVehicle*)param_1)->SetComponentVisibility((void*)pNode, 2);
                return;
            }
            if (cVar1 == '\x03') {
                if (param_3 == '\0') {
                    param_1->SpawnFlyingComponent((int)uVar2, 0);
                }
                ((CVehicle*)param_1)->SetComponentVisibility((void*)((intptr_t)param_1->m_aCarNodes[uVar2]), 0);
            }
        }
    }
    return;
}

// Field offsets follow the original object layout.
// (the two methods below are CAutomobile members, the heli and the plane go-to calls)
// +0x9a8/+0x9b0 are CHeli / CPlane altitude fields, reached by raw offset)

// 0x6cff90
void CAutomobile::TellHeliToGoToCoors(float param_2, float param_3, float param_4, float param_5, float param_6) {
    CAutomobile* param_1 = (CAutomobile*)((intptr_t)this);

    this->m_autoPilot.m_vecDestinationCoors.x = param_2;
    this->m_typeStatus = this->m_typeStatus & 7 | 0x18;
    this->m_autoPilot.m_vecDestinationCoors.y = param_3;
    this->m_autoPilot.m_vecDestinationCoors.z = param_4;
    this->m_autoPilot.m_nCarMission = 0x14;
    this->m_autoPilot.m_nCruiseSpeed = 100;
    ((CHeli*)this)->m_fMinAltitude = param_5;
    ((CHeli*)this)->m_fMaxAltitude = param_6;
    if (this->m_fAircraftGoToHeading == 0.0) {
        float fVar1 = (float)(GetATanOfXY(m_matrix->up.x, m_matrix->up.y) + 3.1415927410125732);
        this->m_fAircraftGoToHeading = fVar1;
        if (6.2831854820251465 < fVar1) {
            float* p = &this->m_fAircraftGoToHeading;
            double v = *p;
            do {
                v -= 6.2831854820251465;
            } while (v > 6.2831854820251465);
            *p = (float)v;
        }
    }
}

// 0x6d0070
void CAutomobile::TellPlaneToGoToCoors(float param_2, float param_3, float param_4, float param_5, float param_6) {
    CAutomobile* param_1 = (CAutomobile*)((intptr_t)this);

    this->m_autoPilot.m_vecDestinationCoors.x = param_2;
    this->m_autoPilot.m_nCarMission = 0x16;
    this->m_autoPilot.m_nCruiseSpeed = 0;
    this->m_autoPilot.m_vecDestinationCoors.y = param_3;
    this->m_autoPilot.m_vecDestinationCoors.z = param_4;
    ((CPlane*)this)->m_minAltitude = param_5;
    ((CPlane*)this)->m_maxAltitude = (param_4 < param_6) ? param_6 : param_4;
    this->m_typeStatus = this->m_typeStatus & 7 | 0x18;
    if (this->m_fAircraftGoToHeading == 0.0) {
        this->m_fAircraftGoToHeading = GetATanOfXY(m_matrix->up.x, m_matrix->up.y);
    }
    this->m_vehicleFlagBytes[0] = this->m_vehicleFlagBytes[0] | 0x10;
    return;
}

// 0x6dd8f0
bool CAutomobile::GetTowHitchPos(CVector* param_2, bool param_3, CVehicle*) {
    if (param_3 != '\0') {
        param_2->x = 0.0f;
        CColModel* p = gModelInfos[this->m_modelIndex]->m_pColModel;
        param_2->y = p->m_vecMax.y - 0.5;
        param_2->z = 0.5 - this->m_fFrontHeightAboveRoad;
        CVector local;
        *param_2 = *MultiplyMatrixWithVector(&local, m_matrix, param_2);
        return true;
    }
    return false;
}

// ============================================================================
// Rough first drafts of 31 unstarted CAutomobile functions
// ============================================================================

// 0x6cfae0
CVector* CAutomobile::AddMovingCollisionSpeed(CVector* out, CVector* point) {
    float* param_2 = &out->x;
    float* param_3 = &point->x;
    param_2[0] = 0.0f;
    param_2[1] = 0.0f;
    param_2[2] = 0.0f;
    unsigned char st = this->m_typeStatus >> 3;
    if (st != 0 && st != 9) {
        if (this->m_nCreatedBy != 2) return (CVector*)param_2;
        if (this->m_wMiscComponentAngle == 0 && this->m_wMiscComponentAnglePrev == 0) return (CVector*)param_2;
    }
    int cur = this->m_wMiscComponentAngle;
    int prev = this->m_wMiscComponentAnglePrev;
    int diff = cur - prev;
    if (diff > 100) return (CVector*)param_2;
    if (diff < -100) return (CVector*)param_2;

    float scale = 0.0f;
    CVector pivot;
    pivot.x = 0.0f;
    pivot.y = 0.0f;
    pivot.z = 0.0f;
    unsigned short model = this->m_modelIndex;
    RwFrame* node = 0;
    bool hasNode = false;
    if (model == 0x196 && this->m_aCarNodes[22] != 0) {
        node = this->m_aCarNodes[22];
        scale = CMonsterTruck::DUMPER_COL_ANGLEMULT;
        hasNode = true;
    } else if (model == 0x1bb) {
        pivot.x = PACKER_COL_PIVOT.x;
        pivot.y = PACKER_COL_PIVOT.y;
        pivot.z = PACKER_COL_PIVOT.z;
        scale = -0.0001f;
    } else if (model == 0x1e6 && this->m_aCarNodes[20] != 0) {
        node = this->m_aCarNodes[20];
        scale = 0.0002f;
        hasNode = true;
    } else if (model == 0x250 && this->m_aCarNodes[24] != 0) {
        node = this->m_aCarNodes[24];
        scale = CPlane::ANDROM_COL_ANGLE_MULT;
        hasNode = true;
    }
    if (hasNode) {
        pivot.x = node->modelling.pos.x;
        pivot.y = node->modelling.pos.y;
        pivot.z = node->modelling.pos.z;
    }
    if (model == 0x212) {
        float f = ((gForkliftCollisionForceMult * 0.0006000000284984708) / gTimeStep) * (float)diff;
        param_2[0] = f * m_matrix->at.x;
        param_2[1] = f * m_matrix->at.y;
        param_2[2] = f * m_matrix->at.z;
        return (CVector*)param_2;
    }
    if (scale == 0.0f) return (CVector*)param_2;
    param_2[0] = (scale / gTimeStep) * (float)diff;
    CVector tmp1, tmp2, tmp3;
    CVector* r = Multiply3x3_MV(&tmp1, m_matrix, (CVector*)param_2);
    param_2[0] = r->x;
    param_2[1] = r->y;
    param_2[2] = r->z;
    r = Multiply3x3_MV(&tmp2, m_matrix, &pivot);
    tmp1.x = param_3[0] - r->x;
    tmp1.y = param_3[1] - r->y;
    tmp1.z = param_3[2] - r->z;
    r = (&(tmp3 = CrossProduct(*((CVector*)param_2), tmp1)));
    param_2[0] = r->x;
    param_2[1] = r->y;
    param_2[2] = r->z;
    return (CVector*)param_2;
}

// 0x6d0130
void CAutomobile::SetRandomDamage(char param_1) {
    char panels[8];
    char doors[6];
    memset(doors, 0, sizeof(doors));
    for (int i = 0; i < 7; ++i) {
        panels[i] = (i == 2 || i == 3 || i == 4) ? 1 : 0;
    }
    int nDoors = rand() % 3;
    int nPanels = 0;
    if (param_1 == 0) {
        if (nDoors == 0) {
            nPanels = 1;
        } else {
            nPanels = rand() % 2;
        }
    } else {
        if (nDoors == 0) {
            nPanels = 1 - (rand() % 2);
        } else {
            nPanels = rand() % 2;
        }
    }
    CDamageManager* dm = &m_damageManager;
    for (int i = 0; i < nDoors; ++i) {
        int pick = rand() % (6 - i);
        int idx = pick;
        if (i != 0) {
            int cnt = -1;
            idx = -1;
            for (int j = 0; j < 6; ++j) {
                if (doors[j] == 0) cnt++;
                idx = j;
                if (cnt >= pick) break;
            }
        }
        int node = CDamageManager::GetCarNodeIndexFromDoor(idx);
        if (dm->GetDoorStatus(idx) == 0) {
            unsigned int flags = (unsigned int)((CVehicleModelInfo*)gModelInfos[this->m_modelIndex])->m_pVehicleStruct->field_310;
            if ((flags & (1u << (node & 31))) != 0) {
                dm->SetDoorStatus(idx, 2);
                SetComponentVisibility(this->m_aCarNodes[node], 2);
            }
        }
        doors[idx] = 1;
    }
    for (int i = 0; i < nPanels; ++i) {
        int pick = (int)((float)(unsigned short)rand() * (float)0.000030517578125 * 4.0f);
        int cnt = -1;
        int idx = -1;
        for (int j = 0; j < 7; ++j) {
            if (panels[j] == 0) cnt++;
            idx = j;
            if (cnt >= pick) break;
        }
        int node = CDamageManager::GetCarNodeIndexFromPanel(idx);
        if (dm->GetPanelStatus(idx) == 0) {
            unsigned int flags = (unsigned int)((CVehicleModelInfo*)gModelInfos[this->m_modelIndex])->m_pVehicleStruct->field_310;
            if ((flags & (1u << (node & 31))) != 0) {
                dm->SetPanelStatus(idx, 1);
                SetComponentVisibility(this->m_aCarNodes[node], 2);
            }
        }
        panels[idx] = 1;
    }
}


// 0x6d03f0
void CAutomobile::SetTotalDamage(char param_2) {
    CDamageManager* dm = &m_damageManager;
    for (int i = 0; i < 6; ++i) {
        int node = (int)CDamageManager::GetCarNodeIndexFromDoor(i);
        if (this->m_aCarNodes[node] != 0) {
            if (param_2 != 0 && (int)((float)((rand() & 0xffff) * (1.0 / 32768.0)) * 3.0) == 0) {
                dm->SetDoorStatus(i, 4);
                SetComponentVisibility(this->m_aCarNodes[node], 0);
            } else {
                if (dm->GetDoorStatus(i) == 0) {
                    unsigned int flags = (unsigned int)((CVehicleModelInfo*)gModelInfos[this->m_modelIndex])->m_pVehicleStruct->field_310;
                    if ((flags & (1u << (node & 31))) != 0) {
                        dm->SetDoorStatus(i, 2);
                        SetComponentVisibility(this->m_aCarNodes[node], 2);
                    }
                }
            }
        }
    }
    for (int i = 0; i < 7; ++i) {
        if (i == 2 || i == 3) continue;
        int node = (int)CDamageManager::GetCarNodeIndexFromPanel(i);
        if (this->m_aCarNodes[node] != 0) {
            if (param_2 != 0 && (int)((float)((rand() & 0xffff) * (1.0 / 32768.0)) * 3.0) == 0) {
                dm->SetPanelStatus(i, 3);
                SetComponentVisibility(this->m_aCarNodes[node], 0);
            } else {
                if (dm->GetPanelStatus(i) == 0) {
                    unsigned int flags = (unsigned int)((CVehicleModelInfo*)gModelInfos[this->m_modelIndex])->m_pVehicleStruct->field_310;
                    if ((flags & (1u << (node & 31))) != 0) {
                        dm->SetPanelStatus(i, 1);
                        SetComponentVisibility(this->m_aCarNodes[node], 2);
                    }
                }
            }
        }
    }
}

// 0x6d0bd0
void CAutomobile::DebugCode() {
    CVehicleModelInfo* mi = (CVehicleModelInfo*)gModelInfos[this->m_modelIndex];
    CVehicle* pv = FindPlayerVehicle(-1, false);
    if ((pv == this && gPlayerInfos[gPlayerIndex].m_pRemoteVehicle == 0) || gPlayerInfos[gPlayerIndex].m_pRemoteVehicle == this) {
        int hIdx = (unsigned char)mi->m_nHandlingId;
        tHandlingData* h = &gHandlingMgr.m_aVehicleHandling[hIdx];
        this->m_mass = h->m_fMass;
        this->m_turnMass = h->m_fTurnMass;
        this->m_buoyancyConstant = h->m_fBuoyancyConstant;
        if (h->m_fDragMult > 0.01f) {
            this->m_airResistance = (float)(h->m_fDragMult * 0.5 / 1000.0);
        } else {
            this->m_airResistance = h->m_fDragMult;
        }
    }
}

// 0x6d0cd0
bool CAutomobile::SetUpWheelColModel(CColModel* colModel) {
    CVehicleModelInfo* mi = (CVehicleModelInfo*)gModelInfos[this->m_modelIndex];
    CColModel* col = GetColModel();
    short model = this->m_modelIndex;
    CColData* colData = colModel->m_pColData;
    if (model == 0x213 || model == 0x214 || model == 0x23b) {
        return false;
    }
    // the first 0x28 bytes: bounding box (min, max), then the bound sphere's centre and radius
    colModel->m_vecMin = col->m_vecMin;
    colModel->m_vecMax = col->m_vecMax;
    colModel->m_boundSphere.m_center = col->m_boundSphere.m_center;
    colModel->m_boundSphere.m_radius = col->m_boundSphere.m_radius;
    CMatrix mat;
    memset(&mat, 0, sizeof(mat));
    CColSphere* spheres = colData->m_pSpheres; // +8 of the col data (0x6d0db1: mov ecx,[edi+8]); a draft read +0x10 (the lines) and crashed
    float rFront = mi->m_fWheelSizeFront * (float)0.5;
    float rRear = mi->m_fWheelSizeRear * (float)0.5;
    mat.Attach(&this->m_aCarNodes[5]->modelling, false);
    spheres[0].Set(rFront, mat.pos, 0x43, 0xd, 0xff);
    mat.Attach(&this->m_aCarNodes[7]->modelling, false);
    spheres[1].Set(rRear, mat.pos, 0x43, 0xf, 0xff);
    mat.Attach(&this->m_aCarNodes[2]->modelling, false);
    spheres[2].Set(rFront, mat.pos, 0x43, 0xe, 0xff);
    mat.Attach(&this->m_aCarNodes[4]->modelling, false);
    spheres[3].Set(rRear, mat.pos, 0x43, 0x10, 0xff);
    if (this->m_aCarNodes[6] == 0 || this->m_aCarNodes[3] == 0) {
        colData->m_nNumSpheres = 4;
    } else {
        mat.Attach(&this->m_aCarNodes[6]->modelling, false);
        spheres[4].Set(rRear, mat.pos, 0x43, 0xf, 0xff);
        mat.Attach(&this->m_aCarNodes[3]->modelling, false);
        spheres[5].Set(rRear, mat.pos, 0x43, 0x10, 0xff);
        colData->m_nNumSpheres = 6;
    }
    return true;
}

// 0x6d0f80
bool CAutomobile::BurstTyre(unsigned char a0, bool a1) {
    unsigned char wheel = (unsigned char)a0;
    char applyForce = (char)a1;
    if (this->m_modelIndex != 0x1b0 && (this->m_vehicleFlagBytes[3] & 0x80) == 0 && (this->m_physicalFlags & 0x20000000) == 0) {
        switch (wheel) {
            case 0xd: wheel = 0; break;
            case 0xe: wheel = 2; break;
            case 0xf: wheel = 1; break;
            case 0x10: wheel = 3; break;
        }
        CDamageManager* dm = &m_damageManager;
        if (dm->GetWheelStatus(wheel) == 0) {
            dm->SetWheelStatus(wheel, 1);
            IncrementStat(0x81, 1.0f);
            GetVehicleAudio().AddAudioEvent(0x5a, 0.0f);
            if ((this->m_typeStatus & 0xf8) == 0x10) {
                SlowVehicleAtPathNode(this);
            }
            if (applyForce != 0) {
                CMatrix* m = m_matrix;
                float f = RandomFloat(-fBurstForceMult, fBurstForceMult) * this->m_mass;
                CVector moveForce;
                moveForce.x = f * m->right.x;
                moveForce.y = f * m->right.y;
                moveForce.z = f * m->right.z;
                ApplyMoveForce(moveForce);
                m = m_matrix;
                f = RandomFloat(-fBurstForceMult, fBurstForceMult) * this->m_turnMass;
                CVector turnForce;
                turnForce.x = f * m->right.x;
                turnForce.y = f * m->right.y;
                turnForce.z = f * m->right.z;
                CVector turnPoint;
                turnPoint.x = m->up.x;
                turnPoint.y = m->up.y;
                turnPoint.z = m->up.z;
                ApplyTurnForce(turnForce, turnPoint);
                this->m_restFrames = 0;
            }
            return true;
        }
    }
    return false;
}

// 0x6d05b0
void CAutomobile::ReduceHornCounter() {
#ifdef GTA_PORT
    // Port: the honk counted frames (docs/fps V8, S12): 30 fps ticks.
    if (m_hornTimer && Port30Tick()) {
#else
    if (m_hornTimer) {
#endif
        --m_hornTimer;
    }
}

// 0x6d0bc0
bool CAutomobile::GetAllWheelsOffGround() {
    if (m_NumDriveWheelsOnGround == 0) return true;
    return false;
}

// 0x6d1140
void CAutomobile::Fix() {
    CDamageManager* dm = &m_damageManager;
    dm->Reset();
    if ((this->m_pHandling->m_nModelFlags & 0x100) != 0) {
        dm->SetDoorStatus(2, 4);
        dm->SetDoorStatus(3, 4);
        dm->SetDoorStatus(4, 4);
        dm->SetDoorStatus(5, 4);
    }
    this->m_vehicleFlagBytes[2] &= 0xfe;
    RpClumpForAllAtomics((RpClump *)this->m_rwObject, SetAtomicRenderByFlags, (void *)(intptr_t)2);
    RwFrame** nodes = &m_aCarNodes[8];
    int n = 0x11;
    do {
        if (*nodes != 0) {
            CMatrix mat(&(*nodes)->modelling, false);
            mat.SetTranslate(mat.pos.x, mat.pos.y, mat.pos.z);
            mat.UpdateRW();
        }
        ++nodes;
    } while (--n);
    dm->SetWheelStatus(0, 0);
    dm->SetWheelStatus(1, 0);
    dm->SetWheelStatus(2, 0);
    dm->SetWheelStatus(3, 0);
    this->m_panels[0].field_0 = -1;
    this->m_panels[1].field_0 = -1;
    this->m_panels[2].field_0 = -1;
    this->m_panels[3].field_0 = -1; // the 4th slot's id, one stride past m_panels[3] (+0x70c = m_swingingChassis's first 2 bytes), as the asm continues the sequence
}

// 0x6d12d0
void CAutomobile::FixDoor(int param_2, int param_3) {
    if ((this->m_pHandling->m_nModelFlags & 0x100) == 0) {
        m_doors[param_3].Open(0.0f);
        m_damageManager.SetDoorStatus(param_3, 0);
        RwFrame* frame = this->m_aCarNodes[param_2];
        if (frame != 0) {
            SetComponentVisibility(frame, 1);
            CMatrix mat(&this->m_aCarNodes[param_2]->modelling, false);
            mat.SetTranslate(mat.pos.x, mat.pos.y, mat.pos.z);
            mat.UpdateRW();
        }
    }
}

// 0x6d13b0
void CAutomobile::FixPanel(int param_2, int param_3) {
    m_damageManager.SetPanelStatus(param_3, 0);
    if (m_panels[0].field_0 == param_2) m_panels[0].field_0 = -1;
    if (m_panels[1].field_0 == param_2) m_panels[1].field_0 = -1;
    if (m_panels[2].field_0 == param_2) m_panels[2].field_0 = -1;
    if (m_panels[3].field_0 == param_2) m_panels[3].field_0 = -1; // the 4th slot (+0x70c), as above
    RwFrame* frame = this->m_aCarNodes[param_2];
    if (frame != 0) {
        SetComponentVisibility(frame, 1);
        CMatrix mat(&this->m_aCarNodes[param_2]->modelling, false);
        mat.SetTranslate(mat.pos.x, mat.pos.y, mat.pos.z);
        mat.UpdateRW();
    }
}

// 0x6d1950
void CAutomobile::DoNitroEffect(float param_2) {
    CVehicleStructure* info = ((CVehicleModelInfo*)gModelInfos[this->m_modelIndex])->m_pVehicleStruct;
    CVector exhaust1;
    exhaust1.x = info->m_avDummyPos[6].x;
    exhaust1.y = info->m_avDummyPos[6].y;
    exhaust1.z = info->m_avDummyPos[6].z;
    bool sub1 = false;
    bool sub2 = false;
    float waterZ = 0.0f;
    CVector worldPos;
    if ((this->m_physicalFlags & 0x8000000) != 0) {
        MultiplyMatrixWithVector(&worldPos, m_matrix, &exhaust1);
        if (GetWaterLevel(worldPos.x, worldPos.y, worldPos.z, &waterZ, true, 0) != 0 && worldPos.z < waterZ) {
            sub1 = true;
        }
    }
    CVector exhaust2;
    bool dblExhaust = (this->m_pHandling->m_nModelFlags & 0x2000) != 0;
    if (dblExhaust) {
        exhaust2.x = exhaust1.x * (float)-1.0;
        exhaust2.y = exhaust1.y;
        exhaust2.z = exhaust1.z;
        if ((this->m_physicalFlags & 0x8000000) != 0) {
            MultiplyMatrixWithVector(&worldPos, m_matrix, &exhaust2);
            if (GetWaterLevel(worldPos.x, worldPos.y, worldPos.z, &waterZ, true, 0) != 0 && worldPos.z < waterZ) {
                sub2 = true;
            }
        }
    }
    RwMatrix* rwMat = 0;
    if (this->m_rwObject != 0) {
        rwMat = &this->m_rwObject->parent->modelling;
    }
    CFxSystem* fx1 = this->m_exhaustNitroFxSystem[0];
    if (fx1 == 0) {
        if (!sub1 && rwMat != 0) {
            fx1 = gFxManager.CreateFxSystemByName("nitro", &exhaust1, rwMat, 1);
            this->m_exhaustNitroFxSystem[0] = fx1;
            if (fx1 != 0) {
                fx1->SetLocalParticles(1);
                fx1->Play();
            }
        }
    } else {
        fx1->SetConstTime(1, fabs(param_2)); // 0x4b1d00
        if (fx1->GetPlayStatus() == 0 && sub1) {
            fx1->Stop();
        } else if (fx1->GetPlayStatus() == 1 && !sub1) {
            fx1->Play();
        }
    }
    if (dblExhaust) {
        CFxSystem* fx2 = this->m_exhaustNitroFxSystem[1];
        if (fx2 == 0) {
            if (!sub1 && rwMat != 0) {
                fx2 = gFxManager.CreateFxSystemByName("nitro", &exhaust2, rwMat, 1);
                this->m_exhaustNitroFxSystem[1] = fx2;
                if (fx2 != 0) {
                    fx2->SetLocalParticles(1);
                    fx2->Play();
                }
            }
        } else {
            fx2->SetConstTime(1, fabs(param_2)); // 0x4b1d00
            if (fx2->GetPlayStatus() == 0 && sub2) {
                fx2->Stop();
            } else if (fx2->GetPlayStatus() == 1 && !sub2) {
                fx2->Play();
            }
        }
    }
}

// 0x6d2150
bool CAutomobile::BreakTowLink() {
    CVehicle** pTow = &m_pTowingVehicle;
    CVehicle* tow = *pTow;
    if (tow != 0) {
        CVehicle* ref = tow->m_pVehicleBeingTowed;
        if (ref != 0) {
            ref->CleanUpOldReference((CEntity**)&tow->m_pVehicleBeingTowed);
            (*pTow)->m_pVehicleBeingTowed = 0;
        }
        (*pTow)->CleanUpOldReference((CEntity**)pTow);
        *pTow = 0;
    }
    unsigned char low = this->m_typeStatus;
    unsigned char st = low >> 3;
    if (st != 10 && st != 11) {
        return false;
    }
    if (this->m_driver != 0) {
        if (this->m_driver->IsPlayer()) {
            this->m_typeStatus &= 7;
        } else {
            this->m_typeStatus = (this->m_typeStatus & 7) | 0x18;
        }
        return true;
    }
    low &= 7;
    if (this->m_fHealth < 1.0f) {
        this->m_typeStatus = low | 0x28;
    } else {
        this->m_typeStatus = low | 0x20;
    }
    return true;
}

// 0x6d2270
void CAutomobile::CloseAllDoors() {
    CVehicleModelInfo* mi = (CVehicleModelInfo*)gModelInfos[this->m_modelIndex];
    if (!IsDoorMissing(2)) {
        OpenDoor(0, 10, 2, 0, 1);
    }
    if (mi->m_nNumDoors > 1) {
        if (!IsDoorMissing(3)) {
            OpenDoor(0, 8, 3, 0, 1);
        }
        if (mi->m_nNumDoors > 2) {
            if (!IsDoorMissing(4)) {
                OpenDoor(0, 11, 4, 0, 1);
            }
            if (!IsDoorMissing(5)) {
                OpenDoor(0, 9, 5, 0, 1);
            }
        }
    }
}

// 0x6d2340
void CAutomobile::DoHoverSuspensionRatios() {
    if (0.3f <= m_matrix->at.z &&(this->m_vehicleFlagBytes[3] & 0x40) == 0) {
        CColModel* col = GetColModel();
        CColData* colData = col->m_pColData; // sic: the typed form (m_pLines[off / 0x20]) scores 19% vs 26%
        CColPoint* cp = &m_wheelColPoint[0];
        float* ratio = m_fWheelsSuspensionCompression;
        for (int off = 0; off < 0x80; off += 0x20, ratio += 1, cp += 1) {
            CVector start, end, t1, t2;
            start = *MultiplyMatrixWithVector(&t1, m_matrix, &colData->m_pLines[off / 0x20].start);
            end = *MultiplyMatrixWithVector(&t2, m_matrix, &colData->m_pLines[off / 0x20].end);
            float minZ = -1e+02f;
            if (*ratio < 1.0f) {
                minZ = cp->point.z;
            }
            float waterZ = 0.0f;
            if (GetWaterLevel(end.x, end.y, end.z, &waterZ, false, 0) != 0 && minZ < waterZ && (end.z - (float)1.0) < waterZ) {
                float r = 0.99999f;
                if (end.z < waterZ) {
                    if (waterZ <= start.z) {
                        r = (start.z - waterZ) / (start.z - end.z);
                    } else {
                        r = 0.0f;
                    }
                }
                *ratio = r;
                cp->surfaceB = 0x27;
                cp->point.x = start.x + r * (end.x - start.x);
                cp->point.y = start.y + r * (end.y - start.y);
                cp->point.z = waterZ;
                cp->normal.x = 0.0f;
                cp->normal.y = 0.0f;
                cp->normal.z = 1.0f;
            }
        }
    }
}

// 0x6d41c0
float CAutomobile::GetDooorAngleOpenRatioU32(int a0) {
    float r = 0.0f;
    switch (a0 - 8) {
        case 2: r = GetDooorAngleOpenRatio(2); break;
        case 0: r = GetDooorAngleOpenRatio(3); break;
        case 3: r = GetDooorAngleOpenRatio(4); break;
        case 1: r = GetDooorAngleOpenRatio(5); break;
        case 10: r = 0.0f; break;
    }
    return r;
}

// 0x6d4300
bool CAutomobile::IsDoorFullyOpenU32(int a0) {
    bool r = false;
    switch (a0) {
        case 10: r = IsDoorFullyOpen(2); break;
        case 8: r = IsDoorFullyOpen(3); break;
        case 11: r = IsDoorFullyOpen(4); break;
        case 9: r = IsDoorFullyOpen(5); break;
        case 18: r = false; break;
    }
    return r;
}

// 0x6d77c0
void CAutomobile::ProcessHarvester() {
    if ((this->m_typeStatus & 0xf8) != 0) return;
    gStreamHarvesterModelsThisFrame = 1;
    CMatrix* m = m_matrix;
    float speed2d = sqrt(this->m_vecMoveSpeed.x * this->m_vecMoveSpeed.x + this->m_vecMoveSpeed.y * this->m_vecMoveSpeed.y);
    if (speed2d > 0.01f) {
        if ((CTimer::m_FrameCounter & 1) == 0) {
            ObjectPool<CCutsceneObject>* pool = gObjectPool;
            int cnt = pool->size;
            for (int i = cnt - 1; i >= 0; --i) {
                if (!pool->flags[i].free) {
                    CObject* obj = (CObject*)&pool->objects[i];
                    if (obj != 0) {
                        short mid = obj->m_modelIndex;
                        if (mid == (short)MI_GRASSHOUSE || mid == (short)MI_GRASSPLANT) {
                            unsigned int flags = obj->m_flags;
                            if ((char)flags < 0 && (flags & 0x200) == 0) {
                                float* opos = (intptr_t)obj->m_matrix ? &obj->m_matrix->pos.x : &obj->m_placement.x;
                                float* mypos = &GetPosition()->x;
                                CVector diff;
                                diff.x = opos[0] - mypos[0];
                                diff.y = opos[1] - mypos[1];
                                diff.z = opos[2] - mypos[2];
                                float fwd = diff.x * m->up.x + diff.y * m->up.y + diff.z * m->up.z;
                                if (fwd > 4.0f && fwd < 5.0f) {
                                    float right = fabs(DotProduct(diff, m->right));
                                    if (right < 4.0f) {
                                        float up = fabs(DotProduct(diff, m->at));
                                        if (up < 4.0f) {
                                            obj->ObjectDamage(99999.0f, 0, 0, this, 0x32);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        } else {
            ObjectPool<CPed>* pool = gPedPool;
            int cnt = pool->size;
            for (int i = cnt - 1; i >= 0; --i) {
                if (!pool->flags[i].free) {
                    CPed* ped = ((CPed*)(&pool->objects[i]));
                    if (ped != 0 && !ped->IsPlayer()) {
                        float* ppos = ped->m_matrix ? &ped->m_matrix->pos.x : &ped->m_placement.x;
                        float* mypos = &GetPosition()->x;
                        float dx = ppos[0] - mypos[0];
                        float dy = ppos[1] - mypos[1];
                        float dz = ppos[2] - mypos[2];
                        float fwd = dx * m->up.x + dy * m->up.y + dz * m->up.z;
                        if (fwd > 4.0f && fwd < 5.0f) {
                            float right = fabs(dx * m->right.x + dy * m->right.y + dz * m->right.z);
                            if (right < 4.0f) {
                                float up = fabs(dx * m->at.x + dy * m->at.y + dz * m->at.z);
                                if (up < 4.0f) {
                                    ped->MarkForRemoval(); // vtable slot 21 (0x54)
                                    this->m_harvesterParticleCounter = 0x14;
                                    GetVehicleAudio().AddAudioEvent(0x73, 0.0f);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (this->m_harvesterParticleCounter != 0) {
        CVector off;
        off.x = -1.2f;
        off.y = -3.8f;
        off.z = 1.5f;
        CVector pos;
        MultiplyMatrixWithVector(&pos, m, &off);
        float s = (float)-0.1f;
        CVector vel;
        vel.x = m->up.x * s +((float)rand() / (float)32767.0) * (float)0.1f - (float)0.05000000074505806;
        vel.y = m->up.y * s +((float)rand() / (float)32767.0) * (float)0.1f - (float)0.05000000074505806;
        vel.z = m->up.z * s;
        int modelId = -1;
        switch (this->m_harvesterParticleCounter) {
            case 1:
            case 7: modelId = MI_HARVESTERBODYPART1; break;
            case 2:
            case 4: modelId = MI_HARVESTERBODYPART2; break;
            case 3: modelId = MI_HARVESTERBODYPART3; break;
            case 6: modelId = MI_HARVESTERBODYPART4; break;
        }
        if (GetIsOnScreenComplex() && modelId >= 0) {
            CObject* obj = new CObject(modelId, true);
            obj->SetMatrix(m);
            obj->SetPosnV(&pos);
            obj->m_vecMoveSpeed.x = vel.x;
            obj->m_vecMoveSpeed.y = vel.y;
            obj->m_vecMoveSpeed.z = vel.z;
            float r1 = (float)rand() / (float)32767.0;
            float r2 = (float)rand() / (float)32767.0;
            float r3 = (float)rand() / (float)32767.0;
            obj->m_objectType = 3;
            float f1 = (float)0.07999999821186066;
            float f2 = (float)0.03999999910593033;
            obj->m_vecTurnSpeed.x = r3 * f1 - f2;
            obj->m_vecTurnSpeed.y = r2 * f1 - f2;
            obj->m_vecTurnSpeed.z = r1 * f1 - f2;
            if (obj->m_rwObject != 0) {
                RwMatrix* rwMat = &obj->m_rwObject->parent->modelling;
                if (obj->m_matrix == 0) {
                    obj->m_placement.UpdateRwMatrix(rwMat); // the placement at +4 (0x560070 reads this+0xc)
                } else {
                    obj->m_matrix->UpdateRwMatrix(rwMat);
                }
            }
            obj->UpdateRwFrame();
            obj->SetIsStatic(0); // vtable slot 4 (0x10)
            gNumTempObjects++;
            WorldAdd(obj);
        }
        this->m_harvesterParticleCounter--;
        if (BloodOn() && (this->m_harvesterParticleCounter % 3) == 0) {
            CFxPrtMult mult;
            mult.SetUp(0.15f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
            gFx.prt_smoke_huge->AddParticle(&pos, &vel, 0.0f, &mult, -1.0f, 1.2f, 0.6f, 0);
        }
    }
}

// 0x6d7e60
void CAutomobile::Teleport(CVector pos, char a3) {
    WorldRemove(this);
    if (!m_matrix) {
        this->m_placement.x = pos.x;
        this->m_placement.y = pos.y;
        this->m_placement.z = pos.z;
    } else {
        m_matrix->pos.x = pos.x;
        m_matrix->pos.y = pos.y;
        m_matrix->pos.z = pos.z;
    }
    if (a3 != 0) {
        SetOrientation(0.0f, 0.0f, 0.0f);
    }
    this->m_vecMoveSpeed.x = 0.0f;
    this->m_vecMoveSpeed.y = 0.0f;
    this->m_vecMoveSpeed.z = 0.0f;
    this->m_vecTurnSpeed.x = 0.0f;
    this->m_vecTurnSpeed.y = 0.0f;
    this->m_vecTurnSpeed.z = 0.0f;
    ResetSuspension();
    WorldAdd(this);
}

// Keep the first shoulder value short across the second pad lookup.
static inline short RightShoulder(CPad* p) { return p->NewState.RightShoulder2; }

// 0x6dbd20
void CAutomobile::ProcessControlInputs(int control) {
    unsigned char pad = (unsigned char)control;
    float forward = DotProduct(m_vecMoveSpeed, GetMatrixRef().up);
    bool forceBrake = false;
    if (m_driver && !m_driver->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x32e) &&
        (m_driver->m_pedState == 0x3f ||
         m_driver->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x337) ||
         m_driver->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x339) ||
         m_driver->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x329) ||
         CPad::GetPad(pad)->GetExitVehicle())) {
        m_vehicleFlagBytes[0] |= 0x20;
        forceBrake = true;
    } else {
        bool hb = CPad::GetPad(pad)->GetHandBrake() != 0;
        m_bit5_428 = hb;
    }

    if (gUseMouse3rdPerson && CVehicle::m_bEnableMouseSteering) {
        if (MouseMovement(CPad::GetPad(pad)).x != 0.0f || (fabsf(m_fRawSteerAngle) > 0.0f && CVehicle::m_nLastControlInput == 2 &&
             !CPad::GetPad(pad)->GetSteeringLeftRight())) {
            if (!CPad::GetPad(pad)->NewState.m_bVehicleMouseLook)
                m_fRawSteerAngle -= MouseMovement(CPad::GetPad(pad)).x * 0.0035f;
            CVehicle::m_nLastControlInput = 2;
            if (fabsf(m_fRawSteerAngle) < 0.7f || CPad::GetPad(pad)->NewState.m_bVehicleMouseLook)
                m_fRawSteerAngle *= pow(0.975f, InputStep());
        } else if (CPad::GetPad(pad)->GetSteeringLeftRight() || CVehicle::m_nLastControlInput != 2) {
            m_fRawSteerAngle += (-CPad::GetPad(pad)->GetSteeringLeftRight() * (1.0f / 128.0f) - m_fRawSteerAngle) * 0.2f * InputStep();
            CVehicle::m_nLastControlInput = 0;
        }
    } else {
        m_fRawSteerAngle += (-CPad::GetPad(pad)->GetSteeringLeftRight() * (1.0f / 128.0f) - m_fRawSteerAngle) * 0.2f * InputStep();
        CVehicle::m_nLastControlInput = 0;
    }

    m_fRawSteerAngle = InputMax(-1.0f, InputMin(1.0f, m_fRawSteerAngle));

    float pedal = (CPad::GetPad(pad)->GetAccelerate() - CPad::GetPad(pad)->GetBrake()) / 255.0f;
    if (pedal == 0.0f && m_driver && m_driver->GetIntelligence()->GetTaskManager()->GetSimplestActiveTask() &&
        m_driver->GetIntelligence()->GetTaskManager()->GetSimplestActiveTask()->GetTaskType() == 0x3fe &&
        gCamera.m_cams[0].GetMode() == 0x37) {
        pedal = (RightShoulder(CPad::GetPad(pad)) - CPad::GetPad(pad)->NewState.LeftShoulder2) / 255.0f;
    }
    if (m_modelIndex == -2 && pedal < 0.0f)
        pedal *= 0.3f;
    if (!m_bEngineOn && (m_vehicleFlagBytes[3] & 0x40))
        pedal = 0.0f;

    if (forceBrake) {
        m_brakePedal = 1.0f;
        m_gasPedal = 0.0f;
    } else if ((forward < 0.0f ? -forward : forward) < 0.01f) {
        if (CPad::GetPad(pad)->GetAccelerate() > 150.0f && CPad::GetPad(pad)->GetBrake() > 150.0f) {
            m_gasPedal = CPad::GetPad(pad)->GetAccelerate() / 255.0f;
            m_brakePedal = CPad::GetPad(pad)->GetBrake() / 255.0f;
            m_doingBurnout = 1;
        } else {
            m_gasPedal = pedal;
            m_brakePedal = 0.0f;
        }
    } else if (forward >= 0.0f) {
        if (pedal >= 0.0f) {
            m_gasPedal = pedal;
            m_brakePedal = 0.0f;
        } else {
            m_gasPedal = 0.0f;
            m_brakePedal = -pedal;
        }
    } else if (pedal >= 0.0f) {
        if (m_gasPedal > 0.5f && forward > -0.15f) {
            m_gasPedal = pedal;
            m_brakePedal = 0.0f;
        } else {
            m_gasPedal = 0.0f;
            m_brakePedal = pedal;
        }
    } else {
        m_gasPedal = pedal;
        m_brakePedal = 0.0f;
    }

    if (m_gasPedal > 0.0f && m_driver && !IsPlayerAllowedToGoInThisDirection(m_driver, GetMatrixRef().up, 0.0f))
        m_gasPedal = 0.0f;
    if (m_gasPedal < 0.0f && m_driver && !IsPlayerAllowedToGoInThisDirection(m_driver, GetMatrixRef().up * -1.0f, 0.0f))
        m_gasPedal = 0.0f;

    float squared = m_fRawSteerAngle >= 0.0f ? m_fRawSteerAngle * m_fRawSteerAngle : -m_fRawSteerAngle * m_fRawSteerAngle;
    const tHandlingData* handling = m_pHandling;
    gSteerInputSquared = squared;
    float steerAngle = handling->m_fSteeringLock * PI / 180.0f * gSteerInputSquared;
    m_steerAngle = steerAngle;
    if (handling->m_nHandlingFlags & 0x40) {
#ifdef GTA_PORT
        // Port: the handbrake rear steer followed and returned by a fixed blend per frame (docs/fps V21): the blend of
        // a 30 fps frame.
        float rearSmoothing = PortK() == 1.0f ? gRearSteerSmoothing : powf(gRearSteerSmoothing, PortK());
        if (m_vehicleFlagBytes[0] & 0x20)
            m_f2ndSteerAngle = rearSmoothing * m_f2ndSteerAngle - (1.0f - rearSmoothing) * steerAngle;
        else
            m_f2ndSteerAngle *= PortK() == 1.0f ? gRearSteerReturnRate : powf(gRearSteerReturnRate, PortK());
#else
        if (m_vehicleFlagBytes[0] & 0x20)
            m_f2ndSteerAngle = gRearSteerSmoothing * m_f2ndSteerAngle - (1.0f - gRearSteerSmoothing) * steerAngle;
        else
            m_f2ndSteerAngle *= gRearSteerReturnRate;
#endif
    }
    if (m_vehicleFlagBytes[1] & 0x10) {
#ifdef GTA_PORT
        // Port: the comedy-controls steer state changed by a rand() roll every frame (docs/fps V22): rolled on 30 fps
        // ticks only (r = 10 changes no state; the steer offset of the state still applies every frame).
        unsigned short r = Port30Tick() ? rand() % 10 : 10;
#else
        unsigned short r = rand() % 10;
#endif
        switch ((unsigned char)m_comedyControlState) {
        case 0:
            if (r < 2)
                m_comedyControlState = 1;
            else if (r < 4)
                m_comedyControlState = 2;
            break;
        case 1:
            m_steerAngle += 0.05f;
            if (r < 2)
                m_comedyControlState = 0;
            break;
        case 2:
            m_steerAngle -= 0.05f;
            if (r < 2)
                m_comedyControlState = 0;
            break;
        }
    } else {
        m_comedyControlState = 0;
    }

    if ((CPad::GetPad(0)->DisablePlayerControls && gGameLogicState != 2) || CPad::GetPad(0)->bApplyBrakes) {
        m_vehicleFlagBytes[0] |= 0x20;
        m_brakePedal = 1.0f;
        m_gasPedal = 0.0f;
        ((CPed*)FindPlayerPed(-1))->KeepAreaAroundPlayerClear();
        float speed = m_vecMoveSpeed.Magnitude();
        if (speed > 0.28f)
            m_vecMoveSpeed = m_vecMoveSpeed * (0.28f / speed);
    }
    if (m_vehicleLowerFlagBytes[1] & 2) {
        m_vehicleFlagBytes[0] &= ~0x20;
        m_brakePedal = 0.05f;
        m_gasPedal = 0.0f;
    }
}

// 0x6dc760
// Here 'this' is the dead ped (TaskSimpleDead casts the ped to CAutomobile for 0x6e28b0)
void CAutomobile::MakeTyresMuddySectorList(CRepeatSector* a0) {
    CPtrNodeDouble* node = a0->lists[0].first; // the vehicle list (the first word of the sector's list)
    CAutomobile* car = 0;
    CBike* bike = 0;
    while (node != 0) {
        CVehicle* v = (CVehicle*)node->item;
        node = node->next;
        if (v->m_ScanCode == gScanCode) continue;
        v->m_ScanCode = gScanCode;
        float* vpos = v->m_matrix ? &v->m_matrix->pos.x : &v->m_placement.x;
        float* mypos = &GetPosition()->x;
        if (fabs(mypos[0] - vpos[0]) >= 10.0) continue;
        if (fabs(mypos[1] - vpos[1]) >= 10.0) continue;
        if (v->m_nVehicleType == 0) {
            car = (CAutomobile*)v;
            bike = 0;
        } else if (v->m_nVehicleType == 9) {
            car = 0;
            bike = (CBike*)v;
        }
        float spdSq = v->m_vecMoveSpeed.x * v->m_vecMoveSpeed.x + v->m_vecMoveSpeed.y * v->m_vecMoveSpeed.y;
        if (spdSq <= (float)0.05000000074505806) continue;

        if (car != 0) {
            for (int w = 0; w < 4; ++w) {
                if (car->m_wheelSkidmarkBloodState[w] != 0 || car->m_fWheelsSuspensionCompression[w] >= 1.0f) continue;
                CColModel* colBox = gModelInfos[car->m_modelIndex]->m_pColModel;
                CVector woff;
                woff.z = 0.0f;
                switch (w) {
                    case 0:
                        woff.x = -colBox->m_vecMax.x;
                        woff.y = colBox->m_vecMax.y;
                        break;
                    case 1:
                        woff.x = -colBox->m_vecMax.x;
                        woff.y = colBox->m_vecMin.y;
                        break;
                    case 2:
                        woff.x = colBox->m_vecMax.x;
                        woff.y = colBox->m_vecMax.y;
                        break;
                    case 3:
                        woff.x = colBox->m_vecMax.x;
                        woff.y = colBox->m_vecMin.y;
                        break;
                }
                CVector wpos;
                MultiplyMatrixWithVector(&wpos, car->m_matrix, &woff);
                float* p = &GetPosition()->x;
                if (fabs(wpos.z - p[2]) < (float)2.0) {
                    float dx = wpos.x - p[0];
                    float dy = wpos.y - p[1];
                    if (dx * dx + dy * dy < 1.0f) {
                        if (BloodOn()) {
                            car->m_wheelSkidmarkBloodState[w] = 1;
                            car->GetVehicleAudio().AddAudioEvent(0x78, 0.0f);
                        }
                        if (car->m_mass > (float)500.0) {
                            float f1 = this->m_mass / (float)1000.0;
                            if (f1 > 1.0f) f1 = 1.0f;
                            car->ApplyMoveForceXYZ(0.0f, 0.0f, f1 * (float)50.0); // asm 0x6dcb43: ecx = the other vehicle (ebx), not gCamera
                            float f2 = this->m_turnMass / (float)2000.0;
                            if (f2 > 1.0f) f2 = 1.0f;
                            CVector turnF;
                            turnF.x = 0.0f;
                            turnF.y = 0.0f;
                            turnF.z = f2 * (float)50.0;
                            CVector turnAt;
                            turnAt.x = wpos.x - p[0];
                            turnAt.y = wpos.y - p[1];
                            turnAt.z = wpos.z - p[2];
                            car->ApplyTurnForceAtPoint(turnF.x, turnF.y, turnF.z, turnAt.x, turnAt.y, turnAt.z);
                            if (car == FindPlayerVehicle(-1, false)) {
                                CPad::GetPad(0)->StartShake(300, 0x46, 0);
                            }
                        }
                    }
                }
            }
        } else if (bike != 0) {
            for (int w = 0; w < 2; ++w) {
                if (bike->m_bWheelBloody[w] != 0 || bike->m_suspensionCompression[w * 2] >= 1.0f) continue;
                CColModel* colBox = gModelInfos[bike->m_modelIndex]->m_pColModel;
                CVector woff;
                woff.x = 0.0f;
                woff.z = 0.0f;
                woff.y = (w == 0 ? colBox->m_vecMax.y : colBox->m_vecMin.y) * (float)0.800000011920929;
                CVector wpos;
                MultiplyMatrixWithVector(&wpos, bike->m_matrix, &woff);
                float* p = &GetPosition()->x;
                if (fabs(wpos.z - p[2]) < (float)2.0) {
                    float dx = wpos.x - p[0];
                    float dy = wpos.y - p[1];
                    if (dx * dx + dy * dy < 1.0f) {
                        if (BloodOn()) {
                            bike->m_bWheelBloody[w] = 1;
                            bike->GetVehicleAudio().AddAudioEvent(0x78, 0.0f);
                        }
                        if (bike->m_mass > (float)100.0) {
                            bike->ApplyMoveForceXYZ(0.0f, 0.0f, 1e+01f); // asm 0x6dce06: ecx = esi (the other vehicle), not gCamera
                            CVector turnF;
                            turnF.x = 0.0f;
                            turnF.y = 0.0f;
                            turnF.z = 1e+01f;
                            CVector turnAt;
                            turnAt.x = wpos.x - p[0];
                            turnAt.y = wpos.y - p[1];
                            turnAt.z = wpos.z - p[2];
                            bike->ApplyTurnForceAtPoint(turnF.x, turnF.y, turnF.z, turnAt.x, turnAt.y, turnAt.z);
                            if (bike == FindPlayerVehicle(-1, false)) {
                                CPad::GetPad(0)->StartShake(300, 0x46, 0);
                            }
                        }
                    }
                }
            }
        }
    }
}

// 0x6dcef0
void CAutomobile::TankControl() {
    if (this->m_modelIndex == 0x234 && (this->m_typeStatus & 0xf8) == 0x40) {
        if (CPad::GetPad(0)->CarGunJustDown() == 0) return;
        if (gTimeMs <= (this->m_nGunFiringTime + TIGER_GUNFIRE_RATE)) return;
        // the local weapon (ctor 0x76df20 at ebp-0x7c); the original runs no destructor, as in CVehicle::Func_70ad60
        char weaponMem[sizeof(CWeapon)];
        CWeapon* wep = new (weaponMem) CWeapon(0x26, 5000);
        CVector off;
        off = TIGER_GUN_POS;
        CVector pos;
        MultiplyMatrixWithVector(&pos, m_matrix, &off);
        pos.x += gTimeStep * this->m_vecMoveSpeed.x;
        pos.y += gTimeStep * this->m_vecMoveSpeed.y;
        pos.z += gTimeStep * this->m_vecMoveSpeed.z;
        wep->FireInstantHit(this, &pos, &pos, 0, 0, 0, 0, 1);
        CVector dir;
        dir.x = 0.0f;
        dir.y = 0.1f;
        dir.z = 0.0f;
        wep->FireAreaEffect((CVehicle*)this, &pos, &dir, 0.025f);
        AudioEngine.ReportWeaponEvent(0x91, 0x26, this); // receiver 0x93c998 (the draft had this + 0x138)
        this->m_nGunFiringTime = gTimeMs;
        return;
    }
    if ((this->m_typeStatus & 0xf8) != 0) return;
    if (this->m_modelIndex != 0x1b0) return;
    if (CGameLogic::GameState != 0) return;
    if (this->m_driver == 0) return;
    if (!this->m_driver->IsPlayer()) return;
    if (this->m_driver->GetPad() == 0) return;

    unsigned int camIdx = gCamera.m_nActiveCam;
    if (gCamera.m_cams[camIdx].GetMode() == 0x12) {
        CVector camFwd;
        camFwd.x = gCamera.m_cams[camIdx].m_vecFront.x;
        camFwd.y = gCamera.m_cams[camIdx].m_vecFront.y;
        camFwd.z = gCamera.m_cams[camIdx].m_vecFront.z;
        CVector localFwd;
        localFwd = Multiply3x3_VM(camFwd, *m_matrix);
        float yaw = (float)atan2((double)-localFwd.x, (double)localFwd.y);
        (void)yaw;
        float horiz = localFwd.Magnitude2D();
        float pitch = (float)atan2((double)localFwd.z, (double)horiz);
        float targetPitch = pitch + (PI / 12.0f);
        float dy = 0.0f - this->m_fDoomVerticalRotation;
        float stepY = (float)0.014999999664723873 * gTimeStep;
        if (dy > stepY) {
            this->m_fDoomVerticalRotation += stepY;
        } else if (dy < gTimeStep * (float)-0.014999999664723873) {
            this->m_fDoomVerticalRotation -= stepY;
        } else {
            this->m_fDoomVerticalRotation = 0.0f;
        }
        float dp = targetPitch - this->m_fDoomHorizontalRotation;
        float stepP = (float)0.004999999888241291 * gTimeStep;
        if (dp > stepP) {
            this->m_fDoomHorizontalRotation += stepP;
        } else if (dp < gTimeStep * (float)-0.004999999888241291) {
            this->m_fDoomHorizontalRotation -= stepP;
        } else {
            this->m_fDoomHorizontalRotation = targetPitch;
        }
    } else {
        short lr = CPad::GetPad(0)->GetCarGunLeftRight();
        this->m_fDoomVerticalRotation -= gTimeStep * (float)0.014999999664723873 * (float)(int)lr * (float)0.0078125;
        short ud = CPad::GetPad(0)->GetCarGunUpDown();
        this->m_fDoomHorizontalRotation += gTimeStep * (float)0.004999999888241291 * (float)(int)ud * (float)0.0078125;
    }

    if (this->m_fDoomVerticalRotation < (float)-PI) {
        this->m_fDoomVerticalRotation += (float)TWO_PI;
    } else if (this->m_fDoomVerticalRotation > (float)PI) {
        this->m_fDoomVerticalRotation -= (float)TWO_PI;
    }

    if (this->m_fDoomHorizontalRotation > 0.6108653f) {
        this->m_fDoomHorizontalRotation = 0.6108653f;
    } else if (this->m_fDoomVerticalRotation > (float)HALF_PI || this->m_fDoomVerticalRotation < (float)-HALF_PI) {
        float c = (float)cos((double)this->m_fDoomVerticalRotation) * (float)1.2999999523162842;
        if (c < (float)-1.0) c = -1.0f;
        float minP = (float)-0.12217305600643158 - c * (float)0.06981317698955536;
        if (this->m_fDoomHorizontalRotation < minP) this->m_fDoomHorizontalRotation = minP;
    } else if (this->m_fDoomHorizontalRotation < (float)-0.12217305600643158) {
        this->m_fDoomHorizontalRotation = -0.122173056f;
    }

    if (CPad::GetPad(0)->CarGunJustDown() != 0 &&
        (gPlayerInfos[gPlayerIndex].LastTimeBigGunFired + 800u < gTimeMs)) {
        gPlayerInfos[gPlayerIndex].LastTimeBigGunFired = gTimeMs;
        CVector dir;
        dir.x = (float)-sin((double)this->m_fDoomVerticalRotation);
        dir.y = (float)cos((double)this->m_fDoomVerticalRotation);
        dir.z = (float)sin((double)this->m_fDoomHorizontalRotation);
        CVector tmp;
        Multiply3x3_MV(&tmp, m_matrix, &dir);
        dir = tmp;
        CVector muzzle;
        if (this->m_aCarNodes[22] == 0) {
            float s = (float)sin((double)this->m_fDoomVerticalRotation);
            float c = (float)cos((double)this->m_fDoomVerticalRotation);
            CVector off;
            off.x = vecTURRET_CENTRE.x + (c * vecTURBAR.x - s * vecTURBAR.y);
            off.y = vecTURRET_CENTRE.y + vecTURBAR.x * s + vecTURBAR.y * c;
            off.z = vecTURRET_CENTRE.z + (vecTURBAR.z - (float)1.0);
            MultiplyMatrixWithVector(&muzzle, m_matrix, &off);
        } else {
            CMatrix* ltm = (CMatrix*)RwFrameGetLTM(this->m_aCarNodes[22]);
            muzzle.x = ltm->pos.x;
            muzzle.y = ltm->pos.y;
            muzzle.z = ltm->pos.z;
            float* mypos = m_matrix ? &m_matrix->pos.x : &m_placement.x;
            CVector rel;
            rel.x = muzzle.x - mypos[0];
            rel.y = muzzle.y - mypos[1];
            rel.z = muzzle.z - mypos[2];
            CVector spd;
            GetSpeedAtPoint(&spd, rel);
            muzzle.x += gTimeStep * spd.x;
            muzzle.y += gTimeStep * spd.y;
            muzzle.z += gTimeStep * spd.z;
        }
        float* mypos = m_matrix ? &m_matrix->pos.x : &m_placement.x;
        CVector rel;
        rel.x = muzzle.x - mypos[0];
        rel.y = muzzle.y - mypos[1];
        rel.z = muzzle.z - mypos[2];
        float recoil = this->m_mass * (float)-0.1f;
        CVector recoilForce;
        recoilForce.x = recoil * dir.x;
        recoilForce.y = recoil * dir.y;
        recoilForce.z = recoil * dir.z;
        ApplyForce(recoilForce, rel, true);
        float dist = (float)60.0;
        CVector end;
        end.x = muzzle.x + dir.x * dist;
        end.y = muzzle.y + dir.y * dist;
        end.z = muzzle.z + dir.z * dist;
        DoTankDoomAiming(this, this->m_driver, &muzzle.x, &end.x);
        CEntity* hitEnt = 0;
        CColPoint colPt;
        CWorld::pIgnoreEntity = (CEntity*)this;
        ProcessLineOfSight(&muzzle, &end, &colPt, &hitEnt, true, true, true, true, true, true, false, false);
        CWorld::pIgnoreEntity = 0;
        if (hitEnt != 0) {
            CVector* hp = &colPt.point;
            float back = (float)0.03999999910593033;
            end.x = hp->x - (hp->x - muzzle.x) * back;
            end.y = hp->y - (hp->y - muzzle.y) * back;
            end.z = hp->z - (hp->z - muzzle.z) * back;
        }
        AddExplosion(0, FindPlayerPed(-1), 10, end, 0, 1, -1.0f, 0);
        CVector fireDir;
        fireDir.x = end.x - muzzle.x;
        fireDir.y = end.y - muzzle.y;
        fireDir.z = end.z - muzzle.z;
        gFx.AddTankFire(&muzzle, &fireDir);
    }
}

// 0x6dd820
void CAutomobile::BlowUpCarsInPath() {
    float spd = sqrt(this->m_vecMoveSpeed.x * this->m_vecMoveSpeed.x + this->m_vecMoveSpeed.y * this->m_vecMoveSpeed.y + this->m_vecMoveSpeed.z * this->m_vecMoveSpeed.z);
    if (spd > (double)0.1f && (this->m_autoFlags & 0x20) != 0) {
        for (int i = 0; i < (int)this->m_numCollidedEntities; ++i) {
            if (m_collidedEntities[i] != 0 && (m_collidedEntities[i]->m_typeStatus & 7) == 2 &&
                m_collidedEntities[i]->m_modelIndex != 0x1b0 && (((CPhysical*)m_collidedEntities[i])->m_physicalFlags & 0x20000000) == 0) {
                if (this == FindPlayerVehicle(-1, false)) {
                    ReportCrime(0x11, m_collidedEntities[i], FindPlayerPed(-1));
                }
                ((CVehicle*)m_collidedEntities[i])->BlowUpCar(this, false); // vtable slot 0xa4 (41)
            }
        }
    }
}

// 0x6dd960
bool CAutomobile::GetTowBarPos(CVector* a0, bool param_3, CVehicle* a2) {
    float* param_2 = &a0->x;
    CVehicle* param_4 = a2;
    short model = this->m_modelIndex;
    float fZ = 0.0f;
    if (model == 0x20d || model == 0x213) {
        float yOff = -1.05f;
        if (model == 0x213) {
            if (param_4 != 0 && a2->m_nVehicleSubType == 11 && a2->m_modelIndex != 0x262) {
                return false;
            }
            yOff = -0.6f;
        } else if (param_4 != 0 && a2->m_nVehicleSubType == 11) {
            return false;
        }
        param_2[0] = 0.0f;
        param_2[1] = gModelInfos[this->m_modelIndex]->m_pColModel->m_vecMin.y + yOff;
        fZ = (float)0.5 + (1.0f - (float)this->m_wMiscComponentAngle / (float)TOWTRUCK_HOIST_DOWN_LIMIT) * (float)0.5;
    } else {
        bool special = false;
        if (model == 0x202 || model == 0x203 || model == 0x193 || model == 0x24f) {
            special = true;
        } else if (model == 0x228 && param_4 != 0 && a2->m_modelIndex == 0x263) {
            special = true;
        } else if ((model == 0x1e5 || model == 0x247 || model == 0x25e || model == 0x25f) && param_4 != 0) {
            short m4 = a2->m_modelIndex;
            if (m4 == 0x25e || m4 == 0x25f || m4 == 0x260) special = true;
        }
        if (special && this->m_aCarNodes[20] != 0) {
            CMatrix* ltm = (CMatrix*)RwFrameGetLTM(this->m_aCarNodes[20]);
            param_2[0] = ltm->pos.x;
            param_2[1] = ltm->pos.y;
            param_2[2] = ltm->pos.z;
            return true;
        }
        if (param_3 == 0) return false;
        param_2[0] = 0.0f;
        fZ = (float)0.5;
        param_2[1] = gModelInfos[this->m_modelIndex]->m_pColModel->m_vecMin.y - fZ;
    }
    param_2[2] = fZ - this->m_fFrontHeightAboveRoad;
    CVector out;
    MultiplyMatrixWithVector(&out, m_matrix, (CVector*)param_2);
    param_2[0] = out.x;
    param_2[1] = out.y;
    param_2[2] = out.z;
    return true;
}

// 0x6de070
void CAutomobile::PopBoot() {
    int st = m_damageManager.GetDoorStatus(1);
    if (st == 0 || st == 2) {
        this->m_doors[1].m_angle = this->m_doors[1].m_openAngle;
        CMatrix mat(&this->m_aCarNodes[17]->modelling, false);
        CVector saved = (&mat)->pos;
        float rot[3] = {0.0f, 0.0f, 0.0f};
        float v = this->m_doors[1].m_angle;
        rot[this->m_doors[1].m_axis] = v;
        mat.SetRotateXYZ(rot[0], rot[1], rot[2]);
        float* pos = &(&mat)->pos.x;
        pos[0] += saved.x;
        pos[1] += saved.y;
        pos[2] += saved.z;
        mat.UpdateRW();
    }
}

// 0x6de170
void CAutomobile::CloseBoot() {
    this->m_doors[1].m_angle = this->m_doors[1].m_closedAngle;
    CMatrix mat(&this->m_aCarNodes[17]->modelling, false);
    CVector saved = (&mat)->pos;
    float rot[3] = {0.0f, 0.0f, 0.0f};
    float v = this->m_doors[1].m_angle;
    rot[this->m_doors[1].m_axis] = v;
    mat.SetRotateXYZ(rot[0], rot[1], rot[2]);
    float* pos = &(&mat)->pos.x;
    pos[0] += saved.x;
    pos[1] += saved.y;
    pos[2] += saved.z;
    mat.UpdateRW();
}

// 0x6deb10
void CAutomobile::DoHeliDustEffect(float param_2, float param_3) {
    if ((this->m_nVehicleSubType != 3 || this->m_wheelSpeed[1] <= (float)0.11250000447034836) && this->m_nVehicleSubType != 4) {
        if (this->m_pDustParticle != 0) {
            this->m_pDustParticle->Kill();
            this->m_heliDustFxTimeConst = 0.0f;
            this->m_pDustParticle = 0;
        }
        return;
    }
    float waterZ = -1000.0f;
    float* pos = m_matrix ? &m_matrix->pos.x : &m_placement.x;
    CColPoint colPt;
    CEntity* hitEnt = 0;
    ProcessVerticalLine((CVector*)pos, -1000.0f, &colPt, &hitEnt, 1, 0, 0, 0, 0, 0, 0);
    float groundZ = colPt.point.z;
    char isSand = gSurfaceInfos.IsSand(colPt.surfaceB);
    bool overWater = false;
    pos = m_matrix ? &m_matrix->pos.x : &m_placement.x;
    if (GetWaterLevel(pos[0], pos[1], pos[2], &waterZ, false, 0) != 0 && groundZ < waterZ) {
        groundZ = waterZ;
        overWater = true;
    }
    short model = this->m_modelIndex;
    float maxH = (model == 0x1f5 || model == 0x1d1) ? 3.0f : 30.0f;
    maxH *= param_3;
    float* camPos = gCamera.m_matrix ? &gCamera.m_matrix->pos.x : &gCamera.m_placement.x;
    pos = m_matrix ? &m_matrix->pos.x : &m_placement.x;
    float dx = pos[0] - camPos[0];
    float dy = pos[1] - camPos[1];
    float dz = pos[2] - camPos[2];
    if (dx * dx + dy * dy + dz * dz >= 2500.0f || (pos[2] - groundZ) >= maxH) {
        if (this->m_pDustParticle != 0) {
            this->m_pDustParticle->Kill();
            this->m_heliDustFxTimeConst = 0.0f;
            this->m_pDustParticle = 0;
        }
        return;
    }
#ifdef GTA_PORT
    // Port: the danger event under a low heli was added every 20th frame (docs/fps V30): every 20th 30 fps frame.
    unsigned dustFrame30;
    if (PortFrame30(&dustFrame30) && dustFrame30 % 20 == 0) {
#else
    if (CTimer::m_FrameCounter % 20 == 0) {
#endif
        float evDist = (model == 0x208) ? 30.0f : 20.0f;
        if ((pos[2] - groundZ) < evDist) {
            CEventDanger ev(this, evDist);
            ((CEventGroup*)GetEventGlobalGroup())->Add(&ev, false);
        }
    }
    if (this->m_pDustParticle == 0) {
        CVector zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        CFxSystem* fx = gFxManager.CreateFxSystemByName("heli_dust", &zero, (RwMatrix_fx*)0, 1);
        this->m_pDustParticle = fx;
        if (fx != 0) {
            fx->SetLocalParticles(1);
            fx->Play();
        }
    }
    CFxSystem* fx = this->m_pDustParticle;
    if (fx == 0) return;
    pos = m_matrix ? &m_matrix->pos.x : &m_placement.x;
    float intensity = ((maxH - (pos[2] - groundZ)) / maxH) * param_2;
    intensity *= intensity;
    float cur = this->m_heliDustFxTimeConst;
    if (intensity > cur) {
        float next = cur + (float)0.03999999910593033;
        this->m_heliDustFxTimeConst = (next < intensity) ? next : intensity;
    } else if (intensity < cur) {
        float next = cur - (float)0.03999999910593033;
        this->m_heliDustFxTimeConst = (intensity < next) ? next : intensity;
    }
    fx->SetConstTime(1, this->m_heliDustFxTimeConst); // 0x4b1d00
    CVector fxPos;
    fxPos.x = pos[0];
    fxPos.y = pos[1];
    fxPos.z = groundZ;
    fx->SetOffsetPos(&fxPos);
    if (!overWater) {
        fx->EnablePrim(0, isSand == 0 ? 1 : 0);
        fx->EnablePrim(1, isSand != 0 ? 1 : 0);
        fx->EnablePrim(2, 0);
    } else {
        fx->EnablePrim(0, 0);
        fx->EnablePrim(1, 0);
        fx->EnablePrim(2, 1);
    }
}

// 0x6df9f0
void CAutomobile::SetPanelDamage(int param_2, char param_3) {
    CDamageManager* dm = &m_damageManager;
    unsigned char st = dm->GetPanelStatus(param_2);
    int node = (int)CDamageManager::GetCarNodeIndexFromPanel(param_2);
    if (this->m_aCarNodes[node] != 0) {
        unsigned int flags = (unsigned int)((CVehicleModelInfo*)gModelInfos[this->m_modelIndex])->m_pVehicleStruct->field_310;
        if ((flags & (1u << node)) != 0) {
            if (st == 2) {
                if ((this->m_pHandling->m_nModelFlags & 0x10000000) == 0) {
                    for (int i = 0; i <= 3; ++i) {
                        if (m_panels[i].field_0 == -1) {
                            if (node != 0x12 && node != 0xf && node != 0xe) {
                                // sic: i reaches 3, one past m_panels (the original's loop bound)
                                (m_panels + i)->InitialisePanel(node, 1, RandomFloat(-0.2f, -0.5f));
                            }
                            break;
                        }
                        if (m_panels[i].field_0 == node) break;
                    }
                    SetComponentVisibility(this->m_aCarNodes[node], 2);
                }
            } else if (st == 1) {
                if (param_2 == 4) {
                    GetVehicleAudio().AddAudioEvent(0x5b, 0.0f);
                }
                SetComponentVisibility(this->m_aCarNodes[node], 2);
            } else if (st == 3) {
                if (param_3 == 0) {
                    SpawnFlyingComponent(node, 5);
                } else if (param_2 == 4) {
                    CarWindscreenShatters(this, 0);
                }
                SetComponentVisibility(this->m_aCarNodes[node], 0);
            }
        }
    }
}

// 0x6dfb70
void CAutomobile::SetDoorDamage(int door, char param_3) {
    CDamageManager* dm = &m_damageManager;
    unsigned char st = dm->GetDoorStatus(door);
    int node = (int)CDamageManager::GetCarNodeIndexFromDoor(door);
    if (this->m_aCarNodes[node] == 0) return;
    if (!CanDoorsBeDamaged() && st > 2 && door != 0 && door != 1) {
        m_doors[door].Open(0.0f);
        dm->SetDoorStatus(door, 2);
        return;
    }
    if (door == 1 && (this->m_pHandling->m_nModelFlags & 0x80) != 0) {
        if (st == 1) {
            unsigned int flags = (unsigned int)((CVehicleModelInfo*)gModelInfos[this->m_modelIndex])->m_pVehicleStruct->field_310;
            st = ((flags & (1u << node)) == 0) ? 4 : 2;
        } else if (st == 3) {
            st = 4;
        }
        dm->SetDoorStatus(1, st);
    }
    if (st == 2) {
        unsigned int flags = (unsigned int)((CVehicleModelInfo*)gModelInfos[this->m_modelIndex])->m_pVehicleStruct->field_310;
        if ((flags & (1u << node)) != 0) {
            SetComponentVisibility(this->m_aCarNodes[node], 2);
        }
        CDoor* dp = &m_doors[door];
        if (dp->m_prevAngle != 0.0f) {
            dp->m_angle = 0.0f;
            dp->m_prevAngle = 0.0f;
            dp->m_angVel = 0.0f;
            CMatrix mat(&this->m_aCarNodes[node]->modelling, false);
            CVector keep = mat.pos;
            mat.SetRotateXYZ(0.0f, 0.0f, 0.0f);
            mat.pos.x += keep.x;
            mat.pos.y += keep.y;
            mat.pos.z += keep.z;
            mat.UpdateRW();
            GetVehicleAudio().AddAudioEvent(door + 84, 0.0f);
        }
    } else if (st == 4) {
        if (param_3 == 0) {
            if (door == 0) {
                CPhysical* comp = SpawnFlyingComponent(node, 3);
                GetVehicleAudio().AddFlyingComponentEvent(0x5d, comp);
            } else {
                SpawnFlyingComponent(node, door == 1 ? 4 : 2);
            }
        }
        SetComponentVisibility(this->m_aCarNodes[node], 0);
    } else if (st == 1 || st == 3) {
        RwFrameForAllObjects(this->m_aCarNodes[node], SetAtomicFlagCB, (void *)(intptr_t)0x400);
        if (door == 0) {
            this->m_doors[0].m_angVel = 0.2f;
        }
    }
}

// 0x6e1e50
void CAutomobile::BlowUpCar(CEntity* damager, bool noEffect) {
    if ((this->m_vehicleFlagBytes[2] & 0x20) == 0) return;
    if (damager == FindPlayerPed(-1) || damager == FindPlayerVehicle(-1, false)) {
        gPlayerInfos[gPlayerIndex].m_nHavocCaused += 20;
        gPlayerInfos[gPlayerIndex].m_fCurrentChaseValue += 10.0;
        IncrementStat(0x7d, (float)(rand() % 6000 + 4000));
    }
    if (this->m_modelIndex == 0x1e8) {
        CWanted::bUseNewsHeliInAdditionToPolice = 0;
    }
    this->m_vecMoveSpeed.z += 0.12999999523162842;
    this->m_physicalFlags |= 0x20000000;
    this->m_typeStatus = (this->m_typeStatus & 7) | 0x28;
    this->m_nTimeWhenBlowedUp = gTimeMs;
    SetClumpForAllAtomicsFlag(this->m_rwObject, 0x4000);
    m_damageManager.FuckCarCompletely(false);
    if (this->m_modelIndex != 0x234 && this->m_modelIndex != 0x1b9) {
        SetBumperDamage(5, 0);
        SetBumperDamage(6, 0);
        SetDoorDamage(0, 0);
        SetDoorDamage(1, 0);
        SetDoorDamage(2, 0);
        SetDoorDamage(3, 0);
        SetDoorDamage(4, 0);
        SetDoorDamage(5, 0);
        SpawnFlyingComponent(5, 1);
        RwObject* atomic = 0;
        RwFrameForAllObjects(this->m_aCarNodes[5], FindRenderableComponentAtomic, &atomic);
        if (atomic != 0) atomic->flags = 0;
    }
    this->m_bombFlags &= 0xf8;
    this->m_fHealth = 0.0f;
    this->m_wBombTimer = 0;
    float* pos = m_matrix ? &m_matrix->pos.x : &m_placement.x;
    gCamera.CamShake(0.4f, pos[0], pos[1], pos[2]);
    KillPedsInVehicle();
    KillPedsGettingInVehicle();
    this->m_vehicleFlagBytes[0] &= 0xaf;
    this->m_bombFlags &= 0xe7;
    this->m_vehicleLowerFlagBytes[1] &= 0x7f;
    this->m_autoFlags &= 0xfe;
    if ((this->m_vehicleFlagBytes[0] & 2) != 0) {
        this->m_vehicleFlagBytes[0] &= 0xfd;
        gCarCounts[5]--;
    }
    if ((this->m_vehicleFlagBytes[0] & 4) != 0) {
        this->m_vehicleFlagBytes[0] &= 0xfb;
        gCarCounts[6]--;
    }
    ChangeLawEnforcerState(0);
    gFireManager.StartFire((CPhysical*)this, damager, 0.8f, 1, 7000, 0);
    CDarkel::RegisterCarBlownUpByPlayer((CVehicle*)this, 0);
    CMatrix* m = m_matrix;
    pos = m ? &m->pos.x : &m_placement.x;
    float spread = (this->m_nVehicleSubType == 0 || this->m_nVehicleSubType == 2) ? 0.75f : 0.1f;
    CColModel* col = GetColModel();
    float rx = ((2.0f * spread) * ((float)rand() / (float)32767.0) - spread) * col->m_vecMax.x;
    float ry = ((2.0f * spread) * ((float)rand() / (float)32767.0) - spread) * col->m_vecMax.y;
    float rz = ((float)rand() / (float)32767.0 + (float)0.5) * col->m_vecMax.z;
    int expType = (this->m_modelIndex == 0x234 || this->m_modelIndex == 0x1b9) ? 5 : 4;
    CVector at = CVector(pos[0] + rx * m->right.x + ry * m->up.x, pos[1] + rx * m->right.y + ry * m->up.y,
                  pos[2] + rx * m->right.z + ry * m->up.z - rz);
    AddExplosion(this, damager, expType, at, 0, 1, -1.0f, noEffect);
}

// 0x6e22a0
void CAutomobile::BlowUpCarCutSceneNoExtras(int a0, int a1, int a2, int a3) {
    char param_2 = (char)a0;
    int param_3 = a1;
    char param_4 = (char)a2;
    if ((this->m_vehicleFlagBytes[2] & 0x20) == 0) return;
    if (this->m_nVehicleSubType == 4 && (this->m_typeStatus & 0xf8) != 0) {
        switch ((signed char)this->m_autoPilot.m_nCarMission) /* the original loads it signed (movsx) */ {
            case 0x16:
            case 0x23:
            case 0x24:
            case 0x25:
            case 0x3b:
            case 0x3e:
            case 0x3f:
                this->m_autoPilot.m_nCarMission = 0x39;
                return;
        }
    }
    if (this->m_modelIndex == 0x1e8) {
        CWanted::bUseNewsHeliInAdditionToPolice = 0;
    }
    if (param_4 == 0) {
        this->m_vecMoveSpeed.z += 0.12999999523162842;
    }
    this->m_physicalFlags |= 0x20000000;
    this->m_typeStatus = (this->m_typeStatus & 7) | 0x28;
    this->m_nTimeWhenBlowedUp = gTimeMs;
    SetClumpForAllAtomicsFlag(this->m_rwObject, 0x4000);
    m_damageManager.FuckCarCompletely(param_4 != 0);
    if (this->m_modelIndex != 0x1b9) {
        SetBumperDamage(5, param_3);
        SetBumperDamage(6, param_3);
        for (int d = 0; d < 6; ++d) SetDoorDamage(d, (char)param_3);
        if ((char)param_3 == 0) {
            SpawnFlyingComponent(5, 1);
        }
        RwObject* atomic = 0;
        if (param_4 == 0) {
            RwFrameForAllObjects(this->m_aCarNodes[5], FindRenderableComponentAtomic, &atomic);
            if (atomic != 0) atomic->flags = 0;
        }
    }
    this->m_bombFlags &= 0xf8;
    this->m_fHealth = 0.0f;
    this->m_wBombTimer = 0;
    if (param_2 == 0) {
        float* pos = m_matrix ? &m_matrix->pos.x : &m_placement.x;
        gCamera.CamShake(0.4f, pos[0], pos[1], pos[2]);
    }
    KillPedsInVehicle();
    this->m_vehicleFlagBytes[0] &= 0xaf;
    this->m_bombFlags &= 0xe7;
    this->m_vehicleLowerFlagBytes[1] &= 0x7f;
    this->m_autoFlags &= 0xfe;
    if ((this->m_vehicleFlagBytes[0] & 2) != 0) {
        this->m_vehicleFlagBytes[0] &= 0xfd;
        gCarCounts[5]--;
    }
    if ((this->m_vehicleFlagBytes[0] & 4) != 0) {
        this->m_vehicleFlagBytes[0] &= 0xfb;
        gCarCounts[6]--;
    }
    ChangeLawEnforcerState(0);
    if (param_4 == 0) {
        CDarkel::RegisterCarBlownUpByPlayer((CVehicle*)this, 0);
        gFireManager.StartFire((CPhysical*)this, 0, 0.8f, 1, 7000, 0);
        AddExplosion(this, 0, 1, *GetPosition(), 0, a3, -1.0f, 0);
    }
}

#pragma function(floor) // the original calls floor (0x853c10) as an opaque function here: with the intrinsic form MSVC moves the position loads past the calls (56.8% -> 42.6%)
// 0x6e28b0
void CAutomobile::MakeTyresMuddy() {
    // every intermediate is stored as float, the divide/add constants are double
    float tx0 = (float)((m_matrix ? &m_matrix->pos.x : &m_placement.x)[0] - 2.0);
    float tx1 = (float)((m_matrix ? &m_matrix->pos.x : &m_placement.x)[0] + 2.0);
    float ty0 = (float)((m_matrix ? &m_matrix->pos.x : &m_placement.x)[1] - 2.0);
    float ty1 = (float)(2.0 + (m_matrix ? &m_matrix->pos.x : &m_placement.x)[1]);
    int x0 = (int)(float)floor((double)(float)((double)tx0 / 50.0 + 60.0));
    int y0 = (int)(float)floor((double)(float)((double)ty0 / 50.0 + 60.0));
    int x1 = (int)(float)floor((double)(float)((double)tx1 / 50.0 + 60.0));
    int y1 = (int)(float)floor((double)(float)((double)ty1 / 50.0 + 60.0));
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > 0x77) x1 = 0x77;
    if (y1 > 0x77) y1 = 0x77;
    if (gScanCode < 0xffff) {
        gScanCode++;
    } else {
        ClearScanCodes();
        gScanCode = 1;
    }
    for (int y = y0; y <= y1; ++y) {
        for (int x = x0; x <= x1; ++x) {
            CRepeatSector* list = &gRepeatSectors[(y & 0xf) * 16 + (x & 0xf)];
            MakeTyresMuddySectorList(list);
        }
    }
}

// 0x6e2a70
bool CAutomobile::SetTowLink(CAutomobile* a0, int a1) {
    CVehicle* towed = (CVehicle*)(intptr_t)a0;
    CVehicle** pTow = &m_pTowingVehicle;
    char param_3 = (char)a1;
    if (towed == 0) return false;
    if (*pTow != 0) return false;
    unsigned char st = this->m_typeStatus >> 3;
    if (st != 3 && st != 10 && st != 4) {
        if (st != 2) return false;
        SlowVehicleAtPathNode(this);
    }
    this->m_typeStatus = (this->m_typeStatus & 7) | 0x50;
    *pTow = towed;
    towed->RegisterReference((CEntity**)pTow);
    towed->m_pVehicleBeingTowed = this;
    RegisterReference((CEntity**)&towed->m_pVehicleBeingTowed);
    RemoveFromMovingList();
    towed->RemoveFromMovingList();
    AddToMovingList();
    towed->AddToMovingList();
    if (param_3 == 0) {
        UpdateTrailerLink(1, 0);
        return true;
    }
    short m2 = towed->m_modelIndex;
    if (m2 == 0x20d || m2 == 0x213) {
        ((CAutomobile*)*pTow)->m_wMiscComponentAngle = gTowArmLowAngle;
    }
    float heading = 0.0f;
    if (towed->m_matrix == 0) {
        heading = towed->m_placement.heading;
    } else {
        heading = (float)atan2((double)-towed->m_matrix->up.x, (double)towed->m_matrix->up.y);
    }
    if (!m_matrix) {
        this->m_placement.heading = heading;
    } else {
        this->m_matrix->SetRotateZOnly(heading);
    }
    CVector pt1, pt2;
    pt1.x = pt1.y = pt1.z = 0.0f;
    pt2.x = pt2.y = pt2.z = 0.0f;
    if (GetTowHitchPos(&pt1, true, this)) {
        if (towed->GetTowBarPos(&pt2, true, this)) { // vtable slot 60 (+0xf0)
            float* mypos = m_matrix ? &m_matrix->pos.x : &m_placement.x;
            CVector newPos;
            newPos.x = pt2.x - (pt1.x - mypos[0]);
            newPos.y = pt2.y - (pt1.y - mypos[1]);
            newPos.z = pt2.z - (pt1.z - mypos[2]);
            SetPosnV(&newPos);
            AutomobileSetup();
            return true;
        }
    }
    return false;
}
