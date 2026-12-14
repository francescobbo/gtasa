// Boundary: unproven: CTaskComplexSequence::AddTask/SetTasks and the sequence pool (gSequences) helpers, named by content; TaskComplexSequence.cpp is outside this range.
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
void CTaskComplexSequence::SetTasks(int i, CTask* t) {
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
// 64 sequences: owned tasks deleted, index and repeat counters cleared
// 0x655130
void Func_655130() {
    gOpenSequence = -1;
    for (int r = 0; r < 0x40; r++) {
        gSequenceInUse[r] = 0;
        CTask** p = gSequences[r].tasks;
        for (int k = 0; k < 8; k++) {
            if (p[k])
                delete p[k];
            p[k] = 0;
        }
        gSequences[r].m_CurrTaskIdx = 0;
        gSequences[r].m_RepeatMode = 0;
        gSequences[r].m_RepeatedCnt = 0;
    }
}

// Func_655130 without the gOpenSequence reset
// name: Android CTaskSequences::CleanUpForShutdown
// 0x6551a0
void CleanUpTaskSequencesForShutdown() {
    volatile int r = 0; // original keeps the counter in its frame slot
    CTaskComplexSequence* rec = gSequences;
    do {
        gSequenceInUse[r] = 0;
        CTask** p = rec->tasks;
        for (int k = 8; k != 0; k--) {
            if (*p)
                delete *p;
            *p++ = 0;
        }
        r++;
        rec->m_CurrTaskIdx = 0;
        rec->m_RepeatMode = 0;
        rec->m_RepeatedCnt = 0;
        rec++;
    } while (rec < gSequences + 0x40);
}

// a free sequence slot (flag clear, no first task): 32..63 for a mission, else 0..31; -1 if none
// 0x655200
int FindFreeSequence(char missionCleanup) {
    int result = -1;
    int first, end;
    if (missionCleanup) {
        first = 32;
        end = 64;
    } else {
        first = 0;
        end = 32;
    }
    for (int i = first; i < end; i++) {
        if (!gSequenceInUse[i] && !gSequences[i].tasks[0]) {
            result = i;
            break;
        }
    }
    return result;
}
