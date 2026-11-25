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
#include "List_4b0300.h"
// CVehicle placeholder views (this = vehicle); offsets from the code
struct CVehicle_70b {
    int Func_70b040();
    bool Func_70b0a0(char* modelInfo);
};
// a handling flag nibble (+0xcc bits 24-27 of the handling at +0x384) as 1..5, else 0
// 0x70b040
int CVehicle_70b::Func_70b040() {
    switch (*(unsigned*)(*(char**)((char*)this + 0x384) + 0xcc) & 0xf000000) {
    case 0:
        return 1;
    case 0x1000000:
        return 2;
    case 0x2000000:
        return 3;
    case 0x8000000:
        return 4;
    case 0x4000000:
        return 5;
    }
    return 0;
}

extern float gTimeStep_70b; // 0xc0fd50

struct CVehicleModelInfo_70b { char* Func_4d2c60(); void Func_4d2c70(const char* name); }; // 0x4d2c60, 0x4d2c70
char* CreatePlateTexture_70b(const char* text, char type); // 0x732c10
// the vehicle's plate texture (+0x588): a new one from the model's plate text (then cleared), else the
// model's dictionary texture referenced; false without a model dictionary (+0x24)
// 0x70b0a0
bool CVehicle_70b::Func_70b0a0(char* mi) {
    char* v = (char*)this;
    *(void**)(v + 0x588) = 0;
    if (*(void**)(mi + 0x24) == 0)
        return false;
    char* text = ((CVehicleModelInfo_70b*)mi)->Func_4d2c60();
    if (text) {
        *(char**)(v + 0x588) = CreatePlateTexture_70b(text, mi[0x31]);
        ((CVehicleModelInfo_70b*)mi)->Func_4d2c70(0);
        mi[0x31] = (char)0xff;
        return true;
    }
    char* t = **(char***)(mi + 0x24);
    (*(int*)(t + 0x54))++;
    *(char**)(v + 0x588) = t;
    return true;
}

void Func_631570_70b(char* veh, int a, int b, int c, int d, int e); // 0x631570 (creates a driver)
struct CVehicle_70bb {
    char* Func_70bab0(int a, int b, int c);
    bool Func_70bc60(char* ped);
    bool Func_70be30();
    float Func_70b200(int type, CVector* a, CVector* b, float c);
    void Func_70d210(unsigned char id);
};
// float by type: 1 -> -1.1, 3 -> 0, else -(a . b) / c
// 0x70b200
float CVehicle_70bb::Func_70b200(int type, CVector* a, CVector* b, float c) {
    switch (type) {
    case 1:
        return -1.1f;
    case 3:
        return 0.0f;
    }
    float d = a->y * b->y + a->x * b->x + a->z * b->z;
    return -d / c;
}

struct CVehicle_70b3 { void Func_70b320(); void Func_70c310(); void Func_70dcb0(); };
// counts the +0x4de timer down by the frame time (ms); at 0 calls vtable +0xa4 (+0x4e0, 0)
// 0x70b320
void CVehicle_70b3::Func_70b320() {
    char* v = (char*)this;
    unsigned short t = *(unsigned short*)(v + 0x4de);
    if (t == 0)
        return;
    unsigned d = (unsigned)(gTimeStep_70b * 16.66666603088379);
    if (t > d)
        *(unsigned short*)(v + 0x4de) = (unsigned short)(t - d);
    else
        *(unsigned short*)(v + 0x4de) = 0;
    if (*(unsigned short*)(v + 0x4de) == 0)
        (*(void (__thiscall**)(void*, int, int))(*(char**)v + 0xa4))(v, *(int*)(v + 0x4e0), 0);
}

// the driver (+0x460); without one and with +0x4a4 == 1, one created first
// 0x70bab0
char* CVehicle_70bb::Func_70bab0(int a, int b, int c) {
    char* v = (char*)this;
    if (*(char**)(v + 0x460))
        return *(char**)(v + 0x460);
    if (v[0x4a4] != 1)
        return 0;
    Func_631570_70b(v, 1, a, 0, b, c);
    return *(char**)(v + 0x460);
}

