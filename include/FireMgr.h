#pragma once
#include "Vector.h"

// 0x28-byte fire record of the fire manager's array (placeholder name; gta-reversed CFire, see Fire.h).
struct CUnk_549a70 {     // 0x28 bytes
    CUnk_549a70();       // 0x549a70
    void Func_54a290();  // 0x54a290 per-frame update of an active record (flags bit 0)
    void Func_549220();  // 0x549220 puts it out: inactive, its fx stopped, unlinked from its entity
    ~CUnk_549a70();      // 0x548b60 (empty; defined out of line in unit_5483f0.cpp)
    unsigned char flags; // +0x0 bits 2, 4 set by the ctor; 0, 1, 3 cleared
    char pad_1;
    short field_2;  // +0x2 1
    CVector pos;    // +0x4
    int field_10;   // +0x10
    int field_14;   // +0x14
    int field_18;   // +0x18
    float field_1c; // +0x1c 1.0
    short field_20; // +0x20 0x3c64
    short pad_22;
    int field_24; // +0x24
};
typedef char CUnk_549a70_size_check[sizeof(CUnk_549a70) == 0x28 || sizeof(void*) != 4 ? 1 : -1];

// CFireMgr: the global fire manager at 0xbff250 (g_bff250 in unit_5483f0.cpp). The units' copies
// (CFireMgr_*, CFireManager_*, CFireMgrF_*, CRadius_* ...) are views of this one object.
// Layout: 60 fire records at +0x0 (0x960 bytes), then field_960 (999999 after Init).
class CFireMgr {
public:
    CFireMgr() { Init(); }
    void Init();                                                                           // 0x548b80: every record reset, field_960 = 999999
    CVector* GetFirePosition(short slot);                                                  // 0x549620
    CUnk_549a70* SetFireFlagBit2(short slot, unsigned char enabled);                       // 0x5495f0
    void ClearMarkedFire(short slot);                                                      // 0x549540
    int CountActiveUnmarkedFires();                                                        // 0x548e90
    void Func_54ac90();                                                                    // 0x54ac90 per-frame update (partly written, see unit_5483f0.cpp)
    void Func_549280(float x, float y, float z, float r);                                  // 0x549280 puts out the records within r
    CUnk_549a70* Func_548eb0(CVector* pos, bool skip8, bool skip2);                        // 0x548eb0 nearest active record in 2d (not on a ped)
    void Func_5495e0();                                                                    // 0x5495e0  (from unit_46ad39.cpp)
    void StartFire(char* e, char* creator, float size, int a, int time, int b);            // 0x549da0 (from unit_768cb0.cpp)
    void* Func_549640(CVector* pos, float radius);                                         // 0x549640 a fire within radius of pos (0: none)
    void StartFireAt(CVector pos, float size, int a, int creator, int time, int b, int c); // 0x549c30 a fire at a position
    CUnk_549a70 records[60];                                                               // +0x0
    int field_960;                                                                         // +0x960
};
typedef char CFireMgr_size_check[sizeof(CFireMgr) == 0x964 || sizeof(void*) != 4 ? 1 : -1];
