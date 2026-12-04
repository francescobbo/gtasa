#include <windows.h>
#include "Camera.h"
#include "PlayerPed.h"
#include "Text.h"
#include "Unk_636e90.h"
#include <string.h>
#include <stdio.h>
#include "Placeable.h"
#include <new>
void SetMainWindowText(int); // 0x779190
extern char g_lit_ca3c54[];  // 0xca3c54
void Func_779920(int);       // 0x779920
void ShowMouseCursor(BOOL);  // 0x7793d0

// Unit 0x636ad0-0x637310 (split from unit_627771.cpp; start: medium objmap boundary): save files.
extern char gSaveFilePrefix[]; // 0xca3c98: "<user files dir>\\GTASAsf" (save files GTASAsf<n>.b)

extern char gSaveSlotDates[8][0x46]; // 0xca2ed0
class CUnk_636ad0 {                  // placeholder: class unknown (row 0x636ad0)
public:
    bool Func_636bd0(CUnk_636ad0* p0);
    int field_0;  // +0x0
    int field_4;  // +0x4
    int field_8;  // +0x8
    int field_c;  // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
};

// 0x636ae0
char* SaveSlotDate_636ae0(int slot) { return gSaveSlotDates[slot]; }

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
int Func_636e00(int a0) { return a0 * 4 + (intptr_t)g_lit_ca3c54; }

// 0x636e30
void Func_636e30(const char* dir) { sprintf(gSaveFilePrefix, "%s\\%s", dir, "GTASAsf"); }

DWORD GetTimeMsPrecise(); // 0x779260 (platform/unit_778fa0.cpp)

FILE* FileOpen(const char* name, const char* mode);                                       // 0x5488a0
int FileRead(FILE* f, void* buf, int size);                                               // 0x5488f0
bool FileSeek(FILE* f, long off, int origin);                                             // 0x548930
int FileClose(FILE* f);                                                                   // 0x548970
bool Func_5ecb70(int slot, const char* path);                                             // 0x5ecb70: check a save file
extern CText gText;                                                                       // 0x949960
void InsertNumbers(const char* fmt, int n, int a, int b, int c, int d, int e, void* out); // 0x6cb9c0: insert numbers
char* Func_6cd280(const char* s);                                                         // 0x6cd280: GXT to ASCII
void GxtStrcpy(const char* ascii, void* out);                                             // 0x735c40: ASCII to GXT
extern int gSaveSlotState_ca3c54_636[8];                                                  // 0xca3c54: 1 empty, 0 used
extern char gSaveSlotNames[8][0x104];                                                     // 0xca3100
extern char gSaveSlotDates[8][0x46];                                                      // 0xca2ed0
extern int g_ca3da0;                                                                      // 0xca3da0
// scans the eight save files: name (+4) and SYSTEMTIME (+0x11e) of each
// 0x636f30
void CUnk_636e90::Func_636f30() {
    const char* month = 0;
    g_ca3da0 = 0;
    for (int i = 0; i < 8; i++) {
        gSaveSlotState_ca3c54_636[i] = 1;
        gSaveSlotNames[i][0] = 0;
        gSaveSlotDates[i][0] = 0;
    }
    for (int slot = 0; slot < 8; slot++) {
        char path[260];
        unsigned char buf[0x138];
        sprintf(path, "%s%i%s", gSaveFilePrefix, slot + 1, ".b");
        FILE* f = FileOpen(path, "rb");
        if (f) {
            FileSeek(f, 5, 0);
            FileRead(f, buf, 0x138);
            if (strncmp((char*)buf + 4, "THIS FILE IS NOT VALID YET", 0x1a)) {
                gSaveSlotState_ca3c54_636[slot] = 0;
                memcpy(gSaveSlotNames[slot], buf + 4, 0x30);
                gSaveSlotNames[slot][0x18] = 0;
            }
            FileClose(f);
        }
        if (gSaveSlotState_ca3c54_636[slot] == 0) {
            if (!Func_5ecb70(slot, path)) {
                InsertNumbers(gText.Get("FEC_SLC"), slot + 1, -1, -1, -1, -1, -1, gSaveSlotNames[slot]);
                continue;
            }
            SYSTEMTIME* t = (SYSTEMTIME*)(buf + 0x11e);
            static const char* const months[12] = {"MONTH1", "MONTH2", "MONTH3", "MONTH4", "MONTH5", "MONTH6",
                                                   "MONTH7", "MONTH8", "MONTH9", "MONTH10", "MONTH11", "MONTH12"};
            if (t->wMonth >= 1 && t->wMonth <= 12)
                month = Func_6cd280(gText.Get(months[t->wMonth - 1]));
            char date[76];
            sprintf(date, "%02d %s %04d %02d:%02d:%02d", t->wDay, month, t->wYear, t->wHour, t->wMinute, t->wSecond);
            GxtStrcpy(date, gSaveSlotDates[slot]);
        }
    }
}

