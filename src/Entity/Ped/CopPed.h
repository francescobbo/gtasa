#pragma once
#include "Ped.h"

class CCopPed : public CPed { // vtable 0x8b6d04
public:
    CCopPed(int copType); // 0x5f9c50
    virtual ~CCopPed();
    virtual void ProcessControl();
    void ClearCriminalsToKill();                       // 0x5fa030 (gta-reversed, by behaviour)
    void SetPartner(CCopPed* partner);       // 0x5f9e50 (gta-reversed, by behaviour)
    int AddCriminalToKill(CPed* ped);               // 0x5f9e80 (gta-reversed, by behaviour)
    void RemoveCriminalToKill(CPed* unused, int slot); // 0x5fa000 (gta-reversed, by behaviour)
    unsigned char m_bDontPursuit; // +0x79c
    unsigned char field_79d;     // +0x79d unknown cop flag
    char pad_79e[2];
    int m_nCopTypeOrModelID;      // +0x7a0
    int field_7a4;               // +0x7a4 unknown
    CCopPed* m_pCopPartner;      // +0x7a8 registered reference
    CPed* m_apCriminals[5];      // +0x7ac registered criminal references
    char m_isTheDriver;          // +0x7c0 driver/passenger role
    char pad_7c1[3];

    void SetIAmDriver(char a0); // 0x6b8790 sets the driver role
    char GetDriverRole(); // 0x6b87a0 returns +0x7c0 (name inferred)
    CCopPed* GetPartner(); // 0x6b87b0 returns +0x7a8 (name inferred)
    CPed* GetCriminalToKill(int a0); // 0x6b87c0 reads a criminal reference
};

typedef char CCopPed_size_check[sizeof(CCopPed) == 0x7c4 || sizeof(void*) != 4 ? 1 : -1];
