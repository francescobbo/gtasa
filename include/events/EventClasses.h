#pragma once
#include <stddef.h>
#include "EventEditableResponse.h"
#include "Entity.h"
#include "Vector.h"
#include "DamageCalc.h"
class CVehicle;
class CPed;
class CObject;
class Interior_c;
struct InteriorInfo_t;
class CEntity;
class C2dEffect;
// Event classes derived from CEvent / CEventEditableResponse (RTTI names; vtable addresses in comments).
// One declaration per class, unified from the per-unit declarations of the bulk lifters
// (tools/lowhang). Members are only what matched code proves; slot names: see the base headers.
class CTask;
class CEventAcquaintancePed : public CEventEditableResponse { // vtable 0x8a4d34
public:
    CEventAcquaintancePed(CPed* ped); // 0x4b7090
    ~CEventAcquaintancePed(); // 0x4b7100
    // the original builds it in a stack buffer and calls ctor and dtor out of line (Entity/Ped/PedIntelligenceCore.cpp)
    void* Func_4b7090(CPed* ped);
    void Func_4b7100();
    bool AffectsPed(void* ped);            // 0x4b72b0
    bool AffectsPedGroup(CPedGroup* group);     // 0x4b71e0
    bool TakesPriorityOver(CEvent* other); // 0x4b7160
    int GetLifeTime();
    CEntity* GetSourceEntity();
    bool CanBeInterruptedBySameEvent();
    CPed* m_AcquaintancePed; // +0x14 (gta-reversed, by use)
};

class CEventAcquaintancePedDislike : public CEventAcquaintancePed { // vtable 0x8b77cc
public:
    CEventAcquaintancePedDislike(CPed* ped) : CEventAcquaintancePed(ped) {}
    ~CEventAcquaintancePedDislike() {}
    int GetEventType();
    int GetEventPriority();
    CEvent* CloneEditable();
};

class CEventAcquaintancePedHate : public CEventAcquaintancePed { // vtable 0x8a2194
public:
    CEventAcquaintancePedHate(CPed* ped) : CEventAcquaintancePed(ped) {} // inlined: the base ctor, then the vtable store (0x43c1f0)
    ~CEventAcquaintancePedHate() {}                                             // inlined: vtable store, then the base dtor (out-of-line copy 0x422110)
    CEvent* CloneEditable();                                                    // 0x422130
    int GetEventType();
    int GetEventPriority();
};

class CEventAcquaintancePedHateBadlyLit : public CEventAcquaintancePed { // vtable 0x8b7814
public:
    CEventAcquaintancePedHateBadlyLit(CPed* ped, int time, CVector* pos); // 0x61b440, inline definition in AcquaintancePedHateBadlyLitInline.h
    CEvent* CloneEditable();                                                     // 0x61b4d0
    ~CEventAcquaintancePedHateBadlyLit() {}                                      // inlined; out-of-line copy 0x61b4b0
    int GetEventType();
    int GetEventPriority();
    bool CanBeInterruptedBySameEvent();
    bool AffectsPed(void* ped); // 0x4b7310
    int m_startTimeInMs;               // +0x18 a time (gta-reversed, by use)
    CVector m_point;           // +0x1c a position (gta-reversed, by use)
};

class CEventAcquaintancePedLike : public CEventAcquaintancePed { // vtable 0x8b7784
public:
    CEventAcquaintancePedLike(CPed* ped) : CEventAcquaintancePed(ped) {}
    ~CEventAcquaintancePedLike() {}
    int GetEventType();
    int GetEventPriority();
    CEvent* CloneEditable();
};

class CEventAcquaintancePedRespect : public CEventAcquaintancePed { // vtable 0x8b773c
public:
    CEventAcquaintancePedRespect(CPed* ped) : CEventAcquaintancePed(ped) {}
    ~CEventAcquaintancePedRespect() {}
    int GetEventType();
    int GetEventPriority();
    CEvent* CloneEditable();
};

class CEventAreaCodes : public CEvent { // vtable 0x8a52e4
public:
    CEventAreaCodes(CPed* ped); // 0x4b9b80
    // declared before the dtor: the Itanium key function (Events/CEvent.cpp redefines the dtor inline)
    CEvent* Clone();            // 0x4c0a90
    ~CEventAreaCodes();         // 0x4b9c00
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* ped); // 0x4b9c60
    bool TakesPriorityOver(CEvent*);
    CPed* field_c; // +0xc (a reference)
};

// is the 2d effect one of the entity's model's effects of type 3? (Android CEventAttractor::IsEffectActive, a static member there)
bool EventAttractorIsEffectActive(CEntity* entity, C2dEffect* effect); // 0x4b6cd0

class CEventAttractor : public CEventEditableResponse { // vtable 0x8a4c94
public:
    CEventAttractor(C2dEffect* effect, CEntity* entity, bool b); // 0x4b6bc0
    ~CEventAttractor();                     // 0x4b6c70
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* ped);             // 0x4b6d20
    CEvent* CloneEditable();                // 0x4c0170
    C2dEffect* m_2dEffect;                    // +0x14 the attractor's 2d effect (type byte +0x34, position at +0)
    CEntity* m_entity;                      // +0x18 the entity holding it (gta-reversed, by use)
    bool m_bAvoidLookingAtAttractor;                          // +0x1c (gta-reversed, by use)
};

