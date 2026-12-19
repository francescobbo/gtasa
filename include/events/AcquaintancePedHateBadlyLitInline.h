#pragma once
// CEventAcquaintancePedHateBadlyLit constructor body: the original inlines it at 0x623150 and keeps
// the out-of-line copy 0x61b440 for CloneEditable (0x61b4d0). MSVC's cost model rejects the inline
// at 0x623150 for this call site, so the unit that needs the inline asks for it explicitly.
#include "events/EventClasses.h"
#include "Ped.h"
#include "Timer.h"
#ifdef CEVENT_BADLYLIT_CTOR_FORCEINLINE
__forceinline
#else
inline
#endif
CEventAcquaintancePedHateBadlyLit::CEventAcquaintancePedHateBadlyLit(CPed* ped, int time, CVector* pos)
    : CEventAcquaintancePed(ped) {
    m_startTimeInMs = time;
    m_point = *pos;
    if (time == -1) {
        m_startTimeInMs = gTimeMs;
        m_point = ped->m_matrix ? ped->m_matrix->pos : *ped->m_placement.GetPos();
    }
}
