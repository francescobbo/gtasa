// Boundary: unproven: objmap medium confidence; kept whole (save slots, slot dates, C_PcSave, CGameTimeStamp)
#include <windows.h>
#include "Common.h"
#include "Pickups.h"
#include "DataGlobals.h"
#include "Camera.h"
#include "PlayerPed.h"
#include "Text.h"
#include "PcSave.h"
#include "PlayerInfo.h"
#include "Vector2D.h"
#include <string.h>
#include <stdio.h>
#include "Placeable.h"
#include <new>
#include "DataGlobalsC.h"
#include "GameTimeStamp.h"
#include "SimpleVariablesSaveStructure.h"
#include "TextFunctions.h"
#include "Font.h"
#include "Win32Platform.h"
#include "FileIO.h"
#include "GameFlags.h"
#include "TheZones.h"
#include "SaveGame.h"
// Ownership inferred from monotone .bss order between surrounding globals.
char gSavePath[256]; // 0xca3b50
int gSaveSlotState[8]; // 0xca3c54
char gJustLoadedDontFadeInYet; // 0xca3c74 name: Android JustLoadedDontFadeInYet (DoGameSpecificStuffAfterSucessLoad)
char gStillToFadeOut; // 0xca3c75 name: Android StillToFadeOut
bool gSaveFailed; // 0xca3c76
bool gSaveLoading; // 0xca3c77
unsigned g_ca3c78_54e; // 0xca3c78
unsigned gSaveBufferPos; // 0xca3c84
unsigned gSaveFilePos; // 0xca3c8c bytes of the file done
unsigned gSaveFileSize; // 0xca3c90
char gSaveSlotNames[8][0x104]; // 0xca3100
void Func_779920(int);       // 0x779920
void ShowMouseCursor(BOOL);  // 0x7793d0

// Unit 0x636ad0-0x637310 (split from Entity/Ped/PlayerPedControl.cpp; start: medium objmap boundary): save files.
char gSaveFilePrefix[260]; // 0xca3c98 "<user files dir>\\GTASAsf" (save files GTASAsf<n>.b)

char gSaveSlotDates[8][0x46]; // 0xca2ed0

