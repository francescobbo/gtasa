// Vehicle audio entity and its emitted inline helpers.
// Unit row 0x4ff2d9-0x507360 (no RTTI; among audio classes): CUserTracks (AEUserTracks.h), a thread starter, small helpers of unknown classes.
#include <windows.h>
#include "AESoundManager.h"
#include "AudioEngine.h"
#include "SurfaceInfos.h"
#include "Pad.h"
#include <shlobj.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <new>
#include <stdlib.h>
#include "AEUserTracks.h"
#include "AEDataStream.h"
#include "AEQTDecoder.h"
#include "AEVorbisDecoder.h"
#include "AEWaveDecoder.h"
#include "AEWMADecoder.h"
#include "AEAudioEntity.h"
#include "AESound.h"
#include "Vehicle.h"
#include "UserTrackVector.h"


// 0x5005e0
int CVehicle::HasActiveAlarm() {
    CVehicle* vehicle = (CVehicle*)this;
    unsigned short id = *(unsigned short*)((char*)vehicle + 0x45c);
    if (id != 0 && id != 0xffff && (vehicle->m_typeStatus & 0xf8) != 0x28)
        return 1;
    return 0;
}
extern int g_c339e0; // 0xc339e0
extern int g_c0fd74; // 0xc0fd74
extern char g_c339e4; // 0xc339e4
extern int g_bfaf60; // 0xbfaf60
extern char g_bfaf58; // 0xbfaf58

DWORD WINAPI ThreadProc_5002f0(LPVOID param); // 0x5002f0, gets the object as its parameter


#include "AudioVectorArray.h"
typedef char CAudioVectorArray_first_element_size_check[sizeof(CAudioVectorArray) == 0xc ? 1 : -1];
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
struct CVehBankSlot_500 { short bank; short users; };
extern CVehBankSlot_500 gVehBankSlots[10]; // 0xbfaf64
extern short gVehBankNext_bfaf5c;                 // 0xbfaf5c (round-robin start)
extern CAESoundManager gSoundManager_500;     // 0xbf2278
// a vehicle bank slot holding bank (one more user if it already does; else a free one, loaded), -1 when none
// 0x500610
short CAEVehicleAudioEntity::RequestBankSlot(short bank) {
    int freeSlot = -1;
    for (short i = 0; i < 10; i++) {
        if (gVehBankSlots[i].bank == bank) {
            gVehBankSlots[i].users++;
            return i + 7;
        }
        if (gVehBankSlots[i].users <= 0)
            freeSlot = (unsigned short)i;
    }
    if ((short)freeSlot == -1)
        return -1;
    for (short k = 0; k < 10; k++) {
        unsigned short j = (k + gVehBankNext_bfaf5c) % 10;
        short js = (short)j;
        if (gVehBankSlots[js].users <= 0) {
            gVehBankSlots[js].users++;
            gVehBankNext_bfaf5c = (short)((js + 1) % 10);
            freeSlot = j;
            break;
        }
    }
    gSoundManager_500.CancelSoundsInBankSlot((short)(freeSlot + 7), 1);
    gAudioHardware_bd6f60.LoadSoundBank(bank, freeSlot + 7);
    short s = (short)freeSlot;
    gVehBankSlots[s].bank = bank;
    gVehBankSlots[s].users = 1;
    return s + 7;
}

// 0x500700
void ReleaseVehicleBankSlot(int slot) {
    unsigned short index = (unsigned short)(slot - 7);
    if (index > 9)
        return;
    short users = gVehBankSlots[(short)index].users;
    if (users > 0)
        gVehBankSlots[(short)index].users = users - 1;
    else
        gVehBankSlots[(short)index].users = 0;
}

// 0x500740
bool VehicleBankSlotHasBank(int slot, short bank) {
    unsigned short index = (unsigned short)(slot - 7);
    if (index <= 9)
        return gVehBankSlots[(short)index].bank == bank ? true : false;
    return false;
}

// 0x5008c0
int StaticGetPlayerVehicleAudioSettingsForRadio() { return g_bfaf60; }

// 0x5008d0
void DisableHelicoptors() { g_bfaf58 = 1; }

// 0x5008e0
void EnableHelicoptors() { g_bfaf58 = 0; }

// 0x5008f0
int CAEVehicleAudioEntity::GetVehicleSoundCategory() {
    if (*((char*)this + 0xa4) && m_Entity) {
        switch (*((signed char*)this + 0x9c)) {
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
bool CAEVehicleAudioEntity::IsAccInhibitedBackwards(char* params) {
    if (!(*(float*)(params + 0x40) > 5.0f) && *(char*)(params + 0x46)) {
        return false;
    }
    return true;
}

extern float g_93c03c; // 0x93c03c (0.1f)
// 0x5009e0
bool CAEVehicleAudioEntity::GetFreqForPlayerEngineSound(const char* params) {
    if (!*((char*)this + 0xb0) && *(const float*)(params + 0x1c) < g_93c03c)
        return true;
    return false;
}

// 0x500a20
void CAEVehicleAudioEntity::InhibitAccForTime(int a0) { *(int*)((char*)this + 0xd0) = g_c0fd74 + a0; }

// 0x500a50
void CAEVehicleAudioEntity::InhibitCrzForTime(int a0) { *(int*)((char*)this + 0xd4) = g_c0fd74 + a0; }

// 0x5015c0
void CAEVehicleAudioEntity::DisableHelicoptor() { *(char*)((char*)this + 0xbd) = 1; }

// 0x5015d0
void CAEVehicleAudioEntity::EnableHelicoptor() { *(char*)((char*)this + 0xbd) = 0; }

extern char gVehAudioSettings_8ab410[]; // 0x8ab410 (0x24 bytes per vehicle model, from model 400)
// 0x5015e0
void* CAEVehicleAudioEntity::CopyModelAudioSettings(void* out, short model) {
    return memcpy(out, gVehAudioSettings_8ab410 + (model - 400) * 0x24, 0x24);
}

extern float gVehSpeedUp_93bf84; // 0x93bf84
extern float gVehSpeedDown_93bf88; // 0x93bf88
// the vehicle's (+0x49c) absolute speed into its smoothed copy (+0x964 for type 0, +0x808 for type 9),
// rising by at most 0x93bf84 and falling by 0x93bf88 per call
// 0x501890
void __stdcall UpdateGasPedalAudio(char* vehicle, int type) { // original: thiscall (this unused), ret 8
    float v = fabsf(*(float*)(vehicle + 0x49c));
    float* p;
    if (type != 0) {
        if (type != 9)
            return;
        p = (float*)(vehicle + 0x808);
    } else {
        p = (float*)(vehicle + 0x964);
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
void CAEVehicleAudioEntity::GetSirenState(char* siren, char* fastSiren, char* params) {
    if (*((char*)this + 0xa8)) { *siren = 0; return; }
    if (*((char*)this + 0xc8)) {
        char* vehicle = *(char**)(params + 0x10);
        if ((vehicle[0x42d] & 128)) {
            *siren = 1;
            vehicle = *(char**)(params + 0x10); // Matching: reload after the potentially aliasing output store.
            if ((vehicle[0x36] & 248) != 32) {
                if (*(int*)(vehicle + 0x514) && *(short*)(vehicle + 0x22) != 423) {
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
    CAESound*& sound = *(CAESound**)((char*)this + 0xe8 + slot * 8);
    if (sound) {
        sound->SetFlags(4, 0);
        sound->StopSound();
        sound = 0;
    }
}

// 0x501df0
void __stdcall Func_501df0(int) {}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// 0x501e80
CAEVehicleAudioEntity::CAEVehicleAudioEntity() {
    *((char*)this + 0xa4) = 0;
    m_Entity = 0;
}

#ifndef VA
#define VA(t, o) (*(t*)((char*)this + (o)))
#endif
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
float Func_4e44b0_501(float a);    // 0x4e44b0
int Func_4e4240_501(int a, int b); // 0x4e4240
#define S1_(o) (*(float*)((char*)&s + (o)))
#define POS_ CVector* p = ((CEntity*)m_Entity)->m_matrix ? &((CEntity*)m_Entity)->m_matrix->pos : (CVector*)&((CEntity*)m_Entity)->m_placement
#define INIT_(bank, sfx, vol) do { POS_; s.Initialise(bank, sfx, this, *p, vol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0); } while (0)

// one-shot sounds of the vehicle by event id (0x4e-0x7a; a: the strength for 0x63)
// 0x501ec0
void CAEVehicleAudioEntity::Func_501ec0(int ev, float a) {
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
        switch (VA(char, 0x98)) {
        case 0: sfx = first ? 0x27 : 0x20; break;
        case 1: sfx = first ? 0x29 : 0x22; break;
        default: sfx = first ? 0x28 : 0x21; break;
        case 3: sfx = first ? 0x2b : 0x24; break;
        case 4: sfx = first ? 0x2a : 0x23; break;
        }
        INIT_(0x13, sfx, (float)fe[first ? 0x4e : 0x54]);
        S1_(0x20) = 0.02f;
        AESoundManager.RequestNewSound(&s);
        break;
    }
    case 0x5a: INIT_(3, 0, (float)fe[0x5a]); AESoundManager.RequestNewSound(&s); break;
    case 0x5b: INIT_(2, 0x44, (float)fe[0x5b]); AESoundManager.RequestNewSound(&s); break;
    case 0x5c: INIT_(2, 0x35, (float)fe[0x5c]); AESoundManager.RequestNewSound(&s); break;
    case 0x63: {
        float base = (float)fe[0x63];
        if (gTimeMs_501 < VA(unsigned, 0xcc) + g_93c0e8 || !(g_93c0e0 <= a))
            break;
        float f = a / g_93c0e4, c = f < 1.0f ? f : 1.0f;
        if (c < 0.0)
            break;
        if (!(1.0f <= f) && !(9.999999747378752e-06f < c))
            break;
        if (!(gUnderWaterness < 0.5f))
            break;
        INIT_(2, 0x42, (float)(Func_4e44b0_501(c) * 20.0 + base + g_bfaf8c));
        AESoundManager.RequestNewSound(&s);
        VA(unsigned, 0xcc) = gTimeMs_501;
        break;
    }
    case 0x64:
        v = (float)fe[100];
        if (VA(short, 0xe0) == -1 || !gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xdc), VA(short, 0xe0)))
            break;
        sfx = (short)Func_4e4240_501(3, 5);
        INIT_(VA(short, 0xe0), sfx, v);
        S1_(0x1c) = 1.0f;
        S1_(0x20) = 0.1f;
        S1_(0x18) = 2.0f;
        AESoundManager.RequestNewSound(&s);
        break;
    case 0x66:
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x8f, 5))
            break;
        v = (float)fe[0x66];
        if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0x66, this))
            break;
        INIT_(5, 0x53, v);
        S1_(0x1c) = 0.89f;
        S1_(0x20) = 0.03f;
        S1_(0x18) = 2.0f;
        s.m_Flags = 0x80;
        s.RegisterWithPhysicalEntity(m_Entity);
        s.m_Event = 0x66;
        AESoundManager.RequestNewSound(&s);
        break;
    case 0x67:
        INIT_(0x13, 0x25, (float)fe[0x67]);
        S1_(0x20) = 0.05f;
        S1_(0x18) = 2.0f;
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
        INIT_(0x13, sfx, v);
        S1_(0x20) = 0.05f;
        S1_(0x18) = 2.0f;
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
        INIT_(5, 0x46, v);
        S1_(0x1c) = ev == 0x71 ? 0.56f : 0.5f;
        S1_(0x20) = 0.05f;
        S1_(0x18) = 2.0f;
        s.m_Flags = 0x80;
        s.RegisterWithPhysicalEntity(m_Entity);
        s.m_Event = ev;
        AESoundManager.RequestNewSound(&s);
        break;
    case 0x73:
        v = (float)fe[0x73];
        if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0x73, this) || !gAudioHardware_bd6f60.IsSoundBankLoaded(0x45, 0x28))
            break;
        INIT_(0x28, 4, v);
        S1_(0x20) = 0.05f;
        S1_(0x18) = 2.0f;
        s.m_Flags = 0x80;
        s.RegisterWithPhysicalEntity(m_Entity);
        s.m_Event = 0x73;
        AESoundManager.RequestNewSound(&s);
        break;
    case 0x77: case 0x78: case 0x79: case 0x7a: {
        v = (float)fe[ev];
        if (VA(char, 0x80) == 1)
            v = (float)(v - 3.0);
        else if (VA(char, 0x80) == 2)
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
            INIT_(2, 0x1d, v);
        } else if (ev == 0x78)
            INIT_(2, (short)Func_4e4240_501(0x2f, 0x31), v);
        else
            INIT_(2, ev == 0x79 ? 0x21 : 0x1f, (float)(v - 2.0));
        S1_(0x1c) = speed;
        S1_(0x20) = 0.06f;
        S1_(0x18) = 1.5f;
        s.m_Flags = 0x20;
        s.m_PlayTime = tail;
        s.m_Event = ev == 0x78 ? 0x79 : ev; // sic: 0x78 tags its sound 0x79
        AESoundManager.RequestNewSound(&s);
        if (ev == 0x79 || ev == 0x7a) {
            INIT_(2, (short)Func_4e4240_501(0x14, 0x1c), v);
            S1_(0x1c) = 1.0f;
            S1_(0x20) = 0.06f;
            S1_(0x18) = 1.5f;
            s.m_Flags = 0x20;
            s.m_PlayTime = ev == 0x79 ? 0x37 : 0x19;
            s.m_Event = ev;
            AESoundManager.RequestNewSound(&s);
        }
        break;
    }
    }
}
#undef S1_
#undef POS_
#undef INIT_

extern char* g_c5d0fc_503;              // 0xc5d0fc (+0x4d: the engine volume offset byte)
extern float gVehVolDrop;        // 0x93c0bc
#define VA(t, o) (*(t*)((char*)this + (o)))
// 0x503200
void CAEVehicleAudioEntity::Initialise(CVehicle* vehicle) {
    VA(int, 0xac) = 0;
    VA(short, 0xe0) = -1;
    VA(short, 0xb2) = 0;
    VA(short, 0x7c) = 0;
    VA(short, 0xb4) = 0;
    VA(short, 0x148) = -1;
    VA(short, 0x14a) = -1;
    VA(int, 0x144) = 0;
    m_Entity = vehicle;
    VA(int, 0xa5) = 0;
    VA(short, 0xa9) = 0;
    VA(int, 0xb8) = 0;
    VA(int, 0xcc) = 0;
    VA(int, 0xd0) = 0;
    VA(int, 0xd4) = 0;
    VA(char, 0x244) = 0;
    VA(short, 0xbc) = 0;
    VA(short, 0x154) = 0;
    VA(short, 0x14e) = 0;
    VA(short, 0x14c) = 0;
    for (short i = 0; i < 12; i++) {
        VA(short, 0xe4 + i * 8) = i;
        VA(int, 0xe8 + i * 8) = 0;
    }
    VA(float, 0xc4) = -100.0f;
    VA(short, 0x156) = -1;
    VA(float, 0x230) = -100.0f;
    VA(short, 0x15c) = -1;
    VA(float, 0x234) = -1.0f;
    VA(float, 0x22c) = -1.0f;
    VA(short, 0x164) = -1;
    VA(float, 0x248) = -1.0f;
    VA(short, 0x16c) = -1;
    VA(int, 0x238) = 0;
    VA(int, 0x158) = 0;
    VA(int, 0x160) = 0;
    VA(float, 0x23c) = 1.0f;
    VA(int, 0x168) = 0;
    VA(int, 0x170) = 0;
    VA(int, 0x178) = 0;
    VA(int, 0x17c) = 0;
    VA(int, 0x240) = 0;
    VA(int, 0x180) = 0;
    int model = *(short*)((char*)vehicle + 0x22);
    memcpy((char*)this + 0x80, gVehAudioSettings_8ab410 + (model - 400) * 0x24, 0x24);
    VA(char, 0xc8) = ((CVehicle*)vehicle)->UsesSiren();
    if (VA(char, 0x9b) == 2)
        VA(char, 0x9a) = 0xd;
    VA(float, 0xd8) = (float)(int)g_c5d0fc_503[0x4d];
    switch (model) {
    case 0x1c0: case 0x1c9: case 0x1ce: case 0x1e5: case 0x212:
    case 0x21b: case 0x23b: case 0x23c: case 0x23e: case 0x247:
        VA(char, 0xb0) = 1;
        break;
    default:
        VA(char, 0xb0) = 0;
    }
    short bank;
    switch (VA(char, 0x80)) {
    case 0:
        VA(float, 0xd8) = VA(float, 0xd8) - gVehVolDrop;
    case 3:
        bank = VA(short, 0x84);
        VA(short, 0xdc) = bank;
        VA(short, 0xde) = VA(short, 0x82);
        if (!VA(char, 0xa4) && bank != -1 && bank != 0x81)
            VA(short, 0xe0) = RequestBankSlot(bank);
        break;
    case 1:
        VA(short, 0xde) = VA(short, 0x82);
        VA(float, 0xd8) = VA(float, 0xd8) - gVehVolDrop;
        goto common;
    case 2:
        VA(short, 0xde) = VA(short, 0x82);
        goto common;
    case 9:
        VA(short, 0xde) = VA(short, 0x82);
        VA(float, 0xd8) = VA(float, 0xd8) - gVehVolDrop;
    common:
        bank = VA(short, 0x84);
        VA(short, 0xdc) = bank;
        if (!VA(char, 0xa4) && bank != -1)
            VA(short, 0xe0) = RequestBankSlot(bank);
        break;
    case 4:
    case 6:
        VA(short, 0xdc) = VA(short, 0x84);
        VA(short, 0xde) = VA(short, 0x82);
        VA(char, 0xa4) = 1;
        return;
    case 5:
        bank = VA(short, 0x84);
        VA(short, 0xdc) = bank;
        VA(short, 0xde) = VA(short, 0x82);
        if (bank != -1 && !VA(char, 0xa4))
            VA(short, 0xe0) = RequestBankSlot(bank);
        break;
    case 8:
        bank = VA(short, 0x84);
        VA(short, 0xdc) = bank;
        VA(short, 0xde) = VA(short, 0x82);
        if (!VA(char, 0xa4) && bank != -1 && bank != 0x81)
            VA(short, 0xe0) = RequestBankSlot(bank);
        break;
    default:
        return;
    }
    VA(char, 0xa4) = 1;
}

// ---- the per-frame vehicle sounds (audioV); params: see CAEVehicleAudioEntity in AEAudioEntity.h
#define VP(t, o) (*(t*)(params + (o)))
#ifndef VA
#define VA(t, o) (*(t*)((char*)this + (o)))
#endif
extern CSurfaceInfos gSurfaceInfos; // 0xc0c750
struct CVehDamage_504 { int Func_6f54b0(int wheel); }; // 0x6f54b0 (a wheel's state, 1 burst?)
float AudioLog10(float a);                 // 0x4e44b0 (linear to dB)
int Func_4e4240_504(int a, int b);          // 0x4e4240 (random in [a, b])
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
static inline CVector* VehPos_504(CEntity* v) {
    return v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement;
}
#define VEH ((CEntity*)m_Entity)
#define SND (*(CAESound*)((char*)this + 8))

// the engine twin loop (bank 0x13, sfx and sfx + 1) restarted when sfx changes, else updated
// 0x504060
void CAEVehicleAudioEntity::Terminate_504060(short sfx, float speed, float vol) {
    CAESound unused;
    vol = VA(float, 0xd8) + vol;
    if (VA(short, 0x156) == sfx) {
        if (VA(short, 0x156) != -1) {
            CVector* p = VehPos_504(VEH);
            m_twinLoop.UpdateTwinLoopSound(*p, vol, speed);
        }
    } else {
        if (m_twinLoop.m_IsInUse)
            m_twinLoop.StopSoundAndForget();
        VA(short, 0x156) = sfx;
        if (sfx != -1) {
            m_twinLoop.Initialise(0x13, sfx, sfx + 1, this, 200, 1000, -1, -1);
            CVector* p = VehPos_504(VEH);
            m_twinLoop.PlayTwinLoopSound(*p, vol, speed, g_93c068, 1.0f, 0);
        }
    }
}

