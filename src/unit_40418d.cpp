// Unit row 0x40418d-0x422040 (no RTTI; boundaries not determined): file-handle table wrappers.
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Pool.h"

// HANDLE table indexed by (file id >> 24) (0x406980); entries are closed with CloseHandle.
extern HANDLE g_fileHandles[];   // 0x95bc08
extern char   g_fileNames[][64]; // 0x95bc90, cleared per slot on close (name inferred: 64-byte strings)

// Streaming state set up by 0x406c40 (names from usage).
extern DWORD  g_fileFlags;       // 0x95bbd8: CreateFile flags, FILE_FLAG_OVERLAPPED (| NO_BUFFERING)
extern int    gField_95bbdc;     // 0x95bbdc
extern int    gField_95bbe0;     // 0x95bbe0: overlapped reads work
// Per-channel read state, 0x30 bytes, LocalAlloc'ed array at 0x95bbf4 (names from usage).
struct CStreamChannel {
    unsigned   sector;    // +0x0
    int        count;     // +0x4, sectors; nonzero while a request is queued
    void*      buf;       // +0x8
    char       field_c;   // +0xc
    char       waiting;   // +0xd, someone waits on hSync for this request
    char       busy;      // +0xe, the reader thread is on it
    char       pad_f;
    int        status;    // +0x10, 0 ok, 0xfe read error
    HANDLE     hSync;     // +0x14, semaphore released when a waited-for request completes
    HANDLE     hFile;     // +0x18
    OVERLAPPED ov;        // +0x1c
};
extern CStreamChannel* gp_95bbf4; // 0x95bbf4
extern int*   gp_95bbe4;         // 0x95bbe4: ring of queued channel numbers
extern int    gField_95bbe8;     // 0x95bbe8: ring read index
extern int    gField_95bbec;     // 0x95bbec: ring write index
extern int    gField_95bbf0;     // 0x95bbf0: ring size
extern HANDLE gField_95bbfc;     // 0x95bbfc: semaphore signalled per queued request
extern DWORD  gField_95bbf8;     // 0x95bbf8: reader thread id
extern HANDLE gField_95bc00;     // 0x95bc00: reader thread
extern unsigned gField_95c490;   // 0x95c490: end of the last request (pos + count)
extern int    gField_95bc04;     // 0x95bc04: channel count
extern int    gField_95bc88;     // 0x95bc88

void* MallocAligned(int size, int align, int unused); // 0x778710
void  FreeAligned(void* p);                          // 0x778740

// IPL file slots (0x34 bytes, from 0x405b90): bounds, name +0x10, building / dummy id ranges, flags.
#pragma pack(push, 1)
struct CIplDef_405 {
    float left, bottom, right, top; // +0x0
    char  name[0x12];               // +0x10
    short minBuilding, maxBuilding; // +0x22
    short minDummy, maxDummy;       // +0x26
    short field_2a;                 // +0x2a: -1
    char  field_2c;                 // +0x2c
    short field_2d;                 // +0x2d
    char  field_2f;                 // +0x2f: 1
    char  field_30;                 // +0x30
    char  field_31;                 // +0x31
    short pad_32;
};
#pragma pack(pop)
struct CIplPool_405a00 : ObjectPool<CIplDef_405> {
    CIplPool_405a00(int n, const char* name); // 0x405a00
    bool ownsArrays; // +0x10
};
extern CIplPool_405a00* gIplPool_95bbbc_404; // 0x95bbbc
// IPL slot by name (-1 if none)
// 0x404ba0
int FindIplSlot_404ba0(const char* name) {
    CIplPool_405a00* p = gIplPool_95bbbc_404;
    for (int i = 0; i < p->size; i++)
        if (!p->flags[i].free && &p->objects[i] && !_stricmp(name, p->objects[i].name))
            return i;
    return -1;
}

// 0x405a00
CIplPool_405a00::CIplPool_405a00(int n, const char*) {
    objects = (CIplDef_405*)operator new[](n * 0x34);
    flags = (PoolFlags*)operator new[](n);
    ownsArrays = true;
    size = n;
    firstFree = -1;
    for (int i = 0; i < n; i++) {
        flags[i].free = 1;
        flags[i].id = 0;
    }
}

template struct ObjectPool<CIplDef_405>;
// 0x405aa0 target: ?New@?$ObjectPool@UCIplDef_405@@@@QAEPAUCIplDef_405@@XZ

