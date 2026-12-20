#pragma once
#include "AEPoliceScannerAudioEntity.h"
class CPed;
// CWanted: shared class of the units' copies CWanted_40c6, CWanted_422, CWanted_44d, CWanted_541, CWanted_5cb, CWanted_654, CWanted_694, CWanted_6ba, CWanted_6be, CWanted_6fc, CWanted_9d4 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
// One queued crime (0x1c bytes). Layout and name from gta-reversed's CCrimeBeingQd, which has the same fields.
struct CCrimeBeingQd {
    int type;            // +0x0 0 = free slot
    CPed* key1;          // +0x4 the victim (0x57b160 matches records on type and this)
    unsigned startTime;  // +0x8
    CVector pos;         // +0xc
    unsigned char reported; // +0x18
    unsigned char flag2;    // +0x19
    char pad_1a[2];
};
typedef char CCrimeBeingQd_size_check[sizeof(CCrimeBeingQd) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
class CEntity;
class CPlaceable;
class CWanted {
public:
    // Static members: class and names from the Android symbols (addresses at the definitions).
    static bool bUseNewsHeliInAdditionToPolice; // 0xc0fee4

    CWanted* Func_562650(unsigned char flags);                                        // 0x562650 scalar deleting destructor (flag bit 0: delete)
    void UpdateWantedLevel();                                                           // 0x57adf0 wanted level from the chaos value (gta-reversed, by behaviour)
    void Func_57b490();                                                               // 0x57b490 reset
    void Func_57b510();                                                               // 0x57b510 (same as 0x57b490)
    void UpdateCrimesQ();                                                               // 0x57b8c0 reports and forgets the crime records (gta-reversed, by behaviour)
    void Func_57beb0();                                                               // 0x57beb0 per-frame update
    int AddCrimeToQ(int type, CPed* victim, struct CVector* pos, int seen, unsigned char policeVictim); // 0x57b160 (last arg read as a byte) (gta-reversed, by behaviour)
    void ReportCrimeNow(int type, struct CVector* pos, int seen);                                // 0x57b240 (gta-reversed, by behaviour)
    void RegisterCrime_Immediately(int type, CVector* pos, CPed* victim, unsigned seen);                  // 0x57b540
    int AreSwatRequired();                                                                // 0x57b0a0 level 4 or flag 8  (from CarCtrl.cpp) (gta-reversed, by behaviour)
    int AreFbiRequired();                                                                // 0x57b0c0 level 5 or flag 0x10  (from CarCtrl.cpp) (gta-reversed, by behaviour)
    int AreArmyRequired();                                                                // 0x57b0e0 level 6 or flag 0x20  (from CarCtrl.cpp) (gta-reversed, by behaviour)
    void ClearWantedLevelAndGoOnParole();                                                               // 0x57b6c0  (from PathFind.cpp) (gta-reversed, by behaviour)
    void RemoveExcessPursuitCops();                                                               // 0x57be60 drops cops from the pursuit list (+0x1f4, 10 entries) while +0x19 < +0x18 (called on the player's wanted record by Tasks/TaskTypes/PoliceTasks.cpp) (gta-reversed, by behaviour)
    void SetWantedLevelNoDrop(int level);                                                      // 0x57b690 at least this wanted level  (from Events/CEventHandler.cpp) (gta-reversed, by behaviour)
    void CheatWantedLevel(int level);                                                      // 0x57b660 (ret 4) sets the level, then 0x57b580 and 0x57adf0 (from PlayerPed.cpp) (gta-reversed, by behaviour)
    void ClearQdCrimes();                                                               // 0x57b140  (from Cutscene.cpp) (gta-reversed, by behaviour)
    bool CanCopJoinPursuit(CPed* cop);                                                      // 0x57c1b0  (from unit_6939c0.cpp) (gta-reversed, by behaviour)
    bool IsInPursuit(CPed* cop);                                                      // 0x57b430 (gta-reversed, by behaviour)
    int NumOfHelisRequired();                                                                // 0x57b100  (from Entity/Vehicle/PoliceHelis.cpp) (gta-reversed, by behaviour)
    void RegisterCrime(int type, struct CVector* pos, CPed* victim, bool policeVictim); // 0x57b520 a crime reported (gta-reversed, by behaviour)
    void SetWantedLevel(int level);                                                      // 0x57b580 (sets the level; called by 0x57b660, 0x57b690)
    bool IsClosestCop(CPed* a0, int a1);                                               // 0x57b930 is the entity (a0) among the a1 pursuit cops nearest the player (gta-reversed, by behaviour)
    void RemovePursuitCop(CPed* cop);                                                        // 0x57be20 a cop taken off the pursuit list (+0x1f4) (gta-reversed, by behaviour)
    bool SetPursuitCop(CPlaceable* ped);                                                      // 0x57c250 (from Wanted.cpp) (gta-reversed, by behaviour)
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
    unsigned char field_1a; // +0x1a read by 0x632500 (compared with the car count); a word is stored over +0x19..+0x1a by 0x57adf0
    char field_1b; // +0x1b cleared with +0x1a and +0x1c by 0x57b490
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
    CAEPoliceScannerAudioEntity m_policeScanner; // +0x21c the police scanner audio entity (0x560fe0); 0x7c bytes, no members of its own
    char m_StoredPoliceBackOff;              // +0x298 the last value of (flags & 7) != 0 seen by 0x57beb0 (gta-reversed, by use)
    char pad_299[0x3];
};
typedef char CWanted_size_check[sizeof(CWanted) == 0x29c || sizeof(void*) != 4 ? 1 : -1]; // 0x560fe0 allocates 0x29c bytes

// declared for the units that call them (tools/declhome.py --move)
class CPlaceName;
extern int gMaxChaos;                            // 0x940884
void Func_57adb0();                             // 0x57adb0
void Func_57b400(CPed* param_1, CPed** param_2, char* param_3); // 0x57b400
void Func_57b460();                             // 0x57b460
void InitUserDisplay();                        // 0x57abf0
void InitialiseWantedStaticVariables();                        // 0x57add0
void SetMaxWantedLevel(int level);       // 0x57afc0
int WorkOutPolicePresence(CVector pos, float radius);           // 0x57b710
