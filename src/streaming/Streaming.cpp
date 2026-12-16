#include "Common.h"
#include "UpgradeLinks.h"
#include "DataGlobals.h"
#include "LoadMonitor.h"
#include "Wanted.h"
#include "StaticObjects.h"
#include "Object.h"
#include "Directory.h"
#include "StreamedScripts.h"
#include "IdList.h"
#include "MenuMgr.h"
#include "AEAudioGameState.h"
#include "PathFind.h"
#include "Ped.h"
#include "Vector.h"
#include <math.h>
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "Pool.h"
#include "PtrNode.h"
#include "StreamingInfo_407.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "VehicleModelInfo.h"
#include "TimeInfo.h"
#include "RwCamera.h"
#include "Timer.h"
#include "Sector.h"
#include "Zone.h"
#include "TxdPool.h"
#include "ZoneInfo.h"
#include "PopCycleGroups.h"
#include "AnimManager.h"
#include "DataGlobalsC.h"
#include "Pools.h"
#include "LinkList.h"
#include "PlayerInfo.h"
#include "Vehicle.h"
#include "ImgSlot.h"
#include "StreamingChannel.h"
#include "StreamingRequestTable.h"
#include "rw_min.h"
#include "rw_api.h"
#include "TxdStore.h"
#include "TheZones.h"
#include "AnimBlendAggregate.h"
#include "ColStore.h"
#include "Camera.h"
void DeleteRwObjectsBehindCamera(int limit); // 0x40e940 (defined below)
int GetTxdParent_4086d0(int slot); // 0x4086d0 (TxdParentLookup.cpp)
// Ownership inferred from monotone .bss order between surrounding globals.
int gGroupCursor[18]; // 0x95c7a0 next model per group kind
extern unsigned short gPedGroupModels[57][21]; // 0xc9c6b0
CImgSlot gImgs[8]; // 0x95c4d0
CStreamingChannel gChannels[2]; // 0x95c650
CStreamingInfo gStreamingInfo[26316]; // 0x95c8a0
int gMemoryAvailable = 0x186a000; // 0x914074 name: Android CStreaming::ms_memoryAvailable (= 25600000)
CStreamingInfo* gRequestedListTail; // 0x95c83c
CStreamingInfo* gRequestedListHead; // 0x95c840
char* gStreamingBuffers[2]; // 0x95c890
int gMemoryUsed; // 0x95c898
CStreamingInfo* gStreamingInfoBase; // 0x9dd090
int gTimeBeforeChangeVehicles; // 0x9dd09c name: Android streaming.cpp gTimeBeforeChangeVehicles
char gLoadingBigModel; // 0x95c4cc
char gLoadingPriority; // 0xc07783 name: Android CRenderer::m_loadingPriority (IsVeryBusy, the renderer's request pass)
int g_9140b8[4] = {-1, 274, 276, 275}; // 0x9140b8 4 entries: loop bound 4 at 0x40a780 (index 0 is -1)
int gZonesCurrLevel; // 0xc3099c name: Android CTheZones::m_CurrLevel (GetLevelFromPosition of the player)
int g_9140a8[4] = {-1, 416, 416, 416}; // 0x9140a8 4 entries: loop bound 4 at 0x40a780
int g_9140d8[4] = {-1, 277, 279, 278}; // 0x9140d8 4 entries: loop bound 4 at 0x40ac30
int g_9140c8[4] = {-1, 407, 407, 407}; // 0x9140c8 4 entries: loop bound 4 at 0x40ac30

// Unit 0x4071e0-0x40ff50 (split from Core/Rect.cpp; start: low objmap boundary): model streaming (streaming
// info, image list, requests, channels, load scene).
// HANDLE table indexed by (file id >> 24) (0x406980); entries are closed with CloseHandle.
extern HANDLE g_fileHandles[32]; // 0x95bc08
extern char g_fileNames[32][64]; // 0x95bc90, cleared per slot on close (name inferred: 64-byte strings)
// Streaming state set up by 0x406c40 (names from usage).
extern DWORD g_fileFlags; // 0x95bbd8: CreateFile flags, FILE_FLAG_OVERLAPPED (| NO_BUFFERING)

int OpenFileSlot(const char* name, int unused); // (streaming/MiscHelpers.cpp)
int OpenFileSlot(const char* name, int unused); // 0x4068d0
// population model groups: counts at 0xc9bfd0, 23 model ids each at 0xc9c090
extern short gPedGroupCounts[36];                                               // 0xc9bfd0 36 entries (see GameStartup.cpp)
bool IsModelInGroup_4070f0(int group, unsigned model);                          // (streaming/MiscHelpers.cpp)
__declspec(noinline) void RequestModel(int id, int flags);               // 0x408b00 (below)
__declspec(noinline) bool IsCarModelNeededInCurrentZone_408080(unsigned model); // 0x408080 (below)
__declspec(noinline) void RequestAnim(int block, int flags);                    // 0x4072c0 (below)
__declspec(noinline) void* GetTxdOfSlot_4086a0(int slot);                       // 0x4086a0 (below)
__declspec(noinline) void SetModelIsDeletable(int id);                   // 0x40a060 (below)

// 0x407200
char CStreamingRequestTable::Func_407200(int a0) { return field_4[a0].field_0; }

// 0x407220
void CStreamingInfo::Func_407220(char a0) { loadState = a0; }

// 0x407240
void CStreamingInfo::Func_407240(char a0) { flags &= ~a0; }

// 0x407250
void CStreamingInfo::Func_407250(char a0) { flags |= a0; }

// 0x407260
int CStreamingInfo::GetFlags(int mask) { return flags & mask; }

// 0x407280
void CStreamingInfo::Func_407280(short a0) { nextOnCd = a0; }

// 0x407290
void CStreamingInfo::Func_407290(char a0) { img = a0; }

// 0x4072a0 target: ?RequestTxd_4072a0@@YAXHH@Z
__declspec(noinline) void RequestTxd_4072a0(int slot, int flags) { RequestModel(slot + 20000, flags); }

// 0x4072c0
void RequestAnim(int block, int flags) { RequestModel(block + 25575, flags); }

// random int in [lo, hi) from rand()
// 0x407320
int RandomRange(int lo, int hi) {
    float r = (rand() & 0xffff) * 3.0517578125e-05;
    return (int)(r * (hi - lo)) + lo;
}

// the world sector at (x, y), both clamped to 0..119
// 0x407360
void CBaseModelInfo::SetBit9(int a0) {
    if (a0) {
        m_nFlags |= 512;
    } else {
        m_nFlags &= 65023;
    }
}

// 0x407410
CSector* GetSector(int x, int y) {
    x = x > 0 ? x : 0;
    if (x >= 119)
        x = 119;
    y = y > 0 ? y : 0;
    if (y >= 119)
        y = 119;
    return &gSectors[y * 120 + x];
}

// The repeat-sector coordinates wrap on both axes.
// 0x407460
CPtrNode** GetRepeatSector_407460(int x, int y) {
    return (CPtrNode**)gRepeatSectors[(y & 15) * 16 + (x & 15)].lists;
}

// 0x407480
CPtrNode** GetLodSector_407480(int x, int y) {
    return &gLodLists[y * 30 + x].head;
}

extern unsigned short gScanCode; // 0xc100c0
void ClearScanCodes();                       // 0x57c660
// next scan code; on wrap-around every entity's code is cleared first
// 0x4074a0
void IncrementScanCode() {
    if (gScanCode < 0xffff)
        gScanCode++;
    else {
        ClearScanCodes();
        gScanCode = 1;
    }
}

// any of the special car-group flags (0x408080) set
// 0x407530
void Func_407530(char a0) { gLoadingPriority = a0; }

// 0x4075b0
// The original stores a dword at +0x3c + 4*index, spanning the type and wheel fields.
void CVehicleModelInfo::Func_4075b0(int index, int value) { m_typeAndWheelWords[index] = value; }

extern char gCheatActive[0x5c]; // 0x9e0c58
// 0x4075d0
char GetCheatActive_4075d0(int id) { return gCheatActive[id]; }

// 0x4075e0
bool AnySpecialCarFlag_4075e0() {
    if (!gCheatActive[39] && !gCheatActive[40] && !gCheatActive[41] && !gCheatActive[42] && !gCheatActive[44] && !gCheatActive[45] && !gCheatActive[70] && !gCheatActive[75])
        return false;
    return true;
}

// 0x407630
void CStreamingInfo::Init() {
    loadState = 0;
    next = -1;
    prev = -1;
    nextOnCd = -1;
    img = 0;
    cdSize = 0;
    cdOffset = 0;
}

// links this info after the list head (lists: +0 next, +2 prev, by index)
// near-miss (93.6%, mnem 100%): the original loads head->next before storing prev; every source order tried
// either sinks/moves that store or (load first) narrows the whole body to 16-bit ops. Behaviour is the same
// unless head == this + 2.
// 0x407660
void CStreamingInfo::AddToList(CStreamingInfo* head) {
    int self = this - gStreamingInfoBase;
    int headIndex = head - gStreamingInfoBase;
    next = head->next;
    prev = (short)headIndex;
    head->next = (short)self;
    gStreamingInfoBase[next].prev = (short)self;
}

// position (image handle + offset, in sectors) and size; false when not in an image
// 0x407780
bool CStreamingInfo::GetCdPosnAndSize(int* pos, int* size) {
    if (!cdSize)
        return false;
    *pos = gImgs[img].handle + cdOffset;
    *size = cdSize;
    return true;
}

// 0x4077c0
void CStreamingInfo::SetCdPosnAndSize(int pos, int size) {
    cdOffset = pos;
    cdSize = size;
}

// first free image slot: name, opened file and the not-player-image flag; returns the slot (0 if full)
// 0x4077f0
int AddImageToList(const char* name, bool notPlayer) {
    for (int i = 0; i < 8; i++)
        if (!gImgs[i].name[0]) {
            strcpy(gImgs[i].name, name);
            gImgs[i].handle = OpenFileSlot(name, 0);
            gImgs[i].used = notPlayer;
            return i;
        }
    return 0;
}

int gChannelError; // 0x95c780
int ReadSectors(int ch, void* buf, unsigned pos, int count); // 0x406af0
unsigned CdStreamGetStatus(int ch);                          // 0x406460
bool ProcessLoadingChannel_40f330(int ch);                   // 0x40f330
void StopPadsShaking();                                          // 0x552b40
void PauseLoadingScreen();                                          // 0x59cbe0
void ContinueLoadingScreen();                                         // 0x59cbf0
extern char gLoadingPriority;                                        // 0xc07783
int gNumRequests; // 0x95c89c
// 0x4078a0
int IsVeryBusy() { // name: gta-reversed CStreaming::IsVeryBusy (same body: loading priority or more than 5 requests)
    if (!gLoadingPriority && gNumRequests <= 5)
        return 0;
    return 1;
}

// a read failed: shows CDERROR and retries the channel until it loads
// 0x4078c0
void RetryLoadFile_4078c0(int ch) {
    StopPadsShaking();
    if (gChannelError != -1) {
        PauseLoadingScreen();
        if (gChannelError == -1)
            goto done;
        while (gChannelError != -1) {
            gMenu.ShowMessage("CDERROR", 1, 0);
            switch (gChannels[ch].state) {
                case 0:
                    goto retry;
                case 1:
                    if (ProcessLoadingChannel_40f330(ch)) {
                        if (gChannels[ch].state == 2)
                            ProcessLoadingChannel_40f330(ch);
                        gChannelError = -1;
                    }
                    break;
                case 3: {
                    gChannels[ch].retries++;
                    unsigned st = CdStreamGetStatus(ch);
                    if (st == 0xff) {
                        if (CdStreamGetStatus(ch) == 0xff)
                            break;
                    } else if (st == 0xfa)
                        break;
                retry:
                    ReadSectors(ch, gStreamingBuffers[ch], gChannels[ch].sector, gChannels[ch].size);
                    gChannels[ch].state = 1;
                    gChannels[ch].counter = -600;
                    break;
                }
            }
        }
    }
done:
    ContinueLoadingScreen();
}

static CStreamingInfo* NextInList_407(CStreamingInfo* s) {
    return s->next == -1 ? 0 : &gStreamingInfoBase[s->next];
}
// 0x4079d0
void InstanceSectorModels_4079d0(CPtrList* list) {
    for (CPtrNode* node = list->head; node;) {
        CEntity* entity = (CEntity*)node->item;
        node = node->next;
        unsigned char area = entity->m_areaCode;
        if ((area == gCurrArea || area == 13) && !entity->m_rwObject)
            entity->CreateRwObject();
    }
}

// A model has an entry on disc when its recorded size is nonzero.
// 0x407a10
bool HasModelCdSize(int model) {
    if (gStreamingInfo[model].cdSize != 0)
        return true;
    return false;
}

extern CUpgradeLinks gUpgradeLinks; // 0xbc5e00
// Both a vehicle upgrade and any linked model must be loaded.
// 0x407a30
bool HasVehicleUpgradeLoaded(int id) {
    bool loaded = gStreamingInfo[id].loadState == 1;
    if (loaded) {
        int linked = gUpgradeLinks.FindOtherUpgrade(id);
        if (linked != -1)
            return gStreamingInfo[linked].loadState == 1 ? true : false;
    }
    return loaded;
}

char g_9dd0a0; // 0x9dd0a0
int gLoadSceneArg_9dd0a4; // 0x9dd0a4
// 0x407cb0
void SetLoadSceneArg(int a) {
    g_9dd0a0 = 1;
    gLoadSceneArg_9dd0a4 = a;
}

char gPopulationEnabled = 1; // 0x91407c
// 0x407cd0
void SetPopulationEnabled(char on) { gPopulationEnabled = on; }

// Clear the selected flags for every streaming entry.
// 0x407ce0
void ClearStreamingFlags(unsigned char mask) {
    for (int i = 0; i < 26316; i++)
        gStreamingInfo[i].flags &= ~mask;
}

// 0x407d60
void Func_407d60() {}

// does a requested (or channel-loading) model use this anim block?
// 0x407d70
bool IsAnimBlockUsed_407d70(int block) {
    for (CStreamingInfo* s = NextInList_407(gRequestedListHead); s != gRequestedListTail;
         s = NextInList_407(s)) {
        int id = (int)(s - gStreamingInfo);
        if (id < 20000 && gModelInfos[id]->GetAnimFileIndex() == block)
            return true;
    }
    for (int i = 0; i < 16; i++) {
        int id = gChannels[0].modelIds[i];
        if (id != -1 && id < 20000 && gModelInfos[id]->GetAnimFileIndex() == block)
            return true;
        id = gChannels[1].modelIds[i];
        if (id != -1 && id < 20000 && gModelInfos[id]->GetAnimFileIndex() == block)
            return true;
    }
    return false;
}

// name: Android CStreaming::ImGonnaUseStreamingMemory (empty, cutscene callers)
// 0x407e80
void ImGonnaUseStreamingMemory() {}

// name: Android CStreaming::IHaveUsedStreamingMemory (empty, cutscene callers)
// 0x407e90
void IHaveUsedStreamingMemory() {}

__declspec(noinline) bool Func_40e1a0(int flags); // 0x40e1a0: remove a least-used model
int gGta3ImgSlot; // 0x95c4a0 GTA3.IMG slot
int gGtaIntImgSlot; // 0x95c49c GTA_INT.IMG slot
static int AddImage_408720(const char* name) {
    for (int i = 0; i < 8; i++)
        if (!gImgs[i].name[0]) {
            strcpy(gImgs[i].name, name);
            gImgs[i].handle = OpenFileSlot(name, 0);
            gImgs[i].used = 1;
            return i;
        }
    return 0;
}
extern int gPopCycleCurrentTimeIndex;                      // 0xc98fe4
int gCopCars[5] = {599, 596, 597, 598, 523}; // 0x914080
int gCopPeds[5] = {283, 280, 281, 282, 284}; // 0x914094
extern int gZonesCurrLevel;                      // 0xc3099c
char gGenerateCopsOnBikes; // 0x9dd09a name: Android streaming.cpp gGenerateCopsOnBikes
// a loaded cop ped model: the current level's, else the first loaded of the first 4; -1 if none
// 0x407ea0
int GetLoadedCopPed() {
    int m = gCopPeds[gZonesCurrLevel];
    if (gStreamingInfo[m].loadState == 1)
        return m;
    for (int i = 0; i < 4; i++)
        if (gStreamingInfo[gCopPeds[i]].loadState == 1)
            return gCopPeds[i];
    return -1;
}

// a cop car model whose car and cop ped are loaded: the 5th pair first (when allowed), then the current
// level's, then any of the first 5 (4 without the 5th); -1 if none
// 0x407ef0
int GetLoadedCopCar(int noFifth) {
    int lvl = gZonesCurrLevel;
    if (gGenerateCopsOnBikes && !noFifth && gStreamingInfo[gCopPeds[4]].loadState == 1 && gStreamingInfo[gCopCars[4]].loadState == 1)
        return gCopCars[4];
    int car = gCopCars[lvl];
    if (gStreamingInfo[gCopPeds[lvl]].loadState == 1 && gStreamingInfo[car].loadState == 1)
        return car;
    int n = 5;
    if (noFifth)
        n = 4;
    for (int i = 0; i < n; i++)
        if (gStreamingInfo[gCopPeds[i]].loadState == 1 && gStreamingInfo[gCopCars[i]].loadState == 1)
            return gCopCars[i];
    return -1;
}

char gDisableCopsOnBikes; // 0x9dd09b name: Android streaming.cpp gDisableCopsOnBikes
// name: Android CStreaming::DisableCopBikes
// 0x407fb0
void DisableCopBikes(char a0) { gDisableCopsOnBikes = a0; }

