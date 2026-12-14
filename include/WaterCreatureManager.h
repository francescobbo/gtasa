#pragma once
// The water creature manager at 0xcba5c8: 128 creatures of 0x34 bytes, a pool list and a used list after
// them, and the time of the last spawn (initialised by the game init paths 0x54bbb8 / 0x5d789d). It spawns
// fish, jellyfish, turtles and dolphins in deep water out of view (Update 0x71f760) and frees them when a
// pool needs room (0x71e840, called when the object pool is full).
// Names from gta-reversed (WaterCreatureManager_c, WaterCreature_c): same pool size 128, same 0x34 item,
// same list flow, same GetRandomWaterCreatureId split (80 / 90 / 97 of 100), same TryToFree loop.
#include "Vector.h"
#include "List_4b0300.h"

class CObject;
// A creature: the list item {0, 0} pair of 0x4b02c0 with the CObject* at +0x8 (field_8, gta-reversed
// m_pObject), then the creature's own fields (not named: the ctor leaves them alone).
struct WaterCreature_c : CFxListItem {
    WaterCreature_c();
    ~WaterCreature_c();                                                  // 0x71e590 (jmp to ~CFxListItem)
    CObject* m_pObject;                                                  // +0x8 the CObject*
    unsigned char m_nCreatureType;                                       // +0xc eWaterCreatureType (gta-reversed, by offset; Init sets it)
    unsigned char m_bShouldBeDeleted;                                    // +0xd (gta-reversed, by offset; Init clears it)
    char m_ucTargetSwimSpeed;                                            // +0xe (gta-reversed uint8 name; this code reads it signed)
    char pad_f;                                                          // +0xf (gta-reversed _pad)
    unsigned short m_wSpeedChangeCurTime;                                // +0x10 (gta-reversed int16; this code reads it unsigned)
    unsigned short m_wSpeedChangeTotalTime;                              // +0x12 (gta-reversed int16; this code reads it unsigned)
    float m_fDefaultSpeed;                                               // +0x14 (gta-reversed, by offset)
    float m_fCurSpeed;                                                   // +0x18 (gta-reversed, by offset)
    WaterCreature_c* m_pFollowedCreature;                                           // +0x1c the followed creature (0x71e840 tests it; Init stores the leader; Update reads its +0x8 object, +0xe, +0x14, +0x18)
    CVector m_vecOffsetFromFollowed;                                     // +0x20 (gta-reversed, by offset; x, y, z floats)
    float m_fHeading;                                                    // +0x2c (gta-reversed, by offset)
    unsigned char m_bChangedDir;                                         // +0x30 (gta-reversed bool, by offset)
    char pad_31[3];                                                      // +0x31
    bool Init(int type, CVector* p, CListLink* leader, float a, float b);    // 0x71e8c0
    void Update(float param_2);                                          // 0x71ee20
};

struct WaterCreatureManager_c {
    WaterCreatureManager_c();  // 0x71e5f0 (members only)
    ~WaterCreatureManager_c(); // 0x71e660 (members only)
    bool Init();                                  // 0x71e6d0 puts all 128 creatures on the pool list
    int GetRandomWaterCreatureId();               // 0x71e790
    bool CanAddWaterCreatureAtPos(int id, CVector p); // 0x71ec60
    int TryToFreeUpWaterCreatures(int numToFree); // 0x71e840
    void Update(float t);                         // 0x71f760
    void TryToExitGroup(WaterCreature_c* creature);              // 0x71ed30 (ret 4) flags the used-list entries of a creature (or whose +0x1c leader it is) for removal, unless one is near the camera (gta-reversed, by behaviour)
    void Exit();                                  // 0x71e710 (defined in Vehicle.cpp as a __fastcall function on the manager)
    WaterCreature_c entries[128]; // +0x0 (gta-reversed m_waterCreatureItems)
    CList freeList;        // +0x1a00 (m_waterCreaturePool)
    CList usedList;        // +0x1a0c (m_waterCreatureList)
    int count;                    // +0x1a18 (m_lastUpdateTime)
};
extern WaterCreatureManager_c g_waterCreatureMan; // 0xcba5c8
// A creature type (0x2c bytes, 7 at 0x94bbf8 by GetRandomWaterCreatureId's id; name inferred). The floats by use:
// [0] Init: bounds the spawn height; [1] CanAddWaterCreatureAtPos: radius kept free around a leader of the type;
// [2], [3] Init: range of a follower's distance from its leader; [4], [5] Init: speed range; [3], [4], [6]..[8] Update.
struct tWaterCreatureInfo {
    unsigned short* modelId; // +0x0 the model id global of the creature
    unsigned char minCount;  // +0x4 group size range (RandomRange in WaterCreatureManager_c::Update)
    unsigned char maxCount;  // +0x5
    unsigned char pad[2];    // +0x6
    float params[9];         // +0x8
};
typedef char tWaterCreatureInfo_size_check[sizeof(tWaterCreatureInfo) == 0x2c || sizeof(void*) != 4 ? 1 : -1];
extern tWaterCreatureInfo gWaterCreatureInfos[7]; // 0x94bbf8
