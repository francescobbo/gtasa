#pragma once
class CPed;
class CVehicle;
// CDarkel: the kill frenzy (rampage) manager, all static (unit Darkel.cpp). Class, method and data names
// from gta-reversed (Darkel.h / Darkel.cpp); each matched by behaviour (StartFrenzy's field stores,
// the 0x9e21xx block in the same order as gta-reversed's statics: pStartMessage .. Status).
// Types are the ones the original code uses (Status is read as a short).
class CDarkel {
public:
    static short RegisteredKills[];              // 0x9e1540 [kill index][player] shorts
    static char bProperKillFrenzy;               // 0x9e1538
    static char bHeadShotRequired;               // 0x9e1539
    static char bStandardSoundAndMessages;       // 0x9e153a
    static char* pStartMessage;                  // 0x9e21c0
    static unsigned int AmmoInterruptedWeapon;   // 0x9e21c4
    static unsigned int InterruptedWeaponType;   // 0x9e21c8
    static unsigned int InterruptedWeaponTypeSelected; // 0x9e21cc
    static unsigned int TimeOfFrenzyStart;       // 0x9e21d0
    static int PreviousTime;                     // 0x9e21d4
    static int TimeLimit;                        // 0x9e21d8
    static int KillsNeeded;                      // 0x9e21dc
    static int ModelToKill[4];                   // 0x9e21e0
    static unsigned int WeaponType;              // 0x9e21f0
    static short Status;                         // 0x9e21f4

    static void DrawMessages();                                       // 0x43f700
    static short ReadStatus();                                        // 0x43fa50
    static int FrenzyOnGoing();                                       // 0x43fa60
    static void RegisterKillNotByPlayer(CPed* killedPed, int weaponType); // 0x43fa80 (the weapon unused)
    static bool ThisPedShouldBeKilledForFrenzy(CPed* ped);            // 0x43fb70
    static bool ThisVehicleShouldBeKilledForFrenzy(CVehicle* vehicle); // 0x43fbd0
    static void StartFrenzy(int weaponType, int timeLimit, unsigned short killsNeeded, int modelToKill,
                            char* startMessage, int modelToKill2, int modelToKill3, int modelToKill4,
                            char standardSoundAndMessages, char needHeadShot); // 0x43fc30
    static void ResetModelsKilledByPlayer(int playerId);              // 0x43ff50
    static short QueryModelsKilledByPlayer(int a0, int a1);           // 0x43ff70 (RegisteredKills[a1 + a0 * 2])
    static int FindTotalPedsKilledByPlayer(int playerId);             // 0x43ff90
    static unsigned char CalcFade(unsigned int t, unsigned int begin, unsigned int end); // 0x43ffe0
    static void DealWithWeaponChangeAtEndOfFrenzy();                  // 0x440040
    static bool CheckDamagedWeaponType(int damageWeaponId, int expectedDamageWeaponId); // 0x4402a0
    static void Update();                                             // 0x440380
    static void ResetOnPlayerDeath();                                 // 0x4404e0
    static void FailKillFrenzy();                                     // 0x440530
    static void RegisterKillByPlayer(CPed* killedPed, int damageWeaponId, char headShotted, int playerId); // 0x4405a0
    static void RegisterCarBlownUpByPlayer(CVehicle* vehicle, int playerId); // 0x4408d0
};
