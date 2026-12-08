// Boundary: unproven: one object by the 0x606350-0x60ba50 (no split evidence); dominant class CPedAttractor
// (its members, CPedAttractorManager and the subclass ctors/GetType are in the same range).
// 0x606350-0x60ba50: trivial functions
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "tasks/TaskSimpleClasses.h"
#include "Maths.h"
#include "PedAttractor.h"
#include "PedAttractorClasses.h"
#include "PedShelterAttractor.h"
#include "PedAttractorManager.h"
#include <string.h>
#include "PlacementNew.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "Matrix.h"
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <iterator>
#include <vector>
#include "Vector.h"
#include "PedGroup.h"
#include "MaskedByteArray.h"
#include "VectorOutOfLineCalls.h"
#include "World.h"
#include "PedPlacement.h"
#include "PedObstacleRouting.h"
ObjectPool<CPedAttractorSlot>* gPedAttractorPool; // 0xc018dc
CPedAttractorManager* gPedAttractorManager; // 0xc96714

// The std::vector<T> the attractor code uses (MSVC 2010, iterator debugging off: first, last, end, then the
// empty allocator at +0xc): the compiler emits their out-of-line members here, the `target:` lines name them.
// Which of the 4-byte instantiations an address is follows the order of the allocate() copies (0x6076d0 ...).
extern std::vector<CTask*> gAttractorTasks; // 0xc9671c
// The shelter attractor's offsets (filled by 0x60b1c0): a std::vector<CVector> as the original keeps it
// (MSVC 2010: first, last, end, then the empty allocator at +0xc).
// puts the ped on the attractor: at the effect's world position moved f along its use direction
// (+0x28; then onto the ground), facing its queue direction (+0x1c)
// the shelter's places: 5 random points within 2 of the centre, at least 1 apart (made on first use)
__declspec(noinline) CVector* Func_60b1c0(int i);
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_PedAttractor = 0.0004f; // 0x94522c
// 0x89ba90 target: ??__EgGameAccelerationConstX10_PedAttractor@@YAXXZ
float gGameAccelerationConstX10_PedAttractor = gGameAccelerationConst_PedAttractor * 10.0; // 0xc96718
// 0x89bab0 target: ??__EgAttractorTasks@@YAXXZ
// 0x89db20 target: ??__FgAttractorTasks@@YAXXZ
std::vector<CTask*> gAttractorTasks; // 0xc9671c
// 0x89bac0 target: ??__Eg_c9672c@@YAXXZ
// 0x89db60 target: ??__Fg_c9672c@@YAXXZ
Vec3Vector g_c9672c; // 0xc9672c

// The original calls the std::vector members out of line (this compiler inlines them into the callers when
// they are called as members): VectorOutOfLineCalls.h declares them by address, the `target:` lines below emit them.
// An attractor's three std::vectors (PedAttractor.h declares them as raw pointer triples +0xc, +0x1c, +0x2c).
static inline std::vector<CPed*>& Vec_0c(CPedAttractor* a) { return *(std::vector<CPed*>*)&a->field_c; }
static inline std::vector<CPed*>& Vec_1c(CPedAttractor* a) { return *(std::vector<CPed*>*)&a->field_1c; }
static inline std::vector<CPedTaskPair>& Vec_2c(CPedAttractor* a) { return *(std::vector<CPedTaskPair>*)&a->field_2c; }


// std::_Allocate instances (unreferenced copies; element size by the max count)
// 0x606350 target: ??$_Allocate@PAVCPed@@@std@@YAPAPAVCPed@@IPAPAV1@@Z

// 0x6063b0 target: ??$_Allocate@UCPedTaskPair@@@std@@YAPAUCPedTaskPair@@IPAU1@@Z

// 0x606410 target: ??$_Allocate@PAVCTask@@@std@@YAPAPAVCTask@@IPAPAV1@@Z

// 0x606470 target: ??$_Allocate@UCVector@@@std@@YAPAUCVector@@IPAU1@@Z

// 0x6064d0 target: ??$_Allocate@PAVCPedAttractor@@@std@@YAPAPAVCPedAttractor@@IPAPAV1@@Z

// 0x606530
unsigned char CMaskedByteArray::Func_606530(int a0) { return field_4[a0] & 127; }

// 0x606550 target: ??$_Move@AAV?$vector@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@@std@@YA$$QAV?$vector@PAVCPed@@V?$allocator@PAVCPed@@@std@@@0@AAV10@@Z

// 0x606560 target: ??$construct@AAPAVCPed@@@?$allocator@PAVCPed@@@std@@QAEXPAPAVCPed@@AAPAV2@@Z

// 0x606580 target: ??$_Move@AAV?$vector@UCPedTaskPair@@V?$allocator@UCPedTaskPair@@@std@@@std@@@std@@YA$$QAV?$vector@UCPedTaskPair@@V?$allocator@UCPedTaskPair@@@std@@@0@AAV10@@Z

// std::_Iter_cat instances: return an (uninitialised) empty iterator tag
// 0x606590 target: ??$_Ptr_cat@PAVCPed@@PAV1@@std@@YA?AU_Scalar_ptr_iterator_tag@0@PAPAVCPed@@0@Z

// 0x6065a0 target: ??$_Copy_impl@PAPAVCPed@@PAPAV1@@std@@YAPAPAVCPed@@PAPAV1@00@Z

// 0x6065d0 target: ??$_Move@AAV?$vector@PAVCTask@@V?$allocator@PAVCTask@@@std@@@std@@@std@@YA$$QAV?$vector@PAVCTask@@V?$allocator@PAVCTask@@@std@@@0@AAV10@@Z

// 0x6065e0 target: ??$construct@AAUCPedTaskPair@@@?$allocator@UCPedTaskPair@@@std@@QAEXPAUCPedTaskPair@@AAU2@@Z

// 0x606610 target: ??$_Move@AAV?$vector@UCVector@@V?$allocator@UCVector@@@std@@@std@@@std@@YA$$QAV?$vector@UCVector@@V?$allocator@UCVector@@@std@@@0@AAV10@@Z

// 0x606620 target: ??$_Ptr_cat@PAVCTask@@PAV1@@std@@YA?AU_Scalar_ptr_iterator_tag@0@PAPAVCTask@@0@Z

// 0x606630 target: ??$_Move@AAV?$vector@PAVCPedAttractor@@V?$allocator@PAVCPedAttractor@@@std@@@std@@@std@@YA$$QAV?$vector@PAVCPedAttractor@@V?$allocator@PAVCPedAttractor@@@std@@@0@AAV10@@Z

// 0x606640 target: ??$construct@AAPAVCTask@@@?$allocator@PAVCTask@@@std@@QAEXPAPAVCTask@@AAPAV2@@Z

// 0x606660 target: ??$_Unchecked@PAPAVCPed@@@std@@YAPAPAVCPed@@PAPAV1@@Z

// 0x606670 target: ??$_Unchecked@PAPAVCTask@@@std@@YAPAPAVCTask@@PAPAV1@@Z

// 0x606680 target: ??$construct@AAUCVector@@@?$allocator@UCVector@@@std@@QAEXPAUCVector@@AAU2@@Z

// 0x6066b0 target: ??$_Unchecked@PAPAVCPedAttractor@@@std@@YAPAPAVCPedAttractor@@PAPAV1@@Z

// 0x6066c0 target: ??$_Unchecked@PAUCPedTaskPair@@@std@@YAPAUCPedTaskPair@@PAU1@@Z

// 0x6066d0 target: ??$construct@AAPAVCPedAttractor@@@?$allocator@PAVCPedAttractor@@@std@@QAEXPAPAVCPedAttractor@@AAPAV2@@Z

// 0x6066f0 target: ??$_Unchecked@PAUCVector@@@std@@YAPAUCVector@@PAU1@@Z

// 0x606700 target: ??$_Ptr_cat@PAVCPedAttractor@@PAV1@@std@@YA?AU_Scalar_ptr_iterator_tag@0@PAPAVCPedAttractor@@0@Z

// 0x606710 target: ??$_Copy_impl@PAPAVCTask@@PAPAV1@@std@@YAPAPAVCTask@@PAPAV1@00@Z

// 0x606760 target: ??$_Ptr_cat@UCPedTaskPair@@U1@@std@@YA?AU_Nonscalar_ptr_iterator_tag@0@PAUCPedTaskPair@@0@Z

// 0x606770 target: ??$_Construct@PAVCPed@@ABQAV1@@std@@YAXPAPAVCPed@@ABQAV1@@Z

// 0x606790 target: ??$_Construct@UCPedTaskPair@@ABU1@@std@@YAXPAUCPedTaskPair@@ABU1@@Z

// 0x6067c0 target: ??$_Construct@PAVCTask@@ABQAV1@@std@@YAXPAPAVCTask@@ABQAV1@@Z

// 0x6067e0 target: ??$_Construct@UCVector@@ABU1@@std@@YAXPAUCVector@@ABU1@@Z

// 0x606800 target: ??$_Construct@PAVCPedAttractor@@ABQAV1@@std@@YAXPAPAVCPedAttractor@@ABQAV1@@Z

// 0x606820 target: ??$addressof@$$CBUCPedTaskPair@@@std@@YAPBUCPedTaskPair@@ABU1@@Z

// 0x606840 target: ??$_Uninit_copy@PAVCPed@@PAV1@@std@@YAPAPAVCPed@@PAPAV1@00AAV?$allocator@PAVCPed@@@0@U_Scalar_ptr_iterator_tag@0@@Z

// 0x606890 target: ??$_Uninit_copy@PAVCTask@@PAV1@@std@@YAPAPAVCTask@@PAPAV1@00AAV?$allocator@PAVCTask@@@0@U_Scalar_ptr_iterator_tag@0@@Z

