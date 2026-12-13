// Boundary: unproven: wanted-level limit setter. The original calls 0x57afc0 from 0x57b660; it is a separate object from Wanted.cpp (found by inlining trial).
#include "Common.h"
#include "DataGlobals.h"

extern int gMaxChaos; // 0x940884

// 0x57afc0
void SetMaxWantedLevel(int level) {
    // the original emits the case 0 body last, sharing the epilogue (case order in source sets the layout)
    switch (level) {
    case 1: g_940880 = 1; gMaxChaos = 0x73; break;
    case 2: g_940880 = 2; gMaxChaos = 0x16d; break;
    case 3: g_940880 = 3; gMaxChaos = 0x36b; break;
    case 4: g_940880 = 4; gMaxChaos = 0x708; break;
    case 5: g_940880 = 5; gMaxChaos = 0xdac; break;
    case 6: g_940880 = 6; gMaxChaos = 0x1af4; break;
    case 0: g_940880 = 0; gMaxChaos = 0; break;
    }
}
