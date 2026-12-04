#include "StaticObjects.h"
#include "Weapon.h"
#include "EntryExit.h"
#include "QuadTreeNode.h"
#include "Camera.h"
#include "Physical.h"
#include <math.h>
#include <string.h>
#include <stdio.h>
#include "Unk_4437ab.h"

struct CPtrList_443 {
    struct Node {
        char* item;
        Node* next;
    };
    Node* head;
    CPtrList_443() : head(0) {}
    ~CPtrList_443() { Flush(); }
    void Flush(); // 0x567ec0
};
struct CRect_443 {
    float left, top, right, bottom;
};
struct CVector2D_443 {
    float x, y;
};
struct CQuadTree_443 {
    void GetAllMatching(CRect_443* r, CPtrList_443* out);          // 0x5683c0
    void GetAllMatchingPoint(CVector2D_443* p, CPtrList_443* out); // 0x568440
};
extern CQuadTree_443* gEntryExitTree;                        // 0x9e22a8
extern int g_9e22a4;                                         // 0x9e22a4
extern char* gEntryExitActive_9e22ac;                        // 0x9e22ac (the entry exit being used)
extern char g_bd6f3e;                                        // 0xbd6f3e
extern char g_abaa48;                                        // 0xabaa48
extern char g_9e2212;                                        // 0x9e2212
extern char g_bfcdb8;                                        // 0xbfcdb8
extern int gCurrArea;                                        // 0xbffbe4
extern char* gCamMatrix;                                     // 0xbfc45c
extern CVector gCamPos;                                      // 0xbfc44c
extern float gCamFront_bfcdcc, gCamFrontY;                   // 0xbfcdcc, 0xbfcdd0
extern char gCamMat[], gCamMatrix2[];                        // 0xbfce94, 0xbfcedc
extern CCamera gCamera;                                      // 0xbfc448
char* GetPad(int i);                                         // 0x550530
int Func_444000();                                           // 0x444000
bool GetIsTimeInRange(unsigned char from, unsigned char to); // 0x53aff0
void PlaceMarkerCone(char* id, CVector* pos, float size, unsigned char r, unsigned char g, unsigned char b,
                     unsigned char a, unsigned short pulse, float pulseFrac, short rot, char e); // 0x753480
char* FindPlayerPed(int player);                                                                 // 0x560ee0
extern int* g_9e22b0;                                                                            // 0x9e22b0
extern int g_9e22a0;                                                                             // 0x9e22a0
void operator_delete_arr_443(void* p);                                                           // 0x8533b5
void operator_delete_443(void* p);                                                               // 0x8534bd
void Func_441cc0(char flag);                                                                     // 0x441cc0
void Func_441810();                                                                              // 0x441810

#include "Pool.h"
extern ObjectPool<CEntryExit>* gEntryExitPool_4437b0; // 0x9e22b0
// 0x4437b0
void ShutdownEntryExits_4437b0() {
    ObjectPool<CEntryExit>* pool = gEntryExitPool_4437b0;
    int i = pool->size;
    if (i != 0) {
        do {
            i--;
            if (!pool->flags[i].free) {
                CEntryExit* item = &pool->objects[i];
                if (item) {
                    ((CQuadTreeNode*)gEntryExitTree)->DeleteItem(item);
                    pool = gEntryExitPool_4437b0;
                }
            }
        } while (i != 0);
    }
    if (pool) {
        pool->Flush();
        operator delete(pool);
    }
    gEntryExitPool_4437b0 = 0;
    if (gEntryExitTree) {
        CQuadTreeNode* tree = (CQuadTreeNode*)gEntryExitTree;
        tree->~CQuadTreeNode();
        CQuadTreeNode::operator delete(tree);
    }
    g_9e22a0 = 0;
    gEntryExitTree = 0;
}

// 0x443870
void ShutdownEntryExitsLevel_443870() {
    int* pool = g_9e22b0;
    int i = pool[2];
    if (i != 0) {
        int off = i * 0x3c;
        do {
            i--;
            off -= 0x3c;
            if ((*(unsigned char*)(i + pool[1]) & 0x80) == 0) {
                char* entry = (char*)pool[0] + off;
                if (entry != 0) {
                    *(unsigned short*)(entry + 0x30) |= 0x4000;
                    if ((*(unsigned short*)(entry + 0x30) & 0x8000) != 0 && *(signed char*)(i + g_9e22b0[1]) >= 0) {
                        char* item = (char*)g_9e22b0[0] + off;
                        ((CQuadTreeNode*)gEntryExitTree)->DeleteItem(item);
                        int* p = g_9e22b0;
                        int idx = (item - (char*)p[0]) / 0x3c;
                        *(unsigned char*)(p[1] + idx) |= 0x80;
                        if (idx < p[3]) {
                            p[3] = idx;
                        }
                    }
                }
            }
            pool = g_9e22b0;
        } while (i != 0);
    }
    Func_441cc0(0);
    if (gEntryExitActive_9e22ac != 0) {
        Func_441810();
        g_9e22a4 = 0;
        gEntryExitActive_9e22ac = 0;
    }
    g_9e22a0 = 0;
    g_9e2212 = 0;
}