// 0x6068e0 target: ??$_Uninit_copy@PAVCPedAttractor@@PAV1@@std@@YAPAPAVCPedAttractor@@PAPAV1@00AAV?$allocator@PAVCPedAttractor@@@0@U_Scalar_ptr_iterator_tag@0@@Z

// 0x606930 target: ??$addressof@$$CBUCVector@@@std@@YAPBUCVector@@ABU1@@Z

// 0x606940 target: ??$addressof@QAVCPed@@@std@@YAPBQAVCPed@@ABQAV1@@Z

static inline float RandRange_606(float lo, float hi) { return (float)(rand() / 32767.0) * (hi - lo) + lo; }
// 0x606980
bool CPedAttractor::IsRegisteredWithPed(CPed* ped) {
    int n = field_10 - field_c;
    for (int i = 0; i < n; i++)
        if (ped == field_c[i])
            return true;
    n = field_20 - field_1c;
    for (int i = 0; i < n; i++)
        if (ped == field_1c[i])
            return true;
    return false;
}

// 0x606950
int CPedAttractor::GetQueueSize() { return field_20 - field_1c; }

// the ped's place a1 (a CVector*) in the queue: slot a0 steps of +0x40 back along the queue
// direction from the effect, jittered by +0x54 across (not for the head)
// 0x6069e0
void CPedAttractor::ComputeAttractPos(int a0, CVector* a1) {
    if (!m_Fx)
        return;
    CVector* out = a1;
    float s = (float)a0;
    CVector d;
    d.x = m_QueueDir.x * s;
    d.y = m_QueueDir.y * s;
    d.z = s * m_QueueDir.z;
    float g = m_Spacing;
    CVector o;
    o.x = d.x * g;
    o.y = d.y * g;
    o.z = g * d.z;
    out->x = m_Pos.x - o.x;
    out->y = m_Pos.y - o.y;
    out->z = m_Pos.z - o.z;
    if (a0) {
        out->x += RandRange_606(-m_DeltaPos, m_DeltaPos);
        out->y += RandRange_606(-m_DeltaPos, m_DeltaPos);
    }
}

// the heading a1 (a float*) for queue slot a0: along the use direction (+0x74) at the head, else
// along the queue direction (+0x68) jittered by +0x58
// 0x606b00
void CPedAttractor::ComputeAttractHeading(int a0, float* a1) {
    if (!m_Fx)
        return;
    CVector v;
    if (!a0)
        v = m_UseDir;
    else
        v = m_QueueDir;
    float* out = a1;
    *out = GetRadianAngleBetweenPoints(v.x, v.y, 0.0f, 0.0f);
    if (a0)
        *out = RandRange_606(-m_DeltaHeading, m_DeltaHeading) + *out;
}

// 0x606bb0
bool CPedAttractor::IsAtHeadOfQueue(CPed* a0) { return (intptr_t)field_1c[0] == (intptr_t)a0; }

// 0x606bd0
int CPedAttractor::GetPedQueueIndex(CPed* ped) {
    int n = field_20 - field_1c;
    int r = -1;
    if (n > 0) {
        for (r = 0; field_1c[r] != ped;) {
            if (++r >= n)
                return -1;
        }
    }
    return r;
}

// 0x606c10
CPed* CPedAttractor::GetHeadOfQueue() {
    if (Vec_1c(this).size() == 0)
        return 0;
    return field_1c[0];
}

// 0x606c50
void CPedAttractor::AbortPedTasks() {
    std::vector<CPedTaskPair>* l = &Vec_2c(this);
    int n = l->size();
    for (int i = 0; i < n; i++) {
        CPedTaskPair* p = &(*l)[i];
        CTask* t = p->task;
        p->ped = 0;
        if (t)
            delete t;
        p->task = 0;
        p->field_8 = -1;
    }
}

// 0x606cc0
bool CPedAttractorManager::Func_606cc0(C2dEffectAttractor* fx, std::vector<CPedAttractor*>* list) {
    int n = list->size();
    for (int i = 0; i < n; i++) {
        CPedAttractor* a = (*list)[i];
        if ((C2dEffectAttractor*)a->m_Fx == fx)
            a->AbortPedTasks();
    }
    return false;
}

// whether ped is in either ped list of any attractor in the list
// 0x606d60
bool CPedAttractorManager::Func_606d60(CPed* ped, std::vector<CPedAttractor*>* list) {
    int n = list->size();
    for (int i = 0; i < n; i++) {
        CPedAttractor* a = (*list)[i];
        int m = a->field_10 - a->field_c;
        for (int k = 0; k < m; k++)
            if (ped == a->field_c[k])
                return true;
        m = a->field_20 - a->field_1c;
        for (int k = 0; k < m; k++)
            if (ped == a->field_1c[k])
                return true;
    }
    return false;
}

// whether ped is in either ped list of the list's attractor for (fx, e)
// 0x606e00
bool CPedAttractorManager::Func_606e00(CPed* ped, C2dEffectAttractor* fx, CEntity* e, std::vector<CPedAttractor*>* list) {
    int n = list->size();
    for (int i = 0; i < n; i++) {
        CPedAttractor* a = (*list)[i];
        if (a->m_Fx != fx || a->m_Entity != e)
            continue;
        int m = a->field_10 - a->field_c;
        for (int k = 0; k < m; k++)
            if (ped == a->field_c[k])
                return true;
        m = a->field_20 - a->field_1c;
        for (int k = 0; k < m; k++)
            if (ped == a->field_1c[k])
                return true;
    }
    return false;
}

// 0x606eb0
CPedAttractor* CPedAttractorManager::FindAttractor(C2dEffectAttractor* fx, CEntity* e, std::vector<CPedAttractor*>* list) {
    int n = list->size();
    for (int i = 0; i < n; i++) {
        CPedAttractor* a = (*list)[i];
        if (a->m_Fx == fx && a->m_Entity == e)
            return a;
    }
    return 0;
}

// 0x606ef0
CPed* CPedAttractorManager::GetHeadOfAttractorQueue(C2dEffectAttractor* fx, CEntity* e, std::vector<CPedAttractor*>* list) {
    int n = list->size();
    for (int i = 0; i < n; i++) {
        CPedAttractor* a = (*list)[i];
        if (a->m_Fx == fx && a->m_Entity == e)
            return a->GetHeadOfQueue();
    }
    return 0;
}

// the list's attractor for (fx, e) that has ped in either ped list
// 0x606f50
CPedAttractor* CPedAttractorManager::Func_606f50(CPed* ped, C2dEffectAttractor* fx, CEntity* e, std::vector<CPedAttractor*>* list) {
    int n = list->size();
    for (int i = 0; i < n; i++) {
        CPedAttractor* a = (*list)[i];
        if (a->m_Fx != fx || a->m_Entity != e)
            continue;
        int m = a->field_10 - a->field_c;
        for (int k = 0; k < m; k++)
            if (ped == a->field_c[k])
                return a;
        m = a->field_20 - a->field_1c;
        for (int k = 0; k < m; k++)
            if (ped == a->field_1c[k])
                return a;
    }
    return 0;
}

// 0x606ff0
bool Func_606ff0(C2dEffectAttractor* fx, CMatrix* m, int unused, CEntity* ped) {
    CVector fxPos;
    if (fx->type == 4) {
        fxPos.FromMultiply(m, &fx->pos);
        CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        return IsLineOfSightClear(pp, &fxPos, 1, 0, 0, 0, 0, 0, 0);
    }
    CVector tmp;
    fxPos = fx->dir;
    CVector dir = *Multiply3x3_MV(&tmp, m, &fxPos);
    CVector pos;
    pos.FromMultiply(m, &fx->pos);
    float t = dir.z * pos.z + dir.y * pos.y + dir.x * pos.x;
    float d = -t;
    CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    float side = pp->y * dir.y + pp->x * dir.x + pp->z * dir.z;
    side = side + d;
    if (side > 0.0f) {
        fxPos.x = pp->x - pos.x;
        fxPos.y = pp->y - pos.y;
        fxPos.z = 0.0f;
        fxPos.Normalise();
        float dot = fxPos.y * dir.y + fxPos.x * dir.x + dir.z * fxPos.z;
        if (0.25f < dot && IsWanderPathClear(pp, &pos, 2.0f, 0) == 4)
            return true;
    }
    return false;
}

// 0x607180
void Func_607180(C2dEffectAttractor* fx, CEntity* e, CPed* ped, float f) {
    CMatrix m;
    m.m_attached = 0;
    m.m_ownsAttached = 0;
    if (!e)
        m.SetUnity();
    else {
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix(e->m_matrix);
        }
        m = *e->m_matrix;
    }
    CVector wpos;
    wpos.FromMultiply(&m, &fx->pos);
    CVector v, tmp;
    v = fx->m_vecUseDir;
    CVector queue = *Multiply3x3_MV(&tmp, &m, &v);
    v = fx->dir;
    CVector use = *Multiply3x3_MV(&tmp, &m, &v);
    tmp = fx->m_vecQueueDir;
    CVector out;
    Multiply3x3_MV(&out, &m, &tmp);
    // the offset along the use direction, in v (its last use was the multiplication above; the
    // original's frame reuses the slot)
    v = use;
    v *= f;
    CVector pos = wpos + v;
    CPedPlacement::FindZCoorForPed(&pos);
    // the two components the original reads through the dead argument slots before its branch (asm
    // 0x6072db: fld pos.y / fst [ebp+0xc], fld pos.z / fst [ebp+0x8])
    float py = pos.y;
    float pz = pos.z;
    if (ped->m_matrix) {
        ped->m_matrix->pos.x = pos.x;
        ped->m_matrix->pos.y = py;
        ped->m_matrix->pos.z = pz;
    } else {
        CVector* pp = ped->m_placement.GetPos();
        pp->x = pos.x;
        pp->y = py;
        pp->z = pz;
    }
    float h;
    h = GetRadianAngleBetweenPoints(queue.x, queue.y, 0.0f, 0.0f);
    h = LimitAngle(h);
    ped->m_fAimingRotation = h;
    ped->m_fCurrentRotation = h;
    // inline CPlaceable::SetHeading (0x440a80): the original has its body here, not a call
    if (ped->m_matrix)
        ped->m_matrix->SetRotateZOnly(h);
    else
        ped->m_placement.heading = h;
    h = GetRadianAngleBetweenPoints(queue.x, queue.y, 0.0f, 0.0f);
    h = LimitAngle(h);
    ped->m_fAimingRotation = h;
    ped->m_fCurrentRotation = h;
}

