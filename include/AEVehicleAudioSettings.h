#pragma once
// Vehicle settings use a 0x24-byte stride/copy in v3.0 (0x5015e0 / initialisation).
// Field names follow the reference project; widths follow v3.0 accesses.
enum eVehicleAudioType {
    VEHICLE_AUDIO_CAR = 0,
    VEHICLE_AUDIO_BIKE,
    VEHICLE_AUDIO_BICYCLE,
    VEHICLE_AUDIO_BOAT,
    VEHICLE_AUDIO_HELICOPTER,
    VEHICLE_AUDIO_PLANE,
    VEHICLE_AUDIO_SEAPLANE,
    VEHICLE_AUDIO_ONE_GEAR,
    VEHICLE_AUDIO_TRAIN,
    VEHICLE_AUDIO_SPECIAL,
    VEHICLE_AUDIO_NONE
};
struct tVehicleAudioSettings {
    char VehicleAudioType; // +0x0
    char pad_1;
    short PlayerBank; // +0x2
    short DummyBank;  // +0x4
    unsigned char BassSetting; // +0x6 (CVehicle::SetVehicleUpgradeFlags / 0x44a000 pass it by reference as an unsigned char)
    char pad_7;
    float BassFactor;  // +0x8
    float EnginePitch; // +0xc
    char HornType;     // +0x10, byte sound ID in v3.0
    char pad_11[3];
    float HornPitch;              // +0x14
    char DoorType;                // +0x18
    char EngineUpgrade;           // +0x19
    char RadioStation;            // +0x1a
    char RadioType;               // +0x1b
    char VehicleAudioTypeForName; // +0x1c
    char pad_1d[3];
    float EngineVolumeOffset; // +0x20
};
typedef char tVehicleAudioSettings_size_check[sizeof(tVehicleAudioSettings) == 0x24 || sizeof(void*) != 4 ? 1 : -1];