int gRegionalPedModels_408[6] = {262, 261, 220, 234, 182, 206}; // 0x9140e8
int gRegionalPedModelIndex_408; // 0x9dd0ec

// 0x407fc0
int Func_407fc0() { return g_9140b8[gZonesCurrLevel]; }

// 0x407fd0
int Func_407fd0() { return g_9140a8[gZonesCurrLevel]; }

// 0x407fe0
int Func_407fe0() { return g_9140d8[gZonesCurrLevel]; }

// 0x408000
int GetRegionalPedModel() {
    int index = gRegionalPedModelIndex_408;
    int model = gRegionalPedModels_408[index];
    if (gStreamingInfo[model].loadState)
        return model;

    int level = gZonesCurrLevel;
    if (level) {
        float randomFraction = (float)((rand() & 0xffff) * (1.0 / 32768.0));
        index = level * 2 - (int)(randomFraction * -2.0) - 2;
        gRegionalPedModelIndex_408 = index;
    }
    return gRegionalPedModels_408[index];
}

// cars the current zone may spawn: forced groups by the special flags, else any car group with a
// weight now (0..17), or a gang group of the zone (18..27)
// 0x408070
int Func_408070() { return g_9140c8[gZonesCurrLevel]; }

// 0x408080
bool IsCarModelNeededInCurrentZone_408080(unsigned model) {
    CZoneInfo* zone = gCurrentZoneInfo;
    if (!zone)
        return false;
    if (gCheatActive[41]) {
        for (int i = 0; i < gPedGroupCounts[4]; i++)
            if (gCarGroupModels[4][i] == model)
                return true;
        return false;
    }
    if (gCheatActive[75])
        return IsModelInGroup_4070f0(3, model);
    if (gCheatActive[46])
        return IsModelInGroup_4070f0(0x1e, model);
    if (gCheatActive[47])
        return IsModelInGroup_4070f0(0x1f, model);
    if (gCheatActive[44])
        return IsModelInGroup_4070f0(0x20, model);
    if (gCheatActive[70])
        return IsModelInGroup_4070f0(0x21, model);
    int groupSet = gPopCycleCurrentTimeIndex;
    int groupIndex = gPopCycleCurrentTimeOfWeek + groupSet * 2;
    unsigned char zoneType = zone->m_popFlags;
    int g = 0;
    unsigned char* w = gPedGroupChances + ((zoneType & 0x1f) + groupIndex * 0x14) * 0x12;
    for (; g < 0x12; g++, w++)
        if (*w > 0 && IsModelInGroup_4070f0(g, model))
            return true;
    for (g = 0; g < 10; ++g) {
        if (zone->GangStrength[g] > 0 && IsModelInGroup_4070f0(g + 18, model))
            return true;
    }
    return false;
}

// special character slot loaded
// 0x4081e0
bool IsSpecialModelLoaded(int slot) { return gStreamingInfo[290 + slot].loadState == 1; }

// 0x408200
void Func_408200() {}

CIdList gSpecialCars; // 0xc9bcf0
CIdList gAppropriateCars; // 0xc9bd50
CIdList gInappropriateCars; // 0xc9bd20
CIdList gLoadedVehicles; // 0x95c80c
// the player's vehicle is of type 4, or of type 3 and faster than 0x8a1d10 (2D)
// 0x408210
bool IsPlayerVehicleFast() {
    CVehicle* v = FindPlayerVehicle(-1, false);
    if (v) {
        int t = v->m_nVehicleSubType;
        if (t == 4)
            return true;
        float* sp = &v->m_vecMoveSpeed.x;
        if (t == 3 && sqrt(sp[0] * sp[0] + sp[1] * sp[1]) > 0.1f)
            return true;
    }
    return false;
}

// loaded and on a list
// 0x408270
int IsModelLoadedAndListed_408270(int id) {
    if (gStreamingInfo[id].loadState == 1 && (gStreamingInfo[id].next >= 0 || gStreamingInfo[id].prev >= 0))
        return 1;
    return 0;
}

// a loaded vehicle model goes into the car lists it belongs to
// 0x408300
bool AddToLoadedVehiclesList_408300(int model) {
    ((CVehicleModelInfo*)gModelInfos[model])->field_50 = 0;
    CIdList* l;
    for (int i = 0; i < gPedGroupCounts[29]; i++)
        if (gCarGroupModels[29][i] == (unsigned)model) {
            l = &gSpecialCars;
            goto add;
        }
    l = IsCarModelNeededInCurrentZone_408080(model) ? &gAppropriateCars : &gInappropriateCars;
add:
    l->Add((short)model);
    for (int g = 0; g < 10; g++)
        for (int i = 0; i < gPedGroupCounts[18 + g]; i++)
            if (gCarGroupModels[18 + g][i] == (unsigned)model) {
                gGangCars[g].Add((short)model);
                break;
            }
    gLoadedVehicles.Add((short)model);
    return true;
}

int gPedModelSlots[8]; // 0x95c7e8
// Search the loaded pedestrian model slots starting with the selected slot.
// 0x4082b0
int GetLoadedPedModel(int start) {
    for (int i = 0; i < 8; ++i) {
        int model = gPedModelSlots[(i + start) % 8];
        if (model >= 0 && gStreamingInfo[model].loadState == 1)
            return model;
    }
    return 7;
}

// takes a free node, puts item in it and links it in after the head (0 if none is free)
// 0x4083b0
int Func_4083b0(int a0) {
    if (!gModelInfos[a0]->m_nRefCount) {
        if (!(gStreamingInfo[a0].flags & 6) && gStreamingInfo[a0].loadState == 1) {
            return 1;
        }
        return 0;
    }
    return 0;
}

// the txd pool's slot lookup (12-byte slots)
// 0x4084d0 target: ?GetAt@?$ObjectPool@UCTxdDef@@@@QAEPAUCTxdDef@@H@Z
template CTxdDef* ObjectPool<CTxdDef>::GetAt(int i);

// 0x408500 target: ?InsertAfter@?$CLinkNode@PAVCEntity@@@@QAEXPAU1@@Z
template void CLinkNode<CEntity*>::InsertAfter(CLinkNode<CEntity*>*);

// 0x408540 target: ?Insert@?$CLinkList@PAVCEntity@@@@QAEPAU?$CLinkNode@PAVCEntity@@@@ABQAVCEntity@@@Z
template CLinkNode<CEntity*>* CLinkList<CEntity*>::Insert(CEntity* const&);

// 0x408590 target: ?Remove@?$CLinkList@PAVCEntity@@@@QAEXPAU?$CLinkNode@PAVCEntity@@@@@Z
template void CLinkList<CEntity*>::Remove(CLinkNode<CEntity*>*);

template CPed* ObjectPool<CPed>::GetAt(int i);
// 0x4085d0 target: ?GetAt@?$ObjectPool@VCPed@@@@QAEPAVCPed@@H@Z

// Give the emitted copy a separate name so callers like CBoat::ProcessControl
// can call it while other sites still inline Magnitude.
// 0x408600
float CVector::MagnitudeCall() const { return Magnitude(); }

// the dictionary of a txd slot (sic: a free slot reads address 0)
// 0x408640
CColModel* Func_408640(int a0) { return gModelInfos[a0]->m_pColModel; }

// 0x408660
bool IsTxdSlotOccupied_408660(int slot) {
    CTxdDef* entry = gTxdPool->flags[slot].free ? 0 : &gTxdPool->objects[slot];
    return entry != 0;
}

// 0x4086a0
void* GetTxdOfSlot_4086a0(int slot) {
    CTxdDef* s = gTxdPool->flags[slot].free ? 0 : &gTxdPool->objects[slot];
    return s->txd;
}

// clears the image list and opens MODELS\GTA3.IMG and MODELS\GTA_INT.IMG
// 0x408720
void Func_408720() {
    for (int i = 0; i < 8; i++) {
        gImgs[i].name[0] = 0;
        gImgs[i].handle = 0;
    }
    gGta3ImgSlot = AddImage_408720("MODELS\\GTA3.IMG");
    gGtaIntImgSlot = AddImage_408720("MODELS\\GTA_INT.IMG");
}

CStreamingInfo* gLoadedList; // 0x95c848 head of the loaded list
int gNumPriorityRequests; // 0x95c78c
extern int gNumRequests;                          // 0x95c89c
template <class Node>
static void Instance_408(Node* n) {
    for (; n; n = n->next) {
        CEntity* e = (CEntity*)n->item;
        if ((e->m_areaCode == gCurrArea || e->m_areaCode == 0xd) && !e->m_rwObject)
            e->CreateRwObject();
    }
}

// Ownership inferred from monotone .bss order between Streaming-owned globals.
CDirectory* gExtraObjectsDir;           // 0x95c4c8 name: Android CStreaming::ms_pExtraObjectsDir
char g_95c4cf;                 // 0x95c4cf
int g_95c784_5d3;              // 0x95c784
int g_95c788_5d3;              // 0x95c788
int g_95c790_5d3;              // 0x95c790
int gMaxEntrySize;             // 0x95c88c
int g_9dd094_5d3;              // 0x9dd094

// Frees the streaming buffer and the extra-object directory.
// name: Android CStreaming::Shutdown
// 0x408850
void ShutdownStreaming() {
    RwFreeAlign(gStreamingBuffers[0]);
    gMaxEntrySize = 0;
    delete gExtraObjectsDir;
}

// rw objects for the loaded entities of this area in the streaming square around pos
// 0x408890
void InstanceLoadedModels_408890(float* pos) {
    float r = gCurrArea ? 40.0f : 80.0f;
    float xr = pos[0] - r;
    float xa = pos[0] + r;
    float yr = pos[1] - r;
    float ya = pos[1] + r;
    int x0 = (int)floor((float)(xr / 50.0 + 60.0));
    x0 = x0 > 0 ? x0 : 0;
    int y0 = (int)floor((float)(yr / 50.0 + 60.0));
    y0 = y0 > 0 ? y0 : 0;
    int x1 = (int)floor((float)(xa / 50.0 + 60.0));
    if (x1 >= 0x77) x1 = 0x77;
    int y1 = (int)floor((float)(ya / 50.0 + 60.0));
    if (y1 >= 0x77) y1 = 0x77;
    for (int j = y0; j <= y1; j++)
        for (int i = x0; i <= x1; i++) {
            int sx = i > 0 ? i : 0;
            if (sx >= 0x77) sx = 0x77;
            int sy = j > 0 ? j : 0;
            if (sy >= 0x77) sy = 0x77;
            int s = sx + sy * 120;
            Instance_408(gSectors[s].buildings.head);
            Instance_408(gRepeatSectors[(i & 0xf) + (j & 0xf) * 0x10].lists[2].first);
            Instance_408(gSectors[s].dummies.first);
        }
}

// requests a model id (model, txd, col, ipl, ...): flag 0x10 = priority; a not-loaded one goes on the
// requested list with its txd / anim block, a loaded one moves to the front of the loaded list
// 0x408b00
void RequestModel(int id, int flags) {
    CStreamingInfo& s = gStreamingInfo[id];
    if (s.loadState == 2) {
        if ((flags & 0x10) && !(s.flags & 0x10)) {
            gNumPriorityRequests++;
            s.flags |= 0x10;
        }
    } else if (s.loadState)
        flags &= ~0x10;
    s.flags |= (unsigned char)flags;
    switch (s.loadState) {
        case 1:
            if (s.next != -1) {
                gStreamingInfoBase[s.next].prev = s.prev;
                gStreamingInfoBase[s.prev].next = s.next;
                s.next = -1;
                s.prev = -1;
                if ((id >= 20000 || (gModelInfos[id]->GetModelType() != 7 &&
                                     gModelInfos[id]->GetModelType() != 6)) &&
                    !(s.flags & 6)) {
                    s.AddToList(gLoadedList);
                    return;
                }
            }
            return;
        case 2:
        case 3:
        case 4:
            return;
        case 0:
            if (id < 20000) {
                CBaseModelInfo* m = gModelInfos[id];
                RequestTxd_4072a0(m->m_nTxdIndex, flags);
                int anim = m->GetAnimFileIndex();
                if (anim != -1)
                    RequestAnim(anim, 8);
            } else if (id < 25000) {
                int parent = GetTxdParent_4086d0(id - 20000);
                if (parent != -1)
                    RequestTxd_4072a0(parent, flags);
            }
            s.AddToList(gRequestedListHead);
            gNumRequests++;
            if (flags & 0x10)
                gNumPriorityRequests++;
            break;
    }
    s.flags = 0;
    s.flags |= (unsigned char)flags;
    s.loadState = 2;
}

int gNumPedModels; // 0x95c79c
extern int gPedModelSlots[8];           // 0x95c7e8
void RemoveCarModel_4083f0(int id);     // 0x4083f0
void RemoveTxd(int slot);               // 0x7664d0
void RemoveCol_41b4c0(int slot);        // 0x41b4c0
void RemoveIpl_404c00(int slot);        // 0x404c00
void RemoveAnimBlock_4de0d0(int block); // 0x4de0d0
extern CStreamedScripts gStreamedScripts; // 0xabf4d0
void Func_761230();                                           // 0x761230
// unloads a model id (whatever it is), takes it off the lists and channels
// name: Android CStreaming::RemoveModel (RemoveModel is taken by a comment)
// 0x408cd0 target: ?StreamingRemoveModel@@YAXH@Z
__declspec(noinline) void StreamingRemoveModel(int id) {
    if (!gStreamingInfo[id].loadState)
        return;
    if (gStreamingInfo[id].loadState == 1) {
        if (id < 20000) {
            CBaseModelInfo* m = gModelInfos[id];
            m->DeleteRwObject();
            if (m->GetModelType() == 7)
                for (int i = 0; i < 8; i++)
                    if (gPedModelSlots[i] == id) {
                        gNumPedModels--;
                        gPedModelSlots[i] = -1;
                    }
            if (m->GetModelType() == 6)
                RemoveCarModel_4083f0(id);
        } else if (id < 25000)
            RemoveTxd(id - 20000);
        else if (id < 25255)
            RemoveCol_41b4c0(id - 25000);
        else if (id < 25511)
            RemoveIpl_404c00(id - 25255);
        else if (id < 25575)
            gPaths.UnLoadNodes(id - 25511);
        else if (id < 25755)
            RemoveAnimBlock_4de0d0(id - 25575);
        else if (id > 26229)
            gStreamedScripts.Remove(id - 26230);
        gMemoryUsed -= gStreamingInfo[id].cdSize * 0x800;
    }
    if (gStreamingInfo[id].next == -1) {
        if (gStreamingInfo[id].loadState == 3)
            for (int i = 0; i < 16; i++)
                for (int ch = 0; ch < 2; ch++)
                    if (gChannels[ch].modelIds[i] == id)
                        gChannels[ch].modelIds[i] = -1;
    } else {
        if (gStreamingInfo[id].loadState == 2) {
            gNumRequests--;
            if (gStreamingInfo[id].flags & 0x10) {
                gStreamingInfo[id].flags &= 0xef;
                gNumPriorityRequests--;
            }
        }
        gStreamingInfoBase[gStreamingInfo[id].next].prev = gStreamingInfo[id].prev;
        gStreamingInfoBase[gStreamingInfo[id].prev].next = gStreamingInfo[id].next;
        gStreamingInfo[id].next = -1;
        gStreamingInfo[id].prev = -1;
    }
    if (gStreamingInfo[id].loadState == 4) {
        if (id < 20000)
            Func_761230();
        else if (id < 25000)
            RemoveTxd(id - 20000);
        else if (id < 25255)
            RemoveCol_41b4c0(id - 25000);
        else if (id < 25511)
            RemoveIpl_404c00(id - 25255);
        else if (id > 25574 && id < 25755)
            RemoveAnimBlock_4de0d0(id - 25575);
        else if (id > 26229)
            gStreamedScripts.Remove(id - 26230);
    }
    gStreamingInfo[id].loadState = 0;
}

char gCutsceneProcessing; // 0xbd6f3e name: Android CCutsceneMgr::ms_cutsceneProcessing (Initialise's store order)
// 0x40d380
void RemoveTxdAndModels_40d380(int slot) { StreamingRemoveModel(slot + 20000); }

// 0x40d3a0
void Func_40d3a0(int block) { StreamingRemoveModel(block + 25575); }

// 0x40d3c0
void ClearStreamedScriptFlag_40d3c0(int script) { StreamingRemoveModel(script + 26230); }

// 0x95c93c = gStreamingInfo[7].loadState: used through the array (one name, no alias assumption)
bool FinishLoadClumpFile(void* stream, int id);                                  // 0x547500
bool AddToLoadedVehiclesList_408300(int id);                                            // 0x408300
void RemoveTxdRef(int slot);                                                            // 0x7660d0
void AddTxdRef(int slot);                                                               // 0x766060
void SetCurrentTxd(int slot);                                                           // 0x766020
char gMemoryRwStream[36]; // 0x95c4a4 the memory RwStream
// 0x409010
void RequestVehicleUpgrade(int id, int flags) {
    RequestModel(id, flags);
    int linked = gUpgradeLinks.FindOtherUpgrade(id);
    if (linked != -1)
        RequestModel(linked, flags);
}

