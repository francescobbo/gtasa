#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Queue.h"
#include "StreamChannel.h"
#include "CdStream.h"
#include "rw_api.h"

// CD stream: file table, channel table, request ring and reader thread, 0x4063e0-0x406c40.
// One object by address run (0x4063e0, 0x406460, 0x406560).

HANDLE g_fileHandles[32]; // 0x95bc08 (32 entries: OpenFileSlot loops i < 32; the gap to the next global is 128 bytes)
char g_fileNames[32][64]; // 0x95bc90 , cleared per slot on close (name inferred: 64-byte strings)

// Streaming state set up by 0x406c40 (names from usage).
DWORD g_fileFlags; // 0x95bbd8 CreateFile flags, FILE_FLAG_OVERLAPPED (| NO_BUFFERING)
int gCdStreamThreaded; // 0x95bbdc name from behaviour: set after the first test read; reads go to the reader thread when set
int gOverlappedReadsOk; // 0x95bbe0 overlapped reads work
static CStreamChannel* gCdStreamReadInfo; // 0x95bbf4 static gpReadInfo (one per channel)
int* gCdStreamQueue; // 0x95bbe4 ring of queued channel numbers
int gCdStreamQueueRead; // 0x95bbe8 ring read index
int gCdStreamQueueWrite; // 0x95bbec ring write index
int gCdStreamQueueSize; // 0x95bbf0 ring size
HANDLE gCdStreamSemaphore = 0;         // 0x95bbfc: semaphore signalled per queued request
DWORD gCdStreamThreadId; // 0x95bbf8 reader thread id
HANDLE gCdStreamThread; // 0x95bc00 reader thread
unsigned g_95c490; // 0x95c490 end of the last request (pos + count)
int gCdStreamChannelCount; // 0x95bc04 channel count
int gCdNumOpenFiles; // 0x95bc88 name from behaviour: SyncAllChannels closes file slots below it; only ever set to 0




// GetFileSize of the handle in slot 0.
// 0x4063e0
DWORD GetFileSizeSlot0() { return GetFileSize(g_fileHandles[0], NULL); }

// channel status: 0xff busy, 0xfa queued, else the last read status (cleared), 0 when idle
// 0x4063f0
void CloseStreamChannels() {
    if (gCdStreamThreaded) {
        LocalFree(gCdStreamQueue);
        CloseHandle(gCdStreamSemaphore);
        CloseHandle(gCdStreamThread);
        for (int i = 0; i < gCdStreamChannelCount; ++i)
            CloseHandle(gCdStreamReadInfo[i].hSync);
    }
    LocalFree(gCdStreamReadInfo);
}

// 0x406460
unsigned CdStreamGetStatus(int ch) {
    CStreamChannel* c = &gCdStreamReadInfo[ch];
    if (gCdStreamThreaded) {
        // The original's header has busy/status volatile (reader-thread writes);
        // volatile access is kept local so the shared header stays unchanged.
        if (*(volatile char*)&c->busy)
            return 0xff;
        if (c->count)
            return 0xfa;
        if (*(volatile int*)&c->status) {
            unsigned s = *(volatile int*)&c->status;
            *(volatile int*)&c->status = 0;
            return s;
        }
        return 0;
    }
    if (gOverlappedReadsOk)
        return WaitForSingleObjectEx(c->hFile, 0, TRUE) ? 0xff : 0;
    return 0;
}

// 0x4064d0
unsigned CdStreamGetLastPosn() { return g_95c490; }

// waits for the channel's read; returns its status (0 ok, 0xfe error)
// 0x4064e0
unsigned CdStreamSync(int ch) {
    volatile CStreamChannel* c = &gCdStreamReadInfo[ch];
    if (gCdStreamThreaded) {
        if (c->count) {
            c->waiting = 1;
#ifdef GTA_WINE_CDSTREAM_WORKAROUND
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
#else
            WaitForSingleObject(c->hSync, INFINITE);
#endif
        }
        c->busy = 0;
        return c->status;
    }
    if (gOverlappedReadsOk && c->hFile) {
        DWORD n;
        return GetOverlappedResult(c->hFile, &gCdStreamReadInfo[ch].ov, &n, TRUE) == 1 ? 0 : 0xfe;
    }
    return 0;
}

// ring of queued channel numbers (the one at 0x95bbe4): add at the write index
// 0x406560
void AddToQueue_406560(Queue* q, int v) {
    q->m_queue[q->m_tail] = v;
    q->m_tail = (q->m_tail + 1) % q->m_size;
}

