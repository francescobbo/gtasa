#pragma once
// The HUD drawing routines of MenuPages.cpp
// and the HUD state they read that is defined in other units.
#include "Sprite2d.h"

class CPed;

// DRAW_FADE_STATE: the fading HUD items of CHud::DrawFadeState
enum DRAW_FADE_STATE {
    DS_WANTED,
    DS_ENERGY_LOST,
    DS_DISPLAY_SCORE,
    DS_WEAPON,
};

void DrawHud();                                            // 0x59c440
void DrawAfterFade();                                      // 0x599b80
float DrawFadeState(DRAW_FADE_STATE flag, int change);               // 0x599c70
void DrawWeaponIcon(CPed* ped, int x, int y, float alpha); // 0x599ee0
void DrawRadar();                                          // 0x5966f0
void DrawAreaName();                                       // 0x596e00
void DrawVehicleName();                                    // 0x597240
void DrawMissionTimers();                                  // 0x597560
void DrawHelpText();                                       // 0x597b40
void DrawScriptText(int beforeFade);                       // 0x5985a0
void DrawSubtitles();                                      // 0x598790
void DrawSuccessFailedMessage();                           // 0x598c10
void DrawBustedWastedMessage();                            // 0x599020
void DrawOddJobMessage(int beforeFade);                    // 0x5992a0
void DrawMissionTitle();                                   // 0x5998d0
void DrawWanted();                                         // 0x59a0f0
void DrawCrossHairs();                                     // 0x59a7f0
void DrawPlayerInfo();                                     // 0x59b2f0

// HUD state defined in other units
extern char gMsg[8];                  // 0x9e3aa4
extern int gHelpState;                // 0xc3559c 0 off, 1 shown, 2 fade in, 3 fade out, 4 fade to the next
extern float gHelpLines;              // 0xc3558c (lines + 3: seconds to show)
extern float gHelpMessageStatValue;   // 0xc35590
extern unsigned char gCounterOnLastFrame[4];
extern int gHudDrawClock;
extern short gFlashItem;              // 0xc36300 (the HUD item flashing: 3 armour, 4 health)
extern CSprite2d gFistSprite[6];      // 0xc3630c
extern char gPlayerIsOffTheMap;       // 0xabbe24
extern char gTakePhoto;               // 0xd16229
extern char gDrawSubtitlesBeforeFade; // 0xabb8eb
extern int gEntryExitState;           // 0x9e22a4
extern char gUseMessageFormatting;    // 0xabbe37 (script-set subtitle position)
extern char gDrawOddJobTitleBeforeFade; // 0xabb8f6 (which pass draws the style 3 text)
void DrawScriptSprites(char beforeFade); // 0x469980 (script rectangles / sprites of this pass)
