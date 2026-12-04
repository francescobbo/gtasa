// units.txt row 0x4b25f0-0x4b261b: the effect system's ctor (CFxSystem, include/Fx.h); its sound
// entity member's inline ctor stores the CAEFireAudioEntity vtable.
#include "Fx.h"

extern const void* const gVtCAEFireAudioEntity_8a44e0[]; // 0x8a44e0 CAEFireAudioEntity vtable (RTTI)
// 0x4b25f0
CFxSystem::CFxSystem() {
    CFxSystemAudio& a = m_audio; // reference local: keeps the store order (matching-only)
    a.field_10 = 0;
    a.m_system = 0;
    a.m_vtable = gVtCAEFireAudioEntity_8a44e0;
    field_62_b5 = 0;
    m_bp = 0;
    m_sphere = 0;
}
