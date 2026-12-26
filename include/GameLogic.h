#pragma once
// Game logic statics.
class CGameLogic {
public:
  // Static members: addresses at the definitions.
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

// declared for the units that call them (tools/declhome.py --move)
class CPlayerPed;
struct CVehiclePoolSlot;
extern char gLimitPlayerDistance;                                               // 0x9146a2
extern float gTwoPlayerMaxDistance;                                              // 0x9146a4
extern char gScriptCoopGameGoingOn;           // 0x9e2306
extern int gNumAfterDeathStartPoints;                                       // 0x9e230c
extern int gAfterDeathStartPointOrientations[16]; // 0x9e2310
extern char g_9e2366_562;                                           // 0x9e2366
void CheckRestrictedAreas(char a);                     // 0x444410
void Func_443e90();               // 0x443e90
void Func_443ef0(int param_1, float param_2, float param_3, float param_4);                           // 0x443ef0
int Func_4448b0(CVector v);           // 0x4448b0 (1: gang territory)
void Func_4456e0(char a0);                                                            // 0x4456e0
void InitAtStartOfGame();                        // 0x443e60
bool IsSkipWaitingForScriptToFadeIn(); // 0x444340
void Remove2ndPlayerIfPresent();                                                                      // 0x444030
void ResetGameLogicState(char keep);                                                                                                                                         // 0x4441f0
void ResetStuffUponResurrection();               // 0x4457c0
void RestorePedsWeapons(CPlayerPed* ped);                                                             // 0x444ac0
void SortOutStreamingAndMemory(CVector* pos, float heading);                                          // 0x4440c0
void UpdateGameLogic();                          // 0x445920
void UpdateSkip();                                                                                    // 0x445230 (defined below)

// declared for the units that call them (tools/declhome.py --move)
class CPlayerPed;
struct CVehiclePoolSlot;
void RestorePlayerStuffDuringResurrection(CPlayerPed* ped, float x, float y, float z, float heading); // 0x444e10
void SetUpSkip(CVector pos, float heading, unsigned char flag, CVehiclePoolSlot* veh, char arg7);                          // 0x445170
