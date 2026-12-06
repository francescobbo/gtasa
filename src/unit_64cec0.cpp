// Unit 0x64cec0–0x64d340: reconstructed game code.
#include <new>
#include "Task.h"
#include "RdataConsts.h"
#include "DraftArg.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"
#include "Timer.h"

// 0x64cec0
CTask* CTaskComplexKillPedOnFootStealth::CreateNextSubTask(CPed* p) {
    if (m_pSubTask && (m_pSubTask->GetTaskType() == 0xf4 || m_pSubTask->GetTaskType() == 0x3a7) && field_44 == -1)
        return (CTask*)(void*)CTaskComplexKillPedOnFoot::CreateFirstSubTask((CPed*)((void*)p));
    if (m_PedToKill)
        (void)(1.0f > m_PedToKill->m_fHealth); // sic: the compare result is dropped (fld1/fcomp/fnstsw only)
    (p)->field_474 &= 0xffbfffff;
    return 0;
}


// 0x64cf30
CTask* CTaskComplexKillPedOnFootStealth::CreateFirstSubTask(CPed* param_2) {
    ((param_2))->Say(0xcd, 0, 1.0f, 0, 0, 0);
    return (CTask*)(void*)CTaskComplexKillPedOnFoot::CreateFirstSubTask((CPed*)((void*)param_2));
}

// Draft. Probably a thiscall member of CTaskComplexKillPedOnFootStealth (this = ecx, ret 4).
// header_needs: declare `int Func_64cf70(void* p);` in that class (include/tasks/TaskComplexClasses.h).
// Here self is an explicit first argument, so this does not match yet.

// Entity position: the matrix at +0x14 (+0x30 into it) when present, else the object at +0x4.
static float* Func_64cf70_pos(CPlaceable* o) {
    return o->m_matrix ? (float*)&o->m_matrix->pos : (float*)&o->m_placement;
}

extern const float g_8a2540;                                                                   // 0x8a2540
extern float g_c97e7c;                                                                         // 0xc97e7c (threshold)
void __fastcall Normalise(float* v, int);                                                    // 0x5b3380 (thiscall, ecx = v)
char Func_60da60(void* ent, void* ped, int a);                                                 // 0x60da60
float __fastcall CanSeeEntityWithLights(void* intel, int, void* ped, int a);                              // 0x621a80 (ecx = the player's ped intelligence +0x47c; ret 8)
void* Func_639c00(unsigned size);                                                              // 0x639c00 operator new
void* __fastcall CTaskSimpleStandStill(void* self, int, int time, char a, char b, float r);              // 0x651550
void __fastcall AddTask(void* self, int, void* task);                                      // 0x6550a0 (ecx = the task made by 0x654f40; ret 4)

// 0x64cf70
CTask* CTaskComplexKillPedOnFootStealth::ControlSubTask(CPed* p) {
    CPed* P = p;
    CPed* ped = m_PedToKill;
    if (!ped) return (CTask*)(void*)CTaskComplexKillPedOnFoot::ControlSubTask((CPed*)((void*)p));

    char inRange = Func_60da60(((void*)p), ((char*)ped), 1);
    bool reset = false;
    if (this->field_44 == -1) {
        if (!inRange) {
            this->field_44 = gTimeMs;
            return 0;
        }
        reset = true;
    } else if (inRange) {
        float* pa = Func_64cf70_pos(ped);
        float* pp = Func_64cf70_pos(P);
        float v[3] = {pa[0] - pp[0], pa[1] - pp[1], pa[2] - pp[2]};
        CMatrix* m = P->m_matrix;
        float dot = m->up.z * v[2] + m->up.x * v[0] + m->up.y * v[1];
        Normalise(v, 0);
        float dist = CanSeeEntityWithLights(P->m_intelligence, 0, ((char*)ped), 1);
        if (g_8a1d68 < dist && g_c97e7c < dot)
            reset = true;
    }
    if (reset) {
        this->field_44 = -1;
        float* pos = Func_64cf70_pos(ped);
        this->field_38.x = pos[0];
        this->field_38.y = pos[1];
        this->field_38.z = pos[2];
        return 0;
    }

    int t = this->field_44;
    if (t == -1 || gTimeMs - t <= 5000) return 0;
    p->Say(0xce, 0, 1.0f, 0, 0, 0);

    void** sub = (void**)m_pSubTask;
    if (g_8a2540 < this->field_38.z && sub) {
        if (((int (*)(void*))(*(void***)sub)[4])(sub) != 0x3a7 &&
            ((char (*)(void*, void*, int, int))(*(void***)sub)[6])(sub, ((void*)p), 1, 0)) {
            void* n = Func_639c00(0x1c);
            if (n) ::new (&field_38) CTaskComplexInvestigateDisturbance((CVector*)ped, (CEntity*)n);
            return 0;
        }
    }
    if (this->field_38.z <= g_8a2540 && sub) {
        if (((int (*)(void*))(*(void***)sub)[4])(sub) != 0xf4 &&
            ((char (*)(void*, void*, int, int))(*(void***)sub)[6])(sub, ((void*)p), 1, 0)) {
            void* a = Func_639c00(0x40);
            CTaskComplexSequence* ta = (CTaskComplexSequence*)(a ? (void*)::new (a) CTaskComplexSequence() : 0);
            void* b = Func_639c00(0x20);
            void* tb = b ? CTaskSimpleStandStill(b, 0, 1000, 0, 0, g_8a251c) : 0;
            AddTask(((void*)ta), 0, tb);
            void* c = Func_639c00(0x20);
            CTaskSimpleRunAnim* tc = (CTaskSimpleRunAnim*)(c ? (void*)::new (c) CTaskSimpleRunAnim(4, P->m_animGroup, g_8a2540, 0) : 0);
            AddTask(((void*)ta), 0, ((void*)tc));
            return 0;
        }
    }
    return (CTask*)(intptr_t)(m_pSubTask != 0);
}
