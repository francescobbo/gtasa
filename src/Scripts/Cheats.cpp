// Boundary: unproven: objmap low confidence (0x439140-0x43cc30); cheat code (DoCheats, cheat table and functions) and the vehicle spawn cheats (address run).

#include "Common.h"
#include "Acquaintance.h"
#include "DataGlobals.h"
#include "Pool.h"
#include "Text.h"
#include "Vehicle.h"
#include "Automobile.h"
#include "Plane.h"
#include "Bike.h"
#include "Ped.h"
#include "AEAudioPlatform.h"
#include "events/EventClasses.h"
#include "EventGroup.h"
#include "tasks/TaskSimpleClasses.h"
#include <string.h>
#include <stdlib.h>
#include "PedIntelligence.h"
#include "Clothes.h"
#include "Timer.h"
#include "PathFind.h"
#include "PlayerInfo.h"
#include "PlayerPed.h"
#include "DataGlobalsC.h"
#include "Pools.h"
#include "KeyboardState.h"
#include "ColModel.h"
#include "BaseModelInfo.h"
#include <math.h>
#include "Task.h"
#include "Streaming.h"
#include "PedRelations.h"
#include "Weather.h"
#include "Pickups.h"
#include "Wanted.h"
#include "Maths.h"
#include "Trailer.h"
#include "Darkel.h"
#include "World.h"
#include "TheScripts.h"
#include "MonsterTruck.h"
#include "QuadBike.h"
#include "Boat.h"
#include "Bmx.h"
#include "RdataConsts.h"
#include "StreamingInfo_407.h"
#include "StaticObjects.h"
#include "RGBAEmptyDtor.h"
#include "AudioEngine.h"
#include "Pad.h"
#include "VehicleModelInfo.h"
#include "IkMgr.h"
#include "Conversations.h"
#include "Entity.h"
#include "PedGroup.h"
#include "tasks/TaskComplexClasses.h"
#include "Heli.h"
#include <new>
#include "Cheats.h"
#include "Conversations.h"
#include "ControllerCameraDrafts.h"
// definitions of globals that the original unit defined in its preamble
char gCheatString_9e0c38[30]; // 0x9e0c38 typed keys, newest first
char gCheated; // 0x9e0cb4

void Func_43c3d0();
void Func_43c350();
__declspec(noinline) void Func_43be70(int a0);
extern unsigned gCheatHashes_914448[0x5c];
extern float gTimeScale;
extern char gCheated;
extern char gCheatString_9e0c38[30];
// declarations of the functions and externs of the original unit (one line each, no member functions)
void Func_43b630();
void Func_43bb10();
void Func_43c4e0();
void ReleaseWeather();
extern float gTimeScale;
void UpdateVehicleRoadCollision_423650(CVehicle* vehicle);
void SteerAlongPath_436da0(CVehicle* vehicle, float* steer, float* gas, float* brake, char* handbrake);
CVector* FindPlayerCoors_560ce0(CVector* out, int player);
void Func_434e70_4367(CVehicle* v);
float Func_429a70_41e(CVehicle* v);
extern char gUseCarAI[16];
extern float gTimeStep;
void Draft_42c2f0(CHeli* veh);
void SetPlaneHeadingToDestination(CVehicle* param_1);
void Draft_4312e0(CHeli* veh);
void Func_42b390(CVehicle* param_1);
void Func_424610(CVehicle* obj);
void Func_424f10(CVehicle* param_1);
void Func_42c410(CHeli* p0);
void Draft_42c440(CHeli* veh);
void Draft_42c820(CHeli* veh);
void Func_42ca30(CVehicle* param_1);
void Draft_42cad0(CHeli* veh);
void Draft_42cc60(CHeli* veh);
void Func_424fb0(CPlane* p0);
void Func_425020(CHeli* p0);
void Draft_42b4a0(CHeli* veh);
void Func_431280(CVehicle* param_1);
void Draft_4362e0(CVehicle* veh, float* steer, float* gas, float* brake, char* handbrake);
void Draft_42a680(CVehicle* veh_, float tx, float ty, float* steer, float* gas, float* brake);
void Draft_42a8e0(CVehicle* veh_, float* steer, float* gas, float* brake, char* handbrake);
void Draft_42ac00(CVehicle* veh_, float* steer, float* gas, float* brake, char* handbrake);
void Draft_437e00(CBmx* veh_, float* steer, float* gas, float* brake, char* handbrake);
void Draft_434f80(CVehicle* veh_, float* steer, float* gas, float* brake, char* handbrake);
void Func_423fc0(CPhysical* p1, unsigned* out0, float* out1, float* out2, char* out3);
CVector* FindPlayerSpeed(int player);
CPhysical* Func_560df0_41e(int player);
CVector* MultiplyMatrixWithVector(CVector* out, CMatrix* m, CVector* v);
void Draft_435f40(CVehicle* veh, float* steer, float* gas, float* brake, char* handbrake);
extern void (*gCheatFuncs_9142d8[0x5c])();
extern char gCheatActive[0x5c];
extern char g_bd6f3d;
extern char gCheated;
unsigned GetUppercaseKey(const char* s);
extern CText gText;
void IncrementStat_572cd0(unsigned short stat, float v);
void SetPedSlots(int* models);
void BulkCall_43c1f0();
void MoreBulkCall_43b160();
void Func_5bc1d0(CPed*, char);
void RequestModel_408b00(int, int);
void ResortCarLists();
void SetModelIsDeletable_40a060(int);
int GetPedTypeBit(int a0);
void SetStatValue(unsigned short stat, float v);
extern char g_c9d00b;
extern float g_d0d074;
extern float gWind;
extern unsigned short gModel_93fe44;
extern CAudioEngine AudioEngine;
void RequestModel_408b00(int model, int flags);
void LoadAllRequestedModels_40fc00(bool onlyPriority);
void SetModelIsDeletable_40a060(int model);
void SetModelTxdIsDeletable(int model);
extern int g_9e0cd4;
void ReleasePlayerConversation();
extern unsigned char gClockHours;
float Func_56f540(unsigned short stat);
int RandomRange(int lo, int hi);
bool RequestPlayerConversation(CPed* ped);
void StrUpper(char* key);
extern char gStatNameBuf[356];
void ClearScriptTimers();
void PrintMessage(char* text, unsigned duration, short flag, char addToBrief);
void PrintMessageNow(const char* text, int time, short style, char brief);
float DistToLine2D(float px, float py, float dx, float dy, float qx, float qy);


// 0x43a770
void ToggleCheat(int index) {
    if (gCheatFuncs_9142d8[index])
        gCheatFuncs_9142d8[index]();
    else
        gCheatActive[index] = !gCheatActive[index];
}

// 0x43a7a0
void CSimpleTransform::Func_43a7a0(float a0) { heading = a0; }

// 0x43a7b0
void CMatrix::Func_43a7b0(float a0, float a1, float a2) {
    pos.x = a0 + pos.x;
    pos.y = pos.y + a1;
    pos.z = pos.z + a2;
}

