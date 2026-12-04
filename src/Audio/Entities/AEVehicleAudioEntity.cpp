// Vehicle audio entity and its emitted inline helpers.
// Shared v3.0 layouts; original object ownership of inline helpers remains provisional.
#include <windows.h>
#include "AESoundManager.h"
#include "AudioEngine.h"
#include "SurfaceInfos.h"
#include "Pad.h"
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "AEAudioEntity.h"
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


// 0x5005e0
int CVehicle::HasActiveAlarm() {
    CVehicle* vehicle = (CVehicle*)this;
    unsigned short id = (unsigned short)vehicle->m_nAlarmState;
    if (id != 0 && id != 0xffff && (vehicle->m_typeStatus & 0xf8) != 0x28)
        return 1;
    return 0;
}
extern int g_c339e0; // 0xc339e0
extern int gVehicleAudioTimeMs; // 0xc0fd74
extern char g_c339e4; // 0xc339e4



#include "AudioVectorArray.h"
typedef char CAudioVectorArray_first_element_size_check[sizeof(CAudioVectorArray) == 0xc || sizeof(void*) != 4 ? 1 : -1];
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
        struct { unsigned char reserved : 5; unsigned char handbrake : 1; unsigned char rest : 2; } bits;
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
    AESoundManager.CancelSoundsInBankSlot((short)(freeSlot + 7), 1);
    gAudioHardware_bd6f60.LoadSoundBank(bank, freeSlot + 7);
    short s = (short)freeSlot;
    gVehicleAudioBankSlots[s].BankID = bank;
    gVehicleAudioBankSlots[s].RefCount = 1;
    return s + 7;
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
        case 0: case 1: case 2: case 4: case 5: case 9: case 10: case 14:
        case 22: case 23: case 31: case 38:
            return 0;
        case 25: case 29: case 30:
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

extern float g_93c03c; // 0x93c03c (0.1f)
// 0x5009e0
bool CAEVehicleAudioEntity::IsAccInhibitedForLowSpeed(const tVehicleAudioParams* params) {
    if (!m_IsSingleGear && params->Speed < g_93c03c)
        return true;
    return false;
}

// 0x500a20
void CAEVehicleAudioEntity::InhibitAccForTime(int duration) { m_TimeBeforeAllowAccelerate = gVehicleAudioTimeMs + duration; }

// 0x500a50
void CAEVehicleAudioEntity::InhibitCrzForTime(int duration) { m_TimeBeforeAllowCruise = gVehicleAudioTimeMs + duration; }

// 0x5015c0
void CAEVehicleAudioEntity::DisableHelicoptor() { m_IsHelicopterDisabled = 1; }

// 0x5015d0
void CAEVehicleAudioEntity::EnableHelicoptor() { m_IsHelicopterDisabled = 0; }

extern tVehicleAudioSettings gVehicleAudioSettings[]; // 0x8ab410 (0x24 bytes per vehicle model, from model 400)
// 0x5015e0
void* CAEVehicleAudioEntity::CopyModelAudioSettings(void* out, short model) {
    return memcpy(out, &gVehicleAudioSettings[model - 400], sizeof(tVehicleAudioSettings));
}

extern float gVehSpeedUp_93bf84; // 0x93bf84
extern float gVehSpeedDown_93bf88; // 0x93bf88
// the vehicle's (+0x49c) absolute speed into its smoothed copy (+0x964 for type 0, +0x808 for type 9),
// rising by at most 0x93bf84 and falling by 0x93bf88 per call
// 0x501890
void __stdcall UpdateGasPedalAudio(CVehicle* vehicle, int type) { // original: thiscall (this unused), ret 8
    float v = fabsf(vehicle->m_gasPedal);
    float* p;
    if (type != 0) {
        if (type != 9)
            return;
        p = &(((CBike*)vehicle)->m_GasPedalAudioRevs);
    } else {
        p = &(((CAutomobile*)vehicle)->m_GasPedalAudioRevs);
    }
    if (!(v <= *p)) {
        if (*p + gVehSpeedUp_93bf84 < v) {
            *p = *p + gVehSpeedUp_93bf84;
            return;
        }
    } else {
        if (v < *p - gVehSpeedDown_93bf88) {
            *p = *p - gVehSpeedDown_93bf88;
            return;
        }
    }
    *p = v;
}

// 0x501d40
void CAEVehicleAudioEntity::GetSirenState(char* siren, char* fastSiren, tVehicleAudioParams* params) {
    if (m_IsWreckedVehicle) { *siren = 0; return; }
    if (m_HasSiren) {
        CVehicle* vehicle = params->Vehicle;
        if ((vehicle->m_vehicleLowerFlagBytes[1] & 128)) {
            *siren = 1;
            vehicle = params->Vehicle; // Matching: reload after the potentially aliasing output store.
            if ((vehicle->m_typeStatus & 248) != 32) {
                if (vehicle->m_hornTimer && vehicle->m_modelIndex != 423) {
                    *fastSiren = 1; return;
                }
                *fastSiren = 0; return;
            } else { *siren = 0; return; }
        }
        *siren = 0; return;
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

extern float g_93c0e0; // 0x93c0e0
extern float g_93c0e4; // 0x93c0e4
extern unsigned g_93c0e8; // 0x93c0e8
extern float g_bfaf8c; // 0xbfaf8c
extern float g_93c558; // 0x93c558
extern float g_93c55c; // 0x93c55c
extern float g_93c560; // 0x93c560
extern float g_bfb064; // 0xbfb064
extern float g_bfb068; // 0xbfb068
extern float gUnderWaterness; // 0xd0d07c
extern unsigned gTimeMs_501;   // 0xc0fd74
extern char* gFrontendVolumes_501; // 0xc5d0fc
float AudioLog10(float a);    // 0x4e44b0
int RandomTrackIndex(int a, int b); // 0x4e4240
static __forceinline void InitialiseVehicleEventSound(CAESound& sound, CAEVehicleAudioEntity* owner,
                                                      short bank, short sfx, float volume) {
    CEntity* entity = (CEntity*)owner->m_Entity;
    CVector* position = entity->m_matrix ? &entity->m_matrix->pos : (CVector*)&entity->m_placement;
    sound.Initialise(bank, sfx, owner, *position, volume, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
}

// one-shot sounds of the vehicle by event id (0x4e-0x7a; a: the strength for 0x63)
// 0x501ec0
void CAEVehicleAudioEntity::AddAudioEvent(int ev, float a) {
    CAESound s;
    char* fe = gFrontendVolumes_501;
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13) || !gAudioHardware_bd6f60.IsSoundBankLoaded(0x27, 2)
        || !gAudioHardware_bd6f60.IsSoundBankLoaded(0x1b, 3))
        return;
    short sfx;
    float v;
    switch (ev) {
    case 0x4e: case 0x4f: case 0x50: case 0x51: case 0x52: case 0x53:
    case 0x54: case 0x55: case 0x56: case 0x57: case 0x58: case 0x59: {
        bool first = ev <= 0x53;
        switch (m_AuSettings.DoorType) {
        case 0: sfx = first ? 0x27 : 0x20; break;
        case 1: sfx = first ? 0x29 : 0x22; break;
        default: sfx = first ? 0x28 : 0x21; break;
        case 3: sfx = first ? 0x2b : 0x24; break;
        case 4: sfx = first ? 0x2a : 0x23; break;
        }
        InitialiseVehicleEventSound(s, this, 0x13, sfx, (float)fe[first ? 0x4e : 0x54]);
        s.m_SpeedVariance = 0.02f;
        AESoundManager.RequestNewSound(&s);
        break;
    }
    case 0x5a: InitialiseVehicleEventSound(s, this, 3, 0, (float)fe[0x5a]); AESoundManager.RequestNewSound(&s); break;
    case 0x5b: InitialiseVehicleEventSound(s, this, 2, 0x44, (float)fe[0x5b]); AESoundManager.RequestNewSound(&s); break;
    case 0x5c: InitialiseVehicleEventSound(s, this, 2, 0x35, (float)fe[0x5c]); AESoundManager.RequestNewSound(&s); break;
    case 0x63: {
        float base = (float)fe[0x63];
        if (gTimeMs_501 < m_TimeSplashLastTriggered + g_93c0e8 || !(g_93c0e0 <= a))
            break;
        float f = a / g_93c0e4, c = f < 1.0f ? f : 1.0f;
        if (c < 0.0)
            break;
        if (!(1.0f <= f) && !(9.999999747378752e-06f < c))
            break;
        if (!(gUnderWaterness < 0.5f))
            break;
        InitialiseVehicleEventSound(s, this, 2, 0x42, (float)(AudioLog10(c) * 20.0 + base + g_bfaf8c));
        AESoundManager.RequestNewSound(&s);
        m_TimeSplashLastTriggered = gTimeMs_501;
        break;
    }
    case 0x64:
        v = (float)fe[100];
        if (m_DummySlot == -1 || !gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short&)m_DummyEngineBank, m_DummySlot))
            break;
        sfx = (short)RandomTrackIndex(3, 5);
        InitialiseVehicleEventSound(s, this, m_DummySlot, sfx, v);
        s.m_Speed = 1.0f;
        s.m_SpeedVariance = 0.1f;
        s.m_RollOffFactor = 2.0f;
        AESoundManager.RequestNewSound(&s);
        break;
    case 0x66:
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x8f, 5))
            break;
        v = (float)fe[0x66];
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
        InitialiseVehicleEventSound(s, this, 0x13, 0x25, (float)fe[0x67]);
        s.m_SpeedVariance = 0.05f;
        s.m_RollOffFactor = 2.0f;
        s.m_Event = 0x67;
        AESoundManager.RequestNewSound(&s);
        break;
    case 0x6b: case 0x6c: case 0x6d: case 0x6e: case 0x6f: {
        float add;
        switch (ev) {
        case 0x6b: add = g_93c55c; sfx = 0x26; break;
        case 0x6c: add = g_93c560; sfx = 0x1f; break;
        case 0x6d: add = g_bfb068; sfx = 0x2c; break;
        case 0x6e: add = g_bfb064; sfx = 0x2c; break;
        default: add = g_93c558; sfx = 0x26; break;
        }
        v = (float)fe[ev] + add;
        if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity((short)ev, this))
            break;
        InitialiseVehicleEventSound(s, this, 0x13, sfx, v);
        s.m_SpeedVariance = 0.05f;
        s.m_RollOffFactor = 2.0f;
        if (ev == 0x6d || ev == 0x6e) {
            s.m_Flags = 0x20;
            s.m_PlayTime = 0;
        }
        s.m_Event = ev;
        AESoundManager.RequestNewSound(&s);
        break;
    }
    case 0x71: case 0x72:
        v = (float)fe[ev];
        if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0x71, this) || AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0x72, this)
            || !gAudioHardware_bd6f60.IsSoundBankLoaded(0x8f, 5))
            break;
        InitialiseVehicleEventSound(s, this, 5, 0x46, v);
        s.m_Speed = ev == 0x71 ? 0.56f : 0.5f;
        s.m_SpeedVariance = 0.05f;
        s.m_RollOffFactor = 2.0f;
        s.m_Flags = 0x80;
        s.RegisterWithPhysicalEntity(m_Entity);
        s.m_Event = ev;
        AESoundManager.RequestNewSound(&s);
        break;
    case 0x73:
        v = (float)fe[0x73];
        if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0x73, this) || !gAudioHardware_bd6f60.IsSoundBankLoaded(0x45, 0x28))
            break;
        InitialiseVehicleEventSound(s, this, 0x28, 4, v);
        s.m_SpeedVariance = 0.05f;
        s.m_RollOffFactor = 2.0f;
        s.m_Flags = 0x80;
        s.RegisterWithPhysicalEntity(m_Entity);
        s.m_Event = 0x73;
        AESoundManager.RequestNewSound(&s);
        break;
    case 0x77: case 0x78: case 0x79: case 0x7a: {
        v = (float)fe[ev];
        if (m_AuSettings.VehicleAudioType == 1)
            v = (float)(v - 3.0);
        else if (m_AuSettings.VehicleAudioType == 2)
            v = (float)(v - 6.0);
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x27, 2))
            break;
        float speed = 1.0f;
        short tail = 0;
        if (ev == 0x77) {
            if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0x77, this))
                speed = 0.94f;
            else {
                tail = 0x28;
                speed = 0.8f;
            }
            InitialiseVehicleEventSound(s, this, 2, 0x1d, v);
        } else if (ev == 0x78)
            InitialiseVehicleEventSound(s, this, 2, (short)RandomTrackIndex(0x2f, 0x31), v);
        else
            InitialiseVehicleEventSound(s, this, 2, ev == 0x79 ? 0x21 : 0x1f, (float)(v - 2.0));
        s.m_Speed = speed;
        s.m_SpeedVariance = 0.06f;
        s.m_RollOffFactor = 1.5f;
        s.m_Flags = 0x20;
        s.m_PlayTime = tail;
        s.m_Event = ev == 0x78 ? 0x79 : ev; // sic: 0x78 tags its sound 0x79
        AESoundManager.RequestNewSound(&s);
        if (ev == 0x79 || ev == 0x7a) {
            InitialiseVehicleEventSound(s, this, 2, (short)RandomTrackIndex(0x14, 0x1c), v);
            s.m_Speed = 1.0f;
            s.m_SpeedVariance = 0.06f;
            s.m_RollOffFactor = 1.5f;
            s.m_Flags = 0x20;
            s.m_PlayTime = ev == 0x79 ? 0x37 : 0x19;
            s.m_Event = ev;
            AESoundManager.RequestNewSound(&s);
        }
        break;
    }
    }
}

extern char* gVehicleFrontendVolumes;              // 0xc5d0fc (+0x4d: the engine volume offset byte)
extern float gVehVolDrop;        // 0x93c0bc
// 0x503200
void CAEVehicleAudioEntity::Initialise(CVehicle* vehicle) {
    m_CrzCount = 0.0f;
    m_DummySlot = -1;
    m_RainDropCounter = 0;
    m_DoCountStalls = 0;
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
    int model = vehicle->m_modelIndex;
    memcpy(&m_AuSettings, &gVehicleAudioSettings[model - 400], sizeof(m_AuSettings));
    m_HasSiren = vehicle->UsesSiren();
    if (m_AuSettings.RadioType == 2)
        m_AuSettings.RadioStation = 0xd;
    m_EventVolume = (float)(int)gVehicleFrontendVolumes[0x4d];
    switch (model) {
    case 0x1c0: case 0x1c9: case 0x1ce: case 0x1e5: case 0x212:
    case 0x21b: case 0x23b: case 0x23c: case 0x23e: case 0x247:
        m_IsSingleGear = 1;
        break;
    default:
        m_IsSingleGear = 0;
    }
    short bank;
    switch (m_AuSettings.VehicleAudioType) {
    case VEHICLE_AUDIO_CAR:
        m_EventVolume = m_EventVolume - gVehVolDrop;
    case VEHICLE_AUDIO_BOAT:
        bank = m_AuSettings.DummyBank;
        m_DummyEngineBank = bank;
        m_PlayerEngineBank = m_AuSettings.PlayerBank;
        if (!m_IsInitialised && bank != -1 && bank != 0x81)
            m_DummySlot = RequestBankSlot(bank);
        break;
    case VEHICLE_AUDIO_BIKE:
        m_PlayerEngineBank = m_AuSettings.PlayerBank;
        m_EventVolume = m_EventVolume - gVehVolDrop;
        goto common;
    case VEHICLE_AUDIO_BICYCLE:
        m_PlayerEngineBank = m_AuSettings.PlayerBank;
        goto common;
    case VEHICLE_AUDIO_SPECIAL:
        m_PlayerEngineBank = m_AuSettings.PlayerBank;
        m_EventVolume = m_EventVolume - gVehVolDrop;
    common:
        bank = m_AuSettings.DummyBank;
        m_DummyEngineBank = bank;
        if (!m_IsInitialised && bank != -1)
            m_DummySlot = RequestBankSlot(bank);
        break;
    case VEHICLE_AUDIO_HELICOPTER:
    case VEHICLE_AUDIO_SEAPLANE:
        m_DummyEngineBank = m_AuSettings.DummyBank;
        m_PlayerEngineBank = m_AuSettings.PlayerBank;
        m_IsInitialised = 1;
        return;
    case VEHICLE_AUDIO_PLANE:
        bank = m_AuSettings.DummyBank;
        m_DummyEngineBank = bank;
        m_PlayerEngineBank = m_AuSettings.PlayerBank;
        if (bank != -1 && !m_IsInitialised)
            m_DummySlot = RequestBankSlot(bank);
        break;
    case VEHICLE_AUDIO_TRAIN:
        bank = m_AuSettings.DummyBank;
        m_DummyEngineBank = bank;
        m_PlayerEngineBank = m_AuSettings.PlayerBank;
        if (!m_IsInitialised && bank != -1 && bank != 0x81)
            m_DummySlot = RequestBankSlot(bank);
        break;
    default:
        return;
    }
    m_IsInitialised = 1;
}

// Per-frame vehicle playback; parameters use the shared 0x4c record.
extern CSurfaceInfos gSurfaceInfos; // 0xc0c750
float AudioLog10(float a);                 // 0x4e44b0 (linear to dB)
int RandomTrackIndex(int a, int b);          // 0x4e4240 (random in [a, b])
extern float g_93c040; // 0x93c040
extern float g_93c044; // 0x93c044
extern float g_93c048; // 0x93c048
extern float g_93c04c; // 0x93c04c
extern float g_93c050; // 0x93c050
extern float g_93c054; // 0x93c054
extern float g_93c058; // 0x93c058
extern float g_93c05c; // 0x93c05c
extern float g_93c060; // 0x93c060
extern float g_93c064; // 0x93c064
extern float g_93c068; // 0x93c068
extern float g_93c06c; // 0x93c06c
extern float g_93c070; // 0x93c070
extern float g_93c074; // 0x93c074
extern float g_93c078; // 0x93c078
extern float g_93c07c; // 0x93c07c
extern float g_93c080; // 0x93c080
extern float g_93c084; // 0x93c084
extern float g_93c088; // 0x93c088
extern float g_93c08c; // 0x93c08c
extern float g_bfaf94; // 0xbfaf94
extern float g_bfaf98; // 0xbfaf98
extern float g_93c230; // 0x93c230
extern float g_93c234; // 0x93c234
extern float g_93c238; // 0x93c238
extern float g_93bf4c; // 0x93bf4c
extern float g_93bf50; // 0x93bf50
extern float g_c0fd58;              // 0xc0fd58
extern unsigned gTimeMs_504;                // 0xc0fd74
extern char* gFrontendVolumes_504;          // 0xc5d0fc
extern char gHornPatterns_8ad4bc[];         // 0x8ad4bc
static inline CVector* GetVehicleAudioPosition(CEntity* v) {
    return v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement;
}

// the engine twin loop (bank 0x13, sfx and sfx + 1) restarted when sfx changes, else updated
// 0x504060
void CAEVehicleAudioEntity::PlaySkidSound(short sfx, float speed, float vol) {
    CAESound unused;
    vol = m_EventVolume + vol;
    if (m_SurfaceSoundType == sfx) {
        if (m_SurfaceSoundType != -1) {
            CVector* p = GetVehicleAudioPosition(((CEntity*)m_Entity));
            m_twinLoop.UpdateTwinLoopSound(*p, vol, speed);
        }
    } else {
        if (m_twinLoop.m_IsInUse)
            m_twinLoop.StopSoundAndForget();
        m_SurfaceSoundType = sfx;
        if (sfx != -1) {
            m_twinLoop.Initialise(0x13, sfx, sfx + 1, this, 200, 1000, -1, -1);
            CVector* p = GetVehicleAudioPosition(((CEntity*)m_Entity));
            m_twinLoop.PlayTwinLoopSound(*p, vol, speed, g_93c068, 1.0f, 0);
        }
    }
}

