// Boundary: unproven: objmap low confidence; help and big-message text, sprite release and the ped/HUD helpers of 0x594860-0x5966f0 (SetHelpMessage and SetBigMessage are declared in HudMessages.h)

#include "Common.h"
#include "Vector.h"
#include "Darkel.h"
#include "DataGlobals.h"
#include "PedIntelligence.h"
#include "Membership.h"
#include "PedGroup.h"
#include "FxQuality.h"
#include "AudioEngine.h"
#include "Text.h"
#include "Camera.h"
#include "AEUserTracks.h"
#include "Weapon.h"
#include "Pad.h"
#include "MenuPageEntry.h"
#include <windows.h>
#include "Ped.h"
#include "Pool.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "PlaceName.h"
#include "RwGlobals.h"
#include "RwCamera.h"
#include <time.h>
#include "HudColours.h"
#include "FxManager.h"
#include "Timer.h"
#include "Zone.h"
#include "MenuMgr.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Sprite2d.h"
#include "MouseState.h"
#include "RGBA.h"
#include "PlayerInfo.h"
#include "Rect.h"
#include "GammaControl.h"
#include "PlayerPed.h"
#include "tasks/TaskSimpleClasses.h"
#include "Wanted.h"
#include "MenuPanel.h"
#include "rw_api.h"
#include "Font.h"
#include "GameLogic.h"
extern int gSaveSlotState [8];
extern char gGxtBuf [552];
extern CMouseControllerState gMouseCur;
extern CMouseControllerState gMouseOld;
extern CHudColours gHudColours;
extern CGammaControl gGammaControl;
extern int gScreenW;
extern unsigned gTime2;
// gHudDontDisplay*/gHudForceDisplayWithCounters: Android CHud::bScript* (opcodes 0x9ba, 0x9b9, 0x9ee, 0x581);
// gWantsToDraw3dMarkers, gHudVehicleName, gHudMessage: Android CHud::m_Wants_To_Draw_3dMarkers, m_pVehicleName,
// m_Message; the help-message names are from behaviour (SetHelpMessage 0x594cb0, the help box drawing)
char gHudDontDisplayAreaName; // 0xc354bb
extern unsigned short gCounterFlashFrames [4];
char gHudDontDisplayVehicleName; // 0xc354d2
char gHudForceDisplayWithCounters; // 0xc354d3
extern float gBigMessageInUse [7];
char gHudDontDisplayRadar; // 0xc35528
unsigned char gWantsToDraw3dMarkers; // 0xc35529
char gHelpMessagePermanent; // 0xc3552b
extern const char* gVehicleNameToPrint;
const char* gHudVehicleName; // 0xc35588
short gHelpMessageStatMax; // 0xc35594
char gHelpMessageQuick; // 0xc35596
short gHelpMessageStatId; // 0xc35598
char gHelpMessageToPrint[0x190]; // 0xc355a8
char gLastHelpMessage[0x190]; // 0xc35738
char gHelpMessage[0x190]; // 0xc358c8
extern char gBigMessage[7][0x80]; // 0xc35de8 (7 text slots of 0x80; slot 5 is also copied to 0xc35a68 + 5 * 0x80)
char gHudMessage[0x190]; // 0xc36168
extern const char* gHudZoneNameNext;
extern unsigned char gEnableMouseFlying;
extern char gMsg[8]; // 0x9e3aa4

