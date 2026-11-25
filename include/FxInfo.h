#pragma once
// FxInfo_c family (RTTI names, build/classes.tsv): one emitter-blueprint property each, loaded from
// the effects .fxp (keywords in 0x5d5350). Layout from the ctors (0x4ab8d0...) and 0x5d5350.
#include <stdio.h>
#include "FxInterpInfo.h"

class CFxMemPool { // the effects memory pool (0xb126fc = +0xac of the effects manager at 0xb12650)
public:
    void* Alloc(int size, int align); // 0x4b12e0
};
extern CFxMemPool gFxMemPool; // 0xb126fc

class FxInfo_c { // vtable 0x8a4180, 0x18 bytes with its curve data
public:
    virtual ~FxInfo_c() {}
    virtual void Load(FILE* f, int version) = 0;
    virtual void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out) = 0;
    // C4291 is expected: no matching delete, the original also unwinds with the global operator delete
    static void* operator new(unsigned int size) { return gFxMemPool.Alloc(size, 4); }
    unsigned short m_type; // +0x4 0x1000 emitter, 0x2000 movement, 0x4000/0x8000 render infos
    unsigned char m_flag;  // +0x6 (the "%s %d" line after 0x2000+ keywords)
};

// the info list of an emitter blueprint (+0x2c in FxPrimBP_c)
struct CFxInfoList {
    FxInfo_c* CreateInfo(int type); // 0x4af040
    int m_num;            // +0x0
    FxInfo_c** m_infos;   // +0x4
    signed char field_8;  // +0x8 first 0x2000 info
    signed char field_9;  // +0x9 first 0x4000/0x8000 info
};