// a looped bank 0x13 sound kept in slot/sound (+0x15c/+0x160, +0x164/+0x168): restarted on a new sfx
__forceinline void UpdateVehicleLoopSound(CAEVehicleAudioEntity* self, short& soundType, CAESound*& cur, short sfx, float speed,
                                 float vol, const float& a18) {
    CAESound s;
    vol = self->m_EventVolume + vol;
    if (soundType == sfx) {
        if (-1 != soundType && cur) {
            cur->m_Speed = speed;
            cur->m_Volume = vol;
        }
    } else {
        if (cur) {
            cur->SetFlags(4, 0);
            cur->StopSound();
            cur = 0;
        }
        soundType = sfx;
        if (sfx != -1) {
            CVector* p = GetVehicleAudioPosition((CEntity*)self->m_Entity);
            s.Initialise(0x13, sfx, self, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            s.m_Speed = speed;
            s.m_RollOffFactor = a18;
            s.m_Flags = 4;
            s.m_Volume = vol;
            cur = AESoundManager.RequestNewSound(&s);
        }
    }
}
// 0x5041b0
void CAEVehicleAudioEntity::PlayRoadNoiseSound(short sfx, float speed, float vol) { UpdateVehicleLoopSound(this, m_RoadNoiseSoundType, m_RoadNoiseSound, sfx, speed, vol, g_93c080); }
// 0x504310
void CAEVehicleAudioEntity::PlayFlatTyreSound(short sfx, float speed, float vol) { UpdateVehicleLoopSound(this, m_FlatTireSoundType, m_FlatTireSound, sfx, speed, vol, g_93c08c); }

// skid / wheel spin on wet or soft ground: sfx 0x15 / 0x16 by the surface under the vehicle (+0xba)
// 0x504770
void CAEVehicleAudioEntity::ProcessVehicleRoadNoise(tVehicleAudioParams* params) {
    float vol = -100.0f, speed = 1.0f;
    short sfx = -1;
    CVehicle* v = params->Vehicle;
    char on;
    if (params->BaseVehicleType == 0)
        on = (char)((CAutomobile*)v)->m_nNumContactWheels;
    else if (params->BaseVehicleType == 9)
        on = (char)((CBike*)v)->m_nNoOfContactWheels;
    else
        on = 4;
    short model = v->m_modelIndex;
    bool always = model == 0x1b3 || model == 0x1c2 || model == 0x248 || model == 0x24f;
    if ((always || params->Transmission) && on) {
        float f = fabsf(params->Speed);
        if (0.0f < f) {
            f = f + f;
            if (1.0f < f)
                f = 1.0f;
            float r = sqrtf(f) / g_93c07c;
            if (r < 1.0f)
                r = 1.0f;
            speed = (float)(r * 0.5 + 0.75);
            unsigned char surf = (unsigned char)(char)v->m_nContactSurface;
            float base;
            if (gSurfaceInfos.IsAudioGrass(surf) || gSurfaceInfos.IsAudioLongGrass((unsigned char)(char)params->Vehicle->m_nContactSurface)) {
                speed = g_93c070 * speed;
                base = g_bfaf98 + g_93c06c;
                sfx = 0x15;
            } else if (gSurfaceInfos.IsAudioGravel((unsigned char)(char)params->Vehicle->m_nContactSurface)
                       || gSurfaceInfos.IsAudioSand((unsigned char)(char)params->Vehicle->m_nContactSurface)
                       || gSurfaceInfos.Func_577270((unsigned char)(char)params->Vehicle->m_nContactSurface)) {
                sfx = 0x16;
                speed = g_93c078 * speed;
                base = g_93c074 + g_93c06c;
            } else {
                base = g_93c06c;
                sfx = 0x15;
            }
            if (7.999999797903001e-05f < f)
                vol = (float)(AudioLog10(f) * 20.0 + base);
        }
    }
    PlayRoadNoiseSound(sfx, speed, vol);
}

// a burst tyre (wheel state 1) turning: sfx 4, louder with the speed
// 0x5045c0
void CAEVehicleAudioEntity::ProcessVehicleFlatTyre(tVehicleAudioParams* params) {
    float vol = -100.0f;
    bool hit = false;
    switch (m_AuSettings.VehicleAudioType) {
    case 0:
        for (unsigned char w = 0; w < 4; w++)
            if (((CAutomobile*)params->Vehicle)->m_damageManager.GetWheelStatus(w) == 1 && !(((CAutomobile*)params->Vehicle)->m_WheelCounts[w] <= 0.0f)) {
                hit = true;
                break;
            }
        break;
    case 1:
    case 2:
        for (unsigned char w = 0; w < 2; w++)
            if (((CBike*)params->Vehicle)->m_wheelStatus[w] == 1 && 0.0f < ((CBike*)params->Vehicle)->m_contactTime[w]) {
                hit = true;
                break;
            }
        break;
    case 3: case 4: case 5: case 6: case 7: case 8:
        break;
    case 9:
        if (params->Vehicle->m_modelIndex == 0x1c9)
            for (unsigned char w = 0; w < 4; w++)
                if (((CAutomobile*)params->Vehicle)->m_damageManager.GetWheelStatus(w) == 1 && ((CAutomobile*)params->Vehicle)->m_WheelCounts[w] > 0.0f) {
                    hit = true;
                    break;
                }
        break;
    }
    if (!hit) {
        PlayFlatTyreSound(-1, 1.0f, -100.0f);
        return;
    }
    float f = (float)(fabsf(params->Speed) / (params->Transmission->m_MaxVelocity * 0.30000001192092896));
    if (1.0f < f)
        f = 1.0f;
    float speed = f * g_93c084 + 1.0f;
    if (0.0f < f)
        vol = (float)(AudioLog10(f) * 20.0 + g_93c088);
    PlayFlatTyreSound(4, speed, vol);
}

// the tyre skid sounds: the wheels' skid values (by wheel state and the drive type F / R / 4) summed,
// sfx 6 / 8 / 0x18 by the surface (0 for bikes in mode 2)
// 0x504b90
void CAEVehicleAudioEntity::ProcessVehicleSkidding(tVehicleAudioParams* params) {
    float speedOut = 1.0f;
    bool notTank = true;
    short sfx = -1;
    float base = 0.0f;
    float sum;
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
        states = (((CBike*)v)->m_wheelState);
        n = 2;
        skids = ((CBike*)v)->m_contactTime;
        if (stateRear == 2)
            notTank = false;
    } else {
        skidType = ((CAutomobile*)v)->m_GasPedalAudioRevs;
        on = (char)((CAutomobile*)v)->m_nNumContactWheels;
        states = (((CAutomobile*)v)->m_WheelStates);
        skids = ((CAutomobile*)v)->m_WheelCounts;
        n = 4;
        if (((CAutomobile*)v)->m_WheelStates[1] == 2)
            notTank = false;
        else {
            stateRear = ((CAutomobile*)v)->m_WheelStates[3];
            if (stateRear == 2)
                notTank = false;
        }
    }
    if (!on || g_c0fd58 == 0.0f || n == 0)
        sum = 0.0f;
    else {
        sum = 0.0f;
        for (unsigned char i = 0; i < n; i++) {
            int st = states[i];
            if (st && 0.0f < skids[i] && (!notTank || (i != 0 && i != 2) || st != 2)) {
                CTransmission* tr = params->Transmission;
                char drive = tr->m_nDriveType;
                float one = 0.0f;
                if (drive == '4')
                    one = GetVehicleNonDriveWheelSkidValue(params->Vehicle, st, skidType, tr, params->Speed);
                else if (drive == 'F')
                    one = (i == 0 || i == 2) ? GetVehicleNonDriveWheelSkidValue(params->Vehicle, st, skidType, tr, params->Speed)
                                             : GetVehicleDriveWheelSkidValue(params->Vehicle, st, tr, params->Speed);
                else if (drive == 'R')
                    one = (i == 1 || i == 3) ? GetVehicleNonDriveWheelSkidValue(params->Vehicle, st, skidType, tr, params->Speed)
                                             : GetVehicleDriveWheelSkidValue(params->Vehicle, st, tr, params->Speed);
                sum += one;
            }
        }
        if (0.0f < sum) {
            if (m_AuSettings.VehicleAudioType == 2) {
                sfx = 0;
                speedOut = g_93c05c * sum + g_93c058;
                base = g_93c064;
            } else {
                unsigned char surf = (unsigned char)(char)params->Vehicle->m_nContactSurface;
                if (gSurfaceInfos.IsAudioGrass(surf) || gSurfaceInfos.IsAudioLongGrass((unsigned char)(char)params->Vehicle->m_nContactSurface)) {
                    sfx = 6;
                    speedOut = g_93c048 + sum * g_93c04c;
                    base = -12.0f;
                } else if (gSurfaceInfos.IsAudioGravel((unsigned char)(char)params->Vehicle->m_nContactSurface)
                           || gSurfaceInfos.IsAudioSand((unsigned char)(char)params->Vehicle->m_nContactSurface)
                           || gSurfaceInfos.Func_577270((unsigned char)(char)params->Vehicle->m_nContactSurface)) {
                    sfx = 8;
                    speedOut = g_93c040 + sum * g_93c044;
                    base = -9.0f;
                } else {
                    sfx = 0x18;
                    speedOut = g_93c050 + sum * g_93c054;
                    if (m_AuSettings.VehicleAudioType == 1)
                        speedOut = (float)(speedOut * 1.2000000476837158);
                }
                if (m_AuSettings.VehicleAudioType == 5 || m_AuSettings.VehicleAudioType == 4)
                    base = g_93c060 + base;
            }
        }
    }
    float vol;
    if (9.999999747378752e-06f < sum / (float)n
        && (vol = (float)(g_bfaf94 + base + AudioLog10(sum / (float)n) * 20.0), -100.0 <= vol)) {
    } else {
        sfx = -1;
        vol = -100.0f;
    }
    PlaySkidSound(sfx, speedOut, vol);
}

extern float g_93c698; // 0x93c698
extern float g_93c100; // 0x93c100
extern float g_93c3b0; // 0x93c3b0
extern float g_93c3ac; // 0x93c3ac
extern float g_93c394; // 0x93c394
extern float g_93c38c; // 0x93c38c
extern float g_93c39c; // 0x93c39c
extern float g_93c3a4; // 0x93c3a4
extern float g_bfb054; // 0xbfb054
extern float g_bfb058; // 0xbfb058
extern float g_bfb05c; // 0xbfb05c
extern float g_bfb060; // 0xbfb060
extern float g_93c36c; // 0x93c36c
extern float g_93c364; // 0x93c364
extern float g_93c374; // 0x93c374
extern float g_bfb044; // 0xbfb044
extern float g_bfb048; // 0xbfb048
extern float g_bfb04c; // 0xbfb04c
extern float g_bfb050; // 0xbfb050
extern float g_93c378; // 0x93c378
extern float g_93c380; // 0x93c380
extern float g_93c388; // 0x93c388
extern float g_93bfa4; // 0x93bfa4
extern float g_93bfa8; // 0x93bfa8
extern float g_93c3bc; // 0x93c3bc
extern float g_93c3b4; // 0x93c3b4
extern float g_93c3b8; // 0x93c3b8
extern float g_93c3c0; // 0x93c3c0
extern float g_93c3c4; // 0x93c3c4
extern float g_93c3c8; // 0x93c3c8
extern float g_93c3cc; // 0x93c3cc
extern float g_93c3d0; // 0x93c3d0
extern float g_93c3d4; // 0x93c3d4
extern float g_93c3d8; // 0x93c3d8
extern float g_93c3dc; // 0x93c3dc
extern float g_93c3e0; // 0x93c3e0
extern float g_93c3e4; // 0x93c3e4
extern float g_93c3e8; // 0x93c3e8
extern float g_93c3ec; // 0x93c3ec
extern float g_93c3f0; // 0x93c3f0
extern float g_93c3f4; // 0x93c3f4
extern float g_93c3f8; // 0x93c3f8
extern float g_93c3fc; // 0x93c3fc
extern float g_93c400; // 0x93c400
extern float g_93c404; // 0x93c404
extern float g_93c408; // 0x93c408
extern float g_93c40c; // 0x93c40c
extern float g_93c264; // 0x93c264
extern short g_93c0fc; // 0x93c0fc

// the sound request at +0x8 with the position passed by value (0x4fbd90 takes a CVector, not x, y, z)


// a random engine-ignition sputter (bank 6, sfx 0xc-0xf, event 0x8e) every 0x93c0fc calls
// 0x504f70
void CAEVehicleAudioEntity::ProcessRainOnVehicle(tVehicleAudioParams* params) {
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x69, 6))
        return;
    float vol = g_93c698;
    if (!(-100.0 < vol))
        return;
    m_RainDropCounter++;
    vol = vol + g_93c100;
    if (m_RainDropCounter < g_93c0fc)
        return;
    m_RainDropCounter = 0;
    short sfx = (short)RandomTrackIndex(0xc, 0xf);
    m_Sound.Initialise(6, sfx, this, *GetVehicleAudioPosition(((CEntity*)m_Entity)), vol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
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
static inline float GetVehicleAccelerationRatio(tVehicleAudioParams* params) {
    if (!params->Transmission)
        return 0.0f;
    float f = fabsf(params->Speed / params->Transmission->m_MaxVelocity);
    float c = f;
    if (1.0f < f)
        c = 1.0f;
    if (c < 0.0)
        return 0.0f;
    if (1.0f < f)
        f = 1.0f;
    return f;
}

// the engine damage sounds by the health (+0x4c0) and the flag +0x42b bit 6: slot 9 (bank 0x8f) and
// slot 10 (bank 0x8a)
// 0x506a50
void CAEVehicleAudioEntity::ProcessEngineDamage(tVehicleAudioParams* params) {
    float h = params->Vehicle->m_fHealth;
    bool a, b;
    if (h < 250.0) {
        a = true;
        b = true;
    } else if (h < 390.0f) {
        a = true;
        b = true;
    } else {
        a = h < 460.0 ? true : h < 650.0f;
        b = false;
    }
    if (((unsigned char*)((CEntity*)m_Entity))[0x42b] & 0x40) {
        a = false;
        b = true;
    }
    if (m_AuSettings.VehicleAudioType)
        b = false;
    float f = GetVehicleAccelerationRatio(params);
    bool skip = false;
    if (!m_IsWreckedVehicle) {
        if (a) {
            UpdateGenericVehicleSound(9, 5, 0x8f, 0x1c, f * g_bfb048 + g_93c36c, g_bfb044 * f + g_93c364, g_93c374);
            skip = true;
        }
    } else
        b = false;
    if (!skip)
        StopVehicleLoopSound(m_EngineSounds[9].Sound);
    if (b && (params->Vehicle->m_vehicleFlagBytes[0] & 0x10)) {
        float vol = g_bfb04c * f + g_93c378;
        float speed = f * g_bfb050 + g_93c380;
        if (((unsigned char*)((CEntity*)m_Entity))[0x42b] & 0x40) {
            vol = vol - g_93bfa4;
            speed = g_93bfa8 * speed;
        }
        UpdateGenericVehicleSound(10, 0x13, 0x8a, 2, speed, vol, g_93c388);
        return;
    }
    StopVehicleLoopSound(m_EngineSounds[10].Sound);
}

// the nitro loops (slots 7 and 8) while the vehicle's nitro is on (+0x38c bit 19, +0x8a4 < 0)
// 0x506cb0
void CAEVehicleAudioEntity::ProcessNitro(tVehicleAudioParams* params) {
    CVehicle* v = params->Vehicle;
    if (!(v->m_nHandlingFlags & 0x80000) || 0.0f <= ((CAutomobile*)v)->m_fTireTemperature || !(v->m_vehicleFlagBytes[0] & 0x10)
        || (v->m_vehicleFlagBytes[3] & 0x40)) {
        if (m_NitroOnLastFrame) {
            StopVehicleLoopSound(m_EngineSounds[7].Sound);
            StopVehicleLoopSound(m_EngineSounds[8].Sound);
        }
        m_NitroOnLastFrame = 0;
        m_CurrentNitroRatio = -1.0f;
        return;
    }
    if (!m_NitroOnLastFrame)
        AddAudioEvent(0x66, 0.0f);
    float t = (float)(params->ThisAccel / 255.0);
    float cur = m_CurrentNitroRatio;
    if (cur < 0.0f) {
        m_CurrentNitroRatio = t;
        cur = t;
    }
    float n;
    if (!(cur < t)) {
        n = cur - g_93c3b0;
        if (!(t <= n))
            n = t;
    } else {
        n = cur + g_93c3ac;
        if (!(n <= t))
            n = t;
    }
    m_CurrentNitroRatio = n;
    float v2 = g_bfb060 * n + g_93c3a4;
    float s2 = g_bfb05c * n + g_93c39c;
    UpdateGenericVehicleSound(7, 5, 0x8f, 10, n * g_bfb058 + g_93c394, g_bfb054 * n + g_93c38c, 3.0f);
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
    float d = (float)((int)((CAutomobile*)v)->m_wMiscComponentAngle - (int)((CAutomobile*)v)->m_wMiscComponentAnglePrev) / g_93c3bc;
    float a = GetAbsoluteAudioValue(d);
    if (m_MovingPartSmoothedSpeed < a)
        m_MovingPartSmoothedSpeed = m_MovingPartSmoothedSpeed + g_93c3b4 > a ? a : m_MovingPartSmoothedSpeed + g_93c3b4;
    else
        m_MovingPartSmoothedSpeed = m_MovingPartSmoothedSpeed - g_93c3b8 < a ? a : m_MovingPartSmoothedSpeed - g_93c3b8;
    short slot, bank, sfx;
    double db;
    float vol, speed;
    switch (params->Vehicle->m_modelIndex) {
    case 0x196:
        slot = 0x13;
        bank = 0x8a;
        sfx = 0xf;
        if (0.0f < d) { speed = g_93c3f8; db = AudioLog10(m_MovingPartSmoothedSpeed) * 20.0 + g_93c3f0; }
        else { speed = g_93c3fc; db = AudioLog10(m_MovingPartSmoothedSpeed) * 20.0 + g_93c3f4; }
        break;
    case 0x1bb:
        slot = 0x13;
        bank = 0x8a;
        sfx = 0xf;
        if (0.0f < d) { speed = g_93c3d8; db = AudioLog10(m_MovingPartSmoothedSpeed) * 20.0 + g_93c3d0; }
        else { speed = g_93c3dc; db = AudioLog10(m_MovingPartSmoothedSpeed) * 20.0 + g_93c3d4; }
        break;
    case 0x1e6:
        slot = 0x13;
        bank = 0x8a;
        sfx = 0xf;
        if (0.0f < d) { speed = g_93c3e8; db = AudioLog10(m_MovingPartSmoothedSpeed) * 20.0 + g_93c3e0; }
        else { speed = g_93c3ec; db = AudioLog10(m_MovingPartSmoothedSpeed) * 20.0 + g_93c3e4; }
        break;
    case 0x212:
        slot = m_DummySlot;
        bank = 0x39;
        sfx = 2;
        if (0.0f < d) { speed = g_93c3c8; db = AudioLog10(m_MovingPartSmoothedSpeed) * 20.0 + g_93c3c0; }
        else { speed = g_93c3cc; db = AudioLog10(m_MovingPartSmoothedSpeed) * 20.0 + g_93c3c4; }
        break;
    case 0x250:
        slot = 0x13;
        bank = 0x8a;
        sfx = 0xf;
        if (0.0f < d) { speed = g_93c408; db = AudioLog10(m_MovingPartSmoothedSpeed) * 20.0 + g_93c400; }
        else { speed = g_93c40c; db = AudioLog10(m_MovingPartSmoothedSpeed) * 20.0 + g_93c404; }
        break;
    default:
        return; // 0x20c too (sic: let through by the first test, no case)
    }
    vol = (float)db;
    if (vol <= -100.0) {
        StopVehicleLoopSound(m_EngineSounds[11].Sound);
        return;
    }
    UpdateGenericVehicleSound(0xb, slot, bank, sfx, speed, vol, 1.5f);
}

// the engine twin loop of bank 0x28 slot +0xde (when loaded), as 0x504060
// 0x5062c0
void CAEVehicleAudioEntity::PlayTrainBrakeSound(int sfx, float speed, float vol) {
    CAESound unused;
    if (m_PlayerEngineBank == -1 || !gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short&)m_PlayerEngineBank, 0x28))
        return;
    vol = m_EventVolume + vol;
    short s = (short)sfx;
    if (m_SurfaceSoundType == s) {
        if (m_SurfaceSoundType != -1) {
            CVector* p = GetVehicleAudioPosition(((CEntity*)m_Entity));
            m_twinLoop.UpdateTwinLoopSound(*p, vol, speed);
        }
    } else {
        if (m_twinLoop.m_IsInUse)
            m_twinLoop.StopSoundAndForget();
        m_SurfaceSoundType = s;
        if (s != -1) {
            m_twinLoop.Initialise(0x28, s, s + 1, this, 200, 1000, -1, -1);
            CVector* p = GetVehicleAudioPosition(((CEntity*)m_Entity));
            m_twinLoop.PlayTwinLoopSound(*p, vol, speed, g_93c264, 1.0f, 0);
        }
    }
}

extern float g_bfafbc; // 0xbfafbc
extern float g_bfafc0; // 0xbfafc0
extern float g_bfafc4; // 0xbfafc4
extern float g_bfafc8; // 0xbfafc8
extern float g_93bf54; // 0x93bf54
extern float g_93bf5c; // 0x93bf5c
extern float g_93bf6c; // 0x93bf6c
extern float g_93bf74; // 0x93bf74
extern float g_93bfa0; // 0x93bfa0
extern float g_93bf8c; // 0x93bf8c
extern float g_93bf90; // 0x93bf90
extern float g_93c444[]; // 0x93c444 (5-point curve)
extern float g_93c46c[]; // 0x93c46c
extern float g_93c494[]; // 0x93c494
extern float g_93c4bc[]; // 0x93c4bc
float GetPiecewiseLinear(float x, int n, float* curve); // 0x4e43e0 (piecewise curve)
static inline float ClampAudioRatio(float f) {
    if (1.0f <= f)
        return 1.0f;
    if (0.0f <= f)
        return f;
    return 0.0f;
}
static inline float AdjustEngineVolumeForPedState(CAEVehicleAudioEntity* self, float v) {
    CVehicle* veh = (CVehicle*)self->m_Entity;
    if ((unsigned char)veh->m_vehicleFlagBytes[3] & 0x40)
        v = v - g_93bfa4;
    if (veh->m_pVehicleBeingTowed)
        v = g_93bfa0 + v;
    return v;
}

// the gas-off engine loop's volume / speed (0x500d00) for the gas pedal a and the fade b
// 0x500be0
float CAEVehicleAudioEntity::GetVolumeForDummyIdle(float a, float b) {
    if (((CEntity*)m_Entity)->m_modelIndex == 0x1c9)
    {
        b = (float)(g_93bf5c - 30.0);
        return b;
    }
    double x = a / g_93bf4c;
    a = 1.0 <= x ? 1.0 : 0.0 <= x ? x : 0.0;
    a = a * g_bfafc0 + g_93bf5c;
    if (m_State == VEHICLE_ENGINE_DUMMY_CRUISE) {
        b = GetPiecewiseLinear(b, 5, g_93c444);
        b = AudioLog10(b) * 20.0;
    } else if (0.99 < b)
        b = 0.0f;
    else
        b = AudioLog10(b) * 10.0;
    a = AdjustEngineVolumeForPedState(this, a);
    return (float)(b + a + m_AuSettings.EngineVolumeOffset);
}

// 0x500d00
float CAEVehicleAudioEntity::GetFrequencyForDummyIdle(float a, float b) {
    if (((CEntity*)m_Entity)->m_modelIndex == 0x1c9)
        return 1.0f;
    double x = a / g_93bf4c;
    a = x < 1.0 ? (x < 0.0 ? 0.0 : x) : 1.0;
    a = a * g_bfafbc + g_93bf54;
    if (m_State == VEHICLE_ENGINE_DUMMY_CRUISE)
        b = GetPiecewiseLinear(b, 5, g_93c46c);
    else
        b = 1.0f;
    if (((unsigned char*)m_Entity)[0x42b] & 0x40)
        a = g_93bfa8 * a;
    return a * b;
}

// the gas-on engine loop's volume / speed (0x500ed0)
// 0x500dc0
float CAEVehicleAudioEntity::GetVolumeForDummyRev(float a, float b) {
    float v = ClampAudioRatio((a - g_93bf50) / (1.0f - g_93bf50)) * g_bfafc8 + g_93bf74;
    double d;
    if (m_State == VEHICLE_ENGINE_DUMMY_CRUISE) {
        if (0.99 < b)
            d = 0.0;
        else
            d = AudioLog10(GetPiecewiseLinear(b, 5, g_93c494)) * 20.0;
    } else
        d = AudioLog10(1.0f - b) * 10.0;
    v = AdjustEngineVolumeForPedState(this, v);
    return (float)((float)d + v + m_AuSettings.EngineVolumeOffset);
}

