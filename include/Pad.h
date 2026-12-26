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
    bool GetKeyJustDown(unsigned char key);                                    // 0x4dfb30
    bool GetAltJustDown();                                                          // 0x778d50
    bool GetTabJustDown();                                                          // 0x778d90
    short GetSteeringLeftRight();                                                                // 0x550550 the steering stick (also CPad: 0x550a50, 0x5509f0, 0x5505d0, 0x550610)
    short GetSteeringUpDown();                                                                // 0x550590
    short GetHandBrake();                                                                // 0x550a50 (the handbrake bit 0x20 of +0x428 follows it)  (from Bike.cpp)
    short GetBrake();                                                                   // 0x550a90 brake  (from Bike.cpp)
    bool GetExitVehicle();                                                                 // 0x550ae0  (from Bike.cpp)
    short GetAccelerate();                                                              // 0x550e10 accelerate  (from Bike.cpp)
    short CarGunJustDown();                                                                // 0x5509f0
    bool GetAccelerateJustDown();                                                                 // 0x550e60  (from Entity/Vehicle/Bmx.cpp)
    bool GetLookLeft();                                                                 // 0x5507b0  (from Automobile.cpp)
    bool GetLookRight();                                                                 // 0x5507f0  (from Automobile.cpp)
    bool GetLookBehindForCar();                                                                 // 0x550850  (from Automobile.cpp)
    short GetCarGunFired();                                                                // 0x5509a0
    short GetPedWalkLeftRight();                                                                // 0x550650
    bool ExitVehicleJustDown();                                                                 // 0x550b30  (from PoolInstances.cpp)
    bool GetTarget();                                                                 // 0x5510a0  (from PoolInstances.cpp)
    unsigned int FirstPersonWalkLeftRight(CPed* ped);                                              // 0x551810
    unsigned int FirstPersonWalkUpDown(CPed* ped);                                              // 0x551860
    short GetCarGunUpDown();                                                                // 0x5505d0  (from Entity/Vehicle/AutomobileHydraulics.cpp)
    short GetCarGunLeftRight();                                                                // 0x550610  (from Entity/Vehicle/AutomobileHydraulics.cpp)
    bool HornJustDown();                                                                 // 0x550910  (from Entity/Vehicle/AutomobileHydraulics.cpp)
    bool GetHydraulicJump();                                                                 // 0x550980
    static CPad* GetPad(int i);                                                         // 0x550530
    void ClearMouseHistory();                                                          // 0x5526e0
    void StartShake_Distance(short dur, unsigned char freq, float x, float y, float z); // 0x552730 (only near the camera)
    void StartShake(int dur, unsigned char freq, int c);                          // 0x550480  (from TheScripts.cpp) (CBike rumble on impact/roughness)
    short GetPedWalkUpDown();                                                                // 0x550700
    void SetInputOccured();                                                                 // 0x54fce0
    int InputHowLongAgo();                                                                  // 0x54fcf0
    bool DuckJustDown();                                                                 // 0x551150
    bool JumpJustDown();                                                                 // 0x5511a0
    bool GetSprint();                                                                 // 0x5511d0  (from TaskSimplePlayerOnFoot.cpp)
    bool ConversationYesJustDown();                                                                 // 0x551c30
    bool ConversationNoJustDown();                                                                 // 0x551c60
    bool GetForceCameraBehindPlayer();                                                                 // 0x551510
    short AimWeaponLeftRight(CPed* ped);                                                       // 0x551a80  (from Camera.cpp)
    short AimWeaponUpDown(CPed* ped);                                                       // 0x551b10
    bool GetLookBehindForPed();                                                                 // 0x5508a0
    bool CycleCameraModeUpJustDown();                                                                 // 0x550ec0
    bool CycleCameraModeDownJustDown();                                                                 // 0x550f20
    bool CycleCameraModeJustDown();                                                                 // 0x550f60
    bool GetEnterTargeting();                                                                 // 0x5510e0  (from Camera.cpp)
    short LookAroundLeftRight();                                                                // 0x5518b0
    int LookAroundUpDown();                                                                  // 0x5519c0
    bool SniperZoomIn();                                                                 // 0x551560
    bool SniperZoomOut();                                                                 // 0x5515b0
    unsigned short FirstPersonAimLeftRight(class CPed* ped);                                             // 0x551600
    short FirstPersonAimUpDown(class CPed* ped);                                                      // 0x551700
    void StartShake_Train(float x, float y);                                                 // 0x552810 StartShake variant by distance
    bool GetJump();                                                                 // 0x551180
    bool GetDuck();                                                                 // 0x551130
    bool GetEscapeJustDown();                                                                 // 0x5869a0
    bool GetMouseWheelForwardJustDown();                                                                 // 0x590230
    bool GetMouseWheelBackwardJustDown();                                                                 // 0x590250
    bool GetFirstXButtonMouseButtonJustDown();                                                                 // 0x590270
    bool GetSecondXButtonMouseButtonJustDown();                                                                 // 0x590290
    short GetDisplayVitalStats(class CPed* ped);                                                      // 0x5512e0  (from menu/MenuMgr.cpp)
    void Clear(bool a, bool b);                                                         // 0x5524d0  (from GameStartup.cpp)
    bool SprintJustDown();                                                                 // 0x551220  (from PlayerPed.cpp)
    char MeleeAttackJustDown(bool b);                                                           // 0x550db0  (from CarEnterExit.cpp)
    int GetWeapon(CPed* ped);                                                         // 0x550b90  (from Entity/Ped/PlayerPedControl.cpp)
    bool CycleWeaponLeftJustDown();                                                                 // 0x551040 previous weapon  (from Entity/Ped/PlayerPedControl.cpp)
    bool CycleWeaponRightJustDown();                                                                 // 0x551070 next weapon  (from Entity/Ped/PlayerPedControl.cpp)
    bool GetGroupControlForward();                                                                 // 0x551bf0
    bool GetGroupControlBack();                                                                 // 0x551c10
    bool DPadUpJustDown();                                                                 // 0x54f9d0
    bool WeaponJustDown(CPed* ped);                                                        // 0x550c60
    unsigned char GetMeleeAttack(char a);                                                  // 0x550d60  (from TaskSimplePlayerOnFoot.cpp)
    bool ShiftTargetLeftJustDown();                                                                 // 0x551280
    bool ShiftTargetRightJustDown();                                                                 // 0x5512b0
    bool CollectPickupJustDown();                                                                 // 0x5514a0  (from unit_458e20.cpp)
    void StopShaking(int a);                                                            // 0x550510
    bool ButtonCrossJustDown(); // 0x4dfb60
    int DPadRightJustDown();                                                                  // 0x443d40
    void DisableControlsShortCut();                                                                  // 0x443d60
    void EnableControlsShortCut();                                                                  // 0x443d70
    void SetDrunkInputDelay(int a);                                                            // 0x550470
    void UpdateMouse();                                                                 // 0x54fe60
    void Update(int index);                                                             // 0x552920
    bool GetHorn();                                                                 // 0x5508c0
    bool ButtonCircleJustDown();                                                                 // 0x54faf0
    bool LeftShoulder1JustDown();                                                                 // 0x54f930
    __declspec(noinline) bool ButtonTriangleJustDown();                                            // 0x54fad0
    bool RightShoulder1JustDown();                                                                 // 0x54f990
    bool StickUpJustPushed();                                                                 // 0x551380 stick up just pushed
    bool StickDownJustPushed();                                                                 // 0x5513b0 stick down just pushed
    bool StickLeftJustPushed();                                                                 // 0x5513e0 stick left just pushed
    bool StickRightJustPushed();                                                                 // 0x551410 stick right just pushed
    struct CControllerState* ReconcileTwoControllersInput(struct CControllerState* out, struct CControllerState* a, struct CControllerState* b); // 0x550010
    int RadioTrackSkipJustDown();                                                      // 0x4f3260
    bool NextStationJustUp();                                                           // 0x550fe0  (from AERadioTrackManager.cpp)
    bool LastStationJustUp();                                                           // 0x551010  (from AERadioTrackManager.cpp)
    // Fields: the PC build has no currentPadId, Phase is followed by Mode,
    // and HornHistory / HornHistoryIndex take the place of the touch fields.
    CControllerState NewState;          // +0x0 (0x552920 copies it to OldState first; 0x550010 merges into it)
    CControllerState OldState;          // +0x30
    short SteeringLeftRightBuffer[10];  // +0x60 (0x550550 reads [0], the newest left stick x; 0x552920 shifts it)
    int DrunkDrivingBufferUsed;         // +0x74 (0x550470 SetDrunkInputDelay stores its argument here)
    CControllerState PCTempKeyState;    // +0x78 (set from keys by 0x7773a0, 0x7779e0; 0x552920 merges the three into NewState)
    CControllerState PCTempJoyState;    // +0xa8 (set from the pad's axes and buttons by 0x77c950, 0x53bbc0, 0x53bde0)
    CControllerState PCTempMouseState;  // +0xd8 (0x540360 passes it on)
    unsigned char Phase;                // +0x108 (0x5524d0 Clear stores 0 here when its second argument is set)
    char pad_109;                       // +0x109
    unsigned short Mode;                // +0x10a (saved with the simple variables, 0x5ed5f0)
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

// declared for the units that call them (tools/declhome.py --move)
extern char gInvertControls;                    // 0xc007a2
void ClearKeyboardStates();                                                           // 0x54fcc0: clear keyboard states
void Func_552b60();             // 0x552b60
int* GetJustPressedKey(int* key); // 0x551ef0: keyboard key pressed now
void StopPadsShaking();                                        // 0x552b40
void UpdatePads();     // 0x552d70
void UpdatePads_552df0();          // 0x552df0 (a wrapper of 0x552d70: the original calls the wrapper here)
