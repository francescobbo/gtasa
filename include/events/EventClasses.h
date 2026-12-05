#pragma once
#include <stddef.h>
#include "EventEditableResponse.h"
#include "Entity.h"
#include "Vector.h"
#include "DamageCalc.h"
class CVehicle;
class CPed;
class CEntity;
// Event classes derived from CEvent / CEventEditableResponse (RTTI names; vtable addresses in comments).
// One declaration per class, unified from the per-unit declarations of the bulk lifters
// (tools/lowhang). Members are only what matched code proves; slot names: see the base headers.
class CTask;
// Three floats copied as a unit (ctor arguments by reference); placeholder name.
struct Vec3 {
    float x, y, z;
};

class CEventAcquaintancePed : public CEventEditableResponse { // vtable 0x8a4d34
public:
    CEventAcquaintancePed(CPed* ped); // 0x4b7090
    ~CEventAcquaintancePed();
    // the original builds it in a stack buffer and calls ctor and dtor out of line (unit_61bb76.cpp)
    void* Func_4b7090(CPed* ped);
    void Func_4b7100();
    bool AffectsPed(void* ped);            // 0x4b72b0
    bool AffectsPedGroup(void* group);     // 0x4b71e0
    bool TakesPriorityOver(CEvent* other); // 0x4b7160
    int GetLifeTime();
    void* GetSourceEntity();
    bool CanBeInterruptedBySameEvent();
    CPed* field_14; // +0x14
};

class CEventAcquaintancePedDislike : public CEventAcquaintancePed { // vtable 0x8b77cc
public:
    CEventAcquaintancePedDislike(CPed* ped) : CEventAcquaintancePed(ped) {}
    static void* operator new(size_t size); // 0x4bd3d0 the event pool
    static void operator delete(void* p);   // 0x4bd3e0 (out of line here)
    ~CEventAcquaintancePedDislike() {}
    int GetEventType();
    int GetEventPriority();
    CEvent* CloneEditable();
};

class CEventAcquaintancePedHate : public CEventAcquaintancePed { // vtable 0x8a2194
public:
    CEventAcquaintancePedHate(CPed* ped) : CEventAcquaintancePed(ped) {} // inlined: the base ctor, then the vtable store (0x43c1f0)
    ~CEventAcquaintancePedHate() {}                                             // inlined: vtable store, then the base dtor (out-of-line copy 0x422110)
    static void* operator new(size_t size);                                     // 0x4bd3d0 the event pool
    static void operator delete(void* p);                                       // 0x4bd3e0 (out of line here)
    CEvent* CloneEditable();                                                    // 0x422130
    int GetEventType();
    int GetEventPriority();
};

class CEventAcquaintancePedHateBadlyLit : public CEventAcquaintancePed { // vtable 0x8b7814
public:
    CEventAcquaintancePedHateBadlyLit(CPed* ped, int time, CVector* pos); // 0x61b440
    static void* operator new(size_t size);                                      // 0x4bd3d0 the event pool
    static void operator delete(void* p);                                        // 0x4bd3e0
    CEvent* CloneEditable();                                                     // 0x61b4d0
    ~CEventAcquaintancePedHateBadlyLit();                                        // 0x61b4b0
    int GetEventType();
    int GetEventPriority();
    bool CanBeInterruptedBySameEvent();
    bool AffectsPed(void* ped); // 0x4b7310
    int field_18;               // +0x18 a time
    CVector field_1c;           // +0x1c a position
};

class CEventAcquaintancePedLike : public CEventAcquaintancePed { // vtable 0x8b7784
public:
    CEventAcquaintancePedLike(CPed* ped) : CEventAcquaintancePed(ped) {}
    static void* operator new(size_t size); // 0x4bd3d0 the event pool
    static void operator delete(void* p);   // 0x4bd3e0 (out of line here)
    ~CEventAcquaintancePedLike() {}
    int GetEventType();
    int GetEventPriority();
    CEvent* CloneEditable();
};

class CEventAcquaintancePedRespect : public CEventAcquaintancePed { // vtable 0x8b773c
public:
    CEventAcquaintancePedRespect(CPed* ped) : CEventAcquaintancePed(ped) {}
    static void* operator new(size_t size); // 0x4bd3d0 the event pool
    static void operator delete(void* p);   // 0x4bd3e0 (out of line here)
    ~CEventAcquaintancePedRespect() {}
    int GetEventType();
    int GetEventPriority();
    CEvent* CloneEditable();
};

class CEventAreaCodes : public CEvent { // vtable 0x8a52e4
public:
    CEventAreaCodes(CPed* ped); // 0x4b9b80
    ~CEventAreaCodes();         // 0x4b9c00
    CEvent* Clone();            // 0x4c0a90
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* ped); // 0x4b9c60
    bool TakesPriorityOver(CEvent*);
    CPed* field_c; // +0xc (a reference)
};

class CEventAttractor : public CEventEditableResponse { // vtable 0x8a4c94
public:
    CEventAttractor(char* effect, CEntity* entity, bool b); // 0x4b6bc0
    ~CEventAttractor();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* ped);             // 0x4b6d20
    CEvent* CloneEditable();                // 0x4c0170
    static void* operator new(size_t size); // 0x4bd3d0 the event pool
    char* field_14;                         // +0x14 the attractor's 2d effect (type byte +0x34, position at +0)
    CEntity* field_18;                      // +0x18 the entity holding it
    bool field_1c;                          // +0x1c
};

class CEventBuildingCollision : public CEvent { // vtable 0x8a4754
public:
    CEventBuildingCollision(short piece, float impulse, CEntity* building, float* a, float* b, short mode); // 0x4b4700
    ~CEventBuildingCollision();
    // the original builds it in a stack buffer and calls ctor and dtor out of line (unit_61bb76.cpp)
    void* Func_4b4700(short piece, float imp, CEntity* e, CVector* n, CVector* p, short mode);
    void Func_4b47e0();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool CanBeInterruptedBySameEvent();
    short field_c;                         // +0xc piece (Clone passes it to the ctor's 1st argument)
    short field_e;                         // +0xe mode (1 = ignored by AffectsPed/the response)
    float field_10;                        // +0x10 impulse
    CEvent* Clone();                       // 0x4bf8b0
    bool AffectsPed(void* p);              // 0x4b4870
    bool TakesPriorityOver(CEvent* other); // 0x4b4840
    bool IsHeadOnFor(void* ped);           // 0x4b49d0 the normal (+0x18, flattened) against the ped's forward
    CEntity* field_14;                 // +0x14 the building (a reference)
    float field_18[3];                     // +0x18 (the ctor's 4th argument, copied)
    float field_24[3];                     // +0x24 (5th)
};