// entry exits: markers for the enabled ones (flag 0x4000) within 40 m in view ahead of the camera (time
// window, area), then the one the player stands in starts its transition; state 3 -> 4 when none
// 0x443960
void UpdateEntryExits_443960() {
    char busy = 0;
    if (g_bd6f3e || *(short*)(GetPad(0) + 0x10e) || Func_444000() || g_abaa48 == 1 || g_9e2212)
        busy = 1;
    if (!g_9e22a4) {
        CPtrList_443 list;
        CVector* cam = gCamMatrix ? (CVector*)(gCamMatrix + 0x30) : &gCamPos;
        float cx = cam->x + gCamFront_bfcdcc * 30.0;
        float cy = cam->y + gCamFrontY * 30.0;
        CRect_443 r;
        r.left = cx - 30.0;
        r.bottom = cy - 30.0;
        r.right = cx + 30.0;
        r.top = cy + 30.0;
        gEntryExitTree->GetAllMatching(&r, &list);
        for (CPtrList_443::Node* n = list.head; n; n = n->next) {
            char* e = n->item;
            if (!(*(unsigned short*)(e + 0x30) & 0x4000))
                continue;
            bool sameArea = (unsigned char)e[0x32] == gCurrArea;
            if (*(int*)(e + 0x38) ? !sameArea : sameArea)
                continue;
            CVector p;
            p.x = (*(float*)(e + 0x10) + *(float*)(e + 8)) * 0.5;
            p.y = (*(float*)(e + 0x14) + *(float*)(e + 0xc)) * 0.5;
            p.z = *(float*)(e + 0x18);
            if (!gCamera.IsSphereVisibleM(&p, 1.0f, gCamMat) && (!g_bfcdb8 || !gCamera.IsSphereVisibleM(&p, 1.0f, gCamMatrix2)))
                continue;
            if (busy || !GetIsTimeInRange(e[0x34], e[0x35]))
                continue;
            cam = gCamMatrix ? (CVector*)(gCamMatrix + 0x30) : &gCamPos;
            float dx = p.x - cam->x, dy = p.y - cam->y;
            float d = dx * dx + dy * dy + 0.0f * 0.0f;
            if (!(d < 1600.0))
                continue;
            p.z = (float)(p.z + 1.0);
            PlaceMarkerCone(e, &p, 2.0f, 0xff, 0xff, 0, 0xff, 0x400, 1.0f, 5, 0);
        }
    }
    CPed* player = (CPed*)(FindPlayerPed(-1));
    if (gEntryExitActive_9e22ac) {
        if (((CEntryExit*)gEntryExitActive_9e22ac)->TransitionFinished(((char*)player)))
            gEntryExitActive_9e22ac = 0;
        return;
    }
    CPtrList_443 list;
    CVector pos;
    if (*(unsigned*)(((char*)player) + 0x46c) & 0x100) {
        char* v = *(char**)(((char*)player) + 0x58c);
        pos = *(*(char**)(v + 0x14) ? (CVector*)(*(char**)(v + 0x14) + 0x30) : (CVector*)(v + 4));
    } else
        pos = *(*(char**)(((char*)player) + 0x14) ? (CVector*)(*(char**)(((char*)player) + 0x14) + 0x30) : (CVector*)(((char*)player) + 4));
    CVector2D_443 p2 = {pos.x, pos.y};
    gEntryExitTree->GetAllMatchingPoint(&p2, &list);
    bool inside = false;
    for (CPtrList_443::Node* n = list.head; n; n = n->next) {
        CEntryExit* e = (CEntryExit*)n->item;
        if (!e->IsInArea(&pos) || !((*(unsigned short*)&e->field_30) & 0x4000))
            continue;
        inside = true;
        if (!busy && e->TransitionStarted(((char*)player))) {
            gEntryExitActive_9e22ac = (char*)e;
            return;
        }
    }
    if (!inside)
        g_9e22a4 = g_9e22a4 == 3 ? 4 : 0;
}

// Unit 0x4437ab-0x443e60 (split from unit_44ac20.cpp; end: low objmap boundary).
// 0x443d40
int CUnk_4437ab::Func_443d40() {
    if (field_16 && !field_46) {
        return 1;
    }
    return 0;
}

// 0x443d90
void CPhysical::SetMoveSpeed(float x, float y, float z) {
    float v[3] = {x, y, z};
    memcpy(m_moveSpeed, v, sizeof v);
}

// 0x443dc0
void CUnk_4437ab::Func_443dc0(CUnk_4437ab* p0) {
    field_0 = p0->field_0;
    field_4 = p0->field_4;
    field_8 = p0->field_8;
    field_c = p0->field_c;
    field_10 = p0->field_10;
}

// 0x443e00
void CUnk_4437ab::Func_443e00(char a0) { field_14 = a0; }

// 0x443e10
int CUnk_4437ab_2::Func_443e10(int a0) { return field_0[a0]; }

// 0x443df0
CWeapon::~CWeapon() {} // the same dtor as ~CStatic_444ba0 (the weapon slot array g_9e2458)
