#pragma once

// declared for the units that call them (tools/declhome.py --move)
extern float gHelpBoxWidth;                      // 0x9409e8
extern float gHelpYOff;                    // 0x9409ec
extern int gDrawCrossHair;                        // 0xabbe14
extern char gDisplayHud;                       // 0xabbe20
extern float gOddJob2OffTimer;            // 0xc354c8
extern float gBigMessageAlpha0; // 0xc354d4 (alpha)
extern float gBigMessageAlpha1; // 0xc354d8 (alpha)
extern float gBigMessageAlpha2; // 0xc354dc (text alpha)
extern float gBigMessageX0; // 0xc354f0 (slide position)
extern float gBigMessageX1; // 0xc354f4 (slide position)
extern unsigned gBreathBarDueTime; // 0xc3552c (last time the breath bar was due)
extern int gWeaponFadeTimer;                                           // 0xc35538
extern int gWeaponTimer;                                           // 0xc3553c
extern int gLastWeapon;                                           // 0xc35540 (the weapon type shown)
extern int gDisplayScoreFadeTimer;                                           // 0xc35558
extern int gDisplayScoreTimer;                                           // 0xc3555c
extern int gLastDisplayScore;                                           // 0xc35560 (the money shown)
extern int gEnergyLostFadeTimer;                                           // 0xc35568
extern int gEnergyLostTimer;                                           // 0xc3556c
extern int gLastTimeEnergyLost;                                           // 0xc35570 (the value shown)
extern int gVehNameState;         // 0xc35578
extern int gVehNameFade;          // 0xc3557c
extern int gVehNameTime;          // 0xc35580
extern int gHelpFade;             // 0xc355a0
extern int gHelpTime;             // 0xc355a4
extern int gZoneState;              // 0xc35a58
extern int gZoneNameTimer;              // 0xc35a60
extern short gOddJob2On;            // 0xc36304
extern char gSubtitleDrawnInCutscene; // 0xc36324 (the subtitle was drawn in a cutscene)
extern short gClockFlashFrames;
extern unsigned char gClockShownLastFrame;
extern const char* gLastVehicleName;
extern int gLastWanted;
extern const char* gLastZoneName;
extern short gOddJob2Timer;
extern float gOddJob2XOffset;
extern char gStarsShown;
extern int gWantedFadeTimer;
extern int gWantedState;
extern int gWantedTimer;
extern int gEnergyLostState;                                           // 0xc35564 health/armour/breath
extern int gDisplayScoreState;                                           // 0xc35554 money
extern int gWeaponState;                                           // 0xc35534 weapon
