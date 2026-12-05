#pragma once
// names from gta-reversed (CAccident)
class CPed;

// 8 bytes (ctor 0x515960 clears it, empty dtor 0x515970): a ped the medics may treat.
struct CAccident {
    CAccident() {
        m_pPed = 0;
        m_bIsTreated = 0;
        m_bIsRevived = 0;
    }
    ~CAccident() {}
    CPed* m_pPed;              // +0x0 the ped (its +0x40 / +0x46c flags are read)
    unsigned char m_bIsTreated; // +0x4 set by the medic task (0x681490)
    unsigned char m_bIsRevived; // +0x5 set when revived (0x67fb40)
};
typedef char CAccident_size_check[sizeof(CAccident) == 0x8 || sizeof(void*) != 4 ? 1 : -1];
