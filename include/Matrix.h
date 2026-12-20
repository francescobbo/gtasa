#pragma once
#include "Vector.h"
struct RwMatrix; // rw_min.h
// The game's 0x48-byte matrix (name ours; its methods are 0x5b1130-0x5b3320 in FindPlayer.cpp).
// Rows right / up / at / pos with the RenderWare RwMatrix layout (stride 0x10, the names are
// RwMatrix's), then an attached RwMatrix that it may own. CMatrixLink (Placeable.h) extends it.
class CMatrix {
public:
    CVector& GetRight() { return right; }
    const CVector& GetRight() const { return right; }

    void RotateByVector(const CVector* angles); // 0x552eb0
    CMatrix() { m_attached = 0; m_ownsAttached = 0; } // inline: guarded statics (ProcessColModels, CTaskSimpleClimb_ScanToGrabSectorList) and locals (InterpolateFrame_45e1b0, InvertByValue) clear +0x40/+0x44
    explicit CMatrix(float s) { SetScaleUniform(s); }                   // inline: the uniform scale only (the static initializer 0x89ac70 at 0xc015b8; 0x55fc00 is another copy that also clears the attached rw matrix)
    CMatrix(RwMatrix* rw, bool owns);                                 // 0x5b2770 (attached = 0, then Attach)
    CMatrix(const CMatrix& m);                                      // 0x5b2440 the copy ctor (attached 0)
    ~CMatrix();                                                     // 0x5b1130 destroys the attached rw matrix it owns
    void ConvertToEulerAngles(float* x, float* y, float* z, unsigned order); // 0x5b0b80 Euler angles (Shoemake order code) (gta-reversed, by behaviour)
    void ConvertFromEulerAngles(float x, float y, float z, unsigned order);    // 0x5b0e10 rotation from Euler angles (gta-reversed, by behaviour)
    CMatrix* UpdateMatrix(CMatrix* m);                               // 0x5b1180 copies m's rows, returns m
    void UpdateRwMatrix(RwMatrix* rw);                               // 0x5b11d0 rows into the rw matrix
    CMatrix* Func_5b1250(CMatrix* m);                               // 0x5b1250 adds m's rows
    void Func_43a7b0(float x, float y, float z);                    // 0x43a7b0 adds (x, y, z) to pos
    void SetUnity();                                                // 0x5b12d0 identity, translation cleared
    void ResetOrientation();                                             // 0x5b1300 identity rotation, translation kept (gta-reversed, by behaviour)
    void SetScaleUniform(float s);                                      // 0x5b1320 uniform scale, translation cleared (Android: CMatrix::SetScale(float), an overload; a distinct name for the build tools)
    void SetScale(float x, float y, float z);                    // 0x5b1350 scale per axis, translation cleared
    void SetTranslate(float x, float y, float z);                   // 0x5b1390 identity rotation plus translation
    void SetTranslationFromVector(const CVector* pos);              // 0x4655c0
    void SetTranslateOnly(float x, float y, float z);               // 0x5b13d0 translation only
    void Update();                                             // 0x5b1db0 rows back from the attached rw matrix
    void UpdateRW();                                                // 0x5b1e00 0x5b11d0 into the attached rw matrix, if any
    void SetRotateX(float a);                                       // 0x5b1f60 (translation cleared)
    void SetRotateY(float a);                                       // 0x5b1fd0 (translation cleared)
    void SetRotateXOnly(float angle);                               // 0x5b1e40 rotation only
    void SetRotateYOnly(float angle);                               // 0x5b1ea0 rotation only
    void SetRotateZOnly(float heading);                             // 0x5b1f00 (translation kept)
    void SetRotateZ(float heading);                                 // 0x5b2040 (translation cleared)
    void SetRotateXYZ(float x, float y, float z);                   // 0x5b20b0 (own name: an overload of SetRotate would leave build.py without its address)
    void SetRotate(const float* quat);                              // 0x5b21c0 (x, y, z, w)
    void AttachAndUpdateRwMatrix(RwMatrix* rw, bool owns);             // 0x5b24f0 attaches and writes our rows to rw
    void Attach(RwMatrix* rw, bool owns);                             // 0x5b2470 (destroys an owned previous one), copies its rows
    RwMatrix* CopyToRwMatrix(RwMatrix* rw);                                  // 0x5b23e0 rows into rw, then 0x8260c0 on it; returns rw (gta-reversed, by behaviour)
    void Detach();                                             // 0x5b1150 drops the attached rw matrix (destroyed when owned) (gta-reversed, by behaviour)
    void RotateY(float a);                                      // 0x5b14e0 rotate about Y, including translation (gta-reversed, by behaviour)
    void Rotate(float x, float y, float z);                    // 0x5b16b0 rotated by the angles x, y, z (sin / cos of each) (gta-reversed, by behaviour)
    void RotateX(float a);                                      // 0x5b13f0 rotated by the angle a (sin / cos, multiplied in) (gta-reversed, by behaviour)
    void RotateZ(float a);                                          // 0x5b15d0 a rotation about another axis, likewise
    void ScaleRotation_45db80(float s);                             // 0x45db80 right, up, at scaled by s (unit_458e20.cpp)
    void ScaleXYZ(float x, float y, float z);                       // 0x5ba060 right, up, at: x, y, z scaled by the three factors (name from gta-reversed)
    void Reorthogonalise();                                          // 0x5b1920 (two sqrt: re-orthonormalises the rows) (gta-reversed, by behaviour)
    CVector* Func_41cb90();                                         // 0x41cb90 &right (this + 0), out-of-line copy used by 0x6d2c90
    CVector* Func_41cba0();                                         // 0x41cba0 &up (this + 0x10), out-of-line copy used by 0x6d2c90
    CMatrix* Func_5b1e10(CMatrix* m);                               // 0x5b1e10 declaration only: the placeholder spelling of operator= that callers still use
    CMatrix& operator=(const CMatrix& m);                           // 0x5b1e10 the definition; the original declared it operator= (gta-reversed)
    CMatrix& operator*=(const CMatrix& m);                          // 0x4105d0 this = this * m (0x5b2590, 0x5b1e10)
    unsigned Func_410630();                                         // returns bit 0 of +0x1c
    void CopyOnlyMatrix(CMatrix* m);                                   // 0x5b1230 copies the first 0x40 bytes (gta-reversed, by behaviour)
    void ForceUpVector(CVector v);                                    // 0x5b1ab0 (0x55ee80 passes (0, 0, 1)) (gta-reversed, by behaviour)
    void Func_5b22d0(float* q);                                     // 0x5b22d0 rotation rows from the quaternion q (x, y, z, w; Core/Matrix.cpp)
    void AddTranslation(const CVector& v);                             // 0x470200 pos += v
    void ScaleAllVectors(float scale);                                  // 0x45f4a0 x, y and z of right, up, at and pos each times scale (the 0x45f3e0 replay blends)
    CMatrix* DeadCode_55fc00(float s);                                  // 0x55fc00 attached 0, owns 0, uniform scale s (0x5b1320); returns this
    void DeadCode_55fc30(const CVector* v);                             // 0x55fc30 SetTranslate(v->x, v->y, v->z)
    CVector right;                                                  // +0x0
    unsigned field_c;                                               // +0xc
    CVector up;                                                     // +0x10
    unsigned field_1c;                                              // +0x1c
    CVector at;                                                     // +0x20
    unsigned field_2c;                                              // +0x2c
    CVector pos;                                                    // +0x30
    unsigned field_3c;                                              // +0x3c
    RwMatrix* m_attached;                                            // +0x40
    int m_ownsAttached;                                             // +0x44
};
typedef char CMatrix_size_check[sizeof(CMatrix) == 0x48 || sizeof(void*) != 4 ? 1 : -1];

