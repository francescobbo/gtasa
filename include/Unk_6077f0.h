#pragma once
// A std::vector<CVector> as the original keeps it (MSVC 2010: first, last, end, then the allocator
// at +0xc); the one instance is the shelter attractor's offsets (0xc9672c, filled by 0x60b1c0).
// Hand-written view of the instantiation; the length/bad_alloc throws are not ported.
#include "Vector.h"
struct CVectorAlloc_606 {
    CVector* Allocate(unsigned n);
}; // 0x6077f0
struct CVectorList_606 {
    unsigned CapacityFor(unsigned n);                             // 0x607650 the capacity a growth to n asks for
    CVector* UMove(CVector* first, CVector* last, CVector* dest); // 0x6092b0
    void Reserve(unsigned n);                                     // 0x609740
    void Grow(unsigned n);                                        // 0x609cc0 room for n more (capacity * 1.5 at least)
    void PushBack(CVector* v);                                    // 0x60a820
    CVector* first;                                               // +0x0
    CVector* last;                                                // +0x4
    CVector* end;                                                 // +0x8
    int alval;                                                    // +0xc
};
extern CVectorList_606 g_c9672c; // 0xc9672c