// 0x500ed0
float CAEVehicleAudioEntity::GetFrequencyForDummyRev(float a, float b) {
    float v = ClampAudioRatio((a - g_93bf50) / (1.0f - g_93bf50)) * g_bfafc4 + g_93bf6c;
    float k = (m_State != VEHICLE_ENGINE_DUMMY_CRUISE || 0.99 < b) ? 1.0f : GetPiecewiseLinear(b, 5, g_93c4bc);
    if (((unsigned char*)m_Entity)[0x42b] & 0x40)
        v = g_93bfa8 * v;
    return k * v;
}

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
    m_TimeACStopped = gTimeMs_504;
    m_ACPlayPositionThisFrame = -1;
    m_ACPlayPositionLastFrame = -1;
    if (len > 0) {
        float r = (float)m_ACPlayPositionWhenStopped / (float)len;
        float one = 1.0f;
        float* pr = &r;
        *pr = *pr < one ? *pr : one;
        *pr = *pr < 0.0 ? 0.0f : (one < *pr ? one : *pr);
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
    vol = m_EventVolume + vol;
    CAESound*& cur = m_EngineSounds[s].Sound;
    if (cur) {
        cur->m_Speed = speed;
        cur->m_Volume = vol;
        return;
    }
    short sfx;
    float a18;
    if (s == 1) {
        sfx = 0;
        a18 = g_93bf90;
    } else if (s == 2) {
        sfx = 1;
        a18 = g_93bf8c;
    } else
        return;
    CVector* p = GetVehicleAudioPosition(((CEntity*)m_Entity));
    snd.Initialise(m_DummySlot, sfx, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
    snd.m_Speed = speed;
    snd.m_Flags = 4;
    snd.m_Volume = vol;
    snd.m_RollOffFactor = a18;
    cur = AESoundManager.RequestNewSound(&snd);
}

// 0x501c80
void CAEVehicleAudioEntity::GetHornState(char* out, tVehicleAudioParams* params) {
    if (m_IsWreckedVehicle) {
        *out = 0;
        return;
    }
    CVehicle* v = params->Vehicle;
    unsigned short h = (unsigned short&)v->m_nAlarmState;
    if ((h == 0 || h == 0xffff ||((unsigned char)v->m_typeStatus & 0xf8) == 0x28) && v->m_hornTimer) {
        if ((unsigned char)v->m_typeStatus & 0xf8) {
            // Matching: the clamp uses an unsigned dword despite the legacy signed timer field.
            if (0x2c < (unsigned&)v->m_hornTimer)
                v->m_hornTimer = (0x2c);
            if (params->Vehicle->m_hornTimer == 0x2c)
                params->Vehicle->m_nHornPattern = (char)RandomTrackIndex(0, 7);
            if (!gHornPatterns_8ad4bc[(unsigned char)params->Vehicle->m_nHornPattern * 0x2c - params->Vehicle->m_hornTimer]) {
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
    char hornVol = gFrontendVolumes_504[0x60];
    char sirenVol = gFrontendVolumes_504[0x61];
    char hornSfx = m_AuSettings.HornType;
    CAESound*& hornS = m_HornSound;
    CAESound*& sirenS = m_SirenSound;
    CAESound*& siren2S = m_FastSirenSound;
    bool start = false;
    float spd = 1.0f;
    if (!hornSfx) {
        if (!horn || m_IsHornOn) {
            float v = m_HornVolume - g_93c238;
            if (v <= -100.0f)
                v = -100.0f;
            m_HornVolume = v;
            if (hornS) {
                if (v <= -100.0f) {
                    hornS->StopSoundAndForget();
                    hornS = 0;
                } else
                    hornS->m_Volume = v;
            }
        } else {
            if (hornS) {
                hornS->StopSoundAndForget();
                hornS = 0;
            }
            m_HornVolume = (float)hornVol;
            if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x4a, 0x11) && !gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13))
                return;
            CVector* p = GetVehicleAudioPosition(((CEntity*)m_Entity));
            m_Sound.Initialise(0x11, (short)m_AuSettings.HornType, this, *p, m_HornVolume, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            start = true;
            spd = 1.0f;
        }
    } else if (!horn) {
        if (m_IsHornOn && hornS) {
            hornS->StopSoundAndForget();
            hornS = 0;
        }
    } else if (!m_IsHornOn) {
        if (hornSfx < 1 || hornSfx > 9)
            return;
        m_HornVolume = m_AuSettings.EngineVolumeOffset + (float)gFrontendVolumes_504[0x5f];
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x4a, 0x11) && !gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13))
            return;
        if (hornS)
            return;
        CVector* p = GetVehicleAudioPosition(((CEntity*)m_Entity));
        m_Sound.Initialise(0x11, (short)m_AuSettings.HornType, this, *p, m_HornVolume, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        start = true;
        spd = m_AuSettings.HornPitch;
    }
    if (start) {
        m_Sound.m_Speed = spd;
        m_Sound.m_Flags = 4;
        m_Sound.m_RollOffFactor = 2.5f;
        m_Sound.m_Doppler = g_93c230;
        hornS = AESoundManager.RequestNewSound(&m_Sound);
    }
    bool on1 = siren && !siren2;
    bool was1 = m_IsSirenOn && !m_IsFastSirenOn;
    if (on1) {
        if (!was1) {
            if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x4a, 0x11) || sirenS)
                return;
            short bank, sfx;
            if (params->Vehicle->m_modelIndex == 0x1a7) {
                if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x4f, 0x28))
                    return;
                bank = 0x28;
                sfx = 3;
            } else {
                bank = 0x11;
                sfx = 10;
            }
            CVector* p = GetVehicleAudioPosition(((CEntity*)m_Entity));
            m_Sound.Initialise(bank, sfx, this, *p, (float)sirenVol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            m_Sound.m_Speed = 1.0f;
            m_Sound.m_RollOffFactor = 3.0f;
            m_Sound.m_Flags = 4;
            m_Sound.m_Doppler = g_93c234;
            sirenS = AESoundManager.RequestNewSound(&m_Sound);
        }
    } else if (was1 && sirenS) {
        sirenS->StopSoundAndForget();
        sirenS = 0;
    }
    if (!siren2) {
        if (m_IsFastSirenOn && siren2S) {
            siren2S->StopSoundAndForget();
            siren2S = 0;
        }
    } else if (!m_IsFastSirenOn && gAudioHardware_bd6f60.IsSoundBankLoaded(0x4a, 0x11) && !siren2S) {
        CVector* p = GetVehicleAudioPosition(((CEntity*)m_Entity));
        m_Sound.Initialise(0x11, 0xb, this, *p, (float)sirenVol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        m_Sound.m_Speed = 1.0f;
        m_Sound.m_RollOffFactor = 3.0f;
        m_Sound.m_Flags = 4;
        m_Sound.m_Doppler = g_93c234;
        siren2S = AESoundManager.RequestNewSound(&m_Sound);
    }
}


extern char g_93bfb6; // 0x93bfb6 (driven-wheel skid sounds on)
extern char g_93bfb7; // 0x93bfb7 (free-wheel skid sounds on)
extern float g_93c0ec; // 0x93c0ec
extern float g_93c0f0; // 0x93c0f0
extern float g_93c0f4; // 0x93c0f4

// a driven wheel's skid amount by its state (1 by the skid value, 2 by the speed, 3 spinning)
// 0x501900
float CAEVehicleAudioEntity::GetVehicleNonDriveWheelSkidValue(CVehicle* v, int wheelState, float skid, CTransmission* transmission, float speed) {
    float r = 0.0f;
    if (!g_93bfb6)
        return r;
    switch (wheelState) {
    case 1:
        // the 0.4 / 0.6 constants are float literals widened to double in the original
        if ((double)0.4f < skid) {
            speed = (float)((skid - (double)0.4f) / (double)0.6f);
            r = (float)(speed * 0.75);
        }
        r = g_93c0f0 * r;
        break;
    case 2: {
        speed = (float)fabs((double)speed);
        if (1.0 < speed)
            r = 1.0f;
        else
            r = speed;
        speed = (float)(r * 0.75);
        r = speed * g_93c0ec;
        break;
    }
    case 3: {
        speed = fabsf(speed);
        if (speed > 0.04f)
            r = (float)(1.0 < speed * 5.0 ? 1.0 : speed * 5.0);
        r = g_93c0f4 * r;
        break;
    }
    }
    return r;
}

// a free wheel's skid amount by its state (2 by the speed, bikes x 0.2; 3 spinning)
// 0x501a40
float CAEVehicleAudioEntity::GetVehicleDriveWheelSkidValue(CVehicle* v, int wheelState, CTransmission* transmission, float speed) {
    float r = 0.0f;
    if (!g_93bfb7)
        return r;
    switch (wheelState) {
    case 2: {
        speed = (float)fabs((double)speed);
        if (1.0 < speed)
            r = 1.0f;
        else
            r = speed;
        speed = (float)(r * 0.75);
        r = speed * g_93c0ec;
        if (m_AuSettings.VehicleAudioType == 2)
            r = (float)(r * (double)0.2f);
        break;
    }
    case 3: {
        speed = fabsf(speed);
        float lim = 0.04f;
        if (speed > lim)
            r = (float)(1.0 < speed * 5.0 ? 1.0 : speed * 5.0);
        r = g_93c0f4 * r;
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
        if (gAudioHardware_bd6f60.IsSoundBankLoaded(bank, bankSlot)) {
            CVector* p = GetVehicleAudioPosition(((CEntity*)m_Entity));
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


extern float g_93c090; // 0x93c090
extern float g_93c094; // 0x93c094
extern float g_93c098; // 0x93c098

// a looped bank 0x13 sound in slot/sound +0x16c/+0x170, as UpdateVehicleLoopSound without the +0x18 value
// 0x504470
void CAEVehicleAudioEntity::PlayReverseSound(short sfx, float speed, float vol) {
    CAESound s;
    vol = m_EventVolume + vol;
    CAESound*& cur = m_ReverseGearSound;
    if (m_ReverseGearSoundType == sfx) {
        if (m_ReverseGearSoundType != -1 && cur) {
            cur->m_Speed = speed;
            cur->m_Volume = vol;
        }
    } else {
        if (cur) {
            cur->SetFlags(4, 0);
            cur->StopSound();
            cur = 0;
        }
        m_ReverseGearSoundType = sfx;
        if (sfx != -1) {
            CVector* p = GetVehicleAudioPosition(((CEntity*)m_Entity));
            s.Initialise(0x13, sfx, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            s.m_Volume = vol;
            s.m_Speed = speed;
            s.m_Flags = 4;
            cur = AESoundManager.RequestNewSound(&s);
        }
    }
}

// the player's tyres on the ground (+0x49c the ground distance?, +0x4b4): sfx 0x13 / 0x14 by its sign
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
            speed = g_93c094 * f + g_93c090;
            if (f > 0.0f)
                vol = (float)(AudioLog10(f) * 20.0 + g_93c098);
        }
    }
    PlayReverseSound(sfx, speed, vol);
}


extern float g_93c244; // 0x93c244
extern float g_93c248; // 0x93c248
extern float g_93c24c; // 0x93c24c
extern float g_93c250; // 0x93c250
extern float g_93c254; // 0x93c254
extern float g_93c258; // 0x93c258
extern float g_93c25c; // 0x93c25c
extern float g_d0d07c_505; // 0xd0d07c

// a looped sound in engine slot idx 2 (the vehicle's bank), 3 (bank 0x8a / slot 0x13) or 6 (bank 0x27 / slot 2):
// started when its bank is loaded, else updated
// 0x505b20
void CAEVehicleAudioEntity::UpdateBoatSound(short idx, short bankSlot, short sfx, float speed, float vol) {
    if (m_AuSettings.VehicleAudioType == 6 || idx == 6 || m_DummySlot != -1) {
        vol = m_EventVolume + vol;
        CAESound*& cur = m_EngineSounds[idx].Sound;
        if (cur) {
            cur->m_Volume = vol;
            cur->m_Speed = speed;
        } else {
            float a6 = 0.0f;
            bool ok = true;
            switch (idx) {
            case 6:
                ok = gAudioHardware_bd6f60.IsSoundBankLoaded(0x27, 2);
                a6 = g_93c254;
                break;
            case 3:
                ok = gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13);
                a6 = g_93c250;
                break;
            case 2:
                ok = gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short&)m_DummyEngineBank, (unsigned short&)m_DummySlot);
                a6 = g_93c24c;
                break;
            default:
                ok = false;
                break;
            }
            if (ok) {
                CVector* p = GetVehicleAudioPosition(((CEntity*)m_Entity));
                m_Sound.Initialise(bankSlot, sfx, this, *p, vol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                m_Sound.m_RollOffFactor = a6;
                m_Sound.m_Flags = 4;
                m_Sound.m_Volume = vol;
                m_Sound.m_Speed = speed;
                cur = AESoundManager.RequestNewSound(&m_Sound);
            }
        }
    }
}

// the slot 6 loop (bank slot 2, sfx 3) by the speed, while +0x5ac bit 0; louder / slower in the rain
// 0x505d50
void CAEVehicleAudioEntity::ProcessBoatMovingOverWater(tVehicleAudioParams* params) {
    CVehicle* v = params->Vehicle;
    float f = fabsf(params->Speed);
    f = f < 0.75f ? f : 0.75f;
    float r = (float)(f / 0.75);
    float vol;
    if ((((char*)v)[0x5ac] & 1) && 9.999999747378752e-06f < r) {
        if (m_AuSettings.VehicleAudioType == 6)
            vol = (float)(AudioLog10(r) * 20.0 + g_93c248);
        else
            vol = (float)(AudioLog10(r) * 20.0 + g_93c244);
    } else
        vol = -100.0f;
    float speed = (float)(r * 0.19999998807907104 + 0.800000011920929);
    if (!(0.5f > g_d0d07c_505)) {
        speed = g_93c258 * speed;
        vol = g_93c25c + vol;
    }
    UpdateBoatSound(6, 2, 3, speed, vol);
}


extern float g_93c260; // 0x93c260
extern float g_93c268; // 0x93c268
extern float g_93c26c; // 0x93c26c
extern float g_93c284; // 0x93c284
extern float g_93c288; // 0x93c288
extern float g_93c274; // 0x93c274
extern float g_93c280; // 0x93c280
extern float g_93c298; // 0x93c298
extern float g_93c2a4; // 0x93c2a4
extern float g_93c2c0[5]; // 0x93c2c0 (speed by the carriage count % 5)
extern float g_bfb01c; // 0xbfb01c
extern float g_bfb028; // 0xbfb028

// a looped sound in engine slot idx 1 / 2 (the vehicle's bank, needs it loaded) or 3; bank 0x85 has its own +0x18
// 0x505e50
void CAEVehicleAudioEntity::UpdateTrainSound(short idx, short bankSlot, short sfx, float speed, float vol) {
    if (m_DummySlot != -1) {
        vol = m_EventVolume + vol;
        CAESound*& cur = m_EngineSounds[idx].Sound;
        if (cur) {
            cur->m_Volume = vol;
            cur->m_Speed = speed;
        } else {
            float a6 = 0.0f;
            bool ok = true;
            switch (idx) {
            case 3:
                a6 = g_93c260;
                break;
            case 2:
                ok = gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short&)m_DummyEngineBank, (unsigned short&)m_DummySlot);
                a6 = m_DummyEngineBank == 0x85 ? g_93c288 : g_93c26c;
                break;
            case 1:
                ok = gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short&)m_DummyEngineBank, (unsigned short&)m_DummySlot);
                a6 = m_DummyEngineBank == 0x85 ? g_93c284 : g_93c268;
                break;
            default:
                ok = false;
                break;
            }
            if (ok) {
                CVector* p = GetVehicleAudioPosition(((CEntity*)m_Entity));
                m_Sound.Initialise(bankSlot, sfx, this, *p, vol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                m_Sound.m_RollOffFactor = a6;
                m_Sound.m_Flags = 4;
                m_Sound.m_Volume = vol;
                m_Sound.m_Speed = speed;
                cur = AESoundManager.RequestNewSound(&m_Sound);
            }
        }
    }
}

// the train engine loop (slot 2, sfx 2 of the vehicle's bank) by the speed (+0x5a4) and the carriage count
// (+0x5d0 the next carriage); off while +0x5b9 bit 0
// 0x506080
void CAEVehicleAudioEntity::ProcessTrainTrackSound(tVehicleAudioParams* params) {
    if (m_DummySlot == -1) {
        short s = RequestBankSlot(m_DummyEngineBank);
        m_DummySlot = s;
        if (s == -1)
            return;
    }
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short&)m_DummyEngineBank, m_DummySlot)) {
        unsigned short i = m_DummySlot - 7;
        if (i < 10 && gVehicleAudioBankSlots[(short)i].BankID == m_DummyEngineBank)
            return;
        m_DummySlot = RequestBankSlot(m_DummyEngineBank);
        return;
    }
    float volBase, speedBase, speedMul;
    if (m_DummyEngineBank == 0x85) {
        volBase = g_93c2a4;
        speedBase = g_93c298;
        speedMul = g_bfb028;
    } else {
        volBase = g_93c280;
        speedBase = g_93c274;
        speedMul = g_bfb01c;
    }
    CVehicle* v = params->Vehicle;
    float f, vol;
    if (((CTrain*)v)->field_5b9 & 1)
        f = 0.0f;
    else {
        f = fabsf(((CTrain*)v)->m_fTrainSpeed);
        if (1.0f < f)
            f = 1.0f;
        if (f < 0.0)
            f = 0.0f;
    }
    if (9.999999747378752e-06f <= f)
        vol = (float)(AudioLog10(f) * 20.0 + volBase);
    else
        vol = -100.0f;
    short n = 0;
    char* c = (char*)v;
    do {
        c = *(char**)(c + 0x5d0);
        n++;
    } while (c);
    float speed = (f * speedMul + speedBase) * g_93c2c0[n % 5];
    UpdateTrainSound(2, m_DummySlot, 2, speed, vol);
}


extern float g_93c504[]; // 0x93c504 (a curve of 5 {x, y} points from 0x93c50c; 0x93c504 is point -1)
extern float g_93c228; // 0x93c228
extern float g_93c22c; // 0x93c22c
extern float g_93c0c8; // 0x93c0c8
extern float g_93c0cc; // 0x93c0cc
extern float g_93c0d0; // 0x93c0d0
extern float g_bfb010; // 0xbfb010
extern float g_bfb014; // 0xbfb014
extern char g_bfb06c; // 0xbfb06c (the last 0x50b990 call used the curve)
struct CVehSfxPair_505 { short sfx; short field_2; };
extern CVehSfxPair_505 g_93c57c[4]; // 0x93c57c

// the 5-point curve at 0x93c50c at x (clamped to its first / last y)
// 0x501b40
float CAEVehicleAudioEntity::GetBaseVolumeForBicycleTyre(float x) {
    short i;
    for (i = 0; i < 5; i++)
        if (g_93c504[i * 2 + 2] > x)
            break;
    if (x > 1.0f || i == 5)
        return g_93c504[11];
    if (x < 0.0f || i == 0)
        return g_93c504[3];
    float t = (x - g_93c504[i * 2]) / (g_93c504[i * 2 + 2] - g_93c504[i * 2]);
    return t * (g_93c504[i * 2 + 3] - g_93c504[i * 2 + 1]) + g_93c504[i * 2 + 1];
}

// a looped sound in engine slot idx 1 / 2 (banks +0xdc / +0xde), or a one-shot in slot 3 (bank slot 2, a random
// sfx of 0x93c57c) when none is playing; the volume is used as given
// 0x5053b0
void CAEVehicleAudioEntity::PlayBicycleSound(short idx, short bankSlot, short sfx, float vol, float speed) {
    CAESound s;
    if (m_DummySlot == -1)
        return;
    switch (idx) {
    case 1:
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short&)m_DummyEngineBank, (unsigned short&)m_DummySlot))
            return;
        break;
    case 2:
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short&)m_PlayerEngineBank, 0x28))
            return;
        break;
    case 3:
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x27, 2))
            return;
        break;
    }
    if (idx == 3) {
        if (m_EngineSounds[3].Sound)
            return;
        short r = (short)(unsigned short)RandomTrackIndex(0, 3);
        CVector* p = GetVehicleAudioPosition(((CEntity*)m_Entity));
        s.Initialise(2, g_93c57c[r].sfx, this, *p, vol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        s.m_Volume = vol;
        s.m_Speed = speed;
        s.m_Flags = 0x24;
        s.m_PlayTime = g_93c57c[r].field_2;
        m_EngineSounds[3].Sound = AESoundManager.RequestNewSound(&s);
        return;
    }
    CAESound*& cur = m_EngineSounds[idx].Sound;
    if (cur) {
        cur->m_Volume = vol;
        cur->m_Speed = speed;
        return;
    }
    float a18;
    if (idx == 1)
        a18 = 2.5f;
    else if (idx == 2)
        a18 = 1.5f;
    else
        return;
    CVector* p = GetVehicleAudioPosition(((CEntity*)m_Entity));
    s.Initialise(bankSlot, sfx, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
    s.m_RollOffFactor = a18;
    s.m_Volume = vol;
    s.m_Flags = 4;
    s.m_Speed = speed;
    cur = AESoundManager.RequestNewSound(&s);
}

// the bike engine slots 1-3 shared by 0x50b990 / 0x50bc10 (inlined in both); last: the previous call's curve flag
static __forceinline void ProcessBicycleEngineSounds(CAEVehicleAudioEntity* self, tVehicleAudioParams* params, char* last) {
    float f = params->Speed / params->Transmission->m_MaxVelocity;
    unsigned char wheels = (unsigned char)(char)((CBike*)params->Vehicle)->m_nNoOfContactWheels;
    float r = fabsf(f);
    if (1.0f <= r)
        r = 1.0f;
    if (!(0.0f < r))
        r = 0.0f;
    float cf = (float)(short)wheels;
    float vol1 = (float)(AudioLog10((float)(cf * 0.25 * r)) * 20.0 + self->m_EventVolume + g_93c228);
    float speed1 = (float)(g_bfb010 * r + g_93c0c8 + g_bfb010 * cf * 0.125);
    CVehicle* v = params->Vehicle;
    float lean = fabsf(sinf(((CBike*)v)->m_leanAngle));
    lean = lean * g_93c0cc;
    speed1 = (float)((lean + 1.0) * speed1);
    char curve;
    float x;
    if (((char*)v)[0x834]) {
        x = self->GetBaseVolumeForBicycleTyre(r);
        curve = 1;
    } else {
        x = 0.0f;
        curve = 0;
    }
    float vol2 = (float)(AudioLog10(x) * 20.0 + self->m_EventVolume + g_93c22c);
    float speed2 = g_bfb014 * r + g_93c0d0;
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
        short sl = RequestBankSlot(m_DummyEngineBank);
        m_DummySlot = sl;
        if (sl == -1)
            return;
    }
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short&)m_DummyEngineBank, m_DummySlot)) {
        unsigned short i = m_DummySlot - 7;
        if (i < 10 && gVehicleAudioBankSlots[(short)i].BankID == m_DummyEngineBank)
            return;
        m_DummySlot = RequestBankSlot(m_DummyEngineBank);
        m_State = VEHICLE_ENGINE_OFF;
        return;
    }
    ProcessBicycleEngineSounds(this, params, &g_bfb06c);
}


extern CAudioEngine gAudio; // 0x93c998

// a vehicle becomes the radio's: its driver (+0x460) and its settings (+0x80) to 0xbfaf50 / 0xbfaf60
// 0x5014f0
void CAEVehicleAudioEntity::TurnOnRadioForVehicle() {
    gVehicleAudioRadioDriver = ((CVehicle*)m_Entity)->m_driver;
    gVehicleAudioSettingsForRadio = &m_AuSettings;
    int mode = m_AuSettings.RadioType;
    switch (mode) {
    case 0:
        gAudio.StartRadio((intptr_t)&m_AuSettings);
        break;
    case 2:
        gAudio.StartRadio((intptr_t)&m_AuSettings);
        break;
    case 3:
        gAudio.StartRadio((intptr_t)&m_AuSettings);
        break;
    }
}

// the vehicle stops being the radio's
// 0x501530
void CAEVehicleAudioEntity::TurnOffRadioForVehicle() {
    int mode = m_AuSettings.RadioType;
    switch (mode) {
    case 0:
    case 2:
    case 3:
        gAudio.StopRadio((intptr_t)&m_AuSettings, 0);
    }
    gVehicleAudioRadioDriver = 0;
    gVehicleAudioSettingsForRadio = 0;
}

// 0x501570
void CAEVehicleAudioEntity::PlayerAboutToExitVehicleAsDriver() {
    m_IsPlayerDriverAboutToExit = 1;
    if (!m_IsPlayerDriver)
        return;
    int mode = m_AuSettings.RadioType;
    switch (mode) { // one body per case: only that gives the original's compare chain
    case 0:
        gAudio.StopRadio((intptr_t)&m_AuSettings, 0);
        break;
    case 2:
        gAudio.StopRadio((intptr_t)&m_AuSettings, 0);
        break;
    case 3:
        gAudio.StopRadio((intptr_t)&m_AuSettings, 0);
        break;
    }
    gVehicleAudioRadioDriver = 0;
    gVehicleAudioSettingsForRadio = 0;
}


CPad* GetPad(int i); // 0x550530
extern float g_93c27c; // 0x93c27c
extern float g_93c290; // 0x93c290
extern float g_93c29c; // 0x93c29c
extern float g_93c2b8; // 0x93c2b8
extern float g_93c2bc; // 0x93c2bc
extern float g_bfafb0; // 0xbfafb0
extern float g_bfb024; // 0xbfb024

// a train's engine loop (slot 1, sfx 0) while +0x5b8 bit 3: by the speed (+0x5a4, sign by bit 6), the tilt
// (the up vector's z) and, for the player's, the pad's two pedals
// 0x50c2b0
void CAEVehicleAudioEntity::ProcessDummyTrainEngine(tVehicleAudioParams* params) {
    CPad* pad = GetPad(0);
    if (m_DummySlot == -1) {
        short sl = RequestBankSlot(m_DummyEngineBank);
        m_DummySlot = sl;
        if (sl == -1)
            return;
    }
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short&)m_DummyEngineBank, m_DummySlot)) {
        unsigned short i = m_DummySlot - 7;
        if (i < 10 && gVehicleAudioBankSlots[(short)i].BankID == m_DummyEngineBank)
            return;
        m_DummySlot = RequestBankSlot(m_DummyEngineBank);
        return;
    }
    float vol, speedBase, speedMul, k;
    bool b85 = m_DummyEngineBank == 0x85;
    if (b85) {
        vol = g_93c29c;
        speedBase = g_93c290;
        speedMul = g_bfb024;
        k = g_93c2bc;
    } else {
        vol = g_bfafb0;
        speedBase = g_93c274;
        speedMul = g_bfb01c;
        k = g_93c2b8;
    }
    CVehicle* v = params->Vehicle;
    unsigned char fl = (unsigned char)((char*)v)[0x5b8];
    if (!(fl & 8)) {
        StopVehicleLoopSound(m_EngineSounds[1].Sound);
        return;
    }
    float* m = (float*&)v->m_matrix;
    float d = m[4] * 0.0f + m[5] * 0.0f + m[6];
    if (d < -0.3)
        d = (float)-0.3;
    else if (0.3 <= d)
        d = (float)0.3;
    float tilt = d * k;
    char stopped = ((CTrain*)v)->field_5b9 & 1;
    float sp = stopped ? 0.0f : ((CTrain*)v)->m_fTrainSpeed;
    if (!(fl & 0x40))
        sp = -sp;
    float f;
    if (stopped)
        f = 0.0f;
    else {
        f = fabsf(sp);
        if (1.0f <= f)
            f = 1.0f;
        if (f < 0.0f)
            f = 0.0f;
    }
    if (b85)
        vol = (float)(AudioLog10(f) * 20.0 + vol);
    if (((unsigned char)v->m_typeStatus & 0xf8) == 0) {
        float a = fabsf(sp);
        float g;
        if (0.001f > a)
            g = (float)(pad->GetAccelerate() - pad->GetBrake());
        else if (0.0f < sp)
            g = (float)pad->GetAccelerate();
        else
            g = (float)-pad->GetBrake();
        vol = (float)(g / 255.0 * g_93c27c + vol);
    }
    float speed = f * speedMul + speedBase;
    speed = (float)(speed * (tilt + 1.0));
    UpdateTrainSound(1, m_DummySlot, 0, speed, vol);
}


