#pragma once
// Event classes derived from CEvent / CEventEditableResponse (RTTI names; vtable addresses in comments).
// One declaration per class, unified from the per-unit declarations of the bulk lifters
// (tools/lowhang). Members are only what matched code proves; slot names: see the base headers.
#include "EventEditableResponse.h"
#include "Referenced.h"
class COwned;
// Three floats copied as a unit (ctor arguments by reference); placeholder name.
struct Vec3 {
    float x, y, z;
};

class CEventAcquaintancePed : public CEventEditableResponse { // vtable 0x8a4d34
public:
    ~CEventAcquaintancePed();
    int Vfunc3();
    void* Vfunc10();
    bool Vfunc15();
    CReferenced* field_14; // +0x14
};

class CEventAcquaintancePedDislike : public CEventAcquaintancePed { // vtable 0x8b77cc
public:
    int GetEventType();
    int GetEventPriority();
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
    int GetEventType();
    int GetEventPriority();
};

class CEventAcquaintancePedRespect : public CEventAcquaintancePed { // vtable 0x8b773c
public:
    int GetEventType();
    int GetEventPriority();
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
    ~CEventAttractor();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    char pad_14[0x4];
    CReferenced* field_18; // +0x18
};

class CEventBuildingCollision : public CEvent { // vtable 0x8a4754
public:
    ~CEventBuildingCollision();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc15();
    char pad_c[0x8];
    CReferenced* field_14; // +0x14
};

class CEventCarUpsideDown : public CEvent { // vtable 0x8a517c
public:
    ~CEventCarUpsideDown();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    CReferenced* field_c; // +0xc
};

class CEventChatPartner : public CEvent { // vtable 0x8a4b2c
public:
    ~CEventChatPartner();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    char pad_c[0x4];
    CReferenced* field_10; // +0x10
};

class CEventCopCarBeingStolen : public CEvent { // vtable 0x8a505c
public:
    ~CEventCopCarBeingStolen();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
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
    ~CEventDeadPed();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    void* Vfunc10();
    float Vfunc12();
    CReferenced* field_14; // +0x14
};

class CEventDeath : public CEvent { // vtable 0x8a485c
public:
    ~CEventDeath();
    CEventDeath(bool b);
    CEventDeath(bool b, int n);
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc5(void* p);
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
    ~CEventDraggedOutCar();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    void* Vfunc10();
    float Vfunc12();
    CReferenced* field_14; // +0x14
    CReferenced* field_18; // +0x18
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
    Vec3 field_14; // +0x14, ctor argument
};

class CEventGotKnockedOverByCar : public CEventEditableResponse { // vtable 0x8a5134
public:
    ~CEventGotKnockedOverByCar();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    float Vfunc12();
    CReferenced* field_14; // +0x14
};

class CEventGroupEvent : public CEvent { // vtable 0x8a48ec
public:
    ~CEventGroupEvent();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc5(void* p);
    float Vfunc12();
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
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
};

class CEventHealthReallyLow : public CEventEditableResponse { // vtable 0x8b78ec
public:
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
};

class CEventHighAngerAtPlayer : public CEventEditableResponse { // vtable 0x8b797c
public:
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
};

class CEventInWater : public CEvent { // vtable 0x8a4fcc
public:
    ~CEventInWater();
    CEventInWater(float f);
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool TakesPriorityOver(CEvent*);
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
    char pad_c[0x24];
    CReferenced* field_30; // +0x30
    char pad_34[0x4];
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
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc5(void* p);
    bool TakesPriorityOver(CEvent* other);
};

class CEventLeaderQuitEnteringCarAsDriver : public CEvent { // vtable 0x8b967c
public:
    bool TakesPriorityOver(CEvent* other);
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc5(void* p);
};

class CEventLeanOnVehicle : public CEvent { // vtable 0x8ba9c4
public:
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc5(void* p);
};

class CEventLowAngerAtPlayer : public CEventEditableResponse { // vtable 0x8b7934
public:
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
    ~CEventObjectCollision();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool TakesPriorityOver(CEvent* other);
    char pad_c[0x8];
    CReferenced* field_14; // +0x14
};

class CEventOnFire : public CEvent { // vtable 0x8b79c4
public:
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    float Vfunc12();
};

class CEventPassObject : public CEvent { // vtable 0x8baa0c
public:
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc5(void* p);
};

class CEventPedCollisionWithPed : public CEvent { // vtable 0x8a46bc
public:
    ~CEventPedCollisionWithPed();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool TakesPriorityOver(CEvent*);
    char pad_c[0x8];
    CReferenced* field_14; // +0x14
};

class CEventPedCollisionWithPlayer : public CEventPedCollisionWithPed { // vtable 0x8b7664
public:
    int GetEventType();
};

class CEventPedEnteredMyVehicle : public CEventEditableResponse { // vtable 0x8a4a9c
public:
    ~CEventPedEnteredMyVehicle();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    void* Vfunc10();
    float Vfunc12();
    CReferenced* field_14; // +0x14
    CReferenced* field_18; // +0x18
};