extern CIplPool_405a00* gIplPool_95bbbc; // 0x95bbbc
// new IPL slot named name; returns its index
// 0x405b90
int AddIplSlot_405b90(const char* name) {
    CIplDef_405* d = gIplPool_95bbbc->New();
    d->left = 1000000.0f;
    d->top = 1000000.0f;
    d->field_2a = -1;
    d->right = -1000000.0f;
    d->bottom = -1000000.0f;
    d->field_2d = 0;
    d->minBuilding = 0x7fff;
    d->maxBuilding = -0x8000;
    d->minDummy = 0x7fff;
    d->maxDummy = -0x8000;
    d->field_2c = 0;
    d->field_31 = 0;
    strcpy(d->name, name);
    d->field_30 = 0;
    d->field_2f = 1;
    return (int)(d - gIplPool_95bbbc->objects);
}

struct CRect_405 { float left, bottom, right, top; };
struct CQuadTreeNode_405 {
    CQuadTreeNode_405(const CRect_405& r, int depth); // 0x568320
};
void* QuadTreeNodeAlloc_568860(size_t size); // 0x568860
extern char g_95bb14_405;                      // 0x95bb14
extern CQuadTreeNode_405* gIplQuadTree_95bbb8; // 0x95bbb8
extern int g_95bb10_405; // 0x95bb10
extern int g_95bb0c_405; // 0x95bb0c
// IPL store: the slot pool, the "generic" slot, and a 3-level quad tree over the map
// 0x405f90
void Func_405f90() {
    CRect_405 r;
    r.left = -3000.0f;
    r.top = -3000.0f;
    g_95bb14_405 = 0;
    r.right = 3000.0f;
    r.bottom = 3000.0f;
    if (!gIplPool_95bbbc)
        gIplPool_95bbbc = new CIplPool_405a00(0x100, "IPL Files");
    AddIplSlot_405b90("generic");
    CQuadTreeNode_405* n = (CQuadTreeNode_405*)QuadTreeNodeAlloc_568860(0x28);
    if (n)
        n->CQuadTreeNode_405::CQuadTreeNode_405(r, 3);
    g_95bb10_405 = 0;
    g_95bb0c_405 = 0;
    gIplQuadTree_95bbb8 = n;
}

// GetFileSize of the handle in slot 0.
// 0x4063e0
DWORD GetFileSizeSlot0() { return GetFileSize(g_fileHandles[0], NULL); }

// waits for the channel's read; returns its status (0 ok, 0xfe error)
// 0x4064e0
unsigned CdStreamSync_4064e0(int ch) {
    CStreamChannel* c = &gp_95bbf4[ch];
    if (gField_95bbdc) {
        if (c->count) {
            c->waiting = 1;
            WaitForSingleObject(c->hSync, INFINITE);
        }
        c->busy = 0;
        return c->status;
    }
    if (gField_95bbe0 && c->hFile) {
        DWORD n;
        return GetOverlappedResult(c->hFile, &gp_95bbf4[ch].ov, &n, TRUE) == 1 ? 0 : 0xfe;
    }
    return 0;
}

// Reader thread ("CdStream" semaphore, see 0x4069d0): takes queued channels off the ring and reads
// them (overlapped + wait, or blocking), then releases the channel's sync semaphore if waited for.
// 0x4065f0
DWORD WINAPI CdStreamThread(LPVOID) {
    for (;;) {
        WaitForSingleObject(gField_95bbfc, INFINITE);
        int ch = gField_95bbe8 == gField_95bbec ? -1 : gp_95bbe4[gField_95bbe8];
        CStreamChannel* c = &gp_95bbf4[ch];
        c->busy = 1;
        if (c->status == 0) {
            if (gField_95bbe0) {
                gp_95bbf4[ch].ov.Offset = c->sector << 11;
                if (ReadFile(c->hFile, c->buf, c->count << 11, NULL, &gp_95bbf4[ch].ov) == 1)
                    c->status = 0;
                else if (GetLastError() == ERROR_IO_PENDING) {
                    DWORD n;
                    c->status = GetOverlappedResult(c->hFile, &gp_95bbf4[ch].ov, &n, TRUE) == 1 ? 0 : 0xfe;
                } else
                    c->status = 0xfe;
            } else {
                SetFilePointer(c->hFile, c->sector << 11, NULL, FILE_BEGIN);
                DWORD n;
                c->status = ReadFile(c->hFile, c->buf, c->count << 11, &n, NULL) ? 0 : 0xfe;
            }
        }
        if (gField_95bbe8 != gField_95bbec)
            gField_95bbe8 = (gField_95bbe8 + 1) % gField_95bbf0;
        c->count = 0;
        if (c->waiting)
            ReleaseSemaphore(c->hSync, 1, NULL);
        c->busy = 0;
    }
}

