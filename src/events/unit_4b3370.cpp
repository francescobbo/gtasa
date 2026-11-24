// CEvent unit (units.txt row 0x4b3370-0x4b9905): the AI event classes (RTTI names).
// Trivial virtual overrides; slot names are placeholders (see include/Event.h).
#include "Event.h"
#include "EventEditableResponse.h"

class CEventGunShot : public CEventEditableResponse { // vtable 0x8a462c
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    void Vfunc8(void* p);
    void* Vfunc10();
    bool Vfunc15();
    void* field_14; // +0x14
};

class CEventVehicleCollision : public CEvent { // vtable 0x8a4674
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    bool Vfunc11(CEvent* other);
};

class CEventPedCollisionWithPed : public CEvent { // vtable 0x8a46bc
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
};

class CEventObjectCollision : public CEvent { // vtable 0x8a4704
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    bool Vfunc11(CEvent* other);
};

class CEventBuildingCollision : public CEvent { // vtable 0x8a4754
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    bool Vfunc15();
};

class CEventDraggedOutCar : public CEventEditableResponse { // vtable 0x8a47ac
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    void* Vfunc10();
    float Vfunc12();
    void* field_14; // +0x14
};

class CEventDamage : public CEventEditableResponse { // vtable 0x8a480c
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    float Vfunc12();
    bool Vfunc15();
};

class CEventDeath : public CEvent { // vtable 0x8a485c
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    bool Vfunc5(void* p);
};

class CEventDeadPed : public CEventEditableResponse { // vtable 0x8a48a4
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    void* Vfunc10();
    float Vfunc12();
    void* field_14; // +0x14
};

class CEventGroupEvent : public CEvent { // vtable 0x8a48ec
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    bool Vfunc5(void* p);
    float Vfunc12();
};

class CEventPotentialGetRunOver : public CEventEditableResponse { // vtable 0x8a4934
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    float Vfunc12();
};

class CEventPotentialWalkIntoVehicle : public CEventEditableResponse { // vtable 0x8a497c
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    bool Vfunc11(CEvent* other);
};

class CEventPotentialWalkIntoObject : public CEventEditableResponse { // vtable 0x8a49c4
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    bool Vfunc11(CEvent* other);
};

class CEventPotentialWalkIntoPed : public CEventEditableResponse { // vtable 0x8a4a0c
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    void* Vfunc10();
    char pad_14[0xc];
    void* field_20; // +0x20
};

class CEventVehicleHitAndRun : public CEvent { // vtable 0x8a4a54
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    float Vfunc12();
};

class CEventPedEnteredMyVehicle : public CEventEditableResponse { // vtable 0x8a4a9c
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    void* Vfunc10();
    float Vfunc12();
    void* field_14; // +0x14
};

class CEventRevived : public CEvent { // vtable 0x8a4ae4
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
};

class CEventChatPartner : public CEvent { // vtable 0x8a4b2c
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
};

class CEventSexyPed : public CEventEditableResponse { // vtable 0x8a4b74
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    void* Vfunc10();
    void* field_14; // +0x14
};

class CEventSexyVehicle : public CEvent { // vtable 0x8a4bbc
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
};

class CEventPedToChase : public CEvent { // vtable 0x8a4c04
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
};

class CEventPedToFlee : public CEvent { // vtable 0x8a4c4c
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
};

class CEventAttractor : public CEventEditableResponse { // vtable 0x8a4c94
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
};

class CEventVehicleToSteal : public CEvent { // vtable 0x8a4cec
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
};

class CEventVehicleThreat : public CEventEditableResponse { // vtable 0x8a4d7c
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
};

class CEventKnockOffBike : public CEvent { // vtable 0x8a4dc4
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    bool Vfunc7();
    float Vfunc12();
};

class CEventGunAimedAt : public CEventEditableResponse { // vtable 0x8a4e1c
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    void* Vfunc10();
    void* field_14; // +0x14
};

class CEventScriptCommand : public CEvent { // vtable 0x8a4e64
public:
    int Vfunc1();
    int Vfunc3();
};

class CEventInAir : public CEvent { // vtable 0x8a4eac
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
};

