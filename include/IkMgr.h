#pragma once
#include "List_4b0300.h"
#include "IKChain.h"
struct CVector;
class CPed;
class CEntity;
// CIkMgr: shared class of the units' copies CIkMgr_61e, CIkMgr_669, CIkMgr_687, CIkMgr_691, CIkMgr_697, CIkMgr_6b0, CIkMgr_6b26 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CIkMgr {
public:
    CIkMgr();                                                            // 0x635d20 (the chain array, then the two lists)
    ~CIkMgr();                                                           // 0x635d90 (the lists, then the chain array)
    void Func_635e30();                                                  // 0x635e30 frees every chain's bones, clears both lists
    void Func_635ea0();                                                  // 0x635ea0
    void Func_636460(float t);                                           // 0x636460
    bool CanAccept(CPed* ped, float range);                            // 0x636590 (ecx unused)
    bool CanAcceptLookAt(CPed* ped);                                         // 0x636670
    void Func_636940(const char* name, int chain, CPed* ped, CEntity* target, int a5, CVector* pos, float a7, int a8, float range); // 0x636940
    void Func_635fb0(CPed* ped, CVector* out);                           // 0x635fb0
    bool Func_6360e0(CPed* ped, int chain);                              // 0x6360e0
    void Func_6360a0(int chain, CPed* ped, int time);                    // 0x6360a0
    bool Func_635f30(CPed* ped);                                                                                               // 0x635f30  (from Tasks/TaskTypes/DrivePointRouteAndSeatTasks.cpp)
    void AbortLookAt(CPed* ped, int t);                                                                                        // 0x636020  (from Tasks/TaskTypes/DrivePointRouteAndSeatTasks.cpp)
    bool HasChain(int chain, CPed* ped);                                                                                    // 0x636060  (from Tasks/TaskTypes/TaskComplexKillPedOnFoot.cpp)
    void LookAt(const char* name, CPed* ped, CEntity* target, int time, int bone, CVector* pos, bool useTorso, float speed, int blendTime, int priority, char force); // 0x636750 the name string is passed first (all callers); the target is the look-at entity (CTaskSimpleIKLookAt::UpdateLookAtInfo)
    CEntity* Func_635f70(CPed* ped);                                                                                               // 0x635f70  (from TaskSimpleGoTo.cpp)
    bool Func_635e00();                                                                                                        // 0x635e00  (from GameStartup.cpp)
    void Func_635ed0(IKChain_c* chain);                                                                                             // 0x635ed0 releases an IK chain  (from Tasks/TaskTypes/TaskComplexUseMobilePhone.cpp)
    CListLink* Func_6364f0(const char* name, int a2, CPed* a3, int a4, CVector v1, int a6, CEntity* a7, int a8, CVector v2, float f, int a10); // 0x6364f0 a chain from the free list (from Tasks/TaskTypes/TaskSimpleIKChain.cpp; CVectors by value, the asm pushes them)
    IKChain_c entries[32]; // +0x0 the 32 x 0x58 chains (built by the vector ctor iterator; Ragdoll/IkMgr.cpp)
    CList list_b00;     // +0xb00 chains in use
    CList list_b0c;     // +0xb0c free chains
};
extern CIkMgr gIkMgr; // 0xca21e0 (defined in Ragdoll/IkMgr.cpp)