// a looped bank 0x13 sound kept in slot/sound (+0x15c/+0x160, +0x164/+0x168): restarted on a new sfx
__forceinline void LoopSound_504(CAEVehicleAudioEntity* self, int slotOff, int soundOff, short sfx, float speed,
                                 float vol, const float& a18) {
    char* me = (char*)self;
    CAESound s;
    vol = *(float*)(me + 0xd8) + vol;
    CAESound*& cur = *(CAESound**)(me + soundOff);
    if (*(short*)(me + slotOff) == sfx) {
        if (-1 != *(short*)(me + slotOff) && cur) {
            *(float*)((char*)cur + 0x1c) = speed;
            *(float*)((char*)cur + 0x14) = vol;
        }
    } else {
        if (cur) {
            cur->SetFlags(4, 0);
            cur->StopSound();
            cur = 0;
        }
        *(short*)(me + slotOff) = sfx;
        if (sfx != -1) {
            CVector* p = VehPos_504((CEntity*)self->m_Entity);
            s.Initialise(0x13, sfx, self, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            *(float*)((char*)&s + 0x1c) = speed;
            *(float*)((char*)&s + 0x18) = a18;
            s.m_Flags = 4;
            *(float*)((char*)&s + 0x14) = vol;
            cur = AESoundManager.RequestNewSound(&s);
        }
    }
}
// 0x5041b0
void CAEVehicleAudioEntity::PlayRoadNoiseSound(short sfx, float speed, float vol) { LoopSound_504(this, 0x15c, 0x160, sfx, speed, vol, g_93c080); }
// 0x504310
void CAEVehicleAudioEntity::PlayFlatTyreSound(short sfx, float speed, float vol) { LoopSound_504(this, 0x164, 0x168, sfx, speed, vol, g_93c08c); }

// skid / wheel spin on wet or soft ground: sfx 0x15 / 0x16 by the surface under the vehicle (+0xba)
// 0x504770
void CAEVehicleAudioEntity::ProcessVehicleRoadNoise(char* params) {
    float vol = -100.0f, speed = 1.0f;
    short sfx = -1;
    char* v = VP(char*, 0x10);
    char on;
    if (VP(int, 4) == 0)
        on = v[0x960];
    else if (VP(int, 4) == 9)
        on = v[0x804];
    else
        on = 4;
    short model = *(short*)(v + 0x22);
    bool always = model == 0x1b3 || model == 0x1c2 || model == 0x248 || model == 0x24f;
    if ((always || VP(int, 0x14)) && on) {
        float f = fabsf(VP(float, 0x1c));
        if (0.0f < f) {
            f = f + f;
            if (1.0f < f)
                f = 1.0f;
            float r = sqrtf(f) / g_93c07c;
            if (r < 1.0f)
                r = 1.0f;
            speed = (float)(r * 0.5 + 0.75);
            unsigned char surf = (unsigned char)v[0xba];
            float base;
            if (gSurfaceInfos.IsAudioGrass(surf) || gSurfaceInfos.IsAudioLongGrass((unsigned char)VP(char*, 0x10)[0xba])) {
                speed = g_93c070 * speed;
                base = g_bfaf98 + g_93c06c;
                sfx = 0x15;
            } else if (gSurfaceInfos.IsAudioGravel((unsigned char)VP(char*, 0x10)[0xba])
                       || gSurfaceInfos.IsAudioSand((unsigned char)VP(char*, 0x10)[0xba])
                       || gSurfaceInfos.Func_577270((unsigned char)VP(char*, 0x10)[0xba])) {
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
void CAEVehicleAudioEntity::ProcessVehicleFlatTyre(char* params) {
    float vol = -100.0f;
    bool hit = false;
    switch (VA(char, 0x80)) {
    case 0:
        for (unsigned char w = 0; w < 4; w++)
            if (((CVehDamage_504*)(VP(char*, 0x10) + 0x5a0))->Func_6f54b0(w) == 1 && !(*(float*)(VP(char*, 0x10) + 0x7f4 + w * 4) <= 0.0f)) {
                hit = true;
                break;
            }
        break;
    case 1:
    case 2:
        for (unsigned char w = 0; w < 2; w++)
            if (VP(char*, 0x10)[w + 0x65c] == 1 && 0.0f < *(float*)(VP(char*, 0x10) + 0x730 + w * 4)) {
                hit = true;
                break;
            }
        break;
    case 3: case 4: case 5: case 6: case 7: case 8:
        break;
    case 9:
        if (*(short*)(VP(char*, 0x10) + 0x22) == 0x1c9)
            for (unsigned char w = 0; w < 4; w++)
                if (((CVehDamage_504*)(VP(char*, 0x10) + 0x5a0))->Func_6f54b0(w) == 1 && *(float*)(VP(char*, 0x10) + 0x7f4 + w * 4) > 0.0f) {
                    hit = true;
                    break;
                }
        break;
    }
    if (!hit) {
        PlayFlatTyreSound(-1, 1.0f, -100.0f);
        return;
    }
    float f = (float)(fabsf(VP(float, 0x1c)) / (*(float*)(VP(char*, 0x14) + 0x58) * 0.30000001192092896));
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
void CAEVehicleAudioEntity::ProcessVehicleSkidding(char* params) {
    float speedOut = 1.0f;
    bool notTank = true;
    short sfx = -1;
    float base = 0.0f;
    float sum;
    float skidType;
    char on;
    int* states;
    char* skids;
    unsigned char n;
    char* v = VP(char*, 0x10);
    int stateRear;
    if (VP(int, 4) != 0) {
        if (VP(int, 4) != 9)
            return;
        skidType = *(float*)(v + 0x808);
        on = v[0x804];
        stateRear = *(int*)(v + 0x810);
        states = (int*)(v + 0x80c);
        n = 2;
        skids = v + 0x730;
        if (stateRear == 2)
            notTank = false;
    } else {
        skidType = *(float*)(v + 0x964);
        on = v[0x960];
        states = (int*)(v + 0x968);
        skids = v + 0x7f4;
        n = 4;
        if (*(int*)(v + 0x96c) == 2)
            notTank = false;
        else {
            stateRear = *(int*)(v + 0x974);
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
            if (st && 0.0f < *(float*)(skids + i * 4) && (!notTank || (i != 0 && i != 2) || st != 2)) {
                char* tr = VP(char*, 0x14);
                char drive = tr[0x48];
                float one = 0.0f;
                if (drive == '4')
                    one = GetVehicleNonDriveWheelSkidValue((CVehicle*)VP(char*, 0x10), st, skidType, tr, VP(float, 0x1c));
                else if (drive == 'F')
                    one = (i == 0 || i == 2) ? GetVehicleNonDriveWheelSkidValue((CVehicle*)VP(char*, 0x10), st, skidType, tr, VP(float, 0x1c))
                                             : GetVehicleDriveWheelSkidValue((CVehicle*)VP(char*, 0x10), st, tr, VP(float, 0x1c));
                else if (drive == 'R')
                    one = (i == 1 || i == 3) ? GetVehicleNonDriveWheelSkidValue((CVehicle*)VP(char*, 0x10), st, skidType, tr, VP(float, 0x1c))
                                             : GetVehicleDriveWheelSkidValue((CVehicle*)VP(char*, 0x10), st, tr, VP(float, 0x1c));
                sum += one;
            }
        }
        if (0.0f < sum) {
            if (VA(char, 0x80) == 2) {
                sfx = 0;
                speedOut = g_93c05c * sum + g_93c058;
                base = g_93c064;
            } else {
                unsigned char surf = (unsigned char)VP(char*, 0x10)[0xba];
                if (gSurfaceInfos.IsAudioGrass(surf) || gSurfaceInfos.IsAudioLongGrass((unsigned char)VP(char*, 0x10)[0xba])) {
                    sfx = 6;
                    speedOut = g_93c048 + sum * g_93c04c;
                    base = -12.0f;
                } else if (gSurfaceInfos.IsAudioGravel((unsigned char)VP(char*, 0x10)[0xba])
                           || gSurfaceInfos.IsAudioSand((unsigned char)VP(char*, 0x10)[0xba])
                           || gSurfaceInfos.Func_577270((unsigned char)VP(char*, 0x10)[0xba])) {
                    sfx = 8;
                    speedOut = g_93c040 + sum * g_93c044;
                    base = -9.0f;
                } else {
                    sfx = 0x18;
                    speedOut = g_93c050 + sum * g_93c054;
                    if (VA(char, 0x80) == 1)
                        speedOut = (float)(speedOut * 1.2000000476837158);
                }
                if (VA(char, 0x80) == 5 || VA(char, 0x80) == 4)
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
    Terminate_504060(sfx, speedOut, vol);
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
struct CAESound_503 {
    void Initialise(short bank, short sfx, void* owner, CVector pos, float vol, float a6, float a7, float a8, bool a9,
                    unsigned short flags, float a11, short a12); // 0x4fbd90
};

// a random engine-ignition sputter (bank 6, sfx 0xc-0xf, event 0x8e) every 0x93c0fc calls
// 0x504f70
void CAEVehicleAudioEntity::ProcessRainOnVehicle(char* params) {
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x69, 6))
        return;
    float vol = g_93c698;
    if (!(-100.0 < vol))
        return;
    VA(short, 0xb2)++;
    vol = vol + g_93c100;
    if (VA(short, 0xb2) < g_93c0fc)
        return;
    VA(short, 0xb2) = 0;
    short sfx = (short)Func_4e4240_504(0xc, 0xf);
    ((CAESound_503*)&SND)->Initialise(6, sfx, this, *VehPos_504(VEH), vol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
    VA(float, 0x28) = 0.1f;
    VA(float, 0x20) = 1.0f;
    VA(int, 0x14) = 0x8e;
    AESoundManager.RequestNewSound(&SND);
}

static inline void StopSlot_506(CAESound*& s) {
    if (s) {
        s->SetFlags(4, 0);
        s->StopSound();
        s = 0;
    }
}
static inline float GasRatio_506(char* params) {
    if (!VP(char*, 0x14))
        return 0.0f;
    float f = fabsf(VP(float, 0x1c) / *(float*)(VP(char*, 0x14) + 0x58));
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
void CAEVehicleAudioEntity::ProcessEngineDamage(char* params) {
    float h = *(float*)(VP(char*, 0x10) + 0x4c0);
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
    if (((unsigned char*)VEH)[0x42b] & 0x40) {
        a = false;
        b = true;
    }
    if (VA(char, 0x80))
        b = false;
    float f = GasRatio_506(params);
    bool skip = false;
    if (!VA(char, 0xa8)) {
        if (a) {
            UpdateGenericVehicleSound(9, 5, 0x8f, 0x1c, f * g_bfb048 + g_93c36c, g_bfb044 * f + g_93c364, g_93c374);
            skip = true;
        }
    } else
        b = false;
    if (!skip)
        StopSlot_506(VA(CAESound*, 0x130));
    if (b && (VP(char*, 0x10)[0x428] & 0x10)) {
        float vol = g_bfb04c * f + g_93c378;
        float speed = f * g_bfb050 + g_93c380;
        if (((unsigned char*)VEH)[0x42b] & 0x40) {
            vol = vol - g_93bfa4;
            speed = g_93bfa8 * speed;
        }
        UpdateGenericVehicleSound(10, 0x13, 0x8a, 2, speed, vol, g_93c388);
        return;
    }
    StopSlot_506(VA(CAESound*, 0x138));
}

// the nitro loops (slots 7 and 8) while the vehicle's nitro is on (+0x38c bit 19, +0x8a4 < 0)
// 0x506cb0
void CAEVehicleAudioEntity::ProcessPlayerCombine(char* params) {
    char* v = VP(char*, 0x10);
    if (!(*(unsigned*)(v + 0x38c) & 0x80000) || 0.0f <= *(float*)(v + 0x8a4) || !(v[0x428] & 0x10)
        || (v[0x42b] & 0x40)) {
        if (VA(char, 0x244)) {
            StopSlot_506(VA(CAESound*, 0x120));
            StopSlot_506(VA(CAESound*, 0x128));
        }
        VA(char, 0x244) = 0;
        VA(float, 0x248) = -1.0f;
        return;
    }
    if (!VA(char, 0x244))
        Func_501ec0(0x66, 0.0f);
    float t = (float)(VP(short, 0x20) / 255.0);
    float cur = VA(float, 0x248);
    if (cur < 0.0f) {
        VA(float, 0x248) = t;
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
    VA(float, 0x248) = n;
    float v2 = g_bfb060 * n + g_93c3a4;
    float s2 = g_bfb05c * n + g_93c39c;
    UpdateGenericVehicleSound(7, 5, 0x8f, 10, n * g_bfb058 + g_93c394, g_bfb054 * n + g_93c38c, 3.0f);
    UpdateGenericVehicleSound(8, 0x13, 0x8a, 0x1a, v2, s2, 3.0f);
    VA(char, 0x244) = 1;
}

static inline float Abs_506(float x) {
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
void CAEVehicleAudioEntity::ProcessMovingParts(char* params) {
    char* v = VP(char*, 0x10);
    short m = *(short*)(v + 0x22);
    if (m != 0x1bb && m != 0x1e6 && m != 0x196 && m != 0x20c && m != 0x250 && m != 0x212)
        return;
    float d = (float)((int)*(unsigned short*)(v + 0x86c) - (int)*(unsigned short*)(v + 0x86e)) / g_93c3bc;
    float a = Abs_506(d);
    if (VA(float, 0x238) < a)
        VA(float, 0x238) = VA(float, 0x238) + g_93c3b4 > a ? a : VA(float, 0x238) + g_93c3b4;
    else
        VA(float, 0x238) = VA(float, 0x238) - g_93c3b8 < a ? a : VA(float, 0x238) - g_93c3b8;
    short slot, bank, sfx;
    double db;
    float vol, speed;
    switch (*(short*)(VP(char*, 0x10) + 0x22)) {
    case 0x196:
        slot = 0x13;
        bank = 0x8a;
        sfx = 0xf;
        if (0.0f < d) { speed = g_93c3f8; db = AudioLog10(VA(float, 0x238)) * 20.0 + g_93c3f0; }
        else { speed = g_93c3fc; db = AudioLog10(VA(float, 0x238)) * 20.0 + g_93c3f4; }
        break;
    case 0x1bb:
        slot = 0x13;
        bank = 0x8a;
        sfx = 0xf;
        if (0.0f < d) { speed = g_93c3d8; db = AudioLog10(VA(float, 0x238)) * 20.0 + g_93c3d0; }
        else { speed = g_93c3dc; db = AudioLog10(VA(float, 0x238)) * 20.0 + g_93c3d4; }
        break;
    case 0x1e6:
        slot = 0x13;
        bank = 0x8a;
        sfx = 0xf;
        if (0.0f < d) { speed = g_93c3e8; db = AudioLog10(VA(float, 0x238)) * 20.0 + g_93c3e0; }
        else { speed = g_93c3ec; db = AudioLog10(VA(float, 0x238)) * 20.0 + g_93c3e4; }
        break;
    case 0x212:
        slot = VA(short, 0xe0);
        bank = 0x39;
        sfx = 2;
        if (0.0f < d) { speed = g_93c3c8; db = AudioLog10(VA(float, 0x238)) * 20.0 + g_93c3c0; }
        else { speed = g_93c3cc; db = AudioLog10(VA(float, 0x238)) * 20.0 + g_93c3c4; }
        break;
    case 0x250:
        slot = 0x13;
        bank = 0x8a;
        sfx = 0xf;
        if (0.0f < d) { speed = g_93c408; db = AudioLog10(VA(float, 0x238)) * 20.0 + g_93c400; }
        else { speed = g_93c40c; db = AudioLog10(VA(float, 0x238)) * 20.0 + g_93c404; }
        break;
    default:
        return; // 0x20c too (sic: let through by the first test, no case)
    }
    vol = (float)db;
    if (vol <= -100.0) {
        StopSlot_506(VA(CAESound*, 0x140));
        return;
    }
    UpdateGenericVehicleSound(0xb, slot, bank, sfx, speed, vol, 1.5f);
}

// the engine twin loop of bank 0x28 slot +0xde (when loaded), as 0x504060
// 0x5062c0
void CAEVehicleAudioEntity::Func_5062c0(int sfx, float speed, float vol) {
    CAESound unused;
    if (VA(short, 0xde) == -1 || !gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xde), 0x28))
        return;
    vol = VA(float, 0xd8) + vol;
    short s = (short)sfx;
    if (VA(short, 0x156) == s) {
        if (VA(short, 0x156) != -1) {
            CVector* p = VehPos_504(VEH);
            m_twinLoop.UpdateTwinLoopSound(*p, vol, speed);
        }
    } else {
        if (m_twinLoop.m_IsInUse)
            m_twinLoop.StopSoundAndForget();
        VA(short, 0x156) = s;
        if (s != -1) {
            m_twinLoop.Initialise(0x28, s, s + 1, this, 200, 1000, -1, -1);
            CVector* p = VehPos_504(VEH);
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
static inline float Clamp01_500(float f) {
    if (1.0f <= f)
        return 1.0f;
    if (0.0f <= f)
        return f;
    return 0.0f;
}
static inline float EngineAdjust_500(CAEVehicleAudioEntity* self, float v) {
    char* veh = (char*)self->m_Entity;
    if ((unsigned char)veh[0x42b] & 0x40)
        v = v - g_93bfa4;
    if (*(int*)(veh + 0x4c8))
        v = g_93bfa0 + v;
    return v;
}

// the gas-off engine loop's volume / speed (0x500d00) for the gas pedal a and the fade b
// 0x500be0
float CAEVehicleAudioEntity::GetVolumeForDummyIdle(float a, float b) {
    if (*(short*)((char*)m_Entity + 0x22) == 0x1c9)
    {
        b = (float)(g_93bf5c - 30.0);
        return b;
    }
    double x = a / g_93bf4c;
    a = 1.0 <= x ? 1.0 : 0.0 <= x ? x : 0.0;
    a = a * g_bfafc0 + g_93bf5c;
    if (VA(char, 0xa9) == 2) {
        b = GetPiecewiseLinear(b, 5, g_93c444);
        b = AudioLog10(b) * 20.0;
    } else if (0.99 < b)
        b = 0.0f;
    else
        b = AudioLog10(b) * 10.0;
    a = EngineAdjust_500(this, a);
    return (float)(b + a + VA(float, 0xa0));
}

// 0x500d00
float CAEVehicleAudioEntity::GetFrequencyForDummyIdle(float a, float b) {
    if (*(short*)((char*)m_Entity + 0x22) == 0x1c9)
        return 1.0f;
    double x = a / g_93bf4c;
    a = x < 1.0 ? (x < 0.0 ? 0.0 : x) : 1.0;
    a = a * g_bfafbc + g_93bf54;
    if (VA(char, 0xa9) == 2)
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
    float v = Clamp01_500((a - g_93bf50) / (1.0f - g_93bf50)) * g_bfafc8 + g_93bf74;
    double d;
    if (VA(char, 0xa9) == 2) {
        if (0.99 < b)
            d = 0.0;
        else
            d = AudioLog10(GetPiecewiseLinear(b, 5, g_93c494)) * 20.0;
    } else
        d = AudioLog10(1.0f - b) * 10.0;
    v = EngineAdjust_500(this, v);
    return (float)((float)d + v + VA(float, 0xa0));
}

// 0x500ed0
float CAEVehicleAudioEntity::GetFrequencyForDummyRev(float a, float b) {
    float v = Clamp01_500((a - g_93bf50) / (1.0f - g_93bf50)) * g_bfafc4 + g_93bf6c;
    float k = (VA(char, 0xa9) != 2 || 0.99 < b) ? 1.0f : GetPiecewiseLinear(b, 5, g_93c4bc);
    if (((unsigned char*)m_Entity)[0x42b] & 0x40)
        v = g_93bfa8 * v;
    return k * v;
}

// stops engine sound slot a (0..11); for slot 4 keeps where it was (+0x14e: % of the length)
// 0x500fa0
void CAEVehicleAudioEntity::CancelVehicleEngineSound(unsigned short a) {
    CAESound*& s = VA(CAESound*, 0xe8 + (short)a * 8);
    short len = -1;
    if (s)
        len = *(short*)((char*)s + 0x70);
    if (a > 0xb)
        return;
    StopSlot_506(s);
    if (a != 4)
        return;
    VA(short, 0x154) = VA(short, 0x148);
    VA(unsigned, 0x150) = gTimeMs_504;
    VA(short, 0x148) = -1;
    VA(short, 0x14a) = -1;
    if (len > 0) {
        float r = (float)VA(short, 0x154) / (float)len;
        float one = 1.0f;
        float* pr = &r;
        *pr = *pr < one ? *pr : one;
        *pr = *pr < 0.0 ? 0.0f : (one < *pr ? one : *pr);
        VA(short, 0x14e) = (short)(int)(r * 100.0);
        return;
    }
    VA(short, 0x14e) = 0;
}

// 0x5010c0
void CAEVehicleAudioEntity::Func_5010c0(short slot, float speed, float vol) {
    vol = VA(float, 0xd8) + vol;
    CAESound* s = VA(CAESound*, 0xe8 + slot * 8);
    if (s) {
        *(float*)((char*)s + 0x1c) = speed;
        *(float*)((char*)s + 0x14) = vol;
    }
}

// engine loop slot 1 (sfx 0) / 2 (sfx 1) of the vehicle's bank slot +0xe0: started, else updated
// 0x503b00
void CAEVehicleAudioEntity::StartVehicleEngineSound(short slot, float speed, float vol) {
    CAESound snd;
    int s = slot;
    vol = VA(float, 0xd8) + vol;
    CAESound*& cur = VA(CAESound*, 0xe8 + s * 8);
    if (cur) {
        *(float*)((char*)cur + 0x1c) = speed;
        *(float*)((char*)cur + 0x14) = vol;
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
    CVector* p = VehPos_504(VEH);
    snd.Initialise(VA(short, 0xe0), sfx, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
    *(float*)((char*)&snd + 0x1c) = speed;
    snd.m_Flags = 4;
    *(float*)((char*)&snd + 0x14) = vol;
    *(float*)((char*)&snd + 0x18) = a18;
    cur = AESoundManager.RequestNewSound(&snd);
}

// 0x501c80
void CAEVehicleAudioEntity::Func_501c80(char* out, char* params) {
    if (VA(char, 0xa8)) {
        *out = 0;
        return;
    }
    char* v = VP(char*, 0x10);
    unsigned short h = *(unsigned short*)(v + 0x45c);
    if ((h == 0 || h == 0xffff ||((unsigned char)v[0x36] & 0xf8) == 0x28) && *(unsigned*)(v + 0x514)) {
        if ((unsigned char)v[0x36] & 0xf8) {
            if (0x2c < *(unsigned*)(v + 0x514))
                *(unsigned*)(v + 0x514) = 0x2c;
            if (*(int*)(VP(char*, 0x10) + 0x514) == 0x2c)
                VP(char*, 0x10)[0x518] = (char)Func_4e4240_504(0, 7);
            if (!gHornPatterns_8ad4bc[(unsigned char)VP(char*, 0x10)[0x518] * 0x2c - *(int*)(VP(char*, 0x10) + 0x514)]) {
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
void CAEVehicleAudioEntity::PlayHornOrSiren(char horn, char siren, char siren2, char* params) {
    char hornVol = gFrontendVolumes_504[0x60];
    char sirenVol = gFrontendVolumes_504[0x61];
    char hornSfx = VA(char, 0x90);
    CAESound*& hornS = VA(CAESound*, 0x178);
    CAESound*& sirenS = VA(CAESound*, 0x17c);
    CAESound*& siren2S = VA(CAESound*, 0x180);
    bool start = false;
    float spd = 1.0f;
    if (!hornSfx) {
        if (!horn || VA(char, 0xbe)) {
            float v = VA(float, 0xc4) - g_93c238;
            if (v <= -100.0f)
                v = -100.0f;
            VA(float, 0xc4) = v;
            if (hornS) {
                if (v <= -100.0f) {
                    hornS->StopSoundAndForget();
                    hornS = 0;
                } else
                    *(float*)((char*)hornS + 0x14) = v;
            }
        } else {
            if (hornS) {
                hornS->StopSoundAndForget();
                hornS = 0;
            }
            VA(float, 0xc4) = (float)hornVol;
            if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x4a, 0x11) && !gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13))
                return;
            CVector* p = VehPos_504(VEH);
            SND.Initialise(0x11, (short)VA(char, 0x90), this, *p, VA(float, 0xc4), 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            start = true;
            spd = 1.0f;
        }
    } else if (!horn) {
        if (VA(char, 0xbe) && hornS) {
            hornS->StopSoundAndForget();
            hornS = 0;
        }
    } else if (!VA(char, 0xbe)) {
        if (hornSfx < 1 || hornSfx > 9)
            return;
        VA(float, 0xc4) = VA(float, 0xa0) + (float)gFrontendVolumes_504[0x5f];
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x4a, 0x11) && !gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13))
            return;
        if (hornS)
            return;
        CVector* p = VehPos_504(VEH);
        SND.Initialise(0x11, (short)VA(char, 0x90), this, *p, VA(float, 0xc4), 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        start = true;
        spd = VA(float, 0x94);
    }
    if (start) {
        VA(float, 0x24) = spd;
        VA(short, 0x5e) = 4;
        VA(float, 0x20) = 2.5f;
        VA(float, 0x58) = g_93c230;
        hornS = AESoundManager.RequestNewSound(&SND);
    }
    bool on1 = siren && !siren2;
    bool was1 = VA(char, 0xbf) && !VA(char, 0xc0);
    if (on1) {
        if (!was1) {
            if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x4a, 0x11) || sirenS)
                return;
            short bank, sfx;
            if (*(short*)(VP(char*, 0x10) + 0x22) == 0x1a7) {
                if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x4f, 0x28))
                    return;
                bank = 0x28;
                sfx = 3;
            } else {
                bank = 0x11;
                sfx = 10;
            }
            CVector* p = VehPos_504(VEH);
            SND.Initialise(bank, sfx, this, *p, (float)sirenVol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            VA(float, 0x24) = 1.0f;
            VA(float, 0x20) = 3.0f;
            VA(short, 0x5e) = 4;
            VA(float, 0x58) = g_93c234;
            sirenS = AESoundManager.RequestNewSound(&SND);
        }
    } else if (was1 && sirenS) {
        sirenS->StopSoundAndForget();
        sirenS = 0;
    }
    if (!siren2) {
        if (VA(char, 0xc0) && siren2S) {
            siren2S->StopSoundAndForget();
            siren2S = 0;
        }
    } else if (!VA(char, 0xc0) && gAudioHardware_bd6f60.IsSoundBankLoaded(0x4a, 0x11) && !siren2S) {
        CVector* p = VehPos_504(VEH);
        SND.Initialise(0x11, 0xb, this, *p, (float)sirenVol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        VA(float, 0x24) = 1.0f;
        VA(float, 0x20) = 3.0f;
        VA(short, 0x5e) = 4;
        VA(float, 0x58) = g_93c234;
        siren2S = AESoundManager.RequestNewSound(&SND);
    }
}


extern char g_93bfb6; // 0x93bfb6 (driven-wheel skid sounds on)
extern char g_93bfb7; // 0x93bfb7 (free-wheel skid sounds on)
extern float g_93c0ec; // 0x93c0ec
extern float g_93c0f0; // 0x93c0f0
extern float g_93c0f4; // 0x93c0f4

// a driven wheel's skid amount by its state (1 by the skid value, 2 by the speed, 3 spinning)
// 0x501900
float CAEVehicleAudioEntity::GetVehicleNonDriveWheelSkidValue(CVehicle* v, int wheelState, float skid, void* transmission, float speed) {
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
float CAEVehicleAudioEntity::GetVehicleDriveWheelSkidValue(CVehicle* v, int wheelState, void* transmission, float speed) {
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
        if (VA(char, 0x80) == 2)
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
    CAESound*& cur = VA(CAESound*, 0xe8 + idx * 8);
    vol = VA(float, 0xd8) + vol;
    if (!cur) {
        if (gAudioHardware_bd6f60.IsSoundBankLoaded(bank, bankSlot)) {
            CVector* p = VehPos_504(VEH);
            SND.Initialise(bankSlot, sfx, this, *p, vol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            VA(float, 0x20) = a6;
            VA(short, 0x5e) = 4;
            VA(float, 0x1c) = vol;
            VA(float, 0x24) = speed;
            cur = AESoundManager.RequestNewSound(&SND);
        }
    } else {
        *(float*)((char*)cur + 0x14) = vol;
        *(float*)((char*)cur + 0x1c) = speed;
    }
}


extern float g_93c090; // 0x93c090
extern float g_93c094; // 0x93c094
extern float g_93c098; // 0x93c098

// a looped bank 0x13 sound in slot/sound +0x16c/+0x170, as LoopSound_504 without the +0x18 value
// 0x504470
void CAEVehicleAudioEntity::PlayReverseSound(short sfx, float speed, float vol) {
    CAESound s;
    vol = VA(float, 0xd8) + vol;
    CAESound*& cur = VA(CAESound*, 0x170);
    if (VA(short, 0x16c) == sfx) {
        if (VA(short, 0x16c) != -1 && cur) {
            *(float*)((char*)cur + 0x1c) = speed;
            *(float*)((char*)cur + 0x14) = vol;
        }
    } else {
        if (cur) {
            cur->SetFlags(4, 0);
            cur->StopSound();
            cur = 0;
        }
        VA(short, 0x16c) = sfx;
        if (sfx != -1) {
            CVector* p = VehPos_504(VEH);
            s.Initialise(0x13, sfx, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            *(float*)((char*)&s + 0x14) = vol;
            *(float*)((char*)&s + 0x1c) = speed;
            s.m_Flags = 4;
            cur = AESoundManager.RequestNewSound(&s);
        }
    }
}

// the player's tyres on the ground (+0x49c the ground distance?, +0x4b4): sfx 0x13 / 0x14 by its sign
// 0x504a80
void CAEVehicleAudioEntity::ProcessReverseGear(char* params) {
    float vol = -100.0f, speed = 1.0f;
    short sfx = -1;
    char* v = VP(char*, 0x10);
    if (v[0x428] & 0x10) {
        if (*(float*)(v + 0x49c) < 0.0f || !v[0x4b4]) {
            float f;
            if ((unsigned char)v[0x961] > 0)
                f = VP(float, 0x1c) / *(float*)(VP(char*, 0x14) + 0x60);
            else {
                if ((unsigned char)v[0x962] > 0)
                    *(float*)(v + 0x964) = (float)(*(float*)(v + 0x964) * (double)0.4f);
                f = *(float*)(v + 0x964);
            }
            if (f < 0.0f)
                f = -f;
            sfx = 0x13;
            if (!(*(float*)(VP(char*, 0x10) + 0x49c) < 0.0f))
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
    if (VA(char, 0x80) == 6 || idx == 6 || VA(short, 0xe0) != -1) {
        vol = VA(float, 0xd8) + vol;
        CAESound*& cur = VA(CAESound*, 0xe8 + idx * 8);
        if (cur) {
            *(float*)((char*)cur + 0x14) = vol;
            *(float*)((char*)cur + 0x1c) = speed;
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
                ok = gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xdc), VA(unsigned short, 0xe0));
                a6 = g_93c24c;
                break;
            default:
                ok = false;
                break;
            }
            if (ok) {
                CVector* p = VehPos_504(VEH);
                SND.Initialise(bankSlot, sfx, this, *p, vol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                VA(float, 0x20) = a6;
                VA(short, 0x5e) = 4;
                VA(float, 0x1c) = vol;
                VA(float, 0x24) = speed;
                cur = AESoundManager.RequestNewSound(&SND);
            }
        }
    }
}

// the slot 6 loop (bank slot 2, sfx 3) by the speed, while +0x5ac bit 0; louder / slower in the rain
// 0x505d50
void CAEVehicleAudioEntity::ProcessBoatMovingOverWater(char* params) {
    char* v = VP(char*, 0x10);
    float f = fabsf(VP(float, 0x1c));
    f = f < 0.75f ? f : 0.75f;
    float r = (float)(f / 0.75);
    float vol;
    if ((v[0x5ac] & 1) && 9.999999747378752e-06f < r) {
        if (VA(char, 0x80) == 6)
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
    if (VA(short, 0xe0) != -1) {
        vol = VA(float, 0xd8) + vol;
        CAESound*& cur = VA(CAESound*, 0xe8 + idx * 8);
        if (cur) {
            *(float*)((char*)cur + 0x14) = vol;
            *(float*)((char*)cur + 0x1c) = speed;
        } else {
            float a6 = 0.0f;
            bool ok = true;
            switch (idx) {
            case 3:
                a6 = g_93c260;
                break;
            case 2:
                ok = gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xdc), VA(unsigned short, 0xe0));
                a6 = VA(short, 0xdc) == 0x85 ? g_93c288 : g_93c26c;
                break;
            case 1:
                ok = gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xdc), VA(unsigned short, 0xe0));
                a6 = VA(short, 0xdc) == 0x85 ? g_93c284 : g_93c268;
                break;
            default:
                ok = false;
                break;
            }
            if (ok) {
                CVector* p = VehPos_504(VEH);
                SND.Initialise(bankSlot, sfx, this, *p, vol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                VA(float, 0x20) = a6;
                VA(short, 0x5e) = 4;
                VA(float, 0x1c) = vol;
                VA(float, 0x24) = speed;
                cur = AESoundManager.RequestNewSound(&SND);
            }
        }
    }
}

// the train engine loop (slot 2, sfx 2 of the vehicle's bank) by the speed (+0x5a4) and the carriage count
// (+0x5d0 the next carriage); off while +0x5b9 bit 0
// 0x506080
void CAEVehicleAudioEntity::ProcessTrainTrackSound(char* params) {
    if (VA(short, 0xe0) == -1) {
        short s = RequestBankSlot(VA(short, 0xdc));
        VA(short, 0xe0) = s;
        if (s == -1)
            return;
    }
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xdc), VA(short, 0xe0))) {
        unsigned short i = VA(short, 0xe0) - 7;
        if (i < 10 && gVehBankSlots[(short)i].bank == VA(short, 0xdc))
            return;
        VA(short, 0xe0) = RequestBankSlot(VA(short, 0xdc));
        return;
    }
    float volBase, speedBase, speedMul;
    if (VA(short, 0xdc) == 0x85) {
        volBase = g_93c2a4;
        speedBase = g_93c298;
        speedMul = g_bfb028;
    } else {
        volBase = g_93c280;
        speedBase = g_93c274;
        speedMul = g_bfb01c;
    }
    char* v = VP(char*, 0x10);
    float f, vol;
    if (v[0x5b9] & 1)
        f = 0.0f;
    else {
        f = fabsf(*(float*)(v + 0x5a4));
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
    char* c = v;
    do {
        c = *(char**)(c + 0x5d0);
        n++;
    } while (c);
    float speed = (f * speedMul + speedBase) * g_93c2c0[n % 5];
    UpdateTrainSound(2, VA(short, 0xe0), 2, speed, vol);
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
    if (VA(short, 0xe0) == -1)
        return;
    switch (idx) {
    case 1:
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xdc), VA(unsigned short, 0xe0)))
            return;
        break;
    case 2:
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xde), 0x28))
            return;
        break;
    case 3:
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x27, 2))
            return;
        break;
    }
    if (idx == 3) {
        if (VA(CAESound*, 0x100))
            return;
        short r = (short)(unsigned short)Func_4e4240_504(0, 3);
        CVector* p = VehPos_504(VEH);
        s.Initialise(2, g_93c57c[r].sfx, this, *p, vol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        *(float*)((char*)&s + 0x14) = vol;
        *(float*)((char*)&s + 0x1c) = speed;
        s.m_Flags = 0x24;
        s.m_PlayTime = g_93c57c[r].field_2;
        VA(CAESound*, 0x100) = AESoundManager.RequestNewSound(&s);
        return;
    }
    CAESound*& cur = VA(CAESound*, 0xe8 + idx * 8);
    if (cur) {
        *(float*)((char*)cur + 0x14) = vol;
        *(float*)((char*)cur + 0x1c) = speed;
        return;
    }
    float a18;
    if (idx == 1)
        a18 = 2.5f;
    else if (idx == 2)
        a18 = 1.5f;
    else
        return;
    CVector* p = VehPos_504(VEH);
    s.Initialise(bankSlot, sfx, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
    *(float*)((char*)&s + 0x18) = a18;
    *(float*)((char*)&s + 0x14) = vol;
    s.m_Flags = 4;
    *(float*)((char*)&s + 0x1c) = speed;
    cur = AESoundManager.RequestNewSound(&s);
}

// the bike engine slots 1-3 shared by 0x50b990 / 0x50bc10 (inlined in both); last: the previous call's curve flag
#define VS(t, o) (*(t*)((char*)self + (o)))
static __forceinline void BikeEngine_50b(CAEVehicleAudioEntity* self, char* params, char* last) {
    float f = VP(float, 0x1c) / *(float*)(VP(char*, 0x14) + 0x58);
    unsigned char wheels = (unsigned char)VP(char*, 0x10)[0x804];
    float r = fabsf(f);
    if (1.0f <= r)
        r = 1.0f;
    if (!(0.0f < r))
        r = 0.0f;
    float cf = (float)(short)wheels;
    float vol1 = (float)(AudioLog10((float)(cf * 0.25 * r)) * 20.0 + VS(float, 0xd8) + g_93c228);
    float speed1 = (float)(g_bfb010 * r + g_93c0c8 + g_bfb010 * cf * 0.125);
    char* v = VP(char*, 0x10);
    float lean = fabsf(sinf(*(float*)(v + 0x648)));
    lean = lean * g_93c0cc;
    speed1 = (float)((lean + 1.0) * speed1);
    char curve;
    float x;
    if (v[0x834]) {
        x = self->GetBaseVolumeForBicycleTyre(r);
        curve = 1;
    } else {
        x = 0.0f;
        curve = 0;
    }
    float vol2 = (float)(AudioLog10(x) * 20.0 + VS(float, 0xd8) + g_93c22c);
    float speed2 = g_bfb014 * r + g_93c0d0;
    self->PlayBicycleSound(1, VS(short, 0xe0), 0, vol1, speed1);
    self->PlayBicycleSound(2, VS(short, 0xe0), 1, vol2, speed2);
    if (!curve && *last)
        self->PlayBicycleSound(3, VS(short, 0xe0), 1, vol1, 1.0f);
    *last = curve;
}
#undef VS

// a bike's engine (not the player's): slots 1 / 2 by the gas (speed / +0x58 of the transmission), the wheels on
// the ground (+0x804) and the lean (+0x648); slot 3 a one-shot when the +0x834 curve stops
// 0x50b990
void CAEVehicleAudioEntity::ProcessDummyBicycle(char* params) {
    if (VA(short, 0xe0) == -1) {
        short sl = RequestBankSlot(VA(short, 0xdc));
        VA(short, 0xe0) = sl;
        if (sl == -1)
            return;
    }
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xdc), VA(short, 0xe0))) {
        unsigned short i = VA(short, 0xe0) - 7;
        if (i < 10 && gVehBankSlots[(short)i].bank == VA(short, 0xdc))
            return;
        VA(short, 0xe0) = RequestBankSlot(VA(short, 0xdc));
        VA(char, 0xa9) = 0;
        return;
    }
    BikeEngine_50b(this, params, &g_bfb06c);
}


extern CAudioEngine gAudio; // 0x93c998
extern int g_bfaf50; // 0xbfaf50 (the driver of the vehicle the radio follows)

// a vehicle becomes the radio's: its driver (+0x460) and its settings (+0x80) to 0xbfaf50 / 0xbfaf60
// 0x5014f0
void CAEVehicleAudioEntity::TurnOnRadioForVehicle() {
    g_bfaf50 = *(int*)((char*)m_Entity + 0x460);
    g_bfaf60 = (int)((char*)this + 0x80);
    int mode = VA(char, 0x9b);
    switch (mode) {
    case 0:
        gAudio.StartRadio((int)((char*)this + 0x80));
        break;
    case 2:
        gAudio.StartRadio((int)((char*)this + 0x80));
        break;
    case 3:
        gAudio.StartRadio((int)((char*)this + 0x80));
        break;
    }
}

// the vehicle stops being the radio's
// 0x501530
void CAEVehicleAudioEntity::TurnOffRadioForVehicle() {
    int mode = VA(char, 0x9b);
    switch (mode) {
    case 0:
    case 2:
    case 3:
        gAudio.StopRadio((int)((char*)this + 0x80), 0);
    }
    g_bfaf50 = 0;
    g_bfaf60 = 0;
}

// 0x501570
void CAEVehicleAudioEntity::PlayerAboutToExitVehicleAsDriver() {
    VA(char, 0xa7) = 1;
    if (!VA(char, 0xa5))
        return;
    int mode = VA(char, 0x9b);
    switch (mode) { // one body per case: only that gives the original's compare chain
    case 0:
        gAudio.StopRadio((int)((char*)this + 0x80), 0);
        break;
    case 2:
        gAudio.StopRadio((int)((char*)this + 0x80), 0);
        break;
    case 3:
        gAudio.StopRadio((int)((char*)this + 0x80), 0);
        break;
    }
    g_bfaf50 = 0;
    g_bfaf60 = 0;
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
void CAEVehicleAudioEntity::ProcessDummyTrainEngine(char* params) {
    CPad* pad = GetPad(0);
    if (VA(short, 0xe0) == -1) {
        short sl = RequestBankSlot(VA(short, 0xdc));
        VA(short, 0xe0) = sl;
        if (sl == -1)
            return;
    }
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xdc), VA(short, 0xe0))) {
        unsigned short i = VA(short, 0xe0) - 7;
        if (i < 10 && gVehBankSlots[(short)i].bank == VA(short, 0xdc))
            return;
        VA(short, 0xe0) = RequestBankSlot(VA(short, 0xdc));
        return;
    }
    float vol, speedBase, speedMul, k;
    bool b85 = VA(short, 0xdc) == 0x85;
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
    char* v = VP(char*, 0x10);
    unsigned char fl = (unsigned char)v[0x5b8];
    if (!(fl & 8)) {
        StopSlot_506(VA(CAESound*, 0xf0));
        return;
    }
    float* m = *(float**)(v + 0x14);
    float d = m[4] * 0.0f + m[5] * 0.0f + m[6];
    if (d < -0.3)
        d = (float)-0.3;
    else if (0.3 <= d)
        d = (float)0.3;
    float tilt = d * k;
    char stopped = v[0x5b9] & 1;
    float sp = stopped ? 0.0f : *(float*)(v + 0x5a4);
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
    if (((unsigned char)v[0x36] & 0xf8) == 0) {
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
    UpdateTrainSound(1, VA(short, 0xe0), 0, speed, vol);
}


extern float g_93c2f0; // 0x93c2f0
extern float g_93c2f4; // 0x93c2f4

// model 0x214's extra loop (slot 11, bank 0x45 in bank slot 0x28, sfx 3) by the speed while +0x428 bit 4
// 0x50c8b0
void CAEVehicleAudioEntity::ProcessNitro(char* params) {
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x45, 0x28))
        return;
    if (!(VP(char*, 0x10)[0x428] & 0x10)) {
        StopSlot_506(VA(CAESound*, 0x140));
        return;
    }
    float f = VP(float, 0x1c) / g_93c2f4;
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
void CAEVehicleAudioEntity::ProcessSpecialVehicle(char* params) {
    switch (*(short*)(VP(char*, 0x10) + 0x22)) {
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
        UpdateGasPedalAudio(VP(char*, 0x10), VP(int, 4));
        ProcessVehicleRoadNoise(params);
        ProcessVehicleSkidding(params);
        ProcessVehicleFlatTyre(params);
        ProcessVehicleSirenAlarmHorn(params);
        ProcessDummyGolfCart(params);
        ProcessRainOnVehicle(params);
        if (((unsigned char)VP(char*, 0x10)[0x36] & 0xf8) != 0x10)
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
void CAEVehicleAudioEntity::ProcessAircraft(char* params) {
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13))
        return;
    char* v = VP(char*, 0x10);
    char special;
    switch (*(short*)(v + 0x22)) {
    case 0x207:
    case 0x208:
    case 0x241:
    case 0x250:
        special = 1;
        break;
    default:
        special = 0;
    }
    switch (VA(char, 0x80)) {
    case 4:
        if (VA(char, 0xa8))
            return;
        if (g_bfaf58 || VA(char, 0xbd)) {
            JustWreckedVehicle();
            return;
        }
        if (VA(char, 0xa5))
            Func_509fd0(params);
        else if (((unsigned char)v[0x36] & 0xf8) == 0x18)
            Func_50a9e0(params);
        else
            Func_50a500(params);
        return;
    case 5:
        if (VA(char, 0xa8))
            return;
        if (VA(char, 0xa5)) {
            if (special)
                ProcessPlayerJet(params);
            else
                Func_508d40(params);
        } else if (special)
            ProcessDummyJet(params);
        else if (((unsigned char)v[0x36] & 0xf8) != 0x18 && v[0x424] < 0)
            Func_5093f0(params);
        else
            Func_509b30(params);
        return;
    case 6:
        if (VA(char, 0xa8))
            return;
        if (VA(char, 0xa5))
            Func_50af40(params);
        else
            Func_50b3e0(params);
        return;
    }
}


// the vehicle became a wreck (or the aircraft sounds are off): lets the radio go and stops every sound
// 0x508b50
void CAEVehicleAudioEntity::JustWreckedVehicle() {
    if (VA(char, 0xa5)) {
        switch (VA(char, 0x9b)) {
        case 0:
        case 2:
        case 3:
            gAudio.StopRadio((int)((char*)this + 0x80), 0);
        }
        g_bfaf50 = 0;
        g_bfaf60 = 0;
    }
    switch (VA(char, 0x80)) {
    case 0:
    case 1:
    case 2:
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 8:
    case 9:
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        break;
    }
    Terminate_504060(-1, 1.0f, -100.0f);
    if (VA(CAESound*, 0x158)) { StopSlot_506(VA(CAESound*, 0x158)); VA(short, 0x156) = -1; }
    if (VA(CAESound*, 0x160)) { StopSlot_506(VA(CAESound*, 0x160)); VA(short, 0x15c) = -1; }
    if (VA(CAESound*, 0x168)) { StopSlot_506(VA(CAESound*, 0x168)); VA(short, 0x164) = -1; }
    if (VA(CAESound*, 0x170)) { StopSlot_506(VA(CAESound*, 0x170)); VA(short, 0x16c) = -1; }
    StopSlot_506(VA(CAESound*, 0x178));
    StopSlot_506(VA(CAESound*, 0x17c));
    StopSlot_506(VA(CAESound*, 0x180));
}


extern float gVehVolDrop; // 0x93c0bc
extern int gPlayerPedAudio; // 0xbfaf54

// the player leaves the vehicle: its engine sounds stop (state +0xa9 kept as 1 / 10 for the restart) and the
// volume offset (+0xd8) goes back to the frontend's
// 0x5089e0
void CAEVehicleAudioEntity::JustGotOutOfVehicleAsDriver() {
    char t = VA(char, 0x80);
    VA(char, 0xa7) = 0;
    if (t == 0 || t == 1) {
        VA(float, 0xd8) = (float)gFrontendVolumes_504[0x4d] - gVehVolDrop;
        VA(float, 0x23c) = 1.0f;
        VA(float, 0x240) = 1.0f;
        if (VA(char, 0xa9) == 6) {
            for (short i = 0; i < 12; i++)
                if (i != 2)
                    CancelVehicleEngineSound(i);
            VA(char, 0xa9) = 1;
        } else {
            for (short i = 0; i < 12; i++)
                CancelVehicleEngineSound(i);
            if (VA(char, 0xa9))
                VA(char, 0xa9) = 10;
        }
        PlayReverseSound(-1, 1.0f, -100.0f);
        VA(char, 0xaa) = 0;
    } else if (t == 5 || t == 4 || t == 6) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        VA(float, 0x22c) = -1.0f;
        VA(float, 0x230) = -100.0f;
    } else if (t != 2) {
        if (t == 8)
            Func_5062c0(-1, 1.0f, -100.0f);
        else if (t == 9)
            VA(float, 0xd8) = (float)gFrontendVolumes_504[0x4d] - gVehVolDrop;
    }
    gPlayerPedAudio = 0;
}