// (the object at 0xc33938), then HUD colours and loading screens (0x59c7a0-; maybe another object).
int gHelpState; // 0xc3559c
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
extern char g_cb92d2;
extern float gLodDistScale;
float Func_737a70(const char* s, bool a, bool b); // 0x737a70: string width
extern CText gText;      // 0x949960
#define gTime2 gTime2
extern CAudioEngine AudioEngine;           // 0x93c998
extern unsigned char gPlayerIndex;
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
extern unsigned char gClockShownLastFrame;
unsigned char gCounterOnLastFrame[4]; // 0xc354c4 name from behaviour: counter i shown last frame (flash on first display)
extern unsigned gBreathBarDueTime; // 0xc3552c (last time the breath bar was due)
int gHudDrawClock; // 0xc35530 name from behaviour: the clock is drawn only when 1 (0x59b2f0); set 1 by ReInitialise
extern int gWeaponState;
extern int gWeaponFadeTimer;
extern int gWeaponTimer;
extern int gLastWeapon;
extern int gWantedState;
extern int gWantedFadeTimer;
extern int gWantedTimer;
extern int gLastWanted;
extern int gDisplayScoreState;
extern int gDisplayScoreFadeTimer;
extern int gDisplayScoreTimer;
extern int gLastDisplayScore;
extern int gEnergyLostState;
extern int gEnergyLostFadeTimer;
extern int gEnergyLostTimer;
extern int gLastTimeEnergyLost;
extern int gVehNameState;
extern int gVehNameFade;
extern int gVehNameTime;
extern const char* gLastVehicleName;
extern int gHelpState;             // 0xc3559c
extern int gHelpFade;
extern int gHelpTime;
extern int gZoneState;
extern int gZoneNameTimer;
extern const char* gLastZoneName;
extern float gHelpBoxWidth;
extern float gHelpYOff;
extern float gOddJob2OffTimer;
extern float gOddJob2XOffset;
float gHelpLines; // 0xc3558c
float gHelpMessageStatValue; // 0xc35590
extern short gClockFlashFrames;
extern short gOddJob2Timer;
short gFlashItem; // 0xc36300
extern short gOddJob2On;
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
void Func_5a59f0();                                  // 0x5a59f0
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
extern char g_cb92d2;                 // 0xcb92d2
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
char g_c35a68_595[0x380]; // 0xc35a68 (parallel to 0xc35de8: 7 slots of 0x80)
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
extern const char* gDisplayedName;
extern int gZoneState;                    // 0xc35a58: state 0 off, 1 hold, 2 fade in, 3 fade out, 4 fade to next
extern int gNameFade; // 0xc35a5c fade (0..1000)
extern int gZoneNameTimer;                    // 0xc35a60: time shown (ms)
extern char gDisplayHud;
extern int gEntryExitState;                    // 0x9e22a4
extern int gVehNameState;               // 0xc35578
extern int gScreenH;                    // 0xca3db4
unsigned Func_41cbe0();        // 0x41cbe0: frame time (ms)
void Func_736c90(float a);              // 0x736c90
void Func_5a3fb0();                 // 0x5a3fb0: radar map
void Func_5a59f0();                 // 0x5a59f0: radar blips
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
extern char gSubtitleDrawnInCutscene; // 0xc36324 (the subtitle was drawn in a cutscene)
extern char gUseMessageFormatting;           // 0xabbe37 (script-set subtitle position)
extern char g_c36302; // 0xc36302 (a wider HUD element shown)
extern float g_c354f0_598; // 0xc354f0 (slide position)
extern float g_c354d4_598; // 0xc354d4 (alpha)
extern float g_c354dc_599; // 0xc354dc (text alpha)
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
extern float g_c354f4_599; // 0xc354f4 (slide position)
extern float g_c354d8_599; // 0xc354d8 (alpha)
unsigned AppendKey(unsigned key, const char* s);       // 0x54d0d0
void* FindTextureByKey(void* dict, unsigned key); // 0x761cc0
extern float gNearClip;                                                                                       // 0xccef2c (sprite near z)
extern char gStarsShown_c36338;
extern unsigned char gChaosColour_c36354[3]; // 0xc36354 (rgb)
struct CTask;
extern float g3rdPersonCHairMultX;                                 // 0xbfc054 (the scope centre, screen fraction)
extern float g3rdPersonCHairMultY;                                 // 0xbfc050
extern int gDrawCrossHair; // 0xabbe14 (crosshair forced: 2 the textured one)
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
                fade += Func_41cbe0();            \
                if (1000.0 < fade) {                       \
                    fade = 1000;                           \
                    state = 1;                             \
                }                                          \
                ALPHA;                                     \
                break;                                     \
            case 3:                                        \
                fade -= Func_41cbe0();            \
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
extern char g_c36339_59c;
extern char gNumMenusInUse;
void Func_59a7f0();           // 0x59a7f0
void Func_59b2f0();           // 0x59b2f0
void Func_59a0f0();           // 0x59a0f0
void Func_597240();           // 0x597240
void Func_597560();           // 0x597560
void Func_595890();           // 0x595890
void Func_5966f0();           // 0x5966f0
void Func_596520();           // 0x596520
void DrawBlipMarkers();       // 0x5a2f10
void Func_59f6f0(int a);      // 0x59f6f0
void Func_597b40();           // 0x597b40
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
unsigned Func_41cbe0(); // 0x41cbe0
extern float gFadeStartTime;
extern float gLoadingStartTime;
extern bool gField_c36431_59c;
void Func_59d820(unsigned char menu);              // 0x59d820
void Func_59de10(unsigned char menu, char active); // 0x59de10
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

