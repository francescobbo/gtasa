#pragma once
#include "Vector.h"
class CEntity;
// CGarage: one garage (0xd8 bytes, 50 at 0x9e3ac0, count at 0x9e3ab4). Name from the code's own strings
// (garage names "+0x44") and behaviour; field names from behaviour (corner, edge directions, bounds, door).
// The first 15 floats are saved as a block (CSaveGarage), so they stay adjacent in this order.
class CGarage {
public:
    __declspec(noinline) bool IsPointInsideGarage(CVector pos, float margin); // 0x44b6a0 (every caller copies the CVector by value)
    bool IsVehicleAccepted(char* v);                           // 0x44a5f0
    float CalcDistToGarageRectangleSquared(float x, float y);  // 0x44ac70
    bool IsEntityEntirelyOutside(CEntity* e, float margin);    // 0x44bd90
    bool IsPlayerOutsideGarage(float margin);                  // 0x44bee0
    bool IsEntityEntirelyInside3D(CEntity* e, float margin);   // 0x44bc40
    bool IsStaticPlayerCarEntirelyInside();                    // 0x44dbe0
    void Update(int index);                                    // 0x44dfa0
    __declspec(noinline) bool IsPointInside(CVector p);        // 0x44b600
    void RemoveWreckedOrTippedCarsInside();                    // 0x44cdf0
    void RemoveWreckedCarsInside();                            // 0x44cec0
    void Func_44b210(char* storedCars);                        // 0x44b210
    bool Func_44b420(char* storedCars);                        // 0x44b420
    bool Func_44b490(char* storedCars);                        // 0x44b490
    __declspec(noinline) bool Func_44bf80(char* v);            // 0x44bf80
    bool IsCarTooBig(char* v, float margin);                   // 0x44c100
    bool Func_44c1b0(char* except);                            // 0x44c1b0
    void Func_44c2d0(char* v);                                 // 0x44c2d0
    bool Func_44c590();                                        // 0x44c590
    int Func_44c690(char* v);                                  // 0x44c690
    void Func_44c720();                                        // 0x44c720
    void Func_44c9c0(char* storedCars, int a);                 // 0x44c9c0
    void Func_44cb10(char* storedCars, int a);                 // 0x44cb10
    void Func_44d210(char** door1, char** door2);              // 0x44d210 the two door objects nearest the garage
    bool Func_44da00();                                        // 0x44da00
    bool Func_44daf0();                                        // 0x44daf0
    bool Func_44dd90();                                        // 0x44dd90
    void Func_44d0a0(int param_2);                             // 0x44d0a0 (reads the bounds +0x28..+0x34)
    unsigned int Func_44c480(int param_2);                     // 0x44c480
    void Func_44ac40();                                        // 0x44ac40 door state 0, 2 or 5 becomes 3
    void Func_44ac60();                                        // 0x44ac60 door state 1 or 3 becomes 2
    void Func_449f40(unsigned char a0);                        // 0x449f40 m_doorState = a0

    float m_baseX;          // +0x0 corner
    float m_baseY;          // +0x4
    float m_bottomZ;        // +0x8
    float m_dir1X;          // +0xc first edge direction (normalised)
    float m_dir1Y;          // +0x10
    float m_dir2X;          // +0x14 second edge direction (normalised)
    float m_dir2Y;          // +0x18
    float m_topZ;           // +0x1c
    float m_len1;           // +0x20 length of the first edge
    float m_len2;           // +0x24 length of the second edge
    float m_minX;           // +0x28 xy bounds
    float m_maxX;           // +0x2c
    float m_minY;           // +0x30
    float m_maxY;           // +0x34
    float m_doorPos;        // +0x38 0 closed .. 1 open
    int m_timer;            // +0x3c (also 0x5eee30 loads it)
    char* field_40;         // +0x40 the target vehicle (cleared on load, 0x5eee30)
    char m_name[8];         // +0x44
    unsigned char m_type;   // +0x4c
    unsigned char m_doorState; // +0x4d
    unsigned char field_4e; // +0x4e flags (bit 3, 4, 5 from AddGarage flags; bit 7 script; bits 4 and 6 read)
    unsigned char field_4f; // +0x4f copy of the type
    char pad_50[0x88];      // +0x50 door audio (CAEDoorAudioEntity, 0x4e7150)
};
typedef char CGarage_size_check[sizeof(CGarage) == 0xd8 || sizeof(void*) != 4 ? 1 : -1];
extern CGarage gGarages[50];         // 0x9e3ac0
extern CGarage* gGarageInside;       // 0xbfcc64 the garage the player is entirely inside (this frame)
extern CGarage* gGarageNotOutside;   // 0xbfcc68 a garage the player's vehicle is not entirely outside of
extern CGarage* gPrevGarageInside;   // 0x9e3a68 gGarageInside of the frame before
