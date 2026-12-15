// Boundary: unproven: menu table helpers (gScriptMenuPanels, row and column setters) and the CVector2D division at 0x59f870, address run 0x59eca0-0x59f8b0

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
extern CHudColours gHudColours;
extern CGammaControl gGammaControl;
extern int gScreenW;
extern unsigned gTime2;
extern char gHudDontDisplayAreaName;
extern unsigned short gCounterFlashFrames [4];
extern char gHudDontDisplayVehicleName;
extern char gHudForceDisplayWithCounters;
extern float gBigMessageInUse [7];
extern char gHudDontDisplayRadar;
extern unsigned char gWantsToDraw3dMarkers;
extern char gHelpMessagePermanent;
extern const char* gVehicleNameToPrint;
extern const char* gHudVehicleName;
extern short gHelpMessageStatMax;
extern char gHelpMessageQuick;
extern short gHelpMessageStatId;
extern char gHelpMessageToPrint [0x190];
extern char gLastHelpMessage [0x190];
extern char gHelpMessage [0x190];
extern char gBigMessage[7][0x80]; // 0xc35de8 (7 text slots of 0x80; slot 5 is also copied to 0xc35a68 + 5 * 0x80)
extern char gHudMessage [0x190];
extern const char* gHudZoneNameNext;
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
extern unsigned char gCounterOnLastFrame [4];
extern unsigned gBreathBarDueTime; // 0xc3552c (last time the breath bar was due)
extern int gHudDrawClock;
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
extern float gHelpLines;
extern float gHelpMessageStatValue;
extern short gClockFlashFrames;
extern short gOddJob2Timer;
extern short gFlashItem;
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
extern const char* gDisplayedName;
extern int gZoneState;                    // 0xc35a58: state 0 off, 1 hold, 2 fade in, 3 fade out, 4 fade to next
extern int gNameFade; // 0xc35a5c fade (0..1000)
extern int gZoneNameTimer;                    // 0xc35a60: time shown (ms)
extern char gDisplayHud;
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
extern char g_c36339_59c;
char gNumMenusInUse; // 0xc3647b name: Android CMenuSystem::num_menus_in_use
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
char gMenuInUse[2]; // 0xc36478 name: Android CMenuSystem::MenuInUse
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
unsigned gCarColours[128]; // 0xbc5bc0 (RGB); 128 entries: the gap to the next global (gDeadCode_bc5dc1) is 128 * 4 + 1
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

void Func_59dbf0(unsigned char menu);
void Func_59ea50_59f(unsigned char menu, char a, char b, char c, char d, char e, char f, char g, char h, char i, char j, char k, char l);
void Func_59d820(unsigned char menu);
void Func_59e7c0(unsigned char menu, char active);
void DisplayStandardMenu(unsigned char menu, char active);

// 0x59eca0
void Func_59eca0(unsigned char menu, unsigned char row, char flag) {
    gScriptMenuPanels[menu]->m_abRowAlreadyBought[row] = flag;
    gScriptMenuPanels[menu]->m_abRowSelectable[row] = 1;
}

// 0x59ed20
void Func_59ed20(unsigned char menu, char value) { gScriptMenuPanels[menu]->m_abColumnInteractive[1] = value; }

// 0x59ed40
void Func_59ed40(unsigned char menu, float* x, float* y) {
    *x = gScriptMenuPanels[menu]->m_vPosnX;
    *y = gScriptMenuPanels[menu]->m_vPosnY;
}

// a menu's column (head and 12 row labels, NULL = empty); its row numbers -1; column 0 sets the row
// count (up to the last labelled row)