// whether ped is one of the 8 passengers (+0x464)
// 0x70bc60
bool CVehicle_70bb::Func_70bc60(char* ped) {
    if (ped)
        for (int i = 0; i < 8; i++)
            if (((char**)((char*)this + 0x464))[i] == ped)
                return true;
    return false;
}

// whether the matrix's up vector (+0x20) points down (z <= -0.9)
// 0x70be30
bool CVehicle_70bb::Func_70be30() {
    CVector up = *(CVector*)(*(char**)((char*)this + 0x14) + 0x20);
    return up.z <= -0.9;
}


// models 427 430 432 433 490 523 528 596-599 601 (0x70c4c0's jump table)
// counts the +0x45c timer (0xffff: none) down by the frame time; at 0 also clears +0x514
// 0x70c310
void CVehicle_70b3::Func_70c310() {
    char* v = (char*)this;
    unsigned short t = *(unsigned short*)(v + 0x45c);
    if (t == 0 || t == 0xffff)
        return;
    float d = (float)(gTimeStep_70b / 50.0 * 1000.0);
    if (t < (unsigned)d) {
        *(int*)(v + 0x514) = 0;
        *(unsigned short*)(v + 0x45c) = 0;
        return;
    }
    *(unsigned short*)(v + 0x45c) = t - (short)d;
}

struct CVehicleModel_70c { bool Func_70c4c0(); }; // placeholder view of CVehicle
// 0x70c4c0
bool CVehicleModel_70c::Func_70c4c0() {
    switch (*(short*)((char*)this + 0x22)) {
    case 427: case 430: case 432: case 433: case 490: case 523: case 528:
    case 596: case 597: case 598: case 599: case 601:
        return true;
    }
    return false;
}


// Unit 0x70ad60-0x71fe90 (split from platform/unit_70a21d.cpp; start: low objmap boundary): material / atomic alpha
// callbacks and more (mostly unwritten).
// 0x70cae0
char* SetMaterialAlphaCB_70cae0(char* mat, void* alpha) {
    mat[7] = (char)(int)alpha;
    return mat;
}
void RpGeometryForAllMaterials_70c(void* geo, char* (*cb)(char*, void*), void* data); // 0x780f80
// every material of the atomic to alpha (geometry flag 0x40: modulate material colour)
// 0x70caf0
void SetAtomicAlpha_70caf0(char* atomic, int alpha) {
    char* geo = *(char**)(atomic + 0x18);
    *(unsigned*)(geo + 8) |= 0x40;
    RpGeometryForAllMaterials_70c(geo, SetMaterialAlphaCB_70cae0, (void*)alpha);
}


int GetClumpAlpha_70c(void* clump);           // 0x767220
void SetClumpAlpha_70c(void* clump, int a);    // 0x767200
struct CVehicle_70cb { void Func_70cb20(); void Func_70cb80(); };
// fades the clump out by 8 (flag 4 at +0x42a) or in by 16
// 0x70cb20
void CVehicle_70cb::Func_70cb20() {
    char* v = (char*)this;
    int a = GetClumpAlpha_70c(*(void**)(v + 0x18));
    if (v[0x42a] & 4) {
        a -= 8;
        if (a < 0)
            a = 0;
    } else if (a < 255) {
        a += 16;
        if (a > 255)
            a = 255;
    }
    SetClumpAlpha_70c(*(void**)(v + 0x18), a);
}

// clears the +0x484 count once all 8 pointers at +0x464 are gone
// 0x70cb80
void CVehicle_70cb::Func_70cb80() {
    char* v = (char*)this;
    if (!(unsigned char)v[0x484])
        return;
    for (int i = 0; i < 8; i++)
        if (((void**)(v + 0x464))[i])
            return;
    v[0x484] = 0;
}

void* GetFrameById_70d(void* clump, int id);                             // 0x4cf420
void* RwFrameForAllObjects_70d(void* frame, void* (*cb)(void*, void*), void* data); // 0x825a10
void* Func_4d1e90_70d(void* obj, void* data);                            // 0x4d1e90
// the callback 0x4d1e90 (data 0x1000) on the objects of the clump frame with that id
// 0x70d210
void CVehicle_70bb::Func_70d210(unsigned char id) {
    void* f = GetFrameById_70d(*(void**)((char*)this + 0x18), id);
    if (f)
        RwFrameForAllObjects_70d(f, Func_4d1e90_70d, (void*)0x1000);
}


