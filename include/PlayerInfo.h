#pragma once
#include "PlayerPedData.h"
#include "Crosshair.h"
class CVehicle;
class CPed;
class CEntity;
struct CVector;
// CPlayerInfo: shared class of the units' copies CPlayerInfo_445, CPlayerInfo_44c9, CPlayerInfo_46d3, CPlayerInfo_48a, CPlayerInfo_518, CPlayerInfo_536, CPlayerInfo_562, CPlayerInfo_581, CPlayerInfo_5a3, CPlayerInfo_5cb, CPlayerInfo_5d7, CPlayerInfo_661, CPlayerInfo_6627, CPlayerInfo_70b, CPlayerInfo_746, CPlayerInfo_776, CPlayerInfo_b3 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CPlayerInfo {
public:
    CVector* GetPos(CVector* out);           // 0x560c80  (from GangWars.cpp)
    void GetSpeed_Hook(unsigned int* out);     // 0x560c30 out = the +0x44 vector of the player's vehicle (ped driving) or of the ped (no caller; m_ped is read at +0) (gta-reversed, by behaviour)
    void KillPlayer();                      // 0x561280  (from GangWars.cpp) (gta-reversed, by behaviour)
    void ArrestPlayer();                      // 0x5612d0  (from GangWars.cpp) (gta-reversed, by behaviour)
    void Func_561580(CEntity* v);               // 0x561580  (from PathFind.cpp)
    void MakePlayerSafe(char on, float radius); // 0x561590  (from PlacedSlotParams.cpp) (gta-reversed, by behaviour)
    char IsWasted();                         // 0x561250  (from TheScripts.cpp) char: no zero-extension of a bool result
    char IsBusted();                         // 0x561260  (from TheScripts.cpp)
    char IsPlayerInRemoteMode();                      // 0x560780  (from Radar.cpp) (gta-reversed, by behaviour)
    void SetLastTargetVehicle(CVehicle* v);           // 0x560750  (from Tasks/TaskTypes/EnterCarSubtaskFactory.cpp) (gta-reversed, by behaviour)
    bool Func_5ef730();                      // 0x5ef730 save (0x28-byte record, 0x5edf70)
    bool Load();                      // 0x5ef770 load (0x5ee030)
    void BlowUpRCBuggy(int a);                 // 0x5617d0 (gta-reversed, by behaviour)
    void AddHealth(int a);                 // 0x561860 (gta-reversed, by behaviour)
    void SetPlayerSkin(char* name);          // 0x5647a0 name from gta-reversed: copies the skin name, drops the old skin texture, loads the new
    void Clear();                            // 0x562170 (from GameStartup.cpp)
    CPlayerInfo* Func_462910(const CPlayerInfo* src); // 0x462910 member-wise copy of src (a CPlayerInfo) into this, written as a word copy (src.m_PlayerData: 0x460b10)
    void Func_5626e0(int player);            // 0x5626e0 (from PoolInstances.cpp, World.cpp 0x57da00)
    CPlayerInfo();                           // 0x5648d0 (from PoolInstances.cpp)
    ~CPlayerInfo();                          // 0x45f670 the member's destructor (0x5647f0) at +4 (Replay.cpp)
    void WorkOutEnergyFromHunger();                      // 0x561310 (gta-reversed, by behaviour)
    void DestroyTexture();                   // 0x561830
    void StreamParachuteWeapon(int a);                 // 0x5618d0 (gta-reversed, by behaviour)
    __declspec(noinline) void GivePlayerParachute(); // 0x5619e0
    __declspec(noinline) void Func_5622f0(class CPtrNode** list, CPed* ped, float x0, float y0, float x1, float y1,
                                          float* bestScore, CVehicle** best); // 0x5622f0
    void LoadPlayerSkin();                   // 0x5625d0 (from GameStartup.cpp)
    void EvaluateCarPosition(CVehicle* veh, CPed* ped, float dist, float* bestScore, CVehicle** best); // 0x5607a0 (gta-reversed, by behaviour)
    CEntity* Func_5608f0(CPed* ped);                                                           // 0x5608f0 object to pick up in front of the ped
    class CPlayerPed* m_ped;                 // +0x0 (0x5ee890 stores the loaded player ped here)
    CPlayerPedData m_PlayerData;             // +0x4 (0xac bytes; gta-reversed CPlayerInfo::m_PlayerData: the layout up to m_nPlayerState and from m_fCurrentChaseValue on matches 0x190)
    CVehicle* m_pRemoteVehicle;              // +0xb0 gta-reversed (the vehicle the player drives remotely; scripts 0x484 read it)
    class CVehicle* pSpecCar; // +0xb4 name: Android CPlayerInfo::pSpecCar (Clear 0x562170 clears its bUsingSpecialColModel flag, 0x04000000, and lets it go, as Android)
    int m_nMoney; // +0xb8 saved (Construct 0x5edf70 / Extract 0x5ee030) (gta-reversed, by use)
    int m_nDisplayMoney; // +0xbc saved (0x5edf70) (gta-reversed, by use)
    int m_nCollectablesPickedUp; // +0xc0 saved (0x5edf70) (gta-reversed, by use)
    int m_nTotalNumCollectables; // +0xc4 saved (0x5edf70) (gta-reversed, by use)
    int nLastBumpPlayerCarTimer; // +0xc8 copied as a word by 0x462910 name: Android CPlayerInfo::nLastBumpPlayerCarTimer
    int TaxiTimer; // +0xcc a game-time stamp, advanced in whole seconds (read by 0x5626e0) name: Android CPlayerInfo::TaxiTimer
    unsigned m_nVehicleTimeCounter; // +0xd0 gta-reversed (CAutomobile stores the game time here; the layout +0xd8/+0xdc below matches gta-reversed)
    char bTaxiTimerScore; // +0xd4 read by 0x5626e0 (the vehicle-time branch) name: Android CPlayerInfo::bTaxiTimerScore
    char m_enterExitLatch; // +0xd5 the enter/exit button latch (0x5626e0)
    char pad_d6[2];
    CVehicle* m_pLastTargetVehicle; // +0xd8 a registered reference (0x560750 replaces it: CleanUpOldReference, RegisterReference) (gta-reversed, by use)
    unsigned char m_nPlayerState; // +0xdc gta-reversed ePlayerState (0 playing; the script condition on it, see TheScripts.cpp)
    unsigned char m_bAfterRemoteVehicleExplosion; // +0xdd tested by 0x560780 (gta-reversed, by use)
    char m_bCreateRemoteVehicleExplosion;       // +0xde set from 0x45f3e0's argument (gta-reversed, by use)
    char m_bFadeAfterRemoteVehicleExplosion;       // +0xdf set to 1 by 0x45f3e0 (gta-reversed, by use)
    unsigned m_nTimeOfRemoteVehicleExplosion;   // +0xe0 game time (0x45f3e0) (gta-reversed, by use)
    int m_nLastTimeEnergyLost; // +0xe4 game time of the last damage taken (0x4bdb30) (gta-reversed, by use)
    int m_nLastTimeArmourLost; // +0xe8 game time (0x4b4d60) (gta-reversed, by use)
    int LastTimeBigGunFired; // +0xec cleared by Clear (0x562170) name: Android CPlayerInfo::LastTimeBigGunFired
    unsigned TimesUpsideDownInARow; // +0xf0 a counter (0x5626e0) name: Android CPlayerInfo::TimesUpsideDownInARow
    int TimesStuckInARow; // +0xf4 cleared by Clear name: Android CPlayerInfo::TimesStuckInARow
    unsigned nCarTwoWheelCounter; // +0xf8 a duration (0x5626e0) name: Android CPlayerInfo::nCarTwoWheelCounter
    float fCarTwoWheelDist; // +0xfc a distance (0x5626e0) name: Android CPlayerInfo::fCarTwoWheelDist
    unsigned m_nCarLess3WheelCounter; // +0x100 gta-reversed (CAutomobile reads it as the time in the air; layout +0x104..0x118 below match)
    unsigned nBikeRearWheelCounter; // +0x104 scripts 0x7f1 (compared > 0) name: Android CPlayerInfo::nBikeRearWheelCounter
    float fBikeRearWheelDist; // +0x108 a distance (0x5626e0) name: Android CPlayerInfo::fBikeRearWheelDist
    unsigned nBikeFrontWheelCounter; // +0x10c scripts 0x7f2 (compared > 0) name: Android CPlayerInfo::nBikeFrontWheelCounter
    float fBikeFrontWheelDist; // +0x110 a distance (0x5626e0) name: Android CPlayerInfo::fBikeFrontWheelDist
    unsigned nTempBufferCounter; // +0x114 a grace timer (0x5626e0) name: Android CPlayerInfo::nTempBufferCounter
    int m_nBestCarTwoWheelsTimeMs;  // +0x118 gta-reversed (the six 4-byte statistics up to +0x130; scripts 0x4fc read them as an array)
    float m_fBestCarTwoWheelsDistM; // +0x11c
    int m_nBestBikeWheelieTimeMs;   // +0x120
    float m_fBestBikeWheelieDistM;  // +0x124
    int m_nBestBikeStoppieTimeMs;   // +0x128
    float m_fBestBikeStoppieDistM;  // +0x12c
    short m_nCarDensityForCurrentZone; // +0x130 saved (0x5edf70 reads a word) (gta-reversed, by use)
    char pad_132[2];
    float m_fRoadDensityAroundPlayer; // +0x134 saved (0x5edf70 fld dword) (gta-reversed, by use)
    int TimeOfLastCarExplosionCaused; // +0x138 cleared by Clear (0x562170) name: Android CPlayerInfo::TimeOfLastCarExplosionCaused
    int ExplosionMultiplier; // +0x13c cleared by Clear name: Android CPlayerInfo::ExplosionMultiplier
    int m_nHavocCaused; // +0x140 a count of peds hurt by the player (0x4bdb30) (gta-reversed, by use)
    short m_nNumHoursDidntEat; // +0x144 saved: 0x5edf70 reads the low byte, 0x5ee030 stores a zero-extended byte as a word (gta-reversed, by use)
    char field_146; // +0x146 tested by TaskComplexDie (event 0x36, player: nonzero returns)
    char pad_147;
    float m_fCurrentChaseValue; // +0x148 gta-reversed (AddExplosion 0x769940 adds 7 for the player's)
    bool m_bDoesNotGetTired;    // +0x14c gta-reversed
    bool m_bFastReload;         // +0x14d gta-reversed
    unsigned char m_bFireProof;    // +0x14e (0x4bb140: weapons 0x12 / 0x25 don't hurt the player while set) (gta-reversed, by use)
    unsigned char m_nMaxHealth; // +0x14f gta-reversed
    unsigned char m_nMaxArmour; // +0x150 gta-reversed
    bool m_bGetOutOfJailFree;   // +0x151 gta-reversed
    bool m_bFreeHealthCare;     // +0x152 gta-reversed
    bool m_bCanDoDriveBy;       // +0x153 gta-reversed
    unsigned char m_nBustedAudioStatus; // +0x154 saved (0x5edf70) (gta-reversed, by use)
    char pad_155;
    unsigned short m_nLastBustMessageNumber; // +0x156 saved (0x5edf70) (gta-reversed, by use); unsigned: GangWars.cpp takes % 28 unsigned
    CCrosshair m_crosshair; // +0x158 (0xc bytes: Func_561a10 draws it, 0x5626e0)
    char m_skinName[0x20]; // +0x164 gta-reversed m_szSkinName (0x5647a0 strncpy 0x20 into it)
    void* m_pSkinTexture; // +0x184 skin texture (DestroyPlayerSkinTexture / RwTextureDestroy) (gta-reversed, by use)
    char m_bParachuteReferenced;  // +0x188 (0x5618d0) (gta-reversed, by use)
    char pad_189[3];
    int m_nRequireParachuteTimer; // +0x18c hold timer in ms (0x5618d0) (gta-reversed, by use)
};
typedef char CPlayerInfo_size_check[sizeof(CPlayerInfo) == 0x190 || sizeof(void*) != 4 ? 1 : -1];
extern CPlayerInfo gPlayerInfos[2]; // 0xc100d0
extern unsigned char gPlayerIndex;  // 0xc100bc the player in focus