// 0x637260
DWORD Func_637260() { return GetTimeMsPrecise(); }

int ShowCameraRaster(void* cam); // 0x779220 (platform/unit_778fa0.cpp)

// 0x637270
void Func_637270(int a0) { SetMainWindowText(a0); }

// 0x637290
void Func_637290(void* cam) { ShowCameraRaster(cam); }

struct CVector2_7793e0 {
    float x, y;
};
void SetMousePosition(CVector2_7793e0* v); // 0x7793e0 (platform/unit_778fa0.cpp)

int CameraBeginUpdate_7791f0(void* cam); // 0x7791f0
// 0x6372a0
int RsCameraBeginUpdate(void* cam) { return CameraBeginUpdate_7791f0(cam); }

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

// Field offsets follow the original object layout.
class CBulkView_636ad0 {
public:
    void Func_636c10(unsigned char* param_2, unsigned char* param_3, unsigned char* param_4, unsigned char* param_5, unsigned char* param_6, short param_7);
    unsigned int Func_636b10(unsigned int* param_2);
    unsigned int Func_636b70(unsigned int* param_2);
};

// 0x636b10
unsigned int CBulkView_636ad0::Func_636b10(unsigned int* param_2) {
    unsigned int* param_1 = (unsigned int*)this;
    if ((param_1[5] <= param_2[5]) &&
        ((param_1[5] != param_2[5] ||
          ((param_1[4] <= param_2[4] &&
            ((param_1[4] != param_2[4] ||
              ((param_1[3] <= param_2[3] &&
                ((param_1[3] != param_2[3] ||
                  ((param_1[2] <= param_2[2] &&
                    ((param_1[2] != param_2[2] ||
                      ((param_1[1] <= param_2[1] && ((param_1[1] != param_2[1] || (*param_1 <= *param_2)))))))))))))))))))) {
        return 0;
    }
    return 1;
}

// 0x636b70
unsigned int CBulkView_636ad0::Func_636b70(unsigned int* param_2) {
    unsigned int* param_1 = (unsigned int*)this;
    if ((param_2[5] <= param_1[5]) &&
        ((param_1[5] != param_2[5] ||
          ((param_2[4] <= param_1[4] &&
            ((param_1[4] != param_2[4] ||
              ((param_2[3] <= param_1[3] &&
                ((param_1[3] != param_2[3] ||
                  ((param_2[2] <= param_1[2] &&
                    ((param_1[2] != param_2[2] ||
                      ((param_2[1] <= param_1[1] && ((param_1[1] != param_2[1] || (*param_2 <= *param_1)))))))))))))))))))) {
        return 0;
    }
    return 1;
}

// 0x636c10
void CBulkView_636ad0::Func_636c10(unsigned char* param_2, unsigned char* param_3, unsigned char* param_4, unsigned char* param_5, unsigned char* param_6, short param_7) {
    unsigned int* param_1 = (unsigned int*)this;
    *param_1 = (unsigned int)*param_2;
    param_1[1] = (unsigned int)*param_3;
    param_1[2] = (unsigned int)*param_4;
    param_1[3] = (unsigned int)*param_5;
    param_1[4] = (unsigned int)*param_6;
    param_1[5] = (int)param_7;
    return;
}

// ---- 0x636c70, 0x636d30 (first draft, asm-faithful) ----
extern CCamera gCamera;                         // 0xbfc448
extern char* gCamMatrix;                        // 0xbfc45c
extern CVector gCamPos;                         // 0xbfc44c
extern char g_ca3c74;                           // 0xca3c74
extern char g_ca3c75;                           // 0xca3c75
extern char* g_c100d0;                          // 0xc100d0: player 0 info (the ped pointer at +0)
extern unsigned char g_c1021f;                  // 0xc1021f
extern unsigned char g_c100bc;                  // 0xc100bc: current player index
extern char g_c10214[];                         // 0xc10214
extern unsigned char g_9e2630;                  // 0x9e2630
extern char g_9e2631;                           // 0x9e2631
char* FindPlayerPed(int player);                // 0x560ee0
void Func_410790();                             // 0x410790
void Func_40ff50(char* pos);                    // 0x40ff50
void Func_40fd60(char* pos);                    // 0x40fd60
void Func_40fc00(int);                          // 0x40fc00
void Func_54c2f0(int a, int b);                 // 0x54c2f0
void ProcessScripts();                          // 0x46ef30
void Func_4a3260();                             // 0x4a3260
void Func_5bc1d0(int ped, char keepFatMuscle);  // 0x5bc1d0
void Func_62e5a0();                             // 0x62e5a0
void Func_40c220();                             // 0x40c220
void Func_446f00();                             // 0x446f00
void Func_585ee0(int off);                      // 0x585ee0
void Func_56d0b0();                             // 0x56d0b0
void Func_459890();                             // 0x459890
void Func_4493d0(char);                         // 0x4493d0
void Func_572cd0(unsigned short stat, float v); // 0x572cd0
void Func_444150(int a);                        // 0x444150

