// units.txt row 0x4ab5d0-0x4af03d: FxInfo_c family ctors and Load slots.
#include "FxInfo.h"

// 0x4ab5d0 target: ??1FxInfo_c@@UAE@XZ

// 0x4ab5e0
void Func_4ab5e0() {}

// 0x4ab8d0
FxInfoEmSize_c::FxInfoEmSize_c() {
    m_type = 0x1004;
    m_data.m_numCurves = 7;
    m_data.m_values = (void**)gFxMemPool.Alloc(7 * 4, 4);
}

// 0x4ab990
void FxInfoEmSize_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4aba00
FxInfoEmSpeed_c::FxInfoEmSpeed_c() {
    m_type = 0x1008;
    m_data.m_numCurves = 2;
    m_data.m_values = (void**)gFxMemPool.Alloc(2 * 4, 4);
}

// 0x4abac0
void FxInfoEmSpeed_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4abb10
FxInfoEmDir_c::FxInfoEmDir_c() {
    m_type = 0x1010;
    m_data.m_numCurves = 3;
    m_data.m_values = (void**)gFxMemPool.Alloc(3 * 4, 4);
}

// 0x4abbd0
void FxInfoEmDir_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4abc30
FxInfoEmAngle_c::FxInfoEmAngle_c() {
    m_type = 0x1020;
    m_data.m_numCurves = 2;
    m_data.m_values = (void**)gFxMemPool.Alloc(2 * 4, 4);
}

// 0x4abcf0
void FxInfoEmAngle_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4abd40
FxInfoEmLife_c::FxInfoEmLife_c() {
    m_type = 0x1040;
    m_data.m_numCurves = 2;
    m_data.m_values = (void**)gFxMemPool.Alloc(2 * 4, 4);
}

// 0x4abe00
void FxInfoEmLife_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4abe50
FxInfoEmPos_c::FxInfoEmPos_c() {
    m_type = 0x1080;
    m_data.m_numCurves = 3;
    m_data.m_values = (void**)gFxMemPool.Alloc(3 * 4, 4);
}

// 0x4abf10
void FxInfoEmPos_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4abf70
FxInfoEmWeather_c::FxInfoEmWeather_c() {
    m_type = 0x1100;
    m_data.m_numCurves = 4;
    m_data.m_values = (void**)gFxMemPool.Alloc(4 * 4, 4);
}

// 0x4ac030
void FxInfoEmWeather_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ac090
FxInfoEmRotation_c::FxInfoEmRotation_c() {
    m_type = 0x1200;
    m_data.m_numCurves = 2;
    m_data.m_values = (void**)gFxMemPool.Alloc(2 * 4, 4);
}

// 0x4ac150
void FxInfoEmRotation_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ac1a0
FxInfoNoise_c::FxInfoNoise_c() {
    m_type = 0x2001;
    m_data.m_numCurves = 1;
    m_data.m_values = (void**)gFxMemPool.Alloc(1 * 4, 4);
}

// 0x4ac260
void FxInfoNoise_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ac3b0
FxInfoForce_c::FxInfoForce_c() {
    m_type = 0x2002;
    m_data.m_numCurves = 3;
    m_data.m_values = (void**)gFxMemPool.Alloc(3 * 4, 4);
}

// 0x4ac470
void FxInfoForce_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ac4f0
FxInfoFriction_c::FxInfoFriction_c() {
    m_type = 0x2004;
    m_data.m_numCurves = 1;
    m_data.m_values = (void**)gFxMemPool.Alloc(1 * 4, 4);
}

// 0x4ac5b0
void FxInfoFriction_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ac650
FxInfoAttractPt_c::FxInfoAttractPt_c() {
    m_type = 0x2008;
    m_data.m_numCurves = 4;
    m_data.m_values = (void**)gFxMemPool.Alloc(4 * 4, 4);
}

// 0x4ac710
void FxInfoAttractPt_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ac800
FxInfoAttractLine_c::FxInfoAttractLine_c() {
    m_type = 0x2010;
    m_data.m_numCurves = 7;
    m_data.m_values = (void**)gFxMemPool.Alloc(7 * 4, 4);
}

// 0x4ac8c0
void FxInfoAttractLine_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ac9e0
FxInfoGroundCollide_c::FxInfoGroundCollide_c() {
    m_type = 0x2020;
    m_data.m_numCurves = 3;
    m_data.m_values = (void**)gFxMemPool.Alloc(3 * 4, 4);
}

// 0x4acaa0
void FxInfoGroundCollide_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4acac0
FxInfoWind_c::FxInfoWind_c() {
    m_type = 0x2040;
    m_data.m_numCurves = 1;
    m_data.m_values = (void**)gFxMemPool.Alloc(1 * 4, 4);
}

// 0x4acb80
void FxInfoWind_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4acc20
FxInfoJitter_c::FxInfoJitter_c() {
    m_type = 0x2080;
    m_data.m_numCurves = 1;
    m_data.m_values = (void**)gFxMemPool.Alloc(1 * 4, 4);
}