// the second half of a model too big for one channel buffer (load state 4)
// 0x409050
bool FinishLoadingLargeFile_409050(char* buf, int id) {
    if (gStreamingInfo[id].loadState != 4) {
        if (id < 20000)
            gModelInfos[id]->RemoveRef();
        return false;
    }
    RwMemory mem;
    mem.start = buf;
    mem.length = gStreamingInfo[id].cdSize << 0xb;
    SetLastError(0);
    void* st = _rwStreamInitialize((RwStream *)gMemoryRwStream, 0, (RwStreamType)3, (RwStreamAccessType)1, &mem);
    bool ok;
    if (id < 20000) {
        CBaseModelInfo* m = gModelInfos[id];
        short txd = m->m_nTxdIndex;
        SetCurrentTxd(txd);
        ok = false;
        if (FinishLoadClumpFile(st, id))
            ok = AddToLoadedVehiclesList_408300(id);
        m->RemoveRef();
        RemoveTxdRef(txd);
        if (m->GetAnimFileIndex() != -1)
            CAnimManager::RemoveAnimBlockRefWithoutDelete(m->GetAnimFileIndex());
    } else if (id < 25000) {
        AddTxdRef(id - 20000);
        ok = FinishLoadTxd_766480(id - 20000, (char*)st);
        RemoveTxdRef(id - 20000);
    } else
        ok = (char)(id >> 24) != 0; // sic: the byte the original leaves in the flag
    RwStreamClose((RwStream *)st, &mem);
    gMemoryUsed += gStreamingInfo[id].cdSize * 0x800;
    gStreamingInfo[id].loadState = 1;
    if (!ok) {
        StreamingRemoveModel(id);
        RequestModel(id, gStreamingInfo[id].flags);
        return false;
    }
    return true;
}

// the next requested model to read: the first one at or after pos on the disc (else the lowest),
// once its txd / anim block / txd parent are loaded (those get requested instead); with
// onlyPriority only priority requests count (all of them when none is left)
// 0x4091c0
int GetNextFileOnCd_4091c0(unsigned pos, bool onlyPriority) {
    unsigned best = 0xffffffff, lowest = 0xffffffff;
    int bestId = -1, lowestId = -1;
    CStreamingInfo* s = NextInList_407(gRequestedListHead);
    if (s != gRequestedListTail) {
        do {
            int id = (int)(s - gStreamingInfoBase);
            CStreamingInfo* nx = NextInList_407(s);
            if (!onlyPriority || !gNumPriorityRequests || (s->flags & 0x10)) {
                if (id < 20000) {
                    int txd = gModelInfos[id]->m_nTxdIndex;
                    unsigned char st = gStreamingInfo[txd + 20000].loadState;
                    if (st != 1 && st != 3) {
                        RequestModel(txd + 20000, gStreamingInfo[id].flags);
                        s = nx;
                        continue;
                    }
                    int anim = gModelInfos[id]->GetAnimFileIndex();
                    if (anim != -1) {
                        st = gStreamingInfo[anim + 25575].loadState;
                        if (st != 1 && st != 3) {
                            RequestModel(anim + 25575, 8);
                            s = nx;
                            continue;
                        }
                    }
                } else if (id < 25000) {
                    int parent = GetTxdParent_4086d0(id - 20000);
                    if (parent != -1) {
                        parent += 20000;
                        unsigned char st = gStreamingInfo[parent].loadState;
                        if (st != 1 && st != 3) {
                            RequestModel(parent, 8);
                            s = nx;
                            continue;
                        }
                    }
                } else if ((unsigned)(id - 25575) < 0xb4 && (gCutsceneProcessing || gStreamingInfo[7].loadState != 1)) {
                    s = nx;
                    continue;
                }
                CStreamingInfo& si = gStreamingInfo[id];
                unsigned p = gImgs[si.img].handle + si.cdOffset;
                if (p < lowest) {
                    lowestId = id;
                    lowest = p;
                }
                if (p < best && pos <= p) {
                    bestId = id;
                    best = p;
                }
            }
            s = nx;
        } while (s != gRequestedListTail);
        if (bestId != -1)
            return bestId;
    }
    if (lowestId == -1 && gNumPriorityRequests) {
        gNumPriorityRequests = 0;
        return GetNextFileOnCd_4091c0(pos, false);
    }
    return lowestId;
}

template <class Node>
static void DeleteRwObjects_409(Node* n) {
    while (n) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (!(e->m_flags & 0x2400))
            e->DeleteRwObject();
    }
}
// every streamed entity of the world drops its rw object (not flagged 0x2400: kept / big buildings)
// name: Android CStreaming::DeleteAllRwObjects
// 0x409450
void DeleteAllRwObjects() {
    for (int y = 0; y < 120; y++)
        for (int x = 0; x < 120; x++) {
            int cy = y > 0 ? y : 0;
            if (cy >= 0x77)
                cy = 0x77;
            int cx = x > 0 ? x : 0;
            if (cx >= 0x77)
                cx = 0x77;
            DeleteRwObjects_409(gSectors[cy + cx * 120].buildings.head);
            DeleteRwObjects_409(gRepeatSectors[(x & 0xf) * 0x10 + (y & 0xf)].lists[2].first);
            DeleteRwObjects_409(gSectors[cy + cx * 120].dummies.first);
        }
}
bool IsEntityInRange(CEntity* e, float* pos, float range); // 0x56b070
// requests the models of dummies flagged 0x100 that are in range of pos
// 0x4097e0
void RequestDummyModelsNear_4097e0(float* pos) {
    ObjectPool<CBuilding>* p = gBuildingPool;
    float range = gCamera.m_pRwCamera->farPlane;
    for (int i = p->size; i;) {
        i--;
        if (p->flags[i].free)
            continue;
        CBuilding* d = &p->objects[i];
        if (d && (d->m_flags & 0x100) && IsEntityInRange(d, pos, range))
            RequestModel(d->m_modelIndex, 0);
    }
}

CLinkList<CEntity*> gRwObjectList; // 0x9dd0b8 entities with a RW object
// name: Android CStreaming::RemoveBigBuildings
// 0x409750
void RemoveBigBuildings() {
    ObjectPool<CBuilding>* pool = gBuildingPool;
    for (int i = pool->size; i;) {
        --i;
        CEntity* entity = pool->flags[i].free ? 0 : &pool->objects[i];
        if (entity && (entity->m_flags & 0x100)) {
            CBaseModelInfo* model = gModelInfos[entity->m_modelIndex];
            if (!(entity->m_flags & 0x2000)) {
                entity->DeleteRwObject();
                if (!model->m_nRefCount)
                    StreamingRemoveModel(entity->m_modelIndex);
            }
        }
    }
}

// deletes the RW objects of buildings, objects (type +0x13c == 1) and dummies outside the area (and not 13)
// 0x409870
void DeleteRwObjectsNotInArea(int area) {
    ObjectPool<CBuilding>* p = gBuildingPool;
    for (int i = p->size; i;) {
        i--;
        CBuilding* e;
        if (!p->flags[i].free && (e = &p->objects[i]) && (intptr_t)e->m_rwObject) {
            unsigned char a = (char)e->m_areaCode;
            if (a != area && a != 13 && !(e->m_flags & 0x2100))
                ((CEntity*)e)->DeleteRwObject();
        }
    }
    ObjectPool<CCutsceneObject>* op = gObjectPool;
    for (int i = op->size; i;) {
        i--;
        CCutsceneObject* e;
        if (!op->flags[i].free && (e = &op->objects[i]) && (intptr_t)e->m_rwObject) {
            unsigned char a = (char)e->m_areaCode;
            if (a != area && a != 13 && !(e->m_flags & 0x2000) && (char)e->m_objectType == 1)
                ((CEntity*)e)->DeleteRwObject();
        }
    }
    ObjectPool<CDummy>* dp = gDummyPool;
    for (int i = dp->size; i;) {
        i--;
        CDummy* e;
        if (!dp->flags[i].free && (e = &dp->objects[i]) && (intptr_t)e->m_rwObject) {
            unsigned char a = (char)e->m_areaCode;
            if (a != area && a != 13 && !(e->m_flags & 0x2000))
                ((CEntity*)e)->DeleteRwObject();
        }
    }
}

// links an entity with a RW object into the list (entity types 2 and 3 are not kept); when the
// list is full, the RW object of the oldest entity without flags 0x2400 is deleted first
// 0x409a30
CLinkNode<CEntity*>* GetLodIndex(CEntity* e) {
    char t = e->m_typeStatus & 7;
    if (t == 3 || t == 2)
        return 0;
    CLinkNode<CEntity*>* n = gRwObjectList.freeHead.next;
    if (n != &gRwObjectList.freeTail) {
        n->data = e;
        n->Remove();
        gRwObjectList.usedHead.InsertAfter(n);
        return n;
    }
    CLinkNode<CEntity*>* l = gRwObjectList.usedTail.prev;
    for (; l != &gRwObjectList.usedHead; l = l->prev) {
        CEntity* o = l->data;
        if (!(o->m_flags & 0x2400)) {
            o->DeleteRwObject();
            return gRwObjectList.Insert(e);
        }
    }
    return gRwObjectList.Insert(e);
}

CLinkNode<CEntity*>* gRwObjectListCursor_95c498; // 0x95c498
// 0x409af0
void ResetRwObjectListCursor() { gRwObjectListCursor_95c498 = &gRwObjectList.usedHead; }

// the node moves in front of the cursor and becomes the cursor
// 0x409b00
void SetTxdCurrent(CLinkNode<CEntity*>* n) {
    CLinkNode<CEntity*>* c;
    if (n && n != (c = gRwObjectListCursor_95c498)) {
        n->Remove();
        c->InsertAfter(n);
        gRwObjectListCursor_95c498 = n;
    }
}

// the node goes back to the free list (the cursor steps past it first)
// 0x409b50
void RemoveTxdRef_409b50(CLinkNode<CEntity*>* n) {
    if (n) {
        if (n == gRwObjectListCursor_95c498)
            gRwObjectListCursor_95c498 = gRwObjectListCursor_95c498->prev;
        n->Remove();
        gRwObjectList.freeHead.InsertAfter(n);
    }
}

extern unsigned short gScanCode; // 0xc100c0
// 0x409db0
bool RemoveUnusedSectorModels_409db0(CPtrList* list, int limit) {
    CPtrNode* node = list->head;
    if (node) {
        unsigned short code = gScanCode;
        do {
            CEntity* entity = (CEntity*)node->item;
            node = node->next;
            unsigned short& scanned = entity->m_ScanCode;
            if (scanned != code) {
                if (entity->m_flags & 0x2400) {
                    scanned = code;
                } else if ((scanned = code, entity->m_rwObject)) {
                    int model = entity->m_modelIndex;
                    if (gStreamingInfo[model].next != -1 && ((intptr_t)((CPed*)FindPlayerPed(-1))->m_pContactEntity) != (intptr_t)entity) {
                        entity->DeleteRwObject();
                        if (!gModelInfos[model]->m_nRefCount) {
                            StreamingRemoveModel(model);
                            if (gMemoryUsed < limit)
                                return true;
                        }
                    }
                }
                code = gScanCode;
            }
        } while (node);
    }
    return false;
}

// 0x409e50
bool RemoveNonvisibleSectorModels_409e50(CPtrList* list, int limit) {
    CPtrNode* node = list->head;
    if (node) {
        unsigned short code = gScanCode;
        do {
            CEntity* entity = (CEntity*)node->item;
            node = node->next;
            unsigned short& scanned = entity->m_ScanCode;
            if (scanned != code) {
                if (entity->m_flags & 0x2400) {
                    scanned = code;
                } else if ((scanned = code, entity->m_rwObject) &&
                           (!entity->IsVisibleOnScreen() || (entity->m_flags & 0x20000))) {
                    int model = entity->m_modelIndex;
                    if (gStreamingInfo[model].next != -1) {
                        entity->DeleteRwObject();
                        if (!gModelInfos[model]->m_nRefCount) {
                            StreamingRemoveModel(model);
                            if (gMemoryUsed < limit)
                                return true;
                        }
                    }
                }
                code = gScanCode;
            }
        } while (node);
    }
    return false;
}

// is the txd still needed by a requested (or channel-loading) model or txd?
// 0x409ef0
bool IsTxdUsedByRequests_409ef0(int txd) {
    for (CStreamingInfo* s = NextInList_407(gRequestedListHead); s != gRequestedListTail;
         s = NextInList_407(s)) {
        int id = (int)(s - gStreamingInfoBase);
        if (id < 20000) {
            if (gModelInfos[id]->m_nTxdIndex == txd)
                return true;
        } else if (id < 25000) {
            if (GetTxdParent_4086d0(id - 20000) == txd)
                return true;
        }
    }
    for (int i = 0; i < 16; i++) {
        unsigned rel = (unsigned)(i - 20000); // sic: the original compares the loop index, not the id
        for (int ch = 0; ch < 2; ch++) {
            int id = gChannels[ch].modelIds[i];
            if (id == -1)
                continue;
            int t;
            if (id < 20000)
                t = gModelInfos[id]->m_nTxdIndex;
            else if (rel > 4999)
                continue;
            else
                t = GetTxdParent_4086d0(id - 20000);
            if (t == txd)
                return true;
        }
    }
    return false;
}

bool LoadAtomicFromStream_547280(void* stream, int id);                // 0x547280
bool LoadClumpFromStream_547360(void* stream, int id);                 // 0x547360
void* GetTxdOfSlot_4086a0(int slot);                                   // 0x4086a0
bool LoadTxd_766410(int slot, void* stream);                           // 0x766410 (TxdStore.cpp)
bool LoadCol_41b460(int slot, char* buf, int size);                    // 0x41b460
bool LoadIpl_406140(int slot, char* buf, int size);                    // 0x406140
void CreateAnimAssocGroups();                                          // 0x4dde40
void LoadCarRecording_45ef00(void* stream, int id, int size);          // 0x45ef00
extern CStreamedScripts gStreamedScripts;                          // 0xabf4d0
// the model may be removed again: off the "keep" flag (2); already loaded ones go back on the
// loaded list, others are removed unless still wanted (8)
// CStreamingInfo::ClearFlag inline (Android name; out of line at 0x407240): the pointer form makes the compiler
// finish the index * 20 first and keep the flags in dl (0x40a060)
static inline void ClearModelFlag(CStreamingInfo* s, unsigned char f) { s->flags &= ~f; }
// name: Android CStreaming::SetModelIsDeletable
// 0x40a060
void SetModelIsDeletable(int id) {
    ClearModelFlag(&gStreamingInfo[id], 2);
    if (!(gStreamingInfo[id].flags & 4)) {
        if (gStreamingInfo[id].loadState == 1) {
            if (gStreamingInfo[id].next == -1)
                gStreamingInfo[id].AddToList(gLoadedList);
        } else if (!(gStreamingInfo[id].flags & 8))
            StreamingRemoveModel(id);
    }
}

// the same for the model's txd
// 0x40a0c0
void SetModelTxdIsDeletable(int id) {
    int t = gModelInfos[id]->m_nTxdIndex + 20000;
    ClearModelFlag(&gStreamingInfo[t], 2);
    if (!(gStreamingInfo[t].flags & 4)) {
        if (gStreamingInfo[t].loadState == 1) {
            if (gStreamingInfo[t].next == -1)
                gStreamingInfo[t].AddToList(gLoadedList);
        } else if (!(gStreamingInfo[t].flags & 8))
            StreamingRemoveModel(t);
    }
}

unsigned HashKeyUpper(const char* s);          // 0x54d090
void RemoveThisPed(CPed* ped);                 // 0x48b780
void WorldRemove(class CEntity* e);                     // 0x57c480
void RemoveReferencesToDeletedObject(CEntity* e); // 0x57e7e0
void AddTxdRef(int slot);                  // 0x766060
void RemoveTxdRef(int slot);                   // 0x7660d0
int FindTxdSlot(const char* name);             // 0x765ea0
// the model and then its txd lose flag 4; unless kept (2), loaded ones go back on the loaded list,
// others are removed unless still wanted (8)
// 0x40a130
void ClearModelFlag4(int id) {
    for (;;) {
        ClearModelFlag(&gStreamingInfo[id], 4);
        if (!(gStreamingInfo[id].flags & 2)) {
            if (gStreamingInfo[id].loadState == 1) {
                if (gStreamingInfo[id].next == -1)
                    gStreamingInfo[id].AddToList(gLoadedList);
            } else if (!(gStreamingInfo[id].flags & 8))
                StreamingRemoveModel(id);
        }
        if (id >= 20000)
            break;
        id = gModelInfos[id]->m_nTxdIndex + 20000;
    }
    return;
}

// a special model (player / cutscene peds, objects) streamed from its own cd image entry under the
// given name: users of the old model removed, the txd of that name (or "generic") used
// 0x40a1a0
void RequestSpecialModel(int id, const char* name, int flags) {
    CBaseModelInfo* mi = gModelInfos[id];
    unsigned key = mi->m_nKey;
    if (HashKeyUpper(name) == key && gStreamingInfo[id].cdSize) {
        RequestModel(id, flags);
        gStreamingInfo[id].flags |= 0x80;
        return;
    }
    if (mi->m_nRefCount > 0) {
        for (int i = gPedPool->size; i;) {
            i--;
            if (mi->m_nRefCount < 1)
                break;
            CPed* p = ((CPed*)(&gPedPool->objects[i]));
            if (!gPedPool->flags[i].free && p && p->m_modelIndex == id && !p->IsPlayer() && p->CanBeDeleted())
                RemoveThisPed(p);
        }
        for (int i = gObjectPool->size; i;) {
            i--;
            if (mi->m_nRefCount < 1)
                break;
            CObject* o = &gObjectPool->objects[i];
            if (!gObjectPool->flags[i].free && o && o->m_modelIndex == id && o->CanBeDeleted()) {
                WorldRemove((CEntity*)o);
                RemoveReferencesToDeletedObject(o);
                delete o;
            }
        }
    }
    unsigned oldKey = mi->m_nKey;
    mi->m_nKey = HashKeyUpper(name);
    CBaseModelInfo* other = 0;
    for (int i = 0; i < 20000; i++) {
        CBaseModelInfo* m = gModelInfos[i];
        if (m && m->m_nKey == oldKey)
            other = m;
    }
    int txd;
    if (other && (txd = other->m_nTxdIndex) != -1 && (!gTxdPool->flags[txd].free ? gTxdPool->objects[txd].txd : 0)) {
        AddTxdRef(txd);
        StreamingRemoveModel(id);
        RemoveTxdRef(txd);
    } else
        StreamingRemoveModel(id);
    unsigned offset, size;
    gExtraObjectsDir->FindItem(name, &offset, &size);
    mi->ClearTexDictionary();
    mi->SetTexDictionary(FindTxdSlot(name) == -1 ? "generic" : name);
    gStreamingInfo[id].cdOffset = offset & 0xffffff;
    gStreamingInfo[id].cdSize = size;
    gStreamingInfo[id].img = (char)(offset >> 24);
    gStreamingInfo[id].nextOnCd = 0xffff;
    RequestModel(id, flags);
    gStreamingInfo[id].flags |= 0x80;
}

