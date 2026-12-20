#pragma once
// CPlayerPed (split out of Placeable.h). Conventions: see Placeable.h.
#include "Ped.h"

class CPlayerInfo;

class CPlayerPed : public CPed { // vtable 0x8b7eb4
public:
    CPlayerPed(int playerIndex, bool groupMember); // 0x62aad0
    ~CPlayerPed();                                 // 0x625f30 (deleting form 0x627750)
    void SetDisablePlayerSprint(char disable);     // 0x498620 player data m_bPlayerSprintDisabled = disable != 0 (name from the Android source: PlayerPed.h, where the argument is a bool8; char here: the code tests it against 0)
    void PickWeaponAllowedFor2Player();                            // 0x626390 the current weapon slot (player data +0x480 byte +0x20) emptied when 0x771290 is false on its weapon (gta-reversed, by behaviour)
    CPlayerInfo* GetPlayerInfoForThisPlayerPed();                              // 0x626c50 the player info (0xc100d0, 2 x 0x190) whose ped (+0) is this, or 0 (gta-reversed, by behaviour)
    virtual void ProcessControl();                 // 0x62c1a0 (ProcessControl-like; name unproven) (name from behaviour)
    virtual bool Save();                           // 0x5f1500 save
    virtual bool Load();                           // 0x5f03f0 load
    virtual void SetMoveAnim();                    // 0x626010
    void SetInitialState(bool groupMember);        // 0x629e50
    void ClearAdrenaline();                            // 0x626cd0 (gta-reversed, by behaviour)
    void MakeGroupRespondToPlayerTakingDamage(class CEventDamage* e);       // 0x626d70 (a damage event the player took from a ped) (gta-reversed, by behaviour)
    bool IsHidden();                                                        // 0x6261a0
    void RenderAimedAtPedMarker();
    void ResetPlayerBreath();                                    // 0x6275f0 name: gta-reversed CPlayerPed::ResetPlayerBreath (player data +0x44 = air-in-lung stat 8, clears flag bit 7 at +0x34)
    void Func_62a550(CPad* pad);                                 // 0x62a550 the group recruit / disband buttons
    void Func_62adb0(CPad* pad);                                 // 0x62adb0 weapon switching
    void MakeChangesForNewWeapon(int type);                                  // 0x628270 the change to a new weapon type
    void Func_62a0f0(int slot);                                  // 0x62a0f0 MakeChangesForNewWeapon for the type of weapon slot (-1: none)
    void HandlePlayerBreath(char a, float f);                           // 0x627620  (from Automobile.cpp)
    void UpdatePlayerInfo();                                          // 0x6261d0 (Replay.cpp calls it on the player ped after its anim group changed)
    float GetButtonSprintResults(int a);                                    // 0x627570  (from Entity/Ped/PlayerPedControl.cpp) (gta-reversed, by behaviour)
    void SetRealMoveAnim();                                          // 0x627780  (from Entity/Ped/PlayerPedControl.cpp)
    void SetPlayerMoveBlendRatio(CVector* target);                           // 0x629410  (from Entity/Ped/PlayerPedControl.cpp) (gta-reversed, by behaviour)
    float ControlButtonSprint(int type);                                 // 0x6272f0  (from unit_6939c0.cpp)
    void DisbandPlayerGroup();                                          // 0x626d00  (from Entity/Ped/PlayerPedControl.cpp) (gta-reversed, by behaviour)
    void Func_629930(CEntity* e);                                // 0x629930  (from Entity/Ped/PlayerPedControl.cpp)
    void ResetSprintEnergy();                                          // 0x6271c0  (from Cutscene.cpp) (gta-reversed, by behaviour)
    void Func_6264a0();                                          // 0x6264a0  (from Entity/Ped/PlayerPedControl.cpp)
    bool HandleSprintEnergy(bool use, float rate);                      // 0x6271e0  (from Entity/Ped/PlayerPedControl.cpp) (gta-reversed, by behaviour)
    float FindTargetPriority(class CPed* p);                            // 0x626a10 (PlayerPed.cpp: a weight for the ped p by its type, group and tasks) (gta-reversed, by behaviour)
    void Func_626b90(int level);                                 // 0x626b90 the player's wanted record (player data +0x0) 0x57b660
    bool CanIKReachThisTarget(CVector at, CWeapon* weapon, int a5); // 0x626bd0 (gta-reversed, by behaviour; reads the weapon type)
    void TellGroupToStartFollowingPlayer(bool a1, bool a2, bool a3);                 // 0x626e40 the group gather / disband command (gta-reversed, by behaviour)
    void MakePlayerGroupDisappear();                                          // 0x6270d0 the player group's members' flags saved and changed (gta-reversed, by behaviour)
    void ClearAimedAtPed();                                                                                  // 0x626af0  (from TaskSimplePlayerOnFoot.cpp) (name from behaviour)
    void UpdateAimedAtPed(bool b);                                                                           // 0x6284a0  (from TaskSimplePlayerOnFoot.cpp) (name from behaviour)
    void Func_629d70();                                                                                      // 0x629d70  (from Entity/Ped/PlayerPedControl.cpp)
    void PlayerHasJustAttackedSomeone();                                                                                      // 0x62aac0  (from TaskSimplePlayerOnFoot.cpp)

    CEntity* m_p3rdPersonMouseTarget; // +0x79c registered mouse-aim target
    int m_nMouseTargetExpiryTime; // +0x7a0 inferred: game-ms expiry of the mouse target
};

typedef char CPlayerPed_size_check[sizeof(CPlayerPed) == 0x7a4 || sizeof(void*) != 4 ? 1 : -1];

// declared for the units that call them (tools/declhome.py --move)
void DeactivatePlayerPed(int idx);                             // 0x6260a0
void Func_626020(int a0);                                           // 0x626020 (PlayerPed.cpp)
void ReactivatePlayerPed(int idx);                             // 0x6260c0
