#include "Placeable.h"
#include "Vector.h"
#include <math.h>
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Pool.h"
#include "StreamingInfo_407.h"

// Unit 0x4071e0-0x40ff50 (split from unit_40418d.cpp; start: low objmap boundary): model streaming (streaming
// info, image list, requests, channels, load scene).
// HANDLE table indexed by (file id >> 24) (0x406980); entries are closed with CloseHandle.
extern HANDLE g_fileHandles[];   // 0x95bc08
extern char   g_fileNames[][64]; // 0x95bc90, cleared per slot on close (name inferred: 64-byte strings)
// Streaming state set up by 0x406c40 (names from usage).
extern DWORD  g_fileFlags;       // 0x95bbd8: CreateFile flags, FILE_FLAG_OVERLAPPED (| NO_BUFFERING)

// streaming image (IMG) list: 8 slots of 0x30 (name, flag +0x28, file handle +0x2c)
struct CImgSlot_408 { char name[0x28]; char used; char pad[3]; int handle; };
extern CImgSlot_408 gImgs_95c4d0[8]; // 0x95c4d0
int OpenFileSlot(const char* name, int unused);  // (unit_4063e0.cpp)
int OpenFileSlot(const char* name, int unused); // 0x4068d0
extern int gImgHandles_95c4fc_407[]; // 0x95c4fc: 0x30-byte image slots, handle at +0x2c
// population model groups: counts at 0xc9bfd0, 23 model ids each at 0xc9c090
extern short gPedGroupCounts_c9bfd0[];      // 0xc9bfd0
extern unsigned short gPedGroups_c9c090[][23]; // 0xc9c090
bool IsModelInGroup_4070f0(int group, unsigned model);  // (unit_4063e0.cpp)
void RequestModel_408b00(int id, int flags); // 0x408b00 (below)

// 0x4072a0
void RequestTxd_4072a0(int slot, int flags) { RequestModel_408b00(slot + 20000, flags); }

// 0x4072c0
void RequestAnim_4072c0(int block, int flags) { RequestModel_408b00(block + 0x63e7, flags); }

