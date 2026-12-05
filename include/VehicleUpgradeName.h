#pragma once
// name inferred from behaviour: a model name prefix and the upgrade slot id it selects (CBaseModelInfo::
// SetupVehicleUpgradeFlags, 0x4ce530, walks two static tables of these). Not a class: an entry of a const table.
struct VehicleUpgradeName {
    const char* prefix; // +0x0
    int id;             // +0x4
};
typedef char VehicleUpgradeName_size_check[sizeof(VehicleUpgradeName) == 0x8 || sizeof(void*) != 4 ? 1 : -1];
