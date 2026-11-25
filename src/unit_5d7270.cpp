#include "Placeable.h"
#include "Vector.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "Pool.h"
#include <new>
#include <stdlib.h>
#include "Unk_5cd0de.h"

// Unit 0x5d7270-0x5df790 (split from unit_5cd0de.cpp; start: low, by behaviour): anim group data, game
// start-up and data loading (version check, scene lights, fonts, HUD textures, weapon data, ped / car groups);
// likely several objects.
class CUnk_5cd0de;
extern short g_c9c6b0[]; // 0xc9c6b0
extern short g_c9c090[]; // 0xc9c090
void Func_5e31d0(int); // 0x5e31d0
void Func_5e3190(int); // 0x5e3190
extern short g_c9c018[]; // 0xc9c018
extern short g_c9bfd0[]; // 0xc9bfd0


// ---- merged from the exe bring-up (build/exe/pending) ----
struct CClass_caca10 { void Func_5daeb0(); float f[5]; };  // 0xcaca10: handling data (see 0x5daeb0)
struct CSprite_7569f0 { void Func_7569f0(const char* name, const char* mask); void* texture; }; // 0x7569f0

// Raw field access for objects whose layout isn't reconstructed yet: B/W/D/F = byte/short/int/float
// at this_ + offset (this_ = (char*)this).
#define B(o) (*(unsigned char*)(this_ + (o)))
#define W(o) (*(short*)(this_ + (o)))
#define D(o) (*(int*)(this_ + (o)))
#define F(o) (*(float*)(this_ + (o)))
FILE* FileOpen(const char* name, const char* mode);  // 0x5488a0
int   FileRead(FILE* f, void* buf, int size);         // 0x5488f0
bool  FileSeek(FILE* f, long offset, int origin);     // 0x548930
int   FileClose(FILE* f);                             // 0x548970
void  Func_54e240(const char* msg, int a, int b);     // 0x54e240: error message
extern char gVersionString[0x40];                     // 0xbffee0

extern void (*gPrevResetCallback)(); // 0xc5d104: the callback that was installed before (0x5dac70)
extern bool gField_cdb260;           // 0xcdb260
extern bool gField_cdb261;           // 0xcdb261
extern bool gField_ce9505;           // 0xce9505

class CClass_949960 { public: void Func_6cdba0(bool keepSecond); }; // 0x6cdba0: text load
extern CClass_949960 gObj_949960; // 0x949960
int  Func_5f1840(); // 0x5f1840
bool Func_5f9690(); // 0x5f9690
int  Func_5f3990(); // 0x5f3990
void Func_57a5b0(); // 0x57a5b0

// RenderWare 3.6 (library code); shapes like RpLightCreate / RpLightSetColor / RpLightSetRadius /
// RwFrameCreate / object set frame / RwFrameRotate / RpWorldAddLight (from memory, unverified).
struct CLight_786900 { unsigned char pad[2]; unsigned char flags; };
CLight_786900* Func_786900(int type);                        // 0x786900
void* Func_786280(CLight_786900* l, const float* rgb);       // 0x786280
void  Func_786260(CLight_786900* l, float radius);           // 0x786260
void* Func_824c20();                                         // 0x824c20
void  Func_839740(void* obj, void* frame);                   // 0x839740
void* Func_825820(void* frame, const float* axis, float angle, int combine); // 0x825820
void  Func_786100(void* world, CLight_786900* l);            // 0x786100
extern CLight_786900* gAmbientLight;   // 0xd13c40
extern CLight_786900* gDirLight;       // 0xd13c44
extern CLight_786900* gExtraLights[6]; // 0xd13c48

// Texture dictionaries and sprites ("fonts", "ps2btns" from the strings); font settings via the
// setters at 0x736c00..0x736ef0 (placeholders: their meaning isn't established).
int  Func_7662c0(const char* name);              // 0x7662c0: add a texture dictionary slot
bool Func_7666f0(int slot, const char* path);    // 0x7666f0: load it from a .txd file
void Func_766060(int slot);                      // 0x766060
void Func_765cd0();                              // 0x765cd0: push current dictionary
void Func_766020(int slot);                      // 0x766020: make it current
void Func_765ce0();                              // 0x765ce0: pop
struct CRGBA_72f340 { unsigned char r, g, b, a; CRGBA_72f340(unsigned char r, unsigned char g, unsigned char b, unsigned char a); };
bool Func_735e20();                    // 0x735e20
void Func_736c00(float a, float b);    // 0x736c00
void Func_736c70(float a, float b);    // 0x736c70
void Func_736c90(float a);             // 0x736c90
void Func_736ca0(CRGBA_72f340 c);      // 0x736ca0
void Func_736ef0(int a);               // 0x736ef0
void Func_736ee0(int a);               // 0x736ee0
void Func_736d70(float a);             // 0x736d70
void Func_736d80(float a);             // 0x736d80
void Func_736e90(int a, int b);        // 0x736e90
void Func_736eb0(CRGBA_72f340 c);      // 0x736eb0
void Func_736e80(int a);               // 0x736e80
void Func_736d30(int a);               // 0x736d30
void Func_736d90(float a);             // 0x736d90
void Func_736da0(float a);             // 0x736da0
void Func_736e40(int a);               // 0x736e40
extern CSprite_7569f0 gSprite_cd20a8;  // 0xcd20a8
extern CSprite_7569f0 gSprite_cd20ac;  // 0xcd20ac
extern CSprite_7569f0 gSprites_cd2000[4]; // 0xcd2000: up, down, left, right
extern bool gFontsLoaded;              // 0xcd1c56
extern int  gField_ca3db0;             // 0xca3db0: width
int  AddTxdSlot(const char* name);             // 0x7662c0
bool LoadTxd(int slot, const char* path);      // 0x7666f0
void AddTxdRef(int slot);                      // 0x766060
void PushCurrentTxd();                         // 0x765cd0
void SetCurrentTxd(int slot);                  // 0x766020
void PopCurrentTxd();                          // 0x765ce0
void Func_5948e0();                            // 0x5948e0
struct CSpriteName { const char* name; const char* mask; };
extern CSprite_7569f0 gHudSprites[6];          // 0xc3630c
extern CSpriteName    gHudSpriteNames[6];      // 0x943f4c


// 0xbfc448 (the main camera object, set up with the RenderWare camera by 0x5dac70). Its layout
// isn't reconstructed yet: fields are written by offset (B/W/D/F = byte/short/int/float at this+off).
class CClass_bfc448 {
public:
    void Func_5d99d0();
    void Func_519b00();                                  // 0x519b00
    void Func_5171e0();                                  // 0x5171e0
    void Func_5186d0(int r, int g, int b, int a, int c); // 0x5186d0
    void Func_518880(void* cam);                         // 0x518880
};
// sub-object init (+0x174, +0x3ac, +0x5e4)
struct CCam_51ae10 {
    void Func_51ae10(); // 0x51ae10
};
void* Func_560da0(int i, bool b); // 0x560da0
extern CClass_bfc448 gObj_bfc448; // 0xbfc448
extern char gArr_c100d0[];        // 0xc100d0: 0x190-byte records, +0 an entity pointer
extern unsigned char gField_c100bc; // 0xc100bc: index into it
extern unsigned char gField_c33995; // 0xc33995
extern unsigned char gB_93ea10; // 0x93ea10
extern unsigned char gB_ccef37; // 0xccef37
extern float gF_bfc050; // 0xbfc050
extern float gF_bfc054; // 0xbfc054
extern float gF_bfc058; // 0xbfc058
extern float gF_bfc05c; // 0xbfc05c

#define B(o) (*(unsigned char*)(this_ + (o)))
#define W(o) (*(short*)(this_ + (o)))
#define D(o) (*(int*)(this_ + (o)))
#define F(o) (*(float*)(this_ + (o)))

// RenderWare 3.6 calls (library code); the comments give the RW API they look like (from memory,
// unverified), so they keep placeholder names.
void* Func_822d00();                                   // 0x822d00: camera create
void* Func_824c20();                                   // 0x824c20: frame create
void  Func_839740(void* obj, void* frame);             // 0x839740: object set frame
void* Func_82fa80(int w, int h, int depth, int flags); // 0x82fa80: raster create (2 camera, 1 z buffer)
void* Func_822ab0(void* cam, float d);                 // 0x822ab0: far clip
void* Func_8229e0(void* cam, float d);                 // 0x8229e0: near clip
void* Func_783f50(void* bbox);                         // 0x783f50: world create
void  Func_785710(void* world, void* cam);             // 0x785710: world add camera
int   Func_827290();                                   // 0x827290
int   Func_82f680();                                   // 0x82f680
void  Func_82f670(void* cb);                           // 0x82f670
// game
void CheckVersion(); // 0x5d7490
void Func_764a50(); // 0x764a50
void Func_766560(); // 0x766560
void Func_768300(); // 0x768300
void Func_763e50(void* cam); // 0x763e50: camera destroy
void Func_763d50(void* cam, void* rect, float viewWindow, float aspect); // 0x763d50
void* CreateSceneLights(void* world); // 0x5d7950
void Func_761260(); // 0x761260
bool LoadFonts(bool force); // 0x5d7ad0
void LoadHudTextures(); // 0x5d7ce0
void CreateSkinTxd(); // 0x73e810
void Func_743a50(); // 0x743a50
void Func_5d7540(); // 0x5d7540
extern CClass_bfc448 gObj_bfc448; // 0xbfc448
extern int  gField_ca3db0; // 0xca3db0: width
extern int  gField_ca3db4; // 0xca3db4: height
extern void* gp_ca3da8;    // 0xca3da8: the main camera
extern void* gp_ca3da4;    // 0xca3da4: the world
extern int  gField_bffbf0; // 0xbffbf0
extern int  gField_bffbf4; // 0xbffbf4
extern int  gField_c5d104; // 0xc5d104

struct CCamera_822d00 { int field_0; void* parent; char pad[0x58]; void** frameBuffer; void** zBuffer; }; // +0x4, +0x60, +0x64
struct CBBox { float sup[3], inf[3]; };

int  Func_637b20(int hWnd); // 0x637b20 (platform/unit_637310.cpp)
bool Func_5dac70();         // 0x5dac70


struct CAnimGroupData_5daa30 {             // 0x94 bytes, built on the stack and copied into 0xcb9468
    CAnimGroupData_5daa30();
    void Func_5d72e0(unsigned char a, unsigned char b, int flags, int last, float* v0, float* v1, float* v2);
    unsigned char a, b;   // +0x0
    int flags;            // +0x4
    int last;             // +0x8
    float v0[5];          // +0xc
    float v1[4];          // +0x20
    float v2[4];          // +0x30
    float extra[5][3];    // +0x40
    char pad_7c[0x18];
};
struct CAnimGroupSlot_5d7270 { void Func_5d7270(const CAnimGroupData_5daa30* src); CAnimGroupData_5daa30 d; };

// 0x5d7270
void CAnimGroupSlot_5d7270::Func_5d7270(const CAnimGroupData_5daa30* src) {
    d.a = src->a;
    d.b = src->b;
    d.flags = src->flags;
    d.last = src->last;
    for (int i = 0; i < 5; i++)
        d.v0[i] = src->v0[i];
    for (int i = 0; i < 4; i++) {
        d.v1[i] = src->v1[i];
        d.v2[i] = src->v2[i];
    }
}

// 0x5d72e0
void CAnimGroupData_5daa30::Func_5d72e0(unsigned char a_, unsigned char b_, int flags_, int last_, float* p0, float* p1, float* p2) {
    a = a_;
    b = b_;
    flags = flags_;
    last = last_;
    for (int i = 0; i < 5; i++)
        v0[i] = p0[i];
    for (int i = 0; i < 4; i++) {
        v1[i] = p1[i];
        v2[i] = p2[i];
    }
}

// 0x5d7360
void Func_5d7360(int a0, int a1, short a2) { g_c9c6b0[a0 * 21 + a1] = a2; }

// 0x5d7380
void Func_5d7380(int a0, int a1) { g_c9c6b0[a0 * 21 + a1] = 2000; }

// 0x5d73a0
void Func_5d73a0(int a0, int a1, short a2) { g_c9c090[a0 * 23 + a1] = a2; }

// 0x5d73c0
void Func_5d73c0(int a0, int a1) { g_c9c090[a0 * 23 + a1] = 2000; }

// 0x5d73e0
void Func_5d73e0(int a0, short a1) { g_c9c018[a0] = a1; }

// 0x5d7400
void Func_5d7400(int a0, short a1) { g_c9bfd0[a0] = a1; }

// 0x5d7420
void CUnk_5cd0de::Func_5d7420(float a0) { field_228 = a0; }

// Version check hidden in models\coll\peds.col: from offset 100, every 100th byte minus 0x17 spells
// "grandtheftauto3" + the version, which is kept; else "Invalid version" and hang.
// 0x5d7490
void CheckVersion() {
    char buf[0x80];
    int i = 0;
    FILE* f = FileOpen("models\\coll\\peds.col", "rb");
    if (f != (FILE*)-1) { // sic: fopen returns NULL on failure
        FileSeek(f, 100, SEEK_SET);
        for (; i < 0x80; ) {
            FileRead(f, &buf[i], 1);
            if ((buf[i] += 0xe9) == 0)
                break;
            i++;
            FileSeek(f, 99, SEEK_CUR);
        }
        if (strncmp(buf, "grandtheftauto3", 15) == 0) {
            strncpy(gVersionString, buf + 15, 0x40);
            FileClose(f);
            return;
        }
    }
    Func_54e240("Invalid version", 0, 0);
    for (;;)
        ;
}

// Device-restore callback (installed by 0x5dac70): chains to the previous one and flags that
// device resources need re-creating.
// 0x5d7540
void Func_5d7540() {
    if (gPrevResetCallback)
        gPrevResetCallback();
    if (gField_cdb260) {
        gField_cdb261 = true;
        gField_ce9505 = true;
    } else
        gField_ce9505 = true;
}

// 0x5d7570
bool Func_5d7570() { return true; }

// State 5 start: reloads the text, then three init steps; false if one fails (WinMain then quits).
// 0x5d7580
bool Func_5d7580() {
    gObj_949960.Func_6cdba0(false);
    if (!Func_5f1840() || !Func_5f9690() || !Func_5f3990())
        return false;
    Func_57a5b0();
    return true;
}

void LoadingScreen_5d7(const char* a, const char* b, const char* c); // 0x54e240
void AddParticles_586780();       // 0x586780 (placeholder names from the loading-screen captions)
void Func_441b50_5d7();           // 0x441b50
struct CPathFind_5d7 {
    void Init();                  // 0x4509d0
};
extern CPathFind_5d7 gPaths_9e6a90; // 0x9e6a90
struct CPlayerInfo_5d7 {
    void Clear();                 // 0x562170
    void LoadPlayerSkin();        // 0x5625d0
    char b[0x190];
};
extern CPlayerInfo_5d7 gPlayers_c100d0[2]; // 0xc100d0
extern char gPlayerIndex_c100bc;            // 0xc100bc
extern char g_cceee0_5d7;                   // 0xcceee0
extern float g_ccef24_5d7;                  // 0xccef24
void Func_54f140_5d7();  // 0x54f140
void Func_5bbf40_5d7();  // 0x5bbf40
void Func_7254a0_5d7();  // 0x7254a0
void Func_734230_5d7(float f); // 0x734230
bool Func_732200_5d7();  // 0x732200
void Func_408200_5d7();  // 0x408200
void Func_40e580_5d7();  // 0x40e580
void LoadAllRequestedModels_5d7(bool onlyPriority); // 0x40fc00
void Func_4df6c0_5d7();  // 0x4df6c0
void Func_40a5b0_5d7();  // 0x40a5b0
void Func_5fac50_5d7();  // 0x5fac50
void Func_5691f0_5d7();  // 0x5691f0
void Func_5a5800_5d7();  // 0x5a5800
void Func_59f8b0_5d7();  // 0x59f8b0
void Func_76d610_5d7();  // 0x76d610
void Func_465b10_5d7();  // 0x465b10
void Func_62e7d0_5d7();  // 0x62e7d0
void Func_72f420_5d7();  // 0x72f420
void Func_746420_5d7();  // 0x746420
void Func_775da0_5d7();  // 0x775da0
void Func_74c880_5d7();  // 0x74c880
void Func_738350_5d7();  // 0x738350
void Func_44bb60_5d7();  // 0x44bb60
void Func_46dbb0_5d7();  // 0x46dbb0
void Func_5fa680_5d7();  // 0x5fa680
void Func_53ae90_5d7(int n); // 0x53ae90
void Func_6f8e10_5d7();  // 0x6f8e10
void Func_6f52c0_5d7();  // 0x6f52c0
void Func_735310_5d7();  // 0x735310
void Func_43f6f0_5d7();  // 0x43f6f0
void Func_73b050_5d7();  // 0x73b050
void Func_572b60_5d7();  // 0x572b60
void Func_72bbe0_5d7();  // 0x72bbe0
void Func_752ff0_5d7();  // 0x752ff0
void Func_56bed0_5d7();  // 0x56bed0
void Func_75b090_5d7();  // 0x75b090
void Func_41cac0_5d7();  // 0x41cac0
void Func_6174c0_5d7();  // 0x6174c0
void Func_4ba430_5d7();  // 0x4ba430
void Func_4ba560_5d7();  // 0x4ba560
void Func_462c70_5d7();  // 0x462c70
void Func_4a2350_5d7();  // 0x4a2350
// game initialise, step 2: particles, paths, players, water, streaming, animations, peds, scripts and
// the remaining subsystems (captions from the loading screen)
// 0x5d75c0
bool Func_5d75c0(const char*) {
    LoadingScreen_5d7("Loading the Game", "Add Particles", 0);
    AddParticles_586780();
    Func_441b50_5d7();
    LoadingScreen_5d7("Loading the Game", "Setup paths", 0);
    gPaths_9e6a90.Init();
    for (CPlayerInfo_5d7* p = gPlayers_c100d0; (intptr_t)p < (intptr_t)(gPlayers_c100d0 + 2); p++)
        p->Clear();
    gPlayers_c100d0[0].LoadPlayerSkin();
    Func_54f140_5d7();
    LoadingScreen_5d7("Loading the Game", "Setup water", 0);
    Func_5bbf40_5d7();
    Func_7254a0_5d7();
    Func_734230_5d7(120.0f);
    g_ccef24_5d7 = 500.0f;
    if (!Func_732200_5d7())
        return false;
    LoadingScreen_5d7("Loading the Game", "Setup streaming", 0);
    Func_408200_5d7();
    Func_40e580_5d7();
    LoadAllRequestedModels_5d7(false);
    LoadingScreen_5d7("Loading the Game", "Load animations", 0);
    Func_4df6c0_5d7();
    LoadingScreen_5d7("Loading the Game", "Setup streaming", 0);
    Func_40a5b0_5d7();
    LoadAllRequestedModels_5d7(false);
    LoadingScreen_5d7("Loading the Game", "Ped Init", 0);
    Func_5fac50_5d7();
    Func_5691f0_5d7();
    LoadingScreen_5d7("Loading the Game", "Setup game variables", 0);
    Func_5a5800_5d7();
    Func_59f8b0_5d7();
    LoadingScreen_5d7(0, 0, 0);
    Func_76d610_5d7();
    Func_465b10_5d7();
    LoadingScreen_5d7(0, 0, 0);
    Func_62e7d0_5d7();
    LoadingScreen_5d7(0, 0, 0);
    gPlayerIndex_c100bc = 0;
    Func_72f420_5d7();
    Func_746420_5d7();
    LoadingScreen_5d7(0, 0, 0);
    Func_775da0_5d7();
    Func_74c880_5d7();
    Func_738350_5d7();
    Func_44bb60_5d7();
    LoadingScreen_5d7("Loading the Game", "Load scripts", 0);
    Func_46dbb0_5d7();
    Func_5fa680_5d7();
    LoadingScreen_5d7("Loading the Game", "Setup game variables", 0);
    Func_53ae90_5d7(1000);
    Func_6f8e10_5d7();
    Func_6f52c0_5d7();
    LoadingScreen_5d7(0, 0, 0);
    Func_735310_5d7();
    Func_43f6f0_5d7();
    LoadingScreen_5d7(0, 0, 0);
    Func_73b050_5d7();
    Func_572b60_5d7();
    Func_72bbe0_5d7();
    Func_752ff0_5d7();
    LoadingScreen_5d7(0, 0, 0);
    Func_56bed0_5d7();
    Func_75b090_5d7();
    Func_41cac0_5d7();
    Func_6174c0_5d7();
    Func_4ba430_5d7();
    Func_4ba560_5d7();
    LoadingScreen_5d7(0, 0, 0);
    g_cceee0_5d7 = 0;
    Func_462c70_5d7();
    Func_4a2350_5d7();
    LoadingScreen_5d7(0, 0, 0);
    return true;
}

