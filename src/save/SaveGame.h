#pragma once
// Declarations of SaveGame.cpp's functions (the save) that other units call.

// the save: "BLOCK" + each block, padded, then the checksum; the argument is not read (the caller at 0x636e73
// pushes a 0 and pops it)
bool Func_5ece00(int unused); // 0x5ece00

// declared for the units that call them (tools/declhome.py --move)
extern char gByte;                                                                                 // 0x9146a0
extern char gPenaltyForArrestApplies;                                                                          // 0x9146a1
extern char gUsingAMultiScriptFile;                       // 0xabbe2b
extern int gLargestNumberOfMissionScriptLocalVariables;        // 0xabbe30
extern short gNumberOfMissionScripts;           // 0xabbe38
extern int gLargestMissionScriptSize;          // 0xabbe3c
extern int gMainScriptSize;          // 0xabbe40
extern char gClockHasBeenStored;          // 0xbfd4bc
extern unsigned char gStoredGameClockMinutes; // 0xbfd4bd
extern char gStoredGameClockHours;          // 0xbfd4be
extern char gStoredGameClockDays;          // 0xbfd4bf
extern unsigned char gStoredGameClockMonths; // 0xbfd4c2
extern int gCurrLevel;             // 0xbffbdc
extern char gbLARiots;            // 0xbffc14
extern char gbLARiots_NoPoliceCars;            // 0xbffc15
extern char gStatsC[8];                             // 0xc0bc28 (a mission pack name, or empty)
extern int gStatsB[32];                             // 0xc0c0b8 (to 0xc0c138)
extern int gExtraColourWeatherType; // 0xc0d058
extern int gExtraColour; // 0xc0d05c
void DoScriptSetupAfterPoolsHaveLoaded();
void Func_5ec890(int slot); // 0x5ec890
bool Func_5ec990(bool checksum);
bool Func_5ecb70(int slot, const char* path);                                             // 0x5ecb70: check a save file
bool Func_5eccb0(void* data, int size); // 0x5eccb0
bool Func_5ee4d0();
bool Func_5ee970();
bool Func_5eec90();
bool Func_5ef020();
bool Func_5ef1a0();
bool Func_5ef280();
bool Func_5ef520();
bool Func_5ef6d0();
bool Func_5ef7b0();
bool Func_5ef8e0();
bool Func_5ef940();
bool Func_5ef9e0();
bool Func_5efa60();
bool Func_5efb60();
bool Func_5effe0();
bool Func_5f06a0();
bool Func_5f0880();
void Func_5f0980();
bool Func_5f1150();
bool Func_5f1250();
bool Func_5f1580();
bool Func_5f16e0();
bool GenericLoad(bool* versionMismatch);                                                                                                                                     // 0x5ed1d0
bool LoadCarGenerators();
bool LoadDataFromWorkBuffer(void* data, int size); // 0x5ecd30 (SaveGame.cpp)
bool LoadEntryExits();
bool LoadGameLogic();
bool LoadGangWars();
bool LoadGangs();
bool LoadGarages();
bool LoadIplStore();
bool LoadObjectPool();
bool LoadPedPool();
bool LoadPedTypes();
bool LoadPickups();
bool LoadRadar();
bool LoadRadio();
bool LoadRestart();
void LoadScripts();
bool LoadShopping();
bool LoadSlot(int slot);                         // 0x5ecdb0: load slot
bool LoadStats();
bool LoadStreaming();
bool LoadStuntJumps();
bool LoadTags();
bool LoadUser3dMarkers();
bool LoadZones();
char* SaveSlotName(int slot);                                 // 0x5ec940
bool SaveStuntJumps();
extern CEntity* gObjects[20];             // 0xabc350 invisible entities
extern char gJackHelpShown_661;                                                     // 0xc98f99 the "JCK_HLP" help was shown
