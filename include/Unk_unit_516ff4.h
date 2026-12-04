#pragma once
#include "DraftArg.h"
static inline float DBitsF(unsigned int b) {
    union {
        unsigned int u;
        float f;
    } x;
    x.u = b;
    return x.f;
}
extern char gDraftObj_bfd4e0; // 0xbfd4e0 the object a draft call runs on
// the objects draft calls run on (thiscall members of other classes, called by address)
struct CDraftObj_516ff4 {
    void DraftCall_005600f0(void*);                                                                              // 0x5600f0 ret 0x4 (matrix)
    void DraftCall_00600510(void*, int, bool);                                                                   // 0x600510 ret 0xc (out vector, bone, update)
    void DraftCall_00518f70(void*, short, int, int);                                                             // 0x518f70 ret 0x10 (entity, mode, ...)
    void DraftCall_00524170(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*); // 0x524170 ret 0x30
    void DraftCall_0051a6c0(void*, void*, float, float, float, float);                                           // 0x51a6c0 ret 0x18 (the +0x18 slot is never read)
    void DraftCall_005b11d0(void*);                                                                              // 0x5b11d0 ret 0x4
    void DraftCall_00560070(void*);                                                                              // 0x560070 ret 0x4
    int DraftCall_0052adc0(DArg, DArg);                                                                          // 0x52adc0 ret 0x8
    short DraftCall_00551a80(void*);                                                                             // 0x551a80 ret 0x4 (entity)
    bool DraftCall_0070ff60(void*);                                                                              // 0x70ff60 ret 0x4
    void DraftCall_006d0050(float);                                                                              // 0x6d0050 ret 0x4
    int DraftCall_006ad8f0(int);                                                                                 // 0x6ad8f0 ret 0x4
    void DraftCall_005b1f00(float);                                                                              // 0x5b1f00 ret 0x4
    short DraftCall_00551b10(void*);                                                                             // 0x551b10 ret 0x4 (entity)
    int DraftCall_0053d850(int);                                                                                 // 0x53d850 ret 0x4 (index, shl 5)
    unsigned short DraftCall_0052a750(int);                                                                      // 0x52a750 ret 0x4
    unsigned short DraftCall_0052a2b0(int);                                                                      // 0x52a2b0 ret 0x4
    unsigned short DraftCall_00529e00(int);                                                                      // 0x529e00 ret 0x4
    int DraftCall_005298b0(int);                                                                                 // 0x5298b0 ret 0x4
    int DraftCall_00528f70(int);                                                                                 // 0x528f70 ret 0x4
    int DraftCall_00528820(int);                                                                                 // 0x528820 ret 0x4
    int DraftCall_00527df0(int);                                                                                 // 0x527df0 ret 0x4
    void DraftCall_0051a240(float);                                                                              // 0x51a240 ret 0x4
    int DraftCall_0041dae0(int);                                                                                 // 0x41dae0 ret 0x4
    void DraftCall_00770c00(void*);                                                                              // 0x770c00 ret 0x4
    void DraftCall_00648900(void*);                                                                              // 0x648900 ret 0x4
    int DraftCall_00641740(void*, void*, float, unsigned char, unsigned char, unsigned char);                    // 0x641740 ret 0x18
    int DraftCall_0061d390(bool);                                                                                // 0x61d390 ret 0x4
    unsigned char DraftCall_005bb6b0(int);                                                                       // 0x5bb6b0 ret 0x4
    int DraftCall_00520c10(void*);                                                                               // 0x520c10 ret 0x4
    unsigned char DraftCall_0051fca0(DArg, char);                                                                // 0x51fca0 ret 0x8
    int DraftCall_0051ee50(DArg, DArg, DArg, DArg);                                                              // 0x51ee50 ret 0x10
    void DraftCall_0051aaf0();                                                                                   // 0x51aaf0 plain ret, no arguments
    void DraftCall_0041aa80(float, void*, bool, bool, bool);                                                     // 0x41aa80 ret 0x14
    void DraftCall_0051a9c0();                                                                                   // 0x51a9c0 thiscall, no arguments
    float DraftCall_00523a00();                                                                                  // 0x523a00 thiscall on the camera (0xbfc448), x87 result
    short DraftCall_005509a0();                                                                                  // 0x5509a0 thiscall on the pad
    void DraftCall_00641820();                                                                                   // 0x641820 destructor of the 0x641740 stack object
    int DraftCall_00410120();                                                                                    // 0x410120 thiscall, no arguments CPlaceable::GetMatrix? position pointer (see Placeable.h)
    int DraftCall_0041cd20();                                                                                    // 0x41cd20 thiscall, no arguments GetWantedLevel
    float DraftCall_00444b40();                                                                                  // 0x444b40 thiscall, no arguments GetHeading
    void DraftCall_00449e50();                                                                                   // 0x449e50 thiscall, no arguments CEntity::UpdateRW
    void DraftCall_00516200();                                                                                   // 0x516200 thiscall, no arguments
    void DraftCall_00516290();                                                                                   // 0x516290 thiscall, no arguments CCam::Func_516290
    double DraftCall_00517410();                                                                                 // 0x517410 thiscall, no arguments CCamera::Func_517410
    void DraftCall_0051a180();                                                                                   // 0x51a180 thiscall, no arguments Func_51a180
    void DraftCall_00524900();                                                                                   // 0x524900 thiscall, no arguments
    void DraftCall_00542460();                                                                                   // 0x542460 thiscall, no arguments UpdateRwFrame
    void DraftCall_00542480();                                                                                   // 0x542480 thiscall, no arguments UpdateRpHAnim
    bool DraftCall_00544140();                                                                                   // 0x544140 thiscall, no arguments IsOnScreen
    int DraftCall_00545010();                                                                                    // 0x545010 thiscall, no arguments GetColModel
    void DraftCall_00560570();                                                                                   // 0x560570 thiscall, no arguments CPlaceable::AllocateStaticMatrix?
    void DraftCall_005b3380();                                                                                   // 0x5b3380 thiscall, no arguments CVector::Normalise
    bool DraftCall_005fb9a0();                                                                                   // 0x5fb9a0 thiscall, no arguments CPed::IsPlayer
    void DraftCall_005fbad0();                                                                                   // 0x5fbad0 thiscall, no arguments CPed::PositionOnAttachedEntity
    unsigned char DraftCall_00602970();                                                                          // 0x602970 thiscall, no arguments GetCurrentWeaponSkill
    int DraftCall_0061d2d0();                                                                                    // 0x61d2d0 thiscall, no arguments
    int DraftCall_0061d310();                                                                                    // 0x61d310 thiscall, no arguments
    int DraftCall_0061d410();                                                                                    // 0x61d410 thiscall, no arguments
    int DraftCall_0061d4b0();                                                                                    // 0x61d4b0 thiscall, no arguments
    void DraftCall_006e5920();                                                                                   // 0x6e5920 thiscall, no arguments CBike::CalculateLeanMatrix
    int DraftCall_0070b040();                                                                                    // 0x70b040 thiscall, no arguments
    bool DraftCall_0070be30();                                                                                   // 0x70be30 thiscall, no arguments
    bool DraftCall_0076dcb0();                                                                                   // 0x76dcb0 thiscall, no arguments CWeapon::Func_76dcb0
};
// real callees of the draft calls (definitions elsewhere; one declaration per line)
void* FindPlayerVehicle_560da0(int, bool);                                                                     // 0x560da0
float* FindPlayerCoors_560ce0(float*, int);                                                                    // 0x560ce0
CVector* FindPlayerSpeed(int);                                                                                 // 0x560d60
char* Func_560df0_41e(int);                                                                                    // 0x560df0
char* FindPlayerPed(int);                                                                                      // 0x560ee0
bool IsLineOfSightClear(CVector*, CVector*, bool, bool, bool, bool, bool, bool, bool);                         // 0x583820
bool ProcessLineOfSight(CVector*, CVector*, void*, CEntity**, bool, bool, bool, bool, bool, bool, bool, bool); // 0x584a90
float GroundZ(float, float, float, bool*, CEntity**);                                                          // 0x582a50
float FindCeilingZFor3DCoord_582ad0(float, float, float, bool*);                                               // 0x582ad0
bool GetWaterLevelNoWaves_722bc0(float, float, float, float*, float*, float*);                                 // 0x722bc0
bool GetWaterLevel(float, float, float, float*, bool, CVector*);                                               // 0x725b30
int Func_515f90(int);                                                                                          // 0x515f90
void SetHelpMessage(const char*, char, bool, bool);                                                            // 0x594cb0
void FindObjectsInRange_57dc80(CVector*, float, bool, short*, short, CEntity**, bool, bool, bool, bool, bool); // 0x57dc80
void* GetAnimHierarchyFromSkinClump(void*);                                                                    // 0x761890
int PedNodeToBoneTag_4dfa10(int);                                                                              // 0x4dfa10
unsigned Func_41cbe0();                                                                                        // 0x41cbe0
FILE* FileOpenWrite(const char*);                                                                              // 0x5488b0
int FileClose(FILE*);                                                                                          // 0x548970
// Auto-generated draft declarations for src/unit_516ff4.cpp
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef int(__cdecl* GhidraCodeFn)(...);
template <typename T>
inline float* _to_fptr(T x) { return (float*)(intptr_t)x; }
inline float* _to_fptr(float x) {
    union {
        float f;
        float* p;
    } u;
    u.f = x;
    return u.p;
}
inline float* _to_fptr(double x) {
    union {
        float f;
        float* p;
    } u;
    u.f = (float)x;
    return u.p;
}
template <typename T>
inline float _to_flt(T x) { return (float)x; }
inline float _to_flt(float* x) {
    union {
        float f;
        float* p;
    } u;
    u.p = x;
    return u.f;
}
inline unsigned int CONCAT13(unsigned char a, unsigned int b) { return ((unsigned int)a << 24) | (b & 0x00ffffffu); }
inline unsigned int CONCAT22(unsigned short a, unsigned short b) { return ((unsigned int)a << 16) | (unsigned int)b; }
inline unsigned int CONCAT31(unsigned int a, unsigned char b) { return (a << 8) | (unsigned int)b; }
inline unsigned __int64 CONCAT44(unsigned int a, unsigned int b) { return ((unsigned __int64)a << 32) | (unsigned __int64)b; }
inline double ABS(double x) { return fabs(x); }
#undef NAN // macOS math.h defines it as a macro
inline bool NAN(double x) { return x != x; }
inline double __CIsqrt(double x = 0.0) { return sqrt(x); }
inline double __CIcos(double x = 0.0) { return cos(x); }
inline double __CIsin(double x = 0.0) { return sin(x); }
inline double __CIatan2(double y = 0.0, double x = 0.0) { return atan2(y, x); }
inline double __CIatan(double x = 0.0) { return atan(x); }
inline double __CIacos(double x = 0.0) { return acos(x); }
inline double __CIasin(double x = 0.0) { return asin(x); }
inline double __CIpow(double x = 0.0, double y = 0.0) { return pow(x, y); }
inline double __CIfmod(double x = 0.0, double y = 0.0) { return fmod(x, y); }
#define _sprintf sprintf

