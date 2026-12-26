#pragma once
struct CVector;

// Static-only class: only its static functions are declared.

class CGarages {
public:
    static bool IsPointWithinAnyGarage(CVector* position); // 0x44b8f0
};

// declared for the units that call them (tools/declhome.py --move)
struct CStoredCar;
struct CVehiclePoolSlot;
extern int gLastResprayGarage;                                                         // 0x9e3a6c
extern char gCamShouldBeOutside;                                                                  // 0x9e3a74
extern char gNoResprays;                       // 0x9e3a75
extern char gRespraysAreFree;                                                   // 0x9e3a76 (resprays don't charge)
extern char gNoBombCharge;                                                             // 0x9e3a77 (bomb shops don't charge)
extern int gCarTypesCollected[4];                                                             // 0x9e3a7c
extern int gPoliceCarsCollected;                                                                // 0x9e3a8c
extern int gBankVansCollected;                                                                // 0x9e3a90
extern int gCarsCollected;                                                                // 0x9e3a94
extern int gMsgNum2;             // 0x9e3a9c
extern int gMsgNum1;             // 0x9e3aa0
extern unsigned gGarageMsgEnd;                                                          // 0x9e3aac
extern unsigned gGarageMsgStart;                                                        // 0x9e3ab0
unsigned short AddGarage_44a0c0(float x1, float y1, float z1, float x2, float y2, float x3, float y3, float ztop,
                                char type, int, const char* name, unsigned char flags); // 0x44a0c0
bool CanBeResprayed_44a890(CVehicle* v);                                               // 0x44a890
void ClearGarageFlag2(short garage);                                  // 0x44abc0
int FindGarageForObject_44d5a0(CEntity* obj); // 0x44d5a0 (alias against same-unit inlining)
short FindGarageIndex(const char* name);              // 0x44a550
void Func_44a000(); // 0x44a000
void Func_44bb30(char a0);                                  // 0x44bb30
void Func_44d000();                                                                                     // 0x44d000
extern void Func_44d3c0();                                                                                                                                 // 0x44d3c0
int Func_44d460(char type);                                                            // 0x44d460
void Func_44d740(CVehicle* param_1);                             // 0x44d740
void GiveDetonator_44b530();                                                           // 0x44b530
void InitGarages();                        // 0x44bb60
void InitialiseGarageAudio();              // 0x44a090
bool IsField4dZero(short i);                                                                                 // 0x44ac20 garage record byte +0x4d is zero
bool IsGarageDoorState1Or4(short i);                                                              // 0x44abf0
bool IsModelGarageDoor(int model);                                                                              // 0x44bae0
bool IsPointInsideAnyGarage(const CVector* p); // 0x44b7e0
void PrintGarageMessages();               // 0x44a660
void SetGarageFlag2(short i);            // 0x44aba0
void SetGarageType(short i, unsigned char type, int unused); // 0x44a5a0
int StoredCarsIndex_44b9c0(int type);                                                  // 0x44b9c0
void UpdateGarages_450010();                      // 0x450010

// declared for the units that call them (tools/declhome.py --move)
extern CStoredCar gStoredCars[20][4];                                                   // 0x9e2668 (defined below)
void Func_44ab30(short a0, CVehiclePoolSlot* a1); // 0x44ab30