// 0x4acce0
void FxInfoJitter_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4acdf0
FxInfoRotSpeed_c::FxInfoRotSpeed_c() {
    m_type = 0x2100;
    m_data.m_numCurves = 4;
    m_data.m_values = (void**)gFxMemPool.Alloc(4 * 4, 4);
}

// 0x4aceb0
void FxInfoRotSpeed_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4acf20
FxInfoFloat_c::FxInfoFloat_c() {
    m_type = 0x2200;
    m_data.m_numCurves = 0;
}

// 0x4acfd0
void FxInfoFloat_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ad000
FxInfoUnderwater_c::FxInfoUnderwater_c() {
    m_type = 0x2400;
    m_data.m_numCurves = 0;
}

// 0x4ad0b0
void FxInfoUnderwater_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ad0e0
FxInfoColour_c::FxInfoColour_c() {
    m_type = 0x4001;
    m_data.m_numCurves = 4;
    m_data.m_values = (void**)gFxMemPool.Alloc(4 * 4, 4);
}

// 0x4ad1a0
void FxInfoColour_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ad280
FxInfoSize_c::FxInfoSize_c() {
    m_type = 0x4002;
    m_data.m_numCurves = 4;
    m_data.m_values = (void**)gFxMemPool.Alloc(4 * 4, 4);
}

// 0x4ad340
void FxInfoSize_c::Load(FILE* f, int version) {
    if (version < 105)
        m_data.m_numCurves = 2;
    m_data.Load(f);
}

// 0x4ad3d0
FxInfoSpriteRect_c::FxInfoSpriteRect_c() {
    m_type = 0x4004;
    m_data.m_numCurves = 4;
    m_data.m_values = (void**)gFxMemPool.Alloc(4 * 4, 4);
}

// 0x4ad490
void FxInfoSpriteRect_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ad500
FxInfoHeatHaze_c::FxInfoHeatHaze_c() {
    m_type = 0x4008;
    m_data.m_numCurves = 0;
}

// 0x4ad5b0
void FxInfoHeatHaze_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ad5e0
FxInfoTrail_c::FxInfoTrail_c() {
    m_type = 0x4010;
    m_data.m_numCurves = 2;
    m_data.m_values = (void**)gFxMemPool.Alloc(2 * 4, 4);
}

// 0x4ad6a0
void FxInfoTrail_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ad720
FxInfoFlat_c::FxInfoFlat_c() {
    m_type = 0x4020;
    m_data.m_numCurves = 9;
    m_data.m_values = (void**)gFxMemPool.Alloc(9 * 4, 4);
}

// 0x4ad7e0
void FxInfoFlat_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ad880
FxInfoDir_c::FxInfoDir_c() {
    m_type = 0x4040;
    m_data.m_numCurves = 3;
    m_data.m_values = (void**)gFxMemPool.Alloc(3 * 4, 4);
}

// 0x4ad940
void FxInfoDir_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ad9e0
FxInfoAnimTexture_c::FxInfoAnimTexture_c() {
    m_type = 0x4080;
    m_data.m_numCurves = 1;
    m_data.m_values = (void**)gFxMemPool.Alloc(1 * 4, 4);
}

// 0x4adaa0
void FxInfoAnimTexture_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4adb10
FxInfoColourRange_c::FxInfoColourRange_c() {
    m_type = 0x4100;
    m_data.m_numCurves = 7;
    m_data.m_values = (void**)gFxMemPool.Alloc(7 * 4, 4);
}

// 0x4adbd0
void FxInfoColourRange_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4add20
FxInfoSelfLit_c::FxInfoSelfLit_c() {
    m_type = 0x4200;
    m_data.m_numCurves = 0;
}

// 0x4addd0
void FxInfoSelfLit_c::Load(FILE* f, int version) {
}

// 0x4addf0
FxInfoColourBright_c::FxInfoColourBright_c() {
    m_type = 0x4400;
    m_data.m_numCurves = 5;
    m_data.m_values = (void**)gFxMemPool.Alloc(5 * 4, 4);
}

// 0x4adeb0
void FxInfoColourBright_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4adfd0
FxInfoSmoke_c::FxInfoSmoke_c() {
    m_type = 0x8001;
    m_data.m_numCurves = 8;
    m_data.m_values = (void**)gFxMemPool.Alloc(8 * 4, 4);
}

// 0x4ae090
void FxInfoSmoke_c::Load(FILE* f, int version) {
    m_data.Load(f);
}

// 0x4ae130
FxInfoEmRate_c::FxInfoEmRate_c() {
    m_type = 0x1001;
    m_data.m_numCurves = 1;
    m_data.m_values = (void**)gFxMemPool.Alloc(1 * 4, 4);
}

// 0x4ab7f0
void FxInfoEmRate_c::Load(FILE* f, int version) {
    m_data.Load(f);
}