void* Func_7668f0_70d(void* atomic);           // 0x7668f0 the atomic's model info
void* RpClumpRemoveAtomic_70d(void* clump, void* atomic); // 0x77ecb0
int RpAtomicDestroy_70d(void* atomic);          // 0x77e5b0
struct CModelRef_70d { void RemoveRef(); };     // 0x4ceba0
void RpClumpForAllAtomics_70d(void* clump, void* (*cb)(void*, void*), void* data); // 0x77e360
// atomic callback: removes and destroys atomics that have a model info (dropping its reference)
// 0x70d680
void* Func_70d680(void* atomic, void*) {
    CModelRef_70d* mi = (CModelRef_70d*)Func_7668f0_70d(atomic);
    if (mi) {
        RpClumpRemoveAtomic_70d(*(void**)((char*)atomic + 0x3c), atomic);
        RpAtomicDestroy_70d(atomic);
        mi->RemoveRef();
    }
    return atomic;
}

// such atomics removed from the clump; the 15 shorts at +0x43a set to -1
// 0x70dcb0
void CVehicle_70b3::Func_70dcb0() {
    char* v = (char*)this;
    RpClumpForAllAtomics_70d(*(void**)(v + 0x18), Func_70d680, 0);
    for (int i = 0; i < 15; i++)
        ((short*)(v + 0x43a))[i] = -1;
}

// 0x98-byte vehicle sub-object (from its ctor; placeholder, layout by offset)
struct CVehicleSub_710090 { char d[0x98]; CVehicleSub_710090(); };
extern unsigned gTimeMs_710; // 0xc0fd74
#define AB(o) (*(unsigned char*)(d + (o)))
#define AS(o) (*(short*)(d + (o)))
#define AI(o) (*(int*)(d + (o)))
#define AF(o) (*(float*)(d + (o)))
// 0x710090
CVehicleSub_710090::CVehicleSub_710090() {
    AS(0) = -1;
    AS(4) = -1;
    AS(8) = -1;
    AI(0x14) = -1;
    AS(0x18) = -1;
    for (int i = 0; i < 8; i++)
        AS(0x68 + i * 4) = -1;
    AF(0x38) = 10.0f;
    AB(0x4b) &= 0xfc;
    AI(0xc) = 0;
    AI(0x10) = 1000;
    AI(0x25) = 0x101;
    AS(0x29) = 0;
    AB(0x2b) = 0;
    AB(0x40) = 10;
    AS(0x88) = 0;
    AI(0x8c) = 0;
    AF(0x44) = 1.0f;
    AB(0x4c) &= 0xfc;
    AI(0x1c) = gTimeMs_710;
    AI(0x20) = gTimeMs_710;
    AB(0x41) = 0;
    AI(0x30) = 0;
    AS(0x34) = 0;
    AS(0x49) = 0;
    AS(0x4d) = 0xa14;
    AB(0x4f) = 10;
    AS(0x94) = 0xff;
    AB(0x4b) &= 7;
    AF(0x3c) = 0.0f;
    AB(0x50) = (rand() & 7) + 2;
    AI(0x90) = 0;
}
#undef AB
#undef AS
#undef AI
#undef AF

