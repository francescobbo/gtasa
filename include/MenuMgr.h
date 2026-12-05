#pragma once
// CMenuMgr: shared class of the units' copies CMenuMgr_4054, CMenuMgr_407, CMenuMgr_41b8, CMenuMgr_46d, CMenuMgr_48f (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CMenuMgr {
public:
    void ShowMessage(const char* key, int a, int b); // 0x58cfd0  (from IplStore.cpp)
    bool CheckMissionPackValidMenu();                // 0x591590  (from unit_46ad39.cpp)
};
extern CMenuMgr gMenu; // 0xc33938
