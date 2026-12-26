#pragma once
#include "BaseModelInfo.h"
#include "TimeInfo.h"
class CTimeModelInfo : public CAtomicModelInfo { // vtable 0x8a5844
public:
    CTimeModelInfo();                 // 0x4cf6b0
    virtual ~CTimeModelInfo();        // 0x4cf6f0 (scalar deleting dtor 0x4d03d0)
    char GetModelType();              // 0x4cf6d0
    CTimeInfo* GetTimeInfo();              // 0x4cf6e0
    CTimeInfo m_timeInfo;             // +0x20 on, off, other model (ctor 0x4cf6b0 sets the other model -1)
};
typedef char CTimeModelInfo_size_check[sizeof(CTimeModelInfo) == 0x24 || sizeof(void*) != 4 ? 1 : -1];