class CEventCarUpsideDown : public CEvent { // vtable 0x8a517c
public:
    CEventCarUpsideDown(CEntity* veh); // 0x4b9600
    ~CEventCarUpsideDown();
    // the original builds it in a stack buffer and calls ctor and dtor out of line (unit_667c00.cpp)
    void Func_4b9600(CEntity* veh);
    void Func_4b9690();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    CEvent* Clone();          // 0x4c0820
    bool AffectsPed(void* p); // 0x4b96f0
    CEntity* field_c;     // +0xc
};

class CEventChatPartner : public CEvent { // vtable 0x8a4b2c
public:
    CEventChatPartner(bool leader, CEntity* partner); // 0x4b6540
    ~CEventChatPartner();
    CEvent* Clone();          // 0x4bfed0
    bool AffectsPed(void* p); // 0x4b6630
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    char pad_c[0x4];
    CEntity* field_10; // +0x10
};

class CEventCopCarBeingStolen : public CEvent { // vtable 0x8a505c
public:
    CEventCopCarBeingStolen(CPed* ped, CVehicle* vehicle); // 0x4b9060
    ~CEventCopCarBeingStolen();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    CEvent* Clone();          // 0x4c06b0
    bool AffectsPed(void* p); // 0x4b9180
    CPed* field_c;            // +0xc
    CVehicle* field_10;       // +0x10
};

class CEventDamage : public CEventEditableResponse { // vtable 0x8a480c
public:
    CEventDamage(CEntity* by, unsigned time, int weapon, int piece, unsigned char dir, bool a, bool b); // 0x4b5070
    CEventDamage(const CEventDamage& other);                                                                // 0x4baf60 response cleared, then 0x4b51f0
    void From(const CEventDamage& other);                                                                   // 0x4b51f0 copies the fields (name from behaviour)
    CEventDamage& operator=(const CEventDamage& other);                                                     // 0x4bafd0
    void Func_4b5460(int* out);                                                                             // 0x4b5460 an anim choice from the weapon and body part
    void Func_4b5590(int* out);                                                                             // 0x4b5590
    bool Func_4b5430(CEvent* other);                                                                        // 0x4b5430 (4c95e0: other is the handler's current damage event)
    void Func_4bb5c0(CPed* ped);                                                                            // 0x4bb5c0
    void Func_4bb600(CPed* ped, int a);                                                                     // 0x4bb600
    void Func_4bbb40(CPed* ped, int a);                                                                     // 0x4bbb40
    ~CEventDamage();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    float GetLocalSoundLevel();
    bool CanBeInterruptedBySameEvent();
    bool AffectsPed(void* p);               // 0x4bb140
    bool AffectsPedGroup(void* p);          // 0x4bb470
    bool IsCriminalEvent();                 // 0x4b52c0
    void ReportCriminalEvent(void* p);      // 0x4baff0
    void* GetSourceEntity();                // 0x4b52a0
    bool TakesPriorityOver(CEvent* other);  // 0x4b5330
    float Func_4b3420();                    // 0x4b3420 health lost + armour lost (response +0x38, +0x3c)
    __declspec(noinline) int Func_4b33e0(); // 0x4b33e0 the response's field_8 and the editable response's flag (see unit_4b3370.cpp)
    void Func_4c1060(int group, int id, float a, float b); // 0x4c1060 stores +0x28, +0x2c, +0x30, +0x34 (no caller)
    bool DoInformVehicleOccupants(void* p); // 0x4b5310
    CEvent* CloneEditable();                // 0x4bde10
    CEntity* field_14;                  // +0x14
    unsigned field_18;                      // +0x18 time
    int field_1c;                           // +0x1c weapon type
    int field_20;                           // +0x20 body part
    unsigned char field_24;                 // +0x24 direction (0x4c3110)
    unsigned char field_25_b0 : 1;          // +0x25 ctor argument a
    unsigned char field_25_b1 : 1;
    unsigned char field_25_b2 : 1;
    unsigned char field_25_b3 : 1; // ctor argument b (then set anyway)
    unsigned char field_25_b4 : 1;
    char pad_26[2];
    int field_28;    // +0x28 0 in the ctor (an anim group)
    int field_2c;    // +0x2c 0xbf in the ctor (an anim id)
    float field_30;  // +0x30 8.0 in the ctor
    float field_34;  // +0x34 1.0 in the ctor
    CDamageResponse response; // +0x38 the damage response (filled by 0x4bdb30)
};
typedef char CEventDamage_size_check[sizeof(CEventDamage) == 0x44 || sizeof(void*) != 4 ? 1 : -1];

class CEventDanger : public CEventEditableResponse { // vtable 0x8a5374
public:
    CEventDanger(CEntity* entity, float f); // 0x4ba010
    ~CEventDanger();                        // 0x4ba0b0
    CEvent* CloneEditable();                    // 0x4c0b10
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    void* GetSourceEntity();       // 0x4ba110 the entity, or a vehicle's driver (+0x460)
    CEntity* field_14;             // +0x14 a ped or a vehicle (see GetSourceEntity)
    float field_18;                // +0x18
    bool AffectsPed(void* ped);          // 0x4bd1e0
    bool AffectsPedGroup(void* group);   // 0x4bd280
};

class CEventDeadPed : public CEventEditableResponse { // vtable 0x8a48a4
public:
    CEventDeadPed(CEntity* ped, bool b, unsigned time); // 0x4b56d0
    ~CEventDeadPed();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    void* GetSourceEntity();
    float GetLocalSoundLevel();
    bool AffectsPed(void* p); // 0x4bc3b0
    CEvent* CloneEditable();  // 0x4bf9e0
    CEntity* field_14;    // +0x14
    char field_18;            // +0x18 (ctor argument 2)
    char pad_19[3];
    unsigned field_1c; // +0x1c (ctor argument 3, a time)
};
typedef char CEventDeadPed_size_check[sizeof(CEventDeadPed) == 0x20 || sizeof(void*) != 4 ? 1 : -1];

