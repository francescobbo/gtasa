#pragma once
struct CZone;
// CPlaceName: the object at 0xc0fed8 (the zone the player is in, and a countdown while its name shows).
// Name and layout from gta-reversed's CPlaceName (m_pZone, m_nAdditionalTimer; Process, GetForMap), correlated by behaviour:
// 0x57ac30 finds the smallest zone at the player's position, sets m_nAdditionalTimer to 250 when the zone changes and
// counts it down, then pushes the zone name to the HUD; 0x57aaa0 is the zone name at a map position.
class CPlaceName {
public:
    const char* GetForMap(float x, float y); // 0x57aaa0 (does not use this; the pause map)
    void Process();                          // 0x57ac30
    void Func_57ab70();                      // 0x57ab70 pushes the zone's name (0x585a00; the pointer itself when no zone) to 0x594c80
    void ClearZone();                         // 0x57aba0 clears +0x0 (name inferred)
    CZone* m_pZone;                          // +0x0
    short m_nAdditionalTimer;                // +0x4
    char pad_6[2];
};
typedef char CPlaceName_size_check[sizeof(CPlaceName) == 8 || sizeof(void*) != 4 ? 1 : -1];