class CEventBuildingCollision : public CEvent { // vtable 0x8a4754
public:
    CEventBuildingCollision(short piece, float impulse, CEntity* building, float* a, float* b, int mode); // 0x4b4700
    ~CEventBuildingCollision();
    // the original builds it in a stack buffer and calls ctor and dtor out of line (Entity/Ped/PedIntelligenceCore.cpp)
    void* Func_4b4700(short piece, float imp, CEntity* e, CVector* n, CVector* p, short mode);
    void Func_4b47e0();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool CanBeInterruptedBySameEvent();
    short m_pieceType;                         // +0xc piece (Clone passes it to the ctor's 1st argument) (gta-reversed, by use)
    short m_moveState;                         // +0xe mode (1 = ignored by AffectsPed/the response) (gta-reversed, by use)
    float m_damageIntensity;                        // +0x10 impulse (gta-reversed, by use)
    CEvent* Clone();                       // 0x4bf8b0
    bool AffectsPed(void* p);              // 0x4b4870
    bool TakesPriorityOver(CEvent* other); // 0x4b4840
    bool IsHeadOnFor(CPed* ped);           // 0x4b49d0 the normal (+0x18, flattened) against the ped's forward
    CEntity* m_building;                 // +0x14 the building (a reference) (gta-reversed, by use)
    float m_impactNormal[3];                     // +0x18 (the ctor's 4th argument, copied) (gta-reversed, by use)
    float m_impactPos[3];                     // +0x24 (5th) (gta-reversed, by use)
};

class CEventCarUpsideDown : public CEvent { // vtable 0x8a517c
public:
    CEventCarUpsideDown(CVehicle* veh); // 0x4b9600
    ~CEventCarUpsideDown(); // 0x4b9690
    // the original builds it in a stack buffer and calls ctor and dtor out of line (Tasks/TaskTypes/DrivePointRouteAndSeatTasks.cpp)
    void Func_4b9600(CVehicle* veh);
    void Func_4b9690();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    CEvent* Clone();          // 0x4c0820
    bool AffectsPed(void* p); // 0x4b96f0
    CVehicle* m_vehicle;     // +0xc (gta-reversed, by use)
};

class CEventChatPartner : public CEvent { // vtable 0x8a4b2c
public:
    CEventChatPartner(bool leader, CEntity* partner); // 0x4b6540
    ~CEventChatPartner();                             // 0x4b65d0
    CEvent* Clone();          // 0x4bfed0
    bool AffectsPed(void* p); // 0x4b6630
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool m_IsLeadSpeaker; // +0xc gta-reversed (by use: the ctor's leader argument, passed on by Clone)
    char pad_d[0x3];      // +0xd
    CEntity* m_Partner; // +0x10 (gta-reversed, by use)
};

class CEventCopCarBeingStolen : public CEvent { // vtable 0x8a505c
public:
    CEventCopCarBeingStolen(CPed* ped, CVehicle* vehicle); // 0x4b9060
    ~CEventCopCarBeingStolen(); // 0x4b9110
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    CEvent* Clone();          // 0x4c06b0
    bool AffectsPed(void* p); // 0x4b9180
    CPed* m_hijacker;            // +0xc
    CVehicle* m_vehicle;       // +0x10 (gta-reversed, by use)
};

class CEventDamage : public CEventEditableResponse { // vtable 0x8a480c
public:
    CEventDamage(CEntity* by, unsigned time, int weapon, int piece, unsigned char dir, bool a, bool b); // 0x4b5070
    CEventDamage(const CEventDamage& other);                                                                // 0x4baf60 response cleared, then 0x4b51f0
    void From(const CEventDamage& other);                                                                   // 0x4b51f0 copies the fields (name from behaviour)
    CEventDamage& operator=(const CEventDamage& other);                                                     // 0x4bafd0
    void ChooseAnim(int* out);                                                                             // 0x4b5460 an anim choice from the weapon and body part
    void Func_4b5590(int* out);                                                                             // 0x4b5590
    bool Func_4b5430(CEvent* other);                                                                        // 0x4b5430 (4c95e0: other is the handler's current damage event)
    void Func_4bb5c0(CPed* ped);                                                                            // 0x4bb5c0
    void ComputeDeathAnim(CPed* ped, int a);                                                                     // 0x4bb600 (gta-reversed, by behaviour)
    void ComputeDamageAnim(CPed* ped, int a);                                                                     // 0x4bbb40 (gta-reversed, by behaviour)
    ~CEventDamage();                       // 0x4b5190
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    float GetLocalSoundLevel();
    bool CanBeInterruptedBySameEvent();
    bool AffectsPed(void* p);               // 0x4bb140
    bool AffectsPedGroup(CPedGroup* p);          // 0x4bb470
    bool IsCriminalEvent();                 // 0x4b52c0
    void ReportCriminalEvent(CPed* p);      // 0x4baff0
    CEntity* GetSourceEntity();                // 0x4b52a0
    bool TakesPriorityOver(CEvent* other);  // 0x4b5330
    float Func_4b3420();                    // 0x4b3420 health lost + armour lost (response +0x38, +0x3c)
    __declspec(noinline) int HasKilledPed(); // 0x4b33e0 the response's field_8 and the editable response's flag (see Events/CEvent.cpp)
    void Func_4c1060(int group, int id, float a, float b); // 0x4c1060 stores +0x28, +0x2c, +0x30, +0x34 (no caller)
    unsigned Func_4c0fb0(); // 0x4c0fb0 returns m_nStartTime
    CEntity* Func_4c0fc0(); // 0x4c0fc0 returns m_pSourceEntity
    char Func_4c0fd0(); // 0x4c0fd0 reads the low byte of m_weaponType
    int Func_4c0fe0(); // 0x4c0fe0 returns m_pedPieceType
    unsigned char Func_4c0ff0(); // 0x4c0ff0 returns m_ucDirection
    bool Func_4c1000(); // 0x4c1000 reads m_bFallDown
    int Func_4c1010(); // 0x4c1010 returns m_nAnimGroup
    int Func_4c1020(); // 0x4c1020 returns m_nAnimID
    float Func_4c1030(); // 0x4c1030 returns m_fAnimBlend
    float Func_4c1040(); // 0x4c1040 returns m_fAnimSpeed
    bool Func_4c1050(); // 0x4c1050 reads m_bAnimAdded
    void Func_4c1080(); // 0x4c1080 sets m_bAnimAdded
    bool DoInformVehicleOccupants(CPed* p); // 0x4b5310
    CEvent* CloneEditable();                // 0x4bde10
    CEntity* m_pSourceEntity;                  // +0x14 (gta-reversed, by use)
    unsigned m_nStartTime;                      // +0x18 time (gta-reversed, by use)
    int m_weaponType;                           // +0x1c weapon type (gta-reversed, by use)
    int m_pedPieceType;                           // +0x20 body part (gta-reversed, by use)
    unsigned char m_ucDirection;                 // +0x24 direction (0x4c3110) (gta-reversed, by use)
    unsigned char m_bJumpedOutOfMovingCar : 1;          // +0x25 ctor argument a (gta-reversed, by use)
    unsigned char m_bFallDown : 1; // (gta-reversed, by use)
    unsigned char m_bAnimAdded : 1; // (gta-reversed, by use)
    unsigned char m_bWitnessedInVehicle : 1; // ctor argument b (then set anyway) (gta-reversed, by use)
    unsigned char m_bStealthMode : 1; // (gta-reversed, by use)
    char pad_26[2];
    int m_nAnimGroup;    // +0x28 0 in the ctor (an anim group) (gta-reversed, by use)
    int m_nAnimID;    // +0x2c 0xbf in the ctor (an anim id) (gta-reversed, by use)
    float m_fAnimBlend;  // +0x30 8.0 in the ctor (gta-reversed, by use)
    float m_fAnimSpeed;  // +0x34 1.0 in the ctor (gta-reversed, by use)
    CDamageResponse response; // +0x38 the damage response (filled by 0x4bdb30)
};
typedef char CEventDamage_size_check[sizeof(CEventDamage) == 0x44 || sizeof(void*) != 4 ? 1 : -1];

