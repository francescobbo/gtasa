#pragma once
class CVehicle;
// Event classes derived from CEvent / CEventEditableResponse (RTTI names; vtable addresses in comments).
// One declaration per class, unified from the per-unit declarations of the bulk lifters
// (tools/lowhang). Members are only what matched code proves; slot names: see the base headers.
#include "EventEditableResponse.h"
#include "Referenced.h"
#include "Vector.h"
class COwned;
// Three floats copied as a unit (ctor arguments by reference); placeholder name.
struct Vec3 {
    float x, y, z;
};

class CEventAcquaintancePed : public CEventEditableResponse { // vtable 0x8a4d34
public:
    CEventAcquaintancePed(CReferenced* ped); // 0x4b7090
    ~CEventAcquaintancePed();
    bool Vfunc5(void* ped);                  // 0x4b72b0
    bool Vfunc6(void* group);                // 0x4b71e0
    bool TakesPriorityOver(CEvent* other);   // 0x4b7160
    int Vfunc3();
    void* Vfunc10();
    bool Vfunc15();
    CReferenced* field_14; // +0x14
};

class CEventAcquaintancePedDislike : public CEventAcquaintancePed { // vtable 0x8b77cc
public:
    CEventAcquaintancePedDislike(CReferenced* ped) : CEventAcquaintancePed(ped) {}
    static void* operator new(unsigned int size); // 0x4bd3d0 the event pool
    static void operator delete(void* p);         // 0x4bd3e0 (out of line here)
    ~CEventAcquaintancePedDislike() {}
    int GetEventType();
    int GetEventPriority();
    CEvent* CloneEditable();
};

class CEventAcquaintancePedHate : public CEventAcquaintancePed { // vtable 0x8a2194
public:
    int GetEventType();
    int GetEventPriority();
};

class CEventAcquaintancePedHateBadlyLit : public CEventAcquaintancePed { // vtable 0x8b7814
public:
    int GetEventType();
    int GetEventPriority();
    bool Vfunc15();
};

class CEventAcquaintancePedLike : public CEventAcquaintancePed { // vtable 0x8b7784
public:
    CEventAcquaintancePedLike(CReferenced* ped) : CEventAcquaintancePed(ped) {}
    static void* operator new(unsigned int size); // 0x4bd3d0 the event pool
    static void operator delete(void* p);         // 0x4bd3e0 (out of line here)
    ~CEventAcquaintancePedLike() {}
    int GetEventType();
    int GetEventPriority();
    CEvent* CloneEditable();
};

class CEventAcquaintancePedRespect : public CEventAcquaintancePed { // vtable 0x8b773c
public:
    CEventAcquaintancePedRespect(CReferenced* ped) : CEventAcquaintancePed(ped) {}
    static void* operator new(unsigned int size); // 0x4bd3d0 the event pool
    static void operator delete(void* p);         // 0x4bd3e0 (out of line here)
    ~CEventAcquaintancePedRespect() {}
    int GetEventType();
    int GetEventPriority();
    CEvent* CloneEditable();
};

class CEventAreaCodes : public CEvent { // vtable 0x8a52e4
public:
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool TakesPriorityOver(CEvent*);
};

class CEventAttractor : public CEventEditableResponse { // vtable 0x8a4c94
public:
    CEventAttractor(char* effect, CReferenced* entity, bool b); // 0x4b6bc0
    ~CEventAttractor();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc5(void* ped);         // 0x4b6d20
    CEvent* CloneEditable();        // 0x4c0170
    static void* operator new(unsigned int size); // 0x4bd3d0 the event pool
    char* field_14;        // +0x14 the attractor's 2d effect (type byte +0x34, position at +0)
    CReferenced* field_18; // +0x18 the entity holding it
    bool field_1c;         // +0x1c
};

