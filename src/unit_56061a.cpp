// Unit row 0x56061a-0x5b3620 (no RTTI; boundaries not determined): performance-counter timing.
#include <windows.h>
#include "Placeable.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
extern const char g_str_8a2a60[]; // 0x8a2a60
extern const char g_str_8b0190[]; // 0x8b0190
extern const char g_str_8b024c[]; // 0x8b024c
extern const float g_flt_8a32dc; // 0x8a32dc
extern const float g_flt_8b1340; // 0x8b1340
extern int g_c0bef0[]; // 0xc0bef0
extern int g_943410[]; // 0x943410
extern int g_c0c048[]; // 0xc0c048
extern float g_c0c5a8[]; // 0xc0c5a8
extern short g_c004d8; // 0xc004d8
extern short g_c00748; // 0xc00748
extern char g_c007b9; // 0xc007b9
extern char g_c007cd; // 0xc007cd
extern char g_c007bb; // 0xc007bb
extern char g_c007cf; // 0xc007cf
extern char g_c007bc; // 0xc007bc
extern char g_c007d0; // 0xc007d0
extern char g_c007bd; // 0xc007bd
extern char g_c007d1; // 0xc007d1
extern char g_c007be; // 0xc007be
extern char g_c007d2; // 0xc007d2
extern int g_c3559c; // 0xc3559c
class CUnk_56061a;
extern CUnk_56061a* g_c019b0; // 0xc019b0
extern int g_c50f88[]; // 0xc50f88
extern int g_ca3c54[]; // 0xca3c54
extern float g_93f8ac; // 0x93f8ac
extern float g_c0f6a0; // 0xc0f6a0
extern float g_c0f6a4; // 0xc0f6a4
extern float g_c0f6a8; // 0xc0f6a8
extern float g_c0f6b8; // 0xc0f6b8
extern float g_c0f6bc; // 0xc0f6bc
extern float g_c0f6c0; // 0xc0f6c0
extern char g_c100b4; // 0xc100b4
extern char g_c100b5; // 0xc100b5
extern char g_c100b6; // 0xc100b6
extern char g_c100ba; // 0xc100ba
extern char g_c100bb; // 0xc100bb
void Func_405f90(); // 0x405f90
extern unsigned short g_bfd4c4; // 0xbfd4c4
extern unsigned char g_bfd4c6; // 0xbfd4c6
extern unsigned char g_bfd4c7; // 0xbfd4c7
void Func_762b10(); // 0x762b10
void Func_762be0(); // 0x762be0
void Func_768040(); // 0x768040
class CUnk_6cb669;
extern CUnk_6cb669 g_949960; // 0x949960
class CUnk_4437ab;
extern CUnk_4437ab g_c0fd80; // 0xc0fd80
extern CUnk_56061a g_c0fed8; // 0xc0fed8
extern CUnk_56061a g_c0fee0; // 0xc0fee0
extern float g_c0f6ac; // 0xc0f6ac
extern float g_c0f6b0; // 0xc0f6b0
extern float g_c0f6b4; // 0xc0f6b4
extern int g_c0fd24; // 0xc0fd24
extern char g_c0fd38; // 0xc0fd38
extern char g_c0fd3a; // 0xc0fd3a
extern float g_940130; // 0x940130
extern int g_c35588; // 0xc35588
extern float g_c0d054; // 0xc0d054
extern int g_c0f694; // 0xc0f694
extern int g_940880; // 0x940880
extern int g_940884; // 0x940884
extern char g_c0fee4; // 0xc0fee4
extern float g_c100ac; // 0xc100ac
extern int g_c100b0; // 0xc100b0
extern char g_c100b7; // 0xc100b7
extern char g_c100b8; // 0xc100b8
extern char g_c100b9; // 0xc100b9
extern float g_c3550c; // 0xc3550c
extern float g_c35514; // 0xc35514
extern char g_c35de8; // 0xc35de8
extern char g_c35ee8; // 0xc35ee8
extern int g_c0fd5c; // 0xc0fd5c
extern int g_c0fd60; // 0xc0fd60
extern int g_c0fd64; // 0xc0fd64
extern int g_c0fd68; // 0xc0fd68
extern int g_c0fd6c; // 0xc0fd6c
extern int g_c0fd70; // 0xc0fd70
extern int g_c0fd74; // 0xc0fd74
extern int g_c09ad8; // 0xc09ad8
extern char g_c09e05; // 0xc09e05
extern char g_c0a12d; // 0xc0a12d
extern char g_c0a455; // 0xc0a455
extern char g_c0a77d; // 0xc0a77d
extern char g_c0aaa5; // 0xc0aaa5
extern char g_c0adcd; // 0xc0adcd
extern char g_c0b0f5; // 0xc0b0f5
extern char g_c0b41d; // 0xc0b41d

// The pointer at 0xc0fd20 is called like QueryPerformanceCounter's 64-bit result (edx:eax).
extern __int64 (*g_pfnReadCounter)();  // 0xc0fd20
extern __int64 g_counterAtSuspend;     // 0xc0fd28
extern __int64 g_counterSuspended;     // 0xc0fd30, total counter ticks spent suspended
extern bool    g_counterSuspendEnabled; // 0xc0fd38
extern unsigned g_counterSuspendDepth;  // 0xc0fd3c

class CUnk_56061a { // placeholder: class unknown (row 0x56061a)
public:
    void Func_561580(int a0);
    bool Func_567bf0(int a0, int a1, int a2);
    bool Func_567c00(int a0, int a1, int a2);
    int Func_5aa800();
    void Func_586990(char a0);
    void Func_590b50();
    void Func_5adfc0(char a0);
    void Func_5adfd0(char a0);
    void Func_5adfe0(char a0);
    void Func_590b30(int a0);
    void Func_5b13d0(float a0, float a1, float a2);
    void Func_568750(); // 0x568750
    int Func_576d40(int a0);
    int Func_577070(int a0);
    int Func_577090(int a0);
    int Func_576dd0(int a0);
    int Func_576df0(int a0);
    int Func_576e10(int a0);
    int Func_576e30(int a0);
    int Func_576e50(int a0);
    int Func_576e70(int a0);
    int Func_576e90(int a0);
    int Func_576eb0(int a0);
    int Func_576ef0(int a0);
    int Func_576f10(int a0);
    int Func_576f30(int a0);
    int Func_576f50(int a0);
    int Func_576f70(int a0);
    int Func_576f90(int a0);
    int Func_576fb0(int a0);
    int Func_576fd0(int a0);
    int Func_576ff0(int a0);
    int Func_577010(int a0);
    int Func_577030(int a0);
    int Func_577050(int a0);
    int Func_5770d0(int a0);
    int Func_5770f0(int a0);
    int Func_577110(int a0);
    int Func_577130(int a0);
    int Func_577150(int a0);
    int Func_577170(int a0);
    int Func_577190(int a0);
    int Func_5771b0(int a0);
    int Func_5771d0(int a0);
    int Func_5771f0(int a0);
    int Func_577210(int a0);
    int Func_577230(int a0);
    int Func_577250(int a0);
    int Func_577270(int a0);
    int Func_5772b0(int a0);
    int Func_5772d0(int a0);
    int Func_585a00();
    void Func_57ac30(); // 0x57ac30
    void Func_57ad50(); // 0x57ad50
    int Func_57b160(int, int, int, int, int); // 0x57b160
    int Func_57b520(int a0, int a1, int a2, int a3);
    void Func_5b2470(int, int); // 0x5b2470
    CUnk_56061a* Func_5b2770(int a0, int a1);
    void Func_57b490(); // 0x57b490
    void Func_57b510();
    bool Func_587940();
    char Func_561250();
    char Func_561260();
    char Func_560780();
    int Func_57b0a0();
    int Func_57b0c0();
    int Func_57b0e0();
    bool Func_590320(int a0, int a1, int a2, int a3);
    bool Func_564930(int a0);
    bool Func_564970(int a0);
    bool Func_5649e0(int a0);
    bool Func_564a50(int a0);
    bool Func_564b60(int a0);
    bool Func_564bd0(int a0);
    bool Func_564c40(int a0);
    bool Func_564cb0(int a0);
    bool Func_568290(int a0);
    void Func_5649c0(int a0, char a1);
    void Func_564a30(int a0, char a1);
    void Func_564aa0(int a0, char a1);
    void Func_564af0(int a0, char a1);
    void Func_564b40(int a0, char a1);
    void Func_564bb0(int a0, char a1);
    void Func_564c20(int a0, char a1);
    void Func_564c90(int a0, char a1);
    void Func_564d00(int a0, char a1);
    void Func_568300(int a0, char a1);
    char pad_0[0x1];
    char field_1; // +0x1
    char pad_2[0x2];
    PoolFlags* field_4; // +0x4
    int field_8; // +0x8
    char pad_c[0x4];
    short field_10; // +0x10
    short field_12; // +0x12
    short field_14; // +0x14
    short field_16; // +0x16
    short field_18; // +0x18
    short field_1a; // +0x1a
    char pad_1c[0x2];
    char field_1e; // +0x1e
    char pad_1f[0xd];
    int field_2c; // +0x2c
    float field_30; // +0x30
    float field_34; // +0x34
    float field_38; // +0x38
    char pad_3c[0x4];
    int field_40; // +0x40
    char pad_44[0x40];
    char field_84; // +0x84
    char field_85; // +0x85
    char pad_86[0xe];
    int field_94[1]; // +0x94
    int field_98[1]; // +0x98
    char pad_9c[0x14];
    int field_b0; // +0xb0
    char pad_b4[0x4];
    int field_b8; // +0xb8
    int field_bc; // +0xbc
    char pad_c0[0x1c];
    char field_dc; // +0xdc
    char field_dd; // +0xdd
    char pad_de[0x1a0a];
    int field_1ae8; // +0x1ae8
    char pad_1aec[0x28];
    int field_1b14; // +0x1b14
    char pad_1b18[0x2c38];
    char field_4750; // +0x4750
    char field_4751; // +0x4751
    char field_4752; // +0x4752
};

class CUnk_56061a_2 { // placeholder: class unknown (row 0x56061a)
public:
    void Func_5b1300();
    void Func_5b12d0();
    void Func_5b1320(float a0);
    void Func_5b1350(float a0, float a1, float a2);
    void Func_5b1390(float a0, float a1, float a2);
    void SetRotateZOnly(float heading);          // 0x5b1f00
    void SetRotateZ(float heading);              // 0x5b2040
    void SetRotate(const float* quat);           // 0x5b21c0
    void UpdateRwMatrix(float* rw);              // 0x5b11d0
    CUnk_56061a_2* Func_5b1180(CUnk_56061a_2* p0);
    CUnk_56061a_2* Func_568a90(float a0, float a1, float a2, float a3);
    CUnk_56061a_2* Func_587900(CUnk_56061a_2* p0, CUnk_56061a_2* p1, CUnk_56061a_2* p2, CUnk_56061a_2* p3);
    void Func_56c140();
    void Func_5b31c0(CUnk_56061a_2* p0, CUnk_56061a_2* p1);
    void Func_5b3160(CUnk_56061a_2* p0, CUnk_56061a_2* p1);
    CUnk_56061a_2* Func_5b1250(CUnk_56061a_2* p0);
    float field_0; // +0x0
    float field_4; // +0x4
    float field_8; // +0x8
    float field_c; // +0xc
    float field_10; // +0x10
    float field_14; // +0x14
    float field_18; // +0x18
    unsigned int field_1c; // +0x1c
    float field_20; // +0x20
    float field_24; // +0x24
    float field_28; // +0x28
    char pad_2c[0x4];
    float field_30; // +0x30
    float field_34; // +0x34
    float field_38; // +0x38
    char pad_3c[0x4];
    unsigned int field_40; // +0x40
    char pad_44[0x20];
    float field_64; // +0x64
    float field_68; // +0x68
    float field_6c; // +0x6c
    char pad_70[0x2a4];
    CUnk_56061a_2* field_314; // +0x314
    CUnk_56061a_2* field_318; // +0x318
    char pad_31c[0xa];
    char field_326; // +0x326
};

class CUnk_56061a_3 { // placeholder: class unknown (row 0x56061a)
public:
    void Func_560710(CUnk_56061a_3* p0, int a1);
    CUnk_56061a_3* Func_568320(CUnk_56061a_3* p0, int a1);
    int Func_5aa7c0(int a0);
    int field_0; // +0x0
    int field_4; // +0x4
    int field_8; // +0x8
    int field_c; // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
    int field_18; // +0x18
    int field_1c; // +0x1c
    int field_20; // +0x20
    int field_24; // +0x24
    char pad_28[0x10];
    int field_38[1]; // +0x38
    char pad_3c[0x1c];
    int field_58; // +0x58
};

class CUnk_4437ab { // placeholder: class unknown
public:
    void Func_4504d0(); // 0x4504d0
};

class CUnk_56061a_4 { // placeholder: class unknown (row 0x56061a)
public:
    unsigned char Func_567ce0(int a0);
    unsigned char Func_567d00(int a0);
    unsigned char Func_5682b0(int a0);
    float Func_5772f0(CUnk_56061a_4* p0);
    void Func_564990(int a0, char a1);
    void Func_564a00(int a0, char a1);
    void Func_564a70(int a0, char a1);
    void Func_564ac0(int a0, char a1);
    void Func_564b10(int a0, char a1);
    void Func_564b80(int a0, char a1);
    void Func_564bf0(int a0, char a1);
    void Func_564c60(int a0, char a1);
    void Func_564cd0(int a0, char a1);
    void Func_5682d0(int a0, char a1);
    float field_0[1]; // +0x0
    unsigned char* field_4; // +0x4
    char pad_8[0x18];
    unsigned char field_20; // +0x20
    char pad_21[0x2];
    unsigned char field_23; // +0x23
    char pad_24[0x70];
    int field_94[1]; // +0x94
};

class CUnk_6cb669 { // placeholder: class unknown
public:
    int Func_6cda20(int*); // 0x6cda20
};


// ---- merged from the exe bring-up (build/exe/pending) ----
class CClass_bfd4e0 { public: bool Func_53ebf0(FILE* f); };           // 0x53ebf0
class CClass_b125e0 { public: void Func_4a4fe0(int a); };             // 0x4a4fe0
class CClass_d1dc80 { public: void Func_77b0b0(float a, int b); };    // 0x77b0b0
class CClass_93c998 {
public:
    void Func_512e80(char a); // 0x512e80
    void Func_512eb0(char a); // 0x512eb0
    void Func_513100(char a); // 0x513100
    void Func_513110(char a); // 0x513110
    void Func_514110(char a); // 0x514110
};
class CClass_949960 { public: void Func_6cdba0(bool keepSecond); };   // 0x6cdba0
extern CClass_bfd4e0 gObj_bfd4e0; // 0xbfd4e0
extern CClass_b125e0 gObj_b125e0; // 0xb125e0
extern CClass_d1dc80 gObj_d1dc80; // 0xd1dc80
extern CClass_93c998 gObj_93c998; // 0x93c998
struct CCamera_58a690 {
    void Func_518690(int a, int b, int c); // 0x518690
    void Func_5172f0(float a, int b);      // 0x5172f0
    void Func_517d00();                    // 0x517d00
};
extern CCamera_58a690 gCamera_bfc448;      // 0xbfc448
extern unsigned char gMenuPages_940a32[]; // 0x940a32: pages of 0xe2 bytes, 12 entries of 0x12 (+0 action)
extern unsigned char g_bffbe0;    // 0xbffbe0
extern CClass_949960 gObj_949960; // 0x949960
extern float gField_bfc05c; // 0xbfc05c
extern char gField_bfc063; // 0xbfc063
extern char gField_c33931; // 0xc33931
extern char gField_cb92d2; // 0xcb92d2
extern char gField_cb92d3; // 0xcb92d3
extern float gField_940130; // 0x940130

// 0xc33938. Layout from 0x590720 only.
class CClass_c33938 {
public:
    void Func_590720();
    void Func_586e80(int a);    // 0x586e80
    void Func_587770(char page);
    void Func_587960(bool b);   // radar map tiles for the map page
    void Func_58f1f0();         // menu process
    void Func_593ec0();         // 0x593ec0: user input
    void Func_592ff0(char* a, char* b);  // 0x592ff0
    void Func_58b040(char* a, char* b);  // 0x58b040
    void MapPageInput_58b040(char* a, char* b); // rest of 0x58b040 (map page); not written yet
    void Func_591c50();                  // 0x591c50
    bool Func_592560();                  // 0x592560: redefining a control (waits for a key)
    void Func_591980(int kind);          // 0x591980
    void Func_58ac40(char lr, char* back, char enter); // 0x58ac40
    void Func_587310(int page);          // 0x587310: switch page
    bool Func_590b70(char lr, char enter); // 0x590b70
    void Func_5913b0();                  // 0x5913b0
    void Func_586f50();                  // 0x586f50
    void Func_590490();                  // 0x590490: save settings
    void Func_587690(char lr);           // 0x587690
    void Func_58a600(int page, const char* title, const char* text); // 0x58a600: message page
    void Func_5882f0();                  // 0x5882f0
    void Func_588190();                  // 0x588190: menu opening state
    void Func_590350();                  // 0x590350
    void Func_586ad0();                  // 0x586ad0: load the front-end textures
    void Func_586cb0(char second);       // 0x586cb0: background set (frontend2 / frontend3)
    void Func_5870c0(int dir);           // 0x5870c0
    void Func_58f230(char a, char b, char c, char d, char e); // 0x58f230
    float Func_587080(float y); // y scaled from 448 lines to the screen height
    unsigned char Func_587ad0(); // entries on the page
    bool Func_5874d0();         // up pressed
    bool Func_587540();         // down pressed
    bool Func_5875b0();         // left pressed
    bool Func_587620();         // right pressed
    void Func_58c9c0();         // 0x58c9c0
    void Func_58a690();         // 0x58a690
    void Func_5900c0();         // 0x5900c0: draw the front end
    void Func_5876e0();         // 0x5876e0
    void Func_58f510();         // 0x58f510: draw the background and the page
    float Func_587040(float x); // x scaled from 640 to the screen width
    void Func_588dc0();         // 0x588dc0: map page
    void Func_5933b0();         // 0x5933b0
    void Func_5916e0();         // 0x5916e0
    void Func_58d120(bool a);   // 0x58d120: standard pages
    void Func_5885a0();         // 0x5885a0: stats page
    void Func_589ee0();         // 0x589ee0: briefs page
    void Func_5883c0();         // 0x5883c0
    void Func_591750(int a);    // 0x591750: controls list
    float Func_58a400(float x, float y, float minH, float maxH, float w, float value, int gap); // 0x58a400: slider
    bool Func_590320_m(int x1, int x2, int y1, int y2); // 0x590320: mouse in rect
    void Func_587c90(const char* key, int y); // 0x587c90: message box
    void Func_590b50();         // 0x590b50
    void Func_590b30(int a);    // 0x590b30
    void Func_5920a0(int a);    // 0x5920a0
    char  pad_0[0x21];
    char  field_21; // +0x21
    char  pad_22[0x2];
    int   field_24; // +0x24
    char  pad_28[0x14];
    int   field_3c; // +0x3c
    float field_40; // +0x40
    char  field_44; // +0x44
    char  field_45; // +0x45
    char  field_46; // +0x46
    char  field_47; // +0x47
    char  field_48; // +0x48
    char  field_49; // +0x49
    char  field_4a; // +0x4a
    char  field_4b; // +0x4b
    char  field_4c; // +0x4c
    char  field_4d; // +0x4d
    char  field_4e; // +0x4e
    char  field_4f; // +0x4f
    char  field_50; // +0x50
    char  field_51; // +0x51
    char  field_52; // +0x52
    char  pad_53[0x31];
    char  field_84; // +0x84
    char  pad_85[0x7];
    char  field_8c; // +0x8c
    char  pad_8d[0x1b];
    int   field_a8; // +0xa8
    char  field_ac; // +0xac
    char  field_ad; // +0xad
    char  field_ae; // +0xae
    char  field_af; // +0xaf
    char  field_b0; // +0xb0
    char  field_b1; // +0xb1
    char  field_b2; // +0xb2
    char  pad_b3[0xd];
    char  field_c0; // +0xc0
    char  field_c1; // +0xc1
    char  pad_c2[0x2];
    int   field_c4; // +0xc4
    int   field_c8; // +0xc8
    char  field_cc; // +0xcc
    char  pad_cd[0x3];
    int   field_d0; // +0xd0
    int   field_d4; // +0xd4
    int   field_d8; // +0xd8
    char  pad_dc[0x8];
    char  field_e4; // +0xe4
    char  pad_e5[0x2];
    char  field_e7; // +0xe7
    char  pad_e8[0x19f2];
    char  field_1ada; // +0x1ada
};
extern CClass_c33938 gObj_c33938; // 0xc33938
#define MB(o) (*(unsigned char*)((char*)this + (o)))
#define MW(o) (*(short*)((char*)this + (o)))
#define MD(o) (*(int*)((char*)this + (o)))
#define MF(o) (*(float*)((char*)this + (o)))
float Func_737a70(const char* s, bool a, bool b); // 0x737a70: string width
#define SPR(off) ((CSprite_757ee0*)((char*)this + (off)))
struct CText_593ec0 {
    const char* Get(const char* key); // 0x6cda20
};
extern CText_593ec0 gText_949960;                                      // 0x949960
extern int gSaveSlots_ca3c50[]; // 0xca3c50
extern int gSaveSlotState_ca3c54[]; // 0xca3c54
#define gTime2_c0fd78 gTime2_c0fd78_top
extern unsigned gTime2_c0fd78_top; // 0xc0fd78
extern unsigned char gMouseCur_c007b8b[0x14]; // 0xc007b8: current mouse (bytes)
extern unsigned char gMouseOld_c007ccb[0x14]; // 0xc007cc: previous mouse
struct CAudioEngine_593ec0 {
    void Func_512f80(int ev, float a, float b); // 0x512f80: front-end sound
    void Func_5130f0(int a, int b);             // 0x5130f0
    void Func_5140c0(unsigned char station, int b); // 0x5140c0: radio preview
};
extern CAudioEngine_593ec0 gAudio_93c998_593;                          // 0x93c998
extern char          gArr_c100d0[];  // 0xc100d0: 0x190-byte player records, +0 ped, +0xb0 another pointer
extern unsigned char gField_c100bc;  // 0xc100bc: current player index

extern float gF_c0fd58; // 0xc0fd58
extern float gF_c0fd50; // 0xc0fd50
extern float gF_c0fd48; // 0xc0fd48
extern float gF_c0fd54; // 0xc0fd54
extern float gF_c0fd44; // 0xc0fd44
extern unsigned char gB_c0fd3a; // 0xc0fd3a
extern unsigned char gB_c0fd39; // 0xc0fd39
extern unsigned char gB_c0fd7c; // 0xc0fd7c
extern unsigned char gB_c0fd7d; // 0xc0fd7d
extern unsigned char gB_c0fd38; // 0xc0fd38
extern int gD_c0fd60; // 0xc0fd60
extern int gD_c0fd64; // 0xc0fd64
extern int gD_c0fd68; // 0xc0fd68
extern int gD_c0fd6c; // 0xc0fd6c
extern int gD_c0fd5c; // 0xc0fd5c
extern int gD_c0fd74; // 0xc0fd74
extern int gD_c0fd40; // 0xc0fd40
extern int gD_c0fd3c; // 0xc0fd3c
extern int gD_c0fd70; // 0xc0fd70
extern int gD_c0fd78; // 0xc0fd78
extern unsigned gCounterPerMs;          // 0xc0fd24
extern __int64 (*g_pfnReadCounter)();   // 0xc0fd20
extern __int64 gCounterStart;           // 0xc0fd30
__int64 GetPerformanceCounter();        // 0x57a570
__int64 Func_57a590();                  // 0x57a590: fallback counter (no performance counter)



FILE* FileOpen(const char* name, const char* mode);  // 0x5488a0
int   FileRead(FILE* f, void* buf, int size);         // 0x5488f0
bool  FileSeek(FILE* f, long offset, int origin);     // 0x548930
int   FileClose(FILE* f);                             // 0x548970
void  SetWorkDir(const char* dir);                    // 0x548760
void  SetUserFilesWorkDir();                          // 0x548800



extern char gArr_c355a8[0x190]; // 0xc355a8
extern char gArr_c35738[0x190]; // 0xc35738
extern char gArr_c358c8[0x190]; // 0xc358c8
extern char gArr_c36168[0x190]; // 0xc36168
extern char gArr_c100d0[];      // 0xc100d0: player records (0x190 bytes)
extern unsigned char gField_c100bc; // 0xc100bc
extern unsigned char gB_c354ba; // 0xc354ba
extern unsigned char gB_c354bb; // 0xc354bb
extern unsigned char gB_c354d2; // 0xc354d2
extern unsigned char gB_c354d3; // 0xc354d3
extern unsigned char gB_c35528; // 0xc35528
extern unsigned char gB_c35529; // 0xc35529
extern unsigned char gB_c3552a; // 0xc3552a
extern unsigned char gB_c3552b; // 0xc3552b
extern unsigned char gB_c35596; // 0xc35596
extern int gD_c354bc; // 0xc354bc
extern int gD_c354c0; // 0xc354c0
extern int gD_c354c4; // 0xc354c4
extern int gD_c3550c; // 0xc3550c
extern int gD_c35510; // 0xc35510
extern int gD_c35514; // 0xc35514
extern int gD_c35518; // 0xc35518
extern int gD_c3551c; // 0xc3551c
extern int gD_c35520; // 0xc35520
extern int gD_c35524; // 0xc35524
extern int gD_c3552c; // 0xc3552c
extern int gD_c35530; // 0xc35530
extern int gD_c35534; // 0xc35534
extern int gD_c35538; // 0xc35538
extern int gD_c3553c; // 0xc3553c
extern int gD_c35540; // 0xc35540
extern int gD_c35544; // 0xc35544
extern int gD_c35548; // 0xc35548
extern int gD_c3554c; // 0xc3554c
extern int gD_c35550; // 0xc35550
extern int gD_c35554; // 0xc35554
extern int gD_c35558; // 0xc35558
extern int gD_c3555c; // 0xc3555c
extern int gD_c35560; // 0xc35560
extern int gD_c35564; // 0xc35564
extern int gD_c35568; // 0xc35568
extern int gD_c3556c; // 0xc3556c
extern int gD_c35570; // 0xc35570
extern int gD_c35574; // 0xc35574
extern int gD_c35578; // 0xc35578
extern int gD_c3557c; // 0xc3557c
extern int gD_c35580; // 0xc35580
extern int gD_c35584; // 0xc35584
extern int gD_c35588; // 0xc35588
extern int gD_c3559c; // 0xc3559c
extern int gD_c355a0; // 0xc355a0
extern int gD_c355a4; // 0xc355a4
extern int gD_c35a58; // 0xc35a58
extern int gD_c35a60; // 0xc35a60
extern int gD_c362f8; // 0xc362f8
extern int gD_c362fc; // 0xc362fc
extern float gF_9409e8; // 0x9409e8
extern float gF_9409ec; // 0x9409ec
extern float gF_c354c8; // 0xc354c8
extern float gF_c354cc; // 0xc354cc
extern float gF_c3558c; // 0xc3558c
extern float gF_c35590; // 0xc35590
extern short gW_c354b8; // 0xc354b8
extern short gW_c354d0; // 0xc354d0
extern short gW_c35594; // 0xc35594
extern short gW_c35598; // 0xc35598
extern short gW_c36300; // 0xc36300
extern short gW_c36304; // 0xc36304


extern int gField_c35a60; // 0xc35a60
extern int gField_c362fc; // 0xc362fc
extern int gField_c35a58; // 0xc35a58
extern char gArr_c355a8[0x190]; // 0xc355a8
extern char gArr_c35738[0x190]; // 0xc35738
extern char gArr_c358c8[0x190]; // 0xc358c8
extern char gArr_c36168[0x190]; // 0xc36168
extern float gField_c35590; // 0xc35590
extern float gField_c3558c; // 0xc3558c
extern int gField_c355a4; // 0xc355a4
extern int gField_c355a0; // 0xc355a0
extern int gField_c3559c; // 0xc3559c
extern char  gField_c35596;                                        // 0xc35596
extern short gField_c35598; // 0xc35598
extern short gField_c35594; // 0xc35594
extern char  gField_c3552b;                                        // 0xc3552b
extern int gField_c35588; // 0xc35588
extern int gField_c35574; // 0xc35574
extern int gField_c35580; // 0xc35580
extern int gField_c3557c; // 0xc3557c
extern int gField_c35578; // 0xc35578
extern float gArr_c3550c[7];                                       // 0xc3550c
extern char  gArr_c35de8[7][0x80];                                 // 0xc35de8