void Func_764d40(int a);                           // 0x764d40
struct CPad_5d7 { void Clear(bool a, bool b); }; // 0x5524d0 (the pad records of unit_5483f0)
CPad_5d7* GetPad_5d7(int i);                       // 0x550530
struct CInteriorMgr_5d7 { bool Func_5de7d0(); };   // 0x5de7d0 (below)
extern CInteriorMgr_5d7 gInteriorMgr_c3c788;       // 0xc3c788
struct CUnk_c44d20_5d7 { bool Func_5bb1f0(); };     // 0x5bb1f0
extern CUnk_c44d20_5d7 gObj_c44d20_5d7;            // 0xc44d20
struct CUnk_cba5c8_5d7 { bool Func_71e6d0(); };     // 0x71e6d0
extern CUnk_cba5c8_5d7 gObj_cba5c8_5d7;            // 0xcba5c8
struct CUnk_cdb260_5d7 { void Func_745ea0(); };    // 0x745ea0
extern CUnk_cdb260_5d7 gObj_cdb260_5d7;            // 0xcdb260
// "Load scene": both pads cleared, then the procedural interiors and three more inits
// 0x5d7830
bool Func_5d7830() {
    LoadingScreen_5d7("Loading the Game", "Load scene", 0);
    GetPad_5d7(0)->Clear(true, true);
    GetPad_5d7(1)->Clear(true, true);
    Func_764d40(1);
    LoadingScreen_5d7("Loading the Game", "Procedural Interiors", 0);
    gInteriorMgr_c3c788.Func_5de7d0();
    gObj_c44d20_5d7.Func_5bb1f0();
    gObj_cba5c8_5d7.Func_71e6d0();
    gObj_cdb260_5d7.Func_745ea0();
    return true;
}

// Scene lights: ambient (0.25, 0.25, 0.2), a directional (1, 0.85, 0.45) rotated 160 degrees about
// (1, 1, 0), and six more (1, 0.5, 0) with flags 0; all added to the world. Returns the world.
// 0x5d7950
void* CreateSceneLights(void* world) {
    if (!world)
        return 0;
    float c[3];
    gAmbientLight = Func_786900(2);
    gAmbientLight->flags = 1;
    c[0] = c[1] = 0.25f;
    c[2] = 0.2f;
    Func_786280(gAmbientLight, c);
    gDirLight = Func_786900(1);
    gDirLight->flags = 1;
    c[0] = 1.0f;
    c[1] = 0.85f;
    c[2] = 0.45f;
    Func_786280(gDirLight, c);
    Func_786260(gDirLight, 2.0f);
    void* frame = Func_824c20();
    Func_839740(gDirLight, frame);
    float axis[3] = {1.0f, 1.0f, 0.0f};
    Func_825820(frame, axis, 160.0f, 1);
    Func_786100(world, gAmbientLight);
    Func_786100(world, gDirLight);
    for (int i = 0; i < 6; i++) {
        gExtraLights[i] = Func_786900(1);
        gExtraLights[i]->flags = 0;
        c[0] = 1.0f;
        c[1] = 0.5f;
        c[2] = 0.0f;
        Func_786280(gExtraLights[i], c);
        Func_786260(gExtraLights[i], 2.0f);
        Func_839740(gExtraLights[i], Func_824c20());
        Func_786100(world, gExtraLights[i]);
    }
    return world;
}

// Loads MODELS\FONTS.TXD (font1/font2 sprites) and the font defaults once, and MODELS\PCBTNS.TXD
// (arrow buttons) once or when forced.
// 0x5d7ad0
bool LoadFonts(bool force) {
    if (!gFontsLoaded) {
        int slot = Func_7662c0("fonts");
        if (!Func_7666f0(slot, "MODELS\\FONTS.TXD"))
            return false;
        Func_766060(slot);
        Func_765cd0();
        Func_766020(slot);
        gSprite_cd20a8.Func_7569f0("font2", "font2m");
        gSprite_cd20ac.Func_7569f0("font1", "font1m");
        if (!Func_735e20())
            return false;
        Func_736c00(1.0f, 1.0f);
        Func_736c70((float)gField_ca3db0, 0.0f);
        Func_736c90(0.0f);
        Func_736ca0(CRGBA_72f340(0xff, 0xff, 0xff, 0));
        Func_736ef0(1);
        Func_736ee0(0);
        Func_736d70((float)gField_ca3db0);
        Func_736d80((float)gField_ca3db0);
        Func_736e90(0, 0);
        Func_736eb0(CRGBA_72f340(0x80, 0x80, 0x80, 0x80));
        Func_736e80(1);
        Func_736d30(0);
        Func_736d90(0.0f);
        Func_736da0(255.0f);
        Func_736e40(0);
        Func_765ce0();
    }
    if (force || !gFontsLoaded) {
        int slot = Func_7662c0("ps2btns");
        Func_7666f0(slot, "MODELS\\PCBTNS.TXD");
        Func_766060(slot);
        Func_765cd0();
        Func_766020(slot);
        gSprites_cd2000[0].Func_7569f0("up", "upA");
        gSprites_cd2000[1].Func_7569f0("down", "downA");
        gSprites_cd2000[2].Func_7569f0("left", "leftA");
        gSprites_cd2000[3].Func_7569f0("right", "rightA");
        Func_765ce0();
    }
    if (!force)
        gFontsLoaded = true;
    return true;
}

// MODELS\HUD.TXD ("hud") and its six sprites, then 0x5948e0.
// 0x5d7ce0
void LoadHudTextures() {
    int slot = AddTxdSlot("hud");
    LoadTxd(slot, "MODELS\\HUD.TXD");
    AddTxdRef(slot);
    PushCurrentTxd();
    SetCurrentTxd(slot);
    for (int i = 0; i < 6; i++)
        gHudSprites[i].Func_7569f0(gHudSpriteNames[i].name, gHudSpriteNames[i].mask);
    PopCurrentTxd();
    Func_5948e0();
}

// ---- 0x5d7d50: temporary collision models (spheres 0x41aa60/0x41aa80, boxes 0x40ffa0/0x4100c0,
// data allocation 0x41a600 on the col models at 0x9e0... ). Transcribed literally (stack temporaries
// in frame[], helper classes as placeholders), behaviour, not matched.
struct T5d7d50_40ffa0 {
    void Call(int,int); // 0x40ffa0
};
struct T5d7d50_4100c0 {
    void Call(int,int); // 0x4100c0
};
struct T5d7d50_41a600 {
    void Call(int,int,int,int,int,int); // 0x41a600
};
struct T5d7d50_41aa60 {
    void Call(float,int); // 0x41aa60
};
struct T5d7d50_41aa80 {
    void Call(float,int,int,int,int); // 0x41aa80
};
extern char gO_9e057c[]; // 0x9e057c
extern char gO_9e0594[]; // 0x9e0594
extern unsigned char gB_9e05a4; // 0x9e05a4
extern char gO_9e05b0[]; // 0x9e05b0
extern char gO_9e05c8[]; // 0x9e05c8
extern unsigned char gB_9e05d8; // 0x9e05d8
extern char gO_9e05e0[]; // 0x9e05e0
extern char gO_9e05f8[]; // 0x9e05f8
extern unsigned char gB_9e0608; // 0x9e0608
extern char gO_9e0610[]; // 0x9e0610
extern char gO_9e0628[]; // 0x9e0628
extern unsigned char gB_9e0638; // 0x9e0638
extern char gO_9e0640[]; // 0x9e0640
extern char gO_9e0658[]; // 0x9e0658
extern unsigned char gB_9e0668; // 0x9e0668
extern char gO_9e0670[]; // 0x9e0670
extern char gO_9e0688[]; // 0x9e0688
extern unsigned char gB_9e0698; // 0x9e0698
extern char gO_9e0970[]; // 0x9e0970
extern char gO_9e0988[]; // 0x9e0988
extern unsigned char gB_9e0998; // 0x9e0998
extern int gD_9e099c; // 0x9e099c
extern char gO_9e09a0[]; // 0x9e09a0
extern char gO_9e09b8[]; // 0x9e09b8
extern unsigned char gB_9e09c8; // 0x9e09c8
extern int gD_9e09cc; // 0x9e09cc
extern char gO_9e09d0[]; // 0x9e09d0
extern char gO_9e09e8[]; // 0x9e09e8
extern unsigned char gB_9e09f8; // 0x9e09f8
extern int gD_9e09fc; // 0x9e09fc
extern char gO_9e0a00[]; // 0x9e0a00
extern char gO_9e0a18[]; // 0x9e0a18
extern unsigned char gB_9e0a28; // 0x9e0a28
extern int gD_9e0a2c; // 0x9e0a2c
extern char gO_9e0a30[]; // 0x9e0a30
extern char gO_9e0a48[]; // 0x9e0a48
extern unsigned char gB_9e0a58; // 0x9e0a58
extern int gD_9e0a5c; // 0x9e0a5c
extern char gO_9e0a60[]; // 0x9e0a60
extern char gO_9e0a78[]; // 0x9e0a78
extern unsigned char gB_9e0a88; // 0x9e0a88
extern int gD_9e0a8c; // 0x9e0a8c
extern char gO_9e0a90[]; // 0x9e0a90
extern char gO_9e0aa8[]; // 0x9e0aa8
extern unsigned char gB_9e0ab8; // 0x9e0ab8
extern int gD_9e0abc; // 0x9e0abc
extern char gO_9e0ac0[]; // 0x9e0ac0
extern char gO_9e0ad8[]; // 0x9e0ad8
extern unsigned char gB_9e0ae8; // 0x9e0ae8
extern int gD_9e0aec; // 0x9e0aec
extern char gO_9e0af0[]; // 0x9e0af0
extern char gO_9e0b08[]; // 0x9e0b08
extern unsigned char gB_9e0b18; // 0x9e0b18
extern int gD_9e0b1c; // 0x9e0b1c
extern char gO_9e0b20[]; // 0x9e0b20
extern char gO_9e0b38[]; // 0x9e0b38
extern unsigned char gB_9e0b48; // 0x9e0b48
extern int gD_9e0b4c; // 0x9e0b4c
extern int gD_9e0b50; // 0x9e0b50
extern int gD_9e0b54; // 0x9e0b54
extern int gD_9e0b58; // 0x9e0b58
extern int gD_9e0b5c; // 0x9e0b5c
extern int gD_9e0b60; // 0x9e0b60
extern int gD_9e0b64; // 0x9e0b64
extern float gF_9e0b74; // 0x9e0b74
#define LF(o) (*(float*)(frame + 0x100 - (o)))
#define LD(o) (*(int*)(frame + 0x100 - (o)))

