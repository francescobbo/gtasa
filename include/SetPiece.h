#pragma once
// CSetPiece: one entry of the 210-element array at 0xb0d068 (count at 0xb0d05c): a rectangle and four 2d points
// (spawn x 2, target x 2) as 1/4-unit shorts, plus the type 1-8 (cop cars / cops that appear when the player
// with a wanted level enters the rectangle). Name and field names from gta-reversed's CSetPiece (names only;
// its addresses are for the other exe); behaviour checked against 0x49f490 (add), 0x49f9e0 (update).
// Size 0x20: 0x4 time, 0x8 rectangle, 4 x 4 points, 0x1c type.

struct CVector2D_49f {
    CVector2D_49f(float a, float b) : x(a), y(b) {}
    float x, y;
};

class CSetPiece {
public:
    CSetPiece() {
        m_nType = 0;
        m_nLastGenerationTime = 0;
    }
    void* TryToGenerateCopPed(float x, float y);                            // 0x49f600 a cop on the ground at (x, y) when nothing stands there
    CVector2D_49f GetSpawnCoord1();                                         // 0x49f710
    CVector2D_49f GetSpawnCoord2();                                         // 0x49f750
    CVector2D_49f GetTargetCoord1();                                        // 0x49f790
    CVector2D_49f GetTargetCoord2();                                        // 0x49f7d0
    char* TryToGenerateCopCar(float x1, float y1, float x2, float y2);      // 0x49f810 a cop car on the road at (x1, y1) facing (x2, y2) when nothing stands there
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

extern CSetPiece g_b0d068[210]; // 0xb0d068 (gta-reversed: CSetPieces::aSetPieces)
extern int g_b0d05c;            // 0xb0d05c the number of entries used (gta-reversed: CSetPieces::NumSetPieces)
extern char g_b0d058;           // 0xb0d058 cleared with the count (gta-reversed: CSetPieces::bDebug)
