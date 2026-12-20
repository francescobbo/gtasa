#pragma once
#include "StaticObjects.h"
#include "Sprite2d.h"
#include "RGBA.h"
// one of the 25 slots at CMenuMgr+0x15d (0x105 bytes: a flag byte, then a text; filled from the file by
// 0x586ad0's loader, which reads "id#text#" pairs; the selection screens copy `name` to the text buffer)
struct CMissionPackSlot { // name from the "MPACK" files the loader reads
    unsigned char used;  // +0x0 (the loader stores atoi(id) there; the text screen tests it)
    char name[0x104];    // +0x1
};

// CMenuMgr: shared class of the units' copies CMenuMgr_4054, CMenuMgr_407, CMenuMgr_41b8, CMenuMgr_46d, CMenuMgr_48f (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CMenuMgr {
public:
    __declspec(noinline) void ShowMessage(const char* key, char black, char inFrame); // 0x58cfd0  (from IplStore.cpp)
    bool CheckMissionPackValidMenu();                // 0x591590  (from PlacedSlotParams.cpp)
    void LoadSettings();                              // 0x590720  (from PlatformHelpers.cpp)
    void Func_58cbc0(float x, float y, float w, const char* title, const char* text, char align);                       // 0x58cbc0 (Scripts/RunningScript.cpp)
    __declspec(noinline) void DrawWindow_587b40(const struct CRect* r, const char* title, unsigned char fade, CRGBA bg, int unused, bool fill); // 0x587b40 (Scripts/RunningScript.cpp)
    // the rest of the object (layout from 0x590720 only), written for menu/MenuMgr.cpp
    CMenuMgr();                                                                              // 0x588010
    ~CMenuMgr();                                                                             // 0x58d0c0
    void ShowNoCDMessage();                                                                           // 0x590410
    void Func_586e80(int a); // 0x586e80
    void Func_587770(char page);
    void Func_587960(char b);                                        // radar map tiles for the map page
    void ProcessMenu();                                              // menu process
    void ProcessUserInput();                                              // 0x593ec0: user input
    void Func_592ff0(char* a, char* b);                              // 0x592ff0
    void AdditionalOptionInput(char* a, char* b);                              // 0x58b040
    void MapPageInput_58b040();                                      // map page branch of 0x58b040
    void Func_591c50();                                              // 0x591c50
    bool RedefineControl();                                              // 0x592560: redefining a control (waits for a key)
    void Func_591980(int kind);                                      // 0x591980
    void Func_58ac40(char lr, char* back, char enter);               // 0x58ac40
    __declspec(noinline) void SwitchPage(int page);                 // 0x587310: switch page
    bool ProcessPCMenuOptions(char lr, char enter);                           // 0x590b70
    void Func_5913b0();                                              // 0x5913b0
    void Func_586f50();                                              // 0x586f50
    __declspec(noinline) void SaveSettings();                         // 0x590490: save settings
    void Func_587690(char lr);                                       // 0x587690
    void Func_58a600(int page, const char* title, const char* text); // 0x58a600: message page
    void UnloadTextures();                                              // 0x5882f0
    void Func_588190();                                              // 0x588190: menu opening state
    void Func_590350();                                              // 0x590350
    void LoadFrontendTextures();                                              // 0x586ad0: load the front-end textures
    void LoadBackground(char second);                                   // 0x586cb0: background set (frontend2 / frontend3)
    void Func_5870c0(signed char dir);                               // 0x5870c0
    void Func_58f230(char a, char b, char c, char d, char e);        // 0x58f230
    float ScaleY(float y);                                      // 0x587080 y scaled from 448 lines to the screen height
    unsigned char Func_587ad0();                                     // entries on the page
    bool Func_5874d0();                                     // up pressed
    bool Func_587540();                                     // down pressed
    bool Func_5875b0();                                     // left pressed
    bool Func_587620();                                     // right pressed
    void Func_58c9c0();                                     // 0x58c9c0
    void Func_58a690();                                     // 0x58a690
    void DrawFrontEnd();                                     // 0x5900c0: draw the front end
    void Func_5876e0();                                     // 0x5876e0
    void DrawBackgroundAndPage();                                     // 0x58f510: draw the background and the page
    float ScaleX(float x);                             // 0x587040 x scaled from 640 to the screen width
    void PrintMap();                                     // 0x588dc0: map page
    void DrawControllerBound(unsigned short top, bool measureOnly); // 0x592790
    void DrawControllerSetupScreen();                                                                            // 0x5933b0
    void Func_5916e0();                                                                            // 0x5916e0
    void DrawStandardMenus(bool a);                                                                      // 0x58d120: standard pages
    void PrintStats();                                                                            // 0x5885a0: stats page
    void Func_589ee0();                                                                            // 0x589ee0: briefs page
    void Func_5883c0();                                                                            // 0x5883c0
    void Func_591750(int a);                                                                       // 0x591750: controls list
    int Func_58a400(float x, float y, float minH, float maxH, float w, float value, int barWidth); // 0x58a400: slider
    __declspec(noinline) bool IsMouseInRect(int x1, int x2, int y1, int y2);                         // 0x590320: mouse in rect
    void ShowMessageBox(const char* key, int y);                                                      // 0x587c90: message box
    __declspec(noinline) void Func_590b50();                                                       // 0x590b50
    __declspec(noinline) void Func_590b30(int a);                                                  // 0x590b30
    float* Func_587900(float* p0, float* p1, float* p2, float* p3);                                // 0x587900 (no caller; class from the neighbour 0x587940: floats at +0x64 / +0x68 / +0x6c)
    bool Func_587940();                                                                            // 0x587940
    void Func_5920a0(const char* key);                                                             // 0x5920a0
    unsigned char m_nStatsScrollDirection; // +0x0 (gta-reversed name, int8 there; stats page: zero subtracts the step, nonzero adds it)
    char pad_1[0x3];                       // +0x1
    float m_fStatsScrollSpeed;             // +0x4 (gta-reversed name; stats page: the step is d / speed, d = 100 at 448 lines; scrolls only when > 0)
    unsigned char m_firstBriefShown;                 // +0x8 (briefs page: the index of the first brief shown; up to 0x13, down to 4)
    char pad_9[0x17];                      // +0x9
    unsigned char field_20;                // +0x20 (set to 1 in the same init that sets +0x4 to 150; no read seen yet)
    char m_bHudOn; // +0x21 (gta-reversed, by use)
    char pad_22[0x2];
    int field_24; // +0x24
    char pad_28[4]; // +0x28 (gta-reversed field_28, no use seen)
    int m_nTargetBlipIndex; // +0x2c blip script handle (SetCoordBlip result, RemoveBlip clears it); gta-reversed name
    unsigned char m_nSysMenu; // +0x30 CMenuSystem index, 0x9d = none; gta-reversed name (int8 there, read with a signed cast)
    unsigned char m_DisplayControllerOnFoot; // +0x31 bool in gta-reversed, toggled in menu/MenuMgr.cpp (sic: cleared with a short store, see the uses)
    unsigned char m_bDontDrawFrontEnd; // +0x32 bool in gta-reversed, set to 1 to hide the menu (sic: a short store also clears +0x33)
    unsigned char m_bActivateMenuNextFrame; // +0x33 bool in gta-reversed
    unsigned char m_bMenuAccessWidescreen; // +0x34 bool in gta-reversed
    unsigned char field_35; // +0x35 bool in gta-reversed (gta-reversed: field_35)
    char pad_36[2]; // +0x36
    int m_KeyPressedCode; // +0x38 RsKeyCodes in gta-reversed, -1 = no key (the pressed key of the rebind page)
    int field_3c;   // +0x3c
    float field_40; // +0x40
    unsigned char m_bShowSubtitles;  // +0x44 bool in gta-reversed; the code reads it as a byte (menu/MenuMgr.cpp)
    char m_ShowLocationsBlips;  // +0x45 (gta-reversed, by use)
    char m_ShowContactsBlips;  // +0x46 (gta-reversed, by use)
    char m_ShowMissionBlips;  // +0x47 (gta-reversed, by use)
    char m_ShowOtherBlips;  // +0x48 (gta-reversed, by use)
    char m_ShowGangAreaBlips;  // +0x49 (gta-reversed, by use)
    unsigned char m_bMapLegend;  // +0x4a bool in gta-reversed; the code reads it as a byte (menu/MenuMgr.cpp)
    char m_bWidescreenOn;  // +0x4b (gta-reversed, by use)
    char m_bPrefsFrameLimiter;  // +0x4c (gta-reversed, by use)
    unsigned char m_bRadioAutoSelect; // +0x4d (gta-reversed, by use); the code reads it as unsigned char
    char m_PrefsAudioOutputMode;  // +0x4e (gta-reversed, by use)
    char m_nSfxVolume;  // +0x4f (gta-reversed, by use)
    char m_nRadioVolume;  // +0x50 (gta-reversed, by use)
    unsigned char m_bRadioEq;  // +0x51 (gta-reversed, by use; the menu reads it unsigned)
    char m_nRadioStation;  // +0x52 (gta-reversed, by use)
    char pad_53; // +0x53
    int m_nCurrentScreenItem; // +0x54 (gta-reversed m_nCurrentScreenItem, by use: the option index into gMenuPages_940a32)
    unsigned char ExitToOS; // +0x58 name: Android CMenuManager::ExitToOS (after CurrentOption there; unused on Android; here set by ShowNoCDMessage 0x590410 to quit, WinMain exits on it)
    unsigned char m_bDrawingMap; // +0x59 (set at the start of the map page's draw 0x588dc0, cleared at its end) (gta-reversed, by use)
    unsigned char field_5a; // +0x5a (cleared as a short together with +0x5b)
    unsigned char m_bAllStreamingStuffLoaded; // +0x5b (gta-reversed, by use)
    unsigned char InOptionsMenu; // +0x5c (flag; read by ProcessMenu) the menu is up; name: Android CMenuManager::InOptionsMenu (same test with the map screen in the title draw)
    unsigned char m_bStartGameLoading; // +0x5d (0xc33995; cleared together with +0x5e as one word) (gta-reversed, by use)
    unsigned char field_5e; // +0x5e
    unsigned char field_5f; // +0x5f (cleared as a short together with +0x60)
    unsigned char WantsToLoad; // +0x60 a save is to be loaded; name: Android CMobileMenu::WantsToLoad (same use in CGame::InitialiseWhenRestarting)
    char pad_61[3]; // +0x61
    float m_fMapZoom; // +0x64 (gta-reversed m_fMapZoom, by use: 300 at the map reset, zoom in 0x588dc0)
    float m_vMapOriginX; // +0x68 (gta-reversed m_vMapOrigin.x, by use: centre of the map)
    float m_vMapOriginY; // +0x6c (gta-reversed m_vMapOrigin.y, by use: centre of the map)
    float m_vMousePosX; // +0x70 (gta-reversed m_vMousePos.x: red marker, world coordinates; the map cursor, by use)
    float m_vMousePosY; // +0x74 (gta-reversed m_vMousePos.y)
    unsigned char field_78; // +0x78 (full map page: 0x588dc0 tests it)
    char pad_79[3]; // +0x79
    int OS_Language; // +0x7c name: Android CMenuManager::OS_Language (InitialiseLanguage)
    int m_PrefsKeyboardLanguage; // +0x80 name: Android CMenuManager::m_PrefsKeyboardLanguage (InitialiseLanguage, the AZERTY/QWERTZ tests)
    char m_PrefsLanguage; // +0x84 name: Android CMenuManager::m_PrefsLanguage (InitialiseLanguage)
    char m_previousLanguage; // +0x85 (Func_587940 compares it with m_PrefsLanguage and copies m_PrefsLanguage into it; the case 0x24 store writes 0x9d); name: Android CMenuManager::m_previousLanguage
    char pad_86[0x2]; // +0x86
    int m_SystemLanguage; // +0x88 (Func_586e80 tests it against 1 and 2; the ctor zeroes it); name: Android CMenuManager::m_SystemLanguage (InitialiseChangedLanguageSettings)
    char LoadedLanguage; // +0x8c name: Android CMenuManager::LoadedLanguage (set by the settings load; by position)
    char pad_8d[0x3]; // +0x8d
    int m_controlsSelectedRow;     // +0x90 selected row of the controls screen (0x592790 draws 25 / 28 / 22 rows; 0x590b70, 0x592ff0, 0x5933b0 store it); no name proved
    char pad_94[4];    // +0x94
    char* m_pJpegSource; // +0x98 the JPEG compress plugin's memory source (Plugins/JPegCompressPlugin/JPegFrontEnd.cpp; name by behaviour)
    char pad_9c[0xc];  // +0x9c
    int m_PrefsLastUserTrackID; // +0xa8 name: Android CMenuManager::m_PrefsLastUserTrackID (by position, before m_PrefsPlayMode; saved, zeroed)
    char m_PrefsPlayMode; // +0xac name: Android CMenuManager::m_PrefsPlayMode (FEA_PR1..3)
    unsigned char m_onOffOptions[6]; // +0xad six on/off options (the display page items 0x2f..0x34, toggled by case 0x2f..0x34; saved one byte each)
    unsigned char m_RedefiningControls; // +0xb3 eControlMode in gta-reversed (name by use: 0 foot, 1 vehicle; the controls page)
    unsigned char m_DisplayTheMouse;    // +0xb4 bool in gta-reversed (name by use: set when the mouse moves, cleared by a key)
    char pad_b5[0x3];                   // +0xb5
    int m_nMousePosX;                   // +0xb8 gta-reversed m_nMousePosX (the menu's mouse x, clamped; read by 0x590320)
    int m_nMousePosY;                   // +0xbc gta-reversed m_nMousePosY (the menu's mouse y, clamped)
    unsigned char m_PrefsMipMap; // +0xc0 (0/1: the mipmapping toggle, the 0x2b option of the display page); name: Android CMenuManager::m_PrefsMipMap
    unsigned char m_PrefsAutoMediaScan; // +0xc1 (0/1: a toggle, read and flipped by the controls/display pages); name: Android CMenuManager::m_PrefsAutoMediaScan (the user tracks scan in AEAudioHardware)
    char pad_c2[0x2];
    int m_PrefsAntiAliasing; // +0xc4 name: Android CMenuManager::m_PrefsAntiAliasing (RwD3D9ChangeMultiSamplingLevels)
    int m_PrefsAntiAliasingDisp; // +0xc8 name: Android CMenuManager::m_PrefsAntiAliasingDisp (FED_AAS logic)
    unsigned char m_ControlMethod; // +0xcc (0/1 toggle; the pad and display pages read it unsigned); name: Android CMenuManager::m_ControlMethod (1 = joypad)
    char pad_cd[0x3];
    int m_PrefsResolution; // +0xd0 name: Android CMenuManager::m_PrefsResolution (FED_RES logic)
    int m_PrefsResolutionDisp; // +0xd4 name: Android CMenuManager::m_PrefsResolutionDisp (FED_RES logic)
    int m_PrefsSubSystem; // +0xd8 name: Android CMenuManager::m_PrefsSubSystem (by position; saved, zeroed)
    int m_mouseXUnclamped; // +0xdc int, mouse X before the clamp; copied to +0xb8 (menu/MenuMgr.cpp)
    int m_mouseYUnclamped; // +0xe0 int, mouse Y before the clamp; copied to +0xbc (menu/MenuMgr.cpp)
    unsigned char m_PrefsSavePhotosToGallery; // +0xe4 (an on/off byte: read unsigned by OnOffLabel and the toggle); name: Android CMenuManager::m_PrefsSavePhotosToGallery (CPostEffects photo save)
    unsigned char m_MainMenu; // +0xe5 (flag: 1 in the ctor 0x588010; picks the key-name set and the start page); name: Android CMenuManager::m_MainMenu
    unsigned char m_nPlayerNumber; // +0xe6 gta-reversed name (by use: the index of every CPad::GetPad call here)
    char bFrontEnd_ReloadObrTxtGxt; // +0xe7 name: Android CMenuManager::bFrontEnd_ReloadObrTxtGxt (InitialiseChangedLanguageSettings, ChangeLanguage)
    int field_e8;                  // +0xe8 int, set to 0 by the menu code (menu/MenuMgr.cpp)
    int* m_pKeyPressedCode;                 // +0xec a pointer to an int (set to this+0x38 = m_KeyPressedCode, or 0; read with *field_ec)
    unsigned char field_f0;        // +0xf0 flag byte, set to 1 and to 0 in menu/MenuMgr.cpp, tested as a bool
    char pad_f1[0x3];              // +0xf1
    CSprite2d sprites[25]; // +0xf4 the front-end sprites (CSprite2d via SPR)
    bool m_bTexturesLoaded;       // +0x158 (gta-reversed name; by use in 0x586ad0 / 0x5882f0: the load/unload guard)
    signed char m_nCurrentScreen; // +0x159 (gta-reversed name; eMenuScreen is int8; the page the menu shows)
    signed char m_nPrevScreen;    // +0x15a (gta-reversed name; by use in 0x587310: copied from +0x159 before a page switch)
    unsigned char m_SelectedSlot; // +0x15b (gta-reversed name; by use in 0x588190 (set 0) and 0x58ac40 (the slot picked): the save slot the menu acts on)
    unsigned char m_nMissionPackGameId; // +0x15c (gta-reversed name; by use: the mission pack id copied to the game)
    CMissionPackSlot m_aSlots[25];  // +0x15d (0x197d bytes; loaded and cleared by 0x586ad0, the page 9 entries read them)
    char field_1ada; // +0x1ada
    char pad_1adb[1];
    int field_1adc;           // +0x1adc
    int field_1ae0;           // +0x1ae0
    unsigned char field_1ae4; // +0x1ae4
    unsigned char field_1ae5; // +0x1ae5
    unsigned char field_1ae6; // +0x1ae6
    unsigned char field_1ae7; // +0x1ae7
    int field_1ae8;           // +0x1ae8
    struct {                  // +0x1aec cleared as one dword when the key-repeat delay ends (0x593104), the two bytes set in the up / down handling
        short field_1aec;     // +0x1aec
        unsigned char field_1aee; // +0x1aee set while the up key / wheel is handled
        unsigned char field_1aef; // +0x1aef set while the down key / wheel is handled
    } m_keyRepeat;
    unsigned char field_1af0; // +0x1af0 cleared with field_1aec when the key-repeat delay ends (menu/MenuMgr.cpp)
    char pad_1af1[3];         // +0x1af1
    int field_1af4;           // +0x1af4
    int field_1af8;           // +0x1af8
    int field_1afc;           // +0x1afc
    int field_1b00;           // +0x1b00
    unsigned char field_1b04; // +0x1b04 (written together with +0x1b05 as a short)
    unsigned char field_1b05; // +0x1b05
    unsigned char field_1b06; // +0x1b06 (read and written with +0x1b07 as a short: 0x100 = field_1b06 0, field_1b07 1)
    unsigned char field_1b07; // +0x1b07
    int field_1b08; // +0x1b08
    char pad_1b0c[4];         // +0x1b0c
    unsigned char m_controlsWaitingForKey; // +0x1b10 flag: 1 while the controls screen waits (set by case 0x2d, read by 0x592560)
    unsigned char field_1b11; // +0x1b11 flag: set by 0x592560 after a binding, cleared by 0x592ff0 (no name proved)
    char pad_1b12[2];         // +0x1b12
    int field_1b14; // +0x1b14
    int field_1b18; // +0x1b18
};
extern CMenuMgr gMenu; // 0xc33938