// 0x5948b0
void FreeHudSprites_54b() {
    for (int i = 0; i < 6; ++i)
        gFistSprite[i].DeleteTexture();
    RemoveTxdSlot(FindTxdSlot("hud"));
}


// name: Android CHud::ReInitialise (same resets)
// 0x5948e0
void ReInitialiseHud() {
    gHudOn = 0x1;
    gWantsToDraw3dMarkers = 0x1;
    gZoneNameTimer = 0;
    gHudZoneNameNext = 0;
    gLastZoneName = 0;
    gZoneState = 0;
    memset(gHelpMessageToPrint, 0, 0x190);
    memset(gLastHelpMessage, 0, 0x190);
    memset(gHelpMessage, 0, 0x190);
    gHelpMessageStatValue = 0.0f;
    gHelpLines = 1.0f;
    gHelpBoxWidth = 200.0f;
    gHelpTime = 0;
    gHelpFade = 0;
    gHelpState = 0;
    gHelpMessageQuick = 0;
    gHelpMessageStatId = 0;
    gHelpMessageStatMax = 0x3e8;
    gHelpMessagePermanent = 0;
    gHudVehicleName = 0;
    gLastVehicleName = 0;
    gVehicleNameToPrint = 0;
    gVehNameTime = 0;
    gVehNameFade = 0;
    gVehNameState = 0;
    memset(gHudMessage, 0, 0x190);
    memset(gBigMessage, 0, 0x380); // all 7 entries
    gHelpYOff = 150.0f;
    gBigMessageInUse[0] = 0.0f;
    gOddJob2XOffset = 0.0f;
    gBigMessageInUse[1] = 0.0f;
    gBigMessageInUse[2] = 0.0f;
    gBigMessageInUse[3] = 0.0f;
    gBigMessageInUse[4] = 0.0f;
    gBigMessageInUse[5] = 0.0f;
    gBigMessageInUse[6] = 0.0f;
    memset(gCounterFlashFrames, 0, sizeof(gCounterFlashFrames));
    gCounterOnLastFrame[0] = 0;
    gCounterOnLastFrame[1] = 0;
    gCounterOnLastFrame[2] = 0;
    gCounterOnLastFrame[3] = 0;
    gClockShownLastFrame = 0;
    gClockFlashFrames = 0;
    gHudDontDisplayRadar = 0;
    gHudForceDisplayWithCounters = 0;
    gHudDontDisplayVehicleName = 0;
    gHudDontDisplayAreaName = 0;
    gOddJob2On = 0;
    gOddJob2Timer = 0;
    gFlashItem = -1;
    CPlayerInfo* rec = &gPlayerInfos[gPlayerIndex];
    gOddJob2OffTimer = 0.0f;
    gLastTimeEnergyLost = rec->m_nLastTimeEnergyLost;
    gEnergyLostTimer = 0;
    gEnergyLostFadeTimer = 0;
    gDisplayScoreTimer = 0;
    gDisplayScoreFadeTimer = 0;
    gLastWanted = 0;
    gWantedTimer = 0;
    gWantedFadeTimer = 0;
    gLastWeapon = 0;
    gWeaponTimer = 0;
    gWeaponFadeTimer = 0;
    gBreathBarDueTime = 0;
    gEnergyLostState = 0x5;
    gLastDisplayScore = rec->m_nDisplayMoney;
    gDisplayScoreState = 0x5;
    gWantedState = 0x5;
    gWeaponState = 0x5;
    gHudDrawClock = 0x1;
}

