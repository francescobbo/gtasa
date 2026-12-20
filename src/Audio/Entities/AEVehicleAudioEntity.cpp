#include "AEVehicleAudioEntity.h"
#include "AEVehicleAudioParams.h"
#include "AEVehicleAudioSettings.h"
#include "AEAudioUtility.h"
#include "AEAudioGameState.h"
#include "AEAudioData.h"
#include "AEAudioHardware.h"
#include "AESoundManager.h"
#include "AudioEngine.h"
#include "AEVehicleAudioConfig.h"
#include <windows.h>
#include "SurfaceInfos.h"
#include "Pad.h"
#include <string.h>
#include <math.h>
#include "AEVehicleAudioState.h"
#include "AESound.h"
#include "Vehicle.h"
#include "Automobile.h"
#include "Bike.h"
#include "Bmx.h"
#include "Train.h"
#include "Plane.h"
#include "Boat.h"
#include "Transmission.h"
#include "AudioVectorArray.h"
#include "StaticObjects.h"
#include "Ped.h"
#include "Physical.h"
#include "Camera.h"
#include "Entity.h"
#include "Matrix.h"
#include "CullZones.h"
#include "Timer.h"
// No outside users observed; internal linkage retains the native alias scheduling.
static float gSirenDopplerFactor = 0.25f; // 0x93c234
float gPlayerBicyclePreviousCrankAngle; // 0xbfb074
// Vehicle audio entity and its emitted inline helpers.
// Shared v3.0 layouts; original object ownership of inline helpers remains provisional.

// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is handlingMgr.h: static const GAME_ACCELERATION_CONST).
// 0x89a180 target: ??__EgVehicleUnitHeaderScale@@YAXXZ
float gVehicleUnitHeaderScale = gVehicleUnitHeaderScaleBase * 10.0; // 0xbf2270

// 0x89a1e0 target: ??__EgVehicleAudioInitialScale@@YAXXZ
float gVehicleAudioInitialScale = gVehicleAudioInitialScaleBase * 10.0; // 0xbfafb8
// 0x89a200 target: ??__EgDummyIdleFrequencyRange@@YAXXZ
float gDummyIdleFrequencyRange = gDummyIdleMaxFrequency - gDummyIdleMinFrequency; // 0xbfafbc
// 0x89a220 target: ??__EgDummyIdleVolumeRange@@YAXXZ
float gDummyIdleVolumeRange = gDummyIdleMaxVolume - gDummyIdleMinVolume; // 0xbfafc0
// 0x89a240 target: ??__EgDummyRevFrequencyRange@@YAXXZ
float gDummyRevFrequencyRange = gDummyRevMaxFrequency - gDummyRevMinFrequency; // 0xbfafc4
// 0x89a260 target: ??__EgDummyRevVolumeRange@@YAXXZ
float gDummyRevVolumeRange = gDummyRevMaxVolume - gDummyRevMinVolume; // 0xbfafc8
// 0x89a280 target: ??__EgPlayerAcceleratorRange@@YAXXZ
short gPlayerAcceleratorRange = gPlayerAcceleratorUpperLimit - gVehicleAudioPackedSettings.Word; // 0xbfafcc
// 0x89a2a0 target: ??__EgPlayerAcceleratorMidpoint@@YAXXZ
short gPlayerAcceleratorMidpoint = (short)(int)(gPlayerAcceleratorRange * 0.5 + (short)gVehicleAudioPackedSettings.Word); // 0xbfafd0
// 0x89a2e0 target: ??__EgPlayerAccelerateFrequencyRange@@YAXXZ
float gPlayerAccelerateFrequencyRange = gPlayerAccelerateMaxFrequency - gPlayerAccelerateMinFrequency; // 0xbfafd4
// 0x89a300 target: ??__EgPlayerAccelerateVolumeRange@@YAXXZ
float gPlayerAccelerateVolumeRange = gPlayerAccelerateMaxVolume - gPlayerAccelerateMinVolume; // 0xbfafd8
// 0x89a320 target: ??__EgPlayerAccelerateGearVolumeStep@@YAXXZ
float gPlayerAccelerateGearVolumeStep = gPlayerAccelerateVolumeRange / 5.0; // 0xbfafdc
// 0x89a340 target: ??__EgPlayerSingleGearVolume@@YAXXZ
float gPlayerSingleGearVolume = gPlayerAccelerateMinVolume; // 0xbfafe0
// 0x89a350 target: ??__EgPlayerIdleFrequencyRange@@YAXXZ
float gPlayerIdleFrequencyRange = gPlayerIdleMaxFrequency - gPlayerIdleMinFrequency; // 0xbfafe4
// 0x89a370 target: ??__EgPlayerIdleVolumeRange@@YAXXZ
float gPlayerIdleVolumeRange = gPlayerIdleMaxVolume - gPlayerIdleMinVolume; // 0xbfafe8
// 0x89a390 target: ??__EgPlayerCruiseFrequencyRange@@YAXXZ
float gPlayerCruiseFrequencyRange = gPlayerCruiseMaxFrequency - gPlayerCruiseMinFrequency; // 0xbfafec
// 0x89a3b0 target: ??__EgPlayerCruiseVolumeRange@@YAXXZ
float gPlayerCruiseVolumeRange = gPlayerCruiseMaxVolume - gPlayerCruiseMinVolume; // 0xbfaff0
// 0x89a3d0 target: ??__EgPlayerCruiseFrequencyStep@@YAXXZ
float gPlayerCruiseFrequencyStep = gPlayerCruiseFrequencyRange / gPlayerCruiseCountLimit; // 0xbfaff4
// 0x89a400 target: ??__EgPlayerCruiseVolumeStep@@YAXXZ
float gPlayerCruiseVolumeStep = gPlayerCruiseVolumeRange / gPlayerCruiseCountLimit; // 0xbfaff8
// 0x89a430 target: ??__EgPlayerSingleGearCruiseFrequency@@YAXXZ
float gPlayerSingleGearCruiseFrequency = gPlayerSingleGearFrequency; // 0xbfaffc
// 0x89a440 target: ??__EgPlayerOffFrequencyRange@@YAXXZ
float gPlayerOffFrequencyRange = gPlayerOffMaxFrequency - gPlayerOffMinFrequency; // 0xbfb000
// 0x89a460 target: ??__EgVehicleAudioInitialRange@@YAXXZ
float gVehicleAudioInitialRange = gVehicleAudioInitialRangeMax - gVehicleAudioInitialRangeMin; // 0xbfb004
// 0x89a480 target: ??__EgPlayerRevVolumeRange@@YAXXZ
float gPlayerRevVolumeRange = gPlayerRevMaxVolume - gPlayerRevMinVolume; // 0xbfb008
// 0x89a4a0 target: ??__EgPlayerRevHighWheelSpinOffsetRange@@YAXXZ
float gPlayerRevHighWheelSpinOffsetRange = gPlayerRevHighWheelSpinMaxOffset - gPlayerRevHighWheelSpinMinOffset; // 0xbfb00c
// 0x89a4c0 target: ??__EgBicycleRollingSpeedRange@@YAXXZ
float gBicycleRollingSpeedRange = gBicycleRollingBaseSpeed - gBicycleRollingMinSpeed; // 0xbfb010
// 0x89a4e0 target: ??__EgBicycleFreewheelSpeedRange@@YAXXZ
float gBicycleFreewheelSpeedRange = gBicycleFreewheelMaxSpeed - gBicycleFreewheelBaseSpeed; // 0xbfb014
// 0x89a500 target: ??__EgBoatEngineSpeedRange@@YAXXZ
float gBoatEngineSpeedRange = gBoatEngineMaxSpeed - 0.6000000238418579; // 0xbfb018
// 0x89a520 target: ??__EgTrainSpeedRange@@YAXXZ
float gTrainSpeedRange = gTrainMaxSpeed - gTrainBaseSpeed; // 0xbfb01c
// 0x89a540 target: ??__EgTrainEngineVolumeRange@@YAXXZ
float gTrainEngineVolumeRange = gTrainEngineMaxVolume - gTrainEngineBaseVolume; // 0xbfb020
// 0x89a560 target: ??__EgTrainSpecialEngineSpeedRange@@YAXXZ
float gTrainSpecialEngineSpeedRange = gTrainSpecialEngineMaxSpeed - gTrainSpecialEngineBaseSpeed; // 0xbfb024
// 0x89a580 target: ??__EgTrainSpecialTrackSpeedRange@@YAXXZ
float gTrainSpecialTrackSpeedRange = gTrainSpecialTrackMaxSpeed - gTrainSpecialTrackBaseSpeed; // 0xbfb028
// 0x89a5a0 target: ??__EgPlayerTrainBrakeSpeedRange@@YAXXZ
float gPlayerTrainBrakeSpeedRange = gPlayerTrainBrakeMaxSpeed - gPlayerTrainBrakeBaseSpeed; // 0xbfb02c
// 0x89a5c0 target: ??__EgDummyRCCarVolumeCurveRange@@YAXXZ
float gDummyRCCarVolumeCurveRange = gDummyRCCarVolumeCurveFourthPoint - gDummyRCCarVolumeCurveThirdPoint; // 0xbfb030
// 0x89a5e0 target: ??__EgDummyRCCarVolumeCurve@@YAXXZ
float gDummyRCCarVolumeCurve[8] = {0.0f, -100.0f, 0.05000000074505806f, -24.0f, 0.20000000298023224f, gDummyRCCarVolumeCurveThirdPoint, // 0x93c424
                                   1.0f, gDummyRCCarVolumeCurveFourthPoint};
// 0x89a600 target: ??__EgHovercraftVolumeRange@@YAXXZ
float gHovercraftVolumeRange = gHovercraftMaxVolume - gHovercraftBaseVolume; // 0xbfb034
// 0x89a620 target: ??__EgHovercraftSpeedRange@@YAXXZ
float gHovercraftSpeedRange = gHovercraftMaxSpeed - gHovercraftBaseSpeed; // 0xbfb038
// 0x89a640 target: ??__EgDummyGolfCartVolumeRange@@YAXXZ
float gDummyGolfCartVolumeRange = gDummyGolfCartMaxVolume - gDummyGolfCartMinVolume; // 0xbfb03c
// 0x89a660 target: ??__EgDummyGolfCartSpeedRange@@YAXXZ
float gDummyGolfCartSpeedRange = gDummyGolfCartMaxSpeed - gDummyGolfCartMinSpeed; // 0xbfb040
// 0x89a680 target: ??__EgEngineDamagePrimaryVolumeRange@@YAXXZ
float gEngineDamagePrimaryVolumeRange = gEngineDamagePrimaryMaxVolume - gEngineDamagePrimaryBaseVolume; // 0xbfb044
// 0x89a6a0 target: ??__EgEngineDamagePrimarySpeedRange@@YAXXZ
float gEngineDamagePrimarySpeedRange = gEngineDamagePrimaryMaxSpeed - gEngineDamagePrimaryBaseSpeed; // 0xbfb048
// 0x89a6c0 target: ??__EgEngineDamageSecondaryVolumeRange@@YAXXZ
float gEngineDamageSecondaryVolumeRange = gEngineDamageSecondaryMaxVolume - gEngineDamageSecondaryBaseVolume; // 0xbfb04c
// 0x89a6e0 target: ??__EgEngineDamageSecondarySpeedRange@@YAXXZ
float gEngineDamageSecondarySpeedRange = gEngineDamageSecondaryMaxSpeed - gEngineDamageSecondaryBaseSpeed; // 0xbfb050
// 0x89a700 target: ??__EgNitroPrimaryVolumeRange@@YAXXZ
float gNitroPrimaryVolumeRange = gNitroPrimaryMaxVolume - gNitroPrimaryBaseVolume; // 0xbfb054
// 0x89a720 target: ??__EgNitroPrimarySpeedRange@@YAXXZ
float gNitroPrimarySpeedRange = gNitroPrimaryMaxSpeed - gNitroPrimaryBaseSpeed; // 0xbfb058
// 0x89a740 target: ??__EgNitroSecondaryVolumeRange@@YAXXZ
float gNitroSecondaryVolumeRange = gNitroSecondaryMaxVolume - gNitroSecondaryBaseVolume; // 0xbfb05c
// 0x89a760 target: ??__EgNitroSecondarySpeedRange@@YAXXZ
float gNitroSecondarySpeedRange = gNitroSecondaryMaxSpeed - gNitroSecondaryBaseSpeed; // 0xbfb060
// 0x89a1d0 target: ??__EgStatic_89a1d0@@YAXXZ
// 0x89d5d0 target: ??__FgStatic_89a1d0@@YAXXZ
CStaticLifetimeAnchor gStatic_89a1d0;
// Owned settings / state (original initial image).
float gShamalJetFrontVolume = 8.0f;                             // 0x93c1d4
float gShamalJetRearVolume = 8.0f;                              // 0x93c1d8
float gShamalJetExtraVolume = -100.0f;                          // 0x93c1e4
float gHydraJetFrontVolume = 8.0f;                              // 0x93c1e8
float gHydraJetRearVolume = 8.0f;                               // 0x93c1ec
float gHydraJetExtraVolume = -100.0f;                           // 0x93c1f8
float gAt400JetFrontVolume = 20.0f;                             // 0x93c1fc
float gAt400JetRearVolume = 20.0f;                              // 0x93c200
float gAt400JetRevVolume = 6.0f;                                // 0x93c204
float gAt400JetExtraVolume = -8.0f;                             // 0x93c210
float gAndromadaJetFrontVolume = 8.0f;                          // 0x93c214
float gAndromadaJetRearVolume = 8.0f;                           // 0x93c218
float gAndromadaJetExtraVolume = -12.0f;                        // 0x93c224
int gAircraftAudibleStallShortMinMs = 25;                       // 0x93c110
int gAircraftAudibleStallShortMaxMs = 75;                       // 0x93c114
int gAircraftAudibleStallLongMinMs = 175;                       // 0x93c118
int gAircraftAudibleStallLongMaxMs = 250;                       // 0x93c11c
int gAircraftSilentStallShortMinMs = 75;                        // 0x93c120
int gAircraftSilentStallShortMaxMs = 175;                       // 0x93c124
int gAircraftSilentStallLongMinMs = 400;                        // 0x93c128
int gAircraftSilentStallLongMaxMs = 410;                        // 0x93c12c
float gAircraftCriticalDamageSpeedFactor = 0.8f;  // 0x93c144
float gAircraftCriticalDamageVolumeOffset = -18.0f;             // 0x93c148
float gAircraftSevereDamageSpeedFactor = 0.85f;   // 0x93c14c
float gAircraftSevereDamageVolumeOffset = -12.0f;               // 0x93c150
float gAircraftModerateDamageSpeedFactor = 0.9f; // 0x93c154
float gAircraftModerateDamageVolumeOffset = -9.0f;              // 0x93c158
float gAircraftLightDamageSpeedFactor = 0.95f;     // 0x93c15c
float gAircraftLightDamageVolumeOffset = -6.0f;                 // 0x93c160

// 0x5005e0
int CVehicle::HasActiveAlarm() {
    CVehicle* vehicle = this;
    unsigned short id = vehicle->m_nAlarmState;
    if (id != 0 && id != 0xffff && (vehicle->m_typeStatus & 0xf8) != 0x28)
        return 1;
    return 0;
}

// 0x5004c0
void CAESound::SetDoppler(float a0) { m_Doppler = a0; }

// 0x5004d0
float CAudioVectorArray::GetX(unsigned char a0) { return m_Values[a0].x; }

// 0x5004f0
float CAudioVectorArray::GetY(unsigned char a0) { return m_Values[a0].y; }

// 0x500510
float CAudioVectorArray::GetZ(unsigned char a0) { return m_Values[a0].z; }

// 0x5005a0
bool CVehicle::IsHandbrakeOn() {
    // Matching: a byte bitfield keeps the test in AL, as in the original inline getter.
    union {
        unsigned char value;
        struct {
            unsigned char reserved : 5;
            unsigned char handbrake : 1;
            unsigned char rest : 2;
        } bits;
    } flags;
    flags.value = m_vehicleFlagBytes[0];
    return flags.bits.handbrake;
}

// the ten vehicle sound bank slots (7..16): bank id and users per slot
// a vehicle bank slot holding bank (one more user if it already does; else a free one, loaded), -1 when none
// 0x500610
short CAEVehicleAudioEntity::RequestBankSlot(short bank) {
    int freeSlot = -1;
    for (short i = 0; i < 10; i++) {
        if (gVehicleAudioBankSlots[i].BankID == bank) {
            gVehicleAudioBankSlots[i].RefCount++;
            return i + 7;
        }
        if (gVehicleAudioBankSlots[i].RefCount <= 0)
            freeSlot = (unsigned short)i;
    }
    if ((short)freeSlot == -1)
        return -1;
    for (short k = 0; k < 10; k++) {
        unsigned short j = (k + gNextVehicleAudioBankSlot) % 10;
        short js = (short)j;
        if (gVehicleAudioBankSlots[js].RefCount <= 0) {
            gVehicleAudioBankSlots[js].RefCount++;
            gNextVehicleAudioBankSlot = (short)((js + 1) % 10);
            freeSlot = j;
            break;
        }
    }

    AESoundManager.CancelSoundsInBankSlot((short)freeSlot + 7, 1);
    AEAudioHardware.LoadSoundBank(bank, (short)freeSlot + 7);
    gVehicleAudioBankSlots[(short)freeSlot].BankID = bank;
    gVehicleAudioBankSlots[(short)freeSlot].RefCount = 1;
    return (short)freeSlot + 7;
}

// 0x500700
void ReleaseVehicleBankSlot(int slot) {
    unsigned short index = (unsigned short)(slot - 7);
    if (index > 9)
        return;
    short users = gVehicleAudioBankSlots[(short)index].RefCount;
    if (users > 0)
        gVehicleAudioBankSlots[(short)index].RefCount = users - 1;
    else
        gVehicleAudioBankSlots[(short)index].RefCount = 0;
}

// 0x500740
bool VehicleBankSlotHasBank(int slot, short bank) {
    unsigned short index = (unsigned short)(slot - 7);
    if (index <= 9)
        return gVehicleAudioBankSlots[(short)index].BankID == bank ? true : false;
    return false;
}

// 0x5008c0
tVehicleAudioSettings* StaticGetPlayerVehicleAudioSettingsForRadio() { return gVehicleAudioSettingsForRadio; }

// 0x5008d0
void DisableHelicoptors() { gVehicleAudioHelicoptersDisabled = 1; }

// 0x5008e0
void EnableHelicoptors() { gVehicleAudioHelicoptersDisabled = 0; }

// 0x5008f0
int CAEVehicleAudioEntity::GetVehicleSoundCategory() {
    if (m_IsInitialised && m_Entity) {
        switch (m_AuSettings.VehicleAudioTypeForName) {
            case 0:
            case 1:
            case 2:
            case 4:
            case 5:
            case 9:
            case 10:
            case 14:
            case 22:
            case 23:
            case 31:
            case 38:
                return 0;
            case 25:
            case 29:
            case 30:
                return 1;
        }
    }
    return 2;
}

// 0x5009b0
bool CAEVehicleAudioEntity::IsAccInhibitedBackwards(tVehicleAudioParams* params) {
    if (!(params->WheelSpin > 5.0f) && params->NumDriveWheelsOnGround) {
        return false;
    }
    return true;
}

// 0x5009e0
bool CAEVehicleAudioEntity::IsAccInhibitedForLowSpeed(const tVehicleAudioParams* params) {
    if (!m_IsSingleGear && params->Speed < gAccelerationInhibitSpeedThreshold)
        return true;
    return false;
}

// 0x500a20
void CAEVehicleAudioEntity::InhibitAccForTime(int duration) { m_TimeBeforeAllowAccelerate = (int&)gTimeMs + duration; }

// 0x500a50
void CAEVehicleAudioEntity::InhibitCrzForTime(int duration) { m_TimeBeforeAllowCruise = (int&)gTimeMs + duration; }

// 0x5015c0
void CAEVehicleAudioEntity::DisableHelicoptor() { m_IsHelicopterDisabled = 1; }

// 0x5015d0
void CAEVehicleAudioEntity::EnableHelicoptor() { m_IsHelicopterDisabled = 0; }

// 0x5015e0
void* CAEVehicleAudioEntity::CopyModelAudioSettings(void* out, short model) {
    return memcpy(out, &gVehicleAudioSettings[model - 400], sizeof(tVehicleAudioSettings));
}

// the vehicle's absolute gas-pedal input into its smoothed copy (+0x964 for type 0, +0x808 for type 9),
// rising by at most 0x93bf84 and falling by 0x93bf88 per call
// 0x501890
void CAEVehicleAudioEntity::UpdateGasPedalAudio(CVehicle* vehicle, int type) {
    float v = fabsf(vehicle->m_gasPedal);
    float* p;
    if (type != 0) {
        if (type != 9)
            return;
        p = &((CBike*)vehicle)->m_GasPedalAudioRevs;
    } else {
        p = &((CAutomobile*)vehicle)->m_GasPedalAudioRevs;
    }
#ifdef GTA_PORT
    // Port: the smoothed gas pedal rose 0.09 / fell 0.07 per frame, 5.5x faster at 165 fps (docs/fps S15). Steps
    // scaled to a 30 fps frame (PortK() is exactly 1 at 30 fps or slower).
    float rise = gGasPedalAudioRiseStep * PortK();
    float fall = gGasPedalAudioFallStep * PortK();
    if (v > *p) {
        if (*p + rise < v) {
            *p = *p + rise;
            return;
        }
    } else {
        if (v < *p - fall) {
            *p = *p - fall;
            return;
        }
    }
#else
    if (v > *p) {
        if (*p + gGasPedalAudioRiseStep < v) {
            *p = *p + gGasPedalAudioRiseStep;
            return;
        }
    } else {
        if (v < *p - gGasPedalAudioFallStep) {
            *p = *p - gGasPedalAudioFallStep;
            return;
        }
    }
#endif
    *p = v;
}

// 0x501d40
void CAEVehicleAudioEntity::GetSirenState(char* siren, char* fastSiren, tVehicleAudioParams* params) {
    if (m_IsWreckedVehicle) {
        *siren = 0;
        return;
    }
    if (m_HasSiren) {
        CVehicle* vehicle = params->Vehicle;
        if ((vehicle->m_vehicleLowerFlagBytes[1] & 128)) {
            *siren = 1;
            vehicle = params->Vehicle; // Matching: reload after the potentially aliasing output store.
            if ((vehicle->m_typeStatus & 248) != 32) {
                if (vehicle->m_hornTimer && vehicle->m_modelIndex != 423) {
                    *fastSiren = 1;
                    return;
                }
                *fastSiren = 0;
                return;
            } else {
                *siren = 0;
                return;
            }
        }
        *siren = 0;
        return;
    }
    *siren = 0;
}

// 0x501dc0
void CAEVehicleAudioEntity::StopVehicleSoundSlot(short slot) {
    CAESound*& sound = m_EngineSounds[slot].Sound;
    if (sound) {
        sound->SetFlags(4, 0);
        sound->StopSound();
        sound = 0;
    }
}

// 0x501df0
void __stdcall VehicleAudioNoOp(int) {}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// 0x501e80
CAEVehicleAudioEntity::CAEVehicleAudioEntity() {
    m_IsInitialised = 0;
    m_Entity = 0;
}

static __forceinline void InitialiseVehicleEventSound(CAESound& sound, CAEVehicleAudioEntity* owner,
                                                      short bank, short sfx, float volume) {
    CEntity* entity = owner->m_Entity;
    CVector* position = entity->m_matrix ? &entity->m_matrix->pos : (CVector*)&entity->m_placement;
    sound.Initialise(bank, sfx, owner, *position, volume, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
}

// one-shot sounds of the vehicle by event id (0x4e-0x7a; a: the strength for 0x63)
// 0x501ec0
void CAEVehicleAudioEntity::AddAudioEvent(int ev, float a) {
    CAESound s;
    if (!AEAudioHardware.IsSoundBankLoaded(0x8a, 0x13) || !AEAudioHardware.IsSoundBankLoaded(0x27, 2) || !AEAudioHardware.IsSoundBankLoaded(0x1b, 3))
        return;
    short sfx;
    float v;
    switch (ev) {
        case 0x4e:
        case 0x4f:
        case 0x50:
        case 0x51:
        case 0x52:
        case 0x53:
            switch (m_AuSettings.DoorType) {
                case 4: sfx = 0x2a; break;
                case 0: sfx = 0x27; break;
                case 1: sfx = 0x29; break;
                case 3: sfx = 0x2b; break;
                default: sfx = 0x28; break;
            }
            InitialiseVehicleEventSound(s, this, 0x13, sfx, (float)gFrontendVolumes[0x4e]);
            s.m_SpeedVariance = 0.02f;
            AESoundManager.RequestNewSound(&s);
            break;
        case 0x54:
        case 0x55:
        case 0x56:
        case 0x57:
        case 0x58:
        case 0x59:
            switch (m_AuSettings.DoorType) {
                case 4: sfx = 0x23; break;
                case 0: sfx = 0x20; break;
                case 1: sfx = 0x22; break;
                case 3: sfx = 0x24; break;
                default: sfx = 0x21; break;
            }
            InitialiseVehicleEventSound(s, this, 0x13, sfx, (float)gFrontendVolumes[0x54]);
            s.m_SpeedVariance = 0.02f;
            AESoundManager.RequestNewSound(&s);
            break;
        case 0x5a:
            InitialiseVehicleEventSound(s, this, 3, 0, (float)gFrontendVolumes[0x5a]);
            AESoundManager.RequestNewSound(&s);
            break;
        case 0x5b:
            InitialiseVehicleEventSound(s, this, 2, 0x44, (float)gFrontendVolumes[0x5b]);
            AESoundManager.RequestNewSound(&s);
            break;
        case 0x5c:
            InitialiseVehicleEventSound(s, this, 2, 0x35, (float)gFrontendVolumes[0x5c]);
            AESoundManager.RequestNewSound(&s);
            break;
        case 0x63: {
            v = (float)gFrontendVolumes[0x63];
            if (gTimeMs < m_TimeSplashLastTriggered + gBoatWaveHitIntervalMs || a < gBoatWaveHitMinIntensity)
                break;
            a /= gBoatWaveHitFullVolumeIntensity;
            float f = a;
            float c = (f < 1.0f) ? f : 1.0f;
            if (c < 0.0)
                break;
            if (f >= 1.0f)
                c = 1.0f;
            else if (c <= 1.0e-5f)
                break;
            if (gUnderWaterness >= 0.5f)
                break;
            InitialiseVehicleEventSound(s, this, 2, 0x42, (float)(AudioLog10(c) * 20.0 + v + gBoatWaveHitVolumeOffset));
            AESoundManager.RequestNewSound(&s);
            m_TimeSplashLastTriggered = gTimeMs;
            break;
        }
        case 0x64:
            v = (float)gFrontendVolumes[100];
            if (m_DummySlot == -1 || !AEAudioHardware.IsSoundBankLoaded(m_DummyEngineBank, m_DummySlot))
                break;
            sfx = (short)RandomTrackIndex(3, 5);
            InitialiseVehicleEventSound(s, this, m_DummySlot, sfx, v);
            s.m_Speed = 1.0f;
            s.m_SpeedVariance = 0.1f;
            s.m_RollOffFactor = 2.0f;
            AESoundManager.RequestNewSound(&s);
            break;
        case 0x77: {
            v = (float)gFrontendVolumes[0x77];
            switch (m_AuSettings.VehicleAudioType) {
                case 1: v -= 3.0f; break;
                case 2: v -= 6.0f; break;
            }
            if (!AEAudioHardware.IsSoundBankLoaded(0x27, 2))
                break;
            float speed;
            short playTime;
            if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0x77, this)) {
                speed = 0.8f;
                playTime = 0x28;
            } else {
                speed = 0.94f;
                playTime = 0;
            }
            InitialiseVehicleEventSound(s, this, 2, 0x1d, v);
            s.m_Speed = speed;
            s.m_SpeedVariance = 0.060000002f;
            s.m_RollOffFactor = 1.5f;
            s.m_Flags = 0x20;
            s.m_PlayTime = playTime;
            s.m_Event = 0x77;
            AESoundManager.RequestNewSound(&s);
            break;
        }
        case 0x79:
            v = (float)gFrontendVolumes[0x79];
            switch (m_AuSettings.VehicleAudioType) {
                case 1: v -= 3.0f; break;
                case 2: v -= 6.0f; break;
            }
            if (!AEAudioHardware.IsSoundBankLoaded(0x27, 2))
                break;
            InitialiseVehicleEventSound(s, this, 2, 0x21, v - 2.0f);
            s.m_Speed = 1.0f;
            s.m_SpeedVariance = 0.060000002f;
            s.m_RollOffFactor = 1.5f;
            s.m_Flags = 0x20;
            s.m_PlayTime = 0;
            s.m_Event = 0x79;
            AESoundManager.RequestNewSound(&s);
            InitialiseVehicleEventSound(s, this, 2, (short)RandomTrackIndex(0x14, 0x1c), v);
            s.m_Speed = 1.0f;
            s.m_SpeedVariance = 0.060000002f;
            s.m_RollOffFactor = 1.5f;
            s.m_Flags = 0x20;
            s.m_PlayTime = 0x37;
            s.m_Event = 0x79;
            AESoundManager.RequestNewSound(&s);
            break;
        case 0x78:
            v = (float)gFrontendVolumes[0x78];
            switch (m_AuSettings.VehicleAudioType) {
                case 1: v -= 3.0f; break;
                case 2: v -= 6.0f; break;
            }
            if (!AEAudioHardware.IsSoundBankLoaded(0x27, 2))
                break;
            InitialiseVehicleEventSound(s, this, 2, (short)RandomTrackIndex(0x2f, 0x31), v);
            s.m_Speed = 1.0f;
            s.m_SpeedVariance = 0.060000002f;
            s.m_RollOffFactor = 1.5f;
            s.m_Flags = 0x20;
            s.m_PlayTime = 0;
            s.m_Event = 0x79; // sic: 0x78 tags its sound 0x79
            AESoundManager.RequestNewSound(&s);
            break;
        case 0x7a:
            v = (float)gFrontendVolumes[0x7a];
            switch (m_AuSettings.VehicleAudioType) {
                case 1: v -= 3.0f; break;
                case 2: v -= 6.0f; break;
            }
            if (!AEAudioHardware.IsSoundBankLoaded(0x27, 2))
                break;
            InitialiseVehicleEventSound(s, this, 2, 0x1f, v - 2.0f);
            s.m_Speed = 1.0f;
            s.m_SpeedVariance = 0.060000002f;
            s.m_RollOffFactor = 1.5f;
            s.m_Flags = 0x20;
            s.m_PlayTime = 0;
            s.m_Event = 0x7a;
            AESoundManager.RequestNewSound(&s);
            InitialiseVehicleEventSound(s, this, 2, (short)RandomTrackIndex(0x14, 0x1c), v);
            s.m_Speed = 1.0f;
            s.m_SpeedVariance = 0.060000002f;
            s.m_RollOffFactor = 1.5f;
            s.m_Flags = 0x20;
            s.m_PlayTime = 0x19;
            s.m_Event = 0x7a;
            AESoundManager.RequestNewSound(&s);
            break;
        case 0x66:
            if (!AEAudioHardware.IsSoundBankLoaded(0x8f, 5))
                break;
            v = (float)gFrontendVolumes[0x66];
            if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0x66, this))
                break;
            InitialiseVehicleEventSound(s, this, 5, 0x53, v);
            s.m_Speed = 0.89f;
            s.m_SpeedVariance = 0.03f;
            s.m_RollOffFactor = 2.0f;
            s.m_Flags = 0x80;
            s.RegisterWithPhysicalEntity(m_Entity);
            s.m_Event = 0x66;
            AESoundManager.RequestNewSound(&s);
            break;
        case 0x67:
            InitialiseVehicleEventSound(s, this, 0x13, 0x25, (float)gFrontendVolumes[0x67]);
            s.m_SpeedVariance = 0.05f;
            s.m_RollOffFactor = 2.0f;
            s.m_Event = 0x67;
            AESoundManager.RequestNewSound(&s);
            break;
        case 0x6c:
            v = (float)gFrontendVolumes[0x6c] + gSuspensionBounceVolumeOffset;
            if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0x6c, this))
                break;
            InitialiseVehicleEventSound(s, this, 0x13, 0x1f, v);
            s.m_SpeedVariance = 0.05f;
            s.m_RollOffFactor = 2.0f;
            s.m_Event = 0x6c;
            AESoundManager.RequestNewSound(&s);
            break;
        case 0x6d:
            v = (float)gFrontendVolumes[0x6d] + gSuspensionTriggerVolumeOffset;
            if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0x6d, this))
                break;
            InitialiseVehicleEventSound(s, this, 0x13, 0x2c, v);
            s.m_SpeedVariance = 0.05f;
            s.m_RollOffFactor = 2.0f;
            s.m_Flags = 0x20;
            s.m_PlayTime = 0;
            s.m_Event = 0x6d;
            AESoundManager.RequestNewSound(&s);
            break;
        case 0x6e:
            v = (float)gFrontendVolumes[0x6e] + gSuspensionOnVolumeOffset;
            if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0x6e, this))
                break;
            InitialiseVehicleEventSound(s, this, 0x13, 0x2c, v);
            s.m_SpeedVariance = 0.05f;
            s.m_RollOffFactor = 2.0f;
            s.m_Flags = 0x20;
            s.m_PlayTime = 0;
            s.m_Event = 0x6e;
            AESoundManager.RequestNewSound(&s);
            break;
        case 0x6b:
            v = (float)gFrontendVolumes[0x6b] + gSuspensionHydraulicVolumeOffset;
            if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0x6b, this))
                break;
            InitialiseVehicleEventSound(s, this, 0x13, 0x26, v);
            s.m_SpeedVariance = 0.05f;
            s.m_RollOffFactor = 2.0f;
            s.m_Event = 0x6b;
            AESoundManager.RequestNewSound(&s);
            break;
        case 0x6f:
            v = (float)gFrontendVolumes[0x6f] + gSuspensionOffVolumeOffset;
            if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0x6f, this))
                break;
            InitialiseVehicleEventSound(s, this, 0x13, 0x26, v);
            s.m_SpeedVariance = 0.05f;
            s.m_RollOffFactor = 2.0f;
            s.m_Event = 0x6f;
            AESoundManager.RequestNewSound(&s);
            break;
        case 0x73:
            v = (float)gFrontendVolumes[0x73];
            if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0x73, this) || !AEAudioHardware.IsSoundBankLoaded(0x45, 0x28))
                break;
            InitialiseVehicleEventSound(s, this, 0x28, 4, v);
            s.m_SpeedVariance = 0.05f;
            s.m_RollOffFactor = 2.0f;
            s.m_Flags = 0x80;
            s.RegisterWithPhysicalEntity(m_Entity);
            s.m_Event = 0x73;
            AESoundManager.RequestNewSound(&s);
            break;
        case 0x71:
            v = (float)gFrontendVolumes[0x71];
            if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0x71, this) || AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0x72, this) || !AEAudioHardware.IsSoundBankLoaded(0x8f, 5))
                break;
            InitialiseVehicleEventSound(s, this, 5, 0x46, v);
            s.m_Speed = 0.56f;
            s.m_SpeedVariance = 0.05f;
            s.m_RollOffFactor = 2.0f;
            s.m_Flags = 0x80;
            s.RegisterWithPhysicalEntity(m_Entity);
            s.m_Event = 0x71;
            AESoundManager.RequestNewSound(&s);
            break;
        case 0x72:
            v = (float)gFrontendVolumes[0x72];
            if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0x71, this) || AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0x72, this) || !AEAudioHardware.IsSoundBankLoaded(0x8f, 5))
                break;
            InitialiseVehicleEventSound(s, this, 5, 0x46, v);
            s.m_Speed = 0.5f;
            s.m_SpeedVariance = 0.05f;
            s.m_RollOffFactor = 2.0f;
            s.m_Flags = 0x80;
            s.RegisterWithPhysicalEntity(m_Entity);
            s.m_Event = 0x72;
            AESoundManager.RequestNewSound(&s);
            break;
    }
}

