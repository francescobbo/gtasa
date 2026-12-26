// Boundary: proof: the CProjectile RTTI row and its vtable (build/classes.tsv, objmap high confidence).
// Unit 0x5bb500–0x5bb5d7: reconstructed game code.
#include "Object.h"
#include "Projectile.h"


// 0x5bb500 target: ??0CProjectile@@QAE@H@Z
CProjectile::CProjectile(int model) : CObject() {
    m_flags |= 0x80000000;
    m_mass = 1.0f;
    m_turnMass = 1.0f;
    m_airResistance = 0.99999f;
    m_elasticity = 0.75f;
    m_buoyancyConstant = 0.00080000004f;
    CObject::SetIsStatic(0);
    m_physicalFlags |= 0x800000;
    CEntity::SetModelIndex(model);
    m_objectType = 5;
}

// 0x5bb5b0 target: ??_GCProjectile@@UAEPAXI@Z
CProjectile::~CProjectile() {}
