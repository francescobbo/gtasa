// 0x66b860-0x66b9cd: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"
#include "Vehicle.h"
#include "AnimAssoc.h"
#include "LineUp.h"
#include "AnimBlendAssoc.h"
#include "CarEnterExit.h"
#include "PedPlacement.h"
#include "Crime.h"
#include "DataGlobals.h"


#pragma inline_depth(0)
// the ped intelligence's task manager (+0x4) as used here (placeholder; unit_6ac4b8.cpp)
void* EventNew(int size);               // 0x4bd3d0 CEvent operator new (event pool)

// emits the out-of-line copy of CTaskSimpleCarShuffle::CTaskSimpleCarShuffle for 0x66b860 (the header inline; some callers inline it)
CTask* Emit_CTaskSimpleCarShuffle_ctor(CVehicle* a0, int a1, CLineUp* a2) {
    return new CTaskSimpleCarShuffle(a0, a1, a2);
}
#pragma inline_depth()


// 0x66b860 target: ??0CTaskSimpleCarShuffle@@QAE@PAVCVehicle@@HPAVCLineUp@@@Z

// 0x66b8d0
int CTaskSimpleCarShuffle::GetTaskType() { return 808; }

// 0x66b8e0
CTaskSimpleCarShuffle::~CTaskSimpleCarShuffle() {
    if (m_Car)
        m_Car->CleanUpOldReference((CEntity**)&m_Car);
    if (m_Anim)
        m_Anim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
}

// 0x66b950
bool CTaskSimpleCarShuffle::MakeAbortable(CPed* p0, int a1, CEvent* p2) {
    if (a1 == 2) {
        if (m_Anim) {
            m_Anim->blendDelta = -1000.0f;
        }
        return true;
    }
    return false;
}

// 0x66b980
bool CTaskSimpleCarShuffle::SetPedPosition(void* p) {
    CPed* ped = (CPed*)p;
    CAnimAssoc* assoc = m_Anim; // CAnimAssoc: the same object under another declaration (AnimAssoc.h)
    if (ped->m_nPedFlags & 0x100) {
        // negated form: the original branches on ah&0x41 == 0 (ordered >), NaN falls through
        if (!assoc || !((double)assoc->blendAmount > 0.8999999761581421)) {
            ped->SetPositionInVehicle();
            return true;
        }
    }
    m_LineUpUtility->ProcessPed(ped, m_Car, assoc);
    return true;
}

// 0x6742c0
bool CTaskSimpleCarShuffle::ProcessPed(CPed* ped) {
    if (m_IsFinished)
        return true;
    if (!m_Car)
        return true;
    if (!m_Anim)
        StartAnim_670e00(ped);
    return false;
}
