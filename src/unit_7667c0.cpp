#include "Placeable.h"
#include "Vector.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "Unk_70a21d.h"

// Unit 0x7667c0-0x768cb0 (split from platform/unit_70a21d.cpp; start: low objmap boundary, behaviour agrees): atomic /
// clump helpers (flags, model ids, frame hierarchy ids).
int Func_825a70(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x825a70
int Func_780590(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x780590
int Func_7805c0(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x7805c0
extern int gPlugin_94d87c; // 0x94d87c
extern int gPlugin_94d880; // 0x94d880
extern int gPlugin_94d884; // 0x94d884

// ---- Callbacks of plugins 0x253f200 (two shorts: -1, 0), 0x253f202 (an int), 0x253f201 (a
// function pointer and 0xff).
// 0x7667c0
void* Func_7667c0(void* obj, int, int) {
    *(short*)((char*)obj + gPlugin_94d87c) = -1;
    *(short*)((char*)obj + gPlugin_94d87c + 2) = 0;
    return obj;
}

// 0x7667f0
void* Func_7667f0(void* dst, int src, int) {
    *(short*)((char*)dst + gPlugin_94d87c) = *(short*)((char*)src + gPlugin_94d87c);
    *(short*)((char*)dst + gPlugin_94d87c + 2) = *(short*)((char*)src + gPlugin_94d87c + 2);
    return dst;
}

// 0x766820
void* Func_766820(void* obj, int, int) { return obj; }

// 0x766830
void* Func_766830(void* obj, int, int) {
    *(int*)((char*)obj + gPlugin_94d880) = 0;
    return obj;
}

// 0x766850
void* Func_766850(void* dst, int src, int) {
    *(int*)((char*)dst + gPlugin_94d880) = *(int*)((char*)src + gPlugin_94d880);
    return dst;
}

// 0x766870
void* Func_766870(void* obj, int, int) { return obj; }

// 0x766880
void* Func_766880(void* dst, int src, int) {
    *(int*)((char*)dst + gPlugin_94d884) = *(int*)((char*)src + gPlugin_94d884);
    return dst;
}

// 0x7668a0
void* Func_7668a0(void* obj, int, int) { return obj; }

void Func_767130(); // 0x767130

extern float g_bfc538; // 0xbfc538: draw distance factor
extern float g_bfc53c; // 0xbfc53c
extern void* g_d14054;            // 0xd14054: current camera
extern char* g_d14058;            // 0xd14058: its frame's position
extern float g_d14030; // 0xd14030
extern float g_d14034; // 0xd14034
extern float g_d14038; // 0xd14038
extern float g_d1403c; // 0xd1403c
extern float g_d14040; // 0xd14040
extern float g_d14044; // 0xd14044
extern float g_d14048; // 0xd14048
extern float g_d1404c; // 0xd1404c
void AtomicDefaultRenderCB_766(); // 0x77d9b0 (RenderWare)
extern int gAtomicIdOffset_94d87c; // 0x94d87c: plugin offset of the model id in an atomic
// 0x7668b0
void SetAtomicModelId_7668b0(char* atomic, short id) {
    *(short*)(atomic + gAtomicIdOffset_94d87c) = id;
}

extern void* gModelInfos_766[]; // 0xb12818
// the atomic's model info (plugin 0x253f200 model index), 0 without one
// 0x7668f0
void* GetAtomicModelInfo_7668f0(char* atomic) {
    unsigned short id = *(unsigned short*)(atomic + gPlugin_94d87c);
    if (id == 0xffff)
        return 0;
    return gModelInfos_766[(short)id];
}


// sets atomic flags
// 0x766940
void SetAtomicFlag_766940(char* atomic, unsigned short flag) { *(unsigned short*)(gPlugin_94d87c + atomic + 2) |= flag; }

// clears atomic flags (atomic plugin 0x94d87c, short at +2)
// 0x7669c0
void* ClearAtomicFlagCB_7669c0(char* atomic, void* flag) {
    *(unsigned short*)(gPlugin_94d87c + atomic + 2) &= ~(unsigned short)(int)flag;
    return atomic;
}
void RpClumpForAllAtomics_766(void* clump, void* (*cb)(char*, void*), void* data); // 0x77e360
// 0x7669e0
void ClearClumpAtomicFlag_7669e0(void* clump, int flag) {
    RpClumpForAllAtomics_766(clump, ClearAtomicFlagCB_7669c0, (void*)flag);
}
// 0x766a00
unsigned GetAtomicFlags_766a00(char* atomic) { return *(unsigned short*)(gPlugin_94d87c + atomic + 2); }

// the visibility-plugin flags word of an atomic (after its model id)
// 0x766a20
void SetAtomicFlags_766a20(char* atomic, short flags) {
    *(short*)(atomic + gAtomicIdOffset_94d87c + 2) = flags;
}

// atomic render callback (+0x48), RW's default for 0
// 0x766fb0
void SetAtomicRenderCB_766fb0(char* atomic, void (*cb)()) {
    if (!cb)
        cb = AtomicDefaultRenderCB_766;
    *(void (**)())(atomic + 0x48) = cb;
    if (!cb)
        *(void (**)())(atomic + 0x48) = AtomicDefaultRenderCB_766;
}

// camera for the visibility checks and the squared LOD distances
// 0x766fe0
void Func_766fe0(void* cam) {
    float a = g_bfc538, b = g_bfc53c;
    g_d14054 = cam;
    g_d14058 = *(char**)((char*)cam + 4) + 0x40;
    g_d14034 = (float)((a * 20.0) * (a * 20.0));
    g_d14030 = (float)((a * 50.0) * (a * 50.0));
    g_d1404c = (float)((b * 45.0) * (b * 45.0));
    g_d14048 = (float)((b * 70.0) * (b * 70.0));
    float v = (float)((b * 150.0) * (b * 150.0));
    g_d14044 = v;
    g_d14040 = v;
    g_d1403c = (float)((a * 60.0) * (a * 60.0));
    g_d14038 = (float)((a * 70.0) * (a * 70.0));
}
// the hierarchy id of the atomic's frame
// 0x7671c0
int GetAtomicHierarchyId_7671c0(char* atomic) { return *(int*)(gPlugin_94d880 + *(char**)(atomic + 4)); }


// frame hierarchy id (frame plugin at 0x94d880)
// 0x7670f0
void SetFrameHierarchyId_7670f0(char* frame, int id) { *(int*)(gPlugin_94d880 + frame) = id; }
// 0x767110
int GetFrameHierarchyId_767110(char* frame) { return *(int*)(gPlugin_94d880 + frame); }
// the second int of plugin 0x253f201 (0xff after the ctor 0x767570)
// 0x767200
void SetClumpPluginInt_767200(char* obj, int v) { *(int*)(obj + gPlugin_94d884 + 4) = v; }
// 0x767220
int GetClumpPluginInt_767220(char* obj) { return *(int*)(obj + gPlugin_94d884 + 4); }

// 0x767570
void* Func_767570(void* obj, int, int) {
    *(void (**)())((char*)obj + gPlugin_94d884) = Func_767130;
    *(int*)((char*)obj + gPlugin_94d884 + 4) = 0xff;
    return obj;
}

// Plugins 0x253f200 (4 bytes), 0x253f202 (4), 0x253f201 (8); the second isn't checked.
// 0x7675a0
int Func_7675a0() {
    gPlugin_94d87c = Func_780590(4, 0x253f200, Func_7667c0, Func_766820, Func_7667f0);
    gPlugin_94d880 = Func_825a70(4, 0x253f202, Func_766830, Func_766870, Func_766850);
    gPlugin_94d884 = Func_7805c0(8, 0x253f201, Func_767570, Func_7668a0, Func_766880);
    return gPlugin_94d87c != -1 && gPlugin_94d884 != -1;
}

// Doubly linked list with sentinel nodes and a preallocated free list (names ours). Two instances:
// 12-byte data (0x768140, sorted by a float key: the sentinels' keys are set to 0 and 1e8) and
// 4-byte data (0x768240).
template <class T> struct CLinkNode_768140 {
    T                    data;
    CLinkNode_768140<T>* prev;
    CLinkNode_768140<T>* next;
};
template <class T> struct CLinkList_768140 {
    CLinkNode_768140<T>  usedHead, usedTail, freeHead, freeTail;
    CLinkNode_768140<T>* nodes;
    void Init(int n) {
        nodes = new CLinkNode_768140<T>[n];
        freeHead.next = &freeTail;
        freeTail.prev = &freeHead;
        usedHead.next = &usedTail;
        usedTail.prev = &usedHead;
        for (int i = n - 1; i >= 0; i--) {
            CLinkNode_768140<T>* p = &nodes[i];
            p->next = freeHead.next;
            freeHead.next->prev = p;
            p->prev = &freeHead;
            freeHead.next = p;
        }
    }
    // a free node with a copy of d, before the first used node whose key is not below d's; 0 if none free
    __declspec(noinline) CLinkNode_768140<T>* InsertSorted(T* d) {
        CLinkNode_768140<T>* n = usedHead.next;
        while (n != &usedTail && !(d->key <= n->data.key))
            n = n->next;
        CLinkNode_768140<T>* f = freeHead.next;
        if (f == &freeTail)
            return 0;
        f->data = *d;
        f->next->prev = f->prev;
        f->prev->next = f->next;
        n = n->prev;
        f->next = n->next;
        n->next->prev = f;
        f->prev = n;
        n->next = f;
        return f;
    }
    // every used node back onto the free list
    __declspec(noinline) void RemoveAll() {
        while (usedHead.next != &usedTail) {
            CLinkNode_768140<T>* n = usedHead.next;
            n->next->prev = n->prev;
            n->prev->next = n->next;
            n->next = freeHead.next;
            freeHead.next->prev = n;
            n->prev = &freeHead;
            freeHead.next = n;
        }
    }
};
struct CData12_768140 { int a, b; float key; };
struct CSortedList_d14068 { CLinkList_768140<CData12_768140> list; int pad; }; // 0x58 bytes
extern CSortedList_d14068 gSortedLists_d14068[5]; // 0xd14068
extern CLinkList_768140<int> gList_d1421c;         // 0xd1421c

struct CModelVirt_767 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual char GetModelType(); }; // +0x10
void VehicleRenderCB_767f30();   // 0x767f30
void VehicleRenderCB_7671b0();   // 0x7671b0
// the clump's model info (frame plugin); vehicles get their render callback (boats / planes etc.
// with vehicle type 6 / 8 the other one)
// 0x767fb0
void SetClumpModelInfo_767fb0(char* clump, CModelVirt_767* mi) {
    *(CModelVirt_767**)(gPlugin_94d880 + *(char**)(clump + 4)) = mi;
    if (mi->GetModelType() != 6)
        return;
    int vt = *(int*)((char*)mi + 0x3c);
    if (vt != 6 && vt != 8) {
        *(void (**)())(gPlugin_94d884 + clump) = VehicleRenderCB_767f30;
        return;
    }
    *(void (**)())(gPlugin_94d884 + clump) = VehicleRenderCB_7671b0;
}

// 0x768140 target: ?Init@?$CLinkList_768140@UCData12_768140@@@@QAEXH@Z
// 0x768240 target: ?Init@?$CLinkList_768140@H@@QAEXH@Z
// 0x7681c0 target: ?InsertSorted@?$CLinkList_768140@UCData12_768140@@@@QAEPAU?$CLinkNode_768140@UCData12_768140@@@@PAUCData12_768140@@@Z
// 0x7685a0 target: ?RemoveAll@?$CLinkList_768140@UCData12_768140@@@@QAEXXZ
template CLinkNode_768140<CData12_768140>* CLinkList_768140<CData12_768140>::InsertSorted(CData12_768140*);

// Five sorted lists (20, 20, 200, 100, 50 nodes) with key range 0..1e8, one plain list (100).
// 0x768300
void Func_768300() {
    static const int sizes[5] = {20, 20, 200, 100, 50};
    for (int i = 0; i < 5; i++) {
        gSortedLists_d14068[i].list.Init(sizes[i]);
        gSortedLists_d14068[i].list.usedHead.data.key = 0.0f;
        gSortedLists_d14068[i].list.usedTail.data.key = 100000000.0f;
    }
    gList_d1421c.Init(100);
}

// calls each entry's function (data.b) with its data.a and key, the largest key first, for sorted
// list 3 / 2 (the latter then 0x768500)
typedef void (*SortedCB_768)(int a, float key);
static inline void CallAllBackwards_768(CLinkList_768140<CData12_768140>& l) {
    for (CLinkNode_768140<CData12_768140>* n = l.usedTail.prev; n != &l.usedHead; n = n->prev)
        ((SortedCB_768)n->data.b)(n->data.a, n->data.key);
}
// 0x768040
void Func_768040() { CallAllBackwards_768(gSortedLists_d14068[3].list); }
void Func_768500(); // 0x768500
// 0x768560
void Func_768560() {
    CallAllBackwards_768(gSortedLists_d14068[2].list);
    Func_768500();
}

// empties sorted lists 2, 1, 3 and 4
// 0x768be0
void Func_768be0() {
    gSortedLists_d14068[2].list.RemoveAll();
    gSortedLists_d14068[1].list.RemoveAll();
    gSortedLists_d14068[3].list.RemoveAll();
    gSortedLists_d14068[4].list.RemoveAll();
}

extern short gSpecialModel_93ff7c; // 0x93ff7c
void Func_767260();                // 0x767260 the default entity render callback
// queues the entity (with the default render callback and its distance) on sorted list 4 if it
// is model 0x93ff7c, else list 3 (entity flag 0x100000) or 2; whether queued
// 0x768c10
bool AddToRenderList_768c10(char* e, float dist) {
    CData12_768140 d;
    d.a = (int)e;
    d.b = (int)Func_767260;
    d.key = dist;
    if (*(short*)(e + 0x22) == gSpecialModel_93ff7c) {
        CData12_768140 d4;
        d4.a = (int)e;
        d4.b = (int)Func_767260;
        d4.key = dist;
        if (gSortedLists_d14068[4].list.InsertSorted(&d4))
            return true;
    }
    if (*(unsigned*)(e + 0x1c) & 0x100000)
        return gSortedLists_d14068[3].list.InsertSorted(&d) != 0;
    return gSortedLists_d14068[2].list.InsertSorted(&d) != 0;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94d894; // 0x94d894
// 0x89cf30 target: ??__Eg_d14060@@YAXXZ
float g_d14060 = g_94d894 * 10.0; // 0xd14060