// a vehicle bank slot for bank even when all are used: frees the first slot with fewer users than slot 7's
// 0x500770
short CAEVehicleAudioEntity::DemandBankSlot(short bank) {
    short r = RequestBankSlot(bank);
    if (r != -1)
        return r;
    short pick = 0;
    for (short i = 1; i < 10; i++)
        if (gVehBankSlots[i].users < gVehBankSlots[0].users) {
            pick = i;
            break;
        }
    gVehBankSlots[pick].users = 0;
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
    VA(char, 0xa7) = 0;
    gPlayerPedAudio = *(int*)((char*)m_Entity + 0x460);
    char t = VA(char, 0x80);
    if (t == 0 || t == 1) {
        VA(float, 0xac) = 0.0f;
        VA(char, 0xaa) = 0;
        VA(short, 0x148) = -1;
        VA(short, 0x14a) = -1;
        VA(float, 0xd8) = (float)gFrontendVolumes_504[0x4d];
        FreeSlot28_501();
        if (VA(short, 0xdc) == -1 || VA(short, 0xde) == -1)
            return;
        if (VA(short, 0xe0) == -1)
            VA(short, 0xe0) = DemandBankSlot(VA(short, 0xdc));
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xde), 0x28))
            gAudioHardware_bd6f60.LoadSoundBank(VA(unsigned short, 0xde), 0x28);
        if (VA(char, 0xa9) == 1 && VA(short, 0xe0) != -1) {
            for (short i = 0; i < 12; i++)
                if (i != 2)
                    CancelVehicleEngineSound(i);
            VA(char, 0xa9) = 6;
            return;
        }
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        VA(char, 0xa9) = 0;
        return;
    }
    if (t == 5 || t == 4 || t == 6) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        if (VA(short, 0xde) != -1 && !gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xde), 0x28)) {
            FreeSlot28_501();
            gAudioHardware_bd6f60.LoadSoundBank(VA(unsigned short, 0xde), 0x28);
        }
        if (VA(short, 0xdc) != -1 && VA(short, 0xe0) == -1)
            VA(short, 0xe0) = DemandBankSlot(VA(short, 0xdc));
        VA(float, 0x22c) = -1.0f;
        VA(float, 0x230) = -100.0f;
        return;
    }
    if (t == 2) {
        VA(float, 0xd8) = (float)gFrontendVolumes_504[0x4d];
        FreeSlot28_501();
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        if (VA(short, 0xe0) == -1)
            VA(short, 0xe0) = DemandBankSlot(VA(short, 0xdc));
    } else if (t == 3) {
        VA(float, 0xd8) = (float)gFrontendVolumes_504[0x4d];
        if (VA(short, 0xe0) == -1)
            VA(short, 0xe0) = DemandBankSlot(VA(short, 0xdc));
        return;
    } else if (t == 8) {
        VA(float, 0xd8) = (float)gFrontendVolumes_504[0x4d];
        FreeSlot28_501();
        if (VA(short, 0xe0) == -1)
            VA(short, 0xe0) = DemandBankSlot(VA(short, 0xdc));
    } else if (t == 9) {
        VA(float, 0xd8) = (float)gFrontendVolumes_504[0x4d];
        FreeSlot28_501();
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        if (VA(short, 0xe0) == -1 && VA(short, 0xdc) != -1)
            VA(short, 0xe0) = DemandBankSlot(VA(short, 0xdc));
    } else
        return;
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xde), 0x28))
        gAudioHardware_bd6f60.LoadSoundBank(VA(unsigned short, 0xde), 0x28);
}


