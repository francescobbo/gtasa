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
    if (GetWasPostponed() || m_pedState == 0x37) // dead
        return;

    GetActiveWeapon().Update(0);
    if (m_pedState != 0x36) { // dying
        // The original reloads the active slot after the first Update.
        GetActiveWeapon().Update(0);
        switch (m_pedType) { // Preserve the original's redundant medic check.
            case 0x12: // medic
                return;
            case 0x13: // fireman
                CPed::IsPedInControl();
                return;
        }
    }
}
