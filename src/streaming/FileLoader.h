#pragma once

// declared for the units that call them (tools/declhome.py --move)
extern int gNumInstances;                                         // 0xc590f0
extern void* gInstances[4096];                                    // 0xc590f8
void Func_5cf8a0(int extra);                                      // 0x5cf8a0
void Func_5cfec0();                                                    // 0x5cfec0
void Func_5d3740();                                                    // 0x5d3740: streaming init
void Func_5d3b60();                                                    // 0x5d3b60: vehicle info
void Load2dEffect(const char* l);                               // 0x5d2050: 2dfx
int LoadAnimatedClump_5ce740(const char* l);                           // 0x5ce740: anim
void LoadAtomicFile(const char* name);                                 // 0x5ce030
void LoadAudioZone_5cf3d0(const char* l);                         // 0x5cf3d0
void LoadCarColours_5d0f40();                             // 0x5d0f40: carcols.dat
void LoadCarGenerator_5cedc0(const char* l, int ipl);             // 0x5cedc0
void LoadCarMods_5d0c70();                                // 0x5d0c70: carmods.dat
void LoadCarPathNode_5cea20(const char* l, int id, int i, bool water); // 0x5cea20
void LoadCdDirectory_5d2be0();                                    // 0x5d2be0
void LoadClumpFile_5ce090(const char* name);                           // 0x5ce090
int LoadClumpObject_5ce6c0(const char* l);                             // 0x5ce6c0: hier
bool LoadColFirstTime_5cf6a0(const char* buf, int size, unsigned char slot);  // 0x5cf6a0
void LoadCollisionFile_5cf4d0(const char* file, int slot); // 0x5cf4d0
void LoadCullZone_5cf1a0(const char* l);                          // 0x5cf1a0
void LoadEntryExit_5d2980(const char* l);                         // 0x5d2980
void LoadGarage_5cebe0(const char* l);                            // 0x5cebe0
void LoadLevel(const char* dat);                              // 0x5d3d30: IDE / IPL / ... list file
void LoadObjectData_5cfa50(const char* name, int a);                   // 0x5cfa50
void LoadObjectTypes_5d3070(const char* name);                         // 0x5d3070
int LoadObject_5ce340(const char* l);                                  // 0x5ce340: objs
void LoadOcclusionVolume_5cf2e0(const char* l, const char* file); // 0x5cf2e0
int LoadPathHeader_5ce850(const char* l, int* type);                   // 0x5ce850: path
int LoadPedObject_5d1e20(const char* l);                               // 0x5d1e20: peds
void LoadPedPathNode_5ce880(const char* l, int id, int i);             // 0x5ce880
void LoadPickup_5cee20(const char* l);                            // 0x5cee20
void LoadScene_5d3370(const char* name);                               // 0x5d3370: IPL
void LoadStuntJump_5cec80(const char* l);                         // 0x5cec80
void LoadTimeCycleModifier_5d2b10(const char* l);                 // 0x5d2b10
int LoadTimeObject_5ce4a0(const char* l);                              // 0x5ce4a0: tobj
void LoadTxdParent_5d1fc0(const char* l);                              // 0x5d1fc0: txdp
int LoadVehicleObject(const char* l);                           // 0x5d1570: cars
int LoadWeaponObject_5ce640(const char* l);                            // 0x5ce640: weap
void LoadZone_5cf110(const char* l);                              // 0x5cf110
void LoadingScreenFile_5cddb0(const char* name);                       // 0x5cddb0
char PedClassFromName_5d1360(const char* name);      // 0x5d1360
void SetBaseModelInfoFlags(CBaseModelInfo*, unsigned int); // 0x5ce130
extern void* gVehicleTxd_bc5dc4;                                     // 0xbc5dc4: the common vehicle dictionary