class CEventDeath : public CEvent { // vtable 0x8a485c
public:
    ~CEventDeath();
    CEventDeath(bool b);
    CEventDeath(bool b, int n);
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* p);
    CEvent* Clone(); // 0x4bf9a0
    bool field_c;    // +0xc, ctor argument
    char pad_d[0x3];
    int field_10; // +0x10, ctor argument or g_c0fd74
};

class CEventDontJoinPlayerGroup : public CEvent { // vtable 0x8b7e24
public:
    CEventDontJoinPlayerGroup(CEntity* ref); // 0x625be0
    CEntity* field_c;                        // +0xc
    static void* operator new(size_t size);      // 0x4bd3d0 the event pool
    CEvent* Clone();                             // 0x625cc0
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* p);
};

class CEventDraggedOutCar : public CEventEditableResponse { // vtable 0x8a47ac
public:
    CEventDraggedOutCar(CEntity* veh, CEntity* ped, bool driver); // 0x4b4a40
    ~CEventDraggedOutCar();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    void* GetSourceEntity();
    float GetLocalSoundLevel();
    bool AffectsPed(void* p);      // 0x4b4b90
    bool AffectsPedGroup(void* p); // 0x4b4bc0
    CEvent* CloneEditable();       // 0x4bf930
    CEntity* field_14;         // +0x14 ped
    CEntity* field_18;         // +0x18 vehicle
    bool field_1c;                 // +0x1c dragged from the driver's seat
};

class CEventEscalator : public CEvent { // vtable 0x8b7a0c
public:
    CEventEscalator() {}                    // inlined into Clone (out-of-line CEvent ctor, then the vtable store)
    // 0x61f000: the implicit dtor's deleting form (out-of-line CEvent dtor 0x4b3770, then operator delete)
    CEvent* Clone();                        // 0x61efb0
    static void* operator new(size_t size); // 0x4bd3d0 the event pool (out of line, cdecl)
    static void operator delete(void* p);   // 0x4bd3e0
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* ped);            // 0x4b9f80
    bool TakesPriorityOver(CEvent* other); // 0x4b9fe0
};

class CEventFireNearby : public CEventEditableResponse { // vtable 0x8a520c
public:
    ~CEventFireNearby();
    CEventFireNearby(const Vec3& v);
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool TakesPriorityOver(CEvent* other);
    bool AffectsPed(void* p); // 0x4b98c0
    CEvent* CloneEditable();  // 0x4c08d0
    Vec3 field_14;            // +0x14, ctor argument
};

class CEventGotKnockedOverByCar : public CEventEditableResponse { // vtable 0x8a5134
public:
    CEventGotKnockedOverByCar(CEntity* veh); // 0x4b9490
    ~CEventGotKnockedOverByCar();                // 0x4b9540
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    float GetLocalSoundLevel();
    bool AffectsPed(void* p); // 0x4b95a0
    void* GetSourceEntity();  // 0x4b95e0
    CEvent* CloneEditable();  // 0x4c0790
    CEntity* field_14;    // +0x14
};

class CEventGroupEvent : public CEvent { // vtable 0x8a48ec
public:
    CEventGroupEvent(CPed* ped, CEvent* ev); // 0x4b5800
    ~CEventGroupEvent();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* p);
    CEvent* Clone();                   // 0x4bfa70
    bool AffectsPedGroup(void* group); // 0x4b5910
    float GetLocalSoundLevel();
    bool Func_4b5930(CEvent* other); // 0x4b5930 (inner event type checks)
    CPed* field_c;                   // +0xc
    CEvent* field_10;                // +0x10, deleted in the dtor
};

class CEventGunAimedAt : public CEventEditableResponse { // vtable 0x8a4e1c
public:
    CEventGunAimedAt(CPed* ped);                       // 0x4b7f60
    static void Func_4b8110(CVehicle* veh, CPed* ped); // 0x4b8110 one for the driver and each passenger
    ~CEventGunAimedAt();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    void* GetSourceEntity();
    bool AffectsPed(void* p);              // 0x4bcba0
    bool IsCriminalEvent();                // 0x4b8280
    void ReportCriminalEvent(void* p);     // 0x4b82a0
    bool TakesPriorityOver(CEvent* other); // 0x4b8070
    CEvent* CloneEditable();               // 0x4c03d0
    CPed* field_14;                        // +0x14
};

class CEventGunShot : public CEventEditableResponse { // vtable 0x8a462c
public:
    CEventGunShot(CEntity* e, CVector a, CVector b, bool c); // 0x4b3e20
    ~CEventGunShot();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    void ReportCriminalEvent(void* p);
    void* GetSourceEntity();
    bool CanBeInterruptedBySameEvent();
    bool AffectsPed(void* p);              // 0x4ba880
    bool IsCriminalEvent();                // 0x4b4040
    bool TakesPriorityOver(CEvent* other); // 0x4b3fa0
    float GetLocalSoundLevel();            // 0x4b3ef0
    CEvent* CloneEditable();               // 0x4bf690
    CEntity* field_14;                 // +0x14
    CVector field_18;                      // +0x18
    CVector field_24;                      // +0x24
    bool field_30;                         // +0x30
};

class CEventGunShotWhizzedBy : public CEventGunShot { // vtable 0x8a5254
public:
    CEventGunShotWhizzedBy(CEntity* e, const CVector& a, const CVector& b, bool c); // 0x4b9910
    ~CEventGunShotWhizzedBy();                                                          // 0x4b9a10
    CEvent* CloneEditable();                                                            // 0x4c0920
    bool AffectsPed(void* ped);                                                         // 0x4bce00
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool CanBeInterruptedBySameEvent();
};

