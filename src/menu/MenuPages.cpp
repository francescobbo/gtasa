// Boundary: unproven: objmap low confidence; the large frontend and HUD draw routines of 0x5966f0-0x59c690 (no class name in the code)

#include "Common.h"
#include "Maths.h"
#include "Vector.h"
#include "Darkel.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "PedIntelligence.h"
#include "GroupMembers.h"
#include "Membership.h"
#include "PedGroup.h"
#include "FxQuality.h"
#include "AudioEngine.h"
#include "Text.h"
#include "AEAudioPlatform.h"
#include "Camera.h"
#include "AEUserTracks.h"
#include "Weapon.h"
#include "Pad.h"
#include "MenuPageEntry.h"
#include <windows.h>
#include "Ped.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "PS2Keyboard.h"
#include "PlaceName.h"
#include "StaticObjects.h"
#include "RGBAEmptyDtor.h"
#include "RwGlobals.h"
#include "RwCamera.h"
#include "PcSave.h"
#include "BaseModelInfo.h"
#include "Vector2D.h"
#include <time.h>
#include "HudColours.h"
#include "FxManager.h"
#include "Timer.h"
#include "Zone.h"
#include "TxdPool.h"
#include "MenuMgr.h"
#include "ZoneInfo.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Sprite2d.h"
#include "MouseState.h"
#include "TheScriptsData.h"
#include "RGBA.h"
#include "PsGlobal.h"
#include "PlayerInfo.h"
#include "ControllerConfig.h"
#include "Rect.h"
#include "GammaControl.h"
#include "KeyboardState.h"
#include "OnscreenTimer.h"
#include "PlayerPed.h"
#include "tasks/TaskSimpleClasses.h"
#include "Vehicle.h"
#include "Wanted.h"
#include "MenuPanel.h"
#include "SpriteDraw.h"
#include "rw_api.h"
#include "Stats.h"
#include "Font.h"
#include "GameLogic.h"
extern int gSaveSlotState [8];
extern char gGxtBuf [552];
extern CMouseControllerState gMouseCur;
extern CMouseControllerState gMouseOld;
CHudColours gHudColours; // 0xc3633c
extern CGammaControl gGammaControl;
extern int gScreenW;
extern unsigned gTime2;
extern char gHudDontDisplayAreaName;
unsigned short gCounterFlashFrames[4]; // 0xc354bc name by behaviour: per-counter flash frame count (to 50)
extern char gHudDontDisplayVehicleName;
extern char gHudForceDisplayWithCounters;
float gBigMessageInUse[7]; // 0xc3550c name: Android BigMessageInUse (hud.cpp)
extern char gHudDontDisplayRadar;
extern unsigned char gWantsToDraw3dMarkers;
extern char gHelpMessagePermanent;
const char* gVehicleNameToPrint; // 0xc35574 name: Android CHud::m_pVehicleNameToPrint
extern const char* gHudVehicleName;
extern short gHelpMessageStatMax;
extern char gHelpMessageQuick;
extern short gHelpMessageStatId;
extern char gHelpMessageToPrint [0x190];
extern char gLastHelpMessage [0x190];
extern char gHelpMessage [0x190];
char gBigMessage[7][0x80]; // 0xc35de8 (name: Android CHud::m_BigMessage;7 text slots of 0x80; slot 5 is also copied to 0xc35a68 + 5 * 0x80)
extern char gHudMessage [0x190];
const char* gHudZoneNameNext; // 0xc362fc
extern unsigned char gEnableMouseFlying;
extern char gMsg[8]; // 0x9e3aa4

// (the object at 0xc33938), then HUD colours and loading screens (0x59c7a0-; maybe another object).
extern int gHelpState;
// The pointer at 0xc0fd20 is called like QueryPerformanceCounter's 64-bit result (edx:eax).
extern __int64 (*g_pfnReadCounter)(); // 0xc0fd20
extern bool g_counterSuspendEnabled;  // 0xc0fd38
// ---- merged from the exe bring-up (build/exe/pending) ----
extern CAudioEngine AudioEngine;          // 0x93c998
extern MenuPage gMenuPages[44];
extern unsigned char gMissionPackGame;
extern CText gText;                 // 0x949960
extern float gMouseAccelHorzntl;
extern char gField_c33931;
extern char gEnableMouseSteering;
extern float gLodDistScale;
float Func_737a70(const char* s, bool a, bool b); // 0x737a70: string width
extern CText gText;      // 0x949960
#define gTime2 gTime2
extern CAudioEngine AudioEngine;           // 0x93c998
unsigned char gPlayerIndex; // 0xc100bc current player index
extern float gTimeScale;                         // 0xc0fd58
extern float gTimeStep;                          // 0xc0fd50
extern float gTimeStepMin;                       // 0xc0fd48
extern float gGameFPS;                          // 0xc0fd44
extern unsigned char gUserPause;
extern unsigned char gCodePause;                 // 0xc0fd39
extern unsigned gPPPPrevTimeInMs;            // 0xc0fd60
extern int gPPPrevTimeInMs;                             // 0xc0fd64
extern int gPPrevTimeInMs;                             // 0xc0fd68
extern int gPrevTimeInMsNonClipped;                             // 0xc0fd5c
extern int gTimeInMsNonClipped;                             // 0xc0fd70
extern __int64 (*g_pfnReadCounter)();            // 0xc0fd20
extern __int64 gCounterStart;                    // 0xc0fd30
int FileRead(FILE* f, void* buf, int size);      // 0x5488f0
bool FileSeek(FILE* f, int offset, int origin); // 0x548930
void SetWorkDir(const char* dir);                // 0x548760
void SetUserFilesWorkDir();                      // 0x548800
extern unsigned char gPlayerIndex; // 0xc100bc
unsigned char gClockShownLastFrame; // 0xc354ba name by behaviour: the clock was shown (a new one starts the flash)
extern unsigned char gCounterOnLastFrame [4];
unsigned gBreathBarDueTime; // 0xc3552c (last time the breath bar was due)
extern int gHudDrawClock;
// names 0xc35534-0xc35570: Android CHud::m_Weapon* / m_Wanted* / m_DisplayScore* / m_EnergyLost* (same state/fade/timer/last use)
int gWeaponState; // 0xc35534 name: Android CHud::m_WeaponState
int gWeaponFadeTimer; // 0xc35538 name: Android CHud::m_WeaponFadeTimer
int gWeaponTimer; // 0xc3553c name: Android CHud::m_WeaponTimer
int gLastWeapon; // 0xc35540 name: Android CHud::m_LastWeapon
int gWantedState; // 0xc35544 name: Android CHud::m_WantedState
int gWantedFadeTimer; // 0xc35548 name: Android CHud::m_WantedFadeTimer
int gWantedTimer; // 0xc3554c name: Android CHud::m_WantedTimer
int gLastWanted; // 0xc35550 name: Android CHud::m_LastWanted
int gDisplayScoreState; // 0xc35554 name: Android CHud::m_DisplayScoreState
int gDisplayScoreFadeTimer; // 0xc35558 name: Android CHud::m_DisplayScoreFadeTimer
int gDisplayScoreTimer; // 0xc3555c name: Android CHud::m_DisplayScoreTimer
int gLastDisplayScore; // 0xc35560 name: Android CHud::m_LastDisplayScore
int gEnergyLostState; // 0xc35564 name: Android CHud::m_EnergyLostState
int gEnergyLostFadeTimer; // 0xc35568 name: Android CHud::m_EnergyLostFadeTimer
int gEnergyLostTimer; // 0xc3556c name: Android CHud::m_EnergyLostTimer
int gLastTimeEnergyLost; // 0xc35570 name: Android CHud::m_LastTimeEnergyLost
int gVehNameState; // 0xc35578
int gVehNameFade; // 0xc3557c
int gVehNameTime; // 0xc35580
const char* gLastVehicleName; // 0xc35584 name: Android CHud::m_pLastVehicleName
extern int gHelpState;             // 0xc3559c
int gHelpFade; // 0xc355a0
int gHelpTime; // 0xc355a4
int gZoneState; // 0xc35a58 name: Android CHud::m_ZoneState
int gZoneNameTimer; // 0xc35a60 name: Android CHud::m_ZoneNameTimer
const char* gLastZoneName; // 0xc362f8 last one; name: Android CHud::m_pLastZoneName
float gHelpBoxWidth = 200.0f; // 0x9409e8 name by behaviour: the help box width (reset to 200)
float gHelpYOff = 150.0f; // 0x9409ec
float gOddJob2OffTimer; // 0xc354c8 name: Android OddJob2OffTimer (hud.cpp)
float gOddJob2XOffset; // 0xc354cc name: Android OddJob2XOffset (hud.cpp)
extern float gHelpLines;
extern float gHelpMessageStatValue;
short gClockFlashFrames; // 0xc354b8 name by behaviour: clock flash frame count (to 50)
short gOddJob2Timer; // 0xc354d0 name: Android OddJob2Timer (hud.cpp)
extern short gFlashItem;
short gOddJob2On; // 0xc36304 name: Android OddJob2On (hud.cpp)
extern int gZoneNameTimer;              // 0xc35a60
extern int gZoneState;              // 0xc35a58
extern float gHelpMessageStatValue;            // 0xc35590
extern float gHelpLines;          // 0xc3558c
extern int gHelpTime;             // 0xc355a4
extern int gHelpFade;             // 0xc355a0
extern int gHelpState;            // 0xc3559c
extern int gVehNameTime;          // 0xc35580
extern int gVehNameFade;          // 0xc3557c
extern int gVehNameState;         // 0xc35578
void Sprite2dInitPerFrame();                           // 0x756aa0
extern CSprite2d gLoadingSprites[7];                   // 0xc36454
extern CSprite2d gFistSprite[6];                       // 0xc3630c
extern int gScreenH;
extern int gLoadingScreenIndex;
extern bool gLoadingFading;
extern bool gLoadingScreenFading;
extern bool gField_c3642f;
extern bool gField_c36432;
extern unsigned char gLoadingAlpha;
void SetWorkDir(const char* dir);                      // 0x548760
int AddTxdSlot(const char* name);                      // 0x7662c0
bool LoadTxd(int slot, const char* path);              // 0x7666f0
void AddTxdRef(int slot);                              // 0x766060
void PushCurrentTxd();                                 // 0x765cd0
void SetCurrentTxd(int slot);                          // 0x766020
void PopCurrentTxd();                                  // 0x765ce0
DWORD RsTimer();                                   // 0x637260: time in ms
extern bool gLoadingInited;
extern float gLoadingLastTime;
void SetDefaultRenderStates();                      // 0x7615a0: default render states
__declspec(noinline) void DrawLoadingScreen(); // 0x59c870: draws the loading screen
void DrawLoadingBar();                      // 0x59cc50: loading bar
void ShowFrame(RwCamera* cam);             // 0x637290: show the frame
extern int gLoadingScreenIndex;          // 0x940a04
extern bool gLoadingFading;              // 0xc3642c
extern bool gLoadingScreenFading;               // 0xc3642e
extern unsigned char gLoadingAlpha;      // 0xc36430
static void RenderLoadingFrame() {
    if (!RwCameraBeginUpdate(gRwCamera))
        return;
    SetDefaultRenderStates();
    RwRenderStateSet(0xc, 1);
    DrawLoadingScreen();
    if (gLoadingScreenIndex > 0 && (!gLoadingFading || gLoadingScreenIndex != 1))
        DrawLoadingBar();
    RwCameraEndUpdate(gRwCamera);
    ShowFrame(gRwCamera);
}
extern float gTimeStepNonClipped;    // 0xc0fd4c: frame time / 20 ms
extern char gSnapShotActive;             // 0xce94eb
void UpdateTimerVariables(float ticks);    // (Timer.cpp)
void StreamingEnableTimer();      // (Timer.cpp)
extern int gScreenH;                      // 0xca3db4: screen height
void StreamingDisableTimer();             // 0x57a8b0
void MakeSpaceFor(unsigned size);         // 0x40f2e0: make streaming space
void ImGonnaUseStreamingMemory();                       // 0x407e80
void IHaveUsedStreamingMemory();                       // 0x407e90
void Func_54c2f0(int a, bool flush);      // 0x54c2f0
void PushCurrentTxd();                    // 0x765cd0
void PopCurrentTxd();                     // 0x765ce0
int FindTxdSlot(const char* name);        // 0x765ea0
int AddTxdSlot(const char* name);         // 0x7662c0
bool LoadTxd(int slot, const char* file); // 0x7666f0
void AddTxdRef(int slot);                 // 0x766060
void SetCurrentTxd(int slot);             // 0x766020
// 0x9408e0: texture name, mask name ("" = no mask) (FRONTEN1.TXD)
extern tSpriteNameMask gFrontendSprites1_9408e0[13];
// 0x940998 (FRONTEN_pc.TXD)
extern tSpriteNameMask gFrontendSpritesPc_940998[2];
// 0x940948 (FRONTEN2.TXD)
extern tSpriteNameMask gFrontendSprites2[8];
__forceinline static void LoadSprites_586ad0(const char* slotName, const char* file, tSpriteNameMask* names, int n, CSprite2d* sprites) {
    PushCurrentTxd();
    int slot = FindTxdSlot(slotName);
    if (slot == -1)
        slot = AddTxdSlot(slotName);
    LoadTxd(slot, file);
    AddTxdRef(slot);
    SetCurrentTxd(slot);
    for (int i = 0; i < n; i++) {
        sprites[i].SetTextureWithMask(names[i].name, names[i].mask);
        sprites[i].SetAddressing(3);
    }
    PopCurrentTxd();
}
// sprites at +0xf4: 13 from frontend1, 8 from frontend2 (+0x128), 2 from frontend_pc (+0x150)
extern int gRadioStats[14];                                  // 0xc0c080
extern char gCheated;                                  // 0x9e0cb4
int RandomTrackIndex(int lo, int hi);                  // 0x4e4240: random int
void Func_5a5520(int p);                               // 0x5a5520
void Func_572640(int a);                               // 0x572640
__declspec(noinline) void Func_594c80(const char* a, int b);   // 0x594c80
extern CAudioEngine AudioEngine;                 // 0x93c998
void RemoveTxd(int slot);                              // 0x7664d0
extern char gMenuBackgroundSet; // 0xc35454 background set in use (0 = frontend2)
extern tSpriteNameMask gFrontendSprites3[2];
void Func_54d6c0(); // 0x54d6c0
void Func_54d6e0(); // 0x54d6e0
extern float gMouseSensitivityMin_9409a8;
static __forceinline bool PadJust_5874d0(CPad* p, short CControllerState::*b) { return p->NewState.*b && !(p->OldState.*b); }
extern CAudioEngine AudioEngine; // 0x93c998
void RequestRadarSection(int x, int y);     // 0x5a1e20: request radar tile
void RemoveRadarSection(int x, int y);     // 0x5a1e70: remove radar tile
void LoadRequestedModels();         // 0x40f5b0
void LoadAllRequestedModels(bool onlyPriority); // 0x40fc00
void Func_764920(int a);       // 0x764920
void Func_7646e0(int a);       // 0x7646e0
extern int gLastCountedPage;
extern unsigned char gLastPageEntryCount;
void FontSetBackground(unsigned char a, unsigned char b); // 0x736e90
void FontSetProportional(unsigned char a);                  // 0x736e80
void FontSetOrientation(unsigned char a);                  // 0x736ef0: alignment
void Font_736d70(float a);                          // 0x736d70: wrap x
void Font_736d90(float a);                          // 0x736d90
void FontSetCentreSize(float a);                          // 0x736d80
void FontSetFontStyle(unsigned char a);                  // 0x736d30: font style
void FontSetScale(float x, float y);                // 0x736c00: scale
void Func_736c20(float x, float y);                 // 0x736c20: scale (language adjusted)
void FontSetEdge(unsigned char a);                  // 0x736e60: edge
void FontSetColor(CRGBA c);                  // 0x736ca0: colour
void FontSetDropColor(CRGBA c);                   // 0x736db0: drop colour
void PrintString(float x, float y, const char* s);  // 0x738180
void Func_736e40(unsigned char a);                                                            // 0x736e40
short GetNumberLines_738050(float x, float y, const char* s);                                 // 0x738050
void GxtStrcpy(const char* src, char* dst);                                            // 0x735c40
void InsertNumbers(const char* s, int n0, int n1, int n2, int n3, int n4, int n5, char* out); // 0x6cb9c0
extern char gCdMessage [2660];
extern CAudioEngine AudioEngine;    // 0x93c998
extern char gInvertControls;                     // 0xc007a2
void ClearKeyboardStates();                                                           // 0x54fcc0: clear keyboard states
void ClearMouseStates();                                                           // 0x5526e0: clear mouse states
bool IsVideoModeExclusive();                                                           // 0x779d00: exclusive video mode
void ReleaseMouseDevice();                                                           // 0x77ade0: release the mouse device
HRESULT CreateMouseDevice(bool exclusive);                                    // 0x77ab60
void Func_59d750(unsigned char i);                                            // 0x59d750
void Func_57a910();                                                           // 0x57a910
void StreamingEnableTimer();                                                  // 0x57a920: timer update
bool BeginClearedFrame(char r, char g, char b, char r2, char g2, char b2, short a); // 0x54da10: begin a cleared frame
void Func_54dbc0();                                                           // 0x54dbc0: end the frame
extern unsigned g_c35470;
extern short g_c3546c;
extern char g_c35468;
extern char gCheated;                                                         // 0x9e0cb4
void Func_779cc0(int mode);             // 0x779cc0
void Func_5a2e50();                    // 0x5a2e50
void StopPadsShaking();                    // 0x552b40
void Func_57a900(); // 0x57a900: pause the timer
void Func_5a2c80();                                  // 0x5a2c80
const CVector* FindMapPlayerPosition(int player);    // 0x560fe0
void WorldToRadar(float* radar, float* world);        // 0x5a06c0
float Func_5a0420(float* radar);                     // 0x5a0420
void RadarToScreen(float* screen, float* radar);       // 0x5a0620
void DrawRadarMapTile(int x, int y, CRect rect);     // 0x5a3950
void DrawRadarTerritories_5a3a80(int map);           // 0x5a3a80
void DrawBlips();                                  // 0x5a59f0
bool Func_585a70(float x, float y);                  // 0x585a70
void DrawRadarLegendEntry(int x, int y, int sprite); // 0x59f980
void Func_59f6f0(int sprite);                        // 0x59f6f0
void Func_736e40(unsigned char enable);              // 0x736e40
extern CPlaceName gPauseMapZone;                     // 0xc0fed8
extern char gMapTilesVisible;
extern unsigned gMapTilesStart;
extern char gHideAllFrontEndMapBlips; // 0xabbe21
extern char gRadarShowBlipOnAllLevels; // 0xabbe22
extern char gRadarZoomValue; // 0xabbe23
extern char gPlayerIsOffTheMap; // 0xabbe24
extern char gRiotIntensity; // 0xabbe25
extern char gPlayerHasMetDebbieHarry; // 0xabbe26
extern short gRadarLegendSprites_5a3[175];           // 0xc36498
extern unsigned short gRadarLegendCount_5a3;         // 0xc36838
bool LoadSlot(int slot);                         // 0x5ecdb0: load slot
bool __stdcall DeleteSlot(char s);                 // 0x636ec0: delete slot
char __stdcall SaveSlot(char s);                 // 0x636e50: save slot
void SetUserFilesWorkDir();                         // 0x548800
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileClose(FILE* f);                             // 0x548970
extern char g_c35478;
extern char g_c35479;
extern char g_c3547a;
extern char gStatNameBuf[356];                             // 0xbfe9b0
short GetNumberLines_738050(float x, float y, const char* s); // 0x738050
int GxtStrlen_735ce0(const char* s);                          // 0x735ce0
char* GxtStrcat_735c70(char* dst, const char* s);             // 0x735c70
char* GxtToAnsi(const char* s, unsigned char skip);           // 0x6cd190
char* SaveSlotName(int slot);                                 // 0x5ec940
char* SaveSlotDate_636ae0(int slot);                          // 0x636ae0
char** GetVideoModeNames();                                   // 0x779b40
void* MemCalloc(size_t n, size_t size, unsigned int hint);   // 0x7786b0 (MemoryMgr.cpp: RwUInt32 hint)
void RwFree(void* p);                                         // 0x778680
extern char gGxtBuf2[552];               // 0xca7a20
extern char gStatNameBuf[356];               // 0xbfe9b0
extern char gEnableMouseSteering;                 // 0xcb92d2
extern float gMouseAccelHorzntl;                // 0xbfc05c
#define SW gScreenW
#define SH gScreenH
#define SCX(v, k) (SW != 640 ? (float)(SW * (k)) : (v))
#define SCY(v, k) (SH != 448 ? (float)(SH * (k)) : (v))
static const char* OnOff_58d120(char v) { return v ? "FEM_ON" : "FEM_OFF"; }
void Func_736da0(float a);             // 0x736da0
void Sprite2dInitPerFrame();           // 0x756aa0
void InitFontPerFrame();                    // 0x737110
void SetDefaultRenderStates();                    // 0x7615a0
extern unsigned char gPageBackgroundSprite;
extern unsigned g_c35488;
extern unsigned g_c35484;
extern unsigned g_c3547c_m;
extern char g_c35480;
extern int g_9409cc;
extern int g_9409c8;
extern char g_9409c6;
int RsCameraBeginUpdate(RwCamera* cam);    // 0x6372a0
void SetRecipNearClip();                    // 0x7569a0
void RenderFontBuffer();               // 0x737150: render the text buffer
extern CUserTracks gUserTracks; // 0xbfaf34
int FileWrite(FILE* f, const void* buf, int size); // 0x548910
extern const int gSettingsVersion_8b0308;
extern char g_9409d0;
extern char g_9409d1;
extern unsigned g_c354b0;
extern int g_c354ac;
extern unsigned g_c354a8;
extern unsigned g_c354a4;
extern unsigned gMapLastInput;
bool Func_586a90();                                                                 // 0x586a90
int SetCoordBlip(unsigned char type, CVector pos, int color, unsigned char display, const char* name); // 0x5a09f0
void SetBlipSprite(int handle, char sprite);                                          // 0x5a0f50
char Func_59d7c0_8d8(int id);                                                          // 0x59d7c0
char Func_59d7f0_8d7(int id);                                                          // 0x59d7f0
void Func_59f150_90e(unsigned char menu, unsigned char value);                         // 0x59f150
char Func_59f3d0(unsigned char type, const char* title, float x, float y, float w, unsigned char cols, char interactive,
                 char background, char align);                                         // 0x59f3d0
