#pragma once
class CCheckpoint;
struct CVector;

// Static-only class: only its static functions are declared (names: Android symbols).

class CCheckpoints {
public:
    static CCheckpoint* PlaceMarker(int id, short type, CVector* pos, CVector* to, float radius, unsigned char r, unsigned char g, unsigned char b, unsigned char a, short pulse, float size, short rot); // 0x74f0c0
};