// 0x5d7d50
void Func_5d7d50() {
    char frame[0x100];
    LF(0xc) = 0.0f;
    LF(0x8) = 0.0f;
    LF(0x4) = 0.0f;
    ((T5d7d50_41aa60*)(gO_9e0594))->Call(2.0f, (int)(frame + 0x100 - 0xc));
    LF(0xc) = 2.0f;
    LF(0x8) = 2.0f;
    LF(0x4) = 2.0f;
    LF(0x18) = -2.0f;
    LF(0x14) = -2.0f;
    LF(0x10) = -2.0f;
    ((T5d7d50_40ffa0*)(gO_9e057c))->Call((int)(frame + 0x100 - 0x18), (int)(frame + 0x100 - 0xc));
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    gB_9e05a4 = 0;
    ((T5d7d50_41aa60*)(gO_9e05c8))->Call(2.0f, (int)(frame + 0x100 - 0x18));
    LF(0x18) = 2.0f;
    LF(0x14) = 2.0f;
    LF(0x10) = 2.0f;
    LF(0xc) = -2.0f;
    LF(0x8) = -2.0f;
    LF(0x4) = -2.0f;
    ((T5d7d50_40ffa0*)(gO_9e05b0))->Call((int)(frame + 0x100 - 0xc), (int)(frame + 0x100 - 0x18));
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    gB_9e05d8 = 0;
    ((T5d7d50_41aa60*)(gO_9e05f8))->Call(2.0f, (int)(frame + 0x100 - 0x18));
    LF(0x18) = 2.0f;
    LF(0x14) = 2.0f;
    LF(0x10) = 2.0f;
    LF(0xc) = -2.0f;
    LF(0x8) = -2.0f;
    LF(0x4) = -2.0f;
    ((T5d7d50_40ffa0*)(gO_9e05e0))->Call((int)(frame + 0x100 - 0xc), (int)(frame + 0x100 - 0x18));
    gB_9e0608 = 0;
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa60*)(gO_9e0628))->Call(2.0f, (int)(frame + 0x100 - 0x18));
    LF(0x18) = 2.0f;
    LF(0x14) = 2.0f;
    LF(0x10) = 2.0f;
    LF(0xc) = -2.0f;
    LF(0x8) = -2.0f;
    LF(0x4) = -2.0f;
    ((T5d7d50_40ffa0*)(gO_9e0610))->Call((int)(frame + 0x100 - 0xc), (int)(frame + 0x100 - 0x18));
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    gB_9e0638 = 0;
    ((T5d7d50_41aa60*)(gO_9e0658))->Call(2.0f, (int)(frame + 0x100 - 0x18));
    LF(0x18) = 2.0f;
    LF(0x14) = 2.0f;
    LF(0x10) = 2.0f;
    LF(0xc) = -2.0f;
    LF(0x8) = -2.0f;
    LF(0x4) = -2.0f;
    ((T5d7d50_40ffa0*)(gO_9e0640))->Call((int)(frame + 0x100 - 0xc), (int)(frame + 0x100 - 0x18));
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    gB_9e0668 = 0;
    ((T5d7d50_41aa60*)(gO_9e0688))->Call(2.0f, (int)(frame + 0x100 - 0x18));
    LF(0x18) = 2.0f;
    LF(0x14) = 2.0f;
    LF(0x10) = 2.0f;
    LF(0xc) = -2.0f;
    LF(0x8) = -2.0f;
    LF(0x4) = -2.0f;
    ((T5d7d50_40ffa0*)(gO_9e0670))->Call((int)(frame + 0x100 - 0xc), (int)(frame + 0x100 - 0x18));
    gB_9e0698 = 0;
    ((T5d7d50_41a600*)(gO_9e0970))->Call(0x3, 0, 0x2, 0, 0, 0);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = -0.19999998807907104f;
    ((T5d7d50_41aa80*)((*(int*)((char*)(gD_9e099c) + 0x8))))->Call(0.3499999940395355f, (int)(frame + 0x100 - 0x18), 0x3e, 0, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.20000004768371582f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e099c) + 0x8))) + 0x14)))->Call(0.3499999940395355f, (int)(frame + 0x100 - 0x18), 0x3e, 0x1, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.6000000238418579f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e099c) + 0x8))) + 0x28)))->Call(0.3499999940395355f, (int)(frame + 0x100 - 0x18), 0x3e, 0x2, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = -1.0f;
    LF(0xc) = 0.0f;
    LF(0x8) = 0.0f;
    LF(0x4) = 0.0f;
    ((T5d7d50_4100c0*)((*(int*)((char*)(gD_9e099c) + 0x10))))->Call((int)(frame + 0x100 - 0xc), (int)(frame + 0x100 - 0x18));
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 1.0f;
    LF(0xc) = 0.0f;
    LF(0x8) = 0.0f;
    LF(0x4) = 0.0f;
    ((T5d7d50_4100c0*)((int)((char*)((*(int*)((char*)(gD_9e099c) + 0x10))) + 0x20)))->Call((int)(frame + 0x100 - 0xc), (int)(frame + 0x100 - 0x18));
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    (*(unsigned char*)((char*)(gD_9e099c) + 0x6)) = 0;
    ((T5d7d50_41aa60*)(gO_9e0988))->Call(1.0f, (int)(frame + 0x100 - 0x18));
    LF(0x18) = 0.3499999940395355f;
    LF(0x14) = 0.3499999940395355f;
    LF(0x10) = 0.949999988079071f;
    LF(0xc) = -0.3499999940395355f;
    LF(0x8) = -0.3499999940395355f;
    LF(0x4) = -1.0f;
    ((T5d7d50_40ffa0*)(gO_9e0970))->Call((int)(frame + 0x100 - 0xc), (int)(frame + 0x100 - 0x18));
    gB_9e0998 = 0;
    ((T5d7d50_41a600*)(gO_9e09a0))->Call(0x9, 0, 0x2, 0, 0, 0);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = -0.19999998807907104f;
    ((T5d7d50_41aa80*)((*(int*)((char*)(gD_9e09cc) + 0x8))))->Call(0.3499999940395355f, (int)(frame + 0x100 - 0x18), 0x3e, 0, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.20000004768371582f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e09cc) + 0x8))) + 0x14)))->Call(0.3499999940395355f, (int)(frame + 0x100 - 0x18), 0x3e, 0x1, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.6000000238418579f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e09cc) + 0x8))) + 0x28)))->Call(0.3499999940395355f, (int)(frame + 0x100 - 0x18), 0x3e, 0x2, 0xff);
    LF(0x18) = 0.18000000715255737f;
    LF(0x14) = 0.3499999940395355f;
    LF(0x10) = 0.75f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e09cc) + 0x8))) + 0x3c)))->Call(0.12999999523162842f, (int)(frame + 0x100 - 0x18), 0x3e, 0x6, 0xff);
    LF(0x18) = 0.18000000715255737f;
    LF(0x14) = 0.5f;
    LF(0x10) = 0.75f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e09cc) + 0x8))) + 0x50)))->Call(0.12999999523162842f, (int)(frame + 0x100 - 0x18), 0x3e, 0x6, 0xff);
    LF(0x18) = -0.18000000715255737f;
    LF(0x14) = 0.3499999940395355f;
    LF(0x10) = 0.75f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e09cc) + 0x8))) + 0x64)))->Call(0.12999999523162842f, (int)(frame + 0x100 - 0x18), 0x3e, 0x5, 0xff);
    LF(0x18) = -0.18000000715255737f;
    LF(0x14) = 0.5f;
    LF(0x10) = 0.75f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e09cc) + 0x8))) + 0x78)))->Call(0.12999999523162842f, (int)(frame + 0x100 - 0x18), 0x3e, 0x5, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.5f;
    LF(0x10) = 0.4500000476837158f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e09cc) + 0x8))) + 0x8c)))->Call(0.20000000298023224f, (int)(frame + 0x100 - 0x18), 0x3e, 0x8, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.550000011920929f;
    LF(0x10) = 0.20000004768371582f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e09cc) + 0x8))) + 0xa0)))->Call(0.3499999940395355f, (int)(frame + 0x100 - 0x18), 0x3e, 0x4, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = -1.0f;
    LF(0xc) = 0.0f;
    LF(0x8) = 0.0f;
    LF(0x4) = 0.0f;
    ((T5d7d50_4100c0*)((*(int*)((char*)(gD_9e09cc) + 0x10))))->Call((int)(frame + 0x100 - 0xc), (int)(frame + 0x100 - 0x18));
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 1.0f;
    LF(0xc) = 0.0f;
    LF(0x8) = 0.0f;
    LF(0x4) = 0.0f;
    ((T5d7d50_4100c0*)((int)((char*)((*(int*)((char*)(gD_9e09cc) + 0x10))) + 0x20)))->Call((int)(frame + 0x100 - 0xc), (int)(frame + 0x100 - 0x18));
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    (*(unsigned char*)((char*)(gD_9e09cc) + 0x6)) = 0;
    ((T5d7d50_41aa60*)(gO_9e09b8))->Call(1.0f, (int)(frame + 0x100 - 0x18));
    LF(0x18) = 0.3499999940395355f;
    LF(0x14) = 0.8999999761581421f;
    LF(0x10) = 0.949999988079071f;
    LF(0xc) = -0.3499999940395355f;
    LF(0x8) = -0.3499999940395355f;
    LF(0x4) = -1.0f;
    ((T5d7d50_40ffa0*)(gO_9e09a0))->Call((int)(frame + 0x100 - 0xc), (int)(frame + 0x100 - 0x18));
    gB_9e09c8 = 0;
    ((T5d7d50_41a600*)(gO_9e09d0))->Call(0x3, 0, 0, 0, 0, 0);
    LF(0x18) = 0.0f;
    LF(0x14) = -0.25f;
    LF(0x10) = -0.3499999940395355f;
    ((T5d7d50_41aa80*)((*(int*)((char*)(gD_9e09fc) + 0x8))))->Call(0.15000000596046448f, (int)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = -0.949999988079071f;
    LF(0x10) = -0.3499999940395355f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e09fc) + 0x8))) + 0x14)))->Call(0.15000000596046448f, (int)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = -0.6000000238418579f;
    LF(0x10) = 0.25f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e09fc) + 0x8))) + 0x28)))->Call(0.25f, (int)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = -0.6000000238418579f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa60*)(gO_9e09e8))->Call(1.5f, (int)(frame + 0x100 - 0x18));
    LF(0x18) = 0.30000001192092896f;
    LF(0x14) = -1.2000000476837158f;
    LF(0x10) = 0.6000000238418579f;
    LF(0xc) = -0.30000001192092896f;
    LF(0x8) = 0.0f;
    LF(0x4) = -0.6000000238418579f;
    ((T5d7d50_40ffa0*)(gO_9e09d0))->Call((int)(frame + 0x100 - 0xc), (int)(frame + 0x100 - 0x18));
    gB_9e09f8 = 0;
    ((T5d7d50_41a600*)(gO_9e0a00))->Call(0x4, 0, 0, 0, 0, 0);
    LF(0x18) = 0.8500000238418579f;
    LF(0x14) = -0.05000000074505806f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((*(int*)((char*)(gD_9e0a2c) + 0x8))))->Call(0.15000000596046448f, (int)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = 0.4000000059604645f;
    LF(0x14) = 0.05000000074505806f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e0a2c) + 0x8))) + 0x14)))->Call(0.15000000596046448f, (int)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = -0.4000000059604645f;
    LF(0x14) = 0.05000000074505806f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e0a2c) + 0x8))) + 0x28)))->Call(0.15000000596046448f, (int)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = -0.8500000238418579f;
    LF(0x14) = -0.05000000074505806f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e0a2c) + 0x8))) + 0x3c)))->Call(0.15000000596046448f, (int)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa60*)(gO_9e0a18))->Call(2.200000047683716f, (int)(frame + 0x100 - 0x18));
    LF(0x18) = 1.2000000476837158f;
    LF(0x14) = 0.30000001192092896f;
    LF(0x10) = 0.20000000298023224f;
    LF(0xc) = -1.2000000476837158f;
    LF(0x8) = -0.30000001192092896f;
    LF(0x4) = -0.20000000298023224f;
    ((T5d7d50_40ffa0*)(gO_9e0a00))->Call((int)(frame + 0x100 - 0xc), (int)(frame + 0x100 - 0x18));
    gB_9e0a28 = 0;
    ((T5d7d50_41a600*)(gO_9e0a30))->Call(0x4, 0, 0, 0, 0, 0);
    LF(0x18) = 0.15000000596046448f;
    LF(0x14) = 0.44999998807907104f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((*(int*)((char*)(gD_9e0a5c) + 0x8))))->Call(0.15000000596046448f, (int)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = 0.15000000596046448f;
    LF(0x14) = -0.44999998807907104f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e0a5c) + 0x8))) + 0x14)))->Call(0.15000000596046448f, (int)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = -0.15000000596046448f;
    LF(0x14) = -0.44999998807907104f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e0a5c) + 0x8))) + 0x28)))->Call(0.15000000596046448f, (int)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = -0.15000000596046448f;
    LF(0x14) = 0.44999998807907104f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e0a5c) + 0x8))) + 0x3c)))->Call(0.15000000596046448f, (int)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa60*)(gO_9e0a48))->Call(1.399999976158142f, (int)(frame + 0x100 - 0x18));
    LF(0x18) = 0.30000001192092896f;
    LF(0x14) = 0.6000000238418579f;
    LF(0x10) = 0.15000000596046448f;
    LF(0xc) = -0.30000001192092896f;
    LF(0x8) = -0.6000000238418579f;
    LF(0x4) = -0.15000000596046448f;
    ((T5d7d50_40ffa0*)(gO_9e0a30))->Call((int)(frame + 0x100 - 0xc), (int)(frame + 0x100 - 0x18));
    gB_9e0a58 = 0;
    ((T5d7d50_41a600*)(gO_9e0a60))->Call(0x4, 0, 0, 0, 0, 0);
    LF(0x18) = -0.4000000059604645f;
    LF(0x14) = 0.10000000149011612f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((*(int*)((char*)(gD_9e0a8c) + 0x8))))->Call(0.20000000298023224f, (int)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = -0.4000000059604645f;
    LF(0x14) = 0.8999999761581421f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e0a8c) + 0x8))) + 0x14)))->Call(0.20000000298023224f, (int)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = 0.4000000059604645f;
    LF(0x14) = 0.10000000149011612f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e0a8c) + 0x8))) + 0x28)))->Call(0.20000000298023224f, (int)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = 0.4000000059604645f;
    LF(0x14) = 0.8999999761581421f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e0a8c) + 0x8))) + 0x3c)))->Call(0.20000000298023224f, (int)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.5f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa60*)(gO_9e0a78))->Call(1.7000000476837158f, (int)(frame + 0x100 - 0x18));
    LF(0x18) = 0.699999988079071f;
    LF(0x14) = 1.2000000476837158f;
    LF(0x10) = 0.30000001192092896f;
    LF(0xc) = -0.699999988079071f;
    LF(0x8) = -0.20000000298023224f;
    LF(0x4) = -0.30000001192092896f;
    ((T5d7d50_40ffa0*)(gO_9e0a60))->Call((int)(frame + 0x100 - 0xc), (int)(frame + 0x100 - 0x18));
    gB_9e0a88 = 0;
    ((T5d7d50_41a600*)(gO_9e0a90))->Call(0x4, 0, 0, 0, 0, 0);
    LF(0x18) = -0.4000000059604645f;
    LF(0x14) = -0.10000000149011612f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((*(int*)((char*)(gD_9e0abc) + 0x8))))->Call(0.20000000298023224f, (int)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = -0.4000000059604645f;
    LF(0x14) = -0.6000000238418579f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e0abc) + 0x8))) + 0x14)))->Call(0.20000000298023224f, (int)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = 0.4000000059604645f;
    LF(0x14) = -0.10000000149011612f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e0abc) + 0x8))) + 0x28)))->Call(0.20000000298023224f, (int)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = 0.4000000059604645f;
    LF(0x14) = -0.6000000238418579f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e0abc) + 0x8))) + 0x3c)))->Call(0.20000000298023224f, (int)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = -0.4000000059604645f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa60*)(gO_9e0aa8))->Call(1.399999976158142f, (int)(frame + 0x100 - 0x18));
    LF(0x18) = 0.699999988079071f;
    LF(0x14) = 0.20000000298023224f;
    LF(0x10) = 0.30000001192092896f;
    LF(0xc) = -0.699999988079071f;
    LF(0x8) = -0.8999999761581421f;
    LF(0x4) = -0.30000001192092896f;
    ((T5d7d50_40ffa0*)(gO_9e0a90))->Call((int)(frame + 0x100 - 0xc), (int)(frame + 0x100 - 0x18));
    gB_9e0ab8 = 0;
    ((T5d7d50_41a600*)(gO_9e0ac0))->Call(0x2, 0, 0, 0, 0, 0);
    LF(0x18) = -0.30000001192092896f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((*(int*)((char*)(gD_9e0aec) + 0x8))))->Call(0.3499999940395355f, (int)(frame + 0x100 - 0x18), 0x3c, 0, 0xff);
    LF(0x18) = 0.30000001192092896f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e0aec) + 0x8))) + 0x14)))->Call(0.3499999940395355f, (int)(frame + 0x100 - 0x18), 0x3c, 0, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa60*)(gO_9e0ad8))->Call(1.399999976158142f, (int)(frame + 0x100 - 0x18));
    LF(0x18) = 0.699999988079071f;
    LF(0x14) = 0.4000000059604645f;
    LF(0x10) = 0.4000000059604645f;
    LF(0xc) = -0.699999988079071f;
    LF(0x8) = -0.4000000059604645f;
    LF(0x4) = -0.4000000059604645f;
    ((T5d7d50_40ffa0*)(gO_9e0ac0))->Call((int)(frame + 0x100 - 0xc), (int)(frame + 0x100 - 0x18));
    gB_9e0ae8 = 0;
    ((T5d7d50_41a600*)(gO_9e0af0))->Call(0x2, 0, 0, 0, 0, 0);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((*(int*)((char*)(gD_9e0b1c) + 0x8))))->Call(0.20000000298023224f, (int)(frame + 0x100 - 0x18), 0x3e, 0, 0xff);
    LF(0x18) = 0.800000011920929f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e0b1c) + 0x8))) + 0x14)))->Call(0.20000000298023224f, (int)(frame + 0x100 - 0x18), 0x3e, 0, 0xff);
    LF(0x18) = 0.4000000059604645f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa60*)(gO_9e0b08))->Call(0.699999988079071f, (int)(frame + 0x100 - 0x18));
    LF(0x18) = 1.100000023841858f;
    LF(0x14) = 0.30000001192092896f;
    LF(0x10) = 0.30000001192092896f;
    LF(0xc) = -0.30000001192092896f;
    LF(0x8) = -0.30000001192092896f;
    LF(0x4) = -0.30000001192092896f;
    ((T5d7d50_40ffa0*)(gO_9e0af0))->Call((int)(frame + 0x100 - 0xc), (int)(frame + 0x100 - 0x18));
    gB_9e0b18 = 0;
    ((T5d7d50_41a600*)(gO_9e0b20))->Call(0x2, 0, 0, 0, 0, 0);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((*(int*)((char*)(gD_9e0b4c) + 0x8))))->Call(0.15000000596046448f, (int)(frame + 0x100 - 0x18), 0x3e, 0, 0xff);
    LF(0x18) = 0.5f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((int)((char*)((*(int*)((char*)(gD_9e0b4c) + 0x8))) + 0x14)))->Call(0.15000000596046448f, (int)(frame + 0x100 - 0x18), 0x3e, 0, 0xff);
    LF(0x18) = 0.25f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa60*)(gO_9e0b38))->Call(0.5f, (int)(frame + 0x100 - 0x18));
    LF(0x18) = 0.699999988079071f;
    LF(0x14) = 0.20000000298023224f;
    LF(0x10) = 0.20000000298023224f;
    LF(0xc) = -0.20000000298023224f;
    LF(0x8) = -0.20000000298023224f;
    LF(0x4) = -0.20000000298023224f;
    ((T5d7d50_40ffa0*)(gO_9e0b20))->Call((int)(frame + 0x100 - 0xc), (int)(frame + 0x100 - 0x18));
    gF_9e0b74 = 0.25f;
    gB_9e0b48 = 0;
    LF(0xc) = -0.25f;
    LF(0x8) = -0.25f;
    LF(0x4) = -0.25f;
    gD_9e0b50 = LD(0xc);
    gD_9e0b54 = LD(0x8);
    LF(0xc) = 0.25f;
    LF(0x8) = 0.25f;
    LF(0x4) = 0.25f;
    gD_9e0b58 = LD(0x4);
    gD_9e0b5c = LD(0xc);
    gD_9e0b60 = LD(0x8);
    gD_9e0b64 = LD(0x4);
}

// Ped stats (DATA\PEDSTATS.DAT): 43 entries of 0x34 bytes; pointer at 0xc98f84. Layout by offset.
struct CEntry_5dd1c0 {
    int field_0;               // +0x0: index
    char name[0x18];           // +0x4
    float field_1c;            // +0x1c
    float field_20;            // +0x20
    unsigned char field_24[4]; // +0x24
    float field_28;            // +0x28
    float field_2c;            // +0x2c
    short field_30;            // +0x30
    unsigned char field_32;    // +0x32
    char pad_33;
};
extern CEntry_5dd1c0* gEntries_c98f84; // 0xc98f84
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int   FileClose(FILE* f);                           // 0x548970
char* LoadLine(FILE* f);                            // 0x547000
// reads DATA\PEDSTATS.DAT into the ped stats entries
// 0x5d8d50
void Func_5d8d50() {
    char name[0x20];
    float f1c, f20, f28, f2c;
    int b24, b25, b26, b27, w30, b32;
    FILE* f = FileOpen("DATA\\PEDSTATS.DAT", "r");
    int i = 0;
    for (char* line = LoadLine(f); line; line = LoadLine(f)) {
        if (line[0] == '#' || line[0] == 0)
            continue;
        sscanf(line, "%s %f %f %d %d %d %d %f %f %d %d", name, &f1c, &f20, &b24, &b25, &b26, &b27, &f28, &f2c, &w30, &b32);
        gEntries_c98f84[i].field_0 = i;
        strcpy(gEntries_c98f84[i].name, name);
        gEntries_c98f84[i].field_1c = f1c;
        gEntries_c98f84[i].field_20 = f20;
        gEntries_c98f84[i].field_24[0] = (unsigned char)b24;
        gEntries_c98f84[i].field_24[1] = (unsigned char)b25;
        gEntries_c98f84[i].field_24[2] = (unsigned char)b26;
        gEntries_c98f84[i].field_24[3] = (unsigned char)b27;
        gEntries_c98f84[i].field_28 = f28;
        gEntries_c98f84[i].field_2c = f2c;
        gEntries_c98f84[i].field_30 = (short)w30;
        gEntries_c98f84[i].field_32 = (unsigned char)b32;
        i++;
    }
    FileClose(f);
}

