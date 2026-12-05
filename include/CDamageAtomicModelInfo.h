#pragma once
#include "BaseModelInfo.h"
class CDamageAtomicModelInfo : public CAtomicModelInfo { // vtable 0x8a57b4
public:
    CDamageAtomicModelInfo();            // 0x4cf610
    virtual ~CDamageAtomicModelInfo();   // 0x4cf640 (scalar deleting dtor 0x4d0370)
    void* AsDamageAtomicModelInfoPtr();  // 0x4cf630
    // kept: CBaseModelInfo::Init() here gets inlined (0x4ce850 loses match); the original calls 0x4ceaf0
    void Func_4ceaf0(); // 0x4ceaf0
    void Init();                         // 0x4ce850
    void SetDamagedAtomic(char* atomic); // 0x4ce870
    void* CreateInstanceMat(int matrix); // 0x4ce8c0
    char* CreateInstance();              // 0x4ce910
    void DeleteRwObject();               // 0x4ce980
    char* m_pDamagedAtomic;              // +0x20 (gta-reversed name)
};
typedef char CDamageAtomicModelInfo_size_check[sizeof(CDamageAtomicModelInfo) == 0x24 || sizeof(void*) != 4 ? 1 : -1];
