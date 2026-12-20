#pragma once
struct CCoverPoint;
class CEntity;

// Static-only class: only its static functions are declared (names: Android symbols).

class CCover {
public:
    static unsigned char DoesCoverPointStillProvideCover(CCoverPoint* rec, float x, float y, float z); // 0x638730
    static CCoverPoint* FindAndReserveCoverPoint(CEntity* param_1, float* param_2, char param_3); // 0x638c60
    static bool FindCoordinatesCoverPoint(CCoverPoint* r, CEntity* who, float* from, float* out); // 0x638f60
};
