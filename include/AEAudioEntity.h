#pragma once
#include "AESound.h"

class CEntity;

// Every entity owns the temporary CAESound at +0x8; its copy is handed to AESoundManager.
class CAEAudioEntity { // vtable 0x8a3170
public:
    CAEAudioEntity() {}                                    // inlined into every derived ctor (m_Sound's ctor clears its +8, i.e. +0x10)
    ~CAEAudioEntity() {}                                   // inlined into the derived dtors: destroys m_Sound (~CAESound, CAESound's dtor)
    void Func_449ee0();                                    // 0x449ee0 an out-of-line copy of the dtor body (vtable store, then ~CAESound)
    void Func_449f30();                                    // 0x449f30 a second identical copy
    void Func_4b1570();                                    // 0x4b1570 a third identical copy (vtable store at +0, jmp ~CAESound at +8)
    virtual void UpdateParameters(CAESound* a0, short a1); // 0x4e2100
    CEntity* m_Entity;                                     // +0x4 (0 in 0x4efed0); gta-reversed: CEntity* m_Entity{}
    CAESound m_Sound;                                      // +0x8 (0x74 bytes)
};
typedef char CAEAudioEntity_size_check[sizeof(CAEAudioEntity) == 0x7c || sizeof(void*) != 4 ? 1 : -1];