extern float g_bfb070; // 0xbfb070
extern float g_bfb074; // 0xbfb074 (the last +0x820)
extern char g_bfb06d; // 0xbfb06d

// the player's bike engine: as 0x50b990, plus a countdown (0xbfb070, set to 6 when +0x818 > 5 and +0x820 changes
// sign) and the last +0x820
// 0x50bc10
void CAEVehicleAudioEntity::ProcessPlayerBicycle(char* params) {
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xdc), VA(unsigned short, 0xe0)))
        return;
    char* v = VP(char*, 0x10);
    if (5.0f < *(float*)(v + 0x818) && *(float*)(v + 0x820) * g_bfb074 < 0.0f && g_bfb070 == 0.0f)
        g_bfb070 = 6.0f;
    float c = (float)(g_bfb070 - 0.699999988079071);
    g_bfb070 = c < 0.0f ? 0.0f : c;
    BikeEngine_50b(this, params, &g_bfb06d);
    g_bfb074 = *(float*)(VP(char*, 0x10) + 0x820);
}


extern float g_93c240; // 0x93c240
extern float g_bfb018; // 0xbfb018

// a boat's engine: slot 2 (the vehicle's bank, sfx 0) or, in the rain, slot 3 (bank slot 0x13, sfx 0x1c), by the
// speed (+0x5a4 x 3) and the pitch (the forward vector's z), eased (+0x234 speed, +0x230 volume)
// 0x50bf60
void CAEVehicleAudioEntity::ProcessBoatEngine(char* params) {
    if (VA(short, 0xe0) == -1) {
        short sl = RequestBankSlot(VA(short, 0xdc));
        VA(short, 0xe0) = sl;
        if (sl == -1)
            return;
    }
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xdc), VA(short, 0xe0))) {
        unsigned short i = VA(short, 0xe0) - 7;
        if (i < 10 && gVehBankSlots[(short)i].bank == VA(short, 0xdc))
            return;
        VA(short, 0xe0) = RequestBankSlot(VA(short, 0xdc));
        return;
    }
    char* v = VP(char*, 0x10);
    if (!(v[0x428] & 0x10) || VA(char, 0xa8)) {
        StopSlot_506(VA(CAESound*, 0xf8));
        StopSlot_506(VA(CAESound*, 0x100));
        return;
    }
    if (gPlayerPedAudio && VA(char, 0xa5))
        GetAccelAndBrake(params);
    float* m = *(float**)(VP(char*, 0x10) + 0x14);
    float d = m[9] * 0.0f + m[8] * 0.0f + m[10];
    float e = 1.0f - d;
    if (!(1.0f > e))
        e = 1.0f;
    float sp = (float)(*(float*)(v + 0x5a4) * 3.0);
    float t;
    if (1.0f < sp)
        t = 1.0f;
    else if (sp < 0.0f)
        t = 0.0f;
    else
        t = sp;
    float speed;
    if (v[0x5ac] & 2)
        speed = (float)(t * 0.3999999761581421 + 0.6000000238418579);
    else
        speed = (float)(g_bfb018 * t + 0.6000000238418579);
    speed = g_93c240 * e + speed;
    float vol = (float)(t * 3.0 - 3.0);
    if (VA(float, 0x234) < 0.0f)
        VA(float, 0x234) = speed;
    if (VA(float, 0x230) < 0.0f)
        VA(float, 0x230) = vol;
    float cur = VA(float, 0x234);
    if (cur < speed) {
        float n = (float)(cur + 0.019999999552965164);
        speed = n <= speed ? n : speed;
    } else {
        float n = (float)(cur - 0.019999999552965164);
        speed = n > speed ? n : speed;
    }
    cur = VA(float, 0x230);
    if (cur < vol) {
        float n = cur + 3.0f;
        vol = vol > n ? n : vol;
    } else {
        float n = cur - 3.0f;
        vol = vol <= n ? n : vol;
    }
    if (!(0.5f > g_d0d07c_505)) {
        UpdateBoatSound(2, VA(short, 0xe0), 0, 1.0f, -100.0f);
        UpdateBoatSound(3, 0x13, 0x1c, speed, (float)(vol + 6.0));
    } else {
        UpdateBoatSound(2, VA(short, 0xe0), 0, speed, vol);
        UpdateBoatSound(3, 0x13, 0x1c, 1.0f, -100.0f);
    }
    VA(float, 0x230) = vol;
    VA(float, 0x234) = speed;
}


extern float g_93c2a8; // 0x93c2a8
extern float g_93c2b0; // 0x93c2b0
extern float g_93c58c[]; // 0x93c58c (4-point curve)
extern float g_bfb02c; // 0xbfb02c

// the player's train brakes (engine twin loop, bank 0x28 sfx 0): by the pad's brake (accelerate when reversing)
// while moving, while +0x5b8 bit 3 and not +0x5b9 bit 0
// 0x50c650
void CAEVehicleAudioEntity::ProcessPlayerTrainBrakes(char* params) {
    CPad* pad = GetPad(0);
    char* v = VP(char*, 0x10);
    float sp = (v[0x5b9] & 1) ? 0.0f : *(float*)(v + 0x5a4);
    if (!(v[0x5b8] & 0x40))
        sp = -sp;
    float f = fabsf(sp);
    if (1.0f < f)
        f = 1.0f;
    if (f < 0.0)
        f = 0.0f;
    float g = 0.0f; // sic: left unset in the original when the vehicle's status (+0x36) is not 0
    if (((unsigned char)v[0x36] & 0xf8) == 0) {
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
    if ((v[0x5b9] & 1) || !(v[0x5b8] & 8)) {
        Func_5062c0(-1, 1.0f, -100.0f);
        return;
    }
    float speed = g_bfb02c * f + g_93c2b0;
    float k = GetPiecewiseLinear(f, 4, g_93c58c);
    float x = k * (float)(g / 255.0);
    if (x < -100.0) {
        Func_5062c0(-1, speed, -100.0f);
        return;
    }
    Func_5062c0(0, speed, (float)(AudioLog10(x) * 20.0 + g_93c2a8));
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

// ---- bulk pass (agent 3): the rest of the row
#include "AEUserTracks.h"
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
bool CAEVehicleAudioEntity::GetVolForPlayerEngineSound(char* params) {
    if (gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xde), 0x28) && VP(short, 0x22) <= 0
        && !VP(char, 0x39) && VP(float, 0x40) <= 5.0f && VP(char, 0x46))
        return false;
    return true;
}

// the gas / brake pedals (params +0x20 / +0x22, 0..255): the vehicle's own when scripts don't run,
// else the player's pad
// 0x500a70
void CAEVehicleAudioEntity::GetAccelAndBrake(char* params) {
    if (g_abaa48 == 1) {
        char* v = VP(char*, 0x10);
        float f = *(float*)(v + 0x49c) > 1.0f ? 1.0f : *(float*)(v + 0x49c);
        f = f < 0.0f ? 0.0f : (*(float*)(v + 0x49c) > 1.0f ? f : *(float*)(v + 0x49c));
        VP(short, 0x20) = (short)(f * 255.0);
        f = *(float*)(v + 0x4a0) > 1.0f ? 1.0f : *(float*)(v + 0x4a0);
        if (f < 0.0f)
            f = 0.0f;
        VP(short, 0x22) = (short)(f * 255.0);
        return;
    }
    CPed* player = (CPed*)gPlayerPedAudio;
    if (player && !VA(char, 0xa7) && player->m_pedState != 0x3f && player->IsAlive()) {
        CPad* pad = ((CPed*)gPlayerPedAudio)->GetPad();
        VP(short, 0x20) = pad->GetAccelerate();
        VP(short, 0x22) = pad->GetBrake();
        return;
    }
    VP(int, 0x20) = 0;
}

