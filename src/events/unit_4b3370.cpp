// CEvent unit (units.txt row 0x4b3370-0x4b9905): the AI event classes (RTTI names).
// Trivial virtual overrides, ctors and dtors; slot names are placeholders (see include/Event.h).
#include "Event.h"
#include "EventEditableResponse.h"
#include "Referenced.h"
#include "Pool.h"
extern float g_d0d074; // 0xd0d074
char Func_4c5610(CEvent*); // 0x4c5610
class CUnk_4ba135;
extern CUnk_4ba135* g_c018c4; // 0xc018c4
void Func_4b3a70(); // 0x4b3a70
void Func_4b3c00(); // 0x4b3c00

// Three floats copied as a unit (ctor arguments by reference); placeholder name.
struct Vec3 {
    float x, y, z;
};

extern int g_c0fd74; // 0xc0fd74, copied into CEventDeath by its one-argument ctor

// Placeholder for objects the events own: the dtors only show a virtual-dtor call (`delete p`).
class COwned {
public:
    virtual ~COwned();
};

class CEventGunShot : public CEventEditableResponse { // vtable 0x8a462c
public:
    ~CEventGunShot();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    void Vfunc8(void* p);
    void* Vfunc10();
    bool Vfunc15();
    CReferenced* field_14; // +0x14
};

class CEventVehicleCollision : public CEvent { // vtable 0x8a4674
public:
    ~CEventVehicleCollision();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    bool Vfunc11(CEvent* other);
    char pad_c[0x8];
    CReferenced* field_14; // +0x14
};

class CEventPedCollisionWithPed : public CEvent { // vtable 0x8a46bc
public:
    ~CEventPedCollisionWithPed();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    bool Vfunc11(CEvent*);
    char pad_c[0x8];
    CReferenced* field_14; // +0x14
};

class CEventObjectCollision : public CEvent { // vtable 0x8a4704
public:
    ~CEventObjectCollision();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    bool Vfunc11(CEvent* other);
    char pad_c[0x8];
    CReferenced* field_14; // +0x14
};

class CEventBuildingCollision : public CEvent { // vtable 0x8a4754
public:
    ~CEventBuildingCollision();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    bool Vfunc15();
    char pad_c[0x8];
    CReferenced* field_14; // +0x14
};

class CEventDraggedOutCar : public CEventEditableResponse { // vtable 0x8a47ac
public:
    ~CEventDraggedOutCar();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    void* Vfunc10();
    float Vfunc12();
    CReferenced* field_14; // +0x14
    CReferenced* field_18; // +0x18
};

class CEventDamage : public CEventEditableResponse { // vtable 0x8a480c
public:
    ~CEventDamage();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    float Vfunc12();
    bool Vfunc15();
    CReferenced* field_14; // +0x14
};

class CEventDeath : public CEvent { // vtable 0x8a485c
public:
    ~CEventDeath();
    CEventDeath(bool b);
    CEventDeath(bool b, int n);
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    bool Vfunc5(void* p);
    bool field_c; // +0xc, ctor argument
    char pad_d[0x3];
    int field_10; // +0x10, ctor argument or g_c0fd74
};

class CEventDeadPed : public CEventEditableResponse { // vtable 0x8a48a4
public:
    ~CEventDeadPed();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    void* Vfunc10();
    float Vfunc12();
    CReferenced* field_14; // +0x14
};

class CEventGroupEvent : public CEvent { // vtable 0x8a48ec
public:
    ~CEventGroupEvent();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    bool Vfunc5(void* p);
    float Vfunc12();
    CReferenced* field_c; // +0xc
    COwned* field_10; // +0x10, deleted in the dtor
};

class CEventPotentialGetRunOver : public CEventEditableResponse { // vtable 0x8a4934
public:
    ~CEventPotentialGetRunOver();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    float Vfunc12();
    CReferenced* field_14; // +0x14
};

class CEventPotentialWalkIntoVehicle : public CEventEditableResponse { // vtable 0x8a497c
public:
    ~CEventPotentialWalkIntoVehicle();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    bool Vfunc11(CEvent* other);
    CReferenced* field_14; // +0x14
};

class CEventPotentialWalkIntoObject : public CEventEditableResponse { // vtable 0x8a49c4
public:
    ~CEventPotentialWalkIntoObject();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    bool Vfunc11(CEvent* other);
    CReferenced* field_14; // +0x14
};

class CEventPotentialWalkIntoPed : public CEventEditableResponse { // vtable 0x8a4a0c
public:
    ~CEventPotentialWalkIntoPed();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    void* Vfunc10();
    bool Vfunc11(CEvent*);
    char pad_14[0xc];
    CReferenced* field_20; // +0x20
};

