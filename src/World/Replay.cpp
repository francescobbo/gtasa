// Boundary: unproven: objmap low confidence; split by replay recorder by address (0x45f3e0-0x466360), with restart/anim/player one-liners inside the range. gta-reversed addresses and names were not used as proof.
#include "Draw.h"
#include "Common.h"
#include "ColPoint.h"
#include "Clothes.h"
#include "Pad.h"
#include "MouseState.h"
#include "Pools.h"
#include "StreamingInfo_407.h"
#include "Ped.h"
#include "Automobile.h"
#include "Plane.h"
#include "Boat.h"
#include "Bmx.h"
#include "QuadBike.h"
#include "MonsterTruck.h"
#include "PlayerPed.h"
#include "PlayerInfo.h"
#include "ReplayBlocks.h"
#include "ReplayCursor.h"
#include "ReplayWriter.h"
#include "ControllerConfig.h"
#include "FireMgr.h"
#include "CivilianPed.h"
#include "Train.h"
#include "Trailer.h"
#include "Heli.h"
#include "AnimBlendAssoc.h"
#include "CompressedMatrix.h"
#include "Matrix.h"
#include "RGBA.h"
#include <math.h>
#include <string.h>
#include <stdio.h>
#include "Font.h"
#include "TheZones.h"
#include "HashSlotAccessors.h"
#include "RealTimeShadowManager.h"
#include "MissionCleanup.h"
#include "AudioEngine.h"
#include "AERadioTrackManager.h"
#include "PlayerPedData.h"
#include "Text.h"
#include "RwCamera.h"
#include "Timer.h"
#include "Camera.h"
#include "Zone.h"
#include "PopulationCounts.h"
#include "AnimManager.h"
#include "DataGlobalsC.h"
#include "BulletTrace.h"
#include "AEAudioGameState.h"
#include "rw_api.h"
#include "tReplayClothesBlock.h"
#include "tReplayPedBlock.h"
#include "tReplayBulletBlock.h"
#include "World.h"
#include "MenuMgr.h"
#include "Game.h"
// Ownership inferred from monotone .bss order between surrounding globals.
char gReplayMode;          // 0xabaa48
extern char gStatNameBuf[356]; // 0xbfe9b0 (Stats.cpp)
extern int gScreenW; // 0xca3db0
extern int gScreenH; // 0xca3db4
extern float gUnderWaterness; // 0xd0d07c
extern float gInterp; // 0xd0d05c
extern short gNewWeather; // 0xd0d06c (the record keeps the low bytes)
extern char gLiftCam; // 0xce94ea
extern char gDebugReplayKeys;        // 0x914ac4

extern unsigned char gbFirstPersonRunThisFrame;                           // 0xbfc060
CAnimBlendAssociation* RpAnimBlendClumpGetMainAssociation(RwObject* clump, CAnimBlendAssociation** second, float* blend); // 0x4e0820
CAnimBlendAssociation* RpAnimBlendClumpGetMainPartialAssociation(RwObject* clump);                                        // 0x4e08b0
void FontSetScale(float w, float h);                         // 0x736c00
void FontSetCentreSize(float a);                                   // 0x736d80
void FontSetColor(CRGBA c);                           // 0x736ca0
void PrintString(float x, float y, const char* s);           // 0x738180
extern CText gText; // 0x949960
extern CCamera* gReplaySavedCamera; // 0x9f74c4 (defined below)
extern char gDebugReplayKeys;           // 0x914ac4

void StorePedAnimation_45f6d0(CPed* ped, tReplayAnimState* out); // 0x45f6d0
extern char gCutsceneProcessing; // 0xbd6f3e
extern int gEntryExitState;                                    // 0x9e22a4
void Func_464d40();                                        // 0x464d40 playback step
void RecordThisFrame_462de0();                             // 0x462de0
void Func_464970(int a, float b, float c, float d, int e); // 0x464970
void Func_4609b0();                                        // 0x4609b0
void Func_464c20();                                        // 0x464c20 (loads replay.rep)
void FinishReplayPlayback();                                        // 0x463900 finish playback
void InitReplay();                                        // 0x462c70
CVector* FindPlayerCoors(CVector* out, int player); // 0x560ce0
extern char gReplayBufferState[8];                  // 0x9f7540: 1 full, 2 current
extern unsigned char gPlayerIndex;                         // 0xc100bc
void ClearReplayRecordedFlags();                                        // 0x4619f0 (below)
void RecordPed_460fb0(char* ped, int index); // 0x460fb0

void Func_462d80(); // 0x462d80 (the buffer is full)

void DeleteClumpAssociationsByFlags(RwObject* clump, int flags); // 0x4e0730
extern CPlayerInfo gReplayPlayerInfo; // 0xabaa60 the replay's saved copy of gPlayerInfos[0]
extern float gTimeScale;          // 0xc0fd58
extern float gTimeStep;          // 0xc0fd50
extern unsigned gPPPPrevTimeInMs;       // 0xc0fd60
extern int gPPrevTimeInMs;            // 0xc0fd68
extern int gTimeInMsNonClipped;            // 0xc0fd70
extern int gPPPrevTimeInMs;            // 0xc0fd64
extern int gCurrLevel;            // 0xbffbdc

void Func_5b34c0(unsigned int param_1, CAutomobile* param_2, unsigned int param_3);                                                  // 0x5b34c0 (Core/Matrix.cpp)
void WorldRemove(void* ent);                                                                                                // 0x57c480
void WorldAdd(void* ent);                                                                                                // 0x57c410
void SetUserFilesWorkDir();                                                                                                         // 0x548800
FILE* FileOpen(const char* name, const char* mode);  // 0x5488a0 (Pad.cpp)
FILE* FileOpenWrite(const char* name);                // 0x5488b0
int FileRead(FILE* f, void* buf, int size);          // 0x5488f0
int FileWrite(FILE* f, const void* buf, int size);   // 0x548910
int FileClose(FILE* f);                              // 0x548970
void SetWorkDir(const char* dir);                                                                                          // 0x548760
void RequestModel(int model, int flags);                                                                                     // 0x408b00
void LoadAllRequestedModels(bool onlyPriority);                                                                                                 // 0x40fc00
void* Func_6009a0(int size, int poolIdx);                                                                                   // 0x6009a0
void RebuildPlayerClothes(CPed* ped, char a1);                                                                                     // 0x5bc1d0
void* operator_new_852ef2(unsigned int sz);                                                                                         // 0x852ef2
void SetTimeOfDay(unsigned char hours, unsigned char minutes, char dayOfWeek);                                               // 0x53b260 (Camera.cpp)
void LoadCollisionAroundCamera();                                                                                                         // 0x410790
void StreamingLoadScene(float* pos);                                                                                              // 0x40fd60
void Func_74e1a0();                                                                                                         // 0x74e1a0
void Func_74e180();                                                                                                         // 0x74e180
void ReleaseVehicleStencilShadowRecords();                                                                                                         // 0x75a5f0
void Func_5b8ae0(CVector centre, float radius); // 0x5b8ae0
void ClearSkidmarks();                               // 0x74c940
void Func_775fc0_445();                                    // 0x775fc0
void InitFxRecords_769590();                                    // 0x769590
void Func_734ac0();                                       // 0x734ac0

// Forward declarations for internal drafted functions
void Func_4610f0(CPed* param_1, float param_2, tReplayCursor* param_3);
CPed* Func_461500(tReplayPedBlock* rec, char param_2, const tReplayClothesBlock* clothes);
void Func_4616c0();
void Func_461940();
void Func_461a70();
CPed* Func_461bd0();
void Func_461ff0();
__declspec(noinline) bool Func_462670(unsigned int param_1);
__declspec(noinline) bool Func_462780(unsigned int param_1);
void RestoreStateAfterPlayback();
void Func_4637d0();
void Func_463850();
void Func_463a40();
unsigned int PlayBackThisFrame(tReplayCursor* param_1, float param_2, unsigned int* param_3);
extern char gReplayMode;
// names of the gReplay* globals: behaviour (Android has no replay code)
int gReplayRecordOffset; // 0x9f7534 write offset of the record into gReplayRecordBuffer
char* gReplayRecordBuffer; // 0x9f7538 the 100000-byte buffer being recorded
char gDebugReplayKeys = 1; // 0x914ac4 (debug replay keys)
extern short gOldWeather; // 0xd0d070 (the record keeps the low bytes)
extern char gVideoCam; // 0xce94e9

// Unit 0x45f3e0-0x464ef0 (split from unit_44ac20.cpp; start: medium objmap boundary).
int gReplayPedSlots[140]; // 0x9f7210 recorded ped pool index -> ped pool slot in playback
int gReplayVehicleSlots[110]; // 0x9f7058 recorded vehicle pool index -> vehicle pool slot in playback
unsigned int gBlinkCounter; // 0xababf0 blink counter (32-bit slot, masked to 16 bits)
tReplayCursor gReplayCursor; // 0x9f7528 (off, base, bufIdx: ReplayCursor.h)
int gDeadCode_9f74c0; // 0x9f74c0 (cleared with gDeadCode_9f74cc..gDeadCode_9f74d8 and gReplaySavedCamera by 0x462c70; no other code)
int gDeadCode_9f74cc; // 0x9f74cc
int gDeadCode_9f74d0; // 0x9f74d0
int gDeadCode_9f74d4; // 0x9f74d4
int gDeadCode_9f74d8; // 0x9f74d8
char gReplayRecordBufferIndex; // 0x9f753c index (0..7) of gReplayRecordBuffer in gReplayBuffer
char gReplayBufferState[8]; // 0x9f7540
static const int REPLAY_BUFFER_SIZE = 100000;
char gReplayBuffer[8 * REPLAY_BUFFER_SIZE]; // 0x9f7548
char gReplayLoadedFromFile; // 0x9f74ad set after the replay file is read; FinishReplayPlayback then resets the replay
char gReplayLoadedScene; // 0x9f7047 playback loaded the scene at the replay; FinishReplayPlayback reloads the saved camera's
int gReplayFreeCamFrames; // 0x9f749c 60 frames of mouse camera after mouse input in playback
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is Android's handlingMgr.h: static const GAME_ACCELERATION_CONST).
float gGameAccelerationConst_Replay = 0.0004f; // 0x914abc
unsigned gReplayLastRecordTime; // 0x9f7504 gTimeMs of the last recorded frame (one every 27 ms)
// 0x899540 target: ??__EgGameAccelerationConstX10_Replay@@YAXXZ
float gGameAccelerationConstX10_Replay = gGameAccelerationConst_Replay * 10.0; // 0x9f7038
// Externs for drafted functions
int gReplaySavedPedTypeCount1; // 0x9f7054 name: behaviour (the replay saves gPedTypeCounts[0] here before playback and restores it after)
char g_9f74b7_45f; // 0x9f74b7
float g_9f7050_45f; // 0x9f7050
float g_9f704c_45f; // 0x9f704c
float g_9f7048_45f; // 0x9f7048
float g_9f74f4_45f; // 0x9f74f4
float g_9f74f0_45f; // 0x9f74f0
float g_9f74ec_45f; // 0x9f74ec
char g_9f74ac_45f; // 0x9f74ac
char g_9f7045_45f; // 0x9f7045
// gReplaySaved*: the game state 0x463a40 saves before playback and RestoreStateAfterPlayback restores
char gReplaySavedCurrArea; // 0x9f7046
float g_9f74a0_45f; // 0x9f74a0
float g_9f74a4_45f; // 0x9f74a4
float g_9f74a8_45f; // 0x9f74a8
CCamera* gReplaySavedCamera; // 0x9f74c4 the saved copy of gCamera
float gReplaySavedTimeScale; // 0x9f7500
unsigned int gReplaySavedPrevTimeInMs; // 0x9f751c
float gReplaySavedTimeStep; // 0x9f74fc
unsigned int gReplaySavedPPPPrevTimeInMs; // 0x9f7510 name: behaviour (the replay saves this timer value before playback and restores it after)
float gReplaySavedTimeStepNonClipped; // 0x9f74f8 name: behaviour (the replay saves this timer value before playback and restores it after)
unsigned int gReplaySavedTimeMs; // 0x9f7524
unsigned int gReplaySavedPPrevTimeInMs; // 0x9f7518 name: behaviour (the replay saves this timer value before playback and restores it after)
unsigned int gReplaySavedTimeInMsNonClipped; // 0x9f7520 name: behaviour (the replay saves this timer value before playback and restores it after)
unsigned int gReplaySavedTime2; // 0x9f750c name: behaviour (the replay saves this timer value before playback and restores it after)
unsigned int gReplaySavedPPPrevTimeInMs; // 0x9f7514 name: behaviour (the replay saves this timer value before playback and restores it after)
unsigned int gReplaySavedFrameCounter; // 0x9f7508
char gReplaySavedClockMinutes; // 0x9f74ae
char gReplaySavedClockHours; // 0x9f74af
float gReplaySavedInterp; // 0x9f74b0
short gReplaySavedOldWeather; // 0x9f74b8
short gReplaySavedNewWeather; // 0x9f74b4
unsigned int gReplaySavedPedTypeCounts[19]; // 0x9f7440 19 entries: next global of ours at 0x9f748c = 0x9f7440 + 19 * 4
float g_9f7498_45f; // 0x9f7498
float g_9f7494_45f; // 0x9f7494
float g_9f7490_45f; // 0x9f7490
int g_9f748c_45f; // 0x9f748c
// 0x899580 target: ??__EgReplayPlayerInfo@@YAXXZ
// 0x89d2c0 target: ??__FgReplayPlayerInfo@@YAXXZ
CPlayerInfo gReplayPlayerInfo; // 0xabaa60

static float Clamp4_45f(float v) {
    if (4.0 < v)
        return 4.0f;
    if (-4.0 > v)
        return -4.0f;
    return v;
}
static __forceinline unsigned char PackClamped_45f(float v, float max, double scale) { // the original has this inline (no call)
    float r = v <= max ? v : max;
    if (!(0.0 <= r))
        r = 0.0f;
    return (unsigned char)(r * scale);
}

// the vehicle's virtual at vtable +0xbc (slot 47 = CVehicle::GetRideAnimData, 0x6d4180); this unit reads its result as a vector
static CVector* GetReplayRideAnimVector(CVehicle* v) { return (CVector*)v->GetRideAnimData(); }

// Record size by type; inlined into Func_461a70 in the original.
static __forceinline unsigned int ReplaySize_460eb0(unsigned char t) {
    switch (t) {
        case 0: return 0x4;
        case 6: return 0x4;
        case 8: return 0x4;
        case 0xd: return 0x4;
        case 0xe: return 0x4;
        case 1: return 0x34;
        case 4: return 0x34;
        case 2: return 0x38;
        case 0xf: return 0x38;
        case 0x10: return 0x38;
        case 0x11: return 0x3c;
        case 0x12: return 0x4c;
        case 3: return 0x8;
        case 7: return 0x8;
        case 9: return 0x8;
        case 5: return 0x5c;
        case 0xa: return 0x1c;
        case 0xc: return 0x10;
        case 0xb: return 0x14;
        case 0x13: return 0x78;
    }
    return 0;
}