// 0x607490 target: ??0?$_Vector_const_iterator@V?$_Vector_val@UCVector@@V?$allocator@UCVector@@@std@@@std@@@std@@QAE@PAUCVector@@PBU_Container_base0@1@@Z

// 0x6074b0 target: ??Y?$_Vector_const_iterator@V?$_Vector_val@PAVCTask@@V?$allocator@PAVCTask@@@std@@@std@@@std@@QAEAAV01@H@Z

// 0x6074d0 target: ??8?$_Vector_const_iterator@V?$_Vector_val@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@@std@@QBE_NABV01@@Z

// 0x6074f0 target: ??0?$_Vector_const_iterator@V?$_Vector_val@PAVCPedAttractor@@V?$allocator@PAVCPedAttractor@@@std@@@std@@@std@@QAE@PAPAVCPedAttractor@@PBU_Container_base0@1@@Z

// 0x607510 target: ??8?$_Vector_const_iterator@V?$_Vector_val@UCPedTaskPair@@V?$allocator@UCPedTaskPair@@@std@@@std@@@std@@QBE_NABV01@@Z

// 0x607530 target: ??0?$_Vector_iterator@V?$_Vector_val@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@@std@@QAE@PAPAVCPed@@PBU_Container_base0@1@@Z

// 0x607550 target: ??8?$_Vector_const_iterator@V?$_Vector_val@PAVCTask@@V?$allocator@PAVCTask@@@std@@@std@@@std@@QBE_NABV01@@Z

// std::vector capacity for a growth to n (capacity * 1.5, or n): one per instance
// 0x607580 target: ?_Grow_to@?$vector@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@IBEII@Z

// 0x6075c0 target: ?_Grow_to@?$vector@UCPedTaskPair@@V?$allocator@UCPedTaskPair@@@std@@@std@@IBEII@Z

// 0x607610 target: ?_Grow_to@?$vector@PAVCTask@@V?$allocator@PAVCTask@@@std@@@std@@IBEII@Z

// 0x607650 target: ?_Grow_to@?$vector@UCVector@@V?$allocator@UCVector@@@std@@@std@@IBEII@Z

// 0x6076a0 target: ?_Grow_to@?$vector@PAVCPedAttractor@@V?$allocator@PAVCPedAttractor@@@std@@@std@@IBEII@Z

// 0x6076d0 target: ?allocate@?$allocator@PAVCPed@@@std@@QAEPAPAVCPed@@I@Z

// 0x607730 target: ?allocate@?$allocator@UCPedTaskPair@@@std@@QAEPAUCPedTaskPair@@I@Z

// 0x607790 target: ?allocate@?$allocator@PAVCTask@@@std@@QAEPAPAVCTask@@I@Z

// 0x6077f0 target: ?allocate@?$allocator@UCVector@@@std@@QAEPAUCVector@@I@Z

// 0x607850 target: ?allocate@?$allocator@PAVCPedAttractor@@@std@@QAEPAPAVCPedAttractor@@I@Z

template struct ObjectPool<CPedAttractorSlot>;
// 0x6078b0 target: ?New@?$ObjectPool@UCPedAttractorSlot@@@@QAEPAUCPedAttractorSlot@@XZ

// 0x607910 target: ?Delete@?$ObjectPool@UCPedAttractorSlot@@@@QAEXPAUCPedAttractorSlot@@@Z

// 0x607940 target: ??$_Cons_val@V?$allocator@PAVCPed@@@std@@PAVCPed@@AAPAV3@@std@@YAXAAV?$allocator@PAVCPed@@@0@PAPAVCPed@@AAPAV2@@Z

// 0x607960 target: ??$_Copy_impl@PAPAVCPedAttractor@@PAPAV1@@std@@YAPAPAVCPedAttractor@@PAPAV1@00@Z

// 0x607990 target: ??$_Cons_val@V?$allocator@UCPedTaskPair@@@std@@UCPedTaskPair@@AAU3@@std@@YAXAAV?$allocator@UCPedTaskPair@@@0@PAUCPedTaskPair@@AAU2@@Z

// 0x6079c0 target: ??$_Cons_val@V?$allocator@PAVCTask@@@std@@PAVCTask@@AAPAV3@@std@@YAXAAV?$allocator@PAVCTask@@@0@PAPAVCTask@@AAPAV2@@Z

// 0x6079e0 target: ??$_Cons_val@V?$allocator@UCVector@@@std@@UCVector@@AAU3@@std@@YAXAAV?$allocator@UCVector@@@0@PAUCVector@@AAU2@@Z

// 0x607a00 target: ??$_Cons_val@V?$allocator@PAVCPedAttractor@@@std@@PAVCPedAttractor@@AAPAV3@@std@@YAXAAV?$allocator@PAVCPedAttractor@@@0@PAPAVCPedAttractor@@AAPAV2@@Z

// 0x607a20 target: ??$_Copy_impl@PAPAVCPed@@PAPAV1@@std@@YAPAPAVCPed@@PAPAV1@00U_Scalar_ptr_iterator_tag@0@@Z

// 0x607a70 target: ?construct@?$allocator@PAVCPed@@@std@@QAEXPAPAVCPed@@$$QAPAV3@@Z

// 0x607a90 target: ?construct@?$allocator@UCPedTaskPair@@@std@@QAEXPAUCPedTaskPair@@$$QAU3@@Z

// 0x607ac0 target: ?construct@?$allocator@PAVCTask@@@std@@QAEXPAPAVCTask@@$$QAPAV3@@Z

// 0x607ae0 target: ?construct@?$allocator@UCVector@@@std@@QAEXPAUCVector@@$$QAU3@@Z

// 0x607b10 target: ?construct@?$allocator@PAVCPedAttractor@@@std@@QAEXPAPAVCPedAttractor@@$$QAPAV3@@Z

// std::copy of +0x2c entries (two identical instances)
// 0x607b30 target: ??$_Copy_impl@PAUCPedTaskPair@@PAU1@@std@@YAPAUCPedTaskPair@@PAU1@00@Z

// 0x607b70 target: ??$_Uninit_move@PAVCPed@@PAV1@PAV1@@std@@YAPAPAVCPed@@PAPAV1@00AAV?$allocator@PAVCPed@@@0@0U_Scalar_ptr_iterator_tag@0@@Z

// 0x607ba0 target: ??$_Uninit_move@PAVCTask@@PAV1@PAV1@@std@@YAPAPAVCTask@@PAPAV1@00AAV?$allocator@PAVCTask@@@0@0U_Scalar_ptr_iterator_tag@0@@Z

// 0x607bd0 target: ??$_Uninit_move@PAVCPedAttractor@@PAV1@PAV1@@std@@YAPAPAVCPedAttractor@@PAPAV1@00AAV?$allocator@PAVCPedAttractor@@@0@0U_Scalar_ptr_iterator_tag@0@@Z

// 0x607c20 target: ?construct@?$allocator@UCPedTaskPair@@@std@@QAEXPAUCPedTaskPair@@ABU3@@Z

// 0x607c50 target: ?construct@?$allocator@UCVector@@@std@@QAEXPAUCVector@@ABU3@@Z

// CPedAttractor::operator delete, out of line
// 0x607cb0
void Func_607cb0(CPedAttractorSlot* p) { gPedAttractorPool->Delete(p); }

// 0x607cf0
bool CPedAttractorManager::Func_607cf0(C2dEffectAttractor* fx) {
    switch (fx->type) {
        case 1: return Func_606cc0(fx, &list_00);
        case 0: return Func_606cc0(fx, &list_10);
        case 2: return Func_606cc0(fx, &list_20);
        case 3: return Func_606cc0(fx, &list_30);
        case 4: return Func_606cc0(fx, &list_40);
        case 5: return Func_606cc0(fx, &list_50);
        case 6: return Func_606cc0(fx, &list_60);
        case 7: return Func_606cc0(fx, &list_70);
        case 8: return Func_606cc0(fx, &list_80);
        case 9: return Func_606cc0(fx, &list_90);
    }
    return false;
}

// 0x607dd0
bool CPedAttractorManager::HasSpace(C2dEffectAttractor* fx, CEntity* e) {
    if (!fx || (char)fx->m_Type != 3)
        return false;
    std::vector<CPedAttractor*>* list;
    switch (fx->type) {
        case 0: list = &list_10; break;
        case 1: list = &list_00; break;
        case 2: list = &list_20; break;
        case 3: list = &list_30; break;
        case 4: list = &list_40; break;
        case 5: list = &list_50; break;
        case 6: list = &list_60; break;
        case 7: list = &list_70; break;
        case 8: list = &list_80; break;
        case 9: list = &list_90; break;
        default: return true;
    }
    CPedAttractor* a = FindAttractor(fx, e, list);
    if (!a)
        return true;
    return (a->field_10 - a->field_c) + (a->field_20 - a->field_1c) < a->m_MaxNumPeds;
}

