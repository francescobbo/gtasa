// Boundary: unproven: objmap low confidence (0x422340-0x4224e0 object); CAtomicModelInfo flag test. Named by content: src/Models/AtomicModelInfo.cpp is another object.

#include "Pool.h"
#include "Placeable.h"
#include <string.h>
#include <stdlib.h>
#include "BaseModelInfo.h"

// 0x4224b0
int CAtomicModelInfo::Func_4224b0() {
    if ((m_nFlags & 30720) != 2048 && (m_nFlags & 30720) != 4096) {
        return 0;
    }
    return 1;
}