class CEventPedToChase : public CEvent { // vtable 0x8a4c04
public:
    ~CEventPedToChase();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    CReferenced* field_c; // +0xc
};

class CEventPedToFlee : public CEvent { // vtable 0x8a4c4c
public:
    ~CEventPedToFlee();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    CReferenced* field_c; // +0xc
};

class CEventPlayerCollisionWithPed : public CEventPedCollisionWithPed { // vtable 0x8b76ac
public:
    int GetEventType();
};

class CEventPlayerCommandToGroup : public CEventEditableResponse { // vtable 0x8a532c
public:
    int Vfunc3();
    bool Vfunc5(void* p);
    void* Vfunc10();
    bool TakesPriorityOver(CEvent* other);
    char pad_14[0x4];
    void* field_18; // +0x18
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
    ~CEventPotentialGetRunOver();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    float Vfunc12();
    CReferenced* field_14; // +0x14
};

class CEventPotentialWalkIntoFire : public CEventEditableResponse { // vtable 0x8a51c4
public:
    ~CEventPotentialWalkIntoFire();
    CEventPotentialWalkIntoFire(const Vec3& v, float f, int n);
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    Vec3 field_14; // +0x14, ctor argument
    float field_20; // +0x20, ctor argument
    float field_24; // +0x24, from field_20 in 3 steps, +0.35
    int field_28; // +0x28, ctor argument
};

class CEventPotentialWalkIntoObject : public CEventEditableResponse { // vtable 0x8a49c4
public:
    ~CEventPotentialWalkIntoObject();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool TakesPriorityOver(CEvent* other);
    CReferenced* field_14; // +0x14
};

class CEventPotentialWalkIntoPed : public CEventEditableResponse { // vtable 0x8a4a0c
public:
    ~CEventPotentialWalkIntoPed();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    void* Vfunc10();
    bool TakesPriorityOver(CEvent*);
    char pad_14[0xc];
    CReferenced* field_20; // +0x20
};

class CEventPotentialWalkIntoVehicle : public CEventEditableResponse { // vtable 0x8a497c
public:
    ~CEventPotentialWalkIntoVehicle();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool TakesPriorityOver(CEvent* other);
    CReferenced* field_14; // +0x14
};

class CEventRevived : public CEvent { // vtable 0x8a4ae4
public:
    ~CEventRevived();
    CEventRevived();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
};

class CEventScriptCommand : public CEvent { // vtable 0x8a4e64
public:
    ~CEventScriptCommand();
    int GetEventType();
    int Vfunc3();
    char pad_c[0x4];
    COwned* field_10; // +0x10, deleted in the dtor
};

class CEventScriptedAttractor : public CEventAttractor { // vtable 0x8b76f4
public:
    int GetEventType();
};

class CEventSeenCop : public CEventAcquaintancePed { // vtable 0x8b785c
public:
    int GetEventType();
    int GetEventPriority();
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
    ~CEventSexyPed();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    void* Vfunc10();
    CReferenced* field_14; // +0x14
};

class CEventSexyVehicle : public CEvent { // vtable 0x8a4bbc
public:
    ~CEventSexyVehicle();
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
    ~CEventStuckInAir();
    int GetEventType();
    int Vfunc3();
    bool Vfunc15();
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
    CReferenced* field_14; // +0x14
};

class CEventVehicleDamage : public CEventEditableResponse { // vtable 0x8a50a4
public:
    ~CEventVehicleDamage();
    int GetEventPriority();
    int Vfunc3();
    float Vfunc12();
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
    CReferenced* field_c; // +0xc
};

class CEventVehicleHitAndRun : public CEvent { // vtable 0x8a4a54
public:
    ~CEventVehicleHitAndRun();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    float Vfunc12();
    CReferenced* field_c; // +0xc
    CReferenced* field_10; // +0x10
};

class CEventVehicleOnFire : public CEventEditableResponse { // vtable 0x8a4f3c
public:
    ~CEventVehicleOnFire();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    float Vfunc12();
    CReferenced* field_14; // +0x14
};

class CEventVehicleThreat : public CEventEditableResponse { // vtable 0x8a4d7c
public:
    ~CEventVehicleThreat();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    CReferenced* field_14; // +0x14
};

class CEventVehicleToSteal : public CEvent { // vtable 0x8a4cec
public:
    ~CEventVehicleToSteal();
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    CReferenced* field_c; // +0xc
};

class CEventCreatePartnerTask : public CEvent { // vtable 0x8b7354
public:
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    bool Vfunc5(void* p);
};

class CEventSoundQuiet : public CEventEditableResponse { // vtable 0x8b6ea4
public:
    int GetEventType();
    int GetEventPriority();
    int Vfunc3();
    void* Vfunc10();
    bool Vfunc15();
    float Vfunc12();
    void* field_14; // +0x14
    float field_18; // +0x18
};