// out = m * v without / with m's translation (and the transposed rotation), out returned
// Names of the next three: gta-reversed (its Multiply3x3 overloads, which it tells apart as _MV / _VM, and
// MultiplyMatrixWithVector), paired by behaviour and by their order in the binary. Its CMatrix::operator= is
// our operator= above (Func_5b1e10 is its declaration-only placeholder); its ~CMatrix is ours.
CVector* Multiply3x3_MV(CVector* out, CMatrix* m, CVector* v);           // 0x5b3260 rotation only
CVector Multiply3x3_VM(const CVector& v, const CMatrix& m); // 0x5b32c0 transposed rotation
// The by-value view of 0x5b3260 (same x86 ABI as Multiply3x3_MV's explicit buffer). It is Android's signature,
// Multiply3x3(CMatrix const&, CVector const&); callers that match only with a by-value call use it.
CVector Multiply3x3(const CMatrix& m, const CVector& v); // 0x5b3260
CVector* MultiplyMatrixWithVector(CVector* out, CMatrix* m, CVector* v); // 0x5b3320 rotation plus translation
// Convenience adapters for value expressions. The binary proves one implementation
// per address; its explicit-buffer and hidden-result-pointer interpretations share
// the x86 ABI. Keep the explicit-buffer calls until their callers are reconstructed.
inline CVector Multiply3x3_MV(const CMatrix& m, const CVector& v) {
    CVector r;
    Multiply3x3_MV(&r, (CMatrix*)&m, (CVector*)&v);
    return r;
}
inline CVector MultiplyMatrixWithVector(const CMatrix& m, const CVector& v) {
    CVector r;
    MultiplyMatrixWithVector(&r, (CMatrix*)&m, (CVector*)&v);
    return r;
}
inline CVector RotateVector(const CMatrix& m, const CVector& v) { return Multiply3x3_MV(m, v); }
inline CVector* RotateVectorTo(CVector* out, const CMatrix& m, const CVector& v) { return Multiply3x3_MV(out, (CMatrix*)&m, (CVector*)&v); }
inline CVector operator*(const CMatrix& m, const CVector& v) { return MultiplyMatrixWithVector(m, v); }
CMatrix* InvertMatrix(CMatrix* m, CMatrix* out); // 0x5b1b70 out = inverse of the rigid transform m
inline void Invert(const CMatrix& m, CMatrix& out) { InvertMatrix((CMatrix*)&m, &out); }
CMatrix InvertByValue(CMatrix* m); // 0x5b2530 the inverse returned by value
CMatrix operator*(const CMatrix& a, const CMatrix& b);      // 0x5b2590 the same function as the original declared it (gta-reversed: operator*)
// the inverse is built in the storage of m itself, then copy-constructed over it (no second local in the original)
struct CMatrixInverse {
    CMatrix m;
    CMatrixInverse(CMatrix* src) : m(*InvertMatrix(src, &m)) {}
};
