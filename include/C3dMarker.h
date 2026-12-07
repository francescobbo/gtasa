#pragma once
#include <stdint.h>
#include "Matrix.h"
#include "Vector.h"
#include "RGBA.h"
// C3dMarker: a 3D marker (0xa0 bytes, 32 at 0xceab20; the name is gta-reversed's, the members ours from what
// 0x751860 / 0x74e660 / 0x74e7d0 do).
struct C3dMarker {
    C3dMarker();  // 0x74d320 (the matrix's attached rw matrix cleared)
    ~C3dMarker(); // 0x74d330 (the matrix's destructor)
    CMatrix mat;         // +0x0
    struct RpAtomic* atomic; // +0x48 (cloned from the type's clump)
    struct RpMaterial* material; // +0x4c its first material (set from matList.materials[0]; colour at +4 of it)
    short type;          // +0x50 0x101 = free (read as a signed short by Render)
    bool placed;         // +0x52 placed this frame
    bool m_IsActive;     // +0x53 gta-reversed name (same offset, after placed; by use: set after the frame update, tested by the render loop, cleared with placed)
    intptr_t id;              // +0x54 the owner's id: often an address (a script's this + ip, an entity) as a number
    CRGBA m_colour;           // +0x58 (r, g, b, a; copied whole into the material's colour at +4 by Render)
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
    bool Init(intptr_t id, unsigned short type, float size, unsigned char r, unsigned char g, unsigned char b,
              unsigned char a, unsigned short pulse, float pulseFrac, short rotRate); // 0x74e660
    void FixGroundZ(float px, float py, float pz, float size);                        // 0x751420
    void DeleteMarkerObject();                                                        // 0x74e7a0
    bool IsZCoordinateUpToDate();                                                     // 0x74eaa0
    void SetZCoordinateIfNotUpToDate(float z);                                        // 0x751500
};
typedef char C3dMarker_size_check[sizeof(C3dMarker) == 0xa0 || sizeof(void*) != 4 ? 1 : -1];
extern C3dMarker gMarkerArray[32]; // 0xceab20 (gta-reversed C3dMarkers::m_aMarkerArray)

// tUser3dMarker and tDirectionArrow: names and field names from gta-reversed (3dMarkers.h), layouts proved by
// 0x74d390 / 0x74d500 / 0x74f600 / 0x74d5a0. The clumps they are drawn with are the marker clumps.
struct tUser3dMarker { // 5 at 0xced020 (gUser3dMarkers)
    bool m_bIsUsed;         // +0x0
    CVector m_vecPosition;  // +0x4
    unsigned m_nRed;        // +0x10
    unsigned m_nGreen;      // +0x14
    unsigned m_nBlue;       // +0x18
};
typedef char tUser3dMarker_size_check[sizeof(tUser3dMarker) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
extern tUser3dMarker gUser3dMarkers[5]; // 0xced020

struct tDirectionArrow { // 5 at 0xced0b0 (gDirectionArrows)
    bool m_bIsUsed;         // +0x0
    CVector m_vecPosition;  // +0x4
    float m_fSize;          // +0x10
    CVector m_normal;       // +0x14 the direction it points to
    unsigned m_nRed;        // +0x20
    unsigned m_nGreen;      // +0x24
    unsigned m_nBlue;       // +0x28
    unsigned m_nAlpha;      // +0x2c
};
typedef char tDirectionArrow_size_check[sizeof(tDirectionArrow) == 0x30 || sizeof(void*) != 4 ? 1 : -1];
extern tDirectionArrow gDirectionArrows[5]; // 0xced0b0

// the marker clumps (gta-reversed C3dMarkers::m_pRpClumpArray): 7 pointers at 0xce94c0; [0] / [5] / [6] share the
// diamond_3 clump, [1] is the cylinder, [4] the hoop
extern void* gMarkerClumps[7]; // 0xce94c0
