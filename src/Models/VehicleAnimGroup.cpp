#include "VehicleAnimGroup.h"
// CVehicleAnimGroup's two data functions (0x5d7270-0x5d7360): an object file of its own (0x5dab00 calls CopyAnimGroup
// without seeing its body). File name from gta-reversed.

// 0x5d7260 target: ??1CVehicleAnimGroup@@QAE@XZ

// 0x89c8d0 target: ??__EgVehicleAnimGroups@@YAXXZ
// 0x89deb0 target: ??__FgVehicleAnimGroups@@YAXXZ
CVehicleAnimGroup gVehicleAnimGroups[30]; // 0xcb9468

// 0x5d7270
void CVehicleAnimGroup::CopyAnimGroup(const CVehicleAnimGroup* src) {
    group[0] = src->group[0];
    group[1] = src->group[1];
    groupMask = src->groupMask;
    flags = src->flags;
    for (int i = 0; i < 5; i++)
        generalTiming[i] = src->generalTiming[i];
    for (int i = 0; i < 4; i++) {
        m_processDoorStartTimes[i] = src->m_processDoorStartTimes[i];
        m_processDoorStopTimes[i] = src->m_processDoorStopTimes[i];
    }
}

// 0x5d72e0
void CVehicleAnimGroup::InitAnimGroup(unsigned char firstGroup, unsigned char secondGroup, int animFlags, int specialFlags, float* p0, float* p1, float* p2) {
    group[0] = firstGroup;
    group[1] = secondGroup;
    groupMask = animFlags;
    flags = specialFlags;
    for (int i = 0; i < 5; i++)
        generalTiming[i] = p0[i];
    for (int i = 0; i < 4; i++) {
        m_processDoorStartTimes[i] = p1[i];
        m_processDoorStopTimes[i] = p2[i];
    }
}

