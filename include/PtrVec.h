// Views of MSVC 2010 std::vector<T> / std::vector<T>::iterator instantiations in the unit 0x5483f0 (first, last, end;
// the allocator is empty). Hand-written: the unreferenced out-of-line copies at 0x54c280-0x54c6f0 belong to
// vectors of a 4-byte element whose type nothing in the exe shows (no caller). The attractor code's vectors
// (units 0x605a20 and 0x606350) use the real std::vector.
#ifndef PTRVEC_H
#define PTRVEC_H

// std::vector<T>::iterator: a pointer to the element
class CPtrIter {
public:
    CPtrIter* Func_54c6b0(CPtrIter* p0, char* a1); // 0x54c6b0 ctor into p0
    bool Func_54c340(CPtrIter* p0);                // 0x54c340 operator==
    bool Func_54c6d0(CPtrIter* p0);                // 0x54c6d0 operator!=
    CPtrIter* Func_54c280(char* a0, int a1);       // 0x54c280 ctor (pointer, container)
    CPtrIter* Func_54c330(char* a0, int a1);       // 0x54c330 ctor
    char* ptr;                                     // +0x0
};

// std::vector<T>: first, last, end
class CPtrVec {
public:
    CPtrIter* Func_54c690(CPtrIter* p0); // 0x54c690 begin()
    CPtrIter* Func_54c6a0(CPtrIter* p0); // 0x54c6a0 end()
    void Func_54c6f0(unsigned int* out, void* dst, void* src); // 0x54c6f0 moves [src, last) down to dst, *out = dst (an erase)
    void Func_54c750();                                        // 0x54c750 last = first (a clear: the move of [last, last) is empty)
    void* first;                         // +0x0
    void* last;                          // +0x4
    void* end;                           // +0x8
};

#endif
