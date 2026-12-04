#pragma once
class CPed;
// CPedGroupMembers: shared class of the units' copies CPedGroupMembers_469, CPedGroupMembers_627, CPedGroupMembers_62a (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CPedGroupMembers {
public:
    int Func_6120d0(int ped); // 0x6120d0  (from unit_468550.cpp)
    CPed* GetMember(int i);   // 0x6120c0  (from PlayerPed.cpp)
};
