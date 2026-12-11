// Original ownership is unresolved. Keep separate from AudioInitialise.cpp:
// combining them inlines this helper and removes the native call at 0x5d4d1d.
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