// ---- Drafted functions (29) ----

static __forceinline float Clamp461(float x) { return x < 15.0 ? (x > 2.0f ? x : 2.0f) : 15.0f; }
static __forceinline float ABS461(float x) { return x >= 0.0f ? x : -x; }

// name: Android CRemote::TakeRemoteControlledCarFromPlayer(bool)
// 0x45f3e0
void TakeRemoteControlledCarFromPlayer(unsigned char param_1) {
    CVehicle* veh = gPlayerInfos[gPlayerIndex].m_pRemoteVehicle;
    if ((char)veh->m_nCreatedBy == 2) {
        veh->SetVehicleCreatedBy(1);
        // the original re-reads the player's vehicle after the call
        veh = gPlayerInfos[gPlayerIndex].m_pRemoteVehicle;
        int idx = (int)((CVehiclePoolSlot*)veh - gVehiclePool->objects);
        MissionCleanUp.Remove((unsigned int)gVehiclePool->GetFlagsByte(idx) + idx * 0x100, 1);
    }
    veh = gPlayerInfos[gPlayerIndex].m_pRemoteVehicle;
    veh->m_vehicleFlagBytes[0] &= 0xf7;
    gPlayerInfos[gPlayerIndex].m_nTimeOfRemoteVehicleExplosion = gTimeMs;
    gPlayerInfos[gPlayerIndex].m_bAfterRemoteVehicleExplosion = 1;
    gPlayerInfos[gPlayerIndex].m_bCreateRemoteVehicleExplosion = (char)param_1;
    gPlayerInfos[gPlayerIndex].m_bFadeAfterRemoteVehicleExplosion = 1;
}

// 0x45f4a0
void CMatrix::ScaleAllVectors(float scale) {
    // All four padded rows, including the translation (Android: ScaleAll).
    // The 16-bit counter keeps MSVC from unrolling the loop; rows indexed as a 4x4 array (both needed to match).
    float (*m)[4] = (float (*)[4])this;
    for (short i = 0; i < 4; i++) {
        m[i][0] *= scale;
        m[i][1] *= scale;
        m[i][2] *= scale;
    }
}

// 0x45f500
void __stdcall CopyMousePosition(unsigned int* param_1) {
    param_1[0] = gMouseCur.x;
    param_1[1] = gMouseCur.y;
}

// 0x45f520
void CPhysical::SetTurnSpeed(float param_2, float param_3, float param_4) {
    CVector v;
    v.x = param_2;
    v.y = param_3;
    v.z = param_4;
    m_vecTurnSpeed = v;
}

// Owner unknown: the original returns ECX unchanged and takes no stack args.
// 0x45f550
void* __fastcall Func_45f550(void* self, int) { return self; }

// 0x45f570
void CHashSlotAccessors::Func_45f570(float a0) { field_70 = a0; }

// 0x45f580
float CHashSlotAccessors::Func_45f580() { return field_70; }

// 0x45f590
void CHashSlotAccessors::Func_45f590(float a0) { field_74 = a0; }

// 0x45f5a0
float CHashSlotAccessors::Func_45f5a0() { return field_74; }

// 0x45f5d0
void CAnimBlendAssociation::Func_45f5d0(float a0) { blendAmount = a0; }

// 0x45f5e0
void CAnimBlendAssociation::Func_45f5e0(float a0) { speed = a0; }

// 0x45f5f0
float CAnimBlendAssociation::Func_45f5f0() { return speed; }

// 0x45f600
float CAnimBlendAssociation::Func_45f600() { return currentTime; }

// 0x45f610
int CAnimBlendAssociation::Func_45f610() { return animId; }

// 0x45f620
int CAnimBlendAssociation::Func_45f620() { return groupId; }

// 0x45f630
void CAnimBlendAssociation::Func_45f630() { callback = 0; }

// 0x45f640
CAnimBlendAssocGroup* Func_45f640(int a0) { return &gAnimAssocGroups[a0]; }

// the implicit destructor: the member's destructor (0x5647f0) at +4
// 0x45f670
CPlayerInfo::~CPlayerInfo() {}

// 0x45f690
unsigned char GetAnimAssociationFlag(int index) {
    CAnimBlock* block = gAnimAssocGroups[index].block;
    if (!block)
        return 0;
    return block->isLoaded;
}

// 0x45f6b0
void Func_45f6b0() { gDebugReplayKeys = 0; }

// 0x45f6c0
void Func_45f6c0() { gDebugReplayKeys = 1; }
// the ped's main, second and partial animations (id, time, speed, group; blend of the second)
// 0x45f6d0
void StorePedAnimation_45f6d0(CPed* ped, tReplayAnimState* out) {
    CAnimBlendAssociation* second;
    float blend;
    CAnimBlendAssociation* a = RpAnimBlendClumpGetMainAssociation(ped->m_rwObject, &second, &blend);
    if (!a) {
        out->animId = 3;
        out->time = 0;
        out->speed = 0x55;
        out->groupId = 0;
    } else {
        out->animId = a->animId;
        out->time = PackClamped_45f(a->currentTime, 4.0f, 63.75);
        out->speed = PackClamped_45f(a->speed, 3.0f, 85.0);
        out->groupId = (char)a->groupId;
    }
    if (!second) {
        out->second.animId = 0;
        out->second.time = 0;
        out->second.speed = 0;
        out->second.blend = 0;
        out->second.groupId = 0;
    } else {
        out->second.animId = second->animId;
        out->second.time = PackClamped_45f(second->currentTime, 4.0f, 63.75);
        out->second.speed = PackClamped_45f(second->speed, 3.0f, 85.0);
        out->second.blend = PackClamped_45f(blend, 2.0f, 127.5);
        out->second.groupId = (char)second->groupId;
    }
    CAnimBlendAssociation* p = RpAnimBlendClumpGetMainPartialAssociation(ped->m_rwObject);
    if (p && p->animId >= 0) {
        out->partial.animId = p->animId;
        out->partial.time = PackClamped_45f(p->currentTime, 4.0f, 63.75);
        out->partial.speed = PackClamped_45f(p->speed, 3.0f, 85.0);
        out->partial.blend = PackClamped_45f(p->blendAmount, 2.0f, 127.5);
        out->partial.groupId = (char)p->groupId;
        return;
    }
    out->partial.blend = 0;
    out->partial.groupId = 0;
    out->partial.animId = 0;
    out->partial.time = 0;
    out->partial.speed = 0;
}

// 0x45fb50
void Func_45fb50(CPed* ped, tReplayAnimState* param_2) {
    unsigned int uVar10 = param_2->animId;
    unsigned int uVar8;
    RwObject* iVar11;
    CAnimBlendAssociation* piVar9;

    if (uVar10 <= 3) {
        iVar11 = ped->m_rwObject;
        uVar8 = ped->m_animGroup;
    } else {
        uVar8 = param_2->groupId;
        iVar11 = ped->m_rwObject;
        if (gAnimAssocGroups[uVar8].block == 0 || gAnimAssocGroups[uVar8].block->isLoaded == 0) {
            uVar10 = 0;
            uVar8 = 0;
        }
    }
    piVar9 = CAnimManager::BlendAnimation(((void*)iVar11), (int)uVar8, (int)uVar10, 100.0f);
    piVar9->SetCurrentTime((float)(param_2->time * 0.01568627543747425));
    piVar9->speed = (float)(param_2->speed * 0.0117647061124444);
    piVar9->SetBlend(1.0f, 1.0f);
    piVar9->callback = 0;
    if (param_2->second.blend != 0 && param_2->second.animId != 0) {
        unsigned short w2 = param_2->second.animId;
        float A = (float)(param_2->second.time * 0.01568627543747425);
        float B = (float)(param_2->second.speed * 0.0117647061124444);
        float C = (float)(param_2->second.blend * 0.007843137718737125);
        bool go = true;
        if (w2 <= 3) {
            uVar10 = ped->m_animGroup;
        } else {
            uVar10 = param_2->second.groupId;
            if (gAnimAssocGroups[uVar10].numAssocs < 1) go = false;
        }
        if (go) {
            piVar9 = CAnimManager::BlendAnimation(ped->m_rwObject, (int)uVar10, (int)w2, 100.0f);
            if (piVar9 != 0) {
                piVar9->SetCurrentTime(A);
                piVar9->speed = B;
                piVar9->SetBlend(C, 1.0f);
                piVar9->callback = 0;
            }
        }
    }
    DeleteClumpAssociationsByFlags(ped->m_rwObject, 0x10);
    unsigned short uVar6b = param_2->partial.animId;
    if (uVar6b != 0) {
        float A2 = (float)(param_2->partial.time * 0.01568627543747425);
        float B2 = (float)(param_2->partial.speed * 0.0117647061124444);
        float C2 = (float)(param_2->partial.blend * 0.007843137718737125);
        if (C2 > 0.0f && uVar6b != 3) {
            unsigned int idx = param_2->partial.groupId;
            CAnimBlock* entry = gAnimAssocGroups[idx].block;
            if (entry != 0 && entry->isLoaded != 0) {
                piVar9 = CAnimManager::BlendAnimation(ped->m_rwObject, (int)idx, (int)uVar6b, 1000.0f);
                piVar9->SetCurrentTime(A2);
                piVar9->speed = B2;
                piVar9->blendAmount = C2;
                piVar9->blendDelta = 0.0f;
            }
        }
    }
}


// the common part of a vehicle record: index, compressed matrix, health, two control values, move speed,
// model, colours, flags, steering / wheel values, doors (type 0 only), vehicle type
// 0x45fdc0
void tReplayVehicleBlock::StoreVehicle(CVehicle* v, int index) {
    CAutomobile* a = (CAutomobile*)v; // the automobile fields are only read for vehicle type 0
    poolRef = (char)index;
    matrix.Compress((CMatrix*)v->m_matrix);
    float h = v->m_fHealth;
    if (h > 1000.0)
        h = 1000.0f;
    health = (unsigned char)(h * 0.25);
    gasPedal = (unsigned char)(v->m_gasPedal * 100.0);
    this->panels = v->m_nVehicleType == 0 ? a->m_damageManager.m_nPanelsStatus : 0;
    vecMoveSpeed[0] = (unsigned char)(Clamp4_45f(v->m_vecMoveSpeed.x) * 8000.0);
    vecMoveSpeed[1] = (unsigned char)(Clamp4_45f(v->m_vecMoveSpeed.y) * 8000.0);
    vecMoveSpeed[2] = (unsigned char)(Clamp4_45f(v->m_vecMoveSpeed.z) * 8000.0);
    this->modelId = v->m_modelIndex;
    primaryColor = v->m_nPrimaryColor;
    secondaryColor = v->m_nSecondaryColor;
    unsigned f = v->m_flags;
    physicalFlags ^= ((char)(f >> 7) * 2 ^ physicalFlags) & 2;
    physicalFlags ^= ((char)(f >> 30) * 4 ^ physicalFlags) & 4;
    physicalFlags ^= ((char)(f >> 31) * 8 ^ physicalFlags) & 8;
    if (v == FindPlayerVehicle(-1, false) && gbFirstPersonRunThisFrame)
        physicalFlags &= 0xfd;
    if (v->m_modelIndex == 0x1b0)
        steerAngle = (char)(int)(a->m_fDoomVerticalRotation * 40.764328002929688);
    else
        steerAngle = (char)(int)(v->m_steerAngle * 50.0);
    if (v->m_nVehicleType == 0) {
        for (int k = 0; k < 4; k++) {
            wheelsSuspensionCompression[k] = (char)(int)(a->m_fWheelsSuspensionCompression[k] * 50.0);
            wheelRotation[k] = (char)(int)(a->m_wheelRotation[k] * 40.764328002929688);
        }
        // angleDoorLF/RF are signed in the original (movsx reads at 0x46039c/0x4603b6); with a char field
        // these two convert through _ftol2 (0x460091 / 0x46009f) before the byte store
        angleDoorLF = (char)(int)(a->m_doors[2].m_angle * 20.222929000854492);
        angleDoorRF = (char)(int)(20.222929000854492 * a->m_doors[3].m_angle);
        doorStatus = 0;
        if (a->m_damageManager.m_aDoorsStatus[0] == 4) doorStatus = 1;
        if (a->m_damageManager.m_aDoorsStatus[1] == 4) doorStatus |= 2;
        if (a->m_damageManager.m_aDoorsStatus[2] == 4) doorStatus |= 4;
        if (a->m_damageManager.m_aDoorsStatus[3] == 4) doorStatus |= 8;
        if (a->m_damageManager.m_aDoorsStatus[4] == 4) doorStatus |= 0x10;
        if (a->m_damageManager.m_aDoorsStatus[5] == 4) doorStatus |= 0x20;
    }
    physicalFlags ^= ((char)(v->m_physicalFlags >> 29) ^ physicalFlags) & 1;
    vehicleSubType = v->m_nVehicleSubType;
}

