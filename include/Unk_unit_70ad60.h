#pragma once
#include "DraftArg.h"
extern char gDraftObj_b125e4; // 0xb125e4 the object a draft call runs on
extern char gDraftObj_ca21e0; // 0xca21e0 the object a draft call runs on
extern char gDraftObj_cac938; // 0xcac938 the object a draft call runs on
extern char gDraftObj_cb9410; // 0xcb9410 the object a draft call runs on
extern char gDraftObj_cba5c8; // 0xcba5c8 the object a draft call runs on
// the objects draft calls run on (thiscall members of other classes, called by address)
struct CDraftObj_70ad60 {
    int DraftCall_70ad60_553ca0(void*, float, float, float);                                      // 0x553ca0 ret 0x10
    int DraftCall_70ad60_4bdb30(void*, void*, int);                                               // 0x4bdb30 ret 0xc
    unsigned char DraftCall_70ad60_4bb140(void*);                                                 // 0x4bb140 ret 0x4
    int DraftCall_70ad60_4b5070(void*, unsigned int, int, int, int, int, int);                    // 0x4b5070 ret 0x1c
    int DraftCall_70ad60_4b4bf0(void*, float, int, int, int);                                     // 0x4b4bf0 ret 0x14
    int DraftCall_70ad60_41dbf0(DArg);                                                            // 0x41dbf0 ret 0x4
    int DraftCall_70ad60_772e30(void*, void*, void*, void*, void*, void*, int, int);              // 0x772e30 ret 0x20
    int DraftCall_70ad60_76df20(int, int);                                                        // 0x76df20 ret 0x8
    int DraftCall_70ad60_711c40(float, float);                                                    // 0x711c40 ret 0x8
    int DraftCall_70ad60_6ad8f0(int);                                                             // 0x6ad8f0 ret 0x4
    short DraftCall_70ad60_4d1700(int);                                                           // 0x4d1700 ret 0x4
    int DraftCall_70ad60_4b91f0(void*, void*, int);                                               // 0x4b91f0 ret 0xc
    void DraftCall_70ad60_4b1a90(void*, void*, float, void*, float, float, float, int);           // 0x4b1a90 ret 0x20
    int DraftCall_70ad60_4b1200(const char*, void*, void*, int);                                  // 0x4b1200 ret 0x10
    void DraftCall_70ad60_71ed30(void*);                                                          // 0x71ed30 ret 0x4
    bool DraftCall_70ad60_70d270(unsigned int, int, void*);                                       // 0x70d270 ret 0xc
    bool DraftCall_70ad60_70b260(void*, int, void*);                                              // 0x70b260 ret 0xc
    unsigned char DraftCall_70ad60_6f7440(void* entity, float, CVector*, CVector*, unsigned int); // 0x6f7440 ret 0x14 (last: read as a byte)
    void DraftCall_70ad60_6f3640(CVector);                                                        // 0x6f3640 ret 0xc (a position by value)
    bool DraftCall_70ad60_5547c0(void*, void*, void*);                                            // 0x5547c0 ret 0xc
    int DraftCall_70ad60_4d11f0(void*);                                                           // 0x4d11f0 ret 0x4
    int DraftCall_70ad60_4b2990(float, float, float, float, float, float, float);                 // 0x4b2990 ret 0x1c
};
#include <math.h>
#include "Vector.h"
inline CVector DraftVec_70ad60(float x, float y, float z) {
    CVector v = {x, y, z};
    return v;
}

// virtual calls through a vtable slot are thiscall (callee pops); 0..3 = number of stack arguments
typedef int(__thiscall* DraftVfn0_70ad60)(void* self);
typedef int(__thiscall* DraftVfn1_70ad60)(void* self, int);
typedef int(__thiscall* DraftVfn2_70ad60)(void* self, int, int);
typedef char(__thiscall* DraftVfn3_70ad60)(void* self, void*, int, void*);
#define DRAFT_VCALL(T, obj, off) ((T) * (int*)(*(int*)(obj) + (off)))
inline unsigned int* draft_f2uip(float f) {
    union {
        float f;
        unsigned int* p;
    } u;
    u.f = f;
    return u.p;
}
inline int* draft_f2ip(float f) {
    union {
        float f;
        int* p;
    } u;
    u.f = f;
    return u.p;
}
inline float draft_p2f(void* p) {
    union {
        float f;
        void* p;
    } u;
    u.p = p;
    return u.f;
}
typedef void (*_func_void_void_ptr)(void*);
extern void _eh_vector_constructor_iterator_(...);
extern void _eh_vector_destructor_iterator_(...);
extern unsigned char** gDraft_70ad60_CEventVehicleDamageWeapon_vftable;
extern double __CIsqrt(...);

