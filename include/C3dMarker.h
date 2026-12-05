#pragma once
#include "Matrix.h"
#include "Vector.h"
// C3dMarker: a 3D marker (0xa0 bytes, 32 at 0xceab20; the name is gta-reversed's, the members ours from what
// 0x751860 / 0x74e660 / 0x74e7d0 do). Its ctor/dtor (0x74d320 / 0x74d330) are CStatic_74d320's in StaticObjects.h.
struct C3dMarker {
    CMatrix mat;         // +0x0
    char* atomic;        // +0x48 (cloned from the type's clump)
    void* material;      // +0x4c its first material
    unsigned short type; // +0x50 0x101 = free
    bool placed;         // +0x52 placed this frame
    char pad_53;
    int id;                   // +0x54
    unsigned char r, g, b, a; // +0x58
    unsigned short pulse;     // +0x5c
    short rotRate;            // +0x5e degrees per time step
    unsigned startTime;       // +0x60
    float pulseFrac;          // +0x64
    float stdSize;            // +0x68
    float size;               // +0x6c
    float brightness;         // +0x70
    float dist;               // +0x74 2D distance from the player (x 0.25 for type 2)
    CVector normal;           // +0x78
    short groundX, groundY;   // +0x84 (short) x / y of the last ground z fix (30000 = none)
    char pad_88[4];
    float roofZ;           // +0x8c z of what's within 1.5 below the position, or 65535
    CVector roofTestPos;   // +0x90
    unsigned roofTestTime; // +0x9c
    void Render();         // 0x74e7d0
    bool Init(int id, unsigned short type, float size, unsigned char r, unsigned char g, unsigned char b,
              unsigned char a, unsigned short pulse, float pulseFrac, short rotRate); // 0x74e660
    void FixGroundZ(float px, float py, float pz, float size);                        // 0x751420
    void DeleteMarkerObject();                                                        // 0x74e7a0
    bool IsZCoordinateUpToDate();                                                     // 0x74eaa0
    void SetZCoordinateIfNotUpToDate(float z);                                        // 0x751500
};
typedef char C3dMarker_size_check[sizeof(C3dMarker) == 0xa0 || sizeof(void*) != 4 ? 1 : -1];