// random int in [lo, hi) from rand()
// 0x407320
int RandomRange_407320(int lo, int hi) {
    float r = (rand() & 0xffff) * 3.0517578125e-05;
    return (int)(r * (hi - lo)) + lo;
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
    short self = (short)(this - gStreamingInfoBase_9dd090);
    prev = (short)(head - gStreamingInfoBase_9dd090);
    next = head->next;
    head->next = self;
    gStreamingInfoBase_9dd090[next].prev = self;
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
int AddImageToList_4077f0(const char* name, bool notPlayer) {
    for (int i = 0; i < 8; i++)
        if (!gImgs_95c4d0[i].name[0]) {
            strcpy(gImgs_95c4d0[i].name, name);
            gImgs_95c4d0[i].handle = OpenFileSlot(name, 0);
            gImgs_95c4d0[i].used = notPlayer;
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
extern CStreamingChannel_40 gChannels_95c650[2]; // 0x95c650
extern char* gStreamingBuffers_95c890[2];        // 0x95c890
extern char  gLoadingBigModel_95c4cc;            // 0x95c4cc
extern int   gChannelError_95c780;               // 0x95c780
int  ReadSectors(int ch, void* buf, unsigned pos, int count); // 0x406af0
unsigned CdStreamGetStatus_406460(int ch);       // 0x406460
bool ProcessLoadingChannel_40f330(int ch);       // 0x40f330
void Func_552b40();                              // 0x552b40
void Func_59cbe0();                              // 0x59cbe0
void Func_59cbf0();                              // 0x59cbf0
void ShowMessage_58cfd0(const char* key, int a, int b); // 0x58cfd0
// a read failed: shows CDERROR and retries the channel until it loads
// 0x4078c0
void RetryLoadFile_4078c0(int ch) {
    Func_552b40();
    if (gChannelError_95c780 != -1) {
        Func_59cbe0();
        CStreamingChannel_40& c = gChannels_95c650[ch];
        while (gChannelError_95c780 != -1) {
            ShowMessage_58cfd0("CDERROR", 1, 0);
            switch (c.state) {
            case 0:
                goto retry;
            case 1:
                if (ProcessLoadingChannel_40f330(ch)) {
                    if (c.state == 2)
                        ProcessLoadingChannel_40f330(ch);
                    gChannelError_95c780 = -1;
                }
                break;
            case 3: {
                c.retries++;
                unsigned st = CdStreamGetStatus_406460(ch);
                if (st == 0xff) {
                    if (CdStreamGetStatus_406460(ch) == 0xff)
                        break;
                } else if (st == 0xfa)
                    break;
            retry:
                ReadSectors(ch, gStreamingBuffers_95c890[ch], c.sector, c.size);
                c.state = 1;
                c.counter = -600;
                break;
            }
            }
        }
    }
    Func_59cbf0();
}

extern CStreamingInfo_407* gStreamingInfoBase_9dd090; // 0x9dd090
extern CStreamingInfo_407* gRequestedListHead_407;   // 0x95c840
extern CStreamingInfo_407* gRequestedListTail_407;   // 0x95c83c
struct CModelVirt_407 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual char GetModelType(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual int GetAnimFileIndex(); };
extern CModelVirt_407* gModelInfos_407[20000]; // 0xb12818
static CStreamingInfo_407* NextInList_407(CStreamingInfo_407* s) {
    return s->next == -1 ? 0 : &gStreamingInfoBase_9dd090[s->next];
}
// does a requested (or channel-loading) model use this anim block?
// 0x407d70
bool IsAnimBlockUsed_407d70(int block) {
    for (CStreamingInfo_407* s = NextInList_407(gRequestedListHead_407); s != gRequestedListTail_407;
         s = NextInList_407(s)) {
        int id = (int)(s - gStreamingInfoBase_9dd090);
        if (id < 20000 && gModelInfos_407[id]->GetAnimFileIndex() == block)
            return true;
    }
    for (int i = 0; i < 16; i++)
        for (int ch = 0; ch < 2; ch++) {
            int id = gChannels_95c650[ch].modelIds[i];
            if (id != -1 && id < 20000 && gModelInfos_407[id]->GetAnimFileIndex() == block)
                return true;
        }
    return false;
}

// 0x407e80
void Func_407e80() {}

// 0x407e90
void Func_407e90() {}

extern unsigned gStreamMemAvail_914074; // 0x914074
extern unsigned gStreamMemUsed_95c898;  // 0x95c898
bool Func_40e1a0(int flags);            // 0x40e1a0: remove a least-used model
void Func_40e940(unsigned limit);       // 0x40e940: delete objects behind the camera
extern int g_95c4a0_408;             // 0x95c4a0: GTA3.IMG slot
extern int g_95c49c_408;             // 0x95c49c: GTA_INT.IMG slot
static int AddImage_408720(const char* name) {
    for (int i = 0; i < 8; i++)
        if (!gImgs_95c4d0[i].name[0]) {
            strcpy(gImgs_95c4d0[i].name, name);
            gImgs_95c4d0[i].handle = OpenFileSlot(name, 0);
            gImgs_95c4d0[i].used = 1;
            return i;
        }
    return 0;
}
struct CTxdDef_408 { void* txd; short refs; short parent; unsigned hash; };
struct CTxdPool_408 { CTxdDef_408* objects; unsigned char* flags; };
extern CTxdPool_408* gTxdPool_408; // 0xd14018
extern char* gCurrentZoneInfo_c98fd8;   // 0xc98fd8
extern int   gPopCycleHour_c98fe0;      // 0xc98fe0
extern int   gPopCycleDay_c98fe4;       // 0xc98fe4
extern unsigned char gPopCycle_c98fe8[]; // 0xc98fe8: car group weights per zone type / time
extern char g_9e0c81_408; // 0x9e0c81
extern char g_9e0ca3_408; // 0x9e0ca3
extern char g_9e0c86_408; // 0x9e0c86
extern char g_9e0c87_408; // 0x9e0c87
extern char g_9e0c84_408; // 0x9e0c84
extern char g_9e0c9e_408; // 0x9e0c9e
// cars the current zone may spawn: forced groups by the special flags, else any car group with a
// weight now (0..17), or a gang group of the zone (18..27)
// 0x408080
bool IsCarModelNeededInCurrentZone_408080(unsigned model) {
    char* zone = gCurrentZoneInfo_c98fd8;
    if (!zone)
        return false;
    if (g_9e0c81_408) {
        for (int i = 0; i < gPedGroupCounts_c9bfd0[4]; i++)
            if (gPedGroups_c9c090[4][i] == model)
                return true;
        return false;
    }
    if (g_9e0ca3_408)
        return IsModelInGroup_4070f0(3, model);
    if (g_9e0c86_408)
        return IsModelInGroup_4070f0(0x1e, model);
    if (g_9e0c87_408)
        return IsModelInGroup_4070f0(0x1f, model);
    if (g_9e0c84_408)
        return IsModelInGroup_4070f0(0x20, model);
    if (g_9e0c9e_408)
        return IsModelInGroup_4070f0(0x21, model);
    unsigned char* w = gPopCycle_c98fe8 + ((zone[0xf] & 0x1f) + (gPopCycleHour_c98fe0 + gPopCycleDay_c98fe4 * 2) * 0x14) * 0x12;
    for (int g = 0; g < 0x12; g++)
        if (w[g] && IsModelInGroup_4070f0(g, model))
            return true;
    for (int g = 0x12; g - 0x12 < 10; g++)
        if (zone[g - 0x12] && IsModelInGroup_4070f0(g, model))
            return true;
    return false;
}

// 0x408200
void Func_408200() {}

struct CIdList_4083 {
    void Add(short id); // 0x62f5d0
    short ids[23];
};
extern CIdList_4083 gSpecialCars_c9bcf0;     // 0xc9bcf0
extern CIdList_4083 gAppropriateCars_c9bd50; // 0xc9bd50
extern CIdList_4083 gInappropriateCars_c9bd20; // 0xc9bd20
extern CIdList_4083 gGangCars_c9bd80[10];    // 0xc9bd80
extern CIdList_4083 gLoadedVehicles_4083;    // 0x95c80c
extern char* gModelInfos_4083[20000];        // 0xb12818
// a loaded vehicle model goes into the car lists it belongs to
// 0x408300
bool AddToLoadedVehiclesList_408300(int model) {
    gModelInfos_4083[model][0x50] = 0;
    CIdList_4083* l = 0;
    for (int i = 0; i < gPedGroupCounts_c9bfd0[29]; i++)
        if (gPedGroups_c9c090[29][i] == (unsigned)model) {
            l = &gSpecialCars_c9bcf0;
            break;
        }
    if (!l)
        l = IsCarModelNeededInCurrentZone_408080(model) ? &gAppropriateCars_c9bd50 : &gInappropriateCars_c9bd20;
    l->Add((short)model);
    for (int g = 0; g < 10; g++)
        for (int i = 0; i < gPedGroupCounts_c9bfd0[18 + g]; i++)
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
    void Remove() { prev->next = next; next->prev = prev; }
    void Insert(CLinkNode_408* n) { n->prev = prev; prev->next = n; n->next = this; prev = n; }
};
struct CLinkList_408 {
    CLinkNode_408 head, tail, freeHead, freeTail;
    CLinkNode_408* Insert(void* const& item);
};
// takes a free node, puts item in it and links it in after the head (0 if none is free)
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

// the dictionary of a txd slot (sic: a free slot reads address 0)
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
        gImgs_95c4d0[i].name[0] = 0;
        gImgs_95c4d0[i].handle = 0;
    }
    g_95c4a0_408 = AddImage_408720("MODELS\\GTA3.IMG");
    g_95c49c_408 = AddImage_408720("MODELS\\GTA_INT.IMG");
}

extern CStreamingInfo_407 gStreamingInfo_408[26316]; // 0x95c8a0
extern CStreamingInfo_407* gLoadedList_95c848;     // 0x95c848: head of the loaded list
extern CStreamingInfo_407* gRequestedList_95c840;  // 0x95c840: head of the requested list
extern int gNumPriorityRequests_95c78c;            // 0x95c78c
extern int gNumRequests_95c89c;                    // 0x95c89c
struct CModelVirt_408 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual char GetModelType(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual int GetAnimFileIndex(); // slots 4 (+0x10) and 14 (+0x38)
    void Func_4ceba0(); // 0x4ceba0: drops a reference and the txd's
};
extern CModelVirt_408* gModelInfos_408[20000];     // 0xb12818
struct CEntityV_408 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6();
    virtual void CreateRwObject(); // +0x1c
};
struct CPtrNode_408 {
    CEntityV_408* item;
    CPtrNode_408* next;
};
extern CPtrNode_408* gSectors_408[120 * 120][2];      // 0xc103f0
extern CPtrNode_408* gRepeatSectors_408[16 * 16][3];  // 0xc2c5f0
extern int gCurrArea_408;                             // 0xbffbe4
static void Instance_408(CPtrNode_408* n) {
    for (; n; n = n->next) {
        char* e = (char*)n->item;
        if (((unsigned char)e[0x2f] == gCurrArea_408 || (unsigned char)e[0x2f] == 0xd) && !*(int*)(e + 0x18))
            n->item->CreateRwObject();
    }
}
// rw objects for the loaded entities of this area in the streaming square around pos
// 0x408890
void InstanceLoadedModels_408890(float* pos) {
    float r = gCurrArea_408 ? 40.0f : 80.0f;
    float x = pos[0], y = pos[1];
    int x0 = (int)(float)floor((float)((x - r) / 50.0 + 60.0));
    if (x0 < 0) x0 = 0;
    int y0 = (int)(float)floor((float)((y - r) / 50.0 + 60.0));
    if (y0 < 0) y0 = 0;
    int x1 = (int)(float)floor((float)((x + r) / 50.0 + 60.0));
    if (x1 > 0x76) x1 = 0x77;
    int y1 = (int)(float)floor((float)((r + y) / 50.0 + 60.0));
    if (y1 > 0x76) y1 = 0x77;
    for (int j = y0; j <= y1; j++)
        for (int i = x0; i <= x1; i++) {
            int sx = i < 0 ? 0 : i > 0x76 ? 0x77 : i;
            int sy = j < 0 ? 0 : j > 0x76 ? 0x77 : j;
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
            gNumPriorityRequests_95c78c++;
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
                s.AddToList(gLoadedList_95c848);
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
            CModelVirt_408* m = gModelInfos_408[id];
            RequestTxd_4072a0(*(short*)((char*)m + 0xa), flags);
            int anim = m->GetAnimFileIndex();
            if (anim != -1)
                RequestAnim_4072c0(anim, 8);
        } else if (id < 25000) {
            int parent = GetTxdParent_4086d0(id - 20000);
            if (parent != -1)
                RequestTxd_4072a0(parent, flags);
        }
        s.AddToList(gRequestedList_95c840);
        gNumRequests_95c89c++;
        if (flags & 0x10)
            gNumPriorityRequests_95c78c++;
        break;
    }
    s.flags = 0;
    s.flags |= (unsigned char)flags;
    s.loadState = 2;
}

