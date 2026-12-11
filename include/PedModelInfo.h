#pragma once
// CPedModelInfo: shared class of the units' copies CPedModelInfo_4f1, CPedModelInfo_580, CPedModelInfo_600b, CPedModelInfo_6029 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
#include "BaseModelInfo.h"
class CColModel;
struct RpClump;
class CPedModelInfo : public CClumpModelInfo { // vtable 0x8a5964
public:
    CPedModelInfo();       // 0x4cf800
    virtual ~CPedModelInfo(); // 0x4d0490 frees the hit col model (scalar deleting dtor 0x4d04f0)
    char GetModelType();   // 0x4cf820 (RTTI slot, defined in Models/ModelInfoClasses.cpp)
    void SetClump(RpClump*);    // 0x4d1550
    void DeleteRwObject(); // 0x4d0ef0
    short GetAudioPedType() { return m_nAudioPedType; } // 0x4ee310: audio-type field getter
    short GetNextVoice() { return m_nNextVoice; }       // 0x4ee320: voice field getter
    // fields (gta-reversed CPedModelInfo, paired by offset; CClumpModelInfo ends at +0x24): only what code here reads
    int m_nAnimType; // +0x24 (setter 0x5cdcb0; gta-reversed name, paired by offset)
    int m_nPedType; // +0x28 (4 / 5: civilian male / female, scripts 0x376)
    int m_nStatType; // +0x2c (setter 0x5cdcd0; gta-reversed name, paired by offset)
    unsigned short m_nCarsCanDriveMask; // +0x30
    unsigned short m_nPedFlags;         // +0x32 (bit 0 tested by scripts 0x8e6)
    CColModel* m_pHitColModel; // +0x34 (DeleteRwObject frees it)
    char m_nRadio1;  // +0x38 (setter 0x5cdd10)
    char m_nRadio2;  // +0x39 (setter 0x5cdd10)
    char field_3a;   // +0x3a (setter 0x5cdcf0, a char store: gta-reversed m_nRace)
    char pad_3b;
    short m_nAudioPedType; // +0x3c (setter 0x5cdd30)
    short m_nFirstVoice;   // +0x3e (setter 0x5cdd40)
    short m_nLastVoice;    // +0x40 (setter 0x5cdd60)
    short m_nNextVoice;    // +0x42 (setter 0x5cdd70)
    void Func_5cdcb0(int a0);  // 0x5cdcb0
    void Func_5cdcc0(int a0);  // 0x5cdcc0
    void Func_5cdcd0(int a0);  // 0x5cdcd0
    void Func_5cdce0(short a0); // 0x5cdce0
    void Func_5cdcf0(char a0);  // 0x5cdcf0
    void Func_5cdd00(short a0); // 0x5cdd00
    void Func_5cdd10(char a0, char a1); // 0x5cdd10
    void Func_5cdd30(short a0); // 0x5cdd30
    void Func_5cdd40(short a0); // 0x5cdd40
    void Func_5cdd60(short a0); // 0x5cdd60
    void Func_5cdd70(short a0); // 0x5cdd70
    void IncrementVoice();                 // 0x4d1510  (from AEPoliceScannerAudioEntity.cpp) (gta-reversed, by behaviour)
    CColModel* AnimatePedColModelSkinned(RpClump* clump);     // 0x4d11f0  (from World.cpp) (gta-reversed, by behaviour)
    void CreateHitColModelSkinned(void* clump);      // 0x4d1040  (from Ped.cpp) (gta-reversed, by behaviour)
    CColModel* AnimatePedColModelSkinnedWorld(RwObject* clump);         // 0x4d13b0  (from Ped.cpp) (gta-reversed, by behaviour)
};
typedef char CPedModelInfo_size_check[sizeof(CPedModelInfo) == 0x44 || sizeof(void*) != 4 ? 1 : -1];
