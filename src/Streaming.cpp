#include "UpgradeLinks.h"
#include "Wanted.h"
#include "StaticObjects.h"
#include "Object.h"
#include "Directory.h"
#include "StreamedScripts.h"
#include "IdList.h"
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
#include "RwCamera.h"
void RemoveModel_d10_408cd0(int id);      // 0x408cd0
void ClearModelFlag4_4758_408cd0(int id); // 0x408cd0
extern char g_c07783;                     // 0xc07783
extern int g_9140b8[];                    // 0x9140b8
extern int g_c3099c;                      // 0xc3099c
extern int g_9140a8[];                    // 0x9140a8
extern int g_9140d8[];                    // 0x9140d8
extern int g_9140c8[];                    // 0x9140c8
class CUnk_4071e0_2_e4x20;
class CUnk_4071e0;
extern CUnk_4071e0* g_b12818[]; // 0xb12818
class SUnk_95c8a6;

// Unit 0x4071e0-0x40ff50 (split from unit_40418d.cpp; start: low objmap boundary): model streaming (streaming
// info, image list, requests, channels, load scene).
// HANDLE table indexed by (file id >> 24) (0x406980); entries are closed with CloseHandle.
extern HANDLE g_fileHandles[]; // 0x95bc08
extern char g_fileNames[][64]; // 0x95bc90, cleared per slot on close (name inferred: 64-byte strings)
// Streaming state set up by 0x406c40 (names from usage).
extern DWORD g_fileFlags; // 0x95bbd8: CreateFile flags, FILE_FLAG_OVERLAPPED (| NO_BUFFERING)

// streaming image (IMG) list: 8 slots of 0x30 (name, flag +0x28, file handle +0x2c)
struct CImgSlot_408 {
    char name[0x28];
    char used;
    char pad[3];
    int handle;
};
extern CImgSlot_408 gImgs[8];                   // 0x95c4d0
int OpenFileSlot(const char* name, int unused); // (unit_4063e0.cpp)
int OpenFileSlot(const char* name, int unused); // 0x4068d0
extern int gImgHandles_95c4fc_407[];            // 0x95c4fc: 0x30-byte image slots, handle at +0x2c
// population model groups: counts at 0xc9bfd0, 23 model ids each at 0xc9c090
extern short gPedGroupCounts[];                                                 // 0xc9bfd0
extern unsigned short gPedGroups_c9c090[][23];                                  // 0xc9c090
bool IsModelInGroup_4070f0(int group, unsigned model);                          // (unit_4063e0.cpp)
__declspec(noinline) void RequestModel_408b00(int id, int flags);               // 0x408b00 (below)
__declspec(noinline) bool IsCarModelNeededInCurrentZone_408080(unsigned model); // 0x408080 (below)
__declspec(noinline) void RequestAnim(int block, int flags);                    // 0x4072c0 (below)
__declspec(noinline) void* GetTxdOfSlot_4086a0(int slot);                       // 0x4086a0 (below)
__declspec(noinline) void SetModelIsDeletable_40a060(int id);                   // 0x40a060 (below)

class SUnk_95c8a6 { // placeholder: struct array element, size 0x14
public:
    char field_0; // +0x0
    char pad_1[0x9];
    char field_a; // +0xa
    char pad_b[0x9];
};

class CUnk_4071e0_2_e4x20 { // placeholder: struct array element, size 0x20
public:
    char field_0; // +0x0
    char pad_1[0x1f];
};

class CUnk_4071e0 { // placeholder: class unknown (row 0x4071e0)
public:
    void Func_407220(char a0);
    void Func_407240(char a0);
    void Func_407250(char a0);
    void Func_407280(short a0);
    void Func_407290(char a0);
    void Func_4075b0(int a0, int a1);
    void Func_407360(int a0);
    char pad_0[0x4];
    short field_4;         // +0x4
    unsigned char field_6; // +0x6
    char field_7;          // +0x7
    short field_8;         // +0x8
    char pad_a[0x6];
    char field_10; // +0x10
    char pad_11[0x1];
    unsigned short field_12; // +0x12
    int field_14;            // +0x14
    char pad_18[0x24];
    int field_3c[1]; // +0x3c
    char pad_40[0xe];
    signed char field_4e; // +0x4e bit mask (0x407560)
    bool IsBitSet_407560(int bit);
};

class CUnk_4071e0_2 { // placeholder: class unknown (row 0x4071e0)
public:
    char Func_407200(int a0);
    char pad_0[0x4];
    CUnk_4071e0_2_e4x20 field_4[1]; // +0x4
};

class CUnk_4071e0_3 { // placeholder: class unknown (row 0x4071e0)
public:
    int Func_4084d0(int a0);
    int field_0;   // +0x0
    char* field_4; // +0x4
};

extern SUnk_95c8a6 g_95c8a6[]; // 0x95c8a6
// 0x407200
char CUnk_4071e0_2::Func_407200(int a0) { return field_4[a0].field_0; }

// 0x407220
void CUnk_4071e0::Func_407220(char a0) { field_10 = a0; }

// 0x407240
void CUnk_4071e0::Func_407240(char a0) { field_6 &= ~a0; }

// 0x407250
void CUnk_4071e0::Func_407250(char a0) { field_6 |= a0; }

// 0x407260
int CStreamingInfo_407::GetFlags(int mask) { return flags & mask; }

// 0x407280
void CUnk_4071e0::Func_407280(short a0) { field_4 = a0; }

// 0x407290
void CUnk_4071e0::Func_407290(char a0) { field_7 = a0; }

// 0x4072a0
void RequestTxd_4072a0(int slot, int flags) { RequestModel_408b00(slot + 20000, flags); }

// 0x4072c0
void RequestAnim(int block, int flags) { RequestModel_408b00(block + 0x63e7, flags); }

// random int in [lo, hi) from rand()
// 0x407320
int RandomRange(int lo, int hi) {
    float r = (rand() & 0xffff) * 3.0517578125e-05;
    return (int)(r * (hi - lo)) + lo;
}

struct CPtrList_407 {
    void* first;
};
struct CSector_407 {
    CPtrList_407 buildings, dummies;
};
extern CSector_407 gSectors_407[120 * 120]; // 0xc103f0
// the world sector at (x, y), both clamped to 0..119
// 0x407360
void CUnk_4071e0::Func_407360(int a0) {
    if (a0) {
        field_12 |= 512;
    } else {
        field_12 &= 65023;
    }
}

// 0x407410
CSector_407* GetSector(int x, int y) {
    x = x > 0 ? x : 0;
    if (x >= 119)
        x = 119;
    y = y > 0 ? y : 0;
    if (y >= 119)
        y = 119;
    return &gSectors_407[y * 120 + x];
}

struct CPtrNode_408;
extern CPtrNode_408* gRepeatSectors_408[16 * 16][3]; // 0xc2c5f0
extern CPtrNode_408* gLodLists_407[30 * 30];         // 0xc2d1f0

// The repeat-sector coordinates wrap on both axes.
// 0x407460
CPtrNode_408** GetRepeatSector_407460(int x, int y) {
    return gRepeatSectors_408[(y & 15) * 16 + (x & 15)];
}

// 0x407480
CPtrNode_408** GetLodSector_407480(int x, int y) {
    return &gLodLists_407[y * 30 + x];
}

extern unsigned short gCurrentScanCode_4074; // 0xc100c0
void ClearScanCodes();                       // 0x57c660
// next scan code; on wrap-around every entity's code is cleared first
// 0x4074a0
void IncrementScanCode() {
    if (gCurrentScanCode_4074 < 0xffff)
        gCurrentScanCode_4074++;
    else {
        ClearScanCodes();
        gCurrentScanCode_4074 = 1;
    }
}

extern char g_9e0c7f_407; // 0x9e0c7f
extern char g_9e0c80_407; // 0x9e0c80
extern char g_9e0c81;     // 0x9e0c81
extern char g_9e0c82_407; // 0x9e0c82
extern char g_9e0c84;     // 0x9e0c84
extern char g_9e0c85;     // 0x9e0c85
extern char g_9e0c9e;     // 0x9e0c9e
extern char g_9e0ca3;     // 0x9e0ca3
// any of the special car-group flags (0x408080) set
// 0x407530
void Func_407530(char a0) { g_c07783 = a0; }

// 0x4075b0
void CUnk_4071e0::Func_4075b0(int a0, int a1) { field_3c[a0] = a1; }

extern char gCheatActive_9e0c58[0x5c]; // 0x9e0c58
// 0x4075d0
char GetCheatActive_4075d0(int id) { return gCheatActive_9e0c58[id]; }

// 0x4075e0
bool AnySpecialCarFlag_4075e0() {
    if (!g_9e0c7f_407 && !g_9e0c80_407 && !g_9e0c81 && !g_9e0c82_407 && !g_9e0c84 && !g_9e0c85 && !g_9e0c9e && !g_9e0ca3)
        return false;
    return true;
}

// 0x407630
void CStreamingInfo_407::Init() {
    loadState = 0;
    next = -1;
    prev = -1;
    nextOnCd = -1;
    img = 0;
    cdSize = 0;
    cdOffset = 0;
}

extern CStreamingInfo_407* gStreamingInfoBase_9dd090; // 0x9dd090: ids count from here
// links this info after the list head (lists: +0 next, +2 prev, by index)
// 0x407660
void CStreamingInfo_407::AddToList(CStreamingInfo_407* head) {
    int self = this - gStreamingInfoBase_9dd090;
    prev = (short)(head - gStreamingInfoBase_9dd090);
    next = head->next;
    head->next = (short)self;
    gStreamingInfoBase_9dd090[next].prev = (short)self;
}

// position (image handle + offset, in sectors) and size; false when not in an image
// 0x407780
bool CStreamingInfo_407::GetCdPosnAndSize(int* pos, int* size) {
    if (!cdSize)
        return false;
    *pos = gImgHandles_95c4fc_407[img * 0xc] + cdOffset;
    *size = cdSize;
    return true;
}