extern float g_93c2f0; // 0x93c2f0
extern float g_93c2f4; // 0x93c2f4

// the combine harvester's (model 0x214 = 532, COMBINE in vehicles.ide) extra loop (slot 11, bank 0x45 in bank slot 0x28, sfx 3) by the speed while +0x428 bit 4
// 0x50c8b0
void CAEVehicleAudioEntity::ProcessPlayerCombine(tVehicleAudioParams* params) {
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x45, 0x28))
        return;
    if (!(params->Vehicle->m_vehicleFlagBytes[0] & 0x10)) {
        StopVehicleLoopSound(m_EngineSounds[11].Sound);
        return;
    }
    float f = params->Speed / g_93c2f4;
    float r = 1.0f < f ? 1.0f : f;
    if (r < 0.0)
        r = 0.0f;
    else if (!(1.0f > f))
        r = 1.0f;
    else
        r = f;
    float vol = (float)(AudioLog10(r) * 20.0 + g_93c2f0);
    UpdateGenericVehicleSound(0xb, 0x28, 0x45, 3, 1.0f, vol, 2.0f);
}

// the sounds of the special vehicles (audio type 9) by model
// 0x50d6d0
void CAEVehicleAudioEntity::ProcessSpecialVehicle(tVehicleAudioParams* params) {
    switch (params->Vehicle->m_modelIndex) {
    case 0x1b3:
    case 0x1c2:
    case 0x248:
    case 0x24f:
        ProcessVehicleRoadNoise(params);
        ProcessRainOnVehicle(params);
        break;
    case 0x1b9:
    case 0x234:
        ProcessDummyRCCar(params);
        break;
    case 0x1c9:
        UpdateGasPedalAudio(params->Vehicle, params->BaseVehicleType);
        ProcessVehicleRoadNoise(params);
        ProcessVehicleSkidding(params);
        ProcessVehicleFlatTyre(params);
        ProcessVehicleSirenAlarmHorn(params);
        ProcessDummyGolfCart(params);
        ProcessRainOnVehicle(params);
        if (((unsigned char)params->Vehicle->m_typeStatus & 0xf8) != 0x10)
            ProcessEngineDamage(params);
        break;
    case 0x1d0:
        ProcessDummyRCPlane(params);
        break;
    case 0x1d1:
    case 0x1f5:
        ProcessDummyRCHeli(params);
        break;
    case 0x21b:
        ProcessDummyHovercraft(params);
        ProcessRainOnVehicle(params);
        ProcessVehicleSirenAlarmHorn(params);
        break;
    }
}


// the aircraft sounds (audio types 4, 5, 6) while not wrecked; models 0x207, 0x208, 0x241 and 0x250 have their own
// 0x50d880
void CAEVehicleAudioEntity::ProcessAircraft(tVehicleAudioParams* params) {
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13))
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
        else if (((unsigned char)v->m_typeStatus & 0xf8) == 0x18)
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
        else if (((unsigned char)v->m_typeStatus & 0xf8) != 0x18 && ((char*)v)[0x424] < 0)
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
        switch (m_AuSettings.RadioType) {
        case 0:
        case 2:
        case 3:
            gAudio.StopRadio((intptr_t)&m_AuSettings, 0);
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
    if (m_SurfaceSound) { StopVehicleLoopSound(m_SurfaceSound); m_SurfaceSoundType = -1; }
    if (m_RoadNoiseSound) { StopVehicleLoopSound(m_RoadNoiseSound); m_RoadNoiseSoundType = -1; }
    if (m_FlatTireSound) { StopVehicleLoopSound(m_FlatTireSound); m_FlatTireSoundType = -1; }
    if (m_ReverseGearSound) { StopVehicleLoopSound(m_ReverseGearSound); m_ReverseGearSoundType = -1; }
    StopVehicleLoopSound(m_HornSound);
    StopVehicleLoopSound(m_SirenSound);
    StopVehicleLoopSound(m_FastSirenSound);
}


extern float gVehVolDrop; // 0x93c0bc

// the player leaves the vehicle: its engine sounds stop (state +0xa9 kept as 1 / 10 for the restart) and the
// volume offset (+0xd8) goes back to the frontend's
// 0x5089e0
void CAEVehicleAudioEntity::JustGotOutOfVehicleAsDriver() {
    char audioType = m_AuSettings.VehicleAudioType;
    m_IsPlayerDriverAboutToExit = 0;
    if (audioType == VEHICLE_AUDIO_CAR || audioType == VEHICLE_AUDIO_BIKE) {
        m_EventVolume = (float)gFrontendVolumes_504[0x4d] - gVehVolDrop;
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
            m_EventVolume = (float)gFrontendVolumes_504[0x4d] - gVehVolDrop;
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
    return RequestBankSlot(bank); // inlined in the original
}

static inline void FreeSlot28_501() {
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
        m_EventVolume = (float)gFrontendVolumes_504[0x4d];
        FreeSlot28_501();
        if (m_DummyEngineBank == -1 || m_PlayerEngineBank == -1)
            return;
        if (m_DummySlot == -1)
            m_DummySlot = DemandBankSlot(m_DummyEngineBank);
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short)m_PlayerEngineBank, 0x28))
            gAudioHardware_bd6f60.LoadSoundBank((unsigned short)m_PlayerEngineBank, 0x28);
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
        if (m_PlayerEngineBank != -1 && !gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short)m_PlayerEngineBank, 0x28)) {
            FreeSlot28_501();
            gAudioHardware_bd6f60.LoadSoundBank((unsigned short)m_PlayerEngineBank, 0x28);
        }
        if (m_DummyEngineBank != -1 && m_DummySlot == -1)
            m_DummySlot = DemandBankSlot(m_DummyEngineBank);
        m_CurrentRotorFrequency = -1.0f;
        m_CurrentDummyEngineVolume = -100.0f;
        return;
    }
    if (audioType == VEHICLE_AUDIO_BICYCLE) {
        m_EventVolume = (float)gFrontendVolumes_504[0x4d];
        FreeSlot28_501();
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        if (m_DummySlot == -1)
            m_DummySlot = DemandBankSlot(m_DummyEngineBank);
    } else if (audioType == VEHICLE_AUDIO_BOAT) {
        m_EventVolume = (float)gFrontendVolumes_504[0x4d];
        if (m_DummySlot == -1)
            m_DummySlot = DemandBankSlot(m_DummyEngineBank);
        return;
    } else if (audioType == VEHICLE_AUDIO_TRAIN) {
        m_EventVolume = (float)gFrontendVolumes_504[0x4d];
        FreeSlot28_501();
        if (m_DummySlot == -1)
            m_DummySlot = DemandBankSlot(m_DummyEngineBank);
    } else if (audioType == VEHICLE_AUDIO_SPECIAL) {
        m_EventVolume = (float)gFrontendVolumes_504[0x4d];
        FreeSlot28_501();
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        if (m_DummySlot == -1 && m_DummyEngineBank != -1)
            m_DummySlot = DemandBankSlot(m_DummyEngineBank);
    } else
        return;
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short)m_PlayerEngineBank, 0x28))
        gAudioHardware_bd6f60.LoadSoundBank((unsigned short)m_PlayerEngineBank, 0x28);
}


extern float g_bfb070; // 0xbfb070
extern float g_bfb074; // 0xbfb074 (the last +0x820)
extern char g_bfb06d; // 0xbfb06d

// the player's bike engine: as 0x50b990, plus a countdown (0xbfb070, set to 6 when +0x818 > 5 and +0x820 changes
// sign) and the last +0x820
// 0x50bc10
void CAEVehicleAudioEntity::ProcessPlayerBicycle(tVehicleAudioParams* params) {
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short&)m_DummyEngineBank, (unsigned short&)m_DummySlot))
        return;
    CVehicle* v = params->Vehicle;
    if (5.0f < ((CBmx*)v)->m_fControlPedaling && ((CBmx*)v)->m_fCrankAngle * g_bfb074 < 0.0f && g_bfb070 == 0.0f)
        g_bfb070 = 6.0f;
    float c = (float)(g_bfb070 - 0.699999988079071);
    g_bfb070 = c < 0.0f ? 0.0f : c;
    ProcessBicycleEngineSounds(this, params, &g_bfb06d);
    g_bfb074 = ((CBmx*)params->Vehicle)->m_fCrankAngle;
}


extern float g_93c240; // 0x93c240
extern float g_bfb018; // 0xbfb018

// a boat's engine: slot 2 (the vehicle's bank, sfx 0) or, in the rain, slot 3 (bank slot 0x13, sfx 0x1c), by the
// speed (+0x5a4 x 3) and the pitch (the forward vector's z), eased (+0x234 speed, +0x230 volume)
// 0x50bf60
void CAEVehicleAudioEntity::ProcessBoatEngine(tVehicleAudioParams* params) {
    if (m_DummySlot == -1) {
        short sl = RequestBankSlot(m_DummyEngineBank);
        m_DummySlot = sl;
        if (sl == -1)
            return;
    }
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short&)m_DummyEngineBank, m_DummySlot)) {
        unsigned short i = m_DummySlot - 7;
        if (i < 10 && gVehicleAudioBankSlots[(short)i].BankID == m_DummyEngineBank)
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
    float* m = (float*&)params->Vehicle->m_matrix;
    float d = m[9] * 0.0f + m[8] * 0.0f + m[10];
    float e = 1.0f - d;
    if (!(1.0f > e))
        e = 1.0f;
    float sp = (float)(((CBoat*)v)->m_EngineSpeed * 3.0);
    float t;
    if (1.0f < sp)
        t = 1.0f;
    else if (sp < 0.0f)
        t = 0.0f;
    else
        t = sp;
    float speed;
    if (((char*)v)[0x5ac] & 2)
        speed = (float)(t * 0.3999999761581421 + 0.6000000238418579);
    else
        speed = (float)(g_bfb018 * t + 0.6000000238418579);
    speed = g_93c240 * e + speed;
    float vol = (float)(t * 3.0 - 3.0);
    if (m_CurrentDummyEngineFrequency < 0.0f)
        m_CurrentDummyEngineFrequency = speed;
    if (m_CurrentDummyEngineVolume < 0.0f)
        m_CurrentDummyEngineVolume = vol;
    float cur = m_CurrentDummyEngineFrequency;
    if (cur < speed) {
        float n = (float)(cur + 0.019999999552965164);
        speed = n <= speed ? n : speed;
    } else {
        float n = (float)(cur - 0.019999999552965164);
        speed = n > speed ? n : speed;
    }
    cur = m_CurrentDummyEngineVolume;
    if (cur < vol) {
        float n = cur + 3.0f;
        vol = vol > n ? n : vol;
    } else {
        float n = cur - 3.0f;
        vol = vol <= n ? n : vol;
    }
    if (!(0.5f > g_d0d07c_505)) {
        UpdateBoatSound(2, m_DummySlot, 0, 1.0f, -100.0f);
        UpdateBoatSound(3, 0x13, 0x1c, speed, (float)(vol + 6.0));
    } else {
        UpdateBoatSound(2, m_DummySlot, 0, speed, vol);
        UpdateBoatSound(3, 0x13, 0x1c, 1.0f, -100.0f);
    }
    m_CurrentDummyEngineVolume = vol;
    m_CurrentDummyEngineFrequency = speed;
}


extern float g_93c2a8; // 0x93c2a8
extern float g_93c2b0; // 0x93c2b0
extern float g_93c58c[]; // 0x93c58c (4-point curve)
extern float g_bfb02c; // 0xbfb02c

// the player's train brakes (engine twin loop, bank 0x28 sfx 0): by the pad's brake (accelerate when reversing)
// while moving, while +0x5b8 bit 3 and not +0x5b9 bit 0
// 0x50c650
void CAEVehicleAudioEntity::ProcessPlayerTrainBrakes(tVehicleAudioParams* params) {
    CPad* pad = GetPad(0);
    CVehicle* v = params->Vehicle;
    float sp = (((CTrain*)v)->field_5b9 & 1) ? 0.0f : ((CTrain*)v)->m_fTrainSpeed;
    if (!(((CTrain*)v)->field_5b8 & 0x40))
        sp = -sp;
    float f = fabsf(sp);
    if (1.0f < f)
        f = 1.0f;
    if (f < 0.0)
        f = 0.0f;
    float g = 0.0f; // sic: left unset in the original when the vehicle's status (+0x36) is not 0
    if (((unsigned char)v->m_typeStatus & 0xf8) == 0) {
        if (0.001f > fabsf(sp)) {
            g = 0.0f;
            pad->GetAccelerate();
            pad->GetBrake();
        } else if (0.0f < sp) {
            g = (float)pad->GetBrake();
            pad->GetAccelerate();
        } else {
            pad->GetBrake();
            g = (float)pad->GetAccelerate();
        }
    }
    if ((((char*)v)[0x5b9] & 1) || !(((char*)v)[0x5b8] & 8)) {
        PlayTrainBrakeSound(-1, 1.0f, -100.0f);
        return;
    }
    float speed = g_bfb02c * f + g_93c2b0;
    float k = GetPiecewiseLinear(f, 4, g_93c58c);
    float x = k * (float)(g / 255.0);
    if (x < -100.0) {
        PlayTrainBrakeSound(-1, speed, -100.0f);
        return;
    }
    PlayTrainBrakeSound(0, speed, (float)(AudioLog10(x) * 20.0 + g_93c2a8));
}


// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_93bd5c; // 0x93bd5c
// 0x89a180 target: ??__Eg_bf2270@@YAXXZ
float g_bf2270 = g_93bd5c * 10.0; // 0xbf2270
extern float g_93c41c; // 0x93c41c
// 0x89a1e0 target: ??__Eg_bfafb8@@YAXXZ
float g_bfafb8 = g_93c41c * 10.0; // 0xbfafb8
extern float g_93bf58; // 0x93bf58
extern float g_93bf54; // 0x93bf54
// 0x89a200 target: ??__Eg_bfafbc@@YAXXZ
float g_bfafbc = g_93bf58 - g_93bf54; // 0xbfafbc
extern float g_93bf60; // 0x93bf60
extern float g_93bf5c; // 0x93bf5c
// 0x89a220 target: ??__Eg_bfafc0@@YAXXZ
float g_bfafc0 = g_93bf60 - g_93bf5c; // 0xbfafc0
extern float g_93bf70; // 0x93bf70
extern float g_93bf6c; // 0x93bf6c
// 0x89a240 target: ??__Eg_bfafc4@@YAXXZ
float g_bfafc4 = g_93bf70 - g_93bf6c; // 0xbfafc4
extern float g_bfaf90; // 0xbfaf90
extern float g_93bf74; // 0x93bf74
// 0x89a260 target: ??__Eg_bfafc8@@YAXXZ
float g_bfafc8 = g_bfaf90 - g_93bf74; // 0xbfafc8
extern int g_93bfb8; // 0x93bfb8
extern int g_93bfb4; // 0x93bfb4
// 0x89a280 target: ??__Eg_bfafcc@@YAXXZ
short g_bfafcc = g_93bfb8 - g_93bfb4; // 0xbfafcc
extern short g_bfafd0; // 0xbfafd0

// 0x89a2a0
void InitAudioRangeMidpoint_89a2a0() {
    g_bfafd0 = (short)(int)(g_bfafcc * 0.5 + (short)g_93bfb4);
}

extern float g_93bfc4; // 0x93bfc4
extern float g_93bfc0; // 0x93bfc0
// 0x89a2e0 target: ??__Eg_bfafd4@@YAXXZ
float g_bfafd4 = g_93bfc4 - g_93bfc0; // 0xbfafd4
extern float g_93bfcc; // 0x93bfcc
extern float g_93bfc8; // 0x93bfc8
// 0x89a300 target: ??__Eg_bfafd8@@YAXXZ
float g_bfafd8 = g_93bfcc - g_93bfc8; // 0xbfafd8
// 0x89a320 target: ??__Eg_bfafdc@@YAXXZ
float g_bfafdc = g_bfafd8 / 5.0; // 0xbfafdc
// 0x89a340 target: ??__Eg_bfafe0@@YAXXZ
float g_bfafe0 = g_93bfc8; // 0xbfafe0
extern float g_93bfd8; // 0x93bfd8
extern float g_93bfd4; // 0x93bfd4
// 0x89a350 target: ??__Eg_bfafe4@@YAXXZ
float g_bfafe4 = g_93bfd8 - g_93bfd4; // 0xbfafe4
extern float g_93bfe0; // 0x93bfe0
extern float g_93bfdc; // 0x93bfdc
// 0x89a370 target: ??__Eg_bfafe8@@YAXXZ
float g_bfafe8 = g_93bfe0 - g_93bfdc; // 0xbfafe8
extern float g_93bfe8; // 0x93bfe8
extern float g_93bfe4; // 0x93bfe4
// 0x89a390 target: ??__Eg_bfafec@@YAXXZ
float g_bfafec = g_93bfe8 - g_93bfe4; // 0xbfafec
extern float g_93bff0; // 0x93bff0
extern float g_93bfec; // 0x93bfec
// 0x89a3b0 target: ??__Eg_bfaff0@@YAXXZ
float g_bfaff0 = g_93bff0 - g_93bfec; // 0xbfaff0
extern short g_93bff4; // 0x93bff4
extern float g_bfaff4; // 0xbfaff4
extern float g_bfaff8; // 0xbfaff8

// 0x89a3d0
void InitAudioRangeStep_89a3d0() { g_bfaff4 = g_bfafec / g_93bff4; }

// 0x89a400
void InitAudioRangeStep_89a400() { g_bfaff8 = g_bfaff0 / g_93bff4; }

extern float g_93bfd0; // 0x93bfd0
// 0x89a430 target: ??__Eg_bfaffc@@YAXXZ
float g_bfaffc = g_93bfd0; // 0xbfaffc
extern float g_93c000; // 0x93c000
extern float g_93bffc; // 0x93bffc
// 0x89a440 target: ??__Eg_bfb000@@YAXXZ
float g_bfb000 = g_93c000 - g_93bffc; // 0xbfb000
extern float g_93c008; // 0x93c008
extern float g_93c004; // 0x93c004
// 0x89a460 target: ??__Eg_bfb004@@YAXXZ
float g_bfb004 = g_93c008 - g_93c004; // 0xbfb004
extern float g_93c014; // 0x93c014
extern float g_93c010; // 0x93c010
// 0x89a480 target: ??__Eg_bfb008@@YAXXZ
float g_bfb008 = g_93c014 - g_93c010; // 0xbfb008
extern float g_93c020; // 0x93c020
extern float g_93c01c; // 0x93c01c
// 0x89a4a0 target: ??__Eg_bfb00c@@YAXXZ
float g_bfb00c = g_93c020 - g_93c01c; // 0xbfb00c
extern float g_93c0c8; // 0x93c0c8
extern float g_93c0c4; // 0x93c0c4
// 0x89a4c0 target: ??__Eg_bfb010@@YAXXZ
float g_bfb010 = g_93c0c8 - g_93c0c4; // 0xbfb010
extern float g_93c0d4; // 0x93c0d4
extern float g_93c0d0; // 0x93c0d0
// 0x89a4e0 target: ??__Eg_bfb014@@YAXXZ
float g_bfb014 = g_93c0d4 - g_93c0d0; // 0xbfb014
extern float g_93c23c; // 0x93c23c
// 0x89a500 target: ??__Eg_bfb018@@YAXXZ
float g_bfb018 = g_93c23c - 0.6000000238418579; // 0xbfb018
extern float g_93c270; // 0x93c270
extern float g_93c274; // 0x93c274
// 0x89a520 target: ??__Eg_bfb01c@@YAXXZ
float g_bfb01c = g_93c270 - g_93c274; // 0xbfb01c
extern float g_93c278; // 0x93c278
extern float g_bfafb0; // 0xbfafb0
// 0x89a540 target: ??__Eg_bfb020@@YAXXZ
float g_bfb020 = g_93c278 - g_bfafb0; // 0xbfb020
extern float g_93c28c; // 0x93c28c
extern float g_93c290; // 0x93c290
// 0x89a560 target: ??__Eg_bfb024@@YAXXZ
float g_bfb024 = g_93c28c - g_93c290; // 0xbfb024
extern float g_93c294; // 0x93c294
extern float g_93c298; // 0x93c298
// 0x89a580 target: ??__Eg_bfb028@@YAXXZ
float g_bfb028 = g_93c294 - g_93c298; // 0xbfb028
extern float g_93c2b4; // 0x93c2b4
extern float g_93c2b0; // 0x93c2b0
// 0x89a5a0 target: ??__Eg_bfb02c@@YAXXZ
float g_bfb02c = g_93c2b4 - g_93c2b0; // 0xbfb02c
extern float g_93c2e4; // 0x93c2e4
extern float g_93c2e0; // 0x93c2e0
// 0x89a5c0 target: ??__Eg_bfb030@@YAXXZ
float g_bfb030 = g_93c2e4 - g_93c2e0; // 0xbfb030
extern float g_93c31c; // 0x93c31c
extern float g_93c318; // 0x93c318
// 0x89a600 target: ??__Eg_bfb034@@YAXXZ
float g_bfb034 = g_93c31c - g_93c318; // 0xbfb034
extern float g_93c324; // 0x93c324
extern float g_93c320; // 0x93c320
// 0x89a620 target: ??__Eg_bfb038@@YAXXZ
float g_bfb038 = g_93c324 - g_93c320; // 0xbfb038
extern float g_93c338; // 0x93c338
extern float g_93c334; // 0x93c334
// 0x89a640 target: ??__Eg_bfb03c@@YAXXZ
float g_bfb03c = g_93c338 - g_93c334; // 0xbfb03c
extern float g_93c340; // 0x93c340
extern float g_93c33c; // 0x93c33c
// 0x89a660 target: ??__Eg_bfb040@@YAXXZ
float g_bfb040 = g_93c340 - g_93c33c; // 0xbfb040
extern float g_93c368; // 0x93c368
extern float g_93c364; // 0x93c364
// 0x89a680 target: ??__Eg_bfb044@@YAXXZ
float g_bfb044 = g_93c368 - g_93c364; // 0xbfb044
extern float g_93c370; // 0x93c370
extern float g_93c36c; // 0x93c36c
// 0x89a6a0 target: ??__Eg_bfb048@@YAXXZ
float g_bfb048 = g_93c370 - g_93c36c; // 0xbfb048
extern float g_93c37c; // 0x93c37c
extern float g_93c378; // 0x93c378
// 0x89a6c0 target: ??__Eg_bfb04c@@YAXXZ
float g_bfb04c = g_93c37c - g_93c378; // 0xbfb04c
extern float g_93c384; // 0x93c384
extern float g_93c380; // 0x93c380
// 0x89a6e0 target: ??__Eg_bfb050@@YAXXZ
float g_bfb050 = g_93c384 - g_93c380; // 0xbfb050
extern float g_93c390; // 0x93c390
extern float g_93c38c; // 0x93c38c
// 0x89a700 target: ??__Eg_bfb054@@YAXXZ
float g_bfb054 = g_93c390 - g_93c38c; // 0xbfb054
extern float g_93c398; // 0x93c398
extern float g_93c394; // 0x93c394
// 0x89a720 target: ??__Eg_bfb058@@YAXXZ
float g_bfb058 = g_93c398 - g_93c394; // 0xbfb058
extern float g_93c3a0; // 0x93c3a0
extern float g_93c39c; // 0x93c39c
// 0x89a740 target: ??__Eg_bfb05c@@YAXXZ
float g_bfb05c = g_93c3a0 - g_93c39c; // 0xbfb05c
extern float g_93c3a8; // 0x93c3a8
extern float g_93c3a4; // 0x93c3a4
// 0x89a760 target: ??__Eg_bfb060@@YAXXZ
float g_bfb060 = g_93c3a8 - g_93c3a4; // 0xbfb060

