#pragma once
// Declarations of Stats.cpp's free functions that other units call.

int Func_56f630();                                            // 0x56f630
const char* Func_570ae0();                                    // 0x570ae0 the criminal rating text
void DisplayStatUpdate(int how, unsigned stat, float value); // 0x572370 the stat-change message

// Defined in Stats.cpp
float GetStatValue(unsigned short a0); // 0x56f540 stat value
float GetPercentageProgress(); // 0x56f8c0
float GetStatModifier(int which); // 0x570260
void UpdateStatsWhenSwimming(bool underwater, bool sprinting); // 0x573620
void IncrementStat(unsigned short stat, float v); // 0x572cd0
extern char gStatNameBuf[356]; // 0xbfe9b0
void SetStatValue(unsigned short stat, float v); // 0x570900
void AddSignedStatDelta(int stat, float value); // 0x573ee0
// declared for the units that call them (tools/declhome.py --move)
struct CStatDisplayEntry;
struct CStatLineEntry;
extern char gShowUpdateStats;                       // 0x940296
extern int gTimesMissionAttempted[100];                         // 0xc0bef0 (400 bytes)
extern int gRadioStats[14];                                  // 0xc0c080
extern float gStatTypesFloat[0x52];                      // 0xc0c5a8 (float stats, 0x148 bytes)
extern short gCurrStatId;                      // 0xc0c6f4 (the value is a percentage when set)
extern CEntity* gLastVehicle_c0c744; // 0xc0c744 (registered reference)
extern float gStatReactions_c0c138[0x3c]; // 0xc0c138 one per stat line of AR_STATS.DAT (runs to gStatTypesInt)
void CheckStatMessages_56fed0(); // 0x56fed0
void DecrementStat(unsigned short stat, float v);                // 0x570810
int FormatStatLine(int i, unsigned char page); // 0x571120 stat line i of a page into 0xca7c48 / 0xca7a20 (99999: the line count)
intptr_t Func_56f430(CVector* pos);                           // 0x56f430
bool Func_56f5c0();                               // 0x56f5c0
int Func_5701b0();                                     // 0x5701b0
void Func_570940(int a, int b);                                    // 0x570940
void Func_570a10(unsigned short a, int b);                        // 0x570a10
void Func_572640(int a);                                                                              // 0x572640
void Func_572980();                                                                                   // 0x572980
void Func_572f40(unsigned short stat, float value);    // 0x572f40
void Func_5731f0();                                                                                                                                        // 0x5731f0 (sprint stat)
void Func_573cb0(unsigned int weapon);                                       // 0x573cb0
void __stdcall Func_573df0();                                                                           // 0x573df0 (never reads ecx: a plain stdcall)
void Func_573e70(int n);                // 0x573e70
int GetCriminalRatingRank();                          // 0x56f710 the criminal rating's rank
void InitStats();                          // 0x572b60
void ProcessRecords_56f490();                      // 0x56f490
void UpdateBikeStat_562(CVehicle* vehicle);            // 0x573b00
void UpdateCyclingStats(bool sprinting, CVehicle* vehicle); // 0x573390
void UpdateDrivingStat_562(CVehicle* vehicle);         // 0x5737b0
void UpdateFlyingStat_562(CVehicle* vehicle);          // 0x573960
unsigned char UpdateIfChangeExceeds40(float* p, float v); // 0x56fd00
void UpdateRunningStats_627();                                                                                                                             // 0x5732c0
extern char gStatValBuf_bfe850 [352];
extern unsigned int gBranchDraft_c0c72c;
extern unsigned int gBranchDraft_c0c730;
extern unsigned int gBranchDraft_c0c738;
extern unsigned int gBranchDraft_c0c73c;
extern unsigned int gDraft_c0b420;
extern unsigned char gExerciseMessage_573;
extern unsigned gLungStatTime_573;
extern unsigned gNumStatMessages_c0c6f8;
extern char gStatMessageShown;
extern float g_9407cc;
extern float g_9407d0;
extern float g_9407d4;
extern float g_9407d8;
extern float g_9407dc;
extern float g_9407e0;
extern float g_9407e4;
extern float g_9407e8;
extern float g_9407ec;
extern float g_9407f0;
extern float g_9407f4;
extern float g_9407f8;
extern float g_9407fc;
extern float g_940800;
extern float g_940804;
extern float g_940808;
extern float g_94080c;
extern float g_940810;
extern float g_940814;
extern float g_940818;
extern float g_94081c;
extern float g_940820;
extern float g_940824;
extern float g_940828;
extern float g_94082c;
extern float g_940830;
extern float g_940834;
extern float g_940838;
extern float g_94083c;
extern unsigned gStatTimers[11]; // 0xc0c700 stat timers in ms (to 0xc0c72c)
extern int gStatTypesInt[0xdf]; // 0xc0c228 the int stats, stat 0x78 and up

// declared for the units that call them (tools/declhome.py --move)
extern CStatDisplayEntry gStatMessages[0x80]; // 0xc0b428 (the shown byte of each is saved)
extern CStatLineEntry gStatCat7_940768[13]; // 0x940768 13 entries: first 0xff9d end entry at index 12
extern CStatLineEntry gStatCat4_9403d0[14]; // 0x9403d0 14 entries: first 0xff9d end entry at index 13
extern CStatLineEntry gStatCat1_940298[20]; // 0x940298 20 entries: first 0xff9d end entry at index 19
extern CStatLineEntry gStatCat0_940200[25]; // 0x940200 25 entries: first 0xff9d end entry at index 24 (FormatStatLine walks to it)
extern CStatLineEntry gStatCat3_940338[25]; // 0x940338 25 entries: first 0xff9d end entry at index 24
extern CStatLineEntry gStatCat5_940428[50]; // 0x940428 50 entries: first 0xff9d end entry at index 49
extern CStatLineEntry gStatCat2_940310[6]; // 0x940310 6 entries: first 0xff9d end entry at index 5
extern CStatLineEntry gStatCat6_940558[87]; // 0x940558 87 entries: first 0xff9d end entry at index 86
