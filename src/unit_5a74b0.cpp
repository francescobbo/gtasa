#include "Vector.h"
#include "DraftArg.h"
#include <windows.h>
#include "Entity.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "Unk_56061a.h"
#include "Interior.h"

// Unit 0x5a74b0-0x5b0b80 (split from unit_56061a.cpp; start: medium objmap boundary).
class CUnk_56061a;

class CUnk_5a74b0 { // placeholder: class unknown (row 0x5a74b0)
public:
    void Func_5aa7d0(int a0);
    void Func_5aa200(int a0);
    bool Func_5aa230(int a0);                                                                                          // 0x5aa230
    int Func_5aa280();                                                                                                 // 0x5aa280
    bool Func_5aa340(int id, int* outEntry, int* outObj);                                                              // 0x5aa340
    bool Func_5aa430(int kind, float x, float y, float z, float radius, char** outEntry, int* outObj, float* outDist); // 0x5aa430
    void Func_5a9860(int p1, int p2, int mode, int p4, int p5, int p6);                                                // 0x5a9860
    void Func_5ad2b0(int a0, int a1, int a2, int a3);                                                                  // 0x5ad2b0
    char pad_0[0xf];
    char field_f;    // +0xf
    int field_10[1]; // +0x10
    char pad_14[0x64];
    int field_78[1]; // +0x78
};

// 0x5aa200
void CUnk_5a74b0::Func_5aa200(int a0) {
    int i;
    for (i = 0; i < 8; i++) {
        if (!field_10[i]) {
            field_10[i] = a0;
            field_f++;
            return;
        }
    }
}

// 0x5aa7c0
int CUnk_56061a_3::Func_5aa7c0(int a0) { return field_38[a0]; }

// 0x5aa7d0
void CUnk_5a74b0::Func_5aa7d0(int a0) {
    int i;
    for (i = 0; i < 16; i++) {
        if (!field_78[i]) {
            field_78[i] = a0;
            return;
        }
    }
}

// 0x5aa800
int CUnk_56061a::Func_5aa800() { return field_8; }

// 0x5adfc0
void CUnk_56061a::Func_5adfc0(char a0) { field_4750 = a0; }

// 0x5adfd0
void CUnk_56061a::Func_5adfd0(char a0) { field_4751 = a0; }

// 0x5adfe0
void CUnk_56061a::Func_5adfe0(char a0) { field_4752 = a0; }

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_9433dc; // 0x9433dc
// 0x89b4b0 target: ??__Eg_c3c780@@YAXXZ
float g_c3c780 = g_9433dc * 10.0; // 0xc3c780
extern float g_9433f0;            // 0x9433f0
// 0x89b4f0 target: ??__Eg_c40ee4@@YAXXZ
float g_c40ee4 = g_9433f0 * 10.0; // 0xc40ee4

#include "Unk_5a74b0.h"

// 0x5a74b0 (draft: the random cell pick and spawn calls are Ghidra's reading; not matched yet)
extern unsigned int gLastSpawnTime_c40edc;                                                      // 0xc40edc
extern const double g_8a1cf8;                                                                   // 0x8a1cf8
extern double gDraft_8a1dd0;                                                                    // 0x8a1dd0
extern double gDraft_8a1bc8;                                                                    // 0x8a1bc8
extern double gDraft_8a1d60;                                                                    // 0x8a1d60
extern unsigned short gDraft_93fe24;                                                            // 0x93fe24
extern int gTimeMs;                                                                             // 0xc0fd74
unsigned short Func_853e0c();                                                                   // 0x853e0c
void Func_8225a0(float* out, const float* in, int n, void* m);                                  // 0x8225a0
void Func_45b650(float x, float y, float z, int model, int a4, int a5, int a6, int a7, int a8); // 0x45b650
void Func_45ba10(DArg x, DArg y, DArg z, int type, int a4, int a5, int a6, int a7);             // 0x45ba10

// 0x5a74b0
void __fastcall Func_5a74b0(int param_1) {
    if (!(179999u < (unsigned int)(gTimeMs - gLastSpawnTime_c40edc))) return;
    unsigned char* cfg = *(unsigned char**)(param_1 + 0x14);
    int spawned = 0;
    for (int tries = 0; tries < 100; ++tries) {
        if (spawned > 0) return;
        int x = (int)((float)Func_853e0c() * (float)g_8a1cf8);
        int y = (int)((float)Func_853e0c() * (float)g_8a1cf8);
        signed char cell = *(signed char*)(param_1 + 0x68 + y + x * 0x1e);
        if (!(x < cfg[2] && y < cfg[3] && x >= 0 && y >= 0 &&
              (cell == 0 || cell == 3 || cell == 4)))
            continue;
        float d = (float)gDraft_8a1dd0;
        float pos[3];
        pos[0] = (float)x + (float)(-(int)cfg[2]) * d + d;
        pos[1] = (float)(-(int)cfg[3]) * d + (float)y + d;
        pos[2] = d * (float)(-(int)cfg[4]);
        Func_8225a0(pos, pos, 1, (char*)param_1 + 0x18);
        int h = (int)((float)Func_853e0c() * (float)g_8a1cf8);
        if (h < 0x4b) {
            float size = (float)Func_853e0c() * (float)g_8a1cf8 * (float)gDraft_8a1bc8;
            Func_45b650(pos[0], pos[1], pos[2], gDraft_93fe24, 8, (int)(size + 0.5f) + 10, 0, 0, 0);
        } else {
            pos[2] = pos[2] + d;
            int h2 = (int)((float)Func_853e0c() * (float)g_8a1cf8);
            int type;
            if (h2 < 0x28) type = 5;
            else if (h2 < 0x50) type = 0x16;
            else type = (h2 > 0x59) ? 25 : 4;
            float len = (float)Func_853e0c() * (float)g_8a1cf8 * (float)gDraft_8a1d60;
            Func_45ba10(pos[0], pos[1], pos[2], type, 3, (int)(len + 0.5f) + 3, 0, 0);
        }
        spawned++;
    }
}

// 0x5a7770
CRec_5a7770::CRec_5a7770() {
    field_3ec = -1;
    field_3f0 = -1;
}

// 0x5adf40
CRec_5adf40::CRec_5adf40() {}
// 0x5adf50
CRec_5adf40::~CRec_5adf40() {}

// the first node holding id (0 when none)
// 0x5ae1b0
CNode_5ae1b0* CUnk_5ae470::Func_5ae1b0(int id) {
    for (CNode_5ae1b0* n = (CNode_5ae1b0*)m_list428c.head; n; n = n->next)
        for (int i = 0; i < n->numIds; i++)
            if (n->ids[i] == id)
                return n;
    return 0;
}

// 0x5ae1f0
bool CUnk_5ae470::Func_5ae1f0(int id) {
    for (CNode_5ae1b0* n = (CNode_5ae1b0*)m_list428c.head; n; n = n->next)
        if ((*(signed char*)&n->pad_e[0]) == id)
            return true;
    return false;
}

// 0x5ae220
bool CUnk_5ae470::Func_5ae220(void* p) {
    int* ids = (int*)((char*)this + 0x42a8);
    int n = (*(int*)&this->pad_42a4[0]);
    int id = *(int*)((char*)p + 8);
    unsigned i = 0;
    if (n > 0) {
        do {
            if (*ids == id)
                return true;
            i++;
            ids++;
        } while ((int)i < n);
    }
    return false;
}

// 0x5ae460
void CUnk_5ae470::Func_5ae460(CListNode_4b0300* node) { m_list3ca0.AddToFront(node); }

// 0x5ae470
CUnk_5ae470::CUnk_5ae470() {
    m_rect.left = 1000000.0f;
    m_rect.top = 1000000.0f;
    m_rect.right = -1000000.0f;
    m_rect.bottom = -1000000.0f;
}

extern CPlaceable gCamera; // 0xbfc448 (the camera's placeable part)
// the nearest-to-camera entries first; when all points together exceed max, entries are taken in that
// order while they fit and lie within radius, the rest get skip
// 0x5ae9d0
void CUnk_5ae470::Func_5ae9d0(CEntry_5ae9d0* e, int n, int max, float radius) {
    float r2 = radius * radius;
    int total = 0;
    int i;
    for (i = 0; i < n; i++)
        total += e[i].count;
    if (total <= max)
        return;
    for (i = 0; i < n; i++) {
        e[i].minDist = 100000000.0f;
        for (int j = 0; j < e[i].count; j++) {
            CEntity* ent = e[i].entity;
            if (!ent->m_matrix) {
                ent->AllocateMatrix();
                ent->m_placement.UpdateMatrix(ent->m_matrix);
            }
            CVector p;
            MultiplyMatrixWithVector(&p, ent->m_matrix, &e[i].points[j]->offset);
            CVector* cam = gCamera.m_matrix ? &gCamera.m_matrix->pos : (CVector*)&gCamera.m_placement;
            float dx = cam->x - p.x;
            float dy = cam->y - p.y;
            float dz = 0.0f;
            float d = dx * dx + dy * dy + dz * dz;
            if (d < e[i].minDist)
                e[i].minDist = d;
        }
    }
    for (i = 0; i < n - 1; i++)
        for (int k = i + 1; k < n; k++)
            if (e[k].minDist < e[i].minDist) {
                CEntry_5ae9d0 t = e[i];
                e[i] = e[k];
                e[k] = t;
            }
    int sum = 0;
    for (i = 0; i < n; i++) {
        int s = e[i].count + sum;
        if (s <= max && e[i].minDist <= r2)
            sum = s;
        else
            e[i].skip = true;
    }
}

#include "Task.h"
#include "BaseModelInfo.h"
struct CTaskMgr_5aef {
    CTask* Func_6ad8d0(); // 0x6ad8d0 first non-null primary task
};
char* FindPlayerPed(int player); // 0x560ee0
extern int gTimeMs;              // 0xc0fd74
// rebuilds the active nodes from up to 0x20 candidates (none while field_4750 is set); true when a
// record was handed out
// 0x5aef60
bool CUnk_5ae470::Func_5aef60() {
    CEntry_5ae9d0 e[0x20];
    if (field_4750)
        return false;
    int n = 0;
    bool added = false;
    CPed* ped = (CPed*)(FindPlayerPed(-1));
    if (((char*)ped)[0x2f] && field_4751) {
        CTaskMgr_5aef* tm = (CTaskMgr_5aef*)(*(char**)(((char*)ped) + 0x47c) + 4);
        if (tm->Func_6ad8d0() && tm->Func_6ad8d0()->GetTaskType() != 0x2c5)
            n = Func_5aedc0(e, 0x20);
    }
    Func_5ae9d0(e, n, 8, 20.0f);
    CList_4b0300* active = &m_list428c;
    CNode_5ae1b0* next;
    for (CNode_5ae1b0* node = (CNode_5ae1b0*)active->head; node; node = next) {
        next = node->next;
        int i;
        for (i = 0; i < n; i++)
            if (node->entity == e[i].entity && node->id == e[i].points[0]->id && !e[i].skip)
                break;
        if (i < n)
            continue;
        node->Func_5aae60();
        active->Remove((CListNode_4b0300*)node);
        m_list4298.AddToFront((CListNode_4b0300*)node);
    }
    for (int i = 0; i < n; i++) {
        if (e[i].skip)
            continue;
        bool found = false;
        for (CNode_5ae1b0* node = (CNode_5ae1b0*)active->head; node; node = node->next)
            if (node->entity == e[i].entity && node->id == e[i].points[0]->id)
                found = true;
        if (found)
            continue;
        CNode_5ae1b0* node = (CNode_5ae1b0*)m_list4298.RemoveHead();
        CEntity* ent = e[i].entity;
        node->Func_5aa1a0(ent, e[i].points[0]->id);
        node->field_30 = field_473c;
        active->AddToFront((CListNode_4b0300*)node);
        int count = e[i].count;
        for (int j = 0; j < count; j++) {
            CRec_5a7770* r = (CRec_5a7770*)m_list3ca0.RemoveHead();
            if (r) {
                CVector* pos = ent->m_matrix ? &ent->m_matrix->pos : (CVector*)&ent->m_placement;
                r->m_pair.field_8 = (int)(pos->y * pos->x * pos->z) + e[i].vals[j];
                r->field_14 = &e[i].points[j]->field_10;
                r->m_node = node;
                r->field_10 = ((unsigned char*)ent)[0x2f];
                r->Func_5a93b0(e[i].points[j]);
                node->Func_5aa200(r);
                added = true;
            }
        }
        node->Func_5aaf50();
        field_4754 = gTimeMs;
    }
    for (CNode_5ae1b0* node = (CNode_5ae1b0*)active->head; node; node = node->next)
        node->Func_5ac5b0();
    return added;
}

// Field offsets follow the original object layout.
class CBulkView_5a74b0 {
public:
    int Func_5aa2f0(int param_2);
};

#pragma auto_inline(off) // the original calls it, ours inlined it into 0x5aef60
// 0x5aa1a0
void CNode_5ae1b0::Func_5aa1a0(CEntity* p_param_2, int p_param_3) {
    unsigned int param_2 = (unsigned int)(intptr_t)p_param_2;
    unsigned char param_3 = (unsigned char)p_param_3;
    CNode_5ae1b0* param_1 = this;
    unsigned int* puVar1;
    int iVar2;

    (*(unsigned int*)&this->pad_e[2]) = 0;
    (*(unsigned int*)&this->pad_e[6]) = 0;
    (*(unsigned int*)&this->pad_e[10]) = 0;
    (*(unsigned int*)&this->pad_e[14]) = 0;
    (*(unsigned int*)&this->pad_e[18]) = 0;
    (*(unsigned int*)&this->pad_e[22]) = 0;
    (*(unsigned int*)&this->pad_e[26]) = 0;
    (*(unsigned int*)&this->pad_e[30]) = 0;
    puVar1 = (unsigned int*)((char*)param_1 + 0x78);
    iVar2 = 0x10;
    do {
        puVar1[-0x10] = 0;
        *puVar1 = 0;
        puVar1 = puVar1 + 1;
        iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
    (*(unsigned int*)&this->entity) = param_2;
    (*(unsigned char*)&this->id) = param_3;
    (*(unsigned char*)&this->pad_e[1]) = 0;
    this->field_b8 = 0;
    (*(unsigned short*)&this->pad_34) = 0;
    this->field_ba = 0;
    return;
}
#pragma auto_inline(on)

// 0x5aa2f0
int CBulkView_5a74b0::Func_5aa2f0(int param_2) {
    int param_1 = (intptr_t)this;
    int iVar1;
    int iVar2;
    char* pcVar3;
    int iVar4;
    int* piVar5;
    int iVar6;

    iVar2 = 0;
    piVar5 = (int*)(param_1 + 0x10);
    iVar6 = 8;
    do {
        iVar1 = *piVar5;
        if ((iVar1 != 0) && (iVar4 = (int)*(char*)(iVar1 + 0x40d), 0 < iVar4)) {
            pcVar3 = (char*)(iVar1 + 0x590);
            do {
                if (*pcVar3 == param_2) {
                    iVar2 = iVar2 + 1;
                }
                pcVar3 = pcVar3 + 0x20;
                iVar4 = iVar4 + -1;
            } while (iVar4 != 0);
        }
        piVar5 = piVar5 + 1;
        iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
    return iVar2;
}

// 0x5ae0e0
void CUnk_5ae470::Func_5ae0e0(int param_2) {
    int param_1 = (intptr_t)this;
    char cVar1;

    if (*(int*)(param_2 + 0x38) == 0) {
        cVar1 = *(char*)(param_2 + 0x32);
    } else {
        cVar1 = *(char*)(*(int*)(param_2 + 0x38) + 0x32);
    }
    if (cVar1 != '\0') {
        if ((((this->m_rect.bottom != *(float*)(param_2 + 0xc)) ||
              (this->m_rect.top != *(float*)(param_2 + 0x14))) ||
             (this->m_rect.left != *(float*)(param_2 + 8))) ||
            (this->m_rect.right != *(float*)(param_2 + 0x10))) {
            (*(unsigned int*)&this->pad_42a4[260]) = 0;
            (*(unsigned int*)&this->pad_42a4[0]) = 0;
            (*(unsigned int*)&this->pad_42a4[1160]) = 0x1010101;
            (*(unsigned int*)&this->pad_42a4[1164]) = 0x1010101;
            (*(unsigned int*)&this->pad_42a4[1168]) = 0x1010101;
            (*(unsigned int*)&this->pad_42a4[1172]) = 0x1010101;
        }
        this->field_473c = param_2;
        (*(unsigned int*)&this->m_rect.left) = *(unsigned int*)(param_2 + 8);
        (*(unsigned int*)&this->m_rect.bottom) = *(unsigned int*)(param_2 + 0xc);
        (*(unsigned int*)&this->m_rect.right) = *(unsigned int*)(param_2 + 0x10);
        (*(unsigned int*)&this->m_rect.top) = *(unsigned int*)(param_2 + 0x14);
    }
    return;
}

// 0x5ae260
int CUnk_5ae470::Func_5ae260(int param_2, int param_3, float param_4, float param_5, float param_6) {
    int param_1 = (intptr_t)this;
    int* piVar1;
    int iVar2;

    iVar2 = 0;
    if (0 < (*(int*)&this->pad_42a4[260])) {
        piVar1 = (int*)(param_1 + 0x43b0);
        do {
            if ((((piVar1[1] == param_2) && (*piVar1 == param_3)) && (param_4 == (float)piVar1[2])) &&
                ((param_5 == (float)piVar1[3] && (param_6 == (float)piVar1[4])))) {
                return iVar2;
            }
            iVar2 = iVar2 + 1;
            piVar1 = piVar1 + 7;
        } while (iVar2 < (*(int*)&this->pad_42a4[260]));
    }
    return -1;
}

// 0x5ae2f0
int CUnk_5ae470::Func_5ae2f0(int param_2) {
    int param_1 = (intptr_t)this;
    int iVar1;
    int* piVar2;

    iVar1 = 0;
    if (0 < (*(int*)&this->pad_42a4[260])) {
        piVar2 = (int*)(param_1 + 0x43ac);
        do {
            if (*piVar2 == param_2) {
                return iVar1;
            }
            iVar1 = iVar1 + 1;
            piVar2 = piVar2 + 7;
        } while (iVar1 < (*(int*)&this->pad_42a4[260]));
    }
    return -1;
}

// 0x5ae330
void CUnk_5ae470::Func_5ae330(int param_2, unsigned char param_3) {
    int param_1 = (intptr_t)this;
    int iVar1;
    int* piVar2;

    iVar1 = 0;
    if (0 < (*(int*)&this->pad_42a4[260])) {
        piVar2 = (int*)(param_1 + 0x43ac);
        while (*piVar2 != param_2) {
            iVar1 = iVar1 + 1;
            piVar2 = piVar2 + 7;
            if ((*(int*)&this->pad_42a4[260]) <= iVar1) {
                return;
            }
        }
        *(unsigned char*)(param_1 + 0x43c4 + iVar1 * 0x1c) = param_3;
    }
    return;
}

void BulkCall_62e8f0(unsigned int*); // 0x62e8f0

// Field offsets follow the original object layout.
class CBulkCallView_5a74b0 {
public:
    void Func_5aaa50(int param_2);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x36];
    char field_36; // +0x36
};

// 0x5aaa50
void CBulkCallView_5a74b0::Func_5aaa50(int param_2) {
    CBulkCallView_5a74b0* param_1 = this;
    int* piVar1;
    int iVar2;

    iVar2 = 0;
    piVar1 = (int*)((char*)param_1 + 0x38);
    while ((*piVar1 == 0 || (*piVar1 != param_2))) {
        iVar2 = iVar2 + 1;
        piVar1 = piVar1 + 1;
        if (0xf < iVar2) {
            return;
        }
    }
    BulkCall_62e8f0((unsigned int*)(param_2));
    *(unsigned int*)((char*)param_1 + 0x38 + iVar2 * 4) = 0;
    param_1->field_36 = param_1->field_36 + -1;
    return;
}

class CTypedBulkCall_404b30 {
public:
    int Call(); // 0x404b30
};
class CTypedBulkCall_5a6860 {
public:
    int Call(float*, float, float, float); // 0x5a6860
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    const unsigned char* field_14; // +0x14
    float field_18;                // +0x18
    float field_1c;                // +0x1c
    float field_20;                // +0x20
    char pad_24[0x4];
    float field_28; // +0x28
    float field_2c; // +0x2c
    float field_30; // +0x30
    char pad_34[0x4];
    float field_38; // +0x38
    float field_3c; // +0x3c
    float field_40; // +0x40
    char pad_44[0x4];
    float field_48; // +0x48
    float field_4c; // +0x4c
    float field_50; // +0x50
};
class CTypedBulkCall_5a6a60 {
public:
    void Call(); // 0x5a6a60
};
class CTypedBulkCall_5a6ba0 {
public:
    void Call(int, int, int, int, int, char); // 0x5a6ba0
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    unsigned char* field_14; // +0x14
};
class CTypedBulkCall_5a7330 {
public:
    unsigned int Call(unsigned char, float, float, int, unsigned int); // 0x5a7330
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    const unsigned char* field_14; // +0x14
    char pad_18[0x3f5];
    signed char field_40d; // +0x40d
};
class CTypedBulkCall_5a7870 {
public:
    void Call(int, int, int*, int*, int*, int*, int); // 0x5a7870
};
class CTypedBulkCall_5a8200 {
public:
    unsigned int Call(); // 0x5a8200
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    int field_14; // +0x14
    char pad_18[0x3e8];
    float field_400; // +0x400
    float field_404; // +0x404
};
class CTypedBulkCall_5a6670 {
public:
    unsigned int Call(int, int, unsigned int, unsigned int); // 0x5a6670
};
class CTypedBulkCall_5a8c20 {
public:
    unsigned int Call(char, int, float, float, float, float); // 0x5a8c20
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x8];
    int field_8; // +0x8
    char pad_c[0x4];
    unsigned char field_10; // +0x10
    char pad_11[0x3];
    int field_14; // +0x14
};
class CTypedBulkCall_5af3d0 {
public:
    unsigned int Call(int, float, float, unsigned int, unsigned int, int); // 0x5af3d0
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    int field_14; // +0x14
};
extern double gTypedDraft_8a1d38;                                    // 0x8a1d38
extern double gTypedDraft_8a1dc0;                                    // 0x8a1dc0
extern double gTypedDraft_8a1dd0;                                    // 0x8a1dd0
void TypedBulkCall_45b480(float, float, float, float, float, float); // 0x45b480

// Field offsets follow the original object layout.
class CTypedBulkView_5a74b0 {
public:
    unsigned int Func_5afb50(unsigned int param_2, int param_3, float param_4, int param_5);
};

// 0x5a77d0
void CRec_5a7770::Func_5a77d0() {
    int param_1 = (intptr_t)this;
    float fVar1;

    fVar1 = (float)gTypedDraft_8a1d38;
    TypedBulkCall_45b480((float)((*(float*)&this->pad_18[48]) - fVar1), (float)((*(float*)&this->pad_18[48]) + fVar1), (float)((*(float*)&this->pad_18[52]) - fVar1), (float)((*(float*)&this->pad_18[52]) + fVar1), (float)((*(float*)&this->pad_18[56]) - fVar1), (float)((*(float*)&this->pad_18[56]) + fVar1));
    ((CTypedBulkCall_5a6a60*)(param_1))->Call();
    return;
}

