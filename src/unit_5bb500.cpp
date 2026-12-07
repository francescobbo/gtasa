// Unit 0x5bb500–0x5bb5d7: reconstructed game code.
#include "Object.h"
#include "Projectile.h"

extern float g_8a22e0;              // 0x8a22e0
extern float g_8b1ec4;              // 0x8b1ec4
extern float g_8b1f28;              // 0x8b1f28

// 0x5bb500 target: ??0CProjectile@@QAE@H@Z
CProjectile::CProjectile(int model) : CObject() {
    m_flags |= 0x80000000;
    m_mass = 1.0f;
    m_turnMass = 1.0f;
    m_airResistance = g_8b1f28;
    m_elasticity = g_8a22e0;
    m_buoyancyConstant = g_8b1ec4;
    CObject::SetIsStatic(0);
    m_physicalFlags |= 0x800000;
    CEntity::SetModelIndex(model);
    m_objectType = 5;
}

// 0x5bb5b0 target: ??_GCProjectile@@UAEPAXI@Z
CProjectile::~CProjectile() {}