struct CRect_757ee0 { float left, bottom, right, top; };
struct CRGBA_72f340 { unsigned char r, g, b, a; CRGBA_72f340(unsigned char r, unsigned char g, unsigned char b, unsigned char a); };
struct CHudColours_c3633c {
    CRGBA_72f340* Get(CRGBA_72f340* out, unsigned char i);
    CRGBA_72f340* GetRGB(CRGBA_72f340* out, unsigned char i, unsigned char a);
};
// CSprite2d-like: texture pointer; 0x757ee0 draws, 0x7569b0 sets the texture by name.
struct CSprite_757ee0 {
    void Func_757ee0(const CRect_757ee0& rc, const CRGBA_72f340& c); // 0x757ee0
    void Func_7569b0(const char* name);                               // 0x7569b0
    void Delete();                                                    // 0x756980
    void* texture;
};
void Func_756aa0();                                                 // 0x756aa0
void Func_757690(const CRect_757ee0& rc, const CRGBA_72f340& c);    // 0x757690: draw a filled rect
extern CSprite_757ee0 gLoadingSprites[7];  // 0xc36454
extern char*  gRwEngineInstance;           // 0xd23664
extern int    gField_ca3db0;               // 0xca3db0
extern int    gField_ca3db4;               // 0xca3db4
extern int    gLoadingScreenIndex;         // 0x940a04
extern bool   gLoadingFading;              // 0xc3642c
extern bool   gField_c3642e;               // 0xc3642e
extern bool   gField_c3642f;               // 0xc3642f
extern bool   gField_c36432;               // 0xc36432
extern unsigned char gLoadingAlpha;        // 0xc36430

void SetWorkDir(const char* dir);              // 0x548760
int  AddTxdSlot(const char* name);             // 0x7662c0
bool LoadTxd(int slot, const char* path);      // 0x7666f0
void AddTxdRef(int slot);                      // 0x766060
void PushCurrentTxd();                         // 0x765cd0
void SetCurrentTxd(int slot);                  // 0x766020
void PopCurrentTxd();                          // 0x765ce0
unsigned Func_637260();                        // 0x637260: time in ms
extern bool  gLoadingInited;                   // 0xc36428
extern float gLoadingStartTime;                // 0xc3644c: seconds

// RenderWare calls (library code): 0x8229a0 camera begin update, 0x822990 end update,
// engine table +0x20 render state set (shapes from memory, unverified).
int  Func_8229a0(void* cam);             // 0x8229a0
void Func_822990(void* cam);             // 0x822990
void Func_7615a0();                      // 0x7615a0: default render states
void Func_59c870();                      // 0x59c870: draws the loading screen
void Func_59cc50();                      // 0x59cc50: loading bar
void Func_637290(void* cam);             // 0x637290: show the frame
extern void* gp_ca3da8;                  // 0xca3da8: main camera
extern char* gRwEngineInstance;          // 0xd23664
extern int   gLoadingScreenIndex;        // 0x940a04
extern bool  gLoadingFading;             // 0xc3642c
extern bool  gField_c3642e;              // 0xc3642e
extern unsigned char gLoadingAlpha;      // 0xc36430

static void RenderLoadingFrame() {
    if (!Func_8229a0(gp_ca3da8))
        return;
    Func_7615a0();
    (*(int (**)(int, int))(gRwEngineInstance + 0x20))(0xc, 1);
    Func_59c870();
    if (gLoadingScreenIndex > 0 && (!gLoadingFading || gLoadingScreenIndex != 1))
        Func_59cc50();
    Func_822990(gp_ca3da8);
    Func_637290(gp_ca3da8);
}

void Func_827260(void* m); // 0x827260 (RenderWare): matrix destroy

// 0x48-byte matrix: four 3-float rows (stride 0x10) and an attached RenderWare matrix.
struct CMatrix_5b2470 {
    void Func_5b2470(float* rw, bool owns);
    float rows[4][4];  // +0x0
    float* attached;   // +0x40
    int    owns;       // +0x44
};

// Matrix links (0x54 bytes: a CMatrix of 0x48 with the RW matrix at +0x40 and "owns it" at +0x44,
// then owner +0x48, prev +0x4c, next +0x50) and the list object at 0xc01600: used head/tail at
// +0x0/+0x54, a second list at +0xa8/+0xfc, free head/tail at +0x150/+0x1a4, the array at +0x1f8.
struct CMatrixLink_55f {
    CMatrixLink_55f();  // 0x55fcb0
    ~CMatrixLink_55f(); // 0x5b1130
    float m[16];
    void* rwMatrix;     // +0x40
    int   ownsRw;       // +0x44
    void* owner;        // +0x48
    CMatrixLink_55f* prev; // +0x4c
    CMatrixLink_55f* next; // +0x50
};
struct CMatrixLinkList_55f {
    void Init(int n);   // 0x55fcc0
    CMatrixLink_55f usedHead, usedTail, keepHead, keepTail, freeHead, freeTail;
    CMatrixLink_55f* links; // +0x1f8
};
void RwMatrixDestroy_827260(void* m); // 0x827260 (RenderWare)
// 0x55fcb0
CMatrixLink_55f::CMatrixLink_55f() {
    rwMatrix = 0;
    ownsRw = 0;
}

// n links, all on the free list
// 0x55fcc0
void CMatrixLinkList_55f::Init(int n) {
    links = new CMatrixLink_55f[n];
    usedHead.next = &usedTail;
    freeHead.next = &freeTail;
    usedTail.prev = &usedHead;
    keepHead.next = &keepTail;
    keepTail.prev = &keepHead;
    freeTail.prev = &freeHead;
    for (int i = n - 1; i >= 0; i--) {
        CMatrixLink_55f* l = &links[i];
        l->next = freeHead.next;
        freeHead.next->prev = l;
        l->prev = &freeHead;
        freeHead.next = l;
    }
}

extern CMatrixLinkList_55f gMatrixLinks_c01600; // 0xc01600
// 0x5603b0
void Func_5603b0() { gMatrixLinks_c01600.Init(900); }

// QueryPerformanceCounter, returned as a 64-bit value.
// 0x560710
void CUnk_56061a_3::Func_560710(CUnk_56061a_3* p0, int a1) { field_14 = p0->field_0; field_18 = p0->field_4; field_1c = p0->field_8; field_58 = a1; }

// 0x560780
char CUnk_56061a::Func_560780() {
    if (field_b0) {
        return 1;
    }
    return field_dd != 0;
}

extern char* gPlayerPeds_560c[];  // 0xc100d0 (0x190 per player: ped +0)
extern unsigned char gPlayerIndex_560c; // 0xc100bc
// the player's position (its vehicle's when in one)
// 0x560ce0
float* FindPlayerCoors_560ce0(float* out, int player) {
    if (player < 0)
        player = gPlayerIndex_560c;
    char* p = gPlayerPeds_560c[player * 100];
    if (!p) {
        out[0] = out[1] = out[2] = 0;
        return out;
    }
    char* e = p;
    if ((*(unsigned*)(p + 0x46c) & 0x100) && *(char**)(p + 0x58c))
        e = *(char**)(p + 0x58c);
    float* v = *(char**)(e + 0x14) ? (float*)(*(char**)(e + 0x14) + 0x30) : (float*)(e + 4);
    out[0] = v[0];
    out[1] = v[1];
    out[2] = v[2];
    return out;
}

// The vehicle of player i (current if < 0): ped (+0) whose flags +0x46c has 0x100 (in a vehicle)
// give its +0x58c; with b set the record's +0xb0 is preferred. NULL otherwise. Names from behaviour
// would need more evidence: placeholders.
// 0x560da0
void* Func_560da0(int i, bool b) {
    if (i < 0)
        i = gField_c100bc;
    char* rec = gArr_c100d0 + i * 0x190;
    char* ped = *(char**)rec;
    if (!ped || !(*(unsigned*)(ped + 0x46c) & 0x100))
        return 0;
    if (b && *(void**)(rec + 0xb0))
        return *(void**)(rec + 0xb0);
    return *(void**)(ped + 0x58c);
}

// player's ped (player -1: the current player)
// 0x560ee0
char* Func_560ee0(int player) {
    if (player < 0)
        player = gField_c100bc;
    return *(char**)(gArr_c100d0 + player * 0x190);
}

extern char gPlayerIndex_560f[];        // 0xc100bc
extern char gPlayerInfos_560f[][400];   // 0xc100d0
// ped (+4) of player i (current if < 0)
// 0x560f00
char* FindPlayerPed_560f00(int i) {
    if (i < 0)
        i = (unsigned char)gPlayerIndex_560f[0];
    return *(char**)(gPlayerInfos_560f[i] + 4);
}

// 0x561250
char CUnk_56061a::Func_561250() { return field_dc == 1; }

// 0x561260
char CUnk_56061a::Func_561260() { return field_dc == 2; }

// 0x561580
void CUnk_56061a::Func_561580(int a0) {}

extern int gTimeInMs_562;                 // 0xc0fd74
extern char gPlayerIndex_562;             // 0xc100bc
extern char gPlayerInfos_562[][400];      // 0xc100d0
void Func_444000_562();                   // 0x444000
void RemoveModel_562(int id);             // 0x40a060
struct CPlayerInfo_562 {
    void Clear();
    void LoadPlayerSkin();
    int d[100];
};
// resets the player info (ped, vehicle, money, stats, timers); a loaded parachute model goes away
// 0x562170
void CPlayerInfo_562::Clear() {
    d[0] = 0;
    d[0x2c] = 0;
    if (d[0x2d]) {
        *(unsigned*)(d[0x2d] + 0x40) &= 0xfbffffff;
        d[0x2d] = 0;
    }
    *(float*)&d[0x4d] = 1.0f;
    d[0x2f] = 0;
    d[0x2e] = 0;
    *(short*)&d[0x4c] = 0;
    d[0x37] = 0;
    *(short*)&d[0x35] = 0;
    d[0x33] = 0;
    d[0x3f] = 0;
    d[0x42] = 0;
    d[0x34] = gTimeInMs_562;
    d[0x44] = 0;
    d[0x30] = 0;
    d[0x47] = 0;
    d[0x31] = 3;
    d[0x49] = 0;
    d[0x39] = 0;
    d[0x4b] = 0;
    d[0x3a] = 0;
    d[0x3b] = 0;
    d[0x3d] = 0;
    d[0x3c] = 0;
    d[0x3e] = 0;
    d[0x40] = 0;
    d[0x41] = 0;
    d[0x43] = 0;
    d[0x45] = 0;
    d[0x46] = 0;
    d[0x48] = 0;
    d[0x4a] = 0;
    *(short*)&d[0x53] = 0;
    *((char*)this + 0x14e) = 0;
    *(int*)((char*)this + 0x14f) = 0x6464;
    *((char*)this + 0x153) = 1;
    d[0x4e] = 0;
    d[0x4f] = 0;
    d[0x50] = 0;
    *(short*)(gPlayerInfos_562[(unsigned char)gPlayerIndex_562] + 0x144) = 0;
    d[0x52] = 0;
    *(short*)((char*)this + 0x156) = 1;
    *(char*)&d[0x55] = 0;
    *(char*)&d[0x56] = 0;
    d[99] = 0;
    if (*(char*)&d[0x62]) {
        Func_444000_562();
        if (*(char*)&d[0x62]) {
            RemoveModel_562(0x173);
            *(char*)&d[0x62] = 0;
            d[99] = 0;
        }
    }
}

void  RwTextureDestroy_562(void* t);         // 0x828060
void* GetPlayerSkinTexture_562(const char* name); // 0x73e970
// the player skin texture from the skin name (+0x164)
// 0x5625d0
void CPlayerInfo_562::LoadPlayerSkin() {
    void*& t = *(void**)((char*)this + 0x184);
    if (t) {
        RwTextureDestroy_562(t);
        t = 0;
    }
    t = GetPlayerSkinTexture_562((char*)this + 0x164);
}

struct CWantedInit_564 {
    void Func_57b490(); // 0x57b490
};
struct CClothesDesc_564 {
    void Construct();   // 0x5bbeb0
    void Init();        // 0x5bb5f0
};
extern char gPoliceScannerVtbl_8a9000[];         // 0x8a9000: CAEPoliceScannerAudioEntity (RTTI)
struct CPlayerData_564 { char* wanted; char* clothes; void Construct(); };
// player data: creates the wanted object (0x29c, police scanner audio entity at +0x21c) and the
// clothes description (0x78) if missing, then resets both. Behavioural (no EH frame).
// 0x564830
void CPlayerData_564::Construct() {
    if (!wanted) {
        char* w = (char*)::operator new(0x29c);
        if (w) {
            *(int*)(w + 0x22c) = 0;
            *(char**)(w + 0x21c) = gPoliceScannerVtbl_8a9000;
        }
        wanted = w;
    }
    ((CWantedInit_564*)wanted)->Func_57b490();
    if (!clothes) {
        char* c = (char*)::operator new(0x78);
        if (c)
            ((CClothesDesc_564*)c)->Construct();
        clothes = c;
    }
    ((CClothesDesc_564*)clothes)->Init();
}

// 0x564930
bool CUnk_56061a::Func_564930(int a0) { return field_4[a0].free; }

// 0x564970
bool CUnk_56061a::Func_564970(int a0) { return field_4[a0].free; }

