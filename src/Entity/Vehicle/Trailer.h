#pragma once
#include "Automobile.h"

class CTrailer : public CAutomobile { // vtable 0x8bd3ec
public:
    // Static members: class and names from the Android symbols (addresses at the definitions).
    static float m_fTrailerSuspensionForce; // 0x94b4e8
    static float m_fTrailerDampingForce; // 0x94b4ec

    CTrailer(int model, int createdBy); // 0x7054c0
    virtual ~CTrailer();                // 0x704260 (the deleting destructor; the destructor body is inlined into it)
    void ResetSuspension();
    virtual void ProcessControl();                             // 0x703db0 (slot 11; was CTypedBulkView_703db0::Func_703db0)
    virtual void PreRender();                                  // 0x704c30 (slot 18; was CBranchBulkView_703db0::Func_704c30)
    virtual bool ProcessAI(int* flags);                        // 0x7046e0 (slot 66; was CBranchBulkView_703db0::Func_7046e0)
    virtual bool GetTowHitchPos(CVector* outPos, bool checkModelInfo, CVehicle* towedBy); // 0x703f90 (slot 59)
    virtual bool BreakTowLink();                               // 0x704090 (slot 62)
    void ScanForTowLink();                                        // 0x704110 (was CBranchBulkCall_704110::Call) (gta-reversed, by behaviour)
    virtual bool GetTowBarPos(CVector* outPos, bool checkModelInfo, CVehicle* towedBy);   // 0x704f10 (slot 60)
    virtual void SetupSuspensionLines();                       // 0x704290 (slot 48)
    virtual void ProcessSuspension();                          // 0x704800 (slot 70)
    virtual bool SetTowLink(CAutomobile* a0, int a1);                   // 0x704fa0 (slot 61; other, flag)
    virtual int ProcessEntityCollision(CEntity* other, CColPoint* colPoints);     // 0x705160 (slot 22)
    bool HasNoSupportLegs();                                        // 0x70a950 (Entity/Vehicle/VehicleRender.cpp)
    // CAutomobile (0x988 bytes) covers +0x4c4, +0x594 and +0x898: those are reached through this + offset
    CColPoint field_988[2]; // +0x988 two colpoints (the second loop of ProcessEntityCollision; Trailer.cpp)
    float field_9e0; // +0x9e0
    float field_9e4; // +0x9e4
    float field_9e8; // +0x9e8 (a float)
    float field_9ec; // +0x9ec
    float field_9f0; // +0x9f0
};