// 0x5a7870
void CRec_5a7770::Func_5a7870(int param_2, int param_3, int* param_4, int* param_5, int* param_6, int* param_7, int param_8) {
    int param_1 = (intptr_t)this;
    int iVar1;
    int iVar2;

    while (true) {
        if (0 < param_2) {
            iVar1 = param_2 + -1;
            if ((((iVar1 < (int)(unsigned int)*(unsigned char*)((*(int*)&this->field_14) + 2)) &&
                  (param_3 < (int)(unsigned int)*(unsigned char*)((*(int*)&this->field_14) + 3))) &&
                 (-1 < iVar1)) &&
                (((-1 < param_3 && (*(char*)(param_3 + iVar1 * 0x1e + 0x68 + param_1) == '\x05')) &&
                  (iVar2 = param_3 + param_2 * 0x1e, *(int*)(param_8 + -0x78 + iVar2 * 4) == 0)))) {
                *(unsigned int*)(param_8 + -0x78 + iVar2 * 4) = 1;
                if (iVar1 < *param_4) {
                    *param_4 = iVar1;
                }
                ((CTypedBulkCall_5a7870*)(param_1))->Call((int)(iVar1), (int)(param_3), (int*)(param_4), (int*)(param_5), (int*)(param_6), (int*)(param_7), (int)(param_8));
            }
        }
        if (((param_3 < 0x1d) && (param_2 < (int)(unsigned int)*(unsigned char*)((*(int*)&this->field_14) + 2))) &&
            ((iVar1 = param_3 + 1, iVar1 < (int)(unsigned int)*(unsigned char*)((*(int*)&this->field_14) + 3) &&
                                       ((((-1 < param_2 && (-1 < iVar1)) &&
                                          (*(char*)(iVar1 + param_2 * 0x1e + 0x68 + param_1) == '\x05')) &&
                                         (iVar2 = param_2 * 0x1e + param_3, *(int*)(param_8 + 4 + iVar2 * 4) == 0)))))) {
            *(unsigned int*)(param_8 + 4 + iVar2 * 4) = 1;
            if (*param_7 < iVar1) {
                *param_7 = iVar1;
            }
            ((CTypedBulkCall_5a7870*)(param_1))->Call((int)(param_2), (int)(iVar1), (int*)(param_4), (int*)(param_5), (int*)(param_6), (int*)(param_7), (int)(param_8));
        }
        if (param_2 < 0x1d) {
            iVar1 = param_2 + 1;
            if (((iVar1 < (int)(unsigned int)*(unsigned char*)((*(int*)&this->field_14) + 2)) &&
                 (param_3 < (int)(unsigned int)*(unsigned char*)((*(int*)&this->field_14) + 3))) &&
                (((-1 < iVar1 &&
                   ((-1 < param_3 && (*(char*)(param_3 + iVar1 * 0x1e + 0x68 + param_1) == '\x05')))) &&
                  (iVar2 = param_3 + (param_2 + 1) * 0x1e, *(int*)(param_8 + iVar2 * 4) == 0)))) {
                *(unsigned int*)(param_8 + iVar2 * 4) = 1;
                if (*param_5 < iVar1) {
                    *param_5 = iVar1;
                }
                ((CTypedBulkCall_5a7870*)(param_1))->Call((int)(iVar1), (int)(param_3), (int*)(param_4), (int*)(param_5), (int*)(param_6), (int*)(param_7), (int)(param_8));
            }
        }
        if ((((param_3 < 1) || ((int)(unsigned int)*(unsigned char*)((*(int*)&this->field_14) + 2) <= param_2)) ||
             (iVar1 = param_3 + -1, (int)(unsigned int)*(unsigned char*)((*(int*)&this->field_14) + 3) <= iVar1)) ||
            (((param_2 < 0 || (iVar1 < 0)) ||
              ((*(char*)(iVar1 + param_2 * 0x1e + 0x68 + param_1) != '\x05' ||
                (iVar2 = param_2 * 0x1e + param_3, *(int*)(param_8 + -4 + iVar2 * 4) != 0)))))) break;
        *(unsigned int*)(param_8 + -4 + iVar2 * 4) = 1;
        if (iVar1 < *param_6) {
            *param_6 = iVar1;
        }
        param_3 = param_3 + -1;
    }
    return;
}

// 0x5aadd0
void CNode_5ae1b0::Func_5aadd0() {
    int param_1 = (intptr_t)this;
    unsigned int uVar1;
    int* piVar2;
    int iVar3;

    iVar3 = 0;
    (*(unsigned char*)&this->pad_34[1]) = (*(unsigned char*)&this->pad_34[0]);
    (*(unsigned char*)&this->pad_34[0]) = 0;
    if ('\0' < this->pad_e[1]) {
        piVar2 = (int*)(param_1 + 0x10);
        while (true) {
            uVar1 = ((CTypedBulkCall_5a8200*)(*piVar2))->Call();
            if ((char)uVar1 != '\0') break;
            iVar3 = iVar3 + 1;
            piVar2 = piVar2 + 1;
            if (this->pad_e[1] <= iVar3) {
                return;
            }
        }
        (*(unsigned char*)&this->pad_34[0]) = 1;
    }
    return;
}

// 0x5ad370
void CRec_5a7770::Func_5ad370(int param_2, int param_3, unsigned int param_4) {
    int param_1 = (intptr_t)this;
    if (param_2 == 0) {
        ((CTypedBulkCall_5a7330*)(param_1))->Call((unsigned char)(1), (float)((float)param_3 + (float)0.5), (float)((float)(int)(*(unsigned char*)((*(int*)&this->field_14) + 3) - 1) - (float)1.0), (int)(2), (unsigned int)(param_4));
        return;
    }
    if (param_2 == 2) {
        ((CTypedBulkCall_5a7330*)(param_1))->Call((unsigned char)(1), (float)((float)param_3 + (float)0.5), (float)(1.0), (int)(0), (unsigned int)(param_4));
        return;
    }
    if (param_2 == 1) {
        ((CTypedBulkCall_5a7330*)(param_1))->Call((unsigned char)(1), (float)(1.0), (float)((float)param_3 + (float)0.5), (int)(3), (unsigned int)(param_4));
        return;
    }
    if (param_2 == 3) {
        ((CTypedBulkCall_5a7330*)(param_1))->Call((unsigned char)(1), (float)((float)(int)(*(unsigned char*)((*(int*)&this->field_14) + 2) - 1) - (float)1.0), (float)((float)param_3 + (float)0.5), (int)(1), (unsigned int)(param_4));
    }
    return;
}

// 0x5ad470
void CRec_5a7770::Func_5ad470(int param_2, int param_3, unsigned int param_4) {
    int param_1 = (intptr_t)this;
    float fVar1;
    float fVar2;

    if (param_2 == 0) {
        fVar1 = (float)0.5;
        fVar2 = (float)(int)(*(unsigned char*)((*(int*)&this->field_14) + 3) - 1) - (float)1.0;
        ((CTypedBulkCall_5a7330*)(param_1))->Call((unsigned char)(1), (float)((float)param_3 + fVar1), (float)(fVar2), (int)(2), (unsigned int)(param_4));
        ((CTypedBulkCall_5a7330*)(param_1))->Call((unsigned char)(1), (float)((float)param_3 + fVar1 + (float)1.0), (float)(fVar2), (int)(2), (unsigned int)(param_4));
        return;
    }
    if (param_2 == 2) {
        fVar1 = (float)0.5;
        ((CTypedBulkCall_5a7330*)(param_1))->Call((unsigned char)(1), (float)((float)param_3 + fVar1), (float)(1.0), (int)(0), (unsigned int)(param_4));
        ((CTypedBulkCall_5a7330*)(param_1))->Call((unsigned char)(1), (float)((float)param_3 + fVar1 + (float)1.0), (float)(1.0), (int)(0), (unsigned int)(param_4));
        return;
    }
    if (param_2 == 1) {
        fVar1 = (float)0.5;
        ((CTypedBulkCall_5a7330*)(param_1))->Call((unsigned char)(1), (float)(1.0), (float)((float)param_3 + fVar1), (int)(3), (unsigned int)(param_4));
        ((CTypedBulkCall_5a7330*)(param_1))->Call((unsigned char)(1), (float)(1.0), (float)((float)param_3 + fVar1 + (float)1.0), (int)(3), (unsigned int)(param_4));
        return;
    }
    if (param_2 == 3) {
        fVar1 = (float)(int)(*(unsigned char*)((*(int*)&this->field_14) + 2) - 1) - (float)1.0;
        fVar2 = (float)0.5;
        ((CTypedBulkCall_5a7330*)(param_1))->Call((unsigned char)(1), (float)(fVar1), (float)((float)param_3 + fVar2), (int)(1), (unsigned int)(param_4));
        ((CTypedBulkCall_5a7330*)(param_1))->Call((unsigned char)(1), (float)(fVar1), (float)((float)param_3 + fVar2 + (float)1.0), (int)(1), (unsigned int)(param_4));
    }
    return;
}

// 0x5ae380
unsigned int CUnk_5ae470::Func_5ae380(unsigned int param_2) {
    int param_1 = (intptr_t)this;
    int iVar1;
    int iVar2;
    int iVar3;
    int* piVar4;

    iVar1 = (*(int*)&this->m_list428c.head);
    do {
        if (iVar1 == 0) {
            return 0;
        }
        iVar3 = 0;
        piVar4 = (int*)(iVar1 + 0x10);
        do {
            if ((*piVar4 != 0) &&
                (iVar2 = ((CTypedBulkCall_5a6860*)(*piVar4))->Call((float*)((float*)param_2), (float)(0.0), (float)(0.0), (float)(0.0)), (char)iVar2 != '\0')) {
                return *(unsigned int*)(iVar1 + 0x10 + iVar3 * 4);
            }
            iVar3 = iVar3 + 1;
            piVar4 = piVar4 + 1;
        } while (iVar3 < 8);
        iVar1 = *(int*)(iVar1 + 4);
    } while (true);
}

// collects up to 8 2d effects matching the entity's first one; the second stack arg is unused
// model info: +0xd count of 2d effects; Get2dEffect is the 0x4cec80 method (declared in unit_4ce300.cpp)
struct CModelInfoSlot_4cea20 {
    char pad_0[0xd];
    unsigned char num2d;
    char pad_e[0x6];
    float* field_14;          // +0x14 collision model pointer (CBaseModelInfo::m_pColModel, set by 0x4cebb0); starts with the box's six floats
    char* Get2dEffect(int i); // the 0x4cec80 method, defined in unit_4ce300.cpp
};
extern CModelInfoSlot_4cea20* g_modelInfo_b12818[]; // 0xb12818
struct CEntryFx_5ae3e0 {
    CEntity* entity;
    int count;
    char* fx[8];
    int idx[8];
};
// 0x5ae3e0 target: ?Func_5ae3e0@@YGXPAUCEntryFx_5ae3e0@@H@Z
void __stdcall Func_5ae3e0(CEntryFx_5ae3e0* e, int) {
    CModelInfoSlot_4cea20* mi = g_modelInfo_b12818[e->entity->m_modelIndex];
    for (int i = 0; i < mi->num2d; i++) {
        if (i != e->idx[0]) {
            char* fx = mi->Get2dEffect(i);
            if (fx[0xc] == 5 && e->fx[0][0x11] == fx[0x11] && e->count < 8) {
                e->fx[e->count] = fx;
                e->idx[e->count] = i;
                e->count++;
            }
        }
    }
}

// 0x5ae5d0
unsigned int CUnk_5ae470::Func_5ae5d0(int param_2) {
    int param_1 = (intptr_t)this;
    int iVar1;
    float* pfVar2;
    int iVar3;
    int iVar4;
    int* piVar5;
    float fVar6;
    float fVar7;
    float fVar8;

    iVar4 = (*(int*)&this->m_list428c.head);
    if (iVar4 == 0) {
        return 0;
    }
    do {
        iVar1 = 0;
        if (0 < *(char*)(iVar4 + 0x36)) {
            piVar5 = (int*)(iVar4 + 0x38);
            do {
                if (*piVar5 == param_2) {
                    iVar1 = 0;
                    piVar5 = (int*)(iVar4 + 0x10);
                    do {
                        iVar3 = *piVar5;
                        if (iVar3 != 0) {
                            fVar8 = 0.0;
                            fVar7 = 0.0;
                            fVar6 = 0.0;
                            pfVar2 = (float*)((CTypedBulkCall_404b30*)(param_2))->Call();
                            iVar3 = ((CTypedBulkCall_5a6860*)(iVar3))->Call((float*)(pfVar2), (float)(fVar6), (float)(fVar7), (float)(fVar8));
                            if ((char)iVar3 != '\0') {
                                return *(unsigned int*)(iVar4 + 0x10 + iVar1 * 4);
                            }
                        }
                        iVar1 = iVar1 + 1;
                        piVar5 = piVar5 + 1;
                    } while (iVar1 < 8);
                    return 0;
                }
                iVar1 = iVar1 + 1;
                piVar5 = piVar5 + 1;
            } while (iVar1 < *(char*)(iVar4 + 0x36));
        }
        iVar4 = *(int*)(iVar4 + 4);
    } while (iVar4 != 0);
    return 0;
}

// ---- drafts 0x5af210, 0x5af3d0, 0x5af580 (draft: callee roles and the float/int split of the
// stack arguments are guessed from Ghidra; the asm reads most of them as ints, so they go through bit casts) ----
// The members of CRec_5a7770 / Interior_c / the furniture manager that this unit calls on `this` (ecx = the
// calling method's own `this`, from the asm at each call site) and which have no declaration in a shared header.
struct CRecCalls_5a74b0 {
    int Func_5a6de0(int, int, int, int);                                      // 0x5a6de0 ret 0x10
    unsigned int Func_5a7330(unsigned char, float, float, int, unsigned int); // 0x5a7330 ret 0x14
    void Func_5a6ba0(int, int, int, int, int, char);                          // 0x5a6ba0 ret 0x18
    unsigned int Func_5a8c20(char, int, float, float, float, float);          // 0x5a8c20 ret 0x18
    unsigned char Func_5a6d90(int, int);                                      // 0x5a6d90 ret 0x8
    bool Func_5a70f0(int, int, int*, int*);                                   // 0x5a70f0 ret 0x10
    void Func_5a6c70(int, int, unsigned int, unsigned int);                   // 0x5a6c70 ret 0x10
    void Func_5a6fc0(unsigned int, int*, int*);                               // 0x5a6fc0 ret 0xc
    bool Func_5a6b10(int, int, int, int, unsigned char);                      // 0x5a6b10 ret 0x14
    int Func_5b0050(int, int, int, int);                                      // 0x5b0050 ret 0x10
};
struct CFurnitureCalls_5a74b0 {                                     // the manager at 0xc384f8 (ecx = it at every call site)
    unsigned int Func_5a6670(int, int, unsigned int, unsigned int); // 0x5a6670 ret 0x10
    unsigned int Func_5a66b0(int, int, unsigned int);               // 0x5a66b0 ret 0xc
};
extern char gFurnitureMgr_c384f8[];                                               // 0xc384f8
unsigned int Func_5a82c0(int, int, int, float, int, float, float*, float*, char); // 0x5a82c0
int RandomRange(int lo, int hi);                                                  // 0x407320
unsigned short Func_853e0c();                                                     // 0x853e0c
int Func_853e30();                                                                // 0x853e30
extern double gNextDraft_8a2228;                                                  // 0x8a2228
extern double gDraft_8a1d08;                                                      // 0x8a1d08
extern double gDraft_8a4080;                                                      // 0x8a4080
extern unsigned char gFlag_c40ee0;                                                // 0xc40ee0
extern float g_8a22c0;                                                            // 0x8a22c0
extern float g_8a1e20;                                                            // 0x8a1e20
extern int g_c40ee8;                                                              // 0xc40ee8

static int FloatBits(float f) {
    union {
        float f;
        int i;
    } u;
    u.f = f;
    return u.i;
}
static float BitsFloat(int i) {
    union {
        float f;
        int i;
    } u;
    u.i = i;
    return u.f;
}

// 0x5af210
unsigned int CRec_5a7770::Func_5af210(int p1, int p2, int p3, int p4, int p5) {
    unsigned char* self = (unsigned char*)this;
    (void)p1;
    (void)p4;
    float rnd = (float)Func_853e0c() * (float)g_8a1cf8;
    int local_c = (int)(rnd * (float)gNextDraft_8a2228);
    int dir = (p5 == 2 || p5 == 0) ? 1 : 2;
    int count = ((CRecCalls_5a74b0*)this)->Func_5a6de0(p3, p4, dir, 1);
    if (count < 1) return 1;
    float x = (float)p3;
    int y = p4;
    if (p5 == 2) y = p4 + 1;
    else if (p5 == 0) y = p4 - 1;
    else if (p5 == 3) x = (float)(p3 - 1);
    else if (p5 == 1) x = (float)(p3 + 1);
    unsigned char kind = *(unsigned char*)((*(int*)&this->field_14) + 0x1f);
    int obj;
    int sel = p5;
    if (p2 == -1) {
        if (local_c > 0x5a && gFlag_c40ee0 == 0) {
            obj = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(1, 2, -1, kind);
            if (obj != 0) ((CRecCalls_5a74b0*)this)->Func_5a7330(7, (float)(int)x, (float)y, ((p5 - 2) & 3), 0);
            gFlag_c40ee0 = 1;
        } else if (local_c < 0x4c) {
            if (local_c < 0x1a) return 1;
            obj = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(1, 3, -1, kind);
            if (obj != 0) ((CRecCalls_5a74b0*)this)->Func_5a7330(7, (float)(int)x, (float)y, ((p5 - 2) & 3), 0);
        } else {
            sel = RandomRange(0, 5);
            kind = *(unsigned char*)((*(int*)&this->field_14) + 0x1f);
            obj = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(8, 0, -1, kind);
        }
    } else {
        obj = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(1, p2, -1, kind);
    }
    int out = 0;
    float dummy = 0.0f;
    Func_5a82c0(obj, p3, p4, 0.0f, 1, (float)sel, (float*)&out, &dummy, 0);
    return (unsigned int)out;
}

// 0x5af3d0
unsigned int CTypedBulkCall_5af3d0::Call(int p1, float p2, float p3, unsigned int p4, unsigned int p5, int p6) {
    unsigned char* self = (unsigned char*)this;
    int x = p1;
    int y = FloatBits(p2);
    int mode = FloatBits(p3);
    int lx = x;
    int ly = y;
    int m = (int)p4;
    (void)p5;
    if (mode == 2) ly = y + 1;
    else if (mode == 0) {
        ly = y;
    } else if (mode == 1) lx = x + 1;
    if (mode == 2) {
        // y bumped above
    } else if (mode == 1) {
        // x bumped above
    }
    int obj = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(1, 0, p6, *(unsigned char*)(this->field_14 + 0x1f));
    float fa = 0.0f, fb = 0.0f;
    if (Func_5a82c0(obj, lx, ly, 0.0f, 0, 0.0f, &fa, &fb, 0) == 0) return 1;
    int nx = (int)FloatBits(p2), ny = (int)FloatBits(p3);
    (void)nx;
    (void)ny;
    (void)m;
    ((CRecCalls_5a74b0*)this)->Func_5a7330(6, (float)ly, (float)lx, (((int)p4 - 2) & 3), 0);
    ((CRecCalls_5a74b0*)this)->Func_5a6ba0(x, y, 1, 1, 2, 1);
    return 2;
}

// 0x5af580
unsigned int CRec_5a7770::Func_5af580(int p1, int p2, int p3, int p4, int p5) {
    (void)p1;
    (void)p2;
    Func_853e0c();
    int r1 = Func_853e30();
    Func_853e0c();
    int r2 = Func_853e30();
    int dir = (p5 == 2 || p5 == 0) ? 1 : 2;
    int count = ((CRecCalls_5a74b0*)this)->Func_5a6de0(p3, p4, dir, 1);
    if (count < 2) return 1;
    int half = count / 2;
    Func_853e0c();
    int r3 = Func_853e30();
    if (2 - r3 <= half) {
        Func_853e0c();
        half = 2 - Func_853e30();
    }
    int total = 0;
    if (0x1e - r2 < r1) return 1;
    for (int i = 0; i < half; ++i) {
        (void)i;
        total += ((CTypedBulkCall_5af3d0*)this)->Call(p3 + total, BitsFloat(p4 - 1), BitsFloat(p5 - 2), 0x46, 0, p3);
    }
    return (unsigned int)(total + 1);
}

// 0x5af740
// draft: loop bodies and the 0x5a82c0 out-slots are Ghidra's reading; not matched.
void CRec_5a7770::Func_5af740() {
    int param_1 = (intptr_t)this;
    int iVar2, iVar3, iVar4, uVar5, local_8, local_c, local_14, n;
    float local_10, local_1c;
    int iOut;

    iVar4 = *(unsigned char*)((*(int*)&this->field_14) + 2) - 3;
    iVar3 = *(unsigned char*)((*(int*)&this->field_14) + 3) - 3;
    local_8 = 2;
    if (1 < iVar4) {
        do {
            ((CRecCalls_5a74b0*)this)->Func_5a6ba0(local_8, iVar3, 1, 1, 3, 0);
            ((CRecCalls_5a74b0*)this)->Func_5a6ba0(local_8, 2, 1, 1, 3, 0);
            local_8 = local_8 + 1;
        } while (local_8 <= iVar4);
    }
    local_8 = 2;
    if (1 < iVar3) {
        do {
            ((CRecCalls_5a74b0*)this)->Func_5a6ba0(2, local_8, 1, 1, 3, 0);
            ((CRecCalls_5a74b0*)this)->Func_5a6ba0(iVar4, local_8, 1, 1, 3, 0);
            local_8 = local_8 + 1;
        } while (local_8 <= iVar3);
    }
    ((Interior_c*)this)->Func_5a71b0(2, 2, g_8a1e20, g_8a1e20);
    ((Interior_c*)this)->Func_5a71b0(2, iVar3, g_8a1e20, g_8a22c0);
    ((Interior_c*)this)->Func_5a71b0(iVar4, 2, g_8a22c0, g_8a1e20);
    ((Interior_c*)this)->Func_5a71b0(iVar4, iVar3, g_8a22c0, g_8a22c0);
    iVar3 = (*(int*)&this->field_14);
    uVar5 = (unsigned int)*(unsigned char*)(iVar3 + 3);
    iVar4 = *(unsigned char*)(iVar3 + 2) - 1;
    ((CRecCalls_5a74b0*)this)->Func_5a6ba0(*(char*)(iVar3 + 5) - 2, 0, 4, 2, 7, 0);
    local_8 = 1;
    if (1 < iVar4) {
        do {
            iVar3 = (int)Func_5af580(-1, local_8, 0, 2, 2);
            local_8 = local_8 + iVar3;
        } while (local_8 < iVar4);
    }
    local_8 = 1;
    if (1 < iVar4) {
        do {
            iVar3 = (int)Func_5af580(-1, local_8, uVar5 - 1, 0, 0);
            local_8 = local_8 + iVar3;
        } while (local_8 < iVar4);
    }
    iVar3 = uVar5 - 2;
    local_8 = 1;
    if (0 < iVar3) {
        do {
            iVar2 = (int)Func_5af580(-1, 0, local_8, 1, 1);
            local_8 = local_8 + iVar2;
        } while (local_8 <= iVar3);
    }
    local_8 = 1;
    if (0 < iVar3) {
        do {
            iVar2 = (int)Func_5af580(-1, iVar4, local_8, 3, 3);
            local_8 = local_8 + iVar2;
        } while (local_8 <= iVar3);
    }
    local_8 = 1;
    if (1 < iVar4) {
        do {
            iVar3 = (int)Func_5af210(-1, local_8, 0, 2, 2);
            local_8 = local_8 + iVar3;
        } while (local_8 < iVar4);
    }
    local_8 = 1;
    if (1 < iVar4) {
        do {
            iVar3 = (int)Func_5af210(-1, local_8, uVar5 - 1, 0, 0);
            local_8 = local_8 + iVar3;
        } while (local_8 < iVar4);
    }
    n = uVar5 - 2;
    local_8 = 1;
    if (0 < n) {
        do {
            local_c = 1;
            Func_853e0c();
            local_10 = (float)Func_853e30();
            iVar2 = ((CRecCalls_5a74b0*)this)->Func_5a6de0(0, local_8, 2, 1);
            if (iVar2 < 1) {
                iVar2 = 1;
            } else {
                bool place = true;
                int obj = 0;
                if ((int)local_10 < 0x5b || gFlag_c40ee0 != 0) {
                    if ((int)local_10 < 0x4c) {
                        if ((int)local_10 < 0x1a) {
                            place = false;
                        } else {
                            obj = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(1, 3, -1, *(unsigned char*)((*(int*)&this->field_14) + 0x1f));
                            if (obj != 0) ((CRecCalls_5a74b0*)this)->Func_5a7330(7, 1.0f, (float)local_8, 3, 0);
                        }
                    } else {
                        Func_853e0c();
                        local_c = (int)Func_853e30();
                        obj = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(8, 0, -1, *(unsigned char*)((*(int*)&this->field_14) + 0x1f));
                    }
                } else {
                    obj = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(1, 2, -1, *(unsigned char*)((*(int*)&this->field_14) + 0x1f));
                    if (obj != 0) ((CRecCalls_5a74b0*)this)->Func_5a7330(7, 1.0f, (float)local_8, 3, 0);
                    gFlag_c40ee0 = 1;
                }
                if (place) {
                    Func_5a82c0(obj, 0, local_8, 0.0f, 1, (float)local_c, (float*)&iOut, &local_1c, 0);
                    iVar2 = iOut;
                }
            }
            local_8 = local_8 + iVar2;
        } while (local_8 <= n);
    }
    local_8 = 1;
    if (0 < n) {
        do {
            iVar2 = (int)Func_5af210(-1, iVar4, local_8, 3, 3);
            local_8 = local_8 + iVar2;
        } while (local_8 <= n);
    }
}

