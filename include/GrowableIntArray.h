#pragma once
// CGrowableIntArray: a growable array of 32-bit values {capacity, count, data}. Name from behaviour: 0x764510 allocates
// n ints (count 0), 0x7645b0 reallocates to n ints and copies min(n, count), 0x764db0 appends and doubles the
// capacity until the value fits, 0x764550 frees the data. No caller and no object in the exe (no RTTI, no string):
// the owner is unknown. Was named StackU32x64_764550 (the 64 was not evidenced).
class CGrowableIntArray {
public:
    int m_Capacity; // +0x0
    int m_Count;    // +0x4
    int* m_Data;    // +0x8
    void Func_764510(unsigned n); // 0x764510
    void Func_7645b0(int n);      // 0x7645b0
    void Func_764db0(int a0);     // 0x764db0
    ~CGrowableIntArray();         // 0x764550
};
typedef char CGrowableIntArray_size_check[sizeof(CGrowableIntArray) == 0xc || sizeof(void*) != 4 ? 1 : -1];
