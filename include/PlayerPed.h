#pragma once
// CPlayerPed (split out of Placeable.h). Conventions: see Placeable.h.
#include "Ped.h"

class CPlayerPed : public CPed { // vtable 0x8b7eb4
public:
    CPlayerPed(int playerIndex, bool groupMember); // 0x62aad0
    void Func_626390();                            // 0x626390 the current weapon slot (player data +0x480 byte +0x20) emptied when 0x771290 is false on its weapon
    char* Func_626c50();                           // 0x626c50 the player info (0xc100d0, 2 x 0x190) whose ped (+0) is this, or 0
    virtual void ProcessControl();                 // 0x62c1a0 (ProcessControl-like; name unproven) (name from behaviour)
    virtual bool Vfunc24();                        // 0x5f1500 save
    virtual bool Vfunc25();                        // 0x5f03f0 load
    virtual void Vfunc23();                        // 0x626010
    void SetInitialState(bool groupMember);        // 0x629e50
    void Func_626cd0();                            // 0x626cd0
    void Func_626d70(class CEventDamage* e);       // 0x626d70 (a damage event the player took from a ped)
    CPad* GetPad();                                // 0x6260e0 the player's pad
    bool Func_6261a0();
    void RenderAimedAtPedMarker();
    void ClearWeaponTarget();                                    // 0x626880
    void ResetPlayerBreath();                                    // 0x6275f0 name: gta-reversed CPlayerPed::ResetPlayerBreath (player data +0x44 = air-in-lung stat 8, clears flag bit 7 at +0x34)
    void RaiseWantedLevel(int a0);                               // 0x626b60
    void Func_62a550(void* pad);                                 // 0x62a550 the group recruit / disband buttons
    void Func_62adb0(void* pad);                                 // 0x62adb0 weapon switching
    void Func_628270(int type);                                  // 0x628270 the change to a new weapon type
    void Func_627620(char a, float f);                           // 0x627620  (from Automobile.cpp)
    void Func_6261d0();                                          // 0x6261d0 (unit_45f3e0.cpp calls it on the player ped after its anim group changed)
    float Func_627570(int a);                                    // 0x627570  (from unit_627771.cpp)
    void Func_627780();                                          // 0x627780  (from unit_627771.cpp)
    void Func_629410(CVector* target);                           // 0x629410  (from unit_627771.cpp)
    void Func_629740(bool on);                                   // 0x629740  (from unit_627771.cpp)
    void Func_6298c0(bool on);                                   // 0x6298c0  (from unit_627771.cpp)
    float Func_6272f0(int type);                                 // 0x6272f0  (from unit_6939c0.cpp)
    void Func_60bf60(int slot, float f);                         // 0x60bf60  (from unit_627771.cpp)
    void Func_626d00();                                          // 0x626d00  (from unit_627771.cpp)
    void Func_629930(CEntity* e);                                // 0x629930  (from unit_627771.cpp)
    int GetWantedLevel();                                        // 0x41cd20  (from TheScripts.cpp)
    void RemoveAllWeapons();                                     // 0x602710  (from unit_443e60.cpp)
    void Func_6271c0();                                          // 0x6271c0  (from unit_5c04d8.cpp)
    bool Func_626110();                                          // 0x626110  (from TheScripts.cpp)
    void Func_542480();                                          // 0x542480 UpdateRpHAnim  (from unit_627771.cpp)
    char* Func_545010();                                         // 0x545010 the col model  (from unit_627771.cpp)
    float GetTotalLighting();                                    // 0x555750  (from unit_627771.cpp) (name from behaviour)
    void Func_568d80();                                          // 0x568d80  (from unit_627771.cpp)
    void Func_57beb0();                                          // 0x57beb0 (on the player data's +0x0)  (from unit_627771.cpp)
    void Func_5fae60(float heading, int a, int b);               // 0x5fae60  (from unit_627771.cpp)
    bool Func_5fb0a0();                                          // 0x5fb0a0  (from unit_627771.cpp)
    void Func_5fb980(int t);                                     // 0x5fb980  (from unit_627771.cpp)
    void Func_5fd600();                                          // 0x5fd600  (from unit_627771.cpp)
    void Func_6264a0();                                          // 0x6264a0  (from unit_627771.cpp)
    bool Func_6271e0(bool use, float rate);                      // 0x6271e0  (from unit_627771.cpp)
    float Func_626a10(class CPed* p);                            // 0x626a10 (PlayerPed.cpp: a weight for the ped p by its type, group and tasks)
    void Func_626b90(int level);                                 // 0x626b90 the player's wanted record (player data +0x0) 0x57b660
    bool Func_626bd0(float x, float y, float z, int* p, int a5); // 0x626bd0
    void Func_626e40(bool a1, bool a2, bool a3);                 // 0x626e40 the group gather / disband command
    void Func_6270d0();                                          // 0x6270d0 the player group's members' flags saved and changed
    bool Func_5fb160();                                          // 0x5fb160 (a CPed method, declared here because Ped.h does not have it)
};