// the 5-point curve at 0x93c4e4 at x (as 0x501b40)
// 0x501640
float CAEVehicleAudioEntity::Func_501640(float x) {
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
// 0x5016e0 target: ?IsAccInhibitedForLowSpeed@CAEVehicleAudioEntity@@QAEMPADF@Z
__declspec(noinline) float CAEVehicleAudioEntity::IsAccInhibitedForLowSpeed(char* params, short kind) {
    float vol;
    switch (kind) {
    case 1:
        vol = VP(float, 0x3c) * g_bfb008 + g_93c010;
        break;
    case 2:
        if (VP(CEntity*, 0x10)->m_modelIndex == 0x1c9)
            vol = (float)(g_93bfdc - 30.0);
        else
            vol = VP(float, 0x2c) * g_bfafe8 + g_93bfdc;
        break;
    case 3:
        if (VA(char, 0xb0))
            vol = g_bfafe0;
        else
            vol = VA(float, 0xac) * g_bfaff8 + g_93bfec;
        break;
    case 4:
        if (VA(char, 0xb0))
            vol = g_bfafe0;
        else
            vol = (float)VA(unsigned char, 0xaa) * g_bfafdc + g_93bfc8;
        break;
    case 5: {
        float same = IsAccInhibitedForLowSpeed(params, 2);
        return same;
    }
    }
    char* v = (char*)m_Entity;
    if (v[0x42b] & 0x40)
        vol = vol - g_93bfa4;
    vol = VA(float, 0xa0) + vol;
    if (*(int*)(v + 0x4c8))
        vol = g_93bfa0 + vol;
    if (VA(char, 0x244) && !(VA(float, 0x248) > 1.0f) && !(VA(float, 0x248) < 0.0f))
        vol = g_93bfac * VA(float, 0x248) + vol;
    return vol;
}

// counts frames (+0x14c) up to 0x93c02c; then true (and restarts) once the gear sound's position
// passes +0x148 - 0x93c028
// 0x501830
bool CAEVehicleAudioEntity::Func_501830() {
    if (VA(short, 0x14c) < g_93c02c) {
        VA(short, 0x14c)++;
        return false;
    }
    if (VA(short, 0x148) < 0 || VA(short, 0x14a) < 0 || !VA(char*, 0x108))
        return false;
    if (VA(short, 0x148) <= *(short*)(VA(char*, 0x108) + 0x70) - g_93c028)
        return false;
    VA(short, 0x14c) = 0;
    return true;
}

// a volume from the entity's turn speed (+0x50), capped
// 0x501be0
float CAEVehicleAudioEntity::GetFlyingMetalVolume(CAEAudioEntity* e) {
    float* t = (float*)((char*)e + 0x50);
    float sq = t[0] * t[0] + t[1] * t[1] + t[2] * t[2];
    float v = 0.5625f > sq ? t[0] * t[0] + t[1] * t[1] + t[2] * t[2] : 0.5625f;
    v = (float)(v / 0.5625);
    if (v >= 1e-10)
        return (float)(AudioLog10(v) * 10.0);
    return -100.0f;
}

// event 0x5d (a flying component, obj): sfx 0xc of bank slot 0x13
// the sound request at +0x8 with the position passed by value (0x4fbd90 takes a CVector, not x, y, z)

// 0x503100
void CAEVehicleAudioEntity::AddAudioEvent_503100(int ev, CPhysical* obj) {
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13) || !gAudioHardware_bd6f60.IsSoundBankLoaded(0x27, 2)
        || ev != 0x5d)
        return;
    float base = (float)gFrontendVolumes_504[0x5d];
    if (!obj)
        return;
    float vol = GetFlyingMetalVolume((CAEAudioEntity*)obj);
    ((CAESound_503*)&SND)->Initialise(0x13, 0xc, this, *VehPos_504(obj), vol + base, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
    *(float*)((char*)&SND + 0x18) = 0.85f;
    *(short*)((char*)&SND + 0x56) = 0x84;
    SND.RegisterWithPhysicalEntity(obj);
    SND.m_Event = 0x5d;
    AESoundManager.RequestNewSound(&SND);
}