// ---- decision makers (see 0x5dcab0)
struct CDecision_5dcab0 {               // 0x3c bytes: 6 responses
    CDecision_5dcab0();
    void Reset();
    void FromArrays(const int* tasks, const float* probs, const int* flags, const float* unused);
    void Set(const CDecision_5dcab0* src);
    int types[6];                      // +0x0
    unsigned char probs[6][4];         // +0x18
    unsigned char flags[6][2];         // +0x30
};
struct CDecisionMaker_46a130 { CDecisionMaker_46a130(); ~CDecisionMaker_46a130(); CDecision_5dcab0 decisions[41]; };
struct CDecisionMakers_5dcab0 {
    CDecisionMakers_5dcab0();
    void LoadEventMap(int* map, const char* name);                       // 0x5d8ea0
    void Func_61cb60();                                                  // 0x61cb60
    void Remove(int i);                                                  // 0x6208d0
    int  Add(const CDecision_5dcab0* src, unsigned char type, bool group); // 0x6235b0
    int field_0;                       // +0x0: count
    CDecisionMaker_46a130 makers[20];  // +0x4
    int eventMap[96];                  // +0xc034: event -> decision index (PedEvent.txt)
    CDecisionMaker_46a130 defaults[5]; // +0xc1b4
};
extern CDecisionMakers_5dcab0* gDecisionMakers_c97e78; // 0xc97e78
extern unsigned char g_c97e28[20]; // 0xc97e28: type of each maker
extern unsigned char g_c97e64[20]; // 0xc97e64: slot used
bool  FileReadLine(FILE* f, char* buf, int size);    // 0x548950
void  SetWorkDir(const char* dir);                  // 0x548760
// event name -> index map from data\\decision\\<name>
// 0x5d8ea0
void CDecisionMakers_5dcab0::LoadEventMap(int* map, const char* name) {
    char line[0x100], word[0x100];
    memset(map, 0, 0x180);
    SetWorkDir("");
    SetWorkDir("data\\decision\\");
    FILE* f = FileOpen(name, "r");
    SetWorkDir("");
    int n = 0;
    while (FileReadLine(f, line, 0x100)) {
        if (line[0] == 0 || line[0] == '\n')
            continue;
        int idx;
        sscanf(line, "%s %d", word, &idx);
        map[idx] = n++;
    }
    FileClose(f);
}

// ---- 0x5d8f70: DATA\\TIMECYC.DAT, 23 weathers x 8 hours per field (arrays [hour][weather]).
extern unsigned char gTimeCyc_c0f5d8[8][23]; // 0xc0f5d8
extern unsigned char gTimeCyc_c0f520[8][23]; // 0xc0f520
extern unsigned char gTimeCyc_c0f468[8][23]; // 0xc0f468
extern unsigned char gTimeCyc_c0f3b0[8][23]; // 0xc0f3b0
extern unsigned char gTimeCyc_c0f2f8[8][23]; // 0xc0f2f8
extern unsigned char gTimeCyc_c0f240[8][23]; // 0xc0f240
extern unsigned char gTimeCyc_c0f188[8][23]; // 0xc0f188
extern unsigned char gTimeCyc_c0f0d0[8][23]; // 0xc0f0d0
extern unsigned char gTimeCyc_c0f018[8][23]; // 0xc0f018
extern unsigned char gTimeCyc_c0ef60[8][23]; // 0xc0ef60
extern unsigned char gTimeCyc_c0eea8[8][23]; // 0xc0eea8
extern unsigned char gTimeCyc_c0edf0[8][23]; // 0xc0edf0
extern unsigned char gTimeCyc_c0ed38[8][23]; // 0xc0ed38
extern unsigned char gTimeCyc_c0ec80[8][23]; // 0xc0ec80
extern unsigned char gTimeCyc_c0ebc8[8][23]; // 0xc0ebc8
extern unsigned char gTimeCyc_c0eb10[8][23]; // 0xc0eb10
extern unsigned char gTimeCyc_c0ea58[8][23]; // 0xc0ea58
extern unsigned char gTimeCyc_c0e9a0[8][23]; // 0xc0e9a0
extern unsigned char gTimeCyc_c0e8e8[8][23]; // 0xc0e8e8
extern unsigned char gTimeCyc_c0e830[8][23]; // 0xc0e830
extern unsigned char gTimeCyc_c0e778[8][23]; // 0xc0e778
extern unsigned char gTimeCyc_c0e6c0[8][23]; // 0xc0e6c0
extern unsigned char gTimeCyc_c0e608[8][23]; // 0xc0e608
extern unsigned char gTimeCyc_c0e550[8][23]; // 0xc0e550
extern short gTimeCyc_c0e3e0[8][23]; // 0xc0e3e0
extern short gTimeCyc_c0e270[8][23]; // 0xc0e270
extern unsigned char gTimeCyc_c0e1b8[8][23]; // 0xc0e1b8
extern unsigned char gTimeCyc_c0e100[8][23]; // 0xc0e100
extern unsigned char gTimeCyc_c0e048[8][23]; // 0xc0e048
extern unsigned char gTimeCyc_c0df90[8][23]; // 0xc0df90
extern unsigned char gTimeCyc_c0ded8[8][23]; // 0xc0ded8
extern unsigned char gTimeCyc_c0de20[8][23]; // 0xc0de20
extern unsigned char gTimeCyc_c0dd68[8][23]; // 0xc0dd68
extern unsigned char gTimeCyc_c0dcb0[8][23]; // 0xc0dcb0
extern unsigned char gTimeCyc_c0dbf8[8][23]; // 0xc0dbf8
extern unsigned char gTimeCyc_c0db40[8][23]; // 0xc0db40
extern unsigned char gTimeCyc_c0da88[8][23]; // 0xc0da88
extern unsigned char gTimeCyc_c0d9d0[8][23]; // 0xc0d9d0
extern unsigned char gTimeCyc_c0d918[8][23]; // 0xc0d918
extern unsigned char gTimeCyc_c0d860[8][23]; // 0xc0d860
extern unsigned char gTimeCyc_c0d6f0[8][23]; // 0xc0d6f0
extern unsigned char gTimeCyc_c0d638[8][23]; // 0xc0d638
extern unsigned char gTimeCyc_c0d580[8][23]; // 0xc0d580
extern unsigned char gTimeCyc_c0d7a8[8][23]; // 0xc0d7a8
extern unsigned char gTimeCyc_c0d4c8[8][23]; // 0xc0d4c8
extern unsigned char gTimeCyc_c0d410[8][23]; // 0xc0d410
extern unsigned char gTimeCyc_c0d358[8][23]; // 0xc0d358
extern unsigned char gTimeCyc_c0d2a0[8][23]; // 0xc0d2a0
extern unsigned char gTimeCyc_c0d1e8[8][23]; // 0xc0d1e8
extern float gTimeCycVec_c0f74c[3]; // 0xc0f74c: direction from the two angles below, normalised
extern int g_c0d060;                // 0xc0d060
extern int g_c0f694;                // 0xc0f694

// 0x5d8f70
void Func_5d8f70(int) {
    SetWorkDir("DATA");
    FILE* f = FileOpen("TIMECYC.DAT", "rb");
    SetWorkDir("");
    for (int w = 0; w < 23; w++) {
        for (int h = 0; h < 8; h++) {
            char* line;
            for (line = LoadLine(f); line && (line[0] == '/' || line[0] == 0); line = LoadLine(f))
                ;
            int v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14, v15, v16, v17, v18, v19, v20, v24, v25, v26, v30, v31, v32, v33, v34, v35, v49, v50;
            float v21, v22, v23, v27, v28, v29, v36, v37, v38, v39, v40, v41, v42, v43, v44, v45, v46, v47, v48, v51;
            sscanf(line, "%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %f %f %f %d %d %d %f %f %f %d %d %d %d %d %d %f %f %f %f  %f %f %f %f  %f %f %f %f %f %d %d %f",
                   &v0, &v1, &v2, &v3, &v4, &v5, &v6, &v7, &v8, &v9, &v10, &v11, &v12, &v13, &v14, &v15, &v16, &v17, &v18, &v19, &v20, &v21, &v22, &v23, &v24, &v25, &v26, &v27, &v28, &v29, &v30, &v31, &v32, &v33, &v34, &v35, &v36, &v37, &v38, &v39, &v40, &v41, &v42, &v43, &v44, &v45, &v46, &v47, &v48, &v49, &v50, &v51);
            gTimeCyc_c0f5d8[h][w] = (unsigned char)v0;
            gTimeCyc_c0f520[h][w] = (unsigned char)v1;
            gTimeCyc_c0f468[h][w] = (unsigned char)v2;
            gTimeCyc_c0f3b0[h][w] = (unsigned char)v3;
            gTimeCyc_c0f2f8[h][w] = (unsigned char)v4;
            gTimeCyc_c0f240[h][w] = (unsigned char)v5;
            gTimeCyc_c0f188[h][w] = (unsigned char)v9;
            gTimeCyc_c0f0d0[h][w] = (unsigned char)v10;
            gTimeCyc_c0f018[h][w] = (unsigned char)v11;
            gTimeCyc_c0ef60[h][w] = (unsigned char)v12;
            gTimeCyc_c0eea8[h][w] = (unsigned char)v13;
            gTimeCyc_c0edf0[h][w] = (unsigned char)v14;
            gTimeCyc_c0ed38[h][w] = (unsigned char)v15;
            gTimeCyc_c0ec80[h][w] = (unsigned char)v16;
            gTimeCyc_c0ebc8[h][w] = (unsigned char)v17;
            gTimeCyc_c0eb10[h][w] = (unsigned char)v18;
            gTimeCyc_c0ea58[h][w] = (unsigned char)v19;
            gTimeCyc_c0e9a0[h][w] = (unsigned char)v20;
            gTimeCyc_c0e8e8[h][w] = (unsigned char)(int)(v21 * 10.0 + 0.5);
            gTimeCyc_c0e830[h][w] = (unsigned char)(int)(v22 * 10.0 + 0.5);
            gTimeCyc_c0e778[h][w] = (unsigned char)(int)(v23 * 10.0 + 0.5);
            gTimeCyc_c0e6c0[h][w] = (unsigned char)v24;
            gTimeCyc_c0e608[h][w] = (unsigned char)v25;
            gTimeCyc_c0e550[h][w] = (unsigned char)v26;
            gTimeCyc_c0e3e0[h][w] = (short)(int)v27;
            gTimeCyc_c0e270[h][w] = (short)(int)v28;
            gTimeCyc_c0e1b8[h][w] = (unsigned char)(int)(v29 * 10.0 + 0.5);
            gTimeCyc_c0e100[h][w] = (unsigned char)v30;
            gTimeCyc_c0e048[h][w] = (unsigned char)v31;
            gTimeCyc_c0df90[h][w] = (unsigned char)v32;
            gTimeCyc_c0ded8[h][w] = (unsigned char)v33;
            gTimeCyc_c0de20[h][w] = (unsigned char)v34;
            gTimeCyc_c0dd68[h][w] = (unsigned char)v35;
            gTimeCyc_c0dcb0[h][w] = (unsigned char)(int)v36;
            gTimeCyc_c0dbf8[h][w] = (unsigned char)(int)v37;
            gTimeCyc_c0db40[h][w] = (unsigned char)(int)v38;
            gTimeCyc_c0da88[h][w] = (unsigned char)(int)v39;
            gTimeCyc_c0d9d0[h][w] = (unsigned char)(int)v41;
            gTimeCyc_c0d918[h][w] = (unsigned char)(int)v42;
            gTimeCyc_c0d860[h][w] = (unsigned char)(int)v43;
            gTimeCyc_c0d6f0[h][w] = (unsigned char)(int)v45;
            gTimeCyc_c0d638[h][w] = (unsigned char)(int)v46;
            gTimeCyc_c0d580[h][w] = (unsigned char)(int)v47;
            gTimeCyc_c0d7a8[h][w] = (unsigned char)(int)(v40 * 2.0);
            gTimeCyc_c0d4c8[h][w] = (unsigned char)(int)(v44 * 2.0);
            gTimeCyc_c0d410[h][w] = (unsigned char)(int)v48;
            gTimeCyc_c0d358[h][w] = (unsigned char)v49;
            gTimeCyc_c0d2a0[h][w] = (unsigned char)v50;
            gTimeCyc_c0d1e8[h][w] = (unsigned char)(int)((unsigned char)(int)v51 * 100.0);
        }
    }
    FileClose(f);
    float c = (float)cos(0.7853981852531433);
    gTimeCycVec_c0f74c[0] = (float)cos(-2.356194496154785) * c;
    gTimeCycVec_c0f74c[1] = (float)sin(-2.356194496154785) * c;
    gTimeCycVec_c0f74c[2] = (float)sin(0.7853981852531433);
    ((CVector*)gTimeCycVec_c0f74c)->Normalise();
    g_c0d060 = 0;
    g_c0f694 = 0;
}

// ---- 0x5d95f0: DATA\POPCYCLE.DAT: per zone type (20), day type (2) and time slot (12): six bytes
// of settings and 18 ped group percentages (rescaled to sum to 100).
extern unsigned char gPopCyc_c9bb08[12][2][20]; // 0xc9bb08
extern unsigned char gPopCyc_c9b928[12][2][20]; // 0xc9b928
extern unsigned char gPopCyc_c9b748[12][2][20]; // 0xc9b748
extern unsigned char gPopCyc_c9b568[12][2][20]; // 0xc9b568
extern unsigned char gPopCyc_c9b388[12][2][20]; // 0xc9b388
extern unsigned char gPopCyc_c9b1a8[12][2][20]; // 0xc9b1a8
extern unsigned char gPopCycGroups_c98fe8[12][2][20][18]; // 0xc98fe8
extern int g_c98fe4; // 0xc98fe4
extern int g_c98fe0; // 0xc98fe0
extern int g_c98fd8; // 0xc98fd8
extern int g_c98fdc; // 0xc98fdc

// 0x5d95f0
void Func_5d95f0() {
    SetWorkDir("DATA");
    FILE* f = FileOpen("POPCYCLE.DAT", "rb");
    SetWorkDir("");
    for (int zone = 0; zone < 20; zone++) {
        for (int day = 0; day < 2; day++) {
            for (int slot = 0; slot < 12; slot++) {
                char* line;
                for (line = LoadLine(f); line && (line[0] == '/' || line[0] == 0); line = LoadLine(f))
                    ;
                int a[24];
                sscanf(line, "%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d",
                       &a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &a[6], &a[7], &a[8], &a[9], &a[10], &a[11],
                       &a[12], &a[13], &a[14], &a[15], &a[16], &a[17], &a[18], &a[19], &a[20], &a[21], &a[22], &a[23]);
                gPopCyc_c9bb08[slot][day][zone] = (unsigned char)a[0];
                gPopCyc_c9b928[slot][day][zone] = (unsigned char)a[1];
                gPopCyc_c9b748[slot][day][zone] = (unsigned char)a[2];
                gPopCyc_c9b568[slot][day][zone] = (unsigned char)a[3];
                gPopCyc_c9b388[slot][day][zone] = (unsigned char)a[4];
                gPopCyc_c9b1a8[slot][day][zone] = (unsigned char)a[5];
                unsigned char* g = gPopCycGroups_c98fe8[slot][day][zone];
                int sum = 0;
                for (int k = 0; k < 18; k++) {
                    g[k] = (unsigned char)a[6 + k];
                    sum += g[k];
                }
                double scale = 100.0 / sum;
                for (int k = 0; k < 18; k++)
                    g[k] = (unsigned char)(int)(g[k] * scale);
                int total = 0, best = 0, bestIdx = 0;
                for (int k = 0; k < 18; k++) {
                    total += g[k];
                    if (g[k] >= best) {
                        best = g[k];
                        bestIdx = k;
                    }
                }
                g[bestIdx] += (unsigned char)(100 - total);
            }
        }
    }
    g_c98fe4 = 0;
    g_c98fe0 = 0;
    g_c98fd8 = 0;
    g_c98fdc = -1;
    FileClose(f);
}

// Camera reset: clears 0xd60 bytes from +0x18, initialises the three sub-cameras and defaults;
// the reference at +0x958 is taken from 0x560da0(-1, 0) (called twice, sic) or the record
// 0xc100d0[0xc100bc]. Transcribed store by store, not matched.
// 0x5d99d0
void CClass_bfc448::Func_5d99d0() {
    char* this_ = (char*)this;
    memset(this_ + 0x18, 0, 0xd60);
    D(0x954) = 0;
    gObj_bfc448.Func_519b00();
    F(0x140) = 0.0f;
    B(0x27) = 0;
    B(0x3e) = 0;
    B(0x1c) = 0;
    ((CCam_51ae10*)(this_ + 0x174))->Func_51ae10();
    ((CCam_51ae10*)(this_ + 0x3ac))->Func_51ae10();
    ((CCam_51ae10*)(this_ + 0x5e4))->Func_51ae10();
    F(0x270) = 1.850000023841858f;
    F(0x274) = 0.23378002643585205f;
    W(0x3b8) = 0x4;
    F(0x250) = -0.550000011920929f;
    W(0x180) = 0x4;
    D(0x41) = 0x1000000;
    F(0x254) = 1.5f;
    B(0x40) = 0;
    B(0x2d) = 0;
    F(0x258) = 3.5999999046325684f;
    F(0x25c) = 0.05999999865889549f;
    F(0x260) = -0.10000000149011612f;
    F(0x264) = 0.0f;
    F(0x268) = -0.07000000029802322f;
    F(0x26c) = 0.9004070162773132f;
    Func_5171e0();
    F(0x1c8) = 0.0f;
    B(0x22) = 0;
    F(0x1cc) = 0.0f;
    D(0x390) = 0;
    F(0x400) = 0.0f;
    D(0x5c8) = 0;
    F(0x404) = 0.0f;
    D(0x800) = 0;
    F(0x39c) = 0.0f;
    B(0x176) = 0;
    F(0x5d4) = 0.0f;
    B(0x3ae) = 0;
    F(0x80c) = 0.0f;
    B(0x5e6) = 0;
    B(0x3f) = 0;
    F(0xc10) = 0.25f;
    D(0x5c) = 0;
    D(0xc34) = 0x1e;
    F(0xc14) = 0.75f;
    B(0x3a) = 0;
    F(0xc20) = 0.8500000238418579f;
    F(0x12c) = 0.0f;
    B(0x18) = 0;
    F(0x138) = 0.8999999761581421f;
    F(0x134) = 0.0f;
    F(0xc0) = 0.0f;
    F(0xbc) = 0.0f;
    D(0x81c) = 0;
    F(0xb8) = 0.0f;
    D(0x820) = 0;
    F(0xd4) = 0.0f;
    W(0x25) = 0;
    F(0xd0) = 0.0f;
    B(0x28) = 0;
    F(0xcc) = 0.0f;
    W(0x4f) = 0;
    B(0x19) = 0;
    D(0x46) = 0x310032;
    D(0x4a) = 0x300003;
    B(0x3d) = 0;
    W(0x30) = 0;
    D(0xb4) = 0x2;
    D(0xc8) = 0x2;
    D(0x958) = 0;
    if (!Func_560da0(-1, 0))
        D(0x958) = *(int*)(gArr_c100d0 + 0x190 * gField_c100bc);
    else
        D(0x958) = (int)Func_560da0(-1, 0);
    if (D(0x958))
        ((CEntity*)D(0x958))->Func_568e60((void**)(this_ + 0x958));
    B(0x23) = 0;
    F(0x144) = 0.0f;
    W(0x3c) = 0;
    F(0x148) = 0.0f;
    B(0x56) = 0;
    F(0x154) = 1.0f;
    F(0x120) = 0.0f;
    if (!gField_c33995) {
    B(0x51) = 0;
    gB_ccef37 = 0;
    F(0xbfc) = 0.0f;
    F(0xc08) = 0.0f;
    B(0x52) = 0;
    F(0xc00) = 0.0f;
    gF_bfc05c = 0.0024999999441206455f;
    gF_bfc058 = 0.001500000013038516f;
    }
    if (gField_c33995 == 1)
    F(0xc08) = 0.0f;
    F(0xd8) = 0.0f;
    F(0xc4) = 0.0f;
    F(0x130) = 70.0f;
    B(0x33) = 0;
    W(0xc3c) = 0x1;
    W(0xc38) = 0x4;
    B(0x2a) = 0;
    D(0x36) = 0;
    ((CMatrix*)(this_ + 0x974))->Func_5b1320(1.0f);
    B(0x34) = 0;
    B(0x24) = 0;
    D(0x64) = 0x1388;
    D(0x6c) = 0;
    B(0x21) = 0;
    D(0x70) = 0;
    D(0x74) = 0;
    F(0xf0) = 1.0f;
    W(0x1a) = 0;
    D(0xa0) = 0;
    B(0x4e) = 0;
    Func_5186d0(0xff, 0xff, 0xff, 0, 0);
    B(0x1e) = 0;
    B(0x54) = 0;
    D(0xa8) = 0x6;
    D(0xac) = 0;
    F(0x124) = 0.0f;
    F(0x128) = 0.0f;
    D(0x83c) = 0; // 0.0f
    D(0x840) = 0;
    D(0x844) = 0;
    D(0x94) = 0x4;
    D(0x98) = 0;
    B(0x29) = 0x1;
    B(0x58) = 0;
    D(0x78) = 0;
    W(0x2b) = 0x1;
    gF_bfc054 = 0.5299999713897705f;
    gF_bfc050 = 0.4000000059604645f;
    F(0x164) = 0.0f;
    W(0x168) = 0;
    gB_93ea10 = 0x1;
    B(0x971) = 0x1;
}

