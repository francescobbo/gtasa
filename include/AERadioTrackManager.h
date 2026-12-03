#pragma once
// Radio manager layout: reference-project names, corroborated against v3.0 accesses.
struct tRadioSettings {
    int TrackQueue[5]; // +0x0
    int CurrTrackID; // +0x14
    int PrevTrackID; // +0x18
    int PlayTime; // +0x1c
    int TrackLengthMs; // +0x20
    unsigned char TrackFlags; // +0x24
    char StationID; // +0x25
    char BassSetting; // +0x26
    char pad_27;
    float BassGain; // +0x28
    char TrackTypes[5]; // +0x2c
    char CurrTrackType; // +0x31
    char PrevTrackType; // +0x32
    char TrackIndices[5]; // +0x33
    char CurrTrackIdx; // +0x38
    char PrevTrackIdx; // +0x39
    char pad_3a[2];
};
typedef char tRadioSettings_size_check[sizeof(tRadioSettings) == 0x3c ? 1 : -1];
struct tRadioState {
    int Elapsed[3]; // +0x0
    int TimeInPauseModeInMs; // +0xc
    int TimeInMs; // +0x10
    int TrackPlayTime; // +0x14
    int TrackQueue[3]; // +0x18
    char TrackTypes[3]; // +0x24
    char GameClockDays; // +0x27
    char GameClockHours; // +0x28
    char pad_29[3];
};
typedef char tRadioState_size_check[sizeof(tRadioState) == 0x2c ? 1 : -1];

