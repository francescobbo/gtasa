#pragma once
// The real-time shadow manager at 0xcdb260 (name: the per-unit copy CRealTimeShadowManager_745 in unit_73eab0.cpp, which has its
// Init/Update/Shutdown). Only what other units call is declared here; unit_73eab0.cpp still has its own full copy.
class CRealTimeShadowManager {
public:
    // 0x745190 (ecx = the manager, the argument = a CRealTimeShadow): when initialised, clears the owner's
    // shadow pointer (+0x134) and the shadow's owner. Defined in unit_73eab0.cpp (as CShadowOwner_745::Detach).
    void Func_745190(int shadow); // 0x745190
    char initialised;             // +0x0
};
extern CRealTimeShadowManager gRealTimeShadows; // 0xcdb260
