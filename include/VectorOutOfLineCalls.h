#pragma once
// Receivers named for the std::vector member they call (push_back, erase: the real names; the argument is a pointer to the element, as the by-reference parameter is passed). Real std::vector calls were tried: this compiler then inlines them (0x609ac0 84.3% -> 9.6%, 0x60ace0 65.0% -> 19.7%, 0x60a8b0 94.7% lower under inline_depth(0)).
// std::vector members the original calls OUT OF LINE (MSVC 2010, iterator debugging off); this compiler inlines
// them into the callers when they are called as members. The call sites cast the vector to one of these
// receivers: the declaration's address comment names the instantiation the `target:` line of Entity/Ped/PedAttractor.cpp
// emits. The names say what the receiver stands for (the element type), not a game class.
#include <vector>
#include "Vector.h"
#include "PedGroup.h"
class CPed;
class CPedAttractor;

struct PedPtrVectorCalls {
    void push_back(CPed** v); // 0x6090e0 std::vector<CPed*>::push_back
};
struct PedAttractorPtrVectorCalls {
    void push_back(CPedAttractor** v); // 0x6091c0 std::vector<CPedAttractor*>::push_back
};
struct PedTaskPairVectorCalls {
    void push_back(CPedTaskPair* v);                                                             // 0x60a770 std::vector<CPedTaskPair>::push_back
    std::vector<CPedTaskPair>::iterator erase(std::vector<CPedTaskPair>::const_iterator where); // 0x6095d0 std::vector<CPedTaskPair>::erase
};
// a std::vector<CVector> whose push_back is the out-of-line one (same layout as the base: no members added)
struct Vec3Vector : std::vector<CVector> {
    void push_back(CVector* v); // 0x60a820 std::vector<CVector>::push_back
};
