#pragma once
class CTask;
class CPed;
// The ped's task manager (CPedIntelligence +0x4; layout from the ctor 0x6ad840 and the loops of src/Tasks/unit_6ac4b8.cpp).
// Name: CTaskManager is in the RTTI-less family of copies named by the units' authors; the method names marked
// "gta-reversed" are CTaskManager members of gta-reversed with the same behaviour.
// The per-unit copies of this class (CTaskMgr in include/TaskMgr.h, CTaskManager_6ad, the old views) are merged into it.
class CTaskManager {
public:
    CTaskManager(CPed* ped);                         // 0x6ad840 clears all tasks, ped at +0x2c
    void Func_6ad880();                              // 0x6ad880 deletes every task (the dtor body)
    CTask* Func_6ad8d0();                            // 0x6ad8d0 the first non-null primary task (gta-reversed GetActiveTask)
    CTask* FindActiveTaskByType(int type);           // 0x6ad8f0 in the first primary chain, else the secondaries
    CTask* FindTaskByTypeInSlot(int slot, int type); // 0x6ad990 in one primary chain
    CTask* GetTaskSecondary(int slot);               // 0x6ad9d0 secondary[slot]
    bool Func_6ad9e0(CTask* t);                      // 0x6ad9e0 t is one of the secondary tasks
    void Flush();                                    // 0x6ada10 deletes every primary and secondary task
    void Func_6ada60();                              // 0x6ada60 aborts (priority 2) and deletes every task that agrees
    void ParentTaskUpdated(CTask* t);                // 0x6adae0 a finished sub task: the next one of the nearest parent that has one
    void Func_6adb60(void* p);                       // 0x6adb60 slot 5 on every primary task
    CTask* GetSimplestActiveTask();                  // 0x6adb90 deepest task of the first primary
    CTask* GetSimplestTask(int slot);                // 0x6adbc0
    void AddSubTasks(CTask* t);                      // 0x6adbf0
    void ManageTask(CTask* t);                       // 0x6adc80 lets each complex task replace its sub task
    void SetTask(CTask* t, int slot, int unused);    // 0x6add10 primary slot
    void SetTaskSecondary(CTask* t, int slot);       // 0x6adda0
    void ClearTaskEventResponse();                   // 0x6ade20 deletes primary[1] (temp response), else primary[2] (gta-reversed ClearTaskEventResponse)
    void ManageTasks();                              // 0x6ade70

    // Compat names of the old CTaskMgr and view copies, for units that are not migrated yet: separate declarations
    // of the same addresses (an inline forwarder changes the callers' code); remove each with its last user.
    void SetTask(void* t, int slot, int unused); // 0x6add10
    CTask* FindTaskByType(int type);             // 0x6ad8f0
    CTask* GetTaskPrimary(int i);                // 0x6ad9d0 sic: the old name was wrong, this reads +0x14 (secondary)
    CTask* Func_6adb90();                        // 0x6adb90
    CTask* Func_6adbc0(int slot);                // 0x6adbc0
    void Flush_6ada60();                         // 0x6ada60
    void Func_6ade20();                          // 0x6ade20

    CTask* primary[5];   // +0x0
    CTask* secondary[6]; // +0x14
    CPed* ped;           // +0x2c
};
typedef char CTaskManager_size_check[sizeof(CTaskManager) == 0x30 || sizeof(void*) != 4 ? 1 : -1];
