#pragma once
// gta-reversed's CAECutsceneTrackManager: plays cutscene / mission tracks (the object at 0x91e68c).
// Methods as the units use them; fields not known yet (size 0x30 as gta-reversed's).
class CAECutsceneTrackManager {
public:
    void PlayPreloadedCutsceneTrack(); // 0x4e66e0 (sets its word +0 to 1)  (from AudioEngine.cpp)
    bool IsCutsceneTrackActive(); // 0x4e6720  (from AudioEngine.cpp)
    char GetCutsceneTrackStatus(); // 0x4e6730 (the cutscene track state, 0-4)  (from AudioEngine.cpp)
    void PauseTrack(unsigned char a); // 0x4e6770  (from AudioEngine.cpp)
    void StopCutsceneTrack(); // 0x4e66f0  (from AudioEngine.cpp)
    void Service(int t); // 0x4e6820  (from AudioEngine.cpp)
    void PreloadCutsceneTrack(int a, int b); // 0x4e6950  (from AudioEngine.cpp)
    void PreloadBeatTrack(int a, int b); // 0x4e6af0  (from AudioEngine.cpp)
    char pad_0[0x30];
};
typedef char CAECutsceneTrackManager_size_check[sizeof(CAECutsceneTrackManager) == 0x30 ? 1 : -1];
extern CAECutsceneTrackManager AECutsceneTrackManager; // 0x91e68c
