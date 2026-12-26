#pragma once
// name from behaviour: a half-open pointer range [lo, hi); 0x778610 tests whether a pointer lies in it (no caller, no RTTI).
struct CPtrRange {
    void* lo; // +0x0
    void* hi; // +0x4
};
typedef char CPtrRange_size_check[sizeof(CPtrRange) == 0x8 || sizeof(void*) != 4 ? 1 : -1];
