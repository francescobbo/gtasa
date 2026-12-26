// Boundary: unproven: dominant class CPedIntelligence (1 function) plus CPedAcquaintanceScanner setters (2 functions in the same range).
// 0x651345-0x6513d0: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include <stddef.h> // intptr_t
#include "PedIntelligence.h"

// 0x651370
void CPedAcquaintanceScanner::Func_651370(char a0, char a1, char a2) {
    m_bScanAllowedScriptPed = a0;
    m_bScanAllowedInVehicle = a1;
    m_bScanAllowedScriptedTask = a2;
}

// 0x6513a0
void CPedIntelligence::Func_6513a0(char a0, char a1, char a2) {
    m_eventScanner.m_pedAcquaintanceScanner.m_bScanAllowedScriptPed = a0;
    m_eventScanner.m_pedAcquaintanceScanner.m_bScanAllowedInVehicle = a1;
    m_eventScanner.m_pedAcquaintanceScanner.m_bScanAllowedScriptedTask = a2;
}

// CPedIntelligence::Func_651390 (declared in PedIntelligence.h): GetTaskSecondary (0x6ad9d0) on the
// task manager at +0x4 (GetTaskManager()). The symbol keeps the header's class name (CPedIntelligence
// is its typedef): ./match finds it by mangled name.
// 0x651390 target: ?Func_651390@CPedIntelligence@@QAEXH@Z
void CPedIntelligence::Func_651390(int a0) { GetTaskManager()->GetTaskSecondary(a0); }
