// units.txt row 0x4b25f0-0x4b261b: the effect system's ctor (CFxSystem, include/Fx.h); its sound
// entity member's inline ctor stores the CAEFireAudioEntity vtable.
#include "Fx.h"

// 0x4b25f0
CFxSystem::CFxSystem() {
    field_62_b5 = 0;
    m_bp = 0;
    m_sphere = 0;
}