C_PcSave gPcSave; // 0xca3da0
DWORD GetTimeMsPrecise(); // 0x779260 (platform/unit_778fa0.cpp)
FILE* FileOpen(const char* name, const char* mode);                                       // 0x5488a0
int FileRead(FILE* f, void* buf, int size);                                               // 0x5488f0
bool FileSeek(FILE* f, int off, int origin);                                           // 0x548930
int FileClose(FILE* f);                                                                   // 0x548970
bool Func_5ecb70(int slot, const char* path);                                             // 0x5ecb70: check a save file
extern CText gText;                                                                       // 0x949960
extern char gSaveSlotDates[8][0x46];                                                      // 0xca2ed0
RwCamera* ShowCameraRaster(RwCamera* cam); // 0x779220 (platform/unit_778fa0.cpp)
void SetMousePosition(CVector2D* v); // 0x7793e0 (platform/unit_778fa0.cpp)
int CameraBeginUpdate_7791f0(RwCamera* cam); // 0x7791f0
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is Android's handlingMgr.h: static const GAME_ACCELERATION_CONST).
float gGameAccelerationConst_SaveFiles = 0.0004f; // 0x946394
// 0x89be50 target: ??__EgGameAccelerationConstX10_SaveFiles@@YAXXZ
float gGameAccelerationConstX10_SaveFiles = gGameAccelerationConst_SaveFiles * 10.0; // 0xca3c94
// ---- 0x636c70, 0x636d30 (first draft, asm-faithful) ----
extern char gJustLoadedDontFadeInYet;                           // 0xca3c74
extern char gStillToFadeOut;                           // 0xca3c75
extern unsigned char gPlayerIndex;                  // 0xc100bc: current player index
extern char gGangWarsTrainingMission;                           // 0x9e2631
void LoadCollisionAroundCamera();                             // 0x410790
void LoadSceneCollision(CVector* pos);                   // 0x40ff50
void StreamingLoadScene(float* pos);              // 0x40fd60
void LoadAllRequestedModels(bool onlyPriority); // 0x40fc00
void ProcessScripts();                          // 0x46ef30
void UpdateNumTagged();                             // 0x4a3260
void RebuildPlayerClothes(CPed* ped, char keepFatMuscle);// 0x5bc1d0
void UpdatePopCycle();                             // 0x62e5a0
void ReleasePedSlots();                             // 0x40c220
void ClearSpecificZonesToTriggerGangWar();                             // 0x446f00
void ShutdownRopes();                             // 0x56d0b0
void EndGangWar(char);                         // 0x4493d0
void IncrementStat(unsigned short stat, float v); // 0x572cd0
void CGameLogic_PassTime(int a);                        // 0x444150
// Byte-to-character maps from Steam. The second maps digits to shifted punctuation and letters to uppercase.
unsigned char gKeyCharacters[256] = { // 0x9463d0
     32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  13,  32,  32,  32,  32,  32,
     32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,
     32,  33,  34,  35,  36,  37,  38,  39,  40,  41,  42,  43,  44,  45,  46,  47,
     48,  49,  50,  51,  52,  53,  54,  55,  56,  57,  58,  59,  60,  61,  62,  63,
     64,  65,  66,  67,  68,  69,  70,  71,  72,  73,  74,  75,  76,  77,  78,  79,
     80,  81,  82,  83,  84,  85,  86,  87,  88,  89,  90,  91,  92,  93,  94,  95,
     96,  97,  98,  99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111,
    112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127,
     27, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 244, 245, 127, 247,
    248, 249, 250, 251, 252, 253, 254, 245, 127, 247, 248, 249, 250, 251, 252, 253,
    254,   9,  47,  42,  45,  43,  13,  32,   8,   9,  20,  13,  32,  32,  32,  32,
     32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,
     32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,
     32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,
     32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,
     32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,
};
unsigned char gShiftedKeyCharacters[256] = { // 0x9464d0
     32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  13,  32,  32,  32,  32,  32,
     32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,
     32,  33,  34,  35,  36,  37,  38,  34,  40,  41,  42,  43,  60,  95,  62,  63,
     41,  33,  64,  35,  36,  37,  94,  38,  42,  40,  58,  58,  60,  43,  62,  63,
     64,  65,  66,  67,  68,  69,  70,  71,  72,  73,  74,  75,  76,  77,  78,  79,
     80,  81,  82,  83,  84,  85,  86,  87,  88,  89,  90, 123, 124, 125,  94,  95,
    126,  65,  66,  67,  68,  69,  70,  71,  72,  73,  74,  75,  76,  77,  78,  79,
     80,  81,  82,  83,  84,  85,  86,  87,  88,  89,  90, 123, 124, 125, 126, 127,
     27, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 244, 245, 127, 247,
    248, 249, 250, 251, 252, 253, 254, 245, 127, 247, 248, 249, 250, 251, 252, 253,
    254,   9,  47,  42,  45,  43,  13,  32,   8,   9,  20,  13,  32,  32,  32,  32,
     32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,
     32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,
     32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,
     32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,
     32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,
};
char* SaveSlotName(int slot); // 0x5ec940
// ---- drafts for 0x636e50, 0x636e90, 0x636ec0 (first draft, asm-faithful) ----
void Func_636d30();         // 0x636d30
void Func_5ec890(int slot); // 0x5ec890
char* GetUserFilesDir();    // 0x778fa0

// 0x636ae0
char* SaveSlotDate(int slot) { return gSaveSlotDates[slot]; }

// 0x636af0
CGameTimeStamp::CGameTimeStamp() {
    field_0 = 0;
    field_4 = 0;
    field_8 = 0;
    field_c = 0;
    field_10 = 0;
    field_14 = 0;
}

// 0x636bd0
bool CGameTimeStamp::Func_636bd0(CGameTimeStamp* p0) {
    if (field_14 == p0->field_14 && field_10 == p0->field_10 && field_c == p0->field_c && field_8 == p0->field_8 && field_4 == p0->field_4 && field_0 == p0->field_0) {
        return true;
    }
    return false;
}

// name: Android CGenericGameStorage::InitRadioStationPositionList
// 0x636c50
void InitRadioStationPositionList() {}