class CEventBuildingCollision : public CEvent { // vtable 0x8a4754
public:
    CEventBuildingCollision(short piece, float impulse, CReferenced* building, float* a, float* b, short mode); // 0x4b4700
    ~CEventBuildingCollision();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc15();
    char pad_c[0x8];       // +0xc piece (short), +0xe mode (short), +0x10 impulse (float)
    CEvent* Clone(); // 0x4bf8b0
    bool Vfunc5(void* p); // 0x4b4870
    bool TakesPriorityOver(CEvent* other); // 0x4b4840
    bool IsHeadOnFor(void* ped); // 0x4b49d0 the normal (+0x18, flattened) against the ped's forward
    CReferenced* field_14; // +0x14 the building (a reference)
    float field_18[3];     // +0x18 (the ctor's 4th argument, copied)
    float field_24[3];     // +0x24 (5th)
};

class CEventCarUpsideDown : public CEvent { // vtable 0x8a517c
public:
    ~CEventCarUpsideDown();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    CEvent* Clone(); // 0x4c0820
    bool Vfunc5(void* p); // 0x4b96f0
    CReferenced* field_c; // +0xc
};

class CEventChatPartner : public CEvent { // vtable 0x8a4b2c
public:
    CEventChatPartner(bool leader, CReferenced* partner); // 0x4b6540
    ~CEventChatPartner();
    CEvent* Clone();      // 0x4bfed0
    bool Vfunc5(void* p); // 0x4b6630
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    char pad_c[0x4];
    CReferenced* field_10; // +0x10
};

class CEventCopCarBeingStolen : public CEvent { // vtable 0x8a505c
public:
    CEventCopCarBeingStolen(CReferenced* ped, CReferenced* vehicle);
    ~CEventCopCarBeingStolen();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    CEvent* Clone(); // 0x4c06b0
    bool Vfunc5(void* p); // 0x4b9180
    CReferenced* field_c; // +0xc
    CReferenced* field_10; // +0x10
};

class CEventDamage : public CEventEditableResponse { // vtable 0x8a480c
public:
    ~CEventDamage();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    float Vfunc12();
    bool Vfunc15();
    bool Vfunc5(void* p); // 0x4bb140
    bool Vfunc6(void* p); // 0x4bb470
    bool Vfunc7(); // 0x4b52c0
    void Vfunc8(void* p); // 0x4baff0
    void* Vfunc10(); // 0x4b52a0
    bool TakesPriorityOver(CEvent* other); // 0x4b5330
    bool Vfunc13(void* p); // 0x4b5310
    CEvent* CloneEditable(); // 0x4bde10
    CReferenced* field_14; // +0x14
};

class CEventDanger : public CEventEditableResponse { // vtable 0x8a5374
public:
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
};

class CEventDeadPed : public CEventEditableResponse { // vtable 0x8a48a4
public:
    CEventDeadPed(CReferenced* ped, bool b, unsigned time); // 0x4b56d0
    ~CEventDeadPed();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    void* Vfunc10();
    float Vfunc12();
    bool Vfunc5(void* p); // 0x4bc3b0
    CEvent* CloneEditable(); // 0x4bf9e0
    CReferenced* field_14; // +0x14
    char field_18;         // +0x18 (ctor argument 2)
    char pad_19[3];
    unsigned field_1c;     // +0x1c (ctor argument 3, a time)
};
typedef char CEventDeadPed_size_check[sizeof(CEventDeadPed) == 0x20 ? 1 : -1];

class CEventDeath : public CEvent { // vtable 0x8a485c
public:
    ~CEventDeath();
    CEventDeath(bool b);
    CEventDeath(bool b, int n);
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc5(void* p);
    CEvent* Clone(); // 0x4bf9a0
    bool field_c; // +0xc, ctor argument
    char pad_d[0x3];
    int field_10; // +0x10, ctor argument or g_c0fd74
};

class CEventDontJoinPlayerGroup : public CEvent { // vtable 0x8b7e24
public:
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc5(void* p);
};

class CEventDraggedOutCar : public CEventEditableResponse { // vtable 0x8a47ac
public:
    CEventDraggedOutCar(CReferenced* veh, CReferenced* ped, bool driver); // 0x4b4a40
    ~CEventDraggedOutCar();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    void* Vfunc10();
    float Vfunc12();
    bool Vfunc5(void* p); // 0x4b4b90
    bool Vfunc6(void* p); // 0x4b4bc0
    CEvent* CloneEditable(); // 0x4bf930
    CReferenced* field_14; // +0x14 ped
    CReferenced* field_18; // +0x18 vehicle
    bool field_1c;         // +0x1c dragged from the driver's seat
};

