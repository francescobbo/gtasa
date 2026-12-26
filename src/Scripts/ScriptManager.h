#pragma once

// declared for the units that call them (tools/declhome.py --move)
class CDecisionMakers;
struct CRunningScript;
extern char gFadeInAfterMission; // 0xabb8f7
extern char gFailCurrentMission; // 0xabbe29
extern char gMiscAbbe3a;                                    // 0xabbe3a
extern int gLastRandomPedId; // 0xabf014
extern int gOnAMissionFlag;    // 0xabf01c
void InitScripts();                        // 0x46dbb0
void MissionCleanupInit();                           // 0x469c40
void ProcessScripts();                                               // 0x46ef30
void ReleaseScriptTxd();                        // 0x46ab90
void StartTestScript();                                                  // 0x469dd0

// declared for the units that call them (tools/declhome.py --move)
class CDecisionMakers;
struct CRunningScript;
extern CRunningScript gScriptsArray[0x60]; // 0xb02da0: 0x60 running scripts of 0xe0
CDecisionMakers* GetDecisionMakers();  // 0x46d320 (creates the 0xf1c0-byte object at 0xc97e78 on first use)
int GetRunningScriptIndex(CRunningScript* script);                     // 0x469da0
CRunningScript* StartNewScriptAtIndex_469d10(char* ip, unsigned short index); // 0x469d10
CRunningScript* StartNewScript_469cb0(char* ip); // 0x469cb0