// 0x5afb50
unsigned int CTypedBulkView_5a74b0::Func_5afb50(unsigned int param_2, int param_3, float param_4, int param_5) {
    int param_1 = (intptr_t)this;
    float fVar1;

    fVar1 = (float)((int)param_4 + -2);
    ((CTypedBulkCall_5af3d0*)(param_1))->Call((int)(param_3), (float)(fVar1), (float)(2.8026e-45), (unsigned int)(0x46), (unsigned int)(0), (int)(param_5));
    ((CTypedBulkCall_5af3d0*)(param_1))->Call((int)(param_3), (float)(param_4), (float)(0.0), (unsigned int)(0x46), (unsigned int)(0), (int)(param_5));
    ((CTypedBulkCall_5af3d0*)(param_1))->Call((int)(param_3 + -2), (float)(param_4), (float)(0.0), (unsigned int)(0x46), (unsigned int)(0), (int)(param_5));
    ((CTypedBulkCall_5af3d0*)(param_1))->Call((int)(param_3 + -2), (float)(fVar1), (float)(2.8026e-45), (unsigned int)(0x46), (unsigned int)(0), (int)(param_5));
    ((CTypedBulkCall_5a6ba0*)(param_1))->Call((int)(param_3 + -3), (int)((int)param_4 + -3), (int)(6), (int)(1), (int)(3), (char)('\0'));
    ((CTypedBulkCall_5a6ba0*)(param_1))->Call((int)(param_3 + -3), (int)((int)param_4 + 2), (int)(6), (int)(1), (int)(3), (char)('\0'));
    ((CTypedBulkCall_5a6ba0*)(param_1))->Call((int)(param_3 + -3), (int)((int)fVar1), (int)(1), (int)(4), (int)(3), (char)('\0'));
    ((CTypedBulkCall_5a6ba0*)(param_1))->Call((int)(param_3 + 2), (int)((int)fVar1), (int)(1), (int)(4), (int)(3), (char)('\0'));
    return 6;
}

// 0x5afc30
void CRec_5a7770::Func_5afc30() {
    int param_1 = (intptr_t)this;
    int iVar1;
    int iVar2;
    float fVar3;
    int local_10;
    int local_c;
    int local_8;

    iVar2 = *(unsigned char*)((*(int*)&this->field_14) + 2) - 6;
    local_10 = iVar2 / 6;
    iVar1 = *(unsigned char*)((*(int*)&this->field_14) + 3) - 6;
    if (((0 < iVar2) && (0 < iVar1)) && (0 < local_10)) {
        local_8 = (iVar2 % 6) / 2 + 3;
        do {
            if (0 < iVar1 / 6) {
                fVar3 = (float)((iVar1 % 6) / 2 + 4);
                local_c = iVar1 / 6;
                do {
                    iVar2 = (int)this->pad_3f2[927];
                    ((CTypedBulkCall_5af3d0*)(param_1))->Call((int)(local_8 + 3), (float)(fVar3), (float)(2.8026e-45), (unsigned int)(0x46), (unsigned int)(0), (int)(iVar2));
                    ((CTypedBulkCall_5af3d0*)(param_1))->Call((int)(local_8 + 3), (float)((float)((int)fVar3 + 2)), (float)(0.0), (unsigned int)(0x46), (unsigned int)(0), (int)(iVar2));
                    ((CTypedBulkCall_5af3d0*)(param_1))->Call((int)(local_8 + 1), (float)((float)((int)fVar3 + 2)), (float)(0.0), (unsigned int)(0x46), (unsigned int)(0), (int)(iVar2));
                    ((CTypedBulkCall_5af3d0*)(param_1))->Call((int)(local_8 + 1), (float)(fVar3), (float)(2.8026e-45), (unsigned int)(0x46), (unsigned int)(0), (int)(iVar2));
                    ((CTypedBulkCall_5a6ba0*)(param_1))->Call((int)(local_8), (int)((int)fVar3 + -1), (int)(6), (int)(1), (int)(3), (char)('\0'));
                    ((CTypedBulkCall_5a6ba0*)(param_1))->Call((int)(local_8), (int)((int)fVar3 + 4), (int)(6), (int)(1), (int)(3), (char)('\0'));
                    ((CTypedBulkCall_5a6ba0*)(param_1))->Call((int)(local_8), (int)((int)fVar3), (int)(1), (int)(4), (int)(3), (char)('\0'));
                    ((CTypedBulkCall_5a6ba0*)(param_1))->Call((int)(local_8 + 5), (int)((int)fVar3), (int)(1), (int)(4), (int)(3), (char)('\0'));
                    fVar3 = (float)((int)fVar3 + 6);
                    local_c = local_c + -1;
                } while (local_c != 0);
            }
            local_8 = local_8 + 6;
            local_10 = local_10 + -1;
        } while (local_10 != 0);
    }
    return;
}

// 0x5afe70
// draft: Ghidra's 6-param shape (this + 5 stack args); the caller at 0x5b0050 passes only 4 and
// the object pointer for some branches is a small integer. Unresolved, not matched.
unsigned int CRec_5a7770::Func_5afe70(int param_2, int param_3, int param_4, int param_5, int param_6) {
    int param_1 = (intptr_t)this;
    int local_8, iVar8, iVar9, iVar4, iVar5, uVar6, uVar7;
    unsigned char uVar1;
    char cVar2;
    unsigned short uVar3;
    int out1 = 0, out2 = 0;

    iVar4 = param_5;
    iVar9 = param_2;
    if (param_5 == 2 || param_5 == 3) {
        local_8 = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670((int)this->pad_3f2[926], param_2 + 1, -1, *(unsigned char*)((*(int*)&this->field_14) + 0x1f));
        uVar1 = *(unsigned char*)((*(int*)&this->field_14) + 0x1f);
        cVar2 = this->pad_3f2[926];
        uVar3 = *(unsigned short*)(local_8 + 10);
        iVar8 = iVar9;
    } else {
        local_8 = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670((int)this->pad_3f2[926], param_2, -1, *(unsigned char*)((*(int*)&this->field_14) + 0x1f));
        uVar1 = *(unsigned char*)((*(int*)&this->field_14) + 0x1f);
        uVar3 = *(unsigned short*)(local_8 + 10);
        cVar2 = this->pad_3f2[926];
        iVar8 = iVar9 + 1;
    }
    uVar6 = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670((int)cVar2, iVar8, (int)uVar3, uVar1);
    uVar7 = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670((int)this->pad_3f2[926], iVar9 + 2, (int)*(unsigned short*)(local_8 + 10), *(unsigned char*)((*(int*)&this->field_14) + 0x1f));
    iVar8 = param_4;
    iVar9 = param_3;
    if (iVar4 == 2 || iVar4 == 0) {
        Func_5a82c0(local_8, param_3, param_4, 0.0f, 1, (float)iVar4, (float*)&out1, (float*)&out2, 0);
        iVar9 = iVar9 + out1;
        iVar5 = param_6 - 2;
        while (iVar5 > 0) {
            Func_5a82c0(uVar7, iVar9, param_4, 0.0f, 1, (float)iVar4, (float*)&out1, (float*)&out2, 0);
            iVar9 = iVar9 + out1;
            iVar5--;
        }
    } else {
        Func_5a82c0(local_8, param_3, param_4, 0.0f, 1, (float)iVar4, (float*)&out1, (float*)&out2, 0);
        iVar8 = iVar8 + out2;
        iVar5 = param_6 - 2;
        while (iVar5 > 0) {
            Func_5a82c0(uVar7, param_3, iVar8, 0.0f, 1, (float)iVar4, (float*)&out1, (float*)&out2, 0);
            iVar8 = iVar8 + out2;
            iVar5--;
        }
    }
    Func_5a82c0(uVar6, iVar9, iVar8, 0.0f, 1, (float)iVar4, (float*)&out1, (float*)&out2, 0);
    return 1;
}

// 0x5b0050
// ecx = the record (this); the first stack argument is the kind passed on to 0x5afe70, or -1 to pick it from g_c40ee8.
// (The draft took that argument for `this` and passed small integers as the object: stopped at runtime.)
int CRecCalls_5a74b0::Func_5b0050(int param_1, int param_2, int param_3, int param_4) {
    CRec_5a7770* self = (CRec_5a7770*)this;
    int uVar1 = (param_4 == 2 || param_4 == 0) ? 1 : 2;
    int iVar2 = Func_5a6de0(param_2, param_3, uVar1, 1);
    int iVar3, iVar4, iVar5;

    if (iVar2 < 2) return 1;
    Func_853e0c();
    iVar3 = Func_853e30();
    iVar5 = -iVar3 + 2;
    if (iVar2 != 3 && (iVar4 = iVar2 - iVar5, iVar4 >= 0) && (iVar2 = iVar5, iVar4 == 1)) {
        iVar2 = -iVar3 + 1;
    }
    int kind = param_1;
    if (param_1 == -1) {
        if (g_c40ee8 > 0x32) kind = 0;
        else if (g_c40ee8 < 0x1a) kind = (g_c40ee8 < 0xb) ? 9 : 6;
        else kind = 3;
    }
    self->Func_5afe70(kind, param_2, param_3, param_4, iVar2);
    return iVar2;
}

class CMoreBulkCall_5a7080 {
public:
    void Call(float, float, float*); // 0x5a7080
};
extern double gMoreDraft_8a1dd0;                                                          // 0x8a1dd0
extern double gMoreDraft_8a1dd8;                                                          // 0x8a1dd8
extern double gMoreDraft_8a23f8;                                                          // 0x8a23f8
unsigned int MoreBulkCall_8225a0(unsigned int, unsigned int, unsigned int, unsigned int); // 0x8225a0

// 0x5a7a40
void CRec_5a7770::Func_5a7a40() {
    int param_1 = (intptr_t)this;
    char cVar1;
    unsigned char bVar2;
    unsigned char bVar3;
    float fVar4;
    int iVar5;
    int iVar6;
    char* pcVar7;
    float local_28;
    float local_24;
    float local_20;
    float local_1c;
    float local_18;
    float local_14;
    int local_10;
    float local_c;
    float local_8;

    fVar4 = (float)0.5;
    iVar6 = (*(int*)&this->field_14);
    if (-1 < *(char*)(iVar6 + 5)) {
        cVar1 = this->pad_3f2[26];
        local_8 = (float)(int)*(char*)(iVar6 + 5) - fVar4;
        if (cVar1 < '\x03') {
            (*(unsigned short*)&this->pad_3f2[288]) = 0xffff;
            ((CMoreBulkCall_5a7080*)(param_1))->Call((float)(local_8), (float)(0.0), (float*)(&local_1c));
        } else {
            iVar5 = 0;
            if (cVar1 < '\x01') {
            LAB_005a7ab2:
                (*(unsigned short*)&this->pad_3f2[288]) = 0xff00;
            } else {
                pcVar7 = (char*)(param_1 + 0x410);
                do {
                    if (local_8 < (float)(int)*pcVar7) break;
                    iVar5 = iVar5 + 2;
                    pcVar7 = pcVar7 + 0x20;
                } while (iVar5 < this->pad_3f2[26]);
                if (iVar5 == 0) goto LAB_005a7ab2;
                if (iVar5 == cVar1) {
                    this->pad_3f2[288] = cVar1 + -2;
                    (*(unsigned char*)&this->pad_3f2[289]) = 0xff;
                } else {
                    this->pad_3f2[288] = (char)iVar5;
                    this->pad_3f2[289] = (char)iVar5 + -2;
                }
            }
            local_1c = (float)(int)-(unsigned int)*(unsigned char*)(iVar6 + 2) * fVar4 + local_8 + fVar4;
            local_18 = (float)(int)-(unsigned int)*(unsigned char*)(iVar6 + 3) * fVar4 +
                       ((float)(int)this->pad_3f2[31] - (float)0.25) + fVar4;
            local_c = (float)-(unsigned int)*(unsigned char*)(iVar6 + 4);
            local_14 = fVar4 * (float)(int)local_c;
            MoreBulkCall_8225a0((uintptr_t)(&local_1c), (uintptr_t)(&local_1c), (unsigned int)(1), (unsigned int)(param_1 + 0x18));
        }
        iVar6 = (*(int*)&this->field_14);
        (*(float*)&this->pad_3f2[290]) = local_1c;
        (*(float*)&this->pad_3f2[294]) = local_18;
        (*(float*)&this->pad_3f2[298]) = local_14;
        local_20 = (float)0.5;
        local_28 = local_8 + (float)(int)-(unsigned int)*(unsigned char*)(iVar6 + 2) * local_20 + local_20;
        local_24 = ((float)(int)-(unsigned int)*(unsigned char*)(iVar6 + 3) * local_20 - (float)0.25) +
                   local_20;
        local_c = (float)-(unsigned int)*(unsigned char*)(iVar6 + 4);
        local_20 = local_20 * (float)(int)local_c;
        MoreBulkCall_8225a0((uintptr_t)(&local_28), (uintptr_t)(&local_28), (unsigned int)(1), (unsigned int)(param_1 + 0x18));
        (*(float*)&this->pad_3f2[306]) = local_28;
        (*(float*)&this->pad_3f2[310]) = local_24;
        (*(float*)&this->pad_3f2[314]) = local_20;
        fVar4 = (float)0.5;
    }
    iVar6 = (*(int*)&this->field_14);
    if (-1 < *(char*)(iVar6 + 6)) {
        local_8 = ((float)((int)*(char*)(iVar6 + 7) - (int)*(char*)(iVar6 + 6)) * fVar4 +
                   (float)(int)*(char*)(iVar6 + 6)) -
                  fVar4;
        if (this->pad_3f2[26] < '\x03') {
            (*(unsigned short*)&this->pad_3f2[320]) = 0xffff;
            local_1c = (float)(int)-(unsigned int)*(unsigned char*)(iVar6 + 2) * fVar4 + (float)0.0;
            bVar2 = *(unsigned char*)(iVar6 + 3);
            bVar3 = *(unsigned char*)(iVar6 + 4);
        } else {
            if ((float)(int)this->pad_3f2[31] <= local_8) {
                if (local_8 <= (float)(int)this->pad_3f2[47]) {
                    (*(unsigned short*)&this->pad_3f2[320]) = 0x100;
                } else {
                    (*(unsigned short*)&this->pad_3f2[320]) = 0xff01;
                }
            } else {
                (*(unsigned short*)&this->pad_3f2[320]) = 0xff00;
            }
            local_1c = (float)(int)-(unsigned int)*(unsigned char*)(iVar6 + 2) * fVar4 +
                       ((float)(int)this->pad_3f2[30] - (float)0.25);
            bVar2 = *(unsigned char*)(iVar6 + 3);
            bVar3 = *(unsigned char*)(iVar6 + 4);
        }
        local_c = (float)-(unsigned int)bVar3;
        local_18 = (float)(int)-(unsigned int)bVar2 * fVar4 + local_8 + fVar4;
        local_1c = local_1c + fVar4;
        local_14 = fVar4 * (float)(int)local_c;
        MoreBulkCall_8225a0((uintptr_t)(&local_1c), (uintptr_t)(&local_1c), (unsigned int)(1), (unsigned int)(param_1 + 0x18));
        iVar6 = (*(int*)&this->field_14);
        (*(float*)&this->pad_3f2[322]) = local_1c;
        (*(float*)&this->pad_3f2[326]) = local_18;
        (*(float*)&this->pad_3f2[330]) = local_14;
        local_20 = (float)0.5;
        local_28 = ((float)(int)-(unsigned int)*(unsigned char*)(iVar6 + 2) * local_20 - (float)0.25) +
                   local_20;
        local_24 = (float)(int)-(unsigned int)*(unsigned char*)(iVar6 + 3) * local_20 + local_8 + local_20;
        local_c = (float)-(unsigned int)*(unsigned char*)(iVar6 + 4);
        local_20 = local_20 * (float)(int)local_c;
        MoreBulkCall_8225a0((uintptr_t)(&local_28), (uintptr_t)(&local_28), (unsigned int)(1), (unsigned int)(param_1 + 0x18));
        (*(float*)&this->pad_3f2[338]) = local_28;
        (*(float*)&this->pad_3f2[342]) = local_24;
        (*(float*)&this->pad_3f2[346]) = local_20;
        fVar4 = (float)0.5;
    }
    iVar6 = (*(int*)&this->field_14);
    if (*(char*)(iVar6 + 10) < '\0') goto LAB_005a7fe3;
    cVar1 = this->pad_3f2[26];
    local_8 = ((float)((int)*(char*)(iVar6 + 0xb) - (int)*(char*)(iVar6 + 10)) * fVar4 +
               (float)(int)*(char*)(iVar6 + 10)) -
              fVar4;
    if (cVar1 < '\x03') {
        (*(unsigned short*)&this->pad_3f2[352]) = 0xffff;
        bVar2 = *(unsigned char*)(iVar6 + 2);
        local_c = (float)-(unsigned int)*(unsigned char*)(iVar6 + 3);
        local_18 = (float)(int)local_c * fVar4 + (float)(int)(*(unsigned char*)(iVar6 + 3) - 1);
        iVar6 = -(unsigned int)*(unsigned char*)(iVar6 + 4);
        local_10 = iVar6;
    } else {
        iVar5 = 1;
        if (cVar1 < '\x02') {
        LAB_005a7e4f:
            if (iVar5 == cVar1) {
                this->pad_3f2[352] = cVar1 + -1;
                (*(unsigned char*)&this->pad_3f2[353]) = 0xff;
            } else {
                this->pad_3f2[352] = (char)iVar5;
                this->pad_3f2[353] = (char)iVar5 + -2;
            }
        } else {
            pcVar7 = (char*)(param_1 + 0x420);
            do {
                if (local_8 < (float)(int)*pcVar7) break;
                iVar5 = iVar5 + 2;
                pcVar7 = pcVar7 + 0x20;
            } while (iVar5 < this->pad_3f2[26]);
            if (iVar5 != 0) goto LAB_005a7e4f;
            (*(unsigned short*)&this->pad_3f2[352]) = 0xff01;
        }
        bVar2 = *(unsigned char*)(iVar6 + 2);
        local_18 = (float)(int)-(unsigned int)*(unsigned char*)(iVar6 + 3) * fVar4 +
                   (float)(int)this->pad_3f2[47] + (float)0.25;
        iVar6 = -(unsigned int)*(unsigned char*)(iVar6 + 4);
        local_c = (float)iVar6;
    }
    local_18 = local_18 + fVar4;
    local_1c = (float)(int)-(unsigned int)bVar2 * fVar4 + local_8 + fVar4;
    local_14 = fVar4 * (float)iVar6;
    MoreBulkCall_8225a0((uintptr_t)(&local_1c), (uintptr_t)(&local_1c), (unsigned int)(1), (unsigned int)(param_1 + 0x18));
    iVar6 = (*(int*)&this->field_14);
    (*(float*)&this->pad_3f2[354]) = local_1c;
    (*(float*)&this->pad_3f2[358]) = local_18;
    (*(float*)&this->pad_3f2[362]) = local_14;
    local_c = (float)(int)(*(unsigned char*)(iVar6 + 3) - 1) + (float)0.25;
    local_20 = (float)0.5;
    local_28 = local_8 + (float)(int)-(unsigned int)*(unsigned char*)(iVar6 + 2) * local_20 + local_20;
    local_24 = (float)(int)-(unsigned int)*(unsigned char*)(iVar6 + 3) * local_20 + local_c + local_20;
    local_10 = -(unsigned int)*(unsigned char*)(iVar6 + 4);
    local_20 = local_20 * (float)local_10;
    MoreBulkCall_8225a0((uintptr_t)(&local_28), (uintptr_t)(&local_28), (unsigned int)(1), (unsigned int)(param_1 + 0x18));
    (*(float*)&this->pad_3f2[370]) = local_28;
    (*(float*)&this->pad_3f2[374]) = local_24;
    (*(float*)&this->pad_3f2[378]) = local_20;
    fVar4 = (float)0.5;
LAB_005a7fe3:
    iVar6 = (*(int*)&this->field_14);
    if (-1 < *(char*)(iVar6 + 8)) {
        local_c = (float)(int)*(char*)(iVar6 + 8);
        cVar1 = this->pad_3f2[26];
        local_8 = ((float)((int)*(char*)(iVar6 + 9) - (int)local_c) * fVar4 + (float)(int)local_c) -
                  fVar4;
        if (cVar1 < '\x03') {
            (*(unsigned short*)&this->pad_3f2[384]) = 0xffff;
            local_1c = (float)(int)-(unsigned int)*(unsigned char*)(iVar6 + 2) * fVar4 +
                       (float)(int)(*(unsigned char*)(iVar6 + 2) - 1);
            bVar2 = *(unsigned char*)(iVar6 + 3);
            bVar3 = *(unsigned char*)(iVar6 + 4);
        } else {
            iVar5 = (int)cVar1;
            if ((float)(int)*(char*)(param_1 + 0x3f1 + iVar5 * 0x10) <= local_8) {
                if (local_8 <= (float)(int)*(char*)(param_1 + 0x401 + iVar5 * 0x10)) {
                    this->pad_3f2[384] = cVar1 + -1;
                    this->pad_3f2[385] = cVar1 + -2;
                } else {
                    this->pad_3f2[384] = cVar1 + -1;
                    (*(unsigned char*)&this->pad_3f2[385]) = 0xff;
                }
            } else {
                this->pad_3f2[384] = cVar1 + -2;
                (*(unsigned char*)&this->pad_3f2[385]) = 0xff;
            }
            local_1c = (float)(int)-(unsigned int)*(unsigned char*)(iVar6 + 2) * fVar4 +
                       (float)(int)*(char*)(param_1 + (iVar5 + 0x3f) * 0x10) + (float)0.25;
            bVar2 = *(unsigned char*)(iVar6 + 3);
            bVar3 = *(unsigned char*)(iVar6 + 4);
        }
        local_10 = -(unsigned int)bVar3;
        local_18 = (float)(int)-(unsigned int)bVar2 * fVar4 + local_8 + fVar4;
        local_1c = local_1c + fVar4;
        local_14 = fVar4 * (float)local_10;
        MoreBulkCall_8225a0((uintptr_t)(&local_1c), (uintptr_t)(&local_1c), (unsigned int)(1), (unsigned int)(param_1 + 0x18));
        iVar6 = (*(int*)&this->field_14);
        (*(float*)&this->pad_3f2[386]) = local_1c;
        (*(float*)&this->pad_3f2[390]) = local_18;
        (*(float*)&this->pad_3f2[394]) = local_14;
        local_20 = (float)0.5;
        local_28 = (float)(int)(*(unsigned char*)(iVar6 + 2) - 1) + (float)0.25 +
                   (float)(int)-(unsigned int)*(unsigned char*)(iVar6 + 2) * local_20 + local_20;
        local_24 = (float)(int)-(unsigned int)*(unsigned char*)(iVar6 + 3) * local_20 + local_8 + local_20;
        local_10 = -(unsigned int)*(unsigned char*)(iVar6 + 4);
        local_20 = local_20 * (float)local_10;
        MoreBulkCall_8225a0((uintptr_t)(&local_28), (uintptr_t)(&local_28), (unsigned int)(1), (unsigned int)(param_1 + 0x18));
        (*(float*)&this->pad_3f2[402]) = local_28;
        (*(float*)&this->pad_3f2[406]) = local_24;
        (*(float*)&this->pad_3f2[410]) = local_20;
        return;
    }
    return;
}

class CLayoutBulkCall_5aacd0 {
public:
    void Call(); // 0x5aacd0
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0xe];
    char field_e; // +0xe
    char pad_f[0xab];
    char field_ba; // +0xba
};
class CLayoutBulkCall_5aae20 {
public:
    bool Call(unsigned int); // 0x5aae20
};

// Field offsets follow the original object layout.
class CLayoutBulkView_5a74b0 {
public:
    void Func_5aaf50();
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0xe];
    unsigned char field_e; // +0xe
};

// 0x5aaf50
void CLayoutBulkView_5a74b0::Func_5aaf50() {
    CLayoutBulkView_5a74b0* param_1 = this;
    int iVar1;
    unsigned int uVar2;
    int* piVar3;
    int* piVar4;

    piVar3 = (int*)((char*)param_1 + 0x10);
    iVar1 = 0;
    piVar4 = piVar3;
    do {
        if ((*piVar4 != 0) && (**(char**)(*piVar4 + 0x14) == '\x02')) {
            param_1->field_e = 0;
            ((CLayoutBulkCall_5aacd0*)(param_1))->Call();
            return;
        }
        iVar1 = iVar1 + 1;
        piVar4 = piVar4 + 1;
    } while (iVar1 < 8);
    iVar1 = 0;
    do {
        if ((*piVar3 != 0) && (**(char**)(*piVar3 + 0x14) == '\0')) goto LAB_005aafce;
        iVar1 = iVar1 + 1;
        piVar3 = piVar3 + 1;
    } while (iVar1 < 8);
    uVar2 = ((CLayoutBulkCall_5aae20*)(param_1))->Call((unsigned int)(6));
    if ((char)uVar2 == '\0') {
        uVar2 = ((CLayoutBulkCall_5aae20*)(param_1))->Call((unsigned int)(1));
        param_1->field_e = (-((char)uVar2 != '\0') & 3U) - 1;
        ((CLayoutBulkCall_5aacd0*)(param_1))->Call();
        return;
    }
LAB_005aafce:
    param_1->field_e = 1;
    ((CLayoutBulkCall_5aacd0*)(param_1))->Call();
    return;
}

