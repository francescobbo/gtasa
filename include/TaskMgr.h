#pragma once
class CTask;
// CTaskMgr: shared class of the units' copies CTaskMgr_376, CTaskMgr_445, CTaskMgr_4452, CTaskMgr_46b, CTaskMgr_46d3, CTaskMgr_46e2, CTaskMgr_4703, CTaskMgr_4b3, CTaskMgr_4c, CTaskMgr_4c8, CTaskMgr_4eee, CTaskMgr_518b, CTaskMgr_530, CTaskMgr_536, CTaskMgr_5512, CTaskMgr_5aef, CTaskMgr_5bc, CTaskMgr_5ff, CTaskMgr_6005, CTaskMgr_6029, CTaskMgr_603, CTaskMgr_604, CTaskMgr_61d, CTaskMgr_61e, CTaskMgr_626, CTaskMgr_629e, CTaskMgr_630, CTaskMgr_631, CTaskMgr_632, CTaskMgr_689, CTaskMgr_6b0, CTaskMgr_6c2, CTaskMgr_75d, CTaskMgr_818, CTaskMgr_d10, CTaskMgr_d18, CTaskMgr_f (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CTaskMgr {
public:
    void SetTask(void* t, int slot, int b);          // 0x6add10  (from TheScripts.cpp)
    CTask* GetSimplestActiveTask();                  // 0x6adb90  (from unit_443e60.cpp; returns the innermost active task, a CTask)
    void* FindTaskByType(int type);                  // 0x6ad8f0  (from unit_443e60.cpp)
    CTask* GetTaskPrimary(int i);                    // 0x6ad9d0  (from EventHandler.cpp)
    int Func_6ad8d0();                               // 0x6ad8d0  (from unit_516ff4.cpp)
    void Flush_6ada60();                             // 0x6ada60  (from unit_61bb76.cpp)
    void ManageTasks();                              // 0x6ade70  (from unit_61bb76.cpp)
    void Flush();                                    // 0x6ada10  (from unit_61bb76.cpp)
    void SetTaskSecondary(CTask* t, int slot);       // 0x6adda0  (from unit_688710.cpp)
    void Func_6ade20();                              // 0x6ade20  (from unit_4c12b0.cpp)
    CTask* FindTaskByTypeInSlot(int slot, int type); // 0x6ad990  (from unit_4724f0.cpp)
};
