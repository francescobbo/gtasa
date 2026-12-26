#pragma once
#include "RwGlobals.h"
// Declarations of the functions of ScriptEffects.cpp, Birds.cpp and LicensePlates.cpp that other units call.
struct CVector;

struct C2dEffectAttractor;
// the index of a 2d effect among the 64 script ones, -1 when it is not one of them
int GetEffectIndex(C2dEffectAttractor* fx); // 0x7297f0
// a shot along start-end kills the first bird its line passes within 0.5 of
void Func_72b260(const CVector& start, const CVector& end); // 0x72b260
// a 2d effect's packed flags (bits 0-1, 2-3, 4-5) as its values
unsigned short Func_729d80(unsigned short id); // 0x729d80 1, 2, 3 or 4
unsigned short Func_729db0(unsigned short id); // 0x729db0 2, 4, 8 or 16
unsigned short Func_729df0(unsigned short id); // 0x729df0 1, 2, 3 or 0

// declared for the units that call them (tools/declhome.py --move)
struct CBird;
struct CScriptedEffectPairs;
struct RwStream;
extern char gScrFlags_cc5ed0[0x40];           // 0xcc5ed0
extern int gScrIds[0x40];              // 0xcc5f10
void Func_729710(int i);
int Func_729fb0(float radius);                             // 0x729fb0 a free script effect slot (-1 when none)
void* Func_72a070(void* obj, int, int);
bool Func_72a160(); // 0x72a160
void Func_72a1c0(); // 0x72a1c0
void InitScriptEffects();                           // 0x729e50
extern int g2dfxTxd_94beac;
extern float gBirdOffsetX_94bec4[6];
extern float gBirdOffsetY_94bedc[6];
extern float gBirdOffsetZ_94bef4[6];
extern float gGameAccelerationConstX10_ScriptEffects;
extern float gGameAccelerationConst_CoronaB;
extern unsigned char g_cc9ed8_72a;

// declared for the units that call them (tools/declhome.py --move)
extern CScriptedEffectPairs gScrRecB_cc79d8[0x40]; // 0xcc79d8
CScriptedEffectPairs* GetScriptedEffectPairs(C2dEffectAttractor* fx); // 0x72a030 the slot records of a script 2d effect
extern CBird gBirds[6];

// declared for the units that call them (tools/declhome.py --move)
RwStream* ColPluginConstructCB_729d60(RwStream* stream, RwInt32, const void*, RwInt32, RwInt32);
void* Func_729820(void* obj, RwInt32, RwInt32);
void* Func_729840(void* dst, const void* src, RwInt32, RwInt32);
RwStream* Func_729860(RwStream* stream, RwInt32 len, void* obj, RwInt32 offset, RwInt32 size);
RwInt32 Func_729d70(const void* obj, RwInt32 offset, RwInt32 size);
