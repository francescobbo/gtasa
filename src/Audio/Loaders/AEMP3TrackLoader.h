#pragma once
// The stream pack / track tables (reads AUDIO\CONFIG\STRMPAKS.DAT, TRAKLKUP.DAT). gta-reversed names (1.0 map:
// 0x4eb6e0 ctor, 0x4eb700 dtor, 0x4eb8f0 Initialise, 0x4eb9c0 GetDataStream). The definitions are in
// src/Audio/Loaders/AEMP3TrackLoader.cpp. Shared layout; fields not yet identified remain padding.
class CAEDataStream;
// TRAKLKUP.DAT: 12-byte entries. Names describe the observed file layout.
struct tAETrackLookupEntry {
    unsigned char StreamPackID; // +0x0
    char pad_1[3];
    unsigned Offset; // +0x4
    unsigned Size;   // +0x8, excluding the 0x1f84-byte cached header
};
struct tAEStreamPackName {
    char Name[16];
};
typedef char tAETrackLookupEntry_size_check[sizeof(tAETrackLookupEntry) == 12 || sizeof(void*) != 4 ? 1 : -1];
class CAETrackLoader {
public:
    CAEDataStream* GetDataStream(unsigned track);                      // 0x4eb9c0 opens a track's data stream
    char IsStreamingFromDVD() { return m_bStreamingFromDVD; }          // 0x4e2720
    unsigned char GetDVDDriveLetter() { return m_pszDvdDrivePath[0]; } // 0x4e2730
    char m_bInitialised;                                               // +0x0
    char pad_1[3];
    unsigned m_NumTracks;               // +0x4
    unsigned m_NumStreamPacks;          // +0x8
    tAETrackLookupEntry* m_TrackLookup; // +0xc RwMalloc'd 12-byte track lookup entries
    tAEStreamPackName* m_StreamPacks;   // +0x10 RwMalloc'd 16-byte stream pack names
    char m_bStreamingFromDVD;           // +0x14
    char pad_15[3];
    char* m_pszDvdDrivePath; // +0x18
    int field_1c;            // +0x1c Steam addition
};
class CAEMP3TrackLoader : public CAETrackLoader {
public:
    CAEMP3TrackLoader();                  // 0x4eb6e0
    ~CAEMP3TrackLoader();                 // 0x4eb700
    bool LoadStreamPackTable();           // 0x4eb730
    bool LoadTrackLookupTable();          // 0x4eb7b0
    bool Func_4eb830(int track);          // 0x4eb830 track has at least 5000 bytes
    bool IsCurrentAudioStreamAvailable(); // 0x4eb860
    bool Initialise();                    // 0x4eb8f0
    char pad_20[0x1fa4 - 0x20];           // size from the operator new in 0x4feb60 and the sound hardware's ctor
};
typedef char CAEMP3TrackLoader_size_check[sizeof(CAEMP3TrackLoader) == 0x1fa4 || sizeof(void*) != 4 ? 1 : -1];
typedef char CAETrackLoader_size_check[sizeof(CAETrackLoader) == 0x20 || sizeof(void*) != 4 ? 1 : -1];