void Func_59ee90(unsigned char menu, unsigned char col, const char* head, const char* r0, const char* r1,
                 const char* r2, const char* r3, const char* r4, const char* r5, const char* r6, const char* r7,
                 const char* r8, const char* r9, const char* r10, const char* r11); // 0x59ee90
static void ProjectMapCursor(float x, float y, float (&screen)[2]) {
    float world[2] = {x, y};
    float radar[2];
    WorldToRadar(radar, world);
    Func_5a0420(radar);
    RadarToScreen(screen, radar);
}
static bool IsSliderAction_593ec0(unsigned char a) {
    return a == 0x15 || a == 0x1b || a == 0x1c || a == 0x1d || a == 0x3d || a == 0x3e;
}
int* Func_551ef0(int* key); // 0x551ef0: keyboard key pressed now
void ApplyVideoMode();                     // 0x743af0: apply the video mode
int FileGetSize(FILE* f); // 0x548980
int RsEventHandler(int event, void* param); // 0x637a10
extern unsigned gBindingPromptTime_c35490;
extern bool gBindingPromptVisible_c3548d;
extern unsigned gHelpTextFadeTime_c35494;
void PrintStringFromBottom_738290(float x, float y, const char* s); // 0x738290
extern const int gFootBindingLabels_8b0318[28];
extern const int gVehicleBindingLabels_8b0388[25];
extern unsigned gControlsBlinkTime_c3549c;
extern bool gControlsBlink_c35498;
static int BindingActionForRow(int label, bool vehicle, bool pad) {
    static const signed char footActions[] = {
        0, 1, 2, 3, 4, 5, 6, 7, -1, -1, 0x2f, 0x30, 0x31, 0x32,
        8, 9, 10, -1, -1, -1, -1, -1, 0xb, 0xc, 0xd, -1,
        0x2d, 0xf, 0x10, 0x11, -1, -1, -1, -1, 0xe, -1,
        0x20, 0x21, 0x33, 0x34, -1, -1, 0x2c};
    static const signed char vehicleActions[] = {
        0x12, 0x13, -1, -1, 0x18, 0x19, 0x14, 0x15, 0x16, 0x17, 0x2f,
        -1, -1, -1, -1, -1, 10, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0xb,
        -1, -1, 0x1f, -1, -1, -1, -1, 0x26, 0x27, 0x29, 0x28,
        0x24, 0x25, 0x22, 0x23, -1, -1, -1, -1, -1};
    if (!vehicle && !pad && (label == 0x24 || label == 0x25))
        return -1;
    return vehicle ? vehicleActions[label] : footActions[label];
}
extern unsigned gBindingRepeatTime_c354a0;
void RemoveTxdSlot(int slot);                    // 0x766310
extern int gZoneState;     // 0xc35a58
extern char gCutsceneRunning;                                                                             // 0xbd6f3d
extern int gHelpState;                                                                            // 0xc3559c (permanent)
extern float gHelpMessageStatValue;                                                                            // 0xc35590
void GxtStrncpy(char* dst, const char* src, unsigned short n);                                    // 0x6cb690 (copies at most n)
void ExpandKeyTokens(char* s);                                                                    // 0x6cbc50
bool GxtStrncmp(const char* a, const char* b, unsigned short n);                                  // 0x6cb700
void AddToBrief(const char* text, int n1, int n2, int n3, int n4, int n5, int n6, const char* s); // 0x6cb890
extern char g_c35a68_595[0x380]; // 0xc35a68 (parallel to 0xc35de8: 7 slots of 0x80)
extern float gOddJob2OffTimer;            // 0xc354c8
extern short gOddJob2On;            // 0xc36304
extern short gFlashItem;                  // 0xc36300 (the HUD item flashing: 3 armour, 4 health)
float GetStatModifier(int which); // 0x570260
#define WSLOT_595(p) (&(p)->m_weapons[(p)->m_currentWeaponSlot])
struct CWeaponInfo;
extern char gStatNameBuf[356];                               // 0xbfe9b0
extern char gTakePhoto;                   // 0xd16229
extern char gCutsceneProcessing;                   // 0xbd6f3e
extern char gDrawSubtitlesBeforeFade;                   // 0xabb8eb
void Func_596e00();                     // 0x596e00
void Func_5985a0(int a);                // 0x5985a0
void Func_598790();                     // 0x598790
void Func_5998d0();                     // 0x5998d0
void Func_5992a0(int a);                // 0x5992a0
const char* gDisplayedName; // 0xc35a64 name being shown
extern int gZoneState;                    // 0xc35a58: state 0 off, 1 hold, 2 fade in, 3 fade out, 4 fade to next
int gNameFade; // 0xc35a5c fade (0..1000)
extern int gZoneNameTimer;                    // 0xc35a60: time shown (ms)
char gDisplayHud; // 0xabbe20 name: Android CTheScripts::bDisplayHud
extern int gEntryExitState;                    // 0x9e22a4
extern int gVehNameState;               // 0xc35578
extern int gScreenH;                    // 0xca3db4
unsigned GetTimeElapsedInMilliseconds();        // 0x41cbe0: frame time (ms)
void Func_736c90(float a);              // 0x736c90
void Func_5a3fb0();                 // 0x5a3fb0: radar map
void DrawBlips();                 // 0x5a59f0: radar blips
static CVector* EntPos_5966(CPlaceable* e) {
    return e->m_matrix ? &e->m_matrix->pos : e->m_placement.GetPos();
}
#define VEH_5966 (FindPlayerVehicle(-1, false))
extern int gVehNameState;               // 0xc35578: 0 off, 1 hold, 2 fade in, 3 fade out, 4 fade to next
extern int gVehNameFade;                // 0xc3557c (0..1000)
extern int gVehNameTime;                // 0xc35580: time shown (ms)
extern float gTimeStep;                // 0xc0fd50
float Func_594c20(unsigned char player, float y, char a); // 0x594c20
void FontSetJustify(unsigned char a);                                                            // 0x736ee0
void Func_736eb0(CRGBA c);                                                             // 0x736eb0: background colour
void Func_736e40(unsigned char a);                                                            // 0x736e40: drop shadow
void DrawScriptSprites(char beforeFade);                                                      // 0x469980 (script rectangles / sprites of this pass)
extern int gHelpState;                     // 0xc3559c: 0 off, 1 shown, 2 fade in, 3 fade out, 4 fade to the next
extern int gHelpTime;                      // 0xc355a4 (ms shown)
extern int gHelpFade;                      // 0xc355a0 (0..600)
extern float gHelpLines;                   // 0xc3558c (lines + 3: seconds to show)
extern float gHelpMessageStatValue;                     // 0xc35590
extern float gHelpBoxWidth;                     // 0x9409e8 (box width, 200 by default)
extern float gHelpYOff;                    // 0x9409ec
extern float gTimeStep;                    // 0xc0fd50
extern char gCutsceneRunning;                      // 0xbd6f3d
extern char gStatNameBuf[356];                    // 0xbfe9b0
void Func_736da0(float a);                 // 0x736da0
float Func_56f540(unsigned short stat);   // 0x56f540
extern char gCutsceneRunning;           // 0xbd6f3d
char gSubtitleDrawnInCutscene; // 0xc36324 (the subtitle was drawn in a cutscene)
extern char gUseMessageFormatting;           // 0xabbe37 (script-set subtitle position)
char g_c36302; // 0xc36302 (a wider HUD element shown)
float g_c354f0_598; // 0xc354f0 (slide position)
float g_c354d4_598; // 0xc354d4 (alpha)
float g_c354dc_599; // 0xc354dc (text alpha)
extern float gTimeStep;    // 0xc0fd50
extern char gDrawOddJobTitleBeforeFade;                  // 0xabb8f6 (which pass draws the style 3 text)
static __forceinline void BigMsgFont_599(float sx, float sy, float wrap, unsigned char style, unsigned char colour) {
    FontSetBackground(0, 0);
    FontSetJustify(0);
    Func_736c20((float)(SW / 640.0 * sx), (float)(SH / 448.0 * sy));
    FontSetOrientation(0);
    FontSetProportional(1);
    FontSetCentreSize((float)(SW / 640.0 * wrap));
    FontSetFontStyle(style);
    FontSetEdge(2);
    CRGBA c(0, 0, 0, 0xff);
    FontSetDropColor(c);
    FontSetColor(*gHudColours.GetRGBA(&c, colour));
}
float g_c354f4_599; // 0xc354f4 (slide position)
float g_c354d8_599; // 0xc354d8 (alpha)
unsigned AppendKey(unsigned key, const char* s);       // 0x54d0d0
void* FindTextureByKey(void* dict, unsigned key); // 0x761cc0
extern float gNearClip;                                                                                       // 0xccef2c (sprite near z)
char gStarsShown_c36338; // 0xc36338
unsigned char gChaosColour_c36354[3]; // 0xc36354 (rgb)
struct CTask;
extern float g3rdPersonCHairMultX;                                 // 0xbfc054 (the scope centre, screen fraction)
extern float g3rdPersonCHairMultY;                                 // 0xbfc050
int gDrawCrossHair; // 0xabbe14 (crosshair forced: 2 the textured one); name: Android CTheScripts::bDrawCrossHair
extern float gNearClip;                                // 0xccef2c (sprite near z)
#define Set_59a(rc, l, t, r, b) (rc.left = (l), rc.top = (t), rc.right = (r), rc.bottom = (b))
#define CAMMODE_59A (gCamera.m_cams[gCamera.m_nActiveCam].m_nMode)
static inline int Weapon_59a(CPlayerPed* p) {
    CPed* ped = (CPed*)p;
    return ped->m_weapons[ped->m_currentWeaponSlot].type;
}
#define WEAPON_59A(p) Weapon_59a(p)
extern unsigned char gClockMinutes; // 0xbfd4c6
extern unsigned char gClockHours;   // 0xbfd4c7
extern int gWeaponState;                                           // 0xc35534 weapon
extern int gWeaponFadeTimer;                                           // 0xc35538
extern int gWeaponTimer;                                           // 0xc3553c
extern int gLastWeapon;                                           // 0xc35540 (the weapon type shown)
extern int gDisplayScoreState;                                           // 0xc35554 money
extern int gDisplayScoreFadeTimer;                                           // 0xc35558
extern int gDisplayScoreTimer;                                           // 0xc3555c
extern int gLastDisplayScore;                                           // 0xc35560 (the money shown)
extern int gEnergyLostState;                                           // 0xc35564 health/armour/breath
extern int gEnergyLostFadeTimer;                                           // 0xc35568
extern int gEnergyLostTimer;                                           // 0xc3556c
extern int gLastTimeEnergyLost;                                           // 0xc35570 (the value shown)
void Func_595410(int player, int x, int y);              // 0x595410
void Func_5951d0(int player, int x, int y);              // 0x5951d0
void Func_5952f0(int player, int x, int y);              // 0x5952f0
void Func_599ee0(CPed* ped, int x, int y, float alpha); // 0x599ee0
void Func_595580(CPed* ped, int x, int y, float alpha); // 0x595580
#define FADERESET_59B(state, fade, time) \
    switch (state) {                     \
        case 0: fade = 0;                \
        case 1:                          \
        case 3: time = 5; state = 2;     \
    }