// 0x406580
int GetFirstInQueue_406580(Queue* q) {
    if (q->m_head == q->m_tail)
        return -1;
    return q->m_queue[q->m_head];
}

// Reader thread ("CdStream" semaphore, see 0x4069d0): takes queued channels off the ring and reads
// them (overlapped + wait, or blocking), then releases the channel's sync semaphore if waited for.
// 0x4065a0
int Func_4065a0(Queue* p0) {
    if (p0->m_head == p0->m_tail) {
        return -1;
    }
    return p0->m_queue[p0->m_tail - 1 == -1 ? p0->m_size - 1 : p0->m_tail - 1];
}

// 0x4065d0
void RemoveFirstInQueue_4065d0(Queue* q) {
    if (q->m_head == q->m_tail)
        return;
    q->m_head = (q->m_head + 1) % q->m_size;
}

// Compiler barrier only (emits no code): pins CdStreamThread's scheduling/register order.
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

// 0x4065f0
DWORD WINAPI CdStreamThread(LPVOID) {
    for (;;) {
        WaitForSingleObject(gCdStreamSemaphore, INFINITE);
        int ch = gCdStreamQueueRead == gCdStreamQueueWrite ? -1 : gCdStreamQueue[gCdStreamQueueRead];
        CStreamChannel* c = &gCdStreamReadInfo[ch];
        *(volatile char*)&c->busy = 1;
        if (*(volatile int*)&c->status == 0) {
            if (gOverlappedReadsOk) {
                // Barriers keep the sector load shared but each branch's shift separate (as in the original).
                _ReadWriteBarrier();
                unsigned sector = c->sector;
                _ReadWriteBarrier();
                OVERLAPPED* ov = &gCdStreamReadInfo[ch].ov;
                gCdStreamReadInfo[ch].ov.Offset = sector << 11;
                if (ReadFile(c->hFile, c->buf, c->count << 11, NULL, ov) == 1)
                    *(volatile int*)&c->status = 0;
                else if (GetLastError() == ERROR_IO_PENDING) {
                    DWORD n;
                    *(volatile int*)&c->status = GetOverlappedResult(c->hFile, ov, &n, TRUE) == 1 ? 0 : 0xfe;
                } else
                    *(volatile int*)&c->status = 0xfe;
            } else {
                _ReadWriteBarrier();
                SetFilePointer(c->hFile, c->sector << 11, NULL, FILE_BEGIN);
                DWORD n;
                *(volatile int*)&c->status = ReadFile(c->hFile, c->buf, c->count << 11, &n, NULL) ? 0 : 0xfe;
            }
        }
        if (gCdStreamQueueRead != gCdStreamQueueWrite)
            gCdStreamQueueRead = (gCdStreamQueueRead + 1) % gCdStreamQueueSize;
        c->count = 0;
        if (c->waiting)
            ReleaseSemaphore(c->hSync, 1, NULL);
        *(volatile char*)&c->busy = 0;
    }
}

// Waits for every channel's request to finish (sync semaphore or GetOverlappedResult), then closes
// the first 0x95bc88 file slots.
// 0x406730
void SyncAllChannels() {
    for (int i = 0; i < gCdStreamChannelCount; i++) {
        CStreamChannel* c = &gCdStreamReadInfo[i];
        if (gCdStreamThreaded) {
            if (!c->count) {
                c->busy = 0;
                c->status; // volatile read, as in the inlined CdStreamSync return
            } else {
                c->waiting = 1;
                WaitForSingleObject(c->hSync, INFINITE);
                c->busy = 0;
                c->status; // volatile read, as in the inlined CdStreamSync return
            }
        } else if (gOverlappedReadsOk && c->hFile) {
            DWORD n;
            GetOverlappedResult(c->hFile, &gCdStreamReadInfo[i].ov, &n, TRUE);
        }
    }
    for (int i = 0; i < gCdNumOpenFiles; i++) {
        SetLastError(0);
        if (g_fileHandles[i])
            CloseHandle(g_fileHandles[i]);
        g_fileHandles[i] = NULL;
        g_fileNames[i][0] = 0;
    }
    gCdNumOpenFiles = 0;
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
    for (int i = 0; i < gCdStreamChannelCount; i++) {
        HANDLE hSync = CreateSemaphoreA(NULL, 0, 2, NULL);
        gCdStreamReadInfo[i].hSync = hSync;
        if (!hSync) {
            printf("%s: failed to create sync semaphore\n", "cdvd_stream");
            return;
        }
    }
    gCdStreamQueue = (int*)LocalAlloc(LMEM_ZEROINIT, (gCdStreamChannelCount + 1) * 4);
    gCdStreamQueueRead = 0;
    gCdStreamQueueWrite = 0;
    gCdStreamQueueSize = gCdStreamChannelCount + 1;
    gCdStreamSemaphore = CreateSemaphoreA(NULL, 0, 5, "CdStream");
    if (!gCdStreamSemaphore) {
        printf("%s: failed to create stream semaphore\n", "cdvd_stream");
        return;
    }
    gCdStreamThread = CreateThread(NULL, 0x10000, CdStreamThread, NULL, CREATE_SUSPENDED, &gCdStreamThreadId);
    if (!gCdStreamThread) {
        printf("%s: failed to create streaming thread\n", "cdvd_stream");
        return;
    }
    SetThreadPriority(gCdStreamThread, GetThreadPriority(GetCurrentThread()));
    ResumeThread(gCdStreamThread);
}

