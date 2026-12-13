// units.txt row 0x5f9b50-0x5f9c37: CCivilianPed (RTTI, vtable 0x8b6c8c).
#include "CivilianPed.h"
#include "Weapon.h"


// 0x5f9b50
CCivilianPed::CCivilianPed(int pedType, int model) : CPed(pedType) {
    CPed::SetModelIndex(model);
    m_speechAudio.Initialise(this);
}

// slot 10: CPed's (0x605200), then the current weapon's update unless the ped was created by the
// script (3), is flagged (bit 6 of +0x1c) or is in state 0x37
// 0x5f9bc0
void CCivilianPed::ProcessControl() {
    if (m_createdBy == 3)
        return;
    CPed::ProcessControl();
    bool postponed = m_flagBits.bit6;
    if (!postponed && m_pedState != 0x37)
        (&m_weapons[m_currentWeaponSlot])->Update(this);
}

// 0x5f9c10 target: ??_GCCivilianPed@@UAEPAXI@Z
