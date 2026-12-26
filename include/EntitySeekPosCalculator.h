#pragma once
#include "Vector.h"
// Class family CEntitySeekPosCalculator (RTTI; build/classes.tsv).
// Argument counts from `ret imm`, return types from trivial overrides
// (void where no trivial override shows one). Args are `int` placeholders. No fields known yet.

class CPed;
class CEntity;
struct CVector;
class CEntitySeekPosCalculator { // vtable 0x8a3748
public:
    ~CEntitySeekPosCalculator() {} // 0x46f560 (stores the vtable: seen in the seek task dtors)
    // the position to seek for ped (name from behaviour: CEntitySeekPosCalculatorStandard 0x470330)
    virtual void Compute(CPed* ped, CEntity* e, CVector* out); // 0x46f530 (empty)
    // unreferenced: the entity's position moved clear of the entities near the ped (like the standard one)
    void ComputeEntitySeekPos(CPed* ped, CEntity* e, CVector* out); // 0x6c2ec0
};

// CEntitySeekPosCalculatorXYOffset (RTTI, vtable 0x8baa50): an offset from the entity
class CPed;
class CEntity;
class CEntitySeekPosCalculatorXYOffset : public CEntitySeekPosCalculator {
public:
    CEntitySeekPosCalculatorXYOffset() : offset(0.0f, 0.0f, 0.0f) {}
    CEntitySeekPosCalculatorXYOffset(const CVector& v) : offset(v) {} // 0x686480
    ~CEntitySeekPosCalculatorXYOffset() {} // 0x6864b0
    virtual void Compute(CPed* ped, CEntity* e, CVector* out); // 0x6c2d40
    CEntitySeekPosCalculatorXYOffset& CopyOffset(const CEntitySeekPosCalculatorXYOffset& other); // 0x68da50
    CVector offset;                                            // +0x4
};

// CEntitySeekPosCalculatorFixedPos (RTTI, vtable 0x8bae94): a fixed position
class CEntitySeekPosCalculatorFixedPos : public CEntitySeekPosCalculator {
public:
    CEntitySeekPosCalculatorFixedPos(const CVector& p) : pos(p) {} // 0x690ff0
    CEntitySeekPosCalculatorFixedPos() {
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
    } // inline in the seek task ctor 0x696460
    // the implicit operator= (0x69b710) copies pos
    void Compute(CPed* ped, CEntity* e, CVector* out); // 0x6c2f10
    CVector pos;                                       // +0x4
};

// CEntitySeekPosCalculatorRadiusAngleOffset (RTTI, vtable 0x8a3c40): radius at an angle from the entity's heading
class CEntitySeekPosCalculatorRadiusAngleOffset : public CEntitySeekPosCalculator {
public:
    void Compute(CPed* ped, CEntity* e, CVector* out); // 0x6c2d90
    CEntitySeekPosCalculatorRadiusAngleOffset() {} // the implicit default constructor, inlined by the callers
    CEntitySeekPosCalculatorRadiusAngleOffset(float radius, float angle); // 0x4988f0 out of line here (inline elsewhere)
    CEntitySeekPosCalculatorRadiusAngleOffset* CopyRadiusAngle(CEntitySeekPosCalculatorRadiusAngleOffset* p0); // 0x49b9b0 copies radius and angle (+0x4, +0x8), returns this (like XYOffset's 0x68da50)
    float radius;                                      // +0x4
    float angle;                                       // +0x8
};