// 0x503200
void CAEVehicleAudioEntity::Initialise(CVehicle* vehicle) {
    m_CrzCount = 0.0f;
    m_DummySlot = -1;
    m_DoCountStalls = 0;
    m_RainDropCounter = 0;
    m_StalledCount = 0;
    m_ACPlayPositionThisFrame = -1;
    m_ACPlayPositionLastFrame = -1;
    m_TimeLastServiced = 0;
    m_Entity = vehicle;
    m_IsPlayerDriver = 0;
    m_IsPlayerPassenger = 0;
    m_IsPlayerDriverAboutToExit = 0;
    m_IsWreckedVehicle = 0;
    m_State = VEHICLE_ENGINE_OFF;
    m_AuGear = 0;
    m_SwapStalledTime = 0;
    m_TimeSplashLastTriggered = 0;
    m_TimeBeforeAllowAccelerate = 0;
    m_TimeBeforeAllowCruise = 0;
    m_NitroOnLastFrame = 0;
    m_IsSilentStalled = 0;
    m_IsHelicopterDisabled = 0;
    m_ACPlayPositionWhenStopped = 0;
    m_ACPlayPercentWhenStopped = 0;
    m_FramesAgoACLooped = 0;
    for (short i = 0; i < 12; i++) {
        m_EngineSounds[i].EngineSoundType = i;
        m_EngineSounds[i].Sound = 0;
    }
    m_HornVolume = -100.0f;
    m_SurfaceSoundType = -1;
    m_CurrentDummyEngineVolume = -100.0f;
    m_RoadNoiseSoundType = -1;
    m_CurrentDummyEngineFrequency = -1.0f;
    m_CurrentRotorFrequency = -1.0f;
    m_FlatTireSoundType = -1;
    m_CurrentNitroRatio = -1.0f;
    m_ReverseGearSoundType = -1;
    m_MovingPartSmoothedSpeed = 0.0f;
    m_SurfaceSound = 0;
    m_RoadNoiseSound = 0;
    m_FadeIn = 1.0f;
    m_FlatTireSound = 0;
    m_ReverseGearSound = 0;
    m_HornSound = 0;
    m_SirenSound = 0;
    m_FadeOut = 0.0f;
    m_FastSirenSound = 0;
    int model = (short)vehicle->m_modelIndex;
    memcpy(&m_AuSettings, &gVehicleAudioSettings[model - 400], sizeof(m_AuSettings));
    m_HasSiren = vehicle->UsesSiren();
    switch (m_AuSettings.RadioType) {
        case 2:
            m_AuSettings.RadioStation = 0xd;
            break;
    }
    m_EventVolume = (float)(int)gFrontendVolumes[0x4d];
    switch ((short)vehicle->m_modelIndex) {
        case 0x1c0:
        case 0x1c9:
        case 0x1ce:
        case 0x1e5:
        case 0x212:
        case 0x21b:
        case 0x23b:
        case 0x23c:
        case 0x23e:
        case 0x247:
            m_IsSingleGear = 1;
            break;
        default:
            m_IsSingleGear = 0;
    }
    switch (m_AuSettings.VehicleAudioType) {
        case VEHICLE_AUDIO_CAR:
            m_EventVolume = m_EventVolume - gVehVolDrop;
            m_DummyEngineBank = m_AuSettings.DummyBank;
            m_PlayerEngineBank = m_AuSettings.PlayerBank;
            if (!m_IsInitialised && m_DummyEngineBank != -1 && m_DummyEngineBank != 0x81)
                m_DummySlot = RequestBankSlot(m_DummyEngineBank);
            break;
        case VEHICLE_AUDIO_BIKE:
            m_PlayerEngineBank = m_AuSettings.PlayerBank;
            m_EventVolume = m_EventVolume - gVehVolDrop;
            m_DummyEngineBank = m_AuSettings.DummyBank;
            if (!m_IsInitialised && m_DummyEngineBank != -1)
                m_DummySlot = RequestBankSlot(m_DummyEngineBank);
            break;
        case VEHICLE_AUDIO_BICYCLE:
            m_PlayerEngineBank = m_AuSettings.PlayerBank;
            m_DummyEngineBank = m_AuSettings.DummyBank;
            if (!m_IsInitialised && m_DummyEngineBank != -1)
                m_DummySlot = RequestBankSlot(m_DummyEngineBank);
            break;
        case VEHICLE_AUDIO_BOAT:
            m_DummyEngineBank = m_AuSettings.DummyBank;
            m_PlayerEngineBank = m_AuSettings.PlayerBank;
            if (!m_IsInitialised && m_DummyEngineBank != -1 && m_DummyEngineBank != 0x81)
                m_DummySlot = RequestBankSlot(m_DummyEngineBank);
            break;
        case VEHICLE_AUDIO_PLANE:
            m_DummyEngineBank = m_AuSettings.DummyBank;
            m_PlayerEngineBank = m_AuSettings.PlayerBank;
            if (m_DummyEngineBank != -1 && !m_IsInitialised)
                m_DummySlot = RequestBankSlot(m_DummyEngineBank);
            break;
        case VEHICLE_AUDIO_HELICOPTER:
            m_DummyEngineBank = m_AuSettings.DummyBank;
            m_PlayerEngineBank = m_AuSettings.PlayerBank;
            m_IsInitialised = 1;
            return;
        case VEHICLE_AUDIO_SEAPLANE:
            m_DummyEngineBank = m_AuSettings.DummyBank;
            m_PlayerEngineBank = m_AuSettings.PlayerBank;
            m_IsInitialised = 1;
            return;
        case VEHICLE_AUDIO_TRAIN:
            m_DummyEngineBank = m_AuSettings.DummyBank;
            m_PlayerEngineBank = m_AuSettings.PlayerBank;
            if (!m_IsInitialised && m_DummyEngineBank != -1 && m_DummyEngineBank != 0x81)
                m_DummySlot = RequestBankSlot(m_DummyEngineBank);
            break;
        case VEHICLE_AUDIO_SPECIAL:
            m_PlayerEngineBank = m_AuSettings.PlayerBank;
            m_EventVolume = m_EventVolume - gVehVolDrop;
            m_DummyEngineBank = m_AuSettings.DummyBank;
            if (!m_IsInitialised && m_DummyEngineBank != -1)
                m_DummySlot = RequestBankSlot(m_DummyEngineBank);
            break;
        default:
            return;
    }
    m_IsInitialised = 1;
}

// Per-frame vehicle playback; parameters use the shared 0x4c record.
static inline CVector* GetVehicleAudioPosition(CEntity* v) {
    return v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement;
}

// the engine twin loop (bank 0x13, sfx and sfx + 1) restarted when sfx changes, else updated
__declspec(noinline) // called, not inlined, by the original (its CAESound local would add EH frames)
// 0x504060
void CAEVehicleAudioEntity::PlaySkidSound(short sfx, float speed, float vol) {
    CAESound unused;
    vol = m_EventVolume + vol;
    if (m_SurfaceSoundType == sfx) {
        if (m_SurfaceSoundType == -1)
            return;
        CVector* p = GetVehicleAudioPosition(m_Entity);
        m_twinLoop.UpdateTwinLoopSound(*p, vol, speed);
        return;
    } else {
        // Keep the native halfword load distinct from the comparison.
        short active = m_twinLoop.m_IsInUse;
        if (active)
            m_twinLoop.StopSoundAndForget();
        m_SurfaceSoundType = sfx;
        if (sfx != -1) {
            m_twinLoop.Initialise(0x13, sfx, sfx + 1, this, 200, 1000, -1, -1);
            CVector* p = GetVehicleAudioPosition(m_Entity);
            m_twinLoop.PlayTwinLoopSound(*p, vol, speed, gSkidSoundRollOff, 1.0f, 0);
        }
    }
}

