#pragma once
// gta-reversed's CAECutsceneTrackManager: plays cutscene / mission tracks (the object at 0x91e68c).
// Methods as the units use them (size 0x30 as gta-reversed's).
class CAECutsceneTrackManager {
public:
    bool Initialise(unsigned channel);       // 0x5d4430
    void StartTrackPlayback();               // 0x4e6780
    void CheckForPause();                    // 0x4e67d0
    void PlayPreloadedCutsceneTrack();       // 0x4e66e0 (sets its word +0 to 1)  (from AudioEngine.cpp)
    bool IsCutsceneTrackActive();            // 0x4e6720  (from AudioEngine.cpp)
    char GetCutsceneTrackStatus();           // 0x4e6730 (the cutscene track state, 0-4)  (from AudioEngine.cpp)
    void PauseTrack(unsigned char a);        // 0x4e6770  (from AudioEngine.cpp)
    void StopCutsceneTrack();                // 0x4e66f0  (from AudioEngine.cpp)
    void Service(int t);                     // 0x4e6820  (from AudioEngine.cpp)
    void PreloadCutsceneTrack(int a, int b); // 0x4e6950  (from AudioEngine.cpp)
    void PreloadBeatTrack(int a, int b);     // 0x4e6af0  (from AudioEngine.cpp)
    char m_bPlayRequest;                     // +0x0
    char m_bPaused;                          // +0x1
    char pad_2[2];
    int m_nAudioChannel;  // +0x4
    int m_nStatus;        // +0x8
    int m_nTrackId;       // +0xc
    int m_nRequestedPlayingTrackId;         // +0x10; name: Android CAECutsceneTrackManager::m_RequestedSettings.PlayingTrackID (Initialise stores -1)
    int m_nStartPosition; // +0x14
    int m_nRequestedTrackLengthMs;         // +0x18; name: Android CAECutsceneTrackManager::m_RequestedSettings.TrackLengthMs (Initialise stores 0)
    char m_bIsUserTrack;  // +0x1c
    char pad_1d[7];
    int m_nPlayingTrackId; // +0x24
    int m_nTrackPlayTime;  // +0x28
    int m_nTrackLengthMs;  // +0x2c
};
typedef char CAECutsceneTrackManager_size_check[sizeof(CAECutsceneTrackManager) == 0x30 || sizeof(void*) != 4 ? 1 : -1];
extern CAECutsceneTrackManager AECutsceneTrackManager; // 0x91e68c
