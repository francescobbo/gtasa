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
char gCheatString[30]; // 0x9e0c38 typed keys, newest first; name: Android CCheat::m_CheatString
char gCheated; // 0x9e0cb4

void NinjaCheat();
void VillagePeopleCheat();
__declspec(noinline) void Func_43be70(int a0);
extern unsigned gCheatHashes_914448[0x5c];
extern float gTimeScale;
extern char gCheated;
extern char gCheatString[30];
// declarations of the functions and externs of the original unit (one line each, no member functions)
void BeachPartyCheat();
void FunhouseCheat();
void CountrysideInvasionCheat();
void ReleaseWeather();
extern float gTimeScale;
void UpdateVehicleRoadCollision_423650(CVehicle* vehicle);
void SteerAICarWithPhysicsFollowPath(CVehicle* vehicle, float* steer, float* gas, float* brake, char* handbrake);
CVector* FindPlayerCoors(CVector* out, int player);
void JoinCarWithRoadAccordingToMission(CVehicle* v);
float FindMaxSteerAngle(CVehicle* v);
extern char gUseCarAI[16];
extern float gTimeStep;
void SteerAIHeliTowardsTargetCoors(CHeli* veh);
void SetPlaneHeadingToDestination(CVehicle* param_1);
void GetAIHeliToAttackPlayer(CHeli* veh);
void GetAIPlaneToAttackPlayer(CVehicle* param_1);
void FlyAIPlaneInCertainDirection(CVehicle* obj);
void Func_424f10(CVehicle* param_1);
void GetAIHeliToFlyInDirection(CHeli* p0);
void SteerAIHeliToFollowEntity(CHeli* veh);
void SteerAIHeliAsPoliceHeli(CHeli* veh);
void SteerAIHeliFlyingAwayFromPlayer(CVehicle* param_1);
void SteerAIHeliToLand(CHeli* veh);
void SteerAIHeliToKeepEntityInView(CHeli* veh);
void Func_424fb0(CPlane* p0);
void Func_425020(CHeli* p0);
void GetAIPlaneToDoDogFight(CHeli* veh);
void GetAIPlaneToDoDogFightAgainstPlayer(CVehicle* param_1);
void SteerAICarParkPerpendicular(CVehicle* veh, float* steer, float* gas, float* brake, char* handbrake);
void SteerAIBoatWithPhysicsHeadingForTarget(CVehicle* veh_, float tx, float ty, float* steer, float* gas, float* brake);
void SteerAIBoatWithPhysicsAttackingPlayer(CVehicle* veh_, float* steer, float* gas, float* brake, char* handbrake);
void SteerAIBoatWithPhysicsCirclingPlayer(CVehicle* veh_, float* steer, float* gas, float* brake, char* handbrake);
void SteerAICarWithPhysicsFollowPath_Racing(CBmx* veh_, float* steer, float* gas, float* brake, char* handbrake);
void SteerAICarWithPhysicsFollowPreRecordedPath(CVehicle* veh_, float* steer, float* gas, float* brake, char* handbrake);
void Func_423fc0(CPhysical* p1, unsigned* out0, float* out1, float* out2, char* out3);
CVector* FindPlayerSpeed(int player);
CPhysical* FindPlayerEntity(int player);
CVector* MultiplyMatrixWithVector(CVector* out, CMatrix* m, CVector* v);
void SteerAICarParkParallel(CVehicle* veh, float* steer, float* gas, float* brake, char* handbrake);
extern void (*gCheatFunctions[0x5c])();
extern char gCheatActive[0x5c];
extern char gCutsceneRunning;
extern char gCheated;
unsigned GetUppercaseKey(const char* s);
extern CText gText;
void IncrementStat(unsigned short stat, float v);
void SetPedSlots(int* models);
void EverybodyAttacksPlayerCheat();
void MoreBulkCall_43b160();
void RebuildPlayerClothes(CPed*, char);
void RequestModel(int, int);
void ResortCarLists();
void SetModelIsDeletable(int);
int GetPedTypeBit(int a0);
void SetStatValue(unsigned short stat, float v);
extern char gOnlyCreateRandomGangMembers;
extern float gRain;
extern float gWind;
extern unsigned short gModel_93fe44;
extern CAudioEngine AudioEngine;
void RequestModel(int model, int flags);
void LoadAllRequestedModels(bool onlyPriority);
void SetModelIsDeletable(int model);
void SetModelTxdIsDeletable(int model);
extern int gAwkwardSayStatus;
void ReleasePlayerConversation();
extern unsigned char gClockHours;
float GetStatValue(unsigned short stat);
int RandomRange(int lo, int hi);
bool RequestPlayerConversation(CPed* ped);
void StrUpper(char* key);
extern char gStatNameBuf[356];
void ClearScriptTimers();
void PrintMessage(char* text, unsigned duration, short flag, char addToBrief);
void PrintMessageNow(const char* text, int time, short style, char brief);
float DistToLine2D(float px, float py, float dx, float dy, float qx, float qy);


