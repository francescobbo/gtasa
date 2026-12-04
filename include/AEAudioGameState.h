#pragma once
// Shared declarations used by audio. Game and SDK objects retain their external ownership;
// speech state storage is defined in AEPedSpeechAudioEntity.cpp. Scalar signed views stay explicit at use sites.
#include <windows.h>

#include "Camera.h"
class CAESmoothFadeThread;
class CBaseModelInfo;
class CCamera;
class CEntity;
class CMatrix;
class CSurfaceInfos;
struct CVector;

extern int gNumRequests;                         // 0x95c89c
extern char g_9e2307;                            // 0x9e2307
extern char gReplayMode;                         // 0xabaa48
extern unsigned g_abf018;                        // 0xabf018
extern CBaseModelInfo* gModelInfos[];            // 0xb12818
extern char g_bd6f3d;                            // 0xbd6f3d
extern CAESmoothFadeThread gVolumeFader;         // 0xbd7f78
extern LARGE_INTEGER gAudioPerformanceFrequency; // 0xbd8798
extern unsigned __int64 gAudioStartTimeMs;       // 0xbd87a0
extern float g_bd87a8;                           // 0xbd87a8
extern float g_bd87ac;                           // 0xbd87ac
extern float g_bd87b0;                           // 0xbd87b0
extern float g_bd87b4;                           // 0xbd87b4
extern float g_bd87b8[48][2];                    // 0xbd87b8
extern char gFireSpeedIndex_bf0968;              // 0xbf0968
extern int gCount_bf0980;                        // 0xbf0980
extern int gType_bf0984;                         // 0xbf0984
extern int gDelay_bf0988;                        // 0xbf0988
extern int gState_bf098c;                        // 0xbf098c
extern int gUserTrackState;                      // 0xbfaf44
extern unsigned short gUserTrackCount;           // 0xbfaf4e
extern float gPlayerBicyclePreviousCrankAngle;   // 0xbfb074
extern float gWindAddB_bfb088;                   // 0xbfb088
extern CEntity* gWindHitB_bfb08c;                // 0xbfb08c
extern float gWindAddA_bfb090;                   // 0xbfb090
extern CEntity* gWindHitA_bfb094;                // 0xbfb094
extern CCamera gAudioCamera;                     // 0xbfc448
extern CVector gCamPos;                          // 0xbfc44c
extern char gCameraWideScreenOn;                 // 0xbfc485
extern unsigned char gActiveCam;                 // 0xbfc4a1
extern float g_bfc52c;                           // 0xbfc52c
extern float gWavyWaterLevel;                    // 0xbfc530
extern float gCameraAverageSpeed;                // 0xbfc56c
extern char gCams[];                             // 0xbfc5c8
extern CMatrix gAudioCameraMatrix;               // 0xbfcdbc
extern unsigned char gClockHours;                // 0xbfd4c7
extern unsigned char gClockDay;                  // 0xbfd4c8
extern unsigned char gClockMonth;                // 0xbfd4c9
extern char gWorkDir[128];                       // 0xbfed40
extern unsigned gCurrArea;                       // 0xbffbe4
extern CSurfaceInfos gSurfaceInfos;              // 0xc0c750
extern char gCodePause;                          // 0xc0fd39
extern char gUserPause;                          // 0xc0fd3a
extern unsigned gFrameCounter;                   // 0xc0fd40
extern float gTimeScale;                         // 0xc0fd58
extern unsigned gAudioTimeMs;                    // 0xc0fd74
extern unsigned gPauseModeTimeMs;                // 0xc0fd78
extern unsigned char gPlayerIndex;               // 0xc100bc
extern int g_c339e0;                             // 0xc339e0
extern char gUserTrackRadioMode;                 // 0xc339e4
extern char gAutoScanUserTracks;                 // 0xc339f9
extern char g_c33a1d;                            // 0xc33a1d
extern int gScreenW;                             // 0xca3db0
extern int gScreenH;                             // 0xca3db4
extern unsigned gLightningFlashLength;           // 0xd0d018
extern float gWind_d0d03c;                       // 0xd0d03c
extern float g_d0d044;                           // 0xd0d044
extern float gLowFog;                            // 0xd0d04c
extern short gWeatherRegion;                     // 0xd0d064
extern float g_d0d074;                           // 0xd0d074
extern float gUnderWaterness;                    // 0xd0d07c
