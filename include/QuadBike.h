#pragma once
#include "Automobile.h"
#include "RideAnimData.h"

class CQuadBike : public CAutomobile { // vtable 0x8bd2ac
public:
    static void operator delete(void* p) { VehicleDelete_71d2e0(p); } // vehicle pool, including deleting dtor
    CQuadBike(int model, int createdBy);                              // 0x7032e0
    ~CQuadBike();                                                     // 0x702b60
    void* GetRideAnimData();
    void Vfunc67();
    void Vfunc70();
    void SetupSuspensionLines();
    void Fix();
    void SetupDamageAfterLoad();
    void ProcessDrivingAnims(int, int);
    virtual void ProcessControl();       // 0x702bf0 (slot 10)
    virtual void ProcessControlInputs(int param_2); // 0x702f70 (slot 24)
    virtual bool Vfunc66(int* flags);    // 0x703420 (slot 66; the argument is reused as a float local)
    // kept for 0x703420 only: with CVector arguments (ApplyTurnForce) that function loses match (19.9% -> 18.2%)
    void Func_553a40(float fx, float fy, float fz, float px, float py, float pz); // 0x553a40
    virtual void PreRender();                                                     // 0x703b50 (slot 17)
    // m_aCarNodes: CAutomobile (Automobile.h); the fields below follow the base (0x988)
    int field_988;           // +0x988
    CRideAnimData field_98c; // +0x98c (0x1c bytes, see RideAnimData.h)
    float field_9a8;         // +0x9a8
    float field_9ac;         // +0x9ac
    float field_9b0;         // +0x9b0
    float field_9b4;         // +0x9b4
    unsigned char field_9b8; // +0x9b8 flags, bit 0 cleared by the ctor
};