// Waits for every channel's request to finish (sync semaphore or GetOverlappedResult), then closes
// the first 0x95bc88 file slots.
// 0x406730
void SyncAllChannels() {
    for (int i = 0; i < gField_95bc04; i++) {
        CStreamChannel* c = &gp_95bbf4[i];
        if (gField_95bbdc) {
            if (c->count) {
                c->waiting = 1;
                WaitForSingleObject(c->hSync, INFINITE);
            }
            c->busy = 0;
        } else if (gField_95bbe0 && c->hFile) {
            DWORD n;
            GetOverlappedResult(c->hFile, &gp_95bbf4[i].ov, &n, TRUE);
        }
    }
    for (int i = 0; i < gField_95bc88; i++) {
        SetLastError(0);
        if (g_fileHandles[i])
            CloseHandle(g_fileHandles[i]);
        g_fileHandles[i] = NULL;
        g_fileNames[i][0] = 0;
    }
    gField_95bc88 = 0;
}

// streaming image (IMG) list: 8 slots of 0x30 (name, flag +0x28, file handle +0x2c)
struct CImgSlot_408 { char name[0x28]; char used; char pad[3]; int handle; };
extern CImgSlot_408 gImgs_95c4d0[8]; // 0x95c4d0
// Opens name (read, shared, OPEN_EXISTING, g_fileFlags | FILE_FLAG_RANDOM_ACCESS | READONLY) in
// the first free slot, keeps a copy of the name; returns slot << 24 (the id CloseFileById takes),
// 0 on failure. Second argument unused. No check for a full table (sic).
// 0x4068d0
int OpenFileSlot(const char* name, int unused) {
    int i;
    for (i = 0; i < 32; i++)
        if (!g_fileHandles[i])
            break;
    SetLastError(0);
    g_fileHandles[i] = CreateFileA(name, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                                   g_fileFlags | FILE_FLAG_RANDOM_ACCESS | FILE_ATTRIBUTE_READONLY, NULL);
    if (g_fileHandles[i] == INVALID_HANDLE_VALUE)
        return 0;
    strcpy(g_fileNames[i], name);
    return i << 24;
}

// CloseHandle on the slot named by the top byte of id; false if the slot is empty.
// 0x406980
bool CloseFileById(int id) {
    int i = id >> 24;
    if (!g_fileHandles[i]) return false;
    SetLastError(0);
    CloseHandle(g_fileHandles[i]);
    g_fileHandles[i] = NULL;
    g_fileNames[i][0] = 0;
    return true;
}

// Per-channel sync semaphores, the request ring, the "CdStream" semaphore and the reader thread
// (created suspended, given this thread's priority, resumed).
// 0x4069d0
void StartReaderThread() {
    SetLastError(0);
    for (int i = 0; i < gField_95bc04; i++) {
        gp_95bbf4[i].hSync = CreateSemaphoreA(NULL, 0, 2, NULL);
        if (!gp_95bbf4[i].hSync) {
            printf("%s: failed to create sync semaphore\n", "cdvd_stream");
            return;
        }
    }
    gp_95bbe4 = (int*)LocalAlloc(LMEM_ZEROINIT, (gField_95bc04 + 1) * 4);
    gField_95bbe8 = 0;
    gField_95bbec = 0;
    gField_95bbf0 = gField_95bc04 + 1;
    gField_95bbfc = CreateSemaphoreA(NULL, 0, 5, "CdStream");
    if (!gField_95bbfc) {
        printf("%s: failed to create stream semaphore\n", "cdvd_stream");
        return;
    }
    gField_95bc00 = CreateThread(NULL, 0x10000, CdStreamThread, NULL, CREATE_SUSPENDED, &gField_95bbf8);
    if (!gField_95bc00) {
        printf("%s: failed to create streaming thread\n", "cdvd_stream");
        return;
    }
    SetThreadPriority(gField_95bc00, GetThreadPriority(GetCurrentThread()));
    ResumeThread(gField_95bc00);
}

