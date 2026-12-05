#pragma once
#include "Vector.h"
#include "Fire.h"
#include "DraftArg.h"

// CFireMgr: the global fire manager at 0xbff250 (g_bff250 in unit_5483f0.cpp). The units' copies
// (CFireMgr_*, CFireManager_*, CFireMgrF_*, CRadius_* ...) are views of this one object.
// Layout: 60 fire records at +0x0 (0x960 bytes), then field_960 (999999 after Init).
class CFireMgr {
public:
    CFireMgr() { Init(); }
    void Init();                                                                           // 0x548b80: every record reset, field_960 = 999999
    CVector* GetFirePosition(short slot);                                                  // 0x549620
    CFire* SetFireFlagBit2(short slot, unsigned char enabled);                             // 0x5495f0
    void ClearMarkedFire(short slot);                                                      // 0x549540
    int CountActiveUnmarkedFires();                                                        // 0x548e90
    void Func_54ac90();                                                                    // 0x54ac90 per-frame update (partly written, see unit_5483f0.cpp)
    bool Extinguish(CVector p, float r, float a);                                          // 0x549300 (from unit_768cb0.cpp)
    void Func_549280(float x, float y, float z, float r);                                // 0x549280 puts out the records within r
    CFire* Func_548eb0(CVector* pos, bool skip8, bool skip2);                              // 0x548eb0 nearest active record in 2d (not on a ped)
    void Func_5495e0();                                                                    // 0x5495e0  (from unit_46ad39.cpp)
    void StartFire(char* e, char* creator, float size, int a, int time, int b);            // 0x549da0 (from unit_768cb0.cpp)
    int Func_5496e0(float x0, float y0, float z0, float x1, float y1, float z1);              // 0x5496e0 (from unit_46f3a0.cpp)
    void* Func_549640(CVector* pos, float radius);                                         // 0x549640 a fire within radius of pos (0: none)
    void StartFireAt(CVector pos, float size, int a, int creator, int time, int b, int c); // 0x549c30 a fire at a position
    int Func_549fb0(CVector* pos, char* entity, DArg a3, int a4, unsigned char gen, int size);  // 0x549fb0 (defined in unit_5483f0.cpp as CDraft_5483f0::Draft_549fb0)
    bool Func_549520(short slot);                                                              // 0x549520
    void Func_5499a0();                                                                        // 0x5499a0
    void Func_5499e0();                                                                        // 0x5499e0
    void Func_549560();                                                                        // 0x549560
    CFire records[60];                                                                     // +0x0
    int field_960;                                                                         // +0x960
};
typedef char CFireMgr_size_check[sizeof(CFireMgr) == 0x964 || sizeof(void*) != 4 ? 1 : -1];

extern CFireMgr g_bff250; // 0xbff250 (defined in unit_5483f0.cpp)
