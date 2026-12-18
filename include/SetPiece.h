#pragma once
#include "Vector2D.h"
class CVehicle;

// 0x49f490 receives six pairs of floats by value. Command 1272 pushes the two
// words of each pair directly, without CVector2D's out-of-line copy constructor.
struct CSetPiecePoint {
    float x, y;
    CSetPiecePoint(float x, float y) : x(x), y(y) {}
};

void AddSetPiece(unsigned char type, CSetPiecePoint corner1, CSetPiecePoint corner2,
                 CSetPiecePoint spawn1, CSetPiecePoint target1, CSetPiecePoint spawn2, CSetPiecePoint target2); // 0x49f490

// CSetPiece: one entry of the 210-element array at 0xb0d068 (count at 0xb0d05c): a rectangle and four 2d points
// (spawn x 2, target x 2) as 1/4-unit shorts, plus the type 1-8 (cop cars / cops that appear when the player
// with a wanted level enters the rectangle). Name and field names from gta-reversed's CSetPiece (names only;
// its addresses are for the other exe); behaviour checked against 0x49f490 (add), 0x49f9e0 (update).
// Size 0x20: 0x4 time, 0x8 rectangle, 4 x 4 points, 0x1c type.

class CSetPiece {
public:
    CSetPiece() {
        m_nType = 0;
        m_nLastGenerationTime = 0;
    }
    void* TryToGenerateCopPed(float x, float y);                            // 0x49f600 a cop on the ground at (x, y) when nothing stands there
    CVector2D GetSpawnCoord1();                                      // 0x49f710
    CVector2D GetSpawnCoord2();                                         // 0x49f750
    CVector2D GetTargetCoord1();                                        // 0x49f790
    CVector2D GetTargetCoord2();                                        // 0x49f7d0
    CVehicle* TryToGenerateCopCar(float x1, float y1, float x2, float y2);  // 0x49f810 a cop car on the road at (x1, y1) facing (x2, y2) when nothing stands there
    __declspec(noinline) void Update();                                     // 0x49f9e0 (called, not inlined, by 0x4a0890)
    int m_nLastGenerationTime; // +0x0 gTimeMs of the last spawn (0: never)
    short m_minX, m_minY;      // +0x4 the area rectangle, x 4
    short m_maxX, m_maxY;      // +0x8
    short m_spawnCoord1[2];    // +0xc (x, y) x 4
    short m_spawnCoord2[2];    // +0x10
    short m_targetCoord1[2];   // +0x14
    short m_targetCoord2[2];   // +0x18
    char m_nType;              // +0x1c
    char pad_1d[3];
};
typedef char CSetPiece_size_check[sizeof(CSetPiece) == 0x20 || sizeof(void*) != 4 ? 1 : -1];

// Android CSetPieces: the data (the code is free functions in Fx/CFx.cpp: InitSetPieces, AddSetPiece, UpdateSetPieces)
class CSetPieces {
public:
    static CSetPiece aSetPieces[210]; // 0xb0d068
    static int NumSetPieces;          // 0xb0d05c the number of entries used
    static bool bDebug;               // 0xb0d058 cleared with the count
};