class CEventHealthLow : public CEventEditableResponse { // vtable 0x8b78a4
public:
    CEventHealthLow() {}                    // 0x61b650 (inline: callers inline it, e.g. 0x61cbc0)
    ~CEventHealthLow();                     // 0x61b670
    static void* operator new(size_t size); // 0x4bd3d0 the event pool
    static void operator delete(void* p);   // 0x4bd3e0
    CEvent* CloneEditable();                // 0x61b6a0
    bool AffectsPed(void* ped);             // 0x4b8760 (ped->IsAlive() != 0)
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
};

class CEventHealthReallyLow : public CEventEditableResponse { // vtable 0x8b78ec
public:
    CEventHealthReallyLow() {}              // 0x61b720 (inline: callers inline it, e.g. 0x61cbc0)
    ~CEventHealthReallyLow();               // 0x61b740
    static void* operator new(size_t size); // 0x4bd3d0 the event pool
    static void operator delete(void* p);   // 0x4bd3e0
    CEvent* CloneEditable();                // 0x61b770
    bool AffectsPed(void* ped);             // 0x4b8780 (ped->IsAlive() != 0)
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
};

class CEventHighAngerAtPlayer : public CEventEditableResponse { // vtable 0x8b797c
public:
    CEventHighAngerAtPlayer();              // 0x61b8c0
    ~CEventHighAngerAtPlayer();             // 0x61b8e0
    static void* operator new(size_t size); // 0x4bd3d0 the event pool
    static void operator delete(void* p);   // 0x4bd3e0
    CEvent* CloneEditable();                // 0x61b910
    bool AffectsPed(void* ped);             // 0x4b87c0 (ped->IsAlive() != 0)
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
};

class CEventHitByWaterCannon : public CEvent { // vtable 0x8a4f84
public:
    ~CEventHitByWaterCannon();
    CEventHitByWaterCannon(const Vec3& a, const Vec3& b);
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    float GetLocalSoundLevel();
    CEvent* Clone();          // 0x4c05a0
    bool AffectsPed(void* p); // 0x4b8c30
    Vec3 field_c;             // +0xc, ctor argument
    Vec3 field_18;            // +0x18, ctor argument
};

class CEventInAir : public CEvent { // vtable 0x8a4eac
public:
    ~CEventInAir();
    CEventInAir();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    CEvent* Clone();            // 0x4c0460
    bool AffectsPed(void* ped); // 0x4b84f0
};

class CEventInWater : public CEvent { // vtable 0x8a4fcc
public:
    ~CEventInWater();
    CEventInWater(float f);
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool TakesPriorityOver(CEvent*);
    CEvent* Clone();          // 0x4c05f0
    bool AffectsPed(void* p); // 0x4b8ce0
    float field_c;            // +0xc, ctor argument
};

class CEventInteriorUseInfo : public CEvent { // vtable 0x8bb384
public:
    CEventInteriorUseInfo(void* a, void* b, void* c, bool d); // 0x6a01d0
    ~CEventInteriorUseInfo();                                 // 0x6a0200
    bool IsValid(void* p);                                     // 0x4b8f60
    static void* operator new(size_t size);                   // 0x4bd3d0 the event pool
    static void operator delete(void* p);                     // 0x4bd3e0
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    CEvent* Clone(); // 0x6a0230
    bool AffectsPed(void* p);
    void* field_c;  // +0xc
    void* field_10; // +0x10
    void* field_14; // +0x14
    bool field_18;  // +0x18
};

// Event type 88 (CEventSignalAtPed in gta-reversed, EVENT_SIGNAL_AT_PED; dispatch case 88 of the
// event handler). Layout only, from the response's reads: no vtable/ctor/RTTI for it in this exe
// (never instantiated here), so no size check.
class CEventSignalAtPed : public CEvent {
public:
    CPed* field_c;    // +0xc the ped to signal at
    int field_10;         // +0x10 initial pause
    bool field_14;        // +0x14 play the anim at the end
};

class CEventKnockOffBike : public CEvent { // vtable 0x8a4dc4
public:
    CEventKnockOffBike();                                        // 0x4b7590
    CEventKnockOffBike(const CEventKnockOffBike& e);             // 0x4bc5e0 copy ctor
    CEventKnockOffBike* Set_4bc6b0(const CEventKnockOffBike* e); // 0x4bc6b0 copies e, returns this
    void Func_4b76d0(const CEventKnockOffBike* e);               // 0x4b76d0 copies e (the references taken last)
    bool Func_4bc750(CPed* ped);                                 // 0x4bc750
    void Func_4b7850(CPed* ped);                                 // 0x4b7850
    int Func_4b7910(CPed* ped);                                  // 0x4b7910 an anim id
    ~CEventKnockOffBike();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool IsCriminalEvent();
    float GetLocalSoundLevel();
    CEventKnockOffBike(CEntity* bike, CVector* a, CVector* b, float f24, float f28, unsigned char c36,
                       unsigned char c34, int i2c, CEntity* ped, bool bit0, bool bit1); // 0x4b7600
    CVector field_c;                                                                        // +0xc
    CVector field_18;                                                                       // +0x18
    float field_24;                                                                         // +0x24
    float field_28;                                                                         // +0x28
    int field_2c;                                                                           // +0x2c
    CEvent* Clone();                                                                        // 0x4c0330
    bool AffectsPed(void* p);                                                               // 0x4b77d0
    void ReportCriminalEvent(void* p);                                                      // 0x4bcb40
    CEntity* field_30;                                                                  // +0x30
    unsigned char field_34;                                                                 // +0x34
    unsigned char field_35_b0 : 1, field_35_b1 : 1;                                         // +0x35
    unsigned char field_36;                                                                 // +0x36
    unsigned char field_37;                                                                 // +0x37
    CEntity* field_38;                                                                  // +0x38
};

class CEventLeaderEnteredCarAsDriver : public CEventEditableResponse { // vtable 0x8a3a44
public:
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* p);
    bool TakesPriorityOver(CEvent* other);
    bool CanBeInterruptedBySameEvent();
    CEventLeaderEnteredCarAsDriver(CVehicle* v); // 0x493a30
    bool AffectsPedGroup(void* group); // 0x4b87f0
    CEvent* CloneEditable();           // 0x493b10
    CEntity* field_14;             // +0x14 the vehicle
};

