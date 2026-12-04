#pragma once
// The streaming thread object at +0xe14 of the sound hardware object (gta-reversed name and field names; no RTTI).
#include <windows.h> // CRITICAL_SECTION, HANDLE
class CAEStreamingChannel;
class CAEStreamingDecoder;
class CAEMP3TrackLoader;
class CAEStreamThread {
public:
    CAEStreamThread();                                                                     // 0x4fe3f0
    ~CAEStreamThread();                                                                    // 0x4fe400
    void Resume();                                                                         // 0x4fe410
    DWORD WaitForExit();                                                                   // 0x4fe440
    void PlayTrack(int track, int next, int startMs, char flag, bool user, bool nextUser); // 0x4fe450
    void Service();                                                                        // 0x4fe4c0 one step of the thread's loop
    static DWORD __stdcall MainLoop(void* param);                                          // 0x4fe820 the thread function (gta-reversed name)
    int GetTrackPlayTime();                                                                // 0x4fe760 (-8 while preparing a stream)
    int GetTrackLengthMs();                                                                // 0x4fe780
    int GetActiveTrackID();                                                                // 0x4fe790
    int GetPlayingTrackID();                                                               // 0x4fe7a0
    void StopTrack();                                                                      // 0x4fe7b0
    char IsUserTrack();                                                                    // 0x4fe7d0 (name from behaviour: returns m_bIsUserTrack)
    void Shutdown();                                                                       // 0x4fe7e0
    bool Initialise(CAEStreamingChannel* channel);                                         // 0x4feb60
    CAEStreamingDecoder* OpenTrack(int track, bool user);
    void CacheStatus();

    HANDLE m_nHandle;                         // +0x0
    DWORD m_lpThreadId;                       // +0x4
    CAEStreamingChannel* m_pStreamingChannel; // +0x8
    CAEMP3TrackLoader* m_pMp3TrackLoader;     // +0xc
    bool m_bActive;                           // +0x10
    bool m_bThreadActive;                     // +0x11 thread loop condition
    bool m_bNeedsService;                     // +0x12 a play request is pending (fields below)
    bool m_bIsUserTrack;                      // +0x13
    bool m_bNextIsUserTrack;                  // +0x14
    bool m_bPreparingStream;                  // +0x15 nothing could be opened
    bool m_bStopRequest;                      // +0x16
    char pad_17;
    int m_iTrackId;             // +0x18
    int m_nStartMs;             // +0x1c (gta-reversed: field_1C)
    int m_iNextTrackId;         // +0x20 -1 = none
    unsigned char m_TrackFlags; // +0x24 passed to PrepareStream
    char pad_25[3];
    int m_nPlayTime;                    // +0x28 cached channel status
    int m_nTrackLengthMs;               // +0x2c
    int m_nActiveTrackId;               // +0x30
    int m_nPlayingTrackId;              // +0x34
    CRITICAL_SECTION m_criticalSection; // +0x38
};
typedef char CAEStreamThread_size_check[sizeof(CAEStreamThread) == 0x50 || sizeof(void*) != 4 ? 1 : -1];
