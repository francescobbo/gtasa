// Boundary: unproven: the original calls 0x765890 (Func_765890, the loading progress screen) from 0x765b40 (Func_765b40, the wait loop in LoadingProgress.cpp); it is a separate object from LoadingProgress.cpp (found by inlining trial).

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
#include "FxManager.h"
#include "Array32.h"
#include "Directory.h"
#include "RwGlobals.h"
#include "AEAudioGameState.h"
#include "rw_api.h"
#include "RwTexture.h"
#include "RwStream.h"

// Callees and data of Func_765890 (draft; placeholders, addresses in comments).
bool BeginClearedFrame(char r, char g, char b, char r2, char g2, char b2, short a);           // 0x54da10
void ProcessWindowMessages();                                                            // 0x77aa40
void InitFontPerFrame();                                                            // 0x737110
void SetDefaultRenderStates();                                                            // 0x7615a0
void DrawLoadingScreen();                                                            // 0x59c870
void FontSetBackground(unsigned char a, unsigned char b);                                                // 0x736e90
void FontSetProportional(unsigned char a);                                                       // 0x736e80
void FontSetScale(float x, float y);                                            // 0x736c00
void FontSetWrapx(float a);                                                     // 0x736d70
void FontSetOrientation(unsigned char a);                                                       // 0x736ef0
void FontSetColor(CRGBA c);                                                     // 0x736ca0
void FontSetFontStyle(unsigned char a);                                                       // 0x736d30
void PrintString(float x, float y, const char* c);                            // 0x738180
void FontRender();                                                            // 0x737b80
void Func_54dbc0();                                                            // 0x54dbc0
extern CText gText; // 0x949960
extern int gScreenH;              // 0xca3db4: timer tick (int)

// 0x765890
void Func_765890(int a, int b, const char* c) {
    float f8, fc, f10, f14, f18, fx;
    CRGBA tmpc; // the original builds each colour in one stack slot (the constructor at 72f340 returns the object)
    ProcessWindowMessages();
    if (!BeginClearedFrame(0, 0, 0, 0, 0, 0, 0xff))
        return;
    InitFontPerFrame();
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
    FontSetBackground(0, 0);
    FontSetProportional(1);
    f8 = ((float)gScreenW / (float)640.0) * (float)0.45;
    FontSetScale(f8, ((float)gScreenH / (float)448.0) * (float)0.7);
    f8 = (float)gScreenW - ((float)gScreenW / (float)640.0) * (float)170.0;
    FontSetWrapx(f8);
    FontSetOrientation(1);
    FontSetColor(*::new (&tmpc) CRGBA(0xff, 0xd9, 0x6a, 0xff));
    FontSetFontStyle(1);
    const char* u = gText.Get(c);
    f8 = ((float)gScreenW / (float)640.0) * (float)170.0;
    PrintString(f8, ((float)gScreenH / (float)448.0) * (float)160.0, u);
    FontRender();
    Func_54dbc0();
}
