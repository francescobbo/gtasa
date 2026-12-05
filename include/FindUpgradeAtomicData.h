#pragma once
// The data block of the upgrade-atomic search callback (Vehicle.cpp, 0x70d270 and its callers): the kind to
// match in and the atomic found so far. The layout is what the callback and its callers read and write.
struct FindUpgradeAtomicData {
    int kind;
    void* found;
};
