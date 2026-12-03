#pragma once
class CVehicle;
struct CVector;
// CPlayerInfo: shared class of the units' copies CPlayerInfo_445, CPlayerInfo_44c9, CPlayerInfo_46d3, CPlayerInfo_48a, CPlayerInfo_518, CPlayerInfo_536, CPlayerInfo_562, CPlayerInfo_581, CPlayerInfo_5a3, CPlayerInfo_5cb, CPlayerInfo_5d7, CPlayerInfo_661, CPlayerInfo_6627, CPlayerInfo_70b, CPlayerInfo_746, CPlayerInfo_776, CPlayerInfo_b3 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CPlayerInfo {
public:
    CVector* GetPos(CVector* out); // 0x560c80  (from unit_443e60.cpp)
    void Func_561280();          // 0x561280  (from unit_443e60.cpp)
    void Func_5612d0();          // 0x5612d0  (from unit_443e60.cpp)
    void Func_561580(char* v); // 0x561580  (from unit_44a000.cpp)
    void Func_561590(char on, float radius); // 0x561590  (from unit_46ad39.cpp)
    bool IsWasted();  // 0x561250  (from TheScripts.cpp)
    bool IsBusted();  // 0x561260  (from TheScripts.cpp)
    char Func_560780(); // 0x560780  (from Radar.cpp)
    void Func_560750(CVehicle* v); // 0x560750  (from unit_661d07.cpp)
    void Func_561d40(int i); // 0x561d40  (from unit_775da0.cpp)
    bool Func_5ef730(); // 0x5ef730 save (0x28-byte record, 0x5edf70)
    bool Func_5ef770(); // 0x5ef770 load (0x5ee030)
    class CPlayerPed* m_ped; // +0x0 (0x5ee890 stores the loaded player ped here)
    char pad_4[0xe0];
    int field_e4;  // +0xe4 game time of the last damage taken (0x4bdb30)
    int field_e8;  // +0xe8 game time (0x4b4d60)
    char pad_ec[0x140 - 0xec];
    int field_140; // +0x140 a count of peds hurt by the player (0x4bdb30)
    char pad_144[4];
    float m_fCurrentChaseValue; // +0x148 gta-reversed (AddExplosion 0x769940 adds 7 for the player's)
    char pad_14c[2];
    unsigned char field_14e; // +0x14e (0x4bb140: weapons 0x12 / 0x25 don't hurt the player while set)
    char pad_14f[0x190 - 0x14f];
};
typedef char CPlayerInfo_size_check[sizeof(CPlayerInfo) == 0x190 || sizeof(void*) != 4 ? 1 : -1];
extern CPlayerInfo gPlayerInfos[2]; // 0xc100d0
extern unsigned char gPlayerIndex;  // 0xc100bc the player in focus
