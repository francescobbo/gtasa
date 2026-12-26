// 0x655416-0x655680: trivial virtual overrides.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "ScriptedEffectPairs.h"

// 0x6555d0
CTaskComplexUsePairedAttractor::CTaskComplexUsePairedAttractor(CPedAttractor* a0) {
    m_Attractor = a0;
    m_Partner = 0;
    we_lead = 0;
    field_18 = 0;
    slot_index = 0;
    field_20 = 0;
}

// 0x655600
int CTaskComplexUsePairedAttractor::GetTaskType() { return 246; }

// 0x655620
void CTaskComplexUsePairedAttractor::SetPartnership(CPed* ref, char b, const CScriptedEffectPair* c) {
    m_Partner = ref;
    ref->RegisterReference((CEntity**)&m_Partner);
    we_lead = b;
    field_18 = c;
}

// 0x655650
void CTaskComplexUsePairedAttractor::ClearPartnership() {
    if (m_Partner) {
        m_Partner->CleanUpOldReference((CEntity**)&m_Partner);
        m_Partner = 0;
    }
    // Keep retail's byte-then-dword store order.
    we_lead = 0;
    field_18 = 0;
}

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x65bbe0 target: ??_GCTaskComplexUsePairedAttractor@@UAEPAXI@Z
