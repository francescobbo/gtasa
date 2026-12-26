// A running script (0xe0 bytes), as used by the script interpreter (units 0x468550 / 0x46ad39 / ...).
// Field names describe observed use; placeholders where unknown.
#pragma once
#include "ScriptParam.h"

class CPed;
extern int gMissionLocals[];
static inline int* gMissionLocals_h() { return gMissionLocals; }

struct CRunningScript {
    CRunningScript* next; // +0x00
    CRunningScript* prev; // +0x04
    char name[8];         // +0x08
    char* base;           // +0x10: start of a streamed script (negative jump targets are relative)
    char* ip;             // +0x14
    char* stack[8];       // +0x18: gosub return addresses
    unsigned short sp;    // +0x38
    short pad_3a;
    int locals[32];      // +0x3c
    int timers[2];       // +0xbc / +0xc0: TIMERA / TIMERB (ms)
    char active;         // +0xc4
    char condResult;     // +0xc5
    bool missionCleanup; // +0xc6, passed directly to CreateCar at 0x46c887
    char external;       // +0xc7: streamed script
    char field_c8;
    unsigned char brainType; // +0xc9
    short pad_ca;
    unsigned wakeTime;         // +0xcc
    unsigned short andOrState; // +0xd0
    char notFlag;              // +0xd2
    char deathArrestCheck;     // +0xd3
    char wastedOrBusted;       // +0xd4
    char pad_d5[3];
    int skipTarget; // +0xd8
    char isMission; // +0xdc
    char pad_dd[3];