// 0x43a7f0
void Func_43a7f0(float a0) { gTimeScale = a0; }

extern char gCheatActive[0x5c]; // 0x9e0c58

// no caller; the receiver is inferred from the offset and from the neighbour 0x43a810, which reads +0x480: both are CPed members
// 0x43a800
void CPed::Func_43a800(void* a0) { m_pGunflashObject = a0; }

// a getter Ghidra missed (no caller; the receiver is inferred from the offset)
// 0x43a810
CPlayerPedData* CPed::Func_43a810() { return m_playerData; }

// 0x43a850
void Func_43a850() {
    memset(gCheatActive, 0, sizeof gCheatActive);
    ReleaseWeather();
    gTimeScale = 1.0f;
    gCheatString_9e0c38[0] = 0;
    gCheated = 0;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_9141bc; // 0x9141bc

// 0x43a880
void Func_43a880(char key) {
    if (g_bd6f3d)
        return;
    for (int i = 0x1c; i >= 0; i--)
        gCheatString_9e0c38[i + 1] = gCheatString_9e0c38[i];
    gCheatString_9e0c38[0] = key;
    gCheatString_9e0c38[0x1d] = 0;
    size_t total = strlen(gCheatString_9e0c38);
    if (total < 6)
        return;
    char s[32];
    strcpy(s, gCheatString_9e0c38);
    for (int len = (int)total; len >= 6; len--) {
        unsigned h = GetUppercaseKey(s);
        for (int i = 0; i < 0x5c; i++) {
            if (gCheatHashes_914448[i] == h) {
                // two calls, not a ternary argument: matches the original's pushes
                if (gCheatActive[i])
                    SetHelpMessage(gText.Get("CHEAT8"), 1, 0, 0);
                else
                    SetHelpMessage(gText.Get("CHEAT1"), 1, 0, 0);
                IncrementStat_572cd0(0x89, 1.0f);
                gCheated = 1;
                if (gCheatFuncs_9142d8[i]) {
                    gCheatFuncs_9142d8[i]();
                } else {
                    gCheatActive[i] = !gCheatActive[i];
                }
                gCheatString_9e0c38[0] = 0;
                return;
            }
        }
        s[len - 1] = 0;
    }
}

// 0x43a9b0
void Func_43a9b0() {
    RequestModel_408b00(0x14b, 2);
    RequestModel_408b00(0x150, 2);
    RequestModel_408b00(0x158, 2);
    RequestModel_408b00(0x15a, 2);
    RequestModel_408b00(0x15d, 2);
    RequestModel_408b00(0x160, 2);
    RequestModel_408b00(0x163, 2);
    RequestModel_408b00(0x165, 2);
    RequestModel_408b00(0x167, 2);
    RequestModel_408b00(0x16d, 2);
    LoadAllRequestedModels_40fc00(0);

    ((CPed*)FindPlayerPed(-1))->GiveWeapon(1, 1, 1);
    ((CPed*)FindPlayerPed(-1))->GiveWeapon(5, 1, 1);
    ((CPed*)FindPlayerPed(-1))->GiveWeapon(0x12, 10, 1);
    ((CPed*)FindPlayerPed(-1))->GiveWeapon(0x16, 100, 1);
    ((CPed*)FindPlayerPed(-1))->GiveWeapon(0x19, 0x32, 1);
    ((CPed*)FindPlayerPed(-1))->GiveWeapon(0x1c, 0x96, 1);
    ((CPed*)FindPlayerPed(-1))->GiveWeapon(0x1e, 0x78, 1);
    ((CPed*)FindPlayerPed(-1))->GiveWeapon(0x21, 0x19, 1);
    ((CPed*)FindPlayerPed(-1))->GiveWeapon(0x23, 200, 1);
    ((CPed*)FindPlayerPed(-1))->GiveWeapon(0x29, 200, 1);

    if (FindPlayerPed(1)) {
        ((CPed*)FindPlayerPed(1))->GiveWeapon(1, 1, 1);
        ((CPed*)FindPlayerPed(1))->GiveWeapon(5, 1, 1);
        ((CPed*)FindPlayerPed(1))->GiveWeapon(0x12, 10, 1);
        ((CPed*)FindPlayerPed(1))->GiveWeapon(0x16, 100, 1);
        ((CPed*)FindPlayerPed(1))->GiveWeapon(0x19, 0x32, 1);
        ((CPed*)FindPlayerPed(1))->GiveWeapon(0x1c, 0x96, 1);
        ((CPed*)FindPlayerPed(1))->GiveWeapon(0x1e, 0x78, 1);
        ((CPed*)FindPlayerPed(1))->GiveWeapon(0x21, 0x19, 1);
        ((CPed*)FindPlayerPed(1))->GiveWeapon(0x23, 200, 1);
        ((CPed*)FindPlayerPed(1))->GiveWeapon(0x29, 200, 1);
    }

    SetModelIsDeletable_40a060(0x14b);
    SetModelIsDeletable_40a060(0x160);
    SetModelIsDeletable_40a060(0x150);
    SetModelIsDeletable_40a060(0x158);
    SetModelIsDeletable_40a060(0x15d);
    SetModelIsDeletable_40a060(0x163);
    SetModelIsDeletable_40a060(0x165);
    SetModelIsDeletable_40a060(0x167);
    SetModelIsDeletable_40a060(0x16d);
}

// 0x43ac90
void Func_43ac90() {
    RequestModel_408b00(0x14f, 2);
    RequestModel_408b00(0x156, 2);
    RequestModel_408b00(0x15c, 2);
    RequestModel_408b00(0x15e, 2);
    RequestModel_408b00(0x174, 2);
    RequestModel_408b00(0x164, 2);
    RequestModel_408b00(0x166, 2);
    RequestModel_408b00(0x169, 2);
    RequestModel_408b00(0x16e, 2);
    LoadAllRequestedModels_40fc00(0);

    ((CPed*)FindPlayerPed(-1))->GiveWeapon(4, 0, 1);
    ((CPed*)FindPlayerPed(-1))->GiveWeapon(0x10, 10, 1);
    ((CPed*)FindPlayerPed(-1))->GiveWeapon(0x18, 0x28, 1);
    ((CPed*)FindPlayerPed(-1))->GiveWeapon(0x1a, 0x28, 1);
    ((CPed*)FindPlayerPed(-1))->GiveWeapon(0x20, 0x96, 1);
    ((CPed*)FindPlayerPed(-1))->GiveWeapon(0x1f, 0x96, 1);
    ((CPed*)FindPlayerPed(-1))->GiveWeapon(0x22, 0x15, 1);
    ((CPed*)FindPlayerPed(-1))->GiveWeapon(0x25, 500, 1);
    ((CPed*)FindPlayerPed(-1))->GiveWeapon(0x2a, 200, 1);

    if (FindPlayerPed(1)) {
        ((CPed*)FindPlayerPed(1))->GiveWeapon(4, 0, 1);
        ((CPed*)FindPlayerPed(1))->GiveWeapon(0x10, 10, 1);
        ((CPed*)FindPlayerPed(1))->GiveWeapon(0x18, 0x28, 1);
        ((CPed*)FindPlayerPed(1))->GiveWeapon(0x1a, 0x28, 1);
        ((CPed*)FindPlayerPed(1))->GiveWeapon(0x20, 0x96, 1);
        ((CPed*)FindPlayerPed(1))->GiveWeapon(0x1f, 0x96, 1);
        ((CPed*)FindPlayerPed(1))->GiveWeapon(0x22, 0x15, 1);
        ((CPed*)FindPlayerPed(1))->GiveWeapon(0x25, 500, 1);
        ((CPed*)FindPlayerPed(1))->GiveWeapon(0x2a, 200, 1);
    }

    SetModelIsDeletable_40a060(0x14f);
    SetModelIsDeletable_40a060(0x156);
    SetModelIsDeletable_40a060(0x15c);
    SetModelIsDeletable_40a060(0x15e);
    SetModelIsDeletable_40a060(0x174);
    SetModelIsDeletable_40a060(0x164);
    SetModelIsDeletable_40a060(0x166);
    SetModelIsDeletable_40a060(0x169);
    SetModelIsDeletable_40a060(0x16e);
}

// cheat 2: the third weapon set (the same shape as 0x43a9b0 and 0x43ac90)
// 0x43af30
void Func_43af30() {
    RequestModel_408b00(0x155, 2);
    RequestModel_408b00(0x15b, 2);
    RequestModel_408b00(0x15f, 2);
    RequestModel_408b00(0x161, 2);
    RequestModel_408b00(0x164, 2);
    RequestModel_408b00(0x168, 2);
    RequestModel_408b00(0x16b, 2);
    RequestModel_408b00(0x16c, 2);
    LoadAllRequestedModels_40fc00(0);

    ((CPed*)FindPlayerPed(-1))->GiveWeapon(9, 0, 1);
    ((CPed*)FindPlayerPed(-1))->GiveWeapon(0x27, 5, 1);
    ((CPed*)FindPlayerPed(-1))->GiveWeapon(0x17, 0x28, 1);
    ((CPed*)FindPlayerPed(-1))->GiveWeapon(0x1b, 0x1e, 1);
    ((CPed*)FindPlayerPed(-1))->GiveWeapon(0x1d, 100, 1);
    ((CPed*)FindPlayerPed(-1))->GiveWeapon(0x1f, 0x96, 1);
    ((CPed*)FindPlayerPed(-1))->GiveWeapon(0x24, 200, 1);

    if (FindPlayerPed(1)) {
        ((CPed*)FindPlayerPed(1))->GiveWeapon(9, 0, 1);
        ((CPed*)FindPlayerPed(1))->GiveWeapon(0x27, 5, 1);
        ((CPed*)FindPlayerPed(1))->GiveWeapon(0x17, 0x28, 1);
        ((CPed*)FindPlayerPed(1))->GiveWeapon(0x1b, 0x1e, 1);
        ((CPed*)FindPlayerPed(1))->GiveWeapon(0x1d, 100, 1);
        ((CPed*)FindPlayerPed(1))->GiveWeapon(0x1f, 0x96, 1);
        ((CPed*)FindPlayerPed(1))->GiveWeapon(0x24, 200, 1);
    }

    SetModelIsDeletable_40a060(0x155);
    SetModelIsDeletable_40a060(0x15b);
    SetModelIsDeletable_40a060(0x15f);
    SetModelIsDeletable_40a060(0x161);
    SetModelIsDeletable_40a060(0x164);
    SetModelIsDeletable_40a060(0x168);
    SetModelIsDeletable_40a060(0x16b);
    SetModelIsDeletable_40a060(0x16c);
}

static inline CWanted* PlayerWanted_43b280(CPlayerPed* p) { return p->m_playerData ? p->m_playerData->m_pWanted : 0; }

// 0x43b160
void MoreBulkCall_43b160() {
    // the value is converted before the call (original: movzx, fild, fstp to the same slot)
    float value = (float)gPlayerInfos[0].m_nMaxHealth;
    CPlayerPed* ped = FindPlayerPed(-1);
    ped->m_fHealth = value;
    // the original calls FindPlayerVehicle(-1, false) again for every access below (no value is kept)
    if (FindPlayerVehicle(-1, false)) {
        FindPlayerVehicle(-1, false)->m_fHealth = 1000.0f;
        if (FindPlayerVehicle(-1, false)->m_nVehicleType != 0) {
            if (FindPlayerVehicle(-1, false)->m_nVehicleType != 9)
                return;
        }
        if (FindPlayerVehicle(-1, false)->m_nVehicleType == 0)
            ((CAutomobile*)FindPlayerVehicle(-1, false))->m_fBurnTimer = 0.0f;
        else
            ((CBike*)FindPlayerVehicle(-1, false))->m_fireTimer = 0.0f;
        CVehicle* veh = FindPlayerVehicle(-1, false);
        veh->Fix();
    }
}

// 0x43b230
void Func_43b230() {
    int uVar1;

    gPlayerInfos[(unsigned int)gPlayerIndex].m_nMoney = gPlayerInfos[(unsigned int)gPlayerIndex].m_nMoney + 250000;
    uVar1 = (int)gPlayerInfos[0].m_nMaxArmour;
    FindPlayerPed(-1)->m_fArmour = (float)uVar1;
    MoreBulkCall_43b160();
    return;
}

void SetPedSlots(int* models); // 0x40ce10
void Func_5bc1d0(CPed*, char);                   // 0x5bc1d0

// cheat 4: the wanted level + 2, at most 6 (CWanted::CheatWantedLevel through 0x626b90; the min is a macro:
// the original reads the level again for the result)
// 0x43b280
void WantedLevelUpCheat_43b280() {
#define MIN_43b280(a, b) ((a) < (b) ? (a) : (b))
    FindPlayerPed(-1)->Func_626b90(MIN_43b280(PlayerWanted_43b280(FindPlayerPed(-1))->m_WantedLevel + 2, 6));
#undef MIN_43b280
}

// cheat 5: wanted level 0 (CWanted::CheatWantedLevel through 0x626b90)
// 0x43b310
void WantedLevelClearCheat_43b310() { FindPlayerPed(-1)->Func_626b90(0); }

// cheats 6-10: force a weather type (ForceWeatherNow)
// 0x43b330
void ForceWeatherCheat_43b330() { ForceWeatherNow(1); }

// 0x43b340
void ForceWeatherCheat_43b340() { ForceWeatherNow(0); }

// 0x43b350
void ForceWeatherCheat_43b350() { ForceWeatherNow(4); }

// 0x43b360
void ForceWeatherCheat_43b360() { ForceWeatherNow(0x10); }

// 0x43b370
void ForceWeatherCheat_43b370() { ForceWeatherNow(9); }

// cheat 12: the time scale doubles, up to 4
// 0x43b380
void TimeScaleUpCheat_43b380() {
    if (gTimeScale < 4.0f)
        gTimeScale = gTimeScale + gTimeScale;
}

// cheat 13: the time scale halves, down to 0.25
// 0x43b3b0
void TimeScaleDownCheat_43b3b0() {
    if (gTimeScale > 0.25f)
        gTimeScale = gTimeScale * 0.5;
}

// 0x43b3e0 target: ?Func_43b3e0@@YAXXZ
void Func_43b3e0() {
    CDamageCalc a(0, 1000.0f, 0, 3, 0);
    CEventDamage b(0, gTimeMs, 0, 3, 0, 0, 0);
    if (b.AffectsPed(FindPlayerPed(-1))) {
        a.ComputeDamageResponse((CEntity*)FindPlayerPed(-1), &b.response, true);
    } else {
        b.response.field_a = 1;
    }
    CPed* ped = (CPed*)FindPlayerPed(-1);
    ped->GetIntelligence()->GetEventGroup()->Add(&b, false);
}

void RequestModel_408b00(int, int);    // 0x408b00
void SetPedSlots(int* models); // 0x40ce10

void ResortCarLists();    // 0x40bc10

// cheats 32 and 33 exclude each other
// 0x43b4c0
void Func_43b4c0() {
    gCheatActive[32] = gCheatActive[32] == 0;
    if (gCheatActive[32])
        gCheatActive[33] = 0;
}

// 0x43b4e0
void Func_43b4e0() {
    gCheatActive[33] = gCheatActive[33] == 0;
    if (gCheatActive[33])
        gCheatActive[32] = 0;
}

// cheats 36-38: stats 0x15 / 0x17 (SetStatValue), then the player's look is rebuilt
// 0x43b500
void Func_43b500() {
    SetStatValue(0x15, 1000.0f);
    if (FindPlayerPed(-1)->m_pedState != 0x32)
        Func_5bc1d0(FindPlayerPed(-1), 0);
}

// 0x43b540
void Func_43b540() {
    SetStatValue(0x17, 1000.0f);
    if (FindPlayerPed(-1)->m_pedState != 0x32)
        Func_5bc1d0(FindPlayerPed(-1), 0);
}

// 0x43b580
void Func_43b580() {
    SetStatValue(0x15, 0.0f);
    SetStatValue(0x17, 0.0f);
    if (FindPlayerPed(-1)->m_pedState != 0x32)
        Func_5bc1d0(FindPlayerPed(-1), 0);
}

// 0x43b5d0
void Func_43b5d0() {
    int local[8];

    gCheatActive[39] = gCheatActive[39] == '\0';
    if ((bool)gCheatActive[39]) {
        local[3] = 0xfffffffe;
        local[4] = 0xfffffffe;
        local[5] = 0xfffffffe;
        local[6] = 0xfffffffe;
        local[7] = 0xfffffffe;
        local[0] = 0x52;
        local[1] = 0x53;
        local[2] = 0x54;
        SetPedSlots(local);
    }
    return;
}

// 0x43b630
void Func_43b630() {
    gCheatActive[41] = (gCheatActive[41] == 0);
    if (gCheatActive[41]) {
        int models[8];
        models[0] = 0x12;
        models[1] = 0x2d;
        models[2] = 0x8a;
        models[3] = 0x8b;
        models[4] = 0x8c;
        models[5] = 0xfffffffe;
        models[6] = 0xfffffffe;
        models[7] = 0xfffffffe;
        SetPedSlots(models);

        CPlayerPed* ped = FindPlayerPed(-1);
        ped->m_playerData->m_pPedClothesDesc->Func_5bbef0("torso", (const char*)0, 0);
        ped = FindPlayerPed(-1);
        ped->m_playerData->m_pPedClothesDesc->Func_5bbef0((const char*)"shortskhaki", (const char*)"shorts", 2);
        ped = FindPlayerPed(-1);
        ped->m_playerData->m_pPedClothesDesc->Func_5bbef0((const char*)"flipflop", (const char*)"flipflop", 3);
        ped = FindPlayerPed(-1);
        ped->m_playerData->m_pPedClothesDesc->Func_5bbef0((const char*)"glasses04dark", (const char*)"glasses04", 0xf);

        ped = FindPlayerPed(-1);
        if (ped->m_pedState != 0x32) {
            Func_5bc1d0(FindPlayerPed(-1), 0);
        }
        ForceWeatherNow(0);
        Func_43be70(0x29);
        ResortCarLists();
    }
}

// 0x43b760
void Func_43b760() {
    int local[8];

    gCheatActive[42] = gCheatActive[42] == '\0';
    if ((bool)gCheatActive[42]) {
        local[0] = 0x66;
        local[1] = 0x67;
        local[2] = 0x68;
        local[3] = 0x69;
        local[4] = 0x6a;
        local[5] = 0x6c;
        local[6] = 0x6d;
        local[7] = 0x6e;
        SetPedSlots(local);
    }
    return;
}

// 0x43b7d0
void Func_43b7d0() {
    g_c9d00b = (gCheatActive[43] = gCheatActive[43] == 0) != 0;
}

// 0x43b7f0
void Func_43b7f0() {
    CPlayerPed* uVar1;
    int* piVar2;
    char cVar3;
    int local[8];

    gCheatActive[45] = gCheatActive[45] == '\0';
    if ((bool)gCheatActive[45]) {
        local[0] = 0xf9;
        local[1] = 0x3f;
        local[2] = 0x40;
        local[3] = 0x4b;
        local[4] = 0xee;
        local[5] = 0x55;
        local[6] = 0xcf;
        local[7] = 0xfffffffe;
        SetPedSlots(local);
        uVar1 = FindPlayerPed(-1);
        uVar1->m_playerData->m_pPedClothesDesc->Func_5bbef0("gimpleg", "gimpleg", 0x11);
        uVar1 = FindPlayerPed(-1);
        if (uVar1->m_pedState != 0x32) {
            Func_5bc1d0(FindPlayerPed(-1), '\0');
        }
    }
    return;
}

// 0x43b8a0
void Func_43b8a0() {
    gCheatActive[46] = gCheatActive[46] == 0;
    if (gCheatActive[46]) {
        Func_43be70(0x2e);
        ResortCarLists();
    }
}

// 0x43b8d0
void Func_43b8d0() {
    gCheatActive[47] = gCheatActive[47] == 0;
    if (gCheatActive[47]) {
        Func_43be70(0x2f);
        ResortCarLists();
    }
}

// cheat 55: the clock to 00:00:00
// 0x43b900
void Func_43b900() {
    gCheatActive[55] = gCheatActive[55] == 0;
    if (gCheatActive[55]) {
        gClockHours = 0;
        gClockMinutes = 0;
        gClockSeconds = 0;
    }
}

// cheat 56: the clock to 21:00:00
// 0x43b930
void Func_43b930() {
    gCheatActive[56] = gCheatActive[56] == 0;
    if (gCheatActive[56]) {
        gClockHours = 0x15;
        gClockMinutes = 0;
        gClockSeconds = 0;
    }
}

// cheat 57: weather 0x10, rain and wind 1
// 0x43b960
void Func_43b960() {
    ForceWeatherNow(0x10);
    gWind = g_d0d074 = 1.0f;
}

// cheat 58
// 0x43b980
void ForceWeatherCheat_43b980() { ForceWeatherNow(0x13); }

// cheat 59: empty
// 0x43b990
void Func_43b990() {}

// 0x43b9a0
void Func_43b9a0() {
    RequestModel_408b00(0x173, 2);
    LoadAllRequestedModels_40fc00(0);
    ((CPed*)FindPlayerPed(-1))->GiveWeapon(0x2e, 0, 1);
    ((CPed*)FindPlayerPed(-1))->SetCurrentWeapon(0x2e);
}

// 0x43b9f0
void Func_43b9f0() {
    CPlayerPed* ped = FindPlayerPed(-1);
    if (((CPed*)ped)->GetIntelligence()->GetTaskJetPack() == 0) {
        CTask* task = new CTaskSimpleJetPack(0, 10.0f, 0, 0);
        CEventScriptCommand ev(3, task, false);
        CPlayerPed* p = FindPlayerPed(-1);
            CPedIntelligence* q = p->m_intelligence;
        q->GetEventGroup()->Add(&ev, false);
    }
}

// cheat 65: wanted level 0 (CWanted::CheatWantedLevel through 0x626b90), then the flag toggles
// 0x43bab0
void Func_43bab0() {
    FindPlayerPed(-1)->Func_626b90(0);
    gCheatActive[65] = gCheatActive[65] == 0;
}

// cheat 66: wanted level 6 (CWanted::CheatWantedLevel through 0x626b90)
// 0x43bae0
void WantedLevelMaxCheat_43bae0() { FindPlayerPed(-1)->Func_626b90(6); }

// 0x43bb00
void Func_43bb00() { gCheatActive[69] = gCheatActive[69] == 0; }

// 0x43bb10
void Func_43bb10() {
    gCheatActive[70] = (gCheatActive[70] == 0);
    if (gCheatActive[70]) {
        int models[8];
        models[0] = 0xa7;
        models[1] = 0xcd;
        models[2] = 0x108;
        models[3] = 0xfffffffe;
        models[4] = 0xfffffffe;
        models[5] = 0xfffffffe;
        models[6] = 0xfffffffe;
        models[7] = 0xfffffffe;
        SetPedSlots(models);

        CPlayerPed* ped = FindPlayerPed(-1);
        ped->m_playerData->m_pPedClothesDesc->Func_5bbef0("torso", "torso", 0);
        ped = FindPlayerPed(-1);
        ped->m_playerData->m_pPedClothesDesc->Func_5bbef0((const char*)"legsheart", "legs", 2);
        ped = FindPlayerPed(-1);
        ped->m_playerData->m_pPedClothesDesc->Func_5bbef0((const char*)"timberhike", (const char*)"bask1", 3);
        ped = FindPlayerPed(-1);
        ped->m_playerData->m_pPedClothesDesc->Func_5bbef0((const char*)"groucho", (const char*)"grouchos", 0xf);
        ped = FindPlayerPed(-1);
        ped->m_playerData->m_pPedClothesDesc->Func_5bbef0((const char*)"hairpink", "head", 1);

        ped = FindPlayerPed(-1);
        if (ped->m_pedState != 0x32) {
            Func_5bc1d0(FindPlayerPed(-1), 0);
        }
        Func_43be70(0x46);
        ResortCarLists();
        ForceWeatherNow(0);
        g_cdb1e8 = 1;
        return;
    }
    g_cdb1e8 = 0;
}

// 0x43bc70
void Func_43bc70() {
    gCheatActive[71] = gCheatActive[71] == 0;
    if (gCheatActive[71]) {
        CPickups::GivePlayerGoodiesWithPickUpMI(gModel_93fe44, 0);
        return;
    }
    FindPlayerPed(-1)->m_playerData->m_nPlayerFlags &= ~2u;
}

// 0x43bcb0
void Func_43bcb0() {
    gCheatActive[73] = gCheatActive[73] == 0;
    if (gCheatActive[73] && FindPlayerPed(-1)->m_weapons[4].type == 0) {
        FindPlayerPed(-1)->SetPendingWeapon(0x1c, 0x96);
        FindPlayerPed(-1)->SetCurrentWeapon(0x1c);
    }
}

// 0x43bd10
void Func_43bd10() { SetStatValue(0x16, 1000.0f); }

// 0x43bd30
void Func_43bd30() {
    SetStatValue(0x45, 1000.0f);
    SetStatValue(0x46, 1000.0f);
    SetStatValue(0x47, 1000.0f);
    SetStatValue(0x48, 1000.0f);
    SetStatValue(0x49, 1000.0f);
    SetStatValue(0x4a, 1000.0f);
    SetStatValue(0x4b, 1000.0f);
    SetStatValue(0x4c, 1000.0f);
    SetStatValue(0x4d, 1000.0f);
    SetStatValue(0x4e, 1000.0f);
    SetStatValue(0x4f, 1000.0f);
}

// 0x43be10
void Func_43be10() {
    SetStatValue(0xa0, 1000.0f);
    SetStatValue(0xdf, 1000.0f);
    SetStatValue(0xe5, 1000.0f);
    SetStatValue(0xe6, 1000.0f);
}

// rotation from x, y, z (keeping the position), or only the heading without a matrix
// 0x43be70 target: ?Func_43be70@@YAXH@Z
__declspec(noinline) void Func_43be70(int a0) {
    if (gCheatActive[41] && a0 != 41) {
        Func_43b630();
    }
    if (gCheatActive[46] && a0 != 46) {
        gCheatActive[46] = 0;
    }
    if (gCheatActive[47] && a0 != 47) {
        gCheatActive[47] = 0;
    }
    if (gCheatActive[70] && a0 != 70) {
        Func_43bb10();
    }
    if (gCheatActive[75] && a0 != 75) {
        Func_43c4e0();
        return;
    }
}

// 0x43bee0
void CPlaceable::SetOrientation(float x, float y, float z) {
    if (m_matrix) {
        CVector p = m_matrix->pos;
        m_matrix->SetRotateXYZ(x, y, z);
        m_matrix->pos += p;
        return;
    }
    m_placement.heading = z;
}

extern char g_bd6f3d;                       // 0xbd6f3d
unsigned gCheatHashes_914448[0x5c] = {0xde4b237d, 0xb22a28d1, 0x5a783fae, 0xeeccea2b, 0x42af1e28, 0x555fc201, 0x2a845345, 0xe1ef01ea, 0x771b83fc, 0x5bf12848, 0x44453a17, 0xfcff1d08, 0xb69e8532, 0x8b828076, 0xdd6ed9e9, 0xa290fd8c, 0x3484b5a7, 0x43db914e, 0xdbc0dd65, 0, 0xd08a30fe, 0x37bf1b4e, 0xb5d40866, 0xe63b0d99, 0x675b8945, 0x4987d5ee, 0x2e8f84e8, 0x1a9aa3d6, 0xe842f3bc, 0xd5c6a4e, 0x74d4fcb1, 0xb01d13b8, 0x66516ebc, 0x4b137e45, 0, 0x78520e33, 0x3a577325, 0xd4966d59, 0x5fd1b49d, 0xa7613f99, 0x1792d871, 0xcbc579df, 0x4fedccff, 0x44b34866, 0x2ef877db, 0x2781e797, 0x2bc1a045, 0xb2afe368, 0xfa8dd45b, 0x8ded75bd, 0x1a5526bc, 0xa48a770b, 0xb07d3b32, 0x80c1e54b, 0x5dad0087, 0x7f80b950, 0x6c0fa650, 0xf46f2fa4, 0x70164385, 0, 0x885d0b50, 0x151bdcb3, 0xadfa640a, 0xe57f96ce, 0x40cf761, 0xe1b33eb9, 0xfeda77f7, 0x8ca870dd, 0x9a629401, 0xf53ef5a5, 0xf2aa0c1d, 0xf36345a8, 0x8990d5e1, 0xb7013b1b, 0xcaec94ee, 0x31f0c3cc, 0xb3b3e72a, 0xc25cdbff, 0xd5cf4eff, 0x680416b1, 0xcf5fda18, 0xf01286e9, 0xa841cc0a, 0x31ea09cf, 0xe958788a, 0x2c83a7c, 0xe49c3ed4, 0x171ba8cc, 0x86988dae, 0x2bdd2fa1}; // 0x914448

extern char gCheated;                                       // 0x9e0cb4
unsigned GetUppercaseKey(const char* s);                    // 0x54d060
extern CText gText;                                         // 0x949960
void IncrementStat_572cd0(unsigned short stat, float v);     // 0x572cd0

// keys pressed this frame go to the front of the cheat string; every suffix (6 keys or more) of it is
// hashed against the cheat list: a hit shows CHEAT1 / CHEAT8, counts the stat 0x89 and runs (or toggles)
// the cheat
// 0x43bf50
void DoCheats() {
    for (int k = 0; k < 256; k++) {
        if (!gNewKeyState.standardKeys[k] || gOldKeyState.standardKeys[k] || g_bd6f3d)
            continue;
        for (int i = 0x1c; i >= 0; i--)
            gCheatString_9e0c38[i + 1] = gCheatString_9e0c38[i];
        gCheatString_9e0c38[0] = (char)k;
        gCheatString_9e0c38[0x1d] = 0;
        size_t n = strlen(gCheatString_9e0c38);
        if (n < 6)
            continue;
        char s[32];
        strcpy(s, gCheatString_9e0c38);
        for (int len = (int)n; len >= 6; len--) {
            unsigned h = GetUppercaseKey(s);
            for (int i = 0; i < 0x5c; i++) {
                if (gCheatHashes_914448[i] == h) {
                    SetHelpMessage(gText.Get(gCheatActive[i] ? "CHEAT8" : "CHEAT1"), 1, 0, 0);
                    IncrementStat_572cd0(0x89, 1.0f);
                    gCheated = 1;
                    if (gCheatFuncs_9142d8[i])
                        gCheatFuncs_9142d8[i]();
                    else
                        gCheatActive[i] = !gCheatActive[i];
                    gCheatString_9e0c38[0] = 0;
                    goto next_key;
                }
            }
            s[len - 1] = 0;
        }
    next_key:;
    }
}

// 0x43c0a0
void Func_43c0a0() {
    gCheatActive[14] = (gCheatActive[14] == 0);
    if (gCheatActive[14]) {
        int i = 4;
        do {
            SetPedRelationship(4, i, 0xfffff);
        } while (++i <= 0x16);
        ObjectPool<CPed>* pool = gPedPool;
        int idx = pool->size;
        if (idx != 0) {
            int offset = idx * 0x7c4;
            do {
                idx--;
                offset -= 0x7c4;
                if ((pool->flags[idx].free == 0) && (((CPed*)(&pool->objects[idx])) != 0)) {
                    CPed* ped = ((CPed*)(&pool->objects[idx]));
                    if (!ped->IsPlayer()) {
                        int j = 4;
                        do {
                            unsigned int mask = GetPedTypeBit(j);
                            ped->m_acquaintance.SetAsAcquaintance(4, mask);
                        } while (++j <= 0x16);
                        CEntity* nearest = ped->m_intelligence->m_pedScanner.GetClosestPedInRange();
                        if (nearest) {
                            CEventAcquaintancePedHate ev((CPed*)nearest);
                            ev.field_e = 1000;
                            ped->m_intelligence->GetEventGroup()->Add(&ev, false);
                        }
                    }
                }
            } while (idx != 0);
        }
    }
}

// 0x43c1f0
void BulkCall_43c1f0() {
    gCheatActive[15] = (gCheatActive[15] == 0);
    if (gCheatActive[15]) {
        ObjectPool<CPed>* pool = gPedPool;
        int idx = pool->size;
        if (idx != 0) {
            int offset = idx * 0x7c4;
            do {
                idx--;
                offset -= 0x7c4;
                if ((pool->flags[idx].free == 0) && (((CPed*)(&pool->objects[idx])) != 0)) {
                    CPed* ped = ((CPed*)(&pool->objects[idx]));
                    if (!ped->IsPlayer()) {
                        unsigned int mask = GetPedTypeBit(0);
                        ped->m_acquaintance.SetAsAcquaintance(4, mask); // offset was 0x4bc: asm 0x43c276 is lea ecx,[esi+0x4e0]
                        CPlayerPed* player = FindPlayerPed(-1);
                        CEventAcquaintancePedHate ev((CPed*)player);
                        ev.field_e = 1000;
                        ped->m_intelligence->GetEventGroup()->Add(&ev, false);
                    }
                }
            } while (idx != 0);
        }
    }
}

void SetStatValue(unsigned short stat, float v); // 0x570900 (Stats.cpp)
extern char g_c9d00b;                            // 0xc9d00b (Entity/Ped/PedPopulation.cpp)
extern float g_d0d074;                           // 0xd0d074 rain (Weather.cpp)
extern float gWind;                              // 0xd0d040 wind strength (Entity.cpp)
extern unsigned short gModel_93fe44;             // 0x93fe44 (unit_458e20.cpp)

// cheat 26: every vehicle in the pool blows up (CVehicle::BlowUpCar, vtable +0xa4)
// 0x43c300
void BlowUpCarsCheat_43c300() {
    ObjectPool<CVehiclePoolSlot>* pool = gVehiclePool;
    for (int i = pool->size; i;) {
        i--;
        if (!pool->flags[i].free) {
            CVehicle* v = &pool->objects[i];
            if (v)
                v->BlowUpCar(0, false);
        }
    }
}

// ---- the cheat table (0x9142d8, .data): ToggleCheat (0x43a770) and the cheat-string check call entry i; 0 = a cheat
// without a function (only its gCheatActive flag toggles). Entries from the exe's relocations; 0x43ca20-0x43cc10 are
// Conversations.cpp's (unit_43c620.h).
void (*gCheatFuncs_9142d8[0x5c])() = { // 0x9142d8
    Func_43a9b0, Func_43ac90, Func_43af30, Func_43b230,   // 0-3
    WantedLevelUpCheat_43b280, WantedLevelClearCheat_43b310, ForceWeatherCheat_43b330, ForceWeatherCheat_43b340,   // 4-7
    ForceWeatherCheat_43b350, ForceWeatherCheat_43b360, ForceWeatherCheat_43b370, 0,   // 8-11
    TimeScaleUpCheat_43b380, TimeScaleDownCheat_43b3b0, Func_43c0a0, BulkCall_43c1f0,   // 12-15
    0, SpawnVehicleCheat_43ca20, SpawnVehicleCheat_43ca30, SpawnVehicleCheat_43ca40,   // 16-19
    SpawnVehicleCheat_43ca50, SpawnVehicleCheat_43ca60, SpawnVehicleCheat_43ca70, SpawnVehicleCheat_43ca80,   // 20-23
    SpawnVehicleCheat_43ca90, SpawnVehicleCheat_43caa0, BlowUpCarsCheat_43c300, 0,   // 24-27
    0, Func_43b3e0, 0, 0,   // 28-31
    Func_43b4c0, Func_43b4e0, 0, 0,   // 32-35
    Func_43b500, Func_43b540, Func_43b580, Func_43b5d0,   // 36-39
    Func_43c350, Func_43b630, Func_43b760, Func_43b7d0,   // 40-43
    Func_43c3d0, Func_43b7f0, Func_43b8a0, Func_43b8d0,   // 44-47
    0, 0, SpawnVehicleCheat_43cab0, SpawnVehicleCheat_43cac0,   // 48-51
    0, 0, 0, Func_43b900,   // 52-55
    Func_43b930, Func_43b960, ForceWeatherCheat_43b980, Func_43b990,   // 56-59
    0, 0, 0, Func_43b9a0,   // 60-63
    Func_43b9f0, Func_43bab0, WantedLevelMaxCheat_43bae0, 0,   // 64-67
    0, Func_43bb00, Func_43bb10, Func_43bc70,   // 68-71
    0, Func_43bcb0, 0, Func_43c4e0,   // 72-75
    0, 0, 0, 0,   // 76-79
    0, Func_43bd10, Func_43bd30, Func_43be10,   // 80-83
    SpawnVehicleCheat_43cad0, SpawnVehicleCheat_43cae0, SpawnTankerAndTrailerCheat_43caf0, SpawnVehicleCheat_43cbf0,   // 84-87
    SpawnVehicleCheat_43cc00, SpawnVehicleCheat_43cc10, 0, 0,   // 88-91
};

// 0x43c350
void Func_43c350() {
    int local[8];

    gCheatActive[40] = gCheatActive[40] == '\0';
    if ((bool)gCheatActive[40]) {
        local[5] = 0xfffffffe;
        local[6] = 0xfffffffe;
        local[7] = 0xfffffffe;
        local[0] = 0x1b;
        local[1] = 0xa1;
        local[2] = 0x11f;
        local[3] = 0x11c;
        local[4] = 0xf8;
        SetPedSlots(local);
        BulkCall_43c1f0();
        gCheatActive[16] = 1;
        return;
    }
    gCheatActive[16] = 0;
    BulkCall_43c1f0();
    return;
}

void MoreBulkCall_43b160();                     // 0x43b160

// 0x43c3d0
void Func_43c3d0() {
    union {
        int v;
        bool b; // the same zero register as the bool argument of 0x40fc00 (an int converted would be tested)
    } zero = {}; // sic: zero kept in a register, see matching-patterns
    gCheatActive[44] = gCheatActive[44] == (char)zero.v;
    if (gCheatActive[44] != (char)zero.v) {
        int ids[8] = {0x75, 0x76, 0x78, -2, -2, -2, -2, -2}; // -2 is 0xfffffffe
        SetPedSlots(ids);
        if (gCheatActive[41] != (char)zero.v) {
            Func_43b630();
        }
        if (gCheatActive[46] != (char)zero.v) {
            gCheatActive[46] = (char)zero.v;
        }
        if (gCheatActive[47] != (char)zero.v) {
            gCheatActive[47] = (char)zero.v;
        }
        if (gCheatActive[70] != (char)zero.v) {
            Func_43bb10();
        }
        if (gCheatActive[75] != (char)zero.v) {
            Func_43c4e0();
        }
        ResortCarLists();
        if (gCheatActive[33] == (char)zero.v) {
            gCheatActive[32] = (char)zero.v;
            gCheatActive[33] = 1;
        }
        RequestModel_408b00(0x153, 2);
        LoadAllRequestedModels_40fc00(zero.b);
        ((CPed*)FindPlayerPed(-1))->GiveWeapon(8, zero.v, 1);
        ((CPed*)FindPlayerPed(-1))->SetCurrentWeapon(8);
        return;
    }
    if (gCheatActive[33] != (char)zero.v) {
        gCheatActive[33] = (char)zero.v;
    }
}

void ResortCarLists(); // 0x40bc10

// 0x43c4e0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void Func_43c4e0() {
    CPlayerPed* pvVar1;
    char cVar2;
    int local_24[8];

    gCheatActive[75] = gCheatActive[75] == '\0';
    if ((bool)gCheatActive[75]) {
        local_24[0] = 0xc4;
        local_24[1] = 0xc5;
        local_24[2] = 0xc6;
        local_24[3] = 0x9d;
        local_24[4] = 0x9e;
        local_24[5] = 0x9f;
        local_24[6] = 0xa0;
        local_24[7] = 0xa1;
        SetPedSlots(local_24);
        pvVar1 = FindPlayerPed(-1);
        pvVar1->m_playerData->m_pPedClothesDesc->Func_5bbef0("timberfawn", "bask1", 3);
        pvVar1 = FindPlayerPed(-1);
        pvVar1->m_playerData->m_pPedClothesDesc->Func_5bbef0("captruck", "captruck", 0x10);
        pvVar1 = FindPlayerPed(-1);
        pvVar1->m_playerData->m_pPedClothesDesc->Func_5bbef0("countrytr", "countrytr", 0x11);
        pvVar1 = FindPlayerPed(-1);
        if (pvVar1->m_pedState != 0x32) {
            Func_5bc1d0(FindPlayerPed(-1), (char)0);
        }
        if (gCheatActive[41] != '\0') {
            Func_43b630();
        }
        if (gCheatActive[46] != '\0') {
            gCheatActive[46] = '\0';
        }
        if (gCheatActive[47] != '\0') {
            gCheatActive[47] = '\0';
        }
        if (gCheatActive[70] != '\0') {
            Func_43bb10();
        }
        ResortCarLists();
    }
    return;
}