#include "StaticObjects.h"
// 0x449ec0
CStatic_449ec0::CStatic_449ec0() { field_8 = 0; }
// 0x89a1a0 target: ??__Eg_bf227c@@YAXXZ
// 0x89d5b0 target: ??__Fg_bf227c@@YAXXZ
CStatic_449ec0 g_bf227c[300]; // 0xbf227c
// the object is not identifiable: its dtor is empty
// 0x89a1d0 target: ??__EgStatic_89a1d0@@YAXXZ
// 0x89d5d0 target: ??__FgStatic_89a1d0@@YAXXZ
CStaticE_89a1d0 gStatic_89a1d0;

extern float g_93c438; // 0x93c438
extern float g_93c440; // 0x93c440

// 0x89a5e0
void InitAudioRanges_89a5e0() {
    g_93c438 = g_93c2e0;
    g_93c440 = g_93c2e4;
}

// Aircraft playback helpers.
#include "Ped.h"
#include "Physical.h"
extern char g_abaa48;     // 0xabaa48 (1: scripts not processed)
extern float g_93c4dc[];  // 0x93c4dc (a curve of 5 {x, y} points from 0x93c4e4; 0x93c4dc is point -1)
extern float g_bfb008;    // 0xbfb008
extern float g_bfafe8;    // 0xbfafe8
extern float g_bfafe0;    // 0xbfafe0
extern float g_bfafdc;    // 0xbfafdc
extern float g_93bfac;    // 0x93bfac
extern short g_93c02c;    // 0x93c02c
extern short g_93c028;    // 0x93c028
extern unsigned g_93c038; // 0x93c038
extern short g_93c034;    // 0x93c034
extern float g_93bf8c;    // 0x93bf8c
extern float g_93bf94;    // 0x93bf94
extern float g_93bf98;    // 0x93bf98
extern float g_93bf9c;    // 0x93bf9c
extern short g_93c0b8;    // 0x93c0b8 (the component node for type-4 vehicles)

// a path ending in ".lnk" (callee-popped: ret 4)
// 0x500960
bool CAEVehicleAudioEntity::IsAccInhibited(tVehicleAudioParams* params) {
    if (gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short&)m_PlayerEngineBank, 0x28) && params->ThisBrake <= 0
        && !params->IsHandbrakeOn && params->WheelSpin <= 5.0f && params->NumDriveWheelsOnGround)
        return false;
    return true;
}

// the gas / brake pedals (params +0x20 / +0x22, 0..255): the vehicle's own when scripts don't run,
// else the player's pad
// 0x500a70
void CAEVehicleAudioEntity::GetAccelAndBrake(tVehicleAudioParams* params) {
    if (g_abaa48 == 1) {
        CVehicle* v = params->Vehicle;
        float f = v->m_gasPedal > 1.0f ? 1.0f : v->m_gasPedal;
        f = f < 0.0f ? 0.0f : (v->m_gasPedal > 1.0f ? f : v->m_gasPedal);
        params->ThisAccel = (short)(f * 255.0);
        f = v->m_brakePedal > 1.0f ? 1.0f : v->m_brakePedal;
        if (f < 0.0f)
            f = 0.0f;
        params->ThisBrake = (short)(f * 255.0);
        return;
    }
    CPed* player = gVehicleAudioPlayerDriver;
    if (player && !m_IsPlayerDriverAboutToExit && player->m_pedState != 0x3f && player->IsAlive()) {
        CPad* pad = gVehicleAudioPlayerDriver->GetPad();
        params->ThisAccel = pad->GetAccelerate();
        params->ThisBrake = pad->GetBrake();
        return;
    }
    { params->ThisAccel = 0; params->ThisBrake = 0; }
}

// the 5-point curve at 0x93c4e4 at x (as 0x501b40)
// 0x501640
float CAEVehicleAudioEntity::GetFreqForIdle(float x) {
    short i;
    for (i = 0; i < 5; i++)
        if (g_93c4dc[i * 2 + 2] > x)
            break;
    if (x > 1.0f || i == 5)
        return g_93c4dc[11];
    if (x < 0.0f || i == 0)
        return g_93c4dc[3];
    float t = (x - g_93c4dc[i * 2]) / (g_93c4dc[i * 2 + 2] - g_93c4dc[i * 2]);
    return t * (g_93c4dc[i * 2 + 3] - g_93c4dc[i * 2 + 1]) + g_93c4dc[i * 2 + 1];
}

// a volume by kind (1..5; 5 = kind 2), offset by the vehicle's state and +0xa0 / +0x248
// 0x5016e0 target: ?GetVolForPlayerEngineSound@CAEVehicleAudioEntity@@QAEMPAUtVehicleAudioParams@@F@Z
__declspec(noinline) float CAEVehicleAudioEntity::GetVolForPlayerEngineSound(tVehicleAudioParams* params, short kind) {
    float vol;
    switch (kind) {
    case 1:
        vol = params->RealRevsRatio * g_bfb008 + g_93c010;
        break;
    case 2:
        if (((CEntity*)params->Vehicle)->m_modelIndex == 0x1c9)
            vol = (float)(g_93bfdc - 30.0);
        else
            vol = params->SpeedRatio * g_bfafe8 + g_93bfdc;
        break;
    case 3:
        if (m_IsSingleGear)
            vol = g_bfafe0;
        else
            vol = m_CrzCount * g_bfaff8 + g_93bfec;
        break;
    case 4:
        if (m_IsSingleGear)
            vol = g_bfafe0;
        else
            vol = (float)(unsigned char&)m_AuGear * g_bfafdc + g_93bfc8;
        break;
    case 5: {
        float same = GetVolForPlayerEngineSound(params, 2);
        return same;
    }
    }
    CVehicle* v = (CVehicle*)m_Entity;
    if (v->m_vehicleFlagBytes[3] & 0x40)
        vol = vol - g_93bfa4;
    vol = m_AuSettings.EngineVolumeOffset + vol;
    if (v->m_pVehicleBeingTowed)
        vol = g_93bfa0 + vol;
    if (m_NitroOnLastFrame && !(m_CurrentNitroRatio > 1.0f) && !(m_CurrentNitroRatio < 0.0f))
        vol = g_93bfac * m_CurrentNitroRatio + vol;
    return vol;
}

// counts frames (+0x14c) up to 0x93c02c; then true (and restarts) once the gear sound's position
// passes +0x148 - 0x93c028
// 0x501830
bool CAEVehicleAudioEntity::JustFinishedAccelerationLoop() {
    if (m_FramesAgoACLooped < g_93c02c) {
        m_FramesAgoACLooped++;
        return false;
    }
    if (m_ACPlayPositionThisFrame < 0 || m_ACPlayPositionLastFrame < 0 || !m_EngineSounds[4].Sound)
        return false;
    if (m_ACPlayPositionThisFrame <= m_EngineSounds[4].Sound->m_Length - g_93c028)
        return false;
    m_FramesAgoACLooped = 0;
    return true;
}

// a volume from the entity's turn speed (+0x50), capped
// 0x501be0
float CAEVehicleAudioEntity::GetFlyingMetalVolume(CPhysical* component) {
    const CVector& angularVelocity = component->m_vecTurnSpeed;
    float sq = angularVelocity.x * angularVelocity.x + angularVelocity.y * angularVelocity.y + angularVelocity.z * angularVelocity.z;
    float v = 0.5625f > sq ? angularVelocity.x * angularVelocity.x + angularVelocity.y * angularVelocity.y + angularVelocity.z * angularVelocity.z : 0.5625f;
    v = (float)(v / 0.5625);
    if (v >= 1e-10)
        return (float)(AudioLog10(v) * 10.0);
    return -100.0f;
}

// event 0x5d (a flying component, obj): sfx 0xc of bank slot 0x13
// the sound request at +0x8 with the position passed by value (0x4fbd90 takes a CVector, not x, y, z)