void* NewAnimBlockDesc_4ddd20(const char* group, const char* block, int modelType, int count, void* defs); // 0x4ddd20
void  AddAnimToGroup_4dde00(void* desc, const char* anim); // 0x4dde00
extern char gAnimDefs_917830[]; // 0x917830
// DATA\ANIMGRP.DAT: "group block type count" then the animation names until "end"
// 0x5d9dd0
void Func_5d9dd0() {
    bool inGroup = false;
    char group[32], block[32], type[32], anim[32];
    int count;
    void* desc = 0;
    SetWorkDir("");
    FILE* f = FileOpen("DATA\\ANIMGRP.DAT", "rb");
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#' || !*l)
            continue;
        if (!inGroup) {
            sscanf(l, "%s %s %s %d", group, block, type, &count);
            desc = NewAnimBlockDesc_4ddd20(group, block, 7, count, gAnimDefs_917830);
            inGroup = true;
        } else if (sscanf(l, "%s", anim) == 1) {
            if (!strcmp(anim, "end"))
                inGroup = false;
            else
                AddAnimToGroup_4dde00(desc, anim);
        }
    }
    FileClose(f);
}

// model ids reset to -1 (0x74 shorts, in the original store order)
extern unsigned short g_93fd7c_5d9; // 0x93fd7c
extern unsigned short g_93fd80_5d9; // 0x93fd80
extern unsigned short g_93fd84_5d9; // 0x93fd84
extern unsigned short g_93fd88_5d9; // 0x93fd88
extern unsigned short g_93fd8c_5d9; // 0x93fd8c
extern unsigned short g_93fda0_5d9; // 0x93fda0
extern unsigned short g_93fda4_5d9; // 0x93fda4
extern unsigned short g_93fda8_5d9; // 0x93fda8
extern unsigned short g_93fdac_5d9; // 0x93fdac
extern unsigned short g_93fdb0_5d9; // 0x93fdb0
extern unsigned short g_93fdb4_5d9; // 0x93fdb4
extern unsigned short g_93fdb8_5d9; // 0x93fdb8
extern unsigned short g_93fdbc_5d9; // 0x93fdbc
extern unsigned short g_93fdc0_5d9; // 0x93fdc0
extern unsigned short g_93fdc4_5d9; // 0x93fdc4
extern unsigned short g_93fdc8_5d9; // 0x93fdc8
extern unsigned short g_93fdcc_5d9; // 0x93fdcc
extern unsigned short g_93fdd0_5d9; // 0x93fdd0
extern unsigned short g_93fdd4_5d9; // 0x93fdd4
extern unsigned short g_93fdd8_5d9; // 0x93fdd8
extern unsigned short g_93fddc_5d9; // 0x93fddc
extern unsigned short g_93fde0_5d9; // 0x93fde0
extern unsigned short g_93fde4_5d9; // 0x93fde4
extern unsigned short g_93fde8_5d9; // 0x93fde8
extern unsigned short g_93fdec_5d9; // 0x93fdec
extern unsigned short g_93fdf0_5d9; // 0x93fdf0
extern unsigned short g_93fdf4_5d9; // 0x93fdf4
extern unsigned short g_93fdf8_5d9; // 0x93fdf8
extern unsigned short g_93fdfc_5d9; // 0x93fdfc
extern unsigned short g_93fe00_5d9; // 0x93fe00
extern unsigned short g_93fe04_5d9; // 0x93fe04
extern unsigned short g_93fe08_5d9; // 0x93fe08
extern unsigned short g_93fe0c_5d9; // 0x93fe0c
extern unsigned short g_93fe10_5d9; // 0x93fe10
extern unsigned short g_93fe14_5d9; // 0x93fe14
extern unsigned short g_93fe18_5d9; // 0x93fe18
extern unsigned short g_93fe1c_5d9; // 0x93fe1c
extern unsigned short g_93fe20_5d9; // 0x93fe20
extern unsigned short g_93fe24_5d9; // 0x93fe24
extern unsigned short g_93fe28_5d9; // 0x93fe28
extern unsigned short g_93fe2c_5d9; // 0x93fe2c
extern unsigned short g_93fe30_5d9; // 0x93fe30
extern unsigned short g_93fe34_5d9; // 0x93fe34
extern unsigned short g_93fe38_5d9; // 0x93fe38
extern unsigned short g_93fe3c_5d9; // 0x93fe3c
extern unsigned short g_93fe40_5d9; // 0x93fe40
extern unsigned short g_93fe44_5d9; // 0x93fe44
extern unsigned short g_93fe48_5d9; // 0x93fe48
extern unsigned short g_93fe4c_5d9; // 0x93fe4c
extern unsigned short g_93fe50_5d9; // 0x93fe50
extern unsigned short g_93fe70_5d9; // 0x93fe70
extern unsigned short g_93fe74_5d9; // 0x93fe74
extern unsigned short g_93fe54_5d9; // 0x93fe54
extern unsigned short g_93fe58_5d9; // 0x93fe58
extern unsigned short g_93fe5c_5d9; // 0x93fe5c
extern unsigned short g_93fe60_5d9; // 0x93fe60
extern unsigned short g_93fe64_5d9; // 0x93fe64
extern unsigned short g_93fe68_5d9; // 0x93fe68
extern unsigned short g_93fe6c_5d9; // 0x93fe6c
extern unsigned short g_93fe78_5d9; // 0x93fe78
extern unsigned short g_93fe7c_5d9; // 0x93fe7c
extern unsigned short g_93fe80_5d9; // 0x93fe80
extern unsigned short g_93fe84_5d9; // 0x93fe84
extern unsigned short g_93ffd4_5d9; // 0x93ffd4
extern unsigned short g_93ffdc_5d9; // 0x93ffdc
extern unsigned short g_93ffe0_5d9; // 0x93ffe0
extern unsigned short g_93fe98_5d9; // 0x93fe98
extern unsigned short g_93fe9c_5d9; // 0x93fe9c
extern unsigned short g_93fea0_5d9; // 0x93fea0
extern unsigned short g_93fea4_5d9; // 0x93fea4
extern unsigned short g_93fea8_5d9; // 0x93fea8
extern unsigned short g_93feac_5d9; // 0x93feac
extern unsigned short g_93feb0_5d9; // 0x93feb0
extern unsigned short g_93feb4_5d9; // 0x93feb4
extern unsigned short g_93feb8_5d9; // 0x93feb8
extern unsigned short g_93febc_5d9; // 0x93febc
extern unsigned short g_93fec0_5d9; // 0x93fec0
extern unsigned short g_93fec4_5d9; // 0x93fec4
extern unsigned short g_93fec8_5d9; // 0x93fec8
extern unsigned short g_93fecc_5d9; // 0x93fecc
extern unsigned short g_93fed0_5d9; // 0x93fed0
extern unsigned short g_93fed4_5d9; // 0x93fed4
extern unsigned short g_93fed8_5d9; // 0x93fed8
extern unsigned short g_93fedc_5d9; // 0x93fedc
extern unsigned short g_93fee0_5d9; // 0x93fee0
extern unsigned short g_93fee4_5d9; // 0x93fee4
extern unsigned short g_93fee8_5d9; // 0x93fee8
extern unsigned short g_93feec_5d9; // 0x93feec
extern unsigned short g_93fef0_5d9; // 0x93fef0
extern unsigned short g_93fef4_5d9; // 0x93fef4
extern unsigned short g_93fef8_5d9; // 0x93fef8
extern unsigned short g_93fefc_5d9; // 0x93fefc
extern unsigned short g_93ff00_5d9; // 0x93ff00
extern unsigned short g_93ff04_5d9; // 0x93ff04
extern unsigned short g_93ff08_5d9; // 0x93ff08
extern unsigned short g_93ff0c_5d9; // 0x93ff0c
extern unsigned short g_93ff10_5d9; // 0x93ff10
extern unsigned short g_93ff14_5d9; // 0x93ff14
extern unsigned short g_93ff18_5d9; // 0x93ff18
extern unsigned short g_93ff1c_5d9; // 0x93ff1c
extern unsigned short g_93ff20_5d9; // 0x93ff20
extern unsigned short g_93ff24_5d9; // 0x93ff24
extern unsigned short g_93ff28_5d9; // 0x93ff28
extern unsigned short g_93ff2c_5d9; // 0x93ff2c
extern unsigned short g_93ff30_5d9; // 0x93ff30
extern unsigned short g_93fd90_5d9; // 0x93fd90
extern unsigned short g_93fd94_5d9; // 0x93fd94
extern unsigned short g_93fd98_5d9; // 0x93fd98
extern unsigned short g_93fd9c_5d9; // 0x93fd9c
extern unsigned short g_93ffd0_5d9; // 0x93ffd0
extern unsigned short g_93fff8_5d9; // 0x93fff8
extern unsigned short g_93fffc_5d9; // 0x93fffc
extern unsigned short g_940000_5d9; // 0x940000
extern unsigned short g_940004_5d9; // 0x940004
extern unsigned short g_940008_5d9; // 0x940008
extern unsigned short g_94000c_5d9; // 0x94000c
// 0x5d9f00
void Func_5d9f00() {
    g_93fd7c_5d9 = 0xffff;
    g_93fd80_5d9 = 0xffff;
    g_93fd84_5d9 = 0xffff;
    g_93fd88_5d9 = 0xffff;
    g_93fd8c_5d9 = 0xffff;
    g_93fda0_5d9 = 0xffff;
    g_93fda4_5d9 = 0xffff;
    g_93fda8_5d9 = 0xffff;
    g_93fdac_5d9 = 0xffff;
    g_93fdb0_5d9 = 0xffff;
    g_93fdb4_5d9 = 0xffff;
    g_93fdb8_5d9 = 0xffff;
    g_93fdbc_5d9 = 0xffff;
    g_93fdc0_5d9 = 0xffff;
    g_93fdc4_5d9 = 0xffff;
    g_93fdc8_5d9 = 0xffff;
    g_93fdcc_5d9 = 0xffff;
    g_93fdd0_5d9 = 0xffff;
    g_93fdd4_5d9 = 0xffff;
    g_93fdd8_5d9 = 0xffff;
    g_93fddc_5d9 = 0xffff;
    g_93fde0_5d9 = 0xffff;
    g_93fde4_5d9 = 0xffff;
    g_93fde8_5d9 = 0xffff;
    g_93fdec_5d9 = 0xffff;
    g_93fdf0_5d9 = 0xffff;
    g_93fdf4_5d9 = 0xffff;
    g_93fdf8_5d9 = 0xffff;
    g_93fdfc_5d9 = 0xffff;
    g_93fe00_5d9 = 0xffff;
    g_93fe04_5d9 = 0xffff;
    g_93fe08_5d9 = 0xffff;
    g_93fe0c_5d9 = 0xffff;
    g_93fe10_5d9 = 0xffff;
    g_93fe14_5d9 = 0xffff;
    g_93fe18_5d9 = 0xffff;
    g_93fe1c_5d9 = 0xffff;
    g_93fe20_5d9 = 0xffff;
    g_93fe24_5d9 = 0xffff;
    g_93fe28_5d9 = 0xffff;
    g_93fe2c_5d9 = 0xffff;
    g_93fe30_5d9 = 0xffff;
    g_93fe34_5d9 = 0xffff;
    g_93fe38_5d9 = 0xffff;
    g_93fe3c_5d9 = 0xffff;
    g_93fe40_5d9 = 0xffff;
    g_93fe44_5d9 = 0xffff;
    g_93fe48_5d9 = 0xffff;
    g_93fe4c_5d9 = 0xffff;
    g_93fe50_5d9 = 0xffff;
    g_93fe70_5d9 = 0xffff;
    g_93fe74_5d9 = 0xffff;
    g_93fe54_5d9 = 0xffff;
    g_93fe58_5d9 = 0xffff;
    g_93fe5c_5d9 = 0xffff;
    g_93fe60_5d9 = 0xffff;
    g_93fe64_5d9 = 0xffff;
    g_93fe68_5d9 = 0xffff;
    g_93fe6c_5d9 = 0xffff;
    g_93fe78_5d9 = 0xffff;
    g_93fe7c_5d9 = 0xffff;
    g_93fe80_5d9 = 0xffff;
    g_93fe84_5d9 = 0xffff;
    g_93ffd4_5d9 = 0xffff;
    g_93ffdc_5d9 = 0xffff;
    g_93ffe0_5d9 = 0xffff;
    g_93fe98_5d9 = 0xffff;
    g_93fe9c_5d9 = 0xffff;
    g_93fea0_5d9 = 0xffff;
    g_93fea4_5d9 = 0xffff;
    g_93fea8_5d9 = 0xffff;
    g_93feac_5d9 = 0xffff;
    g_93feb0_5d9 = 0xffff;
    g_93feb4_5d9 = 0xffff;
    g_93feb8_5d9 = 0xffff;
    g_93febc_5d9 = 0xffff;
    g_93fec0_5d9 = 0xffff;
    g_93fec4_5d9 = 0xffff;
    g_93fec8_5d9 = 0xffff;
    g_93fecc_5d9 = 0xffff;
    g_93fed0_5d9 = 0xffff;
    g_93fed4_5d9 = 0xffff;
    g_93fed8_5d9 = 0xffff;
    g_93fedc_5d9 = 0xffff;
    g_93fee0_5d9 = 0xffff;
    g_93fee4_5d9 = 0xffff;
    g_93fee8_5d9 = 0xffff;
    g_93feec_5d9 = 0xffff;
    g_93fef0_5d9 = 0xffff;
    g_93fef4_5d9 = 0xffff;
    g_93fef8_5d9 = 0xffff;
    g_93fefc_5d9 = 0xffff;
    g_93ff00_5d9 = 0xffff;
    g_93ff04_5d9 = 0xffff;
    g_93ff08_5d9 = 0xffff;
    g_93ff0c_5d9 = 0xffff;
    g_93ff10_5d9 = 0xffff;
    g_93ff14_5d9 = 0xffff;
    g_93ff18_5d9 = 0xffff;
    g_93ff1c_5d9 = 0xffff;
    g_93ff20_5d9 = 0xffff;
    g_93ff24_5d9 = 0xffff;
    g_93ff28_5d9 = 0xffff;
    g_93ff2c_5d9 = 0xffff;
    g_93ff30_5d9 = 0xffff;
    g_93fd90_5d9 = 0xffff;
    g_93fd94_5d9 = 0xffff;
    g_93fd98_5d9 = 0xffff;
    g_93fd9c_5d9 = 0xffff;
    g_93ffd0_5d9 = 0xffff;
    g_93fff8_5d9 = 0xffff;
    g_93fffc_5d9 = 0xffff;
    g_940000_5d9 = 0xffff;
    g_940004_5d9 = 0xffff;
    g_940008_5d9 = 0xffff;
    g_94000c_5d9 = 0xffff;
}

extern int   g_914074_5da; // 0x914074: streaming memory (bytes)
extern int   g_914078_5da; // 0x914078: streamed vehicles
extern char  g_9e6a6e_5da; // 0x9e6a6e: don't build paths
extern float g_94d290_5da; // 0x94d290
extern float g_94d294_5da; // 0x94d294
extern float g_94d298_5da; // 0x94d298
extern int   g_94d278_5da; // 0x94d278
extern int   g_94d27c_5da; // 0x94d27c
extern int   g_94d280_5da; // 0x94d280
extern int   g_94d284_5da; // 0x94d284
extern char  g_cdb1f6_5da; // 0xcdb1f6
extern int   g_c33974_5da; // 0xc33974
// stream.ini (game folder): memory, devkit_memory (wins over memory), vehicles and post effect values
// 0x5da210
void Func_5da210() {
    bool devkit = false;
    FILE* f = FileOpen("stream.ini", "r");
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#' || !*l)
            continue;
        char* key = strtok(l, " ,\t");
        char* v = strtok(0, " ,\t");
        if (!_stricmp(key, "memory") && !devkit)
            g_914074_5da = atoi(v) << 10;
        else if (!_stricmp(key, "devkit_memory")) {
            g_914074_5da = atoi(v) << 10;
            devkit = true;
        } else if (!_stricmp(key, "vehicles"))
            g_914078_5da = atoi(v);
        else if (!_stricmp(key, "dontbuildpaths"))
            g_9e6a6e_5da = 1;
        else if (!_stricmp(key, "pe_lightchangerate"))
            g_94d290_5da = (float)atof(v);
        else if (!_stricmp(key, "pe_lightingbasecap"))
            g_94d294_5da = (float)atof(v);
        else if (!_stricmp(key, "pe_lightingbasemult"))
            g_94d298_5da = (float)atof(v);
        else if (!_stricmp(key, "pe_leftx"))
            g_94d278_5da = atoi(v);
        else if (!_stricmp(key, "pe_rightx"))
            g_94d27c_5da = atoi(v);
        else if (!_stricmp(key, "pe_topy"))
            g_94d280_5da = atoi(v);
        else if (!_stricmp(key, "pe_bottomy"))
            g_94d284_5da = atoi(v);
        else if (!_stricmp(key, "pe_bRadiosity"))
            g_cdb1f6_5da = atoi(v) != 0;
        else if (!_stricmp(key, "def_brightness_pal"))
            g_c33974_5da = atoi(v);
    }
    FileClose(f);
}