class CEventEscalator : public CEvent { // vtable 0x8b7a0c
public:
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
};

class CEventFireNearby : public CEventEditableResponse { // vtable 0x8a520c
public:
    ~CEventFireNearby();
    CEventFireNearby(const Vec3& v);
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool TakesPriorityOver(CEvent* other);
    bool Vfunc5(void* p); // 0x4b98c0
    CEvent* CloneEditable(); // 0x4c08d0
    Vec3 field_14; // +0x14, ctor argument
};

class CEventGotKnockedOverByCar : public CEventEditableResponse { // vtable 0x8a5134
public:
    ~CEventGotKnockedOverByCar();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    float Vfunc12();
    bool Vfunc5(void* p); // 0x4b95a0
    void* Vfunc10(); // 0x4b95e0
    CEvent* CloneEditable(); // 0x4c0790
    CReferenced* field_14; // +0x14
};

class CEventGroupEvent : public CEvent { // vtable 0x8a48ec
public:
    CEventGroupEvent(CReferenced* ped, COwned* ev); // 0x4b5800
    ~CEventGroupEvent();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc5(void* p);
    CEvent* Clone();        // 0x4bfa70
    bool Vfunc6(void* group); // 0x4b5910
    float Vfunc12();
    bool Func_4b5930(CEvent* other); // 0x4b5930 (inner event type checks)
    CReferenced* field_c; // +0xc
    COwned* field_10; // +0x10, deleted in the dtor
};

class CEventGunAimedAt : public CEventEditableResponse { // vtable 0x8a4e1c
public:
    ~CEventGunAimedAt();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    void* Vfunc10();
    bool Vfunc5(void* p); // 0x4bcba0
    bool Vfunc7(); // 0x4b8280
    void Vfunc8(void* p); // 0x4b82a0
    bool TakesPriorityOver(CEvent* other); // 0x4b8070
    CEvent* CloneEditable(); // 0x4c03d0
    CReferenced* field_14; // +0x14
};

class CEventGunShot : public CEventEditableResponse { // vtable 0x8a462c
public:
    ~CEventGunShot();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    void Vfunc8(void* p);
    void* Vfunc10();
    bool Vfunc15();
    bool Vfunc5(void* p); // 0x4ba880
    bool Vfunc7(); // 0x4b4040
    bool TakesPriorityOver(CEvent* other); // 0x4b3fa0
    float Vfunc12(); // 0x4b3ef0
    CEvent* CloneEditable(); // 0x4bf690
    CReferenced* field_14; // +0x14
};

class CEventGunShotWhizzedBy : public CEventGunShot { // vtable 0x8a5254
public:
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc15();
};

class CEventHealthLow : public CEventEditableResponse { // vtable 0x8b78a4
public:
    CEventHealthLow(); // 0x61b650
    ~CEventHealthLow(); // 0x61b670
    static void* operator new(unsigned int size); // 0x4bd3d0 the event pool
    static void operator delete(void* p);         // 0x4bd3e0
    CEvent* CloneEditable(); // 0x61b6a0
    bool Vfunc5(void* ped); // 0x4b8760 (ped->IsAlive() != 0)
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
};

class CEventHealthReallyLow : public CEventEditableResponse { // vtable 0x8b78ec
public:
    CEventHealthReallyLow(); // 0x61b720
    ~CEventHealthReallyLow(); // 0x61b740
    static void* operator new(unsigned int size); // 0x4bd3d0 the event pool
    static void operator delete(void* p);         // 0x4bd3e0
    CEvent* CloneEditable(); // 0x61b770
    bool Vfunc5(void* ped); // 0x4b8780 (ped->IsAlive() != 0)
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
};

class CEventHighAngerAtPlayer : public CEventEditableResponse { // vtable 0x8b797c
public:
    CEventHighAngerAtPlayer(); // 0x61b8c0
    ~CEventHighAngerAtPlayer(); // 0x61b8e0
    static void* operator new(unsigned int size); // 0x4bd3d0 the event pool
    static void operator delete(void* p);         // 0x4bd3e0
    CEvent* CloneEditable(); // 0x61b910
    bool Vfunc5(void* ped); // 0x4b87c0 (ped->IsAlive() != 0)
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
};

