#pragma once
// CEventScanner: the ped intelligence's event scanner, the sub-object at CPedIntelligence +0x18c (0xd4 bytes, the
// next CPedIntelligence member is at +0x260). Ctor 0x6217d0 (inline in the intelligence's ctor 0x6236b0); per-frame
// ScanForEvents 0x624510 runs the sub-scanners.
// the layout is from the asm of the methods below.
#include "Timer.h"
#include "tasks/TaskTimer.h"
#include "AttractorScanner.h"
class CPed;
class CEntity;

// +0x4 of the event scanner: every 500 ms while the ped goes to a point, the closest vehicle across the way is a
// CEventPotentialWalkIntoVehicle.
struct CVehiclePotentialCollisionScanner {
    static const float ms_fMinAvoidSpeed; // 0x8b75e0
    void ScanForVehiclePotentialCollisionEvents(CPed* ped, CEntity** list, int n); // 0x61fc70 (list and count are not used, sic)
    CTaskTimerData m_timer;                                                                // +0x0
};

// +0x10 of the event scanner: the same for the objects (the intelligence's object scanner built on the stack).
struct CObjectPotentialCollisionScanner {
    void ScanForObjectPotentialCollisionEvents(CPed* ped); // 0x622e30
    CTaskTimerData m_timer;                                        // +0x0
};

// A potential-walk-into-ped event for the nearest scanned ped in front (0x622b40). It has no state: the original calls it
// on an uninitialised local (ecx unused), so it is not a member of the event scanner (name from behaviour).
struct CPedPotentialCollisionScanner {
    void Func_622b40(CPed* ped, CEntity* a); // 0x622b40 a is the intelligence's closest ped (+0x170)
};

// +0xac of the event scanner (CPedIntelligence +0x238): a timer, then three flags that tell which peds may react.
struct CPedAcquaintanceScanner {
    static float ms_fThresholdDotProduct; // 0xc97e7c
    bool Func_61ff50(CPed* ped);                 // 0x61ff50 whether the ped may scan now
    void Func_651370(char a0, char a1, char a2); // 0x651370 sets the three flags
    void Func_624470(CPed* ped, void* list, int n); // 0x624470 every interval (0x94571c): scans the list when 0x61ff50 allows it
    // the scan itself, also run on a scanner built on the stack by the kill-threats tasks (0x6421a0, 0x64a3e0)
    void FindClosestAcquaintance(CPed* ped, int type, void* list, int n, CPed** found, int* idx);      // 0x6240a0
    int Func_623b80(CPed* ped, int type, int prev, CPed* other, CPed** found, int* idx);   // 0x623b80
    bool Func_623150(CPed* ped, int type, CPed* other);                                  // 0x623150 an acquaintance event about other
    CTaskTimerData m_timer;                              // +0x0
    char m_bScanAllowedScriptPed;  // +0xc
    char m_bScanAllowedInVehicle;                // +0xd
    char m_bScanAllowedScriptedTask;             // +0xe
    char pad_f;
};
typedef char CPedAcquaintanceScanner_size_check[sizeof(CPedAcquaintanceScanner) == 0x10 || sizeof(void*) != 4 ? 1 : -1];

// +0xbc of the event scanner: a ped in view, in the light, in front of the ped is a CEventSexyPed.
struct CSexyPedScanner {
    void Func_620120(CPed* ped, CPed** peds, int n); // 0x620120
    CTaskTimerData m_timer;                                  // +0x0
};

// +0xc8 of the event scanner: the nearest fire is a CEventFireNearby.
struct CNearbyFireScanner {
    void Func_620380(CPed* ped); // 0x620380
    CTaskTimerData m_timer;              // +0x0
};

class CEventScanner {
public:
    CEventScanner();                    // 0x6217d0 sets the next scan time (now + up to 3000 ms) at +0 and zeroes the rest
    void ScanForEvents(CPed* ped);      // 0x624510 every pass after the next scan time: the sub-scanners, then the ped's fire / health / bus events
    void ScanForEventsNow(CPed* ped, int a); // 0x6218b0 a == 0: the timer at +0x4 restarted, the attractors of the 16 scanned objects looked at
    unsigned m_nNextScanTime;                                         // +0x0
    CVehiclePotentialCollisionScanner m_vehiclePotentialCollisionScanner; // +0x4
    CObjectPotentialCollisionScanner m_objectPotentialCollisionScanner;   // +0x10
    CAttractorScanner m_attractorScanner;                             // +0x1c
    CPedAcquaintanceScanner m_pedAcquaintanceScanner;                 // +0xac
    CSexyPedScanner m_sexyPedScanner;                                 // +0xbc
    CNearbyFireScanner m_nearbyFireScanner;                           // +0xc8
};
typedef char CEventScanner_size_check[sizeof(CEventScanner) == 0xd4 || sizeof(void*) != 4 ? 1 : -1];

// declared for the units that call them (tools/declhome.py --move)
extern float g_945744_621; // 0x945744 (defined in EventScanner.cpp)
extern float g_945748_621; // 0x945748
extern float g_94574c_621; // 0x94574c