// Resets a block of globals; per slot i < 7 with value 0.0 at 0xc3550c, clears its 0x80 bytes
// (slots 1 and 4 kept when keep is set).

// 0x594b00
void Func_594b00(bool keep) {
    gZoneNameTimer = 0;
    gHudZoneNameNext = 0;
    gZoneState = 0;
    memset(gHelpMessageToPrint, 0, 0x190);
    memset(gLastHelpMessage, 0, 0x190);
    memset(gHelpMessage, 0, 0x190);
    gHelpMessageStatValue = 0.0f;
    gHelpLines = 1.0f;
    gHelpTime = 0;
    gHelpFade = 0;
    gHelpState = 0;
    gHelpMessageQuick = 0;
    gHelpMessageStatId = 0;
    gHelpMessageStatMax = 1000;
    gHelpMessagePermanent = 0;
    gHudVehicleName = 0;
    gVehicleNameToPrint = 0;
    gVehNameTime = 0;
    gVehNameFade = 0;
    gVehNameState = 0;
    memset(gHudMessage, 0, 0x190);
    for (int i = 0; i < 7; i++) {
        if (gBigMessageInUse[i] == 0.0f && (!keep || (i != 1 && i != 4)))
            memset(gBigMessage[i], 0, 0x80);
    }
}

// 0x594c10
char Func_594c10() { return gHelpState != 0; }

// a HUD row's y: moved up by `rows` (448-line units) while the player's max health is below 101 (no
// longer health bar row)

// 0x594c20
float Func_594c20(unsigned char player, float y, char rows) {
    float r = y;
    if (gPlayerInfos[player].m_nMaxHealth < 101.0)
        r = y - SH / 448.0 * rows;
    return r;
}

// 0x594c80
void Func_594c80(const char* v, int force) {
    if ((char)force || (!gCurrArea && !gZoneState))
        gHudZoneNameNext = v;
}

// a help box text (not during cutscenes and similar): unless the same permanent text is up, the box
// restarts with it (quick, permanent; optionally also added to the brief list via 0x6cb890)

// 0x594860
int Func_594860(int value) { return (unsigned)value - 10 <= 5; }

// 0x594cb0
void SetHelpMessage(const char* text, char quick, bool permanent, bool addToBrief) {
    if (gBigMessage[4][0] || gMsg[0] || gReplayMode == 1 || gCutsceneRunning)
        return;
    memset(gHelpMessageToPrint, 0, 400);
    memset(gLastHelpMessage, 0, 400);
    memset(gHelpMessage, 0, 400);
    GxtStrncpy(gHelpMessage, text, 400);
    ExpandKeyTokens(gHelpMessage);
    if (gHelpState && GxtStrncmp(gHelpMessage, gHelpMessageToPrint, 400))
        return;
    memset(gLastHelpMessage, 0, 400);
    if (!text) {
        gHelpMessage[0] = 0;
        gHelpMessageToPrint[0] = 0;
    }
    if (permanent) {
        gHelpState = 1;
        GxtStrncpy(gHelpMessageToPrint, gHelpMessage, 400);
        GxtStrncpy(gLastHelpMessage, gHelpMessage, 400);
    } else
        gHelpState = 0;
    if (addToBrief)
        AddToBrief(text, -1, -1, -1, -1, -1, -1, 0);
    gHelpMessageStatValue = 0.0f;
    gHelpMessagePermanent = permanent;
    gHelpMessageQuick = quick;
    gHelpMessageStatId = 0;
    gHelpMessageStatMax = 1000;
}

// 0x595080
void Func_595080(const char* a0) { gHudVehicleName = a0; }

// 0x595090
void SetHelpMessage_595090(const char* s) {
    unsigned short i = 0;
    if (s) {
        while (i < 400) {
            char c = s[i];
            if (!c)
                break;
            gHudMessage[i] = c;
            i++;
        }
    } else {
        gHudMessage[0] = 0;
    }
    gHudMessage[i] = 0;
}

