#pragma once
#include <stddef.h>
#include "Pool.h"
struct CVector;
class CEntity;
class CPed;
// Base of the AI event classes (RTTI: CEvent).
// Layout seen in CEventInWater ctor @0x4b8c80. Field/method names are
// placeholders until verified against another source.
// Events are freed into a pool of 0x44-byte slots (pool pointer at 0xc018c4); see operator delete.
// 0x44 on 32-bit. On 64-bit CEventDamage and CEventKnockOffBike are 0x50 (clang's x86_64 layout), so the slot is that
// maximum there (tools/layout64.py checks it); every user takes the size from sizeof(CEventPoolSlot) (GamePool,
// include/PoolClasses.h).
struct CEventPoolSlot {
    char data[sizeof(void*) == 4 ? 0x44 : 0x50];
};
typedef char CEventPoolSlot_size_check[sizeof(CEventPoolSlot) == 0x44 || sizeof(void*) != 4 ? 1 : -1];
extern ObjectPool<CEventPoolSlot>* g_eventPool; // 0xc018c4

class CPedGroup;
class CEvent {
public:
#ifdef CEVENT_CTOR_OUT_OF_LINE
    CEvent(); // 0x4b3720: units whose original calls it instead of inlining it (e.g. 0x61efb0) define this macro
#else
    CEvent() : field_4(0), field_8(false) {}
#endif
    // Inline and empty: derived dtors end in a plain `mov [ecx],0x8a4584` (0x4b3c80), and its
    // out-of-line copy is 0x4b3770. vtable has 16 slots; only declared ones are needed to match.
#ifdef CEVENT_DTOR_OUT_OF_LINE
    virtual ~CEvent(); // 0x4b3770: units whose original calls it instead of inlining it define this macro
#else
    virtual ~CEvent() {}
#endif
    // Class-specific new/delete on the event pool. Defined out of line in the event unit (0x4bd3d0, 0x4bd3e0): that
    // unit's own functions inline them (every ??_G there, 0x4c0bb0), other units call them.
    static void operator delete(void* p); // 0x4bd3e0 the slot goes back to the event pool
    // Clones allocate from the same pool (`mov ecx,[0xc018c4]; call 0x4bd340`, e.g. 0x4c0460).
    static void* operator new(size_t size); // 0x4bd3d0 a slot of the event pool
    // Slots 1..15 in vtable order (0x8a4584). Vfunc<N> placeholders except these, named from
    // behaviour (all overrides in build/classes.tsv):
    //   1 GetEventType:      74 overrides, each returns a constant unique per class
    //   2 GetEventPriority:  a per-class constant that 11 compares
    //   4 Clone:             returns a new copy of the event
    //   11 TakesPriorityOver: this->GetEventPriority() >= other->GetEventPriority() (0x4b3370)
    // Signatures of the other slots come from the trivial overrides (ret imm = args, al = bool,
    // eax = int/pointer, fld = float).
    virtual int GetEventType() = 0;                                                                   // a per-class constant (unique small int per event class)
    virtual int GetEventPriority() = 0;                                                               // a per-class constant; compared by TakesPriorityOver (0x4b3370)
    virtual int GetLifeTime() = 0;                                                                    // compared with field_4 by IsValid (0x4b3780)
    virtual CEvent* Clone() = 0;                                                                      // returns a new event (CEventEditableResponse::Clone, declared there)
    virtual bool AffectsPed(void* p);                                                                 // 0x4b3740
    virtual bool AffectsPedGroup(CPedGroup* p);                                                            // 0x4b3750
    virtual bool IsCriminalEvent();                                                                   // 0x422060
    virtual void ReportCriminalEvent(CPed* p);                                                        // 0x422070
    virtual bool HasEditableResponse();                                                               // 0x440bb0
    virtual CEntity* GetSourceEntity();                                                                  // 0x440bc0
    virtual bool TakesPriorityOver(CEvent* other);                                                    // 0x4b3370
    virtual float GetLocalSoundLevel();                                                               // 0x422080
    virtual bool DoInformVehicleOccupants(CPed* p);                                                   // 0x422090
    virtual bool IsValid(CPed* p);                                                                     // 0x4b3780
    virtual bool CanBeInterruptedBySameEvent();                                                       // 0x4b3760
    int IsValidForPed(CPed* p);                                                                         // 0x4b8fa0 unreferenced; the same body as the IsValid overrides 0x4b8f60 / 0x4b8fe0

    int field_4;  // +0x4, zeroed in ctor
    bool field_8; // +0x8, zeroed in ctor (byte store)
};
