#pragma once
// Ride-animation state of a two-wheeler (CBike +0x640, CQuadBike +0x98c). Names and the 0x1c layout are
// gta-reversed's CRideAnimData (RideAnimData.h, VALIDATE_SIZE 0x1c); the ctor 0x70a970 zeroes exactly
// these 0x1c bytes (int at +0, six floats at +0x4..+0x18), so the layout is proved by the asm.
struct CRideAnimData {
    CRideAnimData();        // 0x70a970 (body in its owner unit)
    ~CRideAnimData();       // 0x70a990
    int animGroup;          // +0x0 assoc group id (CQuadBike sets it to 10)
    float barSteerAngle;    // +0x4
    float leanAngle;        // +0x8
    float desiredLeanAngle; // +0xc
    float leanFwd;          // +0x10
    float animLeanLeft;     // +0x14
    float animLeanFwd;      // +0x18
};
typedef char CRideAnimData_size_check[sizeof(CRideAnimData) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