class CEventDanger : public CEventEditableResponse { // vtable 0x8a5374
public:
    CEventDanger(CEntity* entity, float f); // 0x4ba010
    // declared before the dtor: the Itanium key function (Events/CEvent.cpp redefines the dtor inline)
    CEvent* CloneEditable();                    // 0x4c0b10
    ~CEventDanger();                        // 0x4ba0b0
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    CEntity* GetSourceEntity();       // 0x4ba110 the entity, or a vehicle's driver (+0x460)
    CEntity* m_dangerFrom;             // +0x14 a ped or a vehicle (see GetSourceEntity) (gta-reversed, by use)
    float m_dangerRadius;                // +0x18 (gta-reversed, by use)
    bool AffectsPed(void* ped);          // 0x4bd1e0
    bool AffectsPedGroup(CPedGroup* group);   // 0x4bd280
};

class CEventDeadPed : public CEventEditableResponse { // vtable 0x8a48a4
public:
    CEventDeadPed(CPed* ped, bool b, unsigned time); // 0x4b56d0
    ~CEventDeadPed();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    CEntity* GetSourceEntity();
    float GetLocalSoundLevel();
    bool AffectsPed(void* p); // 0x4bc3b0
    CEvent* CloneEditable();  // 0x4bf9e0
    CPed* m_ped;    // +0x14 (gta-reversed, by use)
    char field_18;           // +0x18 (ctor argument 2)
    char pad_19[3];
    unsigned m_deathTimeInMs; // +0x1c (ctor argument 3, a time) (gta-reversed, by use)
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
    bool m_bDrowning;    // +0xc, ctor argument (gta-reversed, by use)
    char pad_d[0x3];
    int m_deathTimeInMs; // +0x10, ctor argument or g_c0fd74 (gta-reversed, by use)
};

class CEventDontJoinPlayerGroup : public CEvent { // vtable 0x8b7e24
public:
    CEventDontJoinPlayerGroup(CPed* ref); // 0x625be0
    ~CEventDontJoinPlayerGroup();            // 0x625c40
    CPed* m_player;                       // +0xc (gta-reversed, by use)
    CEvent* Clone();                             // 0x625cc0
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* p);
};

class CEventDraggedOutCar : public CEventEditableResponse { // vtable 0x8a47ac
public:
    CEventDraggedOutCar(CEntity* veh, CEntity* ped, bool driver); // 0x4b4a40
    ~CEventDraggedOutCar(); // 0x4b4b20
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    CEntity* GetSourceEntity();
    float GetLocalSoundLevel();
    bool AffectsPed(void* p);      // 0x4b4b90
    bool AffectsPedGroup(CPedGroup* p); // 0x4b4bc0
    CEvent* CloneEditable();       // 0x4bf930
    CPed* m_CarJacker;            // +0x14 ped (gta-reversed, by use)
    CVehicle* m_Vehicle;          // +0x18 vehicle (gta-reversed, by use)
    bool m_IsDriverSeat;                 // +0x1c dragged from the driver's seat (gta-reversed, by use)
};

class CEventEscalator : public CEvent { // vtable 0x8b7a0c
public:
#ifdef CEVENTESCALATOR_CTOR_INLINE // units whose original inlines the ctor (Clone 0x61efb0, 0x623985); the out-of-line copy is in src/Events/EventPedReactionOverrides.cpp
    CEventEscalator() {} // out-of-line CEvent ctor, then the vtable store
#else
    CEventEscalator();   // 0x61ba80
#endif
    // 0x61f000: the implicit dtor's deleting form (out-of-line CEvent dtor 0x4b3770, then operator delete)
    CEvent* Clone();                        // 0x61efb0
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* ped);            // 0x4b9f80
    bool TakesPriorityOver(CEvent* other); // 0x4b9fe0
};

class CEventFireNearby : public CEventEditableResponse { // vtable 0x8a520c
public:
    ~CEventFireNearby();
    CEventFireNearby(const CVector& v);
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool TakesPriorityOver(CEvent* other);
    bool AffectsPed(void* p); // 0x4b98c0
    CEvent* CloneEditable();  // 0x4c08d0
    CVector m_position;         // +0x14, ctor argument (gta-reversed, by use)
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
    CEntity* GetSourceEntity();  // 0x4b95e0
    CEvent* CloneEditable();  // 0x4c0790
    CVehicle* m_KnockedOverByCar;   // +0x14 the vehicle that hit the ped (registered reference; GetSourceEntity reads its driver)
};

