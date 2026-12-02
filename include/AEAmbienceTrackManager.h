#pragma once
// gta-reversed's CAEAmbienceTrackManager: the ambience (background) tracks (the object at 0x91c21c).
// Methods as the units use them; fields not known yet (size 0x2c as gta-reversed's).
class CAEAmbienceTrackManager {
public:
    void PlaySpecialMissionAmbienceTrack(int event); // 0x4e0f30
    void Reset(); // 0x4e0e80  (from AudioEngine.cpp)
    void StopAmbienceTrack(); // 0x4e0ea0  (from AudioEngine.cpp)
    char IsAmbienceTrackActive(); // 0x4e0ed0  (from AudioEngine.cpp)
    bool HasRadioStation(); // 0x4e0f20  (from AudioEngine.cpp)
    void ResetAndInit_4e0f40(); // 0x4e0f40  (from AudioEngine.cpp)
    void Service(int a); // 0x4e1900  (from AudioEngine.cpp)
    bool m_OverrideRadio; // +0x0 (gta-reversed name)
    char pad_1[0x2c - 1];
};
typedef char CAEAmbienceTrackManager_size_check[sizeof(CAEAmbienceTrackManager) == 0x2c ? 1 : -1];
extern CAEAmbienceTrackManager AEAmbienceTrackManager; // 0x91c21c