// Reads count 2048-byte sectors at pos (file id in the top byte, sector below) into buf on a
// channel: queued for a reader thread (0x95bbdc set), overlapped, or a plain blocking read.
// 0x406af0
int ReadSectors(int ch, void* buf, unsigned pos, int count) {
    CStreamChannel* c = &gp_95bbf4[ch];
    HANDLE h = g_fileHandles[pos >> 24];
    gField_95c490 = pos + count;
    unsigned sector = pos & 0xffffff;
    c->hFile = h;
    SetLastError(0);
    if (gField_95bbdc) {
        if (c->count || c->busy)
            return 0;
        c->status = 0;
        c->sector = sector;
        c->count = count;
        c->buf = buf;
        c->waiting = 0;
        gp_95bbe4[gField_95bbec] = ch;
        gField_95bbec = (gField_95bbec + 1) % gField_95bbf0;
        if (!ReleaseSemaphore(gField_95bbfc, 1, NULL))
            printf("Signal Sema Error\n");
        return 1;
    }
    if (gField_95bbe0) {
        gp_95bbf4[ch].ov.Offset = sector << 11;
        if (ReadFile(h, buf, count << 11, NULL, &gp_95bbf4[ch].ov))
            return 1;
        if (GetLastError() == ERROR_IO_PENDING)
            return 1;
        return 0;
    }
    SetFilePointer(h, sector << 11, NULL, FILE_BEGIN);
    DWORD read;
    return ReadFile(h, buf, count << 11, &read, NULL);
}

// Clears the file table, picks CreateFile flags from the sector size (unbuffered if <= 2048) and
// probes an overlapped read on "MODELS\\GTA3.IMG"; drops FILE_FLAG_OVERLAPPED if that fails.
// 0x406c40
void Func_406c40(int channels) {
    DWORD sectorsPerCluster, bytesPerSector, freeClusters, totalClusters;
    int i;
    for (i = 0; i < 32; i++)
        g_fileHandles[i] = NULL;
    for (i = 0; i < 32; i++)
        g_fileNames[i][0] = 0;
    GetDiskFreeSpaceA(NULL, &sectorsPerCluster, &bytesPerSector, &freeClusters, &totalClusters);
    DWORD flags = 0;
    if (bytesPerSector <= 0x800)
        flags = FILE_FLAG_NO_BUFFERING;
    gField_95bbe0 = 1;
    g_fileFlags = flags | FILE_FLAG_OVERLAPPED;
    gField_95bbdc = 0;
    void* buf = MallocAligned(0x800, bytesPerSector, 0);
    SetLastError(0);
    gField_95bc88 = 0;
    gField_95bc04 = channels;
    gp_95bbf4 = (CStreamChannel*)LocalAlloc(LMEM_ZEROINIT, channels * 48);
    OpenFileSlot("MODELS\\GTA3.IMG", 0);
    int r = ReadSectors(0, buf, 0, 1);
    SyncAllChannels();
    gField_95bbdc = 1;
    if (r != 1) {
        g_fileFlags &= ~FILE_FLAG_OVERLAPPED;
        gField_95bbe0 = 0;
    }
    StartReaderThread();
    FreeAligned(buf);
}

// ---- Collision model helpers (layout from the code below; names from behaviour).
struct CVector_40ffa0 { float x, y, z; };
struct CBox_40ffa0 {
    void Set(const CVector_40ffa0& mn, const CVector_40ffa0& mx);
    CVector_40ffa0 min, max; // +0x0, +0xc
};
int OpenFileSlot(const char* name, int unused); // 0x4068d0
// Streaming info (0x14 bytes per model id, 26316 at 0x95c8a0): list links next +0 / prev +2, next on cd +4,
// flags +6, img +7, cd offset +8, cd size +0xc, load state +0x10.
struct CStreamingInfo_407 {
    void Init();
    void AddToList(CStreamingInfo_407* head);  // 0x407660
    bool GetCdPosnAndSize(int* pos, int* size); // 0x407780
    void SetCdPosnAndSize(int pos, int size);   // 0x4077c0
    short next, prev, nextOnCd;
    unsigned char flags, img;
    int cdOffset, cdSize;
    unsigned char loadState;
    char pad[3];
};
extern int gImgHandles_95c4fc_407[]; // 0x95c4fc: 0x30-byte image slots, handle at +0x2c
void RequestModel_408b00(int id, int flags); // 0x408b00
// 0x4072a0
void RequestTxd_4072a0(int slot, int flags) { RequestModel_408b00(slot + 20000, flags); }

