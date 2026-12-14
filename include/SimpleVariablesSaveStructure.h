#pragma once
#include "Vector.h"
#include <windows.h>

// Save block 0 ("SIMPLE_VARIABLES" in 0x5ec310's block names): built on the stack by the save and load
// code (0x5ece00, 0x5ed1d0), 0x138 bytes written to / read from the save file. Name from gta-reversed CSimpleVariablesSaveStructure (same size, same Construct/Extract pair by behaviour).
class CSimpleVariablesSaveStructure {
public:
    void Construct();           // 0x5ed5f0 fill from the game state
    void Extract(int* version); // 0x5ed920 apply to the game state

    int m_nVersionId;            // +0x0 version (0x5ec960) (gta-reversed, by use)
    char m_szSaveName[0x64];     // +0x4 GXT save name (gta-reversed, by use)
    unsigned char m_MissionPackGame; // +0x68 name: Android CSimpleVariablesSaveStructure::m_MissionPackGame
    char pad_69[3];
    int m_CurrLevel;           // +0x6c name: Android CSimpleVariablesSaveStructure::m_CurrLevel
    CVector m_CameraPosition;         // +0x70 name: Android CSimpleVariablesSaveStructure::m_CameraPosition
    int m_MillisecondsPerGameMinute;           // +0x7c name: Android CSimpleVariablesSaveStructure::m_MillisecondsPerGameMinute
    int m_nLastClockTick;           // +0x80 (gta-reversed, by use)
    unsigned char m_nGameMonth; // +0x84 (gta-reversed, by use)
    unsigned char m_nGameDays; // +0x85 (gta-reversed, by use)
    unsigned char m_nGameHours; // +0x86 (gta-reversed, by use)
    unsigned char m_nGameMinutes; // +0x87 (gta-reversed, by use)
    unsigned char m_nGameDayOfWeek; // +0x88 (gta-reversed, by use)
    unsigned char m_StoredGameClockMonths; // +0x89 name: Android CSimpleVariablesSaveStructure::m_StoredGameClockMonths
    unsigned char m_StoredGameClockDays; // +0x8a name: Android CSimpleVariablesSaveStructure::m_StoredGameClockDays
    unsigned char m_StoredGameClockHours; // +0x8b name: Android CSimpleVariablesSaveStructure::m_StoredGameClockHours
    unsigned char m_StoredGameClockMinutes; // +0x8c name: Android CSimpleVariablesSaveStructure::m_StoredGameClockMinutes
    unsigned char m_ClockStored; // +0x8d name: Android CSimpleVariablesSaveStructure::m_ClockStored
    short m_nPadMode;         // +0x8e (gta-reversed, by use)
    bool m_bHasPlayerCheated;          // +0x90 name: Android CSimpleVariablesSaveStructure::m_bHasPlayerCheated
    char pad_91[3];
    unsigned m_nTimeInMilliseconds; // +0x94 (gta-reversed, by use)
    float m_fTimeScale;    // +0x98 (gta-reversed, by use)
    float m_TimeStep;    // +0x9c name: Android CSimpleVariablesSaveStructure::m_TimeStep
    float m_TimeStepNonClipped;    // +0xa0 name: Android CSimpleVariablesSaveStructure::m_TimeStepNonClipped
    unsigned m_nFrameCounter; // +0xa4 (gta-reversed, by use)
    short m_OldWeatherType;    // +0xa8 name: Android CSimpleVariablesSaveStructure::m_OldWeatherType
    short m_NewWeatherType;    // +0xaa name: Android CSimpleVariablesSaveStructure::m_NewWeatherType
    short m_ForcedWeatherType;    // +0xac name: Android CSimpleVariablesSaveStructure::m_ForcedWeatherType
    char pad_ae[2];
    float m_InterpolationValue; // +0xb0 name: Android CSimpleVariablesSaveStructure::m_InterpolationValue
    int m_WeatherTypeInList;   // +0xb4 name: Android CSimpleVariablesSaveStructure::m_WeatherTypeInList
    float m_Rain; // +0xb8 name: Android CSimpleVariablesSaveStructure::m_Rain
    int m_CarZoom;   // +0xbc name: Android CSimpleVariablesSaveStructure::m_CarZoom
    int m_PedZoom;   // +0xc0 name: Android CSimpleVariablesSaveStructure::m_PedZoom
    int m_CurrArea;   // +0xc4 name: Android CSimpleVariablesSaveStructure::m_CurrArea
    bool m_InvertLook4Pad;  // +0xc8 name: Android CSimpleVariablesSaveStructure::m_InvertLook4Pad
    char pad_c9[3];
    int m_ExtraColour;  // +0xcc name: Android CSimpleVariablesSaveStructure::m_ExtraColour
    bool m_ExtraColourOn; // +0xd0 name: Android CSimpleVariablesSaveStructure::m_ExtraColourOn
    char pad_d1[3];
    float m_ExtraColourInter; // +0xd4 name: Android CSimpleVariablesSaveStructure::m_ExtraColourInter
    int m_ExtraColourWeatherType;   // +0xd8 name: Android CSimpleVariablesSaveStructure::m_ExtraColourWeatherType
    int m_WaterConfiguration;   // +0xdc name: Android CSimpleVariablesSaveStructure::m_WaterConfiguration
    char m_bLARiots;  // +0xe0 name: Android CSimpleVariablesSaveStructure::m_bLARiots
    char m_bLARiots_NoPoliceCars;  // +0xe1 name: Android CSimpleVariablesSaveStructure::m_bLARiots_NoPoliceCars
    char pad_e2[2];
    int m_MaximumWantedLevel;  // +0xe4 name: Android CSimpleVariablesSaveStructure::m_MaximumWantedLevel
    int m_nMaximumWantedLevel;  // +0xe8 name: Android CSimpleVariablesSaveStructure::m_nMaximumWantedLevel
    char m_frenchGame; // +0xec name: Android CSimpleVariablesSaveStructure::m_frenchGame
    char m_germanGame; // +0xed name: Android CSimpleVariablesSaveStructure::m_germanGame
    char m_nastyGame; // +0xee name: Android CSimpleVariablesSaveStructure::m_nastyGame
    char pad_ef;                     // +0xef
    unsigned int m_SavedRadioPosition[11]; // +0xf0 name: Android CSimpleVariablesSaveStructure::m_SavedRadioPosition (no use found on PC)
    unsigned char m_bCineyCamMessageDisplayed; // +0x11c name: Android CSimpleVariablesSaveStructure::m_bCineyCamMessageDisplayed
    char pad_11d;
    SYSTEMTIME m_systemTime; // +0x11e save time (read back by 0x636f30) (gta-reversed, by use)
    int m_waypoint_blip;        // +0x130 name: Android CSimpleVariablesSaveStructure::m_waypoint_blip
    char m_bHasDisplayedPlayerQuitEnterCarHelpText;       // +0x134 name: Android CSimpleVariablesSaveStructure::m_bHasDisplayedPlayerQuitEnterCarHelpText
    bool m_bTaxiNitroCheat;       // +0x135 name: Android CSimpleVariablesSaveStructure::m_bTaxiNitroCheat (cheat 91)
    bool m_bPimpCheat;       // +0x136 name: Android CSimpleVariablesSaveStructure::m_bPimpCheat (cheat 90)
    char pad_137;
};
typedef char CSimpleVariablesSaveStructure_size_check[sizeof(CSimpleVariablesSaveStructure) == 0x138 || sizeof(void*) != 4 ? 1 : -1];