struct CModelVirt2_408 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual char GetModelType(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void DeleteRwObject(); }; // slots 4 (+0x10), 8 (+0x20)
extern int  gNumPedModels_95c79c;     // 0x95c79c
extern int  gPedModelSlots_95c7e8[8]; // 0x95c7e8
extern int  gMemoryUsed_95c898;       // 0x95c898
void RemoveCarModel_4083f0(int id);   // 0x4083f0
void RemoveTxd_7664d0(int slot);      // 0x7664d0
void RemoveCol_41b4c0(int slot);      // 0x41b4c0
void RemoveIpl_404c00(int slot);      // 0x404c00
void RemoveNodes_4509e0(int area);    // 0x4509e0
void RemoveAnimBlock_4de0d0(int block); // 0x4de0d0
void RemoveScript_4760e0(int script); // 0x4760e0
void Func_761230();                   // 0x761230
// unloads a model id (whatever it is), takes it off the lists and channels
// 0x408cd0
void RemoveModel_408cd0(int id) {
    CStreamingInfo_407& s = gStreamingInfo_408[id];
    if (!s.loadState)
        return;
    if (s.loadState == 1) {
        if (id < 20000) {
            CModelVirt2_408* m = (CModelVirt2_408*)gModelInfos_408[id];
            m->DeleteRwObject();
            if (m->GetModelType() == 7)
                for (int i = 0; i < 8; i++)
                    if (gPedModelSlots_95c7e8[i] == id) {
                        gNumPedModels_95c79c--;
                        gPedModelSlots_95c7e8[i] = -1;
                    }
            if (m->GetModelType() == 6)
                RemoveCarModel_4083f0(id);
        } else if (id < 25000)
            RemoveTxd_7664d0(id - 20000);
        else if (id < 0x62a7)
            RemoveCol_41b4c0(id - 25000);
        else if (id < 0x63a7)
            RemoveIpl_404c00(id - 0x62a7);
        else if (id < 0x63e7)
            RemoveNodes_4509e0(id - 0x63a7);
        else if (id < 0x649b)
            RemoveAnimBlock_4de0d0(id - 0x63e7);
        else if (id > 0x6675)
            RemoveScript_4760e0(id - 0x6676);
        gMemoryUsed_95c898 -= s.cdSize * 0x800;
    }
    if (s.next == -1) {
        if (s.loadState == 3)
            for (int i = 0; i < 16; i++)
                for (int ch = 0; ch < 2; ch++)
                    if (gChannels_95c650[ch].modelIds[i] == id)
                        gChannels_95c650[ch].modelIds[i] = -1;
    } else {
        if (s.loadState == 2) {
            gNumRequests_95c89c--;
            if (s.flags & 0x10) {
                s.flags &= 0xef;
                gNumPriorityRequests_95c78c--;
            }
        }
        gStreamingInfoBase_9dd090[s.next].prev = s.prev;
        gStreamingInfoBase_9dd090[s.prev].next = s.next;
        s.next = -1;
        s.prev = -1;
    }
    if (s.loadState == 4) {
        if (id < 20000)
            Func_761230();
        else if (id < 25000)
            RemoveTxd_7664d0(id - 20000);
        else if (id < 0x62a7)
            RemoveCol_41b4c0(id - 25000);
        else if (id < 0x63a7)
            RemoveIpl_404c00(id - 0x62a7);
        else if (id > 0x63e6 && id < 0x649b)
            RemoveAnimBlock_4de0d0(id - 0x63e7);
        else if (id > 0x6675)
            RemoveScript_4760e0(id - 0x6676);
    }
    s.loadState = 0;
}