// Reads count 2048-byte sectors at pos (file id in the top byte, sector below) into buf on a
// channel: queued for a reader thread (0x95bbdc set), overlapped, or a plain blocking read.
// 0x406af0
int ReadSectors(int ch, void* buf, unsigned pos, int count) {
    CStreamChannel* c = &gCdStreamReadInfo[ch];
    g_95c490 = pos + count;
    HANDLE h = g_fileHandles[pos >> 24];
    pos = pos & 0xffffff;
    c->hFile = h;
    SetLastError(0);
    if (gCdStreamThreaded) {
        if (c->count || *(volatile char*)&c->busy)
            return 0;
        c->status = 0;
        c->sector = pos;
        c->count = count;
        c->buf = buf;
        c->waiting = 0;
        gCdStreamQueue[gCdStreamQueueWrite] = ch;
        gCdStreamQueueWrite = (gCdStreamQueueWrite + 1) % gCdStreamQueueSize;
        if (!ReleaseSemaphore(gCdStreamSemaphore, 1, NULL))
            printf("Signal Sema Error\n");
        return 1;
    }
    if (gOverlappedReadsOk) {
        gCdStreamReadInfo[ch].ov.Offset = pos << 11;
        if (!ReadFile(h, buf, count << 11, NULL, &gCdStreamReadInfo[ch].ov) &&
            GetLastError() != ERROR_IO_PENDING)
            return 0;
        return 1;
    }
    SetFilePointer(h, pos << 11, NULL, FILE_BEGIN);
    DWORD read;
    return ReadFile(h, buf, count << 11, &read, NULL);
}

// Clears the file table, picks CreateFile flags from the sector size (unbuffered if <= 2048) and
// probes an overlapped read on "MODELS\\GTA3.IMG"; drops FILE_FLAG_OVERLAPPED if that fails.
// 0x406c40
void CdStreamInit(int channels) {
    DWORD sectorsPerCluster, bytesPerSector, freeClusters, totalClusters;
    for (int i = 0; i < 32; i++) {
        g_fileHandles[i] = NULL;
        g_fileNames[i][0] = '\0';
    }
    GetDiskFreeSpaceA(NULL, &sectorsPerCluster, &bytesPerSector, &freeClusters, &totalClusters);
    DWORD flags = 0;
    if (bytesPerSector <= 0x800)
        flags = FILE_FLAG_NO_BUFFERING;
    gOverlappedReadsOk = 1;
    g_fileFlags = flags | FILE_FLAG_OVERLAPPED;
    gCdStreamThreaded = 0;
    void* buf = RwMallocAlign(0x800, bytesPerSector, 0);
    SetLastError(0);
    gCdNumOpenFiles = 0;
    gCdStreamChannelCount = channels;
    gCdStreamReadInfo = (CStreamChannel*)LocalAlloc(LMEM_ZEROINIT, channels * sizeof(CStreamChannel));
    OpenFileSlot("MODELS\\GTA3.IMG", 0);
    int r = ReadSectors(0, buf, 0, 1);
    SyncAllChannels();
    // gCdStreamThreaded = 1 in both arms only to match: one store before the if (or after it) keeps 0
    // in a callee-saved register for the whole function and drops the shared `mov eax,1` of the compare.
    if (r == 1) {
        gCdStreamThreaded = 1;
    } else {
        g_fileFlags &= ~FILE_FLAG_OVERLAPPED;
        gOverlappedReadsOk = 0;
        gCdStreamThreaded = 1;
    }
    StartReaderThread();
    RwFreeAlign(buf);
}
