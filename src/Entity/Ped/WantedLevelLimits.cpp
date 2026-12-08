// Boundary: unproven: wanted-level limit setter. The original calls 0x57afc0 from 0x57b660; it is a separate object from Wanted.cpp (found by inlining trial).
#include "Common.h"
#include "DataGlobals.h"

extern int gMaxChaos; // 0x940884

// 0x57afc0
void SetMaxWantedLevel(int level) {
    static const int chaos[7] = {0, 0x73, 0x16d, 0x36b, 0x708, 0xdac, 0x1af4};
    if ((unsigned)level <= 6) {
        g_940880 = level;
        gMaxChaos = chaos[level];
    }
}