    void CollectParameters(short count);                                                                 // 0x468fa0
    void StoreParameters(short count);                                                                   // 0x4692e0
    int* GetPointerToScriptVariable(int kind);                                                           // 0x4696d0 (kind: 1 local, 2 global; unused)
    int* GetLocalVariable(int index) { return isMission ? &gMissionLocals_h()[index] : &locals[index]; } // as 0x468b90 (inline)
    int* GetLocalVariableOutOfLine(int index);                                                           // 0x468b90 the same body, out of line
    void ReadTextLabel(char* out, unsigned char size);                                                   // 0x468c50
    int* GetLocalArrayElement(int base, int index, unsigned char size);                                  // 0x468bc0
    int PeekIntParam();                                                                                  // 0x469150 next parameter as int, ip kept
    void UpdatePC(int target);                                                                           // 0x469e30
    bool Func_469e00(CPed* p0);                                                                          // 0x469e00 this unused: the ped's m_pedState is 54..56
    bool Func_48edb0(int type, int a, int b, int c); // 0x48edb0 callers pass the running script in ECX
    void SetCharCoordinates(CPed* ped, float x, float y, float z, bool a, bool b);                     // 0x469e60
    void GetCorrectPedModelIndexForEmergencyServiceType(int pedType, int* model);                                                           // 0x469fd0 cop model kind
    short GetPadState(unsigned short pad, unsigned short button);                                        // 0x48b040
    void ReadParametersForNewScript(CRunningScript* s);                                                  // 0x469450
    void RemoveFromList(CRunningScript** head);                                                          // 0x469c60
    void AddToList(CRunningScript** head);                                                               // 0x469c90
    void Shutdown();                                                                                     // 0x46abf0
    void UpdateCompareFlag(char flag);                                                                   // 0x48af00
    void LocateCharCommand(int command);                                                                 // 0x48c2f0
    void LocateCharObjectCommand(int command);                                                           // 0x48cd30
    void LocateObjectCommand(int command);                                                                       // 0x48d370 commands 0x4e5 / 0x4e6
    void LocateCharCharCommand(int command);                                                             // 0x48c680
    void LocateCharCarCommand(int command);                                                              // 0x48c9f0
    void LocateCarCommand(int command);                                                                  // 0x48d070
    unsigned short GetIndexOfGlobalVariable();                                                           // 0x469630 global (array element) operand -> its offset
    void GivePedScriptedTask(int pedHandle, void* task, int command);                                            // 0x46ad60 gives a ped (-1: the open sequence) a script task
    void PlayAnimScriptCommand(int command);                                                                       // 0x475930 commands 0x605 / 0x812 / 0x88a / 0xa1a (play a named anim)
    void CharInAngledAreaCheckCommand(int command);                                                                       // 0x48d610 commands 0x5f6..0x601 (7 or 9 params)
    void Func_470360(int command);                                                                       // 0x470360 command 0x70a (10 params)
    bool Func_48ed40(int a0, int a1, int a2, int a3, int a4, int a5);                                    // 0x48ed40 this unused: true when the flag argument of command a0 (280..287) is set
    void ReadArrayInformation(int advanceIp, unsigned short* outOffset, int* outIndex);                  // 0x468bf0
    void ObjectInAngledAreaCheckCommand(int command);                                                                       // 0x48db10
    void CharInAreaCheckCommand(int command);                                                                       // 0x48e400
    void CarInAreaCheckCommand(int command);                                                                       // 0x48e790 (names of the Locate/InArea/InAngledArea/GivePedScriptedTask/PlayAnimScriptCommand family)
    void ObjectInAreaCheckCommand(int command);                                                                       // 0x48ea50
    void Func_48df60(int command);                                                                     // 0x48df60 command 0x72d
    char ProcessCommands0To99(int command);                                                              // 0x46af70
    char ProcessCommands2600To2699(int command);
    char ProcessCommands2500To2599(int command);
    char ProcessCommands2400To2499(int command);
    char ProcessCommands2300To2399(int command);
    char ProcessCommands2200To2299(int command);
    char ProcessCommands2100To2199(int command);
    char ProcessCommands2000To2099(int command);
    char ProcessCommands1900To1999(int command);
    char ProcessCommands1800To1899(int command);
    char ProcessCommands1700To1799(int command);
    char ProcessCommands1600To1699(int command);
    char ProcessCommands1500To1599(int command);
    char ProcessCommands1400To1499(int command);
    char ProcessCommands1300To1399(int command);
    char ProcessCommands1200To1299(int command);
    char ProcessCommands1100To1199(int command);
    char ProcessCommands1000To1099(int command);
    char ProcessCommands800To899(int command);
    char ProcessCommands700To799(int command);
    char ProcessCommands600To699(int command);
    char ProcessCommands500To599(int command);
    char ProcessCommands400To499(int command);
    char ProcessCommands300To399(int command);
    char ProcessCommands200To299(int command);
    char ProcessCommands100To199(int command);
    char ProcessCommands900To999(int command);
    void Init();               // 0x469860  (from PlacedSlotParams.cpp)
    char Process();            // 0x46ee20 one script's frame (PlacedSlotParams.cpp)
    void DoDeathArrestCheck(); // 0x48af80 (TheScripts.cpp) the wasted / busted check of a mission script
};

// gScriptParams (0xabb610) is in ScriptParam.h; each .cpp using the others repeats the declarations with
// their addresses: 0xac12d0, 0xac02d0, 0xb02d98, 0xac02cc
// the SCM image: script code (ip points into it, jumps are read unaligned) followed by the 4-byte
// global variables at byte offsets, so it stays bytes
extern char gScriptSpace[0x41ac8]; // 0xac12d0
// the SCM's segments each start with a jump (opcode 2, type byte, int32 target): the target of the jump at
// byte `at` (main.scm's first one at 0xac12d0, its target the dword at 0xac12d3)
static inline int ScmJumpTarget(int at) { return *(int*)(gScriptSpace + at + 3); }
extern int gMissionLocals[];
extern CRunningScript* gActiveScripts;
extern CRunningScript* gIdleScripts;

// runtime.c: reports a not yet written part of a function (a script command) at its original address

// declared for the units that call them (tools/declhome.py --move)
extern char gMissionActive;                       // 0xabbe2a
extern short gCommandsExecuted;
