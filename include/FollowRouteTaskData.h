#pragma once
// name inferred: route/vector copy helpers of the follow-node-route and patrol-route tasks (0x69db40 calls CTaskComplexFollowNodeRoute::CreateFirstSubTask)
// Defined in src/Tasks/TaskTypes/TaskComplexWander.cpp (its methods live there).
class CFollowRouteTaskData {
public:
    CFollowRouteTaskData* Func_698ae0(CFollowRouteTaskData* p0);
    void Func_69dd20(CFollowRouteTaskData* p0);
    void Assign(int); // 0x697070 sic: CPatrolRoute::Assign(const CPatrolRoute*); a call through this declaration keeps the register shape (the in-unit definition of Assign changes it)
    CFollowRouteTaskData* Func_69bc70(int a0);
    void Func_69db40(int a0);
    int field_0; // +0x0
    int field_4; // +0x4
    int field_8; // +0x8
    int field_c; // +0xc
    char pad_10[0x10];
    float field_20; // +0x20
    char pad_24[0x4];
    int field_28; // +0x28
    char pad_2c[0x8];
    int field_34; // +0x34
    char pad_38[0xc];
    int field_44; // +0x44
    int field_48; // +0x48
    int field_4c; // +0x4c
    int field_50; // +0x50
    unsigned char : 3;
    unsigned char field_54_b3 : 1; // +0x54
    unsigned char : 4;
    char pad_55[0xf];
    int field_64;  // +0x64
    int field_68;  // +0x68
    char field_6c; // +0x6c
};