extern void* gModelInfos_710[];   // 0xb12818
extern char g_bc5b34_710;         // 0xbc5b34
extern char g_bc5b35_710;         // 0xbc5b35
char Func_4d2ca0_710(int id);     // 0x4d2ca0
// model, plate texture, colours from 0xbc5b34/5, +0x488 from the model; flag 0x80 at +0x42c for models
// 441 464 465 501 564; +0x513 1 / 2 / 3 for 476 513 / 511 / 520 576
// 0x710b50
void CVehicle::SetModelIndex(int id) {
    CEntity::SetModelIndex(id);
    char* v = (char*)this;
    ((CVehicle_70b*)this)->Func_70b0a0((char*)gModelInfos_710[id]);
    v[0x438] = g_bc5b34_710;
    v[0x439] = g_bc5b35_710;
    v[0x488] = Func_4d2ca0_710(id);
    switch (m_modelIndex) {
    case 0x1b9: case 0x1d0: case 0x1d1: case 0x1f5: case 0x234:
        v[0x42c] |= 0x80;
        break;
    default:
        v[0x42c] &= 0x7f;
    }
    switch (m_modelIndex) {
    case 0x1dc: case 0x201:
        v[0x513] = 1;
        return;
    case 0x1ff:
        v[0x513] = 2;
        return;
    case 0x208: case 0x240:
        v[0x513] = 3;
    }
}


struct CVehicleModel_712 { bool Func_7124a0(); }; // placeholder view of CVehicle
// models 407 416 423 and those of 0x70c4c0 (427 430 433 490 523 528 596-599 601; not 432)
// 0x7124a0
bool CVehicleModel_712::Func_7124a0() {
    switch (*(short*)((char*)this + 0x22)) {
    case 407: case 416: case 423:
        return true;
    case 432:
        return false;
    case 427: case 430: case 433: case 490: case 523: case 528:
    case 596: case 597: case 598: case 599: case 601:
        return true;
    }
    return false;
}

struct CVehicleSlot_71c { char d[0xa18]; };
// Out-of-line ObjectPool<0xa18>::New (Pool.h) for the vehicle pool.
// 0x71cf20 target: ?New@?$ObjectPool@UCVehicleSlot_71c@@@@QAEPAUCVehicleSlot_71c@@XZ
template CVehicleSlot_71c* ObjectPool<CVehicleSlot_71c>::New();
extern ObjectPool<CVehicleSlot_71c>* gVehiclePool_71d; // 0xc018ac
// CVehicle's operator new: a vehicle pool slot
// 0x71d270
void* VehicleNew_71d270(unsigned size) { return gVehiclePool_71d->New(); }


// a list node (the {0, 0} pair 0x4b02c0) with a cleared +0x8; placeholder
struct CNode_71e570 : CPair_4b02c0 {
    CNode_71e570();
};

// CVehicle's operator delete: back into the vehicle pool
// 0x71d2e0
void VehicleDelete_71d2e0(void* p) { gVehiclePool_71d->Delete((CVehicleSlot_71c*)p); }
// 0x71e570
CNode_71e570::CNode_71e570() { field_8 = 0; }

// 128 entries of 0x34 (nodes first), a free list and a second list after them, and a count
// (object 0xcba5c8, initialised by the game init paths 0x54bbb8 / 0x5d789d)
struct CEntryPool_71e {
    bool Init();
    char entries[128][0x34];   // +0x0
    CList_4b0300 freeList;     // +0x1a00
    CList_4b0300 usedList;     // +0x1a0c
    int count;                 // +0x1a18
};
// every entry onto the free list
// 0x71e6d0
bool CEntryPool_71e::Init() {
    for (int i = 0; i < 128; i++)
        freeList.AddToFront((CListNode_4b0300*)entries[i]);
    count = 0;
    return true;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94b9c8; // 0x94b9c8
// 0x89c830 target: ??__Eg_cb9220@@YAXXZ
float g_cb9220 = g_94b9c8 * 10.0; // 0xcb9220
extern float g_94bb2c; // 0x94bb2c
// 0x89c850 target: ??__Eg_cb9320@@YAXXZ
float g_cb9320 = g_94bb2c * 10.0; // 0xcb9320

// global collision models (static initializers)
#include "ColModel_41a.h"
// 0x89c870 target: ??__EgColModel_cb9338@@YAXXZ
// 0x89de80 target: ??__FgColModel_cb9338@@YAXXZ
CColModel_41a gColModel_cb9338[4]; // 0xcb9338
// 0x89c8a0 target: ??__EgColModel_cb93f8@@YAXXZ
// 0x89dea0 target: ??__FgColModel_cb93f8@@YAXXZ
CColModel_41a gColModel_cb93f8; // 0xcb93f8