class CEventHitByWaterCannon : public CEvent { // vtable 0x8a4f84
public:
    ~CEventHitByWaterCannon();
    CEventHitByWaterCannon(const Vec3& a, const Vec3& b);
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    float Vfunc12();
    CEvent* Clone(); // 0x4c05a0
    bool Vfunc5(void* p); // 0x4b8c30
    Vec3 field_c; // +0xc, ctor argument
    Vec3 field_18; // +0x18, ctor argument
};

class CEventInAir : public CEvent { // vtable 0x8a4eac
public:
    ~CEventInAir();
    CEventInAir();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    CEvent* Clone();        // 0x4c0460
    bool Vfunc5(void* ped); // 0x4b84f0
};

class CEventInWater : public CEvent { // vtable 0x8a4fcc
public:
    ~CEventInWater();
    CEventInWater(float f);
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool TakesPriorityOver(CEvent*);
    CEvent* Clone(); // 0x4c05f0
    bool Vfunc5(void* p); // 0x4b8ce0
    float field_c; // +0xc, ctor argument
};

class CEventInteriorUseInfo : public CEvent { // vtable 0x8bb384
public:
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc5(void* p);
};

class CEventKnockOffBike : public CEvent { // vtable 0x8a4dc4
public:
    ~CEventKnockOffBike();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc7();
    float Vfunc12();
    CEventKnockOffBike(CReferenced* bike, CVector* a, CVector* b, float f24, float f28, unsigned char c36,
                       unsigned char c34, int i2c, CReferenced* ped, bool bit0, bool bit1); // 0x4b7600
    CVector field_c;       // +0xc
    CVector field_18;      // +0x18
    float field_24;        // +0x24
    float field_28;        // +0x28
    int field_2c;          // +0x2c
    CEvent* Clone(); // 0x4c0330
    bool Vfunc5(void* p); // 0x4b77d0
    void Vfunc8(void* p); // 0x4bcb40
    CReferenced* field_30; // +0x30
    unsigned char field_34; // +0x34
    unsigned char field_35_b0 : 1, field_35_b1 : 1; // +0x35
    unsigned char field_36; // +0x36
    unsigned char field_37; // +0x37
    CReferenced* field_38; // +0x38
};

class CEventLeaderEnteredCarAsDriver : public CEventEditableResponse { // vtable 0x8a3a44
public:
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc5(void* p);
    bool TakesPriorityOver(CEvent* other);
    bool Vfunc15();
    CEvent* Construct(CVehicle* v); // 0x493a30  (from unit_667c00.cpp)
};

class CEventLeaderEntryExit : public CEventAreaCodes { // vtable 0x8a2ab4
public:
    int GetEventType();
    int Vfunc3();
    bool TakesPriorityOver(CEvent* other);
    bool Vfunc15();
};

class CEventLeaderExitedCarAsDriver : public CEventEditableResponse { // vtable 0x8a53ec
public:
    CEvent* CloneEditable(); // 0x4c1300
    bool Vfunc6(void* p);    // 0x4b8880
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc5(void* p);
    bool TakesPriorityOver(CEvent* other);
};

class CEventLeaderQuitEnteringCarAsDriver : public CEvent { // vtable 0x8b967c
public:
    CEvent* Clone();         // 0x65d990
    bool Vfunc6(void* p);    // 0x4b8910
    bool TakesPriorityOver(CEvent* other);
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc5(void* p);
};

class CEventLeanOnVehicle : public CEvent { // vtable 0x8ba9c4
public:
    CEventLeanOnVehicle(class CEntity* veh, int time); // 0x686050
    ~CEventLeanOnVehicle();                      // 0x6860b0
    static void* operator new(unsigned int size); // 0x4bd3d0 the event pool
    static void operator delete(void* p);         // 0x4bd3e0
    CEvent* Clone();                             // 0x686130
    int Vfunc14(void* p);                        // 0x4b8fe0
    class CEntity* field_c; // +0xc the vehicle
    int field_10;           // +0x10 time
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc5(void* p);
};