// requests a model from a given image position (offset | img << 24) and size; one at another position
// is removed and repositioned first
// 0x40a520
void RequestFile(int id, unsigned pos, int size, int img, int flags) {
    unsigned full = pos | (img << 24);
    if (gStreamingInfo[id].cdSize && gImgs[gStreamingInfo[id].img].handle + gStreamingInfo[id].cdOffset == full && gStreamingInfo[id].cdSize == size) {
        RequestModel(id, flags);
        return;
    }
    StreamingRemoveModel(id);
    gStreamingInfo[id].cdOffset = full & 0xffffff;
    gStreamingInfo[id].cdSize = size;
    gStreamingInfo[id].img = img;
    RequestModel(id, flags);
}

// 0x40a5b0
void Func_40a5b0() {
    RequestModel(0x15a, 2);
    RequestModel(0x14e, 2);
    RequestModel(0x159, 2);
}

extern int gCopCars[5];         // 0x914080
extern int gCopPeds[5];         // 0x914094
extern char gGenerateCopsOnBikes;           // 0x9dd09a
extern char gDisableCopsOnBikes;           // 0x9dd09b
// keeps the cop ped and car of the level loaded (with wanted level <= 2 the level switches to the
// country-cop set 4 now and then), the other levels' ones may go
// SetModelIsDeletable as the original inlines it in StreamCopModels (streaming index id)
static __forceinline void IsDeletableInline_40a5e0(int id) {
    CStreamingInfo& s = gStreamingInfo[id];
    s.flags &= 0xfd;
    if (!(s.flags & 4)) {
        if (s.loadState == 1) {
            if (s.next == -1)
                s.AddToList(gLoadedList);
        } else if (!(s.flags & 8))
            StreamingRemoveModel(id);
    }
}

// 0x40a5e0
void StreamCopModels_40a5e0(int level) {
    unsigned now;
    if (gCurrArea)
        return;
    if (!FindPlayerWanted(-1) || FindPlayerWanted(-1)->m_WantedLevel >= 3 || !level || gDisableCopsOnBikes)
        gGenerateCopsOnBikes = 0;
    else {
        now = gTimeMs;
        if (gTimeBeforeChangeVehicles < now) {
            gGenerateCopsOnBikes = !gGenerateCopsOnBikes;
            gTimeBeforeChangeVehicles = RandomRange(30000, 50000) + now;
        }
        if (gGenerateCopsOnBikes)
            level = 4;
    }
    if (gStreamingInfo[gCopPeds[level]].loadState == 1 &&
        gStreamingInfo[gCopCars[level]].loadState == 1) {
        for (int i = 0; i < 4; i++) {
            if (i != level) {
                if (level != 4) {
                    SetModelIsDeletable(gCopPeds[i]);
                    SetModelTxdIsDeletable(gCopPeds[i]);
                }
                SetModelIsDeletable(gCopCars[i]);
                IsDeletableInline_40a5e0(gModelInfos[gCopCars[i]]->m_nTxdIndex + 20000);
            }
        }
    }
    RequestModel(gCopPeds[level], 2);
    RequestModel(gCopCars[level], 2);
}

bool GetIsTimeInRange(unsigned char on, unsigned char off); // 0x53aff0
class CTimeInfo;
// an entity of a sector list wanted now (not yet loaded, streamed, this area, visible at this hour)
static __forceinline CBaseModelInfo* WantedModel_40d(CEntity* e) {
    if (e->m_ScanCode == gScanCode)
        return 0;
    e->m_ScanCode = gScanCode;
    unsigned f = e->m_flags;
    if (gStreamingInfo[e->m_modelIndex].loadState == 1 || (f & 0x400) || (e->m_areaCode != gCurrArea && e->m_areaCode != 0xd) || (f & 0x80000) || !((char)f < 0))
        return 0;
    CBaseModelInfo* mi = gModelInfos[e->m_modelIndex];
    CTimeInfo* t = mi->GetTimeInfo();
    if (t && !GetIsTimeInRange(t->on, t->off))
        return 0;
    return mi;
}
static void RequestEntityModel_40d(CEntity* e, CBaseModelInfo* mi, int flags) {
    if (mi->m_pRwObject && !(intptr_t)e->m_rwObject)
        e->CreateRwObject();
    RequestModel(e->m_modelIndex, flags);
}
bool IsPlayerVehicleFast();                         // 0x408210
void Func_40c4a0();                                      // 0x40c4a0
void StreamGangs(CVector* unused);                            // 0x40b630
void ResortCarLists();                            // 0x40bc10
extern CIdList gAppropriateCars;                    // 0xc9bd50
int gLastZoneType_9dd0f4; // 0x9dd0f4
extern CIdList gSpecialCars;                        // 0xc9bcf0
char gBoatsNeeded; // 0x9dd098 name: Android CStreaming::m_bBoatsNeeded
int gLastAltModel_9dd0f0; // 0x9dd0f0
int ChooseCarModelFromGroup(int group);             // 0x422ae0
int ChooseCarGroup();                                    // 0x62ddf0
void AddToAppropriateCars(int id);                       // 0x62f1e0
void AddGangNearPosition(unsigned* mask);                // 0x446c00
extern CIdList gAppropriateCars;   // 0xc9bd50
extern CIdList gInappropriateCars; // 0xc9bd20
int gPedTypeGroups[30] = {42, 42, 42, 43, 43, 43, 44, 44, 44, 45, 45, 45, 46, 46, 46, 47, 47, 47, 48, 48, 48, 49, 49, 49, 50, 50, 50, 51, 51, 51}; // 0x945d98 3 per entry
extern short gGroupCounts[60]; // 0xc9c018
extern unsigned short gCarGroupModels[34][23]; // 0xc9c090 23 car models per popcycle group (2000: none); 18..27 the gangs' cars
short gGangPedsLoaded; // 0x95c798 gang bit mask
short gGangCarsLoaded_95c794; // 0x95c794 gang bit mask
int g_9dd0b0_40b; // 0x9dd0b0
extern int gPedModelSlots[8];                   // 0x95c7e8
extern int gNumPedModels;                       // 0x95c79c
int gCurrentZoneType; // 0x95c808 name: Android CStreaming::ms_currentZoneType
int gPedSwapTimer_9dd0a8; // 0x9dd0a8
int gGangSwapTimer_9dd0ac; // 0x9dd0ac
int ChoosePedModel();                           // 0x62d9c0
// population peds: a zone type change replaces the 8 slots (at least 4 new models); else every 300 calls
// one unused slot gets a new model. Every 551 calls each loaded gang cycles to its next two ped models.
// 0x40b0e0
void StreamZonePeds(CVector*) { // the caller passes the player position (0x40f9f9)
    CZoneInfo* zone = gCurrentZoneInfo;
    if (!zone || AnySpecialCarFlag_4075e0())
        return;
    if ((zone->m_popFlags & 0x1f) != gCurrentZoneType) {
        int n = gNumPedModels;
        for (int* p = gPedModelSlots; p < gPedModelSlots + 8; p++)
            if (*p >= 0) {
                SetModelIsDeletable(*p);
                SetModelTxdIsDeletable(*p);
                *p = -1;
            }
        gCurrentZoneType = gCurrentZoneInfo->m_popFlags & 0x1f;
        gNumPedModels = 0;
        if (n < 4)
            n = 4;
        for (int i = 0; i < n; i++) {
            int m = ChoosePedModel();
            if (m >= 0) {
                RequestModel(m, 10);
                gStreamingInfo[m].flags &= 0xfd;
                gNumPedModels++;
                gPedModelSlots[i] = m;
            } else
                gPedModelSlots[i] = -1;
        }
        gPedSwapTimer_9dd0a8 = 300 - 1;
    } else if (gPedSwapTimer_9dd0a8 >= 0)
        gPedSwapTimer_9dd0a8--;
    else {
        int k, old;
        for (k = 0; k < 8; k++) {
            old = gPedModelSlots[k];
            if (old == -1 || gModelInfos[old]->m_nRefCount == 0)
                break;
        }
        if (k != 8) {
            int m = ChoosePedModel();
            if (m != old && m >= 0) {
                RequestModel(m, 10);
                gStreamingInfo[m].flags &= 0xfd;
                if (gNumPedModels == 8) {
                    SetModelIsDeletable(old);
                    SetModelTxdIsDeletable(old);
                    gPedModelSlots[k] = -1;
                } else
                    gNumPedModels++;
                int i = 0;
                while (gPedModelSlots[i] >= 0)
                    i++;
                gPedModelSlots[i] = m;
                gPedSwapTimer_9dd0a8 = 300;
            }
        }
    }
    if (gGangSwapTimer_9dd0ac >= 0) {
        gGangSwapTimer_9dd0ac--;
        return;
    }
    int o = g_9dd0b0_40b;
    int n = (o + 1) % 21;
    gGangSwapTimer_9dd0ac = 550;
    g_9dd0b0_40b = n;
    unsigned bit = 1;
    for (int i = 0; i < 10; i++, bit = (bit << 1) | (bit >> 31)) {
        if (!(bit & gGangPedsLoaded))
            continue;
        int g = gPedTypeGroups[i * 3];
        int c = gGroupCounts[g];
        int oa = o % c, ob = (o + 1) % c, na = n % c, nb = (n + 1) % c;
        for (int k = 0; k < c; k++) {
            if (k == oa || k == ob) {
                if (k == na || k == nb)
                    continue;
                SetModelIsDeletable(gPedGroupModels[g][k]);
                SetModelTxdIsDeletable(gPedGroupModels[g][k]);
            } else if (k == na || k == nb)
                RequestModel(gPedGroupModels[g][k], 2);
        }
    }
}

// gangs of the current zone (density bytes 0..9): two ped models and one car model requested for new
// ones, the models of gangs that left made deletable (cars only when no other loaded gang uses them)
// 0x40b630
void StreamGangs(CVector*) { // the caller passes an argument (0x40c62c)
    CZoneInfo* zone = gCurrentZoneInfo;
    if (!zone)
        return;
    unsigned mask = 0;
    if (zone->GangStrength[0]) mask = 1;
    if (zone->GangStrength[1]) mask |= 2;
    if (zone->GangStrength[2]) mask |= 4;
    if (zone->GangStrength[3]) mask |= 8;
    if (zone->GangStrength[4]) mask |= 0x10;
    if (zone->GangStrength[5]) mask |= 0x20;
    if (zone->GangStrength[6]) mask |= 0x40;
    if (zone->GangStrength[7]) mask |= 0x80;
    if (zone->GangStrength[8]) mask |= 0x100;
    if (zone->GangStrength[9]) mask |= 0x200;
    if (gCheatActive[43])
        mask |= 0xff;
    AddGangNearPosition(&mask);
    unsigned m = mask;
    if (m == gGangPedsLoaded && m == gGangCarsLoaded_95c794)
        return;
    unsigned bit = 1;
    for (int i = 0; i < 10; i++, bit = (bit << 1) | (bit >> 31)) {
        int g = gPedTypeGroups[i * 3];
        if ((bit & mask) && !(bit & gGangPedsLoaded)) {
            RequestModel(gPedGroupModels[g][g_9dd0b0_40b % gGroupCounts[g]], 8);
            RequestModel(gPedGroupModels[g][(g_9dd0b0_40b + 1) % gGroupCounts[g]], 8);
            gGangPedsLoaded |= bit;
        } else if (!(bit & mask) && (bit & gGangPedsLoaded)) {
            for (int k = 0; k < gGroupCounts[g]; k++) {
                SetModelIsDeletable(gPedGroupModels[g][k]);
                SetModelTxdIsDeletable(gPedGroupModels[g][k]);
            }
            gGangPedsLoaded &= ~bit;
        }
        if (gGangCars[i].CountMembers() >= 1)
            continue;
        if ((bit & m) && !(bit & gGangCarsLoaded_95c794)) {
            int car = gCarGroupModels[18 + i][rand() % (gPedGroupCounts + 18)[i]];
            if (gStreamingInfo[car].loadState != 1)
                RequestModel(car, 8);
        } else if (!(bit & m) && (bit & gGangCarsLoaded_95c794)) {
            CIdList cars = gGangCars[i];
            for (int k = 0; k < cars.CountMembers(); k++) {
                int car = cars.Get(k);
                bool used = false;
                for (int j = 0; j < gAppropriateCars.CountMembers(); j++)
                    if (car == gAppropriateCars.Get(j))
                        used = true;
                unsigned b2 = 1;
                for (int j = 0; j < 10; j++, b2 = (b2 << 1) | (b2 >> 31))
                    if (j != i && (b2 & gGangPedsLoaded))
                        for (int n = 0; n < 23; n++)
                            if (gCarGroupModels[18 + j][n] != 2000 && gCarGroupModels[18 + j][n] == car)
                                used = true;
                if (!used) {
                    SetModelIsDeletable(car);
                    SetModelTxdIsDeletable(car);
                }
            }
        }
    }
    gGangCarsLoaded_95c794 = (short)m;
}

// the zone changed: every listed car model is sorted again into the appropriate / inappropriate list
// 0x40bc10
void ResortCarLists() {
    CIdList appropriate = gAppropriateCars;
    CIdList inappropriate = gInappropriateCars;
    gAppropriateCars.Clear();
    gInappropriateCars.Clear();
    for (int i = 0; i < appropriate.CountMembers(); i++) {
        int m = appropriate.Get(i);
        if (IsCarModelNeededInCurrentZone_408080(m))
            gAppropriateCars.Add(m);
        else
            gInappropriateCars.Add(m);
    }
    for (int i = 0; i < inappropriate.CountMembers(); i++) {
        int m = inappropriate.Get(i);
        if (IsCarModelNeededInCurrentZone_408080(m))
            gAppropriateCars.Add(m);
        else
            gInappropriateCars.Add(m);
    }
}

extern int gPedModelSlots[8]; // 0x95c7e8
extern int gNumPedModels;     // 0x95c79c
extern int gCurrentZoneType;          // 0x95c808
static void IsDeletableInline_40ca80(int id);
static void TxdIsDeletableInline_40a780(int model);
// the loaded population and gang ped models are made deletable, model 7 is requested
// 0x40be70
void RemoveAllPedModels() {
    for (int* p = gPedModelSlots; p < gPedModelSlots + 8; p++)
        if (*p >= 0) {
            IsDeletableInline_40ca80(*p);
            TxdIsDeletableInline_40a780(*p);
            *p = -1;
        }
    gNumPedModels = 0;
    RequestModel(7, 2);
    for (int* g = gPedTypeGroups; g < gPedTypeGroups + 30; g += 3)
        for (int k = 0; k < 5; k++)
            if (gPedGroupModels[*g][k] != 2000) {
                IsDeletableInline_40ca80(gPedGroupModels[*g][k]);
                TxdIsDeletableInline_40a780(gPedGroupModels[*g][k]);
            }
    gCurrentZoneType = -1;
    gGangPedsLoaded = 0;
    gGangCarsLoaded_95c794 = 0;
}

// special character model (slot + 0x122) requested
// 0x40c3c0
void RequestSpecialChar(int slot, const char* name, int flags) {
    RequestSpecialModel(slot + 290, name, flags);
}

// special character model (slot + 0x122) released
// 0x40c440
void SetSpecialCharDeletable(int slot) {
    ClearModelFlag4(slot + 290);
}

CZoneInfo* GetZoneInfo(float* pos, CZone** zone); // 0x585e90
// 0x40c460
void RequestRandomZoneCar_40c460(float* pos) {
    if (gCurrentZoneInfo) {
        GetZoneInfo(pos, 0);
        int model = ChooseCarModelFromGroup(ChooseCarGroup());
        if (model >= 0)
            RequestModel(model, 8);
    }
}