// 0x5da460
void CUnk_5cd0de::Func_5da460(int a0) { field_24 = a0; }

// weapon fire type by name (instant hit if unknown)
// 0x5da470
int GetWeaponFireType_5da470(const char* s) {
    if (!strcmp(s, "MELEE")) return 0;
    if (!strcmp(s, "INSTANT_HIT")) return 1;
    if (!strcmp(s, "PROJECTILE")) return 2;
    if (!strcmp(s, "AREA_EFFECT")) return 3;
    if (!strcmp(s, "CAMERA")) return 4;
    if (!strcmp(s, "USE")) return 5;
    return 1;
}

void  SetDir_5da(const char* dir);                      // 0x5486c0
FILE* FileOpen_5da(const char* name, const char* mode);  // 0x5488a0
int   FileClose_5da(FILE* f);                            // 0x548970
bool  FileReadLine_5da(FILE* f, char* buf, int size);   // 0x548950
void* GetModelInfoByName_5da(const char* name, int* id); // 0x4cf9a0
// the next whitespace-separated token of l from *pos (0 at the end / a comment)
static bool NextToken_5da(const char* l, int* pos, char* out) {
    int i = *pos;
    while ((unsigned char)l[i] < 0x21 && l[i])
        i++;
    if (l[i] == '#' || (unsigned char)l[i] < 0x21)
        return false;
    int e = i + 1;
    while ((unsigned char)l[e] > 0x20)
        e++;
    strncpy(out, l + i, e - i);
    out[e - i] = 0;
    *pos = e;
    return true;
}
static void CleanLine_5da(char* l) {
    int i = 0;
    while (l[i] != '\n') {
        if (l[i] == ',' || l[i] == '\r')
            l[i] = ' ';
        i++;
    }
    l[i] = 0;
}
extern short gPedGroupCountsPed_c9c018[];   // 0xc9c018
extern short gPedGroupModels_c9c6b0[];      // 0xc9c6b0 (21 per group)
// DATA\PEDGRP.DAT: up to 21 ped models per line (one group per line with any token)
// 0x5da5e0
void LoadPedGroups_5da5e0() {
    SetDir_5da("\\DATA\\");
    FILE* f = FileOpen_5da("PEDGRP.DAT", "r");
    SetDir_5da("\\");
    char l[0x400];
    int g = 0;
    if (FileReadLine_5da(f, l, 0x400)) {
        do {
            CleanLine_5da(l);
            int pos = 0, n = 0;
            bool any = false;
            char tok[256];
            for (int k = 0; k < 0x15 && NextToken_5da(l, &pos, tok); k++) {
                int id;
                if (GetModelInfoByName_5da(tok, &id))
                    gPedGroupModels_c9c6b0[g * 0x15 + n++] = (short)id;
                any = true;
            }
            if (any) {
                gPedGroupCountsPed_c9c018[g] = (short)n;
                for (int k = n; k < 0x15; k++)
                    gPedGroupModels_c9c6b0[g * 0x15 + k] = 2000;
                g++;
            }
        } while (FileReadLine_5da(f, l, 0x400));
    }
    FileClose_5da(f);
}

extern short gCarGroupCounts_c9bfd0[];  // 0xc9bfd0
extern short gCarGroupModels_c9c090[];  // 0xc9c090 (23 per group)
// DATA\CARGRP.DAT: up to 23 vehicle models per line (lines without a known model are skipped)
// 0x5da7b0
void LoadCarGroups_5da7b0() {
    SetDir_5da("\\DATA\\");
    FILE* f = FileOpen_5da("CARGRP.DAT", "r");
    SetDir_5da("\\");
    char l[0x400];
    int g = 0;
    if (FileReadLine_5da(f, l, 0x400)) {
        do {
            CleanLine_5da(l);
            int pos = 0, n = 0;
            char tok[256];
            for (int k = 0; k < 0x17 && NextToken_5da(l, &pos, tok); k++) {
                int id;
                if (GetModelInfoByName_5da(tok, &id))
                    gCarGroupModels_c9c090[g * 0x17 + n++] = (short)id;
            }
            if (n > 0) {
                gCarGroupCounts_c9bfd0[g] = (short)n;
                for (int k = n; k < 0x17; k++)
                    gCarGroupModels_c9c090[g * 0x17 + k] = 2000;
                g++;
            }
        } while (FileReadLine_5da(f, l, 0x400));
    }
    FileClose_5da(f);
}

// melee hit level letter: H 0, L 1, G 2, B 3; the two-letter codes are compared against the first
// byte only (sic), so anything else gives 7
// 0x5da970
char MeleeHitLevel_5da970(const char* s) {
    unsigned char c = *s;
    if (c == 'H')
        return 0;
    if (c == 'L')
        return 1;
    if (c == 'G')
        return 2;
    if (c == 'B')
        return 3;
    unsigned v = c;
    if (v == 0x484c)
        return 4;
    if (v == 0x4c4c)
        return 5;
    if (v == 0x474c)
        return 6;
    return 7;
}

// melee sound / anim id for a data value (1..8 -> 0x3d..0x44, default 0x3e)
// 0x5da9c0
short MeleeAnimId_5da9c0(int v) {
    switch (v) {
    case 1: return 0x3d;
    default: return 0x3e;
    case 3: return 0x3f;
    case 4: return 0x40;
    case 5: return 0x41;
    case 6: return 0x42;
    case 7: return 0x43;
    case 8: return 0x44;
    }
}

// 0x5daa30
CAnimGroupData_5daa30::CAnimGroupData_5daa30() {
    a = b = 0;
    flags = 0;
    last = 0;
    for (int i = 0; i < 5; i++) {
        v0[i] = 0.0f;
        extra[i][0] = extra[i][1] = extra[i][2] = 0.0f;
    }
    for (int i = 0; i < 4; i++)
        v1[i] = v2[i] = 0.0f;
}

// 0x5dab00
CUnk_5cd0de* CUnk_5cd0de::Func_5dab00(int a0) { Func_5d7270(a0); return this; }

// After the engine start: the main camera (frame, frame and z buffers of the window size,
// clip planes 0.9..2000, view window 0.7, 4:3), the world (+-10000 box) with the camera in it,
// then more game set-up. False if the camera or world can't be made.
// 0x5dac70
bool Func_5dac70() {
    CheckVersion();
    Func_764a50();
    Func_766560();
    Func_768300();
    int h = gField_ca3db4, w = gField_ca3db0;
    CCamera_822d00* cam = (CCamera_822d00*)Func_822d00();
    if (cam) {
        Func_839740(cam, Func_824c20());
        cam->frameBuffer = (void**)Func_82fa80(w, h, 0, 2);
        cam->zBuffer = (void**)Func_82fa80(w, h, 0, 1);
        if (!cam->parent || !cam->frameBuffer || !*cam->frameBuffer || !cam->zBuffer || !*cam->zBuffer) {
            Func_763e50(cam);
            cam = 0;
        }
    } else {
        Func_763e50(cam);
        cam = 0;
    }
    gp_ca3da8 = cam;
    if (!cam)
        return false;
    gObj_bfc448.Func_5d99d0();
    gObj_bfc448.Func_518880(gp_ca3da8);
    Func_822ab0(gp_ca3da8, 2000.0f);
    Func_8229e0(gp_ca3da8, 0.9f);
    Func_763d50(gp_ca3da8, 0, 0.7f, 4.0f / 3.0f);
    CBBox box;
    box.sup[2] = box.sup[1] = box.sup[0] = 10000.0f;
    box.inf[2] = box.inf[1] = box.inf[0] = -10000.0f;
    gp_ca3da4 = Func_783f50(&box);
    if (!gp_ca3da4) {
        Func_763e50(gp_ca3da8);
        gp_ca3da8 = 0;
        return false;
    }
    Func_785710(gp_ca3da4, gp_ca3da8);
    CreateSceneLights(gp_ca3da4);
    Func_761260();
    LoadFonts(false);
    LoadHudTextures();
    CreateSkinTxd();
    Func_743a50();
    gField_bffbf0 = Func_827290();
    gField_bffbf4 = Func_827290();
    gField_c5d104 = Func_82f680();
    Func_82f670(Func_5d7540);
    return true;
}

// ---- 0x5daeb0: DATA\HANDLING.CFG (names from the strings; section markers: '!' boats, '$' bikes,
// '%' flying, '^' animation groups, others cars; ";the end" stops). Fields are written by offset
// into the 0xcaca10 object's tables. Behaviour, not matched.
extern CAnimGroupSlot_5d7270 gAnimGroups_cb9468[]; // 0xcb9468
extern char gVehicleNames_94a7d0[];                // 0x94a7d0: 0xd2 names of 14 chars
struct CHandlingMgr_6f8470 {
    int   Func_6f8470(const char* word, const char* names, int len, int count); // 0x6f8470: index of word
    void  Func_6f8860(void* boat);    // 0x6f8860
    void* Func_6f8920(int index);     // 0x6f8920: flying entry
    void  Func_6f85b0(void* car);     // 0x6f85b0
};
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int   FileClose(FILE* f);                           // 0x548970
void  SetWorkDir(const char* dir);                  // 0x548760
char* LoadLine(FILE* f);                            // 0x547000
#define HF(p, o) (*(float*)((char*)(p) + (o)))

// 0x5daeb0
void CClass_caca10::Func_5daeb0() {
    CHandlingMgr_6f8470* mgr = (CHandlingMgr_6f8470*)this;
    char* self = (char*)this;
    SetWorkDir("DATA");
    FILE* f = FileOpen("HANDLING.CFG", "rb");
    SetWorkDir("");
    char* car = 0;
    char* bike = 0;
    char* boat = 0;
    char* fly = 0;
    for (char* line = LoadLine(f); line; line = LoadLine(f)) {
        if (!strcmp(line, ";the end"))
            break;
        if (line[0] == ';')
            continue;
        char delim[3] = {' ', '\t', 0};
        if (line[0] == '!') {
            unsigned char k = 0;
            for (char* tok = strtok(line, delim); tok; tok = strtok(0, delim), k++) {
                if (k == 1) {
                    int i = mgr->Func_6f8470(tok, gVehicleNames_94a7d0, 0xe, 0xd2);
                    boat = self + 0x8f54 + i * 0x40;
                    *(int*)boat = i;
                } else if (k >= 2 && k <= 16)
                    HF(boat, 4 * (k - 1)) = (float)atof(tok);
            }
            mgr->Func_6f8860(boat);
        } else if (line[0] == '$') {
            unsigned char k = 0;
            for (char* tok = strtok(line, delim); tok; tok = strtok(0, delim), k++) {
                if (k == 1) {
                    int i = mgr->Func_6f8470(tok, gVehicleNames_94a7d0, 0xe, 0xd2);
                    bike = self + 0x7b24 + i * 0x58;
                    *(int*)bike = i;
                } else if (k >= 2 && k <= 22)
                    HF(bike, 4 * (k - 1)) = (float)atof(tok);
            }
        } else if (line[0] == '%') {
            static const unsigned char off[16] = {0, 0, 4, 8, 0xc, 0x10, 0x14, 0x18, 0x1c, 0x24, 0x28, 0x2c, 0x30, 0x34, 0x38, 0x20};
            unsigned char k = 0;
            for (char* tok = strtok(line, delim); tok; tok = strtok(0, delim), k++) {
                if (k == 1) {
                    int i = mgr->Func_6f8470(tok, gVehicleNames_94a7d0, 0xe, 0xd2);
                    fly = (char*)mgr->Func_6f8920(i);
                    *(int*)fly = i;
                } else if (k >= 2 && k <= 15)
                    HF(fly, off[k]) = (float)atof(tok);
            }
        } else if (line[0] == '^') {
            // values: [0..12] floats at the frame offsets -0x74.. (three vectors handed on)
            static const signed char vi[13] = {0, 1, 2, 3, 4, 5, 9, 6, 10, 7, 11, 8, 12};
            float v[13];
            int index = 0, a = 0, b = 0, flags = 0, last = 0;
            unsigned char k = 0;
            for (char* tok = strtok(line, delim); tok; tok = strtok(0, delim), k++) {
                if (k == 1)
                    index = atoi(tok);
                else if (k == 2)
                    a = atoi(tok);
                else if (k == 3)
                    b = atoi(tok);
                else if (k >= 4 && k <= 21) {
                    if (atoi(tok))
                        flags |= (int)(float)pow(2.0, (double)(k - 4));
                } else if (k >= 22 && k <= 34)
                    v[vi[k - 22]] = (float)atof(tok);
                else if (k == 35)
                    last = atoi(tok);
            }
            CAnimGroupData_5daa30 g;
            g.Func_5d72e0((unsigned char)(a + 0x58), (unsigned char)(b + 0x58), flags, last, &v[0], &v[5], &v[9]);
            gAnimGroups_cb9468[index].Func_5d7270(&g);
        } else {
            unsigned char k = 0;
            for (char* tok = strtok(line, delim); tok; tok = strtok(0, delim), k++) {
                switch (k) {
                case 0: {
                    int i = mgr->Func_6f8470(tok, gVehicleNames_94a7d0, 0xe, 0xd2);
                    car = self + 0x14 + i * 0xe0;
                    *(int*)car = i;
                    break;
                }
                case 1: HF(car, 0x4) = (float)atof(tok); break;
                case 2: HF(car, 0xc) = (float)atof(tok); break;
                case 3: HF(car, 0x10) = (float)atof(tok); break;
                case 4: HF(car, 0x14) = (float)atof(tok); break;
                case 5: HF(car, 0x18) = (float)atof(tok); break;
                case 6: HF(car, 0x1c) = (float)atof(tok); break;
                case 7: car[0x20] = (char)atoi(tok); break;
                case 8: HF(car, 0x28) = (float)atof(tok); break;
                case 9: HF(car, 0xa4) = (float)atof(tok); break;
                case 10: HF(car, 0xa8) = (float)atof(tok); break;
                case 11: car[0x76] = (char)atoi(tok); break;
                case 12: HF(car, 0x84) = (float)atof(tok); break;
                case 13: HF(car, 0x7c) = (float)(atof(tok) * 0.4); break;
                case 14: HF(car, 0x80) = (float)atof(tok); break;
                case 15: car[0x74] = tok[0]; break;
                case 16: car[0x75] = tok[0]; break;
                case 17: HF(car, 0x94) = (float)atof(tok); break;
                case 18: HF(car, 0x98) = (float)atof(tok); break;
                case 19: car[0x9c] = atoi(tok) != 0; break;
                case 20: HF(car, 0xa0) = (float)atof(tok); break;
                case 21: HF(car, 0xac) = (float)atof(tok); break;
                case 22: HF(car, 0xb0) = (float)atof(tok); break;
                case 23: HF(car, 0xb4) = (float)atof(tok); break;
                case 24: HF(car, 0xb8) = (float)atof(tok); break;
                case 25: HF(car, 0xbc) = (float)atof(tok); break;
                case 26: HF(car, 0xc0) = (float)atof(tok); break;
                case 27: HF(car, 0xc4) = (float)atof(tok); break;
                case 28: HF(car, 0xd4) = (float)atof(tok); break;
                case 29: HF(car, 0xc8) = (float)atof(tok); break;
                case 30: *(int*)(car + 0xd8) = atoi(tok); break;
                case 31: sscanf(tok, "%x", (unsigned*)(car + 0xcc)); break;
                case 32:
                    sscanf(tok, "%x", (unsigned*)(car + 0xd0));
                    *(int*)(car + 0x78) = *(int*)(car + 0xd0);
                    break;
                case 33: car[0xdc] = (char)atoi(tok); break;
                case 34: car[0xdd] = (char)atoi(tok); break;
                case 35: car[0xde] = (char)atoi(tok); break;
                }
            }
            mgr->Func_6f85b0(car);
        }
    }
    FileClose(f);
}

