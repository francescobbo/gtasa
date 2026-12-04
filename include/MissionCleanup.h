#pragma once
// CMissionCleanup: shared class of the units' copies CMissionCleanup_46a, CMissionCleanup_46d, CMissionCleanup_46e2, CMissionCleanup_9a2, CMissionCleanup_b3 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CMissionCleanup {
public:
    void Process();                     // 0x46d390  (from unit_46ad39.cpp)
    void Remove(int handle, char type); // 0x46a570  (from TheScripts.cpp)
    void Add(int handle, char type);    // 0x468700  (from TheScripts.cpp)
};
