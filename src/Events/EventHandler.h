#pragma once
// The ped event handler (CPedIntelligence +0x34: ped +0x0, history +0x4, response tasks +0x20..+0x30)
// and what it uses. Functions in Events/CEventHandler.cpp and EventHandler.cpp.
// Compute<X>Response names from gta-reversed: the event type each one handles in HandleEvent's switch (0x4cd450)
// is the one of the gta-reversed function of that name.
// One definition for what was CEventHandler (old EventHandler.h: a view at +0x34 / +0x38 / +0x30 with
// field_4[6]) and CEventHandler_4cd / CEventHistory_4cd / CEventHandlerHistory_4cd. Kept the _4cd layout:
// the ctor 0x4cde70 zeroes +0x4..+0x34 (history, 7 ints with the flag at +0x1c, and the 5 response tasks), the
// intelligence's next member (+0x68, events) leaves 0x34 bytes.
#include "Event.h"
#include "Task.h"
#include "EventGroup.h"

// the event history at handler +0x4 (Events/CEventHandler.cpp CEventHistory_4c)
struct CEventHistory {
    CEventHistory() : task(0), current(0), temp(0), stored(0), storedTime(0), storedFor(0), field_18(false), field_19(false) {}
    bool HasEventOfType(int type);          // 0x4c1bc0 checks current and stored events
    CEvent* GetCurrentEvent();              // 0x4c1cf0 temp, else current
    CEvent* GetStoredEvent();                // 0x4c1d00 stored event (+0xc)
    void RecordResponse(CPed* ped, CEvent* e); // 0x4c5770 records the event being responded to
    bool IsPriorityOverRecorded(CEvent* e);            // 0x4c5880 does e take priority over the recorded ones?
    void Flush();                           // 0x4c5840
    void StoreCurrent_4c1c30();             // 0x4c1c30 current -> stored (2000 ms)
    void ClearTemp_4c1c80();                // 0x4c1c80
    void ClearCurrent_4c1ca0();             // 0x4c1ca0
    void FlushHandlerCopy();                    // 0x4cd310 temp, current, stored deleted
    void FlushDtorCopy();                    // 0x4cde20 the same
    CTask* task;                            // +0x0 the active task when the response was given
    CEvent* current;                        // +0x4
    CEvent* temp;                           // +0x8
    CEvent* stored;                         // +0xc
    int storedTime;                         // +0x10
    int storedFor;                          // +0x14
    bool field_18;                          // +0x18
    bool field_19;                          // +0x19 zeroed with field_18 by the ctor (0x4cde70)
    char pad_1a[2];
};
// the ped's event handler (ped +0x0, history +0x4, response task +0x24)
struct CEventHandler {
    CEventHandler(CPed* ped);                                                     // 0x4cde70 zeroes everything after the ped
    ~CEventHandler();                                                             // 0x4cdeb0 temp, current, stored deleted
    void FlushImmediately();                                                          // 0x4cd400 the same (not the dtor's copy)
    int GetCurrentEventType();                                                  // 0x4c1d10
    void HandleEvents();                                                          // 0x4cdf00
    void HandleEvent(CEvent* e, CTask* task);                                     // 0x4cd450
    void SetSecondaryPartialAnimTask(CTask* t);                                                   // 0x4c1b80 sets field_30 (no caller)
    void SetResponseTasks(CTask* a, CTask* b, CTask* c);                               // 0x4c1ba0 sets field_20, field_24, field_28 (no caller)
    void Flush();                                                          // 0x4cd360 response tasks and history deleted
    void ComputePersonalityResponseToDamage(CEvent* e, CEntity* other);                                 // 0x4c8db0 e's response task (+0xe) towards the ped other
    void StartResponse(CEvent* e);                                                // 0x4c5910
    bool HasEventOfType_61ab50(int type);                                         // 0x61ab50 history.HasEventOfType
    void ComputePlayerCollisionWithPedResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c1d40
    void ComputeObjectCollisionResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c2350
    void ComputeDeathResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c24b0
    void ComputeDeadPedResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c2520
    void ComputeVehiclePotentialPassiveCollisionResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c2790
    void ComputeReviveResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c2870
    void ComputeChatPartnerResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c29a0
    void ComputeSexyPedResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c2aa0
    void ComputeSexyVehicleResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c2b50
    void ComputePedToFleeResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c2c10
    void ComputeAttractorResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c2cb0
    void ComputePedThreatBadlyLitResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c2db0
    void ComputePedSoundQuietResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c2e60
    void ComputePedFriendResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c2f10
    void ComputeVehicleToStealResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c30a0
    void ComputeKnockOffBikeResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c3110
    void ComputeScriptCommandResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c3890
    void ComputeVehicleDiedResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c3990
    void ComputeLowHealthResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c3a80
    void ComputeReallyLowHealthResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c3b40
    void ComputeLowAngerAtPlayerResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c3c00
    void ComputeHighAngerAtPlayerResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c3d40
    void ComputeOnFireResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c3e80
    void ComputeWaterCannonResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c3f70
    void ComputeInWaterResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c40c0
    void ComputeInteriorUseInfoResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c4130
    void ComputeSignalAtPedResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c41b0
    void ComputePassObjectResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c4230
    void ComputeCreatePartnerTaskResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c42b0
    void ComputePlayerWantedLevelResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c43d0
    void ComputeVehicleOnFireResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c4440
    void ComputeCopCarBeingStolenResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c4920
    void ComputeSpecialResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c49e0
    void ComputeObjectCollisionPassiveResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c4da0
    void ComputeCarUpsideDownResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c4e40
    void ComputePotentialWalkIntoFireResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c4ef0
    void ComputeShotFiredWhizzedByResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c5050
    void ComputeAreaCodesResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c5160
    void ComputeFireNearbyResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c51c0
    void ComputeSeenCopResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c5260
    void ComputeOnEscalatorResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c5380
    void ComputeDontJoinGroupResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c5400
    void ComputeDangerResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c5470
    void ComputeShotFiredResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c5a30
    void ComputeDraggedOutCarResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c5fe0
    void ComputeVehicleCollisionResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c6a70
    void ComputePedCollisionWithPedResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c6fe0
    void ComputePedCollisionWithPlayerResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c7bd0
    void ComputeBuildingCollisionResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4c86a0
    void ComputeVehiclePotentialCollisionResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4ca0b0
    void ComputePedEnteredVehicleResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4cab70
    void ComputePedToChaseResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4caf00
    void ComputePedThreatResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4cafa0
    void ComputePotentialPedCollideResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4cbd30
    void ComputeGunAimedAtResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4cbfa0
    void ComputeVehicleDamageResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4cca10
    void ComputeGotKnockedOverByCarResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4ccf60
    void ComputeSeenPanickedPedResponse(CEvent* e, CTask* active, CTask* simplest);              // 0x4cd1b0
    void ComputeDamageResponse(CEvent* e, CTask* active, CTask* simplest, CTask* task); // 0x4c95e0
    CPed* ped;                                                                    // +0x0
    CEventHistory history;                                                        // +0x4 (to +0x20)
    CTask* m_PhysicalResponseTask;                                                              // +0x20 response tasks (+0x20..+0x30, set by the responses) (gta-reversed, by use)
    CTask* m_EventResponseTask;                                                              // +0x24 (gta-reversed, by use)
    CTask* m_AttackTask;                                                              // +0x28 (gta-reversed, by use)
    CTask* m_SayTask;                                                              // +0x2c (gta-reversed, by use)
    CTask* m_PartialAnimTask;                                                              // +0x30 (gta-reversed, by use)
public:
    static void RegisterKill(CPed* victim, CEntity* by, int c, int d); // 0x4c23f0 (Events/CEventHandler.cpp)
    static int IsTemporaryEvent(CEvent* e); // 0x4c5610 event types that are stored separately (temporary)
};
typedef char CEventHistory_size_check[sizeof(CEventHistory) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
typedef char CEventHandler_size_check[sizeof(CEventHandler) == 0x34 || sizeof(void*) != 4 ? 1 : -1];
// free functions of the event handler units
bool Func_4c5680(CPed* ped, CEntity* other, CEvent* e); // 0x4c5680 (Events/CEventHandler.cpp)
CTask* ComputeEventResponseTask(CPed* ped, CEvent* e); // 0x4ce1c0 the response task a fresh handler for ped would give to e (Events/EventHandler.cpp)