class CEventVehicleHitAndRun : public CEvent { // vtable 0x8a4a54
public:
    ~CEventVehicleHitAndRun();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    float Vfunc12();
    CReferenced* field_c; // +0xc
    CReferenced* field_10; // +0x10
};

class CEventPedEnteredMyVehicle : public CEventEditableResponse { // vtable 0x8a4a9c
public:
    ~CEventPedEnteredMyVehicle();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    void* Vfunc10();
    float Vfunc12();
    CReferenced* field_14; // +0x14
    CReferenced* field_18; // +0x18
};

class CEventRevived : public CEvent { // vtable 0x8a4ae4
public:
    ~CEventRevived();
    CEventRevived();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
};

class CEventChatPartner : public CEvent { // vtable 0x8a4b2c
public:
    ~CEventChatPartner();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    char pad_c[0x4];
    CReferenced* field_10; // +0x10
};

class CEventSexyPed : public CEventEditableResponse { // vtable 0x8a4b74
public:
    ~CEventSexyPed();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    void* Vfunc10();
    CReferenced* field_14; // +0x14
};

class CEventSexyVehicle : public CEvent { // vtable 0x8a4bbc
public:
    ~CEventSexyVehicle();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    CReferenced* field_c; // +0xc
};

class CEventPedToChase : public CEvent { // vtable 0x8a4c04
public:
    ~CEventPedToChase();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    CReferenced* field_c; // +0xc
};

class CEventPedToFlee : public CEvent { // vtable 0x8a4c4c
public:
    ~CEventPedToFlee();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    CReferenced* field_c; // +0xc
};

class CEventAttractor : public CEventEditableResponse { // vtable 0x8a4c94
public:
    ~CEventAttractor();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    char pad_14[0x4];
    CReferenced* field_18; // +0x18
};

class CEventVehicleToSteal : public CEvent { // vtable 0x8a4cec
public:
    ~CEventVehicleToSteal();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    CReferenced* field_c; // +0xc
};

class CEventVehicleThreat : public CEventEditableResponse { // vtable 0x8a4d7c
public:
    ~CEventVehicleThreat();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    CReferenced* field_14; // +0x14
};

class CEventKnockOffBike : public CEvent { // vtable 0x8a4dc4
public:
    ~CEventKnockOffBike();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    bool Vfunc7();
    float Vfunc12();
    char pad_c[0x24];
    CReferenced* field_30; // +0x30
    char pad_34[0x4];
    CReferenced* field_38; // +0x38
};

class CEventGunAimedAt : public CEventEditableResponse { // vtable 0x8a4e1c
public:
    ~CEventGunAimedAt();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    void* Vfunc10();
    CReferenced* field_14; // +0x14
};

class CEventScriptCommand : public CEvent { // vtable 0x8a4e64
public:
    ~CEventScriptCommand();
    int Vfunc1();
    int Vfunc3();
    char pad_c[0x4];
    COwned* field_10; // +0x10, deleted in the dtor
};

class CEventInAir : public CEvent { // vtable 0x8a4eac
public:
    ~CEventInAir();
    CEventInAir();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
};

class CEventVehicleDied : public CEvent { // vtable 0x8a4ef4
public:
    ~CEventVehicleDied();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    CReferenced* field_c; // +0xc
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
    ~CEventVehicleOnFire();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    float Vfunc12();
    CReferenced* field_14; // +0x14
};

class CEventHitByWaterCannon : public CEvent { // vtable 0x8a4f84
public:
    ~CEventHitByWaterCannon();
    CEventHitByWaterCannon(const Vec3& a, const Vec3& b);
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    float Vfunc12();
    Vec3 field_c; // +0xc, ctor argument
    Vec3 field_18; // +0x18, ctor argument
};

class CEventInWater : public CEvent { // vtable 0x8a4fcc
public:
    CEventInWater(float f);
    ~CEventInWater();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    bool Vfunc11(CEvent*);
    float field_c; // +0xc, ctor argument
};

class CEventStuckInAir : public CEvent { // vtable 0x8a5014
public:
    ~CEventStuckInAir();
    int Vfunc1();
    int Vfunc3();
    bool Vfunc15();
    CReferenced* field_c; // +0xc
};

class CEventCopCarBeingStolen : public CEvent { // vtable 0x8a505c
public:
    ~CEventCopCarBeingStolen();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    CReferenced* field_c; // +0xc
    CReferenced* field_10; // +0x10
};

class CEventVehicleDamage : public CEventEditableResponse { // vtable 0x8a50a4
public:
    ~CEventVehicleDamage();
    int Vfunc2();
    int Vfunc3();
    float Vfunc12();
    CReferenced* field_14; // +0x14
    CReferenced* field_18; // +0x18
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
    ~CEventGotKnockedOverByCar();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    float Vfunc12();
    CReferenced* field_14; // +0x14
};