// 0x59ee90
void Func_59ee90(unsigned char menu, unsigned char col, const char* head, const char* r0, const char* r1,
                 const char* r2, const char* r3, const char* r4, const char* r5, const char* r6, const char* r7,
                 const char* r8, const char* r9, const char* r10, const char* r11) {
    // copies a string with its NUL, or writes an empty one (inlined by the original's strcpy loops)
#define COPY_OR_EMPTY(dst, src)     \
    do {                            \
        if (src) {                  \
            char* d_ = (dst);       \
            const char* s_ = (src); \
            char c_;                \
            do {                    \
                c_ = *s_;           \
                *d_ = c_;           \
                d_++;               \
                s_++;               \
            } while (c_ != 0);      \
        } else {                    \
            *(dst) = 0;             \
        }                           \
    } while (0)
    CMenuPanel* m = gScriptMenuPanels[menu];
    COPY_OR_EMPTY(m->m_aacColumnHeaders[col], head);
    char* lab = m->m_aaacRowTitles[col][0];
    COPY_OR_EMPTY(lab + 0 * 10, r0);
    COPY_OR_EMPTY(lab + 1 * 10, r1);
    COPY_OR_EMPTY(lab + 2 * 10, r2);
    COPY_OR_EMPTY(lab + 3 * 10, r3);
    COPY_OR_EMPTY(lab + 4 * 10, r4);
    COPY_OR_EMPTY(lab + 5 * 10, r5);
    COPY_OR_EMPTY(lab + 6 * 10, r6);
    COPY_OR_EMPTY(lab + 7 * 10, r7);
    COPY_OR_EMPTY(lab + 8 * 10, r8);
    COPY_OR_EMPTY(lab + 9 * 10, r9);
    COPY_OR_EMPTY(lab + 10 * 10, r10);
    COPY_OR_EMPTY(lab + 11 * 10, r11);
#undef COPY_OR_EMPTY
    for (int r = 0; r < 12; r++) {
        m->m_aanNumberInRowTitle[col][r] = -1;
        m->m_aadw2ndNumberInRowTitle[col][r] = -1;
    }
    if (col)
        return;
    m->m_nNumRows = 0;
    char n = 0;
    for (int r = 0; r < 12; r++) {
        n++;
        if (m->m_aaacRowTitles[0][r][0]) {
            m->m_nNumRows += n;
            n = 0;
        }
    }
}

// 0x59f0e0
void Func_59f0e0_9db(unsigned char menu, unsigned char col, unsigned short width) {
    gScriptMenuPanels[menu]->m_afColumnWidth[col] = width;
}

// 0x59f110
void Func_59f110_8d6(unsigned char menu, unsigned char col, unsigned char value) {
    gScriptMenuPanels[menu]->m_anColumnAlignment[col] = value;
}

// 0x59f130
void Func_59f130(unsigned char menu, unsigned char col, unsigned char value) {
    gScriptMenuPanels[menu]->m_anColumnHeaderAlignment[col] = value;
}

// 0x59f150
void Func_59f150_90e(unsigned char menu, unsigned char value) {
    gScriptMenuPanels[menu]->m_nSelectedRow = value;
}

// 0x59f330
unsigned char Func_59f330_a22(unsigned char menu, unsigned char index) {
    return (unsigned char)gScriptMenuPanels[menu]->m_anUsedCarColors[index];
}

// a new script menu (id = the count 0xc3647b): type 0 a list (title, up to 4 columns of width w), type 1 a
// grid (cols x cols, at most 8); other types only take a slot

// 0x59f3d0
char Func_59f3d0(unsigned char type, const char* title, float x, float y, float w, unsigned char cols, char interactive,
                 char background, char align) {
    unsigned char id = (unsigned char)gNumMenusInUse;
    gScriptMenuPanels[id] = (CMenuPanel*)::operator new(sizeof(CMenuPanel));
    gMenuInUse[id] = 1;
    gScriptMenuPanels[id]->m_nType = type;
    switch (type) {
        case 0: {
            gScriptMenuPanels[id]->m_nNumRows = 0;
            gScriptMenuPanels[id]->m_nNumColumns = cols < 4 ? cols : 4;
            gScriptMenuPanels[id]->m_nSelectedRow = 0;
            gScriptMenuPanels[id]->m_abColumnInteractive[0] = interactive;
            gScriptMenuPanels[id]->m_abColumnInteractive[1] = 1;
            gScriptMenuPanels[id]->m_vPosnX = x;
            gScriptMenuPanels[id]->m_vPosnY = y;
            gScriptMenuPanels[id]->m_bColumnBackground = background != 0;
            if (title)
                strcpy(gScriptMenuPanels[id]->m_szTitle, title);
            else
                gScriptMenuPanels[id]->m_szTitle[0] = 0;
            gScriptMenuPanels[id]->m_nAcceptedRow = (char)0x9d;
            Func_59ea50_59f(id, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1);
            int k = 0;
            for (int c = 0; c < 4; c++) {
                gScriptMenuPanels[id]->m_afColumnWidth[c] = w;
                gScriptMenuPanels[id]->m_anColumnAlignment[c] = align;
                gScriptMenuPanels[id]->m_anColumnHeaderAlignment[c] = (char)0xff;
                gScriptMenuPanels[id]->m_aacColumnHeaders[c][0] = 0;
                for (int r = 0; r < 12; r++, k += 10) {
                    gScriptMenuPanels[id]->m_aaacRowTitles[c][r][0] = 0;
                    gScriptMenuPanels[id]->m_abRowAlreadyBought[r] = 0;
                }
            }
            break;
        }
        case 1:
            gScriptMenuPanels[id]->m_afColumnWidth[0] = w;
            gScriptMenuPanels[id]->m_bColumnBackground = background != 0;
            gScriptMenuPanels[id]->m_abColumnInteractive[0] = interactive;
            gScriptMenuPanels[id]->m_abColumnInteractive[1] = 1;
            gScriptMenuPanels[id]->m_nNumColumns = cols < 8 ? cols : 8;
            gScriptMenuPanels[id]->m_vPosnX = x;
            gScriptMenuPanels[id]->m_vPosnY = y;
            gScriptMenuPanels[id]->m_nAcceptedRow = (char)0x9d;
            gScriptMenuPanels[id]->m_nSelectedRow = 0;
            gScriptMenuPanels[id]->m_nNumRows = (char)(gScriptMenuPanels[id]->m_nNumColumns * gScriptMenuPanels[id]->m_nNumColumns);
            Func_59f170_59f(id);
            break;
    }
    gNumMenusInUse++;
    return id;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).