class CAERadioTrackManager {
public:
    void StartRadioWithSettings(char* req); // 0x4f6df0  (from AudioEngine.cpp)
    bool IsRadioOn();             // 0x4f3830  (from AudioEngine.cpp)
    char GetCurrentRadioStationID();             // 0x4f38d0: current radio station  (from AudioEngine.cpp)
    void StopRadio(char* req, char force); // 0x4f4ec0  (from AudioEngine.cpp)
    void Service(int t);        // 0x4f72e0  (from AudioEngine.cpp)
    void InitialiseRadioStationID(char a0); // 0x4f3810
    void GetRadioStationNameKey(char station, char* key); // 0x4f3860
    bool IsVehicleRadioActive();             // 0x4f4ea0 a retune request is pending
    void ResetStatistics(); // 0x4f36d0  (from AudioEngine.cpp)
    void SetBassSetting(char, float); // 0x4f37c0  (from AudioEngine.cpp)
    char HasRadioRetuneJustStarted(); // 0x4f3850  (from AudioEngine.cpp)
    int* GetRadioStationListenTimes(); // 0x4f38c0  (from AudioEngine.cpp)
    void DisplayRadioStationName(); // 0x4f5510  (from AudioEngine.cpp)
    void Reset();                     // 0x4f33b0  (from AudioEngine.cpp)
    char* GetRadioStationName(char station); // 0x4f54d0  (from AudioEngine.cpp)
    void StartRadio(char station, char a, float c, int d); // 0x4f6c60  (from AudioEngine.cpp)
    bool Initialise_5d40f0(int channel); // 0x5d40f0
    void SetBassEnhanceOnOff(char v); // 0x4f5470  (from AERadioTrackManager.cpp)
    int Func_4f3260(); // 0x4f3260  (from AERadioTrackManager.cpp)
    void RetuneRadio(char station); // 0x4f3760 a scripted station change (+0x7c), or pending while paused (+0x78)  (from AERadioTrackManager.cpp)
    void SetRadioAutoRetuneOnOff(char a0); // 0x4f37b0  (from AERadioTrackManager.cpp)
    void Func_4f38f0(); // 0x4f38f0  (from AERadioTrackManager.cpp)
    char Func_4f4300();                        // 0x4f4300 (station 11's pick)  (from AERadioTrackManager.cpp)
    int Func_4f4970(char station);             // 0x4f4970 a random music track (not in the recent history)  (from AERadioTrackManager.cpp)
    int ChooseAdvertIndex(int a); // 0x4f4a60  (from AERadioTrackManager.cpp)
    int ChooseDJBanterIndexFromList(char station, int* table); // 0x4f4c00 a track from the station's range in table  (from AERadioTrackManager.cpp)
    void AddMusicTrackIndexToHistory(char station, char id); // 0x4f4d00  (from AERadioTrackManager.cpp)
    void AddIdentIndexToHistory(char station, int track); // 0x4f4d60  (from AERadioTrackManager.cpp)
    void AddAdvertIndexToHistory(char station, int track); // 0x4f4df0  (from AERadioTrackManager.cpp)
    void AddDJBanterIndexToHistory(char station, int track); // 0x4f4e40  (from AERadioTrackManager.cpp)
    void UpdateRadioVolumes(); // 0x4f56e0  (from AERadioTrackManager.cpp)
    char Func_4f5930(char station);            // 0x4f5930 a DJ / ident set index  (from AERadioTrackManager.cpp)
    int ChooseDJBanterIndex(char station);             // 0x4f59f0 an advert / news / special track  (from AERadioTrackManager.cpp)
    void CheckForPause(); // 0x4f5cc0  (from AERadioTrackManager.cpp)
    void StartTrackPlayback_4f5d70(); // 0x4f5d70  (from AERadioTrackManager.cpp)
    bool QueueUpTracksForStation(char station, char* n, char kind, int* list); // 0x4f5da0 adds tracks of a kind to the queue  (from AERadioTrackManager.cpp)
    void CheckForTrackConcatenation(); // 0x4f60e0  (from AERadioTrackManager.cpp)
    bool TrackRadioStation(char station, int a); // 0x4f6470  (from AERadioTrackManager.cpp)
    void ChooseTracksForStation(char station); // 0x4f6a00  (from AERadioTrackManager.cpp)
    void CheckForMissionStatsChanges(); // 0x4f6f30  (from AERadioTrackManager.cpp)
    void CheckForStationRetune(); // 0x4f71b0  (from AERadioTrackManager.cpp)
    void Func_4f7890(short a0); // 0x4f7890  (from AERadioTrackManager.cpp)
    char m_IsInitialised; // +0x0
    char m_DisplayStationName; // +0x1
    char m_Prev; // +0x2
    char m_EnabledInPauseMode; // +0x3
    char m_BassEnhance; // +0x4
    char m_PauseMode; // +0x5
    char m_RetuneJustStarted; // +0x6
    char m_RadioAutoSelect; // +0x7
    unsigned char m_TracksInARow[14]; // +0x8
    unsigned char m_SavedGameClockDays; // +0x16
    unsigned char m_SavedGameClockHours; // +0x17
    union {
        int m_ListenTimes[14]; // +0x18
        short m_ListenTimeWords[28]; // legacy halfword access in IsRadioOn
    };
    unsigned m_TimeRadioStationRetuned; // +0x50
    unsigned m_TimeToDisplayRadioName; // +0x54
    unsigned m_SavedTimeMs; // +0x58
    union {
        unsigned m_RetuneStartedTime; // +0x5c
        struct { short field_5c; short field_5e; }; // legacy halfword accesses
    };
    unsigned m_PlayBeginTime; // +0x60
    int m_HwClientHandle; // +0x64
    int m_Mode; // +0x68
    int m_StationsListed; // +0x6c
    int m_StationsListDown; // +0x70
    int m_SavedRadioStationId; // +0x74
    int m_RadioStationMenuRequest; // +0x78
    int m_RadioStationScriptRequest; // +0x7c
    float m_RadioDuckedVolume; // +0x80
    float m_RadioDuckFadeRate; // +0x84
    tRadioSettings m_RequestedSettings; // +0x88
    tRadioSettings m_ActiveSettings; // +0xc4
    tRadioState m_RadioStates[14]; // +0x100
    unsigned char m_UserTrackPlayMode; // +0x368 (v3.0 getter/store)
    char pad_369[7];
};
typedef char CAERadioTrackManager_size_check[sizeof(CAERadioTrackManager) == 0x370 ? 1 : -1];
extern CAERadioTrackManager AERadioTrackManager; // 0x93b9e0