class CEventCarUpsideDown : public CEvent { // vtable 0x8a517c
public:
    ~CEventCarUpsideDown();
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    CReferenced* field_c; // +0xc
};

class CEventPotentialWalkIntoFire : public CEventEditableResponse { // vtable 0x8a51c4
public:
    ~CEventPotentialWalkIntoFire();
    CEventPotentialWalkIntoFire(const Vec3& v, float f, int n);
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    Vec3 field_14; // +0x14, ctor argument
    float field_20; // +0x20, ctor argument
    float field_24; // +0x24, from field_20 in 3 steps, +0.35
    int field_28; // +0x28, ctor argument
};

class CEventFireNearby : public CEventEditableResponse { // vtable 0x8a520c
public:
    ~CEventFireNearby();
    CEventFireNearby(const Vec3& v);
    int Vfunc1();
    int Vfunc2();
    int Vfunc3();
    bool Vfunc11(CEvent* other);
    Vec3 field_14; // +0x14, ctor argument
};

class CEventAcquaintancePed : public CEventEditableResponse { // vtable 0x8a4d34
public:
    ~CEventAcquaintancePed();
    CReferenced* field_14; // +0x14
};

class CUnk_4ba135 { // placeholder: class unknown (row 0x4ba135)
public:
    void Func_4c0e60(int a0);
    void Func_4c1060(int a0, int a1, float a2, float a3);
    void Func_4bd340(); // 0x4bd340
    bool Func_4ba140(int a0);
    void Func_4ba1b0(int a0, char a1);
    int field_0; // +0x0
    PoolFlags* field_4; // +0x4
    char pad_8[0x20];
    int field_28; // +0x28
    int field_2c; // +0x2c
    float field_30; // +0x30
    float field_34; // +0x34
};

class CUnk_4b3370 { // placeholder: class unknown (row 0x4b3370)
public:
    CUnk_4b3370* Func_4b4bf0(int a0, float a1, int a2, int a3, char a4);
    float Func_4b3420();
    bool Func_4b5430(CUnk_4b3370* p0);
    int field_0; // +0x0
    float field_4; // +0x4
    int field_8; // +0x8
    int field_c; // +0xc
    char field_10; // +0x10
    char pad_11[0x3];
    int field_14; // +0x14
    char pad_18[0x4];
    int field_1c; // +0x1c
    char pad_20[0x18];
    float field_38; // +0x38
    float field_3c; // +0x3c
};

class CUnk_4b3370_2 { // placeholder: class unknown (row 0x4b3370)
public:
    bool Func_4b3c90();
    int Func_4b33e0();
    char pad_0[0xc];
    char field_c; // +0xc
    char pad_d[0x1];
    short field_e; // +0xe
    char pad_10[0x30];
    char field_40; // +0x40
};

class CUnk_4ba135_2 { // placeholder: class unknown (row 0x4ba135)
public:
    unsigned char Func_4ba160(int a0);
    void Func_4ba180(int a0, char a1);
    char pad_0[0x4];
    unsigned char* field_4; // +0x4
};

// 0x4b3370
bool CEvent::Vfunc11(CEvent* p0) { int r0 = p0->Vfunc2(); return Vfunc2() >= r0; }

// 0x4b33e0
int CUnk_4b3370_2::Func_4b33e0() {
    if (field_40 && field_c) {
        return 1;
    }
    return 0;
}

// 0x4b3420
float CUnk_4b3370::Func_4b3420() { return field_3c + field_38; }

// 0x4b36b0
int Func_4b36b0() {
    if (0.20000000298023224 <= g_d0d074) {
        return 1;
    }
    return 0;
}

// 0x4b3720 target: ??0CEvent@@QAE@XZ

// 0x4b3740
bool CEvent::Vfunc5(void* p0) { return true; }

// 0x4b3750
bool CEvent::Vfunc6(void* p0) { return true; }

// 0x4b3760
bool CEvent::Vfunc15() { return false; }

// 0x4b3770 target: ??1CEvent@@UAE@XZ

struct CEntityRefs_4b3 {
    void CleanUpOldReference(void** ptr); // 0x568cf0
};
struct CEventDel_4b3 {
    virtual void DeletingDtor(unsigned flags);
};
extern char gPedEvents_b12728[8][0xc];      // 0xb12728
extern char gVehicleEvents_b12788[8][0x10]; // 0xb12788
// scripted ped events (8 of 0xc at 0xb12728: ped, event, id): references dropped, events deleted
// 0x4b3a70
void Func_4b3a70() {
    for (int i = 0; i < 8; i++) {
        void** ped = (void**)gPedEvents_b12728[i];
        if (*ped) {
            ((CEntityRefs_4b3*)*ped)->CleanUpOldReference(ped);
            *ped = 0;
        }
        CEventDel_4b3** ev = (CEventDel_4b3**)(gPedEvents_b12728[i] + 4);
        if (*ev)
            (*ev)->DeletingDtor(1);
        *ev = 0;
        *(int*)(gPedEvents_b12728[i] + 8) = -1;
    }
}

