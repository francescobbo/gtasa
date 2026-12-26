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
#include "Streaming.h"
#include "TxdStore.h"
#include "CdStream.h"
#include "IplStore.h"
#include "ClumpStream.h"
#include "MiscHelpers.h"
#include "ModelFileLoad.h"
#include "LoadingScreen.h"
#include "Radar.h"
#include "CarCtrl.h"
#include "TheScripts.h"
#include "World.h"
#include "Hash.h"
#include "Clock.h"
#include "FindPlayer.h"
#include "Stats.h"
#include "PopCycleGroups.h"
#include "PedPopulation.h"
#include "GangWars.h"
#include "Pad.h"
#include "Pickups.h"
#include "RenderList.h"
// Extern declarations and function prototypes of this unit.
class CTimeInfo;


static void SetModelIsDeletableInline(int id);
static void SetModelTxdIsDeletableInline(int model);

// Ownership inferred from monotone .bss order between surrounding globals.
int gGroupCursor[18]; // 0x95c7a0 next model per group kind
CImgSlot gImgs[8]; // 0x95c4d0
CStreamingChannel gChannels[2]; // 0x95c650
CStreamingInfo gStreamingInfo[26316]; // 0x95c8a0
int gMemoryAvailable = 0x186a000; // 0x914074 (= 25600000)
CStreamingInfo* gRequestedListTail; // 0x95c83c
CStreamingInfo* gRequestedListHead; // 0x95c840
char* gStreamingBuffers[2]; // 0x95c890
int gMemoryUsed; // 0x95c898
CStreamingInfo* gStreamingInfoBase; // 0x9dd090
int gTimeBeforeChangeVehicles; // 0x9dd09c
bool gLoadingBigModel; // 0x95c4cc
char gLoadingPriority; // 0xc07783 (IsVeryBusy, the renderer's request pass)
int gMedicList[4] = {-1, 274, 276, 275}; // 0x9140b8 4 entries: loop bound 4 at 0x40a780 (index 0 is -1)
int gZonesCurrLevel; // 0xc3099c (GetLevelFromPosition of the player)
int gAmbulanceList[4] = {-1, 416, 416, 416}; // 0x9140a8 4 entries: loop bound 4 at 0x40a780
int gFiremanList[4] = {-1, 277, 279, 278}; // 0x9140d8 4 entries: loop bound 4 at 0x40ac30
int gFireEngineList[4] = {-1, 407, 407, 407}; // 0x9140c8 4 entries: loop bound 4 at 0x40ac30

// Unit 0x4071e0-0x40ff50 (split from Core/Rect.cpp; start: low objmap boundary): model streaming (streaming
// info, image list, requests, channels, load scene).
// HANDLE table indexed by (file id >> 24) (0x406980); entries are closed with CloseHandle.
// Streaming state set up by 0x406c40 (names from usage).

// population model groups: counts at 0xc9bfd0, 23 model ids each at 0xc9c090

int gChannelError; // 0x95c780
int gNumRequests; // 0x95c89c
bool gbForceLayerRead; // 0x9dd0a0
int gForceLayerToReadLayer; // 0x9dd0a4
char gPopulationEnabled = 1; // 0x91407c
int gGta3ImgSlot; // 0x95c4a0 GTA3.IMG slot
int gGtaIntImgSlot; // 0x95c49c GTA_INT.IMG slot
int gCopCarList[5] = {599, 596, 597, 598, 523}; // 0x914080
int gCopList[5] = {283, 280, 281, 282, 284}; // 0x914094
bool gGenerateCopsOnBikes; // 0x9dd09a
char gDisableCopsOnBikes; // 0x9dd09b
int gCabDriverList[6] = {262, 261, 220, 234, 182, 206}; // 0x9140e8
CIdList gSpecialCars; // 0xc9bcf0
CIdList gAppropriateCars; // 0xc9bd50
CIdList gInappropriateCars; // 0xc9bd20
CIdList gLoadedVehicles; // 0x95c80c
int gPedModelSlots[8]; // 0x95c7e8
CStreamingInfo* gLoadedList; // 0x95c848 head of the loaded list
int gNumPriorityRequests; // 0x95c78c
// Ownership inferred from monotone .bss order between Streaming-owned globals.
CDirectory* gExtraObjectsDir;           // 0x95c4c8
bool gEnableRequestListPurge;                 // 0x95c4cf
int gOldSectorX;              // 0x95c784
int gOldSectorY;              // 0x95c788
int gLastCullZone;              // 0x95c790
int gMaxEntrySize;             // 0x95c88c
int gIsInitialised;              // 0x9dd094
int gNumPedModels; // 0x95c79c
char gCutsceneProcessing; // 0xbd6f3e (Initialise's store order)
CLinkList<CEntity*> gRwObjectInstances; // 0x9dd0b8 entities with a RW object
CLinkNode<CEntity*>* gCurrentRenderLink; // 0x95c498
bool gBoatsNeeded; // 0x9dd098
int gPedTypeGroups[45] = {42, 42, 42, 43, 43, 43, 44, 44, 44, 45, 45, 45, 46, 46, 46, 47, 47, 47, 48, 48, 48, 49, 49, 49, 50, 50, 50, 51, 51, 51, 52, 52, 52, 53, 53, 53, 54, 54, 54, 55, 55, 55, 56, 56, 56}; // 0x945d98 3 per entry
short gGangPedsLoaded; // 0x95c798 gang bit mask
short gGangCarsLoaded; // 0x95c794 gang bit mask
int CurrentGangMemberToLoad; // 0x9dd0b0
int gCurrentZoneType; // 0x95c808
int timeBeforeNextLoad; // 0x9dd0a8
int timeBeforeNextGangLoad; // 0x9dd0ac
bool gStreamHarvesterModelsThisFrame; // 0x95c4ce (set by ProcessHarvester, requests the body-part models)
bool gHarvesterModelsRequested; // 0x95c4cd
// the four model ids at 0x93ff6c, +4, +8, +c: 16-bit words at 4-byte steps (asm: movzx word ptr; the writer
// is GetModelId_4cfa50, a 16-bit store). Same names as FileLoader.cpp.
unsigned short MI_HARVESTERBODYPART1 = 65535; // 0x93ff6c FileLoader string "kmb_deadarm"
unsigned short MI_HARVESTERBODYPART2 = 65535; // 0x93ff70 FileLoader string "kmb_deadleg"
unsigned short MI_HARVESTERBODYPART3 = 65535; // 0x93ff74 FileLoader string "kmb_deadhead"
unsigned short MI_HARVESTERBODYPART4 = 65535; // 0x93ff78 FileLoader string "kmb_deadtorso"
char gIplLoadingDisabled; // 0x95c796
char gLoadingScene; // 0x9dd099
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_Streaming1 = 0.0004f; // 0x91406c
// 0x898fc0 target: ??__EgGameAccelerationConstX10_Streaming1@@YAXXZ
float gGameAccelerationConstX10_Streaming1 = gGameAccelerationConst_Streaming1 * 10.0; // 0x95bbc4
float gGameAccelerationConst_Streaming2 = 0.0004f; // 0x91410c
// 0x898fe0 target: ??__EgGameAccelerationConstX10_Streaming2@@YAXXZ
float gGameAccelerationConstX10_Streaming2 = gGameAccelerationConst_Streaming2 * 10.0; // 0x9dd0b4
CStreamingInfo* gLoadedListTail; // 0x95c844
int gImgLastPos; // 0x95c84c index of the image last read from
unsigned gImgSize; // 0x95c850
unsigned gImgPositions[6]; // 0x95c874 current read position per image (-1 unused)
int gDvdDualLayer; // 0xbfee40
unsigned gDvdLayerStart; // 0xbfee44
char gMemoryRwStream[36]; // 0x95c4a4 the memory RwStream
int gDesiredNumVehiclesLoaded = 12; // 0x914078

// 0x407200
char CStreamingRequestTable::GetEntryFirstByte(int index) { return field_4[index].field_0; }

// 0x407220
void CStreamingInfo::SetStatus(char status) { loadState = status; }

// 0x407240
void CStreamingInfo::ClearFlag(char flag) { flags &= ~flag; }

// 0x407250
void CStreamingInfo::SetFlag(char flag) { flags |= flag; }

// 0x407260
int CStreamingInfo::GetFlags(int mask) { return flags & mask; }

// 0x407280
void CStreamingInfo::SetNextModelOnCd(short nextModel) { nextOnCd = nextModel; }

// 0x407290
void CStreamingInfo::SetCdImage(char image) { img = image; }

