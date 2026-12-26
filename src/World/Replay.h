#pragma once

// Defined in Replay.cpp
class CPed;
void TakeRemoteControlledCarFromPlayer(unsigned char a0); // 0x45f3e0 (Replay.cpp)
void RecordPedDeleted(CPed* p); // 0x463450
void RecordVehicleDeleted(CVehicle* v); // 0x4633e0

// declared for the units that call them (tools/declhome.py --move)
struct tReplayAnimState;
struct tReplayClothesBlock;
struct tReplayCursor;
struct tReplayPedBlock;
extern char gDebugReplayKeys;         // 0x914ac4
extern CCamera* gReplaySavedCamera;                                                                                             // 0x9f74c4 (defined below)
void ClearReplayRecordedFlags();                                              // 0x4619f0 (below)
void DisplayReplayText();                    // 0x460870
void EmptyReplayBuffer();                        // 0x4634c0
void FinishReplayPlayback();                        // 0x463900
void Func_45f6b0();                                        // 0x45f6b0
void Func_45f6c0();                                        // 0x45f6c0
void Func_4609b0();                                              // 0x4609b0
char Func_460aa0();                          // 0x460aa0
void Func_4616c0();
void Func_461940();
void Func_461a70();
CPed* Func_461bd0();
void Func_461ff0();
void Func_462d80(); // 0x462d80 (the buffer is full)
void Func_4637d0();
void Func_463850();
void Func_463a40();
void Func_464970(int a, float b, float c, float d, int e);       // 0x464970
void Func_464c20();                                              // 0x464c20 (loads replay.rep)
void Func_464d40();                                              // 0x464d40 playback step
void InitReplay();                                              // 0x462c70
void RecordThisFrame_462de0();                                   // 0x462de0
void RestoreStateAfterPlayback();
void UpdateReplay();                             // 0x464da0
extern char gReplayBufferState[8];                               // 0x9f7540: 1 full, 2 current
extern CPlayerInfo gReplayPlayerInfo;                            // 0xabaa60 the replay's saved copy of gPlayerInfos[0]

// declared for the units that call them (tools/declhome.py --move)
void Func_4610f0(CPed* param_1, float param_2, tReplayCursor* param_3);
CPed* Func_461500(tReplayPedBlock* rec, char param_2, const tReplayClothesBlock* clothes);
unsigned int PlayBackThisFrame(tReplayCursor* param_1, float param_2, unsigned int* param_3);
void StorePedAnimation_45f6d0(CPed* ped, tReplayAnimState* out); // 0x45f6d0