class CEventGroupEvent : public CEvent { // vtable 0x8a48ec
public:
    CEventGroupEvent(CPed* ped, CEvent* ev); // 0x4b5800
    ~CEventGroupEvent(); // 0x4b58a0
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* p);
    CEvent* Clone();                   // 0x4bfa70
    bool AffectsPedGroup(CPedGroup* group); // 0x4b5910
    float GetLocalSoundLevel();
    bool BaseEventTakesPriorityOverBaseEvent(CEvent* other); // 0x4b5930 (inner event type checks) (gta-reversed, by behaviour)
    CPed* field_c;                   // +0xc
    CEvent* m_GroupEvent;                // +0x10, deleted in the dtor (gta-reversed, by use)
};

class CEventGunAimedAt : public CEventEditableResponse { // vtable 0x8a4e1c
public:
    CEventGunAimedAt(CPed* ped);                       // 0x4b7f60
    static void Func_4b8110(CVehicle* veh, CPed* ped); // 0x4b8110 one for the driver and each passenger
    ~CEventGunAimedAt();                   // 0x4b8010
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    CEntity* GetSourceEntity();
    bool AffectsPed(void* p);              // 0x4bcba0
    bool IsCriminalEvent();                // 0x4b8280
    void ReportCriminalEvent(CPed* p);     // 0x4b82a0
    bool TakesPriorityOver(CEvent* other); // 0x4b8070
    CEvent* CloneEditable();               // 0x4c03d0
    CPed* m_AimedBy;                        // +0x14 (gta-reversed, by use)
};

class CEventGunShot : public CEventEditableResponse { // vtable 0x8a462c
public:
    CEventGunShot(CEntity* e, CVector a, CVector b, bool c); // 0x4b3e20
    ~CEventGunShot();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    void ReportCriminalEvent(CPed* p);
    CEntity* GetSourceEntity();
    bool CanBeInterruptedBySameEvent();
    bool AffectsPed(void* p);              // 0x4ba880
    bool IsCriminalEvent();                // 0x4b4040
    bool TakesPriorityOver(CEvent* other); // 0x4b3fa0
    float GetLocalSoundLevel();            // 0x4b3ef0
    CEvent* CloneEditable();               // 0x4bf690
    CEntity* m_firedBy;                 // +0x14 (gta-reversed, by use)
    CVector m_startPoint;                      // +0x18 (gta-reversed, by use)
    CVector m_endPoint;                      // +0x24 (gta-reversed, by use)
    bool m_bHasNoSound;                         // +0x30 (gta-reversed, by use)
};

class CEventGunShotWhizzedBy : public CEventGunShot { // vtable 0x8a5254
public:
    static float ms_fThresholdDist; // 0x9158ac (name: Android CEventGunShotWhizzedBy::ms_fThresholdDist)
    CEventGunShotWhizzedBy(CEntity* e, const CVector& a, const CVector& b, bool c); // 0x4b9910
    // declared before the dtor: the Itanium key function (Events/CEvent.cpp redefines the dtor inline)
    CEvent* CloneEditable();                                                            // 0x4c0920
    ~CEventGunShotWhizzedBy();                                                          // 0x4b9a10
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
    CEvent* CloneEditable();                // 0x61b770
    bool AffectsPed(void* ped);             // 0x4b8780 (ped->IsAlive() != 0)
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
};

class CEventHighAngerAtPlayer : public CEventEditableResponse { // vtable 0x8b797c
public:
    CEventHighAngerAtPlayer() {}            // 0x61b8c0
    ~CEventHighAngerAtPlayer();             // 0x61b8e0
    CEvent* CloneEditable();                // 0x61b910
    bool AffectsPed(void* ped);             // 0x4b87c0 (ped->IsAlive() != 0)
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
};

class CEventHitByWaterCannon : public CEvent { // vtable 0x8a4f84
public:
    ~CEventHitByWaterCannon();
    CEventHitByWaterCannon(const CVector& a, const CVector& b);
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    float GetLocalSoundLevel();
    CEvent* Clone();          // 0x4c05a0
    bool AffectsPed(void* p); // 0x4b8c30
    CVector m_point;          // +0xc, ctor argument (gta-reversed, by use)
    CVector m_moveSpeed;         // +0x18, ctor argument (gta-reversed, by use)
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
    ~CEventInWater(); // 0x4b8cd0
    CEventInWater(float f); // 0x4b8c80
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool TakesPriorityOver(CEvent*);
    CEvent* Clone();          // 0x4c05f0
    bool AffectsPed(void* p); // 0x4b8ce0
    float m_acceleration;            // +0xc, ctor argument (gta-reversed, by use)
};

class CEventInteriorUseInfo : public CEvent { // vtable 0x8bb384
public:
    CEventInteriorUseInfo(InteriorInfo_t* a, Interior_c* b, unsigned c, bool d); // 0x6a01d0
    ~CEventInteriorUseInfo();                                 // 0x6a0200
    bool IsValid(CPed* p);                                     // 0x4b8f60
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    CEvent* Clone(); // 0x6a0230
    bool AffectsPed(void* p);
    InteriorInfo_t* m_InteriorInfo;  // +0xc (gta-reversed, by use)
    Interior_c* m_Interior; // +0x10 (gta-reversed, by use)
    unsigned m_ActionAnimTime; // +0x14 (gta-reversed m_ActionAnimTime, uint32)
    bool m_LoopAction;  // +0x18 (gta-reversed, by use)
};

// Event type 88 (CEventSignalAtPed in gta-reversed, EVENT_SIGNAL_AT_PED; dispatch case 88 of the
// event handler). Layout only, from the response's reads: no vtable/ctor/RTTI for it in this exe
// (never instantiated here), so no size check.
class CEventSignalAtPed : public CEvent {
public:
    CPed* field_c;    // +0xc the ped to signal at
    int initial_pause;         // +0x10 initial pause
    bool play_anim_at_end;        // +0x14 play the anim at the end
};

