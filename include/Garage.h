#pragma once
#include "AEDoorAudioEntity.h"
#include "Vector.h"
#include "Vector2D.h"
class CEntity;
class CPlaceable;
class CObject;
class CPhysical;
struct CStoredCar;
// CGarage: one garage (0xd8 bytes, 50 at 0x9e3ac0, count at 0x9e3ab4). Name from the code's own strings
// (garage names "+0x44") and behaviour. Field and method names from gta-reversed (Garage.h), whose layout
// is the same offset for offset (checked against this unit's accesses); methods matched by behaviour.
// The first 15 floats are saved as a block (CSaveGarage), so they stay adjacent in this order.
class CGarage {
public:
    CGarage();                                                // 0x449fc0 (the static initializer's element constructor)
    ~CGarage();                                               // 0x449ff0
    __declspec(noinline) bool IsPointInsideGarage(CVector pos, float margin); // 0x44b6a0 (every caller copies the CVector by value)
    bool RightModTypeForThisGarage(CVehicle* v);                           // 0x44a5f0
    float CalcDistToGarageRectangleSquared(float x, float y);  // 0x44ac70
    bool IsEntityEntirelyOutside(CEntity* e, float margin);    // 0x44bd90
    bool IsPlayerOutsideGarage(float margin);                  // 0x44bee0
    bool IsEntityEntirelyInside3D(CEntity* e, float margin);   // 0x44bc40
    bool IsStaticPlayerCarEntirelyInside();                    // 0x44dbe0
    void Update(int index);                                    // 0x44dfa0
    __declspec(noinline) bool IsPointInside(CVector p);        // 0x44b600
    void TidyUpGarage();                    // 0x44cdf0
    void TidyUpGarageClose();                            // 0x44cec0
    void NeatlyLineUpStoredCars(CStoredCar* storedCars);                        // 0x44b210
    bool RestoreCarsForThisHideOut(CStoredCar* storedCars);                        // 0x44b420
    bool RestoreCarsForThisImpoundingGarage(CStoredCar* storedCars);                        // 0x44b490
    __declspec(noinline) bool IsEntityTouching3D(CEntity* v);         // 0x44bf80
    bool EntityHasASphereWayOutsideGarage(CEntity* v, float margin);                   // 0x44c100
    bool IsAnyOtherCarTouchingGarage(CPhysical* except);                            // 0x44c1b0
    void ThrowCarsNearDoorOutOfGarage(CVehicle* v);                                 // 0x44c2d0
    bool IsAnyCarBlockingDoor();                                        // 0x44c590
    int CountCarsWithCenterPointWithinGarage(CVehicle* v);                                  // 0x44c690
    void RemoveCarsBlockingDoorNotInside();                                        // 0x44c720
    void StoreAndRemoveCarsForThisHideOut(CStoredCar* storedCars, int a);                 // 0x44c9c0
    void StoreAndRemoveCarsForThisImpoundingGarage(CStoredCar* storedCars, int a);                 // 0x44cb10
    void FindDoorsWithGarage(CObject** door1, CObject** door2);        // 0x44d210 the two door objects nearest the garage
    bool SlideDoorOpen();                                        // 0x44da00
    bool SlideDoorClosed();                                        // 0x44daf0
    bool IsGarageEmpty();                                        // 0x44dd90
    void CenterCarInGarage(CPlaceable* param_2);                             // 0x44d0a0 (reads the bounds +0x28..+0x34)
    unsigned int IsAnyOtherPedTouchingGarage(CEntity* param_2);                // 0x44c480
    void OpenThisGarage();                                        // 0x44ac40 door state 0, 2 or 5 becomes 3
    void CloseThisGarage();                                        // 0x44ac60 door state 1 or 3 becomes 2
    void Func_449f40(unsigned char a0);                        // 0x449f40 m_doorState = a0
    unsigned char Func_449f50();                                // 0x449f50 m_doorState
    int Func_44b760();                                          // 0x44b760 result selected from m_nType

    CVector m_vPosn;         // +0x0 corner (x, y, bottom z)
    CVector2D m_vDirectionA; // +0xc first edge direction (normalised)
    CVector2D m_vDirectionB; // +0x14 second edge direction (normalised)
    float m_fTopZ;           // +0x1c
    float m_fWidth;           // +0x20 length of the first edge
    float m_fHeight;           // +0x24 length of the second edge
    float m_fLeftCoord;           // +0x28 xy bounds
    float m_fRightCoord;           // +0x2c
    float m_fFrontCoord;           // +0x30
    float m_fBackCoord;           // +0x34
    float m_fDoorPosition;        // +0x38 0 closed .. 1 open
    unsigned int m_nTimeToOpen;   // +0x3c (also 0x5eee30 loads it)
    CVehicle* m_pTargetCar;     // +0x40 the target vehicle (cleared on load, 0x5eee30)
    char m_anName[8];         // +0x44
    unsigned char m_nType;   // +0x4c
    unsigned char m_nDoorState; // +0x4d
    unsigned char m_nFlags; // +0x4e flags (bit 3, 4, 5 from AddGarage flags; bit 7 script; bits 4 and 6 read)
    unsigned char m_nOriginalType; // +0x4f copy of the type
    CAEDoorAudioEntity m_GarageAudio; // +0x50 (0x88 bytes)
};
typedef char CGarage_size_check[sizeof(CGarage) == 0xd8 || sizeof(void*) != 4 ? 1 : -1];
extern CGarage gGarages[50];         // 0x9e3ac0
extern CGarage* gPrevGarageInside;   // 0x9e3a68 gCamera.m_pToGarageWeAreIn of the frame before

bool IsPointInAGarageCameraZone(CVector pt); // 0x44cc60
char CameraShouldBeOutside(); // 0x44b520

// Defined in Garages.cpp
void ShowGarageMessage(const char* key, short num1, unsigned short time, short num2); // 0x44aa80
