#pragma once
#include <stddef.h>
#include "Vector.h"
#include "Transmission.h"
// Vehicle handling data (handling.cfg rows). Member names and order are gta-reversed's tHandlingData and
// tBikeHandlingData; the offsets were computed from its declarations (sizes 0xe0 and 0x40 there) and agree with
// every field CBike::ProcessControl (matched) reads: brake deceleration and bias, traction bias, suspension
// force and damping, and the bike's lean / wheelie / stoppie values. Fields no matched code reads yet are
// unverified.
struct tHandlingData {
    tHandlingData();                            // 0x6f84d0 (only constructs m_transmissionData)
    int m_nVehicleId;                           // +0x0
    float m_fMass;                              // +0x4
    float m_fMassRecpr;                         // +0x8
    float m_fTurnMass;                          // +0xc
    float m_fDragMult;                          // +0x10
    CVector m_vecCentreOfMass;                  // +0x14
    unsigned char m_nPercentSubmerged;          // +0x20
    float m_fBuoyancyConstant;                  // +0x24
    float m_fTractionMultiplier;                // +0x28
    CTransmission m_transmissionData;           // +0x2c
    float m_fBrakeDeceleration;                 // +0x94
    float m_fBrakeBias;                         // +0x98
    char m_bABS;                                // +0x9c
    float m_fSteeringLock;                      // +0xa0
    float m_fTractionLoss;                      // +0xa4
    float m_fTractionBias;                      // +0xa8
    float m_fSuspensionForceLevel;              // +0xac
    float m_fSuspensionDampingLevel;            // +0xb0
    float m_fSuspensionHighSpdComDamp;          // +0xb4
    float m_fSuspensionUpperLimit;              // +0xb8
    float m_fSuspensionLowerLimit;              // +0xbc
    float m_fSuspensionBiasBetweenFrontAndRear; // +0xc0
    float m_fSuspensionAntiDiveMultiplier;      // +0xc4
    float m_fCollisionDamageMultiplier;         // +0xc8
    unsigned m_nModelFlags;                     // +0xcc
    unsigned m_nHandlingFlags;                  // +0xd0
    float m_fSeatOffsetDistance;                // +0xd4
    unsigned m_nMonetaryValue;                  // +0xd8
    unsigned char m_nFrontLights;               // +0xdc
    unsigned char m_nRearLights;                // +0xdd
    unsigned char m_nAnimGroup;                 // +0xde
};
typedef char tHandlingData_size_check[sizeof(tHandlingData) == 0xe0 || sizeof(void*) != 4 ? 1 : -1];
typedef char tHandlingData_brake_check[offsetof(tHandlingData, m_fBrakeDeceleration) == 0x94 || sizeof(void*) != 4 ? 1 : -1];
typedef char tHandlingData_anim_check[offsetof(tHandlingData, m_nAnimGroup) == 0xde || sizeof(void*) != 4 ? 1 : -1];

struct tBikeHandlingData {
    int m_nVehicleId;         // +0x0
    float m_fLeanFwdCOM;      // +0x4
    float m_fLeanFwdForce;    // +0x8
    float m_fLeanBakCOM;      // +0xc
    float m_fLeanBakForce;    // +0x10
    float m_fMaxLean;         // +0x14
    float m_fFullAnimLean;    // +0x18
    float m_fDesLean;         // +0x1c
    float m_fSpeedSteer;      // +0x20
    float m_fSlipSteer;       // +0x24
    float m_fNoPlayerCOMz;    // +0x28
    float m_fWheelieAng;      // +0x2c
    float m_fStoppieAng;      // +0x30
    float m_fWheelieSteer;    // +0x34
    float m_fWheelieStabMult; // +0x38
    float m_fStoppieStabMult; // +0x3c
};
typedef char tBikeHandlingData_size_check[sizeof(tBikeHandlingData) == 0x40 || sizeof(void*) != 4 ? 1 : -1];

// A boat handling.cfg row (gta-reversed tBoatHandlingData). Only the fields the HANDLING.CFG angle conversions
// touch are declared (0x6f8860 / 0x6f87e0 turn the degrees of these into sines / radians); the size is not known here.
struct tBoatHandlingData {
    int m_nVehicleId;      // +0x0
    char pad_4[0x14 - 0x4];
    float field_14;        // +0x14 an angle: degrees in the file, a sine after 0x6f8860
    float field_18;        // +0x18 an angle: degrees in the file, radians after 0x6f8860
    char pad_1c[0x2c - 0x1c];
    float field_2c;        // +0x2c an angle: degrees in the file, a sine after 0x6f8860
    float field_30;        // +0x30 the same
};
