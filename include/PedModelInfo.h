#pragma once
// CPedModelInfo: shared class of the units' copies CPedModelInfo_4f1, CPedModelInfo_580, CPedModelInfo_600b, CPedModelInfo_6029 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CPedModelInfo {
public:
    // fields (gta-reversed CPedModelInfo, paired by offset; CClumpModelInfo ends at +0x24): only what code here reads
    char pad_0[0x28];
    int m_nPedType; // +0x28 (4 / 5: civilian male / female, scripts 0x376)
    char pad_2c[4];
    unsigned short m_nCarsCanDriveMask; // +0x30
    unsigned short m_nPedFlags;         // +0x32 (bit 0 tested by scripts 0x8e6)
    void Func_4d1510();                 // 0x4d1510  (from AEPoliceScannerAudioEntity.cpp)
    char* Func_4d11f0(void* clump);     // 0x4d11f0  (from World.cpp)
    void Func_4d1040(void* clump);      // 0x4d1040  (from Ped.cpp)
    int Func_4d13b0(int clump);         // 0x4d13b0  (from Ped.cpp)
};
