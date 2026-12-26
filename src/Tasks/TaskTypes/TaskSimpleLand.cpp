// 0x6a4600-0x6a4714: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "Ped.h"
#include "tasks/TaskPlaceholders.h"
#include "tasks/TaskSimpleClasses.h"

#pragma inline_depth(0)
// emits the out-of-line copy of CTaskSimpleLand's inline ctor for 0x6a4600
CTask* Emit_CTaskSimpleLand_ctor(int id) { return new CTaskSimpleLand(id); }
#pragma inline_depth()

// 0x6a4600 target: ??0CTaskSimpleLand@@QAE@H@Z

// 0x6a4640
int CTaskSimpleLand::GetTaskType() { return 242; }

// 0x6a4650
CTaskSimpleLand::~CTaskSimpleLand() {
    if (m_pAnim) {
        m_pAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
    }
}

// an urgent abort (2): the land anim blends out fast (-1000), flag 4 (+0x2e), its callbacks are removed;
// the ped's flag 0x400 (+0x46c) is cleared
// 0x6a46b0
bool CTaskSimpleLand::MakeAbortable(CPed* ped, int priority, CEvent* event) {
    if (priority == 2) {
        if (m_pAnim) {
            m_pAnim->blendDelta = -1000.0f;
            m_pAnim->flags |= 4;
            m_pAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
            m_pAnim->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
            m_pAnim = 0;
        }
        ped->m_nPedFlags &= ~0x400u;
        return true;
    }
    return false;
}

// 0x6a9010 target: ??_GCTaskSimpleLand@@UAEPAXI@Z