#ifndef DRAFT_70AD60_MACROS
#define DRAFT_70AD60_MACROS
#define CONCAT13(a, b) (((unsigned int)(unsigned char)(a) << 24) | ((unsigned int)(b) & 0x00ffffffu))
#define CONCAT22(a, b) (((unsigned int)(unsigned short)(a) << 16) | ((unsigned int)(unsigned short)(b)))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | ((unsigned int)(unsigned char)(b)))
#define CONCAT44(a, b) (((unsigned long long)(unsigned int)(a) << 32) | ((unsigned long long)(unsigned int)(b)))
#define SUB41(a, b) ((unsigned char)(((unsigned int)(a)) >> ((b) * 8)))
#define SUB42(a, b) ((unsigned short)(((unsigned int)(a)) >> ((b) * 8)))
#define ROUND(x) ((double)(int)((x) >= 0.0 ? (x) + 0.5 : (x) - 0.5))
#define ABS(x) fabs((double)(x))
#define NAN(x) ((x) != (x))
#endif

struct CDraft_70ad60 {
    unsigned int Func_715180(unsigned int* param_2, int param_3, float* param_4, float param_5, float param_6); // 0x715180
    unsigned int Func_71cfb0(int param_2);                                                                      // 0x71cfb0
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x36];
    unsigned char field_36; // +0x36
    char pad_37[0xd];
    float field_44; // +0x44
    float field_48; // +0x48
    float field_4c; // +0x4c
    char pad_50[0x3c];
    float field_8c; // +0x8c
    float field_90; // +0x90
    char pad_94[0x8];
    unsigned int field_9c; // +0x9c
    char pad_a0[0x4f0];
    int field_590; // +0x590
};