extern char gCheatActive[0x5c]; // 0x9e0c58
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is Android's handlingMgr.h: static const GAME_ACCELERATION_CONST).
extern float gGameAccelerationConst_Cheats; // 0x9141bc
void SetPedSlots(int* models); // 0x40ce10
void RebuildPlayerClothes(CPed*, char);                   // 0x5bc1d0
void RequestModel(int, int);    // 0x408b00
void SetPedSlots(int* models); // 0x40ce10
void ResortCarLists();    // 0x40bc10
extern char gCutsceneRunning;                       // 0xbd6f3d
unsigned gCheatHashes_914448[0x5c] = {0xde4b237d, 0xb22a28d1, 0x5a783fae, 0xeeccea2b, 0x42af1e28, 0x555fc201, 0x2a845345, 0xe1ef01ea, 0x771b83fc, 0x5bf12848, 0x44453a17, 0xfcff1d08, 0xb69e8532, 0x8b828076, 0xdd6ed9e9, 0xa290fd8c, 0x3484b5a7, 0x43db914e, 0xdbc0dd65, 0, 0xd08a30fe, 0x37bf1b4e, 0xb5d40866, 0xe63b0d99, 0x675b8945, 0x4987d5ee, 0x2e8f84e8, 0x1a9aa3d6, 0xe842f3bc, 0xd5c6a4e, 0x74d4fcb1, 0xb01d13b8, 0x66516ebc, 0x4b137e45, 0, 0x78520e33, 0x3a577325, 0xd4966d59, 0x5fd1b49d, 0xa7613f99, 0x1792d871, 0xcbc579df, 0x4fedccff, 0x44b34866, 0x2ef877db, 0x2781e797, 0x2bc1a045, 0xb2afe368, 0xfa8dd45b, 0x8ded75bd, 0x1a5526bc, 0xa48a770b, 0xb07d3b32, 0x80c1e54b, 0x5dad0087, 0x7f80b950, 0x6c0fa650, 0xf46f2fa4, 0x70164385, 0, 0x885d0b50, 0x151bdcb3, 0xadfa640a, 0xe57f96ce, 0x40cf761, 0xe1b33eb9, 0xfeda77f7, 0x8ca870dd, 0x9a629401, 0xf53ef5a5, 0xf2aa0c1d, 0xf36345a8, 0x8990d5e1, 0xb7013b1b, 0xcaec94ee, 0x31f0c3cc, 0xb3b3e72a, 0xc25cdbff, 0xd5cf4eff, 0x680416b1, 0xcf5fda18, 0xf01286e9, 0xa841cc0a, 0x31ea09cf, 0xe958788a, 0x2c83a7c, 0xe49c3ed4, 0x171ba8cc, 0x86988dae, 0x2bdd2fa1}; // 0x914448
extern char gCheated;                                       // 0x9e0cb4
unsigned GetUppercaseKey(const char* s);                    // 0x54d060
extern CText gText;                                         // 0x949960
void IncrementStat(unsigned short stat, float v);     // 0x572cd0
void SetStatValue(unsigned short stat, float v); // 0x570900 (Stats.cpp)
extern char gOnlyCreateRandomGangMembers;                            // 0xc9d00b (Entity/Ped/PedPopulation.cpp)
extern float gRain;                           // 0xd0d074 rain (Weather.cpp)
extern float gWind;                              // 0xd0d040 wind strength (Entity.cpp)
extern unsigned short gModel_93fe44;             // 0x93fe44 (unit_458e20.cpp)
void MoreBulkCall_43b160();                     // 0x43b160
void ResortCarLists(); // 0x40bc10
void SetModelIsDeletable(int);    // 0x40a060
void ResortCarLists();              // 0x40bc10
int GetPedTypeBit(int a0);   // 0x6251d0
// 0x899270 target: ??__EgGameAccelerationConstX10_Cheats@@YAXXZ
float gGameAccelerationConstX10_Cheats = gGameAccelerationConst_Cheats * 10.0; // 0x9e0c0c
void SetPedSlots(int* models); // 0x40ce10
void EverybodyAttacksPlayerCheat();             // 0x43c1f0

