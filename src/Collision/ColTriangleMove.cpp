// Boundary: unproven: the original calls 0x54bfe0 from 0x54c010; it is a separate object from ColQuery.cpp (found by inlining trial).
#include "Common.h"
#include "ColTriangle.h"
#include "MemoryMgr.h"

extern unsigned int gDraft_bffbb4; // 0xbffbb4 (defined in GameStep.cpp)

// 0x54bfe0
bool Func_54bfe0(CColTriangle** param_1) {
    void* iVar1;
    CColTriangle* v = *param_1;

    if (v != 0) {
        gDraft_bffbb4 = gDraft_bffbb4 + 1;
        iVar1 = RwMemoryMove(v);
        if (iVar1 != *param_1) {
            *param_1 = (CColTriangle*)iVar1;
            return true;
        }
    }
    return false;
}
