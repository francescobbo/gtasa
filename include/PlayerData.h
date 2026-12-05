#pragma once
// CPlayerData: shared class of the units' copies CPlayerData_564, CPlayerData_629e, CPlayerData_lb9 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CPlayerData {
public:
    CPlayerData();                                  // 0x564830 creates the wanted object and the clothes description if missing, resets both (from unit_560fe0.cpp)
    void Func_562070();                             // 0x562070  (from unit_627771.cpp)
    void ClearIntelligence();                             // 0x5626a0 frees its two allocations (CPlayerInfo +4)
    void Func_5bbec0(int tex, int model, int slot); // 0x5bbec0  (from unit_46f3a0.cpp)
    class CWanted* m_wanted;                        // +0x0
    class CClothes* m_clothes;                      // +0x4
    char pad_8[0x18];
    unsigned char field_20; // +0x20 (saved with the player, 0x5edef0)
};
