#include "BaseModelInfo.h"
// Boundary: unproven: CBaseModelInfo::SetBit5 (0x542200) is the only method of CBaseModelInfo in this run; the
// class's other methods are in the Models/BaseModelInfo.cpp object (their own address run).

// 0x542200
void CBaseModelInfo::SetBit5(int a0) {
    if (a0) {
        m_nFlags |= 32;
        return;
    }
    m_nFlags &= 65503;
}