// the engine sound idx (1..5) started in its slot (+0xe8 + idx * 8): 1 / 2 from the vehicle's bank
// (+0xdc, slot +0xe0), 3..5 from bank +0xde in slot 0x28; -1 when the bank isn't loaded
// 0x503630
int CAEVehicleAudioEntity::Func_503630(short idx, float speed, float vol) {
    CAESound s;
    short slot = VA(short, 0xe0);
    if (slot == -1)
        return -1;
    int i = idx;
    switch (i - 1) {
    case 0:
    case 1:
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xdc), slot))
            return -1;
        break;
    case 2:
    case 3:
    case 4:
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xde), 0x28))
            return -1;
        break;
    }
    vol = VA(float, 0xd8) + vol;
    if (VA(CAESound*, 0xe8 + i * 8) && idx != 5)
        CancelVehicleEngineSound(idx);
    CVector* p;
    switch (i - 1) {
    case 0:
        p = VehPos_504(VEH);
        s.Initialise(VA(short, 0xe0), 0, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        s.m_Flags = 4;
        s.m_Volume = vol;
        s.m_Speed = speed;
        *(float*)((char*)&s + 0x18) = g_93bf90;
        break;
    case 1:
        p = VehPos_504(VEH);
        s.Initialise(VA(short, 0xe0), 1, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        s.m_Flags = 4;
        s.m_Volume = vol;
        s.m_Speed = speed;
        *(float*)((char*)&s + 0x18) = g_93bf8c;
        break;
    case 2:
        p = VehPos_504(VEH);
        s.Initialise(0x28, 1, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        s.m_Volume = vol;
        s.m_Speed = speed;
        *(float*)((char*)&s + 0x18) = g_93bf98;
        s.m_Flags = 4;
        break;
    case 3: {
        p = VehPos_504(VEH);
        s.Initialise(0x28, 0, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        s.m_Volume = vol;
        s.m_Speed = speed;
        VA(short, 0x14c) = 0;
        *(float*)((char*)&s + 0x18) = g_93bf94;
        s.m_Flags = 0x24;
        if (g_93c038 + VA(unsigned, 0x150) > gTimeMs_504) {
            float elapsed = (float)(gTimeMs_504 - VA(unsigned, 0x150));
            float dur = (float)g_93c038;
            float t = dur > elapsed ? elapsed : dur;
            t = 0.0f > t ? 0.0f : (elapsed < dur ? elapsed : dur);
            float r = 1.0f - t / dur;
            float x = (float)g_93c034 > (float)VA(short, 0x14e) * r ? (float)VA(short, 0x14e) * r : (float)g_93c034;
            float pos = 0.0f > x ? 0.0f : x;
            s.m_PlayTime = (short)pos;
            if (pos > 10.0f)
                VA(short, 0x14c) = g_93c02c + 1;
        }
        break;
    }
    case 4:
        p = VehPos_504(VEH);
        s.Initialise(0x28, 2, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        s.m_Volume = vol;
        s.m_Speed = speed;
        *(float*)((char*)&s + 0x18) = g_93bf9c;
        s.m_Flags = 4;
        break;
    }
    VA(CAESound*, 0xe8 + i * 8) = AESoundManager.RequestNewSound(&s);
    return 0;
}

// where the vehicle's sounds play: type 4 (+0x80) the component 0x93c0b8's position, else the vehicle's
// 0x505350
CVector* CAEVehicleAudioEntity::GetAircraftNearPosition(CVector* out) {
    if (VA(char, 0x80) == 4) {
        ((CVehicle*)m_Entity)->GetComponentWorldPosition(g_93c0b8, (int)out); // slot 25: a component's position
        return out;
    }
    *out = *VehPos_504(VEH);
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
float CAEVehicleAudioEntity::IsAccInhibited(char* params, short kind) {
    float wobble = 0.0f;
    bool reverse = -0.001f > VP(float, 0x1c);
    float tilt;
    if (VP(float, 0x28) > 0.0f) {
        if (g_93c0ac > VP(float, 0x28))
            tilt = -(VP(float, 0x28) / g_93c0ac * g_93c0a8);
        else
            tilt = -(g_93c0ac / g_93c0ac * g_93c0a8);
    } else {
        float x = g_93c0b0 < VP(float, 0x28) ? VP(float, 0x28) : g_93c0b0;
        tilt = x / g_93c0b0 * g_93c0a8;
    }
    if (reverse)
        tilt = -tilt;
    float r = VP(float, 0x24) / *(float*)(VP(char*, 0x14) + 0x10);
    tilt = (1.0f < r ? 1.0f : r) * tilt;
    if (VA(char, 0x80) == 1) {
        char* v = VP(char*, 0x10);
        wobble = (float)sin(*(float*)(v + 0x648));
        if (wobble < 0.0f)
            wobble = -wobble;
        wobble = wobble * g_93c0d8;
        if (v[0x614] & 0x20)
            wobble = g_93c0dc + wobble;
        wobble = (1.0f < r ? 1.0f : r) * wobble;
    }
    float speed;
    switch (kind) {
    case 1:
        if (VP(float, 0x40) <= 5.0f)
            speed = (float)(VP(float, 0x40) / 5.0 * g_93c018 + g_93c00c) * (tilt + 1.0f);
        else
            speed = (float)((VP(float, 0x40) - 5.0) / 5.0 * g_bfb00c + g_93c01c + g_93c00c) * (tilt + 1.0f);
        speed = (wobble + 1.0f) * speed;
        if (VP(short, 0x20) > (short)g_93bfb4)
            speed = ((float)(VP(short, 0x20) - g_bfafd0) / (float)g_bfafcc * g_93bfbc + 1.0f) * speed;
        break;
    case 2: {
        float c = Func_501640(VP(float, 0x2c));
        speed = (wobble + 1.0f) * (tilt + 1.0f) * (c * g_bfafe4 + g_93bfd4);
        if (VP(CEntity*, 0x10)->m_modelIndex == 0x1c9)
            speed = 1.0f;
        break;
    }
    case 3: {
        float b = VA(char, 0xb0) ? g_bfaffc : g_93bfe4;
        speed = (wobble + 1.0f) * (tilt + 1.0f)
              * (float)(VP(float, 0x40) / 5.0 * g_93c024 + VA(float, 0xac) * g_bfaff4 + b);
        if (VP(short, 0x20) > (short)g_93bfb4)
            speed = ((float)(VP(short, 0x20) - g_bfafd0) / (float)g_bfafcc * g_93bfbc + 1.0f) * speed;
        break;
    }
    case 4: {
        float b;
        if (!VA(char, 0xb0))
            b = (float)(VP(float, 0x40) / 5.0 * g_93c024 + g_93c564[VA(unsigned char, 0xaa)] + g_93bfc0);
        else
            b = (float)(VP(float, 0x40) / 5.0 * g_93c024 + g_93bfd0);
        speed = (wobble + 1.0f) * (tilt + 1.0f) * b;
        if (VP(short, 0x20) > (short)g_93bfb4)
            speed = ((float)(VP(short, 0x20) - g_bfafd0) / (float)g_bfafcc * g_93bfbc + 1.0f) * speed;
        break;
    }
    case 5:
        speed = (wobble + 1.0f) * (tilt + 1.0f) * (VP(float, 0x2c) * g_bfb000 + g_93bffc);
        break;
    }
    if (((char*)m_Entity)[0x42b] & 0x40)
        speed = g_93bfa8 * speed;
    if (VA(char, 0x244) && !(1.0f < VA(float, 0x248)) && !(0.0f > VA(float, 0x248)))
        return (VA(float, 0x248) * g_93bfb0 + 1.0f) * speed;
    return speed;
}

// a looped sound in engine slot idx (1..5 at the vehicle, 7 at (0, 1, 0)) started, else its volume
// and speed updated
// 0x505080
void CAEVehicleAudioEntity::PlayAircraftSound(short idx, short bankSlot, short sfx, float vol, float speed) {
    CAESound s;
    CVector up = { 0.0f, 1.0f, 0.0f };
    int i = idx;
    CAESound* cur = VA(CAESound*, 0xe8 + i * 8);
    if (cur) {
        cur->m_Volume = vol;
        VA(CAESound*, 0xe8 + i * 8)->m_Speed = speed;
        return;
    }
    CVector* p;
    switch (i) {
    case 1:
        p = VehPos_504(VEH);
        s.Initialise(bankSlot, sfx, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        *(float*)((char*)&s + 0x18) = 6.0f;
        break;
    case 2:
    case 4:
        p = VehPos_504(VEH);
        s.Initialise(bankSlot, sfx, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        *(float*)((char*)&s + 0x18) = 4.0f;
        break;
    case 3:
        p = VehPos_504(VEH);
        s.Initialise(bankSlot, sfx, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        *(float*)((char*)&s + 0x18) = 1.0f;
        *(float*)((char*)&s + 0x50) = 0.4f;
        break;
    case 5:
        p = VehPos_504(VEH);
        s.Initialise(bankSlot, sfx, this, *p, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        *(float*)((char*)&s + 0x18) = 4.5f;
        break;
    case 7:
        s.Initialise(bankSlot, sfx, this, up, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        *(float*)((char*)&s + 0x18) = 50.0f;
        break;
    }
    s.m_Volume = vol;
    s.m_Flags = 4;
    s.m_Speed = speed;
    VA(CAESound*, 0xe8 + i * 8) = AESoundManager.RequestNewSound(&s);
}

extern float g_bfafb4; // 0xbfafb4
extern float g_93c2d4; // 0x93c2d4
extern float g_93c2d8; // 0x93c2d8

// the vehicle's bank (+0xdc) in its slot (+0xe0): false (and a new slot asked for) when not loaded
// unless the slot still holds it; shared by the two per-frame engines below
static bool EngineBankReady_506(CAEVehicleAudioEntity* self, char* va) {
    short& slot = *(short*)(va + 0xe0);
    unsigned short bank = *(unsigned short*)(va + 0xdc);
    if (slot == -1) {
        slot = CAEVehicleAudioEntity::RequestBankSlot(bank);
        if (slot == -1)
            return false;
    }
    if (gAudioHardware_bd6f60.IsSoundBankLoaded(*(unsigned short*)(va + 0xdc), slot))
        return true;
    unsigned short i = (unsigned short)(slot - 7);
    if (i <= 9 && gVehBankSlots[(short)i].bank == *(short*)(va + 0xdc))
        return false;
    slot = CAEVehicleAudioEntity::RequestBankSlot(*(unsigned short*)(va + 0xdc));
    va[0xa9] = 0;
    return false;
}

// a helicopter-like engine (type +0x80 = 4..6?): one loop in slot 2, its volume from the rotor speed
// (+0x9c4) and its speed from the tilt (the matrix's z rows) and pedals, eased by 0.00533 a frame (+0x22c)
// 0x506430
void CAEVehicleAudioEntity::ProcessDummyRCPlane(char* params) {
    float pedal = 0.0f;
    if (!EngineBankReady_506(this, (char*)this))
        return;
    if (VA(char, 0xa8)) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        return;
    }
    float rotor = *(float*)(VP(char*, 0x10) + 0x9c4) / 0.3400000035762787;
    if (gPlayerPedAudio && VA(char, 0xa5))
        GetAccelAndBrake(params);
    else
        VP(int, 0x20) = 0;
    if (VP(short, 0x20) > 0)
        pedal = 0.1f;
    if (VP(short, 0x22) > 0)
        pedal = -0.05f;
    float* m = *(float**)(VP(char*, 0x10) + 0x14);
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
    if (0.0f > VA(float, 0x22c))
        VA(float, 0x22c) = speed;
    float lim;
    if (VA(float, 0x22c) > speed) {
        lim = (float)(VA(float, 0x22c) - 0.005333332344889641);
        if (lim > speed)
            speed = lim;
    } else {
        lim = (float)(VA(float, 0x22c) + 0.005333332344889641);
        if (lim < speed)
            speed = lim;
    }
    VA(float, 0x22c) = speed;
    PlayAircraftSound(2, VA(short, 0xe0), 0, vol, speed);
}

// as 0x506430 for the other engine: the rotor (+0x84c) / 0.22 and the nose-down tilt (1 - the at row's z)
// 0x5066d0
void CAEVehicleAudioEntity::ProcessDummyRCHeli(char* params) {
    float pedal = 0.0f;
    if (!EngineBankReady_506(this, (char*)this))
        return;
    if (VA(char, 0xa8)) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        return;
    }
    float rotor = *(float*)(VP(char*, 0x10) + 0x84c) / 0.2199999988079071;
    if (gPlayerPedAudio && VA(char, 0xa5))
        GetAccelAndBrake(params);
    else
        VP(int, 0x20) = 0;
    if (VP(short, 0x20) > 0)
        pedal = 0.1f;
    if (VP(short, 0x22) > 0)
        pedal = -0.05f;
    float* m = *(float**)(VP(char*, 0x10) + 0x14);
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
    if (0.0f > VA(float, 0x22c))
        VA(float, 0x22c) = speed;
    float lim;
    if (VA(float, 0x22c) > speed) {
        lim = (float)(VA(float, 0x22c) - 0.005333332344889641);
        if (lim > speed)
            speed = lim;
    } else {
        lim = (float)(VA(float, 0x22c) + 0.005333332344889641);
        if (lim < speed)
            speed = lim;
    }
    VA(float, 0x22c) = speed;
    PlayAircraftSound(2, VA(short, 0xe0), 0, vol, speed);
}


// ---- the vehicle audio entity's per-frame sounds (audioV); params: see CAEVehicleAudioEntity
#define VA(t, o) (*(t*)((char*)this + (o)))
#define VP(t, o) (*(t*)(params + (o)))
extern CVehBankSlot_500 gVehBankSlots[10]; // 0xbfaf64
extern unsigned gTimeMs;                    // 0xc0fd74
extern int gPlayerPedAudio;            // 0xbfaf54
extern int g_bfaf60;                            // 0xbfaf60
extern int g_bfaf50;                            // 0xbfaf50
extern float g_93bf3c; // 0x93bf3c
extern float g_93bf40; // 0x93bf40
extern float g_93bf44; // 0x93bf44
extern float g_93bf48; // 0x93bf48
extern float g_93bf4c; // 0x93bf4c
extern float g_93bf50; // 0x93bf50
extern CAudioEngine gAudio; // 0x93c998
static inline void Stop_507(CAESound*& s) {
    if (s) {
        s->SetFlags(4, 0);
        s->StopSound();
        s = 0;
    }
}

// stops everything and lets the vehicle go
// 0x507550
void CAEVehicleAudioEntity::Func_507550() {
    if (!VA(char, 0xa4))
        return;
    CAESound** p = &VA(CAESound*, 0xe8);
    for (int i = 12; i != 0; i--, p += 2)
        Stop_507(*p);
    Terminate_504060(-1, 1.0f, -100.0f);
    Func_5062c0(-1, 1.0f, -100.0f);
    if (VA(CAESound*, 0x158)) { Stop_507(VA(CAESound*, 0x158)); VA(short, 0x156) = -1; }
    if (VA(CAESound*, 0x160)) { Stop_507(VA(CAESound*, 0x160)); VA(short, 0x15c) = -1; }
    if (VA(CAESound*, 0x168)) { Stop_507(VA(CAESound*, 0x168)); VA(short, 0x164) = -1; }
    if (VA(CAESound*, 0x170)) { Stop_507(VA(CAESound*, 0x170)); VA(short, 0x16c) = -1; }
    for (int o = 0x178; o <= 0x180; o += 4)
        if (VA(CAESound*, o)) {
            VA(CAESound*, o)->StopSoundAndForget();
            VA(CAESound*, o) = 0;
        }
    if (VA(char, 0xa5) && (VA(char, 0x9b) == 0 || VA(char, 0x9b) == 2 || VA(char, 0x9b) == 3))
        gAudio.StopRadio((int)((char*)this + 0x80), 0);
    if (VA(short, 0xe0) != -1) {
        unsigned short i = VA(short, 0xe0) - 7;
        if (i < 10 && gVehBankSlots[(short)i].bank == VA(short, 0xdc)) {
            short u = gVehBankSlots[(short)i].users;
            gVehBankSlots[(short)i].users = u < 1 ? 0 : u - 1;
        }
        VA(short, 0xe0) = -1;
    }
    m_Entity = 0;
    VA(short, 0xdc) = -1;
    VA(short, 0xde) = -1;
    VA(char, 0xa9) = 0;
    if (VA(char, 0xa5)) {
        VA(char, 0xa5) = 0;
        gPlayerPedAudio = 0;
    } else {
        if (!VA(char, 0xa6))
            goto done;
        VA(char, 0xa6) = 0;
    }
    g_bfaf60 = 0;
    g_bfaf50 = 0;
done:
    VA(char, 0xa7) = 0;
    VA(char, 0xa4) = 0;
}

static inline void Set_508(CAESound* s, float speed, float vol) {
    if (s) {
        *(float*)((char*)s + 0x1c) = speed;
        *(float*)((char*)s + 0x14) = vol;
    }
}
static inline float Up_508(float v, float d) {
    v = v + d;
    return v < 1.0f ? v : 1.0f;
}

// the engine state machine (+0xa9: 0 off, 1 gas off, 2 gas on, 10): cross-fades engine slots 1 / 2
// 0x508400
void CAEVehicleAudioEntity::ProcessDummyStateTransition(short state, float a, char* params) {
    VA(unsigned, 0x144) = gTimeMs;
    char cur = VA(char, 0xa9);
    if (cur == 1) {
        if (state == 1) {
            VA(char, 0xa9) = 1;
            VA(float, 0x23c) = Up_508(VA(float, 0x23c), g_93bf40);
            float v = GetVolumeForDummyIdle(a, VA(float, 0x23c));
            float sp = GetFrequencyForDummyIdle(a, VA(float, 0x23c));
            Set_508(VA(CAESound*, 0xf8), sp, v + VA(float, 0xd8));
            VA(float, 0x240) = Up_508(VA(float, 0x240), g_93bf44);
            if (VA(float, 0x240) < 0.99) {
                float v2 = GetVolumeForDummyRev(a, VA(float, 0x240));
                float sp2 = GetFrequencyForDummyRev(a, VA(float, 0x240));
                Set_508(VA(CAESound*, 0xf0), sp2, v2 + VA(float, 0xd8));
                return;
            }
        } else if (state == 2) {
            VA(float, 0x240) = 0.0f;
            VA(char, 0xa9) = 2;
            float v = GetVolumeForDummyIdle(a, 0.0f);
            float sp = GetFrequencyForDummyIdle(a, VA(float, 0x240));
            Set_508(VA(CAESound*, 0xf8), sp, VA(float, 0xd8) + v);
            VA(float, 0x23c) = 0.0f;
            float v2 = GetVolumeForDummyRev(a, 0.0f);
            float sp2 = GetFrequencyForDummyRev(a, VA(float, 0x23c));
            StartVehicleEngineSound(1, sp2, v2);
            return;
        } else {
            VA(char, 0xa9) = 0;
            Stop_507(VA(CAESound*, 0xf8));
        }
        Stop_507(VA(CAESound*, 0xf0));
        return;
    }
    if (cur == 2) {
        if (state == 1) {
            VA(float, 0x240) = 0.0f;
            VA(char, 0xa9) = 1;
            float v = GetVolumeForDummyRev(a, 0.0f);
            float sp = GetFrequencyForDummyRev(a, VA(float, 0x240));
            Set_508(VA(CAESound*, 0xf0), sp, VA(float, 0xd8) + v);
            VA(float, 0x23c) = 0.0f;
            float v2 = GetVolumeForDummyIdle(a, 0.0f);
            float sp2 = GetFrequencyForDummyIdle(a, VA(float, 0x23c));
            StartVehicleEngineSound(2, sp2, v2);
            return;
        }
        if (state == 2) {
            VA(char, 0xa9) = 2;
            VA(float, 0x23c) = Up_508(VA(float, 0x23c), g_93bf48);
            float v = GetVolumeForDummyRev(a, VA(float, 0x23c));
            float sp = GetFrequencyForDummyRev(a, VA(float, 0x23c));
            Func_5010c0(1, sp, v);
            VA(float, 0x240) = Up_508(VA(float, 0x240), g_93bf3c);
            float f = VA(float, 0x240);
            if (f < 0.99) {
                if (0.65 < f && f < 0.75f)
                    VP(char*, 0x10)[0x42b] |= 0x20;
                float v2 = GetVolumeForDummyIdle(a, VA(float, 0x240));
                float sp2 = GetFrequencyForDummyIdle(a, VA(float, 0x240));
                Func_5010c0(2, sp2, v2);
                return;
            }
            CancelVehicleEngineSound(2);
            return;
        }
        VA(char, 0xa9) = 0;
        CancelVehicleEngineSound(1);
        CancelVehicleEngineSound(2);
        return;
    }
    if (cur == 0 || cur == 10) {
        if (state == 1) {
            if (cur == 0)
                Func_501ec0(0x67, 0.0f);
            VA(float, 0x240) = 1.0f;
            VA(float, 0x23c) = 1.0f;
            VA(char, 0xa9) = 1;
            float v = GetVolumeForDummyIdle(a, 1.0f);
            float sp = GetFrequencyForDummyIdle(a, 1.0f);
            StartVehicleEngineSound(2, sp, v);
            return;
        }
        if (state == 2) {
            if (cur == 0)
                Func_501ec0(0x67, 0.0f);
            VA(float, 0x240) = 1.0f;
            VA(float, 0x23c) = 1.0f;
            VA(char, 0xa9) = 2;
            float v = GetVolumeForDummyRev(a, 1.0f);
            float sp = GetFrequencyForDummyRev(a, 1.0f);
            StartVehicleEngineSound(1, sp, v);
            return;
        }
    }
    VA(char, 0xa9) = 0;
}

// the horn and sirens
// 0x50be90
void CAEVehicleAudioEntity::ProcessVehicleSirenAlarmHorn(char* params) {
    char horn = 0, siren = 0, siren2 = 0;
    GetSirenState(&siren, &siren2, params);
    unsigned now = gTimeMs;
    if (!siren) {
        char* v = VP(char*, 0x10);
        short h = *(short*)(v + 0x45c);
        if (h == 0 || h == -1 || ((unsigned char)v[0x36] & 0xf8) == 0x28)
            Func_501c80(&horn, params);
        else {
            if (*(unsigned*)(v + 0x514) < gTimeMs)
                *(unsigned*)(v + 0x514) = gTimeMs + 0x2ee;
            horn = *(unsigned*)(VP(char*, 0x10) + 0x514) < now + 0x177;
        }
    }
    PlayHornOrSiren(horn, siren, siren2, params);
    VA(char, 0xbe) = horn;
    VA(char, 0xbf) = siren;
    VA(char, 0xc0) = siren2;
}

// the engine of an ordinary car: picks the state for 0x508400 from the gas pedal
// 0x50d070
void CAEVehicleAudioEntity::ProcessDummyVehicleEngine(char* params) {
    if (VA(short, 0xe0) == -1) {
        short s = RequestBankSlot(VA(short, 0xdc));
        VA(short, 0xe0) = s;
        if (s == -1)
            return;
    }
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xdc), VA(short, 0xe0))) {
        unsigned short i = VA(short, 0xe0) - 7;
        if (i < 10 && gVehBankSlots[(short)i].bank == VA(short, 0xdc))
            return;
        VA(short, 0xe0) = RequestBankSlot(VA(short, 0xdc));
        VA(char, 0xa9) = 0;
        return;
    }
    float gas;
    short state;
    if (!(VP(char*, 0x10)[0x428] & 0x10)) {
        gas = 0.0f;
        state = 0;
    } else {
        if (!VP(char*, 0x14))
            gas = 0.0f;
        else {
            float f = fabsf(VP(float, 0x1c) / *(float*)(VP(char*, 0x14) + 0x58));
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
        switch (VA(char, 0xa9)) {
        case 0:
        case 1:
        case 10:
            lim = g_93bf4c;
            break;
        case 2:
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

void __stdcall UpdateGasPedalAudio(char* vehicle, int type); // 0x501890
void* FindVehicleOfPlayer(); // 0x4e4470 (the player's vehicle)

// builds the per-frame params block and runs the sounds of the vehicle's audio type (+0x80)
// 0x50da40
void CAEVehicleAudioEntity::ProcessVehicle(CVehicle* veh) {
    char params[0x4c]; // the original frame: callees write up to +0x4b (0x507948: +0x46, +0x47, +0x48)
    char* v = (char*)veh;
    *(int*)(params + 0x24) = 0;
    *(int*)(params + 0x2c) = 0;
    *(int*)(params + 0x34) = 0;
    *(int*)(params + 0x3c) = 0;
    *(int*)(params + 0x40) = 0;
    *(int*)(params + 0x0c) = 0;
    params[8] = 0;
    *(int*)(params + 0x28) = 0;
    *(int*)(params + 0x30) = 0;
    *(short*)(params + 0x38) = 0;
    VP(char*, 0x10) = v;
    VP(char*, 0x14) = *(char**)(v + 900) ? *(char**)(v + 900) + 0x2c : 0;
    VP(int, 0x18) = *(short*)(v + 0x22) - 400;
    if (((unsigned char)v[0x36] & 0xf8) == 0x10)
        VP(float, 0x1c) = (float)(*(float*)(v + 0x3c8) / 50.0);
    else {
        char* m = *(char**)(v + 0x14);
        VP(float, 0x1c) = *(float*)(v + 0x4c) * *(float*)(m + 0x18) + *(float*)(v + 0x44) * *(float*)(m + 0x10)
                          + *(float*)(v + 0x48) * *(float*)(m + 0x14);
    }
    VP(int, 4) = *(int*)(v + 0x590);
    VP(int, 0) = *(int*)(v + 0x594);
#define NOT_WRECK (((unsigned char)VP(char*, 0x10)[0x36] & 0xf8) != 0x10)
    switch (VA(char, 0x80)) {
    case 0:
        UpdateGasPedalAudio(v, VP(int, 4));
        if (VA(char, 0xa8) != 1) {
            ProcessVehicleRoadNoise(params);
            if (VA(char, 0xa5))
                ProcessReverseGear(params);
            if (NOT_WRECK)
                ProcessVehicleSkidding(params);
            if (NOT_WRECK)
                ProcessVehicleFlatTyre(params);
            ProcessVehicleSirenAlarmHorn(params);
            if (!VA(char, 0xa5))
                ProcessDummyVehicleEngine(params);
            else
                ProcessPlayerVehicleEngine(params);
            if (NOT_WRECK)
                ProcessEngineDamage(params);
            ProcessRainOnVehicle(params);
            if (*(int*)(VP(char*, 0x10) + 0x590) == 0)
                ProcessPlayerCombine(params);
            ProcessMovingParts(params);
            if (*(short*)(VP(char*, 0x10) + 0x22) == 0x214)
                ProcessNitro(params);
            *(float*)(v + 0x8b0) = VP(float, 0x1c);
        }
        break;
    case 1:
        if (VA(char, 0xa8) != 1) {
            UpdateGasPedalAudio(v, VP(int, 4));
            ProcessVehicleRoadNoise(params);
            if (NOT_WRECK)
                ProcessVehicleSkidding(params);
            ProcessVehicleSirenAlarmHorn(params);
            if (!VA(char, 0xa5))
                ProcessDummyVehicleEngine(params);
            else
                ProcessPlayerVehicleEngine(params);
            if (NOT_WRECK)
                ProcessEngineDamage(params);
            if (NOT_WRECK)
                ProcessVehicleFlatTyre(params);
            ProcessRainOnVehicle(params);
            *(float*)(v + 0x7b8) = VP(float, 0x1c);
        }
        break;
    case 2:
        if (VA(char, 0xa8) != 1) {
            UpdateGasPedalAudio(v, VP(int, 4));
            ProcessVehicleSkidding(params);
            ProcessVehicleSirenAlarmHorn(params);
            if (VA(char, 0xa5))
                ProcessPlayerBicycle(params);
            else
                ProcessDummyBicycle(params);
            *(float*)(v + 0x7b8) = VP(float, 0x1c);
        }
        break;
    case 3:
        ProcessBoatEngine(params);
        ProcessRainOnVehicle(params);
        ProcessBoatMovingOverWater(params);
        break;
    case 4:
        UpdateGasPedalAudio(v, VP(int, 4));
        ProcessAircraft(params);
        ProcessRainOnVehicle(params);
        break;
    case 5:
        UpdateGasPedalAudio(v, VP(int, 4));
        ProcessAircraft(params);
        ProcessRainOnVehicle(params);
        ProcessMovingParts(params);
        break;
    case 6:
        ProcessAircraft(params);
        ProcessRainOnVehicle(params);
        ProcessBoatMovingOverWater(params);
        break;
    case 8:
        ProcessTrainTrackSound(params);
        ProcessDummyTrainEngine(params);
        if (VA(char, 0xa5))
            ProcessPlayerTrainBrakes(params);
        break;
    case 9:
        ProcessSpecialVehicle(params);
        break;
    }
#undef NOT_WRECK
}

// the per-frame service: player / driver bookkeeping (+0xa5 the player's vehicle, +0xa6 a ped's),
// the wreck state (+0xa8), then the sounds
// 0x50de40
void CAEVehicleAudioEntity::Func_50de40() {
    if (!VA(char, 0xa4))
        return;
    char* veh = (char*)m_Entity;
    if (VA(char, 0xa5) && gPlayerPedAudio && !VA(char, 0xa7)
        && (*(int*)((char*)gPlayerPedAudio + 0x530) == 0x3f || !((CPed*)gPlayerPedAudio)->IsAlive()))
        PlayerAboutToExitVehicleAsDriver();
    bool wreck = (((unsigned char*)m_Entity)[0x36] & 0xf8) == 0x28;
    if (wreck && !VA(char, 0xa8))
        JustWreckedVehicle();
    VA(char, 0xa8) = wreck;
    char player = *(CPed**)(veh + 0x460) && (*(CPed**)(veh + 0x460))->IsPlayer();
    bool notCur = FindVehicleOfPlayer() != m_Entity;
    char other = !notCur && !player;
    if (player) {
        if (!VA(char, 0xa5)) {
            JustGotInVehicleAsDriver();
            if (!VA(char, 0xa6))
                TurnOnRadioForVehicle();
        }
    } else {
        if (VA(char, 0xa5))
            JustGotOutOfVehicleAsDriver();
        if (other && !VA(char, 0xa6) && !VA(char, 0xa5))
            TurnOnRadioForVehicle();
        else if (notCur && (VA(char, 0xa5) || VA(char, 0xa6)))
            TurnOffRadioForVehicle();
    }
    VA(char, 0xa5) = player;
    VA(char, 0xa6) = other;
    ProcessVehicle((CVehicle*)m_Entity);
}

// ---- bulk pass (agent 3): the rest of the row
#include "Camera.h"
#include "Entity.h"
#include "Matrix.h"
float AudioLog10(float a); // 0x4e44b0 (linear to dB)
extern CAEAudioHardware_aes gAudioHardware_bd6f60; // 0xbd6f60

// a vehicle's alarm-like loop (+0x428 bit 4): bank slot 0x13 sfx 0x11 in engine slot 3, louder with
// +0x5a4; everything stops when the bit is clear
// 0x50b3e0
void CAEVehicleAudioEntity::Func_50b3e0(char* params) {
    CCamMatrix unused; // sic: an unused local matrix (its dtor runs)
    if (!(VP(char*, 0x10)[0x428] & 0x10)) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
    } else if (gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13)) {
        float f = *(float*)(VP(char*, 0x10) + 0x5a4) / 0.2199999988079071;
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
static bool EngineBankReady_50c(char* va) {
    short& slot = *(short*)(va + 0xe0);
    if (slot == -1) {
        slot = CAEVehicleAudioEntity::RequestBankSlot(*(unsigned short*)(va + 0xdc));
        if (slot == -1)
            return false;
    }
    if (gAudioHardware_bd6f60.IsSoundBankLoaded(*(unsigned short*)(va + 0xdc), slot))
        return true;
    unsigned short i = (unsigned short)(slot - 7);
    if (i <= 9 && gVehBankSlots[(short)i].bank == *(short*)(va + 0xdc))
        return false;
    slot = CAEVehicleAudioEntity::RequestBankSlot(*(unsigned short*)(va + 0xdc));
    va[0xa9] = 0;
    return false;
}

// a simple engine (a boat-like type): one loop in slot 2 whose volume / pitch follow the speed
// along the transmission's top speed (+0x58)
// 0x50c9b0
void CAEVehicleAudioEntity::ProcessDummyRCCar(char* params) {
    if (!EngineBankReady_50c((char*)this))
        return;
    if (VA(char, 0xa8)) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        return;
    }
    float x = (float)fabs(VP(float, 0x1c) / *(float*)(VP(char*, 0x14) + 0x58));
    float c = 1.0f < x ? 1.0f : x;
    x = c >= 0.0 ? (1.0f < x ? 1.0f : x) : 0.0f;
    float vol = GetPiecewiseLinear(x, 4, g_93c424);
    float speed = GetPiecewiseLinear(x, 4, g_93c2f8);
    UpdateGenericVehicleSound(2, VA(short, 0xe0), VA(short, 0xdc), 0, speed, vol, 1.0f);
}

static inline CVector* VehPos_50b(CEntity* v) {
    return v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement;
}
#define VEH_50b ((CEntity*)m_Entity)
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
void CAEVehicleAudioEntity::ProcessGenericJet(bool on, char* params, float rev, float gas, float brake, float extraVol,
                                        float speedMul) {
    CCamMatrix cam;
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13))
        return;
    float base1, base2, base3, vol4;
    switch (VP(CEntity*, 0x10)->m_modelIndex) {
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
        CVector* vp = VehPos_50b(VEH_50b);
        float dx = vp->x - cp->x, dy = vp->y - cp->y, dz = vp->z - cp->z;
        CVector d = { dx, dy, dz };
        d.Normalise();
        float* m = *(float**)(VP(char*, 0x10) + 0x14);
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
        VA(float, 0x230) = 0.0f < gas ? base3 : (float)(VA(float, 0x230) - 1.0);
        float v3 = (float)(AudioLog10(rev) * 20.0 + VA(float, 0x230));
        float speed = (float)(fz * 0.15000000596046448 + 1.0 + rz * 0.1000000014901161 + pedals) * speedMul;
        if (0.0f > VA(float, 0x22c))
            VA(float, 0x22c) = speed;
        float lim;
        if (VA(float, 0x22c) > speed) {
            lim = (float)(VA(float, 0x22c) - 0.005333332344889641);
            if (lim > speed)
                speed = lim;
        } else {
            lim = (float)(VA(float, 0x22c) + 0.005333332344889641);
            if (lim < speed)
                speed = lim;
        }
        VA(float, 0x22c) = speed;
        PlayAircraftSound(2, 0x13, 10, v1, speed);
        PlayAircraftSound(4, 0x13, 0xb, v2, speed);
        PlayAircraftSound(5, 0x13, 0x1a, v3 + extraVol, 1.0f);
        PlayAircraftSound(7, 0x13, 0xe, vol4, 1.0f);
    }
}

// the plane engine: the pedals (0..255) and the propeller speed (+0x9c4) drive 0x50b510
// 0x50d550
void CAEVehicleAudioEntity::ProcessDummyJet(char* params) {
    char* v = VP(char*, 0x10);
    bool prop = v[0x424] >= 0;
    short gas = (short)(*(float*)(v + 0x49c) * 255.0);
    short brake = (short)(*(float*)(v + 0x4a0) * 255.0);
    short m = gas > brake ? gas : brake;
    float x = (float)(m / 255.0);
    float c = 1.0f < x ? 1.0f : x;
    x = c >= 0.0 ? (1.0f < x ? 1.0f : x) : 0.0f;
    float f = prop ? (float)(x * 0.30000001192092896 + 0.699999988079071) : (float)(*(float*)(v + 0x9c4) / 0.3400000035762787);
    if (f > 1.0f)
        f = 1.0f;
    float rev = f >= 0.2000000029802322 ? (float)((f - 0.2000000029802322) / 0.800000011920929) : 0.0f;
    ProcessGenericJet((v[0x428] & 0x10) || prop, params, rev, (float)(gas / 255.0), (float)(brake / 255.0), 0.0f, 1.0f);
}

extern float g_93c344[]; // 0x93c344 (4 points: volume by speed)
extern float g_bfb040;   // 0xbfb040
extern float g_93c33c;   // 0x93c33c
extern float g_93c338;   // 0x93c338

// a slot-1 loop (the bank's sfx 0) for a moving vehicle (+0x428 bit 4) by its speed along the top
// speed; silent when parked (status 4 << 3) or slower than 0.05
// 0x50ce50
void CAEVehicleAudioEntity::ProcessDummyGolfCart(char* params) {
    if (!EngineBankReady_50c((char*)this))
        return;
    if (!(VP(char*, 0x10)[0x428] & 0x10) || VA(char, 0xa8)) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        return;
    }
    float x = 0.0f;
    if (VP(char*, 0x14)) {
        float a = (float)fabs(VP(float, 0x1c) / *(float*)(VP(char*, 0x14) + 0x58));
        float c = 1.0f < a ? 1.0f : a;
        if (c >= 0.0)
            x = 1.0f < a ? 1.0f : a;
    }
    if ((((CEntity*)m_Entity)->m_typeStatus & 0xf8) == 0x20)
        x = 0.0f;
    if (x < 0.05) {
        Stop_507(VA(CAESound*, 0xf0));
        return;
    }
    float v = AudioLog10(GetPiecewiseLinear(x, 4, g_93c344));
    UpdateGenericVehicleSound(1, VA(short, 0xe0), VA(short, 0xdc), 0, g_bfb040 * x + g_93c33c, (float)(v * 20.0 + g_93c338), 2.0f);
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
void CAEVehicleAudioEntity::ProcessDummyHovercraft(char* params) {
    CPad* pad = GetPad(0);
    if (!EngineBankReady_50c((char*)this))
        return;
    char* v = VP(char*, 0x10);
    if (!(v[0x428] & 0x10) || VA(char, 0xa8)) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        return;
    }
    float t = (float)(*(float*)(v + 0x988) / 1.5);
    float turn = (float)fabs(t);
    turn = 1.0f < turn ? 1.0f : (0.0f > turn ? 0.0f : turn);
    float pedal = 0.0f; // sic: uninitialised in the original (the dead vehicle pointer's slot)
    short gas, brake;
    if ((((CEntity*)v)->m_typeStatus & 0xf8) == 0) {
        if (0.001f > VP(float, 0x1c)) {
            gas = pad->GetAccelerate();
            gas = gas - pad->GetBrake();
            brake = 0;
        } else {
            brake = pad->GetBrake();
            gas = pad->GetAccelerate();
        }
    } else {
        gas = brake = (short)(int)params; // sic: both read the argument slot's low word
    }
    if (gas > 0)
        pedal = 0.1f;
    if (brake > 0)
        pedal = -0.05f;
    float r = (float)(*(float*)(v + 0x9c4) / 0.3400000035762787);
    r = 1.0f < r ? 1.0f : (0.0f > r ? 0.0f : r);
    float vol = g_bfb034 * r + g_93c318;
    float speed = g_93c328 * turn + r * g_bfb038 + g_93c320 + pedal;
    if (0.0f > VA(float, 0x22c))
        VA(float, 0x22c) = speed;
    float lim;
    if (VA(float, 0x22c) > speed) {
        lim = (float)(VA(float, 0x22c) - 0.005333332344889641);
        if (lim > speed)
            speed = lim;
    } else {
        lim = (float)(VA(float, 0x22c) + 0.005333332344889641);
        if (lim < speed)
            speed = lim;
    }
    VA(float, 0x22c) = speed;
    UpdateGenericVehicleSound(1, VA(short, 0xe0), VA(short, 0xdc), 0, speed, vol, 3.5f);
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
void CAEVehicleAudioEntity::ProcessPlayerJet(char* params) {
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13))
        return;
    bool prop = VP(char*, 0x10)[0x424] >= 0;
    if (prop)
        VP(int, 0x20) = 0;
    else
        GetAccelAndBrake(params);
    short m = VP(short, 0x20) > VP(short, 0x22) ? VP(short, 0x20) : VP(short, 0x22);
    float x = (float)(m / 255.0);
    float c = 1.0f < x ? 1.0f : x;
    x = c >= 0.0 ? (1.0f < x ? 1.0f : x) : 0.0f;
    float f = prop ? (float)(x * 0.30000001192092896 + 0.699999988079071)
                   : (float)(*(float*)(VP(char*, 0x10) + 0x9c4) / 0.3400000035762787);
    if (f > 1.0f)
        f = 1.0f;
    float rev = f >= 0.2000000029802322 ? (float)((f - 0.2000000029802322) / 0.800000011920929) : 0.0f;
    rev = 0.2 < rev ? rev : 0.2;
    if (VA(short, 0x7c))
        VA(short, 0xb4) = g_93c130;
    float h = *(float*)(VP(char*, 0x10) + 0x4c0);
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
    if (gTimeMs > VA(unsigned, 0xb8)) {
        int lo, hi;
        if (VA(char, 0xbc)) {
            VA(char, 0xbc) = 0;
            if (RandomBool(g_93c134)) { lo = g_93c110; hi = g_93c114; }
            else { lo = g_93c118; hi = g_93c11c; }
        } else {
            VA(char, 0xbc) = 1;
            if (RandomBool(g_93c138)) { lo = g_93c120; hi = g_93c124; }
            else { lo = g_93c128; hi = g_93c12c; }
        }
        unsigned now = gTimeMs;
        VA(unsigned, 0xb8) = RandomTrackIndex(lo, hi) + now;
    }
    {
        int n = VA(short, 0xb4) - 1;
        VA(short, 0xb4) = n < 0 ? 0 : n;
    }
    if (!VA(char, 0xbc))
        extraVol = 0.0f;
play:
    ProcessGenericJet((VP(char*, 0x10)[0x428] >> 4) & 1, params, rev, (float)(VP(short, 0x20) / 255.0),
                (float)(VP(short, 0x22) / 255.0), extraVol, speedMul);
}

extern float g_93c16c[]; // 0x93c16c (3 points: rev by rotor speed)
extern float g_93c13c;   // 0x93c13c
extern float g_93c140;   // 0x93c140

// the plane-with-sputter engine on bank 0x28 (+0xde in slot 0x28) and bank slot 0x13: front / back loops
// (slots 2 / 4), the rev loop (3) and a distant drone (1) by the camera's distance; the sputter as 0x50d220
// 0x508d40
void CAEVehicleAudioEntity::Func_508d40(char* params) {
    CCamMatrix cam;
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xde), 0x28)
        || !gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13))
        return;
    char* v = VP(char*, 0x10);
    if (!(v[0x428] & 0x10)) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        return;
    }
    float x = (float)(*(float*)(v + 0x9c4) / 0.3400000035762787);
    float c = 1.0f < x ? 1.0f : x;
    x = c >= 0.0 ? (1.0f < x ? 1.0f : x) : 0.0f;
    float rev = GetPiecewiseLinear(x, 3, g_93c16c);
    GetAccelAndBrake(params);
    cam.Func_5b1e10(&gCamMatrix_bfcdbc);
    CVector* cp = gCamMatrix ? (CVector*)(gCamMatrix + 0x30) : &gCamPos;
    CVector* vp = VehPos_50b(VEH_50b);
    float dx = vp->x - cp->x, dy = vp->y - cp->y, dz = vp->z - cp->z;
    CVector d = { dx, dy, dz };
    d.Normalise();
    float* m = *(float**)(VP(char*, 0x10) + 0x14);
    float side = m[4] * d.x + m[5] * d.y + m[6] * d.z;
    float fz = (float)((m[4] * 0.0f + m[5] * 0.0f + m[6]) * -1.0);
    float rz = m[0] * 0.0f + m[1] * 0.0f + m[2];
    if (rz < 0.0f)
        rz = (float)(rz * -1.0);
    short gas = VP(short, 0x20), brake = VP(short, 0x22);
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
    if (VA(short, 0x7c))
        VA(short, 0xb4) = g_93c130;
    float speedMul = 1.0f, extraVol;
    if (VA(short, 0xb4) >= 1 && !v[0x960]) {
        speedMul = g_93c13c;
        extraVol = g_93c140;
    } else {
        float h = *(float*)(VP(char*, 0x10) + 0x4c0);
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
    if (gTimeMs > VA(unsigned, 0xb8)) {
        int lo, hi;
        if (VA(char, 0xbc)) {
            VA(char, 0xbc) = 0;
            if (RandomBool(g_93c134)) { lo = g_93c110; hi = g_93c114; }
            else { lo = g_93c118; hi = g_93c11c; }
        } else {
            VA(char, 0xbc) = 1;
            if (RandomBool(g_93c138)) { lo = g_93c120; hi = g_93c124; }
            else { lo = g_93c128; hi = g_93c12c; }
        }
        unsigned now = gTimeMs;
        VA(unsigned, 0xb8) = RandomTrackIndex(lo, hi) + now;
    }
    {
        int n = VA(short, 0xb4) - 1;
        VA(short, 0xb4) = n < 0 ? 0 : n;
    }
    if (!VA(char, 0xbc)) {
off:
        extraVol = 0.0f;
    }
    float speed = (float)(fz * 0.15000000596046448 + 1.0 + rz * 0.1000000014901161
                          + ((float)(gas / 255.0) * 0.1000000014901161 + 0.0f - (float)(brake / 255.0) * 0.05000000074505806))
                * speedMul;
    if (0.0f > VA(float, 0x22c))
        VA(float, 0x22c) = speed;
    float lim;
    if (VA(float, 0x22c) > speed) {
        lim = (float)(VA(float, 0x22c) - 0.005333332344889641);
        if (lim > speed)
            speed = lim;
    } else {
        lim = (float)(VA(float, 0x22c) + 0.005333332344889641);
        if (lim < speed)
            speed = lim;
    }
    VA(float, 0x22c) = speed;
    PlayAircraftSound(2, 0x28, 0, extraVol + v1, speed);
    PlayAircraftSound(4, 0x28, 1, extraVol + v2, speed);
    PlayAircraftSound(3, 0x13, 0x11, extraVol + v3, 1.0f);
    PlayAircraftSound(1, 0x13, 0x10, extraVol + v4, 1.0f);
}

