#pragma once
#include "Transmission.h"
class CVehicle;
// Per-frame block built by 0x50da40 and consumed by the vehicle playback methods.
// v3.0 offsets agree with the reference tVehicleParams; no constructor/default clearing.
enum eVehicleAudioEngineState {
    VEHICLE_ENGINE_OFF = 0,
    VEHICLE_ENGINE_DUMMY_IDLE,
    VEHICLE_ENGINE_DUMMY_CRUISE,
    VEHICLE_ENGINE_PLAYER_ACCELERATING,
    VEHICLE_ENGINE_PLAYER_WHEEL_SPIN,
    VEHICLE_ENGINE_PLAYER_CRUISE,
    VEHICLE_ENGINE_PLAYER_IDLE,
    VEHICLE_ENGINE_PLAYER_REVERSE,
    VEHICLE_ENGINE_PLAYER_REVERSE_OFF,
    VEHICLE_ENGINE_PLAYER_FAILED_ACCELERATION,
    VEHICLE_ENGINE_RESTART_AFTER_EXIT // inferred role of the state-10 exit sentinel
};
struct tVehicleAudioParams {
    int SpecificVehicleType; // +0x0
    int BaseVehicleType;     // +0x4
    char IsDistCalculated;   // +0x8
    char pad_9[3];
    float DistSq;                // +0xc
    CVehicle* Vehicle;           // +0x10
    CTransmission* Transmission; // +0x14
    int ModelIndexMinusOffset;   // +0x18
    float Speed;                 // +0x1c
    short ThisAccel;             // +0x20, 0..255
    short ThisBrake;             // +0x22, 0..255
    float AbsSpeed;              // +0x24
    float ZOverSpeed;            // +0x28
    float SpeedRatio;            // +0x2c
    float* GasPedalAudioRevs;    // +0x30
    float PrevSpeed;             // +0x34
    unsigned char RealGear;      // +0x38
    char IsHandbrakeOn;          // +0x39
    char pad_3a[2];
    float RealRevsRatio;                  // +0x3c
    float WheelSpin;                      // +0x40
    short NumGears;                       // +0x44
    char NumDriveWheelsOnGround;          // +0x46
    char NumDriveWheelsOnGroundLastFrame; // +0x47
    int* WheelState;                      // +0x48
};
typedef char tVehicleAudioParams_size_check[sizeof(tVehicleAudioParams) == 0x4c || sizeof(void*) != 4 ? 1 : -1];
