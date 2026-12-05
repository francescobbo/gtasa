#pragma once
class CPed;
// CWanted: shared class of the units' copies CWanted_40c6, CWanted_422, CWanted_44d, CWanted_541, CWanted_5cb, CWanted_654, CWanted_694, CWanted_6ba, CWanted_6be, CWanted_6fc, CWanted_9d4 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CWanted {
public:
    bool Func_5bb690();                                                               // 0x5bb690  (from unit_6a51e0.cpp)
    int Func_57b0a0();                                                                // 0x57b0a0 level 4 or flag 8  (from CarCtrl.cpp)
    int Func_57b0c0();                                                                // 0x57b0c0 level 5 or flag 0x10  (from CarCtrl.cpp)
    int Func_57b0e0();                                                                // 0x57b0e0 level 6 or flag 0x20  (from CarCtrl.cpp)
    void Func_57b6c0();                                                               // 0x57b6c0  (from unit_44a000.cpp)
    void Func_57be60();                                                               // 0x57be60 drops cops from the pursuit list (+0x1f4, 10 entries) while +0x19 < +0x18 (called on the player's wanted record by unit_6b8810.cpp)
    void Func_57b690(int level);                                                      // 0x57b690 at least this wanted level  (from unit_4c12b0.cpp)
    void Func_57b660(int level);                                                      // 0x57b660 (ret 4) sets the level, then 0x57b580 and 0x57adf0 (from PlayerPed.cpp)
    void Func_57b140();                                                               // 0x57b140  (from unit_5c04d8.cpp)
    bool Func_57c1b0(CPed* cop);                                                      // 0x57c1b0  (from unit_6939c0.cpp)
    bool Func_57b430(CPed* cop);                                                      // 0x57b430
    int Func_57b100();                                                                // 0x57b100  (from unit_6fc28b.cpp)
    void Func_57b520(int type, struct CVector* pos, CPed* victim, bool policeVictim); // 0x57b520 a crime reported
    void Func_57b580(int level);                                                      // 0x57b580 (sets the level; called by 0x57b660, 0x57b690)
    bool Func_57b930(void* a0, int a1);                                               // 0x57b930 is the entity (a0) among the a1 pursuit cops nearest the player
    bool Func_57c1b0(void* ped);                                                      // 0x57c1b0 (from Wanted.cpp)
    bool Func_57c250(void* ped);                                                      // 0x57c250 (from Wanted.cpp)
    int field_0;                                                                      // +0x0 (saved with the player, 0x5edef0)
    union {
        char pad_4[0x14]; // other units still index it
        struct {
            char pad_4a[0x10];
            float m_Multiplier; // +0x14 gta-reversed m_Multiplier (new crimes' contribution is multiplied by it; scripts 0x3c7)
        };
    };
    unsigned char field_18; // +0x18 (0x647ae0: > 1 picks another line)
    char pad_19[0x3];
    short field_1c;         // +0x1c (0x646b90: 0 = no chase)
    unsigned char field_1e; // +0x1e flags (4 tested by 0x646b90)
    char pad_1f[0xd];
    int field_2c; // +0x2c wanted level (signed compares in 0x57b690; saved as a byte, 0x5edef0)
    int field_30; // +0x30 (0x57b690 compares it with +0x2c)
    char pad_34[0x1c0];
    CPed* field_1f4[10]; // +0x1f4 pursuit cops, 0 = free slot (the "CopPursuit pointer list" of Wanted.cpp)
};