extern unsigned char LAB_0088938b;
extern void* PTR_LAB_005405f0; // 0x5405f0

struct CVecArg_51ff {
    float x, y, z;
}; // a CVector by value (ret 0xc)
inline CVecArg_51ff MakeVecArg_51ff(float x, float y, float z) {
    CVecArg_51ff v = {x, y, z};
    return v;
}
class CUnk_unit_516ff4 {
public:
    // thiscall members (callers set ecx = this; the bodies don't read it)
    unsigned int Draft_522d20(int param_1, int param_2, float* param_3, float* param_4);                                                                                                                        // 0x522d20
    unsigned int Draft_522f90(unsigned int param_1, int param_2, float* param_3, float* param_4);                                                                                                               // 0x522f90
    unsigned int Draft_523100(unsigned int param_1, unsigned int param_2, float* param_3, float* param_4);                                                                                                      // 0x523100
    /* WARNING: Globals starting with '_' overlap smaller symbols at the same address */ void Draft_51b130(float param_2, float param_3, float param_4);                                                        // 0x51b130
    void Draft_51b4e0(int param_1, unsigned int* param_2);                                                                                                                                                      // 0x51b4e0 (thiscall, ecx unused)
    void Draft_540360(int param_1, unsigned int param_2);                                                                                                                                                       // 0x540360
    /* WARNING: Globals starting with '_' overlap smaller symbols at the same address */ unsigned int Draft_521880(float param_2, float param_3, float param_4, float param_5, float* param_6, float* param_7); // 0x521880
    unsigned short Draft_5247d0(int param_2);                                                                                                                                                                   // 0x5247d0
    /* WARNING: Globals starting with '_' overlap smaller symbols at the same address */ double Draft_524aa0(float* param_2, float* param_3);                                                                   // 0x524aa0
    /* WARNING: Globals starting with '_' overlap smaller symbols at the same address */ void Draft_524cf0(float param_2);                                                                                      // 0x524cf0
    /* WARNING: Globals starting with '_' overlap smaller symbols at the same address */ bool Draft_525760();                                                                                                   // 0x525760
    /* WARNING: Globals starting with '_' overlap smaller symbols at the same address */ void Draft_52aa20();                                                                                                   // 0x52aa20
    /* WARNING: Globals starting with '_' overlap smaller symbols at the same address */ bool Draft_52bac0(unsigned int param_2);                                                                               // 0x52bac0
    void Draft_540520(int param_2, unsigned int param_3);                                                                                                                                                       // 0x540520
    bool Draft_541d20(unsigned int param_2);                                                                                                                                                                    // 0x541d20
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x24];
    float field_24; // +0x24
    char pad_28[0x4];
    float field_2c; // +0x2c
    char pad_30[0x20];
    int field_50; // +0x50
    int field_54; // +0x54
    char pad_58[0x20];
    unsigned char field_78; // +0x78
    char pad_79[0x13];
    float field_8c; // +0x8c
    char pad_90[0x8];
    int field_98; // +0x98
};