class CEventLowAngerAtPlayer : public CEventEditableResponse { // vtable 0x8b7934
public:
    CEventLowAngerAtPlayer(); // 0x61b7f0
    ~CEventLowAngerAtPlayer(); // 0x61b810
    static void* operator new(unsigned int size); // 0x4bd3d0 the event pool
    static void operator delete(void* p);         // 0x4bd3e0
    CEvent* CloneEditable(); // 0x61b840
    bool Vfunc5(void* ped); // 0x4b87a0 (ped->IsAlive() != 0)
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
};

class CEventNewGangMember : public CEvent { // vtable 0x8b7ddc
public:
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc5(void* p);
};

class CEventObjectCollision : public CEvent { // vtable 0x8a4704
public:
    bool IsHeadOnFor(void* ped); // 0x4b4680
    CEventObjectCollision(unsigned short piece, float impulse, CReferenced* object,
                          CVector* normal, CVector* point, int mode); // 0x4b4500
    ~CEventObjectCollision();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool TakesPriorityOver(CEvent* other);
    unsigned short field_c; // +0xc collision piece
    short field_e;         // +0xe mode
    float field_10;        // +0x10 impulse
    CEvent* Clone(); // 0x4bf830
    bool Vfunc5(void* p); // 0x4b4630
    CReferenced* field_14; // +0x14 referenced object
    CVector field_18;      // +0x18 collision normal
    CVector field_24;      // +0x24 collision point
};
typedef char CEventObjectCollision_size_check[sizeof(CEventObjectCollision) == 0x30 ? 1 : -1];

class CEventOnFire : public CEvent { // vtable 0x8b79c4
public:
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    float Vfunc12();
};

class CEventPassObject : public CEvent { // vtable 0x8baa0c
public:
    CEventPassObject(class CEntity* e, bool b); // 0x686230
    ~CEventPassObject();                        // 0x6862b0
    static void* operator new(unsigned int size); // 0x4bd3d0 the event pool
    static void operator delete(void* p);         // 0x4bd3e0
    CEvent* Clone();                            // 0x686330
    int Vfunc14(void* p);                       // 0x4b9020
    class CEntity* field_c; // +0xc
    bool field_10;          // +0x10
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc5(void* p);
};

class CEventPedCollisionWithPed : public CEvent { // vtable 0x8a46bc
public:
    CEventPedCollisionWithPed(short a, float b, CReferenced* ped, CVector* v1, CVector* v2, short c, short d); // 0x4b41c0
    ~CEventPedCollisionWithPed();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    CEvent* Clone();        // 0x4bf7b0
    bool Vfunc5(void* ped); // 0x4b4340
    bool TakesPriorityOver(CEvent*);
    short field_c;         // +0xc
    float field_10;        // +0x10
    CReferenced* field_14; // +0x14 the other ped
    CVector field_18;      // +0x18
    CVector field_24;      // +0x24
    short field_30;        // +0x30
    short field_32;        // +0x32
};

class CEventPedCollisionWithPlayer : public CEventPedCollisionWithPed { // vtable 0x8b7664
public:
    CEventPedCollisionWithPlayer(short a, float b, CReferenced* ped, CVector* v1, CVector* v2, short c, short d); // 0x61aec0
    CEvent* Clone(); // 0x61af20
    int GetEventType();
};

class CEventPedEnteredMyVehicle : public CEventEditableResponse { // vtable 0x8a4a9c
public:
    CEventPedEnteredMyVehicle(CReferenced* ped, CReferenced* veh, int seat); // 0x4b6320
    ~CEventPedEnteredMyVehicle();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    void* Vfunc10();
    float Vfunc12();
    bool Vfunc5(void* p); // 0x4b6460
    CEvent* CloneEditable(); // 0x4bfe00
    CReferenced* field_14; // +0x14 ped
    CReferenced* field_18; // +0x18 vehicle
    int field_1c;          // +0x1c seat
};

class CEventPedToChase : public CEvent { // vtable 0x8a4c04
public:
    CEventPedToChase(CReferenced* ped); // 0x4b69a0
    ~CEventPedToChase();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    CEvent* Clone(); // 0x4c0070
    bool Vfunc5(void* p); // 0x4b6a90
    CReferenced* field_c; // +0xc
};