// text into a free slot (5: also 0xc35ce8 / 0xc36068, restarting 0xc354c8 when it changed; other
// slots clear the source's first character)

// 0x5950f0
void SetBigMessage(char* text, unsigned short slot) {
    if (gBigMessageInUse[slot] != 0.0f)
        return;
    unsigned short i = 0;
    if (slot == 5) {
        for (; i < 0x80 && text[i]; i++) {
            if (text[i] != g_c35a68_595[5 * 0x80 + i]) {
                gOddJob2OffTimer = 0.0f;
                gOddJob2On = 0;
            }
            gBigMessage[5][i] = text[i];
            g_c35a68_595[5 * 0x80 + i] = text[i];
        }
    } else {
        for (; i < 0x80 && text[i]; i++)
            gBigMessage[slot][i] = text[i];
        text[0] = 0;
    }
    gBigMessage[slot][i] = 0;
    (&g_c35a68_595[0])[slot * 0x80 + i] = 0;
}

// 0x5951b0
void Func_5951b0() {
    gBigMessageInUse[2] = 0.0f;
    gBigMessage[2][0] = 0;
    gBigMessageInUse[0] = 0.0f;
    gBigMessage[0][0] = 0;
}

// the armour bar (flashing while it is the flashing HUD item), shown above 1 armour

// 0x5951d0
void Func_5951d0(int player, int x, int y) {
    if ((gFlashItem != 3 || (gFrameCounter & 8)) &&
        gPlayerInfos[player].m_ped->m_fArmour > 1.0f) {
        CRGBA c;
        DrawBarChart((float)x, (float)y, (unsigned short)(SW / 640.0 * 62.0), (unsigned char)(SH / 448.0 * 9.0),
                         (float)(gPlayerInfos[player].m_ped->m_fArmour /
                                 gPlayerInfos[player].m_nMaxArmour * 100.0),
                         0, 0, 1, *gHudColours.GetRGBA(&c, 4), CRGBA(0, 0, 0, 0));
    }
}

// the health bar: its width grows with the max health stat (stat modifier 10); flashing below 10 health or
// while it is the flashing HUD item

// 0x595410
void Func_595410(int player, int x, int y) {
    unsigned char frame = (unsigned char)gFrameCounter;
    if (gFlashItem != 4 || (frame & 8)) {
        if ((short)gPlayerInfos[player].m_ped->m_fHealth >= 10 || (frame & 8)) {
            unsigned short w = (unsigned short)(SW / 640.0 * 109.0 * gPlayerInfos[player].m_nMaxHealth /
                                                GetStatModifier(10));
            float progress = gPlayerInfos[player].m_ped->m_fHealth * 100.0 /
                             gPlayerInfos[player].m_nMaxHealth;
            {
                CRGBA c;
                DrawBarChart(SW / 640.0 * 109.0 - w + x, (float)y, w, (unsigned char)(SH / 448.0 * 9.0), progress, 0, 0,
                             1, *gHudColours.GetRGBA(&c, 0), CRGBA(0, 0, 0, 0));
            }
        }
    }
}

// the ammo count under the weapon icon: "total-clip" for weapons with a clip of 2-999 (tenths for the
// flamethrower), else the total; shown below 9999 unless a frenzy (0x43fa60) is on, not for melee, thrown or
// single-shot weapons

