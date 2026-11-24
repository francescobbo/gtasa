// Unit row 0x40418d-0x422040 (no RTTI; boundaries not determined): file-handle table wrappers.
#include <windows.h>
#include <string.h>
#include <stdio.h>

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

// GetFileSize of the handle in slot 0.
// 0x4063e0
DWORD GetFileSizeSlot0() { return GetFileSize(g_fileHandles[0], NULL); }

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

// Rockstar RenderWare plugin 0x253f2fa (no data) with stream callbacks.
// 0x419d00
bool Func_419d00() {
    gPlugin_9e0544 = Func_7805c0(0, 0x253f2fa, Func_419b40, Func_419b60, Func_419b50);
    Func_780660(0x253f2fa, Func_419b70, Func_419ce0, Func_419cf0);
    return true;
}

// Empty: a debug printf compiled out (callers pass format strings and arguments).
// 0x421900
void Func_421900(const char* fmt, ...) {}
