// units.txt row 0x4b1530-0x4b155f: FxPrim_c (RTTI), the prim instance base (include/Fx.h).
#include "Fx.h"

// 0x4b1530
FxPrim_c::FxPrim_c() {
    m_bp = 0;
    m_system = 0;
    m_enabled = 1;
}

// 0x4b1550
FxPrim_c::~FxPrim_c() {
    m_bp = 0;
    m_system = 0;
}