class CEventVehicleDied : public CEvent { // vtable 0x8a4ef4
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
};

class CEventLeaderEnteredCarAsDriver : public CEventEditableResponse { // vtable 0x8a3a44
public:
    bool Vfunc11(CEvent* other);
};

class CEventLeaderExitedCarAsDriver : public CEventEditableResponse { // vtable 0x8a53ec
public:
    bool Vfunc11(CEvent* other);
};

class CEventLeaderQuitEnteringCarAsDriver : public CEvent { // vtable 0x8b967c
public:
    bool Vfunc11(CEvent* other);
};

class CEventVehicleOnFire : public CEventEditableResponse { // vtable 0x8a4f3c
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    float Vfunc12();
};

class CEventHitByWaterCannon : public CEvent { // vtable 0x8a4f84
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    float Vfunc12();
};

class CEventInWater : public CEvent { // vtable 0x8a4fcc
public:
    CEventInWater(float f);
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    float field_c; // +0xc, ctor argument
};

class CEventStuckInAir : public CEvent { // vtable 0x8a5014
public:
    int Vfunc1();
    int Vfunc3();
    bool Vfunc15();
};

class CEventCopCarBeingStolen : public CEvent { // vtable 0x8a505c
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
};

class CEventVehicleDamage : public CEventEditableResponse { // vtable 0x8a50a4
public:
    int Vfunc2();
    int Vfunc3();
    float Vfunc12();
};

class CEventSpecial : public CEventEditableResponse { // vtable 0x8a50ec
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    bool Vfunc5(void* p);
};

class CEventGotKnockedOverByCar : public CEventEditableResponse { // vtable 0x8a5134
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    float Vfunc12();
};

class CEventCarUpsideDown : public CEvent { // vtable 0x8a517c
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
};

class CEventPotentialWalkIntoFire : public CEventEditableResponse { // vtable 0x8a51c4
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
};

class CEventFireNearby : public CEventEditableResponse { // vtable 0x8a520c
public:
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    bool Vfunc11(CEvent* other);
};

// 0x4b3ec0
int CEventGunShot::Vfunc1() { return 15; }

// 0x4b3ed0
int CEventGunShot::Vfunc3() { return 0; }

// 0x4b3ee0
void* CEventGunShot::Vfunc10() { return field_14; }

// 0x4b3f20
bool CEventGunShot::Vfunc15() { return true; }

// 0x4b3f30
int CEventGunShot::Vfunc2() { return 35; }

// 0x4b4060
void CEventGunShot::Vfunc8(void* p) {}

// 0x4b4120
int CEventVehicleCollision::Vfunc1() { return 1; }

// 0x4b4130
int CEventVehicleCollision::Vfunc3() { return 0; }

// 0x4b4140
int CEventVehicleCollision::Vfunc2() { return 58; }

// 0x4b41b0
bool CEventVehicleCollision::Vfunc11(CEvent* other) { return true; }

// 0x4b4270
int CEventPedCollisionWithPed::Vfunc1() { return 2; }

// 0x4b4280
int CEventPedCollisionWithPed::Vfunc3() { return 0; }

// 0x4b4290
int CEventPedCollisionWithPed::Vfunc2() { return 60; }

// 0x4b45a0
int CEventObjectCollision::Vfunc1() { return 5; }

// 0x4b45b0
int CEventObjectCollision::Vfunc3() { return 0; }

// 0x4b45c0
int CEventObjectCollision::Vfunc2() { return 57; }

// 0x4b46f0
bool CEventObjectCollision::Vfunc11(CEvent* other) { return true; }

// 0x4b47a0
int CEventBuildingCollision::Vfunc1() { return 6; }

// 0x4b47b0
int CEventBuildingCollision::Vfunc3() { return 0; }

// 0x4b47c0
bool CEventBuildingCollision::Vfunc15() { return true; }

// 0x4b47d0
int CEventBuildingCollision::Vfunc2() { return 59; }

// 0x4b4ad0
int CEventDraggedOutCar::Vfunc1() { return 7; }

// 0x4b4ae0
int CEventDraggedOutCar::Vfunc3() { return 0; }