// the sputter timer of the plane engines (inlined in each of them): +0xbc flips when +0xb8 passes,
// the next switch after a random time from the on / off ranges; +0xb4 counts down
static void Sputter_509(char* va) {
    if (gTimeMs > *(unsigned*)(va + 0xb8)) {
        int lo, hi;
        if (va[0xbc]) {
            va[0xbc] = 0;
            if (RandomBool(g_93c134)) { lo = g_93c110; hi = g_93c114; }
            else { lo = g_93c118; hi = g_93c11c; }
        } else {
            va[0xbc] = 1;
            if (RandomBool(g_93c138)) { lo = g_93c120; hi = g_93c124; }
            else { lo = g_93c128; hi = g_93c12c; }
        }
        unsigned now = gTimeMs;
        *(unsigned*)(va + 0xb8) = RandomTrackIndex(lo, hi) + now;
    }
    int n = *(short*)(va + 0xb4) - 1;
    *(short*)(va + 0xb4) = n < 0 ? 0 : n;
}

// speed eased toward by at most 0.00533 a frame (cur < 0: jumps there), inlined in each engine
static float Ease_509(float& cur, float speed) {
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
void CAEVehicleAudioEntity::Func_5093f0(char* params) {
    CCamMatrix cam;
    float pedal = 0.0f;
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13)
        || !gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xde), 0x28))
        return;
    char* v = VP(char*, 0x10);
    bool prop = v[0x424] >= 0;
    if (!(v[0x428] & 0x10) && !prop) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        return;
    }
    short gas = (short)(*(float*)(v + 0x49c) * 255.0);
    VP(short, 0x20) = gas;
    short brake = (short)(*(float*)(v + 0x4a0) * 255.0);
    VP(short, 0x22) = brake;
    short m = gas > brake ? gas : brake;
    float x = (float)(m / 255.0);
    float c = 1.0f < x ? 1.0f : x;
    x = 0.0f <= c ? (1.0f < x ? 1.0f : x) : 0.0f;
    float f = prop ? (float)(x * 0.30000001192092896 + 0.699999988079071) : (float)(*(float*)(v + 0x9c4) / 0.3400000035762787);
    c = 1.0f < f ? 1.0f : f;
    f = 0.0f <= c ? (1.0f < f ? 1.0f : f) : 0.0f;
    float rev = GetPiecewiseLinear(f, 3, g_93c16c);
    cam.Func_5b1e10(&gCamMatrix_bfcdbc);
    CVector* cp = gCamMatrix ? (CVector*)(gCamMatrix + 0x30) : &gCamPos;
    CVector* vp = VehPos_50b(VEH_50b);
    float dx = vp->x - cp->x, dy = vp->y - cp->y, dz = vp->z - cp->z;
    CVector d = { dx, dy, dz };
    d.Normalise();
    float* mt = *(float**)(VP(char*, 0x10) + 0x14);
    float side = mt[4] * d.x + mt[5] * d.y + mt[6] * d.z;
    float fz = (float)((mt[4] * 0.0f + mt[5] * 0.0f + mt[6]) * -1.0);
    float rz = mt[0] * 0.0f + mt[1] * 0.0f + mt[2];
    if (rz < 0.0f)
        rz = (float)(rz * -1.0);
    float back = (float)((side + 1.0f) * 0.5);
    if (VP(short, 0x20) > 0)
        pedal = (float)(0.1000000014901161 + 0.0f);
    if (VP(short, 0x22) > 0)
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
    if (VA(short, 0x7c))
        VA(short, 0xb4) = g_93c130;
    float speedMul = 1.0f, extraVol;
    float h = *(float*)(VP(char*, 0x10) + 0x4c0);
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
    Sputter_509((char*)this);
    if (!VA(char, 0xbc)) {
off:
        extraVol = 0.0f;
    }
    float speed = Ease_509(VA(float, 0x22c),
                           (float)(fz * 0.15000000596046448 + 1.0 + rz * 0.1000000014901161 + pedal) * speedMul);
    PlayAircraftSound(2, 0x28, 0, extraVol + v1, speed);
    PlayAircraftSound(4, 0x28, 1, extraVol + v2, speed);
    PlayAircraftSound(3, 0x13, 0x11, extraVol + v3, 1.0f);
    PlayAircraftSound(1, 0x13, 0x10, extraVol + v4, 1.0f);
}

// the camera's distance to the vehicle (inlined in the plane engines)
static float CamDist_509(CEntity* veh) {
    CVector* cp = gCamMatrix ? (CVector*)(gCamMatrix + 0x30) : &gCamPos;
    CVector* vp = VehPos_50b(veh);
    float dx = vp->x - cp->x, dy = vp->y - cp->y, dz = vp->z - cp->z;
    return (float)sqrt(dx * dx + dy * dy + dz * dz);
}

// the vehicle's own engine bank for a plane: a loop (sfx 1) in slot 2 eased by the tilt, the distant
// drone (sfx 0) in slot 1 by the camera's distance
// 0x509b30
void CAEVehicleAudioEntity::Func_509b30(char* params) {
    CCamMatrix unused; // sic: an unused local matrix (its dtor runs)
    if (VA(short, 0xdc) == -1 || !EngineBankReady_50c((char*)this)
        || !gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13))
        return;
    char* v = VP(char*, 0x10);
    bool prop = v[0x424] >= 0;
    if (!(v[0x428] & 0x10) && !prop) {
        for (short i = 0; i < 12; i++)
            CancelVehicleEngineSound(i);
        return;
    }
    short gas = (short)(*(float*)(v + 0x49c) * 255.0);
    short brake = (short)(*(float*)(v + 0x4a0) * 255.0);
    short m = gas > brake ? gas : brake;
    float x = (float)(m / 255.0);
    float c = 1.0f < x ? 1.0f : x;
    x = 0.0f <= c ? (1.0f < x ? 1.0f : x) : 0.0f;
    float f = prop ? (float)(x * 0.30000001192092896 + 0.699999988079071) : (float)(*(float*)(v + 0x9c4) / 0.3400000035762787);
    c = 1.0f < f ? 1.0f : f;
    f = 0.0f <= c ? (1.0f < f ? 1.0f : f) : 0.0f;
    float rev = GetPiecewiseLinear(f, 3, g_93c16c);
    float* mt = *(float**)(VP(char*, 0x10) + 0x14);
    float rz = mt[0] * 0.0f + mt[1] * 0.0f + mt[2];
    if (rz < 0.0f)
        rz = (float)(rz * -1.0);
    float v1 = (float)(AudioLog10(rev) * 20.0 + 8.0);
    float speed = Ease_509(VA(float, 0x22c), (float)(rz * 0.1000000014901161
                           + (mt[6] + mt[4] * 0.0f + mt[5] * 0.0f) * -1.0 * 0.15000000596046448 + 1.0));
    float dist = CamDist_509(VEH_50b);
    float v4;
    if (dist >= 128.0f)
        v4 = (float)(AudioLog10(rev) * 20.0 + 8.0);
    else if (48.0f <= dist) {
        double farVolume = AudioLog10((float)((dist - 48.0) / 80.0)) * 20.0;
        v4 = (float)(AudioLog10(rev) * 20.0 + farVolume + 8.0);
    } else
        v4 = -100.0f;
    PlayAircraftSound(2, VA(short, 0xe0), 1, v1, speed);
    PlayAircraftSound(1, VA(short, 0xe0), 0, v4, 1.0f);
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
void CAEVehicleAudioEntity::Func_509fd0(char* params) {
    CCamMatrix cam;
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xde), 0x28)
        || !gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13))
        return;
    float r = (float)(*(float*)(VP(char*, 0x10) + 0x84c) / 0.2199999988079071);
    float c = 1.0f < r ? 1.0f : r;
    r = c >= 0.0 ? (1.0f < r ? 1.0f : r) : 0.0f;
    float rev = GetPiecewiseLinear(r, 5, g_93c1ac);
    float pitch = GetPiecewiseLinear(r, 5, g_93c184);
    GetAccelAndBrake(params);
    cam.Func_5b1e10(&gCamMatrix_bfcdbc);
    CVector* cp = gCamMatrix ? (CVector*)(gCamMatrix + 0x30) : &gCamPos;
    CVector* vp = VehPos_50b(VEH_50b);
    float dx = vp->x - cp->x, dy = vp->y - cp->y, dz = vp->z - cp->z;
    CVector d = { dx, dy, dz };
    d.Normalise();
    float* mt = *(float**)(VP(char*, 0x10) + 0x14);
    float back = (float)((mt[6] * d.z + d.x * mt[4] + mt[5] * d.y + 1.0f) * 0.5);
    if (r > 1.0f)
        r = 1.0f;
    short gas = VP(short, 0x20), brake = VP(short, 0x22);
    float v1 = (float)(AudioLog10((1.0f - g_93c104 * back) * rev) * 20.0 + 8.0);
    float v2 = (float)(AudioLog10((float)((back * 0.5 + 0.5) * rev)) * 20.0 + 8.0);
    float v3 = (float)(AudioLog10(rev) * 20.0 + 2.0);
    float speed = (float)(((float)(gas / 255.0) * 0.1000000014901161 + 0.0f
                           - (float)(brake / 255.0) * 0.05000000074505806) + 1.0f) * pitch
                * (float)((1.0f - (mt[10] + mt[8] * 0.0f + mt[9] * 0.0f)) * 0.5 * 0.2000000029802322 + 1.0);
    if (*(float*)(VP(char*, 0x10) + 0x4c0) < 390.0f)
        speed = (float)((RandomFloatInRange((float)(g_93c168 * -1.0), g_93c168) + g_93c164) * speed);
    if (0.0f > VA(float, 0x22c))
        VA(float, 0x22c) = speed;
    float lim;
    if (VA(float, 0x22c) > speed) {
        double step = r < 0.63 ? 0.03 : 0.005333332344889641;
        lim = (float)(VA(float, 0x22c) - step);
        if (lim > speed)
            speed = lim;
    } else {
        double step = r < 0.63 ? 0.03 : 0.005333332344889641;
        lim = (float)(VA(float, 0x22c) + step);
        if (lim < speed)
            speed = lim;
    }
    VA(float, 0x22c) = speed;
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
void CAEVehicleAudioEntity::Func_50a500(char* params) {
    CCamMatrix cam;
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xde), 0x28)
        || !gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13))
        return;
    float r = (float)(*(float*)(VP(char*, 0x10) + 0x84c) / 0.2199999988079071);
    float c = 1.0f < r ? 1.0f : r;
    r = c >= 0.0 ? (1.0f < r ? 1.0f : r) : 0.0f;
    float rev = GetPiecewiseLinear(r, 5, g_93c1ac);
    float pitch = GetPiecewiseLinear(r, 5, g_93c184);
    cam.Func_5b1e10(&gCamMatrix_bfcdbc);
    CVector* cp = gCamMatrix ? (CVector*)(gCamMatrix + 0x30) : &gCamPos;
    CVector* vp = VehPos_50b(VEH_50b);
    float dx = vp->x - cp->x, dy = vp->y - cp->y, dz = vp->z - cp->z;
    CVector d = { dx, dy, dz };
    d.Normalise();
    float* mt = *(float**)(VP(char*, 0x10) + 0x14);
    float back = (float)((mt[6] * d.z + mt[4] * d.x + mt[5] * d.y + 1.0f) * 0.5);
    if (r > 1.0f)
        r = 1.0f;
    float v1 = (float)(AudioLog10((1.0f - g_93c104 * back) * rev) * 20.0 + 8.0);
    float v2 = (float)(AudioLog10((float)((back * 0.5 + 0.5) * rev)) * 20.0 + 8.0);
    float v3 = (float)(AudioLog10(rev) * 20.0 + 2.0);
    float speed = (float)((1.0f - (mt[8] * 0.0f + mt[9] * 0.0f + mt[10])) * 0.5 * 0.2000000029802322 + 1.0) * pitch;
    if (*(float*)(VP(char*, 0x10) + 0x4c0) < 390.0f)
        speed = (float)((RandomFloatInRange((float)(g_93c168 * -1.0), g_93c168) + g_93c164) * speed);
    if (0.0f > VA(float, 0x22c))
        VA(float, 0x22c) = speed;
    float lim;
    if (VA(float, 0x22c) > speed) {
        double step = r < 0.63 ? 0.03 : 0.005333332344889641;
        lim = (float)(VA(float, 0x22c) - step);
        if (lim > speed)
            speed = lim;
    } else {
        double step = r < 0.63 ? 0.03 : 0.005333332344889641;
        lim = (float)(VA(float, 0x22c) + step);
        if (lim < speed)
            speed = lim;
    }
    VA(float, 0x22c) = speed;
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
void CAEVehicleAudioEntity::Func_50a9e0(char* params) {
    CCamMatrix cam;
    if ((VA(short, 0xde) == 0xc && !gAudioHardware_bd6f60.IsSoundBankLoaded(0xd, 0x12))
        || !gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13))
        return;
    float r = (float)(*(float*)(VP(char*, 0x10) + 0x84c) / 0.2199999988079071);
    float c = 1.0f < r ? 1.0f : r;
    r = c >= 0.0 ? (1.0f < r ? 1.0f : r) : 0.0f;
    float rev = GetPiecewiseLinear(r, 5, g_93c1ac);
    float pitch = GetPiecewiseLinear(r, 5, g_93c184);
    cam.Func_5b1e10(&gCamMatrix_bfcdbc);
    CVector* cp = gCamMatrix ? (CVector*)(gCamMatrix + 0x30) : &gCamPos;
    CVector* vp = VehPos_50b(VEH_50b);
    float dx = vp->x - cp->x, dy = vp->y - cp->y, dz = vp->z - cp->z;
    CVector d = { dx, dy, dz };
    d.Normalise();
    float* mt = *(float**)(VP(char*, 0x10) + 0x14);
    float back = (float)((mt[6] * d.z + d.x * mt[4] + mt[5] * d.y + 1.0f) * 0.5);
    float v1 = (float)(AudioLog10((1.0f - back) * rev) * 20.0 + 8.0);
    float v2 = (float)(AudioLog10((float)((back * 0.5 + 0.5) * rev)) * 20.0 + 8.0);
    float v3 = (float)(AudioLog10(rev) * 20.0 + 2.0);
    float speed = (float)((1.0f - (mt[8] * 0.0f + mt[9] * 0.0f + mt[10])) * 0.5 * 0.2000000029802322 + 1.0) * pitch;
    if (*(float*)(VP(char*, 0x10) + 0x4c0) < 390.0f)
        speed = (float)((RandomFloatInRange((float)(g_93c168 * -1.0), g_93c168) + g_93c164) * speed);
    speed = Ease_509(VA(float, 0x22c), speed);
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
        if (VA(short, 0xde) == 0xc) {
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
void CAEVehicleAudioEntity::Func_50af40(char* params) {
    CCamMatrix cam;
    float pedal = 0.0f;
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xde), 0x28)
        || !gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13))
        return;
    float t = (float)(*(float*)(VP(char*, 0x10) + 0x5a4) / 0.2199999988079071);
    GetAccelAndBrake(params);
    cam.Func_5b1e10(&gCamMatrix_bfcdbc);
    CVector* cp = gCamMatrix ? (CVector*)(gCamMatrix + 0x30) : &gCamPos;
    CVector* vp = VehPos_50b(VEH_50b);
    float dx = vp->x - cp->x, dy = vp->y - cp->y, dz = vp->z - cp->z;
    CVector d = { dx, dy, dz };
    d.Normalise();
    float* mt = *(float**)(VP(char*, 0x10) + 0x14);
    float rz = mt[0] * 0.0f + mt[1] * 0.0f + mt[2];
    float g = 0.0f;
    if (rz < 0.0f)
        rz = (float)(rz * -1.0);
    float back = (float)((mt[6] * d.z + d.x * mt[4] + mt[5] * d.y + 1.0f) * 0.5);
    if (t > 1.0f)
        t = 1.0f;
    if (t >= 0.2000000029802322)
        g = (float)((t - 0.2000000029802322) / 0.800000011920929);
    if (t <= 0.2)
        t = 0.2f;
    float rev = 0.2 < g ? g : 0.2f;
    if (VP(short, 0x20) > 0)
        pedal = (float)(0.1000000014901161 + 0.0f);
    if (VP(short, 0x22) > 0)
        pedal = (float)(pedal - 0.05000000074505806);
    float v1 = (float)(AudioLog10((1.0f - back) * rev) * 20.0 + 8.0);
    float v2 = (float)(AudioLog10((float)((back * 0.5 + 0.5) * rev)) * 20.0 + 8.0);
    float v3 = (float)(AudioLog10(rev) * 20.0 + 8.0);
    float speed = Ease_509(VA(float, 0x22c), (float)(rz * 0.1000000014901161
                           + (mt[6] + mt[4] * 0.0f + mt[5] * 0.0f) * -1.0 * 0.15000000596046448 + 1.0 + pedal));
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
static void GearDown_507(char* va, char* params) {
    unsigned char gear = *(unsigned char*)(params + 0x38);
    unsigned g = gear < 2 ? 1 : gear;
    unsigned cur = *(unsigned char*)(va + 0xaa);
    unsigned lo = g < cur ? g : cur;
    int top = *(unsigned char*)(*(char**)(params + 0x14) + 0x4a) - 1;
    *(unsigned char*)(va + 0xaa) = (int)lo < top ? (unsigned char)(g < cur ? g : cur) : (unsigned char)top;
}

