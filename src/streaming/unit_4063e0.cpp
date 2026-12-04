#include "Entity.h"
#include "Vector.h"
#include <math.h>
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Pool.h"
extern float g_bfc538;                   // 0xbfc538
extern unsigned short g_c9c090[];        // 0xc9c090
extern short gPedGroupCounts[];          // 0xc9bfd0
extern int g_945cc0[];                   // 0x945cc0
extern short gGroupCounts[];             // 0xc9c018
extern unsigned short gPedGroupModels[]; // 0xc9c6b0

// Unit 0x4063e0-0x4071e0 (split from unit_40418d.cpp; start: high objmap boundary): file-handle table and
// streaming reads (reader thread, channels, overlapped probe of MODELS\\GTA3.IMG); end: low objmap boundary.
// HANDLE table indexed by (file id >> 24) (0x406980); entries are closed with CloseHandle.
extern HANDLE g_fileHandles[]; // 0x95bc08
extern char g_fileNames[][64]; // 0x95bc90, cleared per slot on close (name inferred: 64-byte strings)

// Streaming state set up by 0x406c40 (names from usage).
extern DWORD g_fileFlags; // 0x95bbd8: CreateFile flags, FILE_FLAG_OVERLAPPED (| NO_BUFFERING)
extern int gField_95bbdc; // 0x95bbdc
extern int gField_95bbe0; // 0x95bbe0: overlapped reads work
// Per-channel read state, 0x30 bytes, LocalAlloc'ed array at 0x95bbf4 (names from usage).
struct CStreamChannel {
    unsigned sector;       // +0x0
    volatile int count;    // +0x4, sectors; nonzero while a request is queued
    void* buf;             // +0x8
    char field_c;          // +0xc
    volatile char waiting; // +0xd, someone waits on hSync for this request
    char busy;             // +0xe, the reader thread is on it
    char pad_f;
    int status;    // +0x10, 0 ok, 0xfe read error
    HANDLE hSync;  // +0x14, semaphore released when a waited-for request completes
    HANDLE hFile;  // +0x18
    OVERLAPPED ov; // +0x1c
};
extern CStreamChannel* gp_95bbf4; // 0x95bbf4
extern int* gp_95bbe4;            // 0x95bbe4: ring of queued channel numbers
extern int gField_95bbe8;         // 0x95bbe8: ring read index
extern int gField_95bbec;         // 0x95bbec: ring write index
extern int gField_95bbf0;         // 0x95bbf0: ring size
extern HANDLE gField_95bbfc;      // 0x95bbfc: semaphore signalled per queued request
extern DWORD gField_95bbf8;       // 0x95bbf8: reader thread id
extern HANDLE gField_95bc00;      // 0x95bc00: reader thread
extern unsigned g_95c490;         // 0x95c490: end of the last request (pos + count)
extern int gField_95bc04;         // 0x95bc04: channel count
extern int gField_95bc88;         // 0x95bc88

void* RwMallocAlign(int size, int align, int unused); // 0x778710
void RwFreeAlign(void* p);                            // 0x778740

class CUnk_4063e0 { // placeholder: class unknown (row 0x4063e0)
public:
    void Func_406f90(char a0);
    void Func_407160(short a0);
    float Func_406f70();
    void SetKey_406fd0(const char* name);
    char pad_0[0x4];
    unsigned field_4; // +0x4 HashKeyUpper of a name (0x406fd0)
    char pad_8[0x4];
    char field_c; // +0xc
    char pad_d[0xb];
    float field_18; // +0x18
    char pad_1c[0x10];
    short field_2c; // +0x2c
};

class CUnk_4063e0_2 { // placeholder: class unknown (row 0x4063e0)
public:
    int* field_0; // +0x0
    int field_4;  // +0x4
    int field_8;  // +0x8
    int field_c;  // +0xc
};

// GetFileSize of the handle in slot 0.
// 0x4063e0
DWORD GetFileSizeSlot0() { return GetFileSize(g_fileHandles[0], NULL); }

// channel status: 0xff busy, 0xfa queued, else the last read status (cleared), 0 when idle
// 0x4063f0
void CloseStreamChannels() {
    if (gField_95bbdc) {
        LocalFree(gp_95bbe4);
        CloseHandle(gField_95bbfc);
        CloseHandle(gField_95bc00);
        for (int i = 0; i < gField_95bc04; ++i)
            CloseHandle(gp_95bbf4[i].hSync);
    }
    LocalFree(gp_95bbf4);
}

// 0x406460
unsigned CdStreamGetStatus(int ch) {
    CStreamChannel* c = &gp_95bbf4[ch];
    if (!gField_95bbdc) {
        if (gField_95bbe0)
            return WaitForSingleObjectEx(c->hFile, 0, TRUE) ? 0xff : 0;
        return 0;
    }
    if (c->busy)
        return 0xff;
    if (c->count)
        return 0xfa;
    if (c->status) {
        unsigned s = c->status;
        c->status = 0;
        return s;
    }
    return 0;
}

extern unsigned g_95c490; // 0x95c490: sector after the last read
// 0x4064d0
unsigned CdStreamGetLastPosn_4064d0() { return g_95c490; }

