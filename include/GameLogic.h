#pragma once
// Game logic statics (name: CGameLogic in the Android source).
class CGameLogic {
public:
    // Static members: class and names from the Android symbols (addresses at the definitions).
    static unsigned char GameState; // 0x9e2307

    __declspec(noinline) static int IsCoopGameGoingOn(); // 0x444000 both player peds exist; the original calls it (not inlined)
};

// Defined in GameLogic.cpp
struct CVector;
class CPed;
void CGameLogic_PassTime(int minutes); // 0x444150
float TrainScriptProximity(CVector position, CVector velocity, char bothDirections, CVector* out); // 0x444580
bool IsPlayerAllowedToGoInThisDirection(CPed* ped, CVector dir, float f); // 0x444bb0
char IsOtherPlayerPed(const CPed* ped); // 0x444dd0
extern int gGameLogicState; // 0x9e2358
bool SkipCanBeActivated(); // 0x444250
