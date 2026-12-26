#pragma once
// Class family CPedGroupDefaultTaskAllocator (RTTI; build/classes.tsv).
// Argument counts from `ret imm`, return types from trivial overrides
// (void where no trivial override shows one). Args are `int` placeholders. No fields known yet.

class CPedGroupDefaultTaskAllocator { // vtable 0x8b73e4
public:
    CPedGroupDefaultTaskAllocator();
    ~CPedGroupDefaultTaskAllocator(); // non-virtual, user-declared: the six global objects register an atexit destructor that resets the vtable (0x89dba0..)
    virtual void AllocateDefaultTasks(CPedGroup* a0, CPed* a1) = 0;
    virtual int GetType() = 0;
};

class CPedGroupDefaultTaskAllocatorChat : public CPedGroupDefaultTaskAllocator { // vtable 0x8b7414
public:
    CPedGroupDefaultTaskAllocatorChat();
    ~CPedGroupDefaultTaskAllocatorChat();
    void AllocateDefaultTasks(CPedGroup* a0, CPed* a1);
    int GetType();
};

class CPedGroupDefaultTaskAllocatorFollowAnyMeans : public CPedGroupDefaultTaskAllocator { // vtable 0x8b73f0
public:
    CPedGroupDefaultTaskAllocatorFollowAnyMeans();
    ~CPedGroupDefaultTaskAllocatorFollowAnyMeans();
    void AllocateDefaultTasks(CPedGroup* a0, CPed* a1);
    int GetType();
};

class CPedGroupDefaultTaskAllocatorFollowLimited : public CPedGroupDefaultTaskAllocator { // vtable 0x8b73fc
public:
    CPedGroupDefaultTaskAllocatorFollowLimited();
    ~CPedGroupDefaultTaskAllocatorFollowLimited();
    void AllocateDefaultTasks(CPedGroup* a0, CPed* a1);
    int GetType();
};

class CPedGroupDefaultTaskAllocatorRandom : public CPedGroupDefaultTaskAllocator { // vtable 0x8b7420
public:
    CPedGroupDefaultTaskAllocatorRandom();
    ~CPedGroupDefaultTaskAllocatorRandom();
    void AllocateDefaultTasks(CPedGroup* a0, CPed* a1);
    int GetType();
};

class CPedGroupDefaultTaskAllocatorSitInLeaderCar : public CPedGroupDefaultTaskAllocator { // vtable 0x8b742c
public:
    CPedGroupDefaultTaskAllocatorSitInLeaderCar();
    ~CPedGroupDefaultTaskAllocatorSitInLeaderCar();
    void AllocateDefaultTasks(CPedGroup* a0, CPed* a1);
    int GetType();
};

class CPedGroupDefaultTaskAllocatorStandStill : public CPedGroupDefaultTaskAllocator { // vtable 0x8b7408
public:
    CPedGroupDefaultTaskAllocatorStandStill();
    ~CPedGroupDefaultTaskAllocatorStandStill();
    void AllocateDefaultTasks(CPedGroup* a0, CPed* a1); // 0x612520
    int GetType();
};

// The six allocators, in vtable order (defined in Entity/Ped/PedGroupTaskAllocation.cpp with their static initializers 0x89bb50..0x89bba0)
extern CPedGroupDefaultTaskAllocatorFollowAnyMeans gDefaultAllocator_94564c; // 0x94564c
extern CPedGroupDefaultTaskAllocatorFollowLimited gDefaultAllocator_945650; // 0x945650
extern CPedGroupDefaultTaskAllocatorStandStill gPedGroupAllocStandStill_945654; // 0x945654
extern CPedGroupDefaultTaskAllocatorChat gDefaultAllocator_945658; // 0x945658
extern CPedGroupDefaultTaskAllocatorRandom gPedGroupAllocator; // 0x94565c
extern CPedGroupDefaultTaskAllocatorSitInLeaderCar gDefaultAllocator_945660; // 0x945660