// 0x59ecd0
void Func_59ecd0(unsigned char menu, unsigned char col, const char* text) {
    if (text) {
        strcpy(gScriptMenuPanels[menu]->m_aacColumnHeaders[col], text);
        return;
    }
    gScriptMenuPanels[menu]->m_aacColumnHeaders[col][0] = 0;
}


// one cell's label (NULL: empty), its numbers -1; the row count recounted

// 0x59ed70
void Func_59ed70(unsigned char menu, unsigned char col, unsigned char row, const char* text) {
    int i = col * 12 + row;
    CMenuPanel** pm = &gScriptMenuPanels[menu];
    if (text)
        strcpy((*pm)->m_aaacRowTitles[0][i], text);
    else
        (*pm)->m_aaacRowTitles[0][i][0] = 0;
    (*pm)->m_aanNumberInRowTitle[0][i] = -1;
    (*pm)->m_aadw2ndNumberInRowTitle[0][i] = -1;
    CountRows_59e(*pm);
}

// the same with the cell's two numbers

// 0x59ee00
void Func_59ee00(unsigned char menu, unsigned char col, unsigned char row, const char* text, int n0, int n1) {
    int i = col * 12 + row;
    CMenuPanel** pm = &gScriptMenuPanels[menu];
    if (text)
        strcpy((*pm)->m_aaacRowTitles[0][i], text);
    else
        (*pm)->m_aaacRowTitles[0][i][0] = 0;
    (*pm)->m_aanNumberInRowTitle[0][i] = n0;
    (*pm)->m_aadw2ndNumberInRowTitle[0][i] = n1;
    CountRows_59e(*pm);
}

// a colour grid menu: 64 car colours (+0..+0x3f of the menu), each the first not within 15 per channel
// of one taken before (the next index otherwise, giving up at 0x80)

// 0x59f170
void Func_59f170_59f(unsigned char menu) {
    CRGBAOutOfLine taken[64];
    for (int i = 0; i < 64; i++) {
        CRGBA c(0, 0, 0, 0xff);
        CRGBAOutOfLine* d = &taken[i];
        d->r = c.r;
        d->g = c.g;
        d->b = c.b;
        d->a = c.a;
    }
    unsigned char idx = 0;
    unsigned char n = 0;
    unsigned char total = 1;
    do {
        unsigned rgb = gCarColours[idx];
        unsigned char start = idx;
        CRGBA c((unsigned char)rgb, (unsigned char)(rgb >> 8), (unsigned char)(rgb >> 16), 0xff);
        bool similar = false;
        CRGBAOutOfLine* t = &taken[0];
        for (int k = total; k; k--, t++) {
            if (n && c.r > t->r - 15 && c.g > t->g - 15 && c.b > t->b - 15 && c.r < t->r + 15 && c.g < t->g + 15 && c.b < t->b + 15)
                similar = true;
        }
        if (similar) {
            idx++;
            if (idx < 0x80)
                continue;
            idx = start;
        }
        total++;
        memcpy(&taken[n], &c, 4);
        gScriptMenuPanels[menu]->m_anUsedCarColors[n] = idx;
        n++;
        idx = 0;
    } while (total < 0x41);
}

