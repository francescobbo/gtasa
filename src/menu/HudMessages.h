#pragma once

class CHud {
public:
    static bool m_Wants_To_Draw_Hud; // 0xc3552a
    static const char* m_pZoneName; // 0xc35a64 the zone name being shown (Android CHud::m_pZoneName)
    static int m_ZoneFadeTimer; // 0xc35a5c fade (0..1000) (Android CHud::m_ZoneFadeTimer)
    static char bDrawingVitalStats; // 0xc36302 the vital stats window replaces the radar (Android CHud::bDrawingVitalStats)
};

// a help box text (not during cutscenes and similar): unless the same permanent text is up, the box restarts with it
void SetHelpMessage(const char* text, char quick, bool permanent, bool addToBrief); // 0x594cb0
void SetBigMessage(char* text, unsigned short slot);                               // 0x5950f0

// names from Android CHud (GetRidOfAllHudMessages, GetYPosBasedOnHealth, SetZoneName, SetHelpMessageStatUpdate, SetVehicleName, ResetWastedText)
void GetRidOfAllHudMessages(bool keep);                                                        // 0x594b00
char IsHelpMessageActive();                                                                 // 0x594c10 (gHelpState != 0)
float GetYPosBasedOnHealth(unsigned char player, float y, char rows);                          // 0x594c20
void SetZoneName(const char* name, int force);                                                 // 0x594c80
void SetHelpMessageStatUpdate(char increment, short statId, float value, float maxValue);      // 0x594e20
void SetHelpMessageWithNumber(const char* text, int number, unsigned char quick, char permanent); // 0x594f60
void SetVehicleName(const char* name);                                                         // 0x595080
void SetHudMessage(const char* text);                                                          // 0x595090
void ResetWastedText();                                                                        // 0x5951b0
void ShutdownHud();                                                                            // 0x5948b0
void ReInitialiseHud();                                                                        // 0x5948e0

// the player info widgets drawn by DrawPlayerInfo (HudMessages.cpp)
class CPed;
void DrawArmourBar(int player, int x, int y);              // 0x5951d0
void DrawBreathBar(int player, int x, int y);              // 0x5952f0
void DrawHealthBar(int player, int x, int y);              // 0x595410
void DrawWeaponAmmo(CPed* ped, int x, int y, float alpha); // 0x595580
void DrawFecTskBox();                                      // 0x596520 the "FEC_TSK" box at the bottom left
void DrawVitalStats();                                     // 0x595890 Android CHud::DrawVitalStats

// declared for the units that call them (tools/declhome.py --move)
extern char gBigMessagePrev[0x380]; // 0xc35a68 (parallel to 0xc35de8: 7 slots of 0x80)