class CEventKnockOffBike : public CEvent { // vtable 0x8a4dc4
public:
    CEventKnockOffBike();                                        // 0x4b7590
    CEventKnockOffBike(const CEventKnockOffBike& e);             // 0x4bc5e0 copy ctor
    CEventKnockOffBike* Set_4bc6b0(const CEventKnockOffBike* e); // 0x4bc6b0 copies e, returns this
    void Func_4b76d0(const CEventKnockOffBike* e);               // 0x4b76d0 copies e (the references taken last)
    bool SetPedSafePosition(CPed* ped);                                 // 0x4bc750 (gta-reversed, by behaviour)
    void SetPedOutCar(CPed* ped);                                 // 0x4b7850 (gta-reversed, by behaviour)
    int CalcForcesAndAnims(CPed* ped);                                  // 0x4b7910 an anim id (gta-reversed, by behaviour)
    ~CEventKnockOffBike();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool IsCriminalEvent();
    float GetLocalSoundLevel();
    CEventKnockOffBike(CEntity* bike, CVector* a, CVector* b, float f24, float f28, int c36,
                       unsigned char c34, int i2c, CEntity* ped, bool bit0, bool bit1); // 0x4b7600
    CVector field_c;                                                                        // +0xc
    CVector field_18;                                                                       // +0x18
    float field_24;                                                                         // +0x24
    float field_28;                                                                         // +0x28
    int field_2c;                                                                           // +0x2c
    CEvent* Clone();                                                                        // 0x4c0330
    bool AffectsPed(void* p);                                                               // 0x4b77d0
    void ReportCriminalEvent(CPed* p);                                                      // 0x4bcb40
    CEntity* field_30;                                                                  // +0x30
    unsigned char field_34;                                                                 // +0x34
    unsigned char field_35_b0 : 1, field_35_b1 : 1;                                         // +0x35
    signed char field_36;                                                                   // +0x36
    signed char field_37;                                                                   // +0x37 (movsx in 0x4b7850)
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
    bool AffectsPedGroup(CPedGroup* group); // 0x4b87f0
    CEvent* CloneEditable();           // 0x493b10
    ~CEventLeaderEnteredCarAsDriver(); // 0x493a90 reference cleanup, base dtor 0x4b3c80 (deleting dtor 0x493bb0: bit 0 frees the slot, CEvent::operator delete)
    CEntity* m_vehicle;             // +0x14 the vehicle (gta-reversed, by use)
};

class CEventLeaderEntryExit : public CEventAreaCodes { // vtable 0x8a2ab4
public:
#ifdef CEVENTLEADERENTRYEXIT_CTOR_OUT_OF_LINE
    CEventLeaderEntryExit(CPed* ped); // 0x440b90: the unit that has the out-of-line copy defines this macro
#else
    CEventLeaderEntryExit(CPed* ped) : CEventAreaCodes(ped) {} // inlined: vtable store after the base ctor call (0x440c00)
#endif
    ~CEventLeaderEntryExit() {} // ??_G 0x440c70 stores the vtable, then calls ~CEventAreaCodes
    int GetEventType();
    int GetLifeTime();
    CEvent* Clone();                   // 0x440c00
    bool AffectsPedGroup(CPedGroup* group); // 0x4b9d90
    bool TakesPriorityOver(CEvent* other);
    bool CanBeInterruptedBySameEvent();
};

class CEventLeaderExitedCarAsDriver : public CEventEditableResponse { // vtable 0x8a53ec
public:
    CEventLeaderExitedCarAsDriver() {} // 0x4c12b0
    ~CEventLeaderExitedCarAsDriver(); // the original deleting dtor stores this vtable and calls the base dtor
    CEvent* CloneEditable();           // 0x4c1300
    bool AffectsPedGroup(CPedGroup* p);     // 0x4b8880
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
    CEvent* Clone();                          // 0x65d990
    bool AffectsPedGroup(CPedGroup* p);            // 0x4b8910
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
    CEvent* Clone();                                   // 0x686130
    bool IsValid(CPed* p);                              // 0x4b8fe0
    class CVehicle* m_vehicle;                           // +0xc the vehicle (gta-reversed, by use)
    int m_leanAnimDurationInMs;                                     // +0x10 time (gta-reversed, by use)
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* p);
};

class CEventLowAngerAtPlayer : public CEventEditableResponse { // vtable 0x8b7934
public:
    CEventLowAngerAtPlayer() {}             // 0x61b7f0
    ~CEventLowAngerAtPlayer();              // 0x61b810
    CEvent* CloneEditable();                // 0x61b840
    bool AffectsPed(void* ped);             // 0x4b87a0 (ped->IsAlive() != 0)
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
};

class CEventNewGangMember : public CEvent { // vtable 0x8b7ddc
public:
    CEventNewGangMember(CEntity* ref);  // 0x625a00
    ~CEventNewGangMember();             // 0x625a60
    CEvent* Clone();                        // 0x625ae0
    CEntity* m_member;                   // +0xc (gta-reversed, by use)
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* p);
};

class CEventObjectCollision : public CEvent { // vtable 0x8a4704
public:
    bool IsHeadOnFor(CPed* ped); // 0x4b4680
    CEventObjectCollision(unsigned short piece, float impulse, CEntity* object,
                          CVector* normal, CVector* point, int mode); // 0x4b4500
    ~CEventObjectCollision();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool TakesPriorityOver(CEvent* other);
    unsigned short collision_piece;   // +0xc collision piece
    short m_moveState;            // +0xe mode (gta-reversed, by use)
    float m_damageIntensity;           // +0x10 impulse (gta-reversed, by use)
    CEvent* Clone();          // 0x4bf830
    bool AffectsPed(void* p); // 0x4b4630
    CEntity* m_object;    // +0x14 referenced object (gta-reversed, by use)
    CVector m_impactNormal;         // +0x18 collision normal (gta-reversed, by use)
    CVector m_impactPos;         // +0x24 collision point (gta-reversed, by use)
};
typedef char CEventObjectCollision_size_check[sizeof(CEventObjectCollision) == 0x30 || sizeof(void*) != 4 ? 1 : -1];

