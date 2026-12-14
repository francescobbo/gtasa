#pragma once
#include "DataGlobals.h"
// Shared declarations used by audio. Game and SDK objects retain their external ownership;
// speech state storage is defined in AEPedSpeechAudioEntity.cpp. Scalar signed views stay explicit at use sites.
#include <windows.h>

#include "Camera.h"
#include "BaseModelInfo.h"
#include "Timer.h"
#include "Zone.h"
class CAESmoothFadeThread;
class CBaseModelInfo;
class CCamera;
class CEntity;
class CMatrix;
class CSurfaceInfos;
struct CVector;

extern int gNumRequests;                         // 0x95c89c
extern char gReplayMode;                         // 0xabaa48
extern unsigned gLastMissionPassedTime;                        // 0xabf018
extern char gCutsceneRunning;                            // 0xbd6f3d
extern CAESmoothFadeThread gVolumeFader;         // 0xbd7f78
extern LARGE_INTEGER gAudioPerformanceFrequency; // 0xbd8798
extern unsigned __int64 gAudioStartTimeMs;       // 0xbd87a0
extern float gLogLookup[50][2];                         // 0xbd87a8 (ratio, dB)
extern char gFireSpeedIndex_bf0968;              // 0xbf0968
extern int gAmbientGunShots;                        // 0xbf0980
extern int gAmbientGunWeapon;                         // 0xbf0984
extern int gAmbientGunDelay;                        // 0xbf0988
extern int gAmbienceState;                        // 0xbf098c
extern float gPlayerBicyclePreviousCrankAngle;   // 0xbfb074
extern float gWindAddB_bfb088;                   // 0xbfb088
extern CEntity* gWindHitB_bfb08c;                // 0xbfb08c
extern float gWindAddA_bfb090;                   // 0xbfb090
extern CEntity* gWindHitA_bfb094;                // 0xbfb094
extern unsigned char gClockHours;                // 0xbfd4c7
extern unsigned char gClockDay;                  // 0xbfd4c8
extern unsigned char gClockMonth;                // 0xbfd4c9
extern char gWorkDir[128];                       // 0xbfed40
extern CSurfaceInfos gSurfaceInfos;              // 0xc0c750
extern float gTimeScale;                         // 0xc0fd58
extern unsigned char gPlayerIndex;               // 0xc100bc
extern int gScreenW;                             // 0xca3db0
extern int gScreenH;                             // 0xca3db4
extern unsigned gLightningFlashLength;           // 0xd0d018
extern float gWind_d0d03c;                       // 0xd0d03c
extern float gSandstorm;                           // 0xd0d044
extern float gLowFog;                            // 0xd0d04c
extern short gWeatherRegion;                     // 0xd0d064
extern float gRain;                           // 0xd0d074
extern float gUnderWaterness;                    // 0xd0d07c
