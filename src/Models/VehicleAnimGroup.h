#pragma once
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
    int Func_71e250(int animation);                 // 0x71e250 the anim's group
    float GetAnimTime_71e3d0(int animation);        // 0x71e3d0
    struct CVector GetEntryPoint_71e460(int index); // 0x71e460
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
    float m_offsets[5][3]; // +0x40 (gta-reversed m_aVecDoorOffsets: five of its seven vectors are known here, zeroed by the constructor 0x5daa30); name: Android CVehicleAnimGroup::m_offsets (CVector[7] there)
    char pad_7c[0x18];
    void Func_66a5e0(char a0);                        // 0x66a5e0
    void Func_66a5f0(char a0);                        // 0x66a5f0
    float* Func_66a4b0(int a0, float* p1, float* p2); // 0x66a4b0 (*p1 = m_processDoorStartTimes[a0], *p2 = m_processDoorStopTimes[a0])
};
typedef char CVehicleAnimGroup_size_check[sizeof(CVehicleAnimGroup) == 0x94 || sizeof(void*) != 4 ? 1 : -1]; // imul 0x94 at 0xcb9468
extern CVehicleAnimGroup gVehicleAnimGroups[30];                                                             // 0xcb9468 30 entries: the gap to g_cba5c0 (0xcba5c0) is 30 * 0x94 (index: handling +0xde)