extern char g_bd6f3e_409;  // 0xbd6f3e
extern char g_95c93c_409;  // 0x95c93c: load state of anim block 0 (ped.ifp, id 0x63e7)
struct RwMemory_409 { void* start; unsigned length; };
void* RwStreamInitialize_409(void* stream, int owns, int type, int access, void* data); // 0x821020 (RenderWare)
int   RwStreamClose_409(void* s, void* data);              // 0x821630 (RenderWare)
bool  FinishLoadClumpFile_547500(void* stream, int id);    // 0x547500
bool  AddToLoadedVehiclesList_408300(int id);              // 0x408300
void  RemoveTxdRef_7660d0(int slot);                       // 0x7660d0
void  AddTxdRef(int slot);                                 // 0x766060
void  SetCurrentTxd(int slot);                             // 0x766020
void  RemoveAnimBlockRef_4de180(int block);                // 0x4de180
bool  FinishLoadTxd_766480(int slot, void* stream);        // 0x766480
extern char g_95c4a4_409[];                                // 0x95c4a4: the memory RwStream
// the second half of a model too big for one channel buffer (load state 4)
// 0x409050
bool FinishLoadingLargeFile_409050(char* buf, int id) {
    CStreamingInfo_407& s = gStreamingInfo_408[id];
    if (s.loadState != 4) {
        if (id < 20000)
            gModelInfos_408[id]->Func_4ceba0();
        return false;
    }
    RwMemory_409 mem;
    mem.start = buf;
    mem.length = s.cdSize << 0xb;
    SetLastError(0);
    void* st = RwStreamInitialize_409(g_95c4a4_409, 0, 3, 1, &mem);
    bool ok;
    if (id < 20000) {
        CModelVirt_408* m = gModelInfos_408[id];
        short txd = *(short*)((char*)m + 0xa);
        SetCurrentTxd(txd);
        ok = false;
        if (FinishLoadClumpFile_547500(st, id))
            ok = AddToLoadedVehiclesList_408300(id);
        m->Func_4ceba0();
        RemoveTxdRef_7660d0(txd);
        if (m->GetAnimFileIndex() != -1)
            RemoveAnimBlockRef_4de180(m->GetAnimFileIndex());
    } else if (id < 25000) {
        AddTxdRef(id - 20000);
        ok = FinishLoadTxd_766480(id - 20000, st);
        RemoveTxdRef_7660d0(id - 20000);
    } else
        ok = (char)(id >> 24) != 0; // sic: the byte the original leaves in the flag
    RwStreamClose_409(st, &mem);
    gMemoryUsed_95c898 += s.cdSize * 0x800;
    s.loadState = 1;
    if (!ok) {
        RemoveModel_408cd0(id);
        RequestModel_408b00(id, s.flags);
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
            if (!onlyPriority || !gNumPriorityRequests_95c78c || (s->flags & 0x10)) {
                if (id < 20000) {
                    int txd = *(short*)((char*)gModelInfos_408[id] + 0xa);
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
                } else if ((unsigned)(id - 0x63e7) < 0xb4 && (g_bd6f3e_409 || g_95c93c_409 != 1)) {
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
    if (lowestId == -1 && gNumPriorityRequests_95c78c) {
        gNumPriorityRequests_95c78c = 0;
        return GetNextFileOnCd_4091c0(pos, false);
    }
    return lowestId;
}

struct CEntityV_409 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7();
    virtual void DeleteRwObject(); // +0x20
};
struct CPtrNode_409 {
    CEntityV_409* item;
    CPtrNode_409* next;
};
extern CPtrNode_409* gSectors_c103f0[120 * 120][2];       // 0xc103f0: buildings, dummies
extern CPtrNode_409* gRepeatSectors_c2c5f8[16 * 16][3];   // 0xc2c5f8
static void DeleteRwObjects_409(CPtrNode_409* n) {
    while (n) {
        CEntityV_409* e = n->item;
        n = n->next;
        if (!(*(unsigned*)((char*)e + 0x1c) & 0x2400))
            e->DeleteRwObject();
    }
}
// every streamed entity of the world drops its rw object (not flagged 0x2400: kept / big buildings)
// 0x409450
void DeleteAllRwObjects_409450() {
    for (int y = 0; y < 120; y++)
        for (int x = 0; x < 120; x++) {
            int cx = x < 0 ? 0 : x > 0x76 ? 0x77 : x;
            int cy = y < 0 ? 0 : y > 0x76 ? 0x77 : y;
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
extern CPool_409* gDummyPool_c018b0;   // 0xc018b0 (0x38 per dummy)
extern char* gCamera_bfcd9c;           // 0xbfcd9c (+0x84: the streaming area)
bool IsEntityInRange_409(char* e, float* pos, float range); // 0x56b070
void RequestModel_409(int id, int flags);               // 0x408b00
// requests the models of dummies flagged 0x100 that are in range of pos
// 0x4097e0
void RequestDummyModelsNear_4097e0(float* pos) {
    CPool_409* p = gDummyPool_c018b0;
    float range = *(float*)(gCamera_bfcd9c + 0x84);
    for (int i = p->size; i;) {
        i--;
        char* d = p->objects + i * 0x38;
        if (!(p->flags[i] & 0x80) && d && (*(unsigned*)(d + 0x1c) & 0x100) && IsEntityInRange_409(d, pos, range))
            RequestModel_409(*(short*)(d + 0x22), 0);
    }
}

extern CLinkList_408 gRwObjectList_9dd0b8; // 0x9dd0b8: entities with a RW object
struct CEntityV_409a {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void DeleteRwObject(); // +0x20
};
// links an entity with a RW object into the list (entity types 2 and 3 are not kept); when the
// list is full, the RW object of the oldest entity without flags 0x2400 is deleted first
// 0x409a30
CLinkNode_408* AddEntity_409a30(void* e) {
    char t = *((char*)e + 0x36) & 7;
    if (t == 3 || t == 2)
        return 0;
    CLinkNode_408* n = gRwObjectList_9dd0b8.freeHead.prev;
    if (n == &gRwObjectList_9dd0b8.freeTail) {
        CLinkNode_408* l;
        for (l = gRwObjectList_9dd0b8.tail.next; l != &gRwObjectList_9dd0b8.head; l = l->next)
            if (!(*(unsigned*)((char*)l->item + 0x1c) & 0x2400))
                break;
        if (l != &gRwObjectList_9dd0b8.head)
            ((CEntityV_409a*)l->item)->DeleteRwObject();
        return gRwObjectList_9dd0b8.Insert(e);
    }
    n->item = e;
    n->Remove();
    gRwObjectList_9dd0b8.head.Insert(n);
    return n;
}

// is the txd still needed by a requested (or channel-loading) model or txd?
// 0x409ef0
bool IsTxdUsedByRequests_409ef0(int txd) {
    for (CStreamingInfo_407* s = NextInList_407(gRequestedListHead_407); s != gRequestedListTail_407;
         s = NextInList_407(s)) {
        int id = (int)(s - gStreamingInfoBase_9dd090);
        if (id < 20000) {
            if (*(short*)((char*)gModelInfos_408[id] + 0xa) == txd)
                return true;
        } else if (id < 25000) {
            if (GetTxdParent_4086d0(id - 20000) == txd)
                return true;
        }
    }
    for (int i = 0; i < 16; i++) {
        unsigned rel = (unsigned)(i - 20000); // sic: the original compares the loop index, not the id
        for (int ch = 0; ch < 2; ch++) {
            int id = gChannels_95c650[ch].modelIds[i];
            if (id == -1)
                continue;
            int t;
            if (id < 20000)
                t = *(short*)((char*)gModelInfos_408[id] + 0xa);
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

struct RwChunkHeader_40d { int type, length, version, buildNum, isComplex; };
struct CModelVirt3_40d { virtual void v0(); virtual char* AsAtomic(); virtual void v2(); virtual void v3();
    virtual char GetModelType(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual int GetRwModelType(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual int GetAnimFileIndex(); }; // slots 1, 4, 9 (+0x24), 14 (+0x38)
int   RwStreamReadChunkHeaderInfo_821da0(void* s, RwChunkHeader_40d* h); // 0x821da0 (RenderWare)
void* RtDictSchemaStreamReadDict_803a50(void* schema, void* stream);     // 0x803a50 (RenderWare)
void  RtDictSchemaSetCurrentDict_803700(void* schema, void* dict);       // 0x803700 (RenderWare)
void  RtDictDestroy_803940(void* dict);                                  // 0x803940 (RenderWare)
extern char gUVAnimSchema_956690[];                                       // 0x956690
bool  LoadAtomicFromStream_547280(void* stream, int id);  // 0x547280
bool  LoadClumpFromStream_547360(void* stream, int id);   // 0x547360
void  AddAnimBlockRef_4de140(int block);                  // 0x4de140
void* GetTxdOfSlot_4086a0(int slot);                    // 0x4086a0
bool  LoadTxd_766410(int slot, void* stream);             // 0x766410 (streaming/unit_765c20.cpp)
bool  StartLoadTxd_765f80(int slot, void* stream);        // 0x765f80
bool  LoadCol_41b460(int slot, char* buf, int size);      // 0x41b460
bool  LoadIpl_406140(int slot, char* buf, int size);      // 0x406140
void  LoadNodes_456780(void* stream, int area);           // 0x456780
void  LoadAnimFile_4dea80(void* stream, bool a, int b);   // 0x4dea80
void  Func_4dde40();                                      // 0x4dde40
void  LoadCarRecording_45ef00(void* stream, int id, int size); // 0x45ef00
void  LoadStreamedScript_476040(void* stream, int id);    // 0x476040
extern char gAnimBlockLoaded_bd4ba0[][0x20];              // 0xbd4ba0: +0 of each 0x20-byte anim block (+0x10 of the record)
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
            s.AddToList(gLoadedList_95c848);
    } else if (!(s.flags & 8))
        RemoveModel_408cd0(id);
}



extern char* gModelInfos_40a[20000]; // 0xb12818
// the same for the model's txd
// 0x40a0c0
void SetModelTxdIsDeletable_40a0c0(int id) {
    int t = *(short*)(gModelInfos_40a[id] + 10) + 20000;
    CStreamingInfo_407& s = gStreamingInfo_408[t];
    s.flags &= 0xfd;
    if (s.flags & 4)
        return;
    if (s.loadState == 1) {
        if (s.next == -1)
            s.AddToList(gLoadedList_95c848);
    } else if (!(s.flags & 8))
        RemoveModel_408cd0(t);
}

struct CDirectory_40a {
    bool FindItem(const char* name, unsigned* offset, unsigned* size); // 0x541db0
};
extern CDirectory_40a* gStreamingDir_95c4c8;   // 0x95c4c8
struct CModelInfoS_40a {
    void ClearTexDictionary();               // 0x4ceb60
    void SetTexDictionary(const char* name); // 0x4ceb30
};
struct CPedS_40a {
    bool IsPlayer();                         // 0x5fb9a0
    bool CanBeDeleted();                     // 0x5fb220
};
struct CObjectS_40a {
    bool CanBeDeleted();                     // 0x5b6000
};
struct CObjectV_40a {
    virtual void DeletingDtor(unsigned flags);
};
struct CPool_40a {
    char* objects;
    signed char* flags;
    int size;
};
extern CPool_40a* gPedPool_40a;              // 0xc018a8
extern CPool_40a* gObjectPool_40a;           // 0xc018b4
struct CTxdPool_40a {
    char* objects;
    signed char* flags;
};
extern CTxdPool_40a* gTxdPool_40a;           // 0xd14018
extern char gStreamingInfo_40a[][0x14];      // 0x95c8a0
unsigned HashKey_40a(const char* s);          // 0x54d090
void RemovePed_40a(char* ped);               // 0x48b780
void WorldRemove_40a(void* e);               // 0x57c480
void WorldRemoveReferencesToDeletedObject_40a(void* e); // 0x57e7e0
void AddTxdRef_40a(int slot);                // 0x766060
void RemoveTxdRef_40a(int slot);             // 0x7660d0
int  FindTxdSlot_40a(const char* name);      // 0x765ea0
void  RemoveModel_40a(int id);               // 0x408cd0
// a special model (player / cutscene peds, objects) streamed from its own cd image entry under the
// given name: users of the old model removed, the txd of that name (or "generic") used
// 0x40a1a0
void RequestSpecialModel_40a1a0(int id, const char* name, int flags) {
    char* mi = gModelInfos_40a[id];
    unsigned key = *(unsigned*)(mi + 4);
    char* si = gStreamingInfo_40a[id];
    if (HashKey_40a(name) == key && *(int*)(si + 0xc)) {
        RequestModel_408b00(id, flags);
        si[6] |= 0x80;
        return;
    }
    if (*(short*)(mi + 8) > 0) {
        for (int i = gPedPool_40a->size; i;) {
            i--;
            if (*(short*)(mi + 8) < 1)
                break;
            char* p = gPedPool_40a->objects + i * 0x7c4;
            if (!(gPedPool_40a->flags[i] & 0x80) && p && *(short*)(p + 0x22) == id && !((CPedS_40a*)p)->IsPlayer()
                && ((CPedS_40a*)p)->CanBeDeleted())
                RemovePed_40a(p);
        }
        for (int i = gObjectPool_40a->size; i;) {
            i--;
            if (*(short*)(mi + 8) < 1)
                break;
            char* o = gObjectPool_40a->objects + i * 0x19c;
            if (!(gObjectPool_40a->flags[i] & 0x80) && o && *(short*)(o + 0x22) == id
                && ((CObjectS_40a*)o)->CanBeDeleted()) {
                WorldRemove_40a(o);
                WorldRemoveReferencesToDeletedObject_40a(o);
                ((CObjectV_40a*)o)->DeletingDtor(1);
            }
        }
    }
    unsigned oldKey = *(unsigned*)(mi + 4);
    *(unsigned*)(mi + 4) = HashKey_40a(name);
    char* other = 0;
    for (int i = 0; i < 20000; i++) {
        char* m = gModelInfos_40a[i];
        if (m && *(unsigned*)(m + 4) == oldKey)
            other = m;
    }
    int txd;
    if (other && (txd = *(short*)(other + 10)) != -1
        && *(int*)(!(gTxdPool_40a->flags[txd] & 0x80) ? gTxdPool_40a->objects + txd * 0xc : 0)) {
        AddTxdRef_40a(txd);
        RemoveModel_40a(id);
        RemoveTxdRef_40a(txd);
    } else
        RemoveModel_40a(id);
    unsigned offset, size;
    gStreamingDir_95c4c8->FindItem(name, &offset, &size);
    ((CModelInfoS_40a*)mi)->ClearTexDictionary();
    ((CModelInfoS_40a*)mi)->SetTexDictionary(FindTxdSlot_40a(name) == -1 ? "generic" : name);
    *(unsigned*)(si + 8) = offset & 0xffffff;
    *(unsigned*)(si + 0xc) = size;
    si[7] = (char)(offset >> 24);
    *(unsigned short*)(si + 4) = 0xffff;
    RequestModel_408b00(id, flags);
    si[6] |= 0x80;
}

// 0x40a5b0
void Func_40a5b0() {
    RequestModel_408b00(0x15a, 2);
    RequestModel_408b00(0x14e, 2);
    RequestModel_408b00(0x159, 2);
}

extern int gCopCars_914080[5];   // 0x914080
extern int gCopPeds_914094[5];   // 0x914094
extern int g_bffbe4_40a;         // 0xbffbe4
extern char g_9dd09a_40a;        // 0x9dd09a
extern char g_9dd09b_40a;        // 0x9dd09b
extern unsigned g_9dd09c_40a;    // 0x9dd09c
extern unsigned gTimeInMs_40a;   // 0xc0fd74
char* FindPlayerPed_40a(int i);  // 0x560f00
// keeps the cop ped and car of the level loaded (with wanted level <= 2 the level switches to the
// country-cop set 4 now and then), the other levels' ones may go
// 0x40a5e0
void StreamCopModels_40a5e0(int level) {
    if (g_bffbe4_40a)
        return;
    if (!FindPlayerPed_40a(-1) || *(int*)(FindPlayerPed_40a(-1) + 0x2c) > 2 || !level || g_9dd09b_40a)
        g_9dd09a_40a = 0;
    else {
        unsigned t = gTimeInMs_40a;
        if (g_9dd09c_40a < gTimeInMs_40a) {
            g_9dd09a_40a = !g_9dd09a_40a;
            g_9dd09c_40a = RandomRange_407320(30000, 50000) + t;
        }
        if (g_9dd09a_40a)
            level = 4;
    }
    if (gStreamingInfo_408[gCopPeds_914094[level]].loadState == 1 &&
        gStreamingInfo_408[gCopCars_914080[level]].loadState == 1) {
        for (int i = 0; i < 4; i++) {
            if (i == level)
                continue;
            if (level != 4) {
                SetModelIsDeletable_40a060(gCopPeds_914094[i]);
                SetModelTxdIsDeletable_40a0c0(gCopPeds_914094[i]);
            }
            SetModelIsDeletable_40a060(gCopCars_914080[i]);
            SetModelTxdIsDeletable_40a0c0(gCopCars_914080[i]);
        }
    }
    RequestModel_408b00(gCopPeds_914094[level], 2);
    RequestModel_408b00(gCopCars_914080[level], 2);
}

struct CEntityV_40d {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6();
    virtual void CreateRwObject(); // +0x1c
};
struct CModelInfoT_40d {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual unsigned char* GetTimeInfo(); // +0x14
};
struct CPtrNode_40d {
    char* item;
    CPtrNode_40d* next;
};
extern unsigned short gScanCode_c100c0;      // 0xc100c0
extern char gStreamingLoaded_95c8b0[][0x14]; // 0x95c8b0: load state (1 = loaded) per model
extern CModelInfoT_40d* gModelInfos_40d[];   // 0xb12818
extern int gCurrArea_40d;                    // 0xbffbe4
extern float gLodMultiplier_40d;             // 0xbfc538
bool GetIsTimeInRange_40d(unsigned char on, unsigned char off); // 0x53aff0
void RequestModel_40d(int id, int flags);    // 0x408b00
// an entity of a sector list wanted now (not yet loaded, streamed, this area, visible at this hour)
static CModelInfoT_40d* WantedModel_40d(char* e) {
    if (*(unsigned short*)(e + 0x2c) == gScanCode_c100c0)
        return 0;
    *(short*)(e + 0x2c) = gScanCode_c100c0;
    unsigned f = *(unsigned*)(e + 0x1c);
    if (gStreamingLoaded_95c8b0[*(short*)(e + 0x22)][0] == 1 || (f & 0x400)
        || ((unsigned char)e[0x2f] != gCurrArea_40d && (unsigned char)e[0x2f] != 0xd) || (f & 0x80000)
        || !((char)f < 0))
        return 0;
    CModelInfoT_40d* mi = gModelInfos_40d[*(short*)(e + 0x22)];
    unsigned char* t = mi->GetTimeInfo();
    if (t && !GetIsTimeInRange_40d(t[0], t[1]))
        return 0;
    return mi;
}
static void RequestEntityModel_40d(char* e, CModelInfoT_40d* mi, int flags) {
    if (*(int*)((char*)mi + 0x1c) && !*(int*)(e + 0x18))
        ((CEntityV_40d*)e)->CreateRwObject();
    RequestModel_40d(*(short*)(e + 0x22), flags);
}
// the entities of a sector list inside the rect and within their lod distance (at most radius) of
// (x, y): their models requested
// 0x40d470
void ProcessEntitiesInSectorList_40d470(CPtrNode_40d** list, float x, float y, float minX, float minY,
                                        float maxX, float maxY, float radius, int flags) {
    for (CPtrNode_40d* n = *list; n;) {
        char* e = n->item;
        n = n->next;
        CModelInfoT_40d* mi = WantedModel_40d(e);
        if (!mi)
            continue;
        float lod = *(float*)((char*)mi + 0x18) * gLodMultiplier_40d;
        float d2max = lod * lod;
        if (radius * radius < d2max)
            d2max = radius * radius;
        float* p = *(char**)(e + 0x14) ? (float*)(*(char**)(e + 0x14) + 0x30) : (float*)(e + 4);
        if (minX < p[0] && p[0] < maxX && minY < p[1] && p[1] < maxY
            && (x - p[0]) * (x - p[0]) + (y - p[1]) * (y - p[1]) < d2max)
            RequestEntityModel_40d(e, mi, flags);
    }
}
// the same for every entity of the list
// 0x40d660
void ProcessAllEntitiesInSectorList_40d660(CPtrNode_40d** list, int flags) {
    for (CPtrNode_40d* n = *list; n;) {
        char* e = n->item;
        n = n->next;
        CModelInfoT_40d* mi = WantedModel_40d(e);
        if (mi)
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
    CModelVirt3_40d* m = 0;
    bool ok;
    if (id < 20000) {
        m = (CModelVirt3_40d*)gModelInfos_408[id];
        int anim = m->GetAnimFileIndex();
        short txd = *(short*)((char*)m + 0xa);
        CTxdDef_408* d = (gTxdPool_408->flags[txd] & 0x80) ? 0 : &gTxdPool_408->objects[txd];
        if (!d->txd || (anim != -1 && !gAnimBlockLoaded_bd4ba0[anim][0]))
            goto fail_rerequest;
        AddTxdRef(txd);
        if (anim != -1)
            AddAnimBlockRef_4de140(anim);
        SetCurrentTxd(*(short*)((char*)m + 0xa));
        if (m->GetRwModelType() == 1) {
            void* dict = 0;
            RwChunkHeader_40d h;
            RwStreamReadChunkHeaderInfo_821da0(st, &h);
            if (h.type == 0x2b) {
                dict = RtDictSchemaStreamReadDict_803a50(gUVAnimSchema_956690, st);
                RtDictSchemaSetCurrentDict_803700(gUVAnimSchema_956690, dict);
            }
            RwStreamClose_409(st, &mem);
            st = RwStreamInitialize_409(g_95c4a4_409, 0, 3, 1, &mem);
            ok = LoadAtomicFromStream_547280(st, id);
            if (dict)
                RtDictDestroy_803940(dict);
        } else {
            m->GetModelType();
            ok = LoadClumpFromStream_547360(st, id);
        }
        if (s.loadState != 4) {
            RemoveTxdRef_7660d0(*(short*)((char*)m + 0xa));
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
            RwStreamClose_409(st, &mem);
            return false;
        }
        if (!gLoadingBigModel_95c4cc)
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
        LoadNodes_456780(st, id - 0x63a7);
    else if (id < 0x649b) {
        if (!(s.flags & 0xe) && !IsAnimBlockUsed_407d70(id - 0x63e7)) {
            RemoveModel_408cd0(id);
            RwStreamClose_409(st, &mem);
            return false;
        }
        LoadAnimFile_4dea80(st, true, 0);
        Func_4dde40();
    } else if (id < 0x6676)
        LoadCarRecording_45ef00(st, id - 0x649b, size);
    else
        LoadStreamedScript_476040(st, id - 0x6676);
    RwStreamClose_409(st, &mem);
    if (id < 20000) {
        if (m->GetModelType() == 6 || m->GetModelType() == 7)
            goto done;
        char* a = m->AsAtomic();
        if (a)
            a[0xc] = -((s.flags & 0x24) != 0);
    } else if (id >= 25000 && (id < 0x63e7 || id > 0x649a) && id < 0x6676)
        goto done;
    if (!(s.flags & 6))
        s.AddToList(gLoadedList_95c848);
done:
    if (s.loadState != 4) {
        s.loadState = 1;
        gMemoryUsed_95c898 += s.cdSize * 0x800;
    }
    return true;
fail_rerequest:
    RemoveModel_408cd0(id);
    RequestModel_408b00(id, s.flags);
    RwStreamClose_409(st, &mem);
    return false;
}

unsigned CdStreamGetLastPosn_4064d0(); // 0x4064d0
extern int  gStreamingBufferSize_95c88c;  // 0x95c88c: half buffer, sectors
extern char g_9dd0a0_40d;                 // 0x9dd0a0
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
    if ((unsigned)gStreamingBufferSize_95c88c < size) {
        if (ch == 1 || gChannels_95c650[1].state)
            return;
        gLoadingBigModel_95c4cc = 1;
    }
    int n = 0;
    for (; n < 0x10; n++) {
        if (id == -1 || gStreamingInfo_408[id].loadState != 2)
            break;
        CStreamingInfo_407& s = gStreamingInfo_408[id];
        if (s.cdSize)
            size = s.cdSize;
        if (gNumPriorityRequests_95c78c && !(s.flags & 0x10))
            break;
        if (id < 20000) {
            CModelVirt_408* m = gModelInfos_408[id];
            if (havePed && m->GetModelType() == 7)
                break;
            if (haveCar && m->GetModelType() == 6)
                break;
            unsigned char ts = gStreamingInfo_408[*(short*)((char*)m + 0xa) + 20000].loadState;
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
        } else if (g_bd6f3e_409 || g_95c93c_409 != 1)
            break;
        gChannels_95c650[ch].offsets[n] = total;
        gChannels_95c650[ch].modelIds[n] = id;
        total += size;
        if (gStreamingBufferSize_95c88c < total && n > 0) {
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
        gNumRequests_95c89c--;
        s.next = -1;
        if (s.flags & 0x10) {
            s.flags &= 0xef;
            gNumPriorityRequests_95c78c--;
        }
        id = s.nextOnCd;
    }
    for (int i = n; i < 0x10; i++)
        gChannels_95c650[ch].modelIds[i] = -1;
    ReadSectors(ch, gStreamingBuffers_95c890[ch], pos, total);
    CStreamingChannel_40& c = gChannels_95c650[ch];
    c.state = 1;
    c.counter = 0;
    c.size = total;
    c.sector = pos;
    c.retries = 0;
    if (g_9dd0a0_40d)
        g_9dd0a0_40d = 0;
}

// 0x40e580
void Func_40e580() {
    RequestModel_408b00(7, 2);
    StreamCopModels_40a5e0(1);
}

void ClearScanCodes_40e();                                // 0x57c660
extern CPtrNode_40d* gSectors_40e[120 * 120][2];          // 0xc103f0
extern CPtrNode_40d* gRepeatSectors_40e[16 * 16][3];      // 0xc2c5f0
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
    if (x1 > 0x76) x1 = 0x77;
    int y1 = (int)(float)floor((float)(maxY / 50.0 + 60.0));
    if (y1 > 0x76) y1 = 0x77;
    if (gScanCode_c100c0 < 0xffff)
        gScanCode_c100c0++;
    else {
        ClearScanCodes_40e();
        gScanCode_c100c0 = 1;
    }
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++) {
            int sx = x < 0 ? 0 : x > 0x76 ? 0x77 : x;
            int sy = y < 0 ? 0 : y > 0x76 ? 0x77 : y;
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
    if (gStreamMemUsed_95c898 < gStreamMemAvail_914074 - size)
        return;
    do {
        if (!Func_40e1a0(0x20)) {
            Func_40e940(gStreamMemAvail_914074 - size);
            return;
        }
    } while (gStreamMemUsed_95c898 >= gStreamMemAvail_914074 - size);
}

struct CIdList_40f {
    int Count(); // 0x62f660
};
extern CIdList_40f gLoadedVehicles_95c80c; // 0x95c80c
extern int gDesiredVehicles_914078;        // 0x914078
bool RemoveLoadedVehicle_40d220();         // 0x40d220
int  GetTxdNumRefs_766100(int slot);       // 0x766100
void RemoveTxdAndModels_40d380(int slot);  // 0x40d380
void MakeSpaceFor_40f2e0(unsigned bytes);  // 0x40f2e0
extern int gChannelPendingIds_95c6e8[16];  // 0x95c6e8 (unused here)
// finishes a channel's read: converts each file of the buffer (vehicles beyond the wanted number are
// dropped again), or the second half of a large file; on a read error the channel goes to state 3
// 0x40f330
bool ProcessLoadingChannel_40f330(int ch) {
    CStreamingChannel_40& c = gChannels_95c650[ch];
    unsigned st = CdStreamGetStatus_406460(ch);
    if (st == 0) {
        int state = c.state;
        c.state = 0;
        if (state == 2) {
            FinishLoadingLargeFile_409050(gStreamingBuffers_95c890[ch] + c.offsets[0] * 0x800, c.modelIds[0]);
            c.modelIds[0] = -1;
        } else {
            for (int i = 0; i < 0x10; i++) {
                int id = c.modelIds[i];
                if (id == -1)
                    continue;
                int size = gStreamingInfo_408[id].cdSize;
                if (id < 20000 && gModelInfos_408[id]->GetModelType() == 6 &&
                    gLoadedVehicles_95c80c.Count() >= gDesiredVehicles_914078 && !RemoveLoadedVehicle_40d220() &&
                    !(gStreamingInfo_408[id].flags & 6)) {
                    short txd = *(short*)((char*)gModelInfos_408[id] + 0xa);
                    RemoveModel_408cd0(id);
                    if (!(gStreamingInfo_408[id].flags & 6)) {
                        if (!GetTxdNumRefs_766100(txd))
                            RemoveTxdAndModels_40d380(txd);
                    } else
                        RequestModel_408b00(id, gStreamingInfo_408[id].flags);
                    continue;
                }
                if (id < 0x62a7 || id > 0x63a6)
                    MakeSpaceFor_40f2e0(size << 0xb);
                ConvertBufferToObject_40d890(gStreamingBuffers_95c890[ch] + c.offsets[i] * 0x800, id);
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
        if (gLoadingBigModel_95c4cc && c.state != 2) {
            gLoadingBigModel_95c4cc = 0;
            for (int i = 0; i < 16; i++)
                gChannels_95c650[1].modelIds[i] = -1;
        }
        return true;
    }
    if (st != 0xff && st != 0xfa) {
        bool first = gChannelError_95c780 == -1;
        c.state = 3;
        c.status = st;
        if (first) {
            gChannelError_95c780 = ch;
            RetryLoadFile_4078c0(ch);
            return true;
        }
    }
    return false;
}

unsigned CdStreamSync_4064e0(int ch); // 0x4064e0
// waits for and processes whatever both channels have in flight
// 0x40f660
void FlushChannels_40f660() {
    if (gChannels_95c650[1].state == 2)
        ProcessLoadingChannel_40f330(1);
    if (gChannels_95c650[0].state == 1) {
        CdStreamSync_4064e0(0);
        gChannels_95c650[0].counter = 100;
        ProcessLoadingChannel_40f330(0);
    }
    if (gChannels_95c650[0].state == 2)
        ProcessLoadingChannel_40f330(0);
    if (gChannels_95c650[1].state == 1) {
        CdStreamSync_4064e0(1);
        gChannels_95c650[1].counter = 100;
        ProcessLoadingChannel_40f330(1);
    }
    if (gChannels_95c650[1].state == 2)
        ProcessLoadingChannel_40f330(1);
}

extern char gLoadingAll_9dd100; // 0x9dd100
// loads everything requested (or only the priority requests), alternating the two channels
// 0x40fc00
void LoadAllRequestedModels_40fc00(bool onlyPriority) {
    if (gLoadingAll_9dd100)
        return;
    gLoadingAll_9dd100 = 1;
    FlushChannels_40f660();
    int ch = 0;
    int left = gNumRequests_95c89c * 2 > 9 ? gNumRequests_95c89c * 2 : 10;
    for (;;) {
        CStreamingInfo_407* first = NextInList_407(gRequestedListHead_407);
        if ((first == gRequestedListTail_407 && !gChannels_95c650[0].state && !gChannels_95c650[1].state) ||
            left < 1)
            break;
        if (gLoadingBigModel_95c4cc)
            ch = 0;
        if (gChannels_95c650[ch].state) {
            CdStreamSync_4064e0(ch);
            gChannels_95c650[ch].counter = 100;
        }
        if (gChannels_95c650[ch].state == 1) {
            ProcessLoadingChannel_40f330(ch);
            if (gChannels_95c650[ch].state == 2)
                ProcessLoadingChannel_40f330(ch);
        }
        if (onlyPriority && !gNumPriorityRequests_95c78c)
            break;
        if (!gLoadingBigModel_95c4cc) {
            if (!gChannels_95c650[1 - ch].state)
                RequestModelStream_40dd60(1 - ch);
            if (!gChannels_95c650[ch].state && !gLoadingBigModel_95c4cc)
                RequestModelStream_40dd60(ch);
        }
        if (!gChannels_95c650[0].state && !gChannels_95c650[1].state)
            break;
        ch = 1 - ch;
        left--;
    }
    FlushChannels_40f660();
    gLoadingAll_9dd100 = 0;
}

struct CStreamingInfo_40f {
    short prev;        // +0
    short next;        // +2 (index in the info array)
    short pad;
    unsigned char flags; // +6
    char rest[0xd];
};
extern CStreamingInfo_40f* gReqListStart_95c83c;  // 0x95c83c (requested list head node)
extern CStreamingInfo_40f* gReqListEnd_95c840;    // 0x95c840
extern CStreamingInfo_40f* gInfoBase_9dd090;      // 0x9dd090 (array the next indices refer to)
extern CStreamingInfo_40f gStreamingInfo_95c8a0[]; // 0x95c8a0 (model infos, 0x14 each)
extern char gLoadingScene_9dd099;                 // 0x9dd099
extern char gStreamingFlag_c07783;                // 0xc07783
extern int  gPlayer0Ped_c100d0;                   // 0xc100d0
extern int  gCurrArea_40f;                        // 0xbffbe4
extern char gPopulationEnabled_91407c;            // 0x91407c
extern int  gPopCycleZone_c98fd8;                 // 0xc98fd8
int   GetLevelFromPosition_40f(float* pos);       // 0x585c80
float* FindPlayerCoors_40f(float* out, int player); // 0x560ce0
void  RemoveModel_40f(int id);                    // 0x408cd0
void  DeleteAllRwObjects_40f();                   // 0x409450
void  RemoveBuildingsNotInArea_40f(float* pos);   // 0x4097e0
void  IplLoadScene_40f(float x, float y, float z, int a); // 0x405270
void  LoadAllRequestedModels_40f(bool priority);  // 0x40fc00
void  AddModelsToRequestList_40f(float* pos, int flags); // 0x40e5a0
void  RadarStreamAround_40f(float* pos);          // 0x5a2b80
struct CPathFind_40f {
    void LoadSceneForPathNodes(float x, float y, float z); // 0x451780
};
extern CPathFind_40f gPaths_40f;                  // 0x9e6a90
int   GetZoneInfo_40f(float* pos, int a);         // 0x585e90 (zone of pos)
int   ChooseCarModel_40f();                       // 0x62ddf0
int   GetCarModelIndex_40f(int m);                // 0x422ae0
void  RequestModel_40f(int id, int flags);        // 0x408b00
void  StreamZoneModels_40f(int level);            // 0x40a5e0
void  StreamBigBuildings_40f(float* pos);         // 0x408890
void  CreatePopulationAround_40f();               // 0x633fc0
// load everything around pos now: drop requests not needed, buildings / IPLs, models, paths, cars of
// a new zone, then the population
// 0x40fd60
void LoadScene_40fd60(float* pos) {
    int level = GetLevelFromPosition_40f(pos);
    float player[3] = {0, 0, 0};
    gLoadingScene_9dd099 = 1;
    if (gPlayer0Ped_c100d0) {
        float t[3];
        float* p = FindPlayerCoors_40f(t, -1);
        player[0] = p[0];
        player[1] = p[1];
        player[2] = p[2];
    }
    CStreamingInfo_40f* i = gReqListStart_95c83c->next == -1 ? 0 : &gInfoBase_9dd090[gReqListStart_95c83c->next];
    while (i != gReqListEnd_95c840) {
        int id = (int)(i - gStreamingInfo_95c8a0);
        CStreamingInfo_40f* n = i->next == -1 ? 0 : &gInfoBase_9dd090[i->next];
        if (!(i->flags & 0x3e))
            RemoveModel_40f(id);
        i = n;
    }
    gStreamingFlag_c07783 = 0;
    DeleteAllRwObjects_40f();
    RemoveBuildingsNotInArea_40f(pos);
    IplLoadScene_40f(pos[0], pos[1], pos[2], 1);
    LoadAllRequestedModels_40f(false);
    AddModelsToRequestList_40f(pos, 0x20);
    RadarStreamAround_40f(pos);
    gPaths_40f.LoadSceneForPathNodes(pos[0], pos[1], pos[2]);
    if (gCurrArea_40f == 0) {
        if (gPopulationEnabled_91407c && GetZoneInfo_40f(pos, 0) != GetZoneInfo_40f(player, 0)) {
            for (int k = 5; k; k--)
                if (gPopCycleZone_c98fd8) {
                    GetZoneInfo_40f(pos, 0);
                    int m = GetCarModelIndex_40f(ChooseCarModel_40f());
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
    if (gPlayer0Ped_c100d0)
        CreatePopulationAround_40f();
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_91406c; // 0x91406c
// 0x898fc0 target: ??__Eg_95bbc4@@YAXXZ
float g_95bbc4 = g_91406c * 10.0; // 0x95bbc4
extern float g_91410c; // 0x91410c
// 0x898fe0 target: ??__Eg_9dd0b4@@YAXXZ
float g_9dd0b4 = g_91410c * 10.0; // 0x9dd0b4