// 0x636c60
int Func_636c60() { return 0; }

// name: Android CGenericGameStorage::RestoreForStartLoad
// 0x636de0
bool RestoreForStartLoad() { return false; }

// 0x636df0
C_PcSave::C_PcSave() : error(0) {}

// 0x636e00
int* Func_636e00(int a0) { return &gSaveSlotState[a0]; }

// 0x636e30
void Func_636e30(const char* dir) { sprintf(gSaveFilePrefix, "%s\\%s", dir, "GTASAsf"); }

// scans the eight save files: name (+4) and SYSTEMTIME (+0x11e) of each
// 0x636f30
void C_PcSave::PopulateSlotInfo() {
    const char* month = 0;
    gPcSave.error = 0;
    for (int i = 0; i < 8; i++) {
        gSaveSlotState[i] = 1;
        gSaveSlotNames[i][0] = 0;
        gSaveSlotDates[i][0] = 0;
    }
    for (int slot = 0; slot < 8; slot++) {
        char path[260];
        CSimpleVariablesSaveStructure buf;
        sprintf(path, "%s%i%s", gSaveFilePrefix, slot + 1, ".b");
        FILE* f = FileOpen(path, "rb");
        if (f) {
            FileSeek(f, 5, 0);
            FileRead(f, &buf, 0x138);
            if (strncmp(buf.m_szSaveName, "THIS FILE IS NOT VALID YET", 0x1a)) {
                gSaveSlotState[slot] = 0;
                memcpy(gSaveSlotNames[slot], buf.m_szSaveName, 0x30);
                gSaveSlotNames[slot][0x18] = 0;
            }
            FileClose(f);
        }
        if (gSaveSlotState[slot] == 0) {
            if (!Func_5ecb70(slot, path)) {
                InsertNumbers(gText.Get("FEC_SLC"), slot + 1, -1, -1, -1, -1, -1, gSaveSlotNames[slot]);
                continue;
            }
            SYSTEMTIME* t = &buf.m_systemTime;
            static const char* const months[12] = {"MONTH1", "MONTH2", "MONTH3", "MONTH4", "MONTH5", "MONTH6",
                                                   "MONTH7", "MONTH8", "MONTH9", "MONTH10", "MONTH11", "MONTH12"};
            if (t->wMonth >= 1 && t->wMonth <= 12)
                month = Func_6cd280((const unsigned char*)gText.Get(months[t->wMonth - 1]));
            char date[76];
            sprintf(date, "%02d %s %04d %02d:%02d:%02d", t->wDay, month, t->wYear, t->wHour, t->wMinute, t->wSecond);
            GxtStrcpy(date, gSaveSlotDates[slot]);
        }
    }
}

// name: Android skeleton RsTimer (wraps psTimer)
// 0x637260
DWORD RsTimer() { return GetTimeMsPrecise(); }

// 0x637270
void Func_637270(const char* a0) { SetMainWindowText(a0); }

// 0x637290
void ShowFrame(RwCamera* cam) { ShowCameraRaster(cam); }

// 0x6372a0
int RsCameraBeginUpdate(RwCamera* cam) { return CameraBeginUpdate_7791f0(cam); }

// 0x6372b0
void Func_6372b0(int a0) { Func_779920(a0); }

// 0x6372e0
void Func_6372e0(BOOL a0) { ShowMouseCursor(a0); }

// name: Android skeleton RsMouseSetPos
// 0x6372f0
void RsMouseSetPos(CVector2D* v) { SetMousePosition(v); }

// 0x636b10
bool CGameTimeStamp::Func_636b10(CGameTimeStamp* p) {
    if (field_14 > p->field_14)
        return true;
    if (field_14 == p->field_14 && (field_10 > p->field_10 || (field_10 == p->field_10 && (field_c > p->field_c || (field_c == p->field_c && (field_8 > p->field_8 || (field_8 == p->field_8 && (field_4 > p->field_4 || (field_4 == p->field_4 && (field_0 > p->field_0))))))))))
        return true;
    return false;
}

