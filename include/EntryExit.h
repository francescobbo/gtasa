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
    char pad_0[0x30];
    short field_30;             // +0x30 (saved by 0x5f16e0)
    char field_32;              // +0x32 (tested by 0x5f00b0)
    char pad_33[5];
    CEntryExit* m_link;         // +0x38 (0x5f00b0 tests the linked one's +0x32 when set)
};
typedef char CEntryExit_size_check[sizeof(CEntryExit) == 0x3c || sizeof(void*) != 4 ? 1 : -1]; // 0x3c-byte pool slots (0x5f00b0)