// scripted vehicle events (8 of 0x10 at 0xb12788: vehicle, -, event, id)
// 0x4b3c00
void Func_4b3c00() {
    for (int i = 0; i < 8; i++) {
        void** veh = (void**)gVehicleEvents_b12788[i];
        if (*veh) {
            ((CEntityRefs_4b3*)*veh)->CleanUpOldReference(veh);
            *veh = 0;
        }
        CEventDel_4b3** ev = (CEventDel_4b3**)(gVehicleEvents_b12788[i] + 8);
        if (*ev)
            (*ev)->DeletingDtor(1);
        *ev = 0;
        *(int*)(gVehicleEvents_b12788[i] + 0xc) = -1;
    }
}

// 0x4b3c50
CEventEditableResponse::CEventEditableResponse() : field_c(true), field_e(200), field_10(-1) {}

// 0x4b3c80 target: ??1CEventEditableResponse@@UAE@XZ

// 0x4b3c90
bool CUnk_4b3370_2::Func_4b3c90() { return 200 != field_e; }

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

// 0x4b3f40
CEventGunShot::~CEventGunShot() { if (field_14) field_14->RemoveReference(&field_14); }

// 0x4b4060
void CEventGunShot::Vfunc8(void* p) {}

// 0x4b4120
int CEventVehicleCollision::Vfunc1() { return 1; }

// 0x4b4130
int CEventVehicleCollision::Vfunc3() { return 0; }

// 0x4b4140
int CEventVehicleCollision::Vfunc2() { return 58; }

// 0x4b4150
CEventVehicleCollision::~CEventVehicleCollision() { if (field_14) field_14->RemoveReference(&field_14); }

// 0x4b41b0
bool CEventVehicleCollision::Vfunc11(CEvent* other) { return true; }

// 0x4b4270
int CEventPedCollisionWithPed::Vfunc1() { return 2; }

// 0x4b4280
int CEventPedCollisionWithPed::Vfunc3() { return 0; }

// 0x4b4290
int CEventPedCollisionWithPed::Vfunc2() { return 60; }

// 0x4b42a0
CEventPedCollisionWithPed::~CEventPedCollisionWithPed() { if (field_14) field_14->RemoveReference(&field_14); }

// 0x4b4300
bool CEventPedCollisionWithPed::Vfunc11(CEvent* p0) {
    if (Func_4c5610(p0)) {
        return true;
    }
    int r0 = p0->Vfunc2();
    return Vfunc2() >= r0;
}

// 0x4b45a0
int CEventObjectCollision::Vfunc1() { return 5; }

// 0x4b45b0
int CEventObjectCollision::Vfunc3() { return 0; }

// 0x4b45c0
int CEventObjectCollision::Vfunc2() { return 57; }

// 0x4b45d0
CEventObjectCollision::~CEventObjectCollision() { if (field_14) field_14->RemoveReference(&field_14); }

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

// 0x4b47e0
CEventBuildingCollision::~CEventBuildingCollision() { if (field_14) field_14->RemoveReference(&field_14); }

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

// 0x4b4b20
CEventDraggedOutCar::~CEventDraggedOutCar() { if (field_18) field_18->RemoveReference(&field_18); if (field_14) field_14->RemoveReference(&field_14); }

// 0x4b4bf0
CUnk_4b3370* CUnk_4b3370::Func_4b4bf0(int a0, float a1, int a2, int a3, char a4) { field_4 = a1; field_0 = a0; field_8 = a3; field_c = a2; field_10 = a4; return this; }

// 0x4b4c20
void Func_4b4c20() {}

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

// 0x4b5190
CEventDamage::~CEventDamage() { if (field_14) field_14->RemoveReference(&field_14); }

// 0x4b5430
bool CUnk_4b3370::Func_4b5430(CUnk_4b3370* p0) {
    if (field_14 == p0->field_14 && field_1c == p0->field_1c) {
        return true;
    }
    return false;
}

// 0x4b5620 target: ??0CEventDeath@@QAE@_N@Z
CEventDeath::CEventDeath(bool b) : field_c(b), field_10(g_c0fd74) {}

// 0x4b5650
int CEventDeath::Vfunc1() { return 10; }

// 0x4b5660
int CEventDeath::Vfunc3() { return 0; }

// 0x4b5670
int CEventDeath::Vfunc2() { return 73; }

// 0x4b5680 target: ??0CEventDeath@@QAE@_NH@Z
CEventDeath::CEventDeath(bool b, int n) : field_c(b), field_10(n) {}

// 0x4b56b0
bool CEventDeath::Vfunc5(void* p) { return true; }