// 0x636c70
void Func_636c70() {
    gText.Load(false);
    Func_410790();
    Func_40ff50(gCamMatrix ? gCamMatrix + 0x30 : (char*)&gCamPos);
    Func_40fd60(gCamMatrix ? gCamMatrix + 0x30 : (char*)&gCamPos);
    Func_40fc00(0);
    Func_54c2f0(1, 0);
    g_ca3c74 = 1;
    g_ca3c75 = 1;
    gCamera.Fade(0.0f, 0);
    ProcessScripts();
    Func_4a3260();
    Func_5bc1d0((intptr_t)g_c100d0, 0);
    Func_62e5a0();
    Func_40c220();
    Func_446f00();
    g_9e2631 = 0;
    Func_585ee0(g_9e2630);
}

// 0x636d30
void Func_636d30() {
    Func_56d0b0();
    Func_459890();
    int v;
    if (g_c1021f < 200) {
        v = g_c1021f;
    } else {
        v = 200;
    }
    *(float*)(g_c100d0 + 0x540) = (float)v;
    Func_4493d0(0);
    Func_572cd0(0x88, 1.0f);
    Func_444150(0x168);
    *(unsigned short*)(g_c10214 + g_c100bc * 0x190) = 0;
    ((CPlayerPed*)FindPlayerPed(-1))->Func_6271c0();
    ((CPed*)FindPlayerPed(-1))->SetWantedLevel(0);
    Func_54c2f0(1, 0);
}

extern unsigned char gIndexedDraft_9463d0; // 0x9463d0
extern unsigned char gIndexedDraft_9464d0; // 0x9464d0

// 0x637230
unsigned char Func_637230(unsigned char param_1, int param_2) {
    if (param_2 != 0) {
        return (&gIndexedDraft_9464d0)[param_1];
    }
    return (&gIndexedDraft_9463d0)[param_1];
}

int CallShared_5ec940(int);   // 0x5ec940
void* CallShared_636ae0(int); // 0x636ae0

// 0x636ad0
void* Func_636ad0(int arg0) {
    // The original has its own copy of 0x636ae0's body here (not a call to it).
    return gSaveSlotDates[arg0];
}

// 0x636e10
int Func_636e10(int arg0) {
    // The original instruction stream and referenced addresses are the same at 0x5ec940.
    return CallShared_5ec940(arg0);
}

// ---- drafts for 0x636e50, 0x636e90, 0x636ec0 (first draft, asm-faithful) ----
void Func_636d30();         // 0x636d30
void Func_5ec890(int slot); // 0x5ec890
char* GetUserFilesDir();    // 0x778fa0
char Func_5ece00(int);      // 0x5ece00 (the caller pushes one 0 arg; the definition in unit_5ead60.cpp takes none; its result is read as char)
extern char g_lit_8a3568[]; // 0x8a3568: mode string of FileOpen

// 0x636e50
// asm: pops 1 byte, runs the save, returns 0 when it succeeded, else 2 (matches menu caller, which treats it as bool)
char __stdcall Func_636e50(char s) {
    Func_5ec890(s);
    g_ca3da0 = 0;
    GetUserFilesDir();
    Func_636d30();
    char ok = Func_5ece00(0); // sic: the result is used as a char (al)
    char m = (char)(-(ok != 0)) & (char)0xfe;
    return (char)(m + 2);
}

// 0x636e90
void CUnk_636e90::Func_636e90(int slot, char* path) {
    sprintf(path, "%s%i%s", gSaveFilePrefix, slot + 1, ".b");
}

// 0x636ec0
bool __stdcall Func_636ec0(char s) {
    char path[260];
    g_ca3da0 = 0;
    sprintf(path, "%s%i.b", gSaveFilePrefix, s + 1);
    DeleteFileA(path);
    FILE* f = FileOpen(path, g_lit_8a3568);
    if (f) {
        FileClose(f);
        return false;
    }
    return true;
}