// 0x43a770
void ToggleCheat(int index) {
    if (gCheatFunctions[index])
        gCheatFunctions[index]();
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

// no caller; the receiver is inferred from the offset and from the neighbour 0x43a810, which reads +0x480: both are CPed members
// 0x43a800
void CPed::DeadCode_43a800(void* a0) { m_pGunflashObject = a0; }

// a getter Ghidra missed (no caller; the receiver is inferred from the offset)
// 0x43a810
CPlayerPedData* CPed::DeadCode_43a810() { return m_playerData; }

// name: Android CCheat::ResetCheats
// 0x43a850
void ResetCheats() {
    memset(gCheatActive, 0, sizeof gCheatActive);
    ReleaseWeather();
    gTimeScale = 1.0f;
    gCheatString[0] = 0;
    gCheated = 0;
}

// 0x43a880
void Func_43a880(char key) {
    if (gCutsceneRunning)
        return;
    for (int i = 0x1c; i >= 0; i--)
        gCheatString[i + 1] = gCheatString[i];
    gCheatString[0] = key;
    gCheatString[0x1d] = 0;
    size_t total = strlen(gCheatString);
    if (total < 6)
        return;
    char s[32];
    strcpy(s, gCheatString);
    for (int len = (int)total; len >= 6; len--) {
        unsigned h = GetUppercaseKey(s);
        for (int i = 0; i < 0x5c; i++) {
            if (gCheatHashes_914448[i] == h) {
                // two calls, not a ternary argument: matches the original's pushes
                if (gCheatActive[i])
                    SetHelpMessage(gText.Get("CHEAT8"), 1, 0, 0);
                else
                    SetHelpMessage(gText.Get("CHEAT1"), 1, 0, 0);
                IncrementStat(0x89, 1.0f);
                gCheated = 1;
                if (gCheatFunctions[i]) {
                    gCheatFunctions[i]();
                } else {
                    gCheatActive[i] = !gCheatActive[i];
                }
                gCheatString[0] = 0;
                return;
            }
        }
        s[len - 1] = 0;
    }
}

// 0x43a9b0
void WeaponCheat1() {
    RequestModel(0x14b, 2);
    RequestModel(0x150, 2);
    RequestModel(0x158, 2);
    RequestModel(0x15a, 2);
    RequestModel(0x15d, 2);
    RequestModel(0x160, 2);
    RequestModel(0x163, 2);
    RequestModel(0x165, 2);
    RequestModel(0x167, 2);
    RequestModel(0x16d, 2);
    LoadAllRequestedModels(0);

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

    SetModelIsDeletable(0x14b);
    SetModelIsDeletable(0x160);
    SetModelIsDeletable(0x150);
    SetModelIsDeletable(0x158);
    SetModelIsDeletable(0x15d);
    SetModelIsDeletable(0x163);
    SetModelIsDeletable(0x165);
    SetModelIsDeletable(0x167);
    SetModelIsDeletable(0x16d);
}

// 0x43ac90
void WeaponCheat2() {
    RequestModel(0x14f, 2);
    RequestModel(0x156, 2);
    RequestModel(0x15c, 2);
    RequestModel(0x15e, 2);
    RequestModel(0x174, 2);
    RequestModel(0x164, 2);
    RequestModel(0x166, 2);
    RequestModel(0x169, 2);
    RequestModel(0x16e, 2);
    LoadAllRequestedModels(0);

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

    SetModelIsDeletable(0x14f);
    SetModelIsDeletable(0x156);
    SetModelIsDeletable(0x15c);
    SetModelIsDeletable(0x15e);
    SetModelIsDeletable(0x174);
    SetModelIsDeletable(0x164);
    SetModelIsDeletable(0x166);
    SetModelIsDeletable(0x169);
    SetModelIsDeletable(0x16e);
}

// cheat 2: the third weapon set (the same shape as 0x43a9b0 and 0x43ac90)
// 0x43af30
void WeaponCheat3() {
    RequestModel(0x155, 2);
    RequestModel(0x15b, 2);
    RequestModel(0x15f, 2);
    RequestModel(0x161, 2);
    RequestModel(0x164, 2);
    RequestModel(0x168, 2);
    RequestModel(0x16b, 2);
    RequestModel(0x16c, 2);
    LoadAllRequestedModels(0);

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

    SetModelIsDeletable(0x155);
    SetModelIsDeletable(0x15b);
    SetModelIsDeletable(0x15f);
    SetModelIsDeletable(0x161);
    SetModelIsDeletable(0x164);
    SetModelIsDeletable(0x168);
    SetModelIsDeletable(0x16b);
    SetModelIsDeletable(0x16c);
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
void MoneyArmourHealthCheat() {
    int uVar1;

    gPlayerInfos[(unsigned int)gPlayerIndex].m_nMoney = gPlayerInfos[(unsigned int)gPlayerIndex].m_nMoney + 250000;
    uVar1 = (int)gPlayerInfos[0].m_nMaxArmour;
    FindPlayerPed(-1)->m_fArmour = (float)uVar1;
    MoreBulkCall_43b160();
    return;
}

// cheat 4: the wanted level + 2, at most 6 (CWanted::CheatWantedLevel through 0x626b90; the min is a macro:
// the original reads the level again for the result)
// 0x43b280
void WantedLevelUpCheat() {
#define MIN_43b280(a, b) ((a) < (b) ? (a) : (b))
    FindPlayerPed(-1)->Func_626b90(MIN_43b280(PlayerWanted_43b280(FindPlayerPed(-1))->m_WantedLevel + 2, 6));
#undef MIN_43b280
}

// cheat 5: wanted level 0 (CWanted::CheatWantedLevel through 0x626b90)
// 0x43b310
void WantedLevelDownCheat() { FindPlayerPed(-1)->Func_626b90(0); }

// cheats 6-10: force a weather type (ForceWeatherNow)
// 0x43b330
void SunnyWeatherCheat() { ForceWeatherNow(1); }

// 0x43b340
void ExtraSunnyWeatherCheat() { ForceWeatherNow(0); }

// 0x43b350
void CloudyWeatherCheat() { ForceWeatherNow(4); }

// 0x43b360
void RainyWeatherCheat() { ForceWeatherNow(0x10); }

// 0x43b370
void FoggyWeatherCheat() { ForceWeatherNow(9); }

// cheat 12: the time scale doubles, up to 4
// 0x43b380
void FastTimeCheat() {
    if (gTimeScale < 4.0f)
        gTimeScale = gTimeScale + gTimeScale;
}

// cheat 13: the time scale halves, down to 0.25
// 0x43b3b0
void SlowTimeCheat() {
    if (gTimeScale > 0.25f)
        gTimeScale = gTimeScale * 0.5;
}

// 0x43b3e0 target: ?SuicideCheat@@YAXXZ
void SuicideCheat() {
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

// cheats 32 and 33 exclude each other
// 0x43b4c0
void PinkCarsCheat() {
    gCheatActive[32] = gCheatActive[32] == 0;
    if (gCheatActive[32])
        gCheatActive[33] = 0;
}

// 0x43b4e0
void BlackCarsCheat() {
    gCheatActive[33] = gCheatActive[33] == 0;
    if (gCheatActive[33])
        gCheatActive[32] = 0;
}

// cheats 36-38: stats 0x15 / 0x17 (SetStatValue), then the player's look is rebuilt
// 0x43b500
void FatCheat() {
    SetStatValue(0x15, 1000.0f);
    if (FindPlayerPed(-1)->m_pedState != 0x32)
        RebuildPlayerClothes(FindPlayerPed(-1), 0);
}

// 0x43b540
void MuscleCheat() {
    SetStatValue(0x17, 1000.0f);
    if (FindPlayerPed(-1)->m_pedState != 0x32)
        RebuildPlayerClothes(FindPlayerPed(-1), 0);
}

// 0x43b580
void SkinnyCheat() {
    SetStatValue(0x15, 0.0f);
    SetStatValue(0x17, 0.0f);
    if (FindPlayerPed(-1)->m_pedState != 0x32)
        RebuildPlayerClothes(FindPlayerPed(-1), 0);
}

// 0x43b5d0
void ElvisLivesCheat() {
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
void BeachPartyCheat() {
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
            RebuildPlayerClothes(FindPlayerPed(-1), 0);
        }
        ForceWeatherNow(0);
        Func_43be70(0x29);
        ResortCarLists();
    }
}

// 0x43b760
void GangsCheat() {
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
void GangLandCheat() {
    gOnlyCreateRandomGangMembers = (gCheatActive[43] = gCheatActive[43] == 0) != 0;
}

// 0x43b7f0
void LoveConquersAllCheat() {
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
            RebuildPlayerClothes(FindPlayerPed(-1), '\0');
        }
    }
    return;
}

// 0x43b8a0
void AllCarsAreShitCheat() {
    gCheatActive[46] = gCheatActive[46] == 0;
    if (gCheatActive[46]) {
        Func_43be70(0x2e);
        ResortCarLists();
    }
}

// 0x43b8d0
void AllCarsAreGreatCheat() {
    gCheatActive[47] = gCheatActive[47] == 0;
    if (gCheatActive[47]) {
        Func_43be70(0x2f);
        ResortCarLists();
    }
}

// cheat 55: the clock to 00:00:00
// 0x43b900
void MidnightCheat() {
    gCheatActive[55] = gCheatActive[55] == 0;
    if (gCheatActive[55]) {
        gClockHours = 0;
        gClockMinutes = 0;
        gClockSeconds = 0;
    }
}

// cheat 56: the clock to 21:00:00
// 0x43b930
void DuskCheat() {
    gCheatActive[56] = gCheatActive[56] == 0;
    if (gCheatActive[56]) {
        gClockHours = 0x15;
        gClockMinutes = 0;
        gClockSeconds = 0;
    }
}

// cheat 57: weather 0x10, rain and wind 1
// 0x43b960
void StormCheat() {
    ForceWeatherNow(0x10);
    gWind = gRain = 1.0f;
}

// cheat 58
// 0x43b980
void SandstormCheat() { ForceWeatherNow(0x13); }

// cheat 59: empty
// 0x43b990
void PredatorCheat() {}

// 0x43b9a0
void ParachuteCheat() {
    RequestModel(0x173, 2);
    LoadAllRequestedModels(0);
    FindPlayerPed(-1)->GiveWeapon(0x2e, 0, 1);
    FindPlayerPed(-1)->SetCurrentWeapon(0x2e);
}

// 0x43b9f0
void JetpackCheat() {
    CPlayerPed* ped = FindPlayerPed(-1);
    if (ped->GetIntelligence()->GetTaskJetPack() == 0) {
        CTask* task = new CTaskSimpleJetPack(0, 10.0f, 0, 0);
        CEventScriptCommand ev(3, task, false);
        CPlayerPed* p = FindPlayerPed(-1);
            CPedIntelligence* q = p->m_intelligence;
        q->GetEventGroup()->Add(&ev, false);
    }
}

// cheat 65: wanted level 0 (CWanted::CheatWantedLevel through 0x626b90), then the flag toggles
// 0x43bab0
void NotWantedCheat() {
    FindPlayerPed(-1)->Func_626b90(0);
    gCheatActive[65] = gCheatActive[65] == 0;
}

// cheat 66: wanted level 6 (CWanted::CheatWantedLevel through 0x626b90)
// 0x43bae0
void WantedCheat() { FindPlayerPed(-1)->Func_626b90(6); }

// 0x43bb00
void RiotCheat() { gCheatActive[69] = gCheatActive[69] == 0; }

// 0x43bb10
void FunhouseCheat() {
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
            RebuildPlayerClothes(FindPlayerPed(-1), 0);
        }
        Func_43be70(0x46);
        ResortCarLists();
        ForceWeatherNow(0);
        gHeatHazeFX = 1;
        return;
    }
    gHeatHazeFX = 0;
}

