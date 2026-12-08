// stdlib.h with MSVC's RAND_MAX: the executable's rand is MSVC's generator (platform/runtime.cpp), 15 bits
// (src/Plant/ProcObjectMan.cpp divides by RAND_MAX)
#pragma once
#include_next <stdlib.h>
#undef RAND_MAX
#define RAND_MAX 0x7fff
