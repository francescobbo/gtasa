#pragma once
// CGroupMembers: shared class of the units' copies CGroupMembers_583, CGroupMembers_597, CGroupMembers_7f6, CGroupMembers_92b, CGroupMembers_c7, CGroupMembers_lb7 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CGroupMembers {
public:
    bool IsFollower(char* ped); // 0x6120f0  (from World.cpp)
};  // the membership methods 0x6121a0 / 0x6120c0 are CMembership's (Membership.h); asm: ecx = group + 8
