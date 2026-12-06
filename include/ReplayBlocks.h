#pragma once
#include "CompressedMatrix.h"
#include "Matrix.h"
// The vehicle blocks of the replay buffer (0x45f3e0 unit; names from gta-reversed, layouts proven by the Store / Restore code).
class CAutomobile;
class CHeli;
class CPlane;
class CBike;
class CVehicle;
class CTrain;
// A vehicle replay record (0x34 bytes; type byte 0 = 1 automobile, 0x10 heli, 0x11 plane, 0x12 train). Layout proven by
// StoreVehicle below; names from gta-reversed's tReplayVehicleBlock, paired by offset. The heli / plane / train
// records extend it (tReplayHeliBlock / tReplayPlaneBlock / tReplayTrainBlock).
struct tReplayVehicleBlock {
    void StoreVehicle(CVehicle* v, int index);  // 0x45fdc0
    void StoreAutomobile(CVehicle* v, int index); // 0x4605c0
    void ExtractVehicleUpdateData(CAutomobile* v, float a1); // 0x460120 restores the vehicle from this record, blended by a1 (v may be any vehicle type) (gta-reversed, by behaviour)
    void Func_4605d0(CAutomobile* v, float a1); // 0x4605d0
    unsigned char type;                         // +0x0
    unsigned char poolRef;                      // +0x1
    unsigned char health;                       // +0x2
    unsigned char gasPedal;                     // +0x3
    CCompressedMatrix matrix;                   // +0x4 compressed matrix
    unsigned char angleDoorLF;                  // +0x18
    unsigned char angleDoorRF;                  // +0x19
    short modelId;                              // +0x1a (read and written as a signed short: StoreVehicle, unit_45f3e0.cpp)
    unsigned panels;                            // +0x1c
    signed char vecMoveSpeed[3];                // +0x20
    signed char steerAngle;                     // +0x23
    signed char wheelsSuspensionCompression[4]; // +0x24
    signed char wheelRotation[4];               // +0x28
    unsigned char doorStatus;                   // +0x2c
    unsigned char primaryColor;                 // +0x2d
    unsigned char secondaryColor;               // +0x2e
    unsigned char physicalFlags;                // +0x2f
    unsigned char vehicleSubType;               // +0x30
    unsigned char vehicleType;                  // +0x31
    char pad_32[2];
};
typedef char tReplayVehicleBlock_size_check[sizeof(tReplayVehicleBlock) == 0x34 || sizeof(void*) != 4 ? 1 : -1];
// The bike record (0x38 bytes; type 0xf) and the BMX record (the same layout, type 2); names from gta-reversed's
// tReplayBikeBlock / tReplayBmxBlock (MakeBikeUpdateData / ExtractBikeUpdateData and the Bmx pair).
struct tReplayBikeBlock : tReplayVehicleBlock {
    void MakeBikeUpdateData(CBike* v, int index);      // 0x4605f0
    void ExtractBikeUpdateData(CBike* v, float interp); // 0x460650
    signed char animLean;                              // +0x34
    signed char steerAngle;                            // +0x35
    char pad_36[2];
};
struct tReplayBmxBlock : tReplayVehicleBlock {
    void MakeBmxUpdateData(CBike* v, int index);       // 0x4606d0
    void ExtractBmxUpdateData(CBike* v, float interp);  // 0x460730
    signed char animLean;                              // +0x34
    signed char steerAngle;                            // +0x35
    char pad_36[2];
};
typedef char tReplayBikeBlock_size_check[sizeof(tReplayBikeBlock) == 0x38 || sizeof(void*) != 4 ? 1 : -1];
typedef char tReplayBmxBlock_size_check[sizeof(tReplayBmxBlock) == 0x38 || sizeof(void*) != 4 ? 1 : -1];
struct tReplayHeliBlock : tReplayVehicleBlock {
    void Func_460810(CHeli* v, int index); // 0x460810 (heli)
    void Func_460840(CHeli* v, float a1); // 0x460840
    float rotorSpeed;                     // +0x34
};
struct tReplayPlaneBlock : tReplayVehicleBlock {
    void Func_4607b0(CPlane* v, int index); // 0x4607b0 (plane)
    void Func_4607e0(CPlane* v, float a1); // 0x4607e0
    float propSpeed;                       // +0x34
    float field_38;                        // +0x38
};
struct tReplayTrainBlock : tReplayVehicleBlock {
    void StoreTrain(CTrain* v, int index);        // 0x461360
    void ExtractTrainUpdateData(CTrain* param_2, float param_3); // 0x461410 (replays the record onto the vehicle) (gta-reversed, by behaviour)
    float trainSpeed;                             // +0x34
    float currentRailDistance;                    // +0x38
    float length;                                 // +0x3c
    int prevCarriageRef;                          // +0x40 (StoreTrain, which matches, stores it as int)
    int nextCarriageRef;                          // +0x44
    unsigned char trackId;                        // +0x48
    char pad_49[3];
};
typedef char tReplayTrainBlock_size_check[sizeof(tReplayTrainBlock) == 0x4c || sizeof(void*) != 4 ? 1 : -1];
// The ped's animations as a replay record keeps them (0x14 bytes, written by 0x45f6d0, read by 0x45fb50): the main
// one, then two more (the second one's blend and the partial one's) with the same 6 bytes each.
struct tReplayAnimSlot {
    unsigned short animId;           // +0x0
    unsigned char time;     // +0x2 currentTime * 63.75
    unsigned char speed;    // +0x3 speed * 85
    unsigned char blend;    // +0x4 blend * 127.5
    unsigned char groupId;  // +0x5
};
struct tReplayAnimState {
    unsigned short animId;                // +0x0 (3 = the idle animation when the ped has none)
    unsigned char time;          // +0x2 currentTime * 63.75
    unsigned char speed;         // +0x3 speed * 85
    unsigned char groupId;       // +0x4
    char pad_5;
    tReplayAnimSlot second;      // +0x6
    tReplayAnimSlot partial;     // +0xc
    char pad_12[2];
};
typedef char tReplayAnimState_size_check[sizeof(tReplayAnimState) == 0x14 || sizeof(void*) != 4 ? 1 : -1];
// A ped replay record (0x34 bytes, type 4), written by RecordPed_460fb0 (0x460fb0); name and field names from
// gta-reversed's tReplayPedUpdateBlock, paired by offset and by the CPed fields the writer reads.
struct tReplayPedUpdateBlock {
    unsigned char type;                   // +0x0
    unsigned char poolRef;                // +0x1
    signed char heading;                  // +0x2
    unsigned char vehicleIndex;           // +0x3 pool index + 1 of the ped's vehicle, 0 = none
    tReplayAnimState animState;           // +0x4 (0x45f6d0)
    CCompressedMatrix matrix;             // +0x18 compressed matrix
    short weaponModel;                    // +0x2c
    unsigned short animGroup;             // +0x2e
    unsigned char contactSurfaceBrightness; // +0x30
    struct {
        unsigned char isTalking : 1, stillOnValidPoly : 1, usesCollision : 1;
    } flags;                              // +0x31 (bit-field stores give the original's xor/and/xor)
    char pad_32[2];
};
typedef char tReplayPedUpdateBlock_size_check[sizeof(tReplayPedUpdateBlock) == 0x34 || sizeof(void*) != 4 ? 1 : -1];