// 0x4b4af0
void* CEventDraggedOutCar::Vfunc10() { return field_14; }

// 0x4b4b00
float CEventDraggedOutCar::Vfunc12() { return 100.0f; }

// 0x4b4b10
int CEventDraggedOutCar::Vfunc2() { return 40; }

// 0x4b5140
int CEventDamage::Vfunc1() { return 9; }

// 0x4b5150
int CEventDamage::Vfunc3() { return 0; }

// 0x4b5160
float CEventDamage::Vfunc12() { return 55.0f; }

// 0x4b5170
bool CEventDamage::Vfunc15() { return true; }

// 0x4b5180
int CEventDamage::Vfunc2() { return 65; }

// 0x4b5650
int CEventDeath::Vfunc1() { return 10; }

// 0x4b5660
int CEventDeath::Vfunc3() { return 0; }

// 0x4b5670
int CEventDeath::Vfunc2() { return 73; }

// 0x4b56b0
bool CEventDeath::Vfunc5(void* p) { return true; }

// 0x4b5750
int CEventDeadPed::Vfunc1() { return 11; }

// 0x4b5760
int CEventDeadPed::Vfunc3() { return 0; }

// 0x4b5770
void* CEventDeadPed::Vfunc10() { return field_14; }

// 0x4b5780
float CEventDeadPed::Vfunc12() { return 60.0f; }

// 0x4b5790
int CEventDeadPed::Vfunc2() { return 15; }

// 0x4b5860
int CEventGroupEvent::Vfunc1() { return 47; }

// 0x4b5870
int CEventGroupEvent::Vfunc3() { return 0; }

// 0x4b5880
float CEventGroupEvent::Vfunc12() { return 100.0f; }

// 0x4b5890
int CEventGroupEvent::Vfunc2() { return 41; }

// 0x4b5900
bool CEventGroupEvent::Vfunc5(void* p) { return false; }

// 0x4b5a40
int CEventPotentialGetRunOver::Vfunc1() { return 12; }

// 0x4b5a50
int CEventPotentialGetRunOver::Vfunc3() { return 0; }

// 0x4b5a80
float CEventPotentialGetRunOver::Vfunc12() { return 100.0f; }

// 0x4b5a90
int CEventPotentialGetRunOver::Vfunc2() { return 51; }

// 0x4b5bd0
int CEventPotentialWalkIntoVehicle::Vfunc1() { return 56; }

// 0x4b5be0
int CEventPotentialWalkIntoVehicle::Vfunc3() { return 0; }

// 0x4b5bf0
int CEventPotentialWalkIntoVehicle::Vfunc2() { return 29; }

// 0x4b5e00
bool CEventPotentialWalkIntoVehicle::Vfunc11(CEvent* other) { return true; }

// 0x4b5e90
int CEventPotentialWalkIntoObject::Vfunc1() { return 44; }

// 0x4b5ea0
int CEventPotentialWalkIntoObject::Vfunc3() { return 0; }

// 0x4b5eb0
int CEventPotentialWalkIntoObject::Vfunc2() { return 27; }

// 0x4b5f20
bool CEventPotentialWalkIntoObject::Vfunc11(CEvent* other) { return true; }

// 0x4b5fb0
int CEventPotentialWalkIntoPed::Vfunc1() { return 13; }

// 0x4b5fc0
int CEventPotentialWalkIntoPed::Vfunc3() { return 0; }

// 0x4b5fd0
void* CEventPotentialWalkIntoPed::Vfunc10() { return field_20; }

// 0x4b5fe0
int CEventPotentialWalkIntoPed::Vfunc2() { return 28; }

// 0x4b6250
int CEventVehicleHitAndRun::Vfunc1() { return 14; }

// 0x4b6260
int CEventVehicleHitAndRun::Vfunc3() { return 0; }

// 0x4b6290
float CEventVehicleHitAndRun::Vfunc12() { return 100.0f; }

// 0x4b62a0
int CEventVehicleHitAndRun::Vfunc2() { return 14; }

// 0x4b63a0
int CEventPedEnteredMyVehicle::Vfunc1() { return 17; }

// 0x4b63b0
int CEventPedEnteredMyVehicle::Vfunc3() { return 0; }

