// units.txt row 0x69fea9-0x6a01d0: CTaskComplexWander slot 10.
#include "Task.h"
#include "Placeable.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"

// CTaskComplexWander fields and slots 11/12 as this slot uses them. Not in the class itself yet:
// the derived classes in TaskComplexClasses.h redeclare +0xc.. as their own fields.
struct CWanderView_69f : CTaskComplexWander {
    virtual int Vfunc11() = 0;         // CTaskComplexWanderStandard: 0x493ec0 returns 0
    virtual void Vfunc12(void* ped) = 0; // e.g. 0x69d0f0
    void Func_693780(void* ped, CVector* out, unsigned short* node); // 0x693780
    void Func_69f7d0(void* ped);                            // 0x69f7d0
    int field_c;         // +0xc
    char field_10;       // +0x10
    char pad_11[3];
    float field_14;      // +0x14
    unsigned short field_18;// +0x18
    char pad_1a[2];
    unsigned short field_1c;// +0x1c
    char pad_1e[2];
    int field_20;        // +0x20
    unsigned char flags; // +0x24
};
// the go-to-point subtask (type 900)
struct CGoToPointView_69f {
    void Func_66a600(CVector* target, float radius, char force); // 0x66a600
};
extern float g_8a1e20; // 0x8a1e20
extern float g_8bae8c; // 0x8bae8c
extern int g_8b764c;   // 0x8b764c

// 0x69feb0
void* CTaskComplexWander::Vfunc10(void* ped) {
    CWanderView_69f* self = (CWanderView_69f*)this;
    if (field_8->GetTaskType() == 704 || field_8->GetTaskType() == 719)
        return field_8;
    CTask* sub = field_8;
    if ((self->flags & 2) && sub->GetTaskType() == 900) {
        self->flags &= ~2;
        self->field_1c = 0xffff;
        self->field_18 = 0xffff;
        return Vfunc9(ped);
    }
    if ((self->flags & 4) && field_8->GetTaskType() == 900) {
        self->flags &= ~4;
        CVector target;
        self->Func_693780(ped, &target, &self->field_1c);
        ((CGoToPointView_69f*)field_8)->Func_66a600(&target, g_8a1e20, 0);
        sub = field_8;
    } else {
        self->Func_69f7d0(ped);
        self->Vfunc12(ped);
    }
    if (field_8->GetTaskType() == 900) {
        *(int*)((char*)field_8 + 8) = self->field_c;
        if (self->field_c <= 4)
            ((CPed*)ped)->Func_60bd00(45, 0, g_8bae8c, 0, 0, 0);
    }
    if (*(int*)((char*)((CPed*)ped)->m_intelligence + 0x274) > g_8b764c) {
        if (field_8->Vfunc6(ped, 1, 0))
            return new CTaskSimpleScratchHead();
    }
    return sub;
}

// CTaskComplexWanderCop slot 10 (its fields after the wander ones)
struct CWanderCopView_6a0 : CTaskComplexWander {
    int Func_694990(CPed* ped);   // 0x694990 the player is wanted and this cop may chase
    void* Func_6a0090(CPed* ped); // 0x6a0090
    char pad_c[0x1c];
    CTask* field_28;        // +0x28
    char pad_2c[0x18];
    unsigned timerStart;    // +0x44
    unsigned timerLength;   // +0x48
    bool timerSet;          // +0x4c
    bool timerRestart;      // +0x4d
};
extern unsigned gTimeMs_6a0; // 0xc0fd74
// a cop: a wanted player starts a pursuit (once the +0x44 timer ran out and the subtask aborts);
// keeps a 0x44f subtask; without a +0x28 task the wander's control
// 0x6a0090
void* CWanderCopView_6a0::Func_6a0090(CPed* ped) {
    CTask* sub = field_8;
    if (ped->m_pedType != 6)
        return CTaskComplexWander::Vfunc10(ped);
    if (Func_694990(ped)) {
        if (timerSet) {
            if (timerRestart) {
                timerStart = gTimeMs_6a0;
                timerRestart = false;
            }
            if (!(timerStart + timerLength <= gTimeMs_6a0))
                return sub;
        }
        if (!field_8->Vfunc6(ped, 1, 0))
            return sub;
        return new CTaskComplexPolicePursuit();
    }
    if (field_8->GetTaskType() == 0x44f)
        return field_8;
    if (!field_28)
        return CTaskComplexWander::Vfunc10(ped);
    return sub;
}