class CEventLeaderEntryExit : public CEventAreaCodes { // vtable 0x8a2ab4
public:
#ifdef CEVENTLEADERENTRYEXIT_CTOR_OUT_OF_LINE
    CEventLeaderEntryExit(CPed* ped); // 0x440b90: the unit that has the out-of-line copy defines this macro
#else
    CEventLeaderEntryExit(CPed* ped) : CEventAreaCodes(ped) {} // inlined: vtable store after the base ctor call (0x440c00)
#endif
    ~CEventLeaderEntryExit() {} // ??_G 0x440c70 stores the vtable, then calls ~CEventAreaCodes
    static void* operator new(size_t size);                    // 0x4bd3d0 the event pool (out of line, cdecl)
    static void operator delete(void* p);                      // 0x4bd3e0
    int GetEventType();
    int GetLifeTime();
    CEvent* Clone();                   // 0x440c00
    bool AffectsPedGroup(void* group); // 0x4b9d90
    bool TakesPriorityOver(CEvent* other);
    bool CanBeInterruptedBySameEvent();
};

class CEventLeaderExitedCarAsDriver : public CEventEditableResponse { // vtable 0x8a53ec
public:
    CEventLeaderExitedCarAsDriver() {} // 0x4c12b0
    CEvent* CloneEditable();           // 0x4c1300
    bool AffectsPedGroup(void* p);     // 0x4b8880
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* p);
    bool TakesPriorityOver(CEvent* other);
};

class CEventLeaderQuitEnteringCarAsDriver : public CEvent { // vtable 0x8b967c
public:
    CEventLeaderQuitEnteringCarAsDriver();    // 0x65d940
    ~CEventLeaderQuitEnteringCarAsDriver() {} // inline: 0x65d9f0 (??_G) has it inlined
    static void* operator new(size_t size);   // 0x4bd3d0 the event pool
    static void operator delete(void* p);     // 0x4bd3e0
    CEvent* Clone();                          // 0x65d990
    bool AffectsPedGroup(void* p);            // 0x4b8910
    bool TakesPriorityOver(CEvent* other);
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* p);
};

class CEventLeanOnVehicle : public CEvent { // vtable 0x8ba9c4
public:
    CEventLeanOnVehicle(class CEntity* veh, int time); // 0x686050
    ~CEventLeanOnVehicle();                            // 0x6860b0
    static void* operator new(size_t size);            // 0x4bd3d0 the event pool
    static void operator delete(void* p);              // 0x4bd3e0
    CEvent* Clone();                                   // 0x686130
    bool IsValid(void* p);                              // 0x4b8fe0
    class CEntity* field_c;                            // +0xc the vehicle
    int field_10;                                      // +0x10 time
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* p);
};

class CEventLowAngerAtPlayer : public CEventEditableResponse { // vtable 0x8b7934
public:
    CEventLowAngerAtPlayer();               // 0x61b7f0
    ~CEventLowAngerAtPlayer();              // 0x61b810
    static void* operator new(size_t size); // 0x4bd3d0 the event pool
    static void operator delete(void* p);   // 0x4bd3e0
    CEvent* CloneEditable();                // 0x61b840
    bool AffectsPed(void* ped);             // 0x4b87a0 (ped->IsAlive() != 0)
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
};

class CEventNewGangMember : public CEvent { // vtable 0x8b7ddc
public:
    CEventNewGangMember(CEntity* ref);  // 0x625a00
    static void* operator new(size_t size); // 0x4bd3d0 the event pool
    CEvent* Clone();                        // 0x625ae0
    CEntity* field_c;                   // +0xc
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* p);
};

class CEventObjectCollision : public CEvent { // vtable 0x8a4704
public:
    bool IsHeadOnFor(void* ped); // 0x4b4680
    CEventObjectCollision(unsigned short piece, float impulse, CEntity* object,
                          CVector* normal, CVector* point, int mode); // 0x4b4500
    ~CEventObjectCollision();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool TakesPriorityOver(CEvent* other);
    unsigned short field_c;   // +0xc collision piece
    short field_e;            // +0xe mode
    float field_10;           // +0x10 impulse
    CEvent* Clone();          // 0x4bf830
    bool AffectsPed(void* p); // 0x4b4630
    CEntity* field_14;    // +0x14 referenced object
    CVector field_18;         // +0x18 collision normal
    CVector field_24;         // +0x24 collision point
};
typedef char CEventObjectCollision_size_check[sizeof(CEventObjectCollision) == 0x30 || sizeof(void*) != 4 ? 1 : -1];

class CEventOnFire : public CEvent { // vtable 0x8b79c4
public:
    CEventOnFire() {}                       // 0x61b990 (the out-of-line CEvent ctor, then the vtable store)
    ~CEventOnFire() {}                      // 0x61b9b0
    static void* operator new(size_t size); // 0x4bd3d0 the event pool
    static void operator delete(void* p);   // 0x4bd3e0
    CEvent* Clone();                        // 0x61b9e0
    bool AffectsPed(void* p); // 0x4b8950
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    float GetLocalSoundLevel();
};

class CEventPassObject : public CEvent { // vtable 0x8baa0c
public:
    CEventPassObject(class CEntity* e, bool b); // 0x686230
    ~CEventPassObject();                        // 0x6862b0
    // the original builds it in a stack buffer and calls ctor and dtor out of line (TaskComplexGangFollower.cpp)
    void* Func_686230(CPed* ped, int a);
    void Func_6862b0();
    static void* operator new(size_t size);     // 0x4bd3d0 the event pool
    static void operator delete(void* p);       // 0x4bd3e0
    CEvent* Clone();                            // 0x686330
    bool IsValid(void* p);                       // 0x4b9020
    class CEntity* field_c;                     // +0xc
    bool field_10;                              // +0x10
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* p);
};

class CEventPedCollisionWithPed : public CEvent { // vtable 0x8a46bc
public:
    CEventPedCollisionWithPed(short a, float b, CEntity* ped, CVector* v1, CVector* v2, short c, short d); // 0x4b41c0
    ~CEventPedCollisionWithPed();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    CEvent* Clone();            // 0x4bf7b0
    bool AffectsPed(void* ped); // 0x4b4340
    bool TakesPriorityOver(CEvent*);
    short field_c;         // +0xc
    float field_10;        // +0x10
    CEntity* field_14; // +0x14 the other ped
    CVector field_18;      // +0x18
    CVector field_24;      // +0x24
    short field_30;        // +0x30
    short field_32;        // +0x32
};

