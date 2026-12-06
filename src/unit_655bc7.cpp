// Unit 0x655bc7–0x655c20: reconstructed game code.
#include <stddef.h> // intptr_t

#include "EventGroup.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "tasks/TaskSimpleClasses.h"

// 0x655c00
bool CTaskSimplePlayerOnFire::Func_655c00(CPed* ped) {
    ped->m_intelligence->GetEventGroup()->Add((CEvent*)(this->field_8), false);
    return true;
}