#define FADESTEP_59B(state, fade, time, ALPHA1, ALPHA)     \
    if (state != 0 && state != 5) {                        \
        switch (state) {                                   \
            case 1:                                        \
                ALPHA1;                                    \
                fade = 1000;                               \
                if (time > 10000.0f) {                     \
                    state = 3;                             \
                    fade = 3000;                           \
                }                                          \
                break;                                     \
            case 2:                                        \
                fade += GetTimeElapsedInMilliseconds();            \
                if (1000.0 < fade) {                       \
                    fade = 1000;                           \
                    state = 1;                             \
                }                                          \
                ALPHA;                                     \
                break;                                     \
            case 3:                                        \
                fade -= GetTimeElapsedInMilliseconds();            \
                if (fade < 0.0f) {                         \
                    fade = 0;                              \
                    state = 0;                             \
                }                                          \
                ALPHA;                                     \
                break;                                     \
        }                                                  \
        time += (int)(__int64)(gTimeStep / 50.0 * 1000.0); \
    }
#define FADECLAMP_59B(alpha) \
    if (0.0f > alpha)        \
        alpha = 0.0f;        \
    if (alpha > 255.0)       \
        alpha = 255.0f;
extern char g_c36302;         // 0xc36302
char g_c36339_59c; // 0xc36339
extern char gNumMenusInUse;
void DrawCrossHairs();           // 0x59a7f0
void DrawPlayerInfo();           // 0x59b2f0
void DrawWanted();           // 0x59a0f0
void Func_597240();           // 0x597240
void Func_597560();           // 0x597560
void DrawVitalStats();           // 0x595890
void DrawRadar();           // 0x5966f0
void Func_596520();           // 0x596520
void DrawBlipMarkers();       // 0x5a2f10
void Func_59f6f0(int a);      // 0x59f6f0
void DrawHelpText();           // 0x597b40
void Func_598c10();           // 0x598c10
bool SkipCanBeActivated();           // 0x444250
extern "C" void __movsb(unsigned char*, const unsigned char*, size_t);
extern char gLoadingTitle_c363d8 [0x50];
extern char gLoadingText_c36388 [0x50];
extern bool gLoadingInited; // 0xc36428
extern char gLoadingScreenWantToPause;
extern char gLoadingScreenPaused;
extern float gLoadingScreenClockTimeOnPause;
extern float gLoadingScreenPauseTime;
extern char g_c3642d_59c;
extern float gLoadingProgress;
extern float gLoadingBarTime_c36448;
extern float gLoadingScreenPauseTime;                     // 0xc3643c
extern char g_c36378 [16];
void RemoveTxdSlot(int slot);          // 0x766310
extern int gLoadingCount_940a08; // 0x940a08 loading steps so far (0x8c in all)
extern int gLoadingFirst_940a0c;
extern float gLoadingProgress;   // 0xc36440: percent
extern float gLoadingLastTime;   // 0xc3644c: seconds
DWORD GetTimeMsPrecise();        // 0x779260
extern CMenuPanel* gScriptMenuPanels [2];
extern char gMenuInUse [2];
void Func_59ea50_59f(unsigned char menu, char a, char b, char c, char d, char e, char f, char g, char h, char i,
                     char j, char k, char l); // 0x59ea50 (rows enabled)
void Func_59f170_59f(unsigned char menu);     // 0x59f170
extern char gActiveScriptMenu;
extern float g_9409b4;
extern float g_9409e0;
extern float g_9409fc;
extern float g_940a1c;
extern char gStatNameBuf[356]; // 0xbfe9b0 scratch string buffer
void FontRender();     // 0x737b80 (jumps to 0x737150, RenderFontBuffer)
void ProcessWindowMessages();     // 0x77aa40
void UpdatePads();     // 0x552d70
extern int gQuitFlag; // 0xca3dbc (0: no CD)
int GxtStrlen(const char* s); // 0x6cb670
unsigned GetTimeElapsedInMilliseconds(); // 0x41cbe0
extern float gFadeStartTime;
extern float gLoadingStartTime;
extern bool gField_c36431_59c;
void Func_59d820(unsigned char menu);              // 0x59d820
void DisplayStandardMenu(unsigned char menu, char active); // 0x59de10
void Func_59e7c0(unsigned char menu, char active); // 0x59e7c0
static inline void FixSelection_59e(unsigned char menu) {
    CMenuPanel* m;
    for (;;) {
        m = gScriptMenuPanels[menu];
        int r = m->m_nSelectedRow;
        if (m->m_abRowSelectable[r] && m->m_aaacRowTitles[0][r][0] || r >= (unsigned char)m->m_nNumRows)
            break;
        m->m_nSelectedRow++;
    }
    if (m->m_nSelectedRow >= (unsigned char)m->m_nNumRows) {
        m->m_nSelectedRow = 0;
        for (;;) {
            m = gScriptMenuPanels[menu];
            int r = m->m_nSelectedRow;
            if (m->m_abRowSelectable[r] && m->m_aaacRowTitles[0][r][0] || r >= (unsigned char)m->m_nNumRows)
                break;
            m->m_nSelectedRow++;
        }
    }
    m = gScriptMenuPanels[menu];
    if (m->m_nSelectedRow >= (unsigned char)m->m_nNumRows)
        m->m_nSelectedRow = 0;
}
static __forceinline void FixSelectionInl_59e(unsigned char menu) {
    CMenuPanel* m;
    for (;;) {
        m = gScriptMenuPanels[menu];
        if (m->m_abRowSelectable[m->m_nSelectedRow] && m->m_aaacRowTitles[0][m->m_nSelectedRow][0] || m->m_nSelectedRow >= (unsigned char)m->m_nNumRows)
            break;
        gScriptMenuPanels[menu]->m_nSelectedRow++;
    }
    if (m->m_nSelectedRow >= (unsigned char)m->m_nNumRows) {
        m->m_nSelectedRow = 0;
        for (;;) {
            m = gScriptMenuPanels[menu];
            if (m->m_abRowSelectable[m->m_nSelectedRow] && m->m_aaacRowTitles[0][m->m_nSelectedRow][0] || m->m_nSelectedRow >= (unsigned char)m->m_nNumRows)
                break;
            gScriptMenuPanels[menu]->m_nSelectedRow++;
        }
    }
    m = gScriptMenuPanels[menu];
    if (m->m_nSelectedRow >= (unsigned char)m->m_nNumRows)
        m->m_nSelectedRow = 0;
}
static inline void CountRows_59e(CMenuPanel* m) {
    char n = 0;
    m->m_nNumRows = 0;
    for (int r = 0; r < 12; r++) {
        n++;
        if (m->m_aaacRowTitles[0][r][0]) {
            m->m_nNumRows += n;
            n = 0;
        }
    }
}
extern unsigned gCarColours[128]; // 0xbc5bc0 (RGB); 128 entries: the gap to the next global (gDeadCode_bc5dc1) is 128 * 4 + 1
static inline bool RowSelectable_59d(CMenuPanel* m, int r) { return m->m_abRowSelectable[r] && m->m_aaacRowTitles[0][r][0]; }
static inline CRGBA HudColourFaded_59e(int i, unsigned char fade) {
    unsigned* colours = gHudColours.m_colours;
    unsigned char* c = (unsigned char*)&colours[i];
    return CRGBA(c[0] - fade, c[1] - fade, c[2] - fade, 0xff);
}
static inline float ColumnX_59e(CMenuPanel* m, int col, unsigned short xoff, char align) {
    if (align == 0)
        return m->m_afColumnWidth[col] * 0.5 + xoff + gScreenW / 640.0 * 10.0 + m->m_vPosnX;
    if (align == 2)
        return xoff + gScreenW / 640.0 * 10.0 + m->m_vPosnX + m->m_afColumnWidth[col];
    return xoff + gScreenW / 640.0 * 10.0 + m->m_vPosnX;
}
void GetTextRect_7380b0(CRect* r, float x, float y, const char* s); // 0x7380b0 the text's screen rect
extern char gStatsC[8];                     // 0xc0bc28 the last mission's text key ("" at the start)
extern short gCurrStatId;                      // 0xc0c6f4 (the value is a percentage when set)
int GetCriminalRatingRank();                          // 0x56f710 the criminal rating's rank
int FormatStatLine(int i, unsigned char page); // 0x571120 stat line i of a page into 0xca7c48 / 0xca7a20 (99999: the line count)
void InsertString(char* s, const char* sub); // 0x6cbb40 the string inserted into s
void DrawQuad_758150(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                     const CRGBA& c); // 0x758150
extern char gBriefArrowOn_9409c5;
extern unsigned gBriefArrowTime_c35464;
extern unsigned char gStatsPage_9409c4;
extern float gStatsScroll_9409c0;
extern unsigned gStatsScrollTime_c35458;
float Func_56f540(unsigned short stat);  // 0x56f540 a stat's value
int GetSkillStatIndex(int weaponType);                                                                                                           // 0x777250 the weapon type's skill stat
extern unsigned char gClockDayOfWeek;                                                                                                          // 0xbfd4c3 day of the week
static inline CPedIntelligence* PlayerIntel_595() { return gPlayerInfos[gPlayerIndex].m_ped->m_intelligence; } // the current player ped's intelligence
static inline void StatBar_595(float x, short y, short barX, short barOff, float value) {
    DrawBarChart((float)barX, (float)(barOff + y), (unsigned short)(int)(gScreenW / 640.0 * 70.0),
                     (unsigned char)(int)(gScreenH / 448.0 * 10.0), value, 0, 0, 1, CRGBA(200, 200, 200, 0xff),
                     CRGBA(0, 0, 0, 0));
}
extern float gStatReactions_c0c138[0x3c]; // 0xc0c138 (Stats.cpp): 12.. and 46.. are the weapon skill entries, stat - 0x45

