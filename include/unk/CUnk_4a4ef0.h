#pragma once
// The particle effects front end at 0xb125e0 (17 named particle systems; unit_49f47b.cpp). Placeholder
// class: only what CObject calls is declared here until a unit's copy is promoted to a header.
struct CVector;
class CUnk_4a4ef0 {
public:
    void Func_4a4ef0(float* outMatrix, CVector* pos, CVector* dir); // 0x4a4ef0 a matrix at pos facing dir
};
extern CUnk_4a4ef0 gFx_b125e0; // 0xb125e0