// 0x4072a0 target: ?RequestTxd@@YAXHH@Z
__declspec(noinline) void RequestTxd(int slot, int flags) { RequestModel(slot + 20000, flags); }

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
void CBaseModelInfo::SetBit9(int on) {
    if (on) {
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
CPtrNode** GetRepeatSector(int x, int y) {
    return (CPtrNode**)gRepeatSectors[(y & 15) * 16 + (x & 15)].lists;
}

// 0x407480
CPtrNode** GetLodSector(int x, int y) {
    return &gLodLists[y * 30 + x].head;
}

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

// setter (gLoadingPriority, read by IsVeryBusy)
// 0x407530
void SetLoadingPriority(char priority) { gLoadingPriority = priority; }

// 0x4075b0
// The original stores a dword at +0x3c + 4*index, spanning the type and wheel fields.
void CVehicleModelInfo::SetTypeAndWheelWord(int index, int value) { m_typeAndWheelWords[index] = value; }

// 0x4075d0
char GetCheatActive(int id) { return gCheatActive[id]; }

// any of the special car-group cheats (forced car groups of IsCarModelNeededInCurrentZone) active
// 0x4075e0
bool AnySpecialCarFlag() {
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

// unlinks this entry from its list
// 0x4076c0
void CStreamingInfo::RemoveFromList() {
    gStreamingInfoBase[next].prev = prev;
    gStreamingInfoBase[prev].next = next;
    next = -1;
    prev = -1;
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

// 0x4078a0
int IsVeryBusy() { // Loading priority or more than 5 requests
    if (!gLoadingPriority && gNumRequests <= 5)
        return 0;
    return 1;
}

// a read failed: shows CDERROR and retries the channel until it loads
// 0x4078c0
void RetryLoadFile(int ch) {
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
                    if (ProcessLoadingChannel(ch)) {
                        if (gChannels[ch].state == 2)
                            ProcessLoadingChannel(ch);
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

static CStreamingInfo* GetNextInList(CStreamingInfo* info) {
    return info->next == -1 ? 0 : &gStreamingInfoBase[info->next];
}
static CStreamingInfo* GetPrevInList(CStreamingInfo* info) {
    return info->prev == -1 ? 0 : &gStreamingInfoBase[info->prev];
}
// 0x4079d0
void InstanceLoadedModelsInSectorList(CPtrList* list) {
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

// 0x407cb0
void ForceLayerToRead(int layer) {
    gbForceLayerRead = 1;
    gForceLayerToReadLayer = layer;
}

// 0x407cd0
void SetPopulationEnabled(char on) { gPopulationEnabled = on; }

// Clear the selected flags for every streaming entry.
// 0x407ce0
void ClearStreamingFlags(unsigned char mask) {
    for (int i = 0; i < 26316; i++)
        gStreamingInfo[i].flags &= ~mask;
}

// 0x407d60
void UpdateMemoryUsed() {}

// does a requested (or channel-loading) model use this anim block?
// 0x407d70
bool AreAnimsUsedByRequestedModels(int block) {
    for (CStreamingInfo* s = GetNextInList(gRequestedListHead); s != gRequestedListTail;
         s = GetNextInList(s)) {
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

// Empty, cutscene callers
// 0x407e80
void ImGonnaUseStreamingMemory() {}

// Empty, cutscene callers
// 0x407e90
void IHaveUsedStreamingMemory() {}

static int AddImageInline(const char* name) {
    for (int i = 0; i < 8; i++)
        if (!gImgs[i].name[0]) {
            strcpy(gImgs[i].name, name);
            gImgs[i].handle = OpenFileSlot(name, 0);
            gImgs[i].used = 1;
            return i;
        }
    return 0;
}
// a loaded cop ped model: the current level's, else the first loaded of the first 4; -1 if none
// 0x407ea0
int GetLoadedCopPed() {
    int m = gCopList[gZonesCurrLevel];
    if (gStreamingInfo[m].loadState == 1)
        return m;
    for (int i = 0; i < 4; i++)
        if (gStreamingInfo[gCopList[i]].loadState == 1)
            return gCopList[i];
    return -1;
}

// a cop car model whose car and cop ped are loaded: the 5th pair first (when allowed), then the current
// level's, then any of the first 5 (4 without the 5th); -1 if none
// 0x407ef0
int GetLoadedCopCar(int noFifth) {
    int lvl = gZonesCurrLevel;
    if (gGenerateCopsOnBikes && !noFifth && gStreamingInfo[gCopList[4]].loadState == 1 && gStreamingInfo[gCopCarList[4]].loadState == 1)
        return gCopCarList[4];
    int car = gCopCarList[lvl];
    if (gStreamingInfo[gCopList[lvl]].loadState == 1 && gStreamingInfo[car].loadState == 1)
        return car;
    int n = 5;
    if (noFifth)
        n = 4;
    for (int i = 0; i < n; i++)
        if (gStreamingInfo[gCopList[i]].loadState == 1 && gStreamingInfo[gCopCarList[i]].loadState == 1)
            return gCopCarList[i];
    return -1;
}

// 0x407fb0
void DisableCopBikes(char disable) { gDisableCopsOnBikes = disable; }

// 0x407fc0
int GetDefaultMedicModel() { return gMedicList[gZonesCurrLevel]; }

// 0x407fd0
int GetDefaultAmbulanceModel() { return gAmbulanceList[gZonesCurrLevel]; }

// 0x407fe0
int GetDefaultFiremanModel() { return gFiremanList[gZonesCurrLevel]; }

// 0x408000
int GetDefaultCabDriverModel() {
    static int lastCabbie; // 0x9dd0ec
    int index = lastCabbie;
    int model = gCabDriverList[index];
    if (gStreamingInfo[model].loadState)
        return model;

    int level = gZonesCurrLevel;
    if (level) {
        float randomFraction = (float)((rand() & 0xffff) * (1.0 / 32768.0));
        index = level * 2 - (int)(randomFraction * -2.0) - 2;
        lastCabbie = index;
    }
    return gCabDriverList[index];
}

// cars the current zone may spawn: forced groups by the special flags, else any car group with a
// weight now (0..17), or a gang group of the zone (18..27)
// 0x408070
int GetDefaultFireEngineModel() { return gFireEngineList[gZonesCurrLevel]; }

// 0x408080
bool IsCarModelNeededInCurrentZone(unsigned model) {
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
        return IsModelInGroup(3, model);
    if (gCheatActive[46])
        return IsModelInGroup(0x1e, model);
    if (gCheatActive[47])
        return IsModelInGroup(0x1f, model);
    if (gCheatActive[44])
        return IsModelInGroup(0x20, model);
    if (gCheatActive[70])
        return IsModelInGroup(0x21, model);
    int groupSet = gPopCycleCurrentTimeIndex;
    int groupIndex = gPopCycleCurrentTimeOfWeek + groupSet * 2;
    unsigned char zoneType = zone->m_popFlags;
    int g = 0;
    unsigned char* w = gPedGroupChances + ((zoneType & 0x1f) + groupIndex * 0x14) * 0x12;
    for (; g < 0x12; g++, w++)
        if (*w > 0 && IsModelInGroup(g, model))
            return true;
    for (g = 0; g < 10; ++g) {
        if (zone->GangStrength[g] > 0 && IsModelInGroup(g + 18, model))
            return true;
    }
    return false;
}

// special character slot loaded
// 0x4081e0
bool IsSpecialModelLoaded(int slot) { return gStreamingInfo[290 + slot].loadState == 1; }

// 0x408200
void LoadInitialVehicles() {}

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
int IsModelLoadedAndListed(int id) {
    if (gStreamingInfo[id].loadState == 1 && (gStreamingInfo[id].next >= 0 || gStreamingInfo[id].prev >= 0))
        return 1;
    return 0;
}

// a loaded vehicle model goes into the car lists it belongs to
// 0x408300
bool AddToLoadedVehiclesList(int model) {
    ((CVehicleModelInfo*)gModelInfos[model])->field_50 = 0;
    CIdList* l;
    for (int i = 0; i < gPedGroupCounts[29]; i++)
        if (gCarGroupModels[29][i] == (unsigned)model) {
            l = &gSpecialCars;
            goto add;
        }
    l = IsCarModelNeededInCurrentZone(model) ? &gAppropriateCars : &gInappropriateCars;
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

// (sic): no references, neither flag 2 nor 4, loaded
// 0x4083b0
int CarIsCandateForRemoval(int model) {
    if (!gModelInfos[model]->m_nRefCount) {
        if (!(gStreamingInfo[model].flags & 6) && gStreamingInfo[model].loadState == 1) {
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

// the collision model of a model info
// 0x408640
CColModel* GetModelColModel(int model) { return gModelInfos[model]->m_pColModel; }

// 0x408660
bool IsTxdSlotOccupied(int slot) {
    CTxdDef* entry = gTxdPool->flags[slot].free ? 0 : &gTxdPool->objects[slot];
    return entry != 0;
}

// 0x4086a0
void* GetTxdOfSlot(int slot) {
    CTxdDef* s = gTxdPool->flags[slot].free ? 0 : &gTxdPool->objects[slot];
    return s->txd;
}

// clears the image list and opens MODELS\GTA3.IMG and MODELS\GTA_INT.IMG
// 0x408720
void InitImageList() {
    for (int i = 0; i < 8; i++) {
        gImgs[i].name[0] = 0;
        gImgs[i].handle = 0;
    }
    gGta3ImgSlot = AddImageInline("MODELS\\GTA3.IMG");
    gGtaIntImgSlot = AddImageInline("MODELS\\GTA_INT.IMG");
}

template <class Node>
static void InstanceNodes(Node* n) {
    for (; n; n = n->next) {
        CEntity* e = (CEntity*)n->item;
        if ((e->m_areaCode == gCurrArea || e->m_areaCode == 0xd) && !e->m_rwObject)
            e->CreateRwObject();
    }
}

// Frees the streaming buffer and the extra-object directory.
// 0x408850
void ShutdownStreaming() {
    RwFreeAlign(gStreamingBuffers[0]);
    gMaxEntrySize = 0;
    delete gExtraObjectsDir;
}

// rw objects for the loaded entities of this area in the streaming square around pos
// 0x408890
void InstanceLoadedModels(float* pos) {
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
            InstanceNodes(gSectors[s].buildings.head);
            InstanceNodes(gRepeatSectors[(i & 0xf) + (j & 0xf) * 0x10].lists[2].first);
            InstanceNodes(gSectors[s].dummies.first);
        }
}

// requests a model id (model, txd, col, ipl, ...): flag 0x10 = priority; a not-loaded one goes on the
// requested list with its txd / anim block, a loaded one moves to the front of the loaded list
static inline void ClearModelFlags(CStreamingInfo* s) { s->flags = 0; }
static inline bool IsInList(CStreamingInfo* s) { return s->next != -1; }
static inline void RemoveModelFromList(CStreamingInfo* s) {
    gStreamingInfoBase[s->next].prev = s->prev;
    gStreamingInfoBase[s->prev].next = s->next;
    s->next = -1;
    s->prev = -1;
}
// 0x408b00
void RequestModel(int id, int flags) {
    if (gStreamingInfo[id].loadState == 2) {
        if ((flags & 0x10) && !gStreamingInfo[id].GetFlags(0x10)) {
            gNumPriorityRequests++;
            gStreamingInfo[id].SetFlag(0x10);
        }
    } else if (gStreamingInfo[id].loadState != 0)
        flags &= ~0x10;
    gStreamingInfo[id].SetFlag((char)flags);
    if (gStreamingInfo[id].loadState == 1) {
        if (!IsInList(&gStreamingInfo[id]))
            return;
        RemoveModelFromList(&gStreamingInfo[id]);
        if (id >= 20000 || (gModelInfos[id]->GetModelType() != 7 &&
                             gModelInfos[id]->GetModelType() != 6)) {
            if (!gStreamingInfo[id].GetFlags(6))
                gStreamingInfo[id].AddToList(gLoadedList);
        }
        return;
    }
    if (gStreamingInfo[id].loadState == 3)
        return;
    if (gStreamingInfo[id].loadState == 2)
        return;
    if (gStreamingInfo[id].loadState == 4)
        return;
    if (gStreamingInfo[id].loadState == 0) {
        if (id < 20000) {
            CBaseModelInfo* m = gModelInfos[id];
            RequestTxd(m->m_nTxdIndex, flags);
            int anim = m->GetAnimFileIndex();
            if (anim != -1)
                RequestAnim(anim, 8);
        } else if (id < 25000) {
            int parent = GetTxdParent(id - 20000);
            if (parent != -1)
                RequestTxd(parent, flags);
        }
        gStreamingInfo[id].AddToList(gRequestedListHead);
        gNumRequests++;
        if (flags & 0x10)
            gNumPriorityRequests++;
    }
    ClearModelFlags(&gStreamingInfo[id]);
    gStreamingInfo[id].SetFlag((char)flags);
    gStreamingInfo[id].SetStatus(2);
}

// unloads a model id (whatever it is), takes it off the lists and channels
// RemoveModel is taken by a comment
// 0x408cd0 target: ?StreamingRemoveModel@@YAXH@Z
__declspec(noinline) void StreamingRemoveModel(int id) {
    if (gStreamingInfo[id].loadState == 0)
        return;
    if (gStreamingInfo[id].loadState == 1) {
        if (id < 20000) {
            CBaseModelInfo* m = gModelInfos[id];
            m->DeleteRwObject();
            if (m->GetModelType() == 7) {
                for (int i = 0; i < 8; i++) {
                    if (gPedModelSlots[i] == id) {
                        gPedModelSlots[i] = -1;
                        gNumPedModels--;
                    }
                }
            }
            if (m->GetModelType() == 6)
                RemoveCarModel(id);
        } else if (id < 25000)
            RemoveTxd(id - 20000);
        else if (id < 25255)
            RemoveCol(id - 25000);
        else if (id < 25511)
            RemoveIpl(id - 25255);
        else if (id < 25575)
            gPaths.UnLoadNodes(id - 25511);
        else if (id < 25755)
            RemoveAnimBlock(id - 25575);
        else if (id < 26230) {
        } else
            gStreamedScripts.Remove(id - 26230);
        gMemoryUsed -= gStreamingInfo[id].cdSize * 0x800;
    }
    if (gStreamingInfo[id].next != -1) {
        if (gStreamingInfo[id].loadState == 2) {
            gNumRequests--;
            if (gStreamingInfo[id].flags & 0x10) {
                gStreamingInfo[id].ClearFlag(0x10);
                gNumPriorityRequests--;
            }
        }
        gStreamingInfoBase[gStreamingInfo[id].next].prev = gStreamingInfo[id].prev;
        gStreamingInfoBase[gStreamingInfo[id].prev].next = gStreamingInfo[id].next;
        gStreamingInfo[id].next = -1;
        gStreamingInfo[id].prev = -1;
    } else if (gStreamingInfo[id].loadState == 3) {
        for (int i = 0; i < 16; i++) {
            if (gChannels[0].modelIds[i] == id)
                gChannels[0].modelIds[i] = -1;
            if (gChannels[1].modelIds[i] == id)
                gChannels[1].modelIds[i] = -1;
        }
    }
    if (gStreamingInfo[id].loadState == 4) {
        if (id < 20000)
            RpClumpGtaCancelStream();
        else if (id < 25000)
            RemoveTxd(id - 20000);
        else if (id < 25255)
            RemoveCol(id - 25000);
        else if (id < 25511)
            RemoveIpl(id - 25255);
        // the script test twice only to match: `id >= 25575 && id < 25755` becomes one unsigned range
        // check; the original tests 25575, then 25755, and sends id < 25575 on to the script test
        else if (id >= 25575) {
            if (id < 25755)
                RemoveAnimBlock(id - 25575);
            else if (id >= 26230)
                gStreamedScripts.Remove(id - 26230);
        } else if (id >= 26230)
            gStreamedScripts.Remove(id - 26230);
    }
    gStreamingInfo[id].SetStatus(0);
}

// 0x40d380
void RemoveTxdAndModels(int slot) { StreamingRemoveModel(slot + 20000); }

// 0x40d3a0
void RemoveAnimations(int block) { StreamingRemoveModel(block + 25575); }

// 0x40d3c0
void RemoveScript(int script) { StreamingRemoveModel(script + 26230); }

// 0x95c93c = gStreamingInfo[7].loadState: used through the array (one name, no alias assumption)
// 0x409010
void RequestVehicleUpgrade(int id, int flags) {
    RequestModel(id, flags);
    int linked = gUpgradeLinks.FindOtherUpgrade(id);
    if (linked != -1)
        RequestModel(linked, flags);
}

// the second half of a model too big for one channel buffer (load state 4)
// 0x409050
bool FinishLoadingLargeFile(char* buf, int id) {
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
            ok = AddToLoadedVehiclesList(id);
        m->RemoveRef();
        RemoveTxdRef(txd);
        if (m->GetAnimFileIndex() != -1)
            CAnimManager::RemoveAnimBlockRefWithoutDelete(m->GetAnimFileIndex());
    } else if (id < 25000) {
        AddTxdRef(id - 20000);
        ok = FinishLoadTxd(id - 20000, (char*)st);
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
int GetNextFileOnCd(unsigned pos, bool onlyPriority) {
    unsigned best = 0xffffffff, lowest = 0xffffffff;
    int bestId = -1, lowestId = -1;
    CStreamingInfo* s = GetNextInList(gRequestedListHead);
    if (s != gRequestedListTail) {
        do {
            int id = (int)(s - gStreamingInfoBase);
            CStreamingInfo* nx = GetNextInList(s);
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
                    int parent = GetTxdParent(id - 20000);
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
        return GetNextFileOnCd(pos, false);
    }
    return lowestId;
}

template <class Node>
static void DeleteRwObjectsInNodes(Node* n) {
    while (n) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (!(e->m_flags & 0x2400))
            e->DeleteRwObject();
    }
}
// every streamed entity of the world drops its rw object (not flagged 0x2400: kept / big buildings)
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
            DeleteRwObjectsInNodes(gSectors[cy + cx * 120].buildings.head);
            DeleteRwObjectsInNodes(gRepeatSectors[(x & 0xf) * 0x10 + (y & 0xf)].lists[2].first);
            DeleteRwObjectsInNodes(gSectors[cy + cx * 120].dummies.first);
        }
}
// requests the models of dummies flagged 0x100 that are in range of pos
// 0x4097e0
void RequestBigBuildings(float* pos) {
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
    CLinkNode<CEntity*>* n = gRwObjectInstances.freeHead.next;
    if (n != &gRwObjectInstances.freeTail) {
        n->data = e;
        n->Remove();
        gRwObjectInstances.usedHead.InsertAfter(n);
        return n;
    }
    CLinkNode<CEntity*>* l = gRwObjectInstances.usedTail.prev;
    for (; l != &gRwObjectInstances.usedHead; l = l->prev) {
        CEntity* o = l->data;
        if (!(o->m_flags & 0x2400)) {
            o->DeleteRwObject();
            return gRwObjectInstances.Insert(e);
        }
    }
    return gRwObjectInstances.Insert(e);
}

// 0x409af0
void StartRenderEntities() { gCurrentRenderLink = &gRwObjectInstances.usedHead; }

// the node moves in front of the cursor and becomes the cursor
// 0x409b00
void RenderEntity(CLinkNode<CEntity*>* link) {
    CLinkNode<CEntity*>* c;
    if (link && link != (c = gCurrentRenderLink)) {
        link->Remove();
        c->InsertAfter(link);
        gCurrentRenderLink = link;
    }
}

// the node goes back to the free list (the cursor steps past it first)
// 0x409b50
void RemoveEntity(CLinkNode<CEntity*>* link) {
    if (link) {
        if (link == gCurrentRenderLink)
            gCurrentRenderLink = gCurrentRenderLink->prev;
        link->Remove();
        gRwObjectInstances.freeHead.InsertAfter(link);
    }
}

// 0x409db0
bool RemoveUnusedSectorModels(CPtrList* list, int limit) {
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
bool RemoveNonvisibleSectorModels(CPtrList* list, int limit) {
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

static __forceinline int GetTxdParentInline(int slot) {
    CTxdDef* d = gTxdPool->flags[slot].free ? 0 : &gTxdPool->objects[slot];
    return d->parent;
}

// is the txd still needed by a requested (or channel-loading) model or txd?
// 0x409ef0
bool IsTxdUsedByRequests(int txd) {
    for (CStreamingInfo* s = GetNextInList(gRequestedListHead); s != gRequestedListTail;
         s = GetNextInList(s)) {
        int id = (int)(s - gStreamingInfo);
        if (id < 20000) {
            if (gModelInfos[id]->m_nTxdIndex == txd)
                return true;
        } else if (id < 25000) {
            if (GetTxdParentInline(id - 20000) == txd)
                return true;
        }
    }
    for (int i = 0; i < 16; i++) {
        int id = gChannels[0].modelIds[i];
        if (id != -1) {
            if (id < 20000) {
                if (gModelInfos[id]->m_nTxdIndex == txd)
                    return true;
            } else if ((unsigned)(i - 20000) <= 4999) { // sic: the original compares the loop index, not the id
                if (GetTxdParentInline(id - 20000) == txd)
                    return true;
            }
        }
        id = gChannels[1].modelIds[i];
        if (id != -1) {
            if (id < 20000) {
                if (gModelInfos[id]->m_nTxdIndex == txd)
                    return true;
            } else if ((unsigned)(i - 20000) <= 4999) {
                if (GetTxdParent(id - 20000) == txd)
                    return true;
            }
        }
    }
    return false;
}

// the model may be removed again: off the "keep" flag (2); already loaded ones go back on the
// loaded list, others are removed unless still wanted (8)
// CStreamingInfo::ClearFlag inline (out of line at 0x407240): the pointer form makes the compiler
// finish the index * 20 first and keep the flags in dl (0x40a060)
static inline void ClearModelFlag(CStreamingInfo* s, unsigned char f) { s->flags &= ~f; }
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
    for (int i = 0; i < 1000; i++) { // only the first 1000 slots (0xb12818..0xb137b8, unrolled by 5 at 0x40a325)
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
void LoadInitialWeapons() {
    RequestModel(0x15a, 2);
    RequestModel(0x14e, 2);
    RequestModel(0x159, 2);
}

// keeps the cop ped and car of the level loaded (with wanted level <= 2 the level switches to the
// country-cop set 4 now and then), the other levels' ones may go
// SetModelIsDeletable as the original inlines it in StreamCopModels (streaming index id)
static __forceinline void SetTxdIsDeletableInline(int id) {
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
void StreamCopModels(int level) {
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
    if (gStreamingInfo[gCopList[level]].loadState == 1 &&
        gStreamingInfo[gCopCarList[level]].loadState == 1) {
        for (int i = 0; i < 4; i++) {
            if (i != level) {
                if (level != 4) {
                    SetModelIsDeletable(gCopList[i]);
                    SetModelTxdIsDeletable(gCopList[i]);
                }
                SetModelIsDeletable(gCopCarList[i]);
                SetTxdIsDeletableInline(gModelInfos[gCopCarList[i]]->m_nTxdIndex + 20000);
            }
        }
    }
    RequestModel(gCopList[level], 2);
    RequestModel(gCopCarList[level], 2);
}

// an entity of a sector list wanted now (not yet loaded, streamed, this area, visible at this hour)
static __forceinline CBaseModelInfo* GetWantedModel(CEntity* e) {
    if (e->m_ScanCode == gScanCode)
        return 0;
    e->m_ScanCode = gScanCode;
    if (gStreamingInfo[e->m_modelIndex].loadState == 1)
        return 0;
    unsigned f = e->m_flags;
    if ((f & 0x400) || (e->m_areaCode != gCurrArea && e->m_areaCode != 0xd) || (f & 0x80000) || !((char)f < 0))
        return 0;
    CBaseModelInfo* mi = gModelInfos[e->m_modelIndex];
    CTimeInfo* t = mi->GetTimeInfo();
    if (t && !GetIsTimeInRange(t->GetTimeOn(), t->GetTimeOff()))
        return 0;
    return mi;
}
static inline float SectorMin(float v1, float v2) {
    if (v1 < v2)
        return v1;
    else
        return v2;
}
static void RequestEntityModel(CEntity* e, CBaseModelInfo* mi, int flags) {
    if (mi->m_pRwObject && !(intptr_t)e->m_rwObject)
        e->CreateRwObject();
    RequestModel(e->m_modelIndex, flags);
}
// population peds: a zone type change replaces the 8 slots (at least 4 new models); else every 300 calls
// one unused slot gets a new model. Every 551 calls each loaded gang cycles to its next two ped models.
// 0x40b0e0
void StreamZonePeds(CVector*) { // the caller passes the player position (0x40f9f9)
    CZoneInfo* zone = gCurrentZoneInfo;
    if (!zone || AnySpecialCarFlag())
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
        timeBeforeNextLoad = 300 - 1;
    } else if (timeBeforeNextLoad >= 0)
        timeBeforeNextLoad--;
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
                timeBeforeNextLoad = 300;
            }
        }
    }
    if (timeBeforeNextGangLoad >= 0) {
        timeBeforeNextGangLoad--;
        return;
    }
    int o = CurrentGangMemberToLoad;
    int n = (o + 1) % 21;
    timeBeforeNextGangLoad = 550;
    CurrentGangMemberToLoad = n;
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
    if (m == gGangPedsLoaded && m == gGangCarsLoaded)
        return;
    unsigned bit = 1;
    for (int i = 0; i < 10; i++, bit = (bit << 1) | (bit >> 31)) {
        int g = gPedTypeGroups[i * 3];
        if ((bit & mask) && !(bit & gGangPedsLoaded)) {
            RequestModel(gPedGroupModels[g][CurrentGangMemberToLoad % gGroupCounts[g]], 8);
            RequestModel(gPedGroupModels[g][(CurrentGangMemberToLoad + 1) % gGroupCounts[g]], 8);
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
        if ((bit & m) && !(bit & gGangCarsLoaded)) {
            int car = gCarGroupModels[18 + i][rand() % (gPedGroupCounts + 18)[i]];
            if (gStreamingInfo[car].loadState != 1)
                RequestModel(car, 8);
        } else if (!(bit & m) && (bit & gGangCarsLoaded)) {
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
    gGangCarsLoaded = (short)m;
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
        if (IsCarModelNeededInCurrentZone(m))
            gAppropriateCars.Add(m);
        else
            gInappropriateCars.Add(m);
    }
    for (int i = 0; i < inappropriate.CountMembers(); i++) {
        int m = inappropriate.Get(i);
        if (IsCarModelNeededInCurrentZone(m))
            gAppropriateCars.Add(m);
        else
            gInappropriateCars.Add(m);
    }
}

// the loaded population and gang ped models are made deletable, model 7 is requested
// 0x40be70
void RemoveAllPedModels() {
    for (int* p = gPedModelSlots; p < gPedModelSlots + 8; p++)
        if (*p >= 0) {
            SetModelIsDeletableInline(*p);
            SetModelTxdIsDeletableInline(*p);
            *p = -1;
        }
    gNumPedModels = 0;
    RequestModel(7, 2);
    for (int* g = gPedTypeGroups; g < gPedTypeGroups + 30; g += 3)
        for (int k = 0; k < 5; k++)
            if (gPedGroupModels[*g][k] != 2000) {
                SetModelIsDeletableInline(gPedGroupModels[*g][k]);
                SetModelTxdIsDeletableInline(gPedGroupModels[*g][k]);
            }
    gCurrentZoneType = -1;
    gGangPedsLoaded = 0;
    gGangCarsLoaded = 0;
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

// 0x40c460
void LoadZoneVehicle(float* pos) {
    if (gCurrentZoneInfo) {
        GetZoneInfo(pos, 0);
        int model = ChooseCarModelFromGroup(ChooseCarGroup());
        if (model >= 0)
            RequestModel(model, 8);
    }
}

// requests one more car model the current zone may spawn (forced groups first; 0x1a4 / 0x1b6 alternate)
// 0x40c4a0
void StreamOneNewCar() {
    static int LastLoadedTaxi; // 0x9dd0f0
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
            if (LastLoadedTaxi == 0x1a4) {
                if (IsCarModelNeededInCurrentZone(0x1b6)) {
                    id = 0x1b6;
                    goto store_alt;
                }
                if (IsCarModelNeededInCurrentZone(0x1a4)) {
                    id = 0x1a4;
                    goto store_alt;
                }
            } else {
                if (IsCarModelNeededInCurrentZone(0x1a4)) {
                    id = 0x1a4;
                    goto store_alt;
                }
                if (IsCarModelNeededInCurrentZone(0x1b6)) {
                    id = 0x1b6;
                    goto store_alt;
                }
            }
            goto after_alt;
        store_alt:
            LastLoadedTaxi = id;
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
void StreamVehiclesAndPeds_Always(CVector* posn) {
    static int LoadCarPopType; // 0x9dd0f4
    if (IsPlayerVehicleFast())
        return;
    if (!(CTimer::m_FrameCounter & 0x3f) && gAppropriateCars.CountMembers() < 3)
        StreamOneNewCar();
    StreamGangs(posn);
    if (gCurrentZoneInfo && (gCurrentZoneInfo->m_popFlags & 0x1f) != LoadCarPopType) {
        ResortCarLists();
        LoadCarPopType = gCurrentZoneInfo->m_popFlags & 0x1f;
    }
}

// 0x95ea0c / 0x95eef8 / 0x95ea84 / 0x95ea70 = gStreamingInfo[427 / 490 / 433 / 432].loadState (one name)
// models that depend on the wanted level (0x1ab/0x11d, 0x1ea/0x11e, 0x1b0/0x1b1/0x11f, 0x1f1/0x1e8), one model
// of group 0x945e10 chosen by zone flags, more cars when few are loaded, and the four models of 0x93ff6c
// 0x40c670
void StreamVehiclesAndPeds() {
    static int timeBeforeNextLoad; // 0x9dd0f8
    StreamCopModels(gZonesCurrLevel);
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
    if (gPopCycleNumDealersPeds > 0.03f) {
        if (gWeatherRegion == 2)
            want = 3;
        else if (gCurrentZoneInfo) {
            if (gCurrentZoneInfo->PopRaces & 1)
                want = 0;
            else
                want = (gCurrentZoneInfo->PopRaces & 2) ? 1 : 2;
        }
    }
    for (int k = 0; k < gGroupCounts[gPedTypeGroups[30]]; k++) {
        if (k == want)
            RequestModel(gPedGroupModels[gPedTypeGroups[30]][k], 2);
        else {
            // SetModelIsDeletable and CStreamingInfo::AddToList, inlined here as in the original
            int id = gPedGroupModels[gPedTypeGroups[30]][k];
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
    if (timeBeforeNextLoad >= 0)
        timeBeforeNextLoad--;
    else if (gLoadedVehicles.CountMembers() <= gDesiredNumVehiclesLoaded && gCurrentZoneInfo) {
        StreamOneNewCar();
        timeBeforeNextLoad = 350;
    }
    if (gStreamHarvesterModelsThisFrame) {
        RequestModel(MI_HARVESTERBODYPART1, 2);
        RequestModel(MI_HARVESTERBODYPART2, 2);
        RequestModel(MI_HARVESTERBODYPART3, 2);
        RequestModel(MI_HARVESTERBODYPART4, 2);
        gHarvesterModelsRequested = 1;
    } else if (gHarvesterModelsRequested) {
        StreamingRemoveModel(MI_HARVESTERBODYPART1);
        StreamingRemoveModel(MI_HARVESTERBODYPART2);
        StreamingRemoveModel(MI_HARVESTERBODYPART3);
        StreamingRemoveModel(MI_HARVESTERBODYPART4);
        gHarvesterModelsRequested = 0;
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
void PurgeRequestList() {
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
void ProcessEntitiesInSectorList(CPtrList* list, float x, float y, float minX, float minY,
                                        float maxX, float maxY, float radius, int flags) {
    float DistanceSqr;
    float maxDist;
    float radiusSqr = radius * radius;
    for (CPtrNode* pNode = list->head; pNode;) {
        CEntity* pEntity = (CEntity*)pNode->item;
        pNode = pNode->next;
        CBaseModelInfo* pModelInfo = GetWantedModel(pEntity);
        if (!pModelInfo)
            continue;
        maxDist = pModelInfo->m_fDrawDistance * gCamera.LODDistMultiplier;
        maxDist *= maxDist;
        { float t = SectorMin(radiusSqr, maxDist); maxDist = t; }
        if (PLACEABLE_POS(pEntity)->x > minX && PLACEABLE_POS(pEntity)->x < maxX &&
            PLACEABLE_POS(pEntity)->y > minY && PLACEABLE_POS(pEntity)->y < maxY) {
            DistanceSqr = (x - PLACEABLE_POS(pEntity)->x) * (x - PLACEABLE_POS(pEntity)->x) +
                          (y - PLACEABLE_POS(pEntity)->y) * (y - PLACEABLE_POS(pEntity)->y);
            if (DistanceSqr < maxDist)
                RequestEntityModel(pEntity, pModelInfo, flags);
        }
    }
}
// the same for every entity of the list
// 0x40d660
void ProcessAllEntitiesInSectorList(CPtrList* list, int flags) {
    for (CPtrNode* n = list->head; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        // GetWantedModel inlined (the original's loop body)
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
        RequestEntityModel(e, mi, flags);
    }
}

// turns a read buffer into the model / txd / col / ipl / nodes / anim / carrec / script it holds
// ch: the channel, unused
// 0x40d890
bool ConvertBufferToObject(char* buf, int id, int ch) {
    CBaseModelInfo* m;
    CStreamingInfo* info = &gStreamingInfo[id];
    RwMemory mem;
    int size;
    bool rt;

    size = info->cdSize * 0x800;
    mem.start = buf;
    mem.length = size;
    void* st = _rwStreamInitialize((RwStream *)gMemoryRwStream, 0, (RwStreamType)3, (RwStreamAccessType)1, &mem);

    if (id < 20000) {
        m = gModelInfos[id];
        int anim = m->GetAnimFileIndex();
        CTxdDef* d = gTxdPool->flags[m->m_nTxdIndex].free ? 0 : &gTxdPool->objects[m->m_nTxdIndex];
        if (d->txd && (anim == -1 || gAnimBlocks[anim].isLoaded)) {
            AddTxdRef(m->m_nTxdIndex);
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
                void* st2 = _rwStreamInitialize((RwStream *)gMemoryRwStream, 0, (RwStreamType)3, (RwStreamAccessType)1, &mem);
                rt = LoadAtomicFromStream(st2, id);
                if (dict)
                    RtDictDestroy((RtDict *)dict);
            } else {
                m->GetModelType();
                rt = LoadClumpFromStream(st, id);
            }
            if (info->loadState != 4) {
                RemoveTxdRef(m->m_nTxdIndex);
                if (anim != -1)
                    CAnimManager::RemoveAnimBlockRefWithoutDelete(anim);
                if (rt && m->GetModelType() == 6)
                    rt = AddToLoadedVehiclesList(id);
            }
            if (!rt) {
                StreamingRemoveModel(id);
                RequestModel(id, gStreamingInfo[id].flags);
                RwStreamClose((RwStream *)st, &mem);
                return false;
            }
        } else {
            StreamingRemoveModel(id);
            RequestModel(id, gStreamingInfo[id].flags);
            RwStreamClose((RwStream *)st, &mem);
            return false;
        }
    } else if (id < 25000) {
        int slot = id - 20000;
        CTxdDef* d = gTxdPool->flags[slot].free ? 0 : &gTxdPool->objects[slot];
        int parent = d->parent;
        if (parent == -1 || GetTxdOfSlot(parent)) {
            if (!(gStreamingInfo[id].flags & 0xe) && !IsTxdUsedByRequests(slot)) {
                StreamingRemoveModel(id);
                RwStreamClose((RwStream *)st, &mem);
                return false;
            }
            if (gLoadingBigModel) {
                rt = StartLoadTxd(slot, (char*)st);
                if (rt)
                    info->loadState = 4;
            } else
                rt = LoadTxdFromStream(slot, st);
            if (!rt) {
                StreamingRemoveModel(id);
                RequestModel(id, gStreamingInfo[id].flags);
                RwStreamClose((RwStream *)st, &mem);
                return false;
            }
        } else {
            StreamingRemoveModel(id);
            RequestModel(id, gStreamingInfo[id].flags);
            RwStreamClose((RwStream *)st, &mem);
            return false;
        }
    } else if (id < 25255) {
        if (!LoadCol(id - 25000, buf, size)) {
            StreamingRemoveModel(id);
            RequestModel(id, gStreamingInfo[id].flags);
            RwStreamClose((RwStream *)st, &mem);
            return false;
        }
    } else if (id < 25511) {
        if (!LoadIpl(id - 25255, buf, size)) {
            StreamingRemoveModel(id);
            RequestModel(id, gStreamingInfo[id].flags);
            RwStreamClose((RwStream *)st, &mem);
            return false;
        }
    } else if (id < 25575) {
        gPaths.LoadNodes(st, id - 25511);
    } else if (id < 25755) {
        if (!(gStreamingInfo[id].flags & 0xe) && !AreAnimsUsedByRequestedModels(id - 25575)) {
            StreamingRemoveModel(id);
            RwStreamClose((RwStream *)st, &mem);
            return false;
        }
        LoadAnimFile(st, true, 0);
        CreateAnimAssocGroups();
    } else if (id < 26230) {
        LoadCarRecording(st, id - 25755, size);
    } else {
        gStreamedScripts.LoadStreamedScript(st, id - 26230);
    }

    RwStreamClose((RwStream *)st, &mem);

    if (id < 20000) {
        if (m->GetModelType() != 6 && m->GetModelType() != 7) {
            CAtomicModelInfo* a = m->AsAtomicModelInfoPtr();
            if (a)
                a->m_nAlpha = info->GetFlags(0x24) ? 0xff : 0;
            if (!info->GetFlags(6))
                info->AddToList(gLoadedList);
        }
    } else if (id < 25000 || (id >= 25575 && id < 25755) || id >= 26230) {
        if (!info->GetFlags(6))
            info->AddToList(gLoadedList);
    }

    if (info->loadState != 4) {
        info->loadState = 1;
        gMemoryUsed += gStreamingInfo[id].cdSize * 0x800;
    }
    return true;
}

// starts reading the next requested files that follow each other on the disc into the channel's
// buffer (up to 16, at most one ped / vehicle each, nothing bigger than the buffer)
// 0x40dd60
void RequestModelStream(int ch) {
    int posn, size;
    int totalSize = 0;
    int i;
    int aIndex[16]; // written, never read: the store is dropped, the pointer increment stays (as in the original)
    int cdPosn = CdStreamGetLastPosn();
    bool isLoadingPed = false;
    bool isLoadingLarge = false;
    int index = GetNextFileOnCd(cdPosn, true);
    if (index == -1)
        return;
    while (!(gStreamingInfo[index].flags & 0xe) &&
           ((index >= 20000 && index < 25000 && !IsTxdUsedByRequests(index - 20000)) ||
            (index >= 25575 && index < 25755 && !AreAnimsUsedByRequestedModels(index - 25575)))) {
        StreamingRemoveModel(index);
        gStreamingInfo[index].GetCdPosnAndSize(&posn, &size);
        index = GetNextFileOnCd(posn + size, true);
        if (index == -1)
            return;
    }
    if (index == -1)
        return;
    gStreamingInfo[index].GetCdPosnAndSize(&posn, &size);
    if ((unsigned)size > (unsigned)gMaxEntrySize) {
        if (ch == 1 || gChannels[1].state)
            return;
        gLoadingBigModel = 1;
    }
    int* p;
    for (i = 0, p = aIndex; i < 16 && index != -1; i++) {
        if (gStreamingInfo[index].loadState != 2)
            break;
        if (gStreamingInfo[index].cdSize)
            size = gStreamingInfo[index].cdSize;
        if (gNumPriorityRequests && !(gStreamingInfo[index].flags & 0x10))
            break;
        if (index < 20000) {
            CBaseModelInfo* m = gModelInfos[index];
            if (isLoadingPed && m->GetModelType() == 7)
                break;
            if (isLoadingLarge && m->GetModelType() == 6)
                break;
            int txd = m->m_nTxdIndex + 20000;
            if (gStreamingInfo[txd].loadState != 1 && gStreamingInfo[txd].loadState != 3)
                break;
            int anim = m->GetAnimFileIndex();
            if (anim != -1) {
                anim += 25575;
                if (gStreamingInfo[anim].loadState != 1 && gStreamingInfo[anim].loadState != 3)
                    break;
            }
        } else if (index >= 25575 && index < 25755) {
            if (gCutsceneProcessing || gStreamingInfo[7].loadState != 1)
                break;
        } else if (isLoadingLarge && (unsigned)size > 200)
            break;
        gChannels[ch].modelIds[i] = index;
        gChannels[ch].offsets[i] = totalSize;
        totalSize += size;
        if (totalSize > gMaxEntrySize && i > 0) {
            totalSize -= size;
            break;
        }
        *p++ = index;
        if (index < 20000) {
            if (gModelInfos[index]->GetModelType() == 7)
                isLoadingPed = true;
            if (gModelInfos[index]->GetModelType() == 6)
                isLoadingLarge = true;
        } else if ((unsigned)size > 200)
            isLoadingLarge = true;
        gStreamingInfo[index].SetStatus(3);
        gStreamingInfoBase[gStreamingInfo[index].next].prev = gStreamingInfo[index].prev;
        gStreamingInfoBase[gStreamingInfo[index].prev].next = gStreamingInfo[index].next;
        gStreamingInfo[index].next = -1;
        gStreamingInfo[index].prev = -1;
        // no-op only to match: it keeps the `next = -1` store ahead of the flags test. The original
        // probably inlined CStreamingInfo::RemoveFromList (0x4076c0) here; our compiler calls it, and
        // __forceinline gets 98.6% (the load-state store moves)
        index = index;
        gNumRequests--;
        if (gStreamingInfo[index].flags & 0x10) {
            gStreamingInfo[index].ClearFlag(0x10);
            gNumPriorityRequests--;
        }
        index = gStreamingInfo[index].nextOnCd;
    }
    for (; i < 16; i++)
        gChannels[ch].modelIds[i] = -1;
    ReadSectors(ch, gStreamingBuffers[ch], posn, totalSize);
    gChannels[ch].state = 1;
    gChannels[ch].counter = 0;
    gChannels[ch].size = totalSize;
    gChannels[ch].sector = posn;
    gChannels[ch].retries = 0;
    if (gbForceLayerRead)
        gbForceLayerRead = 0;
}

// 0x40e580
void LoadInitialPeds() {
    RequestModel(7, 2);
    StreamCopModels(1);
}

// requests the models of the world around pos: sectors inside the streaming radius completely,
// those on its rim by distance
// 0x40e5a0
void AddModelsToRequestList(float* pos, int flags) {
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
                    ProcessEntitiesInSectorList(&gSectors[s].buildings, pos[0], pos[1], minX, minY, maxX, maxY, r, flags);
                    ProcessEntitiesInSectorList(gRepeatSectors[rs].lists[2].AsPtrList(), pos[0], pos[1], minX, minY, maxX, maxY, r, flags);
                    ProcessEntitiesInSectorList(gSectors[s].dummies.AsPtrList(), pos[0], pos[1], minX, minY, maxX, maxY, r, flags);
                }
            } else {
                ProcessAllEntitiesInSectorList(&gSectors[s].buildings, flags);
                ProcessAllEntitiesInSectorList(gRepeatSectors[rs].lists[2].AsPtrList(), flags);
                ProcessAllEntitiesInSectorList(gSectors[s].dummies.AsPtrList(), flags);
            }
        }
}

// frees streaming memory until `size` more bytes fit
// 0x40f2e0
void MakeSpaceFor(unsigned size) {
    if (gMemoryUsed < gMemoryAvailable - size)
        return;
    do {
        if (!RemoveLeastUsedModel(0x20)) {
            DeleteRwObjectsBehindCamera(gMemoryAvailable - size);
            return;
        }
    } while (gMemoryUsed >= gMemoryAvailable - size);
}

// finishes a channel's read: converts each file of the buffer (vehicles beyond the wanted number are
// dropped again), or the second half of a large file; on a read error the channel goes to state 3
// 0x40f330
bool ProcessLoadingChannel(int ch) {
    int status = CdStreamGetStatus(ch);
    int index;
    int i;
    int size;
    int txd;

    if (status == 0) {
        if (gChannels[ch].state == 2) {
            index = gChannels[ch].modelIds[0];
            gChannels[ch].state = 0;
            FinishLoadingLargeFile(gStreamingBuffers[ch] + gChannels[ch].offsets[0] * 0x800, index);
            gChannels[ch].modelIds[0] = -1;
        } else {
            gChannels[ch].state = 0;
            for (i = 0; i < 16; i++) {
                if (gChannels[ch].modelIds[i] != -1) {
                    index = gChannels[ch].modelIds[i];
                    size = gStreamingInfo[index].cdSize;
                    if (index < 20000 && gModelInfos[index]->GetModelType() == 6 &&
                        gLoadedVehicles.CountMembers() >= gDesiredNumVehiclesLoaded && !RemoveLoadedVehicle() &&
                        !(gStreamingInfo[index].flags & 6)) {
                        txd = gModelInfos[index]->m_nTxdIndex;
                        StreamingRemoveModel(index);
                        if (gStreamingInfo[index].flags & 6)
                            RequestModel(index, gStreamingInfo[index].flags);
                        else if (!GetTxdNumRefs(txd))
                            RemoveTxdAndModels(txd);
                        continue;
                    }
                    if (!(index >= 25255 && index < 25511))
                        MakeSpaceFor(size * 0x800);
                    ConvertBufferToObject(gStreamingBuffers[ch] + gChannels[ch].offsets[i] * 0x800, index, ch);
                    if (gStreamingInfo[index].loadState == 4) {
                        gChannels[ch].state = 2;
                        gChannels[ch].offsets[0] = gChannels[ch].offsets[i];
                        gChannels[ch].modelIds[0] = index;
                        if (i != 0)
                            gChannels[ch].modelIds[i] = -1;
                    } else
                        gChannels[ch].modelIds[i] = -1;
                }
            }
        }
        if (gLoadingBigModel && gChannels[ch].state != 2) {
            gLoadingBigModel = 0;
            for (i = 0; i < 16; i++)
                gChannels[1].modelIds[i] = -1;
        }
        return true;
    }
    if (status != 0xff && status != 0xfa) {
        gChannels[ch].state = 3;
        gChannels[ch].status = status;
        if (gChannelError == -1) {
            gChannelError = ch;
            RetryLoadFile(ch);
            return true;
        }
    }
    return false;
}

// services both channels: the current one's finished read is processed, idle channels get new requests
// (only channel 0 while a big model loads); the channel switches unless it waits for a second half
// 0x40f5b0
void LoadRequestedModels() {
    static int currentChannel; // 0x9dd0fc
    if (gLoadingBigModel)
        currentChannel = 0;
    if (gChannels[currentChannel].state)
        ProcessLoadingChannel(currentChannel);
    if (!gLoadingBigModel) {
        if (!gChannels[1 - currentChannel].state)
            RequestModelStream(1 - currentChannel);
        if (!gChannels[currentChannel].state && !gLoadingBigModel)
            RequestModelStream(currentChannel);
    }
    if (gChannels[currentChannel].state != 2)
        currentChannel = 1 - currentChannel;
}

// waits for and processes whatever both channels have in flight
// 0x40f660
void FlushChannels() {
    if (gChannels[1].state == 2)
        ProcessLoadingChannel(1);
    if (gChannels[0].state == 1) {
        CdStreamSync(0);
        gChannels[0].counter = 100;
        ProcessLoadingChannel(0);
    }
    if (gChannels[0].state == 2)
        ProcessLoadingChannel(0);
    if (gChannels[1].state == 1) {
        CdStreamSync(1);
        gChannels[1].counter = 100;
        ProcessLoadingChannel(1);
    }
    if (gChannels[1].state == 2)
        ProcessLoadingChannel(1);
}

// CPlaceable::GetPosition (0x404b30) as the original inlines it
static __forceinline CVector* GetPlaceablePos(CPlaceable* p) { return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement; }
static __forceinline CVector* GetCameraPos() { return GetPlaceablePos(&gCamera); }
// 0x40f6e0
void RemoveRequestedModels() {
    CStreamingInfo* current = GetNextInList(gRequestedListHead);
    while (current != gRequestedListTail) {
        CStreamingInfo* next = GetNextInList(current);
        StreamingRemoveModel(current - gStreamingInfo);
        current = next;
    }
    FlushChannels();
}

// per-frame streaming: big buildings around the camera (low) or a load scene, zone cars / peds / gangs,
// the channels, collision and IPLs around the player (or the streaming focus entity)
// 0x40f870
void Update() {
    g_bffc28.m_iCyclesThisFrame[2] = gNumRequests;
    if (gUserPause || gCodePause)
        return;
    float h = gCamera.CalculateGroundHeight(0);
    h = GetCameraPos()->z - h;
    if (!gIplLoadingDisabled && !gLoadingPriority) {
        if (h < 50.0f) {
            if (gRenderOutsideTunnels)
                AddModelsToRequestList(&GetCameraPos()->x, 0);
        } else if (gCurrArea == 0)
            AddLodsToRequestList(GetCameraPos(), 0);
    }
    if ((CTimer::m_FrameCounter & 0x7f) == 0x6a) {
        gBoatsNeeded = 0;
        if (GetCameraPos()->z < 500.0f)
            gBoatsNeeded = gPaths.IsWaterNodeNearby(*GetCameraPos(), 80.0f);
    }
    CVector tmp;
    if (!gIplLoadingDisabled && !gCutsceneProcessing && gCurrArea == 0 && gReplayMode != 1 && h < 50.0f) {
        StreamVehiclesAndPeds_Always(FindPlayerCoors(&tmp, -1));
        if (!(char)IsVeryBusy()) { // retail tests AL
            StreamVehiclesAndPeds();
            StreamZonePeds(FindPlayerCoors(&tmp, -1));
        }
    }
    LoadRequestedModels();
    CVector pos;
    FindPlayerCoors(&pos, -1);
    if (gPlayerInfos[0].m_pRemoteVehicle) {
        AddCollisionNeededAtPosn(&pos);
        LoadCollisionAt(*GetPlaceablePos(gPlayerInfos[0].m_pRemoteVehicle), 0);
        LoadCollisionNow(GetPlaceablePos(gPlayerInfos[0].m_pRemoteVehicle));
        SetIplExtraPos(&pos);
        CVector* f = GetPlaceablePos(gPlayerInfos[0].m_pRemoteVehicle);
        LoadIpls(*f, 0);
        LoadIplsNow(&GetPlaceablePos(gPlayerInfos[0].m_pRemoteVehicle)->x);
    } else {
        LoadCollisionAt(pos, 0);
        LoadCollisionNow(&pos);
        LoadIpls(pos, 0);
        LoadIplsNow(&pos.x);
    }
    if (gEnableRequestListPurge)
        PurgeRequestList();
}

// 0x40fb50
void LoadAndFormatStreamingStats() {
    float origin[3];
    origin[0] = 0.0f;
    origin[1] = 0.0f;
    origin[2] = 0.0f;
    AddModelsToRequestList(origin, 0);
    LoadRequestedModels();
    sprintf(gStatNameBuf, "Requested %d, memory size %dK\n", gNumRequests, gMemoryUsed * 2);
}

// loads everything requested (or only the priority requests), alternating the two channels
// 0x40fc00
void LoadAllRequestedModels(bool onlyPriority) {
    static char bInsideLoadAll; // 0x9dd100
    int ch = 0;
    if (bInsideLoadAll)
        return;
    bInsideLoadAll = 1;
    FlushChannels();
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
            CdStreamSync(ch);
            gChannels[ch].counter = 100;
        }
        if (gChannels[ch].state == 1) {
            ProcessLoadingChannel(ch);
            if (gChannels[ch].state == 2)
                ProcessLoadingChannel(ch);
        }
        if (onlyPriority && !gNumPriorityRequests)
            break;
        if (!gLoadingBigModel) {
            if (!gChannels[1 - ch].state)
                RequestModelStream(1 - ch);
            if (!gChannels[ch].state && !gLoadingBigModel)
                RequestModelStream(ch);
        }
        if (!gChannels[0].state && !gChannels[1].state)
            break;
        ch = 1 - ch;
        left--;
    }
    FlushChannels();
    bInsideLoadAll = 0;
}

// load everything around pos now: drop requests not needed, buildings / IPLs, models, paths, cars of
// a new zone, then the population
// LoadScene is taken by a comment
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
    RequestBigBuildings(pos);
    LoadIpls(*(CVector*)pos, 1);
    LoadAllRequestedModels(false);
    AddModelsToRequestList(pos, 0x20);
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
        StreamCopModels(level);
    }
    LoadAllRequestedModels(false);
    InstanceLoadedModels(pos);
    for (int k = 0; k < 26316; k++) // every model's streaming info: (0x9dd096 - 0x95c8a6) / 0x14 = gStreamingInfo's 26316 entries
        gStreamingInfo[k].flags &= 0xdf;
    gLoadingScene = 0;
    if (gPlayerInfos[0].m_ped)
        CreatePopulationAround();
}

static short GetModelNumRefs(int id) {
    return gModelInfos[id]->m_nRefCount;
}

// 0x40c1c0
bool RemoveLoadedZoneModel() {
    if (gCurrentZoneType == -1 || AnySpecialCarFlag())
        return false;
    for (int i = 0; i < 8; ++i) {
        int id = gPedModelSlots[i];
        if (id >= 0 && gStreamingInfo[id].loadState == 1 &&
            !(gStreamingInfo[id].flags & 6) && !GetModelNumRefs(id)) {
            StreamingRemoveModel(id);
            return true;
        }
    }
    return false;
}

__forceinline static bool RemoveFirstRemovableFromList(CIdList& list) {
    for (int i = 0; i < list.CountMembers(); ++i) {
        int id = list.Get(i);
        if (!GetModelNumRefs(id) && !(gStreamingInfo[id].flags & 6) &&
            gStreamingInfo[id].loadState == 1) {
            StreamingRemoveModel(id);
            return true;
        }
    }
    return false;
}

// 0x40d220 target: ?RemoveLoadedVehicle@@YA_NXZ
__declspec(noinline) bool RemoveLoadedVehicle() {
    if (RemoveFirstRemovableFromList(gInappropriateCars))
        return true;
    int keep = 0;
    if (gBoatsNeeded)
        keep = 2;
    if (gSpecialCars.CountMembers() > keep &&
        RemoveFirstRemovableFromList(gSpecialCars))
        return true;
    CIdList sorted = gAppropriateCars;
    sorted.SortByUsage();
    return RemoveFirstRemovableFromList(sorted);
}

// 0x409ba0
bool DeleteLeastUsedEntityRwObject(bool requireOnScreen, unsigned char flags) {
    CLinkNode<CEntity*>* node = gRwObjectInstances.usedTail.prev;
    CPed* player = (CPed*)FindPlayerPed(-1);
    float farClip = gCamera.m_pRwCamera->farPlane;
    for (; node != &gRwObjectInstances.usedHead;) {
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
        CVector* position = lod ? GetPlaceablePos(lod) : GetPlaceablePos(entity);
        CVector* cam = GetCameraPos();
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
        if (!GetModelNumRefs(id)) {
            StreamingRemoveModel(id);
            return true;
        }
    }
    return false;
}

// 0x40e150
void RemoveAllUnusedModels() {
    int remaining = 50;
    do {
        RemoveLoadedVehicle();
    } while (--remaining);
    CStreamingInfo* info = gStreamingInfo + 1000;
    for (int id = 1000; id < 20000; ++id, ++info) {
        if (info->loadState == 1 && !gModelInfos[id]->m_nRefCount) {
            StreamingRemoveModel(id);
            info->flags = 0;
        }
    }
}

// 0x40e1a0 target: ?RemoveLeastUsedModel@@YA_NH@Z
__declspec(noinline) bool RemoveLeastUsedModel(int flags) {
    CStreamingInfo* s = GetPrevInList(gLoadedListTail);
    while (s != gLoadedList) {
        int id = s - gStreamingInfo;
        if (s->flags & (unsigned char)flags) {
            s = GetPrevInList(s);
            continue;
        }
        {
            if (id < 20000) {
                if (gModelInfos[id]->m_nRefCount == 0) {
                    StreamingRemoveModel(id);
                    return true;
                }
            } else if (id < 25000) {
                id -= 20000; // reusing id (and the + 20000 below) matches: the original re-adds it
                if (!GetTxdNumRefs(id) && !IsTxdUsedByRequests(id)) {
                    StreamingRemoveModel(id + 20000);
                    return true;
                }
            } else if (id >= 25575 && id < 25755) {
                int block = id - 25575;
                if (!CAnimManager::GetNumRefsToAnimBlock(block) && !AreAnimsUsedByRequestedModels(block)) {
                    StreamingRemoveModel(block + 25575);
                    return true;
                }
            } else if (id >= 26230) {
                if (!gStreamedScripts.entries[id - 26230].m_NumberOfUsers) {
                    StreamingRemoveModel(id);
                    return true;
                }
            }
        }
        s = GetPrevInList(s);
    }

    if (GetCameraPos()->z - gCamera.CalculateGroundHeight(0) > 50.0) {
        if (gNumPedModels > 4 && RemoveLoadedZoneModel())
            return true;
        if (gLoadedVehicles.CountMembers() > 4 && RemoveLoadedVehicle())
            return true;
    }
    if (!gLoadingScene) {
        if (DeleteLeastUsedEntityRwObject(false, (unsigned char)flags))
            return true;
        if (gNumPedModels > 4 && RemoveLoadedZoneModel())
            return true;
        if ((gLoadedVehicles.CountMembers() > 7 || (gCurrArea && gLoadedVehicles.CountMembers() > 4)) &&
            RemoveLoadedVehicle())
            return true;
    }
    if (DeleteLeastUsedEntityRwObject(true, (unsigned char)flags))
        return true;
    if ((gLoadedVehicles.CountMembers() > 7 || (gCurrArea && gLoadedVehicles.CountMembers() > 4)) &&
        RemoveLoadedVehicle())
        return true;
    if (gNumPedModels > 4 && RemoveLoadedZoneModel())
        return true;
    return false;
}


// 0x4083f0
void RemoveCarModel(int id) {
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
bool CVehicleModelInfo::IsBitSet(int bit) { return ((1 << bit) & field_4e) ? true : false; }

// 0x407860 target: ??_GCDirectory@@QAEPAXI@Z

// the image position nearest to pos (the current one if pos is just past it); with gDvdDualLayer set,
// first only positions on pos's side of gDvdLayerStart
// 0x407a70
unsigned GetCdImageOffset(unsigned pos) {
    unsigned cur = gImgPositions[gImgLastPos];
    int best = 0x7fffffff;
    int bestI = -1;
    if (pos > cur && pos <= cur + gImgSize)
        return cur;
    if (gDvdDualLayer) {
        for (int i = 0; i < 6; i++) {
            unsigned p = gImgPositions[i];
            if (p == 0xffffffff)
                continue;
            int d = pos > p ? pos - p - gImgSize : p - pos;
            if ((pos >= gDvdLayerStart || p <= gDvdLayerStart) && (pos <= gDvdLayerStart || p >= gDvdLayerStart) && d < best) {
                best = d;
                bestI = i;
            }
        }
        if (bestI != -1)
            goto found;
    }
    for (int i = 0; i < 6; i++) {
        unsigned p = gImgPositions[i];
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
    return gImgPositions[bestI];
}

// the list's entities (only those whose bound centre is in sector (x, y) when x >= 0) drop their rw
// objects, except the flagged ones (0x2400)
// 0x407d10
void DeleteRwObjectsInSectorList(CPtrNode** list, int x, int y) {
    for (CPtrNode* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if ((x < 0 || e->LivesInThisNonOverlapSector(x, y)) && !(e->m_flags & 0x2400))
            e->DeleteRwObject();
    }
}

// the channel's models are removed and requested again with their flags
// 0x4093f0
void RequestFilesInChannel(int ch) {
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
                DeleteRwObjectsInNodes(gSectors[cy + cx * 120].buildings.head);
                DeleteRwObjectsInNodes(gRepeatSectors[(x & 0xf) * 0x10 + (y & 0xf)].lists[0].first);
                DeleteRwObjectsInNodes(gSectors[cy + cx * 120].dummies.first);
            }
        }
}

// every building and dummy model is requested (flags 0)
// 0x409990
void RequestAllModels() {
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
unsigned char* RequestPlayerSection(int id, const char* name, int flags) {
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

// the population ped slots let go of their models (and txds); with a zone, only models 0x62db30 rejects
// 0x40c220
void ReleasePedSlots() {
    if (gCurrentZoneInfo) {
        for (int i = 0; i < 8; i++) {
            int* p = &gPedModelSlots[i];
            if (*p < 0 || IsPedAppropriateForCurrentZone(*p))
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
void SetSpecialCharIsDeletable(int slot) {
    int id = slot + 290;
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
static void SetModelIsDeletableInline(int id) {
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

// SetModelIsDeletableInline with AddToList inlined (the original does that in ReleaseSomePedSlots)
static void SetModelIsDeletableInlineAdd(int id) {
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
void ClearSlots(int slotsToClear) {
    for (int i = 0; i < slotsToClear; i++) {
        if (gPedModelSlots[i] < 0)
            continue;
        SetModelIsDeletableInline(gPedModelSlots[i]);
        SetModelIsDeletableInline(gModelInfos[gPedModelSlots[i]]->m_nTxdIndex + 20000);
        gNumPedModels--;
        gPedModelSlots[i] = -1;
    }
}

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
            int m1 = gPedGroupModels[gPedTypeGroups[13 * 3 + gCurrentWorldZone]][a];
            int m2 = gPedGroupModels[gPedTypeGroups[14 * 3 + gCurrentWorldZone]][b];
            ClearSlots(2);
            RequestModel(m1, 8);
            gPedModelSlots[0] = m1;
            gNumPedModels++;
            RequestModel(m2, 8);
            gNumPedModels++;
            gPedModelSlots[1] = m2;
            break;
        }
        case 1: {
            int m = gPedGroupModels[gPedTypeGroups[11 * 3 + gCurrentWorldZone]][rand() % gGroupCounts[gPedTypeGroups[11 * 3]]];
            ClearSlots(1);
            RequestModel(m, 8);
            gNumPedModels++;
            gPedModelSlots[0] = m;
            break;
        }
        case 2: {
            ClearSlots(8);
            int count = gGroupCounts[gPedTypeGroups[12 * 3]];
            int start = (int)((float)((rand() & 0xffff) * 3.0517578125e-05) * count);
            for (int i = 0; i < 8; i++) {
                int m = gPedGroupModels[gPedTypeGroups[12 * 3 + gCurrentWorldZone]][(i + start) % gGroupCounts[gPedTypeGroups[12 * 3]]];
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
                SetModelIsDeletableInline(gModelInfos[id]->m_nTxdIndex + 20000);
                gNumPedModels--;
                gPedModelSlots[i] = -1;
            }
        } else {
            if (id >= 0) {
                SetModelIsDeletableInline(id);
                SetModelIsDeletableInline(gModelInfos[id]->m_nTxdIndex + 20000);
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
                SetModelIsDeletableInlineAdd(id);
                SetModelIsDeletableInlineAdd(gModelInfos[*p]->m_nTxdIndex + 20000);
                gNumPedModels--;
                *p = -1;
                break;
        }
    }
}

// the lod lists' entities around pos (within 0xc077a4) get their models requested
// 0x40d730
void AddLodsToRequestList(CVector* pos, int flags) {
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
            ProcessEntitiesInSectorList(&gLodLists[y * 30 + x], pos->x, pos->y, minX, minY, maxX, maxY, r, flags);
}

// unreferenced txds (not wanted by a request) are removed until the memory use drops below limit
// 0x40e440
bool RemoveUnusedTxds(int limit) {
    for (int i = 0; i < 5000; i++) {
        if (gTxdPool->flags[i].free)
            continue;
        CTxdDef* d = &gTxdPool->objects[i];
        if (!d || !d->txd || GetTxdNumRefs(i) || IsTxdUsedByRequests(i))
            continue;
        StreamingRemoveModel(i + 20000);
        if (gMemoryUsed < limit)
            return true;
    }
    return false;
}

// the same going back through the loaded list (txds not flagged 0x20)
// 0x40e4c0
bool RemoveLoadedTxds(int limit) {
    CStreamingInfo* s = gLoadedListTail->prev == -1 ? 0 : &gStreamingInfoBase[gLoadedListTail->prev];
    while (s != gLoadedList) {
        int id = (int)(s - gStreamingInfo);
        CStreamingInfo* prev = s->prev == -1 ? 0 : &gStreamingInfoBase[s->prev];
        int txd = id - 20000;
        if ((unsigned)txd <= 4999 && !(s->flags & 0x20) && !GetTxdNumRefs(txd)) {
            StreamingRemoveModel(txd + 20000);
            if (gMemoryUsed < limit)
                return true;
        }
        s = prev;
    }
    return false;
}

// everything streamed goes: requests, rw objects, unused models, flag 4, scripts, the special slots
// Their names cleared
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

// SetModelTxdIsDeletable with the txd of model inlined (as the original does in StreamCopModels)
static void SetModelTxdIsDeletableInline(int model) {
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

// Steam releases the texture dictionary as well as the model at each site.
// Index the flag and load-state tests directly to match MSVC's address calculations.
static __forceinline void ReleaseEmergencyIndex(int id) {
    CStreamingInfo& info = gStreamingInfo[id];
    info.flags &= 0xfd;
    if (!(gStreamingInfo[id].flags & 4)) {
        if (gStreamingInfo[id].loadState == 1) {
            if (info.next == -1)
                info.AddToList(gLoadedList);
        } else if (!(gStreamingInfo[id].flags & 8))
            StreamingRemoveModel(id);
    }
}

// The list entry is read again after AddToList or StreamingRemoveModel.
static __forceinline void ReleaseEmergencyModel(const int& id) {
    ReleaseEmergencyIndex(id);
    ReleaseEmergencyIndex(gModelInfos[id]->m_nTxdIndex + 20000);
}

// Release all three pairs, then request the current level's pair.
// 0x40a780
bool StreamAmbulanceAndMedic(char load) {
    int level = gZonesCurrLevel;
    ReleaseEmergencyModel(gMedicList[1]);
    ReleaseEmergencyModel(gMedicList[2]);
    ReleaseEmergencyModel(gMedicList[3]);
    ReleaseEmergencyModel(gAmbulanceList[1]);
    ReleaseEmergencyModel(gAmbulanceList[2]);
    ReleaseEmergencyModel(gAmbulanceList[3]);
    if (level && load) {
        RequestModel(gMedicList[level], 8);
        RequestModel(gAmbulanceList[level], 8);
        if (gStreamingInfo[gMedicList[level]].loadState == 1 && gStreamingInfo[gAmbulanceList[level]].loadState == 1)
            return true;
    }
    return false;
}

// 0x40ac30
bool StreamFireEngineAndFireman(char load) {
    int level = gZonesCurrLevel;
    ReleaseEmergencyModel(gFiremanList[1]);
    ReleaseEmergencyModel(gFiremanList[2]);
    ReleaseEmergencyModel(gFiremanList[3]);
    ReleaseEmergencyModel(gFireEngineList[1]);
    ReleaseEmergencyModel(gFireEngineList[2]);
    ReleaseEmergencyModel(gFireEngineList[3]);
    if (level && load) {
        RequestModel(gFiremanList[level], 8);
        RequestModel(gFireEngineList[level], 8);
        if (gStreamingInfo[gFiremanList[level]].loadState == 1 && gStreamingInfo[gFireEngineList[level]].loadState == 1)
            return true;
    }
    return false;
}

static inline int ClampSector(int v) { return v > 0 ? (v > 0x76 ? 0x77 : v) : 0; }
// while the memory use is at or above limit: the sectors around the camera (10 each way) behind it drop
// unused models (0x409db0), then the not visible ones (0x409e50), loaded txds, then the sectors ahead;
// finally anything 0x40e1a0 frees
// 0x40e940
void DeleteRwObjectsBehindCamera(int limit) {
    if (gMemoryUsed < limit)
        return;
    CVector* cam = GetCameraPos();
    int px = (int)floor((float)(cam->x / 50.0 + 60.0));
    cam = GetCameraPos();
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
                if (RemoveUnusedSectorModels(&gSectors[ClampSector(x) + ClampSector(y) * 120].buildings, limit))
                    return;
                if (RemoveUnusedSectorModels(gSectors[ClampSector(x) + ClampSector(y) * 120].dummies.AsPtrList(), limit))
                    return;
                if (RemoveUnusedSectorModels(gRepeatSectors[(y & 0xf) * 0x10 + (x & 0xf)].lists[2].AsPtrList(), limit))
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
                if (RemoveNonvisibleSectorModels(&gSectors[ClampSector(x) + ClampSector(y) * 120].buildings, limit))
                    return;
                if (RemoveNonvisibleSectorModels(gSectors[ClampSector(x) + ClampSector(y) * 120].dummies.AsPtrList(), limit))
                    return;
                if (RemoveNonvisibleSectorModels(gRepeatSectors[(y & 0xf) * 0x10 + (x & 0xf)].lists[2].AsPtrList(), limit))
                    return;
            }
        if (RemoveLoadedTxds(limit))
            return;
        IncrementScanCode();
        for (int y = start; y != end; y -= step)
            for (int x = x0; x <= x1; x++) {
                if (RemoveUnusedSectorModels(&gSectors[ClampSector(x) + ClampSector(y) * 120].buildings, limit))
                    return;
                if (RemoveUnusedSectorModels(gSectors[ClampSector(x) + ClampSector(y) * 120].dummies.AsPtrList(), limit))
                    return;
                if (RemoveUnusedSectorModels(gRepeatSectors[(y & 0xf) * 0x10 + (x & 0xf)].lists[2].AsPtrList(), limit))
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
                if (RemoveUnusedSectorModels(&gSectors[ClampSector(x) + ClampSector(y) * 120].buildings, limit))
                    return;
                if (RemoveUnusedSectorModels(gSectors[ClampSector(x) + ClampSector(y) * 120].dummies.AsPtrList(), limit))
                    return;
                if (RemoveUnusedSectorModels(gRepeatSectors[(y & 0xf) * 0x10 + (x & 0xf)].lists[2].AsPtrList(), limit))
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
                if (RemoveNonvisibleSectorModels(&gSectors[ClampSector(x) + ClampSector(y) * 120].buildings, limit))
                    return;
                if (RemoveNonvisibleSectorModels(gSectors[ClampSector(x) + ClampSector(y) * 120].dummies.AsPtrList(), limit))
                    return;
                if (RemoveNonvisibleSectorModels(gRepeatSectors[(y & 0xf) * 0x10 + (x & 0xf)].lists[2].AsPtrList(), limit))
                    return;
            }
        if (RemoveLoadedTxds(limit))
            return;
        IncrementScanCode();
        for (int x = start; x != end; x -= step)
            for (int y = y0; y <= y1; y++) {
                if (RemoveUnusedSectorModels(&gSectors[ClampSector(x) + ClampSector(y) * 120].buildings, limit))
                    return;
                if (RemoveUnusedSectorModels(gSectors[ClampSector(x) + ClampSector(y) * 120].dummies.AsPtrList(), limit))
                    return;
                if (RemoveUnusedSectorModels(gRepeatSectors[(y & 0xf) * 0x10 + (x & 0xf)].lists[2].AsPtrList(), limit))
                    return;
            }
    }
    while (gMemoryUsed >= limit)
        if (!RemoveLeastUsedModel(0))
            return;
}

// Small out-of-line accessors recovered from retail; original owning type is unestablished.
// 0x407540
float DeadCode_407540() { return gEvictBigScale; }


// Retail leaf entries return incoming ECX without accessing storage. The owning
// types are unestablished; fastcall adapters preserve the observed x86 ABI.
// 0x4073d0
void* __fastcall DeadCode_4073d0(void* self) { return self; }

// 0x408470
void* __fastcall DeadCode_408470(void* self) { return self; }
