#pragma once
#include "Automobile.h"
#include "RideAnimData.h"

class CQuadBike : public CAutomobile { // vtable 0x8bd2ac
public:
    static void operator delete(void* p) { VehicleDelete(p); } // vehicle pool, including deleting dtor
    CQuadBike(int model, int createdBy);                              // 0x7032e0
    ~CQuadBike();                                                     // 0x702b60
    void* GetRideAnimData();
    void ResetSuspension();
    void ProcessSuspension();
    void SetupSuspensionLines();
    void Fix();
    void SetupDamageAfterLoad();
    void ProcessDrivingAnims(CPed*, unsigned char);
    virtual void ProcessControl();       // 0x702bf0 (slot 10)
    virtual void ProcessControlInputs(int param_2); // 0x702f70 (slot 24)
    virtual bool ProcessAI(int* flags);  // 0x703420 (slot 66; the argument is reused as a float local)
    virtual void PreRender();                                                     // 0x703b50 (slot 17)
    // m_aCarNodes: CAutomobile (Automobile.h); the fields below follow the base (0x988)
    struct tBikeHandlingData* m_BikeHandling; // +0x988 (gBikeHandling_cb5964 entry; gta-reversed m_BikeHandling)
    CRideAnimData m_RideAnimData; // +0x98c (0x1c bytes, see RideAnimData.h) (gta-reversed, by use)
    float field_9a8;         // +0x9a8
    float field_9ac;         // +0x9ac
    float field_9b0;         // +0x9b0
    float field_9b4;         // +0x9b4
    unsigned char m_QuadFlags; // +0x9b8 flags, bit 0 cleared by the ctor (gta-reversed, by use)
};