// real callees of the draft calls (definitions elsewhere; one declaration per line)
#include "World.h"
#include "Object.h"
#include "Camera.h"
#include "Vector2D.h"
#include "EventGroup.h"
#include "ColSphere.h"
#include "AEAudioEntity.h"
class CPad;
class CMatrix;
class CEntity;
class CVehicle;
class CPed;
class CLayoutBulkView_625f30 {
public:
    void Func_626b60(int);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x480];
    unsigned int* field_480; // +0x480
}; // 0x626b60 (unit_625f30.cpp; the player ped)
class CBox_40ffa0 {
public:
    void Set(const CVector&, const CVector&); // 0x40ffa0 (unit_40ff50.cpp)
};
class CBranchBulkView_49f47b {
public:
    void Func_4a50a0(float*, float*, int, float); // 0x4a50a0 (unit_49f47b.cpp)
};
class CUnk_70a21d {
public:
    bool Func_70a950(); // 0x70a950 (unit_70a21d.cpp)
};
class CUnk_4b02b2 {
public:
    void Func_4b03c0(); // 0x4b03c0 (unit_4b02b2.cpp)
};
CPad* GetPad(int);                                                                                             // 0x550530
void RequestModel_408b00(int, int);                                                                            // 0x408b00
CVector* DivideVector(CVector*, const CVector*, float);                                                        // 0x4102e0
void ColDataGetTrianglePlanes_4149b0(struct CColData_414*);                                                    // 0x4149b0
int ProcessColModels_417140(CMatrix*, char*, CMatrix*, char*, char*, char*, float*, bool);                     // 0x417140
void Func_4405a0(CPed*, int, char, int);                                                                       // 0x4405a0
void ReportCrime(int, CEntity*, CPed*);                                                                        // 0x541920
float LimitAngle(float);                                                                                       // 0x54ca40
float GetRadianAngleBetweenPoints_54cae0(float, float, float, float);                                          // 0x54cae0
char* FindPlayerVehicle_560da0(int, bool);                                                                     // 0x560da0
char* FindPlayerPed(int);                                                                                      // 0x560ee0
float Func_56f8c0();                                                                                           // 0x56f8c0
void IncrementStat_572cd0(unsigned short, float);                                                              // 0x572cd0
void ClearScanCodes();                                                                                         // 0x57c660
bool IsLineOfSightClear(CVector*, CVector*, bool, bool, bool, bool, bool, bool, bool);                         // 0x583820
bool ProcessLineOfSight(CVector*, CVector*, void*, CEntity**, bool, bool, bool, bool, bool, bool, bool, bool); // 0x584a90
CVector* CrossProduct(CVector*, const CVector*, const CVector*);                                               // 0x5b3220
CVector* Multiply3x3_MV(CVector*, CMatrix*, CVector*);                                                         // 0x5b3260
CVector* Multiply3x3_VM(CVector*, CVector*, CMatrix*);                                                         // 0x5b32c0
CVector* MultiplyMatrixWithVector(CVector*, CMatrix*, CVector*);                                               // 0x5b3320
void Func_5bc1d0(int, char);                                                                                   // 0x5bc1d0
CPed* AddPed(int, int, CVector*, bool);                                                                        // 0x6301e0
int Func_6758b0(CVehicle*, int);                                                                               // 0x6758b0
bool Func_676970(CPed*, CVehicle*, int, bool);                                                                 // 0x676970
void Func_775f30(int, CVector, unsigned char, unsigned char, unsigned char, unsigned char, float, char);       // 0x775f30
void Func_775fd0_534(int);                                                                                     // 0x775fd0
extern int DraftCall_70ad60_41cbe0(...);                                                                       // 0x41cbe0
extern int DraftCall_70ad60_444000(...);                                                                       // 0x444000
extern void DraftCall_70ad60_4b4c20();                                                                         // 0x4b4c20
extern int DraftCall_70ad60_4b92b0(...);                                                                       // 0x4b92b0
extern void* __cdecl DraftCall_70ad60_4cf420(void*, int);                                                      // 0x4cf420 GetFrameById
extern bool DraftCall_70ad60_54d750();                                                                         // 0x54d750
extern int DraftCall_70ad60_70d560(...);                                                                       // 0x70d560
extern int DraftCall_70ad60_70d5d0(...);                                                                       // 0x70d5d0
extern int DraftCall_70ad60_70d600(...);                                                                       // 0x70d600
extern int DraftCall_70ad60_70d640(...);                                                                       // 0x70d640
extern int DraftCall_70ad60_7668d0(...);                                                                       // 0x7668d0
extern int DraftCall_70ad60_772c40(DArg, DArg, DArg, DArg, DArg, DArg, DArg, char*, int, char*);               // 0x772c40
extern int DraftCall_70ad60_8255d0(...);                                                                       // 0x8255d0
extern int DraftCall_70ad60_825a10(...);                                                                       // 0x825a10
extern int DraftCall_70ad60_853e0c(...);                                                                       // 0x853e0c
extern int DraftCall_70ad60_853e30(...);                                                                       // 0x853e30
extern double DraftCall_70ad60_854350(...);                                                                    // 0x854350
extern double DraftCall_70ad60_8545b0(...);                                                                    // 0x8545b0
extern double DraftCall_70ad60_8547ea(...);                                                                    // 0x8547ea
extern double DraftCall_70ad60_854b20(...);                                                                    // 0x854b20
extern double DraftCall_70ad60_854db0(...);                                                                    // 0x854db0