class CEventPedCollisionWithPlayer : public CEventPedCollisionWithPed { // vtable 0x8b7664
public:
    CEventPedCollisionWithPlayer(short a, float b, CEntity* ped, CVector* v1, CVector* v2, short c, short d); // 0x61aec0
    ~CEventPedCollisionWithPlayer();                                                                              // 0x61af00
    CEvent* Clone();                                                                                              // 0x61af20
    static void* operator new(size_t size);                                                                       // 0x4bd3d0 the event pool
    static void operator delete(void* p);                                                                         // 0x4bd3e0 (out of line here)
    int GetEventType();
};

class CEventPedEnteredMyVehicle : public CEventEditableResponse { // vtable 0x8a4a9c
public:
    CEventPedEnteredMyVehicle(CEntity* ped, CEntity* veh, int seat); // 0x4b6320
    ~CEventPedEnteredMyVehicle();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    void* GetSourceEntity();
    float GetLocalSoundLevel();
    bool AffectsPed(void* p); // 0x4b6460
    CEvent* CloneEditable();  // 0x4bfe00
    CEntity* field_14;    // +0x14 ped
    CEntity* field_18;    // +0x18 vehicle
    int field_1c;             // +0x1c seat
};

class CEventPedToChase : public CEvent { // vtable 0x8a4c04
public:
    CEventPedToChase(CEntity* ped); // 0x4b69a0
    ~CEventPedToChase();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    CEvent* Clone();          // 0x4c0070
    bool AffectsPed(void* p); // 0x4b6a90
    CEntity* field_c;     // +0xc
};

class CEventPedToFlee : public CEvent { // vtable 0x8a4c4c
public:
    CEventPedToFlee(CEntity* ped); // 0x4b6ab0
    ~CEventPedToFlee();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    CEvent* Clone();          // 0x4c00f0
    bool AffectsPed(void* p); // 0x4b6ba0
    CEntity* field_c;     // +0xc
};

class CEventPlayerCollisionWithPed : public CEventPedCollisionWithPed { // vtable 0x8b76ac
public:
    CEventPlayerCollisionWithPed(short a, float b, CEntity* ped, CVector* v1, CVector* v2, short c, short d); // 0x61afe0
    ~CEventPlayerCollisionWithPed();                                                                              // 0x61b020
    CEvent* Clone();                                                                                              // 0x61b040
    static void* operator new(size_t size);                                                                       // 0x4bd3d0 the event pool
    static void operator delete(void* p);                                                                         // 0x4bd3e0 (out of line here)
    int GetEventType();
};

class CEventPlayerCommandToGroup : public CEventEditableResponse { // vtable 0x8a532c
public:
    CEventPlayerCommandToGroup(int cmd, CPed* target); // 0x4b9dc0
    ~CEventPlayerCommandToGroup();                     // 0x4b9e60
    int GetLifeTime();
    bool AffectsPed(void* p);
    bool AffectsPedGroup(void* group); // 0x4b9ec0
    void* GetSourceEntity();
    bool TakesPriorityOver(CEvent* other);
    int field_14;  // +0x14 the command
    CPed* field_18; // +0x18
};

class CEventPlayerCommandToGroupAttack : public CEventPlayerCommandToGroup { // vtable 0x8b739c
public:
    CEventPlayerCommandToGroupAttack(CPed* target); // 0x6119b0 (command 0)
    ~CEventPlayerCommandToGroupAttack();                   // 0x6119d0
    CEvent* CloneEditable();                               // 0x6119f0
    bool AffectsPedGroup(void* group);                     // 0x4b9f30
    int GetEventType();
    int GetEventPriority();
};

class CEventPlayerCommandToGroupGather : public CEventPlayerCommandToGroup { // vtable 0x8b7e6c
public:
    static void* operator new(size_t size);                                                          // 0x4bd3d0 the event pool
    CEventPlayerCommandToGroupGather(CPed* target) : CEventPlayerCommandToGroup(2, target) {} // 0x625dc0
    CEvent* CloneEditable();                                                                         // 0x625e00
    int GetEventType();
    int GetEventPriority();
};

class CEventPotentialGetRunOver : public CEventEditableResponse { // vtable 0x8a4934
public:
    CEventPotentialGetRunOver(class CVehicle* v); // 0x4b59d0
    ~CEventPotentialGetRunOver();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    float GetLocalSoundLevel();
    bool AffectsPed(void* p); // 0x4b5b00
    void* GetSourceEntity();  // 0x4b5a60
    CEvent* CloneEditable();  // 0x4bfb00
    CEntity* field_14;    // +0x14
};

class CEventPotentialWalkIntoFire : public CEventEditableResponse { // vtable 0x8a51c4
public:
    ~CEventPotentialWalkIntoFire();
    CEventPotentialWalkIntoFire(const Vec3& v, float f, int n);
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* p); // 0x4bf270
    CEvent* CloneEditable();  // 0x4c08a0
    Vec3 field_14;            // +0x14, ctor argument
    float field_20;           // +0x20, ctor argument
    float field_24;           // +0x24, from field_20 in 3 steps, +0.35
    int field_28;             // +0x28, ctor argument
};

class CEventPotentialWalkIntoObject : public CEventEditableResponse { // vtable 0x8a49c4
public:
    CEventPotentialWalkIntoObject(CEntity* object, int moveState);
    ~CEventPotentialWalkIntoObject();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool TakesPriorityOver(CEvent* other);
    bool AffectsPed(void* p); // 0x4bc4e0
    CEvent* CloneEditable();  // 0x4bfc30
    CEntity* field_14;    // +0x14
    int moveState;            // +0x18
};

