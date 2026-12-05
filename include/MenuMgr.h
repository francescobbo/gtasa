#pragma once
#include "StaticObjects.h"
#include "Sprite2d.h"
#include "RGBA.h"
// CMenuMgr: shared class of the units' copies CMenuMgr_4054, CMenuMgr_407, CMenuMgr_41b8, CMenuMgr_46d, CMenuMgr_48f (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CMenuMgr {
public:
    __declspec(noinline) void ShowMessage(const char* key, char black, char inFrame); // 0x58cfd0  (from IplStore.cpp)
    bool CheckMissionPackValidMenu();                // 0x591590  (from unit_46ad39.cpp)
    void Func_590720();                              // 0x590720  (from unit_77ab10.cpp)
    void Func_58cbc0(float x, float y, float w, const char* title, const char* text, char align);                       // 0x58cbc0 (unit_468550.cpp)
    __declspec(noinline) void DrawWindow_587b40(const struct CRect* r, const char* title, unsigned char fade, CRGBA bg, int unused, bool fill); // 0x587b40 (unit_468550.cpp)
    // the rest of the object (layout from 0x590720 only), written for src/menu/unit_586ad0.cpp
    CMenuMgr();                                                                              // 0x588010
    ~CMenuMgr();                                                                             // 0x58d0c0
    void Func_590410();                                                                           // 0x590410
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
    char pad_53[0xa];
    unsigned char field_5d; // +0x5d (0xc33995; cleared together with +0x5e as one word)
    unsigned char field_5e; // +0x5e
    char pad_5f[5];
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
    CSprite2d sprites[25]; // +0xf4 the front-end sprites (CSprite2d via SPR)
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
extern CMenuMgr gMenu; // 0xc33938
