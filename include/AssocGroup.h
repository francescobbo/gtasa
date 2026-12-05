#pragma once
// CAssocGroup: shared class of the units' copies CAssocGroup_4d8, CAssocGroup_4dd (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
struct CStaticAssoc_4d8; // include/AnimStaticAssoc.h
class CAssocGroup {
public:
    CStaticAssoc_4d8* GetAnimation(const char* name); // 0x4d8140 (the association whose anim has that name; array at +4, 0x14 each, count +8)
};