class CEventPotentialWalkIntoPed : public CEventEditableResponse { // vtable 0x8a4a0c
public:
    ~CEventPotentialWalkIntoPed();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    CEventPotentialWalkIntoPed(CEntity* ped, CVector* pos, int moveState); // 0x4b5f30
    bool AffectsPed(void* ped);                                                // 0x4b6050
    CEvent* CloneEditable();                                                   // 0x4bfcd0
    void* GetSourceEntity();
    bool TakesPriorityOver(CEvent*);
    CVector field_14;      // +0x14
    CEntity* field_20; // +0x20
    int field_24;          // +0x24 (1: the event never applies, 0x4b6050)
};

class CEventPotentialWalkIntoVehicle : public CEventEditableResponse { // vtable 0x8a497c
public:
    ~CEventPotentialWalkIntoVehicle();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool TakesPriorityOver(CEvent* other);
    bool AffectsPed(void* p);                                   // 0x4b5c60
    CEvent* CloneEditable();                                    // 0x4bfb90
    CEventPotentialWalkIntoVehicle(CEntity* veh, int mode); // 0x4b5b50
    CEntity* field_14;                                      // +0x14
    int field_18;                                               // +0x18
};

class CEventRevived : public CEvent { // vtable 0x8a4ae4
public:
    ~CEventRevived();
    CEventRevived();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    CEvent* Clone();          // 0x4bfea0
    bool AffectsPed(void* p); // 0x4b6510
};

class CTask;
class CEventScriptCommand : public CEvent { // vtable 0x8a4e64
public:
    CEventScriptCommand(int a, CTask* task, bool b); // 0x4b82d0
    ~CEventScriptCommand();
    int GetEventType();
    int GetEventPriority(); // 0x4b8400
    int GetLifeTime();
    CEvent* Clone();                       // 0x4bec10
    bool AffectsPed(void* ped);            // 0x4b83d0
    bool TakesPriorityOver(CEvent* other); // 0x4b8490
    bool IsValid(void* p);                  // 0x4b8390
    virtual CTask* CloneScriptTask();      // 0x4b8370 slot 16: a copy of the task (or 0)
    int field_c;                           // +0xc
    CTask* field_10;                       // +0x10 the task, deleted in the dtor
    bool field_14;                         // +0x14
};

class CEventScriptedAttractor : public CEventAttractor { // vtable 0x8b76f4
public:
    CEventScriptedAttractor(char* effect, CEntity* entity); // 0x61b0f0
    ~CEventScriptedAttractor();                                 // 0x61b120
    CEvent* CloneEditable();                                    // 0x61b140
    int GetEventType();
    static void operator delete(void* p); // 0x4bd3e0 (out of line here)
};

class CEventSeenCop : public CEventAcquaintancePed { // vtable 0x8b785c
public:
    CEventSeenCop(CPed* ped) : CEventAcquaintancePed(ped) {}
    static void* operator new(size_t size); // 0x4bd3d0 the event pool
    static void operator delete(void* p);   // 0x4bd3e0 (out of line here)
    ~CEventSeenCop() {}
    int GetEventType();
    int GetEventPriority();
    CEvent* CloneEditable();
    bool AffectsPed(void* ped); // 0x4b7410
};

class CEventSeenPanickedPed : public CEventEditableResponse { // vtable 0x8a529c
public:
    CEventSeenPanickedPed(CEntity* ped); // 0x4b9a70
    ~CEventSeenPanickedPed();                // 0x4b9b20
    CEvent* CloneEditable();                 // 0x4c0a00
    bool AffectsPed(void* ped);              // 0x4bd100
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    void* GetSourceEntity();
    CEntity* field_14; // +0x14
};

class CEventSexyPed : public CEventEditableResponse { // vtable 0x8a4b74
public:
    CEventSexyPed(CEntity* ped);
    ~CEventSexyPed();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    void* GetSourceEntity();
    bool AffectsPed(void* p);     // 0x4b6770
    CEvent* CloneEditable();      // 0x4bff60
    void* Func_4b6660(CPed* ped); // 0x4b6660 CEventSexyPed ctor  (from unit_61bb76.cpp)
    void Func_4b6710();           // 0x4b6710 dtor  (from unit_61bb76.cpp)
    CEntity* field_14;        // +0x14
};

class CEventSexyVehicle : public CEvent { // vtable 0x8a4bbc
public:
    CEventSexyVehicle(class CVehicle* v); // 0x4b6880
    ~CEventSexyVehicle();
    CEvent* Clone();          // 0x4bfff0
    bool AffectsPed(void* p); // 0x4b6970
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    CEntity* field_c; // +0xc
};

class CEventSpecial : public CEventEditableResponse { // vtable 0x8a50ec
public:
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* p);
    CEvent* CloneEditable(); // 0x4c0750
};

class CEventStuckInAir : public CEvent { // vtable 0x8a5014
public:
    CEventStuckInAir(class CPed* ped); // 0x4b8db0
    ~CEventStuckInAir();
    int GetEventType();
    int GetLifeTime();
    bool CanBeInterruptedBySameEvent();
    int GetEventPriority();                // 0x4b8f20
    CEvent* Clone();                       // 0x4c0630
    bool AffectsPed(void* p);              // 0x4b8ea0
    bool TakesPriorityOver(CEvent* other); // 0x4b8ed0
    CEntity* field_c;                  // +0xc
};

class CEventVehicleCollision : public CEvent { // vtable 0x8a4674
public:
    CEventVehicleCollision(short piece, float impulse, CEntity* e, const CVector& normal, const CVector& point, char a, short b); // 0x4b4070
    ~CEventVehicleCollision();
    // the original builds it in a stack buffer and calls ctor and dtor out of line (unit_61bb76.cpp)
    void* Func_4b4070(short piece, float imp, CEntity* e, CVector* n, CVector* p, int a, short b);
    void Func_4b4150();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool TakesPriorityOver(CEvent* other);
    CEvent* Clone();          // 0x4bf730
    bool AffectsPed(void* p); // 0x4baab0
    short field_c;            // +0xc piece
    short field_e;            // +0xe
    float field_10;           // +0x10 impulse
    CEntity* field_14;    // +0x14
    CVector field_18;         // +0x18 normal
    CVector field_24;         // +0x24 point
    char field_30;            // +0x30
    char field_31;            // +0x31
};

