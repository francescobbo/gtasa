#pragma once
#include "Vector.h"
#include <windows.h>

// Save block 0 ("SIMPLE_VARIABLES" in 0x5ec310's block names): built on the stack by the save and load
// code (0x5ece00, 0x5ed1d0), 0x138 bytes written to / read from the save file.
class CSimpleVariablesSaveStructure {
public:
    void Construct();           // 0x5ed5f0 fill from the game state
    void Extract(int* version); // 0x5ed920 apply to the game state

    int m_nVersionId;  // +0x0 version (0x5ec960)
    char m_szSaveName[0x64];  // +0x4 GXT save name
    unsigned char m_MissionPackGame; // +0x68
    char pad_69[3];
    int m_CurrLevel;  // +0x6c
    CVector m_CameraPosition;  // +0x70
    int m_MillisecondsPerGameMinute;  // +0x7c
    int m_nLastClockTick;  // +0x80
    unsigned char m_nGameMonth; // +0x84
    unsigned char m_nGameDays; // +0x85
    unsigned char m_nGameHours; // +0x86
    unsigned char m_nGameMinutes; // +0x87
    unsigned char m_nGameDayOfWeek; // +0x88
    unsigned char m_StoredGameClockMonths; // +0x89
    unsigned char m_StoredGameClockDays; // +0x8a
    unsigned char m_StoredGameClockHours; // +0x8b
    unsigned char m_StoredGameClockMinutes; // +0x8c
    unsigned char m_ClockStored; // +0x8d
    short m_nPadMode;  // +0x8e
    bool m_bHasPlayerCheated;  // +0x90
    char pad_91[3];
    unsigned m_nTimeInMilliseconds; // +0x94
    float m_fTimeScale;  // +0x98
    float m_TimeStep;  // +0x9c
    float m_TimeStepNonClipped;  // +0xa0
    unsigned m_nFrameCounter; // +0xa4
    short m_OldWeatherType;  // +0xa8
    short m_NewWeatherType;  // +0xaa
    short m_ForcedWeatherType;  // +0xac
    char pad_ae[2];
    float m_InterpolationValue; // +0xb0
    int m_WeatherTypeInList;  // +0xb4
    float m_Rain; // +0xb8
    int m_CarZoom;  // +0xbc
    int m_PedZoom;  // +0xc0
    int m_CurrArea;  // +0xc4
    bool m_InvertLook4Pad;  // +0xc8
    char pad_c9[3];
    int m_ExtraColour;  // +0xcc
    bool m_ExtraColourOn; // +0xd0
    char pad_d1[3];
    float m_ExtraColourInter; // +0xd4
    int m_ExtraColourWeatherType;  // +0xd8
    int m_WaterConfiguration;  // +0xdc
    char m_bLARiots;  // +0xe0
    char m_bLARiots_NoPoliceCars;  // +0xe1
    char pad_e2[2];
    int m_MaximumWantedLevel;  // +0xe4
    int m_nMaximumWantedLevel;  // +0xe8
    char m_frenchGame; // +0xec
    char m_germanGame; // +0xed
    char m_nastyGame; // +0xee
    char pad_ef;                     // +0xef
    unsigned int m_SavedRadioPosition[11]; // +0xf0 (no use found on PC)
    unsigned char m_bCineyCamMessageDisplayed; // +0x11c
    char pad_11d;
    SYSTEMTIME m_systemTime; // +0x11e save time (read back by 0x636f30)
    int m_waypoint_blip;  // +0x130
    char m_bHasDisplayedPlayerQuitEnterCarHelpText;  // +0x134
    bool m_bTaxiNitroCheat;  // +0x135 (cheat 91)
    bool m_bPimpCheat;  // +0x136 (cheat 90)
    char pad_137;
};
typedef char CSimpleVariablesSaveStructure_size_check[sizeof(CSimpleVariablesSaveStructure) == 0x138 || sizeof(void*) != 4 ? 1 : -1];
