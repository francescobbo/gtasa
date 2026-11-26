#include "Vector.h"
#include <windows.h>
#include "Placeable.h"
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

// 0x5ae460
void CUnk_5ae470::Func_5ae460(CListNode_4b0300* node) { m_list3ca0.AddToFront(node); }

// 0x5ae470
CUnk_5ae470::CUnk_5ae470() {
    m_rect.left = 1000000.0f;
    m_rect.top = 1000000.0f;
    m_rect.right = -1000000.0f;
    m_rect.bottom = -1000000.0f;
}

extern CPlaceable gCamera_5ae; // 0xbfc448 (the camera's placeable part)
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
            CVector* cam = gCamera_5ae.m_matrix ? &gCamera_5ae.m_matrix->pos : (CVector*)&gCamera_5ae.m_placement;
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
char* Func_560ee0(int player); // 0x560ee0
extern int g_c0fd74; // 0xc0fd74
// rebuilds the active nodes from up to 0x20 candidates (none while field_4750 is set); true when a
// record was handed out
// 0x5aef60
bool CUnk_5ae470::Func_5aef60() {
    CEntry_5ae9d0 e[0x20];
    if (field_4750)
        return false;
    int n = 0;
    bool added = false;
    char* ped = Func_560ee0(-1);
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
        field_4754 = g_c0fd74;
    }
    for (CNode_5ae1b0* node = (CNode_5ae1b0*)active->head; node; node = node->next)
        node->Func_5ac5b0();
    return added;
}