// the car engine (audioV): fills the per-frame params from the vehicle and its transmission, then runs
// the engine state machine (+0xa9: 0 off, 3 in gear, 4 gas, 5 revving, 6 idle) over engine sounds 1..5
// 0x5077b0
void CAEVehicleAudioEntity::ProcessPlayerVehicleEngine(char* params) {
    char* veh = VP(char*, 0x10);
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xdc), VA(short, 0xe0)))
        return;
    GetAccelAndBrake(params);
    char* trans = VP(char*, 0x14);
    float spd = (float)fabs(VP(float, 0x1c));
    VP(float, 0x24) = spd;
    float r = spd / *(float*)(trans + 0x58);
    VP(float, 0x2c) = 1.0f < r || 0.0f <= r ? (1.0f < r ? 1.0f : r) : 0.0f;
    char* v = VP(char*, 0x10);
    unsigned char gear = v[0x4b4];
    VP(unsigned char, 0x38) = gear;
    VP(unsigned char, 0x39) = (v[0x428] >> 5) & 1;
    float* g = (float*)(trans + gear * 0xc);
    float t = (spd - g[2]) / (g[0] - g[2]);
    float inGear = 0.0f;
    if (1.0f < t || 0.0f <= t)
        inGear = t <= 1.0f ? (spd - g[2]) / (g[0] - g[2]) : 1.0f;
    VP(float, 0x3c) = inGear;
    if (!VP(char, 0x38))
        VP(float, 0x3c) = 0.0f;
    VP(float, 0x40) = *(float*)(veh + 0x4bc);
    VP(unsigned short, 0x44) = *(unsigned char*)(trans + 0x4a);
    bool forward = -0.001f <= VP(float, 0x1c);
    if (VP(float, 0x1c) == 0.0f)
        VP(float, 0x28) = 0.0f;
    else
        VP(float, 0x28) = *(float*)(v + 0x4c) / VP(float, 0x1c);
    if (VP(int, 4) == 0) {
        VP(char, 0x46) = v[0x961];
        VP(char, 0x47) = v[0x962];
        VP(char*, 0x30) = v + 0x964;
        VP(char*, 0x48) = v + 0x968;
        VP(int, 0x34) = *(int*)(v + 0x8b0);
    } else {
        if (VP(int, 4) != 9)
            return;
        VP(char, 0x46) = v[0x805];
        VP(char, 0x47) = v[0x806];
        VP(char*, 0x30) = v + 0x808;
        VP(char*, 0x48) = v + 0x80c;
        VP(int, 0x34) = *(int*)(v + 0x7b8);
    }
    if (VA(char, 0xb0)) {
        if (VP(char, 0x38))
            gear = 1;
        VP(unsigned char, 0x38) = gear;
        VP(short, 0x44) = 1;
    }
    short stop;
    float vol, speed;
    switch (VA(char, 0xa9)) {
    case 0:
        if (!(v[0x428] & 0x10)) {
            for (short i = 0; i < 12; i++)
                if (i != 9)
                    CancelVehicleEngineSound(i);
            VA(char, 0xa9) = 0;
            return;
        }
        Func_501ec0(0x67, 0.0f);
        if (forward) {
            if (VP(short, 0x20) < 1)
                goto silent;
            if (!GetVolForPlayerEngineSound(params) && !GetFreqForPlayerEngineSound(params)) {
                if (GetFreqForPlayerEngineSound(params)) // sic: asked twice
                    goto idle;
                if (VP(short, 0x20) <= (short)g_93bfb4)
                    goto silent;
                if (VP(short, 0x44) <= (short)VP(unsigned char, 0x38) || g_93c0a0 + VP(float, 0x34) <= VP(float, 0x1c)
                    || VP(float, 0x28) <= g_93c0a4) {
                    CancelVehicleEngineSound(5);
                    goto down;
                }
                VP(char*, 0x10)[0x42b] |= 0x20;
                goto rev;
            }
            if (VP(short, 0x20) > (short)g_93bfb4) {
                CancelVehicleEngineSound(5);
                goto gas;
            }
        } else if (VP(short, 0x20) > (short)g_93bfb4) {
            CancelVehicleEngineSound(5);
            goto gas;
        }
        goto idle;
    default:
        return;
    case 3:
        if (!(v[0x428] & 0x10))
            goto off;
        stop = 4;
        if (forward) {
            if (VP(short, 0x20) > 0) {
                if (GetVolForPlayerEngineSound(params)) {
                    CancelVehicleEngineSound(4);
                    if (VP(short, 0x20) > (short)g_93bfb4)
                        goto gas;
                    goto stopped;
                }
                if (GetFreqForPlayerEngineSound(params) || GetFreqForPlayerEngineSound(params))
                    break;
                if (VP(short, 0x20) > (short)g_93bfb4) {
                    if ((short)VP(unsigned char, 0x38) < VP(short, 0x44) && VP(float, 0x1c) < g_93c0a0 + VP(float, 0x34)
                        && (g_93c0a4 < VP(float, 0x28) || DoExtraAirResistanceForPlayer()) && gTimeMs <= VA(unsigned, 0xd4)) {
                        VP(char*, 0x10)[0x42b] |= 0x20;
                        CancelVehicleEngineSound(4);
                        vol = IsAccInhibitedForLowSpeed(params, 3);
                        Func_503630(3, IsAccInhibited(params, 3), vol);
                        VA(unsigned, 0xd0) = gTimeMs + 2000;
                        VA(char, 0xa9) = 5;
                        return;
                    }
                    if (!Func_501830()) {
                        speed = IsAccInhibited(params, 4);
                        vol = IsAccInhibitedForLowSpeed(params, 4);
                        if (!VA(char*, 0x108)) {
                            Func_503630(4, speed, vol);
                            VA(char, 0xa9) = 3;
                            return;
                        }
                        goto inGear;
                    }
                    if (VA(unsigned char, 0xaa) + 2 <= VP(short, 0x44)
                        || ((int)VP(unsigned char, 0x38) < VP(short, 0x44) && !DoExtraAirResistanceForPlayer())) {
                        unsigned n = VA(unsigned char, 0xaa) + 1;
                        VA(unsigned char, 0xaa) = 4 < n ? 5 : n;
                        VP(char*, 0x10)[0x42b] |= 0x20;
                        vol = IsAccInhibitedForLowSpeed(params, 4);
                        speed = IsAccInhibited(params, 4);
inGear:
                        Func_5010c0(4, speed, vol);
                        VA(char, 0xa9) = 3;
                        return;
                    }
                    unsigned n = VA(unsigned char, 0xaa) + 1;
                    VA(unsigned char, 0xaa) = 4 < n ? 5 : n;
                    if (!VA(char, 0xb0))
                        VP(char*, 0x10)[0x42b] |= 0x20;
                    stop = 4;
                    goto stopRev;
                }
            }
        } else if (VP(short, 0x20) > (short)g_93bfb4) {
            CancelVehicleEngineSound(4);
            goto gas;
        }
        break;
    case 4:
        if (!(v[0x428] & 0x10))
            goto off;
        stop = 1;
        if (forward) {
            if (VP(short, 0x20) > 0) {
                if (GetVolForPlayerEngineSound(params) || GetFreqForPlayerEngineSound(params))
                    goto stillGas;
                if (GetFreqForPlayerEngineSound(params))
                    break;
                if (VP(short, 0x20) <= (short)g_93bfb4)
                    break;
                if (VP(short, 0x44) <= (short)VP(unsigned char, 0x38) || g_93c0a0 + VP(float, 0x34) <= VP(float, 0x1c)
                    || VP(float, 0x28) <= g_93c0a4) {
                    CancelVehicleEngineSound(1);
                    if (!VA(char, 0xb0))
                        GearDown_507((char*)this, params);
                    else
                        VA(char, 0xaa) = 1;
                    goto down;
                }
                VP(char*, 0x10)[0x42b] |= 0x20;
                stop = 1;
                goto stopRev;
            }
        } else {
stillGas:
            stop = 1;
            if (VP(short, 0x20) > (short)g_93bfb4) {
                vol = IsAccInhibitedForLowSpeed(params, 1);
                Func_5010c0(1, IsAccInhibited(params, 1), vol);
                VA(char, 0xa9) = 4;
                return;
            }
        }
        break;
    case 5:
        if (!(v[0x428] & 0x10))
            goto off;
        if (forward) {
            if (VP(short, 0x20) > 0) {
                if (GetVolForPlayerEngineSound(params) || GetFreqForPlayerEngineSound(params)) {
                    VA(float, 0xac) = 0.0f;
                    CancelVehicleEngineSound(3);
                    if (VP(short, 0x20) > (short)g_93bfb4)
                        goto gas;
                    goto stopped;
                }
                if (!GetFreqForPlayerEngineSound(params)) {
                    if (VP(short, 0x20) > (short)g_93bfb4) {
                        if (g_93c09c + VP(float, 0x34) < VP(float, 0x1c) && (short)VP(unsigned char, 0x38) < VP(short, 0x44)
                            && gTimeMs <= VA(unsigned, 0xd0) && !DoExtraAirResistanceForPlayer()) {
                            VA(float, 0xac) = 0.0f;
                            CancelVehicleEngineSound(3);
                            if (!VA(char, 0xb0))
                                GearDown_507((char*)this, params);
                            else
                                VA(char, 0xaa) = 1;
                            vol = IsAccInhibitedForLowSpeed(params, 4);
                            Func_503630(4, IsAccInhibited(params, 4), vol);
                            VA(unsigned, 0xd4) = gTimeMs + 2000;
                            VA(char, 0xa9) = 3;
                            return;
                        }
                        float rc, lim;
                        if (VP(float, 0x1c) <= VP(float, 0x34) - g_93bff8) {
                            lim = (float)(VA(float, 0xac) - 0.25);
                            rc = 0.0f;
                            if (!(lim <= 0.0f))
                                rc = lim;
                        } else {
                            lim = (float)(VA(float, 0xac) + 1.0);
                            rc = (float)g_93bff4;
                            if (!(rc <= lim))
                                rc = lim;
                        }
                        VA(float, 0xac) = rc;
                        vol = IsAccInhibitedForLowSpeed(params, 3);
                        Func_5010c0(3, IsAccInhibited(params, 3), vol);
                        VA(char, 0xa9) = 5;
                        return;
                    }
                    stop = 3;
                    VA(float, 0xac) = 0.0f;
                    break;
                }
            }
            VA(float, 0xac) = 0.0f;
            stop = 3;
            break;
        }
        CancelVehicleEngineSound(3);
        VA(float, 0xac) = 0.0f;
        if (VP(short, 0x20) > (short)g_93bfb4)
            goto gas;
        goto stopped;
    case 6:
        if (!(v[0x428] & 0x10))
            goto off;
        if (forward) {
            if (VP(short, 0x20) < 1)
                goto idling;
            if (!GetVolForPlayerEngineSound(params) && !GetFreqForPlayerEngineSound(params)) {
                if (GetFreqForPlayerEngineSound(params) || VP(short, 0x20) <= (short)g_93bfb4)
                    goto idling;
                if (VP(short, 0x44) <= (short)VP(unsigned char, 0x38) || g_93c0a0 + VP(float, 0x34) <= VP(float, 0x1c)
                    || VP(float, 0x28) <= g_93c0a4) {
                    CancelVehicleEngineSound(5);
                    CancelVehicleEngineSound(2);
                    if (!VA(char, 0xb0))
                        GearDown_507((char*)this, params);
                    else
                        VA(char, 0xaa) = 1;
down:
                    vol = IsAccInhibitedForLowSpeed(params, 4);
                    Func_503630(4, IsAccInhibited(params, 4), vol);
                    VA(char, 0xa9) = 3;
                    return;
                }
                VP(char*, 0x10)[0x42b] |= 0x20;
                CancelVehicleEngineSound(5);
                stop = 2;
stopRev:
                CancelVehicleEngineSound(stop);
rev:
                vol = IsAccInhibitedForLowSpeed(params, 3);
                Func_503630(3, IsAccInhibited(params, 3), vol);
                VA(char, 0xa9) = 5;
                return;
            }
        }
        if (VP(short, 0x20) <= (short)g_93bfb4) {
idling:
            vol = IsAccInhibitedForLowSpeed(params, 2);
            Func_5010c0(2, IsAccInhibited(params, 2), vol);
            VA(char, 0xa9) = 6;
            return;
        }
        CancelVehicleEngineSound(2);
        CancelVehicleEngineSound(5);
gas:
        vol = IsAccInhibitedForLowSpeed(params, 1);
        Func_503630(1, IsAccInhibited(params, 1), vol);
        VA(char, 0xa9) = 4;
        return;
    }
    CancelVehicleEngineSound(stop);
stopped:
    vol = IsAccInhibitedForLowSpeed(params, 5);
    Func_503630(5, IsAccInhibited(params, 5), vol);
idle:
    vol = IsAccInhibitedForLowSpeed(params, 2);
    speed = IsAccInhibited(params, 2);
    goto play2;
silent:
    speed = 1.0f;
    vol = -100.0f;
play2:
    Func_503630(2, speed, vol);
    VA(char, 0xa9) = 6;
    return;
off:
    for (short i = 0; i < 12; i++)
        CancelVehicleEngineSound(i);
    VA(char, 0xa9) = 0;
}


// units.txt row 0x507360-0x50754c: CAEVehicleAudioEntity (RTTI), its sound update callback (vtable slot 0).
// Fields by offset (include/AEAudioEntity.h).
#include "AEAudioEntity.h"
#include "AESound.h"
extern char* gFrontendVolumes;   // 0xc5d0fc (+0x5d: a volume offset byte)
extern float gUnderWaterness;   // 0xd0d07c
#define VA(t, o) (*(t*)((char*)this + (o)))
static inline CVector* VehPos_507(char* v) {
    return *(char**)(v + 0x14) ? (CVector*)(*(char**)(v + 0x14) + 0x30) : (CVector*)(v + 4);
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
        CAEAudioEntity* e = *(CAEAudioEntity**)((char*)s + 8);
        if (e) {
            float base = (float)(int)gFrontendVolumes[0x5d];
            *(float*)((char*)s + 0x14) = GetFlyingMetalVolume(e) + base;
        }
        return;
    }
    if (ev == 0x63) {
        if (pos == -1)
            return;
        CVector* vp = VehPos_507((char*)m_Entity);
        s->SetPosition(*vp);
        if (0.5f <= gUnderWaterness)
            s->StopSound();
    }
    if (pos == -1) {
        static const int slots[7] = {0x158, 0x160, 0x168, 0x170, 0x178, 0x17c, 0x180};
        int k;
        for (k = 0; k < 7; k++)
            if (VA(CAESound*, slots[k]) == s) {
                VA(CAESound*, slots[k]) = 0;
                break;
            }
        if (k == 7)
            for (short i = 0; i < 12; i++)
                if (VA(CAESound*, 0xe8 + i * 8) == s) {
                    VA(CAESound*, 0xe8 + i * 8) = 0;
                    break;
                }
    } else {
        char t = VA(char, 0x80);
        CVector tmp;
        CVector* p;
        if ((t == 5 || t == 4 || t == 6) && s == VA(CAESound*, 0x100))
            p = GetAircraftNearPosition(&tmp);
        else
            p = VehPos_507((char*)m_Entity);
        s->SetPosition(*p);
    }
    char t = VA(char, 0x80);
    if ((t == 0 || t == 1) && s == VA(CAESound*, 0x108)) {
        VA(short, 0x14a) = VA(short, 0x148);
        VA(short, 0x148) = pos;
    }
}