// Other replay records (layouts from the cases of 0x463c50, which reads them).
struct tReplayClockBlock { // type 6, 4 bytes (0x462de0 writes the game clock; sizes from 0x460eb0)
    unsigned char type, hours, minutes;
    char pad_3;
};
struct tReplayWeatherBlock { // type 7, 8 bytes
    unsigned char type, oldWeather, newWeather;
    char pad_3;
    float interp; // +0x4
};
struct tReplayTimeMsBlock { // type 9, 8 bytes
    unsigned char type;
    char pad_1[3];
    unsigned int timeMs; // +0x4
};
struct tReplayCameraBlock { // type 0xc, 0x10 bytes
    unsigned char type;
    char pad_1[3];
    int field_4;   // +0x4
    float field_8; // +0x8
    unsigned char area, flags; // +0xc, +0xd
};
struct tReplayCameraFrameBlock { // type 5, 0x5c bytes: the camera matrix and the player position (RecordThisFrame 0x462de0 writes it)
    unsigned char type;
    unsigned char remoteVehicle; // +0x1 the player controls a remote vehicle
    char pad_2[2];
    CMatrix matrix;              // +0x4
    float playerX, playerY, playerZ; // +0x4c
    float underwaterness;        // +0x58
};
typedef char tReplayCameraFrameBlock_size_check[sizeof(tReplayCameraFrameBlock) == 0x5c || sizeof(void*) != 4 ? 1 : -1];
struct tReplayRemoveBlock { // type 0xd / 0xe, 4 bytes
    unsigned char type;
    char pad_1;
    short index; // +0x2
};