// requests one more car model the current zone may spawn (forced groups first; 0x1a4 / 0x1b6 alternate)
// 0x40c4a0
void Func_40c4a0() {
    int id = -1;
    if (!gCurrentZoneInfo)
        return;
    if (gCheatActive[41])
        id = ChooseCarModelFromGroup(4);
    else if (gCheatActive[75])
        id = ChooseCarModelFromGroup(3);
    else if (gCheatActive[46])
        id = ChooseCarModelFromGroup(0x1e);
    else if (gCheatActive[47])
        id = ChooseCarModelFromGroup(0x1f);
    else if (gCheatActive[44])
        id = ChooseCarModelFromGroup(0x20);
    else if (gCheatActive[70])
        id = ChooseCarModelFromGroup(0x21);
    else {
        if (gBoatsNeeded && (gSpecialCars.CountMembers() < 2 || (gSpecialCars.CountMembers() <= 2 && (rand() & 7) == 3))) {
            id = ChooseCarModelFromGroup(0x1d);
            if (id >= 0)
                goto found;
        }
        if (gStreamingInfo[420].loadState != 1 && gStreamingInfo[438].loadState != 1) {
            if (gLastAltModel_9dd0f0 == 0x1a4) {
                if (IsCarModelNeededInCurrentZone_408080(0x1b6)) {
                    id = 0x1b6;
                    goto store_alt;
                }
                if (IsCarModelNeededInCurrentZone_408080(0x1a4)) {
                    id = 0x1a4;
                    goto store_alt;
                }
            } else {
                if (IsCarModelNeededInCurrentZone_408080(0x1a4)) {
                    id = 0x1a4;
                    goto store_alt;
                }
                if (IsCarModelNeededInCurrentZone_408080(0x1b6)) {
                    id = 0x1b6;
                    goto store_alt;
                }
            }
            goto after_alt;
        store_alt:
            gLastAltModel_9dd0f0 = id;
        after_alt:;
        }
        if (id >= 0)
            goto found;
        id = ChooseCarModelFromGroup(ChooseCarGroup());
    }
    if (id < 0)
        return;
found:
    RequestModel(id, 8);
    AddToAppropriateCars(id);
}

// per-frame car streaming (not while the player's vehicle is fast); zone type changes trigger 0x40bc10
// 0x40c600
void StreamVehiclesAndPeds_40c600(CVector* a) {
    if (IsPlayerVehicleFast())
        return;
    if (!(CTimer::m_FrameCounter & 0x3f) && gAppropriateCars.CountMembers() < 3)
        Func_40c4a0();
    StreamGangs(a);
    if (gCurrentZoneInfo && (gCurrentZoneInfo->m_popFlags & 0x1f) != gLastZoneType_9dd0f4) {
        ResortCarLists();
        gLastZoneType_9dd0f4 = gCurrentZoneInfo->m_popFlags & 0x1f;
    }
}

// 0x95ea0c / 0x95eef8 / 0x95ea84 / 0x95ea70 = gStreamingInfo[427 / 490 / 433 / 432].loadState (one name)
extern float g_c9bce8;                    // 0xc9bce8
extern short gWeatherRegion;              // 0xd0d064
extern int g_945e10;                      // 0x945e10
int g_9dd0f8_40c6; // 0x9dd0f8
extern CIdList gLoadedVehicles;  // 0x95c80c
int gDesiredNumVehiclesLoaded = 12; // 0x914078 name: Android CStreaming::desiredNumVehiclesLoaded
bool gStreamHarvesterModelsThisFrame; // 0x95c4ce name: Android CStreaming::m_bStreamHarvesterModelsThisFrame (set by ProcessHarvester, requests the body-part models)
char g_95c4cd_40c6; // 0x95c4cd
// the four model ids at 0x93ff6c, +4, +8, +c: 16-bit words at 4-byte steps (asm: movzx word ptr; the writer
// is GetModelId_4cfa50, a 16-bit store). Same names as FileLoader.cpp.
unsigned short MI_HARVESTERBODYPART1 = 65535; // 0x93ff6c name: Android MI_HARVESTERBODYPART1; FileLoader string "kmb_deadarm"
unsigned short MI_HARVESTERBODYPART2 = 65535; // 0x93ff70 name: Android MI_HARVESTERBODYPART2; FileLoader string "kmb_deadleg"
unsigned short MI_HARVESTERBODYPART3 = 65535; // 0x93ff74 name: Android MI_HARVESTERBODYPART3; FileLoader string "kmb_deadhead"
unsigned short MI_HARVESTERBODYPART4 = 65535; // 0x93ff78 name: Android MI_HARVESTERBODYPART4; FileLoader string "kmb_deadtorso"
// models that depend on the wanted level (0x1ab/0x11d, 0x1ea/0x11e, 0x1b0/0x1b1/0x11f, 0x1f1/0x1e8), one model
// of group 0x945e10 chosen by zone flags, more cars when few are loaded, and the four models of 0x93ff6c
// 0x40c670
void StreamWantedAndZoneModels_40c670() {
    StreamCopModels_40a5e0(gZonesCurrLevel);
    if ((char)FindPlayerWanted(-1)->AreSwatRequired()) {
        RequestModel(0x1ab, 2);
        RequestModel(0x11d, 2);
    } else {
        SetModelIsDeletable(0x1ab);
        if (gStreamingInfo[427].loadState != 1)
            SetModelIsDeletable(0x11d);
    }
    if ((char)FindPlayerWanted(-1)->AreFbiRequired()) {
        RequestModel(0x1ea, 2);
        RequestModel(0x11e, 2);
    } else {
        SetModelIsDeletable(0x1ea);
        if (gStreamingInfo[490].loadState != 1)
            SetModelIsDeletable(0x11e);
    }
    if ((char)FindPlayerWanted(-1)->AreArmyRequired()) {
        RequestModel(0x1b0, 2);
        RequestModel(0x1b1, 2);
        RequestModel(0x11f, 2);
    } else {
        SetModelIsDeletable(0x1b1);
        SetModelIsDeletable(0x1b0);
        if (gStreamingInfo[433].loadState != 1 && gStreamingInfo[432].loadState != 1)
            SetModelIsDeletable(0x11f);
    }
    if (FindPlayerWanted(-1)->NumOfHelisRequired() > 0) {
        RequestModel(0x1f1, 2);
        if (FindPlayerWanted(-1)->NumOfHelisRequired() > 1 && CWanted::bUseNewsHeliInAdditionToPolice)
            RequestModel(0x1e8, 2);
        else
            SetModelIsDeletable(0x1e8);
    } else {
        SetModelIsDeletable(0x1e8);
        SetModelIsDeletable(0x1f1);
    }
    int want = -1;
    if (g_c9bce8 > 0.03f) {
        if (gWeatherRegion == 2)
            want = 3;
        else if (gCurrentZoneInfo) {
            if (gCurrentZoneInfo->PopRaces & 1)
                want = 0;
            else
                want = (gCurrentZoneInfo->PopRaces & 2) ? 1 : 2;
        }
    }
    for (int k = 0; k < gGroupCounts[g_945e10]; k++) {
        if (k == want)
            RequestModel(gPedGroupModels[g_945e10][k], 2);
        else {
            // SetModelIsDeletable and CStreamingInfo::AddToList, inlined here as in the original
            int id = gPedGroupModels[g_945e10][k];
            CStreamingInfo& s = gStreamingInfo[id];
            s.flags &= 0xfd;
            if (!(s.flags & 4)) {
                if (s.loadState == 1) {
                    if (s.next == -1) {
                        int self = &s - gStreamingInfoBase;
                        s.prev = (short)(gLoadedList - gStreamingInfoBase);
                        s.next = gLoadedList->next;
                        gLoadedList->next = (short)self;
                        gStreamingInfoBase[s.next].prev = (short)self;
                    }
                } else if (!(s.flags & 8))
                    StreamingRemoveModel(id);
            }
        }
    }
    if (g_9dd0f8_40c6 >= 0)
        g_9dd0f8_40c6--;
    else if (gLoadedVehicles.CountMembers() <= gDesiredNumVehiclesLoaded && gCurrentZoneInfo) {
        Func_40c4a0();
        g_9dd0f8_40c6 = 350;
    }
    if (gStreamHarvesterModelsThisFrame) {
        RequestModel(MI_HARVESTERBODYPART1, 2);
        RequestModel(MI_HARVESTERBODYPART2, 2);
        RequestModel(MI_HARVESTERBODYPART3, 2);
        RequestModel(MI_HARVESTERBODYPART4, 2);
        g_95c4cd_40c6 = 1;
    } else if (g_95c4cd_40c6) {
        StreamingRemoveModel(MI_HARVESTERBODYPART1);
        StreamingRemoveModel(MI_HARVESTERBODYPART2);
        StreamingRemoveModel(MI_HARVESTERBODYPART3);
        StreamingRemoveModel(MI_HARVESTERBODYPART4);
        g_95c4cd_40c6 = 0;
    }
    gStreamHarvesterModelsThisFrame = 0;
}

// models with flag bit 0 of +0x4e become deletable with a 50% chance
// 0x40ca50
void MaybeSetModelDeletable(int id) {
    if ((((CVehicleModelInfo*)gModelInfos[id])->field_4e & 1) && (rand() & 1))
        SetModelIsDeletable(id);
}

// every model on the list (walking +2 from 0x95c83c to 0x95c840) without flags 0x1e is removed
// 0x40d3e0
void RemoveUnflaggedRequests_40d3e0() {
    CStreamingInfo* s = gRequestedListTail->prev == -1 ? 0 : &gStreamingInfoBase[gRequestedListTail->prev];
    while (s != gRequestedListHead) {
        int id = (int)(s - gStreamingInfo);
        CStreamingInfo* nx = s->prev == -1 ? 0 : &gStreamingInfoBase[s->prev];
        if (!(s->flags & 0x1e))
            StreamingRemoveModel(id);
        s = nx;
    }
}

// the entities of a sector list inside the rect and within their lod distance (at most radius) of
// (x, y): their models requested
// 0x40d470
void ProcessEntitiesInSectorList_40d470(CPtrList* list, float x, float y, float minX, float minY,
                                        float maxX, float maxY, float radius, int flags) {
    float r2 = radius * radius;
    for (CPtrNode* n = list->head; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        CBaseModelInfo* mi = WantedModel_40d(e);
        if (!mi)
            continue;
        float lod = mi->m_fDrawDistance * gCamera.LODDistMultiplier;
        float d2max = lod * lod;
        if (r2 < d2max)
            d2max = r2;
        float* p = e->m_matrix ? &e->m_matrix->pos.x : &e->m_placement.x;
        if (minX < p[0] && p[0] < maxX && minY < p[1] && p[1] < maxY && (x - p[0]) * (x - p[0]) + (y - p[1]) * (y - p[1]) < d2max)
            RequestEntityModel_40d(e, mi, flags);
    }
}
// the same for every entity of the list
// 0x40d660
void ProcessAllEntitiesInSectorList_40d660(CPtrList* list, int flags) {
    for (CPtrNode* n = list->head; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        // WantedModel_40d inlined (the original's loop body)
        if (e->m_ScanCode == gScanCode)
            continue;
        e->m_ScanCode = gScanCode;
        if (gStreamingInfo[e->m_modelIndex].loadState == 1)
            continue;
        unsigned f = e->m_flags;
        if ((f & 0x400) || ((unsigned char)(char)e->m_areaCode != gCurrArea && (unsigned char)(char)e->m_areaCode != 0xd) || (f & 0x80000) || !((char)f < 0))
            continue;
        CBaseModelInfo* mi = gModelInfos[e->m_modelIndex];
        CTimeInfo* t = mi->GetTimeInfo();
        if (t && !GetIsTimeInRange(t->on, t->off))
            continue;
        RequestEntityModel_40d(e, mi, flags);
    }
}

// turns a read buffer into the model / txd / col / ipl / nodes / anim / carrec / script it holds
// 0x40d890
bool ConvertBufferToObject_40d890(char* buf, int id) {
    CStreamingInfo& s = gStreamingInfo[id];
    int size = s.cdSize << 0xb;
    RwMemory mem;
    mem.start = buf;
    mem.length = size;
    void* st = _rwStreamInitialize((RwStream *)gMemoryRwStream, 0, (RwStreamType)3, (RwStreamAccessType)1, &mem);
    CBaseModelInfo* m = 0;
    bool ok;
    if (id < 20000) {
        m = gModelInfos[id];
        int anim = m->GetAnimFileIndex();
        short txd = m->m_nTxdIndex;
        CTxdDef* d = gTxdPool->flags[txd].free ? 0 : &gTxdPool->objects[txd];
        if (!d->txd || (anim != -1 && !gAnimBlocks[anim].isLoaded))
            goto fail_rerequest;
        AddTxdRef(txd);
        if (anim != -1)
            CAnimManager::AddAnimBlockRef(anim);
        SetCurrentTxd(m->m_nTxdIndex);
        if (m->GetRwModelType() == 1) {
            void* dict = 0;
            RwChunkHeaderInfo h;
            RwStreamReadChunkHeaderInfo((RwStream *)st, &h);
            if (h.type == 0x2b) {
                dict = RtDictSchemaStreamReadDict(&_rpUVAnimDictSchema, (RwStream *)st);
                RtDictSchemaSetCurrentDict(&_rpUVAnimDictSchema, (RtDict *)dict);
            }
            RwStreamClose((RwStream *)st, &mem);
            st = _rwStreamInitialize((RwStream *)gMemoryRwStream, 0, (RwStreamType)3, (RwStreamAccessType)1, &mem);
            ok = LoadAtomicFromStream_547280(st, id);
            if (dict)
                RtDictDestroy((RtDict *)dict);
        } else {
            m->GetModelType();
            ok = LoadClumpFromStream_547360(st, id);
        }
        if (s.loadState != 4) {
            RemoveTxdRef(m->m_nTxdIndex);
            if (anim != -1)
                CAnimManager::RemoveAnimBlockRefWithoutDelete(anim);
            if (!ok)
                goto fail_rerequest;
            if (m->GetModelType() == 6)
                ok = AddToLoadedVehiclesList_408300(id);
        }
        if (!ok)
            goto fail_rerequest;
    } else if (id < 25000) {
        int slot = id - 20000;
        int parent = GetTxdParent_4086d0(slot);
        if (parent != -1 && !GetTxdOfSlot_4086a0(parent))
            goto fail_rerequest;
        if (!(s.flags & 0xe) && !IsTxdUsedByRequests_409ef0(slot)) {
            StreamingRemoveModel(id);
            RwStreamClose((RwStream *)st, &mem);
            return false;
        }
        if (!gLoadingBigModel)
            ok = LoadTxd_766410(slot, st);
        else {
            ok = StartLoadTxd_765f80(slot, (char*)st);
            if (ok)
                s.loadState = 4;
        }
        if (!ok)
            goto fail_rerequest;
    } else if (id < 25255) {
        if (!LoadCol_41b460(id - 25000, buf, size))
            goto fail_rerequest;
    } else if (id < 25511) {
        if (!LoadIpl_406140(id - 25255, buf, size))
            goto fail_rerequest;
    } else if (id < 25575)
        gPaths.LoadNodes(st, id - 25511);
    else if (id < 25755) {
        if (!(s.flags & 0xe) && !IsAnimBlockUsed_407d70(id - 25575)) {
            StreamingRemoveModel(id);
            RwStreamClose((RwStream *)st, &mem);
            return false;
        }
        LoadAnimFile(st, true, 0);
        CreateAnimAssocGroups();
    } else if (id < 26230)
        LoadCarRecording_45ef00(st, id - 25755, size);
    else
        gStreamedScripts.LoadStreamedScript(st, id - 26230);
    RwStreamClose((RwStream *)st, &mem);
    if (id < 20000) {
        if (m->GetModelType() == 6 || m->GetModelType() == 7)
            goto done;
        CAtomicModelInfo* a = m->AsAtomicModelInfoPtr();
        if (a)
            a->m_nAlpha = -((s.flags & 0x24) != 0);
    } else if (id >= 25000 && (id < 25575 || id > 25754) && id < 26230)
        goto done;
    if (!(s.flags & 6))
        s.AddToList(gLoadedList);
done:
    if (s.loadState != 4) {
        s.loadState = 1;
        gMemoryUsed += s.cdSize * 0x800;
    }
    return true;
fail_rerequest:
    StreamingRemoveModel(id);
    RequestModel(id, s.flags);
    RwStreamClose((RwStream *)st, &mem);
    return false;
}

unsigned CdStreamGetLastPosn_4064d0(); // 0x4064d0
extern char g_9dd0a0;                  // 0x9dd0a0
// starts reading the next requested files that follow each other on the disc into the channel's
// buffer (up to 16, at most one ped / vehicle each, nothing bigger than the buffer)
// 0x40dd60
void RequestModelStream_40dd60(int ch) {
    int total = 0, pos = 0;
    unsigned size = 0;
    bool havePed = false, haveCar = false;
    int id = GetNextFileOnCd_4091c0(CdStreamGetLastPosn_4064d0(), true);
    if (id == -1)
        return;
    while (!(gStreamingInfo[id].flags & 0xe) &&
           (((unsigned)(id - 20000) < 5000 && !IsTxdUsedByRequests_409ef0(id - 20000)) ||
            ((unsigned)(id - 25575) < 0xb4 && !IsAnimBlockUsed_407d70(id - 25575)))) {
        StreamingRemoveModel(id);
        if (gStreamingInfo[id].cdSize) {
            pos = gImgs[gStreamingInfo[id].img].handle + gStreamingInfo[id].cdOffset;
            size = gStreamingInfo[id].cdSize;
        }
        id = GetNextFileOnCd_4091c0(pos + size, true);
        if (id == -1)
            return;
    }
    if (gStreamingInfo[id].cdSize) {
        pos = gImgs[gStreamingInfo[id].img].handle + gStreamingInfo[id].cdOffset;
        size = gStreamingInfo[id].cdSize;
    }
    if ((unsigned)gMaxEntrySize < size) {
        if (ch == 1 || gChannels[1].state)
            return;
        gLoadingBigModel = 1;
    }
    int n = 0;
    for (; n < 0x10; n++) {
        if (id == -1 || gStreamingInfo[id].loadState != 2)
            break;
        CStreamingInfo& s = gStreamingInfo[id];
        if (s.cdSize)
            size = s.cdSize;
        if (gNumPriorityRequests && !(s.flags & 0x10))
            break;
        if (id < 20000) {
            CBaseModelInfo* m = gModelInfos[id];
            if (havePed && m->GetModelType() == 7)
                break;
            if (haveCar && m->GetModelType() == 6)
                break;
            unsigned char ts = gStreamingInfo[m->m_nTxdIndex + 20000].loadState;
            if (ts != 1 && ts != 3)
                break;
            int anim = m->GetAnimFileIndex();
            if (anim != -1) {
                unsigned char as = gStreamingInfo[anim + 25575].loadState;
                if (as != 1 && as != 3)
                    break;
            }
        } else if ((unsigned)(id - 25575) > 0xb3) {
            if (haveCar && size >= 0xc9)
                break;
        } else if (gCutsceneProcessing || gStreamingInfo[7].loadState != 1)
            break;
        gChannels[ch].offsets[n] = total;
        gChannels[ch].modelIds[n] = id;
        total += size;
        if (gMaxEntrySize < total && n > 0) {
            total -= size;
            break;
        }
        if (id < 20000) {
            if (gModelInfos[id]->GetModelType() == 7)
                havePed = true;
            if (gModelInfos[id]->GetModelType() == 6)
                haveCar = true;
        } else if (size > 200)
            haveCar = true;
        s.loadState = 3;
        gStreamingInfoBase[s.next].prev = s.prev;
        gStreamingInfoBase[s.prev].next = s.next;
        s.prev = -1;
        gNumRequests--;
        s.next = -1;
        if (s.flags & 0x10) {
            s.flags &= 0xef;
            gNumPriorityRequests--;
        }
        id = s.nextOnCd;
    }
    for (int i = n; i < 0x10; i++)
        gChannels[ch].modelIds[i] = -1;
    ReadSectors(ch, gStreamingBuffers[ch], pos, total);
    CStreamingChannel& c = gChannels[ch];
    c.state = 1;
    c.counter = 0;
    c.size = total;
    c.sector = pos;
    c.retries = 0;
    if (g_9dd0a0)
        g_9dd0a0 = 0;
}

