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
        RwFree((*(void **)&this->pad_1[11]));
        RwFree((*(void **)&this->pad_1[15]));
    }
    if ((*(void **)&this->m_pszDvdDrivePath))
        operator delete((*(void **)&this->m_pszDvdDrivePath));
}

// 0x4eb730
bool CAEMP3TrackLoader::LoadStreamPackTable() {
    HANDLE h = CreateFileA("AUDIO\\CONFIG\\STRMPAKS.DAT", GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
    if (h == INVALID_HANDLE_VALUE)
        return false;
    DWORD n = GetFileSize(h, 0);
    (*(int*)&this->pad_1[15]) = (intptr_t)RwMalloc(n, 0);
    ReadFile(h, (void*)(*(int*)&this->pad_1[15]), n, &n, 0);
    CloseHandle(h);
    (*(int*)&this->pad_1[7]) = n >> 4;
    return true;
}

// AUDIO\CONFIG\TRAKLKUP.DAT: 12-byte track entries
// 0x4eb7b0
bool CAEMP3TrackLoader::LoadTrackLookupTable() {
    HANDLE h = CreateFileA("AUDIO\\CONFIG\\TRAKLKUP.DAT", GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
    if (h == INVALID_HANDLE_VALUE)
        return false;
    DWORD n = GetFileSize(h, 0), got;
    (*(int*)&this->pad_1[11]) = (intptr_t)RwMalloc(n, 0);
    ReadFile(h, (void*)(*(int*)&this->pad_1[11]), n, &got, 0);
    (*(int*)&this->pad_1[3]) = n / 12;
    CloseHandle(h);
    return true;
}

// 0x4eb830
bool CAEMP3TrackLoader::Func_4eb830(int track) {
    if (track == -1)
        return false;
    return *(unsigned*)((char*)(*(int*)&this->pad_1[11]) + track * 0xc + 8) >= 5000;
}

// the stream pack (+0x10) on the game CD (its root +0x18): +0x14 set when it opens
// 0x4eb860
bool CAEMP3TrackLoader::IsCurrentAudioStreamAvailable() {
    char path[0x104];
    (*(int*)&this->m_pszDvdDrivePath) = (intptr_t)FindGameCdDrive();
    if ((*(int*)&this->m_pszDvdDrivePath)) {
        lstrcpyA(path, (char*)(*(int*)&this->m_pszDvdDrivePath));
        lstrcatA(path, "AUDIO\\STREAMS\\");
        lstrcatA(path, (char*)(*(int*)&this->pad_1[15]));
        FILE* f = FileOpen(path, "rb");
        if ((intptr_t)f > 0) {
            (*(unsigned char*)&this->m_bStreamingFromDVD) = 1;
            FileClose(f);
            return (*(unsigned char*)&this->m_bStreamingFromDVD) != 0;
        }
    }
    (*(unsigned char*)&this->m_bStreamingFromDVD) = 0;
    return (*(unsigned char*)&this->m_bStreamingFromDVD) != 0;
}

// stream packs from AUDIO\STREAMS\, else from the game CD (+0x14 set, +0x18 its root)
// 0x4eb8f0
bool CAEMP3TrackLoader::Initialise() {
    if (!LoadStreamPackTable() || !LoadTrackLookupTable())
        return false;
    (*(unsigned char*)&this->m_bStreamingFromDVD) = 0;
    char* path = (char*)operator new(lstrlenA((char*)(*(int*)&this->pad_1[15])) + 0x2f);
    lstrcpyA(path, "AUDIO\\STREAMS\\");
    lstrcatA(path, (char*)(*(int*)&this->pad_1[15]));
    FILE* f = FileOpen(path, "rb");
    if ((intptr_t)f > 0)
        (*(unsigned char*)&this->m_bStreamingFromDVD) = 0;
    else {
        char* cd = FindGameCdDrive();
        (*(int*)&this->m_pszDvdDrivePath) = (intptr_t)cd;
        if (!cd) {
            operator delete(path);
            return false;
        }
        lstrcpyA(path, cd);
        lstrcatA(path, "AUDIO\\STREAMS\\");
        lstrcatA(path, (char*)(*(int*)&this->pad_1[15]));
        f = FileOpen(path, "rb");
        if ((intptr_t)f <= 0) {
            operator delete(path);
            return false;
        }
        (*(unsigned char*)&this->m_bStreamingFromDVD) = 1;
    }
    FileClose(f);
    operator delete(path);
    (*(unsigned char*)&this->m_bInitialised) = 1;
    return true;
}

#include "AEDataStream.h"
void SetWorkDir(const char* dir); // 0x548760
// the data stream of track `track`: its pack file (AUDIO\STREAMS\, on the CD when +0x14), its offset
// and size from the track table, the first 0x1f84 bytes (the header) read into +0x24, rewound
// 0x4eb9c0
CAEDataStream* CAETrackLoader::GetDataStream(unsigned track) {
    if (track >= (unsigned)(*(int*)&this->pad_1[3]))
        return 0;
    char* t = (char*)(*(int*)&this->pad_1[11]) + track * 0xc;
    unsigned pak = (unsigned char)t[0];
    if (pak > (unsigned)(*(int*)&this->pad_1[7]))
        return 0;
    const char* name = (char*)(*(int*)&this->pad_1[15]) + pak * 0x10;
    int len = !(*(unsigned char*)&this->m_bStreamingFromDVD) ? lstrlenA(name) + 0x15 : lstrlenA(name) + 0x15 + lstrlenA((char*)(*(int*)&this->m_pszDvdDrivePath));
    char* path = (char*)operator new(len);
    if (!(*(unsigned char*)&this->m_bStreamingFromDVD))
        lstrcpyA(path, "AUDIO\\STREAMS\\");
    else {
        lstrcpyA(path, (char*)(*(int*)&this->m_pszDvdDrivePath));
        lstrcatA(path, "AUDIO\\STREAMS\\");
    }
    lstrcatA(path, (char*)(*(int*)&this->pad_1[15]) + (unsigned char)((char*)(*(int*)&this->pad_1[11]) + track * 0xc)[0] * 0x10);
    CAEDataStream* s = new CAEDataStream(track, path, *(unsigned*)((char*)(*(int*)&this->pad_1[11]) + 4 + track * 0xc),
                                         *(unsigned*)((char*)(*(int*)&this->pad_1[11]) + 8 + track * 0xc) + 0x1f84, true);
    SetWorkDir("");
    if (!s->Initialise()) {
        if (s)
            delete s;
        return 0;
    }
    void* hdr = operator new(0x1f84);
    s->FillBuffer(hdr, 0x1f84);
    s->m_pTrackHeader = hdr;
    unsigned start = *(unsigned*)((char*)(*(int*)&this->pad_1[11]) + 4 + track * 0xc) + 0x1f84;
    s->m_nStartPosition = start;
    s->m_nCurrentPosition = start;
    unsigned size = *(unsigned*)((char*)(*(int*)&this->pad_1[11]) + 8 + track * 0xc);
    s->m_nLength = size;
    if (size < start)
        s->m_nCurrentPosition = size;
    s->Seek(0, 0);
    return s;
}
