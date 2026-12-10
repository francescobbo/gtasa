// Boundary: class proof for the three classes (mangled names: CPedTaskPair ctor, CPedAttractor and
// CPedShelterAttractor methods); the std::vector instances of CPed*, CTask*, CPedTaskPair, CVector and
// CPedAttractor* share the run, so the file is kept whole. Named by content: attractor queues.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "PedAttractor.h"
#include "PedAttractorManager.h"
#include "Maths.h"
#include "PedShelterAttractor.h"
#include "PedGroup.h"
#include <vector>
#include "Task.h"
#include <stdlib.h>
#include "Vector.h"
#include "Matrix.h"

// 0x605a20 target: ??0CPedTaskPair@@QAE@PAVCPed@@PAVCTask@@H@Z
CPedTaskPair::CPedTaskPair(CPed* ped, CTask* task, int field8) {
    this->ped = ped;
    this->task = task;
    field_8 = field8;
    field_c = 0;
    field_10 = 0;
}

// 0x605a50
CTask* CPedTaskPair::Func_605a50() { return task; }

// 0x605a60
int CPedTaskPair::Func_605a60() { return field_8; }

// 0x605a70
int CPedTaskPair::Func_605a70() { return field_10_dword; }

// 0x605a90
void CPedTaskPair::SetTask(CTask* t) {
    if (task) {
        delete task;
    }
    task = t;
}

// 0x605ac0
void CPedTaskPair::Flush() {
    ped = 0;
    if (task) {
        delete task;
    }
    task = 0;
    field_8 = -1;
}

// 0x605af0
void CPedAttractor::ComputeAttractTime(int a0, char a1, float* out) {
    if (a1) {
        *out = m_AchieveQueueShuffleTime;
        return;
    }
    *out = m_AchieveQueueTime;
}

// 0x605b20
float CPedAttractor::ComputeDeltaPos() {
    return ((-m_DeltaPos) + (m_DeltaPos - (-m_DeltaPos)) * (float)(rand() / 32767.0));
}

// 0x605b70
float CPedAttractor::ComputeDeltaHeading() {
    return ((-m_DeltaHeading) + (m_DeltaHeading - (-m_DeltaHeading)) * (float)(rand() / 32767.0));
}

// 0x605bc0
bool CPedShelterAttractor::IsAtHeadOfQueue(CPed* a0) { return true; }

// 0x605bd0
void CPedShelterAttractor::ComputeAttractHeading(int a0, float* a1) {
    float lo = 0.0f;
    double hi = TWO_PI; // original double at 0x8a1fb0
    *a1 = (float)(lo + (hi - lo) * (float)(rand() / 32767.0));
}

// 0x605c10
void Func_605c10(CVector* v, CMatrix* m, CVector* out) { out->FromMultiply(m, v); }

// 0x605d30 target: ??A?$vector@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@QAEAAPAVCPed@@I@Z

// 0x605d40 target: ??A?$vector@PAVCTask@@V?$allocator@PAVCTask@@@std@@@std@@QAEAAPAVCTask@@I@Z

// 0x605d70 target: ??A?$vector@UCPedTaskPair@@V?$allocator@UCPedTaskPair@@@std@@@std@@QAEAAUCPedTaskPair@@I@Z

// 0x605d90 target: ??A?$vector@UCPedTaskPair@@V?$allocator@UCPedTaskPair@@@std@@@std@@QBEABUCPedTaskPair@@I@Z

// 0x605dd0 target: ??A?$vector@UCVector@@V?$allocator@UCVector@@@std@@@std@@QBEABUCVector@@I@Z

// 0x605e00 target: ??A?$vector@PAVCPedAttractor@@V?$allocator@PAVCPedAttractor@@@std@@@std@@QAEAAPAVCPedAttractor@@I@Z

// 0x605e10 target: ??A?$vector@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@QBEABQAVCPed@@I@Z

// 0x605e30 target: ?_Inside@?$vector@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@IBE_NPBQAVCPed@@@Z

// 0x605e80 target: ?_Inside@?$vector@PAVCPedAttractor@@V?$allocator@PAVCPedAttractor@@@std@@@std@@IBE_NPBQAVCPedAttractor@@@Z

// 0x605ed0 target: ?_Inside@?$vector@PAVCTask@@V?$allocator@PAVCTask@@@std@@@std@@IBE_NPBQAVCTask@@@Z

