// Ped-owned weapon sounds; RTTI and the +0xa0/+0xa4 layout identify the subclass.
#include "AEAudioEntity.h"
#include "Ped.h"
#include "Vehicle.h"
#include "Weapon.h"
#include "PedIntelligence.h"
// 0x4f1c70
void CAEPedWeaponAudioEntity::Func_4f1c70(int ev) {
    if (!m_bInitialised)
        return;
    CPed* ped = m_ped;
    if (!ped)
        return;
    CWeapon* w = &ped->m_weapons[ped->m_currentWeaponSlot];
    if (!w)
        return;
    switch (ev) {
        case 0x91:
        case 0x96:
        case 0x97:
            Func_510610(w->type, (CEntity*)m_ped, ev);
            return;
        case 0x9c:
            ReportStealthKill(w->type, (CEntity*)m_ped, ev);
            return;
        case 0x92:
        case 0x93:
            Func_50ebf0(w->type, (CEntity*)m_ped, ev);
            return;
        case 0x99:
        case 0x9a:
        case 0x9b:
            ReportChainsawEvent((CEntity*)m_ped, ev);
            return;
    }
}

// 0x4f1d20
void CAEPedWeaponAudioEntity::Initialise(CPed* ped) {
    char* b = (char*)this;
    (*(void**)&this->m_ped) = ped;
    CAEWeaponAudioEntity::Initialise();
    b[0xa0] = 1;
}

// 0x4f1d40
void CAEPedWeaponAudioEntity::Terminate() {
    m_bInitialised = 0;
    m_ped = 0;
    CAEWeaponAudioEntity::Terminate();
}

// 0x4f1d60
void CAEPedWeaponAudioEntity::Service() {
    if (m_ped && !(m_ped->m_nPedFlags & 0x100) && !((CPedIntelligence*)m_ped->m_intelligence)->GetTaskSwim()) {
        CPed* ped = m_ped; // reloaded after the call, as the original does
        int* w = (int*)((char*)ped + 0x5a0 + ped->m_currentWeaponSlot * 0x1c);
        if (w && *w == 0x25) {
            PlayFlameThrowerIdleGasLoop((CPed*)ped);
            return;
        }
    }
    StopFlameThrowerIdleGasLoop();
}

// dead getter next to Service (`mov ax,[ecx]; ret`); class and signature unknown
// 0x4f1dc0
short __fastcall Func_4f1dc0(void* self) { return *(short*)self; }
