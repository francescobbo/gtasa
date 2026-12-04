#pragma once
#include "Vector.h"
#include "World.h"
#include "Fx.h"
#include "ColModel_41a.h"
#include "unk/CUnk_6f53d0.h"
#include "Intel.h"
#include "TaskMgr.h"

class CDraft_5483f0 {
public:
    bool Draft_549520(short slot);
    void Draft_549560();
    int Draft_549640(CVector* pos, float radius);
    void Draft_5499a0();
    void Draft_5499e0();
    void Draft_549b00();
    unsigned char* Draft_549b70(char force);
    unsigned char* Draft_549c30(float x, float y, float z, float size, int a5, void* creator, int time, char gen, int); // 0x549c30 ret 0x24: last arg never read
    unsigned char* Draft_549da0(int entity, int creator, float size, int a4, int time, unsigned char gen);
    int Draft_549fb0(float* pos, int entity, int a3, int a4, char gen, int size);
    unsigned short Draft_551600(int ped);
    short Draft_551700(int ped);
};

// real callees of the draft calls (definitions elsewhere; one declaration per line)
class CEntity;
class CPed;
int RandomRange(int lo, int hi);                                                                                                                                             // 0x407320
void Func_407fb0(char a0);                                                                                                                                                   // 0x407fb0
void ResetGameLogicState(char keep);                                                                                                                                         // 0x4441f0
int GetScriptThingHandle_488ad0(int index, unsigned char type);                                                                                                              // 0x488ad0
char Func_53ae90(int a0);                                                                                                                                                    // 0x53ae90
void ReportCrime(int type, CEntity* victim, CPed* by);                                                                                                                       // 0x541920
bool ProcessVerticalLine(CVector* pos, float zStop, void* colPoint, CEntity** hit, bool buildings, bool vehicles, bool peds, bool objects, bool dummies, bool a9, int* a10); // 0x5807f0
void Func_5d8f70(int);                                                                                                                                                       // 0x5d8f70
bool Func_5ed1d0(bool* versionMismatch);                                                                                                                                     // 0x5ed1d0
bool GetWaterLevelNoWaves_722bc0(float x, float y, float z, float* level, float* a, float* b);                                                                               // 0x722bc0
void Func_734230(float f);                                                                                                                                                   // 0x734230
void Func_764d40(char on);                                                                                                                                                   // 0x764d40
int FindTxdSlot(const char* name);                                                                                                                                           // 0x765ea0
void RemoveTxdSlot(int slot);                                                                                                                                                // 0x766310
int Func_5fa680();                                                                                                                                                           // 0x5fa680
int Func_6f8e10();                                                                                                                                                           // 0x6f8e10
int Func_73b7d0();                                                                                                                                                           // 0x73b7d0
bool Func_636de0();                                                                                                                                                          // 0x636de0
void Func_45dcc0();                                                                                                                                                          // 0x45dcc0
class CUnk_6f3e47 {
public:
    int Func_6f55c0(); // 0x6f55c0 (unit_6f3e47.cpp; the object at +0x5a0 of a ped or vehicle)
};
struct CPlayerInfo_562 {
    void Clear(); // 0x562170 (unit_560fe0.cpp)
};
