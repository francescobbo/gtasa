#pragma once

// declared for the units that call them (tools/declhome.py --move)
struct tSpriteNameMask;
extern int gGameTxdSlot;             // 0xbffbb8
extern char gVersionString[0x40]; // 0xbffee0
extern unsigned char gTimeCycDirectionalMult[8][23]; // 0xc0d1e8
extern unsigned char gTimeCycWaterFogAlpha[8][23]; // 0xc0d2a0
extern unsigned char gTimeCycHighLightMinIntensity[8][23]; // 0xc0d358
extern unsigned char gTimeCycCloudAlpha[8][23]; // 0xc0d410
extern unsigned char gTimeCycPostFx2Alpha[8][23]; // 0xc0d4c8
extern unsigned char gTimeCycPostFx2Blue[8][23]; // 0xc0d580
extern unsigned char gTimeCycPostFx2Green[8][23]; // 0xc0d638
extern unsigned char gTimeCycPostFx2Red[8][23]; // 0xc0d6f0
extern unsigned char gTimeCycPostFx1Alpha[8][23]; // 0xc0d7a8
extern unsigned char gTimeCycPostFx1Blue[8][23]; // 0xc0d860
extern unsigned char gTimeCycPostFx1Green[8][23]; // 0xc0d918
extern unsigned char gTimeCycPostFx1Red[8][23]; // 0xc0d9d0
extern unsigned char gTimeCycWaterAlpha[8][23]; // 0xc0da88
extern unsigned char gTimeCycWaterBlue[8][23]; // 0xc0db40
extern unsigned char gTimeCycWaterGreen[8][23]; // 0xc0dbf8
extern unsigned char gTimeCycWaterRed[8][23]; // 0xc0dcb0
extern unsigned char gTimeCycFluffyCloudsBottomBlue[8][23]; // 0xc0dd68
extern unsigned char gTimeCycFluffyCloudsBottomGreen[8][23]; // 0xc0de20
extern unsigned char gTimeCycFluffyCloudsBottomRed[8][23]; // 0xc0ded8
extern unsigned char gTimeCycLowCloudsBlue[8][23]; // 0xc0df90
extern unsigned char gTimeCycLowCloudsGreen[8][23]; // 0xc0e048
extern unsigned char gTimeCycLowCloudsRed[8][23]; // 0xc0e100
extern unsigned char gTimeCycLightsOnGroundBrightness[8][23]; // 0xc0e1b8
extern short gTimeCycFogStart[8][23];         // 0xc0e270
extern short gTimeCycFarClip[8][23];         // 0xc0e3e0
extern unsigned char gTimeCycPoleShadowStrength[8][23]; // 0xc0e550
extern unsigned char gTimeCycLightShadowStrength[8][23]; // 0xc0e608
extern unsigned char gTimeCycShadowStrength[8][23]; // 0xc0e6c0
extern signed char gTimeCycSpriteBrightness[8][23];   // 0xc0e778
extern signed char gTimeCycSpriteSize[8][23];   // 0xc0e830
extern signed char gTimeCycSunSize[8][23];   // 0xc0e8e8
extern unsigned char gTimeCycSunCoronaBlue[8][23]; // 0xc0e9a0
extern unsigned char gTimeCycSunCoronaGreen[8][23]; // 0xc0ea58
extern unsigned char gTimeCycSunCoronaRed[8][23]; // 0xc0eb10
extern unsigned char gTimeCycSunCoreBlue[8][23]; // 0xc0ebc8
extern unsigned char gTimeCycSunCoreGreen[8][23]; // 0xc0ec80
extern unsigned char gTimeCycSunCoreRed[8][23]; // 0xc0ed38
extern unsigned char gTimeCycSkyBottomBlue[8][23]; // 0xc0edf0
extern unsigned char gTimeCycSkyBottomGreen[8][23]; // 0xc0eea8
extern unsigned char gTimeCycSkyBottomRed[8][23]; // 0xc0ef60
extern unsigned char gSkyTopBlue[8][23]; // 0xc0f018
extern unsigned char gTimeCycSkyTopGreen[8][23]; // 0xc0f0d0
extern unsigned char gTimeCyc[8][23];        // 0xc0f188
extern unsigned char gTimeCycAmbientBlueObj[8][23]; // 0xc0f240
extern unsigned char gTimeCycAmbientGreenObj[8][23]; // 0xc0f2f8
extern unsigned char gTimeCycAmbientRedObj[8][23]; // 0xc0f3b0
extern unsigned char gTimeCycAmbientBlue[8][23]; // 0xc0f468
extern unsigned char gTimeCycAmbientGreen[8][23]; // 0xc0f520
extern unsigned char gTimeCycAmbientRed[8][23]; // 0xc0f5d8
extern CVector gTimeCycVec;                                      // 0xc0f74c
void CheckVersion();                                                    // 0x5d7490
RpWorld* CreateSceneLights(RpWorld* world);                                   // 0x5d7950
void Func_5d7540();                                                     // 0x5d7540
void Func_5d9dd0(); // 0x5d9dd0
void Func_5d9f00(); // 0x5d9f00
void Func_5da210(); // 0x5da210
bool Func_5dac70();        // 0x5dac70
void Func_5dc450();             // 0x5dc450
bool InitialiseCoreDataAfterRW();                                               // 0x5dd290
void InitialisePedStats();      // 0x5dd1c0
void InitialisePopCycle();                        // 0x5d95f0
void InitialiseTempColModels(); // 0x5d7d50 (above)
void InitialiseTimeCycle(int);                                                                                                                                                       // 0x5d8f70
bool LoadFonts(bool force);                                             // 0x5d7ad0
void LoadHudTextures();                                                 // 0x5d7ce0
void LoadPedStats(); // 0x5d8d50
void LoadWeaponData();                // 0x5dbd50
short MeleeAnimId_5da9c0(int v);                        // 0x5da9c0
char MeleeHitLevel_5da970(const char* s);               // 0x5da970
extern char gVehicleNames[2940]; // 0x94a7d0: 210 handling ids of 0xe chars ("LANDSTAL", ...)

// declared for the units that call them (tools/declhome.py --move)
struct tSpriteNameMask;
extern tSpriteNameMask gHudSpriteNames[6]; // 0x943f4c
int Initialise3D(HWND arg);                               // 0x5dca20
