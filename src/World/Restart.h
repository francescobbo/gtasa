#pragma once

// declared for the units that call them (tools/declhome.py --move)
extern char gRespawnBasePointOverridden;             // 0xababf8
extern char gFadeInAfterNextArrest;                                                                                 // 0xababf9
extern char gFadeInAfterNextDeath;                                                                                 // 0xababfa
extern char gOverrideRestart;             // 0xababfb
extern float gExtraPoliceStationRestartHeading;                                                                    // 0xababfc
extern float gExtraPoliceStationRestartRadius;                                                                          // 0xabac00
extern float gExtraHospitalRestartHeading;                                                                    // 0xabac04
extern float gFloat;                                                                                 // 0xabac08
extern unsigned short gNumHospitalRestarts;              // 0xabac14
extern int gListBValue[10];                          // 0xabac18
extern float gListBRadius[10];                   // 0xabac40
extern int gListAValue[10];                          // 0xabac68
extern float gListARadius[10];                   // 0xabac90
extern CVector gListAPos[10];                 // 0xabacb8
extern CVector gListBPos[10];                 // 0xabad30
extern CVector gOverrideRestartPosition; // 0xabada8
extern CVector gPos;                                                                    // 0xabadb4
extern CVector gExtraPoliceStationRestartCoors;                                                                    // 0xabadc0
void AddToListA(const CVector* pos, float r, int v);                                     // 0x465030
void AddToListB(const CVector* pos, float r, int v);                                     // 0x465080
void Func_465110();                 // 0x465110 clears byte 0xababfb
void Func_465120(CVector v);                                                       // 0x465120
void Func_465150();                                         // 0x465150
void Func_465160(CVector pos, CVector* outPos, float* outHeading);                                    // 0x465160
void Func_465390(CVector pos, CVector* outPos, float* outHeading);                                    // 0x465390
void InitRestart();                        // 0x464ef0
void SetInfluencePosition(const CVector* pos, float radius);      // 0x4650d0
