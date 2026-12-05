#pragma once
class CPed;
// CWanted: shared class of the units' copies CWanted_40c6, CWanted_422, CWanted_44d, CWanted_541, CWanted_5cb, CWanted_654, CWanted_694, CWanted_6ba, CWanted_6be, CWanted_6fc, CWanted_9d4 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
// One queued crime (0x1c bytes). Layout and name from gta-reversed's CCrimeBeingQd, which has the same fields.
struct CCrimeBeingQd {
    int type;            // +0x0 0 = free slot
    int key1;            // +0x4 (0x57b160 matches records on type and this)
    unsigned startTime;  // +0x8
    float pos[3];        // +0xc
    unsigned char reported; // +0x18
    unsigned char flag2;    // +0x19
    char pad_1a[2];
};
typedef char CCrimeBeingQd_size_check[sizeof(CCrimeBeingQd) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
class CWanted {
public:
    CWanted* Func_562650(unsigned char flags);                                        // 0x562650 scalar deleting destructor (flag bit 0: delete)
    void Func_57adf0();                                                           // 0x57adf0 wanted level from the chaos value
    void Func_57b490();                                                               // 0x57b490 reset
    void Func_57b510();                                                               // 0x57b510 (same as 0x57b490)
    void Func_57b8c0();                                                               // 0x57b8c0 reports and forgets the crime records
    void Func_57beb0();                                                               // 0x57beb0 per-frame update
    int Func_57b160(int type, CPed* victim, struct CVector* pos, int seen, unsigned char policeVictim); // 0x57b160 (last arg read as a byte)
    void Func_57b240(int type, float* pos, int seen);                                 // 0x57b240
    void Func_57b540(int type, int* pos, int victim, unsigned seen);                  // 0x57b540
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
    void Func_57be20(int cop);                                                        // 0x57be20 a cop taken off the pursuit list (+0x1f4)
    bool Func_57c1b0(void* ped);                                                      // 0x57c1b0 (from Wanted.cpp)
    bool Func_57c250(void* ped);                                                      // 0x57c250 (from Wanted.cpp)
    int m_ChaosLevel;                                                                      // +0x0 (saved with the player, 0x5edef0) (gta-reversed, by use)
    union {
        char pad_4[0x14]; // other units still index it
        struct {
            int m_ChaosLevelBeforeParole;        // +0x4 (0x57beb0 clears it 20 s after +0x10) (gta-reversed, by use)
            unsigned m_LastTimeWantedDecreased;   // +0x8 time of the last decrement of the chaos value (0x57beb0) (gta-reversed, by use)
            unsigned m_LastTimeWantedLevelChanged;   // +0xc time the wanted level last changed (0x57adf0) (gta-reversed, by use)
            unsigned m_TimeOfParole;  // +0x10 (0x57beb0) (gta-reversed, by use)
            float m_Multiplier; // +0x14 gta-reversed m_Multiplier (new crimes' contribution is multiplied by it; scripts 0x3c7)
        };
    };
    unsigned char m_NumCopsInPursuit; // +0x18 (0x647ae0: > 1 picks another line) (gta-reversed, by use)
    unsigned char m_MaxCopsInPursuit; // +0x19 (gta-reversed m_MaxCopsInPursuit, by use in 0x57be60: cops are dropped while field_18 > this)
    char pad_1a[0x2]; // +0x1a a word is stored over +0x19..+0x1a by 0x57adf0
    short m_ChanceOnRoadBlock;         // +0x1c (0x646b90: 0 = no chase) (gta-reversed, by use)
    unsigned char m_Flags; // +0x1e flags (4 tested by 0x646b90) (gta-reversed, by use)
    char pad_1f;
    unsigned m_CurrentChaseTime; // +0x20 seconds spent at level 5 or more (0x57beb0) (gta-reversed, by use)
    unsigned m_CurrentChaseTimeCounter; // +0x24 time of the last second counted (0x57beb0) (gta-reversed, by use)
    char m_TimeCounting;     // +0x28 set while at level 5 or more (0x57beb0) (gta-reversed, by use)
    char pad_29[0x3];
    int m_WantedLevel; // +0x2c wanted level (signed compares in 0x57b690; saved as a byte, 0x5edef0) (gta-reversed, by use)
    int m_WantedLevelBeforeParole; // +0x30 (0x57b690 compares it with +0x2c) (gta-reversed, by use)
    CCrimeBeingQd m_crimes[16]; // +0x34 reported after 500 ms (0x57b8c0), forgotten after 10 s
    CPed* m_CopsInPursuit[10]; // +0x1f4 pursuit cops, 0 = free slot (the "CopPursuit pointer list" of Wanted.cpp) (gta-reversed, by use)
    char pad_21c[0x298 - 0x21c]; // the police scanner audio entity (0x560fe0)
    char m_StoredPoliceBackOff;              // +0x298 the last value of (flags & 7) != 0 seen by 0x57beb0 (gta-reversed, by use)
    char pad_299[0x3];
};
typedef char CWanted_size_check[sizeof(CWanted) == 0x29c || sizeof(void*) != 4 ? 1 : -1]; // 0x560fe0 allocates 0x29c bytes