// Drafts 0x5aafe0 .. 0x5ac290 (Ghidra reading, placeholders; not matched yet).
void Func_40cc20(int a0);                       // 0x40cc20
void LoadAllRequestedModels(bool onlyPriority); // 0x40fc00
extern const double g_8a1cf8;                   // 0x8a1cf8
unsigned short Func_853e0c();                   // 0x853e0c
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
int Func_853e30();                                                                       // 0x853e30
extern float g_8a4448;                                                                   // 0x8a4448
extern float g_8a32e0;                                                                   // 0x8a32e0
extern unsigned int gDraft_c98fd8;                                                       // 0xc98fd8 (zone-info pointer, nonzero when set)
extern char gDraft_c40eb4[];                                                             // 0xc40eb4
unsigned int* MultiplyMatrixWithVector(void* out, unsigned int id, unsigned int* inout); // 0x5b3320
// callees on objects this unit reaches by address or by a pointer it holds (ecx at each call site, from the asm)
struct CPedCalls_5a74b0 {
    void Func_600a80(char); // 0x600a80 CPed::SetCharCreatedBy (ret 0x4)
};
struct CPedIntelCalls_5a74b0 {
    void Func_61ce70(int); // 0x61ce70 on the ped's intelligence (+0x47c) (ret 0x4)
};
struct CTaskMgrCalls_5a74b0 {
    void Func_6add10(unsigned int task, int slot, int b); // 0x6add10 on the intelligence's task manager (+4) (ret 0xc)
};
struct CTaskCtor_5a74b0 {
    unsigned int Func_6a0300(int); // 0x6a0300 a task constructor on fresh memory (ret 0x4)
};
struct CBrains_5a74b0 {
    void Func_472630(const char* name, int entity, int type); // 0x472630 on the manager at 0xb08648 (ret 0xc)
};
struct CPathCalls_5a74b0 {                        // on the path manager at 0x9e6a90
    void Func_451690(float, float, float, float); // 0x451690 ret 0x10
    void Func_451930(unsigned int);               // 0x451930 ret 0x4
};
struct CObjectCtor_5a74b0 {
    unsigned int Func_5b8f40(int model, int); // 0x5b8f40 CObject::CObject(model, create) on fresh memory (ret 0x8)
};
struct CModelInfoCalls_5a74b0 {
    char* Func_4cec80(int i); // 0x4cec80 a model info's i-th 2d effect (ret 0x4)
};
extern char gPaths[];              // 0x9e6a90
extern CList_4b0300 gList_c3a564;  // 0xc3a564 the free list of the furniture nodes
extern char gInteriorMgr_c3c788[]; // 0xc3c788
// 0x560570 + 0x5600f0 as the original spells them at each site: give a placeable without a matrix one (from its placement)
static inline void EnsureMatrix_5a74b0(intptr_t obj) {
    ((CPlaceable*)obj)->AllocateMatrix();                                                  // 0x560570
    ((CSimpleTransform*)(obj + 4))->UpdateMatrix((CMatrix*)(intptr_t)*(int*)(obj + 0x14)); // 0x5600f0
}
int Func_62d160();                                             // 0x62d160
int Func_62ef20(int);                                          // 0x62ef20
int Func_4082b0(DArg);                                         // 0x4082b0
int Func_6301e0(DArg radius, int model, float* pos, int flag); // 0x6301e0
void* Func_639c00(unsigned int size);                          // 0x639c00
void Func_62e8f0(int ped);                                     // 0x62e8f0

// 0x5aafe0
// Box of the entry's six floats (x0,y0,z0,x1,y1,z1), eight corners moved by the object matrix, then the
// min/max of the moved corners go to Func_451690. Names are placeholders.
void __fastcall Func_5aafe0(int param_1) {
    float* p = g_modelInfo_b12818[*(short*)(*(int*)(param_1 + 8) + 0x22)]->field_14;
    float x0 = p[0], y0 = p[1], z0 = p[2], x1 = p[3], y1 = p[4], z1 = p[5];
    float box[8][3] = {
        {x0, y0, z0},
        {x0, y1, z0},
        {x1, y1, z0},
        {x1, y0, z0},
        {x0, y0, z1},
        {x0, y1, z1},
        {x1, y1, z1},
        {x1, y0, z1},
    };
    unsigned int out[3];
    float minX = g_8a4448, minY = g_8a4448, minZ = g_8a4448;
    float maxX = g_8a32e0, maxY = g_8a32e0, maxZ = g_8a32e0;

    for (int i = 0; i < 8; i++) {
        char* obj = *(char**)(param_1 + 8);
        if (*(int*)(obj + 0x14) == 0) {
            EnsureMatrix_5a74b0((intptr_t)obj);
        }
        float* moved = (float*)MultiplyMatrixWithVector(out, *(unsigned int*)(obj + 0x14), (unsigned int*)box[i]);
        box[i][0] = moved[0];
        box[i][1] = moved[1];
        box[i][2] = moved[2];
        if (box[i][0] < minX) minX = box[i][0];
        if (box[i][1] < minY) minY = box[i][1];
        if (box[i][2] < minZ) minZ = box[i][2];
        if (maxX < box[i][0]) maxX = box[i][0];
        if (maxY < box[i][1]) maxY = box[i][1];
        if (maxZ < box[i][2]) maxZ = box[i][2];
    }
    ((CPathCalls_5a74b0*)gPaths)->Func_451690(minX, maxX, minY, maxY);
}

// 0x5ab1a0
// Partial draft: the per-slot pass that collects path nodes is not recovered yet, and Ghidra's
// gate on Func_5aafe0's result (it reads al after the call) is not modelled. The rest stops at gta_missing_at.
void __fastcall Func_5ab1a0(int param_1) {
    Func_5aafe0(param_1);
    ((CPathCalls_5a74b0*)gPaths)->Func_451930((int)*(char*)(param_1 + 0xc));
    gta_missing_at(0x5ab1a0, "Func_5ab1a0 remainder (slot pass 2 and path build)");
}

// 0x5ac290
// Draft: picks a spawn slot (house-type pass), fills up to 16 slots at +0x38 and removes unused ones.
// The SEH frame of the original is not drafted.
void __fastcall Func_5ac290(int param_1) {
    unsigned int local_30[3] = {0, 0, 0};
    unsigned int* puVar2;
    int iVar3, iVar7;
    float fVar4;
    int local_1c;
    float local_18, local_20;
    char local_11;
    int* piVar6;

    Func_40cc20(0);
    LoadAllRequestedModels(false);
    iVar3 = *(int*)(param_1 + 8);
    *(char*)(param_1 + 0x36) = 0;
    if (*(int*)(iVar3 + 0x14) == 0) {
        EnsureMatrix_5a74b0((intptr_t)iVar3);
    }
    puVar2 = MultiplyMatrixWithVector(&local_30, *(unsigned int*)(iVar3 + 0x14), local_30);
    local_30[0] = puVar2[0];
    local_30[1] = puVar2[1];
    local_30[2] = puVar2[2];

    local_20 = (float)Func_853e0c() * (float)g_8a1cf8;
    iVar3 = Func_853e30();
    local_11 = 0;
    local_1c = (iVar3 < 0x33) + 1;
    fVar4 = local_20;
    if (gDraft_c98fd8 != 0 && (fVar4 = Func_62d160(), local_20 = fVar4, fVar4 != 0.0f) &&
        (iVar3 = Func_62ef20((int)fVar4 - 7), iVar3 >= 0)) {
        local_11 = 1;
        local_18 = (float)Func_853e0c() * (float)g_8a1cf8;
        iVar3 = Func_853e30();
        if (iVar3 < 0x10) {
            iVar3 = Func_853e0c();
            local_1c = (0x3ffe < iVar3) + 3;
        } else {
            local_11 = 0;
        }
    }
    local_18 = 0.0f;
    if (0 < local_1c) {
        do {
            if (local_11 == 0) {
                fVar4 = local_18;
                if (local_1c == 1) {
                    iVar3 = Func_853e0c();
                    fVar4 = (iVar3 < 0x3fff) ? 0.0f : 1.0f;
                }
                iVar3 = Func_4082b0(fVar4);
            } else {
                iVar3 = Func_62ef20((int)fVar4 - 7);
            }
            iVar7 = (int)*(char*)(param_1 + 0x36);
            iVar3 = Func_6301e0(*(float*)((char*)g_modelInfo_b12818[iVar3] + 0x28), iVar3,
                                (float*)local_30, 0);
            *(int*)(param_1 + 0x38 + iVar7 * 4) = iVar3;
            if (iVar3 != 0) {
                *(char*)(param_1 + 0x36) = *(char*)(param_1 + 0x36) + 1;
                ((CBrains_5a74b0*)0xb08648)->Func_472630("house", *(int*)(param_1 + 0x38 + iVar7 * 4), 3); // 0xb08648: the brains manager (ecx at the call)
                ((CPedCalls_5a74b0*)(intptr_t)iVar3)->Func_600a80(2);
                ((CPedIntelCalls_5a74b0*)(intptr_t)*(int*)(iVar3 + 0x47c))->Func_61ce70(7);
                void* task = Func_639c00(0x18);
                unsigned int taskPtr = (task == 0) ? 0 : ((CTaskCtor_5a74b0*)task)->Func_6a0300(param_1);
                ((CTaskMgrCalls_5a74b0*)(intptr_t)(*(int*)(iVar3 + 0x47c) + 4))->Func_6add10(taskPtr, 4, 0);
            }
            if (gDraft_c40eb4[(int)local_18] == 0) {
                iVar3 = *(int*)(param_1 + 0x38 + iVar7 * 4);
                piVar6 = (int*)(param_1 + 0x38);
                for (iVar7 = 0; iVar7 < 0x10; iVar7++, piVar6++) {
                    if (*piVar6 != 0 && *piVar6 == iVar3) {
                        Func_62e8f0(iVar3);
                        *(int*)(param_1 + 0x38 + iVar7 * 4) = 0;
                        *(char*)(param_1 + 0x36) = *(char*)(param_1 + 0x36) - 1;
                        break;
                    }
                }
            }
            local_18 = (float)((int)local_18 + 1);
            fVar4 = local_20;
        } while ((int)local_18 < local_1c);
    }
}

class CBranchBulkCall_5a6ba0 {
public:
    void Call(int, int, int, int, int, char); // 0x5a6ba0
};
class CBranchBulkCall_5a7330 {
public:
    unsigned int Call(unsigned char, float, float, int, unsigned int); // 0x5a7330
};
extern const double g_8a1cf8;                   // 0x8a1cf8
void Func_40cc20(int a0);                       // 0x40cc20
void LoadAllRequestedModels(bool onlyPriority); // 0x40fc00
class CBranchBulkCall_5aa820 {
public:
    void Call(); // 0x5aa820
};
class CBranchBulkCall_5aa840 {
public:
    void Call(); // 0x5aa840
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0xf];
    char field_f; // +0xf
};
class CBranchBulkCall_5b02f0 {
public:
    void Call(); // 0x5b02f0
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    int field_14; // +0x14
};
class CBranchBulkCall_5b04a0 {
public:
    void Call(); // 0x5b04a0
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    int field_14; // +0x14
};
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
extern unsigned char gBranchDraft_c40eda; // 0xc40eda
extern unsigned int gBranchDraft_9433f8;  // 0x9433f8
unsigned int BranchBulkCall_853e0c();     // 0x853e0c

// Field offsets follow the original object layout.
class CBranchBulkView_5a74b0 {
public:
    void Func_5ac560();
    void Func_5b0420(int param_2, int param_3, int param_4);
    void Func_5b0ad0(unsigned char param_2);
    void Func_5ac500(); // 0x5ac500
    void Func_5aaab0(); // 0x5aaab0
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x8];
    int* field_8; // +0x8
    char pad_c[0x2];
    char field_e; // +0xe
    char pad_f[0x5];
    int field_14; // +0x14
    char pad_18[0x18];
    int field_30; // +0x30
    char pad_34[0x85];
    unsigned char field_b9; // +0xb9
    char pad_ba[0x6d6];
    unsigned char field_790; // +0x790
};

// 0x5ac560
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_5a74b0::Func_5ac560() {
    CBranchBulkView_5a74b0* param_1 = this;
    char cVar1;

    if ((param_1->field_30 != 0) && (gBranchDraft_c40eda != '\0')) {
        cVar1 = param_1->field_e;
        if (cVar1 == '\0') {
            (gta_missing_at(0x5ac579, "unwritten call in bulk reconstruction"));
            param_1->field_b9 = 1;
            return;
        }
        if (cVar1 == '\x01') {
            ((CBranchBulkCall_5aa840*)(param_1))->Call();
            param_1->field_b9 = 1;
            return;
        }
        if (cVar1 == '\x02') {
            ((CBranchBulkCall_5aa820*)(param_1))->Call();
        }
        param_1->field_b9 = 1;
    }
    return;
}

// ---- drafts 0x5ac600, 0x5aceb0, 0x5ad080 (draft: callee roles and some constants are guessed from the decomp) ----
// Reinterprets a raw 32-bit pattern pushed as a float argument (Ghidra shows these as integer literals).
static inline float Bits2F_5a74b0(unsigned int v) {
    float f;
    memcpy(&f, &v, sizeof f);
    return f;
}
static inline unsigned int F2Bits_5a74b0(float f) {
    unsigned int v;
    memcpy(&v, &f, sizeof v);
    return v;
}
extern double gD_8a1f70;          // 0x8a1f70
extern float g_8a1e20;            // 0x8a1e20
extern double g_8a30e8;           // 0x8a30e8
extern double gDraft_8a1dd0;      // 0x8a1dd0
extern double gTypedDraft_8a1dc0; // 0x8a1dc0
extern float gD_8a2000;           // 0x8a2000
extern double gD_8a1f98;          // 0x8a1f98
extern float gD_8a1fa0;           // 0x8a1fa0
extern double gD_8a22b0;          // 0x8a22b0
extern float gD_8b1bbc;           // 0x8b1bbc
extern float gD_8b1bb8;           // 0x8b1bb8
extern float gD_8a3628;           // 0x8a3628
extern unsigned int gD_8b02b8;    // 0x8b02b8
// (redeclaration of Func_5a6670 dropped: stubbed above)
unsigned int Func_5a82c0(int, int, int, float, int, float, float*, float*, char); // 0x5a82c0
// (redeclaration of Func_5a6ba0 dropped: stubbed above)
// (redeclaration of Func_5a7330 dropped: stubbed above)
// (redeclaration of Func_5a71b0 dropped: stubbed above)
void __fastcall Func_5ac600(int param_1);
void __fastcall Func_5aceb0(int param_1);

// 0x5ac600
void __fastcall Func_5ac600(int param_1) {
    unsigned char* cfg = *(unsigned char**)(param_1 + 0x14);
    int iVar9 = cfg[2] - 1;
    int iVar10 = cfg[3] - 1;
    int local_1c = iVar10;
    bool local_12 = false, local_11 = false;
    float local_8 = (float)iVar9;
    float local_20 = 0.0f, local_28 = 0.0f;
    float afStack_22c[31];
    unsigned int auStack_1b0[32];
    float afStack_130[33];
    float local_ac[32] = {0};
    int local_18 = 0;
    int local_2c = 0, local_24 = 0;
    float local_c = 0.0f, local_10 = 0.0f;
    int obj, iVar7, iVar9b, iVar10b;
    unsigned int uVar11;
    signed char cmax;

    obj = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(4, 7, (short)*(char*)(param_1 + 0x791), cfg[0x1f]);
    if (Func_5a82c0(obj, 0, iVar10, 0.0f, 1, Bits2F_5a74b0(1), &local_20, &local_28, 0) != 0) local_12 = true;
    if (Func_5a82c0(obj, iVar9, iVar10, 0.0f, 1, 0.0f, &local_20, &local_28, 0) != 0) local_11 = true;

    cmax = (signed char)cfg[7] > (signed char)cfg[0xd] ? (signed char)cfg[0xd] : (signed char)cfg[7];
    uVar11 = cmax < 1 ? 0u : (unsigned int)cmax;
    cmax = (signed char)cfg[9] > (signed char)cfg[0xf] ? (signed char)cfg[0xf] : (signed char)cfg[9];
    local_10 = (float)(cmax < 1 ? 0 : cmax);

    if ((int)local_10 < 1) {
        if ((int)uVar11 < 1) {
            local_c = (float)local_1c;
            local_10 = (float)Func_853e0c() * (float)g_8a1cf8;
            uVar11 = Func_853e30();
            local_10 = (float)Func_853e0c() * (float)g_8a1cf8;
            local_10 = (float)Func_853e30();
        } else {
            local_10 = 0.0f;
        }
        if ((int)uVar11 < 1) goto LAB_5ac762;
    } else if ((int)uVar11 < 1) {
        uVar11 = 0;
        goto LAB_5ac762;
    }
    ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a6ba0(0, 0, 1, (int)uVar11, 2, 0);
LAB_5ac762:
    if (0 < (int)local_10) {
        ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a6ba0(iVar9, 0, 1, (int)local_10, 2, 0);
    }
    obj = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(4, 0, (short)*(char*)(param_1 + 0x791), cfg[0x1f]);
    Func_5a82c0(obj, 0, (int)uVar11, 0.0f, 1, Bits2F_5a74b0(1), &local_20, &local_28, 0);
    obj = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(4, 2, (short)*(char*)(param_1 + 0x791), cfg[0x1f]);
    Func_5a82c0(obj, iVar9, (int)local_10, 0.0f, 1, Bits2F_5a74b0(3), &local_20, &local_28, 0);

    cmax = (signed char)cfg[0x10];
    iVar7 = cmax != -1 ? (int)cmax : -1;
    iVar7 = ((CRec_5a7770*)(intptr_t)param_1)->Func_5a8890(4, 3, (int)*(char*)(param_1 + 0x791), 0, 1, 0, iVar7, 0, &local_2c, &local_24, 0, 0, 0, 0);
    if (iVar7 != 0) {
        local_24 = local_24 + 1;
        local_c = (float)cfg[3] - gD_8a22b0;
        ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a7330(5, (float)local_24, local_c, 2, 0);
    }
    ((CRec_5a7770*)(intptr_t)param_1)->Func_5a8890(4, 5, (int)*(char*)(param_1 + 0x791), 0, 1, -1, -1, 0, &local_2c, &local_24, 0, 0, 0, 0);
    ((CRec_5a7770*)(intptr_t)param_1)->Func_5a8890(4, 4, (int)*(char*)(param_1 + 0x791), 0, 1, -1, -1, 0, &local_2c, &local_24, 0, 0, 0, 0);
    ((CRec_5a7770*)(intptr_t)param_1)->Func_5a8890(4, 6, (int)*(char*)(param_1 + 0x791), 0, 1, -1, -1, 0, &local_2c, &local_24, 0, 0, 0, 0);
    obj = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(4, 1, (short)*(char*)(param_1 + 0x791), cfg[0x1f]);

    local_18 = 0;
    iVar7 = (int)uVar11 + 1;
    if (iVar7 < local_1c) {
        do {
            if (Func_5a82c0(obj, 0, iVar7, 0.0f, 1, Bits2F_5a74b0(1), &local_20, &local_28, 0) != 0) {
                iVar9b = local_18 + 1;
                afStack_22c[local_18] = gDraft_8a1dd0 + 0.0;
                local_18 = iVar9b;
                afStack_130[iVar9b] = (float)gDraft_8a1dd0 + (float)iVar7;
                auStack_1b0[iVar9b] = F2Bits_5a74b0(gD_8a3628);
            }
            iVar7 = iVar7 + 1;
        } while (iVar7 < local_1c);
    }
    {
        int ci = 1;
        if (1 < (int)local_8) {
            do {
                int fi = ci;
                if (Func_5a82c0(obj, ci, local_1c, 0.0f, 1, 0.0f, &local_20, &local_28, 0) != 0) {
                    iVar7 = local_18 + 1;
                    afStack_22c[local_18] = (float)fi + (float)gDraft_8a1dd0;
                    local_18 = iVar7;
                    afStack_130[iVar7] = (float)gDraft_8a1dd0 + (float)local_1c;
                    auStack_1b0[iVar7] = 0;
                }
                ci = fi + 1;
            } while (ci < (int)local_8);
        }
    }
    local_1c = local_1c - 1;
    iVar7 = (int)local_10 + 1;
    if (iVar7 <= local_1c) {
        do {
            if (Func_5a82c0(obj, (int)local_8, iVar7, 0.0f, 1, Bits2F_5a74b0(3), &local_20, &local_28, 0) != 0) {
                iVar9b = local_18 + 1;
                afStack_22c[local_18] = (float)(int)local_8 + (float)gDraft_8a1dd0;
                local_18 = iVar9b;
                afStack_130[iVar9b] = (float)gDraft_8a1dd0 + (float)iVar7;
                auStack_1b0[iVar9b] = gD_8b02b8;
            }
            iVar7 = iVar7 + 1;
        } while (iVar7 <= local_1c);
    }
    obj = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(4, 10, -1, cfg[0x1f]);
    iVar7 = Func_853e0c();
    if (iVar7 < 0x3fff && local_12) {
        local_8 = (float)cfg[3] - (float)gDraft_8a1dd0;
        ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a8c20(1, obj, g_8a1e20, local_8, gD_8b1bbc, gD_8a1fa0);
    } else if (local_11) {
        local_8 = (float)cfg[2] - (float)gDraft_8a1dd0;
        ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a8c20(1, obj, local_8, (float)cfg[3] - (float)gDraft_8a1dd0, gD_8b1bbc, gD_8b1bb8);
    }

    if (0 < local_18) {
        // draft: the decomp's random-slot selection; the exact draw order is not matched yet
        int iSlot;
        local_8 = (float)local_18;
        local_c = (float)Func_853e0c() * (float)g_8a1cf8;
        iSlot = Func_853e30();
        local_ac[iSlot] = 1.0f;
        local_10 = (float)iSlot;
        local_c = (float)Func_853e0c() * (float)g_8a1cf8;
        iSlot = Func_853e30();
        iVar9b = 0;
        if (local_ac[iSlot] == 1.0f) {
            do {
                if (0x1d < iVar9b) break;
                local_c = (float)Func_853e0c() * (float)g_8a1cf8;
                iSlot = Func_853e30();
                iVar9b = iVar9b + 1;
            } while (local_ac[iSlot] == 1.0f);
            if (iVar9b == 0x1e) iSlot = -1;
        }
        {
            unsigned char bVar2 = cfg[0x1f];
            if (bVar2 < 0x4b) {
                if (bVar2 < 0x32) {
                    local_8 = (float)Func_853e0c() * (float)g_8a1cf8;
                    iVar9b = Func_853e30();
                    iVar10b = 0x32;
                } else {
                    local_8 = (float)Func_853e0c() * (float)g_8a1cf8;
                    iVar9b = Func_853e30();
                    iVar10b = 0x14;
                }
                local_8 = (float)(iVar10b - iVar9b);
            } else {
                local_8 = (float)Func_853e0c() * (float)g_8a1cf8;
                local_8 = (float)Func_853e30();
            }
        }
        iVar9b = 0;
        do {
            if (local_ac[iVar9b] == 0.0f) {
                local_c = (float)Func_853e0c() * (float)g_8a1cf8;
                iVar10b = Func_853e30();
                if (iVar10b < (int)local_8) {
                    unsigned char kind;
                    iVar10b = Func_853e0c();
                    kind = iVar10b < 0x3fff ? 3 : 4;
                    iVar10b = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(8, kind, -1, cfg[0x1f]);
                    if (iVar10b != 0) {
                        ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a8c20(0, iVar10b, afStack_22c[iVar9b], afStack_130[iVar9b + 1], gD_8b1bbc, Bits2F_5a74b0(auStack_1b0[iVar9b + 1]));
                    }
                }
            }
            iVar9b = iVar9b + 1;
        } while (iVar9b < local_18);

        // sic: the decomp tests the selected slot against NaN here, which is always true
        obj = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(4, 8, -1, cfg[0x1f]);
        ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a8c20(1, obj, afStack_22c[(int)local_10], afStack_130[(int)local_10 + 1], gD_8b1bbc, Bits2F_5a74b0(auStack_1b0[(int)local_10 + 1]));
        if (iSlot != -1) {
            obj = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(4, 9, -1, cfg[0x1f]);
            ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a8c20(1, obj, afStack_22c[iSlot], afStack_130[iSlot + 1], gD_8b1bbc, Bits2F_5a74b0(auStack_1b0[iSlot + 1]));
        }
    }
    (void)iVar7;
}