// 0x605f20 target: ?_Inside@?$vector@UCPedTaskPair@@V?$allocator@UCPedTaskPair@@@std@@@std@@IBE_NPBUCPedTaskPair@@@Z

// 0x605f70 target: ?_Inside@?$vector@UCVector@@V?$allocator@UCVector@@@std@@@std@@IBE_NPBUCVector@@@Z

// 0x606030 target: ?deallocate@?$allocator@PAVCPed@@@std@@QAEXPAPAVCPed@@I@Z

// 0x606090 target: ?deallocate@?$allocator@UCPedTaskPair@@@std@@QAEXPAUCPedTaskPair@@I@Z

// 0x6060f0 target: ?deallocate@?$allocator@PAVCTask@@@std@@QAEXPAPAVCTask@@I@Z

// 0x606150 target: ?deallocate@?$allocator@UCVector@@@std@@QAEXPAUCVector@@I@Z

// 0x6061a0 target: ?deallocate@?$allocator@PAVCPedAttractor@@@std@@QAEXPAPAVCPedAttractor@@I@Z

// 0x6061d0 target: ??0?$_Vector_const_iterator@V?$_Vector_val@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@@std@@QAE@PAPAVCPed@@PBU_Container_base0@1@@Z

// 0x6061f0 target: ??Y?$_Vector_const_iterator@V?$_Vector_val@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@@std@@QAEAAV01@H@Z

// 0x606220 target: ??0?$_Vector_const_iterator@V?$_Vector_val@UCPedTaskPair@@V?$allocator@UCPedTaskPair@@@std@@@std@@@std@@QAE@PAUCPedTaskPair@@PBU_Container_base0@1@@Z

// 0x606250 target: ??0?$_Vector_const_iterator@V?$_Vector_val@PAVCTask@@V?$allocator@PAVCTask@@@std@@@std@@@std@@QAE@PAPAVCTask@@PBU_Container_base0@1@@Z

// 0x6062d0 target: ?GetAt@?$ObjectPool@UCPedAttractorSlot@@@@QAEPAUCPedAttractorSlot@@H@Z
template CPedAttractorSlot* ObjectPool<CPedAttractorSlot>::GetAt(int i);

// 0x606300 target: ??$_Move@AAPAPAVCPed@@@std@@YA$$QAPAPAVCPed@@AAPAPAV1@@Z

// 0x606310 target: ??$_Move@AAPAPAVCTask@@@std@@YA$$QAPAPAVCTask@@AAPAPAV1@@Z

// 0x606320 target: ??$_Move@AAPAPAVCPedAttractor@@@std@@YA$$QAPAPAVCPedAttractor@@AAPAPAV1@@Z

// 0x606330 target: ??$_Move@AAPAUCPedTaskPair@@@std@@YA$$QAPAUCPedTaskPair@@AAPAU1@@Z

// 0x606340 target: ??$_Move@AAPAUCVector@@@std@@YA$$QAPAUCVector@@AAPAU1@@Z


// 0x605c30
void Func_605c30(C2dEffectAttractor* param_1, CMatrix* param_2, CVector* param_3) {
    CVector* puVar1;
    CVector local_1c;
    CVector local_10;

    local_10 = param_1->m_vecUseDir;
    puVar1 = Multiply3x3_MV(&local_1c, param_2, &local_10);
    *param_3 = *puVar1;
    return;
}

// 0x605c80
void Func_605c80(C2dEffectAttractor* param_1, CMatrix* param_2, CVector* param_3) {
    CVector* puVar1;
    CVector local_1c;
    CVector local_10;

    local_10 = param_1->m_vecQueueDir;
    puVar1 = Multiply3x3_MV(&local_1c, param_2, &local_10);
    *param_3 = *puVar1;
    return;
}

// 0x605cd0
void Func_605cd0(C2dEffectAttractor* param_1, CMatrix* param_2, CVector* param_3) {
    CVector* puVar1;
    CVector local_1c;
    CVector local_10;

    local_10 = param_1->dir;
    puVar1 = Multiply3x3_MV(&local_1c, param_2, &local_10);
    *param_3 = *puVar1;
    return;
}

// The std::vector<T> of the attractor code (see Entity/Ped/PedAttractor.cpp): the compiler emits their out-of-line members, the
// `target:` lines above name the ones at these addresses.
template class std::vector<CPed*>;
template class std::vector<CPedTaskPair>;
template class std::vector<CTask*>;
template class std::vector<CVector>;
template class std::vector<CPedAttractor*>;