// 0x40e580
void Func_40e580() {
    RequestModel(7, 2);
    StreamCopModels_40a5e0(1);
}

void ClearScanCodes();                               // 0x57c660
// requests the models of the world around pos: sectors inside the streaming radius completely,
// those on its rim by distance
// 0x40e5a0
void AddModelsToRequestList_40e5a0(float* pos, int flags) {
    float r = gCurrArea ? 40.0f : 80.0f;
    float minX = pos[0] - r, maxX = pos[0] + r, minY = pos[1] - r, maxY = pos[1] + r;
    int cells = (int)(r / 50.0);
    int cx = (int)floor((float)(pos[0] / 50.0 + 60.0));
    int cy = (int)floor((float)(pos[1] / 50.0 + 60.0));
    int x0 = (int)floor((float)(minX / 50.0 + 60.0));
    if (x0 < 0) x0 = 0;
    int y0 = (int)floor((float)(minY / 50.0 + 60.0));
    if (y0 < 0) y0 = 0;
    int x1 = (int)floor((float)(maxX / 50.0 + 60.0));
    if (x1 >= 0x77) x1 = 0x77;
    int y1 = (int)floor((float)(maxY / 50.0 + 60.0));
    if (y1 >= 0x77) y1 = 0x77;
    if (gScanCode < 0xffff)
        gScanCode++;
    else {
        ClearScanCodes();
        gScanCode = 1;
    }
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++) {
            int sx = x < 0 ? 0 : x > 0x76 ? 0x77
                                          : x;
            int sy = y < 0 ? 0 : y > 0x76 ? 0x77
                                          : y;
            int s = sx + sy * 120, rs = (x & 0xf) + (y & 0xf) * 0x10;
            int dx = x - cx, dy = y - cy, d2 = dx * dx + dy * dy;
            if ((cells - 1) * (cells - 1) < d2) {
                if (d2 <= (cells + 2) * (cells + 2)) {
                    ProcessEntitiesInSectorList_40d470(&gSectors[s].buildings, pos[0], pos[1], minX, minY, maxX, maxY, r, flags);
                    ProcessEntitiesInSectorList_40d470(gRepeatSectors[rs].lists[2].AsPtrList(), pos[0], pos[1], minX, minY, maxX, maxY, r, flags);
                    ProcessEntitiesInSectorList_40d470(gSectors[s].dummies.AsPtrList(), pos[0], pos[1], minX, minY, maxX, maxY, r, flags);
                }
            } else {
                ProcessAllEntitiesInSectorList_40d660(&gSectors[s].buildings, flags);
                ProcessAllEntitiesInSectorList_40d660(gRepeatSectors[rs].lists[2].AsPtrList(), flags);
                ProcessAllEntitiesInSectorList_40d660(gSectors[s].dummies.AsPtrList(), flags);
            }
        }
}

// frees streaming memory until `size` more bytes fit
// 0x40f2e0
void MakeSpaceFor(unsigned size) {
    if (gMemoryUsed < gMemoryAvailable - size)
        return;
    do {
        if (!Func_40e1a0(0x20)) {
            DeleteRwObjectsBehindCamera(gMemoryAvailable - size);
            return;
        }
    } while (gMemoryUsed >= gMemoryAvailable - size);
}

extern CIdList gLoadedVehicles;    // 0x95c80c
extern int gDesiredNumVehiclesLoaded;                      // 0x914078
bool RemoveLoadedVehicle_40d220();        // 0x40d220
int GetTxdNumRefs_766100(int slot);       // 0x766100
void RemoveTxdAndModels_40d380(int slot); // 0x40d380
void MakeSpaceFor(unsigned bytes); // 0x40f2e0
// finishes a channel's read: converts each file of the buffer (vehicles beyond the wanted number are
// dropped again), or the second half of a large file; on a read error the channel goes to state 3
// 0x40f330
bool ProcessLoadingChannel_40f330(int ch) {
    CStreamingChannel& c = gChannels[ch];
    unsigned st = CdStreamGetStatus(ch);
    if (st == 0) {
        int state = c.state;
        c.state = 0;
        if (state == 2) {
            FinishLoadingLargeFile_409050(gStreamingBuffers[ch] + c.offsets[0] * 0x800, c.modelIds[0]);
            c.modelIds[0] = -1;
        } else {
            for (int i = 0; i < 0x10; i++) {
                int id = c.modelIds[i];
                if (id == -1)
                    continue;
                int size = gStreamingInfo[id].cdSize;
                if (id < 20000 && gModelInfos[id]->GetModelType() == 6 &&
                    gLoadedVehicles.CountMembers() >= gDesiredNumVehiclesLoaded && !RemoveLoadedVehicle_40d220() &&
                    !(gStreamingInfo[id].flags & 6)) {
                    int txd = gModelInfos[id]->m_nTxdIndex;
                    StreamingRemoveModel(id);
                    if (!(gStreamingInfo[id].flags & 6)) {
                        if (!GetTxdNumRefs_766100(txd))
                            RemoveTxdAndModels_40d380(txd);
                    } else
                        RequestModel(id, gStreamingInfo[id].flags);
                    continue;
                }
                if (id < 25255 || id >= 25511)
                    MakeSpaceFor(size << 0xb);
                ConvertBufferToObject_40d890(gStreamingBuffers[ch] + c.offsets[i] * 0x800, id);
                if (gStreamingInfo[id].loadState == 4) {
                    c.state = 2;
                    c.offsets[0] = c.offsets[i];
                    c.modelIds[0] = id;
                    if (i)
                        c.modelIds[i] = -1;
                } else
                    c.modelIds[i] = -1;
            }
        }
        if (gLoadingBigModel && c.state != 2) {
            gLoadingBigModel = 0;
            for (int i = 0; i < 16; i++)
                gChannels[1].modelIds[i] = -1;
        }
        return true;
    }
    if (st != 0xff && st != 0xfa) {
        bool first = gChannelError == -1;
        c.state = 3;
        c.status = st;
        if (first) {
            gChannelError = ch;
            RetryLoadFile_4078c0(ch);
            return true;
        }
    }
    return false;
}

unsigned CdStreamSync_4064e0(int ch);   // 0x4064e0
int gCurrentChannel_9dd0fc; // 0x9dd0fc
void RequestModelStream_40dd60(int ch); // 0x40dd60
// services both channels: the current one's finished read is processed, idle channels get new requests
// (only channel 0 while a big model loads); the channel switches unless it waits for a second half
// 0x40f5b0
void LoadRequestedModels() {
    if (gLoadingBigModel)
        gCurrentChannel_9dd0fc = 0;
    if (gChannels[gCurrentChannel_9dd0fc].state)
        ProcessLoadingChannel_40f330(gCurrentChannel_9dd0fc);
    if (!gLoadingBigModel) {
        if (!gChannels[1 - gCurrentChannel_9dd0fc].state)
            RequestModelStream_40dd60(1 - gCurrentChannel_9dd0fc);
        if (!gChannels[gCurrentChannel_9dd0fc].state && !gLoadingBigModel)
            RequestModelStream_40dd60(gCurrentChannel_9dd0fc);
    }
    if (gChannels[gCurrentChannel_9dd0fc].state != 2)
        gCurrentChannel_9dd0fc = 1 - gCurrentChannel_9dd0fc;
}

// waits for and processes whatever both channels have in flight
// 0x40f660
void FlushChannels_40f660() {
    if (gChannels[1].state == 2)
        ProcessLoadingChannel_40f330(1);
    if (gChannels[0].state == 1) {
        CdStreamSync_4064e0(0);
        gChannels[0].counter = 100;
        ProcessLoadingChannel_40f330(0);
    }
    if (gChannels[0].state == 2)
        ProcessLoadingChannel_40f330(0);
    if (gChannels[1].state == 1) {
        CdStreamSync_4064e0(1);
        gChannels[1].counter = 100;
        ProcessLoadingChannel_40f330(1);
    }
    if (gChannels[1].state == 2)
        ProcessLoadingChannel_40f330(1);
}

char gInsideLoadAll; // 0x9dd100 name: Android LoadAllRequestedModels' static bInsideLoadAll
// CPlaceable::GetPosition (0x404b30) as the original inlines it
static __forceinline CVector* PosOf_40f8(CPlaceable* p) { return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement; }
static __forceinline CVector* CamPos_40f8() { return PosOf_40f8(&gCamera); }
extern char g_c07781;                                            // 0xc07781
extern char gCutsceneProcessing;                                       // 0xbd6f3e
extern char g_95c4cf;                                       // 0x95c4cf
char gIplLoadingDisabled; // 0x95c796
void RequestLodsAround_40d730(CVector* pos, int flags);       // 0x40d730
void AddModelsToRequestList_40e5a0(float* pos, int flags);      // 0x40e5a0
CVector* FindPlayerCoors(CVector* out, int player);       // 0x560ce0
void StreamZonePeds(CVector* unused);                            // 0x40b0e0
void LoadCollisionNow(CVector* pos);                             // 0x41b840
void Func_41b0f0(CVector* pos);                                 // 0x41b0f0
void LoadIpls(CVector pos, char noLookAhead);                 // 0x405270 (IplStore.cpp; the callers copy a CVector)
void LoadIplsNow(float* pos);                                    // 0x4054f0
void SetIplExtraPos(const CVector* pos);                         // 0x4045f0
// 0x40f6e0
void RemoveRequestedModels() {
    CStreamingInfo* current = NextInList_407(gRequestedListHead);
    while (current != gRequestedListTail) {
        CStreamingInfo* next = NextInList_407(current);
        StreamingRemoveModel(current - gStreamingInfo);
        current = next;
    }
    FlushChannels_40f660();
}

// per-frame streaming: big buildings around the camera (low) or a load scene, zone cars / peds / gangs,
// the channels, collision and IPLs around the player (or the streaming focus entity)
// 0x40f870
void Update() {
    g_bffc28.m_iCyclesThisFrame[2] = gNumRequests;
    if (gUserPause || gCodePause)
        return;
    float h = gCamera.CalculateGroundHeight(0);
    h = CamPos_40f8()->z - h;
    if (!gIplLoadingDisabled && !gLoadingPriority) {
        if (h < 50.0f) {
            if (g_c07781)
                AddModelsToRequestList_40e5a0(&CamPos_40f8()->x, 0);
        } else if (gCurrArea == 0)
            RequestLodsAround_40d730(CamPos_40f8(), 0);
    }
    if ((CTimer::m_FrameCounter & 0x7f) == 0x6a) {
        gBoatsNeeded = 0;
        if (CamPos_40f8()->z < 500.0f)
            gBoatsNeeded = gPaths.IsWaterNodeNearby(*CamPos_40f8(), 80.0f);
    }
    CVector tmp;
    if (!gIplLoadingDisabled && !gCutsceneProcessing && gCurrArea == 0 && gReplayMode != 1 && h < 50.0f) {
        StreamVehiclesAndPeds_40c600(FindPlayerCoors(&tmp, -1));
        if (!(char)IsVeryBusy()) { // retail tests AL
            StreamWantedAndZoneModels_40c670();
            StreamZonePeds(FindPlayerCoors(&tmp, -1));
        }
    }
    LoadRequestedModels();
    CVector pos;
    FindPlayerCoors(&pos, -1);
    if (gPlayerInfos[0].m_pRemoteVehicle) {
        Func_41b0f0(&pos);
        LoadCollisionAt(*PosOf_40f8(gPlayerInfos[0].m_pRemoteVehicle), 0);
        LoadCollisionNow(PosOf_40f8(gPlayerInfos[0].m_pRemoteVehicle));
        SetIplExtraPos(&pos);
        CVector* f = PosOf_40f8(gPlayerInfos[0].m_pRemoteVehicle);
        LoadIpls(*f, 0);
        LoadIplsNow(&PosOf_40f8(gPlayerInfos[0].m_pRemoteVehicle)->x);
    } else {
        LoadCollisionAt(pos, 0);
        LoadCollisionNow(&pos);
        LoadIpls(pos, 0);
        LoadIplsNow(&pos.x);
    }
    if (g_95c4cf)
        RemoveUnflaggedRequests_40d3e0();
}

extern char gStatNameBuf[356]; // 0xbfe9b0
// 0x40fb50
void LoadAndFormatStreamingStats_40fb50() {
    float origin[3];
    origin[0] = 0.0f;
    origin[1] = 0.0f;
    origin[2] = 0.0f;
    AddModelsToRequestList_40e5a0(origin, 0);
    LoadRequestedModels();
    sprintf(gStatNameBuf, "Requested %d, memory size %dK\n", gNumRequests, gMemoryUsed * 2);
}

// loads everything requested (or only the priority requests), alternating the two channels
// name: Android CStreaming::LoadAllRequestedModels
// 0x40fc00
void LoadAllRequestedModels(bool onlyPriority) {
    int ch = 0;
    if (gInsideLoadAll)
        return;
    gInsideLoadAll = 1;
    FlushChannels_40f660();
    int left = 10;
    if (gNumRequests * 2 >= 10)
        left = gNumRequests * 2;
    for (;;) {
        // sic: the original reads the prev link of 0x95c83c and compares with 0x95c840, the reverse of the names above
        CStreamingInfo* first = gRequestedListTail->prev == -1 ? 0 : &gStreamingInfoBase[gRequestedListTail->prev];
        if ((first == gRequestedListHead && !gChannels[0].state && !gChannels[1].state) ||
            left <= 0)
            break;
        if (gLoadingBigModel)
            ch = 0;
        if (gChannels[ch].state) {
            CdStreamSync_4064e0(ch);
            gChannels[ch].counter = 100;
        }
        if (gChannels[ch].state == 1) {
            ProcessLoadingChannel_40f330(ch);
            if (gChannels[ch].state == 2)
                ProcessLoadingChannel_40f330(ch);
        }
        if (onlyPriority && !gNumPriorityRequests)
            break;
        if (!gLoadingBigModel) {
            if (!gChannels[1 - ch].state)
                RequestModelStream_40dd60(1 - ch);
            if (!gChannels[ch].state && !gLoadingBigModel)
                RequestModelStream_40dd60(ch);
        }
        if (!gChannels[0].state && !gChannels[1].state)
            break;
        ch = 1 - ch;
        left--;
    }
    FlushChannels_40f660();
    gInsideLoadAll = 0;
}