// waits for the channel's read; returns its status (0 ok, 0xfe error)
// 0x4064e0
unsigned CdStreamSync_4064e0(int ch) {
    CStreamChannel* c = &gp_95bbf4[ch];
    if (gField_95bbdc) {
        if (c->count) {
            c->waiting = 1;
            // The original waits INFINITE. Its check-then-flag races with the reader thread's
            // clear-then-test (count = 0, then `if (waiting)`): when the thread finishes in between,
            // nobody releases the semaphore. Under Wine that hung LoadScene about 1 run in 4, so we
            // re-check every 10 ms and take a late release that may still have come.
            while (WaitForSingleObject(c->hSync, 10) == WAIT_TIMEOUT) {
                if (!c->count) {
                    WaitForSingleObject(c->hSync, 0);
                    break;
                }
            }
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

// ring of queued channel numbers (the one at 0x95bbe4): add at the write index
// 0x406560
void AddToQueue_406560(CUnk_4063e0_2* q, int v) {
    q->field_0[q->field_8] = v;
    q->field_8 = (q->field_8 + 1) % q->field_c;
}

// 0x406580
int GetFirstInQueue_406580(CUnk_4063e0_2* q) {
    if (q->field_4 == q->field_8)
        return -1;
    return q->field_0[q->field_4];
}

// Reader thread ("CdStream" semaphore, see 0x4069d0): takes queued channels off the ring and reads
// them (overlapped + wait, or blocking), then releases the channel's sync semaphore if waited for.
// 0x4065a0
int Func_4065a0(CUnk_4063e0_2* p0) {
    if (p0->field_4 == p0->field_8) {
        return -1;
    }
    return p0->field_0[p0->field_8 - 1 == -1 ? p0->field_c - 1 : p0->field_8 - 1];
}

// 0x4065d0
void RemoveFirstInQueue_4065d0(CUnk_4063e0_2* q) {
    if (q->field_4 == q->field_8)
        return;
    q->field_4 = (q->field_4 + 1) % q->field_c;
}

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
                while (WaitForSingleObject(c->hSync, 10) == WAIT_TIMEOUT) { // see CdStreamSync_4064e0
                    if (!c->count) {
                        WaitForSingleObject(c->hSync, 0);
                        break;
                    }
                }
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
    g_95c490 = pos + count;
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
    void* buf = RwMallocAlign(0x800, bytesPerSector, 0);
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
    RwFreeAlign(buf);
}
int OpenFileSlot(const char* name, int unused); // 0x4068d0
// population model groups: counts at 0xc9bfd0, 23 model ids each at 0xc9c090
extern short gPedGroupCounts[];                // 0xc9bfd0
extern unsigned short gPedGroups_c9c090[][23]; // 0xc9c090
// 0x406de0
float Abs_406de0(float a0) { return (float)fabs(a0); }

// 0x406df0
float Floor_406df0(float a0) { return (float)floor(a0); }

// 0x406e10
float Func_406e10(float a0) { return sqrt(a0); }

// 0x406e50
float Floor_406e50(float a0) { return (float)floor(a0); }

// 0x406e70
float Func_406e70(float a0) { return sqrt(a0); }

// 0x406e90
float Abs_406e90(float a0) { return (float)fabs(a0); }

// 0x406ea0
CVector* CVector::Set_406ea0(float x, float y, float z) {
    this->x = x;
    this->y = y;
    this->z = z;
    return this;
}

// 0x406f70
float CUnk_4063e0::Func_406f70() { return (float)(field_18 * g_bfc538); }

// 0x406f90
void CUnk_4063e0::Func_406f90(char a0) { field_c = a0; }

unsigned HashKeyUpper(const char* s); // 0x54d090
// 0x406fd0
void CUnk_4063e0::SetKey_406fd0(const char* name) { field_4 = HashKeyUpper(name); }

// 0x407020
int Func_407020(int a0, int a1, int a2) { return gPedGroupModels[g_945cc0[a2 + a0 * 2 + a0] * 21 + a1]; }

// 0x407050
bool IsGroupModelUnset_407050(int a0, int a1, int a2) { return gPedGroupModels[g_945cc0[a2 + a0 * 2 + a0] * 21 + a1] == 2000; }

// 0x407080
int Func_407080(int a0, int a1) { return g_c9c090[a0 * 23 + a1]; }

// 0x4070a0
bool IsPedGroupModelUnset_4070a0(int a0, int a1) { return g_c9c090[a0 * 23 + a1] == 2000; }

// 0x4070c0
int Func_4070c0(int a0, int a1) { return gGroupCounts[g_945cc0[a1 + a0 * 2 + a0]]; }

// 0x4070e0
int Func_4070e0(int a0) { return gPedGroupCounts[a0]; }

// 0x4070f0
bool IsModelInGroup_4070f0(int group, unsigned model) {
    for (int i = 0; i < gPedGroupCounts[group]; i++)
        if (gPedGroups_c9c090[group][i] == model)
            return true;
    return false;
}

// 0x406ec0
float CVector::Magnitude2D() { return sqrt(x * x + y * y); }

// 0x406f00 target: ??ZCVector@@QAEAAU0@ABU0@@Z
CVector& CVector::operator-=(const CVector& v) {
    x -= v.x;
    y -= v.y;
    z -= v.z;
    return *this;
}

// 0x406f30
float CVector::MagnitudeSqr() { return x * x + y * y + z * z; }

extern int gCurrArea;            // 0xbffbe4
extern char gAnimBlocks[][0x20]; // 0xbd4b90
// 0x407130
char* GetAnimBlock_407130(int i) { return gAnimBlocks[i]; }

// the entity's area (+0x2f) is the current one or 13
// 0x407160
void CUnk_4063e0::Func_407160(short a0) { field_2c = a0; }

// 0x4071a0
bool CEntity::IsInCurrentArea() {
    if (((unsigned char*)this)[0x2f] != gCurrArea && ((unsigned char*)this)[0x2f] != 13)
        return false;
    return true;
}

// 0x4071c0
bool CEntity::IsInArea_4071c0(int area) {
    if (m_areaCode != area && m_areaCode != 13)
        return false;
    return true;
}
