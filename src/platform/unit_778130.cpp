#include "Placeable.h"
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
#include "Rgba_72f340.h"
#include "RwGlobals.h"

// Unit 0x778130-0x778630 (split from platform/unit_70a21d.cpp; start: medium objmap boundary).
void GxtStrcpy(const char* src, char* dst);        // (unit_734240.cpp)
void FontSetScale(float x, float y);               // (unit_734240.cpp)
void FontSetColor(CRGBA_72f340 c);                 // (unit_734240.cpp)
void Font_736d30(unsigned char a);                 // (unit_734240.cpp)
void Font_736d70(float a);                         // (unit_734240.cpp)
void Font_736d90(float a);                         // (unit_734240.cpp)
void Font_736db0(CRGBA_72f340 c);                  // (unit_734240.cpp)
void Font_736e60(unsigned char edge);              // (unit_734240.cpp)
void Font_736e80(unsigned char a);                 // (unit_734240.cpp)
void Font_736ef0(unsigned char a);                 // (unit_734240.cpp)
void PrintString(float x, float y, const char* s); // (unit_734240.cpp)
struct CRGBA_72f340;

extern int gTriggerA_d18880[16]; // 0xd18880: debug trigger display counters
extern int gTriggerB_d188c0[16]; // 0xd188c0
extern int gTrapA_d18800[16];    // 0xd18800
extern int gTrapB_d18840[16];    // 0xd18840
static void PrintCounter_7782d0(int* counters, int i, const char* fmt, int n, float x, unsigned y) {
    char s[256], g[256];
    if (!counters[i])
        return;
    sprintf(s, fmt, n);
    GxtStrcpy(s, g);
    PrintString(x, (float)y, g);
    counters[i]--;
}
// name inferred: dead object: a char setter at +0x3c (0x778580) and an int setter at +0x44 (0x778590)
class CByteIntSetters_778130 {
public:
    void Func_778580(char a0);
    void Func_778590(int a0);
    char pad_0[0x3c];
    char field_3c; // +0x3c
    char pad_3d[0x7];
    int field_44; // +0x44
};

// debug overlay: "Trigger: n" / "Trap: n" while their counters run
// 0x7782d0
void Func_7782d0() {
    FontSetColor(CRGBA_72f340(200, 200, 200, 0xff));
    Font_736d30(1);
    FontSetScale(0.5f, 0.8f);
    Font_736e60(2);
    Font_736db0(CRGBA_72f340(0, 0, 0, 0xff));
    Font_736e80(1);
    Font_736d70(640.0f);
    Font_736d90(0.0f);
    Font_736ef0(1);
    unsigned y = 0x8c;
    for (int i = 0; y < 0x14c; i++, y += 0xc) {
        PrintCounter_7782d0(gTriggerA_d18880, i, "Trigger: %d", i, 30.0f, y);
        PrintCounter_7782d0(gTriggerB_d188c0, i, "Trigger: %d", i + 0x10, 160.0f, y);
    }
    y = 0x8c;
    for (int i = 0; y < 0x14c; i++, y += 0xc) {
        PrintCounter_7782d0(gTrapA_d18800, i, "Trap: %d", i, 350.0f, y);
        PrintCounter_7782d0(gTrapB_d18840, i, "Trap: %d", i + 0x10, 450.0f, y);
    }
}

// Empty (called first by 0x54b8c0).
// 0x778580
void CByteIntSetters_778130::Func_778580(char a0) { field_3c = a0; }

// 0x778590
void CByteIntSetters_778130::Func_778590(int a0) { field_44 = a0; }

// 0x7785f0
void Func_7785f0() {}

// Empty.
// 0x778600
void Func_778600() {}

struct CRange_778610 {
    void* lo;
    void* hi;
};

// lo <= p < hi.
// 0x778610
int PtrInRange(void* p, CRange_778610* r) { return p >= r->lo && p < r->hi; }

extern RwGlobals* gRwEngineInstance_778130; // 0xd23664: RenderWare engine instance (function table, +0x114)
// 0x778280
void Func_778280() {
    char s[15];
    memcpy(s, "This is a test", sizeof(s));
    (*(void (**)(char*, const char*))&gRwEngineInstance_778130->stringFuncs.vecStrcmp)(s, "This is a test");
}
