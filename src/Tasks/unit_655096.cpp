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

// 0x6550e0
void CTaskComplexSequence::Func_6550e0(int i, CTask* t) {
    if (i < 8) {
        if (tasks[i])
            delete tasks[i];
        tasks[i] = t;
        return;
    }
    if (t)
        delete t;
}

struct CDeletable_655 {
    virtual void DeletingDtor(unsigned flags);
};
extern int gOpenSequence;                // 0x946bb8
extern char gSequenceInUse[0x40];        // 0xca50c0
extern char gRecords_ca5114[0x40][0x40]; // 0xca5114: +0 count, +4.. 8 owned objects, +0x24 / +0x28
// 64 records: owned objects deleted, counters cleared
// 0x655130
void Func_655130() {
    gOpenSequence = -1;
    for (int r = 0; r < 0x40; r++) {
        gSequenceInUse[r] = 0;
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

// Func_655130 without the gOpenSequence reset
// 0x6551a0
void DraftCall_6551a0() {
    volatile int r = 0; // original keeps the counter in its frame slot
    int* rec = (int*)(gRecords_ca5114[0] + 0x24);
    do {
        gSequenceInUse[r] = 0;
        int* p = rec - 8;
        for (int k = 8; k != 0; k--) {
            if (*p)
                ((CDeletable_655*)*p)->DeletingDtor(1);
            *p++ = 0;
        }
        r++;
        *(rec - 9) = 0;
        *rec = 0;
        *(rec + 1) = 0;
        rec += 0x10;
    } while ((intptr_t)rec < 0xca6138);
}

// a free sequence slot (flag clear, no first task): 32..63 for a mission, else 0..31; -1 if none
// 0x655200
int FindFreeSequence(char missionCleanup) {
    int i = missionCleanup ? 0x20 : 0, end = missionCleanup ? 0x40 : 0x20;
    for (; i < end; i++)
        if (!gSequenceInUse[i] && !*(int*)(gRecords_ca5114[i] + 4))
            return i;
    return -1;
}