// 0x460120
void tReplayVehicleBlock::ExtractVehicleUpdateData(CAutomobile* v, float a1) {
    if (!v)
        return;

    CMatrix m1;
    matrix.Decompress(&m1);
    CMatrix m2(*v->m_matrix);
    m2.ScaleAllVectors(1.0f - a1);
    m1.ScaleAllVectors(a1);
    m2.Func_5b1250(&m1);
    v->m_matrix->CMatrix::operator=(m2);

    float noTurn[3] = {0.0f, 0.0f, 0.0f}; // the inlined CPhysical::SetTurnSpeed(0, 0, 0) (copied through a local)
    memcpy((&v->m_vecTurnSpeed.x), noTurn, sizeof noTurn);
    v->m_fHealth = (float)((unsigned int)health * 4);
    v->m_gasPedal = (float)gasPedal / 100.0f;

    if (v->m_nVehicleType == 0)
        Func_5b34c0(panels, v, 1);

    float moveScale = 1.0f / 8000.0f;
    float speed[3] = {(float)(int)vecMoveSpeed[0] * moveScale, (float)(int)vecMoveSpeed[1] * moveScale, (float)(int)vecMoveSpeed[2] * moveScale}; // the inlined SetMoveSpeed
    memcpy((&v->m_vecMoveSpeed.x), speed, sizeof speed);

    unsigned int flags = v->m_flags;
    unsigned int b2f = physicalFlags;
    flags ^= ((b2f << 6) ^ flags) & 0x80u;
    flags ^= ((b2f << 0x1c) ^ flags) & 0x40000000u;
    flags = ((b2f << 0x1c) ^ flags) & 0x7fffffffu ^ (b2f << 0x1c);
    v->m_flags = flags;

    float steer = 0.0f;
    if (v->m_modelIndex == 0x1b0)
        v->m_fDoomVerticalRotation = (float)(int)steerAngle / 40.764328f;
    else
        steer = (float)(int)steerAngle / 50.0f;
    v->m_steerAngle = steer;

    if (v->m_nVehicleType == 0) {
        for (int k = 0; k < 4; k++) {
            v->m_fWheelsSuspensionCompression[k] = (float)(int)wheelsSuspensionCompression[k] / 50.0f;
            v->m_wheelRotation[k] = (float)(int)this->wheelRotation[k] / 40.764328f;
        }
        v->m_doors[2].m_angle = (float)(int)(signed char)angleDoorLF / 20.222929f; // the angle (+0xc), copied to the previous angle (0x4603b0..0x4603da); this wrote +0x10 / +0x14
        v->m_doors[3].m_angle = (float)(int)(signed char)angleDoorRF / 20.222929f;
        v->m_doors[2].m_prevAngle = v->m_doors[2].m_angle;
        v->m_doors[3].m_prevAngle = v->m_doors[3].m_angle;
        if (angleDoorLF != 0)
            v->m_damageManager.m_aDoorsStatus[2] = 1;
        if (angleDoorRF != 0)
            v->m_damageManager.m_aDoorsStatus[3] = 1;
        for (int d = 0; d < 6; d++) {
            if ((doorStatus & (1 << d)) && v->m_damageManager.GetDoorStatus(d) != 4) {
                v->m_damageManager.SetDoorStatus(d, 4);
                v->SetDoorDamage(d, 1);
            }
        }
    }

    if ((v->m_vehicleLowerFlagBytes[1] & 2) == 0)
        v->m_vehicleFlagBytes[0] |= 0x10;
    else
        v->m_vehicleFlagBytes[0] &= 0xef;

    if (v->m_nVehicleType == 0)
        v->m_NumDriveWheelsOnGround = 4;

    v->m_areaCode = (char)gCurrArea;
    WorldRemove(v);
    WorldAdd(v);
    v->m_physicalFlags ^= ((b2f << 0x1d) ^ v->m_physicalFlags) & 0x20000000u;
}

// 0x4605c0
void tReplayVehicleBlock::StoreAutomobile(CVehicle* v, int index) {
    type = 1;
    StoreVehicle(v, index);
}

// 0x4605d0
void tReplayVehicleBlock::Func_4605d0(CAutomobile* v, float a1) { ExtractVehicleUpdateData(v, a1); }

// 0x4605f0
void tReplayBikeBlock::MakeBikeUpdateData(CBike* v, int index) {
    type = 0xf;
    StoreVehicle(v, index);
    animLean = (char)(int)(GetReplayRideAnimVector((CVehicle*)v)->z * 50.0);
    steerAngle = (char)(int)(GetReplayRideAnimVector((CVehicle*)v)->y * 50.0);
}

// 0x460650
void tReplayBikeBlock::ExtractBikeUpdateData(CBike* v, float interp) {
    ExtractVehicleUpdateData((CAutomobile*)v, interp);
    float y = (float)(int)steerAngle / 50.0f;
    GetReplayRideAnimVector((CVehicle*)v)->y = y;
    float z = (float)(int)animLean / 50.0f;
    GetReplayRideAnimVector((CVehicle*)v)->z = z;
    v->m_bLeanMatrixCalculated = 0;
    v->CalculateLeanMatrix();
}

// 0x4606d0
void tReplayBmxBlock::MakeBmxUpdateData(CBike* v, int index) {
    type = 2;
    StoreVehicle(v, index);
    animLean = (char)(int)(GetReplayRideAnimVector((CVehicle*)v)->z * 50.0);
    steerAngle = (char)(int)(GetReplayRideAnimVector((CVehicle*)v)->y * 50.0);
}

// 0x460730
void tReplayBmxBlock::ExtractBmxUpdateData(CBike* v, float interp) {
    ExtractVehicleUpdateData((CAutomobile*)v, interp);
    float y = (float)(int)steerAngle / 50.0f;
    GetReplayRideAnimVector((CVehicle*)v)->y = y;
    float z = (float)(int)animLean / 50.0f;
    GetReplayRideAnimVector((CVehicle*)v)->z = z;
    v->m_bLeanMatrixCalculated = 0;
    v->CalculateLeanMatrix();
}

// 0x4607b0
void tReplayPlaneBlock::Func_4607b0(CPlane* v, int index) {
    type = 0x11;
    StoreVehicle(v, index);
    this->field_38 = v->field_9c8;
    this->propSpeed = v->m_fPropSpeed;
}
// the blinking "REPLAY" text while a replay plays
// 0x4607e0
void tReplayPlaneBlock::Func_4607e0(CPlane* p0, float a1) {
    ExtractVehicleUpdateData(p0, a1);
    p0->field_9c8 = field_38;
    p0->m_fPropSpeed = propSpeed;
}

// 0x460810
void tReplayHeliBlock::Func_460810(CHeli* v, int index) {
    type = 0x10;
    StoreVehicle(v, index);
    this->rotorSpeed = v->m_wheelSpeed[1];
}

// 0x460840
void tReplayHeliBlock::Func_460840(CHeli* p0, float a1) {
    ExtractVehicleUpdateData(p0, a1);
    p0->m_wheelSpeed[1] = rotorSpeed; // sic: the heli's rotor speed lives in the automobile's wheel speed slot +0x84c
}

// 0x460870
void DisplayReplayText() {
    if (!gReplayMode)
        return;
    gBlinkCounter = (gBlinkCounter + 1) & 0xffff;
    if (!(gBlinkCounter & 0x20))
        return;
    FontSetScale((float)((float)gScreenW / 640.0 * 1.5), (float)((float)gScreenH / 448.0 * 1.5));
    FontSetOrientation(1);
    FontSetBackground(0, 0);
    FontSetCentreSize((float)(gScreenW - 20));
    FontSetProportional(1);
    FontSetColor(CRGBA(0xff, 0xff, 200, 200));
    FontSetFontStyle(1);
    if (gReplayMode == 1)
        PrintString((float)(gScreenW / 10), (float)(gScreenH / 15), gText.Get("REPLAY"));
}

// 0x4609b0
void Func_4609b0() {
    SetUserFilesWorkDir();
    FILE* fd = FileOpenWrite("replay.rep");
    if ((intptr_t)fd >= 0) { // sic: the original tests the sign (js), not for 0
        FileWrite(fd, "GtaSA29", 8);
        int i = 0;
        while (i < 8 && gReplayBufferState[i] != 2)
            i++;
        int idx = (i + 1) % 8;
        while (gReplayBufferState[idx] != 2 && gReplayBufferState[idx] != 1)
            idx = (idx + 1) % 8;
        FileWrite(fd, gReplayBuffer + idx * REPLAY_BUFFER_SIZE, REPLAY_BUFFER_SIZE);
        while (gReplayBufferState[idx] != 2) {
            idx = (idx + 1) % 8;
            FileWrite(fd, gReplayBuffer + idx * REPLAY_BUFFER_SIZE, REPLAY_BUFFER_SIZE);
        }
        FileClose(fd);
    }
    SetWorkDir("");
}

// 0x460aa0
char Func_460aa0() { return gReplayMode != 1; }

// 0x460ab0
int Func_460ab0(int a0) { return gReplayPedSlots[a0]; }

// 0x460ac0
int Func_460ac0(int a0) { return gReplayVehicleSlots[a0]; }

// 0x460ad0
bool Func_460ad0(int a0) { return gReplayPedSlots[a0] >= 0; }

// 0x460af0
bool Func_460af0(int a0) { return gReplayVehicleSlots[a0] >= 0; }

// 0x460b10
void CPlayerPedData::Func_460b10(const CPlayerPedData* src) {
    unsigned int uVar1;

    m_pWanted = src->m_pWanted;
    m_pPedClothesDesc = src->m_pPedClothesDesc;
    m_pArrestingCop = src->m_pArrestingCop;
    m_vecFightMovementX = src->m_vecFightMovementX;
    m_vecFightMovementY = src->m_vecFightMovementY;
    m_fMoveBlendRatio = src->m_fMoveBlendRatio;
    m_fTimeCanRun = src->m_fTimeCanRun;
    m_fMoveSpeed = src->m_fMoveSpeed;
    m_nChosenWeapon = src->m_nChosenWeapon;
    m_nCarDangerCounter = src->m_nCarDangerCounter;
    m_nStandStillTimer = src->m_nStandStillTimer;
    m_nHitAnimDelayTimer = src->m_nHitAnimDelayTimer;
    m_fAttackButtonCounter = src->m_fAttackButtonCounter;
    m_pDangerCar = src->m_pDangerCar;
    m_nPlayerFlags = m_nPlayerFlags ^ (m_nPlayerFlags ^ src->m_nPlayerFlags) & 1;
    uVar1 = (src->m_nPlayerFlags ^ m_nPlayerFlags) & 2 ^ m_nPlayerFlags;
    m_nPlayerFlags = uVar1;
    uVar1 = (src->m_nPlayerFlags ^ uVar1) & 4 ^ uVar1;
    m_nPlayerFlags = uVar1;
    uVar1 = (src->m_nPlayerFlags ^ uVar1) & 8 ^ uVar1;
    m_nPlayerFlags = uVar1;
    uVar1 = (src->m_nPlayerFlags ^ uVar1) & 0x10 ^ uVar1;
    m_nPlayerFlags = uVar1;
    uVar1 = (src->m_nPlayerFlags ^ uVar1) & 0x20 ^ uVar1;
    m_nPlayerFlags = uVar1;
    uVar1 = (src->m_nPlayerFlags ^ uVar1) & 0x40 ^ uVar1;
    m_nPlayerFlags = uVar1;
    uVar1 = (src->m_nPlayerFlags ^ uVar1) & 0x80 ^ uVar1;
    m_nPlayerFlags = uVar1;
    uVar1 = (src->m_nPlayerFlags ^ uVar1) & 0x100 ^ uVar1;
    m_nPlayerFlags = uVar1;
    uVar1 = (src->m_nPlayerFlags ^ uVar1) & 0x200 ^ uVar1;
    m_nPlayerFlags = uVar1;
    uVar1 = (src->m_nPlayerFlags ^ uVar1) & 0x400 ^ uVar1;
    m_nPlayerFlags = uVar1;
    uVar1 = (src->m_nPlayerFlags ^ uVar1) & 0x800 ^ uVar1;
    m_nPlayerFlags = uVar1;
    m_nPlayerFlags = (src->m_nPlayerFlags ^ uVar1) & 0x1000 ^ uVar1;
    m_nPlayerGroup = src->m_nPlayerGroup;
    m_nAdrenalineEndTime = src->m_nAdrenalineEndTime;
    m_nDrunkenness = src->m_nDrunkenness;
    m_nFadeDrunkenness = src->m_nFadeDrunkenness;
    m_nDrugLevel = src->m_nDrugLevel;
    m_nScriptLimitToGangSize = src->m_nScriptLimitToGangSize;
    m_fBreath = src->m_fBreath;
    m_nMeleeWeaponAnimReferenced = src->m_nMeleeWeaponAnimReferenced;
    m_nMeleeWeaponAnimReferencedExtra = src->m_nMeleeWeaponAnimReferencedExtra;
    m_fFPSMoveHeading = src->m_fFPSMoveHeading;
    m_fLookPitch = src->m_fLookPitch;
    m_fSkateBoardSpeed = src->m_fSkateBoardSpeed;
    m_fSkateBoardLean = src->m_fSkateBoardLean;
    m_pSpecialAtomic = src->m_pSpecialAtomic;
    m_fGunSpinSpeed = src->m_fGunSpinSpeed;
    m_fGunSpinAngle = src->m_fGunSpinAngle;
    m_nLastTimeFiring = src->m_nLastTimeFiring;
    m_nTargetBone = src->m_nTargetBone;
    m_vecTargetBoneOffset[0] = src->m_vecTargetBoneOffset[0];
    m_vecTargetBoneOffset[1] = src->m_vecTargetBoneOffset[1];
    m_vecTargetBoneOffset[2] = src->m_vecTargetBoneOffset[2];
    m_nBusFaresCollected = src->m_nBusFaresCollected;
    m_bPlayerSprintDisabled = src->m_bPlayerSprintDisabled;
    m_bDontAllowWeaponChange = src->m_bDontAllowWeaponChange;
    m_bForceInteriorLighting = src->m_bForceInteriorLighting;
    m_nPadDownPressedInMilliseconds = src->m_nPadDownPressedInMilliseconds;
    m_nPadUpPressedInMilliseconds = src->m_nPadUpPressedInMilliseconds;
    m_nWetness = src->m_nWetness;
    m_bPlayersGangActive = src->m_bPlayersGangActive;
    m_nWaterCoverPerc = src->m_nWaterCoverPerc;
    m_fWaterHeight = src->m_fWaterHeight;
    m_nFireHSMissilePressedTime = src->m_nFireHSMissilePressedTime;
    m_LastHSMissileTarget = src->m_LastHSMissileTarget;
    m_nModelIndexOfLastBuildingShot = src->m_nModelIndexOfLastBuildingShot;
    m_nLastHSMissileLOSBits = m_nLastHSMissileLOSBits ^ (m_nLastHSMissileLOSBits ^ src->m_nLastHSMissileLOSBits) & 0x7fffffff;
    m_nLastHSMissileLOSBits = (src->m_nLastHSMissileLOSBits ^ m_nLastHSMissileLOSBits) & 0x7fffffff ^ src->m_nLastHSMissileLOSBits;
    m_pCurrentProstitutePed = src->m_pCurrentProstitutePed;
    m_pLastProstituteShagged = src->m_pLastProstituteShagged;
}
// 0x460db0
void MakeRecord13_460db0(const CClothes* src, tReplayClothesBlock* out) {
    out->type = 0x13;
    for (int i = 0; i < 10; i++)
        out->clothes[i] = src->field_0[i];
    for (int i = 0; i < 0x12; i++)
        out->clothes[10 + i] = src->field_0[10 + i];
    out->field_74 = (short)src->field_70;
    out->field_76 = (short)src->field_74;
}

