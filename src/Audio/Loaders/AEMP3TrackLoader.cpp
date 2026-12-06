#include "AEAudioPlatform.h"
// Stream-pack and track lookup tables; constructs the owned stream and cached track header.
// Original object boundaries remain provisional.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "AEMP3TrackLoader.h"
#include "AEDataStream.h"
enum { TRACK_HEADER_SIZE = 0x1f84 }; // the header at the start of each track in a stream file
// Out-of-line CAEDataStream setters emitted in this loader unit; GetDataStream inlines them.
// 0x4eb6a0
void CAEDataStream::SetTrackHeader(void* header) { m_pTrackHeader = header; }
// 0x4eb6b0
void CAEDataStream::SetStartPosition(unsigned position) {
    m_nStartPosition = position;
    m_nCurrentPosition = position;
}
// 0x4eb6c0
void CAEDataStream::SetLength(unsigned length) {
    m_nLength = length;
    if (m_nCurrentPosition > length) m_nCurrentPosition = length;
}

// 0x4eb6e0
CAEMP3TrackLoader::CAEMP3TrackLoader() {
    m_bInitialised = 0;
    m_pszDvdDrivePath = 0;
    field_1c = 0xffffffff;
}

// AUDIO\CONFIG\STRMPAKS.DAT: 16-byte stream pack names
// 0x4eb700
CAEMP3TrackLoader::~CAEMP3TrackLoader() {
    if (m_bInitialised) {
        RwFree(m_TrackLookup);
        RwFree(m_StreamPacks);
    }
    if (m_pszDvdDrivePath)
        operator delete(m_pszDvdDrivePath);
}

// 0x4eb730
bool CAEMP3TrackLoader::LoadStreamPackTable() {
    HANDLE h = CreateFileA("AUDIO\\CONFIG\\STRMPAKS.DAT", GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
    if (h == INVALID_HANDLE_VALUE)
        return false;
    DWORD n = GetFileSize(h, 0);
    m_StreamPacks = (tAEStreamPackName*)RwMalloc(n, 0);
    ReadFile(h, m_StreamPacks, n, &n, 0);
    CloseHandle(h);
    m_NumStreamPacks = n >> 4;
    return true;
}

// AUDIO\CONFIG\TRAKLKUP.DAT: 12-byte track entries
// 0x4eb7b0
bool CAEMP3TrackLoader::LoadTrackLookupTable() {
    HANDLE h = CreateFileA("AUDIO\\CONFIG\\TRAKLKUP.DAT", GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
    if (h == INVALID_HANDLE_VALUE)
        return false;
    DWORD n = GetFileSize(h, 0), got;
    m_TrackLookup = (tAETrackLookupEntry*)RwMalloc(n, 0);
    ReadFile(h, m_TrackLookup, n, &got, 0);
    m_NumTracks = n / 12;
    CloseHandle(h);
    return true;
}

// 0x4eb830
bool CAEMP3TrackLoader::Func_4eb830(int track) {
    if (track == -1)
        return false;
    return m_TrackLookup[track].Size >= 5000 ? true : false;
}

// the stream pack (+0x10) on the game CD (its root +0x18): +0x14 set when it opens
// 0x4eb860
bool CAEMP3TrackLoader::IsCurrentAudioStreamAvailable() {
    char path[0x104];
    m_pszDvdDrivePath = FindGameCdDrive();
    if (m_pszDvdDrivePath) {
        lstrcpyA(path, m_pszDvdDrivePath);
        lstrcatA(path, "AUDIO\\STREAMS\\");
        lstrcatA(path, m_StreamPacks[0].Name);
        FILE* f = FileOpen(path, "r");
        if ((intptr_t)f > 0) {
            m_bStreamingFromDVD = 1;
            FileClose(f);
            return *(bool*)&m_bStreamingFromDVD; // sic: raw byte returned, no bool normalisation
        }
    }
    m_bStreamingFromDVD = 0;
    return *(volatile bool*)&m_bStreamingFromDVD; // volatile: the original re-reads the byte it just stored
}

// stream packs from AUDIO\STREAMS\, else from the game CD (+0x14 set, +0x18 its root)
// 0x4eb8f0
bool CAEMP3TrackLoader::Initialise() {
    if (!LoadStreamPackTable())
        return false;
    if (!LoadTrackLookupTable())
        return false;
    m_bStreamingFromDVD = 0;
    char* path = (char*)operator new(lstrlenA(m_StreamPacks[0].Name) + 0x2f);
    lstrcpyA(path, "AUDIO\\STREAMS\\");
    lstrcatA(path, m_StreamPacks[0].Name);
    FILE* f = FileOpen(path, "rb");
    if ((intptr_t)f > 0)
        m_bStreamingFromDVD = 0;
    else {
        char* cd = FindGameCdDrive();
        m_pszDvdDrivePath = cd;
        if (cd) {
            lstrcpyA(path, cd);
            lstrcatA(path, "AUDIO\\STREAMS\\");
            lstrcatA(path, m_StreamPacks[0].Name);
            f = FileOpen(path, "rb");
        }
        // one shared failure exit: no CD drive, or the pack is not on it either
        if (!cd || (intptr_t)f <= 0) {
            operator delete(path);
            return false;
        }
        m_bStreamingFromDVD = 1;
    }
    FileClose(f);
    operator delete(path);
    m_bInitialised = 1;
    return true;
}

// the data stream of track `track`: its pack file (AUDIO\STREAMS\, on the CD when +0x14), its offset
// and size from the track table, the first 0x1f84 bytes (the header) read into +0x24, rewound
// 0x4eb9c0
CAEDataStream* CAETrackLoader::GetDataStream(unsigned track) {
    if (track >= m_NumTracks)
        return 0;
    unsigned pak = m_TrackLookup[track].StreamPackID;
    // sic: the original permits a pack index equal to the count.
    if (pak > m_NumStreamPacks)
        return 0;
    int len;
    if (m_bStreamingFromDVD)
        len = lstrlenA(m_StreamPacks[pak].Name) + lstrlenA(m_pszDvdDrivePath) + 0x15;
    else
        len = lstrlenA(m_StreamPacks[pak].Name) + 0x15;
    char* path = (char*)operator new(len);
    if (m_bStreamingFromDVD) {
        lstrcpyA(path, m_pszDvdDrivePath);
        lstrcatA(path, "AUDIO\\STREAMS\\");
    } else
        lstrcpyA(path, "AUDIO\\STREAMS\\");
    lstrcatA(path, m_StreamPacks[m_TrackLookup[track].StreamPackID].Name);
    CAEDataStream* s = new CAEDataStream(track, path, m_TrackLookup[track].Offset,
                                         m_TrackLookup[track].Size + 0x1f84, true);
    SetWorkDir("");
    if (!s->Initialise()) {
        if (s)
            delete s;
        return 0;
    }
    void* hdr = operator new(TRACK_HEADER_SIZE); // no struct for it yet (scalar operator new in the original)
    s->FillBuffer(hdr, TRACK_HEADER_SIZE);
    s->SetTrackHeader(hdr);
    unsigned start = m_TrackLookup[track].Offset + TRACK_HEADER_SIZE;
    s->SetStartPosition(start);
    unsigned size = m_TrackLookup[track].Size;
    s->SetLength(size);
    s->Seek(0, 0);
    return s;
}
