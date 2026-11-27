#pragma once
struct CVector;
// CEntryExit: shared class of the units' copies CEntryExit_440, CEntryExit_443, CEntryExit_445 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CEntryExit {
public:
    bool IsInArea(const CVector* p);   // 0x440e50  (from unit_440b90.cpp)
    void Func_441440(CVector* pos);    // 0x441440  (from unit_440b90.cpp)
    bool TransitionStarted(char* ped);  // 0x442b40  (from unit_4437ab.cpp)
    bool TransitionFinished(char* ped); // 0x443080  (from unit_4437ab.cpp)
};