// 0x5aceb0
void __fastcall Func_5aceb0(int param_1) {
    unsigned char* cfg = *(unsigned char**)(param_1 + 0x14);
    int iVar5, iVar4, i;

    ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a6ba0((signed char)cfg[5] - 1, 0, 2, 1, 7, 0);
    iVar5 = (unsigned char)cfg[2] - 2;
    iVar4 = (unsigned char)cfg[3] - 2;
    if (0 < iVar5) {
        for (i = 1; i <= iVar5; i++) {
            ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a6ba0(i, iVar4, 1, 1, 3, 0);
            ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a6ba0(i, 0, 1, 1, 3, 0);
        }
    }
    if (-1 < iVar4) {
        for (i = 0; i <= iVar4; i++) {
            ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a6ba0(1, i, 1, 1, 3, 0);
            ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a6ba0(iVar5, i, 1, 1, 3, 0);
        }
    }
    ((Interior_c*)(intptr_t)param_1)->Func_5a71b0(1, 1, 0, 0);
    ((Interior_c*)(intptr_t)param_1)->Func_5a71b0(1, iVar4, 0, 0);
    ((Interior_c*)(intptr_t)param_1)->Func_5a71b0(iVar5, 1, 0, 0);
    ((Interior_c*)(intptr_t)param_1)->Func_5a71b0(iVar5, iVar4, 0, 0);
    *(unsigned char*)(param_1 + 0x791) = (unsigned char)((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a66b0(4, 0, cfg[0x1f]);
    Func_5ac600(param_1);
    {
        // decomp: the record returned by 0x5a6670(8,1,...) is read at +0xc/+0xd
        unsigned char* rec = (unsigned char*)(size_t)((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(8, 1, -1, cfg[0x1f]);
        float st0 = 1.0f; // draft: x87 value left by the previous call, not recovered
        float local_8 = (float)cfg[3] * (float)gDraft_8a1dd0 - (float)rec[0xd] * (float)gDraft_8a1dd0;
        unsigned int uVar2 = (unsigned int)Func_853e30();
        local_8 = (float)cfg[2] * st0 - (float)rec[0xc] * st0;
        unsigned int uVar3 = (unsigned int)Func_853e30();
        (void)local_8;
        Func_5a82c0((int)(size_t)rec, (int)uVar3, (int)uVar2, 0.0f, 0, 0.0f, &local_8, &local_8, 0);
    }
}

// 0x5ad080
// thiscall in the original (ecx = this, mode on the stack); written as fastcall with a dummy edx
void __fastcall Func_5ad080(int param_1, int dummy_edx, int mode) {
    (void)dummy_edx;
    unsigned char* cfg = *(unsigned char**)(param_1 + 0x14);
    unsigned int uVar4 = (unsigned int)mode & 3u;
    float fVar1 = 0.0f, fVar5 = 0.0f, p2f = 0.0f, local_8 = 0.0f, local_c = 0.0f, local_10 = 0.0f;
    unsigned int uVar2;

    if (mode == 0) {
        local_8 = g_8a1e20;
        fVar5 = (float)cfg[3];
        p2f = fVar5 - (float)gDraft_8a1dd0;
        local_c = p2f;
        local_10 = gD_8a2000;
        fVar5 = fVar5 - (float)gD_8a1f70;
        fVar1 = 1.0f;
    } else if (mode == 2) {
        fVar1 = (float)cfg[2];
        local_8 = fVar1 - (float)gDraft_8a1dd0;
        p2f = g_8a1e20;
        local_c = g_8a1e20;
        local_10 = local_8 - (float)gTypedDraft_8a1dc0;
        fVar5 = 1.0f;
        fVar1 = fVar1 - (float)gD_8a1f70;
    } else if (mode == 1) {
        local_8 = g_8a1e20;
        local_10 = g_8a1e20;
        p2f = g_8a1e20;
        local_c = gD_8a2000;
        fVar1 = 1.0f;
        fVar5 = 1.0f;
    } else if (mode == 3) {
        fVar1 = (float)cfg[2];
        local_10 = fVar1 - (float)gDraft_8a1dd0;
        fVar5 = (float)cfg[3];
        p2f = fVar5 - (float)gDraft_8a1dd0;
        local_c = p2f - (float)gTypedDraft_8a1dc0;
        fVar5 = fVar5 - (float)gD_8a1f70;
        fVar1 = fVar1 - (float)gD_8a1f70;
        local_8 = local_10;
    } else {
        goto LAB_5ad1d2;
    }
    ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a7330(0, fVar1, fVar5, -1, 0);
LAB_5ad1d2:
    uVar2 = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(2, 3, -1, cfg[0x1f]);
    fVar1 = (float)uVar4 * (float)g_8a30e8;
    ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a8c20(1, (int)uVar2, local_8, p2f, g_8a1e20, fVar1 + gD_8a1f98);
    if (Func_853e0c() < 0x3fff) {
        uVar2 = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(2, 7, -1, cfg[0x1f]);
    } else {
        uVar2 = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(2, 9, -1, cfg[0x1f]);
    }
    ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a8c20(1, (int)uVar2, local_10, local_c, g_8a1e20, fVar1);
}

// 0x5b02f0 target: ?Call@CBranchBulkCall_5b02f0@@QAEXXZ
// Partial reconstruction. Unwritten call paths stop at their original addresses.
class CBranchBulkCall_5b0190 {
public:
    int Call(int); // 0x5b0190
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    int field_14; // +0x14
};

// 0x5b0190
// Draft: Ghidra's char flag is passed as int (callers pass 0 or 1). Not matched.
int CBranchBulkCall_5b0190::Call(int param_2) {
    CBranchBulkCall_5b0190* param_1 = this;
    int uVar1, uVar2, uVar3;
    int iVar4, iVar5;
    int local_8;
    char local_c[4];

    uVar1 = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(0, 0xc, -1, *(unsigned char*)(param_1->field_14 + 0x1f));
    uVar2 = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(0, 0xd, -1, *(unsigned char*)(param_1->field_14 + 0x1f));
    Func_853e0c();
    uVar3 = Func_853e30();
    if (param_2 != 0) {
        iVar4 = *(char*)(param_1->field_14 + 5);
        Func_5a82c0(uVar1, iVar4 - 5, 1, 0.0f, 1, 0.0f, (float*)&local_8, (float*)local_c, 0);
        ((CTypedBulkCall_5a6ba0*)(param_1))->Call(iVar4 - 6, 0, local_8 + 1, 1, 2, 0);
        Func_5a82c0(uVar2, *(char*)(param_1->field_14 + 5) + 1, 0, 0.0f, 1,
                    Bits2F_5a74b0(uVar3), (float*)&local_8, (float*)local_c, 1);
        return iVar4 - 3;
    }
    iVar4 = *(char*)(param_1->field_14 + 5);
    iVar5 = iVar4 + 2;
    Func_5a82c0(uVar1, iVar5, 1, 0.0f, 1, 0.0f, (float*)&local_8, (float*)local_c, 0);
    ((CTypedBulkCall_5a6ba0*)(param_1))->Call(iVar5, 0, local_8 + 1, 1, 2, 0);
    Func_5a82c0(uVar2, *(char*)(param_1->field_14 + 5) - 2, 0, 0.0f, 1,
                Bits2F_5a74b0(uVar3), (float*)&local_8, (float*)local_c, 1);
    return iVar4 + 4;
}
extern float g_8a1f38; // 0x8a1f38
void CBranchBulkCall_5b02f0::Call() {
    CBranchBulkCall_5b02f0* param_1 = this;
    int iVar1; // shares its slot with the float draft below (sic: skip path leaves it unset)
    int a, b;

    if (*(unsigned char*)(param_1->field_14 + 5) == 0xff) {
        return;
    }
    a = *(char*)(param_1->field_14 + 5);
    ((CTypedBulkCall_5a6ba0*)(param_1))->Call((int)(a - 1), (int)(0), (int)(2), (int)(1), (int)(7), (char)('\0'));
    a = *(char*)(param_1->field_14 + 5);
    b = *(unsigned char*)(param_1->field_14 + 2);
    if (b - a - 2 >= 6) {
        if (a - 2 < 6) {
            iVar1 = ((CBranchBulkCall_5b0190*)(param_1))->Call(0);
        } else {
            iVar1 = ((CBranchBulkCall_5b0190*)(param_1))->Call((int)BranchBulkCall_853e0c() < 0x3fff);
        }
    } else if (a - 2 >= 6) {
        iVar1 = ((CBranchBulkCall_5b0190*)(param_1))->Call(1);
    }
    float fVar1 = (float)iVar1;
    ((CTypedBulkCall_5a7330*)(param_1))->Call((unsigned char)(9), fVar1, g_8a1f38, (int)(0), (unsigned int)(0));
    ((CTypedBulkCall_5a7330*)(param_1))->Call((unsigned char)(10), fVar1, (float)(0.0), (int)(2), (unsigned int)(0));
}

// 0x5b0420
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_5a74b0::Func_5b0420(int param_2, int param_3, int param_4) {
    int param_1 = (intptr_t)this;
    int iVar1;

    if (1 < gBranchDraft_9433f8) {
        BranchBulkCall_853e0c();
        iVar1 = (gta_missing_at(0x5b0452, "unwritten call in bulk reconstruction"), (int)0);
        if (0x3c < iVar1) {
            ((CBranchBulkCall_5a7330*)(param_1))->Call((unsigned char)(8), (float)((float)param_2), (float)((float)param_3), (int)(param_4), (unsigned int)(0));
            gBranchDraft_9433f8 = 1;
            return;
        }
    }
    gBranchDraft_9433f8 = gBranchDraft_9433f8 + 1;
    return;
}

// 0x5b0ad0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_5a74b0::Func_5b0ad0(unsigned char param_2) {
    CBranchBulkView_5a74b0* param_1 = this;
    int iVar1;

    param_1->field_790 = param_2;
    iVar1 = (int)*(char*)(param_1->field_14 + 5);
    if ((5 < iVar1 + -1) || (5 < (int)((unsigned int)*(unsigned char*)(param_1->field_14 + 2) - iVar1))) {
        ((CBranchBulkCall_5a6ba0*)(param_1))->Call((int)(0), (int)(0), (int)(1), (int)(1), (int)(2), (char)('\0'));
        ((CBranchBulkCall_5a6ba0*)(param_1))->Call((int)(0), (int)(*(unsigned char*)(param_1->field_14 + 3) - 1), (int)(1), (int)(1), (int)(2), (char)('\0'));
        ((CBranchBulkCall_5a6ba0*)(param_1))->Call((int)(*(unsigned char*)(param_1->field_14 + 2) - 1), (int)(0), (int)(1), (int)(1), (int)(2), (char)('\0'));
        ((CBranchBulkCall_5a6ba0*)(param_1))->Call((int)(*(unsigned char*)(param_1->field_14 + 2) - 1), (int)(*(unsigned char*)(param_1->field_14 + 3) - 1), (int)(1), (int)(1), (int)(2), (char)('\0'));
        ((CBranchBulkCall_5b02f0*)(param_1))->Call();
        ((CBranchBulkCall_5b04a0*)(param_1))->Call();
        (gta_missing_at(0x5b0b6e, "unwritten call in bulk reconstruction"));
    }
    return;
}

// Ghidra's ladder `((iVar2 < 0xb) - 1 & 0xfffffffd) + 9` gives 9 below 0xb, 6 below 0x1a.
static int BranchKind_5b04a0() {
    Func_853e0c();
    int r = Func_853e30();
    if (r >= 0x33) return 0;
    if (r >= 0x1a) return 3;
    return r < 0xb ? 9 : 6;
}

// 0x5b04a0
void CBranchBulkCall_5b04a0::Call() {
    CBranchBulkCall_5b04a0* param_1 = this;
    int iVar2, iVar4, iVar6, iVar7, local_c;
    unsigned int uVar3, uVar5;
    signed char cVar1;
    CTypedBulkCall_5a6ba0* ba = (CTypedBulkCall_5a6ba0*)param_1;
    CTypedBulkCall_5a7330* bs = (CTypedBulkCall_5a7330*)param_1;

    uVar3 = *(unsigned char*)(param_1->field_14 + 2);
    uVar5 = *(unsigned char*)(param_1->field_14 + 3);
    iVar4 = (int)uVar3 - 1;
    iVar6 = 1;
    local_c = BranchKind_5b04a0();
    if (1 < iVar4) {
        do {
            iVar2 = ((CRecCalls_5a74b0*)this)->Func_5b0050(local_c, iVar6, (int)uVar5 - 1, 0);
            iVar6 += iVar2;
        } while (iVar6 < iVar4);
    }
    iVar6 = (int)uVar5 - 2;
    iVar7 = 1;
    local_c = BranchKind_5b04a0();
    if (0 < iVar6) {
        do {
            iVar2 = ((CRecCalls_5a74b0*)this)->Func_5b0050(local_c, 0, iVar7, 1);
            iVar7 += iVar2;
        } while (iVar7 <= iVar6);
    }
    iVar7 = 1;
    local_c = BranchKind_5b04a0();
    if (0 < iVar6) {
        do {
            iVar2 = ((CRecCalls_5a74b0*)this)->Func_5b0050(local_c, iVar4, iVar7, 3);
            iVar7 += iVar2;
        } while (iVar7 <= iVar6);
    }
    iVar2 = (int)uVar3 - 2;
    local_c = 1;
    if (0 < iVar2) {
        do {
            cVar1 = *(char*)(param_1->field_14 + 10);
            if (cVar1 == -1 || local_c < cVar1 || *(char*)(param_1->field_14 + 0xb) < local_c) {
                if (1 < gBranchDraft_9433f8) {
                    Func_853e0c();
                    if (0x3c < Func_853e30()) {
                        bs->Call(8, (float)local_c, (float)iVar6, 2, 0);
                        gBranchDraft_9433f8 = 0;
                    }
                }
                gBranchDraft_9433f8 += 1;
            }
            if (((CRecCalls_5a74b0*)this)->Func_5a6d90(local_c, 1) == 0) {
                ba->Call(local_c, 1, 1, 1, 2, 0);
            }
            local_c = local_c + 1;
        } while (local_c <= iVar2);
    }
    iVar6 = (int)uVar5 - 3;
    local_c = 2;
    if (1 < iVar6) {
        do {
            cVar1 = *(char*)(param_1->field_14 + 6);
            if (cVar1 == -1 || local_c < cVar1 || *(char*)(param_1->field_14 + 7) < local_c) {
                if (1 < gBranchDraft_9433f8) {
                    Func_853e0c();
                    if (0x3c < Func_853e30()) {
                        bs->Call(8, 1.0f, (float)local_c, 3, 0);
                        gBranchDraft_9433f8 = 0;
                    }
                }
                gBranchDraft_9433f8 += 1;
            }
            cVar1 = *(char*)(param_1->field_14 + 8);
            if (cVar1 == -1 || local_c < cVar1 || *(char*)(param_1->field_14 + 9) < local_c) {
                if (1 < gBranchDraft_9433f8) {
                    Func_853e0c();
                    if (0x3c < Func_853e30()) {
                        bs->Call(8, (float)iVar2, (float)local_c, 1, 0);
                        gBranchDraft_9433f8 = 0;
                    }
                }
                gBranchDraft_9433f8 += 1;
            }
            local_c = local_c + 1;
        } while (local_c <= iVar6);
    }
    iVar2 = (int)uVar3 - 3;
    iVar4 = 2;
    if (1 < iVar2) {
        do {
            if (((CRecCalls_5a74b0*)this)->Func_5a6d90(iVar4, 2) == 0) {
                ba->Call(iVar4, 2, 1, 1, 2, 0);
            }
            ba->Call(iVar4, iVar6, 1, 1, 3, 0);
            iVar4 = iVar4 + 1;
        } while (iVar4 <= iVar2);
    }
    iVar4 = 3;
    if (2 < (int)(uVar5 - 4)) {
        do {
            ba->Call(2, iVar4, 1, 1, 3, 0);
            ba->Call(iVar2, iVar4, 1, 1, 3, 0);
            iVar4 = iVar4 + 1;
        } while (iVar4 <= (int)(uVar5 - 4));
    }
    ba->Call(3, 3, (int)uVar3 - 6, 1, 3, 0);
}

// Partial draft: the strip loops of 0x5b08a0 are not checked against the original.
class CBranchBulkCall_5b08a0 {
public:
    void Call(); // 0x5b08a0
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    int field_14; // +0x14
};

// 0x5b08a0
void CBranchBulkCall_5b08a0::Call() {
    CBranchBulkCall_5b08a0* param_1 = this;
    unsigned int uVar4 = *(unsigned char*)(param_1->field_14 + 2);
    unsigned int uVar7 = *(unsigned char*)(param_1->field_14 + 3);
    int iVar5 = (int)uVar4 - 6;
    int iVar1 = (int)uVar7 - 7;
    if (0 < iVar5 && 0 < iVar1) {
        CTypedBulkCall_5a6ba0* ba = (CTypedBulkCall_5a6ba0*)param_1;
        CBranchBulkView_5a74b0* view = (CBranchBulkView_5a74b0*)param_1;
        ((Interior_c*)this)->Func_5a71b0(2, 3, g_8a22c0, g_8a22c0);
        int iVar8 = (int)uVar7 - 3;
        ((Interior_c*)this)->Func_5a71b0(2, iVar8, g_8a22c0, g_8a1e20);
        uVar7 = 0;
        if (0 < iVar5) {
            do {
                int iVar6 = 4;
                int local_c = BranchKind_5b04a0();
                unsigned int uVar3 = uVar7 & 3;
                int local_10 = iVar1;
                if (uVar3 == 0) {
                    if (uVar7 != uVar4 - 7 && 0 < iVar1) {
                        do {
                            int iVar2 = ((CRecCalls_5a74b0*)this)->Func_5b0050(local_c, (int)uVar7 + 3, iVar6, 3);
                            iVar6 += iVar2;
                            local_10 = local_10 - 1;
                        } while (local_10 != 0);
                    }
                } else if (uVar3 == 1) {
                    if (0 < iVar1) {
                        do {
                            int iVar2 = ((CRecCalls_5a74b0*)this)->Func_5b0050(local_c, (int)uVar7 + 3, iVar6, 1);
                            iVar6 += iVar2;
                            local_10 = local_10 - 1;
                        } while (local_10 != 0);
                    }
                } else if (uVar3 == 2) {
                    int iVar2 = 0;
                    if (0 < iVar1) {
                        do {
                            view->Func_5b0420((int)uVar7 + 3, iVar2 + 4, 3);
                            iVar2 = iVar2 + 1;
                        } while (iVar2 < iVar1);
                    }
                } else if (uVar3 == 3) {
                    int iVar2 = (int)uVar7 + 3;
                    ba->Call(iVar2, 4, 1, iVar1, 3, 0);
                    ((Interior_c*)this)->Func_5a71b0(iVar2, 3, g_8a22c0, g_8a22c0);
                    ((Interior_c*)this)->Func_5a71b0(iVar2, iVar8, g_8a22c0, g_8a1e20);
                }
                uVar7 = uVar7 + 1;
            } while ((int)uVar7 < iVar5);
        }
        ((Interior_c*)this)->Func_5a71b0((int)uVar7 + 3, 3, g_8a1e20, g_8a22c0);
        ((Interior_c*)this)->Func_5a71b0((int)uVar7 + 3, iVar8, g_8a1e20, g_8a1e20);
    }
}

// 0x5aa230
bool CUnk_5a74b0::Func_5aa230(int a0) {
    int i;
    int* p = field_10;
    for (i = 0; i < 8; i++, p++) {
        if (*p == a0) {
            field_10[i] = 0;
            field_f--;
            break;
        }
    }
    for (i = 0, p = field_10; i < 8; i++, p++) {
        if (*p) return false;
    }
    return true;
}

// 0x5aa280
int CUnk_5a74b0::Func_5aa280() {
    int sel = field_f;
    int r = rand() & 0xffff;
    float f = (float)((double)r * g_8a1cf8);
    int idx = (int)(f * (float)sel);
    int k = 0;
    int i;
    for (i = 0; i < 8; i++) {
        if (field_10[i]) {
            if (k == idx) return field_10[i];
            k++;
        }
    }
    return 0;
}

extern float g_8a4448; // 0x8a4448

// 0x5aa430
// Draft: nearest entry (kind filter, -1 = any) within radius over the objects in the slot array.
bool CUnk_5a74b0::Func_5aa430(int kind, float x, float y, float z, float radius, char** outEntry, int* outObj, float* outDist) {
    float pos[3] = {x, y, z};
    float radiusSq = radius * radius;
    float best = g_8a4448;
    char* bestEntry = 0;
    int bestObj = 0;
    int* slot = (int*)((char*)this + 0x10);
    int s;
    for (s = 0; s < 8; s++) {
        char* obj = (char*)slot[s];
        if (obj == 0) continue;
        if (!(char)((CTypedBulkCall_5a6860*)obj)->Call(pos, 0, 0, 0)) continue;
        int count = (int)*(char*)(obj + 0x40d);
        char* e = obj + 0x590;
        int k;
        for (k = 0; k < count; k++, e += 0x20) {
            if (kind != -1 && e[0] != kind) continue;
            if (e[1] != 0) continue;
            float dx = pos[0] - *(float*)(e + 4);
            float dy = pos[1] - *(float*)(e + 8);
            float dz = pos[2] - *(float*)(e + 0xc);
            float d = dz * dz + dx * dx + dy * dy;
            if (d < radiusSq && d < best) {
                bestEntry = e;
                bestObj = (intptr_t)obj;
                best = d;
            }
        }
    }
    if (bestEntry == 0) return false;
    *outEntry = bestEntry;
    *outObj = bestObj;
    *outDist = best;
    return true;
}

// 0x5aa820
void CBranchBulkCall_5aa820::Call() {
    Func_40cc20(2);
    LoadAllRequestedModels(false);
    *((char*)this + 0x36) = 0; // +0x36 byte, raw offset (no layout for this class yet)
}

extern CBaseModelInfo* gModelInfos[];                          // 0xb12818
extern double gLift_8a1dc0;                                    // 0x8a1dc0
unsigned int BranchBulkCall_853e0c();                          // 0x853e0c
int Func_853e30();                                             // 0x853e30
int GetLoadedPedModel_4082b0(int start);                       // 0x4082b0
int Func_6301e0(DArg radius, int model, float* pos, int flag); // 0x6301e0
// (redeclaration of Func_600a80 dropped: stubbed above)
// (redeclaration of Func_61ce70 dropped: stubbed above)
void* Func_639c00(unsigned int size);                                               // 0x639c00 operator new
unsigned int __fastcall Func_6a09d0(void* mem, int /* unused edx */, int a, int b); // 0x6a09d0 ctor
unsigned int __fastcall Func_6a0730(void* mem, int, int a);                         // 0x6a0730 ctor
unsigned int __fastcall Func_6a0560(void* mem, int /* unused edx */, int a);        // 0x6a0560 ctor
// (redeclaration of Func_6add10 dropped: stubbed above)
int RandomRange(int lo, int hi);                                                         // 0x407320
char Func_53aff0(unsigned char a, unsigned char b);                                      // 0x53aff0
unsigned int* MultiplyMatrixWithVector(void* out, unsigned int id, unsigned int* inout); // 0x5b3320 (params guessed)
void BulkCall_62e8f0(unsigned int* p);                                                   // 0x62e8f0

struct CPedAlive_76 {
    bool Func_600030(); // 0x600030
    bool Func_5fbea0(); // 0x5fbea0
}; // (a ped's alive test), (IsAlive)
// (redeclaration of Func_560570 dropped: stubbed above)
// (redeclaration of Func_5600f0 dropped: stubbed above)

// 0x5aa840
void CBranchBulkCall_5aa840::Call() {
    int i;
    int count;
    float pos[3];
    int model;
    int lo, hi;
    float radius;

    Func_40cc20(1);
    LoadAllRequestedModels(false);
    *((char*)this + 0x36) = 0;
    (void)BranchBulkCall_853e0c();
    count = (2 - Func_853e30()) * (int)this->field_f + 1;
    for (i = 0; i < count; i++) {
        if (i == 0) {
            model = 0;
        } else {
            (void)BranchBulkCall_853e0c();
            model = 1 - Func_853e30();
        }
        model = GetLoadedPedModel_4082b0(model);
        radius = *(float*)(((char*)gModelInfos[model]) + 0x28);
        pos[0] = 0.0f;
        pos[1] = 0.0f;
        pos[2] = 0.0f;
        ((CRecCalls_5a74b0*)this)->Func_5a6fc0(3, &lo, &hi);
        ((Interior_c*)this)->Func_5a7080((float)lo, (float)hi, pos);
        pos[2] = pos[2] + (float)gLift_8a1dc0;
        {
            char slot = *((char*)this + 0x36);
            int obj = Func_6301e0(radius, model, pos, 0);
            *(int*)((char*)this + 0x38 + slot * 4) = obj;
            if (obj != 0) {
                *((char*)this + 0x36) = *((char*)this + 0x36) + 1;
                ((CPedCalls_5a74b0*)(intptr_t)obj)->Func_600a80(2);
                ((CPedIntelCalls_5a74b0*)(intptr_t)*(int*)(obj + 0x47c))->Func_61ce70(7);
                void* mem;
                unsigned int task;
                if (i == 0) {
                    mem = Func_639c00(0x20);
                    task = mem ? Func_6a09d0(mem, 0, (intptr_t)this, 0) : 0;
                } else {
                    mem = Func_639c00(0x34);
                    task = mem ? Func_6a0730(mem, 0, (intptr_t)this) : 0;
                }
                ((CTaskMgrCalls_5a74b0*)(intptr_t)(*(int*)(obj + 0x47c) + 4))->Func_6add10(task, 4, 0);
            }
        }
    }
}

// 0x5aaab0
// Draft: clears the slots on the release flag, otherwise rolls up to 16 new peds.
void CBranchBulkView_5a74b0::Func_5aaab0() {
    char* self = (char*)this;
    if (*(self + 0x34) == 0) {
        goto clear;
    }
    if (*(self + 0x35) != 0) return;

    {
        int* inner = this->field_8;
        unsigned int posBuf[3] = {0, 0, 0};
        unsigned int* p;
        int n;
        int half;
        int mdl;

        if (inner[5] == 0) {
            EnsureMatrix_5a74b0((intptr_t)inner);
        }
        p = MultiplyMatrixWithVector(posBuf, inner[5], posBuf);
        posBuf[0] = p[0];
        posBuf[1] = p[1];
        posBuf[2] = p[2];
        half = ((CBulkView_5a74b0*)this)->Func_5aa2f0(6);
        if (Func_53aff0(9, 0x12) == 0) {
            if (Func_53aff0(0x12, 0x16) == 0 && Func_53aff0(6, 9) == 0) {
                return;
            }
            half = half / 2;
            n = 0;
        } else {
            n = half / 2;
        }
        n = RandomRange(n, half);
        if (n > 0xf) n = 0x10;
        if (n < 1) return;
        do {
            (void)BranchBulkCall_853e0c();
            mdl = Func_853e30();
            mdl = GetLoadedPedModel_4082b0(mdl);
            {
                char slot = *(self + 0x36);
                int obj = Func_6301e0(*(float*)(((char*)gModelInfos[mdl]) + 0x28), mdl, (float*)posBuf, 0);
                *(int*)(self + 0x38 + slot * 4) = obj;
                if (obj != 0) {
                    *(self + 0x36) = *(self + 0x36) + 1;
                    ((CPedCalls_5a74b0*)(intptr_t)obj)->Func_600a80(2);
                    ((CPedIntelCalls_5a74b0*)(intptr_t)*(int*)(obj + 0x47c))->Func_61ce70(7);
                    void* mem = Func_639c00(0x18);
                    unsigned int task = mem ? Func_6a0560(mem, 0, (intptr_t)this) : 0;
                    ((CTaskMgrCalls_5a74b0*)(intptr_t)(*(int*)(obj + 0x47c) + 4))->Func_6add10(task, 4, 0);
                }
            }
            n = n - 1;
        } while (n != 0);
    }
    return;

clear:
    if (*(self + 0x35) != 0) {
        int* piVar = (int*)(self + 0x38);
        int k;
        for (k = 0; k < 16; k++, piVar++) {
            if (*piVar != 0) {
                if (((CPedAlive_76*)*piVar)->Func_600030()) {
                    BulkCall_62e8f0((unsigned int*)*piVar);
                }
                *piVar = 0;
            }
        }
        *(self + 0x36) = 0;
    }
}

int GetAnimBlockIndex(const char* name); // 0x4ddac0
void RemoveAnimBlockRef(int i);          // 0x4de160

// 0x5aad60
// sic: when +0xe is not 0, 1 or 2, the original passes an uninitialised stack slot.
void __fastcall Func_5aad60(int param_1) {
    if (*(char*)(param_1 + 0xba) != 0) {
        char cVar1 = *(char*)(param_1 + 0xe);
        int iVar2;
        if (cVar1 == 0) {
            iVar2 = GetAnimBlockIndex("int_house");
        } else if (cVar1 == 1) {
            iVar2 = GetAnimBlockIndex("int_shop");
        } else if (cVar1 == 2) {
            iVar2 = GetAnimBlockIndex("int_office");
        }
        RemoveAnimBlockRef(iVar2);
        *(char*)(param_1 + 0xba) = 0;
    }
}

// 0x5aae20
bool CLayoutBulkCall_5aae20::Call(unsigned int a) {
    int* p;
    int i;
    for (i = 0, p = (int*)((char*)this + 0x10); i < 8; i++, p++) {
        if (*p && *(unsigned char*)*(int*)(*p + 0x14) == a) {
            return true;
        }
    }
    return false;
}

// 0x5ac500
void CBranchBulkView_5a74b0::Func_5ac500() {
    CBranchBulkView_5a74b0* param_1 = this;
    int* piVar;
    int i;
    char cVar1;

    if (param_1->field_30 != 0 && gBranchDraft_c40eda != '\0') {
        piVar = (int*)((char*)param_1 + 0x78);
        for (i = 0x10; i != 0; i--) {
            if (*piVar) {
                if (((CPedAlive_76*)*piVar)->Func_600030()) {
                    ((CBulkCallView_5a74b0*)this)->Func_5aaa50(*piVar);
                }
                *piVar = 0;
            }
            piVar++;
        }
        cVar1 = param_1->field_e;
        if (cVar1 != '\0' && cVar1 == '\x02') {
            Func_5aaab0();
        }
    }
}

#include "InteriorMgr.h"

class CNodeCall_5ac5b0 {
public:
    void Func_5ab1a0(); // 0x5ab1a0
};
class CListClear_5adf70 {
public:
    void Func_4b03c0(); // 0x4b03c0
};
class CFurnitureDtor_5adf70 {
public:
    void Func_5a6630(); // 0x5a6630
};
class CRecView_5adff0 {
public:
    int Func_5a6830(int e);                        // 0x5a6830
    unsigned char Func_5a95f0(int r, int corners); // 0x5a95f0
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    unsigned char* field_14; // +0x14
};

// draft: CNode_5ae1b0 is the node; the flags at +0xb8/+0xb9 are read through this
// 0x5ac5b0
void CNode_5ae1b0::Func_5ac5b0() {
    unsigned char* p = (unsigned char*)this;
    ((CNode_5ae1b0*)this)->Func_5aadd0();
    if (p[0xb8] == 0) {
        ((CNodeCall_5ac5b0*)this)->Func_5ab1a0();
    }
    if (p[0xb8] != 0 && p[0xb9] == 0) {
        ((CBranchBulkView_5a74b0*)this)->Func_5ac560();
    }
    if (p[0xb9] != 0) {
        ((CBranchBulkView_5a74b0*)this)->Func_5ac500();
    }
    ((CLayoutBulkCall_5aacd0*)this)->Call();
}

// draft: the body of the manager's destructor path; the tail call target is not named
// 0x5adf70
void CUnk_5ae470::Func_5adf70() {
    for (CNode_5ae1b0* n = (CNode_5ae1b0*)m_list428c.head; n; n = n->next) {
        n->Func_5aae60();
    }
    ((CListClear_5adf70*)&m_list428c)->Func_4b03c0();
    ((CListClear_5adf70*)&m_list3ca0)->Func_4b03c0();
    ((CListClear_5adf70*)&m_list4298)->Func_4b03c0();
    ((CFurnitureDtor_5adf70*)gFurnitureMgr_c384f8)->Func_5a6630();
}

// draft: entries of each node are CRec_5a7770 pointers, tested by 0x5a6830, handed to 0x5a95f0
// 0x5adff0
bool CInteriorMgr::Func_5adff0(CEntity* e, CVector* corners) {
    CUnk_5ae470* self = (CUnk_5ae470*)this;
    int* node = (int*)self->m_list428c.head;
    while (node != 0) {
        for (int i = 0; i < 8; i++) {
            int* slot = node + 4 + i;
            if (*slot != 0) {
                int r = ((CRecView_5adff0*)*slot)->Func_5a6830((intptr_t)e);
                if (r != 0) {
                    return ((CRecView_5adff0*)*slot)->Func_5a95f0(r, (intptr_t)corners);
                }
            }
        }
        node = (int*)node[1];
    }
    return false;
}

// draft: rand() scaled to a float, then truncated to int (the cast calls 0x853e30)
extern double gNextDraft_8a2228; // 0x8a2228
// 0x5b03b0
int __fastcall Func_5b03b0(int) {
    int r = rand() & 0xffff;
    float f = (float)(r * g_8a1cf8);
    int v = (int)(f * gNextDraft_8a2228);
    if (v > 0x32) return 0;
    if (v > 0x19) return 3;
    return ((v <= 10) - 1 & 0xfffffffd) + 9;
}

extern float g_8a2240;   // 0x8a2240
extern float g_8a1e20;   // 0x8a1e20
extern double g_8a30e8;  // 0x8a30e8
extern char* gCamMatrix; // 0xbfc45c
extern CVector gCamPos;  // 0xbfc44c

// 0x5a8200
unsigned int CTypedBulkCall_5a8200::Call() {
    CTypedBulkCall_5a8200* param_1 = this;
    float* pfVar2;
    float local_14, local_10, local_c;
    if (gCamMatrix == 0) {
        pfVar2 = (float*)&gCamPos;
    } else {
        pfVar2 = (float*)(gCamMatrix + 0x30);
    }
    local_14 = pfVar2[0];
    local_10 = pfVar2[1];
    local_c = pfVar2[2];
    if (((CTypedBulkCall_5a6860*)this)->Call(&local_14, g_8a2240, g_8a2240, 0.0f) != 0) {
        return 1;
    }
    if ('\0' < *(char*)(param_1->field_14 + 5)) {
        float d0 = local_14 - param_1->field_400;
        float d1 = local_10 - param_1->field_404;
        if (d0 * d0 + d1 * d1 + 0.0f < gNextDraft_8a2228) {
            return 1;
        }
    }
    return 0;
}

// 0x5a82c0 (draft: matrix helpers and the object creation are placeholders named after their address;
// the stack matrices are the decompiler's local_* blocks)
void* Func_4040a0(unsigned int size);                          // 0x4040a0
void* __fastcall Func_403e00(void* mem, int /* unused edx */); // 0x403e00
void Func_57c410(void* ent);                                   // 0x57c410
// (redeclaration of Func_5a6ba0 dropped: stubbed above)
void __fastcall Func_5b12d0(void* m, int);      // 0x5b12d0
void* Func_5b2590(void* out, void* a, void* b); // 0x5b2590
// CMatrix::~CMatrix (0x5b1130) and operator= (0x5b1e10) as the original calls them, on a raw matrix buffer
static inline void DestroyMatrix_5a74b0(void* m) { ((CMatrix*)m)->~CMatrix(); }
unsigned short Func_853e0c(); // 0x853e0c
int Func_853e30();            // 0x853e30 (float to int: the operand is on the FPU stack in the original)
extern double gDraft_8a1dd0;  // 0x8a1dd0
extern const double g_8a1cf8; // 0x8a1cf8
extern double gDraft_8a1fa8;  // 0x8a1fa8
extern float gDraft_8a22bc;   // 0x8a22bc
extern double gDraft_8adc20;  // 0x8adc20

// 0x5a82c0
unsigned int Func_5a82c0(int param_1, int param_2, int param_3, float param_4, int param_5,
                         float param_6, float* param_7, float* param_8, char param_9) {
    unsigned char* cfg = *(unsigned char**)(param_1 + 0x14);
    unsigned char m1[72], m2[72], m3[72], m4[72], m5[72], m6[72], m7[72], m8[72], m9[72], m10[72]; // CMatrix is 0x48 bytes
    int entry, cell_x;
    int obj_mem;
    void* obj;
    float fVar3, fVar7, fVar8, local_18, local_1c, local_20, local_14, cell_y, px, py, pz, one;
    unsigned char b;

    // draft: the decompiler lost the object pointer behind local_24; taken to be param_1 here
    if (gList_c3a564.count < 1) goto fail;
    // param_6 carries 1, 2 or 4 as float bit patterns
    if (param_6 == 1.4013e-45f || param_6 == 4.2039e-45f) {
        fVar7 = (float)cfg[0xd];
        fVar8 = (float)cfg[0xc];
    } else {
        fVar7 = (float)cfg[0xc];
        fVar8 = (float)cfg[0xd];
    }
    local_18 = (float)cfg[0xc];
    local_20 = (float)cfg[0xd];
    local_1c = fVar7;
    if (param_5 == 1 && param_9 == 0 && !((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a6b10(param_2, param_3, (int)fVar7, (int)fVar8, cfg[0x10]))
        goto fail;

    fVar3 = (float)gDraft_8a1dd0;
    if (cfg[0x13] == 0) {
        Func_5b12d0(m1, 0);
    } else {
        fVar7 = fVar3 - local_18 * fVar3;
        local_20 = fVar3 - local_20 * fVar3;
        Func_5b12d0(m6, 0);
        ((CMatrix*)m6)->SetTranslate(fVar7, local_20, 0.0f);
        Func_5b12d0(m5, 0);
        b = cfg[0x13];
        local_18 = (float)(b * 2);
        local_14 = (float)Func_853e0c() * (float)g_8a1cf8;
        local_14 = (float)(Func_853e30() - b) * (float)gDraft_8adc20;
        ((CMatrix*)m6)->RotateZ(local_14);
        Func_5b12d0(m4, 0);
        local_14 = -fVar7;
        ((CMatrix*)m4)->SetTranslate(local_14, -local_20, gDraft_8a22bc);
        void* prod = Func_5b2590(m2, Func_5b2590(m3, m4, m5), m6);
        *(CMatrix*)m1 = *(CMatrix*)prod; // 0x5b1e10
        DestroyMatrix_5a74b0(m2);
        DestroyMatrix_5a74b0(m3);
        DestroyMatrix_5a74b0(m4);
        DestroyMatrix_5a74b0(m5);
        DestroyMatrix_5a74b0(m6);
        fVar7 = local_1c;
    }
    new ((void*)m8) CMatrix((float*)((unsigned char*)param_1 + 0x18), false); // the matrix at ebp-0x218 (CMatrix::CMatrix(float*, bool), wraps the rw matrix at +0x18)
    Func_5b12d0(m7, 0);
    ((CMatrix*)m7)->RotateZ((float)param_5 * (float)gDraft_8a1fa8 * (float)gDraft_8a1dd0);

    cell_x = 0;
    cell_y = 0.0f;
    if (param_6 == 1.4013e-45f) {
        cell_x = (int)fVar7 - 1;
    } else if (param_6 == 2.8026e-45f) {
        cell_x = (int)fVar7 - 1;
        cell_y = (float)((int)fVar8 - 1);
    } else if (param_6 == 4.2039e-45f) {
        cell_y = (float)((int)fVar8 - 1);
    }

    one = (float)gDraft_8a1dd0;
    px = py = pz = 0.0f;
    if (param_5 == 1 || param_5 == 2) {
        px = (float)cell_x + (float)param_2 + (float)(-(int)cfg[2]) * one + one;
        py = (float)(-(int)cfg[3]) * one + (float)param_3 + (float)(int)cell_y + one;
        pz = (float)(-(int)cfg[4]) * one * fVar7 + param_4;
    } else if (param_5 == 0) {
        px = (float)cell_x + (float)param_2 + (float)(-(int)cfg[2]) * one + one;
        py = (float)(-(int)cfg[3]) * one + (float)param_3 + (float)(int)cell_y + one;
        pz = (float)cfg[4] * one - param_4;
    }
    // draft: px/py/pz feed the matrix chain (m7, m8, m9, m10) that is not recovered yet
    (void)m8;
    (void)m9;
    (void)m10;
    (void)px;
    (void)py;
    (void)pz;

    entry = (int)(intptr_t)gList_c3a564.RemoveHead();
    if (entry == 0) goto fail;
    obj_mem = (intptr_t)Func_4040a0(0x38);
    obj = obj_mem ? Func_403e00((void*)obj_mem, 0) : (void*)0;
    *(void**)(entry + 8) = obj;
    *((unsigned char*)obj + 0x2f) = *(unsigned char*)((unsigned char*)param_1 + 0x10);
    *(unsigned int*)((unsigned char*)obj + 0x1c) |= 0x10000u;
    *(unsigned int*)((unsigned char*)obj + 0x1c) |= 0x400000u;
    Func_57c410(obj);
    *(unsigned short*)(entry + 0xc) = (unsigned short)param_2;
    *(unsigned short*)(entry + 0xe) = (unsigned short)param_3;
    ((CList_4b0300*)(intptr_t)(param_1 + 0x5c))->AddToFront((CListNode_4b0300*)(intptr_t)entry);
    if (param_5 == 1) {
        ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a6ba0(param_2, param_3, (int)local_1c, (int)fVar8, cfg[0x11] == 0 ? 5 : 6, 1);
    }
    *param_7 = local_1c;
    *param_8 = fVar8;
    return (uintptr_t)obj;

fail:
    *param_7 = 0.0f;
    *param_8 = 0.0f;
    return 0;
}

// (redeclaration of Func_5a6670 dropped: stubbed above)

// 0x5a8890
int CRec_5a7770::Func_5a8890(int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9,
                             int* p10, int* p11, int* p12, int* p13,
                             unsigned int* p14, unsigned int* p15) {
    unsigned char* cfg = (*(unsigned char**)&this->field_14);
    int iVar1 = p8;
    int obj = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(p2, p3, p4, cfg[0x1f]);
    int local_c = p7;
    int limit = 100;
    int local_8 = 0;
    int iVar4 = 0, iVar5 = 0;
    int r = 0;
    float f14 = 0.0f, f18 = 0.0f;

    if (p7 != -1 && p8 != -1) limit = 1;
    if (obj == 0) return 0;
    unsigned char* ob = (unsigned char*)obj;
    while (true) {
        // draft: the original draws one value through 0x853e0c/0x853e30 here; the exact use is not recovered
        if (local_c == -1) {
            (void)Func_853e0c();
            p7 = Func_853e30();
        }
        if (p7 == 1 || p7 == 3) {
            if (iVar1 == -1) {
                (void)Func_853e0c();
                p8 = Func_853e30();
            }
            iVar4 = p9;
            iVar5 = p8;
            if (p7 != 1) iVar4 = ((int)cfg[2] - (int)ob[0xd]) - p9;
        } else {
            if (iVar1 == -1) {
                (void)Func_853e0c();
                p8 = Func_853e30();
            }
            iVar4 = p8;
            iVar5 = p9;
            if (p7 != 2) iVar5 = ((int)cfg[3] - (int)ob[0xd]) - p9;
        }
        r = (int)Func_5a82c0(obj, iVar4, iVar5, *(float*)&p5, p6, *(float*)&p7, &f14, &f18, 0);
        if (r != 0) break;
        local_8++;
        if (limit <= local_8) return 0;
    }
    if (p10) *p10 = p7;
    if (p11) *p11 = p8;
    if (p12) *p12 = iVar4;
    if (p13) *p13 = iVar5;
    if (p14) *p14 = *(unsigned int*)&f14;
    if (p15) *p15 = *(unsigned int*)&f18;
    return r;
}

// callees of 0x5a8c20 that no other unit in this file declares yet
extern double gDraft_8a2b68; // 0x8a2b68
int Func_5b90b0(int);        // 0x5b90b0
void Func_57c480(void* ent); // 0x57c480

// 0x5a8aa0
// draft: argument roles from the stack layout, same shape as 0x5a8890; the random draw for mode -1
// is the 853e0c/853e30 pair with the FPU scale (0x8a1cf8, 0x8a1de8) not reproduced
int CRec_5a7770::Func_5a8aa0(int p2, int p3, int p4, float p5, int p6, int p7, int p8,
                             int* o1, int* o2, int* o3, unsigned int* o4, unsigned int* o5) {
    unsigned char* cfg = (*(unsigned char**)&this->field_14);
    int obj = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(p2, p3, p4, cfg[0x1f]);
    int mode = p7;
    int edi = p7, esi = p7;
    const int limit = 20;
    int count = 0;
    unsigned int r = 0;
    float f14 = 0.0f, f18 = 0.0f;

    if (obj == 0) return 0;
    unsigned char* ob = (unsigned char*)obj;
    while (count < limit) {
        if (p7 == -1) {
            (void)Func_853e0c();
            mode = Func_853e30();
        }
        if (mode == 1) {
            edi = p8;
            esi = 0;
        } else if (mode == 3) {
            edi = (int)cfg[2] - (int)ob[0xd] - p8;
            esi = (int)cfg[3] - (int)ob[0xc];
        } else if (mode == 2) {
            edi = (int)cfg[2] - (int)ob[0xc];
            esi = p8;
        } else if (mode == 0) {
            esi = (int)cfg[3] - (int)ob[0xd] - p8;
            edi = 0;
        }
        r = Func_5a82c0(obj, edi, esi, p5, p6, *(float*)&mode, &f14, &f18, 0);
        if (r != 0) break;
        if (++count >= limit) return 0;
    }
    if (o1) *o1 = mode;
    if (o2) *o2 = edi;
    if (o3) *o3 = esi;
    if (o4) *o4 = *(unsigned int*)&f14;
    if (o5) *o5 = *(unsigned int*)&f18;
    return r;
}

// 0x5a8c20
// draft: the SEH frame, the Ghidra local_* blocks and the stack matrices are simplified
unsigned int CTypedBulkCall_5a8c20::Call(char param_2, int param_3, float param_4, float param_5, float param_6, float param_7) {
    CTypedBulkCall_5a8c20* param_1 = this;
    unsigned int* puVar2 = *(unsigned int**)(*(int*)(0x00b12818 + 4 * *(unsigned short*)(param_3 + 8)) + 0x14);
    float local_2c = (float)(int)puVar2[0];
    float local_28 = (float)(int)puVar2[1];
    float local_24 = (float)(int)puVar2[2];
    int iVar5 = param_1->field_14;
    float fVar3 = (float)gDraft_8a1dd0;
    float local_20 = param_4 + (float)(-(int)*(unsigned char*)(iVar5 + 2)) * fVar3;
    int local_14 = -(int)*(unsigned char*)(iVar5 + 4);
    float local_1c = (float)(-(int)*(unsigned char*)(iVar5 + 3)) * fVar3 + param_5;
    float local_18 = (fVar3 * (float)local_14 + param_6) - local_24;
    unsigned char local_14c[72], local_104[72], local_bc[72], local_74[72]; // CMatrix is 0x48 bytes
    float local_44 = 0, local_40 = 0, local_3c = 0;
    int local_34 = 0, local_30 = 0, local_7c = 0, local_78 = 0;
    (void)local_28;
    (void)local_2c;

    if (gList_c3a564.count > 0) {
        new ((void*)local_104) CMatrix((float*)((char*)param_1 + 0x18), false); // CMatrix::CMatrix(float*, bool) on the matrix at ebp-0x100
        local_34 = 0;
        local_30 = 0;
        local_7c = 0;
        local_78 = 0;
        Func_5b12d0(local_bc, 0);
        ((CMatrix*)local_bc)->RotateZ((param_7 * (float)gDraft_8a1fa8) / (float)gDraft_8a2b68);
        local_44 = local_44 + local_20;
        local_40 = local_40 + local_1c;
        local_3c = local_3c + local_18;
        void* uVar6 = Func_5b2590(local_14c, local_104, local_74);
        *(CMatrix*)local_bc = *(CMatrix*)uVar6; // 0x5b1e10
        DestroyMatrix_5a74b0(local_74);
        int iVar5b = (int)(intptr_t)gList_c3a564.RemoveHead();
        if (iVar5b != 0) {
            int iVar7 = Func_5b90b0(0x17c);
            unsigned int obj;
            if (iVar7 == 0) {
                obj = 0;
            } else {
                obj = ((CObjectCtor_5a74b0*)(intptr_t)iVar7)->Func_5b8f40((unsigned short)*(unsigned short*)(param_3 + 8), 0);
            }
            *(unsigned int*)(iVar5b + 8) = obj;
            ((CPlaceable*)(intptr_t)obj)->SetMatrix_560620((CMatrix*)local_bc);
            *(unsigned char*)(*(int*)(iVar5b + 8) + 0x2f) = param_1->field_10;
            unsigned int* puVar1 = (unsigned int*)(*(int*)(iVar5b + 8) + 0x1c);
            *puVar1 = *puVar1 | 0x10000;
            *(unsigned char*)(*(int*)(iVar5b + 8) + 0x13c) = 5;
            // draft: virtual slot 0x10 of the new object, called with 1 (not recovered)
            (*(void(__thiscall**)(void*, int))(*(int*)(*(int*)(iVar5b + 8)) + 0x10))((void*)*(int*)(iVar5b + 8), 1);
            Func_57c410(*(void**)(iVar5b + 8));
            *(short*)(iVar5b + 0xc) = (short)(int)(param_4 < 0 ? param_4 - 0.5f : param_4 + 0.5f);
            *(short*)(iVar5b + 0xe) = (short)(int)(param_5 < 0 ? param_5 - 0.5f : param_5 + 0.5f);
            ((CList_4b0300*)((char*)param_1 + 0x5c))->AddToFront((CListNode_4b0300*)(intptr_t)iVar5b);
            if (param_2 == 0) {
                unsigned int uVar = *(unsigned int*)(iVar5b + 8);
                DestroyMatrix_5a74b0(local_bc); // draft: the original runs two more cleanups on the stack matrices here
                return uVar;
            }
            unsigned int* puVar1b = (unsigned int*)(*(int*)(iVar5b + 8) + 0x140);
            *puVar1b = *puVar1b | 0x2000;
            if (((CUnk_5ae470*)gInteriorMgr_c3c788)->Func_5ae220((void*)param_1) == 0) {
                *(int*)(0x00c40b34 + *(int*)0x00c40b30 * 0x1c) = *(int*)(iVar5b + 8);
                *(unsigned int*)(0x00c40b38 + *(int*)0x00c40b30 * 0x1c) = (unsigned int)*(unsigned short*)(param_3 + 8);
                *(int*)(0x00c40b3c + *(int*)0x00c40b30 * 0x1c) = param_1->field_8;
                int iVar7 = *(int*)0x00c40b30 * 0x1c;
                *(float*)(0x00c40b40 + iVar7) = local_20;
                *(float*)(0x00c40b44 + iVar7) = local_1c;
                *(float*)(0x00c40b48 + iVar7) = local_18;
                *(unsigned char*)(0x00c40b4c + *(int*)0x00c40b30 * 0x1c) = 0;
                *(int*)0x00c40b30 = *(int*)0x00c40b30 + 1;
                unsigned int uVar = *(unsigned int*)(iVar5b + 8);
                DestroyMatrix_5a74b0(local_bc); // draft: the original runs two more cleanups on the stack matrices here
                return uVar;
            }
            int iVar8 = ((CUnk_5ae470*)gInteriorMgr_c3c788)->Func_5ae260(param_1->field_8, *(unsigned short*)(param_3 + 8), local_20, local_1c, local_18);
            if (iVar8 < 0 || ((unsigned char*)0x00c40b4c)[iVar8 * 0x1c] == 0) {
                iVar8 = ((CUnk_5ae470*)gInteriorMgr_c3c788)->Func_5ae260(param_1->field_8, *(unsigned short*)(param_3 + 8), local_20, local_1c, local_18);
                if (iVar8 >= 0) {
                    *(int*)(0x00c40b34 + iVar8 * 0x1c) = *(int*)(iVar5b + 8);
                }
                unsigned int uVar = *(unsigned int*)(iVar5b + 8);
                DestroyMatrix_5a74b0(local_bc); // draft: the original runs two more cleanups on the stack matrices here
                return uVar;
            }
            Func_57c480(*(void**)(iVar5b + 8));
            if (*(void**)(iVar5b + 8) != 0) {
                // draft: virtual slot 0 (deleting dtor) of the object
                (*(void(__thiscall**)(void*, int))(*(int*)(*(int*)(iVar5b + 8))))((void*)*(int*)(iVar5b + 8), 1);
            }
            *(int*)(iVar5b + 8) = 0;
            ((CList_4b0300*)((char*)param_1 + 0x5c))->Remove((CListNode_4b0300*)(intptr_t)iVar5b);
            gList_c3a564.AddToFront((CListNode_4b0300*)(intptr_t)iVar5b);
        }
        DestroyMatrix_5a74b0(local_bc); // draft: the original runs two more cleanups on the stack matrices here
    }
    return 0;
}

// 0x5a9040
void __fastcall Func_5a9040(int param_1) {
    memset((void*)(param_1 + 0x68), 0, 900);
    int iVar2 = *(int*)(param_1 + 0x14);
    int iVar4, iVar5, iVar7, iVar6, local_c;
    char* pcVar3;
    unsigned char cVar1;

    // rows [6],[7]: cells with x = [6]..[7] at row 0 (stride 1), value 8
    if (*(char*)(iVar2 + 6) != -1 && (int)*(char*)(iVar2 + 7) != (int)*(char*)(iVar2 + 6) &&
        -1 < (int)*(char*)(iVar2 + 7) - (int)*(char*)(iVar2 + 6)) {
        iVar4 = (int)*(char*)(iVar2 + 6);
        iVar5 = *(char*)(iVar2 + 7) - iVar4;
        if (-1 < iVar4 && *(char*)(iVar2 + 2) != 0 && iVar4 + iVar5 <= (int)*(unsigned char*)(iVar2 + 3) && 0 < iVar5) {
            for (int i = 0; i < iVar5; i++) {
                cVar1 = *(unsigned char*)(param_1 + 0x68 + iVar4 + i);
                if (cVar1 != 3 && cVar1 == 0) *(unsigned char*)(param_1 + 0x68 + iVar4 + i) = 8;
            }
        }
    }
    iVar2 = *(int*)(param_1 + 0x14);
    if (*(char*)(iVar2 + 8) != -1 && (int)*(char*)(iVar2 + 9) != (int)*(char*)(iVar2 + 8) &&
        -1 < (int)*(char*)(iVar2 + 9) - (int)*(char*)(iVar2 + 8)) {
        iVar5 = (int)*(char*)(iVar2 + 8);
        iVar7 = *(char*)(iVar2 + 9) - iVar5;
        iVar4 = *(unsigned char*)(iVar2 + 2) - 1;
        if (-1 < iVar4 && -1 < iVar5 && iVar7 + iVar5 <= (int)*(unsigned char*)(iVar2 + 3) && 0 < iVar7) {
            for (int i = 0; i < iVar7; i++) {
                unsigned char* c = (unsigned char*)(param_1 + 0x68 + iVar5 + iVar4 * 0x1e + i);
                if (*c != 3 && *c == 0) *c = 8;
            }
        }
    }
    iVar2 = *(int*)(param_1 + 0x14);
    if (*(char*)(iVar2 + 10) != -1 && (int)*(char*)(iVar2 + 11) != (int)*(char*)(iVar2 + 10) &&
        -1 < (int)*(char*)(iVar2 + 11) - (int)*(char*)(iVar2 + 10)) {
        iVar4 = (int)*(char*)(iVar2 + 10);
        iVar5 = *(char*)(iVar2 + 11) - iVar4;
        iVar7 = *(unsigned char*)(iVar2 + 3) - 1;
        if (-1 < iVar4 && -1 < iVar7 && iVar4 + iVar5 <= (int)*(unsigned char*)(iVar2 + 2) &&
            (int)*(unsigned char*)(iVar2 + 3) <= (int)*(unsigned char*)(iVar2 + 3) && 0 < iVar5) {
            pcVar3 = (char*)(param_1 + 0x68 + iVar7 + iVar4 * 0x1e);
            do {
                if (*pcVar3 != 3 && *pcVar3 == 0) *pcVar3 = 8;
                pcVar3 += 0x1e;
                iVar5--;
            } while (iVar5 != 0);
        }
    }
    iVar2 = *(int*)(param_1 + 0x14);
    if (*(char*)(iVar2 + 12) != -1 && (int)*(char*)(iVar2 + 13) != (int)*(char*)(iVar2 + 12) &&
        -1 < (int)*(char*)(iVar2 + 13) - (int)*(char*)(iVar2 + 12)) {
        iVar4 = (int)*(char*)(iVar2 + 12);
        iVar5 = *(char*)(iVar2 + 13) - iVar4;
        if (-1 < iVar4 && *(char*)(iVar2 + 2) != 0 && iVar4 + iVar5 <= (int)*(unsigned char*)(iVar2 + 3) && 0 < iVar5) {
            for (int i = 0; i < iVar5; i++) {
                cVar1 = *(unsigned char*)(param_1 + 0x68 + iVar4 + i);
                if (cVar1 != 3 && cVar1 == 0) *(unsigned char*)(param_1 + 0x68 + iVar4 + i) = 9;
            }
        }
    }
    iVar2 = *(int*)(param_1 + 0x14);
    if (*(char*)(iVar2 + 14) != -1 && (int)*(char*)(iVar2 + 15) != (int)*(char*)(iVar2 + 14) &&
        -1 < (int)*(char*)(iVar2 + 15) - (int)*(char*)(iVar2 + 14)) {
        iVar5 = (int)*(char*)(iVar2 + 14);
        iVar7 = *(char*)(iVar2 + 15) - iVar5;
        iVar4 = *(unsigned char*)(iVar2 + 2) - 1;
        if (-1 < iVar4 && -1 < iVar5 && iVar5 + iVar7 <= (int)*(unsigned char*)(iVar2 + 3) && 0 < iVar7) {
            for (int i = 0; i < iVar7; i++) {
                unsigned char* c = (unsigned char*)(param_1 + 0x68 + iVar5 + iVar4 * 0x1e + i);
                if (*c != 3 && *c == 0) *c = 9;
            }
        }
    }
    iVar2 = *(int*)(param_1 + 0x14);
    if (*(char*)(iVar2 + 16) != -1 && (int)*(char*)(iVar2 + 17) != (int)*(char*)(iVar2 + 16) &&
        -1 < (int)*(char*)(iVar2 + 17) - (int)*(char*)(iVar2 + 16)) {
        iVar4 = (int)*(char*)(iVar2 + 16);
        iVar5 = *(char*)(iVar2 + 17) - iVar4;
        iVar7 = *(unsigned char*)(iVar2 + 3) - 1;
        if (-1 < iVar4 && -1 < iVar7 && iVar4 + iVar5 <= (int)*(unsigned char*)(iVar2 + 2) && 0 < iVar5) {
            pcVar3 = (char*)(param_1 + 0x68 + iVar7 + iVar4 * 0x1e);
            do {
                if (*pcVar3 != 3 && *pcVar3 == 0) *pcVar3 = 9;
                pcVar3 += 0x1e;
                iVar5--;
            } while (iVar5 != 0);
        }
    }
    // the last three spans: rows of cfg[0x12+i] (x), [0x15+i] (y), [0x18+i] (w), [0x1b+i] (h), value 0xb
    for (local_c = 0; local_c < 3; local_c++) {
        iVar2 = *(int*)(param_1 + 0x14);
        if (*(char*)(iVar2 + 0x12 + local_c) != -1 && *(char*)(iVar2 + 0x15 + local_c) != -1) {
            iVar5 = (int)*(char*)(local_c + 0x1b + iVar2);
            iVar6 = (int)*(char*)(local_c + 0x15 + iVar2);
            iVar7 = (int)*(char*)(local_c + iVar2 + 0x18);
            iVar4 = (int)*(char*)(local_c + iVar2 + 0x12);
            if (-1 < iVar4 && -1 < iVar6 && iVar4 + iVar7 <= (int)*(unsigned char*)(iVar2 + 2) &&
                iVar6 + iVar5 <= (int)*(unsigned char*)(iVar2 + 3) && 0 < iVar7) {
                pcVar3 = (char*)(param_1 + 0x68 + iVar6 + iVar4 * 0x1e);
                do {
                    for (int j = 0; j < iVar5; j++) {
                        if (pcVar3[j] != 3 && pcVar3[j] == 0) pcVar3[j] = 0xb;
                    }
                    pcVar3 += 0x1e;
                    iVar7--;
                } while (iVar7 != 0);
            }
        }
    }
}

// 0x5a9860
void CUnk_5a74b0::Func_5a9860(int p1, int p2, int mode, int p4, int p5, int p6) {
    int param_1 = (intptr_t)this;
    float fA = (float)p4;
    float fB = (float)p5;
    if (mode == 0 || mode == 2) {
        fA = (float)(gTypedDraft_8a1dd0 + fA);
    } else if (mode == 1 || mode == 3) {
        fB = (float)(fB + gTypedDraft_8a1dd0);
    }
    unsigned int r = ((CTypedBulkCall_5a6670*)gFurnitureMgr_c384f8)->Call(p1, p2, (unsigned int)-1, *(unsigned char*)((*(int*)&this->pad_14[0]) + 0x1f));
    float scale = (float)(p6 * g_8a30e8);
    float arg1 = (float)(gTypedDraft_8a1dd0 + fA);
    float arg2 = (float)(fB + gTypedDraft_8a1dd0);
    ((CTypedBulkCall_5a8c20*)this)->Call(1, (int)r, arg1, arg2, g_8a1e20, scale);
}

// 0x5aa340
bool CUnk_5a74b0::Func_5aa340(int id, int* outEntry, int* outObj) {
    int entries[64];
    int owners[64];
    int n = 0;
    int* slot = (int*)((char*)this + 0x10);
    for (int i = 0; i < 8; ++i) {
        int obj = slot[i];
        if (obj == 0) continue;
        int cnt = *(signed char*)(obj + 0x40d);
        for (int j = 0; j < cnt; ++j) {
            char* e = (char*)(obj + 0x590 + j * 0x20);
            if (e[0] == id && e[1] == 0) {
                entries[n] = (intptr_t)e;
                owners[n] = obj;
                ++n;
            }
        }
    }
    if (n > 0) {
        float f = (float)((rand() & 0xffff) * g_8a1cf8);
        int idx = (int)(f * (float)n);
        *outEntry = entries[idx];
        *outObj = owners[idx];
        return true;
    }
    *outEntry = 0;
    *outObj = 0;
    return false;
}

int GetAnimBlockIndex(const char* name); // 0x4ddac0
void AddAnimBlockRef(int block);         // 0x4de140
void RemoveAnimBlockRef(int block);      // 0x4de160
void RequestModel(int id, int flags);    // 0x408b00
extern char gAnimBlocks_bd4ba0[][0x20];  // 0xbd4ba0
extern char gInteriorMgr_c3c788[];       // 0xc3c788
extern char gPaths_9e6a90[];             // 0x9e6a90
extern char gPedFlags_c40eb4[];          // 0xc40eb4
struct CPathsCall_5aae60 {
    void Func_451c30(int v); // 0x451c30
};

// 0x5aacd0
void CLayoutBulkCall_5aacd0::Call() {
    CLayoutBulkCall_5aacd0* param_1 = this;
    if (param_1->field_ba == 0) {
        char cVar1 = param_1->field_e;
        int iVar2;
        if (cVar1 == 0) {
            iVar2 = GetAnimBlockIndex("int_house");
        } else if (cVar1 == 1) {
            iVar2 = GetAnimBlockIndex("int_shop");
        } else {
            iVar2 = (intptr_t)param_1;
            if (cVar1 == 2) iVar2 = GetAnimBlockIndex("int_office");
        }
        if (gAnimBlocks_bd4ba0[iVar2][0] != 1) {
            RequestModel(iVar2 + 0x63e7, 8);
            return;
        }
        AddAnimBlockRef(iVar2);
        param_1->field_ba = 1;
    }
}

#pragma auto_inline(off) // the original calls it, ours inlined it
// 0x5aae60
void CNode_5ae1b0::Func_5aae60() {
    CNode_5ae1b0* param_1 = this;
    int* piVar2 = (int*)((char*)param_1 + 0x10);
    int iVar3 = 8;
    do {
        if (*piVar2 != 0) {
            ((CRec_5a7770*)*piVar2)->Func_5a77d0();
            ((CUnk_5ae470*)gInteriorMgr_c3c788)->Func_5ae460((CListNode_4b0300*)*piVar2);
        }
        piVar2 = piVar2 + 1;
        iVar3 = iVar3 - 1;
    } while (iVar3 != 0);
    iVar3 = 0;
    piVar2 = (int*)((char*)param_1 + 0x38);
    do {
        if (*piVar2 != 0) {
            if (!((CPedAlive_76*)*piVar2)->Func_600030()) {
                gPedFlags_c40eb4[iVar3] = 0;
            } else {
                if (!((CPedAlive_76*)*piVar2)->Func_5fbea0()) {
                    gPedFlags_c40eb4[iVar3] = 0;
                }
                BulkCall_62e8f0((unsigned int*)*piVar2);
            }
            *piVar2 = 0;
        }
        iVar3 = iVar3 + 1;
        piVar2 = piVar2 + 1;
    } while (iVar3 < 0x10);
    this->numIds = 0;
    ((CPathsCall_5aae60*)gPaths_9e6a90)->Func_451c30(this->pad_c);
    if (this->field_ba != 0) {
        char cVar1 = this->pad_e[0];
        int iVar4;
        if (cVar1 == 0) {
            iVar4 = GetAnimBlockIndex("int_house");
        } else if (cVar1 == 1) {
            iVar4 = GetAnimBlockIndex("int_shop");
        } else {
            iVar4 = (intptr_t)param_1;
            if (cVar1 == 2) iVar4 = GetAnimBlockIndex("int_office");
        }
        RemoveAnimBlockRef(iVar4);
        this->field_ba = 0;
    }
}
#pragma auto_inline(on)

// 0x5ad2b0
void CUnk_5a74b0::Func_5ad2b0(int a0, int a1, int a2, int a3) {
    float fB = (float)a1;
    int i = a0 & 3;
    float fC = (float)a2;
    if (a0 == 0 || a0 == 2) {
        fB = (float)(gTypedDraft_8a1dd0 + fB);
    } else if (a0 == 1 || a0 == 3) {
        fC = (float)(gTypedDraft_8a1dd0 + fC);
    }
    unsigned int r = ((CTypedBulkCall_5a6670*)gFurnitureMgr_c384f8)->Call(2, 8, (unsigned int)-1, *(unsigned char*)((*(int*)&this->pad_14[0]) + 0x1f));
    float scale = (float)(i * g_8a30e8);
    float arg1 = (float)(gTypedDraft_8a1dd0 + fB);
    float arg2 = (float)(fC + gTypedDraft_8a1dd0);
    ((CTypedBulkCall_5a8c20*)this)->Call(1, (int)r, arg1, arg2, g_8a1e20, scale);
}

extern float g_8a3244; // 0x8a3244
// (redeclaration of Func_5a6d90 dropped: stubbed above)
// 0x5ad620
// draft: Ghidra's callee arities are kept as drawn; 0x5ad080 takes a 4th stack argument in the original.
void __fastcall Func_5ad620(int p) {
    unsigned char* d = *(unsigned char**)((char*)p + 0x14);
    float local_20 = (float)((d[3] + d[2]) * 2);
    int local_8 = 0, local_c = 0, local_10 = 0, local_14 = -1, local_18 = 0, local_1c = 0;
    int local_24 = 0, local_28 = 0;
    unsigned int local_2c = 0, local_30 = 0;
    CRec_5a7770* self = (CRec_5a7770*)p;

    ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a6ba0(d[5] - 1, 0, 2, 1, 7, 0);
    ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a6ba0(d[5] - 2, 0, 1, 1, 2, 0);
    ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a6ba0(d[5] + 1, 0, 1, 1, 2, 0);
    local_14 = -1;
    if (self->Func_5a8aa0(2, 2, -1, 0.0f, 1, -1, 0, &local_8, &local_1c, &local_18, &local_30, &local_2c) != 0) {
        Func_5ad080(local_8, local_1c, local_18);
        local_14 = local_8;
    }
    ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a6c70(local_8, 2, 2, 1);
    int iVar8 = d[2] - 2;
    int iVar4 = d[3] - 2;
    local_10 = 1;
    if (0 < iVar8) {
        do {
            ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a6ba0(local_10, iVar4, 1, 1, 3, 0);
            ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a6ba0(local_10, 1, 1, 1, 3, 0);
            local_10 = local_10 + 1;
        } while (local_10 <= iVar8);
    }
    local_10 = 1;
    if (0 < iVar4) {
        do {
            ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a6ba0(1, local_10, 1, 1, 3, 0);
            ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a6ba0(iVar8, local_10, 1, 1, 3, 0);
            local_10 = local_10 + 1;
        } while (local_10 <= iVar4);
    }
    ((Interior_c*)(intptr_t)p)->Func_5a71b0(1, 1, 0, 0);
    ((Interior_c*)(intptr_t)p)->Func_5a71b0(1, iVar4, 0, 0);
    ((Interior_c*)(intptr_t)p)->Func_5a71b0(iVar8, 1, 0, 0);
    ((Interior_c*)(intptr_t)p)->Func_5a71b0(iVar8, iVar4, 0, 0);
    ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a6c70(0, 2, 2, 0);
    ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a6c70(2, 2, 2, 0);
    ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a6c70(1, 2, 2, 0);
    ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a6c70(3, 2, 2, 0);
    char cVar2 = (char)((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a66b0(2, 0, d[0x1f]);
    *((char*)p + 0x791) = cVar2;
    int r = ((CRec_5a7770*)(intptr_t)p)->Func_5a8890(2, 0, (int)cVar2, 0, 1, -1, -1, 0, &local_8, &local_c, 0, 0, 0, 0);
    if (r != 0) {
        self->Func_5ad470(local_8, local_c, r);
        r = ((CRec_5a7770*)(intptr_t)p)->Func_5a8890(2, 4, -1, 0, 1, local_8, local_c, 2, 0, 0, 0, 0, 0, 0);
        if (r == 0) ((CRec_5a7770*)(intptr_t)p)->Func_5a8890(2, 4, -1, 0, 1, local_8, local_c, 3, 0, 0, 0, 0, 0, 0);
    }
    r = ((CRec_5a7770*)(intptr_t)p)->Func_5a8890(2, 1, (int)*((char*)p + 0x791), 0, 1, -1, -1, 0, &local_8, &local_c, 0, 0, 0, 0);
    if (r != 0) self->Func_5ad370(local_8, local_c, r);
    r = ((CRec_5a7770*)(intptr_t)p)->Func_5a8890(2, 1, (int)*((char*)p + 0x791), 0, 1, -1, -1, 0, &local_8, &local_c, 0, 0, 0, 0);
    if (r != 0) self->Func_5ad370(local_8, local_c, r);
    if ((int)local_20 > 0x1c) {
        r = ((CRec_5a7770*)(intptr_t)p)->Func_5a8890(2, 1, (int)*((char*)p + 0x791), 0, 1, -1, -1, 0, &local_8, &local_c, 0, 0, 0, 0);
        if (r != 0) self->Func_5ad370(local_8, local_c, r);
    }
    int iVar4b = local_14;
    if (local_14 != 0) ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a6c70(0, 2, 0, 0);
    if (iVar4b != 2) ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a6c70(2, 2, 0, 0);
    if (iVar4b != 1) ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a6c70(1, 2, 0, 0);
    if (iVar4b != 3) ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a6c70(3, 2, 0, 0);
    r = ((CRec_5a7770*)(intptr_t)p)->Func_5a8890(2, 6, -1, 0, 1, -1, -1, 0, &local_8, 0, &local_28, &local_24, 0, 0);
    if (r != 0) ((CUnk_5a74b0*)p)->Func_5ad2b0(local_8, local_28, local_24, 0);
    ((CRec_5a7770*)(intptr_t)p)->Func_5a8890(2, 5, -1, 0, 1, -1, -1, 0, 0, 0, 0, 0, 0, 0);
    ((CRec_5a7770*)(intptr_t)p)->Func_5a8890(8, 0, -1, 0, 1, -1, -1, 0, 0, 0, 0, 0, 0, 0);
    ((CRec_5a7770*)(intptr_t)p)->Func_5a8890(8, 0, -1, 0, 1, -1, -1, 0, 0, 0, 0, 0, 0, 0);

    unsigned char bVar1 = d[0x1f];
    if (bVar1 < 0x4b) {
        if (bVar1 < 0x32) {
            local_20 = (float)Func_853e0c() * (float)g_8a1cf8;
            iVar8 = Func_853e30();
            iVar4 = 0x32;
        } else {
            local_20 = (float)Func_853e0c() * (float)g_8a1cf8;
            iVar8 = Func_853e30();
            iVar4 = 0x14;
        }
        iVar4 = iVar4 - iVar8;
    } else {
        local_20 = (float)Func_853e0c() * (float)g_8a1cf8;
        iVar4 = Func_853e30();
    }
    local_20 = (float)Func_853e0c() * (float)g_8a1cf8;
    iVar8 = Func_853e30();
    if (iVar8 < iVar4 && ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a70f0(2, 2, &local_10, &local_14)) {
        int uVar5 = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(8, 2, -1, d[0x1f]);
        local_20 = (float)gTypedDraft_8a1dd0 + (float)local_10;
        ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a8c20(0, uVar5, local_20, (float)local_14 + (float)gTypedDraft_8a1dd0, g_8a3244, 0);
        ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a6ba0(local_10, local_14, 2, 2, 2, 0);
    }
    local_20 = (float)Func_853e0c() * (float)g_8a1cf8;
    iVar8 = Func_853e30();
    if (iVar8 < iVar4 && ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a70f0(1, 1, &local_10, &local_14)) {
        int uVar5 = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(8, 5, -1, d[0x1f]);
        local_20 = (float)gTypedDraft_8a1dd0 + (float)local_10;
        ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a8c20(0, uVar5, local_20, (float)local_14 + (float)gTypedDraft_8a1dd0, g_8a3244, 0);
        ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a6ba0(local_10, local_14, 1, 1, 2, 0);
    }
    local_20 = (float)Func_853e0c() * (float)g_8a1cf8;
    iVar8 = Func_853e30();
    if (iVar8 < iVar4 && ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a70f0(1, 1, &local_10, &local_14)) {
        int uVar5 = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(8, 4, -1, d[0x1f]);
        local_20 = (float)gTypedDraft_8a1dd0 + (float)local_10;
        ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a8c20(0, uVar5, local_20, (float)local_14 + (float)gTypedDraft_8a1dd0, g_8a3244, 0);
        ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a6ba0(local_10, local_14, 1, 1, 2, 0);
    }
    iVar8 = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(8, 1, -1, d[0x1f]);
    local_20 = (float)d[3] * (float)gTypedDraft_8a1dd0 -
               (float)((unsigned char*)(size_t)iVar8)[0xd] * (float)gTypedDraft_8a1dd0;
    int uVar5 = Func_853e30();
    local_20 = (float)d[2] * (float)gTypedDraft_8a1dd0 -
               (float)((unsigned char*)(size_t)iVar8)[0xc] * (float)gTypedDraft_8a1dd0;
    int uVar6 = Func_853e30();
    Func_5a82c0(iVar8, uVar6, uVar5, 0.0f, 0, 0.0f, (float*)&local_30, (float*)&local_2c, 0);

    unsigned int uVar7 = d[2];
    local_10 = 0;
    if (uVar7 != 1 && (int)(uVar7 - 1) >= 0) {
        do {
            int i = local_10;
            unsigned char r1 = ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a6d90(local_10, 0);
            local_20 = (float)((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a6d90(i, d[3] - 1);
            if (r1 == 0 || r1 == 2) ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a7330(2, (float)local_10, 0, 2, 0);
            if (local_20 == 0.0f || *(unsigned int*)&local_20 == 1u) {
                local_20 = (float)(d[3] - 1);
                ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a7330(2, (float)local_10, (float)(int)local_20, 0, 0);
            }
            local_10 = i + 1;
        } while (local_10 < (int)(d[2] - 1));
    }
    local_10 = 1;
    if (1 < (int)(d[3] - 2)) {
        do {
            int i = local_10;
            unsigned char r1 = ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a6d90(0, local_10);
            local_20 = (float)((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a6d90(d[2] - 1, i);
            if (r1 == 0 || r1 == 2) ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a7330(2, 0, (float)local_10, 1, 0);
            if (local_20 == 0.0f || *(unsigned int*)&local_20 == 1u) {
                local_20 = (float)(d[2] - 1);
                ((CRecCalls_5a74b0*)(intptr_t)p)->Func_5a7330(2, (float)(int)local_20, (float)local_10, 3, 0);
            }
            local_10 = i + 1;
        } while (local_10 < (int)(d[3] - 2));
    }
}

// 0x5ae050
bool CInteriorMgr::Func_5ae050(int a) {
    int idx = a;
    if (a == 0) idx = GetAnimBlockIndex("int_house");
    else if (a == 1) idx = GetAnimBlockIndex("int_shop");
    else if (a == 2) idx = GetAnimBlockIndex("int_office");
    return gAnimBlocks_bd4ba0[idx][0] == 1;
}

// 0x5ae530
CUnk_5ae470::~CUnk_5ae470() {}

class CTypedBulkCall_5a66b0 {
public:
    unsigned int Call(int, int, unsigned int); // 0x5a66b0
};

extern float g_8a24c8;                                                                                                                                                               // 0x8a24c8
extern unsigned int gDraft_bffbe4;                                                                                                                                                   // 0xbffbe4
void FindObjectsInRange_57dc80(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out, bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x57dc80
static float* Draft_PedBoxPos_5ae680(char* ped) {
    char* m = *(char**)(ped + 0x14);
    return m ? (float*)(m + 0x30) : (float*)(ped + 4);
}
static bool Draft_OutsideBox_5ae680(const float* mn, const float* mx, const float* v) {
    return mn[0] > v[0] || mx[0] < v[0] || mn[1] > v[1] || mx[1] < v[1] || mn[2] > v[2] || mx[2] < v[2];
}
// 0x5ae680
// draft: the decomp reuses param_2 as a flag byte; kept as separate locals. Returns the OR of three
// point-in-box tests (the camera box, the player 0 box, and the player 1 box when present).
unsigned char Func_5ae680(int param_1, int param_2) {
    (void)param_1;
    float* src = g_modelInfo_b12818[*(short*)(param_2 + 0x22)]->field_14;
    float p0 = src[0], p1 = src[1], p2 = src[2], p3 = src[3], p4 = src[4], p5 = src[5];
    // the eight corners, as the decomp's stack slots lay them out (inputs to the transform below)
    float c[24] = {
        p0,
        p1,
        p2,
        p0,
        p4,
        p2,
        p3,
        p4,
        p2,
        p3,
        p1,
        p2,
        p0,
        p1,
        p5,
        p0,
        p4,
        p5,
        p3,
        p4,
        p5,
        p3,
        p1,
        p5,
    };
    float mn[3] = {g_8a4448, g_8a4448, g_8a4448};
    float mx[3] = {g_8a32e0, g_8a32e0, g_8a32e0};
    for (int n = 0; n < 8; n++) {
        float* pv = &c[n * 3];
        if (*(int*)(param_2 + 0x14) == 0) {
            EnsureMatrix_5a74b0((intptr_t)param_2);
        }
        float tmp[3];
        float* pf4 = (float*)MultiplyMatrixWithVector(tmp, *(unsigned int*)(param_2 + 0x14), (unsigned int*)pv);
        pv[0] = pf4[0];
        pv[1] = pf4[1];
        pv[2] = pf4[2];
        for (int k = 0; k < 3; k++) {
            if (pv[k] < mn[k]) mn[k] = pv[k];
            if (mx[k] < pv[k]) mx[k] = pv[k];
        }
    }
    float* cam = gCamMatrix ? (float*)(gCamMatrix + 0x30) : (float*)&gCamPos;
    bool inCam = !Draft_OutsideBox_5ae680(mn, mx, cam);

    char* ped0 = FindPlayerPed(0);
    bool inPed0 = !Draft_OutsideBox_5ae680(mn, mx, Draft_PedBoxPos_5ae680(ped0));

    bool inPed1 = false;
    char* ped1 = FindPlayerPed(1);
    if (ped1 != 0) inPed1 = !Draft_OutsideBox_5ae680(mn, mx, Draft_PedBoxPos_5ae680(ped1));

    // decomp: return bVar6 | param_2._3_1_ | local_5
    return (unsigned char)(inPed1 | inPed0 | inCam);
}

// 0x5aedc0
// draft: candidate buffer and the per-entry layout (int stride 0x14, entry +0x28 lists) are guesses from
// the decomp; the 8 KiB candidate array is on the stack as in the original.
int CUnk_5ae470::Func_5aedc0(CEntry_5ae9d0* e, int param_2) {
    int* param_1 = (int*)e;
    CEntity* found[0x800];
    short count = -1;
    int local_18 = 0;
    int iVar6 = 0;
    float camRadius = g_8a24c8; // (extern below)
    float* cam = gCamMatrix ? (float*)(gCamMatrix + 0x30) : (float*)&gCamPos;
    FindObjectsInRange_57dc80((CVector*)cam, camRadius, 0, &count, 0x800, found, 1, 0, 0, 0, 0);
    for (int i = 0; i < (short)count; i++) {
        CEntity* ent = (CEntity*)((char*)found[i]);
        char* model = (char*)g_modelInfo_b12818[ent->m_modelIndex];
        if ((*(int*)&ent->m_rwObject) == 0) continue;
        if (!(ent->m_areaCode == gDraft_bffbe4 || ent->m_areaCode == 0xd)) continue;
        if (model[0xd] == 0) continue;
        int local_10 = 0;
        int* piVar7 = param_1 + iVar6 * 0x14 + 10;
        int iVar5 = iVar6;
        while (local_10 < (int)(unsigned int)(unsigned char)model[0xd]) {
            char* eff = ((CModelInfoCalls_5a74b0*)model)->Func_4cec80(local_10);
            iVar6 = iVar5;
            if (eff[0xc] == 5 && Func_5ae680((int)(size_t)eff, (int)(size_t)found[i])) {
                bool dup = false;
                if (0 < iVar5) {
                    int* piVar4 = param_1;
                    int n = iVar5;
                    do {
                        if (piVar4[0] == (int)(size_t)found[i] &&
                            (iVar6 = local_18, ((char*)(size_t)piVar4[2])[0x11] == eff[0x11]))
                            dup = true;
                        piVar4 += 0x14;
                        n--;
                    } while (n != 0);
                }
                if (!dup && iVar6 < param_2) {
                    iVar6 = iVar6 + 1;
                    piVar7[-10] = (int)(size_t)found[i];
                    piVar7[-8] = (int)(size_t)eff;
                    *piVar7 = local_10;
                    piVar7[-9] = 1;
                    *(unsigned char*)(piVar7 + 9) = 0;
                    piVar7 += 0x14;
                    local_18 = iVar6;
                }
            }
            local_10++;
            iVar5 = iVar6;
        }
    }
    int iVar5 = iVar6;
    int* p = param_1;
    while (0 < iVar5) {
        Func_5ae3e0((CEntryFx_5ae3e0*)p, param_2);
        p += 0x14;
        iVar5--;
    }
    return iVar6;
}

// 0x5afdb0
void CRec_5a7770::Func_5afdb0() {
    int param_1 = (intptr_t)this;
    ((CTypedBulkCall_5a6ba0*)(param_1))->Call(0, 0, 2, 2, 2, 0);
    ((CTypedBulkCall_5a6ba0*)(param_1))->Call(0, (int)(*(unsigned char*)((*(int*)&this->field_14) + 3) - 2), 2, 2, 2, 0);
    ((CTypedBulkCall_5a6ba0*)(param_1))->Call((int)(*(unsigned char*)((*(int*)&this->field_14) + 2) - 2), 0, 2, 2, 2, 0);
    ((CTypedBulkCall_5a6ba0*)(param_1))->Call((int)(*(unsigned char*)((*(int*)&this->field_14) + 2) - 2), (int)(*(unsigned char*)((*(int*)&this->field_14) + 3) - 2), 2, 2, 2, 0);
    (*(unsigned char*)&this->pad_3f2[927]) = (unsigned char)((CTypedBulkCall_5a66b0*)gFurnitureMgr_c384f8)->Call(1, 0, *(unsigned char*)((*(int*)&this->field_14) + 0x1f));
    (*(unsigned char*)&this->pad_3f2[928]) = (unsigned char)((CTypedBulkCall_5a66b0*)gFurnitureMgr_c384f8)->Call(1, 1, *(unsigned char*)((*(int*)&this->field_14) + 0x1f));
    Func_5af740();
    Func_5afc30();
    Func_5b0410();
}

// ---- drafts: 0x5a93b0, 0x5a95f0, 0x5a9920 (Ghidra reading; receivers and some callees are placeholders) ----
extern float g_945314; // 0x945314
extern float g_8a3244; // 0x8a3244
// (redeclaration of Func_5a70f0 dropped: stubbed above)
extern int gDraft_c40a2c;                // 0xc40a2c
extern int gDraft_c40a30[64];            // 0xc40a30
extern void* gDraft_c40ec4;              // 0xc40ec4
void __fastcall Func_5afdb0(int p, int); // 0x5afdb0
void __fastcall Func_5ad620(int p);      // 0x5ad620
void __fastcall Func_5aceb0(int p);      // 0x5aceb0
void Func_853dfa(int);                   // 0x853dfa
// (redeclaration of Func_560570 dropped: stubbed above)
// (redeclaration of Func_5600f0 dropped: stubbed above)
// (redeclaration of Func_5a66b0 dropped: stubbed above)
// (redeclaration of Func_5a7330 dropped: stubbed above)
// (redeclaration of Func_5a70f0 dropped: stubbed above)
// (redeclaration of Func_5a8c20 dropped: stubbed above)
void Func_5a9920(int p); // 0x5a9920

// 0x5a93b0
void CRec_5a7770::Func_5a93b0(CPoint_5ae9d0* p) {
    ((Interior_c*)this)->Func_5a6970((intptr_t)p);
    Func_5a9040((intptr_t)this);
    int mgr = ((CUnk_56061a*)this->m_node)->Func_5aa800();
    if (*(int*)(mgr + 0x14) == 0) {
        EnsureMatrix_5a74b0((intptr_t)mgr);
    }
    unsigned char mCopy_5b2440[0x48];
    ((CMatrix*)mCopy_5b2440)->Func_5b2440((CMatrix*)(intptr_t)*(int*)(mgr + 0x14)); // the copy at ebp-0x5c
    unsigned char* cfg = (unsigned char*)field_14;
    int local_18 = 0;
    float local_2c = 0.0f, local_30 = 0.0f, local_28 = 0.0f;
    if (*cfg != 'c') {
        if (gDraft_c40ec4 == 0) {
            local_18 = (int)((float)cfg[0x1e] + local_2c * local_30 * local_28 + 0.5f);
        } else {
            float* g = (float*)gDraft_c40ec4;
            local_18 = (int)(g[6] + 0.5f) * (int)(g[5] + 0.5f) * (int)(g[2] + 0.5f);
            local_18 += (int)(local_28 + 0.5f) * (int)(local_2c + 0.5f) * (int)(local_30 + 0.5f) + cfg[0x1e];
        }
        Func_853dfa(local_18);
    }
    (*(unsigned short*)&this->pad_3f2[26]) = 0;
    unsigned char k = *cfg;
    if (k == 0) ((CBranchBulkView_5a74b0*)this)->Func_5b0ad0(0);
    else if (k == 1) ::Func_5afdb0(0, 0); // receiver 0 in the draft
    else if (k == 2) Func_5ad620(0);
    else if (k == 3) Func_5a9920((intptr_t)this);
    else if (k == 4) Func_5aceb0(0);
    Func_5a7a40();
    if (((CUnk_5ae470*)gInteriorMgr_c3c788)->Func_5ae220(this) == 0 && gDraft_c40a2c < 0x40) {
        gDraft_c40a30[gDraft_c40a2c] = this->m_pair.field_8;
        gDraft_c40a2c++;
    }
    if (*(unsigned char*)field_14 == 2 || *(unsigned char*)field_14 == 3) Func_5a74b0((intptr_t)this);
}

// 0x5a95f0
unsigned char CRecView_5adff0::Func_5a95f0(int r, int corners) {
    unsigned char* base = (unsigned char*)this;
    unsigned char cVar1 = *this->field_14;
    if (cVar1 != 0 && cVar1 != 1 && cVar1 != 6) return 0;
    unsigned short* rec = (unsigned short*)r;
    int local_18 = rec[6], local_10 = rec[7];
    int local_c = local_10, local_8 = local_18;
    int grid[900];
    for (int i = 0; i < 900; i++) grid[i] = 0;
    grid[(unsigned int)rec[7] + (unsigned int)rec[6] * 0x1e] = 1;
    ((CRec_5a7770*)this)->Func_5a7870(rec[6], rec[7], &local_18, &local_8, &local_10, &local_c, (intptr_t)grid);
    float fVar6 = g_945314;
    float fVar5 = (float)gDraft_8a1dd0;
    unsigned char* cfg = this->field_14;
    float* out = (float*)corners;
    int local_14 = -(int)cfg[2];
    out[0] = (float)local_14 * fVar5 + (((float)local_18 - fVar5) - fVar6) + fVar5;
    out[1] = (float)(-(int)cfg[3]) * fVar5 + (float)local_c + fVar5 + fVar6 + fVar5;
    out[2] = fVar5 * (float)(-(int)cfg[4]);
    Func_8225a0(out, out, 1, base + 0x18);
    out[3] = (float)(-(int)cfg[2]) * fVar5 + (((float)local_18 - fVar5) - fVar6) + fVar5;
    out[4] = (float)(-(int)cfg[3]) * fVar5 + (((float)local_10 - fVar5) - fVar6) + fVar5;
    out[5] = fVar5 * (float)(-(int)cfg[4]);
    Func_8225a0(out + 3, out + 3, 1, base + 0x18);
    out[6] = (float)(-(int)cfg[2]) * fVar5 + fVar6 + (float)local_8 + fVar5 + fVar5;
    out[7] = (float)(-(int)cfg[3]) * fVar5 + (((float)local_10 - fVar5) - fVar6) + fVar5;
    out[8] = fVar5 * (float)(-(int)cfg[4]);
    Func_8225a0(out + 6, out + 6, 1, base + 0x18);
    out[9] = (float)(-(int)cfg[2]) * fVar5 + fVar6 + (float)local_8 + fVar5 + fVar5;
    out[10] = (float)(-(int)cfg[3]) * fVar5 + (float)local_c + fVar5 + fVar6 + fVar5;
    out[11] = fVar5 * (float)(-(int)cfg[4]);
    Func_8225a0(out + 9, out + 9, 1, base + 0x18);
    return 1;
}

static float BitsF_5a9920(unsigned int b) {
    union {
        unsigned int u;
        float f;
    } x;
    x.u = b;
    return x.f;
}
// 0x5a9920
// draft: the Ghidra float-typed slots that hold small integer bit patterns (1.4013e-45 = bits 1, ...) are
void Func_5a9920(int param_1) {
    unsigned char* cfg = *(unsigned char**)(param_1 + 0x14);
    CRec_5a7770* v = (CRec_5a7770*)param_1;
    *(unsigned char*)(param_1 + 0x791) = (unsigned char)((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a66b0(3, 1, cfg[0x1f]);
    int kind = *(signed char*)(param_1 + 0x791);
    ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a6ba0((int)(signed char)cfg[5] - 1, 0, 2, 2, 7, 0);
    int local_8 = 0, local_c = 0, local_14 = 0, local_10 = 0;
    float local_20 = (float)v->Func_5a8890(3, 0, -1, 0, 1, -1, -1, 0, &local_8, &local_c, 0, 0, 0, 0);
    float local_1c, local_18, fVar6, fVar9, fVar10, fVar12;
    if (0 < local_c &&
        v->Func_5a8890(3, 1, kind, 0, 1, local_8, local_c - 1, 0, 0, 0, 0, 0, 0, 0) != 0) {
        if (local_8 == 1) {
            local_1c = BitsF_5a9920(1);
            local_18 = (float)(local_c - 1);
            fVar6 = BitsF_5a9920(3);
            fVar9 = BitsF_5a9920(2);
            fVar10 = local_18;
            fVar12 = BitsF_5a9920(2);
        } else if (local_8 == 3) {
            unsigned int u = cfg[2];
            local_1c = (float)(u - 2);
            local_18 = (float)(local_c - 1);
            fVar6 = BitsF_5a9920(4);
            fVar9 = BitsF_5a9920(2);
            fVar10 = local_18;
            fVar12 = (float)(u - 3);
        } else if (local_8 == 0) {
            unsigned int u = cfg[3];
            local_18 = (float)(u - 2);
            local_1c = (float)(local_c - 1);
            fVar6 = BitsF_5a9920(3);
            fVar9 = BitsF_5a9920(1);
            fVar10 = (float)(u - 3);
            fVar12 = local_1c;
        } else {
            fVar6 = fVar9 = fVar10 = fVar12 = local_20;
            if (local_8 == 2) {
                local_1c = (float)(local_c - 1);
                local_18 = BitsF_5a9920(1);
                fVar6 = BitsF_5a9920(4);
                fVar9 = BitsF_5a9920(1);
                fVar10 = BitsF_5a9920(2);
                fVar12 = local_1c;
            }
        }
        ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a7330(FloatBits(fVar6), (float)(int)local_1c, (float)(int)local_18, FloatBits(fVar9), (int)local_20);
        ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a6ba0((int)fVar12, (int)fVar10, 1, 1, 2, 0);
    }
    if (v->Func_5a8890(3, 1, kind, 0, 1, local_8, local_c + 2, 0, 0, 0, 0, 0, 0, 0) != 0) {
        if (local_8 == 1) {
            local_18 = BitsF_5a9920(1);
            local_1c = (float)(local_c + 2);
            fVar6 = BitsF_5a9920(4);
            fVar9 = 0.0f;
            fVar10 = local_1c;
            fVar12 = BitsF_5a9920(2);
        } else if (local_8 == 3) {
            unsigned int u = cfg[2];
            local_18 = (float)(u - 2);
            local_1c = (float)(local_c + 2);
            fVar6 = BitsF_5a9920(3);
            fVar9 = 0.0f;
            fVar10 = local_1c;
            fVar12 = (float)(u - 3);
        } else if (local_8 == 0) {
            unsigned int u = cfg[3];
            local_18 = (float)(local_c + 2);
            local_1c = (float)(u - 2);
            fVar6 = BitsF_5a9920(4);
            fVar9 = BitsF_5a9920(3);
            fVar10 = (float)(u - 3);
            fVar12 = local_18;
        } else {
            fVar6 = fVar9 = fVar10 = fVar12 = local_20;
            if (local_8 == 2) {
                local_18 = (float)(local_c + 2);
                local_1c = BitsF_5a9920(1);
                fVar6 = BitsF_5a9920(3);
                fVar9 = BitsF_5a9920(3);
                fVar10 = BitsF_5a9920(2);
                fVar12 = local_18;
            }
        }
        ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a7330(FloatBits(fVar6), (float)(int)local_18, (float)(int)local_1c, FloatBits(fVar9), (int)local_20);
        ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a6ba0((int)fVar12, (int)fVar10, 1, 1, 2, 0);
    }
    v->Func_5a8890(3, 3, kind, 0, 1, -1, -1, 0, 0, 0, 0, 0, 0, 0);
    v->Func_5a8890(3, 2, kind, 0, 1, -1, -1, 0, 0, 0, 0, 0, 0, 0);
    local_20 = (float)Func_853e0c() * (float)g_8a1cf8;
    int roll = Func_853e30();
    int uVar14;
    if (roll < 0x19) {
        if (v->Func_5a8890(2, 6, -1, 0, 1, -1, -1, 0, &local_8, 0, &local_14, &local_10, 0, 0) == 0) goto LAB_5a9cfc;
        uVar14 = 8;
    } else {
        if (roll > 0x31) {
            if (roll > 0x4a) goto LAB_5a9cfc;
            if (v->Func_5a8890(2, 6, -1, 0, 1, -1, -1, 0, &local_8, 0, &local_14, &local_10, 0, 0) != 0)
                ((CUnk_5a74b0*)param_1)->Func_5a9860(2, 8, local_8, local_14, local_10, local_8);
        }
        if (v->Func_5a8890(2, 6, -1, 0, 1, -1, -1, 0, &local_8, 0, &local_14, &local_10, 0, 0) == 0) goto LAB_5a9cfc;
        uVar14 = 3;
    }
    ((CUnk_5a74b0*)param_1)->Func_5a9860(2, uVar14, local_8, local_14, local_10, local_8);
LAB_5a9cfc:
    {
        unsigned char bVar1 = cfg[0x1f];
        int iVar5, iVar7;
        if (bVar1 < 0x4b) {
            if (bVar1 < 0x32) {
                local_20 = (float)Func_853e0c() * (float)g_8a1cf8;
                iVar7 = Func_853e30();
                iVar5 = 0x32;
            } else {
                local_20 = (float)Func_853e0c() * (float)g_8a1cf8;
                iVar7 = Func_853e30();
                iVar5 = 0x14;
            }
            iVar5 = iVar5 - iVar7;
        } else {
            local_20 = (float)Func_853e0c() * (float)g_8a1cf8;
            iVar5 = Func_853e30();
        }
        int cx = 0, cy = 0;
        /* five placement attempts, each preceded by a random draw; the cell pick is 0x5a70f0 */
        local_20 = (float)Func_853e0c() * (float)g_8a1cf8;
        iVar7 = Func_853e30();
        if (iVar7 < iVar5 && ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a70f0(2, 2, &cx, &cy)) {
            unsigned int obj2 = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(8, 2, -1, cfg[0x1f]);
            ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a8c20(0, (int)obj2, (float)cx + (float)gDraft_8a1dd0, (float)cy + (float)gDraft_8a1dd0, g_8a3244, 0);
            ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a6ba0(cx, cy, 2, 2, 2, 0);
        }
        local_20 = (float)Func_853e0c() * (float)g_8a1cf8;
        iVar7 = Func_853e30();
        if (iVar7 < iVar5 && ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a70f0(1, 1, &cx, &cy)) {
            unsigned int obj2 = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(8, 5, -1, cfg[0x1f]);
            ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a8c20(0, (int)obj2, (float)cx + (float)gDraft_8a1dd0, (float)cy + (float)gDraft_8a1dd0, g_8a3244, 0);
            ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a6ba0(cx, cy, 1, 1, 2, 0);
        }
        local_20 = (float)Func_853e0c() * (float)g_8a1cf8;
        iVar7 = Func_853e30();
        if (iVar7 < iVar5 && ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a70f0(1, 1, &cx, &cy)) {
            unsigned int obj2 = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(8, 4, -1, cfg[0x1f]);
            ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a8c20(0, (int)obj2, (float)cx + (float)gDraft_8a1dd0, (float)cy + (float)gDraft_8a1dd0, g_8a3244, 0);
            ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a6ba0(cx, cy, 1, 1, 2, 0);
        }
        local_20 = (float)Func_853e0c() * (float)g_8a1cf8;
        iVar7 = Func_853e30();
        if (iVar7 < iVar5 && ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a70f0(1, 1, &cx, &cy)) {
            unsigned int obj2 = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(8, 3, -1, cfg[0x1f]);
            ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a8c20(0, (int)obj2, (float)cx + (float)gDraft_8a1dd0, (float)cy + (float)gDraft_8a1dd0, g_8a3244, 0);
            ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a6ba0(cx, cy, 1, 1, 2, 0);
        }
        local_20 = (float)Func_853e0c() * (float)g_8a1cf8;
        iVar7 = Func_853e30();
        if (iVar7 < iVar5 && ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a70f0(2, 2, &cx, &cy)) {
            unsigned int obj2 = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(8, 6, -1, cfg[0x1f]);
            ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a8c20(0, (int)obj2, (float)cx + (float)gDraft_8a1dd0, (float)cy + (float)gDraft_8a1dd0, g_8a3244, 0);
            ((CRecCalls_5a74b0*)(intptr_t)param_1)->Func_5a6ba0(cx, cy, 1, 1, 2, 0);
        }
        int obj = ((CFurnitureCalls_5a74b0*)gFurnitureMgr_c384f8)->Func_5a6670(8, 1, -1, cfg[0x1f]);
        float local_28 = 0.0f, local_24 = 0.0f;
        int a = Func_853e30();
        int b = Func_853e30();
        Func_5a82c0(obj, b, a, 0.0f, 0, 0.0f, &local_28, &local_24, 0);
    }
}