// 0x4077c0
void CStreamingInfo_407::SetCdPosnAndSize(int pos, int size) {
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

// Streaming channels (2 x 0x98 at 0x95c650): model ids, buffer offsets (sectors), state (0 idle,
// 1 reading, 2 large file second half pending, 3 read error), a counter, read sector / size, retries
// and the error status.
struct CStreamingChannel_40 {
    int modelIds[16];
    int offsets[16];
    int state;
    int counter;
    int sector;
    int size;
    int retries;
    int status;
};
extern CStreamingChannel_40 gChannels[2];                    // 0x95c650
extern char* gStreamingBuffers[2];                           // 0x95c890
extern char gLoadingBigModel;                                // 0x95c4cc
extern int gChannelError;                                    // 0x95c780
int ReadSectors(int ch, void* buf, unsigned pos, int count); // 0x406af0
unsigned CdStreamGetStatus(int ch);                          // 0x406460
bool ProcessLoadingChannel_40f330(int ch);                   // 0x40f330
void Func_552b40();                                          // 0x552b40
void Func_59cbe0();                                          // 0x59cbe0
void CdStreamRead();                                         // 0x59cbf0
struct CMenuMgr_407 {
    void ShowMessage(const char* key, int a, int b); // 0x58cfd0 (thiscall on 0xc33938)
};
extern CMenuMgr_407 gMenu; // 0xc33938
extern char g_c07783;      // 0xc07783
extern int gNumRequests;   // 0x95c89c
// 0x4078a0
int IsStreamingBusy() {
    if (!g_c07783 && gNumRequests <= 5)
        return 0;
    return 1;
}

// a read failed: shows CDERROR and retries the channel until it loads
// 0x4078c0
void RetryLoadFile_4078c0(int ch) {
    Func_552b40();
    if (gChannelError != -1) {
        Func_59cbe0();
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
    CdStreamRead();
}

extern CStreamingInfo_407* gStreamingInfoBase_9dd090; // 0x9dd090
extern CStreamingInfo_407* gRequestedListHead_407;    // 0x95c840
extern CStreamingInfo_407* gRequestedListTail_407;    // 0x95c83c
extern CBaseModelInfo* gModelInfos_407[20000];        // 0xb12818
static CStreamingInfo_407* NextInList_407(CStreamingInfo_407* s) {
    return s->next == -1 ? 0 : &gStreamingInfoBase_9dd090[s->next];
}
struct CEntityV_408 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void CreateRwObject(); // +0x1c
};
struct CPtrNode_408 {
    CEntityV_408* item;
    CPtrNode_408* next;
};
extern int gCurrArea_408; // 0xbffbe4
// 0x4079d0
void InstanceSectorModels_4079d0(CPtrNode_408** list) {
    for (CPtrNode_408* node = *list; node;) {
        CEntity* entity = (CEntity*)node->item;
        node = node->next;
        unsigned char area = ((unsigned char*)&entity->m_ScanCode)[3];
        if ((area == gCurrArea_408 || area == 13) && !entity->m_rwObject)
            entity->CreateRwObject();
    }
}

extern CStreamingInfo_407 gStreamingInfo_408[26316]; // 0x95c8a0
// A model has an entry on disc when its recorded size is nonzero.
// 0x407a10
bool HasModelCdSize_407a10(int model) {
    if (gStreamingInfo_408[model].cdSize != 0)
        return true;
    return false;
}

extern CUpgradeLinks gUpgradeLinks_407; // 0xbc5e00
// Both a vehicle upgrade and any linked model must be loaded.
// 0x407a30
bool HasVehicleUpgradeLoaded(int id) {
    bool loaded = gStreamingInfo_408[id].loadState == 1;
    if (loaded) {
        int linked = gUpgradeLinks_407.FindOtherUpgrade(id);
        if (linked != -1)
            return gStreamingInfo_408[linked].loadState == 1 ? true : false;
    }
    return loaded;
}

extern char g_9dd0a0;            // 0x9dd0a0
extern int gLoadSceneArg_9dd0a4; // 0x9dd0a4
// 0x407cb0
void SetLoadSceneArg(int a) {
    g_9dd0a0 = 1;
    gLoadSceneArg_9dd0a4 = a;
}

extern char gPopulationEnabled; // 0x91407c
// 0x407cd0
void SetPopulationEnabled(char on) { gPopulationEnabled = on; }

extern unsigned char gStreamingInfoEnd_9dd096[]; // 0x9dd096 (one past the flags)

// Clear the selected flags for every streaming entry.
// 0x407ce0
void ClearStreamingFlags_407ce0(unsigned char mask) {
    CStreamingInfo_407* info = gStreamingInfo_408;
    do {
        info->flags &= ~mask;
        ++info;
    } while ((intptr_t)info + (int)offsetof(CStreamingInfo_407, flags) < (intptr_t)gStreamingInfoEnd_9dd096);
}

// 0x407d60
void Func_407d60() {}

// does a requested (or channel-loading) model use this anim block?
// 0x407d70
bool IsAnimBlockUsed_407d70(int block) {
    for (CStreamingInfo_407* s = NextInList_407(gRequestedListHead_407); s != gRequestedListTail_407;
         s = NextInList_407(s)) {
        int id = (int)(s - gStreamingInfo_408);
        if (id < 20000 && gModelInfos_407[id]->GetAnimFileIndex() == block)
            return true;
    }
    for (int i = 0; i < 16; i++) {
        int id = gChannels[0].modelIds[i];
        if (id != -1 && id < 20000 && gModelInfos_407[id]->GetAnimFileIndex() == block)
            return true;
        id = gChannels[1].modelIds[i];
        if (id != -1 && id < 20000 && gModelInfos_407[id]->GetAnimFileIndex() == block)
            return true;
    }
    return false;
}

// 0x407e80
void Func_407e80() {}

// 0x407e90
void Func_407e90() {}

extern unsigned g_914074;                         // 0x914074
extern unsigned gStreamMemUsed_95c898;            // 0x95c898
__declspec(noinline) bool Func_40e1a0(int flags); // 0x40e1a0: remove a least-used model
void Func_40e940(unsigned limit);                 // 0x40e940: delete objects behind the camera
extern int g_95c4a0_408;                          // 0x95c4a0: GTA3.IMG slot
extern int g_95c49c_408;                          // 0x95c49c: GTA_INT.IMG slot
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
struct CTxdDef_408 {
    void* txd;
    short refs;
    short parent;
    unsigned hash;
};
struct CTxdPool_408 {
    CTxdDef_408* objects;
    unsigned char* flags;
};
extern CTxdPool_408* gTxdPool_408;        // 0xd14018
extern char* gCurrentZoneInfo_c98fd8;     // 0xc98fd8
extern int g_c98fe0;                      // 0xc98fe0
extern int g_c98fe4;                      // 0xc98fe4
extern unsigned char gPedGroupChances[];  // 0xc98fe8: car group weights per zone type / time
extern char g_9e0c81;                     // 0x9e0c81
extern char g_9e0ca3;                     // 0x9e0ca3
extern char g_9e0c86_408;                 // 0x9e0c86
extern char g_9e0c87_408;                 // 0x9e0c87
extern char g_9e0c84;                     // 0x9e0c84
extern char g_9e0c9e;                     // 0x9e0c9e
extern char gStreamingLoaded_407[][0x14]; // 0x95c8b0: load state per model id
extern int gCopCars[5];                   // 0x914080
extern int gCopPeds[5];                   // 0x914094
extern int g_c3099c;                      // 0xc3099c
extern char g_9dd09a;                     // 0x9dd09a
// a loaded cop ped model: the current level's, else the first loaded of the first 4; -1 if none
// 0x407ea0
int GetLoadedCopPed() {
    int m = gCopPeds[g_c3099c];
    if (gStreamingLoaded_407[m][0] == 1)
        return m;
    for (int i = 0; i < 4; i++)
        if (gStreamingLoaded_407[gCopPeds[i]][0] == 1)
            return gCopPeds[i];
    return -1;
}

// a cop car model whose car and cop ped are loaded: the 5th pair first (when allowed), then the current
// level's, then any of the first 5 (4 without the 5th); -1 if none
// 0x407ef0
int GetLoadedCopCar(int noFifth) {
    int lvl = g_c3099c;
    if (g_9dd09a && !noFifth && gStreamingLoaded_407[gCopPeds[4]][0] == 1 && gStreamingLoaded_407[gCopCars[4]][0] == 1)
        return gCopCars[4];
    int car = gCopCars[lvl];
    if (gStreamingLoaded_407[gCopPeds[lvl]][0] == 1 && gStreamingLoaded_407[car][0] == 1)
        return car;
    int n = 5;
    if (noFifth)
        n = 4;
    for (int i = 0; i < n; i++)
        if (gStreamingLoaded_407[gCopPeds[i]][0] == 1 && gStreamingLoaded_407[gCopCars[i]][0] == 1)
            return gCopCars[i];
    return -1;
}

extern char g_9dd09b; // 0x9dd09b
// 0x407fb0
void Func_407fb0(char a0) { g_9dd09b = a0; }

extern int gRegionalPedModels_408[6];  // 0x9140e8
extern int gRegionalPedModelIndex_408; // 0x9dd0ec

// 0x407fc0
int Func_407fc0() { return g_9140b8[g_c3099c]; }

// 0x407fd0
int Func_407fd0() { return g_9140a8[g_c3099c]; }

// 0x407fe0
int Func_407fe0() { return g_9140d8[g_c3099c]; }

// 0x408000
int GetRegionalPedModel() {
    int index = gRegionalPedModelIndex_408;
    int model = gRegionalPedModels_408[index];
    if (gStreamingLoaded_407[model][0])
        return model;

    int level = g_c3099c;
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
int Func_408070() { return g_9140c8[g_c3099c]; }

// 0x408080
bool IsCarModelNeededInCurrentZone_408080(unsigned model) {
    char* zone = gCurrentZoneInfo_c98fd8;
    if (!zone)
        return false;
    if (g_9e0c81) {
        for (int i = 0; i < gPedGroupCounts[4]; i++)
            if (gPedGroups_c9c090[4][i] == model)
                return true;
        return false;
    }
    if (g_9e0ca3)
        return IsModelInGroup_4070f0(3, model);
    if (g_9e0c86_408)
        return IsModelInGroup_4070f0(0x1e, model);
    if (g_9e0c87_408)
        return IsModelInGroup_4070f0(0x1f, model);
    if (g_9e0c84)
        return IsModelInGroup_4070f0(0x20, model);
    if (g_9e0c9e)
        return IsModelInGroup_4070f0(0x21, model);
    int groupSet = g_c98fe4;
    int groupIndex = g_c98fe0 + groupSet * 2;
    unsigned char zoneType = (unsigned char)zone[0xf];
    int g = 0;
    unsigned char* w = gPedGroupChances + ((zoneType & 0x1f) + groupIndex * 0x14) * 0x12;
    for (; g < 0x12; g++, w++)
        if (*w > 0 && IsModelInGroup_4070f0(g, model))
            return true;
    for (g = 0; g < 10; ++g) {
        if ((unsigned char)zone[g] > 0 && IsModelInGroup_4070f0(g + 0x12, model))
            return true;
    }
    return false;
}

extern char gSpecialCharInfo_95df58[][0x14]; // 0x95df58: +0 load state (1 loaded)
// special character slot loaded
// 0x4081e0
bool Func_4081e0(int slot) { return gSpecialCharInfo_95df58[slot][0] == 1; }

// 0x408200
void Func_408200() {}

struct CIdList_4083 {
    void Add(short id);  // 0x62f5d0
    void Remove(int id); // 0x62f600
    short ids[23];
};
extern CIdList_4083 gSpecialCars_c9bcf0;                 // 0xc9bcf0
extern CIdList_4083 gAppropriateCars_c9bd50;             // 0xc9bd50
extern CIdList_4083 gInappropriateCars_c9bd20;           // 0xc9bd20
extern CIdList_4083 gGangCars_c9bd80[11];                // 0xc9bd80
extern CIdList_4083 gLoadedVehicles_4083;                // 0x95c80c
extern char* gModelInfos_4083[20000];                    // 0xb12818
char* FindPlayerVehicle_560da0(int player, bool remote); // 0x560da0
// the player's vehicle is of type 4, or of type 3 and faster than 0x8a1d10 (2D)
// 0x408210
bool IsPlayerVehicleFast_408210() {
    CVehicle* v = (CVehicle*)(FindPlayerVehicle_560da0(-1, false));
    if (((char*)v)) {
        int t = *(int*)(((char*)v) + 0x594);
        if (t == 4)
            return true;
        float* sp = (float*)(((char*)v) + 0x44);
        if (t == 3 && sqrt(sp[0] * sp[0] + sp[1] * sp[1]) > 0.1f)
            return true;
    }
    return false;
}

extern CStreamingInfo_407 gStreamingInfo_4082[]; // 0x95c8a0
// loaded and on a list
// 0x408270
int IsModelLoadedAndListed_408270(int id) {
    if (gStreamingInfo_4082[id].loadState == 1 && (gStreamingInfo_4082[id].next >= 0 || gStreamingInfo_4082[id].prev >= 0))
        return 1;
    return 0;
}

// a loaded vehicle model goes into the car lists it belongs to
// 0x408300
bool AddToLoadedVehiclesList_408300(int model) {
    gModelInfos_4083[model][0x50] = 0;
    CIdList_4083* l;
    for (int i = 0; i < gPedGroupCounts[29]; i++)
        if (gPedGroups_c9c090[29][i] == (unsigned)model) {
            l = &gSpecialCars_c9bcf0;
            goto add;
        }
    l = IsCarModelNeededInCurrentZone_408080(model) ? &gAppropriateCars_c9bd50 : &gInappropriateCars_c9bd20;
add:
    l->Add((short)model);
    for (int g = 0; g < 10; g++)
        for (int i = 0; i < gPedGroupCounts[18 + g]; i++)
            if (gPedGroups_c9c090[18 + g][i] == (unsigned)model) {
                gGangCars_c9bd80[g].Add((short)model);
                break;
            }
    gLoadedVehicles_4083.Add((short)model);
    return true;
}

// doubly linked list with a free list (nodes: item +0, next +4, prev +8): head +0, tail +0xc,
// free head +0x18, free tail +0x24
struct CLinkNode_408 {
    void* item;          // +0x0
    CLinkNode_408* next; // +0x4
    CLinkNode_408* prev; // +0x8
    void Remove() {
        prev->next = next;
        next->prev = prev;
    }
    void Insert(CLinkNode_408* n);
};
struct CLinkList_408 {
    CLinkNode_408 head, tail, freeHead, freeTail;
    __declspec(noinline) CLinkNode_408* Insert(void* const& item);
    void Remove(CLinkNode_408* node);
};
extern int gPedModelSlots[8]; // 0x95c7e8
// Search the loaded pedestrian model slots starting with the selected slot.
// 0x4082b0
int GetLoadedPedModel_4082b0(int start) {
    for (int i = 0; i < 8; ++i) {
        int model = gPedModelSlots[(i + start) % 8];
        if (model >= 0 && gStreamingInfo_408[model].loadState == 1)
            return model;
    }
    return 7;
}

// takes a free node, puts item in it and links it in after the head (0 if none is free)
// 0x4083b0
int Func_4083b0(int a0) {
    if (!g_b12818[a0]->field_8) {
        if (!(g_95c8a6[a0].field_0 & 6) && g_95c8a6[a0].field_a == 1) {
            return 1;
        }
        return 0;
    }
    return 0;
}

// 0x4084d0
int CUnk_4071e0_3::Func_4084d0(int a0) {
    if ((field_4[a0] & 128)) {
        return 0;
    }
    return field_0 + (a0 + a0 * 2) * 4;
}

// 0x408500
inline void CLinkNode_408::Insert(CLinkNode_408* node) {
    node->prev = prev;
    prev->next = node;
    node->next = this;
    prev = node;
}

// 0x408540
CLinkNode_408* CLinkList_408::Insert(void* const& item) {
    CLinkNode_408* n = freeHead.prev;
    if (n != &freeTail) {
        n->item = item;
        n->Remove();
        head.Insert(n);
        return n;
    }
    return 0;
}

// 0x408590
void CLinkList_408::Remove(CLinkNode_408* node) {
    node->Remove();
    freeHead.Insert(node);
}

struct CPedPoolSlot_4085d0 {
    char storage[0x7c4];
};
struct CPedPool_4085d0 : ObjectPool<CPedPoolSlot_4085d0> {
    CPedPoolSlot_4085d0* GetAtIndex(int i);
};

// 0x4085d0
CPedPoolSlot_4085d0* CPedPool_4085d0::GetAtIndex(int i) {
    return GetAt(i);
}

// 0x408600
float CVector::Magnitude() { return sqrt(x * x + y * y + z * z); }

// the dictionary of a txd slot (sic: a free slot reads address 0)
// 0x408640
int Func_408640(int a0) { return g_b12818[a0]->field_14; }

// 0x408660
bool IsTxdSlotOccupied_408660(int slot) {
    CTxdDef_408* entry = (gTxdPool_408->flags[slot] & 0x80) ? 0 : &gTxdPool_408->objects[slot];
    return entry != 0;
}

// 0x4086a0
void* GetTxdOfSlot_4086a0(int slot) {
    CTxdDef_408* s = (gTxdPool_408->flags[slot] & 0x80) ? 0 : &gTxdPool_408->objects[slot];
    return s->txd;
}

// a txd's parent slot (a free slot reads through NULL, sic)
// 0x4086d0
int GetTxdParent_4086d0(int slot) {
    CTxdDef_408* d = (gTxdPool_408->flags[slot] & 0x80) ? 0 : &gTxdPool_408->objects[slot];
    return d->parent;
}

// clears the image list and opens MODELS\GTA3.IMG and MODELS\GTA_INT.IMG
// 0x408720
void Func_408720() {
    for (int i = 0; i < 8; i++) {
        gImgs[i].name[0] = 0;
        gImgs[i].handle = 0;
    }
    g_95c4a0_408 = AddImage_408720("MODELS\\GTA3.IMG");
    g_95c49c_408 = AddImage_408720("MODELS\\GTA_INT.IMG");
}

extern CStreamingInfo_407* gLoadedList;           // 0x95c848: head of the loaded list
extern CStreamingInfo_407* gRequestedList_95c840; // 0x95c840: head of the requested list
extern int gNumPriorityRequests;                  // 0x95c78c
extern int gNumRequests;                          // 0x95c89c
extern CBaseModelInfo* gModelInfos_408[20000];    // 0xb12818
extern CPtrNode_408* gSectors_408[120 * 120][2];  // 0xc103f0
static void Instance_408(CPtrNode_408* n) {
    for (; n; n = n->next) {
        char* e = (char*)n->item;
        if (((unsigned char)e[0x2f] == gCurrArea_408 || (unsigned char)e[0x2f] == 0xd) && !*(int*)(e + 0x18))
            n->item->CreateRwObject();
    }
}

extern CDirectory* g_95c4c8;    // 0x95c4c8
extern int gMaxEntrySize;       // 0x95c88c
void RwFreeAlign(void* buffer); // 0x778740

// Frees the streaming buffer and the extra-object directory.
// 0x408850
void ShutdownStreaming_408850() {
    RwFreeAlign(gStreamingBuffers[0]);
    gMaxEntrySize = 0;
    delete reinterpret_cast<CStatic_541ba0*>(g_95c4c8);
}

// rw objects for the loaded entities of this area in the streaming square around pos
// 0x408890
void InstanceLoadedModels_408890(float* pos) {
    float r = gCurrArea_408 ? 40.0f : 80.0f;
    float xr = pos[0] - r;
    float xa = pos[0] + r;
    float yr = pos[1] - r;
    float ya = pos[1] + r;
    int x0 = (int)(float)floor((float)(xr / 50.0 + 60.0));
    x0 = x0 > 0 ? x0 : 0;
    int y0 = (int)(float)floor((float)(yr / 50.0 + 60.0));
    y0 = y0 > 0 ? y0 : 0;
    int x1 = (int)(float)floor((float)(xa / 50.0 + 60.0));
    if (x1 >= 0x77) x1 = 0x77;
    int y1 = (int)(float)floor((float)(ya / 50.0 + 60.0));
    if (y1 >= 0x77) y1 = 0x77;
    for (int j = y0; j <= y1; j++)
        for (int i = x0; i <= x1; i++) {
            int sx = i > 0 ? i : 0;
            if (sx >= 0x77) sx = 0x77;
            int sy = j > 0 ? j : 0;
            if (sy >= 0x77) sy = 0x77;
            int s = sx + sy * 120;
            Instance_408(gSectors_408[s][0]);
            Instance_408(gRepeatSectors_408[(i & 0xf) + (j & 0xf) * 0x10][2]);
            Instance_408(gSectors_408[s][1]);
        }
}

// requests a model id (model, txd, col, ipl, ...): flag 0x10 = priority; a not-loaded one goes on the
// requested list with its txd / anim block, a loaded one moves to the front of the loaded list
// 0x408b00
void RequestModel_408b00(int id, int flags) {
    CStreamingInfo_407& s = gStreamingInfo_408[id];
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
                gStreamingInfoBase_9dd090[s.next].prev = s.prev;
                gStreamingInfoBase_9dd090[s.prev].next = s.next;
                s.next = -1;
                s.prev = -1;
                if ((id >= 20000 || (gModelInfos_408[id]->GetModelType() != 7 &&
                                     gModelInfos_408[id]->GetModelType() != 6)) &&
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
                CBaseModelInfo* m = gModelInfos_408[id];
                RequestTxd_4072a0(m->m_nTxdIndex, flags);
                int anim = m->GetAnimFileIndex();
                if (anim != -1)
                    RequestAnim(anim, 8);
            } else if (id < 25000) {
                int parent = GetTxdParent_4086d0(id - 20000);
                if (parent != -1)
                    RequestTxd_4072a0(parent, flags);
            }
            s.AddToList(gRequestedList_95c840);
            gNumRequests++;
            if (flags & 0x10)
                gNumPriorityRequests++;
            break;
    }
    s.flags = 0;
    s.flags |= (unsigned char)flags;
    s.loadState = 2;
}

extern int gNumPedModels;               // 0x95c79c
extern int gPedModelSlots[8];           // 0x95c7e8
extern int gMemoryUsed_95c898;          // 0x95c898
void RemoveCarModel_4083f0(int id);     // 0x4083f0
void RemoveTxd(int slot);               // 0x7664d0
void RemoveCol_41b4c0(int slot);        // 0x41b4c0
void RemoveIpl_404c00(int slot);        // 0x404c00
extern CPathFind gPaths_408;            // 0x9e6a90
void RemoveAnimBlock_4de0d0(int block); // 0x4de0d0
struct CStreamedScriptRemoval_407 {
    void Remove(int index); // 0x4760e0
};
extern CStreamedScriptRemoval_407 gStreamedScriptRemoval_407; // 0xabf4d0
void Func_761230();                                           // 0x761230
// unloads a model id (whatever it is), takes it off the lists and channels
// 0x408cd0 target: ?RemoveModel_408cd0@@YAXH@Z
__declspec(noinline) void RemoveModel_408cd0(int id) {
    if (!gStreamingInfo_408[id].loadState)
        return;
    if (gStreamingInfo_408[id].loadState == 1) {
        if (id < 20000) {
            CBaseModelInfo* m = gModelInfos_408[id];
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
        else if (id < 0x62a7)
            RemoveCol_41b4c0(id - 25000);
        else if (id < 0x63a7)
            RemoveIpl_404c00(id - 0x62a7);
        else if (id < 0x63e7)
            gPaths_408.UnLoadNodes(id - 0x63a7);
        else if (id < 0x649b)
            RemoveAnimBlock_4de0d0(id - 0x63e7);
        else if (id > 0x6675)
            gStreamedScriptRemoval_407.Remove(id - 0x6676);
        gMemoryUsed_95c898 -= gStreamingInfo_408[id].cdSize * 0x800;
    }
    if (gStreamingInfo_408[id].next == -1) {
        if (gStreamingInfo_408[id].loadState == 3)
            for (int i = 0; i < 16; i++)
                for (int ch = 0; ch < 2; ch++)
                    if (gChannels[ch].modelIds[i] == id)
                        gChannels[ch].modelIds[i] = -1;
    } else {
        if (gStreamingInfo_408[id].loadState == 2) {
            gNumRequests--;
            if (gStreamingInfo_408[id].flags & 0x10) {
                gStreamingInfo_408[id].flags &= 0xef;
                gNumPriorityRequests--;
            }
        }
        gStreamingInfoBase_9dd090[gStreamingInfo_408[id].next].prev = gStreamingInfo_408[id].prev;
        gStreamingInfoBase_9dd090[gStreamingInfo_408[id].prev].next = gStreamingInfo_408[id].next;
        gStreamingInfo_408[id].next = -1;
        gStreamingInfo_408[id].prev = -1;
    }
    if (gStreamingInfo_408[id].loadState == 4) {
        if (id < 20000)
            Func_761230();
        else if (id < 25000)
            RemoveTxd(id - 20000);
        else if (id < 0x62a7)
            RemoveCol_41b4c0(id - 25000);
        else if (id < 0x63a7)
            RemoveIpl_404c00(id - 0x62a7);
        else if (id > 0x63e6 && id < 0x649b)
            RemoveAnimBlock_4de0d0(id - 0x63e7);
        else if (id > 0x6675)
            gStreamedScriptRemoval_407.Remove(id - 0x6676);
    }
    gStreamingInfo_408[id].loadState = 0;
}

extern char g_bd6f3e_409; // 0xbd6f3e
// 0x40d380
void RemoveTxdAndModels_40d380(int slot) { RemoveModel_d10_408cd0(slot + 20000); }

// 0x40d3a0
void Func_40d3a0(int block) { RemoveModel_d10_408cd0(block + 0x63e7); }

// 0x40d3c0
void ClearStreamedScriptFlag_40d3c0(int script) { ClearModelFlag4_4758_408cd0(script + 0x6676); }

// 0x95c93c = gStreamingInfo_408[7].loadState: used through the array (one name, no alias assumption)
struct RwMemory_409 {
    void* start;
    unsigned length;
};
void* RwStreamInitialize_409(void* stream, int owns, int type, int access, void* data); // 0x821020 (RenderWare)
int RwStreamClose(void* s, void* data);                                                 // 0x821630 (RenderWare)
bool FinishLoadClumpFile_547500(void* stream, int id);                                  // 0x547500
bool AddToLoadedVehiclesList_408300(int id);                                            // 0x408300
void RemoveTxdRef(int slot);                                                            // 0x7660d0
void AddTxdRef(int slot);                                                               // 0x766060
void SetCurrentTxd(int slot);                                                           // 0x766020
void RemoveAnimBlockRef_4de180(int block);                                              // 0x4de180
bool FinishLoadTxd_766480(int slot, void* stream);                                      // 0x766480
extern char g_95c4a4_409[];                                                             // 0x95c4a4: the memory RwStream
// 0x409010
void RequestVehicleUpgrade(int id, int flags) {
    RequestModel_408b00(id, flags);
    int linked = gUpgradeLinks_407.FindOtherUpgrade(id);
    if (linked != -1)
        RequestModel_408b00(linked, flags);
}

// the second half of a model too big for one channel buffer (load state 4)
// 0x409050
bool FinishLoadingLargeFile_409050(char* buf, int id) {
    if (gStreamingInfo_408[id].loadState != 4) {
        if (id < 20000)
            gModelInfos_408[id]->RemoveRef();
        return false;
    }
    RwMemory_409 mem;
    mem.start = buf;
    mem.length = gStreamingInfo_408[id].cdSize << 0xb;
    SetLastError(0);
    void* st = RwStreamInitialize_409(g_95c4a4_409, 0, 3, 1, &mem);
    bool ok;
    if (id < 20000) {
        CBaseModelInfo* m = gModelInfos_408[id];
        short txd = m->m_nTxdIndex;
        SetCurrentTxd(txd);
        ok = false;
        if (FinishLoadClumpFile_547500(st, id))
            ok = AddToLoadedVehiclesList_408300(id);
        m->RemoveRef();
        RemoveTxdRef(txd);
        if (m->GetAnimFileIndex() != -1)
            RemoveAnimBlockRef_4de180(m->GetAnimFileIndex());
    } else if (id < 25000) {
        AddTxdRef(id - 20000);
        ok = FinishLoadTxd_766480(id - 20000, st);
        RemoveTxdRef(id - 20000);
    } else
        ok = (char)(id >> 24) != 0; // sic: the byte the original leaves in the flag
    RwStreamClose(st, &mem);
    gMemoryUsed_95c898 += gStreamingInfo_408[id].cdSize * 0x800;
    gStreamingInfo_408[id].loadState = 1;
    if (!ok) {
        RemoveModel_408cd0(id);
        RequestModel_408b00(id, gStreamingInfo_408[id].flags);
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
    CStreamingInfo_407* s = NextInList_407(gRequestedListHead_407);
    if (s != gRequestedListTail_407) {
        do {
            int id = (int)(s - gStreamingInfoBase_9dd090);
            CStreamingInfo_407* nx = NextInList_407(s);
            if (!onlyPriority || !gNumPriorityRequests || (s->flags & 0x10)) {
                if (id < 20000) {
                    int txd = gModelInfos_408[id]->m_nTxdIndex;
                    unsigned char st = gStreamingInfo_408[txd + 20000].loadState;
                    if (st != 1 && st != 3) {
                        RequestModel_408b00(txd + 20000, gStreamingInfo_408[id].flags);
                        s = nx;
                        continue;
                    }
                    int anim = gModelInfos_408[id]->GetAnimFileIndex();
                    if (anim != -1) {
                        st = gStreamingInfo_408[anim + 0x63e7].loadState;
                        if (st != 1 && st != 3) {
                            RequestModel_408b00(anim + 0x63e7, 8);
                            s = nx;
                            continue;
                        }
                    }
                } else if (id < 25000) {
                    int parent = GetTxdParent_4086d0(id - 20000);
                    if (parent != -1) {
                        parent += 20000;
                        unsigned char st = gStreamingInfo_408[parent].loadState;
                        if (st != 1 && st != 3) {
                            RequestModel_408b00(parent, 8);
                            s = nx;
                            continue;
                        }
                    }
                } else if ((unsigned)(id - 0x63e7) < 0xb4 && (g_bd6f3e_409 || gStreamingInfo_408[7].loadState != 1)) {
                    s = nx;
                    continue;
                }
                CStreamingInfo_407& si = gStreamingInfo_408[id];
                unsigned p = gImgHandles_95c4fc_407[si.img * 0xc] + si.cdOffset;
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
        } while (s != gRequestedListTail_407);
        if (bestId != -1)
            return bestId;
    }
    if (lowestId == -1 && gNumPriorityRequests) {
        gNumPriorityRequests = 0;
        return GetNextFileOnCd_4091c0(pos, false);
    }
    return lowestId;
}

struct CEntityV_409 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void DeleteRwObject(); // +0x20
};
struct CPtrNode_409 {
    CEntityV_409* item;
    CPtrNode_409* next;
};
extern CPtrNode_409* gSectors_c103f0[120 * 120][2];     // 0xc103f0: buildings, dummies
extern CPtrNode_409* gRepeatSectors_c2c5f8[16 * 16][3]; // 0xc2c5f8
static void DeleteRwObjects_409(CPtrNode_409* n) {
    while (n) {
        CEntityV_409* e = n->item;
        n = n->next;
        if (!(((CEntity*)e)->m_flags & 0x2400)) // the sector lists hold CEntity (their flags dword is +0x1c)
            e->DeleteRwObject();
    }
}
// every streamed entity of the world drops its rw object (not flagged 0x2400: kept / big buildings)
// 0x409450
void DeleteAllRwObjects_409450() {
    for (int y = 0; y < 120; y++)
        for (int x = 0; x < 120; x++) {
            int cy = y < 0 ? 0 : y > 0x76 ? 0x77
                                          : y;
            int cx = x < 0 ? 0 : x > 0x76 ? 0x77
                                          : x;
            DeleteRwObjects_409(gSectors_c103f0[cy + cx * 120][0]);
            DeleteRwObjects_409(gRepeatSectors_c2c5f8[(x & 0xf) * 0x10 + (y & 0xf)][0]);
            DeleteRwObjects_409(gSectors_c103f0[cy + cx * 120][1]);
        }
}
struct CPool_409 {
    char* objects;
    signed char* flags;
    int size;
};
extern CPool_409* gDummyPool_c018b0;                    // 0xc018b0 (0x38 per dummy)
extern RwCamera* g_bfcd9c;                              // 0xbfcd9c (+0x84: the streaming area)
bool IsEntityInRange(char* e, float* pos, float range); // 0x56b070
void RequestModel_409(int id, int flags);               // 0x408b00
// requests the models of dummies flagged 0x100 that are in range of pos
// 0x4097e0
void RequestDummyModelsNear_4097e0(float* pos) {
    CPool_409* p = gDummyPool_c018b0;
    float range = g_bfcd9c->farPlane;
    for (int i = p->size; i;) {
        i--;
        if (p->flags[i] & 0x80)
            continue;
        char* d = p->objects + i * 0x38;
        if (d && (*(unsigned*)(d + 0x1c) & 0x100) && IsEntityInRange(d, pos, range))
            RequestModel_409(*(short*)(d + 0x22), 0);
    }
}

extern CLinkList_408 gRwObjectList; // 0x9dd0b8: entities with a RW object
struct CEntityV_409a {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void DeleteRwObject(); // +0x20
};
struct CEntityV_4098 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void DeleteRwObject(); // +0x20
};
struct CPool_4098 {
    char* objects;
    signed char* flags;
    int size;
};
extern CPool_4098* gBuildingPool_4098; // 0xc018b0 (0x38)
extern CPool_4098* gObjectPool_4098;   // 0xc018b4 (0x19c)
extern CPool_4098* gDummyPool;         // 0xc018b8 (0x38)
// 0x409750
void RemoveUnusedBuildingModels_409750() {
    CPool_4098* pool = gBuildingPool_4098;
    for (int i = pool->size; i;) {
        --i;
        CEntity* entity = (pool->flags[i] & 0x80) ? 0 : (CEntity*)(pool->objects + i * 0x38);
        if (entity && (entity->m_flags & 0x100)) {
            CUnk_4071e0* model = g_b12818[entity->m_modelIndex];
            if (!(entity->m_flags & 0x2000)) {
                entity->DeleteRwObject();
                if (!model->field_8)
                    RemoveModel_408cd0(entity->m_modelIndex);
            }
        }
    }
}

// deletes the RW objects of buildings, objects (type +0x13c == 1) and dummies outside the area (and not 13)
// 0x409870
void DeleteRwObjectsNotInArea(int area) {
    CPool_4098* p = gBuildingPool_4098;
    for (int i = p->size; i;) {
        i--;
        char* e;
        if (!(p->flags[i] & 0x80) && (e = p->objects + i * 0x38) && *(int*)(e + 0x18)) {
            unsigned char a = e[0x2f];
            if (a != area && a != 13 && !(*(unsigned*)(e + 0x1c) & 0x2100))
                ((CEntityV_4098*)e)->DeleteRwObject();
        }
    }
    p = gObjectPool_4098;
    for (int i = p->size; i;) {
        i--;
        char* e;
        if (!(p->flags[i] & 0x80) && (e = p->objects + i * 0x19c) && *(int*)(e + 0x18)) {
            unsigned char a = e[0x2f];
            if (a != area && a != 13 && !(*(unsigned*)(e + 0x1c) & 0x2000) && e[0x13c] == 1)
                ((CEntityV_4098*)e)->DeleteRwObject();
        }
    }
    p = gDummyPool;
    for (int i = p->size; i;) {
        i--;
        char* e;
        if (!(p->flags[i] & 0x80) && (e = p->objects + i * 0x38) && *(int*)(e + 0x18)) {
            unsigned char a = e[0x2f];
            if (a != area && a != 13 && !(*(unsigned*)(e + 0x1c) & 0x2000))
                ((CEntityV_4098*)e)->DeleteRwObject();
        }
    }
}

// links an entity with a RW object into the list (entity types 2 and 3 are not kept); when the
// list is full, the RW object of the oldest entity without flags 0x2400 is deleted first
// 0x409a30
CLinkNode_408* GetLodIndex(void* e) {
    char t = *((char*)e + 0x36) & 7;
    if (t == 3 || t == 2)
        return 0;
    CLinkNode_408* n = gRwObjectList.freeHead.prev;
    if (n != &gRwObjectList.freeTail) {
        n->item = e;
        n->Remove();
        gRwObjectList.head.Insert(n);
        return n;
    }
    CLinkNode_408* l = gRwObjectList.tail.next;
    for (; l != &gRwObjectList.head; l = l->next) {
        CEntity* o = (CEntity*)l->item;
        if (!(o->m_flags & 0x2400)) {
            ((CEntityV_409a*)o)->DeleteRwObject();
            break;
        }
    }
    return gRwObjectList.Insert(e);
}

extern CLinkNode_408* gRwObjectListCursor_95c498; // 0x95c498
// 0x409af0
void ResetRwObjectListCursor() { gRwObjectListCursor_95c498 = &gRwObjectList.head; }

// the node moves in front of the cursor and becomes the cursor
// 0x409b00
void SetTxdCurrent(CLinkNode_408* n) {
    CLinkNode_408* c;
    if (n && n != (c = gRwObjectListCursor_95c498)) {
        n->Remove();
        c->Insert(n);
        gRwObjectListCursor_95c498 = n;
    }
}

// the node goes back to the free list (the cursor steps past it first)
// 0x409b50
void RemoveTxdRef_409b50(CLinkNode_408* n) {
    if (n) {
        if (n == gRwObjectListCursor_95c498)
            gRwObjectListCursor_95c498 = gRwObjectListCursor_95c498->next;
        n->Remove();
        gRwObjectList.freeHead.Insert(n);
    }
}

extern unsigned short gScanCode_c100c0; // 0xc100c0
CPed* FindPlayerPed(int player);        // 0x560ee0
// 0x409db0
bool RemoveUnusedSectorModels_409db0(CPtrNode_408** list, int limit) {
    CPtrNode_408* node = *list;
    if (node) {
        unsigned short code = gScanCode_c100c0;
        do {
            CEntity* entity = (CEntity*)node->item;
            node = node->next;
            unsigned short& scanned = *(unsigned short*)&entity->m_ScanCode;
            if (scanned != code) {
                if (entity->m_flags & 0x2400) {
                    scanned = code;
                } else if ((scanned = code, entity->m_rwObject)) {
                    int model = entity->m_modelIndex;
                    if (gStreamingInfo_408[model].next != -1 && ((intptr_t)FindPlayerPed(-1)->field_584) != (intptr_t)entity) {
                        entity->DeleteRwObject();
                        if (!g_b12818[model]->field_8) {
                            RemoveModel_408cd0(model);
                            if (gMemoryUsed_95c898 < limit)
                                return true;
                        }
                    }
                }
                code = gScanCode_c100c0;
            }
        } while (node);
    }
    return false;
}

// 0x409e50
bool RemoveNonvisibleSectorModels_409e50(CPtrNode_408** list, int limit) {
    CPtrNode_408* node = *list;
    if (node) {
        unsigned short code = gScanCode_c100c0;
        do {
            CEntity* entity = (CEntity*)node->item;
            node = node->next;
            unsigned short& scanned = *(unsigned short*)&entity->m_ScanCode;
            if (scanned != code) {
                if (entity->m_flags & 0x2400) {
                    scanned = code;
                } else if ((scanned = code, entity->m_rwObject) &&
                           (!entity->IsVisibleOnScreen() || (entity->m_flags & 0x20000))) {
                    int model = entity->m_modelIndex;
                    if (gStreamingInfo_408[model].next != -1) {
                        entity->DeleteRwObject();
                        if (!g_b12818[model]->field_8) {
                            RemoveModel_408cd0(model);
                            if (gMemoryUsed_95c898 < limit)
                                return true;
                        }
                    }
                }
                code = gScanCode_c100c0;
            }
        } while (node);
    }
    return false;
}

// is the txd still needed by a requested (or channel-loading) model or txd?
// 0x409ef0
bool IsTxdUsedByRequests_409ef0(int txd) {
    for (CStreamingInfo_407* s = NextInList_407(gRequestedListHead_407); s != gRequestedListTail_407;
         s = NextInList_407(s)) {
        int id = (int)(s - gStreamingInfoBase_9dd090);
        if (id < 20000) {
            if (gModelInfos_408[id]->m_nTxdIndex == txd)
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
                t = gModelInfos_408[id]->m_nTxdIndex;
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

struct RwChunkHeader_40d {
    int type, length, version, buildNum, isComplex;
};
int RwStreamReadChunkHeaderInfo_821da0(void* s, RwChunkHeader_40d* h); // 0x821da0 (RenderWare)
void* RtDictSchemaStreamReadDict_803a50(void* schema, void* stream);   // 0x803a50 (RenderWare)
void RtDictSchemaSetCurrentDict_803700(void* schema, void* dict);      // 0x803700 (RenderWare)
void RtDictDestroy_803940(void* dict);                                 // 0x803940 (RenderWare)
extern char gUVAnimSchema_956690[];                                    // 0x956690
bool LoadAtomicFromStream_547280(void* stream, int id);                // 0x547280
bool LoadClumpFromStream_547360(void* stream, int id);                 // 0x547360
void AddAnimBlockRef(int block);                                       // 0x4de140
void* GetTxdOfSlot_4086a0(int slot);                                   // 0x4086a0
bool LoadTxd_766410(int slot, void* stream);                           // 0x766410 (TxdStore.cpp)
bool StartLoadTxd_765f80(int slot, void* stream);                      // 0x765f80
bool LoadCol_41b460(int slot, char* buf, int size);                    // 0x41b460
bool LoadIpl_406140(int slot, char* buf, int size);                    // 0x406140
extern CPathFind gPaths_40d;                                           // 0x9e6a90
void LoadAnimFile(void* stream, bool a, int b);                        // 0x4dea80
void CreateAnimAssocGroups();                                          // 0x4dde40
void LoadCarRecording_45ef00(void* stream, int id, int size);          // 0x45ef00
extern CStreamedScripts gStreamedScripts_407;                          // 0xabf4d0
extern char gAnimBlocks_bd4ba0[][0x20];                                // 0xbd4ba0: +0 of each 0x20-byte anim block (+0x10 of the record)
// the model may be removed again: off the "keep" flag (2); already loaded ones go back on the
// loaded list, others are removed unless still wanted (8)
// 0x40a060
void SetModelIsDeletable_40a060(int id) {
    CStreamingInfo_407& s = gStreamingInfo_408[id];
    s.flags &= 0xfd;
    if (s.flags & 4)
        return;
    if (s.loadState == 1) {
        if (s.next == -1)
            s.AddToList(gLoadedList);
    } else if (!(s.flags & 8))
        RemoveModel_408cd0(id);
}

extern CBaseModelInfo* gModelInfos_40a[20000]; // 0xb12818
// the same for the model's txd
// 0x40a0c0
void SetModelTxdIsDeletable(int id) {
    int t = gModelInfos_40a[id]->m_nTxdIndex + 20000;
    gStreamingInfo_408[t].flags &= 0xfd;
    unsigned char f = gStreamingInfo_408[t].flags;
    if (f & 4)
        return;
    if (gStreamingInfo_408[t].loadState == 1) {
        if (gStreamingInfo_408[t].next == -1)
            gStreamingInfo_408[t].AddToList(gLoadedList);
    } else if (!(f & 8))
        RemoveModel_408cd0(t);
}

struct CObjectV_40a {
    virtual void DeletingDtor(unsigned flags);
};
struct CPool_40a {
    char* objects;
    signed char* flags;
    int size;
};
extern CPool_40a* gPedPool;        // 0xc018a8
extern CPool_40a* gObjectPool_40a; // 0xc018b4
struct CTxdPool_40a {
    char* objects;
    signed char* flags;
};
extern CTxdPool_40a* gTxdPool_40a;             // 0xd14018
extern char gStreamingInfo_40a[][0x14];        // 0x95c8a0
unsigned HashKeyUpper(const char* s);          // 0x54d090
void RemovePed(char* ped);                     // 0x48b780
void WorldRemove(void* e);                     // 0x57c480
void RemoveReferencesToDeletedObject(void* e); // 0x57e7e0
void AddTxdRef_40a(int slot);                  // 0x766060
void RemoveTxdRef(int slot);                   // 0x7660d0
int FindTxdSlot(const char* name);             // 0x765ea0
void RemoveModel_40a(int id);                  // 0x408cd0
void RemoveModel_40a1(int id);                 // 0x408cd0 (alias: the original calls it)
// the model and then its txd lose flag 4; unless kept (2), loaded ones go back on the loaded list,
// others are removed unless still wanted (8)
// 0x40a130
void ClearModelFlag4(int id) {
    for (;;) {
        gStreamingInfo_408[id].flags &= 0xfb;
        if (!(gStreamingInfo_408[id].flags & 2)) {
            if (gStreamingInfo_408[id].loadState == 1) {
                if (gStreamingInfo_408[id].next == -1)
                    gStreamingInfo_408[id].AddToList(gLoadedList);
            } else if (!(gStreamingInfo_408[id].flags & 8))
                RemoveModel_408cd0(id);
        }
        if (id >= 20000)
            break;
        id = gModelInfos_40a[id]->m_nTxdIndex + 20000;
    }
}

// a special model (player / cutscene peds, objects) streamed from its own cd image entry under the
// given name: users of the old model removed, the txd of that name (or "generic") used
// 0x40a1a0
void RequestSpecialModel(int id, const char* name, int flags) {
    CBaseModelInfo* mi = gModelInfos_40a[id];
    unsigned key = mi->m_nKey;
    char* si = gStreamingInfo_40a[id];
    if (HashKeyUpper(name) == key && *(int*)(si + 0xc)) {
        RequestModel_408b00(id, flags);
        si[6] |= 0x80;
        return;
    }
    if (mi->m_nRefCount > 0) {
        for (int i = gPedPool->size; i;) {
            i--;
            if (mi->m_nRefCount < 1)
                break;
            CPed* p = (CPed*)(gPedPool->objects + i * 0x7c4);
            if (!(gPedPool->flags[i] & 0x80) && ((char*)p) && p->m_modelIndex == id && !((CPed*)((char*)p))->IsPlayer() && ((CPed*)((char*)p))->CanBeDeleted())
                RemovePed(((char*)p));
        }
        for (int i = gObjectPool_40a->size; i;) {
            i--;
            if (mi->m_nRefCount < 1)
                break;
            CObject* o = (CObject*)(gObjectPool_40a->objects + i * 0x19c);
            if (!(gObjectPool_40a->flags[i] & 0x80) && ((char*)o) && o->m_modelIndex == id && ((CObject*)((char*)o))->CanBeDeleted()) {
                WorldRemove(((char*)o));
                RemoveReferencesToDeletedObject(((char*)o));
                ((CObjectV_40a*)((char*)o))->DeletingDtor(1);
            }
        }
    }
    unsigned oldKey = mi->m_nKey;
    mi->m_nKey = HashKeyUpper(name);
    CBaseModelInfo* other = 0;
    for (int i = 0; i < 20000; i++) {
        CBaseModelInfo* m = gModelInfos_40a[i];
        if (m && m->m_nKey == oldKey)
            other = m;
    }
    int txd;
    if (other && (txd = other->m_nTxdIndex) != -1 && *(int*)(!(gTxdPool_40a->flags[txd] & 0x80) ? gTxdPool_40a->objects + txd * 0xc : 0)) {
        AddTxdRef_40a(txd);
        RemoveModel_40a(id);
        RemoveTxdRef(txd);
    } else
        RemoveModel_40a(id);
    unsigned offset, size;
    g_95c4c8->FindItem(name, &offset, &size);
    mi->ClearTexDictionary();
    mi->SetTexDictionary(FindTxdSlot(name) == -1 ? "generic" : name);
    *(unsigned*)(si + 8) = offset & 0xffffff;
    *(unsigned*)(si + 0xc) = size;
    si[7] = (char)(offset >> 24);
    *(unsigned short*)(si + 4) = 0xffff;
    RequestModel_408b00(id, flags);
    si[6] |= 0x80;
}

void RemoveModel_40a5(int id);             // 0x408cd0
void RequestModel_40a5(int id, int flags); // 0x408b00
// requests a model from a given image position (offset | img << 24) and size; one at another position
// is removed and repositioned first
// 0x40a520
void RequestFile(int id, unsigned pos, int size, int img, int flags) {
    unsigned full = pos | (img << 24);
    if (gStreamingInfo_408[id].cdSize && gImgHandles_95c4fc_407[gStreamingInfo_408[id].img * 0xc] + gStreamingInfo_408[id].cdOffset == full && gStreamingInfo_408[id].cdSize == size) {
        RequestModel_40a5(id, flags);
        return;
    }
    RemoveModel_40a5(id);
    gStreamingInfo_408[id].cdOffset = full & 0xffffff;
    gStreamingInfo_408[id].cdSize = size;
    gStreamingInfo_408[id].img = img;
    RequestModel_40a5(id, flags);
}

// 0x40a5b0
void Func_40a5b0() {
    RequestModel_408b00(0x15a, 2);
    RequestModel_408b00(0x14e, 2);
    RequestModel_408b00(0x159, 2);
}

extern int gCopCars[5];         // 0x914080
extern int gCopPeds[5];         // 0x914094
extern int g_bffbe4_40a;        // 0xbffbe4
extern char g_9dd09a;           // 0x9dd09a
extern char g_9dd09b;           // 0x9dd09b
extern unsigned g_9dd09c_40a;   // 0x9dd09c
extern unsigned gTimeMs;        // 0xc0fd74
char* FindPlayerPed_40a(int i); // 0x560f00
// keeps the cop ped and car of the level loaded (with wanted level <= 2 the level switches to the
// country-cop set 4 now and then), the other levels' ones may go
// SetModelIsDeletable_40a060 as the original inlines it in StreamCopModels (streaming index id)
static __forceinline void IsDeletableInline_40a5e0(int id) {
    CStreamingInfo_407& s = gStreamingInfo_408[id];
    s.flags &= 0xfd;
    if (!(s.flags & 4)) {
        if (s.loadState == 1) {
            if (s.next == -1)
                s.AddToList(gLoadedList);
        } else if (!(s.flags & 8))
            RemoveModel_408cd0(id);
    }
}

// 0x40a5e0
void StreamCopModels_40a5e0(int level) {
    unsigned now;
    if (g_bffbe4_40a)
        return;
    if (!FindPlayerPed_40a(-1) || *(int*)(FindPlayerPed_40a(-1) + 0x2c) >= 3 || !level || g_9dd09b)
        g_9dd09a = 0;
    else {
        now = gTimeMs;
        if (g_9dd09c_40a < now) {
            g_9dd09a = !g_9dd09a;
            g_9dd09c_40a = RandomRange(30000, 50000) + now;
        }
        if (g_9dd09a)
            level = 4;
    }
    if (gStreamingInfo_408[gCopPeds[level]].loadState == 1 &&
        gStreamingInfo_408[gCopCars[level]].loadState == 1) {
        for (int i = 0; i < 4; i++) {
            if (i != level) {
                if (level != 4) {
                    SetModelIsDeletable_40a060(gCopPeds[i]);
                    SetModelTxdIsDeletable(gCopPeds[i]);
                }
                SetModelIsDeletable_40a060(gCopCars[i]);
                IsDeletableInline_40a5e0(gModelInfos_40a[gCopCars[i]]->m_nTxdIndex + 20000);
            }
        }
    }
    RequestModel_408b00(gCopPeds[level], 2);
    RequestModel_408b00(gCopCars[level], 2);
}

struct CEntityV_40d {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void CreateRwObject(); // +0x1c
};
struct CPtrNode_40d {
    char* item;
    CPtrNode_40d* next;
};
extern char gStreamingLoaded_95c8b0[][0x14];                // 0x95c8b0: load state (1 = loaded) per model
extern CBaseModelInfo* gModelInfos_40d[];                   // 0xb12818
extern int gCurrArea_40d;                                   // 0xbffbe4
extern float g_bfc538;                                      // 0xbfc538
bool GetIsTimeInRange(unsigned char on, unsigned char off); // 0x53aff0
void RequestModel_40d(int id, int flags);                   // 0x408b00
// an entity of a sector list wanted now (not yet loaded, streamed, this area, visible at this hour)
static __forceinline CBaseModelInfo* WantedModel_40d(char* e) {
    if (*(unsigned short*)(e + 0x2c) == gScanCode_c100c0)
        return 0;
    *(short*)(e + 0x2c) = gScanCode_c100c0;
    unsigned f = *(unsigned*)(e + 0x1c);
    if (gStreamingLoaded_95c8b0[*(short*)(e + 0x22)][0] == 1 || (f & 0x400) || ((unsigned char)e[0x2f] != gCurrArea_40d && (unsigned char)e[0x2f] != 0xd) || (f & 0x80000) || !((char)f < 0))
        return 0;
    CBaseModelInfo* mi = gModelInfos_40d[*(short*)(e + 0x22)];
    unsigned char* t = (unsigned char*)mi->GetTimeInfo();
    if (t && !GetIsTimeInRange(t[0], t[1]))
        return 0;
    return mi;
}
static void RequestEntityModel_40d(char* e, CBaseModelInfo* mi, int flags) {
    if (mi->m_pRwObject && !*(int*)(e + 0x18))
        ((CEntityV_40d*)e)->CreateRwObject();
    RequestModel_40d(*(short*)(e + 0x22), flags);
}
bool IsPlayerVehicleFast_40c6();                         // 0x408210
void Func_40c4a0();                                      // 0x40c4a0
void StreamGangs(int unused);                            // 0x40b630
void ResortCarLists_40bc10();                            // 0x40bc10
extern CIdList gAppropriateCars_40c6;                    // 0xc9bd50
extern unsigned gFrameCounter;                           // 0xc0fd40
extern char* gCurrentZoneInfo_40c6;                      // 0xc98fd8
extern int gLastZoneType_9dd0f4;                         // 0x9dd0f4
extern CIdList gSpecialCars_40c4;                        // 0xc9bcf0
extern char g_9dd098;                                    // 0x9dd098
extern char g_95e980_40c4;                               // 0x95e980
extern char g_95eae8_40c4;                               // 0x95eae8
extern int gLastAltModel_9dd0f0;                         // 0x9dd0f0
bool IsCarModelNeededInCurrentZone_40c4(unsigned model); // 0x408080
int ChooseCarModelFromGroup_40c4(int group);             // 0x422ae0
int ChooseCarGroup();                                    // 0x62ddf0
void RequestModel_40c4(int id, int flags);               // 0x408b00
void AddToAppropriateCars(int id);                       // 0x62f1e0
void AddGangNearPosition(unsigned* mask);                // 0x446c00
void RequestModel_40b6(int id, int flags);               // 0x408b00
// list of up to 23 model ids (0x62f590..0x62f660, unit_62d160.cpp)
struct CIdList_40b {
    void Clear();       // 0x62f590
    void Add(short id); // 0x62f5d0
    int Get(int i);     // 0x62f650
    int Count();        // 0x62f660
    void SortByUsage(); // 0x62f890
    short ids[23];
};
extern CIdList_40b gAppropriateCars_40b;   // 0xc9bd50
extern CIdList_40b gInappropriateCars_40b; // 0xc9bd20
struct CGangInfo_40b {
    int pedGroup;
    int pad[2];
}; // 0xc bytes
extern CGangInfo_40b gPedTypeGroups[10];        // 0x945d98
extern short gGroupCounts[];                    // 0xc9c018
extern unsigned short gPedGroupModels[][21];    // 0xc9c6b0
extern short gCarGroupCounts_c9bff4[];          // 0xc9bff4 (gangs' car groups)
extern unsigned short gGangCarModels[][23];     // 0xc9c3cc
extern CIdList_40b gGangCars_40b[10];           // 0xc9bd80
extern short gGangPedsLoaded;                   // 0x95c798: gang bit mask
extern short gGangCarsLoaded_95c794;            // 0x95c794: gang bit mask
extern char g_9e0c83;                           // 0x9e0c83
extern int g_9dd0b0_40b;                        // 0x9dd0b0
void RequestModel_40b6(int id, int flags);      // 0x408b00
extern int gPedModelSlots[8];                   // 0x95c7e8
extern int gNumPedModels;                       // 0x95c79c
extern int g_95c808;                            // 0x95c808
extern int gPedSwapTimer_9dd0a8;                // 0x9dd0a8
extern int gGangSwapTimer_9dd0ac;               // 0x9dd0ac
extern CBaseModelInfo* gModelInfos_40b0[20000]; // 0xb12818 (+8: refs, short)
int ChoosePedModel();                           // 0x62d9c0
// population peds: a zone type change replaces the 8 slots (at least 4 new models); else every 300 calls
// one unused slot gets a new model. Every 551 calls each loaded gang cycles to its next two ped models.
// 0x40b0e0
void StreamZonePeds(CVector*) { // the caller passes the player position (0x40f9f9)
    char* zone = gCurrentZoneInfo_c98fd8;
    if (!zone || AnySpecialCarFlag_4075e0())
        return;
    if ((zone[0xf] & 0x1f) != g_95c808) {
        int n = gNumPedModels;
        for (int* p = gPedModelSlots; p < gPedModelSlots + 8; p++)
            if (*p >= 0) {
                SetModelIsDeletable_40a060(*p);
                SetModelTxdIsDeletable(*p);
                *p = -1;
            }
        g_95c808 = gCurrentZoneInfo_c98fd8[0xf] & 0x1f;
        gNumPedModels = 0;
        if (n < 4)
            n = 4;
        for (int i = 0; i < n; i++) {
            int m = ChoosePedModel();
            if (m >= 0) {
                RequestModel_40b6(m, 10);
                gStreamingInfo_408[m].flags &= 0xfd;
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
            if (old == -1 || gModelInfos_40b0[old]->m_nRefCount == 0)
                break;
        }
        if (k != 8) {
            int m = ChoosePedModel();
            if (m != old && m >= 0) {
                RequestModel_40b6(m, 10);
                gStreamingInfo_408[m].flags &= 0xfd;
                if (gNumPedModels == 8) {
                    SetModelIsDeletable_40a060(old);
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
        int g = gPedTypeGroups[i].pedGroup;
        int c = gGroupCounts[g];
        int oa = o % c, ob = (o + 1) % c, na = n % c, nb = (n + 1) % c;
        for (int k = 0; k < c; k++) {
            if (k == oa || k == ob) {
                if (k == na || k == nb)
                    continue;
                SetModelIsDeletable_40a060(gPedGroupModels[g][k]);
                SetModelTxdIsDeletable(gPedGroupModels[g][k]);
            } else if (k == na || k == nb)
                RequestModel_40b6(gPedGroupModels[g][k], 2);
        }
    }
}

// gangs of the current zone (density bytes 0..9): two ped models and one car model requested for new
// ones, the models of gangs that left made deletable (cars only when no other loaded gang uses them)
// 0x40b630
void StreamGangs(int) { // the caller passes an argument (0x40c62c)
    char* zone = gCurrentZoneInfo_c98fd8;
    if (!zone)
        return;
    unsigned mask = 0;
    if (zone[0]) mask = 1;
    if (zone[1]) mask |= 2;
    if (zone[2]) mask |= 4;
    if (zone[3]) mask |= 8;
    if (zone[4]) mask |= 0x10;
    if (zone[5]) mask |= 0x20;
    if (zone[6]) mask |= 0x40;
    if (zone[7]) mask |= 0x80;
    if (zone[8]) mask |= 0x100;
    if (zone[9]) mask |= 0x200;
    if (g_9e0c83)
        mask |= 0xff;
    AddGangNearPosition(&mask);
    unsigned m = mask;
    if (m == gGangPedsLoaded && m == gGangCarsLoaded_95c794)
        return;
    unsigned bit = 1;
    for (int i = 0; i < 10; i++, bit = (bit << 1) | (bit >> 31)) {
        int g = gPedTypeGroups[i].pedGroup;
        if ((bit & mask) && !(bit & gGangPedsLoaded)) {
            RequestModel_40b6(gPedGroupModels[g][g_9dd0b0_40b % gGroupCounts[g]], 8);
            RequestModel_40b6(gPedGroupModels[g][(g_9dd0b0_40b + 1) % gGroupCounts[g]], 8);
            gGangPedsLoaded |= bit;
        } else if (!(bit & mask) && (bit & gGangPedsLoaded)) {
            for (int k = 0; k < gGroupCounts[g]; k++) {
                SetModelIsDeletable_40a060(gPedGroupModels[g][k]);
                SetModelTxdIsDeletable(gPedGroupModels[g][k]);
            }
            gGangPedsLoaded &= ~bit;
        }
        if (gGangCars_40b[i].Count() >= 1)
            continue;
        if ((bit & m) && !(bit & gGangCarsLoaded_95c794)) {
            int car = gGangCarModels[i][rand() % gCarGroupCounts_c9bff4[i]];
            if (gStreamingInfo_408[car].loadState != 1)
                RequestModel_40b6(car, 8);
        } else if (!(bit & m) && (bit & gGangCarsLoaded_95c794)) {
            CIdList_40b cars = gGangCars_40b[i];
            for (int k = 0; k < cars.Count(); k++) {
                int car = cars.Get(k);
                bool used = false;
                for (int j = 0; j < gAppropriateCars_40b.Count(); j++)
                    if (car == gAppropriateCars_40b.Get(j))
                        used = true;
                unsigned b2 = 1;
                for (int j = 0; j < 10; j++, b2 = (b2 << 1) | (b2 >> 31))
                    if (j != i && (b2 & gGangPedsLoaded))
                        for (int n = 0; n < 23; n++)
                            if (gGangCarModels[j][n] != 2000 && gGangCarModels[j][n] == car)
                                used = true;
                if (!used) {
                    SetModelIsDeletable_40a060(car);
                    SetModelTxdIsDeletable(car);
                }
            }
        }
    }
    gGangCarsLoaded_95c794 = (short)m;
}

// the zone changed: every listed car model is sorted again into the appropriate / inappropriate list
// 0x40bc10
void ResortCarLists_40bc10() {
    CIdList_40b appropriate = gAppropriateCars_40b;
    CIdList_40b inappropriate = gInappropriateCars_40b;
    gAppropriateCars_40b.Clear();
    gInappropriateCars_40b.Clear();
    for (int i = 0; i < appropriate.Count(); i++) {
        int m = appropriate.Get(i);
        if (IsCarModelNeededInCurrentZone_408080(m))
            gAppropriateCars_40b.Add(m);
        else
            gInappropriateCars_40b.Add(m);
    }
    for (int i = 0; i < inappropriate.Count(); i++) {
        int m = inappropriate.Get(i);
        if (IsCarModelNeededInCurrentZone_408080(m))
            gAppropriateCars_40b.Add(m);
        else
            gInappropriateCars_40b.Add(m);
    }
}

extern int gPedModelSlots[8]; // 0x95c7e8
extern int gNumPedModels;     // 0x95c79c
extern int g_95c808;          // 0x95c808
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
    RequestModel_40b6(7, 2);
    for (CGangInfo_40b* g = gPedTypeGroups; g < gPedTypeGroups + 10; g++)
        for (int k = 0; k < 5; k++)
            if (gPedGroupModels[g->pedGroup][k] != 2000) {
                IsDeletableInline_40ca80(gPedGroupModels[g->pedGroup][k]);
                TxdIsDeletableInline_40a780(gPedGroupModels[g->pedGroup][k]);
            }
    g_95c808 = -1;
    gGangPedsLoaded = 0;
    gGangCarsLoaded_95c794 = 0;
}

// special character model (slot + 0x122) requested
// 0x40c3c0
void RequestSpecialChar(int slot, const char* name, int flags) {
    RequestSpecialModel(slot + 0x122, name, flags);
}

// special character model (slot + 0x122) released
// 0x40c440
void SetSpecialCharDeletable(int slot) {
    ClearModelFlag4(slot + 0x122);
}

char* GetZoneInfo(float* pos, char** zone); // 0x585e90
// 0x40c460
void RequestRandomZoneCar_40c460(float* pos) {
    if (gCurrentZoneInfo_40c6) {
        GetZoneInfo(pos, 0);
        int model = ChooseCarModelFromGroup_40c4(ChooseCarGroup());
        if (model >= 0)
            RequestModel_408b00(model, 8);
    }
}

// requests one more car model the current zone may spawn (forced groups first; 0x1a4 / 0x1b6 alternate)
// 0x40c4a0
void Func_40c4a0() {
    int id = -1;
    if (!gCurrentZoneInfo_c98fd8)
        return;
    if (g_9e0c81)
        id = ChooseCarModelFromGroup_40c4(4);
    else if (g_9e0ca3)
        id = ChooseCarModelFromGroup_40c4(3);
    else if (g_9e0c86_408)
        id = ChooseCarModelFromGroup_40c4(0x1e);
    else if (g_9e0c87_408)
        id = ChooseCarModelFromGroup_40c4(0x1f);
    else if (g_9e0c84)
        id = ChooseCarModelFromGroup_40c4(0x20);
    else if (g_9e0c9e)
        id = ChooseCarModelFromGroup_40c4(0x21);
    else {
        if (g_9dd098 && (gSpecialCars_40c4.CountMembers() < 2 || (gSpecialCars_40c4.CountMembers() <= 2 && (rand() & 7) == 3))) {
            id = ChooseCarModelFromGroup_40c4(0x1d);
            if (id >= 0)
                goto found;
        }
        if (g_95e980_40c4 != 1 && g_95eae8_40c4 != 1) {
            if (gLastAltModel_9dd0f0 == 0x1a4) {
                if (IsCarModelNeededInCurrentZone_40c4(0x1b6)) {
                    id = 0x1b6;
                    goto store_alt;
                }
                if (IsCarModelNeededInCurrentZone_40c4(0x1a4)) {
                    id = 0x1a4;
                    goto store_alt;
                }
            } else {
                if (IsCarModelNeededInCurrentZone_40c4(0x1a4)) {
                    id = 0x1a4;
                    goto store_alt;
                }
                if (IsCarModelNeededInCurrentZone_40c4(0x1b6)) {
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
        id = ChooseCarModelFromGroup_40c4(ChooseCarGroup());
    }
    if (id < 0)
        return;
found:
    RequestModel_40c4(id, 8);
    AddToAppropriateCars(id);
}

// per-frame car streaming (not while the player's vehicle is fast); zone type changes trigger 0x40bc10
// 0x40c600
void StreamVehiclesAndPeds_40c600(int a) {
    if (IsPlayerVehicleFast_40c6())
        return;
    if (!(gFrameCounter & 0x3f) && gAppropriateCars_40c6.CountMembers() < 3)
        Func_40c4a0();
    StreamGangs(a);
    if (gCurrentZoneInfo_40c6 && ((unsigned char)gCurrentZoneInfo_40c6[0xf] & 0x1f) != gLastZoneType_9dd0f4) {
        ResortCarLists_40bc10();
        gLastZoneType_9dd0f4 = (unsigned char)gCurrentZoneInfo_40c6[0xf] & 0x1f;
    }
}

void SetModelIsDeletable_40ca(int id); // 0x40a060
void StreamZoneModels_40c6(int level); // 0x40a5e0
void SetModelIsDeletable_40c6(int id); // 0x40a060 (called, not inlined)
CWanted* FindPlayerWanted_40c6(int i); // 0x560f00
// 0x95ea0c / 0x95eef8 / 0x95ea84 / 0x95ea70 = gStreamingInfo_408[427 / 490 / 433 / 432].loadState (one name)
extern char g_c0fee4;                     // 0xc0fee4
extern float g_c9bce8;                    // 0xc9bce8
extern short gWeatherRegion;              // 0xd0d064
extern int g_945e10;                      // 0x945e10
extern int g_9dd0f8_40c6;                 // 0x9dd0f8
extern CIdList_40b gLoadedVehicles_40c6;  // 0x95c80c
extern int g_914078;                      // 0x914078
extern char g_95c4ce_40c6, g_95c4cd_40c6; // 0x95c4ce, 0x95c4cd
extern int g_93ff6c[4];                   // 0x93ff6c
// models that depend on the wanted level (0x1ab/0x11d, 0x1ea/0x11e, 0x1b0/0x1b1/0x11f, 0x1f1/0x1e8), one model
// of group 0x945e10 chosen by zone flags, more cars when few are loaded, and the four models of 0x93ff6c
// 0x40c670
void StreamWantedAndZoneModels_40c670() {
    StreamZoneModels_40c6(g_c3099c);
    if (FindPlayerWanted_40c6(-1)->Func_57b0a0()) {
        RequestModel_40b6(0x1ab, 2);
        RequestModel_40b6(0x11d, 2);
    } else {
        SetModelIsDeletable_40c6(0x1ab);
        if (gStreamingInfo_408[427].loadState != 1)
            SetModelIsDeletable_40c6(0x11d);
    }
    if (FindPlayerWanted_40c6(-1)->Func_57b0c0()) {
        RequestModel_40b6(0x1ea, 2);
        RequestModel_40b6(0x11e, 2);
    } else {
        SetModelIsDeletable_40c6(0x1ea);
        if (gStreamingInfo_408[490].loadState != 1)
            SetModelIsDeletable_40c6(0x11e);
    }
    if (FindPlayerWanted_40c6(-1)->Func_57b0e0()) {
        RequestModel_40b6(0x1b0, 2);
        RequestModel_40b6(0x1b1, 2);
        RequestModel_40b6(0x11f, 2);
    } else {
        SetModelIsDeletable_40c6(0x1b1);
        SetModelIsDeletable_40c6(0x1b0);
        if (gStreamingInfo_408[433].loadState != 1 && gStreamingInfo_408[432].loadState != 1)
            SetModelIsDeletable_40c6(0x11f);
    }
    if (FindPlayerWanted_40c6(-1)->Func_57b100() > 0) {
        RequestModel_40b6(0x1f1, 2);
        if (FindPlayerWanted_40c6(-1)->Func_57b100() > 1 && g_c0fee4)
            RequestModel_40b6(0x1e8, 2);
        else
            SetModelIsDeletable_40c6(0x1e8);
    } else {
        SetModelIsDeletable_40c6(0x1e8);
        SetModelIsDeletable_40c6(0x1f1);
    }
    int want = -1;
    if (g_c9bce8 > 0.03f) {
        if (gWeatherRegion == 2)
            want = 3;
        else if (gCurrentZoneInfo_c98fd8) {
            if ((unsigned char)gCurrentZoneInfo_c98fd8[0x10] & 1)
                want = 0;
            else
                want = ((unsigned char)gCurrentZoneInfo_c98fd8[0x10] & 2) ? 1 : 2;
        }
    }
    for (int k = 0; k < gGroupCounts[g_945e10]; k++) {
        if (k == want)
            RequestModel_40b6(gPedGroupModels[g_945e10][k], 2);
        else {
            // SetModelIsDeletable_40a060 and CStreamingInfo_407::AddToList, inlined here as in the original
            int id = gPedGroupModels[g_945e10][k];
            CStreamingInfo_407& s = gStreamingInfo_408[id];
            s.flags &= 0xfd;
            if (!(s.flags & 4)) {
                if (s.loadState == 1) {
                    if (s.next == -1) {
                        int self = &s - gStreamingInfoBase_9dd090;
                        s.prev = (short)(gLoadedList - gStreamingInfoBase_9dd090);
                        s.next = gLoadedList->next;
                        gLoadedList->next = (short)self;
                        gStreamingInfoBase_9dd090[s.next].prev = (short)self;
                    }
                } else if (!(s.flags & 8))
                    RemoveModel_408cd0(id);
            }
        }
    }
    if (g_9dd0f8_40c6 >= 0)
        g_9dd0f8_40c6--;
    else if (gLoadedVehicles_40c6.Count() <= g_914078 && gCurrentZoneInfo_c98fd8) {
        Func_40c4a0();
        g_9dd0f8_40c6 = 350;
    }
    if (g_95c4ce_40c6) {
        RequestModel_40b6(g_93ff6c[0], 2);
        RequestModel_40b6(g_93ff6c[1], 2);
        RequestModel_40b6(g_93ff6c[2], 2);
        RequestModel_40b6(g_93ff6c[3], 2);
        g_95c4cd_40c6 = 1;
    } else if (g_95c4cd_40c6) {
        RemoveModel_40a1(g_93ff6c[0]);
        RemoveModel_40a1(g_93ff6c[1]);
        RemoveModel_40a1(g_93ff6c[2]);
        RemoveModel_40a1(g_93ff6c[3]);
        g_95c4cd_40c6 = 0;
    }
    g_95c4ce_40c6 = 0;
}

// models with flag bit 0 of +0x4e become deletable with a 50% chance
// 0x40ca50
void MaybeSetModelDeletable(int id) {
    if ((((char*)gModelInfos_40a[id])[0x4e] & 1) && (rand() & 1))
        SetModelIsDeletable_40ca(id);
}

extern CStreamingInfo_407* gListA_40d3; // 0x95c83c
extern CStreamingInfo_407* gListB_40d3; // 0x95c840
// every model on the list (walking +2 from 0x95c83c to 0x95c840) without flags 0x1e is removed
// 0x40d3e0
void RemoveUnflaggedRequests_40d3e0() {
    CStreamingInfo_407* s = gListA_40d3->prev == -1 ? 0 : &gStreamingInfoBase_9dd090[gListA_40d3->prev];
    while (s != gListB_40d3) {
        int id = (int)(s - gStreamingInfo_408);
        CStreamingInfo_407* nx = s->prev == -1 ? 0 : &gStreamingInfoBase_9dd090[s->prev];
        if (!(s->flags & 0x1e))
            RemoveModel_40a1(id);
        s = nx;
    }
}

// the entities of a sector list inside the rect and within their lod distance (at most radius) of
// (x, y): their models requested
// 0x40d470
void ProcessEntitiesInSectorList_40d470(CPtrNode_40d** list, float x, float y, float minX, float minY,
                                        float maxX, float maxY, float radius, int flags) {
    float r2 = radius * radius;
    for (CPtrNode_40d* n = *list; n;) {
        char* e = n->item;
        n = n->next;
        CBaseModelInfo* mi = WantedModel_40d(e);
        if (!mi)
            continue;
        float lod = mi->m_fDrawDistance * g_bfc538;
        float d2max = lod * lod;
        if (r2 < d2max)
            d2max = r2;
        float* p = *(char**)(e + 0x14) ? (float*)(*(char**)(e + 0x14) + 0x30) : (float*)(e + 4);
        if (minX < p[0] && p[0] < maxX && minY < p[1] && p[1] < maxY && (x - p[0]) * (x - p[0]) + (y - p[1]) * (y - p[1]) < d2max)
            RequestEntityModel_40d(e, mi, flags);
    }
}
// the same for every entity of the list
// 0x40d660
void ProcessAllEntitiesInSectorList_40d660(CPtrNode_40d** list, int flags) {
    for (CPtrNode_40d* n = *list; n;) {
        char* e = n->item;
        n = n->next;
        // WantedModel_40d inlined (the original's loop body)
        if (*(unsigned short*)(e + 0x2c) == gScanCode_c100c0)
            continue;
        *(short*)(e + 0x2c) = gScanCode_c100c0;
        if (gStreamingLoaded_95c8b0[*(short*)(e + 0x22)][0] == 1)
            continue;
        unsigned f = *(unsigned*)(e + 0x1c);
        if ((f & 0x400) || ((unsigned char)e[0x2f] != gCurrArea_40d && (unsigned char)e[0x2f] != 0xd) || (f & 0x80000) || !((char)f < 0))
            continue;
        CBaseModelInfo* mi = gModelInfos_40d[*(short*)(e + 0x22)];
        unsigned char* t = (unsigned char*)mi->GetTimeInfo();
        if (t && !GetIsTimeInRange(t[0], t[1]))
            continue;
        RequestEntityModel_40d(e, mi, flags);
    }
}

// turns a read buffer into the model / txd / col / ipl / nodes / anim / carrec / script it holds
// 0x40d890
bool ConvertBufferToObject_40d890(char* buf, int id) {
    CStreamingInfo_407& s = gStreamingInfo_408[id];
    int size = s.cdSize << 0xb;
    RwMemory_409 mem;
    mem.start = buf;
    mem.length = size;
    void* st = RwStreamInitialize_409(g_95c4a4_409, 0, 3, 1, &mem);
    CBaseModelInfo* m = 0;
    bool ok;
    if (id < 20000) {
        m = gModelInfos_408[id];
        int anim = m->GetAnimFileIndex();
        short txd = m->m_nTxdIndex;
        CTxdDef_408* d = (gTxdPool_408->flags[txd] & 0x80) ? 0 : &gTxdPool_408->objects[txd];
        if (!d->txd || (anim != -1 && !gAnimBlocks_bd4ba0[anim][0]))
            goto fail_rerequest;
        AddTxdRef(txd);
        if (anim != -1)
            AddAnimBlockRef(anim);
        SetCurrentTxd(m->m_nTxdIndex);
        if (m->GetRwModelType() == 1) {
            void* dict = 0;
            RwChunkHeader_40d h;
            RwStreamReadChunkHeaderInfo_821da0(st, &h);
            if (h.type == 0x2b) {
                dict = RtDictSchemaStreamReadDict_803a50(gUVAnimSchema_956690, st);
                RtDictSchemaSetCurrentDict_803700(gUVAnimSchema_956690, dict);
            }
            RwStreamClose(st, &mem);
            st = RwStreamInitialize_409(g_95c4a4_409, 0, 3, 1, &mem);
            ok = LoadAtomicFromStream_547280(st, id);
            if (dict)
                RtDictDestroy_803940(dict);
        } else {
            m->GetModelType();
            ok = LoadClumpFromStream_547360(st, id);
        }
        if (s.loadState != 4) {
            RemoveTxdRef(m->m_nTxdIndex);
            if (anim != -1)
                RemoveAnimBlockRef_4de180(anim);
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
            RemoveModel_408cd0(id);
            RwStreamClose(st, &mem);
            return false;
        }
        if (!gLoadingBigModel)
            ok = LoadTxd_766410(slot, st);
        else {
            ok = StartLoadTxd_765f80(slot, st);
            if (ok)
                s.loadState = 4;
        }
        if (!ok)
            goto fail_rerequest;
    } else if (id < 0x62a7) {
        if (!LoadCol_41b460(id - 25000, buf, size))
            goto fail_rerequest;
    } else if (id < 0x63a7) {
        if (!LoadIpl_406140(id - 0x62a7, buf, size))
            goto fail_rerequest;
    } else if (id < 0x63e7)
        gPaths_40d.LoadNodes(st, id - 0x63a7);
    else if (id < 0x649b) {
        if (!(s.flags & 0xe) && !IsAnimBlockUsed_407d70(id - 0x63e7)) {
            RemoveModel_408cd0(id);
            RwStreamClose(st, &mem);
            return false;
        }
        LoadAnimFile(st, true, 0);
        CreateAnimAssocGroups();
    } else if (id < 0x6676)
        LoadCarRecording_45ef00(st, id - 0x649b, size);
    else
        gStreamedScripts_407.LoadStreamedScript(st, id - 0x6676);
    RwStreamClose(st, &mem);
    if (id < 20000) {
        if (m->GetModelType() == 6 || m->GetModelType() == 7)
            goto done;
        char* a = (char*)m->AsAtomicModelInfoPtr();
        if (a)
            a[0xc] = -((s.flags & 0x24) != 0);
    } else if (id >= 25000 && (id < 0x63e7 || id > 0x649a) && id < 0x6676)
        goto done;
    if (!(s.flags & 6))
        s.AddToList(gLoadedList);
done:
    if (s.loadState != 4) {
        s.loadState = 1;
        gMemoryUsed_95c898 += s.cdSize * 0x800;
    }
    return true;
fail_rerequest:
    RemoveModel_408cd0(id);
    RequestModel_408b00(id, s.flags);
    RwStreamClose(st, &mem);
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
    while (!(gStreamingInfo_408[id].flags & 0xe) &&
           (((unsigned)(id - 20000) < 5000 && !IsTxdUsedByRequests_409ef0(id - 20000)) ||
            ((unsigned)(id - 0x63e7) < 0xb4 && !IsAnimBlockUsed_407d70(id - 0x63e7)))) {
        RemoveModel_408cd0(id);
        if (gStreamingInfo_408[id].cdSize) {
            pos = gImgHandles_95c4fc_407[gStreamingInfo_408[id].img * 0xc] + gStreamingInfo_408[id].cdOffset;
            size = gStreamingInfo_408[id].cdSize;
        }
        id = GetNextFileOnCd_4091c0(pos + size, true);
        if (id == -1)
            return;
    }
    if (gStreamingInfo_408[id].cdSize) {
        pos = gImgHandles_95c4fc_407[gStreamingInfo_408[id].img * 0xc] + gStreamingInfo_408[id].cdOffset;
        size = gStreamingInfo_408[id].cdSize;
    }
    if ((unsigned)gMaxEntrySize < size) {
        if (ch == 1 || gChannels[1].state)
            return;
        gLoadingBigModel = 1;
    }
    int n = 0;
    for (; n < 0x10; n++) {
        if (id == -1 || gStreamingInfo_408[id].loadState != 2)
            break;
        CStreamingInfo_407& s = gStreamingInfo_408[id];
        if (s.cdSize)
            size = s.cdSize;
        if (gNumPriorityRequests && !(s.flags & 0x10))
            break;
        if (id < 20000) {
            CBaseModelInfo* m = gModelInfos_408[id];
            if (havePed && m->GetModelType() == 7)
                break;
            if (haveCar && m->GetModelType() == 6)
                break;
            unsigned char ts = gStreamingInfo_408[m->m_nTxdIndex + 20000].loadState;
            if (ts != 1 && ts != 3)
                break;
            int anim = m->GetAnimFileIndex();
            if (anim != -1) {
                unsigned char as = gStreamingInfo_408[anim + 0x63e7].loadState;
                if (as != 1 && as != 3)
                    break;
            }
        } else if ((unsigned)(id - 0x63e7) > 0xb3) {
            if (haveCar && size >= 0xc9)
                break;
        } else if (g_bd6f3e_409 || gStreamingInfo_408[7].loadState != 1)
            break;
        gChannels[ch].offsets[n] = total;
        gChannels[ch].modelIds[n] = id;
        total += size;
        if (gMaxEntrySize < total && n > 0) {
            total -= size;
            break;
        }
        if (id < 20000) {
            if (gModelInfos_408[id]->GetModelType() == 7)
                havePed = true;
            if (gModelInfos_408[id]->GetModelType() == 6)
                haveCar = true;
        } else if (size > 200)
            haveCar = true;
        s.loadState = 3;
        gStreamingInfoBase_9dd090[s.next].prev = s.prev;
        gStreamingInfoBase_9dd090[s.prev].next = s.next;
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
    CStreamingChannel_40& c = gChannels[ch];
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
    RequestModel_408b00(7, 2);
    StreamCopModels_40a5e0(1);
}

void ClearScanCodes();                               // 0x57c660
extern CPtrNode_40d* gSectors_40e[120 * 120][2];     // 0xc103f0
extern CPtrNode_40d* gRepeatSectors_40e[16 * 16][3]; // 0xc2c5f0
// requests the models of the world around pos: sectors inside the streaming radius completely,
// those on its rim by distance
// 0x40e5a0
void AddModelsToRequestList_40e5a0(float* pos, int flags) {
    float r = gCurrArea_40d ? 40.0f : 80.0f;
    float minX = pos[0] - r, maxX = pos[0] + r, minY = pos[1] - r, maxY = pos[1] + r;
    int cells = (int)(r / 50.0);
    int cx = (int)(float)floor((float)(pos[0] / 50.0 + 60.0));
    int cy = (int)(float)floor((float)(pos[1] / 50.0 + 60.0));
    int x0 = (int)(float)floor((float)(minX / 50.0 + 60.0));
    if (x0 < 0) x0 = 0;
    int y0 = (int)(float)floor((float)(minY / 50.0 + 60.0));
    if (y0 < 0) y0 = 0;
    int x1 = (int)(float)floor((float)(maxX / 50.0 + 60.0));
    if (x1 >= 0x77) x1 = 0x77;
    int y1 = (int)(float)floor((float)(maxY / 50.0 + 60.0));
    if (y1 >= 0x77) y1 = 0x77;
    if (gScanCode_c100c0 < 0xffff)
        gScanCode_c100c0++;
    else {
        ClearScanCodes();
        gScanCode_c100c0 = 1;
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
                    ProcessEntitiesInSectorList_40d470(&gSectors_40e[s][0], pos[0], pos[1], minX, minY, maxX, maxY, r, flags);
                    ProcessEntitiesInSectorList_40d470(&gRepeatSectors_40e[rs][2], pos[0], pos[1], minX, minY, maxX, maxY, r, flags);
                    ProcessEntitiesInSectorList_40d470(&gSectors_40e[s][1], pos[0], pos[1], minX, minY, maxX, maxY, r, flags);
                }
            } else {
                ProcessAllEntitiesInSectorList_40d660(&gSectors_40e[s][0], flags);
                ProcessAllEntitiesInSectorList_40d660(&gRepeatSectors_40e[rs][2], flags);
                ProcessAllEntitiesInSectorList_40d660(&gSectors_40e[s][1], flags);
            }
        }
}

// frees streaming memory until `size` more bytes fit
// 0x40f2e0
void Func_40f2e0(unsigned size) {
    if (gStreamMemUsed_95c898 < g_914074 - size)
        return;
    do {
        if (!Func_40e1a0(0x20)) {
            Func_40e940(g_914074 - size);
            return;
        }
    } while (gStreamMemUsed_95c898 >= g_914074 - size);
}

extern CIdList gLoadedVehicles_95c80c;    // 0x95c80c
extern int g_914078;                      // 0x914078
bool RemoveLoadedVehicle_40d220();        // 0x40d220
int GetTxdNumRefs_766100(int slot);       // 0x766100
void RemoveTxdAndModels_40d380(int slot); // 0x40d380
void MakeSpaceFor_40f2e0(unsigned bytes); // 0x40f2e0
extern int g_95c6e8[16];                  // 0x95c6e8 (unused here)
// finishes a channel's read: converts each file of the buffer (vehicles beyond the wanted number are
// dropped again), or the second half of a large file; on a read error the channel goes to state 3
// 0x40f330
bool ProcessLoadingChannel_40f330(int ch) {
    CStreamingChannel_40& c = gChannels[ch];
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
                int size = gStreamingInfo_408[id].cdSize;
                if (id < 20000 && gModelInfos_408[id]->GetModelType() == 6 &&
                    gLoadedVehicles_95c80c.CountMembers() >= g_914078 && !RemoveLoadedVehicle_40d220() &&
                    !(gStreamingInfo_408[id].flags & 6)) {
                    int txd = gModelInfos_408[id]->m_nTxdIndex;
                    RemoveModel_408cd0(id);
                    if (!(gStreamingInfo_408[id].flags & 6)) {
                        if (!GetTxdNumRefs_766100(txd))
                            RemoveTxdAndModels_40d380(txd);
                    } else
                        RequestModel_408b00(id, gStreamingInfo_408[id].flags);
                    continue;
                }
                if (id < 0x62a7 || id >= 0x63a7)
                    MakeSpaceFor_40f2e0(size << 0xb);
                ConvertBufferToObject_40d890(gStreamingBuffers[ch] + c.offsets[i] * 0x800, id);
                if (gStreamingInfo_408[id].loadState == 4) {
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
extern int gCurrentChannel_9dd0fc;      // 0x9dd0fc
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

extern char gLoadingAll_9dd100; // 0x9dd100
struct CCamera_40f8 : CPlaceable {
    float Func_521af0(int a); // 0x521af0
};
extern CCamera_40f8 gCamera; // 0xbfc448
// CPlaceable::GetPosition (0x404b30) as the original inlines it
static __forceinline CVector* PosOf_40f8(CPlaceable* p) { return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement; }
static __forceinline CVector* CamPos_40f8() { return PosOf_40f8(&gCamera); }
extern CPathFind gPaths_40f8;                                    // 0x9e6a90
extern int gNumRequests_40f8_copy;                               // 0xbffc6c
extern char gUserPause, gCodePause;                              // 0xc0fd3a, 0xc0fd39
extern char g_c07781;                                            // 0xc07781
extern char g_bd6f3e_40f8;                                       // 0xbd6f3e
extern char g_abaa48;                                            // 0xabaa48
extern char g_95c4cf_40f8;                                       // 0x95c4cf
extern char gIplLoadingDisabled;                                 // 0x95c796
extern int gCurrArea_40f8;                                       // 0xbffbe4
extern CPlaceable* gStreamingFocus;                              // 0xc10180
void LoadScene_40f8(CVector* pos, int a);                        // 0x40d730
void AddModelsToRequestList_40f8(CVector* pos, int flags);       // 0x40e5a0
CVector* FindPlayerCoors_40f8(CVector* out, int player);         // 0x560ce0
void StreamZonePeds(CVector* unused);                            // 0x40b0e0
void LoadCollisionAt(CVector pos, int area);                     // 0x41b5f0
void LoadCollisionNow(CVector* pos);                             // 0x41b840
void Func_41b0f0_40f8(CVector* pos);                             // 0x41b0f0
void LoadIpls_40f8(float x, float y, float z, char noLookAhead); // 0x405270
void LoadIplsNow(float* pos);                                    // 0x4054f0
void SetIplExtraPos(const CVector* pos);                         // 0x4045f0
// 0x40f6e0
void RemoveRequestedModels_40f6e0() {
    CStreamingInfo_407* current = NextInList_407(gRequestedList_95c840);
    while (current != gRequestedListTail_407) {
        CStreamingInfo_407* next = NextInList_407(current);
        RemoveModel_408cd0(current - gStreamingInfo_408);
        current = next;
    }
    FlushChannels_40f660();
}

// per-frame streaming: big buildings around the camera (low) or a load scene, zone cars / peds / gangs,
// the channels, collision and IPLs around the player (or the streaming focus entity)
// 0x40f870
void Update_40f870() {
    gNumRequests_40f8_copy = gNumRequests;
    if (gUserPause || gCodePause)
        return;
    float h = gCamera.Func_521af0(0);
    h = CamPos_40f8()->z - h;
    if (!gIplLoadingDisabled && !g_c07783) {
        if (h < 50.0f) {
            if (g_c07781)
                AddModelsToRequestList_40f8(CamPos_40f8(), 0);
        } else if (gCurrArea_40f8 == 0)
            LoadScene_40f8(CamPos_40f8(), 0);
    }
    if ((gFrameCounter & 0x7f) == 0x6a) {
        g_9dd098 = 0;
        if (CamPos_40f8()->z < 500.0f)
            g_9dd098 = gPaths_40f8.Func_4549a0(*CamPos_40f8(), 80.0f);
    }
    CVector tmp;
    if (!gIplLoadingDisabled && !g_bd6f3e_40f8 && gCurrArea_40f8 == 0 && g_abaa48 != 1 && h < 50.0f) {
        StreamVehiclesAndPeds_40c600((intptr_t)FindPlayerCoors_40f8(&tmp, -1));
        if (!IsStreamingBusy()) {
            StreamWantedAndZoneModels_40c670();
            StreamZonePeds(FindPlayerCoors_40f8(&tmp, -1));
        }
    }
    LoadRequestedModels();
    CVector pos;
    FindPlayerCoors_40f8(&pos, -1);
    if (gStreamingFocus) {
        Func_41b0f0_40f8(&pos);
        LoadCollisionAt(*PosOf_40f8(gStreamingFocus), 0);
        LoadCollisionNow(PosOf_40f8(gStreamingFocus));
        SetIplExtraPos(&pos);
        CVector* f = PosOf_40f8(gStreamingFocus);
        LoadIpls_40f8(f->x, f->y, f->z, 0);
        LoadIplsNow(&PosOf_40f8(gStreamingFocus)->x);
    } else {
        LoadCollisionAt(pos, 0);
        LoadCollisionNow(&pos);
        LoadIpls_40f8(pos.x, pos.y, pos.z, 0);
        LoadIplsNow(&pos.x);
    }
    if (g_95c4cf_40f8)
        RemoveUnflaggedRequests_40d3e0();
}

extern char g_bfe9b0[]; // 0xbfe9b0
// 0x40fb50
void LoadAndFormatStreamingStats_40fb50() {
    float origin[3];
    origin[0] = 0.0f;
    origin[1] = 0.0f;
    origin[2] = 0.0f;
    AddModelsToRequestList_40e5a0(origin, 0);
    LoadRequestedModels();
    sprintf(g_bfe9b0, "Requested %d, memory size %dK\n", gNumRequests, gMemoryUsed_95c898 * 2);
}

// loads everything requested (or only the priority requests), alternating the two channels
// 0x40fc00
void LoadAllRequestedModels_40fc00(bool onlyPriority) {
    int ch = 0;
    if (gLoadingAll_9dd100)
        return;
    gLoadingAll_9dd100 = 1;
    FlushChannels_40f660();
    int left = 10;
    if (gNumRequests * 2 >= 10)
        left = gNumRequests * 2;
    for (;;) {
        // sic: the original reads the prev link of 0x95c83c and compares with 0x95c840, the reverse of the names above
        CStreamingInfo_407* first = gRequestedListTail_407->prev == -1 ? 0 : &gStreamingInfoBase_9dd090[gRequestedListTail_407->prev];
        if ((first == gRequestedListHead_407 && !gChannels[0].state && !gChannels[1].state) ||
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
    gLoadingAll_9dd100 = 0;
}

struct CStreamingInfo_40f {
    short prev; // +0
    short next; // +2 (index in the info array)
    short pad;
    unsigned char flags; // +6
    char rest[0xd];
};
extern CStreamingInfo_40f* gReqListStart_95c83c;         // 0x95c83c (requested list head node)
extern CStreamingInfo_40f* gReqListEnd_95c840;           // 0x95c840
extern CStreamingInfo_40f* gInfoBase_9dd090;             // 0x9dd090 (array the next indices refer to)
extern CStreamingInfo_40f gStreamingInfo_95c8a0[];       // 0x95c8a0 (model infos, 0x14 each)
extern char gLoadingScene_9dd099;                        // 0x9dd099
extern char g_c07783;                                    // 0xc07783
extern int gPlayers;                                     // 0xc100d0
extern int gCurrArea_40f;                                // 0xbffbe4
extern char gPopulationEnabled;                          // 0x91407c
extern int gPopCycleZone_c98fd8;                         // 0xc98fd8
int extended(float* pos);                                // 0x585c80
float* FindPlayerCoors_40f(float* out, int player);      // 0x560ce0
void RemoveModel_40f(int id);                            // 0x408cd0
void DeleteAllRwObjects_40f();                           // 0x409450
void RemoveBuildingsNotInArea_40f(float* pos);           // 0x4097e0
void IplLoadScene_40f(float x, float y, float z, int a); // 0x405270
void LoadAllRequestedModels_40f(bool priority);          // 0x40fc00
void AddModelsToRequestList_40f(float* pos, int flags);  // 0x40e5a0
void RadarStreamAround(float* pos);                      // 0x5a2b80
extern CPathFind gPaths_40f;                             // 0x9e6a90
int ChooseCarGroup();                                    // 0x62ddf0
int GetCarModelIndex_40f(int m);                         // 0x422ae0
void RequestModel_40f(int id, int flags);                // 0x408b00
void StreamZoneModels_40f(int level);                    // 0x40a5e0
void StreamBigBuildings_40f(float* pos);                 // 0x408890
void CreatePopulationAround();                           // 0x633fc0
// load everything around pos now: drop requests not needed, buildings / IPLs, models, paths, cars of
// a new zone, then the population
// 0x40fd60
void LoadScene_40fd60(float* pos) {
    int level = extended(pos);
    float player[3] = {0, 0, 0};
    gLoadingScene_9dd099 = 1;
    if (gPlayers) {
        float t[3];
        *(CVector*)player = *(CVector*)FindPlayerCoors_40f(t, -1); // 12-byte copy
    }
    CStreamingInfo_40f* i = gReqListStart_95c83c->next == -1 ? 0 : &gInfoBase_9dd090[gReqListStart_95c83c->next];
    while (i != gReqListEnd_95c840) {
        int id = (int)(i - gStreamingInfo_95c8a0);
        CStreamingInfo_40f* n = i->next == -1 ? 0 : &gInfoBase_9dd090[i->next];
        if (!(i->flags & 0x3e))
            RemoveModel_40f(id);
        i = n;
    }
    g_c07783 = 0;
    DeleteAllRwObjects_40f();
    RemoveBuildingsNotInArea_40f(pos);
    IplLoadScene_40f(pos[0], pos[1], pos[2], 1);
    LoadAllRequestedModels_40f(false);
    AddModelsToRequestList_40f(pos, 0x20);
    RadarStreamAround(pos);
    gPaths_40f.LoadSceneForPathNodes(pos[0], pos[1], pos[2]);
    if (gCurrArea_40f == 0) {
        if (gPopulationEnabled && GetZoneInfo(pos, 0) != GetZoneInfo(player, 0)) {
            for (int k = 5; k; k--)
                if (gPopCycleZone_c98fd8) {
                    GetZoneInfo(pos, 0);
                    int m = GetCarModelIndex_40f(ChooseCarGroup());
                    if (m >= 0)
                        RequestModel_40f(m, 8);
                }
        }
        StreamZoneModels_40f(level);
    }
    LoadAllRequestedModels_40f(false);
    StreamBigBuildings_40f(pos);
    for (int k = 0; k < (0x9dd096 - 0x95c8a6) / 0x14; k++) // every model's streaming info
        gStreamingInfo_95c8a0[k].flags &= 0xdf;
    gLoadingScene_9dd099 = 0;
    if (gPlayers)
        CreatePopulationAround();
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_91406c; // 0x91406c
// 0x898fc0 target: ??__Eg_95bbc4@@YAXXZ
float g_95bbc4 = g_91406c * 10.0; // 0x95bbc4
extern float g_91410c;            // 0x91410c
// 0x898fe0 target: ??__Eg_9dd0b4@@YAXXZ
float g_9dd0b4 = g_91410c * 10.0; // 0x9dd0b4

extern CStreamingInfo_407* g_95c844;            // 0x95c844
extern char gStreamedScriptRefs_abf4d4[][0x20]; // 0xabf4d4
extern char g_9dd098;                           // 0x9dd098
extern CIdList_40b gBoats_c9bcf0;               // 0xc9bcf0
int GetAnimBlockRefs_4de1a0(int block);         // 0x4de1a0
CPed* FindPlayerPed(int player);                // 0x560ee0
extern float g_bfc538;                          // 0xbfc538
extern float gEvictBigScale;                    // 0x940134

static short StreamedModelReferences_40e(int id) {
    return gModelInfos_408[id]->m_nRefCount;
}

// 0x40c1c0
bool RemoveLoadedPed_40c1c0() {
    if (g_95c808 == -1 || AnySpecialCarFlag_4075e0())
        return false;
    for (int i = 0; i < 8; ++i) {
        int id = gPedModelSlots[i];
        if (id >= 0 && gStreamingInfo_408[id].loadState == 1 &&
            !(gStreamingInfo_408[id].flags & 6) && !StreamedModelReferences_40e(id)) {
            RemoveModel_408cd0(id);
            return true;
        }
    }
    return false;
}

__forceinline static bool RemoveVehicleFromList_40d(CIdList_40b& list) {
    for (int i = 0; i < list.Count(); ++i) {
        int id = list.Get(i);
        if (!StreamedModelReferences_40e(id) && !(gStreamingInfo_408[id].flags & 6) &&
            gStreamingInfo_408[id].loadState == 1) {
            RemoveModel_408cd0(id);
            return true;
        }
    }
    return false;
}

// 0x40d220
bool RemoveLoadedVehicle_40d220() {
    if (RemoveVehicleFromList_40d(gInappropriateCars_40b))
        return true;
    int keep = 0;
    if (g_9dd098)
        keep = 2;
    if (gBoats_c9bcf0.Count() > keep &&
        RemoveVehicleFromList_40d(gBoats_c9bcf0))
        return true;
    CIdList_40b sorted = gAppropriateCars_40b;
    sorted.SortByUsage();
    return RemoveVehicleFromList_40d(sorted);
}

// 0x409ba0
bool RemoveDistantStreamingObject_409ba0(bool requireOnScreen, unsigned char flags) {
    CLinkNode_408* node = gRwObjectList.tail.next;
    CPed* player = FindPlayerPed(-1);
    float farClip = g_bfcd9c->farPlane;
    for (; node != &gRwObjectList.head;) {
        CEntity* entity = (CEntity*)node->item;
        node = node->next;
        if (entity->m_flags & 0x2400)
            continue;
        int id = entity->m_modelIndex;
        CBaseModelInfo* model = (CBaseModelInfo*)((char*)gModelInfos_408[id]); // char*: the typed field read changes the schedule (0x409ba0)
        float lodRange = model->m_fDrawDistance * g_bfc538;
        if (entity->m_flags & 0x100)
            lodRange *= gEvictBigScale;
        CEntity* lod = entity->m_lod;
        CVector* position = lod ? PosOf_40f8(lod) : PosOf_40f8(entity);
        CVector* cam = CamPos_40f8();
        CVector delta;
        delta.x = position->x - cam->x;
        delta.y = position->y - cam->y;
        delta.z = position->z - cam->z;
        float distance = (float)sqrt(delta.MagnitudeSqrInline());
        unsigned char area = *((unsigned char*)entity + 0x2f);
        if (!gLoadingScene_9dd099 && (!requireOnScreen || entity->IsOnScreen()) &&
            (area == gCurrArea_408 || area == 0xd) && distance <= lodRange + 50.0 &&
            distance <= *(float*)((*(char**)&model->m_pColModel) + 0x24) + farClip)
            continue;
        CStreamingInfo_407& info = gStreamingInfo_408[id];
        if (info.next == -1 || (info.flags & flags))
            continue;
        if (player && !(player->field_46c & 0x100) && (player->field_584) == entity)
            continue;
        entity->DeleteRwObject();
        if (!StreamedModelReferences_40e(id)) {
            RemoveModel_408cd0(id);
            return true;
        }
    }
    return false;
}

bool RemoveLoadedVehicle_40e150();  // 0x40d220
void RemoveModel_40e150(int model); // 0x408cd0
// 0x40e150
void RemoveUnusedModels_40e150() {
    int remaining = 50;
    do {
        RemoveLoadedVehicle_40e150();
    } while (--remaining);
    CStreamingInfo_407* info = gStreamingInfo_408 + 1000;
    for (int id = 1000; id < 20000; ++id, ++info) {
        if (info->loadState == 1 && !g_b12818[id]->field_8) {
            RemoveModel_40e150(id);
            info->flags = 0;
        }
    }
}

// 0x40e1a0 target: ?Func_40e1a0@@YA_NH@Z
__declspec(noinline) bool Func_40e1a0(int flags) {
    for (CStreamingInfo_407* s = g_95c844; s->prev != -1;) {
        s = &gStreamingInfoBase_9dd090[s->prev];
        if (s == gLoadedList)
            break;
        if (s->flags & (unsigned char)flags)
            continue;
        int id = s - gStreamingInfo_408;
        bool removable = false;
        if (id < 20000)
            removable = StreamedModelReferences_40e(id) == 0;
        else if (id < 25000)
            removable = !GetTxdNumRefs_766100(id - 20000) && !IsTxdUsedByRequests_409ef0(id - 20000);
        else if ((unsigned)(id - 0x63e7) < 0xb4)
            removable = !GetAnimBlockRefs_4de1a0(id - 0x63e7) && !IsAnimBlockUsed_407d70(id - 0x63e7);
        else if (id >= 0x6676)
            removable = !gStreamedScriptRefs_abf4d4[id - 0x6676][0];
        if (removable) {
            RemoveModel_408cd0(id);
            return true;
        }
    }
    if (CamPos_40f8()->z - gCamera.Func_521af0(0) > 50.0) {
        if (gNumPedModels >= 5 && RemoveLoadedPed_40c1c0())
            return true;
        if (gLoadedVehicles_95c80c.CountMembers() >= 5 && RemoveLoadedVehicle_40d220())
            return true;
    }
    if (!gLoadingScene_9dd099) {
        if (RemoveDistantStreamingObject_409ba0(false, (unsigned char)flags))
            return true;
        if (gNumPedModels >= 5 && RemoveLoadedPed_40c1c0())
            return true;
        if ((gLoadedVehicles_95c80c.CountMembers() >= 8 || (gCurrArea_408 && gLoadedVehicles_95c80c.CountMembers() >= 5)) &&
            RemoveLoadedVehicle_40d220())
            return true;
    }
    if (RemoveDistantStreamingObject_409ba0(true, (unsigned char)flags))
        return true;
    if ((gLoadedVehicles_95c80c.CountMembers() >= 8 || (gCurrArea_408 && gLoadedVehicles_95c80c.CountMembers() >= 5)) &&
        RemoveLoadedVehicle_40d220())
        return true;
    return gNumPedModels >= 5 && RemoveLoadedPed_40c1c0();
}

void ReleaseVehiclePedModels(int id); // 0x62f3d0

// 0x4083f0
void RemoveCarModel_4083f0(int id) {
    gAppropriateCars_c9bd50.Remove(id);
    gInappropriateCars_c9bd20.Remove(id);
    gSpecialCars_c9bcf0.Remove(id);
    for (int i = 0; i < 11; ++i)
        gGangCars_c9bd80[i].Remove(id);
    gLoadedVehicles_4083.Remove(id);
    ReleaseVehiclePedModels(id);
}

// ---- written by the second bulk pass (address order) ----

// 0x407560
bool CUnk_4071e0::IsBitSet_407560(int bit) { return ((1 << bit) & field_4e) ? true : false; }

// 0x407860 target: ??_GCStatic_541ba0@@QAEPAXI@Z

extern int gImgLastPos_95c84c;           // 0x95c84c: index of the image last read from
extern unsigned gImgSize_95c850;         // 0x95c850
extern unsigned gImgPositions_95c874[6]; // 0x95c874: current read position per image (-1 unused)
extern int g_bfee40;                     // 0xbfee40
extern unsigned g_bfee44;                // 0xbfee44
// the image position nearest to pos (the current one if pos is just past it); with g_bfee40 set,
// first only positions on pos's side of g_bfee44
// 0x407a70
unsigned GetNearestImgPos_407a70(unsigned pos) {
    unsigned cur = gImgPositions_95c874[gImgLastPos_95c84c];
    int best = 0x7fffffff;
    int bestI = -1;
    if (pos > cur && pos <= cur + gImgSize_95c850)
        return cur;
    if (g_bfee40) {
        for (int i = 0; i < 6; i++) {
            unsigned p = gImgPositions_95c874[i];
            if (p == 0xffffffff)
                continue;
            int d = pos > p ? pos - p - gImgSize_95c850 : p - pos;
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
        int d = pos > p ? pos - p - gImgSize_95c850 : p - pos;
        if (d < best) {
            best = d;
            bestI = i;
        }
    }
found:
    gImgLastPos_95c84c = bestI;
    return gImgPositions_95c874[bestI];
}

// the list's entities (only those whose bound centre is in sector (x, y) when x >= 0) drop their rw
// objects, except the flagged ones (0x2400)
// 0x407d10
void DeleteRwObjectsInList_407d10(CPtrNode** list, int x, int y) {
    for (CPtrNode* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if ((x < 0 || e->Func_5429a0(x, y)) && !(e->m_flags & 0x2400))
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
        unsigned char flags = gStreamingInfo_408[id].flags;
        RemoveModel_408cd0(id);
        RequestModel_408b00(id, flags);
    }
}

// every streamed entity more than 3 sectors away from pos drops its rw object
// 0x409580
void DeleteRwObjectsAwayFrom_409580(float* pos) {
    int px = (int)(float)floor((float)(pos[0] / 50.0 + 60.0));
    int py = (int)(float)floor((float)(pos[1] / 50.0 + 60.0));
    for (int y = 0; y < 120; y++)
        for (int x = 0; x < 120; x++) {
            if ((float)fabs((float)(px - y)) > 3.0f && (float)fabs((float)(py - x)) > 3.0f) {
                int cy = y > 0 ? y : 0;
                cy = cy < 0x77 ? cy : 0x77;
                int cx = x > 0 ? x : 0;
                cx = cx < 0x77 ? cx : 0x77;
                DeleteRwObjects_409(gSectors_c103f0[cy + cx * 120][0]);
                DeleteRwObjects_409(gRepeatSectors_c2c5f8[(x & 0xf) * 0x10 + (y & 0xf)][0]);
                DeleteRwObjects_409(gSectors_c103f0[cy + cx * 120][1]);
            }
        }
}

// every building and dummy model is requested (flags 0)
// 0x409990
void RequestBigBuildingsAndDummies_409990() {
    CPool_4098* bp = gBuildingPool_4098;
    CPool_4098* dp = gDummyPool;
    for (int i = bp->size; i;) {
        i--;
        if (bp->flags[i] & 0x80)
            continue;
        char* o = bp->objects + i * 0x38;
        if (o)
            RequestModel_408b00(*(short*)(o + 0x22), 0);
    }
    for (int i = dp->size; i;) {
        i--;
        if (dp->flags[i] & 0x80)
            continue;
        char* o = dp->objects + i * 0x38;
        if (o)
            RequestModel_408b00(*(short*)(o + 0x22), 0);
    }
}

// a special model slot gets the named file: same name requests it again, else the old model goes,
// the slot takes the name and the file's position in the image
// 0x40a450
unsigned char* RequestSpecialModel_40a450(int id, const char* name, int flags) {
    CBaseModelInfo* mi = gModelInfos_40a[id];
    unsigned key = mi->m_nKey;
    if (HashKeyUpper(name) == key) {
        RequestModel_408b00(id, flags);
        gStreamingInfo_408[id].flags |= 0x80;
        return &gStreamingInfo_408[id].flags; // sic: the original's other path leaves eax as it is
    }
    RemoveModel_408cd0(id);
    mi->m_nKey = HashKeyUpper(name);
    mi->m_nFlags |= 0x200;
    unsigned pos, size;
    g_95c4c8->FindItem(name, &pos, &size);
    gStreamingInfo_408[id].cdOffset = pos & 0xffffff;
    gStreamingInfo_408[id].cdSize = size;
    gStreamingInfo_408[id].img = pos >> 24;
    RequestModel_408b00(id, flags);
    gStreamingInfo_408[id].flags |= 0x80;
}

bool Func_62db30(int model); // 0x62db30
void SetModelIsDeletable_40a060(int id);
// the population ped slots let go of their models (and txds); with a zone, only models 0x62db30 rejects
// 0x40c220
void ReleasePedSlots_40c220() {
    if (gCurrentZoneInfo_c98fd8) {
        for (int i = 0; i < 8; i++) {
            int* p = &gPedModelSlots[i];
            if (*p < 0 || Func_62db30(*p))
                continue;
            SetModelIsDeletable_40a060(*p);
            int t = gModelInfos_40a[*p]->m_nTxdIndex + 20000;
            CStreamingInfo_407& u = gStreamingInfo_408[t];
            u.flags &= 0xfd;
            if (!(u.flags & 4)) {
                if (u.loadState == 1) {
                    if (u.next == -1)
                        u.AddToList(gLoadedList);
                } else if (!(u.flags & 8))
                    RemoveModel_408cd0(t);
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
        CStreamingInfo_407& s = gStreamingInfo_408[id];
        s.flags &= 0xfd;
        if (!(s.flags & 4)) {
            if (s.loadState == 1) {
                if (s.next == -1)
                    s.AddToList(gLoadedList);
            } else if (!(s.flags & 8))
                RemoveModel_408cd0(id);
        }
        int t = gModelInfos_40a[*p]->m_nTxdIndex + 20000;
        CStreamingInfo_407& u = gStreamingInfo_408[t];
        u.flags &= 0xfd;
        if (!(u.flags & 4)) {
            if (u.loadState == 1) {
                if (u.next == -1)
                    u.AddToList(gLoadedList);
            } else if (!(u.flags & 8))
                RemoveModel_408cd0(t);
        }
        *p = -1;
    }
    gNumPedModels = 0;
    return;
}

// special character slot i (model 0x122 + i) may be removed again
// 0x40c3e0
// SetModelIsDeletable_40a060 inlined with id = i + 0x122 (as in the original)
void SetSpecialCharIsDeletable_40c3e0(int i) {
    int id = i + 0x122;
    gStreamingInfo_408[id].flags &= 0xfd;
    unsigned char fl = gStreamingInfo_408[id].flags;
    CStreamingInfo_407* s = &gStreamingInfo_408[id];
    if (fl & 4)
        return;
    if (gStreamingInfo_408[id].loadState == 1) {
        if (s->next == -1)
            s->AddToList(gLoadedList);
    } else if (!(fl & 8))
        RemoveModel_408cd0(id);
}

// SetModelIsDeletable_40a060 as the original inlines it here (streaming index id)
static void IsDeletableInline_40ca80(int id) {
    CStreamingInfo_407& s = gStreamingInfo_408[id];
    s.flags &= 0xfd;
    if (!(s.flags & 4)) {
        if (s.loadState == 1) {
            if (s.next == -1)
                s.AddToList(gLoadedList);
        } else if (!(s.flags & 8))
            RemoveModel_408cd0(id);
    }
}

// IsDeletableInline_40ca80 with AddToList inlined (the original does that in ReleaseSomePedSlots_40cfd0)
static void IsDeletableInlineAdd_40cfd0(int id) {
    CStreamingInfo_407& s = gStreamingInfo_408[id];
    s.flags &= 0xfd;
    if (!(s.flags & 4)) {
        if (s.loadState == 1) {
            if (s.next == -1) {
                int self = &s - gStreamingInfoBase_9dd090;
                s.prev = (short)(gLoadedList - gStreamingInfoBase_9dd090);
                s.next = gLoadedList->next;
                gLoadedList->next = (short)self;
                gStreamingInfoBase_9dd090[s.next].prev = (short)self;
            }
        } else if (!(s.flags & 8))
            RemoveModel_408cd0(id);
    }
}

// the first n ped slots let go of their models
// 0x40ca80
void ReleasePedSlots_40ca80(int n) {
    for (int i = 0; i < n; i++) {
        if (gPedModelSlots[i] < 0)
            continue;
        IsDeletableInline_40ca80(gPedModelSlots[i]);
        IsDeletableInline_40ca80(gModelInfos_40a[gPedModelSlots[i]]->m_nTxdIndex + 20000);
        gNumPedModels--;
        gPedModelSlots[i] = -1;
    }
}

int rand_853e0c();                     // 0x853e0c rand
extern int gPedTypeGroups_945d98[][3]; // 0x945d98: ped group per type, 3 variants (index 0xc9d014)
extern int g_c9d014;                   // 0xc9d014
// ped slots for the special populations: 0 two models of types 13 / 14 (the second near the first),
// 1 one model of type 11, 2 eight consecutive models of type 12
// 0x40cc20
void StreamSpecialPeds_40cc20(int kind) {
    switch (kind) {
        case 0: {
            int a = rand_853e0c() % gGroupCounts[gPedTypeGroups_945d98[13][0]];
            int b = a - (int)((float)((rand_853e0c() & 0xffff) * 3.0517578125e-05) * 6.0) + 3;
            b = b >= 0 ? b : 0;
            b = gGroupCounts[gPedTypeGroups_945d98[14][0]] - 1 < b ? gGroupCounts[gPedTypeGroups_945d98[14][0]] - 1 : b;
            int m1 = gPedGroupModels[gPedTypeGroups_945d98[13][g_c9d014]][a];
            int m2 = gPedGroupModels[gPedTypeGroups_945d98[14][g_c9d014]][b];
            ReleasePedSlots_40ca80(2);
            RequestModel_408b00(m1, 8);
            gPedModelSlots[0] = m1;
            gNumPedModels++;
            RequestModel_408b00(m2, 8);
            gNumPedModels++;
            gPedModelSlots[1] = m2;
            break;
        }
        case 1: {
            int m = gPedGroupModels[gPedTypeGroups_945d98[11][g_c9d014]][rand_853e0c() % gGroupCounts[gPedTypeGroups_945d98[11][0]]];
            ReleasePedSlots_40ca80(1);
            RequestModel_408b00(m, 8);
            gNumPedModels++;
            gPedModelSlots[0] = m;
            break;
        }
        case 2: {
            ReleasePedSlots_40ca80(8);
            int count = gGroupCounts[gPedTypeGroups_945d98[12][0]];
            int start = (int)((float)((rand_853e0c() & 0xffff) * 3.0517578125e-05) * count);
            for (int i = 0; i < 8; i++) {
                int m = gPedGroupModels[gPedTypeGroups_945d98[12][g_c9d014]][(i + start) % gGroupCounts[gPedTypeGroups_945d98[12][0]]];
                RequestModel_408b00(m, 8);
                gNumPedModels++;
                gPedModelSlots[i] = m;
            }
            break;
        }
    }
}

// the 8 ped slots take the given models: -1 keeps a slot, -2 empties it
// 0x40ce10
void SetPedSlots_40ce10(int* models) {
    for (int i = 0; i < 8; i++) {
        int id = gPedModelSlots[i];
        if (models[i] < 0) {
            if (models[i] == -2 && id >= 0) {
                SetModelIsDeletable_40a060(id);
                IsDeletableInline_40ca80(gModelInfos_40a[id]->m_nTxdIndex + 20000);
                gNumPedModels--;
                gPedModelSlots[i] = -1;
            }
        } else {
            if (id >= 0) {
                IsDeletableInline_40ca80(id);
                IsDeletableInline_40ca80(gModelInfos_40a[id]->m_nTxdIndex + 20000);
                gNumPedModels--;
                gPedModelSlots[i] = -1;
            }
            RequestModel_408b00(models[i], 8);
            gNumPedModels++;
            gPedModelSlots[i] = models[i];
        }
    }
}

// the ped slots holding models 87, 244, 246, 256 or 257 are released
// 0x40cfd0
void ReleaseSomePedSlots_40cfd0() {
    for (int* p = gPedModelSlots; p < &gPedModelSlots[8]; p++) {
        int id = *p;
        switch (id) {
            case 0x57:
            case 0xf4:
            case 0xf6:
            case 0x100:
            case 0x101:
                IsDeletableInlineAdd_40cfd0(id);
                IsDeletableInlineAdd_40cfd0(gModelInfos_40a[*p]->m_nTxdIndex + 20000);
                gNumPedModels--;
                *p = -1;
                break;
        }
    }
}

extern float gLodRadius_c077a4;               // 0xc077a4
extern CPtrNode_40d* gLodLists_40d7[30 * 30]; // 0xc2d1f0
// the lod lists' entities around pos (within 0xc077a4) get their models requested
// 0x40d730
void RequestLodsAround_40d730(float* pos, int flags) {
    float r = gLodRadius_c077a4;
    float minX = pos[0] - r;
    float maxX = pos[0] + r;
    float minY = pos[1] - r;
    float maxY = r + pos[1];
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
            ProcessEntitiesInSectorList_40d470(&gLodLists_40d7[y * 30 + x], pos[0], pos[1], minX, minY, maxX, maxY, r, flags);
}

// unreferenced txds (not wanted by a request) are removed until the memory use drops below limit
// 0x40e440
bool RemoveUnusedTxds_40e440(int limit) {
    for (int i = 0; i < 5000; i++) {
        if (gTxdPool_408->flags[i] & 0x80)
            continue;
        CTxdDef_408* d = &gTxdPool_408->objects[i];
        if (!d || !d->txd || GetTxdNumRefs_766100(i) || IsTxdUsedByRequests_409ef0(i))
            continue;
        RemoveModel_408cd0(i + 20000);
        if (gMemoryUsed_95c898 < limit)
            return true;
    }
    return false;
}

// the same going back through the loaded list (txds not flagged 0x20)
// 0x40e4c0
bool RemoveLoadedTxds_40e4c0(int limit) {
    CStreamingInfo_407* s = g_95c844->prev == -1 ? 0 : &gStreamingInfoBase_9dd090[g_95c844->prev];
    while (s != gLoadedList) {
        int id = (int)(s - gStreamingInfo_408);
        CStreamingInfo_407* prev = s->prev == -1 ? 0 : &gStreamingInfoBase_9dd090[s->prev];
        int txd = id - 20000;
        if ((unsigned)txd <= 4999 && !(s->flags & 0x20) && !GetTxdNumRefs_766100(txd)) {
            RemoveModel_408cd0(txd + 20000);
            if (gMemoryUsed_95c898 < limit)
                return true;
        }
        s = prev;
    }
    return false;
}

extern char g_9dd09a_40f7; // 0x9dd09a
extern char g_9dd09b_40f7; // 0x9dd09b
extern int g_9dd09c_40f7;  // 0x9dd09c
// everything streamed goes: requests, rw objects, unused models, flag 4, scripts, the special slots
// (their names cleared)
// 0x40f760
void RemoveAllStreamedModels_40f760() {
    gStreamedScripts_407.Func_475e90();
    RemoveRequestedModels_40f6e0();
    DeleteAllRwObjects_409450();
    RemoveUnusedModels_40e150();
    for (int id = 0; id < 26316; id++)
        if (gStreamingInfo_408[id].flags & 4)
            ClearModelFlag4(id);
    for (int i = 0; i < 0x52; i++)
        RemoveModel_408cd0(i + 0x6676);
    gIplLoadingDisabled = 0;
    g_95c808 = -1;
    g_9dd098 = 0;
    g_9dd09a_40f7 = 0;
    g_9dd09b_40f7 = 0;
    g_9dd09c_40f7 = 0;
    for (int id = 0x122; id < 300; id++) {
        RemoveModel_408cd0(id);
        gModelInfos_40a[id]->m_nKey = HashKeyUpper("");
    }
    for (int id = 0x180; id < 0x18a; id++) {
        RemoveModel_408cd0(id);
        gModelInfos_40a[id]->m_nKey = HashKeyUpper("");
    }
    for (int id = 300; id < 0x140; id++) {
        RemoveModel_408cd0(id);
        gModelInfos_40a[id]->m_nKey = HashKeyUpper("");
    }
}

// per level (0xc3099c) model pairs at 0x9140a8 / 0x9140b8 (cops, index 1..3): all may go again; with
// load, the current level's pair is requested; true when both are loaded
// SetModelTxdIsDeletable with the txd of model inlined (as the original does in StreamCopModels)
static void TxdIsDeletableInline_40a780(int model) {
    int t = gModelInfos_40a[model]->m_nTxdIndex + 20000;
    CStreamingInfo_407& s = gStreamingInfo_408[t];
    s.flags &= 0xfd;
    if (!(s.flags & 4)) {
        if (s.loadState == 1) {
            if (s.next == -1)
                s.AddToList(gLoadedList);
        } else if (!(s.flags & 8))
            RemoveModel_408cd0(t);
    }
}

// 0x40a780
bool StreamCopModels_40a780(char load) {
    int level = g_c3099c;
    for (int i = 1; i < 4; i++) {
        IsDeletableInline_40ca80(g_9140b8[i]);
        TxdIsDeletableInline_40a780(g_9140b8[i]);
    }
    for (int i = 1; i < 4; i++) {
        IsDeletableInline_40ca80(g_9140a8[i]);
        TxdIsDeletableInline_40a780(g_9140a8[i]);
    }
    if (level && load) {
        RequestModel_408b00(g_9140b8[level], 8);
        RequestModel_408b00(g_9140a8[level], 8);
        if (gStreamingInfo_408[g_9140b8[level]].loadState == 1 && gStreamingInfo_408[g_9140a8[level]].loadState == 1)
            return true;
    }
    return false;
}

// the same for the pairs at 0x9140c8 / 0x9140d8
// 0x40ac30
bool StreamCopModels2_40ac30(char load) {
    int level = g_c3099c;
    for (int i = 1; i < 4; i++) {
        IsDeletableInline_40ca80(g_9140d8[i]);
        TxdIsDeletableInline_40a780(g_9140d8[i]);
    }
    for (int i = 1; i < 4; i++) {
        IsDeletableInline_40ca80(g_9140c8[i]);
        TxdIsDeletableInline_40a780(g_9140c8[i]);
    }
    if (level && load) {
        RequestModel_408b00(g_9140d8[level], 8);
        RequestModel_408b00(g_9140c8[level], 8);
        if (gStreamingInfo_408[g_9140d8[level]].loadState == 1 && gStreamingInfo_408[g_9140c8[level]].loadState == 1)
            return true;
    }
    return false;
}

extern float gCamFrontX_bfcdcc; // 0xbfcdcc
extern float gCamFrontY_bfcdd0; // 0xbfcdd0
static inline int Clamp119_40e9(int v) { return v > 0 ? (v > 0x76 ? 0x77 : v) : 0; }
// while the memory use is at or above limit: the sectors around the camera (10 each way) behind it drop
// unused models (0x409db0), then the not visible ones (0x409e50), loaded txds, then the sectors ahead;
// finally anything 0x40e1a0 frees
// 0x40e940
void DeleteRwObjectsBehindCamera_40e940(int limit) {
    if (gMemoryUsed_95c898 < limit)
        return;
    CVector* cam = CamPos_40f8();
    int px = (int)(float)floor((float)(cam->x / 50.0 + 60.0));
    cam = CamPos_40f8();
    int py = (int)(float)floor((float)(cam->y / 50.0 + 60.0));
    float fx = gCamFrontX_bfcdcc;
    float fy = gCamFrontY_bfcdd0;
    int start, end, step;
    if ((float)fabs(fx) <= (float)fabs(fy)) {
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
                if (RemoveUnusedSectorModels_409db0(&gSectors_408[Clamp119_40e9(x) + Clamp119_40e9(y) * 120][0], limit))
                    return;
                if (RemoveUnusedSectorModels_409db0(&gSectors_408[Clamp119_40e9(x) + Clamp119_40e9(y) * 120][1], limit))
                    return;
                if (RemoveUnusedSectorModels_409db0(&gRepeatSectors_408[(y & 0xf) * 0x10 + (x & 0xf)][2], limit))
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
                if (RemoveNonvisibleSectorModels_409e50(&gSectors_408[Clamp119_40e9(x) + Clamp119_40e9(y) * 120][0], limit))
                    return;
                if (RemoveNonvisibleSectorModels_409e50(&gSectors_408[Clamp119_40e9(x) + Clamp119_40e9(y) * 120][1], limit))
                    return;
                if (RemoveNonvisibleSectorModels_409e50(&gRepeatSectors_408[(y & 0xf) * 0x10 + (x & 0xf)][2], limit))
                    return;
            }
        if (RemoveLoadedTxds_40e4c0(limit))
            return;
        IncrementScanCode();
        for (int y = start; y != end; y -= step)
            for (int x = x0; x <= x1; x++) {
                if (RemoveUnusedSectorModels_409db0(&gSectors_408[Clamp119_40e9(x) + Clamp119_40e9(y) * 120][0], limit))
                    return;
                if (RemoveUnusedSectorModels_409db0(&gSectors_408[Clamp119_40e9(x) + Clamp119_40e9(y) * 120][1], limit))
                    return;
                if (RemoveUnusedSectorModels_409db0(&gRepeatSectors_408[(y & 0xf) * 0x10 + (x & 0xf)][2], limit))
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
                if (RemoveUnusedSectorModels_409db0(&gSectors_408[Clamp119_40e9(x) + Clamp119_40e9(y) * 120][0], limit))
                    return;
                if (RemoveUnusedSectorModels_409db0(&gSectors_408[Clamp119_40e9(x) + Clamp119_40e9(y) * 120][1], limit))
                    return;
                if (RemoveUnusedSectorModels_409db0(&gRepeatSectors_408[(y & 0xf) * 0x10 + (x & 0xf)][2], limit))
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
                if (RemoveNonvisibleSectorModels_409e50(&gSectors_408[Clamp119_40e9(x) + Clamp119_40e9(y) * 120][0], limit))
                    return;
                if (RemoveNonvisibleSectorModels_409e50(&gSectors_408[Clamp119_40e9(x) + Clamp119_40e9(y) * 120][1], limit))
                    return;
                if (RemoveNonvisibleSectorModels_409e50(&gRepeatSectors_408[(y & 0xf) * 0x10 + (x & 0xf)][2], limit))
                    return;
            }
        if (RemoveLoadedTxds_40e4c0(limit))
            return;
        IncrementScanCode();
        for (int x = start; x != end; x -= step)
            for (int y = y0; y <= y1; y++) {
                if (RemoveUnusedSectorModels_409db0(&gSectors_408[Clamp119_40e9(x) + Clamp119_40e9(y) * 120][0], limit))
                    return;
                if (RemoveUnusedSectorModels_409db0(&gSectors_408[Clamp119_40e9(x) + Clamp119_40e9(y) * 120][1], limit))
                    return;
                if (RemoveUnusedSectorModels_409db0(&gRepeatSectors_408[(y & 0xf) * 0x10 + (x & 0xf)][2], limit))
                    return;
            }
    }
    while (gMemoryUsed_95c898 >= limit)
        if (!Func_40e1a0(0))
            return;
}