// 0x4072c0
void RequestAnim_4072c0(int block, int flags) { RequestModel_408b00(block + 0x63e7, flags); }

// 0x407630
void CStreamingInfo_407::Init() {
    prev = -1;
    next = -1;
    loadState = 0;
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
    virtual int GetAnimFileIndex(); }; // slots 4 (+0x10) and 14 (+0x38)
extern CModelVirt_408* gModelInfos_408[20000];     // 0xb12818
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

// 0x40ffa0
void CBox_40ffa0::Set(const CVector_40ffa0& mn, const CVector_40ffa0& mx) { min = mn; max = mx; }

struct CBox_4100c0 {
    void Set(const CVector_40ffa0& a, const CVector_40ffa0& b);
    CVector_40ffa0 a;  // +0x0
    float pad_c;
    CVector_40ffa0 b;  // +0x10
};
// 0x4100c0
void CBox_4100c0::Set(const CVector_40ffa0& a_, const CVector_40ffa0& b_) { a = a_; b = b_; }

typedef void* (*PluginCB)(void* obj, int offset, int size);
int Func_7805c0(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x7805c0 (RenderWare)
int Func_780660(unsigned id, void* read, void* write, void* getSize);               // 0x780660 (RenderWare)
void* Func_419b40(void*, int, int); // 0x419b40
void* Func_419b60(void*, int, int); // 0x419b60
void* Func_419b50(void*, int, int); // 0x419b50
void Func_419b70(); // 0x419b70
void Func_419ce0(); // 0x419ce0
void Func_419cf0(); // 0x419cf0
extern int gPlugin_9e0544; // 0x9e0544

void Func_41c180();        // 0x41c180
extern int g_9dd14c_414;   // 0x9dd14c
// Doubly linked list of 12-byte nodes (item, prev, next): used head/tail, free head/tail, array.
struct CLinkNode_414800 { void* item; CLinkNode_414800* prev; CLinkNode_414800* next; };
struct CLinkList_414800 {
    void Init(int n); // 0x414800
    CLinkNode_414800 usedHead, usedTail, freeHead, freeTail;
    CLinkNode_414800* nodes; // +0x30
};
// n nodes, all on the free list
// 0x414800
void CLinkList_414800::Init(int n) {
    nodes = new CLinkNode_414800[n];
    freeHead.next = &freeTail;
    usedHead.next = &usedTail;
    usedTail.prev = &usedHead;
    freeTail.prev = &freeHead;
    for (int i = n - 1; i >= 0; i--) {
        CLinkNode_414800* p = &nodes[i];
        p->next = freeHead.next;
        freeHead.next->prev = p;
        p->prev = &freeHead;
        freeHead.next = p;
    }
}

extern CLinkList_414800 gList_9dd494; // 0x9dd494
// 0x414940
void Func_414940() {
    gList_9dd494.Init(0x32);
    g_9dd14c_414 = 0;
    Func_41c180();
}

// Rockstar RenderWare plugin 0x253f2fa (no data) with stream callbacks.
// 0x419d00
bool Func_419d00() {
    gPlugin_9e0544 = Func_7805c0(0, 0x253f2fa, Func_419b40, Func_419b60, Func_419b50);
    Func_780660(0x253f2fa, Func_419b70, Func_419ce0, Func_419cf0);
    return true;
}

void* MemAlloc(size_t size, int hint); // 0x778660

// Allocates a collision model's data block: 0x30-byte header, then spheres (0x14), boxes (0x20, or
// 0x24 with disks), lines (0x1c), vertices (6 bytes, padded to 4) and triangles (8).
struct CColData_41a600 {
    short numSpheres;     // +0x0
    short numLines;       // +0x2
    short numTriangles;   // +0x4
    unsigned char numBoxes; // +0x6
    unsigned char flags;  // +0x7: bit 0 disks
    void* spheres;        // +0x8
    void* lines;          // +0xc
    void* boxes;          // +0x10
    void* vertices;       // +0x14
    void* triangles;      // +0x18
    void* field_1c;       // +0x1c
};
struct CColModel_41a600 {
    void AllocateData(int spheres, int lines, int boxes, int verts, int tris, bool disks);
    char pad_0[0x29];
    unsigned char flags;      // +0x29
    char pad_2a[2];
    CColData_41a600* data;    // +0x2c
};
// Collision model (0x30): bounding box +0 (min, max), sphere +0x18 (centre, radius), +0x28 col slot,
// flags +0x29 (2: data in one block, 4: owns its data), data +0x2c.
struct CColData_41a {
    void RemoveVolumes(); // 0x419dc0
};
void ColDataFreeBlock_414ab0(void* data);        // 0x414ab0
void MemFree(void* p);                           // 0x778680
struct CColModel_41a {
    CColModel_41a();
    ~CColModel_41a();
    float boxMin[3], boxMax[3];
    float sphere[4];
    char  slot;            // +0x28
    unsigned char flags;   // +0x29
    short pad_2a;
    CColData_41a* data;    // +0x2c
};
// 0x41a480
CColModel_41a::~CColModel_41a() {
    if (!(flags & 4) || !data)
        return;
    if (flags & 2) {
        ColDataFreeBlock_414ab0(data);
        MemFree(data);
        return;
    }
    data->RemoveVolumes();
    operator delete(data);
}

// 0x41a600
void CColModel_41a600::AllocateData(int spheres, int lines, int boxes, int verts, int tris, bool disks) {
    flags |= 2;
    int o = spheres * 20 + 0x30;
    int ob = o + (disks ? boxes * 36 : boxes * 32);
    data = (CColData_41a600*)MemAlloc(((ob + lines * 28 + verts * 6 + 3) & ~3) + tris * 8, 0);
    char* base = (char*)data;
    data->numSpheres = (short)spheres;
    data->numBoxes = (unsigned char)boxes;
    data->numLines = (short)lines;
    data->numTriangles = (short)tris;
    data->spheres = base + 0x30;
    if (boxes) {
        data->boxes = base + o;
        o += disks ? boxes * 36 : boxes * 32;
    } else
        data->boxes = 0;
    if (lines) {
        data->lines = base + o;
        o += lines * 28;
    } else
        data->lines = 0;
    if (verts) {
        data->vertices = base + o;
        o = (verts * 6 + o + 3) & ~3;
    } else
        data->vertices = 0;
    data->triangles = tris ? base + o : 0;
    data->field_1c = 0;
    data->flags = (data->flags & ~1) | (disks & 1);
}

struct CColSphere_41aa60 {
    void Set(float r, const CVector_40ffa0& c);
    void Set(float r, const CVector_40ffa0& c, unsigned char material, unsigned char flag, unsigned char light);
    CVector_40ffa0 center;   // +0x0
    float radius;            // +0xc
    unsigned char material;  // +0x10
    unsigned char flag;      // +0x11
    unsigned char light;     // +0x12
};
// 0x41a8c0
CColModel_41a::CColModel_41a() {
    boxMin[0] = 1.0f;
    boxMin[1] = 1.0f;
    boxMin[2] = 1.0f;
    boxMax[0] = -1.0f;
    boxMax[1] = -1.0f;
    slot = 0;
    data = 0;
    boxMax[2] = -1.0f;
    flags = (flags & 0xfc) | 4;
}

struct CPoolRaw_41a {
    void* New();
    void* objects;
    unsigned char* flags;
    int size;
    int firstFree;
};
extern CPoolRaw_41a* gColModelPool_c018bc; // 0xc018bc
// col model pool New (see include/Pool.h)
// 0x41a920
void* CPoolRaw_41a::New() {
    bool wrapped = false;
    do {
        if (++firstFree == size) {
            firstFree = 0;
            if (wrapped)
                return 0;
            wrapped = true;
        }
    } while (!(flags[firstFree] & 0x80));
    flags[firstFree] &= 0x7f;
    flags[firstFree] ^= (flags[firstFree] + 1 ^ flags[firstFree]) & 0x7f;
    return (char*)objects + firstFree * 0x30;
}

extern CPoolRaw_41a* gColModelPool_41a; // 0xc018bc
// CColModel operator new: from the col model pool
// 0x41a9b0
void* ColModelNew_41a9b0(size_t) { return gColModelPool_41a->New(); }

// CColModel operator delete: back to the col model pool
// 0x41a9c0
void ColModelDelete_41a9c0(void* p) {
    CPoolRaw_41a* pool = gColModelPool_c018bc;
    int i = ((char*)p - (char*)pool->objects) / 0x30;
    pool->flags[i] |= 0x80;
    if (i < pool->firstFree)
        pool->firstFree = i;
}

// 0x41aa60 target: ?Set@CColSphere_41aa60@@QAEXMABUCVector_40ffa0@@@Z
void CColSphere_41aa60::Set(float r, const CVector_40ffa0& c) {
    radius = r;
    center = c;
}

// 0x41aa80 target: ?Set@CColSphere_41aa60@@QAEXMABUCVector_40ffa0@@EEE@Z
void CColSphere_41aa60::Set(float r, const CVector_40ffa0& c, unsigned char m, unsigned char f, unsigned char l) {
    radius = r;
    center = c;
    material = m;
    flag = f;
    light = l;
}

// Collision file slots (0x2c bytes): bounds, model range, flags (from 0x41bed0).
struct CColDef_41b {
    float left, bottom, right, top; // +0x0
    char  pad_10[0x12];
    short minId, maxId;             // +0x22: 0x7fff / -0x8000 until models are added
    short field_26;                 // +0x26
    short field_28;                 // +0x28
    char  procedural;               // +0x2a: procobj / proc_int*
    char  interior;                 // +0x2b: interior files (int_*, gen_int*, savehous, ...)
};
struct CColPool_41bd30 : ObjectPool<CColDef_41b> {
    CColPool_41bd30(int n, const char* name); // 0x41bd30
    bool ownsArrays; // +0x10
};
// col slot by name: always -1 in this build (every .col in an image gets a new slot)
// 0x41b0e0
int FindColSlot_41b0e0(const char*) { return -1; }

extern CColPool_41bd30* gColPool_9e055c; // 0x9e055c
void RequestModel_408b00(int id, int flags);  // 0x408b00
void LoadAllRequestedModels_40fc00(bool onlyPriority); // 0x40fc00
void RemoveModel_408cd0(int id);              // 0x408cd0
// loads every collision file once (request, load, remove), so the col models get their bounds
// 0x41bc10
void LoadAllCollision_41bc10() {
    for (int i = 1; i < 0xff; i++) {
        CColPool_41bd30* p = gColPool_9e055c;
        if (!p->flags[i].free && &p->objects[i]) {
            RequestModel_408b00(i + 25000, 0);
            LoadAllRequestedModels_40fc00(false);
            RemoveModel_408cd0(i + 25000);
        }
    }
}

// 0x41bd30
CColPool_41bd30::CColPool_41bd30(int n, const char*) {
    objects = (CColDef_41b*)operator new[](n * 0x2c);
    flags = (PoolFlags*)operator new[](n);
    ownsArrays = true;
    size = n;
    firstFree = -1;
    for (int i = 0; i < n; i++) {
        flags[i].free = 1;
        flags[i].id = 0;
    }
}

template struct ObjectPool<CColDef_41b>;
// 0x41bdd0 target: ?New@?$ObjectPool@UCColDef_41b@@@@QAEPAUCColDef_41b@@XZ

extern CColPool_41bd30* gColPool_9e055c; // 0x9e055c
// new collision slot named name (empty bounds; flags from the name); returns its index
// 0x41bed0
int AddColSlot_41bed0(const char* name) {
    CColDef_41b* d = gColPool_9e055c->New();
    d->left = 1000000.0f;
    d->top = 1000000.0f;
    d->right = -1000000.0f;
    *(int*)&d->field_28 = 0;
    d->bottom = -1000000.0f;
    d->minId = 0x7fff;
    d->maxId = -0x8000;
    d->field_26 = 0;
    if (!_stricmp(name, "procobj") || !_stricmp(name, "proc_int") || !_stricmp(name, "proc_int2"))
        d->procedural = 1;
    if (!_strnicmp(name, "int_la", 6) || !_strnicmp(name, "int_sf", 6) || !_strnicmp(name, "int_veg", 7) ||
        !_strnicmp(name, "int_cont", 8) || !_strnicmp(name, "gen_int1", 8) || !_strnicmp(name, "gen_int2", 8) ||
        !_strnicmp(name, "gen_int3", 8) || !_strnicmp(name, "gen_int4", 8) || !_strnicmp(name, "gen_int5", 8) ||
        !_strnicmp(name, "gen_intb", 8) || !_strnicmp(name, "savehous", 8) || !_stricmp(name, "props") ||
        !_stricmp(name, "props2") || !_strnicmp(name, "levelmap", 8) || !_strnicmp(name, "stadint", 7))
        d->interior = 1;
    return (int)(d - gColPool_9e055c->objects);
}

struct CRect_41c { float left, bottom, right, top; };
struct CQuadTreeNode_41c {
    CQuadTreeNode_41c(const CRect_41c& r, int depth); // 0x568320
};
// quad tree node pool allocation (operator new in the original)
void* QuadTreeNodeAlloc_568860(size_t size); // 0x568860
extern char g_9e0554_41c;                // 0x9e0554
extern CQuadTreeNode_41c* gColQuadTree_9e0558; // 0x9e0558
bool ColAccelIsCached_5cd100(); // 0x5cd100
void ColAccelLoad_5cd300();     // 0x5cd300
// collision: from the cache when there is one, else every col file
// 0x41c160
void Func_41c160() {
    if (ColAccelIsCached_5cd100())
        ColAccelLoad_5cd300();
    else
        LoadAllCollision_41bc10();
}

// collision store: the slot pool, the "generic" slot, and a 3-level quad tree over the map
// 0x41c180
void Func_41c180() {
    CRect_41c r;
    r.left = -3000.0f;
    g_9e0554_41c = 0;
    r.top = -3000.0f;
    r.right = 3000.0f;
    r.bottom = 3000.0f;
    if (!gColPool_9e055c)
        gColPool_9e055c = new CColPool_41bd30(0xff, "CollisionFiles");
    AddColSlot_41bed0("generic");
    CQuadTreeNode_41c* n = (CQuadTreeNode_41c*)QuadTreeNodeAlloc_568860(0x28);
    if (n)
        n->CQuadTreeNode_41c::CQuadTreeNode_41c(r, 3);
    gColQuadTree_9e0558 = n;
}

// Empty: a debug printf compiled out (callers pass format strings and arguments).
// 0x421900
void Func_421900(const char* fmt, ...) {}

// Eight global collision models (used by CModelInfo::Initialise 0x4d0a90 for the generic models).
// 0x899110 target: ??__EgColModel_9e09d0@@YAXXZ
// 0x89d1d0 target: ??__FgColModel_9e09d0@@YAXXZ
CColModel_41a gColModel_9e09d0; // 0x9e09d0
// 0x899130 target: ??__EgColModel_9e0a00@@YAXXZ
// 0x89d1e0 target: ??__FgColModel_9e0a00@@YAXXZ
CColModel_41a gColModel_9e0a00; // 0x9e0a00
// 0x899150 target: ??__EgColModel_9e0a30@@YAXXZ
// 0x89d1f0 target: ??__FgColModel_9e0a30@@YAXXZ
CColModel_41a gColModel_9e0a30; // 0x9e0a30
// 0x899170 target: ??__EgColModel_9e0a60@@YAXXZ
// 0x89d200 target: ??__FgColModel_9e0a60@@YAXXZ
CColModel_41a gColModel_9e0a60; // 0x9e0a60
// 0x899190 target: ??__EgColModel_9e0a90@@YAXXZ
// 0x89d210 target: ??__FgColModel_9e0a90@@YAXXZ
CColModel_41a gColModel_9e0a90; // 0x9e0a90
// 0x8991b0 target: ??__EgColModel_9e0ac0@@YAXXZ
// 0x89d220 target: ??__FgColModel_9e0ac0@@YAXXZ
CColModel_41a gColModel_9e0ac0; // 0x9e0ac0
// 0x8991d0 target: ??__EgColModel_9e0af0@@YAXXZ
// 0x89d230 target: ??__FgColModel_9e0af0@@YAXXZ
CColModel_41a gColModel_9e0af0; // 0x9e0af0
// 0x8991f0 target: ??__EgColModel_9e0b20@@YAXXZ
// 0x89d240 target: ??__FgColModel_9e0b20@@YAXXZ
CColModel_41a gColModel_9e0b20; // 0x9e0b20
// 0x899210 target: ??__EgColModel_9e0b50@@YAXXZ
// 0x89d250 target: ??__FgColModel_9e0b50@@YAXXZ
CColModel_41a gColModel_9e0b50; // 0x9e0b50: weapon models' col model (0x5ce640)
// 0x899080 target: ??__EgColModel_9e057c@@YAXXZ
// 0x89d180 target: ??__FgColModel_9e057c@@YAXXZ
CColModel_41a gColModel_9e057c; // 0x9e057c: clump (hier) models' col model (0x5ce6c0)
// 0x8990d0 target: ??__EgColModel_9e0970@@YAXXZ
// 0x89d1b0 target: ??__FgColModel_9e0970@@YAXXZ
CColModel_41a gColModel_9e0970; // 0x9e0970: ped models' col model (0x5d1e20)
