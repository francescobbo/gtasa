#pragma once
#include "Vector.h"
#include "Matrix.h"
class CEntity;
class CObject;
// CEscalator: one escalator record, 0x150 bytes; 32 of them at 0xccef50 (gRecs_ccef50 in src/unit_734240.cpp).
// Name from gta-reversed (source/game_sa/Escalator.h, VALIDATE_SIZE 0x150): its member at each offset below
// has the same size and place, and its AddThisOne / Update are the methods at 0x734cb0 / 0x735340 by behaviour.
// Field names are the ones the code uses (+0x78 is gta-reversed m_Exist, +0x79 m_StepObjectsCreated,
// +0x7a m_MoveDown, +0x7c..+0x84 m_NumIntermediatePlanes / BottomPlanes / TopPlanes, +0xa0 m_CurrentPosition,
// +0xa4 m_Entity, +0xa8 m_StepObjects[42]).
class CEscalator {
public:
    CEscalator();  // 0x734290
    ~CEscalator(); // 0x7342b0 (the matrix member's destructor)
    void AddThisOne(const CVector& a, const CVector& b, const CVector& c, const CVector& d, char flag, CEntity* owner); // 0x734cb0
    void SwitchOff();                                                                                                   // 0x734b00 (gta-reversed name: same behaviour) deletes the step objects
    void Update();                                                                                                // 0x735340
    CVector p[4];                                                                                                       // +0x0 four points (z lowered by the step model's height)
    CMatrix matrix;                                                                                                     // +0x30 heading from p[0] - p[1]
    char active;                                                                                                        // +0x78 m_Exist
    char created;                                                                                                       // +0x79 m_StepObjectsCreated
    char flag;                                                                                                          // +0x7a m_MoveDown
    char pad_7b;
    int count[3];      // +0x7c step counts
    char pad_88[8];    // +0x88 _unused in gta-reversed
    CVector center;    // +0x90 middle of p[0] and p[3]
    float radius;      // +0x9c
    float phase;       // +0xa0 step movement, 0..1
    CEntity* id;       // +0xa4 the owner (a registered reference)
    CObject* objects[42]; // +0xa8 the step objects (CObject: the steps are made with new CObject)
};
typedef char CEscalator_size_check[sizeof(CEscalator) == 0x150 || sizeof(void*) != 4 ? 1 : -1];
extern CEscalator gRecs_ccef50[32]; // 0xccef50
