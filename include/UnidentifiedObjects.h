#pragma once
// Objects that are not identified: each has only a few out-of-line functions (plain setters and copies) that nothing
// in the exe calls, so there is no caller, vtable or RTTI to name the class. Each is defined here once; the name is a
// description of what the functions do plus the address of the unit that holds them. Layouts: what those functions touch.
//
// Most of the functions that were here are out-of-line copies of inline accessors, and the Android source
// (../gtasa-android-matching, src/Code) has those accessors with their names. A function left this file when one
// Android inline has the same body AND the PC layout of that class has the same field at the same offset (each
// declaration says so). What is left has no such single owner; the candidates are in each comment.

// Collision/ColStore.cpp
// 0x41cd40 (Entity/Vehicle/SimpleBikeAI.cpp) returns the dword at this + 4 * i: an indexed getter of a class whose
// first member is an array of dwords (pointers or ints). The Android source has many (CTaskManager::GetTask,
// CPedClothesDesc::GetModel, CEventGroup::GetEvent...); nothing picks one. Moved out: 0x4219c0 (CVector2D),
// 0x421fe0 (CTaskTimerData::Set), 0x422030 (CEventEditableResponse::SetResponseTaskType).
class CBulkView_41b0e0 {
public:
    unsigned int Func_41cd40(int param_2);
    unsigned int field_0[]; // +0x0 indexed dwords, unknown extent
};

// Scripts/ScriptBrainsAndTaskHelpers.cpp
// Three functions of three different classes (a view, not one object), no caller:
// - 0x46f490 sets the char at +0x31. Candidates: a bool setter of a task with a byte there (TaskComplexClasses.h has
//   eleven; none of their Android setters is a plain byte store).
// - 0x46f570 sets the char at +0x10. Candidates: CTaskComplexJump::SetUsePlayerLaunchForce (m_UsePlayerLaunchForce
//   at +0x10; 0x46f5b0 CTaskComplexClimb::Clone follows) or CTaskComplexCarDrive::SetAsDriver (m_bIsDriver at +0x10).
// - 0x4701e0 stores four floats at +0..+0xc and returns this: a constructor. Candidates: CQuaternion(x, y, z, w) or
//   CRect(left, bottom, right, top) (both inline in the Android source).
// Moved out: 0x46fe50 (CTaskComplexGoToPointAndStandStill::SetTrackingEntity), 0x470160 / 0x470180 / 0x470190
// (CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>: SetTrackingEntity, SetMoveState, SetGoToPointDistance),
// 0x46f460 (CTaskComplexUseSequence::SetProgress), 0x470250 (CPatrolRoute::PointInfo's copy constructor).
class CParamRecord_46f3a0 {
public:
    void Func_46f490(char a0);
    void Func_46f570(char a0);
    CParamRecord_46f3a0* Func_4701e0(float a0, float a1, float a2, float a3);
    float field_0; // +0x0
    float field_4; // +0x4
    float field_8; // +0x8
    float field_c; // +0xc
    char field_10; // +0x10
    char pad_11[0x20];
    char field_31; // +0x31
};

// Tasks/TaskTypes/TaskComplexFollowLeaderInFormation.cpp
// name inferred: dead object: three ints at +4..+0xc copied to +0x28..+0x30 by 0x6c4c90
// (a CVector member set from a CVector at +4 of the argument: an object with a vtable or a matrix-less position; not identified)
class CVec3Record_6c30d0 {
public:
    void Func_6c4c90(CVec3Record_6c30d0* p0);
    char pad_0[0x4];
    int field_4; // +0x4
    int field_8; // +0x8
    int field_c; // +0xc
    char pad_10[0x18];
    int field_28; // +0x28
    int field_2c; // +0x2c
    int field_30; // +0x30
};

// src/platform/DebugOverlay.cpp
// name inferred: dead object: a char setter at +0x3c (0x778580) and an int setter at +0x44 (0x778590)
class CByteIntSetters_778130 {
public:
    void Func_778580(char a0);
    void Func_778590(int a0);
    char pad_0[0x3c];
    char field_3c; // +0x3c
    char pad_3d[0x7];
    int field_44; // +0x44
};

// Entity/PedFieldSetters.cpp
// 0x498690 sets the int at +0x30: SetMoveState of CTaskComplexSmartFleePoint or of CTaskComplexSmartFleeEntity (the
// Android source's TaskFlee.h has both inlines, both classes have the move state at +0x30 here, and the script
// commands of the unit before this one, Scripts/RunningScriptCommands1500.cpp, create both tasks). Not decided.
// Moved out: 0x498620 (CPlayerPed::SetDisablePlayerSprint), 0x498680 (CPedIntelligence::SetFollowNodeThresholdDistance).
class CPedFieldSetters {
public:
    void Func_498690(int a0);
    char pad_0[0x30];
    int field_30; // +0x30
};

// src/Fx/FxPrtMult.cpp
// name inferred: dead object: 0x4b2a00 sets the char at +0x8; it sits in the CFxSystem (0x4b2620) code
class CFxByteSetter_4b261b {
public:
    void Func_4b2a00(char a0);
    char pad_0[0x8];
    char field_8; // +0x8
};

// src/Entity/Ped/GangInfo.cpp
// Two float setters (+0x8 by 0x5fa730, +0x14 by 0x5fa740), no caller; the owner (or owners) is not identified.
// Not CPedIK: its +0x14 setter is 0x5fa8b0. Moved out: 0x5fa710 (CVector2D), 0x5fa820 / 0x5fa830 (CWeapon ammo
// setters), 0x5fa850-0x5fa8c0 (CPedIK: SetFlag, ClearFlag, IsFlagSet, Get/SetSlopeAngle, SetSlopeRollAngle, SetBodyRollAngle).
class CParamBlock_5fa438 {
public:
    void Func_5fa730(float a0);
    void Func_5fa740(float a0);
    char pad_0[0x8];
    float field_8; // +0x8
    char pad_c[0x8];
    float field_14; // +0x14
};

// src/Path/PatrolRoute.cpp
// 0x690b80 sets the position at +8 from x, y, z when the last argument (force) is set or the position differs. It is
// the shape of the Android source's SetTarget inlines (TaskGoTo.h: `if (bForce || m_vTarget != vTarget ...)`), but
// none of those classes has its target at +8 here (CTaskSimpleGoTo: +0xc). Not identified.
// Moved out: 0x690950 (CVector2D), 0x690b30 / 0x690b40 / 0x690b50 (CTaskSimpleGoTo: SetMoveState,
// GetTargetSideFlags, SetTargetSideFlags), 0x690f80 (CNodeRoute::SetSize).
class CPositionRecord_690941 {
public:
    void Func_690b80(float a0, float a1, float a2, char a3);
    char pad_0[0x8];
    float field_8;  // +0x8
    float field_c;  // +0xc
    float field_10; // +0x10
};