// 0x4b56c0
CEventDeath::~CEventDeath() {}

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

// 0x4b57a0
CEventDeadPed::~CEventDeadPed() { if (field_14) field_14->RemoveReference(&field_14); }

// 0x4b5860
int CEventGroupEvent::Vfunc1() { return 47; }

// 0x4b5870
int CEventGroupEvent::Vfunc3() { return 0; }

// 0x4b5880
float CEventGroupEvent::Vfunc12() { return 100.0f; }

// 0x4b5890
int CEventGroupEvent::Vfunc2() { return 41; }

// 0x4b58a0
CEventGroupEvent::~CEventGroupEvent() { if (field_c) field_c->RemoveReference(&field_c); delete field_10; }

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

// 0x4b5aa0
CEventPotentialGetRunOver::~CEventPotentialGetRunOver() { if (field_14) field_14->RemoveReference(&field_14); }

// 0x4b5bd0
int CEventPotentialWalkIntoVehicle::Vfunc1() { return 56; }

// 0x4b5be0
int CEventPotentialWalkIntoVehicle::Vfunc3() { return 0; }

// 0x4b5bf0
int CEventPotentialWalkIntoVehicle::Vfunc2() { return 29; }

// 0x4b5c00
CEventPotentialWalkIntoVehicle::~CEventPotentialWalkIntoVehicle() { if (field_14) field_14->RemoveReference(&field_14); }

// 0x4b5e00
bool CEventPotentialWalkIntoVehicle::Vfunc11(CEvent* other) { return true; }

// 0x4b5e90
int CEventPotentialWalkIntoObject::Vfunc1() { return 44; }

// 0x4b5ea0
int CEventPotentialWalkIntoObject::Vfunc3() { return 0; }

// 0x4b5eb0
int CEventPotentialWalkIntoObject::Vfunc2() { return 27; }

// 0x4b5ec0
CEventPotentialWalkIntoObject::~CEventPotentialWalkIntoObject() { if (field_14) field_14->RemoveReference(&field_14); }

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

// 0x4b5ff0
CEventPotentialWalkIntoPed::~CEventPotentialWalkIntoPed() { if (field_20) field_20->RemoveReference(&field_20); }

// 0x4b61a0
bool CEventPotentialWalkIntoPed::Vfunc11(CEvent* p0) {
    if (Func_4c5610(p0)) {
        return true;
    }
    int r0 = p0->Vfunc2();
    return Vfunc2() >= r0;
}

// 0x4b6250
int CEventVehicleHitAndRun::Vfunc1() { return 14; }

// 0x4b6260
int CEventVehicleHitAndRun::Vfunc3() { return 0; }

// 0x4b6290
float CEventVehicleHitAndRun::Vfunc12() { return 100.0f; }

// 0x4b62a0
int CEventVehicleHitAndRun::Vfunc2() { return 14; }

// 0x4b62b0
CEventVehicleHitAndRun::~CEventVehicleHitAndRun() { if (field_10) field_10->RemoveReference(&field_10); if (field_c) field_c->RemoveReference(&field_c); }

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

// 0x4b63f0
CEventPedEnteredMyVehicle::~CEventPedEnteredMyVehicle() { if (field_14) field_14->RemoveReference(&field_14); if (field_18) field_18->RemoveReference(&field_18); }

// 0x4b64b0
CEventRevived::CEventRevived() {}

// 0x4b64d0
int CEventRevived::Vfunc1() { return 18; }

// 0x4b64e0
int CEventRevived::Vfunc3() { return 0; }

// 0x4b64f0
int CEventRevived::Vfunc2() { return 74; }

// 0x4b6500
CEventRevived::~CEventRevived() {}

// 0x4b65a0
int CEventChatPartner::Vfunc1() { return 19; }

// 0x4b65b0
int CEventChatPartner::Vfunc3() { return 0; }

// 0x4b65c0
int CEventChatPartner::Vfunc2() { return 5; }

// 0x4b65d0
CEventChatPartner::~CEventChatPartner() { if (field_10) field_10->RemoveReference(&field_10); }

// 0x4b66d0
int CEventSexyPed::Vfunc1() { return 20; }

// 0x4b66e0
int CEventSexyPed::Vfunc3() { return 0; }

// 0x4b66f0
void* CEventSexyPed::Vfunc10() { return field_14; }

// 0x4b6700
int CEventSexyPed::Vfunc2() { return 4; }

// 0x4b6710
CEventSexyPed::~CEventSexyPed() { if (field_14) field_14->RemoveReference(&field_14); }

// 0x4b68e0
int CEventSexyVehicle::Vfunc1() { return 21; }

// 0x4b68f0
int CEventSexyVehicle::Vfunc3() { return 0; }

// 0x4b6900
int CEventSexyVehicle::Vfunc2() { return 3; }

