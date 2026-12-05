#pragma once
// CFormation: a static class (gta-reversed's name and member names; their addresses do not apply) that spreads a group
// of peds over points or entities: the destinations it hands out are in the globals at 0xca6e30-0xca70b4, the code is
// the unit row 0x6c7ba2-0x6c9550 (src/unit_6c7ba2.cpp).
#include "Vector.h"
#include "PedList.h"
#include "PointList.h"
class CPed;
class CEntity;
class CMatrix;

class CFormation {
public:
    static int m_aFinalPedLinkToDestinations[8]; // 0xca6e30 per ped of m_Peds: the index of its point / entity (-1: none)
    static int m_aPedLinkToDestinations[8];      // 0xca6e50 the same for the distribution being tried (scratch of 0x6c8ad0)
    static CPointList m_Destinations;            // 0xca6e78 the points to share out
    static CPedList m_DestinationPeds;           // 0xca6fb8 the entities to share out (0x6c9090)
    static CPedList m_Peds;                      // 0xca7038 the peds being placed

    static void ReturnTargetPedForPed(CPed* ped, CPed** out);                                                 // 0x6c7ea0
    static bool ReturnDestinationForPed(CPed* ped, CVector* out);                                             // 0x6c7ef0
    static void FindCoverPointsBehindBox(CPointList* out, float x, float y, float z, CMatrix* m, CVector* unused, CVector* a, CVector* b, float maxDist); // 0x6c7f50
    static void GenerateGatherDestinations(CPedList* list, CPed* ped);                                        // 0x6c85e0
    static void GenerateGatherDestinations_AroundCar(CPedList* list, CEntity* veh);                           // 0x6c8750
    static void DistributeDestinations(CPedList* peds);                                                       // 0x6c8ad0
    static void DistributeDestinations_CoverPoints(CPedList* peds, float x, float y, float z);                // 0x6c8eb0
    static void DistributeDestinations_PedsToAttack(CPedList* peds);                                          // 0x6c9090
    static void FindCoverPoints(float x, float y, float z, float maxDist);                                    // 0x6c9260
};
