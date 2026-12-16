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
    bool GetKeyJustDown(unsigned char key);                                    // 0x4dfb30 name: Android CPad::GetKeyJustDown (see the definition)
    bool GetAltJustDown();                                                          // 0x778d50 name: Android CPad::GetAltJustDown (see the definition)
    bool GetTabJustDown();                                                          // 0x778d90 name: Android CPad::GetTabJustDown (see the definition)
    short GetSteeringLeftRight();                                                                // 0x550550 the steering stick (names of 0x550550, 0x550a50, 0x5509f0, 0x5505d0, 0x550610 from gta-reversed's CPad); name: Android CPad (buttons and disable flags agree)
    short GetSteeringUpDown();                                                                // 0x550590 name: Android CPad::GetSteeringUpDown (see the definition)
    short GetHandBrake();                                                                // 0x550a50 (the handbrake bit 0x20 of +0x428 follows it)  (from Bike.cpp); name: Android CPad (buttons and disable flags agree)
    short GetBrake();                                                                   // 0x550a90 brake  (from Bike.cpp); name: Android CPad (buttons and disable flags agree)
    bool GetExitVehicle();                                                                 // 0x550ae0  (from Bike.cpp); name: Android CPad (buttons and disable flags agree)
    short GetAccelerate();                                                              // 0x550e10 accelerate  (from Bike.cpp); name: Android CPad (buttons and disable flags agree)
    short CarGunJustDown();                                                                // 0x5509f0 name: Android CPad::CarGunJustDown (see the definition)
    bool GetAccelerateJustDown();                                                                 // 0x550e60  (from Entity/Vehicle/Bmx.cpp); name: Android CPad (buttons and disable flags agree)
    bool GetLookLeft();                                                                 // 0x5507b0  (from Automobile.cpp); name: Android CPad (buttons and disable flags agree)
    bool GetLookRight();                                                                 // 0x5507f0  (from Automobile.cpp); name: Android CPad (buttons and disable flags agree)
    bool GetLookBehindForCar();                                                                 // 0x550850  (from Automobile.cpp); name: Android CPad (buttons and disable flags agree)
    short GetCarGunFired();                                                                // 0x5509a0 name: Android CPad::GetCarGunFired (see the definition)
    short GetPedWalkLeftRight();                                                                // 0x550650 name: Android CPad::GetPedWalkLeftRight (see the definition)
    bool ExitVehicleJustDown();                                                                 // 0x550b30  (from PoolInstances.cpp); name: Android CPad (buttons and disable flags agree)
    bool GetTarget();                                                                 // 0x5510a0  (from PoolInstances.cpp); name: Android CPad (buttons and disable flags agree)
    unsigned int FirstPersonWalkLeftRight(CPed* ped);                                              // 0x551810 name: behaviour, no Android counterpart (see the definition)
    unsigned int FirstPersonWalkUpDown(CPed* ped);                                              // 0x551860 name: behaviour, no Android counterpart (see the definition)
    short GetCarGunUpDown();                                                                // 0x5505d0  (from Entity/Vehicle/AutomobileHydraulics.cpp); name: Android CPad (buttons and disable flags agree)
    short GetCarGunLeftRight();                                                                // 0x550610  (from Entity/Vehicle/AutomobileHydraulics.cpp); name: Android CPad (buttons and disable flags agree)
    bool HornJustDown();                                                                 // 0x550910  (from Entity/Vehicle/AutomobileHydraulics.cpp); name: Android CPad (buttons and disable flags agree)
    bool GetHydraulicJump();                                                                 // 0x550980 name: Android CPad::GetHydraulicJump (see the definition)
    static CPad* GetPad(int i);                                                         // 0x550530
    void ClearMouseHistory();                                                          // 0x5526e0
    void StartShake_Distance(short dur, unsigned char freq, float x, float y, float z); // 0x552730 gta-reversed name (only near the camera); name: Android CPad (same role)
    void StartShake(int dur, unsigned char freq, int c);                          // 0x550480  (from TheScripts.cpp); name: gta-reversed CPad::StartShake(int16 time, uint8 frequency, uint32 arg2) (CBike rumble on impact/roughness); name: Android CPad (same role)
    short GetPedWalkUpDown();                                                                // 0x550700 name: Android CPad::GetPedWalkUpDown (see the definition)
    void SetInputOccured();                                                                 // 0x54fce0 name: Android CPad::SetInputOccured (see the definition)
    int InputHowLongAgo();                                                                  // 0x54fcf0 name: Android CPad::InputHowLongAgo (see the definition)
    bool DuckJustDown();                                                                 // 0x551150 name: Android CPad::DuckJustDown (see the definition)
    bool JumpJustDown();                                                                 // 0x5511a0 name: Android CPad::JumpJustDown (see the definition)
    bool GetSprint();                                                                 // 0x5511d0  (from TaskSimplePlayerOnFoot.cpp); name: Android CPad (buttons and disable flags agree)
    bool ConversationYesJustDown();                                                                 // 0x551c30 name: Android CPad::ConversationYesJustDown (see the definition)
    bool ConversationNoJustDown();                                                                 // 0x551c60 name: Android CPad::ConversationNoJustDown (see the definition)
    bool GetForceCameraBehindPlayer();                                                                 // 0x551510 name: Android CPad::GetForceCameraBehindPlayer (see the definition)
    short AimWeaponLeftRight(CPed* ped);                                                       // 0x551a80  (from Camera.cpp); name: Android CPad (buttons and disable flags agree)
    short AimWeaponUpDown(CPed* ped);                                                       // 0x551b10 name: Android CPad::AimWeaponUpDown (see the definition)
    bool GetLookBehindForPed();                                                                 // 0x5508a0 name: Android CPad::GetLookBehindForPed (see the definition)
    bool CycleCameraModeUpJustDown();                                                                 // 0x550ec0 name: behaviour, no Android counterpart (see the definition)
    bool CycleCameraModeDownJustDown();                                                                 // 0x550f20 name: Android CPad::CycleCameraModeDownJustDown (see the definition)
    bool CycleCameraModeJustDown();                                                                 // 0x550f60 name: behaviour, no Android counterpart (see the definition)
    bool GetEnterTargeting();                                                                 // 0x5510e0  (from Camera.cpp); name: Android CPad (buttons and disable flags agree)
    short LookAroundLeftRight();                                                                // 0x5518b0 name: Android CPad::LookAroundLeftRight (see the definition)
    int LookAroundUpDown();                                                                  // 0x5519c0 name: Android CPad::LookAroundUpDown (see the definition)
    bool SniperZoomIn();                                                                 // 0x551560; name: Android CPad (buttons and disable flags agree)
    bool SniperZoomOut();                                                                 // 0x5515b0; name: Android CPad (buttons and disable flags agree)
    unsigned short FirstPersonAimLeftRight(class CPed* ped);                                             // 0x551600 name: behaviour, no Android counterpart (see the definition)
    short FirstPersonAimUpDown(class CPed* ped);                                                      // 0x551700 name: behaviour, no Android counterpart (see the definition)
    void StartShake_Train(float x, float y);                                                 // 0x552810 StartShake variant by distance (gta-reversed, by behaviour)
    bool GetJump();                                                                 // 0x551180 name: Android CPad::GetJump (see the definition)
    bool GetDuck();                                                                 // 0x551130 name: Android CPad::GetDuck (see the definition)
    bool GetEscapeJustDown();                                                                 // 0x5869a0 name: Android CPad::GetEscapeJustDown (see the definition)
    bool GetMouseWheelForwardJustDown();                                                                 // 0x590230 name: Android CPad::GetMouseWheelForwardJustDown (see the definition)
    bool GetMouseWheelBackwardJustDown();                                                                 // 0x590250 name: Android CPad::GetMouseWheelBackwardJustDown (see the definition)
    bool GetFirstXButtonMouseButtonJustDown();                                                                 // 0x590270 name: Android CPad::GetFirstXButtonMouseButtonJustDown (see the definition)
    bool GetSecondXButtonMouseButtonJustDown();                                                                 // 0x590290 name: Android CPad::GetSecondXButtonMouseButtonJustDown (see the definition)
    short GetDisplayVitalStats(class CPed* ped);                                                      // 0x5512e0  (from menu/MenuMgr.cpp); name: Android CPad (buttons and disable flags agree)
    void Clear(bool a, bool b);                                                         // 0x5524d0  (from GameStartup.cpp); name: Android CPad (same role)
    bool SprintJustDown();                                                                 // 0x551220  (from PlayerPed.cpp); name: Android CPad (buttons and disable flags agree)
    char MeleeAttackJustDown(bool b);                                                           // 0x550db0  (from CarEnterExit.cpp); name: Android CPad (buttons and disable flags agree)
    int GetWeapon(CPed* ped);                                                         // 0x550b90  (from Entity/Ped/PlayerPedControl.cpp); name: Android CPad (buttons and disable flags agree)
    bool CycleWeaponLeftJustDown();                                                                 // 0x551040 previous weapon  (from Entity/Ped/PlayerPedControl.cpp); name: Android CPad (buttons and disable flags agree)
    bool CycleWeaponRightJustDown();                                                                 // 0x551070 next weapon  (from Entity/Ped/PlayerPedControl.cpp); name: Android CPad (buttons and disable flags agree)
    bool GetGroupControlForward();                                                                 // 0x551bf0 name: Android CPad::GetGroupControlForward (see the definition)
    bool GetGroupControlBack();                                                                 // 0x551c10 name: Android CPad::GetGroupControlBack (see the definition)
    bool DPadUpJustDown();                                                                 // 0x54f9d0 name: Android CPad::DPadUpJustDown (see the definition)
    bool WeaponJustDown(CPed* ped);                                                        // 0x550c60 name: Android CPad::WeaponJustDown (see the definition)
    unsigned char GetMeleeAttack(char a);                                                  // 0x550d60  (from TaskSimplePlayerOnFoot.cpp); name: Android CPad (buttons and disable flags agree)
    bool ShiftTargetLeftJustDown();                                                                 // 0x551280 name: Android CPad::ShiftTargetLeftJustDown (see the definition)
    bool ShiftTargetRightJustDown();                                                                 // 0x5512b0 name: Android CPad::ShiftTargetRightJustDown (see the definition)
    bool CollectPickupJustDown();                                                                 // 0x5514a0  (from unit_458e20.cpp); name: Android CPad (buttons and disable flags agree)
    void StopShaking(int a);                                                            // 0x550510 name: Android CPad::StopShaking (see the definition)
    bool ButtonCrossJustDown(); // 0x4dfb60 name: Android CPad::ButtonCrossJustDown (see the definition)
    int DPadRightJustDown();                                                                  // 0x443d40 name: Android CPad::DPadRightJustDown (see the definition)
    void DisableControlsShortCut();                                                                  // 0x443d60 name: Android CPad::DisableControlsShortCut (see the definition)
    void EnableControlsShortCut();                                                                  // 0x443d70 name: Android CPad::EnableControlsShortCut (see the definition)
    void SetDrunkInputDelay(int a);                                                            // 0x550470 name: Android CPad::SetDrunkInputDelay (see the definition)
    void UpdateMouse();                                                                 // 0x54fe60; name: Android CPad (same role)
    void Update(int index);                                                             // 0x552920; name: Android CPad (same role)
    bool GetHorn();                                                                 // 0x5508c0; name: Android CPad (buttons and disable flags agree)
    bool ButtonCircleJustDown();                                                                 // 0x54faf0 name: Android CPad::ButtonCircleJustDown (see the definition)
    bool LeftShoulder1JustDown();                                                                 // 0x54f930 name: Android CPad::LeftShoulder1JustDown (see the definition)
    __declspec(noinline) bool ButtonTriangleJustDown();                                            // 0x54fad0 name: Android CPad::ButtonTriangleJustDown (see the definition)
    bool RightShoulder1JustDown();                                                                 // 0x54f990 name: Android CPad::RightShoulder1JustDown (see the definition)
    bool StickUpJustPushed();                                                                 // 0x551380 stick up just pushed
    bool StickDownJustPushed();                                                                 // 0x5513b0 stick down just pushed
    bool StickLeftJustPushed();                                                                 // 0x5513e0 stick left just pushed
    bool StickRightJustPushed();                                                                 // 0x551410 stick right just pushed
    struct CControllerState* ReconcileTwoControllersInput(struct CControllerState* out, struct CControllerState* a, struct CControllerState* b); // 0x550010 name: Android CPad::ReconcileTwoControllersInput (see the definition)
    int RadioTrackSkipJustDown();                                                      // 0x4f3260 name: Android CPad::RadioTrackSkipJustDown (see the definition)
    bool NextStationJustUp();                                                           // 0x550fe0  (from AERadioTrackManager.cpp); name: Android CPad (buttons and disable flags agree)
    bool LastStationJustUp();                                                           // 0x551010  (from AERadioTrackManager.cpp); name: Android CPad (buttons and disable flags agree)
    // Fields: Android CPad names and order (Core/Pad.h); the PC build has no currentPadId, Phase is followed by Mode,
    // and HornHistory / HornHistoryIndex take Android's touch fields' place.
    CControllerState NewState;          // +0x0 (0x552920 copies it to OldState first; 0x550010 merges into it)
    CControllerState OldState;          // +0x30
    short SteeringLeftRightBuffer[10];  // +0x60 (0x550550 reads [0], the newest left stick x; 0x552920 shifts it)
    int DrunkDrivingBufferUsed;         // +0x74 (0x550470 SetDrunkInputDelay stores its argument here)
    CControllerState PCTempKeyState;    // +0x78 (set from keys by 0x7773a0, 0x7779e0; 0x552920 merges the three into NewState)
    CControllerState PCTempJoyState;    // +0xa8 (set from the pad's axes and buttons by 0x77c950, 0x53bbc0, 0x53bde0)
    CControllerState PCTempMouseState;  // +0xd8 (0x540360 passes it on)
    unsigned char Phase;                // +0x108 (0x5524d0 Clear stores 0 here when its second argument is set)
    char pad_109;                       // +0x109
    unsigned short Mode;                // +0x10a (saved with the simple variables, 0x5ed5f0) (name: gta-reversed, by use)
    short ShakeDur;                     // +0x10c (StartShake 0x550480: the longer shake stays)
    unsigned short DisablePlayerControls; // +0x10e (DisableControlsShortCut 0x443d60 sets bit 0x100)
    unsigned char ShakeFreq;            // +0x110 (StartShake and StartShake_Distance store the freq next to ShakeDur)
    unsigned char HornHistory[5];       // +0x111 one entry per frame (name: behaviour, 0x552920 writes the entry HornHistoryIndex picks)
    unsigned char HornHistoryIndex;     // +0x116 index into HornHistory, wrapped at 5 by 0x552920 (name: behaviour)
    char JustOutOfFrontEnd;             // +0x117
    bool bApplyBrakes;                  // +0x118
    bool bDisablePlayerEnterCar;        // +0x119
    bool bDisablePlayerDuck;            // +0x11a
    bool bDisablePlayerFireWeapon;      // +0x11b
    bool bDisablePlayerFireWeaponWithL1; // +0x11c
    bool bDisablePlayerCycleWeapon;     // +0x11d
    bool bDisablePlayerJump;            // +0x11e
    bool bDisablePlayerDisplayVitalStats; // +0x11f
    int LastTimeTouched;                // +0x120 (SetInputOccured 0x54fce0 stores gTimeMs, InputHowLongAgo 0x54fcf0 subtracts it)
    int AverageWeapon;                  // +0x124 (no use found)
    int AverageEntries;                 // +0x128 (no use found)
    unsigned int NoShakeBeforeThis;     // +0x12c a time: StartShake compares it with gTimeMs
    unsigned char NoShakeFreq;          // +0x130 (StartShake keeps the freq it compares with)
    char pad_131[0x3];                  // +0x131
};
typedef char CPad_size_check[sizeof(CPad) == 0x134 || sizeof(void*) != 4 ? 1 : -1];
extern CPad gPads[2]; // 0xc007e8 the two pads (GetPad 0x550530 indexes it)

// Defined in Pad.cpp
extern char gDebugKeyboardPad; // 0xc007a0 : debug pad on the keyboard
