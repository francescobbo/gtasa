#pragma once
class CTask;
// CTaskManager: shared class of the units' copies CTaskManager_4196, CTaskManager_44d, CTaskManager_45d, CTaskManager_49f, CTaskManager_5fc, CTaskManager_623, CTaskManager_638, CTaskManager_66c, CTaskManager_676, CTaskManager_6ad, CTaskManager_6e2 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CTaskManager {
public:
    CTask* FindActiveTaskByType(int type);       // 0x6ad8f0  (from unit_40ff50.cpp)
    void SetTask(void* t, int slot, int unused); // 0x6add10  (from unit_49f47b.cpp)
    void Construct(void* ped);                   // 0x6ad840  (from unit_622500.cpp)
    CTask* Func_6ad8d0();                        // 0x6ad8d0  (from unit_638000.cpp)
};
