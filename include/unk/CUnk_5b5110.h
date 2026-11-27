#pragma once
// The object break manager at 0xc41308: 64 entries of 0x20 (unit_5b3832.cpp, gBreakMgr). Placeholder
// class: its methods are only declared here until the unit's own copy is promoted to a header.
class CObject;
struct CVector;
class CUnk_5b5110 {
public:
    bool Func_5b5110();                                            // 0x5b5110
    bool Func_5b58a0(CObject* o, CVector* v, float f, int a);     // 0x5b58a0 a free entry (+0x1 clear) set up for o
};
extern CUnk_5b5110 gBreakMgr_5b5110; // 0xc41308
