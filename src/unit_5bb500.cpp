// Unit 0x5bb500–0x5bb5d7: reconstructed game code.
#include "Object.h"

extern void* gDraftVtable_8b1ecc[]; // 0x8b1ecc
extern float g_8a22e0;              // 0x8a22e0
extern float g_8b1ec4;              // 0x8b1ec4
extern float g_8b1f28;              // 0x8b1f28

class CProjectile : public CObject {
public:
    CProjectile(int model); // 0x5bb500
};

// 0x5bb500 target: ??0CProjectile@@QAE@H@Z
CProjectile::CProjectile(int model) : CObject() {
    m_flags |= 0x80000000;
    m_mass = 1.0f;
    m_turnMass = 1.0f;
    m_airResistance = g_8b1f28;
    *(void**)this = gDraftVtable_8b1ecc;
    m_elasticity = g_8a22e0;
    *(float*)&m_buoyancyConstant = g_8b1ec4;
    CObject::SetIsStatic(0);
    m_physicalFlags |= 0x800000;
    CEntity::SetModelIndex(model);
    m_objectType = 5;
}

class CVtBulkCall_5b6510 {
public:
    void Call(); // 0x5b6510
};
extern void* gDraftVtable_8b1ecc[]; // 0x8b1ecc
void VtBulkCall_5b9120(int);        // 0x5b9120

// Field offsets follow the original object layout.
class CVtBulkView_5bb500 {
public:
    unsigned int* Func_5bb5b0(unsigned char param_2);
};

// 0x5bb5b0
unsigned int* CVtBulkView_5bb500::Func_5bb5b0(unsigned char param_2) {
    unsigned int* param_1 = (unsigned int*)this;
    *param_1 = (uintptr_t)gDraftVtable_8b1ecc;
    ((CVtBulkCall_5b6510*)(param_1))->Call();
    if ((param_2 & 1) != 0) {
        VtBulkCall_5b9120((int)((intptr_t)param_1));
    }
    return param_1;
}
