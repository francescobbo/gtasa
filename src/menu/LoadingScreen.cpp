// Boundary: unproven: loading screen functions (DrawLoadingScreen, LoadLoadingScreens, LoadingScreenStep) and their sprites, address run 0x59c820-0x59eca0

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
extern int gSaveSlotState [8];
extern char gGxtBuf [552];
extern CMouseControllerState gMouseCur;
extern CMouseControllerState gMouseOld;
extern CHudColours gHudColours;
extern CGammaControl gGammaControl;
extern int gScreenW;
extern unsigned gTime2;
extern char g_c354bb;
extern unsigned short gTimerFlash_c354bc [4];
extern char g_c354d2_9b9;
extern char g_c354d3;
extern float gArr_c3550c [7];
extern char g_c35528;
extern unsigned char gB_c35529;
extern char gField_c3552b;
extern const char* gField_c35574;
extern const char* g_c35588;
extern short gW_c35594;
extern char gField_c35596;
extern short gW_c35598;
extern char gArr_c355a8 [0x190];
extern char gArr_c35738 [0x190];
extern char gArr_c358c8 [0x190];
extern char g_c35de8[7][0x80]; // 0xc35de8 (7 text slots of 0x80; slot 5 is also copied to 0xc35a68 + 5 * 0x80)
extern char gArr_c36168 [0x190];
extern const char* gHudZoneNameNext;
extern unsigned char g_cb92d3;
extern char gMsg[8]; // 0x9e3aa4