// 0x595580
void Func_595580(CPed* ped, int x, int y, float alpha) {
    int type = WSLOT_595(ped)->type;
    int clipSize = GetWeaponInfo_7771e0(type, ped->GetCurrentWeaponSkill())->clipSize;
    int total = WSLOT_595(ped)->total;
    if (clipSize >= 2 && clipSize < 1000) {
        if (WSLOT_595(ped)->type == 0x25) {
            int clip = WSLOT_595(ped)->inClip;
            int n = (total - clip) / 10;
            sprintf(gStatNameBuf, "%d-%d", n > 9999 ? 9999 : n, clip / 10);
        } else {
            int clip = WSLOT_595(ped)->inClip;
            int n = total - clip;
            if (n > 9999)
                n = 9999;
            sprintf(gStatNameBuf, "%d-%d", n, clip);
        }
    } else {
        sprintf(gStatNameBuf, "%d", total);
    }
    GxtStrcpy(gStatNameBuf, gGxtBuf);
    FontSetBackground(0, 0);
    FontSetScale(SW / 640.0 * 0.30000001192092896, SH / 448.0 * 0.699999988079071);
    FontSetOrientation(0);
    FontSetCentreSize(SW / 640.0 * 640.0);
    FontSetProportional(1);
    FontSetEdge(1);
    FontSetDropColor(CRGBA(0, 0, 0, 0xff));
    FontSetFontStyle(1);
    float left = total - WSLOT_595(ped)->inClip;
    if (left <= 9999.0 && left != 9999.0f && !CDarkel::FrenzyOnGoing()) {
        int t = WSLOT_595(ped)->type;
        if (t != 0 && t != 0x28 && (unsigned)(t - 10) > 5 && t != 0x2e && GetWeaponInfo_7771e0(t, 1)->fireType != 5 &&
            GetWeaponInfo_7771e0(WSLOT_595(ped)->type, 1)->slot > 1) {
            CRGBA c;
            FontSetColor(*gHudColours.GetRGB(&c, 3, (unsigned char)alpha));
            PrintString((float)x, (float)y, gGxtBuf);
        }
    }
    FontSetEdge(0);
}


// the radar: map (0x5a3fb0); in a plane (+0x594 4, not model 0x21b) the horizon quad turned by its roll;
// in a plane or heli (or with weapon 0x2e) the altimeter bar (z / 200, above 200 z / 950); the four
// black disc quarters; then the blips (0x5a59f0)

// 0x594e20
void Func_594e20(char plus, short a, float b, float time) {
    if (gBigMessage[4][0] || gMsg[0] || gReplayMode == 1 || gCutsceneProcessing)
        return;
    memset(gHelpMessageToPrint, 0, 400);
    memset(gLastHelpMessage, 0, 400);
    memset(gHelpMessage, 0, 400);
    if (gHelpState && GxtStrncmp(gHelpMessage, gHelpMessageToPrint, 400))
        return;
    memset(gLastHelpMessage, 0, 400);
    gHelpMessageStatId = a;
    gHelpMessageStatValue = b;
    gHelpState = 0;
    gHelpMessageQuick = 0;
    gHelpMessagePermanent = 0;
    gHelpMessageStatMax = (unsigned short)time; // original: inline fistp dword + 16-bit store; (unsigned char) inlines but truncates
    short* sg = (short*)gStatNameBuf;
    if (plus)
        *sg = '+';
    else
        *sg = '-';
    GxtStrcpy(gStatNameBuf, gHelpMessage);
}

// a help message from a text with a number inserted; quick: also kept as the previous / permanent one

// 0x594f60
void Func_594f60(const char* text, int number, unsigned char a, char quick) {
    char buf[0x320];
    if (gBigMessage[4][0] || gMsg[0] || gReplayMode == 1 || gCutsceneProcessing)
        return;
    InsertNumbers(text, number, -1, -1, -1, -1, -1, buf);
    GxtStrlen(buf);
    GxtStrncpy(gHelpMessage, buf, 400);
    ExpandKeyTokens(gHelpMessage);
    memset(gLastHelpMessage, 0, 400);
    if (quick) {
        gHelpState = 1;
        GxtStrncpy(gHelpMessageToPrint, gHelpMessage, 400);
        GxtStrncpy(gLastHelpMessage, gHelpMessage, 400);
    } else {
        gHelpState = 0;
    }
    gHelpMessageStatValue = 0.0f;
    gHelpMessagePermanent = quick;
    gHelpMessageQuick = a;
    gHelpMessageStatId = 0;
    gHelpMessageStatMax = 0x3e8;
}

// the player's breath bar (flashing when item 10 flashes)