class CEventPedToFlee : public CEvent { // vtable 0x8a4c4c
public:
    CEventPedToFlee(CReferenced* ped); // 0x4b6ab0
    ~CEventPedToFlee();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    CEvent* Clone(); // 0x4c00f0
    bool Vfunc5(void* p); // 0x4b6ba0
    CReferenced* field_c; // +0xc
};

class CEventPlayerCollisionWithPed : public CEventPedCollisionWithPed { // vtable 0x8b76ac
public:
    CEventPlayerCollisionWithPed(short a, float b, CReferenced* ped, CVector* v1, CVector* v2, short c, short d); // 0x61afe0
    CEvent* Clone(); // 0x61b040
    int GetEventType();
};

class CEventPlayerCommandToGroup : public CEventEditableResponse { // vtable 0x8a532c
public:
    CEventPlayerCommandToGroup(int cmd, CReferenced* target); // 0x4b9dc0
    ~CEventPlayerCommandToGroup();                            // 0x4b9e60
    int Vfunc3();
    bool Vfunc5(void* p);
    bool Vfunc6(void* group); // 0x4b9ec0
    void* Vfunc10();
    bool TakesPriorityOver(CEvent* other);
    int field_14;          // +0x14 the command
    CReferenced* field_18; // +0x18
};

class CEventPlayerCommandToGroupAttack : public CEventPlayerCommandToGroup { // vtable 0x8b739c
public:
    int GetEventType();
    int GetEventPriority();
};

class CEventPlayerCommandToGroupGather : public CEventPlayerCommandToGroup { // vtable 0x8b7e6c
public:
    int GetEventType();
    int GetEventPriority();
};

class CEventPotentialGetRunOver : public CEventEditableResponse { // vtable 0x8a4934
public:
    CEventPotentialGetRunOver(class CVehicle* v); // 0x4b59d0
    ~CEventPotentialGetRunOver();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    float Vfunc12();
    bool Vfunc5(void* p); // 0x4b5b00
    void* Vfunc10(); // 0x4b5a60
    CEvent* CloneEditable(); // 0x4bfb00
    CReferenced* field_14; // +0x14
};

class CEventPotentialWalkIntoFire : public CEventEditableResponse { // vtable 0x8a51c4
public:
    ~CEventPotentialWalkIntoFire();
    CEventPotentialWalkIntoFire(const Vec3& v, float f, int n);
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc5(void* p); // 0x4bf270
    CEvent* CloneEditable(); // 0x4c08a0
    Vec3 field_14; // +0x14, ctor argument
    float field_20; // +0x20, ctor argument
    float field_24; // +0x24, from field_20 in 3 steps, +0.35
    int field_28; // +0x28, ctor argument
};

class CEventPotentialWalkIntoObject : public CEventEditableResponse { // vtable 0x8a49c4
public:
    CEventPotentialWalkIntoObject(CReferenced* object, int moveState);
    ~CEventPotentialWalkIntoObject();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool TakesPriorityOver(CEvent* other);
    bool Vfunc5(void* p); // 0x4bc4e0
    CEvent* CloneEditable(); // 0x4bfc30
    CReferenced* field_14; // +0x14
    int moveState; // +0x18
};

class CEventPotentialWalkIntoPed : public CEventEditableResponse { // vtable 0x8a4a0c
public:
    ~CEventPotentialWalkIntoPed();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    CEventPotentialWalkIntoPed(CReferenced* ped, CVector* pos, int moveState); // 0x4b5f30
    bool Vfunc5(void* ped);         // 0x4b6050
    CEvent* CloneEditable();        // 0x4bfcd0
    void* Vfunc10();
    bool TakesPriorityOver(CEvent*);
    CVector field_14;      // +0x14
    CReferenced* field_20; // +0x20
    int field_24;          // +0x24 (1: the event never applies, 0x4b6050)
};

