#pragma once
class CEvent;
// CEventHandler: shared class of the units' copies CEventHandler_4b2, CEventHandler_4b3, CEventHandler_4c, CEventHandler_61d, CEventHandler_61e, CEventHandler_623 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CEventHandler {
public:
    CEvent* Func_4c1cf0();       // 0x4c1cf0  (from unit_623985.cpp)
    void Func_612ef0(CEvent* e); // 0x612ef0  (from CEventGroup.cpp)
    void Flush_4cd400();         // 0x4cd400  (from unit_61bb76.cpp)
    void HandleEvents();         // 0x4cdf00  (from unit_61bb76.cpp)
    void Construct(void* ped);   // 0x4cde70  (from unit_622500.cpp; zeroes the block below)
    void* ped;                   // +0x0: the ped (stored by Construct)
    int field_4[6];              // +0x4: zeroed by Construct; the event pointers of CEventHandlerHistory_4cd (+0x8..+0x10) are in here
    short field_1c;              // +0x1c: zeroed by Construct
    int field_20[5];             // +0x20: zeroed by Construct
};