// whether the attractor for (fx, e) may take another ped: none yet, an empty queue, or its last
// queued ped already at the head using it (task 0xeb) or waiting in the last place (0xea +0x10)
// 0x607e90
bool CPedAttractorManager::HasQueueTailArrivedAtSlot(C2dEffectAttractor* fx, CEntity* e) {
    if (!fx || (char)fx->m_Type != 3)
        return false;
    std::vector<CPedAttractor*>* list;
    switch (fx->type) {
        case 0: list = &list_10; break;
        case 1: list = &list_00; break;
        case 2: list = &list_20; break;
        case 3: list = &list_30; break;
        case 4: list = &list_40; break;
        case 5: list = &list_50; break;
        case 6: list = &list_60; break;
        case 7: list = &list_70; break;
        case 8: list = &list_80; break;
        case 9: list = &list_90; break;
        default: return true;
    }
    CPedAttractor* a = FindAttractor(fx, e, list);
    if (!a)
        return true;
    int n = a->field_20 - a->field_1c;
    if (!n || !a->field_1c[n - 1])
        return true;
    CPed* last = a->field_1c[n - 1];
    CTaskManager* tm = &last->m_intelligence->m_TaskMgr;
    if (last == a->field_1c[0])
        return tm->FindActiveTaskByType(0xeb) != 0;
    CTask* t = tm->FindActiveTaskByType(0xea);
    return t && ((CTaskComplexWaitAtAttractor*)t)->m_slot == n - 1;
}

// whether ped is in a ped list of any attractor
// 0x607fa0
bool CPedAttractorManager::IsPedRegisteredWithAnyEffect(CPed* ped) {
    if (Func_606d60(ped, &list_00))
        return true;
    if (Func_606d60(ped, &list_10))
        return true;
    if (Func_606d60(ped, &list_20))
        return true;
    if (Func_606d60(ped, &list_30))
        return true;
    if (Func_606d60(ped, &list_40))
        return true;
    if (Func_606d60(ped, &list_50))
        return true;
    if (Func_606d60(ped, &list_60))
        return true;
    if (Func_606d60(ped, &list_70))
        return true;
    if (Func_606d60(ped, &list_80))
        return true;
    return Func_606d60(ped, &list_90) ? true : false;
}

// whether ped is with the attractor for (fx, e), in any list
// 0x608060
bool CPedAttractorManager::IsPedRegisteredWithEffect(CPed* ped, C2dEffectAttractor* fx, CEntity* e) {
    if (Func_606e00(ped, fx, e, &list_00))
        return true;
    if (Func_606e00(ped, fx, e, &list_10))
        return true;
    if (Func_606e00(ped, fx, e, &list_20))
        return true;
    if (Func_606e00(ped, fx, e, &list_30))
        return true;
    if (Func_606e00(ped, fx, e, &list_40))
        return true;
    if (Func_606e00(ped, fx, e, &list_50))
        return true;
    if (Func_606e00(ped, fx, e, &list_60))
        return true;
    if (Func_606e00(ped, fx, e, &list_70))
        return true;
    if (Func_606e00(ped, fx, e, &list_80))
        return true;
    return Func_606e00(ped, fx, e, &list_90) ? true : false;
}

// 0x608160
CPed* CPedAttractorManager::GetPedUsingEffect(C2dEffectAttractor* fx, CEntity* e) {
    switch (fx->type) {
        case 0: return GetHeadOfAttractorQueue(fx, e, &list_10);
        case 1: return GetHeadOfAttractorQueue(fx, e, &list_00);
        case 2: return GetHeadOfAttractorQueue(fx, e, &list_20);
        case 3: return GetHeadOfAttractorQueue(fx, e, &list_30);
        case 4: return GetHeadOfAttractorQueue(fx, e, &list_40);
        case 5: return GetHeadOfAttractorQueue(fx, e, &list_50);
        case 6: return GetHeadOfAttractorQueue(fx, e, &list_60);
        case 7: return GetHeadOfAttractorQueue(fx, e, &list_70);
        case 8: return GetHeadOfAttractorQueue(fx, e, &list_80);
        case 9: return GetHeadOfAttractorQueue(fx, e, &list_90);
    }
    return 0;
}

// the attractor for (fx, e) that has ped (lists 1, 0, 2..9)
// 0x608260
CPedAttractor* CPedAttractorManager::GetRelevantAttractor(CPed* ped, C2dEffectAttractor* fx, CEntity* e) {
    CPedAttractor* a;
    if ((a = Func_606f50(ped, fx, e, &list_10)) != 0) return a;
    if ((a = Func_606f50(ped, fx, e, &list_00)) != 0) return a;
    if ((a = Func_606f50(ped, fx, e, &list_20)) != 0) return a;
    if ((a = Func_606f50(ped, fx, e, &list_30)) != 0) return a;
    if ((a = Func_606f50(ped, fx, e, &list_40)) != 0) return a;
    if ((a = Func_606f50(ped, fx, e, &list_50)) != 0) return a;
    if ((a = Func_606f50(ped, fx, e, &list_60)) != 0) return a;
    if ((a = Func_606f50(ped, fx, e, &list_70)) != 0) return a;
    if ((a = Func_606f50(ped, fx, e, &list_80)) != 0) return a;
    return Func_606f50(ped, fx, e, &list_90);
}

// 0x608370 target: ?begin@?$vector@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@QAE?AV?$_Vector_iterator@V?$_Vector_val@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@@2@XZ

// 0x608380 target: ?cend@?$vector@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@QBE?AV?$_Vector_const_iterator@V?$_Vector_val@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@@2@XZ

// 0x6083a0 target: ?begin@?$vector@UCPedTaskPair@@V?$allocator@UCPedTaskPair@@@std@@@std@@QAE?AV?$_Vector_iterator@V?$_Vector_val@UCPedTaskPair@@V?$allocator@UCPedTaskPair@@@std@@@std@@@2@XZ

// 0x6083b0 target: ?cend@?$vector@UCPedTaskPair@@V?$allocator@UCPedTaskPair@@@std@@@std@@QBE?AV?$_Vector_const_iterator@V?$_Vector_val@UCPedTaskPair@@V?$allocator@UCPedTaskPair@@@std@@@std@@@2@XZ

// 0x6083f0 target: ?begin@?$vector@PAVCTask@@V?$allocator@PAVCTask@@@std@@@std@@QAE?AV?$_Vector_iterator@V?$_Vector_val@PAVCTask@@V?$allocator@PAVCTask@@@std@@@std@@@2@XZ

// 0x608400 target: ?cend@?$vector@PAVCTask@@V?$allocator@PAVCTask@@@std@@@std@@QBE?AV?$_Vector_const_iterator@V?$_Vector_val@PAVCTask@@V?$allocator@PAVCTask@@@std@@@std@@@2@XZ

// 0x608410 target: ??E?$_Vector_const_iterator@V?$_Vector_val@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@@std@@QAE?AV01@H@Z

// 0x608430 target: ??E?$_Vector_iterator@V?$_Vector_val@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@@std@@QAE?AV01@H@Z

// 0x608450 target: ??H?$_Vector_iterator@V?$_Vector_val@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@@std@@QBE?AV01@H@Z

// 0x608470 target: ??9?$_Vector_const_iterator@V?$_Vector_val@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@@std@@QBE_NABV01@@Z

// 0x608490 target: ??E?$_Vector_const_iterator@V?$_Vector_val@UCPedTaskPair@@V?$allocator@UCPedTaskPair@@@std@@@std@@@std@@QAE?AV01@H@Z

// 0x6084b0 target: ??9?$_Vector_const_iterator@V?$_Vector_val@UCPedTaskPair@@V?$allocator@UCPedTaskPair@@@std@@@std@@@std@@QBE_NABV01@@Z

// 0x6084d0 target: ??E?$_Vector_const_iterator@V?$_Vector_val@PAVCTask@@V?$allocator@PAVCTask@@@std@@@std@@@std@@QAE?AV01@H@Z

// 0x6084f0 target: ??9?$_Vector_const_iterator@V?$_Vector_val@PAVCTask@@V?$allocator@PAVCTask@@@std@@@std@@@std@@QBE_NABV01@@Z

// 0x608510 target: ?_Make_iter@?$vector@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@QBE?AV?$_Vector_iterator@V?$_Vector_val@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@@2@V?$_Vector_const_iterator@V?$_Vector_val@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@@2@@Z

// 0x608530 target: ??1?$vector@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@QAE@XZ

// 0x608560 target: ?_Make_iter@?$vector@UCPedTaskPair@@V?$allocator@UCPedTaskPair@@@std@@@std@@QBE?AV?$_Vector_iterator@V?$_Vector_val@UCPedTaskPair@@V?$allocator@UCPedTaskPair@@@std@@@std@@@2@V?$_Vector_const_iterator@V?$_Vector_val@UCPedTaskPair@@V?$allocator@UCPedTaskPair@@@std@@@std@@@2@@Z

// 0x608570 target: ??1?$vector@UCPedTaskPair@@V?$allocator@UCPedTaskPair@@@std@@@std@@QAE@XZ

// 0x6085a0 target: ?_Make_iter@?$vector@PAVCTask@@V?$allocator@PAVCTask@@@std@@@std@@QBE?AV?$_Vector_iterator@V?$_Vector_val@PAVCTask@@V?$allocator@PAVCTask@@@std@@@std@@@2@V?$_Vector_const_iterator@V?$_Vector_val@PAVCTask@@V?$allocator@PAVCTask@@@std@@@std@@@2@@Z

