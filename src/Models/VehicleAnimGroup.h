#pragma once
#include "Vector.h"
// CVehicleAnimGroup: shared class of the units' copies CVehicleAnimGroup_6749, CVehicleAnimGroup_71e (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CVehicleAnimGroup {
public:
    ~CVehicleAnimGroup() {}                         // 0x5d7260: inline and empty (no call, no EH frame for locals, 0x5daeb0); 0x5d7260 is the copy the array's atexit destructor (0x89deb0) passes to the vector destructor iterator
    CVehicleAnimGroup();                            // 0x5daa30 (the offsets of the two groups, flags and timings cleared)
    CVehicleAnimGroup& operator=(const CVehicleAnimGroup& o); // 0x5dab00
    void CopyAnimGroup(const CVehicleAnimGroup* src); // 0x5d7270 (name from gta-reversed CopyAnimGroup, by behaviour: it copies everything the data file sets, not the door offsets)
    void InitAnimGroup(unsigned char firstGroup, unsigned char secondGroup, int animFlags, int specialFlags, float* generalTiming, float* startTiming, float* endTiming); // 0x5d72e0 (name from gta-reversed InitAnimGroup)
    int GetDoorAnimIndex(int animation);                 // 0x71e250 the anim's group
    float GetDoorAnimTime(int animation);        // 0x71e3d0
    struct CVector GetDoorEntryPoint(int index); // 0x71e460
    signed char group[2];                           // +0x0
    char pad_2[2];
    int groupMask;      // +0x4
    union { // +0x8 sVehicleAnimDataSpecialFlags in gta-reversed
        unsigned int flags;
        struct {
            unsigned int : 2;
            unsigned int useKartDriveAnims : 1;
            unsigned int useTruckDriveAnims : 1;
        };
    };
    float generalTiming[5]; // +0xc (gta-reversed sVehAnimGroupGeneralTiming: get in, jump out, get out, car jack, fall out). 0x66a5e0 / 0x66a5f0 store single bytes at +0x14 / +0x15 of it
    float m_processDoorStartTimes[4]; // +0x20 (0x66a530 / 0x66a4b0 index it; [0]: 0x673d40 the open-door anim time where the door starts to move); name: Android CVehicleAnimGroup::m_processDoorStartTimes
    float m_processDoorStopTimes[4]; // +0x30 (0x66a530); name: Android CVehicleAnimGroup::m_processDoorStopTimes
    CVector m_offsets[7]; // +0x40 Android CVehicleAnimGroup::m_offsets. 0x5daa30 clears only the first five.
    void DeadCode_66a5e0(char a0);                        // 0x66a5e0
    void DeadCode_66a5f0(char a0);                        // 0x66a5f0
    float* ComputeProcessDoorTimes(int a0, float* p1, float* p2); // 0x66a4b0 (*p1 = m_processDoorStartTimes[a0], *p2 = m_processDoorStopTimes[a0])
};
typedef char CVehicleAnimGroup_size_check[sizeof(CVehicleAnimGroup) == 0x94 || sizeof(void*) != 4 ? 1 : -1]; // imul 0x94 at 0xcb9468
extern CVehicleAnimGroup gVehicleAnimGroups[30];                                                             // 0xcb9468 30 entries: the gap to gGameAccelerationConstX10_WaterLevel1 (0xcba5c0) is 30 * 0x94 (index: handling +0xde)

class CVehicleAnimGroupData {
public:
    static int GetAnimGroup(int group, int animation); // 0x65d7f0 the anim of a vehicle anim group
    static CVector ComputeAnimDoorOffsets(int group, int index); // 0x66a500
    static int DoCloseDoorAfterGettingOut(int a0); // 0x66a560
    static int DoCloseDoorAfterGettingIn(int a0); // 0x66a580
    static int DoOpenDoorBeforeGettingIn(int a0); // 0x66a5a0
};
