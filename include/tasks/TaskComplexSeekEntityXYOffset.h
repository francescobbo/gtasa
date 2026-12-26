#pragma once
#include "tasks/TaskComplexSeekEntity.h"

// RTTI, vtable 0x8bad2c. The offset expands the calculator by 12 bytes.
typedef CTaskComplexSeekEntity<CEntitySeekPosCalculatorXYOffset> CTaskComplexSeekEntityXYOffset;
typedef char CTaskComplexSeekEntityXYOffset_size_check[sizeof(CTaskComplexSeekEntityXYOffset) == 0x58 || sizeof(void*) != 4 ? 1 : -1];
