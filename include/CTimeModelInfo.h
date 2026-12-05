#pragma once
#include "BaseModelInfo.h"
class CTimeModelInfo : public CAtomicModelInfo { // vtable 0x8a5844
public:
    char GetModelType();
    void* GetTimeInfo();
    int field_20; // +0x20 (the CTimeInfo: on, off, other model)
};
typedef char CTimeModelInfo_size_check[sizeof(CTimeModelInfo) == 0x24 || sizeof(void*) != 4 ? 1 : -1];
