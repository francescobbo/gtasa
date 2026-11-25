// units.txt row 0x655096-0x655250 (exe bring-up). Placeholder names; fields by offset.
#include "Task.h"
#include "tasks/TaskComplexClasses.h"

// 0x6550a0
bool CTaskComplexSequence::AddTask(CTask* t) {
    for (int i = 0; i < 8; i++) {
        if (!tasks[i]) {
            tasks[i] = t;
            return true;
        }
    }
    delete t;
    return false;
}

struct CDeletable_655 {
    virtual void DeletingDtor(unsigned flags);
};
extern int  g_946bb8_655;               // 0x946bb8
extern char gFlags_ca50c0[0x40];        // 0xca50c0
extern char gRecords_ca5114[0x40][0x40]; // 0xca5114: +0 count, +4.. 8 owned objects, +0x24 / +0x28
// 64 records: owned objects deleted, counters cleared
// 0x655130
void Func_655130() {
    g_946bb8_655 = -1;
    for (int r = 0; r < 0x40; r++) {
        gFlags_ca50c0[r] = 0;
        CDeletable_655** p = (CDeletable_655**)(gRecords_ca5114[r] + 4);
        for (int k = 0; k < 8; k++) {
            if (p[k])
                p[k]->DeletingDtor(1);
            p[k] = 0;
        }
        *(int*)gRecords_ca5114[r] = 0;
        *(int*)(gRecords_ca5114[r] + 0x24) = 0;
        *(int*)(gRecords_ca5114[r] + 0x28) = 0;
    }
}

// a free sequence slot (flag clear, no first task): 32..63 for a mission, else 0..31; -1 if none
// 0x655200
int FindFreeSequence_655200(char missionCleanup) {
    int i = missionCleanup ? 0x20 : 0, end = missionCleanup ? 0x40 : 0x20;
    for (; i < end; i++)
        if (!gFlags_ca50c0[i] && !*(int*)(gRecords_ca5114[i] + 4))
            return i;
    return -1;
}