// 0x503100
void CAEVehicleAudioEntity::AddFlyingComponentEvent(int ev, CPhysical* obj) {
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13) || !gAudioHardware_bd6f60.IsSoundBankLoaded(0x27, 2)
        || ev != 0x5d)
        return;
    float base = (float)gFrontendVolumes_504[0x5d];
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
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short&)m_DummyEngineBank, slot))
            return -1;
        break;
    case 2:
    case 3:
    case 4:
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short&)m_PlayerEngineBank, 0x28))
            return -1;
        break;
    }
    vol = m_EventVolume + vol;
    if (m_EngineSounds[i].Sound && idx != 5)
        CancelVehicleEngineSound(idx);
    CVector* p;
    switch (i - 1) {
    case 0:
        p = GetVehicleAudioPosition(((CEntity*)m_Entity));
        s.Initialise(m_DummySlot, 0, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        s.m_Flags = 4;
        s.m_Volume = vol;
        s.m_Speed = speed;
        s.m_RollOffFactor = g_93bf90;
        break;
    case 1:
        p = GetVehicleAudioPosition(((CEntity*)m_Entity));
        s.Initialise(m_DummySlot, 1, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        s.m_Flags = 4;
        s.m_Volume = vol;
        s.m_Speed = speed;
        s.m_RollOffFactor = g_93bf8c;
        break;
    case 2:
        p = GetVehicleAudioPosition(((CEntity*)m_Entity));
        s.Initialise(0x28, 1, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        s.m_Volume = vol;
        s.m_Speed = speed;
        s.m_RollOffFactor = g_93bf98;
        s.m_Flags = 4;
        break;
    case 3: {
        p = GetVehicleAudioPosition(((CEntity*)m_Entity));
        s.Initialise(0x28, 0, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        s.m_Volume = vol;
        s.m_Speed = speed;
        m_FramesAgoACLooped = 0;
        s.m_RollOffFactor = g_93bf94;
        s.m_Flags = 0x24;
        if (g_93c038 + m_TimeACStopped > gTimeMs_504) {
            float elapsed = (float)(gTimeMs_504 - m_TimeACStopped);
            float dur = (float)g_93c038;
            float t = dur > elapsed ? elapsed : dur;
            t = 0.0f > t ? 0.0f : (elapsed < dur ? elapsed : dur);
            float r = 1.0f - t / dur;
            float x = (float)g_93c034 > (float)m_ACPlayPercentWhenStopped * r ? (float)m_ACPlayPercentWhenStopped * r : (float)g_93c034;
            float pos = 0.0f > x ? 0.0f : x;
            s.m_PlayTime = (short)pos;
            if (pos > 10.0f)
                m_FramesAgoACLooped = g_93c02c + 1;
        }
        break;
    }
    case 4:
        p = GetVehicleAudioPosition(((CEntity*)m_Entity));
        s.Initialise(0x28, 2, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        s.m_Volume = vol;
        s.m_Speed = speed;
        s.m_RollOffFactor = g_93bf9c;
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
        ((CVehicle*)m_Entity)->GetComponentWorldPosition(g_93c0b8, (intptr_t)out); // slot 25: a component's position
        return out;
    }
    *out = *GetVehicleAudioPosition(((CEntity*)m_Entity));
    return out;
}

extern short g_bfafcc;   // 0xbfafcc
extern float g_bfafe4;   // 0xbfafe4
extern float g_bfaffc;   // 0xbfaffc
extern float g_bfb000;   // 0xbfb000
extern float g_bfb00c;   // 0xbfb00c
extern float g_93bfb0;   // 0x93bfb0
extern float g_93bfbc;   // 0x93bfbc
extern float g_93c00c;   // 0x93c00c
extern float g_93c018;   // 0x93c018
extern float g_93c024;   // 0x93c024
extern float g_93c0a8;   // 0x93c0a8
extern float g_93c0ac;   // 0x93c0ac
extern float g_93c0b0;   // 0x93c0b0
extern float g_93c0d8;   // 0x93c0d8
extern float g_93c0dc;   // 0x93c0dc
extern float g_93c564[]; // 0x93c564 (by gear +0xaa)

// a speed (pitch) by kind (1..5) from the per-frame params: the acceleration (+0x28) tilt, the wheel
// spin (+0x648) for type 1, the gas pedal (+0x20)
// 0x503c20
float CAEVehicleAudioEntity::GetFreqForPlayerEngineSound(tVehicleAudioParams* params, short kind) {
    float wobble = 0.0f;
    bool reverse = -0.001f > params->Speed;
    float tilt;
    if (params->ZOverSpeed > 0.0f) {
        if (g_93c0ac > params->ZOverSpeed)
            tilt = -(params->ZOverSpeed / g_93c0ac * g_93c0a8);
        else
            tilt = -(g_93c0ac / g_93c0ac * g_93c0a8);
    } else {
        float x = g_93c0b0 < params->ZOverSpeed ? params->ZOverSpeed : g_93c0b0;
        tilt = x / g_93c0b0 * g_93c0a8;
    }
    if (reverse)
        tilt = -tilt;
    float r = params->AbsSpeed / params->Transmission->m_aGears[1].ChangeUpVelocity;
    tilt = (1.0f < r ? 1.0f : r) * tilt;
    if (m_AuSettings.VehicleAudioType == 1) {
        CVehicle* v = params->Vehicle;
        wobble = (float)sin(((CBike*)v)->m_leanAngle);
        if (wobble < 0.0f)
            wobble = -wobble;
        wobble = wobble * g_93c0d8;
        if (((char*)v)[0x614] & 0x20)
            wobble = g_93c0dc + wobble;
        wobble = (1.0f < r ? 1.0f : r) * wobble;
    }
    float speed;
    switch (kind) {
    case 1:
        if (params->WheelSpin <= 5.0f)
            speed = (float)(params->WheelSpin / 5.0 * g_93c018 + g_93c00c) * (tilt + 1.0f);
        else
            speed = (float)((params->WheelSpin - 5.0) / 5.0 * g_bfb00c + g_93c01c + g_93c00c) * (tilt + 1.0f);
        speed = (wobble + 1.0f) * speed;
        if (params->ThisAccel > (short)g_93bfb4)
            speed = ((float)(params->ThisAccel - g_bfafd0) / (float)g_bfafcc * g_93bfbc + 1.0f) * speed;
        break;
    case 2: {
        float c = GetFreqForIdle(params->SpeedRatio);
        speed = (wobble + 1.0f) * (tilt + 1.0f) * (c * g_bfafe4 + g_93bfd4);
        if (((CEntity*)params->Vehicle)->m_modelIndex == 0x1c9)
            speed = 1.0f;
        break;
    }
    case 3: {
        float b = m_IsSingleGear ? g_bfaffc : g_93bfe4;
        speed = (wobble + 1.0f) * (tilt + 1.0f)
              * (float)(params->WheelSpin / 5.0 * g_93c024 + m_CrzCount * g_bfaff4 + b);
        if (params->ThisAccel > (short)g_93bfb4)
            speed = ((float)(params->ThisAccel - g_bfafd0) / (float)g_bfafcc * g_93bfbc + 1.0f) * speed;
        break;
    }
    case 4: {
        float b;
        if (!m_IsSingleGear)
            b = (float)(params->WheelSpin / 5.0 * g_93c024 + g_93c564[(unsigned char&)m_AuGear] + g_93bfc0);
        else
            b = (float)(params->WheelSpin / 5.0 * g_93c024 + g_93bfd0);
        speed = (wobble + 1.0f) * (tilt + 1.0f) * b;
        if (params->ThisAccel > (short)g_93bfb4)
            speed = ((float)(params->ThisAccel - g_bfafd0) / (float)g_bfafcc * g_93bfbc + 1.0f) * speed;
        break;
    }
    case 5:
        speed = (wobble + 1.0f) * (tilt + 1.0f) * (params->SpeedRatio * g_bfb000 + g_93bffc);
        break;
    }
    if (((char*)m_Entity)[0x42b] & 0x40)
        speed = g_93bfa8 * speed;
    if (m_NitroOnLastFrame && !(1.0f < m_CurrentNitroRatio) && !(0.0f > m_CurrentNitroRatio))
        return (m_CurrentNitroRatio * g_93bfb0 + 1.0f) * speed;
    return speed;
}

// a looped sound in engine slot idx (1..5 at the vehicle, 7 at (0, 1, 0)) started, else its volume
// and speed updated
// 0x505080
void CAEVehicleAudioEntity::PlayAircraftSound(short idx, short bankSlot, short sfx, float vol, float speed) {
    CAESound s;
    CVector up = { 0.0f, 1.0f, 0.0f };
    int i = idx;
    CAESound* cur = m_EngineSounds[i].Sound;
    if (cur) {
        cur->m_Volume = vol;
        m_EngineSounds[i].Sound->m_Speed = speed;
        return;
    }
    CVector* p;
    switch (i) {
    case 1:
        p = GetVehicleAudioPosition(((CEntity*)m_Entity));
        s.Initialise(bankSlot, sfx, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        s.m_RollOffFactor = 6.0f;
        break;
    case 2:
    case 4:
        p = GetVehicleAudioPosition(((CEntity*)m_Entity));
        s.Initialise(bankSlot, sfx, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        s.m_RollOffFactor = 4.0f;
        break;
    case 3:
        p = GetVehicleAudioPosition(((CEntity*)m_Entity));
        s.Initialise(bankSlot, sfx, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        s.m_RollOffFactor = 1.0f;
        s.m_Doppler = 0.4f;
        break;
    case 5:
        p = GetVehicleAudioPosition(((CEntity*)m_Entity));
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
}

extern float g_bfafb4; // 0xbfafb4
extern float g_93c2d4; // 0x93c2d4
extern float g_93c2d8; // 0x93c2d8

// the vehicle's bank (+0xdc) in its slot (+0xe0): false (and a new slot asked for) when not loaded
// unless the slot still holds it; shared by the two per-frame engines below
static bool IsRcEngineBankReady(CAEVehicleAudioEntity* self) {
    short& slot = self->m_DummySlot;
    unsigned short bank = (unsigned short&)self->m_DummyEngineBank;
    if (slot == -1) {
        slot = CAEVehicleAudioEntity::RequestBankSlot(bank);
        if (slot == -1)
            return false;
    }
    if (gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short&)self->m_DummyEngineBank, slot))
        return true;
    unsigned short i = (unsigned short)(slot - 7);
    if (i <= 9 && gVehicleAudioBankSlots[(short)i].BankID == self->m_DummyEngineBank)
        return false;
    slot = CAEVehicleAudioEntity::RequestBankSlot((unsigned short&)self->m_DummyEngineBank);
    self->m_State = VEHICLE_ENGINE_OFF;
    return false;
}

// a helicopter-like engine (type +0x80 = 4..6?): one loop in slot 2, its volume from the rotor speed
// (+0x9c4) and its speed from the tilt (the matrix's z rows) and pedals, eased by 0.00533 a frame (+0x22c)
// 0x506430
void CAEVehicleAudioEntity::ProcessDummyRCPlane(tVehicleAudioParams* params) {
    float pedal = 0.0f;
    if (!IsRcEngineBankReady(this))
        return;
    if (m_IsWreckedVehicle) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        return;
    }
    float rotor = ((CPlane*)params->Vehicle)->m_fPropSpeed / 0.3400000035762787;
    if (gVehicleAudioPlayerDriver && m_IsPlayerDriver)
        GetAccelAndBrake(params);
    else
        { params->ThisAccel = 0; params->ThisBrake = 0; }
    if (params->ThisAccel > 0)
        pedal = 0.1f;
    if (params->ThisBrake > 0)
        pedal = -0.05f;
    float* m = (float*&)params->Vehicle->m_matrix;
    float fz = -(m[4] * 0.0f + m[5] * 0.0f + m[6]);
    float rz = m[0] * 0.0f + m[1] * 0.0f + m[2];
    if (rz < 0.0f)
        rz = rz * -1.0;
    if (rotor > 1.0f)
        rotor = 1.0f;
    float g = rotor >= 0.2000000029802322 ? (float)((rotor - 0.2000000029802322) / 0.800000011920929) : 0.0f;
    g = 0.2 < g ? g : 0.2;
    float vol = (float)(AudioLog10(g) * 20.0 + g_bfafb4);
    float speed = (float)(fz * 0.15000000596046448 + 1.0 + rz * 0.1000000014901161 + pedal);
    if (0.0f > m_CurrentRotorFrequency)
        m_CurrentRotorFrequency = speed;
    float lim;
    if (m_CurrentRotorFrequency > speed) {
        lim = (float)(m_CurrentRotorFrequency - 0.005333332344889641);
        if (lim > speed)
            speed = lim;
    } else {
        lim = (float)(m_CurrentRotorFrequency + 0.005333332344889641);
        if (lim < speed)
            speed = lim;
    }
    m_CurrentRotorFrequency = speed;
    PlayAircraftSound(2, m_DummySlot, 0, vol, speed);
}

// as 0x506430 for the other engine: the rotor (+0x84c) / 0.22 and the nose-down tilt (1 - the at row's z)
// 0x5066d0
void CAEVehicleAudioEntity::ProcessDummyRCHeli(tVehicleAudioParams* params) {
    float pedal = 0.0f;
    if (!IsRcEngineBankReady(this))
        return;
    if (m_IsWreckedVehicle) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        return;
    }
    float rotor = ((CAutomobile*)params->Vehicle)->m_wheelSpeed[1] / 0.2199999988079071;
    if (gVehicleAudioPlayerDriver && m_IsPlayerDriver)
        GetAccelAndBrake(params);
    else
        { params->ThisAccel = 0; params->ThisBrake = 0; }
    if (params->ThisAccel > 0)
        pedal = 0.1f;
    if (params->ThisBrake > 0)
        pedal = -0.05f;
    float* m = (float*&)params->Vehicle->m_matrix;
    float az = m[8] * 0.0f + m[9] * 0.0f + m[10];
    float tilt = (float)((1.0f - az) * 0.5) / g_93c2d8;
    if (!(tilt < 1.0f))
        tilt = 1.0f;
    if (rotor > 1.0f)
        rotor = 1.0f;
    float g = rotor >= 0.2000000029802322 ? (float)((rotor - 0.2000000029802322) / 0.800000011920929) : 0.0f;
    g = 0.2 < g ? g : 0.2;
    float vol = (float)(AudioLog10(g) * 20.0 + g_93c2d4);
    float speed = (float)(g * 0.19999998807907104 + 0.800000011920929 + tilt * 0.2000000029802322 + pedal);
    if (0.0f > m_CurrentRotorFrequency)
        m_CurrentRotorFrequency = speed;
    float lim;
    if (m_CurrentRotorFrequency > speed) {
        lim = (float)(m_CurrentRotorFrequency - 0.005333332344889641);
        if (lim > speed)
            speed = lim;
    } else {
        lim = (float)(m_CurrentRotorFrequency + 0.005333332344889641);
        if (lim < speed)
            speed = lim;
    }
    m_CurrentRotorFrequency = speed;
    PlayAircraftSound(2, m_DummySlot, 0, vol, speed);
}


// ---- the vehicle audio entity's per-frame sounds (audioV); params: see CAEVehicleAudioEntity
extern unsigned gTimeMs;                    // 0xc0fd74
extern float g_93bf3c; // 0x93bf3c
extern float g_93bf40; // 0x93bf40
extern float g_93bf44; // 0x93bf44
extern float g_93bf48; // 0x93bf48
extern float g_93bf4c; // 0x93bf4c
extern float g_93bf50; // 0x93bf50
extern CAudioEngine gAudio; // 0x93c998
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
    if (m_SurfaceSound) { StopAndClearVehicleSound(m_SurfaceSound); m_SurfaceSoundType = -1; }
    if (m_RoadNoiseSound) { StopAndClearVehicleSound(m_RoadNoiseSound); m_RoadNoiseSoundType = -1; }
    if (m_FlatTireSound) { StopAndClearVehicleSound(m_FlatTireSound); m_FlatTireSoundType = -1; }
    if (m_ReverseGearSound) { StopAndClearVehicleSound(m_ReverseGearSound); m_ReverseGearSoundType = -1; }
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
    if (m_IsPlayerDriver && (m_AuSettings.RadioType == 0 || m_AuSettings.RadioType == 2 || m_AuSettings.RadioType == 3))
        gAudio.StopRadio((intptr_t)&m_AuSettings, 0);
    if (m_DummySlot != -1) {
        unsigned short i = m_DummySlot - 7;
        if (i < 10 && gVehicleAudioBankSlots[(short)i].BankID == m_DummyEngineBank) {
            short u = gVehicleAudioBankSlots[(short)i].RefCount;
            gVehicleAudioBankSlots[(short)i].RefCount = u < 1 ? 0 : u - 1;
        }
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
static inline float IncreaseFadeRatio(float v, float d) {
    v = v + d;
    return v < 1.0f ? v : 1.0f;
}

// the engine state machine (+0xa9: 0 off, 1 gas off, 2 gas on, 10): cross-fades engine slots 1 / 2
// 0x508400
void CAEVehicleAudioEntity::ProcessDummyStateTransition(short state, float a, tVehicleAudioParams* params) {
    (unsigned&)m_TimeLastServiced = gTimeMs;
    char cur = m_State;
    if (cur == 1) {
        if (state == 1) {
            m_State = VEHICLE_ENGINE_DUMMY_IDLE;
            m_FadeIn = IncreaseFadeRatio(m_FadeIn, g_93bf40);
            float v = GetVolumeForDummyIdle(a, m_FadeIn);
            float sp = GetFrequencyForDummyIdle(a, m_FadeIn);
            SetVehicleSoundSpeedAndVolume(m_EngineSounds[2].Sound, sp, v + m_EventVolume);
            m_FadeOut = IncreaseFadeRatio(m_FadeOut, g_93bf44);
            if (m_FadeOut < 0.99) {
                float v2 = GetVolumeForDummyRev(a, m_FadeOut);
                float sp2 = GetFrequencyForDummyRev(a, m_FadeOut);
                SetVehicleSoundSpeedAndVolume(m_EngineSounds[1].Sound, sp2, v2 + m_EventVolume);
                return;
            }
        } else if (state == 2) {
            m_FadeOut = 0.0f;
            m_State = VEHICLE_ENGINE_DUMMY_CRUISE;
            float v = GetVolumeForDummyIdle(a, 0.0f);
            float sp = GetFrequencyForDummyIdle(a, m_FadeOut);
            SetVehicleSoundSpeedAndVolume(m_EngineSounds[2].Sound, sp, m_EventVolume + v);
            m_FadeIn = 0.0f;
            float v2 = GetVolumeForDummyRev(a, 0.0f);
            float sp2 = GetFrequencyForDummyRev(a, m_FadeIn);
            StartVehicleEngineSound(1, sp2, v2);
            return;
        } else {
            m_State = VEHICLE_ENGINE_OFF;
            StopAndClearVehicleSound(m_EngineSounds[2].Sound);
        }
        StopAndClearVehicleSound(m_EngineSounds[1].Sound);
        return;
    }
    if (cur == 2) {
        if (state == 1) {
            m_FadeOut = 0.0f;
            m_State = VEHICLE_ENGINE_DUMMY_IDLE;
            float v = GetVolumeForDummyRev(a, 0.0f);
            float sp = GetFrequencyForDummyRev(a, m_FadeOut);
            SetVehicleSoundSpeedAndVolume(m_EngineSounds[1].Sound, sp, m_EventVolume + v);
            m_FadeIn = 0.0f;
            float v2 = GetVolumeForDummyIdle(a, 0.0f);
            float sp2 = GetFrequencyForDummyIdle(a, m_FadeIn);
            StartVehicleEngineSound(2, sp2, v2);
            return;
        }
        if (state == 2) {
            m_State = VEHICLE_ENGINE_DUMMY_CRUISE;
            m_FadeIn = IncreaseFadeRatio(m_FadeIn, g_93bf48);
            float v = GetVolumeForDummyRev(a, m_FadeIn);
            float sp = GetFrequencyForDummyRev(a, m_FadeIn);
            UpdateVehicleEngineSound(1, sp, v);
            m_FadeOut = IncreaseFadeRatio(m_FadeOut, g_93bf3c);
            float f = m_FadeOut;
            if (f < 0.99) {
                if (0.65 < f && f < 0.75f)
                    params->Vehicle->m_vehicleFlagBytes[3] |= 0x20;
                float v2 = GetVolumeForDummyIdle(a, m_FadeOut);
                float sp2 = GetFrequencyForDummyIdle(a, m_FadeOut);
                UpdateVehicleEngineSound(2, sp2, v2);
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
            float v = GetVolumeForDummyIdle(a, 1.0f);
            float sp = GetFrequencyForDummyIdle(a, 1.0f);
            StartVehicleEngineSound(2, sp, v);
            return;
        }
        if (state == 2) {
            if (cur == 0)
                AddAudioEvent(0x67, 0.0f);
            m_FadeOut = 1.0f;
            m_FadeIn = 1.0f;
            m_State = VEHICLE_ENGINE_DUMMY_CRUISE;
            float v = GetVolumeForDummyRev(a, 1.0f);
            float sp = GetFrequencyForDummyRev(a, 1.0f);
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
    unsigned now = gTimeMs;
    if (!siren) {
        CVehicle* v = params->Vehicle;
        short h = v->m_nAlarmState;
        if (h == 0 || h == -1 || ((unsigned char)v->m_typeStatus & 0xf8) == 0x28)
            GetHornState(&horn, params);
        else {
            if (v->m_hornTimer < gTimeMs)
                v->m_hornTimer = (gTimeMs + 0x2ee);
            horn = params->Vehicle->m_hornTimer < now + 0x177;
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
        short s = RequestBankSlot(m_DummyEngineBank);
        m_DummySlot = s;
        if (s == -1)
            return;
    }
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short&)m_DummyEngineBank, m_DummySlot)) {
        unsigned short i = m_DummySlot - 7;
        if (i < 10 && gVehicleAudioBankSlots[(short)i].BankID == m_DummyEngineBank)
            return;
        m_DummySlot = RequestBankSlot(m_DummyEngineBank);
        m_State = VEHICLE_ENGINE_OFF;
        return;
    }
    float gas;
    short state;
    if (!(params->Vehicle->m_vehicleFlagBytes[0] & 0x10)) {
        gas = 0.0f;
        state = 0;
    } else {
        if (!params->Transmission)
            gas = 0.0f;
        else {
            float f = fabsf(params->Speed / params->Transmission->m_MaxVelocity);
            gas = f;
            if (1.0f < f)
                gas = 1.0f;
            if (gas < 0.0)
                gas = 0.0f;
            else {
                gas = f;
                if (1.0f < f)
                    gas = 1.0f;
            }
        }
        if ((((unsigned char*)m_Entity)[0x36] & 0xf8) == 0x20)
            gas = 0.0f;
        float lim;
        switch (m_State) {
        case VEHICLE_ENGINE_OFF:
        case VEHICLE_ENGINE_DUMMY_IDLE:
        case VEHICLE_ENGINE_RESTART_AFTER_EXIT:
            lim = g_93bf4c;
            break;
        case VEHICLE_ENGINE_DUMMY_CRUISE:
            lim = g_93bf50;
            break;
        default:
            state = 0;
            goto out;
        }
        state = lim <= gas ? 2 : 1;
    }
out:
    ProcessDummyStateTransition(state, gas, params);
}

void __stdcall UpdateGasPedalAudio(CVehicle* vehicle, int type); // 0x501890
void* FindVehicleOfPlayer(); // 0x4e4470 (the player's vehicle)

// builds the per-frame params block and runs the sounds of the vehicle's audio type (+0x80)
// 0x50da40
void CAEVehicleAudioEntity::ProcessVehicle(CVehicle* veh) {
    tVehicleAudioParams params; // Preserve the original partial initialisation below.
    CVehicle* v = veh;
    params.AbsSpeed = 0;
    params.SpeedRatio = 0;
    params.PrevSpeed = 0.0f;
    params.RealRevsRatio = 0;
    params.WheelSpin = 0;
    params.DistSq = 0;
    params.IsDistCalculated = 0;
    params.ZOverSpeed = 0;
    params.GasPedalAudioRevs = 0;
    params.RealGear = 0; params.IsHandbrakeOn = 0;
    params.Vehicle = veh;
    params.Transmission = veh->m_pHandling ? &veh->m_pHandling->m_transmissionData : 0;
    params.ModelIndexMinusOffset = v->m_modelIndex - 400;
    if (((unsigned char)v->m_typeStatus & 0xf8) == 0x10)
        params.Speed = (float)(v->m_fAutoPilotCurrentSpeed / 50.0);
    else {
        CMatrix* m = v->m_matrix;
        params.Speed = v->m_vecMoveSpeed.z * m->up.z + v->m_vecMoveSpeed.x * m->up.x
                          + v->m_vecMoveSpeed.y * m->up.y;
    }
    params.BaseVehicleType = v->m_nVehicleType;
    params.SpecificVehicleType = v->m_nVehicleSubType;
    switch (m_AuSettings.VehicleAudioType) {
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
            if (!m_IsPlayerDriver)
                ProcessDummyVehicleEngine(&params);
            else
                ProcessPlayerVehicleEngine(&params);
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
    case 1:
        if (m_IsWreckedVehicle != 1) {
            UpdateGasPedalAudio(v, params.BaseVehicleType);
            ProcessVehicleRoadNoise(&params);
            if (((params.Vehicle->m_typeStatus & 0xf8) != 0x10))
                ProcessVehicleSkidding(&params);
            ProcessVehicleSirenAlarmHorn(&params);
            if (!m_IsPlayerDriver)
                ProcessDummyVehicleEngine(&params);
            else
                ProcessPlayerVehicleEngine(&params);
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
            if (m_IsPlayerDriver)
                ProcessPlayerBicycle(&params);
            else
                ProcessDummyBicycle(&params);
            ((CBike*)v)->m_PrevSpeed = params.Speed;
        }
        break;
    case 3:
        ProcessBoatEngine(&params);
        ProcessRainOnVehicle(&params);
        ProcessBoatMovingOverWater(&params);
        break;
    case 4:
        UpdateGasPedalAudio(v, params.BaseVehicleType);
        ProcessAircraft(&params);
        ProcessRainOnVehicle(&params);
        break;
    case 5:
        UpdateGasPedalAudio(v, params.BaseVehicleType);
        ProcessAircraft(&params);
        ProcessRainOnVehicle(&params);
        ProcessMovingParts(&params);
        break;
    case 6:
        ProcessAircraft(&params);
        ProcessRainOnVehicle(&params);
        ProcessBoatMovingOverWater(&params);
        break;
    case 8:
        ProcessTrainTrackSound(&params);
        ProcessDummyTrainEngine(&params);
        if (m_IsPlayerDriver)
            ProcessPlayerTrainBrakes(&params);
        break;
    case 9:
        ProcessSpecialVehicle(&params);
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
    if (m_IsPlayerDriver && gVehicleAudioPlayerDriver && !m_IsPlayerDriverAboutToExit
        && (gVehicleAudioPlayerDriver->m_pedState == 0x3f || !gVehicleAudioPlayerDriver->IsAlive()))
        PlayerAboutToExitVehicleAsDriver();
    bool isWrecked = (vehicle->m_typeStatus & 0xf8) == 0x28;
    if (isWrecked && !m_IsWreckedVehicle)
        JustWreckedVehicle();
    m_IsWreckedVehicle = isWrecked;
    char isPlayerDriver = vehicle->m_driver && vehicle->m_driver->IsPlayer();
    bool isOtherVehicle = FindVehicleOfPlayer() != m_Entity;
    char isPlayerPassenger = !isOtherVehicle && !isPlayerDriver;
    if (isPlayerDriver) {
        if (!m_IsPlayerDriver) {
            JustGotInVehicleAsDriver();
            if (!m_IsPlayerPassenger)
                TurnOnRadioForVehicle();
        }
    } else {
        if (m_IsPlayerDriver)
            JustGotOutOfVehicleAsDriver();
        if (isPlayerPassenger && !m_IsPlayerPassenger && !m_IsPlayerDriver)
            TurnOnRadioForVehicle();
        else if (isOtherVehicle && (m_IsPlayerDriver || m_IsPlayerPassenger))
            TurnOffRadioForVehicle();
    }
    m_IsPlayerDriver = isPlayerDriver;
    m_IsPlayerPassenger = isPlayerPassenger;
    ProcessVehicle((CVehicle*)m_Entity);
}

// Aircraft playback helpers.
#include "Camera.h"
#include "Entity.h"
#include "Matrix.h"
float AudioLog10(float a); // 0x4e44b0 (linear to dB)
extern CAEAudioHardware_aes gAudioHardware_bd6f60; // 0xbd6f60

// a vehicle's alarm-like loop (+0x428 bit 4): bank slot 0x13 sfx 0x11 in engine slot 3, louder with
// +0x5a4; everything stops when the bit is clear
// 0x50b3e0
void CAEVehicleAudioEntity::ProcessDummySeaPlane(tVehicleAudioParams* params) {
    CCamMatrix unused; // sic: an unused local matrix (its dtor runs)
    if (!(params->Vehicle->m_vehicleFlagBytes[0] & 0x10)) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
    } else if (gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13)) {
        float f = ((CBoat*)params->Vehicle)->m_EngineSpeed / 0.2199999988079071;
        if (f > 1.0f)
            f = 1.0f;
        f = f >= 0.2000000029802322 ? (float)((f - 0.2000000029802322) / 0.800000011920929) : 0.0f;
        f = 0.2 < f ? f : 0.2;
        PlayAircraftSound(3, 0x13, 0x11, (float)(AudioLog10(f) * 20.0 + 8.0), 1.0f);
    }
}

float GetPiecewiseLinear(float x, short n, float* table); // 0x4e43e0 (piecewise-linear table)
extern float g_93c424[]; // 0x93c424 (4 points: volume by speed)
extern float g_93c2f8[]; // 0x93c2f8 (4 points: pitch by speed)

// the vehicle's bank (+0xdc) in its slot (+0xe0): false (and a new slot asked for) when not loaded
// unless the slot still holds it (the same inlined steps as in AEVehicleAudioEntity.cpp)
static bool IsEngineBankReady(CAEVehicleAudioEntity* self) {
    short& slot = self->m_DummySlot;
    if (slot == -1) {
        slot = CAEVehicleAudioEntity::RequestBankSlot((unsigned short&)self->m_DummyEngineBank);
        if (slot == -1)
            return false;
    }
    if (gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short&)self->m_DummyEngineBank, slot))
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
    if (!IsEngineBankReady(this))
        return;
    if (m_IsWreckedVehicle) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        return;
    }
    float x = (float)fabs(params->Speed / params->Transmission->m_MaxVelocity);
    float c = 1.0f < x ? 1.0f : x;
    x = c >= 0.0 ? (1.0f < x ? 1.0f : x) : 0.0f;
    float vol = GetPiecewiseLinear(x, 4, g_93c424);
    float speed = GetPiecewiseLinear(x, 4, g_93c2f8);
    UpdateGenericVehicleSound(2, m_DummySlot, m_DummyEngineBank, 0, speed, vol, 1.0f);
}

static inline CVector* GetAircraftAudioPosition(CEntity* v) {
    return v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement;
}
extern CMatrix gCamMatrix_bfcdbc; // 0xbfcdbc (the camera's matrix)
extern char* gCamMatrix;          // 0xbfc45c (the camera placeable's matrix)
extern CVector gCamPos;           // 0xbfc44c (its position when it has none)
extern float g_93c104; // 0x93c104
extern float g_93c1d4, g_93c1d8, g_93c1e4; // 0x93c1d4 0x93c1d8 0x93c1e4 (model 0x207)
extern float g_93c1e8, g_93c1ec, g_93c1f8; // 0x93c1e8 0x93c1ec 0x93c1f8 (model 0x208)
extern float g_93c1fc, g_93c200, g_93c204, g_93c210; // 0x93c1fc 0x93c200 0x93c204 0x93c210 (model 0x241)
extern float g_93c214, g_93c218, g_93c224; // 0x93c214 0x93c218 0x93c224 (model 0x250)
extern float g_bfafa4; // 0xbfafa4
extern float g_bfafa8; // 0xbfafa8
extern float g_bfafac; // 0xbfafac

// the four-loop engine of models 0x207 / 0x208 / 0x241 / 0x250 (bank slot 0x13 sfx 10, 0xb, 0x1a, 0xe in
// engine slots 2, 4, 5, 7): front / back loudness by the camera's side of the vehicle, the speed from
// the tilt and the pedals, eased by 0.00533 a frame (+0x22c); +0x230 the rev loop's volume
// 0x50b510
void CAEVehicleAudioEntity::ProcessGenericJet(bool on, tVehicleAudioParams* params, float rev, float gas, float brake, float extraVol,
                                        float speedMul) {
    CCamMatrix cam;
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13))
        return;
    float base1, base2, base3, vol4;
    switch (((CEntity*)params->Vehicle)->m_modelIndex) {
    case 0x207: base1 = g_93c1d4; base2 = g_93c1d8; base3 = g_bfafa4; vol4 = g_93c1e4; break;
    case 0x208: base1 = g_93c1e8; base2 = g_93c1ec; base3 = g_bfafa8; vol4 = g_93c1f8; break;
    case 0x241: base1 = g_93c1fc; base2 = g_93c200; base3 = g_93c204; vol4 = g_93c210; break;
    case 0x250: base1 = g_93c214; base2 = g_93c218; base3 = g_bfafac; vol4 = g_93c224; break;
    default: goto stop;
    }
    if (!on) {
stop:
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        return;
    }
    cam.Func_5b1e10(&gCamMatrix_bfcdbc);
    {
        CVector* cp = gCamMatrix ? (CVector*)(gCamMatrix + 0x30) : &gCamPos;
        CVector* vp = GetAircraftAudioPosition(((CEntity*)m_Entity));
        float dx = vp->x - cp->x, dy = vp->y - cp->y, dz = vp->z - cp->z;
        CVector d = { dx, dy, dz };
        d.Normalise();
        float* m = (float*&)params->Vehicle->m_matrix;
        float side = m[4] * d.x + m[5] * d.y + m[6] * d.z;
        float fz = (float)((m[4] * 0.0f + m[5] * 0.0f + m[6]) * -1.0);
        float rz = m[0] * 0.0f + m[1] * 0.0f + m[2];
        if (rz < 0.0f)
            rz = (float)(rz * -1.0);
        float back = (float)((side + 1.0f) * 0.5);
        float pedals = (float)(gas * 0.1000000014901161 + 0.0f);
        pedals = (float)(pedals - brake * 0.05000000074505806);
        float v1 = (float)(AudioLog10((1.0f - g_93c104 * back) * rev) * 20.0 + base1);
        float v2 = (float)(AudioLog10((float)((back * 0.5 + 0.5) * rev)) * 20.0 + base2);
        m_CurrentDummyEngineVolume = 0.0f < gas ? base3 : (float)(m_CurrentDummyEngineVolume - 1.0);
        float v3 = (float)(AudioLog10(rev) * 20.0 + m_CurrentDummyEngineVolume);
        float speed = (float)(fz * 0.15000000596046448 + 1.0 + rz * 0.1000000014901161 + pedals) * speedMul;
        if (0.0f > m_CurrentRotorFrequency)
            m_CurrentRotorFrequency = speed;
        float lim;
        if (m_CurrentRotorFrequency > speed) {
            lim = (float)(m_CurrentRotorFrequency - 0.005333332344889641);
            if (lim > speed)
                speed = lim;
        } else {
            lim = (float)(m_CurrentRotorFrequency + 0.005333332344889641);
            if (lim < speed)
                speed = lim;
        }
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
    CVehicle* v = params->Vehicle;
    bool prop = ((char*)v)[0x424] >= 0;
    short gas = (short)(v->m_gasPedal * 255.0);
    short brake = (short)(v->m_brakePedal * 255.0);
    short m = gas > brake ? gas : brake;
    float x = (float)(m / 255.0);
    float c = 1.0f < x ? 1.0f : x;
    x = c >= 0.0 ? (1.0f < x ? 1.0f : x) : 0.0f;
    float f = prop ? (float)(x * 0.30000001192092896 + 0.699999988079071) : (float)(((CPlane*)v)->m_fPropSpeed / 0.3400000035762787);
    if (f > 1.0f)
        f = 1.0f;
    float rev = f >= 0.2000000029802322 ? (float)((f - 0.2000000029802322) / 0.800000011920929) : 0.0f;
    ProcessGenericJet((v->m_vehicleFlagBytes[0] & 0x10) || prop, params, rev, (float)(gas / 255.0), (float)(brake / 255.0), 0.0f, 1.0f);
}

extern float g_93c344[]; // 0x93c344 (4 points: volume by speed)
extern float g_bfb040;   // 0xbfb040
extern float g_93c33c;   // 0x93c33c
extern float g_93c338;   // 0x93c338

// a slot-1 loop (the bank's sfx 0) for a moving vehicle (+0x428 bit 4) by its speed along the top
// speed; silent when parked (status 4 << 3) or slower than 0.05
// 0x50ce50
void CAEVehicleAudioEntity::ProcessDummyGolfCart(tVehicleAudioParams* params) {
    if (!IsEngineBankReady(this))
        return;
    if (!(params->Vehicle->m_vehicleFlagBytes[0] & 0x10) || m_IsWreckedVehicle) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        return;
    }
    float x = 0.0f;
    if (params->Transmission) {
        float a = (float)fabs(params->Speed / params->Transmission->m_MaxVelocity);
        float c = 1.0f < a ? 1.0f : a;
        if (c >= 0.0)
            x = 1.0f < a ? 1.0f : a;
    }
    if ((((CEntity*)m_Entity)->m_typeStatus & 0xf8) == 0x20)
        x = 0.0f;
    if (x < 0.05) {
        StopAndClearVehicleSound(m_EngineSounds[1].Sound);
        return;
    }
    float v = AudioLog10(GetPiecewiseLinear(x, 4, g_93c344));
    UpdateGenericVehicleSound(1, m_DummySlot, m_DummyEngineBank, 0, g_bfb040 * x + g_93c33c, (float)(v * 20.0 + g_93c338), 2.0f);
}

#include "Pad.h"
CPad* GetPad(int i); // 0x550530 (the 0x134-byte pad i at 0xc007e8)
extern float g_bfb034; // 0xbfb034
extern float g_bfb038; // 0xbfb038
extern float g_93c318; // 0x93c318
extern float g_93c320; // 0x93c320
extern float g_93c328; // 0x93c328