class CEventOnFire : public CEvent { // vtable 0x8b79c4
public:
    CEventOnFire() {}                       // 0x61b990 (the out-of-line CEvent ctor, then the vtable store)
    ~CEventOnFire() {}                      // 0x61b9b0
    CEvent* Clone();                        // 0x61b9e0
    bool AffectsPed(void* p); // 0x4b8950
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    float GetLocalSoundLevel();
};

class CEventPassObject : public CEvent { // vtable 0x8baa0c
public:
    CEventPassObject(CPed* e, bool b); // 0x686230
    ~CEventPassObject();                        // 0x6862b0
    CEvent* Clone();                            // 0x686330
    bool IsValid(CPed* p);                       // 0x4b9020
    CPed* m_giver;                // +0xc (gta-reversed, by use)
    bool m_dontPassObject;                              // +0x10 (gta-reversed, by use)
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* p);
};

class CEventPedCollisionWithPed : public CEvent { // vtable 0x8a46bc
public:
    CEventPedCollisionWithPed(short a, float b, CPed* ped, CVector* v1, CVector* v2, int c, int d); // 0x4b41c0
    ~CEventPedCollisionWithPed();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    CEvent* Clone();            // 0x4bf7b0
    bool AffectsPed(void* ped); // 0x4b4340
    bool TakesPriorityOver(CEvent*);
    short m_pieceType;         // +0xc (gta-reversed, by use)
    float m_damageIntensity;        // +0x10 (gta-reversed, by use)
    CPed* m_victim; // +0x14 the other ped (gta-reversed, by use)
    CVector m_collisionImpactVelocity;      // +0x18 (gta-reversed, by use)
    CVector m_collisionPos;      // +0x24 (gta-reversed, by use)
    short m_movestate;        // +0x30 (gta-reversed, by use)
    short m_victimMoveState;        // +0x32 (gta-reversed, by use)
};

class CEventPedCollisionWithPlayer : public CEventPedCollisionWithPed { // vtable 0x8b7664
public:
    CEventPedCollisionWithPlayer(short a, float b, CPed* ped, CVector* v1, CVector* v2, int c, int d); // 0x61aec0
    ~CEventPedCollisionWithPlayer();                                                                              // 0x61af00
    CEvent* Clone();                                                                                              // 0x61af20
    int GetEventType();
};

class CEventPedEnteredMyVehicle : public CEventEditableResponse { // vtable 0x8a4a9c
public:
    CEventPedEnteredMyVehicle(CEntity* ped, CEntity* veh, int seat); // 0x4b6320
    ~CEventPedEnteredMyVehicle();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    CEntity* GetSourceEntity();
    float GetLocalSoundLevel();
    bool AffectsPed(void* p); // 0x4b6460
    CEvent* CloneEditable();  // 0x4bfe00
    CEntity* m_PedThatEntered;    // +0x14 ped (gta-reversed, by use)
    CEntity* m_Vehicle;    // +0x18 vehicle (gta-reversed, by use)
    int field_1c;             // +0x1c seat
};

class CEventPedToChase : public CEvent { // vtable 0x8a4c04
public:
    CEventPedToChase(CPed* ped); // 0x4b69a0
    ~CEventPedToChase();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    CEvent* Clone();          // 0x4c0070
    bool AffectsPed(void* p); // 0x4b6a90
    CPed* m_PedToChase;     // +0xc (gta-reversed, by use)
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
    CEventPlayerCollisionWithPed(short a, float b, CPed* ped, CVector* v1, CVector* v2, int c, int d); // 0x61afe0
    ~CEventPlayerCollisionWithPed();                                                                              // 0x61b020
    CEvent* Clone();                                                                                              // 0x61b040
    int GetEventType();
};

class CEventPlayerCommandToGroup : public CEventEditableResponse { // vtable 0x8a532c
public:
    CEventPlayerCommandToGroup(int cmd, CPed* target); // 0x4b9dc0
    ~CEventPlayerCommandToGroup();                     // 0x4b9e60
    int GetLifeTime();
    bool AffectsPed(void* p);
    bool AffectsPedGroup(CPedGroup* group); // 0x4b9ec0
    CEntity* GetSourceEntity();
    bool TakesPriorityOver(CEvent* other);
    int field_14;  // +0x14 the command
    CPed* field_18; // +0x18
};

class CEventPlayerCommandToGroupAttack : public CEventPlayerCommandToGroup { // vtable 0x8b739c
public:
    CEventPlayerCommandToGroupAttack(CPed* target); // 0x6119b0 (command 0)
    ~CEventPlayerCommandToGroupAttack();                   // 0x6119d0
    CEvent* CloneEditable();                               // 0x6119f0
    bool AffectsPedGroup(CPedGroup* group);                     // 0x4b9f30
    int GetEventType();
    int GetEventPriority();
};

class CEventPlayerCommandToGroupGather : public CEventPlayerCommandToGroup { // vtable 0x8b7e6c
public:
#ifdef CEVENT_GATHER_OUT_OF_LINE // Events/EventNewGangMember.cpp: the original has the ctor and the dtor out of line
    CEventPlayerCommandToGroupGather(CPed* target); // 0x625dc0
    ~CEventPlayerCommandToGroupGather();           // 0x625de0
#else
    CEventPlayerCommandToGroupGather(CPed* target) : CEventPlayerCommandToGroup(2, target) {} // 0x625dc0
#endif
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
    CEntity* GetSourceEntity();  // 0x4b5a60
    CEvent* CloneEditable();  // 0x4bfb00
    CVehicle* m_RunOverBy;   // +0x14 (gta-reversed, by use)
};

