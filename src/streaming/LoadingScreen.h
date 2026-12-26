#pragma once

// Defined in LoadingScreen.cpp
extern char gRenderingMirror; // 0xce9504
void PauseLoadingScreen(); // 0x59cbe0
void ContinueLoadingScreen(); // 0x59cbf0

// declared for the units that call them (tools/declhome.py --move)
int AppEventHandler(int msg, void* arg);      // 0x54f000: game-side handler, 2 = not handled
void Func_54e2b0();                                                                                                                       // 0x54e2b0
void Func_54e510();                       // 0x54e510
void Func_54e5d0();                       // 0x54e5d0
void Func_54e9a0();                                    // 0x54e9a0
void Func_54f140();                             // 0x54f140
void Idle(void* arg);                              // 0x54ecc0
void InitialiseGame();                                               // 0x54e920
void LoadingScreen(const char* title, const char* text, const char*);    // 0x54e240: error message

// declared for the units that call them (tools/declhome.py --move)
class CSprite2d;
struct CMenuPanel;
extern int gLoadingScreenIndex;          // 0x940a04
extern volatile bool gLoadingInited; // 0xc36428
extern bool gLoadingFading;              // 0xc3642c
extern bool gLoadingScreenFading;               // 0xc3642e
extern unsigned char gLoadingAlpha;      // 0xc36430
extern float gLoadingScreenPauseTime;                     // 0xc3643c
void ActivateItems(unsigned char menu, char a, char b, char c, char d, char e, char f, char g, char h, char i,
                     char j, char k, char l); // 0x59ea50 (rows enabled)
void ActivateOneItem(unsigned char menu, unsigned char row, char on);        // 0x59ebd0
char CheckForAccept(int a);                                             // 0x59d7c0
char CheckForSelected(int a);                                                                       // 0x59d7f0
void DisplayStandardMenu(unsigned char menu, char active); // 0x59de10
void DoPCTitleFadeIn(int a);                                          // 0x59d160
void DoPCTitleFadeOut(int a);                                          // 0x59d2b0
void DrawLoadingBar();                      // 0x59cc50: loading bar
void DrawLoadingScreen();                                                            // 0x59c870
void FreeLoadingSprites_54b(int unused);                // 0x59c820
void Func_59d820(unsigned char menu);              // 0x59d820
void Func_59e7c0(unsigned char menu, char active); // 0x59e7c0
void InitLoadingScreen(int a);                                    // 0x59cba0
void LoadingScreenStep();                      // 0x59d660
void SwitchOffMenu(unsigned char i);                                                                 // 0x59d750
extern float gLoadingProgress;   // 0xc36440: percent
extern float gLoadingLastTime;   // 0xc3644c: seconds

// declared for the units that call them (tools/declhome.py --move)
class CSprite2d;
struct CMenuPanel;
extern CSprite2d gLoadingSprites[7];                   // 0xc36454
void Func_59dbf0(unsigned char menu);
void SetLoadingText_59cb00(const char* title, const char* text); // 0x59cb00
extern char gLoadingTitle_c363d8 [0x50];
extern char gLoadingText_c36388 [0x50];
extern char g_c36378 [16];
extern CMenuPanel* gScriptMenuPanels [2];
extern int gLoadingCount_940a08; // 0x940a08 loading steps so far (0x8c in all)
extern char gActiveScriptMenu;
extern float gFadeStartTime;
extern bool gField_c3642f;
extern bool gField_c36432;
extern float gLoadingBarTime_c36448;
extern int gLoadingFirst_940a0c;
extern float gLoadingScreenClockTimeOnPause;
extern float gLoadingStartTime;
extern char g_c3642d_59c;
