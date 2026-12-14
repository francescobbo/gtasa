#pragma once
#include "Vector.h"
#include "Fire.h"

class CPhysical;
// CFireMgr: the global fire manager at 0xbff250 (gFireManager in Pad.cpp). The units' copies
// (CFireMgr_*, CFireManager_*, CFireMgrF_*, CRadius_* ...) are views of this one object.
// Layout: 60 fire records at +0x0 (0x960 bytes), then m_nMaxGenerationsAllowed (999999 after Init).
class CFireMgr {
public:
    CFireMgr() { Init(); }
    void Init();                                                                           // 0x548b80: every record reset, m_nMaxGenerationsAllowed = 999999
    CVector* GetFirePosition(short slot);                                                  // 0x549620
    CFire* SetFireFlagBit2(short slot, unsigned char enabled);                             // 0x5495f0
    void ClearMarkedFire(short slot);                                                      // 0x549540
    int CountActiveUnmarkedFires();                                                        // 0x548e90
    void Func_54ac90();                                                                    // 0x54ac90 per-frame update (partly written, see Pad.cpp)
    bool Extinguish(CVector p, float r, float a);                                          // 0x549300 (from WeaponProjectiles.cpp)
    void ExtinguishPoint(float x, float y, float z, float r);                                // 0x549280 puts out the records within r
    CFire* Func_548eb0(CVector* pos, bool skip8, bool skip2);                              // 0x548eb0 nearest active record in 2d (not on a ped)
    void ClearAllScriptFireFlags();                                                                    // 0x5495e0  (from PlacedSlotParams.cpp)
    CFire* StartFire(CPhysical* e, CEntity* creator, float size, int a, int time, int b);          // 0x549da0 (from WeaponProjectiles.cpp); a fire on an entity (0 when it cannot burn or no record is free)
    void Shutdown();                                                                       // 0x549b00 name from gta-reversed: clears the script flag and extinguishes every active fire
    CFire* GetNextFreeFire(bool mayExtinguish);                                            // 0x549b70 name from gta-reversed: a free record, else (mayExtinguish) the first one that is not a marked, burning fire
    int GetNumFiresInArea(float x0, float y0, float z0, float x1, float y1, float z1);              // 0x5496e0 (from Scripts/ScriptBrainsAndTaskHelpers.cpp)
    int GetNumFiresInRange(CVector* pos, float radius);                                    // 0x549640 the number of active unmarked fires within radius of pos
    CFire* StartFireAt(CVector pos, float size, int a, CEntity* creator, int time, int b, int c); // 0x549c30 a fire at a position (c never read; creator is an entity pointer)
    int StartScriptFire(CVector* pos, CPhysical* entity, float a3, int a4, unsigned char gen, int size);  // 0x549fb0
    bool IsScriptFireExtinguished(short slot);                                                              // 0x549520
    void DestroyAllFxSystems();                                                                        // 0x5499a0
    void CreateAllFxSystems();                                                                        // 0x5499e0
    void RemoveAllScriptFires();                                                                        // 0x549560
    CFire records[60];                                                                     // +0x0
    int m_nMaxGenerationsAllowed;                                                                         // +0x960; name: Android CFireManager::m_nMaxGenerationsAllowed
};
typedef char CFireMgr_size_check[sizeof(CFireMgr) == 0x964 || sizeof(void*) != 4 ? 1 : -1];

extern CFireMgr gFireManager; // 0xbff250 (defined in Pad.cpp)
