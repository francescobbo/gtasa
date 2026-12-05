#pragma once
// The shelter attractor's offsets (filled by 0x60b1c0): a std::vector<CVector> as the original keeps it
// (MSVC 2010: first, last, end, then the empty allocator at +0xc).
#include <vector>
#include "Vector.h"
extern std::vector<CVector> g_c9672c; // 0xc9672c