// 0x564990
void CUnk_56061a_4::Func_564990(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x5649c0
void CUnk_56061a::Func_5649c0(int a0, char a1) { field_4[a0].id = a1; }

// 0x5649e0
bool CUnk_56061a::Func_5649e0(int a0) { return field_4[a0].free; }

// 0x564a00
void CUnk_56061a_4::Func_564a00(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564a30
void CUnk_56061a::Func_564a30(int a0, char a1) { field_4[a0].id = a1; }

// 0x564a50
bool CUnk_56061a::Func_564a50(int a0) { return field_4[a0].free; }

// 0x564a70
void CUnk_56061a_4::Func_564a70(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564aa0
void CUnk_56061a::Func_564aa0(int a0, char a1) { field_4[a0].id = a1; }

// 0x564ac0
void CUnk_56061a_4::Func_564ac0(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564af0
void CUnk_56061a::Func_564af0(int a0, char a1) { field_4[a0].id = a1; }

// 0x564b10
void CUnk_56061a_4::Func_564b10(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564b40
void CUnk_56061a::Func_564b40(int a0, char a1) { field_4[a0].id = a1; }

// 0x564b60
bool CUnk_56061a::Func_564b60(int a0) { return field_4[a0].free; }

// 0x564b80
void CUnk_56061a_4::Func_564b80(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564bb0
void CUnk_56061a::Func_564bb0(int a0, char a1) { field_4[a0].id = a1; }

// 0x564bd0
bool CUnk_56061a::Func_564bd0(int a0) { return field_4[a0].free; }

// 0x564bf0
void CUnk_56061a_4::Func_564bf0(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564c20
void CUnk_56061a::Func_564c20(int a0, char a1) { field_4[a0].id = a1; }

// 0x564c40
bool CUnk_56061a::Func_564c40(int a0) { return field_4[a0].free; }

// 0x564c60
void CUnk_56061a_4::Func_564c60(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564c90
void CUnk_56061a::Func_564c90(int a0, char a1) { field_4[a0].id = a1; }

// 0x564cb0
bool CUnk_56061a::Func_564cb0(int a0) { return field_4[a0].free; }

// 0x564cd0
void CUnk_56061a_4::Func_564cd0(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564d00
void CUnk_56061a::Func_564d00(int a0, char a1) { field_4[a0].id = a1; }

// pool header as CPools::Initialise builds it (see include/Pool.h; +0x10 = owns its arrays)
struct CPoolRaw_566000 {
    void*          objects;
    unsigned char* flags;
    int            size;
    int            firstFree;
    bool           ownsArrays;
};
extern CPoolRaw_566000* gPools_c0189c[17]; // 0xc0189c: ptr nodes, double nodes, entry info, peds, vehicles,
                                           // buildings, objects, dummies, col models, tasks, events, point
                                           // routes, patrol routes, node routes, task allocators, ped
                                           // intelligence, ped attractors
static CPoolRaw_566000* NewPool_566000(int n, int elemSize) {
    CPoolRaw_566000* p = new CPoolRaw_566000;
    if (!p)
        return 0;
    p->objects = new char[n * elemSize];
    p->flags = new unsigned char[n];
    p->ownsArrays = true;
    p->size = n;
    p->firstFree = -1;
    for (int i = 0; i < n; i++) {
        p->flags[i] |= 0x80;
        p->flags[i] &= 0x80;
    }
    return p;
}
// creates the entity / task / event pools
// 0x566000
void Func_566000() {
    static const int def[17][2] = {
        {70000, 8}, {3200, 12}, {500, 20}, {140, 0x7c4}, {110, 0xa18}, {13500, 0x38}, {350, 0x19c},
        {2550, 0x38}, {10150, 0x30}, {500, 0x80}, {200, 0x44}, {64, 100}, {32, 0x1a4}, {64, 0x24},
        {16, 0x20}, {140, 0x294}, {64, 0xc4}};
    for (int i = 0; i < 17; i++)
        gPools_c0189c[i] = NewPool_566000(def[i][0], def[i][1]);
}

// 0x567bf0
bool CUnk_56061a::Func_567bf0(int a0, int a1, int a2) { return false; }

// 0x567c00
bool CUnk_56061a::Func_567c00(int a0, int a1, int a2) { return false; }

// 0x567ce0
unsigned char CUnk_56061a_4::Func_567ce0(int a0) { return field_4[a0] & 127; }

// 0x567d00
unsigned char CUnk_56061a_4::Func_567d00(int a0) { return field_4[a0] & 127; }

struct CPtrNodePool_567 {
    void* New();
    char* objects;
    unsigned char* flags;
    int size;
    int firstFree;
};
extern CPtrNodePool_567* gPtrNodeSinglePool_c0189c; // 0xc0189c
// pool New for 8-byte list nodes (see include/Pool.h)
// 0x567d20
void* CPtrNodePool_567::New() {
    struct Slot { char data[8]; };
    ObjectPool<Slot>* pool = reinterpret_cast<ObjectPool<Slot>*>(this);
    bool wrapped = false;
    do {
        if (++firstFree == size) {
            firstFree = 0;
            if (wrapped)
                return 0;
            wrapped = true;
        }
    } while (!PoolIsFree(pool, firstFree));
    PoolSetFree(pool, firstFree, false);
    PoolSetId(pool, firstFree, PoolGetId(pool, firstFree) + 1);
    return objects + firstFree * 8;
}

struct CPtrNodeDoublePool_567 {
    void* New();
    char* objects;
    unsigned char* flags;
    int size;
    int firstFree;
};
extern CPtrNodeDoublePool_567* gPtrNodeDoublePool_c018a0; // 0xc018a0
// pool New for 12-byte list nodes (see include/Pool.h)
// 0x567da0
void* CPtrNodeDoublePool_567::New() {
    struct Slot { char data[12]; };
    ObjectPool<Slot>* pool = reinterpret_cast<ObjectPool<Slot>*>(this);
    bool wrapped = false;
    do {
        if (++firstFree == size) {
            firstFree = 0;
            if (wrapped)
                return 0;
            wrapped = true;
        }
    } while (!PoolIsFree(pool, firstFree));
    PoolSetFree(pool, firstFree, false);
    PoolSetId(pool, firstFree, PoolGetId(pool, firstFree) + 1);
    return objects + firstFree * 12;
}

// single-linked list node allocation (operator new in the original)
// 0x567e30
void* PtrNodeSingleAlloc_567e30(size_t) { return gPtrNodeSinglePool_c0189c->New(); }

// single-linked list node free (operator delete in the original)
// 0x567e40
void PtrNodeSingleFree_567e40(void* p) {
    CPtrNodePool_567* pool = gPtrNodeSinglePool_c0189c;
    int i = (int)((char*)p - pool->objects) >> 3;
    pool->flags[i] |= 0x80;
    if (i < pool->firstFree)
        pool->firstFree = i;
}

// double-linked list node allocation (operator new in the original)
// 0x567e70
void* PtrNodeDoubleAlloc_567e70(size_t) { return gPtrNodeDoublePool_c018a0->New(); }

// double-linked list node free (operator delete in the original)
// 0x567e80
void PtrNodeDoubleFree_567e80(void* p) {
    CPtrNodeDoublePool_567* pool = gPtrNodeDoublePool_c018a0;
    int i = (int)((char*)p - pool->objects) / 12;
    pool->flags[i] |= 0x80;
    if (i < pool->firstFree)
        pool->firstFree = i;
}

struct CPtrNodeDouble_567 { void* item; CPtrNodeDouble_567* next; CPtrNodeDouble_567* prev; };
struct CPtrListDouble_567 {
    void Flush(); // 0x567f20
    CPtrNodeDouble_567* head;
};
// unlinks every node and returns it to the double-node pool
// 0x567f20
void CPtrListDouble_567::Flush() {
    CPtrNodeDouble_567* n = head;
    while (n) {
        CPtrNodeDouble_567* next = n->next;
        if (head == n)
            head = next;
        if (n->prev)
            n->prev->next = n->next;
        if (n->next)
            n->next->prev = n->prev;
        CPoolRaw_566000* pool = gPools_c0189c[1];
        int i = (int)(n - (CPtrNodeDouble_567*)pool->objects);
        pool->flags[i] |= 0x80;
        if (i < pool->firstFree)
            pool->firstFree = i;
        n = next;
    }
}

// quad tree node: rect (left, bottom?, right, top as used below) +0, item list +0x10, children +0x14,
// level +0x24 (0: leaf)
struct CQuadTreeSearch_568 {
    float r[4];
    void** items;                  // list nodes {item, next}
    CQuadTreeSearch_568* child[4];
    int level;
    int FindSector(float* pos);
    void ForAllMatching(float* pos, void (*cb)(float*, void*));
};
// child index containing pos, or -1 in a leaf
// 0x568100
int CQuadTreeSearch_568::FindSector(float* pos) {
    if (level == 0)
        return -1;
    float midY = (float)((r[3] + r[1]) * 0.5);
    if (pos[0] < (float)((r[2] + r[0]) * 0.5))
        return midY <= pos[1] ? 0 : 2;
    return pos[1] < midY ? 3 : 1;
}

// 0x568290
bool CUnk_56061a::Func_568290(int a0) { return field_4[a0].free; }

// 0x5682b0
unsigned char CUnk_56061a_4::Func_5682b0(int a0) { return field_4[a0] & 127; }

// 0x5682d0
void CUnk_56061a_4::Func_5682d0(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x568300
void CUnk_56061a::Func_568300(int a0, char a1) { field_4[a0].id = a1; }

// 0x568320
CUnk_56061a_3* CUnk_56061a_3::Func_568320(CUnk_56061a_3* p0, int a1) {
    field_0 = p0->field_0;
    field_4 = p0->field_4;
    field_8 = p0->field_8;
    field_c = p0->field_c;
    field_10 = 0;
    field_24 = a1;
    field_14 = 0;
    field_18 = 0;
    field_1c = 0;
    field_20 = 0;
    return this;
}

struct CQuadTreePool_5686f0 : CPoolRaw_566000 {
    CQuadTreePool_5686f0(int n, const char* name); // 0x5686f0: 0x28-byte quad tree nodes
    void* New();
};
struct CRect_568 { float left, bottom, right, top; };
// Quad tree node (0x28): bounds, four lists of entries (+0x10), children (+0x14..+0x20), depth +0x24.
struct CQuadTreeNode_568 {
    CQuadTreeNode_568(const CRect_568& r, int depth); // 0x568320
    static void* operator new(size_t size);
    bool InSector(const CRect_568& r, int sector);
    void AddItem(void* item, const CRect_568& r);
    CRect_568 rect;
    void* items;
    void* children[4];
    int   depth;
};

struct CPtrNode_568 { void* item; CPtrNode_568* next; };
void* PtrNodeSingleAlloc_567e30(size_t); // 0x567e30
// sector rect: 0 top-left, 1 top-right, 2 bottom-left, 3 bottom-right
static void SectorRect_568(CRect_568& q, int sector) {
    switch (sector) {
    case 0: q.right = (q.left + q.right) * 0.5f; q.top = (q.top + q.bottom) * 0.5f; break;
    case 1: q.left = (q.left + q.right) * 0.5f; q.top = (q.top + q.bottom) * 0.5f; break;
    case 2: q.right = (q.left + q.right) * 0.5f; q.bottom = (q.top + q.bottom) * 0.5f; break;
    case 3: q.left = (q.left + q.right) * 0.5f; q.bottom = (q.top + q.bottom) * 0.5f; break;
    }
}
// (leaves have no sectors)
// 0x568180
bool CQuadTreeNode_568::InSector(const CRect_568& r, int sector) {
    CRect_568 q = rect;
    if (depth == 0)
        return false;
    SectorRect_568(q, sector);
    return r.right >= q.left && r.left <= q.right && r.bottom >= q.top && r.top <= q.bottom;
}

// the callback for every item down the path of nodes containing pos
// 0x5685e0
void CQuadTreeSearch_568::ForAllMatching(float* pos, void (*cb)(float*, void*)) {
    CQuadTreeSearch_568* n = this;
    int s;
    do {
        for (void** l = n->items; l; l = (void**)l[1])
            cb(pos, l[0]);
        s = n->FindSector(pos);
    } while (s != -1 && (n = n->child[s]) != 0);
}

// 0x5686f0
CQuadTreePool_5686f0::CQuadTreePool_5686f0(int n, const char*) {
    objects = operator new(n * 0x28);
    flags = (unsigned char*)operator new(n);
    ownsArrays = true;
    size = n;
    firstFree = -1;
    for (int i = 0; i < n; i++) {
        flags[i] |= 0x80;
        flags[i] &= 0x80;
    }
}

extern CQuadTreePool_5686f0* gQuadTreePool_c019b0; // 0xc019b0
// pool New (see include/Pool.h)
// 0x568750
void* CQuadTreePool_5686f0::New() {
    struct Slot { char data[0x28]; };
    ObjectPool<Slot>* pool = reinterpret_cast<ObjectPool<Slot>*>(this);
    bool wrapped = false;
    do {
        if (++firstFree == size) {
            firstFree = 0;
            if (wrapped)
                return 0;
            wrapped = true;
        }
    } while (!PoolIsFree(pool, firstFree));
    PoolSetFree(pool, firstFree, false);
    PoolSetId(pool, firstFree, PoolGetId(pool, firstFree) + 1);
    return (char*)objects + firstFree * 0x28;
}

// 0x5687e0
void Func_5687e0() {
    if (!gQuadTreePool_c019b0)
        gQuadTreePool_c019b0 = new CQuadTreePool_5686f0(400, "QuadTreeNodes");
}

// 0x568860 target: ??2CQuadTreeNode_568@@SAPAXI@Z
void* CQuadTreeNode_568::operator new(size_t) { return gQuadTreePool_c019b0->New(); }

// leaves keep the items; inner nodes pass them to every child sector the rect touches
// 0x5688b0
void CQuadTreeNode_568::AddItem(void* item, const CRect_568& r) {
    if (depth == 0) {
        CPtrNode_568* n = (CPtrNode_568*)PtrNodeSingleAlloc_567e30(8);
        if (n)
            n->item = item;
        n->next = (CPtrNode_568*)items;
        items = n;
        return;
    }
    for (int i = 0; i < 4; i++) {
        if (!InSector(r, i))
            continue;
        if (!children[i]) {
            CRect_568 q = rect;
            SectorRect_568(q, i);
            CQuadTreeNode_568* c = (CQuadTreeNode_568*)operator new(0x28);
            if (c) {
                int d = depth;
                c->rect = q;
                c->items = 0;
                c->depth = d - 1;
                c->children[0] = c->children[1] = c->children[2] = c->children[3] = 0;
            }
            children[i] = c;
        }
        ((CQuadTreeNode_568*)children[i])->AddItem(item, r);
    }
}

// 0x568a90
CUnk_56061a_2* CUnk_56061a_2::Func_568a90(float a0, float a1, float a2, float a3) { field_0 = a0; field_4 = a1; field_8 = a2; field_c = a3; return this; }

struct CNode_568ca0 { CNode_568ca0* next; int value; };
extern CNode_568ca0 gNodes_c019b8[3000]; // 0xc019b8
extern CNode_568ca0* gFreeNodes_c07778;  // 0xc07778
extern int g_c07770;                     // 0xc07770
// chains the 3000 nodes into the free list (the last one points past the array, sic)
// 0x568ca0
void Func_568ca0() {
    CNode_568ca0* n = gNodes_c019b8;
    gFreeNodes_c07778 = n;
    for (int i = 3000; i; i--) {
        n->next = n + 1;
        n->value = 0;
        n++;
    }
    g_c07770 = 0;
}

// References (0xc019b8 nodes, free list 0xc07778): each holds the address of a pointer to the entity
struct CReference_568 { CReference_568* next; void** ptr; };
extern CReference_568* gFreeReferences_568; // 0xc07778
struct CEntityRefs_568 {
    void ResolveReferences();
    void CleanUpOldReference(void** ptr);
    char b[0x24];
    CReference_568* refs; // +0x24
};
// unregisters the reference at ptr (node back to the free list)
// 0x568cf0
void CEntityRefs_568::CleanUpOldReference(void** ptr) {
    CReference_568** link = &refs;
    for (CReference_568* r = refs; r; link = &r->next, r = r->next)
        if (r->ptr == ptr) {
            *link = r->next;
            r->next = gFreeReferences_568;
            gFreeReferences_568 = r;
            r->ptr = 0;
            return;
        }
}

// clears every pointer registered to this entity and gives the reference nodes back
// 0x568d30
void CEntityRefs_568::ResolveReferences() {
    for (CReference_568* r = refs; r; r = r->next)
        if (*r->ptr == this)
            *r->ptr = 0;
    CReference_568* r = refs;
    if (r) {
        r->ptr = 0;
        while (r->next) {
            r = r->next;
            r->ptr = 0;
        }
        r->next = gFreeReferences_568;
        gFreeReferences_568 = refs;
        refs = 0;
    }
}

// 0x569110
float Func_569110(float a0, float a1) { return a0 * a1; }

// 0x5691f0
void Func_5691f0() {}

// 0x569200
void Func_569200() {}

// 0x569250
void Func_569250() { Func_762b10(); Func_762be0(); Func_768040(); }

struct CModelInfoT_56b {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual unsigned char* GetTimeInfo(); // +0x14
};
extern CModelInfoT_56b* gModelInfos_56b[]; // 0xb12818
extern unsigned gCurrArea_56b;             // 0xbffbe4
extern float gLodMultiplier_bfc538;        // 0xbfc538
bool GetIsTimeInRange_56b(unsigned char on, unsigned char off); // 0x53aff0
// an entity of this area (or area 13) visible now and within range of pos and its lod distance
// 0x56b070
bool IsEntityInRange_56b070(char* e, float* pos, float range) {
    unsigned char area = e[0x2f];
    if (area != gCurrArea_56b && area != 0xd)
        return false;
    CModelInfoT_56b* mi = gModelInfos_56b[*(short*)(e + 0x22)];
    unsigned char* t = mi->GetTimeInfo();
    if (t && !GetIsTimeInRange_56b(t[0], t[1]))
        return false;
    float* p = *(char**)(e + 0x14) ? (float*)(*(char**)(e + 0x14) + 0x30) : (float*)(e + 4);
    float dx = p[0] - pos[0], dy = p[1] - pos[1], dz = p[2] - pos[2];
    float d = (float)sqrt(dz * dz + dx * dx + dy * dy);
    float r = *(float*)(*(char**)((char*)gModelInfos_56b[*(short*)(e + 0x22)] + 0x14) + 0x24);
    if (!(d <= r + range))
        return false;
    return d < *(float*)((char*)mi + 0x18) * gLodMultiplier_bfc538;
}

// 0x56bed0
void Func_56bed0() {
    g_c09e05 = 0;
    g_c0a12d = 0;
    g_c0a455 = 0;
    g_c0a77d = 0;
    g_c0aaa5 = 0;
    g_c0adcd = 0;
    g_c0b0f5 = 0;
    g_c0b41d = 0;
    g_c09ad8 = 0;
}

// 0x56c140
void CUnk_56061a_2::Func_56c140() {
    if (field_318) {
        field_318->field_40 &= 0xfdffffff;
        field_318->field_40 &= 0x7fffffff;
        field_318 = 0;
    }
    field_314->field_1c |= 1;
    field_326 = 60;
}

// 0x56f530
char Func_56f530(short a0) { return (unsigned)a0 < 82; }

// 0x56f540
float Func_56f540(unsigned short a0) {
    if (a0 < 82) {
        return g_c0c5a8[a0];
    }
    return g_c0c048[a0];
}

// 0x56f580
void Func_56f580(unsigned char a0) {
    if (g_c0bef0[a0] != -1) {
        g_c0bef0[a0] = g_c0bef0[a0] + 1;
    }
}

// 0x56f5a0
void Func_56f5a0(unsigned char a0) { g_c0bef0[a0] = -1; }

extern char g_lit_c0c080[]; // 0xc0c080
// 0x56f620
int Func_56f620() { return (int)g_lit_c0c080; }

// 0x56fd40
bool Func_56fd40(short a0) {
    if (a0 != 65 && a0 != 66 && a0 != 67 && a0 != 21 && a0 != 22 && a0 != 23 && a0 != 24 && a0 != 25 && a0 != 69 && a0 != 70 && a0 != 71 && a0 != 72 && a0 != 73 && a0 != 74 && a0 != 75 && a0 != 76 && a0 != 77 && a0 != 78 && a0 != 79 && a0 != 80 && a0 != 164 && a0 != 165 && a0 != 160 && a0 != 223 && a0 != 225 && a0 != 229 && a0 != 233 && a0 != 241 && a0 != 242 && a0 != 243 && a0 != 244 && a0 != 230) {
        return false;
    }
    return true;
}

// ---- Surface data (data\surface.dat, data\surfinfo.dat, data\surfaud.dat), object at 0xc0c750.
// Layout: 6x6 float adhesion table, then 179 surface entries of 12 bytes
// {tyre grip byte, wet grip byte, flags (+4), audio/other flags (+8)}. Field names follow the files.
struct CSurfaceEntry_c0c750 {
    unsigned char grip;     // +0x0: value * 10
    unsigned char wetGrip;  // +0x1: value * 100
    char pad_2[2];
    unsigned int flags;     // +0x4
    unsigned int flags2;    // +0x8
};
struct CSurfaceInfos_c0c750 {
    void LoadAdhesionTable();                // 0x573f40
    int  GetSurfaceIdFromName(const char* name); // 0x574070
    void LoadSurfaceInfos();                 // 0x577330
    void LoadSurfaceAudioInfos();            // 0x577a90
    void Func_577bb0();                      // 0x577bb0: loads all three
    float adhesion[6][6];                    // +0x0
    CSurfaceEntry_c0c750 entries[179];       // +0x90
};
char* LoadLine(FILE* f); // 0x547000

extern float g_94083c; // 0x94083c
extern float g_940838; // 0x940838
void UpdateRating_572640(); // rest of 0x572640 (rating from the stats); not written yet
char* GetPad_56f(int i);            // 0x550530
char Func_594c10();                 // 0x594c10
struct CText_56f {
    char* Get(const char* key); // 0x6cda20
};
extern CText_56f gText_56f;         // 0x949960
void ShowStatUpdate_594cb0(const char* text, int, int, int); // 0x594cb0
extern char g_940296_56f;           // 0x940296
extern char g_bfc485_56f;           // 0xbfc485
extern char g_bd6f3e_56f;           // 0xbd6f3e
extern char g_c3647b_56f;           // 0xc3647b
extern unsigned gNumStatMessages_c0c6f8; // 0xc0c6f8
extern char gStatMessageShown_c0c6fc;   // 0xc0c6fc
// STATDISP.DAT records (0x10): stat +0, shown +2, more-than +3, threshold +4, text key +8
struct CStatMessage_56f {
    unsigned short stat;
    char shown;
    char moreThan;
    float threshold;
    char key[8];
};
extern CStatMessage_56f gStatMessages_c0b428[0x80]; // 0xc0b428
// stat-threshold messages ("lessthan" / "morethan" in STATDISP.DAT), shown once each
// 0x56fed0
void CheckStatMessages_56fed0() {
    if (GetPad_56f(0)[0x117] || !g_940296_56f || g_bfc485_56f || g_bd6f3e_56f || Func_594c10() || g_c3647b_56f)
        return;
    for (unsigned i = 0; i < gNumStatMessages_c0c6f8 && i < 0x80; i++) {
        CStatMessage_56f& m = gStatMessages_c0b428[i];
        if (m.shown)
            continue;
        if (m.moreThan ? m.threshold <= Func_56f540(m.stat) : Func_56f540(m.stat) <= m.threshold) {
            m.shown = 1;
            ShowStatUpdate_594cb0(gText_56f.Get(m.key), 0, 0, 0);
            gStatMessageShown_c0c6fc = 1;
        }
    }
}
// DATA\STATDISP.DAT: "<stat> <name> lessthan|morethan <value> <text key>"
// 0x56ffc0
void LoadStatMessages_56ffc0() {
    float v = 0;
    int id = 0;
    char name[80], cmp[12], key[8];
    SetWorkDir("");
    FILE* f = FileOpen("DATA\\STATDISP.DAT", "rb");
    gNumStatMessages_c0c6f8 = 0;
    int n = 0;
    CStatMessage_56f* m = gStatMessages_c0b428;
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#' || !*l)
            continue;
        sscanf(l, "%d %s %s %f %s", &id, name, cmp, &v, key);
        m->stat = (unsigned short)id;
        m->shown = 0;
        if (!strcmp(cmp, "lessthan"))
            m->moreThan = 0;
        else if (!strcmp(cmp, "morethan"))
            m->moreThan = 1;
        m->threshold = v;
        strcpy(m->key, key);
        n++;
        m++;
    }
    gNumStatMessages_c0c6f8 = n;
    FileClose(f);
}
extern float gStatReactions_c0c138[]; // 0xc0c138
// DATA\AR_STATS.DAT: "<stat> <name> <value>" per-stat reaction values
// 0x570120
void LoadStatReactions_570120() {
    float v = 0;
    int id = 0;
    char name[80];
    SetWorkDir("");
    FILE* f = FileOpen("DATA\\AR_STATS.DAT", "rb");
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#' || !*l)
            continue;
        sscanf(l, "%d %s %f", &id, name, &v);
        gStatReactions_c0c138[id] = v;
    }
    FileClose(f);
}

extern float gStats_c0c5a8_570[0x52]; // 0xc0c5a8
extern int gIntStats_c0c048[];      // 0xc0c048 (int stats from 0x52 on, indexed by stat id)
// stats below 0x52 are floats, the rest ints
// 0x570900
void SetStatValue_570900(unsigned short stat, float v) {
    if (stat < 0x52)
        gStats_c0c5a8_570[stat] = v;
    else
        gIntStats_c0c048[stat] = (short)(int)v;
    CheckStatMessages_56fed0();
}

bool  IsStatCapped_572(unsigned short stat);        // 0x56fd40
float GetStatValue_572(unsigned short stat);        // 0x56f540
char* FindPlayerPed_572(int player);                // 0x560ee0
unsigned long long GetFatAndMuscle_572();           // 0x5701b0 (value, player data in the high dword)
void  ShowStatChange_572(int how, int stat, float value, float max); // 0x594e20
// the HUD's "stat increased" message for a changed stat (with the stat's display maximum)
// 0x572370
void DisplayStatUpdate_572370(int how, unsigned stat, float value) {
    if (GetPad_56f(0)[0x117] || !g_940296_56f || g_bfc485_56f || Func_594c10() || gStatMessageShown_c0c6fc
        || g_c3647b_56f) {
        gStatMessageShown_c0c6fc = 0;
        return;
    }
    if (IsStatCapped_572((unsigned short)stat) && !(GetStatValue_572((unsigned short)stat) < 1000.0))
        return;
    if (stat > 0x150)
        return;
    if (stat == 0x150) {
        if (FindPlayerPed_572(-1)) {
            FindPlayerPed_572(-1);
            unsigned long long r = GetFatAndMuscle_572();
            unsigned v = (unsigned)r;
            if ((int)*(unsigned char*)((char*)(unsigned)(r >> 32) + 0x43) <= (int)v)
                v = *(unsigned char*)(*(char**)(FindPlayerPed_572(-1) + 0x480) + 0x43);
            ShowStatChange_572(how, 0x150, value, (float)(int)v);
        }
        return;
    }
    switch (stat) {
    case 0x15: case 0x16: case 0x17: case 0x18: case 0x19: case 0x45: case 0x46: case 0x47: case 0x48:
    case 0x49: case 0x4a: case 0x4b: case 0x4c: case 0x4d: case 0x4e: case 0x4f: case 0x51: case 0xa0:
    case 0xa4: case 0xa5: case 0xdf: case 0xe1: case 0xe5: case 0xe6: case 0xe9:
        if (value > 1.0f)
            ShowStatChange_572(how, stat, value, 1000.0f);
        return;
    case 0x40:
        ShowStatChange_572(how, stat, value, 1000.0f);
        return;
    case 0xd2:
        ShowStatChange_572(how, stat, value, 10.0f);
        return;
    case 0xfc: case 0xfd: case 0xfe: case 0xff: case 0x100: case 0x101:
        ShowStatChange_572(how, stat, value, 100.0f);
        return;
    }
}

// with reset: both rating values to the "unset" value, else recomputes the rating from the stats
// 0x572640
void Func_572640(int reset) {
    if ((char)reset) {
        g_94083c = g_940838 = -99.0f;
        return;
    }
    UpdateRating_572640();
}

extern float gStats_c0c5a8_572[0x52];  // 0xc0c5a8 (float stats)
extern float gStat_c0c608;             // 0xc0c608
extern float gStat_c0c600;             // 0xc0c600
extern int   gIntStats_c0c228[0xdf];   // 0xc0c228
extern int   g_c0fd74_572;             // 0xc0fd74
extern int   gStatsA_c0bef0[100];      // 0xc0bef0
extern int   gStatsB_c0c0b8[32];       // 0xc0c0b8 (to 0xc0c138)
extern int   gStatsC_c0bc28[2];        // 0xc0bc28
extern int   gRadioStats_c0c080[14];   // 0xc0c080 (to 0xc0c0b8)
extern int   gStatsD_c0c700[11];       // 0xc0c700 (to 0xc0c72c; +8 / +0x10 kept)
struct CAudioEngine_572 {
    int* GetRadioStats(); // 0x5131a0
};
extern CAudioEngine_572 gAudioEngine_572; // 0x93c998
// stats init
// 0x572b60
void InitStats_572b60() {
    for (int i = 0; i < 0x52; i++)
        gStats_c0c5a8_572[i] = 0;
    gStat_c0c608 = 569.0f;
    gStatMessageShown_c0c6fc = 0;
    g_c0fd74_572 = 0;
    for (int i = 0; i < 0xdf; i++)
        gIntStats_c0c228[i] = 0;
    CheckStatMessages_56fed0();
    gStat_c0c600 = 100.0f;
    CheckStatMessages_56fed0();
    for (int i = 0; i < 100; i++)
        gStatsA_c0bef0[i] = 0;
    for (int i = 0; i < 32; i++)
        gStatsB_c0c0b8[i] = 0;
    gStatsC_c0bc28[0] = 0;
    gStatsC_c0bc28[1] = 0;
    int* r = gAudioEngine_572.GetRadioStats();
    for (int i = 0; i < 14; i++)
        gRadioStats_c0c080[i] = r[i];
    LoadStatReactions_570120();
    LoadStatMessages_56ffc0();
    static const unsigned char z[] = {0, 1, 3, 5, 6, 7, 8, 9, 10};
    for (int k = 0; k < (int)sizeof z; k++)
        gStatsD_c0c700[z[k]] = 0;
}

// 0x573f40
void CSurfaceInfos_c0c750::LoadAdhesionTable() {
    char name[0x100];
    SetWorkDir("");
    FILE* f = FileOpen("data\\surface.dat", "rb");
    int row = 0;
    for (char* line = LoadLine(f); line; line = LoadLine(f)) {
        if (line[0] == ';' || line[0] == 0)
            continue;
        sscanf(line, "%s", name);
        while (*line != ' ' && *line != '\t')
            line++;
        for (int col = 0; col <= row; col++) {
            while (*line == ' ' || *line == '\t')
                line++;
            float v = 0.0f;
            if (*line != '-')
                sscanf(line, "%f", &v);
            while (*line != ' ' && *line != '\t' && *line != 0)
                line++;
            adhesion[row][col] = v;
            adhesion[col][row] = v;
        }
        row++;
    }
    FileClose(f);
}

static const char* const sSurfaceNames_574070[179] = {
    "DEFAULT",
    "TARMAC",
    "TARMAC_FUCKED",
    "TARMAC_REALLYFUCKED",
    "PAVEMENT",
    "PAVEMENT_FUCKED",
    "GRAVEL",
    "FUCKED_CONCRETE",
    "PAINTED_GROUND",
    "GRASS_SHORT_LUSH",
    "GRASS_MEDIUM_LUSH",
    "GRASS_LONG_LUSH",
    "GRASS_SHORT_DRY",
    "GRASS_MEDIUM_DRY",
    "GRASS_LONG_DRY",
    "GOLFGRASS_ROUGH",
    "GOLFGRASS_SMOOTH",
    "STEEP_SLIDYGRASS",
    "STEEP_CLIFF",
    "FLOWERBED",
    "MEADOW",
    "WASTEGROUND",
    "WOODLANDGROUND",
    "VEGETATION",
    "MUD_WET",
    "MUD_DRY",
    "DIRT",
    "DIRTTRACK",
    "SAND_DEEP",
    "SAND_MEDIUM",
    "SAND_COMPACT",
    "SAND_ARID",
    "SAND_MORE",
    "SAND_BEACH",
    "CONCRETE_BEACH",
    "ROCK_DRY",
    "ROCK_WET",
    "ROCK_CLIFF",
    "WATER_RIVERBED",
    "WATER_SHALLOW",
    "CORNFIELD",
    "HEDGE",
    "WOOD_CRATES",
    "WOOD_SOLID",
    "WOOD_THIN",
    "GLASS",
    "GLASS_WINDOWS_LARGE",
    "GLASS_WINDOWS_SMALL",
    "EMPTY1",
    "EMPTY2",
    "GARAGE_DOOR",
    "THICK_METAL_PLATE",
    "SCAFFOLD_POLE",
    "LAMP_POST",
    "METAL_GATE",
    "METAL_CHAIN_FENCE",
    "GIRDER",
    "FIRE_HYDRANT",
    "CONTAINER",
    "NEWS_VENDOR",
    "WHEELBASE",
    "CARDBOARDBOX",
    "PED",
    "CAR",
    "CAR_PANEL",
    "CAR_MOVINGCOMPONENT",
    "TRANSPARENT_CLOTH",
    "RUBBER",
    "PLASTIC",
    "TRANSPARENT_STONE",
    "WOOD_BENCH",
    "CARPET",
    "FLOORBOARD",
    "STAIRSWOOD",
    "P_SAND",
    "P_SAND_DENSE",
    "P_SAND_ARID",
    "P_SAND_COMPACT",
    "P_SAND_ROCKY",
    "P_SANDBEACH",
    "P_GRASS_SHORT",
    "P_GRASS_MEADOW",
    "P_GRASS_DRY",
    "P_WOODLAND",
    "P_WOODDENSE",
    "P_ROADSIDE",
    "P_ROADSIDEDES",
    "P_FLOWERBED",
    "P_WASTEGROUND",
    "P_CONCRETE",
    "P_OFFICEDESK",
    "P_711SHELF1",
    "P_711SHELF2",
    "P_711SHELF3",
    "P_RESTUARANTTABLE",
    "P_BARTABLE",
    "P_UNDERWATERLUSH",
    "P_UNDERWATERBARREN",
    "P_UNDERWATERCORAL",
    "P_UNDERWATERDEEP",
    "P_RIVERBED",
    "P_RUBBLE",
    "P_BEDROOMFLOOR",
    "P_KIRCHENFLOOR",
    "P_LIVINGRMFLOOR",
    "P_CORRIDORFLOOR",
    "P_711FLOOR",
    "P_FASTFOODFLOOR",
    "P_SKANKYFLOOR",
    "P_MOUNTAIN",
    "P_MARSH",
    "P_BUSHY",
    "P_BUSHYMIX",
    "P_BUSHYDRY",
    "P_BUSHYMID",
    "P_GRASSWEEFLOWERS",
    "P_GRASSDRYTALL",
    "P_GRASSLUSHTALL",
    "P_GRASSGRNMIX",
    "P_GRASSBRNMIX",
    "P_GRASSLOW",
    "P_GRASSROCKY",
    "P_GRASSSMALLTREES",
    "P_DIRTROCKY",
    "P_DIRTWEEDS",
    "P_GRASSWEEDS",
    "P_RIVEREDGE",
    "P_POOLSIDE",
    "P_FORESTSTUMPS",
    "P_FORESTSTICKS",
    "P_FORRESTLEAVES",
    "P_DESERTROCKS",
    "P_FORRESTDRY",
    "P_SPARSEFLOWERS",
    "P_BUILDINGSITE",
    "P_DOCKLANDS",
    "P_INDUSTRIAL",
    "P_INDUSTJETTY",
    "P_CONCRETELITTER",
    "P_ALLEYRUBISH",
    "P_JUNKYARDPILES",
    "P_JUNKYARDGRND",
    "P_DUMP",
    "P_CACTUSDENSE",
    "P_AIRPORTGRND",
    "P_CORNFIELD",
    "P_GRASSLIGHT",
    "P_GRASSLIGHTER",
    "P_GRASSLIGHTER2",
    "P_GRASSMID1",
    "P_GRASSMID2",
    "P_GRASSDARK",
    "P_GRASSDARK2",
    "P_GRASSDIRTMIX",
    "P_RIVERBEDSTONE",
    "P_RIVERBEDSHALLOW",
    "P_RIVERBEDWEEDS",
    "P_SEAWEED",
    "DOOR",
    "PLASTICBARRIER",
    "PARKGRASS",
    "STAIRSSTONE",
    "STAIRSMETAL",
    "STAIRSCARPET",
    "FLOORMETAL",
    "FLOORCONCRETE",
    "BIN_BAG",
    "THIN_METAL_SHEET",
    "METAL_BARREL",
    "PLASTIC_CONE",
    "PLASTIC_DUMPSTER",
    "METAL_DUMPSTER",
    "WOOD_PICKET_FENCE",
    "WOOD_SLATTED_FENCE",
    "WOOD_RANCH_FENCE",
    "UNBREAKABLE_GLASS",
    "HAY_BALE",
    "GORE",
    "RAILTRACK"
};
// shortcut: a table loop instead of the original's 179 inlined strcmp calls; same result.
// 0x574070
int CSurfaceInfos_c0c750::GetSurfaceIdFromName(const char* name) {
    for (int i = 0; i < 179; i++)
        if (!strcmp(name, sSurfaceNames_574070[i]))
            return i;
    return 0;
}

// 0x576d40
int CUnk_56061a::Func_576d40(int a0) { return field_94[a0 + a0 * 2] & 7; }

// 0x576dd0
int CUnk_56061a::Func_576dd0(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 3 & 3; }

// 0x576df0
int CUnk_56061a::Func_576df0(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 5 & 7; }

// 0x576e10
int CUnk_56061a::Func_576e10(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 8 & 7; }

// 0x576e30
int CUnk_56061a::Func_576e30(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 11 & 1; }

// 0x576e50
int CUnk_56061a::Func_576e50(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 12 & 1; }

// 0x576e70
int CUnk_56061a::Func_576e70(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 13 & 1; }

// 0x576e90
int CUnk_56061a::Func_576e90(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 14 & 1; }

// 0x576eb0
int CUnk_56061a::Func_576eb0(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 15 & 1; }

// 0x576ef0
int CUnk_56061a::Func_576ef0(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 17 & 1; }

// 0x576f10
int CUnk_56061a::Func_576f10(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 18 & 1; }

// 0x576f30
int CUnk_56061a::Func_576f30(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 19 & 1; }

// 0x576f50
int CUnk_56061a::Func_576f50(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 20 & 1; }

// 0x576f70
int CUnk_56061a::Func_576f70(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 21 & 1; }

// 0x576f90
int CUnk_56061a::Func_576f90(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 22 & 1; }

// 0x576fb0
int CUnk_56061a::Func_576fb0(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 23 & 3; }

// 0x576fd0
int CUnk_56061a::Func_576fd0(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 25 & 3; }

// 0x576ff0
int CUnk_56061a::Func_576ff0(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 27 & 1; }

// 0x577010
int CUnk_56061a::Func_577010(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 28 & 1; }

// 0x577030
int CUnk_56061a::Func_577030(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 29 & 1; }

// 0x577050
int CUnk_56061a::Func_577050(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 30 & 1; }

// 0x577070
int CUnk_56061a::Func_577070(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 31; }

// 0x577090
int CUnk_56061a::Func_577090(int a0) { return field_98[a0 + a0 * 2] & 1; }

// 0x5770d0
int CUnk_56061a::Func_5770d0(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 2 & 1; }

// 0x5770f0
int CUnk_56061a::Func_5770f0(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 3 & 1; }

// 0x577110
int CUnk_56061a::Func_577110(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 4 & 1; }

// 0x577130
int CUnk_56061a::Func_577130(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 5 & 1; }

// 0x577150
int CUnk_56061a::Func_577150(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 6 & 1; }

// 0x577170
int CUnk_56061a::Func_577170(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 7 & 1; }

// 0x577190
int CUnk_56061a::Func_577190(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 8 & 1; }

// 0x5771b0
int CUnk_56061a::Func_5771b0(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 9 & 1; }

// 0x5771d0
int CUnk_56061a::Func_5771d0(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 10 & 1; }

// 0x5771f0
int CUnk_56061a::Func_5771f0(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 11 & 1; }

// 0x577210
int CUnk_56061a::Func_577210(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 12 & 1; }

// 0x577230
int CUnk_56061a::Func_577230(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 13 & 1; }

// 0x577250
int CUnk_56061a::Func_577250(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 14 & 1; }

// 0x577270
int CUnk_56061a::Func_577270(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 15 & 1; }

// 0x5772b0
int CUnk_56061a::Func_5772b0(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 17 & 1; }

// 0x5772d0
int CUnk_56061a::Func_5772d0(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 18 & 1; }

// 0x5772f0
float CUnk_56061a_4::Func_5772f0(CUnk_56061a_4* p0) {
    return field_0[(field_94[p0->field_20 + p0->field_20 * 2] & 7) + ((field_94[p0->field_23 + p0->field_23 * 2] & 7) + (field_94[p0->field_23 + p0->field_23 * 2] & 7) * 2) * 2];
}

// 0x577330
void CSurfaceInfos_c0c750::LoadSurfaceInfos() {
    char name[0x40], tyre[0x40], skid[0x20], frict[0x20], fx[0x40];
    float grip, wet;
    int b[29];
    FILE* f = FileOpen("data\\surfinfo.dat", "r");
    for (char* line = LoadLine(f); line; line = LoadLine(f)) {
        if (line[0] == '#' || line[0] == 0)
            continue;
        sscanf(line, "%s %s %f %f %s %s %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %s",
               name, tyre, &grip, &wet, skid, frict, &b[0], &b[1], &b[2], &b[3], &b[4], &b[5], &b[6], &b[7], &b[8],
               &b[9], &b[10], &b[11], &b[12], &b[13], &b[14], &b[15], &b[16], &b[17], &b[18], &b[19], &b[20],
               &b[21], &b[22], &b[23], &b[24], &b[25], &b[26], &b[27], &b[28], fx);
        CSurfaceEntry_c0c750* e = &entries[GetSurfaceIdFromName(name)];
        static const char* const tyres[6] = {"RUBBER", "HARD", "ROAD", "LOOSE", "SAND", "WET"};
        for (unsigned i = 0; i < 6; i++)
            if (!strcmp(tyre, tyres[i])) {
                e->flags = (e->flags & ~7u) | i;
                break;
            }
        e->grip = (unsigned char)(int)(grip * 10.0);
        e->wetGrip = (unsigned char)(int)(wet * 100.0);
        if (!strcmp(skid, "DEFAULT"))
            e->flags &= ~0x18u;
        else if (!strcmp(skid, "SANDY"))
            e->flags = (e->flags & ~0x18u) | 0x10;
        else if (!strcmp(skid, "MUDDY"))
            e->flags = (e->flags & ~0x18u) | 0x8;
        if (!strcmp(frict, "NONE"))
            e->flags &= ~0xe0u;
        else if (!strcmp(frict, "SPARKS"))
            e->flags = (e->flags & ~0xe0u) | 0x20;
        static const char* const fxs[5] = {"NONE", "SPARKS", "SAND", "WOOD", "DUST"};
        for (unsigned i = 0; i < 5; i++)
            if (!strcmp(fx, fxs[i])) {
                e->flags = (e->flags & ~0x700u) | (i << 8);
                break;
            }
        // bits 11..31: b[0..11] one bit each, b[12] and b[13] two bits, b[14..18] one bit
        unsigned hi = 0;
        int sh = 0;
        for (int i = 0; i <= 18; i++) {
            int w = (i == 12 || i == 13) ? 2 : 1;
            hi |= (unsigned)(b[i] & ((1 << w) - 1)) << sh;
            sh += w;
        }
        e->flags = (e->flags & 0x7ff) | (hi << 11);
        unsigned lo = 0;
        for (int i = 19; i <= 28; i++)
            lo |= (unsigned)(b[i] & 1) << (i - 19);
        e->flags2 = (e->flags2 & ~0x3ffu) | lo;
    }
    FileClose(f);
}

// 0x577a90
void CSurfaceInfos_c0c750::LoadSurfaceAudioInfos() {
    char name[0x40];
    int b[9];
    FILE* f = FileOpen("data\\surfaud.dat", "r");
    for (char* line = LoadLine(f); line; line = LoadLine(f)) {
        if (line[0] == '#' || line[0] == 0)
            continue;
        sscanf(line, "%s %d %d %d %d %d %d %d %d %d", name, &b[0], &b[1], &b[2], &b[3], &b[4], &b[5], &b[6], &b[7], &b[8]);
        CSurfaceEntry_c0c750* e = &entries[GetSurfaceIdFromName(name)];
        unsigned bits = 0;
        for (int i = 0; i < 9; i++)
            bits |= (unsigned)(b[i] & 1) << i;
        e->flags2 = (e->flags2 & 0xfff803ff) | (bits << 10);
    }
    FileClose(f);
}

// 0x577bb0
void CSurfaceInfos_c0c750::Func_577bb0() {
    LoadAdhesionTable();
    LoadSurfaceInfos();
    LoadSurfaceAudioInfos();
}

// 0x577be0
float Func_577be0(float a0) { return a0; }

// 0x577c00
float Func_577c00() { return g_bfd4c6 + ((g_bfd4c7 << 4) - g_bfd4c7) * 4 + g_bfd4c4 / 60.0; }

// 0x578940
void Func_578940(char a0) {
    g_c0f694 = 0;
    if (!a0) {
        g_c0d054 = 0.0f;
    }
}

// Time cycle boxes (0x28 each at 0xc0f758, count 0xc0f690): box, far clip +0x18 (short), lod
// distance multiplier byte +0x1a, extra colour +0x1c, strength +0x20, falloff +0x24. Fields by offset.
struct CTimeCycleBox_578 {
    float box[6];
    short farClip;
    unsigned char lodDistMult;
    char pad_1b;
    int extraColour;
    float strength;
    float falloff;
};
extern CTimeCycleBox_578 gTimeCycleBoxes_c0f758[]; // 0xc0f758
extern int gNumTimeCycleBoxes_c0f690;               // 0xc0f690
// 0x578960
void AddTimeCycleBox_578960(const float* box, short farClip, int extraColour, float strength, float falloff,
                            float lodDistMult) {
    CTimeCycleBox_578* t = &gTimeCycleBoxes_c0f758[gNumTimeCycleBoxes_c0f690];
    for (int i = 0; i < 6; i++)
        t->box[i] = box[i];
    t->farClip = farClip;
    t->extraColour = extraColour;
    t->strength = strength * 0.0099999998f;
    t->falloff = falloff;
    if (lodDistMult > 4.0f)
        lodDistMult = 4.0f;
    gNumTimeCycleBoxes_c0f690++;
    t->lodDistMult = (unsigned char)(int)(lodDistMult * 32.0);
}

// 0x578c70
void Func_578c70() {}

// 0x578c80
void Func_578c80() { g_c0f694 = 0; g_c0d054 = 0.0f; }

// 0x578d80
float Func_578d80() { return g_c0f6a0 * g_93f8ac; }

// 0x578da0
float Func_578da0() { return g_c0f6a4 * g_93f8ac; }

// 0x578dc0
float Func_578dc0() { return g_c0f6a8 * g_93f8ac; }

// 0x578de0
float Func_578de0() { return g_c0f6ac; }

// 0x578df0
float Func_578df0() { return g_c0f6b0; }

// 0x578e00
float Func_578e00() { return g_c0f6b4; }

// 0x578e10
float Func_578e10() { return g_c0f6b8 * g_93f8ac; }

// 0x578e30
float Func_578e30() { return g_c0f6bc * g_93f8ac; }

// 0x578e50
float Func_578e50() { return g_c0f6c0 * g_93f8ac; }

// 0x57a570
__int64 GetPerformanceCounter() {
    LARGE_INTEGER li;
    QueryPerformanceCounter(&li);
    return li.QuadPart;
}

// Resets the timer state; counter = QueryPerformanceCounter with frequency / 1000 ticks per ms,
// or the fallback at one tick per ms.
// 0x57a5b0
void Func_57a5b0() {
    gF_c0fd58 = 1.0f;
    gB_c0fd3a = 0;
    gF_c0fd50 = 1.0f;
    gB_c0fd39 = 0;
    gF_c0fd48 = 1.0f;
    gB_c0fd7c = 0;
    gB_c0fd7d = 0;
    gF_c0fd54 = -1.0f;
    gD_c0fd60 = 0;
    gD_c0fd64 = 0;
    gD_c0fd68 = 0;
    gF_c0fd44 = 0.0f;
    gD_c0fd6c = 0;
    gD_c0fd5c = 0;
    gD_c0fd74 = 0;
    gD_c0fd40 = 0;
    gD_c0fd3c = 0;
    gB_c0fd38 = 0;
    gD_c0fd70 = 1;
    gD_c0fd78 = 1;
    LARGE_INTEGER f;
    if (QueryPerformanceFrequency(&f)) {
        g_pfnReadCounter = GetPerformanceCounter;
        gCounterPerMs = f.LowPart / 1000;
    } else {
        g_pfnReadCounter = Func_57a590;
        gCounterPerMs = 1;
    }
    gCounterStart = g_pfnReadCounter();
}

// Nested suspend: the outermost call records the counter (names from behaviour).
// 0x57a690
void Func_57a690() { g_c0fd38 = 0; }

extern float gTimeStep_c0fd4c;    // 0xc0fd4c: frame time / 20 ms
extern char  g_ce94eb;            // 0xce94eb
// advances the game clock by `ticks` counter ticks; time step clamped to [0.01, 3] (1e-5 floor on the copy)
// 0x57a6a0
void Func_57a6a0(float ticks) {
    float ms = ticks / gCounterPerMs;
    gD_c0fd70 = (int)(__int64)(ms + (unsigned)gD_c0fd70);
    gTimeStep_c0fd4c = (float)(ms / 20.0);
    unsigned step = (unsigned)(__int64)ms;
    if (step > 300)
        step = 300;
    gD_c0fd74 += step;
    if (gTimeStep_c0fd4c < 0.01f && !gB_c0fd3a && !gB_c0fd39 && !g_ce94eb)
        gTimeStep_c0fd4c = 0.01f;
    float v = gTimeStep_c0fd4c;
    gF_c0fd48 = gF_c0fd50;
    if (v >= 3.0f)
        v = 3.0f;
    gF_c0fd50 = v > 1e-5f ? v : 1e-5f;
}

// 0x57a7e0
void SuspendCounter() {
    if (g_counterSuspendEnabled && ++g_counterSuspendDepth <= 1)
        g_counterAtSuspend = g_pfnReadCounter();
}

// Matching resume: the outermost one adds the suspended ticks to g_counterSuspended.
// 0x57a810
void ResumeCounter() {
    if (g_counterSuspendEnabled && --g_counterSuspendDepth == 0)
        g_counterSuspended += g_pfnReadCounter() - g_counterAtSuspend;
}

// QueryPerformanceCounter minus the suspended ticks (low 32 bits).
// 0x57a840
int Func_57a840() { return g_c0fd24; }

// 0x57a890
DWORD GetPerformanceCounterUnsuspended() {
    LARGE_INTEGER li;
    QueryPerformanceCounter(&li);
    return li.LowPart - (DWORD)g_counterSuspended;
}

// 0x57a8b0
void Func_57a8b0() {
    g_c0fd60 = g_c0fd74;
    g_c0fd64 = g_c0fd74;
    g_c0fd68 = g_c0fd74;
    g_c0fd6c = g_c0fd74;
    g_c0fd38 = 0;
    g_c0fd5c = g_c0fd70;
}

// 0x57a900
void Func_57a900() { g_c0fd3a = 1; }

// 0x57a910
void Func_57a910() { g_c0fd3a = 0; }

// per-frame timer update: frame rate, time history, then the clock (scaled unless paused)
// 0x57a920
void Func_57a920() {
    if (!g_pfnReadCounter)
        return;
    g_counterSuspendEnabled = true;
    gF_c0fd44 = (float)(1000.0 / (unsigned)(gD_c0fd70 - gD_c0fd5c));
    gD_c0fd60 = gD_c0fd64;
    gD_c0fd64 = gD_c0fd68;
    gD_c0fd68 = gD_c0fd6c;
    gD_c0fd6c = gD_c0fd74;
    gD_c0fd5c = gD_c0fd70;
    __int64 now = g_pfnReadCounter();
    float delta = (float)(unsigned __int64)(now - gCounterStart);
    if (!gB_c0fd3a && !gB_c0fd39)
        delta = gF_c0fd58 * delta;
    gCounterStart = now;
    gD_c0fd78 = (int)(__int64)((double)delta / gCounterPerMs + (unsigned)gD_c0fd78);
    if (gB_c0fd3a || gB_c0fd39)
        delta = 0.0f;
    Func_57a6a0(delta);
    gD_c0fd40++;
}

extern int   g_c0fed8_57a; // 0xc0fed8
extern short g_c0fedc_57a; // 0xc0fedc
extern int   g_c0fee0_57a; // 0xc0fee0
struct CObj_c0fd80 {
    void Func_450350(); // 0x450350
};
extern CObj_c0fd80 gObj_c0fd80; // 0xc0fd80
// 0x57abf0
void Func_57abf0() {
    g_c0fed8_57a = 0;
    g_c0fedc_57a = 0;
    gObj_c0fd80.Func_450350();
    g_c0fee0_57a = 0;
}

// 0x57adb0
void Func_57adb0() { g_c0fed8.Func_57ac30(); g_c0fd80.Func_4504d0(); g_c0fee0.Func_57ad50(); }

// 0x57add0
void Func_57add0() { g_940880 = 6; g_940884 = 9200; g_c0fee4 = 0; }

extern int gMaxWantedLevel_940880;   // 0x940880
extern int gMaxChaos_940884;         // 0x940884
// 0x57afc0
void SetMaxWantedLevel_57afc0(int level) {
    static const int chaos[7] = {0, 0x73, 0x16d, 0x36b, 0x708, 0xdac, 0x1af4};
    if ((unsigned)level <= 6) {
        gMaxWantedLevel_940880 = level;
        gMaxChaos_940884 = chaos[level];
    }
}

// 0x57b0a0
int CUnk_56061a::Func_57b0a0() {
    if (field_2c != 4 && !(field_1e & 8)) {
        return 0;
    }
    return 1;
}

// 0x57b0c0
int CUnk_56061a::Func_57b0c0() {
    if (field_2c != 5 && !(field_1e & 16)) {
        return 0;
    }
    return 1;
}

// 0x57b0e0
int CUnk_56061a::Func_57b0e0() {
    if (field_2c != 6 && !(field_1e & 32)) {
        return 0;
    }
    return 1;
}

// wanted-state reset (the object 0x564830 creates, 0x29c): counters, 16 records of 0x1c, flags
// behavioural
// 0x57b490
void CUnk_56061a::Func_57b490() {
    char* b = (char*)this;
    b[0x1e] &= 0xc0;
    *(float*)(b + 0x14) = 1.0f;
    for (int o = 0; o <= 0x10; o += 4)
        *(int*)(b + o) = 0;
    *(short*)(b + 0x18) = 0;
    b[0x28] = 0;
    b[0x298] = 0;
    *(int*)(b + 0x2c) = 0;
    *(int*)(b + 0x30) = 0;
    *(int*)(b + 0x1a) = 0;
    for (int o = 0x1f4; o <= 0x218; o += 4)
        *(int*)(b + o) = 0;
    for (int i = 0; i < 16; i++)
        *(int*)(b + 0x34 + i * 0x1c) = 0;
}

// 0x57b510
void CUnk_56061a::Func_57b510() { Func_57b490(); }

// 0x57b520
int CUnk_56061a::Func_57b520(int a0, int a1, int a2, int a3) { return Func_57b160(a0, a2, a1, 0, a3); }

// 0x57c310
int Func_57c310(int a0) { return g_c50f88[a0]; }

// 0x57c3b0
void Func_57c3b0() { g_c100ac = 0.0f; g_c100b9 = 0; g_c100b8 = 0; g_c100b7 = 0; g_c100b0 = 0; }

// 0x57c3d0
void Func_57c3d0() {
    g_c100ac = 0.0f;
    g_c100bb = 0;
    g_c100ba = 0;
    g_c100b9 = 0;
    g_c100b8 = 0;
    g_c100b7 = 0;
    g_c100b6 = 0;
    g_c100b5 = 0;
    g_c100b4 = 0;
    g_c100b0 = 0;
    Func_405f90();
}

struct CMatrix_57c {
    void UpdateRwMatrix(float* rw); // 0x5b11d0
};
struct CSimpleTransform_57c {
    void UpdateRwMatrix(float* rw); // 0x560070
};
struct CEntity_57c {
    void UpdateRwFrame();      // 0x542460
    void AddToMovingList();    // 0x5537f0
};
struct CEntityVirt_57c { virtual void v0(); virtual void v1(); virtual void Add(); }; // slot 2 (+8)
// CWorld add: rw matrix brought up to date, the entity put in its sectors; moving entities (not
// buildings / dummies, not static, not flag 0x40000) also go into the moving list
// 0x57c410
void WorldAdd_57c410(char* e) {
    char* rw = *(char**)(e + 0x18);
    if (rw) {
        float* m = (float*)(*(char**)(rw + 4) + 0x10);
        if (*(void**)(e + 0x14))
            (*(CMatrix_57c**)(e + 0x14))->UpdateRwMatrix(m);
        else
            ((CSimpleTransform_57c*)(e + 4))->UpdateRwMatrix(m);
    }
    ((CEntity_57c*)e)->UpdateRwFrame();
    ((CEntityVirt_57c*)e)->Add();
    unsigned char t = e[0x36] & 7;
    if (t != 1 && t != 5 && !(*(unsigned*)(e + 0x1c) & 4) && !(*(unsigned*)(e + 0x1c) & 0x40000))
        ((CEntity_57c*)e)->AddToMovingList();
}

struct CEntityVirt_57c4 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void Remove(); }; // +0xc
struct CPhysical_57c {
    void RemoveFromMovingList(); // 0x553850
};
// CWorld remove: out of its sectors; vehicles, peds and objects also out of the moving list
// 0x57c480
void WorldRemove_57c480(char* e) {
    ((CEntityVirt_57c4*)e)->Remove();
    unsigned char t = e[0x36] & 7;
    if (t > 1 && t < 5)
        ((CPhysical_57c*)e)->RemoveFromMovingList();
}

struct CPtrNode_57c {
    char* item;
    CPtrNode_57c* next;
};
extern CPtrNode_57c* gSectors_57c[120 * 120][2];      // 0xc103f0
extern CPtrNode_57c* gRepeatSectors_57c[16 * 16][3];  // 0xc2c5f0
// every entity's scan code cleared (before the 16-bit scan code wraps)
// 0x57c660
void ClearScanCodes_57c660() {
    for (int i = 0; i < 120 * 120; i++)
        for (int k = 0; k < 2; k++)
            for (CPtrNode_57c* n = gSectors_57c[i][k]; n; n = n->next)
                *(short*)(n->item + 0x2c) = 0;
    for (int i = 0; i < 16 * 16; i++)
        for (int k = 0; k < 3; k++)
            for (CPtrNode_57c* n = gRepeatSectors_57c[i][k]; n; n = n->next)
                *(short*)(n->item + 0x2c) = 0;
}

// 0x585a00
int CUnk_56061a::Func_585a00() { return g_949960.Func_6cda20(&field_8); }

// Zones (0x20): name +0, text label +8, box as shorts +0x10 (x1 y1 z1 x2 y2 z2), +0x1c, type +0x1e.
struct CZone_586 {
    char  name[8];
    char  label[8];
    short x1, y1, z1, x2, y2, z2;
    short field_1c;
    char  type;   // +0x1e
    char  level;  // +0x1f
};
struct CZoneInfo_586 { char b[0xf]; unsigned char flags0f; unsigned char flags10; }; // 0x11 bytes
extern CZone_586     gNavZones_c309a0[380];  // 0xc309a0
extern CZoneInfo_586 gZoneInfo_c2eff8[380];  // 0xc2eff8
extern CZone_586     gMapZones_c2eb10[39];   // 0xc2eb10
extern short g_c30934_586;  // 0xc30934: nav zones in use
extern short g_c2eff0_586;  // 0xc2eff0: zone infos in use
extern int   g_c2eff4_586;  // 0xc2eff4
extern char  g_c30938_586[100]; // 0xc30938
extern int   g_c3099c_586;  // 0xc3099c
extern short g_c2eb08_586;  // 0xc2eb08: map zones in use
// the zone's info index (+0x1c): shared with an earlier zone of the same name, else a new one
// 0x585ae0
void AssignZoneInfo_585ae0(unsigned short z) {
    for (unsigned short i = 0; i < (unsigned short)g_c30934_586; i++) {
        if (i == z)
            continue;
        if (*(int*)gNavZones_c309a0[i].name == *(int*)gNavZones_c309a0[z].name &&
            *(int*)(gNavZones_c309a0[i].name + 4) == *(int*)(gNavZones_c309a0[z].name + 4)) {
            gNavZones_c309a0[z].field_1c = gNavZones_c309a0[i].field_1c;
            return;
        }
    }
    gNavZones_c309a0[z].field_1c = g_c2eff0_586++;
}

// 0x585b90
bool Func_585b90(CUnk_56061a* p0, CUnk_56061a* p1) {
    if (p0->field_10 >= p1->field_10 && p0->field_16 <= p1->field_16 && p0->field_12 >= p1->field_12 && p0->field_18 <= p1->field_18 && p0->field_14 >= p1->field_14 && p0->field_1a <= p1->field_1a) {
        return true;
    }
    return false;
}

extern char g_lit_c2eb10[]; // 0xc2eb10
extern unsigned short gNumLevelZones_c2eb08;  // 0xc2eb08
extern char gLevelZones_c2eb20[][0x20];       // 0xc2eb20: shorts x1 y1 z1 x2 y2 z2, level +0xf
// the map level (country / LS / SF / LV) of pos: the first level zone containing it, else zone 0's
// 0x585c80
char GetLevelFromPosition_585c80(float* pos) {
    for (unsigned short i = 1; i < gNumLevelZones_c2eb08; i++) {
        short* z = (short*)gLevelZones_c2eb20[i];
        if ((float)z[0] <= pos[0] && pos[0] <= (float)z[3] && (float)z[1] <= pos[1] && pos[1] <= (float)z[4]
            && (float)z[2] <= pos[2] && pos[2] <= (float)z[5])
            return gLevelZones_c2eb20[i][0xf];
    }
    return gLevelZones_c2eb20[0][0xf];
}

extern unsigned short gNumNavigZones_c30934;  // 0xc30934
extern char gNavigZones_c309a0[][0x20];       // 0xc309a0: shorts x1 y1 z1 x2 y2 z2 at +0x10, flag +0x1e
// the smallest navigation zone containing pos (zone 0 if none); skipFlagged ignores flagged zones
// 0x585d70
char* FindSmallestZone_585d70(float* pos, char skipFlagged) {
    short* z0 = (short*)(gNavigZones_c309a0[0] + 0x10);
    unsigned best = z0[3] - z0[0] - z0[1] + z0[4];
    char* res = gNavigZones_c309a0[0];
    for (unsigned i = 1; i < gNumNavigZones_c30934; i++) {
        char* r = gNavigZones_c309a0[i];
        short* z = (short*)(r + 0x10);
        if ((!skipFlagged || !r[0x1e]) && (float)z[0] <= pos[0] && pos[0] <= (float)z[3] && (float)z[1] <= pos[1]
            && pos[1] <= (float)z[4] && (float)z[2] <= pos[2] && pos[2] <= (float)z[5]) {
            unsigned size = z[4] - z[1] - z[0] + z[3];
            if (size < best) {
                res = r;
                best = size;
            }
        }
    }
    return res;
}
extern char gZoneInfos_c2eff8[][0x11];         // 0xc2eff8
// the zone info of pos (and the zone)
// 0x585e90
char* GetZoneInfo_585e90(float* pos, char** zone) {
    char* z = FindSmallestZone_585d70(pos, 0);
    if (z) {
        if (zone)
            *zone = z;
        return gZoneInfos_c2eff8[*(unsigned short*)(z + 0x1c)];
    }
    if (zone)
        *zone = gNavigZones_c309a0[0];
    return gZoneInfos_c2eff8[0];
}

// 0x586120
int Func_586120(unsigned short a0) { return (a0 << 5) + (int)g_lit_c2eb10; }

static void ClearZone_586(CZone_586& z, char type) {
    memset(z.name, 0, 16);
    z.x1 = z.y1 = z.z1 = z.x2 = z.y2 = z.z2 = 0;
    z.type = type;
    z.field_1c = 0;
}
static void SetWholeMap_586(CZone_586& z, const char* name) {
    strcpy(z.name, name);
    strcpy(z.label, name);
    z.x1 = -3000;
    z.y1 = -3000;
    z.z1 = -2000;
    z.x2 = 3000;
    z.y2 = 3000;
    z.z2 = 2000;
}
// zones: clears the tables; zone 0 of each list covers the whole map
// 0x586200
void Func_586200() {
    for (int i = 0; i < 380; i++)
        ClearZone_586(gNavZones_c309a0[i], 0);
    for (int i = 0; i < 380; i++) {
        CZoneInfo_586& z = gZoneInfo_c2eff8[i];
        z.flags10 |= 0xf;
        z.flags0f = (z.flags0f & 0xe5) | 5;
        z.b[0xa] = 0;
        memset(z.b, 0, 10);
        z.flags0f &= 0x1f;
    }
    g_c30934_586 = 1;
    g_c2eff0_586 = 1;
    g_c2eff4_586 = 0;
    memset(g_c30938_586, 0, 100);
    SetWholeMap_586(gNavZones_c309a0[0], "SAN_AND");
    *(short*)&gNavZones_c309a0[0].type = 0;
    g_c3099c_586 = 0;
    for (int i = 0; i < 39; i++)
        ClearZone_586(gMapZones_c2eb10[i], 3);
    g_c2eb08_586 = 1;
    gMapZones_c2eb10[0].level = 0;
    SetWholeMap_586(gMapZones_c2eb10[0], "THEMAP");
}

static void UpperZoneName_586(char* s) {
    for (unsigned short n = (unsigned short)strlen(s); n; n--, s++)
        if ((unsigned char)*s > 0x60 && (unsigned char)*s < 0x7b)
            *s -= 0x20;
}
// a zone from an IPL zone line: types 0/1 are navigation zones, 3 map zones (names upper-cased, 7 chars)
// 0x5864d0
void CreateZone_5864d0(char* name, int type, float x1, float y1, float z1, float x2, float y2, float z2,
                       char level, char* text) {
    char n[8], t[8];
    UpperZoneName_586(name);
    strncpy(n, name, 7);
    n[7] = 0;
    UpperZoneName_586(text);
    strncpy(t, text, 7);
    t[7] = 0;
    CZone_586* z;
    if (type < 0)
        return;
    if (type < 2) {
        unsigned short i = (unsigned short)g_c30934_586;
        z = &gNavZones_c309a0[i];
        strcpy(z->name, n);
        strcpy(z->label, t);
        z->type = (char)type;
        z->x1 = (short)x1; z->y1 = (short)y1; z->z1 = (short)z1;
        z->x2 = (short)x2; z->y2 = (short)y2; z->z2 = (short)z2;
        z->level = level;
        AssignZoneInfo_585ae0(i);
        g_c30934_586 = i + 1;
    } else if (type == 3) {
        z = &gMapZones_c2eb10[g_c2eb08_586];
        strcpy(z->name, n);
        strcpy(z->label, t);
        z->type = 3;
        z->x1 = (short)x1; z->y1 = (short)y1; z->z1 = (short)z1;
        z->x2 = (short)x2; z->y2 = (short)y2;
        g_c2eb08_586++;
        z->z2 = (short)z2;
        z->level = level;
    }
}

// 0x586780
void Func_586780() {}

// 0x586990
void CUnk_56061a::Func_586990(char a0) { field_1 = a0; }

// 0x5869a0
bool Func_5869a0() {
    if (g_c00748 && !g_c004d8) {
        return true;
    }
    return false;
}

// 0x586a90
bool Func_586a90() {
    if (g_c007b9 && !g_c007cd) {
        return true;
    }
    return false;
}

// 0x586ab0
void Func_586ab0(float a0) { g_940130 = a0; }

// 0x586ac0
int Func_586ac0(int a0) { return g_ca3c54[a0]; }

extern int gField_ca3db4_587; // 0xca3db4: screen height
void Func_57a8b0();               // 0x57a8b0
void Func_40f2e0(unsigned size);  // 0x40f2e0: make streaming space
void Func_407e80();               // 0x407e80
void Func_407e90();               // 0x407e90
void Func_54c2f0(int a, bool flush); // 0x54c2f0
void PushCurrentTxd();            // 0x765cd0
void PopCurrentTxd();             // 0x765ce0
int  FindTxdSlot(const char* name);  // 0x765ea0
int  AddTxdSlot(const char* name);   // 0x7662c0
bool LoadTxd(int slot, const char* file); // 0x7666f0
void AddTxdRef(int slot);         // 0x766060
void SetCurrentTxd(int slot);     // 0x766020
struct CSprite_586ad0 {
    void Func_7569f0(const char* name, const char* mask); // 0x7569f0
    void* SetAddressing(int mode);                         // 0x756a60
    void Delete();                                         // 0x756980
    void* texture;
};
struct CSpriteName_586ad0 { const char* name; const char* mask; };
extern CSpriteName_586ad0 gFrontendSprites1_9408e0[13]; // 0x9408e0: "arrow", ... (FRONTEN1.TXD)
extern CSpriteName_586ad0 gFrontendSpritesPc_940998[2]; // 0x940998: "mouse", ... (FRONTEN_pc.TXD)
extern CSpriteName_586ad0 gFrontendSprites2_940948[8];  // 0x940948: "back2", ... (FRONTEN2.TXD)
static void LoadSprites_586ad0(const char* slotName, const char* file, CSpriteName_586ad0* names, int n, CSprite_586ad0* sprites) {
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
    if (MB(0x158))
        return;
    Func_57a8b0();
    Func_40f2e0(0x21000);
    Func_407e80();
    Func_54c2f0(0, true);
    LoadSprites_586ad0("frontend1", "MODELS\\FRONTEN1.TXD", gFrontendSprites1_9408e0, 13, (CSprite_586ad0*)((char*)this + 0xf4));
    Func_407e90();
    Func_40f2e0(0x3000);
    Func_407e80();
    Func_54c2f0(0, true);
    LoadSprites_586ad0("frontend_pc", "MODELS/FRONTEN_pc.TXD", gFrontendSpritesPc_940998, 2, (CSprite_586ad0*)((char*)this + 0x150));
    Func_407e90();
    Func_40f2e0(0x4c000);
    Func_407e80();
    LoadSprites_586ad0("frontend2", "MODELS\\FRONTEN2.TXD", gFrontendSprites2_940948, 8, (CSprite_586ad0*)((char*)this + 0x128));
    Func_407e90();
    MB(0x158) = 1;
    Func_57a920();
}

extern int gScreenW_ca3db0_587; // 0xca3db0
extern int g_c0c080[14];  // 0xc0c080
extern char g_9e0cb4;     // 0x9e0cb4
int  Func_4e4240(int lo, int hi); // 0x4e4240: random int
void Func_5a5520(int p);          // 0x5a5520
void Func_572640(int a);          // 0x572640
void Func_594c80(int a, int b);   // 0x594c80
struct CAudio_586f50 {
    void Func_513cf0(); // 0x513cf0
};
extern CAudio_586f50 gAudio_93c998_586; // 0x93c998
void RemoveTxd_7664d0(int slot); // 0x7664d0
extern char g_c35454; // 0xc35454: background set in use (0 = frontend2)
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
        RemoveTxd_7664d0(slot);
        Func_40f2e0(0x4c000);
        Func_407e80();
        LoadSprites_586ad0("frontend2", "MODELS/FRONTEN2.TXD", gFrontendSprites2_940948, 8, (CSprite_586ad0*)((char*)this + 0x128));
        Func_407e90();
        return;
    }
    int slot = FindTxdSlot("frontend2");
    for (int i = 0; i < 8; i++)
        ((CSprite_586ad0*)((char*)this + 0x128))[i].Delete();
    RemoveTxd_7664d0(slot);
    Func_40f2e0(0x6800);
    Func_407e80();
    LoadSprites_586ad0("frontend3", "MODELS/FRONTEN3.TXD", gFrontendSprites3_940988, 2, (CSprite_586ad0*)((char*)this + 0x148));
    Func_407e90();
}

// starts the game from the front end (new game, or the slot in 0xbffbe0), with a fade-in
// 0x586f50
void CClass_c33938::Func_586f50() {
    for (int i = 0; i < 14; i++)
        g_c0c080[i] = 0;
    if (MB(0x5c))
        gAudio_93c998_586.Func_513cf0();
    MB(0x52) = (unsigned char)Func_4e4240(1, 0xd);
    MB(0x32) = 1;
    MB(0x5d) = 1;
    if (MD(0x2c)) {
        Func_5a5520(MD(0x2c));
        MD(0x2c) = 0;
    }
    Func_572640(1);
    g_9e0cb4 = 0;
    Func_594c80(0, 1);
    gCamera_bfc448.Func_518690(0, 0, 0);
    gCamera_bfc448.Func_5172f0(0.0f, 0);
    gCamera_bfc448.Func_517d00();
    gCamera_bfc448.Func_5172f0(2.0f, 1);
}

// 0x587040
float CClass_c33938::Func_587040(float x) {
    if (gScreenW_ca3db0_587 == 640)
        return x;
    return (float)(x / 640.0) * gScreenW_ca3db0_587;
}

// 0x587080
float CClass_c33938::Func_587080(float y) {
    if (gField_ca3db4_587 == 448)
        return y;
    y = (float)(y / 448.0);
    return y * gField_ca3db4_587;
}

struct CPad_5874d0 {
    bool Func_551380(); // 0x551380
    bool Func_5513b0(); // 0x5513b0
    bool Func_5513e0(); // 0x5513e0
    bool Func_551410(); // 0x551410
    unsigned char data[0x134];
};
CPad_5874d0* GetPad_5874d0(int i); // 0x550530
extern short gKeyCur_c00530w[0x138]; // 0xc00530: current keyboard state (words)
extern short gKeyOld_c002c0w[0x138]; // 0xc002c0: previous keyboard state
#define KEYJUST(o) (gKeyCur_c00530w[(o) / 2] && !gKeyOld_c002c0w[(o) / 2])
#define PADJUST(p, o) (*(short*)((p)->data + (o)) && !*(short*)((p)->data + 0x30 + (o)))
// switches page: 0 = the selected entry's target, -2 = back (the page's parent), else that page
// 0x587310
void CClass_c33938::Func_587310(int pageArg) {
    signed char to = (signed char)pageArg;
    MB(0x15a) = MB(0x159);
    MB(0x1ae6) = 0;
    Func_590b50();
    if (MB(0x159) == 4) {
        MD(200) = MD(0xc4);
        MD(0xd4) = MD(0xd0);
    }
    if (to == -2) {
        int page = (signed char)MB(0x159);
        int sel = (signed char)gMenuPages_940a32[page * 0xe2 - 1];
        if (MB(0xe5)) {
            if (page == 1)
                sel = 0;
            else if (page == 0x21)
                sel = 1;
            else if (page == 0x23)
                sel = 2;
        }
        MD(0x54) = sel;
        MB(0x159) = gMenuPages_940a32[page * 0xe2 - 2];
    } else if (!to) {
        unsigned char t = gMenuPages_940a32[MD(0x54) * 0x12 + (signed char)MB(0x159) * 0xe2 + 0xa];
        MD(0x54) = 0;
        MB(0x159) = t;
    } else {
        MD(0x54) = 0;
        MB(0x159) = to;
    }
    if (MB(0x159) == 0x10)
        MD(0x54) = 9;
    if (MB(0x15a) == 3) {
        gAudio_93c998_593.Func_5130f0(0, 0);
        gAudio_93c998_593.Func_512f80(0x23, 0.0f, 1.0f);
    }
    if (MB(0x159) == 3)
        gAudio_93c998_593.Func_5140c0(MB(0x52), 0);
    if (MB(0xe5)) {
        switch ((signed char)MB(0x159)) {
        case 6:
            g_bffbe0 = 0;
            Func_586f50();
            MB(0x32) = 1;
            break;
        case 8:
            g_bffbe0 = MB(0x15c);
            Func_586f50();
            MB(0x32) = 1;
            break;
        case 0xb:
            MB(0x159) = 0xd;
            break;
        }
    }
}

// menu navigation: key (just pressed), stick edge, or d-pad (just pressed) on the menu's pad (+0xe6)
// 0x5874d0
bool CClass_c33938::Func_5874d0() {
    GetPad_5874d0(MB(0xe6));
    if (KEYJUST(0x226))
        return true;
    if (GetPad_5874d0(MB(0xe6))->Func_551380())
        return true;
    return PADJUST(GetPad_5874d0(MB(0xe6)), 0x10);
}

// 0x587540
bool CClass_c33938::Func_587540() {
    GetPad_5874d0(MB(0xe6));
    if (KEYJUST(0x228))
        return true;
    if (GetPad_5874d0(MB(0xe6))->Func_5513b0())
        return true;
    return PADJUST(GetPad_5874d0(MB(0xe6)), 0x12);
}

// 0x5875b0
bool CClass_c33938::Func_5875b0() {
    GetPad_5874d0(MB(0xe6));
    if (KEYJUST(0x22a))
        return true;
    if (GetPad_5874d0(MB(0xe6))->Func_5513e0())
        return true;
    return PADJUST(GetPad_5874d0(MB(0xe6)), 0x14);
}

// 0x587620
bool CClass_c33938::Func_587620() {
    GetPad_5874d0(MB(0xe6));
    if (KEYJUST(0x22c))
        return true;
    if (GetPad_5874d0(MB(0xe6))->Func_551410())
        return true;
    return PADJUST(GetPad_5874d0(MB(0xe6)), 0x16);
}


// front-end render states
// 0x5876e0
void CClass_c33938::Func_5876e0() {
    (*(int (**)(int, unsigned))(gRwEngineInstance + 0x20))(6, 0);
    (*(int (**)(int, unsigned))(gRwEngineInstance + 0x20))(8, 0);
    (*(int (**)(int, unsigned))(gRwEngineInstance + 0x20))(0xe, 0);
    (*(int (**)(int, unsigned))(gRwEngineInstance + 0x20))(10, 5);
    (*(int (**)(int, unsigned))(gRwEngineInstance + 0x20))(0xb, 6);
    (*(int (**)(int, unsigned))(gRwEngineInstance + 0x20))(0xc, 1);
    (*(int (**)(int, unsigned))(gRwEngineInstance + 0x20))(9, 2);
    (*(int (**)(int, unsigned))(gRwEngineInstance + 0x20))(2, 3);
    (*(int (**)(int, unsigned))(gRwEngineInstance + 0x20))(1, 0);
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
        gObj_93c998.Func_512e80(gObj_c33938.field_50);
        gObj_93c998.Func_512eb0(gObj_c33938.field_4f);
        gObj_93c998.Func_513110(gObj_c33938.field_51);
        gObj_93c998.Func_513100(gObj_c33938.field_4d);
        break;
    case 4:
    case 0x1b:
        gObj_b125e0.Func_4a4fe0(2);
        field_3c = 0x100;
        gObj_d1dc80.Func_77b0b0(0.5f, 1);
        field_40 = 1.2f;
        gField_940130 = 1.2f;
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
        gField_bfc05c = 0.0025f;
        gField_bfc063 = 1;
        gField_c33931 = 0;
        gField_cb92d2 = 1;
        gField_cb92d3 = 1;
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
CUnk_56061a_2* CUnk_56061a_2::Func_587900(CUnk_56061a_2* p0, CUnk_56061a_2* p1, CUnk_56061a_2* p2, CUnk_56061a_2* p3) {
    p0->field_0 = field_6c - field_64;
    p1->field_0 = field_6c + field_64;
    p2->field_0 = field_68 - field_64;
    p3->field_0 = field_68 + field_64;
    return p2;
}

// 0x587940
bool CUnk_56061a::Func_587940() {
    if (field_85 != field_84) {
        field_85 = field_84;
        return true;
    }
    return false;
}

void Func_5a1e20(int x, int y); // 0x5a1e20: request radar tile
void Func_5a1e70(int x, int y); // 0x5a1e70: remove radar tile
void Func_40f5b0();             // 0x40f5b0
void Func_40fc00(int a);        // 0x40fc00
// map page (5): requests the 12x12 radar tiles that are on screen, removes the others
// 0x587960
void CClass_c33938::Func_587960(bool b) {
    if (!MB(0x5c) || MB(0x159) != 5 || !MB(0x78) || MB(0x5a))
        return;
    float size = (float)(MF(0x64) / 6.0);
    float ox = MF(0x68) - MF(0x64);
    float oy = MF(0x6c) - MF(0x64);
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
        Func_40f5b0();
    else {
        Func_40fc00(0);
        MB(0x5b) = 0;
    }
}

void Func_764920(int a); // 0x764920
void Func_7646e0(int a); // 0x7646e0
extern int g_9409bc;             // 0x9409bc: page counted last time
extern unsigned char g_c35455;   // 0xc35455: its entry count
// selectable entries on the current page (2 for the map and the stats pages); cached
// 0x587ad0
unsigned char CClass_c33938::Func_587ad0() {
    signed char page = MB(0x159);
    if (page == 5 || page == 2)
        return 2;
    if (g_9409bc == page)
        return g_c35455;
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

struct CPad_593ec0;
CPad_593ec0* GetPad_593ec0(int i); // 0x550530
extern short gKeyCur_c00530w[0x138]; // 0xc00530
extern short gKeyOld_c002c0w[0x138]; // 0xc002c0
extern int gBriefs_ca70e0[][8]; // 0xca70e0: 0x20-byte brief records, +0 nonzero = used
struct CAudioEngine_58ac40 {
    void Func_513100(bool on); // 0x513100
    void Func_513110(bool on); // 0x513110
};
extern CAudioEngine_58ac40 gAudio_93c998_58a; // 0x93c998
extern char g_c007a2;             // 0xc007a2
struct CAudioEngine_58a690 {
    bool Func_513170();               // 0x513170
    void Func_513970();               // 0x513970
    void Func_5130f0(int a, int b);   // 0x5130f0
};
extern CAudioEngine_58a690 gAudio_93c998_58a690; // 0x93c998
struct CPad_58a690 {
    void Clear(bool a, bool b);       // 0x5524d0
    unsigned char data[0x134];
};
CPad_58a690* GetPad_58a690(int i);    // 0x550530
void Func_54fcc0();                   // 0x54fcc0: clear keyboard states
void Func_5526e0();                   // 0x5526e0: clear mouse states
bool Func_779d00();                   // 0x779d00: exclusive video mode
void Func_77ade0();                   // 0x77ade0: release the mouse device
long CreateMouseDevice_58a(bool exclusive); // 0x77ab60
void Func_59d750(unsigned char i);    // 0x59d750
void Func_57a910();                   // 0x57a910
void Func_57a920();                   // 0x57a920: timer update
char* Func_560ee0(int player);        // 0x560ee0: player ped
bool Func_54da10(char r, char g, char b, char r2, char g2, char b2, short a); // 0x54da10: begin a cleared frame
void Func_54dbc0();                   // 0x54dbc0: end the frame
extern unsigned g_c35470;             // 0xc35470
extern short g_c3546c;                // 0xc3546c
extern char g_c35468;                 // 0xc35468
extern char g_abaa48;                 // 0xabaa48
extern char g_bfc485_58a;             // 0xbfc485
extern char g_9e0cb4;                 // 0x9e0cb4
extern int g_c0fd74_58a;              // 0xc0fd74
#define PADD(p, o) (*(int*)((p)->data + (o)))
void RwRasterDestroy_82d2e0(void* r);  // 0x82d2e0 (RenderWare)
void Func_779cc0(void* p);             // 0x779cc0
void Func_5a2e50();                    // 0x5a2e50
void Func_552b40();                    // 0x552b40
struct CAudioEngine_588190 {
    unsigned char Func_5131c0(); // 0x5131c0
};
extern CAudioEngine_588190 gAudio_93c998_588; // 0x93c998
void SetWorkDir_588(const char* dir);  // 0x548760
void Func_636f30(); // 0x636f30: scan the save slots
void Func_57a900();                    // 0x57a900: pause the timer
// state on opening the menu: selection reset, map view kept on screen, start page 0x2a
// 0x588190
void CClass_c33938::Func_588190() {
    MB(0xe6) = 0;
    MD(0x1b18) = 0;
    MD(0x54) = 0;
    MB(0x15b) = 0;
    if (MB(0x1ada)) {
        RwRasterDestroy_82d2e0((void*)MD(0xc4));
        Func_779cc0((void*)MD(0xd0));
        MB(0x1ada) = 0;
    }
    Func_590350();
    MF(0x64) = 1100.0f;
    MB(0xb4) = 0;
    MB(8) = 3;
    float r = (float)1100.0;
    float top = MF(0x6c) - r, bottom = MF(0x6c) + r;
    float left = MF(0x68) - r, right = r + MF(0x68);
    if (left > 0.0f)
        MF(0x68) = MF(0x68) - left;
    if (right < 640.0f)
        MF(0x68) = (float)(640.0 - right) + MF(0x68);
    if (top > 0.0f)
        MF(0x6c) = MF(0x6c) - top;
    if (bottom < 448.0)
        MF(0x6c) = (float)(448.0 - bottom) + MF(0x6c);
    Func_5a2e50();
    Func_552b40();
    if (!MB(0xf0)) {
        MB(0x159) = 0x2a;
        MB(0x78) = 1;
        MD(0x1af4) = 0;
        MD(0x1af8) = 0;
        MB(0xb4) = 0;
    }
    MB(0x52) = gAudio_93c998_588.Func_5131c0();
    MB(0x30) = 0x9d;
    SetWorkDir_588("");
    Func_636f30();
    Func_57a900();
}

// unloads the front-end textures (reverse of 0x586ad0)
// 0x5882f0
void CClass_c33938::Func_5882f0() {
    if (!MB(0x158))
        return;
    Func_586cb0(0);
    int slot = FindTxdSlot("frontend1");
    for (int i = 0; i < 13; i++)
        ((CSprite_586ad0*)((char*)this + 0xf4))[i].Delete();
    RemoveTxd_7664d0(slot);
    slot = FindTxdSlot("frontend_pc");
    for (int i = 0; i < 2; i++)
        ((CSprite_586ad0*)((char*)this + 0x150))[i].Delete();
    RemoveTxd_7664d0(slot);
    slot = FindTxdSlot("frontend2");
    for (int i = 0; i < 8; i++)
        ((CSprite_586ad0*)((char*)this + 0x128))[i].Delete();
    RemoveTxd_7664d0(slot);
    MB(0x158) = 0;
}

// opens / closes the menu (escape or start, or the requests +0x32 close, +0x33 open, +0x5f start)
// 0x58a690
void CClass_c33938::Func_58a690() {
    if (!(g_c35470 & 1)) {
        g_c35470 |= 1;
        g_c3546c = *(short*)(GetPad_58a690(MB(0xe6))->data + 0x10e);
    }
    char page;
    bool toggle = false;
    if (!MB(0x5c) || (page = MB(0x159)) == 0x29 || page == 0x10 || page == 0x16) {
        GetPad_58a690(MB(0xe6));
        if (!gKeyCur_c00530w[0x218 / 2] || gKeyOld_c002c0w[0x218 / 2] || g_abaa48 == 1 ||
            (g_bfc485_58a && !MB(0x34)))
            goto check_requests;
        goto check_audio;
    }
check_requests:
    if (MB(0x32) || MB(0x33))
        goto check_audio;
    goto check_start;
check_audio:
    if (!gAudio_93c998_58a690.Func_513170()) {
        toggle = true;
        goto do_toggle;
    }
check_start:
    if (!MB(0x5c) || ((page = MB(0x159)) != 0x29 && page != 0x10 && page != 0x16))
        goto start;
    {
        CPad_58a690* p = GetPad_58a690(MB(0xe6));
        if (!*(short*)(p->data + 0x22) || *(short*)(p->data + 0x52))
            goto start;
    }
do_toggle:
    if (MB(0x159) == 0x12 || MB(0x159) == 0x0e) {
        MB(0x32) = 0;
        return;
    }
    if ((!MB(0x35) || !MB(0x33)) && !MB(0x60)) {
        gAudio_93c998_593.Func_512f80(0, 0.0f, 1.0f);
        gAudio_93c998_58a690.Func_513970();
    }
    MB(0x5c) = !MB(0x5c);
    if (MB(0x32))
        MB(0x5c) = 0;
    if (MB(0x33))
        MB(0x5c) = 1;
    if (!MB(0x5c)) {
        gAudio_93c998_58a690.Func_5130f0(0, 0);
        gAudio_93c998_593.Func_512f80(0x23, 0.0f, 1.0f);
        if ((signed char)MB(0x30) >= 0) {
            Func_59d750(MB(0x30));
            MB(0x30) = 0x9d;
        }
        GetPad_58a690(MB(0xe6))->Clear(false, true);
        GetPad_58a690(MB(0xe6));
        Func_54fcc0();
        GetPad_58a690(MB(0xe6));
        Func_5526e0();
        if (Func_779d00()) {
            Func_77ade0();
            CreateMouseDevice_58a(true);
        }
        MF(4) = 150.0f;
        Func_590490();
        MD(0xec) = 0;
        MD(0xe8) = 0;
        MB(0x1ae4) = 0;
        MW(0x32) = 0;
        MB(0x1b05) = 0;
        MB(0x5f) = 0;
        Func_5882f0();
        Func_57a910();
        Func_57a920();
        GetPad_58a690(MB(0xe6))->data[0x117] = 1;
        PADD(GetPad_58a690(MB(0xe6)), 0x120) = 0;
        PADD(GetPad_58a690(1), 0x120) = 0;
        gObj_d1dc80.Func_77b0b0((float)(MD(0x3c) * 0.001953125), 1);
        if (MB(0xf0)) {
            char* ped = Func_560ee0(-1);
            signed char t = *(signed char*)(ped + 0x718);
            if (*(int*)(ped + 0x5a0 + t * 0x1c) != 0x2b || *(unsigned*)(ped + (t + 0x34) * 0x1c) <= (unsigned)g_c0fd74_58a) {
                gCamera_bfc448.Func_518690(0, 0, 0);
                gCamera_bfc448.Func_5172f0(0.0f, 0);
                gCamera_bfc448.Func_517d00();
                gCamera_bfc448.Func_5172f0(0.2f, 1);
            }
        }
        MB(0xf0) = 0;
        if (g_c35468) {
            *(short*)(GetPad_58a690(MB(0xe6))->data + 0x10e) = g_c3546c;
            g_c35468 = 0;
        }
    } else if (!MB(0xf0)) {
        Func_54da10(0, 0, 0, 0, 0, 0, 0xff);
        Func_54dbc0();
        Func_54da10(0, 0, 0, 0, 0, 0, 0xff);
        Func_54dbc0();
        GetPad_58a690(MB(0xe6))->Clear(false, true);
        GetPad_58a690(MB(0xe6));
        Func_54fcc0();
        GetPad_58a690(MB(0xe6));
        Func_5526e0();
        if (Func_779d00()) {
            Func_77ade0();
            CreateMouseDevice_58a(false);
        }
        Func_588190();
        Func_586ad0();
        gObj_d1dc80.Func_77b0b0((float)(MD(0x3c) * 0.001953125), 1);
    }
start:
    if (MB(0x5f)) {
        Func_54da10(0, 0, 0, 0, 0, 0, 0xff);
        Func_54dbc0();
        Func_54da10(0, 0, 0, 0, 0, 0, 0xff);
        Func_54dbc0();
        gAudio_93c998_593.Func_512f80(0, 0.0f, 1.0f);
        gAudio_93c998_58a690.Func_513970();
        g_c3546c = *(short*)(GetPad_58a690(MB(0xe6))->data + 0x10e);
        *(short*)(GetPad_58a690(MB(0xe6))->data + 0x10e) = 1;
        g_c35468 = 1;
        MB(0x5f) = 0;
        MB(0x5c) = 1;
        MB(0xf0) = 1;
        if (Func_779d00()) {
            Func_77ade0();
            CreateMouseDevice_58a(false);
        }
        Func_588190();
        Func_586ad0();
        bool b = g_9e0cb4 != 0;
        MD(0x54) = 0;
        if (b) {
            MW(0x32) = 0;
            MB(0x159) = 0x16;
            return;
        }
        MB(0x159) = 0x10;
    }
    MW(0x32) = 0;
}

// acts on the selected entry (enter, or left/right with lr = +-1)
// 0x58ac40
void CClass_c33938::Func_58ac40(char lr, char* back, char enter) {
    if (Func_590b70(lr, enter))
        return;
    signed char page = (signed char)MB(0x159);
    int sel = MD(0x54);
    unsigned char* e = &gMenuPages_940a32[page * 0xe2 + sel * 0x12];
    switch (e[0]) {
    case 2:
        *back = 1;
        return;
    case 3: case 4: case 5:
        Func_587310((signed char)e[10]);
        return;
    case 10:
        Func_5913b0();
        return;
    case 0xb:
        MB(0x15c) = *((unsigned char*)this + sel * 0x105 - 0xad);
        Func_587310(8);
        return;
    case 0xc:
        g_bffbe0 = MB(0x15c);
        Func_586f50();
        return;
    case 0xd:
        if ((signed char)e[9] > 0 && (signed char)e[9] < 9) {
            signed char slot = (signed char)(MB(0x54) - 1);
            MB(0x15b) = slot;
            if (page == 9) {
                if (gSaveSlotState_ca3c54[slot] != 1 && gSaveSlotState_ca3c54[slot] != 2) {
                    Func_587310(0xb);
                    return;
                }
            } else if (page == 10 && gSaveSlotState_ca3c54[slot] != 1) {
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
        MB(0x32) = 1;
        break;
    case 0x12:
        if ((signed char)e[9] > 0 && (signed char)e[9] < 9) {
            MB(0x15b) = MB(0x54) - 1;
            Func_587310(0x11);
            return;
        }
        break;
    case 0x15: {
        float f = MF(4);
        if (lr != 1) {
            if (!MB(0)) {
                if (f == 0.0f) {
                    MF(4) = 150.0f;
                    MB(0) = 0;
                    return;
                }
                if (150.0f == MF(4))
                    MF(4) = 20.0f;
            } else {
                if (f == 0.0f) {
                    MF(4) = 150.0f;
                    MB(0) = 0;
                    return;
                }
                MF(4) = 0.0f;
            }
            MB(0) = 0;
            return;
        }
        if (!MB(0)) {
            if (f == 0.0f) {
                MF(4) = 150.0f;
                MB(0) = 1;
                return;
            }
            MF(4) = 0.0f;
        } else {
            if (f == 0.0f) {
                MF(4) = 150.0f;
                MB(0) = 1;
                return;
            }
            if (150.0f == MF(4))
                MF(4) = 20.0f;
        }
        MB(0) = 1;
        return;
    }
    case 0x16:
        g_c007a2 = !g_c007a2;
        return;
    case 0x17:
        MB(0x31) = !MB(0x31);
        return;
    case 0x19:
        MB(0x44) = !MB(0x44);
        Func_590490();
        return;
    case 0x1a:
        MB(0x4b) = !MB(0x4b);
        Func_590490();
        return;
    case 0x1e:
        MB(0x51) = !MB(0x51);
        gAudio_93c998_58a.Func_513110(MB(0x51) != 0);
        Func_590490();
        return;
    case 0x1f:
        MB(0x4d) = !MB(0x4d);
        gAudio_93c998_58a.Func_513100(MB(0x4d) != 0);
        Func_590490();
        return;
    case 0x20:
        Func_587690(lr);
        return;
    case 0x21:
        MB(0x4a) = !MB(0x4a);
        return;
    case 0x22:
        MD(0x24) += lr;
        if (MD(0x24) < 0)
            MD(0x24) = 2;
        if (MD(0x24) > 2)
            MD(0x24) = 0;
        Func_590490();
        return;
    case 0x23:
        MB(0x21) = !MB(0x21);
        Func_590490();
        return;
    case 0x24:
        MB(0x85) = 0x9d;
        MB(0x84) = (unsigned char)((MB(0x84) != 0) - 1) & 4;
        MB(0xe7) = 1;
        Func_586e80(0);
        Func_590490();
        return;
    }
}

// extra input for page 0 (pause stats: accept), 2 (briefs: scroll) and 5 (map)
// 0x58b040
void CClass_c33938::Func_58b040(char* up, char* down) {
    char page = MB(0x159);
    if (page == 0) {
        GetPad_593ec0(MB(0xe6));
        if ((gKeyCur_c00530w[0xbe / 2] && (GetPad_593ec0(MB(0xe6)), !gKeyOld_c002c0w[0xbe / 2])) ||
            (GetPad_593ec0(MB(0xe6)), gKeyCur_c00530w[0xfe / 2] && (GetPad_593ec0(MB(0xe6)), !gKeyOld_c002c0w[0xfe / 2])))
            Func_591c50();
        return;
    }
    if (page == 2) {
        if (Func_5874d0()) {
            unsigned char i = MB(8);
            if (i < 0x13 && gBriefs_ca70e0[i][0]) {
                MB(8) = i + 1;
                *up = 1;
            }
        }
        if (!Func_587540() || MB(8) < 4)
            return;
        MB(8)--;
        *down = 1;
        return;
    }
    if (page != 5 || MB(0x5b))
        return;
    MapPageInput_58b040(up, down);
}

bool Func_5ecdb0(int slot);        // 0x5ecdb0: load slot
bool Func_636ec0(unsigned char s); // 0x636ec0: delete slot
void Func_636f30();                // 0x636f30
bool Func_636e50(unsigned char s); // 0x636e50: save slot
void SetUserFilesWorkDir_58c();    // 0x548800
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int  FileClose(FILE* f);           // 0x548970
extern char g_c35478; // 0xc35478
extern char g_c35479; // 0xc35479
extern char g_c3547a; // 0xc3547a
extern char g_bfe9b0[];            // 0xbfe9b0
// page 13 load / 14 delete / 18 save: the action runs on the frame after the page shows
// 0x58c9c0
void CClass_c33938::Func_58c9c0() {
    char page = MB(0x159);
    if (page == 0xd) {
        if (!g_c35478) {
            g_c35478 = 1;
            return;
        }
        if (!Func_5ecdb0((signed char)MB(0x15b))) {
            Func_58a600(0x14, "FET_LG", "FES_LCE");
            g_c35478 = 0;
            return;
        }
        if (!MB(0xe5))
            Func_586f50();
        MB(0x32) = 1;
        g_bffbe0 = 0;
        MB(0x60) = 1;
        g_c35478 = 0;
        return;
    }
    if (page == 0xe) {
        if (g_c35479 != 2) {
            g_c35479 = 2;
            return;
        }
        if (!Func_636ec0(MB(0x15b))) {
            Func_58a600(0x14, "FES_DEL", "FES_DEE");
            g_c35479 = 0;
            return;
        }
        Func_636f30();
        Func_587310(0xf);
        MD(0x54) = 1;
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
        SetUserFilesWorkDir_58c();
        sprintf(g_bfe9b0, "MPACK//MPACK%d//SCR.SCM", (unsigned)g_bffbe0);
        FILE* f = FileOpen(g_bfe9b0, "rb");
        if ((int)f > 0)
            FileClose(f);
        else {
            a = false;
            b = false;
            if (g_bffbe0)
                goto msg_check;
        }
    }
    {
        bool ok = Func_636e50(MB(0x15b));
        Func_636f30();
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

// font settings (platform/unit_70a21d.cpp)
void Func_736e90(unsigned char a, unsigned char b); // 0x736e90
void Func_736e80(unsigned char a);  // 0x736e80
void Func_736ef0(unsigned char a);  // 0x736ef0: alignment
void Func_736d70(float a);          // 0x736d70: wrap x
void Func_736d90(float a);          // 0x736d90
void Func_736d80(float a);          // 0x736d80
void Func_736d30(unsigned char a);  // 0x736d30: font style
void Func_736c00(float x, float y); // 0x736c00: scale
void Func_736c20(float x, float y); // 0x736c20: scale (language adjusted)
void Func_736e60(unsigned char a);  // 0x736e60: edge
void Func_736ca0(CRGBA_72f340 c);   // 0x736ca0: colour
void Func_736db0(CRGBA_72f340 c);   // 0x736db0: drop colour
void PrintString_738180(float x, float y, const char* s); // 0x738180
short GetNumberLines_738050(float x, float y, const char* s); // 0x738050
void GxtStrcpy_735c40(const char* src, char* dst); // 0x735c40
int  GxtStrlen_735ce0(const char* s);              // 0x735ce0
char* GxtStrcat_735c70(char* dst, const char* s);  // 0x735c70
char* GxtToAnsi_6cd190(const char* s, unsigned char skip); // 0x6cd190
char* SaveSlotName_5ec940(int slot);               // 0x5ec940
char* SaveSlotDate_636ae0(int slot);               // 0x636ae0
const char* RadioStationName_513180(unsigned char s); // 0x513180
char** GetVideoModeNames_779b40();                 // 0x779b40
void* MemCalloc_7786b0(unsigned n, unsigned size, int hint); // 0x7786b0
void  MemFree_778680(void* p);                     // 0x778680
extern CHudColours_c3633c gHudColours_c3633c;      // 0xc3633c
extern unsigned gHudColourTable_c3633c[15];        // 0xc3633c (the CHudColours object)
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
struct CFxQuality_58d120 {
    int Func_4a4ff0(); // 0x4a4ff0
};
extern CFxQuality_58d120 gFx_b125e0;               // 0xb125e0
extern char g_ca7c48[];      // 0xca7c48
extern char g_ca7a20[];      // 0xca7a20
extern char g_bfe9b0_58d[];  // 0xbfe9b0
extern char g_cb92d2_58d; // 0xcb92d2
extern char g_cb92d3_58d; // 0xcb92d3
extern float gF_bfc05c;      // 0xbfc05c
extern unsigned char gMouseInvert_c33930_58d[2]; // 0xc33930
#define SW gScreenW_ca3db0_587
#define SH gField_ca3db4_587
#define SCX(v, k) (SW != 640 ? (float)(SW * (k)) : (v))
#define SCY(v, k) (SH != 448 ? (float)(SH * (k)) : (v))
static const char* OnOff_58d120(char v) { return v ? "FEM_ON" : "FEM_OFF"; }

// the standard page: title, header, then up to 12 entries with their values, the highlight and sliders
// 0x58d120
void CClass_c33938::Func_58d120(bool drawTitle) {
    float textY = 0.0f;
    char sliderInput = 1;
    Func_736e90(0, 0);
    Func_736e80(1);
    Func_736ef0(1);
    Func_736d70((float)(SW - 10));
    Func_736d90(10.0f);
    Func_736d80((float)SW);
    signed char page = (signed char)MB(0x159);
    unsigned char* P = gMenuPages_940a32 + page * 0xe2;   // page entries; title at P - 10
    bool title = true;
    if (page == 0)
        Func_5885a0();
    else if (page == 2)
        Func_589ee0();
    else if (page == 3) {
        if (drawTitle)
            Func_5883c0();
        else
            title = false;
    }
    if (title && drawTitle && P[-10] && (page != 5 || !MB(0x78))) {
        Func_736ef0(1);
        Func_736d30(0);
        float sy = SCY(2.1f, 0.004687499720603228);
        float sx = SCX(1.3f, 0.002031249925494194);
        Func_736c00(sx, sy);
        Func_736e60(1);
        CRGBA_72f340 c(0, 0, 0, 0);
        Func_736ca0(*gHudColours_c3633c.Get(&c, 3));
        Func_736db0(*gHudColours_c3633c.Get(&c, 5));
        float y = SCY(28.0f, 0.0625);
        float x = SCX(40.0f, 0.0625);
        PrintString_738180(x, y, gText_949960.Get((const char*)P - 10));
    }
    if (P[0] == 1) {
        Func_736d70((float)(SW - 40));
        Func_736d30(1);
        float sy = SCY(1.2f, 0.0026785715017467737);
        float sx = SCX(0.49f, 0.0007656249799765646);
        Func_736c20(sx, sy);
        Func_736ef0(1);
        Func_736e60(2);
        Func_736db0(CRGBA_72f340(0, 0, 0, 0xff));
        Func_736ca0(CRGBA_72f340(0x4a, 0x5a, 0x6b, 0xff));
        const char* key = (const char*)P + 1;
        switch (page) {
        case 6: if (MB(0xe5)) key = "FESZ_QQ"; break;
        case 0xb: if (MB(0xe5)) key = "FES_LCG"; break;
        case 0x11:
            if (gSaveSlotState_ca3c54[(signed char)MB(0x15b)] == 0)
                key = "FESZ_QO";
            else if (gSaveSlotState_ca3c54[(signed char)MB(0x15b)] == 2)
                key = "FESZ_QC";
            break;
        case 0x23: if (MB(0xe5)) key = "FEQ_SRW"; break;
        }
        const char* t = gText_949960.Get(key);
        float y = SCY(97.0f, 0.2165178507566452);
        float x = SCX(60.0f, 0.09375);
        PrintString_738180(x, y, t);
        Func_736d70((float)(SW - 10));
        Func_736d90(10.0f);
    }
    if (page == 0x26) {
        if (MB(0x1b05))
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
            Func_736d30(2);
            float fy = Func_587080(1.0f);
            Func_736c00(Func_587040(0.7f), fy);
            Func_736e60(2);
        } else {
            Func_736d30(2);
            Func_736e60(1);
            float fy = Func_587080(0.95f);
            Func_736c00(Func_587040(0.42f), fy);
        }
        Func_736db0(CRGBA_72f340(0, 0, 0, 0xff));
        if (i == MD(0x54) && MB(0x78))
            Func_736ca0(CRGBA_72f340(0xac, 0xcb, 0xf1, 0xff));
        else
            Func_736ca0(CRGBA_72f340(0x4a, 0x5a, 0x6b, 0xff));
        Func_736ef0(E[0x10] == 1 ? 1 : E[0x10] == 2 ? 2 : 0);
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
                    key = MB(0xcc) ? "FEJ_TIT" : "FEC_MOU";
                text = gText_949960.Get(key);
            }
        } else {
            ex = 0x50;
            Func_736ef0(1);
            int n = i;
            bool named = false;
            if (gSaveSlots_ca3c50[i] == 0) {
                n = i - 1;
                SaveSlotName_5ec940(n);
                sprintf(g_bfe9b0_58d, "%s", GxtToAnsi_6cd190(SaveSlotName_5ec940(n), 0));
                GxtStrcpy_735c40(g_bfe9b0_58d, g_ca7c48);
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
                sprintf(g_bfe9b0_58d, "FEM_SL%d", n);
                Func_736ef0(0);
                ex = 0x140;
                text = gText_949960.Get(g_bfe9b0_58d);
                highlightX = (unsigned short)(int)Func_587040(40.0f);
            }
        }
        char buf[96];
        switch (E[0]) {
        case 0x18: value = gText_949960.Get(OnOff_58d120(MB(0x4c))); break;
        case 0x19: value = gText_949960.Get(OnOff_58d120(MB(0x44))); break;
        case 0x1a: value = gText_949960.Get(OnOff_58d120(MB(0x4b))); break;
        case 0x1e: value = gText_949960.Get(OnOff_58d120(MB(0x51))); break;
        case 0x1f: value = gText_949960.Get(OnOff_58d120(MB(0x4d))); break;
        case 0x20: value = RadioStationName_513180(MB(0x52)); break;
        case 0x21: value = gText_949960.Get(OnOff_58d120(MB(0x4a))); break;
        case 0x22:
            if (MD(0x24) == 0) value = gText_949960.Get("FED_RDM");
            else if (MD(0x24) == 1) value = gText_949960.Get("FED_RDB");
            else if (MD(0x24) == 2) value = gText_949960.Get("FEM_OFF");
            break;
        case 0x23: value = gText_949960.Get(OnOff_58d120(MB(0x21))); break;
        case 0x24: {
            static const char* const langs[5] = {"FEL_ENG", "FEL_FRE", "FEL_GER", "FEL_ITA", "FEL_SPA"};
            if (MB(0x84) < 5)
                value = gText_949960.Get(langs[MB(0x84)]);
            break;
        }
        case 0x2a: {
            static const char* const fx[4] = {"FED_FXL", "FED_FXM", "FED_FXH", "FED_FXV"};
            unsigned q = gFx_b125e0.Func_4a4ff0();
            if (q < 4)
                value = gText_949960.Get(fx[q]);
            break;
        }
        case 0x2b:
            value = gText_949960.Get(OnOff_58d120(MB(0xc0)));
            if (!MB(0xe5))
                Func_736ca0(CRGBA_72f340(0xe, 0x1e, 0x2f, 0xff));
            break;
        case 0x2c: {
            char* tmp = (char*)MemCalloc_7786b0(100, 1, 0);
            if (MD(200) < 2) {
                value = gText_949960.Get("FEM_OFF");
                MemFree_778680(tmp);
            } else {
                (*(int (**)(char*, const char*, ...))(gRwEngineInstance + 0xf0))(tmp, g_str_8a2a60, MD(200) - 1);
                GxtStrcpy_735c40(tmp, buf);
                value = buf;
                MemFree_778680(tmp);
            }
            break;
        }
        case 0x2e: value = gText_949960.Get(OnOff_58d120(!gMouseInvert_c33930_58d[1])); break;
        case 0x2f: value = gText_949960.Get(OnOff_58d120(MB(0xad))); break;
        case 0x30: value = gText_949960.Get(OnOff_58d120(MB(0xae))); break;
        case 0x31: value = gText_949960.Get(OnOff_58d120(MB(0xaf))); break;
        case 0x32: value = gText_949960.Get(OnOff_58d120(MB(0xb0))); break;
        case 0x33: value = gText_949960.Get(OnOff_58d120(MB(0xb1))); break;
        case 0x34: value = gText_949960.Get(OnOff_58d120(MB(0xb2))); break;
        case 0x38: {
            GxtStrcpy_735c40(GetVideoModeNames_779b40()[MD(0xd4)], buf);
            int k = 0;
            if (buf[0]) {
                while (buf[k] && buf[k] != '(')
                    k++;
                if (buf[k] == '(') {
                    for (; k > 0 && buf[k - 1] == ' '; k--)
                        ;
                    buf[k] = 0;
                }
            }
            value = buf;
            break;
        }
        case 0x3a:
            if (MB(0xcc) == 0) value = gText_949960.Get("FET_SCN");
            else if (MB(0xcc) == 1) value = gText_949960.Get("FET_CCN");
            break;
        case 0x3b:
            value = gText_949960.Get(OnOff_58d120(g_cb92d2_58d));
            if (MB(0xcc) == 1)
                Func_736ca0(CRGBA_72f340(0xe, 0x1e, 0x2f, 0xff));
            break;
        case 0x3c:
            value = gText_949960.Get(OnOff_58d120(g_cb92d3_58d));
            if (MB(0xcc) == 1)
                Func_736ca0(CRGBA_72f340(0xe, 0x1e, 0x2f, 0xff));
            break;
        case 0x3f:
            if (MB(0xac) == 0) value = gText_949960.Get("FEA_PR1");
            else if (MB(0xac) == 1) value = gText_949960.Get("FEA_PR2");
            else if (MB(0xac) == 2) value = gText_949960.Get("FEA_PR3");
            break;
        case 0x40: value = gText_949960.Get(OnOff_58d120(MB(0xc1))); break;
        case 0x41: value = gText_949960.Get(OnOff_58d120(MB(0xe4))); break;
        }
        if (text) {
            float x, y;
            if (gSaveSlots_ca3c50[i] == 0 && type >= 1 && type <= 8) {
                y = Func_587080((float)ey);
                x = Func_587040((float)ex + Func_587040(25.0f));
                PrintString_738180(x, y, text);
                sprintf(g_bfe9b0_58d, "%d:", i);
                GxtStrcpy_735c40(g_bfe9b0_58d, g_ca7c48);
                y = Func_587080((float)ey);
                x = Func_587040((float)ex);
                PrintString_738180(x, y, g_ca7c48);
            } else {
                y = SH != 448 ? (float)ey / 448.0f * SH : (float)ey;
                x = SW != 640 ? (float)ex / 640.0f * SW : (float)ex;
                PrintString_738180(x, y, text);
            }
        }
        if (value) {
            Func_736d30(2);
            Func_736e60(1);
            Func_736ef0(2);
            float sy, sx;
            if (type < 1 || type > 8) {
                sy = Func_587080(1.0f);
                sx = Func_587040(page == 3 && (i == 5 || i == 4) ? 0.56f : 0.7f);
            } else {
                sy = Func_587080(0.95f);
                sx = Func_587040(0.35f);
            }
            Func_736c00(sx, sy);
            float y = SH != 448 ? (float)ey / 448.0f * SH : (float)ey;
            PrintString_738180((float)SW - Func_587040(40.0f), y, value);
        }
        if (text && i == MD(0x54) && page != 5 && page != 2) {
            if (!highlightX) {
                if (E[0x10] == 1)
                    highlightX = (unsigned short)(int)((double)ex * ((double)SW / 640.0) - Func_587040(40.0f));
                else if (E[0x10] == 2)
                    highlightX = (unsigned short)(int)(Func_587040(40.0f) + (double)SW / 640.0 * ex);
                else
                    highlightX = (unsigned short)(int)(((double)ex * ((double)SW / 640.0) - Func_587040(40.0f)) -
                                                       Func_737a70(text, true, false) * 0.5);
            }
            if (MB(0x78) && page != 0xd && page != 0xe && page != 0x12) {
                CRect_757ee0 hl;
                double y = (double)SH / 448.0 * ey;
                hl.left = (float)highlightX;
                hl.top = (float)(y - Func_587040(5.0f));
                hl.right = Func_587040(32.0f) + highlightX;
                hl.bottom = (float)(Func_587040(47.0f) + y);
                SPR(0xf4)->Func_757ee0(hl, CRGBA_72f340(0xff, 0xff, 0xff, 0xff));
            }
        }
        const char* cur = (const char*)P + MD(0x54) * 0x12 + 1;
        if (MD(0xd4) == MD(0xd0) && !strcmp(cur, "FED_RES") && MD(0x1b14) == 1)
            Func_590b50();
        if (MD(200) == MD(0xc4) && !strcmp(cur, g_str_8b0190) && MD(0x1b14) == 1)
            Func_590b50();
        if (MD(0xd4) != MD(0xd0) && !strcmp(cur, "FED_RES"))
            Func_590b30(1);
        if (MD(200) != MD(0xc4) && !strcmp(cur, g_str_8b0190))
            Func_590b30(1);
        if (MD(200) != MD(0xc4) && strcmp(cur, g_str_8b0190) && (page == 4 || page == 0x1b)) {
            MD(200) = MD(0xc4);
            Func_590b30(3);
        }
        if (MD(0xd4) != MD(0xd0) && strcmp(cur, "FED_RES") && (page == 4 || page == 0x1b)) {
            MD(0xd4) = MD(0xd0);
            Func_590b30(3);
        }
        float v = 0.0f, h = 125.0f, y2 = 150.0f;
        int left = 0, right = 0;
        bool slider = true;
        switch (E[0]) {
        case 0x1b: v = (float)(MD(0x3c) / 384.0); left = 7; right = 6; break;
        case 0x1c: v = (float)((signed char)MB(0x50) * 0.015625); h = 95.0f; y2 = 120.0f; left = 0xb; right = 10; break;
        case 0x1d: v = (float)((signed char)MB(0x4f) * 0.015625); left = 0xd; right = 0xc; break;
        case 0x3d: v = (float)((MF(0x40) - 0.925000011920929) / 0.8749999403953552); left = 9; right = 8; break;
        case 0x3e: v = gF_bfc05c / (float)0.004999999888241291; left = 0xf; right = 0xe; break;
        default: slider = false;
        }
        if (slider) {
            int gap = (int)Func_587040(3.0f);
            float r = Func_58a400(Func_587040(500.0f), Func_587080(h), Func_587080(4.0f), Func_587080(20.0f),
                                  Func_587040(100.0f), v, gap);
            if (i == MD(0x54) && sliderInput) {
                r = (float)(int)r;
                int ya = (int)Func_587080(y2), yb = (int)Func_587080(h);
                if (Func_590320_m(0, (int)(r - Func_587040(3.0f)), yb, ya))
                    MD(0x1afc) = left;
                else {
                    int yc = (int)Func_587080(y2), yd = (int)Func_587080(h);
                    int xw = (int)Func_587040((float)SW);
                    bool keep = false;
                    if (Func_590320_m((int)(Func_587040(3.0f) + r), xw, yd, yc)) {
                        MD(0x1afc) = right;
                        float mx = (float)MD(0xb8);
                        if (E[0] == 0x3e)
                            keep = !(mx < Func_587040(500.0f));
                        else if (Func_587040(500.0f) <= mx) {
                            float my = (float)MD(0xbc);
                            if (Func_587080(h) <= my)
                                keep = !(Func_587080(y2) < my);
                        }
                    }
                    if (!keep)
                        MD(0x1afc) = 0x10;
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
    switch (MB(0x159)) {
    case 0: case 3: case 4: case 0x1a: case 0x1b: case 0x24: case 0x27: case 0x28:
        Func_5920a0(0);
    }
}

// 0x58f1f0
void CClass_c33938::Func_58f1f0() {
    if (MB(0x5c)) {
        Func_587960(MB(0x5b) != 0);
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
    if (MB(0x159) == 0x2b || Func_592560())
        return;
    if (Func_587ad0() > 1 && down) {
        if (MB(0x159) != 5)
            gAudio_93c998_593.Func_512f80(3, 0.0f, 1.0f);
        MD(0x54)++;
        int base = (signed char)MB(0x159) * 0xe2;
        int i = MD(0x54);
        while (gMenuPages_940a32[i * 0x12 + base] == 0x14)
            MD(0x54) = ++i;
        if (i > 11 || !gMenuPages_940a32[i * 0x12 + base])
            MD(0x54) = gMenuPages_940a32[base] == 1;
    }
    if (Func_587ad0() > 1 && up) {
        if (MB(0x159) != 5)
            gAudio_93c998_593.Func_512f80(3, 0.0f, 1.0f);
        int i = MD(0x54);
        int base = (signed char)MB(0x159) * 0xe2;
        if ((int)(gMenuPages_940a32[base] == 1) < i) {
            MD(0x54) = --i;
            while (gMenuPages_940a32[i * 0x12 + base] == 0x14)
                MD(0x54) = --i;
        } else {
            while (i < 11 && gMenuPages_940a32[MD(0x54) * 0x12 + base + 0x12])
                i = ++MD(0x54);
            i = MD(0x54);
            while (gMenuPages_940a32[i * 0x12 + base] == 0x14)
                MD(0x54) = --i;
        }
    }
    if (enter) {
        if (MB(0x159) == 0x26) {
            MW(0x1b04) = 0x101;
            MD(0xec) = (int)((char*)this + 0x38);
            MD(0x1afc) = 0x10;
        }
        Func_58ac40(0, &back, enter);
        if (!back) {
            signed char target = (signed char)gMenuPages_940a32[MD(0x54) * 0x12 + (signed char)MB(0x159) * 0xe2 + 9];
            int ev = 1;
            if (!MB(0xf0) && target >= 1 && target <= 8 && gSaveSlots_ca3c50[MD(0x54)])
                ev = 4;
            gAudio_93c998_593.Func_512f80(ev, 0.0f, 1.0f);
        }
    }
    if (lr && gMenuPages_940a32[MD(0x54) * 0x12 + (signed char)MB(0x159) * 0xe2 + 9] == 0xc) {
        Func_58ac40(lr, &back, 0);
        Func_5870c0(lr);
    }
    if (back) {
        if (MB(0x1ae5)) {
            gAudio_93c998_593.Func_512f80(2, 0.0f, 1.0f);
            Func_587310(-2);
            return;
        }
        gAudio_93c998_593.Func_512f80(4, 0.0f, 1.0f);
    }
}

void Func_736da0_590(float a); // 0x736da0
void Sprite2dInitPerFrame_590(); // 0x756aa0
void Func_737110_590();        // 0x737110
void Func_7615a0_590();        // 0x7615a0
struct CAudioEngine_5900c0 {
    bool Func_513170(); // 0x513170
};
extern CAudioEngine_5900c0 gAudio_93c998_590;      // 0x93c998
extern unsigned char g_c3548c;        // 0xc3548c: background sprite of the page
extern unsigned g_c35488;             // 0xc35488
extern unsigned g_c35484; // 0xc35484
extern unsigned g_c3547c_m; // 0xc3547c
extern char g_c35480;                 // 0xc35480
extern int g_9409cc; // 0x9409cc
extern int g_9409c8; // 0x9409c8
extern char g_9409c6;                 // 0x9409c6
extern int gFrameCounter_c0fd40;      // 0xc0fd40
extern int gUserTrackState_bfaf44;    // 0xbfaf44
int  Func_6372a0_58f(void* cam);      // 0x6372a0
void Func_7569a0_58f();               // 0x7569a0
void Func_737150_58f();               // 0x737150: render the text buffer
// escape just pressed
struct CPad_58f510 {
    bool Func_5869a0(); // 0x5869a0
};
CPad_58f510* GetPad_58f510(int i);    // 0x550530
struct CUserTracks_58f510 {
    bool Func_500470();               // 0x500470: scanning user tracks
    void Func_4ffa00();               // 0x4ffa00
};
extern CUserTracks_58f510 gUserTracks_bfaf34; // 0xbfaf34
// background (black, then the page's sprite), the page, error boxes, the user-track scan box, the cursor
// 0x58f510
void CClass_c33938::Func_58f510() {
    int w = gScreenW_ca3db0_587;
    if (!MB(0x158))
        return;
    switch (MB(0x159)) {
    case 5: case 0x26: g_c3548c = 0; break;
    case 2: case 9: case 10: case 0x10: g_c3548c = 0xd; break;
    case 1: case 0x1a: case 0x21: g_c3548c = 0xe; break;
    case 0: case 0x1c: case 0x23: g_c3548c = 0xf; break;
    case 0x24: case 0x27: g_c3548c = 0x11; break;
    case 3: g_c3548c = 0x10; break;
    case 4: case 0x1b: g_c3548c = 0x12; break;
    default: g_c3548c = 0x13; break;
    }
    CRect_757ee0 bg = {1000000.0f, -1000000.0f, -1000000.0f, 1000000.0f};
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
    CRect_757ee0 r = {-5.0f, (float)(gField_ca3db4_587 + 5), (float)(w + 5), -5.0f};
    Func_757690(r, CRGBA_72f340(0, 0, 0, 0xff));
    if (g_c3548c)
        SPR(0xf4 + g_c3548c * 4)->Func_757ee0(bg, CRGBA_72f340(0xff, 0xff, 0xff, 0xff));
    if (MB(0x159) == 5) {
        float z = MF(0x64), x = MF(0x68), y = MF(0x6c);
        Func_588dc0();
        MF(0x64) = z;
        MF(0x68) = x;
        MF(0x6c) = y;
    }
    if (MB(0x159) == 0x26)
        Func_5933b0();
    else if (MB(0x159) == 0x2b)
        Func_5916e0();
    else
        Func_58d120(true);
    char err = MB(0x1ae6);
    if (err) {
        if (!(g_c35488 & 1)) {
            g_c35488 |= 1;
            g_c35484 = gTime2_c0fd78;
        }
        if (g_c35480) {
            g_c35484 = gTime2_c0fd78;
            g_c35480 = 0;
        }
        if (Func_6372a0_58f(gp_ca3da8)) {
            Func_7569a0_58f();
            Sprite2dInitPerFrame_590();
            Func_737110_590();
            Func_7615a0_590();
            CRGBA_72f340(0xff, 0xff, 0xff, 0xff);
            Func_587c90(err == 1 ? "FEC_ER3" : err == 2 ? "FEC_ER2" : "FEC_ERI", -99);
            Func_737150_58f();
        }
        Func_737150_58f();
        if (gTime2_c0fd78 - g_c35484 < 7001 &&
            ((GetPad_593ec0(MB(0xe6)), !gKeyCur_c00530w[0x218 / 2] || gKeyOld_c002c0w[0x218 / 2]) ||
             gTime2_c0fd78 - g_c35484 < 1001))
            return;
        g_c35480 = 1;
        MB(0x1ae6) = 0;
        return;
    }
    if (!MB(0x1ae7)) {
        if (!MB(0xb4))
            return;
        Func_737150_58f();
        int y0 = (int)Func_587080(40.0f);
        int y1 = (int)Func_587080(80.0f);
        int x0 = (int)Func_587040(60.0f);
        int x1 = (int)((float)gScreenW_ca3db0_587 - Func_587040(60.0f));
        bool drag = MB(0x159) == 5 && (GetPad_593ec0(MB(0xe6)), gMouseCur_c007b8b[0]) &&
                    y0 < MD(0xbc) && MD(0xbc) < (int)((float)gField_ca3db4_587 - y1 + 0) && x0 < MD(0xb8) && MD(0xb8) < x1;
        int spr = drag ? 0x154 : 0x150;
        float mx = (float)MD(0xb8), my = (float)MD(0xbc);
        CRect_757ee0 sh = {Func_587040(6.0f) + mx, Func_587080(21.0f) + my, Func_587040(24.0f) + mx, Func_587080(3.0f) + my};
        SPR(spr)->Func_757ee0(sh, CRGBA_72f340(100, 100, 100, 0x32));
        CRect_757ee0 cur = {mx, Func_587080(18.0f) + my, Func_587040(18.0f) + mx, my};
        SPR(spr)->Func_757ee0(cur, CRGBA_72f340(0xff, 0xff, 0xff, 0xff));
        return;
    }
    if (!(g_c35488 & 2)) {
        g_c35488 |= 2;
        g_c3547c_m = gTime2_c0fd78;
    }
    if (Func_6372a0_58f(gp_ca3da8)) {
        Func_7569a0_58f();
        Sprite2dInitPerFrame_590();
        Func_737110_590();
        Func_7615a0_590();
        CRGBA_72f340(0xff, 0xff, 0xff, 0xff);
        Func_587c90("FEA_SMP", -99);
        Func_737150_58f();
    }
    if (gFrameCounter_c0fd40 & 4) {
        g_9409cc -= g_9409c8;
        if (g_9409cc > 0x171)
            g_9409c8 = 1;
        if (g_9409cc < 0x10f)
            g_9409c8 = -1;
    }
    int h = gField_ca3db4_587;
    CRect_757ee0 box;
    box.bottom = h != 448 ? (float)(h * 0.5580357313156128) : 250.0f;
    box.right = w != 640 ? (float)(w * 0.5859375) : 375.0f;
    box.top = h != 448 ? (float)(h * 0.546875) : 245.0f;
    box.left = w != 640 ? (float)(w * 0.421875) : 270.0f;
    Func_757690(box, CRGBA_72f340(0x32, 0x32, 0x32, 0xff));
    CRect_757ee0 bar;
    bar.bottom = h == 448 ? 250.0f : (float)(h * 0.5580357313156128);
    bar.top = h == 448 ? 245.0f : (float)(h * 0.546875);
    bar.left = Func_587040((float)g_9409cc);
    bar.right = Func_587040((float)(g_9409cc + 5));
    Func_757690(bar, CRGBA_72f340(0xe1, 0xe1, 0xe1, 0xff));
    Func_737150_58f();
    Func_590b50();
    if (g_9409c6) {
        g_c3547c_m = gTime2_c0fd78;
        g_9409c6 = 0;
    }
    if (!gUserTracks_bfaf34.Func_500470()) {
        GetPad_593ec0(MB(0xe6));
        if (!gKeyCur_c00530w[0x218 / 2] || gKeyOld_c002c0w[0x218 / 2])
            return;
    }
    if (gTime2_c0fd78 - g_c3547c_m < 3001 && !GetPad_58f510(MB(0xe6))->Func_5869a0())
        return;
    int st = gUserTrackState_bfaf44, ev;
    if (st >= 2 && st < 4)
        gUserTrackState_bfaf44 = 0;
    if (st == 2 && !GetPad_58f510(MB(0xe6))->Func_5869a0()) {
        gUserTracks_bfaf34.Func_4ffa00();
        ev = 5;
    } else {
        st = gUserTrackState_bfaf44;
        if (st != 3 && !GetPad_58f510(MB(0xe6))->Func_5869a0()) {
            Func_5920a0(0);
            return;
        }
        ev = 4;
    }
    MB(0x1ae7) = 0;
    g_9409c6 = 1;
    Func_590b30(ev);
    Func_5920a0(0);
}

// 0x5900c0
void CClass_c33938::Func_5900c0() {
    if (MB(0x32))
        return;
    Func_736da0_590(g_flt_8a32dc);
    Sprite2dInitPerFrame_590();
    Func_737110_590();
    Func_7615a0_590();
    Func_5876e0();
    MB(0x1ae5) = 1;
    if (gAudio_93c998_590.Func_513170())
        MB(0x1ae5) = 0;
    if (MB(0x159) == 0x2a)
        MB(0x159) = MB(0xe5) ? 0x22 : 0x29;
    if (!MD(0x54) && gMenuPages_940a32[(signed char)MB(0x159) * 0xe2] == 1)
        MD(0x54) = 1;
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
bool CUnk_56061a::Func_590320(int a0, int a1, int a2, int a3) {
    if (field_b8 > a0 && field_b8 < a1 && field_bc > a2 && field_bc < a3) {
        return true;
    }
    return false;
}

struct CWindowState_590350 { HWND hwnd; int pad[2]; float mouseX, mouseY; }; // *0xca3dc0 (+0xc, +0x10)
extern CWindowState_590350* gpWindow_ca3dc0; // 0xca3dc0
extern int gScreenW_ca3db0;                  // 0xca3db0
// centres the mouse cursor in the window
// 0x590350
void CClass_c33938::Func_590350() {
    float x = (float)(gScreenW_ca3db0 * 0.5);
    float y = (float)(0.5 * gField_ca3db4_587);
    if (x == 0.0f || y == 0.0f)
        return;
    POINT p = {gScreenW_ca3db0 / 2, gField_ca3db4_587 / 2};
    ClientToScreen(gpWindow_ca3dc0->hwnd, &p);
    SetCursorPos(p.x, p.y);
    gpWindow_ca3dc0->mouseX = (float)(gScreenW_ca3db0 / 2);
    gpWindow_ca3dc0->mouseY = (float)(gField_ca3db4_587 / 2);
}

// Loads gta_sa.set from the user files directory: a 0x1d-byte header that must not be
// "THIS FILE IS NOT VALID YET", a version >= 7, the 0xbfd4e0 block, then fields of this object and
// a few globals, checked by three marker bytes (0x54, 0x1d, 0x5f). On success applies them (0x8c
// set and the text reloaded if the language changed); else resets via 0x587770 and keeps the language.
// 0x590720
void CClass_c33938::Func_590720() {
    char header[0x1d + 0x1f];
    int version;
    int prevLang;
    int v10;
    unsigned char m1, m2, m3;
    SetUserFilesWorkDir();
    FILE* f = FileOpen("gta_sa.set", "rb");
    if (f) {
        prevLang = field_84;
        gField_c33931 = 1;
        version = 0;
        FileRead(f, header, 0x1d);
        if (strncmp(header, "THIS FILE IS NOT VALID YET", 0x1a) != 0) {
            FileSeek(f, 0, SEEK_SET);
            FileRead(f, &version, 4);
            if (version >= 7 && gObj_bfd4e0.Func_53ebf0(f)) {
                FileRead(f, &gField_bfc05c, 4);
                FileRead(f, &gField_c33931, 1);
                FileRead(f, &gField_cb92d2, 1);
                FileRead(f, &gField_cb92d3, 1);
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
                    gField_bfc063 = field_cc == 0;
                    gField_940130 = field_40;
                    gObj_b125e0.Func_4a4fe0(v10);
                    gObj_d1dc80.Func_77b0b0(field_3c * 0.001953125, 1);
                    field_c4 = field_c8;
                    field_1ada = 1;
                    gObj_93c998.Func_512e80(gObj_c33938.field_50);
                    gObj_93c998.Func_512eb0(gObj_c33938.field_4f);
                    gObj_93c998.Func_513110(gObj_c33938.field_51);
                    gObj_93c998.Func_513100(gObj_c33938.field_4d);
                    gObj_93c998.Func_514110(field_52);
                    if (field_84 != prevLang) {
                        field_8c = 1;
                        gObj_949960.Func_6cdba0(false);
                        field_e7 = 1;
                        Func_586e80(0);
                        OutputDebugStringA("The previously saved language is now in use");
                    } else
                        field_8c = 0;
                    FileClose(f);
                    SetWorkDir("");
                    return;
                }
            }
        }
        Func_587770(3);
        Func_587770(4);
        Func_587770(0x1b);
        Func_587770(0x24);
        field_d8 = 0;
        field_84 = (char)prevLang;
        field_52 = 1;
        FileClose(f);
    }
    SetWorkDir("");
}

// 0x590b30
void CUnk_56061a::Func_590b30(int a0) { field_1b14 = a0; field_1ae8 = 300; }

// 0x590b50
void CUnk_56061a::Func_590b50() { field_1b14 = 0; field_1ae8 = 300; }

struct CPad_593ec0 {
    bool Func_443d40();   // 0x443d40
    short Func_550650();  // 0x550650
    bool Func_5513e0();   // 0x5513e0
    bool Func_551410();   // 0x551410
    bool Func_590230();   // 0x590230
    bool Func_590250();   // 0x590250
    unsigned char data[0x134];
};
CPad_593ec0* GetPad_593ec0(int i); // 0x550530
extern char g_9409d0;      // 0x9409d0
extern char g_9409d1;      // 0x9409d1
extern unsigned g_c354b0;  // 0xc354b0
extern int g_c354ac;       // 0xc354ac
extern unsigned g_c354a8;  // 0xc354a8
extern unsigned g_c354a4;  // 0xc354a4
extern unsigned gTime2_c0fd78; // 0xc0fd78
extern int gScreenW_ca3db0;    // 0xca3db0
#define PG(i) gMenuPages_940a32[(signed char)MB(0x159) * 0xe2 + (i) * 0x12]
#define PW(p, o) (*(short*)((p)->data + (o)))
static bool IsSliderAction_593ec0(unsigned char a) {
    return a == 0x15 || a == 0x1b || a == 0x1c || a == 0x1d || a == 0x3d || a == 0x3e;
}
int* Func_551ef0(int* key, int a);     // 0x551ef0: keyboard key pressed now
struct CPad_592560 {
    bool Func_590230();   // 0x590230
    bool Func_590250();   // 0x590250
    bool Func_590270();   // 0x590270
    bool Func_590290();   // 0x590290
};
CPad_592560* GetPad_592560(int i);       // 0x550530
// joystick button pressed
struct CControls_592560 {
    int Func_53b320(); // 0x53b320
};
extern CControls_592560 gControls_592560; // 0xbfd4e0
extern char g_bfd70c;                     // 0xbfd70c
void SetMipmapping_827d70(int on);    // 0x827d70 (RenderWare video, see 0x2b)
unsigned NumSubSystems_82cd30();      // 0x82cd30
void SetSubSystem_82d2e0(int i);      // 0x82d2e0
int NumVideoModes_827500();           // 0x827500
void Func_743af0();                   // 0x743af0: apply the video mode
void Func_541470();                   // 0x541470
// settings actions of the selected entry (enter, or left/right with lr = +-1); false = not a setting
// 0x590b70
bool CClass_c33938::Func_590b70(char lr, char enter) {
    int page = (signed char)MB(0x159) * 0xe2;
    switch (gMenuPages_940a32[MD(0x54) * 0x12 + page]) {
    case 6:
        MB(0x1ae7) = 1;
        return true;
    case 7:
        Func_587310(MB(0xcc) == 1 ? 0x28 : 0x27);
        return true;
    case 8:
    case 9:
        MB(0xb3) = gMenuPages_940a32[MD(0x54) * 0x12 + page] == 9;
        Func_587310(0x26);
        MD(0x90) = 0;
        return true;
    default:
        return false;
    case 0x18:
        MB(0x4c) = !MB(0x4c);
        Func_590490();
        return true;
    case 0x22:
        if (++MD(0x24) > 2)
            MD(0x24) = 0;
        Func_590490();
        return true;
    case 0x25: case 0x26: case 0x27: case 0x28: case 0x29: {
        unsigned char v = gMenuPages_940a32[MD(0x54) * 0x12 + page] - 0x25;
        if (MB(0x84) == v)
            return true;
        MB(0x84) = v;
        MB(0xe7) = 1;
        Func_586e80(0);
        Func_590490();
        return true;
    }
    case 0x2a: {
        int q = gFx_b125e0.Func_4a4ff0();
        if (q >= 0 && q <= 3)
            gObj_b125e0.Func_4a4fe0(q == 3 ? 0 : q + 1);
        Func_590490();
        return true;
    }
    case 0x2b:
        if (!MB(0xe5))
            return true;
        MB(0xc0) = !MB(0xc0);
        SetMipmapping_827d70(MB(0xc0));
        Func_590490();
        return true;
    case 0x2c:
        if (!enter) {
            if (lr < 1) {
                if (--MD(200) < 1)
                    MD(200) = NumSubSystems_82cd30() > 4 ? 4 : NumSubSystems_82cd30();
            } else if (++MD(200) > 4 || NumSubSystems_82cd30() < (unsigned)MD(200))
                MD(200) = 1;
        } else if (MD(200) != MD(0xc4)) {
            MD(0xc4) = MD(200);
            SetSubSystem_82d2e0(MD(200));
            Func_779cc0((void*)MD(0xd0));
            Func_590490();
        }
        return true;
    case 0x2d:
        MB(0x1b10) = 1;
        MD(0x1b08) = MD(0x54);
        MW(0x1b04) = 0x101;
        MD(0xec) = (int)this + 0x38;
        return true;
    case 0x2e:
        gField_c33931 = !gField_c33931;
        Func_590490();
        return true;
    case 0x2f: case 0x30: case 0x31: case 0x32: case 0x33: case 0x34: {
        int o = 0xad + gMenuPages_940a32[MD(0x54) * 0x12 + page] - 0x2f;
        MB(o) = !MB(o);
        Func_590490();
        return true;
    }
    case 0x35:
        Func_587310(0x2b);
        return true;
    case 0x36:
        MB(0x32) = 1;
        return true;
    case 0x37:
        Func_587310(-2);
        return true;
    case 0x38:
        if (!enter) {
            char** modes = GetVideoModeNames_779b40();
            if (lr < 1) {
                while (!modes[--MD(0xd4)])
                    ;
                if (MD(0xd4) < 0) {
                    MD(0xd4) = NumVideoModes_827500() - 1;
                    while (!modes[MD(0xd4)])
                        MD(0xd4)--;
                }
            } else {
                while (!modes[++MD(0xd4)])
                    ;
                if (NumVideoModes_827500() <= MD(0xd4)) {
                    MD(0xd4) = 0;
                    while (!modes[MD(0xd4)])
                        MD(0xd4)++;
                }
            }
        } else if (MD(0xd4) != MD(0xd0)) {
            MD(0xd0) = MD(0xd4);
            Func_779cc0((void*)MD(0xd4));
            Func_590350();
            MB(0xb4) = 1;
            MD(0x54) = 5;
            Func_590490();
            Func_743af0();
        }
        return true;
    case 0x39: {
        unsigned char target = gMenuPages_940a32[page + 0x2e];
        Func_587770(target);
        if (target == 0x1b) {
            SetSubSystem_82d2e0(MD(0xc4));
            Func_779cc0((void*)MD(0xd0));
        } else if (target == 0x24)
            Func_541470();
        Func_590490();
        Func_587310(gMenuPages_940a32[(signed char)MB(0x159) * 0xe2 + 0x2e]);
        MD(0x1b14) = 2;
        MD(0x1ae8) = 300;
        return true;
    }
    case 0x3a:
        if (MB(0xcc) == 1) {
            MB(0xcc) = 0;
            gField_bfc063 = 1;
        } else {
            MB(0xcc) = 1;
            gField_bfc063 = 0;
        }
        Func_590490();
        return true;
    case 0x3b:
        if (!MB(0xcc)) {
            gField_cb92d2 = !gField_cb92d2;
            Func_590490();
        }
        return true;
    case 0x3c:
        if (!MB(0xcc)) {
            gField_cb92d3 = !gField_cb92d3;
            Func_590490();
        }
        return true;
    case 0x3f:
        MB(0xac) += lr;
        if ((signed char)MB(0xac) < 0)
            MB(0xac) = 2;
        if ((signed char)MB(0xac) > 2)
            MB(0xac) = 0;
        Func_590490();
        return true;
    case 0x40:
        MB(0xc1) = !MB(0xc1);
        Func_590490();
        return true;
    case 0x41:
        MB(0xe4) = !MB(0xe4);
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
        if ((int)f <= 0)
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
    strncpy((char*)gMenuPages_940a32 + 1 + (signed char)MB(0x159) * 0xe2, g_bffbe0 ? "FESZ_MR" : "FESZ_QR", 8);
}

// 0x592560
bool CClass_c33938::Func_592560() {
    if (MB(0x1b05)) {
        if (MB(0x1b04))
            MB(0x1b04) = 0;
        else {
            MD(0xec) = (int)Func_551ef0((int*)MD(0xec), 1);
            MD(0x1adc) = 0;
            MD(0x1ae0) = 0;
            GetPad_592560(0);
            if (gMouseCur_c007b8b[0] && !gMouseOld_c007ccb[0])
                MD(0x1adc) = 1;
            else if (GetPad_592560(0), gMouseCur_c007b8b[1] && !gMouseOld_c007ccb[1])
                MD(0x1adc) = 3;
            else if (GetPad_592560(0), gMouseCur_c007b8b[2] && !gMouseOld_c007ccb[2])
                MD(0x1adc) = 2;
            else if (GetPad_592560(0)->Func_590230())
                MD(0x1adc) = 4;
            else if (GetPad_592560(0)->Func_590250())
                MD(0x1adc) = 5;
            else if (GetPad_592560(0)->Func_590270())
                MD(0x1adc) = 6;
            else if (GetPad_592560(0)->Func_590290())
                MD(0x1adc) = 7;
            int joy = gControls_592560.Func_53b320();
            MD(0x1ae0) = joy;
            if (g_bfd70c && joy == 0xc) {
                MD(0xec) = 0;
                MD(0x38) = -1;
                MW(0x1b04) = 0;
                return false;
            }
            int kind = 3;
            if (!joy)
                kind = (int)this; // the original reads an uninitialised local here (it holds `this`)
            if (MD(0x1adc))
                kind = 2;
            if (*(int*)MD(0xec) != 0x420)
                kind = 0;
            if (!MB(0x1b10)) {
                MD(0xec) = 0;
                MD(0x38) = -1;
                MW(0x1b04) = 0;
            } else if (MB(0x1b06)) {
                gAudio_93c998_593.Func_512f80(1, 0.0f, 1.0f);
                MB(0x1b10) = 0;
                MW(0x1b06) = 0x100;
            } else {
                if (*(int*)MD(0xec) != 0x420 || MD(0x1adc) || joy)
                    Func_591980(kind);
                MB(0x1b11) = 1;
            }
        }
    }
    return MD(0xe8) || MD(0xec);
}

// menu input: mouse hover over entries, then keys / pad / mouse into the five flags for 0x58f230
// 0x593ec0
void CClass_c33938::Func_593ec0() {
    if (MB(0x1ae7) || MB(0x1ae6))
        return;
    char goBack = 0, enter = 0, up = 0, down = 0;
    if (!MB(0xb4) && MD(0x1af4) && MD(0x1af8) && (MD(0x1af4) != MD(0xb8) || MD(0x1af8) != MD(0xbc)))
        MB(0xb4) = 1;
    g_9409d1 = (char)MD(0x54);
    for (signed char i = 0; i < 12; i++) {
        unsigned char a = PG(i);
        if (!a || a == 1)
            continue;
        Func_737a70(gText_949960.Get((const char*)&PG(i) + 1), true, false);
        short y = *(short*)(&PG(i) + 0xe);
        if (Func_587080((float)y) < (double)MD(0xbc) && (double)MD(0xbc) < Func_587080((float)(y + 0x1a))) {
            if (!(g_c354b0 & 1)) {
                g_c354b0 |= 1;
                g_c354ac = (signed char)MB(0x159);
            }
            g_9409d0 = (char)MD(0x1b00);
            MD(0x1b00) = i;
            if (MD(0x1af4) && MD(0x1af8) && (MD(0x1af4) != MD(0xb8) || MD(0x1af8) != MD(0xbc))) {
                MD(0x54) = i;
                MB(0xb4) = 1;
            }
            unsigned char b = PG(i);
            if (!(b == 0x1b || b == 0x1c || b == 0x1d || b == 0x3d || b == 0x3e))
                MD(0x1afc) = 2;
            break;
        }
        if (MB(0xb4)) {
            MD(0x1b00) = g_9409d1;
            MD(0x54) = g_9409d1;
        }
    }
    if (MB(0xb4) && g_9409d1 != MD(0x54)) {
        if (PG(MD(0x54)) == 1) {
            MD(0x1b00)++;
            MD(0x54)++;
        }
        gAudio_93c998_593.Func_512f80(3, 0.0f, 1.0f);
    }
    MD(0x1af8) = MD(0xbc);
    MD(0x1af4) = MD(0xb8);
    MD(0xb8) = MD(0xdc);
    MD(0xbc) = MD(0xe0);
    if (MD(0xdc) < 0)
        MD(0xb8) = 0;
    if (gScreenW_ca3db0 < MD(0xb8))
        MD(0xb8) = gScreenW_ca3db0;
    if (MD(0xe0) < 0)
        MD(0xbc) = 0;
    if (gField_ca3db4_587 < MD(0xbc))
        MD(0xbc) = gField_ca3db4_587;
    char lr = 0;
    if (MB(0x159) == 0x26) {
        if (!MB(0x1ae6))
            Func_592ff0(&enter, &goBack);
    } else {
        if (Func_587ad0() > 1) {
            Func_58b040(&up, &down);
            if (Func_587540())
                down = 1, MB(0xb4) = 0;
            else if (Func_5874d0())
                up = 1, MB(0xb4) = 0;
        }
        if (MD(0x54) == 0 && MB(0x159) == 0x29) {
            GetPad_593ec0(0);
            if ((((!gKeyCur_c00530w[0x23c / 2] && gKeyOld_c002c0w[0x23c / 2]) ||
                  (!gKeyCur_c00530w[0x25a / 2] && gKeyOld_c002c0w[0x25a / 2])) && (signed char)MB(0x30) < 0) ||
                (!PW(GetPad_593ec0(0), 0x20) && PW(GetPad_593ec0(0), 0x50)))
                enter = 1, MB(0xb4) = 0;
        } else {
            GetPad_593ec0(0);
            if ((((gKeyCur_c00530w[0x23c / 2] && !gKeyOld_c002c0w[0x23c / 2]) ||
                  (gKeyCur_c00530w[0x25a / 2] && !gKeyOld_c002c0w[0x25a / 2])) && (signed char)MB(0x30) < 0) ||
                (PW(GetPad_593ec0(0), 0x20) && !PW(GetPad_593ec0(0), 0x50)))
                enter = 1, MB(0xb4) = 0;
        }
        GetPad_593ec0(0);
        if (!gMouseCur_c007b8b[0] && gMouseOld_c007ccb[0] && MD(0x1afc) == 2) {
            if (MB(0x159) == 5) {
                if (Func_587080(g_flt_8b1340) < (double)MD(0xbc))
                    enter = 1;
            } else if (MB(0xb4))
                enter = 1;
        }
        GetPad_593ec0(0);
        if (gMouseCur_c007b8b[0]) {
            int t = MD(0x1afc);
            if (t == 6 || t == 8 || t == 10 || t == 12 || t == 14)
                Func_5870c0(1);
            else if (t == 7 || t == 9 || t == 11 || t == 13 || t == 15)
                Func_5870c0(-1);
        }
        GetPad_593ec0(0);
        bool sound = false;
        if ((gMouseCur_c007b8b[0] && !gMouseOld_c007ccb[0]) ||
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
            switch (PG(MD(0x54))) {
            case 0x1b: case 0x1c: case 0x3d: case 0x3e:
                gAudio_93c998_593.Func_512f80(1, 0.0f, 1.0f);
                break;
            case 0x1d:
                gAudio_93c998_593.Func_512f80(5, 0.0f, 1.0f);
                break;
            }
        }
        CPad_593ec0* p = GetPad_593ec0(0);
        if (((PW(p, 0x1e) && !PW(p, 0x4e)) ||
             (p = GetPad_593ec0(0), PW(p, 0x22) && !PW(p, 0x52)) ||
             (GetPad_593ec0(0), gKeyCur_c00530w[0x218 / 2] && !gKeyOld_c002c0w[0x218 / 2]))) {
            char pg = MB(0x159);
            if (pg != 0x22 && pg != 0x29 && pg != 0x10 && pg != 0x16 && pg != 0x12 && pg != 0x0e && pg != 0x2b) {
                MB(0xb4) = 0;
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
                    if (IsSliderAction_593ec0(PG(MD(0x54))))
                        lr = 1;
                    g_c354a8 = gTime2_c0fd78;
                }
            }
        }
    } else
        left = true;
    if (left && 200 < gTime2_c0fd78 - g_c354a4) {
        if (IsSliderAction_593ec0(PG(MD(0x54))))
            lr = -1;
        g_c354a4 = gTime2_c0fd78;
    }
    GetPad_593ec0(0);
    char wheel = 0;
    if (!gMouseCur_c007b8b[3] || gMouseOld_c007ccb[3]) {
        GetPad_593ec0(0);
        if (gMouseCur_c007b8b[4] && !gMouseOld_c007ccb[4] && MB(0x159) != 5)
            wheel = -1, lr = -1;
    } else if (MB(0x159) != 5)
        wheel = 1, lr = 1;
    if (Func_587620()) {
        MB(0xb4) = 0;
        lr = 1;
    } else if (Func_5875b0()) {
        MB(0xb4) = 0;
        lr = -1;
    } else if (!lr && !wheel)
        goto done;
    {
        char pg = MB(0x159);
        if (pg == 3 || pg == 0x1a || pg == 4 || pg == 0x1b || pg == 0x24 || pg == 0x27) {
            switch (gMenuPages_940a32[MD(0x54) * 0x12 + pg * 0xe2]) {
            case 2: case 5: case 7: case 8: case 9: case 0x1b: case 0x1c: case 0x1d:
            case 0x20: case 0x39: case 0x3d: case 0x3e:
                break;
            default:
                gAudio_93c998_593.Func_512f80(1, 0.0f, 1.0f);
            }
        }
    }
done:
    Func_58f230(down, up, enter, goBack, lr);
}

// Resets the block of globals around 0xc35500 (the same family as 0x594b00) and copies two fields
// of the current player record (+0xe4, +0xbc).
// 0x5948e0
void Func_5948e0() {
    gB_c3552a = 0x1;
    gB_c35529 = 0x1;
    gD_c35a60 = 0;
    gD_c362fc = 0;
    gD_c362f8 = 0;
    gD_c35a58 = 0;
    memset(gArr_c355a8, 0, 0x190);
    memset(gArr_c35738, 0, 0x190);
    memset(gArr_c358c8, 0, 0x190);
    gF_c35590 = 0.0f;
    gF_c3558c = 1.0f;
    gF_9409e8 = 200.0f;
    gD_c355a4 = 0;
    gD_c355a0 = 0;
    gD_c3559c = 0;
    gB_c35596 = 0;
    gW_c35598 = 0;
    gW_c35594 = 0x3e8;
    gB_c3552b = 0;
    gD_c35588 = 0;
    gD_c35584 = 0;
    gD_c35574 = 0;
    gD_c35580 = 0;
    gD_c3557c = 0;
    gD_c35578 = 0;
    memset(gArr_c36168, 0, 0x190);
    memset(gArr_c35de8, 0, 0x380); // all 7 entries
    gF_9409ec = 150.0f;
    gD_c3550c = 0;
    gF_c354cc = 0.0f;
    gD_c35510 = 0;
    gD_c35514 = 0;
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
    gB_c354d3 = 0;
    gB_c354d2 = 0;
    gB_c354bb = 0;
    gW_c36300 = -1;
    gW_c36304 = 0;
    gW_c354d0 = 0;
    gF_c354c8 = 0.0f;
    char* rec = gArr_c100d0 + 0x190 * gField_c100bc;
    gD_c35570 = *(int*)(rec + 0xe4);
    gD_c3556c = 0;
    gD_c35568 = 0;
    gD_c3555c = 0;
    gD_c35558 = 0;
    gD_c35550 = 0;
    gD_c3554c = 0;
    gD_c35548 = 0;
    gD_c35540 = 0;
    gD_c3553c = 0;
    gD_c35538 = 0;
    gD_c3552c = 0;
    gD_c35564 = 0x5;
    gD_c35560 = *(int*)(rec + 0xbc);
    gD_c35554 = 0x5;
    gD_c35544 = 0x5;
    gD_c35534 = 0x5;
    gD_c35530 = 0x1;}

// Resets a block of globals; per slot i < 7 with value 0.0 at 0xc3550c, clears its 0x80 bytes
// (slots 1 and 4 kept when keep is set).
// 0x594b00
void Func_594b00(bool keep) {
    gField_c35a60 = 0;
    gField_c362fc = 0;
    gField_c35a58 = 0;
    memset(gArr_c355a8, 0, 0x190);
    memset(gArr_c35738, 0, 0x190);
    memset(gArr_c358c8, 0, 0x190);
    gField_c35590 = 0.0f;
    gField_c3558c = 1.0f;
    gField_c355a4 = 0;
    gField_c355a0 = 0;
    gField_c3559c = 0;
    gField_c35596 = 0;
    gField_c35598 = 0;
    gField_c35594 = 1000;
    gField_c3552b = 0;
    gField_c35588 = 0;
    gField_c35574 = 0;
    gField_c35580 = 0;
    gField_c3557c = 0;
    gField_c35578 = 0;
    memset(gArr_c36168, 0, 0x190);
    for (int i = 0; i < 7; i++) {
        if (gArr_c3550c[i] == 0.0f && (!keep || (i != 1 && i != 4)))
            memset(gArr_c35de8[i], 0, 0x80);
    }
}

// 0x594c10
char Func_594c10() { return g_c3559c != 0; }

extern int g_bffbe4_594; // 0xbffbe4
extern int g_c35a58_594; // 0xc35a58
extern int g_c362fc_594; // 0xc362fc
// 0x594c80
void Func_594c80(int v, int force) {
    if ((char)force || (!g_bffbe4_594 && !g_c35a58_594))
        g_c362fc_594 = v;
}

// 0x595080
void Func_595080(int a0) { g_c35588 = a0; }

extern char gHelpMessage_c36168[401]; // 0xc36168
// 0x595090
void SetHelpMessage_595090(const char* s) {
    unsigned short i = 0;
    if (!s) {
        gHelpMessage_c36168[0] = 0;
        return;
    }
    do {
        char c = s[i];
        if (!c) {
            gHelpMessage_c36168[i] = 0;
            return;
        }
        gHelpMessage_c36168[i] = c;
        i++;
    } while (i < 400);
    gHelpMessage_c36168[i] = 0;
}

// 0x5951b0
void Func_5951b0() { g_c35514 = 0.0f; g_c35ee8 = 0; g_c3550c = 0.0f; g_c35de8 = 0; }

extern char g_abaa48_599; // 0xabaa48
extern char g_d16229_599; // 0xd16229
extern char g_bd6f3e_599; // 0xbd6f3e
extern char g_c33994_599; // 0xc33994
extern char g_bfc485_599; // 0xbfc485
extern char g_c354bb_599; // 0xc354bb
extern char g_c35de8_599; // 0xc35de8
extern char g_abb8eb_599; // 0xabb8eb
void Func_596e00();      // 0x596e00
void Func_5985a0(int a); // 0x5985a0
void Func_598790();      // 0x598790
void Func_5998d0();      // 0x5998d0
void Func_5992a0(int a); // 0x5992a0
extern const char* g_c362fc_596; // 0xc362fc: zone name to show (set by 0x594c80)
extern const char* g_c362f8_596; // 0xc362f8: last one
extern const char* g_c35a64_596; // 0xc35a64: name being shown
extern int   g_c35a58_596;       // 0xc35a58: state 0 off, 1 hold, 2 fade in, 3 fade out, 4 fade to next
extern int   g_c35a5c_596;       // 0xc35a5c: fade (0..1000)
extern int   g_c35a60_596;       // 0xc35a60: time shown (ms)
extern char g_abbe24_596; // 0xabbe24
extern char g_abbe20_596; // 0xabbe20
extern int   g_9e22a4_596;       // 0x9e22a4
extern int   g_c35578_596;       // 0xc35578
extern float g_c35510_596; // 0xc35510
extern float g_c35514_596; // 0xc35514
extern char  g_9e2630_596;       // 0x9e2630
extern unsigned char* g_c98fd8_596; // 0xc98fd8: zone info, colour at +0xb
extern int   gScreenH_ca3db4_596;   // 0xca3db4
struct CCamera_596e00 { char Func_5174f0(); int Func_517530(); }; // 0x5174f0, 0x517530
extern CCamera_596e00 gCamera_596;  // 0xbfc448
int  Func_41cbe0();                 // 0x41cbe0: frame time (ms)
void Func_736c90(float a);          // 0x736c90
void PrintStringFromBottom_738290(float x, float y, const char* s); // 0x738290
// zone name on the HUD: fades in, holds 3 s, fades out (or into the next name)
// 0x596e00
void Func_596e00() {
    if (!g_c362fc_596)
        return;
    if (g_c362fc_596 != g_c362f8_596) {
        switch (g_c35a58_596) {
        case 0:
            if ((!g_abbe24_596 && g_abbe20_596) || g_9e22a4_596 == 1 || g_9e22a4_596 == 2) {
                g_c35a58_596 = 2;
                g_c35a60_596 = 0;
                g_c35a5c_596 = 0;
                g_c35a64_596 = g_c362fc_596;
                if (g_c35578_596 == 1 || g_c35578_596 == 2)
                    g_c35578_596 = 3;
            }
            break;
        case 1: case 2: case 3:
            g_c35a58_596 = 4;
            // fall through
        case 4:
            g_c35a60_596 = 0;
        }
        g_c362f8_596 = g_c362fc_596;
    }
    const char* next = g_c362f8_596;
    float alpha = 255.0f;
    if (!g_c35a58_596)
        return;
    switch (g_c35a58_596) {
    case 1:
        g_c35a5c_596 = 1000;
        if ((float)g_c35a60_596 > 3000.0f) {
            g_c35a58_596 = 3;
            g_c35a5c_596 = 1000;
        }
        goto draw;
    case 2:
        if (!gCamera_596.Func_5174f0() && gCamera_596.Func_517530() != 2)
            g_c35a5c_596 += Func_41cbe0();
        if ((double)g_c35a5c_596 > 1000.0) {
            g_c35a5c_596 = 1000;
            g_c35a58_596 = 1;
        }
        if (gCamera_596.Func_517530() == 2) {
            g_c35a58_596 = 3;
            g_c35a5c_596 = 1000;
            goto draw;
        }
        break;
    case 3:
        if (!gCamera_596.Func_5174f0() && gCamera_596.Func_517530() != 2)
            g_c35a5c_596 -= Func_41cbe0();
        if ((float)g_c35a5c_596 < 0.0f) {
            g_c35a5c_596 = 0;
            g_c35a58_596 = 0;
        }
        if (gCamera_596.Func_517530() == 2) {
            g_c35a5c_596 = 1000;
            goto draw;
        }
        break;
    case 4:
        g_c35a5c_596 -= Func_41cbe0();
        if ((float)g_c35a5c_596 < 0.0f) {
            g_c35a5c_596 = 0;
            g_c35a58_596 = 2;
            g_c35a64_596 = next;
        }
        break;
    default:
        goto draw;
    }
    alpha = (float)g_c35a5c_596 / (float)1000.0 * (float)255.0;
draw:
    if (gHelpMessage_c36168[0] || g_c35510_596 != 0.0f || g_c35514_596 != 0.0f) {
        g_c35a58_596 = 3;
        return;
    }
    g_c35a60_596 += Func_41cbe0();
    Func_736e80(1);
    Func_736e90(0, 0);
    Func_736c20((float)SW / (float)640.0 * (float)1.2, (float)gScreenH_ca3db4_596 / (float)448.0 * (float)1.9);
    Func_736e60(2);
    Func_736ef0(2);
    Func_736d90((float)SW / (float)640.0 * (float)180.0);
    int a = (int)alpha;
    Func_736db0(CRGBA_72f340(0, 0, 0, (unsigned char)a));
    Func_736d30(0);
    CRGBA_72f340 c(0, 0, 0, 0);
    if (!g_9e2630_596 || !g_c98fd8_596 || !g_c98fd8_596[0xb] || !g_c98fd8_596[0xc] || !g_c98fd8_596[0xd])
        c = *gHudColours_c3633c.GetRGB(&c, 3, (unsigned char)a);
    else
        c = CRGBA_72f340(g_c98fd8_596[0xb], g_c98fd8_596[0xc], g_c98fd8_596[0xd], (unsigned char)a);
    Func_736ca0(c);
    float ky = (float)gScreenH_ca3db4_596 / (float)448.0;
    PrintStringFromBottom_738290((float)SW - (float)SW / (float)640.0 * (float)32.0,
                                 ky * (float)76.0 + ((float)gScreenH_ca3db4_596 - ky * (float)104.0), g_c35a64_596);
    Func_736c90(0.0f);
}

// HUD-layer draw (skipped while 0xc0fd3a is set)
// 0x599b80
void Func_599b80() {
    (*(int (**)(int, int))(gRwEngineInstance + 0x20))(9, 1);
    (*(int (**)(int, int))(gRwEngineInstance + 0x20))(2, 3);
    (*(int (**)(int, int))(gRwEngineInstance + 0x20))(0xc, 0);
    if (g_c0fd3a || g_abaa48_599 == 1 || g_d16229_599)
        return;
    if ((!Func_560da0(-1, false) || (*(int*)((char*)Func_560da0(-1, false) + 0x594) != 4 &&
                                     *(int*)((char*)Func_560da0(-1, false) + 0x594) != 3)) &&
        !g_bd6f3e_599 && !g_c33994_599 && !g_bfc485_599 && !g_c354bb_599)
        Func_596e00();
    if (!g_c35de8_599)
        Func_5985a0(0);
    if (!g_abb8eb_599)
        Func_598790();
    Func_5998d0();
    Func_5992a0(0);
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

// The current loading screen over the whole window (5 pixels of overscan). While fading: either a
// cross-fade from the previous screen or a black rect whose alpha follows the fade.
// 0x59c870
void Func_59c870() {
    Func_756aa0();
    CRect_757ee0 rc;
    rc.left = -5.0f;
    rc.top = -5.0f;
    rc.right = (float)(gField_ca3db0 + 5);
    rc.bottom = (float)(gField_ca3db4 + 5);
    CRGBA_72f340 c(0xff, 0xff, 0xff, 0xff);
    (*(int (**)(int, int))(gRwEngineInstance + 0x20))(2, 3);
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
    Func_757690(rc, c);
}

// MODELS\TXD\loadscs.txd: sprite 0 is "title_pc_EU", 1..6 are loadsc<n> for a random order of the
// screens 0..14 (shuffled with srand(QueryPerformanceCounter low part)).
// 0x59c9b0
void LoadLoadingScreens() {
    char name[0x24];
    unsigned char order[16], picks[16];
    SetWorkDir("MODELS\\TXD\\");
    int slot = AddTxdSlot("loadscs");
    LoadTxd(slot, "loadscs.txd");
    AddTxdRef(slot);
    PushCurrentTxd();
    SetCurrentTxd(slot);
    for (int i = 0; i < 15; i++)
        order[i] = (unsigned char)i;
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    srand(t.LowPart);
    int left = 14;
    for (int i = 0; i < 15; i++, left--) {
        int k = 0;
        if (i) {
            float f = (float)(rand() & 0xffff) * 3.0517578125e-05;
            k = (int)(f * (left + 1));
        }
        picks[i] = order[k];
        if (k < left)
            memmove(&order[k], &order[k + 1], left - k);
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
    if (!title)
        gLoadingTitle_c363d8[0] = 0;
    else
        GxtStrcpy_735c40(title, gLoadingTitle_c363d8);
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
    gLoadingStartTime = (float)(Func_637260() / 1000.0);
    gLoadingInited = true;
}

// 0x59cbe0
void Func_59cbe0() {}

extern bool  gLoadingInited;      // 0xc36428
extern char  g_c36429;            // 0xc36429
extern char  g_c3642a;            // 0xc3642a
extern float g_c36438;            // 0xc36438
extern float g_c3643c;            // 0xc3643c

// once after loading: adds the time since 0xc36438 (s) to 0xc3643c
// 0x59cbf0
void Func_59cbf0() {
    if (!gLoadingInited)
        return;
    g_c36429 = 0;
    if (!g_c3642a)
        return;
    g_c3642a = 0;
    float t = (float)(Func_637260() / 1000.0);
    g_c3643c = t - g_c36438 + g_c3643c;
}

void DrawBarChart_758200(float x, float y, unsigned short width, unsigned char height, float progress,
                         signed char shadow, char showPercent, char border, CRGBA_72f340 color,
                         CRGBA_72f340 bg); // 0x758200
extern char  g_c3642d_59c;              // 0xc3642d
extern float gLoadingProgress_59c;      // 0xc36440
extern float gLoadingBarTime_c36448;    // 0xc36448: when the bar first showed
extern float gLoadingTime_c3643c_59c;   // 0xc3643c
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
    float ky = (float)gField_ca3db4 / (float)448.0;
    float y = (float)gField_ca3db4 - (float)40.0 * ky;
    int w = (int)(kx * 180.0);
    int h = (int)(ky * 10.0);
    c.a = 0xff;
    if (g_c3642d_59c || !(gLoadingProgress_59c > 0.0f) || !(gLoadingProgress_59c < 100.0f))
        return;
    DrawBarChart_758200(x, y, (unsigned short)w, (unsigned char)h, gLoadingProgress_59c, 0, 0, 1, c,
                        CRGBA_72f340(0, 0, 0, 0));
    if (gLoadingBarTime_c36448 == 0.0f)
        gLoadingBarTime_c36448 = (float)Func_637260() / (float)1000.0 - gLoadingTime_c3643c_59c;
}

// one loading screen frame
// 0x59ce60
void RenderLoadingScreen_59ce60(int unused) {
    if (!Func_8229a0(gp_ca3da8))
        return;
    Func_7615a0();
    (*(int (**)(int, int))(gRwEngineInstance + 0x20))(0xc, 1);
    Func_59c870();
    if (gLoadingScreenIndex > 0 && (!gLoadingFading || gLoadingScreenIndex != 1))
        Func_59cc50();
    Func_822990(gp_ca3da8);
    Func_637290(gp_ca3da8);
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

void Func_5a2c80();                             // 0x5a2c80
float* Func_5610d0(float* out, int player);     // 0x5610d0: player position
void Func_5a06c0(float* radar, float* world);   // 0x5a06c0: world -> radar
float Func_5a0420(float* v);                    // 0x5a0420
extern char g_c33991;                           // 0xc33991
extern char g_abbe21; // 0xabbe21
extern char g_abbe24; // 0xabbe24
extern float g_c339a8; // 0xc339a8
extern float g_c339ac; // 0xc339ac
extern float g_c3399c; // 0xc3399c
extern float g_c339a0; // 0xc339a0
extern float g_c339a4; // 0xc339a4
extern bool gLoadingActive_c36428;          // 0xc36428
// (audio: loading music fade)
struct CAudio_59d {
    void SetMusicVolume_513ae0(float v); // 0x513ae0
};
extern CAudio_59d gAudio_93c998_59d; // 0x93c998
void  RemoveTxdSlot_766310(int slot);       // 0x766310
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
            gAudio_93c998_59d.SetMusicVolume_513ae0(gField_c3642f ? (255.0f - gLoadingAlpha) / 255.0f : 1.0f);
        RenderLoadingFrame();
    }
    gLoadingAlpha = 0xff;
    RenderLoadingFrame();
    gField_c3642e = false;
    gLoadingFading = false;
    if (last) {
        gLoadingActive_c36428 = false;
        for (int i = 0; i < 7; i++)
            if (gLoadingSprites[i].texture)
                gLoadingSprites[i].Delete();
        int slot = FindTxdSlot("loadscs");
        if (slot != -1) {
            RemoveTxd_7664d0(slot);
            RemoveTxdSlot_766310(slot);
        }
    }
}

extern int   gLoadingCount_940a08;    // 0x940a08: loading steps so far (0x8c in all)
extern int   gLoadingFirst_940a0c;    // 0x940a0c: step of the first screen change, -1 before
extern float gLoadingProgress_c36440; // 0xc36440: percent
extern float gLoadingLastTime_c3644c; // 0xc3644c: seconds
DWORD GetTimeMsPrecise();             // 0x779260
// one loading step: progress, a new screen every 5.5 s (6 s after the first), the final fade at
// step 0x8c, else just a frame
// 0x59d660
void LoadingScreenStep_59d660() {
    if (!gLoadingActive_c36428)
        return;
    gLoadingCount_940a08++;
    if (gLoadingFirst_940a0c != -1)
        gLoadingProgress_c36440 = (float)(gLoadingCount_940a08 - gLoadingFirst_940a0c) * (float)100.0 /
                                  (float)(0x8c - gLoadingFirst_940a0c);
    float t = (float)GetTimeMsPrecise() / (float)1000.0;
    float d = t - gLoadingLastTime_c3644c;
    if (gLoadingCount_940a08 == 0x8c) {
        NextLoadingScreen_59d3f0(1);
        return;
    }
    if (gLoadingScreenIndex == 0 ? d >= 5.5f : d >= 6.0f) {
        NextLoadingScreen_59d3f0(0);
        gLoadingLastTime_c3644c = t;
        if (gLoadingFirst_940a0c == -1)
            gLoadingFirst_940a0c = gLoadingCount_940a08;
        return;
    }
    RenderLoadingScreen_59ce60(-1);
}

struct CSprite2d_59f {
    void SetTexture(const char* name); // 0x7569b0
    void* tex;
};
struct CRadarTexName_59f { const char* name; const char* mask; };
extern CRadarTexName_59f gRadarBlipNames_943158[64]; // 0x943158
extern CSprite2d_59f gRadarBlipSprites_c383b8[64];   // 0xc383b8
int  FindTxdSlot_59f(const char* name);   // 0x765ea0
void PushCurrentTxd_59f();                // 0x765cd0
void SetCurrentTxd_59f(int slot);         // 0x766020
void PopCurrentTxd_59f();                 // 0x765ce0
// the radar blip sprites from the "hud" dictionary
// 0x59f8b0
void LoadRadarTextures_59f8b0() {
    PushCurrentTxd_59f();
    SetCurrentTxd_59f(FindTxdSlot_59f("hud"));
    for (int i = 0; i < 64; i++)
        gRadarBlipSprites_c383b8[i].SetTexture(gRadarBlipNames_943158[i].name);
    PopCurrentTxd_59f();
}

extern int gRadarTxds_c365f8[12 * 12];   // 0xc365f8: txd slot per radar section (y * 12 + x)
void RemoveModel_5a1(int id);            // 0x408cd0
void RequestModel_5a1(int id, int flags); // 0x408b00
// radar textures: the 3x3 sections around (x, y) requested, the others removed
// 0x5a1f10
void StreamRadarSections_5a1f10(int x, int y) {
    for (int i = 0; i < 12; i++)
        for (int j = 0; j < 12; j++) {
            int id = gRadarTxds_c365f8[i + j * 12];
            if (i < x - 1 || x + 1 < i || j < y - 1 || y + 1 < j) {
                if (id != -1)
                    RemoveModel_5a1(id + 20000);
            } else if (id != -1)
                RequestModel_5a1(id + 20000, 10);
        }
}
extern char gIplLoadingDisabled_5a2; // 0x95c796
// 0x5a2b80
void RadarStreamAround_5a2b80(float* pos) {
    float x = (float)((pos[0] + 3000.0) / 500.0);
    float y = (float)ceil((float)(11.0 - (3000.0 + pos[1]) / 500.0));
    int iy = (int)y;
    if (!gIplLoadingDisabled_5a2)
        StreamRadarSections_5a1f10((int)(float)floor(x), iy);
}

// map page: centres the map on the player
// 0x5a2e50
void Func_5a2e50() {
    if (!Func_560ee0(-1))
        return;
    g_c33991 = 1;
    Func_5a2c80();
    float pos[3];
    Func_5610d0(pos, 0);
    if (g_abbe21 || g_abbe24)
        pos[1] = pos[0] = 0.0f;
    float w[2] = {pos[0], pos[1]};
    float r[2];
    Func_5a06c0(r, w);
    Func_5a0420(r);
    g_c339a8 = pos[0];
    g_c33991 = 0;
    g_c339ac = pos[1];
    g_c339a0 = (float)(*(double*)0x8b0130 - g_c3399c * r[0]);
    g_c339a4 = (float)(g_c3399c * r[1] + *(double*)0x8b0128);
}

extern char gRadarBlips_c3686c[0xaf][0x28]; // 0xc3686c (blip 0x28 each)
extern int  g_c36480_5a5;                  // 0xc36480
extern int  g_c36484_5a5;                  // 0xc36484
extern float gRadarRange_c36494;           // 0xc36494
extern int  gRadarTxdSlots_c365f8[0x90];   // 0xc365f8
// radar init: blips cleared, the radar tile dictionaries ("radarNN")
// 0x5a5800
void InitRadar_5a5800() {
    g_c36484_5a5 = 0;
    g_c36480_5a5 = 0;
    for (int i = 0; i < 0xaf; i++) {
        char* b = gRadarBlips_c3686c[i];
        b[0x12] &= 0xc0;
        *(float*)(b + 4) = 1.0f;
        *(short*)(b + 8) = 1;
        *(int*)(b + 0xc) = 0;
        *(short*)(b + 0x10) = 0x100;
        *(short*)b = 1;
    }
    gRadarRange_c36494 = 350.0f;
    char name[16];
    for (int i = 0; i < 0x90; i++) {
        sprintf(name, "radar%02d", i);
        gRadarTxdSlots_c365f8[i] = FindTxdSlot_59f(name);
    }
}

// 0x5a6520
int Func_5a6520() { return 1; }

// 0x5aa7c0
int CUnk_56061a_3::Func_5aa7c0(int a0) { return field_38[a0]; }

// 0x5aa800
int CUnk_56061a::Func_5aa800() { return field_8; }

// 0x5adfc0
void CUnk_56061a::Func_5adfc0(char a0) { field_4750 = a0; }

// 0x5adfd0
void CUnk_56061a::Func_5adfd0(char a0) { field_4751 = a0; }

// 0x5adfe0
void CUnk_56061a::Func_5adfe0(char a0) { field_4752 = a0; }

extern float gSinTable_c40ef0[256]; // 0xc40ef0: sin(i * 2pi / 256)
// 0x5b10e0
void Func_5b10e0() {
    for (int i = 0; i < 0x100; i++) {
        float a = (float)(i * 0.02454369328916073);
        gSinTable_c40ef0[i] = (float)sin(a);
    }
}

// 0x5b1130
CMatrixLink_55f::~CMatrixLink_55f() {
    if (ownsRw && rwMatrix)
        RwMatrixDestroy_827260(rwMatrix);
}

// 0x5b1180
CUnk_56061a_2* CUnk_56061a_2::Func_5b1180(CUnk_56061a_2* p0) {
    field_0 = p0->field_0;
    field_4 = p0->field_4;
    field_8 = p0->field_8;
    field_10 = p0->field_10;
    field_14 = p0->field_14;
    field_18 = p0->field_18;
    field_20 = p0->field_20;
    field_24 = p0->field_24;
    field_28 = p0->field_28;
    field_30 = p0->field_30;
    field_34 = p0->field_34;
    field_38 = p0->field_38;
    return p0;
}

void RwMatrixUpdate_5b1(float* m); // 0x8260c0
// copies right / up / at / pos into the rw matrix
// 0x5b11d0
void CUnk_56061a_2::UpdateRwMatrix(float* rw) {
    rw[0] = field_0;
    rw[1] = field_4;
    rw[2] = field_8;
    rw[4] = field_10;
    rw[5] = field_14;
    rw[6] = field_18;
    rw[8] = field_20;
    rw[9] = field_24;
    rw[10] = field_28;
    rw[12] = field_30;
    rw[13] = field_34;
    rw[14] = field_38;
    RwMatrixUpdate_5b1(rw);
}

// 0x5b1250
CUnk_56061a_2* CUnk_56061a_2::Func_5b1250(CUnk_56061a_2* p0) {
    field_0 = field_0 + p0->field_0;
    field_10 = field_10 + p0->field_10;
    field_20 = field_20 + p0->field_20;
    field_4 = field_4 + p0->field_4;
    field_14 = field_14 + p0->field_14;
    field_24 = field_24 + p0->field_24;
    field_8 = field_8 + p0->field_8;
    field_18 = field_18 + p0->field_18;
    field_28 = field_28 + p0->field_28;
    field_30 = field_30 + p0->field_30;
    field_34 = field_34 + p0->field_34;
    field_38 = field_38 + p0->field_38;
    return this;
}

// 0x5b12d0
void CUnk_56061a_2::Func_5b12d0() {
    field_0 = 1.0f;
    field_4 = 0.0f;
    field_8 = 0.0f;
    field_10 = 0.0f;
    field_18 = 0.0f;
    field_20 = 0.0f;
    field_24 = 0.0f;
    field_30 = 0.0f;
    field_34 = 0.0f;
    field_38 = 0.0f;
    field_14 = 1.0f;
    field_28 = 1.0f;
}

// 0x5b1300
void CUnk_56061a_2::Func_5b1300() {
    field_0 = 1.0f;
    field_4 = 0.0f;
    field_8 = 0.0f;
    field_10 = 0.0f;
    field_18 = 0.0f;
    field_20 = 0.0f;
    field_24 = 0.0f;
    field_14 = 1.0f;
    field_28 = 1.0f;
}

// 0x5b1320
void CUnk_56061a_2::Func_5b1320(float a0) {
    field_0 = a0;
    field_4 = 0.0f;
    field_8 = 0.0f;
    field_10 = 0.0f;
    field_18 = 0.0f;
    field_20 = 0.0f;
    field_24 = 0.0f;
    field_30 = 0.0f;
    field_34 = 0.0f;
    field_38 = 0.0f;
    field_14 = a0;
    field_28 = a0;
}

// 0x5b1350
void CUnk_56061a_2::Func_5b1350(float a0, float a1, float a2) {
    field_0 = a0;
    field_4 = 0.0f;
    field_8 = 0.0f;
    field_10 = 0.0f;
    field_14 = a1;
    field_18 = 0.0f;
    field_20 = 0.0f;
    field_24 = 0.0f;
    field_28 = a2;
    field_30 = 0.0f;
    field_34 = 0.0f;
    field_38 = 0.0f;
}

// 0x5b1390
void CUnk_56061a_2::Func_5b1390(float a0, float a1, float a2) {
    field_0 = 1.0f;
    field_4 = 0.0f;
    field_8 = 0.0f;
    field_10 = 0.0f;
    field_18 = 0.0f;
    field_20 = 0.0f;
    field_24 = 0.0f;
    field_14 = 1.0f;
    field_28 = 1.0f;
    field_30 = a0;
    field_34 = a1;
    field_38 = a2;
}

// 0x5b13d0
void CUnk_56061a::Func_5b13d0(float a0, float a1, float a2) { field_30 = a0; field_34 = a1; field_38 = a2; }

// rotation about z only (the translation is kept)
// 0x5b1f00
void CUnk_56061a_2::SetRotateZOnly(float h) {
    float c = cosf(h), s = sinf(h);
    field_0 = c;
    field_4 = s;
    field_8 = 0.0f;
    field_10 = -s;
    field_14 = c;
    field_18 = 0.0f;
    field_20 = 0.0f;
    field_24 = 0.0f;
    field_28 = 1.0f;
}

// rotation about z, translation cleared
// 0x5b2040
void CUnk_56061a_2::SetRotateZ(float h) {
    float c = cosf(h), s = sinf(h);
    field_0 = c;
    field_4 = s;
    field_8 = 0.0f;
    field_10 = -s;
    field_14 = c;
    field_18 = 0.0f;
    field_20 = 0.0f;
    field_24 = 0.0f;
    field_28 = 1.0f;
    field_30 = 0.0f;
    field_34 = 0.0f;
    field_38 = 0.0f;
}

// rotation from a quaternion (x, y, z, w)
// 0x5b21c0
void CUnk_56061a_2::SetRotate(const float* q) {
    float x = q[0], y = q[1], z = q[2], w = q[3];
    float y2 = y + y, z2 = z + z;
    float xx2 = (x + x) * x;
    float wx2 = w * (x + x);
    field_0 = 1.0f - (y2 * y + z2 * z);
    field_4 = y2 * x + w * z2;
    field_8 = z2 * x - w * y2;
    field_10 = y2 * x - w * z2;
    field_14 = 1.0f - (xx2 + z2 * z);
    field_18 = z2 * y + wx2;
    field_20 = w * y2 + z2 * x;
    field_24 = z2 * y - wx2;
    field_28 = 1.0f - (y2 * y + xx2);
}

// Attaches to a RenderWare matrix (destroying an owned previous one) and copies its rows.
// 0x5b2470
void CMatrix_5b2470::Func_5b2470(float* rw, bool o) {
    if (attached && owns)
        Func_827260(attached);
    attached = rw;
    owns = o;
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 3; c++)
            rows[r][c] = rw[r * 4 + c];
}

// 0x5b2770
CUnk_56061a* CUnk_56061a::Func_5b2770(int a0, int a1) { field_40 = 0; Func_5b2470(a0, a1); return this; }

// quaternion (x, y, z, w) from the rotation part of a matrix (m[0..10], rows of 4)
struct CQuaternion_5b2 {
    void Set(const float* m);
    float x, y, z, w;
};
// 0x5b2b10
void CQuaternion_5b2::Set(const float* m) {
    float t = m[10] + (m[0] + m[5]);
    if (t >= 0.0f) {
        float s = sqrtf(t + 1.0f);
        w = s * 0.5f;
        float k = 0.5f / s;
        x = k * (m[6] - m[9]);
        y = (m[8] - m[2]) * k;
        z = (m[1] - m[4]) * k;
        return;
    }
    t = m[0] - m[5] - m[10];
    if (t >= 0.0f) {
        float s = sqrtf(t + 1.0f);
        x = s * 0.5f;
        float k = 0.5f / s;
        y = k * (m[4] + m[1]);
        z = (m[8] + m[2]) * k;
        w = (m[6] - m[9]) * k;
        return;
    }
    t = m[5] - m[0] - m[10];
    if (t >= 0.0f) {
        float s = sqrtf(t + 1.0f);
        y = s * 0.5f;
        float k = 0.5f / s;
        w = k * (m[8] - m[2]);
        x = (m[4] - m[1]) * k;
        z = (m[9] + m[6]) * k;
        return;
    }
    float s = sqrtf(m[10] - m[0] - m[5] + 1.0f);
    z = s * 0.5f;
    float k = 0.5f / s;
    w = k * (m[1] - m[4]);
    x = (m[8] + m[2]) * k;
    y = (m[9] + m[6]) * k;
}

// 0x5b3160
void CUnk_56061a_2::Func_5b3160(CUnk_56061a_2* p0, CUnk_56061a_2* p1) {
    field_0 = p0->field_0 * p1->field_0 + p0->field_30 + p0->field_10 * p1->field_4 + p0->field_20 * p1->field_8;
    field_4 = p0->field_4 * p1->field_0 + p0->field_34 + p0->field_14 * p1->field_4 + p0->field_24 * p1->field_8;
    field_8 = p0->field_8 * p1->field_0 + p0->field_38 + p0->field_18 * p1->field_4 + p0->field_28 * p1->field_8;
}

// 0x5b31c0
void CUnk_56061a_2::Func_5b31c0(CUnk_56061a_2* p0, CUnk_56061a_2* p1) {
    field_0 = p0->field_10 * p1->field_4 + p0->field_0 * p1->field_0 + p0->field_20 * p1->field_8;
    field_4 = p0->field_4 * p1->field_0 + p0->field_14 * p1->field_4 + p0->field_24 * p1->field_8;
    field_8 = p0->field_8 * p1->field_0 + p0->field_18 * p1->field_4 + p0->field_28 * p1->field_8;
}

struct CVector_5b3 { float x, y, z; };
// 0x5b3220
CVector_5b3* CrossProduct_5b3220(CVector_5b3* out, const CVector_5b3* a, const CVector_5b3* b) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = b->y * a->x - b->x * a->y;
    return out;
}

// 0x5b3260
CUnk_56061a_2* Func_5b3260(CUnk_56061a_2* p0, CUnk_56061a_2* p1, CUnk_56061a_2* p2) {
    p0->field_0 = p2->field_4 * p1->field_10 + p2->field_0 * p1->field_0 + p2->field_8 * p1->field_20;
    p0->field_4 = p2->field_0 * p1->field_4 + p2->field_4 * p1->field_14 + p2->field_8 * p1->field_24;
    p0->field_8 = p2->field_0 * p1->field_8 + p2->field_4 * p1->field_18 + p2->field_8 * p1->field_28;
    return p0;
}

// 0x5b32c0
CUnk_56061a_2* Func_5b32c0(CUnk_56061a_2* p0, CUnk_56061a_2* p1, CUnk_56061a_2* p2) {
    p0->field_0 = p1->field_4 * p2->field_4 + p2->field_0 * p1->field_0 + p1->field_8 * p2->field_8;
    p0->field_4 = p1->field_0 * p2->field_10 + p1->field_4 * p2->field_14 + p1->field_8 * p2->field_18;
    p0->field_8 = p1->field_0 * p2->field_20 + p1->field_4 * p2->field_24 + p1->field_8 * p2->field_28;
    return p0;
}

// 0x5b3320
CUnk_56061a_2* Func_5b3320(CUnk_56061a_2* p0, CUnk_56061a_2* p1, CUnk_56061a_2* p2) {
    p0->field_0 = p2->field_4 * p1->field_10 + p2->field_0 * p1->field_0 + p2->field_8 * p1->field_20 + p1->field_30;
    p0->field_4 = p2->field_0 * p1->field_4 + p2->field_4 * p1->field_14 + p2->field_8 * p1->field_24 + p1->field_34;
    p0->field_8 = p2->field_0 * p1->field_8 + p2->field_4 * p1->field_18 + p2->field_8 * p1->field_28 + p1->field_38;
    return p0;
}

struct CVector_5b3380 {
    void Normalise();
    float x, y, z;
};
// 0x5b3380
void CVector_5b3380::Normalise() {
    float lenSq = x * x + y * y + z * z;
    if (lenSq > 0.0f) {
        float inv = 1.0f / (float)sqrt(lenSq);
        x *= inv;
        y *= inv;
        z *= inv;
    } else
        x = 1.0f;
}

// 0x5b34b0
int Func_5b34b0(unsigned char a0) { return g_943410[a0]; }