// External globals referenced by drafted functions
extern float gDraft_DAT_008a1d68;           // 0x8a1d68
extern unsigned char gDraft_DAT_00914117;   // 0x914117
extern unsigned char gDraft_DAT_0091411c;   // 0x91411c
extern unsigned char gDraft_DAT_0091411e;   // 0x91411e
extern unsigned int gDraft_DAT_009146a8;    // 0x9146a8
extern signed char gDraft_DAT_0093ea11;     // 0x93ea11
extern signed char gDraft_DAT_0093ea13;     // 0x93ea13
extern unsigned int gDraft_DAT_0093ea14;    // 0x93ea14
extern unsigned char gDraft_DAT_0093eb11;   // 0x93eb11
extern unsigned int gDraft_DAT_0093eb14;    // 0x93eb14
extern unsigned int gDraft_DAT_0093ebbc;    // 0x93ebbc
extern unsigned int gDraft_DAT_0093ebc0;    // 0x93ebc0
extern unsigned int gDraft_DAT_0093ec84;    // 0x93ec84
extern unsigned int gDraft_DAT_0093ee58;    // 0x93ee58
extern unsigned int gDraft_DAT_0093eeac;    // 0x93eeac
extern unsigned int gDraft_DAT_0093eed8;    // 0x93eed8
extern unsigned int gDraft_DAT_0093eedc;    // 0x93eedc
extern unsigned int gDraft_DAT_0093eef4;    // 0x93eef4
extern unsigned int gDraft_DAT_0093eef8;    // 0x93eef8
extern unsigned int gDraft_DAT_0093ef18;    // 0x93ef18
extern unsigned int gDraft_DAT_0093ef34;    // 0x93ef34
extern unsigned int gDraft_DAT_0093f218;    // 0x93f218
extern unsigned int gDraft_DAT_0093f21c;    // 0x93f21c
extern unsigned int gDraft_DAT_0093f220;    // 0x93f220
extern unsigned int gDraft_DAT_0093f224;    // 0x93f224
extern unsigned int gDraft_DAT_0093f228;    // 0x93f228
extern unsigned int gDraft_DAT_0093f22c;    // 0x93f22c
extern unsigned int gDraft_DAT_0093f230;    // 0x93f230
extern unsigned int gDraft_DAT_0093f23c;    // 0x93f23c
extern unsigned int gDraft_DAT_0093f240;    // 0x93f240
extern unsigned int gDraft_DAT_0093f244;    // 0x93f244
extern unsigned int gDraft_DAT_0093f248;    // 0x93f248
extern unsigned int gDraft_DAT_0093f26c;    // 0x93f26c
extern unsigned int gDraft_DAT_0093f384;    // 0x93f384
extern unsigned int gDraft_DAT_0093f388;    // 0x93f388
extern unsigned int gDraft_DAT_0093f38c;    // 0x93f38c
extern unsigned int gDraft_DAT_0093f46c;    // 0x93f46c
extern unsigned int gDraft_DAT_0093f4a0;    // 0x93f4a0
extern unsigned int gDraft_DAT_0093f4bc;    // 0x93f4bc
extern unsigned int gDraft_DAT_0093f4c0;    // 0x93f4c0
extern unsigned int gDraft_DAT_0093f4dc;    // 0x93f4dc
extern unsigned int gDraft_DAT_0093f4e0;    // 0x93f4e0
extern unsigned int gDraft_DAT_0093f508;    // 0x93f508
extern unsigned int gDraft_DAT_0093f528;    // 0x93f528
extern char gDraft_DAT_0093f53c;            // 0x93f53c
extern unsigned int gDraft_DAT_0093f578;    // 0x93f578
extern unsigned int gDraft_DAT_0093f584;    // 0x93f584
extern char gDraft_DAT_0093f5ac;            // 0x93f5ac
extern int gDraft_DAT_0093f634;             // 0x93f634
extern int gDraft_DAT_0093f638;             // 0x93f638
extern int gDraft_DAT_0093f63c;             // 0x93f63c
extern int gDraft_DAT_0093f640;             // 0x93f640
extern int gDraft_DAT_0093f644;             // 0x93f644
extern unsigned int gDraft_DAT_009e2368;    // 0x9e2368
extern unsigned int gDraft_DAT_009e236c;    // 0x9e236c
extern unsigned int gDraft_DAT_00b12818;    // 0xb12818
extern unsigned char gDraft_DAT_00bfc060;   // 0xbfc060
extern char gDraft_DAT_00bfc062;            // 0xbfc062
extern char gDraft_DAT_00bfc063;            // 0xbfc063
extern unsigned int gDraft_DAT_00bfc068;    // 0xbfc068
extern unsigned char gDraft_DAT_00bfc070;   // 0xbfc070
extern char gDraft_DAT_00bfc072;            // 0xbfc072
extern float gDraft_DAT_00bfc074;           // 0xbfc074
extern unsigned int gDraft_DAT_00bfc078;    // 0xbfc078
extern unsigned int gDraft_DAT_00bfc080;    // 0xbfc080
extern unsigned int gDraft_DAT_00bfc08c;    // 0xbfc08c
extern unsigned int gDraft_DAT_00bfc090;    // 0xbfc090
extern char gDraft_DAT_00bfc099;            // 0xbfc099
extern char gDraft_DAT_00bfc0a4;            // 0xbfc0a4
extern char gDraft_DAT_00bfc0a5;            // 0xbfc0a5
extern char gDraft_DAT_00bfc0a6;            // 0xbfc0a6
extern unsigned int gDraft_DAT_00bfc0a7;    // 0xbfc0a7
extern unsigned int gDraft_DAT_00bfc0aa;    // 0xbfc0aa
extern unsigned int gDraft_DAT_00bfc0ab;    // 0xbfc0ab
extern unsigned int gDraft_DAT_00bfc0ac;    // 0xbfc0ac
extern unsigned int gDraft_DAT_00bfc0fc;    // 0xbfc0fc
extern unsigned int gDraft_DAT_00bfc438;    // 0xbfc438
extern unsigned int gDraft_DAT_00bfc43c;    // 0xbfc43c
extern unsigned int gDraft_DAT_00bfc440;    // 0xbfc440
extern unsigned int gDraft_DAT_00bfc444;    // 0xbfc444
extern char gDraft_DAT_00bfc448;            // 0xbfc448 (address only: the camera object)
extern char gDraft_DAT_00bfc462;            // 0xbfc462
extern char gDraft_DAT_00bfc463;            // 0xbfc463
extern char gDraft_DAT_00bfc474;            // 0xbfc474
extern unsigned int gDraft_DAT_00bfc475;    // 0xbfc475
extern unsigned char gDraft_DAT_00bfc479;   // 0xbfc479
extern char gDraft_DAT_00bfc47f;            // 0xbfc47f
extern unsigned char gDraft_DAT_00bfc486;   // 0xbfc486
extern char gDraft_DAT_00bfc487;            // 0xbfc487
extern char gDraft_DAT_00bfc499;            // 0xbfc499
extern char gDraft_DAT_00bfc4a0;            // 0xbfc4a0
extern unsigned char gDraft_DAT_00bfc4a1;   // 0xbfc4a1
extern unsigned int gDraft_DAT_00bfc4d8;    // 0xbfc4d8
extern unsigned int gDraft_DAT_00bfc510;    // 0xbfc510
extern unsigned int gDraft_DAT_00bfc5c8;    // 0xbfc5c8
extern unsigned int gDraft_DAT_00bfc74c;    // 0xbfc74c
extern unsigned int gDraft_DAT_00bfc750;    // 0xbfc750
extern unsigned int gDraft_DAT_00bfc754;    // 0xbfc754
extern unsigned int gDraft_DAT_00bfc758;    // 0xbfc758
extern unsigned int gDraft_DAT_00bfc75c;    // 0xbfc75c
extern unsigned int gDraft_DAT_00bfc760;    // 0xbfc760
extern unsigned int gDraft_DAT_00bfcd80;    // 0xbfcd80
extern unsigned int gDraft_DAT_00bfcd8c;    // 0xbfcd8c
extern unsigned int gDraft_DAT_00bfcda0;    // 0xbfcda0
extern unsigned int gDraft_DAT_00bfcda4;    // 0xbfcda4
extern unsigned int gDraft_DAT_00bfd078;    // 0xbfd078
extern unsigned int gDraft_DAT_00bfd090;    // 0xbfd090
extern unsigned int gDraft_DAT_00bfd094;    // 0xbfd094
extern unsigned int gDraft_DAT_00bfd208;    // 0xbfd208
extern unsigned int gDraft_DAT_00bfd20c;    // 0xbfd20c
extern unsigned int gDraft_DAT_00bfd210;    // 0xbfd210
extern unsigned int gDraft_DAT_00bfd238;    // 0xbfd238
extern unsigned int gDraft_DAT_00bfd354;    // 0xbfd354
extern char gDraft_DAT_00bfd36c;            // 0xbfd36c
extern unsigned int gDraft_DAT_00bfd378;    // 0xbfd378
extern unsigned int gDraft_DAT_00bfd394;    // 0xbfd394
extern char gDraft_DAT_00bfd398;            // 0xbfd398
extern unsigned int gDraft_DAT_00bfd3e0;    // 0xbfd3e0
extern unsigned int gDraft_DAT_00bfd3e4;    // 0xbfd3e4
extern unsigned int gDraft_DAT_00bfd3e8;    // 0xbfd3e8
extern unsigned int gDraft_DAT_00bfd3ec;    // 0xbfd3ec
extern unsigned int gDraft_DAT_00bfd3f0;    // 0xbfd3f0
extern unsigned int gDraft_DAT_00bfd3f4;    // 0xbfd3f4
extern unsigned int gDraft_DAT_00bfd3f8;    // 0xbfd3f8
extern unsigned int gDraft_DAT_00bfd3fc;    // 0xbfd3fc
extern unsigned int gDraft_DAT_00bfd400;    // 0xbfd400
extern unsigned int gDraft_DAT_00bfd404;    // 0xbfd404
extern unsigned int gDraft_DAT_00bfd408;    // 0xbfd408
extern unsigned int gDraft_DAT_00bfd40c;    // 0xbfd40c
extern unsigned int gDraft_DAT_00bfd410;    // 0xbfd410
extern unsigned int gDraft_DAT_00bfd414;    // 0xbfd414
extern char gDraft_DAT_00bfd41c;            // 0xbfd41c
extern unsigned int gDraft_DAT_00bfd420;    // 0xbfd420
extern unsigned int gDraft_DAT_00bfd424;    // 0xbfd424
extern unsigned int gDraft_DAT_00bfd428;    // 0xbfd428
extern unsigned int gDraft_DAT_00bfd430;    // 0xbfd430
extern unsigned int gDraft_DAT_00bfd43c;    // 0xbfd43c
extern unsigned int gDraft_DAT_00bfd44c;    // 0xbfd44c
extern unsigned int gDraft_DAT_00bfd488;    // 0xbfd488
extern unsigned int gDraft_DAT_00bfd498;    // 0xbfd498
extern unsigned int gDraft_DAT_00bfd49c;    // 0xbfd49c
extern unsigned int gDraft_DAT_00bfd4a0;    // 0xbfd4a0
extern unsigned int gDraft_DAT_00bfd4a4;    // 0xbfd4a4
extern unsigned int gDraft_DAT_00bfd4a8;    // 0xbfd4a8
extern char gDraft_DAT_00bffc16;            // 0xbffc16
extern char gDraft_DAT_00c007b8;            // 0xc007b8
extern char gDraft_DAT_00c007b9;            // 0xc007b9
extern char gDraft_DAT_00c007ba;            // 0xc007ba
extern char gDraft_DAT_00c007bb;            // 0xc007bb
extern char gDraft_DAT_00c007bc;            // 0xc007bc
extern char gDraft_DAT_00c007bd;            // 0xc007bd
extern char gDraft_DAT_00c007be;            // 0xc007be
extern float gDraft_DAT_00c007c0;           // 0xc007c0
extern float gDraft_DAT_00c007c4;           // 0xc007c4
extern float gDraft_DAT_00c007c8;           // 0xc007c8
extern char gDraft_DAT_00c007cc;            // 0xc007cc
extern char gDraft_DAT_00c007cd;            // 0xc007cd
extern char gDraft_DAT_00c007ce;            // 0xc007ce
extern char gDraft_DAT_00c007cf;            // 0xc007cf
extern char gDraft_DAT_00c007d0;            // 0xc007d0
extern char gDraft_DAT_00c007d1;            // 0xc007d1
extern char gDraft_DAT_00c007d2;            // 0xc007d2
extern unsigned int gDraft_DAT_00c018ac;    // 0xc018ac
extern unsigned int gDraft_DAT_00c0fd40;    // 0xc0fd40
extern unsigned int gDraft_DAT_00c0fd74;    // 0xc0fd74
extern unsigned int gDraft_DAT_00c100b0;    // 0xc100b0
extern unsigned char gDraft_DAT_00c100bc;   // 0xc100bc
extern unsigned int gDraft_DAT_00c100d0;    // 0xc100d0
extern unsigned int gDraft_DAT_00c10260;    // 0xc10260
extern unsigned int gDraft_DAT_00c2e598;    // 0xc2e598
extern unsigned int gDraft_DAT_00c2e59c;    // 0xc2e59c
extern unsigned int gDraft_DAT_00c2e5a0;    // 0xc2e5a0
extern char gDraft_DAT_00c33994;            // 0xc33994
extern char gDraft_DAT_00c3552a;            // 0xc3552a
extern char gDraft_DAT_00c35ee8;            // 0xc35ee8
extern unsigned int gDraft_DAT_00ca3da8;    // 0xca3da8
extern unsigned char gDraft_DAT_00ccef37;   // 0xccef37
extern unsigned int gDraft_DAT_00cdb304;    // 0xcdb304
extern unsigned int gDraft_DAT_00d1627c;    // 0xd1627c
extern unsigned char gDraft_DAT_00d1628e;   // 0xd1628e
extern unsigned int gDraft_DAT_00d1dc98;    // 0xd1dc98
extern unsigned int gDraft_DAT_00d1dc9c;    // 0xd1dc9c
extern double gDraft__DAT_008a17c8;         // 0x8a17c8
extern float gDraft__DAT_008a1bc4;          // 0x8a1bc4
extern double gDraft__DAT_008a1bd0;         // 0x8a1bd0
extern double gDraft__DAT_008a1cf0;         // 0x8a1cf0
extern double gDraft__DAT_008a1cf8;         // 0x8a1cf8
extern double gDraft__DAT_008a1d10;         // 0x8a1d10
extern double gDraft__DAT_008a1d30;         // 0x8a1d30
extern double gDraft__DAT_008a1d38;         // 0x8a1d38
extern float gDraft__DAT_008a1d40;          // 0x8a1d40
extern float gDraft__DAT_008a1d44;          // 0x8a1d44
extern double gDraft__DAT_008a1d48;         // 0x8a1d48
extern double gDraft__DAT_008a1d50;         // 0x8a1d50
extern double gDraft__DAT_008a1d58;         // 0x8a1d58
extern double gDraft__DAT_008a1d60;         // 0x8a1d60
extern double gDraft__DAT_008a1db0;         // 0x8a1db0
extern double gDraft__DAT_008a1dc0;         // 0x8a1dc0
extern float gDraft__DAT_008a1dc8;          // 0x8a1dc8
extern double gDraft__DAT_008a1dd0;         // 0x8a1dd0
extern double gDraft__DAT_008a1dd8;         // 0x8a1dd8
extern double gDraft__DAT_008a1de8;         // 0x8a1de8
extern double gDraft__DAT_008a1df8;         // 0x8a1df8
extern double gDraft__DAT_008a1e08;         // 0x8a1e08
extern float gDraft__DAT_008a1e10;          // 0x8a1e10
extern double gDraft__DAT_008a1e18;         // 0x8a1e18
extern float gDraft__DAT_008a1e20;          // 0x8a1e20
extern double gDraft__DAT_008a1e28;         // 0x8a1e28
extern double gDraft__DAT_008a1e70;         // 0x8a1e70
extern double gDraft__DAT_008a1ee0;         // 0x8a1ee0
extern double gDraft__DAT_008a1ef0;         // 0x8a1ef0
extern float gDraft__DAT_008a1ef8;          // 0x8a1ef8
extern float gDraft__DAT_008a1efc;          // 0x8a1efc
extern double gDraft__DAT_008a1f20;         // 0x8a1f20
extern double gDraft__DAT_008a1f28;         // 0x8a1f28
extern float gDraft__DAT_008a1f30;          // 0x8a1f30
extern float gDraft__DAT_008a1f38;          // 0x8a1f38
extern float gDraft__DAT_008a1f3c;          // 0x8a1f3c
extern double gDraft__DAT_008a1f50;         // 0x8a1f50
extern float gDraft__DAT_008a1f58;          // 0x8a1f58
extern double gDraft__DAT_008a1f60;         // 0x8a1f60
extern double gDraft__DAT_008a1f70;         // 0x8a1f70
extern float gDraft__DAT_008a1f7c;          // 0x8a1f7c
extern double gDraft__DAT_008a1f88;         // 0x8a1f88
extern float gDraft__DAT_008a1f90;          // 0x8a1f90
extern float gDraft__DAT_008a1fa0;          // 0x8a1fa0
extern double gDraft__DAT_008a1fa8;         // 0x8a1fa8
extern double gDraft__DAT_008a1fb0;         // 0x8a1fb0
extern double gDraft__DAT_008a1fb8;         // 0x8a1fb8
extern double gDraft__DAT_008a1fc0;         // 0x8a1fc0
extern float gDraft__DAT_008a1fc8;          // 0x8a1fc8
extern double gDraft__DAT_008a1fe8;         // 0x8a1fe8
extern float gDraft__DAT_008a1ff0;          // 0x8a1ff0
extern float gDraft__DAT_008a2014;          // 0x8a2014
extern double gDraft__DAT_008a2220;         // 0x8a2220
extern double gDraft__DAT_008a2228;         // 0x8a2228
extern float gDraft__DAT_008a2230;          // 0x8a2230
extern double gDraft__DAT_008a2238;         // 0x8a2238
extern float gDraft__DAT_008a2240;          // 0x8a2240
extern double gDraft__DAT_008a2248;         // 0x8a2248
extern double gDraft__DAT_008a2270;         // 0x8a2270
extern float gDraft__DAT_008a2278;          // 0x8a2278
extern float gDraft__DAT_008a227c;          // 0x8a227c
extern float gDraft__DAT_008a2280;          // 0x8a2280
extern double gDraft__DAT_008a2288;         // 0x8a2288
extern float gDraft__DAT_008a2290;          // 0x8a2290
extern float gDraft__DAT_008a2294;          // 0x8a2294
extern double gDraft__DAT_008a2298;         // 0x8a2298
extern double gDraft__DAT_008a22b0;         // 0x8a22b0
extern float gDraft__DAT_008a22c0;          // 0x8a22c0
extern float gDraft__DAT_008a22e0;          // 0x8a22e0
extern double gDraft__DAT_008a2300;         // 0x8a2300
extern double gDraft__DAT_008a2308;         // 0x8a2308
extern float gDraft__DAT_008a2318;          // 0x8a2318
extern double gDraft__DAT_008a2350;         // 0x8a2350
extern double gDraft__DAT_008a2378;         // 0x8a2378
extern float gDraft__DAT_008a23c4;          // 0x8a23c4
extern double gDraft__DAT_008a23c8;         // 0x8a23c8
extern float gDraft__DAT_008a23dc;          // 0x8a23dc
extern double gDraft__DAT_008a23f0;         // 0x8a23f0
extern double gDraft__DAT_008a23f8;         // 0x8a23f8
extern float gDraft__DAT_008a2408;          // 0x8a2408
extern float gDraft__DAT_008a2444;          // 0x8a2444
extern double gDraft__DAT_008a2448;         // 0x8a2448
extern double gDraft__DAT_008a2458;         // 0x8a2458
extern float gDraft__DAT_008a24a0;          // 0x8a24a0
extern double gDraft__DAT_008a24b0;         // 0x8a24b0
extern float gDraft__DAT_008a24b8;          // 0x8a24b8
extern float gDraft__DAT_008a24c8;          // 0x8a24c8
extern double gDraft__DAT_008a24e8;         // 0x8a24e8
extern float gDraft__DAT_008a24f0;          // 0x8a24f0
extern float gDraft__DAT_008a250c;          // 0x8a250c
extern float gDraft__DAT_008a251c;          // 0x8a251c
extern float gDraft__DAT_008a2520;          // 0x8a2520
extern double gDraft__DAT_008a2528;         // 0x8a2528
extern double gDraft__DAT_008a2538;         // 0x8a2538
extern float gDraft__DAT_008a2550;          // 0x8a2550
extern float gDraft__DAT_008a2564;          // 0x8a2564
extern double gDraft__DAT_008a2570;         // 0x8a2570
extern double gDraft__DAT_008a25b8;         // 0x8a25b8
extern double gDraft__DAT_008a2b68;         // 0x8a2b68
extern double gDraft__DAT_008a30c0;         // 0x8a30c0
extern double gDraft__DAT_008a30d0;         // 0x8a30d0
extern float gDraft__DAT_008a30e0;          // 0x8a30e0
extern float gDraft__DAT_008a3120;          // 0x8a3120
extern float gDraft__DAT_008a3244;          // 0x8a3244
extern double gDraft__DAT_008a3248;         // 0x8a3248
extern double gDraft__DAT_008a32e8;         // 0x8a32e8
extern float gDraft__DAT_008a34c8;          // 0x8a34c8
extern double gDraft__DAT_008a3560;         // 0x8a3560
extern float gDraft__DAT_008a3610;          // 0x8a3610
extern float gDraft__DAT_008a36b8;          // 0x8a36b8
extern float gDraft__DAT_008a38d4;          // 0x8a38d4
extern double gDraft__DAT_008a3bc8;         // 0x8a3bc8
extern float gDraft__DAT_008a3e94;          // 0x8a3e94
extern double gDraft__DAT_008a4008;         // 0x8a4008
extern double gDraft__DAT_008a4058;         // 0x8a4058
extern double gDraft__DAT_008a4110;         // 0x8a4110
extern float gDraft__DAT_008a4448;          // 0x8a4448
extern double gDraft__DAT_008a47f8;         // 0x8a47f8
extern double gDraft__DAT_008a4e08;         // 0x8a4e08
extern double gDraft__DAT_008a4e10;         // 0x8a4e10
extern float gDraft__DAT_008a5750;          // 0x8a5750
extern float gDraft__DAT_008a62a8;          // 0x8a62a8
extern float gDraft__DAT_008a8c6c;          // 0x8a8c6c
extern double gDraft__DAT_008a8cb0;         // 0x8a8cb0
extern double gDraft__DAT_008a8cc8;         // 0x8a8cc8
extern double gDraft__DAT_008a8d20;         // 0x8a8d20
extern float gDraft__DAT_008a907c;          // 0x8a907c
extern float gDraft__DAT_008ad628;          // 0x8ad628
extern float gDraft__DAT_008ad680;          // 0x8ad680
extern float gDraft__DAT_008ada7c;          // 0x8ada7c
extern float gDraft__DAT_008ada90;          // 0x8ada90
extern float gDraft__DAT_008ada98;          // 0x8ada98
extern float gDraft__DAT_008ada9c;          // 0x8ada9c
extern float gDraft__DAT_008adaac;          // 0x8adaac
extern float gDraft__DAT_008adac0;          // 0x8adac0
extern double gDraft__DAT_008adb28;         // 0x8adb28
extern double gDraft__DAT_008adb30;         // 0x8adb30
extern double gDraft__DAT_008adb38;         // 0x8adb38
extern double gDraft__DAT_008adb40;         // 0x8adb40
extern double gDraft__DAT_008adb48;         // 0x8adb48
extern double gDraft__DAT_008adb50;         // 0x8adb50
extern double gDraft__DAT_008adbe0;         // 0x8adbe0
extern float gDraft__DAT_008adbe8;          // 0x8adbe8
extern double gDraft__DAT_008adbf0;         // 0x8adbf0
extern float gDraft__DAT_008adbf8;          // 0x8adbf8
extern float gDraft__DAT_008adbfc;          // 0x8adbfc
extern double gDraft__DAT_008adc00;         // 0x8adc00
extern float gDraft__DAT_008adc08;          // 0x8adc08
extern double gDraft__DAT_008adc10;         // 0x8adc10
extern double gDraft__DAT_008adc18;         // 0x8adc18
extern double gDraft__DAT_008adc20;         // 0x8adc20
extern float gDraft__DAT_008adc28;          // 0x8adc28
extern float gDraft__DAT_008adc2c;          // 0x8adc2c
extern double gDraft__DAT_008adc38;         // 0x8adc38
extern double gDraft__DAT_008adc40;         // 0x8adc40
extern double gDraft__DAT_008adc48;         // 0x8adc48
extern float gDraft__DAT_008adc50;          // 0x8adc50
extern double gDraft__DAT_008adc58;         // 0x8adc58
extern float gDraft__DAT_008adc60;          // 0x8adc60
extern double gDraft__DAT_008adc68;         // 0x8adc68
extern float gDraft__DAT_008adc70;          // 0x8adc70
extern float gDraft__DAT_008adc74;          // 0x8adc74
extern double gDraft__DAT_008adc78;         // 0x8adc78
extern float gDraft__DAT_008adc80;          // 0x8adc80
extern float gDraft__DAT_008adc84;          // 0x8adc84
extern float gDraft__DAT_008adca0;          // 0x8adca0
extern float gDraft__DAT_008adca4;          // 0x8adca4
extern double gDraft__DAT_008adcb8;         // 0x8adcb8
extern double gDraft__DAT_008adcc0;         // 0x8adcc0
extern double gDraft__DAT_008adcc8;         // 0x8adcc8
extern double gDraft__DAT_008adcd0;         // 0x8adcd0
extern double gDraft__DAT_008adcd8;         // 0x8adcd8
extern double gDraft__DAT_008adce8;         // 0x8adce8
extern float gDraft__DAT_008adcf0;          // 0x8adcf0
extern double gDraft__DAT_008adcf8;         // 0x8adcf8
extern double gDraft__DAT_008add00;         // 0x8add00
extern float gDraft__DAT_008add08;          // 0x8add08
extern double gDraft__DAT_008add10;         // 0x8add10
extern double gDraft__DAT_008add18;         // 0x8add18
extern double gDraft__DAT_008add20;         // 0x8add20
extern double gDraft__DAT_008add28;         // 0x8add28
extern double gDraft__DAT_008add30;         // 0x8add30
extern double gDraft__DAT_008add38;         // 0x8add38
extern float gDraft__DAT_008add40;          // 0x8add40
extern double gDraft__DAT_008add48;         // 0x8add48
extern float gDraft__DAT_008add50;          // 0x8add50
extern double gDraft__DAT_008add58;         // 0x8add58
extern float gDraft__DAT_008add60;          // 0x8add60
extern double gDraft__DAT_008add68;         // 0x8add68
extern float gDraft__DAT_008add70;          // 0x8add70
extern float gDraft__DAT_008add90;          // 0x8add90
extern float gDraft__DAT_0093ea1c;          // 0x93ea1c
extern float gDraft__DAT_0093ea20;          // 0x93ea20
extern float gDraft__DAT_0093eb00;          // 0x93eb00
extern float gDraft__DAT_0093eb04;          // 0x93eb04
extern float gDraft__DAT_0093eb0c;          // 0x93eb0c
extern float gDraft__DAT_0093eb20;          // 0x93eb20
extern float gDraft__DAT_0093eb24;          // 0x93eb24
extern float gDraft__DAT_0093eb28;          // 0x93eb28
extern float gDraft__DAT_0093eb2c;          // 0x93eb2c
extern float gDraft__DAT_0093eb30;          // 0x93eb30
extern float gDraft__DAT_0093eb34;          // 0x93eb34
extern float gDraft__DAT_0093eb38;          // 0x93eb38
extern float gDraft__DAT_0093eb3c;          // 0x93eb3c
extern float gDraft__DAT_0093eb40;          // 0x93eb40
extern float gDraft__DAT_0093eb44;          // 0x93eb44
extern float gDraft__DAT_0093ebb8;          // 0x93ebb8
extern float gDraft__DAT_0093ebc4;          // 0x93ebc4
extern float gDraft__DAT_0093ebc8;          // 0x93ebc8
extern float gDraft__DAT_0093ec6c;          // 0x93ec6c
extern float gDraft__DAT_0093ec70;          // 0x93ec70
extern float gDraft__DAT_0093ec74;          // 0x93ec74
extern float gDraft__DAT_0093ec88;          // 0x93ec88
extern float gDraft__DAT_0093ec90;          // 0x93ec90
extern float gDraft__DAT_0093ee2c;          // 0x93ee2c
extern float gDraft__DAT_0093ee38;          // 0x93ee38
extern float gDraft__DAT_0093ee3c;          // 0x93ee3c
extern float gDraft__DAT_0093ee40;          // 0x93ee40
extern float gDraft__DAT_0093ee44;          // 0x93ee44
extern float gDraft__DAT_0093ee48;          // 0x93ee48
extern float gDraft__DAT_0093ee4c;          // 0x93ee4c
extern float gDraft__DAT_0093ee50;          // 0x93ee50
extern float gDraft__DAT_0093ee54;          // 0x93ee54
extern float gDraft__DAT_0093ee5c;          // 0x93ee5c
extern float gDraft__DAT_0093ee60;          // 0x93ee60
extern float gDraft__DAT_0093ee64;          // 0x93ee64
extern float gDraft__DAT_0093ee68;          // 0x93ee68
extern float gDraft__DAT_0093ee6c;          // 0x93ee6c
extern float gDraft__DAT_0093ee70;          // 0x93ee70
extern float gDraft__DAT_0093ee74;          // 0x93ee74
extern float gDraft__DAT_0093ee78;          // 0x93ee78
extern float gDraft__DAT_0093ee7c;          // 0x93ee7c
extern float gDraft__DAT_0093ee80;          // 0x93ee80
extern float gDraft__DAT_0093ee84;          // 0x93ee84
extern float gDraft__DAT_0093ee88;          // 0x93ee88
extern float gDraft__DAT_0093ee8c;          // 0x93ee8c
extern float gDraft__DAT_0093ee90;          // 0x93ee90
extern float gDraft__DAT_0093ee94;          // 0x93ee94
extern float gDraft__DAT_0093ee98;          // 0x93ee98
extern float gDraft__DAT_0093eea4;          // 0x93eea4
extern float gDraft__DAT_0093ef44;          // 0x93ef44
extern float gDraft__DAT_0093ef48;          // 0x93ef48
extern float gDraft__DAT_0093ef4c;          // 0x93ef4c
extern float gDraft__DAT_0093ef50;          // 0x93ef50
extern float gDraft__DAT_0093ef58;          // 0x93ef58
extern float gDraft__DAT_0093ef5c;          // 0x93ef5c
extern float gDraft__DAT_0093f390;          // 0x93f390
extern float gDraft__DAT_0093f394;          // 0x93f394
extern float gDraft__DAT_0093f398;          // 0x93f398
extern float gDraft__DAT_0093f39c;          // 0x93f39c
extern float gDraft__DAT_0093f3a0;          // 0x93f3a0
extern float gDraft__DAT_0093f3a4;          // 0x93f3a4
extern float gDraft__DAT_0093f3cc;          // 0x93f3cc
extern float gDraft__DAT_0093f3d4;          // 0x93f3d4
extern float gDraft__DAT_0093f3d8;          // 0x93f3d8
extern float gDraft__DAT_0093f3dc;          // 0x93f3dc
extern float gDraft__DAT_0093f3e0;          // 0x93f3e0
extern float gDraft__DAT_0093f3e4;          // 0x93f3e4
extern float gDraft__DAT_0093f3e8;          // 0x93f3e8
extern float gDraft__DAT_0093f3ec;          // 0x93f3ec
extern float gDraft__DAT_0093f3f0;          // 0x93f3f0
extern float gDraft__DAT_0093f3f4;          // 0x93f3f4
extern float gDraft__DAT_0093f3f8;          // 0x93f3f8
extern float gDraft__DAT_0093f3fc;          // 0x93f3fc
extern float gDraft__DAT_0093f400;          // 0x93f400
extern float gDraft__DAT_0093f454;          // 0x93f454
extern float gDraft__DAT_0093f458;          // 0x93f458
extern float gDraft__DAT_0093f45c;          // 0x93f45c
extern float gDraft__DAT_0093f460;          // 0x93f460
extern float gDraft__DAT_0093f464;          // 0x93f464
extern float gDraft__DAT_0093f468;          // 0x93f468
extern float gDraft__DAT_0093f470;          // 0x93f470
extern float gDraft__DAT_0093f474;          // 0x93f474
extern float gDraft__DAT_0093f478;          // 0x93f478
extern float gDraft__DAT_0093f47c;          // 0x93f47c
extern float gDraft__DAT_0093f480;          // 0x93f480
extern float gDraft__DAT_0093f484;          // 0x93f484
extern float gDraft__DAT_0093f488;          // 0x93f488
extern float gDraft__DAT_0093f48c;          // 0x93f48c
extern float gDraft__DAT_0093f490;          // 0x93f490
extern float gDraft__DAT_0093f494;          // 0x93f494
extern float gDraft__DAT_0093f498;          // 0x93f498
extern float gDraft__DAT_0093f49c;          // 0x93f49c
extern float gDraft__DAT_0093f4a4;          // 0x93f4a4
extern float gDraft__DAT_0093f4a8;          // 0x93f4a8
extern float gDraft__DAT_0093f4ac;          // 0x93f4ac
extern float gDraft__DAT_0093f4b0;          // 0x93f4b0
extern float gDraft__DAT_0093f4b4;          // 0x93f4b4
extern float gDraft__DAT_0093f4b8;          // 0x93f4b8
extern float gDraft__DAT_0093f4c4;          // 0x93f4c4
extern float gDraft__DAT_0093f4c8;          // 0x93f4c8
extern float gDraft__DAT_0093f4cc;          // 0x93f4cc
extern float gDraft__DAT_0093f4d0;          // 0x93f4d0
extern float gDraft__DAT_0093f4d4;          // 0x93f4d4
extern float gDraft__DAT_0093f4d8;          // 0x93f4d8
extern float gDraft__DAT_0093f4e4;          // 0x93f4e4
extern float gDraft__DAT_0093f4e8;          // 0x93f4e8
extern float gDraft__DAT_0093f4ec;          // 0x93f4ec
extern float gDraft__DAT_0093f4f0;          // 0x93f4f0
extern float gDraft__DAT_0093f4f4;          // 0x93f4f4
extern float gDraft__DAT_0093f4f8;          // 0x93f4f8
extern float gDraft__DAT_0093f4fc;          // 0x93f4fc
extern float gDraft__DAT_0093f500;          // 0x93f500
extern float gDraft__DAT_0093f504;          // 0x93f504
extern float gDraft__DAT_0093f50c;          // 0x93f50c
extern float gDraft__DAT_0093f510;          // 0x93f510
extern float gDraft__DAT_0093f514;          // 0x93f514
extern float gDraft__DAT_0093f518;          // 0x93f518
extern float gDraft__DAT_0093f51c;          // 0x93f51c
extern float gDraft__DAT_0093f520;          // 0x93f520
extern float gDraft__DAT_0093f524;          // 0x93f524
extern float gDraft__DAT_0093f52c;          // 0x93f52c
extern float gDraft__DAT_0093f530;          // 0x93f530
extern float gDraft__DAT_0093f534;          // 0x93f534
extern float gDraft__DAT_0093f538;          // 0x93f538
extern float gDraft__DAT_0093f540;          // 0x93f540
extern float gDraft__DAT_0093f594;          // 0x93f594
extern float gDraft__DAT_0093f598;          // 0x93f598
extern float gDraft__DAT_0093f59c;          // 0x93f59c
extern float gDraft__DAT_0093f5a8;          // 0x93f5a8
extern float gDraft__DAT_0094d9b8;          // 0x94d9b8
extern float gDraft__DAT_00abbe18;          // 0xabbe18
extern float gDraft__DAT_00abbe1c;          // 0xabbe1c
extern float gDraft__DAT_00bfc050;          // 0xbfc050
extern float gDraft__DAT_00bfc054;          // 0xbfc054
extern float gDraft__DAT_00bfc058;          // 0xbfc058
extern float gDraft__DAT_00bfc05c;          // 0xbfc05c
extern int gDraft__DAT_00bfc064;            // 0xbfc064
extern float gDraft__DAT_00bfc074;          // 0xbfc074
extern float gDraft__DAT_00bfc084;          // 0xbfc084
extern float gDraft__DAT_00bfc094;          // 0xbfc094
extern float gDraft__DAT_00bfc09c;          // 0xbfc09c
extern float gDraft__DAT_00bfc4b4;          // 0xbfc4b4
extern float gDraft__DAT_00bfc4cc;          // 0xbfc4cc
extern float gDraft__DAT_00bfc4d0;          // 0xbfc4d0
extern float gDraft__DAT_00bfc4d4;          // 0xbfc4d4
extern float gDraft__DAT_00bfc4e8;          // 0xbfc4e8
extern float gDraft__DAT_00bfc51c;          // 0xbfc51c
extern float gDraft__DAT_00bfc568;          // 0xbfc568
extern float gDraft__DAT_00bfc594;          // 0xbfc594
extern float gDraft__DAT_00bfc5ac;          // 0xbfc5ac
extern float gDraft__DAT_00bfcd98;          // 0xbfcd98
extern float gDraft__DAT_00bfd068;          // 0xbfd068
extern float gDraft__DAT_00bfd33c;          // 0xbfd33c
extern float gDraft__DAT_00bfd340;          // 0xbfd340
extern float gDraft__DAT_00bfd344;          // 0xbfd344
extern float gDraft__DAT_00bfd348;          // 0xbfd348
extern float gDraft__DAT_00bfd34c;          // 0xbfd34c
extern float gDraft__DAT_00bfd350;          // 0xbfd350
extern unsigned int gDraft__DAT_00bfd358;   // 0xbfd358
extern float gDraft__DAT_00bfd35c;          // 0xbfd35c
extern float gDraft__DAT_00bfd360;          // 0xbfd360
extern float gDraft__DAT_00bfd364;          // 0xbfd364
extern float gDraft__DAT_00bfd368;          // 0xbfd368
extern float gDraft__DAT_00bfd370;          // 0xbfd370
extern float gDraft__DAT_00bfd374;          // 0xbfd374
extern float gDraft__DAT_00bfd37c;          // 0xbfd37c
extern float gDraft__DAT_00bfd380;          // 0xbfd380
extern float gDraft__DAT_00bfd384;          // 0xbfd384
extern float gDraft__DAT_00bfd388;          // 0xbfd388
extern float gDraft__DAT_00bfd38c;          // 0xbfd38c
extern float gDraft__DAT_00bfd390;          // 0xbfd390
extern float gDraft__DAT_00bfd39c;          // 0xbfd39c
extern float gDraft__DAT_00bfd3c4;          // 0xbfd3c4
extern float gDraft__DAT_00bfd3c8;          // 0xbfd3c8
extern float gDraft__DAT_00bfd3cc;          // 0xbfd3cc
extern float gDraft__DAT_00bfd3d0;          // 0xbfd3d0
extern float gDraft__DAT_00bfd3d4;          // 0xbfd3d4
extern float gDraft__DAT_00bfd3d8;          // 0xbfd3d8
extern unsigned int gDraft__DAT_00bfd3dc;   // 0xbfd3dc
extern float gDraft__DAT_00bfd418;          // 0xbfd418
extern unsigned int gDraft__DAT_00bfd42c;   // 0xbfd42c
extern unsigned int gDraft__DAT_00bfd434;   // 0xbfd434
extern float gDraft__DAT_00bfd438;          // 0xbfd438
extern unsigned int gDraft__DAT_00bfd440;   // 0xbfd440
extern float gDraft__DAT_00bfd444;          // 0xbfd444
extern float gDraft__DAT_00bfd448;          // 0xbfd448
extern unsigned int gDraft__DAT_00bfd450;   // 0xbfd450
extern float gDraft__DAT_00bfd46c;          // 0xbfd46c
extern float gDraft__DAT_00bfd470;          // 0xbfd470
extern float gDraft__DAT_00bfd474;          // 0xbfd474
extern float gDraft__DAT_00bfd478;          // 0xbfd478
extern float gDraft__DAT_00bfd47c;          // 0xbfd47c
extern float gDraft__DAT_00bfd480;          // 0xbfd480
extern float gDraft__DAT_00bfd484;          // 0xbfd484
extern float gDraft__DAT_00c0f708;          // 0xc0f708
extern float gDraft__DAT_00c0f70c;          // 0xc0f70c
extern float gDraft__DAT_00c0f710;          // 0xc0f710
extern float gDraft__DAT_00c0fd50;          // 0xc0fd50
extern float gDraft__DAT_00c2e588;          // 0xc2e588
extern float gDraft__DAT_00c2e58c;          // 0xc2e58c
extern float gDraft__DAT_00c2e590;          // 0xc2e590
extern float gDraft__DAT_00ccef30;          // 0xccef30
extern unsigned short gDraft__DAT_00d1628c; // 0xd1628c
extern float gDraft__DAT_00d1629c;          // 0xd1629c

