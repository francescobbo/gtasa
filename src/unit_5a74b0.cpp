#include "Vector.h"
#include <windows.h>
#include "Entity.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "Unk_56061a.h"

// Unit 0x5a74b0-0x5b0b80 (split from unit_56061a.cpp; start: medium objmap boundary).
class CUnk_56061a;

class CUnk_5a74b0 { // placeholder: class unknown (row 0x5a74b0)
public:
    void Func_5aa7d0(int a0);
    void Func_5aa200(int a0);
    bool Func_5aa230(int a0); // 0x5aa230
    int Func_5aa280(); // 0x5aa280
    char pad_0[0xf];
    char field_f; // +0xf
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
extern float g_9433f0; // 0x9433f0
// 0x89b4f0 target: ??__Eg_c40ee4@@YAXXZ
float g_c40ee4 = g_9433f0 * 10.0; // 0xc40ee4

#include "Unk_5a74b0.h"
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
        if (*(signed char*)((char*)n + 0xe) == id)
            return true;
    return false;
}

// 0x5ae220
bool CUnk_5ae470::Func_5ae220(void* p) {
    int* ids = (int*)((char*)this + 0x42a8);
    int n = *(int*)((char*)this + 0x42a4);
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
            Func_5b3320(&p, ent->m_matrix, &e[i].points[j]->offset);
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
struct CTaskMgr_5aef { CTask* Func_6ad8d0(); }; // 0x6ad8d0 first non-null primary task
char* FindPlayerPed(int player); // 0x560ee0
extern int gTimeMs; // 0xc0fd74
// rebuilds the active nodes from up to 0x20 candidates (none while field_4750 is set); true when a
// record was handed out
// 0x5aef60
bool CUnk_5ae470::Func_5aef60() {
    CEntry_5ae9d0 e[0x20];
    if (field_4750)
        return false;
    int n = 0;
    bool added = false;
    char* ped = FindPlayerPed(-1);
    if (ped[0x2f] && field_4751) {
        CTaskMgr_5aef* tm = (CTaskMgr_5aef*)(*(char**)(ped + 0x47c) + 4);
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
    int Func_5ae2f0(int param_2);
    int Func_5aa2f0(int param_2);
    void Func_5ae330(int param_2, unsigned char param_3);
    void Func_5aa1a0(unsigned int param_2, unsigned char param_3);
    int Func_5ae260(int param_2, int param_3, float param_4, float param_5, float param_6);
    void Func_5ae0e0(int param_2);
};

// 0x5aa1a0
void CBulkView_5a74b0::Func_5aa1a0(unsigned int param_2, unsigned char param_3) {
    int param_1 = (int)this;
    unsigned int *puVar1;
    int iVar2;

    *(unsigned int *)(param_1 + 0x10) = 0;
    *(unsigned int *)(param_1 + 0x14) = 0;
    *(unsigned int *)(param_1 + 0x18) = 0;
    *(unsigned int *)(param_1 + 0x1c) = 0;
    *(unsigned int *)(param_1 + 0x20) = 0;
    *(unsigned int *)(param_1 + 0x24) = 0;
    *(unsigned int *)(param_1 + 0x28) = 0;
    *(unsigned int *)(param_1 + 0x2c) = 0;
    puVar1 = (unsigned int *)(param_1 + 0x78);
    iVar2 = 0x10;
    do {
      puVar1[-0x10] = 0;
      *puVar1 = 0;
      puVar1 = puVar1 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
    *(unsigned int *)(param_1 + 8) = param_2;
    *(unsigned char *)(param_1 + 0xd) = param_3;
    *(unsigned char *)(param_1 + 0xf) = 0;
    *(unsigned short *)(param_1 + 0xb8) = 0;
    *(unsigned short *)(param_1 + 0x34) = 0;
    *(unsigned char *)(param_1 + 0xba) = 0;
    return;
}

// 0x5aa2f0
int CBulkView_5a74b0::Func_5aa2f0(int param_2) {
    int param_1 = (int)this;
    int iVar1;
    int iVar2;
    char *pcVar3;
    int iVar4;
    int *piVar5;
    int iVar6;

    iVar2 = 0;
    piVar5 = (int *)(param_1 + 0x10);
    iVar6 = 8;
    do {
      iVar1 = *piVar5;
      if ((iVar1 != 0) && (iVar4 = (int)*(char *)(iVar1 + 0x40d), 0 < iVar4)) {
        pcVar3 = (char *)(iVar1 + 0x590);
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
void CBulkView_5a74b0::Func_5ae0e0(int param_2) {
    int param_1 = (int)this;
    char cVar1;

    if (*(int *)(param_2 + 0x38) == 0) {
      cVar1 = *(char *)(param_2 + 0x32);
    }
    else {
      cVar1 = *(char *)(*(int *)(param_2 + 0x38) + 0x32);
    }
    if (cVar1 != '\0') {
      if ((((*(float *)(param_1 + 0x4744) != *(float *)(param_2 + 0xc)) ||
           (*(float *)(param_1 + 0x474c) != *(float *)(param_2 + 0x14))) ||
          (*(float *)(param_1 + 0x4740) != *(float *)(param_2 + 8))) ||
         (*(float *)(param_1 + 0x4748) != *(float *)(param_2 + 0x10))) {
        *(unsigned int *)(param_1 + 0x43a8) = 0;
        *(unsigned int *)(param_1 + 0x42a4) = 0;
        *(unsigned int *)(param_1 + 0x472c) = 0x1010101;
        *(unsigned int *)(param_1 + 0x4730) = 0x1010101;
        *(unsigned int *)(param_1 + 0x4734) = 0x1010101;
        *(unsigned int *)(param_1 + 0x4738) = 0x1010101;
      }
      *(int *)(param_1 + 0x473c) = param_2;
      *(unsigned int *)(param_1 + 0x4740) = *(unsigned int *)(param_2 + 8);
      *(unsigned int *)(param_1 + 0x4744) = *(unsigned int *)(param_2 + 0xc);
      *(unsigned int *)(param_1 + 0x4748) = *(unsigned int *)(param_2 + 0x10);
      *(unsigned int *)(param_1 + 0x474c) = *(unsigned int *)(param_2 + 0x14);
    }
    return;
}

// 0x5ae260
int CBulkView_5a74b0::Func_5ae260(int param_2, int param_3, float param_4, float param_5, float param_6) {
    int param_1 = (int)this;
    int *piVar1;
    int iVar2;

    iVar2 = 0;
    if (0 < *(int *)(param_1 + 0x43a8)) {
      piVar1 = (int *)(param_1 + 0x43b0);
      do {
        if ((((piVar1[1] == param_2) && (*piVar1 == param_3)) && (param_4 == (float)piVar1[2])) &&
           ((param_5 == (float)piVar1[3] && (param_6 == (float)piVar1[4])))) {
          return iVar2;
        }
        iVar2 = iVar2 + 1;
        piVar1 = piVar1 + 7;
      } while (iVar2 < *(int *)(param_1 + 0x43a8));
    }
    return -1;
}

// 0x5ae2f0
int CBulkView_5a74b0::Func_5ae2f0(int param_2) {
    int param_1 = (int)this;
    int iVar1;
    int *piVar2;

    iVar1 = 0;
    if (0 < *(int *)(param_1 + 0x43a8)) {
      piVar2 = (int *)(param_1 + 0x43ac);
      do {
        if (*piVar2 == param_2) {
          return iVar1;
        }
        iVar1 = iVar1 + 1;
        piVar2 = piVar2 + 7;
      } while (iVar1 < *(int *)(param_1 + 0x43a8));
    }
    return -1;
}

// 0x5ae330
void CBulkView_5a74b0::Func_5ae330(int param_2, unsigned char param_3) {
    int param_1 = (int)this;
    int iVar1;
    int *piVar2;

    iVar1 = 0;
    if (0 < *(int *)(param_1 + 0x43a8)) {
      piVar2 = (int *)(param_1 + 0x43ac);
      while (*piVar2 != param_2) {
        iVar1 = iVar1 + 1;
        piVar2 = piVar2 + 7;
        if (*(int *)(param_1 + 0x43a8) <= iVar1) {
          return;
        }
      }
      *(unsigned char *)(param_1 + 0x43c4 + iVar1 * 0x1c) = param_3;
    }
    return;
}

void BulkCall_62e8f0(unsigned int *); // 0x62e8f0

// Field offsets follow the original object layout.
class CBulkCallView_5a74b0 {
public:
    void Func_5aaa50(int param_2);
};

// 0x5aaa50
void CBulkCallView_5a74b0::Func_5aaa50(int param_2) {
    int param_1 = (int)this;
    int *piVar1;
    int iVar2;

    iVar2 = 0;
    piVar1 = (int *)(param_1 + 0x38);
    while ((*piVar1 == 0 || (*piVar1 != param_2))) {
      iVar2 = iVar2 + 1;
      piVar1 = piVar1 + 1;
      if (0xf < iVar2) {
        return;
      }
    }
    BulkCall_62e8f0((unsigned int *)(param_2));
    *(unsigned int *)(param_1 + 0x38 + iVar2 * 4) = 0;
    *(char *)(param_1 + 0x36) = *(char *)(param_1 + 0x36) + -1;
    return;
}

class CTypedBulkCall_404b30 {
public:
    int Call(); // 0x404b30
};
class CTypedBulkCall_5a6860 {
public:
    int Call(float *, float, float, float); // 0x5a6860
};
class CTypedBulkCall_5a6a60 {
public:
    void Call(); // 0x5a6a60
};
class CTypedBulkCall_5a6ba0 {
public:
    void Call(int, int, int, int, int, char); // 0x5a6ba0
};
class CTypedBulkCall_5a7330 {
public:
    unsigned int Call(unsigned char, float, float, int, unsigned int); // 0x5a7330
};
class CTypedBulkCall_5a7870 {
public:
    void Call(int, int, int *, int *, int *, int *, int); // 0x5a7870
};
class CTypedBulkCall_5a8200 {
public:
    unsigned int Call(); // 0x5a8200
};
class CTypedBulkCall_5af3d0 {
public:
    unsigned int Call(int, float, float, unsigned int, unsigned int, int); // 0x5af3d0
};
extern double gTypedDraft_8a1d38; // 0x8a1d38
extern double gTypedDraft_8a1dc0; // 0x8a1dc0
extern double gTypedDraft_8a1dd0; // 0x8a1dd0
void TypedBulkCall_45b480(float, float, float, float, float, float); // 0x45b480

// Field offsets follow the original object layout.
class CTypedBulkView_5a74b0 {
public:
    void Func_5aadd0();
    unsigned int Func_5ae380(unsigned int param_2);
    void Func_5a77d0();
    unsigned int Func_5ae5d0(int param_2);
    unsigned int Func_5afb50(unsigned int param_2, int param_3, float param_4, int param_5);
    void Func_5ad370(int param_2, int param_3, unsigned int param_4);
    void Func_5afc30();
    void Func_5ad470(int param_2, int param_3, unsigned int param_4);
    void Func_5a7870(int param_2, int param_3, int *param_4, int *param_5, int *param_6, int *param_7, int param_8);
};

// 0x5a77d0
void CTypedBulkView_5a74b0::Func_5a77d0() {
    int param_1 = (int)this;
    float fVar1;

    fVar1 = (float)gTypedDraft_8a1d38;
    TypedBulkCall_45b480((float)(*(float *)(param_1 + 0x48) - fVar1), (float)(*(float *)(param_1 + 0x48) + fVar1), (float)(*(float *)(param_1 + 0x4c) - fVar1), (float)(*(float *)(param_1 + 0x4c) + fVar1), (float)(*(float *)(param_1 + 0x50) - fVar1), (float)(*(float *)(param_1 + 0x50) + fVar1));
    ((CTypedBulkCall_5a6a60*)(param_1))->Call();
    return;
}

// 0x5a7870
void CTypedBulkView_5a74b0::Func_5a7870(int param_2, int param_3, int *param_4, int *param_5, int *param_6, int *param_7, int param_8) {
    int param_1 = (int)this;
    int iVar1;
    int iVar2;

    while( true ) {
      if (0 < param_2) {
        iVar1 = param_2 + -1;
        if ((((iVar1 < (int)(unsigned int)*(unsigned char *)(*(int *)(param_1 + 0x14) + 2)) &&
             (param_3 < (int)(unsigned int)*(unsigned char *)(*(int *)(param_1 + 0x14) + 3))) && (-1 < iVar1)) &&
           (((-1 < param_3 && (*(char *)(param_3 + iVar1 * 0x1e + 0x68 + param_1) == '\x05')) &&
            (iVar2 = param_3 + param_2 * 0x1e, *(int *)(param_8 + -0x78 + iVar2 * 4) == 0)))) {
          *(unsigned int *)(param_8 + -0x78 + iVar2 * 4) = 1;
          if (iVar1 < *param_4) {
            *param_4 = iVar1;
          }
          ((CTypedBulkCall_5a7870*)(param_1))->Call((int)(iVar1), (int)(param_3), (int *)(param_4), (int *)(param_5), (int *)(param_6), (int *)(param_7), (int)(param_8));
        }
      }
      if (((param_3 < 0x1d) && (param_2 < (int)(unsigned int)*(unsigned char *)(*(int *)(param_1 + 0x14) + 2))) &&
         ((iVar1 = param_3 + 1, iVar1 < (int)(unsigned int)*(unsigned char *)(*(int *)(param_1 + 0x14) + 3) &&
          ((((-1 < param_2 && (-1 < iVar1)) &&
            (*(char *)(iVar1 + param_2 * 0x1e + 0x68 + param_1) == '\x05')) &&
           (iVar2 = param_2 * 0x1e + param_3, *(int *)(param_8 + 4 + iVar2 * 4) == 0)))))) {
        *(unsigned int *)(param_8 + 4 + iVar2 * 4) = 1;
        if (*param_7 < iVar1) {
          *param_7 = iVar1;
        }
        ((CTypedBulkCall_5a7870*)(param_1))->Call((int)(param_2), (int)(iVar1), (int *)(param_4), (int *)(param_5), (int *)(param_6), (int *)(param_7), (int)(param_8));
      }
      if (param_2 < 0x1d) {
        iVar1 = param_2 + 1;
        if (((iVar1 < (int)(unsigned int)*(unsigned char *)(*(int *)(param_1 + 0x14) + 2)) &&
            (param_3 < (int)(unsigned int)*(unsigned char *)(*(int *)(param_1 + 0x14) + 3))) &&
           (((-1 < iVar1 &&
             ((-1 < param_3 && (*(char *)(param_3 + iVar1 * 0x1e + 0x68 + param_1) == '\x05')))) &&
            (iVar2 = param_3 + (param_2 + 1) * 0x1e, *(int *)(param_8 + iVar2 * 4) == 0)))) {
          *(unsigned int *)(param_8 + iVar2 * 4) = 1;
          if (*param_5 < iVar1) {
            *param_5 = iVar1;
          }
          ((CTypedBulkCall_5a7870*)(param_1))->Call((int)(iVar1), (int)(param_3), (int *)(param_4), (int *)(param_5), (int *)(param_6), (int *)(param_7), (int)(param_8));
        }
      }
      if ((((param_3 < 1) || ((int)(unsigned int)*(unsigned char *)(*(int *)(param_1 + 0x14) + 2) <= param_2)) ||
          (iVar1 = param_3 + -1, (int)(unsigned int)*(unsigned char *)(*(int *)(param_1 + 0x14) + 3) <= iVar1)) ||
         (((param_2 < 0 || (iVar1 < 0)) ||
          ((*(char *)(iVar1 + param_2 * 0x1e + 0x68 + param_1) != '\x05' ||
           (iVar2 = param_2 * 0x1e + param_3, *(int *)(param_8 + -4 + iVar2 * 4) != 0)))))) break;
      *(unsigned int *)(param_8 + -4 + iVar2 * 4) = 1;
      if (iVar1 < *param_6) {
        *param_6 = iVar1;
      }
      param_3 = param_3 + -1;
    }
    return;
}

// 0x5aadd0
void CTypedBulkView_5a74b0::Func_5aadd0() {
    int param_1 = (int)this;
    unsigned int uVar1;
    int *piVar2;
    int iVar3;

    iVar3 = 0;
    *(unsigned char *)(param_1 + 0x35) = *(unsigned char *)(param_1 + 0x34);
    *(unsigned char *)(param_1 + 0x34) = 0;
    if ('\0' < *(char *)(param_1 + 0xf)) {
      piVar2 = (int *)(param_1 + 0x10);
      while( true ) {
        uVar1 = ((CTypedBulkCall_5a8200*)(*piVar2))->Call();
        if ((char)uVar1 != '\0') break;
        iVar3 = iVar3 + 1;
        piVar2 = piVar2 + 1;
        if (*(char *)(param_1 + 0xf) <= iVar3) {
          return;
        }
      }
      *(unsigned char *)(param_1 + 0x34) = 1;
    }
    return;
}

// 0x5ad370
void CTypedBulkView_5a74b0::Func_5ad370(int param_2, int param_3, unsigned int param_4) {
    int param_1 = (int)this;
    if (param_2 == 0) {
      ((CTypedBulkCall_5a7330*)(param_1))->Call((unsigned char)(1), (float)((float)param_3 + (float)0.5), (float)((float)(int)(*(unsigned char *)(*(int *)(param_1 + 0x14) + 3) - 1) - (float)1.0), (int)(2), (unsigned int)(param_4));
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
      ((CTypedBulkCall_5a7330*)(param_1))->Call((unsigned char)(1), (float)((float)(int)(*(unsigned char *)(*(int *)(param_1 + 0x14) + 2) - 1) - (float)1.0), (float)((float)param_3 + (float)0.5), (int)(1), (unsigned int)(param_4));
    }
    return;
}

// 0x5ad470
void CTypedBulkView_5a74b0::Func_5ad470(int param_2, int param_3, unsigned int param_4) {
    int param_1 = (int)this;
    float fVar1;
    float fVar2;

    if (param_2 == 0) {
      fVar1 = (float)0.5;
      fVar2 = (float)(int)(*(unsigned char *)(*(int *)(param_1 + 0x14) + 3) - 1) - (float)1.0;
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
      fVar1 = (float)(int)(*(unsigned char *)(*(int *)(param_1 + 0x14) + 2) - 1) - (float)1.0;
      fVar2 = (float)0.5;
      ((CTypedBulkCall_5a7330*)(param_1))->Call((unsigned char)(1), (float)(fVar1), (float)((float)param_3 + fVar2), (int)(1), (unsigned int)(param_4));
      ((CTypedBulkCall_5a7330*)(param_1))->Call((unsigned char)(1), (float)(fVar1), (float)((float)param_3 + fVar2 + (float)1.0), (int)(1), (unsigned int)(param_4));
    }
    return;
}

// 0x5ae380
unsigned int CTypedBulkView_5a74b0::Func_5ae380(unsigned int param_2) {
    int param_1 = (int)this;
    int iVar1;
    int iVar2;
    int iVar3;
    int *piVar4;

    iVar1 = *(int *)(param_1 + 0x428c);
    do {
      if (iVar1 == 0) {
        return 0;
      }
      iVar3 = 0;
      piVar4 = (int *)(iVar1 + 0x10);
      do {
        if ((*piVar4 != 0) &&
           (iVar2 = ((CTypedBulkCall_5a6860*)(*piVar4))->Call((float *)((float *)param_2), (float)(0.0), (float)(0.0), (float)(0.0)), (char)iVar2 != '\0')) {
          return *(unsigned int *)(iVar1 + 0x10 + iVar3 * 4);
        }
        iVar3 = iVar3 + 1;
        piVar4 = piVar4 + 1;
      } while (iVar3 < 8);
      iVar1 = *(int *)(iVar1 + 4);
    } while( true );
}

// collects up to 8 2d effects matching the entity's first one; the second stack arg is unused
// model info: +0xd count of 2d effects; Get2dEffect is the 0x4cec80 method (declared in unit_4ce300.cpp)
struct CModelInfoSlot_4cea20 {
    char pad_0[0xd];
    unsigned char num2d;
    char* Get2dEffect(int i); // the 0x4cec80 method, defined in unit_4ce300.cpp
};
extern CModelInfoSlot_4cea20* g_modelInfo_b12818[]; // 0xb12818
struct CEntryFx_5ae3e0 { CEntity* entity; int count; char* fx[8]; int idx[8]; };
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
unsigned int CTypedBulkView_5a74b0::Func_5ae5d0(int param_2) {
    int param_1 = (int)this;
    int iVar1;
    float *pfVar2;
    int iVar3;
    int iVar4;
    int *piVar5;
    float fVar6;
    float fVar7;
    float fVar8;

    iVar4 = *(int *)(param_1 + 0x428c);
    if (iVar4 == 0) {
      return 0;
    }
    do {
      iVar1 = 0;
      if (0 < *(char *)(iVar4 + 0x36)) {
        piVar5 = (int *)(iVar4 + 0x38);
        do {
          if (*piVar5 == param_2) {
            iVar1 = 0;
            piVar5 = (int *)(iVar4 + 0x10);
            do {
              iVar3 = *piVar5;
              if (iVar3 != 0) {
                fVar8 = 0.0;
                fVar7 = 0.0;
                fVar6 = 0.0;
                pfVar2 = (float *)((CTypedBulkCall_404b30*)(param_2))->Call();
                iVar3 = ((CTypedBulkCall_5a6860*)(iVar3))->Call((float *)(pfVar2), (float)(fVar6), (float)(fVar7), (float)(fVar8));
                if ((char)iVar3 != '\0') {
                  return *(unsigned int *)(iVar4 + 0x10 + iVar1 * 4);
                }
              }
              iVar1 = iVar1 + 1;
              piVar5 = piVar5 + 1;
            } while (iVar1 < 8);
            return 0;
          }
          iVar1 = iVar1 + 1;
          piVar5 = piVar5 + 1;
        } while (iVar1 < *(char *)(iVar4 + 0x36));
      }
      iVar4 = *(int *)(iVar4 + 4);
    } while (iVar4 != 0);
    return 0;
}

// 0x5afb50
unsigned int CTypedBulkView_5a74b0::Func_5afb50(unsigned int param_2, int param_3, float param_4, int param_5) {
    int param_1 = (int)this;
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
void CTypedBulkView_5a74b0::Func_5afc30() {
    int param_1 = (int)this;
    int iVar1;
    int iVar2;
    float fVar3;
    int local_10;
    int local_c;
    int local_8;

    iVar2 = *(unsigned char *)(*(int *)(param_1 + 0x14) + 2) - 6;
    local_10 = iVar2 / 6;
    iVar1 = *(unsigned char *)(*(int *)(param_1 + 0x14) + 3) - 6;
    if (((0 < iVar2) && (0 < iVar1)) && (0 < local_10)) {
      local_8 = (iVar2 % 6) / 2 + 3;
      do {
        if (0 < iVar1 / 6) {
          fVar3 = (float)((iVar1 % 6) / 2 + 4);
          local_c = iVar1 / 6;
          do {
            iVar2 = (int)*(char *)(param_1 + 0x791);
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

class CMoreBulkCall_5a7080 {
public:
    void Call(float, float, float *); // 0x5a7080
};
extern double gMoreDraft_8a1dd0; // 0x8a1dd0
extern double gMoreDraft_8a1dd8; // 0x8a1dd8
extern double gMoreDraft_8a23f8; // 0x8a23f8
unsigned int MoreBulkCall_8225a0(unsigned int, unsigned int, unsigned int, unsigned int); // 0x8225a0

// Field offsets follow the original object layout.
class CMoreBulkView_5a74b0 {
public:
    void Func_5a7a40();
};

// 0x5a7a40
void CMoreBulkView_5a74b0::Func_5a7a40() {
    int param_1 = (int)this;
    char cVar1;
    unsigned char bVar2;
    unsigned char bVar3;
    float fVar4;
    int iVar5;
    int iVar6;
    char *pcVar7;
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
    iVar6 = *(int *)(param_1 + 0x14);
    if (-1 < *(char *)(iVar6 + 5)) {
      cVar1 = *(char *)(param_1 + 0x40c);
      local_8 = (float)(int)*(char *)(iVar6 + 5) - fVar4;
      if (cVar1 < '\x03') {
        *(unsigned short *)(param_1 + 0x512) = 0xffff;
        ((CMoreBulkCall_5a7080*)(param_1))->Call((float)(local_8), (float)(0.0), (float *)(&local_1c));
      }
      else {
        iVar5 = 0;
        if (cVar1 < '\x01') {
LAB_005a7ab2:
          *(unsigned short *)(param_1 + 0x512) = 0xff00;
        }
        else {
          pcVar7 = (char *)(param_1 + 0x410);
          do {
            if (local_8 < (float)(int)*pcVar7) break;
            iVar5 = iVar5 + 2;
            pcVar7 = pcVar7 + 0x20;
          } while (iVar5 < *(char *)(param_1 + 0x40c));
          if (iVar5 == 0) goto LAB_005a7ab2;
          if (iVar5 == cVar1) {
            *(char *)(param_1 + 0x512) = cVar1 + -2;
            *(unsigned char *)(param_1 + 0x513) = 0xff;
          }
          else {
            *(char *)(param_1 + 0x512) = (char)iVar5;
            *(char *)(param_1 + 0x513) = (char)iVar5 + -2;
          }
        }
        local_1c = (float)(int)-(unsigned int)*(unsigned char *)(iVar6 + 2) * fVar4 + local_8 + fVar4;
        local_18 = (float)(int)-(unsigned int)*(unsigned char *)(iVar6 + 3) * fVar4 +
                   ((float)(int)*(char *)(param_1 + 0x411) - (float)0.25) + fVar4;
        local_c = (float)-(unsigned int)*(unsigned char *)(iVar6 + 4);
        local_14 = fVar4 * (float)(int)local_c;
        MoreBulkCall_8225a0((unsigned int)(&local_1c), (unsigned int)(&local_1c), (unsigned int)(1), (unsigned int)(param_1 + 0x18));
      }
      iVar6 = *(int *)(param_1 + 0x14);
      *(float *)(param_1 + 0x514) = local_1c;
      *(float *)(param_1 + 0x518) = local_18;
      *(float *)(param_1 + 0x51c) = local_14;
      local_20 = (float)0.5;
      local_28 = local_8 + (float)(int)-(unsigned int)*(unsigned char *)(iVar6 + 2) * local_20 + local_20;
      local_24 = ((float)(int)-(unsigned int)*(unsigned char *)(iVar6 + 3) * local_20 - (float)0.25) +
                 local_20;
      local_c = (float)-(unsigned int)*(unsigned char *)(iVar6 + 4);
      local_20 = local_20 * (float)(int)local_c;
      MoreBulkCall_8225a0((unsigned int)(&local_28), (unsigned int)(&local_28), (unsigned int)(1), (unsigned int)(param_1 + 0x18));
      *(float *)(param_1 + 0x524) = local_28;
      *(float *)(param_1 + 0x528) = local_24;
      *(float *)(param_1 + 0x52c) = local_20;
      fVar4 = (float)0.5;
    }
    iVar6 = *(int *)(param_1 + 0x14);
    if (-1 < *(char *)(iVar6 + 6)) {
      local_8 = ((float)((int)*(char *)(iVar6 + 7) - (int)*(char *)(iVar6 + 6)) * fVar4 +
                (float)(int)*(char *)(iVar6 + 6)) - fVar4;
      if (*(char *)(param_1 + 0x40c) < '\x03') {
        *(unsigned short *)(param_1 + 0x532) = 0xffff;
        local_1c = (float)(int)-(unsigned int)*(unsigned char *)(iVar6 + 2) * fVar4 + (float)0.0;
        bVar2 = *(unsigned char *)(iVar6 + 3);
        bVar3 = *(unsigned char *)(iVar6 + 4);
      }
      else {
        if ((float)(int)*(char *)(param_1 + 0x411) <= local_8) {
          if (local_8 <= (float)(int)*(char *)(param_1 + 0x421)) {
            *(unsigned short *)(param_1 + 0x532) = 0x100;
          }
          else {
            *(unsigned short *)(param_1 + 0x532) = 0xff01;
          }
        }
        else {
          *(unsigned short *)(param_1 + 0x532) = 0xff00;
        }
        local_1c = (float)(int)-(unsigned int)*(unsigned char *)(iVar6 + 2) * fVar4 +
                   ((float)(int)*(char *)(param_1 + 0x410) - (float)0.25);
        bVar2 = *(unsigned char *)(iVar6 + 3);
        bVar3 = *(unsigned char *)(iVar6 + 4);
      }
      local_c = (float)-(unsigned int)bVar3;
      local_18 = (float)(int)-(unsigned int)bVar2 * fVar4 + local_8 + fVar4;
      local_1c = local_1c + fVar4;
      local_14 = fVar4 * (float)(int)local_c;
      MoreBulkCall_8225a0((unsigned int)(&local_1c), (unsigned int)(&local_1c), (unsigned int)(1), (unsigned int)(param_1 + 0x18));
      iVar6 = *(int *)(param_1 + 0x14);
      *(float *)(param_1 + 0x534) = local_1c;
      *(float *)(param_1 + 0x538) = local_18;
      *(float *)(param_1 + 0x53c) = local_14;
      local_20 = (float)0.5;
      local_28 = ((float)(int)-(unsigned int)*(unsigned char *)(iVar6 + 2) * local_20 - (float)0.25) +
                 local_20;
      local_24 = (float)(int)-(unsigned int)*(unsigned char *)(iVar6 + 3) * local_20 + local_8 + local_20;
      local_c = (float)-(unsigned int)*(unsigned char *)(iVar6 + 4);
      local_20 = local_20 * (float)(int)local_c;
      MoreBulkCall_8225a0((unsigned int)(&local_28), (unsigned int)(&local_28), (unsigned int)(1), (unsigned int)(param_1 + 0x18));
      *(float *)(param_1 + 0x544) = local_28;
      *(float *)(param_1 + 0x548) = local_24;
      *(float *)(param_1 + 0x54c) = local_20;
      fVar4 = (float)0.5;
    }
    iVar6 = *(int *)(param_1 + 0x14);
    if (*(char *)(iVar6 + 10) < '\0') goto LAB_005a7fe3;
    cVar1 = *(char *)(param_1 + 0x40c);
    local_8 = ((float)((int)*(char *)(iVar6 + 0xb) - (int)*(char *)(iVar6 + 10)) * fVar4 +
              (float)(int)*(char *)(iVar6 + 10)) - fVar4;
    if (cVar1 < '\x03') {
      *(unsigned short *)(param_1 + 0x552) = 0xffff;
      bVar2 = *(unsigned char *)(iVar6 + 2);
      local_c = (float)-(unsigned int)*(unsigned char *)(iVar6 + 3);
      local_18 = (float)(int)local_c * fVar4 + (float)(int)(*(unsigned char *)(iVar6 + 3) - 1);
      iVar6 = -(unsigned int)*(unsigned char *)(iVar6 + 4);
      local_10 = iVar6;
    }
    else {
      iVar5 = 1;
      if (cVar1 < '\x02') {
LAB_005a7e4f:
        if (iVar5 == cVar1) {
          *(char *)(param_1 + 0x552) = cVar1 + -1;
          *(unsigned char *)(param_1 + 0x553) = 0xff;
        }
        else {
          *(char *)(param_1 + 0x552) = (char)iVar5;
          *(char *)(param_1 + 0x553) = (char)iVar5 + -2;
        }
      }
      else {
        pcVar7 = (char *)(param_1 + 0x420);
        do {
          if (local_8 < (float)(int)*pcVar7) break;
          iVar5 = iVar5 + 2;
          pcVar7 = pcVar7 + 0x20;
        } while (iVar5 < *(char *)(param_1 + 0x40c));
        if (iVar5 != 0) goto LAB_005a7e4f;
        *(unsigned short *)(param_1 + 0x552) = 0xff01;
      }
      bVar2 = *(unsigned char *)(iVar6 + 2);
      local_18 = (float)(int)-(unsigned int)*(unsigned char *)(iVar6 + 3) * fVar4 +
                 (float)(int)*(char *)(param_1 + 0x421) + (float)0.25;
      iVar6 = -(unsigned int)*(unsigned char *)(iVar6 + 4);
      local_c = (float)iVar6;
    }
    local_18 = local_18 + fVar4;
    local_1c = (float)(int)-(unsigned int)bVar2 * fVar4 + local_8 + fVar4;
    local_14 = fVar4 * (float)iVar6;
    MoreBulkCall_8225a0((unsigned int)(&local_1c), (unsigned int)(&local_1c), (unsigned int)(1), (unsigned int)(param_1 + 0x18));
    iVar6 = *(int *)(param_1 + 0x14);
    *(float *)(param_1 + 0x554) = local_1c;
    *(float *)(param_1 + 0x558) = local_18;
    *(float *)(param_1 + 0x55c) = local_14;
    local_c = (float)(int)(*(unsigned char *)(iVar6 + 3) - 1) + (float)0.25;
    local_20 = (float)0.5;
    local_28 = local_8 + (float)(int)-(unsigned int)*(unsigned char *)(iVar6 + 2) * local_20 + local_20;
    local_24 = (float)(int)-(unsigned int)*(unsigned char *)(iVar6 + 3) * local_20 + local_c + local_20;
    local_10 = -(unsigned int)*(unsigned char *)(iVar6 + 4);
    local_20 = local_20 * (float)local_10;
    MoreBulkCall_8225a0((unsigned int)(&local_28), (unsigned int)(&local_28), (unsigned int)(1), (unsigned int)(param_1 + 0x18));
    *(float *)(param_1 + 0x564) = local_28;
    *(float *)(param_1 + 0x568) = local_24;
    *(float *)(param_1 + 0x56c) = local_20;
    fVar4 = (float)0.5;
LAB_005a7fe3:
    iVar6 = *(int *)(param_1 + 0x14);
    if (-1 < *(char *)(iVar6 + 8)) {
      local_c = (float)(int)*(char *)(iVar6 + 8);
      cVar1 = *(char *)(param_1 + 0x40c);
      local_8 = ((float)((int)*(char *)(iVar6 + 9) - (int)local_c) * fVar4 + (float)(int)local_c) -
                fVar4;
      if (cVar1 < '\x03') {
        *(unsigned short *)(param_1 + 0x572) = 0xffff;
        local_1c = (float)(int)-(unsigned int)*(unsigned char *)(iVar6 + 2) * fVar4 +
                   (float)(int)(*(unsigned char *)(iVar6 + 2) - 1);
        bVar2 = *(unsigned char *)(iVar6 + 3);
        bVar3 = *(unsigned char *)(iVar6 + 4);
      }
      else {
        iVar5 = (int)cVar1;
        if ((float)(int)*(char *)(param_1 + 0x3f1 + iVar5 * 0x10) <= local_8) {
          if (local_8 <= (float)(int)*(char *)(param_1 + 0x401 + iVar5 * 0x10)) {
            *(char *)(param_1 + 0x572) = cVar1 + -1;
            *(char *)(param_1 + 0x573) = cVar1 + -2;
          }
          else {
            *(char *)(param_1 + 0x572) = cVar1 + -1;
            *(unsigned char *)(param_1 + 0x573) = 0xff;
          }
        }
        else {
          *(char *)(param_1 + 0x572) = cVar1 + -2;
          *(unsigned char *)(param_1 + 0x573) = 0xff;
        }
        local_1c = (float)(int)-(unsigned int)*(unsigned char *)(iVar6 + 2) * fVar4 +
                   (float)(int)*(char *)(param_1 + (iVar5 + 0x3f) * 0x10) + (float)0.25;
        bVar2 = *(unsigned char *)(iVar6 + 3);
        bVar3 = *(unsigned char *)(iVar6 + 4);
      }
      local_10 = -(unsigned int)bVar3;
      local_18 = (float)(int)-(unsigned int)bVar2 * fVar4 + local_8 + fVar4;
      local_1c = local_1c + fVar4;
      local_14 = fVar4 * (float)local_10;
      MoreBulkCall_8225a0((unsigned int)(&local_1c), (unsigned int)(&local_1c), (unsigned int)(1), (unsigned int)(param_1 + 0x18));
      iVar6 = *(int *)(param_1 + 0x14);
      *(float *)(param_1 + 0x574) = local_1c;
      *(float *)(param_1 + 0x578) = local_18;
      *(float *)(param_1 + 0x57c) = local_14;
      local_20 = (float)0.5;
      local_28 = (float)(int)(*(unsigned char *)(iVar6 + 2) - 1) + (float)0.25 +
                 (float)(int)-(unsigned int)*(unsigned char *)(iVar6 + 2) * local_20 + local_20;
      local_24 = (float)(int)-(unsigned int)*(unsigned char *)(iVar6 + 3) * local_20 + local_8 + local_20;
      local_10 = -(unsigned int)*(unsigned char *)(iVar6 + 4);
      local_20 = local_20 * (float)local_10;
      MoreBulkCall_8225a0((unsigned int)(&local_28), (unsigned int)(&local_28), (unsigned int)(1), (unsigned int)(param_1 + 0x18));
      *(float *)(param_1 + 0x584) = local_28;
      *(float *)(param_1 + 0x588) = local_24;
      *(float *)(param_1 + 0x58c) = local_20;
      return;
    }
    return;
}

class CLayoutBulkCall_5aacd0 {
public:
    void Call(); // 0x5aacd0
};
class CLayoutBulkCall_5aae20 {
public:
    bool Call(unsigned int); // 0x5aae20
};

// Field offsets follow the original object layout.
class CLayoutBulkView_5a74b0 {
public:
    void Func_5aaf50();
};

// 0x5aaf50
void CLayoutBulkView_5a74b0::Func_5aaf50() {
    int param_1 = (int)this;
    int iVar1;
    unsigned int uVar2;
    int *piVar3;
    int *piVar4;

    piVar3 = (int *)(param_1 + 0x10);
    iVar1 = 0;
    piVar4 = piVar3;
    do {
      if ((*piVar4 != 0) && (**(char **)(*piVar4 + 0x14) == '\x02')) {
        *(unsigned char *)(param_1 + 0xe) = 0;
        ((CLayoutBulkCall_5aacd0*)(param_1))->Call();
        return;
      }
      iVar1 = iVar1 + 1;
      piVar4 = piVar4 + 1;
    } while (iVar1 < 8);
    iVar1 = 0;
    do {
      if ((*piVar3 != 0) && (**(char **)(*piVar3 + 0x14) == '\0')) goto LAB_005aafce;
      iVar1 = iVar1 + 1;
      piVar3 = piVar3 + 1;
    } while (iVar1 < 8);
    uVar2 = ((CLayoutBulkCall_5aae20*)(param_1))->Call((unsigned int)(6));
    if ((char)uVar2 == '\0') {
      uVar2 = ((CLayoutBulkCall_5aae20*)(param_1))->Call((unsigned int)(1));
      *(unsigned char *)(param_1 + 0xe) = (-((char)uVar2 != '\0') & 3U) - 1;
      ((CLayoutBulkCall_5aacd0*)(param_1))->Call();
      return;
    }
LAB_005aafce:
    *(unsigned char *)(param_1 + 0xe) = 1;
    ((CLayoutBulkCall_5aacd0*)(param_1))->Call();
    return;
}

class CBranchBulkCall_5a6ba0 {
public:
    void Call(int, int, int, int, int, char); // 0x5a6ba0
};
class CBranchBulkCall_5a7330 {
public:
    unsigned int Call(unsigned char, float, float, int, unsigned int); // 0x5a7330
};
extern const double g_8a1cf8; // 0x8a1cf8
void Func_40cc20(int a0); // 0x40cc20
void LoadAllRequestedModels(bool onlyPriority); // 0x40fc00
class CBranchBulkCall_5aa820 {
public:
    void Call(); // 0x5aa820
};
class CBranchBulkCall_5aa840 {
public:
    void Call(); // 0x5aa840
};
class CBranchBulkCall_5b02f0 {
public:
    void Call(); // 0x5b02f0
};
class CBranchBulkCall_5b04a0 {
public:
    void Call(); // 0x5b04a0
};
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
extern unsigned char gBranchDraft_c40eda; // 0xc40eda
extern unsigned int gBranchDraft_9433f8; // 0x9433f8
unsigned int BranchBulkCall_853e0c(); // 0x853e0c

// Field offsets follow the original object layout.
class CBranchBulkView_5a74b0 {
public:
    void Func_5ac560();
    void Func_5b0420(int param_2, int param_3, int param_4);
    void Func_5b0ad0(unsigned char param_2);
    void Func_5ac500(); // 0x5ac500
    void Func_5aaab0(); // 0x5aaab0
};

// 0x5ac560
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_5a74b0::Func_5ac560() {
    int param_1 = (int)this;
    char cVar1;

    if ((*(int *)(param_1 + 0x30) != 0) && (gBranchDraft_c40eda != '\0')) {
      cVar1 = *(char *)(param_1 + 0xe);
      if (cVar1 == '\0') {
        (gta_missing_at(0x5ac579, "unwritten call in bulk reconstruction"));
        *(unsigned char *)(param_1 + 0xb9) = 1;
        return;
      }
      if (cVar1 == '\x01') {
        ((CBranchBulkCall_5aa840*)(param_1))->Call();
        *(unsigned char *)(param_1 + 0xb9) = 1;
        return;
      }
      if (cVar1 == '\x02') {
        ((CBranchBulkCall_5aa820*)(param_1))->Call();
      }
      *(unsigned char *)(param_1 + 0xb9) = 1;
    }
    return;
}

// 0x5b0420
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_5a74b0::Func_5b0420(int param_2, int param_3, int param_4) {
    int param_1 = (int)this;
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
    int param_1 = (int)this;
    int iVar1;

    *(unsigned char *)(param_1 + 0x790) = param_2;
    iVar1 = (int)*(char *)(*(int *)(param_1 + 0x14) + 5);
    if ((5 < iVar1 + -1) || (5 < (int)((unsigned int)*(unsigned char *)(*(int *)(param_1 + 0x14) + 2) - iVar1))) {
      ((CBranchBulkCall_5a6ba0*)(param_1))->Call((int)(0), (int)(0), (int)(1), (int)(1), (int)(2), (char)('\0'));
      ((CBranchBulkCall_5a6ba0*)(param_1))->Call((int)(0), (int)(*(unsigned char *)(*(int *)(param_1 + 0x14) + 3) - 1), (int)(1), (int)(1), (int)(2), (char)('\0'));
      ((CBranchBulkCall_5a6ba0*)(param_1))->Call((int)(*(unsigned char *)(*(int *)(param_1 + 0x14) + 2) - 1), (int)(0), (int)(1), (int)(1), (int)(2), (char)('\0'));
      ((CBranchBulkCall_5a6ba0*)(param_1))->Call((int)(*(unsigned char *)(*(int *)(param_1 + 0x14) + 2) - 1), (int)(*(unsigned char *)(*(int *)(param_1 + 0x14) + 3) - 1), (int)(1), (int)(1), (int)(2), (char)('\0'));
      ((CBranchBulkCall_5b02f0*)(param_1))->Call();
      ((CBranchBulkCall_5b04a0*)(param_1))->Call();
      (gta_missing_at(0x5b0b6e, "unwritten call in bulk reconstruction"));
    }
    return;
}

// 0x5aa230
bool CUnk_5a74b0::Func_5aa230(int a0) {
    int i;
    int *p = field_10;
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

// 0x5aa820
void CBranchBulkCall_5aa820::Call() {
    Func_40cc20(2);
    LoadAllRequestedModels(false);
    *((char*)this + 0x36) = 0; // +0x36 byte, raw offset (no layout for this class yet)
}

int GetAnimBlockIndex(const char* name); // 0x4ddac0
void RemoveAnimBlockRef(int i);          // 0x4de160

// 0x5aad60
// sic: when +0xe is not 0, 1 or 2, the original passes an uninitialised stack slot.
void __fastcall Func_5aad60(int param_1) {
    if (*(char *)(param_1 + 0xba) != 0) {
        char cVar1 = *(char *)(param_1 + 0xe);
        int iVar2;
        if (cVar1 == 0) {
            iVar2 = GetAnimBlockIndex("int_house");
        } else if (cVar1 == 1) {
            iVar2 = GetAnimBlockIndex("int_shop");
        } else if (cVar1 == 2) {
            iVar2 = GetAnimBlockIndex("int_office");
        }
        RemoveAnimBlockRef(iVar2);
        *(char *)(param_1 + 0xba) = 0;
    }
}

// 0x5aae20
bool CLayoutBulkCall_5aae20::Call(unsigned int a) {
    int *p;
    int i;
    for (i = 0, p = (int *)((char *)this + 0x10); i < 8; i++, p++) {
        if (*p && *(unsigned char *)*(int *)(*p + 0x14) == a) {
            return true;
        }
    }
    return false;
}

struct CPedAlive_76 { bool Func_600030(); }; // 0x600030 (a ped's alive test)

// 0x5ac500
void CBranchBulkView_5a74b0::Func_5ac500() {
    int param_1 = (int)this;
    int *piVar;
    int i;
    char cVar1;

    if (*(int *)(param_1 + 0x30) != 0 && gBranchDraft_c40eda != '\0') {
        piVar = (int *)(param_1 + 0x78);
        for (i = 0x10; i != 0; i--) {
            if (*piVar) {
                if (((CPedAlive_76 *)*piVar)->Func_600030()) {
                    ((CBulkCallView_5a74b0 *)this)->Func_5aaa50(*piVar);
                }
                *piVar = 0;
            }
            piVar++;
        }
        cVar1 = *(char *)(param_1 + 0xe);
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
    int Func_5a6830(int e); // 0x5a6830
    unsigned char Func_5a95f0(int r, int corners); // 0x5a95f0
};
extern char gFurnitureMgr_c384f8[]; // 0xc384f8

// draft: CNode_5ae1b0 is the node; the flags at +0xb8/+0xb9 are read through this
// 0x5ac5b0
void CNode_5ae1b0::Func_5ac5b0() {
    unsigned char* p = (unsigned char*)this;
    ((CTypedBulkView_5a74b0*)this)->Func_5aadd0();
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
                int r = ((CRecView_5adff0*)*slot)->Func_5a6830((int)e);
                if (r != 0) {
                    return ((CRecView_5adff0*)*slot)->Func_5a95f0(r, (int)corners);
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
