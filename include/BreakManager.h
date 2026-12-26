#pragma once
// The break manager at 0xc41308 (Breakable/BreakManager.cpp): 64 groups of 0x20 bytes, each group holding up to a
// number of CBreakPiece (include/BreakPiece.h). Object.cpp breaks objects through it.
// Names: CBreakManager and CBreakObject (BreakManager_c, 64 slots of 0x800 bytes; BreakObject_c),
// by role only: the layouts here are the 3.0 ones.
#include "Vector.h"
#include "RwGlobals.h"
class CObject;
struct CBreakPiece;
struct RwMatrix;
// A group of pieces (the 0x20-byte records of the manager, viewed with the fields these functions use)
struct CBreakObject {
    CBreakObject();                                                  // 0x5b3c50 clears active and the pieces
    ~CBreakObject();                                                 // 0x5b3c60 empty
    void Func_5b3c70(CBreakPiece* piece);                                     // 0x5b3c70 (thiscall, ret 4; the caller 0x5b3f40 passes this in ecx and the piece (pieces + k * size) on the stack; this unused)
    void Func_5b4cc0(float dt);                                       // 0x5b4cc0 (thiscall, ret 4; the pieces' step; no caller)
    void ReleaseBreakPieces();                                           // 0x5b4850 (all pieces done)
    void Func_5b3f40(RwMatrix* m, CVector* v, float f);                 // 0x5b3f40 (called by Func_5b5660 on this; +0x4 / +0x8 are numPieces / pieces)
    bool Func_5b5660(CObject* o, CVector* v, float f, int a);           // 0x5b5660 (set up for o)
    void Func_5b48c0(CBreakPiece* p, float t, CVector* n, float z); // 0x5b48c0 (piece below z)
    void Func_5b4c80(CBreakPiece* p0, float a1);                    // 0x5b4c80
    void Func_5b4f20(char drawPass);                                    // 0x5b4f20 (draw this group's pieces for the pass)
    void Func_5b41e0_t(struct CBreakGeometry* geom, int a);              // 0x5b41e0 (__thiscall, this in ecx; geom: the breakable plugin's data, BreakGeometry.h; a: 1 = one piece per face, else per material)
    unsigned char brightAlpha;                                          // +0x0
    unsigned char active;                                               // +0x1
    char field_2;            // +0x2 low byte of the +0x4c sparks flag (set by Func_5b5660; read by Func_5b48c0)
    char pass;              // +0x3 drawn by the call with this pass
    int numPieces;           // +0x4
    CBreakPiece* pieces; // +0x8
    int frames;              // +0xc
    float groundZ;           // +0x10
    CVector normal;          // +0x14
};
typedef char CBreakObject_size_check[sizeof(CBreakObject) == 0x20 || sizeof(void*) != 4 ? 1 : -1];
struct CBreakManager {
    bool Init();                                       // 0x5b5110 (no state; a method only because the callers pass this)
    void Exit();                                       // 0x5b5120
    bool Add(CObject* o, CVector* v, float f, int a); // 0x5b58a0 a free entry (+0x1 clear) set up for o
    void ResetAll();                                       // 0x5b55e0 (called on the manager 0xc41308; strides the 0x20-byte groups)
    void Update(float t);                                     // 0x5b5130
    void Render(char pass);                                   // 0x5b53b0
    CBreakObject groups[64];                               // +0x0
};
typedef char CBreakManager_size_check[sizeof(CBreakManager) == 0x800 || sizeof(void*) != 4 ? 1 : -1];
extern CBreakManager gBreakMan; // 0xc41308

// declared for the units that call them (tools/declhome.py --move)
struct RwStream;
extern const float gBranchDraft_943534; // 0x943534
void* DestroyBreakGeometryCB(void*, int, int);                                                  // 0x5b3880
void* Func_5b3860(void*, int, int);                                                  // 0x5b3860
int Func_5b3be0();  // 0x5b3be0

// declared for the units that call them (tools/declhome.py --move)
struct RwStream;
RwStream* BreakableRead(RwStream* s, RwInt32, void* obj, RwInt32, RwInt32);                                                                  // 0x5b39c0
RwStream* Func_5b38e0(RwStream* param_1, RwInt32 param_2, const void* param_3, RwInt32, RwInt32);                                                                  // 0x5b38e0
RwInt32 Func_5b3bd0(const void* object, RwInt32 offsetInObject, RwInt32 sizeInObject); // 0x5b3bd0