// every script menu deleted

// name: Android CMenuSystem::Initialise (same body)
// 0x59f350
void InitialiseMenuSystem() {
    for (unsigned i = 0; i < 2; i++) {
        if (!gMenuInUse[i])
            continue;
        unsigned char k = (unsigned char)i;
        if (!gMenuInUse[k])
            continue;
        operator delete(gScriptMenuPanels[k]);
        --gNumMenusInUse;
        gMenuInUse[k] = 0;
        char c = 0;
        gActiveScriptMenu = c;
        if (gMenuInUse[0] == c) {
            while (c < 2 && !gMenuInUse[++c]);
            gActiveScriptMenu = c;
            if (c == 2)
                gActiveScriptMenu = 0;
        }
    }
    gActiveScriptMenu = 0;
}

// a menu's input by its type (0 list, 1 grid)

// 0x59f670
void Func_59f670(unsigned char menu) {
    switch ((unsigned char)gScriptMenuPanels[menu]->m_nType) {
        case 0:
            Func_59d820(menu);
            break;
        case 1:
            Func_59dbf0(menu);
            break;
    }
}

// a menu drawn by its type

// 0x59f6b0
void Func_59f6b0(unsigned char menu, char active) {
    switch ((unsigned char)gScriptMenuPanels[menu]->m_nType) {
        case 0:
            DisplayStandardMenu(menu, active);
            break;
        case 1:
            Func_59e7c0(menu, active);
            break;
    }
}

// one menu (or, for -99, every menu with the active one last) drawn, the active / given one's input
// processed when interactive

// 0x59f6f0
void Func_59f6f0(int a) {
    char id = (char)a;
    if (id == -99) {
        unsigned char act = (unsigned char)gActiveScriptMenu;
        for (unsigned char i = 0; i < 2; i++) {
            if (i != (char)act && gMenuInUse[i]) {
                if (gScriptMenuPanels[i]->m_nType == 0) {
                    DisplayStandardMenu(i, 0);
                    act = (unsigned char)gActiveScriptMenu;
                } else if (gScriptMenuPanels[i]->m_nType == 1) {
                    Func_59e7c0(i, 0);
                    act = (unsigned char)gActiveScriptMenu;
                }
            }
        }
        if (!gMenuInUse[(char)act])
            return;
        if (gScriptMenuPanels[act]->m_nType == 0) {
            DisplayStandardMenu(act, 1);
            act = (unsigned char)gActiveScriptMenu;
        } else if (gScriptMenuPanels[act]->m_nType == 1) {
            Func_59e7c0(act, 1);
            act = (unsigned char)gActiveScriptMenu;
        }
        if (gScriptMenuPanels[(char)act]->m_abColumnInteractive[0]) {
            if (gScriptMenuPanels[act]->m_nType == 0)
                Func_59d820(act);
            else if (gScriptMenuPanels[act]->m_nType == 1)
                Func_59dbf0(act);
        }
    } else if (gMenuInUse[id]) {
        if (gScriptMenuPanels[(unsigned char)a]->m_nType == 0)
            DisplayStandardMenu((unsigned char)a, 1);
        else if (gScriptMenuPanels[(unsigned char)a]->m_nType == 1)
            Func_59e7c0((unsigned char)a, 1);
        if (gScriptMenuPanels[id]->m_abColumnInteractive[0])
            Func_59f670((unsigned char)a);
    }
}

// out = a + b (2d)

// 0x59f850
CVector2D Add2D(const CVector2D& a, const CVector2D& b) {
    return CVector2D(a.x + b.x, a.y + b.y);
}

// 0x59f870 target: ??_0CVector2D@@QAEAAV0@M@Z
CVector2D& CVector2D::operator/=(float f) {
    f = 1.0 / f;
    x = f * x;
    y = f * y;
    return *this;
}

// a list menu's input: the active menu kept on a used one, accept / back sounds, up / down (pad, mouse
// wheel) to the previous / next enabled labelled row, wrapping

// Retail leaf entries return incoming ECX without accessing storage. The owning
// types are unestablished; fastcall adapters preserve the observed x86 ABI.
// 0x59f8a0
void* __fastcall Func_59f8a0(void* self) { return self; }