float Func_594c20(unsigned char player, float y, char rows);
void SetHelpMessage(const char* text, char quick, bool permanent, bool addToBrief);
void Func_5951d0(int player, int x, int y);
void Func_595410(int player, int x, int y);
void Func_595580(CPed* ped, int x, int y, float alpha);
void Func_5952f0(int player, int x, int y);
void Func_596520();
void Func_59f6f0(int a);
void DrawVitalStats();

// name: Android CHud::DrawRadar (entry/exit state check, radar flash)
// 0x5966f0
void DrawRadar() {
    if (gEntryExitState == 1 || gEntryExitState == 2 || gMenu.field_24 == 2 || (gFlashItem == 8 && !(gFrameCounter & 8)))
        return;
    RwRenderStateSet(9, 2);
    RwRenderStateSet(7, 1);
    Func_5a3fb0();
    if (gMenu.field_24 != 1) {
        if (VEH_5966 && VEH_5966->m_nVehicleSubType == 4 && VEH_5966->m_modelIndex != 0x21b) {
            CMatrix* m1 = VEH_5966->m_matrix;
            CMatrix* m2 = VEH_5966->m_matrix;
            float t = atan2(-m2->right.z, m1->at.z);
            float ang = -t;
            ang = (ang - QUARTER_PI);
            double w = gScreenW / 640.0;
            double rx = w * 94.0 - w * 18.0;
            double cx = w * 50.0 + w * 94.0 * 0.5;
            float fh = (float)gScreenH;
            double h = fh / 448.0;
            double ry = h * 76.0 - h * 18.0;
            double cy = fh - h * 104.0 + h * 76.0 * 0.5;
            float c[4][2];
            for (int i = 0; i < 4; i++) {
                float a = (i * HALF_PI + ang);
                float s = cos(a);
                float k = sin(a);
                c[i][0] = (float)((s + k * 0.0f) * rx + cx);
                c[i][1] = (float)((k - s * 0.0f) * ry + cy);
            }
            gFistSprite[4].Func_7580c0(c[1][0], c[1][1], c[0][0], c[0][1], c[2][0], c[2][1], c[3][0], c[3][1],
                                     CRGBA(0xff, 0xff, 0xff, 0xff));
        }
        CPlayerPed* wp; // one FindPlayerPed call for the weapon test (the original makes one)
        if (VEH_5966 && (VEH_5966->m_nVehicleSubType == 4 || VEH_5966->m_nVehicleSubType == 3) &&
                VEH_5966->m_modelIndex != 0x21b ||
            ((wp = FindPlayerPed(-1)), wp->m_weapons[wp->m_currentWeaponSlot].type == 0x2e)) {
            double w = gScreenW / 640.0;
            double h = gScreenH / 448.0;
            CRect r;
            r.left = (float)(w * 50.0 - w * 20.0);
            r.top = (float)(gScreenH - h * 104.0);
            r.right = (float)(w * 50.0 - w * 10.0);
            r.bottom = (float)(gScreenH - h * 104.0 + h * 76.0);
            DrawRect(r, CRGBA(10, 10, 10, 100));
            CVector* p = VEH_5966 ? EntPos_5966(VEH_5966) : EntPos_5966(FindPlayerPed(-1));
            float z = p->z;
            float bar;
            if (z <= 200.0)
                bar = (float)(z / 200.0 * (gScreenH / 448.0 * 76.0));
            else
                bar = (float)(z / 950.0 * (gScreenH / 448.0 * 76.0));
            RwRenderStateSet(1, 0);
            float fh = (float)gScreenH;
            float full = (float)(fh / 448.0 * 76.0);
            float b1 = bar <= full ? bar : full; // the original clamps twice
            float b2 = full < bar ? full : bar;
            double h2 = fh / 448.0;
            double y0 = fh - h2 * 104.0 + h2 * 76.0;
            double w2 = gScreenW / 640.0;
            r.left = (float)(w2 * 50.0 - w2 * 25.0);
            r.top = (float)(y0 - b2);
            r.right = (float)(w2 * 50.0 - 5.0);
            r.bottom = (float)(y0 - b1 + 2.0);
            DrawRect(r, CRGBA(200, 200, 200, 200));
        }
        // the quarters: top left, top right (mirrored), bottom left, bottom right (flipped)
        double w = gScreenW / 640.0;
        double h = gScreenH / 448.0;
        double y0 = gScreenH - h * 104.0;
        CRect r;
        r.left = (float)(w * 50.0 - w * 4.0);
        r.top = (float)(y0 - h * 4.0);
        r.right = (float)(w * 50.0 + w * 94.0 * 0.5);
        r.bottom = (float)(y0 + h * 76.0 * 0.5);
        gFistSprite[3].DrawTexturedRect(r, CRGBA(0, 0, 0, 0xff));
        r.left = (float)(w * 50.0 + w * 4.0 + w * 94.0);
        r.top = (float)(y0 - h * 4.0);
        r.right = (float)(w * 50.0 + w * 94.0 * 0.5);
        r.bottom = (float)(y0 + h * 76.0 * 0.5);
        gFistSprite[3].DrawTexturedRect(r, CRGBA(0, 0, 0, 0xff));
        r.left = (float)(w * 50.0 - w * 4.0);
        r.top = (float)(h * 4.0 + y0 + h * 76.0);
        r.right = (float)(w * 50.0 + w * 94.0 * 0.5);
        r.bottom = (float)(y0 + h * 76.0 * 0.5);
        gFistSprite[3].DrawTexturedRect(r, CRGBA(0, 0, 0, 0xff));
        r.left = (float)(w * 50.0 + w * 4.0 + w * 94.0);
        r.top = (float)(h * 4.0 + y0 + h * 76.0);
        r.right = (float)(w * 50.0 + w * 94.0 * 0.5);
        r.bottom = (float)(y0 + h * 76.0 * 0.5);
        gFistSprite[3].DrawTexturedRect(r, CRGBA(0, 0, 0, 0xff));
    }
    DrawBlips();
}
#undef VEH_5966

// zone name on the HUD: fades in, holds 3 s, fades out (or into the next name)

// 0x596e00
void Func_596e00() {
    if (!gHudZoneNameNext)
        return;
    if (gHudZoneNameNext != gLastZoneName) {
        switch (gZoneState) {
            case 0:
                if ((!gPlayerIsOffTheMap && gDisplayHud) || gEntryExitState == 1 || gEntryExitState == 2) {
                    gZoneState = 2;
                    gZoneNameTimer = 0;
                    gNameFade = 0;
                    gDisplayedName = gHudZoneNameNext;
                    if (gVehNameState == 1 || gVehNameState == 2)
                        gVehNameState = 3;
                }
                break;
            case 1:
            case 2:
            case 3:
                gZoneState = 4;
                // fall through
            case 4:
                gZoneNameTimer = 0;
        }
        gLastZoneName = gHudZoneNameNext;
    }
    const char* next = gLastZoneName;
    float alpha = 255.0f;
    if (!gZoneState)
        return;
    switch (gZoneState) {
        case 1:
            gNameFade = 1000;
            if ((float)gZoneNameTimer > 3000.0f) {
                gZoneState = 3;
                gNameFade = 1000;
            }
            goto draw;
        case 2:
            if (!gCamera.GetFading() && gCamera.GetScreenFadeStatus() != 2)
                gNameFade += GetTimeElapsedInMilliseconds();
            if ((double)gNameFade > 1000.0) {
                gNameFade = 1000;
                gZoneState = 1;
            }
            if (gCamera.GetScreenFadeStatus() == 2) {
                gZoneState = 3;
                gNameFade = 1000;
                goto draw;
            }
            break;
        case 3:
            if (!gCamera.GetFading() && gCamera.GetScreenFadeStatus() != 2)
                gNameFade -= GetTimeElapsedInMilliseconds();
            if ((float)gNameFade < 0.0f) {
                gNameFade = 0;
                gZoneState = 0;
            }
            if (gCamera.GetScreenFadeStatus() == 2) {
                gNameFade = 1000;
                goto draw;
            }
            break;
        case 4:
            gNameFade -= GetTimeElapsedInMilliseconds();
            if ((float)gNameFade < 0.0f) {
                gNameFade = 0;
                gZoneState = 2;
                gDisplayedName = next;
            }
            break;
        default:
            goto draw;
    }
    alpha = (float)gNameFade / (float)1000.0 * (float)255.0;
draw:
    if (gHudMessage[0] || gBigMessageInUse[1] != 0.0f || gBigMessageInUse[2] != 0.0f) {
        gZoneState = 3;
        return;
    }
    gZoneNameTimer += GetTimeElapsedInMilliseconds();
    FontSetProportional(1);
    FontSetBackground(0, 0);
    Func_736c20((float)SW / (float)640.0 * (float)1.2, (float)gScreenH / (float)448.0 * (float)1.9);
    FontSetEdge(2);
    FontSetOrientation(2);
    Font_736d90((float)SW / (float)640.0 * (float)180.0);
    int a = (int)alpha;
    FontSetDropColor(CRGBA(0, 0, 0, (unsigned char)a));
    FontSetFontStyle(0);
    CRGBA c;
    if (!gGangWarsActive || !gCurrentZoneInfo || !gCurrentZoneInfo->ZoneColor[0] || !gCurrentZoneInfo->ZoneColor[1] || !gCurrentZoneInfo->ZoneColor[2])
        c = *gHudColours.GetRGB(&c, 3, (unsigned char)a);
    else
        c = CRGBA(gCurrentZoneInfo->ZoneColor[0], gCurrentZoneInfo->ZoneColor[1], gCurrentZoneInfo->ZoneColor[2], (unsigned char)a);
    FontSetColor(c);
    float ky = (float)gScreenH / (float)448.0;
    PrintStringFromBottom_738290((float)SW - (float)SW / (float)640.0 * (float)32.0,
                                 ky * (float)76.0 + ((float)gScreenH - ky * (float)104.0), gDisplayedName);
    Func_736c90(0.0f);
}

// the vehicle name on the HUD (bottom right): fades in, holds 3 s, fades out (or into the next name)

// 0x597240
void Func_597240() {
    const char* req = gHudVehicleName;
    if (!req) {
        gVehNameState = 0;
        gVehNameTime = 0;
        gVehNameFade = 0;
        gLastVehicleName = 0;
        return;
    }
    if (req != gLastVehicleName) {
        if (gVehNameState) {
            if ((unsigned)(gVehNameState - 1) <= 3) {
                gVehNameState = 4;
                gVehNameTime = 0;
            }
        } else {
            gVehNameState = 2;
            gVehNameTime = 0;
            gVehNameFade = 0;
            gVehicleNameToPrint = req;
            if (gZoneState == 1 || gZoneState == 2)
                gZoneState = 3;
        }
        gLastVehicleName = req;
    }
    if (!gVehNameState)
        return;
    float alpha;
    switch (gVehNameState) {
        case 1:
            if ((float)gVehNameTime > 3000.0f) {
                gVehNameState = 3;
                gVehNameFade = 1000;
            }
            alpha = 255.0f;
            break;
        case 2:
            gVehNameFade += GetTimeElapsedInMilliseconds();
            if (1000.0 < (float)gVehNameFade) {
                gVehNameFade = 1000;
                gVehNameState = 1;
            }
            alpha = (float)(gVehNameFade / 1000.0 * 255.0);
            break;
        case 3:
            gVehNameFade -= GetTimeElapsedInMilliseconds();
            if (gVehNameFade < 0) {
                gVehNameState = 0;
                gVehNameFade = 0;
            }
            alpha = (float)(gVehNameFade / 1000.0 * 255.0);
            break;
        case 4:
            gVehNameFade -= GetTimeElapsedInMilliseconds();
            if (gVehNameFade < 0) {
                gVehNameTime = 0;
                gVehNameState = 2;
                gVehicleNameToPrint = gLastVehicleName;
                gVehNameFade = 0;
            }
            alpha = (float)(gVehNameFade / 1000.0 * 255.0);
            break;
        default:
            alpha = 255.0f;
            break;
    }
    if (gHudMessage[0])
        return;
    gVehNameTime += (int)(__int64)(gTimeStep / 50.0 * 1000.0);
    FontSetProportional(1);
    FontSetBackground(0, 0);
    Func_736c20((float)(SW / 640.0), (float)(gScreenH / 448.0 * 1.5));
    FontSetOrientation(2);
    Font_736d90(0.0f);
    FontSetFontStyle(2);
    FontSetEdge(2);
    unsigned char a = (unsigned char)(int)alpha;
    CRGBA c;
    FontSetColor(*gHudColours.GetRGB(&c, 1, a));
    FontSetDropColor(CRGBA(0, 0, 0, a));
    if (gDisplayHud)
        PrintString((float)(SW - SW / 640.0 * 32.0), (float)(gScreenH - gScreenH / 448.0 * 104.0),
                    gVehicleNameToPrint);
    Func_736c90(0.0f);
}