// (the object at 0xc33938), then HUD colours and loading screens (0x59c7a0-; maybe another object).
extern short g_c004d8;            // 0xc004d8
extern short g_c00748;            // 0xc00748
extern int gHelpState;
// The pointer at 0xc0fd20 is called like QueryPerformanceCounter's 64-bit result (edx:eax).
extern __int64 (*g_pfnReadCounter)(); // 0xc0fd20
extern bool g_counterSuspendEnabled;  // 0xc0fd38
// ---- merged from the exe bring-up (build/exe/pending) ----
extern CAudioEngine AudioEngine;          // 0x93c998
extern MenuPage gMenuPages[44];
extern unsigned char g_bffbe0;
extern CText gText;                 // 0x949960
extern float g_bfc05c;
extern char gField_c33931;
extern char g_cb92d2;
extern float g_940130;
float Func_737a70(const char* s, bool a, bool b); // 0x737a70: string width
extern CText gText;      // 0x949960
#define gTime2 gTime2
extern CAudioEngine AudioEngine;           // 0x93c998
extern unsigned char gPlayerIndex;
extern float gTimeScale;                         // 0xc0fd58
extern float gTimeStep;                          // 0xc0fd50
extern float gTimeStepMin;                       // 0xc0fd48
extern float gF_c0fd44;                          // 0xc0fd44
unsigned char gUserPause; // 0xc0fd3a
extern unsigned char gCodePause;                 // 0xc0fd39
extern unsigned gPrevTimeInMs_c0fd60;            // 0xc0fd60
extern int g_c0fd64;                             // 0xc0fd64
extern int g_c0fd68;                             // 0xc0fd68
extern int g_c0fd5c;                             // 0xc0fd5c
extern int g_c0fd70;                             // 0xc0fd70
extern __int64 (*g_pfnReadCounter)();            // 0xc0fd20
extern __int64 gCounterStart;                    // 0xc0fd30
int FileRead(FILE* f, void* buf, int size);      // 0x5488f0
bool FileSeek(FILE* f, int offset, int origin); // 0x548930
void SetWorkDir(const char* dir);                // 0x548760
void SetUserFilesWorkDir();                      // 0x548800
extern unsigned char gPlayerIndex; // 0xc100bc
extern unsigned char gB_c354ba;
extern unsigned char gCounterOn_c354c4 [4];
extern unsigned gBreathBarDueTime; // 0xc3552c (last time the breath bar was due)
extern int gD_c35530;
extern int g_c35534;
extern int g_c35538;
extern int g_c3553c;
extern int g_c35540;
extern int gD_c35544;
extern int gD_c35548;
extern int gD_c3554c;
extern int gD_c35550;
extern int g_c35554;
extern int g_c35558;
extern int g_c3555c;
extern int g_c35560;
extern int g_c35564;
extern int g_c35568;
extern int g_c3556c;
extern int g_c35570;
extern int gVehNameState;
extern int gVehNameFade;
extern int gVehNameTime;
extern const char* gVehNameLast_c35584;
extern int gHelpState;             // 0xc3559c
extern int gHelpFade;
extern int gHelpTime;
extern int g_c35a58;
extern int g_c35a60;
extern const char* g_c362f8_596;
extern float g_9409e8;
extern float gHelpYOff;
extern float g_c354c8;
extern float gF_c354cc;
extern float gHelpLines;
extern float g_c35590;
extern short gW_c354b8;
extern short gW_c354d0;
extern short gFlashItem;
extern short g_c36304;
extern int g_c35a60;              // 0xc35a60
extern int g_c35a58;              // 0xc35a58
extern float g_c35590;            // 0xc35590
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
int gLoadingScreenIndex = -1; // 0x940a04
bool gLoadingFading; // 0xc3642c
bool gField_c3642e; // 0xc3642e
bool gField_c3642f; // 0xc3642f
bool gField_c36432; // 0xc36432
unsigned char gLoadingAlpha; // 0xc36430
void SetWorkDir(const char* dir);                      // 0x548760
int AddTxdSlot(const char* name);                      // 0x7662c0
bool LoadTxd(int slot, const char* path);              // 0x7666f0
void AddTxdRef(int slot);                              // 0x766060
void PushCurrentTxd();                                 // 0x765cd0
void SetCurrentTxd(int slot);                          // 0x766020
void PopCurrentTxd();                                  // 0x765ce0
DWORD Func_637260();                                   // 0x637260: time in ms
bool gLoadingInited; // 0xc36428
float gLoadingLastTime; // 0xc3644c seconds
void SetDefaultRenderStates();                      // 0x7615a0: default render states
__declspec(noinline) void DrawLoadingScreen(); // 0x59c870: draws the loading screen
void DrawLoadingBar();                      // 0x59cc50: loading bar
void ShowFrame(RwCamera* cam);             // 0x637290: show the frame
extern int gLoadingScreenIndex;          // 0x940a04
extern bool gLoadingFading;              // 0xc3642c
extern bool gField_c3642e;               // 0xc3642e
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
extern float gTimeStep_c0fd4c;    // 0xc0fd4c: frame time / 20 ms
extern char g_ce94eb;             // 0xce94eb
void Func_57a6a0(float ticks);    // (Timer.cpp)
void StreamingEnableTimer();      // (Timer.cpp)
extern int gScreenH;                      // 0xca3db4: screen height
void StreamingDisableTimer();             // 0x57a8b0
void MakeSpaceFor(unsigned size);         // 0x40f2e0: make streaming space
void Func_407e80();                       // 0x407e80
void Func_407e90();                       // 0x407e90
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
extern tSpriteNameMask gFrontendSprites2_940948[8];
__forceinline static void LoadSprites_586ad0(const char* slotName, const char* file, tSpriteNameMask* names, int n, CSprite2d* sprites) {
    PushCurrentTxd();
    int slot = FindTxdSlot(slotName);
    if (slot == -1)
        slot = AddTxdSlot(slotName);
    LoadTxd(slot, file);
    AddTxdRef(slot);
    SetCurrentTxd(slot);
    for (int i = 0; i < n; i++) {
        sprites[i].Func_7569f0(names[i].name, names[i].mask);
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
extern tSpriteNameMask gFrontendSprites3_940988[2];
void Func_54d6c0(); // 0x54d6c0
void Func_54d6e0(); // 0x54d6e0
extern float gMouseSensitivityMin_9409a8;
static __forceinline bool PadJust_5874d0(CPad* p, short CPad::*now, short CPad::*old) { return p->*now && !(p->*old); }
extern CAudioEngine AudioEngine; // 0x93c998
void Func_5a1e20(int x, int y);     // 0x5a1e20: request radar tile
void Func_5a1e70(int x, int y);     // 0x5a1e70: remove radar tile
void LoadRequestedModels();         // 0x40f5b0
void LoadAllRequestedModels_40fc00(bool onlyPriority); // 0x40fc00
void Func_764920(int a);       // 0x764920
void Func_7646e0(int a);       // 0x7646e0
extern int gLastCountedPage;
extern unsigned char gLastPageEntryCount;
void Font_736e90(unsigned char a, unsigned char b); // 0x736e90
void Font_736e80(unsigned char a);                  // 0x736e80
void Font_736ef0(unsigned char a);                  // 0x736ef0: alignment
void Font_736d70(float a);                          // 0x736d70: wrap x
void Font_736d90(float a);                          // 0x736d90
void Font_736d80(float a);                          // 0x736d80
void Font_736d30(unsigned char a);                  // 0x736d30: font style
void FontSetScale(float x, float y);                // 0x736c00: scale
void Func_736c20(float x, float y);                 // 0x736c20: scale (language adjusted)
void Font_736e60(unsigned char a);                  // 0x736e60: edge
void FontSetColor(CRGBA c);                  // 0x736ca0: colour
void Font_736db0(CRGBA c);                   // 0x736db0: drop colour
void PrintString(float x, float y, const char* s);  // 0x738180
void Func_736e40(unsigned char a);                                                            // 0x736e40
short GetNumberLines_738050(float x, float y, const char* s);                                 // 0x738050
void GxtStrcpy(const char* src, char* dst);                                            // 0x735c40
void InsertNumbers(const char* s, int n0, int n1, int n2, int n3, int n4, int n5, char* out); // 0x6cb9c0
extern char gCdMessageOverride_949982;
extern char gCdMessage_94998c [2660];
extern CAudioEngine AudioEngine;    // 0x93c998
extern char g_c007a2;                     // 0xc007a2
void ClearKeyboardStates();                                                           // 0x54fcc0: clear keyboard states
void ClearMouseStates();                                                           // 0x5526e0: clear mouse states
bool Func_779d00();                                                           // 0x779d00: exclusive video mode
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
#define PADD(p, o) (*(int*)((char*)(p) + (o)))
void Func_779cc0(int mode);             // 0x779cc0
void Func_5a2e50();                    // 0x5a2e50
void Func_552b40();                    // 0x552b40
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
extern unsigned short gMapKey_c005fc;
extern unsigned short gMapKey_c0063c;
extern char gMapTilesVisible;
extern unsigned gMapTilesStart;
extern char g_abbe21[6]; // 0xabbe21: six flags (cleared by the loop in InitScripts)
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
extern float g_bfc05c;                // 0xbfc05c
#define SW gScreenW
#define SH gScreenH
#define SCX(v, k) (SW != 640 ? (float)(SW * (k)) : (v))
#define SCY(v, k) (SH != 448 ? (float)(SH * (k)) : (v))
static const char* OnOff_58d120(char v) { return v ? "FEM_ON" : "FEM_OFF"; }
void Func_736da0(float a);             // 0x736da0
void Sprite2dInitPerFrame();           // 0x756aa0
void Func_737110();                    // 0x737110
void SetDefaultRenderStates();                    // 0x7615a0
extern unsigned char gPageBackgroundSprite;
extern unsigned g_c35488;
extern unsigned g_c35484;
extern unsigned g_c3547c_m;
extern char g_c35480;
extern int g_9409cc;
extern int g_9409c8;
extern char g_9409c6;
extern int gUserTrackState;
int RsCameraBeginUpdate(RwCamera* cam);    // 0x6372a0
void Func_7569a0();                    // 0x7569a0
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
extern char gPadValid;                   // 0xbfd70c
void ApplyVideoMode();                     // 0x743af0: apply the video mode
int FileGetSize(FILE* f); // 0x548980
int Func_637a10(int event, void* param); // 0x637a10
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
extern int g_c35a58;     // 0xc35a58
extern char g_bd6f3d;                                                                             // 0xbd6f3d
extern int gHelpState;                                                                            // 0xc3559c (permanent)
extern float g_c35590;                                                                            // 0xc35590
void GxtStrncpy(char* dst, const char* src, unsigned short n);                                    // 0x6cb690 (copies at most n)
void ExpandKeyTokens(char* s);                                                                    // 0x6cbc50
bool GxtStrncmp(const char* a, const char* b, unsigned short n);                                  // 0x6cb700
void AddToBrief(const char* text, int n1, int n2, int n3, int n4, int n5, int n6, const char* s); // 0x6cb890
extern char g_c35a68_595[0x380]; // 0xc35a68 (parallel to 0xc35de8: 7 slots of 0x80)
extern float g_c354c8;            // 0xc354c8
extern short g_c36304;            // 0xc36304
extern short gFlashItem;                  // 0xc36300 (the HUD item flashing: 3 armour, 4 health)
float GetStatModifier(int which); // 0x570260
#define WSLOT_595(p) (&(p)->m_weapons[(p)->m_currentWeaponSlot])
struct CWeaponInfo;
extern char gStatNameBuf[356];                               // 0xbfe9b0
extern char g_d16229;                   // 0xd16229
extern char g_bd6f3e;                   // 0xbd6f3e
extern char g_abb8eb;                   // 0xabb8eb
void Func_596e00();                     // 0x596e00
void Func_5985a0(int a);                // 0x5985a0
void Func_598790();                     // 0x598790
void Func_5998d0();                     // 0x5998d0
void Func_5992a0(int a);                // 0x5992a0
extern const char* gDisplayedName;
extern int g_c35a58;                    // 0xc35a58: state 0 off, 1 hold, 2 fade in, 3 fade out, 4 fade to next
extern int gNameFade; // 0xc35a5c fade (0..1000)
extern int g_c35a60;                    // 0xc35a60: time shown (ms)
extern char g_abbe20;
extern int g_9e22a4;                    // 0x9e22a4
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
void FontSetBackground(unsigned char a);                                                            // 0x736ee0
void Func_736eb0(CRGBA c);                                                             // 0x736eb0: background colour
void Func_736e40(unsigned char a);                                                            // 0x736e40: drop shadow
void DrawScriptSprites(char beforeFade);                                                      // 0x469980 (script rectangles / sprites of this pass)
extern int gHelpState;                     // 0xc3559c: 0 off, 1 shown, 2 fade in, 3 fade out, 4 fade to the next
extern int gHelpTime;                      // 0xc355a4 (ms shown)
extern int gHelpFade;                      // 0xc355a0 (0..600)
extern float gHelpLines;                   // 0xc3558c (lines + 3: seconds to show)
extern float g_c35590;                     // 0xc35590
extern float g_9409e8;                     // 0x9409e8 (box width, 200 by default)
extern float gHelpYOff;                    // 0x9409ec
extern float gTimeStep;                    // 0xc0fd50
extern char g_bd6f3d;                      // 0xbd6f3d
extern char gStatNameBuf[356];                    // 0xbfe9b0
void Func_736da0(float a);                 // 0x736da0
float Func_56f540(unsigned short stat);   // 0x56f540
int CGameLogic_IsCoopGameGoingOn();              // 0x444000
extern char g_bd6f3d;           // 0xbd6f3d
extern char gSubtitleDrawnInCutscene; // 0xc36324 (the subtitle was drawn in a cutscene)
extern char g_abbe37;           // 0xabbe37 (script-set subtitle position)
extern char g_c36302; // 0xc36302 (a wider HUD element shown)
extern float g_c354f0_598; // 0xc354f0 (slide position)
extern float g_c354d4_598; // 0xc354d4 (alpha)
extern float g_c354dc_599; // 0xc354dc (text alpha)
extern float gTimeStep;    // 0xc0fd50
extern char g_abb8f6;                  // 0xabb8f6 (which pass draws the style 3 text)
static __forceinline void BigMsgFont_599(float sx, float sy, float wrap, unsigned char style, unsigned char colour) {
    Font_736e90(0, 0);
    FontSetBackground(0);
    Func_736c20((float)(SW / 640.0 * sx), (float)(SH / 448.0 * sy));
    Font_736ef0(0);
    Font_736e80(1);
    Font_736d80((float)(SW / 640.0 * wrap));
    Font_736d30(style);
    Font_736e60(2);
    CRGBA c(0, 0, 0, 0xff);
    Font_736db0(c);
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
extern float g_bfc054;                                 // 0xbfc054 (the scope centre, screen fraction)
extern float g_bfc050;                                 // 0xbfc050
extern int g_abbe14; // 0xabbe14 (crosshair forced: 2 the textured one)
extern float gNearClip;                                // 0xccef2c (sprite near z)
extern char** gDefaultCrosshairTexture; // 0xc36314 (the default crosshair texture)
#define Set_59a(rc, l, t, r, b) (rc.left = (l), rc.top = (t), rc.right = (r), rc.bottom = (b))
#define CAMMODE_59A (gCamera.m_cams[gCamera.m_nActiveCam].m_nMode)
static inline int Weapon_59a(CPlayerPed* p) {
    CPed* ped = (CPed*)p;
    return ped->m_weapons[ped->m_currentWeaponSlot].type;
}
#define WEAPON_59A(p) Weapon_59a(p)
extern unsigned char gClockMinutes; // 0xbfd4c6
extern unsigned char gClockHours;   // 0xbfd4c7
extern int g_c35534;                                           // 0xc35534 weapon
extern int g_c35538;                                           // 0xc35538
extern int g_c3553c;                                           // 0xc3553c
extern int g_c35540;                                           // 0xc35540 (the weapon type shown)
extern int g_c35554;                                           // 0xc35554 money
extern int g_c35558;                                           // 0xc35558
extern int g_c3555c;                                           // 0xc3555c
extern int g_c35560;                                           // 0xc35560 (the money shown)
extern int g_c35564;                                           // 0xc35564 health/armour/breath
extern int g_c35568;                                           // 0xc35568
extern int g_c3556c;                                           // 0xc3556c
extern int g_c35570;                                           // 0xc35570 (the value shown)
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
extern char g_c3647b;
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
char gLoadingTitle_c363d8[0x50]; // 0xc363d8
char gLoadingText_c36388[0x50]; // 0xc36388
extern bool gLoadingInited; // 0xc36428
char g_c36429; // 0xc36429
char g_c3642a; // 0xc3642a
float g_c36438; // 0xc36438
float g_c3643c; // 0xc3643c
char g_c3642d_59c; // 0xc3642d
float gLoadingProgress; // 0xc36440
float gLoadingBarTime_c36448; // 0xc36448 when the bar first showed
extern float g_c3643c;                     // 0xc3643c
char g_c36378[16]; // 0xc36378
void RemoveTxdSlot(int slot);          // 0x766310
int gLoadingCount_940a08 = -1; // 0x940a08 loading steps so far (0x8c in all)
int gLoadingFirst_940a0c = -1; // 0x940a0c step of the first screen change, -1 before
extern float gLoadingProgress;   // 0xc36440: percent
extern float gLoadingLastTime;   // 0xc3644c: seconds
CMenuPanel* gMenus_c36470[2]; // 0xc36470
extern char gMenuUsed_c36478 [2];
void Func_59ea50_59f(unsigned char menu, char a, char b, char c, char d, char e, char f, char g, char h, char i,
                     char j, char k, char l); // 0x59ea50 (rows enabled)
void Func_59f170_59f(unsigned char menu);     // 0x59f170
char gActiveScriptMenu; // 0xc3647a
extern float g_9409b4;
extern float g_9409e0;
extern float g_9409fc;
extern float g_940a1c;
extern char gStatNameBuf[356]; // 0xbfe9b0 scratch string buffer
extern short g_c0076c; // 0xc0076c (pad state, see 0x591590)
extern short g_c004fc;
short g_c0078a; // 0xc0078a
short g_c0051a; // 0xc0051a
void FontRender();     // 0x737b80 (jumps to 0x737150, RenderFontBuffer)
void Func_77aa40();     // 0x77aa40
void Func_552d70();     // 0x552d70
extern int gQuitFlag; // 0xca3dbc (0: no CD)
int GxtStrlen(const char* s); // 0x6cb670
unsigned Func_41cbe0(); // 0x41cbe0
float gFadeStartTime; // 0xc36434 fade start time
float gLoadingStartTime; // 0xc36444 loading start
bool gField_c36431_59c; // 0xc36431
void Func_59d820(unsigned char menu);              // 0x59d820
void Func_59de10(unsigned char menu, char active); // 0x59de10
void Func_59e7c0(unsigned char menu, char active); // 0x59e7c0
static inline void FixSelection_59e(unsigned char menu) {
    CMenuPanel* m;
    for (;;) {
        m = gMenus_c36470[menu];
        int r = m->m_nSelectedRow;
        if (m->m_abRowSelectable[r] && m->m_aaacRowTitles[0][r][0] || r >= (unsigned char)m->m_nNumRows)
            break;
        m->m_nSelectedRow++;
    }
    if (m->m_nSelectedRow >= (unsigned char)m->m_nNumRows) {
        m->m_nSelectedRow = 0;
        for (;;) {
            m = gMenus_c36470[menu];
            int r = m->m_nSelectedRow;
            if (m->m_abRowSelectable[r] && m->m_aaacRowTitles[0][r][0] || r >= (unsigned char)m->m_nNumRows)
                break;
            m->m_nSelectedRow++;
        }
    }
    m = gMenus_c36470[menu];
    if (m->m_nSelectedRow >= (unsigned char)m->m_nNumRows)
        m->m_nSelectedRow = 0;
}
static __forceinline void FixSelectionInl_59e(unsigned char menu) {
    CMenuPanel* m;
    for (;;) {
        m = gMenus_c36470[menu];
        if (m->m_abRowSelectable[m->m_nSelectedRow] && m->m_aaacRowTitles[0][m->m_nSelectedRow][0] || m->m_nSelectedRow >= (unsigned char)m->m_nNumRows)
            break;
        gMenus_c36470[menu]->m_nSelectedRow++;
    }
    if (m->m_nSelectedRow >= (unsigned char)m->m_nNumRows) {
        m->m_nSelectedRow = 0;
        for (;;) {
            m = gMenus_c36470[menu];
            if (m->m_abRowSelectable[m->m_nSelectedRow] && m->m_aaacRowTitles[0][m->m_nSelectedRow][0] || m->m_nSelectedRow >= (unsigned char)m->m_nNumRows)
                break;
            gMenus_c36470[menu]->m_nSelectedRow++;
        }
    }
    m = gMenus_c36470[menu];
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
extern unsigned gCarColours[128]; // 0xbc5bc0 (RGB); 128 entries: the gap to the next global (g_bc5dc1) is 128 * 4 + 1
extern short gMouseWheelUp; // 0xc00756 (mouse wheel up, see 0x59d820)
extern short g_c004e6; // 0xc004e6
extern short gMouseWheelDown; // 0xc00758 (mouse wheel down)
extern short g_c004e8; // 0xc004e8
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
int Func_777250(int weaponType);                                                                                                           // 0x777250 the weapon type's skill stat
extern unsigned char gClockDayOfWeek;                                                                                                          // 0xbfd4c3 day of the week
static inline CPedIntelligence* PlayerIntel_595() { return gPlayerInfos[gPlayerIndex].m_ped->m_intelligence; } // the current player ped's intelligence
static inline void StatBar_595(float x, short y, short barX, short barOff, float value) {
    DrawBarChart((float)barX, (float)(barOff + y), (unsigned short)(int)(gScreenW / 640.0 * 70.0),
                     (unsigned char)(int)(gScreenH / 448.0 * 10.0), value, 0, 0, 1, CRGBA(200, 200, 200, 0xff),
                     CRGBA(0, 0, 0, 0));
}
extern float gStatReactions_c0c138[0x3c]; // 0xc0c138 (Stats.cpp): 12.. and 46.. are the weapon skill entries, stat - 0x45

// 0x59c870
void DrawLoadingScreen() {
    Sprite2dInitPerFrame();
    CRect rc;
    rc.left = -5.0f;
    rc.top = -5.0f;
    rc.right = (float)(gScreenW + 5);
    rc.bottom = (float)(gScreenH + 5);
    CRGBA c(0xff, 0xff, 0xff, 0xff);
    RwRenderStateSet(2, 3);
    if (!gLoadingFading) {
        if (!gField_c36432)
            gLoadingSprites[gLoadingScreenIndex].Func_757ee0(rc, c);
        return;
    }
    gLoadingSprites[gLoadingScreenIndex].Func_757ee0(rc, c);
    if (!gField_c3642e && !gField_c3642f) {
        c.a = 0xff - gLoadingAlpha;
        gLoadingSprites[gLoadingScreenIndex - 1].Func_757ee0(rc, c);
        return;
    }
    c.r = c.g = c.b = 0;
    c.a = gField_c3642e ? 0xff - gLoadingAlpha : gLoadingAlpha;
    DrawRect(rc, c);
}

// MODELS\TXD\loadscs.txd: sprite 0 is "title_pc_EU", 1..6 are loadsc<n> for a random order of the
// screens 0..14 (shuffled with srand(QueryPerformanceCounter low part)).
#pragma intrinsic(__movsb)

// 0x59c9b0
void LoadLoadingScreens() {
    LARGE_INTEGER t;
    char name[0x14];
    unsigned char order[16], picks[16];
    SetWorkDir("MODELS\\TXD\\");
    int slot = AddTxdSlot("loadscs");
    LoadTxd(slot, "loadscs.txd");
    AddTxdRef(slot);
    PushCurrentTxd();
    SetCurrentTxd(slot);
    for (int i = 0; i < 15; i++)
        order[i] = (unsigned char)i;
    QueryPerformanceCounter(&t);
    srand(t.LowPart);
    int i = 0;
    int left = i + 14;
    for (; i < 15; i++, left--) {
        int k;
        if (i == 0)
            k = 0;
        else {
            float f = (float)(rand() & 0xffff) * 3.0517578125e-05;
            k = (int)(f * (left + 1));
        }
        picks[i] = order[k];
        if (k < left)
            __movsb(&order[k], &order[k + 1], left - k);
    }
    picks[14] = order[0];
    for (int i = 0; i < 7; i++) {
        if (i == 0)
            sprintf(name, "title_pc_EU");
        else
            sprintf(name, "loadsc%d", picks[i]);
        gLoadingSprites[i].Func_7569b0(name);
    }
    PopCurrentTxd();
    SetWorkDir("");
}

// loading screen texts (GXT copies)

// 0x59cb00
void SetLoadingText_59cb00(const char* title, const char* text) {
    if (title) {
        GxtStrcpy(title, gLoadingTitle_c363d8);
    } else {
        gLoadingTitle_c363d8[0] = 0;
    }
    if (text) {
        GxtStrcpy(text, gLoadingText_c36388);
        return;
    }
    gLoadingText_c36388[0] = 0;
}

// Once: loads the loading screens and notes the start time.

// 0x59cba0
void InitLoadingScreen(int unused) {
    if (gLoadingInited)
        return;
    LoadLoadingScreens();
    gLoadingLastTime = (float)(Func_637260() / 1000.0);
    gLoadingInited = true;
}

// 0x59cbe0
void Func_59cbe0() {}


// once after loading: adds the time since 0xc36438 (s) to 0xc3643c

// 0x59cbf0
void CdStreamRead() {
    if (gLoadingInited) {
        g_c36429 = 0;
        if (g_c3642a) {
            g_c3642a = 0;
            float t = (float)Func_637260() / 1000.0;
            g_c3643c = t - g_c36438 + g_c3643c;
        }
    }
}

// loading progress bar (HUD colour 4) at the bottom left

// 0x59cc50
void DrawLoadingBar() {
    CRGBA t(0, 0, 0, 0);
    CRGBA c(0, 0, 0, 0);
    c.r = gHudColours.GetRGBA(&t, 4)->r;
    c.g = gHudColours.GetRGBA(&t, 4)->g;
    c.b = gHudColours.GetRGBA(&t, 4)->b;
    float kx = (float)gScreenW / (float)640.0;
    float x = (float)50.0 * kx;
    float ky = (float)gScreenH / (float)448.0;
    float y = (float)gScreenH - (float)40.0 * ky;
    int w = (int)(kx * 180.0);
    int h = (int)(ky * 10.0);
    c.a = 0xff;
    if (g_c3642d_59c || !(gLoadingProgress > 0.0f) || !(gLoadingProgress < 100.0f))
        return;
    DrawBarChart(x, y, (unsigned short)w, (unsigned char)h, gLoadingProgress, 0, 0, 1, c,
                        CRGBA(0, 0, 0, 0));
    if (gLoadingBarTime_c36448 == 0.0f)
        gLoadingBarTime_c36448 = (float)Func_637260() / (float)1000.0 - g_c3643c;
}

// one loading screen frame

// 0x59cae0
void Func_59cae0(const char* text) { strcpy(g_c36378, text); }

// 0x59ce60
void RenderLoadingScreen_59ce60(int unused) {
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

// Fades the loading screen in over 50 frames (alpha 0, 5, ... 245), then one frame at 255.

// 0x59d160
void Func_59d160(int unused) {
    gField_c3642e = true;
    if (gLoadingScreenIndex == -1)
        gLoadingScreenIndex = 0;
    gLoadingFading = true;
    for (unsigned i = 0; i < 50; i++) {
        gLoadingAlpha = (unsigned char)(int)(i * 5.0f);
        RenderLoadingFrame();
    }
    gLoadingAlpha = 0xff;
    RenderLoadingFrame();
    gLoadingFading = false;
}

// Shows the loading screen for 200 frames at full alpha, then fades it out over 51 frames.

// 0x59d2b0
void Func_59d2b0(int unused) {
    gField_c3642e = true;
    gLoadingFading = true;
    for (int i = 200; i; i--) {
        gLoadingAlpha = 0xff;
        RenderLoadingFrame();
    }
    for (int k = 50; k >= 0; k--) {
        gLoadingAlpha = (unsigned char)(int)(k * 5.0);
        RenderLoadingFrame();
    }
    gField_c3642e = true;
}
// (audio: loading music fade)

// 0x59c820
void FreeLoadingSprites_54b(int unused) {
    gLoadingInited = false;
    for (int i = 0; i < 7; ++i)
        if (gLoadingSprites[i].m_pTexture)
            gLoadingSprites[i].DeleteTexture();
    int slot = FindTxdSlot("loadscs");
    if (slot != -1) {
        RemoveTxd(slot);
        RemoveTxdSlot(slot);
    }
}

// next loading screen (or, with last set, the final fade out): 20 frames, a 50-frame cross fade,
// one frame at full alpha; at the end the screens are unloaded

// 0x59d3f0
void NextLoadingScreen_59d3f0(int last) {
    gLoadingFading = true;
    if (last) {
        gField_c3642f = true;
    } else {
        if (++gLoadingScreenIndex >= 6)
            gLoadingScreenIndex = 6;
    }
    for (int i = 20; i; i--) {
        gLoadingAlpha = 0;
        RenderLoadingFrame();
    }
    for (unsigned i = 0; i < 0x32; i++) {
        gLoadingAlpha = (unsigned char)(int)(i * 5.0f);
        if (last || gField_c3642e)
            AudioEngine.ServiceLoadingTune(gField_c3642f ? (255.0f - gLoadingAlpha) / 255.0f : 1.0f);
        RenderLoadingFrame();
    }
    gLoadingAlpha = 0xff;
    RenderLoadingFrame();
    gField_c3642e = false;
    gLoadingFading = false;
    if (last) {
        gLoadingInited = false;
        for (int i = 0; i < 7; i++)
            if (gLoadingSprites[i].m_pTexture)
                gLoadingSprites[i].DeleteTexture();
        int slot = FindTxdSlot("loadscs");
        if (slot != -1) {
            RemoveTxd(slot);
            RemoveTxdSlot(slot);
        }
    }
}

// one loading step: progress, a new screen every 5.5 s (6 s after the first), the final fade at
// step 0x8c, else just a frame

// 0x59d660
void LoadingScreenStep() {
    if (gLoadingInited == 0)
        return;
    gLoadingCount_940a08++;
    if (gLoadingFirst_940a0c != -1)
        gLoadingProgress = (float)(gLoadingCount_940a08 - gLoadingFirst_940a0c) * (float)100.0 /
                           (float)(0x8c - gLoadingFirst_940a0c);
    float t = (float)Func_637260() / (float)1000.0; // the original reads the ms timer (0x637260), not the precise one
    float d = t - gLoadingLastTime;
    if (gLoadingCount_940a08 == 0x8c) {
        NextLoadingScreen_59d3f0(1);
        return;
    }
    if (gLoadingScreenIndex == 0 ? d >= 5.5f : d >= 6.0f) {
        NextLoadingScreen_59d3f0(0);
        gLoadingLastTime = t;
        if (gLoadingFirst_940a0c == -1)
            gLoadingFirst_940a0c = gLoadingCount_940a08;
        return;
    }
    RenderLoadingScreen_59ce60(-1);
}

// script menus (0x418 bytes each): +0x40 type, +0x41 row labels (10 chars, 12 per column of 4),
// +0x224 / +0x2e4 per-row numbers, +0x3a4 column headers (10 each), +0x3cc title, +0x3e2 row flags,
// +0x3ee / +0x3f2 per-column alignment / colour, +0x3f6 rows, +0x3f7 columns, +0x3f8 interactive,
// +0x3f9, +0x3fc column widths, +0x40c / +0x410 position, +0x414 background, +0x415, +0x416

// 0x59d750
void Func_59d750(unsigned char menu) {
    if (!gMenuUsed_c36478[menu])
        return;
    operator delete(gMenus_c36470[menu]);
    --g_c3647b;
    gMenuUsed_c36478[menu] = 0;
    gActiveScriptMenu = 0;
    if (!gMenuUsed_c36478[0]) {
        signed char a = 0;
        do {
            if (a >= 2)
                break;
            a++;
        } while (!gMenuUsed_c36478[a]);
        gActiveScriptMenu = a;
        if (a == 2)
            gActiveScriptMenu = 0;
    }
}

// 0x59d7c0
char Func_59d7c0_8d8(int id) {
    unsigned char menu = (unsigned char)id;
    if (gMenuUsed_c36478[menu])
        return gMenus_c36470[menu]->m_nAcceptedRow;
    return (char)0x9d;
}

// 0x59d7f0
char Func_59d7f0_8d7(int id) {
    unsigned char menu = (unsigned char)id;
    if (gMenuUsed_c36478[menu])
        return gMenus_c36470[menu]->m_nSelectedRow;
    return (char)0x9d;
}

// 0x89b280 target: ??__EgLoadingSprites@@YAXXZ

// 0x89d870 target: ??__FgLoadingSprites@@YAXXZ
CSprite2d gLoadingSprites[7]; // 0xc36454

// ---- bulk pass (agent 5): the rest of the unit, address order ----

// the menu manager's ctor

// 0x59cb50
float Func_59cb50(char raw) {
    float t = (float)Func_637260() / 1000.0;
    if (raw)
        return t;
    return t - g_c3643c;
}

// the next loading screen (up to 6), drawn unless fading

// 0x59cdb0
void Func_59cdb0() {
    if (gLoadingScreenIndex == 6 || gLoadingFading)
        return;
    gLoadingAlpha = 0xff;
    if (RwCameraBeginUpdate(gRwCamera)) {
        SetDefaultRenderStates();
        DrawLoadingScreen();
        DrawLoadingBar();
        RwCameraEndUpdate(gRwCamera);
        ShowFrame(gRwCamera);
    }
    gLoadingScreenIndex++;
}

// the loading screens start fading out

// 0x59ce10
void Func_59ce10() {
    gLoadingFading = 1;
    gLoadingAlpha = 0;
    gFadeStartTime = (float)Func_637260() / 1000.0 - g_c3643c;
}

// the loading screens' step: progress from the bar time, the next screen when due, the fade in / out
// and the music volume following it

// 0x59ced0
void Func_59ced0() {
    if (gLoadingBarTime_c36448 > 0.0f) {
        float t = (float)Func_637260() / 1000.0;
        float a = t - g_c3643c;
        gLoadingProgress = ((a - gLoadingBarTime_c36448) * 100.0) / (36.0 - (gLoadingBarTime_c36448 - gLoadingStartTime));
        if (gLoadingProgress > 100.0)
            gLoadingProgress = 100.0f;
    }
    if (!gField_c36432) {
        if (g_c3642d_59c) {
            float t = (float)Func_637260() / 1000.0;
            float a = t - g_c3643c;
            if (a - gLoadingStartTime > 5.5)
                Func_59cdb0();
        } else {
            if (gLoadingProgress > gLoadingScreenIndex * 16.666666)
                Func_59cdb0();
        }
        if (gField_c36431_59c) {
            if (!gLoadingFading) {
                if (gLoadingProgress >= 100.0) {
                    gField_c36432 = 1;
                    gField_c3642f = 1;
                    Func_59ce10();
                } else {
                    gLoadingAlpha = 0xff;
                    goto volume;
                }
            }
        }
    }
    if (!gLoadingFading) {
        gLoadingAlpha = 0xff;
    } else {
        float t = (float)Func_637260() / 1000.0;
        float elapsed = t - g_c3643c - gFadeStartTime;
        float dur = 2.0f;
        if (gLoadingScreenIndex >= 0 && (g_c3642d_59c || gField_c3642e))
            dur = 0.6f;
        if (dur < elapsed) {
            gLoadingFading = 0;
            gLoadingAlpha = 0xff;
            if (g_c3642d_59c && gField_c3642f) {
                gField_c3642f = 0;
                gField_c3642e = 1;
                g_c3642d_59c = 0;
                Func_59cdb0();
            } else {
                gField_c3642e = 0;
                gField_c3642f = 0;
            }
        } else {
            gLoadingAlpha = (unsigned char)(int)(elapsed / dur * 255.0);
        }
    }
volume:
    if (!g_c3642d_59c) {
        float v;
        if (gField_c3642e)
            v = gLoadingAlpha / 255.0;
        else if (gField_c3642f)
            v = (255.0 - gLoadingAlpha) / 255.0;
        else
            v = 1.0f;
        AudioEngine.ServiceLoadingTune(v);
    }
}

// a grid menu's input: accept (pad / mouse click) when the cell is enabled, arrows move by the row length

// 0x59dbf0
void Func_59dbf0(unsigned char menu) {
    CPad* pad = CPad::GetPad(0);
    if (pad->field_20 && !pad->field_50 || (gUserPause || gCodePause) && (CPad::GetPad(0), g_c0078a) && (CPad::GetPad(0), !g_c0051a)) {
        CMenuPanel* m = gMenus_c36470[menu];
        if (m->m_abRowSelectable[m->m_nSelectedRow])
            m->m_nAcceptedRow = m->m_nSelectedRow;
    }
    CMenuPanel* m = gMenus_c36470[menu];
    if (m->m_nAcceptedRow != m->m_nSelectedRow)
        m->m_nAcceptedRow = (char)0x9d;
    if (CPad::GetPad(0)->StickUpJustPushed() || gMenus_c36470[menu]->m_abColumnInteractive[1] && (pad = CPad::GetPad(0), pad->field_10) && !pad->m_OldDPadUp) {
        unsigned char c = gMenus_c36470[menu]->m_nNumColumns; // a local: the selection gets edx, the step edi
        if (gMenus_c36470[menu]->m_nSelectedRow >= c)
            gMenus_c36470[menu]->m_nSelectedRow -= c;
    }
    if (CPad::GetPad(0)->StickDownJustPushed() || gMenus_c36470[menu]->m_abColumnInteractive[1] && (pad = CPad::GetPad(0), pad->field_12) && !pad->field_42) {
        if (gMenus_c36470[menu]->m_nSelectedRow < (int)((unsigned char)gMenus_c36470[menu]->m_nNumRows - (unsigned char)gMenus_c36470[menu]->m_nNumColumns))
            gMenus_c36470[menu]->m_nSelectedRow += gMenus_c36470[menu]->m_nNumColumns;
    }
    if ((CPad::GetPad(0)->StickLeftJustPushed() || gMenus_c36470[menu]->m_abColumnInteractive[1] && (pad = CPad::GetPad(0), pad->field_14) && !pad->field_44) && gMenus_c36470[menu]->m_nSelectedRow > 0)
        gMenus_c36470[menu]->m_nSelectedRow--;
    if (!CPad::GetPad(0)->StickRightJustPushed()) {
        if (!gMenus_c36470[menu]->m_abColumnInteractive[1])
            return;
        pad = CPad::GetPad(0);
        if (!pad->field_16 || pad->field_46)
            return;
    }
    if (gMenus_c36470[menu]->m_nSelectedRow < (unsigned char)gMenus_c36470[menu]->m_nNumRows - 1)
        gMenus_c36470[menu]->m_nSelectedRow++;
}

// the selection moved to the next enabled, labelled row (wrapping to the first)

// the selection moved to the next enabled, labelled row (wrapping to the first)

// the twelve rows' enabled flags, then the selection fixed up

// 0x59ea50
void Func_59ea50_59f(unsigned char menu, char a, char b, char c, char d, char e, char f, char g, char h, char i,
                     char j, char k, char l) {
    int mi = menu;
    gMenus_c36470[mi]->m_abRowSelectable[0] = a;
    gMenus_c36470[mi]->m_abRowSelectable[1] = b;
    gMenus_c36470[mi]->m_abRowSelectable[2] = c;
    gMenus_c36470[mi]->m_abRowSelectable[3] = d;
    gMenus_c36470[mi]->m_abRowSelectable[4] = e;
    gMenus_c36470[mi]->m_abRowSelectable[5] = f;
    gMenus_c36470[mi]->m_abRowSelectable[6] = g;
    gMenus_c36470[mi]->m_abRowSelectable[7] = h;
    gMenus_c36470[mi]->m_abRowSelectable[8] = i;
    gMenus_c36470[mi]->m_abRowSelectable[9] = j;
    gMenus_c36470[mi]->m_abRowSelectable[10] = k;
    gMenus_c36470[mi]->m_abRowSelectable[11] = l;
    FixSelectionInl_59e(mi);
}

// one row's enabled flag, then the selection fixed up

// 0x59ebd0
void Func_59ebd0(unsigned char menu, unsigned char row, char on) {
    gMenus_c36470[menu]->m_abRowSelectable[row] = on;
    FixSelection_59e(menu);
}

// a column header (NULL: empty)

// 0x59d820
void Func_59d820(unsigned char menu) {
    if (gActiveScriptMenu < 0)
        gActiveScriptMenu = 1;
    while (!gMenuUsed_c36478[gActiveScriptMenu] && gActiveScriptMenu > 0)
        gActiveScriptMenu--;
    if (gActiveScriptMenu >= 2)
        gActiveScriptMenu = 0;
    while (!gMenuUsed_c36478[gActiveScriptMenu] && gActiveScriptMenu < 2)
        gActiveScriptMenu++;
    CPad* pad = CPad::GetPad(0);
    if (pad->field_1e && !pad->field_4e && !gUserPause && !gCodePause)
        AudioEngine.ReportFrontendAudioEvent(2, 0.0f, 1.0f);
    pad = CPad::GetPad(0);
    if (pad->field_20 && !pad->field_50 || (gUserPause || gCodePause) && (CPad::GetPad(0), g_c0078a) && (CPad::GetPad(0), !g_c0051a)) {
        if (!gUserPause && !gCodePause)
            AudioEngine.ReportFrontendAudioEvent(1, 0.0f, 1.0f);
        CMenuPanel* m = gMenus_c36470[menu];
        if (m->m_abRowSelectable[m->m_nSelectedRow])
            m->m_nAcceptedRow = m->m_nSelectedRow;
    }
    CMenuPanel* m = gMenus_c36470[menu];
    if (m->m_nAcceptedRow != m->m_nSelectedRow)
        m->m_nAcceptedRow = (char)0x9d;
    if ((unsigned char)gMenus_c36470[menu]->m_nNumRows <= 1)
        return;
    if (CPad::GetPad(0)->StickUpJustPushed() || gMenus_c36470[menu]->m_abColumnInteractive[1] && (pad = CPad::GetPad(0), pad->field_10) && !pad->m_OldDPadUp || (gUserPause || gCodePause) && (CPad::GetPad(0), gMouseWheelUp) && (CPad::GetPad(0), !g_c004e6)) {
        AudioEngine.ReportFrontendAudioEvent(3, 0.0f, 1.0f);
        char c;
        do {
            gMenus_c36470[menu]->m_nSelectedRow--;
            m = gMenus_c36470[menu];
            c = m->m_nSelectedRow;
            if (RowSelectable_59d(m, c))
                break;
        } while (c >= 0);
    }
    if (CPad::GetPad(0)->StickDownJustPushed() || gMenus_c36470[menu]->m_abColumnInteractive[1] && (pad = CPad::GetPad(0), pad->field_12) && !pad->field_42 || (gUserPause || gCodePause) && (CPad::GetPad(0), gMouseWheelDown) && (CPad::GetPad(0), !g_c004e8)) {
        AudioEngine.ReportFrontendAudioEvent(3, 0.0f, 1.0f);
        int r;
        do {
            gMenus_c36470[menu]->m_nSelectedRow++;
            m = gMenus_c36470[menu];
            r = m->m_nSelectedRow;
            if (RowSelectable_59d(m, r))
                break;
        } while (r < (unsigned char)m->m_nNumRows);
    }
    m = gMenus_c36470[menu];
    if (m->m_nSelectedRow < 0) {
        m->m_nSelectedRow = m->m_nNumRows - 1;
        for (;;) {
            m = gMenus_c36470[menu];
            char c = m->m_nSelectedRow;
            if (RowSelectable_59d(m, c) || c < 0)
                break;
            m->m_nSelectedRow--;
        }
    }
    m = gMenus_c36470[menu];
    if (m->m_nSelectedRow >= (unsigned char)m->m_nNumRows) {
        m->m_nSelectedRow = 0;
        for (;;) {
            m = gMenus_c36470[menu];
            int r = m->m_nSelectedRow;
            if (RowSelectable_59d(m, r) || r >= (unsigned char)m->m_nNumRows)
                break;
            m->m_nSelectedRow++;
        }
    }
}

// a colour grid menu drawn: the window (when it has a background; faded when not active), each cell's
// car colour inset by 3, the selected one framed in light grey

// 0x59e7c0
void Func_59e7c0(unsigned char menu, char active) {
    unsigned char fade = 0;
    if (!active)
        fade = 0x78;
    CMenuPanel* m = gMenus_c36470[menu];
    if (m->m_bColumnBackground) {
        float y = m->m_vPosnY;
        float size = (unsigned char)m->m_nNumColumns * m->m_afColumnWidth[0];
        float right = m->m_vPosnX + size;
        float bottom = size + y;
        CRect r;
        r.left = m->m_vPosnX;
        r.top = y;
        r.right = right;
        r.bottom = bottom;
        gMenu.DrawWindow_587b40(&r, 0, fade, CRGBA(0, 0, 0, 0xbe), 0, true);
    }
    m = gMenus_c36470[menu];
    unsigned char cols = m->m_nNumColumns;
    unsigned char idx = 0;
    for (unsigned char row = 0; row < cols; row++) {
        double dRow = row;
        for (unsigned char col = 0; col < (unsigned char)m->m_nNumColumns; col++) {
            unsigned rgb = gCarColours[(unsigned char)m->m_anUsedCarColors[idx]];
            float w = m->m_afColumnWidth[0];
            if (idx == m->m_nSelectedRow) {
                CRect r;
                r.left = col * w + m->m_vPosnX;
                r.bottom = m->m_vPosnY + w + w * dRow;
                r.right = m->m_vPosnX + w + col * w;
                r.top = m->m_vPosnY + w * dRow;
                DrawRect(r, CRGBA(0xe1, 0xe1, 0xe1, 0xff));
            }
            m = gMenus_c36470[menu];
            w = m->m_afColumnWidth[0];
            double fy = gScreenH / 448.0 * 3.0;
            double fx = gScreenW / 640.0 * 3.0;
            CRect r;
            r.top = m->m_vPosnY + fy + w * dRow;
            r.right = m->m_vPosnX + w - fx + col * w;
            r.bottom = m->m_vPosnY + w - fy + w * dRow;
            r.left = fx + m->m_vPosnX + col * w;
            DrawRect(r, CRGBA(rgb, rgb >> 8, rgb >> 16, 0xff));
            m = gMenus_c36470[menu];
            idx++;
        }
        m = gMenus_c36470[menu];
        cols = m->m_nNumColumns;
    }
}

// x of a list menu column's text by its alignment (0 centred, 2 right, else left)
// a list menu drawn: window with the title, column headers, then each row's cells in the colour of their
// state (selected, flagged, enabled, disabled), with their numbers; text shrunk to fit the column

// 0x59de10
void Func_59de10(unsigned char menu, char active) {
    double sy = gScreenH / 448.0;
    unsigned short rowY = (unsigned short)(int)(sy * 20.0);
    unsigned char fade = 0;
    if (!active)
        fade = 0x78;
    CMenuPanel* m = gMenus_c36470[menu];
    if (m->m_bColumnBackground) {
        unsigned short width = 0;
        unsigned char head = 0x32;
        for (int c = 0; c < (unsigned char)m->m_nNumColumns; c++) {
            width = (unsigned short)(int)((float)width + m->m_afColumnWidth[c]);
            if (m->m_aacColumnHeaders[c][0]) {
                head = 0x46;
                rowY = (unsigned short)(int)(sy * 40.0);
            }
        }
        CRect r;
        r.top = m->m_vPosnY;
        r.right = (float)width + gScreenW / 640.0 * 20.0 + m->m_vPosnX;
        r.bottom = sy * 16.0 * (unsigned char)m->m_nNumRows + m->m_vPosnY + head * sy;
        r.left = m->m_vPosnX;
        gMenu.DrawWindow_587b40(&r, gMenus_c36470[menu]->m_szTitle, fade, CRGBA(0, 0, 0, 0xbe), 0, true);
    }
    Font_736d30(1);
    FontSetScale(gScreenW / 640.0 * 0.52, gScreenH / 448.0);
    Func_736e40(2);
    Font_736db0(CRGBA(0, 0, 0, 0xff));
    Font_736ef0(0);
    m = gMenus_c36470[menu];
    for (unsigned char col = 0; col < (unsigned char)m->m_nNumColumns; col++) {
        if (m->m_aacColumnHeaders[col][0]) {
            char align = m->m_anColumnHeaderAlignment[col];
            if (align < 0)
                align = m->m_anColumnAlignment[col];
            Font_736ef0(align);
            unsigned char g = 0xe1 - fade;
            FontSetColor(CRGBA(g, g, g, 0xff));
            unsigned short xoff = 0;
            for (int c = 0; c < col; c++)
                xoff = (unsigned short)(int)((float)xoff + gMenus_c36470[menu]->m_afColumnWidth[c]);
            m = gMenus_c36470[menu];
            char* text = gText.Get(m->m_aacColumnHeaders[col]);
            float y = gScreenH / 448.0 * 20.0 + m->m_vPosnY;
            PrintString(ColumnX_59e(m, col, xoff, align), y, text);
        }
        m = gMenus_c36470[menu];
    }
    m = gMenus_c36470[menu];
    for (unsigned char row = 0; row < (unsigned char)m->m_nNumRows; row++) {
        for (unsigned char col = 0; col < (unsigned char)m->m_nNumColumns; col++) {
            int i = row + col * 12;
            if (!m->m_aaacRowTitles[0][i][0])
                continue;
            int colour;
            if (m->m_abColumnInteractive[0]) {
                if (row == m->m_nSelectedRow && m->m_abRowSelectable[row])
                    colour = 3;
                else if (m->m_abRowAlreadyBought[row])
                    colour = 1;
                else if (m->m_abRowSelectable[row])
                    colour = 12;
                else
                    colour = 8;
            } else if (m->m_abRowAlreadyBought[row]) {
                colour = 1;
            } else if (m->m_abRowSelectable[row]) {
                colour = 3;
            } else {
                colour = 12;
            }
            FontSetColor(HudColourFaded_59e(colour, fade));
            m = gMenus_c36470[menu];
            char* label = m->m_aaacRowTitles[0][i];
            if (*label) {
                char buf[0x1c8];
                InsertNumbers(gText.Get(label), m->m_aanNumberInRowTitle[0][i], m->m_aadw2ndNumberInRowTitle[0][i], -1, -1,
                              -1, -1, buf);
                Font_736ef0(gMenus_c36470[menu]->m_anColumnAlignment[col]);
                ExpandKeyTokens(buf);
                float scale = 0.52f;
                FontSetScale(gScreenW / 640.0 * 0.52, gScreenH / 448.0);
                while (gMenus_c36470[menu]->m_afColumnWidth[col] < Func_737a70(buf, true, false)) {
                    scale -= 0.05;
                    FontSetScale(gScreenW / 640.0 * scale, gScreenH / 448.0);
                }
                unsigned short xoff = 0;
                for (int c = 0; c < col; c++)
                    xoff = (unsigned short)(int)((float)xoff + gMenus_c36470[menu]->m_afColumnWidth[c]);
                m = gMenus_c36470[menu];
                float y = (float)rowY + m->m_vPosnY;
                PrintString(ColumnX_59e(m, col, xoff, m->m_anColumnAlignment[col]), y, buf);
            }
            m = gMenus_c36470[menu];
        }
        rowY = (unsigned short)(int)((double)rowY + gScreenH / 448.0 * 16.0);
        m = gMenus_c36470[menu];
    }
}

// a help box: the text (in a dark box sized to it) at (x, y) within width w, with the title above