// a looped bank 0x13 sound kept in slot/sound (+0x15c/+0x160, +0x164/+0x168): restarted on a new sfx
__forceinline void UpdateVehicleLoopSound(CAEVehicleAudioEntity* self, short& soundType, CAESound*& cur, short sfx,
    float speed,
                                          float vol, const float& a18) {
    CAESound s;
    vol = self->m_EventVolume + vol;
    if (soundType == sfx) {
        if (soundType == -1)
            return;
        CAESound* playing = cur;
        if (!playing)
            return;
        playing->m_Speed = speed;
        playing = cur;
        playing->m_Volume = vol;
        return;
    } else {
        if (cur) {
            cur->SetFlags(4, 0);
            cur->StopSound();
            cur = 0;
        }
        soundType = sfx;
        if (sfx == -1)
            return;
        {
            CVector* p = GetVehicleAudioPosition(self->m_Entity);
            s.Initialise(0x13, sfx, self, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            s.m_Volume = vol;
            s.m_Speed = speed;
            s.m_RollOffFactor = a18;
            s.m_Flags = 4;
            cur = AESoundManager.RequestNewSound(&s);
        }
    }
}
// 0x5041b0
void CAEVehicleAudioEntity::PlayRoadNoiseSound(short sfx, float speed, float vol) { UpdateVehicleLoopSound(this, m_RoadNoiseSoundType, m_RoadNoiseSound, sfx, speed, vol, gRoadNoiseRollOff); }
// 0x504310
void CAEVehicleAudioEntity::PlayFlatTyreSound(short sfx, float speed, float vol) { UpdateVehicleLoopSound(this, m_FlatTireSoundType, m_FlatTireSound, sfx, speed, vol, gFlatTyreRollOff); }

// Road-contact loop: the surface selects sfx 0x15 / 0x16; camera separation controls pitch.
// 0x504770
void CAEVehicleAudioEntity::ProcessVehicleRoadNoise(tVehicleAudioParams* params) {
    float vol = -100.0f, speed = 1.0f;
    short sfx = -1;
    char on;
    switch (params->BaseVehicleType) {
    case 0: on = (char)((CAutomobile*)params->Vehicle)->m_nNumContactWheels; break;
    case 9: on = (char)((CBike*)params->Vehicle)->m_nNoOfContactWheels; break;
    default: on = 4; break;
    }
    CVehicle* v = params->Vehicle;
    bool always;
    switch (v->m_modelIndex) {
    case 0x1b3:
    case 0x1c2:
    case 0x248:
    case 0x24f:
        always = true;
        break;
    default:
        always = false;
        break;
    }
    if ((always || params->Transmission) && on) {
        float f = fabsf(params->Speed);
        if (f > 0.0f) {
            float volumeRatio = 1.0f < f + f ? 1.0f : f + f;
            CVector* cameraPosition = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
            const CVector& separation = *GetVehicleAudioPosition(m_Entity) - *cameraPosition;
            float range = separation.Magnitude();
            float halfRange = (range / gRoadNoiseSpeedDivisor < 1.0f ? 1.0f : range / gRoadNoiseSpeedDivisor) * 0.5;
            speed = (float)(halfRange + 0.75);
            unsigned char surf = (unsigned char)(char)v->m_nContactSurface;
            float base;
            if (gSurfaceInfos.IsAudioGrass(surf) || gSurfaceInfos.IsAudioLongGrass(params->Vehicle->m_nContactSurface))
                {
                speed = gRoadNoiseGrassSpeedFactor * speed;
                base = gRoadNoiseBaseVolume + gRoadNoiseGrassVolumeOffset;
                sfx = 0x15;
            } else if (gSurfaceInfos.IsAudioGravel(params->Vehicle->m_nContactSurface) ||
                gSurfaceInfos.IsAudioSand(params->Vehicle->m_nContactSurface) ||
                gSurfaceInfos.IsAudioWater(params->Vehicle->m_nContactSurface)) {
                sfx = 0x16;
                speed = gRoadNoiseWetSpeedFactor * speed;
                base = gRoadNoiseWetVolumeOffset + gRoadNoiseBaseVolume;
            } else {
                base = gRoadNoiseBaseVolume;
                sfx = 0x15;
            }
            if (volumeRatio > 8.0e-5f)
                vol = (float)(AudioLog10(volumeRatio) * 20.0 + base);
        }
    }
    PlayRoadNoiseSound(sfx, speed, vol);
}

// a burst tyre (wheel state 1) turning: sfx 4, louder with the speed
// 0x5045c0
void CAEVehicleAudioEntity::ProcessVehicleFlatTyre(tVehicleAudioParams* params) {
    float vol = -100.0f;
    float speed;
    short sfx;
    // Shared success and playback tails retain the original loop layout for matching.
    switch (m_AuSettings.VehicleAudioType) {
    case 9:
        if (params->Vehicle->m_modelIndex != 0x1c9)
            break;
        for (unsigned char w = 0; w < 4; w++)
            if (((CAutomobile*)params->Vehicle)->m_damageManager.GetWheelStatus(w) == 1 &&
                ((CAutomobile*)params->Vehicle)->m_WheelCounts[w] > 0.0f)
                goto flatTyre;
        break;
    case 0:
        for (unsigned char w = 0; w < 4; w++)
            if (((CAutomobile*)params->Vehicle)->m_damageManager.GetWheelStatus(w) == 1 &&
                ((CAutomobile*)params->Vehicle)->m_WheelCounts[w] > 0.0f)
                goto flatTyre;
        break;
    case 1:
    case 2:
        for (unsigned char w = 0; w < 2; w++)
            if (((CBike*)params->Vehicle)->m_wheelStatus[w] == 1 &&
                ((CBike*)params->Vehicle)->m_contactTime[w] > 0.0f)
                goto flatTyre;
        break;
    }
    vol = -100.0f;
    sfx = -1;
    speed = 1.0f;
    goto play;
flatTyre:
    {
        double ratio = fabsf(params->Speed) / (params->Transmission->m_MaxVelocity * (double)0.3f);
        float f = 1.0f < ratio ? 1.0f : ratio;
        speed = f * gFlatTyreSpeedFactor + 1.0f;
        sfx = 4;
        if (f > 0.0f)
            vol = (float)(AudioLog10(f) * 20.0 + gFlatTyreBaseVolume);
    }
play:
    PlayFlatTyreSound(sfx, speed, vol);
}

// the tyre skid sounds: the wheels' skid values (by wheel state and the drive type F / R / 4) summed,
// sfx 6 / 8 / 0x18 by the surface (0 for bikes in mode 2)
// 0x504b90
void CAEVehicleAudioEntity::ProcessVehicleSkidding(tVehicleAudioParams* params) {
    float one = 0.0f;
    float speedOut = 1.0f;
    bool notTank = true;
    int sfx = -1;
    float base = 0.0f;
    float sum = 0.0f;
    float skidType;
    char on;
    int* states;
    float* skids;
    unsigned char n;
    CVehicle* v = params->Vehicle;
    int stateRear;
    if (params->BaseVehicleType != 0) {
        if (params->BaseVehicleType != 9)
            return;
        skidType = ((CBike*)v)->m_GasPedalAudioRevs;
        on = (char)((CBike*)v)->m_nNoOfContactWheels;
        stateRear = ((CBike*)v)->m_wheelState[1];
        states = ((CBike*)v)->m_wheelState;
        n = 2;
        skids = ((CBike*)v)->m_contactTime;
        if (stateRear == 2)
            notTank = false;
    } else {
        skidType = ((CAutomobile*)v)->m_GasPedalAudioRevs;
        on = (char)((CAutomobile*)v)->m_nNumContactWheels;
        states = ((CAutomobile*)v)->m_WheelStates;
        skids = ((CAutomobile*)v)->m_WheelCounts;
        n = 4;
        if (states[1] == 2 || states[3] == 2)
            notTank = false;
    }
    if (!on || gTimeScale == 0.0f || n == 0)
        sum = 0.0f;
    else {
        sum = 0.0f;
        for (unsigned char i = 0; i < n; i++) {
            int st = states[i];
            if (st && 0.0f < skids[i] && (!notTank || (i != 0 && i != 2) || st != 2)) {
                CTransmission* tr = params->Transmission;
                switch (tr->m_nDriveType) {
                    case '4':
                        one = GetVehicleNonDriveWheelSkidValue(params->Vehicle, st, skidType, tr, params->Speed);
                        break;
                    case 'F':
                        if (i == 0 || i == 2)
                            one = GetVehicleNonDriveWheelSkidValue(params->Vehicle, st, skidType, tr, params->Speed);
                        else
                            one = GetVehicleDriveWheelSkidValue(params->Vehicle, st, tr, params->Speed);
                        break;
                    case 'R':
                        if (i == 1 || i == 3)
                            one = GetVehicleNonDriveWheelSkidValue(params->Vehicle, st, skidType, tr, params->Speed);
                        else
                            one = GetVehicleDriveWheelSkidValue(params->Vehicle, st, tr, params->Speed);
                        break;
                }
                sum += one;
            }
        }
        if (sum > 0.0f) {
            if (m_AuSettings.VehicleAudioType == 2) {
                sfx = 0;
                speedOut = gSkidBmxSpeedFactor * sum + gSkidBmxBaseSpeed;
                base = gSkidBmxBaseVolume;
            } else {
                unsigned char surf = params->Vehicle->m_nContactSurface;
                if (gSurfaceInfos.IsAudioGrass(surf) || gSurfaceInfos.IsAudioLongGrass(params->Vehicle->m_nContactSurface)) {
                    sfx = 6;
                    speedOut = gSkidGrassBaseSpeed + sum * gSkidGrassSpeedFactor;
                    base = -12.0f;
                } else if (gSurfaceInfos.IsAudioGravel(params->Vehicle->m_nContactSurface) || gSurfaceInfos.IsAudioSand(params->Vehicle->m_nContactSurface) || gSurfaceInfos.IsAudioWater(params->Vehicle->m_nContactSurface)) {
                    sfx = 8;
                    speedOut = gSkidWetBaseSpeed + sum * gSkidWetSpeedFactor;
                    base = -9.0f;
                } else {
                    sfx = 0x18;
                    speedOut = gSkidRoadBaseSpeed + sum * gSkidRoadSpeedFactor;
                    if (m_AuSettings.VehicleAudioType == 1)
                        speedOut = (float)(speedOut * 1.2000000476837158);
                }
                if (m_AuSettings.VehicleAudioType == 5 || m_AuSettings.VehicleAudioType == 4)
                    base = gSkidAircraftVolumeOffset + base;
            }
        }
    }
    sum /= n;
    float vol;
    if (sum > 1.0e-5f) {
        vol = (float)(AudioLog10(sum) * 20.0);
        vol = gSkidVolumeOffset + base + vol;
        if (vol < -100.0) {
            sfx = -1;
            vol = -100.0f;
        }
    } else {
        sfx = -1;
        vol = -100.0f;
    }
    PlaySkidSound((short)sfx, speedOut, vol);
}

// the sound request at +0x8 with the position passed by value (0x4fbd90 takes a CVector, not x, y, z)

// a random engine-ignition sputter (bank 6, sfx 0xc-0xf, event 0x8e) every 0x93c0fc calls
// 0x504f70
void CAEVehicleAudioEntity::ProcessRainOnVehicle(tVehicleAudioParams* params) {
    if (!AEAudioHardware.IsSoundBankLoaded(0x69, 6))
        return;
    float vol = gRainAudioVolume;
    if (!(-100.0 < vol))
        return;
#ifdef GTA_PORT
    // Port: a rain drop sound every 3 frames, 5.5x more at 165 fps (docs/fps S11). Counts 30 fps frames instead.
    m_RainDropCounter += (short)PortTicks30();
#else
    m_RainDropCounter++;
#endif
    vol = vol + gVehicleRainVolumeOffset;
    if (m_RainDropCounter < gVehicleRainEventInterval)
        return;
    m_RainDropCounter = 0;
    short sfx = (short)RandomTrackIndex(0xc, 0xf);
    m_Sound.Initialise(6, sfx, this, *GetVehicleAudioPosition(m_Entity), vol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
    m_Sound.m_SpeedVariance = 0.1f;
    m_Sound.m_RollOffFactor = 1.0f;
    m_Sound.m_Event = 0x8e;
    AESoundManager.RequestNewSound(&m_Sound);
}

static inline void StopVehicleLoopSound(CAESound*& s) {
    if (s) {
        s->SetFlags(4, 0);
        s->StopSound();
        s = 0;
    }
}
// the engine damage sounds by the health (+0x4c0) and the flag +0x42b bit 6: slot 9 (bank 0x8f) and
// slot 10 (bank 0x8a)
// 0x506a50
void CAEVehicleAudioEntity::ProcessEngineDamage(tVehicleAudioParams* params) {
    bool a, b;
    if (params->Vehicle->m_fHealth < 250.0) {
        a = true;
        b = true;
    } else if (params->Vehicle->m_fHealth < 390.0f) {
        a = true;
        b = true;
    } else if (params->Vehicle->m_fHealth < 460.0) {
        a = true;
        b = false;
    } else if (params->Vehicle->m_fHealth < 650.0f) {
        a = true;
        b = false;
    } else {
        a = false;
        b = false;
    }
    if (((CVehicle*)m_Entity)->m_vehicleFlagBytes[3] & 0x40) {
        a = false;
        b = true;
    }
    if (m_AuSettings.VehicleAudioType)
        b = false;
    float f;
    if (params->Transmission) {
        float quotient = params->Speed / params->Transmission->m_MaxVelocity;
        float absolute = (float)fabs((double)quotient);
        float min = 1.0f < absolute ? 1.0f : absolute;
        f = 0.0 > min ? 0.0f : (1.0f < absolute ? 1.0f : absolute);
    } else
        f = 0.0f;
    // Keep the shared stop/secondary tail in the native branch order for matching.
    if (m_IsWreckedVehicle)
        b = false;
    else if (a) {
        UpdateGenericVehicleSound(9, 5, 0x8f, 0x1c, f * gEngineDamagePrimarySpeedRange + gEngineDamagePrimaryBaseSpeed,
            gEngineDamagePrimaryVolumeRange * f + gEngineDamagePrimaryBaseVolume, gEngineDamagePrimaryRollOff);
        goto secondaryDamage;
    }
    StopVehicleLoopSound(m_EngineSounds[9].Sound);
secondaryDamage:
    if (b && (params->Vehicle->m_vehicleFlagBytes[0] & 0x10)) {
        float vol = gEngineDamageSecondaryVolumeRange * f + gEngineDamageSecondaryBaseVolume;
        float speed = f * gEngineDamageSecondarySpeedRange + gEngineDamageSecondaryBaseSpeed;
        if (((CVehicle*)m_Entity)->m_vehicleFlagBytes[3] & 0x40) {
            vol = vol - gEngineUnderwaterVolumeReduction;
            speed = gEngineUnderwaterSpeedFactor * speed;
        }
        UpdateGenericVehicleSound(10, 0x13, 0x8a, 2, speed, vol, gEngineDamageSecondaryRollOff);
        return;
    }
    StopVehicleLoopSound(m_EngineSounds[10].Sound);
}

// the nitro loops (slots 7 and 8) while the vehicle's nitro is on (+0x38c bit 19, +0x8a4 < 0)
// 0x506cb0
void CAEVehicleAudioEntity::ProcessNitro(tVehicleAudioParams* params) {
    CVehicle* v = params->Vehicle;
    if (!(v->m_nHandlingFlags & 0x80000) || !(((CAutomobile*)v)->m_fTireTemperature < 0.0f) ||
        !(v->m_vehicleFlagBytes[0] & 0x10) || (v->m_vehicleFlagBytes[3] & 0x40)) {
        // Aggregate initialization keeps the native EBX zero across both cancellation calls.
        struct { CAESound* sound; int enabled; char nitroOn; } cleared = {};
        if (m_NitroOnLastFrame != cleared.nitroOn) {
            if (m_EngineSounds[7].Sound != cleared.sound) {
                m_EngineSounds[7].Sound->SetFlags(4, cleared.enabled);
                m_EngineSounds[7].Sound->StopSound();
                m_EngineSounds[7].Sound = cleared.sound;
            }
            if (m_EngineSounds[8].Sound != cleared.sound) {
                m_EngineSounds[8].Sound->SetFlags(4, cleared.enabled);
                m_EngineSounds[8].Sound->StopSound();
                m_EngineSounds[8].Sound = cleared.sound;
            }
        }
        m_NitroOnLastFrame = cleared.nitroOn;
        m_CurrentNitroRatio = -1.0f;
        return;
    }
    if (!m_NitroOnLastFrame)
        AddAudioEvent(0x66, 0.0f);
    float t = (float)(params->ThisAccel / 255.0);
    if (m_CurrentNitroRatio < 0.0f)
        m_CurrentNitroRatio = t;
    double n;
#ifdef GTA_PORT
    // Port: the nitro ratio stepped 0.075 / 0.085 per frame, 5.5x faster at 165 fps (docs/fps S17). Steps scaled to a
    // 30 fps frame (PortK() is exactly 1 at 30 fps or slower).
    if (m_CurrentNitroRatio <= t) {
        n = m_CurrentNitroRatio + gNitroRatioRiseStep * PortK();
        if (n > t)
            n = t;
    } else {
        n = m_CurrentNitroRatio - gNitroRatioFallStep * PortK();
        if (n < t)
            n = t;
#else
    if (m_CurrentNitroRatio <= t) {
        n = m_CurrentNitroRatio + gNitroRatioRiseStep;
        if (n > t)
            n = t;
    } else {
        n = m_CurrentNitroRatio - gNitroRatioFallStep;
        if (n < t)
            n = t;
#endif
    }
    float ratio = (float)n;
    m_CurrentNitroRatio = ratio;
    float v2 = gNitroSecondarySpeedRange * ratio + gNitroSecondaryBaseSpeed;
    float s2 = gNitroSecondaryVolumeRange * ratio + gNitroSecondaryBaseVolume;
    UpdateGenericVehicleSound(7, 5, 0x8f, 10, ratio * gNitroPrimarySpeedRange + gNitroPrimaryBaseSpeed,
        gNitroPrimaryVolumeRange * ratio + gNitroPrimaryBaseVolume, 3.0f);
    UpdateGenericVehicleSound(8, 0x13, 0x8a, 0x1a, v2, s2, 3.0f);
    m_NitroOnLastFrame = 1;
}

static inline float GetAbsoluteAudioValue(float x) {
    float f = fabsf(x);
    float c = f;
    c = 1.0f < f ? 1.0f : f;
    if (c < 0.0)
        return 0.0f;
    float g = f;
    if (1.0f < f) g = 1.0f;
    return g;
}

// the hydraulics / tow-truck arm sound (slot 11) of six models, from the arm movement (+0x86c - +0x86e)
// 0x506eb0
void CAEVehicleAudioEntity::ProcessMovingParts(tVehicleAudioParams* params) {
    CVehicle* v = params->Vehicle;
    short m = v->m_modelIndex;
    if (m != 0x1bb && m != 0x1e6 && m != 0x196 && m != 0x20c && m != 0x250 && m != 0x212)
        return;
    float d = (float)((int)((CAutomobile*)v)->m_wMiscComponentAngle - (int)((CAutomobile*)v)->m_wMiscComponentAnglePrev) / gMovingPartAngleDivisor;
#ifdef GTA_PORT
    // Port: d is the arm movement of one frame used as a speed, 5.5x smaller at 165 fps (docs/fps S16). Scaled to a
    // 30 fps frame (PortK() is exactly 1 at 30 fps or slower, then d is unchanged).
    if (PortK() != 1.0f)
        d /= PortK();
#endif
    float a = fabsf(d);
    // Keep the first min separate and mutate its input to preserve native float staging.
    float minimum = 1.0f < a ? 1.0f : a;
    if (0.0 > minimum)
        a = 0.0f;
    else
        a = 1.0f < a ? 1.0f : a;
#ifdef GTA_PORT
    {
        // Port: the smoothed speed stepped 0.2 per frame (docs/fps S16). Steps scaled to a 30 fps frame.
        float rise = gMovingPartSpeedRiseStep * PortK();
        float fall = gMovingPartSpeedFallStep * PortK();
        if (a > m_MovingPartSmoothedSpeed)
            m_MovingPartSmoothedSpeed = m_MovingPartSmoothedSpeed + rise > a ? a : m_MovingPartSmoothedSpeed + rise;
        else
            m_MovingPartSmoothedSpeed = m_MovingPartSmoothedSpeed - fall < a ? a : m_MovingPartSmoothedSpeed - fall;
    }
#else
    if (a > m_MovingPartSmoothedSpeed)
        m_MovingPartSmoothedSpeed = m_MovingPartSmoothedSpeed + gMovingPartSpeedRiseStep > a ? a : m_MovingPartSmoothedSpeed + gMovingPartSpeedRiseStep;
    else
        m_MovingPartSmoothedSpeed = m_MovingPartSmoothedSpeed - gMovingPartSpeedFallStep < a ? a : m_MovingPartSmoothedSpeed - gMovingPartSpeedFallStep;
#endif
    short slot, bank, sfx;
    float vol, speed;
    switch (params->Vehicle->m_modelIndex) {
        case 0x1bb:
            slot = 0x13;
            bank = 0x8a;
            sfx = 0xf;
            if (d > 0.0f) {
                speed = gPackerMovingPartPositiveSpeed;
                vol = AudioLog10(m_MovingPartSmoothedSpeed) * 20.0 + gPackerMovingPartPositiveVolume;
            } else {
                speed = gPackerMovingPartNegativeSpeed;
                vol = AudioLog10(m_MovingPartSmoothedSpeed) * 20.0 + gPackerMovingPartNegativeVolume;
            }
            break;
        case 0x1e6:
            slot = 0x13;
            bank = 0x8a;
            sfx = 0xf;
            if (d > 0.0f) {
                speed = gDozerMovingPartPositiveSpeed;
                vol = AudioLog10(m_MovingPartSmoothedSpeed) * 20.0 + gDozerMovingPartPositiveVolume;
            } else {
                speed = gDozerMovingPartNegativeSpeed;
                vol = AudioLog10(m_MovingPartSmoothedSpeed) * 20.0 + gDozerMovingPartNegativeVolume;
            }
            break;
        case 0x196:
            slot = 0x13;
            bank = 0x8a;
            sfx = 0xf;
            if (d > 0.0f) {
                speed = gDumperMovingPartPositiveSpeed;
                vol = AudioLog10(m_MovingPartSmoothedSpeed) * 20.0 + gDumperMovingPartPositiveVolume;
            } else {
                speed = gDumperMovingPartNegativeSpeed;
                vol = AudioLog10(m_MovingPartSmoothedSpeed) * 20.0 + gDumperMovingPartNegativeVolume;
            }
            break;
        case 0x250:
            slot = 0x13;
            bank = 0x8a;
            sfx = 0xf;
            if (d > 0.0f) {
                speed = gAndromadaMovingPartPositiveSpeed;
                vol = AudioLog10(m_MovingPartSmoothedSpeed) * 20.0 + gAndromadaMovingPartPositiveVolume;
            } else {
                speed = gAndromadaMovingPartNegativeSpeed;
                vol = AudioLog10(m_MovingPartSmoothedSpeed) * 20.0 + gAndromadaMovingPartNegativeVolume;
            }
            break;
        case 0x212:
            slot = m_DummySlot;
            bank = 0x39;
            sfx = 2;
            if (d > 0.0f) {
                speed = gForkliftMovingPartPositiveSpeed;
                vol = AudioLog10(m_MovingPartSmoothedSpeed) * 20.0 + gForkliftMovingPartPositiveVolume;
            } else {
                speed = gForkliftMovingPartNegativeSpeed;
                vol = AudioLog10(m_MovingPartSmoothedSpeed) * 20.0 + gForkliftMovingPartNegativeVolume;
            }
            break;
        default:
            return; // 0x20c too (sic: let through by the first test, no case)
    }
    if (vol > -100.0)
        UpdateGenericVehicleSound(0xb, slot, bank, sfx, speed, vol, 1.5f);
    else
        StopVehicleLoopSound(m_EngineSounds[11].Sound);
}

// the engine twin loop of bank 0x28 slot +0xde (when loaded), as 0x504060
__declspec(noinline) // called, not inlined, by the original (its CAESound local would add EH frames)
// 0x5062c0
void CAEVehicleAudioEntity::PlayTrainBrakeSound(int sfx, float speed, float vol) {
    CAESound unused;
    if (m_PlayerEngineBank == -1 || !AEAudioHardware.IsSoundBankLoaded(m_PlayerEngineBank, 0x28))
        return;
    vol = m_EventVolume + vol;
    if (m_SurfaceSoundType == (short)sfx) {
        if (m_SurfaceSoundType == -1)
            return;
        CVector* p = GetVehicleAudioPosition(m_Entity);
        m_twinLoop.UpdateTwinLoopSound(*p, vol, speed);
        return;
    } else {
        short active = m_twinLoop.m_IsInUse;
        if (active)
            m_twinLoop.StopSoundAndForget();
        m_SurfaceSoundType = (short)sfx;
        if ((short)sfx != -1) {
            m_twinLoop.Initialise(0x28, sfx, sfx + 1, this, 200, 1000, -1, -1);
            CVector* p;
            if (m_Entity->m_matrix)
                p = &m_Entity->m_matrix->pos;
            else
                p = (CVector*)&m_Entity->m_placement;
            m_twinLoop.PlayTwinLoopSound(*p, vol, speed, gTrainBrakeTwinLoopRollOff, 1.0f, 0);
        }
    }
}

// Preserve repeated min/max expressions: storing the ratio first changes x87 comparisons.
#define CLAMP_DUMMY_ENGINE_RATIO(value) \
    (((value) < 1.0 ? (value) : 1.0) < 0.0 ? 0.0 : ((value) < 1.0 ? (value) : 1.0))

// the gas-off engine loop's volume / speed (0x500d00) for the gas pedal a and the fade b
// 0x500be0
float CAEVehicleAudioEntity::GetVolumeForDummyIdle(float a, float b) {
    if (m_Entity->m_modelIndex == 0x1c9) {
        b = (float)(gDummyIdleMinVolume - 30.0);
        return b;
    }
    a = CLAMP_DUMMY_ENGINE_RATIO(a / gDummyIdleToRevGasThreshold);
    a = a * gDummyIdleVolumeRange + gDummyIdleMinVolume;
    float fade = b;
    // Keep the result in the original parameter slot for matching.
    float& result = b;
    if (m_State == VEHICLE_ENGINE_DUMMY_CRUISE) {
        fade = GetPiecewiseLinear(fade, 5, gDummyIdleVolumeCurve);
        fade = AudioLog10(fade) * 20.0;
    } else if ((double)0.99f < fade)
        fade = 0.0f;
    else
        fade = AudioLog10(fade) * 10.0;
    if (((CVehicle*)m_Entity)->m_vehicleFlagBytes[3] & 0x40)
        a -= gEngineUnderwaterVolumeReduction;
    if (((CVehicle*)m_Entity)->m_pVehicleBeingTowed)
        a = gEngineTowedVolumeOffset + a;
    result = fade + a + m_AuSettings.EngineVolumeOffset;
    return result;
}

// 0x500d00
float CAEVehicleAudioEntity::GetFrequencyForDummyIdle(float a, float b) {
    if (m_Entity->m_modelIndex == 0x1c9)
        return 1.0f;
    a = CLAMP_DUMMY_ENGINE_RATIO(a / gDummyIdleToRevGasThreshold);
    a = a * gDummyIdleFrequencyRange + gDummyIdleMinFrequency;
    float fade = b;
    if (m_State == VEHICLE_ENGINE_DUMMY_CRUISE)
        fade = GetPiecewiseLinear(fade, 5, gDummyIdleFrequencyCurve);
    else
        fade = 1.0f;
    if (((CVehicle*)m_Entity)->m_vehicleFlagBytes[3] & 0x40)
        a = gEngineUnderwaterSpeedFactor * a;
    return a * fade;
}

// the gas-on engine loop's volume / speed (0x500ed0)
// 0x500dc0
float CAEVehicleAudioEntity::GetVolumeForDummyRev(float a, float b) {
    a = CLAMP_DUMMY_ENGINE_RATIO((a - gDummyRevToIdleGasThreshold) / (1.0f - gDummyRevToIdleGasThreshold));
    a = a * gDummyRevVolumeRange + gDummyRevMinVolume;
    float fade = b;
    // Keep the result in the original parameter slot for matching.
    float& result = b;
    if (m_State == VEHICLE_ENGINE_DUMMY_CRUISE) {
        if (0.99 < fade)
            fade = 0.0f;
        else {
            fade = GetPiecewiseLinear(fade, 5, gDummyRevVolumeCurve);
            fade = AudioLog10(fade) * 20.0;
        }
    } else {
        fade = 1.0f - fade;
        fade = AudioLog10(fade) * 10.0;
    }
    if (((CVehicle*)m_Entity)->m_vehicleFlagBytes[3] & 0x40)
        a -= gEngineUnderwaterVolumeReduction;
    if (((CVehicle*)m_Entity)->m_pVehicleBeingTowed)
        a = gEngineTowedVolumeOffset + a;
    result = fade + a + m_AuSettings.EngineVolumeOffset;
    return result;
}

// 0x500ed0
float CAEVehicleAudioEntity::GetFrequencyForDummyRev(float a, float b) {
    a = CLAMP_DUMMY_ENGINE_RATIO((a - gDummyRevToIdleGasThreshold) / (1.0f - gDummyRevToIdleGasThreshold));
    float v = a * gDummyRevFrequencyRange + gDummyRevMinFrequency;
    float frequencyScale;
    if (m_State == VEHICLE_ENGINE_DUMMY_CRUISE) {
        if (0.99 < b)
            frequencyScale = 1.0f;
        else
            frequencyScale = GetPiecewiseLinear(b, 5, gDummyRevFrequencyCurve);
    } else
        frequencyScale = 1.0f;
    if (((CVehicle*)m_Entity)->m_vehicleFlagBytes[3] & 0x40)
        v = gEngineUnderwaterSpeedFactor * v;
    return frequencyScale * v;
}

#undef CLAMP_DUMMY_ENGINE_RATIO

// stops engine sound slot a (0..11); for slot 4 keeps where it was (+0x14e: % of the length)
// 0x500fa0
void CAEVehicleAudioEntity::CancelVehicleEngineSound(unsigned short a) {
    CAESound*& s = m_EngineSounds[(short)a].Sound;
    short len = -1;
    if (s)
        len = s->m_Length;
    if (a > 0xb)
        return;
    StopVehicleLoopSound(s);
    if (a != 4)
        return;
    m_ACPlayPositionWhenStopped = m_ACPlayPositionThisFrame;
    m_TimeACStopped = gTimeMs;
    m_ACPlayPositionThisFrame = -1;
    m_ACPlayPositionLastFrame = -1;
    if (len > 0) {
        float r = (float)m_ACPlayPositionWhenStopped / (float)len;
        float min = r < 1.0f ? r : 1.0f;
        if (0.0 > min)
            r = 0.0f;
        else
            r = r < 1.0f ? r : 1.0f;
        m_ACPlayPercentWhenStopped = (short)(int)(r * 100.0);
        return;
    }
    m_ACPlayPercentWhenStopped = 0;
}

// 0x5010c0
void CAEVehicleAudioEntity::UpdateVehicleEngineSound(short slot, float speed, float vol) {
    vol = m_EventVolume + vol;
    CAESound* s = m_EngineSounds[slot].Sound;
    if (s) {
        s->m_Speed = speed;
        s->m_Volume = vol;
    }
}

// engine loop slot 1 (sfx 0) / 2 (sfx 1) of the vehicle's bank slot +0xe0: started, else updated
// 0x503b00
void CAEVehicleAudioEntity::StartVehicleEngineSound(short slot, float speed, float vol) {
    CAESound snd;
    int s = slot;
    CAESound* cur = m_EngineSounds[s].Sound;
    if (cur) {
        float updateVol = m_EventVolume + vol;
        cur->m_Speed = speed;
        cur->m_Volume = updateVol;
        return;
    }
    vol = m_EventVolume + vol;
    short sfx;
    float a18;
    switch (s) {
    case 1: sfx = 0; a18 = gEngineIdleRollOff; break;
    case 2: sfx = 1; a18 = gEngineRevRollOff; break;
    default: return;
    }
    CVector* p = GetVehicleAudioPosition(m_Entity);
    snd.Initialise(m_DummySlot, sfx, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
    snd.m_Volume = vol;
    snd.m_Flags = 4;
    snd.m_Speed = speed;
    snd.m_RollOffFactor = a18;
    m_EngineSounds[s].Sound = AESoundManager.RequestNewSound(&snd);
}

// 0x501c80
void CAEVehicleAudioEntity::GetHornState(char* out, tVehicleAudioParams* params) {
    if (m_IsWreckedVehicle) {
        *out = 0;
        return;
    }
    CVehicle* v = params->Vehicle;
    unsigned short h = v->m_nAlarmState;
    if ((h == 0 || h == 0xffff || (v->m_typeStatus & 0xf8) == 0x28) && v->m_hornTimer) {
        if (v->m_typeStatus & 0xf8) {
            // Matching: the clamp uses an unsigned dword despite the legacy signed timer field.
            if (0x2c < (unsigned&)v->m_hornTimer)
                v->m_hornTimer = 0x2c;
            if (params->Vehicle->m_hornTimer == 0x2c)
                params->Vehicle->m_nHornPattern = (char)RandomTrackIndex(0, 7);
            if (!gVehicleHornPatterns[(unsigned char)params->Vehicle->m_nHornPattern][0x2c - params->Vehicle->m_hornTimer]) {
                *out = 0;
                return;
            }
        }
        *out = 1;
        return;
    }
    *out = 0;
}

// the horn (+0x178), siren (+0x17c, +0x180 for the second tone) loops on and off
// 0x505640
void CAEVehicleAudioEntity::PlayHornOrSiren(char horn, char siren, char siren2, tVehicleAudioParams* params) {
    float hornVolume = (float)gFrontendVolumes[0x5f];
    float trainHornVolume = (float)gFrontendVolumes[0x60];
    float sirenVolume = (float)gFrontendVolumes[0x61];
    char hornSfx = m_AuSettings.HornType;
    CVector* hornPosition;
    if (!hornSfx) {
        if (horn && !m_IsHornOn) {
            if (m_HornSound) {
                m_HornSound->StopSoundAndForget();
                m_HornSound = 0;
            }
            m_HornVolume = trainHornVolume;
            if (!AEAudioHardware.IsSoundBankLoaded(0x4a, 0x11) && !AEAudioHardware.IsSoundBankLoaded(0x8a, 0x13))
                return;
            hornPosition = GetVehicleAudioPosition(m_Entity);
            m_Sound.Initialise(0x11, (unsigned short)(short)m_AuSettings.HornType, this, *hornPosition, m_HornVolume,
                               1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            m_Sound.m_Speed = 1.0f;
            goto hornCreated; // The two horn creation paths share their property/request tail.
        } else {
            float volume = -100.0 < m_HornVolume - gHornVolumeReduction ? m_HornVolume - gHornVolumeReduction : -100.0;
            m_HornVolume = volume;
            if (m_HornSound) {
                if (volume > -100.0) {
                    m_HornSound->m_Volume = volume;
                } else {
                    m_HornSound->StopSoundAndForget();
                    m_HornSound = 0;
                }
            }
        }
    } else if (horn) {
        if (!m_IsHornOn) {
            // Preserve the two signed native tests instead of a merged unsigned range.
            if (hornSfx <= 0 || m_AuSettings.HornType > 9)
                return;
            m_HornVolume = m_AuSettings.EngineVolumeOffset + hornVolume;
            if (!AEAudioHardware.IsSoundBankLoaded(0x4a, 0x11) && !AEAudioHardware.IsSoundBankLoaded(0x8a, 0x13))
                return;
            if (m_HornSound)
                return;
            hornPosition = GetVehicleAudioPosition(m_Entity);
            m_Sound.Initialise(0x11, (unsigned short)(short)m_AuSettings.HornType, this, *hornPosition, m_HornVolume,
                               1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            m_Sound.m_Speed = m_AuSettings.HornPitch;
        hornCreated:
            m_Sound.m_Flags = 4;
            m_Sound.m_RollOffFactor = 2.5f;
            m_Sound.m_Doppler = gHornDopplerFactor;
            m_HornSound = AESoundManager.RequestNewSound(&m_Sound);
        }
    } else if (m_IsHornOn && m_HornSound) {
        m_HornSound->StopSoundAndForget();
        m_HornSound = 0;
    }
    bool on1 = siren && !siren2;
    bool was1 = m_IsSirenOn && !m_IsFastSirenOn;
    if (on1) {
        if (!was1) {
            if (!AEAudioHardware.IsSoundBankLoaded(0x4a, 0x11) || m_SirenSound)
                return;
            if (params->Vehicle->m_modelIndex == 0x1a7) {
                if (!AEAudioHardware.IsSoundBankLoaded(0x4f, 0x28))
                    return;
                CVector* p = GetVehicleAudioPosition(m_Entity);
                m_Sound.Initialise(0x28, 3, this, *p, sirenVolume, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            } else {
                CVector* p = GetVehicleAudioPosition(m_Entity);
                m_Sound.Initialise(0x11, 10, this, *p, sirenVolume, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            }
            m_Sound.m_Speed = 1.0f;
            m_Sound.m_RollOffFactor = 3.0f;
            m_Sound.m_Flags = 4;
            m_Sound.m_Doppler = gSirenDopplerFactor;
            m_SirenSound = AESoundManager.RequestNewSound(&m_Sound);
        }
    } else if (was1 && m_SirenSound) {
        m_SirenSound->StopSoundAndForget();
        m_SirenSound = 0;
    }
    if (siren2) {
        if (!m_IsFastSirenOn && AEAudioHardware.IsSoundBankLoaded(0x4a, 0x11) && !m_FastSirenSound) {
            CVector* p = GetVehicleAudioPosition(m_Entity);
            m_Sound.Initialise(0x11, 0xb, this, *p, sirenVolume, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            m_Sound.m_Speed = 1.0f;
            m_Sound.m_RollOffFactor = 3.0f;
            m_Sound.m_Flags = 4;
            m_Sound.m_Doppler = gSirenDopplerFactor;
            m_FastSirenSound = AESoundManager.RequestNewSound(&m_Sound);
        }
    } else if (m_IsFastSirenOn && m_FastSirenSound) {
        m_FastSirenSound->StopSoundAndForget();
        m_FastSirenSound = 0;
    }
}

// a driven wheel's skid amount by its state (1 by the skid value, 2 by the speed, 3 spinning)
// 0x501900
float CAEVehicleAudioEntity::GetVehicleNonDriveWheelSkidValue(CVehicle* v, int wheelState, float skid, CTransmission* transmission, float speed) {
    float r = 0.0f;
    if (!gVehicleAudioPackedSettings.Parts.Flag2)
        return r;
    switch (wheelState) {
        case 1:
            // the 0.4 / 0.6 constants are float literals widened to double in the original
            if ((double)0.4f < skid) {
                speed = (float)((skid - (double)0.4f) / (double)0.6f);
                r = (float)(speed * 0.75);
            }
            r = gWheelSpinSkidFactor * r;
            break;
        case 2: {
            speed = (float)fabs((double)speed);
            if (1.0 < speed)
                r = 1.0f;
            else
                r = speed;
            speed = (float)(r * 0.75);
            r = speed * gWheelSkiddingFactor;
            break;
        }
        case 3: {
            speed = fabsf(speed);
            if (speed > 0.04f)
                r = (float)(1.0 < speed * 5.0 ? 1.0 : speed * 5.0);
            r = gWheelLockedSkidFactor * r;
            break;
        }
    }
    return r;
}

// a free wheel's skid amount by its state (2 by the speed, bikes x 0.2; 3 spinning)
// 0x501a40
float CAEVehicleAudioEntity::GetVehicleDriveWheelSkidValue(CVehicle* v, int wheelState, CTransmission* transmission, float speed) {
    float r = 0.0f;
    if (!gVehicleAudioPackedSettings.Parts.Flag3)
        return r;
    switch (wheelState) {
        case 2: {
            speed = (float)fabs((double)speed);
            if (1.0 < speed)
                r = 1.0f;
            else
                r = speed;
            speed = (float)(r * 0.75);
            r = speed * gWheelSkiddingFactor;
            if (m_AuSettings.VehicleAudioType == 2)
                r = (float)(r * (double)0.2f);
            break;
        }
        case 3: {
            speed = fabsf(speed);
            float lim = 0.04f;
            if (speed > lim)
                r = (float)(1.0 < speed * 5.0 ? 1.0 : speed * 5.0);
            r = gWheelLockedSkidFactor * r;
            break;
        }
    }
    return r;
}

// a general looped sound kept in engine slot idx (+0xe8 + idx * 8): started when the bank is loaded, else updated
// 0x506960
void CAEVehicleAudioEntity::UpdateGenericVehicleSound(short idx, short bankSlot, short bank, short sfx, float speed, float vol,
                                                      float a6) {
    CAESound*& cur = m_EngineSounds[idx].Sound;
    vol = m_EventVolume + vol;
    if (!cur) {
        if (AEAudioHardware.IsSoundBankLoaded(bank, bankSlot)) {
            CVector* p = GetVehicleAudioPosition(m_Entity);
            m_Sound.Initialise(bankSlot, sfx, this, *p, vol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            m_Sound.m_RollOffFactor = a6;
            m_Sound.m_Flags = 4;
            m_Sound.m_Volume = vol;
            m_Sound.m_Speed = speed;
            cur = AESoundManager.RequestNewSound(&m_Sound);
        }
    } else {
        cur->m_Volume = vol;
        cur->m_Speed = speed;
    }
}

// a looped bank 0x13 sound in slot/sound +0x16c/+0x170, as UpdateVehicleLoopSound without the +0x18 value
// (noinline: the original calls it; its CAESound local would otherwise be inlined with EH frames)
__declspec(noinline)
// 0x504470
void CAEVehicleAudioEntity::PlayReverseSound(short sfx, float speed, float vol) {
    CAESound s;
    vol = m_EventVolume + vol;
    if (m_ReverseGearSoundType == sfx) {
        if (m_ReverseGearSoundType == -1)
            return;
        CAESound* cur = m_ReverseGearSound;
        if (!cur)
            return;
        cur->m_Speed = speed;
        cur = m_ReverseGearSound;
        cur->m_Volume = vol;
        return;
    } else {
        if (m_ReverseGearSound) {
            m_ReverseGearSound->SetFlags(4, 0);
            m_ReverseGearSound->StopSound();
            m_ReverseGearSound = 0;
        }
        m_ReverseGearSoundType = sfx;
        if (sfx == -1)
            return;
        CVector* p = GetVehicleAudioPosition(m_Entity);
        s.Initialise(0x13, sfx, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        s.m_Volume = vol;
        s.m_Speed = speed;
        s.m_Flags = 4;
        m_ReverseGearSound = AESoundManager.RequestNewSound(&s);
    }
}

// Reverse-gear sound: choose sfx 0x13 / 0x14 by the gas pedal's sign.
// 0x504a80
void CAEVehicleAudioEntity::ProcessReverseGear(tVehicleAudioParams* params) {
    float vol = -100.0f, speed = 1.0f;
    short sfx = -1;
    CVehicle* v = params->Vehicle;
    if (v->m_vehicleFlagBytes[0] & 0x10) {
        if (v->m_gasPedal < 0.0f || !(char&)v->m_currentGear) {
            float f;
            if ((unsigned char)(char)((CAutomobile*)v)->m_NumDriveWheelsOnGround > 0)
                f = params->Speed / params->Transmission->m_MaxReverseVelocity;
            else {
                if ((unsigned char)(char)((CAutomobile*)v)->m_NumDriveWheelsOnGroundLastFrame > 0)
                    ((CAutomobile*)v)->m_GasPedalAudioRevs = (float)(((CAutomobile*)v)->m_GasPedalAudioRevs * (double)0.4f);
                f = ((CAutomobile*)v)->m_GasPedalAudioRevs;
            }
            if (f < 0.0f)
                f = -f;
            sfx = 0x13;
            if (!(params->Vehicle->m_gasPedal < 0.0f))
                sfx = 0x14;
            speed = gReverseGearSpeedFactor * f + gReverseGearBaseSpeed;
            if (f > 0.0f)
                vol = (float)(AudioLog10(f) * 20.0 + gReverseGearBaseVolume);
        }
    }
    PlayReverseSound(sfx, speed, vol);
}

// a looped sound in engine slot idx 2 (the vehicle's bank), 3 (bank 0x8a / slot 0x13) or 6 (bank 0x27 / slot 2):
// started when its bank is loaded, else updated
// 0x505b20
void CAEVehicleAudioEntity::UpdateBoatSound(short idx, short bankSlot, short sfx, float speed, float vol) {
    if (m_AuSettings.VehicleAudioType != 6 && idx != 6 && m_DummySlot == -1)
        return;
    vol = m_EventVolume + vol;
    if (!m_EngineSounds[idx].Sound) {
        // Read each roll-off after its bank-specific initializer.
        switch (idx) {
            case 6: {
                if (!AEAudioHardware.IsSoundBankLoaded(0x27, 2))
                    return;
                CVector* p = GetVehicleAudioPosition(m_Entity);
                m_Sound.Initialise(bankSlot, sfx, this, *p, vol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                m_Sound.m_RollOffFactor = gBoatWaterRollOff;
                break;
            }
            case 3: {
                if (!AEAudioHardware.IsSoundBankLoaded(0x8a, 0x13))
                    return;
                CVector* p = GetVehicleAudioPosition(m_Entity);
                m_Sound.Initialise(bankSlot, sfx, this, *p, vol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                m_Sound.m_RollOffFactor = gBoatSecondaryRollOff;
                break;
            }
            case 2: {
                if (!AEAudioHardware.IsSoundBankLoaded(m_DummyEngineBank, m_DummySlot))
                    return;
                CVector* p = GetVehicleAudioPosition(m_Entity);
                m_Sound.Initialise(bankSlot, sfx, this, *p, vol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                m_Sound.m_RollOffFactor = gBoatEngineRollOff;
                break;
            }
            default: return;
        }
        m_Sound.m_Flags = 4;
        m_Sound.m_Volume = vol;
        m_Sound.m_Speed = speed;
        m_EngineSounds[idx].Sound = AESoundManager.RequestNewSound(&m_Sound);
        return;
    }
    m_EngineSounds[idx].Sound->m_Volume = vol;
    m_EngineSounds[idx].Sound->m_Speed = speed;
}

// the slot 6 loop (bank slot 2, sfx 3) by the speed, while +0x5ac bit 0; louder / slower in the rain
// 0x505d50
void CAEVehicleAudioEntity::ProcessBoatMovingOverWater(tVehicleAudioParams* params) {
    CVehicle* v = params->Vehicle;
    float f = fabsf(params->Speed);
    float limited = f < 0.75f ? f : 0.75f;
    float r = limited / 0.75;
    float vol;
    // The shared silent tail and double log result retain the native branch/call layout.
    if (!(((CBoat*)v)->m_nBoatFlags & 1))
        goto silent;
    if (r < 1.0e-5f)
        goto silent;
    {
        double logged;
        if (m_AuSettings.VehicleAudioType == 6)
            logged = AudioLog10(r) * 20.0 + gBoatWaterSpecialBaseVolume;
        else
            logged = AudioLog10(r) * 20.0 + gBoatWaterBaseVolume;
        vol = logged;
    }
    goto ready;
silent:
    vol = -100.0f;
ready:
    float speed = r * (double)(1.0f - 0.8f) + (double)0.8f;
    if (gUnderWaterness >= 0.5f) {
        speed = gBoatWaterUnderwaterSpeedFactor * speed;
        vol = gBoatWaterUnderwaterVolumeOffset + vol;
    }
    UpdateBoatSound(6, 2, 3, speed, vol);
}

// a looped sound in engine slot idx 1 / 2 (the vehicle's bank, needs it loaded) or 3; bank 0x85 has its own +0x18
// 0x505e50
void CAEVehicleAudioEntity::UpdateTrainSound(short idx, short bankSlot, short sfx, float speed, float vol) {
    if (m_DummySlot == -1)
        return;
    vol = m_EventVolume + vol;
    if (!m_EngineSounds[idx].Sound) {
        // Read each roll-off after its bank-specific initializer.
        switch (idx) {
            case 3: {
                CVector* p = GetVehicleAudioPosition(m_Entity);
                m_Sound.Initialise(bankSlot, sfx, this, *p, vol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                m_Sound.m_RollOffFactor = gTrainBrakeRollOff;
                break;
            }
            case 2: {
                if (!AEAudioHardware.IsSoundBankLoaded(m_DummyEngineBank, m_DummySlot))
                    return;
                CVector* p = GetVehicleAudioPosition(m_Entity);
                m_Sound.Initialise(bankSlot, sfx, this, *p, vol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                if (m_DummyEngineBank == 0x85)
                    m_Sound.m_RollOffFactor = gTrainSpecialTrackRollOff;
                else
                    m_Sound.m_RollOffFactor = gTrainTrackRollOff;
                break;
            }
            case 1: {
                if (!AEAudioHardware.IsSoundBankLoaded(m_DummyEngineBank, m_DummySlot))
                    return;
                CVector* p = GetVehicleAudioPosition(m_Entity);
                m_Sound.Initialise(bankSlot, sfx, this, *p, vol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                if (m_DummyEngineBank == 0x85)
                    m_Sound.m_RollOffFactor = gTrainSpecialEngineRollOff;
                else
                    m_Sound.m_RollOffFactor = gTrainEngineRollOff;
                break;
            }
            default: return;
        }
        m_Sound.m_Flags = 4;
        m_Sound.m_Volume = vol;
        m_Sound.m_Speed = speed;
        m_EngineSounds[idx].Sound = AESoundManager.RequestNewSound(&m_Sound);
        return;
    }
    m_EngineSounds[idx].Sound->m_Volume = vol;
    m_EngineSounds[idx].Sound->m_Speed = speed;
}

// the train engine loop (slot 2, sfx 2 of the vehicle's bank) by the speed (+0x5a4) and the carriage count
// (+0x5d0 the next carriage); off while +0x5b9 bit 0
// 0x506080
void CAEVehicleAudioEntity::ProcessTrainTrackSound(tVehicleAudioParams* params) {
    if (m_DummySlot == -1) {
        m_DummySlot = RequestBankSlot(m_DummyEngineBank);
        if (m_DummySlot == -1)
            return;
    }
    if (!AEAudioHardware.IsSoundBankLoaded(m_DummyEngineBank, m_DummySlot)) {
        if (VehicleBankSlotHasBank(m_DummySlot, m_DummyEngineBank))
            return;
        m_DummySlot = RequestBankSlot(m_DummyEngineBank);
        return;
    }
    float volBase, speedBase, speedMul;
    if (m_DummyEngineBank == 0x85) {
        volBase = gTrainSpecialTrackBaseVolume;
        speedBase = gTrainSpecialTrackBaseSpeed;
        speedMul = gTrainSpecialTrackSpeedRange;
    } else {
        volBase = gTrainTrackBaseVolume;
        speedBase = gTrainBaseSpeed;
        speedMul = gTrainSpeedRange;
    }
    CVehicle* v = params->Vehicle;
    // The min/max expansion repeats the signed-speed read and rounds each absolute value.
    float f = !(((CTrain*)v)->field_5b9 & 1) ?
        (0.0 > (1.0f < (((CTrain*)v)->m_fTrainSpeed < 0.0f ?
        -((CTrain*)v)->m_fTrainSpeed :
        ((CTrain*)v)->m_fTrainSpeed) ?
        1.0f :
        (((CTrain*)v)->m_fTrainSpeed < 0.0f ?
        -((CTrain*)v)->m_fTrainSpeed :
        ((CTrain*)v)->m_fTrainSpeed)) ?
        0.0f :
        (1.0f < (((CTrain*)v)->m_fTrainSpeed < 0.0f ?
        -((CTrain*)v)->m_fTrainSpeed :
        ((CTrain*)v)->m_fTrainSpeed) ?
        1.0f :
        (((CTrain*)v)->m_fTrainSpeed < 0.0f ?
        -((CTrain*)v)->m_fTrainSpeed :
        ((CTrain*)v)->m_fTrainSpeed))) :
        0.0f;
    float vol;
    if (f < 1.0e-5f)
        vol = -100.0f;
    else
        vol = (float)(AudioLog10(f) * 20.0 + volBase);
    short n = 0;
    CTrain* c = (CTrain*)v;
    do {
        c = c->m_pPrevCarriage;
        n++;
    } while (c);
    float speed = (f * speedMul + speedBase) * gTrainCarriageSpeedFactors[n % 5];
    UpdateTrainSound(2, m_DummySlot, 2, speed, vol);
}

// the 5-point curve at 0x93c50c at x (clamped to its first / last y)
// 0x501b40
float CAEVehicleAudioEntity::GetBaseVolumeForBicycleTyre(float x) {
    short i;
    for (i = 0; i < 5; i++)
        if (gBicycleTyreVolumeCurve[i * 2] > x)
            break;
    if (x > 1.0f || i == 5)
        return gBicycleTyreVolumeCurve[9];
    if (x < 0.0f || i == 0)
        return gBicycleTyreVolumeCurve[1];
    float t = (x - gBicycleTyreVolumeCurve[i * 2 - 2]) / (gBicycleTyreVolumeCurve[i * 2] - gBicycleTyreVolumeCurve[i * 2 - 2]);
    return t * (gBicycleTyreVolumeCurve[i * 2 + 1] - gBicycleTyreVolumeCurve[i * 2 - 1]) + gBicycleTyreVolumeCurve[i * 2 - 1];
}

// a looped sound in engine slot idx 1 / 2 (banks +0xdc / +0xde), or a one-shot in slot 3 (bank slot 2, a random
// sfx of 0x93c57c) when none is playing; the volume is used as given
// 0x5053b0
void CAEVehicleAudioEntity::PlayBicycleSound(short idx, short bankSlot, short sfx, float vol, float speed) {
    CAESound s;
    if (m_DummySlot == -1)
        return;
    switch (idx) {
        case 3:
            if (!AEAudioHardware.IsSoundBankLoaded(0x27, 2))
                return;
            break;
        case 2:
            if (!AEAudioHardware.IsSoundBankLoaded(m_PlayerEngineBank, 0x28))
                return;
            break;
        case 1:
            if (!AEAudioHardware.IsSoundBankLoaded(m_DummyEngineBank, m_DummySlot))
                return;
            break;
    }
    if (idx == 3) {
        if (m_EngineSounds[3].Sound)
            return;
        short r = (short)(unsigned short)RandomTrackIndex(0, 3);
        short oneShot = gBicycleOneShotSounds[r].sfx;
        short playTime = gBicycleOneShotSounds[r].playTime;
        CVector* p = GetVehicleAudioPosition(m_Entity);
        s.Initialise(2, oneShot, this, *p, vol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        s.m_Volume = vol;
        s.m_Speed = speed;
        s.m_Flags = 0x24;
        s.m_PlayTime = playTime;
        m_EngineSounds[3].Sound = AESoundManager.RequestNewSound(&s);
        return;
    }
    int i = idx;
    CAESound* cur = m_EngineSounds[i].Sound;
    if (!cur) {
        switch (i) {
        case 2: {
            CVector* p = GetVehicleAudioPosition(m_Entity);
            s.Initialise(bankSlot, sfx, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            s.m_RollOffFactor = 1.5f;
            break;
        }
        case 1: {
            CVector* p = GetVehicleAudioPosition(m_Entity);
            s.Initialise(bankSlot, sfx, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            s.m_RollOffFactor = 2.5f;
            break;
        }
        default: return;
        }
        s.m_Volume = vol;
        s.m_Flags = 4;
        s.m_Speed = speed;
        m_EngineSounds[i].Sound = AESoundManager.RequestNewSound(&s);
    } else {
        cur->m_Volume = vol;
        cur = m_EngineSounds[i].Sound;
        cur->m_Speed = speed;
    }
}

// the bike engine slots 1-3 shared by 0x50b990 / 0x50bc10 (inlined in both); last: the previous call's curve flag
static __forceinline void ProcessBicycleEngineSounds(CAEVehicleAudioEntity* self, tVehicleAudioParams* params, CVehicle* v, char* last) {
    short wheels = ((CBike*)v)->m_nNoOfContactWheels;
    float r = 1.0f > (params->Speed / params->Transmission->m_MaxVelocity < 0.0f ? -(params->Speed / params->Transmission->m_MaxVelocity) : params->Speed / params->Transmission->m_MaxVelocity)
        ? (params->Speed / params->Transmission->m_MaxVelocity < 0.0f ? -(params->Speed / params->Transmission->m_MaxVelocity) : params->Speed / params->Transmission->m_MaxVelocity)
        : 1.0f;
    if (!(r > 0.0f))
        r = 0.0f;
    float cf = (float)wheels;
    float vol1 = (float)(AudioLog10((float)(cf * 0.25 * r)) * 20.0 + self->m_EventVolume + gBicycleRollingBaseVolume);
    float speed1 = (float)(gBicycleRollingSpeedRange * r + gBicycleRollingBaseSpeed + gBicycleRollingSpeedRange * cf * 0.125);
    v = params->Vehicle;
    volatile float leanAngle = ((CBike*)v)->m_leanAngle; // matches original float spill before _CIsin
    float lean = (float)sin((double)leanAngle);
    float absLean = (float)((float)(lean < 0.0f ? -lean : lean) * gBicycleLeanSpeedFactor);
    speed1 = (float)((absLean + 1.0) * speed1);
    char curve;
    float x;
    if (((CBmx*)v)->m_bIsFreewheeling) {
        x = self->GetBaseVolumeForBicycleTyre(r);
        curve = 1;
    } else {
        x = 0.0f;
        curve = 0;
    }
    float vol2 = (float)(AudioLog10(x) * 20.0 + self->m_EventVolume + gBicycleFreewheelBaseVolume);
    float speed2 = gBicycleFreewheelSpeedRange * r + gBicycleFreewheelBaseSpeed;
    self->PlayBicycleSound(1, self->m_DummySlot, 0, vol1, speed1);
    self->PlayBicycleSound(2, self->m_DummySlot, 1, vol2, speed2);
    if (!curve && *last)
        self->PlayBicycleSound(3, self->m_DummySlot, 1, vol1, 1.0f);
    *last = curve;
}

// a bike's engine (not the player's): slots 1 / 2 by the gas (speed / +0x58 of the transmission), the wheels on
// the ground (+0x804) and the lean (+0x648); slot 3 a one-shot when the +0x834 curve stops
// 0x50b990
void CAEVehicleAudioEntity::ProcessDummyBicycle(tVehicleAudioParams* params) {
    if (m_DummySlot == -1) {
        m_DummySlot = RequestBankSlot(m_DummyEngineBank);
        if (m_DummySlot == -1)
            return;
    }
    if (!AEAudioHardware.IsSoundBankLoaded(m_DummyEngineBank, m_DummySlot)) {
        if (VehicleBankSlotHasBank(m_DummySlot, m_DummyEngineBank))
            return;
        m_DummySlot = RequestBankSlot(m_DummyEngineBank);
        m_State = VEHICLE_ENGINE_OFF;
        return;
    }
    ProcessBicycleEngineSounds(this, params, params->Vehicle, &gDummyBicycleWasFreewheeling);
}

// a vehicle becomes the radio's: its driver (+0x460) and its settings (+0x80) to 0xbfaf50 / 0xbfaf60
// 0x5014f0
void CAEVehicleAudioEntity::TurnOnRadioForVehicle() {
    gVehicleAudioRadioDriver = ((CVehicle*)m_Entity)->m_driver;
    gVehicleAudioSettingsForRadio = &m_AuSettings;
    int mode = m_AuSettings.RadioType;
    switch (mode) {
        case 0:
            AudioEngine.StartRadio(&m_AuSettings);
            break;
        case 2:
            AudioEngine.StartRadio(&m_AuSettings);
            break;
        case 3:
            AudioEngine.StartRadio(&m_AuSettings);
            break;
    }
}

// the vehicle stops being the radio's
// 0x501530
void CAEVehicleAudioEntity::TurnOffRadioForVehicle() {
    int mode = m_AuSettings.RadioType;
    switch (mode) {
        case 0:
            AudioEngine.StopRadio(&m_AuSettings, 0);
            break;
        case 2:
            AudioEngine.StopRadio(&m_AuSettings, 0);
            break;
        case 3:
            AudioEngine.StopRadio(&m_AuSettings, 0);
            break;
    }
    gVehicleAudioSettingsForRadio = 0;
    gVehicleAudioRadioDriver = 0;
}

// 0x501570
void CAEVehicleAudioEntity::PlayerAboutToExitVehicleAsDriver() {
    m_IsPlayerDriverAboutToExit = 1;
    if (!m_IsPlayerDriver)
        return;
    int mode = m_AuSettings.RadioType;
    switch (mode) { // one body per case: only that gives the original's compare chain
        case 0:
            AudioEngine.StopRadio(&m_AuSettings, 0);
            break;
        case 2:
            AudioEngine.StopRadio(&m_AuSettings, 0);
            break;
        case 3:
            AudioEngine.StopRadio(&m_AuSettings, 0);
            break;
    }
    gVehicleAudioRadioDriver = 0;
    gVehicleAudioSettingsForRadio = 0;
}

// a train's engine loop (slot 1, sfx 0) while +0x5b8 bit 3: by the speed (+0x5a4, sign by bit 6), the tilt
// (the up vector's z) and, for the player's, the pad's two pedals
// 0x50c2b0
void CAEVehicleAudioEntity::ProcessDummyTrainEngine(tVehicleAudioParams* params) {
    CPad* pad = CPad::GetPad(0);
    if (m_DummySlot == -1) {
        m_DummySlot = RequestBankSlot(m_DummyEngineBank);
        if (m_DummySlot == -1)
            return;
    }
    if (!AEAudioHardware.IsSoundBankLoaded(m_DummyEngineBank, m_DummySlot)) {
        if (VehicleBankSlotHasBank(m_DummySlot, m_DummyEngineBank))
            return;
        m_DummySlot = RequestBankSlot(m_DummyEngineBank);
        return;
    }
    float baseVolume, speedBase, speedMul, tiltFactor;
    if (m_DummyEngineBank == 0x85) {
        baseVolume = gTrainSpecialEngineBaseVolume;
        speedBase = gTrainSpecialEngineBaseSpeed;
        speedMul = gTrainSpecialEngineSpeedRange;
        tiltFactor = gTrainSpecialEngineTiltFactor;
    } else {
        baseVolume = gTrainEngineBaseVolume;
        speedBase = gTrainBaseSpeed;
        speedMul = gTrainSpeedRange;
        tiltFactor = gTrainEngineTiltFactor;
    }
    CTrain* v = (CTrain*)params->Vehicle;
    unsigned char fl = v->field_5b8;
    if (!(fl & 8)) {
        StopVehicleLoopSound(m_EngineSounds[1].Sound);
        return;
    }
    CVector up(0.0f, 0.0f, 1.0f);
    float alignment = DotProduct(v->m_matrix->up, up);
    float tilt = ((-0.3 < alignment ? alignment : -0.3) < 0.3 ?
        (-0.3 < alignment ? alignment : -0.3) : 0.3) * tiltFactor;
    char stopped = v->field_5b9 & 1;
    float trainSpeed = !stopped ? v->m_fTrainSpeed : 0.0f;
    if (!(fl & 0x40))
        trainSpeed = -trainSpeed;
    // The original repeats the rounded absolute value and min expressions.
    float ratio = !stopped ?
        (0.0f > (1.0f < (trainSpeed < 0.0f ? -trainSpeed : trainSpeed) ?
            1.0f : (trainSpeed < 0.0f ? -trainSpeed : trainSpeed)) ?
            0.0f : (1.0f < (trainSpeed < 0.0f ? -trainSpeed : trainSpeed) ?
                1.0f : (trainSpeed < 0.0f ? -trainSpeed : trainSpeed))) :
        0.0f;
    float volume = m_DummyEngineBank == 0x85 ?
        (float)(AudioLog10(ratio) * 20.0 + baseVolume) : baseVolume;
    if ((v->m_typeStatus & 0xf8) == 0) {
        float a = trainSpeed < 0.0f ? -trainSpeed : trainSpeed;
        float pedal;
        if (a < 0.001f)
            pedal = (float)(pad->GetAccelerate() - pad->GetBrake());
        else if (trainSpeed > 0.0f)
            pedal = (float)pad->GetAccelerate();
        else
            pedal = (float)-pad->GetBrake();
        volume = (float)(pedal / 255.0 * gTrainPedalVolumeFactor + volume);
    }
    float speed = ratio * speedMul + speedBase;
    speed = (float)(speed * (tilt + 1.0));
    UpdateTrainSound(1, m_DummySlot, 0, speed, volume);
}

// the combine harvester's (model 0x214 = 532, COMBINE in vehicles.ide) extra loop (slot 11, bank 0x45 in bank slot 0x28, sfx 3) by the speed while +0x428 bit 4
// 0x50c8b0
void CAEVehicleAudioEntity::ProcessPlayerCombine(tVehicleAudioParams* params) {
    if (!AEAudioHardware.IsSoundBankLoaded(0x45, 0x28))
        return;
    if (params->Vehicle->m_vehicleFlagBytes[0] & 0x10) {
        float f = params->Speed / gCombineFullVolumeSpeed;
        float r = 1.0f < f ? 1.0f : f;
        if (0.0 > r)
            f = 0.0f;
        else
            f = 1.0f < f ? 1.0f : f;
        float vol = (float)(AudioLog10(f) * 20.0 + gCombineBaseVolume);
        UpdateGenericVehicleSound(0xb, 0x28, 0x45, 3, 1.0f, vol, 2.0f);
    } else {
        StopVehicleLoopSound(m_EngineSounds[11].Sound);
    }
}

// the sounds of the special vehicles (audio type 9) by model
// 0x50d6d0
void CAEVehicleAudioEntity::ProcessSpecialVehicle(tVehicleAudioParams* params) {
    switch (params->Vehicle->m_modelIndex) {
        case 0x1d0:
            ProcessDummyRCPlane(params);
            break;
        case 0x1d1:
        case 0x1f5:
            ProcessDummyRCHeli(params);
            break;
        case 0x1b9:
        case 0x234:
            ProcessDummyRCCar(params);
            break;
        case 0x21b:
            ProcessDummyHovercraft(params);
            ProcessRainOnVehicle(params);
            ProcessVehicleSirenAlarmHorn(params);
            break;
        case 0x1c9:
            UpdateGasPedalAudio(params->Vehicle, params->BaseVehicleType);
            ProcessVehicleRoadNoise(params);
            ProcessVehicleSkidding(params);
            ProcessVehicleFlatTyre(params);
            ProcessVehicleSirenAlarmHorn(params);
            ProcessDummyGolfCart(params);
            ProcessRainOnVehicle(params);
            if ((params->Vehicle->m_typeStatus & 0xf8) != 0x10)
                ProcessEngineDamage(params);
            break;
        case 0x1b3:
        case 0x1c2:
        case 0x248:
        case 0x24f:
            ProcessVehicleRoadNoise(params);
            ProcessRainOnVehicle(params);
            break;
    }
}

// the aircraft sounds (audio types 4, 5, 6) while not wrecked; models 0x207, 0x208, 0x241 and 0x250 have their own
// 0x50d880
void CAEVehicleAudioEntity::ProcessAircraft(tVehicleAudioParams* params) {
    if (!AEAudioHardware.IsSoundBankLoaded(0x8a, 0x13))
        return;
    CVehicle* v = params->Vehicle;
    char special;
    switch (v->m_modelIndex) {
        case 0x207:
        case 0x208:
        case 0x241:
        case 0x250:
            special = 1;
            break;
        default:
            special = 0;
    }
    switch (m_AuSettings.VehicleAudioType) {
        case 4:
            if (m_IsWreckedVehicle)
                return;
            if (gVehicleAudioHelicoptersDisabled || m_IsHelicopterDisabled) {
                JustWreckedVehicle();
                return;
            }
            if (m_IsPlayerDriver)
                ProcessPlayerHeli(params);
            else if ((v->m_typeStatus & 0xf8) == 0x18)
                ProcessDummyHeli(params);
            else
                ProcessAIHeli(params);
            return;
        case 5:
            if (m_IsWreckedVehicle)
                return;
            if (m_IsPlayerDriver) {
                if (special)
                    ProcessPlayerJet(params);
                else
                    ProcessPlayerProp(params);
            } else if (special)
                ProcessDummyJet(params);
            else if ((v->m_typeStatus & 0xf8) != 0x18 && v->m_autoPilot.m_vehicleRecordingId < 0)
                ProcessAIProp(params);
            else
                ProcessDummyProp(params);
            return;
        case 6:
            if (m_IsWreckedVehicle)
                return;
            if (m_IsPlayerDriver)
                ProcessPlayerSeaPlane(params);
            else
                ProcessDummySeaPlane(params);
            return;
    }
}

// the vehicle became a wreck (or the aircraft sounds are off): lets the radio go and stops every sound
// 0x508b50
void CAEVehicleAudioEntity::JustWreckedVehicle() {
    if (m_IsPlayerDriver) {
        int radioType = m_AuSettings.RadioType;
        switch (radioType) {
            case 0:
            case 2:
                AudioEngine.StopRadio(&m_AuSettings, 0);
                break;
            case 3:
                AudioEngine.StopRadio(&m_AuSettings, 0);
                break;
            default:
                break;
        }
        gVehicleAudioRadioDriver = 0;
        gVehicleAudioSettingsForRadio = 0;
    }
    switch (m_AuSettings.VehicleAudioType) {
        case VEHICLE_AUDIO_CAR:
        case VEHICLE_AUDIO_BIKE:
        case VEHICLE_AUDIO_BICYCLE:
            for (short i = 0; i < 12; i++)
                CancelVehicleEngineSound(i);
            break;
        case VEHICLE_AUDIO_BOAT:
        case VEHICLE_AUDIO_HELICOPTER:
        case VEHICLE_AUDIO_PLANE:
        case VEHICLE_AUDIO_SEAPLANE:
        case VEHICLE_AUDIO_TRAIN:
        case VEHICLE_AUDIO_SPECIAL:
            for (short i = 0; i < 12; i++)
                CancelVehicleEngineSound(i);
            break;
    }
    PlaySkidSound(-1, 1.0f, -100.0f);
    if (m_SurfaceSound) {
        m_SurfaceSound->SetFlags(4, 0);
        m_SurfaceSound->StopSound();
        m_SurfaceSound = 0;
        m_SurfaceSoundType = -1;
    }
    if (m_RoadNoiseSound) {
        m_RoadNoiseSound->SetFlags(4, 0);
        m_RoadNoiseSound->StopSound();
        m_RoadNoiseSound = 0;
        m_RoadNoiseSoundType = -1;
    }
    if (m_FlatTireSound) {
        m_FlatTireSound->SetFlags(4, 0);
        m_FlatTireSound->StopSound();
        m_FlatTireSound = 0;
        m_FlatTireSoundType = -1;
    }
    if (m_ReverseGearSound) {
        m_ReverseGearSound->SetFlags(4, 0);
        m_ReverseGearSound->StopSound();
        m_ReverseGearSound = 0;
        m_ReverseGearSoundType = -1;
    }
    StopVehicleLoopSound(m_HornSound);
    StopVehicleLoopSound(m_SirenSound);
    StopVehicleLoopSound(m_FastSirenSound);
}

// the player leaves the vehicle: its engine sounds stop (state +0xa9 kept as 1 / 10 for the restart) and the
// volume offset (+0xd8) goes back to the frontend's
// 0x5089e0
void CAEVehicleAudioEntity::JustGotOutOfVehicleAsDriver() {
    char audioType = m_AuSettings.VehicleAudioType;
    m_IsPlayerDriverAboutToExit = 0;
    if (audioType == VEHICLE_AUDIO_CAR || audioType == VEHICLE_AUDIO_BIKE) {
        m_EventVolume = (float)gFrontendVolumes[0x4d] - gVehVolDrop;
        m_FadeIn = 1.0f;
        m_FadeOut = 1.0f;
        if (m_State == VEHICLE_ENGINE_PLAYER_IDLE) {
            for (short i = 0; i < 12; i++)
                if (i != 2)
                    CancelVehicleEngineSound(i);
            m_State = VEHICLE_ENGINE_DUMMY_IDLE;
        } else {
            for (short i = 0; i < 12; i++)
                CancelVehicleEngineSound(i);
            if (m_State)
                m_State = VEHICLE_ENGINE_RESTART_AFTER_EXIT;
        }
        PlayReverseSound(-1, 1.0f, -100.0f);
        m_AuGear = 0;
    } else if (audioType == VEHICLE_AUDIO_PLANE || audioType == VEHICLE_AUDIO_HELICOPTER || audioType == VEHICLE_AUDIO_SEAPLANE) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        m_CurrentRotorFrequency = -1.0f;
        m_CurrentDummyEngineVolume = -100.0f;
    } else if (audioType != VEHICLE_AUDIO_BICYCLE) {
        if (audioType == VEHICLE_AUDIO_TRAIN)
            PlayTrainBrakeSound(-1, 1.0f, -100.0f);
        else if (audioType == VEHICLE_AUDIO_SPECIAL)
            m_EventVolume = (float)gFrontendVolumes[0x4d] - gVehVolDrop;
    }
    gVehicleAudioPlayerDriver = 0;
}

// a vehicle bank slot for bank even when all are used: frees the first slot with fewer users than slot 7's
// 0x500770
short CAEVehicleAudioEntity::DemandBankSlot(short bank) {
    short r = RequestBankSlot(bank);
    if (r != -1)
        return r;
    short pick = 0;
    for (short i = 1; i < 10; i++)
        if (gVehicleAudioBankSlots[i].RefCount < gVehicleAudioBankSlots[0].RefCount) {
            pick = i;
            break;
        }
    gVehicleAudioBankSlots[pick].RefCount = 0;
    return RequestBankSlot(bank);
}

static __forceinline void StopSoundsInPlayerEngineBankSlot() {
    if (AESoundManager.AreSoundsPlayingInBankSlot(0x28))
        AESoundManager.CancelSoundsInBankSlot(0x28, 0);
}

// the player gets in: the volume offset (+0xd8) to the frontend's, the player's banks (+0xdc in a vehicle slot,
// +0xde in bank slot 0x28) loaded, the engine sounds restarted
// 0x5010f0
void CAEVehicleAudioEntity::JustGotInVehicleAsDriver() {
    m_IsPlayerDriverAboutToExit = 0;
    gVehicleAudioPlayerDriver = ((CVehicle*)m_Entity)->m_driver;
    char audioType = m_AuSettings.VehicleAudioType;
    if (audioType == VEHICLE_AUDIO_CAR || audioType == VEHICLE_AUDIO_BIKE) {
        m_CrzCount = 0.0f;
        m_AuGear = 0;
        m_ACPlayPositionThisFrame = -1;
        m_ACPlayPositionLastFrame = -1;
        m_EventVolume = (float)gFrontendVolumes[0x4d];
        StopSoundsInPlayerEngineBankSlot();
        if (m_DummyEngineBank == -1 || m_PlayerEngineBank == -1)
            return;
        if (m_DummySlot == -1)
            m_DummySlot = DemandBankSlot(m_DummyEngineBank);
        if (!AEAudioHardware.IsSoundBankLoaded(m_PlayerEngineBank, 0x28))
            AEAudioHardware.LoadSoundBank(m_PlayerEngineBank, 0x28);
        if (m_State == VEHICLE_ENGINE_DUMMY_IDLE && m_DummySlot != -1) {
            for (short i = 0; i < 12; i++)
                if (i != 2)
                    CancelVehicleEngineSound(i);
            m_State = VEHICLE_ENGINE_PLAYER_IDLE;
            return;
        }
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        m_State = VEHICLE_ENGINE_OFF;
        return;
    }
    if (audioType == VEHICLE_AUDIO_PLANE || audioType == VEHICLE_AUDIO_HELICOPTER || audioType == VEHICLE_AUDIO_SEAPLANE) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        if (m_PlayerEngineBank != -1 && !AEAudioHardware.IsSoundBankLoaded(m_PlayerEngineBank, 0x28)) {
            StopSoundsInPlayerEngineBankSlot();
            AEAudioHardware.LoadSoundBank(m_PlayerEngineBank, 0x28);
        }
        if (m_DummyEngineBank != -1 && m_DummySlot == -1)
            m_DummySlot = DemandBankSlot(m_DummyEngineBank);
        m_CurrentRotorFrequency = -1.0f;
        m_CurrentDummyEngineVolume = -100.0f;
        return;
    }
    if (audioType == VEHICLE_AUDIO_BICYCLE) {
        m_EventVolume = (float)gFrontendVolumes[0x4d];
        StopSoundsInPlayerEngineBankSlot();
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        if (m_DummySlot == -1)
            m_DummySlot = DemandBankSlot(m_DummyEngineBank);
        if (!AEAudioHardware.IsSoundBankLoaded(m_PlayerEngineBank, 0x28))
            AEAudioHardware.LoadSoundBank(m_PlayerEngineBank, 0x28);
        return;
    }
    if (audioType == VEHICLE_AUDIO_BOAT) {
        m_EventVolume = (float)gFrontendVolumes[0x4d];
        if (m_DummySlot == -1)
            m_DummySlot = DemandBankSlot(m_DummyEngineBank);
        return;
    }
    if (audioType == VEHICLE_AUDIO_TRAIN) {
        m_EventVolume = (float)gFrontendVolumes[0x4d];
        StopSoundsInPlayerEngineBankSlot();
        if (m_DummySlot == -1)
            m_DummySlot = DemandBankSlot(m_DummyEngineBank);
        if (!AEAudioHardware.IsSoundBankLoaded(m_PlayerEngineBank, 0x28))
            AEAudioHardware.LoadSoundBank(m_PlayerEngineBank, 0x28);
        return;
    }
    if (audioType == VEHICLE_AUDIO_SPECIAL) {
        m_EventVolume = (float)gFrontendVolumes[0x4d];
        StopSoundsInPlayerEngineBankSlot();
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        if (m_DummySlot == -1 && m_DummyEngineBank != -1)
            m_DummySlot = DemandBankSlot(m_DummyEngineBank);
        if (!AEAudioHardware.IsSoundBankLoaded(m_PlayerEngineBank, 0x28))
            AEAudioHardware.LoadSoundBank(m_PlayerEngineBank, 0x28);
        return;
    }
}

// the player's bike engine: as 0x50b990, plus a countdown (0xbfb070, set to 6 when +0x818 > 5 and +0x820 changes
// sign) and the last +0x820
// 0x50bc10
void CAEVehicleAudioEntity::ProcessPlayerBicycle(tVehicleAudioParams* params) {
    if (!AEAudioHardware.IsSoundBankLoaded(m_DummyEngineBank, m_DummySlot))
        return;
    CVehicle* v = params->Vehicle;
    if (((CBmx*)v)->m_fControlPedaling > 5.0f && ((CBmx*)v)->m_fCrankAngle * gPlayerBicyclePreviousCrankAngle < 0.0f && gPlayerBicyclePedalImpulse == 0.0f)
        gPlayerBicyclePedalImpulse = 6.0f;
    double impulse = gPlayerBicyclePedalImpulse - 0.7f;
    if (impulse < 0.0)
        impulse = 0.0;
    gPlayerBicyclePedalImpulse = (float)impulse;
    ProcessBicycleEngineSounds(this, params, v, &gPlayerBicycleWasFreewheeling);
    gPlayerBicyclePreviousCrankAngle = ((CBmx*)params->Vehicle)->m_fCrankAngle;
}

// a boat's engine: slot 2 (the vehicle's bank, sfx 0) or, in the rain, slot 3 (bank slot 0x13, sfx 0x1c), by the
// speed (+0x5a4 x 3) and the pitch (the forward vector's z), eased (+0x234 speed, +0x230 volume)
// 0x50bf60
void CAEVehicleAudioEntity::ProcessBoatEngine(tVehicleAudioParams* params) {
    if (m_DummySlot == -1) {
        m_DummySlot = RequestBankSlot(m_DummyEngineBank);
        if (m_DummySlot == -1)
            return;
    }
    if (!AEAudioHardware.IsSoundBankLoaded(m_DummyEngineBank, m_DummySlot)) {
        if (VehicleBankSlotHasBank(m_DummySlot, m_DummyEngineBank))
            return;
        m_DummySlot = RequestBankSlot(m_DummyEngineBank);
        return;
    }
    CVehicle* v = params->Vehicle;
    if (!(v->m_vehicleFlagBytes[0] & 0x10) || m_IsWreckedVehicle) {
        StopVehicleLoopSound(m_EngineSounds[2].Sound);
        StopVehicleLoopSound(m_EngineSounds[3].Sound);
        return;
    }
    if (gVehicleAudioPlayerDriver && m_IsPlayerDriver)
        GetAccelAndBrake(params);
    CVector up(0.0f, 0.0f, 1.0f);
    float d = DotProduct(params->Vehicle->m_matrix->at, up);
    d = 1.0f > 1.0f - d ? 1.0f - d : 1.0f;

    // Keep the repeated unrounded product in the original min/max expression.
    float t = 0.0 > (1.0 < ((CBoat*)v)->m_EngineSpeed * 3.0 ? 1.0 : ((CBoat*)v)->m_EngineSpeed * 3.0) ?
        0.0f : (1.0 < ((CBoat*)v)->m_EngineSpeed * 3.0 ? 1.0 : ((CBoat*)v)->m_EngineSpeed * 3.0);
    float speed;
    if (((CBoat*)v)->m_nBoatFlags & 2)
        speed = (float)(t * (double)(1.0f - 0.6f) + 0.6000000238418579);
    else
        speed = (float)(gBoatEngineSpeedRange * t + 0.6000000238418579);
    speed = gBoatPitchSpeedFactor * d + speed;
    float vol = (float)(t * 3.0 - 3.0);
    if (m_CurrentDummyEngineFrequency < 0.0f)
        m_CurrentDummyEngineFrequency = speed;
    if (m_CurrentDummyEngineVolume < 0.0f)
        m_CurrentDummyEngineVolume = vol;
    if (m_CurrentDummyEngineFrequency < speed) {
        double n = m_CurrentDummyEngineFrequency + (double)0.02f;
        speed = speed < n ? speed : n;
    } else {
        double n = m_CurrentDummyEngineFrequency - (double)0.02f;
        speed = n < speed ? speed : n;
    }
    if (m_CurrentDummyEngineVolume < vol) {
        double n = m_CurrentDummyEngineVolume + 3.0;
        vol = vol < n ? vol : n;
    } else {
        double n = m_CurrentDummyEngineVolume - 3.0;
        vol = n < vol ? vol : n;
    }
    if (gUnderWaterness >= 0.5f) {
        UpdateBoatSound(2, m_DummySlot, 0, 1.0f, -100.0f);
        UpdateBoatSound(3, 0x13, 0x1c, speed, (float)(vol + 6.0));
    } else {
        UpdateBoatSound(2, m_DummySlot, 0, speed, vol);
        UpdateBoatSound(3, 0x13, 0x1c, 1.0f, -100.0f);
    }
    m_CurrentDummyEngineVolume = vol;
    m_CurrentDummyEngineFrequency = speed;
}

// the player's train brakes (engine twin loop, bank 0x28 sfx 0): by the pad's brake (accelerate when reversing)
// while moving, while +0x5b8 bit 3 and not +0x5b9 bit 0
// Repeating the absolute value and min expressions preserves the native clamp's rounding.
#define TRAIN_SPEED_ABS(value) ((value) < 0.0f ? -(value) : (value))
#define TRAIN_SPEED_MIN_ONE(value) (1.0f < (value) ? 1.0f : (value))

// 0x50c650
void CAEVehicleAudioEntity::ProcessPlayerTrainBrakes(tVehicleAudioParams* params) {
    CPad* pad = CPad::GetPad(0);
    CVehicle* v = params->Vehicle;
    float sp;
    // Byte flag views keep the native tests separate; the word bitfields combine their loads.
    if (!(((CTrain*)v)->field_5b9 & 1))
        sp = ((CTrain*)v)->m_fTrainSpeed;
    else
        sp = 0.0f;
    if (!(((CTrain*)v)->field_5b8 & 0x40))
        sp = -sp;
    float min = TRAIN_SPEED_MIN_ONE(TRAIN_SPEED_ABS(sp));
    float f;
    if (0.0 > min)
        f = 0.0f;
    else
        f = TRAIN_SPEED_MIN_ONE(TRAIN_SPEED_ABS(sp));
    float g; // sic: left unset in the original when the vehicle's status (+0x36) is not 0
    if ((v->m_typeStatus & 0xf8) == 0) {
        float absSpeed = TRAIN_SPEED_ABS(sp);
        if (absSpeed < 0.001f) {
            g = 0.0f;
            pad->GetAccelerate();
            pad->GetBrake();
        } else if (sp > 0.0f) {
            g = (float)pad->GetBrake();
            pad->GetAccelerate();
        } else {
            pad->GetBrake();
            g = (float)pad->GetAccelerate();
        }
    }
    if (((CTrain*)v)->field_5b9 & 1) {
        PlayTrainBrakeSound(-1, 1.0f, -100.0f);
        return;
    }
    if (!(((CTrain*)v)->field_5b8 & 8)) {
        PlayTrainBrakeSound(-1, 1.0f, -100.0f);
        return;
    }
    float speed = gPlayerTrainBrakeSpeedRange * f + gPlayerTrainBrakeBaseSpeed;
    float k = GetPiecewiseLinear(f, 4, gPlayerTrainBrakeVolumeCurve);
    float x = k * (float)(g / 255.0);
    if (x < -100.0) {
        PlayTrainBrakeSound(-1, speed, -100.0f);
        return;
    }
    PlayTrainBrakeSound(0, speed, (float)(AudioLog10(x) * 20.0 + gPlayerTrainBrakeBaseVolume));
}

#undef TRAIN_SPEED_MIN_ONE
#undef TRAIN_SPEED_ABS

// 0x500960
bool CAEVehicleAudioEntity::IsAccInhibited(tVehicleAudioParams* params) {
    if (AEAudioHardware.IsSoundBankLoaded(m_PlayerEngineBank, 0x28) && params->ThisBrake <= 0 && !params->IsHandbrakeOn && !(params->WheelSpin > 5.0f) && params->NumDriveWheelsOnGround)
        return false;
    return true;
}

// the gas / brake pedals (params +0x20 / +0x22, 0..255): the vehicle's own when scripts don't run,
// else the player's pad
// 0x500a70
void CAEVehicleAudioEntity::GetAccelAndBrake(tVehicleAudioParams* params) {
    if (gReplayMode == 1) {
        CVehicle* v = params->Vehicle;
        params->ThisAccel = (short)((0.0f > (1.0f < v->m_gasPedal ? 1.0f : v->m_gasPedal) ? 0.0f : (1.0f <
            v->m_gasPedal ? 1.0f : v->m_gasPedal)) * 255.0);
        params->ThisBrake = (short)((0.0f > (1.0f < v->m_brakePedal ? 1.0f : v->m_brakePedal) ? 0.0f : (1.0f <
            v->m_brakePedal ? 1.0f : v->m_brakePedal)) * 255.0);
        return;
    }
    CPed* player = gVehicleAudioPlayerDriver;
    if (player && !m_IsPlayerDriverAboutToExit && player->m_pedState != 0x3f && player->IsAlive()) {
        CPad* pad = gVehicleAudioPlayerDriver->GetPad();
        params->ThisAccel = pad->GetAccelerate();
        params->ThisBrake = pad->GetBrake();
        return;
    }
    {
        params->ThisAccel = 0;
        params->ThisBrake = 0;
    }
}

// the 5-point curve at 0x93c4e4 at x (as 0x501b40)
// 0x501640
float CAEVehicleAudioEntity::GetFreqForIdle(float x) {
    short i;
    for (i = 0; i < 5; i++)
        if (gIdleFrequencyCurve[i * 2] > x)
            break;
    if (x > 1.0f || i == 5)
        return gIdleFrequencyCurve[9];
    if (x < 0.0f || i == 0)
        return gIdleFrequencyCurve[1];
    float t = (x - gIdleFrequencyCurve[i * 2 - 2]) / (gIdleFrequencyCurve[i * 2] - gIdleFrequencyCurve[i * 2 - 2]);
    return t * (gIdleFrequencyCurve[i * 2 + 1] - gIdleFrequencyCurve[i * 2 - 1]) + gIdleFrequencyCurve[i * 2 - 1];
}

// a volume by kind (1..5; 5 = kind 2), offset by the vehicle's state and +0xa0 / +0x248
// 0x5016e0 target: ?GetVolForPlayerEngineSound@CAEVehicleAudioEntity@@QAEMPAUtVehicleAudioParams@@F@Z
__declspec(noinline) float CAEVehicleAudioEntity::GetVolForPlayerEngineSound(tVehicleAudioParams* params, short kind) {
    float vol;
    switch (kind) {
        case 1:
            vol = params->RealRevsRatio * gPlayerRevVolumeRange + gPlayerRevMinVolume;
            break;
        case 2:
            if (((CEntity*)params->Vehicle)->m_modelIndex == 0x1c9)
                vol = (float)(gPlayerIdleMinVolume - 30.0);
            else
                vol = params->SpeedRatio * gPlayerIdleVolumeRange + gPlayerIdleMinVolume;
            break;
        case 3:
            if (m_IsSingleGear)
                vol = gPlayerSingleGearVolume;
            else
                vol = m_CrzCount * gPlayerCruiseVolumeStep + gPlayerCruiseMinVolume;
            break;
        case 4:
            if (m_IsSingleGear)
                vol = gPlayerSingleGearVolume;
            else
                vol = (float)m_AuGear * gPlayerAccelerateGearVolumeStep + gPlayerAccelerateMinVolume;
            break;
        case 5: {
            float same = GetVolForPlayerEngineSound(params, 2);
            return same;
        }
    }
    CVehicle* v = (CVehicle*)m_Entity;
    if (v->m_vehicleFlagBytes[3] & 0x40)
        vol = vol - gEngineUnderwaterVolumeReduction;
    vol = m_AuSettings.EngineVolumeOffset + vol;
    if (v->m_pVehicleBeingTowed)
        vol = gEngineTowedVolumeOffset + vol;
    if (m_NitroOnLastFrame && m_CurrentNitroRatio <= 1.0f && m_CurrentNitroRatio >= 0.0f)
        vol = gEngineNitroVolumeFactor * m_CurrentNitroRatio + vol;
    return vol;
}

// counts frames (+0x14c) up to 0x93c02c; then true (and restarts) once the gear sound's position
// passes +0x148 - 0x93c028
// 0x501830
bool CAEVehicleAudioEntity::JustFinishedAccelerationLoop() {
    if (m_FramesAgoACLooped < gEngineAccelerateLoopFrameLimit) {
#ifdef GTA_PORT
        // Port: the lock-out between audio gear steps was 10 frames, 60 ms at 165 fps (docs/fps S14). Counts 30 fps
        // frames instead (333 ms).
        m_FramesAgoACLooped += (short)PortTicks30();
#else
        m_FramesAgoACLooped++;
#endif
        return false;
    }
    if (m_ACPlayPositionThisFrame < 0 || m_ACPlayPositionLastFrame < 0 || !m_EngineSounds[4].Sound)
        return false;
    if (m_ACPlayPositionThisFrame <= m_EngineSounds[4].Sound->m_Length - gEngineAccelerateLoopPositionMargin)
        return false;
    m_FramesAgoACLooped = 0;
    return true;
}

// a volume from the entity's turn speed (+0x50), capped
// 0x501be0
float CAEVehicleAudioEntity::GetFlyingMetalVolume(CPhysical* component) {
    float norm = component->m_vecTurnSpeed.MagnitudeSqr();
    float result;
    if (norm < 0.5625f) {
        // Preserve the original separate float rounding of the selected squared magnitude.
        double sampled = component->m_vecTurnSpeed.MagnitudeSqr();
        norm = (float)sampled;
        result = norm;
    } else
        result = 0.5625f;
    result = (float)(result / 0.5625);
    if (result < (double)(1e-5f * 1e-5f))
        return -100.0f;
    return (float)(AudioLog10(result) * 10.0);
}

// event 0x5d (a flying component, obj): sfx 0xc of bank slot 0x13
// the sound request at +0x8 with the position passed by value (0x4fbd90 takes a CVector, not x, y, z)

// 0x503100
void CAEVehicleAudioEntity::AddFlyingComponentEvent(int ev, CPhysical* obj) {
    if (!AEAudioHardware.IsSoundBankLoaded(0x8a, 0x13) || !AEAudioHardware.IsSoundBankLoaded(0x27, 2) || ev != 0x5d)
        return;
    float base = (float)gFrontendVolumes[0x5d];
    if (!obj)
        return;
    float vol = GetFlyingMetalVolume(obj);
    m_Sound.Initialise(0x13, 0xc, this, *GetVehicleAudioPosition(obj), vol + base, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
    m_Sound.m_RollOffFactor = 0.85f;
    m_Sound.m_Flags = 0x84;
    m_Sound.RegisterWithPhysicalEntity(obj);
    m_Sound.m_Event = 0x5d;
    AESoundManager.RequestNewSound(&m_Sound);
}

// the engine sound idx (1..5) started in its slot (+0xe8 + idx * 8): 1 / 2 from the vehicle's bank
// (+0xdc, slot +0xe0), 3..5 from bank +0xde in slot 0x28; -1 when the bank isn't loaded
// 0x503630
int CAEVehicleAudioEntity::RequestNewPlayerCarEngineSound(short idx, float speed, float vol) {
    CAESound s;
    short slot = m_DummySlot;
    if (slot == -1)
        return -1;
    int i = idx;
    switch (i - 1) {
        case 0:
        case 1:
            if (!AEAudioHardware.IsSoundBankLoaded(m_DummyEngineBank, slot))
                return -1;
            break;
        case 2:
        case 3:
        case 4:
            if (!AEAudioHardware.IsSoundBankLoaded(m_PlayerEngineBank, 0x28))
                return -1;
            break;
    }
    float v = m_EventVolume + vol;
    if (m_EngineSounds[i].Sound && idx != 5)
        CancelVehicleEngineSound(idx);
    CVector* p;
    switch (i - 1) {
        case 0:
            p = GetVehicleAudioPosition(m_Entity);
            s.Initialise(m_DummySlot, 0, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            s.m_Flags = 4;
            s.m_Volume = v;
            s.m_Speed = speed;
            s.m_RollOffFactor = gEngineIdleRollOff;
            break;
        case 1:
            p = GetVehicleAudioPosition(m_Entity);
            s.Initialise(m_DummySlot, 1, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            s.m_Flags = 4;
            s.m_Volume = v;
            s.m_Speed = speed;
            s.m_RollOffFactor = gEngineRevRollOff;
            break;
        case 2:
            p = GetVehicleAudioPosition(m_Entity);
            s.Initialise(0x28, 1, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            s.m_Volume = v;
            s.m_Speed = speed;
            s.m_RollOffFactor = gEngineCruiseRollOff;
            s.m_Flags = 4;
            break;
        case 3: {
            p = GetVehicleAudioPosition(m_Entity);
            s.Initialise(0x28, 0, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            s.m_Volume = v;
            s.m_Speed = speed;
            m_FramesAgoACLooped = 0;
            s.m_RollOffFactor = gEngineAccelerateRollOff;
            s.m_Flags = 0x24;
            if (m_TimeACStopped + gEngineAccelerateRestartWindowMs > gTimeMs) {
                float elapsed = (float)(gTimeMs - m_TimeACStopped);
                float dur = (float)gEngineAccelerateRestartWindowMs;
                float ratio = (0.0f > (elapsed < dur ? elapsed : dur) ? 0.0f : (elapsed < dur ? elapsed : dur)) / dur;
                float pos = ((gEngineAccelerateRestartMaxPercent > m_ACPlayPercentWhenStopped * (1.0f - ratio) ? m_ACPlayPercentWhenStopped * (1.0f - ratio) : gEngineAccelerateRestartMaxPercent) < 0.0f)
                    ? 0.0f
                    : (gEngineAccelerateRestartMaxPercent > m_ACPlayPercentWhenStopped * (1.0f - ratio) ? m_ACPlayPercentWhenStopped * (1.0f - ratio) : gEngineAccelerateRestartMaxPercent);
                s.m_PlayTime = (short)pos;
                if (pos > 10.0f)
                    m_FramesAgoACLooped = gEngineAccelerateLoopFrameLimit + 1;
            }
            break;
        }
        case 4:
            p = GetVehicleAudioPosition(m_Entity);
            s.Initialise(0x28, 2, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            s.m_Volume = v;
            s.m_Speed = speed;
            s.m_RollOffFactor = gEngineOffRollOff;
            s.m_Flags = 4;
            break;
    }
    m_EngineSounds[i].Sound = AESoundManager.RequestNewSound(&s);
    return 0;
}

// where the vehicle's sounds play: type 4 (+0x80) the component 0x93c0b8's position, else the vehicle's
// 0x505350
CVector* CAEVehicleAudioEntity::GetAircraftNearPosition(CVector* out) {
    if (m_AuSettings.VehicleAudioType == 4) {
        ((CVehicle*)m_Entity)->GetComponentWorldPosition(gVehicleAudioComponentIndex, out); // slot 25: a component's position
        return out;
    }
    *out = *GetVehicleAudioPosition(m_Entity);
    return out;
}

// a speed (pitch) by kind (1..5) from the per-frame params: the acceleration (+0x28) tilt, the wheel
// spin (+0x648) for type 1, the gas pedal (+0x20)
// 0x503c20
float CAEVehicleAudioEntity::GetFreqForPlayerEngineSound(tVehicleAudioParams* params, short kind) {
    float wobble = 0.0f;
    bool reverse = params->Speed < -0.001f;
    float tilt;
    if (params->ZOverSpeed > 0.0f) {
        float x = params->ZOverSpeed < gEngineTiltPositiveLimit ? params->ZOverSpeed : gEngineTiltPositiveLimit;
        tilt = -(x / gEngineTiltPositiveLimit * gEngineTiltFrequencyFactor);
    } else {
        float x = params->ZOverSpeed > gEngineTiltNegativeLimit ? params->ZOverSpeed : gEngineTiltNegativeLimit;
        tilt = x / gEngineTiltNegativeLimit * gEngineTiltFrequencyFactor;
    }
    if (reverse)
        tilt = -tilt;
    double r = params->AbsSpeed / params->Transmission->m_aGears[1].ChangeUpVelocity;
    tilt = (float)((1.0 < r ? 1.0 : r) * tilt);
    if (m_AuSettings.VehicleAudioType == 1) {
        CVehicle* v = params->Vehicle;
        wobble = ((CBike*)v)->m_leanAngle;
        wobble = sin(wobble);
        wobble = (wobble < 0.0f ? -wobble : wobble) * gBikeLeanFrequencyFactor;
        if (((CBike*)v)->m_bikeFlags & 0x20)
            wobble = gBikeBoostFrequencyOffset + wobble;
        wobble = (float)((1.0 < r ? 1.0 : r) * wobble);
    }
    float speed;
    switch (kind) {
        case 1:
            if (params->WheelSpin > 5.0f) {
                speed = (float)((params->WheelSpin - 5.0) / 5.0 * gPlayerRevHighWheelSpinOffsetRange + gPlayerRevHighWheelSpinMinOffset + gPlayerRevBaseFrequency);
                speed = speed * (tilt + 1.0f);
            } else {
                speed = (float)(params->WheelSpin / 5.0 * gPlayerRevLowWheelSpinFrequencyFactor + gPlayerRevBaseFrequency);
                speed = speed * (tilt + 1.0f);
            }
            speed = speed * (wobble + 1.0f);
            if (params->ThisAccel > (short)gVehicleAudioPackedSettings.Word) {
                float a = (float)((double)(params->ThisAccel - gPlayerAcceleratorMidpoint) / gPlayerAcceleratorRange);
                speed = (a * gPlayerAcceleratorFrequencyFactor + 1.0f) * speed;
            }
            break;
        case 2: {
            float c = GetFreqForIdle(params->SpeedRatio);
            speed = c * gPlayerIdleFrequencyRange + gPlayerIdleMinFrequency;
            speed = speed * (tilt + 1.0f);
            speed = speed * (wobble + 1.0f);
            if (((CEntity*)params->Vehicle)->m_modelIndex == 0x1c9)
                speed = 1.0f;
            break;
        }
        case 3: {
            if (m_IsSingleGear)
                speed = (float)(params->WheelSpin / 5.0 * gPlayerGearWheelSpinFrequencyFactor + (m_CrzCount * gPlayerCruiseFrequencyStep + gPlayerSingleGearCruiseFrequency));
            else
                speed = (float)(params->WheelSpin / 5.0 * gPlayerGearWheelSpinFrequencyFactor + (m_CrzCount * gPlayerCruiseFrequencyStep + gPlayerCruiseMinFrequency));
            speed = speed * (tilt + 1.0f);
            speed = speed * (wobble + 1.0f);
            if (params->ThisAccel > (short)gVehicleAudioPackedSettings.Word) {
                float a = (float)((double)(params->ThisAccel - gPlayerAcceleratorMidpoint) / gPlayerAcceleratorRange);
                speed = (a * gPlayerAcceleratorFrequencyFactor + 1.0f) * speed;
            }
            break;
        }
        case 4: {
            if (m_IsSingleGear)
                speed = (float)(params->WheelSpin / 5.0 * gPlayerGearWheelSpinFrequencyFactor + gPlayerSingleGearFrequency);
            else
                speed = (float)(params->WheelSpin / 5.0 * gPlayerGearWheelSpinFrequencyFactor + (gPlayerEngineGearFrequencyOffsets[m_AuGear] + gPlayerAccelerateMinFrequency));
            speed = speed * (tilt + 1.0f);
            speed = speed * (wobble + 1.0f);
            if (params->ThisAccel > (short)gVehicleAudioPackedSettings.Word) {
                float a = (float)((double)(params->ThisAccel - gPlayerAcceleratorMidpoint) / gPlayerAcceleratorRange);
                speed = (a * gPlayerAcceleratorFrequencyFactor + 1.0f) * speed;
            }
            break;
        }
        case 5:
            speed = params->SpeedRatio * gPlayerOffFrequencyRange + gPlayerOffMinFrequency;
            speed = speed * (tilt + 1.0f);
            speed = speed * (wobble + 1.0f);
            break;
    }
    if (((CVehicle*)m_Entity)->m_vehicleFlagBytes[3] & 0x40)
        speed = gEngineUnderwaterSpeedFactor * speed;
    if (m_NitroOnLastFrame && m_CurrentNitroRatio <= 1.0f && m_CurrentNitroRatio >= 0.0f)
        return (m_CurrentNitroRatio * gEngineNitroSpeedFactor + 1.0f) * speed;
    return speed;
}

// a looped sound in engine slot idx (1..5 at the vehicle, 7 at (0, 1, 0)) started, else its volume
// and speed updated
// 0x505080
void CAEVehicleAudioEntity::PlayAircraftSound(short idx, short bankSlot, short sfx, float vol, float speed) {
    CAESound s;
    CVector up = CVector(0.0f, 1.0f, 0.0f);
    int i = idx;
    CAESound* cur = m_EngineSounds[i].Sound;
    if (!cur) {
        CVector* p;
        switch (i) {
            case 2:
            case 4:
                p = GetVehicleAudioPosition(m_Entity);
                s.Initialise(bankSlot, sfx, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                s.m_RollOffFactor = 4.0f;
                break;
            case 3:
                p = GetVehicleAudioPosition(m_Entity);
                s.Initialise(bankSlot, sfx, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                s.m_RollOffFactor = 1.0f;
                s.m_Doppler = 0.4f;
                break;
            case 1:
                p = GetVehicleAudioPosition(m_Entity);
                s.Initialise(bankSlot, sfx, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                s.m_RollOffFactor = 6.0f;
                break;
            case 5:
                p = GetVehicleAudioPosition(m_Entity);
                s.Initialise(bankSlot, sfx, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                s.m_RollOffFactor = 4.5f;
                break;
            case 7:
                s.Initialise(bankSlot, sfx, this, up, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                s.m_RollOffFactor = 50.0f;
                break;
        }
        s.m_Volume = vol;
        s.m_Flags = 4;
        s.m_Speed = speed;
        m_EngineSounds[i].Sound = AESoundManager.RequestNewSound(&s);
    } else {
        cur->m_Volume = vol;
        cur = m_EngineSounds[i].Sound;
        cur->m_Speed = speed;
    }
}

// a helicopter-like engine (type +0x80 = 4..6?): one loop in slot 2, its volume from the rotor speed
// (+0x9c4) and its speed from the tilt (the matrix's z rows) and pedals, eased by 0.00533 a frame (+0x22c)
// 0x506430
void CAEVehicleAudioEntity::ProcessDummyRCPlane(tVehicleAudioParams* params) {
    float pedal = 0.0f;
    if (m_DummySlot == -1) {
        m_DummySlot = RequestBankSlot((unsigned short&)m_DummyEngineBank);
        if (m_DummySlot == -1)
            return;
    }
    if (!AEAudioHardware.IsSoundBankLoaded(m_DummyEngineBank, m_DummySlot)) {
        if (VehicleBankSlotHasBank(m_DummySlot, m_DummyEngineBank))
            return;
        m_DummySlot = RequestBankSlot((unsigned short&)m_DummyEngineBank);
        m_State = VEHICLE_ENGINE_OFF;
        return;
    }
    if (m_IsWreckedVehicle) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        return;
    }
    float rotor = ((CPlane*)params->Vehicle)->m_fPropSpeed / (double)0.34f;
    if (gVehicleAudioPlayerDriver && m_IsPlayerDriver)
        GetAccelAndBrake(params);
    else {
        params->ThisAccel = 0;
        params->ThisBrake = 0;
    }
    if (params->ThisAccel > 0)
        pedal = 0.1f;
    if (params->ThisBrake > 0)
        pedal = -0.05f;
    CVector up(0.0f, 0.0f, 1.0f);
    float upAlignment = DotProduct(params->Vehicle->m_matrix->up, up);
    float fz = (float)(upAlignment * -1.0);
    float rz = DotProduct(params->Vehicle->m_matrix->right, up);
    if (rz < 0.0f)
        rz = rz * -1.0;
    rotor = rotor > 1.0f ? 1.0f : rotor;
    float g;
    if (rotor < (double)0.2f)
        g = 0.0f;
    else
        g = (float)((rotor - (double)0.2f) / (double)0.8f);
    g = 0.2 < g ? g : 0.2;
    float vol = (float)(AudioLog10(g) * 20.0 + gPlayerPropellerBaseVolume);
    float speed = (float)(fz * (double)0.15f + 1.0 + rz * (double)0.1f + pedal);
    if (m_CurrentRotorFrequency < 0.0f)
        m_CurrentRotorFrequency = speed;
    double lim;
    if (m_CurrentRotorFrequency <= speed) {
        lim = m_CurrentRotorFrequency + 0.005333332344889641;
        if (lim > speed)
            lim = speed;
    } else {
        lim = m_CurrentRotorFrequency - 0.005333332344889641;
        if (lim < speed)
            lim = speed;
    }
    speed = (float)lim;
    m_CurrentRotorFrequency = speed;
    PlayAircraftSound(2, m_DummySlot, 0, vol, speed);
}

// as 0x506430 for the other engine: the rotor (+0x84c) / 0.22 and the nose-down tilt (1 - the at row's z)
// 0x5066d0
void CAEVehicleAudioEntity::ProcessDummyRCHeli(tVehicleAudioParams* params) {
    float pedal = 0.0f;
    if (m_DummySlot == -1) {
        m_DummySlot = RequestBankSlot((unsigned short&)m_DummyEngineBank);
        if (m_DummySlot == -1)
            return;
    }
    if (!AEAudioHardware.IsSoundBankLoaded(m_DummyEngineBank, m_DummySlot)) {
        if (VehicleBankSlotHasBank(m_DummySlot, m_DummyEngineBank))
            return;
        m_DummySlot = RequestBankSlot((unsigned short&)m_DummyEngineBank);
        m_State = VEHICLE_ENGINE_OFF;
        return;
    }
    if (m_IsWreckedVehicle) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        return;
    }
    float rotor = ((CAutomobile*)params->Vehicle)->m_wheelSpeed[1] / (double)0.22f;
    if (gVehicleAudioPlayerDriver && m_IsPlayerDriver)
        GetAccelAndBrake(params);
    else {
        params->ThisAccel = 0;
        params->ThisBrake = 0;
    }
    if (params->ThisAccel > 0)
        pedal = 0.1f;
    if (params->ThisBrake > 0)
        pedal = -0.05f;
    CVector up(0.0f, 0.0f, 1.0f);
    float az = DotProduct(params->Vehicle->m_matrix->at, up);
    float tilt = (float)((1.0f - az) * 0.5);
    // Keep the divide inside the min expression to preserve the original x87 rounding.
    tilt = tilt / gRotorTiltDivisor < 1.0f ? tilt / gRotorTiltDivisor : 1.0f;
    rotor = rotor > 1.0f ? 1.0f : rotor;
    float g;
    if (rotor < (double)0.2f)
        g = 0.0f;
    else
        g = (float)((rotor - (double)0.2f) / (double)0.8f);
    g = 0.2 < g ? g : 0.2;
    float vol = (float)(AudioLog10(g) * 20.0 + gRotorBaseVolume);
    float speed = (float)(g * (double)(1.0f - 0.8f) + (double)0.8f + tilt * (double)0.2f + pedal);
    if (m_CurrentRotorFrequency < 0.0f)
        m_CurrentRotorFrequency = speed;
    double lim;
    if (m_CurrentRotorFrequency <= speed) {
        lim = m_CurrentRotorFrequency + 0.005333332344889641;
        if (lim > speed)
            lim = speed;
    } else {
        lim = m_CurrentRotorFrequency - 0.005333332344889641;
        if (lim < speed)
            lim = speed;
    }
    speed = (float)lim;
    m_CurrentRotorFrequency = speed;
    PlayAircraftSound(2, m_DummySlot, 0, vol, speed);
}

// ---- the vehicle audio entity's per-frame sounds (audioV); params: see CAEVehicleAudioEntity
static inline void StopAndClearVehicleSound(CAESound*& s) {
    if (s) {
        s->SetFlags(4, 0);
        s->StopSound();
        s = 0;
    }
}

// stops everything and lets the vehicle go
// 0x507550
void CAEVehicleAudioEntity::Terminate() {
    if (!m_IsInitialised)
        return;
    for (int i = 0; i < 12; ++i)
        StopAndClearVehicleSound(m_EngineSounds[i].Sound);
    PlaySkidSound(-1, 1.0f, -100.0f);
    PlayTrainBrakeSound(-1, 1.0f, -100.0f);
    if (m_SurfaceSound) {
        m_SurfaceSound->SetFlags(4, 0);
        m_SurfaceSound->StopSound();
        m_SurfaceSound = 0;
        m_SurfaceSoundType = -1;
    }
    if (m_RoadNoiseSound) {
        m_RoadNoiseSound->SetFlags(4, 0);
        m_RoadNoiseSound->StopSound();
        m_RoadNoiseSound = 0;
        m_RoadNoiseSoundType = -1;
    }
    if (m_FlatTireSound) {
        m_FlatTireSound->SetFlags(4, 0);
        m_FlatTireSound->StopSound();
        m_FlatTireSound = 0;
        m_FlatTireSoundType = -1;
    }
    if (m_ReverseGearSound) {
        m_ReverseGearSound->SetFlags(4, 0);
        m_ReverseGearSound->StopSound();
        m_ReverseGearSound = 0;
        m_ReverseGearSoundType = -1;
    }
    if (m_HornSound) {
        m_HornSound->StopSoundAndForget();
        m_HornSound = 0;
    }
    if (m_SirenSound) {
        m_SirenSound->StopSoundAndForget();
        m_SirenSound = 0;
    }
    if (m_FastSirenSound) {
        m_FastSirenSound->StopSoundAndForget();
        m_FastSirenSound = 0;
    }
    if (m_IsPlayerDriver) {
        switch (m_AuSettings.RadioType) {
            case 0:
            case 2:
                AudioEngine.StopRadio(&m_AuSettings, 0);
                break;
            case 3:
                AudioEngine.StopRadio(&m_AuSettings, 0);
                break;
        }
    }
    if (m_DummySlot != -1) {
        if (VehicleBankSlotHasBank(m_DummySlot, m_DummyEngineBank))
            ReleaseVehicleBankSlot(m_DummySlot);
        m_DummySlot = -1;
    }
    m_Entity = 0;
    m_DummyEngineBank = -1;
    m_PlayerEngineBank = -1;
    m_State = VEHICLE_ENGINE_OFF;
    if (m_IsPlayerDriver) {
        m_IsPlayerDriver = 0;
        gVehicleAudioPlayerDriver = 0;
    } else {
        if (!m_IsPlayerPassenger)
            goto done;
        m_IsPlayerPassenger = 0;
    }
    gVehicleAudioSettingsForRadio = 0;
    gVehicleAudioRadioDriver = 0;
done:
    m_IsPlayerDriverAboutToExit = 0;
    m_IsInitialised = 0;
}

static inline void SetVehicleSoundSpeedAndVolume(CAESound* s, float speed, float vol) {
    if (s) {
        s->m_Speed = speed;
        s->m_Volume = vol;
    }
}
static __forceinline float IncreaseFadeRatio(float v, float d) {
    v = v + d;
    return v < 1.0f ? v : 1.0f;
}

// the engine state machine (+0xa9: 0 off, 1 gas off, 2 gas on, 10): cross-fades engine slots 1 / 2
// 0x508400
void CAEVehicleAudioEntity::ProcessDummyStateTransition(short state, float a, tVehicleAudioParams* params) {
#ifdef GTA_PORT
    // Port: the idle / rev cross-fades stepped 0.05 / 0.1 per frame, 5.5x faster at 165 fps (docs/fps S17). These
    // locals shadow the global steps below, scaled to a 30 fps frame (PortK() is exactly 1 at 30 fps or slower).
    const float gDummyIdleFadeInStep = ::gDummyIdleFadeInStep * PortK();
    const float gDummyRevFadeOutStep = ::gDummyRevFadeOutStep * PortK();
    const float gDummyRevFadeInStep = ::gDummyRevFadeInStep * PortK();
    const float gDummyIdleFadeOutStep = ::gDummyIdleFadeOutStep * PortK();
#endif
    (unsigned&)m_TimeLastServiced = gTimeMs;
    float v, sp;
    char cur = m_State;
    if (cur == 1) {
        if (state == 1) {
            m_State = VEHICLE_ENGINE_DUMMY_IDLE;
            m_FadeIn = 1.0f > m_FadeIn + gDummyIdleFadeInStep ? m_FadeIn + gDummyIdleFadeInStep : 1.0f;
            v = GetVolumeForDummyIdle(a, m_FadeIn);
            sp = GetFrequencyForDummyIdle(a, m_FadeIn);
            UpdateVehicleEngineSound(2, sp, v);
            m_FadeOut = 1.0f > m_FadeOut + gDummyRevFadeOutStep ? m_FadeOut + gDummyRevFadeOutStep : 1.0f;
            if (m_FadeOut < 0.99) {
                v = GetVolumeForDummyRev(a, m_FadeOut);
                sp = GetFrequencyForDummyRev(a, m_FadeOut);
                UpdateVehicleEngineSound(1, sp, v);
                return;
            }
        } else if (state == 2) {
            m_FadeOut = 0.0f;
            m_State = VEHICLE_ENGINE_DUMMY_CRUISE;
            v = GetVolumeForDummyIdle(a, 0.0f);
            sp = GetFrequencyForDummyIdle(a, m_FadeOut);
            UpdateVehicleEngineSound(2, sp, v);
            m_FadeIn = 0.0f;
            v = GetVolumeForDummyRev(a, 0.0f);
            sp = GetFrequencyForDummyRev(a, m_FadeIn);
            StartVehicleEngineSound(1, sp, v);
            return;
        } else {
            m_State = VEHICLE_ENGINE_OFF;
            CancelVehicleEngineSound(2);
        }
        CancelVehicleEngineSound(1);
        return;
    }
    if (cur == 2) {
        if (state == 1) {
            m_FadeOut = 0.0f;
            m_State = VEHICLE_ENGINE_DUMMY_IDLE;
            v = GetVolumeForDummyRev(a, 0.0f);
            sp = GetFrequencyForDummyRev(a, m_FadeOut);
            UpdateVehicleEngineSound(1, sp, v);
            m_FadeIn = 0.0f;
            v = GetVolumeForDummyIdle(a, 0.0f);
            sp = GetFrequencyForDummyIdle(a, m_FadeIn);
            StartVehicleEngineSound(2, sp, v);
            return;
        }
        if (state == 2) {
            m_State = VEHICLE_ENGINE_DUMMY_CRUISE;
            m_FadeIn = 1.0f > m_FadeIn + gDummyRevFadeInStep ? m_FadeIn + gDummyRevFadeInStep : 1.0f;
            v = GetVolumeForDummyRev(a, m_FadeIn);
            sp = GetFrequencyForDummyRev(a, m_FadeIn);
            UpdateVehicleEngineSound(1, sp, v);
            m_FadeOut = 1.0f > m_FadeOut + gDummyIdleFadeOutStep ? m_FadeOut + gDummyIdleFadeOutStep : 1.0f;
            if (m_FadeOut < 0.99) {
                if (0.65 < m_FadeOut && m_FadeOut < 0.75f)
                    params->Vehicle->m_vehicleFlagBytes[3] |= 0x20;
                v = GetVolumeForDummyIdle(a, m_FadeOut);
                sp = GetFrequencyForDummyIdle(a, m_FadeOut);
                UpdateVehicleEngineSound(2, sp, v);
                return;
            }
            CancelVehicleEngineSound(2);
            return;
        }
        m_State = VEHICLE_ENGINE_OFF;
        CancelVehicleEngineSound(1);
        CancelVehicleEngineSound(2);
        return;
    }
    if (cur == 0 || cur == 10) {
        if (state == 1) {
            if (cur == 0)
                AddAudioEvent(0x67, 0.0f);
            m_FadeOut = 1.0f;
            m_FadeIn = 1.0f;
            m_State = VEHICLE_ENGINE_DUMMY_IDLE;
            v = GetVolumeForDummyIdle(a, 1.0f);
            sp = GetFrequencyForDummyIdle(a, 1.0f);
            StartVehicleEngineSound(2, sp, v);
            return;
        }
        if (state == 2) {
            if (cur == 0)
                AddAudioEvent(0x67, 0.0f);
            m_FadeOut = 1.0f;
            m_FadeIn = 1.0f;
            m_State = VEHICLE_ENGINE_DUMMY_CRUISE;
            v = GetVolumeForDummyRev(a, 1.0f);
            sp = GetFrequencyForDummyRev(a, 1.0f);
            StartVehicleEngineSound(1, sp, v);
            return;
        }
    }
    m_State = VEHICLE_ENGINE_OFF;
}

// the horn and sirens
// 0x50be90
void CAEVehicleAudioEntity::ProcessVehicleSirenAlarmHorn(tVehicleAudioParams* params) {
    char horn = 0, siren = 0, siren2 = 0;
    GetSirenState(&siren, &siren2, params);
    if (!siren) {
        CVehicle* v = params->Vehicle;
        unsigned short h = v->m_nAlarmState;
        if (h == 0 || h == 0xffff || (v->m_typeStatus & 0xf8) == 0x28)
            GetHornState(&horn, params);
        else {
            unsigned now = gTimeMs;
            if (now > v->m_hornTimer)
                v->m_hornTimer = (now + 750);
            horn = params->Vehicle->m_hornTimer < now + 375;
        }
    }
    PlayHornOrSiren(horn, siren, siren2, params);
    m_IsHornOn = horn;
    m_IsSirenOn = siren;
    m_IsFastSirenOn = siren2;
}

// the engine of an ordinary car: picks the state for 0x508400 from the gas pedal
// 0x50d070
void CAEVehicleAudioEntity::ProcessDummyVehicleEngine(tVehicleAudioParams* params) {
    if (m_DummySlot == -1) {
        m_DummySlot = RequestBankSlot(m_DummyEngineBank);
        if (m_DummySlot == -1)
            return;
    }
    if (!AEAudioHardware.IsSoundBankLoaded(m_DummyEngineBank, m_DummySlot)) {
        if (VehicleBankSlotHasBank(m_DummySlot, m_DummyEngineBank))
            return;
        m_DummySlot = RequestBankSlot(m_DummyEngineBank);
        m_State = VEHICLE_ENGINE_OFF;
        return;
    }
    float gas;
    short state;
    if (params->Vehicle->m_vehicleFlagBytes[0] & 0x10) {
        if (params->Transmission) {
            float ratio = params->Speed / params->Transmission->m_MaxVelocity;
            float magnitude = (float)fabs((double)ratio);
            float minimum = 1.0f < magnitude ? 1.0f : magnitude;
            if (0.0 > minimum)
                gas = 0.0f;
            else
                gas = 1.0f < magnitude ? 1.0f : magnitude;
        } else
            gas = 0.0f;
        if ((((CVehicle*)m_Entity)->m_typeStatus & 0xf8) == 0x20)
            gas = 0.0f;
        switch (m_State) {
            case VEHICLE_ENGINE_OFF:
            case VEHICLE_ENGINE_DUMMY_IDLE:
            case VEHICLE_ENGINE_RESTART_AFTER_EXIT:
                if (gas < gDummyIdleToRevGasThreshold)
                    state = 1;
                else
                    state = 2;
                break;
            case VEHICLE_ENGINE_DUMMY_CRUISE:
                if (gas < gDummyRevToIdleGasThreshold)
                    state = 1;
                else
                    state = 2;
                break;
            default:
                state = 0;
                break;
        }
    } else {
        gas = 0.0f;
        state = 0;
    }
    ProcessDummyStateTransition(state, gas, params);
}

// builds the per-frame params block and runs the sounds of the vehicle's audio type (+0x80)
static inline void InitVehicleAudioParams(tVehicleAudioParams* params) {
    params->SpecificVehicleType = -1;
    params->BaseVehicleType = -1;
    params->IsDistCalculated = 0;
    params->DistSq = 0.0f;
    params->Vehicle = 0;
    params->Transmission = 0;
    params->ModelIndexMinusOffset = 0;
    params->Speed = 0.0f;
    params->ThisAccel = 0;
    params->ThisBrake = 0;
    params->AbsSpeed = 0.0f;
    params->SpeedRatio = 0.0f;
    params->GasPedalAudioRevs = 0;
    params->PrevSpeed = 0.0f;
    params->RealGear = 0;
    params->IsHandbrakeOn = 0;
    params->RealRevsRatio = 0.0f;
    params->WheelSpin = 0.0f;
}

// 0x50da40
void CAEVehicleAudioEntity::ProcessVehicle(CVehicle* veh) {
    tVehicleAudioParams params;
    // sic: retail leaves ZOverSpeed, NumGears, the contact-wheel counts and WheelState uninitialized.
    CVehicle* v = veh;
    InitVehicleAudioParams(&params);
    params.Vehicle = veh;
    if (params.Vehicle->m_pHandling)
        params.Transmission = &params.Vehicle->m_pHandling->m_transmissionData;
    else
        params.Transmission = 0;
    params.ModelIndexMinusOffset = params.Vehicle->m_modelIndex - 400;
    if ((params.Vehicle->m_typeStatus & 0xf8) == 0x10)
        params.Speed = (float)(params.Vehicle->m_autoPilot.m_speed / 50.0);
    else {
        CMatrix* m = params.Vehicle->m_matrix;
        params.Speed = DotProduct(params.Vehicle->m_vecMoveSpeed, m->up);
    }
    params.BaseVehicleType = params.Vehicle->m_nVehicleType;
    params.SpecificVehicleType = params.Vehicle->m_nVehicleSubType;
    switch (m_AuSettings.VehicleAudioType) {
        case 9:
            ProcessSpecialVehicle(&params);
            break;
        case 3:
            ProcessBoatEngine(&params);
            ProcessRainOnVehicle(&params);
            ProcessBoatMovingOverWater(&params);
            break;
        case 8:
            ProcessTrainTrackSound(&params);
            // The driver predicate precedes both train-engine callback paths.
            if (m_IsPlayerDriver) {
                ProcessDummyTrainEngine(&params);
                ProcessPlayerTrainBrakes(&params);
            } else {
                ProcessDummyTrainEngine(&params);
            }
            break;
        case 1:
            if (m_IsWreckedVehicle != 1) {
                UpdateGasPedalAudio(v, params.BaseVehicleType);
                ProcessVehicleRoadNoise(&params);
                if (((params.Vehicle->m_typeStatus & 0xf8) != 0x10))
                    ProcessVehicleSkidding(&params);
                ProcessVehicleSirenAlarmHorn(&params);
                if (m_IsPlayerDriver)
                    ProcessPlayerVehicleEngine(&params);
                else
                    ProcessDummyVehicleEngine(&params);
                if (((params.Vehicle->m_typeStatus & 0xf8) != 0x10))
                    ProcessEngineDamage(&params);
                if (((params.Vehicle->m_typeStatus & 0xf8) != 0x10))
                    ProcessVehicleFlatTyre(&params);
                ProcessRainOnVehicle(&params);
                ((CBike*)v)->m_PrevSpeed = params.Speed;
            }
            break;
        case 2:
            if (m_IsWreckedVehicle != 1) {
                UpdateGasPedalAudio(v, params.BaseVehicleType);
                ProcessVehicleSkidding(&params);
                ProcessVehicleSirenAlarmHorn(&params);
                if (m_IsPlayerDriver) {
                    ProcessPlayerBicycle(&params);
                    ((CBike*)v)->m_PrevSpeed = params.Speed;
                    return;
                } else {
                    ProcessDummyBicycle(&params);
                    ((CBike*)v)->m_PrevSpeed = params.Speed;
                    return;
                }
            }
            break;
        case 5:
            UpdateGasPedalAudio(v, params.BaseVehicleType);
            ProcessAircraft(&params);
            ProcessRainOnVehicle(&params);
            ProcessMovingParts(&params);
            break;
        case 4:
            UpdateGasPedalAudio(v, params.BaseVehicleType);
            ProcessAircraft(&params);
            ProcessRainOnVehicle(&params);
            break;
        case 6:
            ProcessAircraft(&params);
            ProcessRainOnVehicle(&params);
            ProcessBoatMovingOverWater(&params);
            break;
        case 0:
            UpdateGasPedalAudio(v, params.BaseVehicleType);
            if (m_IsWreckedVehicle != 1) {
                ProcessVehicleRoadNoise(&params);
                if (m_IsPlayerDriver)
                    ProcessReverseGear(&params);
                if (((params.Vehicle->m_typeStatus & 0xf8) != 0x10))
                    ProcessVehicleSkidding(&params);
                if (((params.Vehicle->m_typeStatus & 0xf8) != 0x10))
                    ProcessVehicleFlatTyre(&params);
                ProcessVehicleSirenAlarmHorn(&params);
                if (m_IsPlayerDriver)
                    ProcessPlayerVehicleEngine(&params);
                else
                    ProcessDummyVehicleEngine(&params);
                if (((params.Vehicle->m_typeStatus & 0xf8) != 0x10))
                    ProcessEngineDamage(&params);
                ProcessRainOnVehicle(&params);
                if (params.Vehicle->m_nVehicleType == 0)
                    ProcessNitro(&params);
                ProcessMovingParts(&params);
                if (params.Vehicle->m_modelIndex == 0x214)
                    ProcessPlayerCombine(&params);
                ((CAutomobile*)v)->m_PrevSpeed = params.Speed;
            }
            break;

    }
}

// the per-frame service: player / driver bookkeeping (+0xa5 the player's vehicle, +0xa6 a ped's),
// the wreck state (+0xa8), then the sounds
// 0x50de40
void CAEVehicleAudioEntity::Service() {
    if (!m_IsInitialised)
        return;
    CVehicle* vehicle = (CVehicle*)m_Entity;
    if (m_IsPlayerDriver && gVehicleAudioPlayerDriver && !m_IsPlayerDriverAboutToExit &&
        (gVehicleAudioPlayerDriver->m_pedState == 0x3f || !gVehicleAudioPlayerDriver->IsAlive()))
        PlayerAboutToExitVehicleAsDriver();
    bool isWrecked = (((CVehicle*)m_Entity)->m_typeStatus & 0xf8) == 0x28;
    if (isWrecked && !m_IsWreckedVehicle)
        JustWreckedVehicle();
    m_IsWreckedVehicle = isWrecked;
    bool isPlayerDriver;
    if (vehicle->m_driver && vehicle->m_driver->IsPlayer())
        isPlayerDriver = true;
    else
        isPlayerDriver = false;
    bool isPlayerVehicle = FindVehicleOfPlayer() == m_Entity;
    bool isPlayerPassenger = isPlayerVehicle && !isPlayerDriver;
    if (isPlayerDriver) {
        if (!m_IsPlayerDriver)
            JustGotInVehicleAsDriver();
    }
    if (!isPlayerDriver && m_IsPlayerDriver)
        JustGotOutOfVehicleAsDriver();
    if ((isPlayerPassenger && !m_IsPlayerPassenger && !m_IsPlayerDriver) ||
        (isPlayerDriver && !m_IsPlayerDriver && !m_IsPlayerPassenger))
        TurnOnRadioForVehicle();
    if (!isPlayerDriver && !isPlayerVehicle && (m_IsPlayerDriver || m_IsPlayerPassenger))
        TurnOffRadioForVehicle();
    m_IsPlayerDriver = isPlayerDriver;
    m_IsPlayerPassenger = isPlayerPassenger;
    ProcessVehicle((CVehicle*)m_Entity);
}

// Aircraft playback helpers.

// a vehicle's alarm-like loop (+0x428 bit 4): bank slot 0x13 sfx 0x11 in engine slot 3, louder with
// +0x5a4; everything stops when the bit is clear
// 0x50b3e0
void CAEVehicleAudioEntity::ProcessDummySeaPlane(tVehicleAudioParams* params) {
    CMatrix unused; // sic: an unused local matrix (its dtor runs)
    if (!(params->Vehicle->m_vehicleFlagBytes[0] & 0x10)) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
    } else if (AEAudioHardware.IsSoundBankLoaded(0x8a, 0x13)) {
        CBoat* boat = (CBoat*)params->Vehicle;
        float f = boat->m_EngineSpeed / (double)0.22f;
        f = f > 1.0f ? 1.0f : f;
        if (f < (double)0.2f)
            f = 0.0f;
        else
            f = (float)((f - (double)0.2f) / (double)0.8f);
        f = 0.2 < f ? f : 0.2;
        float volume = (float)(AudioLog10(f) * 20.0 + 8.0);
        PlayAircraftSound(3, 0x13, 0x11, volume, 1.0f);
    }
}

// the vehicle's bank (+0xdc) in its slot (+0xe0): false (and a new slot asked for) when not loaded
// unless the slot still holds it (the same inlined steps as in AEVehicleAudioEntity.cpp)
static __forceinline bool IsEngineBankReady(CAEVehicleAudioEntity* self) {
    short& slot = self->m_DummySlot;
    if (slot == -1) {
        slot = CAEVehicleAudioEntity::RequestBankSlot((unsigned short&)self->m_DummyEngineBank);
        if (slot == -1)
            return false;
    }
    if (AEAudioHardware.IsSoundBankLoaded(self->m_DummyEngineBank, slot))
        return true;
    unsigned short i = (unsigned short)(slot - 7);
    if (i <= 9 && gVehicleAudioBankSlots[(short)i].BankID == self->m_DummyEngineBank)
        return false;
    slot = CAEVehicleAudioEntity::RequestBankSlot((unsigned short&)self->m_DummyEngineBank);
    self->m_State = VEHICLE_ENGINE_OFF;
    return false;
}

// a simple engine (a boat-like type): one loop in slot 2 whose volume / pitch follow the speed
// along the transmission's top speed (+0x58)
// 0x50c9b0
void CAEVehicleAudioEntity::ProcessDummyRCCar(tVehicleAudioParams* params) {
    // IsEngineBankReady, inlined here as in the original (the static helper is not inlined by MSVC)
    if (m_DummySlot == -1) {
        m_DummySlot = RequestBankSlot((unsigned short&)m_DummyEngineBank);
        if (m_DummySlot == -1)
            return;
    }
    if (!AEAudioHardware.IsSoundBankLoaded(m_DummyEngineBank, m_DummySlot)) {
        if (VehicleBankSlotHasBank(m_DummySlot, m_DummyEngineBank))
            return;
        m_DummySlot = RequestBankSlot((unsigned short&)m_DummyEngineBank);
        m_State = VEHICLE_ENGINE_OFF;
        return;
    }
    if (m_IsWreckedVehicle) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        return;
    }
    float quotient = params->Speed / params->Transmission->m_MaxVelocity;
    float x = fabs((double)quotient);
    float c = 1.0f < x ? 1.0f : x;
    float clamped = 0.0 > c ? 0.0f : (1.0f < x ? 1.0f : x);
    float vol = GetPiecewiseLinear(clamped, 4, gDummyRCCarVolumeCurve);
    float speed = GetPiecewiseLinear(clamped, 4, gDummyRCCarSpeedCurve);
    UpdateGenericVehicleSound(2, m_DummySlot, m_DummyEngineBank, 0, speed, vol, 1.0f);
}

static inline CVector* GetAircraftAudioPosition(CEntity* v) {
    return v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement;
}

// the four-loop engine of models 0x207 / 0x208 / 0x241 / 0x250 (bank slot 0x13 sfx 10, 0xb, 0x1a, 0xe in
// engine slots 2, 4, 5, 7): front / back loudness by the camera's side of the vehicle, the speed from
// the tilt and the pedals, eased by 0.00533 a frame (+0x22c); +0x230 the rev loop's volume
// 0x50b510
void CAEVehicleAudioEntity::ProcessGenericJet(bool on, tVehicleAudioParams* params, float rev, float gas, float brake, float extraVol,
                                              float speedMul) {
    CMatrix cam;
    if (!AEAudioHardware.IsSoundBankLoaded(0x8a, 0x13))
        return;
    float base1, base2, base3, vol4;
    switch (((CEntity*)params->Vehicle)->m_modelIndex) {
        case 0x207:
            base1 = gShamalJetFrontVolume;
            base2 = gShamalJetRearVolume;
            base3 = gShamalJetRevVolume;
            vol4 = gShamalJetExtraVolume;
            break;
        case 0x208:
            base1 = gHydraJetFrontVolume;
            base2 = gHydraJetRearVolume;
            base3 = gHydraJetRevVolume;
            vol4 = gHydraJetExtraVolume;
            break;
        case 0x241:
            base1 = gAt400JetFrontVolume;
            base2 = gAt400JetRearVolume;
            base3 = gAt400JetRevVolume;
            vol4 = gAt400JetExtraVolume;
            break;
        case 0x250:
            base1 = gAndromadaJetFrontVolume;
            base2 = gAndromadaJetRearVolume;
            base3 = gAndromadaJetRevVolume;
            vol4 = gAndromadaJetExtraVolume;
            break;
        default: on = false; break;
    }
    if (!on) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        return;
    }
    cam = gCamera.m_cameraMatrix;
    {
        CVector* cp = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
        CVector* vp = GetAircraftAudioPosition(m_Entity);
        float dx = vp->x - cp->x;
        float dy = vp->y - cp->y;
        float dz = vp->z - cp->z;
        // Assignment keeps the original intermediate vector and float rounding stages.
        CVector d;
        d = CVector(dx, dy, dz);
        d.Normalise();
        // The early initialization retains the retail x87 operand order.
        float rearFacing = 0.0f;
        CMatrix* matrix = params->Vehicle->m_matrix;
        float side = matrix->up.x * d.x + matrix->up.y * d.y + matrix->up.z * d.z;
        CVector up(0.0f, 0.0f, 1.0f);
        float upAlignment = DotProduct(matrix->up, up);
        float fz = (float)(upAlignment * -1.0);
        float rz = DotProduct(matrix->right, up);
        if (rz < 0.0f)
            rz = (float)(rz * -1.0);
        rearFacing = (float)((side + 1.0f) * 0.5);
        float pedals = (float)(gas * (double)0.1f + 0.0f);
        pedals = (float)(pedals - brake * (double)0.05f);
        float v1 = (float)(AudioLog10((1.0f - gAircraftRearVolumeFactor * rearFacing) * rev) * 20.0 + base1);
        float v2 = (float)(AudioLog10((float)((rearFacing * 0.5 + 0.5) * rev)) * 20.0 + base2);
        if (gas > 0.0f)
            m_CurrentDummyEngineVolume = base3;
        else
            m_CurrentDummyEngineVolume = m_CurrentDummyEngineVolume - 1.0;
        float v3 = (float)(AudioLog10(rev) * 20.0 + m_CurrentDummyEngineVolume);
        float speed = (float)(fz * (double)0.15f + 1.0 + rz * (double)0.1f + pedals);
        speed = speed * speedMul;
        if (m_CurrentRotorFrequency < 0.0f)
            m_CurrentRotorFrequency = speed;
        double lim;
        if (m_CurrentRotorFrequency <= speed) {
            lim = m_CurrentRotorFrequency + 0.005333332344889641;
            if (lim > speed)
                lim = speed;
        } else {
            lim = m_CurrentRotorFrequency - 0.005333332344889641;
            if (lim < speed)
                lim = speed;
        }
        speed = (float)lim;
        m_CurrentRotorFrequency = speed;
        PlayAircraftSound(2, 0x13, 10, v1, speed);
        PlayAircraftSound(4, 0x13, 0xb, v2, speed);
        PlayAircraftSound(5, 0x13, 0x1a, v3 + extraVol, 1.0f);
        PlayAircraftSound(7, 0x13, 0xe, vol4, 1.0f);
    }
}

// the plane engine: the pedals (0..255) and the propeller speed (+0x9c4) drive 0x50b510
// 0x50d550
void CAEVehicleAudioEntity::ProcessDummyJet(tVehicleAudioParams* params) {
    bool prop = params->Vehicle->m_autoPilot.m_vehicleRecordingId >= 0;
    short gas = (short)(params->Vehicle->m_gasPedal * 255.0);
    short brake = (short)(params->Vehicle->m_brakePedal * 255.0);
    short m = gas > brake ? gas : brake;
    float x = (float)(m / 255.0);
    if (0.0 > (1.0f < x ? 1.0f : x))
        x = 0.0f;
    else
        x = 1.0f < x ? 1.0f : x;
    float f;
    if (!prop)
        f = (float)(((CPlane*)params->Vehicle)->m_fPropSpeed / (double)0.34f);
    else
        f = (float)(x * (double)0.3f + (double)0.7f);
    if (f > 1.0f)
        f = 1.0f;
    if (f < (double)0.2f)
        f = 0.0f;
    else
        f = (float)((f - (double)0.2f) / (double)0.8f);
    ProcessGenericJet((params->Vehicle->m_vehicleFlagBytes[0] & 0x10) || prop, params, f, (float)(gas / 255.0), (float)(brake / 255.0), 0.0f, 1.0f);
}

// a slot-1 loop (the bank's sfx 0) for a moving vehicle (+0x428 bit 4) by its speed along the top
// speed; silent when parked (status 4 << 3) or slower than 0.05
// 0x50ce50
void CAEVehicleAudioEntity::ProcessDummyGolfCart(tVehicleAudioParams* params) {
    // IsEngineBankReady, inlined here as in the original
    if (m_DummySlot == -1) {
        m_DummySlot = RequestBankSlot((unsigned short&)m_DummyEngineBank);
        if (m_DummySlot == -1)
            return;
    }
    if (!AEAudioHardware.IsSoundBankLoaded(m_DummyEngineBank, m_DummySlot)) {
        if (VehicleBankSlotHasBank(m_DummySlot, m_DummyEngineBank))
            return;
        m_DummySlot = RequestBankSlot((unsigned short&)m_DummyEngineBank);
        m_State = VEHICLE_ENGINE_OFF;
        return;
    }
    if (!(params->Vehicle->m_vehicleFlagBytes[0] & 0x10) || m_IsWreckedVehicle) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        return;
    }
    float speedRatio;
    if (params->Transmission) {
        float ratio = params->Speed / params->Transmission->m_MaxVelocity;
        // Keep the quotient and the absolute-value result rounded separately.
        float magnitude = (float)fabs((double)ratio);
        float cappedMagnitude = 1.0f < magnitude ? 1.0f : magnitude;
        if (0.0 > cappedMagnitude)
            speedRatio = 0.0f;
        else
            speedRatio = 1.0f < magnitude ? 1.0f : magnitude;
    } else
        speedRatio = 0.0f;
    if ((m_Entity->m_typeStatus & 0xf8) == 0x20)
        speedRatio = 0.0f;
    if (speedRatio < 0.05) {
        CAESound*& s = m_EngineSounds[1].Sound; // StopAndClearVehicleSound, inlined as in the original
        if (s) {
            s->SetFlags(4, 0);
            s->StopSound();
            s = 0;
        }
        return;
    }
    float volumeRatio = GetPiecewiseLinear(speedRatio, 4, gDummyGolfCartVolumeCurve);
    float vol = (float)(AudioLog10(volumeRatio) * 20.0 + gDummyGolfCartMaxVolume);
    float speed = gDummyGolfCartSpeedRange * speedRatio + gDummyGolfCartMinSpeed;
    UpdateGenericVehicleSound(1, m_DummySlot, m_DummyEngineBank, 0, speed, vol, 2.0f);
}

// float min / max helpers (inlined arguments are stored through temporaries, as in the original)

// a rotor engine (slot 1): volume from the rotor speed (+0x9c4), pitch also from the blade turn
// (+0x988) and pad 0's pedals when the player drives, eased by 0.00533 a frame (+0x22c)
// 0x50cb40
void CAEVehicleAudioEntity::ProcessDummyHovercraft(tVehicleAudioParams* params) {
    CPad* pad = CPad::GetPad(0);
    // IsEngineBankReady, inlined here as in the original
    if (m_DummySlot == -1) {
        m_DummySlot = RequestBankSlot((unsigned short&)m_DummyEngineBank);
        if (m_DummySlot == -1)
            return;
    }
    if (!AEAudioHardware.IsSoundBankLoaded(m_DummyEngineBank, m_DummySlot)) {
        if (VehicleBankSlotHasBank(m_DummySlot, m_DummyEngineBank))
            return;
        m_DummySlot = RequestBankSlot((unsigned short&)m_DummyEngineBank);
        m_State = VEHICLE_ENGINE_OFF;
        return;
    }
    CVehicle* v = params->Vehicle;
    if (!(v->m_vehicleFlagBytes[0] & 0x10) || m_IsWreckedVehicle) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        return;
    }
#define TURN_ABS (((CPlane*)v)->m_fLeftRightSkid / 1.5 < 0.0 ? -(((CPlane*)v)->m_fLeftRightSkid / 1.5) : ((CPlane*)v)->m_fLeftRightSkid / 1.5)
#define TURN_MIN (1.0 < TURN_ABS ? 1.0 : TURN_ABS)
    float turn = (float)(0.0 > TURN_MIN ? 0.0 : TURN_MIN);
#undef TURN_MIN
#undef TURN_ABS
    float pedal; // sic: uninitialised in the original when neither pedal is pressed (it shares the dead vehicle
    // pointer's slot)
    short gas, brake;
    if ((v->m_typeStatus & 0xf8) == 0) {
        if (params->Speed < 0.001f) {
            brake = 0;
            gas = (short)(pad->GetAccelerate() - pad->GetBrake());
        } else {
            brake = pad->GetBrake();
            gas = pad->GetAccelerate();
        }
    } else {
        // sic: uninitialised in the original: gas and brake read the dead argument slot
        ;
    }
    if (gas > 0)
        pedal = 0.1f;
    if (brake > 0)
        pedal = -0.05f;
    float r = (float)(((CPlane*)v)->m_fPropSpeed / 0.3400000035762787);
    r = 0.0f > (1.0f < r ? 1.0f : r) ? 0.0f : (1.0f < r ? 1.0f : r);
    float vol = gHovercraftVolumeRange * r + gHovercraftBaseVolume;
    float speed = r * gHovercraftSpeedRange + gHovercraftBaseSpeed + gHovercraftTurnSpeedFactor * turn + pedal;
    if (m_CurrentRotorFrequency < 0.0f)
        m_CurrentRotorFrequency = speed;
    // Match the original rounding point: ease in double precision, then store the final float.
    double lim;
    if (m_CurrentRotorFrequency <= speed) {
        lim = m_CurrentRotorFrequency + 0.005333332344889641;
        if (lim > speed)
            lim = speed;
    } else {
        lim = m_CurrentRotorFrequency - 0.005333332344889641;
        if (lim < speed)
            lim = speed;
    }
    speed = (float)lim;
    m_CurrentRotorFrequency = speed;
    UpdateGenericVehicleSound(1, m_DummySlot, m_DummyEngineBank, 0, speed, vol, 3.5f);
}

// the plane engine with a sputter (+0xbc on / off, switched at +0xb8 for a random time) by the height
// (+0x4c0) band, through 0x50b510
// 0x50d220
void CAEVehicleAudioEntity::ProcessPlayerJet(tVehicleAudioParams* params) {
    if (!AEAudioHardware.IsSoundBankLoaded(0x8a, 0x13))
        return;
    bool prop = params->Vehicle->m_autoPilot.m_vehicleRecordingId >= 0;
    if (!prop)
        GetAccelAndBrake(params);
    else {
        params->ThisAccel = 0;
        params->ThisBrake = 0;
    }
    short m = params->ThisAccel > params->ThisBrake ? params->ThisAccel : params->ThisBrake;
    float x = (float)(m / 255.0);
    x = 0.0 > (1.0f < x ? 1.0f : x) ? 0.0f : (1.0f < x ? 1.0f : x);
    float f;
    if (!prop)
        f = (float)(((CPlane*)params->Vehicle)->m_fPropSpeed / (double)0.34f);
    else
        f = (float)(x * (double)0.3f + (double)0.7f);
    if (f > 1.0f)
        f = 1.0f;
    float rev;
    if (f < (double)0.2f)
        rev = 0.0f;
    else
        rev = (float)((f - (double)0.2f) / (double)0.8f);
    rev = (float)(0.2 > rev ? 0.2 : rev);
    if (m_DoCountStalls)
        m_StalledCount = gAircraftStallCountReset;
    float extraVol = 0.0f;
    float speedMul = 1.0f;
    if (params->Vehicle->m_fHealth < 650.0f) {
        if (params->Vehicle->m_fHealth < 250.0) {
            speedMul = gAircraftCriticalDamageSpeedFactor;
            extraVol = gAircraftCriticalDamageVolumeOffset;
        } else if (params->Vehicle->m_fHealth < 390.0f) {
            speedMul = gAircraftSevereDamageSpeedFactor;
            extraVol = gAircraftSevereDamageVolumeOffset;
        } else if (params->Vehicle->m_fHealth < 460.0) {
            speedMul = gAircraftModerateDamageSpeedFactor;
            extraVol = gAircraftModerateDamageVolumeOffset;
        } else {
            speedMul = gAircraftLightDamageSpeedFactor;
            extraVol = gAircraftLightDamageVolumeOffset;
        }
        if (gTimeMs > m_SwapStalledTime) {
            if (m_IsSilentStalled) {
                m_IsSilentStalled = 0;
                bool s = RandomBool(gAircraftAudibleStallShortChance);
                unsigned now = gTimeMs;
                if (s)
                    m_SwapStalledTime = now + RandomTrackIndex(gAircraftAudibleStallShortMinMs, gAircraftAudibleStallShortMaxMs);
                else
                    m_SwapStalledTime = now + RandomTrackIndex(gAircraftAudibleStallLongMinMs, gAircraftAudibleStallLongMaxMs);
            } else {
                m_IsSilentStalled = 1;
                bool s = RandomBool(gAircraftSilentStallShortChance);
                unsigned now = gTimeMs;
                if (s)
                    m_SwapStalledTime = now + RandomTrackIndex(gAircraftSilentStallShortMinMs, gAircraftSilentStallShortMaxMs);
                else
                    m_SwapStalledTime = now + RandomTrackIndex(gAircraftSilentStallLongMinMs, gAircraftSilentStallLongMaxMs);
            }
        }
        int n = m_StalledCount - 1;
        m_StalledCount = n < 0 ? 0 : n;
        if (!m_IsSilentStalled)
            extraVol = 0.0f;
    }
    ProcessGenericJet((params->Vehicle->m_vehicleFlagBytes[0] >> 4) & 1, params, rev, (float)(params->ThisAccel / 255.0),
                      (float)(params->ThisBrake / 255.0), extraVol, speedMul);
}

// the plane-with-sputter engine on bank 0x28 (+0xde in slot 0x28) and bank slot 0x13: front / back loops
// (slots 2 / 4), the rev loop (3) and a distant drone (1) by the camera's distance; the sputter as 0x50d220
// the sputter timer of the plane engines (inlined in each of them): +0xbc flips when +0xb8 passes,
// the next switch after a random time from the on / off ranges; +0xb4 counts down
static __forceinline void UpdateAircraftStallState(CAEVehicleAudioEntity* self) {
    if (gTimeMs > self->m_SwapStalledTime) {
        int lo, hi;
        if (self->m_IsSilentStalled) {
            self->m_IsSilentStalled = 0;
            if (RandomBool(gAircraftAudibleStallShortChance)) {
                lo = gAircraftAudibleStallShortMinMs;
                hi = gAircraftAudibleStallShortMaxMs;
            } else {
                lo = gAircraftAudibleStallLongMinMs;
                hi = gAircraftAudibleStallLongMaxMs;
            }
        } else {
            self->m_IsSilentStalled = 1;
            if (RandomBool(gAircraftSilentStallShortChance)) {
                lo = gAircraftSilentStallShortMinMs;
                hi = gAircraftSilentStallShortMaxMs;
            } else {
                lo = gAircraftSilentStallLongMinMs;
                hi = gAircraftSilentStallLongMaxMs;
            }
        }
        unsigned now = gTimeMs;
        self->m_SwapStalledTime = RandomTrackIndex(lo, hi) + now;
    }
    int n = self->m_StalledCount - 1;
    self->m_StalledCount = n < 0 ? 0 : n;
}

// speed eased toward by at most 0.00533 a frame (cur < 0: jumps there), inlined in each engine
static __forceinline float EaseEngineFrequency(float& cur, float speed) {
    if (cur < 0.0f)
        cur = speed;
    double s = speed;
    if (cur <= speed) {
        if (cur + 0.005333332344889641 <= s)
            s = cur + 0.005333332344889641;
    } else {
        double lo = cur - 0.005333332344889641;
        s = lo < s ? s : lo;
    }
    speed = (float)s;
    cur = speed;
    return speed;
}

// the camera's distance to the vehicle (inlined in the plane engines)
static __forceinline float GetVehicleDistanceFromCamera(CEntity*& veh) {
    CVector* cp = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    CVector* vp = veh->m_matrix ? &veh->m_matrix->pos : veh->m_placement.GetPos();
    float dx = vp->x - cp->x, dy = vp->y - cp->y, dz = vp->z - cp->z;
    return sqrt(dx * dx + dy * dy + dz * dz);
}

// 0x508d40
void CAEVehicleAudioEntity::ProcessPlayerProp(tVehicleAudioParams* params) {
    CMatrix cam;
    if (!AEAudioHardware.IsSoundBankLoaded(m_PlayerEngineBank, 0x28))
        return;
    if (!AEAudioHardware.IsSoundBankLoaded(0x8a, 0x13))
        return;
    if (!(params->Vehicle->m_vehicleFlagBytes[0] & 0x10)) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        return;
    }
    CVehicle* v = params->Vehicle;
    float x = (float)(((CPlane*)v)->m_fPropSpeed / 0.3400000035762787);
    float min = 1.0f < x ? 1.0f : x;
    x = 0.0 > min ? 0.0f : (1.0f < x ? 1.0f : x);
    float rev = GetPiecewiseLinear(x, 3, gPropellerRevCurve);
    GetAccelAndBrake(params);
    cam = gCamera.m_cameraMatrix;
    CVector* cp = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    CVector* vp = GetAircraftAudioPosition(m_Entity);
    CVector d;
    d = CVector(vp->x - cp->x, vp->y - cp->y, vp->z - cp->z);
    d.Normalise();
    CMatrix* matrix = params->Vehicle->m_matrix;
    float side = DotProduct(d, matrix->up);
    CVector up(0.0f, 0.0f, 1.0f);
    float fz = (float)(DotProduct(matrix->up, up) * -1.0);
    float rz = DotProduct(matrix->right, up);
    if (rz < 0.0f)
        rz = (float)(rz * -1.0);
    float back = (float)((side + 1.0f) * 0.5);
    float pedal = (float)((float)(params->ThisAccel / 255.0 * 0.10000000149011612 + 0.0f) - params->ThisBrake / 255.0 * 0.05000000074505806);
    float v1 = (float)(AudioLog10((1.0f - gAircraftRearVolumeFactor * back) * rev) * 20.0 + 8.0);
    float v2 = (float)(AudioLog10((float)((back * 0.5 + 0.5) * rev)) * 20.0 + 8.0);
    float v3 = (float)(AudioLog10(rev) * 20.0 + 8.0);
    float dist = GetVehicleDistanceFromCamera(m_Entity);
    float v4;
    if (dist < 128.0f) {
        if (dist < 48.0f)
            v4 = -100.0f;
        else {
            double farVolume = AudioLog10((float)((dist - 48.0) / 80.0)) * 20.0;
            v4 = (float)(AudioLog10(rev) * 20.0 + farVolume + 8.0);
        }
    } else
        v4 = (float)(AudioLog10(rev) * 20.0 + 8.0);
    if (m_DoCountStalls)
        m_StalledCount = gAircraftStallCountReset;
    float speedMul = 1.0f, extraVol;
    if (m_StalledCount > 0 && !(char)((CAutomobile*)v)->m_nNumContactWheels) {
        speedMul = gAircraftAirborneStallSpeedFactor;
        extraVol = gAircraftAirborneStallVolumeOffset;
    } else if (params->Vehicle->m_fHealth < 250.0) {
        speedMul = gAircraftCriticalDamageSpeedFactor;
        extraVol = gAircraftCriticalDamageVolumeOffset;
    } else if (params->Vehicle->m_fHealth < 390.0f) {
        speedMul = gAircraftSevereDamageSpeedFactor;
        extraVol = gAircraftSevereDamageVolumeOffset;
    } else if (params->Vehicle->m_fHealth < 460.0) {
        speedMul = gAircraftModerateDamageSpeedFactor;
        extraVol = gAircraftModerateDamageVolumeOffset;
    } else if (params->Vehicle->m_fHealth < 650.0f) {
        speedMul = gAircraftLightDamageSpeedFactor;
        extraVol = gAircraftLightDamageVolumeOffset;
    } else
        goto off;
    if (gTimeMs > m_SwapStalledTime) {
        if (m_IsSilentStalled) {
            m_IsSilentStalled = 0;
            bool b = RandomBool(gAircraftAudibleStallShortChance);
            unsigned now = gTimeMs;
            if (b)
                m_SwapStalledTime = now + RandomTrackIndex(gAircraftAudibleStallShortMinMs, gAircraftAudibleStallShortMaxMs);
            else
                m_SwapStalledTime = now + RandomTrackIndex(gAircraftAudibleStallLongMinMs, gAircraftAudibleStallLongMaxMs);
        } else {
            m_IsSilentStalled = 1;
            bool b = RandomBool(gAircraftSilentStallShortChance);
            unsigned now = gTimeMs;
            if (b)
                m_SwapStalledTime = now + RandomTrackIndex(gAircraftSilentStallShortMinMs, gAircraftSilentStallShortMaxMs);
            else
                m_SwapStalledTime = now + RandomTrackIndex(gAircraftSilentStallLongMinMs, gAircraftSilentStallLongMaxMs);
        }
    }
    int n = m_StalledCount - 1;
    m_StalledCount = (short)(n < 0 ? 0 : n);
    if (!m_IsSilentStalled) {
    off:
        extraVol = 0.0f;
    }
    float speed = (float)(fz * 0.15000000596046448 + 1.0 + rz * 0.10000000149011612 + pedal) * speedMul;
    if (m_CurrentRotorFrequency < 0.0f)
        m_CurrentRotorFrequency = speed;
    double s = speed;
    if (m_CurrentRotorFrequency <= s) {
        double hi = m_CurrentRotorFrequency + 0.005333332344889641;
        s = hi <= s ? hi : s;
    } else {
        double lo = m_CurrentRotorFrequency - 0.005333332344889641;
        s = !(lo < s) ? lo : s;
    }
    speed = (float)s;
    m_CurrentRotorFrequency = speed;
    PlayAircraftSound(2, 0x28, 0, extraVol + v1, speed);
    PlayAircraftSound(4, 0x28, 1, extraVol + v2, speed);
    PlayAircraftSound(3, 0x13, 0x11, extraVol + v3, 1.0f);
    PlayAircraftSound(1, 0x13, 0x10, extraVol + v4, 1.0f);
}

// as 0x508d40 for a plane that can also be propeller-driven (+0x424 >= 0): the pedals from the vehicle's
// own gas / brake (+0x49c / +0x4a0), the sputter by height band only
// 0x5093f0
void CAEVehicleAudioEntity::ProcessAIProp(tVehicleAudioParams* params) {
    CMatrix cam;
    float pedal = 0.0f;
    if (!AEAudioHardware.IsSoundBankLoaded(0x8a, 0x13))
        return;
    if (!AEAudioHardware.IsSoundBankLoaded(m_PlayerEngineBank, 0x28))
        return;
    CVehicle* v = params->Vehicle;
    bool prop = v->m_autoPilot.m_vehicleRecordingId >= 0;
    if (!(v->m_vehicleFlagBytes[0] & 0x10) && !prop) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        return;
    }
    short gas = (short)(v->m_gasPedal * 255.0);
    params->ThisAccel = gas;
    short brake = (short)(v->m_brakePedal * 255.0);
    params->ThisBrake = brake;
    short m = gas > brake ? gas : brake;
    float x = (float)(m / 255.0);
    float min = 1.0f < x ? 1.0f : x;
    x = 0.0f > min ? 0.0f : (1.0f < x ? 1.0f : x);
    float f;
    if (prop)
        f = (float)(x * 0.30000001192092896 + 0.699999988079071);
    else
        f = (float)(((CPlane*)params->Vehicle)->m_fPropSpeed / 0.3400000035762787);
    min = 1.0f < f ? 1.0f : f;
    f = 0.0 > min ? 0.0f : (1.0f < f ? 1.0f : f);
    float rev = GetPiecewiseLinear(f, 3, gPropellerRevCurve);
    cam = gCamera.m_cameraMatrix;
    CVector* cp = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    CVector* vp = GetAircraftAudioPosition(m_Entity);
    CVector d;
    d = CVector(vp->x - cp->x, vp->y - cp->y, vp->z - cp->z);
    d.Normalise();
    CMatrix* matrix = params->Vehicle->m_matrix;
    float side = DotProduct(matrix->up, d);
    CVector up(0.0f, 0.0f, 1.0f);
    float fz = (float)(DotProduct(matrix->up, up) * -1.0);
    float rz = DotProduct(matrix->right, up);
    if (rz < 0.0f)
        rz = (float)(rz * -1.0);
    float back = (float)((side + 1.0f) * 0.5);
    if (params->ThisAccel > 0)
        pedal = (float)(pedal + 0.10000000149011612);
    if (params->ThisBrake > 0)
        pedal = (float)(pedal - 0.05000000074505806);
    float v1 = (float)(AudioLog10((1.0f - gAircraftRearVolumeFactor * back) * rev) * 20.0 + 8.0);
    float v2 = (float)(AudioLog10((float)((back * 0.5 + 0.5) * rev)) * 20.0 + 8.0);
    float v3 = (float)(AudioLog10(rev) * 20.0 + 8.0);
    float dist = GetVehicleDistanceFromCamera(m_Entity);
    float v4;
    if (dist < 128.0f) {
        if (dist < 48.0f)
            v4 = -100.0f;
        else {
            double farVolume = AudioLog10((float)((dist - 48.0) / 80.0)) * 20.0;
            v4 = (float)(AudioLog10(rev) * 20.0 + farVolume + 8.0);
        }
    } else
        v4 = (float)(AudioLog10(rev) * 20.0 + 8.0);
    if (m_DoCountStalls)
        m_StalledCount = gAircraftStallCountReset;
    float speedMul = 1.0f, extraVol;
    if (params->Vehicle->m_fHealth < 250.0) {
        speedMul = gAircraftCriticalDamageSpeedFactor;
        extraVol = gAircraftCriticalDamageVolumeOffset;
    } else if (params->Vehicle->m_fHealth < 390.0f) {
        speedMul = gAircraftSevereDamageSpeedFactor;
        extraVol = gAircraftSevereDamageVolumeOffset;
    } else if (params->Vehicle->m_fHealth < 460.0) {
        speedMul = gAircraftModerateDamageSpeedFactor;
        extraVol = gAircraftModerateDamageVolumeOffset;
    } else if (params->Vehicle->m_fHealth < 650.0f) {
        speedMul = gAircraftLightDamageSpeedFactor;
        extraVol = gAircraftLightDamageVolumeOffset;
    } else
        goto off;
    if (gTimeMs > m_SwapStalledTime) {
        if (m_IsSilentStalled) {
            m_IsSilentStalled = 0;
            bool b = RandomBool(gAircraftAudibleStallShortChance);
            unsigned now = gTimeMs;
            if (b)
                m_SwapStalledTime = now + RandomTrackIndex(gAircraftAudibleStallShortMinMs, gAircraftAudibleStallShortMaxMs);
            else
                m_SwapStalledTime = now + RandomTrackIndex(gAircraftAudibleStallLongMinMs, gAircraftAudibleStallLongMaxMs);
        } else {
            m_IsSilentStalled = 1;
            bool b = RandomBool(gAircraftSilentStallShortChance);
            unsigned now = gTimeMs;
            if (b)
                m_SwapStalledTime = now + RandomTrackIndex(gAircraftSilentStallShortMinMs, gAircraftSilentStallShortMaxMs);
            else
                m_SwapStalledTime = now + RandomTrackIndex(gAircraftSilentStallLongMinMs, gAircraftSilentStallLongMaxMs);
        }
    }
    int n = m_StalledCount - 1;
    m_StalledCount = (short)(n < 0 ? 0 : n);
    if (!m_IsSilentStalled) {
    off:
        extraVol = 0.0f;
    }
    float speed = (float)(fz * 0.15000000596046448 + 1.0 + rz * 0.10000000149011612 + pedal) * speedMul;
    if (m_CurrentRotorFrequency < 0.0f)
        m_CurrentRotorFrequency = speed;
    double s = speed;
    if (m_CurrentRotorFrequency <= s) {
        double hi = m_CurrentRotorFrequency + 0.005333332344889641;
        s = hi <= s ? hi : s;
    } else {
        double lo = m_CurrentRotorFrequency - 0.005333332344889641;
        s = !(lo < s) ? lo : s;
    }
    speed = (float)s;
    m_CurrentRotorFrequency = speed;
    PlayAircraftSound(2, 0x28, 0, extraVol + v1, speed);
    PlayAircraftSound(4, 0x28, 1, extraVol + v2, speed);
    PlayAircraftSound(3, 0x13, 0x11, extraVol + v3, 1.0f);
    PlayAircraftSound(1, 0x13, 0x10, extraVol + v4, 1.0f);
}

// the vehicle's own engine bank for a plane: a loop (sfx 1) in slot 2 eased by the tilt, the distant
// drone (sfx 0) in slot 1 by the camera's distance
// 0x509b30
void CAEVehicleAudioEntity::ProcessDummyProp(tVehicleAudioParams* params) {
    CMatrix unused; // sic: an unused local matrix (its dtor runs)
    if (m_DummyEngineBank == -1)
        return;
    if (!IsEngineBankReady(this))
        return;
    if (!AEAudioHardware.IsSoundBankLoaded(0x8a, 0x13))
        return;
    CVehicle* v = params->Vehicle;
    bool prop = v->m_autoPilot.m_vehicleRecordingId >= 0;
    if (!(v->m_vehicleFlagBytes[0] & 0x10) && !prop) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        return;
    }
    short gas = (short)(v->m_gasPedal * 255.0);
    short brake = (short)(v->m_brakePedal * 255.0);
    short m = gas > brake ? gas : brake;
    float x = (float)(m / 255.0);
    float min = 1.0f < x ? 1.0f : x;
    x = 0.0f > min ? 0.0f : (1.0f < x ? 1.0f : x);
    float f;
    if (prop)
        f = (float)(x * 0.30000001192092896 + 0.699999988079071);
    else
        f = (float)(((CPlane*)params->Vehicle)->m_fPropSpeed / 0.3400000035762787);
    min = 1.0f < f ? 1.0f : f;
    f = 0.0 > min ? 0.0f : (1.0f < f ? 1.0f : f);
    float rev = GetPiecewiseLinear(f, 3, gPropellerRevCurve);
    CMatrix* matrix = params->Vehicle->m_matrix;
    CVector up(0.0f, 0.0f, 1.0f);
    float fz = (float)(DotProduct(matrix->up, up) * -1.0);
    float rz = DotProduct(matrix->right, up);
    if (rz < 0.0f)
        rz = (float)(rz * -1.0);
    float v1 = (float)(AudioLog10(rev) * 20.0 + 8.0);
    float speed = (float)(fz * 0.15000000596046448 + 1.0 + rz * 0.10000000149011612);
    if (m_CurrentRotorFrequency < 0.0f)
        m_CurrentRotorFrequency = speed;
    double s = speed;
    if (m_CurrentRotorFrequency <= s) {
        double hi = m_CurrentRotorFrequency + 0.005333332344889641;
        s = hi <= s ? hi : s;
    } else {
        double lo = m_CurrentRotorFrequency - 0.005333332344889641;
        s = !(lo < s) ? lo : s;
    }
    speed = (float)s;
    m_CurrentRotorFrequency = speed;
    float dist = GetVehicleDistanceFromCamera(m_Entity);
    float v4;
    if (dist < 128.0f) {
        if (dist < 48.0f)
            v4 = -100.0f;
        else {
            double farVolume = AudioLog10((float)((dist - 48.0) / 80.0)) * 20.0;
            v4 = (float)(AudioLog10(rev) * 20.0 + farVolume + 8.0);
        }
    } else
        v4 = (float)(AudioLog10(rev) * 20.0 + 8.0);
    PlayAircraftSound(2, m_DummySlot, 1, v1, speed);
    PlayAircraftSound(1, m_DummySlot, 0, v4, 1.0f);
}

// the helicopter engine (bank +0xde in slot 0x28): the rotor (+0x84c / 0.22) drives front / back loops
// (slots 2 / 4), a rev loop (3) and the distant drone (1, bank slot 0x13 sfx 3); the pitch wobbles
// when low (+0x4c0 < 390) and eases faster at low rotor speed
// 0x509fd0
void CAEVehicleAudioEntity::ProcessPlayerHeli(tVehicleAudioParams* params) {
    CMatrix cam;
    if (!AEAudioHardware.IsSoundBankLoaded(m_PlayerEngineBank, 0x28) || !AEAudioHardware.IsSoundBankLoaded(0x8a, 0x13))
        return;
    float r = (float)(((CAutomobile*)params->Vehicle)->m_wheelSpeed[1] / 0.22f);
    float min = 1.0f < r ? 1.0f : r;
    r = 0.0 > min ? 0.0f : (1.0f < r ? 1.0f : r);
    float rev = GetPiecewiseLinear(r, 5, gHelicopterRevCurve);
    float pitch = GetPiecewiseLinear(r, 5, gHelicopterPitchCurve);
    GetAccelAndBrake(params);
    cam = gCamera.m_cameraMatrix;
    CVector* cp = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    CVector* vp = GetAircraftAudioPosition(m_Entity);
    CVector d;
    d = CVector(vp->x - cp->x, vp->y - cp->y, vp->z - cp->z);
    d.Normalise();
    CMatrix* matrix = params->Vehicle->m_matrix;
    float side = DotProduct(matrix->up, d);
    CVector up(0.0f, 0.0f, 1.0f);
    float tilt = (float)((1.0f - DotProduct(matrix->at, up)) * 0.5);
    float back = (float)((side + 1.0f) * 0.5);
    if (r > 1.0f)
        r = 1.0f;
    float pedal = (float)((float)(params->ThisAccel / 255.0 * 0.10000000149011612 + 0.0f) - params->ThisBrake / 255.0 * 0.05000000074505806);
    float v1 = (float)(AudioLog10((1.0f - gAircraftRearVolumeFactor * back) * rev) * 20.0 + 8.0);
    float v2 = (float)(AudioLog10((float)((back * 0.5 + 0.5) * rev)) * 20.0 + 8.0);
    float v3 = (float)(AudioLog10(rev) * 20.0 + 2.0);
    float speed = (float)((tilt * 0.20000000298023224 + 1.0) * pitch * (pedal + 1.0f));
    if (params->Vehicle->m_fHealth < 390.0f)
        speed = (RandomFloatInRange((float)(gDummyHelicopterSpeedVariance * -1.0), gDummyHelicopterSpeedVariance) + gDummyHelicopterBaseSpeedFactor) * speed;
    if (m_CurrentRotorFrequency < 0.0f)
        m_CurrentRotorFrequency = speed;
    double s = speed;
    if (m_CurrentRotorFrequency <= s) {
        if (r < 0.63) {
            double hi = m_CurrentRotorFrequency + 0.03;
            s = hi > s ? s : hi;
        } else {
            double hi = m_CurrentRotorFrequency + 0.005333332344889641;
            s = hi > s ? s : hi;
        }
    } else if (r < 0.63) {
        double lo = m_CurrentRotorFrequency - 0.03;
        s = lo < s ? s : lo;
    } else {
        double lo = m_CurrentRotorFrequency - 0.005333332344889641;
        s = lo < s ? s : lo;
    }
    speed = (float)s;
    m_CurrentRotorFrequency = speed;
    float dist = GetVehicleDistanceFromCamera(m_Entity);
    float v4;
    if (dist < 128.0f) {
        if (dist < 48.0f)
            v4 = -100.0f;
        else {
            double farVolume = AudioLog10((float)((dist - 48.0) / 80.0)) * 20.0;
            v4 = (float)(AudioLog10(rev) * 20.0 + farVolume + 8.0);
        }
    } else
        v4 = (float)(AudioLog10(rev) * 20.0 + 8.0);
    PlayAircraftSound(2, 0x28, 0, v1, speed);
    PlayAircraftSound(4, 0x28, 1, v2, speed);
    PlayAircraftSound(3, 0x28, 3, v3, 1.0f);
    PlayAircraftSound(1, 0x13, 3, v4, 1.0f);
}

// as 0x509fd0 without the pedals (an AI or remote helicopter)
// 0x50a500
void CAEVehicleAudioEntity::ProcessAIHeli(tVehicleAudioParams* params) {
    CMatrix cam;
    if (!AEAudioHardware.IsSoundBankLoaded(m_PlayerEngineBank, 0x28) || !AEAudioHardware.IsSoundBankLoaded(0x8a, 0x13))
        return;
    float r = (float)(((CAutomobile*)params->Vehicle)->m_wheelSpeed[1] / 0.2199999988079071);
    float min = 1.0f < r ? 1.0f : r;
    r = 0.0 > min ? 0.0f : (1.0f < r ? 1.0f : r);
    float rev = GetPiecewiseLinear(r, 5, gHelicopterRevCurve);
    float pitch = GetPiecewiseLinear(r, 5, gHelicopterPitchCurve);
    cam = gCamera.m_cameraMatrix;
    CVector* cp = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    CVector* vp = GetAircraftAudioPosition(m_Entity);
    CVector d;
    d = CVector(vp->x - cp->x, vp->y - cp->y, vp->z - cp->z);
    d.Normalise();
    CMatrix* matrix = params->Vehicle->m_matrix;
    float side = DotProduct(d, matrix->up);
    CVector up(0.0f, 0.0f, 1.0f);
    float tilt = (float)((1.0f - DotProduct(matrix->at, up)) * 0.5);
    float back = (float)((side + 1.0f) * 0.5);
    if (r > 1.0f)
        r = 1.0f;
    float v1 = (float)(AudioLog10((1.0f - gAircraftRearVolumeFactor * back) * rev) * 20.0 + 8.0);
    float v2 = (float)(AudioLog10((float)((back * 0.5 + 0.5) * rev)) * 20.0 + 8.0);
    float v3 = (float)(AudioLog10(rev) * 20.0 + 2.0);
    float speed = (float)((tilt * 0.20000000298023224 + 1.0) * pitch);
    if (params->Vehicle->m_fHealth < 390.0f)
        speed = ((RandomFloatInRange((float)(gDummyHelicopterSpeedVariance * -1.0), gDummyHelicopterSpeedVariance) + gDummyHelicopterBaseSpeedFactor) * speed);
    if (m_CurrentRotorFrequency < 0.0f)
        m_CurrentRotorFrequency = speed;
    double s = speed;
    if (m_CurrentRotorFrequency <= s) {
        if (r < 0.63) {
            double hi = m_CurrentRotorFrequency + 0.03;
            s = hi > s ? s : hi;
        } else {
            double hi = m_CurrentRotorFrequency + 0.005333332344889641;
            s = hi > s ? s : hi;
        }
    } else if (r < 0.63) {
        double lo = m_CurrentRotorFrequency - 0.03;
        s = lo < s ? s : lo;
    } else {
        double lo = m_CurrentRotorFrequency - 0.005333332344889641;
        s = lo < s ? s : lo;
    }
    speed = (float)s;
    m_CurrentRotorFrequency = speed;
    float dist = GetVehicleDistanceFromCamera(m_Entity);
    float v4;
    if (dist < 128.0f) {
        if (dist < 48.0f)
            v4 = -100.0f;
        else {
            double farVolume = AudioLog10((float)((dist - 48.0) / 80.0)) * 20.0;
            v4 = (float)(AudioLog10(rev) * 20.0 + farVolume + 8.0);
        }
    } else
        v4 = (float)(AudioLog10(rev) * 20.0 + 8.0);
    PlayAircraftSound(2, 0x28, 0, v1, speed);
    PlayAircraftSound(4, 0x28, 1, v2, speed);
    PlayAircraftSound(3, 0x28, 3, v3, 1.0f);
    PlayAircraftSound(1, 0x13, 3, v4, 1.0f);
}

// a helicopter on bank slot 0x13 (or bank 0xd in slot 0x12 when +0xde is 0xc): front / back / rev
// loops and the distant drone as 0x50a500
// 0x50a9e0
void CAEVehicleAudioEntity::ProcessDummyHeli(tVehicleAudioParams* params) {
    CMatrix cam;
    if (m_PlayerEngineBank == 0xc && !AEAudioHardware.IsSoundBankLoaded(0xd, 0x12))
        return;
    if (!AEAudioHardware.IsSoundBankLoaded(0x8a, 0x13))
        return;
    float r = (float)(((CAutomobile*)params->Vehicle)->m_wheelSpeed[1] / 0.2199999988079071);
    float min = 1.0f < r ? 1.0f : r;
    r = 0.0 > min ? 0.0f : (1.0f < r ? 1.0f : r);
    float rev = GetPiecewiseLinear(r, 5, gHelicopterRevCurve);
    float pitch = GetPiecewiseLinear(r, 5, gHelicopterPitchCurve);
    cam = gCamera.m_cameraMatrix;
    CVector* cp = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    CVector* vp = GetAircraftAudioPosition(m_Entity);
    CVector d;
    d = CVector(vp->x - cp->x, vp->y - cp->y, vp->z - cp->z);
    d.Normalise();
    CMatrix* matrix = params->Vehicle->m_matrix;
    float side = DotProduct(matrix->up, d);
    CVector up(0.0f, 0.0f, 1.0f);
    float tilt = (float)((1.0f - DotProduct(matrix->at, up)) * 0.5);
    float back = (float)((side + 1.0f) * 0.5);
    float v1 = (float)(AudioLog10((1.0f - back) * rev) * 20.0 + 8.0);
    float v2 = (float)(AudioLog10((float)((back * 0.5 + 0.5) * rev)) * 20.0 + 8.0);
    float v3 = (float)(AudioLog10(rev) * 20.0 + 2.0);
    float speed = (float)((tilt * 0.20000000298023224 + 1.0) * pitch);
    if (params->Vehicle->m_fHealth < 390.0f)
        speed = (RandomFloatInRange((float)(gDummyHelicopterSpeedVariance * -1.0), gDummyHelicopterSpeedVariance) + gDummyHelicopterBaseSpeedFactor) * speed;
    speed = EaseEngineFrequency(m_CurrentRotorFrequency, speed);
    float dist = GetVehicleDistanceFromCamera(m_Entity);
    float v4;
    if (dist < 128.0f) {
        if (dist < 48.0f)
            v4 = -100.0f;
        else {
            double farVolume = AudioLog10((float)((dist - 48.0) / 80.0)) * 20.0;
            v4 = (float)(AudioLog10(rev) * 20.0 + farVolume + 8.0);
        }
    } else
        v4 = (float)(AudioLog10(rev) * 20.0 + 8.0);
    if (gUnderWaterness >= 0.5f) {
        for (short i = 0; i < 12; i++)
            if (i != 1)
                CancelVehicleEngineSound(i);
        v4 = (float)(AudioLog10(rev) * 20.0 + 8.0);
        PlayAircraftSound(1, 0x13, 3, v4, 1.0f);
    } else if (m_PlayerEngineBank == 0xc) {
        v1 = (float)(AudioLog10(rev) * 20.0 + 8.0);
        PlayAircraftSound(2, 0x12, 1, gHelicopterExtraVolumeOffset + v1, speed);
        PlayAircraftSound(1, 0x12, 0, gHelicopterExtraVolumeOffset + v4, 1.0f);
    } else {
        PlayAircraftSound(2, 0x13, 5, v1, speed);
        PlayAircraftSound(4, 0x13, 0x12, v2, speed);
        PlayAircraftSound(3, 0x13, 0x17, v3, 1.0f);
        PlayAircraftSound(1, 0x13, 3, v4, 1.0f);
    }
}

// a jet-pack / hovercraft-like engine on bank +0xde (slot 0x28): the thrust (+0x5a4 / 0.22) drives front /
// back loops (slots 2 / 4) eased by the tilt and pedals, a rev loop (3) and the drone (1)
// 0x50af40
void CAEVehicleAudioEntity::ProcessPlayerSeaPlane(tVehicleAudioParams* params) {
    CMatrix cam;
    float pedal = 0.0f;
    if (!AEAudioHardware.IsSoundBankLoaded(m_PlayerEngineBank, 0x28) || !AEAudioHardware.IsSoundBankLoaded(0x8a, 0x13))
        return;
    float t = (float)(((CBoat*)params->Vehicle)->m_EngineSpeed / 0.2199999988079071);
    GetAccelAndBrake(params);
    cam = gCamera.m_cameraMatrix;
    CVector* cp = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    CVector* vp = GetAircraftAudioPosition(m_Entity);
    CVector d;
    d = CVector(vp->x - cp->x, vp->y - cp->y, vp->z - cp->z);
    d.Normalise();
    CMatrix* matrix = params->Vehicle->m_matrix;
    float side = DotProduct(d, matrix->up);
    CVector up(0.0f, 0.0f, 1.0f);
    float fz = (float)(DotProduct(matrix->up, up) * -1.0);
    float rz = DotProduct(matrix->right, up);
    if (rz < 0.0f)
        rz = (float)(rz * -1.0);
    float back = (float)((side + 1.0f) * 0.5);
    if (t > 1.0f)
        t = 1.0f;
    float g = t >= 0.20000000298023224 ? (float)((t - 0.20000000298023224) / 0.800000011920929) : 0.0f;
    t = (float)(t > 0.2 ? t : 0.2);
    float rev = (float)(g > 0.2 ? g : 0.2);
    if (params->ThisAccel > 0)
        pedal = (float)(pedal + 0.10000000149011612);
    if (params->ThisBrake > 0)
        pedal = (float)(pedal - 0.05000000074505806);
    float v1 = (float)(AudioLog10((1.0f - back) * rev) * 20.0 + 8.0);
    float v2 = (float)(AudioLog10((float)((back * 0.5 + 0.5) * rev)) * 20.0 + 8.0);
    float v3 = (float)(AudioLog10(rev) * 20.0 + 8.0);
    float speed = EaseEngineFrequency(m_CurrentRotorFrequency, (float)(fz * 0.15000000596046448 + 1.0 + rz * 0.10000000149011612 + pedal));
    float dist = GetVehicleDistanceFromCamera(m_Entity);
    float v4;
    if (dist < 128.0f) {
        if (dist < 48.0f)
            v4 = -100.0f;
        else {
            double farVolume = AudioLog10((float)((dist - 48.0) / 80.0)) * 20.0;
            v4 = (float)(AudioLog10(t) * 20.0 + farVolume + 8.0);
        }
    } else
        v4 = (float)(AudioLog10(t) * 20.0 + 8.0);
    PlayAircraftSound(2, 0x28, 0, v1, speed);
    PlayAircraftSound(4, 0x28, 1, v2, speed);
    PlayAircraftSound(3, 0x13, 0x11, v3, 1.0f);
    PlayAircraftSound(1, 0x13, 0x10, v4, 1.0f);
}

// the gear after a shift down (inlined at each one): the lower of max(gear, 1) and the current one
// (+0xaa), capped at the transmission's top gear - 1
static __forceinline void UpdateAudioGearAfterDownshift(CAEVehicleAudioEntity* self, tVehicleAudioParams* params) {
    unsigned char gear = params->RealGear;
    unsigned g = gear < 2 ? 1 : gear;
    unsigned cur = self->m_AuGear;
    unsigned lo = g < cur ? g : cur;
    int top = params->Transmission->m_nNumberOfGears - 1;
    self->m_AuGear = (int)lo < top ? (unsigned char)(g < cur ? g : cur) : (unsigned char)top;
}

// the car engine (audioV): fills the per-frame params from the vehicle and its transmission, then runs
// the engine state machine (+0xa9: 0 off, 3 in gear, 4 gas, 5 revving, 6 idle) over engine sounds 1..5
// 0x5077b0
void CAEVehicleAudioEntity::ProcessPlayerVehicleEngine(tVehicleAudioParams* params) {
    CVehicle* veh = params->Vehicle;
    if (!AEAudioHardware.IsSoundBankLoaded(m_DummyEngineBank, m_DummySlot))
        return;
    GetAccelAndBrake(params);
    CTransmission* trans = params->Transmission;
    float spd = fabs(params->Speed);
    params->AbsSpeed = spd;
    params->SpeedRatio = (spd / trans->m_MaxVelocity) < 0.0f ? 0.0f : ((spd / trans->m_MaxVelocity) > 1.0f ? 1.0f : (spd / trans->m_MaxVelocity));
    CVehicle* v = params->Vehicle;
    unsigned char gear = (char&)v->m_currentGear;
    params->RealGear = gear;
    (unsigned char&)params->IsHandbrakeOn = (v->m_vehicleFlagBytes[0] >> 5) & 1;
    const tTransmissionGear& currentGear = trans->m_aGears[gear];
    params->RealRevsRatio = ((spd - currentGear.ChangeDownVelocity) / (currentGear.MaxVelocity - currentGear.ChangeDownVelocity)) < 0.0f
        ? 0.0f
        : (((spd - currentGear.ChangeDownVelocity) / (currentGear.MaxVelocity - currentGear.ChangeDownVelocity)) > 1.0f
            ? 1.0f
            : ((spd - currentGear.ChangeDownVelocity) / (currentGear.MaxVelocity - currentGear.ChangeDownVelocity)));
    if (!(char&)params->RealGear)
        params->RealRevsRatio = 0.0f;
    params->WheelSpin = veh->m_fWheelSpinForAudio;
    (unsigned short&)params->NumGears = trans->m_nNumberOfGears;
    bool forward = true;
    if (params->Speed < -0.001f)
        forward = false;
    if (params->Speed == 0.0f)
        params->ZOverSpeed = 0.0f;
    else
        params->ZOverSpeed = v->m_vecMoveSpeed.z / params->Speed;
    if (params->BaseVehicleType == 0) {
        params->NumDriveWheelsOnGround = (char)((CAutomobile*)v)->m_NumDriveWheelsOnGround;
        params->NumDriveWheelsOnGroundLastFrame = (char)((CAutomobile*)v)->m_NumDriveWheelsOnGroundLastFrame;
        params->GasPedalAudioRevs = &((CAutomobile*)v)->m_GasPedalAudioRevs;
        params->WheelState = ((CAutomobile*)v)->m_WheelStates;
        params->PrevSpeed = ((CAutomobile*)v)->m_PrevSpeed;
    } else {
        if (params->BaseVehicleType != 9)
            return;
        params->NumDriveWheelsOnGround = (char)((CBike*)v)->m_rearWheelContact;
        params->NumDriveWheelsOnGroundLastFrame = (char)((CBike*)v)->m_previousRearWheelContact;
        params->GasPedalAudioRevs = &((CBike*)v)->m_GasPedalAudioRevs;
        params->WheelState = ((CBike*)v)->m_wheelState;
        params->PrevSpeed = ((CBike*)v)->m_PrevSpeed;
    }
#ifdef GTA_PORT
    // Port: the gear states compare the speed change of one frame (Speed - PrevSpeed) with fixed thresholds, so above
    // 30 fps the change is smaller and "accelerating" was left too soon (docs/fps S10). The change is scaled to a
    // 30 fps frame (the same as thresholds * K); PrevSpeed of params is only read by the compares below.
    if (PortK() != 1.0f)
        params->PrevSpeed = params->Speed - (params->Speed - params->PrevSpeed) / PortK();
#endif
    if (m_IsSingleGear) {
        if ((char&)params->RealGear)
            gear = 1;
        params->RealGear = gear;
        params->NumGears = 1;
    }
    short stop;
    float vol, speed;
    switch (m_State) {
        case VEHICLE_ENGINE_OFF:
            if (!(v->m_vehicleFlagBytes[0] & 0x10)) {
                for (short i = 0; i < 12; i++)
                    if (i != 9)
                        CancelVehicleEngineSound(i);
                m_State = VEHICLE_ENGINE_OFF;
                return;
            }
            AddAudioEvent(0x67, 0.0f);
            if (forward) {
                if (params->ThisAccel <= 0)
                    goto silent;
                if (!IsAccInhibited(params) && !IsAccInhibitedForLowSpeed(params)) {
                    if (IsAccInhibitedForLowSpeed(params)) // sic: asked twice
                        goto idle;
                    if (params->ThisAccel <= (short)gVehicleAudioPackedSettings.Word)
                        goto silent;
                    if ((short)params->RealGear >= params->NumGears || gPlayerCruiseSpeedIncreaseThreshold + params->PrevSpeed <= params->Speed || params->ZOverSpeed <= gPlayerCruiseVerticalSpeedThreshold) {
                        CancelVehicleEngineSound(5);
                        goto down;
                    }
                    params->Vehicle->m_vehicleFlagBytes[3] |= 0x20;
                    goto rev;
                }
                if (params->ThisAccel > (short)gVehicleAudioPackedSettings.Word) {
                    CancelVehicleEngineSound(5);
                    goto gas;
                }
            } else if (params->ThisAccel > (short)gVehicleAudioPackedSettings.Word) {
                CancelVehicleEngineSound(5);
                goto gas;
            }
            goto idle;
        case VEHICLE_ENGINE_PLAYER_CRUISE:
            if (!(v->m_vehicleFlagBytes[0] & 0x10)) {
                for (short i = 0; i < 12; i++)
                    CancelVehicleEngineSound(i);
                m_State = VEHICLE_ENGINE_OFF;
                return;
            }
            if (forward) {
                if (params->ThisAccel > 0) {
                    if (IsAccInhibited(params) || IsAccInhibitedForLowSpeed(params)) {
                        m_CrzCount = 0.0f;
                        CancelVehicleEngineSound(3);
                        if (params->ThisAccel > (short)gVehicleAudioPackedSettings.Word)
                            goto gas;
                        goto stopped;
                    }
                    if (!IsAccInhibitedForLowSpeed(params)) {
                        if (params->ThisAccel > (short)gVehicleAudioPackedSettings.Word) {
                            if (gPlayerAccelerateSpeedIncreaseThreshold + params->PrevSpeed < params->Speed && (short)params->RealGear < params->NumGears && m_TimeBeforeAllowAccelerate >= gTimeMs && !DoExtraAirResistanceForPlayer()) {
                                m_CrzCount = 0.0f;
                                CancelVehicleEngineSound(3);
                                if (!m_IsSingleGear)
                                    UpdateAudioGearAfterDownshift(this, params);
                                else
                                    m_AuGear = 1;
                                vol = GetVolForPlayerEngineSound(params, 4);
                                RequestNewPlayerCarEngineSound(4, GetFreqForPlayerEngineSound(params, 4), vol);
                                m_TimeBeforeAllowCruise = gTimeMs + 2000;
                                m_State = VEHICLE_ENGINE_PLAYER_ACCELERATING;
                                return;
                            }
                            float rc, lim;
                            if (params->Speed <= params->PrevSpeed - gPlayerCruiseSpeedDecreaseThreshold) {
#ifdef GTA_PORT
                                // Port: the cruise count stepped -0.25 / +1 per frame (docs/fps S9).
                                lim = (float)(m_CrzCount - 0.25 * PortK());
#else
                                lim = (float)(m_CrzCount - 0.25);
#endif
                                rc = 0.0f;
                                if (!(lim <= 0.0f))
                                    rc = lim;
                            } else {
#ifdef GTA_PORT
                                lim = (float)(m_CrzCount + 1.0 * PortK()); // Port: docs/fps S9
#else
                                lim = (float)(m_CrzCount + 1.0);
#endif
                                rc = (float)gPlayerCruiseCountLimit;
                                if (!(rc <= lim))
                                    rc = lim;
                            }
                            m_CrzCount = rc;
                            vol = GetVolForPlayerEngineSound(params, 3);
                            UpdateVehicleEngineSound(3, GetFreqForPlayerEngineSound(params, 3), vol);
                            m_State = VEHICLE_ENGINE_PLAYER_CRUISE;
                            return;
                        }
                        stop = 3;
                        m_CrzCount = 0.0f;
                        break;
                    }
                }
                m_CrzCount = 0.0f;
                stop = 3;
                break;
            }
            CancelVehicleEngineSound(3);
            m_CrzCount = 0.0f;
            if (params->ThisAccel > (short)gVehicleAudioPackedSettings.Word)
                goto gas;
            goto stopped;
        case VEHICLE_ENGINE_PLAYER_IDLE:
            if (!(v->m_vehicleFlagBytes[0] & 0x10)) {
                for (short i = 0; i < 12; i++)
                    CancelVehicleEngineSound(i);
                m_State = VEHICLE_ENGINE_OFF;
                return;
            }
            if (forward) {
                if (params->ThisAccel <= 0)
                    goto idling;
                if (!IsAccInhibited(params) && !IsAccInhibitedForLowSpeed(params)) {
                    if (IsAccInhibitedForLowSpeed(params) || params->ThisAccel <= (short)gVehicleAudioPackedSettings.Word)
                        goto idling;
                    if ((short)params->RealGear >= params->NumGears || gPlayerCruiseSpeedIncreaseThreshold + params->PrevSpeed <= params->Speed || params->ZOverSpeed <= gPlayerCruiseVerticalSpeedThreshold) {
                        CancelVehicleEngineSound(5);
                        CancelVehicleEngineSound(2);
                        if (!m_IsSingleGear)
                            UpdateAudioGearAfterDownshift(this, params);
                        else
                            m_AuGear = 1;
                    down:
                        vol = GetVolForPlayerEngineSound(params, 4);
                        RequestNewPlayerCarEngineSound(4, GetFreqForPlayerEngineSound(params, 4), vol);
                        m_State = VEHICLE_ENGINE_PLAYER_ACCELERATING;
                        return;
                    }
                    params->Vehicle->m_vehicleFlagBytes[3] |= 0x20;
                    CancelVehicleEngineSound(5);
                    stop = 2;
                stopRev:
                    CancelVehicleEngineSound(stop);
                rev:
                    vol = GetVolForPlayerEngineSound(params, 3);
                    RequestNewPlayerCarEngineSound(3, GetFreqForPlayerEngineSound(params, 3), vol);
                    m_State = VEHICLE_ENGINE_PLAYER_CRUISE;
                    return;
                }
            }
            if (params->ThisAccel <= (short)gVehicleAudioPackedSettings.Word) {
            idling:
                vol = GetVolForPlayerEngineSound(params, 2);
                UpdateVehicleEngineSound(2, GetFreqForPlayerEngineSound(params, 2), vol);
                m_State = VEHICLE_ENGINE_PLAYER_IDLE;
                return;
            }
            CancelVehicleEngineSound(2);
            CancelVehicleEngineSound(5);
        gas:
            vol = GetVolForPlayerEngineSound(params, 1);
            RequestNewPlayerCarEngineSound(1, GetFreqForPlayerEngineSound(params, 1), vol);
            m_State = VEHICLE_ENGINE_PLAYER_WHEEL_SPIN;
            return;
        case VEHICLE_ENGINE_PLAYER_ACCELERATING:
            if (!(v->m_vehicleFlagBytes[0] & 0x10)) {
                for (short i = 0; i < 12; i++)
                    CancelVehicleEngineSound(i);
                m_State = VEHICLE_ENGINE_OFF;
                return;
            }
            stop = 4;
            if (forward) {
                if (params->ThisAccel > 0) {
                    if (IsAccInhibited(params)) {
                        CancelVehicleEngineSound(4);
                        if (params->ThisAccel > (short)gVehicleAudioPackedSettings.Word)
                            goto gas;
                        goto stopped;
                    }
                    if (IsAccInhibitedForLowSpeed(params) || IsAccInhibitedForLowSpeed(params))
                        break;
                    if (params->ThisAccel > (short)gVehicleAudioPackedSettings.Word) {
                        if ((short)params->RealGear < params->NumGears && params->Speed < gPlayerCruiseSpeedIncreaseThreshold + params->PrevSpeed && (gPlayerCruiseVerticalSpeedThreshold < params->ZOverSpeed || DoExtraAirResistanceForPlayer()) && m_TimeBeforeAllowCruise >= gTimeMs) {
                            params->Vehicle->m_vehicleFlagBytes[3] |= 0x20;
                            CancelVehicleEngineSound(4);
                            vol = GetVolForPlayerEngineSound(params, 3);
                            RequestNewPlayerCarEngineSound(3, GetFreqForPlayerEngineSound(params, 3), vol);
                            m_TimeBeforeAllowAccelerate = gTimeMs + 2000;
                            m_State = VEHICLE_ENGINE_PLAYER_CRUISE;
                            return;
                        }
                        if (!JustFinishedAccelerationLoop()) {
                            speed = GetFreqForPlayerEngineSound(params, 4);
                            vol = GetVolForPlayerEngineSound(params, 4);
                            if (!m_EngineSounds[4].Sound) {
                                RequestNewPlayerCarEngineSound(4, speed, vol);
                                m_State = VEHICLE_ENGINE_PLAYER_ACCELERATING;
                                return;
                            }
                            goto inGear;
                        }
                        if (m_AuGear + 2 <= params->NumGears || ((int)params->RealGear < params->NumGears && !DoExtraAirResistanceForPlayer())) {
                            unsigned n = m_AuGear + 1;
                            m_AuGear = 4 < n ? 5 : n;
                            params->Vehicle->m_vehicleFlagBytes[3] |= 0x20;
                            vol = GetVolForPlayerEngineSound(params, 4);
                            speed = GetFreqForPlayerEngineSound(params, 4);
                        inGear:
                            UpdateVehicleEngineSound(4, speed, vol);
                            m_State = VEHICLE_ENGINE_PLAYER_ACCELERATING;
                            return;
                        }
                        unsigned n = m_AuGear + 1;
                        m_AuGear = 4 < n ? 5 : n;
                        if (!m_IsSingleGear)
                            params->Vehicle->m_vehicleFlagBytes[3] |= 0x20;
                        stop = 4;
                        goto stopRev;
                    }
                }
            } else if (params->ThisAccel > (short)gVehicleAudioPackedSettings.Word) {
                CancelVehicleEngineSound(4);
                goto gas;
            }
            break;
        case VEHICLE_ENGINE_PLAYER_WHEEL_SPIN:
            if (!(v->m_vehicleFlagBytes[0] & 0x10)) {
                for (short i = 0; i < 12; i++)
                    CancelVehicleEngineSound(i);
                m_State = VEHICLE_ENGINE_OFF;
                return;
            }
            stop = 1;
            if (forward) {
                if (params->ThisAccel > 0) {
                    if (IsAccInhibited(params) || IsAccInhibitedForLowSpeed(params))
                        goto stillGas;
                    if (IsAccInhibitedForLowSpeed(params))
                        break;
                    if (params->ThisAccel <= (short)gVehicleAudioPackedSettings.Word)
                        break;
                    if ((short)params->RealGear >= params->NumGears || gPlayerCruiseSpeedIncreaseThreshold + params->PrevSpeed <= params->Speed || params->ZOverSpeed <= gPlayerCruiseVerticalSpeedThreshold) {
                        CancelVehicleEngineSound(1);
                        if (!m_IsSingleGear)
                            UpdateAudioGearAfterDownshift(this, params);
                        else
                            m_AuGear = 1;
                        goto down;
                    }
                    params->Vehicle->m_vehicleFlagBytes[3] |= 0x20;
                    stop = 1;
                    goto stopRev;
                }
            } else {
            stillGas:
                stop = 1;
                if (params->ThisAccel > (short)gVehicleAudioPackedSettings.Word) {
                    vol = GetVolForPlayerEngineSound(params, 1);
                    UpdateVehicleEngineSound(1, GetFreqForPlayerEngineSound(params, 1), vol);
                    m_State = VEHICLE_ENGINE_PLAYER_WHEEL_SPIN;
                    return;
                }
            }
            break;
        default:
            return;
    }
    CancelVehicleEngineSound(stop);
stopped:
    vol = GetVolForPlayerEngineSound(params, 5);
    RequestNewPlayerCarEngineSound(5, GetFreqForPlayerEngineSound(params, 5), vol);
idle:
    vol = GetVolForPlayerEngineSound(params, 2);
    speed = GetFreqForPlayerEngineSound(params, 2);
    goto play2;
silent:
    speed = 1.0f;
    vol = -100.0f;
play2:
    RequestNewPlayerCarEngineSound(2, speed, vol);
    m_State = VEHICLE_ENGINE_PLAYER_IDLE;
}

static inline CVector* GetSoundEntityPosition(CEntity* v) {
    return v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement;
}

// a sound of this vehicle was updated (playPos -1: it ended): event 0x5d gets its volume from 0x501be0,
// 0x63 follows the vehicle (stopped past the 0xd0d07c fade); the others are forgotten when done, else
// follow the vehicle (or the 0x505350 point for types 4-6); type 0 / 1 track the engine sound's position
// 0x507360
void CAEVehicleAudioEntity::UpdateParameters(CAESound* sound, short playPos) {
    CAESound* s = sound;
    if (!s)
        return;
    int ev = s->m_Event;
    switch (ev) {
        case 0x63:
            if (playPos == -1)
                return;
            s->SetPosition(*GetSoundEntityPosition(m_Entity));
            if (gUnderWaterness >= 0.5f)
                s->StopSound();
            break;
        case 0x5d: {
            CPhysical* component = (CPhysical*)s->m_PhysicalEntity;
            if (component) {
                float base = (float)(int)gFrontendVolumes[0x5d];
                s->m_Volume = GetFlyingMetalVolume(component) + base;
            }
            return;
        }
    }
    short pos = playPos;
    if (pos == -1) {
        if (s == m_SurfaceSound)
            m_SurfaceSound = 0;
        else if (s == m_RoadNoiseSound)
            m_RoadNoiseSound = 0;
        else if (s == m_FlatTireSound)
            m_FlatTireSound = 0;
        else if (s == m_ReverseGearSound)
            m_ReverseGearSound = 0;
        else if (s == m_HornSound)
            m_HornSound = 0;
        else if (s == m_SirenSound)
            m_SirenSound = 0;
        else if (s == m_FastSirenSound)
            m_FastSirenSound = 0;
        else
            for (short i = 0; i < 12; i++)
                if (s == m_EngineSounds[i].Sound) {
                    m_EngineSounds[i].Sound = 0;
                    break;
                }
    } else {
        char t = m_AuSettings.VehicleAudioType;
        CVector tmp;
        CVector* p;
        if ((t == 5 || t == 4 || t == 6) && s == m_EngineSounds[3].Sound)
            p = GetAircraftNearPosition(&tmp);
        else
            p = GetSoundEntityPosition(m_Entity);
        s->SetPosition(*p);
    }
    char t = m_AuSettings.VehicleAudioType;
    if ((t == 0 || t == 1) && s == m_EngineSounds[4].Sound) {
        m_ACPlayPositionLastFrame = m_ACPlayPositionThisFrame;
        m_ACPlayPositionThisFrame = pos;
    }
}

// Keep the owned data in this original object file.
#include "AEVehicleAudioEntityData.inc"