class CEventPotentialWalkIntoVehicle : public CEventEditableResponse { // vtable 0x8a497c
public:
    ~CEventPotentialWalkIntoVehicle();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool TakesPriorityOver(CEvent* other);
    bool Vfunc5(void* p); // 0x4b5c60
    CEvent* CloneEditable(); // 0x4bfb90
    CEventPotentialWalkIntoVehicle(CReferenced* veh, int mode); // 0x4b5b50
    CReferenced* field_14; // +0x14
    int field_18;          // +0x18
};

class CEventRevived : public CEvent { // vtable 0x8a4ae4
public:
    ~CEventRevived();
    CEventRevived();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    CEvent* Clone(); // 0x4bfea0
    bool Vfunc5(void* p); // 0x4b6510
};

class CTask;
class CEventScriptCommand : public CEvent { // vtable 0x8a4e64
public:
    CEventScriptCommand(int a, CTask* task, bool b); // 0x4b82d0
    ~CEventScriptCommand();
    int GetEventType();
    int GetEventPriority();                // 0x4b8400
    int Vfunc3();
    CEvent* Clone();                       // 0x4bec10
    bool Vfunc5(void* ped);                // 0x4b83d0
    bool TakesPriorityOver(CEvent* other); // 0x4b8490
    int Vfunc14(void* p);                  // 0x4b8390
    virtual CTask* Vfunc16();              // 0x4b8370 slot 16: a copy of the task (or 0)
    int field_c;      // +0xc
    COwned* field_10; // +0x10 the task, deleted in the dtor
    bool field_14;    // +0x14
};

class CEventScriptedAttractor : public CEventAttractor { // vtable 0x8b76f4
public:
    int GetEventType();
};

class CEventSeenCop : public CEventAcquaintancePed { // vtable 0x8b785c
public:
    CEventSeenCop(CReferenced* ped) : CEventAcquaintancePed(ped) {}
    static void* operator new(unsigned int size); // 0x4bd3d0 the event pool
    static void operator delete(void* p);         // 0x4bd3e0 (out of line here)
    ~CEventSeenCop() {}
    int GetEventType();
    int GetEventPriority();
    CEvent* CloneEditable();
    bool Vfunc5(void* ped); // 0x4b7410
};

class CEventSeenPanickedPed : public CEventEditableResponse { // vtable 0x8a529c
public:
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    void* Vfunc10();
    void* field_14; // +0x14
};

class CEventSexyPed : public CEventEditableResponse { // vtable 0x8a4b74
public:
    CEventSexyPed(CReferenced* ped);
    ~CEventSexyPed();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    void* Vfunc10();
    bool Vfunc5(void* p); // 0x4b6770
    CEvent* CloneEditable(); // 0x4bff60
    void* Func_4b6660(CPed* ped); // 0x4b6660 CEventSexyPed ctor  (from unit_61bb76.cpp)
    void Func_4b6710();           // 0x4b6710 dtor  (from unit_61bb76.cpp)
    CReferenced* field_14; // +0x14
};

class CEventSexyVehicle : public CEvent { // vtable 0x8a4bbc
public:
    CEventSexyVehicle(class CVehicle* v); // 0x4b6880
    ~CEventSexyVehicle();
    CEvent* Clone();         // 0x4bfff0
    bool Vfunc5(void* p);    // 0x4b6970
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    CReferenced* field_c; // +0xc
};

class CEventSpecial : public CEventEditableResponse { // vtable 0x8a50ec
public:
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc5(void* p);
};

class CEventStuckInAir : public CEvent { // vtable 0x8a5014
public:
    CEventStuckInAir(class CPed* ped); // 0x4b8db0
    ~CEventStuckInAir();
    int GetEventType();
    int Vfunc3();
    bool Vfunc15();
    int   GetEventPriority(); // 0x4b8f20
    CEvent* Clone(); // 0x4c0630
    bool Vfunc5(void* p); // 0x4b8ea0
    bool TakesPriorityOver(CEvent* other); // 0x4b8ed0
    CReferenced* field_c; // +0xc
};

class CEventVehicleCollision : public CEvent { // vtable 0x8a4674
public:
    ~CEventVehicleCollision();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool TakesPriorityOver(CEvent* other);
    char pad_c[0x8];
    CEvent* Clone(); // 0x4bf730
    bool Vfunc5(void* p); // 0x4baab0
    CReferenced* field_14; // +0x14
};