// Doubly linked list of 12-byte nodes (item, prev, next), as 0x414800.
struct CLinkNode_5dc { void* item; CLinkNode_5dc* prev; CLinkNode_5dc* next; };
struct CLinkList_5dc9a0 {
    void Init(int n);
    CLinkNode_5dc usedHead, usedTail, freeHead, freeTail;
    CLinkNode_5dc* nodes; // +0x30
};
// Melee combos (0x88 each, 13 at 0xca4908) and the five hit levels (0xca5008, 3 floats each).
struct CMeleeCombo_5dc {
    int   animGroup;          // +0x0: 0x21 until loaded
    float field_4;            // +0x4
    float rangeA[5];          // +0x8
    float rangeB[5];          // +0x1c
    float radius[5];          // +0x30
    float field_44;           // +0x44
    float field_48, field_4c; // +0x48
    unsigned char hitLevel[5]; // +0x50
    unsigned char damage[5];   // +0x55
    char  pad_5a[2];
    int   animA[5];           // +0x5c
    int   animB[5];           // +0x70
    short flags;              // +0x84
    short pad_86;
};
extern CMeleeCombo_5dc gMeleeCombos_ca4908[13]; // 0xca4908
extern float gMeleeLevels_ca5008[5][3];         // 0xca5008
const char* AnimGroupName_4ddb70(int i);        // 0x4ddb70
char  MeleeHitLevel_5da970(const char* s);      // 0x5da970
short MeleeAnimId_5da9c0(int v);                // 0x5da9c0
extern int g_bc6120_5dc;                        // 0xbc6120: anim groups in use
extern char gWeaponInfos_d164e8[80][0x70]; // 0xd164e8: weapon infos
extern char gWeaponEffects_d162e8[21][0x18]; // 0xd162e8
FILE* FileOpen_5db(const char* name, const char* mode); // 0x5488a0
char* LoadLine_5db(FILE* f);                            // 0x547000
int   FileClose_5db(FILE* f);                           // 0x548970
int   FindWeaponType_5db(const char* name);             // 0x7772a0
int   GetWeaponFireType_5db(const char* s);             // 0x5da470
int   GetMeleeSkill_5db(const char* s);                 // 0x63d510
const char* AnimGroupName_5db(int i);                   // 0x4ddb70
extern int   gNumAnimGroups_5db;                        // 0xbc6120
extern char* gModelInfos_5db[20000];                    // 0xb12818
static int FindAnimGroup_5db(const char* n) {
    for (int i = 0; i < gNumAnimGroups_5db; i++)
        if (!strcmp(n, AnimGroupName_5db(i)))
            return i;
    return -1;
}
// DATA\WEAPON.DAT: "£" melee lines, "$" gun lines (per skill level for the pistol..sniper range),
// "%" aim offsets per anim group, up to ENDWEAPONDATA. Weapon infos are 0x70 at 0xd164e8.
// 0x5dbd50
void LoadWeaponData_5dbd50() {
    FILE* f = FileOpen_5db("DATA\\WEAPON.DAT", "rb");
    for (char* l = LoadLine_5db(f); l; l = LoadLine_5db(f)) {
        if (!*l || *l == '#')
            continue;
        char tag[8], name[32], fire[32], skillName[32], group[32];
        float targetRange, weaponRange;
        int model1, model2, slot, tagByte;
        unsigned flags;
        name[0] = 0;
        fire[0] = 0;
        skillName[0] = 0;
        group[0] = 0;
        int type = -1;
        int model = 0;
        if (*l == (char)0xa3) {
            sscanf(l, "%s %s %s %f %f %d %d %d %s %d %x %s", tag, name, fire, &targetRange, &weaponRange, &model1,
                   &model2, &slot, skillName, &tagByte, &flags, group);
            type = FindWeaponType_5db(name);
            char* w = gWeaponInfos_d164e8[type];
            *(int*)w = GetWeaponFireType_5db(fire);
            *(float*)(w + 4) = targetRange;
            *(int*)(w + 0x10) = model2;
            *(float*)(w + 8) = weaponRange;
            *(int*)(w + 0xc) = model1;
            *(int*)(w + 0x14) = slot;
            w[0x6f] = (char)tagByte;
            w[0x6e] = (char)GetMeleeSkill_5db(skillName);
            *(unsigned*)(w + 0x18) = flags;
            if (strncmp(group, "null", 4)) {
                int g = FindAnimGroup_5db(group);
                if (g >= 0)
                    *(int*)(w + 0x1c) = g;
            }
            model = model1;
        } else if (*l == '$') {
            int ammo, damage, skill, reqStat, loopStart, loopEnd, fireT, loop2Start, loop2End, fire2, breakout;
            float off[3], accuracy, moveSpeed, speed = 0, radius = 0, life = 0, spread = 0;
            sscanf(l, "%s %s %s %f %f %d %d %d %s %d %d %f %f %f %d %d %f %f %d %d %d %d %d %d %d %x %f %f %f %f",
                   tag, name, fire, &targetRange, &weaponRange, &model1, &model2, &slot, group, &ammo, &damage,
                   &off[0], &off[1], &off[2], &skill, &reqStat, &accuracy, &moveSpeed, &loopStart, &loopEnd,
                   &fireT, &loop2Start, &loop2End, &fire2, &breakout, &flags, &speed, &radius, &life, &spread);
            int wt = FindWeaponType_5db(name);
            int idx;
            if ((unsigned)(wt - 0x16) < 0xb) {
                idx = wt;
                if (skill == 0) idx = wt + 0x19;
                else if (skill == 2) idx = wt + 0x24;
                else if (skill == 3) idx = wt + 0x2f;
            } else {
                idx = wt;
                skill = 1;
            }
            char* w = gWeaponInfos_d164e8[(short)idx];
            const float k = 0.03333333507180214f;
            *(float*)(w + 4) = targetRange;
            *(int*)w = GetWeaponFireType_5db(fire);
            *(float*)(w + 8) = weaponRange;
            *(int*)(w + 0xc) = model1;
            *(float*)(w + 0x38) = accuracy;
            *(int*)(w + 0x10) = model2;
            *(float*)(w + 0x3c) = moveSpeed;
            *(int*)(w + 0x14) = slot;
            *(short*)(w + 0x20) = (short)ammo;
            *(short*)(w + 0x22) = (short)damage;
            *(float*)(w + 0x24) = off[0];
            *(float*)(w + 0x28) = off[1];
            float ls = loopStart * k;
            *(float*)(w + 0x40) = ls;
            *(float*)(w + 0x2c) = off[2];
            *(int*)(w + 0x30) = skill;
            *(int*)(w + 0x34) = reqStat;
            *(float*)(w + 0x44) = loopEnd * k;
            float ft = fireT * k;
            *(float*)(w + 0x48) = ft;
            float l2 = loop2Start * k;
            *(float*)(w + 0x4c) = l2;
            *(float*)(w + 0x50) = loop2End * k;
            float f2 = fire2 * k;
            *(float*)(w + 0x54) = f2;
            if (ft == ls)
                *(float*)(w + 0x48) = (float)(ft + 0.0010000000474974513);
            if (f2 == l2)
                *(float*)(w + 0x54) = (float)(f2 + 0.0010000000474974513);
            *(unsigned*)(w + 0x18) = flags;
            *(float*)(w + 0x58) = k * breakout;
            *(float*)(w + 0x5c) = speed;
            *(float*)(w + 0x60) = radius;
            *(float*)(w + 0x64) = life;
            *(float*)(w + 0x68) = spread;
            if (strncmp(group, "null", 4)) {
                int g = FindAnimGroup_5db(group);
                if (g >= 0)
                    *(int*)(w + 0x1c) = g;
            }
            int g = *(int*)(w + 0x1c);
            if (g >= 0xb && g <= 0x1f)
                *(short*)(w + 0x6c) = (short)(g - 0xb);
            bool setModel = skill == 1 && wt != 0x28;
            float t = (float)((*(float*)(w + 0x44) - *(float*)(w + 0x40)) / 0.019999999552965164 + 0.10000000149011612);
            t = (float)floor(t);
            t = (float)(t * 0.019999999552965164);
            t = (float)(t - 0.006000000104308123);
            *(float*)(w + 0x44) = t + *(float*)(w + 0x40);
            t = (float)((*(float*)(w + 0x50) - *(float*)(w + 0x4c)) / 0.019999999552965164 + 0.10000000149011612);
            t = (float)floor(t);
            t = (float)(t * 0.019999999552965164);
            t = (float)(t - 0.006000000104308123);
            *(float*)(w + 0x50) = t + *(float*)(w + 0x4c);
            if (!setModel)
                continue;
            type = wt;
            model = model1;
        } else if (*l == '%') {
            float a, b, c, d;
            int s1, s2, s3, s4;
            sscanf(l, "%s %s %f %f %f %f %d %d %d %d", tag, group, &a, &b, &c, &d, &s1, &s2, &s3, &s4);
            int g = 0;
            while (g < gNumAnimGroups_5db && strcmp(group, AnimGroupName_5db(g)))
                g++;
            char* r = gWeaponEffects_d162e8[0] + (g - 11) * 0x18;
            *(short*)(r + 0x10) = (short)s1;
            *(float*)r = a;
            *(float*)(r + 4) = b;
            *(short*)(r + 0x12) = (short)s2;
            *(float*)(r + 8) = c;
            *(float*)(r + 0xc) = d;
            *(short*)(r + 0x14) = (short)s3;
            *(short*)(r + 0x16) = (short)s4;
            continue;
        } else {
            sscanf(l, "%s", name);
            if (!strncmp(name, "ENDWEAPONDATA", 0xd))
                break;
            continue;
        }
        if (model > 0)
            *(int*)(gModelInfos_5db[model] + 0x24) = type;
    }
    FileClose_5db(f);
}

// DATA\melee.dat: combos (START_COMBO .. END_COMBO, nine lines each) and START_LEVELS
// 0x5dc450
void Func_5dc450() {
    for (int c = 0; c < 13; c++) {
        CMeleeCombo_5dc& m = gMeleeCombos_ca4908[c];
        m.field_4 = 1.5f;
        m.animGroup = 0x21;
        for (int i = 0; i < 5; i++) {
            m.rangeA[i] = 100.0f;
            m.rangeB[i] = 100.0f;
            m.radius[i] = 1.0f;
            m.hitLevel[i] = 7;
            m.damage[i] = 0;
            m.animA[i] = 0;
            m.animB[i] = 0;
        }
        m.field_44 = 0.0f;
        m.flags = 0;
        m.field_48 = 100.0f;
        m.field_4c = 100.0f;
    }
    for (int i = 0; i < 5; i++) {
        gMeleeLevels_ca5008[i][0] = 0.0f;
        gMeleeLevels_ca5008[i][1] = 0.75f;
        gMeleeLevels_ca5008[i][2] = 0.0f;
    }
    FILE* f = FileOpen("DATA\\melee.dat", "rb");
    char inCombo = 0, inLevels = 0;
    int combo = 0, line = 0;
    char key[32], str[32];
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#' || !*l)
            continue;
        if (!strncmp(l, "END_MELEE_DATA", 0xe))
            break;
        if (!inCombo && !inLevels) {
            if (!strncmp(l, "START_COMBO", 0xb))
                inCombo = 1;
            else if (!strncmp(l, "START_LEVELS", 0xc))
                inLevels = 1;
            continue;
        }
        if (!strncmp(l, "END_COMBO", 9)) {
            if (inCombo)
                combo++;
            line = 0;
            inCombo = 0;
            inLevels = 0;
            continue;
        }
        if (inLevels) {
            float a = 0.0f, b = 0.75f, c = 0.0f;
            sscanf(l, "%s %f %f %f", key, &a, &b, &c);
            gMeleeLevels_ca5008[line][0] = a;
            gMeleeLevels_ca5008[line][1] = b;
            gMeleeLevels_ca5008[line][2] = c;
            line++;
            continue;
        }
        CMeleeCombo_5dc& m = gMeleeCombos_ca4908[combo];
        float a, b, c, t;
        int dmg, ia, ib;
        switch (line++) {
        case 0:
            sscanf(l, "%s %s", key, str);
            for (int i = 0; i < g_bc6120_5dc; i++)
                if (!strcmp(str, AnimGroupName_4ddb70(i))) {
                    m.animGroup = i;
                    break;
                }
            break;
        case 1:
            sscanf(l, "%s %f", key, &a);
            m.field_4 = a;
            break;
        case 2: case 3: case 4: case 5: case 6: {
            int k = line - 3;
            t = 0.0f;
            sscanf(l, "%s %f %f %f %s %d %d %d %f", key, &a, &b, &c, str, &dmg, &ia, &ib, &t);
            m.rangeA[k] = a * (float)0.03333333507180214;
            m.rangeB[k] = b * (float)0.03333333507180214;
            m.radius[k] = c;
            m.hitLevel[k] = MeleeHitLevel_5da970(str);
            m.damage[k] = (unsigned char)dmg;
            m.animA[k] = MeleeAnimId_5da9c0(ia);
            m.animB[k] = MeleeAnimId_5da9c0(ib);
            if (t > 0.0f)
                m.field_44 = t * (float)0.03333333507180214;
            break;
        }
        case 7:
            sscanf(l, "%s %f %f", key, &a, &b);
            m.field_48 = a * (float)0.03333333507180214;
            m.field_4c = (float)0.03333333507180214 * b;
            break;
        case 8: {
            int x;
            sscanf(l, "%s %x", key, &x);
            m.flags = (short)x;
            break;
        }
        }
    }
    FileClose(f);
}

// 0x5dc9a0
void CLinkList_5dc9a0::Init(int n) {
    nodes = new CLinkNode_5dc[n];
    freeHead.next = &freeTail;
    usedHead.next = &usedTail;
    usedTail.prev = &usedHead;
    freeTail.prev = &freeHead;
    for (int i = n - 1; i >= 0; i--) {
        CLinkNode_5dc* p = &nodes[i];
        p->next = freeHead.next;
        freeHead.next->prev = p;
        p->prev = &freeHead;
        freeHead.next = p;
    }
}
extern CLinkList_5dc9a0 gList_bd6210; // 0xbd6210

// Event 0x15 (window handle): 0x637b20, then 0x5dac70.
// 0x5dca20
int Func_5dca20(int hWnd) {
    if (Func_637b20(hWnd))
        return Func_5dac70();
    return 0;
}

void Func_5d7d50();                           // 0x5d7d50 (above)

struct CSurfaceInfos_c0c750 {
    void Func_577bb0(); // 0x577bb0
};
void Func_5dd1c0();                           // 0x5dd1c0
void Func_5d8f70(int a);                      // 0x5d8f70
void Func_5d95f0();                           // 0x5d95f0
void Func_45e7f0();                           // 0x45e7f0
struct CClass_c41308 {
    bool Func_5b5110(); // 0x5b5110
};
struct CClass_c9d5c8 {
    bool Func_635000(); // 0x635000
};
struct CClass_ca21e0 {
    bool Func_635e00(); // 0x635e00
};
extern CClass_caca10 gObj_caca10;               // 0xcaca10
extern CSurfaceInfos_c0c750 gObj_c0c750;               // 0xc0c750
extern CClass_93c998_5d4b60 gObj_93c998_b;      // 0x93c998
extern CClass_c41308 gObj_c41308;               // 0xc41308
extern CClass_c9d5c8 gObj_c9d5c8;               // 0xc9d5c8
extern CClass_ca21e0 gObj_ca21e0;               // 0xca21e0

void Func_5d8d50();                    // 0x5d8d50
// ---- 0x5dcab0: loads the default decision makers (*.ped / *.grp files, names from the strings).
// The 0xf1c0-byte singleton at 0xc97e78 holds tables of 41 entries of 0x3c bytes.
void Func_624030(int i);                                // 0x624030
bool LoadDecisionFile_623cd0(const char* name, CDecision_5dcab0* out); // 0x623cd0
int  Func_6243d0(const char* name, unsigned char type, bool group);    // 0x6243d0

static CDecisionMakers_5dcab0* GetDecisionMakers_5dcab0() {
    if (!gDecisionMakers_c97e78)
        gDecisionMakers_c97e78 = new CDecisionMakers_5dcab0;
    return gDecisionMakers_c97e78;
}

// 0x5dcab0
void Func_5dcab0() {
    GetDecisionMakers_5dcab0()->Func_61cb60();
    for (int i = 0; i < 20; i++)
        Func_624030(i);
    CDecision_5dcab0 tmp[41];
    for (int i = 0; i < 41; i++)
        tmp[i].Reset();
    static const char* const files[5] = {"RANDOM.ped", "m_norm.ped", "m_plyr.ped", "RANDOM.grp", "MISSION.grp"};
    for (int k = 0; k < 5; k++) {
        for (int i = 0; i < 41; i++)
            tmp[i].Reset();
        LoadDecisionFile_623cd0(files[k], tmp);
        CDecision_5dcab0* dst = GetDecisionMakers_5dcab0()->defaults[k].decisions;
        for (int i = 0; i < 41; i++)
            dst[i].Set(&tmp[i]);
    }
    Func_6243d0("GangMbr.ped", 0, 0);
    Func_6243d0("Cop.ped", 0, 0);
    Func_6243d0("R_Norm.ped", 0, 0);
    Func_6243d0("R_Tough.ped", 0, 0);
    Func_6243d0("R_Weak.ped", 0, 0);
    Func_6243d0("Fireman.ped", 0, 0);
    Func_6243d0("m_empty.ped", 0, 0);
    Func_6243d0("Indoors.ped", 0, 0);
    Func_6243d0("RANDOM.grp", 1, 0);
    Func_6243d0("RANDOM2.grp", 1, 0);
}

void Func_5b10e0(); // 0x5b10e0
void Func_566000(); // 0x566000
void Func_5603b0(); // 0x5603b0
void Func_54cf20(); // 0x54cf20
void Func_443e60(); // 0x443e60
void Func_446780(); // 0x446780
void Func_43cd50(); // 0x43cd50
void Func_43d0e0(); // 0x43d0e0
void Func_5687e0(); // 0x5687e0
void Func_568ca0(); // 0x568ca0
void Func_541b50(); // 0x541b50
void Func_4a3090(); // 0x4a3090
void Func_75cad0(); // 0x75cad0
void Func_638000(); // 0x638000
void Func_75fe80(); // 0x75fe80
void Func_73be00(); // 0x73be00
void Func_414940(); // 0x414940
void Func_72a1c0(); // 0x72a1c0
void Func_4423b0(); // 0x4423b0
void Func_4a2d80(); // 0x4a2d80
void Func_49f480(); // 0x49f480
void Func_586200(); // 0x586200
void Func_57abf0(); // 0x57abf0
void Func_6cc7e0(); // 0x6cc7e0
void Func_45dbd0(); // 0x45dbd0
void Func_464ef0(); // 0x464ef0
void Func_57c3d0(); // 0x57c3d0
void Func_5d9dd0(); // 0x5d9dd0
void Func_4dfba0(); // 0x4dfba0
void Func_4224e0(); // 0x4224e0
void Func_5d9f00(); // 0x5d9f00
void Func_4d0a90(); // 0x4d0a90
void Func_458e20(); // 0x458e20
void Func_6f45e0(); // 0x6f45e0
void Func_44a000(); // 0x44a000
void Func_5144c0(); // 0x5144c0
void Func_408720(); // 0x408720
void Func_5da210(); // 0x5da210
struct CObj_9e6a90 {
    void Func_450940(); // 0x450940
};
extern CObj_9e6a90 gObj_9e6a90; // 0x9e6a90
void Func_450b90(); // 0x450b90
void Func_5dc450(); // 0x5dc450
void Func_43a850(); // 0x43a850
struct CFx_b125e0_5dd {
    void Func_4a5030(); // 0x4a5030
};
extern CFx_b125e0_5dd gFx_b125e0_5dd; // 0xb125e0
void Func_764d40(int a);           // 0x764d40
bool Func_5f9900();                // 0x5f9900
bool Func_732ea0();                // 0x732ea0
void Func_6cc7a0(int a);           // 0x6cc7a0
void Func_4ddfe0(const char* s);   // 0x4ddfe0
void CreateEmptyTxd(int slot);     // 0x765fe0
extern char g_bffbbc_5dd[];        // 0xbffbbc: level list file name
extern int g_bffbdc_5dd; // 0xbffbdc
extern int g_bffbe4_5dd; // 0xbffbe4
extern int  g_bffbb8_5dd;          // 0xbffbb8: "generic" dictionary slot
extern int g_bc6120_5dd; // 0xbc6120
extern int g_bc6124_5dd; // 0xbc6124
extern int g_bc6128_5dd; // 0xbc6128
extern char gWeaponInfos_d164e8[80][0x70]; // 0xd164e8: weapon infos
extern char gWeaponEffects_d162e8[21][0x18]; // 0xd162e8
void LoadWeaponData_5dbd50();              // 0x5dbd50
// weapon info init: defaults, then DATA\WEAPON.DAT
// 0x5dcf10
void InitWeaponInfo_5dcf10() {
    for (int i = 0; i < 80; i++) {
        int* p = (int*)(gWeaponInfos_d164e8[i] + 4);
        p[0] = 0;
        *(short*)(p + 7) = 0;
        p[1] = 0;
        *(short*)((char*)p + 0x1e) = 0;
        *(float*)&p[0xd] = 1.0f;
        p[8] = 0;
        *(float*)&p[0xe] = 1.0f;
        p[9] = 0;
        p[-1] = 0;
        p[0xf] = 0;
        p[2] = -1;
        p[0x10] = 0;
        p[3] = -1;
        p[0x11] = 0;
        p[4] = -1;
        p[0x12] = 0;
        p[6] = 0;
        p[0x13] = 0;
        p[10] = 0;
        p[0x14] = 0;
        p[0xb] = 1;
        p[0x15] = 0;
        p[0xc] = 0;
        p[0x16] = 0;
        p[5] = 0;
        p[0x17] = 0;
        p[0x1a] = 0x1040000;
        p[0x18] = 0;
        p[0x19] = 0;
    }
    for (int i = 0; i < 21; i++) {
        int* p = (int*)(gWeaponEffects_d162e8[i] + 4);
        p[-1] = 0;
        p[0] = 0;
        p[3] = 0;
        p[1] = 0;
        p[4] = 0;
        p[2] = 0;
    }
    LoadWeaponData_5dbd50();
}

