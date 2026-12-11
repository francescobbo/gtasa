#pragma once
#include "AEWeaponAudioEntity.h"

class CPed;

class CAEPedWeaponAudioEntity : public CAEWeaponAudioEntity { // vtable 0x8b6e98
public:
    void Service(); // 0x4f1d60

    void Terminate(); // 0x4f1d40

    // +0xa0 / +0xa4 are this class's: CAEGlobalWeaponAudioEntity keeps an entity pointer at +0xa0
    char m_bInitialised; // +0xa0
    CPed* m_ped;                // +0xa4 (set by 0x4f1d20)
    ~CAEPedWeaponAudioEntity(); // 0x5fa9e0 (the CPed ctor's unwind calls it; its body is the base's)
    CAEPedWeaponAudioEntity() {
        m_bInitialised = 0;
        m_ped = 0;
    } // inlined in the CPed ctor (after the base's)
    void Initialise(CPed* ped); // 0x4f1d20 (stores the ped, base init, sound bank request)
    void Func_4f1c70(int ev);   // 0x4f1c70 (0x91 goggles on, 0x92 ...)
};
typedef char CAEPedWeaponAudioEntity_size_check[sizeof(CAEPedWeaponAudioEntity) == 0xa8 || sizeof(void*) != 4 ? 1 : -1];
