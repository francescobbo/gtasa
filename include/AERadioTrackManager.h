#pragma once
// CAERadioTrackManager: shared class of the units' copies CRadio_5140, CRadio_5141 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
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
    bool Initialise_5d40f0(int channel); // 0x93b9e0  (from unit_5d4090.cpp)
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
    char field_0; // +0x0
    char pad_1[0x3];
    char field_4; // +0x4
    char pad_5[0x1];
    char field_6; // +0x6
    char field_7; // +0x7
    char pad_8[0x10];
    int field_18; // +0x18
    char pad_1c[0x12];
    short field_2e; // +0x2e
    char pad_30[0x2c];
    short field_5c; // +0x5c
    short field_5e; // +0x5e
    char pad_60[0x4];
    unsigned short field_64; // +0x64
    char pad_66[0x2];
    int field_68; // +0x68
    int field_6c; // +0x6c
    int field_70; // +0x70
    char pad_74[0x39];
    char field_ad; // +0xad
    char field_ae; // +0xae
    char pad_af[0x1];
    float field_b0; // +0xb0
    char pad_b4[0x35];
    char field_e9; // +0xe9
    char field_ea; // +0xea
    char pad_eb[0x1];
    float field_ec; // +0xec
    char pad_f0[0x370 - 0xf0]; // size 0x370 as gta-reversed's
};
typedef char CAERadioTrackManager_size_check[sizeof(CAERadioTrackManager) == 0x370 ? 1 : -1];
extern CAERadioTrackManager AERadioTrackManager; // 0x93b9e0
