// units.txt row 0x5fa300-0x5fa438: CEmergencyPed (RTTI, vtable 0x8b6de4).
#include "EmergencyPed.h"
#include "Weapon.h"
#include "AEAudioEntity.h"

// 0x5fa300
CEmergencyPed::CEmergencyPed(int pedType, int model) : CPed(pedType) {
    CPed::SetModelIndex(model);
    m_speechAudio.Initialise(this);
}

// 0x5fa390 target: ??_GCEmergencyPed@@UAEPAXI@Z

// 0x5fa3c0
void CEmergencyPed::ProcessControl() {
    CPed::ProcessControl();
    if (m_flagBits.bit6)
        return;
    if (m_pedState == 0x37)
        return;
    m_weapons[m_currentWeaponSlot].Update(0);
    if (m_pedState == 0x36)
        return;
    m_weapons[m_currentWeaponSlot].Update(0);
    switch (m_pedType) {
        case 0x12:
            return;
        case 0x13:
            IsPedInControl();
            return;
    }
}
