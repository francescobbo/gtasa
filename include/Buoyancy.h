#pragma once
// CBuoyancy (RTTI-less; the global at 0xcac938 is the one object, its methods get it as ecx).
// Method and field names from gta-reversed's cBuoyancy, checked against our bodies: the water level at +0x64,
// the buoyancy constant at +0x6c, the in-water flag at +0x98, the boat flag at +0xba and the matrix copy at +0xc
// are the same; the +0x58 vector is the argument of 0x6f6c60 / 0x6f6d20 (0x6f7440 passes this+0x58).
#include "Vector.h"
#include "Matrix.h"
class CPhysical;
class CVehicle;
enum tWaterLevel { // names from gta-reversed
    COMPLETELY_ABOVE_WATER = 0,
    COLLIDING_WITH_WATER = 1,
    COMPLETELY_UNDER_WATER = 2
};
class CBuoyancy {
public:
    CVector m_vecPos;            // +0x0 the entity's position
    CMatrix m_EntityMatrix;      // +0xc a copy of the entity's matrix (0x5b1e10)
    unsigned pad_54;             // +0x54
    CVector m_vecInitialZPos;    // +0x58
    float m_fWaterLevel;         // +0x64 (GetWaterLevel writes it)
    float field_68;              // +0x68
    float m_fBuoyancy;           // +0x6c
    CVector m_vecBoundingMax;    // +0x70 (0x6f6fe0 copies the collision box here, then adjusts it)
    CVector m_vecBoundingMin;    // +0x7c
    float m_fNumCheckedPoints;   // +0x88 (+1 per point in 0x6f6de0)
    unsigned field_8c;           // +0x8c
    unsigned field_90;           // +0x90
    unsigned field_94;           // +0x94
    bool m_bInWater;             // +0x98
    unsigned char field_99;      // +0x99
    unsigned char field_9a;      // +0x9a
    unsigned char field_9b;      // +0x9b
    CVector m_vecCenterOffset;   // +0x9c offset from the min bounding to the centre
    CVector m_vecNormalizedCenterOffset; // +0xa8
    unsigned field_b4;           // +0xb4
    bool m_bFlipUnknVector;      // +0xb8 (read by 0x6f6de0)
    unsigned char field_b9;      // +0xb9
    bool m_bProcessingBoat;      // +0xba
    unsigned char field_bb;      // +0xbb
    float m_fEntityWaterImmersion; // +0xbc
    CVector m_vecTurnPoint;      // +0xc0
    unsigned field_cc;           // +0xcc

    // Tuning data (names: the Android build's Floater.cpp; the values and addresses are the exe's).
    static float fVolMultiplier;                    // 0x94a6f0 the per-sample volume weight (set per grid cell by ProcessBuoyancyBoat)
    static float fBoatVolumeDistribution[3][3];     // 0x94a6f4 default boats
    static float fBoatVolumeDistributionCat[3][3];  // 0x94a718 (no reader in the exe's code so far)
    static float fBoatVolumeDistributionSail[3][3]; // 0x94a73c
    static float fBoatVolumeDistributionDinghy[3][3]; // 0x94a760
    static float fBoatVolumeDistributionSpeed[3][3]; // 0x94a784
    static float fRemainingSlice;                   // 0xcac910 (SimpleSumBuoyancyData's function statics, see Buoyancy.cpp)
    static float fFraction;                         // 0xcac914
    static float AverageOfWaterLevel[3];            // 0xcac918
    static float fThisVolume;                       // 0xcac924
    static unsigned int AverageOfWaterLevelGuard;   // 0xcac928
    static float BOAT_BUOYANCY_DAMPING;             // 0x94a7a8 (no reader in the exe's code so far)

    bool ProcessBuoyancy(CPhysical* entity, float fBuoyancy, CVector* vecTurnPoint, CVector* vecForce); // 0x6f8240
    bool ProcessBuoyancyBoat(CVehicle* vehicle, float fBuoyancy, CVector* vecTurnPoint, CVector* vecForce, bool bUnderwater); // 0x6f7440
    bool CalcBuoyancyForce(CPhysical* entity, CVector* vecTurnPoint, CVector* vecForce);                // 0x6f6b60
    void PreCalcSetup(CPhysical* entity, float fBuoyancy);                                              // 0x6f6fe0
    void AddSplashParticles(CPhysical* entity, CVector vecFrom, CVector vecTo, CVector vecSplashDir, unsigned char bReduceParticleSize); // 0x6f78a0 (ret 0x2c)
    void SimpleCalcBuoyancy(CPhysical* entity);                                                         // 0x6f7eb0
    float SimpleSumBuoyancyData(CVector* vecPointRelativeToSurface, tWaterLevel ePointState);           // 0x6f6de0 (ret 8)
    void FindWaterLevel(const CVector* vecInitialZPos, CVector* outVecOffset, tWaterLevel* outInWaterState);                        // 0x6f6c60 (ret 0xc)
    void FindWaterLevelNorm(const CVector* vecInitialZPos, CVector* outVecOffset, tWaterLevel* outInWaterState, CVector* outVecNormal); // 0x6f6d20 (ret 0x10)
};
typedef char CBuoyancy_size_check[sizeof(CBuoyancy) == 0xd0 || sizeof(void*) != 4 ? 1 : -1];
extern CBuoyancy gBuoyancy; // 0xcac938 (defined in Buoyancy.cpp)
