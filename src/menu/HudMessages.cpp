// Boundary: unproven: objmap low confidence; help and big-message text, sprite release and the ped/HUD helpers of 0x594860-0x5966f0 (SetHelpMessage and SetBigMessage are declared in HudMessages.h)

#include "HudMessages.h"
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
extern char gGxtBuf [552];
extern CHudColours gHudColours;
extern int gScreenW;
extern unsigned gTime2;
bool CHud::m_Wants_To_Draw_Hud; // 0xc3552a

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
extern char gMsg[8]; // 0x9e3aa4

// (the object at 0xc33938), then HUD colours and loading screens (0x59c7a0-; maybe another object).
int gHelpState; // 0xc3559c
// The pointer at 0xc0fd20 is called like QueryPerformanceCounter's 64-bit result (edx:eax).
extern __int64 (*g_pfnReadCounter)(); // 0xc0fd20
// ---- merged from the exe bring-up (build/exe/pending) ----
extern CAudioEngine AudioEngine;          // 0x93c998
extern CText gText;                 // 0x949960
#define gTime2 gTime2
extern unsigned char gPlayerIndex;
extern float gTimeStep;                          // 0xc0fd50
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
extern float gHelpMessageStatValue;            // 0xc35590
extern float gHelpLines;          // 0xc3558c
extern CSprite2d gFistSprite[6];                       // 0xc3630c
extern int gScreenH;
extern int gLoadingScreenIndex;
extern bool gLoadingFading;
int AddTxdSlot(const char* name);                      // 0x7662c0
bool LoadTxd(int slot, const char* path);              // 0x7666f0
void AddTxdRef(int slot);                              // 0x766060
void PushCurrentTxd();                                 // 0x765cd0
void SetCurrentTxd(int slot);                          // 0x766020
void PopCurrentTxd();                                  // 0x765ce0
void SetDefaultRenderStates();                      // 0x7615a0: default render states
__declspec(noinline) void DrawLoadingScreen(); // 0x59c870: draws the loading screen
void DrawLoadingBar();                      // 0x59cc50: loading bar
void ShowFrame(RwCamera* cam);             // 0x637290: show the frame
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
int FindTxdSlot(const char* name);        // 0x765ea0
bool LoadTxd(int slot, const char* file); // 0x7666f0
// 0x9408e0: texture name, mask name ("" = no mask) (FRONTEN1.TXD)
// 0x940998 (FRONTEN_pc.TXD)
// 0x940948 (FRONTEN2.TXD)
__forceinline static void LoadFrontendSprites(const char* slotName, const char* file, tSpriteNameMask* names, int n, CSprite2d* sprites) {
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
__declspec(noinline) void SetZoneName(const char* a, int b);   // 0x594c80
static __forceinline bool PadJustPressed(CPad* p, short CControllerState::*b) { return p->NewState.*b && !(p->OldState.*b); }
void FontSetBackground(unsigned char a, unsigned char b); // 0x736e90
void FontSetProportional(unsigned char a);                  // 0x736e80
void FontSetOrientation(unsigned char a);                  // 0x736ef0: alignment
void FontSetWrapx(float a);                          // 0x736d70: wrap x
void FontSetRightJustifyWrap(float a);                          // 0x736d90
void FontSetCentreSize(float a);                          // 0x736d80
void FontSetFontStyle(unsigned char a);                  // 0x736d30: font style
void FontSetScale(float x, float y);                // 0x736c00: scale
void FontSetScaleForLanguage(float x, float y);                 // 0x736c20: scale (language adjusted)
void FontSetEdge(unsigned char a);                  // 0x736e60: edge
void FontSetColor(CRGBA c);                  // 0x736ca0: colour
void FontSetDropColor(CRGBA c);                   // 0x736db0: drop colour
void PrintString(float x, float y, const char* s);  // 0x738180
void FontSetDropShadowPosition(unsigned char a);                                                            // 0x736e40
void GxtStrcpy(const char* src, char* dst);                                            // 0x735c40
void InsertNumbers(const char* s, int n0, int n1, int n2, int n3, int n4, int n5, char* out); // 0x6cb9c0
void WorldToRadar(float* radar, float* world);        // 0x5a06c0
float LimitRadarPoint(float* radar);                     // 0x5a0420
void RadarToScreen(float* screen, float* radar);       // 0x5a0620
void MenuSystemProcess(int sprite);                        // 0x59f6f0
void FontSetDropShadowPosition(unsigned char enable);              // 0x736e40
extern char gStatNameBuf[356];                             // 0xbfe9b0
#define SW gScreenW
#define SH gScreenH
#define SCX(v, k) (SW != 640 ? (float)(SW * (k)) : (v))
#define SCY(v, k) (SH != 448 ? (float)(SH * (k)) : (v))
static const char* OnOffLabel(char v) { return v ? "FEM_ON" : "FEM_OFF"; }
char CreateMenuPanel(unsigned char type, const char* title, float x, float y, float w, unsigned char cols, char interactive,
                 char background, char align);                                         // 0x59f3d0
void InsertMenu(unsigned char menu, unsigned char col, const char* head, const char* r0, const char* r1,
                 const char* r2, const char* r3, const char* r4, const char* r5, const char* r6, const char* r7,
                 const char* r8, const char* r9, const char* r10, const char* r11); // 0x59ee90
static void ProjectMapCursor(float x, float y, float (&screen)[2]) {
    float world[2] = {x, y};
    float radar[2];
    WorldToRadar(radar, world);
    LimitRadarPoint(radar);
    RadarToScreen(screen, radar);
}
static bool IsSliderAction(unsigned char a) {
    return a == 0x15 || a == 0x1b || a == 0x1c || a == 0x1d || a == 0x3d || a == 0x3e;
}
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
void RemoveTxdSlot(int slot);                    // 0x766310
extern char gCutsceneRunning;                                                                             // 0xbd6f3d
void GxtStrncpy(char* dst, const char* src, unsigned short n);                                    // 0x6cb690 (copies at most n)
void ExpandKeyTokens(char* s);                                                                    // 0x6cbc50
bool GxtStrncmp(const char* a, const char* b, unsigned short n);                                  // 0x6cb700
void AddToBrief(const char* text, int n1, int n2, int n3, int n4, int n5, int n6, const char* s); // 0x6cb890
char gBigMessagePrev[0x380]; // 0xc35a68 (parallel to 0xc35de8: 7 slots of 0x80)
extern short gFlashItem;                  // 0xc36300 (the HUD item flashing: 3 armour, 4 health)
float GetStatModifier(int which); // 0x570260
#define CURRENT_WEAPON_SLOT(p) (&(p)->m_weapons[(p)->m_currentWeaponSlot])
struct CWeaponInfo;
extern char gCutsceneProcessing;                   // 0xbd6f3e
unsigned GetTimeElapsedInMilliseconds();        // 0x41cbe0: frame time (ms)
static CVector* PlaceablePosPtr(CPlaceable* e) {
    return e->m_matrix ? &e->m_matrix->pos : e->m_placement.GetPos();
}
#define PLAYER_VEHICLE (FindPlayerVehicle(-1, false))
float GetYPosBasedOnHealth(unsigned char player, float y, char a); // 0x594c20
void FontSetJustify(unsigned char a);                                                            // 0x736ee0
float GetStatValue(unsigned short stat);   // 0x56f540
static __forceinline void SetBigMessageFont(float sx, float sy, float wrap, unsigned char style, unsigned char colour) {
    FontSetBackground(0, 0);
    FontSetJustify(0);
    FontSetScaleForLanguage((float)(SW / 640.0 * sx), (float)(SH / 448.0 * sy));
    FontSetOrientation(0);
    FontSetProportional(1);
    FontSetCentreSize((float)(SW / 640.0 * wrap));
    FontSetFontStyle(style);
    FontSetEdge(2);
    CRGBA c(0, 0, 0, 0xff);
    FontSetDropColor(c);
    FontSetColor(*gHudColours.GetRGBA(&c, colour));
}
struct CTask;
#define SetRectEdges(rc, l, t, r, b) (rc.left = (l), rc.top = (t), rc.right = (r), rc.bottom = (b))
#define ACTIVE_CAM_MODE (gCamera.m_cams[gCamera.m_nActiveCam].m_nMode)
static inline int PlayerWeaponType(CPlayerPed* p) {
    CPed* ped = (CPed*)p;
    return ped->m_weapons[ped->m_currentWeaponSlot].type;
}
#define PLAYER_WEAPON_TYPE(p) PlayerWeaponType(p)
void DrawHealthBar(int player, int x, int y);              // 0x595410
void DrawArmourBar(int player, int x, int y);              // 0x5951d0
void DrawBreathBar(int player, int x, int y);              // 0x5952f0
void DrawWeaponAmmo(CPed* ped, int x, int y, float alpha); // 0x595580
#define HUD_FADE_RESET(state, fade, time) \
    switch (state) {                     \
        case 0: fade = 0;                \
        case 1:                          \
        case 3: time = 5; state = 2;     \
    }
#define HUD_FADE_STEP(state, fade, time, ALPHA1, ALPHA)     \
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
#define HUD_FADE_CLAMP(alpha) \
    if (0.0f > alpha)        \
        alpha = 0.0f;        \
    if (alpha > 255.0)       \
        alpha = 255.0f;
void DrawVitalStats();           // 0x595890
void DrawFecTskBox();           // 0x596520
void MenuSystemProcess(int a);      // 0x59f6f0
extern "C" void __movsb(unsigned char*, const unsigned char*, size_t);
extern CMenuPanel* gScriptMenuPanels [2];
void ActivateItems(unsigned char menu, char a, char b, char c, char d, char e, char f, char g, char h, char i,
                     char j, char k, char l); // 0x59ea50 (rows enabled)
unsigned short GxtStrlen(const char* s); // 0x6cb670
static inline void FixMenuSelection(unsigned char menu) {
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
static __forceinline void FixMenuSelectionInline(unsigned char menu) {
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
static inline void CountMenuRows(CMenuPanel* m) {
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
static inline bool IsMenuRowSelectable(CMenuPanel* m, int r) { return m->m_abRowSelectable[r] && m->m_aaacRowTitles[0][r][0]; }
static inline CRGBA FadedHudColour(int i, unsigned char fade) {
    unsigned* colours = gHudColours.m_colours;
    unsigned char* c = (unsigned char*)&colours[i];
    return CRGBA(c[0] - fade, c[1] - fade, c[2] - fade, 0xff);
}
static inline float MenuColumnX(CMenuPanel* m, int col, unsigned short xoff, char align) {
    if (align == 0)
        return m->m_afColumnWidth[col] * 0.5 + xoff + gScreenW / 640.0 * 10.0 + m->m_vPosnX;
    if (align == 2)
        return xoff + gScreenW / 640.0 * 10.0 + m->m_vPosnX + m->m_afColumnWidth[col];
    return xoff + gScreenW / 640.0 * 10.0 + m->m_vPosnX;
}
void DrawQuad_758150(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                     const CRGBA& c); // 0x758150
int GetSkillStatIndex(int weaponType);                                                                                                           // 0x777250 the weapon type's skill stat
extern unsigned char gClockDayOfWeek;                                                                                                          // 0xbfd4c3 day of the week
static inline CPedIntelligence* PlayerIntelligence() { return gPlayerInfos[gPlayerIndex].m_ped->m_intelligence; } // the current player ped's intelligence

extern float gStatReactions_c0c138[0x3c]; // 0xc0c138 (Stats.cpp): 12.. and 46.. are the weapon skill entries, stat - 0x45

// 0x5948b0
void ShutdownHud() {
    for (int i = 0; i < 6; ++i)
        gFistSprite[i].DeleteTexture();
    RemoveTxdSlot(FindTxdSlot("hud"));
}


// name: Android CHud::ReInitialise (same resets)
// 0x5948e0
void ReInitialiseHud() {
    CHud::m_Wants_To_Draw_Hud = true;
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
    memset(gBigMessageInUse, 0, sizeof(gBigMessageInUse));
    gOddJob2XOffset = 0.0f;
    for (int i = 0; i < 4; ++i) gCounterFlashFrames[i] = 0;
    memset(gCounterOnLastFrame, 0, sizeof(gCounterOnLastFrame));
    gClockShownLastFrame = 0;
    gClockFlashFrames = 0;
    gHudDontDisplayRadar = 0;
    gHudForceDisplayWithCounters = 0;
    gHudDontDisplayVehicleName = 0;
    gHudDontDisplayAreaName = 0;
    gFlashItem = -1;
    gOddJob2On = 0;
    gOddJob2Timer = 0;
    gOddJob2OffTimer = 0.0f;
    gLastTimeEnergyLost = gPlayerInfos[gPlayerIndex].m_nLastTimeEnergyLost;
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
    gLastDisplayScore = gPlayerInfos[gPlayerIndex].m_nDisplayMoney;
    gDisplayScoreState = 0x5;
    gWantedState = 0x5;
    gWeaponState = 0x5;
    gHudDrawClock = 0x1;
}

// Resets a block of globals; per slot i < 7 with value 0.0 at 0xc3550c, clears its 0x80 bytes
// (slots 1 and 4 kept when keep is set).

// 0x594b00
void GetRidOfAllHudMessages(bool keep) {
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
char IsHelpMessageActive() { return gHelpState != 0; }

// a HUD row's y: moved up by `rows` (448-line units) while the player's max health is below 101 (no
// longer health bar row)

// 0x594c20
float GetYPosBasedOnHealth(unsigned char player, float y, char rows) {
    float r = y;
    if (gPlayerInfos[player].m_nMaxHealth < 101.0)
        r = y - SH / 448.0 * rows;
    return r;
}

// 0x594c80
void SetZoneName(const char* v, int force) {
    if ((char)force || (!gCurrArea && !gZoneState))
        gHudZoneNameNext = v;
}

// a help box text (not during cutscenes and similar): unless the same permanent text is up, the box
// restarts with it (quick, permanent; optionally also added to the brief list via 0x6cb890)

// 0x594860
int DeadCode_594860(int value) { return (unsigned)value - 10 <= 5; }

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
void SetVehicleName(const char* name) { gHudVehicleName = name; }

// 0x595090
void SetHudMessage(const char* s) {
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
            if (text[i] != gBigMessagePrev[5 * 0x80 + i]) {
                gOddJob2OffTimer = 0.0f;
                gOddJob2On = 0;
            }
            gBigMessage[5][i] = text[i];
            gBigMessagePrev[5 * 0x80 + i] = text[i];
        }
    } else {
        for (; i < 0x80 && text[i]; i++)
            gBigMessage[slot][i] = text[i];
        text[0] = 0;
    }
    gBigMessage[slot][i] = 0;
    (&gBigMessagePrev[0])[slot * 0x80 + i] = 0;
}

// 0x5951b0
void ResetWastedText() {
    gBigMessageInUse[2] = 0.0f;
    gBigMessage[2][0] = 0;
    gBigMessageInUse[0] = 0.0f;
    gBigMessage[0][0] = 0;
}

// the armour bar (flashing while it is the flashing HUD item), shown above 1 armour

// 0x5951d0
void DrawArmourBar(int player, int x, int y) {
    if ((gFlashItem != 3 || (CTimer::m_FrameCounter & 8)) &&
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
void DrawHealthBar(int player, int x, int y) {
    unsigned char frame = (unsigned char)CTimer::m_FrameCounter;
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
void DrawWeaponAmmo(CPed* ped, int x, int y, float alpha) {
    int type = CURRENT_WEAPON_SLOT(ped)->type;
    int clipSize = GetWeaponInfo(type, ped->GetCurrentWeaponSkill())->clipSize;
    int total = CURRENT_WEAPON_SLOT(ped)->total;
    if (clipSize >= 2 && clipSize < 1000) {
        if (CURRENT_WEAPON_SLOT(ped)->type == 0x25) {
            int clip = CURRENT_WEAPON_SLOT(ped)->inClip;
            int n = (total - clip) / 10;
            sprintf(gStatNameBuf, "%d-%d", n > 9999 ? 9999 : n, clip / 10);
        } else {
            int clip = CURRENT_WEAPON_SLOT(ped)->inClip;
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
    float left = total - CURRENT_WEAPON_SLOT(ped)->inClip;
    if (left <= 9999.0 && left != 9999.0f && !CDarkel::FrenzyOnGoing()) {
        int t = CURRENT_WEAPON_SLOT(ped)->type;
        if (t != 0 && t != 0x28 && (unsigned)(t - 10) > 5 && t != 0x2e && GetWeaponInfo(t, 1)->fireType != 5 &&
            GetWeaponInfo(CURRENT_WEAPON_SLOT(ped)->type, 1)->slot > 1) {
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
void SetHelpMessageStatUpdate(char increment, short statId, float value, float maxValue) {
    if (gBigMessage[4][0] || gMsg[0] || gReplayMode == 1 || gCutsceneProcessing)
        return;
    memset(gHelpMessageToPrint, 0, 400);
    memset(gLastHelpMessage, 0, 400);
    memset(gHelpMessage, 0, 400);
    if (gHelpState && GxtStrncmp(gHelpMessage, gHelpMessageToPrint, 400))
        return;
    memset(gLastHelpMessage, 0, 400);
    gHelpMessageStatId = statId;
    gHelpMessageStatValue = value;
    gHelpState = 0;
    gHelpMessageQuick = 0;
    gHelpMessagePermanent = 0;
    gHelpMessageStatMax = (unsigned short)maxValue; // original: inline fistp dword + 16-bit store; (unsigned char) inlines but truncates
    short* sg = (short*)gStatNameBuf;
    if (increment)
        *sg = '+';
    else
        *sg = '-';
    GxtStrcpy(gStatNameBuf, gHelpMessage);
}

// a help message from a text with a number inserted; quick: also kept as the previous / permanent one

// 0x594f60
void SetHelpMessageWithNumber(const char* text, int number, unsigned char quick, char permanent) {
    char buf[0x320];
    if (gBigMessage[4][0] || gMsg[0] || gReplayMode == 1 || gCutsceneProcessing)
        return;
    InsertNumbers(text, number, -1, -1, -1, -1, -1, buf);
    GxtStrlen(buf);
    GxtStrncpy(gHelpMessage, buf, 400);
    ExpandKeyTokens(gHelpMessage);
    memset(gLastHelpMessage, 0, 400);
    if (permanent) {
        gHelpState = 1;
        GxtStrncpy(gHelpMessageToPrint, gHelpMessage, 400);
        GxtStrncpy(gLastHelpMessage, gHelpMessage, 400);
    } else {
        gHelpState = 0;
    }
    gHelpMessageStatValue = 0.0f;
    gHelpMessagePermanent = permanent;
    gHelpMessageQuick = quick;
    gHelpMessageStatId = 0;
    gHelpMessageStatMax = 0x3e8;
}

// the player's breath bar (flashing when item 10 flashes)

// 0x5952f0
void DrawBreathBar(int player, int x, int y) {
    if (gFlashItem == 10 && !(CTimer::m_FrameCounter & 8))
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
void DrawFecTskBox() {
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

// the vital stats window ("FEH_STA", drawn while the pad shows them): name from Android CHud::DrawVitalStats,
// which CHud::Draw calls when GetDisplayVitalStats is set

// MSVC leaves an inline helper out of line here. Each bar evaluates the screen scale at its draw site.
#define STAT_BAR_595(y, barX, barOff, value) \
    DrawBarChart((float)(barX), (float)((barOff) + (y)), (unsigned short)(int)(gScreenW / 640.0 * 70.0), \
                 (unsigned char)(int)(gScreenH / 448.0 * 10.0), (value), 0, 0, 1, CRGBA(200, 200, 200, 0xff), \
                 CRGBA(0, 0, 0, 0))

// 0x595890
void DrawVitalStats() {
    if (gReplayMode == 1 || gCamera.m_WideScreenOn)
        return;
    CPlayerPed* ped = FindPlayerPed(-1);
    int weapon = ped->m_weapons[ped->m_currentWeaponSlot].type; // the current slot's weapon type
    if (weapon == 0x20)
        weapon = 0x1c;
    FontSetBackground(0, 0);
    FontSetColor(CRGBA(0xe1, 0xe1, 0xe1, 0xff));
    FontSetWrapx((float)(gScreenW / 640.0 * 640.0));
    FontSetRightJustifyWrap(0.0f);
    FontSetProportional(1);
    double sx = gScreenW / 640.0;
    short x = (short)(int)(sx * 10.0 + 40.0);
    short barX = (short)(int)(sx * 90.0 + 40.0);
    short barOff = (short)(int)(gScreenH / 448.0 * 5.0);
    short y;
    if (!PlayerIntelligence()->GetTaskSwim() && (weapon < 0x16 || weapon > 0x20)) {
        CRect r;
        r.left = 40.0f;
        double sy = gScreenH / 448.0;
        double top = gScreenH - 165.0 * sy;
        r.top = (float)(15.0 * sy + top);
        r.right = (float)(gScreenW / 640.0 * 170.0 + 40.0);
        r.bottom = (float)(sy * 127.0 + top);
        gMenu.DrawWindow_587b40(&r, "FEH_STA", 0, CRGBA(0, 0, 0, 0xbe), 0, true);
        sy = gScreenH / 448.0;
        y = (short)(int)(gScreenH - 165.0 * sy + 15.0 * sy * 2);
    } else {
        CRect r;
        r.left = 40.0f;
        double sy = gScreenH / 448.0;
        double top = gScreenH - 165.0 * sy;
        r.top = (float)top;
        r.right = (float)(gScreenW / 640.0 * 170.0 + 40.0);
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
    STAT_BAR_595(y, barX, barOff, (float)(GetStatValue(0x40) / 1000.0 * 100.0));
    y = (short)(int)(gScreenH / 448.0 * 15.0 + y);
    if (PlayerIntelligence()->GetTaskSwim()) {
        PrintString(lx, (float)y, gText.Get("STAT225"));
        STAT_BAR_595(y, barX, barOff, (float)(GetStatValue(0xe1) / 1000.0 * 100.0));
        y = (short)(int)(gScreenH / 448.0 * 15.0 + y);
    } else if ((unsigned)(weapon - 22) <= 10) {
        PrintString(lx, (float)y, gText.Get("CURWSKL"));
        int stat = GetSkillStatIndex(weapon);
        int idx = stat - 69;
        float level = gStatReactions_c0c138[46 + idx] * gStatReactions_c0c138[12 + idx];
        float v = GetStatValue(stat);
        if (v > 999.0) {
            v = 1.0f;
        } else {
            float t = (float)(gStatReactions_c0c138[12 + idx] * 0.1f + v) / level;
            t = floor(t);
            v = (float)(level / 1000.0 * t);
        }
        STAT_BAR_595(y, barX, barOff, (float)(v * 100.0));
        y = (short)(int)(gScreenH / 448.0 * 15.0 + y);
    }
    PrintString(lx, (float)y, gText.Get("STAT022"));
    STAT_BAR_595(y, barX, barOff, (float)(GetStatValue(0x16) / 1000.0 * 100.0));
    y = (short)(int)(gScreenH / 448.0 * 15.0 + y);
    PrintString(lx, (float)y, gText.Get("STAT023"));
    STAT_BAR_595(y, barX, barOff, (float)(GetStatValue(0x17) / 1000.0 * 100.0));
    y = (short)(int)(gScreenH / 448.0 * 15.0 + y);
    PrintString(lx, (float)y, gText.Get("STAT021"));
    STAT_BAR_595(y, barX, barOff, (float)(GetStatValue(0x15) / 1000.0 * 100.0));
    y = (short)(int)(gScreenH / 448.0 * 15.0 + y);
    PrintString(lx, (float)y, gText.Get("STAT025"));
    STAT_BAR_595(y, barX, barOff, (float)(GetStatValue(0x19) / 1000.0 * 100.0));
    y = (short)(int)(gScreenH / 448.0 * 15.0 + gScreenH / 448.0 * 3.0 + y);
    FontSetFontStyle(3);
    FontSetOrientation(2);
    FontSetScale(gScreenW / 640.0 * 0.7f, gScreenH / 448.0 * 0.7f);
    FontSetEdge(1);
    FontSetColor(CRGBA(200, 200, 200, 0xff));
    FontSetDropColor(CRGBA(0, 0, 0, 0xff));
    sprintf(gStatNameBuf, "DAY_%d", gClockDayOfWeek);
    PrintString(gScreenW / 640.0 * 160.0 + 40.0, (float)y, gText.Get(gStatNameBuf));
}
#undef STAT_BAR_595