char gLoadingScene; // 0x9dd099 name: Android streaming.cpp bLoadingScene
extern char gLoadingPriority;                                    // 0xc07783
extern char gPopulationEnabled;                          // 0x91407c
void RadarStreamAround(float* pos);                      // 0x5a2b80
int ChooseCarGroup();                                    // 0x62ddf0
void CreatePopulationAround();                           // 0x633fc0
// load everything around pos now: drop requests not needed, buildings / IPLs, models, paths, cars of
// a new zone, then the population
// name: Android CStreaming::LoadScene (LoadScene is taken by a comment)
// 0x40fd60
void StreamingLoadScene(float* pos) {
    int level = GetLevelFromPosition(pos);
    float player[3] = {0, 0, 0};
    gLoadingScene = 1;
    if (gPlayerInfos[0].m_ped) {
        CVector t;
        *(CVector*)player = *FindPlayerCoors(&t, -1); // 12-byte copy
    }
    CStreamingInfo* i = gRequestedListTail->prev == -1 ? 0 : &gStreamingInfoBase[gRequestedListTail->prev];
    while (i != gRequestedListHead) {
        int id = (int)(i - gStreamingInfo);
        CStreamingInfo* n = i->prev == -1 ? 0 : &gStreamingInfoBase[i->prev];
        if (!(i->flags & 0x3e))
            StreamingRemoveModel(id);
        i = n;
    }
    gLoadingPriority = 0;
    DeleteAllRwObjects();
    RequestDummyModelsNear_4097e0(pos);
    LoadIpls(*(CVector*)pos, 1);
    LoadAllRequestedModels(false);
    AddModelsToRequestList_40e5a0(pos, 0x20);
    RadarStreamAround(pos);
    gPaths.LoadSceneForPathNodes(pos[0], pos[1], pos[2]);
    if (gCurrArea == 0) {
        if (gPopulationEnabled && GetZoneInfo(pos, 0) != GetZoneInfo(player, 0)) {
            for (int k = 5; k; k--)
                if (gCurrentZoneInfo) {
                    GetZoneInfo(pos, 0);
                    int m = ChooseCarModelFromGroup(ChooseCarGroup());
                    if (m >= 0)
                        RequestModel(m, 8);
                }
        }
        StreamCopModels_40a5e0(level);
    }
    LoadAllRequestedModels(false);
    InstanceLoadedModels_408890(pos);
    for (int k = 0; k < 26316; k++) // every model's streaming info: (0x9dd096 - 0x95c8a6) / 0x14 = gStreamingInfo's 26316 entries
        gStreamingInfo[k].flags &= 0xdf;
    gLoadingScene = 0;
    if (gPlayerInfos[0].m_ped)
        CreatePopulationAround();
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
float gAccelConstStreaming = 0.0004f; // 0x91406c
// 0x898fc0 target: ??__EgAccelConstX10Streaming@@YAXXZ
float gAccelConstX10Streaming = gAccelConstStreaming * 10.0; // 0x95bbc4
float g_91410c = 0.0004f; // 0x91410c
// 0x898fe0 target: ??__Eg_9dd0b4@@YAXXZ
float g_9dd0b4 = g_91410c * 10.0; // 0x9dd0b4

CStreamingInfo* g_95c844; // 0x95c844
extern char gBoatsNeeded;                           // 0x9dd098
extern CIdList gSpecialCars;               // 0xc9bcf0
extern float gEvictBigScale;                    // 0x940134

static short StreamedModelReferences_40e(int id) {
    return gModelInfos[id]->m_nRefCount;
}

// 0x40c1c0
bool RemoveLoadedPed_40c1c0() {
    if (gCurrentZoneType == -1 || AnySpecialCarFlag_4075e0())
        return false;
    for (int i = 0; i < 8; ++i) {
        int id = gPedModelSlots[i];
        if (id >= 0 && gStreamingInfo[id].loadState == 1 &&
            !(gStreamingInfo[id].flags & 6) && !StreamedModelReferences_40e(id)) {
            StreamingRemoveModel(id);
            return true;
        }
    }
    return false;
}

__forceinline static bool RemoveVehicleFromList_40d(CIdList& list) {
    for (int i = 0; i < list.CountMembers(); ++i) {
        int id = list.Get(i);
        if (!StreamedModelReferences_40e(id) && !(gStreamingInfo[id].flags & 6) &&
            gStreamingInfo[id].loadState == 1) {
            StreamingRemoveModel(id);
            return true;
        }
    }
    return false;
}

// 0x40d220 target: ?RemoveLoadedVehicle_40d220@@YA_NXZ
__declspec(noinline) bool RemoveLoadedVehicle_40d220() {
    if (RemoveVehicleFromList_40d(gInappropriateCars))
        return true;
    int keep = 0;
    if (gBoatsNeeded)
        keep = 2;
    if (gSpecialCars.CountMembers() > keep &&
        RemoveVehicleFromList_40d(gSpecialCars))
        return true;
    CIdList sorted = gAppropriateCars;
    sorted.SortByUsage();
    return RemoveVehicleFromList_40d(sorted);
}

// 0x409ba0
bool RemoveDistantStreamingObject_409ba0(bool requireOnScreen, unsigned char flags) {
    CLinkNode<CEntity*>* node = gRwObjectList.usedTail.prev;
    CPed* player = (CPed*)FindPlayerPed(-1);
    float farClip = gCamera.m_pRwCamera->farPlane;
    for (; node != &gRwObjectList.usedHead;) {
        CEntity* entity = node->data;
        node = node->prev;
        if (entity->m_flags & 0x2400)
            continue;
        int id = entity->m_modelIndex;
        CBaseModelInfo* model = gModelInfos[id]; // char*: the typed field read changes the schedule (0x409ba0)
        float lodRange = model->m_fDrawDistance * gCamera.LODDistMultiplier;
        if (entity->m_flags & 0x100)
            lodRange *= gEvictBigScale;
        CEntity* lod = entity->m_lod;
        CVector* position = lod ? PosOf_40f8(lod) : PosOf_40f8(entity);
        CVector* cam = CamPos_40f8();
        CVector delta;
        delta.x = position->x - cam->x;
        delta.y = position->y - cam->y;
        delta.z = position->z - cam->z;
        float distance = sqrt(delta.MagnitudeSqr());
        unsigned char area = entity->m_areaCode;
        if (!gLoadingScene && (!requireOnScreen || entity->IsOnScreen()) &&
            (area == gCurrArea || area == 0xd) && distance <= lodRange + 20.0 &&
            distance <= model->m_pColModel->m_boundSphere.m_radius + farClip)
            continue;
        CStreamingInfo& info = gStreamingInfo[id];
        if (info.next == -1 || (info.flags & flags))
            continue;
        if (player && !(player->m_nPedFlags & 0x100) && player->m_pContactEntity == entity)
            continue;
        entity->DeleteRwObject();
        if (!StreamedModelReferences_40e(id)) {
            StreamingRemoveModel(id);
            return true;
        }
    }
    return false;
}

// name: Android CStreaming::RemoveAllUnusedModels
// 0x40e150
void RemoveAllUnusedModels() {
    int remaining = 50;
    do {
        RemoveLoadedVehicle_40d220();
    } while (--remaining);
    CStreamingInfo* info = gStreamingInfo + 1000;
    for (int id = 1000; id < 20000; ++id, ++info) {
        if (info->loadState == 1 && !gModelInfos[id]->m_nRefCount) {
            StreamingRemoveModel(id);
            info->flags = 0;
        }
    }
}

// 0x40e1a0 target: ?Func_40e1a0@@YA_NH@Z
__declspec(noinline) bool Func_40e1a0(int flags) {
    for (CStreamingInfo* s = g_95c844; s->prev != -1;) {
        s = &gStreamingInfoBase[s->prev];
        if (s == gLoadedList)
            break;
        if (s->flags & (unsigned char)flags)
            continue;
        int id = s - gStreamingInfo;
        bool removable = false;
        if (id < 20000)
            removable = StreamedModelReferences_40e(id) == 0;
        else if (id < 25000)
            removable = !GetTxdNumRefs_766100(id - 20000) && !IsTxdUsedByRequests_409ef0(id - 20000);
        else if ((unsigned)(id - 25575) < 0xb4)
            removable = !CAnimManager::GetNumRefsToAnimBlock(id - 25575) && !IsAnimBlockUsed_407d70(id - 25575);
        else if (id >= 26230)
            removable = !gStreamedScripts.entries[id - 26230].m_NumberOfUsers;
        if (removable) {
            StreamingRemoveModel(id);
            return true;
        }
    }
    if (CamPos_40f8()->z - gCamera.CalculateGroundHeight(0) > 50.0) {
        if (gNumPedModels >= 5 && RemoveLoadedPed_40c1c0())
            return true;
        if (gLoadedVehicles.CountMembers() >= 5 && RemoveLoadedVehicle_40d220())
            return true;
    }
    if (!gLoadingScene) {
        if (RemoveDistantStreamingObject_409ba0(false, (unsigned char)flags))
            return true;
        if (gNumPedModels >= 5 && RemoveLoadedPed_40c1c0())
            return true;
        if ((gLoadedVehicles.CountMembers() >= 8 || (gCurrArea && gLoadedVehicles.CountMembers() >= 5)) &&
            RemoveLoadedVehicle_40d220())
            return true;
    }
    if (RemoveDistantStreamingObject_409ba0(true, (unsigned char)flags))
        return true;
    if ((gLoadedVehicles.CountMembers() >= 8 || (gCurrArea && gLoadedVehicles.CountMembers() >= 5)) &&
        RemoveLoadedVehicle_40d220())
        return true;
    return gNumPedModels >= 5 && RemoveLoadedPed_40c1c0();
}

void ReleaseVehiclePedModels(int id); // 0x62f3d0

// 0x4083f0
void RemoveCarModel_4083f0(int id) {
    gAppropriateCars.Remove(id);
    gInappropriateCars.Remove(id);
    gSpecialCars.Remove(id);
    for (int i = 0; i < 11; ++i)
        gGangCars[i].Remove(id);
    gLoadedVehicles.Remove(id);
    ReleaseVehiclePedModels(id);
}

// ---- written by the second bulk pass (address order) ----

// 0x407560
bool CVehicleModelInfo::IsBitSet_407560(int bit) { return ((1 << bit) & field_4e) ? true : false; }

// 0x407860 target: ??_GCDirectory@@QAEPAXI@Z

int gImgLastPos; // 0x95c84c index of the image last read from
unsigned gImgSize; // 0x95c850
unsigned gImgPositions_95c874[6]; // 0x95c874 current read position per image (-1 unused)
int g_bfee40; // 0xbfee40
unsigned g_bfee44; // 0xbfee44
// the image position nearest to pos (the current one if pos is just past it); with g_bfee40 set,
// first only positions on pos's side of g_bfee44
// 0x407a70
unsigned GetNearestImgPos_407a70(unsigned pos) {
    unsigned cur = gImgPositions_95c874[gImgLastPos];
    int best = 0x7fffffff;
    int bestI = -1;
    if (pos > cur && pos <= cur + gImgSize)
        return cur;
    if (g_bfee40) {
        for (int i = 0; i < 6; i++) {
            unsigned p = gImgPositions_95c874[i];
            if (p == 0xffffffff)
                continue;
            int d = pos > p ? pos - p - gImgSize : p - pos;
            if ((pos >= g_bfee44 || p <= g_bfee44) && (pos <= g_bfee44 || p >= g_bfee44) && d < best) {
                best = d;
                bestI = i;
            }
        }
        if (bestI != -1)
            goto found;
    }
    for (int i = 0; i < 6; i++) {
        unsigned p = gImgPositions_95c874[i];
        if (p == 0xffffffff)
            continue;
        int d = pos > p ? pos - p - gImgSize : p - pos;
        if (d < best) {
            best = d;
            bestI = i;
        }
    }
found:
    gImgLastPos = bestI;
    return gImgPositions_95c874[bestI];
}

// the list's entities (only those whose bound centre is in sector (x, y) when x >= 0) drop their rw
// objects, except the flagged ones (0x2400)
// 0x407d10
void DeleteRwObjectsInList_407d10(CPtrNode** list, int x, int y) {
    for (CPtrNode* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if ((x < 0 || e->LivesInThisNonOverlapSector(x, y)) && !(e->m_flags & 0x2400))
            e->DeleteRwObject();
    }
}

// the channel's models are removed and requested again with their flags
// 0x4093f0
void ReRequestChannelModels_4093f0(int ch) {
    for (int i = 0; i < 16; i++) {
        int id = gChannels[ch].modelIds[i];
        if (id == -1)
            continue;
        unsigned char flags = gStreamingInfo[id].flags;
        StreamingRemoveModel(id);
        RequestModel(id, flags);
    }
}

// every streamed entity more than 3 sectors away from pos drops its rw object
// 0x409580
void DeleteRwObjectsAwayFrom(float* pos) {
    int px = (int)floor((float)(pos[0] / 50.0 + 60.0));
    int py = (int)floor((float)(pos[1] / 50.0 + 60.0));
    for (int y = 0; y < 120; y++)
        for (int x = 0; x < 120; x++) {
            if (fabs((float)(px - y)) > 3.0f && fabs((float)(py - x)) > 3.0f) {
                int cy = y > 0 ? y : 0;
                cy = cy < 0x77 ? cy : 0x77;
                int cx = x > 0 ? x : 0;
                cx = cx < 0x77 ? cx : 0x77;
                DeleteRwObjects_409(gSectors[cy + cx * 120].buildings.head);
                DeleteRwObjects_409(gRepeatSectors[(x & 0xf) * 0x10 + (y & 0xf)].lists[0].first);
                DeleteRwObjects_409(gSectors[cy + cx * 120].dummies.first);
            }
        }
}

// every building and dummy model is requested (flags 0)
// 0x409990
void RequestBigBuildingsAndDummies_409990() {
    ObjectPool<CBuilding>* bp = gBuildingPool;
    ObjectPool<CDummy>* dp = gDummyPool;
    for (int i = bp->size; i;) {
        i--;
        if (bp->flags[i].free)
            continue;
        CBuilding* o = &bp->objects[i];
        if (o)
            RequestModel(o->m_modelIndex, 0);
    }
    for (int i = dp->size; i;) {
        i--;
        if (dp->flags[i].free)
            continue;
        CDummy* o = &dp->objects[i];
        if (o)
            RequestModel(o->m_modelIndex, 0);
    }
}

// a special model slot gets the named file: same name requests it again, else the old model goes,
// the slot takes the name and the file's position in the image
// 0x40a450
unsigned char* RequestSpecialModel_40a450(int id, const char* name, int flags) {
    CBaseModelInfo* mi = gModelInfos[id];
    unsigned key = mi->m_nKey;
    if (HashKeyUpper(name) == key) {
        RequestModel(id, flags);
        gStreamingInfo[id].flags |= 0x80;
        return &gStreamingInfo[id].flags; // sic: the original's other path leaves eax as it is
    }
    StreamingRemoveModel(id);
    mi->m_nKey = HashKeyUpper(name);
    mi->m_nFlags |= 0x200;
    unsigned pos, size;
    gExtraObjectsDir->FindItem(name, &pos, &size);
    gStreamingInfo[id].cdOffset = pos & 0xffffff;
    gStreamingInfo[id].cdSize = size;
    gStreamingInfo[id].img = pos >> 24;
    RequestModel(id, flags);
    gStreamingInfo[id].flags |= 0x80;
}

bool Func_62db30(int model); // 0x62db30
void SetModelIsDeletable(int id);
// the population ped slots let go of their models (and txds); with a zone, only models 0x62db30 rejects
// 0x40c220
void ReleasePedSlots() {
    if (gCurrentZoneInfo) {
        for (int i = 0; i < 8; i++) {
            int* p = &gPedModelSlots[i];
            if (*p < 0 || Func_62db30(*p))
                continue;
            SetModelIsDeletable(*p);
            int t = gModelInfos[*p]->m_nTxdIndex + 20000;
            CStreamingInfo& u = gStreamingInfo[t];
            u.flags &= 0xfd;
            if (!(u.flags & 4)) {
                if (u.loadState == 1) {
                    if (u.next == -1)
                        u.AddToList(gLoadedList);
                } else if (!(u.flags & 8))
                    StreamingRemoveModel(t);
            }
            gNumPedModels--;
            *p = -1;
        }
        return;
    }
    for (int i = 0; i < 8; i++) {
        int* p = &gPedModelSlots[i];
        int id = *p;
        if (id < 0)
            continue;
        CStreamingInfo& s = gStreamingInfo[id];
        s.flags &= 0xfd;
        if (!(s.flags & 4)) {
            if (s.loadState == 1) {
                if (s.next == -1)
                    s.AddToList(gLoadedList);
            } else if (!(s.flags & 8))
                StreamingRemoveModel(id);
        }
        int t = gModelInfos[*p]->m_nTxdIndex + 20000;
        CStreamingInfo& u = gStreamingInfo[t];
        u.flags &= 0xfd;
        if (!(u.flags & 4)) {
            if (u.loadState == 1) {
                if (u.next == -1)
                    u.AddToList(gLoadedList);
            } else if (!(u.flags & 8))
                StreamingRemoveModel(t);
        }
        *p = -1;
    }
    gNumPedModels = 0;
    return;
}

// special character slot i (model 0x122 + i) may be removed again
// 0x40c3e0
// SetModelIsDeletable inlined with id = i + 0x122 (as in the original)
void SetSpecialCharIsDeletable_40c3e0(int i) {
    int id = i + 290;
    ClearModelFlag(&gStreamingInfo[id], 2);
    if (!(gStreamingInfo[id].flags & 4)) {
        if (gStreamingInfo[id].loadState == 1) {
            if (gStreamingInfo[id].next == -1)
                gStreamingInfo[id].AddToList(gLoadedList);
        } else if (!(gStreamingInfo[id].flags & 8))
            StreamingRemoveModel(id);
    }
}

// SetModelIsDeletable as the original inlines it here (streaming index id)
static void IsDeletableInline_40ca80(int id) {
    CStreamingInfo& s = gStreamingInfo[id];
    s.flags &= 0xfd;
    if (!(s.flags & 4)) {
        if (s.loadState == 1) {
            if (s.next == -1)
                s.AddToList(gLoadedList);
        } else if (!(s.flags & 8))
            StreamingRemoveModel(id);
    }
}

// IsDeletableInline_40ca80 with AddToList inlined (the original does that in ReleaseSomePedSlots)
static void IsDeletableInlineAdd_40cfd0(int id) {
    CStreamingInfo& s = gStreamingInfo[id];
    s.flags &= 0xfd;
    if (!(s.flags & 4)) {
        if (s.loadState == 1) {
            if (s.next == -1) {
                int self = &s - gStreamingInfoBase;
                s.prev = (short)(gLoadedList - gStreamingInfoBase);
                s.next = gLoadedList->next;
                gLoadedList->next = (short)self;
                gStreamingInfoBase[s.next].prev = (short)self;
            }
        } else if (!(s.flags & 8))
            StreamingRemoveModel(id);
    }
}

// the first n ped slots let go of their models
// 0x40ca80
void ReleasePedSlots_40ca80(int n) {
    for (int i = 0; i < n; i++) {
        if (gPedModelSlots[i] < 0)
            continue;
        IsDeletableInline_40ca80(gPedModelSlots[i]);
        IsDeletableInline_40ca80(gModelInfos[gPedModelSlots[i]]->m_nTxdIndex + 20000);
        gNumPedModels--;
        gPedModelSlots[i] = -1;
    }
}

extern int g_c9d014;                   // 0xc9d014
// ped slots for the special populations: 0 two models of types 13 / 14 (the second near the first),
// 1 one model of type 11, 2 eight consecutive models of type 12
// 0x40cc20
void StreamSpecialPeds(int kind) {
    switch (kind) {
        case 0: {
            int a = rand() % gGroupCounts[gPedTypeGroups[13 * 3]];
            int b = a - (int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 6.0) + 3;
            b = b >= 0 ? b : 0;
            b = gGroupCounts[gPedTypeGroups[14 * 3]] - 1 < b ? gGroupCounts[gPedTypeGroups[14 * 3]] - 1 : b;
            int m1 = gPedGroupModels[gPedTypeGroups[13 * 3 + g_c9d014]][a];
            int m2 = gPedGroupModels[gPedTypeGroups[14 * 3 + g_c9d014]][b];
            ReleasePedSlots_40ca80(2);
            RequestModel(m1, 8);
            gPedModelSlots[0] = m1;
            gNumPedModels++;
            RequestModel(m2, 8);
            gNumPedModels++;
            gPedModelSlots[1] = m2;
            break;
        }
        case 1: {
            int m = gPedGroupModels[gPedTypeGroups[11 * 3 + g_c9d014]][rand() % gGroupCounts[gPedTypeGroups[11 * 3]]];
            ReleasePedSlots_40ca80(1);
            RequestModel(m, 8);
            gNumPedModels++;
            gPedModelSlots[0] = m;
            break;
        }
        case 2: {
            ReleasePedSlots_40ca80(8);
            int count = gGroupCounts[gPedTypeGroups[12 * 3]];
            int start = (int)((float)((rand() & 0xffff) * 3.0517578125e-05) * count);
            for (int i = 0; i < 8; i++) {
                int m = gPedGroupModels[gPedTypeGroups[12 * 3 + g_c9d014]][(i + start) % gGroupCounts[gPedTypeGroups[12 * 3]]];
                RequestModel(m, 8);
                gNumPedModels++;
                gPedModelSlots[i] = m;
            }
            break;
        }
    }
}

// the 8 ped slots take the given models: -1 keeps a slot, -2 empties it
// 0x40ce10
void SetPedSlots(int* models) {
    for (int i = 0; i < 8; i++) {
        int id = gPedModelSlots[i];
        if (models[i] < 0) {
            if (models[i] == -2 && id >= 0) {
                SetModelIsDeletable(id);
                IsDeletableInline_40ca80(gModelInfos[id]->m_nTxdIndex + 20000);
                gNumPedModels--;
                gPedModelSlots[i] = -1;
            }
        } else {
            if (id >= 0) {
                IsDeletableInline_40ca80(id);
                IsDeletableInline_40ca80(gModelInfos[id]->m_nTxdIndex + 20000);
                gNumPedModels--;
                gPedModelSlots[i] = -1;
            }
            RequestModel(models[i], 8);
            gNumPedModels++;
            gPedModelSlots[i] = models[i];
        }
    }
}

// the ped slots holding models 87, 244, 246, 256 or 257 are released
// 0x40cfd0
void ReleaseSomePedSlots() {
    for (int* p = gPedModelSlots; p < &gPedModelSlots[8]; p++) {
        int id = *p;
        switch (id) {
            case 0x57:
            case 0xf4:
            case 0xf6:
            case 0x100:
            case 0x101:
                IsDeletableInlineAdd_40cfd0(id);
                IsDeletableInlineAdd_40cfd0(gModelInfos[*p]->m_nTxdIndex + 20000);
                gNumPedModels--;
                *p = -1;
                break;
        }
    }
}

extern float gStreamRange;               // 0xc077a4
// the lod lists' entities around pos (within 0xc077a4) get their models requested
// 0x40d730
void RequestLodsAround_40d730(CVector* pos, int flags) {
    float r = gStreamRange;
    float minX = pos->x - r;
    float maxX = pos->x + r;
    float minY = pos->y - r;
    float maxY = r + pos->y;
    int x0 = (int)(minX / 200.0 + 15.0);
    x0 = x0 > 0 ? x0 : 0;
    int y0 = (int)(minY / 200.0 + 15.0);
    y0 = y0 > 0 ? y0 : 0;
    const int lim = 0x1d;
    int x1 = (int)(maxX / 200.0 + 15.0);
    if (x1 >= lim)
        x1 = lim;
    int y1 = lim;
    int ty = (int)(maxY / 200.0 + 15.0);
    if (ty < y1)
        y1 = ty;
    IncrementScanCode();
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++)
            ProcessEntitiesInSectorList_40d470(&gLodLists[y * 30 + x], pos->x, pos->y, minX, minY, maxX, maxY, r, flags);
}

