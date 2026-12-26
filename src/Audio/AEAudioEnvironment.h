#pragma once

class CEntity;
struct CVector;

void GetPositionRelativeToCamera(CVector* out, CVector* position);                            // 0x4e2400
float GetDopplerRelativeFrequency(float d0, float d1, unsigned t0, unsigned t1, float scale); // 0x4e2110
float GetDistanceAttenuation(float distance);                                                 // 0x4e2220
float GetDirectionalMikeAttenuation(CVector* direction);                                      // 0x4e2280
void GetEntityPositionRelativeToCamera(CVector* out, CEntity* e);                             // 0x4e26d0
void GetReverbEnvironmentAndDepth(char* type, int* level);                                    // 0x4e2320
