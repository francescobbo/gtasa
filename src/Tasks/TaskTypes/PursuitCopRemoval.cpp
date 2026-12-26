// Boundary: unproven: the original calls 0x6b8f40 from 0x6b8f70; it is a separate object from PoliceTasks.cpp (found by inlining trial).
#include "Common.h"
#include "Ped.h"
#include "Wanted.h"

// 0x6b8f40
// __stdcall in the original (ret 4): the ped is its one argument. Called from 0x6b8f70 (CTaskComplexPolicePursuit::PersistPursuit).
void __stdcall ClearPursuit(CPed* cop) {
    if (FindPlayerPed(-1)) {
        CWanted* wanted = FindPlayerWanted(-1);
        wanted->RemovePursuitCop(cop);
    }
}
