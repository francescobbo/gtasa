#pragma once
class CEntity;

// The candidate list is grouped by entity. Continuation records carry a null entity;
// the triangle index is complemented for a test in the reverse direction.
struct CSphereSweepCandidate {
    enum Type { End = 0,
                Triangle = 1,
                Sphere = 2,
                Box = 3 };
    unsigned char type;      // +0
    CEntity* entity;         // +4
    unsigned short triangle; // +8
    unsigned short sphere;   // +0xa
    unsigned short box;      // +0xc
};
typedef char CSphereSweepCandidate_size_check[sizeof(CSphereSweepCandidate) == 0x10 || sizeof(void*) != 4 ? 1 : -1];