// the on-screen timer and counters (0xc0fd80), right aligned under the money; flashing for 50 frames when they
// start (or a counter flashes); a counter of type 1 is a bar

// 0x597560
void Func_597560() {
    COnscreenTimer* t = &gOnscreenTimer;
    if (gBigMessage[4][0] && !gHudForceDisplayWithCounters)
        return;
    if (gMsg[0])
        return;
    double h448 = gScreenH / 448.0;
    unsigned char pl = gPlayerIndex;
    float timerY = Func_594c20(1, Func_594c20(pl, (float)(h448 * 148.0), 12), 12);
    float counterY = Func_594c20(1, Func_594c20(pl, (float)(h448 * 20.0 + h448 * 148.0), 12), 12);
    if (gPlayerInfos[1].m_ped) {
        timerY = (float)(timerY + h448 * 72.0);
        counterY = (float)(counterY + h448 * 72.0);
    }
    FontSetProportional(1);
    FontSetBackground(0, 0);
    FontSetScale((float)(SW / 640.0 * 0.5), (float)(gScreenH / 448.0));
    FontSetOrientation(2);
    Font_736d90(0.0f);
    FontSetFontStyle(2);
    Font_736d70((float)(SW / 640.0 * 640.0));
    FontSetEdge(2);
    FontSetDropColor(CRGBA(0, 0, 0, 0xff));
    char shown = t->m_Clock.m_bEnabled;
    if (gPlayerInfos[1].m_ped && !shown)
        gClockShownLastFrame = 0;
    for (int i = 0; i < 4; i++)
        if (!t->m_aCounters[i].m_bEnabled)
            gCounterOnLastFrame[i] = 0;
    if (t->m_bDisplay != 1)
        return;
    unsigned short buf[0x80];
    if (shown == 1) {
        if (!gClockShownLastFrame)
            gClockFlashFrames = 1;
        gClockShownLastFrame = 1;
        if (gClockFlashFrames) {
            gClockFlashFrames++;
            if (gClockFlashFrames > 50)
                gClockFlashFrames = 0;
        }
        CRGBA c;
        FontSetColor(*gHudColours.GetRGBA(&c, 4));
        if ((gFrameCounter & 4) || !gClockFlashFrames) {
            GxtStrcpy(t->m_Clock.m_szDisplayedText, (char*)buf);
            PrintString((float)(SW - SW / 640.0 * 32.0), timerY, (const char*)buf);
            if (t->m_Clock.m_szDescriptionTextKey[0])
                PrintString((float)(SW - SW / 640.0 * 32.0 - SW / 640.0 * 90.0), timerY, gText.Get(t->m_Clock.m_szDescriptionTextKey));
        }
    } else {
        counterY = Func_594c20(pl, (float)(h448 * 148.0), 12);
        if (!((float)gPlayerInfos[1].m_nMaxHealth >= 101.0))
            counterY = (float)(counterY - h448 * 12.0);
        if (gPlayerInfos[1].m_ped)
            counterY = (float)(counterY + h448 * 72.0);
    }
    for (int i = 0; i < 4; i++) {
        COnscreenCounterEntry* c = &t->m_aCounters[i];
        if (c->m_bEnabled != 1)
            continue;
        if (!gCounterOnLastFrame[i] && c->m_bFlashWhenFirstDisplayed == 1)
            gCounterFlashFrames[i] = 1;
        gCounterOnLastFrame[i] = 1;
        if (gCounterFlashFrames[i]) {
            gCounterFlashFrames[i]++;
            if (gCounterFlashFrames[i] > 50)
                gCounterFlashFrames[i] = 0;
        }
        if (!(gFrameCounter & 4) && gCounterFlashFrames[i])
            continue;
        CRGBA col;
        FontSetColor(*gHudColours.GetRGBA(&col, c->m_nColourId));
        double hh = gScreenH / 448.0;
        float y = (float)(hh * (20.0 * hh * i) + counterY);
        if ((short)c->m_nType != 1) {
            GxtStrcpy(c->m_szDisplayedText, (char*)buf);
            PrintString((float)(SW - SW / 640.0 * 32.0), y, (const char*)buf);
        } else {
            short v = (short)atoi(c->m_szDisplayedText);
            CRGBA bg(0, 0, 0, 0);
            CRGBA fg;
            gHudColours.GetRGBA(&fg, c->m_nColourId);
            double ww = (float)SW / 640.0;
            DrawBarChart((float)(SW - ww * 32.0 - ww * 61.0), (float)(hh * 6.0 + y), (unsigned short)(int)(ww * 61.0),
                             (unsigned char)(int)(hh * 9.0), (float)(v / 100.0 * 100.0), 0, 0, 1, fg, bg);
        }
        if (c->m_szDescriptionTextKey[0])
            PrintString((float)(SW - SW / 640.0 * 32.0 - SW / 640.0 * 90.0), y, gText.Get(c->m_szDescriptionTextKey));
    }
}


// the help box (top left): a new text fades in (with the help sound), shows (lines + 3) s (3 s when quick;
// kept while permanent), fades out or into the next; with a stat id the stat name, a +/- bar and the text

// name: Android CHud::DrawHelpText (same slot in CHud::Draw order)
// 0x597b40
void DrawHelpText() {
    if (!gHelpMessage[0]) {
        gHelpState = 0;
        goto empty;
    }
    float kx = (float)(SW / 640.0);
    if (!GxtStrncmp(gHelpMessage, gLastHelpMessage, 0x190)) {
        switch (gHelpState) {
            case 0:
                gHelpState = 2;
                gHelpTime = 0;
                gHelpFade = 0;
                GxtStrncpy(gHelpMessageToPrint, gHelpMessage, 0x190);
                FontSetOrientation(1);
                FontSetJustify(0);
                Font_736d70((float)(SW / 640.0 * 34.0 + SW / 640.0 * 200.0 - SW / 640.0 * 4.0));
                FontSetFontStyle(1);
                FontSetBackground(1, 1);
                Func_736e40(0);
                gHelpLines = (float)(GetNumberLines_738050((float)(SW / 640.0 * 34.0),
                                                           (float)(gScreenH / 448.0 * 28.0),
                                                           gHelpMessageToPrint) +
                                     3);
                Font_736d70((float)SW);
                AudioEngine.ReportFrontendAudioEvent(0x20, 0.0f, 1.0f);
                break;
            case 1:
            case 2:
            case 3:
            case 4:
                gHelpTime = 5;
                gHelpState = 4;
                break;
        }
        GxtStrncpy(gLastHelpMessage, gHelpMessage, 0x190);
    }
    float alpha = 200.0f;
    if (!gHelpState)
        return;
    switch (gHelpState) {
        case 1:
            alpha = 200.0f;
            gHelpFade = 600;
            if (!gHelpMessagePermanent) {
                float t = (float)gHelpTime;
                if (gHelpLines * 1000.0 < t || (gHelpMessageQuick && t > 3000.0f)) {
                    gHelpState = 3;
                    gHelpFade = 600;
                }
            }
            break;
        case 2:
            if (gCamera.m_WideScreenOn)
                break;
            gHelpFade += GetTimeElapsedInMilliseconds() * 2;
            if ((float)gHelpFade > 0.0f) {
                gHelpState = 1;
                gHelpFade = 0;
            }
            alpha = (float)((float)gHelpFade / 1000.0 * 200.0);
            break;
        case 3:
            gHelpFade -= GetTimeElapsedInMilliseconds() * 2;
            if ((float)gHelpFade < 0.0f || gCamera.m_WideScreenOn) {
                gHelpState = 0;
                gHelpFade = 0;
            }
            alpha = (float)((float)gHelpFade / 1000.0 * 200.0);
            break;
        case 4:
            gHelpFade -= GetTimeElapsedInMilliseconds() * 2;
            if ((float)gHelpFade < 0.0f) {
                GxtStrncpy(gHelpMessageToPrint, gLastHelpMessage, 0x190);
                gHelpFade = 0;
                gHelpState = 2;
            }
            alpha = (float)((float)gHelpFade / 1000.0 * 200.0);
            break;
    }
    if (gCutsceneRunning)
        return;
    gHelpTime += (int)(__int64)(gTimeStep / 50.0 * 1000.0);
    Func_736da0(alpha);
    FontSetProportional(1);
    Func_736c20((float)(SW / 640.0 * 0.5199999809265137), (float)(gScreenH / 448.0 * 1.100000023841858));
    unsigned short stat = (unsigned short)gHelpMessageStatId;
    CRGBA c;
    if (!stat) {
        if (gBigMessage[0][0] || gBigMessage[4][0] || gMsg[0])
            goto done;
        FontSetOrientation(1);
        FontSetJustify(0);
        if (gHelpBoxWidth * kx == 200.0 * kx)
            Font_736d70((float)(kx * 34.0 + 200.0 * kx - kx * 4.0));
        else
            Font_736d70((float)((gHelpBoxWidth - 4.0) * kx + kx * 34.0));
        FontSetFontStyle(1);
        FontSetBackground(1, 1);
        Func_736e40(0);
        Func_736eb0(CRGBA(0, 0, 0, (unsigned char)(int)alpha));
        FontSetColor(*gHudColours.GetRGBA(&c, 4));
        unsigned char off = 0;
        if (gCamera.m_WideScreenOn && !gMenu.m_bWidescreenOn)
            off = 0x38;
        double kh = gScreenH / 448.0;
        PrintString((float)(SW / 640.0 * 34.0),
                    (float)(((float)(off + 0x96) - gHelpYOff) * 0.6000000238418579 * kh + kh * 28.0),
                    gHelpMessageToPrint);
        Font_736d70((float)SW);
    } else {
        if (gCamera.m_WideScreenOn)
            goto done;
        if (stat < 10)
            sprintf(gStatNameBuf, "STAT00%d", stat);
        else if (stat < 100)
            sprintf(gStatNameBuf, "STAT0%d", stat);
        else
            sprintf(gStatNameBuf, "STAT%d", stat);
        FontSetOrientation(1);
        FontSetJustify(0);
        Font_736d70((float)SW);
        FontSetFontStyle(1);
        FontSetBackground(1, 1);
        Func_736e40(0);
        unsigned char a = (unsigned char)(int)alpha;
        Func_736eb0(CRGBA(0, 0, 0, a));
        FontSetColor(*gHudColours.GetRGBA(&c, 4));
        double k = SW / 640.0;
        float tw = Func_737a70(gText.Get(gStatNameBuf), 1, 0);
        float barX = (float)(tw + k * 34.0 + k * 10.0);
        Font_736d70((float)(k * 75.0 + barX));
        double kh = gScreenH / 448.0;
        PrintString((float)(SW / 640.0 * 34.0), (float)((150.0 - gHelpYOff) * 0.6000000238418579 * kh + kh * 28.0),
                    gText.Get(gStatNameBuf));
        GxtStrcpy("+", gGxtBuf);
        float v;
        if ((unsigned short)gHelpMessageStatId != 0x150)
            v = Func_56f540((unsigned short)gHelpMessageStatId);
        else {
            int g = FindPlayerPed(-1)->m_playerData->m_nPlayerGroup;
            v = (float)gPedGroups[g].membership.CountFollowers();
        }
        float maxv = (float)(unsigned short)gHelpMessageStatMax;
        float r = (float)(gHelpMessageStatValue / maxv * 100.0);
        if (!(r > 3.0f))
            r = 3.0f;
        float p = (float)(v / maxv * 100.0);
        if (!(p > 2.0f))
            p = 2.0f;
        CRGBA bg, fg;
        bg = *gHudColours.GetRGB(&bg, gHelpMessageToPrint[0] == gGxtBuf[0] ? 1 : 0, a);
        fg = *gHudColours.GetRGB(&fg, 4, a);
        kh = gScreenH / 448.0;
        DrawBarChart(barX, (float)((155.0 - gHelpYOff) * 0.6000000238418579 + kh * 28.0),
                         (unsigned short)(int)(SW / 640.0 * 62.0), (unsigned char)(int)(kh * 12.0), p, (signed char)(int)r,
                         0, 0, fg, bg);
        PrintString((float)(SW / 640.0 * 65.0 + barX),
                    (float)((150.0 - gHelpYOff) * 0.6000000238418579 * kh + kh * 28.0), gHelpMessageToPrint);
        Font_736d70((float)SW);
    }
done:
    Func_736da0(255.0f);
    return;
empty:
    return;
}
// the script's text lines (0x60 of 0x44 bytes at 0xb08d40, CTheScripts' intro texts) of this pass (before /
// after the fade): scale +0, colour +8, justify +0xc, centre +0xd, background +0xe, wrap +0x10, centre size
// +0x14, background colour +0x18, proportional +0x1c, drop colour +0x1d, shadow +0x21, edge +0x22, pass +0x23,
// right +0x24, font +0x28, x / y (640x448) +0x2c, key +0x34, numbers +0x3c / +0x40

// 0x5985a0
void Func_5985a0(int beforeFade) {
    DrawScriptSprites((char)beforeFade);
    tScriptText* p = &IntroTextLines[0];
    for (int n = 0x60; n != 0; n--, p++) {
        tScriptText* l = p;
        if (!l->GXTKey[0] || (char)l->IsDrawBeforeFade != (char)beforeFade)
            continue;
        FontSetScale((float)(l->Scale[0] * (gScreenW / 640.0)), (float)(gScreenH / 448.0 * l->Scale[1] * 0.5));
        FontSetColor(*(CRGBA*)l->Color);
        FontSetJustify(l->Justify);
        FontSetOrientation(l->HasRightJustify ? 2 : l->IsCentered ? 0
                                                           : 1);
        Font_736d70((float)(gScreenW / 640.0 * l->WrapX));
        FontSetCentreSize((float)(gScreenW / 640.0 * l->CentreSize));
        FontSetBackground(l->HasBg, 0);
        Func_736eb0(*(CRGBA*)l->BgColor);
        FontSetProportional(l->IsProportional);
        FontSetDropColor(*(CRGBA*)l->DropShadowColor);
        if (l->TextEdge)
            FontSetEdge(l->TextEdge);
        else
            Func_736e40(l->DropShadow);
        FontSetFontStyle(l->FontStyle);
        const char* t = gText.Get(l->GXTKey);
        char buf[0x190];
        InsertNumbers(t, l->NumberToInsert1, l->NumberToInsert2, -1, -1, -1, -1, buf);
        ExpandKeyTokens(buf);
        float y = (float)(gScreenH - (448.0 - l->Pos[1]) * (gScreenH / 448.0));
        float x = (float)(gScreenW - (640.0 - l->Pos[0]) * (gScreenW / 640.0));
        PrintString(x, y, buf);
        FontSetEdge(0);
    }
}

