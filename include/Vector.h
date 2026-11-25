#pragma once
// 3 floats (positions, directions, speeds). Name ours; replaces the per-file CVector_<addr> copies.
class CMatrix;
struct CVector {
    float x, y, z;
    void Func_5b3160(CMatrix* m, CVector* v); // 0x5b3160 m * v plus m's translation
    void Func_5b31c0(CMatrix* m, CVector* v); // 0x5b31c0 m * v, rotation only
    void Normalise();                         // 0x5b3380 to unit length (1, 0, 0 when zero)
};
CVector* CrossProduct_5b3220(CVector* out, const CVector* a, const CVector* b); // 0x5b3220
