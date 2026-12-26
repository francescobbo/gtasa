#pragma once
// Declarations of SaveFiles.cpp functions that other units call.
struct RwCamera;

int RsCameraBeginUpdate(RwCamera* cam); // 0x6372a0 (RwBool: nonzero when the camera update began)

// declared for the units that call them (tools/declhome.py --move)
class CVector2D;
extern char gSaveSlotDates[8][0x46];                                                      // 0xca2ed0
extern char gSavePath[256]; // 0xca3b50
extern char gJustLoadedDontFadeInYet;                           // 0xca3c74
extern char gStillToFadeOut;                           // 0xca3c75
extern bool gSaveFailed; // 0xca3c76
extern bool gSaveLoading; // 0xca3c77
extern unsigned g_ca3c78_54e; // 0xca3c78
extern unsigned gSaveBufferPos; // 0xca3c84
extern unsigned gSaveFileSize; // 0xca3c90
bool __stdcall DeleteSlot(char s);                 // 0x636ec0: delete slot
void DoGameSpecificStuffAfterSucessLoad();                // 0x636c70
void Func_636d30();         // 0x636d30
void Func_636e30(const char* dir);                  // 0x636e30
void InitRadioStationPositionList();                        // 0x636c50
bool RestoreForStartLoad();                                                                                                                                                          // 0x636de0
DWORD RsTimer();                                   // 0x637260: time in ms
char __stdcall SaveSlot(char s);                 // 0x636e50: save slot
char* SaveSlotDate(int slot);                          // 0x636ae0
void ShowFrame(RwCamera* cam);                                           // 0x637290
extern char gSaveFilePrefix[260];                      // 0xca3c98: "<user files dir>\\GTASAsf"
extern unsigned gSaveFilePos; // 0xca3c8c bytes of the file done

// declared for the units that call them (tools/declhome.py --move)
void RsMouseSetPos(CVector2D* v);                             // 0x6372f0, jmp 0x7793e0