// the subtitle (0xc36168): grey on black-shadowed font 1, centred; in cutscenes (0xbfc485) wide near the
// bottom, else above the radar row (narrower with 0xc36302) or at the script-set position; a subtitle shown
// in a cutscene is cleared once it ends

// 0x598790
void Func_598790() {
    if (!gHudMessage[0])
        return;
    if (gBigMessage[2][0] && !(char)CGameLogic::IsCoopGameGoingOn())
        return;
    if (gVehNameState)
        gVehNameState = 3;
    if (gZoneState)
        gZoneState = 3;
    FontSetBackground(0, 0);
    Func_736eb0(CRGBA(0, 0, 0, 0x80));
    FontSetOrientation(0);
    FontSetProportional(1);
    Func_736e40(0);
    FontSetFontStyle(1);
    FontSetColor(CRGBA(0xe1, 0xe1, 0xe1, 0xff));
    Func_736e40(2);
    FontSetDropColor(CRGBA(0, 0, 0, 0xff));
    float x, y;
    if (gCamera.m_WideScreenOn) {
        gSubtitleDrawnInCutscene = 1;
        if (!gMenu.m_bShowSubtitles && gCutsceneRunning)
            goto done; // the original shares the last Func_736e40(0) call with the normal path
        FontSetCentreSize((float)gScreenW - (float)gScreenW / 640.0 * 60.0);
        FontSetScale((float)gScreenW / 640.0 * (float)0.44999998807907104, (float)gScreenH / 448.0 * (float)0.8999999761581421);
        y = (float)gScreenH - (float)gScreenH / 448.0 * (float)80.0;
        x = (float)(gScreenW / 2);
    } else {
        if (gSubtitleDrawnInCutscene)
            gHudMessage[0] = 0;
        gSubtitleDrawnInCutscene = 0;
        Func_736c20((float)gScreenW / 640.0 * (float)0.44999998807907104, (float)gScreenH / 448.0 * (float)0.8999999761581421);
        float ky = (float)gScreenH / 448.0;
        float kx = (float)gScreenW / 640.0;
        if (gUseMessageFormatting) {
            FontSetCentreSize((float)gMessageWidth * kx);
            y = (float)gScreenH - (float)105.0 * ky - (ky + ky);
            x = (float)gMessageCentre * kx;
        } else {
            float left = kx * (float)140.0 + (float)8.0 * kx;
            float span = (float)gScreenW - kx * (float)20.0 - (float)8.0 * kx - left;
            y = (float)gScreenH - ky * (float)105.0 - (ky + ky);
            if (!g_c36302) {
                FontSetCentreSize(span);
                x = span * (float)0.5 + left;
            } else {
                Func_736c20(kx * (float)0.44999998807907104 * (float)0.800000011920929, ky * (float)0.8999999761581421);
                FontSetCentreSize(span * (float)0.800000011920929);
                x = kx * (float)40.0 + span * (float)0.5 + left;
            }
        }
    }
    PrintString(x, y, gHudMessage);
done:
    Func_736e40(0);
}

// the slot 0 text (0xc35de8) at the screen centre (10 of 448 above the middle; 25 lower with a slot 2 / 4
// text, 15 higher when it takes several lines): placed on its first frame, then it slides / fades in,
// holds 120 frames and fades out

// 0x598c10
void Func_598c10() {
    static float y = (float)(gScreenH / 2) - (float)gScreenH / 448.0 * 10.0;
    if (!gBigMessage[0][0]) {
        gBigMessageInUse[0] = 0.0f;
        return;
    }
    float k = (float)(gScreenH / 448.0);
    if (gBigMessageInUse[0] == 0.0f) {
        g_c354f0_598 = -60.0f;
        gBigMessageInUse[0] = 1.0f;
        g_c354d4_598 = 0.0f;
        if (gBigMessage[3][0] || gBigMessage[5][0])
            y = (float)((float)(gScreenH / 2) - k * 10.0 + k * 25.0);
        else if (gBigMessage[2][0])
            y = (float)((float)(gScreenH / 2) - k * 10.0);
        else if (GetNumberLines_738050((float)(SW / 2), (float)((float)(gScreenH / 2) - k * 10.0), gBigMessage[0]) > 1)
            y = (float)((float)(gScreenH / 2) - k * 10.0 - k * 15.0);
        else
            y = (float)((float)(gScreenH / 2) - k * 10.0);
        return;
    }
    FontSetBackground(0, 0);
    FontSetScale((float)(SW / 640.0 * 1.3), (float)(gScreenH / 448.0 * 1.8));
    FontSetProportional(1);
    FontSetJustify(0);
    FontSetOrientation(0);
    FontSetCentreSize((float)(SW / 640.0 * 590.0));
    FontSetFontStyle(3);
    FontSetEdge(2);
    FontSetDropColor(CRGBA(0, 0, 0, (unsigned char)(int)g_c354d4_598));
    CRGBA c;
    FontSetColor(*gHudColours.GetRGB(&c, 6, (unsigned char)(int)g_c354d4_598));
    int w = SW;
    if ((float)(w - 20) > g_c354f0_598) {
        float d = (float)((float)(unsigned)(int)(gTimeStep / 50.0 * 1000.0) * 0.30000001192092896);
        g_c354f0_598 = g_c354f0_598 + d;
        g_c354d4_598 = d + g_c354d4_598;
        if (g_c354d4_598 > 255.0)
            g_c354d4_598 = 255.0f;
    } else {
        gBigMessageInUse[0] = gTimeStep + gBigMessageInUse[0];
        if (!(gBigMessageInUse[0] < 120.0)) {
            gBigMessageInUse[0] = 120.0f;
            g_c354d4_598 = (float)(g_c354d4_598 - (float)GetTimeElapsedInMilliseconds() * 0.30000001192092896);
        }
        if (!(0.0f < g_c354d4_598)) {
            g_c354d4_598 = 0.0f;
            gBigMessage[0][0] = 0;
        }
    }
    PrintString((float)(w / 2), y, gBigMessage[0]);
}

// the slot 2 text (0xc35ee8) fading in at the screen centre, 30 (of 448) above the middle

// 0x599020
void Func_599020() {
    if (gBigMessage[2][0]) {
        static float y = (float)(gScreenH / 2) - (float)gScreenH / 448.0 * 30.0;
        if (gBigMessageInUse[2] == 0.0f) {
            gBigMessageInUse[2] = 1.0f;
            g_c354dc_599 = 0.0f;
            if (gVehNameState)
                gVehNameState = 0;
            if (gZoneState)
                gZoneState = 0;
            // the original computes y twice here (gBigMessage picks which copy); the copies are identical
            if (gBigMessage[0][0]) {
                y = (float)(gScreenH / 2) - (float)gScreenH / 448.0 * 30.0;
                return;
            }
            y = (float)(gScreenH / 2) - (float)gScreenH / 448.0 * 30.0;
            return;
        }
        g_c354dc_599 += (float)(unsigned)(gTimeStep / 50.0 * 1000.0) * (double)0.4f;
        if (g_c354dc_599 > 255.0)
            g_c354dc_599 = 255.0f;
        FontSetBackground(0, 0);
        FontSetScale((float)(SW / 640.0 * 2.1f), (float)(gScreenH / 448.0 * 2.1f));
        FontSetProportional(1);
        FontSetJustify(0);
        FontSetOrientation(0);
        FontSetFontStyle(0);
        FontSetEdge(3);
        FontSetDropColor(CRGBA(0, 0, 0, (unsigned char)g_c354dc_599));
        {
            unsigned int c; // GetRGB fills the four colour bytes
            FontSetColor(*gHudColours.GetRGB((CRGBA*)&c, 4, (unsigned char)g_c354dc_599));
        }
        PrintStringFromBottom_738290((float)(SW / 2), y, gBigMessage[2]);
        return;
    }
    gBigMessageInUse[2] = 0.0f;
}

// big messages (the per-style texts at 0xc35e68): style 3 in the pass a == 0xabb8f6 (unless style 0 shows),
// then in the after-fade pass styles 5 and 2, and style 4 once its timer 0xc354c8 has run out, sliding
// through the states 0xc36304 (offset 0xc354cc)

// 0x5992a0
void Func_5992a0(int a) {
    char after = (char)a;
    if (after == gDrawOddJobTitleBeforeFade && !gBigMessage[1][0] && gBigMessage[4][0]) {
        BigMsgFont_599(0.6f, 1.35f, 350.0f, 2, 6);
        PrintStringFromBottom_738290((float)(SW / 2), (float)(SH / 448.0 * 140.0), gBigMessage[4]);
    }
    if (!after)
        return;
    if (gBigMessage[6][0]) {
        BigMsgFont_599(1.0f, 1.8f, 500.0f, 3, 3);
        PrintString((float)(SW / 2), (float)(SH / 448.0 * 60.0), gBigMessage[6]);
    }
    if (gBigMessage[3][0]) {
        BigMsgFont_599(0.6f, 1.35f, 500.0f, 2, 6);
        PrintString((float)(SW / 2), (float)(SH / 448.0 * 155.0), gBigMessage[3]);
    }
    if (gOddJob2OffTimer > 0.0f)
        gOddJob2OffTimer = gOddJob2OffTimer - (float)(unsigned)(int)(gTimeStep / 50.0 * 1000.0);
    if (!gBigMessage[5][0] || gOddJob2OffTimer > 0.0f)
        return;
    switch (gOddJob2On) {
        case 0:
            gOddJob2XOffset = 380.0f;
            gOddJob2On = 1;
            break;
        case 1:
            if (gOddJob2XOffset > 2.0f) {
                float d = (float)(gOddJob2XOffset / 6.0);
                if (40.0f < d)
                    d = 40.0f;
                gOddJob2XOffset = gOddJob2XOffset - d;
            } else {
                gOddJob2On = 2;
                gOddJob2Timer = 0;
            }
            break;
        case 2:
            gOddJob2Timer += (short)GetTimeElapsedInMilliseconds();
            if (gOddJob2Timer > 1500)
                gOddJob2On = 3;
            break;
        case 3: {
            float d = (float)(gOddJob2XOffset / 5.0);
            if (!(d >= 30.0))
                d = 30.0f;
            gOddJob2XOffset = gOddJob2XOffset - d;
            if (-380.0f > gOddJob2XOffset) {
                gOddJob2OffTimer = 5000.0f;
                gOddJob2On = 0;
            }
            break;
        }
    }
    if (gBigMessage[1][0])
        return;
    FontSetBackground(0, 0);
    Func_736c20((float)(SW / 640.0 * 0.6000000238418579), (float)(SH / 448.0 * 1.350000023841858));
    FontSetOrientation(0);
    FontSetProportional(1);
    FontSetCentreSize((float)(SW / 640.0 * 500.0));
    FontSetFontStyle(2);
    FontSetEdge(2);
    CRGBA c(0, 0, 0, 0xff);
    FontSetDropColor(c);
    FontSetColor(*gHudColours.GetRGBA(&c, 4));
    PrintString((float)(SW / 2), (float)(SH / 448.0 * 217.0), gBigMessage[5]);
}

// the text at 0xc35e68, bottom right: on its first frame the help box is cleared; it slides in from -60,
// shows 120 frames (0xc35510 counts the time step), then fades by the frame time and ends

// 0x5998d0
void Func_5998d0() {
    if (gBigMessage[1][0]) {
        if (gBigMessageInUse[1] == 0.0f) {
            g_c354f4_599 = -60.0f;
            gZoneState = 0;
            gBigMessageInUse[1] = 1.0f;
            gNameFade = 0;
            SetHelpMessage(0, 1, 0, 0);
            return;
        }
        FontSetBackground(0, 0);
        FontSetProportional(1);
        Font_736d90(0.0f);
        FontSetOrientation(2);
        FontSetFontStyle(3);
        Func_736c20((float)(SW / 640.0 * 0.949999988079071), (float)(gScreenH / 448.0 * 1.2999999523162842));
        if (g_c354f4_599 < (float)(SW - 20)) {
            g_c354f4_599 = (float)((float)(unsigned)(gTimeStep / 50.0 * 1000.0) * 0.30000001192092896 + g_c354f4_599);
            g_c354d8_599 = 255.0f;
        } else {
            gBigMessageInUse[1] = gTimeStep + gBigMessageInUse[1];
            if (gBigMessageInUse[1] >= 120.0) {
                gBigMessageInUse[1] = 120.0f;
                g_c354d8_599 = (g_c354d8_599 - (float)GetTimeElapsedInMilliseconds());
            }
            if (g_c354d8_599 <= 0.0f) {
                g_c354d8_599 = 0.0f;
                gBigMessage[1][0] = 0;
                gBigMessageInUse[1] = 0.0f;
            }
        }
        FontSetEdge(2);
        FontSetDropColor(CRGBA(0, 0, 0, (unsigned char)g_c354d8_599));
        {
            unsigned int c; // uninitialised out-param of GetRGB (sic: no ctor in the original)
            FontSetColor(*gHudColours.GetRGB((CRGBA*)&c, 6, (unsigned char)g_c354d8_599));
        }
        PrintStringFromBottom_738290((float)(SW - SW / 640.0 * 20.0),
                                     (float)(gScreenH - gScreenH / 448.0 * 115.0), gBigMessage[1]);
        FontSetEdge(0);
    } else {
        gBigMessageInUse[1] = 0.0f;
    }
}

// HUD-layer draw (skipped while 0xc0fd3a is set)

