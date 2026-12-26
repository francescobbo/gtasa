#pragma once
#include <stddef.h>
#include <windows.h>
#include <stdio.h>
#include "UserTrackVector.h"
#include "UserTrackEntry.h"
// User Tracks (global 0xbfaf34): reads "sa-utrax.dat" from the user files folder and opens user tracks
// with the QuickTime / WMA / WAVE decoders. No RTTI: name inferred from the strings
// ("sa-utrax.dat", "\User Tracks\") and behaviour. Fields up to +0x1c only.
class CAEStreamingDecoder;

class CUserTracks {
public:
    void SetScanState(int state);                                                                                            // 0x4ff380
    char* LoadTrackFilename(intptr_t track);                                                                                 // 0x4ff470
    int ScanUserTrackDirectory(const char* directory, CUserTrackEntryVector* entries, FILE* index, int* offset, int depth); // 0x4fffb0
    void ResetScanState();                                                                                                   // 0x4e2770 clear completed/failed scan status
    bool LoadUserTracks();                                                                                                   // 0x4ff3f0
    bool Initialise();                                                                                                       // 0x4ffa00
    CAEStreamingDecoder* OpenTrack(int track);                                                                               // 0x4ffa40: decoder for user track `track`
    bool ScanUserTracks();                                                                                                   // 0x500470: scanning user tracks  (from menu/MenuMgr.cpp)
    int SelectTrackIndex();                                                                                                  // 0x4ff700  (from AERadioTrackManager.cpp)
    char GetPlayMode();                                                                                                      // 0x4ff7b0  (from AERadioTrackManager.cpp)
    void SetCurrentTrackIndex(int t);                                                                                        // 0x4ff7c0  (from AERadioTrackManager.cpp)
    void StopScan_4ff6c0();                                                                                                  // 0x4ff6c0 kills the scan thread, deletes both files
    void Shutdown();                                                                                                         // 0x4ff3d0  (from AudioEngine.cpp)
    // the original calls these two as CUserTracks members (thiscall, ecx = this, ignored by the callee: `ret 4`)
    char* ResolveShortcut(const char* path);                                                                                 // 0x4ff520
    int GetDecoder(const char* path);                                                                                        // 0x4ff610

    // +0x0..+0x4: one flag per decoder id (0..4), indexed by UserTrackEntry::decoder.
    // [0] was field_0, [1] field_1, [2] field_2, [3] m_bWMAAvailable (CAEWMADecoder library loaded, 0x512720),
    // [4] m_bQTAvailable (QuickTime started, 0x4f2fb0)
    unsigned char m_decoderOk[5];
    DWORD m_scanThreadId;   // +0x8 (0x500470 CreateThread)
    void* m_hScanThread;    // +0xc
    int m_scanState;        // +0x10 0 idle, 1 scanning, 2 done, 3 failed (0x5002f0)
    UserTrackEntry* m_pTracks; // +0x14 sa-utrax.dat, 12-byte entries
    unsigned char m_bTracksLoaded; // +0x18 = user tracks loaded; name: behaviour (LoadUserTracks' result; Shutdown and OpenTrack test it)
    unsigned char field_19; // +0x19 = user tracks loaded
    unsigned short m_nTracks; // +0x1a (unsigned: the original's compares use ja/jb; was gUserTrackCount)
};

extern CUserTracks gUserTracks; // 0xbfaf34
