#pragma once

// declared for the units that call them (tools/declhome.py --move)
struct CDecision;
extern int g_945720_623; // 0x945720
extern int g_945724_623; // 0x945724
extern ObjectPool<CPedIntelligence>* gPedIntelPool;         // 0xc018d8
extern int gDeadPedWalkingTimer;             // 0xc97e80
int Func_6243d0(const char* name, unsigned char type, bool group);                                  // 0x6243d0
CEntity* GetTouchingVehicle(CPed* ped);                     // 0x624b60 a vehicle touching the ped, or 0
void ReStartDecisionMakers();                        // 0x624350
void RemoveDecisionMaker(int i);                            // 0x624030
extern int gScanIntervalMs; // 0x94571c scan interval (ms)

// declared for the units that call them (tools/declhome.py --move)
struct CDecision;
bool LoadDecisionFile_623cd0(const char* name, CDecision* out); // 0x623cd0