// 0x6085c0 target: ??1?$vector@PAVCTask@@V?$allocator@PAVCTask@@@std@@@std@@QAE@XZ

// 0x6085f0 target: ??$_Cons_val@V?$allocator@PAVCPed@@@std@@PAVCPed@@ABQAV3@@std@@YAXAAV?$allocator@PAVCPed@@@0@PAPAVCPed@@ABQAV2@@Z

// 0x608610 target: ??$_Cons_val@V?$allocator@UCPedTaskPair@@@std@@UCPedTaskPair@@ABU3@@std@@YAXAAV?$allocator@UCPedTaskPair@@@0@PAUCPedTaskPair@@ABU2@@Z

// 0x608640 target: ??$_Copy_impl@PAUCPedTaskPair@@PAU1@@std@@YAPAUCPedTaskPair@@PAU1@00U_Nonscalar_ptr_iterator_tag@0@@Z

// 0x608680 target: ??$_Cons_val@V?$allocator@PAVCTask@@@std@@PAVCTask@@ABQAV3@@std@@YAXAAV?$allocator@PAVCTask@@@0@PAPAVCTask@@ABQAV2@@Z

// 0x6086a0 target: ??$_Cons_val@V?$allocator@UCVector@@@std@@UCVector@@ABU3@@std@@YAXAAV?$allocator@UCVector@@@0@PAUCVector@@ABU2@@Z

// 0x6086c0 target: ??$_Cons_val@V?$allocator@PAVCPedAttractor@@@std@@PAVCPedAttractor@@ABQAV3@@std@@YAXAAV?$allocator@PAVCPedAttractor@@@0@PAPAVCPedAttractor@@ABQAV2@@Z

// 0x6086e0 target: ??$_Ucopy@PAPAVCPed@@@?$vector@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@IAEPAPAVCPed@@PAPAV2@00@Z

// 0x608710 target: ??$_Ucopy@PAPAVCTask@@@?$vector@PAVCTask@@V?$allocator@PAVCTask@@@std@@@std@@IAEPAPAVCTask@@PAPAV2@00@Z

// 0x608740 target: ??$_Ucopy@PAPAVCPedAttractor@@@?$vector@PAVCPedAttractor@@V?$allocator@PAVCPedAttractor@@@std@@@std@@IAEPAPAVCPedAttractor@@PAPAV2@00@Z

// 0x608790 target: ??$_Cons_val@V?$allocator@UCPedTaskPair@@@std@@UCPedTaskPair@@U3@@std@@YAXAAV?$allocator@UCPedTaskPair@@@0@PAUCPedTaskPair@@$$QAU2@@Z

// 0x6087c0 target: ??$_Cons_val@V?$allocator@UCVector@@@std@@UCVector@@U3@@std@@YAXAAV?$allocator@UCVector@@@0@PAUCVector@@$$QAU2@@Z

// 0x6087e0 target: ??1?$vector@UCVector@@V?$allocator@UCVector@@@std@@@std@@QAE@XZ

// 0x608810 target: ?erase@?$vector@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@QAE?AV?$_Vector_iterator@V?$_Vector_val@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@@2@V?$_Vector_const_iterator@V?$_Vector_val@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@@2@@Z

// 0x608850 target: ??1?$vector@PAVCPedAttractor@@V?$allocator@PAVCPedAttractor@@@std@@@std@@QAE@XZ

// 0x608880 target: ?erase@?$vector@PAVCTask@@V?$allocator@PAVCTask@@@std@@@std@@QAE?AV?$_Vector_iterator@V?$_Vector_val@PAVCTask@@V?$allocator@PAVCTask@@@std@@@std@@@2@V?$_Vector_const_iterator@V?$_Vector_val@PAVCTask@@V?$allocator@PAVCTask@@@std@@@std@@@2@@Z

// 0x6088c0 target: ?_Tidy@?$vector@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@IAEXXZ

// 0x6088f0 target: ?erase@?$vector@PAVCPedAttractor@@V?$allocator@PAVCPedAttractor@@@std@@@std@@QAE?AV?$_Vector_iterator@V?$_Vector_val@PAVCPedAttractor@@V?$allocator@PAVCPedAttractor@@@std@@@std@@@2@V?$_Vector_const_iterator@V?$_Vector_val@PAVCPedAttractor@@V?$allocator@PAVCPedAttractor@@@std@@@std@@@2@@Z

// 0x608930 target: ?erase@?$vector@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@QAE?AV?$_Vector_iterator@V?$_Vector_val@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@@2@V?$_Vector_const_iterator@V?$_Vector_val@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@@2@0@Z

// 0x608990 target: ?reserve@?$vector@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@QAEXI@Z

// 0x608a10 target: ?reserve@?$vector@PAVCTask@@V?$allocator@PAVCTask@@@std@@@std@@QAEXI@Z

// 0x608a90 target: ?reserve@?$vector@PAVCPedAttractor@@V?$allocator@PAVCPedAttractor@@@std@@@std@@QAEXI@Z

// 0x608b30 target: ??$_Uninit_move@PAUCPedTaskPair@@PAU1@V?$allocator@UCPedTaskPair@@@std@@U1@@std@@YAPAUCPedTaskPair@@PAU1@00AAV?$allocator@UCPedTaskPair@@@0@0U_Nonscalar_ptr_iterator_tag@0@@Z

// uninitialised copy of CVectors
// 0x608b70 target: ??$_Uninit_move@PAUCVector@@PAU1@V?$allocator@UCVector@@@std@@U1@@std@@YAPAUCVector@@PAU1@00AAV?$allocator@UCVector@@@0@0U_Nonscalar_ptr_iterator_tag@0@@Z

// 0x608bb0
CPedAttractorManager::CPedAttractorManager() {}

// 0x608c20
CTask* CPedAttractor::GetTaskForPed(CPed* ped) {
    CTask* t = 0;
    std::vector<CPedTaskPair>* l = &Vec_2c(this);
    int n = l->size();
    for (int i = 0; i < n; i++) {
        CPedTaskPair* p = &(*l)[i];
        if (p->ped == ped) {
            t = p->task;
            if (!p->field_10) {
                for (std::vector<CTask*>::iterator it = gAttractorTasks.begin(); it != gAttractorTasks.end(); ++it) {
                    if (*it == t) {
                        gAttractorTasks.erase(it);
                        break;
                    }
                }
            }
            p->field_10 = true;
            break;
        }
    }
    return t;
}

// 0x608cd0
CPedAttractorManager* GetPedAttractorManager() {
    if (!gPedAttractorManager) {
        gPedAttractorManager = new CPedAttractorManager;
    }
    return gPedAttractorManager;
}

// the ped leaves a (if a is in the list); an attractor without peds is removed and deleted
// 0x608d00
bool CPedAttractorManager::Func_608d00(CPed* ped, CPedAttractor* a, std::vector<CPedAttractor*>* list) {
    if (!a)
        return false;
    int n = list->size();
    CPedAttractor* found = 0;
    for (int i = 0; i < n; i++) {
        found = (*list)[i];
        if (found == a)
            goto matched;
    }
    return false;
matched:
    if (!found)
        return false;
    found->BroadcastDeparture(ped);
    if (Vec_0c(found).size() + Vec_1c(found).size() == 0) {
        for (std::vector<CPedAttractor*>::iterator it = list->begin(); it != list->end(); ++it) {
            if (*it == found) {
                list->erase(it);
                break;
            }
        }
        delete found;
    }
    return true;
}

// 0x608dd0 target: ?clear@?$vector@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@QAEXXZ

// 0x608e00 target: ?_Reserve@?$vector@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@IAEXI@Z

// 0x608e60 target: ?_Reserve@?$vector@PAVCTask@@V?$allocator@PAVCTask@@@std@@@std@@IAEXI@Z

// 0x608ec0 target: ?_Reserve@?$vector@PAVCPedAttractor@@V?$allocator@PAVCPedAttractor@@@std@@@std@@IAEXI@Z

// std::_Uninit_move wrappers (the last argument is an uninitialised iterator tag)
// 0x608f40 target: ??$_Uninitialized_move@PAUCPedTaskPair@@PAU1@V?$allocator@UCPedTaskPair@@@std@@@std@@YAPAUCPedTaskPair@@PAU1@00AAV?$allocator@UCPedTaskPair@@@0@@Z

// 0x608f70 target: ??$_Uninitialized_move@PAUCVector@@PAU1@V?$allocator@UCVector@@@std@@@std@@YAPAUCVector@@PAU1@00AAV?$allocator@UCVector@@@0@@Z

// the ped is done with a: 0x608d00 on a's list (by its type)
// 0x608fa0
bool CPedAttractorManager::BroadcastDeparture(CPed* ped, CPedAttractor* a) {
    if (!a)
        return false;
    if (!IsPedRegisteredWithAnyEffect(ped))
        return false;
    switch (a->GetType()) {
        case 1: return Func_608d00(ped, a, &list_00);
        case 0: return Func_608d00(ped, a, &list_10);
        case 2: return Func_608d00(ped, a, &list_20);
        case 3: return Func_608d00(ped, a, &list_30);
        case 4: return Func_608d00(ped, a, &list_40);
        case 5: return Func_608d00(ped, a, &list_50);
        case 6: return Func_608d00(ped, a, &list_60);
        case 7: return Func_608d00(ped, a, &list_70);
        case 8: return Func_608d00(ped, a, &list_80);
        case 9: return Func_608d00(ped, a, &list_90);
    }
    return false;
}