// 0x599b80
void Func_599b80() {
    RwRenderStateSet(9, 1);
    RwRenderStateSet(2, 3);
    RwRenderStateSet(0xc, 0);
    if (gUserPause || gReplayMode == 1 || gTakePhoto)
        return;
    if ((!FindPlayerVehicle(-1, false) || (FindPlayerVehicle(-1, false)->m_nVehicleSubType != 4 &&
                                     FindPlayerVehicle(-1, false)->m_nVehicleSubType != 3)) &&
        !gCutsceneProcessing && !gMenu.InOptionsMenu && !gCamera.m_WideScreenOn && !gHudDontDisplayAreaName)
        Func_596e00();
    if (!gBigMessage[0][0])
        Func_5985a0(0);
    if (!gDrawSubtitlesBeforeFade)
        Func_598790();
    Func_5998d0();
    Func_5992a0(0);
}

// the weapon icon (top right): the weapon model's "ICON" texture, or the fist sprite (with the given alpha)

// 0x599ee0
void Func_599ee0(CPed* ped, int x, int y, float alpha) {
    RwRenderStateSet(9, 2);
    int model = GetWeaponInfo(ped->m_weapons[ped->m_currentWeaponSlot].type, 1)->model;
    if (model > 0) {
        CBaseModelInfo* mi = gModelInfos[model];
        int txd = mi->m_nTxdIndex;
        CTxdDef* slot = gTxdPool->flags[txd].free ? 0 : &gTxdPool->objects[txd];
        void* dict = slot->txd;
        if (dict) {
            char** tex = (char**)FindTextureByKey(dict, AppendKey(mi->m_nKey, "ICON"));
            if (tex) {
                RwRenderStateSet(6, 0);
                RwRenderStateSet(1, (intptr_t)*tex);
                float z = gNearClip;
                float h = SH / 448.0 * 58.0 * 0.5;
                float w = SW / 640.0 * 47.0 * 0.5;
                DrawSprite(w + x, h + y, z + 1.0f, w, h, 0xff, 0xff, 0xff, 0xff, 1.0f / (z + 1.0f), 0xff, 0, 0);
                RwRenderStateSet(8, 0);
            }
        }
    } else {
        CRect rc;
        float fx = x, fy = y;
        rc.left = fx;
        rc.top = fy;
        rc.right = SW / 640.0 * 47.0 + fx;
        rc.bottom = SH / 448.0 * 58.0 + fy;
        gFistSprite[0].DrawTexturedRect(rc, CRGBA(0xff, 0xff, 0xff, (unsigned char)alpha));
    }
}

// the wanted stars (top right): the 6 stars fade in when the level changes, hold 10 s and fade out; a star of
// the level flashes during the 2 s after the last crime; stars above it flash in the "chaos" colour (up to
// +0x30) or show as a faint outline

// name: Android CWidgetPlayerInfo::DrawWanted
// 0x59a0f0
void DrawWanted() {
    int level = FindPlayerWanted(-1)->m_WantedLevel;
    int chaos = FindPlayerWanted(-1)->m_WantedLevelBeforeParole;
    float alpha = 255.0f;
    int time = gWantedTimer, fade = gWantedFadeTimer, state = gWantedState;
    bool changed = gLastWanted != level;
    if (changed) {
        if (state == 0)
            fade = 0;
        if (state == 0 || state == 1 || state == 3) {
            time = 5;
            state = 2;
        }
    }
    if (state != 0 && state != 5) {
        switch (state) {
            case 1:
                alpha = 255.0f;
                fade = 1000;
                if ((float)time > 10000.0f) {
                    state = 3;
                    fade = 3000;
                }
                break;
            case 2:
                fade += GetTimeElapsedInMilliseconds();
                if (1000.0 < (float)fade) {
                    fade = 1000;
                    state = 1;
                }
                alpha = (float)(fade / 1000.0 * 255.0);
                break;
            case 3:
                fade -= GetTimeElapsedInMilliseconds();
                if (!((float)fade >= 0.0f)) {
                    fade = 0;
                    state = 0;
                }
                alpha = (float)(fade / 1000.0 * 255.0);
                break;
        }
        time += (int)(__int64)(gTimeStep / 50.0 * 1000.0);
    }
    gWantedState = state;
    gWantedTimer = time;
    gWantedFadeTimer = fade;
    if (!(0.0f <= alpha))
        alpha = 0.0f;
    if (!(alpha <= 255.0))
        alpha = 255.0f;
    if (changed) {
        gLastWanted = level;
        gStarsShown_c36338 = 0;
    } else {
        gStarsShown_c36338 = 1;
    }
    if (!state)
        return;
    double w640 = SW / 640.0, h448 = SH / 448.0;
    FontSetBackground(0, 0);
    FontSetScale((float)(w640 * 0.6050000190734863), (float)(h448 * 1.2100000381469727));
    FontSetOrientation(2);
    FontSetProportional(1);
    FontSetFontStyle(0);
    unsigned short star[2] = {0x5d, 0};
    unsigned short buf[10];
    GxtStrcpy((const char*)star, (char*)buf);
    float x = (float)(SW - w640 * 29.0);
    if (!(level > 0 && gStarsShown_c36338) && chaos <= 0)
        return;
    unsigned char a = (unsigned char)(int)alpha;
    for (int i = 0; i < 6; i++) {
        FontSetEdge(1);
        FontSetDropColor(CRGBA(0, 0, 0, a));
        FontSetScale((float)(SW / 640.0 * 0.6050000190734863), (float)(SH / 448.0 * 1.2100000381469727));
        if (i < level) {
            if (gTimeMs > FindPlayerWanted(-1)->m_LastTimeWantedLevelChanged + 2000 || (gFrameCounter & 4)) {
                CRGBA c;
                FontSetColor(*gHudColours.GetRGB(&c, 6, a));
                double hh = SH / 448.0;
                float y = (float)(114.0 * hh);
                if (!((float)gPlayerInfos[gPlayerIndex].m_nMaxHealth >= 101.0))
                    y = (float)(y - hh * 12.0);
                PrintString(x, y, (const char*)buf);
            }
        } else if (i < chaos && (gFrameCounter & 4)) {
            FontSetColor(CRGBA((unsigned char)(int)(gChaosColour_c36354[0] * 0.800000011920929),
                                      (unsigned char)(int)(gChaosColour_c36354[1] * 0.800000011920929),
                                      (unsigned char)(int)(gChaosColour_c36354[2] * 0.800000011920929), a));
            PrintString(x, Func_594c20(gPlayerIndex, (float)(SH / 448.0 * 114.0), 12), (const char*)buf);
        } else {
            FontSetEdge(0);
            FontSetColor(CRGBA(0, 0, 0, (unsigned char)(int)(alpha * 0.699999988079071)));
            FontSetScale((float)(SW / 640.0 * 0.6050000190734863 * 1.2000000476837158),
                         (float)(SH / 448.0 * 1.2100000381469727 * 1.2000000476837158));
            double hh = SH / 448.0;
            float y = (float)(Func_594c20(gPlayerIndex, (float)(hh * 114.0), 12) - (hh + hh));
            PrintString(x, y, (const char*)buf);
        }
        x = (float)(x - SW / 640.0 * 18.0);
    }
    FontSetEdge(0);
}

// the crosshair: the sniper scope (4 mirrored quarters of sprite 0xc36310 around the scope centre), the
// weapon model's "CROSSHAIR" texture or the default one at the screen centre, or the plain 4-quarter ring

