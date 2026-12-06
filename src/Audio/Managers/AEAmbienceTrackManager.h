#pragma once
// gta-reversed's CAEAmbienceTrackManager: the ambience (background) tracks (the object at 0x91c21c).
// Methods as the units use them; fields not known yet (size 0x2c as gta-reversed's).
class CAEAmbienceTrackManager {
public:
    bool Initialise(int channel);                    // 0x5d4460
    void StartTrackPlayback();                       // 0x4e0f80
    void CheckForPause();                            // 0x4e0fd0
    void UpdateAmbienceTrackAndVolume();             // 0x4e1040
    void PlaySpecialMissionAmbienceTrack(int event); // 0x4e0f30
    void Reset();                                    // 0x4e0e80  (from AudioEngine.cpp)
    void StopAmbienceTrack();                        // 0x4e0ea0  (from AudioEngine.cpp)
    char IsAmbienceTrackActive();                    // 0x4e0ed0  (from AudioEngine.cpp)
    bool HasRadioStation();                          // 0x4e0f20  (from AudioEngine.cpp)
    void StopSpecialMissionAmbienceTrack();          // 0x4e0f40  (from AudioEngine.cpp)
    void Service(int a);                             // 0x4e1900  (from AudioEngine.cpp)
    bool m_OverrideRadio;                            // +0x0 (gta-reversed name)
    char m_LastAmbienceOverrodeRadio;                // +0x1
    char m_StartAmbienceAtBeginning;                 // +0x2
    signed char m_AmbienceRadioStation;              // +0x3
    int m_HwClientHandle;                            // +0x4
    int m_AmbienceStatus;                            // +0x8
    int m_SpecialMissionAmbienceTrackID;             // +0xc
    int m_PrevAmbiencePlayTimeMs;                    // +0x10
    int m_PrevAmbienceStopTimeMs;                    // +0x14
    float m_Volume;                                  // +0x18
    float m_FreqFactor;                              // +0x1c
    struct tAmbienceSettings {
        int TrackID;
        int PlayingTrackID;
        char TrackFlags;
        char pad_9[3];
    } m_RequestedSettings; // +0x20
};
typedef char CAEAmbienceTrackManager_size_check[sizeof(CAEAmbienceTrackManager) == 0x2c || sizeof(void*) != 4 ? 1 : -1];
extern CAEAmbienceTrackManager AEAmbienceTrackManager; // 0x91c21c
