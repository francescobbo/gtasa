// Boundary: unproven: the second run after the TXD readers (0x7657e0-0x765bc0): the CAPS.DAT read, the
// wait loop (0x765b40; its progress screen 0x765890 is in ProgressScreen.cpp), and the CDirectory
// allocation (0x765bc0). Shares no global with TxdStreamRead.cpp.

#include "Common.h"
#include <new>
#include "RGBA.h"
#include "Pad.h"
#include "KeyboardState.h"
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
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileRead(FILE* f, void* buf, int size);         // 0x5488f0
int FileClose(FILE* f);                             // 0x548970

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
        if (gNewKeyState.extended[0] != 0 && gOldKeyState.extended[0] == 0) break;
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

// Constant-return routines retained by retail; original owning type is unestablished.
// 0x765860
char Func_765860() { return 1; }

// 0x765870
char Func_765870() { return 1; }