// External functions referenced by drafted functions
extern void __cdecl DraftCall_00516050(float, float*, float*, float, float, bool);                                                      // 0x516050
extern void __cdecl DraftCall_00517000(class CCamera*, float);                                                                          // 0x517000
extern bool __cdecl DraftCall_00517f90(...);                                                                                            // 0x517f90
extern double __cdecl DraftCall_0051abe0(float, float, float, float);                                                                   // 0x51abe0 cdecl
extern float __cdecl DraftCall_0054cbd0(float, float);                                                                                  // 0x54cbd0 GetATanOfXY
extern int __cdecl DraftCall_00550530(int);                                                                                             // 0x550530 GetPad
extern int __cdecl DraftCall_005831a0(DArg, DArg, DArg, DArg, DArg, DArg, DArg, DArg, DArg, DArg, DArg);                                // 0x5831a0 (CVector pos by value = 3 slots, radius, ignored entity, 6 flags)
extern void __cdecl DraftCall_006ccc90(DArg, DArg, DArg);                                                                               // 0x6ccc90 PrintBig
extern void __cdecl DraftCall_00746960(DArg, DArg, DArg, DArg, DArg, DArg, DArg, DArg, DArg, DArg, DArg, DArg, DArg, DArg, DArg, DArg); // 0x746960 StoreShadowToBeRendered
extern unsigned char __cdecl DraftCall_00760860(...);                                                                                   // 0x760860
extern int __cdecl DraftCall_007715e0(float, float, float, float, float, float, float*, float*);                                        // 0x7715e0
extern int __cdecl DraftCall_00772c40(float, float, float, float, float, float, float, char*, int, char*);                              // 0x772c40
extern void __cdecl DraftCall_00775f30(int, CVector, unsigned char, unsigned char, unsigned char, unsigned char, float, char);          // 0x775f30
extern int __cdecl DraftCall_007f9920(...);                                                                                             // 0x7f9920
extern int __cdecl DraftCall_007f99a0(...);                                                                                             // 0x7f99a0
extern int __cdecl DraftCall_008225a0(...);                                                                                             // 0x8225a0
extern void* __cdecl DraftCall_008229e0(unsigned int cam, float clip);                                                                  // 0x8229e0 RwCameraSetNearClipPlane
extern int __cdecl DraftCall_00826ae0(...);                                                                                             // 0x826ae0
extern int __cdecl DraftCall_00853e0c(...);                                                                                             // 0x853e0c
extern int __cdecl DraftCall_00853e30(...);                                                                                             // 0x853e30 _ftol2_sse (st0 in, eax out)
extern double __cdecl DraftCall_00854700(...);                                                                                          // 0x854700
extern double __cdecl DraftCall_008547ea(...);                                                                                          // 0x8547ea
extern double __cdecl DraftCall_00854b20(...);                                                                                          // 0x854b20
extern double __cdecl DraftCall_00854db0(...);                                                                                          // 0x854db0
extern double __cdecl DraftCall_00857060(...);                                                                                          // 0x857060