// 0x4b63c0
void* CEventPedEnteredMyVehicle::Vfunc10() { return field_14; }

// 0x4b63d0
float CEventPedEnteredMyVehicle::Vfunc12() { return 60.0f; }

// 0x4b63e0
int CEventPedEnteredMyVehicle::Vfunc2() { return 39; }

// 0x4b64d0
int CEventRevived::Vfunc1() { return 18; }

// 0x4b64e0
int CEventRevived::Vfunc3() { return 0; }

// 0x4b64f0
int CEventRevived::Vfunc2() { return 74; }

// 0x4b65a0
int CEventChatPartner::Vfunc1() { return 19; }

// 0x4b65b0
int CEventChatPartner::Vfunc3() { return 0; }

// 0x4b65c0
int CEventChatPartner::Vfunc2() { return 5; }

// 0x4b66d0
int CEventSexyPed::Vfunc1() { return 20; }

// 0x4b66e0
int CEventSexyPed::Vfunc3() { return 0; }

// 0x4b66f0
void* CEventSexyPed::Vfunc10() { return field_14; }

// 0x4b6700
int CEventSexyPed::Vfunc2() { return 4; }

// 0x4b68e0
int CEventSexyVehicle::Vfunc1() { return 21; }

// 0x4b68f0
int CEventSexyVehicle::Vfunc3() { return 0; }

// 0x4b6900
int CEventSexyVehicle::Vfunc2() { return 3; }

// 0x4b6a00
int CEventPedToChase::Vfunc1() { return 25; }

// 0x4b6a10
int CEventPedToChase::Vfunc3() { return 0; }

// 0x4b6a20
int CEventPedToChase::Vfunc2() { return 1; }

// 0x4b6b10
int CEventPedToFlee::Vfunc1() { return 26; }

// 0x4b6b20
int CEventPedToFlee::Vfunc3() { return 0; }

// 0x4b6b30
int CEventPedToFlee::Vfunc2() { return 2; }

// 0x4b6c40
int CEventAttractor::Vfunc1() { return 27; }

// 0x4b6c50
int CEventAttractor::Vfunc3() { return 0; }

// 0x4b6c60
int CEventAttractor::Vfunc2() { return 0; }

// 0x4b6f40
int CEventVehicleToSteal::Vfunc1() { return 28; }

// 0x4b6f50
int CEventVehicleToSteal::Vfunc3() { return 0; }

// 0x4b6f60
int CEventVehicleToSteal::Vfunc2() { return 7; }

// 0x4b74e0
int CEventVehicleThreat::Vfunc1() { return 30; }

// 0x4b74f0
int CEventVehicleThreat::Vfunc3() { return 0; }

// 0x4b7500
int CEventVehicleThreat::Vfunc2() { return 19; }

// 0x4b75c0
int CEventKnockOffBike::Vfunc1() { return 8; }

// 0x4b75d0
int CEventKnockOffBike::Vfunc3() { return 0; }

// 0x4b75e0
float CEventKnockOffBike::Vfunc12() { return 60.0f; }

// 0x4b75f0
int CEventKnockOffBike::Vfunc2() { return 70; }

// 0x4b7f50
bool CEventKnockOffBike::Vfunc7() { return true; }

// 0x4b7fd0
int CEventGunAimedAt::Vfunc1() { return 31; }

// 0x4b7fe0
int CEventGunAimedAt::Vfunc3() { return 0; }

// 0x4b7ff0
void* CEventGunAimedAt::Vfunc10() { return field_14; }

// 0x4b8000
int CEventGunAimedAt::Vfunc2() { return 50; }

// 0x4b8300
int CEventScriptCommand::Vfunc1() { return 32; }

// 0x4b8310
int CEventScriptCommand::Vfunc3() { return 0; }

// 0x4b85c0
int CEventInAir::Vfunc1() { return 33; }

// 0x4b85d0
int CEventInAir::Vfunc3() { return 0; }

// 0x4b85e0
int CEventInAir::Vfunc2() { return 61; }

// 0x4b8660
int CEventVehicleDied::Vfunc1() { return 35; }