// 0x6090e0 target: ?push_back@?$vector@PAVCPed@@V?$allocator@PAVCPed@@@std@@@std@@QAEX$$QAPAVCPed@@@Z

// 0x609150 target: ?push_back@?$vector@PAVCTask@@V?$allocator@PAVCTask@@@std@@@std@@QAEX$$QAPAVCTask@@@Z

// 0x6091c0 target: ?push_back@?$vector@PAVCPedAttractor@@V?$allocator@PAVCPedAttractor@@@std@@@std@@QAEX$$QAPAVCPedAttractor@@@Z

// 0x609240 target: ?_Tidy@?$vector@UCPedTaskPair@@V?$allocator@UCPedTaskPair@@@std@@@std@@IAEXXZ

// 0x609280 target: ??$_Umove@PAUCPedTaskPair@@@?$vector@UCPedTaskPair@@V?$allocator@UCPedTaskPair@@@std@@@std@@IAEPAUCPedTaskPair@@PAU2@00@Z

// 0x6092b0 target: ??$_Umove@PAUCVector@@@?$vector@UCVector@@V?$allocator@UCVector@@@std@@@std@@IAEPAUCVector@@PAU2@00@Z

// 0x6092e0
void CPedAttractorManager::Func_6092e0() {
    list_00.clear();
    list_10.clear();
    list_20.clear();
    list_30.clear();
    list_40.clear();
    list_50.clear();
    list_60.clear();
    list_70.clear();
    list_80.clear();
    list_90.clear();
    ObjectPool<CPedAttractorSlot>* pool = gPedAttractorPool;
    for (int i = pool->size; i;) {
        i--;
        CPedAttractor* a = pool->flags[i].free ? 0 : (CPedAttractor*)&pool->objects[i];
        if (!a)
            continue;
        switch (a->GetType()) {
            case 0: ((PedAttractorPtrVectorCalls*)&list_10)->push_back(&a); break;
            case 1: ((PedAttractorPtrVectorCalls*)&list_00)->push_back(&a); break;
            case 2: ((PedAttractorPtrVectorCalls*)&list_20)->push_back(&a); break;
            case 3: ((PedAttractorPtrVectorCalls*)&list_30)->push_back(&a); break;
            case 4: ((PedAttractorPtrVectorCalls*)&list_40)->push_back(&a); break;
            case 5: ((PedAttractorPtrVectorCalls*)&list_50)->push_back(&a); break;
            case 6: ((PedAttractorPtrVectorCalls*)&list_60)->push_back(&a); break;
            case 7: ((PedAttractorPtrVectorCalls*)&list_70)->push_back(&a); break;
            case 8: ((PedAttractorPtrVectorCalls*)&list_80)->push_back(&a); break;
            case 9: ((PedAttractorPtrVectorCalls*)&list_90)->push_back(&a); break;
        }
    }
}

// 0x6095a0 target: ?_Tidy@?$vector@PAVCTask@@V?$allocator@PAVCTask@@@std@@@std@@IAEXXZ

// 0x6095d0 target: ?erase@?$vector@UCPedTaskPair@@V?$allocator@UCPedTaskPair@@@std@@@std@@QAE?AV?$_Vector_iterator@V?$_Vector_val@UCPedTaskPair@@V?$allocator@UCPedTaskPair@@@std@@@std@@@2@V?$_Vector_const_iterator@V?$_Vector_val@UCPedTaskPair@@V?$allocator@UCPedTaskPair@@@std@@@std@@@2@@Z

// 0x609620 target: ?_Tidy@?$vector@UCVector@@V?$allocator@UCVector@@@std@@@std@@IAEXXZ

// (the original's try/catch around the copy only frees and rethrows)
// 0x609650 target: ?reserve@?$vector@UCPedTaskPair@@V?$allocator@UCPedTaskPair@@@std@@@std@@QAEXI@Z

// 0x609740 target: ?reserve@?$vector@UCVector@@V?$allocator@UCVector@@@std@@@std@@QAEXI@Z

// 0x609830
CPedAttractor::~CPedAttractor() {
    if (m_Entity)
        m_Entity->CleanUpOldReference((CEntity**)&m_Entity);
    if (field_2c)
        ::operator delete(field_2c);
    field_2c = 0;
    field_30 = 0;
    field_34 = 0;
    if (field_1c)
        ::operator delete(field_1c);
    field_1c = 0;
    field_20 = 0;
    field_24 = 0;
    if (field_c)
        ::operator delete(field_c);
    field_c = 0;
    field_10 = 0;
    field_14 = 0;
}

// 0x6098d0 target: ??_GCPedAttractor@@UAEPAXI@Z

// 0x609920
CPedAttractor::CPedAttractor(C2dEffectAttractor* fx, CEntity* e, int a3, int maxPeds, float f40, float f44, float f48, float f4c, float f50, float f54, float f58) {
    m_Fx = (void*)fx;
    m_Entity = e;
    field_c = 0;
    field_10 = 0;
    field_14 = 0;
    field_1c = 0;
    field_20 = 0;
    field_24 = 0;
    field_2c = 0;
    field_30 = 0;
    field_34 = 0;
    m_Spacing = f40;
    m_AchieveQueueTime = f44;
    m_MoveState = a3;
    m_AchieveQueueShuffleTime = f48;
    m_MaxNumPeds = maxPeds;
    m_ArriveRange = f4c;
    m_HeadingRange = f50;
    m_DeltaPos = f54;
    m_DeltaHeading = f58;
    if (m_Entity)
        m_Entity->RegisterReference((CEntity**)&m_Entity);
    CMatrix m;
    m.m_attached = 0;
    m.m_ownsAttached = 0;
    CEntity* ent = m_Entity;
    if (ent) {
        if (!ent->m_matrix) {
            ent->AllocateMatrix();
            ent->m_placement.UpdateMatrix(ent->m_matrix);
        }
        m = *ent->m_matrix;
    } else
        m.SetScaleUniform(1.0f);
    m_Pos.FromMultiply(&m, (CVector*)fx);
    CVector v, tmp;
    v = fx->m_vecQueueDir;
    m_QueueDir = *Multiply3x3_MV(&tmp, &m, &v);
    v = fx->m_vecUseDir;
    m_UseDir = *Multiply3x3_MV(&tmp, &m, &v);
    sprintf(field_84, fx->m_szScriptName);
}

// 0x609ac0
bool CPedAttractor::DeRegisterPed(CPed* ped) {
    std::vector<CPedTaskPair>* l = &Vec_2c(this);
    for (std::vector<CPedTaskPair>::iterator p = l->begin(); p != l->end(); ++p) {
        if (p->ped == ped) {
            ((PedTaskPairVectorCalls*)l)->erase(p);
            break;
        }
    }
    // the inlined erase, written out: the real member compiles with other registers here
    for (CPed** it = field_c; it != field_10; it++) {
        if (*it == ped) {
            int nMove = field_10 - (it + 1); // elements after it
            memmove(it, it + 1, nMove * sizeof(CPed*));
            field_10--;
            return true;
        }
    }
    return BroadcastDeparture(ped);
}

// as 0x608d00 with 0x609ac0 for the ped
// 0x609b40
bool CPedAttractorManager::Func_609b40(CPed* ped, CPedAttractor* a, std::vector<CPedAttractor*>* list) {
    if (!a)
        return false;
    int n = list->size();
    CPedAttractor* found = 0;
    for (int i = 0; i < n; i++) {
        if ((*list)[i] == a) {
            found = (*list)[i];
            break;
        }
    }
    if (!found)
        return false;
    found->DeRegisterPed(ped);
    if ((found->field_10 - found->field_c) + (found->field_20 - found->field_1c) == 0) {
        for (std::vector<CPedAttractor*>::iterator it = list->begin(); it != list->end(); ++it) {
            if (*it == found) {
                list->erase(it);
                break;
            }
        }
        delete found;
    }
    return true;
}

// 0x609c10 target: ?_Tidy@?$vector@PAVCPedAttractor@@V?$allocator@PAVCPedAttractor@@@std@@@std@@IAEXXZ

// 0x609c40 target: ?_Reserve@?$vector@UCPedTaskPair@@V?$allocator@UCPedTaskPair@@@std@@@std@@IAEXI@Z

// 0x609cc0 target: ?_Reserve@?$vector@UCVector@@V?$allocator@UCVector@@@std@@@std@@IAEXI@Z

// 0x609d40
CPedAtmAttractor::CPedAtmAttractor(C2dEffectAttractor* fx, CEntity* e, int a3)
    : CPedAttractor(fx, e, a3, 5, 1.0f, 30000.0f, 3000.0f, 0.2f, 0.15f, 0.1f, 0.1f) {}

// CPedAtmAttractor's GetType (vtable 0x8b71b8 slot 0) and std::_Val_type<CPed**> share this code (xor eax, eax;
// ret: identical COMDATs folded by the linker)
// 0x609db0
int CPedAtmAttractor::GetType() { return 0; }

// 0x609dd0 target: ??_GCPedAtmAttractor@@UAEPAXI@Z

// 0x609e30
CPedSeatAttractor::CPedSeatAttractor(C2dEffectAttractor* fx, CEntity* e, int a3)
    : CPedAttractor(fx, e, a3, 1, 1.0f, 30000.0f, 3000.0f, 0.125f, 0.1f, 0.1f, 0.1f) {}

// 0x609e90
int CPedSeatAttractor::GetType() { return 1; }

// 0x609eb0 target: ??_GCPedSeatAttractor@@UAEPAXI@Z

// 0x609f10
CPedStopAttractor::CPedStopAttractor(C2dEffectAttractor* fx, CEntity* e, int a3)
    : CPedAttractor(fx, e, a3, 5, 1.0f, 30000.0f, 3000.0f, 0.2f, 0.1f, 0.1f, 0.1f) {}

