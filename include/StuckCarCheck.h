#pragma once
#include "Vector.h"
class CVehicle;

// One watched car of the script stuck-car check. Names from gta-reversed (tStuckCar), correlated by the
// behaviour of Process (0x46a790), AddCarToCheck (0x46aad0) and the reset functions below.
struct tStuckCar {
    int m_CarHandle;               // +0x0 (-1: free slot)
    CVector m_LastPos;             // +0x4
    unsigned m_LastChecked;        // +0x10 game time of the last position check
    float m_StuckRadius;           // +0x14 the car counts as stuck when it moved less than this
    unsigned m_CheckTime;          // +0x18 ms between two checks
    unsigned char m_CarStuck;      // +0x1c
    unsigned char m_WarpCar;       // +0x1d master switch of the warps below
    unsigned char m_WarpIfStuck;   // +0x1e
    unsigned char m_WarpIfFlipped; // +0x1f
    unsigned char m_WarpIfInWater; // +0x20
    signed char m_NumberOfNodesToCheck; // +0x21 (negative: warp to the car's own path node)
    char pad_22[2];
};
typedef char tStuckCar_size_check[sizeof(tStuckCar) == 0x24 || sizeof(void*) != 4 ? 1 : -1];

// Script stuck-car records, sixteen slots. Method names from gta-reversed (CStuckCarCheck).
struct CStuckCarCheck {
    void Process();                                                  // 0x46a790
    tStuckCar* ResetArrayElement(unsigned short index);              // 0x4688a0
    void Init();                                                     // 0x468900 every slot reset
    bool AttemptToWarpVehicle(CVehicle* vehicle, CVector* pos, float heading); // 0x468960
    void RemoveCarFromCheck(int handle);                             // 0x468a80
    char HasCarBeenStuckForAWhile(int handle);                       // 0x468af0
    void ClearStuckFlagForCar(int handle);                           // 0x468b30
    char IsCarInStuckCarArray(int handle);                           // 0x468b60
    void AddCarToCheck(int handle, float stuckRadius, unsigned int time, char warpCar, char stuck, char flipped,
                       char inWater, signed char numberOfNodesToCheck); // 0x46aad0

    tStuckCar m_aStuckCars[16];
};
typedef char CStuckCarCheck_size_check[sizeof(CStuckCarCheck) == 0x240 || sizeof(void*) != 4 ? 1 : -1];

extern CStuckCarCheck gStuckCars; // 0xb08408 (CTheScripts::StuckCars in gta-reversed)