void SetModelIsDeletable_40a060(int);    // 0x40a060
void ResortCarLists();              // 0x40bc10
int GetPedTypeBit(int a0);   // 0x6251d0

// 0x899270 target: ??__Eg_9e0c0c@@YAXXZ
float g_9e0c0c = g_9141bc * 10.0; // 0x9e0c0c

void SetPedSlots(int* models); // 0x40ce10
void BulkCall_43c1f0();             // 0x43c1f0

// 0x43c620
CVehicle* SpawnVehicleCheat_43c620(int model) {
    CPed* player = (CPed*)FindPlayerPed(-1);
    if ((char)player->m_areaCode != 0)
        return 0;

    int usedCount = 0;
    int poolSize = gVehiclePool->size;
    if (poolSize > 0) {
        PoolFlags* byteMap = gVehiclePool->flags;
        for (int i = 0; i < poolSize; ++i) {
            if (!byteMap[i].free)
                ++usedCount;
        }
        if (usedCount > 50)
            return 0;
    }

    unsigned char flags = gStreamingInfo[model].flags;
    RequestModel_408b00(model, 2);
    LoadAllRequestedModels_40fc00(false);
    if (gStreamingInfo[model].loadState != 1)
        return 0;

    if ((flags & 2) == 0) {
        SetModelIsDeletable_40a060(model);
        SetModelTxdIsDeletable(model);
    }

    CVehicle* veh = 0;
    switch (((CVehicleModelInfo*)gModelInfos[model])->m_nVehicleType) {
        case 1:
            veh = new CMonsterTruck(model, 1);
            break;
        case 2:
            veh = new CQuadBike(model, 1);
            break;
        case 3:
            veh = new CHeli(model, 1);
            break;
        case 4:
            veh = new CPlane(model, 1);
            break;
        case 5:
            veh = new CBoat(model, 1);
            break;
        case 9:
            veh = new CBike(model, 1);
            ((CBike*)veh)->m_bikeFlags |= 0x10;
            break;
        case 10:
            veh = new CBmx(model, 1);
            ((CBike*)veh)->m_bikeFlags |= 0x10;
            break;
        case 11:
            veh = new CTrailer(model, 1);
            break;
        default:
            veh = new CAutomobile(model, 1, true);
            break;
    }

    if (veh) {
        short vehModel = veh->m_modelIndex;
        float dist = gModelInfos[vehModel]->m_pColModel->m_boundSphere.m_radius + 2.0;
        CPed* p = ((CPed*)FindPlayerPed(-1));
        CVector* pPos = p->m_matrix ? &p->m_matrix->pos : p->m_placement.GetPos();
        CVector pos = *pPos;
        CMatrixLink* pMat = ((CPed*)FindPlayerPed(-1))->m_matrix;
        pos.x += pMat->up.x * dist;
        pos.y += pMat->up.y * dist;
        pos.z += pMat->up.z * dist;

        veh->SetPosnV(&pos);
        float heading = ((CPed*)FindPlayerPed(-1))->m_fCurrentRotation + 1.5707963705062866;
        veh->SetOrientation(0.0f, 0.0f, heading);
        veh->m_typeStatus = (veh->m_typeStatus & 7) | 0x20;
        veh->m_nDoorLock = 1;
        WorldAdd(veh);
        ClearSpaceForMissionEntity_48bfe0(&pos, veh);

        int subClass = veh->m_nVehicleType;
        if (subClass == 9) {
            ((CBike*)veh)->PlaceOnRoadProperly();
            return veh;
        }
        if (subClass != 5) {
            ((CAutomobile*)veh)->AutomobileSetup();
        }
    }
    return veh;
}

