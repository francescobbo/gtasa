// Boundary: unproven: one function of placeholder class CTask_655c00 (0x655c00): it posts an event to the ped's event group, so named by content.
// Unit 0x655bc7–0x655c20: reconstructed game code.
#include <stddef.h> // intptr_t

#include "EventGroup.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskPlaceholders.h"

// 0x655c00
bool CTask_655c00::Func_655c00(CPed* ped) {
    ped->m_intelligence->GetEventGroup()->Add(field_8, false);
    return true;
}