extern float gDraft_70ad60_DAT_008a1d68;              // 0x8a1d68
extern unsigned int gDraft_70ad60_DAT_008b1f44;       // 0x8b1f44
extern unsigned short gDraft_70ad60_DAT_0093ffe4;     // 0x93ffe4
extern unsigned short gDraft_70ad60_DAT_0094a3f4;     // 0x94a3f4
extern short gDraft_70ad60_DAT_0094b3f0;              // 0x94b3f0
extern unsigned int gDraft_70ad60_DAT_0094ba30;       // 0x94ba30
extern unsigned int gDraft_70ad60_DAT_0094ba34;       // 0x94ba34
extern unsigned char gDraft_70ad60_DAT_0095c8b0;      // 0x95c8b0
extern unsigned int gDraft_70ad60_DAT_00b12818;       // 0xb12818
extern unsigned int gDraft_70ad60_DAT_00bfc44c;       // 0xbfc44c
extern unsigned int gDraft_70ad60_DAT_00bfc45c;       // 0xbfc45c
extern unsigned int gDraft_70ad60_DAT_00bffbe4;       // 0xbffbe4
extern int* gDraft_70ad60_DAT_00c018a8;               // 0xc018a8
extern int* gDraft_70ad60_DAT_00c018ac;               // 0xc018ac
extern unsigned int gDraft_70ad60_DAT_00c018b4;       // 0xc018b4
extern unsigned int gDraft_70ad60_DAT_00c09de8;       // 0xc09de8
extern unsigned int gDraft_70ad60_DAT_00c09dfc;       // 0xc09dfc
extern unsigned int gDraft_70ad60_DAT_00c0d064;       // 0xc0d064
extern unsigned int gDraft_70ad60_DAT_00c0f6d0;       // 0xc0f6d0
extern unsigned int gDraft_70ad60_DAT_00c0f6d2;       // 0xc0f6d2
extern unsigned int gDraft_70ad60_DAT_00c0f6d4;       // 0xc0f6d4
extern unsigned int gDraft_70ad60_DAT_00c0fc58;       // 0xc0fc58
extern unsigned int gDraft_70ad60_DAT_00c0fc5c;       // 0xc0fc5c
extern unsigned int gDraft_70ad60_DAT_00c0fc60;       // 0xc0fc60
extern unsigned int gDraft_70ad60_DAT_00c0fd40;       // 0xc0fd40
extern unsigned int gDraft_70ad60_DAT_00c0fd74;       // 0xc0fd74
extern unsigned char gDraft_70ad60_DAT_00c100bc;      // 0xc100bc
extern unsigned short gDraft_70ad60_DAT_00c100c0;     // 0xc100c0
extern unsigned int gDraft_70ad60_DAT_00c100d0;       // 0xc100d0
extern unsigned int gDraft_70ad60_DAT_00c10210;       // 0xc10210
extern unsigned int gDraft_70ad60_DAT_00c10218;       // 0xc10218
extern unsigned int gDraft_70ad60_DAT_00c103f0;       // 0xc103f0
extern unsigned int gDraft_70ad60_DAT_00c2c5f0;       // 0xc2c5f0
extern unsigned int gDraft_70ad60_DAT_00c2c5f4;       // 0xc2c5f4
extern unsigned int gDraft_70ad60_DAT_00c2c5f8;       // 0xc2c5f8
extern unsigned int gDraft_70ad60_DAT_00c2e008;       // 0xc2e008
extern unsigned int gDraft_70ad60_DAT_00c2e00c;       // 0xc2e00c
extern unsigned int gDraft_70ad60_DAT_00c2e010;       // 0xc2e010
extern unsigned int gDraft_70ad60_DAT_00c2e018;       // 0xc2e018
extern unsigned int gDraft_70ad60_DAT_00c2e01c;       // 0xc2e01c
extern unsigned int gDraft_70ad60_DAT_00c2e020;       // 0xc2e020
extern unsigned short gDraft_70ad60_DAT_00c41b10;     // 0xc41b10
extern unsigned int gDraft_70ad60_DAT_00cb9048;       // 0xcb9048
extern unsigned int gDraft_70ad60_DAT_00cb9228;       // 0xcb9228
extern unsigned int gDraft_70ad60_DAT_00cb92d8;       // 0xcb92d8
extern unsigned int gDraft_70ad60_DAT_00cb92e9;       // 0xcb92e9
extern unsigned int gDraft_70ad60_DAT_00cb92ec;       // 0xcb92ec
extern unsigned int gDraft_70ad60_DAT_00cb9324;       // 0xcb9324
extern unsigned int gDraft_70ad60_DAT_00cb93f8;       // 0xcb93f8
extern unsigned int gDraft_70ad60_DAT_00cb9428;       // 0xcb9428
extern float gDraft_70ad60_DAT_00d0d098;              // 0xd0d098
extern float gDraft_70ad60_DAT_00d0d09c;              // 0xd0d09c
extern float gDraft_70ad60_DAT_00d0d0a0;              // 0xd0d0a0
extern unsigned char* gDraft_70ad60_PTR_DAT_0094bbf8; // 0x94bbf8
extern double gDraft_70ad60__DAT_008a17c8;            // 0x8a17c8
extern double gDraft_70ad60__DAT_008a1bc8;            // 0x8a1bc8
extern double gDraft_70ad60__DAT_008a1bd0;            // 0x8a1bd0
extern double gDraft_70ad60__DAT_008a1c20;            // 0x8a1c20
extern double gDraft_70ad60__DAT_008a1cf0;            // 0x8a1cf0
extern double gDraft_70ad60__DAT_008a1cf8;            // 0x8a1cf8
extern double gDraft_70ad60__DAT_008a1d10;            // 0x8a1d10
extern double gDraft_70ad60__DAT_008a1d30;            // 0x8a1d30
extern double gDraft_70ad60__DAT_008a1d38;            // 0x8a1d38
extern float gDraft_70ad60__DAT_008a1d40;             // 0x8a1d40
extern float gDraft_70ad60__DAT_008a1d44;             // 0x8a1d44
extern double gDraft_70ad60__DAT_008a1d48;            // 0x8a1d48
extern double gDraft_70ad60__DAT_008a1d58;            // 0x8a1d58
extern double gDraft_70ad60__DAT_008a1d60;            // 0x8a1d60
extern double gDraft_70ad60__DAT_008a1d70;            // 0x8a1d70
extern double gDraft_70ad60__DAT_008a1db0;            // 0x8a1db0
extern double gDraft_70ad60__DAT_008a1dc0;            // 0x8a1dc0
extern float gDraft_70ad60__DAT_008a1dc8;             // 0x8a1dc8
extern float gDraft_70ad60__DAT_008a1dcc;             // 0x8a1dcc
extern double gDraft_70ad60__DAT_008a1dd0;            // 0x8a1dd0
extern double gDraft_70ad60__DAT_008a1dd8;            // 0x8a1dd8
extern double gDraft_70ad60__DAT_008a1de8;            // 0x8a1de8
extern double gDraft_70ad60__DAT_008a1df8;            // 0x8a1df8
extern double gDraft_70ad60__DAT_008a1e08;            // 0x8a1e08
extern float gDraft_70ad60__DAT_008a1e10;             // 0x8a1e10
extern double gDraft_70ad60__DAT_008a1e18;            // 0x8a1e18
extern float gDraft_70ad60__DAT_008a1e20;             // 0x8a1e20
extern double gDraft_70ad60__DAT_008a1e28;            // 0x8a1e28
extern double gDraft_70ad60__DAT_008a1eb8;            // 0x8a1eb8
extern double gDraft_70ad60__DAT_008a1ee0;            // 0x8a1ee0
extern double gDraft_70ad60__DAT_008a1ef0;            // 0x8a1ef0
extern float gDraft_70ad60__DAT_008a1ef8;             // 0x8a1ef8
extern float gDraft_70ad60__DAT_008a1efc;             // 0x8a1efc
extern double gDraft_70ad60__DAT_008a1f20;            // 0x8a1f20
extern double gDraft_70ad60__DAT_008a1f28;            // 0x8a1f28
extern float gDraft_70ad60__DAT_008a1f38;             // 0x8a1f38
extern float gDraft_70ad60__DAT_008a1f3c;             // 0x8a1f3c
extern double gDraft_70ad60__DAT_008a1f50;            // 0x8a1f50
extern double gDraft_70ad60__DAT_008a1f60;            // 0x8a1f60
extern double gDraft_70ad60__DAT_008a1f70;            // 0x8a1f70
extern float gDraft_70ad60__DAT_008a1f80;             // 0x8a1f80
extern float gDraft_70ad60__DAT_008a1f90;             // 0x8a1f90
extern double gDraft_70ad60__DAT_008a1fa8;            // 0x8a1fa8
extern double gDraft_70ad60__DAT_008a1fb0;            // 0x8a1fb0
extern double gDraft_70ad60__DAT_008a1fc0;            // 0x8a1fc0
extern float gDraft_70ad60__DAT_008a1fc8;             // 0x8a1fc8
extern float gDraft_70ad60__DAT_008a1fd4;             // 0x8a1fd4
extern double gDraft_70ad60__DAT_008a1fe8;            // 0x8a1fe8
extern double gDraft_70ad60__DAT_008a1ff8;            // 0x8a1ff8
extern float gDraft_70ad60__DAT_008a2000;             // 0x8a2000
extern float gDraft_70ad60__DAT_008a2004;             // 0x8a2004
extern double gDraft_70ad60__DAT_008a2220;            // 0x8a2220
extern double gDraft_70ad60__DAT_008a2228;            // 0x8a2228
extern float gDraft_70ad60__DAT_008a2230;             // 0x8a2230
extern double gDraft_70ad60__DAT_008a2238;            // 0x8a2238
extern float gDraft_70ad60__DAT_008a2240;             // 0x8a2240
extern double gDraft_70ad60__DAT_008a2248;            // 0x8a2248
extern float gDraft_70ad60__DAT_008a2290;             // 0x8a2290
extern double gDraft_70ad60__DAT_008a2298;            // 0x8a2298
extern double gDraft_70ad60__DAT_008a22b0;            // 0x8a22b0
extern double gDraft_70ad60__DAT_008a22f0;            // 0x8a22f0
extern double gDraft_70ad60__DAT_008a2300;            // 0x8a2300
extern double gDraft_70ad60__DAT_008a2310;            // 0x8a2310
extern float gDraft_70ad60__DAT_008a23c4;             // 0x8a23c4
extern double gDraft_70ad60__DAT_008a23c8;            // 0x8a23c8
extern double gDraft_70ad60__DAT_008a23f8;            // 0x8a23f8
extern float gDraft_70ad60__DAT_008a2400;             // 0x8a2400
extern float gDraft_70ad60__DAT_008a240c;             // 0x8a240c
extern double gDraft_70ad60__DAT_008a2428;            // 0x8a2428
extern double gDraft_70ad60__DAT_008a2430;            // 0x8a2430
extern float gDraft_70ad60__DAT_008a2444;             // 0x8a2444
extern double gDraft_70ad60__DAT_008a2448;            // 0x8a2448
extern double gDraft_70ad60__DAT_008a24b0;            // 0x8a24b0
extern float gDraft_70ad60__DAT_008a2550;             // 0x8a2550
extern float gDraft_70ad60__DAT_008a2564;             // 0x8a2564
extern double gDraft_70ad60__DAT_008a2570;            // 0x8a2570
extern double gDraft_70ad60__DAT_008a25a8;            // 0x8a25a8
extern double gDraft_70ad60__DAT_008a2a30;            // 0x8a2a30
extern double gDraft_70ad60__DAT_008a3050;            // 0x8a3050
extern double gDraft_70ad60__DAT_008a30c0;            // 0x8a30c0
extern float gDraft_70ad60__DAT_008a30e0;             // 0x8a30e0
extern double gDraft_70ad60__DAT_008a3188;            // 0x8a3188
extern double gDraft_70ad60__DAT_008a31b8;            // 0x8a31b8
extern double gDraft_70ad60__DAT_008a3248;            // 0x8a3248
extern double gDraft_70ad60__DAT_008a32b0;            // 0x8a32b0
extern double gDraft_70ad60__DAT_008a32d0;            // 0x8a32d0
extern double gDraft_70ad60__DAT_008a32e8;            // 0x8a32e8
extern double gDraft_70ad60__DAT_008a3520;            // 0x8a3520
extern float gDraft_70ad60__DAT_008a3610;             // 0x8a3610
extern double gDraft_70ad60__DAT_008a3618;            // 0x8a3618
extern float gDraft_70ad60__DAT_008a3628;             // 0x8a3628
extern float gDraft_70ad60__DAT_008a3834;             // 0x8a3834
extern float gDraft_70ad60__DAT_008a38d4;             // 0x8a38d4
extern double gDraft_70ad60__DAT_008a3940;            // 0x8a3940
extern float gDraft_70ad60__DAT_008a3c44;             // 0x8a3c44
extern float gDraft_70ad60__DAT_008a4050;             // 0x8a4050
extern float gDraft_70ad60__DAT_008a5624;             // 0x8a5624
extern double gDraft_70ad60__DAT_008a8cc8;            // 0x8a8cc8
extern double gDraft_70ad60__DAT_008ad5f0;            // 0x8ad5f0
extern double gDraft_70ad60__DAT_008adcd0;            // 0x8adcd0
extern double gDraft_70ad60__DAT_008add38;            // 0x8add38
extern float gDraft_70ad60__DAT_008add80;             // 0x8add80
extern double gDraft_70ad60__DAT_008add88;            // 0x8add88
extern double gDraft_70ad60__DAT_008ade08;            // 0x8ade08
extern double gDraft_70ad60__DAT_008ae520;            // 0x8ae520
extern double gDraft_70ad60__DAT_008ae628;            // 0x8ae628
extern float gDraft_70ad60__DAT_008aff1c;             // 0x8aff1c
extern double gDraft_70ad60__DAT_008b1420;            // 0x8b1420
extern double gDraft_70ad60__DAT_008b1508;            // 0x8b1508
extern double gDraft_70ad60__DAT_008b1b28;            // 0x8b1b28
extern float gDraft_70ad60__DAT_008b58b4;             // 0x8b58b4
extern double gDraft_70ad60__DAT_008b7578;            // 0x8b7578
extern float gDraft_70ad60__DAT_008b8970;             // 0x8b8970
extern float gDraft_70ad60__DAT_008b8974;             // 0x8b8974
extern float gDraft_70ad60__DAT_008b9044;             // 0x8b9044
extern float gDraft_70ad60__DAT_008bc5bc;             // 0x8bc5bc
extern double gDraft_70ad60__DAT_008bc8e8;            // 0x8bc8e8
extern float gDraft_70ad60__DAT_008bd72c;             // 0x8bd72c
extern float gDraft_70ad60__DAT_008bd758;             // 0x8bd758
extern float gDraft_70ad60__DAT_008bd75c;             // 0x8bd75c
extern float gDraft_70ad60__DAT_008bd798;             // 0x8bd798
extern float gDraft_70ad60__DAT_008bd79c;             // 0x8bd79c
extern float gDraft_70ad60__DAT_008bd7d8;             // 0x8bd7d8
extern float gDraft_70ad60__DAT_008bd804;             // 0x8bd804
extern double gDraft_70ad60__DAT_008bd808;            // 0x8bd808
extern double gDraft_70ad60__DAT_008bd938;            // 0x8bd938
extern double gDraft_70ad60__DAT_008bd940;            // 0x8bd940
extern double gDraft_70ad60__DAT_008bd948;            // 0x8bd948
extern double gDraft_70ad60__DAT_008bd950;            // 0x8bd950
extern double gDraft_70ad60__DAT_008bd958;            // 0x8bd958
extern double gDraft_70ad60__DAT_008bd960;            // 0x8bd960
extern double gDraft_70ad60__DAT_008bd968;            // 0x8bd968
extern float gDraft_70ad60__DAT_008bd9a4;             // 0x8bd9a4
extern float gDraft_70ad60__DAT_0094ba14;             // 0x94ba14
extern float gDraft_70ad60__DAT_0094ba18;             // 0x94ba18
extern float gDraft_70ad60__DAT_0094ba20;             // 0x94ba20
extern float gDraft_70ad60__DAT_0094ba24;             // 0x94ba24
extern float gDraft_70ad60__DAT_0094ba28;             // 0x94ba28
extern float gDraft_70ad60__DAT_0094ba2c;             // 0x94ba2c
extern float gDraft_70ad60__DAT_0094bbd0;             // 0x94bbd0
extern float gDraft_70ad60__DAT_0094bbd4;             // 0x94bbd4
extern float gDraft_70ad60__DAT_0094bbd8;             // 0x94bbd8
extern float gDraft_70ad60__DAT_00c0fd50;             // 0xc0fd50
extern float gDraft_70ad60__DAT_00cac9f4;             // 0xcac9f4
extern void* gDraft_70ad60__DAT_00cb9424;             // 0xcb9424
extern double gDraft_70ad60__DAT_00cb9428;            // 0xcb9428
extern void* gDraft_70ad60__DAT_00cb9430;             // 0xcb9430
extern float gDraft_70ad60__DAT_00d0d030;             // 0xd0d030
extern unsigned int gDraft_70ad60__PTR_008a53b8;      // 0x8a53b8
extern unsigned char gDraft_70ad60_LAB_0071e590;      // 0x71e590
extern unsigned char gDraft_70ad60_LAB_008989e0;      // 0x8989e0
extern unsigned char gDraft_70ad60_LAB_00898a00;      // 0x898a00
extern unsigned char gDraft_70ad60_LAB_00898a26;      // 0x898a26
extern unsigned char gDraft_70ad60_LAB_00898a38;      // 0x898a38
extern unsigned char gDraft_70ad60_LAB_00898a86;      // 0x898a86
extern unsigned char gDraft_70ad60_LAB_00898b14;      // 0x898b14
extern unsigned char gDraft_70ad60_LAB_00898b44;      // 0x898b44
extern unsigned char gDraft_70ad60_LAB_00898b5b;      // 0x898b5b