// 0x636b70
bool CGameTimeStamp::Func_636b70(CGameTimeStamp* p) {
    if (field_14 < p->field_14)
        return true;
    if (field_14 == p->field_14 && (field_10 < p->field_10 || (field_10 == p->field_10 && (field_c < p->field_c || (field_c == p->field_c && (field_8 < p->field_8 || (field_8 == p->field_8 && (field_4 < p->field_4 || (field_4 == p->field_4 && (field_0 < p->field_0))))))))))
        return true;
    return false;
}

// 0x636c10
void CGameTimeStamp::Func_636c10(unsigned char* a0, unsigned char* a1, unsigned char* a2, unsigned char* a3, unsigned char* a4, short a5) {
    field_0 = (unsigned int)*a0;
    field_4 = (unsigned int)*a1;
    field_8 = (unsigned int)*a2;
    field_c = (unsigned int)*a3;
    field_10 = (unsigned int)*a4;
    field_14 = (int)a5;
}

// name: Android CGenericGameStorage::DoGameSpecificStuffAfterSucessLoad (same callees)
// 0x636c70
void DoGameSpecificStuffAfterSucessLoad() {
    gText.Load(false);
    LoadCollisionAroundCamera();
    LoadSceneCollision(gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos());
    StreamingLoadScene(&(gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos())->x);
    LoadAllRequestedModels(false);
    Func_54c2f0(1, 0);
    gJustLoadedDontFadeInYet = 1;
    gStillToFadeOut = 1;
    gCamera.Fade(0.0f, 0);
    ProcessScripts();
    UpdateNumTagged();
    RebuildPlayerClothes(gPlayerInfos[0].m_ped, 0);
    UpdatePopCycle();
    ReleasePedSlots();
    ClearSpecificZonesToTriggerGangWar();
    gGangWarsTrainingMission = 0;
    Func_585ee0((bool&)gGangWarsActive); // the flag is a bool here: passed as is (movzx, no test)
}

// 0x636d30
void Func_636d30() {
    ShutdownRopes();
    CPickups::RemovePickupObjects();
    int v;
    if (gPlayerInfos[0].m_nMaxHealth < 200) {
        v = gPlayerInfos[0].m_nMaxHealth;
    } else {
        v = 200;
    }
    gPlayerInfos[0].m_ped->m_fHealth = (float)v;
    EndGangWar(0);
    IncrementStat(0x88, 1.0f);
    CGameLogic_PassTime(0x168);
    gPlayerInfos[gPlayerIndex].m_nNumHoursDidntEat = 0;
    FindPlayerPed(-1)->ResetSprintEnergy();
    ((CPed*)FindPlayerPed(-1))->SetWantedLevel(0);
    Func_54c2f0(1, 0);
}

// 0x637230
unsigned char Func_637230(unsigned char param_1, int param_2) {
    if (param_2 != 0) {
        return gShiftedKeyCharacters[param_1];
    }
    return gKeyCharacters[param_1];
}

// 0x6372c0
int Func_6372c0() { return 1; }

// 0x6372d0
int Func_6372d0() { return 1; }

// 0x636ad0
void* Func_636ad0(int arg0) {
    // The original has its own copy of 0x636ae0's body here (not a call to it).
    return gSaveSlotDates[arg0];
}

// 0x636e10
char* Func_636e10(int arg0) {
    return gSaveSlotNames[arg0];
}

// 0x636e50
// asm: pops 1 byte, runs the save, returns 0 when it succeeded, else 2 (matches menu caller, which treats it as bool)
char __stdcall SaveSlot(char s) {
    Func_5ec890(s);
    gPcSave.error = 0;
    GetUserFilesDir();
    Func_636d30();
    return Func_5ece00(0) ? (char)0 : (char)2; // char arms: the select is done in al (int arms give eax)
}

// 0x636e90
void C_PcSave::GenerateGameFilename(int slot, char* path) {
    sprintf(path, "%s%i%s", gSaveFilePrefix, slot + 1, ".b");
}

// 0x636ec0
bool __stdcall DeleteSlot(char s) {
    char path[260];
    gPcSave.error = 0;
    sprintf(path, "%s%i.b", gSaveFilePrefix, s + 1);
    DeleteFileA(path);
    FILE* f = FileOpen(path, "rb");
    if (f) {
        FileClose(f);
        return false;
    }
    return true;
}
