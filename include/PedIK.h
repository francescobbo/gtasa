#pragma once
// CPedIK: the ped's IK member at +0x50c of CPed (Ped.h m_member50c).
// (class CPedIK: m_pPed at +0, size 0x20, PointGunInDirection / PointGunAtPosition). Behaviour agrees: 0x619b30
// points the arm at yaw / pitch (PointGunInDirection), 0x619de0 aims the gun at a target (PointGunAtPosition).
// The ctor's address is 0x6197d0 here. Method names: placeholders.
class CPed;
struct CVector;
struct RwMatrix;
class CPedIK {
public:
    CPedIK(CPed* ped);                                                  // 0x6197d0 (Entity/Ped/PedIK.cpp)
    void PitchForSlope();                                                 // 0x61a140 (Entity/Ped/PedIK.cpp) rotates bones 2, 0x29-0x2b, 0x33-0x35 by +0xc / +0x14 (clamped)
    void Func_619840(RwMatrix* m, float* a, float* b);                  // 0x619840 the matrix's angles about x and z (acos, signed)
    int Func_619950(float* cur, float x, float y, float* lim);          // 0x619950 cur steps towards (x, y), clamped to lim
    int Func_619a70(float* out, float x, float y, float* lim, float s); // 0x619a70 out = (x, y) * s clamped to lim
    char PointGunInDirection(float yaw, float pitch, bool b, float s);          // 0x619b30 points the arm (frame 16) at yaw / pitch
    void RotateTorso(CAnimBlendFrameData* frame, float* ang, bool replace);            // 0x619d50 rotates a bone frame by the two angles
    void PointGunAtPosition(CVector* target, float s);                         // 0x619de0 aims the current weapon at target (0x619b30)
    void RotateTorsoForArm(CVector* target);                                  // 0x619f90 turns the head (frame 1) towards target
    // Out-of-line copies in Entity/Ped/GangInfo.cpp.
    void SetFlag(unsigned flag);        // 0x5fa850 m_flags |= flag
    void ClearFlag(unsigned flag);      // 0x5fa860 m_flags &= ~flag
    bool IsFlagSet(unsigned flag);      // 0x5fa870
    float GetSlopeAngle();              // 0x5fa880 m_fSlopePitch
    void SetSlopeAngle(float pitch);    // 0x5fa890
    void SetSlopeRollAngle(float roll); // 0x5fa8b0 m_fSlopeRoll
    void SetBodyRollAngle(float roll);  // 0x5fa8c0 m_fBodyRoll
    CPed* m_ped;                                                        // +0x0
    float field_4;                                                      // +0x4
    float field_8;                                                      // +0x8
    float m_fSlopePitch;                                                      // +0xc
    float m_fSlopePitchLimitMult;                                                     // +0x10
    float m_fSlopeRoll;                                                     // +0x14
    float m_fBodyRoll;                                                     // +0x18
    unsigned m_flags;                                                   // +0x1c (bits 1 and 2 cleared / set in Ped.cpp)
};
typedef char CPedIK_size_check[sizeof(CPedIK) == 0x20 || sizeof(void*) != 4 ? 1 : -1];

// Defined in PedIK.cpp
extern CVector gAxisX; // 0x9456dc (1, 0, 0)
extern CVector gAxisY; // 0x9456e8 (0, 1, 0)
extern CVector gAxisZ; // 0x9456f4 (0, 0, 1)

// declared for the units that call them (tools/declhome.py --move)
class CEvent;
class CPedGroup;
extern char g_c96770;                  // 0xc96770
extern int g_c96774;                   // 0xc96774
void InitScriptMarkers();                           // 0x6174c0
void ProcessPedGroups();            // 0x6184a0
// declared for the units that call them (tools/declhome.py --move)
class CEvent;
class CPedGroup;
class CTaskAllocator* ComputeResponseSeenCop(CEvent* e, CPedGroup* g, CPed* p); // 0x6178d0
class CTaskAllocator* Func_6158a0(CEvent* e, CPedGroup* g, CPed* p); // 0x6158a0
class CTaskAllocator* Func_615ac0(CPedGroup* g, CPed* o, CPed* p, bool b);          // 0x615ac0
class CTaskAllocator* Func_615d70(CPedGroup* g, CPed* o, CPed* p);                  // 0x615d70
class CTaskAllocator* Func_615fd0(CPedGroup* g, CPed* o, CPed* p);                  // 0x615fd0
class CTaskAllocator* Func_616260(CPedGroup* g, CPed* o, CPed* p);                  // 0x616260
class CTaskAllocator* Func_616500(CPedGroup* g, CPed* o, CPed* p);                  // 0x616500
class CTaskAllocator* Func_616ee0(CEvent* e, CPedGroup* g, CPed* p); // 0x616ee0
class CTaskAllocator* Func_616fb0(CEvent* e, CPedGroup* g, CPed* p); // 0x616fb0
class CTaskAllocator* Func_6177b0(CEvent* e, CPedGroup* g, CPed* p); // 0x6177b0
class CTaskAllocator* Func_617930(CEvent* e, CPedGroup* g, CPed* p); // 0x617930
class CTaskAllocator* Func_617a20(CEvent* e, CPedGroup* g, CPed* p); // 0x617a20
class CTaskAllocator* Func_617aa0(CEvent* e, CPedGroup* g, CPed* p); // 0x617aa0
class CTaskAllocator* Func_617ba0(CEvent* e, CPedGroup* g, CPed* p); // 0x617ba0
class CTaskAllocator* Func_617cd0(CEvent* e, CPedGroup* g, CPed* p); // 0x617cd0