// 0x43bc70
void AdrenalineCheat() {
    gCheatActive[71] = gCheatActive[71] == 0;
    if (gCheatActive[71]) {
        CPickups::GivePlayerGoodiesWithPickUpMI(gModel_93fe44, 0);
        return;
    }
    FindPlayerPed(-1)->m_playerData->m_nPlayerFlags &= ~2u;
}

// 0x43bcb0
void DrivebyCheat() {
    gCheatActive[73] = gCheatActive[73] == 0;
    if (gCheatActive[73] && FindPlayerPed(-1)->m_weapons[4].type == 0) {
        FindPlayerPed(-1)->SetPendingWeapon(0x1c, 0x96);
        FindPlayerPed(-1)->SetCurrentWeapon(0x1c);
    }
}

// 0x43bd10
void StaminaCheat() { SetStatValue(0x16, 1000.0f); }

// 0x43bd30
void WeaponSkillsCheat() {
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
void VehicleSkillsCheat() {
    SetStatValue(0xa0, 1000.0f);
    SetStatValue(0xdf, 1000.0f);
    SetStatValue(0xe5, 1000.0f);
    SetStatValue(0xe6, 1000.0f);
}

// rotation from x, y, z (keeping the position), or only the heading without a matrix
// 0x43be70 target: ?Func_43be70@@YAXH@Z
__declspec(noinline) void Func_43be70(int a0) {
    if (gCheatActive[41] && a0 != 41) {
        BeachPartyCheat();
    }
    if (gCheatActive[46] && a0 != 46) {
        gCheatActive[46] = 0;
    }
    if (gCheatActive[47] && a0 != 47) {
        gCheatActive[47] = 0;
    }
    if (gCheatActive[70] && a0 != 70) {
        FunhouseCheat();
    }
    if (gCheatActive[75] && a0 != 75) {
        CountrysideInvasionCheat();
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

// keys pressed this frame go to the front of the cheat string; every suffix (6 keys or more) of it is
// hashed against the cheat list: a hit shows CHEAT1 / CHEAT8, counts the stat 0x89 and runs (or toggles)
// the cheat
// 0x43bf50
void DoCheats() {
    for (int k = 0; k < 256; k++) {
        if (!gNewKeyState.standardKeys[k] || gOldKeyState.standardKeys[k] || gCutsceneRunning)
            continue;
        for (int i = 0x1c; i >= 0; i--)
            gCheatString[i + 1] = gCheatString[i];
        gCheatString[0] = (char)k;
        gCheatString[0x1d] = 0;
        size_t n = strlen(gCheatString);
        if (n < 6)
            continue;
        char s[32];
        strcpy(s, gCheatString);
        for (int len = (int)n; len >= 6; len--) {
            unsigned h = GetUppercaseKey(s);
            for (int i = 0; i < 0x5c; i++) {
                if (gCheatHashes_914448[i] == h) {
                    SetHelpMessage(gText.Get(gCheatActive[i] ? "CHEAT8" : "CHEAT1"), 1, 0, 0);
                    IncrementStat(0x89, 1.0f);
                    gCheated = 1;
                    if (gCheatFunctions[i])
                        gCheatFunctions[i]();
                    else
                        gCheatActive[i] = !gCheatActive[i];
                    gCheatString[0] = 0;
                    goto next_key;
                }
            }
            s[len - 1] = 0;
        }
    next_key:;
    }
}

// 0x43c0a0
void MayhemCheat() {
    gCheatActive[14] = (gCheatActive[14] == 0);
    if (gCheatActive[14]) {
        int i = 4;
        do {
            SetPedRelationship(4, i, 0xfffff);
        } while (++i <= 0x16);
        ObjectPool<CPed>* pool = gPedPool;
        int idx = pool->size;
        if (idx != 0) {
            do {
                idx--;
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
void EverybodyAttacksPlayerCheat() {
    gCheatActive[15] = (gCheatActive[15] == 0);
    if (gCheatActive[15]) {
        ObjectPool<CPed>* pool = gPedPool;
        int idx = pool->size;
        if (idx != 0) {
            do {
                idx--;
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

// cheat 26: every vehicle in the pool blows up (CVehicle::BlowUpCar, vtable +0xa4)
// 0x43c300
void BlowUpCarsCheat() {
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
// Handler names: Android CCheat::*, matched by table position and body (the PC table lacks the mobile-only cheats and TheGamblerCheat).
void (*gCheatFunctions[0x5c])() = { // 0x9142d8 name: Android CCheat::m_aCheatFunctions
    WeaponCheat1, WeaponCheat2, WeaponCheat3, MoneyArmourHealthCheat,   // 0-3
    WantedLevelUpCheat, WantedLevelDownCheat, SunnyWeatherCheat, ExtraSunnyWeatherCheat,   // 4-7
    CloudyWeatherCheat, RainyWeatherCheat, FoggyWeatherCheat, 0,   // 8-11
    FastTimeCheat, SlowTimeCheat, MayhemCheat, EverybodyAttacksPlayerCheat,   // 12-15
    0, TankCheat, StockCarCheat, StockCar2Cheat,   // 16-19
    StockCar3Cheat, StockCar4Cheat, HearseCheat, LovefistCheat,   // 20-23
    TrashmasterCheat, GolfcartCheat, BlowUpCarsCheat, 0,   // 24-27
    0, SuicideCheat, 0, 0,   // 28-31
    PinkCarsCheat, BlackCarsCheat, 0, 0,   // 32-35
    FatCheat, MuscleCheat, SkinnyCheat, ElvisLivesCheat,   // 36-39
    VillagePeopleCheat, BeachPartyCheat, GangsCheat, GangLandCheat,   // 40-43
    NinjaCheat, LoveConquersAllCheat, AllCarsAreShitCheat, AllCarsAreGreatCheat,   // 44-47
    0, 0, FlyboyCheat, VortexCheat,   // 48-51
    0, 0, 0, MidnightCheat,   // 52-55
    DuskCheat, StormCheat, SandstormCheat, PredatorCheat,   // 56-59
    0, 0, 0, ParachuteCheat,   // 60-63
    JetpackCheat, NotWantedCheat, WantedCheat, 0,   // 64-67
    0, RiotCheat, FunhouseCheat, AdrenalineCheat,   // 68-71
    0, DrivebyCheat, 0, CountrysideInvasionCheat,   // 72-75
    0, 0, 0, 0,   // 76-79
    0, StaminaCheat, WeaponSkillsCheat, VehicleSkillsCheat,   // 80-83
    ApacheCheat, QuadCheat, TankerCheat, DozerCheat,   // 84-87
    StuntPlaneCheat, MonsterTruckCheat, 0, 0,   // 88-91
};

// 0x43c350
void VillagePeopleCheat() {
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
        EverybodyAttacksPlayerCheat();
        gCheatActive[16] = 1;
        return;
    }
    gCheatActive[16] = 0;
    EverybodyAttacksPlayerCheat();
    return;
}

// 0x43c3d0
void NinjaCheat() {
    union {
        int v;
        bool b; // the same zero register as the bool argument of 0x40fc00 (an int converted would be tested)
    } zero = {}; // sic: zero kept in a register, see matching-patterns
    gCheatActive[44] = gCheatActive[44] == (char)zero.v;
    if (gCheatActive[44] != (char)zero.v) {
        int ids[8] = {0x75, 0x76, 0x78, -2, -2, -2, -2, -2}; // -2 is 0xfffffffe
        SetPedSlots(ids);
        if (gCheatActive[41] != (char)zero.v) {
            BeachPartyCheat();
        }
        if (gCheatActive[46] != (char)zero.v) {
            gCheatActive[46] = (char)zero.v;
        }
        if (gCheatActive[47] != (char)zero.v) {
            gCheatActive[47] = (char)zero.v;
        }
        if (gCheatActive[70] != (char)zero.v) {
            FunhouseCheat();
        }
        if (gCheatActive[75] != (char)zero.v) {
            CountrysideInvasionCheat();
        }
        ResortCarLists();
        if (gCheatActive[33] == (char)zero.v) {
            gCheatActive[32] = (char)zero.v;
            gCheatActive[33] = 1;
        }
        RequestModel(0x153, 2);
        LoadAllRequestedModels(zero.b);
        ((CPed*)FindPlayerPed(-1))->GiveWeapon(8, zero.v, 1);
        ((CPed*)FindPlayerPed(-1))->SetCurrentWeapon(8);
        return;
    }
    if (gCheatActive[33] != (char)zero.v) {
        gCheatActive[33] = (char)zero.v;
    }
}

// 0x43c4e0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CountrysideInvasionCheat() {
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
            RebuildPlayerClothes(FindPlayerPed(-1), (char)0);
        }
        if (gCheatActive[41] != '\0') {
            BeachPartyCheat();
        }
        if (gCheatActive[46] != '\0') {
            gCheatActive[46] = '\0';
        }
        if (gCheatActive[47] != '\0') {
            gCheatActive[47] = '\0';
        }
        if (gCheatActive[70] != '\0') {
            FunhouseCheat();
        }
        ResortCarLists();
    }
    return;
}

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
    RequestModel(model, 2);
    LoadAllRequestedModels(false);
    if (gStreamingInfo[model].loadState != 1)
        return 0;

    if ((flags & 2) == 0) {
        SetModelIsDeletable(model);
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
        ClearSpaceForMissionEntity(&pos, veh);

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
void TankCheat() { SpawnVehicleCheat_43c620(0x1b0); }

// 0x43ca30
void StockCarCheat() { SpawnVehicleCheat_43c620(0x1f8); }

// 0x43ca40
void StockCar2Cheat() { SpawnVehicleCheat_43c620(0x1f9); }

// 0x43ca50
void StockCar3Cheat() { SpawnVehicleCheat_43c620(0x1f6); }

// 0x43ca60
void StockCar4Cheat() { SpawnVehicleCheat_43c620(0x1f7); }

// 0x43ca70
void HearseCheat() { SpawnVehicleCheat_43c620(0x1ba); }

// 0x43ca80
void LovefistCheat() { SpawnVehicleCheat_43c620(0x199); }

// 0x43ca90
void TrashmasterCheat() { SpawnVehicleCheat_43c620(0x198); }

// 0x43caa0
void GolfcartCheat() { SpawnVehicleCheat_43c620(0x1c9); }

// 0x43cab0
void FlyboyCheat() { SpawnVehicleCheat_43c620(0x208); }

// 0x43cac0
void VortexCheat() { SpawnVehicleCheat_43c620(0x21b); }

// 0x43cad0
void ApacheCheat() { SpawnVehicleCheat_43c620(0x1a9); }

// 0x43cae0
void QuadCheat() { SpawnVehicleCheat_43c620(0x1d7); }

// 0x43caf0
void TankerCheat() {
    CVehicle* cab = SpawnVehicleCheat_43c620(0x202);
    if (!cab)
        return;

    RequestModel(0x248, 0);
    LoadAllRequestedModels(false);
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
void DozerCheat() { SpawnVehicleCheat_43c620(0x1e6); }

// 0x43cc00
void StuntPlaneCheat() { SpawnVehicleCheat_43c620(0x201); }

// 0x43cc10
void MonsterTruckCheat() { SpawnVehicleCheat_43c620(0x22c); }
