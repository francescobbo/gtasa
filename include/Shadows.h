#pragma once
#include <stdint.h>
#include "Vector.h"
// Shadow records (class names from gta-reversed, matched by size and use; field names are ours).
// polygon bunch of a static shadow (gta-reversed CPolyBunch), 0x68 bytes
struct CPolyBunch {
    CVector pts[7];        // +0x0
    CPolyBunch* next; // +0x54
    short n;               // +0x58
    unsigned char u[7];    // +0x5a
    unsigned char v[7];    // +0x61
};
typedef char CPolyBunch_size_check[sizeof(CPolyBunch) == 0x68 || sizeof(void*) != 4 ? 1 : -1];
// static shadows (48 of 0x40 at 0xce4f30)
struct CStaticShadow {
    __declspec(noinline) void Free(); // 0x746dd0 its polygons back to the free list
    uintptr_t id;                     // +0x0 the key of the shadow's owner: an address plus a small slot number, as a number (gta-reversed: uint32 id)
    CPolyBunch* polys;                // +0x4 (0: slot free)
    unsigned time;                    // +0x8
    CVector pos;                      // +0xc
    float fx, fy, sx, sy;             // +0x18
    float zDist;                      // +0x28
    float scale;                      // +0x2c
    void* texture;                    // +0x30
    short intensity;                  // +0x34
    unsigned char type;               // +0x36
    unsigned char r, g, b;            // +0x37
    char justCreated;                 // +0x3a
    char m_bRendered;                 // +0x3b: rendered this frame (0x747b60); gta-reversed m_bRendered, by use in RealTimeShadow.cpp
    char temporary;                   // +0x3c
    char light;                       // +0x3d lighting of the last shadow triangle (the *light out-param of 0x747e70, passed as (char*)s + 0x3d by 0x74af30)
    char pad_3e[2];
};
typedef char CStaticShadow_size_check[sizeof(CStaticShadow) == 0x40 || sizeof(void*) != 4 ? 1 : -1];
// a permanent shadow: the first free slot, else the oldest small one (front and side under 0.5) (RealTimeShadow.cpp)
void AddPermanentShadow(unsigned char type, void* tex, CVector* pos, float fx, float fy, float sx, float sy,
                               short intensity, unsigned char r, unsigned char g, unsigned char b, float zDist,
                               unsigned life, float scale); // 0x746680
void Func_746350(int a0); // 0x746350 empty (RealTimeShadow.cpp)
// shadows registered for this frame (gta-reversed CRegisteredShadow)
struct CRegisteredShadow {
    CVector pos;           // +0x0
    float fx, fy, sx, sy;  // +0xc
    float zDist;           // +0x1c
    float scale;           // +0x20
    void* texture;         // +0x24
    void* realTime;        // +0x28
    short intensity;       // +0x2c
    unsigned char type;    // +0x2e
    unsigned char r, g, b; // +0x2f
    unsigned char flags;   // +0x32 bit 0 drawOnWater, bit 2 drawOnBuildings
    char pad_33;
};
typedef char CRegisteredShadow_size_check[sizeof(CRegisteredShadow) == 0x34 || sizeof(void*) != 4 ? 1 : -1];
// permanent shadows (gta-reversed CPermanentShadow)
struct CPermanentShadow {
    CVector pos;  // +0x0
    float fx, fy; // +0xc front
    float sx, sy; // +0x14 side
    float zDist;  // +0x1c
    float m_fScale;        // +0x20 (gta-reversed m_fScale; by use: the scale argument of the store function)
    unsigned start;        // +0x24
    unsigned life;         // +0x28
    void* texture;         // +0x2c
    short intensity;       // +0x30
    unsigned char type;    // +0x32 4 / 8 petrol, 5 lit, 6 burning, 7 catching
    unsigned char r, g, b; // +0x33
    char pad_36[2];
};
typedef char CPermanentShadow_size_check[sizeof(CPermanentShadow) == 0x38 || sizeof(void*) != 4 ? 1 : -1];

extern void* gShadowTextures[12]; // 0xcdb2f0

// Defined in RealTimeShadow.cpp
extern float gShadowDisplacementY[16]; // 0xc0d068
extern float gShadowDisplacementX[16]; // 0xc0d0a8
extern float gShadowSideY[16]; // 0xc0d0e8
extern float gShadowSideX[16]; // 0xc0d128
extern float gShadowFrontY[16]; // 0xc0d168
extern float gShadowFrontX[16]; // 0xc0d1a8

// Defined in StaticShadows.cpp
class CEntity;
class CVehicle;
void StoreShadowForPedObject(CEntity* e, float a, float b, float c, float d, float e2, float f); // 0x747290
void UpdateBmxVehicleShadow(CVehicle* vehicle, int kind); // 0x74b5d0 (RealTimeShadow.cpp)
extern float gRtShadowRange2; // 0xcdb32c
void StoreVehicleLightShadow(CVehicle* vehicle, uintptr_t idOffset, void* texture, CVector* pos,
                                    float frontX, float frontY, float sideX, float sideY, unsigned char r, unsigned char g,
                                    unsigned char b, float rearRange); // 0x74bdc0
class CPtrNode;
// the next entity of a sector list that a shadow can fall on (defined in RealTimeShadow.cpp, which gives skip1e = true)
CEntity* NextShadowEntity(CPtrNode*& n, float minX, float minY, float maxX, float maxY, CVector* pos, float zDist, bool upright, bool skip1e);
bool StoreStaticShadow(uintptr_t id, unsigned char type, void* tex, CVector* pos, float fx, float fy, float sx, float sy,
                       short intensity, unsigned char r, unsigned char g, unsigned char b, float zDist, float scale,
                       float drawDist, char temporary, float upDist); // 0x74b1d0
