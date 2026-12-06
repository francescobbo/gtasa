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

// A flying handling.cfg row ('$' lines of HANDLING.CFG: 0x5daeb0 stores 21 values at 4 * (k - 1), one after the other;
// 0x6f88f0 returns the row of vehicle ids 0xba..0xd1). Member names and order: gta-reversed tFlyingHandlingData
// (same order as the file's columns).
struct tFlyingHandlingData {
    int m_nVehicleId;       // +0x0
    float m_fThrust;        // +0x4
    float m_fThrustFallOff; // +0x8
    float m_fYaw;           // +0xc
    float m_fYawStab;       // +0x10
    float m_fSideSlip;      // +0x14
    float m_fRoll;          // +0x18
    float m_fRollStab;      // +0x1c
    float m_fPitch;         // +0x20
    float m_fPitchStab;     // +0x24
    float m_fFormLift;      // +0x28
    float m_fAttackLift;    // +0x2c
    float m_fGearUpR;       // +0x30
    float m_fGearDownL;     // +0x34
    float m_fWindMult;      // +0x38
    float m_fMoveRes;       // +0x3c
    CVector m_vecTurnRes;   // +0x40
    CVector m_vecSpeedRes;  // +0x4c
};
typedef char tFlyingHandlingData_size_check[sizeof(tFlyingHandlingData) == 0x58 || sizeof(void*) != 4 ? 1 : -1];

// A boat handling.cfg row ('%' lines: 0x5daeb0 stores the columns at the offsets of its table, the last column at +0x20).
// Member names and order: gta-reversed tBoatHandlingData. 0x516250 reads m_fLookLRBehindCamHeight.
struct tBoatHandlingData {
    int m_nVehicleId;               // +0x0
    float m_fThrustY;               // +0x4
    float m_fThrustZ;               // +0x8
    float m_fThrustAppZ;            // +0xc
    float m_fAqPlaneForce;          // +0x10
    float m_fAqPlaneLimit;          // +0x14
    float m_fAqPlaneOffset;         // +0x18
    float m_fWaveAudioMult;         // +0x1c
    float m_fLookLRBehindCamHeight; // +0x20
    CVector m_vecMoveRes;           // +0x24
    CVector m_vecTurnRes;           // +0x30
};
typedef char tBoatHandlingData_size_check[sizeof(tBoatHandlingData) == 0x3c || sizeof(void*) != 4 ? 1 : -1];
