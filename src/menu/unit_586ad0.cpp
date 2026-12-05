#include "Vector.h"
#include "PedIntel.h"
#include "GroupMembers.h"
#include "FxQuality.h"
#include "AudioEngine.h"
#include "Text.h"
#include "AudioEngine.h"
#include "Camera.h"
#include "AEUserTracks.h"
#include "Weapon.h"
#include "Pad.h"
#include <windows.h>
#include "Ped.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "Unk_56061a.h"
#include "PlaceName.h"
#include "StaticObjects.h"
#include "RwGlobals.h"
#include "RwCamera.h"
#include "Unk_636e90.h"
#include "BaseModelInfo.h"
#include "Vector2D.h"
#include <time.h>
#include "PedIntelligence.h"

// Unit 0x586ad0-0x59f8b0 (split from unit_56061a.cpp; start: low objmap boundary, behaviour agrees): frontend menu
// (the object at 0xc33938), then HUD colours and loading screens (0x59c7a0-; maybe another object).
extern const char g_str_8a2a60[]; // 0x8a2a60
extern const char g_str_8b0190[]; // 0x8b0190
extern const char g_str_8b024c[]; // 0x8b024c
extern const float g_flt_8a32dc;  // 0x8a32dc
extern const float g_flt_8b1340;  // 0x8b1340
extern short g_c004d8;            // 0xc004d8
extern short g_c00748;            // 0xc00748
extern char g_c007bb;             // 0xc007bb
extern char g_c007cf;             // 0xc007cf
extern char g_c007bc;             // 0xc007bc
extern char g_c007d0;             // 0xc007d0
extern char g_c007bd;             // 0xc007bd
extern char g_c007d1;             // 0xc007d1
extern char g_c007be;             // 0xc007be
extern char g_c007d2;             // 0xc007d2
extern int gHelpState;            // 0xc3559c
extern char gUserPause; // 0xc0fd3a
extern int g_c35588;    // 0xc35588
extern float g_c3550c;  // 0xc3550c
extern float g_c35514;  // 0xc35514
extern char g_c35de8;   // 0xc35de8
extern char g_c35ee8;   // 0xc35ee8
// The pointer at 0xc0fd20 is called like QueryPerformanceCounter's 64-bit result (edx:eax).
extern __int64 (*g_pfnReadCounter)(); // 0xc0fd20
extern bool g_counterSuspendEnabled;  // 0xc0fd38

// ---- merged from the exe bring-up (build/exe/pending) ----
class CClass_bfd4e0 {
public:
    void Func_541470();                                         // 0x541470
    int BindingKey(int action, int slot);                       // 0x53d790
    char IsPadBindingReserved(int action);                      // 0x53d810
    void RemoveBindingConflicts(int action, int key, int slot); // 0x541180
    void Func_53e3c0(int action, int slot);                     // 0x53e3c0
    void Func_53eaf0(int action, int key, int slot);            // 0x53eaf0
    char* BindingLabel(int action, int rank);                   // 0x541370
    const char* BindingNote(int action);                        // 0x53d820
    void Func_53b370(FILE* f);                                  // 0x53b370
    bool Func_53ebf0(FILE* f);                                  // 0x53ebf0
};
class CClass_b125e0 {
public:
    void Func_4a4fe0(int a); // 0x4a4fe0
};
class CClass_d1dc80 {
public:
    void Func_77b0b0(float a, int b); // 0x77b0b0
};
extern CClass_bfd4e0 gObj_bfd4e0;         // 0xbfd4e0
extern CClass_b125e0 gObj_b125e0;         // 0xb125e0
extern CClass_d1dc80 gObj_d1dc80;         // 0xd1dc80
extern CAudioEngine gObj_93c998;          // 0x93c998
extern CCamera gCamera_bfc448;            // 0xbfc448
extern unsigned char gMenuPages_940a32[]; // 0x940a32: pages of 0xe2 bytes, 12 entries of 0x12 (+0 action)
extern unsigned char g_bffbe0;            // 0xbffbe0
extern CText gObj_949960;                 // 0x949960
extern float g_bfc05c;                    // 0xbfc05c
extern char g_bfc063;                     // 0xbfc063
extern char gField_c33931;                // 0xc33931
extern char g_cb92d2;                     // 0xcb92d2
extern char g_cb92d3;                     // 0xcb92d3
extern float g_940130;                    // 0x940130

// 0xc33938. Layout from 0x590720 only.
class CClass_c33938 {
public:
    CClass_c33938();                                                                              // 0x588010
    ~CClass_c33938();                                                                             // 0x58d0c0
    __declspec(noinline) void ShowMessage_58cfd0(const char* key, char black, char inFrame);      // 0x58cfd0
    void Func_590410();                                                                           // 0x590410
    bool CheckMissionPackValidMenu();                                                             // 0x591590
    void Func_58cbc0(float x, float y, float w, const char* title, const char* text, char align); // 0x58cbc0
    void Func_590720();
    void Func_586e80(int a); // 0x586e80
    void Func_587770(char page);
    void Func_587960(char b);                                        // radar map tiles for the map page
    void Func_58f1f0();                                              // menu process
    void Func_593ec0();                                              // 0x593ec0: user input
    void Func_592ff0(char* a, char* b);                              // 0x592ff0
    void Func_58b040(char* a, char* b);                              // 0x58b040
    void MapPageInput_58b040();                                      // map page branch of 0x58b040
    void Func_591c50();                                              // 0x591c50
    bool Func_592560();                                              // 0x592560: redefining a control (waits for a key)
    void Func_591980(int kind);                                      // 0x591980
    void Func_58ac40(char lr, char* back, char enter);               // 0x58ac40
    __declspec(noinline) void Func_587310(int page);                 // 0x587310: switch page
    bool Func_590b70(char lr, char enter);                           // 0x590b70
    void Func_5913b0();                                              // 0x5913b0
    void Func_586f50();                                              // 0x586f50
    __declspec(noinline) void Func_590490();                         // 0x590490: save settings
    void Func_587690(char lr);                                       // 0x587690
    void Func_58a600(int page, const char* title, const char* text); // 0x58a600: message page
    void Func_5882f0();                                              // 0x5882f0
    void Func_588190();                                              // 0x588190: menu opening state
    void Func_590350();                                              // 0x590350
    void Func_586ad0();                                              // 0x586ad0: load the front-end textures
    void Func_586cb0(char second);                                   // 0x586cb0: background set (frontend2 / frontend3)
    void Func_5870c0(signed char dir);                               // 0x5870c0
    void Func_58f230(char a, char b, char c, char d, char e);        // 0x58f230
    float Func_587080(float y);                                      // y scaled from 448 lines to the screen height
    unsigned char Func_587ad0();                                     // entries on the page
    __declspec(noinline) void DrawWindow_587b40(const CRect* r, const char* title, unsigned char fade, struct CRGBA_72f340 bg, int unused,
                                                bool fill); // 0x587b40
    bool Func_5874d0();                                     // up pressed
    bool Func_587540();                                     // down pressed
    bool Func_5875b0();                                     // left pressed
    bool Func_587620();                                     // right pressed
    void Func_58c9c0();                                     // 0x58c9c0
    void Func_58a690();                                     // 0x58a690
    void Func_5900c0();                                     // 0x5900c0: draw the front end
    void Func_5876e0();                                     // 0x5876e0
    void Func_58f510();                                     // 0x58f510: draw the background and the page
    float Func_587040(float x);                             // x scaled from 640 to the screen width
    void Func_588dc0();                                     // 0x588dc0: map page
    void Func_592790(unsigned short top, bool measureOnly);
    void Func_5933b0();                                                                            // 0x5933b0
    void Func_5916e0();                                                                            // 0x5916e0
    void Func_58d120(bool a);                                                                      // 0x58d120: standard pages
    void Func_5885a0();                                                                            // 0x5885a0: stats page
    void Func_589ee0();                                                                            // 0x589ee0: briefs page
    void Func_5883c0();                                                                            // 0x5883c0
    void Func_591750(int a);                                                                       // 0x591750: controls list
    int Func_58a400(float x, float y, float minH, float maxH, float w, float value, int barWidth); // 0x58a400: slider
    __declspec(noinline) bool Func_590320(int x1, int x2, int y1, int y2);                         // 0x590320: mouse in rect
    void Func_587c90(const char* key, int y);                                                      // 0x587c90: message box
    __declspec(noinline) void Func_590b50();                                                       // 0x590b50
    __declspec(noinline) void Func_590b30(int a);                                                  // 0x590b30
    float* Func_587900(float* p0, float* p1, float* p2, float* p3);                                // 0x587900 (no caller; class from the neighbour 0x587940: floats at +0x64 / +0x68 / +0x6c)
    bool Func_587940();                                                                            // 0x587940
    void Func_5920a0(const char* key);                                                             // 0x5920a0
    char pad_0[0x21];
    char field_21; // +0x21
    char pad_22[0x2];
    int field_24; // +0x24
    char pad_28[0x14];
    int field_3c;   // +0x3c
    float field_40; // +0x40
    char field_44;  // +0x44
    char field_45;  // +0x45
    char field_46;  // +0x46
    char field_47;  // +0x47
    char field_48;  // +0x48
    char field_49;  // +0x49
    char field_4a;  // +0x4a
    char field_4b;  // +0x4b
    char field_4c;  // +0x4c
    char field_4d;  // +0x4d
    char field_4e;  // +0x4e
    char field_4f;  // +0x4f
    char field_50;  // +0x50
    char field_51;  // +0x51
    char field_52;  // +0x52
    char pad_53[0x11];
    float field_64; // +0x64
    float field_68; // +0x68
    float field_6c; // +0x6c
    char pad_70[0x14];
    char field_84; // +0x84
    char pad_85[0x7];
    char field_8c; // +0x8c
    char pad_8d[0x1b];
    int field_a8;     // +0xa8
    char field_ac;    // +0xac
    char field_ad;    // +0xad
    char field_ae;    // +0xae
    char field_af;    // +0xaf
    char field_b0;    // +0xb0
    char field_b1;    // +0xb1
    char field_b2;    // +0xb2
    char pad_b3[0xd]; // +0xb8 and +0xbc are the mouse position (read as ints through this pad, 0x590320)
    char field_c0;    // +0xc0
    char field_c1;    // +0xc1
    char pad_c2[0x2];
    int field_c4;  // +0xc4
    int field_c8;  // +0xc8
    char field_cc; // +0xcc
    char pad_cd[0x3];
    int field_d0; // +0xd0
    int field_d4; // +0xd4
    int field_d8; // +0xd8
    char pad_dc[0x8];
    char field_e4; // +0xe4
    char pad_e5[0x2];
    char field_e7; // +0xe7
    char pad_e8[0xc];
    CStatic_756970 sprites[25]; // +0xf4 the front-end sprites (CSprite_757ee0 via SPR)
    char pad_158[0x1982];
    char field_1ada; // +0x1ada
    char pad_1adb[1];
    int field_1adc;           // +0x1adc
    int field_1ae0;           // +0x1ae0
    unsigned char field_1ae4; // +0x1ae4
    unsigned char field_1ae5; // +0x1ae5
    unsigned char field_1ae6; // +0x1ae6
    unsigned char field_1ae7; // +0x1ae7
    int field_1ae8;           // +0x1ae8
    int field_1aec;           // +0x1aec
    char pad_1af0[4];
    int field_1af4;           // +0x1af4
    int field_1af8;           // +0x1af8
    int field_1afc;           // +0x1afc
    int field_1b00;           // +0x1b00
    unsigned char field_1b04; // +0x1b04 (written together with +0x1b05 as a short)
    unsigned char field_1b05; // +0x1b05
    char pad_1b06[2];
    int field_1b08; // +0x1b08
    char pad_1b0c[8];
    int field_1b14; // +0x1b14
    int field_1b18; // +0x1b18
};
extern CClass_c33938 gMenu; // 0xc33938
#define MB(o) (*(unsigned char*)((char*)this + (o)))
#define MW(o) (*(short*)((char*)this + (o)))
#define MD(o) (*(int*)((char*)this + (o)))
#define MF(o) (*(float*)((char*)this + (o)))
float Func_737a70(const char* s, bool a, bool b); // 0x737a70: string width
#define SPR(off) ((CSprite_757ee0*)((char*)this + (off)))
extern CText gText_949960;      // 0x949960
extern int gSaveSlots_ca3c50[]; // 0xca3c50
extern int gSaveSlotState[];    // 0xca3c54
#define gTime2_c0fd78 gTime2_c0fd78_top
extern unsigned gTime2_c0fd78_top;               // 0xc0fd78
extern unsigned char gMouseCur[0x14];            // 0xc007b8: current mouse (bytes)
extern unsigned char gMouseOld[0x14];            // 0xc007cc: previous mouse
extern CAudioEngine gAudio_93c998_593;           // 0x93c998
extern char gArr_c100d0[];                       // 0xc100d0: 0x190-byte player records, +0 ped, +0xb0 another pointer
extern unsigned char gPlayerIndex;               // 0xc100bc: current player index
extern float gTimeScale;                         // 0xc0fd58
extern float gTimeStep;                          // 0xc0fd50
extern float gTimeStepMin;                       // 0xc0fd48
extern float gF_c0fd44;                          // 0xc0fd44
extern unsigned char gB_c0fd3a;                  // 0xc0fd3a
extern unsigned char gCodePause;                 // 0xc0fd39
extern int gPrevTimeInMs_c0fd60;                 // 0xc0fd60
extern int g_c0fd64;                             // 0xc0fd64
extern int g_c0fd68;                             // 0xc0fd68
extern int gPrevTimeInMs;                        // 0xc0fd6c
extern int g_c0fd5c;                             // 0xc0fd5c
extern int gD_c0fd74;                            // 0xc0fd74
extern int gD_c0fd40;                            // 0xc0fd40
extern int g_c0fd70;                             // 0xc0fd70
extern int gD_c0fd78;                            // 0xc0fd78
extern unsigned gCounterPerMs;                   // 0xc0fd24
extern __int64 (*g_pfnReadCounter)();            // 0xc0fd20
extern __int64 gCounterStart;                    // 0xc0fd30
int FileRead(FILE* f, void* buf, int size);      // 0x5488f0
bool FileSeek(FILE* f, long offset, int origin); // 0x548930
void SetWorkDir(const char* dir);                // 0x548760
void SetUserFilesWorkDir();                      // 0x548800

extern char gArr_c355a8[0x190];    // 0xc355a8
extern char gArr_c35738[0x190];    // 0xc35738
extern char gArr_c358c8[0x190];    // 0xc358c8
extern char gArr_c36168[0x190];    // 0xc36168
extern char gArr_c100d0[];         // 0xc100d0: player records (0x190 bytes)
extern unsigned char gPlayerIndex; // 0xc100bc
extern unsigned char gB_c354ba;    // 0xc354ba
extern unsigned char gB_c354bb;    // 0xc354bb
extern unsigned char gB_c354d2;    // 0xc354d2
extern unsigned char g_c354d3;     // 0xc354d3
extern unsigned char gB_c35528;    // 0xc35528
extern unsigned char gB_c35529;    // 0xc35529
extern unsigned char gHudOn;       // 0xc3552a
extern unsigned char gB_c3552b;    // 0xc3552b
extern unsigned char gB_c35596;    // 0xc35596
extern int gD_c354bc;              // 0xc354bc
extern int gD_c354c0;              // 0xc354c0
extern int gD_c354c4;              // 0xc354c4
extern int gD_c3550c;              // 0xc3550c
extern float g_c35510;             // 0xc35510
extern float g_c35514;             // 0xc35514
extern int gD_c35518;              // 0xc35518
extern int gD_c3551c;              // 0xc3551c
extern int gD_c35520;              // 0xc35520
extern int gD_c35524;              // 0xc35524
extern int gD_c3552c;              // 0xc3552c
extern int gD_c35530;              // 0xc35530
extern int g_c35534;               // 0xc35534
extern int g_c35538;               // 0xc35538
extern int g_c3553c;               // 0xc3553c
extern int g_c35540;               // 0xc35540
extern int gD_c35544;              // 0xc35544
extern int gD_c35548;              // 0xc35548
extern int gD_c3554c;              // 0xc3554c
extern int gD_c35550;              // 0xc35550
extern int g_c35554;               // 0xc35554
extern int g_c35558;               // 0xc35558
extern int g_c3555c;               // 0xc3555c
extern int g_c35560;               // 0xc35560
extern int g_c35564;               // 0xc35564
extern int g_c35568;               // 0xc35568
extern int g_c3556c;               // 0xc3556c
extern int g_c35570;               // 0xc35570
extern int gD_c35574;              // 0xc35574
extern int gVehNameState;          // 0xc35578
extern int gVehNameFade;           // 0xc3557c
extern int gVehNameTime;           // 0xc35580
extern int gD_c35584;              // 0xc35584
extern int gD_c35588;              // 0xc35588
extern int gHelpState;             // 0xc3559c
extern int gHelpFade;              // 0xc355a0
extern int gHelpTime;              // 0xc355a4
extern int g_c35a58;               // 0xc35a58
extern int g_c35a60;               // 0xc35a60
extern int gD_c362f8;              // 0xc362f8
extern int gD_c362fc;              // 0xc362fc
extern float g_9409e8;             // 0x9409e8
extern float gHelpYOff;            // 0x9409ec
extern float g_c354c8;             // 0xc354c8
extern float gF_c354cc;            // 0xc354cc
extern float gHelpLines;           // 0xc3558c
extern float g_c35590;             // 0xc35590
extern short gW_c354b8;            // 0xc354b8
extern short gW_c354d0;            // 0xc354d0
extern short gW_c35594;            // 0xc35594
extern short gW_c35598;            // 0xc35598
extern short gFlashItem;           // 0xc36300
extern short g_c36304;             // 0xc36304

extern int g_c35a60;              // 0xc35a60
extern int gField_c362fc;         // 0xc362fc
extern int g_c35a58;              // 0xc35a58
extern char gArr_c355a8[0x190];   // 0xc355a8
extern char gArr_c35738[0x190];   // 0xc35738
extern char gArr_c358c8[0x190];   // 0xc358c8
extern char gArr_c36168[0x190];   // 0xc36168
extern float g_c35590;            // 0xc35590
extern float gHelpLines;          // 0xc3558c
extern int gHelpTime;             // 0xc355a4
extern int gHelpFade;             // 0xc355a0
extern int gHelpState;            // 0xc3559c
extern char gField_c35596;        // 0xc35596
extern short gField_c35598;       // 0xc35598
extern short gField_c35594;       // 0xc35594
extern char gField_c3552b;        // 0xc3552b
extern int gField_c35588;         // 0xc35588
extern int gField_c35574;         // 0xc35574
extern int gVehNameTime;          // 0xc35580
extern int gVehNameFade;          // 0xc3557c
extern int gVehNameState;         // 0xc35578
extern float gArr_c3550c[7];      // 0xc3550c
extern char gArr_c35de8[7][0x80]; // 0xc35de8

struct CRGBA_72f340 {
    unsigned char r, g, b, a;
    CRGBA_72f340(unsigned char r, unsigned char g, unsigned char b, unsigned char a);
};
struct CHudColours_c3633c {
    unsigned GetIntColour(unsigned char i);                                          // 0x59c6c0
    CRGBA_72f340* Func_59c690(unsigned char a0, char a1, char a2, char a3, char a4); // 0x59c690 sets entry a0 (r, g, b, a), returns it
    // never inlined in the original (its callers call them)
    __declspec(noinline) CRGBA_72f340* Get(CRGBA_72f340* out, unsigned char i);
    __declspec(noinline) CRGBA_72f340* GetRGB(CRGBA_72f340* out, unsigned char i, unsigned char a);
};
// CSprite2d-like: texture pointer; 0x757ee0 draws, 0x7569b0 sets the texture by name.
struct CSprite_757ee0 {
    void Draw(float x, float y, float width, float height, const CRGBA_72f340& colour); // 0x757e60
    void Func_757ee0(const CRect& rc, const CRGBA_72f340& c);                           // 0x757ee0
    void Func_7580c0(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                     const CRGBA_72f340& c); // 0x7580c0 draws a quad
    void Func_7569b0(const char* name);      // 0x7569b0
    void Delete();                           // 0x756980
    void* texture;
};
void Sprite2dInitPerFrame();                           // 0x756aa0
void DrawRect(const CRect& rc, const CRGBA_72f340& c); // 0x757690: draw a filled rect
extern CSprite_757ee0 gLoadingSprites[7];              // 0xc36454
extern RwGlobals* gRwEngineInstance;                   // 0xd23664
extern int gField_ca3db0;                              // 0xca3db0
extern int gScreenH;                                   // 0xca3db4
extern int gLoadingScreenIndex;                        // 0x940a04
extern bool gLoadingFading;                            // 0xc3642c
extern bool gField_c3642e;                             // 0xc3642e
extern bool gField_c3642f;                             // 0xc3642f
extern bool gField_c36432;                             // 0xc36432
extern unsigned char gLoadingAlpha;                    // 0xc36430
void SetWorkDir(const char* dir);                      // 0x548760
int AddTxdSlot(const char* name);                      // 0x7662c0
bool LoadTxd(int slot, const char* path);              // 0x7666f0
void AddTxdRef(int slot);                              // 0x766060
void PushCurrentTxd();                                 // 0x765cd0
void SetCurrentTxd(int slot);                          // 0x766020
void PopCurrentTxd();                                  // 0x765ce0
DWORD Func_637260();                                   // 0x637260: time in ms
extern bool gLoadingInited;                            // 0xc36428
extern float gLoadingLastTime;                         // 0xc3644c: seconds

// RenderWare calls (library code): 0x8229a0 camera begin update, 0x822990 end update,
// engine table +0x20 render state set (shapes from memory, unverified).
int RwCameraBeginUpdate(void* cam);      // 0x8229a0
void* RwCameraEndUpdate(void* cam);      // 0x822990
void Func_7615a0();                      // 0x7615a0: default render states
__declspec(noinline) void Func_59c870(); // 0x59c870: draws the loading screen
void Func_59cc50();                      // 0x59cc50: loading bar
void Func_637290(void* cam);             // 0x637290: show the frame
extern RwCamera* gRwCamera;              // 0xca3da8: main camera
extern RwGlobals* gRwEngineInstance;     // 0xd23664
extern int gLoadingScreenIndex;          // 0x940a04
extern bool gLoadingFading;              // 0xc3642c
extern bool gField_c3642e;               // 0xc3642e
extern unsigned char gLoadingAlpha;      // 0xc36430

static void RenderLoadingFrame() {
    if (!RwCameraBeginUpdate(((char*)gRwCamera)))
        return;
    Func_7615a0();
    (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(0xc, 1);
    Func_59c870();
    if (gLoadingScreenIndex > 0 && (!gLoadingFading || gLoadingScreenIndex != 1))
        Func_59cc50();
    RwCameraEndUpdate(((char*)gRwCamera));
    Func_637290(((char*)gRwCamera));
}
void* Func_560da0(int i, bool b); // (unit_56061a.cpp)
extern float gTimeStep_c0fd4c;    // 0xc0fd4c: frame time / 20 ms
extern char g_ce94eb;             // 0xce94eb
void Func_57a6a0(float ticks);    // (Timer.cpp)
void StreamingEnableTimer();      // (Timer.cpp)
bool Func_5869a0();               // (TheZones.cpp)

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
struct CSprite_586ad0 {
    void Func_7569f0(const char* name, const char* mask); // 0x7569f0
    void* SetAddressing(int mode);                        // 0x756a60
    void Delete();                                        // 0x756980
    void* texture;
};
struct CSpriteName_586ad0 {
    const char* name;
    const char* mask;
};
extern CSpriteName_586ad0 gFrontendSprites1_9408e0[13]; // 0x9408e0: "arrow", ... (FRONTEN1.TXD)
extern CSpriteName_586ad0 gFrontendSpritesPc_940998[2]; // 0x940998: "mouse", ... (FRONTEN_pc.TXD)
extern CSpriteName_586ad0 gFrontendSprites2_940948[8];  // 0x940948: "back2", ... (FRONTEN2.TXD)
__forceinline static void LoadSprites_586ad0(const char* slotName, const char* file, CSpriteName_586ad0* names, int n, CSprite_586ad0* sprites) {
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
// 0x586ad0
void CClass_c33938::Func_586ad0() {
    if ((*(unsigned char*)&this->pad_158[0]))
        return;
    StreamingDisableTimer();
    MakeSpaceFor(0x21000);
    Func_407e80();
    Func_54c2f0(0, true);
    LoadSprites_586ad0("frontend1", "MODELS\\FRONTEN1.TXD", gFrontendSprites1_9408e0, 13, (CSprite_586ad0*)((char*)this + 0xf4));
    Func_407e90();
    MakeSpaceFor(0x3000);
    Func_407e80();
    Func_54c2f0(0, true);
    LoadSprites_586ad0("frontend_pc", "MODELS/FRONTEN_pc.TXD", gFrontendSpritesPc_940998, 2, (CSprite_586ad0*)((char*)this + 0x150));
    Func_407e90();
    MakeSpaceFor(0x4c000);
    Func_407e80();
    LoadSprites_586ad0("frontend2", "MODELS\\FRONTEN2.TXD", gFrontendSprites2_940948, 8, (CSprite_586ad0*)((char*)this + 0x128));
    Func_407e90();
    (*(unsigned char*)&this->pad_158[0]) = 1;
    StreamingEnableTimer();
}

extern int gScreenW_ca3db0_587;                        // 0xca3db0
extern int g_lit[14];                                  // 0xc0c080
extern char g_9e0cb4;                                  // 0x9e0cb4
int RandomTrackIndex(int lo, int hi);                  // 0x4e4240: random int
void Func_5a5520(int p);                               // 0x5a5520
void Func_572640(int a);                               // 0x572640
__declspec(noinline) void Func_594c80(int a, int b);   // 0x594c80
extern CAudioEngine gAudio_93c998_586;                 // 0x93c998
void RemoveTxd(int slot);                              // 0x7664d0
extern char g_c35454;                                  // 0xc35454: background set in use (0 = frontend2)
extern CSpriteName_586ad0 gFrontendSprites3_940988[2]; // 0x940988: "back8_top", "back8_right" (FRONTEN3.TXD)
// swaps the background textures: frontend2 (8 at +0x128) or frontend3 (2 at +0x148)
// 0x586cb0
void CClass_c33938::Func_586cb0(char second) {
    if (g_c35454 == second)
        return;
    g_c35454 = second;
    if (!second && FindTxdSlot("frontend3")) {
        int slot = FindTxdSlot("frontend3");
        for (int i = 0; i < 2; i++)
            ((CSprite_586ad0*)((char*)this + 0x148))[i].Delete();
        RemoveTxd(slot);
        MakeSpaceFor(0x4c000);
        Func_407e80();
        LoadSprites_586ad0("frontend2", "MODELS/FRONTEN2.TXD", gFrontendSprites2_940948, 8, (CSprite_586ad0*)((char*)this + 0x128));
        Func_407e90();
        return;
    }
    int slot = FindTxdSlot("frontend2");
    for (int i = 0; i < 8; i++)
        ((CSprite_586ad0*)((char*)this + 0x128))[i].Delete();
    RemoveTxd(slot);
    MakeSpaceFor(0x6800);
    Func_407e80();
    LoadSprites_586ad0("frontend3", "MODELS/FRONTEN3.TXD", gFrontendSprites3_940988, 2, (CSprite_586ad0*)((char*)this + 0x148));
    Func_407e90();
}

// starts the game from the front end (new game, or the slot in 0xbffbe0), with a fade-in
// 0x586f50
void CClass_c33938::Func_586f50() {
    for (int i = 0; i < 14; i++)
        g_lit[i] = 0;
    if ((*(unsigned char*)&this->pad_53[9]))
        gAudio_93c998_586.GenerateGameFilename();
    (*(unsigned char*)&this->field_52) = (unsigned char)RandomTrackIndex(1, 0xd);
    (*(unsigned char*)&this->pad_28[10]) = 1;
    (*(unsigned char*)&this->pad_53[10]) = 1;
    if ((*(int*)&this->pad_28[4])) {
        Func_5a5520((*(int*)&this->pad_28[4]));
        (*(int*)&this->pad_28[4]) = 0;
    }
    Func_572640(1);
    g_9e0cb4 = 0;
    Func_594c80(0, 1);
    gCamera_bfc448.RestoreWithJumpCut(0, 0, 0);
    gCamera_bfc448.Fade(0.0f, 0);
    gCamera_bfc448.Func_517d00();
    gCamera_bfc448.Fade(2.0f, 1);
}

void Func_54d6c0(); // 0x54d6c0
void Func_54d6e0(); // 0x54d6e0

// 0x586e80
void CClass_c33938::Func_586e80(int resetBindings) {
    if (field_e7) {
        field_e7 = 0;
        StreamingDisableTimer();
        char missionText[8];
        gObj_949960.GetNameOfLoadedMissionText(missionText);
        if (g_bffbe0 > 0)
            gObj_949960.Load(true);
        else
            gObj_949960.Load(false);
        if (missionText[0])
            gObj_949960.LoadMissionText(missionText);
        StreamingEnableTimer();
        if ((*(int*)&this->pad_85[3]) != 1 && (*(int*)&this->pad_85[3]) != 2) {
            switch (field_84) {
                case 1:
                    Func_54d6e0();
                    break;
                case 0:
                case 2:
                case 3:
                case 4:
                    Func_54d6c0();
                    break;
            }
        }
        if ((*(int*)&this->pad_85[3]) == 1)
            Func_54d6e0();
        if ((char)resetBindings)
            gObj_bfd4e0.Func_541470();
    }
}

// 0x587040
float CClass_c33938::Func_587040(float x) {
    if (gScreenW_ca3db0_587 == 640)
        return x;
    return (float)(x / 640.0) * gScreenW_ca3db0_587;
}

// 0x587080
float CClass_c33938::Func_587080(float y) {
    if (gScreenH == 448)
        return y;
    y = (float)(y / 448.0);
    return y * gScreenH;
}

extern float gMouseSensitivityMin_9409a8; // 0x9409a8

// Adjusts the selected slider and saves its new value.
// 0x5870c0
void CClass_c33938::Func_5870c0(signed char dir) {
    switch (gMenuPages_940a32[(signed char)(*(unsigned char*)&this->pad_158[1]) * 0xe2 + (*(int*)&this->pad_53[1]) * 0x12]) {
        case 0x1b: {
            int v = (int)(field_3c + dir * 24.190000534057617);
            v = v < 0 ? 0 : v;
            field_3c = v;
            float f = (float)v;
            f = 384.0f > f ? f : 384.0f;
            field_3c = (int)f;
            gObj_d1dc80.Func_77b0b0((float)(field_3c * 0.001953125), 0);
            break;
        }
        case 0x1c: {
            field_50 += dir * 4;
            int t = (signed char)field_50 < 0 ? 0 : field_50;
            field_50 = t;
            t = field_50 < 64 ? field_50 : 64;
            field_50 = t;
            gObj_93c998.SetMusicMasterVolume(t);
            break;
        }
        case 0x1d: {
            field_4f += dir * 4;
            int t = (signed char)field_4f < 0 ? 0 : field_4f;
            field_4f = t;
            t = field_4f < 64 ? field_4f : 64;
            field_4f = t;
            gObj_93c998.SetEffectsMasterVolume(t);
            break;
        }
        case 0x3d:
            if (dir > 0)
                field_40 += 0.0546874962747097;
            else
                field_40 -= 0.0546874962747097;
            if (field_40 > 1.7999999523162842)
                field_40 = 1.8f;
            if (field_40 < 0.925000011920929)
                field_40 = 0.925f;
            g_940130 = field_40;
            break;
        case 0x3e:
            g_bfc05c = (float)(g_bfc05c + dir * 0.004999999888241291 / 15.0);
            if (g_bfc05c < gMouseSensitivityMin_9409a8)
                g_bfc05c = gMouseSensitivityMin_9409a8;
            if (g_bfc05c > 0.005f)
                g_bfc05c = 0.005f;
            break;
        default:
            return;
    }
    Func_590490();
}

struct CPad_5874d0 {
    bool Func_551380(); // 0x551380
    bool Func_5513b0(); // 0x5513b0
    bool Func_5513e0(); // 0x5513e0
    bool Func_551410(); // 0x551410
    unsigned char data[0x134];
};
CPad_5874d0* GetPad_5874d0(int i);   // 0x550530
extern short gKeyCur_c00530w[0x138]; // 0xc00530: current keyboard state (words)
extern short gKeyOld_c002c0w[0x138]; // 0xc002c0: previous keyboard state
#define KEYJUST(o) (gKeyCur_c00530w[(o) / 2] && !gKeyOld_c002c0w[(o) / 2])
#define PADJUST(p, o) (*(short*)((p)->data + (o)) && !*(short*)((p)->data + 0x30 + (o)))
// PADJUST with the pad evaluated once (the macro would call GetPad again per use)
static __forceinline bool PadJust_5874d0(CPad_5874d0* p, int o) { return PADJUST(p, o); }
// switches page: 0 = the selected entry's target, -2 = back (the page's parent), else that page
// 0x587310
void CClass_c33938::Func_587310(int pageArg) {
    signed char to = (signed char)pageArg;
    (*(unsigned char*)&this->pad_158[2]) = (*(unsigned char*)&this->pad_158[1]);
    this->field_1ae6 = 0;
    Func_590b50();
    if ((*(unsigned char*)&this->pad_158[1]) == 4) {
        this->field_c8 = this->field_c4;
        this->field_d4 = this->field_d0;
    }
    if (to != 0 && to != -2) {
        (*(int*)&this->pad_53[1]) = 0;
        (*(unsigned char*)&this->pad_158[1]) = to;
    }
    if (to == -2) {
        int page = (signed char)(*(unsigned char*)&this->pad_158[1]);
        if ((*(unsigned char*)&this->pad_e5[0])) {
            switch (page) {
                case 1:
                    (*(int*)&this->pad_53[1]) = 0;
                    break;
                case 0x21:
                    (*(int*)&this->pad_53[1]) = 1;
                    break;
                case 0x23:
                    (*(int*)&this->pad_53[1]) = 2;
                    break;
                default:
                    (*(int*)&this->pad_53[1]) = (signed char)gMenuPages_940a32[page * 0xe2 - 1];
                    break;
            }
        } else {
            (*(int*)&this->pad_53[1]) = (signed char)gMenuPages_940a32[page * 0xe2 - 1];
        }
        (*(unsigned char*)&this->pad_158[1]) = gMenuPages_940a32[page * 0xe2 - 2];
    } else if (!to) {
        unsigned char t = gMenuPages_940a32[(*(int*)&this->pad_53[1]) * 0x12 + (signed char)(*(unsigned char*)&this->pad_158[1]) * 0xe2 + 0xa];
        (*(int*)&this->pad_53[1]) = 0;
        (*(unsigned char*)&this->pad_158[1]) = t;
    }
    if ((*(unsigned char*)&this->pad_158[1]) == 0x10)
        (*(int*)&this->pad_53[1]) = 9;
    if ((*(unsigned char*)&this->pad_158[2]) == 3) {
        gAudio_93c998_593.StopRadio(0, 0);
        gAudio_93c998_593.ReportFrontendAudioEvent(0x23, 0.0f, 1.0f);
    }
    if ((*(unsigned char*)&this->pad_158[1]) == 3)
        gAudio_93c998_593.StartRadio_5140c0((*(unsigned char*)&this->field_52), 0);
    if ((*(unsigned char*)&this->pad_e5[0])) {
        switch ((signed char)(*(unsigned char*)&this->pad_158[1])) {
            case 6:
                g_bffbe0 = 0;
                Func_586f50();
                (*(unsigned char*)&this->pad_28[10]) = 1;
                break;
            case 8:
                g_bffbe0 = (*(unsigned char*)&this->pad_158[4]);
                Func_586f50();
                (*(unsigned char*)&this->pad_28[10]) = 1;
                break;
            case 0xb:
                (*(unsigned char*)&this->pad_158[1]) = 0xd;
                break;
        }
    }
}

// menu navigation: key (just pressed), stick edge, or d-pad (just pressed) on the menu's pad (+0xe6)
// 0x5874d0
bool CClass_c33938::Func_5874d0() {
    GetPad_5874d0((*(unsigned char*)&this->pad_e5[1]));
    return (bool)(KEYJUST(0x226) || GetPad_5874d0((*(unsigned char*)&this->pad_e5[1]))->Func_551380() || PadJust_5874d0(GetPad_5874d0((*(unsigned char*)&this->pad_e5[1])), 0x10));
}

// 0x587540
bool CClass_c33938::Func_587540() {
    GetPad_5874d0((*(unsigned char*)&this->pad_e5[1]));
    return (bool)(KEYJUST(0x228) || GetPad_5874d0((*(unsigned char*)&this->pad_e5[1]))->Func_5513b0() || PadJust_5874d0(GetPad_5874d0((*(unsigned char*)&this->pad_e5[1])), 0x12));
}

// 0x5875b0
bool CClass_c33938::Func_5875b0() {
    GetPad_5874d0((*(unsigned char*)&this->pad_e5[1]));
    bool r = KEYJUST(0x22a) || GetPad_5874d0((*(unsigned char*)&this->pad_e5[1]))->Func_5513e0();
    if (!r) {
        CPad_5874d0* pad = GetPad_5874d0((*(unsigned char*)&this->pad_e5[1]));
        if (*(short*)(pad->data + 0x14) == 0 || *(short*)(pad->data + 0x44) != 0)
            return false;
    }
    return true;
}

// 0x587620
bool CClass_c33938::Func_587620() {
    GetPad_5874d0((*(unsigned char*)&this->pad_e5[1]));
    bool r = KEYJUST(0x22c) || GetPad_5874d0((*(unsigned char*)&this->pad_e5[1]))->Func_551410();
    if (!r) {
        CPad_5874d0* pad = GetPad_5874d0((*(unsigned char*)&this->pad_e5[1]));
        if (*(short*)(pad->data + 0x16) == 0 || *(short*)(pad->data + 0x46) != 0)
            return false;
    }
    return true;
}

// front-end render states
extern CAudioEngine gAudio_93c998_5132; // 0x93c998

// 0x587690
void CClass_c33938::Func_587690(char lr) {
    if (field_52 && !gAudio_93c998_5132.IsCutsceneTrackActive()) {
        field_52 += lr;
        if (field_52 <= 0)
            field_52 = 13;
        if (field_52 >= 14)
            field_52 = 1;
        gObj_93c998.RetuneRadio((unsigned char)field_52);
        Func_590490();
    }
}

// 0x5876e0
void CClass_c33938::Func_5876e0() {
    (*(int (**)(int, unsigned))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(6, 0);
    (*(int (**)(int, unsigned))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(8, 0);
    (*(int (**)(int, unsigned))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(0xe, 0);
    (*(int (**)(int, unsigned))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(10, 5);
    (*(int (**)(int, unsigned))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(0xb, 6);
    (*(int (**)(int, unsigned))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(0xc, 1);
    (*(int (**)(int, unsigned))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(9, 2);
    (*(int (**)(int, unsigned))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(2, 3);
    (*(int (**)(int, unsigned))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(1, 0);
}

// Defaults for one group of settings (menu page ids 3, 4/0x1b, 0x24, from the callers).
// 0x587770
void CClass_c33938::Func_587770(char page) {
    switch (page) {
        case 3:
            field_4e = 1;
            field_4f = 0x40;
            field_50 = 0x40;
            field_51 = 1;
            field_4d = 1;
            field_c1 = 0;
            field_a8 = 0;
            field_ac = 0;
            gObj_93c998.SetMusicMasterVolume(gMenu.field_50);
            gObj_93c998.SetEffectsMasterVolume(gMenu.field_4f);
            gObj_93c998.SetBassEnhanceOnOff(gMenu.field_51);
            gObj_93c998.SetRadioAutoRetuneOnOff(gMenu.field_4d);
            break;
        case 4:
        case 0x1b:
            gObj_b125e0.Func_4a4fe0(2);
            field_3c = 0x100;
            gObj_d1dc80.Func_77b0b0(0.5f, 1);
            field_40 = 1.2f;
            g_940130 = 1.2f;
            field_4c = 1;
            field_21 = 1;
            field_e4 = 1;
            field_c0 = 1;
            field_c4 = 1;
            field_c8 = 1;
            field_4a = 0;
            field_4b = 0;
            field_24 = 0;
            field_d4 = field_d0;
            field_45 = 1;
            field_46 = 1;
            field_47 = 1;
            field_48 = 1;
            field_49 = 1;
            field_44 = 0;
            break;
        case 0x24:
            field_cc = 0;
            g_bfc05c = 0.0025f;
            g_bfc063 = 1;
            gField_c33931 = 0;
            g_cb92d2 = 1;
            g_cb92d3 = 1;
            field_ad = 0;
            field_ae = 0;
            field_af = 0;
            field_b0 = 0;
            field_b1 = 0;
            field_b2 = 0;
            break;
    }
}

// 0x587900
float* CClass_c33938::Func_587900(float* p0, float* p1, float* p2, float* p3) {
    *p0 = field_6c - field_64;
    *p1 = field_6c + field_64;
    *p2 = field_68 - field_64;
    *p3 = field_68 + field_64;
    return p2;
}

// 0x587940
bool CClass_c33938::Func_587940() {
    if (pad_85[0] != field_84) {
        pad_85[0] = field_84;
        return true;
    }
    return false;
}

void Func_5a1e20(int x, int y);     // 0x5a1e20: request radar tile
void Func_5a1e70(int x, int y);     // 0x5a1e70: remove radar tile
void LoadRequestedModels();         // 0x40f5b0
void LoadAllRequestedModels(int a); // 0x40fc00
// map page (5): requests the 12x12 radar tiles that are on screen, removes the others
// 0x587960
void CClass_c33938::Func_587960(char b) {
    if (!(*(unsigned char*)&this->pad_53[9]) || (*(unsigned char*)&this->pad_158[1]) != 5 || !(*(unsigned char*)&this->pad_53[37]) || (*(unsigned char*)&this->pad_53[7]))
        return;
    float size = (float)((*(float*)&this->pad_53[17]) / 6.0);
    float ox = (*(float*)&this->pad_53[21]) - (*(float*)&this->pad_53[17]);
    float oy = (*(float*)&this->pad_53[25]) - (*(float*)&this->pad_53[17]);
    double s3 = size * 3.0;
    double lim = 60.0 - s3;
    for (int x = 0; x < 12; x++) {
        double px = x * size + ox;
        for (int y = 0; y < 12; y++) {
            if (lim < px && 40.0 - s3 < y * size + oy && s3 + 580.0 > (x + 1) * size + ox &&
                s3 + 368.0 > (y + 1) * size + oy)
                Func_5a1e20(x, y);
            else
                Func_5a1e70(x, y);
        }
    }
    if (!b)
        LoadRequestedModels();
    else {
        LoadAllRequestedModels(0);
        (*(unsigned char*)&this->pad_53[8]) = 0;
    }
}

void Func_764920(int a);       // 0x764920
void Func_7646e0(int a);       // 0x7646e0
extern int g_9409bc;           // 0x9409bc: page counted last time
extern unsigned char g_c35455; // 0xc35455: its entry count
// selectable entries on the current page (2 for the map and the stats pages); cached
// 0x587ad0
unsigned char CClass_c33938::Func_587ad0() {
    signed char c = (*(unsigned char*)&this->pad_158[1]);
    if (c == 5 || c == 2)
        return 2;
    int page = c;
    if (g_9409bc != page) {
        unsigned char n = 0;
        g_c35455 = 0;
        for (unsigned char i = 0; i < 12; i++) {
            unsigned char a = gMenuPages_940a32[page * 0xe2 + i * 0x12];
            if (!a)
                break;
            if (a != 1 && a != 0x14)
                n++;
        }
        g_9409bc = page;
        g_c35455 = n;
        return n;
    }
    return g_c35455;
}

// font settings (platform/unit_70a21d.cpp)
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
void FontSetColor(CRGBA_72f340 c);                  // 0x736ca0: colour
void Font_736db0(CRGBA_72f340 c);                   // 0x736db0: drop colour
void PrintString(float x, float y, const char* s);  // 0x738180

// a window: the rect filled in `bg` when `fill`, the title (a text key) at its top left in grey
// 0xe1 - `fade` (ret 0x18; `unused` is never read)
// 0x587b40
void CClass_c33938::DrawWindow_587b40(const CRect* r, const char* title, unsigned char fade, CRGBA_72f340 bg,
                                      int unused, bool fill) {
    if (fill)
        DrawRect(*r, bg);
    if (title && *title) {
        Font_736d70(r->right);
        FontSetColor(CRGBA_72f340(0xe1 - fade, 0xe1 - fade, 0xe1 - fade, 0xff));
        Font_736db0(CRGBA_72f340(0, 0, 0, 0xff));
        Font_736e60(2);
        Font_736ef0(1);
        Font_736d30(0);
        Func_736c20(gField_ca3db0 / 640.0, gScreenH / 448.0 * 1.4f);
        float y = r->top < r->bottom ? r->top : r->bottom;
        PrintString(gField_ca3db0 / 640.0 * 10.0 + r->left, y - gScreenH / 448.0 * 16.0,
                    gText_949960.Get(title));
    }
}

void Func_736e40(unsigned char a);                                                            // 0x736e40
short GetNumberLines_738050(float x, float y, const char* s);                                 // 0x738050
void GxtStrcpy_735c40(const char* src, char* dst);                                            // 0x735c40
void InsertNumbers(const char* s, int n0, int n1, int n2, int n3, int n4, int n5, char* out); // 0x6cb9c0
extern CHudColours_c3633c gHudColours_c3633c;                                                 // 0xc3633c
extern char g_ca7c48[];                                                                       // 0xca7c48
extern char gCdMessageOverride_949982;                                                        // 0x949982
extern char gCdMessage_94998c[];                                                              // 0x94998c

// 0x587c90
void CClass_c33938::Func_587c90(const char* key, int value) {
    const float width = (float)gField_ca3db0;
    const float height = (float)gScreenH;
    const float sx = width / 640.0f;
    const float sy = height / 448.0f;
    Font_736e90(0, 0);
    Font_736e80(1);
    Font_736d30(1);
    Font_736d80(sx * 430.0f);
    Font_736ef0(0);
    CRGBA_72f340 colour(0, 0, 0, 0);
    FontSetColor(*gHudColours_c3633c.Get(&colour, 4));
    Func_736e40(0);
    FontSetScale(sx * 0.56f, sy);
    const CRect panel = {sx * 95.0f, height - sy * 165.0f, width - sx * 95.0f, sy * 125.0f};
    DrawRect(panel, CRGBA_72f340(0, 0, 0, 255));

    const float x = width * 0.5f;
    const char* text = gText_949960.Get(key);
    const short lines = GetNumberLines_738050(x, sy * 135.0f, text);
    const int y = (int)(lines > 1 ? sy * 200.0f - lines * (sy * 9.0f) : sy * 190.0f);
    if (value != -99) {
        InsertNumbers(text, value, 0, 0, 0, 0, 0, g_ca7c48);
        text = g_ca7c48;
    }
    // The original combines these comparisons with OR, so all keys pass.
    if (!gCdMessageOverride_949982 &&
        (_stricmp("NOCD", key) || _stricmp("OPENCD", key) ||
         _stricmp("WRONGCD", key) || _stricmp("CDERROR", key)))
        GxtStrcpy_735c40(gCdMessage_94998c, const_cast<char*>(text));
    PrintString(x, (float)y, text);
}

struct CPad_593ec0;
CPad_593ec0* GetPad_593ec0(int i);        // 0x550530
extern short gKeyCur_c00530w[0x138];      // 0xc00530
extern short gKeyOld_c002c0w[0x138];      // 0xc002c0
extern int gBriefs_ca70e0[][8];           // 0xca70e0: 0x20-byte brief records, +0 nonzero = used
extern CAudioEngine gAudio_93c998_58a;    // 0x93c998
extern char g_c007a2;                     // 0xc007a2
extern CAudioEngine gAudio_93c998_58a690; // 0x93c998
struct CPad_58a690 {
    void Clear(bool a, bool b); // 0x5524d0
    unsigned char data[0x134];
};
CPad_58a690* GetPad_58a690(int i);                                            // 0x550530
void Func_54fcc0();                                                           // 0x54fcc0: clear keyboard states
void Func_5526e0();                                                           // 0x5526e0: clear mouse states
bool Func_779d00();                                                           // 0x779d00: exclusive video mode
void Func_77ade0();                                                           // 0x77ade0: release the mouse device
long CreateMouseDevice(bool exclusive);                                       // 0x77ab60
void Func_59d750(unsigned char i);                                            // 0x59d750
void Func_57a910();                                                           // 0x57a910
void StreamingEnableTimer();                                                  // 0x57a920: timer update
char* FindPlayerPed(int player);                                              // 0x560ee0: player ped
bool Func_54da10(char r, char g, char b, char r2, char g2, char b2, short a); // 0x54da10: begin a cleared frame
void Func_54dbc0();                                                           // 0x54dbc0: end the frame
extern unsigned g_c35470;                                                     // 0xc35470
extern short g_c3546c;                                                        // 0xc3546c
extern char g_c35468;                                                         // 0xc35468
extern char g_abaa48;                                                         // 0xabaa48
extern char g_bfc485;                                                         // 0xbfc485
extern char g_9e0cb4;                                                         // 0x9e0cb4
extern int g_c0fd74_58a;                                                      // 0xc0fd74
#define PADD(p, o) (*(int*)((p)->data + (o)))
void RwRasterDestroy_82d2e0(void* r);  // 0x82d2e0 (RenderWare)
void Func_779cc0(void* p);             // 0x779cc0
void Func_5a2e50();                    // 0x5a2e50
void Func_552b40();                    // 0x552b40
extern CAudioEngine gAudio_93c998_588; // 0x93c998
void SetWorkDir_588(const char* dir);  // 0x548760
extern CUnk_636e90 gSaveScan_ca3da0;   // 0xca3da0
void Func_57a900();                    // 0x57a900: pause the timer
// state on opening the menu: selection reset, map view kept on screen, start page 0x2a
// 0x588190
void CClass_c33938::Func_588190() {
    (*(unsigned char*)&this->pad_e5[1]) = 0;
    this->field_1b18 = 0;
    (*(int*)&this->pad_53[1]) = 0;
    (*(unsigned char*)&this->pad_158[3]) = 0;
    if ((*(unsigned char*)&this->field_1ada)) {
        RwRasterDestroy_82d2e0((void*)this->field_c4);
        Func_779cc0((void*)this->field_d0);
        (*(unsigned char*)&this->field_1ada) = 0;
    }
    Func_590350();
    (*(float*)&this->pad_53[17]) = 1100.0f;
    (*(unsigned char*)&this->pad_b3[1]) = 0;
    (*(unsigned char*)&this->pad_0[8]) = 3;
    float r = (float)1100.0;
    float top = (*(float*)&this->pad_53[25]) - r, bottom = (*(float*)&this->pad_53[25]) + r;
    float left = (*(float*)&this->pad_53[21]) - r, right = r + (*(float*)&this->pad_53[21]);
    if (left > 0.0f)
        (*(float*)&this->pad_53[21]) = (*(float*)&this->pad_53[21]) - left;
    if (right < 640.0f)
        (*(float*)&this->pad_53[21]) = (640.0 - right) + (*(float*)&this->pad_53[21]);
    if (top > 0.0f)
        (*(float*)&this->pad_53[25]) = (*(float*)&this->pad_53[25]) - top;
    if (bottom < 448.0)
        (*(float*)&this->pad_53[25]) = (448.0 - bottom) + (*(float*)&this->pad_53[25]);
    Func_5a2e50();
    Func_552b40();
    if (!(*(unsigned char*)&this->pad_e8[8])) {
        (*(unsigned char*)&this->pad_158[1]) = 0x2a;
        (*(unsigned char*)&this->pad_53[37]) = 1;
        this->field_1af4 = 0;
        this->field_1af8 = 0;
        (*(unsigned char*)&this->pad_b3[1]) = 0;
    }
    (*(unsigned char*)&this->field_52) = gAudio_93c998_588.GetCurrentRadioStationID();
    (*(unsigned char*)&this->pad_28[8]) = 0x9d;
    SetWorkDir_588("");
    gSaveScan_ca3da0.Func_636f30(); // 0x636f30 is a method of the object at 0xca3da0
    Func_57a900();
}

// unloads the front-end textures (reverse of 0x586ad0)
// 0x5882f0
void CClass_c33938::Func_5882f0() {
    if (!(*(unsigned char*)&this->pad_158[0]))
        return;
    Func_586cb0(0);
    int slot = FindTxdSlot("frontend1");
    for (int i = 0; i < 13; i++)
        ((CSprite_586ad0*)((char*)this + 0xf4))[i].Delete();
    RemoveTxd(slot);
    slot = FindTxdSlot("frontend_pc");
    for (int i = 0; i < 2; i++)
        ((CSprite_586ad0*)((char*)this + 0x150))[i].Delete();
    RemoveTxd(slot);
    slot = FindTxdSlot("frontend2");
    for (int i = 0; i < 8; i++)
        ((CSprite_586ad0*)((char*)this + 0x128))[i].Delete();
    RemoveTxd(slot);
    (*(unsigned char*)&this->pad_158[0]) = 0;
}

void Func_5a2c80();                                  // 0x5a2c80
const CVector* FindMapPlayerPosition(int player);    // 0x560fe0
void Func_5a06c0(float* radar, float* world);        // 0x5a06c0
float Func_5a0420(float* radar);                     // 0x5a0420
void Func_5a0620(float* screen, float* radar);       // 0x5a0620
void DrawRadarMapTile(int x, int y, CRect rect);     // 0x5a3950
void DrawRadarTerritories_5a3a80(int map);           // 0x5a3a80
void Func_5a59f0();                                  // 0x5a59f0
bool Func_585a70(float x, float y);                  // 0x585a70
void DrawRadarLegendEntry(int x, int y, int sprite); // 0x59f980
void Func_59f6f0(int sprite);                        // 0x59f6f0
void Func_736e40(unsigned char enable);              // 0x736e40
extern CPlaceName gPauseMapZone;                    // 0xc0fed8
extern unsigned short gMapKey_c005fc;                // 0xc005fc
extern unsigned short gMapKey_c0063c;                // 0xc0063c
extern unsigned gMapRevealCount;                     // 0xc2eff4
extern char gMapRevealed[10][10];                    // 0xc30938
extern char gMapTilesVisible;                        // 0xc3545c
extern unsigned gMapTilesStart;                      // 0xc35460
extern char g_abbe21;                                // 0xabbe21
extern char g_abbe24;                                // 0xabbe24
extern short gRadarLegendSprites_5a3[175];           // 0xc36498
extern unsigned short gRadarLegendCount_5a3;         // 0xc36838

// 0x588dc0
void CClass_c33938::Func_588dc0() {
    GetPad_593ec0((*(unsigned char*)&this->pad_e5[1]));
    if (gMapKey_c005fc || (GetPad_593ec0((*(unsigned char*)&this->pad_e5[1])), gMapKey_c0063c)) {
        (*(unsigned char*)&this->pad_53[37]) = 0;
        (*(unsigned char*)&this->pad_b3[1]) = 0;
    }
    (*(unsigned char*)&this->pad_53[6]) = 1;
    Func_5a2c80();
    const bool fullMap = (*(unsigned char*)&this->pad_53[37]) != 0;
    if (!fullMap) {
        if ((signed char)(*(unsigned char*)&this->pad_28[8]) >= 0) {
            Func_59d750((*(unsigned char*)&this->pad_28[8]));
            (*(unsigned char*)&this->pad_28[8]) = 0x9d;
        }
        (*(float*)&this->pad_53[21]) = 320.0f;
        (*(float*)&this->pad_53[25]) = 206.0f;
        (*(float*)&this->pad_53[17]) = 140.0f;
        const CVector* position = FindMapPlayerPosition(0);
        float world[2] = {position->x, position->y};
        float radar[2], screen[2];
        Func_5a06c0(radar, world);
        Func_5a0420(radar);
        Func_5a0620(screen, radar);
        if (screen[0] > 460.0f)
            (*(float*)&this->pad_53[17]) -= screen[0] - 460.0f;
        else if (screen[1] > 346.0f)
            (*(float*)&this->pad_53[17]) -= screen[1] - 346.0f;
        else if (screen[0] < 180.0f)
            (*(float*)&this->pad_53[17]) -= 180.0f - screen[0];
        else if (screen[1] < 66.0f)
            (*(float*)&this->pad_53[17]) -= 66.0f - screen[1];
        if ((*(float*)&this->pad_53[17]) < 70.0f)
            (*(float*)&this->pad_53[17]) = 70.0f;
    }

    const int left = (int)Func_587040(60.0f), right = (int)Func_587040(580.0f);
    const int top = (int)Func_587080(40.0f), bottom = (int)Func_587080(368.0f);
    const float zoom = (*(float*)&this->pad_53[17]);
    const float originX = Func_587040((*(float*)&this->pad_53[21]) - zoom);
    const float originY = Func_587080((*(float*)&this->pad_53[25]) - zoom);
    const CRGBA_72f340 black(0, 0, 0, 255), grey(100, 100, 100, 255), water(111, 137, 170, 255);
    const float width = (float)gScreenW_ca3db0_587, height = (float)gScreenH;
    const CRect fullScreen = {0.0f, height, width, 0.0f};
    if (!fullMap || ((*(unsigned char*)&this->pad_53[7]) && !(*(unsigned char*)&this->pad_53[8]))) {
        gMapTilesStart = gTime2_c0fd78;
        gMapTilesVisible = 0;
    } else if (gTime2_c0fd78 - gMapTilesStart > 400) {
        gMapTilesVisible = 1;
    }

    if (!fullMap) {
        const float radii[] = {145.0f, 141.0f, 140.0f, zoom};
        const CRGBA_72f340 colors[] = {grey, black, water, CRGBA_72f340(255, 255, 255, 255)};
        for (int i = 0; i < 4; ++i) {
            const float radius = radii[i];
            const CRect rect = {Func_587040((*(float*)&this->pad_53[21]) - radius), Func_587080((*(float*)&this->pad_53[25]) + radius),
                                Func_587040((*(float*)&this->pad_53[21]) + radius), Func_587080((*(float*)&this->pad_53[25]) - radius)};
            if (i == 3)
                SPR(0x144)->Func_757ee0(rect, colors[i]);
            else
                DrawRect(rect, colors[i]);
        }
    } else {
        if ((*(unsigned char*)&this->pad_53[8]))
            (*(unsigned char*)&this->pad_53[7]) = 0;
        if (!gMapTilesVisible) {
            DrawRect(fullScreen, black);
            Func_587c90("FEM_PWT", -99);
            (*(unsigned char*)&this->pad_53[8]) = 1;
        } else {
            DrawRect(fullScreen, water);
            const float tileW = Func_587040((float)(zoom / 6.0));
            const float tileH = Func_587080((float)(zoom / 6.0));
            for (int x = 0; x < 12; ++x) {
                for (int y = 0; y < 12; ++y) {
                    const CRect tile = {originX + tileW * x, originY + tileH * (y + 1),
                                        originX + tileW * (x + 1), originY + tileH * y};
                    if (tile.left > left - tileW && tile.top > top - tileH &&
                        tile.right < right + tileW && tile.bottom < bottom + tileH)
                        DrawRadarMapTile(x, y, tile);
                }
            }
        }
    }

    if (!fullMap || gMapTilesVisible) {
        DrawRadarTerritories_5a3a80(1);
        if (gMapRevealCount < 80) {
            const float cellW = Func_587040((float)(zoom / 5.0));
            const float cellH = Func_587080((float)(zoom / 5.0));
            const CRGBA_72f340 hidden(111, 137, 170, 200);
            for (int x = 0; x < 10; ++x) {
                for (int y = 0; y < 10; ++y) {
                    if (!gMapRevealed[x][y]) {
                        const CRect cell = {originX + cellW * x, originY + cellH * (y + 1),
                                            originX + cellW * (x + 1), originY + cellH * y};
                        DrawRect(cell, hidden);
                    }
                }
            }
        }
        if (!g_abbe21 && !g_abbe24)
            Func_5a59f0();
    }

    if (fullMap) {
        const char* zone = gPauseMapZone.GetForMap((*(float*)&this->pad_53[29]), (*(float*)&this->pad_53[33]));
        const unsigned char frameX = (unsigned char)(int)floorf(Func_587040(4.0f) + 0.5f);
        const unsigned char frameY = (unsigned char)(int)floorf(Func_587080(4.0f) + 0.5f);
        const CRect border[] = {{0.0f, (float)top, width, 0.0f}, {0.0f, height, width, (float)bottom}, {0.0f, height, (float)left, 0.0f}, {(float)right, height, width, 0.0f}};
        for (int i = 0; i < 4; ++i)
            DrawRect(border[i], grey);
        const CRect mask[] = {{0.0f, (float)(top - frameY), width, 0.0f},
                              {0.0f, height, width, (float)(bottom + frameY)},
                              {0.0f, height, (float)(left - frameX), 0.0f},
                              {(float)(right + frameX), height, width, 0.0f}};
        for (int i = 0; i < 4; ++i)
            DrawRect(mask[i], black);

        if (gMapTilesVisible) {
            if (gMapRevealCount >= 80 || (Func_585a70((*(float*)&this->pad_53[29]), (*(float*)&this->pad_53[33])) &&
                                          (GetPad_593ec0((*(unsigned char*)&this->pad_e5[1])), !gMouseCur[0]))) {
                Font_736d30(3);
                Font_736d70(640.0f);
                Font_736db0(black);
                FontSetScale(Func_587040(0.8f), Func_587080(0.8f));
                FontSetColor(CRGBA_72f340(225, 225, 225, 255));
                Font_736e60(2);
                Font_736ef0(2);
                PrintString(right - Func_587040(30.0f), bottom - Func_587080(30.0f), zone);
            }
            if ((*(unsigned char*)&this->field_4a)) {
                const int midpoint = ((int)gRadarLegendCount_5a3 - 1) / 2;
                const float entryHeight = Func_587080(19.0f);
                int legendBottom = (int)Func_587080(100.0f);
                for (int i = 0; i < midpoint + 3; ++i)
                    legendBottom = (int)(legendBottom + entryHeight);
                const CRect legend = {Func_587040(95.0f), (float)legendBottom,
                                      Func_587040(555.0f), Func_587080(100.0f)};
                DrawWindow_587b40(&legend, "FE_MLG", 0, CRGBA_72f340(0, 0, 0, 190), 3, true);
                Font_736d70(width - 40.0f);
                Font_736d90(84.0f);
                Func_736e40(1);
                Font_736db0(black);
                Font_736ef0(1);
                Font_736d30(2);
                FontSetScale(Func_587040(0.3f), Func_587080(0.55f));
                FontSetColor(CRGBA_72f340(172, 203, 241, 255));
                int x = (int)Func_587040(160.0f);
                int y = (int)Func_587080(127.0f);
                for (int i = 0; i < gRadarLegendCount_5a3; ++i) {
                    DrawRadarLegendEntry(x, y, gRadarLegendSprites_5a3[i]);
                    if (i == midpoint) {
                        x = (int)Func_587040(350.0f);
                        y = (int)Func_587080(127.0f);
                    } else {
                        y = (int)(y + entryHeight);
                    }
                }
            }
            if ((signed char)(*(unsigned char*)&this->pad_28[8]) >= 0)
                Func_59f6f0((*(unsigned char*)&this->pad_28[8]));
        }
    }
    (*(unsigned char*)&this->pad_53[6]) = 0;
    Font_736d70(width - 10.0f);
    Font_736d90(10.0f);
    if (fullMap)
        Func_5920a0((signed char)(*(unsigned char*)&this->pad_28[8]) >= 0 ? "FEH_MPB" : "FEH_MPH");
    (*(unsigned char*)&this->pad_53[37]) = 1;
}

// 0x5883c0
void CClass_c33938::Func_5883c0() {
    int slotX = 44;
    char* slot = (char*)this + 0xf8;
    int station = 1;
    int count = 12;
    do {
        if (field_52 != station) {
            float x = Func_587040((float)slotX);
            ((CSprite_757ee0*)slot)->Draw(x, Func_587080(300.0f), Func_587040(35.0f), Func_587080(35.0f), CRGBA_72f340(255, 255, 255, 30));
        }
        slotX += 47;
        slot += 4;
        station++;
    } while (--count);
    if (field_52 > 0 && field_52 < 13) {
        float y = gScreenH == 448 ? 290.0f : (float)(gScreenH * 0.6473214030265808);
        float width = gScreenW_ca3db0_587 == 640 ? 60.0f : (float)(gScreenW_ca3db0_587 * 0.09375);
        float height = gScreenH == 448 ? 60.0f : (float)(gScreenH * 0.1339285671710968);
        float x = Func_587040((float)(field_52 * 47 - 15));
        SPR(0xf4 + field_52 * 4)->Draw(x, y, width, height, CRGBA_72f340(255, 255, 255, 255));
    }
}

// Draws 16 bars and returns the x-coordinate of the last filled bar for mouse hit-testing.
// 0x58a400
int CClass_c33938::Func_58a400(float x, float y, float minH, float maxH, float w, float value, int barWidth) {
    int lastFilledX = 0;
    for (int i = 0; i < 16; ++i) {
        float left = (float)(x + (i * w) * 0.0625);
        float height = (float)(((16 - i) * minH + i * maxH) * 0.0625);
        bool filled = value > i * 0.0625 + 0.03125;
        if (filled)
            lastFilledX = (int)left;
        CRGBA_72f340 colour(filled ? 0xac : 0x4a, filled ? 0xcb : 0x5a, filled ? 0xf1 : 0x6b, 0xff);
        float upper = (float)((double)y + (minH < maxH ? minH : maxH) - height);
        float shadowX = Func_587040(2.0f);
        float shadowY = Func_587080(2.0f);
        CRect shadow = {left + shadowX, y + shadowY, left + barWidth + shadowX, upper + shadowY};
        DrawRect(shadow, CRGBA_72f340(0, 0, 0, 200));
        CRect bar = {left, y, left + barWidth, upper};
        DrawRect(bar, colour);
    }
    return lastFilledX;
}

// opens / closes the menu (escape or start, or the requests +0x32 close, +0x33 open, +0x5f start)
// 0x58a690
void CClass_c33938::Func_58a690() {
    if (!(g_c35470 & 1)) {
        g_c35470 |= 1;
        g_c3546c = *(short*)(GetPad_58a690((*(unsigned char*)&this->pad_e5[1]))->data + 0x10e);
    }
    char page;
    bool toggle = false;
    if (!(*(unsigned char*)&this->pad_53[9]) || (page = (*(unsigned char*)&this->pad_158[1])) == 0x29 || page == 0x10 || page == 0x16) {
        GetPad_58a690((*(unsigned char*)&this->pad_e5[1]));
        if (!gKeyCur_c00530w[0x218 / 2] || gKeyOld_c002c0w[0x218 / 2] || g_abaa48 == 1 ||
            (g_bfc485 && !(*(unsigned char*)&this->pad_28[12])))
            goto check_requests;
        goto check_audio;
    }
check_requests:
    if ((*(unsigned char*)&this->pad_28[10]) || (*(unsigned char*)&this->pad_28[11]))
        goto check_audio;
    goto check_start;
check_audio:
    if (!gAudio_93c998_58a690.IsRadioRetuneInProgress()) {
        toggle = true;
        goto do_toggle;
    }
check_start:
    if (!(*(unsigned char*)&this->pad_53[9]) || ((page = (*(unsigned char*)&this->pad_158[1])) != 0x29 && page != 0x10 && page != 0x16))
        goto start;
    {
        CPad_58a690* p = GetPad_58a690((*(unsigned char*)&this->pad_e5[1]));
        if (!*(short*)(p->data + 0x22) || *(short*)(p->data + 0x52))
            goto start;
    }
do_toggle:
    if ((*(unsigned char*)&this->pad_158[1]) == 0x12 || (*(unsigned char*)&this->pad_158[1]) == 0x0e) {
        (*(unsigned char*)&this->pad_28[10]) = 0;
        return;
    }
    if ((!(*(unsigned char*)&this->pad_28[13]) || !(*(unsigned char*)&this->pad_28[11])) && !(*(unsigned char*)&this->pad_53[13])) {
        gAudio_93c998_593.ReportFrontendAudioEvent(0, 0.0f, 1.0f);
        gAudio_93c998_58a690.Service();
    }
    (*(unsigned char*)&this->pad_53[9]) = !(*(unsigned char*)&this->pad_53[9]);
    if ((*(unsigned char*)&this->pad_28[10]))
        (*(unsigned char*)&this->pad_53[9]) = 0;
    if ((*(unsigned char*)&this->pad_28[11]))
        (*(unsigned char*)&this->pad_53[9]) = 1;
    if (!(*(unsigned char*)&this->pad_53[9])) {
        gAudio_93c998_58a690.StopRadio(0, 0);
        gAudio_93c998_593.ReportFrontendAudioEvent(0x23, 0.0f, 1.0f);
        if ((signed char)(*(unsigned char*)&this->pad_28[8]) >= 0) {
            Func_59d750((*(unsigned char*)&this->pad_28[8]));
            (*(unsigned char*)&this->pad_28[8]) = 0x9d;
        }
        GetPad_58a690((*(unsigned char*)&this->pad_e5[1]))->Clear(false, true);
        GetPad_58a690((*(unsigned char*)&this->pad_e5[1]));
        Func_54fcc0();
        GetPad_58a690((*(unsigned char*)&this->pad_e5[1]));
        Func_5526e0();
        if (Func_779d00()) {
            Func_77ade0();
            CreateMouseDevice(true);
        }
        (*(float*)&this->pad_0[4]) = 150.0f;
        Func_590490();
        (*(int*)&this->pad_e8[4]) = 0;
        (*(int*)&this->pad_e8[0]) = 0;
        this->field_1ae4 = 0;
        (*(short*)&this->pad_28[10]) = 0;
        this->field_1b05 = 0;
        (*(unsigned char*)&this->pad_53[12]) = 0;
        Func_5882f0();
        Func_57a910();
        StreamingEnableTimer();
        GetPad_58a690((*(unsigned char*)&this->pad_e5[1]))->data[0x117] = 1;
        PADD(GetPad_58a690((*(unsigned char*)&this->pad_e5[1])), 0x120) = 0;
        PADD(GetPad_58a690(1), 0x120) = 0;
        gObj_d1dc80.Func_77b0b0((float)(this->field_3c * 0.001953125), 1);
        if ((*(unsigned char*)&this->pad_e8[8])) {
            CPed* ped = (CPed*)(FindPlayerPed(-1));
            signed char t = (*(signed char*)&ped->m_currentWeaponSlot);
            if (*(int*)(((char*)ped) + 0x5a0 + t * 0x1c) != 0x2b || *(unsigned*)(((char*)ped) + (t + 0x34) * 0x1c) <= (unsigned)g_c0fd74_58a) {
                gCamera_bfc448.RestoreWithJumpCut(0, 0, 0);
                gCamera_bfc448.Fade(0.0f, 0);
                gCamera_bfc448.Func_517d00();
                gCamera_bfc448.Fade(0.2f, 1);
            }
        }
        (*(unsigned char*)&this->pad_e8[8]) = 0;
        if (g_c35468) {
            *(short*)(GetPad_58a690((*(unsigned char*)&this->pad_e5[1]))->data + 0x10e) = g_c3546c;
            g_c35468 = 0;
        }
    } else if (!(*(unsigned char*)&this->pad_e8[8])) {
        Func_54da10(0, 0, 0, 0, 0, 0, 0xff);
        Func_54dbc0();
        Func_54da10(0, 0, 0, 0, 0, 0, 0xff);
        Func_54dbc0();
        GetPad_58a690((*(unsigned char*)&this->pad_e5[1]))->Clear(false, true);
        GetPad_58a690((*(unsigned char*)&this->pad_e5[1]));
        Func_54fcc0();
        GetPad_58a690((*(unsigned char*)&this->pad_e5[1]));
        Func_5526e0();
        if (Func_779d00()) {
            Func_77ade0();
            CreateMouseDevice(false);
        }
        Func_588190();
        Func_586ad0();
        gObj_d1dc80.Func_77b0b0((float)(this->field_3c * 0.001953125), 1);
    }
start:
    if ((*(unsigned char*)&this->pad_53[12])) {
        Func_54da10(0, 0, 0, 0, 0, 0, 0xff);
        Func_54dbc0();
        Func_54da10(0, 0, 0, 0, 0, 0, 0xff);
        Func_54dbc0();
        gAudio_93c998_593.ReportFrontendAudioEvent(0, 0.0f, 1.0f);
        gAudio_93c998_58a690.Service();
        g_c3546c = *(short*)(GetPad_58a690((*(unsigned char*)&this->pad_e5[1]))->data + 0x10e);
        *(short*)(GetPad_58a690((*(unsigned char*)&this->pad_e5[1]))->data + 0x10e) = 1;
        g_c35468 = 1;
        (*(unsigned char*)&this->pad_53[12]) = 0;
        (*(unsigned char*)&this->pad_53[9]) = 1;
        (*(unsigned char*)&this->pad_e8[8]) = 1;
        if (Func_779d00()) {
            Func_77ade0();
            CreateMouseDevice(false);
        }
        Func_588190();
        Func_586ad0();
        bool b = g_9e0cb4 != 0;
        (*(int*)&this->pad_53[1]) = 0;
        if (b) {
            (*(short*)&this->pad_28[10]) = 0;
            (*(unsigned char*)&this->pad_158[1]) = 0x16;
            return;
        }
        (*(unsigned char*)&this->pad_158[1]) = 0x10;
    }
    (*(short*)&this->pad_28[10]) = 0;
}

// acts on the selected entry (enter, or left/right with lr = +-1)
// 0x58ac40
void CClass_c33938::Func_58ac40(char lr, char* back, char enter) {
    if (Func_590b70(lr, enter))
        return;
    int page = (signed char)(*(unsigned char*)&this->pad_158[1]);
    int sel = (*(int*)&this->pad_53[1]);
    int e = page * 0xe2 + sel * 0x12;
    switch (gMenuPages_940a32[e]) {
        case 2:
            *back = 1;
            return;
        case 3:
        case 4:
        case 5:
            Func_587310((signed char)gMenuPages_940a32[e + 10]);
            return;
        case 10:
            Func_5913b0();
            return;
        case 0xb:
            (*(unsigned char*)&this->pad_158[4]) = *((unsigned char*)this + sel * 0x105 - 0xad);
            Func_587310(8);
            return;
        case 0xc:
            g_bffbe0 = (*(unsigned char*)&this->pad_158[4]);
            Func_586f50();
            return;
        case 0xd:
            if ((signed char)gMenuPages_940a32[e + 9] > 0 && (signed char)gMenuPages_940a32[e + 9] < 9) {
                signed char slot = (signed char)((*(unsigned char*)&this->pad_53[1]) - 1);
                (*(unsigned char*)&this->pad_158[3]) = slot;
                if (page == 9) {
                    if (gSaveSlotState[slot] != 1 && gSaveSlotState[slot] != 2) {
                        Func_587310(0xb);
                        return;
                    }
                } else if (page == 10 && gSaveSlotState[slot] != 1) {
                    Func_587310(0xc);
                    return;
                }
            }
            break;
        case 0xe:
            g_bffbe0 = 0;
            Func_586f50();
            // fall through
        case 0xf:
            (*(unsigned char*)&this->pad_28[10]) = 1;
            break;
        case 0x12:
            if ((signed char)gMenuPages_940a32[e + 9] > 0 && (signed char)gMenuPages_940a32[e + 9] < 9) {
                (*(unsigned char*)&this->pad_158[3]) = (*(unsigned char*)&this->pad_53[1]) - 1;
                Func_587310(0x11);
                return;
            }
            break;
        case 0x15: {
            float f = (*(float*)&this->pad_0[4]);
            if (lr != 1) {
                if (!(*(unsigned char*)&this->pad_0[0])) {
                    if (f == 0.0f) {
                        (*(float*)&this->pad_0[4]) = 150.0f;
                        (*(unsigned char*)&this->pad_0[0]) = 0;
                        return;
                    }
                    if (150.0f == (*(float*)&this->pad_0[4]))
                        (*(float*)&this->pad_0[4]) = 20.0f;
                } else {
                    if (f == 0.0f) {
                        (*(float*)&this->pad_0[4]) = 150.0f;
                        (*(unsigned char*)&this->pad_0[0]) = 0;
                        return;
                    }
                    (*(float*)&this->pad_0[4]) = 0.0f;
                }
                (*(unsigned char*)&this->pad_0[0]) = 0;
                return;
            }
            if (!(*(unsigned char*)&this->pad_0[0])) {
                if (f == 0.0f) {
                    (*(float*)&this->pad_0[4]) = 150.0f;
                    (*(unsigned char*)&this->pad_0[0]) = 1;
                    return;
                }
                (*(float*)&this->pad_0[4]) = 0.0f;
            } else {
                if (f == 0.0f) {
                    (*(float*)&this->pad_0[4]) = 150.0f;
                    (*(unsigned char*)&this->pad_0[0]) = 1;
                    return;
                }
                if (150.0f == (*(float*)&this->pad_0[4]))
                    (*(float*)&this->pad_0[4]) = 20.0f;
            }
            (*(unsigned char*)&this->pad_0[0]) = 1;
            return;
        }
        case 0x16:
            g_c007a2 = !g_c007a2;
            return;
        case 0x17:
            (*(unsigned char*)&this->pad_28[9]) = !(*(unsigned char*)&this->pad_28[9]);
            return;
        case 0x19:
            (*(unsigned char*)&this->field_44) = !(*(unsigned char*)&this->field_44);
            Func_590490();
            return;
        case 0x1a:
            (*(unsigned char*)&this->field_4b) = !(*(unsigned char*)&this->field_4b);
            Func_590490();
            return;
        case 0x1e:
            (*(unsigned char*)&this->field_51) = !(*(unsigned char*)&this->field_51);
            gAudio_93c998_58a.SetBassEnhanceOnOff((*(unsigned char*)&this->field_51) != 0);
            Func_590490();
            return;
        case 0x1f:
            (*(unsigned char*)&this->field_4d) = !(*(unsigned char*)&this->field_4d);
            gAudio_93c998_58a.SetRadioAutoRetuneOnOff((*(unsigned char*)&this->field_4d) != 0);
            Func_590490();
            return;
        case 0x20:
            Func_587690(lr);
            return;
        case 0x21:
            (*(unsigned char*)&this->field_4a) = !(*(unsigned char*)&this->field_4a);
            return;
        case 0x22:
            this->field_24 += lr;
            if (this->field_24 < 0)
                this->field_24 = 2;
            if (this->field_24 > 2)
                this->field_24 = 0;
            Func_590490();
            return;
        case 0x23:
            (*(unsigned char*)&this->field_21) = !(*(unsigned char*)&this->field_21);
            Func_590490();
            return;
        case 0x24:
            (*(unsigned char*)&this->pad_85[0]) = 0x9d;
            (*(unsigned char*)&this->field_84) = (unsigned char)(((*(unsigned char*)&this->field_84) != 0) - 1) & 4;
            (*(unsigned char*)&this->field_e7) = 1;
            Func_586e80(0);
            Func_590490();
            return;
    }
}

// extra input for page 0 (pause stats: accept), 2 (briefs: scroll) and 5 (map)
// 0x58b040
void CClass_c33938::Func_58b040(char* up, char* down) {
    char page = (*(unsigned char*)&this->pad_158[1]);
    if (page == 0) {
        GetPad_593ec0((*(unsigned char*)&this->pad_e5[1]));
        if ((gKeyCur_c00530w[0xbe / 2] && (GetPad_593ec0((*(unsigned char*)&this->pad_e5[1])), !gKeyOld_c002c0w[0xbe / 2])) ||
            (GetPad_593ec0((*(unsigned char*)&this->pad_e5[1])), gKeyCur_c00530w[0xfe / 2] && (GetPad_593ec0((*(unsigned char*)&this->pad_e5[1])), !gKeyOld_c002c0w[0xfe / 2])))
            Func_591c50();
        return;
    }
    if (page == 2) {
        // Func_5874d0 / Func_587540 written out: the original inlines them here
        GetPad_5874d0((*(unsigned char*)&this->pad_e5[1]));
        if (KEYJUST(0x226) || GetPad_5874d0((*(unsigned char*)&this->pad_e5[1]))->Func_551380() || PadJust_5874d0(GetPad_5874d0((*(unsigned char*)&this->pad_e5[1])), 0x10)) {
            unsigned char i = (*(unsigned char*)&this->pad_0[8]);
            if (i < 0x13 && gBriefs_ca70e0[i][0]) {
                (*(unsigned char*)&this->pad_0[8]) = i + 1;
                *up = 1;
            }
        }
        GetPad_5874d0((*(unsigned char*)&this->pad_e5[1]));
        if (!(KEYJUST(0x228) || GetPad_5874d0((*(unsigned char*)&this->pad_e5[1]))->Func_5513b0() || PadJust_5874d0(GetPad_5874d0((*(unsigned char*)&this->pad_e5[1])), 0x12)) || (*(unsigned char*)&this->pad_0[8]) < 4)
            return;
        (*(unsigned char*)&this->pad_0[8])--;
        *down = 1;
        return;
    }
    if (page != 5 || (*(unsigned char*)&this->pad_53[8]))
        return;
    MapPageInput_58b040();
}

bool Func_5ecdb0(int slot);                         // 0x5ecdb0: load slot
bool __stdcall Func_636ec0(char s);                 // 0x636ec0: delete slot
char __stdcall Func_636e50(char s);                 // 0x636e50: save slot
void SetUserFilesWorkDir();                         // 0x548800
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileClose(FILE* f);                             // 0x548970
extern char g_c35478;                               // 0xc35478
extern char g_c35479;                               // 0xc35479
extern char g_c3547a;                               // 0xc3547a
extern char g_bfe9b0[];                             // 0xbfe9b0
// page 13 load / 14 delete / 18 save: the action runs on the frame after the page shows
// 0x58c9c0
void CClass_c33938::Func_58c9c0() {
    char page = (*(unsigned char*)&this->pad_158[1]);
    if (page == 0xd) {
        if (!g_c35478) {
            g_c35478 = 1;
            return;
        }
        if (!Func_5ecdb0((signed char)(*(unsigned char*)&this->pad_158[3]))) {
            Func_58a600(0x14, "FET_LG", "FES_LCE");
            g_c35478 = 0;
            return;
        }
        if (!(*(unsigned char*)&this->pad_e5[0]))
            Func_586f50();
        (*(unsigned char*)&this->pad_28[10]) = 1;
        g_bffbe0 = 0;
        (*(unsigned char*)&this->pad_53[13]) = 1;
        g_c35478 = 0;
        return;
    }
    if (page == 0xe) {
        if (g_c35479 != 2) {
            g_c35479 = 2;
            return;
        }
        if (!Func_636ec0((*(unsigned char*)&this->pad_158[3]))) {
            Func_58a600(0x14, "FES_DEL", "FES_DEE");
            g_c35479 = 0;
            return;
        }
        gSaveScan_ca3da0.Func_636f30();
        Func_587310(0xf);
        (*(int*)&this->pad_53[1]) = 1;
        g_c35479 = 0;
        return;
    }
    if (page != 0x12)
        return;
    if (g_c3547a != 2) {
        g_c3547a = 2;
        return;
    }
    bool a = true, b;
    if (g_bffbe0) {
        SetUserFilesWorkDir();
        sprintf(g_bfe9b0, "MPACK//MPACK%d//SCR.SCM", (unsigned)g_bffbe0);
        FILE* f = FileOpen(g_bfe9b0, "rb");
        if ((intptr_t)f > 0)
            FileClose(f);
        else {
            a = false;
            b = false;
            if (g_bffbe0)
                goto msg_check;
        }
    }
    {
        bool ok = Func_636e50((*(unsigned char*)&this->pad_158[3]));
        gSaveScan_ca3da0.Func_636f30();
        b = a;
        if (ok)
            goto msg_check;
        if (a || (a = false, !g_bffbe0)) {
            Func_587310(0x13);
            g_c3547a = 0;
            return;
        }
        goto msg;
    }
msg_check:
    a = !g_bffbe0;
msg:
    Func_58a600(0x15, "FET_SG", a || b ? "FES_CMP" : "FES_NIM");
    g_c3547a = 0;
}

short GetNumberLines_738050(float x, float y, const char* s); // 0x738050
void GxtStrcpy_735c40(const char* src, char* dst);            // 0x735c40
int GxtStrlen_735ce0(const char* s);                          // 0x735ce0
char* GxtStrcat_735c70(char* dst, const char* s);             // 0x735c70
char* GxtToAnsi(const char* s, unsigned char skip);           // 0x6cd190
char* SaveSlotName(int slot);                                 // 0x5ec940
char* SaveSlotDate_636ae0(int slot);                          // 0x636ae0
char** GetVideoModeNames();                                   // 0x779b40
int NumVideoModes();                                          // 0x827500
void* MemCalloc(unsigned n, unsigned size, int hint);         // 0x7786b0
void RwFree(void* p);                                         // 0x778680
extern CHudColours_c3633c gHudColours_c3633c;                 // 0xc3633c
extern unsigned gHudColourTable_c3633c[15];                   // 0xc3633c (the CHudColours object)
// static initializer of the HUD colours (red, green, dark blue, light blue, light grey, black, gold,
// purple, dark grey, dark red, dark green, cream, nightvision green, blue, yellow; 0xAABBGGRR)
// shortcut: the atexit registration of the trivial dtor 0x89d850 is left out, upgrade if exit cleanup is written
// 0x89b1a0
void HudColoursInit_89b1a0() {
    static const unsigned c[15] = {0xff1d19b4, 0xff2c6836, 0xff7f3c32, 0xfff1cbac, 0xffe1e1e1,
                                   0xff000000, 0xff106290, 0xfffc6ea8, 0xff969696, 0xff110f68,
                                   0xff1f4726, 0xff63c0e2, 0xff6b5a4a, 0xffc81914, 0xff00ffff};
    for (int i = 0; i < 15; i++)
        gHudColourTable_c3633c[i] = c[i];
}
extern CFxQuality gFx_b125e0;         // 0xb125e0
extern char g_ca7c48[];               // 0xca7c48
extern char g_ca7a20[];               // 0xca7a20
extern char g_bfe9b0[];               // 0xbfe9b0
extern char g_cb92d2;                 // 0xcb92d2
extern char g_cb92d3;                 // 0xcb92d3
extern float g_bfc05c;                // 0xbfc05c
extern unsigned char gMouseInvert[2]; // 0xc33930
#define SW gScreenW_ca3db0_587
#define SH gScreenH
#define SCX(v, k) (SW != 640 ? (float)(SW * (k)) : (v))
#define SCY(v, k) (SH != 448 ? (float)(SH * (k)) : (v))
static const char* OnOff_58d120(char v) { return v ? "FEM_ON" : "FEM_OFF"; }

// the standard page: title, header, then up to 12 entries with their values, the highlight and sliders
// 0x58d120
void CClass_c33938::Func_58d120(bool drawTitle) {
    float textY = 0.0f;
    char sliderInput = 1;
    Font_736e90(0, 0);
    Font_736e80(1);
    Font_736ef0(1);
    Font_736d70((float)(SW - 10));
    Font_736d90(10.0f);
    Font_736d80((float)SW);
    bool title = true;
    switch ((signed char)(*(unsigned char*)&this->pad_158[1])) {
        case 0:
            Func_5885a0();
            break;
        case 2:
            Func_589ee0();
            break;
        case 3:
            if (drawTitle)
                Func_5883c0();
            else
                title = false;
            break;
    }
    if (title && drawTitle && gMenuPages_940a32[(signed char)(*(unsigned char*)&this->pad_158[1]) * 0xe2 - 10] && ((signed char)(*(unsigned char*)&this->pad_158[1]) != 5 || !(*(unsigned char*)&this->pad_53[37]))) {
        Font_736ef0(1);
        Font_736d30(0);
        float sy = SCY(2.1f, 0.004687499720603228);
        float sx = SCX(1.3f, 0.002031249925494194);
        FontSetScale(sx, sy);
        Font_736e60(1);
        CRGBA_72f340 c(0, 0, 0, 0);
        FontSetColor(*gHudColours_c3633c.Get(&c, 3));
        Font_736db0(*gHudColours_c3633c.Get(&c, 5));
        float y = SCY(28.0f, 0.0625);
        float x = SCX(40.0f, 0.0625);
        PrintString(x, y, gText_949960.Get((const char*)gMenuPages_940a32 + (signed char)(*(unsigned char*)&this->pad_158[1]) * 0xe2 - 10));
    }
    signed char page = (signed char)(*(unsigned char*)&this->pad_158[1]);
    unsigned char* P = gMenuPages_940a32 + page * 0xe2; // page entries; title at P - 10
    if (P[0] == 1) {
        Font_736d70((float)(SW - 40));
        Font_736d30(1);
        float sy = SCY(1.2f, 0.0026785715017467737);
        float sx = SCX(0.49f, 0.0007656249799765646);
        Func_736c20(sx, sy);
        Font_736ef0(1);
        Font_736e60(2);
        Font_736db0(CRGBA_72f340(0, 0, 0, 0xff));
        FontSetColor(CRGBA_72f340(0x4a, 0x5a, 0x6b, 0xff));
        const char* key = (const char*)P + 1;
        switch (page) {
            case 6:
                if ((*(unsigned char*)&this->pad_e5[0])) key = "FESZ_QQ";
                break;
            case 0xb:
                if ((*(unsigned char*)&this->pad_e5[0])) key = "FES_LCG";
                break;
            case 0x11:
                if (gSaveSlotState[(signed char)(*(unsigned char*)&this->pad_158[3])] == 0)
                    key = "FESZ_QO";
                else if (gSaveSlotState[(signed char)(*(unsigned char*)&this->pad_158[3])] == 2)
                    key = "FESZ_QC";
                break;
            case 0x23:
                if ((*(unsigned char*)&this->pad_e5[0])) key = "FEQ_SRW";
                break;
        }
        const char* t = gText_949960.Get(key);
        float y = SCY(97.0f, 0.2165178507566452);
        float x = SCX(60.0f, 0.09375);
        PrintString(x, y, t);
        Font_736d70((float)(SW - 10));
        Font_736d90(10.0f);
    }
    if (page == 0x26) {
        if (this->field_1b05)
            sliderInput = 0;
        Func_591750((int)(0.0 - 8.0));
    }
    int firstIsHeader = P[0] == 1;
    for (int i = 0; i < 12; i++) {
        unsigned char* E = P + i * 0x12;
        signed char type = (signed char)E[9];
        const char* value = 0;
        int rowGap = type == 9 ? 20 : 30;
        if (type < 1 || type > 8) {
            Font_736d30(2);
            float fy = Func_587080(1.0f);
            FontSetScale(Func_587040(0.7f), fy);
            Font_736e60(2);
        } else {
            Font_736d30(2);
            Font_736e60(1);
            float fy = Func_587080(0.95f);
            FontSetScale(Func_587040(0.42f), fy);
        }
        Font_736db0(CRGBA_72f340(0, 0, 0, 0xff));
        if (i == (*(int*)&this->pad_53[1]) && (*(unsigned char*)&this->pad_53[37]))
            FontSetColor(CRGBA_72f340(0xac, 0xcb, 0xf1, 0xff));
        else
            FontSetColor(CRGBA_72f340(0x4a, 0x5a, 0x6b, 0xff));
        Font_736ef0(E[0x10] == 1 ? 1 : E[0x10] == 2 ? 2
                                                    : 0);
        short& ex = *(short*)(E + 0xc);
        short& ey = *(short*)(E + 0xe);
        if ((ex == 0 && ey == 0) || type == 9) {
            if (i == 0 || (i == 1 && firstIsHeader)) {
                ex = 0x140;
                ey = 0x82;
            } else {
                ex = *(short*)(E - 0x12 + 0xc);
                ey = *(short*)(E - 0x12 + 0xe) + rowGap;
            }
        }
        if (E[0] == 1 || !E[1])
            continue;
        const char* text = 0;
        unsigned short highlightX = 0;
        if (type < 1 || type > 8) {
            if (type == 9) {
                char* slot = (char*)this + i * 0x105 - 0xad;
                if (!*slot) {
                    E[0] = 0x14;
                    text = 0;
                    ey = *(short*)(E - 0x12 + 0xe);
                } else {
                    GxtStrcpy_735c40(slot + 1, g_ca7c48);
                    text = g_ca7c48;
                    E[0] = 0xb;
                }
            } else {
                const char* key = (const char*)E + 1;
                if (type == 10)
                    key = (*(unsigned char*)&this->field_cc) ? "FEJ_TIT" : "FEC_MOU";
                text = gText_949960.Get(key);
            }
        } else {
            ex = 0x50;
            Font_736ef0(1);
            int n = i;
            bool named = false;
            if (gSaveSlots_ca3c50[i] == 0) {
                n = i - 1;
                SaveSlotName(n);
                sprintf(g_bfe9b0, "%s", GxtToAnsi(SaveSlotName(n), 0));
                GxtStrcpy_735c40(g_bfe9b0, g_ca7c48);
                text = g_ca7c48;
                if (GxtStrlen_735ce0(g_ca7c48) > 0xfd) {
                    GxtStrcpy_735c40(g_str_8b024c, g_ca7a20);
                    GxtStrcat_735c70(g_ca7c48, g_ca7a20);
                }
                value = SaveSlotDate_636ae0(n);
                named = *text != 0;
            } else if (gSaveSlots_ca3c50[i] == 2 && (text = gText_949960.Get("FESZ_CS")) != 0)
                named = *text != 0;
            if (!named) {
                sprintf(g_bfe9b0, "FEM_SL%d", n);
                Font_736ef0(0);
                ex = 0x140;
                text = gText_949960.Get(g_bfe9b0);
                highlightX = (unsigned short)(int)Func_587040(40.0f);
            }
        }
        char buf[96];
        switch (E[0]) {
            case 0x18: value = gText_949960.Get(OnOff_58d120((*(unsigned char*)&this->field_4c))); break;
            case 0x19: value = gText_949960.Get(OnOff_58d120((*(unsigned char*)&this->field_44))); break;
            case 0x1a: value = gText_949960.Get(OnOff_58d120((*(unsigned char*)&this->field_4b))); break;
            case 0x1e: value = gText_949960.Get(OnOff_58d120((*(unsigned char*)&this->field_51))); break;
            case 0x1f: value = gText_949960.Get(OnOff_58d120((*(unsigned char*)&this->field_4d))); break;
            case 0x20: value = gObj_93c998.RadioStationName((*(unsigned char*)&this->field_52)); break;
            case 0x21: value = gText_949960.Get(OnOff_58d120((*(unsigned char*)&this->field_4a))); break;
            case 0x22:
                if (this->field_24 == 0) value = gText_949960.Get("FED_RDM");
                else if (this->field_24 == 1) value = gText_949960.Get("FED_RDB");
                else if (this->field_24 == 2) value = gText_949960.Get("FEM_OFF");
                break;
            case 0x23: value = gText_949960.Get(OnOff_58d120((*(unsigned char*)&this->field_21))); break;
            case 0x24: {
                static const char* const langs[5] = {"FEL_ENG", "FEL_FRE", "FEL_GER", "FEL_ITA", "FEL_SPA"};
                if ((*(unsigned char*)&this->field_84) < 5)
                    value = gText_949960.Get(langs[(*(unsigned char*)&this->field_84)]);
                break;
            }
            case 0x2a: {
                static const char* const fx[4] = {"FED_FXL", "FED_FXM", "FED_FXH", "FED_FXV"};
                unsigned q = gFx_b125e0.GetFxQuality();
                if (q < 4)
                    value = gText_949960.Get(fx[q]);
                break;
            }
            case 0x2b:
                value = gText_949960.Get(OnOff_58d120((*(unsigned char*)&this->field_c0)));
                if (!(*(unsigned char*)&this->pad_e5[0]))
                    FontSetColor(CRGBA_72f340(0xe, 0x1e, 0x2f, 0xff));
                break;
            case 0x2c: {
                char* tmp = (char*)MemCalloc(100, 1, 0);
                if (this->field_c8 < 2) {
                    value = gText_949960.Get("FEM_OFF");
                    RwFree(tmp);
                } else {
                    (*(int (**)(char*, const char*, ...))&gRwEngineInstance->stringFuncs.vecSprintf)(tmp, g_str_8a2a60, this->field_c8 - 1);
                    GxtStrcpy_735c40(tmp, buf);
                    value = buf;
                    RwFree(tmp);
                }
                break;
            }
            case 0x2e: value = gText_949960.Get(OnOff_58d120(!gMouseInvert[1])); break;
            case 0x2f: value = gText_949960.Get(OnOff_58d120((*(unsigned char*)&this->field_ad))); break;
            case 0x30: value = gText_949960.Get(OnOff_58d120((*(unsigned char*)&this->field_ae))); break;
            case 0x31: value = gText_949960.Get(OnOff_58d120((*(unsigned char*)&this->field_af))); break;
            case 0x32: value = gText_949960.Get(OnOff_58d120((*(unsigned char*)&this->field_b0))); break;
            case 0x33: value = gText_949960.Get(OnOff_58d120((*(unsigned char*)&this->field_b1))); break;
            case 0x34: value = gText_949960.Get(OnOff_58d120((*(unsigned char*)&this->field_b2))); break;
            case 0x38: {
                char** modes = GetVideoModeNames();
                int mode = this->field_d4;
                if (!modes || mode < 0 || mode >= NumVideoModes() || !modes[mode])
                    break;
                GxtStrcpy_735c40(modes[mode], buf);
                int k = 0;
                if (buf[0]) {
                    while (buf[k] && buf[k] != '(')
                        k++;
                    if (buf[k] == '(') {
                        for (; k > 0 && buf[k - 1] == ' '; k--);
                        buf[k] = 0;
                    }
                }
                value = buf;
                break;
            }
            case 0x3a:
                if ((*(unsigned char*)&this->field_cc) == 0) value = gText_949960.Get("FET_SCN");
                else if ((*(unsigned char*)&this->field_cc) == 1) value = gText_949960.Get("FET_CCN");
                break;
            case 0x3b:
                value = gText_949960.Get(OnOff_58d120(g_cb92d2));
                if ((*(unsigned char*)&this->field_cc) == 1)
                    FontSetColor(CRGBA_72f340(0xe, 0x1e, 0x2f, 0xff));
                break;
            case 0x3c:
                value = gText_949960.Get(OnOff_58d120(g_cb92d3));
                if ((*(unsigned char*)&this->field_cc) == 1)
                    FontSetColor(CRGBA_72f340(0xe, 0x1e, 0x2f, 0xff));
                break;
            case 0x3f:
                if ((*(unsigned char*)&this->field_ac) == 0) value = gText_949960.Get("FEA_PR1");
                else if ((*(unsigned char*)&this->field_ac) == 1) value = gText_949960.Get("FEA_PR2");
                else if ((*(unsigned char*)&this->field_ac) == 2) value = gText_949960.Get("FEA_PR3");
                break;
            case 0x40: value = gText_949960.Get(OnOff_58d120((*(unsigned char*)&this->field_c1))); break;
            case 0x41: value = gText_949960.Get(OnOff_58d120((*(unsigned char*)&this->field_e4))); break;
        }
        if (text) {
            float x, y;
            if (gSaveSlots_ca3c50[i] == 0 && type >= 1 && type <= 8) {
                y = Func_587080((float)ey);
                x = Func_587040((float)ex + Func_587040(25.0f));
                PrintString(x, y, text);
                sprintf(g_bfe9b0, "%d:", i);
                GxtStrcpy_735c40(g_bfe9b0, g_ca7c48);
                y = Func_587080((float)ey);
                x = Func_587040((float)ex);
                PrintString(x, y, g_ca7c48);
            } else {
                y = SH != 448 ? (float)ey / 448.0f * SH : (float)ey;
                x = SW != 640 ? (float)ex / 640.0f * SW : (float)ex;
                PrintString(x, y, text);
            }
        }
        if (value) {
            Font_736d30(2);
            Font_736e60(1);
            Font_736ef0(2);
            float sy, sx;
            if (type < 1 || type > 8) {
                sy = Func_587080(1.0f);
                sx = Func_587040(page == 3 && (i == 5 || i == 4) ? 0.56f : 0.7f);
            } else {
                sy = Func_587080(0.95f);
                sx = Func_587040(0.35f);
            }
            FontSetScale(sx, sy);
            float y = SH != 448 ? (float)ey / 448.0f * SH : (float)ey;
            PrintString((float)SW - Func_587040(40.0f), y, value);
        }
        if (text && i == (*(int*)&this->pad_53[1]) && page != 5 && page != 2) {
            if (!highlightX) {
                if (E[0x10] == 1)
                    highlightX = (unsigned short)(int)((double)ex * ((double)SW / 640.0) - Func_587040(40.0f));
                else if (E[0x10] == 2)
                    highlightX = (unsigned short)(int)(Func_587040(40.0f) + (double)SW / 640.0 * ex);
                else
                    highlightX = (unsigned short)(int)(((double)ex * ((double)SW / 640.0) - Func_587040(40.0f)) -
                                                       Func_737a70(text, true, false) * 0.5);
            }
            if ((*(unsigned char*)&this->pad_53[37]) && page != 0xd && page != 0xe && page != 0x12) {
                CRect hl;
                double y = (double)SH / 448.0 * ey;
                hl.left = (float)highlightX;
                hl.top = (float)(y - Func_587040(5.0f));
                hl.right = Func_587040(32.0f) + highlightX;
                hl.bottom = (float)(Func_587040(47.0f) + y);
                SPR(0xf4)->Func_757ee0(hl, CRGBA_72f340(0xff, 0xff, 0xff, 0xff));
            }
        }
        const char* cur = (const char*)P + (*(int*)&this->pad_53[1]) * 0x12 + 1;
        if (this->field_d4 == this->field_d0 && !strcmp(cur, "FED_RES") && this->field_1b14 == 1)
            Func_590b50();
        if (this->field_c8 == this->field_c4 && !strcmp(cur, g_str_8b0190) && this->field_1b14 == 1)
            Func_590b50();
        if (this->field_d4 != this->field_d0 && !strcmp(cur, "FED_RES"))
            Func_590b30(1);
        if (this->field_c8 != this->field_c4 && !strcmp(cur, g_str_8b0190))
            Func_590b30(1);
        if (this->field_c8 != this->field_c4 && strcmp(cur, g_str_8b0190) && (page == 4 || page == 0x1b)) {
            this->field_c8 = this->field_c4;
            Func_590b30(3);
        }
        if (this->field_d4 != this->field_d0 && strcmp(cur, "FED_RES") && (page == 4 || page == 0x1b)) {
            this->field_d4 = this->field_d0;
            Func_590b30(3);
        }
        float v = 0.0f, h = 125.0f, y2 = 150.0f;
        int left = 0, right = 0;
        bool slider = true;
        switch (E[0]) {
            case 0x1b:
                v = (float)(this->field_3c / 384.0);
                left = 7;
                right = 6;
                break;
            case 0x1c:
                v = (float)((signed char)(*(unsigned char*)&this->field_50) * 0.015625);
                h = 95.0f;
                y2 = 120.0f;
                left = 0xb;
                right = 10;
                break;
            case 0x1d:
                v = (float)((signed char)(*(unsigned char*)&this->field_4f) * 0.015625);
                left = 0xd;
                right = 0xc;
                break;
            case 0x3d:
                v = (float)((this->field_40 - 0.925000011920929) / 0.8749999403953552);
                left = 9;
                right = 8;
                break;
            case 0x3e:
                v = g_bfc05c / (float)0.004999999888241291;
                left = 0xf;
                right = 0xe;
                break;
            default: slider = false;
        }
        if (slider) {
            int barWidth = (int)Func_587040(3.0f);
            int sliderX = Func_58a400(Func_587040(500.0f), Func_587080(h), Func_587080(4.0f), Func_587080(20.0f),
                                      Func_587040(100.0f), v, barWidth);
            if (i == (*(int*)&this->pad_53[1]) && sliderInput) {
                float r = (float)sliderX;
                int ya = (int)Func_587080(y2), yb = (int)Func_587080(h);
                if (Func_590320(0, (int)(r - Func_587040(3.0f)), yb, ya))
                    this->field_1afc = left;
                else {
                    int yc = (int)Func_587080(y2), yd = (int)Func_587080(h);
                    int xw = (int)Func_587040((float)SW);
                    bool keep = false;
                    if (Func_590320((int)(Func_587040(3.0f) + r), xw, yd, yc)) {
                        this->field_1afc = right;
                        float mx = (float)(*(int*)&this->pad_b3[5]);
                        if (E[0] == 0x3e)
                            keep = !(mx < Func_587040(500.0f));
                        else if (Func_587040(500.0f) <= mx) {
                            float my = (float)(*(int*)&this->pad_b3[9]);
                            if (Func_587080(h) <= my)
                                keep = !(Func_587080(y2) < my);
                        }
                    }
                    if (!keep)
                        this->field_1afc = 0x10;
                }
            }
        }
        if (text) {
            short lines = GetNumberLines_738050(60.0f, textY, text);
            textY += (float)(unsigned)(lines * 0x1d);
        }
        if (E[0] == 0x20)
            textY += 70.0f;
    }
    switch ((*(unsigned char*)&this->pad_158[1])) {
        case 0:
        case 3:
        case 4:
        case 0x1a:
        case 0x1b:
        case 0x24:
        case 0x27:
        case 0x28:
            Func_5920a0(0);
    }
}

// 0x58f1f0
void CClass_c33938::Func_58f1f0() {
    if ((*(unsigned char*)&this->pad_53[9])) {
        Func_587960((*(unsigned char*)&this->pad_53[8]));
        Func_593ec0();
        Func_58c9c0();
        Func_764920(1);
        Func_7646e0(1);
    }
    Func_58a690();
}

// moves the selection (down/up, skipping 0x14 separators, wrapping), then enter / back / left-right
// 0x58f230
void CClass_c33938::Func_58f230(char down, char up, char enter, char back, char lr) {
    if ((*(unsigned char*)&this->pad_158[1]) == 0x2b || Func_592560())
        return;
    if (Func_587ad0() > 1 && down) {
        if ((*(unsigned char*)&this->pad_158[1]) != 5)
            gAudio_93c998_593.ReportFrontendAudioEvent(3, 0.0f, 1.0f);
        (*(int*)&this->pad_53[1])++;
        int i = (*(int*)&this->pad_53[1]);
        while (gMenuPages_940a32[(signed char)(*(unsigned char*)&this->pad_158[1]) * 0xe2 + i * 0x12] == 0x14)
            (*(int*)&this->pad_53[1]) = ++i;
        if (i >= 12 || !gMenuPages_940a32[(signed char)(*(unsigned char*)&this->pad_158[1]) * 0xe2 + i * 0x12])
            (*(int*)&this->pad_53[1]) = gMenuPages_940a32[(signed char)(*(unsigned char*)&this->pad_158[1]) * 0xe2] == 1;
    }
    if (Func_587ad0() > 1 && up) {
        if ((*(unsigned char*)&this->pad_158[1]) != 5)
            gAudio_93c998_593.ReportFrontendAudioEvent(3, 0.0f, 1.0f);
        int i = (*(int*)&this->pad_53[1]);
        int base = (signed char)(*(unsigned char*)&this->pad_158[1]) * 0xe2;
        if ((int)(gMenuPages_940a32[base] == 1) < i) {
            (*(int*)&this->pad_53[1]) = --i;
            while (gMenuPages_940a32[i * 0x12 + base] == 0x14)
                (*(int*)&this->pad_53[1]) = --i;
        } else {
            while (i < 11 && gMenuPages_940a32[(*(int*)&this->pad_53[1]) * 0x12 + base + 0x12])
                i = ++(*(int*)&this->pad_53[1]);
            i = (*(int*)&this->pad_53[1]);
            while (gMenuPages_940a32[i * 0x12 + base] == 0x14)
                (*(int*)&this->pad_53[1]) = --i;
        }
    }
    if (enter) {
        if ((*(unsigned char*)&this->pad_158[1]) == 0x26) {
            (*(short*)&this->field_1b04) = 0x101;
            (*(int*)&this->pad_e8[4]) = (intptr_t)((char*)this + 0x38);
            this->field_1afc = 0x10;
        }
        Func_58ac40(0, &back, enter);
        if (!back) {
            signed char target = (signed char)gMenuPages_940a32[(*(int*)&this->pad_53[1]) * 0x12 + (signed char)(*(unsigned char*)&this->pad_158[1]) * 0xe2 + 9];
            int ev = 1;
            if (!(*(unsigned char*)&this->pad_e8[8]) && target >= 1 && target <= 8 && gSaveSlots_ca3c50[(*(int*)&this->pad_53[1])])
                ev = 4;
            gAudio_93c998_593.ReportFrontendAudioEvent(ev, 0.0f, 1.0f);
        }
    }
    if (lr && gMenuPages_940a32[(*(int*)&this->pad_53[1]) * 0x12 + (signed char)(*(unsigned char*)&this->pad_158[1]) * 0xe2 + 9] == 0xc) {
        Func_58ac40(lr, &back, 0);
        Func_5870c0(lr);
    }
    if (back) {
        if (this->field_1ae5) {
            gAudio_93c998_593.ReportFrontendAudioEvent(2, 0.0f, 1.0f);
            Func_587310(-2);
            return;
        }
        gAudio_93c998_593.ReportFrontendAudioEvent(4, 0.0f, 1.0f);
    }
}

void Func_736da0(float a);             // 0x736da0
void Sprite2dInitPerFrame();           // 0x756aa0
void Func_737110();                    // 0x737110
void Func_7615a0();                    // 0x7615a0
extern CAudioEngine gAudio_93c998_590; // 0x93c998
extern unsigned char g_c3548c;         // 0xc3548c: background sprite of the page
extern unsigned g_c35488;              // 0xc35488
extern unsigned g_c35484;              // 0xc35484
extern unsigned g_c3547c_m;            // 0xc3547c
extern char g_c35480;                  // 0xc35480
extern int g_9409cc;                   // 0x9409cc
extern int g_9409c8;                   // 0x9409c8
extern char g_9409c6;                  // 0x9409c6
extern int gFrameCounter_c0fd40;       // 0xc0fd40
extern int gUserTrackState;            // 0xbfaf44
int RsCameraBeginUpdate(void* cam);    // 0x6372a0
void Func_7569a0();                    // 0x7569a0
void RenderFontBuffer();               // 0x737150: render the text buffer
// escape just pressed
CPad* GetPad_58f510(int i);     // 0x550530
extern CUserTracks gUserTracks; // 0xbfaf34
// background (black, then the page's sprite), the page, error boxes, the user-track scan box, the cursor
// 0x58f510
void CClass_c33938::Func_58f510() {
    if (!(*(unsigned char*)&this->pad_158[0]))
        return;
    switch ((signed char)(*(unsigned char*)&this->pad_158[1])) {
        case 5:
        case 0x26: g_c3548c = 0; break;
        case 2:
        case 9:
        case 10:
        case 0x10: g_c3548c = 0xd; break;
        case 1:
        case 0x1a:
        case 0x21: g_c3548c = 0xe; break;
        case 0:
        case 0x1c:
        case 0x23: g_c3548c = 0xf; break;
        case 0x24:
        case 0x27: g_c3548c = 0x11; break;
        case 3: g_c3548c = 0x10; break;
        case 4:
        case 0x1b: g_c3548c = 0x12; break;
        default: g_c3548c = 0x13; break;
    }
    int w = gScreenW_ca3db0_587;
    CRect bg = {1000000.0f, -1000000.0f, -1000000.0f, 1000000.0f};
    if (g_c3548c) {
        float fw = (float)w;
        if (g_c3548c == 0x10) {
            float half = (float)(w / 2);
            float hw = Func_587040(128.0f);
            bg.left = half - hw;
            bg.right = hw + half;
            bg.top = 0.0f;
            bg.bottom = Func_587080(256.0f);
        } else if (g_c3548c == 0x13) {
            bg.left = (float)(fw - Func_587040(300.0f));
            bg.top = 0.0f;
            bg.right = fw;
            bg.bottom = Func_587080(200.0f);
        } else {
            bg.left = (float)(fw - Func_587040(256.0f));
            bg.top = 0.0f;
            bg.right = fw;
            bg.bottom = Func_587080(256.0f);
        }
    }
    CRect r = {-5.0f, (float)(gScreenH + 5), (float)(w + 5), -5.0f};
    DrawRect(r, CRGBA_72f340(0, 0, 0, 0xff));
    if (g_c3548c)
        SPR(0xf4 + g_c3548c * 4)->Func_757ee0(bg, CRGBA_72f340(0xff, 0xff, 0xff, 0xff));
    if ((*(unsigned char*)&this->pad_158[1]) == 5) {
        float z = (*(float*)&this->pad_53[17]), x = (*(float*)&this->pad_53[21]), y = (*(float*)&this->pad_53[25]);
        Func_588dc0();
        (*(float*)&this->pad_53[17]) = z;
        (*(float*)&this->pad_53[21]) = x;
        (*(float*)&this->pad_53[25]) = y;
    }
    if ((*(unsigned char*)&this->pad_158[1]) == 0x26)
        Func_5933b0();
    else if ((*(unsigned char*)&this->pad_158[1]) == 0x2b)
        Func_5916e0();
    else
        Func_58d120(true);
    char err = this->field_1ae6;
    if (err) {
        if (!(g_c35488 & 1)) {
            g_c35488 |= 1;
            g_c35484 = gTime2_c0fd78;
        }
        if (g_c35480) {
            g_c35484 = gTime2_c0fd78;
            g_c35480 = 0;
        }
        if (RsCameraBeginUpdate(((char*)gRwCamera))) {
            Func_7569a0();
            Sprite2dInitPerFrame();
            Func_737110();
            Func_7615a0();
            CRGBA_72f340(0xff, 0xff, 0xff, 0xff);
            Func_587c90(err == 1 ? "FEC_ER3" : err == 2 ? "FEC_ER2"
                                                        : "FEC_ERI",
                        -99);
            RenderFontBuffer();
        }
        RenderFontBuffer();
        if (gTime2_c0fd78 - g_c35484 < 7001 &&
            ((GetPad_593ec0((*(unsigned char*)&this->pad_e5[1])), !gKeyCur_c00530w[0x218 / 2] || gKeyOld_c002c0w[0x218 / 2]) ||
             gTime2_c0fd78 - g_c35484 < 1001))
            return;
        g_c35480 = 1;
        this->field_1ae6 = 0;
        return;
    }
    if (!this->field_1ae7) {
        if (!(*(unsigned char*)&this->pad_b3[1]))
            return;
        RenderFontBuffer();
        int y0 = (int)Func_587080(40.0f);
        int y1 = (int)Func_587080(80.0f);
        int x0 = (int)Func_587040(60.0f);
        int x1 = (int)((float)gScreenW_ca3db0_587 - Func_587040(60.0f));
        bool drag = (*(unsigned char*)&this->pad_158[1]) == 5 && (GetPad_593ec0((*(unsigned char*)&this->pad_e5[1])), gMouseCur[0]) &&
                    y0 < (*(int*)&this->pad_b3[9]) && (*(int*)&this->pad_b3[9]) < (int)((float)gScreenH - y1 + 0) && x0 < (*(int*)&this->pad_b3[5]) && (*(int*)&this->pad_b3[5]) < x1;
        int spr = drag ? 0x154 : 0x150;
        float mx = (float)(*(int*)&this->pad_b3[5]), my = (float)(*(int*)&this->pad_b3[9]);
        CRect sh = {Func_587040(6.0f) + mx, Func_587080(21.0f) + my, Func_587040(24.0f) + mx, Func_587080(3.0f) + my};
        SPR(spr)->Func_757ee0(sh, CRGBA_72f340(100, 100, 100, 0x32));
        CRect cur = {mx, Func_587080(18.0f) + my, Func_587040(18.0f) + mx, my};
        SPR(spr)->Func_757ee0(cur, CRGBA_72f340(0xff, 0xff, 0xff, 0xff));
        return;
    }
    if (!(g_c35488 & 2)) {
        g_c35488 |= 2;
        g_c3547c_m = gTime2_c0fd78;
    }
    if (RsCameraBeginUpdate(((char*)gRwCamera))) {
        Func_7569a0();
        Sprite2dInitPerFrame();
        Func_737110();
        Func_7615a0();
        CRGBA_72f340(0xff, 0xff, 0xff, 0xff);
        Func_587c90("FEA_SMP", -99);
        RenderFontBuffer();
    }
    if (gFrameCounter_c0fd40 & 4) {
        g_9409cc -= g_9409c8;
        if (g_9409cc > 0x171)
            g_9409c8 = 1;
        if (g_9409cc < 0x10f)
            g_9409c8 = -1;
    }
    int h = gScreenH;
    CRect box;
    box.bottom = h != 448 ? (float)(h * 0.5580357313156128) : 250.0f;
    box.right = w != 640 ? (float)(w * 0.5859375) : 375.0f;
    box.top = h != 448 ? (float)(h * 0.546875) : 245.0f;
    box.left = w != 640 ? (float)(w * 0.421875) : 270.0f;
    DrawRect(box, CRGBA_72f340(0x32, 0x32, 0x32, 0xff));
    CRect bar;
    bar.bottom = h == 448 ? 250.0f : (float)(h * 0.5580357313156128);
    bar.top = h == 448 ? 245.0f : (float)(h * 0.546875);
    bar.left = Func_587040((float)g_9409cc);
    bar.right = Func_587040((float)(g_9409cc + 5));
    DrawRect(bar, CRGBA_72f340(0xe1, 0xe1, 0xe1, 0xff));
    RenderFontBuffer();
    Func_590b50();
    if (g_9409c6) {
        g_c3547c_m = gTime2_c0fd78;
        g_9409c6 = 0;
    }
    if (!gUserTracks.ScanUserTracks()) {
        GetPad_593ec0((*(unsigned char*)&this->pad_e5[1]));
        if (!gKeyCur_c00530w[0x218 / 2] || gKeyOld_c002c0w[0x218 / 2])
            return;
    }
    if (gTime2_c0fd78 - g_c3547c_m < 3001 && !GetPad_58f510((*(unsigned char*)&this->pad_e5[1]))->Func_5869a0())
        return;
    int st = gUserTrackState, ev;
    if (st >= 2 && st < 4)
        gUserTrackState = 0;
    if (st == 2 && !GetPad_58f510((*(unsigned char*)&this->pad_e5[1]))->Func_5869a0()) {
        gUserTracks.Initialise();
        ev = 5;
    } else {
        st = gUserTrackState;
        if (st != 3 && !GetPad_58f510((*(unsigned char*)&this->pad_e5[1]))->Func_5869a0())
            goto done; // sic: keeps the original's code layout once 0x590b30 is defined in this unit
        ev = 4;
    }
    this->field_1ae7 = 0;
    g_9409c6 = 1;
    Func_590b30(ev);
done:
    Func_5920a0(0);
}

// 0x5900c0
void CClass_c33938::Func_5900c0() {
    if ((*(unsigned char*)&this->pad_28[10]))
        return;
    Func_736da0(g_flt_8a32dc);
    Sprite2dInitPerFrame();
    Func_737110();
    Func_7615a0();
    Func_5876e0();
    this->field_1ae5 = 1;
    if (gAudio_93c998_590.IsRadioRetuneInProgress())
        this->field_1ae5 = 0;
    if ((*(unsigned char*)&this->pad_158[1]) == 0x2a)
        (*(unsigned char*)&this->pad_158[1]) = (*(unsigned char*)&this->pad_e5[0]) ? 0x22 : 0x29;
    if (!(*(int*)&this->pad_53[1]) && gMenuPages_940a32[(signed char)(*(unsigned char*)&this->pad_158[1]) * 0xe2] == 1)
        (*(int*)&this->pad_53[1]) = 1;
    Func_58f510();
}

// 0x590230
bool Func_590230() {
    if (g_c007bb && !g_c007cf) {
        return true;
    }
    return false;
}

// 0x590250
bool Func_590250() {
    if (g_c007bc && !g_c007d0) {
        return true;
    }
    return false;
}

// 0x590270
bool Func_590270() {
    if (g_c007bd && !g_c007d1) {
        return true;
    }
    return false;
}

// 0x590290
bool Func_590290() {
    if (g_c007be && !g_c007d2) {
        return true;
    }
    return false;
}

// 0x590320
bool CClass_c33938::Func_590320(int x1, int x2, int y1, int y2) {
    if ((*(int*)&this->pad_b3[5]) > x1 && (*(int*)&this->pad_b3[5]) < x2 && (*(int*)&this->pad_b3[9]) > y1 && (*(int*)&this->pad_b3[9]) < y2) {
        return true;
    }
    return false;
}

struct CWindowState_590350 {
    HWND hwnd;
    int pad[2];
    float mouseX, mouseY;
}; // *0xca3dc0 (+0xc, +0x10)
extern CWindowState_590350* gApp; // 0xca3dc0
extern int gScreenW_ca3db0;       // 0xca3db0
// centres the mouse cursor in the window
// 0x590350
void CClass_c33938::Func_590350() {
    float x = (float)(gScreenW_ca3db0 * 0.5);
    float y = (float)(0.5 * gScreenH);
    if (x == 0.0f || y == 0.0f)
        return;
    POINT p = {gScreenW_ca3db0 / 2, gScreenH / 2};
    ClientToScreen(gApp->hwnd, &p);
    SetCursorPos(p.x, p.y);
    gApp->mouseX = (float)(gScreenW_ca3db0 / 2);
    gApp->mouseY = (float)(gScreenH / 2);
}

int FileWrite(FILE* f, const void* buf, int size); // 0x548910
int Func_8274a0();                                 // 0x8274a0
extern const int gSettingsVersion_8b0308;          // 0x8b0308

// Writes the current video selections; the loader reads them into the pending fields.
// 0x590490
void CClass_c33938::Func_590490() {
    SetUserFilesWorkDir();
    FILE* f = FileOpen("gta_sa.set", "w+b");
    unsigned char marker1 = 0x54;
    unsigned char marker2 = 0x1d;
    unsigned char marker3 = 0x5f;
    if (f) {
        FileWrite(f, &gSettingsVersion_8b0308, 4);
        gObj_bfd4e0.Func_53b370(f);
        FileWrite(f, &g_bfc05c, 4);
        FileWrite(f, &gField_c33931, 1);
        FileWrite(f, &g_cb92d2, 1);
        FileWrite(f, &g_cb92d3, 1);
        FileWrite(f, &field_4f, 1);
        FileWrite(f, &field_50, 1);
        FileWrite(f, &field_52, 1);
        FileWrite(f, &field_4d, 1);
        FileWrite(f, &field_51, 1);
        FileWrite(f, &field_3c, 4);
        FileWrite(f, &field_c0, 1);
        FileWrite(f, &field_c1, 1);
        FileWrite(f, &field_c4, 4);
        int fxQuality = gFx_b125e0.GetFxQuality();
        FileWrite(f, &fxQuality, 4);
        FileWrite(f, &marker1, 1);
        FileWrite(f, &field_40, 4);
        FileWrite(f, &field_44, 1);
        FileWrite(f, &field_4b, 1);
        FileWrite(f, &field_4c, 1);
        FileWrite(f, &field_d0, 4);
        FileWrite(f, &field_cc, 1);
        FileWrite(f, &field_84, 1);
        FileWrite(f, &field_21, 1);
        FileWrite(f, &field_24, 4);
        FileWrite(f, &field_ac, 1);
        FileWrite(f, &field_e4, 1);
        FileWrite(f, &marker2, 1);
        FileWrite(f, &field_ad, 1);
        FileWrite(f, &field_ae, 1);
        FileWrite(f, &field_af, 1);
        FileWrite(f, &field_b0, 1);
        FileWrite(f, &field_b1, 1);
        FileWrite(f, &field_b2, 1);
        FileWrite(f, &field_4a, 1);
        FileWrite(f, &field_a8, 4);
        int subsystem = Func_8274a0();
        FileWrite(f, &subsystem, 4);
        FileWrite(f, &marker3, 1);
        FileClose(f);
    }
    SetWorkDir("");
}

// Loads gta_sa.set from the user files directory: a 0x1d-byte header that must not be
// "THIS FILE IS NOT VALID YET", a version >= 7, the 0xbfd4e0 block, then fields of this object and
// a few globals, checked by three marker bytes (0x54, 0x1d, 0x5f). On success applies them (0x8c
// set and the text reloaded if the language changed); else resets via 0x587770 and keeps the language.
// 0x590720
void CClass_c33938::Func_590720() {
    char header[0x1d + 0x17];
    int version;
    int prevLang;
    int v10;
    unsigned char m1, m2, m3;
    SetUserFilesWorkDir();
    FILE* f = FileOpen("gta_sa.set", "rb");
    bool loaded = false;
    if (f) {
        prevLang = field_84;
        gField_c33931 = 1;
        version = 0;
        FileRead(f, header, 0x1d);
        if (strncmp(header, "THIS FILE IS NOT VALID YET", 0x1a) != 0) {
            FileSeek(f, 0, SEEK_SET);
            FileRead(f, &version, 4);
            if (version >= 7 && gObj_bfd4e0.Func_53ebf0(f)) {
                FileRead(f, &g_bfc05c, 4);
                FileRead(f, &gField_c33931, 1);
                FileRead(f, &g_cb92d2, 1);
                FileRead(f, &g_cb92d3, 1);
                FileRead(f, &field_4f, 1);
                FileRead(f, &field_50, 1);
                FileRead(f, &field_52, 1);
                FileRead(f, &field_4d, 1);
                FileRead(f, &field_51, 1);
                FileRead(f, &field_3c, 4);
                FileRead(f, &field_c0, 1);
                FileRead(f, &field_c1, 1);
                FileRead(f, &field_c8, 4);
                FileRead(f, &v10, 4);
                FileRead(f, &m1, 1);
                FileRead(f, &field_40, 4);
                FileRead(f, &field_44, 1);
                FileRead(f, &field_4b, 1);
                FileRead(f, &field_4c, 1);
                FileRead(f, &field_d4, 4);
                FileRead(f, &field_cc, 1);
                FileRead(f, &field_84, 1);
                FileRead(f, &field_21, 1);
                FileRead(f, &field_24, 4);
                FileRead(f, &field_ac, 1);
                FileRead(f, &field_e4, 1);
                FileRead(f, &m2, 1);
                FileRead(f, &field_ad, 1);
                FileRead(f, &field_ae, 1);
                FileRead(f, &field_af, 1);
                FileRead(f, &field_b0, 1);
                FileRead(f, &field_b1, 1);
                FileRead(f, &field_b2, 1);
                FileRead(f, &field_4a, 1);
                FileRead(f, &field_a8, 4);
                FileRead(f, &field_d8, 4);
                FileRead(f, &m3, 1);
                if (m1 == 0x54 && m2 == 0x1d && m3 == 0x5f) {
                    g_bfc063 = field_cc == 0;
                    g_940130 = field_40;
                    gObj_b125e0.Func_4a4fe0(v10);
                    gObj_d1dc80.Func_77b0b0(field_3c * 0.001953125, 1);
                    field_c4 = field_c8;
                    field_1ada = 1;
                    gObj_93c998.SetMusicMasterVolume(gMenu.field_50);
                    gObj_93c998.SetEffectsMasterVolume(gMenu.field_4f);
                    gObj_93c998.SetBassEnhanceOnOff(gMenu.field_51);
                    gObj_93c998.SetRadioAutoRetuneOnOff(gMenu.field_4d);
                    gObj_93c998.RetuneRadio(field_52);
                    if (field_84 != prevLang) {
                        field_8c = 1;
                        gObj_949960.Load(false);
                        field_e7 = 1;
                        Func_586e80(0);
                        OutputDebugStringA("The previously saved language is now in use");
                    } else
                        field_8c = 0;
                    loaded = true;
                }
            }
        }
        if (!loaded) {
            Func_587770(3);
            Func_587770(4);
            Func_587770(0x1b);
            Func_587770(0x24);
            field_d8 = 0;
            field_84 = (char)prevLang;
            field_52 = 1;
        }
        FileClose(f);
    }
    SetWorkDir("");
}

// 0x590b30
void CClass_c33938::Func_590b30(int a0) {
    field_1b14 = a0;
    field_1ae8 = 300;
}

// 0x590b50
void CClass_c33938::Func_590b50() {
    field_1b14 = 0;
    field_1ae8 = 300;
}

struct CPad_593ec0 {
    bool Func_443d40();  // 0x443d40
    short Func_550650(); // 0x550650
    bool Func_5513e0();  // 0x5513e0
    bool Func_551410();  // 0x551410
    bool Func_590230();  // 0x590230
    bool Func_590250();  // 0x590250
    unsigned char data[0x134];
};
CPad_593ec0* GetPad_593ec0(int i); // 0x550530
extern char g_9409d0;              // 0x9409d0
extern char g_9409d1;              // 0x9409d1
extern unsigned g_c354b0;          // 0xc354b0
extern int g_c354ac;               // 0xc354ac
extern unsigned g_c354a8;          // 0xc354a8
extern unsigned g_c354a4;          // 0xc354a4
extern unsigned gTime2_c0fd78;     // 0xc0fd78
extern int gScreenW_ca3db0;        // 0xca3db0
#define PG(i) gMenuPages_940a32[(signed char)(*(unsigned char*)&this->pad_158[1]) * 0xe2 + (i) * 0x12]
#define PW(p, o) (*(short*)((p)->data + (o)))
extern char gMapDrawing;                                                            // 0xc33991
extern unsigned gMapLastInput;                                                      // 0xc35474
bool Func_586a90();                                                                 // 0x586a90
int Func_5a09f0(unsigned char type, CVector pos, int color, unsigned char display); // 0x5a09f0
void Func_5a0f50(int handle, char sprite);                                          // 0x5a0f50
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);

static void ProjectMapCursor(float x, float y, float (&screen)[2]) {
    float world[2] = {x, y};
    float radar[2];
    Func_5a06c0(radar, world);
    Func_5a0420(radar);
    Func_5a0620(screen, radar);
}

void CClass_c33938::MapPageInput_58b040() {
    CPad_593ec0* pad = GetPad_593ec0((*(unsigned char*)&this->pad_e5[1]));
    if ((signed char)(*(unsigned char*)&this->pad_28[8]) >= 0 || (gKeyCur_c00530w[0x58 / 2] && gKeyOld_c002c0w[0x58 / 2]))
        gta_missing_at(0x58c505, "map blip filter menu");

    gMapDrawing = 1;
    if (((PW(pad, 0x22) && !PW(pad, 0x52)) || (Func_586a90() && !gMouseCur[0]) ||
         KEYJUST(0xc0) || KEYJUST(0x100)) &&
        !g_abbe21 && !g_abbe24) {
        if (!(*(int*)&this->pad_28[4])) {
            gAudio_93c998_593.ReportFrontendAudioEvent(1, 0.0f, 1.0f);
            const CVector position = {(*(float*)&this->pad_53[29]), (*(float*)&this->pad_53[33]), 0.0f};
            (*(int*)&this->pad_28[4]) = Func_5a09f0(4, position, 0, 2);
            Func_5a0f50((*(int*)&this->pad_28[4]), 0x29);
        } else {
            gAudio_93c998_593.ReportFrontendAudioEvent(2, 0.0f, 1.0f);
            Func_5a5520((*(int*)&this->pad_28[4]));
            (*(int*)&this->pad_28[4]) = 0;
        }
    }

    const unsigned now = gTime2_c0fd78;
    const bool tick = now - gMapLastInput > 20;
    const bool zoomIn = (PW(pad, 0xa) && !PW(pad, 0xe)) || gMouseCur[3] || gKeyCur_c00530w[0x222 / 2];
    const bool zoomOut = (PW(pad, 0xe) && !PW(pad, 0xa)) || gMouseCur[4] || gKeyCur_c00530w[0x224 / 2];
    float& zoom = (*(float*)&this->pad_53[17]);
    float& centreX = (*(float*)&this->pad_53[21]);
    float& centreY = (*(float*)&this->pad_53[25]);
    float& cursorX = (*(float*)&this->pad_53[29]);
    float& cursorY = (*(float*)&this->pad_53[33]);
    bool constrainCursor = false;
    if (tick && zoomIn) {
        if (zoom >= 1100.0f) {
            zoom = 1100.0f;
        } else {
            const float oldZoom = zoom;
            zoom += gMouseCur[3] ? 28.0f : 7.0f;
            centreX = 320.0f - (320.0f - centreX) * (zoom / oldZoom);
            centreY = 224.0f - (224.0f - centreY) * (zoom / oldZoom);
        }
        constrainCursor = true;
    }
    float screen[2];
    if (constrainCursor) {
        ProjectMapCursor(cursorX, cursorY, screen);
        while (screen[0] > 576.0f) {
            cursorX -= 1.0f;
            ProjectMapCursor(cursorX, cursorY, screen);
        }
        while (screen[0] < 64.0f) {
            cursorX += 1.0f;
            ProjectMapCursor(cursorX, cursorY, screen);
        }
        while (screen[1] < 44.0f) {
            cursorY -= 1.0f;
            ProjectMapCursor(cursorX, cursorY, screen);
        }
        while (screen[1] > 364.0f) {
            cursorY += 1.0f;
            ProjectMapCursor(cursorX, cursorY, screen);
        }
    }
    if (tick && zoomOut) {
        if (zoom <= 300.0f) {
            zoom = 300.0f;
        } else {
            const float oldZoom = zoom;
            zoom -= gMouseCur[4] ? 28.0f : 7.0f;
            centreX = 320.0f - (320.0f - centreX) * (zoom / oldZoom);
            centreY = 224.0f - (224.0f - centreY) * (zoom / oldZoom);
        }
    }

    ProjectMapCursor(cursorX, cursorY, screen);
    int horizontal = gKeyCur_c00530w[0x22c / 2] ? 128 : gKeyCur_c00530w[0x22a / 2] ? -128
                                                                                   : 0;
    int vertical = gKeyCur_c00530w[0x228 / 2] ? 128 : gKeyCur_c00530w[0x226 / 2] ? -128
                                                                                 : 0;
    if (PW(pad, 0)) horizontal = PW(pad, 0);
    if (PW(pad, 2)) vertical = PW(pad, 2);
    if (PW(pad, 0x10)) vertical = (int)(PW(pad, 0x10) * -0.5f);
    if (PW(pad, 0x12)) vertical = (int)(PW(pad, 0x12) * 0.5f);
    if (PW(pad, 0x14)) horizontal = (int)(PW(pad, 0x14) * -0.5f);
    if (PW(pad, 0x16)) horizontal = (int)(PW(pad, 0x16) * 0.5f);

    int speed = (*(unsigned char*)&this->pad_b3[1]) ? 50 : 2;
    bool canPan = !(*(unsigned char*)&this->pad_b3[1]);
    const int mouseX = (*(int*)&this->pad_b3[5]), mouseY = (*(int*)&this->pad_b3[9]);
    if ((*(unsigned char*)&this->pad_b3[1]) && mouseX > Func_587040(60.0f) && mouseX < Func_587040(580.0f) &&
        mouseY > Func_587080(40.0f) && mouseY < Func_587080(368.0f)) {
        if (gMouseCur[0]) {
            canPan = true;
            if (mouseX != gScreenW_ca3db0_587 / 2)
                horizontal = (int)(mouseX - Func_587040(320.0f));
            if (mouseY != gScreenH / 2)
                vertical = (int)(mouseY - Func_587080(224.0f));
        } else {
            while (mouseX < Func_587040(screen[0]) && screen[0] > 64.0f) {
                cursorX -= 14.0f;
                ProjectMapCursor(cursorX, cursorY, screen);
            }
            while (mouseX > Func_587040(screen[0]) && screen[0] < 576.0f) {
                cursorX += 14.0f;
                ProjectMapCursor(cursorX, cursorY, screen);
            }
            while (mouseY < Func_587080(screen[1]) && screen[1] > 44.0f) {
                cursorY += 14.0f;
                ProjectMapCursor(cursorX, cursorY, screen);
            }
            while (mouseY > Func_587080(screen[1]) && screen[1] < 364.0f) {
                cursorY -= 14.0f;
                ProjectMapCursor(cursorX, cursorY, screen);
            }
            horizontal = vertical = 0;
        }
    }

    if (horizontal > 0) {
        if (canPan && centreX + zoom >= 580.0f && screen[0] >= 320.0f) {
            if (tick) centreX -= horizontal * (7.0f / 128.0f);
            ProjectMapCursor(cursorX, cursorY, screen);
            while (centreX + zoom > 580.0f && screen[0] < 320.0f) {
                cursorX += 1.0f;
                ProjectMapCursor(cursorX, cursorY, screen);
            }
        } else if (tick && screen[0] < 576.0f) cursorX += horizontal * (speed * 7.0f / 128.0f);
    } else if (horizontal < 0) {
        if (canPan && centreX - zoom < 60.0f && screen[0] <= 320.0f) {
            if (tick) centreX -= horizontal * (7.0f / 128.0f);
            ProjectMapCursor(cursorX, cursorY, screen);
            while (centreX - zoom < 60.0f && screen[0] > 320.0f) {
                cursorX -= 1.0f;
                ProjectMapCursor(cursorX, cursorY, screen);
            }
        } else if (tick && screen[0] > 64.0f) cursorX += horizontal * (speed * 7.0f / 128.0f);
    }
    if (vertical > 0) {
        if (canPan && centreY + zoom >= 368.0f && screen[1] >= 224.0f) {
            if (tick) centreY -= vertical * (7.0f / 128.0f);
            ProjectMapCursor(cursorX, cursorY, screen);
            while (centreY + zoom > 368.0f && screen[1] < 224.0f) {
                cursorY -= 1.0f;
                ProjectMapCursor(cursorX, cursorY, screen);
            }
        } else if (tick && screen[1] < 364.0f) cursorY -= vertical * (speed * 7.0f / 128.0f);
    } else if (vertical < 0) {
        if (canPan && centreY - zoom < 40.0f && screen[1] <= 224.0f) {
            if (tick) centreY -= vertical * (7.0f / 128.0f);
            ProjectMapCursor(cursorX, cursorY, screen);
            while (centreY - zoom < 40.0f && screen[1] > 224.0f) {
                cursorY += 1.0f;
                ProjectMapCursor(cursorX, cursorY, screen);
            }
        } else if (tick && screen[1] > 44.0f) cursorY -= vertical * (speed * 7.0f / 128.0f);
    }

    if (centreX - zoom > 60.0f) centreX = 60.0f + zoom;
    if (centreX + zoom < 580.0f) centreX = 580.0f - zoom;
    if (centreY - zoom > 40.0f) centreY = 40.0f + zoom;
    if (centreY + zoom < 368.0f) centreY = 368.0f - zoom;
    if (cursorX > 3000.0f) cursorX = 3000.0f;
    if (cursorX < -3000.0f) cursorX = -3000.0f;
    if (cursorY > 3000.0f) cursorY = 3000.0f;
    if (cursorY < -3000.0f) cursorY = -3000.0f;

    if (KEYJUST(0xb0) || KEYJUST(0xf0))
        (*(unsigned char*)&this->field_4a) = !(*(unsigned char*)&this->field_4a);
    if (tick)
        gMapLastInput = now;
    gMapDrawing = 0;
}

static bool IsSliderAction_593ec0(unsigned char a) {
    return a == 0x15 || a == 0x1b || a == 0x1c || a == 0x1d || a == 0x3d || a == 0x3e;
}
int* Func_551ef0(int* key); // 0x551ef0: keyboard key pressed now
CPad* GetPad_592560(int i); // 0x550530
// joystick button pressed
struct CControls_592560 {
    int Func_53b320();  // 0x53b320
    void Func_541470(); // 0x541470
};
extern CControls_592560 gControls_592560; // 0xbfd4e0
extern char g_bfd70c;                     // 0xbfd70c
void SetMipmapping(int on);               // 0x827d70 (RenderWare video, see 0x2b)
unsigned MaxMultisampleLevel_82cd30();    // 0x82cd30
void SetMultisampleLevel_82d2e0(int i);   // 0x82d2e0
void Func_743af0();                       // 0x743af0: apply the video mode
// settings actions of the selected entry (enter, or left/right with lr = +-1); false = not a setting
// 0x590b70
bool CClass_c33938::Func_590b70(char lr, char enter) {
    int page = (signed char)(*(unsigned char*)&this->pad_158[1]) * 0xe2;
    switch (gMenuPages_940a32[(*(int*)&this->pad_53[1]) * 0x12 + page]) {
        case 6:
            this->field_1ae7 = 1;
            return true;
        case 7:
            Func_587310((*(unsigned char*)&this->field_cc) == 1 ? 0x28 : 0x27);
            return true;
        case 8:
        case 9:
            (*(unsigned char*)&this->pad_b3[0]) = gMenuPages_940a32[(*(int*)&this->pad_53[1]) * 0x12 + page] == 9;
            Func_587310(0x26);
            (*(int*)&this->pad_8d[3]) = 0;
            return true;
        default:
            return false;
        case 0x18:
            (*(unsigned char*)&this->field_4c) = !(*(unsigned char*)&this->field_4c);
            Func_590490();
            return true;
        case 0x22:
            if (++this->field_24 > 2)
                this->field_24 = 0;
            Func_590490();
            return true;
        case 0x25:
        case 0x26:
        case 0x27:
        case 0x28:
        case 0x29: {
            unsigned char v = gMenuPages_940a32[(*(int*)&this->pad_53[1]) * 0x12 + page] - 0x25;
            if ((*(unsigned char*)&this->field_84) == v)
                return true;
            (*(unsigned char*)&this->field_84) = v;
            (*(unsigned char*)&this->field_e7) = 1;
            Func_586e80(0);
            Func_590490();
            return true;
        }
        case 0x2a: {
            int q = gFx_b125e0.GetFxQuality();
            if (q >= 0 && q <= 3)
                gObj_b125e0.Func_4a4fe0(q == 3 ? 0 : q + 1);
            Func_590490();
            return true;
        }
        case 0x2b:
            if (!(*(unsigned char*)&this->pad_e5[0]))
                return true;
            (*(unsigned char*)&this->field_c0) = !(*(unsigned char*)&this->field_c0);
            SetMipmapping((*(unsigned char*)&this->field_c0));
            Func_590490();
            return true;
        case 0x2c:
            if (!enter) {
                if (lr < 1) {
                    if (--this->field_c8 < 1)
                        this->field_c8 = MaxMultisampleLevel_82cd30() > 4 ? 4 : MaxMultisampleLevel_82cd30();
                } else if (++this->field_c8 > 4 || MaxMultisampleLevel_82cd30() < (unsigned)this->field_c8)
                    this->field_c8 = 1;
            } else if (this->field_c8 != this->field_c4) {
                this->field_c4 = this->field_c8;
                SetMultisampleLevel_82d2e0(this->field_c8);
                Func_779cc0((void*)this->field_d0);
                Func_590490();
            }
            return true;
        case 0x2d:
            (*(unsigned char*)&this->pad_1b0c[4]) = 1;
            this->field_1b08 = (*(int*)&this->pad_53[1]);
            (*(short*)&this->field_1b04) = 0x101;
            (*(int*)&this->pad_e8[4]) = (intptr_t)this + 0x38;
            return true;
        case 0x2e:
            gField_c33931 = !gField_c33931;
            Func_590490();
            return true;
        case 0x2f:
        case 0x30:
        case 0x31:
        case 0x32:
        case 0x33:
        case 0x34: {
            int o = 0xad + gMenuPages_940a32[(*(int*)&this->pad_53[1]) * 0x12 + page] - 0x2f;
            MB(o) = !MB(o);
            Func_590490();
            return true;
        }
        case 0x35:
            Func_587310(0x2b);
            return true;
        case 0x36:
            (*(unsigned char*)&this->pad_28[10]) = 1;
            return true;
        case 0x37:
            Func_587310(-2);
            return true;
        case 0x38:
            if (!enter) {
                int count = NumVideoModes();
                if (count <= 0)
                    return true;
                char** modes = GetVideoModeNames();
                if (!modes)
                    return true;

                // Wrap before indexing. The original scans past the end before wrapping.
                int mode = this->field_d4;
                for (int i = 0; i < count; ++i) {
                    if (lr < 1)
                        mode = mode <= 0 || mode >= count ? count - 1 : mode - 1;
                    else
                        mode = mode < 0 || mode >= count - 1 ? 0 : mode + 1;
                    if (modes[mode]) {
                        this->field_d4 = mode;
                        break;
                    }
                }
            } else if (this->field_d4 != this->field_d0) {
                this->field_d0 = this->field_d4;
                Func_779cc0((void*)this->field_d4);
                Func_590350();
                (*(unsigned char*)&this->pad_b3[1]) = 1;
                (*(int*)&this->pad_53[1]) = 5;
                Func_590490();
                Func_743af0();
            }
            return true;
        case 0x39: {
            unsigned char target = gMenuPages_940a32[page + 0x2e];
            Func_587770(target);
            if (target == 0x1b) {
                SetMultisampleLevel_82d2e0(this->field_c4);
                Func_779cc0((void*)this->field_d0);
            } else if (target == 0x24)
                gControls_592560.Func_541470();
            Func_590490();
            Func_587310(gMenuPages_940a32[(signed char)(*(unsigned char*)&this->pad_158[1]) * 0xe2 + 0x2e]);
            this->field_1b14 = 2;
            this->field_1ae8 = 300;
            return true;
        }
        case 0x3a:
            if ((*(unsigned char*)&this->field_cc) == 1) {
                (*(unsigned char*)&this->field_cc) = 0;
                g_bfc063 = 1;
            } else {
                (*(unsigned char*)&this->field_cc) = 1;
                g_bfc063 = 0;
            }
            Func_590490();
            return true;
        case 0x3b:
            if (!(*(unsigned char*)&this->field_cc)) {
                g_cb92d2 = !g_cb92d2;
                Func_590490();
            }
            return true;
        case 0x3c:
            if (!(*(unsigned char*)&this->field_cc)) {
                g_cb92d3 = !g_cb92d3;
                Func_590490();
            }
            return true;
        case 0x3f:
            (*(unsigned char*)&this->field_ac) += lr;
            if ((signed char)(*(unsigned char*)&this->field_ac) < 0)
                (*(unsigned char*)&this->field_ac) = 2;
            if ((signed char)(*(unsigned char*)&this->field_ac) > 2)
                (*(unsigned char*)&this->field_ac) = 0;
            Func_590490();
            return true;
        case 0x40:
            (*(unsigned char*)&this->field_c1) = !(*(unsigned char*)&this->field_c1);
            Func_590490();
            return true;
        case 0x41:
            (*(unsigned char*)&this->field_e4) = !(*(unsigned char*)&this->field_e4);
            Func_590490();
            return true;
    }
}

int FileGetSize(FILE* f); // 0x548980
// "New game": reads MPACK\MPACKn\MPACK.DAT (25 slots, "#id#name#") into the pack list at +0x15d;
// with packs, page 7 (choose), else the confirm page 6
// 0x5913b0
void CClass_c33938::Func_5913b0() {
    char buf[256];
    char any = 0;
    for (int i = 0; i < 0x19; i++)
        MB(0x15d + i * 0x105) = 0;
    unsigned char n = 0;
    for (int i = 0; i < 0x19; i++) {
        SetUserFilesWorkDir();
        sprintf(g_bfe9b0, "MPACK//MPACK%d//MPACK.DAT", i);
        FILE* f = FileOpen(g_bfe9b0, "rb");
        if ((intptr_t)f <= 0)
            continue;
        any = 1;
        int size = FileGetSize(f);
        unsigned char len = 0;
        char id = 1;
        for (unsigned char k = 0; k < size; k++) {
            char c;
            FileRead(f, &c, 1);
            if (c == '#') {
                if (len) {
                    buf[len] = 0;
                    if (!id) {
                        strcpy((char*)this + n * 0x105 + 0x15e, buf);
                        n++;
                        id = 1;
                    } else {
                        MB(n * 0x105 + 0x15d) = (unsigned char)atoi(buf);
                        id = 0;
                    }
                    len = 0;
                }
            } else if (c != '\n' && c != '\r')
                buf[len++] = c;
        }
        FileClose(f);
    }
    if (any) {
        Func_587310(7);
        return;
    }
    Func_587310(6);
    strncpy((char*)gMenuPages_940a32 + 1 + (signed char)(*(unsigned char*)&this->pad_158[1]) * 0xe2, g_bffbe0 ? "FESZ_MR" : "FESZ_QR", 8);
}

int Func_637a10(int event, int param); // 0x637a10

// Saves settings and posts the quit event after the confirmation screen.
// 0x5916e0
void CClass_c33938::Func_5916e0() {
    CRect screen;
    screen.left = 0.0f;
    screen.top = 0.0f;
    (*(unsigned char*)&this->pad_b3[1]) = 0;
    screen.right = (float)gScreenW_ca3db0_587;
    screen.bottom = (float)gScreenH;
    DrawRect(screen, CRGBA_72f340(0, 0, 0, 255));
    Func_590490();
    Func_637a10(0x1e, 0);
}

extern unsigned gBindingPromptTime_c35490; // 0xc35490
extern bool gBindingPromptVisible_c3548d;  // 0xc3548d

// 0x591750
void CClass_c33938::Func_591750(int y) {
    int rows = 0;
    int spacing = 0;
    if ((*(unsigned char*)&this->pad_b3[0]) == 0) {
        rows = (*(unsigned char*)&this->field_cc) == 0 ? 22 : 16;
        spacing = (*(unsigned char*)&this->field_cc) == 0 ? 15 : 11;
    } else if ((*(unsigned char*)&this->pad_b3[0]) == 1) {
        rows = 25;
        spacing = 13;
    }

    int x = (int)Func_587040(240.0f);
    for (int action = 0; action < rows; ++action) {
        x = (int)Func_587040(240.0f);
        for (int rank = 1; rank <= 4; ++rank) {
            const char* label = gObj_bfd4e0.BindingLabel(action, rank);
            if (label) {
                PrintString((float)x, Func_587080((float)y), label);
                x += (int)Func_587040(75.0f);
            }
        }
        if (action == (*(int*)&this->pad_53[1]) && this->field_1b05) {
            if (gTime2_c0fd78 - gBindingPromptTime_c35490 > 150) {
                gBindingPromptVisible_c3548d = !gBindingPromptVisible_c3548d;
                gBindingPromptTime_c35490 = gTime2_c0fd78;
            }
            if (gBindingPromptVisible_c3548d) {
                FontSetColor(CRGBA_72f340(0, 0, 0, 255));
                PrintString((float)x, (float)y, gText_949960.Get("FEC_QUE"));
                FontSetColor(CRGBA_72f340(0x4a, 0x5a, 0x6b, 255));
            }
        }
        y += spacing;
    }
    if (this->field_1ae4) {
        const char* note = gObj_bfd4e0.BindingNote((*(int*)&this->pad_53[1]));
        if (note) {
            FontSetColor(CRGBA_72f340(200, 50, 50, 255));
            PrintString((float)x, Func_587080((float)(y + 10)), note);
        }
    }
}

// 0x591980
void CClass_c33938::Func_591980(int kind) {
    int action = this->field_1b08;
    bool cancel = false;
    bool reserved = false;
    int key = 0;
    int slot = kind;
    this->field_1ae4 = 0;
    if (kind == 0) {
        key = *(int*)(*(int*)&this->pad_e8[4]);
        switch (key) {
            case 1000:
                cancel = true;
                break;
            case 0:
            case 0x3e9:
            case 0x3ea:
            case 0x3eb:
            case 0x3f1:
            case 0x408:
            case 0x41c:
            case 0x41d:
            case 0x41e:
                reserved = true;
                break;
            default:
                int existing = gObj_bfd4e0.BindingKey(action, 0);
                slot = existing != 0x420 && existing != key;
        }
    } else if (kind == 2) {
        key = this->field_1adc;
    } else if (kind == 3) {
        key = this->field_1ae0;
        this->field_1ae4 = gObj_bfd4e0.IsPadBindingReserved(action) != 0;
    }
    gAudio_93c998_593.ReportFrontendAudioEvent(cancel || reserved ? 4 : 1, 0.0f, 1.0f);
    if (reserved || this->field_1ae4)
        return;
    if (!cancel && (*(unsigned char*)&this->pad_1b06[1])) {
        for (int i = 0; i < 4; ++i)
            gObj_bfd4e0.Func_53e3c0(action, i);
        (*(unsigned char*)&this->pad_1b06[1]) = 0;
    }
    if (!cancel) {
        gObj_bfd4e0.Func_53e3c0(action, slot);
        if (kind == 0) {
            gObj_bfd4e0.RemoveBindingConflicts(action, key, 0);
            gObj_bfd4e0.RemoveBindingConflicts(action, key, 1);
        } else {
            gObj_bfd4e0.RemoveBindingConflicts(action, key, slot);
        }
        gObj_bfd4e0.Func_53eaf0(action, key, slot);
    }
    (*(unsigned char*)&this->pad_1b06[1]) = 0;
    (*(int*)&this->pad_e8[4]) = 0;
    (*(int*)&this->pad_28[16]) = -1;
    (*(short*)&this->field_1b04) = 0;
    if (!cancel)
        Func_590490();
}

extern unsigned gHelpTextFadeTime_c35494;                           // 0xc35494
void PrintStringFromBottom_738290(float x, float y, const char* s); // 0x738290

// Draws an explicit help label or the context-sensitive help text at the bottom of the page.
// 0x5920a0
void CClass_c33938::Func_5920a0(const char* key) {
    int alpha = 0xff;
    FontSetScale(Func_587040(0.4f), Func_587080((signed char)(*(unsigned char*)&this->pad_158[1]) == 5 ? 0.5f : 0.6f));
    Font_736d30(2);
    Font_736ef0(2);
    Font_736e60(0);

    float bottomMargin = 10.0f;
    if (!key) {
        if (this->field_1b14 != 0 && this->field_1b14 != 1) {
            if (gTime2_c0fd78 - gHelpTextFadeTime_c35494 > 10) {
                this->field_1ae8 -= 2;
                gHelpTextFadeTime_c35494 = gTime2_c0fd78;
            }
            if (this->field_1ae8 < 1) {
                this->field_1b14 = 0;
                this->field_1ae8 = 300;
            }
            if (this->field_1ae8 < alpha)
                alpha = this->field_1ae8;
        }
        switch (this->field_1b14) {
            case 1: key = "FET_APP"; break;
            case 2: key = "FET_HRD"; break;
            case 3: key = "FET_RSO"; break;
            case 4: key = "FEA_SCF"; break;
            case 5: key = "FEA_SCS"; break;
            case 6: key = "FET_STS"; break;
            default:
                switch (gMenuPages_940a32[(signed char)(*(unsigned char*)&this->pad_158[1]) * 0xe2 + (*(int*)&this->pad_53[1]) * 0x12]) {
                    case 2: key = "FEH_BPO"; break;
                    case 5:
                    case 7:
                    case 8:
                    case 9: key = "FEH_JMP"; break;
                    case 6: key = "FEH_SNC"; break;
                    case 0x38: key = "FET_MIG"; break;
                    default:
                        key = (signed char)(*(unsigned char*)&this->pad_158[1]) == 0 ? "FEH_SSA" : "FET_MIG";
                        if ((signed char)(*(unsigned char*)&this->pad_158[1]) == 5)
                            bottomMargin = 2.0f;
                        break;
                }
                break;
        }
    }

    FontSetColor(CRGBA_72f340(0xff, 0xff, 0xff, (unsigned char)alpha));
    const char* text = gText_949960.Get(key);
    float y = (float)gScreenH - Func_587080(bottomMargin);
    PrintStringFromBottom_738290(Func_587040(610.0f), y, text);
}

// 0x592560
bool CClass_c33938::Func_592560() {
    if (this->field_1b05) {
        if (this->field_1b04)
            this->field_1b04 = 0;
        else {
            (*(int*)&this->pad_e8[4]) = (intptr_t)Func_551ef0((int*)(*(int*)&this->pad_e8[4]));
            this->field_1adc = 0;
            this->field_1ae0 = 0;
            GetPad_592560(0);
            if (gMouseCur[0] && !gMouseOld[0])
                this->field_1adc = 1;
            else if (GetPad_592560(0), gMouseCur[1] && !gMouseOld[1])
                this->field_1adc = 3;
            else if (GetPad_592560(0), gMouseCur[2] && !gMouseOld[2])
                this->field_1adc = 2;
            else if (GetPad_592560(0)->Func_590230())
                this->field_1adc = 4;
            else if (GetPad_592560(0)->Func_590250())
                this->field_1adc = 5;
            else if (GetPad_592560(0)->Func_590270())
                this->field_1adc = 6;
            else if (GetPad_592560(0)->Func_590290())
                this->field_1adc = 7;
            int joy = gControls_592560.Func_53b320();
            this->field_1ae0 = joy;
            if (g_bfd70c && joy == 0xc) {
                (*(int*)&this->pad_e8[4]) = 0;
                (*(int*)&this->pad_28[16]) = -1;
                (*(short*)&this->field_1b04) = 0;
                return false;
            }
            int kind = 3;
            if (!joy)
                kind = (intptr_t)this; // the original reads an uninitialised local here (it holds `this`)
            if (this->field_1adc)
                kind = 2;
            if (*(int*)(*(int*)&this->pad_e8[4]) != 0x420)
                kind = 0;
            if (!(*(unsigned char*)&this->pad_1b0c[4])) {
                (*(int*)&this->pad_e8[4]) = 0;
                (*(int*)&this->pad_28[16]) = -1;
                (*(short*)&this->field_1b04) = 0;
            } else if ((*(unsigned char*)&this->pad_1b06[0])) {
                gAudio_93c998_593.ReportFrontendAudioEvent(1, 0.0f, 1.0f);
                (*(unsigned char*)&this->pad_1b0c[4]) = 0;
                (*(short*)&this->pad_1b06) = 0x100;
            } else {
                if (*(int*)(*(int*)&this->pad_e8[4]) != 0x420 || this->field_1adc || joy)
                    Func_591980(kind);
                (*(unsigned char*)&this->pad_1b0c[5]) = 1;
            }
        }
    }
    return (*(int*)&this->pad_e8[0]) || (*(int*)&this->pad_e8[4]);
}

extern const int gFootBindingLabels_8b0318[];    // 0x8b0318
extern const int gVehicleBindingLabels_8b0388[]; // 0x8b0388
extern unsigned gControlsBlinkTime_c3549c;       // 0xc3549c
extern bool gControlsBlink_c35498;               // 0xc35498

// The menu's row labels use a separate order from the binding manager's actions.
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

// Draws the bindings, selection highlight and rebind prompt for the current control page.
// 0x592790
void CClass_c33938::Func_592790(unsigned short top, bool measureOnly) {
    bool vehicle = (*(unsigned char*)&this->pad_b3[0]) == 1;
    bool pad = (*(unsigned char*)&this->field_cc) != 0;
    int rows = vehicle ? 25 : pad ? 16
                                  : 22;
    int spacing = vehicle ? 13 : pad ? 11
                                     : 15;
    const int* labels = vehicle ? gVehicleBindingLabels_8b0388 : gFootBindingLabels_8b0318;
    for (int row = 0; row < rows; ++row) {
        int action = BindingActionForRow(labels[row], vehicle, pad);
        bool selected = (*(int*)&this->pad_8d[3]) == row;
        float y = (float)(int)Func_587080((float)(top + row * spacing));
        int x = (int)Func_587040(270.0f);
        FontSetColor(CRGBA_72f340(255, 255, 255, 255));
        if (selected && !measureOnly) {
            float highlightTop = Func_587080((float)(top + row * spacing + 1));
            float bottom = Func_587080((float)(top + row * spacing + 11));
            CRect highlight = {Func_587040(260.0f), bottom, gScreenW_ca3db0_587 - Func_587040(20.0f), highlightTop};
            DrawRect(highlight, CRGBA_72f340(0xac, 0xcb, 0xf1, 255));
        }
        Font_736ef0(1);
        FontSetScale(Func_587040(0.3f), Func_587080(0.6f));
        Font_736d30(1);
        Font_736d70(gScreenW_ca3db0_587 + Func_587040(100.0f));

        if (action < 0) {
            if (selected)
                Func_5920a0("FET_EIG");
            continue;
        }
        int count = 0;
        if (!selected || !(*(unsigned char*)&this->pad_1b06[1])) {
            for (int rank = 1; rank <= 4; ++rank) {
                const char* label = gObj_bfd4e0.BindingLabel(action, rank);
                if (label) {
                    if (!measureOnly)
                        PrintString((float)x, y, label);
                    x = (int)(x + Func_587040(75.0f));
                    ++count;
                }
            }
        }
        if (!count) {
            this->field_1ae5 = 0;
            if ((!selected || !this->field_1b05) && !measureOnly) {
                FontSetColor(CRGBA_72f340(200, 50, 50, 255));
                PrintString((float)x, y, gText_949960.Get("FEC_UNB"));
            }
        }
        if (!selected)
            continue;
        this->field_1b08 = action;
        if (!this->field_1b05) {
            Func_5920a0("FET_CIG");
            (*(unsigned char*)&this->pad_1b0c[4]) = 0;
            (*(unsigned char*)&this->pad_1b06[0]) = 0;
            continue;
        }
        if (gTime2_c0fd78 - gControlsBlinkTime_c3549c > 150) {
            gControlsBlink_c35498 = !gControlsBlink_c35498;
            gControlsBlinkTime_c3549c = gTime2_c0fd78;
        }
        if (gControlsBlink_c35498 && !measureOnly) {
            FontSetColor(CRGBA_72f340(0, 0, 0, 255));
            PrintString((float)x, y, gText_949960.Get("FEC_QUE"));
        }
        Func_5920a0((*(unsigned char*)&this->pad_1b06[0]) ? "FET_CIG" : "FET_RIG");
        (*(unsigned char*)&this->pad_1b0c[4]) = 1;
    }
}

extern unsigned gBindingRepeatTime_c354a0; // 0xc354a0

// 0x592ff0
void CClass_c33938::Func_592ff0(char* enter, char* back) {
    if (this->field_1b05)
        return;
    int rows = (*(unsigned char*)&this->pad_b3[0]) ? 25 : (*(unsigned char*)&this->field_cc) ? 16
                                                                                             : 22;
    CPad_5874d0* pad = GetPad_5874d0(0);
    if (((KEYJUST(0x23c) || KEYJUST(0x25a)) && (signed char)(*(unsigned char*)&this->pad_28[8]) < 0) || PADJUST(pad, 0x20)) {
        (*(unsigned char*)&this->pad_b3[1]) = 0;
        *enter = 1;
    }
    if (KEYJUST(0x254) && !(*(unsigned char*)&this->pad_1b0c[5])) {
        this->field_1afc = 0x10;
        (*(short*)&this->field_1b04) = 0x101;
        (*(unsigned char*)&this->pad_1b06[0]) = 1;
        (*(int*)&this->pad_e8[4]) = (intptr_t)this + 0x38;
    } else {
        (*(unsigned char*)&this->pad_1b0c[5]) = 0;
    }
    if (gTime2_c0fd78 - gBindingRepeatTime_c354a0 > 200) {
        this->field_1aec = 0;
        (*(unsigned char*)&this->pad_1af0[0]) = 0;
        gBindingRepeatTime_c354a0 = gTime2_c0fd78;
    }
    bool up = gKeyCur_c00530w[0x226 / 2] || pad->Func_551380() || PADJUST(pad, 0x10);
    bool down = gKeyCur_c00530w[0x228 / 2] || pad->Func_5513b0() || PADJUST(pad, 0x12);
    bool wheelUp = gMouseCur[3] && !gMouseOld[3];
    bool wheelDown = gMouseCur[4] && !gMouseOld[4];
    if (up || wheelUp) {
        (*(unsigned char*)&this->pad_b3[1]) = !up;
        if (!MB(0x1aee)) {
            MB(0x1aee) = 1;
            gBindingRepeatTime_c354a0 = gTime2_c0fd78;
            (*(int*)&this->pad_8d[3]) = (*(int*)&this->pad_8d[3]) == 0 ? rows - 1 : (*(int*)&this->pad_8d[3]) - 1;
        }
    } else {
        MB(0x1aee) = 0;
    }
    if (down || wheelDown) {
        (*(unsigned char*)&this->pad_b3[1]) = !down;
        if (!MB(0x1aef)) {
            MB(0x1aef) = 1;
            gBindingRepeatTime_c354a0 = gTime2_c0fd78;
            (*(int*)&this->pad_8d[3]) = (*(int*)&this->pad_8d[3]) == rows - 1 ? 0 : (*(int*)&this->pad_8d[3]) + 1;
        }
    } else {
        MB(0x1aef) = 0;
    }
    if (KEYJUST(0x218) || PADJUST(pad, 0x1e) || PADJUST(pad, 0x22)) {
        (*(unsigned char*)&this->pad_b3[1]) = 0;
        *back = 1;
    }
    if (gMouseCur[0] && !gMouseOld[0]) {
        if (this->field_1afc == 3)
            *back = 1;
        else if (this->field_1afc == 4) {
            gAudio_93c998_593.ReportFrontendAudioEvent(1, 0.0f, 1.0f);
            this->field_1afc = 5;
        }
    }
    if (*back) {
        if (!this->field_1ae5) {
            this->field_1ae6 = 3;
        } else {
            (*(unsigned char*)&this->pad_b3[0]) = !(*(unsigned char*)&this->pad_b3[0]);
            Func_592790(69, true);
            if (!this->field_1ae5)
                this->field_1ae6 = (*(unsigned char*)&this->pad_b3[0]) ? 2 : 1;
        }
    }
}

// 0x5933b0
void CClass_c33938::Func_5933b0() {
    const bool vehicle = (*(unsigned char*)&this->pad_b3[0]) == 1;
    const bool pad = (*(unsigned char*)&this->field_cc) != 0;
    const char* labels[] = {
        "FEC_FIR", "FEC_FIA", "FEC_NWE", "FEC_PWE",
        vehicle ? "FEC_ACC" : "FEC_FOR", vehicle ? "FEC_BRA" : "FEC_BAC",
        "FEC_LEF", "FEC_RIG", "FEC_PLU", "FEC_PLD", vehicle ? "FEC_TSK" : "FEC_COY",
        "FEC_CON", "FEC_GPF", "FEC_GPB", "FEC_ZIN", "FEC_ZOT", "FEC_EEX", "FEC_RSC",
        "FEC_RSP", "FEC_RTS", "FEC_HRN", "FEC_SUB", "FEC_CMR", "FEC_JMP", "FEC_SPN",
        "FEC_HND", "FEC_TAR", "FEC_CRO", "FEC_ANS", "FEC_PDW", "FEC_TFL", "FEC_TFR",
        "FEC_TFU", "FEC_TFD", "FEC_LBA", "FEC_VML", "FEC_LOL", "FEC_LOR", "FEC_LDU",
        "FEC_LUD", 0, "FEC_CEN"};
    const int* order = vehicle ? gVehicleBindingLabels_8b0388 : gFootBindingLabels_8b0318;
    int rows = vehicle ? 25 : pad ? 16
                                  : 22;
    int spacing = vehicle ? 13 : pad ? 11
                                     : 15;
    int width = gScreenW_ca3db0_587;
    int height = gScreenH;
    Font_736d30(0);
    FontSetScale(Func_587040(0.9f), Func_587080(1.7f));
    Font_736e60(0);
    CRGBA_72f340 colour(0, 0, 0, 0);
    FontSetColor(*gHudColours_c3633c.Get(&colour, 3));
    Font_736ef0(2);
    PrintString(width - Func_587040(48.0f), Func_587080(11.0f),
                gText_949960.Get(pad ? "FET_CCN" : "FET_SCN"));
    Font_736ef0(1);
    PrintString(Func_587040(48.0f), Func_587080(11.0f),
                gText_949960.Get(vehicle ? "FET_CCR" : "FET_CFT"));

    float marginX = Func_587040(20.0f);
    float marginY = Func_587080(50.0f);
    CRect panel = {marginX, height - marginY, width - marginX, marginY};
    DrawRect(panel, CRGBA_72f340(0x31, 0x65, 0x94, 100));
    bool clickedBinding = false;
    for (int row = 0; row < rows; ++row) {
        float y = Func_587080((float)(69 + row * spacing));
        if (!this->field_1b05 && marginX < (*(int*)&this->pad_b3[5]) && (*(int*)&this->pad_b3[5]) < Func_587040(600.0f) && y < (*(int*)&this->pad_b3[9]) && (*(int*)&this->pad_b3[9]) < Func_587080((float)(69 + (row + 1) * spacing))) {
            this->field_1b00 = row;
            if (this->field_1af4 != (*(int*)&this->pad_b3[5]) || this->field_1af8 != (*(int*)&this->pad_b3[9]))
                (*(int*)&this->pad_8d[3]) = row;
            if (this->field_1afc == 5) {
                clickedBinding = true;
                if (row == (*(int*)&this->pad_8d[3])) {
                    (*(short*)&this->field_1b04) = 0x101;
                    (*(int*)&this->pad_e8[4]) = (intptr_t)this + 0x38;
                    clickedBinding = false;
                }
            }
            if (!clickedBinding)
                this->field_1afc = 0x10;
        }
        FontSetColor(CRGBA_72f340(0x4a, 0x5a, 0x6b, 255));
        FontSetScale(Func_587040(0.4f), Func_587080(0.6f));
        Font_736d30(2);
        Font_736d70(width + Func_587040(100.0f));
        PrintString(Func_587040(40.0f), y, gText_949960.Get(labels[order[row]]));
    }

    Func_592790(69, false);
    const char* back = gText_949960.Get("FEDS_TB");
    if (!this->field_1b05) {
        FontSetScale(Func_587040(0.7f), Func_587080(1.0f));
        float right = Func_587040(Func_737a70(back, true, false)) + Func_587040(35.0f);
        int x = (*(int*)&this->pad_b3[5]), y = (*(int*)&this->pad_b3[9]);
        if (Func_587040(15.0f) < x && x < right && height - Func_587080(33.0f) < y && y < height - Func_587080(10.0f))
            this->field_1afc = 3;
        else if (marginX < x && x < Func_587040(600.0f) && Func_587080(48.0f) < y && y < height - Func_587080(33.0f))
            this->field_1afc = 4;
        else
            this->field_1afc = 0x10;
    }
    Font_736d30(2);
    FontSetScale(Func_587040(0.7f), Func_587080(1.0f));
    Font_736ef0(1);
    Font_736e60(0);
    FontSetColor(CRGBA_72f340(0x4a, 0x5a, 0x6b, 255));
    PrintString(Func_587040(33.0f), height - Func_587080(38.0f), back);
}

// menu input: mouse hover over entries, then keys / pad / mouse into the five flags for 0x58f230
// 0x593ec0
void CClass_c33938::Func_593ec0() {
    if (this->field_1ae7 || this->field_1ae6)
        return;
    char goBack = 0, enter = 0, up = 0, down = 0;
    if (!(*(unsigned char*)&this->pad_b3[1]) && this->field_1af4 && this->field_1af8 && (this->field_1af4 != (*(int*)&this->pad_b3[5]) || this->field_1af8 != (*(int*)&this->pad_b3[9])))
        (*(unsigned char*)&this->pad_b3[1]) = 1;
    g_9409d1 = (char)(*(int*)&this->pad_53[1]);
    for (signed char i = 0; i < 12; i++) {
        unsigned char a = PG(i);
        if (!a || a == 1)
            continue;
        Func_737a70(gText_949960.Get((const char*)&PG(i) + 1), true, false);
        short y = *(short*)(&PG(i) + 0xe);
        if (Func_587080((float)y) < (double)(*(int*)&this->pad_b3[9]) && (double)(*(int*)&this->pad_b3[9]) < Func_587080((float)(y + 0x1a))) {
            if (!(g_c354b0 & 1)) {
                g_c354b0 |= 1;
                g_c354ac = (signed char)(*(unsigned char*)&this->pad_158[1]);
            }
            g_9409d0 = (char)this->field_1b00;
            this->field_1b00 = i;
            if (this->field_1af4 && this->field_1af8 && (this->field_1af4 != (*(int*)&this->pad_b3[5]) || this->field_1af8 != (*(int*)&this->pad_b3[9]))) {
                (*(int*)&this->pad_53[1]) = i;
                (*(unsigned char*)&this->pad_b3[1]) = 1;
            }
            unsigned char b = PG(i);
            if (!(b == 0x1b || b == 0x1c || b == 0x1d || b == 0x3d || b == 0x3e))
                this->field_1afc = 2;
            break;
        }
        if ((*(unsigned char*)&this->pad_b3[1])) {
            this->field_1b00 = g_9409d1;
            (*(int*)&this->pad_53[1]) = g_9409d1;
        }
    }
    if ((*(unsigned char*)&this->pad_b3[1]) && g_9409d1 != (*(int*)&this->pad_53[1])) {
        if (PG(*(int*)&this->pad_53[1]) == 1) {
            this->field_1b00++;
            (*(int*)&this->pad_53[1])++;
        }
        gAudio_93c998_593.ReportFrontendAudioEvent(3, 0.0f, 1.0f);
    }
    this->field_1af8 = (*(int*)&this->pad_b3[9]);
    this->field_1af4 = (*(int*)&this->pad_b3[5]);
    (*(int*)&this->pad_b3[5]) = (*(int*)&this->pad_dc[0]);
    (*(int*)&this->pad_b3[9]) = (*(int*)&this->pad_dc[4]);
    if ((*(int*)&this->pad_dc[0]) < 0)
        (*(int*)&this->pad_b3[5]) = 0;
    if (gScreenW_ca3db0 < (*(int*)&this->pad_b3[5]))
        (*(int*)&this->pad_b3[5]) = gScreenW_ca3db0;
    if ((*(int*)&this->pad_dc[4]) < 0)
        (*(int*)&this->pad_b3[9]) = 0;
    if (gScreenH < (*(int*)&this->pad_b3[9]))
        (*(int*)&this->pad_b3[9]) = gScreenH;
    char lr = 0;
    if ((*(unsigned char*)&this->pad_158[1]) == 0x26) {
        if (!this->field_1ae6)
            Func_592ff0(&enter, &goBack);
    } else {
        if (Func_587ad0() > 1) {
            Func_58b040(&up, &down);
            if (Func_587540())
                down = 1, (*(unsigned char*)&this->pad_b3[1]) = 0;
            else if (Func_5874d0())
                up = 1, (*(unsigned char*)&this->pad_b3[1]) = 0;
        }
        if ((*(int*)&this->pad_53[1]) == 0 && (*(unsigned char*)&this->pad_158[1]) == 0x29) {
            GetPad_593ec0(0);
            if ((((!gKeyCur_c00530w[0x23c / 2] && gKeyOld_c002c0w[0x23c / 2]) ||
                  (!gKeyCur_c00530w[0x25a / 2] && gKeyOld_c002c0w[0x25a / 2])) &&
                 (signed char)(*(unsigned char*)&this->pad_28[8]) < 0) ||
                (!PW(GetPad_593ec0(0), 0x20) && PW(GetPad_593ec0(0), 0x50)))
                enter = 1, (*(unsigned char*)&this->pad_b3[1]) = 0;
        } else {
            GetPad_593ec0(0);
            if ((((gKeyCur_c00530w[0x23c / 2] && !gKeyOld_c002c0w[0x23c / 2]) ||
                  (gKeyCur_c00530w[0x25a / 2] && !gKeyOld_c002c0w[0x25a / 2])) &&
                 (signed char)(*(unsigned char*)&this->pad_28[8]) < 0) ||
                (PW(GetPad_593ec0(0), 0x20) && !PW(GetPad_593ec0(0), 0x50)))
                enter = 1, (*(unsigned char*)&this->pad_b3[1]) = 0;
        }
        GetPad_593ec0(0);
        if (!gMouseCur[0] && gMouseOld[0] && this->field_1afc == 2) {
            if ((*(unsigned char*)&this->pad_158[1]) == 5) {
                if (Func_587080(g_flt_8b1340) < (double)(*(int*)&this->pad_b3[9]))
                    enter = 1;
            } else if ((*(unsigned char*)&this->pad_b3[1]))
                enter = 1;
        }
        GetPad_593ec0(0);
        if (gMouseCur[0]) {
            int t = this->field_1afc;
            if (t == 6 || t == 8 || t == 10 || t == 12 || t == 14)
                Func_5870c0(1);
            else if (t == 7 || t == 9 || t == 11 || t == 13 || t == 15)
                Func_5870c0(-1);
        }
        GetPad_593ec0(0);
        bool sound = false;
        if ((gMouseCur[0] && !gMouseOld[0]) ||
            (GetPad_593ec0(0), gKeyCur_c00530w[0x22a / 2] && !gKeyOld_c002c0w[0x22a / 2]) ||
            (GetPad_593ec0(0), gKeyCur_c00530w[0x22c / 2] && !gKeyOld_c002c0w[0x22c / 2]))
            sound = true;
        else {
            CPad_593ec0* p = GetPad_593ec0(0);
            if (PW(p, 0x14) && !PW(p, 0x44))
                sound = true;
            else if (GetPad_593ec0(0)->Func_443d40() || GetPad_593ec0(0)->Func_5513e0() ||
                     GetPad_593ec0(0)->Func_551410() || GetPad_593ec0(0)->Func_590230() ||
                     GetPad_593ec0(0)->Func_590250())
                sound = true;
        }
        if (sound) {
            switch (PG(*(int*)&this->pad_53[1])) {
                case 0x1b:
                case 0x1c:
                case 0x3d:
                case 0x3e:
                    gAudio_93c998_593.ReportFrontendAudioEvent(1, 0.0f, 1.0f);
                    break;
                case 0x1d:
                    gAudio_93c998_593.ReportFrontendAudioEvent(5, 0.0f, 1.0f);
                    break;
            }
        }
        CPad_593ec0* p = GetPad_593ec0(0);
        if (((PW(p, 0x1e) && !PW(p, 0x4e)) ||
             (p = GetPad_593ec0(0), PW(p, 0x22) && !PW(p, 0x52)) ||
             (GetPad_593ec0(0), gKeyCur_c00530w[0x218 / 2] && !gKeyOld_c002c0w[0x218 / 2]))) {
            char pg = (*(unsigned char*)&this->pad_158[1]);
            if (pg != 0x22 && pg != 0x29 && pg != 0x10 && pg != 0x16 && pg != 0x12 && pg != 0x0e && pg != 0x2b) {
                (*(unsigned char*)&this->pad_b3[1]) = 0;
                goBack = 1;
            }
        }
        if (down || up || enter)
            goBack = 0;
    }
    GetPad_593ec0(0);
    bool left = false;
    if (!gKeyCur_c00530w[0x22a / 2]) {
        GetPad_593ec0(0);
        GetPad_593ec0(0);
        if (GetPad_593ec0(0)->Func_550650() < 0 || PW(GetPad_593ec0(0), 0x14))
            left = true;
        else {
            GetPad_593ec0(0);
            if (gKeyCur_c00530w[0x22c / 2] || (GetPad_593ec0(0), GetPad_593ec0(0)->Func_550650() > 0) ||
                PW(GetPad_593ec0(0), 0x16)) {
                if (200 < gTime2_c0fd78 - g_c354a8) {
                    if (IsSliderAction_593ec0(PG(*(int*)&this->pad_53[1])))
                        lr = 1;
                    g_c354a8 = gTime2_c0fd78;
                }
            }
        }
    } else
        left = true;
    if (left && 200 < gTime2_c0fd78 - g_c354a4) {
        if (IsSliderAction_593ec0(PG(*(int*)&this->pad_53[1])))
            lr = -1;
        g_c354a4 = gTime2_c0fd78;
    }
    GetPad_593ec0(0);
    char wheel = 0;
    if (!gMouseCur[3] || gMouseOld[3]) {
        GetPad_593ec0(0);
        if (gMouseCur[4] && !gMouseOld[4] && (*(unsigned char*)&this->pad_158[1]) != 5)
            wheel = -1, lr = -1;
    } else if ((*(unsigned char*)&this->pad_158[1]) != 5)
        wheel = 1, lr = 1;
    if (Func_587620()) {
        (*(unsigned char*)&this->pad_b3[1]) = 0;
        lr = 1;
    } else if (Func_5875b0()) {
        (*(unsigned char*)&this->pad_b3[1]) = 0;
        lr = -1;
    } else if (!lr && !wheel)
        goto done;
    {
        char pg = (*(unsigned char*)&this->pad_158[1]);
        if (pg == 3 || pg == 0x1a || pg == 4 || pg == 0x1b || pg == 0x24 || pg == 0x27) {
            switch (gMenuPages_940a32[(*(int*)&this->pad_53[1]) * 0x12 + pg * 0xe2]) {
                case 2:
                case 5:
                case 7:
                case 8:
                case 9:
                case 0x1b:
                case 0x1c:
                case 0x1d:
                case 0x20:
                case 0x39:
                case 0x3d:
                case 0x3e:
                    break;
                default:
                    gAudio_93c998_593.ReportFrontendAudioEvent(1, 0.0f, 1.0f);
            }
        }
    }
done:
    Func_58f230(down, up, enter, goBack, lr);
}

// Resets the block of globals around 0xc35500 (the same family as 0x594b00) and copies two fields
// of the current player record (+0xe4, +0xbc).
extern CSprite_586ad0 gHudSpritesForShutdown[6]; // 0xc3630c
void RemoveTxdSlot(int slot);                    // 0x766310

// 0x5948b0
void FreeHudSprites_54b() {
    for (int i = 0; i < 6; ++i)
        gHudSpritesForShutdown[i].Delete();
    RemoveTxdSlot(FindTxdSlot("hud"));
}

extern unsigned short gTimerFlash_c354bc[4]; // 0xc354bc

// 0x5948e0
void Func_5948e0() {
    gHudOn = 0x1;
    gB_c35529 = 0x1;
    g_c35a60 = 0;
    gD_c362fc = 0;
    gD_c362f8 = 0;
    g_c35a58 = 0;
    memset(gArr_c355a8, 0, 0x190);
    memset(gArr_c35738, 0, 0x190);
    memset(gArr_c358c8, 0, 0x190);
    g_c35590 = 0.0f;
    gHelpLines = 1.0f;
    g_9409e8 = 200.0f;
    gHelpTime = 0;
    gHelpFade = 0;
    gHelpState = 0;
    gB_c35596 = 0;
    gW_c35598 = 0;
    gW_c35594 = 0x3e8;
    gB_c3552b = 0;
    gD_c35588 = 0;
    gD_c35584 = 0;
    gD_c35574 = 0;
    gVehNameTime = 0;
    gVehNameFade = 0;
    gVehNameState = 0;
    memset(gArr_c36168, 0, 0x190);
    memset(gArr_c35de8, 0, 0x380); // all 7 entries
    gHelpYOff = 150.0f;
    gD_c3550c = 0;
    gF_c354cc = 0.0f;
    g_c35510 = 0.0f;
    g_c35514 = 0.0f;
    gD_c35518 = 0;
    gD_c3551c = 0;
    gD_c35520 = 0;
    gD_c35524 = 0;
    gD_c354bc = 0;
    gD_c354c0 = 0;
    gD_c354c4 = 0;
    gB_c354ba = 0;
    gW_c354b8 = 0;
    gB_c35528 = 0;
    g_c354d3 = 0;
    gB_c354d2 = 0;
    gB_c354bb = 0;
    g_c36304 = 0;
    gW_c354d0 = 0;
    gFlashItem = -1;
    char* rec = gArr_c100d0 + 0x190 * gPlayerIndex;
    g_c354c8 = 0.0f;
    g_c35570 = *(int*)(rec + 0xe4);
    g_c3556c = 0;
    g_c35568 = 0;
    g_c3555c = 0;
    g_c35558 = 0;
    gD_c35550 = 0;
    gD_c3554c = 0;
    gD_c35548 = 0;
    g_c35540 = 0;
    g_c3553c = 0;
    g_c35538 = 0;
    gD_c3552c = 0;
    g_c35564 = 0x5;
    g_c35560 = *(int*)(rec + 0xbc);
    g_c35554 = 0x5;
    gD_c35544 = 0x5;
    g_c35534 = 0x5;
    gD_c35530 = 0x1;
}

// Resets a block of globals; per slot i < 7 with value 0.0 at 0xc3550c, clears its 0x80 bytes
// (slots 1 and 4 kept when keep is set).
// 0x594b00
void Func_594b00(bool keep) {
    g_c35a60 = 0;
    gField_c362fc = 0;
    g_c35a58 = 0;
    memset(gArr_c355a8, 0, 0x190);
    memset(gArr_c35738, 0, 0x190);
    memset(gArr_c358c8, 0, 0x190);
    g_c35590 = 0.0f;
    gHelpLines = 1.0f;
    gHelpTime = 0;
    gHelpFade = 0;
    gHelpState = 0;
    gField_c35596 = 0;
    gField_c35598 = 0;
    gField_c35594 = 1000;
    gField_c3552b = 0;
    gField_c35588 = 0;
    gField_c35574 = 0;
    gVehNameTime = 0;
    gVehNameFade = 0;
    gVehNameState = 0;
    memset(gArr_c36168, 0, 0x190);
    for (int i = 0; i < 7; i++) {
        if (gArr_c3550c[i] == 0.0f && (!keep || (i != 1 && i != 4)))
            memset(gArr_c35de8[i], 0, 0x80);
    }
}

// 0x594c10
char Func_594c10() { return gHelpState != 0; }

extern char gPlayers_c100d0_594[][0x190]; // 0xc100d0 (+0x14f max health)
// a HUD row's y: moved up by `rows` (448-line units) while the player's max health is below 101 (no
// longer health bar row)
// 0x594c20
float Func_594c20(unsigned char player, float y, char rows) {
    float r = y;
    if ((unsigned char)gPlayers_c100d0_594[player][0x14f] < 101.0)
        r = y - SH / 448.0 * rows;
    return r;
}

extern int gCurrArea;    // 0xbffbe4
extern int g_c35a58;     // 0xc35a58
extern int g_c362fc_594; // 0xc362fc
// 0x594c80
void Func_594c80(int v, int force) {
    if ((char)force || (!gCurrArea && !g_c35a58))
        g_c362fc_594 = v;
}

extern char g_c35fe8_594;                                                                         // 0xc35fe8
extern char g_9e3aa4_594;                                                                         // 0x9e3aa4
extern char g_abaa48;                                                                             // 0xabaa48
extern char g_bd6f3d;                                                                             // 0xbd6f3d
extern char gHelpText_c355a8[400];                                                                // 0xc355a8 (shown)
extern char gHelpText_c35738[400];                                                                // 0xc35738
extern char gHelpText_c358c8[400];                                                                // 0xc358c8 (new)
extern int gHelpState;                                                                            // 0xc3559c (permanent)
extern float g_c35590;                                                                            // 0xc35590
extern char g_c3552b_594;                                                                         // 0xc3552b
extern char g_c35596_594;                                                                         // 0xc35596
extern short g_c35598_594;                                                                        // 0xc35598
extern short g_c35594_594;                                                                        // 0xc35594
void GxtStrncpy(char* dst, const char* src, unsigned short n);                                    // 0x6cb690 (copies at most n)
void ExpandKeyTokens(char* s);                                                                    // 0x6cbc50
bool GxtStrncmp(const char* a, const char* b, unsigned short n);                                  // 0x6cb700
void AddToBrief(const char* text, int n1, int n2, int n3, int n4, int n5, int n6, const char* s); // 0x6cb890
// a help box text (not during cutscenes and similar): unless the same permanent text is up, the box
// restarts with it (quick, permanent; optionally also added to the brief list via 0x6cb890)
// 0x594860
int Func_594860(int value) { return (unsigned)value - 10 <= 5; }

// 0x594cb0
void SetHelpMessage(const char* text, char quick, bool permanent, bool addToBrief) {
    if (g_c35fe8_594 || g_9e3aa4_594 || g_abaa48 == 1 || g_bd6f3d)
        return;
    memset(gHelpText_c355a8, 0, 400);
    memset(gHelpText_c35738, 0, 400);
    memset(gHelpText_c358c8, 0, 400);
    GxtStrncpy(gHelpText_c358c8, text, 400);
    ExpandKeyTokens(gHelpText_c358c8);
    if (gHelpState && GxtStrncmp(gHelpText_c358c8, gHelpText_c355a8, 400))
        return;
    memset(gHelpText_c35738, 0, 400);
    if (!text) {
        gHelpText_c358c8[0] = 0;
        gHelpText_c355a8[0] = 0;
    }
    if (permanent) {
        gHelpState = 1;
        GxtStrncpy(gHelpText_c355a8, gHelpText_c358c8, 400);
        GxtStrncpy(gHelpText_c35738, gHelpText_c358c8, 400);
    } else
        gHelpState = 0;
    if (addToBrief)
        AddToBrief(text, -1, -1, -1, -1, -1, -1, 0);
    g_c35590 = 0.0f;
    g_c3552b_594 = permanent;
    g_c35596_594 = quick;
    g_c35598_594 = 0;
    g_c35594_594 = 1000;
}

// 0x595080
void Func_595080(int a0) { g_c35588 = a0; }

extern char gHelpMessage_c36168[401]; // 0xc36168
// 0x595090
void SetHelpMessage_595090(const char* s) {
    unsigned short i = 0;
    if (s) {
        while (i < 400) {
            char c = s[i];
            if (!c)
                break;
            gHelpMessage_c36168[i] = c;
            i++;
        }
    } else {
        gHelpMessage_c36168[0] = 0;
    }
    gHelpMessage_c36168[i] = 0;
}

extern float g_c3550c_595[];      // 0xc3550c (per slot: 0 when free)
extern char g_c35de8_595[][0x80]; // 0xc35de8 (per slot)
extern char g_c35a68_595[];       // 0xc35a68 (parallel to 0xc35de8)
extern char g_c35ce8_595[0x80];   // 0xc35ce8
extern char g_c36068_595[0x80];   // 0xc36068
extern float g_c354c8;            // 0xc354c8
extern short g_c36304;            // 0xc36304
// text into a free slot (5: also 0xc35ce8 / 0xc36068, restarting 0xc354c8 when it changed; other
// slots clear the source's first character)
// 0x5950f0
void SetBigMessage(char* text, unsigned short slot) {
    if (g_c3550c_595[slot] != 0.0f)
        return;
    unsigned short i = 0;
    if (slot == 5) {
        for (; i < 0x80 && text[i]; i++) {
            if (text[i] != g_c35ce8_595[i]) {
                g_c354c8 = 0.0f;
                g_c36304 = 0;
            }
            g_c36068_595[i] = text[i];
            g_c35ce8_595[i] = text[i];
        }
    } else {
        for (; i < 0x80 && text[i]; i++)
            g_c35de8_595[slot][i] = text[i];
        text[0] = 0;
    }
    g_c35de8_595[slot][i] = 0;
    (&g_c35a68_595[0])[slot * 0x80 + i] = 0;
}

// 0x5951b0
void Func_5951b0() {
    g_c35514 = 0.0f;
    g_c35ee8 = 0;
    g_c3550c = 0.0f;
    g_c35de8 = 0;
}

extern char gPlayers_c100d0_595[][0x190]; // 0xc100d0 (+0 ped, +0x14f max health, +0x150 max armour)
extern short gFlashItem;                  // 0xc36300 (the HUD item flashing: 3 armour, 4 health)
extern int gFrameCounter_c0fd40_595;      // 0xc0fd40
struct CRGBAOut_595 {
    unsigned char r, g, b, a;
}; // a colour out-parameter (no ctor)
float GetStatModifier_595(int which); // 0x570260
void DrawBarChart_595(float x, float y, unsigned short width, unsigned char height, float progress, signed char shadow,
                      char showPercent, char border, CRGBA_72f340 color, CRGBA_72f340 bg); // 0x758200
// the armour bar (flashing while it is the flashing HUD item), shown above 1 armour
// 0x5951d0
void Func_5951d0(int player, int x, int y) {
    if ((gFlashItem != 3 || (gFrameCounter_c0fd40_595 & 8)) &&
        *(float*)(*(char**)gPlayers_c100d0_595[player] + 0x548) > 1.0f) {
        CRGBAOut_595 c;
        DrawBarChart_595((float)x, (float)y, (unsigned short)(SW / 640.0 * 62.0), (unsigned char)(SH / 448.0 * 9.0),
                         (float)(*(float*)(*(char**)gPlayers_c100d0_595[player] + 0x548) /
                                 (unsigned char)gPlayers_c100d0_595[player][0x150] * 100.0),
                         0, 0, 1, *gHudColours_c3633c.Get((CRGBA_72f340*)&c, 4), CRGBA_72f340(0, 0, 0, 0));
    }
}

// the health bar: its width grows with the max health stat (stat modifier 10); flashing below 10 health or
// while it is the flashing HUD item
// 0x595410
void Func_595410(int player, int x, int y) {
    unsigned char frame = (unsigned char)gFrameCounter_c0fd40_595;
    if (gFlashItem != 4 || (frame & 8)) {
        if ((short)*(float*)(*(char**)gPlayers_c100d0_595[player] + 0x540) >= 10 || (frame & 8)) {
            CRGBAOut_595 c;
            unsigned short w = (unsigned short)(SW / 640.0 * 109.0 * (unsigned char)gPlayers_c100d0_595[player][0x14f] /
                                                GetStatModifier_595(10));
            float progress = *(float*)(*(char**)gPlayers_c100d0_595[player] + 0x540) * 100.0 /
                             (unsigned char)gPlayers_c100d0_595[player][0x14f];
            DrawBarChart_595(SW / 640.0 * 109.0 - w + x, (float)y, w, (unsigned char)(SH / 448.0 * 9.0), progress, 0, 0,
                             1, *gHudColours_c3633c.Get((CRGBA_72f340*)&c, 0), CRGBA_72f340(0, 0, 0, 0));
        }
    }
}

struct CWeaponSlot_595 {
    int type, state, clip, total;
    char pad_10[0xc];
}; // 0x1c-byte ped weapon slot
#define WSLOT_595(p) ((CWeaponSlot_595*)((p) + 0x5a0) + *(char*)((p) + 0x718))
struct CWeaponInfo;
CWeaponInfo* GetWeaponInfo_595(int type, char skill); // 0x7771e0
int Func_43fa60();                                    // 0x43fa60
extern char g_bfe9b0[];                               // 0xbfe9b0
extern char g_ca7c48_595[];                           // 0xca7c48
// the ammo count under the weapon icon: "total-clip" for weapons with a clip of 2-999 (tenths for the
// flamethrower), else the total; shown below 9999 unless a frenzy (0x43fa60) is on, not for melee, thrown or
// single-shot weapons
// 0x595580
void Func_595580(char* ped, int x, int y, float alpha) {
    int type = WSLOT_595(ped)->type;
    int clipSize = (GetWeaponInfo_595(type, ((CPed*)ped)->GetCurrentWeaponSkill()))->clipSize;
    int total = WSLOT_595(ped)->total;
    if (clipSize >= 2 && clipSize < 1000) {
        if (WSLOT_595(ped)->type == 0x25) {
            int clip = WSLOT_595(ped)->clip;
            int n = (total - clip) / 10;
            sprintf(g_bfe9b0, "%d-%d", n > 9999 ? 9999 : n, clip / 10);
        } else {
            int clip = WSLOT_595(ped)->clip;
            int n = total - clip;
            if (n > 9999)
                n = 9999;
            sprintf(g_bfe9b0, "%d-%d", n, clip);
        }
    } else {
        sprintf(g_bfe9b0, "%d", total);
    }
    GxtStrcpy_735c40(g_bfe9b0, g_ca7c48_595);
    Font_736e90(0, 0);
    FontSetScale(SW / 640.0 * 0.30000001192092896, SH / 448.0 * 0.699999988079071);
    Font_736ef0(0);
    Font_736d80(SW / 640.0 * 640.0);
    Font_736e80(1);
    Font_736e60(1);
    Font_736db0(CRGBA_72f340(0, 0, 0, 0xff));
    Font_736d30(1);
    float left = total - WSLOT_595(ped)->clip;
    if (left <= 9999.0 && left != 9999.0f && !Func_43fa60()) {
        int t = WSLOT_595(ped)->type;
        if (t != 0 && t != 0x28 && (unsigned)(t - 10) > 5 && t != 0x2e && *(int*)GetWeaponInfo_595(t, 1) != 5 &&
            (GetWeaponInfo_595(WSLOT_595(ped)->type, 1))->slot > 1) {
            CRGBAOut_595 c;
            FontSetColor(*gHudColours_c3633c.GetRGB((CRGBA_72f340*)&c, 3, (unsigned char)alpha));
            PrintString((float)x, (float)y, g_ca7c48_595);
        }
    }
    Font_736e60(0);
}

extern char g_abaa48;                   // 0xabaa48
extern char g_d16229;                   // 0xd16229
extern char g_bd6f3e;                   // 0xbd6f3e
extern char g_c33994;                   // 0xc33994
extern char g_bfc485;                   // 0xbfc485
extern char g_c354bb_599;               // 0xc354bb
extern char g_c35de8_599;               // 0xc35de8
extern char g_abb8eb;                   // 0xabb8eb
void Func_596e00();                     // 0x596e00
void Func_5985a0(int a);                // 0x5985a0
void Func_598790();                     // 0x598790
void Func_5998d0();                     // 0x5998d0
void Func_5992a0(int a);                // 0x5992a0
extern const char* g_c362fc_596;        // 0xc362fc: zone name to show (set by 0x594c80)
extern const char* g_c362f8_596;        // 0xc362f8: last one
extern const char* g_c35a64_596;        // 0xc35a64: name being shown
extern int g_c35a58;                    // 0xc35a58: state 0 off, 1 hold, 2 fade in, 3 fade out, 4 fade to next
extern int g_c35a5c_596;                // 0xc35a5c: fade (0..1000)
extern int g_c35a60;                    // 0xc35a60: time shown (ms)
extern char g_abbe24;                   // 0xabbe24
extern char g_abbe20;                   // 0xabbe20
extern int g_9e22a4;                    // 0x9e22a4
extern int gVehNameState;               // 0xc35578
extern float g_c35510;                  // 0xc35510
extern float g_c35514;                  // 0xc35514
extern char g_9e2630;                   // 0x9e2630
extern unsigned char* gCurrentZoneInfo; // 0xc98fd8: zone info, colour at +0xb
extern int gScreenH;                    // 0xca3db4
extern CCamera gCamera_596;             // 0xbfc448
unsigned DrivingStatFrameTime();        // 0x41cbe0: frame time (ms)
void Func_736c90(float a);              // 0x736c90

extern int g_c3395c;                // 0xc3395c: radar mode (1 no frame, 2 off)
extern CSprite_757ee0 g_c36318_596; // 0xc36318: radar disc quarter
extern CSprite_757ee0 g_c3631c_596; // 0xc3631c: plane horizon
void Func_5a3fb0();                 // 0x5a3fb0: radar map
void Func_5a59f0();                 // 0x5a59f0: radar blips
static CVector* EntPos_5966(char* e) {
    return *(char**)(e + 0x14) ? (CVector*)(*(char**)(e + 0x14) + 0x30) : (CVector*)(e + 4);
}
#define VEH_5966 ((char*)Func_560da0(-1, false))
// the radar: map (0x5a3fb0); in a plane (+0x594 4, not model 0x21b) the horizon quad turned by its roll;
// in a plane or heli (or with weapon 0x2e) the altimeter bar (z / 200, above 200 z / 950); the four
// black disc quarters; then the blips (0x5a59f0)
// 0x5966f0
void Func_5966f0() {
    if (g_9e22a4 == 1 || g_9e22a4 == 2 || g_c3395c == 2 || (gFlashItem == 8 && !(gFrameCounter_c0fd40 & 8)))
        return;
    (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(9, 2);
    (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(7, 1);
    Func_5a3fb0();
    if (g_c3395c != 1) {
        if (VEH_5966 && *(int*)(VEH_5966 + 0x594) == 4 && *(short*)(VEH_5966 + 0x22) != 0x21b) {
            float* m1 = *(float**)(VEH_5966 + 0x14);
            float* m2 = *(float**)(VEH_5966 + 0x14);
            float t = (float)atan2(-m2[2], m1[10]);
            float ang = -t;
            ang = (float)(ang - 0.7853981852531433);
            double w = gScreenW_ca3db0_587 / 640.0;
            double rx = w * 94.0 - w * 18.0;
            double cx = w * 50.0 + w * 94.0 * 0.5;
            float fh = (float)gScreenH;
            double h = fh / 448.0;
            double ry = h * 76.0 - h * 18.0;
            double cy = fh - h * 104.0 + h * 76.0 * 0.5;
            float c[4][2];
            for (int i = 0; i < 4; i++) {
                float a = (float)(i * 1.5707963705062866 + ang);
                float s = (float)cos(a);
                float k = (float)sin(a);
                c[i][0] = (float)((s + k * 0.0f) * rx + cx);
                c[i][1] = (float)((k - s * 0.0f) * ry + cy);
            }
            g_c3631c_596.Func_7580c0(c[1][0], c[1][1], c[0][0], c[0][1], c[2][0], c[2][1], c[3][0], c[3][1],
                                     CRGBA_72f340(0xff, 0xff, 0xff, 0xff));
        }
        if (VEH_5966 && (*(int*)(VEH_5966 + 0x594) == 4 || *(int*)(VEH_5966 + 0x594) == 3) &&
                *(short*)(VEH_5966 + 0x22) != 0x21b ||
            *(int*)(FindPlayerPed(-1) + 0x5a0 + *(signed char*)(FindPlayerPed(-1) + 0x718) * 0x1c) == 0x2e) {
            double w = gScreenW_ca3db0_587 / 640.0;
            double h = gScreenH / 448.0;
            CRect r;
            r.left = (float)(w * 50.0 - w * 20.0);
            r.top = (float)(gScreenH - h * 104.0);
            r.right = (float)(w * 50.0 - w * 10.0);
            r.bottom = (float)(gScreenH - h * 104.0 + h * 76.0);
            DrawRect(r, CRGBA_72f340(10, 10, 10, 100));
            CVector* p = VEH_5966 ? EntPos_5966(VEH_5966) : EntPos_5966(FindPlayerPed(-1));
            float z = p->z;
            float bar;
            if (z <= 200.0)
                bar = (float)(z / 200.0 * (gScreenH / 448.0 * 76.0));
            else
                bar = (float)(z / 950.0 * (gScreenH / 448.0 * 76.0));
            (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(1, 0);
            float fh = (float)gScreenH;
            float full = (float)(fh / 448.0 * 76.0);
            float b1 = bar <= full ? bar : full; // the original clamps twice
            float b2 = full < bar ? full : bar;
            double h2 = fh / 448.0;
            double y0 = fh - h2 * 104.0 + h2 * 76.0;
            double w2 = gScreenW_ca3db0_587 / 640.0;
            r.left = (float)(w2 * 50.0 - w2 * 25.0);
            r.top = (float)(y0 - b2);
            r.right = (float)(w2 * 50.0 - 5.0);
            r.bottom = (float)(y0 - b1 + 2.0);
            DrawRect(r, CRGBA_72f340(200, 200, 200, 200));
        }
        // the quarters: top left, top right (mirrored), bottom left, bottom right (flipped)
        double w = gScreenW_ca3db0_587 / 640.0;
        double h = gScreenH / 448.0;
        double y0 = gScreenH - h * 104.0;
        CRect r;
        r.left = (float)(w * 50.0 - w * 4.0);
        r.top = (float)(y0 - h * 4.0);
        r.right = (float)(w * 50.0 + w * 94.0 * 0.5);
        r.bottom = (float)(y0 + h * 76.0 * 0.5);
        g_c36318_596.Func_757ee0(r, CRGBA_72f340(0, 0, 0, 0xff));
        r.left = (float)(w * 50.0 + w * 4.0 + w * 94.0);
        r.top = (float)(y0 - h * 4.0);
        r.right = (float)(w * 50.0 + w * 94.0 * 0.5);
        r.bottom = (float)(y0 + h * 76.0 * 0.5);
        g_c36318_596.Func_757ee0(r, CRGBA_72f340(0, 0, 0, 0xff));
        r.left = (float)(w * 50.0 - w * 4.0);
        r.top = (float)(h * 4.0 + y0 + h * 76.0);
        r.right = (float)(w * 50.0 + w * 94.0 * 0.5);
        r.bottom = (float)(y0 + h * 76.0 * 0.5);
        g_c36318_596.Func_757ee0(r, CRGBA_72f340(0, 0, 0, 0xff));
        r.left = (float)(w * 50.0 + w * 4.0 + w * 94.0);
        r.top = (float)(h * 4.0 + y0 + h * 76.0);
        r.right = (float)(w * 50.0 + w * 94.0 * 0.5);
        r.bottom = (float)(y0 + h * 76.0 * 0.5);
        g_c36318_596.Func_757ee0(r, CRGBA_72f340(0, 0, 0, 0xff));
    }
    Func_5a59f0();
}
#undef VEH_5966

// zone name on the HUD: fades in, holds 3 s, fades out (or into the next name)
// 0x596e00
void Func_596e00() {
    if (!g_c362fc_596)
        return;
    if (g_c362fc_596 != g_c362f8_596) {
        switch (g_c35a58) {
            case 0:
                if ((!g_abbe24 && g_abbe20) || g_9e22a4 == 1 || g_9e22a4 == 2) {
                    g_c35a58 = 2;
                    g_c35a60 = 0;
                    g_c35a5c_596 = 0;
                    g_c35a64_596 = g_c362fc_596;
                    if (gVehNameState == 1 || gVehNameState == 2)
                        gVehNameState = 3;
                }
                break;
            case 1:
            case 2:
            case 3:
                g_c35a58 = 4;
                // fall through
            case 4:
                g_c35a60 = 0;
        }
        g_c362f8_596 = g_c362fc_596;
    }
    const char* next = g_c362f8_596;
    float alpha = 255.0f;
    if (!g_c35a58)
        return;
    switch (g_c35a58) {
        case 1:
            g_c35a5c_596 = 1000;
            if ((float)g_c35a60 > 3000.0f) {
                g_c35a58 = 3;
                g_c35a5c_596 = 1000;
            }
            goto draw;
        case 2:
            if (!gCamera_596.Func_5174f0() && gCamera_596.Func_517530() != 2)
                g_c35a5c_596 += DrivingStatFrameTime();
            if ((double)g_c35a5c_596 > 1000.0) {
                g_c35a5c_596 = 1000;
                g_c35a58 = 1;
            }
            if (gCamera_596.Func_517530() == 2) {
                g_c35a58 = 3;
                g_c35a5c_596 = 1000;
                goto draw;
            }
            break;
        case 3:
            if (!gCamera_596.Func_5174f0() && gCamera_596.Func_517530() != 2)
                g_c35a5c_596 -= DrivingStatFrameTime();
            if ((float)g_c35a5c_596 < 0.0f) {
                g_c35a5c_596 = 0;
                g_c35a58 = 0;
            }
            if (gCamera_596.Func_517530() == 2) {
                g_c35a5c_596 = 1000;
                goto draw;
            }
            break;
        case 4:
            g_c35a5c_596 -= DrivingStatFrameTime();
            if ((float)g_c35a5c_596 < 0.0f) {
                g_c35a5c_596 = 0;
                g_c35a58 = 2;
                g_c35a64_596 = next;
            }
            break;
        default:
            goto draw;
    }
    alpha = (float)g_c35a5c_596 / (float)1000.0 * (float)255.0;
draw:
    if (gHelpMessage_c36168[0] || g_c35510 != 0.0f || g_c35514 != 0.0f) {
        g_c35a58 = 3;
        return;
    }
    g_c35a60 += DrivingStatFrameTime();
    Font_736e80(1);
    Font_736e90(0, 0);
    Func_736c20((float)SW / (float)640.0 * (float)1.2, (float)gScreenH / (float)448.0 * (float)1.9);
    Font_736e60(2);
    Font_736ef0(2);
    Font_736d90((float)SW / (float)640.0 * (float)180.0);
    int a = (int)alpha;
    Font_736db0(CRGBA_72f340(0, 0, 0, (unsigned char)a));
    Font_736d30(0);
    CRGBA_72f340 c(0, 0, 0, 0);
    if (!g_9e2630 || !gCurrentZoneInfo || !gCurrentZoneInfo[0xb] || !gCurrentZoneInfo[0xc] || !gCurrentZoneInfo[0xd])
        c = *gHudColours_c3633c.GetRGB(&c, 3, (unsigned char)a);
    else
        c = CRGBA_72f340(gCurrentZoneInfo[0xb], gCurrentZoneInfo[0xc], gCurrentZoneInfo[0xd], (unsigned char)a);
    FontSetColor(c);
    float ky = (float)gScreenH / (float)448.0;
    PrintStringFromBottom_738290((float)SW - (float)SW / (float)640.0 * (float)32.0,
                                 ky * (float)76.0 + ((float)gScreenH - ky * (float)104.0), g_c35a64_596);
    Func_736c90(0.0f);
}

extern const char* gVehName_c35574;     // 0xc35574
extern int gVehNameState;               // 0xc35578: 0 off, 1 hold, 2 fade in, 3 fade out, 4 fade to next
extern int gVehNameFade;                // 0xc3557c (0..1000)
extern int gVehNameTime;                // 0xc35580: time shown (ms)
extern const char* gVehNameLast_c35584; // 0xc35584
extern const char* gVehNameReq_c35588;  // 0xc35588: name to show
extern float gTimeStep;                 // 0xc0fd50
// the vehicle name on the HUD (bottom right): fades in, holds 3 s, fades out (or into the next name)
// 0x597240
void Func_597240() {
    const char* req = gVehNameReq_c35588;
    if (!req) {
        gVehNameState = 0;
        gVehNameTime = 0;
        gVehNameFade = 0;
        gVehNameLast_c35584 = 0;
        return;
    }
    if (req != gVehNameLast_c35584) {
        if (gVehNameState) {
            if ((unsigned)(gVehNameState - 1) <= 3) {
                gVehNameState = 4;
                gVehNameTime = 0;
            }
        } else {
            gVehNameState = 2;
            gVehNameTime = 0;
            gVehNameFade = 0;
            gVehName_c35574 = req;
            if (g_c35a58 == 1 || g_c35a58 == 2)
                g_c35a58 = 3;
        }
        gVehNameLast_c35584 = req;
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
            gVehNameFade += DrivingStatFrameTime();
            if (1000.0 < (float)gVehNameFade) {
                gVehNameFade = 1000;
                gVehNameState = 1;
            }
            alpha = (float)(gVehNameFade / 1000.0 * 255.0);
            break;
        case 3:
            gVehNameFade -= DrivingStatFrameTime();
            if (gVehNameFade < 0) {
                gVehNameState = 0;
                gVehNameFade = 0;
            }
            alpha = (float)(gVehNameFade / 1000.0 * 255.0);
            break;
        case 4:
            gVehNameFade -= DrivingStatFrameTime();
            if (gVehNameFade < 0) {
                gVehNameTime = 0;
                gVehNameState = 2;
                gVehName_c35574 = gVehNameLast_c35584;
                gVehNameFade = 0;
            }
            alpha = (float)(gVehNameFade / 1000.0 * 255.0);
            break;
        default:
            alpha = 255.0f;
            break;
    }
    if (gHelpMessage_c36168[0])
        return;
    gVehNameTime += (int)(__int64)(gTimeStep / 50.0 * 1000.0);
    Font_736e80(1);
    Font_736e90(0, 0);
    Func_736c20((float)(SW / 640.0), (float)(gScreenH / 448.0 * 1.5));
    Font_736ef0(2);
    Font_736d90(0.0f);
    Font_736d30(2);
    Font_736e60(2);
    unsigned char a = (unsigned char)(int)alpha;
    CRGBA_72f340 c(0, 0, 0, 0);
    FontSetColor(*gHudColours_c3633c.GetRGB(&c, 1, a));
    Font_736db0(CRGBA_72f340(0, 0, 0, a));
    if (g_abbe20)
        PrintString((float)(SW - SW / 640.0 * 32.0), (float)(gScreenH - gScreenH / 448.0 * 104.0),
                    gVehName_c35574);
    Func_736c90(0.0f);
}

extern char gUserDisplay[];                                  // 0xc0fd80: timer (label +4, text +0xe, shown +0x38), 4 counters of 0x44
                                                             // from +0x40 (label +8, type +0x12, text +0x14, shown +0x3e, flash +0x3f,
                                                             // colour +0x40), +0x150 something shown
extern char gBigMsg3_c35fe8[];                               // 0xc35fe8
extern char g_9e3aa4_597;                                    // 0x9e3aa4
extern int g_c10260_597;                                     // 0xc10260 (the second player's ped)
extern unsigned char g_c103af_597;                           // 0xc103af
extern unsigned short gTimerFlash_c354bc[4];                 // 0xc354bc
extern unsigned char gCounterOn_c354c4[4];                   // 0xc354c4
float HudOffsetY_597(unsigned char player, float y, char a); // 0x594c20
void AsciiToGxt_597(const char* s, unsigned short* out);     // 0x735c40
void DrawBarChart_597(float x, float y, unsigned short width, unsigned char height, float progress,
                      signed char shadow, char showPercent, char border, CRGBA_72f340 color,
                      CRGBA_72f340 bg); // 0x758200
// the on-screen timer and counters (0xc0fd80), right aligned under the money; flashing for 50 frames when they
// start (or a counter flashes); a counter of type 1 is a bar
// 0x597560
void Func_597560() {
    char* t = gUserDisplay;
    if (gBigMsg3_c35fe8[0] && !g_c354d3)
        return;
    if (g_9e3aa4_597)
        return;
    double h448 = gScreenH / 448.0;
    unsigned char pl = gPlayerIndex;
    float timerY = HudOffsetY_597(1, HudOffsetY_597(pl, (float)(h448 * 148.0), 12), 12);
    float counterY = HudOffsetY_597(1, HudOffsetY_597(pl, (float)(h448 * 20.0 + h448 * 148.0), 12), 12);
    if (g_c10260_597) {
        timerY = (float)(timerY + h448 * 72.0);
        counterY = (float)(counterY + h448 * 72.0);
    }
    Font_736e80(1);
    Font_736e90(0, 0);
    FontSetScale((float)(SW / 640.0 * 0.5), (float)(gScreenH / 448.0));
    Font_736ef0(2);
    Font_736d90(0.0f);
    Font_736d30(2);
    Font_736d70((float)(SW / 640.0 * 640.0));
    Font_736e60(2);
    Font_736db0(CRGBA_72f340(0, 0, 0, 0xff));
    char shown = t[0x38];
    if (g_c10260_597 && !shown)
        gB_c354ba = 0;
    for (int i = 0; i < 4; i++)
        if (!t[0x40 + i * 0x44 + 0x3e])
            gCounterOn_c354c4[i] = 0;
    if (t[0x150] != 1)
        return;
    unsigned short buf[0x80];
    if (shown == 1) {
        if (!gB_c354ba)
            gW_c354b8 = 1;
        gB_c354ba = 1;
        if (gW_c354b8) {
            gW_c354b8++;
            if (gW_c354b8 > 50)
                gW_c354b8 = 0;
        }
        CRGBA_72f340 c(0, 0, 0, 0);
        FontSetColor(*gHudColours_c3633c.Get(&c, 4));
        if ((gFrameCounter_c0fd40 & 4) || !gW_c354b8) {
            AsciiToGxt_597(t + 0xe, buf);
            PrintString((float)(SW - SW / 640.0 * 32.0), timerY, (const char*)buf);
            if (t[4])
                PrintString((float)(SW - SW / 640.0 * 32.0 - SW / 640.0 * 90.0), timerY, gText_949960.Get(t + 4));
        }
    } else {
        counterY = HudOffsetY_597(pl, (float)(h448 * 148.0), 12);
        if (!((float)g_c103af_597 >= 101.0))
            counterY = (float)(counterY - h448 * 12.0);
        if (g_c10260_597)
            counterY = (float)(counterY + h448 * 72.0);
    }
    for (int i = 0; i < 4; i++) {
        char* c = t + 0x40 + i * 0x44;
        if (c[0x3e] != 1)
            continue;
        if (!gCounterOn_c354c4[i] && c[0x3f] == 1)
            gTimerFlash_c354bc[i] = 1;
        gCounterOn_c354c4[i] = 1;
        if (gTimerFlash_c354bc[i]) {
            gTimerFlash_c354bc[i]++;
            if (gTimerFlash_c354bc[i] > 50)
                gTimerFlash_c354bc[i] = 0;
        }
        if (!(gFrameCounter_c0fd40 & 4) && gTimerFlash_c354bc[i])
            continue;
        CRGBA_72f340 col(0, 0, 0, 0);
        FontSetColor(*gHudColours_c3633c.Get(&col, (unsigned char)c[0x40]));
        double hh = gScreenH / 448.0;
        float y = (float)(hh * (20.0 * hh * i) + counterY);
        if (*(short*)(c + 0x12) != 1) {
            AsciiToGxt_597(c + 0x14, buf);
            PrintString((float)(SW - SW / 640.0 * 32.0), y, (const char*)buf);
        } else {
            short v = (short)atoi(c + 0x14);
            CRGBA_72f340 bg(0, 0, 0, 0);
            CRGBA_72f340 fg(0, 0, 0, 0);
            gHudColours_c3633c.Get(&fg, (unsigned char)c[0x40]);
            double ww = (float)SW / 640.0;
            DrawBarChart_597((float)(SW - ww * 32.0 - ww * 61.0), (float)(hh * 6.0 + y), (unsigned short)(int)(ww * 61.0),
                             (unsigned char)(int)(hh * 9.0), (float)(v / 100.0 * 100.0), 0, 0, 1, fg, bg);
        }
        if (c[8])
            PrintString((float)(SW - SW / 640.0 * 32.0 - SW / 640.0 * 90.0), y, gText_949960.Get(c + 8));
    }
}

void Func_736ee0(unsigned char a);                                                            // 0x736ee0
void Func_736eb0(CRGBA_72f340 c);                                                             // 0x736eb0: background colour
void Func_736e40(unsigned char a);                                                            // 0x736e40: drop shadow
void InsertNumbers(const char* s, int n0, int n1, int n2, int n3, int n4, int n5, char* out); // 0x6cb9c0
void DrawScriptSprites(char beforeFade);                                                      // 0x469980 (script rectangles / sprites of this pass)

extern char gHelpText_c358c8[];            // 0xc358c8 (the help text asked for; GXT, 0x190)
extern char gHelpLast_c35738[];            // 0xc35738 (the last one taken)
extern char gHelpShown_c355a8[];           // 0xc355a8 (the one on screen)
extern int gHelpState;                     // 0xc3559c: 0 off, 1 shown, 2 fade in, 3 fade out, 4 fade to the next
extern int gHelpTime;                      // 0xc355a4 (ms shown)
extern int gHelpFade;                      // 0xc355a0 (0..600)
extern float gHelpLines;                   // 0xc3558c (lines + 3: seconds to show)
extern char gHelpPermanent_c3552b;         // 0xc3552b
extern char gHelpQuick_c35596;             // 0xc35596
extern unsigned short gHelpStat_c35598;    // 0xc35598 (stat bar: stat id, 0 none)
extern unsigned short gHelpStatMax_c35594; // 0xc35594
extern float g_c35590;                     // 0xc35590
extern float g_9409e8;                     // 0x9409e8 (box width, 200 by default)
extern float gHelpYOff;                    // 0x9409ec
extern float gTimeStep;                    // 0xc0fd50
extern char g_9e3aa4_597;                  // 0x9e3aa4
extern char gBigMsg3_c35fe8_597[];         // 0xc35fe8
extern char g_bd6f3d;                      // 0xbd6f3d
extern char g_c33983;                      // 0xc33983
extern char g_bfe9b0[];                    // 0xbfe9b0
extern char gPlus_ca7c48_597[];            // 0xca7c48
void Func_736da0(float a);                 // 0x736da0
float GetStatValue(unsigned short stat);   // 0x56f540
extern char gPedGroups_c96788[][0x2d4];    // 0xc96788 (group + 8)
void DrawBarChart_597(float x, float y, unsigned short width, unsigned char height, float progress, signed char shadow,
                      char showPercent, char border, CRGBA_72f340 color, CRGBA_72f340 bg); // 0x758200
// the help box (top left): a new text fades in (with the help sound), shows (lines + 3) s (3 s when quick;
// kept while permanent), fades out or into the next; with a stat id the stat name, a +/- bar and the text
// 0x597b40
void Func_597b40() {
    if (!gHelpText_c358c8[0]) {
        gHelpState = 0;
        return;
    }
    float kx = (float)(SW / 640.0);
    if (!GxtStrncmp(gHelpText_c358c8, gHelpLast_c35738, 0x190)) {
        switch (gHelpState) {
            case 0:
                gHelpState = 2;
                gHelpTime = 0;
                gHelpFade = 0;
                GxtStrncpy(gHelpShown_c355a8, gHelpText_c358c8, 0x190);
                Font_736ef0(1);
                Func_736ee0(0);
                Font_736d70((float)(SW / 640.0 * 34.0 + SW / 640.0 * 200.0 - SW / 640.0 * 4.0));
                Font_736d30(1);
                Font_736e90(1, 1);
                Func_736e40(0);
                gHelpLines = (float)(GetNumberLines_738050((float)(SW / 640.0 * 34.0),
                                                           (float)(gScreenH / 448.0 * 28.0),
                                                           gHelpShown_c355a8) +
                                     3);
                Font_736d70((float)SW);
                gAudio_93c998_593.ReportFrontendAudioEvent(0x20, 0.0f, 1.0f);
                break;
            case 1:
            case 2:
            case 3:
            case 4:
                gHelpTime = 5;
                gHelpState = 4;
                break;
        }
        GxtStrncpy(gHelpLast_c35738, gHelpText_c358c8, 0x190);
    }
    float alpha = 200.0f;
    if (!gHelpState)
        return;
    switch (gHelpState) {
        case 1:
            alpha = 200.0f;
            gHelpFade = 600;
            if (!gHelpPermanent_c3552b) {
                float t = (float)gHelpTime;
                if (gHelpLines * 1000.0 < t || (gHelpQuick_c35596 && t > 3000.0f)) {
                    gHelpState = 3;
                    gHelpFade = 600;
                }
            }
            break;
        case 2:
            if (g_bfc485)
                break;
            gHelpFade += DrivingStatFrameTime() * 2;
            if ((float)gHelpFade > 0.0f) {
                gHelpState = 1;
                gHelpFade = 0;
            }
            alpha = (float)((float)gHelpFade / 1000.0 * 200.0);
            break;
        case 3:
            gHelpFade -= DrivingStatFrameTime() * 2;
            if ((float)gHelpFade < 0.0f || g_bfc485) {
                gHelpState = 0;
                gHelpFade = 0;
            }
            alpha = (float)((float)gHelpFade / 1000.0 * 200.0);
            break;
        case 4:
            gHelpFade -= DrivingStatFrameTime() * 2;
            if ((float)gHelpFade < 0.0f) {
                GxtStrncpy(gHelpShown_c355a8, gHelpLast_c35738, 0x190);
                gHelpFade = 0;
                gHelpState = 2;
            }
            alpha = (float)((float)gHelpFade / 1000.0 * 200.0);
            break;
    }
    if (g_bd6f3d)
        return;
    gHelpTime += (int)(__int64)(gTimeStep / 50.0 * 1000.0);
    Func_736da0(alpha);
    Font_736e80(1);
    Func_736c20((float)(SW / 640.0 * 0.5199999809265137), (float)(gScreenH / 448.0 * 1.100000023841858));
    unsigned short stat = gHelpStat_c35598;
    CRGBA_72f340 c(0, 0, 0, 0);
    if (!stat) {
        if (g_c35de8 || gBigMsg3_c35fe8_597[0] || g_9e3aa4_597)
            goto done;
        Font_736ef0(1);
        Func_736ee0(0);
        if (g_9409e8 * kx == 200.0 * kx)
            Font_736d70((float)(kx * 34.0 + 200.0 * kx - kx * 4.0));
        else
            Font_736d70((float)((g_9409e8 - 4.0) * kx + kx * 34.0));
        Font_736d30(1);
        Font_736e90(1, 1);
        Func_736e40(0);
        Func_736eb0(CRGBA_72f340(0, 0, 0, (unsigned char)(int)alpha));
        FontSetColor(*gHudColours_c3633c.Get(&c, 4));
        unsigned char off = 0;
        if (g_bfc485 && !g_c33983)
            off = 0x38;
        double kh = gScreenH / 448.0;
        PrintString((float)(SW / 640.0 * 34.0),
                    (float)(((float)(off + 0x96) - gHelpYOff) * 0.6000000238418579 * kh + kh * 28.0),
                    gHelpShown_c355a8);
        Font_736d70((float)SW);
    } else {
        if (g_bfc485)
            goto done;
        if (stat < 10)
            sprintf(g_bfe9b0, "STAT00%d", stat);
        else if (stat < 100)
            sprintf(g_bfe9b0, "STAT0%d", stat);
        else
            sprintf(g_bfe9b0, "STAT%d", stat);
        Font_736ef0(1);
        Func_736ee0(0);
        Font_736d70((float)SW);
        Font_736d30(1);
        Font_736e90(1, 1);
        Func_736e40(0);
        unsigned char a = (unsigned char)(int)alpha;
        Func_736eb0(CRGBA_72f340(0, 0, 0, a));
        FontSetColor(*gHudColours_c3633c.Get(&c, 4));
        double k = SW / 640.0;
        float tw = Func_737a70(gText_949960.Get(g_bfe9b0), 1, 0);
        float barX = (float)(tw + k * 34.0 + k * 10.0);
        Font_736d70((float)(k * 75.0 + barX));
        double kh = gScreenH / 448.0;
        PrintString((float)(SW / 640.0 * 34.0), (float)((150.0 - gHelpYOff) * 0.6000000238418579 * kh + kh * 28.0),
                    gText_949960.Get(g_bfe9b0));
        GxtStrcpy_735c40("+", gPlus_ca7c48_597);
        float v;
        if (gHelpStat_c35598 != 0x150)
            v = GetStatValue(gHelpStat_c35598);
        else {
            int g = *(int*)(*(char**)(FindPlayerPed(-1) + 0x480) + 0x38);
            v = (float)((CGroupMembers*)gPedGroups_c96788[g])->Func_6121a0();
        }
        float maxv = (float)gHelpStatMax_c35594;
        float r = (float)(g_c35590 / maxv * 100.0);
        if (!(r > 3.0f))
            r = 3.0f;
        float p = (float)(v / maxv * 100.0);
        if (!(p > 2.0f))
            p = 2.0f;
        CRGBA_72f340 bg(0, 0, 0, 0), fg(0, 0, 0, 0);
        bg = *gHudColours_c3633c.GetRGB(&bg, gHelpShown_c355a8[0] == gPlus_ca7c48_597[0] ? 1 : 0, a);
        fg = *gHudColours_c3633c.GetRGB(&fg, 4, a);
        kh = gScreenH / 448.0;
        DrawBarChart_597(barX, (float)((155.0 - gHelpYOff) * 0.6000000238418579 + kh * 28.0),
                         (unsigned short)(int)(SW / 640.0 * 62.0), (unsigned char)(int)(kh * 12.0), p, (signed char)(int)r,
                         0, 0, fg, bg);
        PrintString((float)(SW / 640.0 * 65.0 + barX),
                    (float)((150.0 - gHelpYOff) * 0.6000000238418579 * kh + kh * 28.0), gHelpShown_c355a8);
        Font_736d70((float)SW);
    }
done:
    Func_736da0(255.0f);
}
// the script's text lines (0x60 of 0x44 bytes at 0xb08d40, CTheScripts' intro texts) of this pass (before /
// after the fade): scale +0, colour +8, justify +0xc, centre +0xd, background +0xe, wrap +0x10, centre size
// +0x14, background colour +0x18, proportional +0x1c, drop colour +0x1d, shadow +0x21, edge +0x22, pass +0x23,
// right +0x24, font +0x28, x / y (640x448) +0x2c, key +0x34, numbers +0x3c / +0x40
extern char gScriptText[0x60][0x44]; // 0xb08d40
// 0x5985a0
void Func_5985a0(int beforeFade) {
    DrawScriptSprites((char)beforeFade);
    char* p = gScriptText[0] + 4;
    for (int n = 0x60; n != 0; n--, p += 0x44) {
        char* l = p - 4;
        if (!l[0x34] || l[0x23] != (char)beforeFade)
            continue;
        FontSetScale((float)(*(float*)(l + 0) * (gScreenW_ca3db0_587 / 640.0)), (float)(gScreenH / 448.0 * *(float*)(l + 4) * 0.5));
        FontSetColor(*(CRGBA_72f340*)(l + 8));
        Func_736ee0(l[0xc]);
        Font_736ef0(l[0x24] ? 2 : l[0xd] ? 0
                                         : 1);
        Font_736d70((float)(gScreenW_ca3db0_587 / 640.0 * *(float*)(l + 0x10)));
        Font_736d80((float)(gScreenW_ca3db0_587 / 640.0 * *(float*)(l + 0x14)));
        Font_736e90(l[0xe], 0);
        Func_736eb0(*(CRGBA_72f340*)(l + 0x18));
        Font_736e80(l[0x1c]);
        Font_736db0(*(CRGBA_72f340*)(l + 0x1d));
        if (l[0x22])
            Font_736e60(l[0x22]);
        else
            Func_736e40(l[0x21]);
        Font_736d30(l[0x28]);
        const char* t = gText_949960.Get(l + 0x34);
        char buf[0x190];
        InsertNumbers(t, *(int*)(l + 0x3c), *(int*)(l + 0x40), -1, -1, -1, -1, buf);
        ExpandKeyTokens(buf);
        float y = (float)(gScreenH - (448.0 - *(float*)(l + 0x30)) * (gScreenH / 448.0));
        float x = (float)(gScreenW_ca3db0_587 - (640.0 - *(float*)(l + 0x2c)) * (gScreenW_ca3db0_587 / 640.0));
        PrintString(x, y, buf);
        Font_736e60(0);
    }
}

int Func_444000();              // 0x444000
extern char gSubtitles;         // 0xc3397c
extern char g_bd6f3d;           // 0xbd6f3d
extern char g_c36324_598;       // 0xc36324 (the subtitle was drawn in a cutscene)
extern char g_abbe37;           // 0xabbe37 (script-set subtitle position)
extern unsigned short g_abc4d0; // 0xabc4d0: its width (640 units)
extern unsigned short g_abc4d4; // 0xabc4d4: its x (640 units)
extern char g_c36302;           // 0xc36302 (a wider HUD element shown)
// the subtitle (0xc36168): grey on black-shadowed font 1, centred; in cutscenes (0xbfc485) wide near the
// bottom, else above the radar row (narrower with 0xc36302) or at the script-set position; a subtitle shown
// in a cutscene is cleared once it ends
// 0x598790
void Func_598790() {
    if (!gArr_c36168[0])
        return;
    if (g_c35ee8 && !(char)Func_444000())
        return;
    if (gVehNameState)
        gVehNameState = 3;
    if (g_c35a58)
        g_c35a58 = 3;
    Font_736e90(0, 0);
    Func_736eb0(CRGBA_72f340(0, 0, 0, 0x80));
    Font_736ef0(0);
    Font_736e80(1);
    Func_736e40(0);
    Font_736d30(1);
    FontSetColor(CRGBA_72f340(0xe1, 0xe1, 0xe1, 0xff));
    Func_736e40(2);
    Font_736db0(CRGBA_72f340(0, 0, 0, 0xff));
    float x, y;
    if (g_bfc485) {
        g_c36324_598 = 1;
        if (!gSubtitles && g_bd6f3d) {
            Func_736e40(0);
            return;
        }
        Font_736d80((float)gScreenW_ca3db0_587 - (float)gScreenW_ca3db0_587 / 640.0 * 60.0);
        FontSetScale((float)gScreenW_ca3db0_587 / 640.0 * (float)0.44999998807907104, (float)gScreenH / 448.0 * (float)0.8999999761581421);
        y = (float)gScreenH - (float)gScreenH / 448.0 * (float)80.0;
        x = (float)(gScreenW_ca3db0_587 / 2);
    } else {
        if (g_c36324_598)
            gArr_c36168[0] = 0;
        g_c36324_598 = 0;
        Func_736c20((float)gScreenW_ca3db0_587 / 640.0 * (float)0.44999998807907104, (float)gScreenH / 448.0 * (float)0.8999999761581421);
        float ky = (float)gScreenH / 448.0;
        float kx = (float)gScreenW_ca3db0_587 / 640.0;
        if (g_abbe37) {
            Font_736d80((float)g_abc4d0 * kx);
            y = (float)gScreenH - (float)105.0 * ky - (ky + ky);
            x = (float)g_abc4d4 * kx;
        } else {
            float left = kx * (float)140.0 + (float)8.0 * kx;
            float span = (float)gScreenW_ca3db0_587 - kx * (float)20.0 - (float)8.0 * kx - left;
            y = (float)gScreenH - ky * (float)105.0 - (ky + ky);
            if (!g_c36302) {
                Font_736d80(span);
                x = span * (float)0.5 + left;
            } else {
                Func_736c20(kx * (float)0.44999998807907104 * (float)0.800000011920929, ky * (float)0.8999999761581421);
                Font_736d80(span * (float)0.800000011920929);
                x = kx * (float)40.0 + span * (float)0.5 + left;
            }
        }
    }
    PrintString(x, y, gArr_c36168);
    Func_736e40(0);
}

extern float gTimeStep;                // 0xc0fd50
extern float g_c354f0_598;             // 0xc354f0 (slide position)
extern float g_c354d4_598;             // 0xc354d4 (alpha)
extern char gBigMsg2[];                // 0xc35f68 (text slot 2)
void Func_736ee0_598(unsigned char a); // 0x736ee0
// the slot 0 text (0xc35de8) at the screen centre (10 of 448 above the middle; 25 lower with a slot 2 / 4
// text, 15 higher when it takes several lines): placed on its first frame, then it slides / fades in,
// holds 120 frames and fades out
// 0x598c10
void Func_598c10() {
    static float y = (float)(gScreenH / 2) - (float)gScreenH / 448.0 * 10.0;
    if (!g_c35de8) {
        g_c3550c = 0.0f;
        return;
    }
    float k = (float)(gScreenH / 448.0);
    if (g_c3550c == 0.0f) {
        g_c354f0_598 = -60.0f;
        g_c3550c = 1.0f;
        g_c354d4_598 = 0.0f;
        if (gBigMsg2[0] || g_c36068_595[0])
            y = (float)((float)(gScreenH / 2) - k * 10.0 + k * 25.0);
        else if (g_c35ee8)
            y = (float)((float)(gScreenH / 2) - k * 10.0);
        else if (GetNumberLines_738050((float)(SW / 2), (float)((float)(gScreenH / 2) - k * 10.0), &g_c35de8) > 1)
            y = (float)((float)(gScreenH / 2) - k * 10.0 - k * 15.0);
        else
            y = (float)((float)(gScreenH / 2) - k * 10.0);
        return;
    }
    Font_736e90(0, 0);
    FontSetScale((float)(SW / 640.0 * 1.3), (float)(gScreenH / 448.0 * 1.8));
    Font_736e80(1);
    Func_736ee0_598(0);
    Font_736ef0(0);
    Font_736d80((float)(SW / 640.0 * 590.0));
    Font_736d30(3);
    Font_736e60(2);
    Font_736db0(CRGBA_72f340(0, 0, 0, (unsigned char)(int)g_c354d4_598));
    CRGBA_72f340 c(0, 0, 0, 0);
    FontSetColor(*gHudColours_c3633c.GetRGB(&c, 6, (unsigned char)(int)g_c354d4_598));
    int w = SW;
    if ((float)(w - 20) > g_c354f0_598) {
        float d = (float)((float)(unsigned)(__int64)(gTimeStep / 50.0 * 1000.0) * 0.30000001192092896);
        g_c354f0_598 = g_c354f0_598 + d;
        g_c354d4_598 = d + g_c354d4_598;
        if (g_c354d4_598 > 255.0)
            g_c354d4_598 = 255.0f;
    } else {
        g_c3550c = gTimeStep + g_c3550c;
        if (!(g_c3550c < 120.0)) {
            g_c3550c = 120.0f;
            g_c354d4_598 = (float)(g_c354d4_598 - (float)(unsigned)DrivingStatFrameTime() * 0.30000001192092896);
        }
        if (!(0.0f < g_c354d4_598)) {
            g_c354d4_598 = 0.0f;
            g_c35de8 = 0;
        }
    }
    PrintString((float)(w / 2), y, &g_c35de8);
}

extern float g_c354dc_599; // 0xc354dc (text alpha)
extern float gTimeStep;    // 0xc0fd50
// the slot 2 text (0xc35ee8) fading in at the screen centre, 30 (of 448) above the middle
// 0x599020
void Func_599020() {
    unsigned int c; // CRGBA without a constructor call: GetRGB fills it
    if (g_c35ee8) {
        static float y = (float)(gScreenH / 2) - (float)gScreenH / 448.0 * 30.0;
        if (g_c35514 == 0.0f) {
            g_c35514 = 1.0f;
            g_c354dc_599 = 0.0f;
            if (gVehNameState)
                gVehNameState = 0;
            if (g_c35a58)
                g_c35a58 = 0;
            // the original computes y twice here (g_c35de8 picks which copy); the copies are identical
            if (g_c35de8) {
                y = (float)(gScreenH / 2) - (float)gScreenH / 448.0 * 30.0;
                return;
            }
            y = (float)(gScreenH / 2) - (float)gScreenH / 448.0 * 30.0;
            return;
        }
        g_c354dc_599 += (float)(unsigned)(gTimeStep / 50.0 * 1000.0) * 0.4;
        if (g_c354dc_599 > 255.0)
            g_c354dc_599 = 255.0f;
        Font_736e90(0, 0);
        FontSetScale((float)(SW / 640.0 * 2.1), (float)(gScreenH / 448.0 * 2.1));
        Font_736e80(1);
        Func_736ee0(0);
        Font_736ef0(0);
        Font_736d30(0);
        Font_736e60(3);
        Font_736db0(CRGBA_72f340(0, 0, 0, (unsigned char)g_c354dc_599));
        FontSetColor(*gHudColours_c3633c.GetRGB((CRGBA_72f340*)&c, 4, (unsigned char)g_c354dc_599));
        PrintStringFromBottom_738290((float)(SW / 2), y, &g_c35ee8);
        return;
    }
    g_c35514 = 0.0f;
}

extern char g_abb8f6;                  // 0xabb8f6 (which pass draws the style 3 text)
extern char gBigMsg0_c35e68[];         // 0xc35e68 (0x80 per style)
extern char gBigMsg2[];                // 0xc35f68
extern char gBigMsg3_c35fe8[];         // 0xc35fe8
extern char gBigMsg4_c36068[];         // 0xc36068
extern char gBigMsg5_c360e8[];         // 0xc360e8
void Func_736ee0_599(unsigned char a); // 0x736ee0
static __forceinline void BigMsgFont_599(float sx, float sy, float wrap, unsigned char style, unsigned char colour) {
    Font_736e90(0, 0);
    Func_736ee0_599(0);
    Func_736c20((float)(SW / 640.0 * sx), (float)(SH / 448.0 * sy));
    Font_736ef0(0);
    Font_736e80(1);
    Font_736d80((float)(SW / 640.0 * wrap));
    Font_736d30(style);
    Font_736e60(2);
    CRGBA_72f340 c(0, 0, 0, 0xff);
    Font_736db0(c);
    FontSetColor(*gHudColours_c3633c.Get(&c, colour));
}
// big messages (the per-style texts at 0xc35e68): style 3 in the pass a == 0xabb8f6 (unless style 0 shows),
// then in the after-fade pass styles 5 and 2, and style 4 once its timer 0xc354c8 has run out, sliding
// through the states 0xc36304 (offset 0xc354cc)
// 0x5992a0
void Func_5992a0(int a) {
    char after = (char)a;
    if (after == g_abb8f6 && !gBigMsg0_c35e68[0] && gBigMsg3_c35fe8[0]) {
        BigMsgFont_599(0.6f, 1.35f, 350.0f, 2, 6);
        PrintStringFromBottom_738290((float)(SW / 2), (float)(SH / 448.0 * 140.0), gBigMsg3_c35fe8);
    }
    if (!after)
        return;
    if (gBigMsg5_c360e8[0]) {
        BigMsgFont_599(1.0f, 1.8f, 500.0f, 3, 3);
        PrintString((float)(SW / 2), (float)(SH / 448.0 * 60.0), gBigMsg5_c360e8);
    }
    if (gBigMsg2[0]) {
        BigMsgFont_599(0.6f, 1.35f, 500.0f, 2, 6);
        PrintString((float)(SW / 2), (float)(SH / 448.0 * 155.0), gBigMsg2);
    }
    if (g_c354c8 > 0.0f)
        g_c354c8 = g_c354c8 - (float)(unsigned)(__int64)(gTimeStep / 50.0 * 1000.0);
    if (!gBigMsg4_c36068[0] || g_c354c8 > 0.0f)
        return;
    switch (g_c36304) {
        case 0:
            gF_c354cc = 380.0f;
            g_c36304 = 1;
            break;
        case 1:
            if (gF_c354cc > 2.0f) {
                float d = (float)(gF_c354cc / 6.0);
                if (40.0f < d)
                    d = 40.0f;
                gF_c354cc = gF_c354cc - d;
            } else {
                g_c36304 = 2;
                gW_c354d0 = 0;
            }
            break;
        case 2:
            gW_c354d0 += (short)DrivingStatFrameTime();
            if (gW_c354d0 > 1500)
                g_c36304 = 3;
            break;
        case 3: {
            float d = (float)(gF_c354cc / 5.0);
            if (!(d >= 30.0))
                d = 30.0f;
            gF_c354cc = gF_c354cc - d;
            if (-380.0f > gF_c354cc) {
                g_c354c8 = 5000.0f;
                g_c36304 = 0;
            }
            break;
        }
    }
    if (gBigMsg0_c35e68[0])
        return;
    Font_736e90(0, 0);
    Func_736c20((float)(SW / 640.0 * 0.6000000238418579), (float)(SH / 448.0 * 1.350000023841858));
    Font_736ef0(0);
    Font_736e80(1);
    Font_736d80((float)(SW / 640.0 * 500.0));
    Font_736d30(2);
    Font_736e60(2);
    CRGBA_72f340 c(0, 0, 0, 0xff);
    Font_736db0(c);
    FontSetColor(*gHudColours_c3633c.Get(&c, 4));
    PrintString((float)(SW / 2), (float)(SH / 448.0 * 217.0), gBigMsg4_c36068);
}

extern char g_c35e68_599[]; // 0xc35e68 (the text; empty = none)
extern float g_c354f4_599;  // 0xc354f4 (slide position)
extern float g_c354d8_599;  // 0xc354d8 (alpha)
// the text at 0xc35e68, bottom right: on its first frame the help box is cleared; it slides in from -60,
// shows 120 frames (0xc35510 counts the time step), then fades by the frame time and ends
// 0x5998d0
void Func_5998d0() {
    if (g_c35e68_599[0]) {
        if (g_c35510 == 0.0f) {
            g_c354f4_599 = -60.0f;
            g_c35a58 = 0;
            g_c35510 = 1.0f;
            g_c35a5c_596 = 0;
            SetHelpMessage(0, 1, 0, 0);
            return;
        }
        Font_736e90(0, 0);
        Font_736e80(1);
        Font_736d90(0.0f);
        Font_736ef0(2);
        Font_736d30(3);
        Func_736c20((float)(SW / 640.0 * 0.949999988079071), (float)(gScreenH / 448.0 * 1.2999999523162842));
        if (g_c354f4_599 < (float)(SW - 20)) {
            g_c354f4_599 = (float)((float)(unsigned)(gTimeStep / 50.0 * 1000.0) * 0.30000001192092896 + g_c354f4_599);
            g_c354d8_599 = 255.0f;
        } else {
            g_c35510 = gTimeStep + g_c35510;
            if (g_c35510 >= 120.0) {
                g_c35510 = 120.0f;
                g_c354d8_599 = (float)(g_c354d8_599 - (float)(unsigned)DrivingStatFrameTime());
            }
            if (g_c354d8_599 <= 0.0f) {
                g_c354d8_599 = 0.0f;
                g_c35e68_599[0] = 0;
                g_c35510 = 0.0f;
            }
        }
        Font_736e60(2);
        Font_736db0(CRGBA_72f340(0, 0, 0, (unsigned char)g_c354d8_599));
        {
            unsigned int c; // uninitialised out-param of GetRGB (sic: no ctor in the original)
            FontSetColor(*gHudColours_c3633c.GetRGB((CRGBA_72f340*)&c, 6, (unsigned char)g_c354d8_599));
        }
        PrintStringFromBottom_738290((float)(SW - SW / 640.0 * 20.0),
                                     (float)(gScreenH - gScreenH / 448.0 * 115.0), g_c35e68_599);
        Font_736e60(0);
    } else {
        g_c35510 = 0.0f;
    }
}

// HUD-layer draw (skipped while 0xc0fd3a is set)
// 0x599b80
void Func_599b80() {
    (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(9, 1);
    (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(2, 3);
    (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(0xc, 0);
    if (gUserPause || g_abaa48 == 1 || g_d16229)
        return;
    if ((!Func_560da0(-1, false) || (*(int*)((char*)Func_560da0(-1, false) + 0x594) != 4 &&
                                     *(int*)((char*)Func_560da0(-1, false) + 0x594) != 3)) &&
        !g_bd6f3e && !g_c33994 && !g_bfc485 && !g_c354bb_599)
        Func_596e00();
    if (!g_c35de8_599)
        Func_5985a0(0);
    if (!g_abb8eb)
        Func_598790();
    Func_5998d0();
    Func_5992a0(0);
}

struct CWeaponInfo;
CWeaponInfo* GetWeaponInfo_599(int type, char skill);  // 0x7771e0
extern CBaseModelInfo* gModelInfos_599[];              // 0xb12818
extern char** gTxdPool_d14018_599;                     // 0xd14018 (0xc-byte slots, dictionary +0; +4 flags)
unsigned AppendKey(unsigned key, const char* s);       // 0x54d0d0
char** FindTextureByKey_599(void* dict, unsigned key); // 0x761cc0
void DrawSprite_599(float x, float y, float z, float w, float h, unsigned char r, unsigned char g,
                    unsigned char b, short intensity, float recipz, unsigned char a, char flipU, char flipV); // 0x753be0
extern float gNearClip;                                                                                       // 0xccef2c (sprite near z)
extern CSprite_757ee0 gFistSprite_c3630c_599;                                                                 // 0xc3630c
// the weapon icon (top right): the weapon model's "ICON" texture, or the fist sprite (with the given alpha)
// 0x599ee0
void Func_599ee0(char* ped, int x, int y, float alpha) {
    (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(9, 2);
    int model = ((int*)GetWeaponInfo_599(*(int*)(ped + 0x5a0 + *(char*)(ped + 0x718) * 0x1c), 1))[3];
    if (model > 0) {
        char* mi = ((char*)gModelInfos_599[model]);
        int txd = *(short*)(mi + 0xa);
        void** slot = (gTxdPool_d14018_599[1][txd] & 0x80) ? 0 : (void**)(gTxdPool_d14018_599[0] + txd * 0xc);
        void* dict = *slot;
        if (dict) {
            char** tex = FindTextureByKey_599(dict, AppendKey(*(unsigned*)(mi + 4), "ICON"));
            if (tex) {
                (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(6, 0);
                (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(1, (intptr_t)*tex);
                float z = gNearClip;
                float h = SH / 448.0 * 58.0 * 0.5;
                float w = SW / 640.0 * 47.0 * 0.5;
                DrawSprite_599(w + x, h + y, z + 1.0f, w, h, 0xff, 0xff, 0xff, 0xff, 1.0f / (z + 1.0f), 0xff, 0, 0);
                (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(8, 0);
            }
        }
    } else {
        CRect rc;
        float fx = x, fy = y;
        rc.left = fx;
        rc.top = fy;
        rc.right = SW / 640.0 * 47.0 + fx;
        rc.bottom = SH / 448.0 * 58.0 + fy;
        gFistSprite_c3630c_599.Func_757ee0(rc, CRGBA_72f340(0xff, 0xff, 0xff, (unsigned char)alpha));
    }
}

char* FindPlayerWanted(int player);          // 0x560f00
extern char gStarsShown_c36338;              // 0xc36338
extern unsigned char gChaosColour_c36354[3]; // 0xc36354 (rgb)
extern char gPlayersB_c100d0_59a[][0x190];   // 0xc100d0
// the wanted stars (top right): the 6 stars fade in when the level changes, hold 10 s and fade out; a star of
// the level flashes during the 2 s after the last crime; stars above it flash in the "chaos" colour (up to
// +0x30) or show as a faint outline
// 0x59a0f0
void Func_59a0f0() {
    int level = *(int*)(FindPlayerWanted(-1) + 0x2c);
    int chaos = *(int*)(FindPlayerWanted(-1) + 0x30);
    float alpha = 255.0f;
    int time = gD_c3554c, fade = gD_c35548, state = gD_c35544;
    bool changed = gD_c35550 != level;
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
                fade += DrivingStatFrameTime();
                if (1000.0 < (float)fade) {
                    fade = 1000;
                    state = 1;
                }
                alpha = (float)(fade / 1000.0 * 255.0);
                break;
            case 3:
                fade -= DrivingStatFrameTime();
                if (!((float)fade >= 0.0f)) {
                    fade = 0;
                    state = 0;
                }
                alpha = (float)(fade / 1000.0 * 255.0);
                break;
        }
        time += (int)(__int64)(gTimeStep / 50.0 * 1000.0);
    }
    gD_c35544 = state;
    gD_c3554c = time;
    gD_c35548 = fade;
    if (!(0.0f <= alpha))
        alpha = 0.0f;
    if (!(alpha <= 255.0))
        alpha = 255.0f;
    if (changed) {
        gD_c35550 = level;
        gStarsShown_c36338 = 0;
    } else {
        gStarsShown_c36338 = 1;
    }
    if (!state)
        return;
    double w640 = SW / 640.0, h448 = SH / 448.0;
    Font_736e90(0, 0);
    FontSetScale((float)(w640 * 0.6050000190734863), (float)(h448 * 1.2100000381469727));
    Font_736ef0(2);
    Font_736e80(1);
    Font_736d30(0);
    unsigned short star[2] = {0x5d, 0};
    unsigned short buf[10];
    AsciiToGxt_597((const char*)star, buf);
    float x = (float)(SW - w640 * 29.0);
    if (!(level > 0 && gStarsShown_c36338) && chaos <= 0)
        return;
    unsigned char a = (unsigned char)(int)alpha;
    for (int i = 0; i < 6; i++) {
        Font_736e60(1);
        Font_736db0(CRGBA_72f340(0, 0, 0, a));
        FontSetScale((float)(SW / 640.0 * 0.6050000190734863), (float)(SH / 448.0 * 1.2100000381469727));
        if (i < level) {
            if ((unsigned)gD_c0fd74 > *(unsigned*)(FindPlayerWanted(-1) + 0xc) + 2000 || (gFrameCounter_c0fd40 & 4)) {
                CRGBA_72f340 c(0, 0, 0, 0);
                FontSetColor(*gHudColours_c3633c.GetRGB(&c, 6, a));
                double hh = SH / 448.0;
                float y = (float)(114.0 * hh);
                if (!((float)(unsigned char)gPlayersB_c100d0_59a[gPlayerIndex][0x14f] >= 101.0))
                    y = (float)(y - hh * 12.0);
                PrintString(x, y, (const char*)buf);
            }
        } else if (i < chaos && (gFrameCounter_c0fd40 & 4)) {
            FontSetColor(CRGBA_72f340((unsigned char)(int)(gChaosColour_c36354[0] * 0.800000011920929),
                                      (unsigned char)(int)(gChaosColour_c36354[1] * 0.800000011920929),
                                      (unsigned char)(int)(gChaosColour_c36354[2] * 0.800000011920929), a));
            PrintString(x, HudOffsetY_597(gPlayerIndex, (float)(SH / 448.0 * 114.0), 12), (const char*)buf);
        } else {
            Font_736e60(0);
            FontSetColor(CRGBA_72f340(0, 0, 0, (unsigned char)(int)(alpha * 0.699999988079071)));
            FontSetScale((float)(SW / 640.0 * 0.6050000190734863 * 1.2000000476837158),
                         (float)(SH / 448.0 * 1.2100000381469727 * 1.2000000476837158));
            double hh = SH / 448.0;
            float y = (float)(HudOffsetY_597(gPlayerIndex, (float)(hh * 114.0), 12) - (hh + hh));
            PrintString(x, y, (const char*)buf);
        }
        x = (float)(x - SW / 640.0 * 18.0);
    }
    Font_736e60(0);
}

struct CTask;
struct CWeaponInfo;
extern unsigned char gActiveCam;                       // 0xbfc4a1
extern char gCams[];                                   // 0xbfc5c8: camera mode word, 0x238 apart
extern char g_bfc4a0;                                  // 0xbfc4a0
extern float g_bfc054;                                 // 0xbfc054 (the scope centre, screen fraction)
extern float g_bfc050;                                 // 0xbfc050
extern int g_abbe14;                                   // 0xabbe14 (crosshair forced: 2 the textured one)
extern float gNearClip;                                // 0xccef2c (sprite near z)
extern CSprite_757ee0 gScopeSprite_c36310_59a;         // 0xc36310
extern char** g_c36314_59a;                            // 0xc36314 (the default crosshair texture)
extern CBaseModelInfo* gModelInfos_59a[];              // 0xb12818
extern char** gTxdPool_d14018_59a;                     // 0xd14018 (0xc-byte slots, dictionary +0; +4 flags)
void* FindPlayerVehicle_59a(int i, bool b);            // 0x560da0
CWeaponInfo* GetWeaponInfo_59a(int type, char skill);  // 0x7771e0
unsigned AppendKey(unsigned key, const char* s);       // 0x54d0d0
char** FindTextureByKey_59a(void* dict, unsigned key); // 0x761cc0
void DrawSprite_59a(float x, float y, float z, float w, float h, unsigned char r, unsigned char g,
                    unsigned char b, short intensity, float recipz, unsigned char a, char flipU, char flipV); // 0x753be0
#define Set_59a(rc, l, t, r, b) (rc.left = (l), rc.top = (t), rc.right = (r), rc.bottom = (b))
#define CAMMODE_59A (*(short*)(gCams + gActiveCam * 0x238))
#define RWSTATE_59A(s, v) (*(int (**)(int, int)) & gRwEngineInstance->dOpenDevice.fpRenderStateSet)(s, v)
struct CPedW_59a {
    int Weapon() { return *(int*)((char*)this + 0x5a0 + *((char*)this + 0x718) * 0x1c); }
};
#define WEAPON_59A(p) (((CPedW_59a*)(p))->Weapon())
// the crosshair: the sniper scope (4 mirrored quarters of sprite 0xc36310 around the scope centre), the
// weapon model's "CROSSHAIR" texture or the default one at the screen centre, or the plain 4-quarter ring
// 0x59a7f0
void Func_59a7f0() {
    CRect rc;
    char* ped = *(char**)gPlayersB_c100d0_59a[gPlayerIndex];
    short mode = CAMMODE_59A;
    bool show = false;
    bool scope = false;
    if (mode == 7 || mode == 0x10 || mode == 8 || mode == 0x33 || mode == 0x22 || mode == 0x2d || mode == 0x2e) {
        if (mode == 0x10 && FindPlayerVehicle_59a(-1, false) &&
            (*(short*)((char*)FindPlayerVehicle_59a(-1, false) + 0x22) == 0x208 ||
             *(short*)((char*)FindPlayerVehicle_59a(-1, false) + 0x22) == 0x1a9))
            show = true;
        if (CAMMODE_59A != 0x10 && ped && !((CWeapon*)(ped + 0x5a0 + *(char*)(ped + 0x718) * 0x1c))->Func_76dcb0())
            show = true;
    }
    mode = CAMMODE_59A;
    if (mode == 0x2a || mode == 0x28 || mode == 0x34 || mode == 0x27)
        scope = true;
    if (!*(int*)(ped + 0x71c) && (*(unsigned char*)(*(char**)(ped + 0x480) + 0x34) & 8) &&
        (!(*(CPedIntel**)(ped + 0x47c))->Func_61d310() ||
         !*((char*)(*(CPedIntel**)(ped + 0x47c))->Func_61d310() + 0xe))) {
        short m = CAMMODE_59A;
        if ((m == 0x35 || m == 0x37 || m == 0x41) && *(int*)(ped + 0x530) != 0x3b && *(int*)(ped + 0x530) != 0x39) {
            int w = WEAPON_59A(ped);
            if ((w >= 0x16 && w <= 0x1f) || w == 0x20 || w == 0x21 || w == 0x26 || w == 0x25) {
                if (m == 0x35 && g_bfc4a0)
                    scope = false;
                else
                    scope = true;
            }
        }
    }
    if (!show && !scope && !g_abbe14)
        return;
    RWSTATE_59A(9, 2);
    RWSTATE_59A(8, 0);
    if (scope && (CAMMODE_59A == 0x35 || CAMMODE_59A == 0x37 || CAMMODE_59A == 0x41)) {
        float x = SW * g_bfc054;
        float y = SH * g_bfc050;
        float f = ((CPed*)ped)->GetCrosshairScale();
        if (f == 0.2) {
            Set_59a(rc, x - 1.0f, y - 1.0f, x + 1.0f, y + 1.0f);
            DrawRect(rc, CRGBA_72f340(0xff, 0xff, 0xff, 0xff));
        }
        float w = f * (SW / 640.0) * 64.0;
        float h = SH / 448.0 * 64.0 * f;
        float l = x + w * 0.5 - w;
        float t = y + h * 0.5 - h;
        float r = l + w * 0.5;
        float b = h * 0.5 + t;
        Set_59a(rc, l, t, r, b);
        gScopeSprite_c36310_59a.Func_757ee0(rc, CRGBA_72f340(0xff, 0xff, 0xff, 0xff));
        Set_59a(rc, l + w, t, r, b);
        gScopeSprite_c36310_59a.Func_757ee0(rc, CRGBA_72f340(0xff, 0xff, 0xff, 0xff));
        Set_59a(rc, l, t + h, r, b);
        gScopeSprite_c36310_59a.Func_757ee0(rc, CRGBA_72f340(0xff, 0xff, 0xff, 0xff));
        Set_59a(rc, l + w, t + h, r, b);
        gScopeSprite_c36310_59a.Func_757ee0(rc, CRGBA_72f340(0xff, 0xff, 0xff, 0xff));
    } else if (g_abbe14 == 2 || (CAMMODE_59A != 0x22 && CAMMODE_59A != 0x2a && CAMMODE_59A != 0x29 &&
                                 CAMMODE_59A != 0x2d)) {
        RWSTATE_59A(9, 2);
        float w, h, ox, oy;
        char** tex;
        if (WEAPON_59A(FindPlayerPed(-1)) == 0x2b || WEAPON_59A(FindPlayerPed(-1)) == 0x22 || g_abbe14 == 2) {
            if (WEAPON_59A(FindPlayerPed(-1)) == 0x2b || g_abbe14 == 2) {
                w = SW / 640.0 * 256.0;
                h = SH / 448.0 * 192.0;
            } else {
                w = SW / 640.0 * 210.0;
                h = SH / 448.0 * 210.0;
            }
            oy = ox = 0.0f;
            int model = ((int*)GetWeaponInfo_59a(WEAPON_59A(ped), 1))[3];
            if (model <= 0)
                goto done;
            char* mi = ((char*)gModelInfos_59a[model]);
            int txd = *(short*)(mi + 0xa);
            void** slot = (gTxdPool_d14018_59a[1][txd] & 0x80) ? 0 : (void**)(gTxdPool_d14018_59a[0] + txd * 0xc);
            void* dict = *slot;
            if (!dict)
                goto done;
            tex = FindTextureByKey_59a(dict, AppendKey(*(unsigned*)(mi + 4), "CROSSHAIR"));
        } else {
            if (CAMMODE_59A != 8 && CAMMODE_59A != 0x10 && CAMMODE_59A != 0x28 && CAMMODE_59A != 0x33 &&
                CAMMODE_59A != 0x34)
                goto done;
            w = SW / 640.0 * 24.0;
            h = SH / 448.0 * 24.0;
            ox = SW / 640.0 * 20.0;
            oy = SH / 448.0 * 20.0;
            tex = g_c36314_59a;
        }
        if (tex) {
            RWSTATE_59A(6, 0);
            RWSTATE_59A(2, 3);
            RWSTATE_59A(1, (intptr_t)*tex);
            float z = gNearClip;
            DrawSprite_59a(SW / 2 - w * 0.5 - ox, SH / 2 - h * 0.5 - oy, z + 1.0, w * 0.5, h * 0.5, 0xff, 0xff, 0xff, 0xff,
                           0.01f, 0xff, 0, 0);
            DrawSprite_59a(SW / 2 + w * 0.5 + ox, SH / 2 - h * 0.5 - oy, z + 1.0, w * 0.5, h * 0.5, 0xff, 0xff, 0xff, 0xff,
                           0.01f, 0xff, 1, 0);
            DrawSprite_59a(SW / 2 - w * 0.5 - ox, SH / 2 + h * 0.5 + oy, z + 1.0, w * 0.5, h * 0.5, 0xff, 0xff, 0xff, 0xff,
                           0.01f, 0xff, 0, 1);
            DrawSprite_59a(SW / 2 + w * 0.5 + ox, SH / 2 + h * 0.5 + oy, z + 1.0, w * 0.5, h * 0.5, 0xff, 0xff, 0xff, 0xff,
                           0.01f, 0xff, 1, 1);
            RWSTATE_59A(8, 0);
        }
    } else {
        float w = SW / 640.0 * 64.0;
        float h = SH / 448.0 * 64.0;
        float l = SW / 2 - w * 0.5;
        float t = SH / 2 - h * 0.5;
        float r = w * 0.5 + l;
        float b = t + h * 0.5;
        Set_59a(rc, l, t, r, b);
        gScopeSprite_c36310_59a.Func_757ee0(rc, CRGBA_72f340(0xff, 0xff, 0xff, 0xff));
        Set_59a(rc, l + w, t, r, b);
        gScopeSprite_c36310_59a.Func_757ee0(rc, CRGBA_72f340(0xff, 0xff, 0xff, 0xff));
        Set_59a(rc, l, t + h, r, b);
        gScopeSprite_c36310_59a.Func_757ee0(rc, CRGBA_72f340(0xff, 0xff, 0xff, 0xff));
        Set_59a(rc, l + w, t + h, r, b);
        gScopeSprite_c36310_59a.Func_757ee0(rc, CRGBA_72f340(0xff, 0xff, 0xff, 0xff));
    }
done:
    RWSTATE_59A(10, 5);
    RWSTATE_59A(11, 6);
    RWSTATE_59A(8, 1);
}

extern unsigned char gClockMinutes; // 0xbfd4c6
extern unsigned char gClockHours;   // 0xbfd4c7
extern char* gPed2_c10260_59b;      // 0xc10260 (the second player's ped)
extern unsigned g_c3552c_59b;       // 0xc3552c (last time the breath bar was due)
// fade records (state 0 hidden, 1 shown, 2 fading in, 3 fading out, 5 off; fade 0-1000; shown time)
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
float GetStatModifier_59b(int which);                          // 0x570260
void DrawHealthBar_59b(int player, int x, int y);              // 0x595410
void DrawArmourBar_59b(int player, int x, int y);              // 0x5951d0
void DrawBreathBar_59b(int player, int x, int y);              // 0x5952f0
void DrawWeaponIcon_59b(char* ped, int x, int y, float alpha); // 0x599ee0
void DrawWeaponAmmo_59b(char* ped, int x, int y, float alpha); // 0x595580
// a HUD element's fade: changed values restart the fade-in, shown ones fade out after 10 s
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
                fade += DrivingStatFrameTime();            \
                if (1000.0 < fade) {                       \
                    fade = 1000;                           \
                    state = 1;                             \
                }                                          \
                ALPHA;                                     \
                break;                                     \
            case 3:                                        \
                fade -= DrivingStatFrameTime();            \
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
// the player info: the clock, the health/armour/breath bars, the money and the weapon icon/ammo (for both
// players), each faded in when its value changes
struct CRGBAOut_59b {
    unsigned char r, g, b, a;
}; // a colour out-parameter (no ctor)
// 0x59b2f0
void Func_59b2f0() {
    unsigned short gxt[100];
    char str[200];
    char* ped = *(char**)gPlayersB_c100d0_59a[gPlayerIndex];
    if (gD_c35530 == 1) {
        Font_736e90(0, 0);
        FontSetScale(SW / 640.0 * 0.550000011920929, SH / 448.0 * 1.100000023841858);
        Font_736e80(0);
        Font_736d30(3);
        Font_736ef0(2);
        Font_736d90(0.0f);
        Font_736e60(2);
        Font_736db0(CRGBA_72f340(0, 0, 0, 0xff));
        sprintf(str, "%02d:%02d", gClockHours, gClockMinutes);
        AsciiToGxt_597(str, gxt);
        CRGBAOut_59b c;
        FontSetColor(*gHudColours_c3633c.Get((CRGBA_72f340*)&c, 4));
        PrintString(SW - SW / 640.0 * 32.0, SH / 448.0 * 22.0, (const char*)gxt);
        Font_736e60(0);
    }

    int id = gPlayerIndex;
    int state = g_c35564, fade = g_c35568, time = g_c3556c;
    int health = *(int*)(gPlayersB_c100d0_59a[id] + 0xe4);
    if (health != g_c35570) {
        FADERESET_59B(state, fade, time)
        FADESTEP_59B(state, fade, time, (void)0, (void)0)
        g_c35570 = health;
    } else {
        FADESTEP_59B(state, fade, time, (void)0, (void)0)
    }
    g_c35568 = fade;
    g_c3556c = time;
    g_c35564 = state;
    if (state) {
        DrawHealthBar_59b(id, (int)(SW - SW / 640.0 * 141.0), (int)HudOffsetY_597(gPlayerIndex, SH / 448.0 * 77.0, 10));
        if (gPed2_c10260_59b)
            DrawHealthBar_59b(1, (int)(SW - SW / 640.0 * 141.0),
                              (int)HudOffsetY_597(1, HudOffsetY_597(gPlayerIndex, SH / 448.0 * 194.0, 12), 12));
        unsigned char p = gPlayerIndex;
        DrawArmourBar_59b(p, (int)(SW - SW / 640.0 * 94.0), (int)HudOffsetY_597(p, SH / 448.0 * 48.0, 3));
        if (gPed2_c10260_59b)
            DrawArmourBar_59b(1, (int)(SW - SW / 640.0 * 94.0),
                              (int)HudOffsetY_597(1, HudOffsetY_597(gPlayerIndex, SH / 448.0 * 164.0, 12), 12));
        bool breath = false, breath2 = false;
        char* v;
        if ((*(CPedIntel**)(ped + 0x47c))->GetTaskSwim() ||
            ((*(unsigned*)(ped + 0x46c) & 0x100) && (v = *(char**)(ped + 0x58c)) && (*(unsigned*)(v + 0x40) & 0x100) &&
             (*(unsigned char*)(v + 0x42b) & 0x40)) ||
            (GetStatModifier_59b(8) > *(float*)(*(char**)(ped + 0x480) + 0x44) &&
             g_c3552c_59b + 500 > (unsigned)gD_c0fd74)) {
            breath = true;
            g_c3552c_59b = gD_c0fd74;
        }
        if (gPed2_c10260_59b &&
            ((*(CPedIntel**)(gPed2_c10260_59b + 0x47c))->GetTaskSwim() ||
             ((*(unsigned*)(gPed2_c10260_59b + 0x46c) & 0x100) && (v = *(char**)(gPed2_c10260_59b + 0x58c)) &&
              (*(unsigned*)(v + 0x40) & 0x100) && (*(unsigned char*)(v + 0x42b) & 0x40)) ||
             GetStatModifier_59b(8) > *(float*)(*(char**)(gPed2_c10260_59b + 0x480) + 0x44))) {
            breath2 = true;
            g_c3552c_59b = gD_c0fd74;
        }
        if (breath) {
            unsigned char p = gPlayerIndex;
            DrawBreathBar_59b(p, (int)(SW - SW / 640.0 * 94.0), (int)HudOffsetY_597(p, SH / 448.0 * 62.0, 6));
        }
        if (breath2 && gPed2_c10260_59b)
            DrawBreathBar_59b(1, (int)(SW - SW / 640.0 * 94.0),
                              (int)HudOffsetY_597(1, HudOffsetY_597(gPlayerIndex, SH / 448.0 * 179.0, 12), 12));
    }

    float alpha = 255.0f;
    int money = *(int*)(gPlayersB_c100d0_59a[gPlayerIndex] + 0xbc);
    state = g_c35554, fade = g_c35558, time = g_c3555c;
    if (g_c35560 != money) {
        FADERESET_59B(state, fade, time)
        FADESTEP_59B(state, fade, time, alpha = 255.0f, alpha = fade / 1000.0 * 255.0)
        g_c35554 = state;
        g_c3555c = time;
        g_c35558 = fade;
        FADECLAMP_59B(alpha)
        g_c35560 = money;
    } else {
        FADESTEP_59B(state, fade, time, alpha = 255.0f, alpha = fade / 1000.0 * 255.0)
        g_c35554 = state;
        g_c3555c = time;
        g_c35558 = fade;
        FADECLAMP_59B(alpha)
    }
    if (state) {
        unsigned char a;
        CRGBAOut_59b c;
        if (money >= 0) {
            a = (unsigned char)alpha;
            FontSetColor(*gHudColours_c3633c.GetRGB((CRGBA_72f340*)&c, 1, a));
            int m = *(int*)(gPlayersB_c100d0_59a[gPlayerIndex] + 0xbc);
            sprintf(str, "$%08d", m < 0 ? -m : m);
        } else {
            a = (unsigned char)alpha;
            FontSetColor(*gHudColours_c3633c.GetRGB((CRGBA_72f340*)&c, 0, a));
            int m = *(int*)(gPlayersB_c100d0_59a[gPlayerIndex] + 0xbc);
            sprintf(str, "-$%07d", m < 0 ? -m : m);
        }
        AsciiToGxt_597(str, gxt);
        Font_736e80(0);
        Font_736e90(0, 0);
        FontSetScale(SW / 640.0 * 0.550000011920929, SH / 448.0 * 1.100000023841858);
        Font_736ef0(2);
        Font_736d90(0.0f);
        Font_736d30(3);
        Func_736e40(0);
        Font_736e60(2);
        Font_736db0(CRGBA_72f340(0, 0, 0, a));
        PrintString(SW - SW / 640.0 * 32.0, HudOffsetY_597(gPlayerIndex, SH / 448.0 * 89.0, 12),
                    (const char*)gxt);
        Font_736e60(0);
    }

    alpha = 255.0f;
    state = g_c35534, fade = g_c35538, time = g_c3553c;
    if (g_c35540 != WEAPON_59A(ped)) {
        FADERESET_59B(state, fade, time)
        FADESTEP_59B(state, fade, time, alpha = 255.0f, alpha = fade / 1000.0 * 255.0)
        g_c35534 = state;
        g_c3553c = time;
        g_c35538 = fade;
        FADECLAMP_59B(alpha)
        g_c35540 = WEAPON_59A(ped);
    } else {
        FADESTEP_59B(state, fade, time, alpha = 255.0f, alpha = fade / 1000.0 * 255.0)
        g_c35534 = state;
        g_c3553c = time;
        g_c35538 = fade;
        FADECLAMP_59B(alpha)
    }
    float a = alpha;
    if (state) {
        float sw = (float)SW;
        DrawWeaponIcon_59b(ped, (int)(sw - (sw / 640.0 * 32.0 + sw / 5.765999794006348)), (int)(SH / 448.0 * 20.0), a);
        if (char* p2 = gPed2_c10260_59b)
            DrawWeaponIcon_59b(p2, (int)(SW - (SW / 640.0 * 32.0 + 111.0)),
                               (int)HudOffsetY_597(gPlayerIndex, SH / 448.0 * 138.0, 12), a);
        sw = (float)SW;
        DrawWeaponAmmo_59b(ped, (int)(sw - (sw / 640.0 * 32.0 + sw / 5.765999794006348) + sw / 640.0 * 47.0 * 0.5),
                           (int)(SH / 448.0 * 20.0 + SH / 448.0 * 43.0), a);
        if (char* p2 = gPed2_c10260_59b) {
            sw = (float)SW;
            DrawWeaponAmmo_59b(p2,
                               (int)(sw - (sw / 640.0 * 32.0 + sw / 5.765999794006348) + sw / 640.0 * 47.0 * 0.5),
                               (int)HudOffsetY_597(gPlayerIndex, SH / 448.0 * 138.0 + SH / 448.0 * 43.0, 12), a);
        }
    }
}
#undef FADERESET_59B
#undef FADESTEP_59B
#undef FADECLAMP_59B

extern char g_c3396b;         // 0xc3396b
extern char g_c33959_59c;     // 0xc33959
extern char g_c354d2_59c;     // 0xc354d2
extern char g_c35528_59c;     // 0xc35528
extern char g_c35529_59c;     // 0xc35529
extern char g_c36302;         // 0xc36302
extern char g_c36339_59c;     // 0xc36339
extern char g_c3647b;         // 0xc3647b
extern char g_c35de8_59c;     // 0xc35de8
extern int g_bfc07c;          // 0xbfc07c (frame of the last draw)
extern int gFrameCounter_59c; // 0xc0fd40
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
bool Func_444250();           // 0x444250
CPad* GetPad_59c(int i);      // 0x550530
// the HUD draw (behavioural): render states, then the HUD parts unless a cutscene / menu flag is set
// 0x59c440
void Func_59c440() {
    if (g_abaa48 == 1 || g_d16229 || g_c3396b || g_bfc07c == gFrameCounter_59c)
        return;
    (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(9, 1);
    (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(0xc, 0);
    (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(0xe, 0);
    (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(10, 5);
    (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(0xb, 6);
    (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(0xc, 1);
    (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(9, 2);
    (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(2, 3);
    (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(1, 0);
    (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(7, 1);
    (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(0x1d, 5);
    (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(0x1e, 0);
    if (!g_bfc485) {
        Func_59a7f0();
        if (g_c33959_59c && g_abbe20) {
            Func_59b2f0();
            Func_59a0f0();
        }
        if (!g_c354d2_59c)
            Func_597240();
        Func_597560();
    }
    if (!g_c35528_59c && !g_bfc485) {
        if (GetPad_59c(0)->Func_5512e0(FindPlayerPed(-1)) && !Func_560da0(-1, false)) {
            g_c36302 = 1;
            Func_595890();
        } else {
            g_c36302 = 0;
            Func_5966f0();
        }
        if (Func_444250() && !g_c36302) {
            Func_596520();
            if (!g_c36339_59c) {
                SetHelpMessage(gText_949960.Get("SKIP_1"), 1, 0, 0);
                g_c36339_59c = 1;
            }
        } else
            g_c36339_59c = 0;
    }
    if (g_c35529_59c == 1 && !g_bfc485)
        DrawBlipMarkers();
    if (gUserPause)
        return;
    if (!g_c35de8_59c) {
        if (g_c3647b)
            Func_59f6f0(-99);
        Func_5985a0(1);
    }
    if (g_abb8eb)
        Func_598790();
    Func_597b40();
    Func_5992a0(1);
    Func_598c10();
    Func_599020();
}

// colour i as 0xRRGGBBFF (the original sums three alpha-ored parts, so b gains 2: kept)
// 0x59c6c0
unsigned CHudColours_c3633c::GetIntColour(unsigned char i) {
    unsigned char* e = (unsigned char*)this + i * 4;
    return (e[1] << 16 | 0xff) + (e[2] << 8 | 0xff) + (e[0] << 24 | 0xff);
}

// HUD colour table at 0xc3633c: 4-byte RGBA entries
// 0x59c7a0
CRGBA_72f340* CHudColours_c3633c::Get(CRGBA_72f340* out, unsigned char i) {
    unsigned char* e = (unsigned char*)this + i * 4;
    out->CRGBA_72f340::CRGBA_72f340(e[0], e[1], e[2], e[3]);
    return out;
}

// colour i with the given alpha
// 0x59c7d0
CRGBA_72f340* CHudColours_c3633c::GetRGB(CRGBA_72f340* out, unsigned char i, unsigned char a) {
    unsigned char* e = (unsigned char*)this + i * 4;
    out->CRGBA_72f340::CRGBA_72f340(e[0], e[1], e[2], a);
    return out;
}

// 0x59c690
CRGBA_72f340* CHudColours_c3633c::Func_59c690(unsigned char a0, char a1, char a2, char a3, char a4) {
    CRGBA_72f340* e = (CRGBA_72f340*)((unsigned char*)this + a0 * 4);
    e->r = a1;
    e->g = a2;
    e->b = a3;
    e->a = a4;
    return e;
}

// The current loading screen over the whole window (5 pixels of overscan). While fading: either a
// cross-fade from the previous screen or a black rect whose alpha follows the fade.
// 0x59c870
void Func_59c870() {
    Sprite2dInitPerFrame();
    CRect rc;
    rc.left = -5.0f;
    rc.top = -5.0f;
    rc.right = (float)(gField_ca3db0 + 5);
    rc.bottom = (float)(gScreenH + 5);
    CRGBA_72f340 c(0xff, 0xff, 0xff, 0xff);
    (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(2, 3);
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
extern "C" void __movsb(unsigned char*, const unsigned char*, size_t);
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

extern char gLoadingTitle_c363d8[0x50]; // 0xc363d8
extern char gLoadingText_c36388[0x50];  // 0xc36388
// loading screen texts (GXT copies)
// 0x59cb00
void SetLoadingText_59cb00(const char* title, const char* text) {
    if (title) {
        GxtStrcpy_735c40(title, gLoadingTitle_c363d8);
    } else {
        gLoadingTitle_c363d8[0] = 0;
    }
    if (text) {
        GxtStrcpy_735c40(text, gLoadingText_c36388);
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

extern bool gLoadingInited; // 0xc36428
extern char g_c36429;       // 0xc36429
extern char g_c3642a;       // 0xc3642a
extern float g_c36438;      // 0xc36438
extern float g_c3643c;      // 0xc3643c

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

void DrawBarChart_758200(float x, float y, unsigned short width, unsigned char height, float progress,
                         signed char shadow, char showPercent, char border, CRGBA_72f340 color,
                         CRGBA_72f340 bg); // 0x758200
extern char g_c3642d_59c;                  // 0xc3642d
extern float gLoadingProgress;             // 0xc36440
extern float gLoadingBarTime_c36448;       // 0xc36448: when the bar first showed
extern float g_c3643c;                     // 0xc3643c
// loading progress bar (HUD colour 4) at the bottom left
// 0x59cc50
void Func_59cc50() {
    CRGBA_72f340 t(0, 0, 0, 0);
    CRGBA_72f340 c(0, 0, 0, 0);
    c.r = gHudColours_c3633c.Get(&t, 4)->r;
    c.g = gHudColours_c3633c.Get(&t, 4)->g;
    c.b = gHudColours_c3633c.Get(&t, 4)->b;
    float kx = (float)gField_ca3db0 / (float)640.0;
    float x = (float)50.0 * kx;
    float ky = (float)gScreenH / (float)448.0;
    float y = (float)gScreenH - (float)40.0 * ky;
    int w = (int)(kx * 180.0);
    int h = (int)(ky * 10.0);
    c.a = 0xff;
    if (g_c3642d_59c || !(gLoadingProgress > 0.0f) || !(gLoadingProgress < 100.0f))
        return;
    DrawBarChart_758200(x, y, (unsigned short)w, (unsigned char)h, gLoadingProgress, 0, 0, 1, c,
                        CRGBA_72f340(0, 0, 0, 0));
    if (gLoadingBarTime_c36448 == 0.0f)
        gLoadingBarTime_c36448 = (float)Func_637260() / (float)1000.0 - g_c3643c;
}

// one loading screen frame
extern char g_c36378[]; // 0xc36378
// 0x59cae0
void Func_59cae0(const char* text) { strcpy(g_c36378, text); }

// 0x59ce60
void RenderLoadingScreen_59ce60(int unused) {
    if (!RwCameraBeginUpdate(((char*)gRwCamera)))
        return;
    Func_7615a0();
    (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(0xc, 1);
    Func_59c870();
    if (gLoadingScreenIndex > 0 && (!gLoadingFading || gLoadingScreenIndex != 1))
        Func_59cc50();
    RwCameraEndUpdate(((char*)gRwCamera));
    Func_637290(((char*)gRwCamera));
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
extern bool gLoadingInited; // 0xc36428
// (audio: loading music fade)
extern CAudioEngine gAudio_93c998_59d; // 0x93c998
void RemoveTxdSlot(int slot);          // 0x766310
// 0x59c820
void FreeLoadingSprites_54b(int unused) {
    gLoadingInited = false;
    for (int i = 0; i < 7; ++i)
        if (gLoadingSprites[i].texture)
            gLoadingSprites[i].Delete();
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
            gAudio_93c998_59d.ServiceLoadingTune(gField_c3642f ? (255.0f - gLoadingAlpha) / 255.0f : 1.0f);
        RenderLoadingFrame();
    }
    gLoadingAlpha = 0xff;
    RenderLoadingFrame();
    gField_c3642e = false;
    gLoadingFading = false;
    if (last) {
        gLoadingInited = false;
        for (int i = 0; i < 7; i++)
            if (gLoadingSprites[i].texture)
                gLoadingSprites[i].Delete();
        int slot = FindTxdSlot("loadscs");
        if (slot != -1) {
            RemoveTxd(slot);
            RemoveTxdSlot(slot);
        }
    }
}

extern int gLoadingCount_940a08; // 0x940a08: loading steps so far (0x8c in all)
extern int gLoadingFirst_940a0c; // 0x940a0c: step of the first screen change, -1 before
extern float gLoadingProgress;   // 0xc36440: percent
extern float gLoadingLastTime;   // 0xc3644c: seconds
DWORD GetTimeMsPrecise();        // 0x779260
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
    float t = (float)GetTimeMsPrecise() / (float)1000.0;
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
extern char* gMenus_c36470[2];   // 0xc36470
extern char gMenuUsed_c36478[2]; // 0xc36478
void Func_59ea50_59f(unsigned char menu, char a, char b, char c, char d, char e, char f, char g, char h, char i,
                     char j, char k, char l); // 0x59ea50 (rows enabled)
void Func_59f170_59f(unsigned char menu);     // 0x59f170
extern char gActiveScriptMenu;                // 0xc3647a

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
        return gMenus_c36470[menu][0x416];
    return (char)0x9d;
}

// 0x59d7f0
char Func_59d7f0_8d7(int id) {
    unsigned char menu = (unsigned char)id;
    if (gMenuUsed_c36478[menu])
        return gMenus_c36470[menu][0x415];
    return (char)0x9d;
}

// 0x59eca0
void Func_59eca0(unsigned char menu, unsigned char row, char flag) {
    gMenus_c36470[menu][row + 0x3e2] = flag;
    gMenus_c36470[menu][row + 0x3d6] = 1;
}

// 0x59ed20
void Func_59ed20(unsigned char menu, char value) { gMenus_c36470[menu][0x3f9] = value; }

// 0x59ed40
void Func_59ed40(unsigned char menu, float* x, float* y) {
    *x = *(float*)(gMenus_c36470[menu] + 0x40c);
    *y = *(float*)(gMenus_c36470[menu] + 0x410);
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
    char* m = gMenus_c36470[menu];
    COPY_OR_EMPTY(m + 0x3a4 + col * 10, head);
    char* lab = m + 0x41 + col * 0x78;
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
        *(int*)(m + 0x224 + col * 0x30 + r * 4) = -1;
        *(int*)(m + 0x2e4 + col * 0x30 + r * 4) = -1;
    }
    if (col)
        return;
    m[0x3f6] = 0;
    char n = 0;
    for (int r = 0; r < 12; r++) {
        n++;
        if (m[0x41 + r * 10]) {
            m[0x3f6] += n;
            n = 0;
        }
    }
}

// 0x59f0e0
void Func_59f0e0_9db(unsigned char menu, unsigned char col, unsigned short width) {
    *(float*)(gMenus_c36470[menu] + 0x3fc + col * sizeof(float)) = width;
}

// 0x59f110
void Func_59f110_8d6(unsigned char menu, unsigned char col, unsigned char value) {
    gMenus_c36470[menu][col + 0x3ee] = value;
}

// 0x59f130
void Func_59f130(unsigned char menu, unsigned char col, unsigned char value) {
    gMenus_c36470[menu][col + 0x3f2] = value;
}

// 0x59f150
void Func_59f150_90e(unsigned char menu, unsigned char value) {
    gMenus_c36470[menu][0x415] = value;
}

// 0x59f330
unsigned char Func_59f330_a22(unsigned char menu, unsigned char index) {
    return (unsigned char)gMenus_c36470[menu][index];
}

// a new script menu (id = the count 0xc3647b): type 0 a list (title, up to 4 columns of width w), type 1 a
// grid (cols x cols, at most 8); other types only take a slot
// 0x59f3d0
char Func_59f3d0(unsigned char type, const char* title, float x, float y, float w, unsigned char cols, char interactive,
                 char background, char align) {
    unsigned char id = (unsigned char)g_c3647b;
    gMenus_c36470[id] = (char*)::operator new(0x418);
    gMenuUsed_c36478[id] = 1;
    gMenus_c36470[id][0x40] = type;
    switch (type) {
        case 0: {
            gMenus_c36470[id][0x3f6] = 0;
            gMenus_c36470[id][0x3f7] = cols < 4 ? cols : 4;
            gMenus_c36470[id][0x415] = 0;
            gMenus_c36470[id][0x3f8] = interactive;
            gMenus_c36470[id][0x3f9] = 1;
            *(float*)(gMenus_c36470[id] + 0x40c) = x;
            *(float*)(gMenus_c36470[id] + 0x410) = y;
            gMenus_c36470[id][0x414] = background != 0;
            if (title)
                strcpy(gMenus_c36470[id] + 0x3cc, title);
            else
                gMenus_c36470[id][0x3cc] = 0;
            gMenus_c36470[id][0x416] = (char)0x9d;
            Func_59ea50_59f(id, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1);
            int k = 0;
            for (int c = 0; c < 4; c++) {
                *(float*)(gMenus_c36470[id] + 0x3fc + c * 4) = w;
                gMenus_c36470[id][0x3ee + c] = align;
                gMenus_c36470[id][0x3f2 + c] = (char)0xff;
                gMenus_c36470[id][0x3a4 + c * 10] = 0;
                for (int r = 0; r < 12; r++, k += 10) {
                    gMenus_c36470[id][0x41 + k] = 0;
                    gMenus_c36470[id][0x3e2 + r] = 0;
                }
            }
            break;
        }
        case 1:
            *(float*)(gMenus_c36470[id] + 0x3fc) = w;
            gMenus_c36470[id][0x414] = background != 0;
            gMenus_c36470[id][0x3f8] = interactive;
            gMenus_c36470[id][0x3f9] = 1;
            gMenus_c36470[id][0x3f7] = cols < 8 ? cols : 8;
            *(float*)(gMenus_c36470[id] + 0x40c) = x;
            *(float*)(gMenus_c36470[id] + 0x410) = y;
            gMenus_c36470[id][0x416] = (char)0x9d;
            gMenus_c36470[id][0x415] = 0;
            gMenus_c36470[id][0x3f6] = (char)(gMenus_c36470[id][0x3f7] * gMenus_c36470[id][0x3f7]);
            Func_59f170_59f(id);
            break;
    }
    g_c3647b++;
    return id;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_9409b4; // 0x9409b4
// 0x89af40 target: ??__Eg_c3392c@@YAXXZ
float g_c3392c = g_9409b4 * 10.0; // 0xc3392c
extern float g_9409e0;            // 0x9409e0
// 0x89b130 target: ??__Eg_c354b4@@YAXXZ
float g_c354b4 = g_9409e0 * 10.0; // 0xc354b4
extern float g_9409fc;            // 0x9409fc
// 0x89b150 target: ??__Eg_c36308@@YAXXZ
float g_c36308 = g_9409fc * 10.0; // 0xc36308
extern float g_940a1c;            // 0x940a1c
// 0x89b260 target: ??__Eg_c36450@@YAXXZ
float g_c36450 = g_940a1c * 10.0; // 0xc36450

// 0x89b170 target: ??__Eg_c3630c@@YAXXZ
// 0x89d830 target: ??__Fg_c3630c@@YAXXZ
CStatic_756970 g_c3630c[6]; // 0xc3630c
// 0x89b280 target: ??__Eg_c36454@@YAXXZ
// 0x89d870 target: ??__Fg_c36454@@YAXXZ
CStatic_756970 g_c36454[7]; // 0xc36454

// ---- bulk pass (agent 5): the rest of the unit, address order ----
extern char g_bfe9b0[]; // 0xbfe9b0 scratch string buffer
extern short g_c0076c;  // 0xc0076c (pad state, see 0x591590)
extern short g_c004fc;  // 0xc004fc
extern short g_c0078a;  // 0xc0078a
extern short g_c0051a;  // 0xc0051a
void Func_737b80();     // 0x737b80 (jumps to 0x737150, RenderFontBuffer)
void Func_77aa40();     // 0x77aa40
void Func_552d70();     // 0x552d70

// the menu manager's ctor
// 0x588010
CClass_c33938::CClass_c33938() {
    (*(unsigned char*)&this->pad_e5[1]) = 0;
    (*(unsigned char*)&this->field_1ada) = 0;
    (*(short*)&this->pad_1b06) = 0;
    this->field_d8 = 0;
    Func_587770(0x1b);
    Func_587770(0x24);
    (*(int*)&this->pad_e8[0]) = 0;
    (*(int*)&this->pad_e8[4]) = 0;
    this->field_1ae4 = 0;
    (*(int*)&this->pad_53[41]) = 9;
    this->field_a8 = 0;
    (*(unsigned char*)&this->field_cc) = 0;
    g_bfc063 = 1;
    (*(int*)&this->pad_b3[5]) = (*(int*)&this->pad_dc[0]);
    (*(int*)&this->pad_8d[3]) = 0;
    (*(unsigned char*)&this->pad_e5[0]) = 1;
    (*(int*)&this->pad_b3[9]) = (*(int*)&this->pad_dc[4]);
    this->field_1af4 = 0;
    this->field_1af8 = 0;
    (*(unsigned char*)&this->pad_b3[1]) = 0;
    this->field_1afc = 0x10;
    (*(int*)&this->pad_28[4]) = 0;
    (*(unsigned char*)&this->pad_28[12]) = 0;
    Func_587770(3);
    Func_587770(4);
    char track = (char)RandomTrackIndex(1, 0xd);
    (*(float*)&this->pad_0[4]) = 150.0f;
    (*(unsigned char*)&this->field_52) = track;
    (*(float*)&this->pad_53[17]) = 300.0f;
    (*(short*)&this->pad_53[7]) = 0;
    (*(float*)&this->pad_53[21]) = 320.0f;
    (*(unsigned char*)&this->field_e7) = 0;
    (*(int*)&this->pad_53[45]) = 0;
    (*(short*)&this->field_84) = 0;
    (*(float*)&this->pad_53[25]) = 224.0f;
    (*(int*)&this->pad_85[3]) = 0;
    (*(short*)&this->pad_28[9]) = 0;
    (*(unsigned char*)&this->pad_28[11]) = 0;
    (*(unsigned char*)&this->pad_53[9]) = 0;
    (*(short*)&this->pad_53[12]) = 0;
    (*(unsigned char*)&this->pad_e8[8]) = 0;
    (*(unsigned char*)&this->pad_0[0]) = 1;
    (*(int*)&this->pad_28[16]) = -1;
    (*(unsigned char*)&this->pad_0[32]) = 1;
}

extern char gMessagePages_940a28[][0xe2]; // 0x940a28 the menu pages (0xe2 each): title key +0, text key +0xb, +0x26 flags
// a message page: switched to, its title / text keys set (pages 0x14 / 0x15 get their flags)
// 0x58a600
void CClass_c33938::Func_58a600(int page, const char* title, const char* text) {
    Func_587310(page);
    switch ((char)page) {
        case 0x14:
            gMessagePages_940a28[(signed char)(*(unsigned char*)&this->pad_158[1])][0x26] = 1;
            break;
        case 0x15:
            gMessagePages_940a28[(signed char)(*(unsigned char*)&this->pad_158[1])][0x26] = 0x10;
            break;
    }
    strncpy(gMessagePages_940a28[(signed char)(*(unsigned char*)&this->pad_158[1])], title, 8);
    strncpy(gMessagePages_940a28[(signed char)(*(unsigned char*)&this->pad_158[1])] + 0xb, text, 8);
}

// a whole-screen message box frame (optionally on black); unless inFrame, only when the camera update begins
// 0x58cfd0
void CClass_c33938::ShowMessage_58cfd0(const char* key, char black, char inFrame) {
    if (!inFrame) {
        if (!RsCameraBeginUpdate(((char*)gRwCamera)))
            return;
        if (black) {
            CRect r;
            r.left = 0.0f;
            r.top = 0.0f;
            r.right = (float)gField_ca3db0;
            r.bottom = (float)gScreenH;
            DrawRect(r, CRGBA_72f340(0, 0, 0, 0xff));
        }
    }
    Func_7569a0();
    Sprite2dInitPerFrame();
    Func_737110();
    Func_7615a0();
    CRGBA_72f340 white(0xff, 0xff, 0xff, 0xff); // named: gives the original's stack slot
    if (black) {
        CRect r;
        r.left = 0.0f;
        r.top = 0.0f;
        r.right = (float)gField_ca3db0;
        r.bottom = (float)gScreenH;
        DrawRect(r, CRGBA_72f340(0, 0, 0, 0xff));
    }
    Func_587c90(key, -99);
    Func_737b80();
}

// the menu manager's dtor
// 0x58d0c0
CClass_c33938::~CClass_c33938() {
    Func_5882f0();
}

extern int g_ca3dbc; // 0xca3dbc (0: no CD)
// no game disc: the "NO_PCCD" message for a frame; a click sets +0x58 and posts event 0x1e
// 0x590410
void CClass_c33938::Func_590410() {
    Func_54da10(0, 0, 0, 0, 0, 0, 0);
    if (g_ca3dbc)
        return;
    Func_77aa40();
    Func_552d70();
    ShowMessage_58cfd0("NO_PCCD", 1, 0);
    Func_737b80();
    Func_54dbc0();
    GetPad_5874d0(0);
    if (g_c00748 && !g_c004d8) {
        (*(unsigned char*)&this->pad_53[5]) = 1;
        Func_637a10(0x1e, 0);
    }
}

// the selected mission pack's script and text exist; else "NO_PAK" until a key / click, pack 0
// 0x591590
bool CClass_c33938::CheckMissionPackValidMenu() {
    SetUserFilesWorkDir();
    sprintf(g_bfe9b0, "MPACK//MPACK%d//SCR.SCM", g_bffbe0);
    FILE* scr = FileOpen(g_bfe9b0, "rb");
    sprintf(g_bfe9b0, "MPACK//MPACK%d//TEXT.GXT", g_bffbe0);
    FILE* txt = FileOpen(g_bfe9b0, "rb");
    SetWorkDir("");
    if ((intptr_t)scr > 0) {
        FileClose(scr);
        if ((intptr_t)txt > 0) {
            FileClose(txt);
            return true;
        }
    } else if ((intptr_t)txt > 0) {
        FileClose(txt);
    }
    Func_57a900();
    for (;;) {
        Func_77aa40();
        Func_552d70();
        ShowMessage_58cfd0("NO_PAK", 1, 0);
        Func_54da10(0, 0, 0, 0, 0, 0, 0);
        Func_54dbc0();
        GetPad_5874d0(0);
        if (g_c0076c && !g_c004fc || g_c0078a && !g_c0051a)
            break;
        CPad_5874d0* pad = GetPad_5874d0(0);
        if (*(short*)(pad->data + 0x20) && !*(short*)(pad->data + 0x50))
            break;
    }
    Func_57a910();
    g_bffbe0 = 0;
    Func_586f50();
    (*(unsigned char*)&this->pad_28[11]) = 0;
    return false;
}

extern char g_c35fe8_594;       // 0xc35fe8
extern char g_9e3aa4_594;       // 0x9e3aa4
extern char gArr_c355a8[0x190]; // 0xc355a8
extern char gArr_c35738[0x190]; // 0xc35738
extern char gArr_c358c8[0x190]; // 0xc358c8
// a help message (text key) shown for time ms (sign '+'/'-' in front), unless the same one is up
// 0x594e20
void Func_594e20(char plus, short a, float b, float time) {
    if (g_c35fe8_594 || g_9e3aa4_594 || g_abaa48 == 1 || g_bd6f3e)
        return;
    memset(gArr_c355a8, 0, 400);
    memset(gArr_c35738, 0, 400);
    memset(gArr_c358c8, 0, 400);
    if (gHelpState && GxtStrncmp(gArr_c358c8, gArr_c355a8, 400))
        return;
    memset(gArr_c35738, 0, 400);
    gW_c35598 = a;
    g_c35590 = b;
    gHelpState = 0;
    gB_c35596 = 0;
    gB_c3552b = 0;
    gW_c35594 = (unsigned short)time; // original: inline fistp dword + 16-bit store; (unsigned char) inlines but truncates
    short* sg = (short*)g_bfe9b0;
    if (plus)
        *sg = '+';
    else
        *sg = '-';
    GxtStrcpy_735c40(g_bfe9b0, gArr_c358c8);
}

void Func_6cb670(char* s); // 0x6cb670
// a help message from a text with a number inserted; quick: also kept as the previous / permanent one
// 0x594f60
void Func_594f60(const char* text, int number, unsigned char a, char quick) {
    char buf[0x320];
    if (g_c35fe8_594 || g_9e3aa4_594 || g_abaa48 == 1 || g_bd6f3e)
        return;
    InsertNumbers(text, number, -1, -1, -1, -1, -1, buf);
    Func_6cb670(buf);
    GxtStrncpy(gArr_c358c8, buf, 400);
    ExpandKeyTokens(gArr_c358c8);
    memset(gArr_c35738, 0, 400);
    if (!quick) {
        gHelpState = 0;
    } else {
        gHelpState = 1;
        GxtStrncpy(gArr_c355a8, gArr_c358c8, 400);
        GxtStrncpy(gArr_c35738, gArr_c358c8, 400);
    }
    g_c35590 = 0.0f;
    gB_c3552b = quick;
    gB_c35596 = a;
    gW_c35598 = 0;
    gW_c35594 = 0x3e8;
}

extern float gF100_8a2228; // 0x8a2228
// the player's breath bar (flashing when item 10 flashes)
// 0x5952f0
void Func_5952f0(int player, int x, int y) {
    if (gFlashItem == 10 && !(gFrameCounter_c0fd40_595 & 8))
        return;
    unsigned char cbuf[4];                                                                     // the original passes the out buffer uninitialised
    double breath = *(float*)(*(char**)(*(char**)gPlayers_c100d0_595[player] + 0x480) + 0x44); // ped's player data, breath
    float f = (float)(breath / GetStatModifier_595(8));
    DrawBarChart_595((float)x, (float)y, (unsigned short)(int)(gField_ca3db0 / 640.0 * 62.0),
                     (unsigned char)(int)(gScreenH / 448.0 * 9.0), f * 100.0, 0, 0, 1,
                     *gHudColours_c3633c.Get((CRGBA_72f340*)cbuf, 3), CRGBA_72f340(0, 0, 0, 0));
}

extern CSprite_757ee0 gSprite_c36320; // 0xc36320
// the "FEC_TSK" box at the bottom left
// 0x596520
void Func_596520() {
    {
        CRect r;
        r.left = gField_ca3db0 / 640.0 * 54.0;
        r.top = gScreenH - 104.0 * (gScreenH / 448.0) - 85.0 * (gScreenH / 448.0);
        r.right = gField_ca3db0 / 640.0 * 54.0 + gField_ca3db0 / 640.0 * 64.0;
        r.bottom = gScreenH - 104.0 * (gScreenH / 448.0) - 85.0 * (gScreenH / 448.0) + 64.0 * (gScreenH / 448.0);
        gSprite_c36320.Func_757ee0(r, CRGBA_72f340(0xff, 0xff, 0xff, 0xff));
    }
    Font_736e90(0, 0);
    FontSetScale(gField_ca3db0 / 640.0 * 0.3, gScreenH / 448.0 * 0.7);
    Font_736ef0(0);
    Font_736d80((float)gField_ca3db0);
    Font_736e80(1);
    Font_736e60(1);
    Font_736db0(CRGBA_72f340(0, 0, 0, 0xff));
    Font_736d30(2);
    unsigned char cbuf[4];
    FontSetColor(*gHudColours_c3633c.Get((CRGBA_72f340*)cbuf, 4));
    double yy = gScreenH / 448.0;
    double xx = gField_ca3db0 / 640.0;
    char* s = gText_949960.Get("FEC_TSK");
    PrintString(xx * 64.0 * 0.5 + xx * 54.0, (gScreenH - 104.0 * yy - yy * 85.0 + 64.0 * yy) - (yy + yy), s);
}

unsigned DrivingStatFrameTime(); // 0x41cbe0
// the fade of a HUD item (0 weapon, 1 health/armour/breath, 2 money, 3 wanted): state (0 off, 1 shown,
// 2 fading in, 3 fading out, 5 forced), timer, shown time; force fades it in; the alpha (0-255)
// 0x599c70
float Func_599c70(int item, int force) {
    int shown, state, timer;
    float alpha = 255.0f;
    switch (item) {
        case 0:
            shown = gD_c3554c;
            state = gD_c35544;
            timer = gD_c35548;
            break;
        case 1:
            shown = g_c3556c;
            state = g_c35564;
            timer = g_c35568;
            break;
        case 2:
            shown = g_c3555c;
            state = g_c35554;
            timer = g_c35558;
            break;
        case 3:
            shown = g_c3553c;
            state = g_c35534;
            timer = g_c35538;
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
        timer += DrivingStatFrameTime();
        if ((float)timer >= 1000.0) {
            timer = 1000;
            state = 1;
        }
        alpha = (float)(timer / 1000.0 * 255.0);
    } else if (state == 3) {
        timer -= DrivingStatFrameTime();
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
            gD_c35544 = state;
            gD_c35548 = timer;
            gD_c3554c = shown;
            break;
        case 1:
            g_c35564 = state;
            g_c35568 = timer;
            g_c3556c = shown;
            break;
        case 2:
            g_c35554 = state;
            g_c35558 = timer;
            g_c3555c = shown;
            break;
        case 3:
            g_c35534 = state;
            g_c35538 = timer;
            g_c3553c = shown;
            break;
    }
    if (alpha < 0.0f)
        alpha = 0.0f;
    if (alpha > 255.0)
        return 255.0f;
    return alpha;
}

// seconds since the loading screen started (raw: since the clock's zero)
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
    if (RwCameraBeginUpdate(((char*)gRwCamera))) {
        Func_7615a0();
        Func_59c870();
        Func_59cc50();
        RwCameraEndUpdate(((char*)gRwCamera));
        Func_637290(((char*)gRwCamera));
    }
    gLoadingScreenIndex++;
}

extern float g_c36434; // 0xc36434 fade start time
// the loading screens start fading out
// 0x59ce10
void Func_59ce10() {
    gLoadingFading = 1;
    gLoadingAlpha = 0;
    g_c36434 = (float)Func_637260() / 1000.0 - g_c3643c;
}

extern float g_c36444;         // 0xc36444 loading start
extern bool gField_c36431_59c; // 0xc36431
// the loading screens' step: progress from the bar time, the next screen when due, the fade in / out
// and the music volume following it
// 0x59ced0
void Func_59ced0() {
    if (gLoadingBarTime_c36448 > 0.0f) {
        float t = (float)Func_637260() / 1000.0;
        float a = t - g_c3643c;
        gLoadingProgress = ((a - gLoadingBarTime_c36448) * 100.0) / (36.0 - (gLoadingBarTime_c36448 - g_c36444));
        if (gLoadingProgress > 100.0)
            gLoadingProgress = 100.0f;
    }
    if (!gField_c36432) {
        if (g_c3642d_59c) {
            float t = (float)Func_637260() / 1000.0;
            float a = t - g_c3643c;
            if (a - g_c36444 > 5.5)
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
        float elapsed = t - g_c3643c - g_c36434;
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
        gObj_93c998.ServiceLoadingTune(v);
    }
}

void Func_59d820(unsigned char menu);              // 0x59d820
void Func_59de10(unsigned char menu, char active); // 0x59de10
void Func_59e7c0(unsigned char menu, char active); // 0x59e7c0
// a grid menu's input: accept (pad / mouse click) when the cell is enabled, arrows move by the row length
// 0x59dbf0
void Func_59dbf0(unsigned char menu) {
    CPad_5874d0* pad = GetPad_5874d0(0);
    if (*(short*)(pad->data + 0x20) && !*(short*)(pad->data + 0x50) || (gUserPause || gCodePause) && (GetPad_5874d0(0), g_c0078a) && (GetPad_5874d0(0), !g_c0051a)) {
        char* m = gMenus_c36470[menu];
        if (m[m[0x415] + 0x3d6])
            m[0x416] = m[0x415];
    }
    char* m = gMenus_c36470[menu];
    if (m[0x416] != m[0x415])
        m[0x416] = (char)0x9d;
    if (GetPad_5874d0(0)->Func_551380() || gMenus_c36470[menu][0x3f9] && (pad = GetPad_5874d0(0), *(short*)(pad->data + 0x10)) && !*(short*)(pad->data + 0x40)) {
        unsigned char c = gMenus_c36470[menu][0x3f7]; // a local: the selection gets edx, the step edi
        if (gMenus_c36470[menu][0x415] >= c)
            gMenus_c36470[menu][0x415] -= c;
    }
    if (GetPad_5874d0(0)->Func_5513b0() || gMenus_c36470[menu][0x3f9] && (pad = GetPad_5874d0(0), *(short*)(pad->data + 0x12)) && !*(short*)(pad->data + 0x42)) {
        if (gMenus_c36470[menu][0x415] < (int)((unsigned char)gMenus_c36470[menu][0x3f6] - (unsigned char)gMenus_c36470[menu][0x3f7]))
            gMenus_c36470[menu][0x415] += gMenus_c36470[menu][0x3f7];
    }
    if ((GetPad_5874d0(0)->Func_5513e0() || gMenus_c36470[menu][0x3f9] && (pad = GetPad_5874d0(0), *(short*)(pad->data + 0x14)) && !*(short*)(pad->data + 0x44)) && gMenus_c36470[menu][0x415] > 0)
        gMenus_c36470[menu][0x415]--;
    if (!GetPad_5874d0(0)->Func_551410()) {
        if (!gMenus_c36470[menu][0x3f9])
            return;
        pad = GetPad_5874d0(0);
        if (!*(short*)(pad->data + 0x16) || *(short*)(pad->data + 0x46))
            return;
    }
    if (gMenus_c36470[menu][0x415] < (unsigned char)gMenus_c36470[menu][0x3f6] - 1)
        gMenus_c36470[menu][0x415]++;
}

// the selection moved to the next enabled, labelled row (wrapping to the first)
static inline void FixSelection_59e(unsigned char menu) {
    char* m;
    for (;;) {
        m = gMenus_c36470[menu];
        int r = m[0x415];
        if (m[r + 0x3d6] && m[0x41 + r * 10] || r >= (unsigned char)m[0x3f6])
            break;
        m[0x415]++;
    }
    if (m[0x415] >= (unsigned char)m[0x3f6]) {
        m[0x415] = 0;
        for (;;) {
            m = gMenus_c36470[menu];
            int r = m[0x415];
            if (m[r + 0x3d6] && m[0x41 + r * 10] || r >= (unsigned char)m[0x3f6])
                break;
            m[0x415]++;
        }
    }
    m = gMenus_c36470[menu];
    if (m[0x415] >= (unsigned char)m[0x3f6])
        m[0x415] = 0;
}

// the selection moved to the next enabled, labelled row (wrapping to the first)
static __forceinline void FixSelectionInl_59e(unsigned char menu) {
    char* m;
    for (;;) {
        m = gMenus_c36470[menu];
        if (m[m[0x415] + 0x3d6] && m[0x41 + m[0x415] * 10] || m[0x415] >= (unsigned char)m[0x3f6])
            break;
        gMenus_c36470[menu][0x415]++;
    }
    if (m[0x415] >= (unsigned char)m[0x3f6]) {
        m[0x415] = 0;
        for (;;) {
            m = gMenus_c36470[menu];
            if (m[m[0x415] + 0x3d6] && m[0x41 + m[0x415] * 10] || m[0x415] >= (unsigned char)m[0x3f6])
                break;
            gMenus_c36470[menu][0x415]++;
        }
    }
    m = gMenus_c36470[menu];
    if (m[0x415] >= (unsigned char)m[0x3f6])
        m[0x415] = 0;
}

// the twelve rows' enabled flags, then the selection fixed up
// 0x59ea50
void Func_59ea50_59f(unsigned char menu, char a, char b, char c, char d, char e, char f, char g, char h, char i,
                     char j, char k, char l) {
    int mi = menu;
    gMenus_c36470[mi][0x3d6] = a;
    gMenus_c36470[mi][0x3d7] = b;
    gMenus_c36470[mi][0x3d8] = c;
    gMenus_c36470[mi][0x3d9] = d;
    gMenus_c36470[mi][0x3da] = e;
    gMenus_c36470[mi][0x3db] = f;
    gMenus_c36470[mi][0x3dc] = g;
    gMenus_c36470[mi][0x3dd] = h;
    gMenus_c36470[mi][0x3de] = i;
    gMenus_c36470[mi][0x3df] = j;
    gMenus_c36470[mi][0x3e0] = k;
    gMenus_c36470[mi][0x3e1] = l;
    FixSelectionInl_59e(mi);
}

// one row's enabled flag, then the selection fixed up
// 0x59ebd0
void Func_59ebd0(unsigned char menu, unsigned char row, char on) {
    gMenus_c36470[menu][row + 0x3d6] = on;
    FixSelection_59e(menu);
}

// a column header (NULL: empty)
// 0x59ecd0
void Func_59ecd0(unsigned char menu, unsigned char col, const char* text) {
    if (text) {
        strcpy(gMenus_c36470[menu] + 0x3a4 + col * 10, text);
        return;
    }
    gMenus_c36470[menu][0x3a4 + col * 10] = 0;
}

static inline void CountRows_59e(char* m) {
    char n = 0;
    m[0x3f6] = 0;
    for (int r = 0; r < 12; r++) {
        n++;
        if (m[0x41 + r * 10]) {
            m[0x3f6] += n;
            n = 0;
        }
    }
}

// one cell's label (NULL: empty), its numbers -1; the row count recounted
// 0x59ed70
void Func_59ed70(unsigned char menu, unsigned char col, unsigned char row, const char* text) {
    int i = col * 12 + row;
    char** pm = &gMenus_c36470[menu];
    if (text)
        strcpy(*pm + 0x41 + i * 10, text);
    else
        (*pm)[0x41 + i * 10] = 0;
    *(int*)(*pm + 0x224 + i * 4) = -1;
    *(int*)(*pm + 0x2e4 + i * 4) = -1;
    CountRows_59e(*pm);
}

// the same with the cell's two numbers
// 0x59ee00
void Func_59ee00(unsigned char menu, unsigned char col, unsigned char row, const char* text, int n0, int n1) {
    int i = col * 12 + row;
    char** pm = &gMenus_c36470[menu];
    if (text)
        strcpy(*pm + 0x41 + i * 10, text);
    else
        (*pm)[0x41 + i * 10] = 0;
    *(int*)(*pm + 0x224 + i * 4) = n0;
    *(int*)(*pm + 0x2e4 + i * 4) = n1;
    CountRows_59e(*pm);
}

extern unsigned gCarColours_59f[]; // 0xbc5bc0 (RGB)
// a colour grid menu: 64 car colours (+0..+0x3f of the menu), each the first not within 15 per channel
// of one taken before (the next index otherwise, giving up at 0x80)
// 0x59f170
void Func_59f170_59f(unsigned char menu) {
    CStatic_468200 taken[64];
    for (int i = 0; i < 64; i++) {
        CRGBA_72f340 c(0, 0, 0, 0xff);
        unsigned char* d = (unsigned char*)taken[i].pad_0;
        d[0] = c.r;
        d[1] = c.g;
        d[2] = c.b;
        d[3] = c.a;
    }
    unsigned char idx = 0;
    unsigned char n = 0;
    unsigned char total = 1;
    do {
        unsigned rgb = gCarColours_59f[idx];
        unsigned char start = idx;
        CRGBA_72f340 c((unsigned char)rgb, (unsigned char)(rgb >> 8), (unsigned char)(rgb >> 16), 0xff);
        bool similar = false;
        unsigned char* t = (unsigned char*)taken[0].pad_0;
        for (int k = total; k; k--, t += 4) {
            if (n && c.r > t[0] - 15 && c.g > t[1] - 15 && c.b > t[2] - 15 && c.r < t[0] + 15 && c.g < t[1] + 15 && c.b < t[2] + 15)
                similar = true;
        }
        if (similar) {
            idx++;
            if (idx < 0x80)
                continue;
            idx = start;
        }
        total++;
        memcpy(taken[n].pad_0, &c, 4);
        gMenus_c36470[menu][n] = idx;
        n++;
        idx = 0;
    } while (total < 0x41);
}

// every script menu deleted
// 0x59f350
void Func_59f350() {
    for (unsigned i = 0; i < 2; i++) {
        if (!gMenuUsed_c36478[i])
            continue;
        unsigned char k = (unsigned char)i;
        if (!gMenuUsed_c36478[k])
            continue;
        operator delete(gMenus_c36470[k]);
        --g_c3647b;
        gMenuUsed_c36478[k] = 0;
        char c = 0;
        gActiveScriptMenu = c;
        if (gMenuUsed_c36478[0] == c) {
            while (c < 2 && !gMenuUsed_c36478[++c]);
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
    switch ((unsigned char)gMenus_c36470[menu][0x40]) {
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
    switch ((unsigned char)gMenus_c36470[menu][0x40]) {
        case 0:
            Func_59de10(menu, active);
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
            if (i != (char)act && gMenuUsed_c36478[i]) {
                if (gMenus_c36470[i][0x40] == 0) {
                    Func_59de10(i, 0);
                    act = (unsigned char)gActiveScriptMenu;
                } else if (gMenus_c36470[i][0x40] == 1) {
                    Func_59e7c0(i, 0);
                    act = (unsigned char)gActiveScriptMenu;
                }
            }
        }
        if (!gMenuUsed_c36478[(char)act])
            return;
        if (gMenus_c36470[act][0x40] == 0) {
            Func_59de10(act, 1);
            act = (unsigned char)gActiveScriptMenu;
        } else if (gMenus_c36470[act][0x40] == 1) {
            Func_59e7c0(act, 1);
            act = (unsigned char)gActiveScriptMenu;
        }
        if (gMenus_c36470[(char)act][0x3f8]) {
            if (gMenus_c36470[act][0x40] == 0)
                Func_59d820(act);
            else if (gMenus_c36470[act][0x40] == 1)
                Func_59dbf0(act);
        }
    } else if (gMenuUsed_c36478[id]) {
        if (gMenus_c36470[(unsigned char)a][0x40] == 0)
            Func_59de10((unsigned char)a, 1);
        else if (gMenus_c36470[(unsigned char)a][0x40] == 1)
            Func_59e7c0((unsigned char)a, 1);
        if (gMenus_c36470[id][0x3f8])
            Func_59f670((unsigned char)a);
    }
}

// out = a + b (2d)
// 0x59f850
CVector2D* Func_59f850(CVector2D* out, const CVector2D* a, const CVector2D* b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    return out;
}

// 0x59f870 target: ??_0CVector2D@@QAEAAV0@M@Z
CVector2D& CVector2D::operator/=(float f) {
    f = 1.0 / f;
    x = f * x;
    y = f * y;
    return *this;
}

extern short g_c00756; // 0xc00756 (mouse wheel up, see 0x59d820)
extern short g_c004e6; // 0xc004e6
extern short g_c00758; // 0xc00758 (mouse wheel down)
extern short g_c004e8; // 0xc004e8
static inline bool RowSelectable_59d(char* m, int r) { return m[r + 0x3d6] && m[0x41 + r * 10]; }
// a list menu's input: the active menu kept on a used one, accept / back sounds, up / down (pad, mouse
// wheel) to the previous / next enabled labelled row, wrapping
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
    CPad_5874d0* pad = GetPad_5874d0(0);
    if (*(short*)(pad->data + 0x1e) && !*(short*)(pad->data + 0x4e) && !gUserPause && !gCodePause)
        gObj_93c998.ReportFrontendAudioEvent(2, 0.0f, 1.0f);
    pad = GetPad_5874d0(0);
    if (*(short*)(pad->data + 0x20) && !*(short*)(pad->data + 0x50) || (gUserPause || gCodePause) && (GetPad_5874d0(0), g_c0078a) && (GetPad_5874d0(0), !g_c0051a)) {
        if (!gUserPause && !gCodePause)
            gObj_93c998.ReportFrontendAudioEvent(1, 0.0f, 1.0f);
        char* m = gMenus_c36470[menu];
        if (m[m[0x415] + 0x3d6])
            m[0x416] = m[0x415];
    }
    char* m = gMenus_c36470[menu];
    if (m[0x416] != m[0x415])
        m[0x416] = (char)0x9d;
    if ((unsigned char)gMenus_c36470[menu][0x3f6] <= 1)
        return;
    if (GetPad_5874d0(0)->Func_551380() || gMenus_c36470[menu][0x3f9] && (pad = GetPad_5874d0(0), *(short*)(pad->data + 0x10)) && !*(short*)(pad->data + 0x40) || (gUserPause || gCodePause) && (GetPad_5874d0(0), g_c00756) && (GetPad_5874d0(0), !g_c004e6)) {
        gObj_93c998.ReportFrontendAudioEvent(3, 0.0f, 1.0f);
        char c;
        do {
            gMenus_c36470[menu][0x415]--;
            m = gMenus_c36470[menu];
            c = m[0x415];
            if (RowSelectable_59d(m, c))
                break;
        } while (c >= 0);
    }
    if (GetPad_5874d0(0)->Func_5513b0() || gMenus_c36470[menu][0x3f9] && (pad = GetPad_5874d0(0), *(short*)(pad->data + 0x12)) && !*(short*)(pad->data + 0x42) || (gUserPause || gCodePause) && (GetPad_5874d0(0), g_c00758) && (GetPad_5874d0(0), !g_c004e8)) {
        gObj_93c998.ReportFrontendAudioEvent(3, 0.0f, 1.0f);
        int r;
        do {
            gMenus_c36470[menu][0x415]++;
            m = gMenus_c36470[menu];
            r = m[0x415];
            if (RowSelectable_59d(m, r))
                break;
        } while (r < (unsigned char)m[0x3f6]);
    }
    m = gMenus_c36470[menu];
    if (m[0x415] < 0) {
        m[0x415] = m[0x3f6] - 1;
        for (;;) {
            m = gMenus_c36470[menu];
            char c = m[0x415];
            if (RowSelectable_59d(m, c) || c < 0)
                break;
            m[0x415]--;
        }
    }
    m = gMenus_c36470[menu];
    if (m[0x415] >= (unsigned char)m[0x3f6]) {
        m[0x415] = 0;
        for (;;) {
            m = gMenus_c36470[menu];
            int r = m[0x415];
            if (RowSelectable_59d(m, r) || r >= (unsigned char)m[0x3f6])
                break;
            m[0x415]++;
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
    char* m = gMenus_c36470[menu];
    if (m[0x414]) {
        float y = *(float*)(m + 0x410);
        float size = (unsigned char)m[0x3f7] * *(float*)(m + 0x3fc);
        float right = *(float*)(m + 0x40c) + size;
        float bottom = size + y;
        CRect r;
        r.left = *(float*)(m + 0x40c);
        r.top = y;
        r.right = right;
        r.bottom = bottom;
        gMenu.DrawWindow_587b40(&r, 0, fade, CRGBA_72f340(0, 0, 0, 0xbe), 0, true);
    }
    m = gMenus_c36470[menu];
    unsigned char cols = m[0x3f7];
    unsigned char idx = 0;
    for (unsigned char row = 0; row < cols; row++) {
        double dRow = row;
        for (unsigned char col = 0; col < (unsigned char)m[0x3f7]; col++) {
            unsigned rgb = gCarColours_59f[(unsigned char)m[idx]];
            float w = *(float*)(m + 0x3fc);
            if (idx == m[0x415]) {
                CRect r;
                r.left = col * w + *(float*)(m + 0x40c);
                r.bottom = *(float*)(m + 0x410) + w + w * dRow;
                r.right = *(float*)(m + 0x40c) + w + col * w;
                r.top = *(float*)(m + 0x410) + w * dRow;
                DrawRect(r, CRGBA_72f340(0xe1, 0xe1, 0xe1, 0xff));
            }
            m = gMenus_c36470[menu];
            w = *(float*)(m + 0x3fc);
            double fy = gScreenH / 448.0 * 3.0;
            double fx = gField_ca3db0 / 640.0 * 3.0;
            CRect r;
            r.top = *(float*)(m + 0x410) + fy + w * dRow;
            r.right = *(float*)(m + 0x40c) + w - fx + col * w;
            r.bottom = *(float*)(m + 0x410) + w - fy + w * dRow;
            r.left = fx + *(float*)(m + 0x40c) + col * w;
            DrawRect(r, CRGBA_72f340(rgb, rgb >> 8, rgb >> 16, 0xff));
            m = gMenus_c36470[menu];
            idx++;
        }
        m = gMenus_c36470[menu];
        cols = m[0x3f7];
    }
}

static inline CRGBA_72f340 HudColourFaded_59e(int i, unsigned char fade) {
    unsigned char* c = (unsigned char*)&gHudColourTable_c3633c[i];
    return CRGBA_72f340(c[0] - fade, c[1] - fade, c[2] - fade, 0xff);
}
// x of a list menu column's text by its alignment (0 centred, 2 right, else left)
static inline float ColumnX_59e(char* m, int col, unsigned short xoff, char align) {
    if (align == 0)
        return *(float*)(m + 0x3fc + col * 4) * 0.5 + xoff + gField_ca3db0 / 640.0 * 10.0 + *(float*)(m + 0x40c);
    if (align == 2)
        return xoff + gField_ca3db0 / 640.0 * 10.0 + *(float*)(m + 0x40c) + *(float*)(m + 0x3fc + col * 4);
    return xoff + gField_ca3db0 / 640.0 * 10.0 + *(float*)(m + 0x40c);
}
// a list menu drawn: window with the title, column headers, then each row's cells in the colour of their
// state (selected, flagged, enabled, disabled), with their numbers; text shrunk to fit the column
// 0x59de10
void Func_59de10(unsigned char menu, char active) {
    double sy = gScreenH / 448.0;
    unsigned short rowY = (unsigned short)(int)(sy * 20.0);
    unsigned char fade = 0;
    if (!active)
        fade = 0x78;
    char* m = gMenus_c36470[menu];
    if (m[0x414]) {
        unsigned short width = 0;
        unsigned char head = 0x32;
        for (int c = 0; c < (unsigned char)m[0x3f7]; c++) {
            width = (unsigned short)(int)((float)width + *(float*)(m + 0x3fc + c * 4));
            if (m[0x3a4 + c * 10]) {
                head = 0x46;
                rowY = (unsigned short)(int)(sy * 40.0);
            }
        }
        CRect r;
        r.top = *(float*)(m + 0x410);
        r.right = (float)width + gField_ca3db0 / 640.0 * 20.0 + *(float*)(m + 0x40c);
        r.bottom = sy * 16.0 * (unsigned char)m[0x3f6] + *(float*)(m + 0x410) + head * sy;
        r.left = *(float*)(m + 0x40c);
        gMenu.DrawWindow_587b40(&r, gMenus_c36470[menu] + 0x3cc, fade, CRGBA_72f340(0, 0, 0, 0xbe), 0, true);
    }
    Font_736d30(1);
    FontSetScale(gField_ca3db0 / 640.0 * 0.52, gScreenH / 448.0);
    Func_736e40(2);
    Font_736db0(CRGBA_72f340(0, 0, 0, 0xff));
    Font_736ef0(0);
    m = gMenus_c36470[menu];
    for (unsigned char col = 0; col < (unsigned char)m[0x3f7]; col++) {
        if (m[0x3a4 + col * 10]) {
            char align = m[col + 0x3f2];
            if (align < 0)
                align = m[col + 0x3ee];
            Font_736ef0(align);
            unsigned char g = 0xe1 - fade;
            FontSetColor(CRGBA_72f340(g, g, g, 0xff));
            unsigned short xoff = 0;
            for (int c = 0; c < col; c++)
                xoff = (unsigned short)(int)((float)xoff + *(float*)(gMenus_c36470[menu] + 0x3fc + c * 4));
            m = gMenus_c36470[menu];
            char* text = gText_949960.Get(m + 0x3a4 + col * 10);
            float y = gScreenH / 448.0 * 20.0 + *(float*)(m + 0x410);
            PrintString(ColumnX_59e(m, col, xoff, align), y, text);
        }
        m = gMenus_c36470[menu];
    }
    m = gMenus_c36470[menu];
    for (unsigned char row = 0; row < (unsigned char)m[0x3f6]; row++) {
        for (unsigned char col = 0; col < (unsigned char)m[0x3f7]; col++) {
            int i = row + col * 12;
            if (!m[0x41 + i * 10])
                continue;
            int colour;
            if (m[0x3f8]) {
                if (row == m[0x415] && m[row + 0x3d6])
                    colour = 3;
                else if (m[row + 0x3e2])
                    colour = 1;
                else if (m[row + 0x3d6])
                    colour = 12;
                else
                    colour = 8;
            } else if (m[row + 0x3e2]) {
                colour = 1;
            } else if (m[row + 0x3d6]) {
                colour = 3;
            } else {
                colour = 12;
            }
            FontSetColor(HudColourFaded_59e(colour, fade));
            m = gMenus_c36470[menu];
            char* label = m + 0x41 + i * 10;
            if (*label) {
                char buf[0x1c8];
                InsertNumbers(gText_949960.Get(label), *(int*)(m + 0x224 + i * 4), *(int*)(m + 0x2e4 + i * 4), -1, -1,
                              -1, -1, buf);
                Font_736ef0(gMenus_c36470[menu][col + 0x3ee]);
                ExpandKeyTokens(buf);
                float scale = 0.52f;
                FontSetScale(gField_ca3db0 / 640.0 * 0.52, gScreenH / 448.0);
                while (*(float*)(gMenus_c36470[menu] + 0x3fc + col * 4) < Func_737a70(buf, true, false)) {
                    scale -= 0.05;
                    FontSetScale(gField_ca3db0 / 640.0 * scale, gScreenH / 448.0);
                }
                unsigned short xoff = 0;
                for (int c = 0; c < col; c++)
                    xoff = (unsigned short)(int)((float)xoff + *(float*)(gMenus_c36470[menu] + 0x3fc + c * 4));
                m = gMenus_c36470[menu];
                float y = (float)rowY + *(float*)(m + 0x410);
                PrintString(ColumnX_59e(m, col, xoff, m[col + 0x3ee]), y, buf);
            }
            m = gMenus_c36470[menu];
        }
        rowY = (unsigned short)(int)((double)rowY + gScreenH / 448.0 * 16.0);
        m = gMenus_c36470[menu];
    }
}

void GetTextRect_7380b0(CRect* r, float x, float y, const char* s); // 0x7380b0 the text's screen rect
// a help box: the text (in a dark box sized to it) at (x, y) within width w, with the title above
// 0x58cbc0
void CClass_c33938::Func_58cbc0(float x, float y, float w, const char* title, const char* text, char align) {
    CRect r;
    r.left = 1000000.0f;
    r.top = 1000000.0f;
    r.bottom = -1000000.0f;
    r.right = -1000000.0f;
    double xr = x + w;
    Font_736d70((float)(xr - gField_ca3db0 / 640.0 * 10.0));
    double xl = x - w;
    Font_736d90((float)(gField_ca3db0 / 640.0 * 10.0 + xl));
    Font_736d80((float)(w - (gField_ca3db0 / 640.0 * 10.0 + gField_ca3db0 / 640.0 * 10.0)));
    Font_736d30(1);
    Font_736ef0(align);
    float sy = gScreenH == 448 ? 1.0f : (float)(gScreenH * 0.0022321429);
    float sx = gField_ca3db0 == 640 ? 0.7f : (float)(gField_ca3db0 * 0.00109375);
    FontSetScale(sx, sy);
    GetTextRect_7380b0(&r, x, y, gText_949960.Get(text));
    r.left = r.left - 4.0;
    float h = gScreenH == 448 ? 22.0f : (float)(gScreenH * 0.049107142);
    r.top = h + r.top;
    DrawRect(r, CRGBA_72f340(0, 0, 0, 0xbe));
    FontSetColor(CRGBA_72f340(0xe1, 0xe1, 0xe1, 0xff));
    Font_736db0(CRGBA_72f340(0, 0, 0, 0xff));
    Font_736e60(2);
    Font_736ef0(1);
    Font_736d30(0);
    Func_736c20(gField_ca3db0 / 640.0 * 1.1, gScreenH / 448.0 * 1.4);
    Font_736d70(r.right);
    if (title && *title)
        PrintString(gField_ca3db0 / 640.0 * 20.0 + r.left, r.bottom - gScreenH / 448.0 * 16.0, gText_949960.Get(title));
    if (text && *text) {
        Font_736d70((float)(xr - gField_ca3db0 / 640.0 * 10.0));
        Font_736d90((float)(gField_ca3db0 / 640.0 * 10.0 + xl));
        Font_736d80((float)(w - (gField_ca3db0 / 640.0 * 10.0 + gField_ca3db0 / 640.0 * 10.0)));
        Font_736d30(1);
        Font_736ef0(align);
        sy = gScreenH == 448 ? 1.0f : (float)(gScreenH * 0.0022321429);
        sx = gField_ca3db0 == 640 ? 0.7f : (float)(gField_ca3db0 * 0.00109375);
        FontSetScale(sx, sy);
        CRGBA_72f340 c(0, 0, 0, 0);
        FontSetColor(*gHudColours_c3633c.Get(&c, 3));
        Func_736e40(2);
        Font_736db0(CRGBA_72f340(0, 0, 0, 0xff));
        PrintString(x, gScreenH / 448.0 * 15.0 + y, gText_949960.Get(text));
    }
}

extern char g_c0bc28[];                     // 0xc0bc28 the last mission's text key ("" at the start)
extern short g_c0c6f4;                      // 0xc0c6f4 (the value is a percentage when set)
int Func_570ae0();                          // 0x570ae0 the criminal rating
void Func_735cb0(char* out, int n);         // 0x735cb0 a number into a GXT string
int Func_56f710();                          // 0x56f710 the criminal rating's rank
int Func_571120(int i, unsigned char page); // 0x571120 stat line i of a page into 0xca7c48 / 0xca7a20 (99999: the line count)
// the stats page written to stats.html (in the user files), then the page's "saved" message state
// 0x591c50
void CClass_c33938::Func_591c50() {
    char date[12];
    SetUserFilesWorkDir();
    _strdate(date);
    char* last = gText_949960.Get(g_c0bc28[0] ? (const char*)g_c0bc28 : "ITBEG");
    FILE* f = fopen("stats.html", "w");
    if (f) {
        fprintf(f, "<title>Grand Theft Auto San Andreas Stats</title>\n");
        fprintf(f, "<body bgcolor=\"#000000\" leftmargin=\"10\" topmargin=\"10\" marginwidth=\"10\" marginheight=\"10\">\n");
        fprintf(f, "<table width=\"560\" align=\"center\" border=\"0\" cellpadding=\"5\" cellspacing=\"0\">\n");
        fprintf(f, "<tr align=\"center\" valign=\"top\"> \n");
        fprintf(f, "<td height=\"59\" colspan=\"2\" bgcolor=\"#000000\"><div align=\"center\"><font color=\"#FFFFFF\" size=\"5\" face=\"Arial, \n");
        fprintf(f, "Helvetica, sans-serif\">-------------------------------------------------------------------</font><font \n");
        fprintf(f, "size=\"5\" face=\"Arial, Helvetica, sans-serif\"><br>\n");
        fprintf(f, "<strong><font color=\"#FFFFFF\">GRAND THEFT AUTO SAN ANDREAS ");
        fprintf(f, "%s</font></strong><br><font\n", _strupr(GxtToAnsi(gText_949960.Get("FEH_STA"), 0)));
        fprintf(f, "color=\"#FFFFFF\">-------------------------------------------------------------------</font></font></div></td> </tr>\n");
        fprintf(f, "<tr align=\"center\" valign=\"top\" bgcolor=\"#000000\">     <td height=\"22\" colspan=\"2\">&nbsp;</td>  </tr>\n");
        fprintf(f, "<tr align=\"center\" valign=\"top\" bgcolor=\"#000000\"> \n");
        fprintf(f, "<td height=\"40\" colspan=\"2\"> <p><font color=\"#F0000C\" size=\"2\" face=\"Arial, Helvetica, sans-serif\"><strong><font color=\"#F0000C\" size=\"1\">%s: \n",
                GxtToAnsi(gText_949960.Get("FES_DAT"), 0));
        fprintf(f, "%s</font><br>        %s: </strong>", date, GxtToAnsi(gText_949960.Get("FES_CMI"), 0));
        fprintf(f, "%s<strong><br></strong> </font></p></td></tr>\n", _strupr(GxtToAnsi(last, 0)));
        fprintf(f, "<tr align=\"center\" valign=\"top\" bgcolor=\"#000000\"> <td height=\"5\" colspan=\"2\"></td> </tr> <tr align=\"center\" valign=\"top\" bgcolor=\"#000000\"> \n");
        fprintf(f, "<td height=\"10\" colspan=\"2\"></td> </tr> <tr align=\"center\" valign=\"top\" bgcolor=\"#000000\"> \n");
        fprintf(f, "<td height=\"20\" colspan=\"2\"><font color=\"#F0000C\" size=\"2\" face=\"Arial, Helvetica, sans-serif\"><strong>%s</strong>\n",
                GxtToAnsi(gText_949960.Get("CRIMRA"), 0));
        Func_735cb0(g_ca7c48, Func_570ae0());
        char* rating = GxtToAnsi(g_ca7c48, 0);
        fprintf(f, "%s (%d)</font></td>  </tr>  <tr align=\"left\" valign=\"top\" bgcolor=\"#000000\"><td height=\"10\" colspan=\"2\"></td>  </tr>\n",
                rating, Func_56f710());
        unsigned char page = 0;
        int p = 0;
        do {
            int lines = Func_571120(99999, page);
            fprintf(f, "</font></strong></div></td> </tr> <tr align=\"left\" valign=\"top\" bgcolor=\"#000000\">  <td height=\"25\" colspan=\"2\"></td> </tr>\n");
            fprintf(f, "<tr align=\"left\" valign=\"top\"><td height=\"30\" bgcolor=\"#000000\"><font color=\"#009900\" size=\"4\" face=\"Arial, Helvetica, sans-serif\"><strong>\n");
            const char* key = 0;
            switch (p) {
                case 0: key = "FES_PLA"; break;
                case 1: key = "FES_MON"; break;
                case 2: key = "FES_WEA"; break;
                case 3: key = "FES_GAN"; break;
                case 4: key = "FES_CRI"; break;
                case 5: key = "FES_ACH"; break;
                case 6: key = "FES_MIS"; break;
                case 7: key = "FES_MSC"; break;
            }
            if (key)
                fprintf(f, "%s", GxtToAnsi(gText_949960.Get(key), 0));
            fprintf(f, "</strong></font></td> <td width=\"500\" align=\"right\" valign=\"middle\" bgcolor=\"#000000\"> <div align=\"right\"><strong><font color=\"#FF0CCC\">\n");
            for (int i = 0; i < lines; i++) {
                Func_571120(i, page);
                char* label = GxtToAnsi(g_ca7c48, 0);
                if (*label)
                    fprintf(f, "</font></strong></div></td> </tr> <tr align=\"left\" valign=\"top\" bgcolor=\"#000000\">  <td height=\"10\" colspan=\"2\"></td> </tr>\n");
                fprintf(f, "<tr align=\"left\" valign=\"top\"><td width=\"500\" height=\"22\" bgcolor=\"#555555\"><font color=\"#FFFFFF\" size=\"2\" face=\"Arial, Helvetica, sans-serif\"><strong>\n");
                if (!*label)
                    fprintf(f, " ");
                else
                    fprintf(f, "%s", label);
                fprintf(f, "</strong></font></td> <td width=\"500\" align=\"right\" valign=\"middle\" bgcolor=\"#555555\"> <div align=\"right\"><strong><font color=\"#FFFFFF\">\n");
                char* value = GxtToAnsi(g_ca7a20, 0);
                if (g_c0c6f4) {
                    float pc = (float)(atoi(value) / 1000.0 * 100.0);
                    if (pc >= 100.0)
                        pc = 100.0f;
                    sprintf(value, "%0.0f%%", (double)pc);
                }
                for (char* c = value; *c; c++) {
                    if (*c == '|')
                        *c = (char)0xba;
                }
                fprintf(f, "%s", value);
            }
            p++;
            page++;
        } while (page < 8);
        fprintf(f, "</font></strong></div></td> </tr> <tr align=\"left\" valign=\"top\" bgcolor=\"#000000\">  <td height=\"10\" colspan=\"2\"></td> </tr>\n");
        fprintf(f, "</table><br><table width=\"560\" border=\"0\"  align=\"center\" cellspacing=\"0\" cellpadding=\"5\"><tr align=\"center\" valign=\"middle\" bgcolor=\"#000000\">");
        fprintf(f, "<td><font color=\"#F0000C\" size=\"2\" face=\"Arial, Helvetica, sans-serif\"><a href=\"http://www.rockstargames.com/sanandreas\">rockstargames.com/sanandreas</a></font></td>\n");
        fprintf(f, "<td><font color=\"#F0000C\" size=\"2\" face=\"Arial, Helvetica, sans-serif\"><a href=\"http://www.rockstargames.com\">rockstargames.com</a></font></td>\n");
        fprintf(f, "<td><font color=\"#F0000C\" size=\"2\" face=\"Arial, Helvetica, sans-serif\">&nbsp;<a href=\"http://www.rockstarnorth.com\">rockstarnorth.com</a></font></td></tr>\n");
        fprintf(f, "</table>\n</body>\n");
        fclose(f);
    }
    SetWorkDir("");
    this->field_1b14 = 6;
    this->field_1ae8 = 300;
}

void Func_6cbb40(char* s, const char* sub); // 0x6cbb40 the string inserted into s
void DrawQuad_758150(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                     const CRGBA_72f340& c); // 0x758150
extern char* gBriefs_ca70c0[][8];            // 0xca70c0 the brief messages (0x20 each): text, 6 numbers, a string
extern char gBriefArrowOn_9409c5;            // 0x9409c5
extern unsigned gBriefArrowTime_c35464;      // 0xc35464
// the briefs page: the four messages up to the selected one (+8), newest at the top, with blinking arrows
// when there are older (above) / newer (below) ones
// 0x589ee0
void CClass_c33938::Func_589ee0() {
    FontSetColor(CRGBA_72f340(0xe1, 0xe1, 0xe1, 0xff));
    Font_736db0(CRGBA_72f340(0, 0, 0, 0xff));
    Font_736ef0(1);
    Font_736d30(1);
    float sy = gScreenH == 448 ? 0.7f : (float)(gScreenH * 0.0015625);
    float sx = gField_ca3db0 == 640 ? 0.49f : (float)(gField_ca3db0 * 0.000765625);
    Func_736c20(sx, sy);
    Font_736d70(gField_ca3db0 == 640 ? 560.0f : (float)(gField_ca3db0 * 0.875));
    Func_736e40(1);
    Func_736ee0(0);
    float y = 100.0f;
    for (int i = (*(unsigned char*)&this->pad_0[8]); i >= (int)(*(unsigned char*)&this->pad_0[8]) - 3; i--) {
        char** b = gBriefs_ca70c0[i];
        if (b[0]) {
            InsertNumbers(b[0], (intptr_t)b[1], (intptr_t)b[2], (intptr_t)b[3], (intptr_t)b[4], (intptr_t)b[5], (intptr_t)b[6], g_ca7c48);
            Func_6cbb40(g_ca7c48, b[7]);
            ExpandKeyTokens(g_ca7c48);
            float sy2 = gScreenH == 448 ? y : y / 448.0f * gScreenH;
            PrintString(Func_587040(70.0f), sy2, g_ca7c48);
            y = y + 70.0;
        }
    }
    Func_736ee0(0);
    if (!(*(unsigned char*)&this->pad_53[37]))
        return;
    if (gTime2_c0fd78 - gBriefArrowTime_c35464 > 700) {
        gBriefArrowOn_9409c5 = !gBriefArrowOn_9409c5;
        gBriefArrowTime_c35464 = gTime2_c0fd78;
    }
    if (!gBriefArrowOn_9409c5)
        return;
    if ((unsigned char)(*(unsigned char*)&this->pad_0[8]) < 0x13 && gBriefs_ca70c0[(unsigned char)(*(unsigned char*)&this->pad_0[8]) + 1][0]) {
        float y4 = gScreenH == 448 ? 100.0f : (float)(gScreenH * 0.2232142835855484);
        float x4 = gField_ca3db0 == 640 ? 50.0f : (float)(gField_ca3db0 * 0.078125);
        float y3 = gScreenH == 448 ? 110.0f : (float)(gScreenH * 0.2455357164144516);
        float x3 = gField_ca3db0 == 640 ? 45.0f : (float)(gField_ca3db0 * 0.0703125);
        float y2 = gScreenH == 448 ? 110.0f : (float)(0.2455357164144516 * gScreenH);
        float x2 = gField_ca3db0 == 640 ? 55.0f : (float)(gField_ca3db0 * 0.0859375);
        float y1 = gScreenH == 448 ? 100.0f : (float)(gScreenH * 0.2232142835855484);
        float x1 = gField_ca3db0 == 640 ? 50.0f : (float)(0.078125 * gField_ca3db0);
        DrawQuad_758150(x1, y1, x2, y2, x3, y3, x4, y4, CRGBA_72f340(0xe1, 0xe1, 0xe1, 0xff));
    }
    if ((unsigned char)(*(unsigned char*)&this->pad_0[8]) > 3) {
        float y4 = gScreenH == 448 ? 348.0f : (float)(gScreenH * 0.7767857313156128);
        float x4 = gField_ca3db0 == 640 ? 50.0f : (float)(gField_ca3db0 * 0.078125);
        float y3 = gScreenH == 448 ? 338.0f : (float)(gScreenH * 0.7544642686843872);
        float x3 = gField_ca3db0 == 640 ? 45.0f : (float)(gField_ca3db0 * 0.0703125);
        float y2 = gScreenH == 448 ? 338.0f : (float)(0.7544642686843872 * gScreenH);
        float x2 = gField_ca3db0 == 640 ? 55.0f : (float)(gField_ca3db0 * 0.0859375);
        float y1 = gScreenH == 448 ? 348.0f : (float)(0.7767857313156128 * gScreenH);
        float x1 = gField_ca3db0 == 640 ? 50.0f : (float)(0.078125 * gField_ca3db0);
        DrawQuad_758150(x1, y1, x2, y2, x3, y3, x4, y4, CRGBA_72f340(0xe1, 0xe1, 0xe1, 0xff));
    }
}

extern unsigned char gStatsPage_9409c4;  // 0x9409c4 the page the scroll belongs to
extern float gStatsScroll_9409c0;        // 0x9409c0
extern unsigned gStatsScrollTime_c35458; // 0xc35458
float Func_56f540(unsigned short stat);  // 0x56f540 a stat's value
// the stats page (+0x54, at most 8): its lines scrolling (+4 speed, +0 direction) and wrapping, faded in
// and out at the top and bottom, values as text or as a bar; the criminal rating at the top right
// 0x5885a0
void CClass_c33938::Func_5885a0() {
    float pf = (float)(*(int*)&this->pad_53[1]);
    if (pf >= 8.0f)
        pf = 8.0f;
    unsigned char page = (unsigned char)(int)pf;
    if (gStatsPage_9409c4 != page) {
        gStatsPage_9409c4 = page;
        gStatsScroll_9409c0 = -120.0f;
    }
    int lines = Func_571120(99999, page);
    Font_736d30(2);
    float sy = gScreenH == 448 ? 0.75f : (float)(gScreenH * 0.0016741071594879031);
    float sx = gField_ca3db0 == 640 ? 0.3f : (float)(gField_ca3db0 * 0.00046875);
    FontSetScale(sx, sy);
    if (gTime2_c0fd78 - gStatsScrollTime_c35458 > 0x28) {
        if ((*(float*)&this->pad_0[4]) > 0.0f) {
            if ((*(unsigned char*)&this->pad_0[0])) {
                float d = gScreenH == 448 ? 100.0f : (float)(gScreenH * 0.2232142835855484);
                gStatsScroll_9409c0 = d / (*(float*)&this->pad_0[4]) + gStatsScroll_9409c0;
            } else {
                float d = gScreenH == 448 ? 100.0f : (float)(gScreenH * 0.2232142835855484);
                gStatsScroll_9409c0 = gStatsScroll_9409c0 - d / (*(float*)&this->pad_0[4]);
            }
        }
        gStatsScrollTime_c35458 = gTime2_c0fd78;
    }
    for (int i = 0; i < lines; i++) {
        float top = Func_587080(50.0f);
        float y = top + Func_587080(54.0f) * i - gStatsScroll_9409c0;
        while (y < top) {
            float d = (float)((lines + 7) * 54.0);
            if (gScreenH != 448)
                d = d / 448.0f * gScreenH;
            y = y + d;
        }
        float bottom = (float)gScreenH;
        while (y > bottom - top) {
            float d = (float)((lines + 7) * 54.0);
            if (gScreenH != 448)
                d = (float)(d / 448.0) * gScreenH;
            y = y - d;
        }
        float alpha = 0.0f;
        if (!(y > top) || !(Func_587080(360.0f) > y))
            continue;
        Func_571120(i, page);
        if (!g_ca7c48[0])
            y = (float)(y - Func_587080(37.0f));
        float f1 = Func_587080(330.0f);
        if (f1 > y && y > Func_587080(300.0f))
            alpha = (f1 - y) * 8.0;
        float f2 = Func_587080(80.0f);
        if (f2 < y && y < Func_587080(110.0f))
            alpha = (y - f2) * 8.0;
        if (y >= Func_587080(110.0f) && y <= Func_587080(300.0f))
            alpha = 255.0f;
        if (alpha > 255.0)
            alpha = 255.0f;
        unsigned char a = (unsigned char)(int)alpha;
        Font_736db0(CRGBA_72f340(0, 0, 0, a));
        Font_736e60(1);
        Font_736ef0(0);
        FontSetColor(CRGBA_72f340(0xe1, 0xe1, 0xe1, a));
        PrintString(Func_587040(450.0f), y, g_ca7c48);
        if (!g_c0c6f4) {
            FontSetColor(CRGBA_72f340(0xac, 0xcb, 0xf1, a));
            float vy = Func_587080(17.0f) + y;
            PrintString(Func_587040(450.0f), vy, g_ca7a20);
        } else {
            float v = (float)(Func_56f540(g_c0c6f4) / 1000.0 * 100.0);
            if (v >= 1000.0)
                v = 1000.0f;
            CRGBA_72f340 bg(0, 0, 0, 0);
            CRGBA_72f340 c(0xac, 0xcb, 0xf1, a);
            unsigned char h = (unsigned char)(int)(gScreenH / 448.0 * 10.0);
            unsigned short w = (unsigned short)(int)(gField_ca3db0 / 640.0 * 100.0);
            float vy = Func_587080(17.0f) + y;
            DrawBarChart_595(Func_587040(400.0f), vy, w, h, v, 0, 0, 1, c, bg);
        }
    }
    Font_736e60(1);
    Font_736db0(CRGBA_72f340(0, 0, 0, 0xff));
    FontSetColor(CRGBA_72f340(0xe1, 0xe1, 0xe1, 0xff));
    Font_736d30(3);
    float ry = gScreenH == 448 ? 0.8f : (float)(gScreenH * 0.0017857142956927419);
    float rx = gField_ca3db0 == 640 ? 0.6f : (float)(gField_ca3db0 * 0.000937500037252903);
    FontSetScale(rx, ry);
    Font_736ef0(0);
    char rank[0x80];
    sprintf(g_bfe9b0, "%d", Func_56f710());
    GxtStrcpy_735c40(g_bfe9b0, rank);
    Func_735cb0(g_ca7c48, Func_570ae0());
    float y1 = gScreenH == 448 ? 40.0f : (float)(gScreenH * 0.0892857164144516);
    float x = gField_ca3db0 == 640 ? 450.0f : (float)(gField_ca3db0 * 0.703125);
    PrintString(x, y1, g_ca7c48);
    float y2 = gScreenH == 448 ? 57.0f : (float)(gScreenH * 0.1272321492433548);
    x = gField_ca3db0 == 640 ? 450.0f : (float)(gField_ca3db0 * 0.703125);
    PrintString(x, y2, rank);
}

int Func_777250(int weaponType);                                                                                                           // 0x777250 the weapon type's skill stat
extern float gStatLevel_c0c0dc[];                                                                                                          // 0xc0c0dc per stat
extern float gStatStep_c0c054[];                                                                                                           // 0xc0c054 per stat
extern unsigned char gDay_bfd4c3;                                                                                                          // 0xbfd4c3 day of the week
static inline CPedIntelligence* PlayerIntel_595() { return *(CPedIntelligence**)(*(char**)(gArr_c100d0 + gPlayerIndex * 0x190) + 0x47c); } // the current player ped's intelligence
// a stat line: its label and a grey bar of the stat (0-1000 shown as percent)
static inline void StatBar_595(float x, short y, short barX, short barOff, float value) {
    DrawBarChart_595((float)barX, (float)(barOff + y), (unsigned short)(int)(gField_ca3db0 / 640.0 * 70.0),
                     (unsigned char)(int)(gScreenH / 448.0 * 10.0), value, 0, 0, 1, CRGBA_72f340(200, 200, 200, 0xff),
                     CRGBA_72f340(0, 0, 0, 0));
}
// the player's stats box (bottom left): stat 0x40, the lung capacity when swimming or the current
// weapon's skill, then stats 0x16, 0x17, 0x15, 0x19, and the day of the week
// 0x595890
void Func_595890() {
    if (g_abaa48 == 1 || g_bfc485)
        return;
    char* ped = FindPlayerPed(-1);
    int weapon = *(int*)(ped + 0x5a0 + ped[0x718] * 0x1c); // the current slot's weapon type
    if (weapon == 0x20)
        weapon = 0x1c;
    Font_736e90(0, 0);
    FontSetColor(CRGBA_72f340(0xe1, 0xe1, 0xe1, 0xff));
    Font_736d70((float)(gField_ca3db0 / 640.0 * 640.0));
    Font_736d90(0.0f);
    Font_736e80(1);
    double sx = gField_ca3db0 / 640.0;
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
        gMenu.DrawWindow_587b40(&r, "FEH_STA", 0, CRGBA_72f340(0, 0, 0, 0xbe), 0, true);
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
        gMenu.DrawWindow_587b40(&r, "FEH_STA", 0, CRGBA_72f340(0, 0, 0, 0xbe), 0, true);
        sy = gScreenH / 448.0;
        y = (short)(int)(gScreenH - 165.0 * sy + 15.0 * sy);
    }
    Font_736d30(1);
    Font_736ef0(1);
    FontSetScale(gField_ca3db0 / 640.0 * 0.35, gScreenH / 448.0 * 0.9);
    FontSetColor(CRGBA_72f340(0xe1, 0xe1, 0xe1, 0xff));
    Font_736e60(0);
    float lx = (float)x;
    PrintString(lx, (float)y, gText_949960.Get("STAT068"));
    StatBar_595(lx, y, barX, barOff, (float)(Func_56f540(0x40) / 1000.0 * 100.0));
    y = (short)(int)(gScreenH / 448.0 * 15.0 + y);
    if (PlayerIntel_595()->GetTaskSwim()) {
        PrintString(lx, (float)y, gText_949960.Get("STAT225"));
        StatBar_595(lx, y, barX, barOff, (float)(Func_56f540(0xe1) / 1000.0 * 100.0));
        y = (short)(int)(gScreenH / 448.0 * 15.0 + y);
    } else if ((unsigned)(weapon - 0x16) <= 10) {
        PrintString(lx, (float)y, gText_949960.Get("CURWSKL"));
        int stat = Func_777250(weapon);
        float level = gStatLevel_c0c0dc[stat] * gStatStep_c0c054[stat];
        float v = Func_56f540(stat);
        float f;
        if (v > 999.0) {
            f = 1.0f;
        } else {
            float t = (float)(gStatStep_c0c054[stat] * 0.1 + v) / level;
            t = (float)floor(t);
            f = (float)(level / 1000.0 * t);
        }
        StatBar_595(lx, y, barX, barOff, (float)(f * 100.0));
        y = (short)(int)(gScreenH / 448.0 * 15.0 + y);
    }
    PrintString(lx, (float)y, gText_949960.Get("STAT022"));
    StatBar_595(lx, y, barX, barOff, (float)(Func_56f540(0x16) / 1000.0 * 100.0));
    y = (short)(int)(gScreenH / 448.0 * 15.0 + y);
    PrintString(lx, (float)y, gText_949960.Get("STAT023"));
    StatBar_595(lx, y, barX, barOff, (float)(Func_56f540(0x17) / 1000.0 * 100.0));
    y = (short)(int)(gScreenH / 448.0 * 15.0 + y);
    PrintString(lx, (float)y, gText_949960.Get("STAT021"));
    StatBar_595(lx, y, barX, barOff, (float)(Func_56f540(0x15) / 1000.0 * 100.0));
    y = (short)(int)(gScreenH / 448.0 * 15.0 + y);
    PrintString(lx, (float)y, gText_949960.Get("STAT025"));
    StatBar_595(lx, y, barX, barOff, (float)(Func_56f540(0x19) / 1000.0 * 100.0));
    double sy = gScreenH / 448.0;
    y = (short)(int)(sy * 15.0 + sy * 3.0 + y);
    Font_736d30(3);
    Font_736ef0(2);
    FontSetScale(gField_ca3db0 / 640.0 * 0.7, gScreenH / 448.0 * 0.7);
    Font_736e60(1);
    FontSetColor(CRGBA_72f340(200, 200, 200, 0xff));
    Font_736db0(CRGBA_72f340(0, 0, 0, 0xff));
    sprintf(g_bfe9b0, "DAY_%d", gDay_bfd4c3);
    PrintString(gField_ca3db0 / 640.0 * 160.0 + 40.0, (float)y, gText_949960.Get(g_bfe9b0));
}