class CEventVehicleDamage : public CEventEditableResponse { // vtable 0x8a50a4
public:
    CEventVehicleDamage(CVehicle* veh, CEntity* by, int weapon); // 0x4b91f0
    ~CEventVehicleDamage();
    int GetEventPriority();
    int GetLifeTime();
    float GetLocalSoundLevel();
    bool AffectsPed(void* p);          // 0x4b9320
    bool IsCriminalEvent();            // 0x4b93c0
    void ReportCriminalEvent(void* p); // 0x4bcd90
    void* GetSourceEntity();           // 0x4b93a0
    CVehicle* field_14;                // +0x14 the vehicle
    CEntity* field_18;                 // +0x18 the attacker (a ped or a vehicle, see GetSourceEntity)
    int field_1c;                      // +0x1c weapon type
};

class CEventVehicleDamageCollision : public CEventVehicleDamage { // vtable 0x8bc434
public:
#ifdef CEVENT_VEHDMGCOLL_INLINE // units whose original inlines ctor and dtor (0x6d5600); the out-of-line copies are in unit_6cdfd0.cpp
    CEventVehicleDamageCollision(CVehicle* veh, CEntity* by, int weapon) : CEventVehicleDamage(veh, by, weapon) {}
    ~CEventVehicleDamageCollision() {}
#else
    CEventVehicleDamageCollision(CVehicle* veh, CEntity* by, int weapon); // 0x6cdfd0
    ~CEventVehicleDamageCollision();                                             // 0x6ce000
#endif
    int GetEventType();
    CEvent* CloneEditable(); // 0x6ce020
};

class CEventVehicleDamageWeapon : public CEventVehicleDamage { // vtable 0x8b8444
public:
    ~CEventVehicleDamageWeapon();           // 0x63bb50 vtable store, then a jump to ~CEventVehicleDamage (0x4b92b0)
    static void* operator new(size_t size); // 0x4bd3d0 the event pool
    CEventVehicleDamageWeapon(CVehicle* veh, CEntity* by, int weapon) : CEventVehicleDamage(veh, by, weapon) {}
    CEvent* CloneEditable(); // 0x63bb70
    int GetEventType();
};

class CEventVehicleDied : public CEvent { // vtable 0x8a4ef4
public:
    CEventVehicleDied(CEntity* veh); // 0x4b8600
    ~CEventVehicleDied();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    CEvent* Clone();          // 0x4c0490
    bool AffectsPed(void* p); // 0x4b86f0
    CEntity* field_c;     // +0xc
    bool field_10;            // +0x10 set once the ped was seen in a 0x2c0 task
};

class CEventVehicleHitAndRun : public CEvent { // vtable 0x8a4a54
public:
    CEventVehicleHitAndRun(CEntity* ped, CEntity* vehicle); // 0x4b61e0
    ~CEventVehicleHitAndRun();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    float GetLocalSoundLevel();
    CEvent* Clone();                   // 0x4bfd70
    bool AffectsPed(void* p);          // 0x4b6270
    bool IsCriminalEvent();            // 0x4ba1d0
    void ReportCriminalEvent(void* p); // 0x4ba200
    CEntity* field_c;              // +0xc
    CEntity* field_10;             // +0x10
};

class CEventVehicleOnFire : public CEventEditableResponse { // vtable 0x8a4f3c
public:
    CEventVehicleOnFire(class CVehicle* vehicle);
    ~CEventVehicleOnFire();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    float GetLocalSoundLevel();
    bool AffectsPed(void* p);    // 0x4bcc90
    CEvent* CloneEditable();     // 0x4c0510
    bool Func_4b8ae0(CPed* ped); // 0x4b8ae0 unreferenced; placed with this class's code, a Vfunc5-like test
    CEntity* field_14;       // +0x14
};

class CEventVehicleThreat : public CEventEditableResponse { // vtable 0x8a4d7c
public:
    CEventVehicleThreat(CEntity* veh); // 0x4b7470
    ~CEventVehicleThreat();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* p); // 0x4b7570
    CEvent* CloneEditable();  // 0x4c02a0
    CEntity* field_14;    // +0x14
};

class CEventVehicleToSteal : public CEvent { // vtable 0x8a4cec
public:
    CEventVehicleToSteal(class CVehicle* v); // 0x4b6ee0
    ~CEventVehicleToSteal();
    CEvent* Clone();          // 0x4c0220
    bool AffectsPed(void* p); // 0x4b6fd0
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    CEntity* field_c; // +0xc
};

class CEventCreatePartnerTask : public CEvent { // vtable 0x8b7354
public:
    CEventCreatePartnerTask(int type, class CPed* partner, bool leader, float dist); // 0x611790
    ~CEventCreatePartnerTask();                                                      // 0x611800
    static void* operator new(size_t size);                                          // 0x4bd3d0 the event pool
    static void operator delete(void* p);                                            // 0x4bd3e0
    CEvent* Clone();                                                                 // 0x611880
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* p);
    int field_c;          // +0xc the partner task type
    class CPed* field_10; // +0x10 the partner (registered reference)
    bool field_14;        // +0x14
    float field_18;       // +0x18
};

class CEventSoundQuiet : public CEventEditableResponse { // vtable 0x8b6ea4
public:
    CEventSoundQuiet(CEntity* entity, float level, int time, CVector* pos); // 0x5fc2f0
    ~CEventSoundQuiet();                                                 // 0x5faa00
    // the original builds it in a stack buffer and calls ctor and dtor out of line (unit_61bb76.cpp)
    void* Func_5fc2f0(CEntity* e, float level, int time, CVector* pos);
    void Func_5faa00();
    static void* operator new(size_t size);                              // 0x4bd3d0 the event pool
    static void operator delete(void* p);                                // 0x4bd3e0 (out of line here)
    CEvent* CloneEditable();                                             // 0x5fc3a0
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* ped); // 0x4bcf60
    void* GetSourceEntity();
    bool CanBeInterruptedBySameEvent();
    float GetLocalSoundLevel();
    CEntity* field_14; // +0x14 the entity (a reference)
    float field_18;   // +0x18
    int field_1c;     // +0x1c time
    CVector field_20; // +0x20 position
};