// 0x4b6910
CEventSexyVehicle::~CEventSexyVehicle() { if (field_c) field_c->RemoveReference(&field_c); }

// 0x4b6a00
int CEventPedToChase::Vfunc1() { return 25; }

// 0x4b6a10
int CEventPedToChase::Vfunc3() { return 0; }

// 0x4b6a20
int CEventPedToChase::Vfunc2() { return 1; }

// 0x4b6a30
CEventPedToChase::~CEventPedToChase() { if (field_c) field_c->RemoveReference(&field_c); }

// 0x4b6b10
int CEventPedToFlee::Vfunc1() { return 26; }

// 0x4b6b20
int CEventPedToFlee::Vfunc3() { return 0; }

// 0x4b6b30
int CEventPedToFlee::Vfunc2() { return 2; }

// 0x4b6b40
CEventPedToFlee::~CEventPedToFlee() { if (field_c) field_c->RemoveReference(&field_c); }

// 0x4b6c40
int CEventAttractor::Vfunc1() { return 27; }

// 0x4b6c50
int CEventAttractor::Vfunc3() { return 0; }

// 0x4b6c60
int CEventAttractor::Vfunc2() { return 0; }

// 0x4b6c70
CEventAttractor::~CEventAttractor() { if (field_18) field_18->RemoveReference(&field_18); }

// 0x4b6f40
int CEventVehicleToSteal::Vfunc1() { return 28; }

// 0x4b6f50
int CEventVehicleToSteal::Vfunc3() { return 0; }

// 0x4b6f60
int CEventVehicleToSteal::Vfunc2() { return 7; }

// 0x4b6f70
CEventVehicleToSteal::~CEventVehicleToSteal() { if (field_c) field_c->RemoveReference(&field_c); }

// 0x4b7100
CEventAcquaintancePed::~CEventAcquaintancePed() { if (field_14) field_14->RemoveReference(&field_14); }

// 0x4b74e0
int CEventVehicleThreat::Vfunc1() { return 30; }

// 0x4b74f0
int CEventVehicleThreat::Vfunc3() { return 0; }

// 0x4b7500
int CEventVehicleThreat::Vfunc2() { return 19; }

// 0x4b7510
CEventVehicleThreat::~CEventVehicleThreat() { if (field_14) field_14->RemoveReference(&field_14); }

// 0x4b75c0
int CEventKnockOffBike::Vfunc1() { return 8; }

// 0x4b75d0
int CEventKnockOffBike::Vfunc3() { return 0; }

// 0x4b75e0
float CEventKnockOffBike::Vfunc12() { return 60.0f; }

// 0x4b75f0
int CEventKnockOffBike::Vfunc2() { return 70; }

// 0x4b7760
CEventKnockOffBike::~CEventKnockOffBike() { if (field_38) field_38->RemoveReference(&field_38); if (field_30) field_30->RemoveReference(&field_30); }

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

// 0x4b8010
CEventGunAimedAt::~CEventGunAimedAt() { if (field_14) field_14->RemoveReference(&field_14); }

// 0x4b8300
int CEventScriptCommand::Vfunc1() { return 32; }

// 0x4b8310
int CEventScriptCommand::Vfunc3() { return 0; }

// 0x4b8320
CEventScriptCommand::~CEventScriptCommand() { delete field_10; }

// 0x4b85a0
CEventInAir::CEventInAir() {}

// 0x4b85c0
int CEventInAir::Vfunc1() { return 33; }

// 0x4b85d0
int CEventInAir::Vfunc3() { return 0; }

// 0x4b85e0
int CEventInAir::Vfunc2() { return 61; }

// 0x4b85f0
CEventInAir::~CEventInAir() {}

// 0x4b8660
int CEventVehicleDied::Vfunc1() { return 35; }

// 0x4b8670
int CEventVehicleDied::Vfunc3() { return 0; }

// 0x4b8680
int CEventVehicleDied::Vfunc2() { return 72; }

// 0x4b8690
CEventVehicleDied::~CEventVehicleDied() { if (field_c) field_c->RemoveReference(&field_c); }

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

// 0x4b8a80
CEventVehicleOnFire::~CEventVehicleOnFire() { if (field_14) field_14->RemoveReference(&field_14); }

// 0x4b8ba0
CEventHitByWaterCannon::CEventHitByWaterCannon(const Vec3& a, const Vec3& b) : field_c(a), field_18(b) {}

// 0x4b8be0
int CEventHitByWaterCannon::Vfunc1() { return 64; }

// 0x4b8bf0
int CEventHitByWaterCannon::Vfunc3() { return 0; }

// 0x4b8c00
float CEventHitByWaterCannon::Vfunc12() { return 55.0f; }

// 0x4b8c10
int CEventHitByWaterCannon::Vfunc2() { return 64; }

