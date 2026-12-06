// units.txt row 0x655096-0x655250 (exe bring-up). Placeholder names; fields by offset.
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "DataGlobalsC.h"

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

extern int gOpenSequence;                // 0x946bb8
// one 0x40-byte record of gRecords_ca5114: count, the 8 owned tasks, two counters (names not known)
struct SequenceRecord {
    int count;              // +0x0
    CTask* tasks[8];        // +0x4 .. +0x20 owned objects (deleted by Func_655130)
    int field_24;           // +0x24
    int field_28;           // +0x28
    char field_2c[0x14];    // +0x2c .. +0x40 (not used by this unit)
};
typedef char SequenceRecord_size_check[sizeof(SequenceRecord) == 0x40 || sizeof(void*) != 4 ? 1 : -1];
extern SequenceRecord gRecords_ca5114[0x40]; // 0xca5114
// 64 records: owned objects deleted, counters cleared
// 0x655130
void Func_655130() {
    gOpenSequence = -1;
    for (int r = 0; r < 0x40; r++) {
        gSequenceInUse[r] = 0;
        CTask** p = gRecords_ca5114[r].tasks;
        for (int k = 0; k < 8; k++) {
            if (p[k])
                delete p[k];
            p[k] = 0;
        }
        gRecords_ca5114[r].count = 0;
        gRecords_ca5114[r].field_24 = 0;
        gRecords_ca5114[r].field_28 = 0;
    }
}

// Func_655130 without the gOpenSequence reset
// 0x6551a0
void DraftCall_6551a0() {
    volatile int r = 0; // original keeps the counter in its frame slot
    SequenceRecord* rec = gRecords_ca5114;
    do {
        gSequenceInUse[r] = 0;
        CTask** p = rec->tasks;
        for (int k = 8; k != 0; k--) {
            if (*p)
                delete *p;
            *p++ = 0;
        }
        r++;
        rec->count = 0;
        rec->field_24 = 0;
        rec->field_28 = 0;
        rec++;
    } while ((intptr_t)rec < 0xca6114); // end: 64 records of 0x40 from 0xca5114
}

// a free sequence slot (flag clear, no first task): 32..63 for a mission, else 0..31; -1 if none
// 0x655200
int FindFreeSequence(char missionCleanup) {
    int i = missionCleanup ? 0x20 : 0, end = missionCleanup ? 0x40 : 0x20;
    for (; i < end; i++)
        if (!gSequenceInUse[i] && !gRecords_ca5114[i].tasks[0])
            return i;
    return -1;
}