// 0x5952f0
void Func_5952f0(int player, int x, int y) {
    if (gFlashItem == 10 && !(gFrameCounter & 8))
        return;
    CPlayerPedData* pd = gPlayerInfos[player].m_ped->m_playerData; // ped's player data
    float f = pd->m_fBreath / GetStatModifier(8); // breath
    {
        CRGBA cbuf; // the original passes the out buffer uninitialised
        DrawBarChart((float)x, (float)y, (unsigned short)(int)(gScreenW / 640.0 * 62.0),
                     (unsigned char)(int)(gScreenH / 448.0 * 9.0), f * 100.0, 0, 0, 1,
                     *gHudColours.GetRGBA(&cbuf, 3), CRGBA(0, 0, 0, 0));
    }
}

// the "FEC_TSK" box at the bottom left

// 0x596520
void Func_596520() {
    {
        CRect r;
        r.left = gScreenW / 640.0 * 54.0;
        r.top = gScreenH - 104.0 * (gScreenH / 448.0) - 85.0 * (gScreenH / 448.0);
        r.right = gScreenW / 640.0 * 54.0 + gScreenW / 640.0 * 64.0;
        r.bottom = gScreenH - 104.0 * (gScreenH / 448.0) - 85.0 * (gScreenH / 448.0) + 64.0 * (gScreenH / 448.0);
        gFistSprite[5].DrawTexturedRect(r, CRGBA(0xff, 0xff, 0xff, 0xff));
    }
    FontSetBackground(0, 0);
    FontSetScale(gScreenW / 640.0 * (double)0.3f, gScreenH / 448.0 * (double)0.7f);
    FontSetOrientation(0);
    FontSetCentreSize((float)gScreenW);
    FontSetProportional(1);
    FontSetEdge(1);
    FontSetDropColor(CRGBA(0, 0, 0, 0xff));
    FontSetFontStyle(2);
    {
        CRGBA cbuf;
        FontSetColor(*gHudColours.GetRGBA(&cbuf, 4));
    }
    double sh = gScreenH;
    double yy = sh / 448.0;
    double xx = gScreenW / 640.0;
    char* s = gText.Get("FEC_TSK");
    PrintString(xx * 64.0 * 0.5 + xx * 54.0, (sh - 104.0 * yy - yy * 85.0 + 64.0 * yy) - 2.0 * yy, s);
}

// the fade of a HUD item (0 weapon, 1 health/armour/breath, 2 money, 3 wanted): state (0 off, 1 shown,
// 2 fading in, 3 fading out, 5 forced), timer, shown time; force fades it in; the alpha (0-255)