// unreferenced txds (not wanted by a request) are removed until the memory use drops below limit
// 0x40e440
bool RemoveUnusedTxds_40e440(int limit) {
    for (int i = 0; i < 5000; i++) {
        if (gTxdPool->flags[i].free)
            continue;
        CTxdDef* d = &gTxdPool->objects[i];
        if (!d || !d->txd || GetTxdNumRefs_766100(i) || IsTxdUsedByRequests_409ef0(i))
            continue;
        StreamingRemoveModel(i + 20000);
        if (gMemoryUsed < limit)
            return true;
    }
    return false;
}

// the same going back through the loaded list (txds not flagged 0x20)
// 0x40e4c0
bool RemoveLoadedTxds_40e4c0(int limit) {
    CStreamingInfo* s = g_95c844->prev == -1 ? 0 : &gStreamingInfoBase[g_95c844->prev];
    while (s != gLoadedList) {
        int id = (int)(s - gStreamingInfo);
        CStreamingInfo* prev = s->prev == -1 ? 0 : &gStreamingInfoBase[s->prev];
        int txd = id - 20000;
        if ((unsigned)txd <= 4999 && !(s->flags & 0x20) && !GetTxdNumRefs_766100(txd)) {
            StreamingRemoveModel(txd + 20000);
            if (gMemoryUsed < limit)
                return true;
        }
        s = prev;
    }
    return false;
}

extern char gGenerateCopsOnBikes; // 0x9dd09a
extern char gDisableCopsOnBikes; // 0x9dd09b
// everything streamed goes: requests, rw objects, unused models, flag 4, scripts, the special slots
// (their names cleared)
// name: Android CStreaming::ReInit
// 0x40f760
void ReInitStreaming() {
    gStreamedScripts.ReInitialise();
    RemoveRequestedModels();
    DeleteAllRwObjects();
    RemoveAllUnusedModels();
    for (int id = 0; id < 26316; id++)
        if (gStreamingInfo[id].flags & 4)
            ClearModelFlag4(id);
    for (int i = 0; i < 0x52; i++)
        StreamingRemoveModel(i + 26230);
    gIplLoadingDisabled = 0;
    gCurrentZoneType = -1;
    gBoatsNeeded = 0;
    gGenerateCopsOnBikes = 0;
    gDisableCopsOnBikes = 0;
    gTimeBeforeChangeVehicles = 0;
    for (int id = 0x122; id <= 299; id++) {
        StreamingRemoveModel(id);
        CBaseModelInfo* model = gModelInfos[id];
        model->m_nKey = HashKeyUpper("");
    }
    for (int id = 0x180; id <= 0x189; id++) {
        StreamingRemoveModel(id);
        CBaseModelInfo* model = gModelInfos[id];
        model->m_nKey = HashKeyUpper("");
    }
    for (int id = 300; id <= 0x13f; id++) {
        StreamingRemoveModel(id);
        CBaseModelInfo* model = gModelInfos[id];
        model->m_nKey = HashKeyUpper("");
    }
}

// per level (0xc3099c) model pairs at 0x9140a8 / 0x9140b8 (cops, index 1..3): all may go again; with
// load, the current level's pair is requested; true when both are loaded
// SetModelTxdIsDeletable with the txd of model inlined (as the original does in StreamCopModels)
static void TxdIsDeletableInline_40a780(int model) {
    int t = gModelInfos[model]->m_nTxdIndex + 20000;
    CStreamingInfo& s = gStreamingInfo[t];
    s.flags &= 0xfd;
    if (!(s.flags & 4)) {
        if (s.loadState == 1) {
            if (s.next == -1)
                s.AddToList(gLoadedList);
        } else if (!(s.flags & 8))
            StreamingRemoveModel(t);
    }
}

// 0x40a780
bool StreamCopModels_40a780(char load) {
    int level = gZonesCurrLevel;
    for (int i = 1; i < 4; i++) {
        IsDeletableInline_40ca80(g_9140b8[i]);
        TxdIsDeletableInline_40a780(g_9140b8[i]);
    }
    for (int i = 1; i < 4; i++) {
        IsDeletableInline_40ca80(g_9140a8[i]);
        TxdIsDeletableInline_40a780(g_9140a8[i]);
    }
    if (level && load) {
        RequestModel(g_9140b8[level], 8);
        RequestModel(g_9140a8[level], 8);
        if (gStreamingInfo[g_9140b8[level]].loadState == 1 && gStreamingInfo[g_9140a8[level]].loadState == 1)
            return true;
    }
    return false;
}

// the same for the pairs at 0x9140c8 / 0x9140d8
// 0x40ac30
bool StreamCopModels2_40ac30(char load) {
    int level = gZonesCurrLevel;
    for (int i = 1; i < 4; i++) {
        IsDeletableInline_40ca80(g_9140d8[i]);
        TxdIsDeletableInline_40a780(g_9140d8[i]);
    }
    for (int i = 1; i < 4; i++) {
        IsDeletableInline_40ca80(g_9140c8[i]);
        TxdIsDeletableInline_40a780(g_9140c8[i]);
    }
    if (level && load) {
        RequestModel(g_9140d8[level], 8);
        RequestModel(g_9140c8[level], 8);
        if (gStreamingInfo[g_9140d8[level]].loadState == 1 && gStreamingInfo[g_9140c8[level]].loadState == 1)
            return true;
    }
    return false;
}

static inline int Clamp119_40e9(int v) { return v > 0 ? (v > 0x76 ? 0x77 : v) : 0; }
// while the memory use is at or above limit: the sectors around the camera (10 each way) behind it drop
// unused models (0x409db0), then the not visible ones (0x409e50), loaded txds, then the sectors ahead;
// finally anything 0x40e1a0 frees
// 0x40e940
void DeleteRwObjectsBehindCamera(int limit) {
    if (gMemoryUsed < limit)
        return;
    CVector* cam = CamPos_40f8();
    int px = (int)floor((float)(cam->x / 50.0 + 60.0));
    cam = CamPos_40f8();
    int py = (int)floor((float)(cam->y / 50.0 + 60.0));
    float fx = gCamera.m_cameraMatrix.up.x;
    float fy = gCamera.m_cameraMatrix.up.y;
    int start, end, step;
    if (fabs(fx) <= fabs(fy)) {
        int x0 = px - 10 > 0 ? px - 10 : 0;
        int x1 = px + 10 > 0x76 ? 0x77 : px + 10;
        if (fy > 0.0f) {
            step = 1;
            start = py - 10 > 0 ? py - 10 : 0;
            end = py - 2 > 0 ? py - 2 : 0;
        } else {
            end = py + 2 > 0x76 ? 0x77 : py + 2;
            start = py + 10 > 0x76 ? 0x77 : py + 10;
            step = -1;
        }
        IncrementScanCode();
        for (int y = start; y != end; y += step)
            for (int x = x0; x <= x1; x++) {
                if (RemoveUnusedSectorModels_409db0(&gSectors[Clamp119_40e9(x) + Clamp119_40e9(y) * 120].buildings, limit))
                    return;
                if (RemoveUnusedSectorModels_409db0(gSectors[Clamp119_40e9(x) + Clamp119_40e9(y) * 120].dummies.AsPtrList(), limit))
                    return;
                if (RemoveUnusedSectorModels_409db0(gRepeatSectors[(y & 0xf) * 0x10 + (x & 0xf)].lists[2].AsPtrList(), limit))
                    return;
            }
        if (fy > 0.0f) {
            end = py - 2 > 0 ? py - 2 : 0;
            start = py + 10 > 0x76 ? 0x77 : py + 10;
            step = 1;
        } else {
            end = py + 2 > 0x76 ? 0x77 : py + 2;
            step = -1;
            start = py - 10 > 0 ? py - 10 : 0;
        }
        IncrementScanCode();
        for (int y = start; y != end; y -= step)
            for (int x = x0; x <= x1; x++) {
                if (RemoveNonvisibleSectorModels_409e50(&gSectors[Clamp119_40e9(x) + Clamp119_40e9(y) * 120].buildings, limit))
                    return;
                if (RemoveNonvisibleSectorModels_409e50(gSectors[Clamp119_40e9(x) + Clamp119_40e9(y) * 120].dummies.AsPtrList(), limit))
                    return;
                if (RemoveNonvisibleSectorModels_409e50(gRepeatSectors[(y & 0xf) * 0x10 + (x & 0xf)].lists[2].AsPtrList(), limit))
                    return;
            }
        if (RemoveLoadedTxds_40e4c0(limit))
            return;
        IncrementScanCode();
        for (int y = start; y != end; y -= step)
            for (int x = x0; x <= x1; x++) {
                if (RemoveUnusedSectorModels_409db0(&gSectors[Clamp119_40e9(x) + Clamp119_40e9(y) * 120].buildings, limit))
                    return;
                if (RemoveUnusedSectorModels_409db0(gSectors[Clamp119_40e9(x) + Clamp119_40e9(y) * 120].dummies.AsPtrList(), limit))
                    return;
                if (RemoveUnusedSectorModels_409db0(gRepeatSectors[(y & 0xf) * 0x10 + (x & 0xf)].lists[2].AsPtrList(), limit))
                    return;
            }
    } else {
        int y0 = py - 10 > 0 ? py - 10 : 0;
        int y1 = py + 10 > 0x76 ? 0x77 : py + 10;
        if (fx > 0.0f) {
            step = 1;
            start = px - 10 > 0 ? px - 10 : 0;
            end = px - 2 > 0 ? px - 2 : 0;
        } else {
            end = px + 2 > 0x76 ? 0x77 : px + 2;
            start = px + 10 > 0x76 ? 0x77 : px + 10;
            step = -1;
        }
        IncrementScanCode();
        for (int x = start; x != end; x += step)
            for (int y = y0; y <= y1; y++) {
                if (RemoveUnusedSectorModels_409db0(&gSectors[Clamp119_40e9(x) + Clamp119_40e9(y) * 120].buildings, limit))
                    return;
                if (RemoveUnusedSectorModels_409db0(gSectors[Clamp119_40e9(x) + Clamp119_40e9(y) * 120].dummies.AsPtrList(), limit))
                    return;
                if (RemoveUnusedSectorModels_409db0(gRepeatSectors[(y & 0xf) * 0x10 + (x & 0xf)].lists[2].AsPtrList(), limit))
                    return;
            }
        if (fx > 0.0f) {
            end = px - 2 > 0 ? px - 2 : 0;
            start = px + 10 > 0x76 ? 0x77 : px + 10;
            step = 1;
        } else {
            end = px + 2 > 0x76 ? 0x77 : px + 2;
            step = -1;
            start = px - 10 > 0 ? px - 10 : 0;
        }
        IncrementScanCode();
        for (int x = start; x != end; x -= step)
            for (int y = y0; y <= y1; y++) {
                if (RemoveNonvisibleSectorModels_409e50(&gSectors[Clamp119_40e9(x) + Clamp119_40e9(y) * 120].buildings, limit))
                    return;
                if (RemoveNonvisibleSectorModels_409e50(gSectors[Clamp119_40e9(x) + Clamp119_40e9(y) * 120].dummies.AsPtrList(), limit))
                    return;
                if (RemoveNonvisibleSectorModels_409e50(gRepeatSectors[(y & 0xf) * 0x10 + (x & 0xf)].lists[2].AsPtrList(), limit))
                    return;
            }
        if (RemoveLoadedTxds_40e4c0(limit))
            return;
        IncrementScanCode();
        for (int x = start; x != end; x -= step)
            for (int y = y0; y <= y1; y++) {
                if (RemoveUnusedSectorModels_409db0(&gSectors[Clamp119_40e9(x) + Clamp119_40e9(y) * 120].buildings, limit))
                    return;
                if (RemoveUnusedSectorModels_409db0(gSectors[Clamp119_40e9(x) + Clamp119_40e9(y) * 120].dummies.AsPtrList(), limit))
                    return;
                if (RemoveUnusedSectorModels_409db0(gRepeatSectors[(y & 0xf) * 0x10 + (x & 0xf)].lists[2].AsPtrList(), limit))
                    return;
            }
    }
    while (gMemoryUsed >= limit)
        if (!Func_40e1a0(0))
            return;
}

// Small out-of-line accessors recovered from retail; original owning type is unestablished.
extern float gEvictBigScale; // 0x940134
// 0x407540
float Func_407540() { return gEvictBigScale; }


// Retail leaf entries return incoming ECX without accessing storage. The owning
// types are unestablished; fastcall adapters preserve the observed x86 ABI.
// 0x4073d0
void* __fastcall Func_4073d0(void* self) { return self; }

// 0x408470
void* __fastcall Func_408470(void* self) { return self; }