class CEventVehicleDamage : public CEventEditableResponse { // vtable 0x8a50a4
public:
    ~CEventVehicleDamage();
    int GetEventPriority();
    int Vfunc3();
    float Vfunc12();
    bool Vfunc5(void* p); // 0x4b9320
    bool Vfunc7(); // 0x4b93c0
    void Vfunc8(void* p); // 0x4bcd90
    void* Vfunc10(); // 0x4b93a0
    CReferenced* field_14; // +0x14
    CReferenced* field_18; // +0x18
};

class CEventVehicleDamageCollision : public CEventVehicleDamage { // vtable 0x8bc434
public:
    int GetEventType();
};

class CEventVehicleDamageWeapon : public CEventVehicleDamage { // vtable 0x8b8444
public:
    int GetEventType();
};

class CEventVehicleDied : public CEvent { // vtable 0x8a4ef4
public:
    ~CEventVehicleDied();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    CEvent* Clone(); // 0x4c0490
    bool Vfunc5(void* p); // 0x4b86f0
    CReferenced* field_c; // +0xc
};

class CEventVehicleHitAndRun : public CEvent { // vtable 0x8a4a54
public:
    CEventVehicleHitAndRun(CReferenced* ped, CReferenced* vehicle); // 0x4b61e0
    ~CEventVehicleHitAndRun();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    float Vfunc12();
    CEvent* Clone(); // 0x4bfd70
    bool Vfunc5(void* p); // 0x4b6270
    bool Vfunc7(); // 0x4ba1d0
    void Vfunc8(void* p); // 0x4ba200
    CReferenced* field_c; // +0xc
    CReferenced* field_10; // +0x10
};

class CEventVehicleOnFire : public CEventEditableResponse { // vtable 0x8a4f3c
public:
    CEventVehicleOnFire(class CVehicle* vehicle);
    ~CEventVehicleOnFire();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    float Vfunc12();
    bool Vfunc5(void* p); // 0x4bcc90
    CEvent* CloneEditable(); // 0x4c0510
    CReferenced* field_14; // +0x14
};

class CEventVehicleThreat : public CEventEditableResponse { // vtable 0x8a4d7c
public:
    ~CEventVehicleThreat();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc5(void* p); // 0x4b7570
    CEvent* CloneEditable(); // 0x4c02a0
    CReferenced* field_14; // +0x14
};

class CEventVehicleToSteal : public CEvent { // vtable 0x8a4cec
public:
    CEventVehicleToSteal(class CVehicle* v); // 0x4b6ee0
    ~CEventVehicleToSteal();
    CEvent* Clone();      // 0x4c0220
    bool Vfunc5(void* p); // 0x4b6fd0
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    CReferenced* field_c; // +0xc
};

class CEventCreatePartnerTask : public CEvent { // vtable 0x8b7354
public:
    CEventCreatePartnerTask(int type, class CPed* partner, bool leader, float dist); // 0x611790
    ~CEventCreatePartnerTask();                   // 0x611800
    static void* operator new(unsigned int size); // 0x4bd3d0 the event pool
    static void operator delete(void* p);         // 0x4bd3e0
    CEvent* Clone();                              // 0x611880
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc5(void* p);
    int field_c;              // +0xc the partner task type
    class CPed* field_10;     // +0x10 the partner (registered reference)
    bool field_14;            // +0x14
    float field_18;           // +0x18
};

class CEventSoundQuiet : public CEventEditableResponse { // vtable 0x8b6ea4
public:
    CEventSoundQuiet(void* entity, float level, int time, CVector* pos); // 0x5fc2f0
    ~CEventSoundQuiet();                          // 0x5faa00
    static void* operator new(unsigned int size); // 0x4bd3d0 the event pool
    static void operator delete(void* p);         // 0x4bd3e0 (out of line here)
    CEvent* CloneEditable();                      // 0x5fc3a0
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc5(void* ped); // 0x4bcf60
    void* Vfunc10();
    bool Vfunc15();
    float Vfunc12();
    void* field_14; // +0x14
    float field_18; // +0x18
    int field_1c;   // +0x1c time
    CVector field_20; // +0x20 position
};
