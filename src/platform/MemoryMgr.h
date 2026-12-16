#pragma once

// Defined in MemoryMgr.cpp
void* RwMalloc(size_t size, unsigned int hint); // 0x778660 (rw_api.h: RwUInt32 hint)
void RwFree(void* p); // 0x778680