class CEventPotentialWalkIntoFire : public CEventEditableResponse { // vtable 0x8a51c4
public:
    ~CEventPotentialWalkIntoFire();
    CEventPotentialWalkIntoFire(const CVector& v, float f, int n);
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* p); // 0x4bf270
    CEvent* CloneEditable();  // 0x4c08a0
    CVector m_firePos;         // +0x14, ctor argument (gta-reversed, by use)
    float m_fireSize;           // +0x20, ctor argument (gta-reversed, by use)
    float m_radius;           // +0x24, from field_20 in 3 steps, +0.35 (gta-reversed, by use)
    int m_moveState;             // +0x28, ctor argument (gta-reversed, by use)
};

class CEventPotentialWalkIntoObject : public CEventEditableResponse { // vtable 0x8a49c4
public:
    CEventPotentialWalkIntoObject(CObject* object, int moveState); // 0x4b5e10
    ~CEventPotentialWalkIntoObject();                              // 0x4b5ec0
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool TakesPriorityOver(CEvent* other);
    bool AffectsPed(void* p); // 0x4bc4e0
    CEvent* CloneEditable();  // 0x4bfc30
    CObject* m_object;    // +0x14
    int moveState;            // +0x18
};

class CEventPotentialWalkIntoPed : public CEventEditableResponse { // vtable 0x8a4a0c
public:
    ~CEventPotentialWalkIntoPed();          // 0x4b5ff0
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    CEventPotentialWalkIntoPed(CEntity* ped, CVector* pos, int moveState); // 0x4b5f30
    bool AffectsPed(void* ped);                                                // 0x4b6050
    CEvent* CloneEditable();                                                   // 0x4bfcd0
    CEntity* GetSourceEntity();
    bool TakesPriorityOver(CEvent*);
    CVector m_targetPoint;      // +0x14 (gta-reversed, by use)
    CEntity* m_ped; // +0x20 (gta-reversed, by use)
    int m_moveState;          // +0x24 (1: the event never applies, 0x4b6050) (gta-reversed, by use)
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
    CVehicle* m_vehicle;                                     // +0x14 (gta-reversed, by use)
    int m_moveState;                                               // +0x18 (gta-reversed, by use)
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
    ~CEventScriptCommand(); // 0x4b8320
    int GetEventType();
    int GetEventPriority(); // 0x4b8400
    int GetLifeTime();
    CEvent* Clone();                       // 0x4bec10
    bool AffectsPed(void* ped);            // 0x4b83d0
    bool TakesPriorityOver(CEvent* other); // 0x4b8490
    bool IsValid(CPed* p);                  // 0x4b8390
    virtual CTask* CloneScriptTask();      // 0x4b8370 slot 16: a copy of the task (or 0)
    CTask* GetTask() const { return m_task; } // inline getter (Android source); 0x4b2f70 calls it twice
    int m_primaryTaskIndex;                          // +0xc (gta-reversed, by use)
    CTask* m_task;                       // +0x10 the task, deleted in the dtor (gta-reversed, by use)
    bool m_affectsDeadPeds;                         // +0x14 (gta-reversed, by use)
};

class CEventScriptedAttractor : public CEventAttractor { // vtable 0x8b76f4
public:
#ifdef CEVENTSCRIPTEDATTRACTOR_OUT_OF_LINE
    CEventScriptedAttractor(C2dEffect* effect, CEntity* entity); // 0x61b0f0: the unit that has the out-of-line copies defines this macro
    ~CEventScriptedAttractor();                                 // 0x61b120
#else
    CEventScriptedAttractor(C2dEffect* effect, CEntity* entity) : CEventAttractor(effect, entity, false) {} // inlined: vtable store after the base ctor call (0x622aa5)
    ~CEventScriptedAttractor() {}                                                                         // inlined: vtable store, then the base dtor (0x622ad4)
#endif
    CEvent* CloneEditable();                                    // 0x61b140
    int GetEventType();
};

class CEventSeenCop : public CEventAcquaintancePed { // vtable 0x8b785c
public:
    CEventSeenCop(CPed* ped) : CEventAcquaintancePed(ped) {}
    ~CEventSeenCop() {}
    int GetEventType();
    int GetEventPriority();
    CEvent* CloneEditable();
    bool AffectsPed(void* ped); // 0x4b7410
};

class CEventSeenPanickedPed : public CEventEditableResponse { // vtable 0x8a529c
public:
    CEventSeenPanickedPed(CEntity* ped); // 0x4b9a70
    // declared before the dtor: the Itanium key function (Events/CEvent.cpp redefines the dtor inline)
    CEvent* CloneEditable();                 // 0x4c0a00
    ~CEventSeenPanickedPed();                // 0x4b9b20
    bool AffectsPed(void* ped);              // 0x4bd100
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    CEntity* GetSourceEntity();
    CPed* m_ped; // +0x14 (gta-reversed, by use)
};

class CEventSexyPed : public CEventEditableResponse { // vtable 0x8a4b74
public:
    CEventSexyPed(CEntity* ped);
    ~CEventSexyPed();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    CEntity* GetSourceEntity();
    bool AffectsPed(void* p);     // 0x4b6770
    CEvent* CloneEditable();      // 0x4bff60
    CPed* m_SexyPed;           // +0x14 (gta-reversed m_SexyPed)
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
    CEntity* m_ped;                  // +0xc (gta-reversed, by use)
};

