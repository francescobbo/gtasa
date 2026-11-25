#pragma once
#include "Vector.h"
// The game's 0x48-byte matrix (name ours; its methods are 0x5b1130-0x5b3320 in unit_56061a.cpp).
// Rows right / up / at / pos with the RenderWare RwMatrix layout (stride 0x10, the names are
// RwMatrix's), then an attached RwMatrix that it may own. CMatrixLink (Placeable.h) extends it.
class CMatrix {
public:
    CMatrix() {}
    CMatrix(float* rw, bool owns);             // 0x5b2770 (attached = 0, then Attach)
    CMatrix* Func_5b1180(CMatrix* m);          // 0x5b1180 copies m's rows, returns m
    void UpdateRwMatrix(float* rw);            // 0x5b11d0 rows into the rw matrix
    CMatrix* Func_5b1250(CMatrix* m);          // 0x5b1250 adds m's rows
    void SetUnity();                           // 0x5b12d0 identity, translation cleared
    void Func_5b1300();                        // 0x5b1300 identity rotation, translation kept
    void Func_5b1320(float s);                 // 0x5b1320 uniform scale, translation cleared
    void Func_5b1350(float x, float y, float z); // 0x5b1350 scale per axis, translation cleared
    void SetTranslate(float x, float y, float z); // 0x5b1390 identity rotation plus translation
    void SetTranslateOnly(float x, float y, float z); // 0x5b13d0 translation only
    void SetRotateZOnly(float heading);        // 0x5b1f00 (translation kept)
    void SetRotateZ(float heading);            // 0x5b2040 (translation cleared)
    void SetRotateXYZ(float x, float y, float z); // 0x5b20b0 (own name: an overload of SetRotate would leave build.py without its address)
    void SetRotate(const float* quat);         // 0x5b21c0 (x, y, z, w)
    void Attach(float* rw, bool owns);         // 0x5b2470 (destroys an owned previous one), copies its rows
    CVector right;     // +0x0
    unsigned field_c;  // +0xc
    CVector up;        // +0x10
    unsigned field_1c; // +0x1c
    CVector at;        // +0x20
    unsigned field_2c; // +0x2c
    CVector pos;       // +0x30
    unsigned field_3c; // +0x3c
    float* m_attached; // +0x40
    int m_ownsAttached; // +0x44
};
typedef char CMatrix_size_check[sizeof(CMatrix) == 0x48 ? 1 : -1];

// out = m * v without / with m's translation (and the transposed rotation), out returned
CVector* Func_5b3260(CVector* out, CMatrix* m, CVector* v); // 0x5b3260 rotation only
CVector* Func_5b32c0(CVector* out, CVector* v, CMatrix* m); // 0x5b32c0 transposed rotation
CVector* Func_5b3320(CVector* out, CMatrix* m, CVector* v); // 0x5b3320 rotation plus translation