class FxInfoEmRate_c : public FxInfo_c { // vtable 0x8a4380
public:
    FxInfoEmRate_c(); // 0x4ae130
    void Load(FILE* f, int version); // 0x4ab7f0
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4ab810
    FxInterpInfoFloat_c m_data; // +0x8
};
class FxInfoEmSize_c : public FxInfo_c { // vtable 0x8a4190
public:
    FxInfoEmSize_c(); // 0x4ab8d0
    void Load(FILE* f, int version); // 0x4ab990
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4ab9b0
    FxInterpInfo32_c m_data; // +0x8
};
class FxInfoEmSpeed_c : public FxInfo_c { // vtable 0x8a41a0
public:
    FxInfoEmSpeed_c(); // 0x4aba00
    void Load(FILE* f, int version); // 0x4abac0
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4abae0
    FxInterpInfo32_c m_data; // +0x8
};
class FxInfoEmDir_c : public FxInfo_c { // vtable 0x8a41b0
public:
    FxInfoEmDir_c(); // 0x4abb10
    void Load(FILE* f, int version); // 0x4abbd0
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4abbf0
    FxInterpInfo32_c m_data; // +0x8
};
class FxInfoEmAngle_c : public FxInfo_c { // vtable 0x8a41c0
public:
    FxInfoEmAngle_c(); // 0x4abc30
    void Load(FILE* f, int version); // 0x4abcf0
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4abd10
    FxInterpInfoFloat_c m_data; // +0x8
};
class FxInfoEmLife_c : public FxInfo_c { // vtable 0x8a41d0
public:
    FxInfoEmLife_c(); // 0x4abd40
    void Load(FILE* f, int version); // 0x4abe00
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4abe20
    FxInterpInfoU255_c m_data; // +0x8
};
class FxInfoEmPos_c : public FxInfo_c { // vtable 0x8a41e0
public:
    FxInfoEmPos_c(); // 0x4abe50
    void Load(FILE* f, int version); // 0x4abf10
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4abf30
    FxInterpInfoFloat_c m_data; // +0x8
};
class FxInfoEmWeather_c : public FxInfo_c { // vtable 0x8a41f0
public:
    FxInfoEmWeather_c(); // 0x4abf70
    void Load(FILE* f, int version); // 0x4ac030
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4ac050
    FxInterpInfoFloat_c m_data; // +0x8
};
class FxInfoEmRotation_c : public FxInfo_c { // vtable 0x8a4200
public:
    FxInfoEmRotation_c(); // 0x4ac090
    void Load(FILE* f, int version); // 0x4ac150
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4ac170
    FxInterpInfoFloat_c m_data; // +0x8
};
class FxInfoNoise_c : public FxInfo_c { // vtable 0x8a4210
public:
    FxInfoNoise_c(); // 0x4ac1a0
    void Load(FILE* f, int version); // 0x4ac260
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4ac280
    FxInterpInfo32_c m_data; // +0x8
};
class FxInfoForce_c : public FxInfo_c { // vtable 0x8a4220
public:
    FxInfoForce_c(); // 0x4ac3b0
    void Load(FILE* f, int version); // 0x4ac470
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4ac490
    FxInterpInfo32_c m_data; // +0x8
};
class FxInfoFriction_c : public FxInfo_c { // vtable 0x8a4230
public:
    FxInfoFriction_c(); // 0x4ac4f0
    void Load(FILE* f, int version); // 0x4ac5b0
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4ac5d0
    FxInterpInfo32_c m_data; // +0x8
};
class FxInfoAttractPt_c : public FxInfo_c { // vtable 0x8a4240
public:
    FxInfoAttractPt_c(); // 0x4ac650
    void Load(FILE* f, int version); // 0x4ac710
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4ac730
    FxInterpInfo32_c m_data; // +0x8
};
class FxInfoAttractLine_c : public FxInfo_c { // vtable 0x8a4250
public:
    FxInfoAttractLine_c(); // 0x4ac800
    void Load(FILE* f, int version); // 0x4ac8c0
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4ac8e0
    FxInterpInfo32_c m_data; // +0x8
};
class FxInfoGroundCollide_c : public FxInfo_c { // vtable 0x8a4260
public:
    FxInfoGroundCollide_c(); // 0x4ac9e0
    void Load(FILE* f, int version); // 0x4acaa0
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4ae790
    FxInterpInfo32_c m_data; // +0x8
};
class FxInfoWind_c : public FxInfo_c { // vtable 0x8a4270
public:
    FxInfoWind_c(); // 0x4acac0
    void Load(FILE* f, int version); // 0x4acb80
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4acba0
    FxInterpInfo32_c m_data; // +0x8
};
class FxInfoJitter_c : public FxInfo_c { // vtable 0x8a4280
public:
    FxInfoJitter_c(); // 0x4acc20
    void Load(FILE* f, int version); // 0x4acce0
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4acd00
    FxInterpInfo32_c m_data; // +0x8
};
class FxInfoRotSpeed_c : public FxInfo_c { // vtable 0x8a4290
public:
    FxInfoRotSpeed_c(); // 0x4acdf0
    void Load(FILE* f, int version); // 0x4aceb0
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4aced0
    FxInterpInfoFloat_c m_data; // +0x8
};
class FxInfoFloat_c : public FxInfo_c { // vtable 0x8a42a0
public:
    FxInfoFloat_c(); // 0x4acf20
    void Load(FILE* f, int version); // 0x4acfd0
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4acff0
    FxInterpInfoFloat_c m_data; // +0x8
};
class FxInfoUnderwater_c : public FxInfo_c { // vtable 0x8a42b0
public:
    FxInfoUnderwater_c(); // 0x4ad000
    void Load(FILE* f, int version); // 0x4ad0b0
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4ad0d0
    FxInterpInfoU255_c m_data; // +0x8
};
class FxInfoColour_c : public FxInfo_c { // vtable 0x8a42c0
public:
    FxInfoColour_c(); // 0x4ad0e0
    void Load(FILE* f, int version); // 0x4ad1a0
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4ad1c0
    FxInterpInfoU255_c m_data; // +0x8
};
class FxInfoSize_c : public FxInfo_c { // vtable 0x8a42d0
public:
    FxInfoSize_c(); // 0x4ad280
    void Load(FILE* f, int version); // 0x4ad340
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4ad360
    FxInterpInfo32_c m_data; // +0x8
};
class FxInfoSpriteRect_c : public FxInfo_c { // vtable 0x8a42e0
public:
    FxInfoSpriteRect_c(); // 0x4ad3d0
    void Load(FILE* f, int version); // 0x4ad490
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4ad4b0
    FxInterpInfo255_c m_data; // +0x8
};
class FxInfoHeatHaze_c : public FxInfo_c { // vtable 0x8a42f0
public:
    FxInfoHeatHaze_c(); // 0x4ad500
    void Load(FILE* f, int version); // 0x4ad5b0
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4ad5d0
    FxInterpInfo255_c m_data; // +0x8
};
class FxInfoTrail_c : public FxInfo_c { // vtable 0x8a4300
public:
    FxInfoTrail_c(); // 0x4ad5e0
    void Load(FILE* f, int version); // 0x4ad6a0
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4ad6c0
    FxInterpInfoU255_c m_data; // +0x8
};
class FxInfoFlat_c : public FxInfo_c { // vtable 0x8a4310
public:
    FxInfoFlat_c(); // 0x4ad720
    void Load(FILE* f, int version); // 0x4ad7e0
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4ad800
    FxInterpInfoFloat_c m_data; // +0x8
};
class FxInfoDir_c : public FxInfo_c { // vtable 0x8a4320
public:
    FxInfoDir_c(); // 0x4ad880
    void Load(FILE* f, int version); // 0x4ad940
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4ad960
    FxInterpInfoFloat_c m_data; // +0x8
};
class FxInfoAnimTexture_c : public FxInfo_c { // vtable 0x8a4330
public:
    FxInfoAnimTexture_c(); // 0x4ad9e0
    void Load(FILE* f, int version); // 0x4adaa0
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4adac0
    FxInterpInfo32_c m_data; // +0x8
};
class FxInfoColourRange_c : public FxInfo_c { // vtable 0x8a4340
public:
    FxInfoColourRange_c(); // 0x4adb10
    void Load(FILE* f, int version); // 0x4adbd0
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4adbf0
    FxInterpInfoU255_c m_data; // +0x8
};
class FxInfoSelfLit_c : public FxInfo_c { // vtable 0x8a4350
public:
    FxInfoSelfLit_c(); // 0x4add20
    void Load(FILE* f, int version); // 0x4addd0
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4adde0
    FxInterpInfoU255_c m_data; // +0x8
};
class FxInfoColourBright_c : public FxInfo_c { // vtable 0x8a4360
public:
    FxInfoColourBright_c(); // 0x4addf0
    void Load(FILE* f, int version); // 0x4adeb0
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4aded0
    FxInterpInfoU255_c m_data; // +0x8
};
class FxInfoSmoke_c : public FxInfo_c { // vtable 0x8a4370
public:
    FxInfoSmoke_c(); // 0x4adfd0
    void Load(FILE* f, int version); // 0x4ae090
    void GetValue(float a0, float a1, float a2, float a3, bool a4, void* out); // 0x4ae0b0
    FxInterpInfoU255_c m_data; // +0x8
};