// 0x609f70
int CPedStopAttractor::GetType() { return 2; }

// 0x609f90 target: ??_GCPedStopAttractor@@UAEPAXI@Z

// 0x609ff0
CPedPizzaAttractor::CPedPizzaAttractor(C2dEffectAttractor* fx, CEntity* e, int a3)
    : CPedAttractor(fx, e, a3, 5, 1.0f, 30000.0f, 3000.0f, 0.2f, 0.1f, 0.1f, 0.1f) {}

// 0x60a050
int CPedPizzaAttractor::GetType() { return 3; }

// 0x60a060
float CPedPizzaAttractor::GetHeadOfQueueWaitTime() { return 2000.0f; }

// 0x60a080 target: ??_GCPedPizzaAttractor@@UAEPAXI@Z

// 0x60a0e0
CPedShelterAttractor::CPedShelterAttractor(C2dEffectAttractor* fx, CEntity* e, int a3)
    : CPedAttractor(fx, e, a3, 5, 1.0f, 30000.0f, 3000.0f, 0.5f, 6.28f, 0.1f, 0.1f) {}

// 0x60a150
int CPedShelterAttractor::GetType() { return 4; }

// 0x60a170 target: ??_GCPedShelterAttractor@@UAEPAXI@Z

// 0x60a1d0
CPedTriggerScriptAttractor::CPedTriggerScriptAttractor(C2dEffectAttractor* fx, CEntity* e, int a3)
    : CPedAttractor(fx, e, a3, 1, 1.0f, 30000.0f, 3000.0f, 0.125f, 0.1f, 0.1f, 0.1f) {}

// 0x60a230
int CPedTriggerScriptAttractor::GetType() { return 5; }

// 0x60a250 target: ??_GCPedTriggerScriptAttractor@@UAEPAXI@Z

// 0x60a2b0
CPedLookAtAttractor::CPedLookAtAttractor(C2dEffectAttractor* fx, CEntity* e, int a3)
    : CPedAttractor(fx, e, a3, 1, 1.0f, 30000.0f, 3000.0f, 0.125f, 0.1f, 0.1f, 0.1f) {}

// 0x60a310
int CPedLookAtAttractor::GetType() { return 6; }

// 0x60a330 target: ??_GCPedLookAtAttractor@@UAEPAXI@Z

// 0x60a390
CPedScriptedAttractor::CPedScriptedAttractor(C2dEffectAttractor* fx, CEntity* e, int a3)
    : CPedAttractor(fx, e, a3, 1, 1.0f, 30000.0f, 3000.0f, 0.125f, 0.1f, 0.1f, 0.1f) {}

// 0x60a3f0
int CPedScriptedAttractor::GetType() { return 7; }

// 0x60a410 target: ??_GCPedScriptedAttractor@@UAEPAXI@Z

// 0x60a470
CPedParkAttractor::CPedParkAttractor(C2dEffectAttractor* fx, CEntity* e, int a3)
    : CPedAttractor(fx, e, a3, 1, 1.0f, 30000.0f, 3000.0f, 0.125f, 0.1f, 0.1f, 0.1f) {}

// 0x60a4d0
int CPedParkAttractor::GetType() { return 8; }

// 0x60a4f0 target: ??_GCPedParkAttractor@@UAEPAXI@Z

// 0x60a550
CPedStepAttractor::CPedStepAttractor(C2dEffectAttractor* fx, CEntity* e, int a3)
    : CPedAttractor(fx, e, a3, 1, 1.0f, 30000.0f, 3000.0f, 0.125f, 0.1f, 0.1f, 0.1f) {}

// 0x60a5b0
int CPedStepAttractor::GetType() { return 9; }

// 0x60a5d0 target: ??_GCPedStepAttractor@@UAEPAXI@Z

// the ped leaves a: 0x609b40 on a's list (by its type)
// 0x60a630
bool CPedAttractorManager::DeRegisterPed(CPed* ped, CPedAttractor* a) {
    if (!a)
        return false;
    if (!IsPedRegisteredWithAnyEffect(ped))
        return false;
    switch (a->GetType()) {
        case 1: return Func_609b40(ped, a, &list_00);
        case 0: return Func_609b40(ped, a, &list_10);
        case 2: return Func_609b40(ped, a, &list_20);
        case 3: return Func_609b40(ped, a, &list_30);
        case 4: return Func_609b40(ped, a, &list_40);
        case 5: return Func_609b40(ped, a, &list_50);
        case 6: return Func_609b40(ped, a, &list_60);
        case 7: return Func_609b40(ped, a, &list_70);
        case 8: return Func_609b40(ped, a, &list_80);
        case 9: return Func_609b40(ped, a, &list_90);
    }
    return false;
}

// 0x60a770 target: ?push_back@?$vector@UCPedTaskPair@@V?$allocator@UCPedTaskPair@@@std@@@std@@QAEX$$QAUCPedTaskPair@@@Z

// 0x60a820 target: ?push_back@?$vector@UCVector@@V?$allocator@UCVector@@@std@@@std@@QAEX$$QAUCVector@@@Z

// 0x60a8b0
void CPedAttractor::SetTaskForPed(CPed* ped, CTask* task) {
    std::vector<CPedTaskPair>* l = &Vec_2c(this);
    int n = l->size();
    for (int i = 0; i < n; i++) {
        CPedTaskPair* p = &(*l)[i];
        if (p->ped != ped)
            continue;
        if (!p->field_10 && p->task) {
            for (std::vector<CTask*>::iterator it = gAttractorTasks.begin(); it != gAttractorTasks.end(); ++it) {
                if (*it == p->task) {
                    gAttractorTasks.erase(it);
                    break;
                }
            }
            if (p->task)
                delete p->task;
        }
        p->task = task;
        p->field_10 = false;
        gAttractorTasks.push_back(p->task);
        return;
    }
    CPedTaskPair e;
    e.ped = ped;
    e.task = task;
    e.field_8 = -1;
    e.field_c = 0;
    e.field_10 = false;
    ((PedTaskPairVectorCalls*)l)->push_back(&e);
    gAttractorTasks.push_back(e.task);
}

// 0x60abb0
bool CPedAttractor::RegisterPed(CPed* ped) {
    std::vector<CPed*>& waiting = Vec_0c(this);
    for (std::vector<CPed*>::iterator it = waiting.begin(); it != waiting.end(); ++it) {
        if (*it == ped) {
            waiting.erase(it);
            return false;
        }
    }
    if ((field_10 - field_c) + (field_20 - field_1c) >= m_MaxNumPeds)
        return false;
    ((PedPtrVectorCalls*)&Vec_0c(this))->push_back(&ped);
    int slot = field_20 - field_1c;
    CVector pos;
    ComputeAttractPos(slot, &pos);
    float heading;
    ComputeAttractHeading(slot, &heading);
    float f = m_AchieveQueueTime;
    CTask* t = new CTaskComplexGoToAttractor(this, &pos, heading, f, slot, m_MoveState);
    SetTaskForPed(ped, t);
    return true;
}

// the ped joins the queue (+0x1c, leaving +0xc: the others there get their places again) and is
// given the task that uses the attractor
// 0x60ace0
bool CPedAttractor::Func_60ace0(CPed* ped) {
    CPed** it;
    for (it = field_1c; it != field_20; it++)
        if (*it == ped)
            goto queued;
    ((PedPtrVectorCalls*)&Vec_1c(this))->push_back(&ped);
    {
        std::vector<CPed*>& waiting = Vec_0c(this);
        for (std::vector<CPed*>::iterator wi = waiting.begin(); wi != waiting.end(); ++wi) {
            if (*wi == ped) {
                waiting.erase(wi);
                break;
            }
        }
    }
    for (it = field_c; it != field_10;) {
        CPed* p = *it++;
        int slot = field_20 - field_1c;
        CVector pos;
        ComputeAttractPos(slot, &pos);
        float heading;
        ComputeAttractHeading(slot, &heading);
        float f = m_AchieveQueueTime;
        SetTaskForPed(p, new CTaskComplexGoToAttractor(this, &pos, heading, f, slot, 4));
    }
queued:
    CTask* t;
    if (IsAtHeadOfQueue(ped)) {
        if (GetType() == 7)
            t = new CTaskComplexUsePairedAttractor(this);
        else
            t = new CTaskComplexUseAttractor(this);
    } else {
        t = new CTaskComplexWaitAtAttractor(this, GetPedQueueIndex(ped));
    }
    SetTaskForPed(ped, t);
    return true;
}

