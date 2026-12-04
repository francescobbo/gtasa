// Ped-owned weapon sounds; RTTI and the +0xa0/+0xa4 layout identify the subclass.
#include "AEAudioEntity.h"
#include "Ped.h"
#include "Vehicle.h"
#include "Weapon.h"
#include "Intel.h"
// 0x4f1c70
void CAEPedWeaponAudioEntity::Func_4f1c70(int ev) {
    if (!m_bInitialised || !m_ped)
        return;
    CWeapon* w = &m_ped->m_weapons[m_ped->m_currentWeaponSlot];
    if (!w)
        return;
    switch (ev) {
    case 0x91: case 0x96: case 0x97:
        Func_510610(w->type, (CEntity*)m_ped, ev);
        return;
    case 0x92: case 0x93:
        Func_50ebf0(w->type, (CEntity*)m_ped, ev);
        return;
    case 0x99: case 0x9a: case 0x9b:
        ReportChainsawEvent((CEntity*)m_ped, ev);
        return;
    case 0x9c:
        ReportStealthKill(w->type, (CEntity*)m_ped, ev);
        return;
    }
}

// 0x4f1d20
void CAEPedWeaponAudioEntity::Initialise(CPed* ped) {
    char* b = (char*)this;
    (*(void **)&this->m_ped) = ped;
    CAEWeaponAudioEntity::Initialise();
    b[0xa0] = 1;
}

// 0x4f1d40
void CAEPedWeaponAudioEntity::Terminate() { m_bInitialised = 0; m_ped = 0; CAEWeaponAudioEntity::Terminate(); }

// 0x4f1d60
void CAEPedWeaponAudioEntity::Service() {
    char* b = (char*)this;
    CPed* ped = (CPed*)((*(char **)&this->m_ped));
    if (((char*)ped) && !(ped->field_46c & 0x100) && !((CIntel*)ped->m_intelligence)->GetTaskSwim()) {
        int* w = (int*)(((char*)ped) + 0x5a0 + ped->m_currentWeaponSlot * 0x1c);
        if (w && *w == 0x25) {
            ((CAEWeaponAudioEntity*)this)->PlayFlameThrowerIdleGasLoop((CPed*)((char*)ped));
            return;
        }
    }
    ((CAEWeaponAudioEntity*)this)->StopFlameThrowerIdleGasLoop();
}
