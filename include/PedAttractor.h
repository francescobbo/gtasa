#pragma once
#include <stddef.h>
// Class family CPedAttractor (RTTI; build/classes.tsv). Slot signatures:
// Argument counts from `ret imm`, return types from trivial overrides
// (void where no trivial override shows one). Args are `int` placeholders.
// 0xc4 bytes, from the pool at 0xc018dc (operator new 0x6078b0, delete inlined into the ??_G).
#include "Pool.h"
#include "Vector.h"
// 0xc4 on 32-bit; on 64-bit every attractor is 0x100 (clang's x86_64 layout; tools/layout64.py checks it)
struct CPedAttractorSlot {
    char data[sizeof(void*) == 4 ? 0xc4 : 0x100];
};
typedef char CPedAttractorSlot_size_check[sizeof(CPedAttractorSlot) == 0xc4 || sizeof(void*) != 4 ? 1 : -1];
extern ObjectPool<CPedAttractorSlot>* gPedAttractorPool; // 0xc018dc

class CPed;
struct C2dEffectAttractor;
class CPedAttractor { // vtable 0x8b719c
public:
    CPedAttractor(C2dEffectAttractor* fx, class CEntity* e, int a3, int maxPeds, float f40, float f44, float f48, float f4c, float f50, float f54, float f58); // 0x609920
    static void* operator new(size_t size) { return gPedAttractorPool->New(); }
    static void operator delete(void* p) { gPedAttractorPool->Delete((CPedAttractorSlot*)p); }
    virtual int GetType() = 0;
    virtual ~CPedAttractor();                             // 0x609830 (deleting: 0x6098d0)
    virtual bool IsAtHeadOfQueue(CPed* a0);                 // 0x606bb0
    virtual void ComputeAttractPos(int a0, CVector* a1);       // 0x6069e0
    virtual void ComputeAttractHeading(int a0, float* a1);   // 0x606b00
    virtual bool BroadcastDeparture(CPed* a0);              // 0x60aee0 the ped leaves the queue (+0x1c); the others move up
    void ComputeAttractTime(int a0, char a1, float* out);        // 0x605af0 *out = a1 ? field_48 : field_44 (+0x44/+0x48/+0x54/+0x58 are the ctor args f44/f48/f54/f58)
    float ComputeDeltaPos();                                  // 0x605b20 rand() in [-field_54, field_54]
    float ComputeDeltaHeading();                                  // 0x605b70 rand() in [-field_58, field_58]
    bool IsRegisteredWithPed(class CPed* ped);                    // 0x606980 ped is in +0xc or the queue (+0x1c)
    int GetQueueSize();                                           // 0x606950 queue (+0x1c) size
    int GetPedQueueIndex(class CPed* ped);                     // 0x606bd0 ped's index in the queue (+0x1c), -1
    class CPed* GetHeadOfQueue();                            // 0x606c10 the queue's head (+0x1c), 0 when empty
    void AbortPedTasks();                                   // 0x606c50 clears every +0x2c entry (deletes its task)
    bool Func_60ace0(class CPed* ped);                    // 0x60ace0 the ped joins the queue (+0x1c) and uses the attractor
    class CTask* GetTaskForPed(class CPed* ped);            // 0x608c20 the ped's task (taken off 0xc9671c)
    bool DeRegisterPed(class CPed* ped);                    // 0x609ac0 the ped leaves (+0x2c entry, +0xc or the queue)
    void SetTaskForPed(class CPed* ped, class CTask* task); // 0x60a8b0 the ped's task (+0x2c entry, 0xc9671c)
    bool RegisterPed(class CPed* ped);                    // 0x60abb0 the ped joins +0xc and goes to its place
    void* m_Fx;                                        // +0x4 the 2d effect (0x606eb0)
    class CEntity* m_Entity;                               // +0x8 its entity
    class CPed** field_c;                                 // +0xc a ped list (first, last, end, allocator)
    class CPed** field_10;                                // +0x10
    class CPed** field_14;                                // +0x14
    int field_18;                                         // +0x18
    class CPed** field_1c;                                // +0x1c a second ped list
    class CPed** field_20;                                // +0x20
    class CPed** field_24;                                // +0x24
    int field_28;                                         // +0x28
    char* field_2c;                                       // +0x2c a list of 0x14-byte {ped, task, -1, 0, taken} entries (0x60a8b0)
    char* field_30;                                       // +0x30
    char* field_34;                                       // +0x34
    int field_38;                                         // +0x38
    int m_MaxNumPeds;                                         // +0x3c compared with both lists' sizes (0x607dd0)
    float m_Spacing;                                       // +0x40 ctor args 5-11
    float m_AchieveQueueTime;                                       // +0x44
    float m_AchieveQueueShuffleTime;                                       // +0x48
    float m_ArriveRange;                                       // +0x4c
    float m_HeadingRange;                                       // +0x50
    float m_DeltaPos;                                       // +0x54
    float m_DeltaHeading;                                       // +0x58
    CVector m_Pos;                                     // +0x5c the effect's world position
    CVector m_QueueDir;                                     // +0x68 the effect's +0x10 direction, rotated
    CVector m_UseDir;                                     // +0x74 the effect's +0x1c direction, rotated
    int m_MoveState;                                         // +0x80 ctor arg 3
    char field_84[0x40];                                  // +0x84 sprintf of the effect's +0x38 string
};
typedef char CPedAttractor_size_check[sizeof(CPedAttractor) == 0xc4 || sizeof(void*) != 4 ? 1 : -1];

// declared for the units that call them (tools/declhome.py --move)
class vector;
struct Vec3Vector;
bool Func_606ff0(C2dEffectAttractor* fx, CMatrix* m, int unused, CEntity* ped); // 0x606ff0

// declared for the units that call them (tools/declhome.py --move)
class vector;
struct Vec3Vector;
extern Vec3Vector g_c9672c; // 0xc9672c
