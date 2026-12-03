#pragma once
// The stream pack / track tables (reads AUDIO\CONFIG\STRMPAKS.DAT, TRAKLKUP.DAT). gta-reversed names (1.0 map:
// 0x4eb6e0 ctor, 0x4eb700 dtor, 0x4eb8f0 Initialise, 0x4eb9c0 GetDataStream). The definitions are in
// src/Audio/Loaders/AEMP3TrackLoader.cpp. Shared layout; fields not yet identified remain padding.
class CAEDataStream;
class CAETrackLoader {
public:
    CAEDataStream* GetDataStream(unsigned track); // 0x4eb9c0 opens a track's data stream
    char IsStreamingFromDVD() { return m_bStreamingFromDVD; } // 0x4e2720
    unsigned char GetDVDDriveLetter() { return m_pszDvdDrivePath[0]; } // 0x4e2730
    char m_bInitialised; // +0x0
    char pad_1[0xb];
    void* field_c; // +0xc malloc'd table (RwMalloc; 12-byte track entries, +8 = size)
    void* field_10; // +0x10 malloc'd table (16-byte stream pack names)
    char m_bStreamingFromDVD; // +0x14
    char pad_15[3];
    char* m_pszDvdDrivePath; // +0x18
    int field_1c; // +0x1c Steam addition
};
class CAEMP3TrackLoader : public CAETrackLoader {
public:
    CAEMP3TrackLoader* Constructor(); // 0x4eb6e0 transitional ctor body
    void Destructor(); // 0x4eb700 transitional dtor body
    CAEMP3TrackLoader();                  // 0x4eb6e0
    ~CAEMP3TrackLoader() { Destructor(); }                 // 0x4eb700
    bool LoadStreamPackTable(); // 0x4eb730
    bool LoadTrackLookupTable(); // 0x4eb7b0
    bool Func_4eb830(int track); // 0x4eb830 track has at least 5000 bytes
    bool IsCurrentAudioStreamAvailable(); // 0x4eb860
    bool Initialise();                    // 0x4eb8f0
    char pad_20[0x1fa4 - 0x20];                   // size from the operator new in 0x4feb60 and the sound hardware's ctor
};
typedef char CAEMP3TrackLoader_size_check[sizeof(CAEMP3TrackLoader) == 0x1fa4 || sizeof(void*) != 4 ? 1 : -1];