// 0x4b8670
int CEventVehicleDied::Vfunc3() { return 0; }

// 0x4b8680
int CEventVehicleDied::Vfunc2() { return 72; }

// 0x4b87e0
bool CEventLeaderEnteredCarAsDriver::Vfunc11(CEvent* other) { return true; }

// 0x4b8870
bool CEventLeaderExitedCarAsDriver::Vfunc11(CEvent* other) { return true; }

// 0x4b8940
bool CEventLeaderQuitEnteringCarAsDriver::Vfunc11(CEvent* other) { return true; }

// 0x4b8a40
int CEventVehicleOnFire::Vfunc1() { return 79; }

// 0x4b8a50
int CEventVehicleOnFire::Vfunc3() { return 0; }

// 0x4b8a60
float CEventVehicleOnFire::Vfunc12() { return 60.0f; }

// 0x4b8a70
int CEventVehicleOnFire::Vfunc2() { return 54; }

// 0x4b8be0
int CEventHitByWaterCannon::Vfunc1() { return 64; }

// 0x4b8bf0
int CEventHitByWaterCannon::Vfunc3() { return 0; }

// 0x4b8c00
float CEventHitByWaterCannon::Vfunc12() { return 55.0f; }

// 0x4b8c10
int CEventHitByWaterCannon::Vfunc2() { return 64; }

// 0x4b8c80
CEventInWater::CEventInWater(float f) : field_c(f) {}

// 0x4b8ca0
int CEventInWater::Vfunc1() { return 66; }

// 0x4b8cb0
int CEventInWater::Vfunc3() { return 0; }

// 0x4b8cc0
int CEventInWater::Vfunc2() { return 62; }

// 0x4b8e10
int CEventStuckInAir::Vfunc1() { return 93; }

// 0x4b8e20
int CEventStuckInAir::Vfunc3() { return 0; }

// 0x4b8e30
bool CEventStuckInAir::Vfunc15() { return true; }

// 0x4b90e0
int CEventCopCarBeingStolen::Vfunc1() { return 16; }

// 0x4b90f0
int CEventCopCarBeingStolen::Vfunc3() { return 0; }

// 0x4b9100
int CEventCopCarBeingStolen::Vfunc2() { return 38; }

// 0x4b9280
int CEventVehicleDamage::Vfunc3() { return 0; }

// 0x4b9290
float CEventVehicleDamage::Vfunc12() { return 55.0f; }

// 0x4b92a0
int CEventVehicleDamage::Vfunc2() { return 49; }

// 0x4b9440
int CEventSpecial::Vfunc1() { return 42; }

// 0x4b9450
int CEventSpecial::Vfunc3() { return 0; }

// 0x4b9460
bool CEventSpecial::Vfunc5(void* p) { return true; }

// 0x4b9470
int CEventSpecial::Vfunc2() { return 52; }

// 0x4b9500
int CEventGotKnockedOverByCar::Vfunc1() { return 43; }

// 0x4b9510
int CEventGotKnockedOverByCar::Vfunc3() { return 0; }

// 0x4b9520
float CEventGotKnockedOverByCar::Vfunc12() { return 55.0f; }

// 0x4b9530
int CEventGotKnockedOverByCar::Vfunc2() { return 37; }

// 0x4b9660
int CEventCarUpsideDown::Vfunc1() { return 45; }

// 0x4b9670
int CEventCarUpsideDown::Vfunc3() { return 0; }

// 0x4b9680
int CEventCarUpsideDown::Vfunc2() { return 18; }

// 0x4b9800
int CEventPotentialWalkIntoFire::Vfunc1() { return 46; }

// 0x4b9810
int CEventPotentialWalkIntoFire::Vfunc3() { return 0; }

// 0x4b9820
int CEventPotentialWalkIntoFire::Vfunc2() { return 31; }

// 0x4b9880
int CEventFireNearby::Vfunc1() { return 59; }

// 0x4b9890
int CEventFireNearby::Vfunc3() { return 0; }

// 0x4b98a0
int CEventFireNearby::Vfunc2() { return 17; }

// 0x4b9900
bool CEventFireNearby::Vfunc11(CEvent* other) { return true; }
