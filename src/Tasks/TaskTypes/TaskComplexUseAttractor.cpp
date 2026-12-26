// 0x654a20-0x654b65: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "PedAttractorManager.h"
#include "PedAttractor.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"
#include "Object.h"
#include <stdlib.h>

CPedAttractorManager* GetPedAttractorManager(); // 0x608cd0

// 0x654a20
CTaskComplexUseAttractor::CTaskComplexUseAttractor(CPedAttractor* a0) { m_attractor = (CPedAttractor*)(intptr_t)a0; }

// 0x654a40
int CTaskComplexUseAttractor::GetTaskType() { return 235; }

// done: ATM users gain 20..1020 of +0x756 (random), shelter users lose 10; the manager is told
// 0x654a60
CTask* CTaskComplexUseAttractor::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    int t = m_attractor->GetType();
    if (t == 0) {
        float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
        ped->m_nMoneyCount += (short)(int)(r * 50.0) * 20 + 20;
    } else if (t == 3) {
        if (ped->m_nMoneyCount > 10)
            ped->m_nMoneyCount -= 10;
        else
            ped->m_nMoneyCount = 0;
    }
    GetPedAttractorManager()->BroadcastDeparture(ped, m_attractor);
    return 0;
}

// the sub task asked to stop (not urgently) when the attractor's object has flag 0x400 at +0x140
// 0x654b20
CTask* CTaskComplexUseAttractor::ControlSubTask(CPed* ped) {
    if (m_attractor) {
        CEntity* e = m_attractor->m_Entity;
        if (e && (e->m_typeStatus & 7) == 4 && (((CObject*)e)->m_objectFlags & 0x400))
            m_pSubTask->MakeAbortable(ped, 0, 0);
    }
    return m_pSubTask;
}

// the deleting dtor (emitted with the vtable in this file)
// 0x65b610 target: ??_GCTaskComplexUseAttractor@@UAEPAXI@Z
