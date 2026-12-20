#pragma once
// CPedAttractorManager (the manager at 0xc96714; copies CPedAttractorManager_542, _60b live in other units).
#include <vector>
#include "PedAttractor.h"
#include "PedGroup.h"
#include "Vector.h"
class CPed;
class CEntity;
// a ped attractor 2d effect (fields read here only; the effect's position is at +0)
struct C2dEffectAttractor {
    CVector pos; // +0x0
    unsigned char m_Type; // +0xc effect type (gta-reversed C2dEffectBase::m_Type, uint8; 3 = attractor; 0x60ba50 tests it)
    char pad_d[0x3];      // +0xd
    CVector m_vecQueueDir; // +0x10 (gta-reversed tEffectPedAttractor::m_vecQueueDir; 0x606350 reads it, transformed by the effect's matrix)
    CVector m_vecUseDir;   // +0x1c (gta-reversed m_vecUseDir; 0x606350 turns the ped to it)
    CVector dir;        // +0x28
    unsigned char type; // +0x34 attractor type 0..9 (manager list index)
    char pad_35[2];     // +0x35
    unsigned char field_37; // +0x37 bit 0: the attractor is skipped unless the entity is flagged (read by 0x61fa00)
    char m_szScriptName[8]; // +0x38 script name (gta-reversed tEffectPedAttractor::m_szScriptName, by layout; 0x606350 sprintf's it)
};
// the attractor manager (0xa0: 10 lists by attractor type; ctor 0x608bb0, instance 0xc96714)
class CPedAttractorManager {
public:
    CPedAttractorManager();                                                                                               // 0x608bb0
    bool Func_606d60(CPed* ped, std::vector<CPedAttractor*>* list);                                                           // 0x606d60
    bool Func_606e00(CPed* ped, C2dEffectAttractor* fx, CEntity* e, std::vector<CPedAttractor*>* list);                   // 0x606e00
    CPedAttractor* FindAttractor(C2dEffectAttractor* fx, CEntity* e, std::vector<CPedAttractor*>* list);                  // 0x606eb0
    CPedAttractor* Func_606f50(CPed* ped, C2dEffectAttractor* fx, CEntity* e, std::vector<CPedAttractor*>* list);         // 0x606f50
    bool Func_606cc0(C2dEffectAttractor* fx, std::vector<CPedAttractor*>* list);                                          // 0x606cc0 clears the +0x2c entries of fx's attractors
    CPed* GetHeadOfAttractorQueue(C2dEffectAttractor* fx, CEntity* e, std::vector<CPedAttractor*>* list);                             // 0x606ef0 the queue head of (fx, e)
    bool Func_607cf0(C2dEffectAttractor* fx);                                                                             // 0x607cf0 0x606cc0 on fx's list
    bool HasSpace(C2dEffectAttractor* fx, CEntity* e);                                                                    // 0x607dd0
    bool HasQueueTailArrivedAtSlot(C2dEffectAttractor* fx, CEntity* e);                                                                 // 0x607e90 (gta-reversed, by behaviour)
    bool IsPedRegisteredWithAnyEffect(CPed* ped);                                                                                              // 0x607fa0
    bool IsPedRegisteredWithEffect(CPed* ped, C2dEffectAttractor* fx, CEntity* e);                                                      // 0x608060
    CPed* GetPedUsingEffect(C2dEffectAttractor* fx, CEntity* e);                                                                // 0x608160 0x606ef0 on fx's list
    CPedAttractor* GetRelevantAttractor(CPed* ped, C2dEffectAttractor* fx, CEntity* e);                                            // 0x608260
    void Func_6092e0();                                                                                                       // 0x6092e0 rebuilds the lists from the attractor pool
    bool Func_608d00(CPed* ped, CPedAttractor* a, std::vector<CPedAttractor*>* list);                                         // 0x608d00
    bool BroadcastDeparture(CPed* ped, CPedAttractor* a);                                                                            // 0x608fa0
    bool Func_609b40(CPed* ped, CPedAttractor* a, std::vector<CPedAttractor*>* list);                                         // 0x609b40
    bool DeRegisterPed(CPed* ped, CPedAttractor* a);                                                                            // 0x60a630
    bool BroadcastArrivalInList(CPed* ped, CPedAttractor* a, std::vector<CPedAttractor*>* list);                                         // 0x60b4f0
    CPedAttractor* RegisterPed(CPed* ped, C2dEffectAttractor* fx, CEntity* e, int a4, std::vector<CPedAttractor*>* list); // 0x60b760
    CPedAttractor* RegisterPedWithAttractor(CPed* ped, C2dEffectAttractor* fx, CEntity* e, int moveState);                              // 0x60ba50 registers the ped (Entity/Ped/PedObstacleRouting.cpp) (gta-reversed, by behaviour)
    bool BroadcastArrival(CPed* ped, CPedAttractor* a);                                                                           // 0x60bb30 the ped arrived at a (Entity/Ped/PedObstacleRouting.cpp)
    // Ten members as the original has them (its constructor stores the zeros one by one; named by offset);
    // which attractor type uses which list is in 0x608fa0.
    std::vector<CPedAttractor*> list_00, list_10, list_20, list_30, list_40, list_50, list_60, list_70, list_80, list_90;
};
extern CPedAttractorManager* gPedAttractorManager;                                                   // 0xc96714
