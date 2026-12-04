#pragma once
#include <windows.h>
#include <stdio.h>
#include <stddef.h>

int ConvertFromBytesToMS(int bytes, int rate, unsigned short channels);     // 0x4e4540
int ConvertFromMSToBytes(int ms, int rate, unsigned short channels);        // 0x4e45a0
int ConvertFromBytesToMSCopy(int bytes, int rate, unsigned short channels); // 0x4e4610
int ConvertFromMSToBytesCopy(int ms, int rate, unsigned short channels);    // 0x4e4670

// gta-reversed's CAEAudioUtility (static helpers of the audio code). No instances.
class CAEAudioUtility {
public:
    static unsigned __int64 GetCurrentTimeInMS(); // 0x4e44e0 milliseconds (QueryPerformanceCounter)
};

// Shared function interfaces; one declaration per compatible signature.
class CEntity;
struct CVector;
bool AreAudioFloatsEqual(float a, float b, float eps);                                        // 0x4fa550
void GetPositionRelativeToCamera(CVector* out, CVector* position);                            // 0x4e2400
float RandomFloatInRange(float lo, float hi);                                                 // 0x4e4280
float GetDopplerRelativeFrequency(float d0, float d1, unsigned t0, unsigned t1, float scale); // 0x4e2110
float GetDistanceAttenuation(float distance);                                                 // 0x4e2220
float GetDirectionalMikeAttenuation(CVector* direction);                                      // 0x4e2280
bool IsTrackRemoved(int track);                                                               // 0x4f32c0
DWORD WINAPI ThreadProc_5002f0(LPVOID param);                                                 // 0x5002f0
int RandomTrackIndex(int lo, int hi);                                                         // 0x4e4240
bool RandomBool(float p);                                                                     // 0x4e42c0
float AudioLog10(float x);                                                                    // 0x4e44b0
bool GetBankAndSoundFromScriptSlotAudioEvent(int* id, int* bank, int* sfx, int slot);         // 0x4e4310
void* FindVehicleOfPlayer();                                                                  // 0x4e4470
void Func_4f1eb0();                                                                           // 0x4f1eb0
void Func_4f1f50();                                                                           // 0x4f1f50
void DisableHelicoptors();                                                                    // 0x5008d0
void EnableHelicoptors();                                                                     // 0x5008e0
void GetEntityPositionRelativeToCamera(CVector* out, CEntity* e);                             // 0x4e26d0
float GetPiecewiseLinear(float x, short n, float* table);                                     // 0x4e43e0
void GetReverbEnvironmentAndDepth(char* type, int* level);                                    // 0x4e2320
