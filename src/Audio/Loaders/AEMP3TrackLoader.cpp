// Grouped by class ownership/behaviour; original object boundaries remain provisional.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "AEMP3BankLoader.h"
#include "AEMP3TrackLoader.h"
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileRead(FILE* f, void* buffer, int size); // 0x5488f0
int FileClose(FILE* f); // 0x548970
int FileGetSize(FILE* f); // 0x548980
void RwFree(void* p); // 0x778680
void* RwMalloc(size_t size, int hint); // 0x778660
char* FindGameCdDrive(); // 0x77b1d0
#define QD(o) (*(int*)((char*)this + (o)))
#define QW(o) (*(short*)((char*)this + (o)))
#define QB(o) (*(unsigned char*)((char*)this + (o)))
// 0x4eb6e0
CAEMP3TrackLoader* CAEMP3TrackLoader::Constructor() { m_bInitialised = 0; m_pszDvdDrivePath = 0; field_1c = 0xffffffff; return this; }

// AUDIO\CONFIG\STRMPAKS.DAT: 16-byte stream pack names
// 0x4eb700
void CAEMP3TrackLoader::Destructor() {
    char* table = (char*)this;
    if (table[0]) {
        RwFree(*(void**)(table + 0xc));
        RwFree(*(void**)(table + 0x10));
    }
    if (*(void**)(table + 0x18))
        operator delete(*(void**)(table + 0x18));
}

// 0x4eb730
bool CAEMP3TrackLoader::LoadStreamPackTable() {
    HANDLE h = CreateFileA("AUDIO\\CONFIG\\STRMPAKS.DAT", GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
    if (h == INVALID_HANDLE_VALUE)
        return false;
    DWORD n = GetFileSize(h, 0);
    QD(0x10) = (int)RwMalloc(n, 0);
    ReadFile(h, (void*)QD(0x10), n, &n, 0);
    CloseHandle(h);
    QD(8) = n >> 4;
    return true;
}

// AUDIO\CONFIG\TRAKLKUP.DAT: 12-byte track entries
// 0x4eb7b0
bool CAEMP3TrackLoader::LoadTrackLookupTable() {
    HANDLE h = CreateFileA("AUDIO\\CONFIG\\TRAKLKUP.DAT", GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
    if (h == INVALID_HANDLE_VALUE)
        return false;
    DWORD n = GetFileSize(h, 0), got;
    QD(0xc) = (int)RwMalloc(n, 0);
    ReadFile(h, (void*)QD(0xc), n, &got, 0);
    QD(4) = n / 12;
    CloseHandle(h);
    return true;
}

// 0x4eb830
bool CAEMP3TrackLoader::Func_4eb830(int track) {
    if (track == -1)
        return false;
    return *(unsigned*)((char*)QD(0xc) + track * 0xc + 8) >= 5000;
}

// the stream pack (+0x10) on the game CD (its root +0x18): +0x14 set when it opens
// 0x4eb860
bool CAEMP3TrackLoader::IsCurrentAudioStreamAvailable() {
    char path[0x104];
    QD(0x18) = (int)FindGameCdDrive();
    if (QD(0x18)) {
        lstrcpyA(path, (char*)QD(0x18));
        lstrcatA(path, "AUDIO\\STREAMS\\");
        lstrcatA(path, (char*)QD(0x10));
        FILE* f = FileOpen(path, "rb");
        if ((int)f > 0) {
            QB(0x14) = 1;
            FileClose(f);
            return QB(0x14) != 0;
        }
    }
    QB(0x14) = 0;
    return QB(0x14) != 0;
}

// stream packs from AUDIO\STREAMS\, else from the game CD (+0x14 set, +0x18 its root)
// 0x4eb8f0
bool CAEMP3TrackLoader::Initialise() {
    if (!LoadStreamPackTable() || !LoadTrackLookupTable())
        return false;
    QB(0x14) = 0;
    char* path = (char*)operator new(lstrlenA((char*)QD(0x10)) + 0x2f);
    lstrcpyA(path, "AUDIO\\STREAMS\\");
    lstrcatA(path, (char*)QD(0x10));
    FILE* f = FileOpen(path, "rb");
    if ((int)f > 0)
        QB(0x14) = 0;
    else {
        char* cd = FindGameCdDrive();
        QD(0x18) = (int)cd;
        if (!cd) {
            operator delete(path);
            return false;
        }
        lstrcpyA(path, cd);
        lstrcatA(path, "AUDIO\\STREAMS\\");
        lstrcatA(path, (char*)QD(0x10));
        f = FileOpen(path, "rb");
        if ((int)f <= 0) {
            operator delete(path);
            return false;
        }
        QB(0x14) = 1;
    }
    FileClose(f);
    operator delete(path);
    QB(0) = 1;
    return true;
}

#include "AEDataStream.h"
void SetWorkDir(const char* dir); // 0x548760
// the data stream of track `track`: its pack file (AUDIO\STREAMS\, on the CD when +0x14), its offset
// and size from the track table, the first 0x1f84 bytes (the header) read into +0x24, rewound
// 0x4eb9c0
CAEDataStream* CAETrackLoader::GetDataStream(unsigned track) {
    if (track >= (unsigned)QD(4))
        return 0;
    char* t = (char*)QD(0xc) + track * 0xc;
    unsigned pak = (unsigned char)t[0];
    if (pak > (unsigned)QD(8))
        return 0;
    const char* name = (char*)QD(0x10) + pak * 0x10;
    int len = !QB(0x14) ? lstrlenA(name) + 0x15 : lstrlenA(name) + 0x15 + lstrlenA((char*)QD(0x18));
    char* path = (char*)operator new(len);
    if (!QB(0x14))
        lstrcpyA(path, "AUDIO\\STREAMS\\");
    else {
        lstrcpyA(path, (char*)QD(0x18));
        lstrcatA(path, "AUDIO\\STREAMS\\");
    }
    lstrcatA(path, (char*)QD(0x10) + (unsigned char)((char*)QD(0xc) + track * 0xc)[0] * 0x10);
    CAEDataStream* s = new CAEDataStream(track, path, *(unsigned*)((char*)QD(0xc) + 4 + track * 0xc),
                                         *(unsigned*)((char*)QD(0xc) + 8 + track * 0xc) + 0x1f84, true);
    SetWorkDir("");
    if (!s->Initialise()) {
        if (s)
            delete s;
        return 0;
    }
    void* hdr = operator new(0x1f84);
    s->FillBuffer(hdr, 0x1f84);
    s->m_pTrackHeader = hdr;
    unsigned start = *(unsigned*)((char*)QD(0xc) + 4 + track * 0xc) + 0x1f84;
    s->m_nStartPosition = start;
    s->m_nCurrentPosition = start;
    unsigned size = *(unsigned*)((char*)QD(0xc) + 8 + track * 0xc);
    s->m_nLength = size;
    if (size < start)
        s->m_nCurrentPosition = size;
    s->Seek(0, 0);
    return s;
}
