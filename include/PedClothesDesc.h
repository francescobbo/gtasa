#pragma once
// CPedClothesDesc: a ped's clothes (the key table 0x5bb660 fills). Name evidence: PlayerPedData.h
// (m_pPedClothesDesc at CPlayerPedData +0x4, the object 0x5bb660 is called on) and gta-reversed's class
// CPedClothesDesc (model/texture key arrays). Layout is NOT declared yet: only the methods that matched code uses.
class CPedClothesDesc {
public:
    void Func_5bb660(const char* name, int i); // 0x5bb660 table[i] = hash of name (0 when name is null); defined in unit_5bb5d7.cpp
};
