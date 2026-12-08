#pragma once
// CPedIK: the ped's IK member at +0x50c of CPed (Ped.h m_member50c). Name: gta-reversed source/game_sa/PedIK.h
// (class CPedIK: m_pPed at +0, size 0x20, PointGunInDirection / PointGunAtPosition). Behaviour agrees: 0x619b30
// points the arm at yaw / pitch (PointGunInDirection), 0x619de0 aims the gun at a target (PointGunAtPosition).
// The ctor's address is 0x6197d0 here (gta-reversed's 0x5fd8c0 is its own build). Method names: placeholders.
class CPed;
struct CVector;
struct RwMatrix;
class CPedIK {
public:
    CPedIK(CPed* ped);                                                  // 0x6197d0 (Entity/Ped/PedIK.cpp)
    void PitchForSlope();                                                 // 0x61a140 (Entity/Ped/PedIK.cpp) rotates bones 2, 0x29-0x2b, 0x33-0x35 by +0xc / +0x14 (clamped) (gta-reversed, by behaviour)
    void Func_619840(RwMatrix* m, float* a, float* b);                  // 0x619840 the matrix's angles about x and z (acos, signed)
    int Func_619950(float* cur, float x, float y, float* lim);          // 0x619950 cur steps towards (x, y), clamped to lim
    int Func_619a70(float* out, float x, float y, float* lim, float s); // 0x619a70 out = (x, y) * s clamped to lim
    char Func_619b30(float yaw, float pitch, bool b, float s);          // 0x619b30 points the arm (frame 16) at yaw / pitch
    void Func_619d50(CAnimBlendFrameData* frame, float* ang, bool replace);            // 0x619d50 rotates a bone frame by the two angles
    void Func_619de0(CVector* target, float s);                         // 0x619de0 aims the current weapon at target (0x619b30)
    void RotateTorsoForArm(CVector* target);                                  // 0x619f90 turns the head (frame 1) towards target (gta-reversed, by behaviour)
    CPed* m_ped;                                                        // +0x0
    float field_4;                                                      // +0x4
    float field_8;                                                      // +0x8
    float m_fSlopePitch;                                                      // +0xc (gta-reversed, by use)
    float m_fSlopePitchLimitMult;                                                     // +0x10 (gta-reversed, by use)
    float m_fSlopeRoll;                                                     // +0x14 (gta-reversed, by use)
    float m_fBodyRoll;                                                     // +0x18 (gta-reversed, by use)
    unsigned m_flags;                                                   // +0x1c (bits 1 and 2 cleared / set in Ped.cpp)
};
typedef char CPedIK_size_check[sizeof(CPedIK) == 0x20 || sizeof(void*) != 4 ? 1 : -1];
