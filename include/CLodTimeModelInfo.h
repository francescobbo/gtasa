#pragma once
#include "BaseModelInfo.h"
class CLodTimeModelInfo : public CLodAtomicModelInfo { // vtable 0x8a588c
public:
    char GetModelType();
    void* GetTimeInfo();
    int field_24; // +0x24 (the CTimeInfo; ctor 0x4cf700 sets its other-model short -1)
};
typedef char CLodTimeModelInfo_size_check[sizeof(CLodTimeModelInfo) == 0x28 || sizeof(void*) != 4 ? 1 : -1];