class CEventVehicleCollision : public CEvent { // vtable 0x8a4674
public:
    CEventVehicleCollision(short piece, float impulse, CEntity* e, const CVector& normal, const CVector& point, int a, short b); // 0x4b4070
    ~CEventVehicleCollision();
    // the original builds it in a stack buffer and calls ctor and dtor out of line (Entity/Ped/PedIntelligenceCore.cpp)
    void* Func_4b4070(short piece, float imp, CEntity* e, CVector* n, CVector* p, int a, short b);
    void Func_4b4150();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool TakesPriorityOver(CEvent* other);
    CEvent* Clone();          // 0x4bf730
    bool AffectsPed(void* p); // 0x4baab0
    short m_pieceType;            // +0xc piece (gta-reversed, by use)
    short m_evadeType;            // +0xe (gta-reversed, by use)
    float m_fDamageIntensity;           // +0x10 impulse (gta-reversed, by use)
    CVehicle* m_vehicle;    // +0x14
    CVector m_impactNormal;         // +0x18 normal (gta-reversed, by use)
    CVector m_impactPos;         // +0x24 point (gta-reversed, by use)
    char m_moveState;            // +0x30 (gta-reversed, by use)
    char m_DirectionToWalkRoundCar;            // +0x31 (gta-reversed, by use)
};

class CEventVehicleDamage : public CEventEditableResponse { // vtable 0x8a50a4
public:
    CEventVehicleDamage(CVehicle* veh, CEntity* by, int weapon); // 0x4b91f0
    ~CEventVehicleDamage();                                                    // 0x4b92b0
    int GetEventPriority();
    int GetLifeTime();
    float GetLocalSoundLevel();
    bool AffectsPed(void* p);          // 0x4b9320
    bool IsCriminalEvent();            // 0x4b93c0
    void ReportCriminalEvent(CPed* p); // 0x4bcd90
    CEntity* GetSourceEntity();           // 0x4b93a0
    CVehicle* field_14;                // +0x14 the vehicle
    CEntity* m_attacker;                 // +0x18 the attacker (a ped or a vehicle, see GetSourceEntity)
    int m_weaponType;                      // +0x1c weapon type (gta-reversed, by use)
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
#ifdef CEVENT_VEHDMGWEAPON_INLINE // units whose original inlines the ctor (0x4b91f0 call, then the derived vtable store); the out-of-line copy is in Tasks/TaskTypes/TaskSimpleFightCombo.cpp
    CEventVehicleDamageWeapon(CVehicle* veh, CEntity* by, int weapon) : CEventVehicleDamage(veh, by, weapon) {}
#else
    CEventVehicleDamageWeapon(CVehicle* veh, CEntity* by, int weapon); // 0x63bb20
#endif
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
    CVehicle* m_vehicle;    // +0xc (gta-reversed, by use)
    bool m_IsOccupantLeavingCar;            // +0x10 set once the ped was seen in a 0x2c0 task (gta-reversed, by use)
};

class CEventVehicleHitAndRun : public CEvent { // vtable 0x8a4a54
public:
    CEventVehicleHitAndRun(CEntity* ped, CEntity* vehicle); // 0x4b61e0
    ~CEventVehicleHitAndRun();
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    float GetLocalSoundLevel();
    CVehicle* Func_4b6280(); // returns m_vehicle; address-derived name
    CEvent* Clone();                   // 0x4bfd70
    bool AffectsPed(void* p);          // 0x4b6270
    bool IsCriminalEvent();            // 0x4ba1d0
    void ReportCriminalEvent(CPed* p); // 0x4ba200
    CPed* m_victim;                 // +0xc (gta-reversed, by use)
    CVehicle* m_vehicle;            // +0x10 (gta-reversed, by use)
};

class CEventVehicleOnFire : public CEventEditableResponse { // vtable 0x8a4f3c
public:
    CEventVehicleOnFire(class CVehicle* vehicle); // 0x4b89d0
    ~CEventVehicleOnFire();                       // 0x4b8a80
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    float GetLocalSoundLevel();
    bool AffectsPed(void* p);    // 0x4bcc90
    CEvent* CloneEditable();     // 0x4c0510
    bool Func_4b8ae0(CPed* ped); // 0x4b8ae0 unreferenced; placed with this class's code, a AffectsPed-like test
    CVehicle* m_vehicle;       // +0x14 (gta-reversed, by use)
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
    CEntity* m_Vehicle;    // +0x14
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
    CVehicle* m_vehicle; // +0xc the vehicle (registered reference; gta-reversed m_vehicle)
};

class CEventCreatePartnerTask : public CEvent { // vtable 0x8b7354
public:
    CEventCreatePartnerTask(int type, class CPed* partner, bool leader, float dist); // 0x611790
    ~CEventCreatePartnerTask();                                                      // 0x611800
    CEvent* Clone();                                                                 // 0x611880
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* p);
    int m_PartnerType;          // +0xc the partner task type (gta-reversed, by use)
    class CPed* m_Partner; // +0x10 the partner (registered reference) (gta-reversed, by use)
    bool m_IsLeadSpeaker;        // +0x14 (gta-reversed, by use)
    float m_MeetDist;       // +0x18 (gta-reversed, by use)
};

class CEventSoundQuiet : public CEventEditableResponse { // vtable 0x8b6ea4
public:
    CEventSoundQuiet(CEntity* entity, float level, int time, CVector* pos); // 0x5fc2f0
    ~CEventSoundQuiet();                                                 // 0x5faa00
    // the original builds it in a stack buffer and calls ctor and dtor out of line (Entity/Ped/PedIntelligenceCore.cpp)
    void* Func_5fc2f0(CEntity* e, float level, int time, CVector* pos);
    void Func_5faa00();
    CEvent* CloneEditable();                                             // 0x5fc3a0
    int GetEventType();
    int GetEventPriority();
    int GetLifeTime();
    bool AffectsPed(void* ped); // 0x4bcf60
    CEntity* GetSourceEntity();
    bool CanBeInterruptedBySameEvent();
    float GetLocalSoundLevel();
    CEntity* m_entity; // +0x14 the entity (a reference) (gta-reversed, by use)
    float m_fLocalSoundLevel;   // +0x18 (gta-reversed, by use)
    int m_startTimeInMs;     // +0x1c time (gta-reversed, by use)
    CVector m_position; // +0x20 position (gta-reversed, by use)
};