// 0x60aee0
bool CPedAttractor::BroadcastDeparture(CPed* a0) {
    CPed* ped = a0;
    int n = field_20 - field_1c;
    int idx;
    for (idx = 0; idx < n; idx++)
        if (field_1c[idx] == ped)
            break;
    if (idx == n)
        return false;
    if (idx < 0)
        return false;
    for (int k = idx + 1; k < n; k++) {
        CPed* p = field_1c[k];
        CVector pos;
        ComputeAttractPos(k - 1, &pos);
        float heading;
        ComputeAttractHeading(k - 1, &heading);
        float f = m_AchieveQueueShuffleTime;
        CTaskComplexSequence* seq = new CTaskComplexSequence();
        seq->AddTask(new CTaskSimpleStandStill(k * 2000, false, false, 8.0f));
        seq->AddTask(new CTaskComplexGoToAttractor(this, &pos, heading, f, k - 1, 4));
        SetTaskForPed(p, seq);
    }
    // the inlined erases, written out (the real members compile with other registers here)
    for (CPedTaskPair* p = (CPedTaskPair*)field_2c; p != (CPedTaskPair*)field_30; p++) {
        if (p->ped == ped) {
            for (CPedTaskPair* q = p + 1; q != (CPedTaskPair*)field_30; q++)
                q[-1] = *q;
            field_30 -= sizeof(CPedTaskPair);
            break;
        }
    }
    CPed** it = &field_1c[idx];
    int nMove = field_20 - (it + 1); // elements after it
    memmove(it, it + 1, nMove * sizeof(CPed*));
    field_20--;
    int m1 = field_10 - field_c;
    for (int j = 0; j < m1; j++) {
        CPed* p = field_c[j];
        int slot = field_20 - field_1c;
        CVector pos;
        ComputeAttractPos(slot, &pos);
        float heading;
        ComputeAttractHeading(slot, &heading);
        float f = m_AchieveQueueTime;
        CTask* t = new CTaskComplexGoToAttractor(this, &pos, heading, f, slot, 4);
        SetTaskForPed(p, t);
    }
    return true;
}

// 0x60b1c0
CVector* Func_60b1c0(int i) {
    if (g_c9672c.size() == 0) {
        for (int k = 0; k < 5; k++) {
            CVector v;
            bool close;
            do {
                close = false;
                float a = (float)((float)(rand() / 32767.0) * ((double)TWO_PI - 0.0f) + 0.0);
                float r = (float)((float)(rand() / 32767.0) * (2.0 - 0.0f) + 0.0);
                v.x = cos(a) * r;
                v.y = sin(a) * r;
                v.z = 0.0f;
                int n = g_c9672c.size();
                for (int j = 0; j < n; j++) {
                    CVector* p = &g_c9672c[j];
                    CVector d;
                    d.x = p->x - v.x;
                    d.y = p->y - v.y;
                    d.z = p->z - 0.0f;
                    if (d.x * d.x + d.y * d.y + d.z * d.z < 1.0f) {
                        close = true;
                        break;
                    }
                }
            } while (close);
            g_c9672c.push_back(&v);
        }
    }
    return &g_c9672c[i];
}

// the ped leaves the queue (+0x1c); the peds waiting in +0xc get their places again
// 0x60b350
bool CPedShelterAttractor::BroadcastDeparture(CPed* a0) {
    CPed* ped = a0;
    int n = field_20 - field_1c;
    int idx;
    for (idx = 0; idx < n; idx++)
        if (field_1c[idx] == ped)
            break;
    if (idx == n)
        return false;
    if (idx < 0)
        return false;
    // the inlined erases, written out (the real members compile with other registers here)
    for (CPedTaskPair* p = (CPedTaskPair*)field_2c; p != (CPedTaskPair*)field_30; p++) {
        if (p->ped == ped) {
            for (CPedTaskPair* q = p + 1; q != (CPedTaskPair*)field_30; q++)
                q[-1] = *q;
            field_30 -= sizeof(CPedTaskPair);
            break;
        }
    }
    CPed** it = &field_1c[idx];
    int nMove = field_20 - (it + 1); // elements after it
    memmove(it, it + 1, nMove * sizeof(CPed*));
    field_20--;
    int m = field_10 - field_c;
    for (int i = 0; i < m; i++) {
        CPed* p = field_c[i];
        int slot = field_20 - field_1c;
        CVector pos;
        ComputeAttractPos(slot, &pos);
        float heading;
        ComputeAttractHeading(slot, &heading);
        float f = m_AchieveQueueTime;
        SetTaskForPed(p, new CTaskComplexGoToAttractor(this, &pos, heading, f, slot, 4));
    }
    return true;
}

// the ped arrived at a (in the list): it moves from +0xc to the queue (the rest of +0xc re-sent to
// their places); then the head uses it (0x6555d0 for scripted (7), else 0x654a20), the others wait
// 0x60b4f0
bool CPedAttractorManager::BroadcastArrivalInList(CPed* ped, CPedAttractor* a, std::vector<CPedAttractor*>* list) {
    if (!a)
        return false;
    int n = list->size();
    CPedAttractor* found = 0;
    for (int i = 0; i < n; i++) {
        found = (*list)[i];
        if (found == a)
            goto matched;
    }
    return false;
matched:
    if (!found)
        return false;
    CPed** it;
    for (it = found->field_1c; it != found->field_20; it++)
        if (*it == ped)
            break;
    if (it == found->field_20) {
        ((PedPtrVectorCalls*)&Vec_1c(found))->push_back(&ped);
        for (it = found->field_c; it != found->field_10; it++) {
            if (*it == ped) {
                int nMove = found->field_10 - (it + 1); // elements after it; the inlined erase, written out
                memmove(it, it + 1, nMove * sizeof(CPed*));
                found->field_10--;
                break;
            }
        }
        for (it = found->field_c; it != found->field_10;) {
            int slot = found->field_20 - found->field_1c;
            CPed* p = *it++;
            CVector pos;
            found->ComputeAttractPos(slot, &pos);
            float heading;
            found->ComputeAttractHeading(slot, &heading);
            float f = found->m_AchieveQueueTime;
            CTask* t = new CTaskComplexGoToAttractor(found, &pos, heading, f, slot, 4);
            found->SetTaskForPed(p, t);
        }
    }
    CTask* t;
    if (found->IsAtHeadOfQueue(ped)) {
        if (found->GetType() == 7)
            t = new CTaskComplexUsePairedAttractor(found);
        else
            t = new CTaskComplexUseAttractor(found);
    } else {
        // the original allocates first (before the slot search) and constructs in place; a null block skips both
        void* mem = CTask::operator new(sizeof(CTaskComplexWaitAtAttractor));
        t = 0;
        if (mem != 0) {
            // two construct sites in the original, both on the same block: the slot found in the loop, or -1
            int q = found->field_20 - found->field_1c;
            int i = 0;
            while (i < q && found->field_1c[i] != ped)
                i++;
            if (i < q)
                t = ::new (mem) CTaskComplexWaitAtAttractor(found, i);
            else
                t = ::new (mem) CTaskComplexWaitAtAttractor(found, -1);
        }
    }
    found->SetTaskForPed(ped, t);
    return true;
}

// the list's attractor for (fx, e), made (by the effect's type) and added when there is none; the
// ped joins it
// 0x60b760
CPedAttractor* CPedAttractorManager::RegisterPed(CPed* ped, C2dEffectAttractor* fx, CEntity* e, int a4, std::vector<CPedAttractor*>* list) {
    CPedAttractor* a = 0;
    int n = list->size();
    for (int i = 0; i < n; i++) {
        CPedAttractor* p = (*list)[i];
        if (p->m_Fx == fx && p->m_Entity == e) {
            a = p;
            break;
        }
    }
    if (!a) {
        switch (fx->type) {
            case 0: a = new CPedAtmAttractor(fx, e, a4); break;
            case 1: a = new CPedSeatAttractor(fx, e, a4); break;
            case 2: a = new CPedStopAttractor(fx, e, a4); break;
            case 3: a = new CPedPizzaAttractor(fx, e, a4); break;
            case 4: a = new CPedShelterAttractor(fx, e, a4); break;
            case 5: a = new CPedTriggerScriptAttractor(fx, e, a4); break;
            case 6: a = new CPedLookAtAttractor(fx, e, a4); break;
            case 7: a = new CPedScriptedAttractor(fx, e, a4); break;
            case 8: a = new CPedParkAttractor(fx, e, a4); break;
            case 9: a = new CPedStepAttractor(fx, e, a4); break;
            default: return a;
        }
        ((PedAttractorPtrVectorCalls*)list)->push_back(&a);
        if (!a)
            return a;
    }
    a->RegisterPed(ped);
    return a;
}

// place a0: the shelter's point a0 (0x60b1c0) around the effect
// 0x60ba00
void CPedShelterAttractor::ComputeAttractPos(int a0, CVector* a1) {
    if (!m_Fx)
        return;
    const CVector& pos = m_Pos;
    const CVector& d = *Func_60b1c0(a0);
    *a1 = pos + d;
}

// Explicit instantiations come after the code that uses the vectors: the original's callers were compiled before
// the members (a member instantiated earlier is inlined into later callers).
template class std::vector<CPed*>;          // an attractor's ped lists (+0xc, +0x1c)
template class std::vector<CPedTaskPair>;   // an attractor's +0x2c entries
template class std::vector<CTask*>;         // the tasks the attractors handed out and nobody took yet (0xc9671c)
template class std::vector<CVector>;        // the shelter attractor's offsets (0xc9672c)
template class std::vector<CPedAttractor*>; // the manager's lists
// the iterator members the original keeps out of line (post-increment)
#if !defined(GTA_PORT) && !defined(__clang__) // MSVC STL internals
template class std::_Vector_const_iterator<std::_Vector_val<CPed*, std::allocator<CPed*>>>;
template class std::_Vector_iterator<std::_Vector_val<CPed*, std::allocator<CPed*>>>;
template class std::_Vector_const_iterator<std::_Vector_val<CPedTaskPair, std::allocator<CPedTaskPair>>>;
template class std::_Vector_const_iterator<std::_Vector_val<CTask*, std::allocator<CTask*>>>;
#endif

// Small out-of-line accessors recovered from retail; original owning type is unestablished.
// 0x607570
unsigned Func_607570() { return 0x3fffffff; }

// 0x6075b0
unsigned Func_6075b0() { return 0xccccccc; }

// 0x607600
unsigned Func_607600() { return 0x3fffffff; }

// 0x607640
unsigned Func_607640() { return 0x15555555; }

// 0x607690
unsigned Func_607690() { return 0x3fffffff; }
