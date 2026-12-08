// Boundary: unproven: the original calls 0x5d4b30 from 0x5d4b60 (CAudioEngine::Initialise); it is a separate object from AudioInitialise.cpp (found by inlining trial).
#include "AEPoliceScannerState.h"

// 0x5d4b30
void InitialisePoliceScannerState() {
    g_bf1304 = 0.0f;
    g_bf135c = 0;
    g_bf1309 = 0;
    g_bf1358 = 0;
    g_bf1354 = 0;
    gScannerCurrentReport = 0;
}
