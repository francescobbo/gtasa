#pragma once
#include "BaseModelInfo.h"
#include "TimeInfo.h"
class CLodTimeModelInfo : public CLodAtomicModelInfo { // vtable 0x8a588c
public:
    CLodTimeModelInfo();              // 0x4cf700
    virtual ~CLodTimeModelInfo();     // 0x4cf740 (scalar deleting dtor 0x4d0400)
    char GetModelType();              // 0x4cf720
    CTimeInfo* GetTimeInfo();              // 0x4cf730
    CTimeInfo m_timeInfo;             // +0x24 (ctor 0x4cf700 sets its other-model short -1)
};
typedef char CLodTimeModelInfo_size_check[sizeof(CLodTimeModelInfo) == 0x28 || sizeof(void*) != 4 ? 1 : -1];
