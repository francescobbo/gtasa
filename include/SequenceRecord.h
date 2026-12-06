#pragma once
#include "Task.h"
// one 0x40-byte record of gRecords_ca5114: count, the 8 owned tasks, two counters (names not known)
struct SequenceRecord {
    int count;              // +0x0
    CTask* tasks[8];        // +0x4 .. +0x20 owned objects (deleted by Func_655130)
    int field_24;           // +0x24
    int field_28;           // +0x28
    char field_2c[0x14];    // +0x2c .. +0x40 (not used by this unit)
};
typedef char SequenceRecord_size_check[sizeof(SequenceRecord) == 0x40 || sizeof(void*) != 4 ? 1 : -1];