// 0x4b8c20
CEventHitByWaterCannon::~CEventHitByWaterCannon() {}

// 0x4b8c80
CEventInWater::CEventInWater(float f) : field_c(f) {}

// 0x4b8ca0
int CEventInWater::Vfunc1() { return 66; }

// 0x4b8cb0
int CEventInWater::Vfunc3() { return 0; }

// 0x4b8cc0
int CEventInWater::Vfunc2() { return 62; }

// 0x4b8cd0
CEventInWater::~CEventInWater() {}

// 0x4b8d40
bool CEventInWater::Vfunc11(CEvent* p0) {
    if (p0->Vfunc1() != 8) {
        if (p0->Vfunc1() != 9) {
            int r0 = p0->Vfunc1();
            if (r0 == 93 && field_c > 1.0f) {
                return true;
            }
            int r1 = p0->Vfunc2();
            return Vfunc2() >= r1;
        }
    }
    return true;
}

// 0x4b8e10
int CEventStuckInAir::Vfunc1() { return 93; }

// 0x4b8e20
int CEventStuckInAir::Vfunc3() { return 0; }

// 0x4b8e30
bool CEventStuckInAir::Vfunc15() { return true; }

// 0x4b8e40
CEventStuckInAir::~CEventStuckInAir() { if (field_c) field_c->RemoveReference(&field_c); }

// 0x4b90e0
int CEventCopCarBeingStolen::Vfunc1() { return 16; }

// 0x4b90f0
int CEventCopCarBeingStolen::Vfunc3() { return 0; }

// 0x4b9100
int CEventCopCarBeingStolen::Vfunc2() { return 38; }

// 0x4b9110
CEventCopCarBeingStolen::~CEventCopCarBeingStolen() { if (field_c) field_c->RemoveReference(&field_c); if (field_10) field_10->RemoveReference(&field_10); }

// 0x4b9280
int CEventVehicleDamage::Vfunc3() { return 0; }

// 0x4b9290
float CEventVehicleDamage::Vfunc12() { return 55.0f; }

// 0x4b92a0
int CEventVehicleDamage::Vfunc2() { return 49; }

// 0x4b92b0
CEventVehicleDamage::~CEventVehicleDamage() { if (field_14) field_14->RemoveReference(&field_14); if (field_18) field_18->RemoveReference(&field_18); }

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

// 0x4b9540
CEventGotKnockedOverByCar::~CEventGotKnockedOverByCar() { if (field_14) field_14->RemoveReference(&field_14); }

// 0x4b9660
int CEventCarUpsideDown::Vfunc1() { return 45; }

// 0x4b9670
int CEventCarUpsideDown::Vfunc3() { return 0; }

// 0x4b9680
int CEventCarUpsideDown::Vfunc2() { return 18; }

// 0x4b9690
CEventCarUpsideDown::~CEventCarUpsideDown() { if (field_c) field_c->AddReference(&field_c); } // sic: adds a reference instead of removing it

// 0x4b9770
CEventPotentialWalkIntoFire::CEventPotentialWalkIntoFire(const Vec3& v, float f, int n) : field_14(v), field_20(f), field_28(n) {
    if (f < 1.0f) field_24 = 0.7f;
    else if (f < 2.0f) field_24 = 1.0f;
    else field_24 = 1.5f;
    field_24 += 0.35f;
}

// 0x4b9800
int CEventPotentialWalkIntoFire::Vfunc1() { return 46; }

// 0x4b9810
int CEventPotentialWalkIntoFire::Vfunc3() { return 0; }

// 0x4b9820
int CEventPotentialWalkIntoFire::Vfunc2() { return 31; }

// 0x4b9830
CEventPotentialWalkIntoFire::~CEventPotentialWalkIntoFire() {}

// 0x4b9840
CEventFireNearby::CEventFireNearby(const Vec3& v) : field_14(v) {}

// 0x4b9880
int CEventFireNearby::Vfunc1() { return 59; }

// 0x4b9890
int CEventFireNearby::Vfunc3() { return 0; }

// 0x4b98a0
int CEventFireNearby::Vfunc2() { return 17; }

// 0x4b98b0
CEventFireNearby::~CEventFireNearby() {}

// 0x4b9900
bool CEventFireNearby::Vfunc11(CEvent* other) { return true; }

// Scalar deleting dtors. The exe has them after this row (0x4bd420-0x4bf690, row unit_4ba135),
// but they come from the vtables this file emits (ctors and dtors here), so they are matched here.
// 0x4ba140
bool CUnk_4ba135::Func_4ba140(int a0) { return field_4[a0].free; }

// 0x4ba160
unsigned char CUnk_4ba135_2::Func_4ba160(int a0) { return field_4[a0] & 127; }

