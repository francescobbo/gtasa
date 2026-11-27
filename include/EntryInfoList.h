#pragma once
// CEntryInfoList: shared class of the units' copies CEntryInfoList_546, CEntryInfoList_553 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CEntryInfoNode;
class CEntryInfoList {
public:
    CEntryInfoList() { first = 0; } // inline: CPhysical's ctor 0x5531f0 (EH state for the member)
    ~CEntryInfoList() { Flush(); }  // inline: CPhysical's dtor 0x553420
    void Flush();                   // 0x546eb0 every node freed
    CEntryInfoNode* first;          // +0x0
};
