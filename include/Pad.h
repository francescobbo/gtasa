#pragma once
#include "ControllerState.h"
class CPed;
// CPad: 0x134 bytes (GetPad 0x550530: `imul eax, 0x134`), two of them at 0xc007e8.
// Members: the union of the units' own views of it (tools/mergetype.py), each noted with its source.
class CPad {
public:
    CPad();                                                                             // 0x552b50 (Clear(true, true); the static initializer's element constructor)
    ~CPad();                                                                            // 0x54f8d0 (empty)
    bool IsCutsceneSkipKeyPressed();                                                    // 0x4dfb00 tests two keyboard edge transitions
    bool IsStdKeyJustDown(unsigned char key);                                    // 0x4dfb30 down now (0xc00548), up before (0xc002d8)
    bool Func_778d50();                                                          // 0x778d50 reads globals only (this unused)
    bool Func_778d90();                                                          // 0x778d90 reads globals only (this unused)
    short GetSteeringLeftRight();                                                                // 0x550550 the steering stick (names of 0x550550, 0x550a50, 0x5509f0, 0x5505d0, 0x550610 from gta-reversed's CPad)
    short Func_550590();                                                                // 0x550590 the lean stick  (from Bike.cpp)
    short GetHandBrake();                                                                // 0x550a50 (the handbrake bit 0x20 of +0x428 follows it)  (from Bike.cpp)
    short GetBrake();                                                                   // 0x550a90 brake  (from Bike.cpp)
    bool GetExitVehicle();                                                                 // 0x550ae0  (from Bike.cpp)
    short GetAccelerate();                                                              // 0x550e10 accelerate  (from Bike.cpp)
    short GetCarGunFired();                                                                // 0x5509f0  (from Entity/Vehicle/Bmx.cpp)
    bool GetAccelerateJustDown();                                                                 // 0x550e60  (from Entity/Vehicle/Bmx.cpp) (gta-reversed, by behaviour)
    bool GetLookLeft();                                                                 // 0x5507b0  (from Automobile.cpp) (gta-reversed, by behaviour)
    bool GetLookRight();                                                                 // 0x5507f0  (from Automobile.cpp) (gta-reversed, by behaviour)
    bool GetLookBehindForCar();                                                                 // 0x550850  (from Automobile.cpp) (gta-reversed, by behaviour)
    short Func_5509a0();                                                                // 0x5509a0  (from Automobile.cpp)
    short Func_550650();                                                                // 0x550650  (from PoolInstances.cpp)
    bool ExitVehicleJustDown();                                                                 // 0x550b30  (from PoolInstances.cpp) (gta-reversed, by behaviour)
    bool GetTarget();                                                                 // 0x5510a0  (from PoolInstances.cpp) (gta-reversed, by behaviour)
    unsigned short Func_551810(CPed* ped);                                              // 0x551810
    unsigned short GetPedWalkUpDown(CPed* ped);                                              // 0x551860 (gta-reversed, by behaviour)
    short GetCarGunUpDown();                                                                // 0x5505d0  (from Entity/Vehicle/AutomobileHydraulics.cpp)
    short GetCarGunLeftRight();                                                                // 0x550610  (from Entity/Vehicle/AutomobileHydraulics.cpp)
    bool HornJustDown();                                                                 // 0x550910  (from Entity/Vehicle/AutomobileHydraulics.cpp) (gta-reversed, by behaviour)
    bool Func_550980();                                                                 // 0x550980  (from Entity/Vehicle/AutomobileHydraulics.cpp)
    static CPad* GetPad(int i);                                                         // 0x550530
    void StartShake_Distance(short dur, unsigned char freq, float x, float y, float z); // 0x552730 gta-reversed name (only near the camera)
    void StartShake(int dur, unsigned char freq, int c);                          // 0x550480  (from TheScripts.cpp); name: gta-reversed CPad::StartShake(int16 time, uint8 frequency, uint32 arg2) (CBike rumble on impact/roughness)
    short Func_550700();                                                                // 0x550700  (from Tasks/TaskTypes/TaskInAirAndJump.cpp)
    void SetTouched();                                                                 // 0x54fce0 +0x120 = now (last touched)  (from TaskSimplePlayerOnFoot.cpp) (gta-reversed, by behaviour)
    int GetTouchedTimeDelta();                                                                  // 0x54fcf0 now - +0x120  (from TaskSimplePlayerOnFoot.cpp) (gta-reversed, by behaviour)
    bool Func_551150();                                                                 // 0x551150  (from TaskSimplePlayerOnFoot.cpp)
    bool Func_5511a0();                                                                 // 0x5511a0  (from TaskSimplePlayerOnFoot.cpp)
    bool GetSprint();                                                                 // 0x5511d0  (from TaskSimplePlayerOnFoot.cpp) (gta-reversed, by behaviour)
    bool Func_551c30();                                                                 // 0x551c30  (from Conversations.cpp)
    bool Func_551c60();                                                                 // 0x551c60  (from Conversations.cpp)
    bool Func_551510();                                                                 // 0x551510  (from Camera.cpp)
    short AimWeaponLeftRight(CPed* ped);                                                       // 0x551a80  (from Camera.cpp) (gta-reversed, by behaviour)
    short Func_551b10(CPed* ped);                                                       // 0x551b10  (from Camera.cpp)
    bool Func_5508a0();                                                                 // 0x5508a0  (from Camera.cpp)
    bool Func_550ec0();                                                                 // 0x550ec0  (from Camera.cpp)
    bool Func_550f20();                                                                 // 0x550f20  (from Camera.cpp)
    bool Func_550f60();                                                                 // 0x550f60  (from Camera.cpp)
    bool GetEnterTargeting();                                                                 // 0x5510e0  (from Camera.cpp) (gta-reversed, by behaviour)
    short Func_5518b0();                                                                // 0x5518b0  (from Camera.cpp)
    int Func_5519c0();                                                                  // 0x5519c0  (from Camera.cpp; returns the camera look stick: the body returns an int)
    bool SniperZoomIn();                                                                 // 0x551560 (gta-reversed, by behaviour)
    bool SniperZoomOut();                                                                 // 0x5515b0 (gta-reversed, by behaviour)
    unsigned short LookAroundLeftRight(class CPed* ped);                                             // 0x551600 (gta-reversed, by behaviour)
    short LookAroundUpDown(class CPed* ped);                                                      // 0x551700 (gta-reversed, by behaviour)
    void StartShake_Train(float x, float y);                                                 // 0x552810 StartShake variant by distance (gta-reversed, by behaviour)
    bool Func_551180();                                                                 // 0x551180
    bool Func_551130();                                                                 // 0x551130 the duck button (not while disabled)
    bool Func_5869a0();                                                                 // 0x5869a0  (from menu/MenuMgr.cpp)
    bool Func_590230();                                                                 // 0x590230  (from menu/MenuMgr.cpp)
    bool Func_590250();                                                                 // 0x590250  (from menu/MenuMgr.cpp)
    bool Func_590270();                                                                 // 0x590270  (from menu/MenuMgr.cpp)
    bool Func_590290();                                                                 // 0x590290  (from menu/MenuMgr.cpp)
    short GetDisplayVitalStats(class CPed* ped);                                                      // 0x5512e0  (from menu/MenuMgr.cpp) (gta-reversed, by behaviour)
    void Clear(bool a, bool b);                                                         // 0x5524d0  (from GameStartup.cpp)
    bool SprintJustDown();                                                                 // 0x551220  (from PlayerPed.cpp) (gta-reversed, by behaviour)
    char MeleeAttackJustDown(bool b);                                                           // 0x550db0  (from CarEnterExit.cpp) (gta-reversed, by behaviour)
    int GetWeapon(CPed* ped);                                                         // 0x550b90  (from Entity/Ped/PlayerPedControl.cpp) (gta-reversed, by behaviour)
    bool CycleWeaponLeftJustDown();                                                                 // 0x551040 previous weapon  (from Entity/Ped/PlayerPedControl.cpp) (gta-reversed, by behaviour)
    bool CycleWeaponRightJustDown();                                                                 // 0x551070 next weapon  (from Entity/Ped/PlayerPedControl.cpp) (gta-reversed, by behaviour)
    bool Func_551bf0();                                                                 // 0x551bf0 (group recruit held)  (from Entity/Ped/PlayerPedControl.cpp)
    bool Func_551c10();                                                                 // 0x551c10 (group disband held)  (from Entity/Ped/PlayerPedControl.cpp)
    bool Func_54f9d0();                                                                 // 0x54f9d0  (from Entity/Ped/PlayerPedControl.cpp)
    bool Func_550c60(CPed* ped);                                                        // 0x550c60  (from Entity/Ped/PlayerPedControl.cpp)
    unsigned char GetMeleeAttack(char a);                                                  // 0x550d60  (from TaskSimplePlayerOnFoot.cpp) (gta-reversed, by behaviour)
    bool Func_551280();                                                                 // 0x551280  (from TaskSimplePlayerOnFoot.cpp)
    bool Func_5512b0();                                                                 // 0x5512b0  (from TaskSimplePlayerOnFoot.cpp)
    bool CollectPickupJustDown();                                                                 // 0x5514a0  (from unit_458e20.cpp) (gta-reversed, by behaviour)
    void Func_550510(int a);                                                            // 0x550510  (from GangWars.cpp)
    bool Func_4dfb60(); // 0x4dfb60 field_20 set and field_50 clear
    int Func_443d40();                                                                  // 0x443d40 field_16 set and field_46 clear
    void Func_443d20();                                                                  // 0x443d20 clears field_12c
    void Func_443d60();                                                                  // 0x443d60 sets bit 8 of field_10e
    void Func_443d70();                                                                  // 0x443d70 clears bit 8 of field_10e
    int Func_443d80();                                                                   // 0x443d80 reads the dword at +0x10
    void Func_550470(int a);                                                            // 0x550470  (from PlacedSlotParams.cpp)
    void UpdateMouse();                                                                 // 0x54fe60
    void Update(int index);                                                             // 0x552920
    bool GetHorn();                                                                 // 0x5508c0 (gta-reversed, by behaviour)
    bool Func_54faf0();                                                                 // 0x54faf0
    bool Func_54f930();                                                                 // 0x54f930
    __declspec(noinline) bool Func_54fad0();                                            // 0x54fad0
    bool Func_54f990();                                                                 // 0x54f990
    bool StickUpJustPushed();                                                                 // 0x551380 stick up just pushed
    bool StickDownJustPushed();                                                                 // 0x5513b0 stick down just pushed
    bool StickLeftJustPushed();                                                                 // 0x5513e0 stick left just pushed
    bool StickRightJustPushed();                                                                 // 0x551410 stick right just pushed
    struct CControllerState* Reconcile(struct CControllerState* out, struct CControllerState* a, struct CControllerState* b); // 0x550010
    int IsRadioTrackSkipPressed();                                                      // 0x4f3260, new button set and old button clear
    bool NextStationJustUp();                                                           // 0x550fe0  (from AERadioTrackManager.cpp)
    bool LastStationJustUp();                                                           // 0x551010  (from AERadioTrackManager.cpp)
    union {
    struct {
        CControllerState NewState; // +0x0 gta-reversed name (0x552920 copies it to +0x30 first; 0x550010 merges into it)
        CControllerState OldState; // +0x30 gta-reversed name
    };
    struct {
    short field_0;                                                                      // +0x0 (0x6709e0: a stick, any non-zero = input)
    short field_2;                                                                      // +0x2
    unsigned short m_NewRightStickX; // +0x4 NewState, gta-reversed name (GetCarGunLeftRight 0x550610 reads it, unsigned; 0x5518b0 reads it as a signed word, sic; was gDraft_c007ec)
    unsigned short m_NewRightStickY; // +0x6 NewState, gta-reversed name (GetCarGunUpDown 0x5505d0 reads it, unsigned; 0x5519c0 reads it; was gDraft_c007ee)
    short m_NewLeftShoulder1; // +0x8 NewState, gta-reversed name (0x6ee540: held now, not in m_OldLeftShoulder1)
    short m_NewLeftShoulder2; // +0xa NewState, gta-reversed name (0x551280: held now, not in m_OldLeftShoulder2)
    short m_NewRightShoulder1; // +0xc NewState, gta-reversed name (0x550910: held now, not in m_OldRightShoulder1)
    short m_NewRightShoulder2; // +0xe NewState, gta-reversed name (0x5512b0: held now, not in m_OldRightShoulder2)
    union {
        int field_10_12; // +0x10 (0x443d80 reads the complete dword)
        struct {
            short field_10; // +0x10
            short field_12; // +0x12 (from Entity/Ped/PlayerPedControl.cpp)
        };
    };
    short field_14; // +0x14
    short field_16; // +0x16
    short field_18; // +0x18 (the 13th word of the new state, GetPadState reads it)
    short field_1a; // +0x1a (4036 of Camera.cpp reads it as a short; no name by use)
    short field_1c; // +0x1c (0x568ca0: chain up, read as a short; the name is not known)
    short field_1e; // +0x1e (read as a short by 0x550d60 and 0x551560; no name by use)
    short field_20; // +0x20 (0x4dfb60: set now and clear before: new and old state of one button)
    short field_22; // +0x22 (read as a short by 0x550d60, 0x550b90, 0x5509a0; no name by use)
    short field_24; // +0x24 (read as a short by 0x551130 and 0x550910; no name by use)
    short field_26; // +0x26 (read as a short by 0x550980 and 0x5518b0; no name by use)
    char pad_28[2]; // +0x28
    short field_2a; // +0x2a (from TaskSimplePlayerOnFoot.cpp)
    short field_2c; // +0x2c (short; read by Camera.cpp, Automobile.cpp, Boat.cpp; no name by use)
    short m_NewRadioTrackSkip; // +0x2e
    char pad_30[6]; // +0x30 (OldState sticks, no use yet)
    short field_36; // +0x36 (OldState stick, read as a short by 0x550e60; no name by use)
    short m_OldLeftShoulder1; // +0x38 OldState, gta-reversed name (0x6ee540: new held and old not held)
    short m_OldLeftShoulder2; // +0x3a OldState, gta-reversed name (by group index, same test as 0x5512b0)
    short m_OldRightShoulder1; // +0x3c OldState, gta-reversed name (by group index, same test as 0x5483f0 case 2)
    short m_OldRightShoulder2; // +0x3e OldState, gta-reversed name (by group index, same test as 0x5512b0)
    short m_OldDPadUp; // +0x40 OldState, gta-reversed name (0x550fe0: with field_10 = NewState DPadUp, radio up)
    short field_42; // +0x42 (from Entity/Ped/PlayerPedControl.cpp)
    short field_44; // +0x44 (read as a short by 0x551c60; no name by use)
    short field_46; // +0x46 (0x443d40: with field_16 the same test as field_14 / +0x44 in 0x5483f0)
    char pad_48[2];
    short field_4a; // +0x4a (read as a short by 0x550ec0; no name by use)
    short field_4c; // +0x4c (read as a short by 0x5511a0; no name by use)
    short field_4e; // +0x4e (read as a short by 0x550b30, 0x5514a0 and 0x54fad0; no name by use)
    short field_50; // +0x50 (0x4dfb60: the same button in the old state, +0x30 after +0x20)
    short field_52; // +0x52 (read as a short by 0x54faf0 next to field_22; no name by use)
    short field_54; // +0x54 (read as a short by 0x550910; no name by use)
    short field_56; // +0x56 (read as a short by CPlane::ProcessControl; no name by use)
    char pad_58[6];
    short m_OldRadioTrackSkip; // +0x5e
    };
    };
    union {
#pragma pack(push, 2) // the union keeps the 0xaa bytes (a dword member would round it up to 0xac)
        struct {
            short m_leftStickXHistory[(0x74 - 0x60) / 2]; // +0x60..0x73 stick history: field_60[0] = the newest left stick x (0x550550, 0x552920 shifts it)
            int DrunkDrivingBufferUsed; // +0x74 (0x550470 stores its argument here) (gta-reversed, by use)
            union {
            struct {
                CControllerState PCTempKeyState;   // +0x78 gta-reversed name (0x552920 merges the three temp states into NewState)
                CControllerState PCTempJoyState;   // +0xa8
                CControllerState PCTempMouseState; // +0xd8
            };
            struct {
            short field_78[(0xa0 - 0x78) / 2]; // +0x78..0x9f: 20 shorts, index (off - 0x78) / 2 (set from keys by 0x7773a0, 0x7779e0)
            short field_a0; // +0xa0 (stored 0 by 0x540600 under the key test)
            char pad_a2[0x2];
            short field_a4; // +0xa4 (stored 0 by 0x540600 under the key test)
            char pad_a6[0x2];
            short field_a8; // +0xa8 written from the pad's axes in 0x77c950
            short field_aa; // +0xaa
            short field_ac; // +0xac
            short field_ae; // +0xae
            unsigned short field_b0; // +0xb0 (0xff or 0 in 0x53bbc0 / 0x53bde0, by the key index)
            unsigned short field_b2; // +0xb2
            unsigned short field_b4; // +0xb4
            unsigned short field_b6; // +0xb6
            unsigned short field_b8; // +0xb8
            unsigned short field_ba; // +0xba
            unsigned short field_bc; // +0xbc
            unsigned short field_be; // +0xbe
            unsigned short field_c0; // +0xc0
            unsigned short field_c2; // +0xc2
            unsigned short field_c4; // +0xc4
            unsigned short field_c6; // +0xc6
            unsigned short field_c8; // +0xc8
            unsigned short field_ca; // +0xca
            unsigned short field_cc; // +0xcc
            unsigned short field_ce; // +0xce
            char pad_d0[0xd8 - 0xd0];
            short field_d8[(0x100 - 0xd8) / 2]; // +0xd8..0xff: 20 shorts, a second pad state (index (off - 0xd8) / 2; 0x540360 passes it on)
            short field_100; // +0x100 (stored 0 by 0x540990)
            char pad_102[0x2];
            short field_104; // +0x104 (stored 0 by 0x540990)
            char pad_106[0x2];
            unsigned char field_108; // +0x108 (0x5524d0 Clear stores 0 here when its second argument is set)
            char pad_109[0x1];
            };
            };
        };
#pragma pack(pop)
    };
    unsigned short Mode; // +0x10a (saved with the simple variables, 0x5ed5f0) (gta-reversed, by use)
    short ShakeDur; // +0x10c gta-reversed name (by use in StartShake 0x550480: the longer shake stays)
    unsigned short field_10e; // +0x10e (from TaskSimplePlayerOnFoot.cpp) flag word (bit 5 0x20, bit 0)
    unsigned char ShakeFreq;                // +0x110 gta-reversed name (by use: StartShake and StartShake_Distance store the freq next to ShakeDur)
    unsigned char field_111[0x5];           // +0x111 five entries, one per frame (0x552920 writes the entry field_116 picks; gta-reversed bHornHistory)
    unsigned char field_116;                // +0x116 index into field_111, wrapped at 5 by 0x552920 (gta-reversed iCurrHornHistory)
    char m_JustOutOfFrontEnd;               // +0x117 gta-reversed (paired by offset: the class ends with NoShakeFreq at +0x130)
    bool m_bApplyBrakes;                    // +0x118
    bool m_bDisablePlayerEnterCar;          // +0x119
    bool m_bDisablePlayerDuck;              // +0x11a
    bool m_bDisablePlayerFireWeapon;        // +0x11b
    bool m_bDisablePlayerFireWeaponWithL1;  // +0x11c
    bool m_bDisablePlayerCycleWeapon;       // +0x11d
    bool m_bDisablePlayerJump;              // +0x11e
    bool m_bDisablePlayerDisplayVitalStats; // +0x11f
    int m_lastTouchedTime;                          // +0x120 time of the last touch: SetTouched stores gTimeMs, GetTouchedTimeDelta subtracts it (0x54fce0, 0x54fcf0, UpdateMouse 0x54fe60)
    char pad_124[0x8];                      // +0x124
    union {
        unsigned int field_12c; // +0x12c a time: StartShake compares it with gTimeMs (the original's zeroing helper stores float zero here)
        float field_12c_float;
    };
    unsigned char NoShakeFreq;              // +0x130 gta-reversed (by use: StartShake keeps the freq it compares with)
    char pad_131[0x3];                      // +0x131
};
typedef char CPad_size_check[sizeof(CPad) == 0x134 || sizeof(void*) != 4 ? 1 : -1];
extern CPad gPads[2]; // 0xc007e8 the two pads (GetPad 0x550530 indexes it)