// 0x4ba180
void CUnk_4ba135_2::Func_4ba180(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x4ba1b0
void CUnk_4ba135::Func_4ba1b0(int a0, char a1) { field_4[a0].id = a1; }

// 0x4ba430
void Func_4ba430() { Func_4b3a70(); }

// 0x4ba560
void Func_4ba560() { Func_4b3c00(); }

// 0x4bd3d0
void Func_4bd3d0() { g_c018c4->Func_4bd340(); }

// 0x4bd420 target: ??_GCEventEditableResponse@@UAEPAXI@Z

// 0x4bd760 target: ??_GCEventGunShot@@UAEPAXI@Z

// 0x4bd800 target: ??_GCEventVehicleCollision@@UAEPAXI@Z

// 0x4bd8a0 target: ??_GCEventPedCollisionWithPed@@UAEPAXI@Z

// 0x4bd940 target: ??_GCEventObjectCollision@@UAEPAXI@Z

// 0x4bd9e0 target: ??_GCEventBuildingCollision@@UAEPAXI@Z

// 0x4bda80 target: ??_GCEventDraggedOutCar@@UAEPAXI@Z

// 0x4bdd70 target: ??_GCEventDamage@@UAEPAXI@Z

// 0x4bdeb0 target: ??_GCEventDeath@@UAEPAXI@Z

// 0x4bdf00 target: ??_GCEventDeadPed@@UAEPAXI@Z

// 0x4bdfa0 target: ??_GCEventGroupEvent@@UAEPAXI@Z

// 0x4be050 target: ??_GCEventPotentialGetRunOver@@UAEPAXI@Z

// 0x4be0f0 target: ??_GCEventPotentialWalkIntoVehicle@@UAEPAXI@Z

// 0x4be190 target: ??_GCEventPotentialWalkIntoObject@@UAEPAXI@Z

// 0x4be230 target: ??_GCEventPotentialWalkIntoPed@@UAEPAXI@Z

// 0x4be2d0 target: ??_GCEventVehicleHitAndRun@@UAEPAXI@Z

// 0x4be380 target: ??_GCEventPedEnteredMyVehicle@@UAEPAXI@Z

// 0x4be430 target: ??_GCEventRevived@@UAEPAXI@Z

// 0x4be480 target: ??_GCEventChatPartner@@UAEPAXI@Z

// 0x4be520 target: ??_GCEventSexyPed@@UAEPAXI@Z

// 0x4be5c0 target: ??_GCEventSexyVehicle@@UAEPAXI@Z

// 0x4be660 target: ??_GCEventPedToChase@@UAEPAXI@Z

// 0x4be700 target: ??_GCEventPedToFlee@@UAEPAXI@Z

// 0x4be7a0 target: ??_GCEventAttractor@@UAEPAXI@Z

// 0x4be840 target: ??_GCEventVehicleToSteal@@UAEPAXI@Z

// 0x4be8e0 target: ??_GCEventAcquaintancePed@@UAEPAXI@Z

// 0x4be980 target: ??_GCEventVehicleThreat@@UAEPAXI@Z

// 0x4bea20 target: ??_GCEventKnockOffBike@@UAEPAXI@Z

// 0x4bead0 target: ??_GCEventGunAimedAt@@UAEPAXI@Z

// 0x4beb70 target: ??_GCEventScriptCommand@@UAEPAXI@Z

// 0x4bec60 target: ??_GCEventInAir@@UAEPAXI@Z

// 0x4becb0 target: ??_GCEventVehicleDied@@UAEPAXI@Z

// 0x4bed50 target: ??_GCEventVehicleOnFire@@UAEPAXI@Z

// 0x4bedf0 target: ??_GCEventHitByWaterCannon@@UAEPAXI@Z

// 0x4bee40 target: ??_GCEventInWater@@UAEPAXI@Z

// 0x4bee90 target: ??_GCEventStuckInAir@@UAEPAXI@Z

// 0x4bef30 target: ??_GCEventCopCarBeingStolen@@UAEPAXI@Z

// 0x4befe0 target: ??_GCEventVehicleDamage@@UAEPAXI@Z

// 0x4bf0e0 target: ??_GCEventGotKnockedOverByCar@@UAEPAXI@Z

// 0x4bf180 target: ??_GCEventCarUpsideDown@@UAEPAXI@Z

// 0x4bf220 target: ??_GCEventPotentialWalkIntoFire@@UAEPAXI@Z

// 0x4bf320 target: ??_GCEventFireNearby@@UAEPAXI@Z

// 0x4c0bb0 target: ??_GCEvent@@UAEPAXI@Z

// 0x4c0e60
void CUnk_4ba135::Func_4c0e60(int a0) { field_0 = a0; }

// 0x4c1060
void CUnk_4ba135::Func_4c1060(int a0, int a1, float a2, float a3) { field_30 = a2; field_28 = a0; field_34 = a3; field_2c = a1; }
