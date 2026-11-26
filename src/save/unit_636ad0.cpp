#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Placeable.h"
#include <new>
void Func_779190(int); // 0x779190
extern char g_lit_ca3c54[]; // 0xca3c54
void Func_779920(int); // 0x779920
void ShowMouseCursor(BOOL); // 0x7793d0

// Unit 0x636ad0-0x637310 (split from unit_627771.cpp; start: medium objmap boundary): save files.
extern char gSaveFilePrefix[]; // 0xca3c98: "<user files dir>\\GTASAsf" (save files GTASAsf<n>.b)

extern char gSaveSlotDates_ca2ed0_b[8][0x46]; // 0xca2ed0
class CUnk_636ad0 { // placeholder: class unknown (row 0x636ad0)
public:
    bool Func_636bd0(CUnk_636ad0* p0);
    int field_0; // +0x0
    int field_4; // +0x4
    int field_8; // +0x8
    int field_c; // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
};

// 0x636ae0
char* SaveSlotDate_636ae0(int slot) { return gSaveSlotDates_ca2ed0_b[slot]; }

// 0x636bd0
bool CUnk_636ad0::Func_636bd0(CUnk_636ad0* p0) {
    if (field_14 == p0->field_14 && field_10 == p0->field_10 && field_c == p0->field_c && field_8 == p0->field_8 && field_4 == p0->field_4 && field_0 == p0->field_0) {
        return true;
    }
    return false;
}

// 0x636c50
void Func_636c50() {}

// 0x636de0
bool Func_636de0() { return false; }

// 0x636e00
int Func_636e00(int a0) { return a0 * 4 + (int)g_lit_ca3c54; }

// 0x636e30
void Func_636e30(const char* dir) { sprintf(gSaveFilePrefix, "%s\\%s", dir, "GTASAsf"); }

DWORD GetTimeMsPrecise(); // 0x779260 (platform/unit_778fa0.cpp)

FILE* FileOpen_636(const char* name, const char* mode); // 0x5488a0
int  FileRead_636(FILE* f, void* buf, int size);        // 0x5488f0
bool FileSeek_636(FILE* f, long off, int origin);       // 0x548930
int  FileClose_636(FILE* f);                            // 0x548970
bool Func_5ecb70(int slot, const char* path);           // 0x5ecb70: check a save file
struct CText_636f30 {
    const char* Get(const char* key); // 0x6cda20
};
extern CText_636f30 gText_949960_636;                  // 0x949960
void Func_6cb9c0(const char* fmt, int n, int a, int b, int c, int d, int e, void* out); // 0x6cb9c0: insert numbers
char* Func_6cd280(const char* s);                       // 0x6cd280: GXT to ASCII
void Func_735c40(const char* ascii, void* out);         // 0x735c40: ASCII to GXT
extern int gSaveSlotState_ca3c54_636[8];                // 0xca3c54: 1 empty, 0 used
extern char gSaveSlotNames_ca3100[8][0x104];            // 0xca3100
extern char gSaveSlotDates_ca2ed0[8][0x46];             // 0xca2ed0
extern int g_ca3da0;                                    // 0xca3da0
// scans the eight save files: name (+4) and SYSTEMTIME (+0x11e) of each
// 0x636f30
void Func_636f30() {
    const char* month = 0;
    g_ca3da0 = 0;
    for (int i = 0; i < 8; i++) {
        gSaveSlotState_ca3c54_636[i] = 1;
        gSaveSlotNames_ca3100[i][0] = 0;
        gSaveSlotDates_ca2ed0[i][0] = 0;
    }
    for (int slot = 0; slot < 8; slot++) {
        char path[260];
        unsigned char buf[0x138];
        sprintf(path, "%s%i%s", gSaveFilePrefix, slot + 1, ".b");
        FILE* f = FileOpen_636(path, "rb");
        if (f) {
            FileSeek_636(f, 5, 0);
            FileRead_636(f, buf, 0x138);
            if (strncmp((char*)buf + 4, "THIS FILE IS NOT VALID YET", 0x1a)) {
                gSaveSlotState_ca3c54_636[slot] = 0;
                memcpy(gSaveSlotNames_ca3100[slot], buf + 4, 0x30);
                gSaveSlotNames_ca3100[slot][0x18] = 0;
            }
            FileClose_636(f);
        }
        if (gSaveSlotState_ca3c54_636[slot] == 0) {
            if (!Func_5ecb70(slot, path)) {
                Func_6cb9c0(gText_949960_636.Get("FEC_SLC"), slot + 1, -1, -1, -1, -1, -1, gSaveSlotNames_ca3100[slot]);
                continue;
            }
            SYSTEMTIME* t = (SYSTEMTIME*)(buf + 0x11e);
            static const char* const months[12] = {"MONTH1", "MONTH2", "MONTH3", "MONTH4", "MONTH5", "MONTH6",
                                                    "MONTH7", "MONTH8", "MONTH9", "MONTH10", "MONTH11", "MONTH12"};
            if (t->wMonth >= 1 && t->wMonth <= 12)
                month = Func_6cd280(gText_949960_636.Get(months[t->wMonth - 1]));
            char date[76];
            sprintf(date, "%02d %s %04d %02d:%02d:%02d", t->wDay, month, t->wYear, t->wHour, t->wMinute, t->wSecond);
            Func_735c40(date, gSaveSlotDates_ca2ed0[slot]);
        }
    }
}

// 0x637260
DWORD Func_637260() { return GetTimeMsPrecise(); }

int ShowCameraRaster(void* cam); // 0x779220 (platform/unit_778fa0.cpp)

// 0x637270
void Func_637270(int a0) { Func_779190(a0); }

// 0x637290
void Func_637290(void* cam) { ShowCameraRaster(cam); }

struct CVector2_7793e0 { float x, y; };
void SetMousePosition(CVector2_7793e0* v); // 0x7793e0 (platform/unit_778fa0.cpp)

int CameraBeginUpdate_7791f0(void* cam); // 0x7791f0
// 0x6372a0
int Func_6372a0(void* cam) { return CameraBeginUpdate_7791f0(cam); }

// 0x6372b0
void Func_6372b0(int a0) { Func_779920(a0); }

// 0x6372e0
void Func_6372e0(BOOL a0) { ShowMouseCursor(a0); }

// 0x6372f0
void Func_6372f0(CVector2_7793e0* v) { SetMousePosition(v); }

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_946394; // 0x946394
// 0x89be50 target: ??__Eg_ca3c94@@YAXXZ
float g_ca3c94 = g_946394 * 10.0; // 0xca3c94
