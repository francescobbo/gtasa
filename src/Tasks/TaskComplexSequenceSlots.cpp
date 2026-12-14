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

static const int kSequenceCount = sizeof(gSequences) / sizeof(gSequences[0]);

// Both loops inline the reset from CTaskComplexSequence::ClearTasks (0x654f90).
static void ClearSequence(CTaskComplexSequence& seq) {
    for (int k = 0; k < 8; ++k) {
        delete seq.tasks[k];
        seq.tasks[k] = 0;
    }
    seq.m_CurrTaskIdx = 0;
    seq.m_RepeatMode = 0;
    seq.m_RepeatedCnt = 0;
}

// name: Android CTaskSequences::Init
// 0x655130
void InitTaskSequences() {
    gOpenSequence = -1;
    for (int r = 0; r < kSequenceCount; r++) {
        gSequenceInUse[r] = 0;
        ClearSequence(gSequences[r]);
    }
}

// name: Android CTaskSequences::CleanUpForShutdown
// 0x6551a0
void CleanUpTaskSequencesForShutdown() {
    for (int r = 0; r < kSequenceCount; r++) {
        gSequenceInUse[r] = 0;
        ClearSequence(gSequences[r]);
    }
}

// a free sequence slot (flag clear, no first task): 32..63 for a mission, else 0..31; -1 if none
// 0x655200
int FindFreeSequence(char missionCleanup) {
    int result = -1;
    int first, end;
    if (missionCleanup) {
        first = 32;
        end = kSequenceCount;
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