// name: Android CHud::DrawCrossHairs (first part drawn by CHud::Draw)
// 0x59a7f0
void DrawCrossHairs() {
    CRect rc;
    CPlayerPed* ped = gPlayerInfos[gPlayerIndex].m_ped;
    short mode = CAMMODE_59A;
    bool show = false;
    bool scope = false;
    if (mode == 7 || mode == 0x10 || mode == 8 || mode == 0x33 || mode == 0x22 || mode == 0x2d || mode == 0x2e) {
        if (mode == 0x10 && FindPlayerVehicle(-1, false) &&
            (FindPlayerVehicle(-1, false)->m_modelIndex == 0x208 ||
             FindPlayerVehicle(-1, false)->m_modelIndex == 0x1a9))
            show = true;
        if (CAMMODE_59A != 0x10 && ped && !ped->m_weapons[ped->m_currentWeaponSlot].IsTypeMelee())
            show = true;
    }
    mode = CAMMODE_59A;
    if (mode == 0x2a || mode == 0x28 || mode == 0x34 || mode == 0x27)
        scope = true;
    if (!ped->m_pTargetedObject && (ped->m_playerData->m_nPlayerFlags & 8) &&
        (!ped->m_intelligence->GetTaskUseGun() ||
         !((CTaskSimpleUseGun*)ped->m_intelligence->GetTaskUseGun())->field_e)) {
        short m = CAMMODE_59A;
        if ((m == 0x35 || m == 0x37 || m == 0x41) && ped->m_pedState != 0x3b && ped->m_pedState != 0x39) {
            int w = WEAPON_59A(ped);
            if ((w >= 0x16 && w <= 0x1f) || w == 0x20 || w == 0x21 || w == 0x26 || w == 0x25) {
                if (m == 0x35 && gCamera.m_bTransitionState)
                    scope = false;
                else
                    scope = true;
            }
        }
    }
    if (!show && !scope && !gDrawCrossHair)
        return;
    RwRenderStateSet(9, 2);
    RwRenderStateSet(8, 0);
    if (scope && (CAMMODE_59A == 0x35 || CAMMODE_59A == 0x37 || CAMMODE_59A == 0x41)) {
        float x = SW * g3rdPersonCHairMultX;
        float y = SH * g3rdPersonCHairMultY;
        float f = ((CPed*)ped)->GetCrosshairScale();
        if (f == 0.2f) {
            Set_59a(rc, x - 1.0f, y - 1.0f, x + 1.0f, y + 1.0f);
            DrawRect(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
        }
        float w = f * (SW / 640.0) * 64.0;
        float h = SH / 448.0 * 64.0 * f;
        float l = x + w * 0.5 - w;
        float t = y + h * 0.5 - h;
        float r = l + w * 0.5;
        float b = h * 0.5 + t;
        Set_59a(rc, l, t, r, b);
        gFistSprite[1].DrawTexturedRect(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
        Set_59a(rc, l + w, t, r, b);
        gFistSprite[1].DrawTexturedRect(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
        Set_59a(rc, l, t + h, r, b);
        gFistSprite[1].DrawTexturedRect(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
        Set_59a(rc, l + w, t + h, r, b);
        gFistSprite[1].DrawTexturedRect(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
    } else if (gDrawCrossHair == 2 || (CAMMODE_59A != 0x22 && CAMMODE_59A != 0x2a && CAMMODE_59A != 0x29 &&
                                 CAMMODE_59A != 0x2d)) {
        RwRenderStateSet(9, 2);
        float w, h, ox, oy;
        char** tex;
        if (WEAPON_59A(FindPlayerPed(-1)) == 0x2b || WEAPON_59A(FindPlayerPed(-1)) == 0x22 || gDrawCrossHair == 2) {
            if (WEAPON_59A(FindPlayerPed(-1)) == 0x2b || gDrawCrossHair == 2) {
                w = SW / 640.0 * 256.0;
                h = SH / 448.0 * 192.0;
            } else {
                w = SW / 640.0 * 210.0;
                h = SH / 448.0 * 210.0;
            }
            oy = ox = 0.0f;
            int model = GetWeaponInfo(WEAPON_59A(ped), 1)->model;
            if (model <= 0)
                goto done;
            CBaseModelInfo* mi = gModelInfos[model];
            int txd = mi->m_nTxdIndex;
            CTxdDef* slot = gTxdPool->flags[txd].free ? 0 : &gTxdPool->objects[txd];
            void* dict = slot->txd;
            if (!dict)
                goto done;
            tex = (char**)FindTextureByKey(dict, AppendKey(mi->m_nKey, "CROSSHAIR"));
        } else {
            if (CAMMODE_59A != 8 && CAMMODE_59A != 0x10 && CAMMODE_59A != 0x28 && CAMMODE_59A != 0x33 &&
                CAMMODE_59A != 0x34)
                goto done;
            w = SW / 640.0 * 24.0;
            h = SH / 448.0 * 24.0;
            ox = SW / 640.0 * 20.0;
            oy = SH / 448.0 * 20.0;
            tex = (char**)gFistSprite[2].m_pTexture; // the default crosshair texture: gFistSprite[2]'s slot (+0x8)
        }
        if (tex) {
            RwRenderStateSet(6, 0);
            RwRenderStateSet(2, 3);
            RwRenderStateSet(1, (intptr_t)*tex);
            float z = gNearClip;
            DrawSprite(SW / 2 - w * 0.5 - ox, SH / 2 - h * 0.5 - oy, z + 1.0, w * 0.5, h * 0.5, 0xff, 0xff, 0xff, 0xff,
                           0.01f, 0xff, 0, 0);
            DrawSprite(SW / 2 + w * 0.5 + ox, SH / 2 - h * 0.5 - oy, z + 1.0, w * 0.5, h * 0.5, 0xff, 0xff, 0xff, 0xff,
                           0.01f, 0xff, 1, 0);
            DrawSprite(SW / 2 - w * 0.5 - ox, SH / 2 + h * 0.5 + oy, z + 1.0, w * 0.5, h * 0.5, 0xff, 0xff, 0xff, 0xff,
                           0.01f, 0xff, 0, 1);
            DrawSprite(SW / 2 + w * 0.5 + ox, SH / 2 + h * 0.5 + oy, z + 1.0, w * 0.5, h * 0.5, 0xff, 0xff, 0xff, 0xff,
                           0.01f, 0xff, 1, 1);
            RwRenderStateSet(8, 0);
        }
    } else {
        float w = SW / 640.0 * 64.0;
        float h = SH / 448.0 * 64.0;
        float l = SW / 2 - w * 0.5;
        float t = SH / 2 - h * 0.5;
        float r = w * 0.5 + l;
        float b = t + h * 0.5;
        Set_59a(rc, l, t, r, b);
        gFistSprite[1].DrawTexturedRect(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
        Set_59a(rc, l + w, t, r, b);
        gFistSprite[1].DrawTexturedRect(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
        Set_59a(rc, l, t + h, r, b);
        gFistSprite[1].DrawTexturedRect(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
        Set_59a(rc, l + w, t + h, r, b);
        gFistSprite[1].DrawTexturedRect(rc, CRGBA(0xff, 0xff, 0xff, 0xff));
    }
done:
    RwRenderStateSet(10, 5);
    RwRenderStateSet(11, 6);
    RwRenderStateSet(8, 1);
}

// fade records (state 0 hidden, 1 shown, 2 fading in, 3 fading out, 5 off; fade 0-1000; shown time)
// a HUD element's fade: changed values restart the fade-in, shown ones fade out after 10 s
// the player info: the clock, the health/armour/breath bars, the money and the weapon icon/ammo (for both
// players), each faded in when its value changes

// name: Android CWidgetPlayerInfo (Draw: clock, bars, money, weapon)
// 0x59b2f0
void DrawPlayerInfo() {
    unsigned short gxt[100];
    char str[200];
    CPlayerPed* ped = gPlayerInfos[gPlayerIndex].m_ped;
    if (gHudDrawClock == 1) {
        FontSetBackground(0, 0);
        FontSetScale(SW / 640.0 * 0.550000011920929, SH / 448.0 * 1.100000023841858);
        FontSetProportional(0);
        FontSetFontStyle(3);
        FontSetOrientation(2);
        Font_736d90(0.0f);
        FontSetEdge(2);
        FontSetDropColor(CRGBA(0, 0, 0, 0xff));
        sprintf(str, "%02d:%02d", gClockHours, gClockMinutes);
        GxtStrcpy(str, (char*)gxt);
        CRGBA c;
        FontSetColor(*gHudColours.GetRGBA(&c, 4));
        PrintString(SW - SW / 640.0 * 32.0, SH / 448.0 * 22.0, (const char*)gxt);
        FontSetEdge(0);
    }

    int id = gPlayerIndex;
    int state = gEnergyLostState, fade = gEnergyLostFadeTimer, time = gEnergyLostTimer;
    int health = gPlayerInfos[id].m_nLastTimeEnergyLost;
    if (health != gLastTimeEnergyLost) {
        FADERESET_59B(state, fade, time)
        FADESTEP_59B(state, fade, time, (void)0, (void)0)
        gLastTimeEnergyLost = health;
    } else {
        FADESTEP_59B(state, fade, time, (void)0, (void)0)
    }
    gEnergyLostFadeTimer = fade;
    gEnergyLostTimer = time;
    gEnergyLostState = state;
    if (state) {
        Func_595410(id, (int)(SW - SW / 640.0 * 141.0), (int)Func_594c20(gPlayerIndex, SH / 448.0 * 77.0, 10));
        if (gPlayerInfos[1].m_ped)
            Func_595410(1, (int)(SW - SW / 640.0 * 141.0),
                              (int)Func_594c20(1, Func_594c20(gPlayerIndex, SH / 448.0 * 194.0, 12), 12));
        unsigned char p = gPlayerIndex;
        Func_5951d0(p, (int)(SW - SW / 640.0 * 94.0), (int)Func_594c20(p, SH / 448.0 * 48.0, 3));
        if (gPlayerInfos[1].m_ped)
            Func_5951d0(1, (int)(SW - SW / 640.0 * 94.0),
                              (int)Func_594c20(1, Func_594c20(gPlayerIndex, SH / 448.0 * 164.0, 12), 12));
        bool breath = false, breath2 = false;
        CVehicle* v;
        if (ped->m_intelligence->GetTaskSwim() ||
            ((ped->m_nPedFlags & 0x100) && (v = ped->m_pVehicle) && (v->m_physicalFlags & 0x100) &&
             (v->m_vehicleFlagBytes[3] & 0x40)) ||
            (GetStatModifier(8) > ped->m_playerData->m_fBreath &&
             gBreathBarDueTime + 500 > gTimeMs)) {
            breath = true;
            gBreathBarDueTime = gTimeMs;
        }
        if (gPlayerInfos[1].m_ped &&
            (gPlayerInfos[1].m_ped->m_intelligence->GetTaskSwim() ||
             ((gPlayerInfos[1].m_ped->m_nPedFlags & 0x100) && (v = gPlayerInfos[1].m_ped->m_pVehicle) &&
              (v->m_physicalFlags & 0x100) && (v->m_vehicleFlagBytes[3] & 0x40)) ||
             GetStatModifier(8) > gPlayerInfos[1].m_ped->m_playerData->m_fBreath)) {
            breath2 = true;
            gBreathBarDueTime = gTimeMs;
        }
        if (breath) {
            unsigned char p = gPlayerIndex;
            Func_5952f0(p, (int)(SW - SW / 640.0 * 94.0), (int)Func_594c20(p, SH / 448.0 * 62.0, 6));
        }
        if (breath2 && gPlayerInfos[1].m_ped)
            Func_5952f0(1, (int)(SW - SW / 640.0 * 94.0),
                              (int)Func_594c20(1, Func_594c20(gPlayerIndex, SH / 448.0 * 179.0, 12), 12));
    }

    float alpha = 255.0f;
    int money = gPlayerInfos[gPlayerIndex].m_nDisplayMoney;
    state = gDisplayScoreState, fade = gDisplayScoreFadeTimer, time = gDisplayScoreTimer;
    if (gLastDisplayScore != money) {
        FADERESET_59B(state, fade, time)
        FADESTEP_59B(state, fade, time, alpha = 255.0f, alpha = fade / 1000.0 * 255.0)
        gDisplayScoreState = state;
        gDisplayScoreTimer = time;
        gDisplayScoreFadeTimer = fade;
        FADECLAMP_59B(alpha)
        gLastDisplayScore = money;
    } else {
        FADESTEP_59B(state, fade, time, alpha = 255.0f, alpha = fade / 1000.0 * 255.0)
        gDisplayScoreState = state;
        gDisplayScoreTimer = time;
        gDisplayScoreFadeTimer = fade;
        FADECLAMP_59B(alpha)
    }
    if (state) {
        unsigned char a;
        CRGBA c;
        if (money >= 0) {
            a = (unsigned char)alpha;
            FontSetColor(*gHudColours.GetRGB(&c, 1, a));
            int m = gPlayerInfos[gPlayerIndex].m_nDisplayMoney;
            sprintf(str, "$%08d", m < 0 ? -m : m);
        } else {
            a = (unsigned char)alpha;
            FontSetColor(*gHudColours.GetRGB(&c, 0, a));
            int m = gPlayerInfos[gPlayerIndex].m_nDisplayMoney;
            sprintf(str, "-$%07d", m < 0 ? -m : m);
        }
        GxtStrcpy(str, (char*)gxt);
        FontSetProportional(0);
        FontSetBackground(0, 0);
        FontSetScale(SW / 640.0 * 0.550000011920929, SH / 448.0 * 1.100000023841858);
        FontSetOrientation(2);
        Font_736d90(0.0f);
        FontSetFontStyle(3);
        Func_736e40(0);
        FontSetEdge(2);
        FontSetDropColor(CRGBA(0, 0, 0, a));
        PrintString(SW - SW / 640.0 * 32.0, Func_594c20(gPlayerIndex, SH / 448.0 * 89.0, 12),
                    (const char*)gxt);
        FontSetEdge(0);
    }

    alpha = 255.0f;
    state = gWeaponState, fade = gWeaponFadeTimer, time = gWeaponTimer;
    if (gLastWeapon != WEAPON_59A(ped)) {
        FADERESET_59B(state, fade, time)
        FADESTEP_59B(state, fade, time, alpha = 255.0f, alpha = fade / 1000.0 * 255.0)
        gWeaponState = state;
        gWeaponTimer = time;
        gWeaponFadeTimer = fade;
        FADECLAMP_59B(alpha)
        gLastWeapon = WEAPON_59A(ped);
    } else {
        FADESTEP_59B(state, fade, time, alpha = 255.0f, alpha = fade / 1000.0 * 255.0)
        gWeaponState = state;
        gWeaponTimer = time;
        gWeaponFadeTimer = fade;
        FADECLAMP_59B(alpha)
    }
    float a = alpha;
    if (state) {
        float sw = (float)SW;
        Func_599ee0(ped, (int)(sw - (sw / 640.0 * 32.0 + sw / 5.765999794006348)), (int)(SH / 448.0 * 20.0), a);
        if (CPlayerPed* p2 = gPlayerInfos[1].m_ped)
            Func_599ee0(p2, (int)(SW - (SW / 640.0 * 32.0 + 111.0)),
                               (int)Func_594c20(gPlayerIndex, SH / 448.0 * 138.0, 12), a);
        sw = (float)SW;
        Func_595580(ped, (int)(sw - (sw / 640.0 * 32.0 + sw / 5.765999794006348) + sw / 640.0 * 47.0 * 0.5),
                           (int)(SH / 448.0 * 20.0 + SH / 448.0 * 43.0), a);
        if (CPlayerPed* p2 = gPlayerInfos[1].m_ped) {
            sw = (float)SW;
            Func_595580(p2,
                               (int)(sw - (sw / 640.0 * 32.0 + sw / 5.765999794006348) + sw / 640.0 * 47.0 * 0.5),
                               (int)Func_594c20(gPlayerIndex, SH / 448.0 * 138.0 + SH / 448.0 * 43.0, 12), a);
        }
    }
}
#undef FADERESET_59B
#undef FADESTEP_59B
#undef FADECLAMP_59B

// the HUD draw (behavioural): render states, then the HUD parts unless a cutscene / menu flag is set

// 0x59c440
void Func_59c440() {
    if (gReplayMode == 1 || gTakePhoto || gMenu.m_bActivateMenuNextFrame || gbCineyCamProcessedOnFrame == gFrameCounter)
        return;
    RwRenderStateSet(9, 1);
    RwRenderStateSet(0xc, 0);
    RwRenderStateSet(0xe, 0);
    RwRenderStateSet(10, 5);
    RwRenderStateSet(0xb, 6);
    RwRenderStateSet(0xc, 1);
    RwRenderStateSet(9, 2);
    RwRenderStateSet(2, 3);
    RwRenderStateSet(1, 0);
    RwRenderStateSet(7, 1);
    RwRenderStateSet(0x1d, 5);
    RwRenderStateSet(0x1e, 0);
    if (!gCamera.m_WideScreenOn) {
        DrawCrossHairs();
        if (gMenu.m_bHudOn && gDisplayHud) {
            DrawPlayerInfo();
            DrawWanted();
        }
        if (!gHudDontDisplayVehicleName)
            Func_597240();
        Func_597560();
    }
    if (!gHudDontDisplayRadar && !gCamera.m_WideScreenOn) {
        if (CPad::GetPad(0)->GetDisplayVitalStats(FindPlayerPed(-1)) &&!FindPlayerVehicle(-1, false)) {
            g_c36302 = 1;
            DrawVitalStats();
        } else {
            g_c36302 = 0;
            DrawRadar();
        }
        if (SkipCanBeActivated() && !g_c36302) {
            Func_596520();
            if (!g_c36339_59c) {
                SetHelpMessage(gText.Get("SKIP_1"), 1, 0, 0);
                g_c36339_59c = 1;
            }
        } else
            g_c36339_59c = 0;
    }
    if ((char)gWantsToDraw3dMarkers == 1 && !gCamera.m_WideScreenOn)
        DrawBlipMarkers();
    if (gUserPause)
        return;
    if (!gBigMessage[0][0]) {
        if (gNumMenusInUse)
            Func_59f6f0(-99);
        Func_5985a0(1);
    }
    if (gDrawSubtitlesBeforeFade)
        Func_598790();
    DrawHelpText();
    Func_5992a0(1);
    Func_598c10();
    Func_599020();
}

// colour i as 0xRRGGBBFF (the original sums three alpha-ored parts, so b gains 2: kept)

// 0x599c70
float Func_599c70(int item, int force) {
    int shown, state, timer;
    float alpha = 255.0f;
    switch (item) {
        case 0:
            shown = gWantedTimer;
            state = gWantedState;
            timer = gWantedFadeTimer;
            break;
        case 1:
            shown = gEnergyLostTimer;
            state = gEnergyLostState;
            timer = gEnergyLostFadeTimer;
            break;
        case 2:
            shown = gDisplayScoreTimer;
            state = gDisplayScoreState;
            timer = gDisplayScoreFadeTimer;
            break;
        case 3:
            shown = gWeaponTimer;
            state = gWeaponState;
            timer = gWeaponFadeTimer;
            break;
    }
    if (force && (state == 0 || state == 1 || state == 3)) {
        if (state == 0)
            timer = 0;
        state = 2;
        shown = 5;
    } else if (state == 0 || state == 5) {
        goto store;
    }
    if (state == 1) {
        timer = 1000;
        if ((float)shown > 10000.0f) {
            state = 3;
            timer = 3000;
        }
    } else if (state == 2) {
        timer += GetTimeElapsedInMilliseconds();
        if ((float)timer >= 1000.0) {
            timer = 1000;
            state = 1;
        }
        alpha = (float)(timer / 1000.0 * 255.0);
    } else if (state == 3) {
        timer -= GetTimeElapsedInMilliseconds();
        if ((float)timer <= 0.0f) {
            timer = 0;
            state = 0;
        }
        alpha = (float)(timer / 1000.0 * 255.0);
    }
    shown += (int)(gTimeStep / 50.0 * 1000.0);
store:
    switch (item) {
        case 0:
            gWantedState = state;
            gWantedFadeTimer = timer;
            gWantedTimer = shown;
            break;
        case 1:
            gEnergyLostState = state;
            gEnergyLostFadeTimer = timer;
            gEnergyLostTimer = shown;
            break;
        case 2:
            gDisplayScoreState = state;
            gDisplayScoreFadeTimer = timer;
            gDisplayScoreTimer = shown;
            break;
        case 3:
            gWeaponState = state;
            gWeaponFadeTimer = timer;
            gWeaponTimer = shown;
            break;
    }
    if (alpha < 0.0f)
        alpha = 0.0f;
    if (alpha > 255.0)
        return 255.0f;
    return alpha;
}

// seconds since the loading screen started (raw: since the clock's zero)