// 0x460e30
void Func_460e30(CClothes* dst, const tReplayClothesBlock* src) {
    int iVar3;

    dst->field_0[0] = src->clothes[0];
    dst->field_0[1] = src->clothes[1];
    dst->field_0[2] = src->clothes[2];
    dst->field_0[3] = src->clothes[3];
    dst->field_0[4] = src->clothes[4];
    dst->field_0[5] = src->clothes[5];
    dst->field_0[6] = src->clothes[6];
    dst->field_0[7] = src->clothes[7];
    dst->field_0[8] = src->clothes[8];
    dst->field_0[9] = src->clothes[9];
    iVar3 = 0x12;
    do {
        dst->field_0[10 + (0x12 - iVar3)] = src->clothes[10 + (0x12 - iVar3)];
        iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
    int param_2 = src->field_74;
    dst->field_70 = (float)param_2;
    param_2 = src->field_76;
    dst->field_74 = (float)param_2;
    return;
}

// 0x460eb0
unsigned int Func_460eb0(unsigned char param_1) {
    return ReplaySize_460eb0(param_1);
}
// a ped record (4): index, heading, its vehicle's pool index + 1 (when in one), animation (0x45f6d0 at
// +4), compressed matrix +0x18, two shorts, health and flags
// 0x460f70 target: ?GetIndex@?$ObjectPool@UCVehiclePoolSlot@@@@QAEHPAUCVehiclePoolSlot@@@Z
template int ObjectPool<CVehiclePoolSlot>::GetIndex(CVehiclePoolSlot*);

// 0x460f90 target: ?GetIndex@?$ObjectPool@VCPed@@@@QAEHPAVCPed@@@Z
template int ObjectPool<CPed>::GetIndex(CPed*);

// 0x460fb0
void RecordPed_460fb0(CPed* p, int index) {
    // written out: through ReplayWriteCur the compiler loads the buffer first, the original the offset
    // raw: the replay byte stream
    tReplayPedUpdateBlock* b = (tReplayPedUpdateBlock*)(gReplayRecordBuffer + gReplayRecordOffset);
    b->poolRef = (char)index;
    b->type = 4;
    b->heading = (char)(int)(p->m_fCurrentRotation * 40.764328002929688);
    b->matrix.Compress((CMatrix*)p->m_matrix);
    b->animGroup = (short)p->m_animGroup;
    b->contactSurfaceBrightness = (unsigned char)(p->m_fContactSurfaceBrightness * 100.0);
    b->flags.isTalking = p->m_flags >> 7;
    b->flags.stillOnValidPoly = p->m_flags >> 30;
    b->flags.usesCollision = p->m_flags >> 31;
    if (p == (CPed*)FindPlayerPed(-1) && gbFirstPersonRunThisFrame)
        b->flags.isTalking = 0;
    if ((p->m_nPedFlags & 0x100) && p->m_pVehicle) {
        CVehicle* v = p->m_pVehicle;
        int i = (int)((CVehiclePoolSlot*)v - gVehiclePool->objects);
        b->vehicleIndex = (char)((gVehiclePool->GetFlagsByte(i) + (i << 8)) >> 8) + 1;
    } else
        b->vehicleIndex = 0;
    b->weaponModel = (short)p->m_nWeaponModelId;
    StorePedAnimation_45f6d0(p, &b->animState);
    gReplayRecordOffset += 0x34;
}

// 0x4610f0
void Func_4610f0(CPed* param_1, float param_2, tReplayCursor* param_3) {
    tReplayPedUpdateBlock* rec = param_3->Cur<tReplayPedUpdateBlock>();
    if (param_1 != 0) {
        CPed* p = param_1;
        float heading = (float)((int)rec->heading * 0.024531250819563866);
        p->m_fCurrentRotation = heading;
        p->m_fAimingRotation = heading;

        CMatrix m1;
        rec->matrix.Decompress(&m1);
        CMatrix m2(*p->m_matrix);
        m2.ScaleAllVectors(1.0f - param_2);
        m1.ScaleAllVectors(param_2);
        m2.Func_5b1250(&m1);
        p->m_matrix->CMatrix::operator=(m2);

        CVehicle** vehRef = &p->m_pVehicle;
        if (rec->vehicleIndex == 0) {
            p->m_nPedFlags &= ~0x100u;
            if (*vehRef != 0)
                (*vehRef)->CleanUpOldReference((CEntity**)vehRef);
            *vehRef = 0;
        } else {
            if (*vehRef != 0)
                (*vehRef)->CleanUpOldReference((CEntity**)vehRef);
            int slot = gReplayVehicleSlots[rec->vehicleIndex - 1];
            CVehicle* veh = (!gVehiclePool->flags[slot].free) ? &gVehiclePool->objects[slot] : 0;
            *vehRef = veh;
            if (veh != 0) {
                veh->RegisterReference((CEntity**)vehRef);
                if (rec->vehicleIndex == 0)
                    p->m_nPedFlags &= ~0x100u;
                else
                    p->m_nPedFlags |= 0x100u;
            }
        }

        if ((int)(short)rec->animGroup != p->m_animGroup) {
            p->m_animGroup = (int)(short)rec->animGroup;
            if (p == (CPed*)FindPlayerPed(-1))
                ((CPlayerPed*)p)->UpdatePlayerInfo();
        }

        unsigned int flags = p->m_flags;
        unsigned int b31 = rec->flags.isTalking | rec->flags.stillOnValidPoly << 1 | rec->flags.usesCollision << 2;
        flags ^= ((b31 << 7) ^ flags) & 0x80u;
        flags ^= ((b31 << 0x1d) ^ flags) & 0x40000000u;
        flags = ((b31 << 0x1d) ^ flags) & 0x7fffffffu ^ (b31 << 0x1d);
        p->m_flags = flags;

        p->m_fContactSurfaceBrightness = (float)rec->contactSurfaceBrightness / 100.0f;
        Func_45fb50(p, &rec->animState);
        p->RemoveWeaponModel(-1);
        if (rec->weaponModel != -1) {
            int wmodel = rec->weaponModel;
            if (gStreamingInfo[wmodel].loadState == 1)
                p->AddWeaponModel(wmodel);
            else
                RequestModel(wmodel, 0);
        }
        p->m_areaCode = (char)gCurrArea;
        WorldRemove(p);
        WorldAdd(p);
    }
    param_3->off += 0x34;
}

// a train's replay record: the vehicle record (type 0x12), its +0x5a4..+0x5ac floats, +0x5c0 byte, and
// the pool index + 1 (0 = none) of the carriages at +0x5d0 / +0x5d4 (0xa18 per vehicle)
// 0x461360
void tReplayTrainBlock::StoreTrain(CTrain* v, int index) {
    type = 0x12;
    StoreVehicle(v, index);
    this->trainSpeed = v->m_fTrainSpeed;
    this->currentRailDistance = v->m_fCurrentRailDistance;
    this->length = v->m_fLength;
    trackId = v->m_nTrackId;
    this->prevCarriageRef = 0;
    this->nextCarriageRef = 0;
    if (v->m_pPrevCarriage)
        this->prevCarriageRef = ((CVehiclePoolSlot*)v->m_pPrevCarriage - gVehiclePool->objects) + 1;
    if (v->m_pNextCarriage)
        this->nextCarriageRef = ((CVehiclePoolSlot*)v->m_pNextCarriage - gVehiclePool->objects) + 1;
}

// 0x461410
void tReplayTrainBlock::ExtractTrainUpdateData(CTrain* v, float param_3) {
    ((tReplayVehicleBlock*)this)->ExtractVehicleUpdateData((CAutomobile*)v, param_3);
    v->m_fTrainSpeed = this->trainSpeed;
    v->m_fCurrentRailDistance = this->currentRailDistance;
    v->m_fLength = this->length;
    v->m_nTrackId = trackId;
    if (this->prevCarriageRef != 0) {
        CTrain** ref = &v->m_pPrevCarriage;
        if (*ref != 0)
            (*ref)->CleanUpOldReference((CEntity**)ref);
        int slot = gReplayVehicleSlots[this->prevCarriageRef - 1];
        CTrain* veh = (!gVehiclePool->flags[slot].free) ? (CTrain*)&gVehiclePool->objects[slot] : 0;
        *ref = veh;
        if (veh != 0)
            veh->RegisterReference((CEntity**)ref);
    }
    if (this->nextCarriageRef != 0) {
        CTrain** ref = &v->m_pNextCarriage;
        if (*ref != 0)
            (*ref)->CleanUpOldReference((CEntity**)ref);
        int slot = gReplayVehicleSlots[this->nextCarriageRef - 1];
        CTrain* veh = (!gVehiclePool->flags[slot].free) ? (CTrain*)&gVehiclePool->objects[slot] : 0;
        *ref = veh;
        if (veh != 0)
            veh->RegisterReference((CEntity**)ref);
    }
}

// 0x461500
CPed* Func_461500(tReplayPedBlock* rec, char param_2, const tReplayClothesBlock* clothes) {
    int slot = gReplayPedSlots[(unsigned char)rec->poolRef];
    if (slot < 0 || (!gPedPool->flags[slot].free && ((CPed*)(&gPedPool->objects[slot])) != 0))
        return 0;

    if (rec->pedType == 0 && param_2 != 0) {
        RequestModel(rec->modelId, 0);
        LoadAllRequestedModels(false);
    }
    if (gStreamingInfo[rec->modelId].loadState != 1) {
        RequestModel(rec->modelId, 0);
        return 0;
    }

    CPed* ped = 0;
    if (rec->pedType == 0) {
        ped = (CPed*)new (gReplayPedSlots[(unsigned char)rec->poolRef] << 8) CPlayerPed(0, 1);
        Func_460e30(ped->m_playerData->m_pPedClothesDesc, clothes);
        RebuildPlayerClothes(ped, 1);
    } else {
        if (param_2 != 0)
            return 0;
        ped = (CPed*)new (gReplayPedSlots[(unsigned char)rec->poolRef] << 8) CCivilianPed((unsigned char)rec->pedType, rec->modelId);
    }

    ped->m_nFourthPedFlags |= 0x200000u;
    ped->m_typeStatus = (ped->m_typeStatus & 7) | 8;
    ((CMatrix*)ped->m_matrix)->SetUnity();
    ped->SetCharCreatedBy(3);
    WorldRemove(ped);
    WorldAdd(ped);
    return ped;
}

// 0x4616c0
void Func_4616c0() {
    RwFrame* frame = gCamera.m_pRwCamera->object.object.parent;
    if (g_9f74b7_45f == 1) {
        gCamera.m_cameraMatrix.pos.x = g_9f7050_45f;
        gCamera.m_cameraMatrix.pos.y = g_9f704c_45f;
        gCamera.m_cameraMatrix.pos.z = g_9f7048_45f + 15.0f;
        gCamera.m_cameraMatrix.up.x = 0.0f;
        gCamera.m_cameraMatrix.up.y = 0.0f;
        gCamera.m_cameraMatrix.up.z = -1.0f;
        gCamera.m_cameraMatrix.at.x = 0.0f;
        gCamera.m_cameraMatrix.at.y = 1.0f;
        gCamera.m_cameraMatrix.at.z = 0.0f;
        gCamera.m_cameraMatrix.right.x = 1.0f;
        gCamera.m_cameraMatrix.right.y = 0.0f;
        gCamera.m_cameraMatrix.right.z = 0.0f;
    } else if (g_9f74b7_45f == 2) {
        gCamera.m_cameraMatrix.pos.x = g_9f74f4_45f;
        gCamera.m_cameraMatrix.pos.y = g_9f74f0_45f;
        gCamera.m_cameraMatrix.pos.z = g_9f74ec_45f;
        CVector fwd;
        fwd.x = g_9f7050_45f - g_9f74f4_45f;
        fwd.y = g_9f704c_45f - g_9f74f0_45f;
        fwd.z = g_9f7048_45f - g_9f74ec_45f;
        fwd.Normalise();
        CVector up = CVector(0.0f, 0.0f, 1.0f);
        CVector right, tmp;
        CVector* r = (&(tmp = CrossProduct(up, fwd)));
        right.x = r->x;
        right.y = r->y;
        right.z = r->z;
        right.Normalise();
        CVector* u = (&(tmp = CrossProduct(fwd, right)));
        up.x = u->x;
        up.y = u->y;
        up.z = u->z;
        up.Normalise();
        gCamera.m_cameraMatrix.up.x = fwd.x;
        gCamera.m_cameraMatrix.up.y = fwd.y;
        gCamera.m_cameraMatrix.up.z = fwd.z;
        gCamera.m_cameraMatrix.at.x = up.x;
        gCamera.m_cameraMatrix.at.y = up.y;
        gCamera.m_cameraMatrix.at.z = up.z;
        gCamera.m_cameraMatrix.right.x = right.x;
        gCamera.m_cameraMatrix.right.y = right.y;
        gCamera.m_cameraMatrix.right.z = right.z;
    }
    if (g_9f74b7_45f == 1 || g_9f74b7_45f == 2) {
        frame->modelling.pos.x = gCamera.m_cameraMatrix.pos.x;
        frame->modelling.pos.y = gCamera.m_cameraMatrix.pos.y;
        frame->modelling.pos.z = gCamera.m_cameraMatrix.pos.z;
        frame->modelling.at.x = gCamera.m_cameraMatrix.up.x;
        frame->modelling.at.y = gCamera.m_cameraMatrix.up.y;
        frame->modelling.at.z = gCamera.m_cameraMatrix.up.z;
        frame->modelling.up.x = gCamera.m_cameraMatrix.at.x;
        frame->modelling.up.y = gCamera.m_cameraMatrix.at.y;
        frame->modelling.up.z = gCamera.m_cameraMatrix.at.z;
        frame->modelling.right.x = gCamera.m_cameraMatrix.right.x;
        frame->modelling.right.y = gCamera.m_cameraMatrix.right.y;
        frame->modelling.right.z = gCamera.m_cameraMatrix.right.z;
    }
    CVector* camPos = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    gCamera.m_vecGameCamPos.x = camPos->x;
    gCamera.m_vecGameCamPos.y = camPos->y;
    gCamera.m_vecGameCamPos.z = camPos->z;
    gCamera.CalculateDerivedValues(false, true);
    RwMatrixUpdate(&frame->modelling);
    RwFrameUpdateObjects(frame);
    RwFrameOrthoNormalize(frame);
}

// 0x461940
void Func_461940() {
    ObjectPool<CPed>* peds = gPedPool;
    ObjectPool<CVehiclePoolSlot>* vehs = gVehiclePool;
    for (int i = vehs->size; i;) {
        i--;
        if (!vehs->flags[i].free) {
            CVehiclePoolSlot* v = &vehs->objects[i];
            if (v)
                WorldRemove(v);
        }
    }
    for (int i = peds->size; i;) {
        i--;
        if (!peds->flags[i].free) {
            CPed* p = ((CPed*)(&peds->objects[i]));
            if (p) {
                WorldRemove(p);
                if (p->m_shadow != 0)
                    gRealTimeShadows.ReturnRealTimeShadow(p->m_shadow);
            }
        }
    }
}

// a replay buffer was started: every ped's flag 0x2000 (+0x470) and every vehicle's flag 4 (+0x42b) cleared
// name: behaviour: clears the "recorded in this buffer" flags (ped 0x2000, set when RecordThisFrame writes its full record; vehicle byte 3 bit 4) at each buffer switch
// 0x4619f0
void ClearReplayRecordedFlags() {
    ObjectPool<CPed>* peds = gPedPool;
    for (int i = peds->size; i;) {
        i--;
        if (!peds->flags[i].free) {
            CPed* p = ((CPed*)(&peds->objects[i]));
            if (p)
                p->m_nSecondPedFlags &= ~0x2000u;
        }
    }
    ObjectPool<CVehiclePoolSlot>* vehicles = gVehiclePool;
    for (int i = vehicles->size; i;) {
        i--;
        if (!vehicles->flags[i].free) {
            CVehiclePoolSlot* v = &vehicles->objects[i];
            if (v)
                v->m_vehicleFlagBytes[3] &= ~4;
        }
    }
}

// 0x461a70
void Func_461a70() {
    for (int i = 0; i < 8; i++) {
        if (gReplayBufferState[i] != 0) {
            char* buf = gReplayBuffer + i * REPLAY_BUFFER_SIZE;
            int off = 0;
            while (buf[off] != 0) {
                unsigned char* rec = tReplayCursor::At<unsigned char>(buf, off);
                switch (*rec) {
                    case 1:
                        RequestModel(tReplayCursor::At<tReplayVehicleBlock>(buf, off)->modelId, 0);
                        break;
                    case 2:
                        RequestModel(tReplayCursor::At<tReplayBmxBlock>(buf, off)->modelId, 0);
                        break;
                    case 3:
                        RequestModel(tReplayCursor::At<tReplayPedBlock>(buf, off)->modelId, 0);
                        break;
                }
                off += (int)ReplaySize_460eb0(*rec);
            }
        }
    }
    LoadAllRequestedModels(false);
}

// 0x461bd0
CPed* Func_461bd0() {
    CPed* playerPed = 0;
    for (int i = 0; i < 8; i++) {
        int idx = (gReplayCursor.bufIdx + i) % 8;
        if (gReplayBufferState[idx] != 0) {
            char* buf = gReplayBuffer + idx * REPLAY_BUFFER_SIZE;
            int off = 0;
            while (buf[off] != 0) {
                char type = buf[off];
                if (type == 3) {
                    if (playerPed == 0)
                        playerPed = Func_461500(tReplayCursor::At<tReplayPedBlock>(buf, off), 1, &tReplayCursor::At<tReplayPlayerPedBlock>(buf, off)->clothes);
                } else if (type == 4 && playerPed != 0) {
                    int slot = gReplayPedSlots[tReplayCursor::At<tReplayPedUpdateBlock>(buf, off)->poolRef];
                    if (slot >= 0) {
                        CPed* ped = ((CPed*)((!gPedPool->flags[slot].free) ? &gPedPool->objects[slot] : 0));
                        if (ped == playerPed) {
                            tReplayCursor cursor = {off, buf};
                            Func_4610f0(ped, 1.0f, &cursor);
                            return playerPed;
                        }
                    }
                }
                off += (int)Func_460eb0((unsigned char)type);
            }
        }
    }
    return 0;
}

// 0x461eb0
void Func_461eb0(CVector* out) {
    CVector v = CVector(0.0f, 0.0f, 0.0f);
    *out = v;
    char* p = gReplayBuffer;
    int i = 0;
    do {
        if (gReplayBufferState[i]) {
            tReplayCursor cur = {0, p};
            unsigned char t = *p;
            while (t != 0) {
                if (t == 5) {
                    tReplayCameraFrameBlock* cf = cur.Cur<tReplayCameraFrameBlock>();
                    out->x = cf->playerX;
                    out->y = cf->playerY;
                    out->z = cf->playerZ;
                    return;
                }
                cur.off += ReplaySize_460eb0(t);
                t = p[cur.off];
            }
        }
        p += REPLAY_BUFFER_SIZE;
        i++;
    } while (p < gReplayBuffer + 8 * REPLAY_BUFFER_SIZE); // the buffer ends at gReplayMode (0xabaa48)
}

// 0x461ff0
void Func_461ff0() {
    if (g_9f74ac_45f != 0) {
        CPad::GetPad(0);
        float dx = gMouseCur.x * 0.005f;
        CPad::GetPad(0);
        float dy = gMouseCur.y * 0.005f;
        if (ABS461(dx) > 0.01f || ABS461(dy) > 0.01f) {
            if (gReplayFreeCamFrames == 0) {
                CVector* camPos = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
                CVector ppos;
                CVector* pp = FindPlayerCoors(&ppos, -1);
                CVector d;
                d.x = pp->x - camPos->x;
                d.y = pp->y - camPos->y;
                d.z = pp->z - camPos->z;
                float dist = sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
                g_9f74a0_45f = dist;
                g_9f74a0_45f = Clamp461(g_9f74a0_45f);
                CVector ppos2, ppos3;
                g_9f74a8_45f = atan2(camPos->y - FindPlayerCoors(&ppos2, -1)->y, camPos->x - FindPlayerCoors(&ppos3, -1)->x);
            }
            gReplayFreeCamFrames = 0x3c;
        }
        if (g_9f7045_45f == 0) {
            if (gReplayFreeCamFrames != 0) {
                g_9f74a8_45f += dx;
                gReplayFreeCamFrames--;
                CPad::GetPad(0);
                if (gMouseCur.lmb != 0 && (CPad::GetPad(0), gMouseCur.rmb != 0)) {
                    g_9f74a0_45f += dy * 2.0f;
                    if (g_9f74a0_45f >= 15.0f)
                        g_9f74a0_45f = 15.0f;
                    else if (g_9f74a0_45f <= 2.0f)
                        g_9f74a0_45f = 2.0f;
                } else {
                    g_9f74a4_45f += dy;
                    if (g_9f74a4_45f < -0.5f)
                        g_9f74a4_45f = -0.5f;
                    if (g_9f74a4_45f > 1.0f)
                        g_9f74a4_45f = 1.0f;
                }
                RwFrame* frame = gCamera.m_pRwCamera->object.object.parent;
                CVector offs;
                float cElev = cos(g_9f74a4_45f);
                offs.x = sin(g_9f74a8_45f) * g_9f74a0_45f * cElev;
                offs.y = cos(g_9f74a8_45f) * g_9f74a0_45f * cElev;
                offs.z = sin(g_9f74a4_45f) * g_9f74a0_45f;
                CVector cam = offs;
                float target[3] = {g_9f7050_45f, g_9f704c_45f, g_9f7048_45f};
                cam.x = target[0] + offs.x;
                cam.y = target[1] + offs.y;
                cam.z = target[2] + offs.z;
                CColPoint hit;
                int hitEnt = 0;
                if (ProcessLineOfSight(&offs, &cam, &hit, (CEntity**)&hitEnt, 1, 0, 0, 0, 0, 1, 1, 0)) {
                    CVector d = CVector(g_9f7050_45f - hit.point.x, g_9f704c_45f - hit.point.y, g_9f7048_45f - hit.point.z);
                    d.Normalise();
                    cam.x = hit.point.x + d.x * 0.25;
                    cam.y = hit.point.y + d.y * 0.25;
                    cam.z = hit.point.z + d.z * 0.25;
                }
                CVector fwd = CVector(g_9f7050_45f - cam.x, g_9f704c_45f - cam.y, g_9f7048_45f - cam.z);
                fwd.Normalise();
                CVector up = CVector(0.0f, 0.0f, 1.0f);
                CVector right, tmp;
                CVector* r = (&(tmp = CrossProduct(up, fwd)));
                right.x = r->x;
                right.y = r->y;
                right.z = r->z;
                right.Normalise();
                CVector* u = (&(tmp = CrossProduct(fwd, right)));
                up.x = u->x;
                up.y = u->y;
                up.z = u->z;
                up.Normalise();
                gCamera.m_cameraMatrix.pos.x = cam.x;
                gCamera.m_cameraMatrix.pos.y = cam.y;
                gCamera.m_cameraMatrix.pos.z = cam.z;
                gCamera.m_cameraMatrix.up.x = fwd.x;
                gCamera.m_cameraMatrix.up.y = fwd.y;
                gCamera.m_cameraMatrix.up.z = fwd.z;
                gCamera.m_cameraMatrix.at.x = up.x;
                gCamera.m_cameraMatrix.at.y = up.y;
                gCamera.m_cameraMatrix.at.z = up.z;
                gCamera.m_cameraMatrix.right.x = right.x;
                gCamera.m_cameraMatrix.right.y = right.y;
                gCamera.m_cameraMatrix.right.z = right.z;
                frame->modelling.pos.x = gCamera.m_cameraMatrix.pos.x;
                frame->modelling.pos.y = gCamera.m_cameraMatrix.pos.y;
                frame->modelling.pos.z = gCamera.m_cameraMatrix.pos.z;
                frame->modelling.at.x = gCamera.m_cameraMatrix.up.x;
                frame->modelling.at.y = gCamera.m_cameraMatrix.up.y;
                frame->modelling.at.z = gCamera.m_cameraMatrix.up.z;
                frame->modelling.up.x = gCamera.m_cameraMatrix.at.x;
                frame->modelling.up.y = gCamera.m_cameraMatrix.at.y;
                frame->modelling.up.z = gCamera.m_cameraMatrix.at.z;
                frame->modelling.right.x = gCamera.m_cameraMatrix.right.x;
                frame->modelling.right.y = gCamera.m_cameraMatrix.right.y;
                frame->modelling.right.z = gCamera.m_cameraMatrix.right.z;
                gCamera.CalculateDerivedValues(false, true);
                RwMatrixUpdate(&frame->modelling);
                RwFrameUpdateObjects(frame);
                RwFrameOrthoNormalize(frame);
            }
        } else {
            gReplayFreeCamFrames = 0;
        }
    }
    RwCameraSetNearClipPlane(gRwCamera, 70.0f);
    if (gReplayFreeCamFrames != 0) {
        CPed* p = (CPed*)FindPlayerPed(-1);
        if (p)
            p->m_flags |= 0x80u;
        CVehicle* v = FindPlayerVehicle(-1, false);
        if (v)
            v->m_flags |= 0x80u;
    }
}

// 0x462670
bool Func_462670(unsigned int param_1) {
    for (int i = 0; i < 8; i++) {
        if (gReplayBufferState[i] != 0) {
            unsigned char* buf = (unsigned char*)gReplayBuffer + i * REPLAY_BUFFER_SIZE;
            int off = 0;
            while (buf[off] != 0) {
                if (buf[off] == 3 && buf[off + 1] == param_1)
                    return 1;
                off += (int)Func_460eb0(buf[off]);
            }
        }
    }
    return 0;
}

// 0x462780
bool Func_462780(unsigned int param_1) {
    for (int i = 0; i < 8; i++) {
        if (gReplayBufferState[i] != 0) {
            unsigned char* buf = (unsigned char*)gReplayBuffer + i * REPLAY_BUFFER_SIZE;
            int off = 0;
            while (buf[off] != 0) {
                unsigned char type = buf[off];
                switch (type) {
                    case 1:
                    case 2:
                    case 0xf:
                    case 0x10:
                    case 0x11:
                    case 0x12:
                        if (buf[off + 1] == param_1)
                            return 1;
                        break;
                    case 4:
                        if (buf[off + 3] != 0 && (unsigned int)(buf[off + 3] - 1) == param_1)
                            return 1;
                        break;
                }
                off += (int)ReplaySize_460eb0(type);
            }
        }
    }
    return 0;
}

// 0x462910
CPlayerInfo* CPlayerInfo::Func_462910(const CPlayerInfo* src) {
    m_ped = src->m_ped;
    m_PlayerData.Func_460b10(&src->m_PlayerData);
    m_pRemoteVehicle = src->m_pRemoteVehicle;
    pSpecCar = src->pSpecCar;
    m_nMoney = src->m_nMoney;
    m_nDisplayMoney = src->m_nDisplayMoney;
    m_nCollectablesPickedUp = src->m_nCollectablesPickedUp;
    m_nTotalNumCollectables = src->m_nTotalNumCollectables;
    nLastBumpPlayerCarTimer = src->nLastBumpPlayerCarTimer;
    TaxiTimer = src->TaxiTimer;
    m_nVehicleTimeCounter = src->m_nVehicleTimeCounter;
    bTaxiTimerScore = src->bTaxiTimerScore;
    m_enterExitLatch = src->m_enterExitLatch;
    m_pLastTargetVehicle = src->m_pLastTargetVehicle;
    m_nPlayerState = src->m_nPlayerState;
    m_bAfterRemoteVehicleExplosion = src->m_bAfterRemoteVehicleExplosion;
    m_bCreateRemoteVehicleExplosion = src->m_bCreateRemoteVehicleExplosion;
    m_bFadeAfterRemoteVehicleExplosion = src->m_bFadeAfterRemoteVehicleExplosion;
    m_nTimeOfRemoteVehicleExplosion = src->m_nTimeOfRemoteVehicleExplosion;
    m_nLastTimeEnergyLost = src->m_nLastTimeEnergyLost;
    m_nLastTimeArmourLost = src->m_nLastTimeArmourLost;
    LastTimeBigGunFired = src->LastTimeBigGunFired;
    TimesUpsideDownInARow = src->TimesUpsideDownInARow;
    TimesStuckInARow = src->TimesStuckInARow;
    nCarTwoWheelCounter = src->nCarTwoWheelCounter;
    fCarTwoWheelDist = src->fCarTwoWheelDist;
    m_nCarLess3WheelCounter = src->m_nCarLess3WheelCounter;
    nBikeRearWheelCounter = src->nBikeRearWheelCounter;
    fBikeRearWheelDist = src->fBikeRearWheelDist;
    nBikeFrontWheelCounter = src->nBikeFrontWheelCounter;
    fBikeFrontWheelDist = src->fBikeFrontWheelDist;
    nTempBufferCounter = src->nTempBufferCounter;
    m_nBestCarTwoWheelsTimeMs = src->m_nBestCarTwoWheelsTimeMs;
    m_fBestCarTwoWheelsDistM = src->m_fBestCarTwoWheelsDistM;
    m_nBestBikeWheelieTimeMs = src->m_nBestBikeWheelieTimeMs;
    m_fBestBikeWheelieDistM = src->m_fBestBikeWheelieDistM;
    m_nBestBikeStoppieTimeMs = src->m_nBestBikeStoppieTimeMs;
    m_fBestBikeStoppieDistM = src->m_fBestBikeStoppieDistM;
    m_nCarDensityForCurrentZone = src->m_nCarDensityForCurrentZone;
    m_fRoadDensityAroundPlayer = src->m_fRoadDensityAroundPlayer;
    TimeOfLastCarExplosionCaused = src->TimeOfLastCarExplosionCaused;
    ExplosionMultiplier = src->ExplosionMultiplier;
    m_nHavocCaused = src->m_nHavocCaused;
    m_nNumHoursDidntEat = src->m_nNumHoursDidntEat;
    field_146 = src->field_146;
    m_fCurrentChaseValue = src->m_fCurrentChaseValue;
    m_bDoesNotGetTired = src->m_bDoesNotGetTired;
    m_bFastReload = src->m_bFastReload;
    m_bFireProof = src->m_bFireProof;
    m_nMaxHealth = src->m_nMaxHealth;
    m_nMaxArmour = src->m_nMaxArmour;
    m_bGetOutOfJailFree = src->m_bGetOutOfJailFree;
    m_bFreeHealthCare = src->m_bFreeHealthCare;
    m_bCanDoDriveBy = src->m_bCanDoDriveBy;
    m_nBustedAudioStatus = src->m_nBustedAudioStatus;
    m_nLastBustMessageNumber = src->m_nLastBustMessageNumber;
    m_crosshair = src->m_crosshair;
    for (int i = 0; i < 0x20; i++)
        m_skinName[i] = src->m_skinName[i];
    m_pSkinTexture = src->m_pSkinTexture;
    m_bParachuteReferenced = src->m_bParachuteReferenced;
    m_nRequireParachuteTimer = src->m_nRequireParachuteTimer;
    return this;
}

// cutscene / replay-ish state reset; clears a ped flag (0x2000 at +0x470) and a vehicle flag (4 at +0x42b)
// name: behaviour: full reset of the replay state (buffers, cursor, mode, flags); called once at startup by CGame::Init2
// 0x462c70
void InitReplay() {
    ObjectPool<CPed>* peds = gPedPool;
    gReplayRecordOffset = 0;
    gReplayCursor.off = 0;
    gReplayCursor.base = 0;
    gReplayCursor.bufIdx = 0;
    gReplayMode = 0;
    gDeadCode_9f74d8 = 0;
    gDeadCode_9f74d4 = 0;
    gDeadCode_9f74d0 = 0;
    gDeadCode_9f74cc = 0;
    gReplaySavedCamera = 0;
    gDeadCode_9f74c0 = 0;
    memset(gReplayBufferState, 0, 8);
    gReplayRecordBufferIndex = 0;
    gReplayRecordBuffer = gReplayBuffer;
    gReplayBufferState[0] = 2;
    gReplayBuffer[0] = 0;
    gReplayLoadedFromFile = 0;
    gReplayLoadedScene = 0;
    gReplayFreeCamFrames = 0;
    gDebugReplayKeys = 1;
    for (int i = peds->size; i;) {
        i--;
        if (!peds->flags[i].free) {
            CPed* p = ((CPed*)(&peds->objects[i]));
            if (p)
                p->m_nSecondPedFlags &= ~0x2000u;
        }
    }
    ObjectPool<CVehiclePoolSlot>* vehs = gVehiclePool;
    for (int i = vehs->size; i;) {
        i--;
        if (!vehs->flags[i].free) {
            CVehiclePoolSlot* v = &vehs->objects[i];
            if (v)
                v->m_vehicleFlagBytes[3] &= ~4;
        }
    }
}

// 0x462d80
void Func_462d80() {
    gReplayRecordBuffer[gReplayRecordOffset] = 0;
    gReplayBufferState[(unsigned char)gReplayRecordBufferIndex] = 1;
    gReplayRecordBufferIndex = (char)(((unsigned char)gReplayRecordBufferIndex + 1) % 8);
    gReplayBufferState[(unsigned char)gReplayRecordBufferIndex] = 2;
    gReplayRecordBuffer = gReplayBuffer + (unsigned char)gReplayRecordBufferIndex * REPLAY_BUFFER_SIZE;
    gReplayRecordOffset = 0;
    gReplayRecordBuffer[0] = 0;
    ClearReplayRecordedFlags();
}
// one replay frame: switches to the next 100000-byte buffer when this frame would not fit, then writes
// the camera / player (5), two state records (6, 7), the time (9), every vehicle by type, every ped (3
// once, 0x13 for its weapon data, then 0x460fb0), the active 0xce9510 records (10), the clock (0xc) and
// the end (8, 0)
// 0x462de0
void RecordThisFrame_462de0() {
    ObjectPool<CPed>* peds = gPedPool;
    ObjectPool<CVehiclePoolSlot>* vehs = gVehiclePool;
    int size = 0x78;
    if (0 < vehs->size) {
        int i = 0;
        do {
            if (!vehs->flags[i].free) {
                CAutomobile* v = (CAutomobile*)&vehs->objects[i];
                if (v && v->m_rwObject) {
                    switch (v->m_nVehicleSubType) {
                        case 0:
                        case 1:
                        case 2:
                        case 5:
                        case 0xb: size += 0x34; break;
                        case 3:
                        case 9:
                        case 10: size += 0x38; break;
                        case 4: size += 0x3c; break;
                        case 6: size += 0x4c; break;
                    }
                }
            }
            i++;
        } while (i < vehs->size);
    }
    for (int i = 0; i < peds->size; i++) {
        CPed* p = ((CPed*)(&peds->objects[i]));
        if (peds->flags[i].free || !p || !p->m_rwObject)
            continue;
        if (!(p->m_nSecondPedFlags & 0x2000)) {
            size += 8;
            if (p->IsPlayer())
                size += 0x78;
        }
        size += 0x34;
    }
    for (int i = 0; i < 16; i++)
        if (gBulletTraces[i].m_bExists)
            size += 0x1c;
    if ((unsigned)(gReplayRecordOffset + 0x14 + size) > REPLAY_BUFFER_SIZE) {
        gReplayRecordBuffer[gReplayRecordOffset] = 0;
        gReplayBufferState[(unsigned char)gReplayRecordBufferIndex] = 1;
        gReplayRecordBufferIndex = (char)(((unsigned char)gReplayRecordBufferIndex + 1) % 8);
        gReplayBufferState[(unsigned char)gReplayRecordBufferIndex] = 2;
        gReplayRecordBuffer = gReplayBuffer + (unsigned char)gReplayRecordBufferIndex * REPLAY_BUFFER_SIZE;
        gReplayRecordOffset = 0;
        gReplayRecordBuffer[0] = 0;
        ClearReplayRecordedFlags();
    }
    tReplayCameraFrameBlock* cf = ReplayWriteCur<tReplayCameraFrameBlock>();
    cf->type = 5;
    cf->matrix.CopyOnlyMatrix(&gCamera.m_cameraMatrix);
    CVector t;
    cf->playerX = FindPlayerCoors(&t, -1)->x;
    cf->playerY = FindPlayerCoors(&t, -1)->y;
    cf->playerZ = FindPlayerCoors(&t, -1)->z;
    cf->underwaterness = gUnderWaterness;
    cf->remoteVehicle = gPlayerInfos[gPlayerIndex].m_pRemoteVehicle != 0;
    gReplayRecordOffset += 0x5c;
    tReplayClockBlock* r = ReplayWriteCur<tReplayClockBlock>();
    r->type = 6;
    r->hours = gClockHours;
    r->minutes = gClockMinutes;
    gReplayRecordOffset += 4;
    tReplayWeatherBlock* wb = ReplayWriteCur<tReplayWeatherBlock>();
    wb->type = 7;
    wb->oldWeather = (char)gOldWeather;
    wb->newWeather = (char)gNewWeather;
    wb->interp = gInterp;
    gReplayRecordOffset += 8;
    tReplayTimeMsBlock* tm = ReplayWriteCur<tReplayTimeMsBlock>();
    tm->type = 9;
    tm->timeMs = gTimeMs;
    gReplayRecordOffset += 8;
    for (int i = 0; i < vehs->size; i++) {
        CAutomobile* v = (CAutomobile*)&vehs->objects[i];
        if (vehs->flags[i].free || !v || !v->m_rwObject)
            continue;
        tReplayVehicleBlock* rec = ReplayWriteCur<tReplayVehicleBlock>();
        tReplayVehicleBlock* b = rec;
        float bikeSteerY;
        switch (v->m_nVehicleSubType) {
            case 0:
            case 1:
            case 2:
            case 5:
            case 0xb:
                b->type = 1;
                rec->StoreVehicle(v, i);
                gReplayRecordOffset += 0x34;
                break;
            case 3:
                b->type = 0x10;
                rec->StoreVehicle(v, i);
                ((tReplayHeliBlock*)rec)->rotorSpeed = v->m_wheelSpeed[1];
                gReplayRecordOffset += 0x38;
                break;
            case 4:
                b->type = 0x11;
                rec->StoreVehicle(v, i);
                ((tReplayPlaneBlock*)rec)->field_38 = ((CPlane*)v)->field_9c8;
                ((tReplayPlaneBlock*)rec)->propSpeed = ((CPlane*)v)->m_fPropSpeed;
                gReplayRecordOffset += 0x3c;
                break;
            case 6:
                ((tReplayTrainBlock*)rec)->StoreTrain((CTrain*)v, i);
                gReplayRecordOffset += 0x4c;
                break;
            case 9:
                // sic: the original keeps one shared steer conversion (bikeSteer) for both bike subtypes
                b->type = 2;
                rec->StoreVehicle(v, i);
                ((tReplayBikeBlock*)rec)->animLean = (char)(int)(GetReplayRideAnimVector((CVehicle*)v)->z * 50.0);
                bikeSteerY = GetReplayRideAnimVector((CVehicle*)v)->y;
                goto bikeSteer;
            case 10:
                b->type = 0xf;
                rec->StoreVehicle(v, i);
                ((tReplayBikeBlock*)rec)->animLean = (char)(int)(GetReplayRideAnimVector((CVehicle*)v)->z * 50.0);
                bikeSteerY = GetReplayRideAnimVector((CVehicle*)v)->y;
            bikeSteer:
                ((tReplayBikeBlock*)rec)->steerAngle = (char)(int)(bikeSteerY * 50.0);
                gReplayRecordOffset += 0x38;
                break;
        }
    }
    for (int i = 0; i < peds->size; i++) {
        CPed* p = ((CPed*)(&peds->objects[i]));
        if (peds->flags[i].free || !p || !p->m_rwObject)
            continue;
        if (!(p->m_nSecondPedFlags & 0x2000)) {
            tReplayPedBlock* b = ReplayWriteCur<tReplayPedBlock>();
            b->type = 3;
            b->poolRef = (char)i;
            b->modelId = p->m_modelIndex;
            if ((unsigned short)(p->m_modelIndex - 290) <= 10)
                b->modelId = 7;
            b->pedType = (char)p->m_pedType;
            gReplayRecordOffset += 8;
            if (p->IsPlayer()) {
                MakeRecord13_460db0(p->m_playerData->m_pPedClothesDesc, ReplayWriteCur<tReplayClothesBlock>());
                gReplayRecordOffset += 0x78;
            }
            p->m_nSecondPedFlags |= 0x2000;
        }
        RecordPed_460fb0(p, i);
    }
    for (int i = 0; i < 16; i++) {
        CBulletTrace* s = &gBulletTraces[i];
        if (!s->m_bExists)
            continue;
        tReplayBulletBlock* b = ReplayWriteCur<tReplayBulletBlock>();
        b->type = 10;
        b->index = (unsigned char)i;
        b->start = s->m_vecStart;
        b->end = s->m_vecEnd;
        gReplayRecordOffset += 0x1c;
    }
    tReplayCameraBlock* cb = ReplayWriteCur<tReplayCameraBlock>();
    cb->type = 0xc;
    cb->field_4 = gCamera.m_nCamShakeStart;
    cb->field_8 = gCamera.m_fCamShakeForce;
    cb->flags ^= (cb->flags ^ gVideoCam) & 1;
    cb->flags ^= (gLiftCam * 2 ^ cb->flags) & 2;
    cb->area = (char)gCurrArea;
    gReplayRecordOffset += 0x10;
    gReplayRecordBuffer[gReplayRecordOffset] = 8;
    gReplayRecordOffset += 4;
    gReplayRecordBuffer[gReplayRecordOffset] = 0;
}
// while recording, a record 0xd with the vehicle's pool index
// 0x4633e0
void RecordVehicleDeleted(CVehicle* v) {
    if (gReplayMode != 0)
        return;
    if ((unsigned)(gReplayRecordOffset + 4) > 99984)
        Func_462d80();
    tReplayRemoveBlock* b = ReplayWriteCur<tReplayRemoveBlock>();
    b->type = 0xd;
    b->index = (short)((int)((CVehiclePoolSlot*)v - gVehiclePool->objects));
    gReplayRecordOffset += 4;
    gReplayRecordBuffer[gReplayRecordOffset] = 0;
}

// while recording, a record 0xe with the ped's pool index
// 0x463450
void RecordPedDeleted(CPed* p) {
    if (gReplayMode != 0)
        return;
    if ((unsigned)(gReplayRecordOffset + 4) > 99984)
        Func_462d80();
    tReplayRemoveBlock* b = ReplayWriteCur<tReplayRemoveBlock>();
    b->type = 0xe;
    b->index = (short)gPedPool->GetIndex(p);
    gReplayRecordOffset += 4;
    gReplayRecordBuffer[gReplayRecordOffset] = 0;
}

// name: behaviour: empties the replay buffers unless a playback is running
// 0x4634c0
void EmptyReplayBuffer() {
    if (gReplayMode == 1)
        return;
    ObjectPool<CPed>* peds = gPedPool;
    memset(gReplayBufferState, 0, 8); // all 8 bytes, as in InitReplay
    gReplayRecordOffset = 0;
    gReplayRecordBufferIndex = 0;
    gReplayRecordBuffer = gReplayBuffer;
    gReplayBufferState[0] = 2;
    gReplayBuffer[0] = 0;
    for (int i = peds->size; i;) {
        i--;
        if (!peds->flags[i].free) {
            CPed* p = ((CPed*)(&peds->objects[i]));
            if (p)
                p->m_nSecondPedFlags &= ~0x2000u;
        }
    }
    ObjectPool<CVehiclePoolSlot>* vehs = gVehiclePool;
    for (int i = vehs->size; i;) {
        i--;
        if (!vehs->flags[i].free) {
            CVehiclePoolSlot* v = &vehs->objects[i];
            if (v)
                v->m_vehicleFlagBytes[3] &= ~4;
        }
    }
}

// name: behaviour: after a playback, deletes the replay-created peds/vehicles, re-adds the rest and restores the saved camera, player info, clock, timers and weather
// 0x463580
void RestoreStateAfterPlayback() {
    for (int i = 0; i < gPedPool->size; i++) {
        if (!gPedPool->flags[i].free) {
            CPed* p = ((CPed*)(&gPedPool->objects[i]));
            if (p) {
                if ((p->m_nFourthPedFlags & 0x200000u) != 0) {
                    void* intel = p->m_playerData;
                    if (intel != 0)
                        ((CPlayerPedData*)intel)->ClearIntelligence();
                    WorldRemove(p);
                    delete p;
                } else {
                    WorldAdd(p);
                }
            }
        }
    }
    for (int i = 0; i < gVehiclePool->size; i++) {
        if (!gVehiclePool->flags[i].free) {
            CVehiclePoolSlot* v = &gVehiclePool->objects[i];
            if (v) {
                if ((v->m_vehicleLowerFlagBytes[3] & 8) != 0) {
                    WorldRemove(v);
                    delete v;
                } else {
                    WorldAdd(v);
                }
            }
        }
    }
    memcpy(&gCamera, gReplaySavedCamera, sizeof(CCamera));
    operator delete(gReplaySavedCamera);
    gReplaySavedCamera = 0;
    gPlayerInfos[0].Func_462910(&gReplayPlayerInfo);
    gTimeScale = gReplaySavedTimeScale;
    gPrevTimeInMs = gReplaySavedPrevTimeInMs;
    gTimeStep = gReplaySavedTimeStep;
    gPPPPrevTimeInMs = gReplaySavedPPPPrevTimeInMs;
    gTimeStepNonClipped = gReplaySavedTimeStepNonClipped;
    gTimeMs = gReplaySavedTimeMs;
    gReplaySavedClockMinutes++;
    gPPrevTimeInMs = gReplaySavedPPrevTimeInMs;
    gTimeInMsNonClipped = gReplaySavedTimeInMsNonClipped;
    gTime2 = gReplaySavedTime2;
    gPPPrevTimeInMs = gReplaySavedPPPrevTimeInMs;
    gReplayPlayerInfo.m_PlayerData.m_pWanted = 0;
    gReplayPlayerInfo.m_PlayerData.m_pPedClothesDesc = 0;
    gReplayPlayerInfo.m_PlayerData.m_pArrestingCop = 0;
    gReplayPlayerInfo.m_pSkinTexture = 0;
    CTimer::m_FrameCounter = gReplaySavedFrameCounter;
    SetTimeOfDay(gReplaySavedClockHours, gReplaySavedClockMinutes, 0);
    gInterp = gReplaySavedInterp;
    gOldWeather = gReplaySavedOldWeather;
    gNewWeather = gReplaySavedNewWeather;
    gCurrArea = (unsigned char)gReplaySavedCurrArea;
    gPedTypeCounts[0] = (unsigned int)gReplaySavedPedTypeCount1;
    for (int k = 0; k < 4; k++) {
        gPedTypeCounts[1 + k] = gReplaySavedPedTypeCounts[k];
        gPedTypeCounts[16 + k] = gReplaySavedPedTypeCounts[15 + k];
    }
}

// 0x4637d0
void Func_4637d0() {
    for (int i = 0; i < 0x8c; i++)
        gReplayPedSlots[i] = -1;
    int dst = 0;
    for (int slot = 0; slot < 0x8c; slot++) {
        if (!gPedPool->GetAt(slot)) {
            while (!Func_462670(dst)) {
                dst++;
                if (dst >= 0x8c)
                    return;
            }
            gReplayPedSlots[dst] = slot;
            dst++;
            if (dst >= 0x8c)
                return;
        }
    }
}

// 0x463850
void Func_463850() {
    int dst = 0;
    for (int i = 0; i < 0x6e; i++)
        gReplayVehicleSlots[i] = -1;
    for (int slot = 0; slot < 0x6e; slot++) {
        if (!gVehiclePool->GetAt(slot)) {
            while (!Func_462780(dst)) {
                dst++;
                if (dst >= 0x6e)
                    return;
            }
            gReplayVehicleSlots[dst] = slot;
            dst++;
            if (dst >= 0x6e)
                return;
        }
    }
}

// name: behaviour: ends a playback (restore state, reload scene, camera fade, volumes)
// 0x463900
void FinishReplayPlayback() {
    if (gReplayMode != 1)
        return;
    RestoreStateAfterPlayback();
    gReplayMode = 0;
    if (gReplayLoadedScene != 0) {
        float pos[3] = {g_9f7498_45f, g_9f7494_45f, g_9f7490_45f};
        gCurrLevel = GetLevelFromPosition(pos);
        LoadCollisionAroundCamera();
        StreamingLoadScene((float*)pos);
    }
    gReplayLoadedScene = 0;
    if (gReplayLoadedFromFile != 0) {
        InitReplay();
        ClearReplayRecordedFlags();
    }
    gCamera.SetFadeColour(0, 0, 0);
    gCamera.Fade(0.0f, 0);
    gCamera.ProcessFade();
    gCamera.Fade(1.0f, 1);
    gFireManager.CreateAllFxSystems();
    AudioEngine.SetEffectsMasterVolume(gMenu.m_nSfxVolume);
    AudioEngine.SetMusicMasterVolume(gMenu.m_nRadioVolume);
    if (FindPlayerVehicle(-1, false) && ((FindPlayerVehicle(-1, false)->m_typeStatus & 0xf8) != 0x28)) {
        FindPlayerVehicle(-1, false)->GetVehicleAudio().TurnOnRadioForVehicle();
        AudioEngine.RetuneRadio((unsigned char)g_9f748c_45f);
    }
}

// 0x463a40
void Func_463a40() {
    gReplaySavedCamera = (CCamera*)operator_new_852ef2(sizeof(CCamera));
    memcpy(gReplaySavedCamera, &gCamera, sizeof(CCamera));
    gReplayPlayerInfo.Func_462910(&gPlayerInfos[0]);
    gReplaySavedTimeScale = gTimeScale;
    gPlayerInfos[0].m_PlayerData.m_pWanted = 0;
    gPlayerInfos[0].m_PlayerData.m_pPedClothesDesc = 0;
    gReplaySavedTimeStep = gTimeStep;
    gPlayerInfos[0].m_PlayerData.m_pArrestingCop = 0;
    gPlayerInfos[0].m_pSkinTexture = 0;
    gReplaySavedTimeStepNonClipped = gTimeStepNonClipped;
    gPlayerInfos[0].m_PlayerData.m_nMeleeWeaponAnimReferenced = 0;
    gPlayerInfos[0].m_PlayerData.m_nMeleeWeaponAnimReferencedExtra = 0;
    gReplaySavedInterp = gInterp;
    gReplaySavedTimeMs = gTimeMs;
    gReplaySavedTimeInMsNonClipped = gTimeInMsNonClipped;
    gReplaySavedPrevTimeInMs = gPrevTimeInMs;
    gReplaySavedPPrevTimeInMs = gPPrevTimeInMs;
    gReplaySavedPPPrevTimeInMs = gPPPrevTimeInMs;
    gReplaySavedPPPPrevTimeInMs = gPPPPrevTimeInMs;
    gReplaySavedTime2 = gTime2;
    gReplaySavedFrameCounter = CTimer::m_FrameCounter;
    gReplaySavedClockHours = gClockHours;
    gReplaySavedClockMinutes = gClockMinutes;
    gReplaySavedOldWeather = gOldWeather;
    gReplaySavedNewWeather = gNewWeather;
    // copied in the original's order (high end, middle, low end)
    gReplaySavedPedTypeCounts[18] = gPedTypeCounts[19];
    gReplaySavedPedTypeCounts[17] = gPedTypeCounts[18];
    gReplaySavedPedTypeCounts[16] = gPedTypeCounts[17];
    gReplaySavedPedTypeCounts[15] = gPedTypeCounts[16];
    gReplaySavedPedTypeCounts[4] = gPedTypeCounts[5];
    gReplaySavedPedTypeCounts[5] = gPedTypeCounts[6];
    gReplaySavedPedTypeCounts[6] = gPedTypeCounts[7];
    gReplaySavedPedTypeCounts[7] = gPedTypeCounts[8];
    gReplaySavedPedTypeCounts[8] = gPedTypeCounts[9];
    gReplaySavedPedTypeCounts[9] = gPedTypeCounts[10];
    gReplaySavedPedTypeCounts[10] = gPedTypeCounts[11];
    gReplaySavedPedTypeCounts[11] = gPedTypeCounts[12];
    gReplaySavedPedTypeCounts[12] = gPedTypeCounts[13];
    gReplaySavedPedTypeCounts[13] = gPedTypeCounts[14];
    gReplaySavedPedTypeCounts[14] = gPedTypeCounts[15];
    gReplaySavedPedTypeCounts[3] = gPedTypeCounts[4];
    gReplaySavedPedTypeCounts[2] = gPedTypeCounts[3];
    gReplaySavedPedTypeCounts[1] = gPedTypeCounts[2];
    gReplaySavedPedTypeCounts[0] = gPedTypeCounts[1];
    gReplaySavedPedTypeCount1 = gPedTypeCounts[0];
}

// name from behaviour (no Android counterpart): plays back the records of one replay frame, 1 when the replay ends
// 0x463c50
unsigned int PlayBackThisFrame(tReplayCursor* param_1, float param_2, unsigned int* param_3) {
    Func_74e1a0();
    for (;;) {
        tReplayTrainBlock* rec = param_1->Cur<tReplayTrainBlock>();
        char type = (char)rec->type;
        if (type == 8) {
            param_1->off += 4;
            Func_4616c0();
            return 0;
        }
        switch (type) {
            case 0: {
                unsigned char bufIdx = param_1->bufIdx;
                if (gReplayBufferState[bufIdx] == 2) {
                    FinishReplayPlayback();
                    return 1;
                }
                bufIdx = (unsigned char)((bufIdx + 1) % 8);
                param_1->bufIdx = bufIdx;
                param_1->off = 0;
                param_1->base = gReplayBuffer + bufIdx * REPLAY_BUFFER_SIZE;
                break;
            }
            case 1: {
                int slot = gReplayVehicleSlots[(unsigned char)(char)rec->poolRef];
                if (!gVehiclePool->GetAt(slot)) {
                    short model = rec->modelId;
                    if (gStreamingInfo[model].loadState != 1) {
                        RequestModel(model, 0);
                    } else {
                        CVehicle* v = 0;
                        switch (rec->vehicleSubType) { // unsigned byte: the original loads it with movzx (0x463ce0)
                            case 0: {
                                v = (CVehicle*)new (slot << 8) CAutomobile(model, 2, true);
                                break;
                            }
                            case 1: {
                                v = (CVehicle*)new (slot << 8) CMonsterTruck(model, 2);
                                break;
                            }
                            case 2: {
                                v = (CVehicle*)new (slot << 8) CQuadBike(model, 2);
                                break;
                            }
                            case 5: {
                                v = (CVehicle*)new (slot << 8) CBoat(model, 2);
                                break;
                            }
                            case 6: {
                                v = (CVehicle*)new (slot << 8) CTrain(model, 2);
                                break;
                            }
                            case 0xb: {
                                v = (CVehicle*)new (slot << 8) CTrailer(model, 2);
                                break;
                            }
                        }
                        if (v) {
                            v->m_vehicleLowerFlagBytes[3] |= 8;
                            v->m_flags &= ~1u;
                            v->m_typeStatus = (v->m_typeStatus & 7) | 8;
                            (&rec->matrix)->Decompress((CMatrix*)v->m_matrix);
                            v->m_nPrimaryColor = rec->primaryColor;
                            v->m_nSecondaryColor = rec->secondaryColor;
                            if (v->m_nVehicleSubType == 5)
                                ((CBoat*)v)->m_nBoatFlags &= 0xfb;
                            WorldAdd(v);
                        }
                    }
                }
                slot = gReplayVehicleSlots[(unsigned char)(char)rec->poolRef];
                if (!gVehiclePool->flags[slot].free && &gVehiclePool->objects[slot] != 0) {
                    CVehicle* v = &gVehiclePool->objects[slot];
                    ((tReplayVehicleBlock*)rec)->ExtractVehicleUpdateData((CAutomobile*)v, param_2);
                }
                param_1->off += 0x34;
                break;
            }
            case 2: {
                int slot = gReplayVehicleSlots[(unsigned char)(char)rec->poolRef];
                if (!gVehiclePool->GetAt(slot)) {
                    short model = rec->modelId;
                    if (gStreamingInfo[model].loadState == 1) {
                        CBike* v = new (slot << 8) CBike(model, 2);
                        if (v) {
                            v->m_vehicleLowerFlagBytes[3] |= 8;
                            v->m_flags &= ~1u;
                            v->m_typeStatus = (v->m_typeStatus & 7) | 8;
                            (&rec->matrix)->Decompress((CMatrix*)v->m_matrix);
                            v->m_nPrimaryColor = rec->primaryColor;
                            v->m_nSecondaryColor = rec->secondaryColor;
                            WorldAdd(v);
                        }
                    } else {
                        RequestModel(model, 0);
                    }
                }
                slot = gReplayVehicleSlots[(unsigned char)(char)rec->poolRef];
                if (!gVehiclePool->flags[slot].free && &gVehiclePool->objects[slot] != 0) {
                    CVehicle* v = &gVehiclePool->objects[slot];
                    ((tReplayBmxBlock*)rec)->ExtractBmxUpdateData((CBike*)v, param_2);
                }
                param_1->off += 0x38;
                break;
            }
            case 3:
                Func_461500((tReplayPedBlock*)rec, 0, 0);
                param_1->off += 8;
                break;
            case 4: {
                int slot = gReplayPedSlots[(unsigned char)(char)rec->poolRef];
                if (slot < 0) {
                    param_1->off += 0x34;
                } else {
                    CPed* ped = ((CPed*)((!gPedPool->flags[slot].free) ? &gPedPool->objects[slot] : 0));
                    Func_4610f0(ped, param_2, param_1);
                }
                break;
            }
            case 5: {
                float inv = 1.0f - param_2;
                float* camRows = &gCamera.m_cameraMatrix.right.x;
                for (int k = 0; k < 4; k++) {
                    camRows[k * 4 + 0] *= inv;
                    camRows[k * 4 + 1] *= inv;
                    camRows[k * 4 + 2] *= inv;
                }
                tReplayCameraFrameBlock* cr = (tReplayCameraFrameBlock*)rec;
                CMatrix m(cr->matrix);
                float* mRows = &m.right.x;
                for (int k = 0; k < 4; k++) {
                    mRows[k * 4 + 0] *= param_2;
                    mRows[k * 4 + 1] *= param_2;
                    mRows[k * 4 + 2] *= param_2;
                }
                gCamera.m_cameraMatrix.Func_5b1250(&m);
                RwFrame* frame = gCamera.m_pRwCamera->object.object.parent;
                frame->modelling.pos.x = gCamera.m_cameraMatrix.pos.x;
                frame->modelling.pos.y = gCamera.m_cameraMatrix.pos.y;
                frame->modelling.pos.z = gCamera.m_cameraMatrix.pos.z;
                frame->modelling.at.x = gCamera.m_cameraMatrix.up.x;
                frame->modelling.at.y = gCamera.m_cameraMatrix.up.y;
                frame->modelling.at.z = gCamera.m_cameraMatrix.up.z;
                frame->modelling.up.x = gCamera.m_cameraMatrix.at.x;
                frame->modelling.up.y = gCamera.m_cameraMatrix.at.y;
                frame->modelling.up.z = gCamera.m_cameraMatrix.at.z;
                frame->modelling.right.x = gCamera.m_cameraMatrix.right.x;
                frame->modelling.right.y = gCamera.m_cameraMatrix.right.y;
                frame->modelling.right.z = gCamera.m_cameraMatrix.right.z;
                g_9f7050_45f = g_9f7050_45f * inv + cr->playerX * param_2;
                g_9f704c_45f = g_9f704c_45f * inv + cr->playerY * param_2;
                g_9f7048_45f = g_9f7048_45f * inv + cr->playerZ * param_2;
                g_9f7045_45f = cr->remoteVehicle != 0;
                gUnderWaterness = cr->underwaterness;
                param_1->off += 0x5c;
                break;
            }
            case 6:
                SetTimeOfDay(((char)rec->poolRef), ((char)rec->health), 0);
                param_1->off += 4;
                break;
            case 7:
                gOldWeather = (unsigned char)(char)rec->poolRef;
                gNewWeather = (unsigned char)(char)rec->health;
                gInterp = ((tReplayWeatherBlock*)rec)->interp;
                param_1->off += 8;
                break;
            case 9:
                if (param_3)
                    *param_3 = ((tReplayTimeMsBlock*)rec)->timeMs;
                gTimeMs = ((tReplayTimeMsBlock*)rec)->timeMs;
                param_1->off += 8;
                break;
            case 10: {
                unsigned int idx = (unsigned char)(char)rec->gasPedal;
                gBulletTraces[idx].m_bExists = true;
                gBulletTraces[idx].m_vecStart = (&rec->matrix.pos)[0];
                gBulletTraces[idx].m_vecEnd = (&rec->matrix.pos)[1];
                param_1->off += 0x1c;
                break;
            }
            case 0xc:
                gCamera.m_nCamShakeStart = ((tReplayCameraBlock*)rec)->field_4;
                gCamera.m_fCamShakeForce = ((tReplayCameraBlock*)rec)->field_8;
                gVideoCam = ((tReplayCameraBlock*)rec)->flags & 1;
                gLiftCam = (((tReplayCameraBlock*)rec)->flags >> 1) & 1;
                gCurrArea = ((tReplayCameraBlock*)rec)->area;
                param_1->off += 0x10;
                break;
            case 0xd: {
                int slot = gReplayVehicleSlots[((tReplayRemoveBlock*)rec)->index];
                if (slot >= 0 && !gVehiclePool->flags[slot].free) {
                    CVehicle* v = &gVehiclePool->objects[slot];
                    if (v) {
                        WorldRemove(v);
                        delete v;
                    }
                }
                param_1->off += 4;
                break;
            }
            case 0xe: {
                int slot = gReplayPedSlots[((tReplayRemoveBlock*)rec)->index];
                if (slot >= 0 && !gPedPool->flags[slot].free) {
                    CPed* p = ((CPed*)(&gPedPool->objects[slot]));
                    if (p) {
                        WorldRemove(p);
                        delete p;
                    }
                }
                param_1->off += 4;
                break;
            }
            case 0xf: {
                int slot = gReplayVehicleSlots[(unsigned char)(char)rec->poolRef];
                if (!gVehiclePool->GetAt(slot)) {
                    short model = rec->modelId;
                    if (gStreamingInfo[model].loadState == 1) {
                        CBmx* v = new (slot << 8) CBmx(model, 2);
                        if (v) {
                            v->m_vehicleLowerFlagBytes[3] |= 8;
                            v->m_flags &= ~1u;
                            v->m_typeStatus = (v->m_typeStatus & 7) | 8;
                            (&rec->matrix)->Decompress((CMatrix*)v->m_matrix);
                            v->m_nPrimaryColor = rec->primaryColor;
                            v->m_nSecondaryColor = rec->secondaryColor;
                            WorldAdd(v);
                        }
                    } else {
                        RequestModel(model, 0);
                    }
                }
                slot = gReplayVehicleSlots[(unsigned char)(char)rec->poolRef];
                if (!gVehiclePool->flags[slot].free && &gVehiclePool->objects[slot] != 0) {
                    CVehicle* v = &gVehiclePool->objects[slot];
                    ((tReplayBikeBlock*)rec)->ExtractBikeUpdateData((CBike*)v, param_2);
                }
                param_1->off += 0x38;
                break;
            }
            case 0x10: {
                int slot = gReplayVehicleSlots[(unsigned char)(char)rec->poolRef];
                if (!gVehiclePool->GetAt(slot)) {
                    short model = rec->modelId;
                    if (gStreamingInfo[model].loadState == 1) {
                        CHeli* v = new (slot << 8) CHeli(model, 2);
                        if (v) {
                            v->m_vehicleLowerFlagBytes[3] |= 8;
                            v->m_flags &= ~1u;
                            v->m_typeStatus = (v->m_typeStatus & 7) | 8;
                            (&rec->matrix)->Decompress((CMatrix*)v->m_matrix);
                            v->m_nPrimaryColor = rec->primaryColor;
                            v->m_nSecondaryColor = rec->secondaryColor;
                            WorldAdd(v);
                        }
                    } else {
                        RequestModel(model, 0);
                    }
                }
                slot = gReplayVehicleSlots[(unsigned char)(char)rec->poolRef];
                if (!gVehiclePool->flags[slot].free && &gVehiclePool->objects[slot] != 0) {
                    CHeli* v = (CHeli*)&gVehiclePool->objects[slot];
                    ((tReplayVehicleBlock*)rec)->ExtractVehicleUpdateData(v, param_2);
                    v->m_wheelSpeed[1] = rec->trainSpeed;
                }
                param_1->off += 0x38;
                break;
            }
            case 0x11: {
                int slot = gReplayVehicleSlots[(unsigned char)(char)rec->poolRef];
                if (!gVehiclePool->GetAt(slot)) {
                    short model = rec->modelId;
                    if (gStreamingInfo[model].loadState == 1) {
                        CPlane* v = new (slot << 8) CPlane(model, 2);
                        if (v) {
                            v->m_vehicleLowerFlagBytes[3] |= 8;
                            v->m_flags &= ~1u;
                            v->m_typeStatus = (v->m_typeStatus & 7) | 8;
                            (&rec->matrix)->Decompress((CMatrix*)v->m_matrix);
                            v->m_nPrimaryColor = rec->primaryColor;
                            v->m_nSecondaryColor = rec->secondaryColor;
                            WorldAdd(v);
                        }
                    } else {
                        RequestModel(model, 0);
                    }
                }
                slot = gReplayVehicleSlots[(unsigned char)(char)rec->poolRef];
                if (!gVehiclePool->flags[slot].free && &gVehiclePool->objects[slot] != 0) {
                    CPlane* v = (CPlane*)&gVehiclePool->objects[slot];
                    ((tReplayVehicleBlock*)rec)->ExtractVehicleUpdateData(v, param_2);
                    v->field_9c8 = rec->currentRailDistance;
                    v->m_fPropSpeed = rec->trainSpeed;
                }
                param_1->off += 0x3c;
                break;
            }
            case 0x12: {
                int slot = gReplayVehicleSlots[(unsigned char)(char)rec->poolRef];
                if (!gVehiclePool->GetAt(slot)) {
                    short model = rec->modelId;
                    if (gStreamingInfo[model].loadState == 1) {
                        CTrain* v = new (slot << 8) CTrain(model, 2);
                        if (v) {
                            v->m_vehicleLowerFlagBytes[3] |= 8;
                            v->m_flags &= ~1u;
                            v->m_typeStatus = (v->m_typeStatus & 7) | 8;
                            (&rec->matrix)->Decompress((CMatrix*)v->m_matrix);
                            v->m_nPrimaryColor = rec->primaryColor;
                            v->m_nSecondaryColor = rec->secondaryColor;
                            WorldAdd(v);
                        }
                    } else {
                        RequestModel(model, 0);
                    }
                }
                slot = gReplayVehicleSlots[(unsigned char)(char)rec->poolRef];
                if (!gVehiclePool->flags[slot].free && &gVehiclePool->objects[slot] != 0) {
                    CVehicle* v = &gVehiclePool->objects[slot];
                    rec->ExtractTrainUpdateData((CTrain*)v, param_2);
                }
                param_1->off += 0x4c;
                break;
            }
            case 0x13:
                param_1->off += 0x78;
                break;
            default:
                break;
        }
    }
}

// 0x464970
void Func_464970(int a, float b, float c, float d, int e) {
    if (gReplayMode != 0)
        return;
    Func_74e180();
    ReleaseVehicleStencilShadowRecords();
    g_9f74f4_45f = b;
    g_9f74f0_45f = c;
    gReplayMode = 1;
    g_9f74ec_45f = d;
    g_9f74b7_45f = (char)a;
    gReplayLoadedFromFile = 0;
    g_9f74ac_45f = 1;
    gReplayFreeCamFrames = 0;
    if (FindPlayerVehicle(-1, false) != 0) {
        g_9f748c_45f = AERadioTrackManager.GetCurrentRadioStationID();
        AudioEngine.StopRadio(0, 0);
    } else {
        g_9f748c_45f = 0;
    }
    gReplaySavedCurrArea = (char)gCurrArea;
    int i = 0;
    while (i < 8 && gReplayBufferState[i] != 2)
        i++;
    int idx = (i + 1) % 8;
    while (gReplayBufferState[idx] != 2 && gReplayBufferState[idx] != 1)
        idx = (idx + 1) % 8;
    CVector pos = CVector(0.0f, 0.0f, 0.0f);
    unsigned char cur = (unsigned char)idx;
    gReplayCursor.bufIdx = cur;
    gReplayCursor.base = gReplayBuffer + cur * REPLAY_BUFFER_SIZE;
    gReplayCursor.off = 0;
    Func_5b8ae0(pos, 999999.9f);
    Func_463a40();
    Func_4637d0();
    Func_463850();
    Func_461940();
    ClearSkidmarks();
    Func_461a70();
    gPlayerInfos[0].m_ped = (CPlayerPed*)Func_461bd0();
    if ((char)e == 0) {
        gReplayLoadedScene = 1;
        g_9f7498_45f = (gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos())->x;
        g_9f7494_45f = (gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos())->y;
        CVector* camPos = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
        g_9f7490_45f = camPos->z;
        Func_461eb0(&pos);
        gCurrLevel = GetLevelFromPosition(&pos.x);
        LoadCollisionAroundCamera();
        StreamingLoadScene(&pos.x);
    } else {
        gReplayLoadedScene = 0;
    }
    Func_775fc0_445();
    InitFxRecords_769590();
    Func_734ac0();
    gFireManager.DestroyAllFxSystems();
    gCamera.Restore();
    CDraw::SetFOV(70.0f);
    gCamera.SetFadeColour(0, 0, 0);
    gCamera.Fade(0.0f, 0);
    gCamera.ProcessFade();
    gCamera.Fade(1.5f, 1);
}

// 0x464bd0
bool Func_464bd0(unsigned int param_1) {
    unsigned int t = 0;
    if (param_1 != 0) {
        do {
            if ((char)PlayBackThisFrame(&gReplayCursor, 1.0f, &t) != 0)
                return 0;
        } while (t < param_1);
    }
    return 1;
}

// the replay buffers from replay.rep (user files folder): the "GtaSA29" header, then 100000-byte buffers, the
// last one read current; then the playback starts (0x464970) with the camera from the replay
// 0x464c20
void Func_464c20() {
    SetUserFilesWorkDir();
    FILE* f = FileOpen("replay.rep", "rb");
    if (f) {
        FileRead(f, gStatNameBuf, 8);
        if (strncmp(gStatNameBuf, "GtaSA29", 8)) {
            FileClose(f);
            SetWorkDir("");
            return;
        }
        int i = 0;
        if (FileRead(f, gReplayBuffer, REPLAY_BUFFER_SIZE)) {
            char* buf = gReplayBuffer;
            do {
                buf += REPLAY_BUFFER_SIZE;
                gReplayBufferState[i++] = 1;
            } while (FileRead(f, buf, REPLAY_BUFFER_SIZE));
        }
        gReplayBufferState[i - 1] = 2; // sic: [-1] when no buffer was read
        if (i < 8)
            memset(&gReplayBufferState[i], 0, 8 - i);
        FileClose(f);
        SetWorkDir("");
        Func_464970(0, 0.0f, 0.0f, 0.0f, 0);
        gReplayLoadedFromFile = 1;
        g_9f74ac_45f = 1;
        Func_461a70();
    }
    SetWorkDir("");
}

// 0x464d40
void Func_464d40() {
    if ((char)PlayBackThisFrame(&gReplayCursor, 1.0f, 0) != 0) {
        AudioEngine.SetEffectsMasterVolume(gMenu.m_nSfxVolume);
        AudioEngine.SetMusicMasterVolume(gMenu.m_nRadioVolume);
        return;
    }
    Func_461ff0();
    AudioEngine.SetEffectsMasterVolume(0);
    AudioEngine.SetMusicMasterVolume(0);
}

// the replay: records a frame every 27 ms (or plays one back); debug keys 0x3e9..0x3eb start / load /
// stop a replay; in cutscenes, menus and the like playback ends and 0x462c70 runs
// 0x464da0
void UpdateReplay() {
    if (gCutsceneProcessing || (*(short*)&CPad::GetPad(0)->DisablePlayerControls) || gMenu.InOptionsMenu || gEntryExitState) {
        if (gReplayMode == 1)
            FinishReplayPlayback();
        InitReplay();
        return;
    }
    if (gCodePause || gUserPause)
        return;
    if (gReplayMode == 0) {
        if (gTimeMs - gReplayLastRecordTime > 0x1a) {
            gReplayLastRecordTime = gTimeMs;
            RecordThisFrame_462de0();
        }
    } else if (gReplayMode == 1)
        Func_464d40();
    if (CDraw::FadeValue || !gDebugReplayKeys)
        return;
    if (gReplayMode == 0) {
        if (gControls.GetIsKeyboardKeyJustDown(0x3e9))
            Func_464970(0, 0.0f, 0.0f, 0.0f, 0);
        else if (gControls.GetIsKeyboardKeyJustDown(0x3ea))
            Func_4609b0();
        else if (gControls.GetIsKeyboardKeyJustDown(0x3eb))
            Func_464c20();
    } else if (gReplayMode == 1 && (gControls.GetIsKeyboardKeyJustDown(0x3e9) || gControls.GetIsKeyboardKeyJustDown(0x3eb)))
        FinishReplayPlayback();
}