// 0x595890
void Func_595890() {
    if (gReplayMode == 1 || gCamera.m_WideScreenOn)
        return;
    CPlayerPed* ped = FindPlayerPed(-1);
    int weapon = ped->m_weapons[ped->m_currentWeaponSlot].type; // the current slot's weapon type
    if (weapon == 0x20)
        weapon = 0x1c;
    FontSetBackground(0, 0);
    FontSetColor(CRGBA(0xe1, 0xe1, 0xe1, 0xff));
    Font_736d70((float)(gScreenW / 640.0 * 640.0));
    Font_736d90(0.0f);
    FontSetProportional(1);
    double sx = gScreenW / 640.0;
    short x = (short)(int)(sx * 10.0 + 40.0);
    short barX = (short)(int)(sx * 90.0 + 40.0);
    short barOff = (short)(int)(gScreenH / 448.0 * 5.0);
    short y;
    if (!PlayerIntel_595()->GetTaskSwim() && (weapon < 0x16 || weapon > 0x20)) {
        double sy = gScreenH / 448.0;
        double top = gScreenH - 165.0 * sy;
        CRect r;
        r.left = 40.0f;
        r.top = (float)(15.0 * sy + top);
        r.right = (float)(sx * 170.0 + 40.0);
        r.bottom = (float)(sy * 127.0 + top);
        gMenu.DrawWindow_587b40(&r, "FEH_STA", 0, CRGBA(0, 0, 0, 0xbe), 0, true);
        sy = gScreenH / 448.0;
        y = (short)(int)(gScreenH - 165.0 * sy + 15.0 * sy * 2);
    } else {
        double sy = gScreenH / 448.0;
        double top = gScreenH - 165.0 * sy;
        CRect r;
        r.left = 40.0f;
        r.top = (float)top;
        r.right = (float)(sx * 170.0 + 40.0);
        r.bottom = (float)(sy * 127.0 + top);
        gMenu.DrawWindow_587b40(&r, "FEH_STA", 0, CRGBA(0, 0, 0, 0xbe), 0, true);
        sy = gScreenH / 448.0;
        y = (short)(int)(gScreenH - 165.0 * sy + 15.0 * sy);
    }
    FontSetFontStyle(1);
    FontSetOrientation(1);
    FontSetScale(gScreenW / 640.0 * 0.35f, gScreenH / 448.0 * 0.9f);
    FontSetColor(CRGBA(0xe1, 0xe1, 0xe1, 0xff));
    FontSetEdge(0);
    float lx = (float)x;
    PrintString(lx, (float)y, gText.Get("STAT068"));
    StatBar_595(lx, y, barX, barOff, (float)(Func_56f540(0x40) / 1000.0 * 100.0));
    y = (short)(int)(gScreenH / 448.0 * 15.0 + y);
    if (PlayerIntel_595()->GetTaskSwim()) {
        PrintString(lx, (float)y, gText.Get("STAT225"));
        StatBar_595(lx, y, barX, barOff, (float)(Func_56f540(0xe1) / 1000.0 * 100.0));
        y = (short)(int)(gScreenH / 448.0 * 15.0 + y);
    } else if ((unsigned)(weapon - 0x16) <= 10) {
        PrintString(lx, (float)y, gText.Get("CURWSKL"));
        int stat = GetSkillStatIndex(weapon);
        float level = gStatReactions_c0c138[46 + stat - 0x45] * gStatReactions_c0c138[12 + stat - 0x45];
        float v = Func_56f540(stat);
        float f;
        if (v > 999.0) {
            f = 1.0f;
        } else {
            float t = (float)(gStatReactions_c0c138[12 + stat - 0x45] * 0.1f + v) / level;
            t = floor(t);
            f = (float)(level / 1000.0 * t);
        }
        StatBar_595(lx, y, barX, barOff, (float)(f * 100.0));
        y = (short)(int)(gScreenH / 448.0 * 15.0 + y);
    }
    PrintString(lx, (float)y, gText.Get("STAT022"));
    StatBar_595(lx, y, barX, barOff, (float)(Func_56f540(0x16) / 1000.0 * 100.0));
    y = (short)(int)(gScreenH / 448.0 * 15.0 + y);
    PrintString(lx, (float)y, gText.Get("STAT023"));
    StatBar_595(lx, y, barX, barOff, (float)(Func_56f540(0x17) / 1000.0 * 100.0));
    y = (short)(int)(gScreenH / 448.0 * 15.0 + y);
    PrintString(lx, (float)y, gText.Get("STAT021"));
    StatBar_595(lx, y, barX, barOff, (float)(Func_56f540(0x15) / 1000.0 * 100.0));
    y = (short)(int)(gScreenH / 448.0 * 15.0 + y);
    PrintString(lx, (float)y, gText.Get("STAT025"));
    StatBar_595(lx, y, barX, barOff, (float)(Func_56f540(0x19) / 1000.0 * 100.0));
    double sy = gScreenH / 448.0;
    y = (short)(int)(sy * 15.0 + sy * 3.0 + y);
    FontSetFontStyle(3);
    FontSetOrientation(2);
    FontSetScale(gScreenW / 640.0 * 0.7f, gScreenH / 448.0 * 0.7f);
    FontSetEdge(1);
    FontSetColor(CRGBA(200, 200, 200, 0xff));
    FontSetDropColor(CRGBA(0, 0, 0, 0xff));
    sprintf(gStatNameBuf, "DAY_%d", gClockDayOfWeek);
    PrintString(gScreenW / 640.0 * 160.0 + 40.0, (float)y, gText.Get(gStatNameBuf));
}
