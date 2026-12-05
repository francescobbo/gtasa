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
struct CEventPoolSlot {
    char data[0x44];
};
extern ObjectPool<CEventPoolSlot>* g_eventPool; // 0xc018c4

class CEvent {
public:
#ifdef CEVENT_CTOR_OUT_OF_LINE
    CEvent(); // 0x4b3720: units whose original calls it instead of inlining it (e.g. 0x61efb0) define this macro
#else
    CEvent() : field_4(0), field_8(false) {}
#endif
    // Inline and empty: derived dtors end in a plain `mov [ecx],0x8a4584` (0x4b3c80), and its
    // out-of-line copy is 0x4b3770. vtable has 16 slots; only declared ones are needed to match.
    virtual ~CEvent() {}
    // Class-specific delete into the event pool, inlined into every ??_G (0x4c0bb0).
    static void operator delete(void* p) { g_eventPool->Delete((CEventPoolSlot*)p); }
    // Clones allocate from the same pool (`mov ecx,[0xc018c4]; call 0x4bd340`, e.g. 0x4c0460).
    static void* operator new(size_t size) { return g_eventPool->New(); }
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
    virtual CEvent* Clone() = 0;                                                                      // returns a new event (CEventEditableResponse 0x4220a0)
    virtual bool AffectsPed(void* p);                                                                 // 0x4b3740
    virtual bool AffectsPedGroup(void* p);                                                            // 0x4b3750
    virtual bool IsCriminalEvent();                                                                   // 0x422060
    virtual void ReportCriminalEvent(void* p);                                                        // 0x422070
    virtual bool HasEditableResponse();                                                               // 0x440bb0
    virtual void* GetSourceEntity();                                                                  // 0x440bc0
    virtual bool TakesPriorityOver(CEvent* other);                                                    // 0x4b3370
    virtual float GetLocalSoundLevel();                                                               // 0x422080
    virtual bool DoInformVehicleOccupants(void* p);                                                   // 0x422090
    virtual bool IsValid(void* p);                                                                     // 0x4b3780
    virtual bool CanBeInterruptedBySameEvent();                                                       // 0x4b3760
    void CEventCtor_4b3720();                                                                         // 0x4b3720 CEvent ctor (out-of-line copy)  (from unit_623985.cpp)
    void CEventDtor_4b3770();                                                                         // 0x4b3770 CEvent dtor  (from unit_623985.cpp)
    void Ctor_4b5070(int a, int b, int c, int d, int e, int f, int g);                                // 0x4b5070  (from unit_623985.cpp)
    void Dtor_4b5190();                                                                               // 0x4b5190  (from unit_623985.cpp)
    void Ctor_4b6320(char* a, char* veh, int c);                                                      // 0x4b6320  (from unit_623985.cpp)
    void Dtor_4b63f0();                                                                               // 0x4b63f0  (from unit_623985.cpp)
    void Ctor_4b85a0();                                                                               // 0x4b85a0  (from unit_623985.cpp)
    void Dtor_4b85f0();                                                                               // 0x4b85f0  (from unit_623985.cpp)
    void Ctor_4b9b80(char* ped);                                                                      // 0x4b9b80  (from unit_623985.cpp)
    void Dtor_4b9c00();                                                                               // 0x4b9c00  (from unit_623985.cpp)
    void* Func_4b6660(CPed* ped);                                                                     // 0x4b6660 CEventSexyPed ctor  (from unit_62d160.cpp)
    void Func_4b6710();                                                                               // 0x4b6710 dtor  (from unit_62d160.cpp)
    void* Func_4b7090(CPed* ped);                                                                     // 0x4b7090 CEventAcquaintancePed ctor  (from unit_62d160.cpp)
    void Func_4b7100();                                                                               // 0x4b7100 dtor  (from unit_62d160.cpp)
    void Func_4b9060(CPed* ped, CEntity* veh);                                                        // 0x4b9060 CEventCopCarBeingStolen  (from unit_667c00.cpp)
    void Func_4b9110();                                                                               // 0x4b9110 its dtor  (from unit_667c00.cpp)
    void Func_4b9600(CEntity* veh);                                                                   // 0x4b9600 CEventCarUpsideDown  (from unit_667c00.cpp)
    void Func_4b9690();                                                                               // 0x4b9690 its dtor  (from unit_667c00.cpp)
    void* Func_686230(CPed* ped, int a);                                                              // 0x686230  (from TaskComplexGangFollower.cpp)
    void Func_6862b0();                                                                               // 0x6862b0  (from TaskComplexGangFollower.cpp)
    bool Func_4b33e0();                                                                               // 0x4b33e0  (from unit_664260.cpp)
    int Func_4b8fa0(void* p);                                                                         // 0x4b8fa0 unreferenced; the same body as the IsValid overrides 0x4b8f60 / 0x4b8fe0
    void* Func_4b4070(short piece, float imp, CEntity* e, CVector* n, CVector* p, int a, short b);    // 0x4b4070 CEventVehicleCollision  (from unit_61bb76.cpp)
    void Func_4b4150();                                                                               // 0x4b4150  (from unit_61bb76.cpp)
    void* Func_4b4500(unsigned short piece, float imp, CEntity* e, CVector* n, CVector* p, int mode); // 0x4b4500 CEventObjectCollision  (from unit_61bb76.cpp)
    void Func_4b45d0();                                                                               // 0x4b45d0  (from unit_61bb76.cpp)
    void* Func_4b4700(short piece, float imp, CEntity* e, CVector* n, CVector* p, short mode);        // 0x4b4700 CEventBuildingCollision  (from unit_61bb76.cpp)
    void Func_4b47e0();                                                                               // 0x4b47e0  (from unit_61bb76.cpp)
    void Func_5faa00();                                                                               // 0x5faa00  (from unit_61bb76.cpp)
    void* Func_5fc2f0(CEntity* e, float level, int time, CVector* pos);                               // 0x5fc2f0 CEventSoundQuiet  (from unit_61bb76.cpp)

    int field_4;  // +0x4, zeroed in ctor
    bool field_8; // +0x8, zeroed in ctor (byte store)
};
