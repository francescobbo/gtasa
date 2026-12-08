// MSVC 2010's out-of-line std::vector members (library code, not decompiled): the game calls them through the
// receivers of include/VectorOutOfLineCalls.h, the vector cast to the receiver. Here they are the members of the
// vector the receiver stands for (libc++'s std::vector: the port's game objects hold those).
#include "VectorOutOfLineCalls.h"

// 0x6090e0 std::vector<CPed*>::push_back
void PedPtrVectorCalls::push_back(CPed** v) { reinterpret_cast<std::vector<CPed*>*>(this)->push_back(*v); }

// 0x6091c0 std::vector<CPedAttractor*>::push_back
void PedAttractorPtrVectorCalls::push_back(CPedAttractor** v) {
    reinterpret_cast<std::vector<CPedAttractor*>*>(this)->push_back(*v);
}

// 0x60a770 std::vector<CPedTaskPair>::push_back
void PedTaskPairVectorCalls::push_back(CPedTaskPair* v) {
    reinterpret_cast<std::vector<CPedTaskPair>*>(this)->push_back(*v);
}

// 0x6095d0 std::vector<CPedTaskPair>::erase
std::vector<CPedTaskPair>::iterator PedTaskPairVectorCalls::erase(std::vector<CPedTaskPair>::const_iterator where) {
    return reinterpret_cast<std::vector<CPedTaskPair>*>(this)->erase(where);
}

// 0x60a820 std::vector<CVector>::push_back
void Vec3Vector::push_back(CVector* v) { std::vector<CVector>::push_back(*v); }
