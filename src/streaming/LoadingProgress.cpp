// Boundary: unproven: the second run after the TXD readers (0x7657e0-0x765bc0): the CAPS.DAT read, the
// progress screen (0x765890, draws through the font and rect helpers) and the wait loop (0x765b40), and the CDirectory
// allocation (0x765bc0). Shares no global with TxdStreamRead.cpp.

#include "Common.h"
#include <new>
#include "RGBA.h"
#include "Pad.h"
#include "Sprite2d.h"

#include "Placeable.h"
#include "AEAudioPlatform.h"
#include "RdataConsts.h"
#include "Text.h"
#include "Vector.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "DraftArg.h"
#include "FxManager.h"
#include "Array32.h"
#include "Directory.h"
#include "RwGlobals.h"
#include "AEAudioGameState.h"
#include "rw_api.h"
#include "RwTexture.h"
#include "RwStream.h"


// ---- First-draft pair (Haiku bring-up): CAPS.DAT header read, and a wait loop on the stream flag.
void Func_552d70();                                 // 0x552d70
void Func_765890(int a, int b, const char* c);     // 0x765890
void LoadingScreen(const char* title, const char* text, const char*);              // 0x54e240
int gQuitFlag; // 0xca3dbc wait-loop done flag
short g_c00748; // 0xc00748
short g_c004d8; // 0xc004d8
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileRead(FILE* f, void* buf, int size);         // 0x5488f0
int FileClose(FILE* f);                             // 0x548970

// Callees and data of Func_765890 (draft; placeholders, addresses in comments).
bool BeginClearedFrame(char r, char g, char b, char r2, char g2, char b2, short a);           // 0x54da10
void Func_77aa40();                                                            // 0x77aa40
void Func_737110();                                                            // 0x737110
void SetDefaultRenderStates();                                                            // 0x7615a0
void DrawLoadingScreen();                                                            // 0x59c870
void Font_736e90(unsigned char a, unsigned char b);                                                // 0x736e90
void Font_736e80(unsigned char a);                                                       // 0x736e80
void FontSetScale(float x, float y);                                            // 0x736c00
void Font_736d70(float a);                                                     // 0x736d70
void Font_736ef0(unsigned char a);                                                       // 0x736ef0
void FontSetColor(CRGBA c);                                                     // 0x736ca0
void Font_736d30(unsigned char a);                                                       // 0x736d30
void PrintString(float x, float y, const char* c);                            // 0x738180
void FontRender();                                                            // 0x737b80
void Func_54dbc0();                                                            // 0x54dbc0
extern CText gText; // 0x949960
extern int gScreenH;              // 0xca3db4: timer tick (int)

// 0x765890
void Func_765890(int a, int b, const char* c) {
    float f8, fc, f10, f14, f18, fx;
    CRGBA tmpc; // the original builds each colour in one stack slot (the constructor at 72f340 returns the object)
    Func_77aa40();
    if (!BeginClearedFrame(0, 0, 0, 0, 0, 0, 0xff))
        return;
    Func_737110();
    SetDefaultRenderStates();
    DrawLoadingScreen();
    f18 = (float)200.0 * ((float)gScreenW / (float)640.0);
    fc = (float)240.0 * ((float)gScreenH / (float)448.0);
    f10 = ((float)gScreenW / (float)640.0) * (float)440.0;
    f14 = ((float)gScreenH / (float)448.0) * (float)248.0;
    DrawRect(*(CRect*)&f18, *::new (&tmpc) CRGBA(0x40, 0x40, 0x40, 0xff));
    f18 = ((float)gScreenW / (float)640.0) * (float)200.0;
    fc = ((float)gScreenH / (float)448.0) * (float)240.0;
    f8 = (float)(unsigned)a;
    fx = (float)(unsigned)b;
    f8 = f8 / fx;
    f10 = ((float)240.0 * f8 + (float)200.0) * ((float)gScreenW / (float)640.0);
    f14 = ((float)gScreenH / (float)448.0) * (float)248.0;
    DrawRect(*(CRect*)&f18, *::new (&tmpc) CRGBA(0xff, 0xd9, 0x6a, 0xff));
    f18 = ((float)gScreenW / (float)640.0) * (float)120.0;
    f8 = (float)gScreenH;
    fc = (float)150.0 * (f8 / (float)448.0);
    f10 = (float)gScreenW - f18;
    f14 = f8 - (f8 / (float)448.0) * (float)220.0;
    DrawRect(*(CRect*)&f18, *::new (&tmpc) CRGBA(0x32, 0x32, 0x32, 0xd2));
    Font_736e90(0, 0);
    Font_736e80(1);
    f8 = ((float)gScreenW / (float)640.0) * (float)0.45;
    FontSetScale(f8, ((float)gScreenH / (float)448.0) * (float)0.7);
    f8 = (float)gScreenW - ((float)gScreenW / (float)640.0) * (float)170.0;
    Font_736d70(f8);
    Font_736ef0(1);
    FontSetColor(*::new (&tmpc) CRGBA(0xff, 0xd9, 0x6a, 0xff));
    Font_736d30(1);
    const char* u = gText.Get(c);
    f8 = ((float)gScreenW / (float)640.0) * (float)170.0;
    PrintString(f8, ((float)gScreenH / (float)448.0) * (float)160.0, u);
    FontRender();
    Func_54dbc0();
}

// 0x7657e0
void Func_7657e0(int* a, int* b, int* c, int* d) {
    *a = -1;
    *b = -1;
    *c = -1;
    *d = -1;
    FILE* f = FileOpen("DATA\\CAPS.DAT", "rb");
    if (f) {
        FileRead(f, a, 4);
        FileRead(f, b, 4);
        FileRead(f, c, 4);
        FileRead(f, d, 4);
        FileClose(f);
    }
}

// 0x765b40
void Func_765b40(int a, int b, const char* c) {
    while (gQuitFlag == 0) {
        Func_765890(a, b, c);
        Func_552d70();
        CPad::GetPad(0);
        if (g_c00748 != 0 && g_c004d8 == 0) break;
    }
    gQuitFlag = 0;
    LoadingScreen(0, 0, 0);
    gQuitFlag = 1;
}

// ---- Haiku first draft: 0x765bc0 allocates 0x800 bytes (result unused, EH frame), then a 0x10-byte
// object built with capacity 5000 (CArray32 ctor 0x541bb0, layout in Animation/AnimBlendAggregate.cpp).

// 0x765bc0
bool Func_765bc0() {
    // kept as a raw call: a scalar `new` (??2, no ctor, no EH state) of a 0x800-byte type without a constructor
    // that the binary does not name; `new char[0x800]` would call operator new[] here (<new> is included)
    operator new(0x800);
    new CDirectory(5000);
    return true;
}
