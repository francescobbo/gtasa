#pragma once
#include "Task.h"
#include "Vector.h"
#include "EntitySeekPosCalculator.h"
class CEntity;
class CPed;
// CTaskComplexSeekEntity<CEntitySeekPosCalculatorXYOffset> (RTTI, vtable 0x8bad2c), 0x58 bytes
class CTaskComplexSeekEntityXYOffset : public CTaskComplex {
public:
    CTaskComplexSeekEntityXYOffset(CEntity* e, int time, int retargetTime, float radius, float radius2, float radius3, bool b0, bool b1); // 0x68a6c0
    ~CTaskComplexSeekEntityXYOffset();                                                                                                    // 0x68a7a0
    CTask* Clone();                                                                                                                     // 0x68da70
    int GetTaskType();                                                                                                                  // 0x68a790
    bool MakeAbortable(CPed* a, int b, CEvent* c);                                                                                        // 0x68a800
    CTask* CreateNextSubTask(CPed* ped);                                                                                                 // 0x68e3a0
    CTask* CreateFirstSubTask(CPed* ped);                                                                                                // 0x68e7a0
    CTask* ControlSubTask(CPed* ped);                                                                                                    // 0x68eae0
    __declspec(noinline) CTask* CreateSubTask(int type, CPed* ped);                                                                     // 0x68db20
    void Func_68a680(char a0);                                                                                                          // 0x68a680 flags bit 3 (8)
    void GetMoveState(int a0);                                                                                                           // 0x68a6a0 moveState
    void Func_68a6b0(float a0);                                                                                                         // 0x68a6b0 radius3
    CVector GetCalculatorPosition(CPed* ped);                                                                                                     // 0x68a8e0 the calculator's position for ped
    void Func_68e380(CEntitySeekPosCalculatorXYOffset* p0);                                                                         // 0x68e380 calc.offset = p0->offset
    CEntity* entity;                                                                                                                    // +0xc (referenced)
    int time;                                                                                                                           // +0x10 -1: no limit
    int retargetTime;                                                                                                                   // +0x14
    float radius;                                                                                                                       // +0x18
    float radius2;                                                                                                                      // +0x1c
    float radius3;                                                                                                                      // +0x20 (0 in the ctor)
    float field_24;                                                                                                                     // +0x24
    unsigned retargetStart;                                                                                                             // +0x28 timer
    unsigned retargetLen;                                                                                                               // +0x2c
    bool retargetSet;                                                                                                                   // +0x30
    bool field_31;
    char pad_32[2];
    unsigned limitStart; // +0x34 timer
    unsigned limitLen;   // +0x38
    bool limitSet;       // +0x3c
    bool field_3d;
    char pad_3e[2];
    CEntitySeekPosCalculatorXYOffset calc; // +0x40
    int moveState;                             // +0x50 6 in the ctor
    unsigned char flags;                       // +0x54 bit0, bit1 from the ctor; 4 near; 8 for the go-to subtask
    char pad_55[3];
};
typedef char CTaskComplexSeekEntityXYOffset_size_check[sizeof(CTaskComplexSeekEntityXYOffset) == 0x58 || sizeof(void*) != 4 ? 1 : -1];