// a rotor engine (slot 1): volume from the rotor speed (+0x9c4), pitch also from the blade turn
// (+0x988) and pad 0's pedals when the player drives, eased by 0.00533 a frame (+0x22c)
// 0x50cb40
void CAEVehicleAudioEntity::ProcessDummyHovercraft(tVehicleAudioParams* params) {
    CPad* pad = GetPad(0);
    if (!IsEngineBankReady(this))
        return;
    CVehicle* v = params->Vehicle;
    if (!(v->m_vehicleFlagBytes[0] & 0x10) || m_IsWreckedVehicle) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        return;
    }
    float t = (float)(((CPlane*)v)->m_fLeftRightSkid / 1.5);
    float turn = (float)fabs(t);
    turn = 1.0f < turn ? 1.0f : (0.0f > turn ? 0.0f : turn);
    float pedal = 0.0f; // sic: uninitialised in the original (the dead vehicle pointer's slot)
    short gas, brake;
    if ((v->m_typeStatus & 0xf8) == 0) {
        if (0.001f > params->Speed) {
            gas = pad->GetAccelerate();
            gas = gas - pad->GetBrake();
            brake = 0;
        } else {
            brake = pad->GetBrake();
            gas = pad->GetAccelerate();
        }
    } else {
        gas = brake = (short)(intptr_t)params; // sic: both read the argument slot's low word
    }
    if (gas > 0)
        pedal = 0.1f;
    if (brake > 0)
        pedal = -0.05f;
    float r = (float)(((CPlane*)v)->m_fPropSpeed / 0.3400000035762787);
    r = 1.0f < r ? 1.0f : (0.0f > r ? 0.0f : r);
    float vol = g_bfb034 * r + g_93c318;
    float speed = g_93c328 * turn + r * g_bfb038 + g_93c320 + pedal;
    if (0.0f > m_CurrentRotorFrequency)
        m_CurrentRotorFrequency = speed;
    float lim;
    if (m_CurrentRotorFrequency > speed) {
        lim = (float)(m_CurrentRotorFrequency - 0.005333332344889641);
        if (lim > speed)
            speed = lim;
    } else {
        lim = (float)(m_CurrentRotorFrequency + 0.005333332344889641);
        if (lim < speed)
            speed = lim;
    }
    m_CurrentRotorFrequency = speed;
    UpdateGenericVehicleSound(1, m_DummySlot, m_DummyEngineBank, 0, speed, vol, 3.5f);
}

bool RandomBool(float p);          // 0x4e42c0 (random: true with probability p)
int RandomTrackIndex(int lo, int hi); // 0x4e4240 (random in [lo, hi])
extern short g_93c130;             // 0x93c130
extern float g_93c134;             // 0x93c134
extern float g_93c138;             // 0x93c138
extern int g_93c110, g_93c114, g_93c118, g_93c11c; // 0x93c110 0x93c114 0x93c118 0x93c11c (off-time ranges)
extern int g_93c120, g_93c124, g_93c128, g_93c12c; // 0x93c120 0x93c124 0x93c128 0x93c12c (on-time ranges)
extern float g_93c144, g_93c148, g_93c14c, g_93c150; // 0x93c144 0x93c148 0x93c14c 0x93c150
extern float g_93c154, g_93c158, g_93c15c, g_93c160; // 0x93c154 0x93c158 0x93c15c 0x93c160

// the plane engine with a sputter (+0xbc on / off, switched at +0xb8 for a random time) by the height
// (+0x4c0) band, through 0x50b510
// 0x50d220
void CAEVehicleAudioEntity::ProcessPlayerJet(tVehicleAudioParams* params) {
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13))
        return;
    bool prop = ((char*)params->Vehicle)[0x424] >= 0;
    if (prop)
        { params->ThisAccel = 0; params->ThisBrake = 0; }
    else
        GetAccelAndBrake(params);
    short m = params->ThisAccel > params->ThisBrake ? params->ThisAccel : params->ThisBrake;
    float x = (float)(m / 255.0);
    float c = 1.0f < x ? 1.0f : x;
    x = c >= 0.0 ? (1.0f < x ? 1.0f : x) : 0.0f;
    float f = prop ? (float)(x * 0.30000001192092896 + 0.699999988079071)
                   : (float)(((CPlane*)params->Vehicle)->m_fPropSpeed / 0.3400000035762787);
    if (f > 1.0f)
        f = 1.0f;
    float rev = f >= 0.2000000029802322 ? (float)((f - 0.2000000029802322) / 0.800000011920929) : 0.0f;
    rev = 0.2 < rev ? rev : 0.2;
    if (m_DoCountStalls)
        m_StalledCount = g_93c130;
    float h = params->Vehicle->m_fHealth;
    float speedMul, extraVol;
    if (h < 250.0) {
        speedMul = g_93c144;
        extraVol = g_93c148;
    } else if (h < 390.0f) {
        speedMul = g_93c14c;
        extraVol = g_93c150;
    } else if (h < 460.0) {
        speedMul = g_93c154;
        extraVol = g_93c158;
    } else if (h < 650.0f) {
        speedMul = g_93c15c;
        extraVol = g_93c160;
    } else {
        speedMul = 1.0f;
        extraVol = 0.0f;
        goto play;
    }
    if (gTimeMs > m_SwapStalledTime) {
        int lo, hi;
        if (m_IsSilentStalled) {
            m_IsSilentStalled = 0;
            if (RandomBool(g_93c134)) { lo = g_93c110; hi = g_93c114; }
            else { lo = g_93c118; hi = g_93c11c; }
        } else {
            m_IsSilentStalled = 1;
            if (RandomBool(g_93c138)) { lo = g_93c120; hi = g_93c124; }
            else { lo = g_93c128; hi = g_93c12c; }
        }
        unsigned now = gTimeMs;
        m_SwapStalledTime = RandomTrackIndex(lo, hi) + now;
    }
    {
        int n = m_StalledCount - 1;
        m_StalledCount = n < 0 ? 0 : n;
    }
    if (!m_IsSilentStalled)
        extraVol = 0.0f;
play:
    ProcessGenericJet((params->Vehicle->m_vehicleFlagBytes[0] >> 4) & 1, params, rev, (float)(params->ThisAccel / 255.0),
                (float)(params->ThisBrake / 255.0), extraVol, speedMul);
}

extern float g_93c16c[]; // 0x93c16c (3 points: rev by rotor speed)
extern float g_93c13c;   // 0x93c13c
extern float g_93c140;   // 0x93c140

// the plane-with-sputter engine on bank 0x28 (+0xde in slot 0x28) and bank slot 0x13: front / back loops
// (slots 2 / 4), the rev loop (3) and a distant drone (1) by the camera's distance; the sputter as 0x50d220
// 0x508d40
void CAEVehicleAudioEntity::ProcessPlayerProp(tVehicleAudioParams* params) {
    CCamMatrix cam;
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short&)m_PlayerEngineBank, 0x28)
        || !gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13))
        return;
    CVehicle* v = params->Vehicle;
    if (!(v->m_vehicleFlagBytes[0] & 0x10)) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        return;
    }
    float x = (float)(((CPlane*)v)->m_fPropSpeed / 0.3400000035762787);
    float c = 1.0f < x ? 1.0f : x;
    x = c >= 0.0 ? (1.0f < x ? 1.0f : x) : 0.0f;
    float rev = GetPiecewiseLinear(x, 3, g_93c16c);
    GetAccelAndBrake(params);
    cam.Func_5b1e10(&gCamMatrix_bfcdbc);
    CVector* cp = gCamMatrix ? (CVector*)(gCamMatrix + 0x30) : &gCamPos;
    CVector* vp = GetAircraftAudioPosition(((CEntity*)m_Entity));
    float dx = vp->x - cp->x, dy = vp->y - cp->y, dz = vp->z - cp->z;
    CVector d = { dx, dy, dz };
    d.Normalise();
    float* m = (float*&)params->Vehicle->m_matrix;
    float side = m[4] * d.x + m[5] * d.y + m[6] * d.z;
    float fz = (float)((m[4] * 0.0f + m[5] * 0.0f + m[6]) * -1.0);
    float rz = m[0] * 0.0f + m[1] * 0.0f + m[2];
    if (rz < 0.0f)
        rz = (float)(rz * -1.0);
    short gas = params->ThisAccel, brake = params->ThisBrake;
    float back = (float)((side + 1.0f) * 0.5);
    float v1 = (float)(AudioLog10((1.0f - g_93c104 * back) * rev) * 20.0 + 8.0);
    float v2 = (float)(AudioLog10((float)((back * 0.5 + 0.5) * rev)) * 20.0 + 8.0);
    float v3 = (float)(AudioLog10(rev) * 20.0 + 8.0);
    float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
    float v4;
    if (dist >= 128.0f)
        v4 = (float)(AudioLog10(rev) * 20.0 + 8.0);
    else if (48.0f <= dist) {
        double farVolume = AudioLog10((float)((dist - 48.0) / 80.0)) * 20.0;
        v4 = (float)(AudioLog10(rev) * 20.0 + farVolume + 8.0);
    } else
        v4 = -100.0f;
    if (m_DoCountStalls)
        m_StalledCount = g_93c130;
    float speedMul = 1.0f, extraVol;
    if (m_StalledCount >= 1 && !(char)((CAutomobile*)v)->m_nNumContactWheels) {
        speedMul = g_93c13c;
        extraVol = g_93c140;
    } else {
        float h = params->Vehicle->m_fHealth;
        if (h < 250.0) {
            speedMul = g_93c144;
            extraVol = g_93c148;
        } else if (h < 390.0f) {
            speedMul = g_93c14c;
            extraVol = g_93c150;
        } else if (h < 460.0) {
            speedMul = g_93c154;
            extraVol = g_93c158;
        } else if (h < 650.0f) {
            speedMul = g_93c15c;
            extraVol = g_93c160;
        } else
            goto off;
    }
    if (gTimeMs > m_SwapStalledTime) {
        int lo, hi;
        if (m_IsSilentStalled) {
            m_IsSilentStalled = 0;
            if (RandomBool(g_93c134)) { lo = g_93c110; hi = g_93c114; }
            else { lo = g_93c118; hi = g_93c11c; }
        } else {
            m_IsSilentStalled = 1;
            if (RandomBool(g_93c138)) { lo = g_93c120; hi = g_93c124; }
            else { lo = g_93c128; hi = g_93c12c; }
        }
        unsigned now = gTimeMs;
        m_SwapStalledTime = RandomTrackIndex(lo, hi) + now;
    }
    {
        int n = m_StalledCount - 1;
        m_StalledCount = n < 0 ? 0 : n;
    }
    if (!m_IsSilentStalled) {
off:
        extraVol = 0.0f;
    }
    float speed = (float)(fz * 0.15000000596046448 + 1.0 + rz * 0.1000000014901161
                          + ((float)(gas / 255.0) * 0.1000000014901161 + 0.0f - (float)(brake / 255.0) * 0.05000000074505806))
                * speedMul;
    if (0.0f > m_CurrentRotorFrequency)
        m_CurrentRotorFrequency = speed;
    float lim;
    if (m_CurrentRotorFrequency > speed) {
        lim = (float)(m_CurrentRotorFrequency - 0.005333332344889641);
        if (lim > speed)
            speed = lim;
    } else {
        lim = (float)(m_CurrentRotorFrequency + 0.005333332344889641);
        if (lim < speed)
            speed = lim;
    }
    m_CurrentRotorFrequency = speed;
    PlayAircraftSound(2, 0x28, 0, extraVol + v1, speed);
    PlayAircraftSound(4, 0x28, 1, extraVol + v2, speed);
    PlayAircraftSound(3, 0x13, 0x11, extraVol + v3, 1.0f);
    PlayAircraftSound(1, 0x13, 0x10, extraVol + v4, 1.0f);
}

// the sputter timer of the plane engines (inlined in each of them): +0xbc flips when +0xb8 passes,
// the next switch after a random time from the on / off ranges; +0xb4 counts down
static void UpdateAircraftStallState(CAEVehicleAudioEntity* self) {
    if (gTimeMs > self->m_SwapStalledTime) {
        int lo, hi;
        if (self->m_IsSilentStalled) {
            self->m_IsSilentStalled = 0;
            if (RandomBool(g_93c134)) { lo = g_93c110; hi = g_93c114; }
            else { lo = g_93c118; hi = g_93c11c; }
        } else {
            self->m_IsSilentStalled = 1;
            if (RandomBool(g_93c138)) { lo = g_93c120; hi = g_93c124; }
            else { lo = g_93c128; hi = g_93c12c; }
        }
        unsigned now = gTimeMs;
        self->m_SwapStalledTime = RandomTrackIndex(lo, hi) + now;
    }
    int n = self->m_StalledCount - 1;
    self->m_StalledCount = n < 0 ? 0 : n;
}

// speed eased toward by at most 0.00533 a frame (cur < 0: jumps there), inlined in each engine
static float EaseEngineFrequency(float& cur, float speed) {
    if (0.0f > cur)
        cur = speed;
    float lim;
    if (cur > speed) {
        lim = (float)(cur - 0.005333332344889641);
        if (lim > speed)
            speed = lim;
    } else {
        lim = (float)(cur + 0.005333332344889641);
        if (lim < speed)
            speed = lim;
    }
    cur = speed;
    return speed;
}

// as 0x508d40 for a plane that can also be propeller-driven (+0x424 >= 0): the pedals from the vehicle's
// own gas / brake (+0x49c / +0x4a0), the sputter by height band only
// 0x5093f0
void CAEVehicleAudioEntity::ProcessAIProp(tVehicleAudioParams* params) {
    CCamMatrix cam;
    float pedal = 0.0f;
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13)
        || !gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short&)m_PlayerEngineBank, 0x28))
        return;
    CVehicle* v = params->Vehicle;
    bool prop = ((char*)v)[0x424] >= 0;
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
    float c = 1.0f < x ? 1.0f : x;
    x = 0.0f <= c ? (1.0f < x ? 1.0f : x) : 0.0f;
    float f = prop ? (float)(x * 0.30000001192092896 + 0.699999988079071) : (float)(((CPlane*)v)->m_fPropSpeed / 0.3400000035762787);
    c = 1.0f < f ? 1.0f : f;
    f = 0.0f <= c ? (1.0f < f ? 1.0f : f) : 0.0f;
    float rev = GetPiecewiseLinear(f, 3, g_93c16c);
    cam.Func_5b1e10(&gCamMatrix_bfcdbc);
    CVector* cp = gCamMatrix ? (CVector*)(gCamMatrix + 0x30) : &gCamPos;
    CVector* vp = GetAircraftAudioPosition(((CEntity*)m_Entity));
    float dx = vp->x - cp->x, dy = vp->y - cp->y, dz = vp->z - cp->z;
    CVector d = { dx, dy, dz };
    d.Normalise();
    CMatrix* matrix = params->Vehicle->m_matrix;
    float side = matrix->up.x * d.x + matrix->up.y * d.y + matrix->up.z * d.z;
    float fz = (float)((matrix->up.x * 0.0f + matrix->up.y * 0.0f + matrix->up.z) * -1.0);
    float rz = matrix->right.x * 0.0f + matrix->right.y * 0.0f + matrix->right.z;
    if (rz < 0.0f)
        rz = (float)(rz * -1.0);
    float back = (float)((side + 1.0f) * 0.5);
    if (params->ThisAccel > 0)
        pedal = (float)(0.1000000014901161 + 0.0f);
    if (params->ThisBrake > 0)
        pedal = (float)(pedal - 0.05000000074505806);
    float v1 = (float)(AudioLog10((1.0f - g_93c104 * back) * rev) * 20.0 + 8.0);
    float v2 = (float)(AudioLog10((float)((back * 0.5 + 0.5) * rev)) * 20.0 + 8.0);
    float v3 = (float)(AudioLog10(rev) * 20.0 + 8.0);
    float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
    float v4;
    if (dist >= 128.0f)
        v4 = (float)(AudioLog10(rev) * 20.0 + 8.0);
    else if (48.0f <= dist) {
        double farVolume = AudioLog10((float)((dist - 48.0) / 80.0)) * 20.0;
        v4 = (float)(AudioLog10(rev) * 20.0 + farVolume + 8.0);
    } else
        v4 = -100.0f;
    if (m_DoCountStalls)
        m_StalledCount = g_93c130;
    float speedMul = 1.0f, extraVol;
    float h = params->Vehicle->m_fHealth;
    if (h < 250.0) {
        speedMul = g_93c144;
        extraVol = g_93c148;
    } else if (h < 390.0f) {
        speedMul = g_93c14c;
        extraVol = g_93c150;
    } else if (h < 460.0) {
        speedMul = g_93c154;
        extraVol = g_93c158;
    } else if (h < 650.0f) {
        speedMul = g_93c15c;
        extraVol = g_93c160;
    } else
        goto off;
    UpdateAircraftStallState(this);
    if (!m_IsSilentStalled) {
off:
        extraVol = 0.0f;
    }
    float speed = EaseEngineFrequency(m_CurrentRotorFrequency,
                           (float)(fz * 0.15000000596046448 + 1.0 + rz * 0.1000000014901161 + pedal) * speedMul);
    PlayAircraftSound(2, 0x28, 0, extraVol + v1, speed);
    PlayAircraftSound(4, 0x28, 1, extraVol + v2, speed);
    PlayAircraftSound(3, 0x13, 0x11, extraVol + v3, 1.0f);
    PlayAircraftSound(1, 0x13, 0x10, extraVol + v4, 1.0f);
}

// the camera's distance to the vehicle (inlined in the plane engines)
static float GetVehicleDistanceFromCamera(CEntity* veh) {
    CVector* cp = gCamMatrix ? (CVector*)(gCamMatrix + 0x30) : &gCamPos;
    CVector* vp = GetAircraftAudioPosition(veh);
    float dx = vp->x - cp->x, dy = vp->y - cp->y, dz = vp->z - cp->z;
    return (float)sqrt(dx * dx + dy * dy + dz * dz);
}

// the vehicle's own engine bank for a plane: a loop (sfx 1) in slot 2 eased by the tilt, the distant
// drone (sfx 0) in slot 1 by the camera's distance
// 0x509b30
void CAEVehicleAudioEntity::ProcessDummyProp(tVehicleAudioParams* params) {
    CCamMatrix unused; // sic: an unused local matrix (its dtor runs)
    if (m_DummyEngineBank == -1 || !IsEngineBankReady(this)
        || !gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13))
        return;
    CVehicle* v = params->Vehicle;
    bool prop = ((char*)v)[0x424] >= 0;
    if (!(v->m_vehicleFlagBytes[0] & 0x10) && !prop) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        return;
    }
    short gas = (short)(v->m_gasPedal * 255.0);
    short brake = (short)(v->m_brakePedal * 255.0);
    short m = gas > brake ? gas : brake;
    float x = (float)(m / 255.0);
    float c = 1.0f < x ? 1.0f : x;
    x = 0.0f <= c ? (1.0f < x ? 1.0f : x) : 0.0f;
    float f = prop ? (float)(x * 0.30000001192092896 + 0.699999988079071) : (float)(((CPlane*)v)->m_fPropSpeed / 0.3400000035762787);
    c = 1.0f < f ? 1.0f : f;
    f = 0.0f <= c ? (1.0f < f ? 1.0f : f) : 0.0f;
    float rev = GetPiecewiseLinear(f, 3, g_93c16c);
    CMatrix* matrix = params->Vehicle->m_matrix;
    float rz = matrix->right.x * 0.0f + matrix->right.y * 0.0f + matrix->right.z;
    if (rz < 0.0f)
        rz = (float)(rz * -1.0);
    float v1 = (float)(AudioLog10(rev) * 20.0 + 8.0);
    float speed = EaseEngineFrequency(m_CurrentRotorFrequency, (float)(rz * 0.1000000014901161
                           + (matrix->up.z + matrix->up.x * 0.0f + matrix->up.y * 0.0f) * -1.0 * 0.15000000596046448 + 1.0));
    float dist = GetVehicleDistanceFromCamera(((CEntity*)m_Entity));
    float v4;
    if (dist >= 128.0f)
        v4 = (float)(AudioLog10(rev) * 20.0 + 8.0);
    else if (48.0f <= dist) {
        double farVolume = AudioLog10((float)((dist - 48.0) / 80.0)) * 20.0;
        v4 = (float)(AudioLog10(rev) * 20.0 + farVolume + 8.0);
    } else
        v4 = -100.0f;
    PlayAircraftSound(2, m_DummySlot, 1, v1, speed);
    PlayAircraftSound(1, m_DummySlot, 0, v4, 1.0f);
}

float RandomFloatInRange(float lo, float hi); // 0x4e4280
extern float g_93c1ac[]; // 0x93c1ac (5 points: rev by rotor speed)
extern float g_93c184[]; // 0x93c184 (5 points: pitch by rotor speed)
extern float g_93c164;   // 0x93c164
extern float g_93c168;   // 0x93c168 (the low-flying pitch wobble)

// the helicopter engine (bank +0xde in slot 0x28): the rotor (+0x84c / 0.22) drives front / back loops
// (slots 2 / 4), a rev loop (3) and the distant drone (1, bank slot 0x13 sfx 3); the pitch wobbles
// when low (+0x4c0 < 390) and eases faster at low rotor speed
// 0x509fd0
void CAEVehicleAudioEntity::ProcessPlayerHeli(tVehicleAudioParams* params) {
    CCamMatrix cam;
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short&)m_PlayerEngineBank, 0x28)
        || !gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13))
        return;
    float r = (float)(((CAutomobile*)params->Vehicle)->m_wheelSpeed[1] / 0.2199999988079071);
    float c = 1.0f < r ? 1.0f : r;
    r = c >= 0.0 ? (1.0f < r ? 1.0f : r) : 0.0f;
    float rev = GetPiecewiseLinear(r, 5, g_93c1ac);
    float pitch = GetPiecewiseLinear(r, 5, g_93c184);
    GetAccelAndBrake(params);
    cam.Func_5b1e10(&gCamMatrix_bfcdbc);
    CVector* cp = gCamMatrix ? (CVector*)(gCamMatrix + 0x30) : &gCamPos;
    CVector* vp = GetAircraftAudioPosition(((CEntity*)m_Entity));
    float dx = vp->x - cp->x, dy = vp->y - cp->y, dz = vp->z - cp->z;
    CVector d = { dx, dy, dz };
    d.Normalise();
    CMatrix* matrix = params->Vehicle->m_matrix;
    float back = (float)((matrix->up.z * d.z + d.x * matrix->up.x + matrix->up.y * d.y + 1.0f) * 0.5);
    if (r > 1.0f)
        r = 1.0f;
    short gas = params->ThisAccel, brake = params->ThisBrake;
    float v1 = (float)(AudioLog10((1.0f - g_93c104 * back) * rev) * 20.0 + 8.0);
    float v2 = (float)(AudioLog10((float)((back * 0.5 + 0.5) * rev)) * 20.0 + 8.0);
    float v3 = (float)(AudioLog10(rev) * 20.0 + 2.0);
    float speed = (float)(((float)(gas / 255.0) * 0.1000000014901161 + 0.0f
                           - (float)(brake / 255.0) * 0.05000000074505806) + 1.0f) * pitch
                * (float)((1.0f - (matrix->at.z + matrix->at.x * 0.0f + matrix->at.y * 0.0f)) * 0.5 * 0.2000000029802322 + 1.0);
    if (params->Vehicle->m_fHealth < 390.0f)
        speed = (float)((RandomFloatInRange((float)(g_93c168 * -1.0), g_93c168) + g_93c164) * speed);
    if (0.0f > m_CurrentRotorFrequency)
        m_CurrentRotorFrequency = speed;
    float lim;
    if (m_CurrentRotorFrequency > speed) {
        double step = r < 0.63 ? 0.03 : 0.005333332344889641;
        lim = (float)(m_CurrentRotorFrequency - step);
        if (lim > speed)
            speed = lim;
    } else {
        double step = r < 0.63 ? 0.03 : 0.005333332344889641;
        lim = (float)(m_CurrentRotorFrequency + step);
        if (lim < speed)
            speed = lim;
    }
    m_CurrentRotorFrequency = speed;
    float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
    float v4;
    if (dist >= 128.0f)
        v4 = (float)(AudioLog10(rev) * 20.0 + 8.0);
    else if (48.0f <= dist) {
        double farVolume = AudioLog10((float)((dist - 48.0) / 80.0)) * 20.0;
        v4 = (float)(AudioLog10(rev) * 20.0 + farVolume + 8.0);
    } else
        v4 = -100.0f;
    PlayAircraftSound(2, 0x28, 0, v1, speed);
    PlayAircraftSound(4, 0x28, 1, v2, speed);
    PlayAircraftSound(3, 0x28, 3, v3, 1.0f);
    PlayAircraftSound(1, 0x13, 3, v4, 1.0f);
}

