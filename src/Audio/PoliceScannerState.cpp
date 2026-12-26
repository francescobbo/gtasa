// Original ownership is unresolved. Keep separate from AudioInitialise.cpp:
// combining them inlines this helper and removes the native call at 0x5d4d1d.
#include "AEPoliceScannerState.h"
#include "PoliceScannerState.h"

// 0x5d4b30
void InitialisePoliceScannerState() {
    gScannerVolumeOffset = 0.0f;
    gNextNewScannerDialogueTime = 0;
    gScannerDisabled = 0;
    gScannerPlaybackState = 0;
    gScannerPSControlling = 0;
    gScannerCurrentReport = 0;
}
