#pragma once
#include "PlayerPedData.h"
class CVehicle;
struct CVector;
// CPlayerInfo: shared class of the units' copies CPlayerInfo_445, CPlayerInfo_44c9, CPlayerInfo_46d3, CPlayerInfo_48a, CPlayerInfo_518, CPlayerInfo_536, CPlayerInfo_562, CPlayerInfo_581, CPlayerInfo_5a3, CPlayerInfo_5cb, CPlayerInfo_5d7, CPlayerInfo_661, CPlayerInfo_6627, CPlayerInfo_70b, CPlayerInfo_746, CPlayerInfo_776, CPlayerInfo_b3 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CPlayerInfo {
public:
    CVector* GetPos(CVector* out);           // 0x560c80  (from unit_443e60.cpp)
    void Func_561280();                      // 0x561280  (from unit_443e60.cpp)
    void Func_5612d0();                      // 0x5612d0  (from unit_443e60.cpp)
    void Func_561580(char* v);               // 0x561580  (from unit_44a000.cpp)
    void Func_561590(char on, float radius); // 0x561590  (from unit_46ad39.cpp)
    bool IsWasted();                         // 0x561250  (from TheScripts.cpp)
    bool IsBusted();                         // 0x561260  (from TheScripts.cpp)
    char Func_560780();                      // 0x560780  (from Radar.cpp)
    void Func_560750(CVehicle* v);           // 0x560750  (from unit_661d07.cpp)
    void Func_561d40(int i);                 // 0x561d40  (from unit_775da0.cpp)
    bool Func_5ef730();                      // 0x5ef730 save (0x28-byte record, 0x5edf70)
    bool Func_5ef770();                      // 0x5ef770 load (0x5ee030)
    void Func_5617d0(int a);                 // 0x5617d0
    class CPlayerPed* m_ped;                 // +0x0 (0x5ee890 stores the loaded player ped here)
    CPlayerPedData m_PlayerData;             // +0x4 (0xac bytes; gta-reversed CPlayerInfo::m_PlayerData: the layout up to m_nPlayerState and from m_fCurrentChaseValue on matches 0x190)
    CVehicle* m_pRemoteVehicle;              // +0xb0 gta-reversed (the vehicle the player drives remotely; scripts 0x484 read it)
    char pad_b4[0xdc - 0xb4];
    unsigned char m_nPlayerState; // +0xdc gta-reversed ePlayerState (0 playing; the script condition on it, see TheScripts.cpp)
    char pad_dd[0xe4 - 0xdd];
    int field_e4; // +0xe4 game time of the last damage taken (0x4bdb30)
    int field_e8; // +0xe8 game time (0x4b4d60)
    char pad_ec[0x118 - 0xec];
    int m_nBestCarTwoWheelsTimeMs;  // +0x118 gta-reversed (the six 4-byte statistics up to +0x130; scripts 0x4fc read them as an array)
    float m_fBestCarTwoWheelsDistM; // +0x11c
    int m_nBestBikeWheelieTimeMs;   // +0x120
    float m_fBestBikeWheelieDistM;  // +0x124
    int m_nBestBikeStoppieTimeMs;   // +0x128
    float m_fBestBikeStoppieDistM;  // +0x12c
    char pad_130[0x140 - 0x130];
    int field_140; // +0x140 a count of peds hurt by the player (0x4bdb30)
    char pad_144[4];
    float m_fCurrentChaseValue; // +0x148 gta-reversed (AddExplosion 0x769940 adds 7 for the player's)
    bool m_bDoesNotGetTired;    // +0x14c gta-reversed
    bool m_bFastReload;         // +0x14d gta-reversed
    unsigned char field_14e;    // +0x14e (0x4bb140: weapons 0x12 / 0x25 don't hurt the player while set)
    unsigned char m_nMaxHealth; // +0x14f gta-reversed
    unsigned char m_nMaxArmour; // +0x150 gta-reversed
    bool m_bGetOutOfJailFree;   // +0x151 gta-reversed
    bool m_bFreeHealthCare;     // +0x152 gta-reversed
    bool m_bCanDoDriveBy;       // +0x153 gta-reversed
    char pad_154[0x190 - 0x154];
};
typedef char CPlayerInfo_size_check[sizeof(CPlayerInfo) == 0x190 || sizeof(void*) != 4 ? 1 : -1];
extern CPlayerInfo gPlayerInfos[2]; // 0xc100d0
extern unsigned char gPlayerIndex;  // 0xc100bc the player in focus