// game initialise, step 1: dictionaries "generic" / "particle", pools, world and the subsystems
// 0x5dd000
bool Func_5dd000(const char* dat) {
    Func_5b10e0();
    strcpy(g_bffbbc_5dd, dat);
    Func_566000();
    Func_5603b0();
    Func_54cf20();
    Func_764d40(0);
    g_bffbdc_5dd = 0;
    g_bffbe4_5dd = 0;
    g_bffbb8_5dd = AddTxdSlot("generic");
    CreateEmptyTxd(g_bffbb8_5dd);
    AddTxdRef(g_bffbb8_5dd);
    int particle = AddTxdSlot("particle");
    LoadTxd(particle, "MODELS\\PARTICLE.TXD");
    AddTxdRef(particle);
    SetCurrentTxd(g_bffbb8_5dd);
    Func_443e60();
    Func_446780();
    Func_43cd50();
    Func_43d0e0();
    Func_5687e0();
    if (!Func_5f9900() || !Func_732ea0())
        return false;
    Func_568ca0();
    Func_541b50();
    Func_4a3090();
    Func_75cad0();
    Func_638000();
    Func_75fe80();
    Func_73be00();
    Func_414940();
    Func_72a1c0();
    Func_4423b0();
    Func_4a2d80();
    Func_49f480();
    Func_586200();
    Func_57abf0();
    Func_6cc7e0();
    Func_6cc7a0(0);
    Func_45dbd0();
    Func_464ef0();
    Func_57c3d0();
    g_bc6124_5dd = 0;
    g_bc6128_5dd = 0;
    g_bc6120_5dd = 0x76;
    gList_bd6210.Init(0x32);
    Func_5d9dd0();
    Func_4ddfe0("ped");
    Func_4dfba0();
    Func_4224e0();
    Func_5d9f00();
    Func_4d0a90();
    Func_458e20();
    Func_6f45e0();
    Func_44a000();
    Func_5144c0();
    Func_408720();
    Func_5da210();
    gObj_9e6a90.Func_450940();
    Func_450b90();
    Func_5dc450();
    Func_43a850();
    gFx_b125e0_5dd.Func_4a5030();
    return true;
}

// 0x5dd1c0
void Func_5dd1c0() {
    gEntries_c98f84 = new CEntry_5dd1c0[43];
    for (int i = 0; i < 43; i++) {
        gEntries_c98f84[i].field_0 = 0;
        gEntries_c98f84[i].field_1c = 20.0f;
        gEntries_c98f84[i].field_20 = 15.0f;
        gEntries_c98f84[i].field_24[0] = 50;
        gEntries_c98f84[i].field_24[1] = 50;
        gEntries_c98f84[i].field_24[2] = 50;
        gEntries_c98f84[i].field_24[3] = 50;
        gEntries_c98f84[i].field_28 = 1.0f;
        gEntries_c98f84[i].field_2c = 1.0f;
        gEntries_c98f84[i].field_30 = 0;
        gEntries_c98f84[i].field_32 = 0;
    }
    Func_5d8d50();
    Func_5dcab0();
}

// State 5 game initialisation (first part): a sequence of subsystem inits; false at the first
// one that fails. 0x5daeb0 runs on 0xcaca10 before its first float is overwritten (sic order).
// 0x5dd290
bool Func_5dd290() {
    Func_5d7d50();
    gObj_caca10.Func_5daeb0();
    gObj_caca10.f[0] = 0.1f;
    gObj_caca10.f[1] = 0.9f;
    gObj_caca10.f[2] = 1.0f;
    gObj_caca10.f[3] = 0.8f;
    gObj_caca10.f[4] = 0.98f;
    gObj_c0c750.Func_577bb0();
    Func_5dd1c0();
    Func_5d8f70(0);
    Func_5d95f0();
    Func_45e7f0();
    if (!gObj_93c998_b.Func_5d4b60() || !gObj_c41308.Func_5b5110() || !gObj_c9d5c8.Func_635000())
        return false;
    return !gObj_ca21e0.Func_635e00();
}

// ---- Procedural interior furniture (data\furnitur.dat): GROUP / SUBGROUP / ITEM lines. The
// furniture manager at 0xc384f8 holds 9 groups of 0xc bytes; items are 0x14-byte records at 0xc3b370.
#include "List_4b0300.h"
struct CFurnGroup_5de {
    bool Func_5a6560(int sub, int a1, int a2, int a3, int a4, unsigned char a5, unsigned char a6, unsigned char a7); // 0x5a6560
    bool Func_5de170(int sub, short model, short a2, char a3, char a4, char a5); // 0x5de170
    char* m_first; // +0x0 first subgroup record (next at +4)
    char pad_4[0x8];
};
struct CFurnitureMgr_5de {
    int Func_5dd340(const char* name); // 0x5dd340 group index of a GROUP name
    int Func_5dd4d0(const char* name); // 0x5dd4d0 subgroup index of a SUBGROUP name
    void Func_5de2f0();                // 0x5de2f0 reads data\furnitur.dat
    CFurnGroup_5de m_groups[9];        // +0x0
};
extern CFurnitureMgr_5de gFurnitureMgr_c384f8;  // 0xc384f8
extern unsigned short gNumFurnItems_c384f0;     // 0xc384f0
extern unsigned short gNumFurnSubgroups_c384f4; // 0xc384f4
extern char gFurnItems_c3b370[256][0x14];       // 0xc3b370
extern char gFurnNodes_c38564[0x200][0x10];     // 0xc38564
extern CList_4b0300 gFurnFreeList_c3a564;       // 0xc3a564
int Func_5a6520();                              // 0x5a6520 (returns 1)
char* LoadLine_5de(FILE* f);                    // 0x547000
void* GetModelInfoByName_5de(const char* name, int* id); // 0x4cf9a0

// 0x5dd340
int CFurnitureMgr_5de::Func_5dd340(const char* name) {
    if (strcmp(name, "IT_SHOP") == 0) return 0;
    if (strcmp(name, "IT_OFFICE") == 0) return 1;
    if (strcmp(name, "IT_LOUNGE") == 0) return 2;
    if (strcmp(name, "IT_BEDROOM") == 0) return 3;
    if (strcmp(name, "IT_KITCHEN") == 0) return 4;
    return strcmp(name, "IT_MISC") == 0 ? 8 : -1;
}

// 0x5dd4d0
int CFurnitureMgr_5de::Func_5dd4d0(const char* name) {
    if (strcmp(name, "SHOP_UNIT1_L") == 0) return 0;
    if (strcmp(name, "SHOP_UNIT1_R") == 0) return 1;
    if (strcmp(name, "SHOP_UNIT1_M") == 0) return 2;
    if (strcmp(name, "SHOP_UNIT2_L") == 0) return 3;
    if (strcmp(name, "SHOP_UNIT2_R") == 0) return 4;
    if (strcmp(name, "SHOP_UNIT2_M") == 0) return 5;
    if (strcmp(name, "SHOP_UNIT3_L") == 0) return 6;
    if (strcmp(name, "SHOP_UNIT3_R") == 0) return 7;
    if (strcmp(name, "SHOP_UNIT3_M") == 0) return 8;
    if (strcmp(name, "SHOP_UNIT4_L") == 0) return 9;
    if (strcmp(name, "SHOP_UNIT4_R") == 0) return 10;
    if (strcmp(name, "SHOP_UNIT4_M") == 0) return 11;
    if (strcmp(name, "SHOP_CHECKOUTS") == 0) return 12;
    if (strcmp(name, "SHOP_BASKETS") == 0) return 13;
    if (strcmp(name, "SHOP_LIGHTS") == 0) return 14;
    if (strcmp(name, "OFFICE_DESKS") == 0) return 0;
    if (strcmp(name, "OFFICE_CHAIRS") == 0) return 1;
    if (strcmp(name, "OFFICE_WATERCOOLERS") == 0) return 2;
    if (strcmp(name, "OFFICE_FILINGCABS") == 0) return 3;
    if (strcmp(name, "LOUNGE_SOFAS") == 0) return 0;
    if (strcmp(name, "LOUNGE_CHAIRS") == 0) return 1;
    if (strcmp(name, "LOUNGE_TVSTANDS") == 0) return 2;
    if (strcmp(name, "LOUNGE_TVS") == 0) return 3;
    if (strcmp(name, "LOUNGE_TABLES") == 0) return 4;
    if (strcmp(name, "LOUNGE_LAMPS") == 0) return 5;
    if (strcmp(name, "LOUNGE_HIFI_TABLES") == 0) return 6;
    if (strcmp(name, "LOUNGE_VIDEOS") == 0) return 7;
    if (strcmp(name, "LOUNGE_HIFIS") == 0) return 8;
    if (strcmp(name, "LOUNGE_CONSOLES") == 0) return 9;
    if (strcmp(name, "BEDROOM_BEDS") == 0) return 0;
    if (strcmp(name, "BEDROOM_TABLES") == 0) return 1;
    if (strcmp(name, "BEDROOM_DRAWERS") == 0) return 2;
    if (strcmp(name, "BEDROOM_WARDROBES") == 0) return 3;
    if (strcmp(name, "KITCHEN_UNIT_L") == 0) return 0;
    if (strcmp(name, "KITCHEN_UNIT_M") == 0) return 1;
    if (strcmp(name, "KITCHEN_UNIT_R") == 0) return 2;
    if (strcmp(name, "KITCHEN_UNIT_SINKS") == 0) return 3;
    if (strcmp(name, "KITCHEN_UNIT_FRIDGES") == 0) return 4;
    if (strcmp(name, "KITCHEN_UNIT_OVENS") == 0) return 5;
    if (strcmp(name, "KITCHEN_UNIT_WASHERS") == 0) return 6;
    if (strcmp(name, "KITCHEN_UNIT_CORNERS") == 0) return 7;
    if (strcmp(name, "KITCHEN_MICROWAVES") == 0) return 8;
    if (strcmp(name, "KITCHEN_TOASTERS") == 0) return 9;
    if (strcmp(name, "KITCHEN_TVS") == 0) return 10;
    if (strcmp(name, "MISC_PLANTS") == 0) return 0;
    if (strcmp(name, "MISC_LIGHTS") == 0) return 1;
    if (strcmp(name, "MISC_RUGS") == 0) return 2;
    if (strcmp(name, "MISC_PLATES") == 0) return 3;
    if (strcmp(name, "MISC_FOOD") == 0) return 4;
    if (strcmp(name, "MISC_MAGAZINES") == 0) return 5;
    return strcmp(name, "MISC_CLOTHES") == 0 ? 6 : -1;
}

// adds an item of the model to every record of subgroup sub (at most 256 items); its size in whole
// units (rounded up past 0.02) from the model's bounding box, plus 0.5 when the record's +0x1a is 0
// 0x5de170
bool CFurnGroup_5de::Func_5de170(int sub, short model, short a2, char a3, char a4, char a5) {
    extern char* gModelInfos_5db[20000]; // 0xb12818
    for (char* r = m_first; r; r = *(char**)(r + 4)) {
        if (*(int*)(r + 8) != sub || gNumFurnItems_c384f0 >= 0x100)
            continue;
        char* it = gFurnItems_c3b370[gNumFurnItems_c384f0++];
        *(short*)(it + 8) = model;
        *(short*)(it + 0xa) = a2;
        float* box = *(float**)(gModelInfos_5db[(unsigned short)model] + 0x14);
        float w, d;
        if (r[0x1a]) {
            w = box[3] - box[0];
            d = box[4] - box[1];
        } else {
            w = box[3] + 0.5;
            d = box[4] + 0.5;
        }
        int n = (int)w;
        char c = (char)n;
        if (w - n >= 0.02)
            c++;
        it[0xc] = c;
        n = (int)d;
        c = (char)n;
        if (d - n >= 0.02)
            c++;
        it[0xd] = c;
        it[0xf] = a4;
        it[0xe] = a3;
        it[0x13] = a5;
        it[0x10] = r[0x18];
        it[0x11] = r[0x19];
        it[0x12] = r[0x1a];
        ((CList_4b0300*)(r + 0xc))->AddToFront((CListNode_4b0300*)it);
    }
    return true;
}

// 0x5de2f0
void CFurnitureMgr_5de::Func_5de2f0() {
    char msg[128];
    char name[64];
    char word[32];
    int v[7];
    int model;
    FILE* f = FileOpen("data\\furnitur.dat", "rb");
    int group = -1;
    int sub = -1;
    for (char* line = LoadLine_5de(f); line; line = LoadLine_5de(f)) {
        if (*line == '#' || *line == '\0')
            continue;
        sscanf(line, "%s", word);
        if (strcmp(word, "GROUP:") == 0) {
            sscanf(line, "%s %s", word, name);
            group = Func_5dd340(name);
        } else if (strcmp(word, "SUBGROUP:") == 0) {
            sscanf(line, "%s %s %d %d %d %d %d %d %d", word, name, &v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6]);
            sub = Func_5dd4d0(name);
            m_groups[group].Func_5a6560(sub, v[0], v[1], v[2], v[3], (unsigned char)v[4], (unsigned char)v[5], (unsigned char)v[6]);
        } else if (strcmp(word, "ITEM:") == 0) {
            sscanf(line, "%s %s %d %d %d %d", word, name, &v[0], &v[1], &v[2], &v[3]);
            if (GetModelInfoByName_5de(name, &model))
                m_groups[group].Func_5de170(sub, (short)model, (short)v[0], (char)v[1], (char)v[2], (char)v[3]);
            else
                sprintf(msg, "Cannot find model %s", name);
        }
    }
    FileClose(f);
}

// the interior manager at 0xc3c788 (8 interiors of 0x794 bytes, then 8 records of 0xbc at +0x3cac)
struct CInteriorMgr2_5de {
    void Func_5ae460(CListNode_4b0300* node); // 0x5ae460 onto the list at +0x3ca0
};
extern CInteriorMgr2_5de gInteriorMgr2_c3c788; // 0xc3c788
// called through an alias: the definition above would be inlined
struct CFurnitureMgrAlias_5de { void Func_5de2f0(); }; // 0x5de2f0
extern CFurnitureMgrAlias_5de gFurnitureMgrAlias_c384f8; // 0xc384f8
// 0x5de7d0
bool CInteriorMgr_5d7::Func_5de7d0() {
    char* self = (char*)this;
    *(short*)(self + 0x4750) = 0x100;
    self[0x4752] = 1;
    char* p = self;
    for (int i = 8; i != 0; i--) {
        gInteriorMgr2_c3c788.Func_5ae460((CListNode_4b0300*)p);
        p += 0x794;
    }
    p = self + 0x3cac;
    for (int i = 0; i < 8; i++) {
        p[0xc] = (char)i;
        ((CList_4b0300*)(self + 0x4298))->AddToFront((CListNode_4b0300*)p);
        p += 0xbc;
    }
    gNumFurnSubgroups_c384f4 = 0;
    gNumFurnItems_c384f0 = 0;
    for (char* n = gFurnNodes_c38564[0]; n < (char*)&gFurnFreeList_c3a564; n += 0x10)
        gFurnFreeList_c3a564.AddToFront((CListNode_4b0300*)n);
    for (CFurnGroup_5de* g = gFurnitureMgr_c384f8.m_groups; g < (CFurnGroup_5de*)gFurnNodes_c38564; g++)
        Func_5a6520();
    gFurnitureMgrAlias_c384f8.Func_5de2f0();
    *(int*)(self + 0x473c) = 0;
    *(int*)(self + 0x42a4) = 0;
    *(int*)(self + 0x43a8) = 0;
    *(int*)(self + 0x472c) = 0x1010101;
    *(int*)(self + 0x4730) = 0x1010101;
    *(int*)(self + 0x4734) = 0x1010101;
    *(int*)(self + 0x4738) = 0x1010101;
    *(int*)(self + 0x4754) = 0xfffd40e0;
    return true;
}

// 0x5de990
void Func_5de990(int a0) { Func_5e31d0(a0); }

// 0x5de9a0
void Func_5de9a0(int a0) { Func_5e3190(a0); }

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_943f40; // 0x943f40
// 0x89b820 target: ??__Eg_c5d100@@YAXXZ
float g_c5d100 = g_943f40 * 10.0; // 0xc5d100
extern float g_943f88; // 0x943f88
// 0x89b840 target: ??__Eg_c5d108@@YAXXZ
float g_c5d108 = g_943f88 * 10.0; // 0xc5d108
