#pragma once
// Game-wide init/shutdown (names: CGame in the Android source, same call sequences).
class CGame {
public:
    static bool InitialiseEssentialsAfterRW(); // 0x5d7580 text, car FX / grass / building renderers, timer
    static bool Initialise(const char* dat); // 0x54b9e0 Init1, Init2, Init3 with the loading screens
    static bool Init1(const char* dat);      // 0x5dd000
    static bool Init2(const char* dat);      // 0x5d75c0
    static bool Init3(const char* dat);      // 0x5d7830 (dat not read)
    static void ReInitGameObjectVariables(); // 0x54ba50
    static void ShutDownForRestart();        // 0x54c3a0
    static void InitialiseWhenRestarting();  // 0x54c4d0 (FELD_WR / FES_LOC / FED_LFL load messages)
    static bool Shutdown();                  // 0x54c7c0
};
