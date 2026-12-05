#pragma once
// std::vector members the original calls OUT OF LINE (MSVC 2010, iterator debugging off); this compiler inlines
// them into the callers when they are called as members. The call sites cast the vector to one of these
// receivers: the declaration's address comment names the instantiation the `target:` line of unit_606350.cpp
// emits. The names say what the receiver stands for (the element type), not a game class.
#include <vector>
#include "Vector.h"
#include "PedGroup.h"
class CPed;
class CPedAttractor;

struct PedPtrVectorCalls {
    void PushBack(CPed** v); // 0x6090e0 std::vector<CPed*>::push_back
};
struct PedAttractorPtrVectorCalls {
    void PushBack(CPedAttractor** v); // 0x6091c0 std::vector<CPedAttractor*>::push_back
};
struct PedTaskPairVectorCalls {
    void PushBack(CPedTaskPair* v);                                                             // 0x60a770 std::vector<CPedTaskPair>::push_back
    std::vector<CPedTaskPair>::iterator Erase(std::vector<CPedTaskPair>::const_iterator where); // 0x6095d0 std::vector<CPedTaskPair>::erase
};
// a std::vector<CVector> whose push_back is the out-of-line one (same layout as the base: no members added)
struct Vec3Vector : std::vector<CVector> {
    void PushBack(CVector* v); // 0x60a820 std::vector<CVector>::push_back
};