// cheats 17-25, 50, 51, 84, 85, 87-89 (the table 0x9142d8): each spawns one vehicle model with 0x43c620
// 0x43ca20
void SpawnVehicleCheat_43ca20() { SpawnVehicleCheat_43c620(0x1b0); }

// 0x43ca30
void SpawnVehicleCheat_43ca30() { SpawnVehicleCheat_43c620(0x1f8); }

// 0x43ca40
void SpawnVehicleCheat_43ca40() { SpawnVehicleCheat_43c620(0x1f9); }

// 0x43ca50
void SpawnVehicleCheat_43ca50() { SpawnVehicleCheat_43c620(0x1f6); }

// 0x43ca60
void SpawnVehicleCheat_43ca60() { SpawnVehicleCheat_43c620(0x1f7); }

// 0x43ca70
void SpawnVehicleCheat_43ca70() { SpawnVehicleCheat_43c620(0x1ba); }

// 0x43ca80
void SpawnVehicleCheat_43ca80() { SpawnVehicleCheat_43c620(0x199); }

// 0x43ca90
void SpawnVehicleCheat_43ca90() { SpawnVehicleCheat_43c620(0x198); }

// 0x43caa0
void SpawnVehicleCheat_43caa0() { SpawnVehicleCheat_43c620(0x1c9); }

