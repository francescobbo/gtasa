#pragma once
#include "BaseModelInfo.h"
class CDamageAtomicModelInfo : public CAtomicModelInfo { // vtable 0x8a57b4
public:
    CDamageAtomicModelInfo();            // 0x4cf610
    virtual ~CDamageAtomicModelInfo();   // 0x4cf640 (scalar deleting dtor 0x4d0370)
    CDamageAtomicModelInfo* AsDamageAtomicModelInfoPtr();  // 0x4cf630
    void Init();                         // 0x4ce850
    void SetDamagedAtomic(RpAtomic* atomic); // 0x4ce870
    RpClump* CreateInstanceMat(RwMatrix* matrix); // 0x4ce8c0
    RwObject* CreateInstance();              // 0x4ce910
    void DeleteRwObject();               // 0x4ce980
    struct RpAtomic* m_pDamagedAtomic;              // +0x20 (gta-reversed name)
};
typedef char CDamageAtomicModelInfo_size_check[sizeof(CDamageAtomicModelInfo) == 0x24 || sizeof(void*) != 4 ? 1 : -1];