// as 0x509fd0 without the pedals (an AI or remote helicopter)
// 0x50a500
void CAEVehicleAudioEntity::ProcessAIHeli(tVehicleAudioParams* params) {
    CCamMatrix cam;
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short&)m_PlayerEngineBank, 0x28)
        || !gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13))
        return;
    float r = (float)(((CAutomobile*)params->Vehicle)->m_wheelSpeed[1] / 0.2199999988079071);
    float c = 1.0f < r ? 1.0f : r;
    r = c >= 0.0 ? (1.0f < r ? 1.0f : r) : 0.0f;
    float rev = GetPiecewiseLinear(r, 5, g_93c1ac);
    float pitch = GetPiecewiseLinear(r, 5, g_93c184);
    cam.Func_5b1e10(&gCamMatrix_bfcdbc);
    CVector* cp = gCamMatrix ? (CVector*)(gCamMatrix + 0x30) : &gCamPos;
    CVector* vp = GetAircraftAudioPosition(((CEntity*)m_Entity));
    float dx = vp->x - cp->x, dy = vp->y - cp->y, dz = vp->z - cp->z;
    CVector d = { dx, dy, dz };
    d.Normalise();
    CMatrix* matrix = params->Vehicle->m_matrix;
    float back = (float)((matrix->up.z * d.z + matrix->up.x * d.x + matrix->up.y * d.y + 1.0f) * 0.5);
    if (r > 1.0f)
        r = 1.0f;
    float v1 = (float)(AudioLog10((1.0f - g_93c104 * back) * rev) * 20.0 + 8.0);
    float v2 = (float)(AudioLog10((float)((back * 0.5 + 0.5) * rev)) * 20.0 + 8.0);
    float v3 = (float)(AudioLog10(rev) * 20.0 + 2.0);
    float speed = (float)((1.0f - (matrix->at.x * 0.0f + matrix->at.y * 0.0f + matrix->at.z)) * 0.5 * 0.2000000029802322 + 1.0) * pitch;
    if (params->Vehicle->m_fHealth < 390.0f)
        speed = (float)((RandomFloatInRange((float)(g_93c168 * -1.0), g_93c168) + g_93c164) * speed);
    if (0.0f > m_CurrentRotorFrequency)
        m_CurrentRotorFrequency = speed;
    float lim;
    if (m_CurrentRotorFrequency > speed) {
        double step = r < 0.63 ? 0.03 : 0.005333332344889641;
        lim = (float)(m_CurrentRotorFrequency - step);
        if (lim > speed)
            speed = lim;
    } else {
        double step = r < 0.63 ? 0.03 : 0.005333332344889641;
        lim = (float)(m_CurrentRotorFrequency + step);
        if (lim < speed)
            speed = lim;
    }
    m_CurrentRotorFrequency = speed;
    float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
    float v4;
    if (dist >= 128.0f)
        v4 = (float)(AudioLog10(rev) * 20.0 + 8.0);
    else if (48.0f <= dist) {
        double farVolume = AudioLog10((float)((dist - 48.0) / 80.0)) * 20.0;
        v4 = (float)(AudioLog10(rev) * 20.0 + farVolume + 8.0);
    } else
        v4 = -100.0f;
    PlayAircraftSound(2, 0x28, 0, v1, speed);
    PlayAircraftSound(4, 0x28, 1, v2, speed);
    PlayAircraftSound(3, 0x28, 3, v3, 1.0f);
    PlayAircraftSound(1, 0x13, 3, v4, 1.0f);
}

extern float gUnderWaterness; // 0xd0d07c (>= 0.5: only the drone plays)
extern float g_93c10c; // 0x93c10c

// a helicopter on bank slot 0x13 (or bank 0xd in slot 0x12 when +0xde is 0xc): front / back / rev
// loops and the distant drone as 0x50a500
// 0x50a9e0
void CAEVehicleAudioEntity::ProcessDummyHeli(tVehicleAudioParams* params) {
    CCamMatrix cam;
    if ((m_PlayerEngineBank == 0xc && !gAudioHardware_bd6f60.IsSoundBankLoaded(0xd, 0x12))
        || !gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13))
        return;
    float r = (float)(((CAutomobile*)params->Vehicle)->m_wheelSpeed[1] / 0.2199999988079071);
    float c = 1.0f < r ? 1.0f : r;
    r = c >= 0.0 ? (1.0f < r ? 1.0f : r) : 0.0f;
    float rev = GetPiecewiseLinear(r, 5, g_93c1ac);
    float pitch = GetPiecewiseLinear(r, 5, g_93c184);
    cam.Func_5b1e10(&gCamMatrix_bfcdbc);
    CVector* cp = gCamMatrix ? (CVector*)(gCamMatrix + 0x30) : &gCamPos;
    CVector* vp = GetAircraftAudioPosition(((CEntity*)m_Entity));
    float dx = vp->x - cp->x, dy = vp->y - cp->y, dz = vp->z - cp->z;
    CVector d = { dx, dy, dz };
    d.Normalise();
    CMatrix* matrix = params->Vehicle->m_matrix;
    float back = (float)((matrix->up.z * d.z + d.x * matrix->up.x + matrix->up.y * d.y + 1.0f) * 0.5);
    float v1 = (float)(AudioLog10((1.0f - back) * rev) * 20.0 + 8.0);
    float v2 = (float)(AudioLog10((float)((back * 0.5 + 0.5) * rev)) * 20.0 + 8.0);
    float v3 = (float)(AudioLog10(rev) * 20.0 + 2.0);
    float speed = (float)((1.0f - (matrix->at.x * 0.0f + matrix->at.y * 0.0f + matrix->at.z)) * 0.5 * 0.2000000029802322 + 1.0) * pitch;
    if (params->Vehicle->m_fHealth < 390.0f)
        speed = (float)((RandomFloatInRange((float)(g_93c168 * -1.0), g_93c168) + g_93c164) * speed);
    speed = EaseEngineFrequency(m_CurrentRotorFrequency, speed);
    float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
    float v4;
    if (dist >= 128.0f)
        v4 = (float)(AudioLog10(rev) * 20.0 + 8.0);
    else if (48.0f <= dist) {
        double farVolume = AudioLog10((float)((dist - 48.0) / 80.0)) * 20.0;
        v4 = (float)(AudioLog10(rev) * 20.0 + farVolume + 8.0);
    } else
        v4 = -100.0f;
    short bankSlot, sfx;
    if (0.5f > gUnderWaterness) {
        if (m_PlayerEngineBank == 0xc) {
            PlayAircraftSound(2, 0x12, 1, g_93c10c + (float)(AudioLog10(rev) * 20.0 + 8.0), speed);
            v4 = g_93c10c + v4;
            bankSlot = 0x12;
            sfx = 0;
            goto drone;
        }
        PlayAircraftSound(2, 0x13, 5, v1, speed);
        PlayAircraftSound(4, 0x13, 0x12, v2, speed);
        PlayAircraftSound(3, 0x13, 0x17, v3, 1.0f);
    } else {
        for (short i = 0; i < 12; i++)
            if (i != 1)
                CancelVehicleEngineSound(i);
        v4 = (float)(AudioLog10(rev) * 20.0 + 8.0);
    }
    bankSlot = 0x13;
    sfx = 3;
drone:
    PlayAircraftSound(1, bankSlot, sfx, v4, 1.0f);
}

// a jet-pack / hovercraft-like engine on bank +0xde (slot 0x28): the thrust (+0x5a4 / 0.22) drives front /
// back loops (slots 2 / 4) eased by the tilt and pedals, a rev loop (3) and the drone (1)
// 0x50af40
void CAEVehicleAudioEntity::ProcessPlayerSeaPlane(tVehicleAudioParams* params) {
    CCamMatrix cam;
    float pedal = 0.0f;
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short&)m_PlayerEngineBank, 0x28)
        || !gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13))
        return;
    float t = (float)(((CBoat*)params->Vehicle)->m_EngineSpeed / 0.2199999988079071);
    GetAccelAndBrake(params);
    cam.Func_5b1e10(&gCamMatrix_bfcdbc);
    CVector* cp = gCamMatrix ? (CVector*)(gCamMatrix + 0x30) : &gCamPos;
    CVector* vp = GetAircraftAudioPosition(((CEntity*)m_Entity));
    float dx = vp->x - cp->x, dy = vp->y - cp->y, dz = vp->z - cp->z;
    CVector d = { dx, dy, dz };
    d.Normalise();
    CMatrix* matrix = params->Vehicle->m_matrix;
    float rz = matrix->right.x * 0.0f + matrix->right.y * 0.0f + matrix->right.z;
    float g = 0.0f;
    if (rz < 0.0f)
        rz = (float)(rz * -1.0);
    float back = (float)((matrix->up.z * d.z + d.x * matrix->up.x + matrix->up.y * d.y + 1.0f) * 0.5);
    if (t > 1.0f)
        t = 1.0f;
    if (t >= 0.2000000029802322)
        g = (float)((t - 0.2000000029802322) / 0.800000011920929);
    if (t <= 0.2)
        t = 0.2f;
    float rev = 0.2 < g ? g : 0.2f;
    if (params->ThisAccel > 0)
        pedal = (float)(0.1000000014901161 + 0.0f);
    if (params->ThisBrake > 0)
        pedal = (float)(pedal - 0.05000000074505806);
    float v1 = (float)(AudioLog10((1.0f - back) * rev) * 20.0 + 8.0);
    float v2 = (float)(AudioLog10((float)((back * 0.5 + 0.5) * rev)) * 20.0 + 8.0);
    float v3 = (float)(AudioLog10(rev) * 20.0 + 8.0);
    float speed = EaseEngineFrequency(m_CurrentRotorFrequency, (float)(rz * 0.1000000014901161
                           + (matrix->up.z + matrix->up.x * 0.0f + matrix->up.y * 0.0f) * -1.0 * 0.15000000596046448 + 1.0 + pedal));
    float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
    float v4;
    if (dist >= 128.0f)
        v4 = (float)(AudioLog10(t) * 20.0 + 8.0);
    else if (48.0f <= dist) {
        double farVolume = AudioLog10((float)((dist - 48.0) / 80.0)) * 20.0;
        v4 = (float)(AudioLog10(t) * 20.0 + farVolume + 8.0);
    } else
        v4 = -100.0f;
    PlayAircraftSound(2, 0x28, 0, v1, speed);
    PlayAircraftSound(4, 0x28, 1, v2, speed);
    PlayAircraftSound(3, 0x13, 0x11, v3, 1.0f);
    PlayAircraftSound(1, 0x13, 0x10, v4, 1.0f);
}

bool DoExtraAirResistanceForPlayer(); // 0x7608f0
extern int g_93bfb4; // 0x93bfb4 (the gas pedal's dead zone)
extern float g_93c09c; // 0x93c09c
extern float g_93c0a0; // 0x93c0a0
extern float g_93c0a4; // 0x93c0a4
extern float g_93bff8; // 0x93bff8
extern short g_93bff4; // 0x93bff4 (the rev counter's top)

// the gear after a shift down (inlined at each one): the lower of max(gear, 1) and the current one
// (+0xaa), capped at the transmission's top gear - 1
static void UpdateAudioGearAfterDownshift(CAEVehicleAudioEntity* self, tVehicleAudioParams* params) {
    unsigned char gear = (unsigned char&)params->RealGear;
    unsigned g = gear < 2 ? 1 : gear;
    unsigned cur = (unsigned char&)self->m_AuGear;
    unsigned lo = g < cur ? g : cur;
    int top = params->Transmission->m_nNumberOfGears - 1;
    (unsigned char&)self->m_AuGear = (int)lo < top ? (unsigned char)(g < cur ? g : cur) : (unsigned char)top;
}

// the car engine (audioV): fills the per-frame params from the vehicle and its transmission, then runs
// the engine state machine (+0xa9: 0 off, 3 in gear, 4 gas, 5 revving, 6 idle) over engine sounds 1..5
// 0x5077b0
void CAEVehicleAudioEntity::ProcessPlayerVehicleEngine(tVehicleAudioParams* params) {
    CVehicle* veh = params->Vehicle;
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded((unsigned short&)m_DummyEngineBank, m_DummySlot))
        return;
    GetAccelAndBrake(params);
    CTransmission* trans = params->Transmission;
    float spd = (float)fabs(params->Speed);
    params->AbsSpeed = spd;
    float r = spd / trans->m_MaxVelocity;
    params->SpeedRatio = 1.0f < r || 0.0f <= r ? (1.0f < r ? 1.0f : r) : 0.0f;
    CVehicle* v = params->Vehicle;
    unsigned char gear = (char&)v->m_currentGear;
    (unsigned char&)params->RealGear = gear;
    (unsigned char&)params->IsHandbrakeOn = (v->m_vehicleFlagBytes[0] >> 5) & 1;
    const tTransmissionGear& currentGear = trans->m_aGears[gear];
    float t = (spd - currentGear.ChangeDownVelocity) / (currentGear.MaxVelocity - currentGear.ChangeDownVelocity);
    float inGear = 0.0f;
    if (1.0f < t || 0.0f <= t)
        inGear = t <= 1.0f ? (spd - currentGear.ChangeDownVelocity) / (currentGear.MaxVelocity - currentGear.ChangeDownVelocity) : 1.0f;
    params->RealRevsRatio = inGear;
    if (!(char&)params->RealGear)
        params->RealRevsRatio = 0.0f;
    params->WheelSpin = veh->m_fWheelSpinForAudio;
    (unsigned short&)params->NumGears = trans->m_nNumberOfGears;
    bool forward = -0.001f <= params->Speed;
    if (params->Speed == 0.0f)
        params->ZOverSpeed = 0.0f;
    else
        params->ZOverSpeed = v->m_vecMoveSpeed.z / params->Speed;
    if (params->BaseVehicleType == 0) {
        params->NumDriveWheelsOnGround = (char)((CAutomobile*)v)->m_NumDriveWheelsOnGround;
        params->NumDriveWheelsOnGroundLastFrame = (char)((CAutomobile*)v)->m_NumDriveWheelsOnGroundLastFrame;
        params->GasPedalAudioRevs = &(((CAutomobile*)v)->m_GasPedalAudioRevs);
        params->WheelState = (((CAutomobile*)v)->m_WheelStates);
        (int&)params->PrevSpeed = (int&)(((CAutomobile*)v)->m_PrevSpeed);
    } else {
        if (params->BaseVehicleType != 9)
            return;
        params->NumDriveWheelsOnGround = (char)((CBike*)v)->m_rearWheelContact;
        params->NumDriveWheelsOnGroundLastFrame = (char)((CBike*)v)->m_previousRearWheelContact;
        params->GasPedalAudioRevs = &(((CBike*)v)->m_GasPedalAudioRevs);
        params->WheelState = (((CBike*)v)->m_wheelState);
        (int&)params->PrevSpeed = (int&)(((CBike*)v)->m_PrevSpeed);
    }
    if (m_IsSingleGear) {
        if ((char&)params->RealGear)
            gear = 1;
        (unsigned char&)params->RealGear = gear;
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
            if (params->ThisAccel < 1)
                goto silent;
            if (!IsAccInhibited(params) && !IsAccInhibitedForLowSpeed(params)) {
                if (IsAccInhibitedForLowSpeed(params)) // sic: asked twice
                    goto idle;
                if (params->ThisAccel <= (short)g_93bfb4)
                    goto silent;
                if (params->NumGears <= (short)(unsigned char&)params->RealGear || g_93c0a0 + params->PrevSpeed <= params->Speed
                    || params->ZOverSpeed <= g_93c0a4) {
                    CancelVehicleEngineSound(5);
                    goto down;
                }
                params->Vehicle->m_vehicleFlagBytes[3] |= 0x20;
                goto rev;
            }
            if (params->ThisAccel > (short)g_93bfb4) {
                CancelVehicleEngineSound(5);
                goto gas;
            }
        } else if (params->ThisAccel > (short)g_93bfb4) {
            CancelVehicleEngineSound(5);
            goto gas;
        }
        goto idle;
    default:
        return;
    case VEHICLE_ENGINE_PLAYER_ACCELERATING:
        if (!(v->m_vehicleFlagBytes[0] & 0x10))
            goto off;
        stop = 4;
        if (forward) {
            if (params->ThisAccel > 0) {
                if (IsAccInhibited(params)) {
                    CancelVehicleEngineSound(4);
                    if (params->ThisAccel > (short)g_93bfb4)
                        goto gas;
                    goto stopped;
                }
                if (IsAccInhibitedForLowSpeed(params) || IsAccInhibitedForLowSpeed(params))
                    break;
                if (params->ThisAccel > (short)g_93bfb4) {
                    if ((short)(unsigned char&)params->RealGear < params->NumGears && params->Speed < g_93c0a0 + params->PrevSpeed
                        && (g_93c0a4 < params->ZOverSpeed || DoExtraAirResistanceForPlayer()) && gTimeMs <= m_TimeBeforeAllowCruise) {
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
                    if ((unsigned char&)m_AuGear + 2 <= params->NumGears
                        || ((int)(unsigned char&)params->RealGear < params->NumGears && !DoExtraAirResistanceForPlayer())) {
                        unsigned n = (unsigned char&)m_AuGear + 1;
                        (unsigned char&)m_AuGear = 4 < n ? 5 : n;
                        params->Vehicle->m_vehicleFlagBytes[3] |= 0x20;
                        vol = GetVolForPlayerEngineSound(params, 4);
                        speed = GetFreqForPlayerEngineSound(params, 4);
inGear:
                        UpdateVehicleEngineSound(4, speed, vol);
                        m_State = VEHICLE_ENGINE_PLAYER_ACCELERATING;
                        return;
                    }
                    unsigned n = (unsigned char&)m_AuGear + 1;
                    (unsigned char&)m_AuGear = 4 < n ? 5 : n;
                    if (!m_IsSingleGear)
                        params->Vehicle->m_vehicleFlagBytes[3] |= 0x20;
                    stop = 4;
                    goto stopRev;
                }
            }
        } else if (params->ThisAccel > (short)g_93bfb4) {
            CancelVehicleEngineSound(4);
            goto gas;
        }
        break;
    case VEHICLE_ENGINE_PLAYER_WHEEL_SPIN:
        if (!(v->m_vehicleFlagBytes[0] & 0x10))
            goto off;
        stop = 1;
        if (forward) {
            if (params->ThisAccel > 0) {
                if (IsAccInhibited(params) || IsAccInhibitedForLowSpeed(params))
                    goto stillGas;
                if (IsAccInhibitedForLowSpeed(params))
                    break;
                if (params->ThisAccel <= (short)g_93bfb4)
                    break;
                if (params->NumGears <= (short)(unsigned char&)params->RealGear || g_93c0a0 + params->PrevSpeed <= params->Speed
                    || params->ZOverSpeed <= g_93c0a4) {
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
            if (params->ThisAccel > (short)g_93bfb4) {
                vol = GetVolForPlayerEngineSound(params, 1);
                UpdateVehicleEngineSound(1, GetFreqForPlayerEngineSound(params, 1), vol);
                m_State = VEHICLE_ENGINE_PLAYER_WHEEL_SPIN;
                return;
            }
        }
        break;
    case VEHICLE_ENGINE_PLAYER_CRUISE:
        if (!(v->m_vehicleFlagBytes[0] & 0x10))
            goto off;
        if (forward) {
            if (params->ThisAccel > 0) {
                if (IsAccInhibited(params) || IsAccInhibitedForLowSpeed(params)) {
                    m_CrzCount = 0.0f;
                    CancelVehicleEngineSound(3);
                    if (params->ThisAccel > (short)g_93bfb4)
                        goto gas;
                    goto stopped;
                }
                if (!IsAccInhibitedForLowSpeed(params)) {
                    if (params->ThisAccel > (short)g_93bfb4) {
                        if (g_93c09c + params->PrevSpeed < params->Speed && (short)(unsigned char&)params->RealGear < params->NumGears
                            && gTimeMs <= m_TimeBeforeAllowAccelerate && !DoExtraAirResistanceForPlayer()) {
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
                        if (params->Speed <= params->PrevSpeed - g_93bff8) {
                            lim = (float)(m_CrzCount - 0.25);
                            rc = 0.0f;
                            if (!(lim <= 0.0f))
                                rc = lim;
                        } else {
                            lim = (float)(m_CrzCount + 1.0);
                            rc = (float)g_93bff4;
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
        if (params->ThisAccel > (short)g_93bfb4)
            goto gas;
        goto stopped;
    case VEHICLE_ENGINE_PLAYER_IDLE:
        if (!(v->m_vehicleFlagBytes[0] & 0x10))
            goto off;
        if (forward) {
            if (params->ThisAccel < 1)
                goto idling;
            if (!IsAccInhibited(params) && !IsAccInhibitedForLowSpeed(params)) {
                if (IsAccInhibitedForLowSpeed(params) || params->ThisAccel <= (short)g_93bfb4)
                    goto idling;
                if (params->NumGears <= (short)(unsigned char&)params->RealGear || g_93c0a0 + params->PrevSpeed <= params->Speed
                    || params->ZOverSpeed <= g_93c0a4) {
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
        if (params->ThisAccel <= (short)g_93bfb4) {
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
    return;
off:
    for (short i = 0; i < 12; i++)
        CancelVehicleEngineSound(i);
    m_State = VEHICLE_ENGINE_OFF;
}


// units.txt row 0x507360-0x50754c: CAEVehicleAudioEntity (RTTI), its sound update callback (vtable slot 0).
// Fields by offset (include/AEAudioEntity.h).
#include "AEAudioEntity.h"
#include "AEVehicleAudioState.h"
#include "AESound.h"
extern char* gFrontendVolumes;   // 0xc5d0fc (+0x5d: a volume offset byte)
extern float gUnderWaterness;   // 0xd0d07c
static inline CVector* GetSoundEntityPosition(CEntity* v) {
    return v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement;
}

// a sound of this vehicle was updated (playPos -1: it ended): event 0x5d gets its volume from 0x501be0,
// 0x63 follows the vehicle (stopped past the 0xd0d07c fade); the others are forgotten when done, else
// follow the vehicle (or the 0x505350 point for types 4-6); type 0 / 1 track the engine sound's position
// 0x507360
void CAEVehicleAudioEntity::UpdateParameters(int sound, int playPos) {
    CAESound* s = (CAESound*)sound;
    short pos = (short)playPos;
    if (!s)
        return;
    int ev = s->m_Event;
    if (ev == 0x5d) {
        CPhysical* component = (CPhysical*)s->m_PhysicalEntity;
        if (component) {
            float base = (float)(int)gFrontendVolumes[0x5d];
            s->m_Volume = GetFlyingMetalVolume(component) + base;
        }
        return;
    }
    if (ev == 0x63) {
        if (pos == -1)
            return;
        CVector* vp = GetSoundEntityPosition((CEntity*)m_Entity);
        s->SetPosition(*vp);
        if (0.5f <= gUnderWaterness)
            s->StopSound();
    }
    if (pos == -1) {
        static CAESound* CAEVehicleAudioEntity::* const slots[7] = {
            &CAEVehicleAudioEntity::m_SurfaceSound, &CAEVehicleAudioEntity::m_RoadNoiseSound,
            &CAEVehicleAudioEntity::m_FlatTireSound, &CAEVehicleAudioEntity::m_ReverseGearSound,
            &CAEVehicleAudioEntity::m_HornSound, &CAEVehicleAudioEntity::m_SirenSound,
            &CAEVehicleAudioEntity::m_FastSirenSound
        };
        int k;
        for (k = 0; k < 7; k++)
            if ((this->*slots[k]) == s) {
                (this->*slots[k]) = 0;
                break;
            }
        if (k == 7)
            for (short i = 0; i < 12; i++)
                if (m_EngineSounds[i].Sound == s) {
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
            p = GetSoundEntityPosition((CEntity*)m_Entity);
        s->SetPosition(*p);
    }
    char t = m_AuSettings.VehicleAudioType;
    if ((t == 0 || t == 1) && s == m_EngineSounds[4].Sound) {
        m_ACPlayPositionLastFrame = m_ACPlayPositionThisFrame;
        m_ACPlayPositionThisFrame = pos;
    }
}
