#pragma once
// CAttractorScanner: the ped intelligence's attractor scanner (CPedIntelligence +0x18c +0x1c, the
// sub-object in Entity/Ped/PedIntelligenceCore.cpp). Its size is 0x90 (gta-reversed AttractorScanner.h agrees on the
// size and on the offsets of field_18 and field_40; its field_68 is int there, the asm of Init and
// Func_61c250 proves float). The +0x4 CTaskTimer is not typed in this unit (unnamed).
#include "Timer.h"
#include "tasks/TaskTimer.h"
class CEntity;
class CPed;
class CAttractorScanner {
public:
    __declspec(noinline) void Init();                                       // 0x61c1d0 zeroes the entity and effect lists, sets the ranges
    __declspec(noinline) void Func_61c250(struct C2dEffectAttractor* fx, CEntity* e, CPed* ped); // 0x61c250 a candidate attractor effect
    void FindBest_61c410(struct C2dEffectAttractor** fx, CEntity** e);                           // 0x61c410 the scripted shelter (type 4) when held, else the nearest
    void ScanList_61fa00(class CPtrList* list, CPed* ped);                  // 0x61fa00 one sector list
    void Func_622610(CPed* ped);                                            // 0x622610 every 1.5 s (3 s in task 0xe9): the nearest usable attractor around the ped as an attractor event
    char m_bActive;                                                         // +0x0 (1 from the event scanner's ctor)
    char pad_1[3];
    CTaskTimerData m_timer;                                                         // +0x4
    char* m_pEffectInUse;                                                   // +0x10 the effect last reported (name from gta-reversed)
    CEntity* field_14;                                                      // +0x14 its entity
    CEntity* field_18[10]; // +0x18 the entity per attractor type
    struct C2dEffectAttractor* field_40[10]; // +0x40 the effect per attractor type
    float field_68[10];    // +0x68 the squared distance per type (ranges: 25, and 15 squared for the types 4 and 7)
};
typedef char CAttractorScanner_size_check[sizeof(CAttractorScanner) == 0x90 || sizeof(void*) != 4 ? 1 : -1];