// 0x43cab0
void SpawnVehicleCheat_43cab0() { SpawnVehicleCheat_43c620(0x208); }

// 0x43cac0
void SpawnVehicleCheat_43cac0() { SpawnVehicleCheat_43c620(0x21b); }

// 0x43cad0
void SpawnVehicleCheat_43cad0() { SpawnVehicleCheat_43c620(0x1a9); }

// 0x43cae0
void SpawnVehicleCheat_43cae0() { SpawnVehicleCheat_43c620(0x1d7); }

// 0x43caf0
void SpawnTankerAndTrailerCheat_43caf0() {
    CVehicle* cab = SpawnVehicleCheat_43c620(0x202);
    if (!cab)
        return;

    RequestModel_408b00(0x248, 0);
    LoadAllRequestedModels_40fc00(false);
    if (gStreamingInfo[0x248].loadState != 1)
        return;

    CTrailer* trailer = new CTrailer(0x248, 1);
    if (!trailer)
        return;

    CVector* cabPos = cab->m_matrix
                          ? &cab->m_matrix->pos
                          : cab->m_placement.GetPos();
    ((CVehicle*)trailer)->SetPosnV(cabPos);
    ((CVehicle*)trailer)->SetOrientation(0.0f, 0.0f, 3.4906585f);
    trailer->m_typeStatus = (trailer->m_typeStatus & 7) | 0x20;
    WorldAdd(trailer);
    trailer->SetTowLink((CAutomobile*)cab, 1); // the virtual at slot 61 (0xf4), CTrailer::SetTowLink
}

// 0x43cbf0
void SpawnVehicleCheat_43cbf0() { SpawnVehicleCheat_43c620(0x1e6); }

// 0x43cc00
void SpawnVehicleCheat_43cc00() { SpawnVehicleCheat_43c620(0x201); }

// 0x43cc10
void SpawnVehicleCheat_43cc10() { SpawnVehicleCheat_43c620(0x22c); }
