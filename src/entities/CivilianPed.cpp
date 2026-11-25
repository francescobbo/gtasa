// units.txt row 0x5f9b50-0x5f9c37: CCivilianPed (RTTI, vtable 0x8b6c8c).
#include "Placeable.h"
#include "Weapon.h"

class CCivilianPed : public CPed { // vtable 0x8b6c8c
public:
    CCivilianPed(int pedType, int model);
    virtual ~CCivilianPed() {}
    virtual void Vfunc10();
};
struct CWeapon_5f9 { void Func_770c00(CPed* owner); }; // 0x770c00

// 0x5f9b50
CCivilianPed::CCivilianPed(int pedType, int model) : CPed(pedType) {
    CPed::SetModelIndex(model);
    m_speechAudio.Initialise(this);
}

// slot 10: CPed's (0x605200), then the current weapon's update unless the ped was created by the
// script (3), is flagged (bit 6 of +0x1c) or is in state 0x37
// 0x5f9bc0
void CCivilianPed::Vfunc10() {
    if (m_createdBy == 3)
        return;
    CPed::Vfunc10();
    if (!(m_flags >> 6 & 1) && m_pedState != 0x37)
        ((CWeapon_5f9*)&m_weapons[m_currentWeaponSlot])->Func_770c00(this);
}

// 0x5f9c10 target: ??_GCCivilianPed@@UAEPAXI@Z
